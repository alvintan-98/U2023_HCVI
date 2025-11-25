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
start_tch = 0
stop_tch = 7
cal = 0
debug = 0

usage = """DumpLevels:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -st_tch=n   : TCH start (0..191), default = 0
    -sp_tch=n   : TCH stop  (0..191), default = 7
    -cal        : To display CAL table for the level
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
            if   cmd == "-cal": cal = 1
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
        elif cmd == "-cal":
            cal = int(asplit[1])          # cal is always decimal (Base10)
            if cal < 0 or cal > 1:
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

def decode_value (value, mask, lsb, offset) :
    fvalue = ((value & mask) * lsb) + offset;
    return ("%4.4f" % fvalue)

#--------------------------------------------------------------------------------------

def decode_cor_value (value) :
    error_bit = " "
    if (value & SEG1.STG.DRH_COR_DAC_ERR):
        error_bit = "!"
    return ("%s%04x" % (error_bit, value & SEG1.STG.DRH_REF_VAL))

#--------------------------------------------------------------------------------------

def dumpLevels (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    global cal
    display_header = True
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        ## print "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]")

        if display_header:
            display_header = False
            print()
            print("-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
            print("Slot: %3d   Reference Values                                                                     Corrected Values ('!' indicates DAC error)                                              " % (slot))
            print("----------  -----------------------------------------------------------------------------------  ----------------------------------------------------------------------------------------")
            print("Res  MD/SL       DRH ( Hex)       DRL ( Hex)     VTERM ( Hex)      CMPH ( Hex)      CMPL ( Hex)        DRH ( Hex)        DRL ( Hex)      VTERM ( Hex)       CMPH ( Hex)       CMPL ( Hex)")
            print("---  -----  ---------------  ---------------  ---------------  ---------------  ---------------  ----------------  ----------------  ----------------  ----------------  ----------------")

        if resource != start_tch and resource % 8 == 0:
            print("---  -----  ---------------  ---------------  ---------------  ---------------  ---------------  ----------------  ----------------  ----------------  ----------------  ----------------")
        drvr_mode_value   = reg.read(SEG1.STG.DRVR_MODE)   & 0xFFFFFFFF
        drh_ref_value     = reg.read(SEG1.STG.DRH_REF)     & 0xFFFFFFFF
        drl_ref_value     = reg.read(SEG1.STG.DRL_REF)     & 0xFFFFFFFF
        vterm_ref_value   = reg.read(SEG1.STG.VTERM_REF)   & 0xFFFFFFFF
        cmph_th_ref_value = reg.read(SEG1.STG.CMPH_TH_REF) & 0xFFFFFFFF
        cmpl_th_ref_value = reg.read(SEG1.STG.CMPL_TH_REF) & 0xFFFFFFFF
        drh_cor_value     = reg.read(SEG1.STG.DRH_COR)     & 0xFFFFFFFF
        drl_cor_value     = reg.read(SEG1.STG.DRL_COR)     & 0xFFFFFFFF
        vterm_cor_value   = reg.read(SEG1.STG.VTERM_COR)   & 0xFFFFFFFF
        cmph_th_cor_value = reg.read(SEG1.STG.CMPH_TH_COR) & 0xFFFFFFFF
        cmpl_th_cor_value = reg.read(SEG1.STG.CMPL_TH_COR) & 0xFFFFFFFF

        ## level_7_4V_lsb = 7.4 / 0x10000
        level_n1_4_offset = -1.4

        print("%3d  %5s  %8s (%04x)  %8s (%04x)  %8s (%04x)  %8s (%04x)  %8s (%04x)  %8s (%5s)  %8s (%5s)  %8s (%5s)  %8s (%5s)  %8s (%5s)" % (
            resource,
            decode_DRVR_MODE(drvr_mode_value),
            decode_value(drh_ref_value    , SEG1.STG.DRH_REF_VAL    , SEG1.STG.DRH_REF_VAL_LSB    , level_n1_4_offset), drh_ref_value,
            decode_value(drl_ref_value    , SEG1.STG.DRL_REF_VAL    , SEG1.STG.DRL_REF_VAL_LSB    , level_n1_4_offset), drl_ref_value,
            decode_value(vterm_ref_value  , SEG1.STG.VTERM_REF_VAL  , SEG1.STG.VTERM_REF_VAL_LSB  , level_n1_4_offset), vterm_ref_value,
            decode_value(cmph_th_ref_value, SEG1.STG.CMPH_TH_REF_VAL, SEG1.STG.CMPH_TH_REF_VAL_LSB, level_n1_4_offset), cmph_th_ref_value,
            decode_value(cmpl_th_ref_value, SEG1.STG.CMPL_TH_REF_VAL, SEG1.STG.CMPL_TH_REF_VAL_LSB, level_n1_4_offset), cmpl_th_ref_value,
            decode_value(drh_cor_value    , SEG1.STG.DRH_COR_VAL    , SEG1.STG.DRH_COR_VAL_LSB    , level_n1_4_offset), decode_cor_value(drh_cor_value),
            decode_value(drl_cor_value    , SEG1.STG.DRL_COR_VAL    , SEG1.STG.DRL_COR_VAL_LSB    , level_n1_4_offset), decode_cor_value(drl_cor_value),
            decode_value(vterm_cor_value  , SEG1.STG.VTERM_COR_VAL  , SEG1.STG.VTERM_COR_VAL_LSB  , level_n1_4_offset), decode_cor_value(vterm_cor_value),
            decode_value(cmph_th_cor_value, SEG1.STG.CMPH_TH_COR_VAL, SEG1.STG.CMPH_TH_COR_VAL_LSB, level_n1_4_offset), decode_cor_value(cmph_th_cor_value),
            decode_value(cmpl_th_cor_value, SEG1.STG.CMPL_TH_COR_VAL, SEG1.STG.CMPL_TH_COR_VAL_LSB, level_n1_4_offset), decode_cor_value(cmpl_th_cor_value)
            ))
        if cal == 1:
            dumpLevelsCalData (slot, resource)
            display_header = True
        resource = resource + 1

    print("---  -----  ---------------  ---------------  ---------------  ---------------  ---------------  ----------------  ----------------  ----------------  ----------------  ----------------")
    print()

#--------------------------------------------------------------------------------------

def decode_gain(gain, gain_lsb):
    """format levels gain value for dumping"""
    fvalue = gain * gain_lsb
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def twos_comp(val, bits):
    """compute the 2's compliment of int value val"""
    if( (val&(1<<(bits-1))) != 0 ):
        val = val - (1<<bits)
    return val

#--------------------------------------------------------------------------------------

def decode_offset(value, value_lsb, offset):
    """format levels offset value for dumping (Note: value is 16-bit 2's complement (bit_16 is sign bit) with given value_lsb, offset"""
    value_2 = twos_comp(value, 17)
    ## print "value = %d (0x%08x), value_2 = %d (0x%08x)" % (value, value, value_2, value_2 & 0x1FFFF)
    fvalue = (value_2 * value_lsb) + offset
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_cal_value(value):
    """format single cal value for dumping"""
    gain_lsb   = 1.0 / (2**10)
#   offset_lsb = (6.4 + 1.4) / 0xFFFF
    offset_lsb = SEG1.STG.DRH_REF_VAL_LSB
    dac_offset = -1.4

    gain   = (value & SEG1.STG.LVL_CAL_GAIN) >> SEG1.STG.LVL_CAL_GAIN_OFFSET
    offset = (value & SEG1.STG.LVL_CAL_DAC ) >> SEG1.STG.LVL_CAL_DAC_OFFSET
    return "0x%03x %05x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))

#--------------------------------------------------------------------------------------

def dumpLevelsCalData (slot, resource) :
    """dump the levels calibration table for given slot / resource"""
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
    ##print "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]")

    reg.write(SEG1.STG.LVL_CAL_P, 0)
    lvl_cal_buffer = reg.dmaRead(SEG1.STG.LVL_CAL, 512)
    drh_hv_buffer   = lvl_cal_buffer[  0: 64]
    drl_hv_buffer   = lvl_cal_buffer[ 64:128]
    vterm_hv_buffer = lvl_cal_buffer[128:192]
    drh_hs_buffer   = lvl_cal_buffer[192:256]
    drl_hs_buffer   = lvl_cal_buffer[256:320]
    vterm_hs_buffer = lvl_cal_buffer[320:384]
    cmph_buffer     = lvl_cal_buffer[384:448]
    cmpl_buffer     = lvl_cal_buffer[448:512]

    reg.write(SEG1.STG.LVL_CAL_SS_P, 0)
    lvl_cal_ss_buffer = reg.dmaRead(SEG1.STG.LVL_CAL_SS, 192)
    drh_ss_buffer   = lvl_cal_ss_buffer[  0: 64]
    drl_ss_buffer   = lvl_cal_ss_buffer[ 64:128]
    vterm_ss_buffer = lvl_cal_ss_buffer[128:192]

    print()
    print("           ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("           Calibration Table for Slot: %3d, Resource: %3d                                                                                                                                                                                                                                " % (slot, resource))
    print("           ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("    Index             DRH_HV (Gain, Offset)             DRL_HV (Gain, Offset)           VTERM_HV (Gain, Offset)             DRH_HS (Gain, Offset)             DRL_HS (Gain, Offset)           VTERM_HS (Gain, Offset)               CMPH (Gain, Offset)               CMPL (Gain, Offset)         DRH_SS(Gain, Offset)               DRL_SS(Gain, Offset)             VTERM_SS(Gain, Offset)")
    print("    -----  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  -------------------------------- ---------------------------------  -------------------------------- ---------------------------------")

    for ii in range(64) :
        drh_hv_value   = drh_hv_buffer[ii]   & 0xFFFFFFFF
        drl_hv_value   = drl_hv_buffer[ii]   & 0xFFFFFFFF
        vterm_hv_value = vterm_hv_buffer[ii] & 0xFFFFFFFF
        drh_hs_value   = drh_hs_buffer[ii]   & 0xFFFFFFFF
        drl_hs_value   = drl_hs_buffer[ii]   & 0xFFFFFFFF
        vterm_hs_value = vterm_hs_buffer[ii] & 0xFFFFFFFF
        cmph_value     = cmph_buffer[ii]     & 0xFFFFFFFF
        cmpl_value     = cmpl_buffer[ii]     & 0xFFFFFFFF
        drh_ss_value   = drh_ss_buffer[ii]   & 0xFFFFFFFF
        drl_ss_value   = drl_ss_buffer[ii]   & 0xFFFFFFFF
        vterm_ss_value = vterm_ss_buffer[ii] & 0xFFFFFFFF

        print("    %5d  %30s  %30s  %30s  %30s  %30s  %30s  %30s  %30s  %30s  %30s  %30s" % (ii, decode_cal_value(drh_hv_value), decode_cal_value(drl_hv_value), decode_cal_value(vterm_hv_value), decode_cal_value(drh_hs_value), decode_cal_value(drl_hs_value), decode_cal_value(vterm_hs_value), decode_cal_value(cmph_value), decode_cal_value(cmpl_value), decode_cal_value(drh_ss_value), decode_cal_value(drl_ss_value), decode_cal_value(vterm_ss_value),))

    print("    -----  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------")
    print()

#----------------------------------------------------------------------------------------

################################################
# MAIN:
def main():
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
    print("Command: DumpLevels -slot=%d -st_tch=%d -sp_tch=%d -cal(%d)" % (slot, start_tch, stop_tch, cal))
    print()
    
    ##offset_lsb = (6.4 + 1.4) / 0xFFFF
    ##dac_offset = -1.4
    ##for ii in range(64) :
    ##    value = ii * 0x2000
    ##    print "%d = %s" % (ii, decode_offset(value, offset_lsb, dac_offset))
    
    dumpLevels (slot, start_tch, stop_tch)
    
    sys.exit()
    
    #--------------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
    
