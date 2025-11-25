#!/usr/bin/python3
import os, sys

sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_PD1 import *

#--------------------------------------------------------------------------------------

slot = 9
beginCh = 0
endCh = 7
cal = 0
debug = 0

usage = """DumpPixelRegs:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -bch=n      : begin ch (0..319), default = 0
    -ech=n      : end ch  (0..319), default = 7
    -debug      : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global beginCh
    global endCh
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
            if   cmd == "-debug": debug = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-bch"):
            beginCh = int(asplit[1])    # bch is always decimal (Base10)
            if ((beginCh < 0) or (beginCh >= 320)) :
                err = 1
        elif (cmd == "-ech"):
            endCh = int(asplit[1])     # ech is always decimal (Base10)
            if ((endCh < 0) or (endCh >= 320)) :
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

def dumpRegs (slot, beginCh, endCh) :
    global cal

    print()
    print("-----------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("Slot: %d\n" % (slot))

    chCount = endCh - beginCh + 1
    # if adding or removing a per board register, update globalRegNames, globalRegisters, and globalRegCount
    globalRegNames =  ['STATUS         (0x100) =',
                       'DAC_CSR        (0x300) =',
                       'DAC_READ       (0x304) =',
                       'DAC0_LVL       (0x308) =',
                       'DAC0_STIME     (0x30c) =',
                       'DAC1_LVL       (0x310) =',
                       'DAC1_STIME     (0x314) =',
                       'CPSW_CSR       (0x400) =',
                       'CPSW_ST0       (0x404) =',
                       'CPSW_ST1       (0x408) =',
                       'CPSW_PREV      (0x40c) =',
                       'CPSW_ST2       (0x410) =']
    globalRegisters = [SEG1.PDIG.STATUS,
                       SEG1.PDIG.DAC_CSR,
                       SEG1.PDIG.DAC_READ,
                       SEG1.PDIG.DAC0_LVL,
                       SEG1.PDIG.DAC0_STIME,
                       SEG1.PDIG.DAC1_LVL,
                       SEG1.PDIG.DAC1_STIME,
                       SEG1.PDIG.CPSW_CSR,
                       SEG1.PDIG.CPSW_ST0,
                       SEG1.PDIG.CPSW_ST1,
                       SEG1.PDIG.CPSW_PREV,
                       SEG1.PDIG.CPSW_ST2]
    globalRegCount = 12

    # if adding or removing a per ch register, update perChRegNames, perChRegisters, and perChRegCount
    perChRegNames  =  ['MEASURE_CSR    (0x200) =',
                       'TRIG_SIZE      (0x204) =',
                       'TRIG_CNT       (0x208) =',
                       'MEASURE_SIZE   (0x20c) =',
                       'MEASURE_CNT    (0x210) =',
                       'AVG_SIZE       (0x214) =',
                       'AVG_CNT        (0x218) =',
                       'TRIG_DLY       (0x21c) =',
                       'SAMPLE_INT     (0x220) =',
                       'MEMDAT         (0x224) =',
                       'MEMDAT_P       (0x228) =',
                       'CNV_RESYNC_INT (0x22c) =',
                       'ADC_CFG        (0x230) =',
                       'ADC_CFG_RD     (0x234) =',
                       'CH_ACC         (0x238) =',
                       'CHSW_CSR       (0x500) =',
                       'CHSW_STATE     (0x504) =',
                       'CHSW_PREV      (0x508) =']
    perChRegisters =  [SEG1.PDIG.MEASURE_CSR,
                       SEG1.PDIG.TRIG_SIZE,
                       SEG1.PDIG.TRIG_CNT,
                       SEG1.PDIG.MEASURE_SIZE,
                       SEG1.PDIG.MEASURE_CNT,
                       SEG1.PDIG.AVG_SIZE,
                       SEG1.PDIG.AVG_CNT,
                       SEG1.PDIG.TRIG_DLY,
                       SEG1.PDIG.SAMPLE_INT,
                       SEG1.PDIG.MEMDAT,
                       SEG1.PDIG.MEMDAT_P,
                       SEG1.PDIG.CNV_RESYNC_INT,
                       SEG1.PDIG.ADC_CFG,
                       SEG1.PDIG.ADC_CFG_RD,
                       SEG1.PDIG.CH_ACC,
                       SEG1.PDIG.CHSW_CSR,
                       SEG1.PDIG.CHSW_STATE,
                       SEG1.PDIG.CHSW_PREV]
    perChRegCount = 18

    MAX_CH_PER_ADC = 8

    class ChPair() :
        begin = 0
        end = 0

    chPairList = []
    chIdx = 0
    resource = beginCh
    beginRsrc = resource
    loopCount = 0
    while resource <= endCh : 
        if (((resource + 1) % MAX_CH_PER_ADC) == 0 or (resource == endCh)) :
            chPair = ChPair()
            chPair.begin = beginRsrc
            chPair.end = resource
            chPairList.append(chPair)
            beginRsrc = resource + 1
            loopCount += 1
        resource += 1
    loopIdx = 0

    while loopIdx < loopCount :
        beginResource = chPairList[loopIdx].begin
        endResource = chPairList[loopIdx].end
        print("Ch (%d-%d)" % (beginResource, endResource))
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(beginResource)+"]"))
        globalRegIdx = 0
        while globalRegIdx < globalRegCount :
            print("%s 0x%4x" % (globalRegNames[globalRegIdx], reg.read(globalRegisters[globalRegIdx]) & 0xFFFF))
            globalRegIdx += 1 
        print()

        perChRegValues = []
        resource = beginCh
        sys.stdout.write("                       ")
        resource = beginResource
        while resource <= endResource :
            if (resource < 10) : # 10 is the minimum of 2 digits channel number
                sys.stdout.write("      ")
            else :
                sys.stdout.write("     ")
            sys.stdout.write("ch"+str(resource))
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
            regIdx = 0
            while regIdx < perChRegCount : 
                perChRegValues.append(reg.read(perChRegisters[regIdx]) & 0xFFFF)
                regIdx += 1
            resource += 1
        print()
        dataIdx = 0
        regIdx = 0
        while regIdx < perChRegCount :
            sys.stdout.write(perChRegNames[regIdx])
            formatStr = []
            chCount = endResource - beginResource + 1
            chIdx = 0
            while chIdx < chCount :
                dataIdx = regIdx + chIdx * perChRegCount
                print("  0x%4x" % (perChRegValues[dataIdx]), end=' ')
                chIdx += 1
            print()
            regIdx += 1

        loopIdx += 1
        print()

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
phex = TesterBus.CAP.phex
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
print("Command: DumpSpearRegs.py -slot=%d -bch=%d -ech=%d" % (slot, beginCh, endCh))
print()

dumpRegs (slot, beginCh, endCh)

sys.exit()

#--------------------------------------------------------------------------------------
