include(sgbsys-library)

find_package(PkgConfig REQUIRED)

pkg_check_modules(systemd REQUIRED IMPORTED_TARGET "libsystemd")

set(DEEP_JSON_HEADERS "category.hpp"
                      "config.h"
                      "initialization.hpp"
                      "status_code.hpp"
                      "writer.hpp"

                      # detail
                      "detail/backend.hpp"
                      "detail/configuration.hpp"
                      "detail/console.hpp"
                      "detail/journal.hpp"
                      "detail/syslog.hpp")

set(DEEP_JSON_SOURCES "category.cpp"
                      "initialization.cpp"
                      "status_code.cpp"
                      "writer.cpp"

                      # detail
                      "detail/backend.cpp"
                      "detail/configuration.cpp"
                      "detail/console.cpp"
                      "detail/journal.cpp"
                      "detail/syslog.cpp")

sgbsys_library_add("log" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_JSON_HEADERS} SOURCES ${DEEP_JSON_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
target_link_libraries("${_target}" PRIVATE PkgConfig::systemd)
