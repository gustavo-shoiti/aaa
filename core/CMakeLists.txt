include(deepfw_library)

project(core)

set(DEEP_COREPROJECT_HEADERS "include/deepframework/core.hpp"
                             "include/deepframework/core/config.hpp"
                             "include/deepframework/core/compilerdetection.hpp")

set(DEEP_COREPROJECT_SOURCES)

deepfw_library_add("core" SOURCES ${DEEP_COREPROJECT_SOURCES} HEADERS ${DEEP_COREPROJECT_HEADERS})

deepfw_library_add_include_dir("core" "${PROJECT_SOURCE_DIR}/include")
