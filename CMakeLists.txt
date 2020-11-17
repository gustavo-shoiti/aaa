cmake_minimum_required(VERSION 3.16)

project("deep-base")

if(NOT DEEP_DISABLE_CONAN)
	include(${CMAKE_BINARY_DIR}/conanbuildinfo.cmake)
	conan_basic_setup(TARGETS)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake/modules")

include(sgbsys-module)
include(GNUInstallDirs)

if(UNIX)
    include(CTest)
endif()

if(MSVC)
    set(CMAKE_MODULE_LINKER_FLAGS "${CMAKE_MODULE_LINKER_FLAGS} /MANIFEST:NO")
    set(CMAKE_SHARED_LINKER_FLAGS "${CMAKE_SHARED_LINKER_FLAGS} /MANIFEST:NO")
endif()

sgbsys_module_register("deep" "base" WITHOUT_SCOPE MAIN_LIBRARY "core")

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS FALSE)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_subdirectory("src")
add_subdirectory("third_party")

if(UNIX)
    add_subdirectory("tests")
endif()

