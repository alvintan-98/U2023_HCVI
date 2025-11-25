#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_GX1 import *
from InstrGeneric import TesterBus
#--------------------------------------------------------------------------------------

slot = 9
start_tch = 0
stop_tch = 0
disp_ls=0
new_tgfmt_value = 0
disp_rtd=0
new_rtd_value = 0
loopback = 0
testname = ""
trace_enable = 0
cal = 0
debug = 0

usage = """GXUtility:

Optional Parameters:
    -slot=n            : Slot to display (0..63), default = 9
    -st_tch=n          : TCH start (0..191), default = 0
    -sp_tch=n          : TCH stop  (0..191), default = 7
    -disp_ls           : To print low-speed information (TGFMT), default = 0 (no display)
    -new_tgfmt_value=n : New TGFMT low-speed value to program
    -disp_rtd          : To print RTD information, default = 0 (no display)
    -new_rtd_value=n   : New TG_RTDFF low-speed value to program
    -loopback=0        : To enable / disable SPEARLET loopback, default = 0 (no change), 1 = enable loopback, 2 = disable loopback
    -enable_loopback   : To enable  SPEARLET loopback (same as -loopback=1)
    -disable_loopback  : To disable SPEARLET loopback (same as -loopback=2)
    -testname=Name     : To execute <Name> test: fixPat2, dispEVMAP, dispFpga(slot), dispRLOAD(slot, st_tch, sp_tch, cal)
    -trace_enable=0    : To enable / disable the tester bus register trace, default = 0 (no change), 1 = enable trace, 2 = disable trace
    -enable_trace      : To enable  the tester bus register trace (same as -trace_enable=1)
    -disable_trace     : To disable the tester bus register trace (same as -trace_enable=2)
    -cal               : To display calibration value (if applicable)
    -debug             : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global disp_ls
    global new_tgfmt_value
    global disp_rtd
    global new_rtd_value
    global loopback
    global testname
    global trace_enable
    global cal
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
            elif cmd == "-disp_ls": disp_ls = 1
            elif cmd == "-disp_rtd": disp_rtd = 1
            elif cmd == "-enable_loopback": loopback = 1
            elif cmd == "-disable_loopback": loopback = 2
            elif cmd == "-enable_trace": trace_enable = 1
            elif cmd == "-disable_trace": trace_enable = 2
            elif cmd == "-cal": cal = 1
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
            if (start_tch >= 0) and (stop_tch == 0):
                stop_tch = start_tch
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch >= 192)) :
                err = 1
        elif (cmd == "-disp_ls"):
            disp_ls = int(asplit[1])      # disp_ls is always decimal (Base10)
            if ((disp_ls < 0) or (disp_ls >= 2)) :
                err = 1
        elif (cmd == "-new_tgfmt_value"):
            new_tgfmt_value = int(asplit[1], 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if ((new_tgfmt_value < 0) or (new_tgfmt_value >= 0xFFFFFFFF)) :
                err = 1
        elif (cmd == "-disp_rtd"):
            disp_rtd = int(asplit[1])     # disp_rtd is always decimal (Base10)
            if ((disp_rtd < 0) or (disp_rtd >= 2)) :
                err = 1
        elif (cmd == "-new_rtd_value"):
            new_rtd_value = int(asplit[1], 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if ((new_rtd_value < 0) or (new_rtd_value >= 0xFFFFFFFF)) :
                err = 1
        elif (cmd == "-loopback"):
            loopback = int(asplit[1])     # loopback is always decimal (Base10)
            if ((loopback < 0) or (loopback >= 3)) :
                err = 1
        elif (cmd == "-testname"):
            testname = asplit[1]
        elif (cmd == "-trace_enable"):
            trace_enable = int(asplit[1]) # trace_enable is always decimal (Base10)
            if ((trace_enable < 0) or (trace_enable >= 3)) :
                err = 1
        elif (cmd == "-cal"):
            cal = int(asplit[1])          # cal is always decimal (Base10)
            if ((cal < 0) or (cal >= 2)) :
                err = 1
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

dict_TG_MODE_DRV__ENA_Name = {
    0 : "Low Pwr",
    1 : "Reduced Pwr",
    2 : "Normal",
    3 : "Normal"
    }

def TG_MODE_DRV__ENA_Name (code) :
    try :
        return ("ENA: " + dict_TG_MODE_DRV__ENA_Name[code])
    except :
        return ("ENA: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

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
    0 : "Off @ TG_IOE",
    1 : "On @ TG_IOE",
    2 : "Low @ TG_IOE, High @ TG_DRV (RO)",
    3 : "High @ TG_IOE, Low @ TG_DRV (RZ)"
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
    0 : "  Normal",
    1 : "WFCapure",
    2 : "     TSU",
    3 : "    Mask"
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
    2 : "    Off",
    3 : "     On"
    }

def TGFMT__FIOE_Name (code) :
    try :
        return ("FIOE=" + dict_TGFMT__FIOE_Name[code])
    except :
        return ("FIOE=Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TGFMT__FDAT_Name = {
    0 : "Pattern",
    1 : "Pattern",
    2 : " Data 0",
    3 : " Data 1"
    }

def TGFMT__FDAT_Name (code) :
    try :
        return ("FDAT=" + dict_TGFMT__FDAT_Name[code])
    except :
        return ("FDAT=Invalid")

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

def dumpLowSpeed (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    ## Dump TGFMT
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        tgfmt_value = reg.read(SEG1.PE.TGFMT)
        print("%3d (%12s)       TGFMT  : 0x%08x (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]", tgfmt_value, decode_TGFMT(tgfmt_value)))
        tg_pefmt_value = reg.read(SEG1.STG.TG_PEFMT)
        print("%3d (%12s)    TG_PEFMT  : 0x%08x (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]", tg_pefmt_value, decode_TGFMT(tg_pefmt_value)))
        resource = resource + 1
    print()
    ## Dump TG_MODE_DRV
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        tg_mode_drv = reg.read(SEG1.STG.TG_MODE_DRV)
        print("%3d (%12s) TG_MODE_DRV  : 0x%08x (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]", tg_mode_drv, decode_TG_MODE_DRV(tg_mode_drv)))
        resource = resource + 1
    print()
    ## Dump TG_MODE_STB
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        tg_mode_stb = reg.read(SEG1.STG.TG_MODE_STB)
        print("%3d (%12s) TG_MODE_STB  : 0x%08x (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]", tg_mode_stb, decode_TG_MODE_STB(tg_mode_stb)))
        resource = resource + 1
    print()
    ## Dump PSR_MODE_STB
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        psr_mode_stb = reg.read(SEG1.STG.PSR_MODE_STB)
        print("%3d (%12s) PSR_MODE_STB : 0x%08x (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]", psr_mode_stb, decode_PSR_MODE_STB(psr_mode_stb)))
        resource = resource + 1
    print()
    
#--------------------------------------------------------------------------------------

def dumpRtdValue (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        tg_rtdff = reg.read(SEG1.STG.TG_RTDFF)
        print("%3d (%12s) TG_RTDFF : 0x%08x (%d)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]", tg_rtdff, tg_rtdff))
        resource = resource + 1
    
#--------------------------------------------------------------------------------------

def updateLowSpeed (slot, start_tch, stop_tch, value) :
    reg = TesterBus.Register()
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.STG.TG_PEFMT, value)     # Write to STGPAT version instead of PE version. reg.write(SEG1.PE.TGFMT, value)
        resource = resource + 1

#--------------------------------------------------------------------------------------

def updateRtdValue (slot, start_tch, stop_tch, value) :
    reg = TesterBus.Register()
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.STG.TG_RTDFF, value)
        resource = resource + 1

#--------------------------------------------------------------------------------------

dict_TG_FMT__IOEN_Name = {
    0 : "Off, enable 0, set previous state to 0",
    1 : "On, enable 1, set previous state to 1",
    2 : "enable is previous state"
    }

def TG_FMT__IOEN_Name (code) :
    try :
        return ("IOEN: " + dict_TG_FMT__IOEN_Name[code])
    except :
        return ("IOEN: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_FMT__DAT_Name = {
    0 : "data 0, set previous state to 0",
    1 : "data 1, set previous state to 1",
    2 : "data is previous state"
    }

def TG_FMT__DAT_Name (code) :
    try :
        return ("DAT: " + dict_TG_FMT__DAT_Name[code])
    except :
        return ("DAT: Invalid")

# - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - - -

dict_TG_FMT__EXP_Name = {
    0 : "Low, Fail if CMPLO false",
    1 : "High, Fail if CMPHI false",
    2 : "Mid level, Fail if (CMPLO | CMPHI)",
    3 : "Valid level, Fail if NOT(CMPLO | CMPHI)"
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
    for ii in range(8) :
        reg.write(SEG1.STG.TG_FMT_P, (ii & SEG1.STG.TG_FMT_P_ADR))
        tg_fmt_value = reg.read(SEG1.STG.TG_FMT)
        print("%2d : 0x%08x (%s)" % (ii, tg_fmt_value, decode_TG_FMT(tg_fmt_value)))

def dump_TG_FMT (slot, start_tch, stop_tch) :
    resource = start_tch
    while resource <= stop_tch :
        dump_TG_FMT_resource(slot, resource)
        resource = resource + 1
        print()

#--------------------------------------------------------------------------------------

def updateLoopback(slot, loopback) :
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot"+str(slot)))
    print("Resource : %s" % ("Slot"+str(slot)))
    if loopback == 1:    ## set the RING_EN bit
        reg.write(SEG1.PE.CMP_CFG, SEG1.PE.CMP_CFG_RING_EN_WE | SEG1.PE.CMP_CFG_RING_EN)
    elif loopback == 2:  ## reset the RING_EN bit
        reg.write(SEG1.PE.CMP_CFG, SEG1.PE.CMP_CFG_RING_EN_WE)
    for resource in range(0, 64, 8):
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        print("Resource : %s" % ("Slot"+str(slot)+"["+str(resource)+"]"))
        cmp_cfg_value = reg.read(SEG1.PE.CMP_CFG)
        print("    CMP_CFG : 0x%08x" % (cmp_cfg_value & 0xFFFFFFFF))

#--------------------------------------------------------------------------------------

def updateTracer(trace_enable) :
    print("Before TracingEnable: %d" % (TesterBus.tbus.getB("TracingEnable")))
    if trace_enable == 1:
        TesterBus.tbus.setB("TracingEnable", 1)
    elif trace_enable == 2:
        TesterBus.tbus.setB("TracingEnable", 0)
    print("After  TracingEnable: %d" % (TesterBus.tbus.getB("TracingEnable")))

#--------------------------------------------------------------------------------------

def fixPat2(slot):
    reg = TesterBus.Register()
    slotSegIter = TesterBus.Resource("Slot"+str(slot)).getSegmentRsrcIter()
    while (slotSegIter.atEnd() == False):
        reg.setResource(slotSegIter.getResource())
        print("Fixing segment: reg.getBusName() =", reg.getBusName())
        for vec in range(200, 600, 8):
            vec_mem_start = vec * 8 + 48
            for ii in range(8):
                vec_mem_address = vec_mem_start+ii*2
                print("Fixing vector: %d, Address: %d" % (vec+ii, vec_mem_address))
                reg.write(SEG1.STG.VMEM_DAT_P, vec_mem_address)
                opc0_value = reg.read(SEG1.STG.VMEM_DAT)
                opc1_value = reg.read(SEG1.STG.VMEM_DAT)
                print("opc0_value = %6d (0x%08x), opc1_value = %6d (0x%08x)" % (opc0_value, opc0_value, opc1_value, opc1_value))
                if opc0_value != 1:
                    print("Updating from %d (0x%08x) to %d (0x%08x)" % (opc0_value, opc0_value, 1, 1))
                    reg.write(SEG1.STG.VMEM_DAT_P, vec_mem_address)
                    reg.write(SEG1.STG.VMEM_DAT, 0x1)
                    reg.write(SEG1.STG.VLC_CSR, SEG1.STG.VLC_CSR_FLUSH)
        next(slotSegIter)
    print("---------2---------")

#--------------------------------------------------------------------------------------

def dispEVMAP(slot):
    reg = TesterBus.Register()
    slotSegIter = TesterBus.Resource("Slot"+str(slot)).getSegmentRsrcIter()
    while (slotSegIter.atEnd() == False):
        reg.setResource(slotSegIter.getResource())
        print("Dumping EVMAP for segment: reg.getBusName() =", reg.getBusName())
        for ptr in range(0, 8):
            reg.write(SEG1.CPIN.EVMAP, SEG1.CPIN.EVMAP_PTR_WE | (ptr << SEG1.CPIN.EVMAP_PTR_OFFSET))
            evmap_value = reg.read(SEG1.CPIN.EVMAP)
            print("EVMAP  IN [%d] : 0x%08x (%s)" % (ptr, evmap_value, "PENDING"))

        for ptr in range(0, 8):
            reg.write(SEG1.CPIN.EVMAP, SEG1.CPIN.EVMAP_PTR_WE | SEG1.CPIN.EVMAP_OUT | (ptr << SEG1.CPIN.EVMAP_PTR_OFFSET))
            evmap_value = reg.read(SEG1.CPIN.EVMAP)
            print("EVMAP OUT [%d] : 0x%08x (%s)" % (ptr, evmap_value, "PENDING"))

        next(slotSegIter)

#--------------------------------------------------------------------------------------

def dispFpga(slot):
    reg = TesterBus.Register()
    slotSegIter = TesterBus.Resource("Slot"+str(slot)).getSegmentRsrcIter()
    seg = 1
    while (slotSegIter.atEnd() == False):
        reg.setResource(slotSegIter.getResource())
        stgpat_fpga_rev = reg.read(SEG1.CPIN.FPGA_REV)
        stgpat_fpga_rev_major = (stgpat_fpga_rev & SEG1.CPIN.FPGA_REV_MAJOR) >> SEG1.CPIN.FPGA_REV_MAJOR_OFFSET
        stgpat_fpga_rev_minor = (stgpat_fpga_rev & SEG1.CPIN.FPGA_REV_MINOR) >> SEG1.CPIN.FPGA_REV_MINOR_OFFSET
        stgpat_fpga_rev_rev   = (stgpat_fpga_rev & SEG1.CPIN.FPGA_REV_REV)   >> SEG1.CPIN.FPGA_REV_REV_OFFSET
        print("Slot %d, Seg: %d, FPGA_REV: 0x%08x (Major.Minor.Rev: %d.%d.%d)" % (slot, seg, stgpat_fpga_rev, stgpat_fpga_rev_major, stgpat_fpga_rev_minor, stgpat_fpga_rev_rev))
        seg = seg + 1
        next(slotSegIter)
    print()

#--------------------------------------------------------------------------------------

dict_DRVR_MODE__LEV_Name = {
    0 : "HV",
    1 : "HS",
    2 : "RS",
    3 : "SS",
    }

def DRVR_MODE__LEV_Name (value) :
    try :
        return (dict_DRVR_MODE__LEV_Name[value])
    except :
        return ("??")

def DRVR_MODE__SLEW_Name (value) :
    if value == 1:
        return "Hi"
    else:
        return "Lo"

def decode_DRVR_MODE (value) :
    buffer = ""
    buffer += DRVR_MODE__LEV_Name((value & SEG1.STG.DRVR_MODE_LEV) >> SEG1.STG.DRVR_MODE_LEV_OFFSET)
    buffer += "/"
    buffer += DRVR_MODE__SLEW_Name((value & SEG1.STG.DRVR_MODE_SLEW) >> SEG1.STG.DRVR_MODE_SLEW_OFFSET)
    return buffer

#--------------------------------------------------------------------------------------

dict_rloadName = {
    0  : " 100",
    1  : " 120",
    2  : " 150",
    3  : " 180",
    4  : " 220",
    5  : " 270",
    6  : " 330",
    7  : " 390",
    8  : " 470",
    9  : " 680",
    10 : " 820",
    11 : "1000",
    12 : "4200",
    }

def rloadName (code) :
    try :
        return (dict_rloadName[code])
    except :
        return ("INV!")

def decode_RLOAD_VAL (RLOAD_VAL_value) :
    return rloadName(RLOAD_VAL_value & 0xF) + " ohm"


#--------------------------------------------------------------------------------------

dict_PWRCTL__SLEW_Name = {
    0 : " 17%",
    1 : " 33%",
    2 : " 67%",
    3 : "100%",
    }

def PWRCTL__SLEW_Name (code) :
    try :
        return (dict_PWRCTL__SLEW_Name[code])
    except :
        return ("INV%")

dict_PWRCTL__BIAS_Name = {
    0 : " 40%",
    1 : " 60%",
    2 : " 80%",
    3 : "100%",
    }

def PWRCTL__BIAS_Name (code) :
    try :
        return (dict_PWRCTL__BIAS_Name[code])
    except :
        return ("INV%")


def decode_PWRCTL (value) :
    buffer = ""
    buffer += PWRCTL__SLEW_Name((value & SEG1.PE.PWRCTL_SLEW) >> SEG1.PE.PWRCTL_SLEW_OFFSET)
    buffer += " "
    buffer += PWRCTL__BIAS_Name((value & SEG1.PE.PWRCTL_BIAS) >> SEG1.PE.PWRCTL_BIAS_OFFSET)
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.PWRCTL_VERN_DRV_BYP) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.PWRCTL_VERN_STB_BYP) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.PWRCTL_COMPH_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.PWRCTL_COMPL_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.PWRCTL_DRV_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.PWRCTL_PMU_ENA) else "0")
    return buffer

#--------------------------------------------------------------------------------------

def decode_DAC_PWRCTL (value) :
    buffer = ""
    buffer += ("1" if (value & SEG1.PE.DAC_PWRCTL_FI_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.DAC_PWRCTL_FV_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.DAC_PWRCTL_CH_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.DAC_PWRCTL_CL_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.DAC_PWRCTL_DVH_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.DAC_PWRCTL_DVL_ENA) else "0")
    buffer += " "
    buffer += ("1" if (value & SEG1.PE.DAC_PWRCTL_VTT_ENA) else "0")
    return buffer

#--------------------------------------------------------------------------------------

def decode_ANA_MISC__RO_SRCSINK (value) :
    return ((value & SEG1.PE.ANA_MISC_RO_SRCSINK) >> SEG1.PE.ANA_MISC_RO_SRCSINK_OFFSET)

#--------------------------------------------------------------------------------------

dict_DRV_ROUT_ADJ_Name = {
    7  : "+3.5",
    6  : "+3.0",
    5  : "+2.5",
    4  : "+2.0",
    3  : "+1.5",
    2  : "+1.0",
    1  : "+0.5",
    0  : " 0.0",
    8  : "-0.5",
    9  : "-1.0",
    10 : "-1.5",
    11 : "-2.0",
    12 : "-2.5",
    13 : "-3.0",
    14 : "-3.4",
    15 : "-4.0",
    }

def DRV_ROUT_ADJ_Name (code) :
    try :
        return (dict_DRV_ROUT_ADJ_Name[code])
    except :
        return (" INV")

def decode_DRV_ROUT (value) :
    buffer = ""
    buffer += DRV_ROUT_ADJ_Name((value & SEG1.PE.DRV_ROUT_RO_SRC) >> SEG1.PE.DRV_ROUT_RO_SRC_OFFSET)
    buffer += " "
    buffer += DRV_ROUT_ADJ_Name((value & SEG1.PE.DRV_ROUT_RO_SINK) >> SEG1.PE.DRV_ROUT_RO_SINK_OFFSET)
    return buffer

#--------------------------------------------------------------------------------------

def ROUT_CAL_SRCSINK_Name (value) :
    return " %2d " % (value)

def decode_ROUT_CAL_HS (value) :
    buffer = ""
    buffer += ROUT_CAL_SRCSINK_Name((value & SEG1.STG.ROUT_CAL_HS_RO_SRCSINK) >> SEG1.STG.ROUT_CAL_HS_RO_SRCSINK_OFFSET)
    buffer += " "
    buffer += DRV_ROUT_ADJ_Name((value & SEG1.STG.ROUT_CAL_HS_RO_SINK) >> SEG1.STG.ROUT_CAL_HS_RO_SINK_OFFSET)
    buffer += " "
    buffer += DRV_ROUT_ADJ_Name((value & SEG1.STG.ROUT_CAL_HS_RO_SRC) >> SEG1.STG.ROUT_CAL_HS_RO_SRC_OFFSET)
    return buffer

def decode_ROUT_CAL_HV (value) :
    buffer = ""
    buffer += ROUT_CAL_SRCSINK_Name((value & SEG1.STG.ROUT_CAL_HV_RO_SRCSINK) >> SEG1.STG.ROUT_CAL_HV_RO_SRCSINK_OFFSET)
    buffer += " "
    buffer += DRV_ROUT_ADJ_Name((value & SEG1.STG.ROUT_CAL_HV_RO_SINK) >> SEG1.STG.ROUT_CAL_HV_RO_SINK_OFFSET)
    buffer += " "
    buffer += DRV_ROUT_ADJ_Name((value & SEG1.STG.ROUT_CAL_HV_RO_SRC) >> SEG1.STG.ROUT_CAL_HV_RO_SRC_OFFSET)
    return buffer

#--------------------------------------------------------------------------------------

def dispRLOAD_CAL (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    # ROUT_CAL (1 entry with HS and HV)
    print("ROUT_CAL data:")
    ## print("===  ==========  ==============  ==============")
    print("                       HS              HV      ")
    print("                 ==============  ==============")
    print("                 SRC   RO   RO   SRC   RO   RO ")
    print("Res  ROUT_CAL    SINK  SRC SINK  SINK  SRC SINK")
    print("===  ==========  ==============  ==============")
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.STG.RLOAD_CAL_P, 0)
        ROUT_CAL_data = reg.read(SEG1.STG.ROUT_CAL) & 0xFFFFFFFF
        if resource != start_tch and resource % 8 == 0:
            print("---  ----------  --------------  --------------")
        print(("%3d  0x%08x  %s  %s") % (resource, ROUT_CAL_data, decode_ROUT_CAL_HS(ROUT_CAL_data), decode_ROUT_CAL_HV(ROUT_CAL_data)))
        resource = resource + 1
    print("===  ==========  ==============  ==============")
    print()
    print("ROUT_CAL_SS data:")
    ## print("===  ==========  ==============  ==============")
    print("                       SS      ")
    print("                 ==============")
    print("                 SRC   RO   RO ")
    print("Res  ROUT_CAL    SINK  SRC SINK")
    print("===  ==========  ==============")
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.STG.RLOAD_CAL_P, 0)
        ROUT_CAL_data = reg.read(SEG1.STG.ROUT_CAL_SS) & 0xFFFFFFFF
        if resource != start_tch and resource % 8 == 0:
            print("---  ----------  -------------- ")
        print(("%3d  0x%08x  %s") % (resource, ROUT_CAL_data, decode_ROUT_CAL_HV(ROUT_CAL_data)))
        resource = resource + 1
    print("===  ==========  ==============  ==============")
    print()

    # RLOAD_CAL (13 HV and 13 HS entries)
    print("RLOAD_CAL data:")
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.STG.RLOAD_CAL_P, 0)
        rload_cal_data = reg.dmaRead(SEG1.STG.RLOAD_CAL, 64)
        if resource != start_tch and resource % 8 == 0:
            print("-------------------------------------------------------------------------------------------------------------------------------------------------")
        print(("Res: %3d, HV: [") % (resource), end=' ')
        for loc in range(0, 16, 1) :
            print(("%5d, ") % (rload_cal_data[loc]), end=' ')
        print("]")
        print(("          HS: ["), end=' ')
        for loc in range(16, 32, 1) :
            print(("%5d, ") % (rload_cal_data[loc]), end=' ')
        print("]")
        print(("          SS: ["), end=' ')
        for loc in range(32, 48, 1) :
            print(("%5d, ") % (rload_cal_data[loc]), end=' ')
        print("]")
        resource = resource + 1
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        reg.write(SEG1.STG.RLOAD_CAL_P, 256)
        rload_cal_data = reg.dmaRead(SEG1.STG.RLOAD_CAL, 32)
        if resource != start_tch and resource % 8 == 0:
            print("-------------------------------------------------------------------------------------------------------------------------------------------------")
        print(("Res: %3d, SS: [") % (resource), end=' ')
        for loc in range(0, 16, 1) :
            print(("%5d, ") % (rload_cal_data[loc]), end=' ')
        print("]")
        resource = resource + 1
    print()

#--------------------------------------------------------------------------------------

def dispRLOAD (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    ## print("===  =====  =========  =====================  =============  ===========  ========")
    print("                               PWRCTL           DAC_PWRCTL      DRV_ROUT          ")
    print("                       =====================  =============  ===========          ")
    print("                                 D S C C                     ANA          CMP_CFG+")
    print("     Mode                        R T M M D P          D D V  MISC          FI_VCH+")
    print("      /                          V B P P R M  F F C C V V T  P             FI_VCL ")
    print("     Slew                        B B H L V U  I V H L H L T  O                    ")
    print("                                 Y Y E E E E  E E E E E E E  L   RO   RO     RLOAD")
    print("Res  MD/SL  RLOAD_VAL  Slew Bias P P N N N N  N N N N N N N  Y  SRC SINK  computed")
    print("===  =====  =========  =====================  =============  ===========  ========")
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        PWRCTL_value     = reg.read(SEG1.PE.PWRCTL)     & 0xFFFFFFFF
        DAC_PWRCTL_value = reg.read(SEG1.PE.DAC_PWRCTL) & 0xFFFFFFFF
        PMU_FI_VCH_value = reg.read(SEG1.PE.PMU_FI_VCH) & 0xFFFFFFFF
        PMU_FI_VCL_value = reg.read(SEG1.PE.PMU_FI_VCL) & 0xFFFFFFFF
        CMP_CFG_value    = reg.read(SEG1.PE.CMP_CFG)    & 0xFFFFFFFF
        ANA_MISC_value   = reg.read(SEG1.PE.ANA_MISC)   & 0xFFFFFFFF
        RLOAD_VAL_value  = reg.read(SEG1.STG.RLOAD_VAL) & 0xFFFFFFFF
        DRVR_MODE_value  = reg.read(SEG1.STG.DRVR_MODE) & 0xFFFFFFFF
        DRV_ROUT_value   = reg.read(SEG1.PE.DRV_ROUT)   & 0xFFFFFFFF
        rload_value = (((CMP_CFG_value & 0x780) << 1) & 0xF00) | (((PMU_FI_VCL_value & 0x7800) >> 7) & 0x0F0) | (((PMU_FI_VCH_value & 0x7800) >> 11) & 0x00F)
        # Res  Mode   RLOAD_VAL  PWRCTL  DAC_PWRCTL  DRV_ROUT  RLOAD_VALUE
        # ---  -----  ---------  ------  ----------  --------  -----------
        if resource != start_tch and resource % 8 == 0:
            print("---  -----  ---------  ---------------------  -------------  -----------  --------")
        print("%3d  %5s  %9s  %21s  %13s  %d %9s  %8d" % (
            resource,
            decode_DRVR_MODE(DRVR_MODE_value),
            decode_RLOAD_VAL(RLOAD_VAL_value),
            decode_PWRCTL(PWRCTL_value),
            decode_DAC_PWRCTL(DAC_PWRCTL_value),
            decode_ANA_MISC__RO_SRCSINK(ANA_MISC_value),
            decode_DRV_ROUT(DRV_ROUT_value),
            rload_value
            ))
        resource = resource + 1
    print("===  =====  =========  =====================  =============  ===========  ========")
    print()
    
#--------------------------------------------------------------------------------------

################################################
# MAIN:
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()): # help information
        print(usage)
        sys.exit()
    
    import CAP
    ## try:
    ##     utlrt = CAP.CapArea("utlrt")  # Request utlrt after loading CAP before anyone else, to lock in utlrt.  Will throw exception if not connected.
    ## except:
    ##     print "Failed to connect to utlrt process."
    ##     sys.exit()
    
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    #phex = TesterBus.CAP.phex
    simMode = TesterBus.isSimMode()
    
    if (debug == 1):
        # See who we are connected to.
        print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))
        print()
    
    serverName = TesterBus.tbus.getS("CAP.RootNavigator.Server.Name")
    print("ServerName = ", serverName)
    
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    instr = rsrc.getInstrument()
    if (debug == 1):
        # Display instrument information
        print("=======================================================")
        print(instr.display())
        # Display available buses on the instrument
        print("  RegBus's=",instr.listRegisterBuss())
        print()
    reg = TesterBus.Register()
    
    # --------------------------------------------------
    
    print()
    print("Command: GXUtility -slot=%d -st_tch=%d -sp_tch=%d -disp_ls=%d -new_tgfmt_value=%d (0x%08x) -disp_rtd=%d -new_rtd_value=%d (0x%08x) -loopback=%d -testname=%s -trace_enable=%d -cal=%d" % (slot, start_tch, stop_tch, disp_ls, new_tgfmt_value, new_tgfmt_value, disp_rtd, new_rtd_value, new_rtd_value, loopback, testname, trace_enable, cal))
    print()
    
    if disp_ls == 1:
        dumpLowSpeed(slot, start_tch, stop_tch)
    if disp_rtd == 1:
        dumpRtdValue(slot, start_tch, stop_tch)
    
    if new_tgfmt_value != 0:
        updateLowSpeed(slot, start_tch, stop_tch, new_tgfmt_value)
        if disp_ls == 1:
            print("After updateLowSpeed():")
            dumpLowSpeed(slot, start_tch, stop_tch)
    
    if new_rtd_value != 0:
        updateRtdValue(slot, start_tch, stop_tch, new_rtd_value)
        if disp_rtd == 1:
            print("After updateRtdValue():")
            dumpRtdValue(slot, start_tch, stop_tch)
    
    if loopback != 0:
        updateLoopback(slot, loopback)
    
    if testname == "fixPat2" :
        fixPat2(slot)
    elif testname == "dispEVMAP" :
        dispEVMAP(slot)
    elif testname == "dispFpga" :
        dispFpga(slot)
    elif testname == "dispRLOAD" :
        dispRLOAD(slot, start_tch, stop_tch)
        if cal == 1: 
            dispRLOAD_CAL(slot, start_tch, stop_tch)

    if trace_enable != 0:
        updateTracer(trace_enable)
    
    sys.exit()
    
    #--------------------------------------------------------------------------------------

if __name__ == '__main__':
    main()
    
