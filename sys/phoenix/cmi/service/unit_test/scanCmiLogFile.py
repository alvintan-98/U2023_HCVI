#!/usr/bin/python3
import os, sys, re, time, glob, string

#--------------------------------------------------------------------------------------
usage = """
scanCmiLogFile [flags] [logFileName] [logFileName2] ...
  Scan a cmiService logfile for unexpected errors.

Optional Parameters:
	-fpgaerr[=1]   : (default=1) Flag config errors as an error.
	-retryerr[=1]  : (default=1) Flag retry errors as an error.
	-ucfgerr[=1]   : (default=1) Flag unconfigured module errors as an error.
	-disperr[=1]   : (default=0) Display error details.
"""

fpgaErr  = 1
retryErr = 2
ucfgErr  = 4
dispErrs = 8

flags = fpgaErr+retryErr+ucfgErr
filesToCheck = []

def updateFlags(param, fbit):
	global flags
	if param == 0: flags &= ~fbit
	else:          flags |=  fbit

def processMyArgs():
	global filesToCheck
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1): 
			if (cmd == "-fpgaerr"):    updateFlags(1, fpgaErr)
			elif (cmd == "-retryerr"): updateFlags(1, retryErr)
			elif (cmd == "-ucfgerr"):  updateFlags(1, ucfgErr)
			elif (cmd == "-disperr"):  updateFlags(1, dispErrs)
			elif (cmd[0] == "-"): err = 1
			else: filesToCheck.append(asplit[0])
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-fpgaerr"):  updateFlags(int(asplit[1]), fpgaErr)
		elif (cmd == "-retryerr"): updateFlags(int(asplit[1]), retryErr)
		elif (cmd == "-ucfgerr"):  updateFlags(int(asplit[1]), ucfgErr)
		elif (cmd == "-disperr"):  updateFlags(int(asplit[1]), dispErrs)
		elif (cmd == "-caphost"): pass # CAP picks this up.
		elif (cmd == "-capport"): pass # CAP picks this up.
		else: err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------

reNpSkip   = re.compile("(?P<wsLine>^\s*$)|(?P<npDetect>[^"+re.escape(string.printable)+"])")
reState    = re.compile("^\s*(Step(?P<Step>\d)|(?P<state8>Initial system \w+)|(?P<state9>CMI service )\
|(?P<state10>FPGA load \w+)|(?P<state11>Final system \w+)|(?P<state13>Unconfiged modules))(?P<tail>.*)$")

# Step2 = Instantiate / Step3
reStep2    = re.compile("^\s*(Created (?P<Create>\w+)|.*((?P<error>(error|timeout|BaseException|Unprogrammed))\
|(?P<Config>Config:)))(.*)$")

# Step4 = Probing
reStep4    = re.compile("^\s*((?P<Probe>Probing:)|.*(?P<error>(error|timeout|BaseException))\
|.*(?P<Misc>Slot))(.*)$")

# Step6 = Config
reStep6    = re.compile("^\s*((?P<Config>Config:)|(?P<Slot>Slot)|.*(?P<OTP>OneTimeProgram)\
|.*(?P<error>(error|timeout|BaseException|No matching)))(.*)$")

# Step7 = Initialize instruments
reStep7    = re.compile("^.*((?P<checked>rtc checked)|(?P<evsfpga>NeedsFpga)|(?P<error>(error|timeout|BaseException))\
|(?P<Misc>(CmiCapConnection|Closing CmiDriver|:Loadboard|AdapterOnly|NotPresent)))(.*)$")

# Step8 = Initial system errStatus, allow any string preceded by Slot
reStep8    = re.compile("^.*((?P<Header>bus errors)|(?P<error>(timeout|BaseException))\
|(?P<Slot>Slot)|(?P<Misc>CmiCapConnection))(.*)$")

# FpgaLoading = check for Fpga load messages
reFpgaLd   = re.compile("^\s*((?P<Skip>// Skipping)|(?P<Load>// Loading)|(?P<Done>// All system)\
|.*((?P<error>(error|timeout|BaseException))|.*(?P<Misc>(Closing CmiDriver|PowerOnReset|is blank|resync|Erasing))))(.*)$")

# ConfigDisplay = check for ConfigErrs and NeedsFpga
reCfgDisp  = re.compile("^.*((?P<error>(NeedsFpga|ConfigErr)))(.*)$")

#### Parse routine handed parseInfo tuple
# parseInfo = (genInfo, errTxt, initErrs, uxpTxt)
piState   = 0 #  [0] = currState
piGenInfo = 1 #  [1] = GenInfo is a string
piInitErr = 2 #  [2] = list of Init errors produced in Step7 / Step10.
piErrTxt  = 3 #  [3] = list of detected error strings
piUexpTxt = 4 #  [4] = list of unexpected text strings 

def addTxt(sline, pInfo, idx):
	pInfo[idx].append("State"+str(pInfo[piState])+": "+sline[:-1])

def chkForErr(mRslt, sline, pInfo, erIdx):
	if mRslt: 
		if mRslt.group('error'): addTxt(sline, pInfo, erIdx)
		return
	addTxt(sline, pInfo, piUexpTxt)

#### StateTable methods == Must all have exact same call signature.
def noDataExp(sline, pInfo): # For steps that should not have extra lines.
	addTxt(sline, pInfo, piUexpTxt)

def anyData(sline, pInfo): # For steps that can have any data
	return 0

def notHandled(sline, pInfo): # Unknown state
	addTxt(sline, pInfo, piUexpTxt)

def scanStep2(sline, pInfo): # Instantiation step
	chkForErr(re.match(reStep2, sline), sline, pInfo, piErrTxt)

def scanStep4(sline, pInfo): # Probe 
	chkForErr(re.match(reStep4, sline), sline, pInfo, piErrTxt)

def scanStep6(sline, pInfo): # Config
	mRslt = re.match(reStep6, sline)
	if mRslt: 
		if mRslt.group('OTP'): pInfo[piGenInfo] += " OneTimeProg"
		if mRslt.group('error'): addTxt(sline, pInfo, piErrTxt)
		return
	addTxt(sline, pInfo, piUexpTxt)

def scanInit(sline, pInfo): # Initialize
	chkForErr(re.match(reStep7, sline), sline, pInfo, piInitErr)

def scanStep8(sline, pInfo): # InitialErrorStatus
	chkForErr(re.match(reStep8, sline), sline, pInfo, piErrTxt)

def scanFpgLd(sline, pInfo): # FpgaLoading
	chkForErr(re.match(reFpgaLd, sline), sline, pInfo, piErrTxt)

def scanCfgD(sline, pInfo): # ConfigDisplay
	mRslt = re.match(reCfgDisp, sline)
	if mRslt: 
		if mRslt.group('error'): addTxt(sline, pInfo, piErrTxt)
	return # just looking for errors in ConfigDisplay section.

#### ScanState Table:
scanState = {
	1: noDataExp, # Step1: BusDetect
	2: scanStep2, # Step2: Instantiate Instruments
	3: scanStep2, # Step2: Instantiate Instruments
	4: scanStep4, # Step4: Probing
	5: noDataExp, # Step5: ResourceManager setup
	6: scanStep6, # Step6: Config instruments
	7: scanInit,  # Step7: Initialize instruments
	8: scanStep8, # Step8: Initial system errStatus, allow any string preceded by Slot
	9: scanFpgLd, # Step9: CmiReady, check for Fpga load messages
	10: scanInit, # Step10: System reinit,  *** throw away step7 init errors
	11: scanCfgD, # Step11: Final system config display
	12: noDataExp,# Step12: Final system Error status is always an unexpected err.
	13: anyData}  # Step13: UnconfiguredModule 

def decodeState(statDet):
	stpV = statDet.group("Step")
	if stpV: return int(stpV)
	elif statDet.group("state8"): return 8
	elif statDet.group("state9"): return 9
	elif statDet.group("state10"): return 10
	elif statDet.group("state13"): return 13
	stpV = statDet.group("state11")
	if stpV:
		if        "config" in stpV: return 11
		elif "errorStatus" in stpV: return 12

	return 0

def scanCmiFile(cmifile):
	parseInfo = [0, "", [], [], []] # state, genInfo, initErrs, errTxt, uxpTxt

	statC = ""
	for sline in open(cmifile):
		skipDet = re.match(reNpSkip, sline)
		if skipDet:
			if skipDet.group("npDetect"):
				uxpTxt.append(sline)
			continue

		statDet = re.match(reState, sline)
		if statDet:
			newState = decodeState(statDet)
			if parseInfo[piState] != newState:
				parseInfo[piState] = newState
				if newState == 10: parseInfo[piInitErr] = [] # Re-init state(10) clear State7 init errors 
				if newState == 13: parseInfo[1] += " UnconfigModules"
			elif newState == 3:
				if 'PowerOnReset' in statDet.group("tail"):
					parseInfo[1] += " PowerOnReset"
			continue

		parseMethod = scanState.get(parseInfo[piState], notHandled)
		parseMethod(sline, parseInfo)

	errStr = ""
	sep = ""
	if len(parseInfo[piInitErr]) > 0: 
		errStr += sep+str(len(parseInfo[piInitErr]))+" init errors"
		sep = ", "
	if len(parseInfo[piErrTxt]) > 0:
		errStr += sep+str(len(parseInfo[piErrTxt]))+" errors"
		sep = ", "
	if len(parseInfo[piUexpTxt]) > 0: 
		errStr += sep+str(len(parseInfo[piUexpTxt]))+" lines of unexpected text"

	if not errStr: 
		print("++Scanned file", cmifile, parseInfo[piGenInfo])
		return 0

	print("\n**Errors detected in file", cmifile, parseInfo[piGenInfo])
	print("   ", errStr)
	if flags & dispErrs:
		print("--Error Detail-------------------------")
		if len(parseInfo[piUexpTxt]) > 0: 
			print("****Unexpected text lines found:")
			i = 1
			for x in parseInfo[piUexpTxt]:
				print("UnExp_"+str(i)+":", x)
				i += 1

		if len(parseInfo[piErrTxt]) > 0: 
			print("\n****Error text lines found:")
			i = 1
			for x in parseInfo[piErrTxt]:
				print("Error_"+str(i)+":", x)
				i += 1

		if len(parseInfo[piInitErr]) > 0: 
			print("\n****Initialization Errors found:")
			i = 1
			for x in parseInfo[piInitErr]:
				print("InitEr"+str(i)+":", x)
				i += 1
		print("---------------------------------------")

	return 1


#--------------------------------------------------------------------------------------
### Main:
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

cmiFName = re.compile(".*cmiService\.(\d+)\.cmilog")

if not filesToCheck:
	logPath = "/opt/ltx_nic/log"
	if not os.path.isdir(logPath): logPath = "/tmp" # use tmp dir for simulators

	latestFile =0
	for x in glob.iglob(logPath+"/cmiService.*"):
		mfile = cmiFName.match(x)
		if (mfile):
			if not latestFile: latestFile = mfile
			elif mfile.group(1) > latestFile.group(1):
				latestFile = mfile

	if latestFile:
		filesToCheck.append(latestFile.group(0))

errs = 0
for x in filesToCheck:
	errs += scanCmiFile(x)

sys.exit(errs)
