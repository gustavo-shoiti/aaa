import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }

    deepTestName: "type_traits"
    files: [
        "is_invocable.cpp"
    ]
}
