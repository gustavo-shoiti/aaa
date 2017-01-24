include(deepfw_library)

project(core)

include_directories(include)

set(DEEP_COREPROJECT_HEADERS "include/deepframework/core.hpp"
                             "include/deepframework/core/compilerdetection.hpp")

set(DEEP_COREPROJECT_SOURCES)


deepfw_library_add("core" SOURCES ${DEEP_COREPROJECT_SOURCES} HEADERS ${DEEP_COREPROJECT_HEADERS})
