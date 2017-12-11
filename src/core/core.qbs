import qbs

DeepLibrary {
    deepLibraryName: "core"

    deepHeaders: [
        "adjust_integral.hpp",
        "binary_encoding.hpp",
        "byte_array.hpp",
        "date.hpp",
        "datetime.hpp",
        "decimal.hpp",
        "integer_sequence.hpp",
        "math.hpp",
        "meta_tree.hpp",
        "minmax.hpp",
        "optional.hpp",
        "pimpl.hpp",
        "result_category.hpp",
        "result_status.hpp",
        "small_string.hpp",
        "system_result_code.hpp",
        "time.hpp",
        "utility.hpp",
        "variant.hpp",
        "zero_initialized_storage.hpp",

        // detail
        "detail/binary_encoding_algorithms.hpp",
        "detail/compilerdetection.hpp",
        "detail/config.hpp",
        "detail/integral_traits.hpp",
        "detail/iterator.hpp",

        // detail/binary_encoding_algorithms
        "detail/binary_encoding_algorithms/base64.hpp",
        "detail/binary_encoding_algorithms/hex.hpp"
    ]

    deepSources: [
        "binary_encoding.cpp",
        "byte_array.cpp",
        "date.cpp",
        "datetime.cpp",
        "decimal.cpp",
        "optional.cpp",
        "result_category.cpp",
        "result_status.cpp",
        "system_result_code.cpp",
        "time.cpp",

        // detail
        "detail/binary_encoding_algorithms.cpp",

        // detail/binary_encoding_algorithms
        "detail/binary_encoding_algorithms/base64.cpp",
        "detail/binary_encoding_algorithms/hex.cpp"
    ]
}
