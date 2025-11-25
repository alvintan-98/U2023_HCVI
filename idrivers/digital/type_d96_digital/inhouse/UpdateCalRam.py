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
usage = """UpdateCalRam:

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
print("=======================================================")
print(instr.display())
print("  RegBus's=",instr.listRegisterBuss())
print()

dmdReg = TesterBus.Register()
dmdReg.setRegisterBus(instr.getRegisterBus("DmdBus"))

active_page = dmdReg.read(0x10) # save the active page

dmdReg.write(0x10, 3)           # Force the Page to Omni-0/1
dmdReg.write(0x800004, 3202)    # Select 3202 which selects all channels

current_tch = start_tch
while current_tch < stop_tch :
##     if (current_tch < 48) :
##         dmdReg.write(0x10, 0)
##     else :
##         dmdReg.write(0x10, 1)

    print("Tester Channel: >>>> %d <<<<" % current_tch)
##     dmdReg.write(0x800004, current_tch)                   # OM_CH_REG
    current_ts = start_ts
    ts_lsb = 19.53125e-12
    while current_ts < stop_ts :
        ts = current_ts
##         tgcal_reg_value = dmdReg.read(0xC01800 | (ts << 2)) & 0xFFF  # TG_CAL_RAM
##         tgcal_value = tgcal_reg_value * ts_lsb
##         print "[%3d, 0x%02x] = %-11g (0x%08x, %11gnS)" % (current_ts, current_ts, tgcal_value, tgcal_reg_value, (tgcal_value * 1.0e+9))
        if (current_ts < 30):
            cal_value = 0x400
        elif (current_ts < 64):
            cal_value = 0x83A
        elif (current_ts < 94):
            cal_value = 0x400
        else :
            cal_value = 0x83A

        dmdReg.write((0xC01800 | ((ts +   0) << 2)), cal_value);
        dmdReg.write((0xC01800 | ((ts + 128) << 2)), cal_value);
        dmdReg.write((0xC01800 | ((ts + 256) << 2)), cal_value);
        dmdReg.write((0xC01800 | ((ts + 384) << 2)), cal_value);
        current_ts += 1

    print()
    current_tch += 1

dmdReg.write(0x10, active_page) # restore the active page
