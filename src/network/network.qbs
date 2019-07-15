import qbs
import qbs.FileInfo

import qbs

SGBSysCppDynamicLibrary {
    Depends { name: "sgbsys.vcs" }
    Depends { name: "sgbsys.buildversion" }
    Depends { name: "lib-deep-core" }

    name: "lib-deep-network"
    condition: !qbs.targetOS.contains("windows")

    Export {
        Depends { name: "lib-deep-core" }
    }

    Group {
        name: "Headers"
        prefix: "../../include/deep/"
        files: [
            "network.hpp",

            // network
            "network/config.hpp",
            "network/proxy.hpp"
        ]
    }

    Group {
        name: "Sources"
        files: [
            "proxy.cpp"
        ]
    }
}
