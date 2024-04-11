cmake_minimum_required(VERSION 3.17)

project("deep-base")

include(CMakeDependentOption)
cmake_dependent_option(BUILD_STATIC_LIBS "Build static libs" ON "NOT BUILD_SHARED_LIBS" OFF)
if(BUILD_STATIC_LIBS)
    set(LIB_TYPE STATIC)
else()
    set(LIB_TYPE SHARED)
endif()

if(WIN32)
  if("${CMAKE_SIZEOF_VOID_P}" STREQUAL "8")
    get_filename_component(SGPKG_CMAKE_SCRIPTS_PATH "[HKEY_LOCAL_MACHINE\\SOFTWARE\\SG Sistemas\\cmake-scripts;sgpkg-cmake-scripts-amd64]" ABSOLUTE CACHE)
  else()
    get_filename_component(SGPKG_CMAKE_SCRIPTS_PATH "[HKEY_LOCAL_MACHINE\\SOFTWARE\\SG Sistemas\\cmake-scripts;sgpkg-cmake-scripts-x86]" ABSOLUTE CACHE)
  endif()
  list(APPEND CMAKE_MODULE_PATH "${SGPKG_CMAKE_SCRIPTS_PATH}" "${SGPKG_CMAKE_SCRIPTS_PATH}/modules")
elseif (UNIX)
  list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake" "${CMAKE_CURRENT_SOURCE_DIR}/third_party/cmake/modules")
else()
  message(FATAL_ERROR "Sistema operacional ainda não suportado")
endif()

include(sgbsys-module)
include(GNUInstallDirs)
include(CTest)

if(MSVC)
    foreach(t EXE MODULE SHARED)
        string(TOUPPER "${CMAKE_${t}_LINKER_FLAGS}" _upper_flags)

        if(NOT "${_upper_flags}" MATCHES "/MANIFEST:NO")
            set("CMAKE_${t}_LINKER_FLAGS" "${CMAKE_${t}_LINKER_FLAGS} /MANIFEST:NO")
        endif()
    endforeach()
endif()

sgbsys_module_register("deep" "base" WITHOUT_SCOPE MAIN_LIBRARY "core")

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_EXTENSIONS FALSE)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

add_subdirectory("src")

if(UNIX)
    add_subdirectory("third_party")
    add_subdirectory("tests")
endif()
