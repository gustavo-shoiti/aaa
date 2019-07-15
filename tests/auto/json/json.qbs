import qbs

SGBSysTestProject {
    deepTestGroupName: "json"
    condition: !qbs.targetOS.contains("windows")

    references: [
        "array/array.qbs",
        "object/object.qbs",
        "load/load.qbs",
        "save/save.qbs",
    ]
}

