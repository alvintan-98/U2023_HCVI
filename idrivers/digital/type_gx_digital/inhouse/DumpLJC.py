#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_GX1 import *

#--------------------------------------------------------------------------------------

slot = 9
start_tch = 0
stop_tch = 15
cal = 0
debug = 0

usage = """DumpLJC:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -st_tch=n   : TCH start (0..191), default = 0
    -sp_tch=n   : TCH stop  (0..191), default = 7
    -debug      : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global debug
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if cmd == "-debug": debug = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-st_tch"):
            start_tch = int(asplit[1])    # st_tch is always decimal (Base10)
            if ((start_tch < 0) or (start_tch >= 192)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch >= 192)) :
                err = 1
        elif cmd == "-debug":
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

def read_dds_value(addr):
     reg.write(SEG1.STG.DDSINST, SEG1.STG.DDSINST_INST_WE | addr << SEG1.STG.DDSINST_INST_OFFSET | 1 << SEG1.STG.DDSINST_RW_OFFSET)
     ddsdat0_value     = reg.read(SEG1.STG.DDSDAT0) & 0xFFFFFFFF
     ddsdat1_value     = reg.read(SEG1.STG.DDSDAT1) & 0xFFFFFFFF
     return ("ADDR %2X, DDSDAT1 = %8X, DDSDAT0 = %8X" % (addr, ddsdat1_value, ddsdat0_value))

#--------------------------------------------------------------------------------------

def decode_freq_value():
     reg.write(SEG1.STG.DDSINST, SEG1.STG.DDSINST_INST_WE | 0x14 << SEG1.STG.DDSINST_INST_OFFSET | 1 << SEG1.STG.DDSINST_RW_OFFSET)
     ddsdat0_value     = reg.read(SEG1.STG.DDSDAT0) & 0xFFFFFFFF
     ddsdat1_value     = reg.read(SEG1.STG.DDSDAT1) & 0xFFFFFFFF
     FTW = (ddsdat1_value << 32) | ddsdat0_value
     freq_val = FTW / 262144
     return (freq_val)
    
#--------------------------------------------------------------------------------------

def decode_ratio_value(reg_value):
    ratio = 1 << reg_value;
    if (ratio > 64):
        ratio = 64
    return ratio

#--------------------------------------------------------------------------------------

def decode_freq_str(freq):
    str = "Hz"
    rfreq = freq
    if (freq >= 1000):
        str = "KHz"
        rfreq = freq / 1000.0
    if (freq >= 1000000):
        str = "MHz"
        rfreq = freq / 1000000.0
    return ("%4.4f%s" % (rfreq, str))

#--------------------------------------------------------------------------------------

def read_seg_regs():
#     print "TM_FREQ_GATE = %8X" % (reg.read(SEG1.STG.TM_FREQ_GATE) & 0xFFFFFFFF)
#     print "TM_FREQ_CSR  = %8X" % (reg.read(SEG1.STG.TM_FREQ_CSR) & 0xFFFFFFFF)
     return 0

def read_pin_regs(res):
#     print "CH %3d: TM_FREQ_CTR = %8X" % (res,reg.read(SEG1.STG.TM_FREQ_CTR) & 0xFFFFFFFF)
#     print "CH %3d: TM_GATE_DLY = %8X" % (res,reg.read(SEG1.STG.TM_GATE_DLY) & 0xFFFFFFFF)
#     print "CH %3d: TGMODE_STB  = %8X" % (res,reg.read(SEG1.PE.TGMODE_STB) & 0xFFFFFFFF)
#     print "CH %3d: TG_MODE_STB = %8X" % (res,reg.read(SEG1.STG.TG_MODE_STB) & 0xFFFFFFFF)
#     print "CH %3d: TG_WFCAP = %8X" % (res,reg.read(SEG1.STG.TG_WFCAP) & 0xFFFFFFFF)
#     print "CH %3d: TG_CSR = %8X" % (res,reg.read(SEG1.STG.TG_CSR) & 0xFFFFFFFF)
#     print "CH %3d: TG_DRVDAT_T0 = %8X" % (res,reg.read(SEG1.STG.TG_DRVDAT_T0) & 0xFFFFFFFF)
#     print "CH %3d: TG_DRVDAT_T0 = %8X" % (res,reg.read(SEG1.STG.TG_DRVDAT_T0) & 0xFFFFFFFF)
#     print "CH %3d: %10s  = %8X" % (res,"STATUS", reg.read(SEG1.STG.STATUS) & 0xFFFFFFFF)
#     print "CH %3d: %10s  = %8X" % (res,"TG_CSR", reg.read(SEG1.STG.TG_CSR) & 0xFFFFFFFF)
#     print "CH %3d: %10s  = %8X" % (res,"CGEN_CSR", reg.read(SEG1.STG.CGEN_CSR) & 0xFFFFFFFF)
#     print "CH %3d: %10s  = %8X" % (res,"VGEN_FRAME", reg.read(SEG1.STG.VGEN_FRAME) & 0xFFFFFFFF)
     return 0;

def setup_seg_regs():
#     reg.write(SEG1.STG.TM_FREQ_GATE, 0x140000)
#     reg.write(SEG1.STG.DDSCSR, 3)
#     reg.write(SEG1.STG.CGEN_CSR, SEG1.STG.CGEN_CSR_SOFT_RST);
#     reg.write(SEG1.STG.CSC_CSR, SEG1.STG.CSC_CSR_CSC_RST);
#     reg.write(SEG1.STG.CLC_CSR, SEG1.STG.CLC_CSR_CLC_RST);
     return 0

def setup_pin_regs():
#    reg.write(SEG1.STG.CGEN_CSR, 0x10)
#    reg.write(SEG1.PE.TGMODE_DRV, 0x100)
#    reg.write(SEG1.STG.TM_FREQ_CTR, 0x140000)
    return 0

#--------------------------------------------------------------------------------------

def dumpLJC (slot, start_tch, stop_tch) :

    display_header = True
    print("Slot        = %8d" % (slot))   
    resource = start_tch
    setup_seg_regs()
    read_seg_regs()
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
    ddscsr_value = reg.read(SEG1.STG.DDSCSR) & 0xFF
    print("DDSCSR      = %8X" % (ddscsr_value))

    print("DDS: %s" % (read_dds_value(0x10)))
    print("DDS: %s" % (read_dds_value(0x11)))
    print("DDS: %s" % (read_dds_value(0x12)))
    print("DDS: %s" % (read_dds_value(0x13)))
    print("DDS: %s" % (read_dds_value(0x14)))
    print("DDS: %s" % (read_dds_value(0x15)))
    print("DDS: %s" % (read_dds_value(0x16)))
    print("DDS: %s" % (read_dds_value(0x17)))
    print("DDS: %s" % (read_dds_value(0x18)))
#    ddsdat0_value     = reg.read(SEG1.STG.DDSDAT0) & 0xFFFFFFFF
#    print "DDSDAT0    = %8X" % (ddsdat0_value)
#    ddsdat1_value     = reg.read(SEG1.STG.DDSDAT1) & 0xFFFFFFFF
#    print "DDSDAT1    = %8X" % (ddsdat1_value)
#    ddsinst_value     = reg.read(SEG1.STG.DDSINST) & 0xFFFFFFFF
#    print "DDSINST    = %8X" % (ddsinst_value)
    dds_freq = decode_freq_value()
    print("Clock Freq = %s" % (decode_freq_str(dds_freq)))
    print()
    print("Channels in LJC Mode:")
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        setup_pin_regs()
        read_pin_regs(resource)
        tgmode_drv_val = reg.read(SEG1.PE.TGMODE_DRV) & 0xFFFFFFFF
        ljc_ena = (tgmode_drv_val & SEG1.STG.TG_MODE_DRV_DRIVER_MODE) >> SEG1.STG.TG_MODE_DRV_DRIVER_MODE_OFFSET
        ljc_div = (tgmode_drv_val & SEG1.STG.TG_MODE_DRV_LJCDIV) >> SEG1.STG.TG_MODE_DRV_LJCDIV_OFFSET
        ljc_ratio = decode_ratio_value(ljc_div)
        pin_freq = dds_freq / ljc_ratio
#        print "CH %2d: TG_MODE_DRV = %8X, ljc_ena = %d, ljc_div = %d, ljc_ratio = %d" % (resource, tgmode_drv_val, ljc_ena, ljc_div, ljc_ratio)
        if (ljc_ena == 1):
            print("    Channel: %2d %9s: Ratio %2d - Frequency %10s" % (resource, "Slot"+str(slot)+"["+str(resource)+"]", ljc_ratio, decode_freq_str(pin_freq)))
        resource = resource + 1

##    print "---  ----  ---------------  ---------------  ---------------  ---------------  ---------------"
##    print

#--------------------------------------------------------------------------------------

################################################
# MAIN:

#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import CAP
import time
import InstrGeneric
from InstrGeneric import TesterBus
#phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

if (debug == 1):
    # See who we are connected to.
    print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))
    print()

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()
if (debug == 1):
    # Display instrument information
    print("=======================================================")
    print(instr.display())
    print("=======================================================")
    # Display available buses on the instrument
    print("RegBus's=",instr.listRegisterBuss())
    print("=======================================================")
    print()
reg = TesterBus.Register()

# --------------------------------------------------

print()
print("Command: DumpLJC -slot=%d -st_tch=%d -sp_tch=%d" % (slot, start_tch, stop_tch))
print()

dumpLJC (slot, start_tch, stop_tch)

sys.exit()

#--------------------------------------------------------------------------------------
