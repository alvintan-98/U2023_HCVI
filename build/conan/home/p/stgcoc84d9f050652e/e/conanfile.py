from conan import ConanFile
from conan.tools.build import check_min_cppstd

class pkgRecipe(ConanFile):
    name = "stgcore_developer"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.4"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_developer"
    description = "Unison interface"
    topics = ("developer", "gui")

    def validate(self):
        check_min_cppstd(self, "14")
    
    def build_requirements(self):
        self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.9")
    
    def requirements(self):
        self.requires("stgcore_uxi/fa3b9546110dfb0d1420ff86f095177c6cf2bffe")
        self.requires("boost/1.83.0")
