include(sgbsys-library)

set(DEEP_NETWORK_HEADERS "config.h"
                         "proxy.hpp")

set(DEEP_NETWORK_SOURCES "proxy.cpp")

sgbsys_library_add("network" SHARED TARGET_VAR _target HEADERS ${DEEP_NETWORK_HEADERS} SOURCES ${DEEP_NETWORK_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
