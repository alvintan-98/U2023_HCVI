#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0
start_tch = 0
stop_tch = 1
start_ts = 0
stop_ts = 128

#--------------------------------------------------------------------------------------
usage = """DumpCalRam:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
    -start_tch=n : TCH start, default = 0
    -stop_tch=n  : TCH Pattern, default = 1
    -start_ts=n : TimeSet start, default = 0
    -stop_ts=n  : TimeSet stop, default = 10
"""

def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global start_ts
    global stop_ts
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
        elif (cmd == "-start_tch"): start_tch = int(asplit[1])
        elif (cmd == "-stop_tch"): stop_tch = int(asplit[1])
        elif (cmd == "-start_ts"): start_ts = int(asplit[1])
        elif (cmd == "-stop_ts"): stop_ts = int(asplit[1])
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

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
## print "======================================================="
## print instr.display()
print("  RegBus's=",instr.listRegisterBuss())
print()

dmdReg = TesterBus.Register()
dmdReg.setRegisterBus(instr.getRegisterBus("DmdBus"))

active_page = dmdReg.read(0x10) # save the active page

# Save the location 0 of the OM_VP_RAM0, OM_VP_RAM1 from both Omni's
dmdReg.write(0x10, 0)     # force the Page to Omni-0
omni0_pm_vp_ram0_loc0 = dmdReg.read(0x820000) & 0xFFFFFF
omni0_pm_vp_ram1_loc0 = dmdReg.read(0x828000) & 0xFFFFFF
dmdReg.write(0x10, 1)     # force the Page to Omni-1
omni1_pm_vp_ram0_loc0 = dmdReg.read(0x820000) & 0xFFFFFF
omni1_pm_vp_ram1_loc0 = dmdReg.read(0x828000) & 0xFFFFFF

current_tch = start_tch
while current_tch < stop_tch :
    if (current_tch < 48) :
        dmdReg.write(0x10, 0)     # force the Page to Omni-0
        # Update the location 0 of the vp_ram for current channel
        omni_vp_value_48_bit = 0x1 << current_tch
        dmdReg.write(0x820000, (omni_vp_value_48_bit >>  0) & 0xFFFFFF)
        dmdReg.write(0x828000, (omni_vp_value_48_bit >> 24) & 0xFFFFFF)
    else :
        dmdReg.write(0x10, 1)     # force the Page to Omni-1
        # Update the location 0 of the vp_ram for current channel
        omni_vp_value_48_bit = 0x1 << (current_tch - 48)
        dmdReg.write(0x820000, (omni_vp_value_48_bit >>  0) & 0xFFFFFF)
        dmdReg.write(0x828000, (omni_vp_value_48_bit >> 24) & 0xFFFFFF)

    print("Tester Channel: >>>> %d <<<<" % current_tch)
##    dmdReg.write(0x800004, current_tch)                   # OM_CH_REG
    dmdReg.write(0x800004, 0)                   # OM_CH_REG (always use location 0, since we updated the vp_ram at location 0 for correct channel select
    current_ts = start_ts
    ts_lsb = 19.53125e-12
    while current_ts < stop_ts :
        ts = current_ts
        tgcal_reg_value = dmdReg.read(0xC01800 | (ts << 2)) & 0xFFF  # TG_CAL_RAM
        tgcal_value = tgcal_reg_value * ts_lsb
        print("[%3d, 0x%02x] = %-11g (0x%08x, %11gnS)" % (current_ts, current_ts, tgcal_value, tgcal_reg_value, (tgcal_value * 1.0e+9)))
        current_ts += 1

    print()
    current_tch += 1

# Restore the location 0 of the OM_VP_RAM0, OM_VP_RAM1 from both Omni's
# dmdReg.write(0x10, 0)     # force the Page to Omni-0
# dmdReg.write(0x820000, omni0_pm_vp_ram0_loc0)
# dmdReg.write(0x828000, omni0_pm_vp_ram1_loc0)
# dmdReg.write(0x10, 1)     # force the Page to Omni-1
# dmdReg.write(0x820000, omni1_pm_vp_ram0_loc0)
# dmdReg.write(0x828000, omni1_pm_vp_ram1_loc0)

dmdReg.write(0x10, active_page) # restore the active page
