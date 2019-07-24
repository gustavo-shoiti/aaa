import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "expected"

    files: [
        "expected.cpp"
    ]
}
