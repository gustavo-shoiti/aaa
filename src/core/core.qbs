import qbs

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }

    name: "lib-deep-core"
    sgbsys.cpp.generateVersionFiles: true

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
            "core/pimpl_ptr.hpp",
            "core/stopwatch.hpp",
            "core/time.hpp",
            "core/utility.hpp",
            "core/variant.hpp",
            "core/integral.hpp",
            "core/static_storage.hpp",
            "core/string_view.hpp",
            "core/string_converter.hpp",
            "core/text_formatter.hpp",
            "core/bit.hpp",
            "core/expected.hpp",

            // core/detail
            "core/detail/system_detection.hpp",
            "core/detail/binary_encoding_algorithms.hpp",
            "core/detail/byte_array_data.hpp",
            "core/detail/compilerdetection.hpp",
            "core/detail/integral_traits.hpp",
            "core/detail/datetime.hpp",
            "core/detail/processor_detection.hpp",
            "core/detail/binary_decoder_impl.hpp",
            "core/detail/binary_encoder_impl.hpp",

            // core/detail/binary_encoding_algorithms
            "core/detail/binary_encoding_algorithms/base64.hpp",
            "core/detail/binary_encoding_algorithms/hex.hpp",

            // core/result
            "core/result/argument.hpp",
            "core/result/category.hpp",
            "core/result/stack.hpp",
            "core/result/code.hpp"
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
            "stopwatch.cpp",
            "time.cpp",
            "integral.cpp",
            "string_converter.cpp",
            "text_formatter.cpp",

            // detail
            "detail/binary_encoding_algorithms.cpp",
            "detail/byte_array_data.cpp",
            "detail/binary_decoder_impl.cpp",
            "detail/binary_encoder_impl.cpp",

            // detail/binary_encoding_algorithms
            "detail/binary_encoding_algorithms/base64.cpp",
            "detail/binary_encoding_algorithms/hex.cpp",

            // result
            "result/argument.cpp",
            "result/category.cpp",
            "result/stack.cpp"
        ]
    }
}
