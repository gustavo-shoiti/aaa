import qbs

SGBSysCppAutotest {
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-cryptography" }
    Depends { name: "lib-deep-cryptography-xml" }
    Depends { name: "lib-deep-xml" }
    Depends { name: "lib-deep-launcher" }

    deepTestName: "signature"
    files: [
        "signature.cpp"
    ]
}
