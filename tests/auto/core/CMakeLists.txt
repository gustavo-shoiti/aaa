#
# This file was generated automatically. Any changes made WILL BE LOST!!1!
#
enable_testing()

include(sgbsys-googletest)

add_executable("autotest.deep.core" "${CMAKE_CURRENT_SOURCE_DIR}/main.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/date.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/byte_array/byte_array.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/functional/invoke.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/math/absolute_number.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/optional/optional.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/propagate_const/propagate_const.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/result_status/result_status.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/string_converter/string_converter.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/string_view/string_view.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/text_formatter/format.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/type_traits/is_invocable.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/type_traits/is_swappable.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/assignment.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/comparsion_operators.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/default_constructor.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/get.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/get_if.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/holds_alternative.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/monostate.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/variant_alternative.cpp"
                                    "${CMAKE_CURRENT_SOURCE_DIR}/variant/variant_size.cpp")

set_target_properties("autotest.deep.core" PROPERTIES OUTPUT_NAME "autotest-deep-core")

if(MSVC)
    target_compile_options("autotest.deep.core" PRIVATE "/W4" "/WX")
    target_compile_definitions("autotest.deep.core" PRIVATE NOMINMAX)
else()
    target_compile_options("autotest.deep.core" PRIVATE "-Wall" "-Wextra" "-Werror" "-pedantic" "-pedantic-errors")
endif()

gtest_discover_tests("autotest.deep.core")

target_link_libraries("autotest.deep.core" gtest)

target_link_libraries("autotest.deep.core" deep::core)
