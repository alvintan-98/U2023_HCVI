from conan import ConanFile
from conan.tools.build import check_min_cppstd

class pkgRecipe(ConanFile):
    name = "stgcore_common_utils"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.4"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    url = "https://github.com/Cohu-Inc/stgcore_common_utils"
    description = "Common utilities such as options.cfg parsing, single instance, crash handler, comm utils"
    topics = ("utils")

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")
        self.options["libssh"].shared = True

    def validate(self):
        check_min_cppstd(self, "14")
    
    def build_requirements(self):
        self.tool_requires("cmake/3.29.2")
        self.tool_requires("ninja/1.12.0")
        self.tool_requires("stgcore_clang-format/1.0.2")
        self.tool_requires("stgcore_cmake/1.0.9")
    
    def requirements(self):
        self.requires("boost/1.83.0")
        self.requires("libmnl/1.0.5")
        self.requires("pugixml/1.14")
        self.requires("libcurl/8.6.0")
