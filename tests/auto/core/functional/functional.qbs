import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "functional"
    files: [
        "invoke.cpp"
    ]
}
