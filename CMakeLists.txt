cmake_minimum_required(VERSION 3.5 FATAL_ERROR)

set(DEEPFW_VERSION_MAJOR 0)
set(DEEPFW_VERSION_MINOR 0)
set(DEEPFW_VERSION_PATCH 1)
set(DEEPFW_VERSION_STATUS dev)

project(deepfw VERSION ${DEEPFW_VERSION_MAJOR}.${DEEPFW_VERSION_MINOR}.${DEEPFW_VERSION_PATCH})

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH}
                      "${CMAKE_SOURCE_DIR}/cmake"
                      "${CMAKE_SOURCE_DIR}/cmake/shared_scripts"
                      "${CMAKE_SOURCE_DIR}/cmake/shared_scripts/modules")

include(deep_cxx_detection)

#
# Pode parecer estranho tentar utilizar o C++14 caso o C++11 não
# esteja disponível, mas isso faz sentido para compiladores como o MSVC que começou a ter
# suporte completo ao C++11 somente depois de ter suporte ao C++14 sem permitir
# desabilitar os recursos do C++14
#
deep_cxx_set_standard_version("11" FALLBACK "14")

set(DEEP_LIBRARY_PREFIX "deepfw-")

option(DEEP_BUILD_SHARED_LIBS "Build shared libraries" ON)
option(DEEP_BUILD_STATIC_LIBS "Build static libraries" ON)

add_subdirectory(core)
add_subdirectory(cryptography)
add_subdirectory(xml)
