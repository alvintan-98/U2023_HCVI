#!/usr/bin/python3
import os, sys, time
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from MultiWave import *
from InstrGeneric import TesterBus

#------------------------------------------------------------------------------
slot = 9
start_tch = 0
stop_tch = 7
cal = 0
v50 = 0
debug = 0

usage = """DumpPpmu:
    
Usage: DumpPpmu.py [-slot=n] [-st_tch=n] [-sp_tch=n] [-cal] [-v50[=n]] [-debug]

This script dumps the Multiwave PPMU information

Optional Parameters:
  -slot=n   : Slot to display (0..63), default = 9
  -st_tch=n : TCH start (0..7), default = 0
  -sp_tch=n : TCH stop  (0..7), default = 7
  -cal      : To display CAL table for the ppmu
  -v50      : To display V50+ information (detail level 1)
  -v50=n    : To display V50+ information (0..2), default = 0
              detail levels:
                0 = no V50+ display
                1 = display V50+ information on the PMU used
                2 = display V50+ information on all 4 PMUs
  -debug    : To print additional debug information
"""

#------------------------------------------------------------------------------
# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global cal
    global v50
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
            elif cmd == "-v50": v50 = 1
            elif cmd == "-debug": debug = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-st_tch"):
            start_tch = int(asplit[1])    # st_tch is always decimal (Base10)
            if ((start_tch < 0) or (start_tch > 7)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch > 7)) :
                err = 1
        elif cmd == "-cal":
            cal = int(asplit[1])          # cal is always decimal (Base10)
            if cal < 0 or cal > 1:
                err = 1
        elif cmd == "-v50":
            v50 = int(asplit[1])          # v50 is always decimal (Base10)
            if v50 < 0 or v50 > 2:
                err = 1
        elif cmd == "-debug":
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#------------------------------------------------------------------------------
# channel         0           1           2           3 = mask
addrOffset = 0x00040000, 0x00048000, 0x00050000, 0x00058000
def decodeAddr(channel, address):
    #addrOffset[channel] takes precedence over existing selection in address
    return address & ~addrOffset[3] | addrOffset[channel]

#------------------------------------------------------------------------------
def twos_comp(val, bits):
    """compute the 2's compliment of int value val"""
    if( (val&(1<<(bits-1))) != 0 ):
        val = val - (1<<bits)
    return val

#------------------------------------------------------------------------------
def straight_binary(value, mask, lsb) :
    fvalue = ((value & mask) * lsb[1]) + lsb[0];
    return ("%4.4g" % fvalue)

#------------------------------------------------------------------------------
def decode_val_32(value, lsb):
    """format value for dumping (Note: value is 32-bit 2's complement (bit_31 is sign bit) with given lsb"""
    value_2 = twos_comp(value, 32)
    ## print "value = %d (0x%08x), value_2 = %d (0x%08x)" % (value, value, value_2, value_2 & 0xFFFFFFFF)
    fvalue = (value_2 * lsb[1]) + lsb[0]
    return ("%4.4g" % fvalue)

#------------------------------------------------------------------------------
def decode_PMU_CFGF(pmu_cfg_value) :
    # same bitfields for dac & adc
    pmu_cfg_ena = (pmu_cfg_value & DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_ENA) >> DMD.MW_IC.IC_DAC_PMU_CTRL_IC_DAC_PMU_CTRL_ENA_OFFSET
    pmu_cfg_fmode = (pmu_cfg_value & DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE) >> DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_MODE_OFFSET
    return "%3s %2s" % ("ena" if (pmu_cfg_ena == 0xE) else "dis",
                        "FV" if (pmu_cfg_fmode == 4) else "FI")

#------------------------------------------------------------------------------
def decode_PMU_CFGM(isAdc, pmu_cfg_value) :
    pmu_cfg_mmode = pmu_cfg_value & (DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE if isAdc else DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE)
#    if isAdc:
#        pmu_cfg_mmode = (pmu_cfg_value & DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE) >> DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE_OFFSET
#    else:
#        pmu_cfg_mmode = (pmu_cfg_value & DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE) >> DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE_OFFSET
    return "%2s" % ("MV" if pmu_cfg_mmode else "MI")

#------------------------------------------------------------------------------
def decode_PMU_Kelvin_Sense(isAdc, pmu_ksense_value) :
    pmu_kelvin_sense = pmu_ksense_value & (DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_SENSE if isAdc else DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_SENSE)
    return "%3s" % ("ext" if pmu_kelvin_sense else "int")

#------------------------------------------------------------------------------
def decode_PMU_MV_RANGE(isAdc, pmu_mv_range_value) :
    pmu_mv_range = pmu_mv_range_value & (DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE if isAdc else DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE)
    return "%4s" % ("HALF" if pmu_mv_range else "FULL")

#------------------------------------------------------------------------------
def decode_PMU_IRNG(pmu_irng_value) :
    # same bitfields for dac & adc
    pmu_irng_rng = (pmu_irng_value & DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE) >> DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET
    if   pmu_irng_rng <= 1:  # 2uA
        return "2uA"
    elif pmu_irng_rng == 2: # 20uA
        return "20uA"
    elif pmu_irng_rng == 3: # 200uA
        return "200uA"
    elif pmu_irng_rng == 4: # 2mA
        return "2mA"
    elif pmu_irng_rng == 5: # 25mA
        return "25mA"
    return "?%04x" % pmu_irng_rng

#------------------------------------------------------------------------------
MASK_16BITS = 0xFFFF
V_LSB = (-5.0, 20.0 / 65535.0)
def decode_PMU_FV(pmu_fv_ref_value) :
    # same bitfields for dac & adc
    pmu_fv_ref_val = (pmu_fv_ref_value & DMD.MW_IC.IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE) >> DMD.MW_IC.IC_ADC_PMU_VFORCE_IC_ADC_PMU_VFORCE_OFFSET
    return "%10s(%04x)" % (straight_binary(pmu_fv_ref_val, MASK_16BITS, V_LSB), pmu_fv_ref_val)

#------------------------------------------------------------------------------
I_LSB_2UA   = (-0x8000,  2e-6 * 20.2 / 18.0 / 32767.0)
I_LSB_20UA  = (-0x8000,  2e-5 * 20.2 / 18.0 / 32767.0)
I_LSB_200UA = (-0x8000,  2e-4 * 20.2 / 18.0 / 32767.0)
I_LSB_2MA   = (-0x8000,  2e-3 * 20.2 / 18.0 / 32767.0)
I_LSB_25MA  = (-0x8000, 25e-3 * 20.2 / 18.0 / 32767.0)
def decode_PMU_FI(pmu_fi_ref_value, pmu_irng_value) :
    pmu_fi_ref_val = (pmu_fi_ref_value & DMD.MW_IC.IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE) >> DMD.MW_IC.IC_ADC_PMU_IFORCE_IC_ADC_PMU_IFORCE_OFFSET
    pmu_irng_rng = (pmu_irng_value & DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE) >> DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET
    if   pmu_irng_rng <= 1:  # 2uA
        lsb = I_LSB_2UA
    elif pmu_irng_rng == 2: # 20uA
        lsb = I_LSB_20UA
    elif pmu_irng_rng == 3: # 200uA
        lsb = I_LSB_200UA
    elif pmu_irng_rng == 4: # 2mA
        lsb = I_LSB_2MA
    elif pmu_irng_rng == 5: # 25mA
        lsb = I_LSB_25MA
    else:
        return "Unknown IRange(%0x3)" % (pmu_irng_rng)
    return "%10s(%04x)" % (straight_binary(pmu_fi_ref_val, MASK_16BITS, lsb), pmu_fi_ref_val)

#------------------------------------------------------------------------------
def decode_PMU_STATUS(pmu_status_value) :
    # same bitfields for dac & adc
    pmu_status_busy = pmu_status_value & DMD.MW_IC.IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_BUSY
    pmu_status_underflow = pmu_status_value & DMD.MW_IC.IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_UNDERFLOW
    pmu_status_overflow = pmu_status_value & DMD.MW_IC.IC_ADC_PMU_STATUS_IC_ADC_PMU_STATUS_OVERFLOW
    return "%5s %5s %4s" % ("busy" if pmu_status_busy else "ready",
                            "under" if pmu_status_underflow else "norm",
                            "over"  if pmu_status_overflow  else "norm")

#------------------------------------------------------------------------------
IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_LSB = (0.0, 1e8 / 0x100000000 / 1e3) # in KHz
def decode_PMU_SAMPLE_FREQ(pmu_freq_value) :
    # same bitfields for dac & adc
    pmu_freq_val = (pmu_freq_value & DMD.MW_IC.IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ) >> DMD.MW_IC.IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_OFFSET
    return "%5sKHz(%08x)" % (straight_binary(pmu_freq_val, 0xFFFFFFFF, IC_ADC_PMU_SAMPLE_FREQ_IC_ADC_PMU_SAMPLE_FREQ_LSB), pmu_freq_val)

#------------------------------------------------------------------------------
def decode_PMU_SAMPLE_COUNT(pmu_count_value) :
    # same bitfields for dac & adc
    pmu_count_val = (pmu_count_value & DMD.MW_IC.IC_ADC_PMU_SAMPLE_COUNT) >> DMD.MW_IC.IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_OFFSET
    return "%5s(%04x)" % (pmu_count_val, pmu_count_val)

#------------------------------------------------------------------------------
def decode_PMU_CAPTURE(isAdc, pmu_data_value, pmu_cfg_value, pmu_ctrl_value, pmu_count_value) :
    pmu_data_val = (pmu_data_value & DMD.MW_IC.IC_ADC_PMU_DATA) >> DMD.MW_IC.IC_ADC_PMU_DATA_IC_ADC_PMU_DATA_OFFSET
    pmu_cfg_mmode = pmu_cfg_value & (DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_MODE if isAdc else DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_MODE)
    if pmu_cfg_mmode: # MV
        pmu_mv_range = pmu_cfg_value & (DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_ADC_MEAS_RANGE if isAdc else DMD.MW_IC.IC_AC_PMU_DAC_CTRL_IC_AC_PMU_DAC_CTRL_PMU_DAC_MEAS_RANGE)
        pmu_data_fval = decode_val_32(pmu_data_val, (5.0, 10.0 / 0.953 / 32768.0 / 2048.0))
        if pmu_mv_range: # HALF
            pmu_data_fval /= 2.0

    else: #MI
        pmu_count_val = (pmu_count_value & DMD.MW_IC.IC_ADC_PMU_SAMPLE_COUNT) >> DMD.MW_IC.IC_ADC_PMU_SAMPLE_COUNT_IC_ADC_PMU_SAMPLE_COUNT_OFFSET
        if pmu_count_val == 0:
            pmu_count_val = 1
        pmu_irng_rng = (pmu_ctrl_value & DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE) >> DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET
        if   pmu_irng_rng <= 1:  # 2uA
            irng = 2e-6
        elif pmu_irng_rng == 2: # 20uA
            irng = 2e-5
        elif pmu_irng_rng == 3: # 200uA
            irng = 2e-4
        elif pmu_irng_rng == 4: # 2mA
            irng = 2e-3
        elif pmu_irng_rng == 5: # 25mA
            irng = 25e-3
        else:
            return "Unknown IRange(%0x3)" % (pmu_irng_rng)
        pmu_data_fval = decode_val_32(pmu_data_val, (0.0, irng / -0.953 / 32768.0 / pmu_count_val))
    return "%8s(%04x)" % (pmu_data_fval, pmu_data_val)

#------------------------------------------------------------------------------
def dumpPpmu(slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    global cal
    global v50

    isV50 = (int(TesterBus.Resource("Slot"+str(slot)).getInstrument().getModule("MULTIWAVE").getInstrId().getVariation()) >= 50)
    if True or TesterBus.isSimMode() :
        isV50 = True
    #print "v=", TesterBus.Resource("Slot"+str(slot)).getInstrument().getModule("MULTIWAVE").getInstrId().getVariation(), isV50
    rsrcSlot = TesterBus.Resource("Slot"+str(slot))
#    print rsrcSlot.display()
#    for ii in range(rsrcSlot.getNumResourceItems()):
#        print TesterBus.Resource("Slot"+str(slot)+"["+str(ii)+"]").display()

    # order of testerbus slot resource is [AWGxxP, AWGxxN, DIGxxP, DIGxxN]
    # which corresponds to dmd resource 0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7

    display_header = True
    resource = start_tch
    while resource <= stop_tch :
        tbRsrc = TesterBus.Resource("Slot"+str(slot)+"["+str(resource<<1)+"]")
        reg.setResource(tbRsrc)
        channel = resource>>1
#        print "Resource=%d(%s) channel=%d" % (resource, tbRsrc.display(), channel)

        if display_header:
            display_header = False
            print()
            print("------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
            print("Slot: %3d (! indicates error)     Ranges      Force Values                       Clamp Voltage Values              Capture          Measure Status   Measure Sample" % (slot))
            print("------------------  ------------  ----------  --------------------------------- ---------------------------------  ---------------- ---------------- -------------------------------------------")
            print("Resource            E/D Mode  KS  MVRng IRng        FV  ( Hex)       FI  ( Hex)   CV_NEG  ( Hex)   CV_POS  ( Hex)      Data  ( Hex)          Flow      Freq  (     Hex) Count( Hex) Actual( Hex)")
            print("------------------  ------------  ---- -----  ---------------- ---------------- ---------------- ----------------  ---------------- ---------------- ------------------ ----------- ------------")

        isAdc = resource % 2
        ic_ac_pmu_dac_value = reg.read(decodeAddr(channel, DMD.MW_IC.IC_AC_PMU_DAC_CTRL)) & 0xFFFFFFFF
        pmu_ctrl_value      = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_CTRL    if isAdc else DMD.MW_IC.IC_DAC_PMU_CTRL   )) & 0xFFFFFFFF
        pmu_fv_ref_value    = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_VFORCE  if isAdc else DMD.MW_IC.IC_DAC_PMU_VFORCE )) & 0xFFFFFFFF
        pmu_fi_ref_value    = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_IFORCE  if isAdc else DMD.MW_IC.IC_DAC_PMU_IFORCE )) & 0xFFFFFFFF
        pmu_cv_neg_value    = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_CLAMP_N if isAdc else DMD.MW_IC.IC_DAC_PMU_CLAMP_N)) & 0xFFFFFFFF
        pmu_cv_pos_value    = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_CLAMP_P if isAdc else DMD.MW_IC.IC_DAC_PMU_CLAMP_P)) & 0xFFFFFFFF

        pmu_status_value    = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_STATUS              if isAdc else DMD.MW_IC.IC_DAC_PMU_STATUS)) & 0xFFFFFFFF
        pmu_freq_value      = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_SAMPLE_FREQ         if isAdc else DMD.MW_IC.IC_DAC_PMU_SAMPLE_FREQ)) & 0xFFFFFFFF
        pmu_count_value     = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_SAMPLE_COUNT        if isAdc else DMD.MW_IC.IC_DAC_PMU_SAMPLE_COUNT)) & 0xFFFFFFFF
        pmu_act_count_value = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_ACTUAL_SAMPLE_COUNT if isAdc else DMD.MW_IC.IC_DAC_PMU_ACTUAL_SAMPLE_COUNT)) & 0xFFFFFFFF
        pmu_data_value      = reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_DATA                if isAdc else DMD.MW_IC.IC_DAC_PMU_DATA)) & 0xFFFFFFFF

        #      rsrc        config       ranges   FV   FI   CVN  CVP   M    stat Freq cnt   act
        print("%1d %14s/N  %6s%2s %3s  %4s %5s  %16s %16s %16s %16s  %16s %15s %18s %11s  %11s" % (
            resource, tbRsrc.getName(),
            decode_PMU_CFGF(pmu_ctrl_value),
            decode_PMU_CFGM(isAdc, ic_ac_pmu_dac_value),
            decode_PMU_Kelvin_Sense(isAdc, ic_ac_pmu_dac_value),
            decode_PMU_MV_RANGE(isAdc, ic_ac_pmu_dac_value),
            decode_PMU_IRNG(pmu_ctrl_value),
            decode_PMU_FV(pmu_fv_ref_value),
            decode_PMU_FI(pmu_fi_ref_value, pmu_ctrl_value),
            decode_PMU_FV(pmu_cv_neg_value),
            decode_PMU_FV(pmu_cv_pos_value),
            decode_PMU_CAPTURE(isAdc, pmu_data_value, ic_ac_pmu_dac_value, pmu_ctrl_value, pmu_count_value),
            decode_PMU_STATUS(pmu_status_value),
            decode_PMU_SAMPLE_FREQ(pmu_freq_value),
            decode_PMU_SAMPLE_COUNT(pmu_count_value),
            decode_PMU_SAMPLE_COUNT(pmu_act_count_value)))

        if isV50 :
            dumpDacAd5522(reg, channel, isAdc, pmu_ctrl_value)

        if cal == 1:
            print("------------------  ------------  ---- -----  ---------------- ---------------- ---------------- ----------------  ---------------- ---------------- ------------------ ----------- ------------")
            dumpPpmuCalData(slot, resource, tbRsrc)
            display_header = True
        if v50 >= 1 and isV50 :
            if cal == 0:
                print("------------------  ------------  ---- -----  ---------------- ---------------- ---------------- ----------------  ---------------- ---------------- ------------------ ----------- ------------")
            dumpPpmuV50(slot, resource, tbRsrc, reg, isAdc)
            display_header = True
        resource = resource + 1

    if cal == 0 and v50 == 0:
        print("------------------  ------------  ---- -----  ---------------- ---------------- ---------------- ----------------  ---------------- ---------------- ------------------ ----------- ------------")
    print()

#------------------------------------------------------------------------------
def read_DAC_AD5522(reg, channel, address) :
    reg.write(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RD), address)
    time.sleep(20e-6)
    dbgDatAddr = decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_DAT)
    value = reg.read(dbgDatAddr) & 0xFFFFFFFF
    if TesterBus.isSimMode() :
        value = DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV
    # poll max 10 times for valid data
    maxLoop = 10
    while (maxLoop > 0 and
           (value & (DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE | DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV)) != DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV) :
        time.sleep(2e-6)
        value = reg.read(dbgDatAddr) & 0xFFFFFFFF
        maxLoop -= 1
#    if  :
#        print "Error in read_DAC_AD5522 for address %08x : timeout waiting for valid data %08x" % (address, value)
         # if error, return all 32 bits

    return value

#------------------------------------------------------------------------------
def decode_PMU_FVc(value) :
    # same bitfields for dac & adc
    val = (value & MASK_16BITS) >> DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET
    isValid = (value & (DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE | DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV)) == DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV
    return "%10s%1s%04x%1s" % (straight_binary(val, MASK_16BITS, V_LSB),
                               '(' if isValid else '!', val, ')' if isValid else '!')

#------------------------------------------------------------------------------
def decode_PMU_FIc(value, pmu_irng_value) :
    val = (value & MASK_16BITS) >> DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET
    isValid = (value & (DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE | DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV)) == DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV
    pmu_irng_rng = (pmu_irng_value & DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE) >> DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET
    if   pmu_irng_rng <= 1:  # 2uA
        lsb = I_LSB_2UA
    elif pmu_irng_rng == 2: # 20uA
        lsb = I_LSB_20UA
    elif pmu_irng_rng == 3: # 200uA
        lsb = I_LSB_200UA
    elif pmu_irng_rng == 4: # 2mA
        lsb = I_LSB_2MA
    elif pmu_irng_rng == 5: # 25mA
        lsb = I_LSB_25MA
    else:
        return "Unknown IRange(%0x3)" % (pmu_irng_rng)
    return "%10s%1s%04x%1s" % (straight_binary(val, MASK_16BITS, lsb),
                               '(' if isValid else '!', val, ')' if isValid else '!')

#------------------------------------------------------------------------------
def dumpDacAd5522(reg, channel, isAdc, pmu_ctrl_value) :
    #            pmu0        pmu1        pmu2        pmu3
    pmuAddr = 0x01000000, 0x02000000, 0x04000000, 0x08000000
    pmu = 3 if isAdc else 0

    x1_fv_value = read_DAC_AD5522(reg, channel, 0x10CD0000 | pmuAddr[pmu]) # & 0xFFFFFFFF
    InvalidIrange = ""
    pmu_irng_rng = (pmu_ctrl_value & DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE) >> DMD.MW_IC.IC_ADC_PMU_CTRL_IC_ADC_PMU_CTRL_RANGE_OFFSET
    if   pmu_irng_rng <= 1:  # 2uA
        x1_fi_value = read_DAC_AD5522(reg, channel, 0x10C80000 | pmuAddr[pmu])
    elif pmu_irng_rng == 2: # 20uA
        x1_fi_value = read_DAC_AD5522(reg, channel, 0x10C90000 | pmuAddr[pmu])
    elif pmu_irng_rng == 3: # 200uA
        x1_fi_value = read_DAC_AD5522(reg, channel, 0x10CA0000 | pmuAddr[pmu])
    elif pmu_irng_rng == 4: # 2mA
        x1_fi_value = read_DAC_AD5522(reg, channel, 0x10CB0000 | pmuAddr[pmu])
    elif pmu_irng_rng == 5: # 25mA
        x1_fi_value = read_DAC_AD5522(reg, channel, 0x10CC0000 | pmuAddr[pmu])
    else:
        InvalidIrange = "Unknown IRange(%0x3)" % (pmu_irng_rng)
    x1_cvn_value = read_DAC_AD5522(reg, channel, 0x10D50000 | pmuAddr[pmu])
    x1_cvp_value = read_DAC_AD5522(reg, channel, 0x10DD0000 | pmuAddr[pmu])
    x1_cin_value = read_DAC_AD5522(reg, channel, 0x10D40000 | pmuAddr[pmu])
    x1_cip_value = read_DAC_AD5522(reg, channel, 0x10DC0000 | pmuAddr[pmu])

    if TesterBus.isSimMode() : # negative test
        x1_cip_value |= DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE

    print("   X1 Cal Corrected Values (FV FI CVnp CInp)  %16s %16s %16s %16s  %16s %16s" % (
        decode_PMU_FVc(x1_fv_value),
        InvalidIrange if InvalidIrange != "" else decode_PMU_FIc(x1_fi_value, pmu_ctrl_value),
        decode_PMU_FVc(x1_cvn_value),
        decode_PMU_FVc(x1_cvp_value),
        decode_PMU_FIc(x1_cin_value, pmu_ctrl_value),
        decode_PMU_FIc(x1_cip_value, pmu_ctrl_value)))

#------------------------------------------------------------------------------
def decode_gain(gain, gain_lsb):
    """format levels gain value for dumping"""
    fvalue = gain * gain_lsb
    return ("%4.4g" % fvalue)

#------------------------------------------------------------------------------
def decode_offset(value, value_lsb, offset):
    """format levels offset value for dumping (Note: value is 16-bit 2's complement (bit_16 is sign bit) with given value_lsb, offset"""
    value_2 = twos_comp(value, 17)
    #print "value = %d (0x%08x), value_2 = %d (0x%08x)" % (value, value, value_2, value_2 & 0x1FFFF)
    fvalue = (value_2 * value_lsb) + offset
    return ("%4.4g" % fvalue)

#------------------------------------------------------------------------------
def decode_cal_value(coeffs, lsb):
    """format single current cal value for dumping"""
    return "0x%03x, 0x%03x (%10s, %10s)" % (coeffs[0], coeffs[1], decode_val_32(coeffs[0], lsb), decode_val_32(coeffs[1], lsb))

#------------------------------------------------------------------------------
def dumpPpmuCalData(slot, resource, tbRsrc) :
    """dump the ppmu calibration table for given slot / resource"""
    reg = TesterBus.Register()
    reg.setResource(tbRsrc)
    channel = resource>>1

    ranges = "2uA", "20uA", "200uA", "2mA", "25mA", "15V", "CVN", "CVP"
    iranges = 2e-6, 2e-5, 2e-4, 2e-3, 25e-3
    isAdc = resource % 2
    isAdc_offset = 0x20 if isAdc else 0
    adrOffset = 0
    pmu_cal_f = [] # contains [ranges[0:8]](offset, gain)
    pmu_cal_m = [] # contains [ranges[0:6]](offset, gain)
    for rng in ranges:
        pmu_cal_f.append((((reg.read(decodeAddr(channel, adrOffset + isAdc_offset + DMD.MW_IC.IC_PMU_OFFSET_CAL)) & 0xFFFFFFFF) >> DMD.MW_IC.IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL_OFFSET) & DMD.MW_IC.IC_PMU_OFFSET_CAL_IC_PMU_OFFSET_CAL,
                          ((reg.read(decodeAddr(channel, adrOffset + isAdc_offset + DMD.MW_IC.IC_PMU_GAIN_CAL  )) & 0xFFFFFFFF) >> DMD.MW_IC.IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL_OFFSET    ) & DMD.MW_IC.IC_PMU_GAIN_CAL_IC_PMU_GAIN_CAL))
        if (adrOffset < 0x4 * 6) :
            pmu_cal_m.append((((reg.read(decodeAddr(channel, adrOffset + (DMD.MW_IC.IC_ADC_PMU_MEAS_OFFSET_CAL if isAdc else DMD.MW_IC.IC_DAC_PMU_MEAS_OFFSET_CAL))) & 0xFFFFFFFF) >> DMD.MW_IC.IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL_OFFSET) & DMD.MW_IC.IC_ADC_PMU_MEAS_OFFSET_CAL_IC_ADC_PMU_MEAS_OFFSET_CAL,
                              ((reg.read(decodeAddr(channel, adrOffset + (DMD.MW_IC.IC_ADC_PMU_MEAS_GAIN_CAL   if isAdc else DMD.MW_IC.IC_DAC_PMU_MEAS_GAIN_CAL  ))) & 0xFFFFFFFF) >> DMD.MW_IC.IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL_OFFSET    ) & DMD.MW_IC.IC_ADC_PMU_MEAS_GAIN_CAL_IC_ADC_PMU_MEAS_GAIN_CAL))
        adrOffset += 0x4

#    for ii in range(2) :
##        adrOffset = 0
##        isAdc_offset = 0x20 if ii else 0
##        for rng in ranges:
##            print "%d fo=%08X fg=%08X" % (ii,adrOffset + isAdc_offset + DMD.MW_IC.IC_PMU_OFFSET_CAL, adrOffset + isAdc_offset + DMD.MW_IC.IC_PMU_GAIN_CAL)
##            adrOffset += 0x4

##    for ii in range(2) :
##        adrOffset = 0
##        isAdc_offset = 0x20 if ii else 0
##        for rng in ranges:
##            if (adrOffset < 0x4 * 6) :
##                print "%d mo=%08X mg=%08X" % (ii,
##                                              adrOffset + (DMD.MW_IC.IC_ADC_PMU_MEAS_OFFSET_CAL if ii else DMD.MW_IC.IC_DAC_PMU_MEAS_OFFSET_CAL),
##                                              adrOffset + (DMD.MW_IC.IC_ADC_PMU_MEAS_GAIN_CAL   if ii else DMD.MW_IC.IC_DAC_PMU_MEAS_GAIN_CAL  ))
##            adrOffset += 0x4

#    print ranges
#    print pmu_cal_f
#    print pmu_cal_m

# FI 2uA 20uA 200uA 2mA 25mA FV(15V) CVP CVN
# MI 2uA 20uA 200uA 2mA 25mA MV(15V) Res(erved,istor?)
# RLY Cal Sense

#cal: FV MV o/g fval = ival * V_LSB[1]  bin/2's comp?
#cal: FI MI o/g fval = ival * -lsb(=irng/0x8000)  bin/2's comp?
    print("  -----------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("  Calibration Table for Slot: %3d, Resource: %3d %14s/N" % (slot, resource, tbRsrc.getName()))
    print("  Range  Force (Offset, Gain)                   Measure (Offset, Gain)                 Clamp Negative (Offset, Gain)          Clamp Positive (Offset, Gain)")
    print("  -----  -------------------------------------  -------------------------------------  -------------------------------------  -------------------------------------")
    print("  %5s  %34s  %34s  %34s  %34s" % (
        ranges[5],
        decode_cal_value(pmu_cal_f[5], V_LSB),
        decode_cal_value(pmu_cal_m[5], V_LSB),
        decode_cal_value(pmu_cal_f[6], V_LSB),
        decode_cal_value(pmu_cal_f[7], V_LSB)))
    idx = 0
    for irange in iranges:
        lsb = (0.0, irange / -32768.0)
        print("  %5s  %34s  %34s" % (
            ranges[idx],
            decode_cal_value(pmu_cal_f[idx], lsb),
            decode_cal_value(pmu_cal_m[idx], lsb)))
        idx += 1

    print("  -----  -------------------------------------  -------------------------------------  -------------------------------------  -------------------------------------")

#------------------------------------------------------------------------------
def decode_AD5522_REG(msg, value):
    """format AD5522 register value for dumping"""
    isBusy  = value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE
    isValid = value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV
    return "%1s0x%08x %s Register %s%s" % (
        '!' if (isBusy or not isValid) else ' ',
        value, msg,
        "busy, " if (isBusy) else "",
        "valid" if (isValid) else "not valid")

def decode_AD5522_XO(value):
    """format AD5522 X Offset value for dumping"""
    val = (value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT) >> DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET
    ival = val & MASK_16BITS
    isBusy  = value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE
    isValid = value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV
    return "%1s0x%04x (%10s) %s%s, address=0x%03x" % (
        '!' if (isBusy or not isValid) else ' ',
        ival, ival,
        "busy, " if (isBusy) else "",
        "valid" if (isValid) else "not valid",
        val >> 16)

def decode_AD5522_X1(value, lsb):
    """format X1 for dumping"""
    val = (value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT) >> DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET
    ival = val & MASK_16BITS
    isBusy  = value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE
    isValid = value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV
    return "%1s0x%04x (%10s) %s%s, address=0x%03x" % (
        '!' if (isBusy or not isValid) else ' ',
        ival,
        straight_binary(ival, MASK_16BITS, lsb),
        "busy, " if (isBusy) else "",
        "valid" if (isValid) else "not valid",
        val >> 16)

def decode_AD5522_CM(coeffs, lsb):
    """format range adjust coeffs for dumping"""
    coeff = ((coeffs[0] & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT) >> DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET,
             (coeffs[1] & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT) >> DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET)
    isBusy  = (coeffs[0] & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE,
               coeffs[1] & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE)
    isValid = (coeffs[0] & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV,
               coeffs[1] & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV)

    busyStr = ""
    if isBusy != (0,0):
        busyStr = "(%s, %s), " % ("busy" if (isBusy[0]) else "", "busy" if (isBusy[1]) else "")
    return "(%1s0x%04x, %1s0x%04x) (%10s, %10s) (C=Offset, M=Gain), %s(%s, %s), address=(0x%03x, 0x%03x)" % (
        '!' if (isBusy[0] or not isValid[0]) else ' ', coeff[0] & MASK_16BITS,
        '!' if (isBusy[1] or not isValid[1]) else ' ', coeff[1] & MASK_16BITS,
        straight_binary(coeff[0], MASK_16BITS, lsb), straight_binary(coeff[1], MASK_16BITS, lsb),
        busyStr,
        "valid" if (isValid[0]) else "not valid",
        "valid" if (isValid[1]) else "not valid",
        coeff[0] >> 16, coeff[1] >> 16)

def decode_DBG_CSR(val):
    """format IC_PMU_DBG_CSR value for dumping"""
    return "0x%08x Dirty_MC=%1d Dirty_SCR=%1d Serial Link=%-s9" % (
        val,
        val & DMD.MW_IC.IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_MC,
        val & DMD.MW_IC.IC_PMU_DBG_CSR_IC_PMU_DBG_DIRTY_SCR,
        "active" if val & DMD.MW_IC.IC_PMU_DBG_CSR_IC_PMU_DBG_ACTIVE else "inactive")

def decode_DBG_SCR(val):
    """format IC_PMU_DBG_SCR value for dumping"""
    return "0x%08x %s" % (
        val,
        "System Control Register")

def decode_DBG_CNTR(val):
    """format IC_PMU_DBG_PMUCNTR value for dumping"""
    return "0x%08x LatchedAlarm=%1d Compare%1s CPOLH=%1d Sys_Sense=%-7s Sys_Force=%-4s FIN=%3s CHEN=%-7s" % (
        val,
        val & 0x40,
        "V" if val & 0x80 else "I",
        val & 0x100,
        "MEASVHx" if val & 0x400 else "Hi-Z",
        "FOHx" if val & 0x800 else "Hi-Z",
        "DAC" if val & 0x1000 else "GND",
        "enable" if val & 0x1000 else "disable")

#------------------------------------------------------------------------------
def decode_PMU_START_DLY(dly) :
    # same bitfields for dac & adc
    dly_val = (dly & DMD.MW_IC.IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY) >> DMD.MW_IC.IC_ADC_PMU_START_DLY_IC_ADC_PMU_START_DLY_DLY_OFFSET
    return "0x%03x (%3us)" % (dly_val, dly_val)

#------------------------------------------------------------------------------
def dumpPpmuV50(slot, resource, tbRsrc, reg, isAdc) :
    """dump the V50 ppmu debug registers for given slot / resource"""

    channel = resource>>1
    regValues = []
    # skip meaningless (or fixed val) dump for:
    # IC_PMU_DBG_RD, IC_PMU_DBG_DAT, IC_PMU_DBG_WRREQ,
    # IC_PMU_DBG_GO_CLMP_V, IC_PMU_DBG_GO_CLMP_IOTH,
    # IC_PMU_DBG_GO_FRC_V, IC_PMU_DBG_GO_FRC_I2UA, IC_PMU_DBG_GO_FRC_IOTH,
    # IC_PMU_DBG_OFFSET_DAC
    regValues.append(("AD5522_SYSTEM_CTRL" , decode_AD5522_REG("System Control", read_DAC_AD5522(reg, channel, 0x10000000) & 0xFFFFFFFF)))

    #            pmu0        pmu1        pmu2        pmu3
    pmuAddr = 0x01000000, 0x02000000, 0x04000000, 0x08000000
    pmus = []
    if v50 == 2 :
        pmus.append(0)
        pmus.append(1)
        pmus.append(2)
        pmus.append(3)
    else :
        pmus.append(3 if isAdc else 0)

    for pmu in pmus :
        channel_value   = read_DAC_AD5522(reg, channel, 0x10000000 | pmuAddr[pmu]) # & 0xFFFFFFFF
        x_offset_value  = read_DAC_AD5522(reg, channel, 0x10C00000 | pmuAddr[pmu]) # & 0xFFFFFFFF
        x1_fv_value     = read_DAC_AD5522(reg, channel, 0x10CD0000 | pmuAddr[pmu]) # & 0xFFFFFFFF
        x1_fi2u_value   = read_DAC_AD5522(reg, channel, 0x10C80000 | pmuAddr[pmu])
        x1_fi20u_value  = read_DAC_AD5522(reg, channel, 0x10C90000 | pmuAddr[pmu])
        x1_fi200u_value = read_DAC_AD5522(reg, channel, 0x10CA0000 | pmuAddr[pmu])
        x1_fi2m_value   = read_DAC_AD5522(reg, channel, 0x10CB0000 | pmuAddr[pmu])
        x1_fi25m_value  = read_DAC_AD5522(reg, channel, 0x10CC0000 | pmuAddr[pmu])
        x1_cvn_value    = read_DAC_AD5522(reg, channel, 0x10D50000 | pmuAddr[pmu])
        x1_cvp_value    = read_DAC_AD5522(reg, channel, 0x10DD0000 | pmuAddr[pmu])
        x1_cin_value    = read_DAC_AD5522(reg, channel, 0x10D40000 | pmuAddr[pmu])
        x1_cip_value    = read_DAC_AD5522(reg, channel, 0x10DC0000 | pmuAddr[pmu])
        fv_coeffs       = (read_DAC_AD5522(reg, channel, 0x108D0000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x104D0000 | pmuAddr[pmu]))
        fi2u_coeffs     = (read_DAC_AD5522(reg, channel, 0x10880000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x10480000 | pmuAddr[pmu]))
        fi20u_coeffs    = (read_DAC_AD5522(reg, channel, 0x10890000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x10490000 | pmuAddr[pmu]))
        fi200u_coeffs   = (read_DAC_AD5522(reg, channel, 0x108A0000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x104A0000 | pmuAddr[pmu]))
        fi2m_coeffs     = (read_DAC_AD5522(reg, channel, 0x108B0000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x104B0000 | pmuAddr[pmu]))
        fi25m_coeffs    = (read_DAC_AD5522(reg, channel, 0x108C0000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x104C0000 | pmuAddr[pmu]))
        cvn_coeffs      = (read_DAC_AD5522(reg, channel, 0x10950000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x10550000 | pmuAddr[pmu]))
        cvp_coeffs      = (read_DAC_AD5522(reg, channel, 0x109D0000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x105D0000 | pmuAddr[pmu]))
        cin_coeffs      = (read_DAC_AD5522(reg, channel, 0x10940000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x10540000 | pmuAddr[pmu]))
        cip_coeffs      = (read_DAC_AD5522(reg, channel, 0x109C0000 | pmuAddr[pmu]),
                           read_DAC_AD5522(reg, channel, 0x105C0000 | pmuAddr[pmu]))

        if TesterBus.isSimMode() : # negative test
            x1_fv_value = DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE
            cip_coeffs  = DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE, DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE

        regValues.append(("AD5522_PMU%d_CHANNEL"     % pmu, decode_AD5522_REG("Channel", channel_value)))
        regValues.append(("AD5522_PMU%d_X_OFFSET"    % pmu, decode_AD5522_XO(x_offset_value)))
        regValues.append(("AD5522_PMU%d_X1_FV"       % pmu, decode_AD5522_X1(x1_fv_value    , V_LSB)))
        regValues.append(("AD5522_PMU%d_X1_FI_2uA"   % pmu, decode_AD5522_X1(x1_fi2u_value  , I_LSB_2UA)))
        regValues.append(("AD5522_PMU%d_X1_FI_20uA"  % pmu, decode_AD5522_X1(x1_fi20u_value , I_LSB_20UA)))
        regValues.append(("AD5522_PMU%d_X1_FI_200uA" % pmu, decode_AD5522_X1(x1_fi200u_value, I_LSB_200UA)))
        regValues.append(("AD5522_PMU%d_X1_FI_2mA"   % pmu, decode_AD5522_X1(x1_fi2m_value  , I_LSB_2MA)))
        regValues.append(("AD5522_PMU%d_X1_FI_25mA"  % pmu, decode_AD5522_X1(x1_fi25m_value , I_LSB_25MA)))
        regValues.append(("AD5522_PMU%d_X1_CVN"      % pmu, decode_AD5522_X1(x1_cvn_value   , V_LSB)))
        regValues.append(("AD5522_PMU%d_X1_CVP"      % pmu, decode_AD5522_X1(x1_cvp_value   , V_LSB)))
        regValues.append(("AD5522_PMU%d_X1_CIN"      % pmu, decode_AD5522_X1(x1_cin_value   , I_LSB_25MA)))
        regValues.append(("AD5522_PMU%d_X1_CIP"      % pmu, decode_AD5522_X1(x1_cip_value   , I_LSB_25MA)))
        regValues.append(("AD5522_PMU%d_CM_FV"       % pmu, decode_AD5522_CM(fv_coeffs      , V_LSB)))
        regValues.append(("AD5522_PMU%d_CM_FI_2uA"   % pmu, decode_AD5522_CM(fi2u_coeffs    , I_LSB_2UA)))
        regValues.append(("AD5522_PMU%d_CM_FI_20uA"  % pmu, decode_AD5522_CM(fi20u_coeffs   , I_LSB_20UA)))
        regValues.append(("AD5522_PMU%d_CM_FI_200uA" % pmu, decode_AD5522_CM(fi200u_coeffs  , I_LSB_200UA)))
        regValues.append(("AD5522_PMU%d_CM_FI_2mA"   % pmu, decode_AD5522_CM(fi2m_coeffs    , I_LSB_2MA)))
        regValues.append(("AD5522_PMU%d_CM_FI_25mA"  % pmu, decode_AD5522_CM(fi25m_coeffs   , I_LSB_25MA)))
        regValues.append(("AD5522_PMU%d_CM_CVN"      % pmu, decode_AD5522_CM(cvn_coeffs     , V_LSB)))
        regValues.append(("AD5522_PMU%d_CM_CVP"      % pmu, decode_AD5522_CM(cvp_coeffs     , V_LSB)))
        regValues.append(("AD5522_PMU%d_CM_CIN"      % pmu, decode_AD5522_CM(cin_coeffs     , I_LSB_25MA)))
        regValues.append(("AD5522_PMU%d_CM_CIP"      % pmu, decode_AD5522_CM(cip_coeffs     , I_LSB_25MA)))

    regValues.append(("IC_PMU_DBG_CSR"     , decode_DBG_CSR (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_CSR)) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_SCR"     , decode_DBG_SCR (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_SCR)) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_PMUCNTR" , decode_DBG_CNTR(reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_PMUCNTR)) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_RAWGAIN_VM"    , "0x%08x" % (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RAWGAIN_VM    )) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_RAWGAIN_I2UA"  , "0x%08x" % (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RAWGAIN_I2UA  )) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_RAWGAIN_I20UA" , "0x%08x" % (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RAWGAIN_I20UA )) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_RAWGAIN_I200UA", "0x%08x" % (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RAWGAIN_I200UA)) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_RAWGAIN_I2MA"  , "0x%08x" % (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RAWGAIN_I2MA  )) & 0xFFFFFFFF)))
    regValues.append(("IC_PMU_DBG_RAWGAIN_I25MA" , "0x%08x" % (reg.read(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RAWGAIN_I25MA )) & 0xFFFFFFFF)))
    regValues.append(("IC_ADC_PMU_START_DLY" if isAdc else "IC_DAC_PMU_START_DLY", decode_PMU_START_DLY(reg.read(decodeAddr(channel, DMD.MW_IC.IC_ADC_PMU_START_DLY if isAdc else DMD.MW_IC.IC_DAC_PMU_START_DLY)) & 0xFFFFFFFF)))

    print("  ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("  V50+ debug registers for Slot: %3d, Resource: %3d %14s/N" % (slot, resource, tbRsrc.getName()))
    print("  Register Name                Value      Notes  (! indicates error)")
    print("  ---------------------------- ---------- --------------------------------------------------------------------------------------------------------------------------------------")
    for regValue in regValues:
        print("  %-28s %s" % (regValue[0], regValue[1]))
    print("  ---------------------------- ---------- --------------------------------------------------------------------------------------------------------------------------------------")

#------------------------------------------------------------------------------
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

    print("DumpPpmu.py -slot=%d -st_tch=%d -sp_tch=%d -cal=%d -v50=%d" % (slot, start_tch, stop_tch, cal, v50))

    dumpPpmu(slot, start_tch, stop_tch)

    sys.exit()

#------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
