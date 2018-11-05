import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }
    Depends { name: "lib-cryptography" }
    Depends { name: "lib-cryptography-xml" }
    Depends { name: "lib-xml" }
    Depends { name: "lib-launcher" }

    deepTestName: "signature"
    files: [
        "signature.cpp"
    ]
}
