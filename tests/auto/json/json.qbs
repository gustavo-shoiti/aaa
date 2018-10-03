import qbs

SGBSysTestProject {
    deepTestGroupName: "json"

    references: [
        "array/array.qbs",
        "object/object.qbs",
        "load/load.qbs",
        "save/save.qbs",
    ]
}

