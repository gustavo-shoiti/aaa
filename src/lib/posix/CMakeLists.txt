include(sgbsys-library)

set(DEEP_POSIX_HEADERS "allocation.hpp"
                       "config.h"
                       "descriptor.hpp"
                       "error_code.hpp")

set(DEEP_POSIX_PRIVATE_HEADERS "descriptor_p.hpp")

set(DEEP_POSIX_SOURCES "allocation.cpp"
                       "descriptor.cpp"
                       "error_code.cpp")

sgbsys_library_add("posix" SHARED TARGET_VAR _target HEADERS ${DEEP_POSIX_HEADERS}
                                                     PRIVATE_HEADERS ${DEEP_POSIX_PRIVATE_HEADERS}
                                                     SOURCES ${DEEP_POSIX_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
