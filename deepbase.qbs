import qbs

SGBSysModuleProject {
    sgbsysFrameworkName: "deep"
    sgbsysModuleName: "base"
    sgbsysModuleHasScope: false
    sgbsysMainLibraryName: "core"

    references: [
        "src/src.qbs",
        //"tests/tests.qbs"
    ]
}
