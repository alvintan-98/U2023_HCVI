from conan import ConanFile
from conan.tools.build import check_min_cppstd

class pkgRecipe(ConanFile):
    name = "stgcore_licensing"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.4"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_licensing"
    description = "Licensing framework"
    topics = ("licensing")

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")

    def validate(self):
        check_min_cppstd(self, "14")
    
    def build_requirements(self):
        self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.9")
    
    def requirements(self):
        self.requires("stgcore_uipc/1.0.23", transitive_libs=True, headers=True, libs=True, run=True)
        self.requires("stgcore_common_utils/1.0.11")
        self.requires("stgcore_build_utils/1.0.12")
        self.requires("boost/1.83.0")
        self.requires("expected-lite/0.6.3")
        self.requires("fmt/10.2.1")
        self.requires("rapidjson/cci.20230929")
        self.requires("libcurl/8.6.0")
