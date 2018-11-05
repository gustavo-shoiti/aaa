import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }

    deepTestName: "result_status"
    files: [
        "result_status.cpp"
    ]
}

