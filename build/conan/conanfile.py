from conan import ConanFile
from conan.tools.build import check_min_cppstd
import os


class pkgRecipe(ConanFile):
    name = "unison_conan"
    package_type = "library"
    python_requires = "stgcore_conan-base_cmake/1.0.2"
    python_requires_extend = "stgcore_conan-base_cmake.Base"

    def init(self):
        base = self.python_requires["stgcore_conan-base_cmake"].module.Base
        self.options.update(base.options, base.default_options)

    # Optional metadata
    description = "Unison Conan Support"

    def validate(self):
        check_min_cppstd(self, "20")

    def requirements(self):
        self.requires("stgcore_uipc/1.0.23")
        self.requires(
            "stgcore_common_utils/1.0.11")
        self.requires("stgcore_build_utils/1.0.12")
        self.requires("stgcore_uxi/fa3b9546110dfb0d1420ff86f095177c6cf2bffe")
        self.requires(
            "stgcore_program_data/3ffb5e01cf8468784bbf851d1cdf57d0bc188651")
        self.requires(
            "stgcore_licensing/e6e9160a256531f24bc6bffaad1903e5c07d3323")
        self.requires("boost/1.83.0")
        if "CONAN_PROFILE" in os.environ and os.environ["CONAN_PROFILE"] == "C79_gcc11":
            self.requires("libcurl/8.6.0")
        else:
            self.requires("stgcore_ssh/1.0.8")
            self.requires(
                "stgcore_faproc/9bb79c03ac65b8dac777ee6296a6ca4d75241930")
            self.requires(
                "stgcore_developer/4c2bcb87e7856ae37cae04e207afcb0cad279049")

    def export_sources(self):
        pass

    def set_version(self):
        self.version = "1.0.0"

    def package_info(self):
        pass
