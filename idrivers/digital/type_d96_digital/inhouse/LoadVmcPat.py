#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0
pat_st = 0
pat_sp = 21

#--------------------------------------------------------------------------------------
usage = """LoadVmcPat:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
    -start=n : Pattern start address, default = 0
    -stop=n  : Pattern stop  address, default = 21
"""

def processMyArgs():
    global slot
    global pat_st
    global pat_sp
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
        elif (cmd == "-start"): pat_st = int(asplit[1])
        elif (cmd == "-stop"): pat_sp = int(asplit[1])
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



# ---------------------------------------------------------------------------

dmdReg.write(0x10, 0x8) # vmc0
print("============ Read BI_PAGE ===========")
print(phex(dmdReg.read(0x10)))

st_addr = pat_st
dmdReg.write(0x4010 | vmc, st_addr) # VMC_VLD_PTR
print("Ptr (before): ", dmdReg.read(0x4010 |vmc)) # VMC_VLD_PTR

cur_pat_addr = pat_st
while cur_pat_addr < pat_sp :
    for ii in range (7) :
        dmdReg.write(vmc| 0x4040 | (ii<<2), 0xffffffff) # VMC_VLC_DIRECT_ACCESS

    dmdReg.write(vmc|0x4080, 0x400) # VMC_VLC_CSR inc ptr
    cur_pat_addr += 1

dmdReg.write(vmc|0x4080, 0x200) # VMC_VLC_CSR flush to dram
print("Ptr (after): ", dmdReg.read(0x4010 |vmc)) # VMC_VLD_PTR

# ---------------------------------------------------------------------------

dmdReg.write(0x10, 0x9) # vmc1

print("============ Read BI_PAGE ===========")
print(phex(dmdReg.read(0x10)))

st_addr = pat_st
dmdReg.write(0x4010 |vmc, st_addr) # VMC_VLD_PTR
print("Ptr (before): ", dmdReg.read(0x4010 |vmc)) # VMC_VLD_PTR

cur_pat_addr = pat_st
while cur_pat_addr < pat_sp :
    for ii in range (7) :
        dmdReg.write(vmc| 0x4040 | (ii<<2), 0xffffffff) # VMC_VLC_DIRECT_ACCESS

    dmdReg.write(vmc|0x4080, 0x400) # VMC_VLC_CSR inc ptr
    cur_pat_addr += 1

dmdReg.write(vmc|0x4080, 0x200) # VMC_VLC_CSR flush to dram
print("Ptr (after): ", dmdReg.read(0x4010 |vmc)) # VMC_VLD_PTR

# ---------------------------------------------------------------------------

dmdReg.write(0x10, active_page) # restore the active page
