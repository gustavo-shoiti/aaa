import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-json" }

    deepTestName: "load"
    files: [
        "load.cpp"
    ]
}
