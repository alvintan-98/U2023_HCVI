#!/vobs/ui/unison_tools/python/venv/bin/python

import sys
import tarfile
import subprocess
from pathlib import Path
import os
from distutils.version import LooseVersion

# USAGE: package.py BUILDNAME
# Searches /opt/ltx/releases/BUILDNAME for header files (.h and .hxx)
# Skips vendor and SiteConfig directories.
# Verifies all archs have the same set of header files (checks name, not content)
# Tar's up all the files
# Tar filename is determined from UTL_UNISON_VERSION in UnisonRelease.h or
# from the release name

for release in sys.argv[1:]:
    releasePath = Path("/opt/ltx/releases/" + release)
    if not releasePath.is_dir():
        raise Exception("Invalid release, could not find: {}".format(path))

    archs = sorted(list(map(lambda x: x.name, releasePath.glob('x86_64_*'))), key=LooseVersion, reverse=True)

    archPaths = dict()

    unisonVersion = None

    for arch in archs:
        archPaths[arch] = filesToTar = set()
        archPath = releasePath / arch / "customer"

        if unisonVersion is None:
            with open(str(archPath/"unison/ltx/include/UnisonRelease.h")) as file:
                for line in file:
                    parts = line.split()
                    if len(parts) == 3 and parts[1] == 'UTL_UNISON_VERSION':
                        unisonVersion = "U{}".format(parts[2])

        # Get .h and .hxx files under $CUSTOMER_DIR
        def scantree(path, skip=None):
            for entry in os.scandir(path):
                if skip and entry.name in skip:
                    continue
                if entry.is_dir(follow_symlinks=False):
                    yield from scantree(entry.path)
                elif entry.is_file() and (entry.name.endswith(".h") or entry.name.endswith(".hxx")):
                    yield entry

        # but skip vendor/ and SiteConfig/
        for file in scantree(str(archPath), ["vendor","SiteConfig"]):
            path = Path(file.path)
            relPath = path.relative_to(archPath)
            filesToTar.add(relPath)

    
    firstPaths = archPaths.pop(archs[0])
    # If there is more than one arch, make sure they all have the same set of headers
    # Otherwise, investigation is necessary into why they don't.
    # We're not going to check the contents here (Though perhaps we should)
    for arch,paths in archPaths.items():
        if paths != firstPaths:
            raise Exception("{} headers do not match {}".format(arch, archs[0]))

    if unisonVersion is None:
        unisonVersion = release

    finalTarFileName = "{}.tbz".format(unisonVersion)

    with tarfile.open(finalTarFileName, "w:bz2") as archive:

        CUSTOMER_DIR = releasePath / arch / "customer"
        for entry in sorted(firstPaths):
            fullPath = CUSTOMER_DIR / entry
            archive.add(str(fullPath), arcname=str(entry))

        print ("Temp tar file created: {}".format(finalTarFileName))
