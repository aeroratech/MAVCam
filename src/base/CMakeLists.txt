set(BASE_LIBRARY_NAME "base")

set(SRC_BASE
    file_operation.cpp
    log.cpp
    log_file.cc
)

add_library(${BASE_LIBRARY_NAME} STATIC ${SRC_BASE})