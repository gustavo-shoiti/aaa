#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.launcher" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/abstract_library_dependency.cpp"
                                           "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/launcher/initialization.cpp"
                                           "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/abstract_library_dependency.hpp"
                                           "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/config.h"
                                           "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/initialization.hpp"
                                           "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher.h"
                                           "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher.hpp"
                                           "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/visibility.h")

add_library("deep::launcher" ALIAS "library.deep.launcher")

add_dependencies("module.deep.base" "library.deep.launcher")

set_target_properties("library.deep.launcher" PROPERTIES EXPORT_NAME "deep::launcher")
set_target_properties("library.deep.launcher" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.launcher" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.launcher" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.launcher" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher" PROPERTIES OUTPUT_NAME "deep-launcher${_major_version}")
    set_target_properties("library.deep.launcher" PROPERTIES OUTPUT_NAME_DEBUG "deep-launcher${_major_version}d")
    set_target_properties("library.deep.launcher" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-launcher")
    set_target_properties("library.deep.launcher" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-launcherd")
else()
    set_target_properties("library.deep.launcher" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.launcher" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.launcher" PROPERTIES OUTPUT_NAME "deep-launcher")
endif()

target_compile_definitions("library.deep.launcher" PRIVATE "DEEPBASE_LAUNCHER_BEING_BUILD")
target_compile_definitions("library.deep.launcher" PUBLIC "DEEPBASE_LAUNCHER_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.launcher" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.launcher" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.launcher" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.launcher" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.launcher" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.launcher" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_LAUNCHER"
                        "-DINCLUDE_GUARD_MACRO=DEEP_LAUNCHER_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.launcher"
        EXPORT "deep-launcher-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/abstract_library_dependency.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher/initialization.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/launcher/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/launcher)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/launcher.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-launcher")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-launcher-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-launcher-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-launcher-targets" FILE "deep-launcher-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_subdirectory("curl")
add_subdirectory("libxml2")
add_subdirectory("openssl")

target_link_libraries("library.deep.launcher" PUBLIC deep::core)
