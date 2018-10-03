import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-json" }

    deepTestName: "save"
    files: [
        "save.cpp"
    ]
}
