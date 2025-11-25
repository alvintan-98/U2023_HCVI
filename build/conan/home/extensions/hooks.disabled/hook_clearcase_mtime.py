import os
from pathlib import Path
from conans.paths import CONAN_MANIFEST
from conans.util.files import load
from conans.model.manifest import FileTreeManifest

def post_package_info(conanfile):
    m = FileTreeManifest.load(conanfile.package_folder)
    for (file,_sum) in m.file_sums.items():
        file_path = Path(conanfile.package_folder) / file
        assert file_path.exists()
        os.utime(file_path, (m.time, m.time))
