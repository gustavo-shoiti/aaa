import qbs

SGBSysTestProject {
    deepTestGroupName: "json"

    references: [
        "string/string.qbs",
        "array/array.qbs",
        "object/object.qbs",
        "load/load.qbs",
        "save/save.qbs"
    ]
}
