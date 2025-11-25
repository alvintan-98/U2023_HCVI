#!/usr/bin/python3

#
# LoadHSI2xFW.py
#
# This utility performs programming of the HSI2x Instrospect SV3D module based on the
# manual procedure described in TB48185. The user is prompted to select the HSI2x
# instrument to be programmed and the file to be used.
#

import os, sys, time, subprocess


latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")


usage = """LoadHSI2xFW.py:
Load HSI2x FW to FPGA, selecting from available bitfiles."""


def isInUse():
	cmd = "ps -A"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	output = proc.stdout.read()
	proc.stdout.close()

	inUse = False
	for line in output.split("\n"):
		if line != "" and line != None:
			fields = line.split()
			procName = fields[3]
			if procName == "cmiService" or procName == "utlrt" or procName == "optool":
				print "Tester inuse: " + procName
				inUse = True

	return inUse


def findProcessId(processName):
	cmd = "ps -A | grep "+processName
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	output = proc.stdout.read()
	proc.stdout.close()

	procId = 0
	for line in output.split("\n"):
		if line != "" and line != None:
			fields = line.split()
			procId = fields[0]

	return procId


def setOs():

	error = 0

	currentRelease = os.environ["TARGET_NAME"]

	if currentRelease == "":
		# find releases
		print "Finding releases..."

		cmd = "ls $pd/target | grep U1909.SJ"
		proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
		output = proc.stdout.read()
		proc.stdout.close()
		proc.wait()

		for line in output.split("\n"):
			if line != "" and line != None:
				latestU1909SJRelease = line

		# invoke set_os
		if latestU1909SJRelease != "":
			os.environ["TARGET_NAME"] = latestU1909SJRelease
			cmd = "echo $TARGET_NAME"
			proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
			output = proc.stdout.read()
			proc.stdout.close()
			proc.wait()
			print "release set to: " + output
		else:
			print "no releases found"
			error = 1

	return error == 0


def findHSI2x(execCmiService, hsi2xSlotName, hsi2xFwRev):

	error = 0

	print "Finding HSI2x instruments"

	# execute CmiService to generate a cmiService log
	if execCmiService:
		print "\tExecuting cmiService..."
		cmd = "cmiService -noload"
		proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
		output = proc.stdout.read()
		proc.stdout.close()
		proc.wait()

	# find latest cmiService log
	print "\tParsing cmiService log..."
	cmd = "ls -1 /opt/ltx_nic/log/cmiService*"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	output = proc.stdout.read()
	proc.stdout.close()
	proc.wait()

	for line in output.split("\n"):
		if line != "" and line != None:
			latestCmiServiceLogName = line

	# open cmiService log
	logFile = open(latestCmiServiceLogName, 'r')
	serviceLog = logFile.read()

	# find hsi2x slots
	hsi2xFound = 0
	fwSummarySectionEntered = False
	slotDetailsSectionEntered = False
	currentFwRevision = 0
	hsi2xFwRevRecorded = 0

	for line in serviceLog.split("\n"):
		if line != "" and line != None:

			# parse Step 2; Instantiate Instruments line
			if (line.find('Created Instrument') != -1) and (line.find('HSI2x') != -1):
				hsi2xFound += 1
				hsi2xSlotName.append(line.split()[1].split(':')[1])

			# parse per Slot details after "Final system config" line
			if line.find('Final system config') != -1:
				fwSummarySectionEntered = True
			elif line.find('Unconfiged modules') != -1:
				fwSummarySectionEntered = False

			if fwSummarySectionEntered and (hsi2xFound != 0) and (hsi2xFound != hsi2xFwRevRecorded):

				if line.find(hsi2xSlotName[hsi2xFwRevRecorded]) != -1:
					slotDetailsSectionEntered = True

				if slotDetailsSectionEntered:
					if (line.find('Mod:HSI1PG') != -1):
						currentFwRevision = line.split()[1].split(',')[0]
						hsi2xFwRev.append(currentFwRevision)
						hsi2xFwRevRecorded += 1
						slotDetailsSectionEntered = False

	logFile.close()

	if hsi2xFwRevRecorded == 0:
		error = 1
	print ""

	return error, hsi2xFound


def readHSI2xFwRev(numInstruments, hsi2xSlotName, hsi2xPersonality, hsi2xHWFwSwRev):

	error = 0

	print "Reading HSI2x instrument FW revisions"

	noload = 1
	server = 1
	cmiServerStatus, procPid = invokeCmiService(noload, server)

	for hsi2xIndex in range(numInstruments):
		slot = hsi2xSlotNames[hsi2xIndex].split('Slot')[1]
		heliosScanArgs = "-dumpversion"
		dbgStatus, dbgOutput = invokeDbgHeliosScan(slot, heliosScanArgs)

		personalityId = ""
		hwfwswRev = ""
		for line in dbgOutput.split("\n"):
			if line != "" and line != None:
				if (line.find('Personality ID') != -1):
					personalityId = line.split(': ')[1]
				if (line.find('HwFwSw IDs') != -1):
					hwfwswRev = line.split(': ')[1]

		hsi2xPersonality.append(personalityId)
		hsi2xHwFwSwRevs.append(hwfwswRev)

	killCmiService()

	return error


def findHSI2xFW(hsi2xFwFullPathnames):
	
	error = 0

	# find HSI2x FW .svf
	hsi2xFwFilesFound = 0
	cmd = "find /csc/proj/Phoenix/Firmware/SV3D/SV3D_Released_Firmware -type f -name 'FW*.svf'"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	output = proc.stdout.read()
	proc.stdout.close()
	proc.wait()

	for line in output.split("\n"):
		if line != "" and line != None:
			hsi2xFwFullPathnames.append(line)
			hsi2xFwFilesFound += 1

	if hsi2xFwFilesFound == 0:
		error = 1

	return error, hsi2xFwFilesFound


def getUserInput(numInstruments, numFwFiles, hsi2xSlotNames, hsi2xPersonalities, hsi2xHwFwSwRevs, hsi2xFwFullPathnames ):

	error = 0
	exit = 0

	instrumentIndex = -1
	hsi2xSlot = -1
	fwFileIndex = -1

	# display HSI2x instrument list
	print ""
	if numInstruments != 0:
		print "HSI2x Instruments available:"
		print "\tSlot\tPersonality ID\t\tHwFwSw IDs"
		for hsi2xIndex in range(numInstruments):
			slotNum = hsi2xSlotNames[hsi2xIndex].split('Slot')[1]
			print "\t" + slotNum + "\t" + hsi2xPersonalities[hsi2xIndex] + "\t" + hsi2xHwFwSwRevs[hsi2xIndex]

		# collect input
		while ((exit == 0) and (hsi2xSlot == -1)):
			print ""
			print "\tSelect HSI2x slot for reprogramming, 'x' to exit"
			userInput = raw_input("\t: ")
			if userInput.isdigit():
				# verify the slot number entered is an HSI2x slot
				for hsi2xIndex in range(numInstruments):
					hsi2xSlotNum = hsi2xSlotNames[hsi2xIndex].split('Slot')[1]
					if int(userInput) == int(hsi2xSlotNum):
						hsi2xSlot = int(userInput)

				if hsi2xSlot == -1:
					print "\tInvalid slot number"
			else:
				if userInput == "x":
					hsi2xSlot = -1
					exit = 1

	if exit == 0:
		# display HSI2x FW SVF file list
		if numFwFiles != 0:
			print ""
			print "HSI2x FW files available:"
			print "\tIndex\tFirmware file"
			for hsi2xFwIndex in range(numFwFiles):
				# parse filename from full path for display
				fullPath = hsi2xFwFullPathnames[hsi2xFwIndex]
				print "\t" + str(hsi2xFwIndex+1) + "\t" + fullPath[(fullPath.rfind('/')+1):]

			# collect input
			while ((exit == 0) and ((fwFileIndex < 1) or (fwFileIndex > numFwFiles))):
				print ""
			 	print "\tSelect HSI2x Firmware file index to apply (1-" + str(numFwFiles) + "), 'x' to exit"
				userInput = raw_input("\t: ")
				if userInput.isdigit():
					fwFileIndex = int(userInput)
				else:
					if userInput == "x":
						fwFileIndex = -1
						exit = 1

	if (hsi2xSlot == -1) or (fwFileIndex == -1):
		error = 1

	return error, hsi2xSlot, fwFileIndex


def configHSI2xLoop(hsi2xSlot, hsi2xSlotNames, fwFileIndex, hsi2xFwFullPathnames):

	error = 0
	hsi2xProgramSuccess = False

	print ""
	fullPath = hsi2xFwFullPathnames[fwFileIndex-1]

	# find slot name
	hsi2xSlotName = ""
	for hsi2xIndex in range(len(hsi2xSlotNames)):
		hsi2xSlotNum = hsi2xSlotNames[hsi2xIndex].split('Slot')[1]
		if int(hsi2xSlotNum) == hsi2xSlot:
			hsi2xSlotName = hsi2xSlotNames[hsi2xIndex]
	print "Programming " + hsi2xSlotName + " with " + fullPath[(fullPath.rfind('/')+1):]

	confirm = ""
	while (confirm != "y" and confirm != "n"):
		print "\tReprogramming the HSI2x FPGA takes up to 12 minutes and must not be interrupted."
		confirm = raw_input("\tDo you wish to proceed? (y/n) ")

	if confirm == "y":
		numRetries = 3

		print ""
		print "\tStarting cmiService..."

		noload = 1
		server = 1
		cmiServerStatus, procId = invokeCmiService(noload, server)

		print "\tProgramming HSI2x..."
		# retry loop, in case of failure
		for retryIndex in range(numRetries):
			configStatus = configHSI2x(hsi2xSlot, fwFileIndex, hsi2xFwFullPathnames)
			if (configStatus == True):
				print "\t\tHSI2x programming succeeded"
				hsi2xProgramSuccess = True
				break
			else:
				print "\t\tHSI2x programming failed"
				if retryIndex < 2:
					confirm = raw_input("\tRetry? (y/n) ")
					if confirm == "n":
						print "\t\tAborting programming"
						error = 1
						break
				else:
					print "\t\tAborting programming"
					error = 1
					break
		print ""

		if hsi2xProgramSuccess:
			hsi2xReflash(hsi2xSlot)
			hsi2xDumpVersion(hsi2xSlot)
			print "HSI2x programming complete"

		killCmiService()

	else:
		print "HSI2x programming aborted"

	return error == 0, hsi2xProgramSuccess


def configHSI2x(hsi2xSlot, fwFileIndex, hsi2xFwFullPathnames):

	error = 0

	cmiServerStatus = 0
	procId = 0

	loadSvfStatus = False

	# load SV3_SFL
	jtagPort = "JTag2_0"
	hsiDev = "HSI1PG"
	timeoutSecs = 20
	statusPeriodSecs = 5
	svfPathname = "/csc/proj/Phoenix/Firmware/SV3D/SV3_SFL_1MHz_3p3V/SV3_SFL_1MHz_3p3V.svf"
	svfName = svfPathname.split('/')[len(svfPathname.split('/'))-1]
	print "\tCalling LoadSvf: " + svfName
	loadSvfStatus = invokeLoadSvf(jtagPort, hsiDev, hsi2xSlot, svfPathname, timeoutSecs, statusPeriodSecs)

	if loadSvfStatus == False:
		print "LoadSvf failed for SV3_SFL"
	else:
		# load SV3D FW
		svfPathname = hsi2xFwFullPathnames[fwFileIndex-1]
		svfName = svfPathname.split('/')[len(svfPathname.split('/'))-1]
		timeoutSecs = 660	# load of COMBO takes about 10 min 15 sec
		statusPeriodSecs = 15
		print "\tCalling LoadSvf: " + svfName
		loadSvfStatus = invokeLoadSvf(jtagPort, hsiDev, hsi2xSlot, svfPathname, timeoutSecs, statusPeriodSecs)

	if loadSvfStatus == False:
		error = 1

	return error == 0


def hsi2xReflash(slot):

	error = 0

	print "Reconfiguring HSI2x..."
	heliosScanArgs = "-reflash"
	dbgStatus, dbgOutput = invokeDbgHeliosScan(slot, heliosScanArgs)
	print ""

	return error == 0


def hsi2xDumpVersion(slot):

	error = 0

	print "Reading HSI2x FW version..."
	heliosScanArgs = "-dumpversion"
	dbgStatus, dbgOutput = invokeDbgHeliosScan(slot, heliosScanArgs)

	for line in dbgOutput.split("\n"):
		if line != "" and line != None:
			if line.find('Personality ID') != -1:
				print "\t" + line
			if line.find('HwFwSw IDs') != -1:
				print "\t" + line
	print ""

	return error == 0


def invokeCmiService(noload, server):

	error = 0

	# execute cmiService with 0 length stdout buffer
	cmd = "stdbuf -o0 cmiService"
	if noload:
		cmd += " -noload"
	if server:
		cmd += " -server"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	procId = proc.pid

	# monitor output
	cmiServiceReady = False
	waitingOnCAP = False
	cmiServiceDone = False
	timeout = False
	timeoutValueSeconds = 30
	startTime = time.time()
	lineIndex = 0
	while True:
		output = proc.stdout.readline()
		if output != "" and output != None:
			# check for "CMI service ready"
			if not cmiServiceReady:
				if output.find('CMI service ready') != -1:
					cmiServiceReady = True
			# check for "Waiting on CAP"
			if cmiServiceReady:
				if output.find('Waiting on CAP') != -1:
					waitingOnCAP = True
			# check for "CMI service done"
			if not cmiServiceDone:
				if output.find('CMI service done') != -1:
					cmiServiceDone = True

			lineIndex += 1

		# check for timeout
		currentTime = time.time()
		if (currentTime - startTime) > timeoutValueSeconds:
			timeout = True

		# evaluate break conditions
		if timeout:
			print "Error: timeout waiting for cmiService"
			error = 1
			break
		if server:
			# monitor for "CMI service ready", then "Waiting on CAP"
			if waitingOnCAP:
				break
		else:
			# monitor for "CMI service ready"
			if cmiServiceReady or cmiServiceDone:
				break

	proc.stdout.close()

	# don't wait for process completion in server mode
	if server == 0:
		print "waiting for process completion..."
		proc.wait()
		print "process complete"

	return error == 0, procId


def killCmiService():

	error = 0

	procId = findProcessId("cmiService")

	cmd = "kill -9 " + str(procId)

	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	output = proc.stdout.read()
	proc.stdout.close()
	proc.wait()

	return error == 0


def invokeDbgHeliosScan(slot, args):

	error = 0

	cmd = sys.path[0] + "/dbgHeliosScan.py " + "-slot=" + str(slot) + " " + args
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	output = proc.stdout.read()
	proc.wait()
	proc.stdout.close()

	return error == 0, output


def invokeLoadSvf(port, dev, slot, svfPathname, timeoutSecs, statusPeriodSecs):

	error = 0

	loadSvfPath = "/opt/ltx/ltx_os/python"

	timeout = False
	startTime = time.time()
	previousTime = startTime
	estimatedEndTime = startTime + timeoutSecs

	cmd = loadSvfPath + "/LoadSvf.py" + " -port=" + port + " -dev=" + dev + " -slot=" + str(slot) + " -svf=" + svfPathname

	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)

	while True:
		procStatus = proc.poll()
		if procStatus == None:
			# check timeout
			currentTime = time.time()
			if (currentTime - startTime) > timeoutSecs:
				timeout = True

			# check if second boundary is crossed
			if (int(currentTime) % 10) != (int(previousTime) % 10):
				if (int(estimatedEndTime - currentTime) % statusPeriodSecs) == 0:
					print "\testimated time remaining: " + str(int(estimatedEndTime - currentTime) / 60).rjust(2, '0') + ":" + str(int(estimatedEndTime - currentTime) % 60).rjust(2, '0')

			previousTime = currentTime

		elif procStatus == 0:
			break

		if timeout == True:
			print "\tTimeout from LoadSvf "
			break

	if timeout == False:
		proc.wait()
	else:
		proc.kill()

	output = proc.stdout.read()

	# evaluate PASS/FAIL
	svfLoadSuccess = False
	for line in output.split("\n"):
		if line != "" and line != None:
			if line.find('Passed Load of SvfFile') != -1:
				print "\tPassed LoadSvf"
				svfLoadSuccess = True

	proc.stdout.close()

	if (timeout == True) or (svfLoadSuccess == False):
		error = 1

	return error == 0


def killProc(procID):

	print "killProc: entered"
	cmd = "kill -9 " + str(procId)
	print "Calling: " + cmd

	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE)
	output = proc.stdout.read()
	proc.stdout.close()
	proc.wait()



############################################################################
##################################
# Main execution.

hsi2xSlotNames = []
hsi2xFwRevs = []
numHSI2xInstruments = 0

hsi2xPersonalities = []
hsi2xHwFwSwRevs = []

hsi2xFwFullPathnames = []
hsi2xFwFilesFound = 0

hsi2xSlot = -1
fwFileIndex = -1

hsi2xProgramSuccess = False

# check if system is inuse
if isInUse():
	print "Stop tester processes before loading HSI2x FW"
else:
	# call set_os to an available Unison release
	if setOs():
		# find HSI2x modules and current FW version
		execCmiServiceForLog = True
		error, numHSI2xInstruments = findHSI2x(execCmiServiceForLog, hsi2xSlotNames, hsi2xFwRevs)

		if numHSI2xInstruments > 0:
			if error == 0:
				# read current HSI2x FW version
				error = readHSI2xFwRev(numHSI2xInstruments, hsi2xSlotNames, hsi2xPersonalities, hsi2xHwFwSwRevs)
			if error == 0:
				# find HSI2x FW .svf files
				error, hsi2xFwFilesFound = findHSI2xFW(hsi2xFwFullPathnames)
			if error == 0:
				# get user input to select new FW or exit
				error, hsi2xSlot, fwFileIndex = getUserInput(numHSI2xInstruments, hsi2xFwFilesFound, hsi2xSlotNames, hsi2xPersonalities, hsi2xHwFwSwRevs, hsi2xFwFullPathnames)
			if error == 0:
				# prompt user to start programming
				error, hsi2xProgramSuccess = configHSI2xLoop(hsi2xSlot, hsi2xSlotNames, fwFileIndex, hsi2xFwFullPathnames)

		else:
			print "\tNo HSI2x Instruments found"
