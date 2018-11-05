import qbs

SGBSysModuleProject {
    sgbsysFrameworkName: "deep"
    sgbsysModuleName: "base"
    sgbsysModuleHasScope: false

    references: [
        "src/src.qbs",
        //"tests/tests.qbs"
    ]
}
