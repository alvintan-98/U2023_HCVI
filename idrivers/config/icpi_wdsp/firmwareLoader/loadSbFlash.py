#!/usr/bin/python3
#/*************************************************************************\
#* (c) Copyright 2019-2023      Cohu Inc,         unpublished work.        *
#*   This computer program includes Confidential, Proprietary Information  *
#*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
#*   reproduction is prohibited unless authorized in writing by an officer *
#*   of Cohu.          All Rights Reserved.                                *
#\*************************************************************************/
import os, sys, re, subprocess
slotList =''
reflectAll = 0
logOpened = False
cmiOut = ""
kayakSlot = ''
nolog = False
UNKNOWN_TESTER_TYPE = "UNKNOWN"

#--------------------------------------------------------------------------------------
usage = """loadSbFlash:  Loads wdsp Sailboat FPGA Flash memory on selected slots
 Utilizes 3 Cdb format xml files to define the FPGA images to load.
 These files are expected to be in the local directory this script is run from.

 - CdbKykFlash.xml defines the image to load to the Kayak Flash memory device via Spi
     This typically takes 10 seconds to load per WDSP instrument (1 Flash device)

 - CdbSbLoader.xml defines an FPGA image that provides access to the Flash memory device
     This is loaded to the SB FPGA using the JTag interface.
     This typically takes 15 seconds to load per WDSP instrument (2 FPGA's)
     With this image loaded, the Flash memory device is visible to SW for loading.

 - CdbSbFlash.xml defines the image to load to the Flash memory device via Spi
     This typically takes 7 minutes to load per WDSP instrument (2 Flash devices)

Optional Parameters:
    -slot=n    : Slots to program
    -slots=n   : Slots to program
    -nolog     : Do not create log file (use when running from a clearcase seti or build view)
    -kykslot=n : In case of brand new board without a Kayak image loaded, the slot is at a default (typically 31)
               : This parameter allows the override for the loading of Kayak. Once Kayak is loaded, it will appear
               : in the actual physical slot
"""

def processMyArgs():
	global slotList
	global reflectAll
	global cmiOut
	global logOpened
	global kayakSlot
	global nolog
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1): 
			if (cmd == "-dlogall"): reflectAll = 1
			elif (cmd == "-nolog"): nolog = True
			else: err = 1
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-slot"):  slotList = asplit[1]
		elif (cmd == "-slots"):  slotList = asplit[1]
		elif (cmd == "-kykslot"):  kayakSlot = asplit[1]
		else: err = 1

	if kayakSlot == '':
		kayakSlot = slotList
	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

if not nolog:
	try:
		cmiOut = open("loadSbFlashLog.txt","w")
		logOpened = True
	except:
		logOpened = False
		print("Unable to open log file, loadSbFlashLog.txt")

# The following get_* functions are inspired by /vobs/build/top_level/executable.py and are required due to the changes made in the deconstruction project
def get_target_off_location():
	strPath = os.path.realpath(__file__)
	nmFolders = strPath.split(os.path.sep)
	return nmFolders[-4]

def get_build_path():
	target = get_target_off_location()
	return os.path.dirname(os.path.abspath(__file__)) + "/../../../../../../../"

build_path = get_build_path()
print(build_path)
sys.path.append(build_path + "/python")


import time, tempfile
import CAP

psProcId = ["ps","-eo","%c %p"]
reProcId = re.compile(r"^cmiService\s+(\d+)")
def killOldCmi(port):
	fnd = 0
	cmiCheck = subprocess.Popen(psProcId,stdout=subprocess.PIPE)
	for cline in cmiCheck.stdout:
		cmatch = reProcId.match(str(cline))
		if cmatch:
			if not fnd:
				print("\n***** Killing old cmi processes")
				fnd += 1
			doKill = subprocess.Popen(["kill","-9",str(cmatch.group(1))])
			doKill.wait()

	if fnd: time.sleep(5) # Wait to let terminated services settle down.
	return port + fnd*4

def startCmi(port,carg):
	args=["/ltx/bin/cmiService","-server","-noload"]
	if carg: args.append(carg)
	print("\n**************************************************\n***** Starting:", args)
	os.putenv("COSMOS_CAPPORT",str(port))
	if (reflectAll or cmiOut.closed): cmiProc = subprocess.Popen(args)
	else: cmiProc = subprocess.Popen(args,stdout=cmiOut,close_fds=True)
	time.sleep(20)
	return [cmiProc, port, cmiOut]

def connectCap(area, cmiInfo):
	estr = ""
	try:
		portName="#"+str(cmiInfo[1])
		#print "== Connecting to CAP "+portName
		csock = CAP.CapSocket(portName)
		tbus = CAP.CapArea("TesterBus",0,csock)
		tbus.setS("ConfigState.Bit","CapSysInit")
		tbus.socketReadTimeout(20) # Set Cap interface timeout to 20 seconds
		tbus.setD("ConfigState.Timeout",15) # Wait 15 seconds for state change
		numtrys = 0
		while (numtrys < 6) and not tbus.getB("ConfigState.Bit"):
			#print tbus.getS("ConfigState"), "starting wait", numtrys
			tbus.getB("ConfigState.Wait")
			numtrys += 1
		#print tbus.getS("ConfigState"), "Done with wait", numtrys
		cap = CAP.CapArea(area,0,csock)
		return cap
	except Exception as msg:
		estr = "\n  " + str(msg)
	except:
		estr = "UnknownError"

	print("No cap connection for port=", cmiInfo[1], ", area:", area, " Terminating cmiProcess", estr)
	cmiInfo[0].terminate() # send sigTerm to shutdown cmiservice.
	return 0
	
def displayWDSPFpgaInfo(cmi):
	cmi.setS("CAP.TesterBus.Resource.Name","WDSPDIG")
	itr = CAP.CapArea("CAP.TesterBus.Resource.SlotRsrcIter",cmi,1)
	while not itr.getB("AtEnd"):
		inst = CAP.CapArea("Instrument",itr,1)
		itr.getB("IncNext")
		inst.setS("Select","WDSP_DIGSeg1")
		mod1 = CAP.CapArea("Module",inst,1)
		inst.setS("Select","WDSP_DIGSeg2")
		mod2 = CAP.CapArea("Module",inst,1)
		inst.setS("Select","Kayak")
		mod3 = CAP.CapArea("Module",inst,1)
		print(inst.getS("Name"), "Slot", inst.getI("SlotId"), mod1.getS("Display"))
		print(inst.getS("Name"), "Slot", inst.getI("SlotId"), mod2.getS("Display"))
		print(inst.getS("Name"), "Slot", inst.getI("SlotId"), mod3.getS("Display"))
	print()

def doInstall(slotList,port, cdbFile,wtime, testerTypeName):
	global pluginVersion

	boardType = ""
	if testerTypeName == "Xseries":
		boardType = "ICPI"
	else:
		boardType = testerTypeName
	if not os.path.isfile(cdbFile):
		cdbFile = build_path + "/plugins/config/optional/" + boardType + "/wdsp_dig/"+pluginVersion+"/firmwareLoader/" + cdbFile
	cmiInfo = startCmi(port, cdbFile)
	if not cmiInfo:
		return 0
	cmi = connectCap("CMI", cmiInfo)
	if not cmi:
		return 0

	print("\nStarting install using: ", cdbFile, " slots=", slotList)
	print("**************** DO NOT INTERRUPT THIS PROCESS ****************")
	if (cmiInfo[2].closed == False):
		cmi.setS("Messages","-") # set to capture messages for local reflection.
	cmi.setS("ReloadSlots",slotList)
	cmi.setS("LoadFpgaSlots",slotList)
	first = 1
	tracker = CAP.CapArea("CAP.Core.BusyTracker",cmi,1)
	while not cmi.getB("FpgaDone"):
		if not first: 
			tracker.invoke("Refresh")
			summary = tracker.getS("Summary")
			sys.stdout.write('\r')
			sys.stdout.write("\033[K") # Clear to end of line
			sys.stdout.write(summary)
			sys.stdout.flush()
		first = 0
		time.sleep(wtime) # Wait for next check.

	print()
	if (cmiInfo[2].closed == False) :
		msg = cmi.getS("Messages")
		if (not msg == ""):
			cmiInfo[2].write (msg),
	displayWDSPFpgaInfo(cmi)
	try:
		cmiInfo[0].terminate() # send sigTerm to shutdown cmiservice.
	except:
		time.sleep(1) # Wait for cmiService to exit

	return 1

def displayConfig(port):
	cmiInfo = startCmi(port, 0)
	if not cmiInfo:
		return 0
	print("Checking WDSP Fpga configuration.")
	tbus = connectCap("TesterBus", cmiInfo)
	if not tbus:
		return 0

	tbus.setS("Resource.Name","WDSPDIG")
	itr = CAP.CapArea("Resource.SlotRsrcIter",tbus,1)
	while not itr.getB("AtEnd"):
		inst = CAP.CapArea("Instrument",itr,1)
		itr.getB("IncNext")
		print()
		print(inst.getS("Display"))

	cmiInfo[0].terminate() # send sigTerm to shutdown cmiservice.
def testerType(port):
	cmiInfo = startCmi(port, 0)
	if not cmiInfo:
		return UNKNOWN_TESTER_TYPE
	tbus = connectCap("TesterBus", cmiInfo)
	if not tbus:
		return UNKNOWN_TESTER_TYPE

	testerTypeName = tbus.getS("SysConfigurator")

	cmiInfo[0].terminate()
	return testerTypeName

portToUse = killOldCmi(5582) # Use a non-typical CapPort# so it is unused when we start.
pluginVersion = "1.0.0"
try:
	with open('/ltx/unison/ltx/include/BaselineVersion.h') as f:
		for line in f.readlines():
			kws = line.rstrip().split()
			if kws[1] == "BASELINE_VERSION": pluginVersion = kws[2].strip('"')
		# Do something with the file
except IOError:
	print("/ltx/unison/ltx/include/BaselineVersion.h: File not accessible")
	sys.exit()

if not slotList:
	print("No slots selected, displaying config only.")
	displayConfig(portToUse)
else:
	testerTypeName = testerType(portToUse)
	if testerTypeName == UNKNOWN_TESTER_TYPE:
		print("Error: Unknown tester type, exiting...")
		if cmiOut.closed == False:
			cmiOut.close()
		sys.exit()

	if testerTypeName != "PHX":
		doInstall(kayakSlot, portToUse, "CdbKykFlash.xml", 1, testerTypeName)
	else:
		print("Skip install of Kayak on DMDx")
	doInstall(slotList, portToUse,  "CdbSbLoader.xml", 2, testerTypeName)
	doInstall(slotList, portToUse+1,"CdbSbFlash.xml", 2, testerTypeName)
	displayConfig(portToUse+2)
print() 
if (cmiOut.closed == False):
	cmiOut.close()
