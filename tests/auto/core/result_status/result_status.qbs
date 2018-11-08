import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "result_status"
    files: [
        "result_status.cpp"
    ]
}

