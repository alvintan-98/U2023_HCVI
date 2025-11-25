#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0
chan_st = 0
chan_sp = 0
user_value = 0

#--------------------------------------------------------------------------------------
usage = """ReadFpgaRev:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
    -chan_st=n  : Starting Channel for the given slot, default = 0
    -chan_sp=n  : Ending   Channel for the given slot, default = 0
    -user_value=n : User value to program, default = 0
"""

def processMyArgs():
    global slot
    global chan_st
    global chan_sp
    global user_value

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
        elif (cmd == "-chan_st"): chan_st = int(asplit[1])
        elif (cmd == "-chan_sp"): chan_sp = int(asplit[1])        
        elif (cmd == "-user_value"): user_value = int(asplit[1])        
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

if (os.path.exists("/vobs/idrivers/XDB/DMD/derived/python")):
    sys.path.append("/vobs/idrivers/XDB/DMD/derived/python")

import DPIN96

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

chan = chan_st
while chan <= chan_sp :
    if (chan < 48) :
        dmdReg.write(0x10, 0)     # force the Page to Omni-0
        # Update the location 0 of the vp_ram for current channel
        omni_vp_value_48_bit = 0x1 << chan
        dmdReg.write(0x820000, (omni_vp_value_48_bit >>  0) & 0xFFFFFF)
        dmdReg.write(0x828000, (omni_vp_value_48_bit >> 24) & 0xFFFFFF)
    else :
        dmdReg.write(0x10, 1)     # force the Page to Omni-1
        # Update the location 0 of the vp_ram for current channel
        omni_vp_value_48_bit = 0x1 << (chan - 48)
        dmdReg.write(0x820000, (omni_vp_value_48_bit >>  0) & 0xFFFFFF)
        dmdReg.write(0x828000, (omni_vp_value_48_bit >> 24) & 0xFFFFFF)

    dmdReg.write(0x800004, 0)                   # OM_CH_REG (always use location 0, since we updated the vp_ram at location 0 for correct channel select

    cur_value = dmdReg.read(0xC00524); # TG_EDGES_DIS
    print("TG_EDGES_DIS[%d]: %s" % (chan, phex(cur_value)))

    print("Writing value of %s" % (phex(user_value)))
    dmdReg.write(0xC00524, user_value); # TG_EDGES_DIS

    cur_value = dmdReg.read(0xC00524); # TG_EDGES_DIS
    print("TG_EDGES_DIS[%d]: %s" % (chan, phex(cur_value)))
    chan += 1

dmdReg.write(0x10, active_page) # restore the active page
