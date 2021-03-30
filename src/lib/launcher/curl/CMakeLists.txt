include(sgbsys-library)

if(WIN32)
    #if(BUILD_SHARED_LIBS)
        find_package(CURL CONFIG REQUIRED NAMES curl-shared)
    #else()
    #    find_package(CURL CONFIG REQUIRED NAMES curl-static)
    #endif()
else()
    if("${CMAKE_VERSION}" VERSION_LESS "3.17")
        find_package(CURL REQUIRED)

        if("${CMAKE_VERSION}" VERSION_LESS "3.12")
            add_library(CURL::libcurl UNKNOWN IMPORTED)

            set_target_properties(CURL::libcurl PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${CURL_INCLUDE_DIRS}")
            set_target_properties(CURL::libcurl PROPERTIES IMPORTED_LINK_INTERFACE_LANGUAGES "C" IMPORTED_LOCATION "${CURL_LIBRARIES}")
        endif()
    else()
        find_package(CURL REQUIRED)
    endif()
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
