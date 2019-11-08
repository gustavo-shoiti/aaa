#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#

cmake_minimum_required(VERSION 3.5)

project("deep-base")

add_custom_target("module.deep.base")

include(GNUInstallDirs)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake/modules")

set(SGBSYS_CMAKE_SCRIPTS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake/scripts")
set(SGBSYS_ROOT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
set(SGBSYS_ROOT_SOURCE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/src")
set(SGBSYS_ROOT_INCLUDE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/include")

set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/install-root/${CMAKE_INSTALL_LIBDIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/install-root/${CMAKE_INSTALL_LIBDIR}")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/install-root/${CMAKE_INSTALL_BINDIR}")

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS FALSE)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_subdirectory("src")
add_subdirectory("tests")

add_subdirectory("third_party")
