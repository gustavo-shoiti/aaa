include(sgbsys-library)

find_package(LibXml2 REQUIRED)

if("${CMAKE_VERSION}" VERSION_LESS "3.12")
    add_library(LibXml2::LibXml2 UNKNOWN IMPORTED)
    set_target_properties(LibXml2::LibXml2 PROPERTIES INTERFACE_COMPILE_OPTIONS "${LIBXML2_DEFINITIONS}")
    set_property(TARGET LibXml2::LibXml2 APPEND PROPERTY IMPORTED_LOCATION "${LIBXML2_LIBRARIES}")

    if("${CMAKE_VERSION}" VERSION_LESS "3.10")
        set_target_properties(LibXml2::LibXml2 PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${LIBXML2_INCLUDE_DIR}")
    else()
        set_target_properties(LibXml2::LibXml2 PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${LIBXML2_INCLUDE_DIRS}")
    endif()
endif()

set(DEEP_LAUNCHER_LIBXML2_HEADERS "config.h"
                                  "functions.hpp"
                                  "library_specification.hpp"

                                  # detail
                                  "detail/functions_impl.hpp")

set(DEEP_LAUNCHER_LIBXML2_SOURCES "functions.cpp"
                                  "library_specification.cpp")

sgbsys_library_add("libxml2" SHARED TARGET_VAR _target HEADERS ${DEEP_LAUNCHER_LIBXML2_HEADERS} SOURCES ${DEEP_LAUNCHER_LIBXML2_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core deep::launcher LibXml2::LibXml2)
