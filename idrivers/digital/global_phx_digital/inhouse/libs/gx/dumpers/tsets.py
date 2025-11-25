#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
sys.path.append(os.path.abspath(os.path.dirname(__file__)+ '/../../..'))

from PHX_GX1 import *
from InstrGeneric import TesterBus
#
from libs.generic.pins import *
from libs.generic.params import Params
from libs.generic.registry import registry

#--------------------------------------------------------------------------------------

slot = 9
start_tch = 0
stop_tch = 7
start_ts = 0
stop_ts = 9
tg_fmt = 0
pat_sel = 0
tgcal = 0
debug = 0
pg    = None
tg_5nS_dat_lsb = 5e-9 * 1
tg_9_765625pS_dat_lsb = tg_5nS_dat_lsb / 512
tg_1pS_dat_lsb = tg_5nS_dat_lsb / 5000

usage = """%s:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -st_tch=n   : TCH start (0..191), default = 0
    -sp_tch=n   : TCH stop  (0..191), default = 7
    -st_ts=n    : TimeSet start (0..63), default = 0
    -sp_ts=n    : TimeSet stop  (0..63), default = 9
    -pat_sel    : Pattern Select display, default = 0 (not to display)
    -tgfmt      : FMT Map display (per resource), default = 0 (not to display)
    -tg_fmt     : Same as tgfmt option
    -cal        : To display TGCAL table for the timing markers (same as -tgcal)
    -tgcal      : To display TGCAL table for the timing markers
    -debug      : To print additional debug information
"""% os.path.basename(__file__)

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot, start_tch, stop_tch, start_ts, stop_ts, pat_sel, tg_fmt, tgcal, debug, pg
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if   cmd == "-tgcal": tgcal = 1
            elif cmd == "-cal": tgcal = 1
            elif cmd == "-pat_sel": pat_sel = 1
            elif cmd == "-tgfmt": tg_fmt = 1
            elif cmd == "-tg_fmt": tg_fmt = 1
            elif cmd == "-debug": debug = 1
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
        elif (cmd == "-st_ts"):
            start_ts = int(asplit[1])     # st_ts is always decimal (Base10)
            if ((start_ts < 0) or (start_ts >= 64)) :
                err = 1
        elif (cmd == "-sp_ts"):
            stop_ts = int(asplit[1])      # sp_ts is always decimal (Base10)
            if ((stop_ts < 0) or (stop_ts >= 64)) :
                err = 1
        elif (cmd == "-pat_sel"):
            pat_sel = int(asplit[1])      # pat_sel is always decimal (Base10)
            if ((pat_sel < 0) or (pat_sel > 1)) :
                err = 1
        elif (cmd == "-tgfmt"):
            tg_fmt = int(asplit[1])       # tgfmt is always decimal (Base10)
            if ((tg_fmt < 0) or (tg_fmt > 1)) :
                err = 1
        elif (cmd == "-tg_fmt"):
            tg_fmt = int(asplit[1])       # tg_fmt is always decimal (Base10)
            if ((tg_fmt < 0) or (tg_fmt > 1)) :
                err = 1
        elif (cmd == "-pg"):			  # pin group	
            pg = asplit[1]  
                        
        elif (cmd == "-debug"):
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if ((debug < 0) or (debug > 1)) :
                err = 1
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
    buffer = "("
    if (value & SEG1.STG.TG_CSR_SAW_ERR):
        buffer = buffer + "SawError, "
    if (value & SEG1.STG.TG_CSR_SERR):
        buffer = buffer + "StbRetriggerErr, "
    if (value & SEG1.STG.TG_CSR_IERR):
        buffer = buffer + "IOERetriggerErr, "
    if (value & SEG1.STG.TG_CSR_DERR):
        buffer = buffer + "DrvRetriggerErr, "
    if (value & SEG1.STG.TG_CSR_INH_TGERR):
        buffer = buffer + "InhibitTrigger, "
    if (value & SEG1.STG.TG_CSR_PFM_RESET):
        buffer = buffer + "PinFailMask, "
    buffer = buffer + ")"
    return buffer
    
#--------------------------------------------------------------------------------------

dict_TG_MODE_DRV__LJCDIV_Name = {
    0 : "Div 1",
    1 : "Div 2",
    2 : "Div 4",
    3 : "Div 8",
    4 : "Div 16",
    5 : "Div 32",
    6 : "Div 64",
    7 : "Reserved"
    }

def TG_MODE_DRV__LJCDIV_Name (code) :
    try :
        return ("LJCDIV: " + dict_TG_MODE_DRV__LJCDIV_Name[code])
    except :
        return ("LJCDIV: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_DRV__DRIVER_MODE_Name = {
    0 : "Normal",
    1 : "LJC Mode",
    2 : "IO",
    3 : "Strobe",
    }

def TG_MODE_DRV__DRIVER_MODE_Name (code) :
    try :
        return ("DRIVER_MODE: " + dict_TG_MODE_DRV__DRIVER_MODE_Name[code])
    except :
        return ("DRIVER_MODE: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_DRV__CLKMODE_Name = {
    0 : "Normal",
    1 : "Clock"
    }

def TG_MODE_DRV__CLKMODE_Name (code) :
    try :
        return ("CLKMODE: " + dict_TG_MODE_DRV__CLKMODE_Name[code])
    except :
        return ("CLKMODE: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_DRV__VTT_Name = {
    0 : "HiZ",
    1 : "VTT 50 Ohms",
    2 : "VTT RLOAD",
    3 : "Invalid"
    }

def TG_MODE_DRV__TERM_Name (term_rload_code, term_vtt_code) :
    if (term_rload_code == 0) :
        try :
            return ("TERM: " + dict_TG_MODE_DRV__VTT_Name[term_vtt_code])
        except :
            return ("TERM: Invalid")
    else :
        return "TERM: RLoad"

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

def decode_TG_MODE_DRV (value) :
    buffer = ""
    buffer = buffer + TG_MODE_DRV__LJCDIV_Name((value & SEG1.STG.TG_MODE_DRV_LJCDIV) >> SEG1.STG.TG_MODE_DRV_LJCDIV_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_DRV__DRIVER_MODE_Name((value & SEG1.STG.TG_MODE_DRV_DRIVER_MODE) >> SEG1.STG.TG_MODE_DRV_DRIVER_MODE_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_DRV__CLKMODE_Name((value & SEG1.STG.TG_MODE_DRV_CLKMODE) >> SEG1.STG.TG_MODE_DRV_CLKMODE_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_DRV__TERM_Name((value & SEG1.STG.TG_MODE_DRV_TERM_RLOAD) >> SEG1.STG.TG_MODE_DRV_TERM_RLOAD_OFFSET, (value & SEG1.STG.TG_MODE_DRV_TERM_VTT) >> SEG1.STG.TG_MODE_DRV_TERM_VTT_OFFSET)
    return buffer
    
#--------------------------------------------------------------------------------------

dict_TG_MODE_STB__FRCPTR_Name = {
    0 : "Normal",
    1 : "Normal",
    2 : "Force A",
    3 : "Force B"
    }

def TG_MODE_STB__FRCPTR_Name (code) :
    try :
        return ("FRCPTR: " + dict_TG_MODE_STB__FRCPTR_Name[code])
    except :
        return ("FRCPTR: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_STB__STBx_Name = {
    0 : "None",
    1 : "DDS for strobe"
    }

def TG_MODE_STB__STBx_Name (code) :
    try :
        return (dict_TG_MODE_STB__STBx_Name[code])
    except :
        return ("Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_STB__LOW_SEL_Name = {
    0 : "Normal",
    1 : "IO for CL"
    }

def TG_MODE_STB__LOW_SEL_Name (code) :
    try :
        return ("LOW_SEL: " + dict_TG_MODE_STB__LOW_SEL_Name[code])
    except :
        return ("LOW_SEL: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_STB__HIGH_SEL_Name = {
    0 : "Normal",
    1 : "DRIVE for CH"
    }

def TG_MODE_STB__HIGH_SEL_Name (code) :
    try :
        return ("HIGH_SEL: " + dict_TG_MODE_STB__HIGH_SEL_Name[code])
    except :
        return ("HIGH_SEL: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_STB__PRE_Name = {
    0 : "Normal",
    1 : "Div 2",
    2 : "Div 4",
    3 : "Div 8"
    }

def TG_MODE_STB__PRE_Name (code) :
    try :
        return ("PRE: " + dict_TG_MODE_STB__PRE_Name[code])
    except :
        return ("PRE: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_MODE_STB__STB_Name = {
    0 : "Normal",
    1 : "WFCapure",
    2 : "TSU sample mode",
    3 : "Fail Mask"
    }

def TG_MODE_STB__STB_Name (code) :
    try :
        return ("STB: " + dict_TG_MODE_STB__STB_Name[code])
    except :
        return ("STB: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

def decode_TG_MODE_STB (value) :
    buffer = ""
    buffer = buffer + TG_MODE_STB__FRCPTR_Name((value & SEG1.STG.TG_MODE_STB_FRCPTR) >> SEG1.STG.TG_MODE_STB_FRCPTR_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + "STBL: " + TG_MODE_STB__STBx_Name((value & SEG1.STG.TG_MODE_STB_DDS_STBL) >> SEG1.STG.TG_MODE_STB_DDS_STBL_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + "STBH: " + TG_MODE_STB__STBx_Name((value & SEG1.STG.TG_MODE_STB_DDS_STBH) >> SEG1.STG.TG_MODE_STB_DDS_STBH_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_STB__LOW_SEL_Name((value & SEG1.STG.TG_MODE_STB_LOW_SEL) >> SEG1.STG.TG_MODE_STB_LOW_SEL_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_STB__HIGH_SEL_Name((value & SEG1.STG.TG_MODE_STB_HIGH_SEL) >> SEG1.STG.TG_MODE_STB_HIGH_SEL_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_STB__PRE_Name((value & SEG1.STG.TG_MODE_STB_PRE) >> SEG1.STG.TG_MODE_STB_PRE_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_MODE_STB__STB_Name((value & SEG1.STG.TG_MODE_STB_STB) >> SEG1.STG.TG_MODE_STB_STB_OFFSET)
    return buffer

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

def decode_PSR_MODE_STB(psr_mode_stb):
    buffer = ""
    wfcap = (psr_mode_stb & SEG1.STG.PSR_MODE_STB_WFCAP) >> SEG1.STG.PSR_MODE_STB_WFCAP_OFFSET
    buffer += "WFCAP: " + str(wfcap)
    sync = (psr_mode_stb & SEG1.STG.PSR_MODE_STB_SYNC) >> SEG1.STG.PSR_MODE_STB_SYNC_OFFSET
    buffer += ", SYNC: " + str(sync)
    tsu = (psr_mode_stb & SEG1.STG.PSR_MODE_STB_TSU) >> SEG1.STG.PSR_MODE_STB_TSU_OFFSET
    buffer += ", TSU: " + str(tsu)
    mask = (psr_mode_stb & SEG1.STG.PSR_MODE_STB_MASK) >> SEG1.STG.PSR_MODE_STB_MASK_OFFSET
    buffer += ", MASK: " + str(mask)
    return buffer

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TGFMT__FIOE_Name = {
    0 : "Pattern",
    1 : "Pattern",
    2 : "Force Driver Off",
    3 : "Force Driver On"
    }

def TGFMT__FIOE_Name (code) :
    try :
        return ("FIOE: " + dict_TGFMT__FIOE_Name[code])
    except :
        return ("FIOE: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TGFMT__FDAT_Name = {
    0 : "Pattern",
    1 : "Pattern",
    2 : "Force Data 0",
    3 : "Force Data 1"
    }

def TGFMT__FDAT_Name (code) :
    try :
        return ("FDAT: " + dict_TGFMT__FDAT_Name[code])
    except :
        return ("FDAT: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

def decode_TGFMT (value) :
    buffer = ""

    buffer = buffer + TGFMT__FIOE_Name((value & SEG1.PE.TGFMT_FIOE) >> SEG1.PE.TGFMT_FIOE_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TGFMT__FDAT_Name((value & SEG1.PE.TGFMT_FDAT) >> SEG1.PE.TGFMT_FDAT_OFFSET)
    if ((value & SEG1.PE.TGFMT_HOLD) >> SEG1.PE.TGFMT_CH_OFFSET):
        buffer = buffer + ", HOLD=True"
    else:
        buffer = buffer + ", HOLD=Pattern"
    if ((value & SEG1.PE.TGFMT_CH) >> SEG1.PE.TGFMT_CH_OFFSET):
        buffer = buffer + ", CH=1"
    else:
        buffer = buffer + ", CH=0"
    if ((value & SEG1.PE.TGFMT_CL) >> SEG1.PE.TGFMT_CL_OFFSET):
        buffer = buffer + ", CL=1"
    else:
        buffer = buffer + ", CL=0"
    if ((value & SEG1.PE.TGFMT_I) >> SEG1.PE.TGFMT_I_OFFSET):
        buffer = buffer + ", I=1"
    else:
        buffer = buffer + ", I=0"
    if ((value & SEG1.PE.TGFMT_D) >> SEG1.PE.TGFMT_D_OFFSET):
        buffer = buffer + ", D=1"
    else:
        buffer = buffer + ", D=0"
    return buffer
    
#--------------------------------------------------------------------------------------

def decode_timing (mask, value) :
    if (mask == True) :
        return "Mask"
    else :
        return ("%10.5g" % value)

#--------------------------------------------------------------------------------------

def dumpTimeset (pins, start_ts, stop_ts) :
    global debug, tg_5nS_dat_lsb, tg_9_765625pS_dat_lsb, tg_1pS_dat_lsb
    
    for pin in pins:
        slot  =  pin.slot
        resource = pin.resource
        reg = TesterBus.Register()
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        tg_csr = reg.read(SEG1.STG.TG_CSR) & 0xFFFFFFFF
        tg_mode_drv = reg.read(SEG1.STG.TG_MODE_DRV) & 0xFFFFFFFF
        tg_mode_stb = reg.read(SEG1.STG.TG_MODE_STB) & 0xFFFFFFFF
        psr_mode_stb = reg.read(SEG1.STG.PSR_MODE_STB) & 0xFFFFFFFF
        tgfmt_value = reg.read(SEG1.PE.TGFMT) & 0xFFFFFFFF
        tg_pefmt_value = reg.read(SEG1.STG.TG_PEFMT) & 0xFFFFFFFF

        print("Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]"))
        print("    TG_CSR      : 0x%08x (%s)" % (tg_csr, decode_TG_CSR(tg_csr)))
        print("    TG_MODE_DRV : 0x%08x (%s)" % (tg_mode_drv, decode_TG_MODE_DRV(tg_mode_drv)))
        print("    TG_MODE_STB : 0x%08x (%s)" % (tg_mode_stb, decode_TG_MODE_STB(tg_mode_stb)))
        print("    PSR_MODE_STB: 0x%08x (%s)" % (psr_mode_stb, decode_PSR_MODE_STB(psr_mode_stb)))
        print("    TGFMT       : 0x%08x (%s)" % (tgfmt_value, decode_TGFMT(tgfmt_value)))
        print("    TG_PEFMT    : 0x%08x (%s)" % (tg_pefmt_value, decode_TGFMT(tg_pefmt_value)))
        if tg_fmt == 1:
            print()
            dump_TG_FMT_resource(slot, resource)
        print()
        print("    %8s  %12s  %12s  %12s  %12s" % ("--------", "------------", "------------", "------------", "------------"))
        print("    %8s  %12s  %12s  %12s  %12s" % ("TS#     ",        "Drive",     "IOEnable",       "Strobe",       "Period"))
        print("    %8s  %12s  %12s  %12s  %12s" % ("--------", "------------", "------------", "------------", "------------"))

        for ltsa in range(start_ts, stop_ts+1) :

            reg.write(SEG1.STG.TG_TIMESET_P, SEG1.STG.TG_TIMESET_P_ADR_WE | (ltsa & SEG1.STG.TG_TIMESET_P_ADR))
            tg_drv = reg.read(SEG1.STG.TG_DRV)
            tg_drv_mask = (tg_drv & SEG1.STG.TG_DRV_MSK) >> SEG1.STG.TG_DRV_MSK_OFFSET
            tg_drv_timing = ((tg_drv & SEG1.STG.TG_DRV_DAT) >> SEG1.STG.TG_DRV_DAT_OFFSET) * tg_9_765625pS_dat_lsb

            reg.write(SEG1.STG.TG_TIMESET_P, SEG1.STG.TG_TIMESET_P_ADR_WE | (ltsa & SEG1.STG.TG_TIMESET_P_ADR))
            tg_ioe = reg.read(SEG1.STG.TG_IOE)
            tg_ioe_mask = (tg_ioe & SEG1.STG.TG_IOE_MSK) >> SEG1.STG.TG_IOE_MSK_OFFSET
            tg_ioe_timing = ((tg_ioe & SEG1.STG.TG_IOE_DAT) >> SEG1.STG.TG_IOE_DAT_OFFSET) * tg_9_765625pS_dat_lsb

            reg.write(SEG1.STG.TG_TIMESET_P, SEG1.STG.TG_TIMESET_P_ADR_WE | (ltsa & SEG1.STG.TG_TIMESET_P_ADR))
            tg_stb = reg.read(SEG1.STG.TG_STB)
            tg_stb_mask = (tg_stb & SEG1.STG.TG_STB_MSK) >> SEG1.STG.TG_STB_MSK_OFFSET
            tg_stb_timing = ((tg_stb & SEG1.STG.TG_STB_DAT) >> SEG1.STG.TG_STB_DAT_OFFSET) * tg_9_765625pS_dat_lsb

            reg.write(SEG1.STG.TG_PERIOD_P, ltsa)
            period_timing = ((reg.read(SEG1.STG.TG_PERIOD) & SEG1.STG.TG_PERIOD_DAT) >> SEG1.STG.TG_PERIOD_DAT_OFFSET) * tg_9_765625pS_dat_lsb

            print("     %3d      %12s  %12s  %12s  %12s" % (ltsa, decode_timing(tg_drv_mask, tg_drv_timing), decode_timing(tg_ioe_mask, tg_ioe_timing), decode_timing(tg_stb_mask, tg_stb_timing), decode_timing(False, period_timing)))
            if (debug == 1):
                print(">>   %3d      %12s  %12s  %12s  %12s" % (ltsa, decode_timing(False, tg_drv_timing), decode_timing(False, tg_ioe_timing), decode_timing(False, tg_stb_timing), decode_timing(False, period_timing)))
        print()
    
#--------------------------------------------------------------------------------------

def dumpTGCALData (pins) :
    global debug, tg_5nS_dat_lsb, tg_9_765625pS_dat_lsb, tg_1pS_dat_lsb
    pin = pins[0]
    start_tch = pin.resource
    slot = pin.slot
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(start_tch)+"]"))
    pat_start_inst_t0_dat = reg.read(SEG1.STG.PAT_START_INST_T0) & SEG1.STG.PAT_START_INST_T0_DAT
    pat_start_inst_t0_slt = (reg.read(SEG1.STG.PAT_START_INST_T0) & SEG1.STG.PAT_START_INST_T0_SLT) >> SEG1.STG.PAT_START_INST_T0_SLT_OFFSET
    
    nameLen = max(pins.nameLen, 5)
    
    print("PAT_START_INST_T0_DAT: %s (0x%04x)" % (decode_timing(False, pat_start_inst_t0_dat * tg_5nS_dat_lsb), pat_start_inst_t0_dat))
    print("PAT_START_INST_T0_SLT: %s (0x%04x)" % (decode_timing(False, pat_start_inst_t0_slt * tg_5nS_dat_lsb), pat_start_inst_t0_slt))
    print()

    print("%*s %16s %16s %16s [ %18s %18s %18s %18s %18s %18s %18s %18s %18s %18s ]" % (nameLen, "-----", "----------------", "----------------", "----------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------"))
    print("%*s %16s %16s %16s [ %18s %18s %18s %18s %18s %18s %18s %18s %18s %18s ]" % (nameLen,   "Pin",    "TG_DRV_DAT_T0",       "TG_IOEN_TO",     "TG_STROBE_T0",         "TGCAL_DAT0",         "TGCAL_DAT1",         "TGCAL_IOE0",         "TGCAL_IOD0",         "TGCAL_IOE1",         "TGCAL_IOD1",        "TGCAL_STB0A",        "TGCAL_STG0B",        "TGCAL_STB1A",        "TGCAL_STB1B"))
    print("%*s %16s %16s %16s [ %18s %18s %18s %18s %18s %18s %18s %18s %18s %18s ]" % (nameLen, "-----", "----------------", "----------------", "----------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------", "------------------"))
    
    for pin in pins:
        resource = pin.resource
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
##        print "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]")

        tg_drvdat_t0 = reg.read(SEG1.STG.TG_DRVDAT_T0)  & SEG1.STG.TG_DRVDAT_T0_DAT
        tg_ioen_t0   = reg.read(SEG1.STG.TG_IOEN_T0)    & SEG1.STG.TG_IOEN_T0_DAT
        tg_strobe_t0 = reg.read(SEG1.STG.TG_STROBE_T0)  & SEG1.STG.TG_STROBE_T0_DAT
        tgcal_dat0   = reg.read(SEG1.PE.TGCAL_DAT0)     & SEG1.PE.TGCAL_DAT0_DAT
        tgcal_dat1   = reg.read(SEG1.PE.TGCAL_DAT1)     & SEG1.PE.TGCAL_DAT1_DAT
        tgcal_ioe0   = reg.read(SEG1.PE.TGCAL_IOE0)     & SEG1.PE.TGCAL_IOE0_DAT
        tgcal_iod0   = reg.read(SEG1.PE.TGCAL_IOD0)     & SEG1.PE.TGCAL_IOD0_DAT
        tgcal_ioe1   = reg.read(SEG1.PE.TGCAL_IOE1)     & SEG1.PE.TGCAL_IOE1_DAT
        tgcal_iod1   = reg.read(SEG1.PE.TGCAL_IOD1)     & SEG1.PE.TGCAL_IOD1_DAT
        tgcal_stb0a  = reg.read(SEG1.PE.TGCAL_STB0A)    & SEG1.PE.TGCAL_STB0A_DAT
        tgcal_stb0b  = reg.read(SEG1.PE.TGCAL_STB0B)    & SEG1.PE.TGCAL_STB0B_DAT
        tgcal_stb1a  = reg.read(SEG1.PE.TGCAL_STB1A)    & SEG1.PE.TGCAL_STB1A_DAT
        tgcal_stb1b  = reg.read(SEG1.PE.TGCAL_STB1B)    & SEG1.PE.TGCAL_STB1B_DAT
        print("%*s %7s (0x%1x) %7s (0x%1x) %7s (0x%1x) [ %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) ]" % (nameLen, pin.name, decode_timing(False, tg_drvdat_t0 * tg_5nS_dat_lsb), tg_drvdat_t0, decode_timing(False, tg_ioen_t0 * tg_5nS_dat_lsb), tg_ioen_t0, decode_timing(False, tg_strobe_t0 * tg_5nS_dat_lsb), tg_strobe_t0, decode_timing(False, tgcal_dat0 * tg_9_765625pS_dat_lsb), tgcal_dat0, decode_timing(False, tgcal_dat1 * tg_9_765625pS_dat_lsb), tgcal_dat1, decode_timing(False, tgcal_ioe0 * tg_9_765625pS_dat_lsb), tgcal_ioe0, decode_timing(False, tgcal_iod0 * tg_9_765625pS_dat_lsb), tgcal_iod0, decode_timing(False, tgcal_ioe1 * tg_9_765625pS_dat_lsb), tgcal_ioe1, decode_timing(False, tgcal_iod1 * tg_9_765625pS_dat_lsb), tgcal_iod1, decode_timing(False, tgcal_stb0a * tg_9_765625pS_dat_lsb), tgcal_stb0a, decode_timing(False, tgcal_stb0b * tg_9_765625pS_dat_lsb), tgcal_stb0b, decode_timing(False, tgcal_stb1a * tg_9_765625pS_dat_lsb), tgcal_stb1a, decode_timing(False, tgcal_stb1b * tg_9_765625pS_dat_lsb), tgcal_stb1b))
        
        reg.write(SEG1.PE.VERN_SPAN_P, 0)
        vern_span_buffer = reg.dmaRead(SEG1.PE.VERN_SPAN, 8)
        vern_span_drvh   = vern_span_buffer[0]
        vern_span_drvl   = vern_span_buffer[1]
        vern_span_ioeh   = vern_span_buffer[2]
        vern_span_ioel   = vern_span_buffer[3]
        vern_span_stb1a  = vern_span_buffer[4]
        vern_span_stb1b  = vern_span_buffer[5]
        vern_span_stb0a  = vern_span_buffer[6]
        vern_span_stb0b  = vern_span_buffer[7]
        print("                                           %s [ %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) ]" % ("    VERN_SPAN", decode_timing((vern_span_drvl & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_drvl * tg_1pS_dat_lsb), vern_span_drvl, decode_timing((vern_span_drvh & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_drvh * tg_1pS_dat_lsb), vern_span_drvh, decode_timing((vern_span_ioel & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_ioel * tg_1pS_dat_lsb), vern_span_ioel, decode_timing((vern_span_ioel & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_ioel * tg_1pS_dat_lsb), vern_span_ioel, decode_timing((vern_span_ioeh & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_ioeh * tg_1pS_dat_lsb), vern_span_ioeh, decode_timing((vern_span_ioeh & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_ioeh * tg_1pS_dat_lsb), vern_span_ioeh, decode_timing((vern_span_stb0a & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_stb0a * tg_1pS_dat_lsb), vern_span_stb0a, decode_timing((vern_span_stb0b & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_stb0b * tg_1pS_dat_lsb), vern_span_stb0b, decode_timing((vern_span_stb1a & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_stb1a * tg_1pS_dat_lsb), vern_span_stb1a, decode_timing((vern_span_stb1b & SEG1.PE.VERN_SPAN_BYP) != 0, vern_span_stb1b * tg_1pS_dat_lsb), vern_span_stb1b))
        
        reg.write(SEG1.PE.VERN_FIX_SPAN_P, 0)
        vern_fix_span_buffer = reg.dmaRead(SEG1.PE.VERN_FIX_SPAN, 8)
        vern_fix_span_drvh   = vern_fix_span_buffer[0]
        vern_fix_span_drvl   = vern_fix_span_buffer[1]
        vern_fix_span_ioeh   = vern_fix_span_buffer[2]
        vern_fix_span_ioel   = vern_fix_span_buffer[3]
        vern_fix_span_stb1a  = vern_fix_span_buffer[4]
        vern_fix_span_stb1b  = vern_fix_span_buffer[5]
        vern_fix_span_stb0a  = vern_fix_span_buffer[6]
        vern_fix_span_stb0b  = vern_fix_span_buffer[7]
        print("                                           %s [ %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) %5s (0x%03x) ]" % ("VERN_FIX_SPAN", decode_timing(False, vern_fix_span_drvl * tg_1pS_dat_lsb), vern_fix_span_drvl, decode_timing(False, vern_fix_span_drvh * tg_1pS_dat_lsb), vern_fix_span_drvh, decode_timing(False, vern_fix_span_ioel * tg_1pS_dat_lsb), vern_fix_span_ioel, decode_timing(False, vern_fix_span_ioel * tg_1pS_dat_lsb), vern_fix_span_ioel, decode_timing(False, vern_fix_span_ioeh * tg_1pS_dat_lsb), vern_fix_span_ioeh, decode_timing(False, vern_fix_span_ioeh * tg_1pS_dat_lsb), vern_fix_span_ioeh, decode_timing(False, vern_fix_span_stb0a * tg_1pS_dat_lsb), vern_fix_span_stb0a, decode_timing(False, vern_fix_span_stb0b * tg_1pS_dat_lsb), vern_fix_span_stb0b, decode_timing(False, vern_fix_span_stb1a * tg_1pS_dat_lsb), vern_fix_span_stb1a, decode_timing(False, vern_fix_span_stb1b * tg_1pS_dat_lsb), vern_fix_span_stb1b))
        print()
        resource = resource + 1
    print()

#----------------------------------------------------------------------------------------

def dumpPatSelect(pins) :

    for pin in pins:
        slot = pin.slot
        resource = pin.resource
#        reg = RegFile(slot = slot, seg = pin.seg, pin = pin.channel)
        reg = TesterBus.Register()
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))

        print("Pin %s, Resource : %d (%s)" % (pin.name, resource, "Slot" + str(slot) + "[" + str(resource) + "]"))

        reg.write(SEG1.STG.PAT_SEL_P, (0 & SEG1.STG.PAT_SEL_P_ADR))
        patsel_data_buffer = reg.dmaRead(SEG1.STG.PAT_SEL, 32)
        for loc in range(32) :
            # reg.write(SEG1.STG.PAT_SEL_P, (loc & SEG1.STG.PAT_SEL_P_ADR))
            # patsel_data = reg.read(SEG1.STG.PAT_SEL)
            patsel_data = patsel_data_buffer[loc]
            patsel_data_0 = (patsel_data >>  0) & 0xF
            patsel_data_1 = (patsel_data >>  4) & 0xF
            patsel_data_2 = (patsel_data >>  8) & 0xF
            patsel_data_3 = (patsel_data >> 12) & 0xF
            patsel_data_4 = (patsel_data >> 16) & 0xF
            patsel_data_5 = (patsel_data >> 20) & 0xF
            patsel_data_6 = (patsel_data >> 24) & 0xF
            patsel_data_7 = (patsel_data >> 28) & 0xF
            print("    [PS=%3d..%3d] = [ %d %d %d %d %d %d %d %d ], PAT_SEL[PAT_SEL_P=%2d] = 0x%08x" % (loc*8, loc*8+7, patsel_data_0, patsel_data_1, patsel_data_2, patsel_data_3, patsel_data_4, patsel_data_5, patsel_data_6, patsel_data_7, loc, patsel_data & 0xffffffff))

        print()

#--------------------------------------------------------------------------------------

dict_TG_FMT__IOEN_Name = {
    0 : " Off", ## "Off, enable 0, set previous state to 0",
    1 : "  On", ## "On, enable 1, set previous state to 1",
    2 : "Prev"  ## "enable is previous state"
    }

def TG_FMT__IOEN_Name (code) :
    try :
        return ("IOEN: " + dict_TG_FMT__IOEN_Name[code])
    except :
        return ("IOEN: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_FMT__DAT_Name = {
    0 : "   0", ## "data 0, set previous state to 0",
    1 : "   1", ## "data 1, set previous state to 1",
    2 : "Prev"  ## "data is previous state"
    }

def TG_FMT__DAT_Name (code) :
    try :
        return ("DAT: " + dict_TG_FMT__DAT_Name[code])
    except :
        return ("DAT: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_FMT__EXP_Name = {
    0 : "  Low-L", ## "Low, Fail if CMPLO false",
    1 : " High-H", ## "High, Fail if CMPHI false",
    2 : "  Mid-Z", ## "Mid level, Fail if (CMPLO | CMPHI)",
    3 : "Valid-V"  ## "Valid level, Fail if NOT(CMPLO | CMPHI)"
    }

def TG_FMT__EXP_Name (code) :
    try :
        return ("EXP: " + dict_TG_FMT__EXP_Name[code])
    except :
        return ("EXP: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

def decode_TG_FMT(code) :
    buffer = ""
    buffer = buffer + TG_FMT__IOEN_Name((code & SEG1.STG.TG_FMT_IOEN) >> SEG1.STG.TG_FMT_IOEN_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_FMT__DAT_Name((code & SEG1.STG.TG_FMT_DAT) >> SEG1.STG.TG_FMT_DAT_OFFSET)
    buffer = buffer + ", "
    buffer = buffer + TG_FMT__EXP_Name((code & SEG1.STG.TG_FMT_EXP) >> SEG1.STG.TG_FMT_EXP_OFFSET)
    if ((code & SEG1.STG.TG_FMT_MSK) >> SEG1.STG.TG_FMT_MSK_OFFSET) :
        buffer = buffer + ", MASK: Mask Fail"
    return buffer

#--------------------------------------------------------------------------------------

def dump_TG_FMT_resource(slot, resource) :
        reg = TesterBus.Register()
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        print("Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.STG.TG_FMT_P, 0)
        for ii in range(8) :
            tg_fmt_value = reg.read(SEG1.STG.TG_FMT)
            print("%2d : 0x%08x (%s)" % (ii, tg_fmt_value, decode_TG_FMT(tg_fmt_value)))

def dump_TG_FMT (slot, start_tch, stop_tch) :
    resource = start_tch
    while resource <= stop_tch :
        dump_TG_FMT_resource(slot, resource)
        resource = resource + 1
        print()
    
################################################################################
#
def dump(params):
    defaults = Params()
    defaults.update('addr', 0)
    defaults.update('num', 8)
    defaults.update(params)

    if params.args[1] == 'tsets':
        start_ts = defaults('addr')
        stop_ts = start_ts + defaults('num')

        dumpTimeset(params.pins, start_ts, stop_ts)
    elif params.args[1] == 'tgcal':
        dumpTGCALData(params.pins)
    elif params.args[1] == 'patsel':
        dumpPatSelect(params.pins)

################################################################################
#
def __init__():
    registry['dumpers']['tsets'] = dump, 'Displays TG_CSR,TG_MODE_DRV,TG_MODE_STB,PSR_MODE_STB,TGFMT, and TG_PEFMT rgisters, TGCAL table, and Pattern select'
    registry['dumpers']['tgcal'] = dump, 'Displays TGCAL table for the timing markers'
    registry['dumpers']['patsel'] = dump, 'Displays pattern select'

    registry['help']['dumpers']['tsets'] = """
        Name          |  Function
        --------------+-------------------------------------
        TG_CSR        | Tgen Control and Status
        TG_MODE_DRV   | Tgen Driver Mode of Opertation
        TG_MODE_STB   | Tgen Strobe Mode of Opertation
        PSR_MODE_STB  |
        TGFMT         | 
        TG_PEFMT      | Drive and IO formatter control and configuration. This register is a shadow of the TGFMT register.
        
        Options:
            --radix  = 2..16. Displays raw data using specified radix.
    """
    
__init__()    

################################################################################
# MAIN:
def main():
    global debug, tg_5nS_dat_lsb, tg_9_765625pS_dat_lsb, tg_1pS_dat_lsb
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
    print("Command: %s -slot=%d -st_tch=%d -sp_tch=%d -st_ts=%d -sp_ts=%d -pat_sel=%d -tg_fmt=%d -tgcal(%d)" % (os.path.basename(__file__), slot, start_tch, stop_tch, start_ts, stop_ts, pat_sel, tg_fmt, tgcal))
    print()
    
    tbus = CAP.CapArea("TesterBus")
    master_clock = tbus.getD("MasterClock");
    if (master_clock < 0) :
        print("master_clock read back is -ve:%10.10g, assuming it to 50MHz" % (master_clock))
        master_clock = 50e6
    per_ratio = (50.0e6 / master_clock)
    tg_5nS_dat_lsb = 5e-9 * per_ratio
    tg_9_765625pS_dat_lsb = tg_5nS_dat_lsb / 512
    tg_1pS_dat_lsb = tg_5nS_dat_lsb / 5000
    print("MasterClock=%10.10g, Period ratio=%10.10g, tg_5nS_dat_lsb=%10.10g, tg_9_765625pS_dat_lsb=%10.10g, tg_1pS_dat_lsb=%10.10g" % (master_clock, per_ratio, tg_5nS_dat_lsb, tg_9_765625pS_dat_lsb, tg_1pS_dat_lsb))
    print()
    
    if pg==None:
        pins = Pins.generate(slots = slot, channels = list(range(start_tch, stop_tch)))
    else:
        pins = common.Adapter().pinGroup[pg]     
    
    dumpTSet = True
    if (pat_sel == 1) :
        dumpTSet = False
        dumpPatSelect(pins)
    if tgcal == 1:
        dumpTSet = False
        dumpTGCALData(pins)
    if dumpTSet == True:
        dumpTimeset(pins, start_ts, stop_ts)
    
    sys.exit()
    
    #--------------------------------------------------------------------------------------

if __name__ == '__main__':
    main()
