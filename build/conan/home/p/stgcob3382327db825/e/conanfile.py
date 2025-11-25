from conan import ConanFile
from conan.tools.build import check_min_cppstd, valid_min_cppstd
from conan.tools.cmake import CMakeToolchain, CMakeDeps
from pathlib import Path
import platform

class pkgRecipe(ConanFile):
    name = "stgcore_uipc"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.4"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_uipc"
    description = "Unison interprocess protocol"
    topics = ("idl", "uipc")

    options = {
        "with_python_bindings": [True, False],
        "with_node_bindings": [True, False],
    }
    default_options = {
        "with_python_bindings": True,
        "with_node_bindings": True,
    }

    def validate(self):
        check_min_cppstd(self, "14")
    
    def build_requirements(self):
        if platform.libc_ver()[1] != "2.12":
            self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.9")
        if self.options.with_python_bindings:
            self.tool_requires("stgcore_python/3.11.0")
        if self.options.with_node_bindings:
            self.tool_requires("stgcore_nodejs/18.16.0")
    
    def requirements(self):
        if self.options.with_python_bindings:
            self.requires("rapidjson/cci.20230929", transitive_headers=True)
            self.requires("pybind11/2.11.1", transitive_headers=True)
        self.test_requires("stgcore_build_utils/1.0.11")

    def config_options(self):
        if self.settings.os == "Windows":
            self.options.rm_safe("fPIC")
        
        # If we don't have c++17, no python or node bindings
        if not valid_min_cppstd(self, 17):
            self.options.with_python_bindings = False
            self.options.with_node_bindings = False

    def generate(self):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        tc.variables["WITH_NODE_BINDINGS"] = self.options.with_node_bindings
        tc.variables["WITH_PYTHON_BINDINGS"] = self.options.with_python_bindings
        if self.conf.get("tools.build:skip_test", default=False):
            tc.variables["BUILD_TESTING"] = False
        tc.variables["CMAKE_INSTALL_LIBDIR"] = "lib"
        super().configure_cmake_toolchain(tc)
        super().generate_cmake_presets(tc)

