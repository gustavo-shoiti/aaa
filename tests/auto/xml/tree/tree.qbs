import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }
    Depends { name: "lib-xml" }
    Depends { name: "lib-launcher" }

    deepTestName: "tree"
    files: [
        "element.cpp"
    ]
}
