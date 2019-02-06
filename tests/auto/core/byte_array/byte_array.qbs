import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "byte_array"
    files: [
        "byte_array.cpp"
    ]
}
