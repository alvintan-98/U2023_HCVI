from conan import ConanFile

class pkgRecipe(ConanFile):
    name = "stgcore_python"
    package_type = "application"
    license = "For internal use only"
    author = "STG Core"

    # Binary configuration
    settings = "os", "arch"

    def package_info(self):
        self.cpp_info.includedirs = []
        self.cpp_info.libdirs = []
        self.cpp_info.bindirs = [self.conan_data["versions"][self.version]["path"]]
