from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.cmake import CMake
import platform

class pkgRecipe(ConanFile):
    name = "stgcore_build_utils"
    package_type = "application"
    python_requires = "stgcore_conan-base_cmake/1.0.4"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_build_utils"
    description = "Common utilities such as mksim, ut sequencer, smartdiff"
    topics = ("utils")

    def validate(self):
        check_min_cppstd(self, "14")
    
    def build_requirements(self):
        if platform.libc_ver()[1] != "2.12":
            self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.7")

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
