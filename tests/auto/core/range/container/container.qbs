import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "container"
    files: [
        "vector.cpp"
    ]
}
