##################################################################################################
##################################################################################################
# SQA CURI TESTING SCRIPT
# USAGE: 
## Automatic: run.py
#### Determines workstation operating system, architecture, installed CURI, and GPIB/TTL installed
#### Prompts for software release and CURI version
#### Decides which tests to run based on compatibility specified in README files
#### Copies said tests to local directory for compilation and running
#### Sets up environment and opens xterm in directory of each test, ready for testing
#
## Manual: run.py --manual <test1> <test2> <test3> ...
##################################################################################################
##################################################################################################

import os
from os import listdir
from os import path
import re
import sys
import time
import string
import filecmp

########################################################### Global Dictionaries and Variables ##################################################################

testDict = {}
skippedTestsDict = {}
manualTestDict = {}
manualSkipsDict = {}
methodCompilerPathDict = {}
configDict = {}
timeStamp = time.strftime("%Y%m%d-%H%M%S")
workingDir = "/user/tools/sqa/CURI/"
localDir = "/u/sqa/Test_Cases/CURI/testing/"
resultsDir = "/u/sqa/Test_Cases/CURI/testResults/"
 

################################################################################################################################################################
######################################### Get Operating System and CentOS/RedHat distribution and architecture #################################################

def distribution():
	readOS = os.popen("uname -a").read()
	ker = readOS.split(" ")[2]
	kerNum = ker.split("-")[0]

	if kerNum == "2.6.9":
		dist = "C4"
	elif kerNum == "2.6.32":
		dist = "C6"
	elif kerNum == "3.10.0":
		dist = "C7"
	elif kerNum == "2.4.21":
		dist == "R3"
	else:
		dist == "-"
	
	return dist

def printDistribution(d):
	if d == "C4":
		temp = os.popen("lsb_release -a").read()
		dist0 = temp.split("\n")[2]
		printD = dist0.split(":")[1]
	elif d == "C6":
		printD = "CentOS release 6.2"
	elif d == "C7":
		printD = "CentOS release 7.2"
	elif d == "R3":
		printD = "Redhat 3"
	else:
		printD = "Unknown distribution."

	return printD

def architecture():
	readOS = os.popen("uname -a").read()
	arch = readOS.split(" ")[11]
	if arch == "x86_64":
		retArch = "64b"
	else:
		retArch = ""
	return retArch

################################################################################################################################################################

def swRelease():
	if os.path.exists("/opt/ateTools/curi/unison"): #Unison
		rev = "unison"
	elif os.path.exists("/opt/ateTools/curi/CURI"): #Diamond
		rev = "diamond"
	else:
		rev = "envision"
	return rev

################################################################################################################################################################
########################################### Choose the CURI version and determine the CURI architecture ########################################################

def versionCURI(revision):
	if revision == "unison":
		vers = os.popen("ls /opt/ateTools/curi | grep ^CURI").read()
	elif revision == "diamond":
		vers = os.popen("ls /opt/ateTools/curi/CURI | grep ^CURI").read()
	else:
		vers = ""

	print "\nCURI versions installed: \n", vers
	versCURI = raw_input("Which CURI version would you like to use? [copy/paste one of the above options]\n")

	return versCURI

def archCURI(installedCURI):
	if re.search("x86_64", installedCURI):
		retArchCURI = "64b"
	else:
		retArchCURI = ""
	return retArchCURI

################################################################################################################################################################
###################################### Choose the Unison release based on CURI architecture and CentOS release #################################################

def chooseRevision(curiArch, distr):
        release = []
	if curiArch == "64b":
		release += ["U1709"]
                release += ["U1803"]
	else:
		if distr == "C4":
			release += ["U4.2.1"]
		else:
			release += ["U1703"]

	return release

################################################################################################################################################################
#################################################### Determine which hardware is installed #####################################################################

def getDriver(centosRelease, unisonRelease):
        driver = []

        #--------------------------------------------------------------------------------------#
        print "Installed external equipment drivers:"
        driverGPIB = os.popen("rpm -qa | grep -i gpib").read()
	betaGPIB = False
	if driverGPIB == "":
		driverGPIB = os.popen("rpm -qa | grep -i ni488").read()
		if driverGPIB != "":
			betaGPIB = True	

	if driverGPIB != "":
		print "GPIB: ", driverGPIB
		if betaGPIB == True:
			print "Caution: Unofficial GPIB Driver"
		gpibInstalled = True
                
                if os.path.exists("/dev/serial/by-id") and centosRelease == "C7" and compatibleRevision(unisonRelease, "U1803+"):
                        interfaceUSBGPIB = os.popen("ls /dev/serial/by-id | grep usb-Prologix_Prologix_GPIB-USB__Controller").read()
                        while interfaceUSBGPIB == "" and gpibInput != "s":
                                if gpibInput == "d":
                                        print "USB GPIB Device still not found.\n"
                                print "To test USB-GPIB, please plug in USB GPIB Device."
                                gpibInput = raw_input("Enter d when done, or s to skip\n")
                        finalInterfaceUSBGPIB = os.popen("ls /dev/serial/by-id | grep usb-Prologix_Prologix_GPIB-USB__Controller").read() 
                        if finalInterfaceUSBGPIB != "":
                                print "USB-GPIB: ", finalInterfaceUSBGPIB
                                driver.append("USB-GPIB")
                        else:
                                print "Proceeding without USB-GPIB device."
	else:
		print "No GPIB found."
		gpibInstalled = False

        driverTTL = os.popen("rpm -qa | grep -i ttl | grep -v nettle | grep -iv USB").read()

        if driverTTL != "":
                print "TTL: ", driverTTL
                ttlInstalled = True
        else:
                print "No TTL found.\n"
                ttlInstalled = False

        #--------------------------------------------------------------------------------------#
	print "Devices present:"
        interfaceGPIB = os.popen("lspci | grep -i gpib").read()
        if interfaceGPIB != "":
                print "GPIB: ", interfaceGPIB
                if gpibInstalled:
                        driver.append("GPIB")
        else:
                print "No PCI GPIB card found."

        interfaceTTL = os.popen("lspci | grep -i 'National Instruments' | grep -iv gpib | grep -iv usb").read()
        if interfaceTTL != "":
                print "TTL: ", interfaceTTL
                if ttlInstalled:
                        driver.append("TTL")
        else:
                print "No PCI TTL card found."

        #--------------------------------------------------------------------------------------#
        driverUsbTTL = os.popen("rpm -qa | grep -i ttl | grep -i usb").read()
        if driverUsbTTL != "":
                print "USB-TTL driver detected: ", driverUsbTTL
                interfaceUSBTTL = os.popen("lsusb | grep 1605:8003").read()
                userInput = ""
                while interfaceUSBTTL == "" and not userInput == "s" and centosRelease == "C7" and compatibleRevision(unisonRelease, "U1803+"):
                        if userInput == "d":
                                print "USB TTL Device still not found.\n"
                        print "Please plug in USB TTL Device for ", driverUsbTTL
                        userInput = raw_input("Enter d when done, or s to skip\n")
                finalInterfaceUSBTTL = os.popen("lsusb | grep 1605:8003").read()
                if finalInterfaceUSBTTL != "":
                        print "USB-TTL: ", finalInterfaceUSBTTL
                        driver.append("USB-TTL")
                else:
                        print "Proceeding without USB-TTL device.\n"
        else:
                print "No USB-TTL driver found.\n"

        interfaceUSBTTL2 = os.popen("lsusb | grep 1605:0003").read()
        if interfaceUSBTTL2 != "":
                print "USB-TTL: ", interfaceUSBTTL2, "\n Device is connected but driver is not installed."

        #--------------------------------------------------------------------------------------#
        if os.path.exists("/dev/serial/by-id"):
                interfaceSerialUSB = os.popen("ls /dev/serial/by-id | grep usb-Prolific_Technology_Inc._USB-Serial_Controller").read()
                if interfaceSerialUSB != "":
                        print "USB-Serial: ", interfaceSerialUSB
                        driver.append("USB-Serial")
                else:
                        print "Serial-USB not found."

                interfaceUSBGPIB = os.popen("ls /dev/serial/by-id | grep usb-Prologix_Prologix_GPIB-USB__Controller").read()
                if interfaceUSBGPIB != "":
                        print "USB-GPIB: ", interfaceUSBGPIB
                        driver.append("USB-GPIB")
                else:
                        print "USB-GPIB not found."
        else:
                print "USB-Serial not found."
                print "USB-GPIB not found."

        return driver

################################################################################################################################################################
################################################### Helper functions to determine compatibility ################################################################

def numberRelease(releaseString):
        retVal = 0.0
        direction = 0
        if releaseString[len(releaseString) - 1] == '+':
                releaseString = releaseString.rstrip('+')
                direction = 1
        elif releaseString[len(releaseString) - 1] == '-':
                releaseString = releaseString.rstrip('-')
                direction = -1
        trimmedString = releaseString[1:]
        seperatedPointValues = trimmedString.split('.')
        div = 1.0
        for num in seperatedPointValues:
		numCleaned = num.strip(string.ascii_letters)
		if len(numCleaned) == 0:
			continue
                retVal += int(numCleaned)/div
                div *= 1000
        return retVal, direction


def deltaCheck(floatNum):
        return floatNum < 0.000001


def releaseNumComparison(myReleaseNum, otherReleaseNum):
        if otherReleaseNum[1] == 0:
                netDifference = abs(myReleaseNum[0] - otherReleaseNum[0])
                return deltaCheck(netDifference)
        if otherReleaseNum[1] == 1:
                return myReleaseNum[0] >= otherReleaseNum[0]
        return myReleaseNum[0] < otherReleaseNum[0]


def compatibleRevision(currentRevision, requiredRevisions):
	currentRevisionValue = numberRelease(currentRevision)
        requiredRevisionValue = numberRelease(requiredRevisions)
        if releaseNumComparison(currentRevisionValue, requiredRevisionValue):
                return True
	return False


def osCompatible(thisOS, applicableOSs):
	if thisOS in applicableOSs:
		return True
	for eachOS in applicableOSs:
		if eachOS[-1] == '+':
			if int(thisOS[1]) >= int(eachOS[1]):
				return True
		if eachOS[-1] == '-':
			if int(thisOS[1]) <= int(eachOS[1]):
				return True
	return False

def are_dir_trees_equal(dir1, dir2):
        dirs_cmp = filecmp.dircmp(dir1, dir2)
        if len(dirs_cmp.left_only)>0 or len(dirs_cmp.right_only)>0 or \
                len(dirs_cmp.funny_files)>0:
                return False
        (_, mismatch, errors) =  filecmp.cmpfiles(
                dir1, dir2, dirs_cmp.common_files, shallow=False)
        if len(mismatch)>0 or len(errors)>0:
                return False
        for common_dir in dirs_cmp.common_dirs:
                new_dir1 = os.path.join(dir1, common_dir)
                new_dir2 = os.path.join(dir2, common_dir)
                if not are_dir_trees_equal(new_dir1, new_dir2):
                        return False
        return True

######################################################################################################################################################
############################################### Choose which tests to run based on README files ######################################################
########################################### Store resulting test list in testDict or manualTestDict ##################################################

def getTests(manMode, myArch, myDrivers, myOS, myRevision, osMatchOnly=False):
        if manMode:
                args = sys.argv
                for arg in args[2:]:
                        manualTestDict[arg] = arg

        listing = os.listdir(workingDir)
        filename = "README.txt"
        tests = []
        for files in listing:
                if not os.path.isfile(files):
                        tests += [files]

        for test in tests:
                if os.path.exists(workingDir + test + "/" + filename):    
                        readMeFile = open(workingDir + test + "/" + filename, "r")
                        testList = [line.split(': ') for line in readMeFile]
                        testDir = testList[0][0].rstrip()
                        if re.search("/", testDir):
                                testName = testDir.split("/")[1]
                        else:
                                testName = testDir

                        keyDriver = testList[1][1].rstrip()
                        keyReleases = testList[2][1].rstrip()
                        keyOS = testList[3][1].rstrip()
                        keyArch = testList[4][1].rstrip()
                        configDict[testName] = testList[5][1].rstrip()

                        if manualTestDict.has_key(testName):
                                manualTestDict[testName] = testDir

                        skippedTestsDict[testName] = ""

                        driverMatch = False
                        architectureMatch = False
                        osReleaseMatch = False
                        revisionMatch = False

                        if re.search('SIM', keyDriver):
                                driverMatch = True

                        for myDriver in myDrivers:
                                if re.search(re.escape(myDriver), keyDriver):
                                        driverMatch = True

                        architectureMatch = (keyArch == myArch) or (keyArch == "")
                        osReleaseMatch = osCompatible(myOS, keyOS.split("/"))
                        revisionMatch = compatibleRevision(myRevision, keyReleases) or (keyReleases in myRevision)

                        if osMatchOnly == False:
                                if driverMatch == False:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", Test requires " + keyDriver
                                else:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", " 
                                if architectureMatch == False:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", Architecture not compatible"
                                else:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", "
                                if osReleaseMatch == False:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", Requires CentOS release " + keyOS
                                else:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", "
                                if revisionMatch == False:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", Requires software release " + keyReleases
                                else:
                                        skippedTestsDict[testName] = skippedTestsDict.get(testName) + ", "

                        if (osMatchOnly and osReleaseMatch and revisionMatch) or (driverMatch and architectureMatch and osReleaseMatch and revisionMatch):
                                testDict[testName] = testDir
                                if osMatchOnly == False:
                                        del skippedTestsDict[testName]

        if osMatchOnly == False:
                if manMode == False:
                        print "\nTests to run:\n"
                        for k, v in testDict.items():
                                print k

                        print "\n Skipped tests: \n"
                        for ke, va in skippedTestsDict.items():
                                print ke, " ", va
                else:
                        for kMan, vMan in manualTestDict.items():
                                if skippedTestsDict.has_key(kMan):
                                        print "Skipping ", kMan, skippedTestsDict[kMan]
                                        manualSkipsDict[kMan] = skippedTestsDict[kMan]
                                        del manualTestDict[kMan]
                                elif testDict.has_key(kMan) == False:
                                        manualSkipsDict[kMan] = "does not exist."
                                        print kMan, " does not exist."
                                        del manualTestDict[kMan]

        return testDict

#############################################################################################################################################################

def getMakefilePath(fileCSV, testName):
	f = open(fileCSV, 'r')
	path = ''
        tests = [line.split(',') for line in f]
	for eachTest in tests:
		if eachTest[0] == testName:
			path = eachTest[6]
			break
	f.close()
	return path


#############################################################################################################################################################
################################################# Run through tests and write results to csv ################################################################

def testData(testDictionary, skipDictionary, cVersion, csvDist, csvArch, csvRelease, csvDrivers):
	testResults = {}
	testComments = {}
        fileOutput = resultsDir + cVersion + "/" + csvRelease + "_" + getDist
        if not os.path.exists(fileOutput):
                os.makedirs(fileOutput)
        os.makedirs(fileOutput + "/" + timeStamp)
        resultsCSV = fileOutput + "/" + timeStamp + "/curiTestResults" + timeStamp + '.csv'

	sortedTests = testDictionary.keys()
	sortedTests.sort()
        testPassDir = "TestPass-" + cVersion + "-" + csvRelease + "-" + csvDist + "/"

        if not os.path.exists(localDir + testPassDir):
                os.makedirs(localDir + testPassDir)
        else:
                hoursSinceModified = (time.time() - os.stat(localDir + testPassDir).st_mtime) / 3600
                if hoursSinceModified >= 24:
                        os.system('rm -rf ' + localDir + testPassDir + '*')

	for test in sortedTests:
		if skippedTestsDict.has_key(test) == False:
			oldDir = os.getcwd()

                        if os.path.exists(localDir + testPassDir + test):
                                if not are_dir_trees_equal(localDir + testPassDir + test, workingDir + test):
                                        os.system('rm -rf ' + localDir + testPassDir + test)
                                        os.system('cp -r ' + workingDir + test + ' ' + localDir + testPassDir)
                        else:
                                os.system('cp -r ' + workingDir + test + ' ' + localDir + testPassDir)

                        os.chdir(localDir + testPassDir + testDictionary[test])
			CURI_CONFIGURATION_FILE_OLD = os.environ.get("CURI_CONFIGURATION_FILE")
			if configDict[test] != '':
				print "\nSetting CURI_CONFIGURATION_FILE environment variable to ", os.getcwd() + "/" + configDict[test]
				os.environ["CURI_CONFIGURATION_FILE"] = os.getcwd() + "/" + configDict[test]
			else:
				if "CURI_CONFIGURATION_FILE" in os.environ:
					del os.environ["CURI_CONFIGURATION_FILE"]
                        print "Beginning CURI test: ", testDictionary[test]
			os.system('xterm -e script ' + fileOutput + "/" + timeStamp + "/" + test + '-' + timeStamp + '.log')
			os.chdir(oldDir)
			if CURI_CONFIGURATION_FILE_OLD == None:
				if "CURI_CONFIGURATION_FILE" in os.environ:
					del os.environ["CURI_CONFIGURATION_FILE"]
			else:
				os.environ["CURI_CONFIGURATION_FILE"] = CURI_CONFIGURATION_FILE_OLD

			testResult = ''
			print "CURI_CONFIGURATION_FILE environment variable has returned to ", CURI_CONFIGURATION_FILE_OLD
			while testResult != 'P' and testResult != 'F' and testResult != 'U':
				testResult = raw_input('\nDid ' + test + ' [P]ass or [F]ail ([U] for unknown or results that need further analysis): ')
			testResults[test] = testResult
			testComment = raw_input('\nAny comments for ' + test + '?  ')
			testComments[test] = testComment

        # save results to a new CSV file with all environment information collected and the result of the test and comments
	csvfile = open(resultsCSV, "w+")
	csvfile.write("CURI version: " + cVersion + "\n")
	csvfile.write("Workstation OS: " + csvDist + "\n")
	if csvArch == "64b":
		csvfile.write("Architecture: " + csvArch + "\n")
	else:
		csvfile.write("Architecture: 32b\n")
	csvfile.write("Release: " + csvRelease + "\n")
        csvfile.write("Drivers used: " + str(csvDrivers) + "\n")
	csvfile.write("\nTests run: " + str(len(sortedTests)) + "\n")
	passed = 0
	failed = 0
	for test in sortedTests: 
		if testResults[test] == 'P':
			passed += 1
		elif testResults[test] == 'F':
			failed += 1
		csvfile.write(test + ': ' + testResults[test] + "\n")
		csvfile.write('Comments : ' + testComments[test] + "\n")

	csvfile.write("\n" + str(passed) + " tests passed.\n")
	csvfile.write(str(failed) + " tests failed.\n")

	csvfile.write("\nTests skipped: " + str(len(skipDictionary)) + "\n")
	for skippedKey, skippedVal in skipDictionary.items():
		csvfile.write(skippedKey + skippedVal + '\n')

	csvfile.close()
        return resultsCSV


################################################################################################################################################################

if __name__ == "__main__":

        print "==========================================================\nSQA CURI TESTING SCRIPT\n==========================================================\n"

	manualMode = False
	arguments = sys.argv
	if len(sys.argv) > 1:
		if arguments[1] == "--manual":
			manualMode = True
		else:
			print "To run in automatic mode, pass no arguments.\nTo run in manual mode, pass --manual [one or more test case names]."

	getArch = architecture()
	getDist = distribution()
	getSwRelease = swRelease()	

        print "Operating system: ", printDistribution(getDist)
        if getArch == "64b":
                print "Architecture: ", getArch
        else:
                print "Architecture: 32b"

	getVersionCURI = versionCURI(getSwRelease)
	getArchCURI = archCURI(getVersionCURI)
	revisions = chooseRevision(getArchCURI, getDist)

	if os.path.exists('/opt/ateTools/curi/unison'):
		os.system('rm -rf /opt/ateTools/curi/unison')
	os.symlink(getVersionCURI, '/opt/ateTools/curi/unison')

	print "Recommended release(s) based on operating system: ", revisions, "\nIf multiple, default is the first one listed."
        chosenRevision = revisions[0]
	useDefault = raw_input("Use " + chosenRevision + "? [y/n]\n")
        if useDefault == "n":
		start = True
                invalidRelease = True
		chosenRevision = ""
                while invalidRelease or ((chosenRevision.startswith("U1709") or chosenRevision.startswith("U1803")) and not getArchCURI == "64b") or (chosenRevision.startswith("U4") and getArchCURI == "64b") or (start):
			if start == False and invalidRelease == False:
				print "CURI architecture does not match Unison architecture. Please choose a different release."
			versUnison = raw_input("Which Unison release would you like to use?\n")
                        releaseString = "/opt/ltx/releases/" + versUnison
                        if os.path.exists(releaseString):
                               	chosenRevision = versUnison
                                invalidRelease = False
                        else:
                                invalidRelease = True
                               	print "Couldn't find Unison release ", versUnison, ", please try again"
			start = False

        print "Setting OS and target to ", chosenRevision
        os.system("set_os " + chosenRevision)
        os.environ["TARGET_NAME"] = chosenRevision

        print "Operating System distribution: ", printDistribution(getDist)
        if getArch == "64b":
                print "Architecture: ", getArch
        else:
                print "Architecture: 32b"
        print "Revision: ", chosenRevision
        print "CURI version: ", getVersionCURI

        drivers = getDriver(getDist, chosenRevision)
        getTests(manualMode, getArch, drivers, getDist, chosenRevision, False)

        if manualMode:
                useDict = manualTestDict
                skipDict = manualSkipsDict
        else:
                useDict = testDict
                skipDict = skippedTestsDict

        result = testData(useDict, skipDict, getVersionCURI, getDist, getArch, chosenRevision, drivers)
        print "\nTesting summary stored at: ", result 
