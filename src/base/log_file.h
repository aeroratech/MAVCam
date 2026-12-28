#pragma once

#include <cstdint>
#include <cstdio>
#include <memory>
#include <string>
#include <string_view>

namespace base {

using LogFile = std::shared_ptr<std::FILE>;

// Recover a zero-filled tail before appending. Only oversized logs are cleared.
LogFile open_log_file(const std::string &path, std::uintmax_t max_size);

bool write_log_file(const LogFile &file, std::string_view record);

}  // namespace base
