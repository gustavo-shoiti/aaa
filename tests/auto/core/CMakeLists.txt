include(sgbsys-autotest)
include(sgbsys-warning)

sgbsys_autotest_add("deep_core" TARGET_VAR _target SOURCES "main.cpp"
                                                           "date.cpp"
                                                           "datetime.cpp"
                                                           "error.cpp"
                                                           "expected.cpp"
                                                           "scope_guard.cpp"
                                                           "tag_invoke.cpp"
                                                           "time.cpp"

                                                           "byte_array/byte_array.cpp"

                                                           "endian/endian.cpp"

                                                           "functional/invoke.cpp"

                                                           "math/absolute_number.cpp"

                                                           "optional/optional.cpp"

                                                           "propagate_const/propagate_const.cpp"

                                                           "range/vector.cpp"

                                                           "result_status/result_status.cpp"

                                                           "string_converter/string_converter.cpp"

                                                           "string_view/string_view.cpp"

                                                           "text_formatter/format.cpp"

                                                           "type_traits/is_invocable.cpp"
                                                           "type_traits/is_nothrow_convertible.cpp"
                                                           "type_traits/is_swappable.cpp"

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
sgbsys_warning_set_property("${_target}" CHECK GCC_NAME "deprecated-copy" PROPERTY TREAT_AS_WARNING)
sgbsys_warning_set_property("${_target}" CHECK GCC_NAME "gnu-zero-variadic-macro-arguments" PROPERTY TREAT_AS_WARNING)
# GCC com problemas de validação desde a versão 12.4
# https://gcc.gnu.org/bugzilla/show_bug.cgi?id=110498
sgbsys_warning_set_property("${_target}" CHECK GCC_NAME "array-bounds" PROPERTY TREAT_AS_WARNING)
