import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "binary_encoding"
    files: [
        "base64.cpp",
        "hex.cpp",
        "main.cpp"
    ]
}
