project(core)

include_directories(include)

set(DEEP_COREPROJECT_HEADERS "include/deepframework/core.hpp"
                             "include/deepframework/core/compilerdetection.hpp")

set(DEEP_COREPROJECT_SOURCES)

add_library(deepframework-core SHARED ${DEEP_COREPROJECT_HEADERS} ${DEEP_COREPROJECT_SOURCES})

set_property(TARGET deepframework-core PROPERTY CXX_STANDARD 98)
