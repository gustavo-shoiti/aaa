include(sgbsys-library)
include(sgbsys-warning)

set(DEEP_JSON_HEADERS "array.hpp"
                      "boolean.hpp"
                      "config.h"
                      "document.hpp"
                      "member.hpp"
                      "null.hpp"
                      "number.hpp"
                      "object.hpp"
                      "status_code.hpp"
                      "string.hpp"
                      "value.hpp"

                      "detail/load.hpp"
                      "detail/save.hpp")

set(DEEP_JSON_SOURCES "array.cpp"
                      "boolean.cpp"
                      "document.cpp"
                      "member.cpp"
                      "null.cpp"
                      "number.cpp"
                      "object.cpp"
                      "status_code.cpp"
                      "string.cpp"
                      "value.cpp"

                      "detail/load.cpp"
                      "detail/save.cpp")

sgbsys_library_add("json" SHARED TARGET_VAR _target HEADERS ${DEEP_JSON_HEADERS} SOURCES ${DEEP_JSON_SOURCES})

target_link_libraries("${_target}" PUBLIC deep::core)
target_include_directories("${_target}" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/bundled/rapidjson/include")

#
# A versão da rapidjson utilizada gera vários warnings na compilação com o clang-cl.
# Quando ela for atualizada provavelmente vai ser possível remover estes parâmetros.
#
if(MSVC)
    sgbsys_warning_disable_if_gcc("${_target}" "unknown-warning-option")
    sgbsys_warning_disable_if_gcc("${_target}" "unused-local-typedef")
endif()
###

#
# A rapidjson utiliza 'memcpy' em tipos não triviais...
# O warning para este caso foi adicionado no GCC 8 e gera um erro de compilação
# caso informado em uma versão anterior
#
if(("${CMAKE_CXX_COMPILER_ID}" STREQUAL "GNU") AND ("${CMAKE_CXX_COMPILER_VERSION}" VERSION_GREATER_EQUAL "8"))
    sgbsys_warning_treat_as_warning_if_gcc("${_target}" "class-memaccess")
endif()
