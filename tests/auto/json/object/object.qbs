import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-json" }

    deepTestName: "object"
    files: [
        "object.cpp"
    ]
}
