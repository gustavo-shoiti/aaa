include(deep_library)

project(core)

set(DEEP_COREPROJECT_HEADERS "include/deepfw/core.hpp"
                             "include/deepfw/core/optional.hpp"
                             "include/deepfw/core/date.hpp"
                             "include/deepfw/core/time.hpp"
                             "include/deepfw/core/datetime.hpp"
                             "include/deepfw/core/minmax.hpp"
                             "include/deepfw/core/variant.hpp"
                             "include/deepfw/core/decimal.hpp"
                             "include/deepfw/core/byte_array.hpp"
                             "include/deepfw/core/utility.hpp"
                             "include/deepfw/core/adjust_integral.hpp"
                             "include/deepfw/core/binary_encoding.hpp"
                             "include/deepfw/core/math.hpp"
                             "include/deepfw/core/integer_sequence.hpp"
                             "include/deepfw/core/small_string.hpp"
                             "include/deepfw/core/zero_initialized_storage.hpp"
                             "include/deepfw/core/pimpl.hpp"
                             "include/deepfw/core/result_category.hpp"
                             "include/deepfw/core/result_status.hpp"
                             "include/deepfw/core/meta_tree.hpp"

                             # detail
                             "include/deepfw/core/detail/config.hpp"
                             "include/deepfw/core/detail/compilerdetection.hpp"
                             "include/deepfw/core/detail/binary_encoding_algorithms.hpp"
                             "include/deepfw/core/detail/integral_traits.hpp"
                             "include/deepfw/core/detail/iterator.hpp"

                             # detail/binary_encoding_algorithms
                             "include/deepfw/core/detail/binary_encoding_algorithms/hex.hpp"
                             "include/deepfw/core/detail/binary_encoding_algorithms/base64.hpp")

set(DEEP_COREPROJECT_SOURCES "src/optional.cpp"
                             "src/date.cpp"
                             "src/time.cpp"
                             "src/datetime.cpp"
                             "src/decimal.cpp"
                             "src/byte_array.cpp"
                             "src/binary_encoding.cpp"
                             "src/result_category.cpp"
                             "src/result_status.cpp"

                             # detail
                             "src/detail/binary_encoding_algorithms.cpp"

                             # detail/binary_encoding_algorithms
                             "src/detail/binary_encoding_algorithms/hex.cpp"
                             "src/detail/binary_encoding_algorithms/base64.cpp")

deep_library_add("core" SOURCES ${DEEP_COREPROJECT_SOURCES} HEADERS ${DEEP_COREPROJECT_HEADERS})

deep_library_add_include_dir("core" "${PROJECT_SOURCE_DIR}/include" PUBLIC)
