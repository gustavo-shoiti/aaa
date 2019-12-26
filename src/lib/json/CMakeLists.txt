#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.json" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/array.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/boolean.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/document.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/number.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/object.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/status_code.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/string.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/value.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/detail/load.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/json/detail/save.cpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/array.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/boolean.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/config.h"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/stdlib_conversions.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/document.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/null.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/number.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/object.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/status_code.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/string.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/value.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/array_data.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/boolean_data.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/load.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/number_data.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/object_data.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/save.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/string_data.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/value_data.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json.h"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json.hpp"
                                       "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/json/visibility.h")

add_library("deep::json" ALIAS "library.deep.json")

add_dependencies("module.deep.base" "library.deep.json")

set_target_properties("library.deep.json" PROPERTIES EXPORT_NAME "deep::json")
set_target_properties("library.deep.json" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.json" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.json" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.json" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.json" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.json" PROPERTIES OUTPUT_NAME "deep-json${_major_version}")
    set_target_properties("library.deep.json" PROPERTIES OUTPUT_NAME_DEBUG "deep-json${_major_version}d")
    set_target_properties("library.deep.json" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-json")
    set_target_properties("library.deep.json" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-jsond")
else()
    set_target_properties("library.deep.json" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.json" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.json" PROPERTIES OUTPUT_NAME "deep-json")
endif()

target_compile_definitions("library.deep.json" PRIVATE "DEEPBASE_JSON_BEING_BUILD")
target_compile_definitions("library.deep.json" PUBLIC "DEEPBASE_JSON_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_definitions("library.deep.json" PRIVATE NOMINMAX)
endif()

target_include_directories("library.deep.json" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.json" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.json" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/json/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/json/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_JSON"
                        "-DINCLUDE_GUARD_MACRO=DEEP_JSON_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.json"
        EXPORT "deep-json-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/array.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/boolean.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/stdlib_conversions.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/document.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/null.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/number.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/object.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/status_code.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/string.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/value.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/json/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/json)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/array_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/boolean_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/load.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/number_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/object_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/save.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/string_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json/detail/value_data.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/json/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/json.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-json")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-json-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-json-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-json-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-json-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-json-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-json-targets" FILE "deep-json-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

target_link_libraries("library.deep.json" PUBLIC deep::core)
target_include_directories("library.deep.json" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bundled/rapidjson/include")
