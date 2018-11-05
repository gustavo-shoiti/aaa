import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }

    deepTestName: "functional"
    files: [
        "invoke.cpp"
    ]
}
