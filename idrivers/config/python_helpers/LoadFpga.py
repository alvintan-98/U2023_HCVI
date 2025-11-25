#!/usr/bin/python3
#**************************************************************************	   
# (c) Copyright 2010-2010 LTX-Credence Inc, unpublished work.			  *
#	This computer program includes Confidential, Proprietary Information  *	   
#	and is a trade secret of LTX-Credence.	All use, disclosure, and/or	  *	   
#	reproduction is prohibited unless authorized in writing by an officer *	   
#	of LTX-Credence.  All Rights Reserved.								  *
#**************************************************************************	   
# This Python module loads FPGA's on the Phoenix tester
# It uses a running cmiService to do the actual work, so it must be running.
# The cmiService must have been started with the instrument/FPGA database
# specified in order for it to find the proper file to load
usage1 = """LoadFpga.py:
Load FPGA's on Phoenix tester

Load Parameters:
    -noDma                : Do not use DMA for FPGA loading (DMA is used by default)
    -force=<slots>        : Force FPGA loading of selected slots even if loaded FPGA version is current
    -single               : Load FPGA's in serial order, do not attempt parallel load across slots
    -trig=<slots>         : Trigger the CPI reload from FLASH for the given slots
    -cpi[=<slots>]        : Load system defined CPI for given (default=all) slots
    -slots=<slotList>     : Load system defined FPGA's on given slots"""
usage2 = """\
    where <slots> is a list, range or combination of slots to load on, eg 1-3,4,6,10-12. If omitted, all slots are tried.
    appending 'n', 'd', or 'x' on -cpi forces the particular FPGA type for instruments where type cannot
    be determined.
"""
import time, sys, os, re

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

forceLoad = 0
useDma = 1
doCpi = 0
single = 0
nowait = 0
trigCpi = 0
cpiSlots = ""
cpiTable = dict()
forceSlots = ""
limitSlots = ""

def processMyArgs(cpiTypes):
	global forceLoad
	global useDma
	global doCpi
	global single
	global nowait
	global trigCpi
	global cpiSlots
	global cpiTable
	global forceSlots
	global limitSlots
	
	err = 0
	argc = 0
	numargs = len(sys.argv)
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1): continue
		if (argc <= numargs):
			asplit = arg.split("=")
			cmd = asplit[0].lower()
			if (len(asplit) == 1):
				if (cmd == "-nodma"):  useDma = 0
				elif (cmd == "-single"): single = 1
				elif (cmd == "-cpi"):	 doCpi = 1
				elif (cmd == "-trig"):	 trigCpi = 1
				elif (cmd == "-nowait"):   nowait = 1
				else: err = 1
			elif (len(asplit) != 2): err = 1
			elif (cmd[0] != '-'): err = 1
			elif (cmd == "-cpi"):
				doCpi = 1
				cpiSlots = asplit[1]
			elif (cmd in cpiTypes): # Lower case matching.
				doCpi = 1
				if (len(cpiSlots) != 0): cpiSlots += ","
				cpiSlots += asplit[1]
				cpiTable.setdefault(cpiTypes[cmd], asplit[1])
			elif (cmd == "-trig"):
				trigCpi = 1
				doCpi = 0	# trigger flash cpi wipes out a CPI load.
				cpiSlots = asplit[1]
			elif (cmd == "-force"):
				forceLoad = 1
				forceSlots = asplit[1] 
			elif (cmd == "-slots") or (cmd == "-slot") or (cmd == "-s"):
				limitSlots = asplit[1]
			else: err = 1
	if (doCpi and cpiSlots == ""):
		cpiSlots = "0-63"
	return err != 0

import InstrGeneric
from InstrGeneric import TesterBus
from TesterBus import CAP

cpiTypes = dict()  # Dict "-lowercaseCpiName" : "CPIname" 
reSetSlot = re.compile(r"SetSlot(\S+)")
for cmiTok in TesterBus.tbus.getS("Help.CAP.CMI.List").split(","):
	cmatch = reSetSlot.match(cmiTok)
	if (cmatch): cpiTypes.setdefault("-"+cmatch.group(1).lower(), cmatch.group(1))

if (processMyArgs(cpiTypes)): # help information
	print(usage1)
	cmsg = " ** User directed CPI load tokens: "
	for c in cpiTypes:
		cmsg += " " + c
	cmsg += "=<slots> : Load the selected CPI type."
	print(cmsg)
	print(usage2)	
	sys.exit()

def findSegBus():
	allSlots = TesterBus.Resource("AllSystemResources")
	slotItr = allSlots.getSlotRsrcIter()
	while not slotItr.atEnd():
		instr = slotItr.getInstrument()
		next(slotItr)
		if "Seg1" in instr.listRegisterBuss():
			return instr.getRegisterBus("Seg1")
	return 0

segbus1 = 0
try:
	segbus1 = findSegBus()
	if (segbus1):
		origState1 = segbus1._cap.getS("CAP.CPI.RegBus.OverRide")
		if (useDma):
			print("Using DMA to load FPGA's")
			segbus1._cap.setS("CAP.CPI.RegBus.Enable","RDMA,WDMA,SDMA,ADMA")
		else:
			print("NOT Using DMA to load FPGA's")
			segbus1._cap.setS("CAP.CPI.RegBus.OverRide","RDMA,WDMA,SDMA,ADMA")
except:
	useDma = 0

cmi=CAP.CapArea("CMI")
cmi.setS("SWVersion","1.0.0")
if (single):
	print("Forcing single thread (serial load) mode.")
	cmi.setS("Debug.Env.Name",	"PHX_FPGALOAD_MODE")
	cmi.setS("Debug.Env.Value", "SINGLE")

cmi.setS("Messages","-") # set to capture messages for local reflection.

# Trigger loading of selected items.
if (forceLoad):
	print("Forcing reload of FPGA's in slots ", forceSlots);
	cmi.setS("ReloadSlots",forceSlots)

start = cmi.getD("CapArea.PerfTime")
if (trigCpi):
	cmi.setS("TrigCpi",cpiSlots)
elif (doCpi):
	for n in cpiTable:
		cmi.setS("SetSlot"+n, cpiTable[n])
	cmi.setS("LoadCpi",cpiSlots)
elif (limitSlots):
	cmi.setS("LoadFpgaSlots",limitSlots)
else:
	cmi.invoke("LoadFpga")

# Wait for loading to complete
if (not nowait):
	print("Waiting for FPGA.")
	msg = cmi.getS("Messages")
	if (not msg == ""):
		print((msg), end=' ')
	while (not cmi.getB("FpgaDone")):
		msg = cmi.getS("Messages")
		if (not msg == ""):
			print((msg), end=' ')
		time.sleep(0.1)
	delta = cmi.getD("CapArea.PerfTime") - start - 0.4
	if (delta < 0): delta = "< 0.2"
	print(" Load FPGA: time= ", delta)
	print((cmi.getS("Messages")), end=' ')
	print("FPGA Load Done.")
	print((cmi.getS("FpgaStatus")))
else:
	print(" Sleeping for 1 hour for debug. Hit ctrl-C to exit")
	time.sleep(3600)

if (single):
	cmi.setS("Debug.Env.Name",	"PHX_FPGALOAD_MODE")
	cmi.setS("Debug.Env.Value", "")

if segbus1:
	try:
		segbus1._cap.setS("CAP.CPI.RegBus.OverRide",origState1)
	except:
		pass

