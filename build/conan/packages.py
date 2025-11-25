#!/opt/ltx/python/3.11/bin/python3

import json
from pathlib import Path

with open("build_packages/install.json", "r") as f:
    data = json.load(f)

with open("packages.mk", 'w') as out:
    enabled_packages = []
    for req in data["graph"]["nodes"]["0"]["info"]["requires"]:
        (name, version) = req.split('/')
        cmake = Path("packages") / f"{name}.cmake"
        if not cmake.exists():
            continue
        enabled_packages.append(name)
        print(f"CONAN_PACKAGE_VERSION_{name} := {version}", file=out)

    print(f"ENABLED_PACKAGES := {' '.join(enabled_packages)}", file=out)