import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-xml" }
    Depends { name: "lib-deep-launcher" }

    deepTestName: "tree"
    files: [
        "element.cpp"
    ]
}
