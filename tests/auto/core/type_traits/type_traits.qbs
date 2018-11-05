import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }

    deepTestName: "type_traits"
    files: [
        "is_invocable.cpp"
    ]
}
