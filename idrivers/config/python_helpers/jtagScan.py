#!/usr/bin/python3

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

slot     = -1
scopeBus = -1

#--------------------------------------------------------------------------------------
usage = """jtagScan:

Optional Parameters:
	-slot=n        : Slot to to perform scan on. (do / scan all slots)
	-loop=jtagBus  : If set with slot >= 0 enters a scope loop on given Bus
"""

def processMyArgs():
	global slot
	global scopeBus
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): slot = int(asplit[1])
		elif (cmd == "-loop"): scopeBus = asplit[1]
		elif (cmd == "-caphost"): pass # CAP picks this up.
		elif (cmd == "-capport"): pass # CAP picks this up.
		else: err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

# 64bytes = 512 bits to support bypass on max chain.
bypassCmd= [0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
			0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
			0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,
			0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff]

# 16bytes = 128 bits to support max num devs.
dataScan= [0xff,0xff,0xff,0xff, 0xa5,0xff,0xff,0xc3,
		   0xff,0xff,0x5a,0xff, 0xff,0xff,0xff,0xff]

def scanJTag(jbus,dis):
	print("JTag:", jbus.getPath(), jbus.getName())
	jbus._cap.setI("Speed",1) # Set 5MHz speed.
	jbus._cap.setS("Command","MaintainLock")
	# Use a big scan with more than max instruction reg lenght of any instrument
	#  REM Diamond Multi-wave / Hdvi have some huge chains.
	jbus._cap.setS("State","Reset")
	jbus._cap.setS("State","IRShift") # Move to IRShift state.
	jbus._cap.setI("ScanLen",512)
	jbus._cap.setS("Command","EnableRead")
	jbus._cap.setOarray("Scan",0,bypassCmd)
	print("Chain IStat read:", phex(jbus._cap.getOarray("Scan",0,0),0,256))
	jbus._cap.setS("State","DRShift") # Move to DRShift state.
	jbus._cap.setI("ScanLen",128)
	jbus._cap.setS("Command","EnableRead")
	jbus._cap.setOarray("Scan",0,dataScan)
	print("Chain Data scan: wrote:", phex(dataScan,0,256))
	print("                  read:", phex(jbus._cap.getOarray("Scan",0,0),0,256))
	if (dis):
		jbus._cap.setS("State","Reset") # Return to reset
		jbus._cap.setS("Command","Disable")
	
def scopeJTag(jbus):
	scanJTag(jbus,0)
	print("Starting Scope loop on DataScan write, do ctrl-C to exit.")
	while (1):
		jbus._cap.setOarray("Scan",0,dataScan)
		time.sleep(0.2)
	
def checkJTag(slotRsrc,sBus):
	instr = slotRsrc.getInstrument()
	jbuss = instr.listJTagPorts()
	if (len(jbuss) == 1):
		if (jbuss[0] == '0'): return
		
	for jtag in jbuss:
		scanJTag(instr.getJTagPort(jtag),1)
	if (sBus in jbuss):
		scopeJTag(instr.getJTagPort(sBus))
	else:
		print("JTagBus ", sBus, "not in list:", jbuss, "for looping on")

################################################
# MAIN:

if (slot >= 0):
	checkJTag(TesterBus.Resource("Slot"+str(slot)),scopeBus)
else:
	allSlots = TesterBus.Resource("AllSystemResources")
	slotItr = allSlots.getSlotRsrcIter()
	while not slotItr.atEnd():
		checkJTag(slotItr.getResource(),-1)
		next(slotItr)
