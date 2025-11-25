#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0

#--------------------------------------------------------------------------------------
usage = """UpdateVPinMap:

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

active_page = dmdReg.read(0x10) # save the active page
print("============ Read BI_PAGE ===========")
print(phex(dmdReg.read(0x10)))
print("============ Write BI_PAGE to VMC-1 ===========")
dmdReg.write(0x10, 0x4) # IC

vmc = 0x800000
st_addr = 0


for ptr in range(8*1024):
    vp_map_ram_0 = dmdReg.read(0x820000 | (ptr << 2))
    vp_map_ram_1 = dmdReg.read(0x828000 | (ptr << 2))
    vp_map_ram_2 = dmdReg.read(0x830000 | (ptr << 2))
    vp_map_ram_3 = dmdReg.read(0x838000 | (ptr << 2))
    if ((vp_map_ram_0 == 0) and (vp_map_ram_1 == 0) and (vp_map_ram_2 == 0) and (vp_map_ram_3 == 0)) :
        dmdReg.write(0x820000 | (ptr << 2), 0x1 << ptr)
        #print "[%4d] 0x%06x 0x%06x 0x%06x 0x%06x" % (ptr, vp_map_ram_0, vp_map_ram_1, vp_map_ram_2, vp_map_ram_3)

dmdReg.write(0x10, active_page) # restore the active page
