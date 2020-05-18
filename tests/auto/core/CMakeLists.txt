include(sgbsys-autotest)

sgbsys_autotest_add("deep_core" TARGET_VAR _target SOURCES "main.cpp"
                                                           "date.cpp"
                                                           "error.cpp"
                                                           "expected.cpp"
                                                           "tag_invoke.cpp"

                                                           # byte_array
                                                           "byte_array/byte_array.cpp"

                                                            # functional
                                                           "functional/invoke.cpp"

                                                           # math
                                                           "math/absolute_number.cpp"

                                                           # optional
                                                           "optional/optional.cpp"

                                                           # propagate_const
                                                           "propagate_const/propagate_const.cpp"

                                                           # result_status
                                                           "result_status/result_status.cpp"

                                                           # string_converter
                                                           "string_converter/string_converter.cpp"

                                                           # string_view
                                                           "string_view/string_view.cpp"

                                                           # text_formatter
                                                           "text_formatter/format.cpp"

                                                           # type_traits
                                                           "type_traits/is_invocable.cpp"
                                                           "type_traits/is_nothrow_convertible.cpp"
                                                           "type_traits/is_swappable.cpp"

                                                           # variant
                                                           "variant/assignment.cpp"
                                                           "variant/comparsion_operators.cpp"
                                                           "variant/default_constructor.cpp"
                                                           "variant/get.cpp"
                                                           "variant/get_if.cpp"
                                                           "variant/holds_alternative.cpp"
                                                           "variant/monostate.cpp"
                                                           "variant/variant_alternative.cpp"
                                                           "variant/variant_size.cpp")

target_link_libraries("${_target}" deep::core)
