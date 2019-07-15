import qbs

SGBSysTestProject {
    deepTestGroupName: "xml"
    condition: !qbs.targetOS.contains("windows")

    references: [
        "tree/tree.qbs"
    ]
}
