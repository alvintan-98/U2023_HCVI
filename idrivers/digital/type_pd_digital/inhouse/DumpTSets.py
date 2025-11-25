#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("CUSTOMER_DIR")+"/python")
sys.path.append(os.getenv("CUSTOMER_DIR")+"/../inhouse/python/PHX")

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

from PHX_PD3x import *
from InstrGeneric import TesterBus
#--------------------------------------------------------------------------------------

slot = 5
start_tch = 0
stop_tch = 7
start_ts = 0
stop_ts = 9
tg_fmt = 0
tg_tsp = 0
tg_stb = 0
tg_cstb0 = 0
tg_cstb1 = 0
tg_cstb2 = 0
tg_cstb3 = 0
tg_per = 0
tgtsp = 0
tgstb = 0
tgcstb0 = 0
tgcstb1 = 0
tgcstb2 = 0
tgcstb3 = 0
tgper = 0
debug = 0


usage = """DumpTSets:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 5
    -st_tch=n   : TCH start (0..319), default = 0
    -sp_tch=n   : TCH stop  (0..319), default = 7
    -st_ts=n    : TimeSet start (0..63), default = 0
    -sp_ts=n    : TimeSet stop  (0..63), default = 9
    -tg_fmt=n   : FMT Map display (per resource), n = 0 or 1, default = 0 (not to display)
    -tg_tsp=n   : User input of a decimal number for TG_TIMESET_P, default = 0
    -tg_stb=n   : User input of a hex or decimal number for TG_STB, default = 0
    -tg_cstb0=n : User input of a hex or decimal number for TG_CSTB0, default = 0
    -tg_cstb1=n : User input of a hex or decimal number for TG_CSTB1, default = 0
    -tg_cstb2=n : User input of a hex or decimal number for TG_CSTB2, default = 0
    -tg_cstb3=n : User input of a hex or decimal number for TG_CSTB3, default = 0
    -tg_per=n   : User input of a hex or decimal number for TG_PERIOD,default = 0
    -debug      : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot, start_tch, stop_tch, start_ts, stop_ts, tg_fmt, tg_tsp, tg_stb, tg_cstb0, tg_cstb1, tg_cstb2, tg_cstb3, tg_per, tgtsp, tgstb, tgcstb0, tgcstb1, tgcstb2, tgcstb3, tgper, debug
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if cmd == "-tg_fmt": tg_fmt = 1
            elif cmd == "-debug": debug = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-st_tch"):
            start_tch = int(asplit[1])    # st_tch is always decimal (Base10)
            if ((start_tch < 0) or (start_tch >= 320)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch >= 320)) :
                err = 1
        elif (cmd == "-st_ts"):
            start_ts = int(asplit[1])     # st_ts is always decimal (Base10)
            if ((start_ts < 0) or (start_ts >= 64)) :
                err = 1
        elif (cmd == "-sp_ts"):
            stop_ts = int(asplit[1])      # sp_ts is always decimal (Base10)
            if ((stop_ts < 0) or (stop_ts >= 64)) :
                err = 1
        elif (cmd == "-tg_fmt"):
            tg_fmt = int(asplit[1])       # tg_fmt is always decimal (Base10)
            if ((tg_fmt < 0) or (tg_fmt > 1)) :
                err = 1
        elif (cmd == "-debug"):
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if ((debug < 0) or (debug > 1)) :
                err = 1
        elif (cmd == "-tg_tsp"):
            tg_tsp = int(asplit[1])     # tsp is always decimal (Base10)
            tgtsp = 1
            if ((tg_tsp < 0) or (tg_tsp >= 64)) :
                err = 1
        elif (cmd == "-tg_stb"):
            tg_stb = int(asplit[1], 0)   # 0 lets select the base
            tgstb = 1
        elif (cmd == "-tg_cstb0"):
            tg_cstb0 = int(asplit[1], 0)   # 0 lets select the base
            tgcstb0 = 1
        elif (cmd == "-tg_cstb1"):
            tg_cstb1 = int(asplit[1], 0)   # 0 lets select the base
            tgcstb1 = 1
        elif (cmd == "-tg_cstb2"):
            tg_cstb2 = int(asplit[1], 0)   # 0 lets select the base
            tgcstb2 = 1
        elif (cmd == "-tg_cstb3"):
            tg_cstb3 = int(asplit[1], 0)   # 0 lets select the base
            tgcstb3 = 1
        elif (cmd == "-tg_per"):
            tg_per = int(asplit[1], 0)   # 0 lets select the base
            tgper = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

dict_boolName = {
    False : "False",
    True  : "True",
    }

def boolName (code) :
    try :
        return (dict_boolName[code])
    except :
        return ("Invalid")

#--------------------------------------------------------------------------------------

def decode_TG_CSR (value) :
    buffer = ""
    if (value & SEG1.PD3.TG_CSR_SAW_ERR):
        buffer = buffer + "SawError, "
    if (value & SEG1.PD3.TG_CSR_SERR):
        buffer = buffer + "StbRetriggerErr, "
    if (value & SEG1.PD3.TG_CSR_INH_TGERR):
        buffer = buffer + "InhibitTrigger, "
    if (value & SEG1.PD3.TG_CSR_PFM_RESET):
        buffer = buffer + "PinFailMask "
    return buffer
    
#--------------------------------------------------------------------------------------

dict_TG_CSR__PFM_Name = {
    0 : "False",
    1 : "True"
    }

def TG_CSR__PFM_Name (code) :
    try :
        return ("PFM: " + dict_TG_CSR__PFM_Name[code])
    except :
        return ("PFM: Invalid")

dict_TG_CSR__INH_TGERR_Name = {
    0 : "False",
    1 : "True"
    }

def TG_CSR__INH_TGERR_Name (code) :
    try :
        return ("INH_TGERR: " + dict_TG_CSR__INH_TGERR_Name[code])
    except :
        return ("INH_TGERR: Invalid")

dict_TG_CSR__TSUERR_Name = {
    0 : "False",
    1 : "True"
    }

def TG_CSR__TSUERR_Name (code) :
    try :
        return ("TSUERR: " + dict_TG_CSR__TSUERR_Name[code])
    except :
        return ("TSUERR: Invalid")

dict_TG_CSR__SERR_Name = {
    0 : "False",
    1 : "True"
    }

def TG_CSR__SERR_Name (code) :
    try :
        return ("SERR: " + dict_TG_CSR__SERR_Name[code])
    except :
        return ("SERR: Invalid")

dict_TG_CSR__SAWERR_Name = {
    0 : "False",
    1 : "True"
    }

def TG_CSR__SAWERR_Name (code) :
    try :
        return ("SAW_ERR: " + dict_TG_CSR__SAWERR_Name[code])
    except :
        return ("SAW_ERR: Invalid")

def decode_TG_CSR (value) :
    buffer = ""
    buffer = buffer + TG_CSR__SAWERR_Name((value & SEG1.PD3.TG_CSR_SAW_ERR) >> SEG1.PD3.TG_CSR_SAW_ERR_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_CSR__SERR_Name((value & SEG1.PD3.TG_CSR_SERR) >> SEG1.PD3.TG_CSR_SERR_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_CSR__TSUERR_Name((value & SEG1.PD3.TG_CSR_TSUERR) >> SEG1.PD3.TG_CSR_TSUERR_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_CSR__INH_TGERR_Name((value & SEG1.PD3.TG_CSR_INH_TGERR) >> SEG1.PD3.TG_CSR_INH_TGERR_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_CSR__PFM_Name((value & SEG1.PD3.TG_CSR_PFM) >> SEG1.PD3.TG_CSR_PFM_OFFSET)
    return buffer
#--------------------------------------------------------------------------------------

dict_TG_MODE_STB__LPBK_Name = {
    0 : "False",
    1 : "True"
    }

def TG_MODE_STB__LPBK_Name (code) :
    try :
        return ("LPBK: " + dict_TG_MODE_STB__LPBK_Name[code])
    except :
        return ("LPBK: Invalid")

dict_TG_MODE_STB__CHI_Name = { ## "Current state of the high comparator"
    0 : "False",
    1 : "True"
    }

def TG_MODE_STB__CHI_Name (code) :
    try :
        return ("CHI: " + dict_TG_MODE_STB__CHI_Name[code])
    except :
        return ("CHI: Invalid")

dict_TG_MODE_STB__CLO_Name = { ## "Current state of the low comparator"
    0 : "False",
    1 : "True"
    }

def TG_MODE_STB__CLO_Name (code) :
    try :
        return ("CLO: " + dict_TG_MODE_STB__CLO_Name[code])
    except :
        return ("CLO: Invalid")

dict_TG_MODE_STB__STB_Name = {
    0 : "Normal",
    1 : "WFCapture",
    2 : "Reserved",
    3 : "Masked"
    }

def TG_MODE_STB__STB_Name (code) :
    try :
        return ("STB: " + dict_TG_MODE_STB__STB_Name[code])
    except :
        return ("STB: Invalid")

def decode_TG_MODE_STB (value) :
    buffer = ""
    buffer = buffer + TG_MODE_STB__STB_Name((value & SEG1.PD3.TG_MODE_STB_STB) >> SEG1.PD3.TG_MODE_STB_STB_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_STB__CLO_Name((value & SEG1.PD3.TG_MODE_STB_CLO) >> SEG1.PD3.TG_MODE_STB_CLO_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_STB__CHI_Name((value & SEG1.PD3.TG_MODE_STB_CHI) >> SEG1.PD3.TG_MODE_STB_CHI_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_STB__LPBK_Name((value & SEG1.PD3.TG_MODE_STB_LPBK) >> SEG1.PD3.TG_MODE_STB_LPBK_OFFSET)
    return buffer

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_PSR_MODE_STB__WFCAP_Name = {
    0 : "Disable",
    1 : "Enable",
    }

def PSR_MODE_STB__WFCAP_Name (code) :
    try :
        return ("WFCAP: " + dict_PSR_MODE_STB__WFCAP_Name[code])
    except :
        return ("WFCAP: Invalid")

dict_PSR_MODE_STB__MASK_Name = {
    0 : "Normal",
    1 : "Masked",
    }

def PSR_MODE_STB__MASK_Name (code) :
    try :
        return ("MASK: " + dict_PSR_MODE_STB__MASK_Name[code])
    except :
        return ("MASK: Invalid")


def decode_PSR_MODE_STB(value):
    buffer = ""
    buffer = buffer + PSR_MODE_STB__MASK_Name((value & SEG1.PD3.PSR_MODE_STB_MASK) >> SEG1.PD3.PSR_MODE_STB_MASK_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + PSR_MODE_STB__WFCAP_Name((value & SEG1.PD3.PSR_MODE_STB_WFCAP) >> SEG1.PD3.PSR_MODE_STB_WFCAP_OFFSET)
    return buffer
    
#--------------------------------------------------------------------------------------
dict_PE_DUT_CONNECT__MEASURE_Name = {
    0 : "MI",
    1 : "MV",
    }

def PE_DUT_CONNECT__MEASURE_Name (code) :
    try :
        return ("MEASURE: " + dict_PE_DUT_CONNECT__MEASURE_Name[code])
    except :
        return ("MEASURE: Invalid")

dict_PE_DUT_CONNECT__PMU_EN_Name = {
    0 : "Reserved",
    1 : "FV",
    2 : "FI",
    3 : "Reserved",
    }

def PE_DUT_CONNECT__PMU_EN_Name (code) :
    try :
        return ("PMU_EN: " + dict_PE_DUT_CONNECT__PMU_EN_Name[code])
    except :
        return ("PMU_EN: Invalid")

dict_PE_DUT_CONNECT__DCL_LOAD_Name = {
    0 : "No Load",
    1 : "Active Load",
    2 : "Resistive Load",
    3 : "Reserved",
    }

def PE_DUT_CONNECT__DCL_LOAD_Name (code) :
    try :
        return ("DCL_LOAD: " + dict_PE_DUT_CONNECT__DCL_LOAD_Name[code])
    except :
        return ("DCL_LOAD: Invalid")

dict_PE_DUT_CONNECT__PMU_CONNECT_Name = {
    0 : "Disconnect",
    1 : "Connect FV/FI",
    2 : "Connect FN/MV",
    }

def PE_DUT_CONNECT__PMU_CONNECT_Name (code) :
    try :
        return ("PMU_CONNECT: " + dict_PE_DUT_CONNECT__PMU_CONNECT_Name[code])
    except :
        return ("PMU_CONNECT: Invalid")

dict_PE_DUT_CONNECT__DCL_CONNECT_Name = {
    0 : "Disconnect",
    1 : "Connect",
    }

def PE_DUT_CONNECT__DCL_CONNECT_Name (code) :
    try :
        return ("DCL_CONNECT: " + dict_PE_DUT_CONNECT__DCL_CONNECT_Name[code])
    except :
        return ("DCL_CONNECT: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -
def decode_PE_DUT_CONNECT(value):
    buffer = ""
    buffer = buffer + PE_DUT_CONNECT__MEASURE_Name((value & SEG1.PD3.PE_DUT_CONNECT_MEASURE) >> SEG1.PD3.PE_DUT_CONNECT_MEASURE_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + PE_DUT_CONNECT__PMU_EN_Name((value & SEG1.PD3.PE_DUT_CONNECT_PMU_EN) >> SEG1.PD3.PE_DUT_CONNECT_PMU_EN_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + PE_DUT_CONNECT__DCL_LOAD_Name((value & SEG1.PD3.PE_DUT_CONNECT_DCL_LOAD) >> SEG1.PD3.PE_DUT_CONNECT_DCL_LOAD_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + PE_DUT_CONNECT__PMU_CONNECT_Name((value & SEG1.PD3.PE_DUT_CONNECT_PMU_CONNECT) >> SEG1.PD3.PE_DUT_CONNECT_PMU_CONNECT_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + PE_DUT_CONNECT__DCL_CONNECT_Name((value & SEG1.PD3.PE_DUT_CONNECT_DCL_CONNECT) >> SEG1.PD3.PE_DUT_CONNECT_DCL_CONNECT_OFFSET)
    return buffer
    
#--------------------------------------------------------------------------------------
def decode_tgstb (reg, mask, ltsa, value) :
    reg.write(SEG1.PD3.TG_CSTB_P, (ltsa & SEG1.PD3.TG_CSTB_P_ADR))
    if (value == 0):
       tg_cstb_timing = ((reg.read(SEG1.PD3.TG_CSTB0) & SEG1.PD3.TG_CSTB0_DAT) >> SEG1.PD3.TG_CSTB0_DAT_OFFSET) * SEG1.PD3.TG_CSTB0_DAT_LSB
    elif (value == 1):
       tg_cstb_timing = ((reg.read(SEG1.PD3.TG_CSTB1) & SEG1.PD3.TG_CSTB1_DAT) >> SEG1.PD3.TG_CSTB1_DAT_OFFSET) * SEG1.PD3.TG_CSTB1_DAT_LSB
    elif (value == 2):
       tg_cstb_timing = ((reg.read(SEG1.PD3.TG_CSTB2) & SEG1.PD3.TG_CSTB2_DAT) >> SEG1.PD3.TG_CSTB2_DAT_OFFSET) * SEG1.PD3.TG_CSTB2_DAT_LSB
    elif (value == 3):
       tg_cstb_timing = ((reg.read(SEG1.PD3.TG_CSTB3) & SEG1.PD3.TG_CSTB3_DAT) >> SEG1.PD3.TG_CSTB3_DAT_OFFSET) * SEG1.PD3.TG_CSTB2_DAT_LSB
         
        
    if (mask == True) :
        return ("M %-d (%-10.5g)" % (value, tg_cstb_timing))
    else :
        return ("%-d (%-10.5g)" % (value, tg_cstb_timing))

#--------------------------------------------------------------------------------------
def decode_timing (value) :
    return ("%-10.5g" % value)

#--------------------------------------------------------------------------------------

def dumpTimeset (slot, start_tch, stop_tch, start_ts, stop_ts, tg_tsp, tg_stb, tg_cstb0, tg_cstb1, tg_cstb2, tg_cstb3, tg_per) :
    global debug, tgtsp, tgstb, tgcstb0, tgcstb1, tgcstb2, tgcstb3, tgper
    resource = start_tch
    while resource <= stop_tch :
        reg = TesterBus.Register()
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        tg_mode_stb = reg.read(SEG1.PD3.TG_MODE_STB) & 0xFFFFFFFF
        psr_mode_stb = reg.read(SEG1.PD3.PSR_MODE_STB) & 0xFFFFFFFF
        pe_dut_connect = reg.read(SEG1.PD3.PE_DUT_CONNECT) & 0xFFFFFFFF
        tg_csr = reg.read(SEG1.PD3.TG_CSR) & 0xFFFFFFFF

        print( "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]"))
        print( "    TG_MODE_STB   : 0x%08x (%s)" % (tg_mode_stb, decode_TG_MODE_STB(tg_mode_stb)))
        print( "    PSR_MODE_STB  : 0x%08x (%s)" % (psr_mode_stb, decode_PSR_MODE_STB(psr_mode_stb)))
        print( "    TG_CSR        : 0x%08x (%s)" % (tg_csr, decode_TG_CSR(tg_csr)))
        print( "    PE_DUT_CONNECT: 0x%08x (%s)" % (pe_dut_connect, decode_PE_DUT_CONNECT(pe_dut_connect)))
        if tg_fmt == 1:
            print()
            dump_TG_FMT_resource(slot, resource)
        print()

        if (tgtsp == 1) :
            print( "Updating TG_TIMESET_P...")
            reg.write(SEG1.PD3.TG_TIMESET_P, SEG1.PD3.TG_TIMESET_P_ADR_WE | (tg_tsp & SEG1.PD3.TG_TIMESET_P_ADR))
        if (tgstb == 1) :
            print( "Updating TG_STB...")
            reg.write(SEG1.PD3.TG_STB, tg_stb)
        if (tgcstb0 == 1) :
            print( "Updating TG_CSTB0...")
            reg.write(SEG1.PD3.TG_CSTB_P, (tg_tsp & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB0, tg_cstb0)
        if (tgcstb1 == 1) :
            print( "Updating TG_CSTB1...")
            reg.write(SEG1.PD3.TG_CSTB_P, (tg_tsp & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB1, tg_cstb1)
        if (tgcstb2 == 1) :
            print( "Updating TG_CSTB2...")
            reg.write(SEG1.PD3.TG_CSTB_P, (tg_tsp & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB2, tg_cstb2)
        if (tgcstb3 == 1) :
            print( "Updating TG_CSTB3...")
            reg.write(SEG1.PD3.TG_CSTB_P, (tg_tsp & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB3, tg_cstb3)
        if (tgper == 1) :
            print( "Updating TG_PERIOD...")
            reg.write(SEG1.PD3.TG_PERIOD_P, (tg_tsp & SEG1.PD3.TG_PERIOD_P_ADR))
            reg.write(SEG1.PD3.TG_PERIOD, tg_per)
        
        
        print()
        print( "    %-8s  %-16s  %-12s  %-12s  %-12s  %-12s  %-12s" % ("--------", "----------------", "--------------", "--------------", "--------------", "--------------", "--------------"))
        print( "    %-8s  %-16s  %-12s  %-12s  %-12s  %-12s  %-12s" % ("  TS# ",     "TG_STB(Value)", "   TG_CSTB0",   "     TG_CSTB1",  "     TG_CSTB2",  "     TG_CSTB3",  "      Period"  ))
        print( "    %-8s  %-16s  %-12s  %-12s  %-12s  %-12s  %-12s" % ("--------", "----------------", "--------------", "--------------", "--------------", "--------------", "--------------"))

        for ltsa in range(start_ts, stop_ts+1) :

            reg.write(SEG1.PD3.TG_TIMESET_P, SEG1.PD3.TG_TIMESET_P_ADR_WE | (ltsa & SEG1.PD3.TG_TIMESET_P_ADR))
            tg_stb = reg.read(SEG1.PD3.TG_STB)
            tg_stb_mask = (tg_stb & SEG1.PD3.TG_STB_MSK) >> SEG1.PD3.TG_STB_MSK_OFFSET
            tg_stb_dat =  (tg_stb & SEG1.PD3.TG_STB_DAT) >> SEG1.PD3.TG_STB_DAT_OFFSET

            reg.write(SEG1.PD3.TG_CSTB_P, (ltsa & SEG1.PD3.TG_CSTB_P_ADR))
            tg_cstb0 = reg.read(SEG1.PD3.TG_CSTB0)
            tg_cstb0_timing = ((tg_cstb0 & SEG1.PD3.TG_CSTB0_DAT) >> SEG1.PD3.TG_CSTB0_DAT_OFFSET) * SEG1.PD3.TG_CSTB0_DAT_LSB

            reg.write(SEG1.PD3.TG_CSTB_P, (ltsa & SEG1.PD3.TG_CSTB_P_ADR))
            tg_cstb1 = reg.read(SEG1.PD3.TG_CSTB1)
            tg_cstb1_timing = ((tg_cstb1 & SEG1.PD3.TG_CSTB1_DAT) >> SEG1.PD3.TG_CSTB1_DAT_OFFSET) * SEG1.PD3.TG_CSTB1_DAT_LSB

            reg.write(SEG1.PD3.TG_CSTB_P, (ltsa & SEG1.PD3.TG_CSTB_P_ADR))
            tg_cstb2 = reg.read(SEG1.PD3.TG_CSTB2)
            tg_cstb2_timing = ((tg_cstb2 & SEG1.PD3.TG_CSTB2_DAT) >> SEG1.PD3.TG_CSTB2_DAT_OFFSET) * SEG1.PD3.TG_CSTB2_DAT_LSB

            reg.write(SEG1.PD3.TG_CSTB_P, (ltsa & SEG1.PD3.TG_CSTB_P_ADR))
            tg_cstb3 = reg.read(SEG1.PD3.TG_CSTB3)
            tg_cstb3_timing = ((tg_cstb3 & SEG1.PD3.TG_CSTB3_DAT) >> SEG1.PD3.TG_CSTB3_DAT_OFFSET) * SEG1.PD3.TG_CSTB3_DAT_LSB

            reg.write(SEG1.PD3.TG_PERIOD_P, ltsa)
            tg_per = reg.read(SEG1.PD3.TG_PERIOD)
            period_timing = (( tg_per & SEG1.PD3.TG_PERIOD_DAT) >> SEG1.PD3.TG_PERIOD_DAT_OFFSET) * SEG1.PD3.TG_PERIOD_DAT_LSB

            print( "     %2d       %-16s   %-12s    %-12s    %-12s    %-12s    %-12s" % (ltsa, decode_tgstb(reg, tg_stb_mask, ltsa, tg_stb_dat), decode_timing(tg_cstb0_timing), decode_timing(tg_cstb1_timing), decode_timing(tg_cstb2_timing), decode_timing(tg_cstb3_timing), decode_timing(period_timing)))

        print()
        resource = resource + 1


    
#--------------------------------------------------------------------------------------

dict_TG_FMT__EXP_Name = {
    0 : " Expect Mid-Z",  ## "Mid level, Fail if (CMPLO | CMPHI)"
    1 : " Expect Low-L",  ## "Low, Fail if CMPLO is not True"
    2 : " Expect High-H", ## "High, Fail if CMPHI is not True" 
    3 : " Expect Valid"   ## "Valid, Fail if (CMPLO is False and CMPHI is True)"
    }

def TG_FMT__EXP_Name (code) :
    try :
        return ("EXP: " + dict_TG_FMT__EXP_Name[code])
    except :
        return ("EXP: Invalid")

def decode_TG_FMT(code) :
    buffer = ""
    buffer = buffer + TG_FMT__EXP_Name((code & SEG1.PD3.TG_FMT_EXP) >> SEG1.PD3.TG_FMT_EXP_OFFSET)
    if ((code & SEG1.PD3.TG_FMT_MSK) >> SEG1.PD3.TG_FMT_MSK_OFFSET) :
        buffer = buffer + ", MASK: Fails Masked"
    return buffer

def dump_TG_FMT_resource(slot, resource) :
        reg = TesterBus.Register()
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        print( "    TG_FMT: Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.PD3.TG_FMT_P, 0)
        for ii in range(4) :
            tg_fmt_value = reg.read(SEG1.PD3.TG_FMT)
            print( "   %2d : 0x%08x (%s)" % (ii, tg_fmt_value, decode_TG_FMT(tg_fmt_value)))

def dump_TG_FMT (slot, start_tch, stop_tch) :
    resource = start_tch
    while resource <= stop_tch :
        dump_TG_FMT_resource(slot, resource)
        resource = resource + 1
        print()
    
#--------------------------------------------------------------------------------------

################################################
# MAIN:
def main():
    global debug
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()): # help information
        print( usage)
        sys.exit()
    
    import CAP
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    #phex = TesterBus.CAP.phex
    simMode = TesterBus.isSimMode()
    
    if (debug == 1):
        # See who we are connected to.
        print( TesterBus.tbus.getS("CAP.RootNavigator.Display"))
        print()
    
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    instr = rsrc.getInstrument()
    if (debug == 1):
        # Display instrument information
        print( "=======================================================")
        print( instr.display())
        print( "=======================================================")
        # Display available buses on the instrument
        print( "RegBus's=",instr.listRegisterBuss())
        print( "=======================================================")
        print()
    reg = TesterBus.Register()
    
    # --------------------------------------------------
    
    #print
    #print "Command: DumpTSets -slot=%d -st_tch=%d -sp_tch=%d -st_ts=%d -sp_ts=%d -tg_fmt=%d -tg_tsp=%d -tg_stb=0x%08x -tg_cstb0=0x%08x -tg_cstb1=0x%08x -tg_cstb2=0x%08x -tg_cstb3=0x%08x" % (slot, start_tch, stop_tch, start_ts, stop_ts, tg_fmt, tg_tsp, tg_stb, tg_cstb0, tg_cstb1, tg_cstb2, tg_cstb3 )
    print()
    
    tbus = CAP.CapArea("TesterBus")
    master_clock = tbus.getD("MasterClock");
    if (master_clock < 0) :
        print( "master_clock read back is -ve:%10.10g, assuming it to 50MHz" % (master_clock))
        master_clock = 50e6
    print( "MasterClock=%10.10g" % (master_clock))
    print()
    
    dumpTimeset(slot, start_tch, stop_tch, start_ts, stop_ts, tg_tsp, tg_stb, tg_cstb0, tg_cstb1, tg_cstb2, tg_cstb3, tg_per)
    
    sys.exit()
    
    #--------------------------------------------------------------------------------------

if __name__ == '__main__':
    main()
