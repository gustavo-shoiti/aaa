include(sgbsys-library)

set(DEEP_POSIX_HEADERS "config.h"
                       "ancillary_message.hpp"
                       "descriptor.hpp"
                       "descriptor_p.hpp"
                       "error_code.hpp"
                       "process.hpp")

set(DEEP_POSIX_SOURCES "ancillary_message.cpp"
                       "descriptor.cpp"
                       "error_code.cpp"
                       "process.cpp")

sgbsys_library_add("posix" SHARED TARGET_VAR _target HEADERS ${DEEP_POSIX_HEADERS} SOURCES ${DEEP_POSIX_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
