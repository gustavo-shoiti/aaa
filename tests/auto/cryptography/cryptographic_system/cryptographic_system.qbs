import qbs

SGBSysCppAutotest {
    Depends { name: "lib-core" }
    Depends { name: "lib-cryptography" }
    Depends { name: "lib-launcher" }

    deepTestName: "cryptographic_system"
    files: [
        "encrypt.cpp"
    ]
}
