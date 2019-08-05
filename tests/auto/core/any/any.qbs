import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "any"

    files: [
        "any.cpp"
    ]
}
