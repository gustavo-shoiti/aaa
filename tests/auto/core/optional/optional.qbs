import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }

    deepTestName: "optional"
    files: [
        "optional.cpp"
    ]
}
