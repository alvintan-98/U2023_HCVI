from conan import ConanFile
from conan.tools.build import check_min_cppstd

import platform

class pkgRecipe(ConanFile):
    name = "stgcore_curi"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.3"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_curi"
    description = "Unison CURI library"
    topics = ("curi")

    def validate(self):
        check_min_cppstd(self, "11")
    
    def build_requirements(self):
        if platform.libc_ver()[1] != "2.12":
            self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.9")
        self.tool_requires("stgcore_python/3.11.0")
    
    def requirements(self):
        self.requires("boost/1.83.0")
        self.requires("libxml2/2.9.14")
