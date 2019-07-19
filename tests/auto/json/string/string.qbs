import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-json" }

    deepTestName: "string"
    files: [
        "string.cpp"
    ]
}
