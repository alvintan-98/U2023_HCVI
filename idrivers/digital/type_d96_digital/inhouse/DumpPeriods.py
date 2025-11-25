#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0
start_ts = 0
stop_ts = 10

#--------------------------------------------------------------------------------------
usage = """DumpDPinReg:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
    -start_ts=n : TimeSet start, default = 0
    -stop_ts=n  : TimeSet stop, default = 10
"""

def processMyArgs():
    global slot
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

import CAP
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
## print "  RegBus's=",instr.listRegisterBuss()
## print

dmdReg = TesterBus.Register()
dmdReg.setRegisterBus(instr.getRegisterBus("DmdBus"))

active_page = dmdReg.read(0x10) # save the active page
tbus = CAP.CapArea("TesterBus")
master_clock = tbus.getD("MasterClock");
per_ratio = (50.0e6 / master_clock)
per_ts_lsb = (2.5e-9 / 128) * per_ratio
ext_per_ts_lsb = (2.5e-9 / 128 / 256) * per_ratio
print("master_clock=%10.10g, per_ratio=%10.10g, per_ts_lsb=%10.10g, ext_per_ts_lsb=%10.10g" % (master_clock, per_ratio, per_ts_lsb, ext_per_ts_lsb))

print()
print("FSet/TSet")
print("---------")

omni_index = 0
while omni_index < 2 :
    if (omni_index < 1) :
        dmdReg.write(0x10, 0)     # force the Page to Omni-0
    else :
        dmdReg.write(0x10, 1)     # force the Page to Omni-1

    # dmdReg.write(0x800004, 0)                   # OM_CH_REG (always use location 0, since we updated the vp_ram at location 0 for correct channel select
    
    current_ts = start_ts
    #per_ts_lsb = 2.5e-9 # ((2.5nS / 128) / 256) = 76.293945313e-15
    
    while current_ts < stop_ts :
        ts = current_ts
        tset_period_value = dmdReg.read(0x81c400 | (ts<<2))   # TG_PER_EXP_RAM
        period_value = tset_period_value * ext_per_ts_lsb
        print("%6d  Omni[%d]=%10.10g (= %s * %10.10g)" % (ts, omni_index, period_value, phex(tset_period_value), ext_per_ts_lsb))
        current_ts += 1

    omni_index += 1
    break    # No need to dump the 2nd Omni, since it should have same value
    
print()

dmdReg.write(0x10, active_page) # restore the active page
