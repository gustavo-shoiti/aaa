
####### Expanded from @PACKAGE_INIT@ by configure_package_config_file() #######
####### Any changes to this file will be overwritten by the next CMake run ####
####### The input file was deep-launcher-curl-config.cmake.in                            ########

get_filename_component(PACKAGE_PREFIX_DIR "${CMAKE_CURRENT_LIST_DIR}/../../../" ABSOLUTE)

macro(set_and_check _var _file)
  set(${_var} "${_file}")
  if(NOT EXISTS "${_file}")
    message(FATAL_ERROR "File or directory ${_file} referenced by variable ${_var} does not exist !")
  endif()
endmacro()

macro(check_required_components _NAME)
  foreach(comp ${${_NAME}_FIND_COMPONENTS})
    if(NOT ${_NAME}_${comp}_FOUND)
      if(${_NAME}_FIND_REQUIRED_${comp})
        set(${_NAME}_FOUND FALSE)
      endif()
    endif()
  endforeach()
endmacro()

####################################################################################

include(CMakeFindDependencyMacro)

find_dependency(deep-core REQUIRED)
find_dependency(deep-launcher REQUIRED)

if("${CMAKE_VERSION}" VERSION_LESS "3.17")
    if(WIN32)
        find_package(CURL CONFIG REQUIRED)
    else()
        find_package(CURL REQUIRED)

        if("${CMAKE_VERSION}" VERSION_LESS "3.12")
            add_library(CURL::libcurl UNKNOWN IMPORTED)

            set_target_properties(CURL::libcurl PROPERTIES INTERFACE_INCLUDE_DIRECTORIES "${CURL_INCLUDE_DIRS}")
            set_target_properties(CURL::libcurl PROPERTIES IMPORTED_LINK_INTERFACE_LANGUAGES "C" IMPORTED_LOCATION "${CURL_LIBRARIES}")
        endif()
    endif()
else()
    find_package(CURL REQUIRED)
endif()

include("${CMAKE_CURRENT_LIST_DIR}/deep-launcher-curl-targets.cmake")
