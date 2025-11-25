from conan import ConanFile
from conan.tools.build import check_min_cppstd

class pkgRecipe(ConanFile):
    name = "stgcore_faproc"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.3"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_faproc"
    description = "Unison faproc process"
    topics = ("faproc")

    def validate(self):
        check_min_cppstd(self, "14")
    
    def build_requirements(self):
        self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.9")
    
    def requirements(self):
        self.requires("stgcore_uipc/1.0.23")
        self.requires("stgcore_uxi/fa3b9546110dfb0d1420ff86f095177c6cf2bffe")
        self.requires("stgcore_curi/96e4dcd62a41b8d7d4a940dd5ccb59d6136ed3d5")
        self.requires("stgcore_licensing/e6e9160a256531f24bc6bffaad1903e5c07d3323")
        self.requires("stgcore_common_utils/1.0.11")
        self.test_requires("stgcore_build_utils/1.0.12")
        self.requires("boost/1.83.0")
        self.requires("rapidjson/cci.20230929")
        self.requires("libxml2/2.9.14")
        self.requires("libcurl/8.6.0")
