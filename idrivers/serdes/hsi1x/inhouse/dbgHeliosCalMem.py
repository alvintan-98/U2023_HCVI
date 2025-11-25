#!/usr/bin/python3
import os, sys, time
latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

rsrcName = "PHX_HSI1x[0]"
doclr    = 0
calFName = "DummyCalFile"
pathName = "./"

#--------------------------------------------------------------------------------------
usage = """dbgHeliosCalMem:

Optional Parameters:
	-slot=n     : Slot to program. Default is all **Non DMD slots***
	-clr        : Clear cal memory
	-cal <fileName> : Cal file name to load
	-path <Pathdir> : Path to where the file is
"""

def processMyArgs():
	global doclr
	global calFName
	global pathName
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if   (cmd == "-clr"): doclr = 1
			else: err = 1
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): rsrcName = "Slot"+asplit[1]
		elif (cmd == "-cal"):  calFName = asplit[1]
		elif (cmd == "-path"):  pathName = asplit[1]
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
TesterBus.tbus.socketReadTimeout(-1) # For SW debug disable timeout.
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

sys.path.append(pathName) # this is where your python file exists
calmodule = __import__(calFName)

################################################
# MAIN:

heliosRsrc = TesterBus.Resource(rsrcName)
slotItr = heliosRsrc.getSlotRsrcIter()
while not slotItr.atEnd():
	print("\n*******************************************************")
	rsrc = slotItr.getResource()
	instr = rsrc.getInstrument()
	print(instr.display())

	sv3a = TesterBus.Register()
	sv3a.setRegisterBus(instr.getRegisterBus("SV3BusA"))
	sv3a.write(0x232,0)
	if (doclr):
		finClr = []
		crsClr = []

		for x in range(8*17):
			finClr.append(0)
		for x in range(32*17):
			crsClr.append(0)

		sv3a.dmaWrite(0x551, finClr)
		time.sleep(2)
		print(" Fine   calMem cleared: stat= ", phex(sv3a.read(0x102)))
		sv3a.dmaWrite(0x553, crsClr)
		time.sleep(2)
		print(" Coarse calMem cleared: stat= ", phex(sv3a.read(0x102)))

	else:
		fsize = len(calmodule.dataBufFine)
		sv3a.dmaWrite(0x551, calmodule.dataBufFine)
		time.sleep(2)
		print(" ")
		print(" Fine Path=", pathName," Calfile=", calFName, " loaded: ", fsize, " words, stat= ", phex(sv3a.read(0x102)))
		print(" ")
		csize = len(calmodule.dataBufCoarse)
		sv3a.dmaWrite(0x553, calmodule.dataBufCoarse)
		time.sleep(2)
		print(" Coarse Path=", pathName, " Calfile=", calFName, " loaded: ", csize, " words, stat= ", phex(sv3a.read(0x102)))

	jport = instr.getJTagPort("JTag2_0")
	print(" **** performing SV3D reflash to trigger reload of calMem")
	jport._cap.setS("LoadSvf","/csc/proj/Phoenix/Helios/sv3dReconfig.svf")
	time.sleep(10) # allow 10 seconds to reflash 

	next(slotItr)

