import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "text_formatter"
    files: [
        "format.cpp"
    ]
}
