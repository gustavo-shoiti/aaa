import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "variant"
    files: [
        "assignment.cpp",
        "comparsion_operators.cpp",
        "default_constructor.cpp",
        "get.cpp",
        "get_if.cpp",
        "holds_alternative.cpp",
        "main.cpp",
        "monostate.cpp",
        "variant_alternative.cpp",
        "variant_size.cpp"
    ]
}
