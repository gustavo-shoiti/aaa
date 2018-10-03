import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-json" }

    deepTestName: "array"
    files: [
        "array.cpp"
    ]
}
