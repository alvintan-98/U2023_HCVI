#!/usr/bin/python3
import os, sys, re, subprocess
latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

slotList =''
reflectAll = 0

#--------------------------------------------------------------------------------------
usage = """loadHbirdFlash:  Loads DIGHB FPGA Flash memory on selected slots
 Utilizes 2 Cdb format xml files to define the FPGA images to load.
 These files are expected to be in the local directory this script is run from.

 - CdbHbLoader.xml defines an FPGA image that provides access to the Flash memory device
	 This is loaded to the HB FPGA using the JTag interface.
	 This typically takes 15 seconds to load per DIGHB instrument (2 FPGA's)
	 With this image loaded, the Flash memory device is visible to SW for loading.

 - CdbHbFlash.xml defines the image to load to the Flash memory device via Spi
	 This typically takes 7 minutes to load per DIGHB instrument (2 Flash devices)

Optional Parameters:
	-slots=n   : Slots to program
"""

def processMyArgs():
	global slotList
	global reflectAll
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
		else: err = 1
	elif (len(asplit) != 2): err = 1
	elif (cmd == "-slots"):  slotList = asplit[1]
	else: err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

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
	args=["cmiService","-server","-noload"]
	if carg: args.append(carg)
	print("\n**************************************************\n***** Starting:", args)
	os.putenv("COSMOS_CAPPORT",str(port))
	cmiOut = open("cmiOut.tmp","w")
	if (reflectAll): cmiProc = subprocess.Popen(args)
	else: cmiProc = subprocess.Popen(args,stdout=cmiOut,close_fds=True)
	time.sleep(10)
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
	
def displayDighbFpgaInfo(cmi):
	cmi.setS("CAP.TesterBus.Resource.Name","DIGHB")
	itr = CAP.CapArea("CAP.TesterBus.Resource.SlotRsrcIter",cmi,1)
	while not itr.getB("AtEnd"):
		inst = CAP.CapArea("Instrument",itr,1)
		itr.getB("IncNext")
		inst.setS("Select","SEG1")
		mod1 = CAP.CapArea("Module",inst,1)
		inst.setS("Select","SEG2")
		mod2 = CAP.CapArea("Module",inst,1)
		print(inst.getS("Name"), "Slot", inst.getI("SlotId"), mod1.getS("Display"))
		print(inst.getS("Name"), "Slot", inst.getI("SlotId"), mod2.getS("Display"))
	print()

def doInstall(slotList,port, cdbFile,wtime):
	cmiInfo = startCmi(port, cdbFile)
	if not cmiInfo:
		return 0
	cmi = connectCap("CMI", cmiInfo)
	if not cmi:
		return 0

	print("\nStarting install using: ", cdbFile, " slots=", slotList)
	print()
	cmi.setS("LoadFpgaSlots",slotList)
	first = 1
	tracker = CAP.CapArea("CAP.Core.BusyTracker",cmi,1)
	while not cmi.getB("FpgaDone"):
		if not first: 
			tracker.invoke("Refresh")
			sys.stdout.write("\033[K") # Clear to end of line
			print(tracker.getS("Summary"))
		first = 0
		time.sleep(wtime) # Wait 2 seconds for next check.

	print()
	displayDighbFpgaInfo(cmi)

	cmiInfo[0].terminate() # send sigTerm to shutdown cmiservice.

	return 1

def displayConfig(port):
	cmiInfo = startCmi(port, 0)
	if not cmiInfo:
		return 0
	print("Checking HbFpga configuration.")
	tbus = connectCap("TesterBus", cmiInfo)
	if not tbus:
		return 0

	tbus.setS("Resource.Name","DIGHB")
	itr = CAP.CapArea("Resource.SlotRsrcIter",tbus,1)
	while not itr.getB("AtEnd"):
		inst = CAP.CapArea("Instrument",itr,1)
		itr.getB("IncNext")
		print()
		print(inst.getS("Display"))

	cmiInfo[0].terminate() # send sigTerm to shutdown cmiservice.

portToUse = killOldCmi(5582) # Use a non-typical CapPort# so it is unused when we start.

if not slotList:
	print("No slots selected.  Loading ignored.")
	displayConfig(portToUse)
else:
	doInstall(slotList, portToUse,   "CdbHbLoader.xml", 2)
	doInstall(slotList, portToUse+1, "CdbHbFlash.xml", 15)
	displayConfig(portToUse+2)
print() 

