import qbs

SGBSysTestProject {
    deepTestGroupName: "archive"
    condition: !qbs.targetOS.contains("windows")

    references: [
        "writer/writer.qbs"
    ]
}

