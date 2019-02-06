import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "math"
    files: [
        "absolute_number.cpp"
    ]
}
