import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-erp-erfb" }

    deepTestName: "rs-out-of-memory"

    Group {
        name: "Headers"
        files: []
    }

    Group {
        name: "Sources"
        files: [
            "rs-out-of-memory.cpp"
        ]
    }
}
