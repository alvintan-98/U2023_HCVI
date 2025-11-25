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
debug = 0

usage = """Dumpcal:
    
Usage: Dumpcal.py [-slot=n] [-st_tch=n] [-sp_tch=n] [-debug]

This script dumps the Multiwave Calibration tables

Optional Parameters:
  -slot=n   : Slot to display (0..63), default = 9
  -st_tch=n : TCH start (0..7), default = 0
  -sp_tch=n : TCH stop  (0..7), default = 7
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
        elif (cmd == "-st_tch"):
            start_tch = int(asplit[1])    # st_tch is always decimal (Base10)
            if ((start_tch < 0) or (start_tch > 7)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch > 7)) :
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
V_LSB = (-5.0, 20.0 / 65535.0)

#------------------------------------------------------------------------------
def dumpCal(slot, start_tch, stop_tch) :
    reg = TesterBus.Register()

    #print "v=", TesterBus.Resource("Slot"+str(slot)).getInstrument().getModule("MULTIWAVE").getInstrId().getVariation(), isV50
    rsrcSlot = TesterBus.Resource("Slot"+str(slot))
#    print rsrcSlot.display()
#    for ii in range(rsrcSlot.getNumResourceItems()):
#        print TesterBus.Resource("Slot"+str(slot)+"["+str(ii)+"]").display()

    # order of testerbus slot resource is [AWGxxP, AWGxxN, DIGxxP, DIGxxN]
    # which corresponds to dmd resource 0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7

    resource = start_tch
    while resource <= stop_tch :
        tbRsrc = TesterBus.Resource("Slot"+str(slot)+"["+str(resource<<1)+"]")
        reg.setResource(tbRsrc)
        channel = resource>>1
#        print "Resource=%d(%s) channel=%d" % (resource, tbRsrc.display(), channel)

        isAdc = resource % 2

        dumpAcCalData(slot, resource, tbRsrc)
        dumpPpmuCalData(slot, resource, tbRsrc)
        resource = resource + 1

    print()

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
    return "0x%08x, 0x%08x (%10s, %10s)" % (coeffs[0], coeffs[1], decode_val_32(coeffs[0], lsb), decode_val_32(coeffs[1], lsb))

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

# FI 2uA 20uA 200uA 2mA 25mA FV(15V) CVP CVN
# MI 2uA 20uA 200uA 2mA 25mA MV(15V) Res(erved,istor?)
# RLY Cal Sense

#cal: FV MV o/g fval = ival * V_LSB[1]  bin/2's comp?
#cal: FI MI o/g fval = ival * -lsb(=irng/0x8000)  bin/2's comp?
    print("  -----------------------------------------------------------------------------------------------------------------------------------------------------------------")
    print("  PMU Calibration Table for Slot: %3d, Resource: %3d %14s/N" % (slot, resource, tbRsrc.getName()))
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
def dumpAcCalData(slot, resource, tbRsrc) :
    """dump the ac calibration table for given slot / resource"""
    reg = TesterBus.Register()
    reg.setResource(tbRsrc)
    channel = resource>>1

    hfFilters = "1.2MHz", "12MHz", "50MHz", "BYPASS"
    lfRanges = "10V", "5V", "2.5V", "1.25V"
    lfvranges = 10.0, 5.0, 2.5, 1.25
    modes = "SE", "DIFF"
    isAdc = resource % 2

    print("  -----------------------------------------------------------")
    print("  AC Calibration Table for Slot: %3d, Resource: %3d %14s/N" % (slot, resource, tbRsrc.getName()))
    #print "  Filter Range Mode     AC (Offset, Gain)                      Baseline Negative (Offset, Gain)       Baseline Positive (Offset, Gain)"
    #print "  ------ ----- -------  -------------------------------------  -------------------------------------  -------------------------------------"
    print("  Filter Range Mode     AC (Offset, Gain)                      Baseline Negative (Offset, Gain)       Baseline Positive (Offset, Gain)       reg@(Offset, Gain)")
    print("  ------ ----- -------  -------------------------------------  -------------------------------------  -------------------------------------  ------------------------")
    if isAdc :
        hfRanges = "4.4V", "2.2V", "1.1V", "0.55V"
        hfvranges = 4.4, 2.2, 1.1, 0.55
        lfFilters = "BYPASS", "NOTCH", "25KHz", "100KHz", "250KHz"
        adrOffset = 0
        for flt in hfFilters:
            idx = 0
            for rng in hfRanges:
                lsb = (0.0, hfvranges[idx] / 32768.0)
                idx += 1
                for mod in modes:
                    coeff = (((reg.read(decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_HF_OFFSET_CAL)) & 0xFFFFFFFF) >> DMD.MW_IC.IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL_OFFSET) & DMD.MW_IC.IC_ADC_HF_OFFSET_CAL_IC_ADC_HF_OFFSET_CAL,
                             ((reg.read(decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_HF_GAIN_CAL  )) & 0xFFFFFFFF) >> DMD.MW_IC.IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL_OFFSET    ) & DMD.MW_IC.IC_ADC_HF_GAIN_CAL_IC_ADC_HF_GAIN_CAL)
                    #print "  %6s %5s HF %4s  %34s" % (flt, rng, mod, decode_cal_value(coeff, lsb))
                    print("  %6s %5s HF %4s  %34s (0x%08x, 0x%08x)" % (flt, rng, mod, decode_cal_value(coeff, lsb), decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_HF_OFFSET_CAL), decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_HF_GAIN_CAL)))
                    adrOffset += 0x4

        adrOffset = 0
        for flt in lfFilters:
            idx = 0
            for rng in lfRanges:
                lsb = (0.0,  lfvranges[idx] / 8388608.0)
                idx += 1
                for mod in modes:
                    coeff = (((reg.read(decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_LF_OFFSET_CAL)) & 0xFFFFFFFF) >> DMD.MW_IC.IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL_OFFSET) & DMD.MW_IC.IC_ADC_LF_OFFSET_CAL_IC_ADC_LF_OFFSET_CAL,
                                       ((reg.read(decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_LF_GAIN_CAL  )) & 0xFFFFFFFF) >> DMD.MW_IC.IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL_OFFSET    ) & DMD.MW_IC.IC_ADC_LF_GAIN_CAL_IC_ADC_LF_GAIN_CAL)
                    #print "  %6s %5s LF %4s  %34s" % (flt, rng, mod, decode_cal_value(coeff, lsb))
                    print("  %6s %5s LF %4s  %34s (0x%08x, 0x%08x)" % (flt, rng, mod, decode_cal_value(coeff, lsb), decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_LF_OFFSET_CAL), decodeAddr(channel, adrOffset + DMD.MW_IC.IC_ADC_LF_GAIN_CAL)))
                    adrOffset += 0x4
    else :
        hfRanges = "3.4V", "2.0V", "1.0V", "0.5V"
        hfvranges = 3.4, 2.0, 1.0, 0.5
        lfFilters = "BYPASS", "1.4KHz", "10KHz", "25KHz", "110KHz"
        # IC_DAC_HF_OFFSET_CAL,IC_DAC_HF_GAIN_CAL, IC_DAC_LF_OFFSET_CAL,IC_DAC_LF_GAIN_CAL
        # IC_DAC_HF_BASE_N_OFFSET_CAL,IC_DAC_HF_BASE_N_GAIN_CAL, IC_DAC_HF_BASE_P_OFFSET_CAL,IC_DAC_HF_BASE_P_GAIN_CAL, IC_DAC_LF_BASE_N_OFFSET_CAL,IC_DAC_LF_BASE_N_GAIN_CAL, IC_DAC_LF_BASE_P_OFFSET_CAL,IC_DAC_LF_BASE_P_GAIN_CAL,
        print("not done yet")

#cal: adc hf o/g fval = ival * lsb(=vrng/0x8000)  bin/2's comp?
#cal: adc lf o/g fval = ival * lsb(=vrng/0x800000)  bin/2's comp?
    print("  ------ ----- -------  -------------------------------------")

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

    print("DumpCal.py -slot=%d -st_tch=%d -sp_tch=%d" % (slot, start_tch, stop_tch))

    dumpCal(slot, start_tch, stop_tch)

    sys.exit()

#------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
