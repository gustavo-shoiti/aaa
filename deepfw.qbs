import qbs

DeepModule {
    deepModuleName: "base"
    deepModuleMajorVersion: 0
    deepModuleMinorVersion: 0
    deepModulePatchVersion: 1
    deepModuleStatusVersion: "dev"

    references: [
        "src/src.qbs",
        "tests/tests.qbs"
    ]

    AutotestRunner {}
}
