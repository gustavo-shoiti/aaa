#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

if("${CMAKE_VERSION}" VERSION_LESS "3.17")
    if(WIN32)
        find_package(CURL CONFIG REQUIRED)
    else()
        find_package(CURL REQUIRED)

        if("${CMAKE_VERSION}" VERSION_LESS "3.12")
            add_library(CURL::libcurl UNKNOWN IMPORTED)

            set_target_properties(CURL::libcurl PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${CURL_INCLUDE_DIRS}")
            set_target_properties(CURL::libcurl PROPERTIES IMPORTED_LINK_INTERFACE_LANGUAGES "C" IMPORTED_LOCATION "${CURL_LIBRARIES}")
        endif()
    endif()
else()
    find_package(CURL REQUIRED)
endif()

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.launcher.curl" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/curl/functions.cpp"
                                                "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/curl/library_specification.cpp"
                                                "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/config.h"
                                                "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/functions.hpp"
                                                "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/library_specification.hpp"
                                                "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/detail/functions_impl.hpp"
                                                "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl.h"
                                                "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl.hpp"
                                                "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/curl/visibility.h")

add_library("deep::launcher::curl" ALIAS "library.deep.launcher.curl")

add_dependencies("module.deep.base" "library.deep.launcher.curl")

set_target_properties("library.deep.launcher.curl" PROPERTIES EXPORT_NAME "deep::launcher::curl")
set_target_properties("library.deep.launcher.curl" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.launcher.curl" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher.curl" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher.curl" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.launcher.curl" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher.curl" PROPERTIES OUTPUT_NAME "deep-launcher-curl${_major_version}")
    set_target_properties("library.deep.launcher.curl" PROPERTIES OUTPUT_NAME_DEBUG "deep-launcher-curl${_major_version}d")
    set_target_properties("library.deep.launcher.curl" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-launcher-curl")
    set_target_properties("library.deep.launcher.curl" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-launcher-curld")
else()
    set_target_properties("library.deep.launcher.curl" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher.curl" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.launcher.curl" PROPERTIES OUTPUT_NAME "deep-launcher-curl")
endif()

target_compile_definitions("library.deep.launcher.curl" PRIVATE "DEEPBASE_LAUNCHERCURL_BEING_BUILD")
target_compile_definitions("library.deep.launcher.curl" PUBLIC "DEEPBASE_LAUNCHERCURL_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.launcher.curl" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.launcher.curl" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.launcher.curl" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.launcher.curl" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.launcher.curl" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.launcher.curl" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/curl/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/curl/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_LAUNCHERCURL"
                        "-DINCLUDE_GUARD_MACRO=DEEP_LAUNCHER_CURL_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.launcher.curl"
        EXPORT "deep-launcher-curl-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/functions.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/library_specification.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/curl/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher/curl)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl/detail/functions_impl.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher/curl/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/curl.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-launcher-curl")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-curl-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-launcher-curl-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-curl-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-curl-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-curl-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-launcher-curl-targets" FILE "deep-launcher-curl-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.launcher.curl" PUBLIC deep::core deep::launcher CURL::libcurl)
