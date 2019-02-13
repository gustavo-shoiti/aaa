import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "string_converter"
    files: [
        "string_converter.cpp"
    ]
}

