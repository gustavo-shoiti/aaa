cmake_minimum_required(VERSION 3.17)

project("deep-base")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake/modules")

include(sgbsys-module)
include(GNUInstallDirs)
include(CTest)

sgbsys_module_register("deep" "base" WITHOUT_SCOPE MAIN_LIBRARY "core")

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_EXTENSIONS FALSE)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_subdirectory("src")
add_subdirectory("third_party")
add_subdirectory("tests")
