import qbs

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }

    name: "lib-deep-core"

    Group {
        name: "Headers"
        prefix: "../../include/deep/"
        files: [
            "core.hpp",

            // core
            "core/functional.hpp",
            "core/type_traits.hpp",
            "core/show_message_and_exit.hpp",
            "core/flags.hpp",
            "core/adjust_integral.hpp",
            "core/binary_encoding.hpp",
            "core/byte_array.hpp",
            "core/config.hpp",
            "core/date.hpp",
            "core/datetime.hpp",
            "core/decimal.hpp",
            "core/double_linked_list.hpp",
            "core/math.hpp",
            "core/optional.hpp",
            "core/pimpl.hpp",
            "core/result_category.hpp",
            "core/result_status.hpp",
            "core/stopwatch.hpp",
            "core/time.hpp",
            "core/utility.hpp",
            "core/variant.hpp",
            "core/integral.hpp",
            "core/integral_conversion_error.hpp",
            "core/enumeration.hpp",
            "core/static_storage.hpp",

            // core/detail
            "core/detail/system_detection.hpp",
            "core/detail/binary_encoding_algorithms.hpp",
            "core/detail/byte_array_data.hpp",
            "core/detail/compilerdetection.hpp",
            "core/detail/integral_traits.hpp",
            "core/detail/datetime.hpp",

            // core/detail/binary_encoding_algorithms
            "core/detail/binary_encoding_algorithms/base64.hpp",
            "core/detail/binary_encoding_algorithms/hex.hpp",

            // core/result
            "core/result/argument.hpp",
            "core/result/category.hpp",
            "core/result/range.hpp",
            "core/result/status.hpp",
            "core/result/status_code.hpp",
            "core/result/status_item.hpp"
        ]
    }

    Group {
        name: "Sources"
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
            "integral_conversion_error.cpp",

            // detail
            "detail/binary_encoding_algorithms.cpp",
            "detail/byte_array_data.cpp",

            // detail/binary_encoding_algorithms
            "detail/binary_encoding_algorithms/base64.cpp",
            "detail/binary_encoding_algorithms/hex.cpp",

            // result
            "result/argument.cpp",
            "result/category.cpp",
            "result/status.cpp",
            "result/status_item.cpp"
        ]
    }
}
