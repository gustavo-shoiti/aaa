import qbs
import qbs.FileInfo
//import qbs.Probes

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }
    Depends { name: "lib-deep-launcher" }

    name: "lib-deep-launcher-curl"

    //Probes.PkgConfigProbe {
    //    id: libcurlProbe
    //    name: "libcurl"
    //}
    //
    //condition: libcurlProbe.found
    //
    //cpp.defines: base.concat(libcurlProbe.defines)
    //cpp.includePaths: base.concat(libcurlProbe.includePaths)
    //cpp.libraryPaths: base.concat(libcurlProbe.libraryPaths)
    //cpp.dynamicLibraries: base.concat(libcurlProbe.libraries)

    /* Windows */
    Depends { name: "sgbsys.vcpkg" }

    cpp.includePaths: base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "include")])
    cpp.staticLibraries: {
        if(sgbsys.vcpkg.useStaticLibraries) {
            if(qbs.enableDebugCode) {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libcurl.lib")]);
            } else {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libcurl.lib")]);
            }
        }

        return base;
    }

    cpp.dynamicLibraries: {
        if(!sgbsys.vcpkg.useStaticLibraries) {
            if(qbs.enableDebugCode) {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libcurl.lib")]);
            } else {
                return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libcurl.lib")]);
            }
        }

        return base;
    }
    /* */

    Export {
        Depends { name: "cpp" }
        Depends { name: "lib-deep-core" }
        Depends { name: "lib-deep-launcher" }

        //cpp.defines: base.concat(libcurlProbe.defines)
        //cpp.includePaths: base.concat(libcurlProbe.includePaths)
        //cpp.libraryPaths: base.concat(libcurlProbe.libraryPaths)
        //cpp.dynamicLibraries: base.concat(libcurlProbe.libraries)

        /* Windows */
        Depends { name: "sgbsys.vcpkg" }

        cpp.includePaths: base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "include")])
        cpp.staticLibraries: {
            if(sgbsys.vcpkg.useStaticLibraries) {
                if(qbs.enableDebugCode) {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libcurl.lib")]);
                } else {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libcurl.lib")]);
                }
            }

            return base;
        }

        cpp.dynamicLibraries: {
            if(!sgbsys.vcpkg.useStaticLibraries) {
                if(qbs.enableDebugCode) {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "debug", "lib", "libcurl.lib")]);
                } else {
                    return base.concat([FileInfo.joinPaths(sgbsys.vcpkg.rootDirectory, "installed", sgbsys.vcpkg.triplet, "lib", "libcurl.lib")]);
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
            "curl.hpp",

            // curl
            "curl/config.hpp",
            "curl/functions.hpp",
            "curl/library_specification.hpp",

            // curl/detail
            "curl/detail/functions_impl.hpp"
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
