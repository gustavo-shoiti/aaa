include(CMakeParseArguments)

function(__deepfw_internalfunction_library_add_impl _target_name)
    cmake_parse_arguments(__deepfw_localvar_ARG "" "OUTPUT_NAME" "DEFINITIONS" ${ARGN})

    target_compile_definitions(${_target_name} PRIVATE ${__deepfw_localvar_ARG_DEFINITIONS})

    #
    # Ler CMP0054
    #
    string(COMPARE EQUAL "${CMAKE_CXX_COMPILER_ID}" "GNU" __deepfw_localvar_IS_GCC)

    if(${__deepfw_localvar_IS_GCC})
        set(__deepfw_localvar_WARNING_FLAGS "-Werror -Wall -Wextra")
    endif()

    set_target_properties(${_target_name} PROPERTIES OUTPUT_NAME ${__deepfw_localvar_ARG_OUTPUT_NAME})
    set_target_properties(${_target_name} PROPERTIES COMPILE_FLAGS "${DEEPFW_CXX_STANDARD_FLAG} ${__deepfw_localvar_WARNING_FLAGS}")
endfunction()

function(__deepfw_internalfunction_library_add_static_impl _target_name _target_macro)
    cmake_parse_arguments(__deepfw_localvar_ARG "" "" "SOURCES;HEADERS" ${ARGN})

    set(__deepfw_localvar_COMPILER_DEFINITIONS DEEPFW_STATIC_LIBRARY=1 ${_target_macro}=1)

    add_library(${_target_name} STATIC ${__deepfw_localvar_ARG_SOURCES} ${__deepfw_localvar_ARG_HEADERS})

    __deepfw_internalfunction_library_add_impl(${_target_name} DEFINITIONS ${__deepfw_localvar_COMPILER_DEFINITIONS} ${__deepfw_localvar_ARG_UNPARSED_ARGUMENTS})
endfunction()

function(__deepfw_internalfunction_library_add_shared_impl _target_name _target_macro)
    cmake_parse_arguments(__deepfw_localvar_ARG "" "" "SOURCES;HEADERS" ${ARGN})

    set(__deepfw_localvar_COMPILER_DEFINITIONS DEEPFW_SHARED_LIBRARY=1 ${_target_macro}=1)

    add_library(${_target_name} SHARED ${__deepfw_localvar_ARG_SOURCES} ${__deepfw_localvar_ARG_HEADERS})
    set_target_properties(${_target_name} PROPERTIES DEFINE_SYMBOL "") # Não definir a macro ${_name}_EXPORT

    __deepfw_internalfunction_library_add_impl(${_target_name} DEFINITIONS ${__deepfw_localvar_COMPILER_DEFINITIONS} ${__deepfw_localvar_ARG_UNPARSED_ARGUMENTS})
endfunction()

function(__deepfw_internalfunction_library_get_static_target _name _is_found _target_name)
    set(__deepfw_localvar_TARGET_NAME "${_name}_static")

    if(TARGET ${__deepfw_localvar_TARGET_NAME})
        set(__deepfw_localvar_TARGET_FOUND TRUE)
    else()
        set(__deepfw_localvar_TARGET_FOUND FALSE)
    endif()

    set(${_is_found} ${__deepfw_localvar_TARGET_FOUND} PARENT_SCOPE)
    set(${_target_name} ${__deepfw_localvar_TARGET_NAME} PARENT_SCOPE)
endfunction()

function(__deepfw_internalfunction_library_get_shared_target _name _is_found _target_name)
    set(__deepfw_localvar_TARGET_NAME "${_name}_shared")

    if(TARGET ${__deepfw_localvar_TARGET_NAME})
        set(__deepfw_localvar_TARGET_FOUND TRUE)
    else()
        set(__deepfw_localvar_TARGET_FOUND FALSE)
    endif()

    set(${_is_found} ${__deepfw_localvar_TARGET_FOUND} PARENT_SCOPE)
    set(${_target_name} ${__deepfw_localvar_TARGET_NAME} PARENT_SCOPE)
endfunction()

function(deepfw_library_add _name)
    cmake_parse_arguments(__deepfw_localvar_ARG "" "OUTPUT_NAME" "" ${ARGN})

    if(NOT __deepfw_localvar_ARG_OUTPUT_NAME)
        set(__deepfw_localvar_ARG_OUTPUT_NAME "deepfw-${_name}")
    endif()

    string(MAKE_C_IDENTIFIER "DEEPFW_BUILDING_${_name}" __deepfw_localvar_BUILDING_LIBRARY_MACRO)
    string(TOUPPER "${__deepfw_localvar_BUILDING_LIBRARY_MACRO}" __deepfw_localvar_BUILDING_LIBRARY_MACRO)

    if((NOT DEEPFW_BUILD_SHARED_LIBS) AND (NOT DEEPFW_BUILD_STATIC_LIBS))
        message(FATAL_ERROR "At least one mode (static or shared) must be enabled in order to build the libraries")
    endif()

    __deepfw_internalfunction_library_get_static_target(${_name} __deepfw_localvar_STATIC_TARGET_FOUND __deepfw_localvar_STATIC_TARGET_NAME)
    __deepfw_internalfunction_library_get_shared_target(${_name} __deepfw_localvar_SHARED_TARGET_FOUND __deepfw_localvar_SHARED_TARGET_NAME)

    if(__deepfw_localvar_STATIC_TARGET_FOUND OR __deepfw_localvar_SHARED_TARGET_FOUND)
        message(FATAL_ERROR "The library ${_name} is already defined")
    endif()

    if(DEEPFW_BUILD_SHARED_LIBS)
        __deepfw_internalfunction_library_add_shared_impl("${__deepfw_localvar_SHARED_TARGET_NAME}"
                                                          "${__deepfw_localvar_BUILDING_LIBRARY_MACRO}"
                                                          "OUTPUT_NAME;${__deepfw_localvar_ARG_OUTPUT_NAME}"
                                                          ${__deepfw_localvar_ARG_UNPARSED_ARGUMENTS})
    endif()

    if(DEEPFW_BUILD_STATIC_LIBS)
        __deepfw_internalfunction_library_add_static_impl("${__deepfw_localvar_STATIC_TARGET_NAME}"
                                                          "${__deepfw_localvar_BUILDING_LIBRARY_MACRO}"
                                                          "OUTPUT_NAME;${__deepfw_localvar_ARG_OUTPUT_NAME}"
                                                          ${__deepfw_localvar_ARG_UNPARSED_ARGUMENTS})
    endif()
endfunction()

function(deepfw_library_add_include_dir _name _incdir _visibility)
    #
    # Ler CMP0054
    #
    string(COMPARE EQUAL "${_visibility}" "PUBLIC" __deepfw_localvar_PUBLIC_VISIBILITY)
    string(COMPARE EQUAL "${_visibility}" "PRIVATE" __deepfw_localvar_PRIVATE_VISIBILITY)

    if(__deepfw_localvar_PUBLIC_VISIBILITY)
        list(APPEND __deepfw_localvar_VISIBILITY_LIST "PUBLIC")
        list(APPEND __deepfw_localvar_VISIBILITY_LIST "INTERFACE")
    elseif(__deepfw_localvar_PRIVATE_VISIBILITY)
        list(APPEND __deepfw_localvar_VISIBILITY_LIST "PRIVATE")
    else()
        message(FATAL_ERROR "The visibility parameter must be PUBLIC or PRIVATE")
    endif()

    __deepfw_internalfunction_library_get_static_target(${_name} __deepfw_localvar_STATIC_TARGET_FOUND __deepfw_localvar_STATIC_TARGET_NAME)
    __deepfw_internalfunction_library_get_shared_target(${_name} __deepfw_localvar_SHARED_TARGET_FOUND __deepfw_localvar_SHARED_TARGET_NAME)

    if((NOT __deepfw_localvar_STATIC_TARGET_FOUND) AND (NOT __deepfw_localvar_SHARED_TARGET_FOUND))
        message(FATAL_ERROR "Library not found: ${_name}")
    endif()

    if(__deepfw_localvar_STATIC_TARGET_FOUND)
        list(APPEND __deepfw_localvar_TARGET_LIST "${__deepfw_localvar_STATIC_TARGET_NAME}")
    endif()

    if(__deepfw_localvar_SHARED_TARGET_FOUND)
        list(APPEND __deepfw_localvar_TARGET_LIST "${__deepfw_localvar_SHARED_TARGET_NAME}")
    endif()

    foreach(_cm_vis ${__deepfw_localvar_VISIBILITY_LIST})
        foreach(_tgt ${__deepfw_localvar_TARGET_LIST})
            target_include_directories("${_tgt}" "${_cm_vis}" "${_incdir}")
        endforeach()
    endforeach()
endfunction()

function(deepfw_library_add_dependency _name _dep _visibility)
    __deepfw_internalfunction_library_get_static_target(${_name} __deepfw_localvar_STATIC_TARGET_FOUND __deepfw_localvar_STATIC_TARGET_NAME)
    __deepfw_internalfunction_library_get_shared_target(${_name} __deepfw_localvar_SHARED_TARGET_FOUND __deepfw_localvar_SHARED_TARGET_NAME)

    if((NOT __deepfw_localvar_STATIC_TARGET_FOUND) AND (NOT __deepfw_localvar_SHARED_TARGET_FOUND))
        message(FATAL_ERROR "Library not found: ${_name}")
    endif()

    __deepfw_internalfunction_library_get_static_target(${_dep} __deepfw_localvar_STATIC_DEP_FOUND __deepfw_localvar_STATIC_DEP_NAME)
    __deepfw_internalfunction_library_get_shared_target(${_dep} __deepfw_localvar_SHARED_DEP_FOUND __deepfw_localvar_SHARED_DEP_NAME)

    if(__deepfw_localvar_STATIC_TARGET_FOUND)
        if(__deepfw_localvar_STATIC_DEP_FOUND)
            target_link_libraries("${__deepfw_localvar_STATIC_TARGET_NAME}" "${_visibility}" "${__deepfw_localvar_STATIC_DEP_NAME}")
        elseif(__deepfw_localvar_SHARED_DEP_FOUND)
            target_link_libraries("${__deepfw_localvar_STATIC_TARGET_NAME}" "${_visibility}" "${__deepfw_localvar_SHARED_DEP_NAME}")
        else()
            message(FATAL_ERROR "Dependency not found: ${_dep}")
        endif()
    endif()

    if(__deepfw_localvar_SHARED_TARGET_FOUND)
        if(__deepfw_localvar_SHARED_DEP_FOUND)
            target_link_libraries("${__deepfw_localvar_SHARED_TARGET_NAME}" "${_visibility}" "${__deepfw_localvar_SHARED_DEP_NAME}")
        elseif(__deepfw_localvar_STATIC_DEP_FOUND)
            target_link_libraries("${__deepfw_localvar_SHARED_TARGET_NAME}" "${_visibility}" "${__deepfw_localvar_STATIC_DEP_NAME}")
        else()
            message(FATAL_ERROR "Dependency not found: ${_dep}")
        endif()
    endif()
endfunction()
