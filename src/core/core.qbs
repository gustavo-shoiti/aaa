import qbs

DeepLibrary {
    deepLibraryName: "core"

    DeepHeaderGroup {
        files: [
            "core.hpp",

            // core
            "core/adjust_integral.hpp",
            "core/binary_encoding.hpp",
            "core/byte_array.hpp",
            "core/date.hpp",
            "core/datetime.hpp",
            "core/decimal.hpp",
            "core/functional.hpp",
            "core/integer_sequence.hpp",
            "core/math.hpp",
            "core/meta_tree.hpp",
            "core/minmax.hpp",
            "core/optional.hpp",
            "core/pimpl.hpp",
            "core/preprocessor.hpp",
            "core/result_category.hpp",
            "core/result_status.hpp",
            "core/small_string.hpp",
            "core/stopwatch.hpp",
            "core/time.hpp",
            "core/type_traits.hpp",
            "core/utility.hpp",
            "core/variant.hpp",
            "core/zero_initialized_storage.hpp",

            // core/detail
            "core/detail/binary_encoding_algorithms.hpp",
            "core/detail/compilerdetection.hpp",
            "core/detail/config.hpp",
            "core/detail/integral_traits.hpp",
            "core/detail/iterator.hpp",
            "core/detail/datetime.hpp",
            "core/detail/systemdetection.hpp",
            "core/detail/module_version.hpp.dfin",

            // core/detail/binary_encoding_algorithms
            "core/detail/binary_encoding_algorithms/base64.hpp",
            "core/detail/binary_encoding_algorithms/hex.hpp"
        ]
    }

    DeepSourceGroup {
        files: [
            "binary_encoding.cpp",
            "byte_array.cpp",
            "date.cpp",
            "datetime.cpp",
            "decimal.cpp",
            "optional.cpp",
            "result_category.cpp",
            "result_status.cpp",
            "stopwatch.cpp",
            "time.cpp",

            // detail
            "detail/binary_encoding_algorithms.cpp",

            // detail/binary_encoding_algorithms
            "detail/binary_encoding_algorithms/base64.cpp",
            "detail/binary_encoding_algorithms/hex.cpp"
        ]
    }
}
