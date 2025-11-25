#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0

#--------------------------------------------------------------------------------------
usage = """ReadPipeCnt:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
"""

def processMyArgs():
    global slot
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

################################################
# MAIN:

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()
print("=======================================================")
print(instr.display())
print("  RegBus's=",instr.listRegisterBuss())
print()

dmdReg = TesterBus.Register()
dmdReg.setRegisterBus(instr.getRegisterBus("DmdBus"))

vmc = 0x800000
active_page = dmdReg.read(0x10) # save the active page

dmdReg.write(0x10, 0x4)         # IC
value = dmdReg.read(vmc | 0x84)
print("Current value = %d (0x%08x)" % (value, value))
dmdReg.write(vmc | 0x84, 0xa39f)
value = dmdReg.read(vmc | 0x84)
print("New value = %d (0x%08x)" % (value, value))

dmdReg.write(0x10, 0x8)         # VMC0
value = dmdReg.read(vmc | 0x2100)
print("Current Vmc0 value: %d (0x%08x)" % (value, value))
dmdReg.write(vmc | 0x2100, 0x2c800)
value = dmdReg.read(vmc | 0x2100)
print("New Vmc0 value: %d (0x%08x)" % (value, value))

dmdReg.write(0x10, 0x9)         # VMC1
value = dmdReg.read(vmc | 0x2100)
print("Current Vmc0 value: %d (0x%08x)" % (value, value))
dmdReg.write(vmc | 0x2100, 0x2c800)
value = dmdReg.read(vmc | 0x2100)
print("New Vmc0 value: %d (0x%08x)" % (value, value))

dmdReg.write(0x10, active_page) # restore the active page
