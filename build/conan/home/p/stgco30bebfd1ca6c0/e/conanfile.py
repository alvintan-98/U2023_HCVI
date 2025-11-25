from conan import ConanFile
from conan.tools.files import copy
from conan.tools.scm import Git

class Pkg(ConanFile):
    name = "stgcore_cmake"
    package_type = "static-library"
    python_requires = "stgcore_conan-base_cmake/1.0.0"
    # Exporting, as part of the sources
    exports_sources = "*.cmake", "coverage/*", "default.tpra.in"

    def package(self):
        # Make sure the Macros.cmake is packaged
        copy(self, "*.cmake", src=self.source_folder, dst=self.package_folder)
        copy(self, "default.tpra.in", src=self.source_folder, dst=self.package_folder)
        copy(self, "coverage/*", src=self.source_folder, dst=self.package_folder)

    def package_info(self):
        # We need to define that there are "build-directories", in this case
        # the current package root folder, containing build files and scripts
        self.cpp_info.builddirs = ["."]
    
    def package_id(self):
        self.info.clear()

    def set_version(self):
        self.python_requires["stgcore_conan-base_cmake"].module.git_version(self)
