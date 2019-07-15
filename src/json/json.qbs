import qbs
import qbs.FileInfo

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }

    name: "lib-deep-json"
    condition: !qbs.targetOS.contains("windows")

    cpp.includePaths: ["bundled/rapidjson/include"]
    cpp.cxxFlags: {
        if(qbs.toolchain.contains("gcc") && !qbs.toolchain.contains("clang")) {
            if(cpp.compilerVersionMajor >= 8)
                return base.concat("-Wno-error=class-memaccess");
        }

        return base;
    }

    Export {
        Depends { name: "lib-deep-core" }
    }

    Group {
        name: "Headers"
        prefix: "../../include/deep/"
        files: [
            "json.hpp",

            "json/detail/load.hpp",
            "json/detail/save.hpp",

            "json/config.hpp",
            "json/array.hpp",
            "json/boolean.hpp",
            "json/document.hpp",
            "json/member.hpp",
            "json/null.hpp",
            "json/number.hpp",
            "json/object.hpp",
            "json/string.hpp",
            "json/value.hpp",

            'json/status_code.hpp'
        ]
    }

    Group {
        name: "Sources"
        files: [
            "detail/load.cpp",
            "detail/save.cpp",

            "array.cpp",
            "boolean.cpp",
            "document.cpp",
            "member.cpp",
            "null.cpp",
            "number.cpp",
            "object.cpp",
            "string.cpp",
            "value.cpp",

            "status_code.cpp"
        ]

    }
}

