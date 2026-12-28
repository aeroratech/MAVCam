#include "log_file.h"

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#include <algorithm>
#include <cerrno>

namespace base {

namespace {

// After an unclean shutdown, the file size may include unwritten bytes.
// Scan backwards so embedded zeros and earlier sessions remain untouched.
bool trim_zero_tail(int fd, off_t size) {
    char block[4096];
    off_t end = size;
    while (end > 0) {
        const auto count = std::min<off_t>(end, sizeof(block));
        const off_t start = end - count;
        ssize_t bytes;
        do {
            bytes = pread(fd, block, count, start);
        } while (bytes < 0 && errno == EINTR);
        if (bytes != count) return false;
        while (end > start && block[end - start - 1] == '\0') --end;
        if (end > start) break;
    }
    if (end == size) return true;
    struct stat current{};
    return fstat(fd, &current) == 0 && current.st_size == size && ftruncate(fd, end) == 0;
}

}  // namespace

LogFile open_log_file(const std::string &path, std::uintmax_t max_size) {
    constexpr int flags = O_CREAT | O_APPEND | O_CLOEXEC | O_NOFOLLOW | O_NONBLOCK | O_DSYNC;
    int fd = open(path.c_str(), flags | O_RDWR, 0644);
    const bool readable = fd >= 0;
    if (!readable && errno == EACCES) {
        // A write-only log still supports append and size limits.
        fd = open(path.c_str(), flags | O_WRONLY, 0644);
    }
    if (fd < 0) return {};

    struct stat info{};
    if (fstat(fd, &info) != 0 || !S_ISREG(info.st_mode)) {
        close(fd);
        return {};
    }
    auto *stream = fdopen(fd, "a");
    if (!stream) {
        close(fd);
        return {};
    }
    LogFile file(stream, std::fclose);
    if (static_cast<std::uintmax_t>(info.st_size) > max_size) {
        if (ftruncate(fd, 0) != 0) return {};
    } else if (readable && !trim_zero_tail(fd, info.st_size)) {
        std::fprintf(stderr, "Failed to check log file tail: %s\n", path.c_str());
    }
    return file;
}

bool write_log_file(const LogFile &file, std::string_view record) {
    if (!file) return false;
    return std::fwrite(record.data(), 1, record.size(), file.get()) == record.size() &&
           std::fflush(file.get()) == 0;
}

}  // namespace base
