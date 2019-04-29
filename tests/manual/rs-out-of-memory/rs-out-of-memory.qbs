import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "rs-out-of-memory"
    condition: qbs.targetOS.contains("unix")

    Group {
        name: "Sources"
        files: [
            "rs-out-of-memory.cpp"
        ]
    }
}
