#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
sys.path.append(os.path.abspath(os.path.dirname(__file__)+ '/../../..'))
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_GX1 import *
from InstrGeneric import TesterBus

from libs.generic.decorators import  memoized
from libs.generic.utils import *
from libs.generic.pins import *
from libs.generic.params import Params
from libs.generic.registry import registry

from libs.gx.common.regfile import RegFile

#--------------------------------------------------------------------------------------

slot = 9
start_tch = 0
stop_tch = 7
cal = 0
debug = 0

usage = """%s:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -st_tch=n   : TCH start (0..191), default = 0
    -sp_tch=n   : TCH stop  (0..191), default = 7
    -cal        : To display CAL table for the ppmu
    -debug      : To print additional debug information
""" %  tuple([(os.path.basename(sys.argv[0]))]*1)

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

def twos_comp(val, bits):
    """compute the 2's compliment of int value val"""
    if( (val&(1<<(bits-1))) != 0 ):
        val = val - (1<<bits)
    return val

#--------------------------------------------------------------------------------------

def decode_value (value, mask, lsb, offset) :
    fvalue = ((value & mask) * lsb) + offset;
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_val_8(value, value_lsb, offset):
    """format value for dumping (Note: value is 8-bit 2's complement (bit_8 is sign bit) with given value_lsb, offset"""
    value_2 = twos_comp(value, 8)
    ## print "value = %d (0x%08x), value_2 = %d (0x%08x)" % (value, value, value_2, value_2 & 0x1FF)
    fvalue = (value_2 * value_lsb) + offset
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_val_9(value, value_lsb, offset):
    """format value for dumping (Note: value is 8-bit 2's complement (bit_8 is sign bit) with given value_lsb, offset"""
    value_2 = twos_comp(value, 9)
    ## print "value = %d (0x%08x), value_2 = %d (0x%08x)" % (value, value, value_2, value_2 & 0x1FF)
    fvalue = (value_2 * value_lsb) + offset
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_val_16(value, value_lsb, offset):
    """format value for dumping (Note: value is 16-bit 2's complement (bit_16 is sign bit) with given value_lsb, offset"""
    value_2 = twos_comp(value, 16)
    ## print "value = %d (0x%08x), value_2 = %d (0x%08x)" % (value, value, value_2, value_2 & 0xFFFF)
    fvalue = (value_2 * value_lsb) + offset
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_cor_value (value, mask, err_bit) :
    error_bit = " "
    if (value & err_bit):
        error_bit = "!"
    return ("%s%04x" % (error_bit, value & mask))

#--------------------------------------------------------------------------------------

def decode_PMU_CFGN(pmu_cfgn_value) :
    pmu_cfgn_mi_mv = (pmu_cfgn_value & SEG1.STG.PMU_CFGN_MI_MV) >> SEG1.STG.PMU_CFGN_MI_MV_OFFSET
    return "%2s" % ("MI" if pmu_cfgn_mi_mv else "MV")

#--------------------------------------------------------------------------------------

def decode_PMU_CFG(pmu_cfg_value) :
    pmu_cfg_fi_fv   = (pmu_cfg_value & SEG1.PE.PMU_CFG_FI_FV)   >> SEG1.PE.PMU_CFG_FI_FV_OFFSET
    pmu_cfg_remote  = (pmu_cfg_value & SEG1.PE.PMU_CFG_REMOTE)  >> SEG1.PE.PMU_CFG_REMOTE_OFFSET
    pmu_cfg_loop    = (pmu_cfg_value & SEG1.PE.PMU_CFG_LOOP)    >> SEG1.PE.PMU_CFG_LOOP_OFFSET
    pmu_cfg_connect = (pmu_cfg_value & SEG1.PE.PMU_CFG_CONNECT) >> SEG1.PE.PMU_CFG_CONNECT_OFFSET
    return "%2s %4s %4s %4s" % (
        (  "FI" if pmu_cfg_fi_fv   else   "FV"),
        (" REM" if pmu_cfg_remote  else "NORM"),
        ("NORM" if pmu_cfg_loop    else "LOOP"),
        (" ACT" if pmu_cfg_connect else " TRI")
        )

#--------------------------------------------------------------------------------------

def decode_PMU_IRNG(pmu_irng_value) :
    pmu_irng_rng = (pmu_irng_value & SEG1.PE.PMU_IRNG_RNG) >> SEG1.PE.PMU_IRNG_RNG_OFFSET
    if pmu_irng_rng == 0x01:   # 2uA
        return "2uA"
    elif pmu_irng_rng == 0x02: # 20uA
        return "20uA"
    elif pmu_irng_rng == 0x04: # 200uA
        return "200uA"
    elif pmu_irng_rng == 0x08: # 2mA
        return "2mA"
    elif pmu_irng_rng == 0x10: # 50mA
        return "50mA"
    return "Unknown"

#--------------------------------------------------------------------------------------

def decode_PMU_FV_REF(pmu_fv_ref_value) :
    pmu_fv_ref_val = (pmu_fv_ref_value & SEG1.STG.PMU_FV_REF_VAL) >> SEG1.STG.PMU_FV_REF_VAL_OFFSET
    return "%8s (%04x)" % (decode_value(pmu_fv_ref_val, 0xFFFF, SEG1.STG.PMU_FV_REF_VAL_LSB, -1.4), pmu_fv_ref_val)

#--------------------------------------------------------------------------------------

def decode_PMU_FI_REF(pmu_fi_ref_value, pmu_irng_value) :
    pmu_fi_ref_val = (pmu_fi_ref_value & SEG1.STG.PMU_FI_REF_VAL) >> SEG1.STG.PMU_FI_REF_VAL_OFFSET
    ## PMU_IRNG_RNG determines the range
    pmu_irng_rng = (pmu_irng_value & SEG1.PE.PMU_IRNG_RNG) >> SEG1.PE.PMU_IRNG_RNG_OFFSET
    if pmu_irng_rng == 0x01:   # 2uA
        lsb = 0.0625e-9
        offset = 0.0     # No offset for FI_REF
        return "%8s (%04x)" % (decode_val_16(pmu_fi_ref_val, lsb, offset), pmu_fi_ref_val)
    elif pmu_irng_rng == 0x02: # 20uA
        lsb = 0.625e-9
        offset = 0.0     # No offset for FI_REF
        return "%8s (%04x)" % (decode_val_16(pmu_fi_ref_val, lsb, offset), pmu_fi_ref_val)
    elif pmu_irng_rng == 0x04: # 200uA
        lsb = 6.25e-9
        offset = 0.0     # No offset for FI_REF
        return "%8s (%04x)" % (decode_val_16(pmu_fi_ref_val, lsb, offset), pmu_fi_ref_val)
    elif pmu_irng_rng == 0x08: # 2mA
        lsb = 62.5e-9
        offset = 0.0     # No offset for FI_REF
        return "%8s (%04x)" % (decode_val_16(pmu_fi_ref_val, lsb, offset), pmu_fi_ref_val)
    elif pmu_irng_rng == 0x10: # 50mA
        lsb = 1.563e-6
        offset = 0.0     # No offset for FI_REF
        return "%8s (%04x)" % (decode_val_16(pmu_fi_ref_val, lsb, offset), pmu_fi_ref_val)
    return "Unknown (%04x)" % (pmu_fi_ref_val)

#--------------------------------------------------------------------------------------

def decode_PMU_VCH_REF(pmu_vch_ref_value) :
    pmu_vch_ref_val = (pmu_vch_ref_value & SEG1.STG.PMU_VCH_REF_VAL) >> SEG1.STG.PMU_VCH_REF_VAL_OFFSET
    lsb = 23.48e-3
    offset = 0 # -6.0
    return "%8s (%04x)" % (decode_val_9(pmu_vch_ref_val, lsb, offset), pmu_vch_ref_val)

#--------------------------------------------------------------------------------------

def decode_PMU_VCL_REF(pmu_vcl_ref_value) :
    pmu_vcl_ref_val = (pmu_vcl_ref_value & SEG1.STG.PMU_VCL_REF_VAL) >> SEG1.STG.PMU_VCL_REF_VAL_OFFSET
    lsb = 23.48e-3
    offset = 0 # -6.0
    return "%8s (%04x)" % (decode_val_9(pmu_vcl_ref_val, lsb, offset), pmu_vcl_ref_val)

#--------------------------------------------------------------------------------------

def decode_PMU_FV_COR(pmu_fv_cor_value) :
    pmu_fv_cor_val = (pmu_fv_cor_value & SEG1.STG.PMU_FV_COR_VAL) >> SEG1.STG.PMU_FV_COR_VAL_OFFSET
    lsb = SEG1.STG.PMU_FV_COR_VAL_LSB
    level_n1_4_offset = -1.4
    return "%8s (%5s)" % (decode_value(pmu_fv_cor_val, SEG1.STG.PMU_FV_COR_VAL, SEG1.STG.PMU_FV_COR_VAL_LSB, level_n1_4_offset), decode_cor_value(pmu_fv_cor_value, SEG1.STG.PMU_FV_COR_VAL, SEG1.STG.PMU_FV_COR_REALIZED))

#--------------------------------------------------------------------------------------

def decode_PMU_FI_COR(pmu_fi_cor_value, pmu_irng_value) :
    pmu_fi_cor_val = (pmu_fi_cor_value & SEG1.STG.PMU_FI_COR_VAL) >> SEG1.STG.PMU_FI_COR_VAL_OFFSET
    ## PMU_IRNG_RNG determines the range
    pmu_irng_rng = (pmu_irng_value & SEG1.PE.PMU_IRNG_RNG) >> SEG1.PE.PMU_IRNG_RNG_OFFSET
    if pmu_irng_rng == 0x01:   # 2uA
        return "Invalid (%5s)" % (pmu_fi_cor_value)
    elif pmu_irng_rng == 0x02: # 20uA
        return "Invalid (%5s)" % (pmu_fi_cor_value)
    elif pmu_irng_rng == 0x04: # 200uA
        lsb = 6.25e-9
        offset = -204.8e-6
        return "%8s (%5s)" % (decode_value(pmu_fi_cor_val, SEG1.STG.PMU_FI_COR_VAL, lsb, offset), decode_cor_value(pmu_fi_cor_value, SEG1.STG.PMU_FI_COR_VAL, SEG1.STG.PMU_FI_COR_REALIZED))
    elif pmu_irng_rng == 0x08: # 2mA
        lsb = 62.5e-9
        offset = -2.048e-3
        return "%8s (%5s)" % (decode_value(pmu_fi_cor_val, SEG1.STG.PMU_FI_COR_VAL, lsb, offset), decode_cor_value(pmu_fi_cor_value, SEG1.STG.PMU_FI_COR_VAL, SEG1.STG.PMU_FI_COR_REALIZED))
    elif pmu_irng_rng == 0x10: # 50mA
        lsb = 1.563e-6
        offset = -51.28e-3
        return "%8s (%5s)" % (decode_value(pmu_fi_cor_val, SEG1.STG.PMU_FI_COR_VAL, lsb, offset), decode_cor_value(pmu_fi_cor_value, SEG1.STG.PMU_FI_COR_VAL, SEG1.STG.PMU_FI_COR_REALIZED))
    return "Unknown (%5s)" % (pmu_fi_cor_value)

#--------------------------------------------------------------------------------------

def decode_PMU_VCH_COR(pmu_vch_cor_value) :
    lsb = 23.48e-3          # = ((6V to 0V) / 256)
    offset = 0
    return "%8s (%5s)" % (decode_value(pmu_vch_cor_value, SEG1.STG.PMU_VCH_COR_VAL, lsb, offset), decode_cor_value(pmu_vch_cor_value, SEG1.STG.PMU_VCH_COR_VAL, SEG1.STG.PMU_VCH_COR_REALIZED))

#--------------------------------------------------------------------------------------

def decode_PMU_VCL_COR(pmu_vcl_cor_value) :
    lsb = 23.48e-3          # = ((-2V to 4V) / 256)
    offset = -2
    return "%8s (%5s)" % (decode_value(pmu_vcl_cor_value, SEG1.STG.PMU_VCL_COR_VAL, lsb, offset), decode_cor_value(pmu_vcl_cor_value, SEG1.STG.PMU_VCL_COR_VAL, SEG1.STG.PMU_VCL_COR_REALIZED))

#--------------------------------------------------------------------------------------

def dumpPpmu (pins) :
    reg = TesterBus.Register()
    global cal

    nameLen = max(pins.nameLen[0], 4)
    prev_site = None
    prev_seg = None

    for pin in pins:
        site = pin.site
        slot = pin.slot
        seg = pin.seg
        resource = pin.resource
        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(resource) + "]"))

        if prev_site != site or prev_seg != seg:
#            print
            if prev_site == None:
                print("%-*s------------------------------------------------------------------------------------------------------------------------------------------------------------------------" % (nameLen, '-' * nameLen))
                print("%-*s                                   Reference Values                                                  Corrected Values                                                   " % (nameLen, ' '*nameLen))
                print("%-*s                                   ---------------------------------------------------------------   -------------------------------------------------------------------" % (nameLen, ' '*nameLen))
                print("%-*s%5s        Configuration  IRange   FV_REF ( Hex)   FI_REF ( Hex)  VCH_REF ( Hex)  VCL_REF ( Hex)     FV_REF (  Hex)   FI_REF (  Hex)  VCH_REF (  Hex)  VCL_REF (  Hex)" % (nameLen, "Pin", "Site"))
                print("%-*s ---- -------------------- ------- --------------- --------------- --------------- ---------------   ---------------- ---------------- ---------------- ----------------" % (nameLen, "-"*nameLen))
            
            prev_site = site
            prev_seg  = seg    

    
        pmu_cfg_value = reg.read(SEG1.PE.PMU_CFG) & 0xFFFFFFFF
        pmu_cfgn_value = reg.read(SEG1.STG.PMU_CFGN) & 0xFFFFFFFF
        pmu_irng_value = reg.read(SEG1.PE.PMU_IRNG) & 0xFFFFFFFF

        pmu_fv_ref_value  = reg.read(SEG1.STG.PMU_FV_REF)  & 0xFFFFFFFF
        pmu_fi_ref_value  = reg.read(SEG1.STG.PMU_FI_REF)  & 0xFFFFFFFF
        pmu_vch_ref_value = reg.read(SEG1.STG.PMU_VCH_REF) & 0xFFFFFFFF
        pmu_vcl_ref_value = reg.read(SEG1.STG.PMU_VCL_REF) & 0xFFFFFFFF

        pmu_fv_cor_value  = reg.read(SEG1.STG.PMU_FV_COR)  & 0xFFFFFFFF
        pmu_fi_cor_value  = reg.read(SEG1.STG.PMU_FI_COR)  & 0xFFFFFFFF
        pmu_vch_cor_value = reg.read(SEG1.STG.PMU_VCH_COR) & 0xFFFFFFFF
        pmu_vcl_cor_value = reg.read(SEG1.STG.PMU_VCL_COR) & 0xFFFFFFFF

        print("%-*s%5s %2s %17s %7s %15s %15s %15s %15s   %16s %16s %16s %16s" % (
            nameLen, pin.name, pin.site,
            decode_PMU_CFGN(pmu_cfgn_value),
            decode_PMU_CFG(pmu_cfg_value),
            decode_PMU_IRNG(pmu_irng_value),
            decode_PMU_FV_REF(pmu_fv_ref_value),
            decode_PMU_FI_REF(pmu_fi_ref_value, pmu_irng_value),
            decode_PMU_VCH_REF(pmu_vch_ref_value),
            decode_PMU_VCL_REF(pmu_vcl_ref_value),
            decode_PMU_FV_COR(pmu_fv_cor_value),
            decode_PMU_FI_COR(pmu_fi_cor_value, pmu_irng_value),
            decode_PMU_VCH_COR(pmu_vch_cor_value),
            decode_PMU_VCL_COR(pmu_vcl_cor_value)))
        if cal == 1:
            dumpPpmuCalData (pin)
            display_header = True

    print("%-*s------------------------------------------------------------------------------------------------------------------------------------------------------------------------" % (nameLen, '-'*nameLen))
    print()

#--------------------------------------------------------------------------------------

def decode_gain(gain, gain_lsb):
    """format levels gain value for dumping"""
    fvalue = gain * gain_lsb
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_offset(value, value_lsb, offset):
    """format levels offset value for dumping (Note: value is 16-bit 2's complement (bit_16 is sign bit) with given value_lsb, offset"""
    value_2 = twos_comp(value, 17)
    ## print "value = %d (0x%08x), value_2 = %d (0x%08x)" % (value, value, value_2, value_2 & 0x1FFFF)
    fvalue = (value_2 * value_lsb) + offset
    return ("%4.4g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_cal_value(value, gain_lsb, offset_lsb, dac_offset):
    """format single cal value for dumping"""
    gain   = (value & SEG1.STG.PMU_CAL_GAIN) >> SEG1.STG.PMU_CAL_GAIN_OFFSET
    offset = (value & SEG1.STG.PMU_CAL_ISRC) >> SEG1.STG.PMU_CAL_ISRC_OFFSET
    return "0x%03x %05x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))

#--------------------------------------------------------------------------------------

def decode_fv_cal_value(value):
    """format fv single cal value for dumping"""
    gain_lsb   = 1.0 / (2**10)
    offset_lsb = SEG1.STG.PMU_FV_REF_VAL_LSB
    dac_offset = -1.4

    gain   = (value & SEG1.STG.PMU_CAL_GAIN) >> SEG1.STG.PMU_CAL_GAIN_OFFSET
    offset = (value & SEG1.STG.PMU_CAL_ISRC) >> SEG1.STG.PMU_CAL_ISRC_OFFSET
    return "0x%03x %05x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))

#--------------------------------------------------------------------------------------

def decode_fi_200uA_cal_value(value):
    """format single cal value for dumping"""
    gain_lsb   = 1.0 / (2**10)
    offset_lsb = 6.25e-9
    dac_offset = -204.8e-6

    gain   = (value & SEG1.STG.PMU_CAL_GAIN) >> SEG1.STG.PMU_CAL_GAIN_OFFSET
    offset = (value & SEG1.STG.PMU_CAL_ISRC) >> SEG1.STG.PMU_CAL_ISRC_OFFSET
    return "0x%03x %05x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))

#--------------------------------------------------------------------------------------

def decode_fi_2mA_cal_value(value):
    """format single cal value for dumping"""
    gain_lsb   = 1.0 / (2**10)
    offset_lsb = 62.5e-9
    dac_offset = -2.048e-3

    gain   = (value & SEG1.STG.PMU_CAL_GAIN) >> SEG1.STG.PMU_CAL_GAIN_OFFSET
    offset = (value & SEG1.STG.PMU_CAL_ISRC) >> SEG1.STG.PMU_CAL_ISRC_OFFSET
    return "0x%03x %05x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))

#--------------------------------------------------------------------------------------

def decode_fi_50mA_cal_value(value):
    """format single cal value for dumping"""
    gain_lsb   = 1.0 / (2**10)
    offset_lsb = 1.563e-6
    dac_offset = -51.28e-3

    gain   = (value & SEG1.STG.PMU_CAL_GAIN) >> SEG1.STG.PMU_CAL_GAIN_OFFSET
    offset = (value & SEG1.STG.PMU_CAL_ISRC) >> SEG1.STG.PMU_CAL_ISRC_OFFSET
    return "0x%03x %05x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))

#--------------------------------------------------------------------------------------

def dumpPpmuCalData (pin) :
    """dump the ppmu calibration table for given slot / resource"""
    slot = pin.slot
    resource = pin.resource
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
    ##print "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]")

    reg.write(SEG1.STG.PMU_CAL_P, 0)
    pmu_cal_buffer = reg.dmaRead(SEG1.STG.PMU_CAL, 258)
    pmu_cal_fv_buffer       = pmu_cal_buffer[  0: 64]
    pmu_cal_fi_200uA_buffer = pmu_cal_buffer[ 64:128]
    pmu_cal_fi_2mA_buffer   = pmu_cal_buffer[128:192]
    pmu_cal_fi_50mA_buffer  = pmu_cal_buffer[192:256]
    pmu_cal_vch_value       = pmu_cal_buffer[256]
    pmu_cal_vcl_value       = pmu_cal_buffer[257]

    print()
    print("           ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("           Calibration Table for SITE_%s, %3s" % (pin.site, pin.name))
    print("           ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("    Index                 FV (Gain, Offset)           FI 200uA (Gain, Offset)             FI 2mA (Gain, Offset)            FI 50mA (Gain, Offset)                VCH (Gain, Offset)                VCL (Gain, Offset)")
    print("    -----  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------")

    gain_lsb = 1.0 / (2**10)
    vch_vcl_lsb = 23.48e-3          # = ((6V to 0V) / 256)

    for ii in range(64) :
        pmu_fv_cal_value       = pmu_cal_fv_buffer[ii]       & 0xFFFFFFFF
        pmu_fi_200uA_cal_value = pmu_cal_fi_200uA_buffer[ii] & 0xFFFFFFFF
        pmu_fi_2mA_cal_value   = pmu_cal_fi_2mA_buffer[ii]   & 0xFFFFFFFF
        pmu_fi_50mA_cal_value  = pmu_cal_fi_50mA_buffer[ii]  & 0xFFFFFFFF
        print("    %5d  %30s  %30s  %30s  %30s" % (
            ii,
            decode_cal_value(pmu_fv_cal_value,       gain_lsb, SEG1.STG.PMU_FV_REF_VAL_LSB, -1.4),
            decode_cal_value(pmu_fi_200uA_cal_value, gain_lsb, 6.25e-9,                     -204.8e-6),
            decode_cal_value(pmu_fi_2mA_cal_value,   gain_lsb, 62.5e-9,                     -2.048e-3),
            decode_cal_value(pmu_fi_50mA_cal_value,  gain_lsb, 1.563e-6,                    -51.28e-3)), end=' ')
        if ii == 0:
            print("  %30s  %30s" % (
                decode_cal_value(pmu_cal_vch_value, gain_lsb, vch_vcl_lsb, 0),
                decode_cal_value(pmu_cal_vcl_value, gain_lsb, vch_vcl_lsb, -2)), end=' ')
        print()

    print("    -----  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------  --------------------------------")
    print()

#----------------------------------------------------------------------------------------
def dump(params):
    defaults = Params()
    
    defaults.update('opts', [])
    defaults.update(params)
    params = defaults
    global cal
    if 'cal' in params.opts:
        cal = 1
    dumpPpmu (params.pins)

################################################################################
#
def __init__():
    registry['dumpers']['ppmu'] = dump, 'Displays PPMU'
    registry['help']['dumpers']['ppmu'] =  """
        Syntax %s dump ppmu [-opts="options"]
        
        Optional Parameters:
            -cal        : To display CAL table for the ppmu
          
        Examples:
            %s dump ppmu -slot=12 -pins=0:2 -site=1
            %s dump ppmu -slot=12 -pins=0:2 -site=1 -opts="-cal"
            
""" %  tuple([(os.path.basename(sys.argv[0]))]*3)

__init__()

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
    print("Command: %s -slot=%d -st_tch=%d -sp_tch=%d -cal(%d)" % (os.path.basename(__file__), slot, start_tch, stop_tch, cal))
    print()
    
    pins = Pins.generate(slots = slot, channels = list(range(start_tch, stop_tch)))
    
    dumpPpmu (pins)
    
    sys.exit()

#--------------------------------------------------------------------------------------
if __name__ == '__main__':
    main()

