include(CMakeParseArguments)

function(__deepfw_internalfunction_library_add_impl _target_name)
    cmake_parse_arguments(__deepfw_localvar_ARG "" "OUTPUT_NAME" "DEFINITIONS" ${ARGN})

    target_compile_definitions(${_target_name} PRIVATE ${__deepfw_localvar_ARG_DEFINITIONS})
    set_target_properties(${_target_name} PROPERTIES OUTPUT_NAME ${__deepfw_localvar_ARG_OUTPUT_NAME})
    set_target_properties(${_target_name} PROPERTIES COMPILE_FLAGS ${DEEPFW_CXX_STANDARD_FLAG})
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

function(deepfw_library_add _name)
    cmake_parse_arguments(__deepfw_localvar_ARG "" "OUTPUT_NAME" "" ${ARGN})

    if(NOT __deepfw_localvar_ARG_OUTPUT_NAME)
        set(__deepfw_localvar_ARG_OUTPUT_NAME "${_name}")
    endif()

    string(MAKE_C_IDENTIFIER "DEEPFW_BUILDING_${_name}" __deepfw_localvar_BUILDING_LIBRARY_MACRO)
    string(TOUPPER "${__deepfw_localvar_BUILDING_LIBRARY_MACRO}" __deepfw_localvar_BUILDING_LIBRARY_MACRO)

    if((NOT DEEPFW_BUILD_SHARED_LIBS) AND (NOT DEEPFW_BUILD_STATIC_LIBS))
        message(FATAL_ERROR "At least one mode (static or shared) must be enabled in order to build the libraries")
    endif()

    if(DEEPFW_BUILD_SHARED_LIBS)
        __deepfw_internalfunction_library_add_shared_impl("${_name}_shared" "${__deepfw_localvar_BUILDING_LIBRARY_MACRO}" "OUTPUT_NAME;${__deepfw_localvar_ARG_OUTPUT_NAME}" ${ARGN})
    endif()

    if(DEEPFW_BUILD_STATIC_LIBS)
        __deepfw_internalfunction_library_add_static_impl("${_name}_static" "${__deepfw_localvar_BUILDING_LIBRARY_MACRO}" "OUTPUT_NAME;${__deepfw_localvar_ARG_OUTPUT_NAME}" ${ARGN})
    endif()
endfunction()
