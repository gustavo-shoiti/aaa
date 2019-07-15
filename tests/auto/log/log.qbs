import qbs

SGBSysTestProject {
    deepTestGroupName: "log"
    condition: !qbs.targetOS.contains("windows")

    references: [
        "journal/journal.qbs"
    ]
}
