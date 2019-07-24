import qbs

SGBSysTestProject {
    deepTestGroupName: "core"
    condition: !qbs.targetOS.contains("windows")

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
        "expected/expected.qbs"
    ]
}
