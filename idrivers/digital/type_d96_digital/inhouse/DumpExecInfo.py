#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")

slot = -1
numvec = 0x800
dumpev = 0

#--------------------------------------------------------------------------------------
usage = """dpinDisplayExecInfo:

Optional Parameters:
	-slot=n   : Slot to display, default = -1 (all DPIns)
	-evfifo   : Display system Event setup and Last DebugHistory (destructive)
"""

def processMyArgs():
	global slot
	global numvec
	global dumpev
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if (cmd == "-evfifo"): dumpev = 1
			else: err = 1
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): slot = int(asplit[1])
		elif (cmd == "-num"): numvec = int(asplit[1])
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

import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex

reg = TesterBus.Register()

import DPIN96				# For registers.
VMC   = DPIN96.DMD.DPIN96_VMC
VMC32 = DPIN96.DMD.DPIN96_VMC_32MEG
OMNI  = DPIN96.DMD.DPIN96_OMNI

hprint= 0

def dispDPin(rsrc):
	global hprint
	instr = rsrc.getInstrument()
	reg.setRegisterBus(instr.getRegisterBus("DmdBus"))

	vmc0 = []
	vmc1 = []

	vmc0.append(reg.read(OMNI.PG_STAT_0))
	vmc0.append(reg.read(VMC.VMC_VGEN_CSR_0))
	vmc0.append(reg.read(VMC.VMC_VLD_CSR_0))
	vmc0.append(reg.read(VMC.VMC_PVC_RUN_PTR_0))	
	vmc0.append(reg.read(VMC.VMC_SEQ_CURR_IPTR_0))
	vmc0.append(reg.read(VMC32.VMC_FCC_TSTCA_0))	

	vmc1.append(reg.read(OMNI.PG_STAT_0))
	vmc1.append(reg.read(VMC.VMC_VGEN_CSR_0))
	vmc1.append(reg.read(VMC.VMC_VLD_CSR_0))
	vmc1.append(reg.read(VMC.VMC_PVC_RUN_PTR_0))	
	vmc1.append(reg.read(VMC.VMC_SEQ_CURR_IPTR_0))
	vmc1.append(reg.read(VMC32.VMC_FCC_TSTCA_0))	

	if not hprint:
		print()
		print(" DPIN execution status: ")
		print("                  OmniStat, VGEN_CSR, VLD_CSR, PVC_PTR, CURR_IPTR, FCC_TSTCA")
		hprint = 1

	print(instr.getIndexName(), "VMC0:", phex(vmc0, 8))
	print(instr.getIndexName(), "VMC1:", phex(vmc1, 8))

################################################
# MAIN:

dpins = TesterBus.Resource("DD1096")
if slot >= 0:
	dpins.logicAnd(TesterBus.Resource("Slot"+str(slot)))

slotItr = dpins.getSlotRsrcIter()
if slotItr.atEnd():
	print("No DPINs selected")
	
while not slotItr.atEnd():
	dispDPin(slotItr.getResource())
	next(slotItr)

print()
print("*******************************************************")
estat = TesterBus.tbus.getS("ErrorStatus")
if (estat):	print(estat)
else: print("No SystemStatus errors detected")
if dumpev:
	print() 
	print(TesterBus.tbus.getS("DisplayEventSetup"))
	print() 
	print(TesterBus.tbus.getS("DisplayEventHistory"))

