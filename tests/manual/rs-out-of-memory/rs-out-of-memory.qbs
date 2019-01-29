import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "rs-out-of-memory"

    Group {
        name: "Sources"
        files: [
            "rs-out-of-memory.cpp"
        ]
    }
}
