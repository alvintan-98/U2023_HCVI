#!/vobs/source/third_party/python/venv/bin/python

import argparse
import sys
import subprocess
import os

def run(cmd, *args):
    return subprocess.run([cmd, *args], stdout=subprocess.PIPE, stderr=subprocess.PIPE)

try:
    parser = argparse.ArgumentParser(description="Merges multiple .a's into a single .a")
    parser.add_argument('input', nargs='+', default=None, help=".a's to merge")
    parser.add_argument('--output', required=True, type=str, help="Output filename")
    parser.add_argument('--tempdir', required=True, type=str, help="Temporary directory used to unpack the .a's")

    args = parser.parse_args();

    inputs = [os.path.abspath(path) for path in args.input]
    output = os.path.abspath(args.output)
    tempdir = os.path.abspath(args.tempdir)

    print("Inputs:  {}".format(", ".join(inputs)))
    print("Tempdir: {}".format(tempdir))
    print("Output:  {}".format(output))

    allFiles = []

    os.makedirs(tempdir, exist_ok=True)
    os.chdir(tempdir)
    for file in inputs:
        out = run("/usr/bin/ar", "-xv", file)
        if out.returncode != 0:
            raise RuntimeError(out.stderr)
        files = [x[4:] for x in filter(None,out.stdout.decode("utf-8").split("\n"))]

        allFiles.extend(files)


    out = run("/usr/bin/ar", "-rs", output, *allFiles)
    if out.returncode != 0:
        raise RuntimeError(out.stderr)
    print("Done")

except Exception as inst:
    print(inst)
    sys.exit(1)