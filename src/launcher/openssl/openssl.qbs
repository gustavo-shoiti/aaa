import qbs
//import qbs.Probes
import qbs.File
import qbs.FileInfo

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-launcher" }
    Depends { name: "lib-deep-core" }

    readonly property string opensslRoot: "D:\\vcpkg\\installed\\x64-windows-static"

    name: "lib-deep-launcher-openssl"
    condition: File.exists(opensslRoot)

    cpp.includePaths: base.concat([FileInfo.joinPaths(opensslRoot, "include")])
    cpp.staticLibraries: {
        var f = opensslRoot;

        if(qbs.debugInformation)
            f = FileInfo.joinPaths(f, "debug");

        f = FileInfo.joinPaths(f, "lib")

        return base.concat([
            FileInfo.joinPaths(f, "libeay32.lib"),
            FileInfo.joinPaths(f, "ssleay32.lib")
        ]);
    }

    cpp.dynamicLibraries: base.concat(["advapi32", "user32", "gdi32", "crypt32", "ws2_32"])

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

    Export {
        Depends { name: "cpp" }
        Depends { name: "lib-deep-launcher" }
        Depends { name: "lib-deep-core" }

        cpp.includePaths: base.concat([FileInfo.joinPaths(product.opensslRoot, "include")])
        cpp.staticLibraries: {
            var f = product.opensslRoot;

            if(product.qbs.debugInformation)
                f = FileInfo.joinPaths(f, "debug");

            f = FileInfo.joinPaths(f, "lib")

            return base.concat([
                FileInfo.joinPaths(f, "libeay32.lib"),
                FileInfo.joinPaths(f, "ssleay32.lib")
            ]);
        }

        cpp.dynamicLibraries: base.concat(["advapi32", "user32", "gdi32", "crypt32", "ws2_32"])

        //cpp.defines: base.concat(opensslProbe.defines)
        //cpp.includePaths: base.concat(opensslProbe.includePaths)
        //cpp.libraryPaths: base.concat(opensslProbe.libraryPaths)
        //cpp.dynamicLibraries: base.concat(opensslProbe.libraries)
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
