from conan import ConanFile
from conan.tools.files import copy
from conan.tools.scm import Git

class Pkg(ConanFile):
    name = "stgcore_clang-format"
    package_type = "static-library"
    python_requires = "stgcore_conan-base_cmake/1.0.2"
    # Exporting, as part of the sources
    exports_sources = "*.cmake", ".clang-format", "clang-format"

    def package(self):
        # Make sure the Macros.cmake is packaged
        copy(self, "*.cmake", src=self.source_folder, dst=self.package_folder)
        copy(self, ".clang-format", src=self.source_folder, dst=self.package_folder)
        copy(self, "clang-format", src=self.source_folder, dst=self.package_folder + "/bin")

    def package_info(self):
        # We need to define that there are "build-directories", in this case
        # the current package root folder, containing build files and scripts
        self.cpp_info.builddirs = ["."]
    
    def package_id(self):
        self.info.clear()

    def set_version(self):
        self.python_requires["stgcore_conan-base_cmake"].module.git_version(self)
        self.cpp_info.bindirs = ["bin"]
