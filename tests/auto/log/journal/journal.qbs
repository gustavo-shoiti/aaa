import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-log" }

    deepTestName: "journal"
    files: [
        "journal.cpp"
    ]
}

