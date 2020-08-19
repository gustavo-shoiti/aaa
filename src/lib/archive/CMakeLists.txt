#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

find_package(LibArchive REQUIRED)

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.archive" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/archive/entry.cpp"
                                          "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/archive/error.cpp"
                                          "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/archive/io_device.cpp"
                                          "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/archive/writer.cpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/config.h"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/entry.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/error.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/filter.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/format.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/io_device.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/writer.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/detail/helper.hpp"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive.h"
                                          "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive.hpp"
                                          "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/archive/visibility.h")

add_library("deep::archive" ALIAS "library.deep.archive")

add_dependencies("module.deep.base" "library.deep.archive")

set_target_properties("library.deep.archive" PROPERTIES EXPORT_NAME "deep::archive")
set_target_properties("library.deep.archive" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.archive" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.archive" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.archive" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.archive" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.archive" PROPERTIES OUTPUT_NAME "deep-archive${_major_version}")
    set_target_properties("library.deep.archive" PROPERTIES OUTPUT_NAME_DEBUG "deep-archive${_major_version}d")
    set_target_properties("library.deep.archive" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-archive")
    set_target_properties("library.deep.archive" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-archived")
else()
    set_target_properties("library.deep.archive" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.archive" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.archive" PROPERTIES OUTPUT_NAME "deep-archive")
endif()

target_compile_definitions("library.deep.archive" PRIVATE "DEEPBASE_ARCHIVE_BEING_BUILD")
target_compile_definitions("library.deep.archive" PUBLIC "DEEPBASE_ARCHIVE_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.archive" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.archive" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.archive" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.archive" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.archive" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.archive" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/archive/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/archive/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_ARCHIVE"
                        "-DINCLUDE_GUARD_MACRO=DEEP_ARCHIVE_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.archive"
        EXPORT "deep-archive-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/entry.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/error.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/filter.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/format.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/io_device.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/writer.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/archive/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/archive)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive/detail/helper.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/archive/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/archive.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-archive")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-archive-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-archive-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-archive-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-archive-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-archive-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-archive-targets" FILE "deep-archive-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_include_directories("library.deep.archive" PRIVATE ${LibArchive_INCLUDE_DIRS})
target_link_libraries("library.deep.archive" PUBLIC deep::core PRIVATE ${LibArchive_LIBRARIES})
