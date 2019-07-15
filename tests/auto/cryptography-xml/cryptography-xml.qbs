import qbs

SGBSysTestProject {
    deepTestGroupName: "cryptography-xml"
    condition: !qbs.targetOS.contains("windows")

    references: [
        "signature/signature.qbs",
    ]
}
