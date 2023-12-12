include(sgbsys-library)

set(DEEP_CORE_HEADERS "adjust_integral.hpp"
                      "binary_encoding.hpp"
                      "byte_array.hpp"
                      "compiler_detection.h"
                      "config.h"
                      "date.hpp"
                      "datetime.hpp"
                      "decimal.hpp"
                      "double_linked_list.hpp"
                      "endian.hpp"
                      "error.hpp"
                      "expected.hpp"
                      "flags.hpp"
                      "functional.hpp"
                      "integral.hpp"
                      "math.hpp"
                      "old_pimpl.hpp"
                      "optional.hpp"
                      "pimpl.hpp"
                      "processor_detection.h"
                      "propagate_const.hpp"
                      "scope_guard.hpp"
                      "show_message_and_exit.hpp"
                      "static_storage.hpp"
                      "stopwatch.hpp"
                      "string_converter.hpp"
                      "string_view.hpp"
                      "system_detection.h"
                      "tag_invoke.hpp"
                      "text_formatter.hpp"
                      "time.hpp"
                      "type_traits.hpp"
                      "utility.hpp"
                      "variant.hpp"
                      "vector.hpp"
                      "version.hpp"

                      # detail
                      "detail/binary_encoding_algorithms.hpp"
                      "detail/byte_array_data.hpp"
                      "detail/datetime.hpp"
                      "detail/integral_traits.hpp"
                      "detail/str_len.hpp"

                      # detail/binary_encoding_algorithms
                      "detail/binary_encoding_algorithms/base64.hpp"
                      "detail/binary_encoding_algorithms/hex.hpp"

                      # result
                      "result/argument.hpp"
                      "result/category.hpp"
                      "result/code.hpp"
                      "result/stack.hpp")

set(DEEP_CORE_SOURCES "binary_encoding.cpp"
                      "byte_array.cpp"
                      "date.cpp"
                      "datetime.cpp"
                      "decimal.cpp"
                      "error.cpp"
                      "expected.cpp"
                      "integral.cpp"
                      "optional.cpp"
                      "stopwatch.cpp"
                      "string_converter.cpp"
                      "text_formatter.cpp"
                      "time.cpp"
                      "vector.cpp"
                      "version.cpp"

                      # detail
                      "detail/binary_encoding_algorithms.cpp"
                      "detail/byte_array_data.cpp"

                      # detail/binary_encoding_algorithms
                      "detail/binary_encoding_algorithms/base64.cpp"
                      "detail/binary_encoding_algorithms/hex.cpp"

                      # result
                      "result/argument.cpp"
                      "result/category.cpp"
                      "result/stack.cpp")

sgbsys_library_add("core" ${LIB_TYPE} HEADERS ${DEEP_CORE_HEADERS} SOURCES ${DEEP_CORE_SOURCES})
