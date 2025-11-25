#!/usr/bin/python3

#
# HSI2xRestoreDefault.py
#
# This utility switches the HSI2x Instrospect SV3D module to the Tx32Rx24 Personality
#

import os, sys, time, subprocess
import signal


latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")


usage = """HSI2xRestoreDefault.py:
Switches the HSI2x Instrospect SV3D module to the Tx32Rx24 Personality."""

latestU1909SJRelease = ""

############################################################################
# subprocess.Popen preExec

def popenPreExec():

	# prevent SIGINT from getting to the subprocess before it can be handled by localSigIntHandler
	signal.signal(signal.SIGINT, signal.SIG_IGN)


def isInUse():
	cmd = "ps -A"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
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
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
	output = proc.stdout.read()
	proc.stdout.close()

	procId = 0
	for line in output.split("\n"):
		if line != "" and line != None:
			fields = line.split()
			procId = fields[0]

	return procId


def findCmiService():

	cmiServicePath = ""

	if latest_build != "":
		cmd = "find " + latest_build + "/bin/* -type f -name 'cmiService'"
	else:
		cmd = "find /opt/ltx/releases/*/*/*/x86*/bin/* -type f -name 'cmiService'"

	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
	proc.wait()
	output = proc.stdout.read()
	proc.stdout.close()

	for line in output.split("\n"):
		if line != "" and line != None:
			if (line.find('cmiService') != -1):
				cmiServicePath = line

	if latest_build == "":
		# set release
		latestBuild = cmiServicePath.split('/bin')[0]
		os.environ["LATEST_BUILD"] = latestBuild

	return cmiServicePath



def findHSI2x(execCmiService, cmiServicePath, hsi2xSlotName, hsi2xFwRev):

	error = 0

	print "Finding HSI2x instruments"
	# execute CmiService to generate a cmiService log
	if execCmiService:
		noload = 1; server = 0
		cmiServerStatus, procPid = invokeCmiService(cmiServicePath, noload, server)

	# find latest cmiService log
	cmd = "ls -1 /opt/ltx_nic/log/cmiService*"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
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

	return error, hsi2xFound


def readHSI2xFwRev(cmiServicePath, numInstruments, hsi2xSlotNames, hsi2xPersonalities, hsi2xHwFwSwRevs):

	error = 0

	print "Reading HSI2x instrument FW revisions"

	for hsi2xIndex in range(numInstruments):
		slot = hsi2xSlotNames[hsi2xIndex].split('Slot')[1]
		heliosScanArgs = "-dumpversion"
		dbgStatus, dbgOutput = invokeDbgHeliosScan(slot, heliosScanArgs)

		if dbgStatus == 1:
			personalityId = ""
			hwfwswRev = ""
			for line in dbgOutput.split("\n"):
				if line != "" and line != None:
					if (line.find('Personality ID') != -1):
						personalityId = line.split(': ')[1]
					if (line.find('HwFwSw IDs') != -1):
						hwfwswRev = line.split(': ')[1]

			hsi2xPersonalities.append(personalityId)
			hsi2xHwFwSwRevs.append(hwfwswRev)
		else:
			error = 1

	return error



def defaultHSI2xConfig(cmiServicePath, numInstruments, hsi2xSlotNames, hsi2xPersonalities):

	error = 0
	hsi2xRestored = 0

	if numInstruments != 0:

		for hsi2xIndex in range(numInstruments):
			slotNum = hsi2xSlotNames[hsi2xIndex].split('Slot')[1]
			print "\tDetected HSI2x in slot " + slotNum + " (" + hsi2xPersonalities[hsi2xIndex] + ")"

			if (hsi2xPersonalities[hsi2xIndex].find('FWIESPSV3D11A001') == 0):
				heliosScanArgs = "-toggleversion"
				dbgStatus, dbgOutput = invokeDbgHeliosScan(slotNum, heliosScanArgs)

				error = 1
				for line in dbgOutput.split("\n"):
					if line != "" and line != None:
						if line.find('FWIESPSV3D09A022') != -1:
							hsi2xRestored = 1
							error = 0
							break

		if hsi2xRestored == 1:
			print "\tHSI2x restored to 09A022"

	return error

def invokeCmiService(cmiServicePath, noload, server):

	error = 0

	# execute cmiService with 0 length stdout buffer
	cmd = "stdbuf -o0 " + cmiServicePath
	if noload:
		cmd += " -noload"
	if server:
		cmd += " -server"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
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
		proc.wait()

	return error == 0, procId


def killCmiService():

	error = 0

	procId = findProcessId("cmiService")

	cmd = "kill -9 " + str(procId)

	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
	output = proc.stdout.read()
	proc.stdout.close()
	proc.wait()

	return error == 0


def invokeDbgHeliosScan(slot, args):

	error = 0

	dbgHeliosTxPath = ""

	if latest_build != "":
		testPath = latest_build + "/../inhouse/python/idrivers/serdes/hsi2x/"
	else:
		testPath = "./";

	# find dbgHeliosTx.py
	cmd = "find " + testPath + " -type f -name 'dbgHeliosTx.py' 2>/dev/null"
	proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
	proc.wait()
	output = proc.stdout.read()
	proc.stdout.close()

	for line in output.split("\n"):
		if line != "" and line != None:
			if (line.find('dbgHeliosTx.py') != -1):
				dbgHeliosTxPath = line

	if dbgHeliosTxPath != "":
		# invoke dbgHelioTx.py
		cmd = dbgHeliosTxPath + " -slot=" + str(slot) + " " + args
		proc = subprocess.Popen(cmd, shell=True, stdout=subprocess.PIPE, preexec_fn = popenPreExec)
		output = proc.stdout.read()
		proc.wait()
		proc.stdout.close()
	else:
		print "\tdbgHeliosTx.py not found"
		error = 1

	return error == 0, output


############################################################################
# SIGINT (Ctrl-C) handler

def localSigIntHandler(signum, frame):

	# restore original SIGINT handler
	signal.signal(signal.SIGINT, originalSigIntHandler)

	try:
		if raw_input("\nCtrl-c detected. Abort programming? (y/n)> ") == 'y':
			print "localSigIntHandler: aborting programming operation"
			sys.exit(1)

	except KeyboardInterrupt:
		print "aborting"
		sys.exit(1)

	# restore local SIGINT handler to proceed
	signal.signal(signal.SIGINT, localSigIntHandler)


############################################################################
# Main execution.

def main():
	cmiServicePath = ""

	hsi2xSlotNames = []
	hsi2xFwRevs = []
	numHSI2xInstruments = 0

	hsi2xPersonalities = []
	hsi2xHwFwSwRevs = []

	# check if system is inuse
	if isInUse():
		print "Stop tester processes before programming HSI2x FW"
	else:
		cmiServicePath = findCmiService()

		# call set_os to an available Unison release
		if cmiServicePath != "":
			# find HSI2x modules and current FW version
			execCmiServiceForLog = True

			error, numHSI2xInstruments = findHSI2x(execCmiServiceForLog, cmiServicePath, hsi2xSlotNames, hsi2xFwRevs)

			if error == 0 and numHSI2xInstruments > 0:

				noload = 1; server = 1
				cmiServerStatus, procId = invokeCmiService(cmiServicePath, noload, server)

				if cmiServerStatus == 1:

					# read current HSI2x FW version
					error = readHSI2xFwRev(cmiServicePath, numHSI2xInstruments, hsi2xSlotNames, hsi2xPersonalities, hsi2xHwFwSwRevs)

					if error == 0:
						# switch HSI2x config to Tx/Rx functionality for all slots
						error = defaultHSI2xConfig(cmiServicePath, numHSI2xInstruments, hsi2xSlotNames, hsi2xPersonalities)
						if error == 0:
							print "\tHSI2x restore complete"
						else:
							print "\tERROR: HSI2x restore failed"

					killCmiService()
				else:
					print "cmiService failed to start"
			else:
				print "\tNo HSI2x Instruments found"
			print ""
		else:
			print "\tNo cmiService found"


if __name__ == '__main__':
	# store original SIGINT handler
	originalSigIntHandler = signal.getsignal(signal.SIGINT)
	# set to local SIGINT handler
	signal.signal(signal.SIGINT, localSigIntHandler)

	main()
