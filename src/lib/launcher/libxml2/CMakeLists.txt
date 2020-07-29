#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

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

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.launcher.libxml2" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/libxml2/functions.cpp"
                                                   "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/libxml2/library_specification.cpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/config.h"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/functions.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/library_specification.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/detail/functions_impl.hpp"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2.h"
                                                   "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2.hpp"
                                                   "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/libxml2/visibility.h")

add_library("deep::launcher::libxml2" ALIAS "library.deep.launcher.libxml2")

add_dependencies("module.deep.base" "library.deep.launcher.libxml2")

set_target_properties("library.deep.launcher.libxml2" PROPERTIES EXPORT_NAME "deep::launcher::libxml2")
set_target_properties("library.deep.launcher.libxml2" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.launcher.libxml2" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher.libxml2" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher.libxml2" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES OUTPUT_NAME "deep-launcher-libxml2${_major_version}")
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES OUTPUT_NAME_DEBUG "deep-launcher-libxml2${_major_version}d")
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-launcher-libxml2")
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-launcher-libxml2d")
else()
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.launcher.libxml2" PROPERTIES OUTPUT_NAME "deep-launcher-libxml2")
endif()

target_compile_definitions("library.deep.launcher.libxml2" PRIVATE "DEEPBASE_LAUNCHERLIBXML2_BEING_BUILD")
target_compile_definitions("library.deep.launcher.libxml2" PUBLIC "DEEPBASE_LAUNCHERLIBXML2_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.launcher.libxml2" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.launcher.libxml2" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.launcher.libxml2" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.launcher.libxml2" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.launcher.libxml2" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.launcher.libxml2" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/libxml2/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/libxml2/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_LAUNCHERLIBXML2"
                        "-DINCLUDE_GUARD_MACRO=DEEP_LAUNCHER_LIBXML2_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.launcher.libxml2"
        EXPORT "deep-launcher-libxml2-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/functions.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/library_specification.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/libxml2/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher/libxml2)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2/detail/functions_impl.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher/libxml2/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/libxml2.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-launcher-libxml2")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-libxml2-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-launcher-libxml2-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-libxml2-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-libxml2-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-libxml2-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-launcher-libxml2-targets" FILE "deep-launcher-libxml2-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.launcher.libxml2" PUBLIC deep::core deep::launcher LibXml2::LibXml2)
