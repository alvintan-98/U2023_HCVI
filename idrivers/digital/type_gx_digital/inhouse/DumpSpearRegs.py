#!/usr/bin/python3
import os, sys

sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_GX1 import *
from InstrGeneric import TesterBus
#--------------------------------------------------------------------------------------

slot = 9
beginCh = 0
endCh = 7
cal = 0
debug = 0

usage = """DumpSpearRegs:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -bch=n      : begin ch (0..191), default = 0
    -ech=n      : end ch  (0..191), default = 7
    -st_tch=n   : Same as -bch
    -sp_tch=n   : Same as -ech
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
            if ((beginCh < 0) or (beginCh >= 192)) :
                err = 1
        elif (cmd == "-st_tch"):
            beginCh = int(asplit[1])    # st_tch is always decimal (Base10)
            if ((beginCh < 0) or (beginCh >= 192)) :
                err = 1
        elif (cmd == "-ech"):
            endCh = int(asplit[1])     # ech is always decimal (Base10)
            if ((endCh < 0) or (endCh >= 192)) :
                err = 1
        elif (cmd == "-sp_tch"):
            endCh = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((endCh < 0) or (endCh >= 192)) :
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
    reg = TesterBus.Register()

    chCount = endCh - beginCh + 1
    # if adding or removing a per PE register, update globalRegNames, globalRegisters, and globalRegCount
    globalRegNames =  ['GLBL_STAT       (0x000) =',
                       'GLBL_CTRL       (0x004) =',
                       'DEV_ID          (0x00C) =',
                       'CALBUS_FRC      (0x010) =',
                       'ADCBUS_XCTRL    (0x014) =',
                       'ADCBUS_SEL      (0x018) =',
                       'TXRX_ALIGN      (0x020) =',
                       'CAP_VERN        (0x024) =',
                       'DMUX0           (0x028) =',
                       'DMUX1           (0x02C) =',
                       'TEST_CFG        (0x030) =',
                       'TESTMEM_P       (0x038) =',
                       'TESTMEM_D       (0x03C) =',
                       'TESTMEM_I       (0x040) =',
                       'TESTMEM_S       (0x044) =',
                       'VERN_SPAN_P     (0x0C8) =',
                       'VERN_FIX_SPAN_P (0x0CC) =',
                       'VDATPTR         (0x0D0) =',
                       'TGPTR           (0x0D4) =',
                       'TGPERIOD        (0x0D8) =',
                       'TGPERIOD_P      (0x0DC) =',
                       'LST_XFER        (0x0EC) =',
                       'RSRC            (0x0F0) =',
                       'LFSR            (0x0F4) =',
                       'DIAG            (0x0F8) =',
                       'DEV_REV         (0x0FC) =']
    globalRegisters = [SEG1.PE.GLBL_STAT,
                       SEG1.PE.GLBL_CTRL,
                       SEG1.PE.DEV_ID,
                       SEG1.PE.CALBUS_FRC,
                       SEG1.PE.ADCBUS_XCTRL,
                       SEG1.PE.ADCBUS_SEL,
                       SEG1.PE.TXRX_ALIGN,
                       SEG1.PE.CAP_VERN,
                       SEG1.PE.DMUX0,
                       SEG1.PE.DMUX1,
                       SEG1.PE.TEST_CFG,
                       SEG1.PE.TESTMEM_P,
                       SEG1.PE.TESTMEM_D,
                       SEG1.PE.TESTMEM_I,
                       SEG1.PE.TESTMEM_S,
                       SEG1.PE.VERN_SPAN_P,
                       SEG1.PE.VERN_FIX_SPAN_P,
                       SEG1.PE.VDATPTR,
                       SEG1.PE.TGPTR,
                       SEG1.PE.TGPERIOD,
                       SEG1.PE.TGPERIOD_P,
                       SEG1.PE.LST_XFER,
                       SEG1.PE.RSRC,
                       SEG1.PE.LFSR,
                       SEG1.PE.DIAG,
                       SEG1.PE.DEV_REV]
    globalRegCount = 26

    # if adding or removing a per ch register, update perChRegNames, perChRegisters, and perChRegCount
    perChRegNames  =  ['STG.DUT_CONNECT (0xd68) =',
                       'PWRCTL          (0x100) =',
                       'DAC_PWRCTL      (0x104) =',
                       'TGMODE_DRV      (0x108) =',
                       'TGMODE_STB      (0x10C) =',
                       'TGMODE_TST      (0x110) =',
                       'TGFMT           (0x114) =',
                       'TGMSK           (0x118) =',
                       'TGDRV           (0x11C) =',
                       'TGIOE           (0x120) =',
                       'TGSTB           (0x124) =',
                       'DRV_TGMSK       (0x128) =',
                       'IOE_TGMSK       (0x12C) =',
                       'STB_TGMSK       (0x130) =',
                       'TGCAL_DAT0      (0x134) =',
                       'TGCAL_DAT1      (0x138) =',
                       'TGCAL_IOE0      (0x13C) =',
                       'TGCAL_IOD0      (0x140) =',
                       'TGCAL_IOE1      (0x144) =',
                       'TGCAL_IOD1      (0x148) =',
                       'TGCAL_STB0A     (0x14C) =',
                       'TGCAL_STB0B     (0x150) =',
                       'TGCAL_STB1A     (0x154) =',
                       'TGCAL_STB1B     (0x158) =',
                       'TGOVR_DAT       (0x15C) =',
                       'TGOVR_IOE       (0x160) =',
                       'TGOVR_STB0      (0x164) =',
                       'TGOVR_STB1      (0x168) =',
                       'PMU_CFG         (0x16c) =',
                       'PMU_IRNG        (0x170) =',
                       'PMU_TERM        (0x174) =',
                       'FV              (0x178) =',
                       'FI              (0x17C) =',
                       'PMU_FI_VCH      (0x180) =',
                       'PMU_FI_VCL      (0x184) =',
                       'PMU_FV_ICLMP    (0x188) =',
                       'DRV_ROUT        (0x18C) =',
                       'DRVH            (0x190) =',
                       'DRVL            (0x194) =',
                       'VTERM           (0x198) =',
                       'CMPH            (0x19C) =',
                       'CMPL            (0x1A0) =',
                       'CHAN_BUS        (0x1A4) =',
                       'CMP_CFG         (0x1A8) =',
                       'CMP_DIAG        (0x1AC) =',
                       'VERN_SPAN       (0x1B0) =',
                       'VERN_FIX_SPAN   (0x1B4) =',
                       'DAC_CTRL        (0x1B8) =',
                       'ANA_MISC        (0x1BC) =',
                       'VDAT            (0x1C0) =']
    perChRegisters =  [SEG1.STG.DUT_CONNECT,
                       SEG1.PE.PWRCTL,
                       SEG1.PE.DAC_PWRCTL,
                       SEG1.PE.TGMODE_DRV,
                       SEG1.PE.TGMODE_STB,
                       SEG1.PE.TGMODE_TST,
                       SEG1.PE.TGFMT,
                       SEG1.PE.TGMSK,
                       SEG1.PE.TGDRV,
                       SEG1.PE.TGIOE,
                       SEG1.PE.TGSTB,
                       SEG1.PE.DRV_TGMSK,
                       SEG1.PE.IOE_TGMSK,
                       SEG1.PE.STB_TGMSK,
                       SEG1.PE.TGCAL_DAT0,
                       SEG1.PE.TGCAL_DAT1,
                       SEG1.PE.TGCAL_IOE0,
                       SEG1.PE.TGCAL_IOD0,
                       SEG1.PE.TGCAL_IOE1,
                       SEG1.PE.TGCAL_IOD1,
                       SEG1.PE.TGCAL_STB0A,
                       SEG1.PE.TGCAL_STB0B,
                       SEG1.PE.TGCAL_STB1A,
                       SEG1.PE.TGCAL_STB1B,
                       SEG1.PE.TGOVR_DAT,
                       SEG1.PE.TGOVR_IOE,
                       SEG1.PE.TGOVR_STB0,
                       SEG1.PE.TGOVR_STB1,
                       SEG1.PE.PMU_CFG,
                       SEG1.PE.PMU_IRNG,
                       SEG1.PE.PMU_TERM,
                       SEG1.PE.FV,
                       SEG1.PE.FI,
                       SEG1.PE.PMU_FI_VCH,
                       SEG1.PE.PMU_FI_VCL,
                       SEG1.PE.PMU_FV_ICLMP,
                       SEG1.PE.DRV_ROUT,
                       SEG1.PE.DRVH,
                       SEG1.PE.DRVL,
                       SEG1.PE.VTERM,
                       SEG1.PE.CMPH,
                       SEG1.PE.CMPL,
                       SEG1.PE.CHAN_BUS,
                       SEG1.PE.CMP_CFG,
                       SEG1.PE.CMP_DIAG,
                       SEG1.PE.VERN_SPAN,
                       SEG1.PE.VERN_FIX_SPAN,
                       SEG1.PE.DAC_CTRL,
                       SEG1.PE.ANA_MISC,
                       SEG1.PE.VDAT]
    perChRegCount = 50

    MAX_CH_PER_PE = 8

    class ChPair() :
        begin = 0
        end = 0

    chPairList = []
    chIdx = 0
    resource = beginCh
    chCountPerPe = 0
    beginRsrc = resource
    loopCount = 0
    while resource <= endCh : 
        if (((resource + 1) % MAX_CH_PER_PE) == 0 or (resource == endCh)) :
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
        sys.stdout.write("                        ")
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
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()):  # help information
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
    
    rsrc = TesterBus.Resource("Slot" + str(slot))
    instr = rsrc.getInstrument()
    if (debug == 1):
        # Display instrument information
        print("=======================================================")
        print(instr.display())
        print("=======================================================")
        # Display available buses on the instrument
        print("RegBus's=", instr.listRegisterBuss())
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

if __name__ == '__main__':
    main()
