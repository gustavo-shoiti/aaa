include(sgbsys-library)

set(DEEP_LAUNCHER_HEADERS "abstract_library_dependency.hpp"
                          "config.h"
                          "initialization.hpp")

set(DEEP_LAUNCHER_SOURCES "abstract_library_dependency.cpp"
                          "initialization.cpp")

sgbsys_library_add("launcher" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_LAUNCHER_HEADERS} SOURCES ${DEEP_LAUNCHER_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)

add_subdirectory("curl")
add_subdirectory("libxml2")
add_subdirectory("openssl")
