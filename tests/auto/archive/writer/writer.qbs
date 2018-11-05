import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }
    Depends { name: "lib-archive" }

    deepTestName: "writer"
    files: [
        "writer.cpp"
    ]
}
