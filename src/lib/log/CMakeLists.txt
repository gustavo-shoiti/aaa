#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

find_package(PkgConfig REQUIRED)

if("${CMAKE_VERSION}" VERSION_LESS "3.6")
    pkg_check_modules(systemd REQUIRED "libsystemd")

    add_library("PkgConfig::systemd" INTERFACE IMPORTED)

    if(systemd_INCLUDE_DIRS)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_INCLUDE_DIRECTORIES "${systemd_INCLUDE_DIRS}")
    endif()

    if(systemd_LIBRARIES)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_LINK_LIBRARIES "${systemd_LIBRARIES}")
    endif()

    if(systemd_LDFLAGS_OTHER)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_LINK_OPTIONS "${systemd_LDFLAGS_OTHER}")
    endif()

    if(systemd_CFLAGS_OTHER)
        set_property(TARGET PkgConfig::systemd PROPERTY INTERFACE_COMPILE_OPTIONS "${systemd_CFLAGS_OTHER}")
    endif()
else()
    pkg_check_modules(systemd REQUIRED IMPORTED_TARGET "libsystemd")
endif()

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.log" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/category.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/initialization.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/status_code.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/writer.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/detail/backend.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/detail/configuration.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/detail/console.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/detail/journal.cpp"
                                      "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/log/detail/syslog.cpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/category.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/config.h"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/initialization.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/status_code.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/writer.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/backend.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/configuration.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/console.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/journal.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/syslog.hpp"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log.h"
                                      "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log.hpp"
                                      "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/log/visibility.h")

add_library("deep::log" ALIAS "library.deep.log")

add_dependencies("module.deep.base" "library.deep.log")

set_target_properties("library.deep.log" PROPERTIES EXPORT_NAME "deep::log")
set_target_properties("library.deep.log" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.log" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.log" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.log" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.log" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.log" PROPERTIES OUTPUT_NAME "deep-log${_major_version}")
    set_target_properties("library.deep.log" PROPERTIES OUTPUT_NAME_DEBUG "deep-log${_major_version}d")
    set_target_properties("library.deep.log" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-log")
    set_target_properties("library.deep.log" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-logd")
else()
    set_target_properties("library.deep.log" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.log" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.log" PROPERTIES OUTPUT_NAME "deep-log")
endif()

target_compile_definitions("library.deep.log" PRIVATE "DEEPBASE_LOG_BEING_BUILD")
target_compile_definitions("library.deep.log" PUBLIC "DEEPBASE_LOG_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.log" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.log" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.log" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.log" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.log" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.log" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/log/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/log/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_LOG"
                        "-DINCLUDE_GUARD_MACRO=DEEP_LOG_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.log"
        EXPORT "deep-log-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/category.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/initialization.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/status_code.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/writer.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/log/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/log)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/backend.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/configuration.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/console.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/journal.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log/detail/syslog.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/log/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/log.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-log")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-log-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-log-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-log-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-log-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-log-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-log-targets" FILE "deep-log-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.log" PUBLIC deep::core)
target_link_libraries("library.deep.log" PRIVATE PkgConfig::systemd)
