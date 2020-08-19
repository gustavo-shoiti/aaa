#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

include(GNUInstallDirs)
include(sgbsys-version)
include(sgbsys-vcs)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.core" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/binary_encoding.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/byte_array.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/date.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/datetime.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/decimal.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/integral.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/optional.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/stopwatch.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/string_converter.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/text_formatter.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/time.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/version.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/detail/binary_encoding_algorithms.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/detail/byte_array_data.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/detail/binary_encoding_algorithms/base64.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/detail/binary_encoding_algorithms/hex.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/result/argument.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/result/category.cpp"
                                       "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/core/result/stack.cpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/adjust_integral.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/binary_encoding.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/byte_array.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/compiler_detection.h"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/config.h"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/date.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/datetime.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/decimal.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/double_linked_list.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/flags.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/functional.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/integral.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/math.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/old_pimpl.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/optional.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/pimpl.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/processor_detection.h"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/propagate_const.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/show_message_and_exit.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/static_storage.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/stopwatch.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/string_converter.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/string_view.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/system_detection.h"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/text_formatter.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/time.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/type_traits.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/utility.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/variant.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/version.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/binary_encoding_algorithms.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/byte_array_data.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/datetime.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/integral_traits.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/binary_encoding_algorithms/base64.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/binary_encoding_algorithms/hex.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/argument.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/category.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/code.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/stack.hpp"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core.h"
                                       "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core.hpp"
                                       "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/visibility.h"
                                       "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/version_info.h")

add_library("deep::core" ALIAS "library.deep.core")

add_dependencies("module.deep.base" "library.deep.core")

set_target_properties("library.deep.core" PROPERTIES EXPORT_NAME "deep::core")
set_target_properties("library.deep.core" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.core" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.core" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.core" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.core" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.core" PROPERTIES OUTPUT_NAME "deep-core${_major_version}")
    set_target_properties("library.deep.core" PROPERTIES OUTPUT_NAME_DEBUG "deep-core${_major_version}d")
    set_target_properties("library.deep.core" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-core")
    set_target_properties("library.deep.core" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-cored")
else()
    set_target_properties("library.deep.core" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.core" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.core" PROPERTIES OUTPUT_NAME "deep-core")
endif()

target_compile_definitions("library.deep.core" PRIVATE "DEEPBASE_CORE_BEING_BUILD")
target_compile_definitions("library.deep.core" PUBLIC "DEEPBASE_CORE_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.core" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.core" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.core" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.core" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.core" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.core" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_CORE"
                        "-DINCLUDE_GUARD_MACRO=DEEP_CORE_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Version information
#
sgbsys_vcs_detect(_vcs_type _metadata_file _vcs_program "${CMAKE_CURRENT_SOURCE_DIR}")

unset(_script_args)
unset(_dependencies)

if(NOT "${_vcs_type}" STREQUAL "")
    list(APPEND _script_args "-DVCS_TYPE=${_vcs_type}")
    list(APPEND _script_args "-DVCS_PROGRAM=${_vcs_program}")
    list(APPEND _script_args "-DREPOSITORY_DIRECTORY=${CMAKE_CURRENT_SOURCE_DIR}")

    list(APPEND _dependencies "${_metadata_file}")
endif()

list(APPEND _script_args "-DMAJOR_VERSION_NUMBER=${_major_version}")
list(APPEND _script_args "-DMINOR_VERSION_NUMBER=${_minor_version}")
list(APPEND _script_args "-DPATCH_VERSION_NUMBER=${_patch_version}")
list(APPEND _script_args "-DVERSION_STATUS=${_status_version}")
list(APPEND _script_args "-DMACRO_PREFIX=DEEPBASE")
list(APPEND _script_args "-DINCLUDE_GUARD_MACRO=DEEP_CORE_VERSIONINFO_H_INCLUDED")
list(APPEND _script_args "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/version_info.h")
list(APPEND _script_args "-P")
list(APPEND _script_args "${SGBSYS_CMAKE_SCRIPTS_DIR}/version-header-generator.cmake")

list(APPEND _dependencies "${SGBSYS_ROOT_DIRECTORY}/VERSION")
list(APPEND _dependencies "${SGBSYS_CMAKE_SCRIPTS_DIR}/version-header-generator.cmake")

add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/version_info.h"
                   COMMAND "${CMAKE_COMMAND}" ARGS ${_script_args}
                   DEPENDS ${_dependencies})

#
# Install
#
install(TARGETS "library.deep.core"
        EXPORT "deep-core-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/adjust_integral.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/binary_encoding.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/byte_array.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/compiler_detection.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/date.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/datetime.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/decimal.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/double_linked_list.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/flags.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/functional.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/integral.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/math.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/old_pimpl.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/optional.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/pimpl.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/processor_detection.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/propagate_const.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/show_message_and_exit.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/static_storage.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/stopwatch.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/string_converter.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/string_view.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/system_detection.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/text_formatter.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/time.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/type_traits.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/utility.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/variant.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/version.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/visibility.h"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/core/version_info.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/core)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/binary_encoding_algorithms.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/byte_array_data.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/datetime.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/integral_traits.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/core/detail)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/binary_encoding_algorithms/base64.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/detail/binary_encoding_algorithms/hex.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/core/detail/binary_encoding_algorithms)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/argument.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/category.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/code.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core/result/stack.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/core/result)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/core.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-core")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-core-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-core-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-core-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-core-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-core-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-core-targets" FILE "deep-core-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")
