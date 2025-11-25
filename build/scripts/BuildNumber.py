#! /usr/bin/python
import time
import os
import sys
import subprocess

buildNumberFile = str()
buildNumber = str()

if (len(sys.argv) > 1):
    buildNumberFile = sys.argv[1]

try:
    if (buildNumberFile and os.path.exists(buildNumberFile)):
        with open(buildNumberFile, "r") as file:
            buildNumber = file.read()
except Exception as e:
    print ("Error reading buildNumber file {0}: {1} \n".format(buildNumberFile, e))

if (buildNumber == ""):
    baselineDateStr = subprocess.check_output(['/user/tools/bld_utils/bin/view2bldate','-p'])
    year = int(baselineDateStr[0:4])
    month = int(baselineDateStr[4:6])
    day = int(baselineDateStr[6:])
    buildNumberInt = (((year - 2017) * 367) + ((month - 1) * 31) + (day - 1)) * 100
    if (buildNumberInt <= 0):
        buildNumberInt = 999999 # fix for corner case when stream is older than 2017
    buildNumber = str(buildNumberInt)

    if (buildNumberFile):
        with open(buildNumberFile, "w") as file:
            file.write("{0}".format(buildNumber))

print (buildNumber)
