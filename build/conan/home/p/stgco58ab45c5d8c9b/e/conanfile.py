from conan import ConanFile
from conan.errors import ConanException, ConanInvalidConfiguration
from conan.tools.build import check_min_cppstd, valid_min_cppstd
from conan.tools.cmake import CMakeToolchain, CMake, cmake_layout, CMakeDeps
from conan.tools.scm import Git
from conan.tools.files import save, load
import os
import shutil
import json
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

    def configure_cmake_toolchain(self, tc, tests = True):
        self.output.info(f"using cmake generator: {tc.generator}")
        if tests and self.conf.get("tools.build:skip_test", default=False):
            tc.variables["BUILD_TESTING"] = False
        # Fix for local dev
        tc.variables["CMAKE_INSTALL_LIBDIR"] = "lib"

    def generate_cmake_presets(self, tc):
        tc.generate()
        if tc.generator == "Ninja Multi-Config":
            # Load the presets file
            presets = json.loads(load(self, "CMakePresets.json"))

            # Replace the build presets
            buildPresets = presets["buildPresets"]
            baseBuildPreset = buildPresets[0]
            buildPresetsDict = {}
            presetAliases = [
                ("release", "Release"),
                ("Release", "Release"),
                ("debug", "Debug"),
                ("Debug", "Debug"),
                ("reldebug", "RelWithDebInfo"),
                ("RelWithDebInfo", "RelWithDebInfo"),
                ("asan", "Asan"),
                ("Asan", "Asan"),
                ("asannh", "AsanNH"),
                ("AsanNH", "AsanNH"),
                ("lsan", "Lsan"),
                ("Lsan", "Lsan"),
                ("tsan", "Tsan"),
                ("Tsan", "Tsan"),
            ]

            if int(str(self.settings.compiler.version)) >= 11:
                presetAliases.append(("ci", "Asan"))
            else:
                presetAliases.append(("ci", "Release"))

            for name, config in presetAliases:
                buildPresetsDict[name] = {
                    **baseBuildPreset,
                    "name": name,
                    "configuration": config,
                }
            presets["buildPresets"] = [v for k,v in buildPresetsDict.items()]

            # Replace the test presets
            testPresets = presets["testPresets"]
            baseTestPreset = testPresets[0]
            testPresetsDict = {}
            for name, config in presetAliases:
                preset = testPresetsDict[name] = {
                    **baseTestPreset,
                    "name": name,
                    "configuration": config,
                }
            presets["testPresets"] = [v for k,v in testPresetsDict.items()]

            # Write it back out
            save(self, "CMakePresets.json", json.dumps(presets, indent=2))

            # If we're multi-config, auto-configure cmake 
            cmake = CMake(self)
            cmake.configure()

    def generate(self, tests = True):
        deps = CMakeDeps(self)
        deps.generate()
        tc = CMakeToolchain(self)
        self.configure_cmake_toolchain(tc, tests)
        self.generate_cmake_presets(tc)

    def build(self):
        cmake = CMake(self)
        cmake.configure()
        cmake.build()
        os.environ["CTEST_OUTPUT_ON_FAILURE"] = "1"
        # os.environ["CTEST_PARALLEL_LEVEL"] = str(os.cpu_count())
        cmake.test()

    def package(self):
        cmake = CMake(self)
        cmake.install()

    def package_info(self):
        self.cpp_info.set_property("cmake_find_mode", "none") # Do NOT generate any files
        self.cpp_info.libdirs = ["lib", "lib64"]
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
