import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "range"
    files: [
        "container/vector.cpp"
    ]
}

