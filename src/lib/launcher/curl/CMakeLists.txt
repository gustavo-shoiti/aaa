include(sgbsys-library)

if(WIN32)
    include(sgbsys-find)

    find_package(CURL CONFIG REQUIRED)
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

sgbsys_library_add("curl" SHARED TARGET_VAR _target HEADERS ${DEEP_LAUNCHER_CURL_HEADERS} SOURCES ${DEEP_LAUNCHER_CURL_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core deep::launcher CURL::libcurl)
