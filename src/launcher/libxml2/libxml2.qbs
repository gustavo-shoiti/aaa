import qbs
import qbs.FileInfo
//import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-launcher" }

    name: "lib-deep-launcher-libxml2"

    //Probes.PkgConfigProbe {
    //    id: libxmlProbe
    //    name: "libxml-2.0"
    //}
    //
    //condition: libxmlProbe.found
    //
    //cpp.defines: base.concat(libxmlProbe.defines)
    //cpp.includePaths: base.concat(libxmlProbe.includePaths)
    //cpp.libraryPaths: base.concat(libxmlProbe.libraryPaths)
    //cpp.dynamicLibraries: base.concat(libxmlProbe.libraries)

    /* Windows */
    Depends { name: "sgbsys.vcpkg" }

    cpp.includePaths: base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "include")])
    cpp.staticLibraries: {
        if(sgbsys.vcpkg.useStaticLibraries) {
            if(qbs.enableDebugCode) {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libxml2.lib")]);
            } else {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libxml2.lib")]);
            }
        }

        return base;
    }

    cpp.dynamicLibraries: {
        if(!sgbsys.vcpkg.useStaticLibraries) {
            if(qbs.enableDebugCode) {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libxml2.lib")]);
            } else {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libxml2.lib")]);
            }
        }

        return base;
    }
    /* */

    Export {
        Depends { name: "cpp" }
        Depends { name: "lib-deep-core" }
        Depends { name: "lib-deep-launcher" }

        //cpp.defines: base.concat(libxmlProbe.defines)
        //cpp.includePaths: base.concat(libxmlProbe.includePaths)
        //cpp.libraryPaths: base.concat(libxmlProbe.libraryPaths)
        //cpp.dynamicLibraries: base.concat(libxmlProbe.libraries)

        /* Windows */
        Depends { name: "sgbsys.vcpkg" }

        cpp.includePaths: base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "include")])
        cpp.staticLibraries: {
            if(sgbsys.vcpkg.useStaticLibraries) {
                if(qbs.enableDebugCode) {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libxml2.lib")]);
                } else {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libxml2.lib")]);
                }
            }

            return base;
        }

        cpp.dynamicLibraries: {
            if(!sgbsys.vcpkg.useStaticLibraries) {
                if(qbs.enableDebugCode) {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libxml2.lib")]);
                } else {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libxml2.lib")]);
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
            "libxml2.hpp",

            // libxml2
            "libxml2/config.hpp",
            "libxml2/functions.hpp",
            "libxml2/library_specification.hpp",

            // libxml2/detail
            "libxml2/detail/functions_impl.hpp"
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
