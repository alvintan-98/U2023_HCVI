#!/usr/bin/env python3

import os
import sys
import subprocess
import time
import glob
import datetime

# check command line arguments for important args
skipInput = False
endEarly = False
for arg in sys.argv:
    if arg.lower() == "help" or arg.lower() == "-help" or arg.lower() == "--help" or arg.lower() == "-h":
        os.system("cat /user/dcvtools/bin/READMEcollectDCVDataPlus.txt")
        sys.exit()
    elif arg == "-f":
        skipInput = True
    elif arg.lower() ==  "-end":
        endEarly = True

# set user defined variables
if skipInput: # with command line args
    for i in range(len(sys.argv)):
        if sys.argv[i].lower() == "calfiles":
            copyCal = "y"
        elif sys.argv[i].lower() == "appendstring":
            customDir = "y"
            try:
                customNameDir = sys.argv[i+1]
            except IndexError:
                print("No directory name inputted. Standard naming used.")
                customDir = "n"
else: # with inputs
    copyCal = input("Copy calfiles? (y/n): ").lower()
    while copyCal != "y" and copyCal != "n":
        print("Please answer with y or n")
        copyCal = input("Copy calfiles? (y/n): ").lower()

    customDir = input("Append to directory name? (y/n): ").lower()
    while customDir != "y" and customDir != "n":
        print("Please answer with y or n")
        customDir = input("Append to directory name? (y/n): ").lower()
    if customDir == "y":
        customNameDir = input("Append string: ")

stopAfter = 10000000000
if endEarly:
    stopAfter = int(input("Stop after how many seconds? "))

currentDate = datetime.date.today().strftime("%Y%m%d")
currentTime = datetime.datetime.now().strftime("%H%M%S")

# Create subdirectory in /opt/ltx_nic/checker_dlog
targetDir = "/opt/ltx_nic/checker_dlog/" + currentDate
if not os.path.isdir(targetDir):
    os.system("mkdir " + targetDir)

# Save previous stdfs in subdirectory
print("Storing previous stdfs.")
os.system("mv /opt/ltx_nic/checker_dlog/*.std* " + targetDir)

# Create directory for host in /user/dcv_char if not there
targetDir = "/user/dcv_char/" + subprocess.getoutput('hostname')
if not os.path.isdir(targetDir):
    os.system("mkdir " + targetDir)

# Create a new directory in dcv_char with the current date, time, and build
if subprocess.getoutput('printenv TARGET_NAME') == "development":
    targetDir = targetDir + "/" + currentDate
else:
    targetDir = targetDir + "/" + currentDate + "_" + subprocess.getoutput('printenv TARGET_NAME')
# Option to append to directory name
if customDir == "y":
    targetDir = targetDir + "_" + customNameDir

if not os.path.isdir(targetDir):
    os.system("mkdir " + targetDir)
else:
    # if targetDir already exists,
    # create a new directory with timestamp appended
    targetDir = targetDir + "_" + currentTime
    os.system("mkdir " + targetDir)

# Check if dataviewer log path is defined
user = subprocess.getoutput("whoami")
if user != "envdiag":
    configFile = "/u/" + user + "/.smcplus_config/smcplus.conf"
else:
    configFile = "/home/" + user + "/.smcplus_config/smcplus.conf"
dataviewerPath = ""
outputToFile = "no"
with open(configFile) as f:
    lines = f.read().splitlines()
for line in lines:
    if line.startswith("OutputToFile="):
        outputToFile = line.split('=')[-1].strip()
    if line.startswith("PathStdFileName="):
        dataviewerPath = line.split('=')[-1].strip()
if dataviewerPath == "" or outputToFile == "no":
    print("Dataviewer Log will not automatically be saved. There are two options to save the dataviewer log.")
    print("    1 - Save dataviewer log manually to " + targetDir)
    print("    2 - Edit config settings by going to Edit->Preferences->Dataviewer Logs, checking 'Output to file:', and choosing a path")
    input("Press enter to proceed")

for i in range(10, 0, -1):
    print("Launching SMC+ in " + str(i) + " seconds. Press ctrl+c to abort.")
    time.sleep(1)

os.system("/opt/ltx/bin/launcher -f -maint -nodisplay -r BoardUser")

# Wait for SMC+ to exit or force exit after inputted time
c = 1
counter = 0
while c > 0:
    time.sleep(5)
    c = int(subprocess.getoutput("ps -ef | grep -E 'utlrt|dataviewer|optool|errorTool|restart_tester|start_diag' | grep -vw grep | wc -l"))
    counter += 5
    if endEarly:
        if counter >= stopAfter:
            os.system("ps -ef | grep -E 'utlrt|dataviewer|optool|errorTool|faproc|smcplus|restart_tester|pwrup|start_diag|utlmon' | grep -vw grep | cut -c10-15 | xargs kill -9")
            counter = 0

print("SMC+ Closed. Copying data.")

# Copy over the latest cmiLog from /opt/ltx_nic/log/
list_of_files = glob.glob('/opt/ltx_nic/log/*.cmilog')
latest_file = max(list_of_files, key=os.path.getctime)
print("Copying cmiLog")
os.system("cp -p " + latest_file + " " + targetDir)

# Copy error log from/opt/ltx_nic/log
print("Copying error log")
os.system("cp -p /opt/ltx_nic/log/error.log " + targetDir)

# Copy stdf files
list_of_stdfs = glob.glob('/opt/ltx_nic/checker_dlog/*.std*')
stdfDir = "/opt/ltx_nic/checker_dlog/"

#do the stdChecker. Need to do this before zipping the std files
os.environ['STDFCheckerGuard_FILE_TestNamesToSkip']="/user/dcvtools/STDFCheckerGuard/TestNamesToSkip.txt"
os.environ['STDFCheckerGuard_MAX_LOG_PER_SLOT']="20"
stdfChkFileName = targetDir+"/STDFCheckerGuard_" + subprocess.getoutput('hostname')
cmd_STDFChecker = "/user/dcvtools/STDFCheckerGuard/bin/STDFCheckerGuard " + stdfDir + " 0.9 > " + stdfChkFileName
print("Running cmd > " + cmd_STDFChecker)
os.system(cmd_STDFChecker )

print("Copying stdfs")
for stdf in list_of_stdfs:
    os.system("gzip " + stdf)
os.system("mv " + stdfDir + "*.std* " + targetDir)

dataViewerFile=""
# Copy dataviewer log
print("Copying dataviewer log")
with open(configFile) as f:
    lines = f.read().splitlines()
for line in lines:
    if line.startswith("PathStdFileName="):
        dataviewerPath = line.split('=')[-1].strip()
if dataviewerPath == "":
    print("Dataviewer Log path still not defined.")
else:
    list_of_files = sorted(glob.glob(dataviewerPath + "/smc*"), key= lambda file: os.path.getctime(file))
    latest_file = ""
    for item in list_of_files[::-1]:
        with open(item) as f:
            lines = f.read().splitlines()
        for line in lines:
            if line.startswith("Host Name") and latest_file == "":
                test = line.split(' ')[-1].strip()
                if test == subprocess.getoutput('hostname'):
                    latest_file = item
                    break
        if latest_file != "":
            break
    os.system("cp -p " + latest_file + " " + targetDir)
    dataViewerFile=latest_file

email_list = 'adel.sawaya@cohu.com sukhjot.bassi@cohu.com hossein.moghadam@cohu.com'

cmd_mail = "mail -s STDFCheckerGuard_" + subprocess.getoutput('hostname') + "_"+ targetDir+" " + email_list + "  < " + stdfChkFileName

if (dataViewerFile !="") :
    MAXmessage_size_limit = 9000000# 1024000
    dataviewerFileSize = os.path.getsize(dataViewerFile)
    print("dataviewerFileSize = " , dataviewerFileSize)

    if (dataviewerFileSize < MAXmessage_size_limit):
        cmd_mail = "mail -s STDFCheckerGuard_" + subprocess.getoutput('hostname') + "_"+ targetDir + " -a " + dataViewerFile +" "+ email_list + "  < " + stdfChkFileName

print("Running cmd > " + cmd_mail)
os.system(cmd_mail)

# Copy unison config
print("Copying unison config")
os.system("cp -p /opt/ltx_nic/pwrup/unison_config " + targetDir)

# Option to copy calfiles
if copyCal == "y":
    os.system("/user/dcvtools/bin/cal_snapshot " + targetDir + "/calfiles")

print("Data Transfer Complete")
print("Data can be found in " + targetDir)
