#!/usr/bin/env python
# Copyright (c) 2003 ActiveState Corp. All rights reserved.

"""
    Fixup #! lines in installed Python files post-installation.

    Usage:
        python fixup_shebang.py [<options>...] <imageDir> <installDir>

    Options:
        -h, --help      Show this help and exit.
        -q, --quiet     Don't print status output.

    Processes files recursively under the <installDir>/bin tree.
    Currently it will change this shebang line:
        #!<imageDir>/bin/python
    to this shebang line:
        #!<installDir>/bin/python
"""
# Implementation Notes:
# - XXX This _may_ have to grow to process to whole installDir, but
#   currently only scripts in the installed bin dir matter.
#

import os
import sys
import getopt

#---- globals

quiet = 0 # boolean indicating if status output should not be printed

#---- utility functions

def _is_binary(filename):
    """Return true iff the given filename is binary.

    Raises an EnvironmentError if the file does not exist or cannot be
    accessed.
    """
    fin = open(filename, 'rb')
    try:
        CHUNKSIZE = 1024
        while 1:
            chunk = fin.read(CHUNKSIZE)
            if '\0' in chunk: # found null byte
                return 1
            if len(chunk) < CHUNKSIZE:
                break # done
    finally:
        fin.close()

    return 0
    

def _fixup_shebang_in_dir((imageDir, installDir), dirname, filenames):
    for filename in filenames:
        filepath = os.path.join(dirname, filename)
        if _is_binary(filepath): continue
        # determine if this file a shebang line we should change
        fin = open(filepath, 'r')
        try:
            lines = fin.readlines()
        finally:
            fin.close()
        if not lines[0].startswith("#!"+imageDir):
            continue
        # fixup the shebang line in this file
        if not quiet:
            print "Fixing up shebang line in '%s'." % filepath
        lines[0] = "#!%s/bin/python\n" % installDir
        fout = open(filepath, 'w')
        try:
            fout.write(''.join(lines))
        finally:
            fout.close()


#---- main routines

def fixup_shebang(imageDir, installDir):
    if not quiet:
        print "Fixing up shebang lines: '%s' to '%s'" % (imageDir, installDir)

    expandedImageDir = os.path.expanduser(imageDir)
    expandedInstallDir = os.path.expanduser(installDir)

    processingDir = os.path.join(expandedInstallDir, "bin")
    if not os.path.isdir(processingDir):
        sys.stderr.write("Error fixing up shebang lines: '%s' does not exist\n"
                         % processingDir)
        return 1

    os.path.walk(processingDir,
                 _fixup_shebang_in_dir,
                 (expandedImageDir, expandedInstallDir))


def main(argv):
    # process the options
    try:
        optlist, args = getopt.getopt(argv[1:], "hq", ["help", "quiet"])
    except getopt.GetoptError, ex:
        msg = "%s: ERROR: %s\n" % (argv[0], ex)
        sys.stderr.write(msg)
        sys.stderr.write(__doc__)
        return 1
    for opt, optarg in optlist:
        if opt in ('-h', '--help'):
            print __doc__
            return 0
        elif opt in ('-q', '--quiet'):
            global quiet
            quiet = 1

    # get arguments
    if len(args) != 2:
        sys.stderr.write("%s: ERROR: incorrect number of arguments\n"\
                         % argv[0])
        sys.stderr.write(__doc__)
        return 1
    imageDir, installDir = args

    return fixup_shebang(imageDir, installDir)


if __name__ == '__main__':
    sys.exit( main(sys.argv) )

