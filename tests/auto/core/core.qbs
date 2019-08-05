import qbs

SGBSysTestProject {
    deepTestGroupName: "core"

    references: [
        "optional/optional.qbs",
        "result_status/result_status.qbs",
        "type_traits/type_traits.qbs",
        "functional/functional.qbs",
        "variant/variant.qbs",
        "math/math.qbs",
        "byte_array/byte_array.qbs",
        "string_view/string_view.qbs",
        "string_converter/string_converter.qbs",
        "text_formatter/text_formatter.qbs",
        "binary_encoding/binary_encoding.qbs",
        "any/any.qbs",
        "expected/expected.qbs"
    ]
}
