import qbs
import qbs.FileInfo
//import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-launcher" }
    Depends { name: "lib-deep-core" }

    name: "lib-deep-launcher-openssl"

    //Probes.PkgConfigProbe {
    //    id: opensslProbe
    //    name: "openssl"
    //}
    //
    //condition: opensslProbe.found
    //
    //cpp.defines: base.concat(opensslProbe.defines)
    //cpp.includePaths: base.concat(opensslProbe.includePaths)
    //cpp.libraryPaths: base.concat(opensslProbe.libraryPaths)
    //cpp.dynamicLibraries: base.concat(opensslProbe.libraries)

    /* Windows */
    Depends { name: "sgbsys.vcpkg" }

    cpp.includePaths: base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "include")])
    cpp.staticLibraries: {
        if(sgbsys.vcpkg.useStaticLibraries) {
            if(qbs.enableDebugCode) {
                return base.concat([
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libeay32.lib"),
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "ssleay32.lib")
                ]);
            } else {
                return base.concat([
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libeay32.lib"),
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "ssleay32.lib")
                ]);
            }
        }

        return base;
    }

    cpp.dynamicLibraries: {
        if(!sgbsys.vcpkg.useStaticLibraries) {
            if(qbs.enableDebugCode) {
                return base.concat([
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libeay32.lib"),
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "ssleay32.lib")
                ]);
            } else {
                return base.concat([
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libeay32.lib"),
                    FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "ssleay32.lib")
                ]);
            }
        }

        return base;
    }
    /* */

    Export {
        Depends { name: "cpp" }
        Depends { name: "lib-deep-launcher" }
        Depends { name: "lib-deep-core" }

        //cpp.defines: base.concat(opensslProbe.defines)
        //cpp.includePaths: base.concat(opensslProbe.includePaths)
        //cpp.libraryPaths: base.concat(opensslProbe.libraryPaths)
        //cpp.dynamicLibraries: base.concat(opensslProbe.libraries)

        /* Windows */
        Depends { name: "sgbsys.vcpkg" }

        cpp.includePaths: base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "include")])
        cpp.staticLibraries: {
            if(sgbsys.vcpkg.useStaticLibraries) {
                if(qbs.enableDebugCode) {
                    return base.concat([
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libeay32.lib"),
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "ssleay32.lib")
                    ]);
                } else {
                    return base.concat([
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libeay32.lib"),
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "ssleay32.lib")
                    ]);
                }
            }

            return base;
        }

        cpp.dynamicLibraries: {
            if(!sgbsys.vcpkg.useStaticLibraries) {
                if(qbs.enableDebugCode) {
                    return base.concat([
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libeay32.lib"),
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "ssleay32.lib")
                    ]);
                } else {
                    return base.concat([
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libeay32.lib"),
                        FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "ssleay32.lib")
                    ]);
                }
            }

            return base;
        }
        /* */
    }

    Group {
        name: "Headers"
        prefix: "../../../include/deep/launcher/"
        files: [
            "openssl.hpp",

            // openssl
            "openssl/config.hpp",
            "openssl/functions.hpp",
            "openssl/library_specification.hpp",

            // openssl/detail
            "openssl/detail/functions_impl.hpp"
        ]
    }

    Group {
        name: "Sources"
        prefix: ""
        files: [
            "functions.cpp",
            "library_specification.cpp"
        ]
    }
}
