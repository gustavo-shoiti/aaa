import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "optional"
    files: [
        "optional.cpp"
    ]
}
