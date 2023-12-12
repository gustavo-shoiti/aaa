include(sgbsys-library)

if(WIN32)
    if(BUILD_STATIC_LIBS)
        find_package(CURL CONFIG REQUIRED NAMES curl-static)
    else()
        find_package(CURL CONFIG REQUIRED NAMES curl-shared)
    endif()
else()
    find_package(CURL REQUIRED)
endif()

set(DEEP_LAUNCHER_CURL_HEADERS "config.h"
                               "functions.hpp"
                               "library_specification.hpp"

                               # detail
                               "detail/functions_impl.hpp")

set(DEEP_LAUNCHER_CURL_SOURCES "functions.cpp"
                               "library_specification.cpp")

sgbsys_library_add("curl" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_LAUNCHER_CURL_HEADERS} SOURCES ${DEEP_LAUNCHER_CURL_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core deep::launcher CURL::libcurl)
