#!/usr/bin/python3

import os
import sys

badLinks = list()

def get_target():
    target = os.environ.get('TARGET_NAME')
    if (not target):
        raise Exception("Error: TARGET_NAME environment variable is not set")
    return target

def get_archname():
    archname = os.environ.get('ARCH_NAME')
    if (not archname):
        raise Exception("Error: ARCH_NAME environment variable is not set")
    return archname

def make_link(source, dest):
    try:
        # print ("linking source: {0} dest: {1}".format(source, dest))
        # make sure the source exists
        if (not os.path.lexists(source)):
            raise Exception("Path {0} does not exist.".format(source))

        parentDir = os.path.dirname(dest)
        # use relative paths for links unless the source is not under /opt/ltx/releases
        # we have a few links to places like /opt/ltx/testers and /opt/ltx/site that we don't
        # want relative
        relpath = os.path.relpath(source, parentDir) if (source.startswith('/opt/ltx/releases')) else source

        # see if the link is already there, and links to the correct place
        if (os.path.lexists(dest)):
            if (os.path.islink(dest)):
                linkpath = os.readlink(dest)
                if (linkpath == relpath):
                    return # nothing to do
            # file exists, but is not the link we want. Remove it
            os.remove(dest);

        # generate the directory if needed
        if (not os.path.exists(parentDir)):
            os.makedirs(parentDir)
            
        # create the link
        os.symlink(relpath, dest)

    except Exception as e:
        raise Exception ("Error: failed to create symlink. {0}".format(e))

def get_latest_buildnumber(target):
    try:
        build_env = os.environ.get('UTL_TPRA_BUILD_NUMBER')
        if (build_env):
            return build_env
        else:
            buildNumbers = []
            for file in os.listdir('/opt/ltx/releases/' + target + '/updates/'):
                buildNumbers.append(file)
            return str(max(buildNumbers))
    except Exception as e:
        raise Exception ("Error: failed to get build number. {0}".format(e))

#
# Action functions for the different action types
def do_link(path, rootPath, targetPath, dot_list_contents):
    global badLinks
    dest = rootPath + path      # link destination: e.g. /opt/ltx/releases/U1909
    source = targetPath + path  # link source: e.g. /opt/ltx/releases/U1909/updates/15120
    if not os.path.exists(source):
        badLinks.append(source)
    make_link(source, dest)
    dot_list_contents.append(path)

def do_script(path, rootPath, targetPath, dot_list_contents):
    # print ("scripting " + path)
    dest = rootPath + path
    source = targetPath + path  # link source: e.g. /opt/ltx/releases/U1909/updates/15120
    source = targetPath + path  # link source: e.g. /opt/ltx/releases/U1909/updates/15120
    if not os.path.exists(source):
        badLinks.append(source)
    make_link(rootPath + "common/scripts/executable.py", dest)
    dot_list_contents.append(path)

def do_error(path, rootPath, targetPath, dot_list_contents):
    print ("invalid action for " + path)

def do_none(path, rootPath, targetPath, dot_list_contents):
    # print ("skipping " + path)
    pass

def add_special_link(rootPath, sourcePath, destPath, dot_list_contents):
    src = sourcePath if sourcePath.startswith('/') else rootPath + sourcePath
    dst = destPath if destPath.startswith('/') else rootPath + destPath
    make_link(src, dst)
    dot_list_contents.append(destPath)

#
# create a file top_level.list to be used for packaging the
# top level soft links
def make_dot_list_file(dot_list_contents):
    # create the .list file
    for i, entry in enumerate(dot_list_contents):
        if len(entry) > 0 and entry[0] == '/':
            entry = entry[1:]

        dot_list_contents[i] = entry.replace('x86_64_linux_3.10.0', '$ARCH_NAME')

    dot_list_contents.sort()

    # create the top_level.list file for packaging
    with open("top_level.list", "w") as list_file:
        for entry in dot_list_contents:
            list_file.write(entry + '\n')

def parse_csv_file(file):
    fileList = []
    archname = get_archname()

    with open(file, "r") as file:
        fileStr = file.read()
        fileLines = fileStr.split('\n')
        for line in fileLines:
            if (len(line) > 0 and line[0] != '#'):
                line = line.replace("$ARCH_NAME", archname)
                fields = line.split(",")
                for index, field in enumerate(fields):
                    fields[index] = field.strip()
                fileList.append(fields)
    return fileList

#
# main
def main():
    dot_list_contents = []
    try:
        target = get_target()
        buildNumber = get_latest_buildnumber(target)
        rootPath = "/opt/ltx/releases/{0}/".format(target)
        targetPath = "/opt/ltx/releases/{0}/updates/{1}/".format(target, buildNumber)

        print ("Creating top level links for update directory: {0}".format(targetPath))

        # execute the designated action on each entry
        actions = { 'link' : do_link, 'script': do_script }
        for entry in parse_csv_file("top_level_files.csv"):
            # print (entry[0] + '-' + entry[1])
            sourcePath = entry[0]
            action = entry[1].lower()
            do_func = actions.get(action, do_none)
            do_func(sourcePath, rootPath, targetPath, dot_list_contents)

        # create soft links between files and directories in the top level
        for entry in parse_csv_file("top_level_links.csv"):
            sourcePath = entry[0]
            destPath = entry[1]
            # print ("{0} -> {1}".format(destPath, sourcePath))
            add_special_link(rootPath, sourcePath, destPath, dot_list_contents)

        # make the .list file for packaging
        make_dot_list_file(dot_list_contents)

    except Exception as e:
        print ("Error: failed to generate top-level release directory structure\n{0}".format(e))
        exit(1)


if __name__ == "__main__":
    main()
    if badLinks and "-unit_test" in sys.argv:
        print(f"\n{len(badLinks)} broken link(s) found. Remove from make_top_level.py if needed.")
        for source in badLinks:
            print(f"ERROR: Source link does not exist: {source}")
        sys.exit(1)  # Non-zero exit code indicates error
    sys.exit(0)
