#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

include(GNUInstallDirs)
include(sgbsys-version)

sgbsys_version_from_file(_major_version _minor_version _patch_version _status_version "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_library("library.deep.cryptography" SHARED "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/cryptographic_hash.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/cryptographic_system.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/evp_private_key.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/pkcs12.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/result_category.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/x509_certificate.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/detail/openssl/errors.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/detail/openssl/evp_md_ctx.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/detail/openssl/evp_pkey.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/detail/openssl/evp_pkey_type.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/detail/openssl/get_result_status.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/detail/openssl/launcher_support.cpp"
                                               "${SGBSYS_ROOT_SOURCE_DIRECTORY}/lib/cryptography/detail/openssl/x509.cpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/config.h"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/cryptographic_hash.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/cryptographic_system.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/encoding.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/evp_private_key.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/pkcs12.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/result_category.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/x509_certificate.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/errors.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/evp_md_ctx.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/evp_pkey.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/evp_pkey_type.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/get_result_status.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/launcher_support.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/x509.hpp"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography.h"
                                               "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography.hpp"
                                               "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/visibility.h")

add_library("deep::cryptography" ALIAS "library.deep.cryptography")

add_dependencies("module.deep.base" "library.deep.cryptography")

set_target_properties("library.deep.cryptography" PROPERTIES EXPORT_NAME "deep::cryptography")
set_target_properties("library.deep.cryptography" PROPERTIES DEFINE_SYMBOL "")
set_target_properties("library.deep.cryptography" PROPERTIES C_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.cryptography" PROPERTIES CXX_VISIBILITY_PRESET hidden)
set_target_properties("library.deep.cryptography" PROPERTIES VISIBILITY_INLINES_HIDDEN TRUE)

if(WIN32)
    set_target_properties("library.deep.cryptography" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.cryptography" PROPERTIES OUTPUT_NAME "deep-cryptography${_major_version}")
    set_target_properties("library.deep.cryptography" PROPERTIES OUTPUT_NAME_DEBUG "deep-cryptography${_major_version}d")
    set_target_properties("library.deep.cryptography" PROPERTIES ARCHIVE_OUTPUT_NAME "deep-cryptography")
    set_target_properties("library.deep.cryptography" PROPERTIES ARCHIVE_OUTPUT_NAME_DEBUG "deep-cryptographyd")
else()
    set_target_properties("library.deep.cryptography" PROPERTIES VERSION "${_major_version}.${_minor_version}.${_patch_version}")
    set_target_properties("library.deep.cryptography" PROPERTIES SOVERSION "${_major_version}")
    set_target_properties("library.deep.cryptography" PROPERTIES OUTPUT_NAME "deep-cryptography")
endif()

target_compile_definitions("library.deep.cryptography" PRIVATE "DEEPBASE_CRYPTOGRAPHY_BEING_BUILD")
target_compile_definitions("library.deep.cryptography" PUBLIC "DEEPBASE_CRYPTOGRAPHY_DYNAMIC_LIBRARY")

if(MSVC)
    target_compile_options("library.deep.cryptography" PRIVATE "/W4" "/WX")
    target_compile_definitions("library.deep.cryptography" PRIVATE NOMINMAX)
else()
    target_compile_options("library.deep.cryptography" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

target_include_directories("library.deep.cryptography" PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
target_include_directories("library.deep.cryptography" PUBLIC $<BUILD_INTERFACE:${SGBSYS_ROOT_INCLUDE_DIRECTORY}>)
target_include_directories("library.deep.cryptography" PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include>)

#
# Visibility header
#
add_custom_command(OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/visibility.h"
                   COMMAND "${CMAKE_COMMAND}"
                   ARGS "-DOUTPUT_FILE=${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/visibility.h"
                        "-DMACRO_PREFIX=DEEPBASE_CRYPTOGRAPHY"
                        "-DINCLUDE_GUARD_MACRO=DEEP_CRYPTOGRAPHY_VISIBILITY_H_INCLUDED"
                        "-P"
                        "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake"
                   DEPENDS "${SGBSYS_CMAKE_SCRIPTS_DIR}/visibility-header-generator.cmake")

#
# Install
#
install(TARGETS "library.deep.cryptography"
        EXPORT "deep-cryptography-targets"
        RUNTIME DESTINATION "${CMAKE_INSTALL_BINDIR}"
        LIBRARY DESTINATION "${CMAKE_INSTALL_LIBDIR}"
        ARCHIVE DESTINATION "${CMAKE_INSTALL_LIBDIR}")

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/config.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/cryptographic_hash.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/cryptographic_system.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/encoding.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/evp_private_key.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/pkcs12.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/result_category.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/x509_certificate.hpp"
              "${CMAKE_CURRENT_BINARY_DIR}/sgbsys-gen/include/deep/cryptography/visibility.h" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/cryptography)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/errors.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/evp_md_ctx.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/evp_pkey.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/evp_pkey_type.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/get_result_status.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/launcher_support.hpp"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography/detail/openssl/x509.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep/cryptography/detail/openssl)

install(FILES "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography.h"
              "${SGBSYS_ROOT_INCLUDE_DIRECTORY}/deep/cryptography.hpp" DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/deep)

include(CMakePackageConfigHelpers)

if(WIN32)
    set(_cmake_scripts_install_path "cmake")
else()
    set(_cmake_scripts_install_path "${CMAKE_INSTALL_LIBDIR}/cmake/deep-cryptography")
endif()

write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-config-version.cmake
                                 VERSION "${_major_version}.${_minor_version}.${_patch_version}"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file("${CMAKE_CURRENT_SOURCE_DIR}/deep-cryptography-config.cmake.in"
                              "${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-config.cmake"
                              INSTALL_DESTINATION "${_cmake_scripts_install_path}")

install(FILES "${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-config.cmake"
              "${CMAKE_CURRENT_BINARY_DIR}/deep-cryptography-config-version.cmake"
              DESTINATION "${_cmake_scripts_install_path}")

install(EXPORT "deep-cryptography-targets" FILE "deep-cryptography-targets.cmake" DESTINATION "${_cmake_scripts_install_path}")

unset(_cmake_scripts_install_path)

set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${SGBSYS_ROOT_DIRECTORY}/VERSION")

add_subdirectory("xml")

target_link_libraries("library.deep.cryptography" PUBLIC deep::core)
target_link_libraries("library.deep.cryptography" PRIVATE deep::launcher::openssl)
