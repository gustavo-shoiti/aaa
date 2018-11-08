import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-archive" }

    deepTestName: "writer"
    files: [
        "writer.cpp"
    ]
}
