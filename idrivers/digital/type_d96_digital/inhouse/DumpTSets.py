#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0
start_tch = 0
stop_tch = 1
start_ts = 0
stop_ts = 10
wide = 0

#--------------------------------------------------------------------------------------
usage = """DumpDPinReg:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
    -start_tch=n : TCH start, default = 0
    -stop_tch=n  : TCH Pattern, default = 1
    -start_ts=n : TimeSet start, default = 0
    -stop_ts=n  : TimeSet stop, default = 10
    -wide=1  : Wide display, default = 0 (false)
"""

def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global start_ts
    global stop_ts
    global wide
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
        elif (cmd == "-wide"): wide = int(asplit[1])
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------
dict_fset = {
    0x00 : "EVW_DR_L",
    0x01 : "EVW_DR_H",
    0x08 : "EVW_DR_D [F]",
    0x09 : "EVW_DR_D2",
    0x0A : "EVW_DR_D3",
    0x0C : "EVW_DR_P",
    0x0D : "EVW_DR_OFF",
    0x11 : "EVW_DR_D [P]",
    0x12 : "EVW_DR_DNOT [P]",
    0x17 : "EVW_DR_DNOT [F]",
    0x18 : "EVW_DR_D2NOT",
    0x19 : "EVW_DR_D3NOT",
    0x1D : "EVW_DR_IO",
    0x1E : "EVW_CP_[CLOSE]_L",
    0x1F : "EVW_CP_[CLOSE]_H",
    0x22 : "EVW_CP_[CLOSE]_H",
    0x26 : "EVW_CP_[CLOSE]_D",
    0x27 : "EVW_CP_[CLOSE]_D2",
    0x2A : "EVW_CP_F",
    0x2B : "EVW_CP_V",
    0x2C : "EVW_CP_OPEN_D",
    0x2D : "EVW_XCARE",
    0x2E : "EVW_CP_[CLOSE]_F",
    0x2F : "EVW_CP_OPEN_H",
    0x30 : "EVW_CP_OPEN_L",
    0x31 : "EVW_CP_[CLOSE]_L",
    0x32 : "EVW_CP_OPEN_D2",
    0x33 : "EVW_CP_OPEN_F",
    0x34 : "EVW_CP_OPEN_V",
    0x35 : "EVW_CP_DNOT",
    0x3B : "EVW_CP_D",
    0x3F : "EVW_CP_[CLOSE]_V",
    }

def fsetName (fset) :
    if (fset & 0x40) :
        return ("EVW_XCARE")
    else :
        try :
            return (dict_fset[fset & 0x3F])
        except :
            return ("EVW_XCARE")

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

# Save the location 0 of the OM_VP_RAM0, OM_VP_RAM1 from both Omni's
dmdReg.write(0x10, 0)     # force the Page to Omni-0
omni0_pm_vp_ram0_loc0 = dmdReg.read(0x820000) & 0xFFFFFF
omni0_pm_vp_ram1_loc0 = dmdReg.read(0x828000) & 0xFFFFFF
dmdReg.write(0x10, 1)     # force the Page to Omni-1
omni1_pm_vp_ram0_loc0 = dmdReg.read(0x820000) & 0xFFFFFF
omni1_pm_vp_ram1_loc0 = dmdReg.read(0x828000) & 0xFFFFFF

tbus = CAP.CapArea("TesterBus")
master_clock = tbus.getD("MasterClock");
if (master_clock < 0) :
    print("master_clock read back is -ve:%10.10g, assuming it to 50MHz" % (master_clock))
    master_clock = 50e6
per_ratio = (50.0e6 / master_clock)
ts_lsb = (2.5e-9 / 128) * per_ratio
per_ts_lsb = ts_lsb / 256
print("master_clock=%10.10g, per_ratio=%10.10g, ts_lsb=%10.10g, per_ts_lsb=%10.10g" % (master_clock, per_ratio, ts_lsb, per_ts_lsb))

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

    print()
    print("Tester Channel: >>>> %d <<<<" % current_tch)
    if (wide != 0) :
        print("%6s    %-30s    %-30s    %-30s    %-30s    %-30s" % ("F/TSet", "TG1 Event & Timing(S)",          "TG2 Event & Timing(S)",          "TG3 Event & Timing(S)",          "TG4 Event & Timing(S)",          "Period(S) (Hex)"))
        print("%6s    %-30s    %-30s    %-30s    %-30s    %-30s" % ("------", "------------------------------", "------------------------------", "------------------------------", "------------------------------", "------------------------------"))
    else :
        print("%6s    %-24s    %-24s    %-24s    %-24s" % ("F/TSet", "TG1 Event/Timing(nS)", "TG2 Event/Timing(nS)", "TG3 Event/Timing(nS)", "TG4 Event/Timing(nS)"))
        print("%6s    %-24s    %-24s    %-24s    %-24s" % ("------", "------------------------", "------------------------", "------------------------", "------------------------"))

##    dmdReg.write(0x800004, current_tch)                   # OM_CH_REG
    dmdReg.write(0x800004, 0)                   # OM_CH_REG (always use location 0, since we updated the vp_ram at location 0 for correct channel select
    current_ts = start_ts
    while current_ts < stop_ts :
        ts = current_ts
        tset_period_value = dmdReg.read(0x81c400 | (ts<<2))   # TG_PER_EXP_RAM
        period_value = tset_period_value * per_ts_lsb
        # print "%6d    Period (in Hex)=%s, (in Float)=%10g" % (ts, phex(tset_period_value), period_value)

        fset_reg_value = dmdReg.read(0xC18000 | (ts<<2))   # TG_FS_RAM
        t1_event = (fset_reg_value >>  0) & 0xFF
        t2_event = (fset_reg_value >>  8) & 0xFF
        t3_event = (fset_reg_value >> 16) & 0xFF
        t4_event = (fset_reg_value >> 24) & 0xFF
##         print "FT1: ", t1_event, "FT2: ", t2_event, "FT3: ", t3_event, "FT4: ", t4_event
##         print "FT1: ", fsetName(t1_event), "FT2: ", fsetName(t2_event), "FT3: ", fsetName(t3_event), "FT4: ", fsetName(t4_event)
        # lower 6 bits (0-63) are the fset lookup index, which is loaded 1 to 1, hence it can be used directly
        # if 0x40 is set in the fset, that format event is masked
        # if 0x80 is set its compare event, else its drive event
        t1_reg_value = dmdReg.read(0xC0E000 | (ts<<2))      # TG_TS_RAM_A
        t1_value = t1_reg_value * ts_lsb
        t2_reg_value = dmdReg.read(0xC0E400 | (ts<<2))      # TG_TS_RAM_B
        t2_value = t2_reg_value * ts_lsb
        t3_reg_value = dmdReg.read(0xC0E800 | (ts<<2))      # TG_TS_RAM_C
        t3_value = t3_reg_value * ts_lsb
        t4_reg_value = dmdReg.read(0xC0EC00 | (ts<<2))      # TG_TS_RAM_D
        t4_value = t4_reg_value * ts_lsb
##         print "[%3d]" % (ts), "T1: 0x%08x (%10g)" % (t1_reg_value, t1_value), "    T2: 0x%08x (%10g)" % (t2_reg_value, t2_value), "    T3: 0x%08x (%10g)" % (t3_reg_value, t3_value), "    T4: 0x%08x (%10g)" % (t4_reg_value, t4_value)
        if (wide != 0) :
            print("%6d    %-20s%10g    %-20s%10g    %-20s%10g    %-20s%10g    %g (%s)" % (ts, fsetName(t1_event), t1_value, fsetName(t2_event), t2_value, fsetName(t3_event), t3_value, fsetName(t4_event), t4_value, period_value, phex(tset_period_value)))
        else :
            print("%6d    %-16s%8g    %-16s%8g    %-16s%8g    %-16s%8g" % (ts, fsetName(t1_event), t1_value*1e9, fsetName(t2_event), t2_value*1e9, fsetName(t3_event), t3_value*1e9, fsetName(t4_event), t4_value*1e9))
        current_ts += 1

    if (wide != 0) :
        print("%6s    %-30s    %-30s    %-30s    %-30s    %-30s" % ("------", "------------------------------", "------------------------------", "------------------------------", "------------------------------", "------------------------------"))
    else :
        print("%6s    %-24s    %-24s    %-24s    %-24s" % ("------", "------------------------", "------------------------", "------------------------", "------------------------"))
    current_tch += 1

print()
# Restore the location 0 of the OM_VP_RAM0, OM_VP_RAM1 from both Omni's
dmdReg.write(0x10, 0)     # force the Page to Omni-0
dmdReg.write(0x820000, omni0_pm_vp_ram0_loc0)
dmdReg.write(0x828000, omni0_pm_vp_ram1_loc0)
dmdReg.write(0x10, 1)     # force the Page to Omni-1
dmdReg.write(0x820000, omni1_pm_vp_ram0_loc0)
dmdReg.write(0x828000, omni1_pm_vp_ram1_loc0)

dmdReg.write(0x10, active_page) # restore the active page
