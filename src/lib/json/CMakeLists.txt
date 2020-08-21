include(sgbsys-library)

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
