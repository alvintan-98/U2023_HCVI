#!/usr/bin/python3
import sys
import os
import xml.etree.ElementTree as ET

def get_target_off_location():
    strPath = os.path.realpath(__file__)
    nmFolders = strPath.split(os.path.sep)
    return nmFolders[-4]

def fix_links(absPath):
    retVal = os.path.abspath(absPath)
    # Make sure we are in the link that is pointing to this script
    linkPath = os.readlink(absPath)
    while os.path.islink(linkPath):
        retVal = linkPath
        linkPath = os.readlink(retVal)
    loc = retVal.rfind("/")
    return os.path.realpath(retVal[0:loc]) + "/" + retVal[loc:]
    
def get_executable_path(target):
    absPath = fix_links(__file__)
    archName = ""
    buildString = "/" + target + "/"
    loc = absPath.find(buildString)
    return  absPath[loc+len(buildString):].replace("working/","")

def get_build_path(target):
    absPath = os.path.realpath(__file__)
    buildString = "/" + target + "/"
    loc = absPath.find(buildString)
    return  absPath[:loc + len(buildString)]

class xmlInfo:
    def __init__(self):
        self.version = None
        self.buildNumber = None

def get_build_number_from_file(xmlFile):
    versionRet = None
    buildNumberRet = None
    if os.path.isfile(xmlFile):
        tree = None
        try:
            tree = ET.parse(xmlFile)
        except Exception as e:
            print("Failed to parse '"+xmlFile+"' {0}".format(e))
            exit(1)
        root = tree.getroot()
        for qualifiedRelease in root.iter('QualifiedRelease'):
            for version in qualifiedRelease.iter('Version'):
                versionRet = version.text
                break
            for buildNumber in qualifiedRelease.iter('BuildNumber'):
                buildNumberRet = buildNumber.text
                break
        if not versionRet:
            print ("Failed to find Version in: "+ xmlFile)
            exit(1)
        if not buildNumberRet:
            print ("Failed to find BuildNumber in: "+ xmlFile)
            exit(1)
    return buildNumberRet, versionRet

def get_default_buildnumber(target):
    xmlFile = os.environ.get('UTL_TPRA_BUILD_NUMBER_UNIT_TEST')
    if not xmlFile:
        xmlFile = "/opt/ltx/site/"+target+"Default.tpra"
    else:
        xmlFile = xmlFile + "/" + target+"Default.tpra"
    if os.path.isfile(xmlFile):
        buildNumber, version = get_build_number_from_file(xmlFile)
        if version != target:
            print ("Version in file doesn't match the filename in: " + xmlFile)
            exit(1)
        return buildNumber
    return None

def get_latest_buildnumber(target):
    try:
        build_env = os.environ.get('UTL_TPRA_BUILD_NUMBER')
        if (build_env):
            return build_env
        site_file = get_default_buildnumber(target)
        if (site_file):
            return site_file
        latestBuild = get_build_path(target) + "/" + "/tpra_files/LatestBuild.tpra"
        if os.path.isfile(latestBuild):
            buildNumber, version = get_build_number_from_file(latestBuild)
            return buildNumber
    except Exception as e:
        print ("Failed to get build number. {0}".format(e))
        exit(1)
    print ("Failed to get build number.")
    exit(1)

def runExecutable(executablePath):
    sys.argv[0] = executablePath
    os.execv(executablePath, sys.argv)

def main():
    target = get_target_off_location()
    path = os.path.abspath(get_build_path(target) + "/" + "/updates/" + get_latest_buildnumber(target) + "/" + get_executable_path(target))
    if os.path.isfile(os.path.realpath(path)):
        runExecutable(path)
    else:
        print("Cannot find excutable: " + path)
        exit(1)

if __name__ == "__main__":
    main()

