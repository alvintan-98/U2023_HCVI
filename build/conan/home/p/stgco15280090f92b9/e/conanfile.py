from conan import ConanFile
from conan.errors import ConanException, ConanInvalidConfiguration
from conan.tools.build import check_min_cppstd, valid_min_cppstd
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.scm import Git
import os
import shutil
from io import StringIO

def git_version(c):
    if c.version != None:
        return

    git = Git(c)

    tag = None
    try:
        # If there is a tag exactly matching this commit, use the tagname for the version
        tag = git.run("describe --tags")
    except:
        pass

    if tag != None:
        c.version = tag
    else:
        # Otherwise use the commit revision
        c.version = git.get_commit()[:8]

class Base:
    # Optional metadata
    license = "For internal use only"
    author = "STG Core"

    # Binary configuration
    settings = "os", "compiler", "build_type", "arch"
    options = {
        "shared": [True, False],
        "fPIC": [True, False],
    }
    default_options = {
        "shared": False,
        "fPIC": True,
    }
    
    def export_sources(self):
        git = Git(self)
        files = git.run("ls-files --full-name --cached --exclude-standard")
        files = files.splitlines()
        for i in files:
            dst =  os.path.join(self.export_sources_folder, i)
            os.makedirs(os.path.dirname(dst), exist_ok=True)
            shutil.copy2(i, dst, follow_symlinks=False)

    def set_version(self):
        git_version(self)

    def config_options(self):
        if self.settings.os == "Windows":
            self.options.rm_safe("fPIC")

    def configure(self):
        if self.options.shared:
            self.options.rm_safe("fPIC")

    def layout(self):
        cmake_layout(self)

    def generate(self, tests = True):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self, generator="Ninja")
        if tests and self.conf.get("tools.build:skip_test", default=False):
            tc.variables["BUILD_TESTING"] = False
        # Fix for local dev
        tc.variables["CMAKE_INSTALL_LIBDIR"] = "lib"
        tc.generate()

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        os.environ["CTEST_OUTPUT_ON_FAILURE"] = "1"
        os.environ["CTEST_PARALLEL_LEVEL"] = str(os.cpu_count())
        cmake.test()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.set_property("cmake_find_mode", "none") # Do NOT generate any files
        if self.recipe_folder == self.package_folder:
            # Editable packages:
            self.cpp_info.builddirs.append(self.folders.build)
        else:
            self.cpp_info.builddirs.append(os.path.join("lib", "cmake"))

    @property
    def _python_executable(self):
        exe = self.options.get_safe("python_executable") or shutil.which("python3")
        return str(exe).replace("\\", "/")

    @property
    def _node_executable(self):
        exe = self.options.get_safe("node_executable") or shutil.which("node")
        return str(exe).replace("\\", "/")

    def _run(self, command):
        output = StringIO()
        self.output.info(f"running {command}")
        try:
            self.run(command, output, scope="run")
        except ConanException:
            self.output.info("(failed)")
            return None
        output = output.getvalue()
        return output.strip()

    @property
    def _python_version(self):
        output = self._run(f'"{self._python_executable}" -c "import sys; print(\'{{}}.{{}}\'.format(sys.version_info[0], sys.version_info[1]))"')
        return output if output != "None" else None

    @property
    def _node_version(self):
        return self._run(f'"{self._node_executable}" -p process.versions.node')


class PyReq(ConanFile):
    name = "stgcore_conan-base_cmake"
    package_type = "python-require"

    def set_version(self):
        git_version(self)
