#
# Funções utilizadas na detecção de recursos do C++ disponiveis
#

get_filename_component(__deepfw_internalvar_DETECTION_DIR "${CMAKE_CURRENT_LIST_FILE}" PATH)

function(__deepfw_internalfunc_cxx_test_gcc_standard_flag _success _macro_value _flag)
    set(__deepfw_localvar_TEST_BINARY "${CMAKE_BINARY_DIR}/cxx_detection/cxx_standard_detection.bin")

    try_compile(__deepfw_localvar_COMPILE_RESULT "${CMAKE_BINARY_DIR}"
                                                 "${__deepfw_internalvar_DETECTION_DIR}/cxx_standard_detection.cpp"
                                                 CMAKE_FLAGS "-DCOMPILE_DEFINITIONS:STRING=${_flag}"
                                                 COPY_FILE "${__deepfw_localvar_TEST_BINARY}")

    set(${_success} FALSE PARENT_SCOPE)

    if(${__deepfw_localvar_COMPILE_RESULT})
        file(STRINGS ${__deepfw_localvar_TEST_BINARY} __deepfw_localvar_STDINFO_LIST REGEX "##DEEPFW_STDINFO:" NO_HEX_CONVERSION)

        foreach(__deepfw_localvar_STDINFO ${__deepfw_localvar_STDINFO_LIST})
            set(__deepfw_localvar_STDINFO_REGEX "##DEEPFW_STDINFO:([0-9]+)L?##")

            if(${__deepfw_localvar_STDINFO} MATCHES ${__deepfw_localvar_STDINFO_REGEX})
                string(REGEX REPLACE ${__deepfw_localvar_STDINFO_REGEX} "\\1" __deepfw_localvar_MACRO_VALUE "${__deepfw_localvar_STDINFO}")

                set(${_macro_value} ${__deepfw_localvar_MACRO_VALUE} PARENT_SCOPE)
                set(${_success} TRUE PARENT_SCOPE)
            endif()
        endforeach()
    endif()
endfunction()

function(__deepfw_internalfunc_cxx_gcc_get_standard_flag _std _supported _experimental _flag)
    #
    # Ler CMP0054
    #
    string(COMPARE EQUAL "${_std}" "C++98" __deepfw_localvar_IS_CXX98)
    string(COMPARE EQUAL "${_std}" "C++03" __deepfw_localvar_IS_CXX03)
    string(COMPARE EQUAL "${_std}" "C++11" __deepfw_localvar_IS_CXX11)
    string(COMPARE EQUAL "${_std}" "C++14" __deepfw_localvar_IS_CXX14)
    string(COMPARE EQUAL "${_std}" "C++17" __deepfw_localvar_IS_CXX17)

    if(${__deepfw_localvar_IS_CXX98})
        set(__deepfw_localvar_STD_FLAG "-std=c++98")
        set(__deepfw_localvar_EXPECTED_MACRO_VALUE "199711")
    elseif(${__deepfw_localvar_IS_CXX03})
        set(__deepfw_localvar_STD_FLAG "-std=c++03")
        set(__deepfw_localvar_EXPECTED_MACRO_VALUE "199711")
    elseif(${__deepfw_localvar_IS_CXX11})
        set(__deepfw_localvar_STD_FLAG "-std=c++11")
        set(__deepfw_localvar_STD_FLAG_EXPERIMENTAL "-std=c++0x")
        set(__deepfw_localvar_EXPECTED_MACRO_VALUE "201103")
    elseif(${__deepfw_localvar_IS_CXX14})
        set(__deepfw_localvar_STD_FLAG "-std=c++14")
        set(__deepfw_localvar_STD_FLAG_EXPERIMENTAL "-std=c++1y")
        set(__deepfw_localvar_EXPECTED_MACRO_VALUE "201402")
    elseif(${__deepfw_localvar_IS_CXX17})
        #
        # TODO: Quando o C++17 for finalizado, será definido um valor para a macro __cplusplus.
        #       Quando isso acontecer o código abaixo deve ser substituido pelo
        #       codigo comentado (depois de especificar o valor correto na
        #       variavel __deepfw_localvar_STD_MACRO_VALUE)
        #
        # set(__deepfw_localvar_STD_FLAG "-std=c++17")
        # set(__deepfw_localvar_STD_FLAG_EXPERIMENTAL "-std=c++1z")
        # set(__deepfw_localvar_STD_MACRO_VALUE "????")
        #

        set(__deepfw_localvar_STD_FLAG "-std=c++1z")
        set(__deepfw_localvar_STD_FLAG_ALWAYS_EXPERIMENTAL TRUE)
    else()
        message(FATAL_ERROR "This function is not implemented for ${_std}")
    endif()

    set(${_flag} "NOTFOUND" PARENT_SCOPE)
    set(${_supported} FALSE PARENT_SCOPE)
    set(${_experimental} FALSE PARENT_SCOPE)
    set(__deepfw_localvar_SUPPORT_FINAL_FLAG FALSE)

    __deepfw_internalfunc_cxx_test_gcc_standard_flag(__deepfw_localvar_IS_SUPPORTED __deepfw_localvar_MACRO_VALUE ${__deepfw_localvar_STD_FLAG})

    if(${__deepfw_localvar_IS_SUPPORTED})
        #
        # Antes da versão 4.7.0 o GCC definia o valor 1 para a macro __cplusplus (https://gcc.gnu.org/bugzilla/show_bug.cgi?id=1773)
        #
        if(NOT (${CMAKE_CXX_COMPILER_VERSION} VERSION_LESS "4.7.0"))
            #
            # A expressão deste if() só deve ser false para as versões do C++
            # não tiverem sido finalizadas.
            #
            if(DEFINED __deepfw_localvar_EXPECTED_MACRO_VALUE)
                string(COMPARE EQUAL "${__deepfw_localvar_EXPECTED_MACRO_VALUE}" "${__deepfw_localvar_MACRO_VALUE}" __deepfw_localvar_VALID_MACRO_VALUE)

                if(${__deepfw_localvar_VALID_MACRO_VALUE})
                    set(__deepfw_localvar_SUPPORT_FINAL_FLAG TRUE)
                endif()
            else()
                set(__deepfw_localvar_SUPPORT_FINAL_FLAG TRUE)
            endif()
        else()
            set(__deepfw_localvar_SUPPORT_FINAL_FLAG TRUE)
        endif()
    endif()

    if(${__deepfw_localvar_SUPPORT_FINAL_FLAG})
        set(${_flag} ${__deepfw_localvar_STD_FLAG} PARENT_SCOPE)
        set(${_supported} TRUE PARENT_SCOPE)

        if(${__deepfw_localvar_STD_FLAG_ALWAYS_EXPERIMENTAL})
            set(${_experimental} TRUE PARENT_SCOPE)
        else()
            set(${_experimental} FALSE PARENT_SCOPE)
        endif()
    elseif(DEFINED __deepfw_localvar_STD_FLAG_EXPERIMENTAL)
        __deepfw_internalfunc_cxx_test_gcc_standard_flag(__deepfw_localvar_IS_SUPPORTED __deepfw_localvar_MACRO_VALUE ${__deepfw_localvar_STD_FLAG_EXPERIMENTAL})

        if(${__deepfw_localvar_IS_SUPPORTED})
            set(${_flag} ${__deepfw_localvar_STD_FLAG_EXPERIMENTAL} PARENT_SCOPE)
            set(${_supported} TRUE PARENT_SCOPE)
            set(${_experimental} TRUE PARENT_SCOPE)
        endif()
    endif()
endfunction()

function(deepfw_cxx_get_standard_flag _std _supported _experimental _flag)
    #
    # Ler CMP0054
    #
    string(COMPARE EQUAL "${CMAKE_CXX_COMPILER_ID}" "GNU" __deepfw_localvar_IS_GCC)

    if(${__deepfw_localvar_IS_GCC})
        __deepfw_internalfunc_cxx_gcc_get_standard_flag(${_std} __deepfw_localvar_IS_SUPPORTED __deepfw_localvar_IS_EXPERIMENTAL __deepfw_localvar_FLAG)
    else()
        message(FATAL_ERROR "This function is not implemented for ${CMAKE_CXX_COMPILER_ID}")
    endif()

    set(${_flag} ${__deepfw_localvar_FLAG} PARENT_SCOPE)
    set(${_supported} ${__deepfw_localvar_IS_SUPPORTED} PARENT_SCOPE)
    set(${_experimental} ${__deepfw_localvar_IS_EXPERIMENTAL} PARENT_SCOPE)
endfunction()

function(deepfw_cxx_get_feature_list _supported_features _std_flag)
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "rvalue_reference")
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "reference_qualifiers")
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "defaulted_deleted_functions")
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "nullptr")
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "noexcept")
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "constexpr")
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "relaxed_constexpr")
    list(APPEND __deepfw_localvar_FEATURE_TEST_LIST "lambda_constexpr")

    foreach(_feature ${__deepfw_localvar_FEATURE_TEST_LIST})
        try_compile(__deepfw_localvar_COMPILE_RESULT "${CMAKE_BINARY_DIR}"
                                                     "${__deepfw_internalvar_DETECTION_DIR}/cxx_feature_${_feature}.cpp"
                                                     CMAKE_FLAGS "-DCOMPILE_DEFINITIONS:STRING=${_std_flag}" OUTPUT_VARIABLE ahdksahkhdsahdashkdhdas)

        if(__deepfw_localvar_COMPILE_RESULT)
            list(APPEND __deepfw_localvar_SUPPORTED_FEATURES ${_feature})
        endif()
    endforeach()

    set(${_supported_features} ${__deepfw_localvar_SUPPORTED_FEATURES} PARENT_SCOPE)
endfunction()
