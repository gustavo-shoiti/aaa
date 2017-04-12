cmake_minimum_required(VERSION 2.8)

set(DEEPFW_VERSION_MAJOR 0)
set(DEEPFW_VERSION_MINOR 0)
set(DEEPFW_VERSION_PATCH 1)
set(DEEPFW_VERSION_STATUS dev)

# O parametro VERSION foi adicionado somente no CMake 3.0 (ler documentação da POLICY CMP0048)
if(POLICY CMP0048)
    cmake_policy(SET CMP0048 NEW)
    set(__deepfw_cmakecompat_PROJECT_VERSION VERSION ${DEEPFW_VERSION_MAJOR}.${DEEPFW_VERSION_MINOR}.${DEEPFW_VERSION_PATCH})
else()
    set(VERSION ${DEEPFW_VERSION_MAJOR}.${DEEPFW_VERSION_MINOR}.${DEEPFW_VERSION_PATCH})
endif()

project(deepframework ${__deepfw_cmakecompat_PROJECT_VERSION})

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH}
                      "${CMAKE_SOURCE_DIR}/cmake"
                      "${CMAKE_SOURCE_DIR}/cmake/modules")

include(deepfw_cxx_detection)

if(NOT DEFINED DEEPFW_CXX_STANDARD_FLAG)
    message(STATUS "Detecting C++ standard version...")

    foreach(_std "C++11" "C++03" "C++98")
        deepfw_cxx_get_standard_flag(${_std} __deepfw_localvar_IS_SUPPORTED __deepfw_localvar_IS_EXPERIMENTAL __deepfw_localvar_COMPILER_FLAG)

        if(__deepfw_localvar_IS_SUPPORTED AND __deepfw_localvar_IS_EXPERIMENTAL)
            message(WARNING "Ignoring experimental ${_std} support")
        elseif(__deepfw_localvar_IS_SUPPORTED)
            message(STATUS "Detected ${_std} support (compiler flag: ${__deepfw_localvar_COMPILER_FLAG})")
            set(DEEPFW_CXX_STANDARD_FLAG "${__deepfw_localvar_COMPILER_FLAG}" CACHE STRING "C++ compiler standard flag" FORCE)
            break()
        endif()
    endforeach()
endif()

#if(NOT DEFINED DEEPFW_CXX_SUPPORTED_FEATURES)
#    message(STATUS "Detecting supported C++ features...")
#
#    deepfw_cxx_get_feature_list(__deepfw_localvar_SUPPORTED_FEATURES "${DEEPFW_CXX_STANDARD_FLAG}")
#
#    list(LENGTH __deepfw_localvar_SUPPORTED_FEATURES __deepfw_localvar_FEATURE_COUNT)
#
#    message(STATUS "Detected ${__deepfw_localvar_FEATURE_COUNT} features")
#
#    foreach(_feature ${__deepfw_localvar_SUPPORTED_FEATURES})
#        message(STATUS "    * ${_feature}")
#    endforeach()
#
#    set(DEEPFW_CXX_SUPPORTED_FEATURES ${__deepfw_localvar_SUPPORTED_FEATURES} CACHE STRING "C++ supported features" FORCE)
#endif()

option(DEEPFW_BUILD_SHARED_LIBS "Build shared libraries" ON)
option(DEEPFW_BUILD_STATIC_LIBS "Build static libraries" ON)

add_subdirectory(core)
add_subdirectory(xml)

# https://cmake.org/cmake/help/git-master/manual/cmake-packages.7.html#creating-packages
