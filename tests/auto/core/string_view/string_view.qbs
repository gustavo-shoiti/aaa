import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "string_view"
    files: [
        "string_view.cpp"
    ]
}

