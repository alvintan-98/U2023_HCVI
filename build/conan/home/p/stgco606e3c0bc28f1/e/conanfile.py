from conan import ConanFile
from conan.tools.build import check_min_cppstd
from conan.tools.env import VirtualRunEnv, VirtualBuildEnv
from conan.tools.cmake import CMakeToolchain, CMakeDeps

class pkgRecipe(ConanFile):
    name = "stgcore_program_data"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.4"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_program_data"
    description = "program_data and ascii_io libraries"
    topics = ("program_data", "ascii_io")

    options = {
        "with_python_bindings": [True, False],
    }
    default_options = {
        "with_python_bindings": True,
    }

    def validate(self):
        check_min_cppstd(self, "14")
       
    def build_requirements(self):
        self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("flex/2.6.4")
        self.tool_requires("bison/3.8.2")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.9")
        if self.options.with_python_bindings:
            self.tool_requires("stgcore_python/3.11.0")
    
    def requirements(self):
        # Specify that pugixml needs to be available to the users of this package
        self.requires("pugixml/1.14", headers=True, libs=True, run=True)
        self.requires("rapidjson/cci.20230929")
        self.requires("boost/1.83.0")

