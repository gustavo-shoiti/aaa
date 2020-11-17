import deep.package_helper.util.config

import deep.util.operatingsystem

import pathlib
import os

from conans import ConanFile, CMake, tools


class DeepBaseConan(ConanFile):
    name = "deep-base"
    license = "<Put the package license here>"
    author = "Gustavo gustavol@sgsistemas.com.br"
    url = "http://gitlab.sgsistemas.com.br/desenvolvimento/software/deep/deepbase"
    description = "Lib base"
    topics = ("deep", "lib", "base")
    settings = "os", "compiler", "build_type", "arch"
    options = {"shared": [True, False]}
    default_options = {"shared": True}
    generators = "cmake"

    def set_version(self):
        content = tools.load(os.path.join(self.recipe_folder, "VERSION"))
        self.version = content.strip()

    def source(self):
        pass

    def configure(self):
        if self.settings.os == "Linux":
            self.settings.os.distro = deep.util.operatingsystem.get_distribution()

            if self.settings.os.distro == "ubuntu":
                self.settings.os.distro.version = deep.util.operatingsystem.get_distribution_version()

        if self.settings.compiler == "gcc":
            self.settings.compiler.libcxx = "libstdc++11"

    def _configure_cmake(self):
        cmake = CMake(self)

        cmake.configure(source_dir=str(deep.package_helper.util.config.get_root_directory()))

        cmake.verbose = True

        return cmake

    def build(self):
        cmake = self._configure_cmake()
        cmake.build()

    def test(self):
        cmake = self._configure_cmake()
        cmake.test()

    def package(self):
        cmake = self._configure_cmake()
        cmake.install()

    def package_info(self):
        self.cpp_info.libs = ["deep-archive", "deep-core", "deep-cryptography", "deep-cryptography-xml",
                              "deep-launcher", "deep-launcher-curl", "deep-launcher-libxml2", "deep-launcher-openssl",
                              "deep-log", "deep-network", "deep-xml"]

