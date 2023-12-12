include(sgbsys-library)

if(WIN32)
    find_package(libxml2 CONFIG REQUIRED)
else()
    find_package(LibXml2 REQUIRED)
endif()

set(DEEP_LAUNCHER_LIBXML2_HEADERS "config.h"
                                  "functions.hpp"
                                  "library_specification.hpp"

                                  # detail
                                  "detail/functions_impl.hpp")

set(DEEP_LAUNCHER_LIBXML2_SOURCES "functions.cpp"
                                  "library_specification.cpp")

sgbsys_library_add("libxml2" ${LIB_TYPE} TARGET_VAR _target HEADERS ${DEEP_LAUNCHER_LIBXML2_HEADERS} SOURCES ${DEEP_LAUNCHER_LIBXML2_SOURCES})

if(WIN32)
    if(BUILD_STATIC_LIBS)
        target_link_libraries("${_target}" PUBLIC deep::core deep::launcher libxml2static)
    else()
        target_link_libraries("${_target}" PUBLIC deep::core deep::launcher libxml2)
    endif()
else()
    target_link_libraries("${_target}" PUBLIC deep::core deep::launcher LibXml2::LibXml2)
endif()
