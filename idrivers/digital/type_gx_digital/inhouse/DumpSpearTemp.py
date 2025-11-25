#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_GX1 import *
import time

#--------------------------------------------------------------------------------------

slot = 9
per_pin = 0
debug = 0

usage = """DumpSpearTemp:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -per_pin    : Display per-pin temperature measurement
    -debug      : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global per_pin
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
            elif cmd == "-per_pin": per_pin = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-per_pin"):
            per_pin = int(asplit[1])      # per_pin is always decimal (Base10)
            if ((per_pin < 0) or (per_pin > 1)) :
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

def twos_comp(val, bits):
    """compute the 2's compliment of int value val"""
    if( (val&(1<<(bits-1))) != 0 ):
        val = val - (1<<bits)
    return val

#--------------------------------------------------------------------------------------

def twos_comp_value(val, lsb):
    """compute the 18-bit 2's compliment value from int value"""
    val2 = twos_comp(val, 18)
    return val2*lsb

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
if (debug == 2):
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
print("Command: DumpSpearTemp -slot=%d" % (slot))
print()

for seg in range(3):
    # For all pins in the selected slot ( all 3 segments).  In general all writes
    # should be done to all pins in parallel with an "all pins" resource
    if debug == 1:
        print("seg: %d, setResource: %s" % (seg+1, "Slot"+str(slot)+"_STGSeg"+str(seg+1)))
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"_STGSeg"+str(seg+1)))

    # make sure cal bus is not connected to spear channel
    # write PE CALBUS_FRC to 0 (by writing 0x500)
    # write PE ADCBUS_XCTRL to 0 (by writing 0x2A4)
    reg.write(SEG1.PE.CALBUS_FRC, SEG1.PE.CALBUS_FRC_OUT_ENA_WE | SEG1.PE.CALBUS_FRC_SEL_WE)
    reg.write(SEG1.PE.ADCBUS_XCTRL, SEG1.PE.ADCBUS_XCTRL_CALML_ENA_WE | SEG1.PE.ADCBUS_XCTRL_CALMH_ENA_WE | SEG1.PE.ADCBUS_XCTRL_MXH_ENA_WE | SEG1.PE.ADCBUS_XCTRL_MXL_ENA_WE)

    #Optional:  bypass ADC cal. If MV cal table is good or default, we do not need to bypass.
    # write STG ADC_CAL_MODE to 0x4  (by writing 0xC)
    reg.write(SEG1.STG.ADC_CAL_MODE, SEG1.STG.ADC_CAL_MODE_ADC_CAL_INH_WE | SEG1.STG.ADC_CAL_MODE_ADC_CAL_INH)

    # set ADC cal table to MV( Note:  cal is not required but fpga must  be in MV  mode)
    # write STG PMU_CFGN to 0 (by writing 0x2)
    reg.write(SEG1.STG.PMU_CFGN, SEG1.STG.PMU_CFGN_MI_MV_WE)

    # set ADC meas delay to 100uS for ultimate settling
    # write STG ADC_MEAS_STIME to 0x2710
    reg.write(SEG1.STG.ADC_MEAS_STIME, 0x2710 & SEG1.STG.ADC_MEAS_STIME_DLY)

    # set Spear Analog mux to measure ADC offset (P and N input to GND_REF)
    # write PE CHAN_BUS to 0x0C02 (by writing 0x8C82)
    reg.write(SEG1.PE.CHAN_BUS, (SEG1.PE.CHAN_BUS_MH_SEL_WE | ((0xC << SEG1.PE.CHAN_BUS_MH_SEL_OFFSET) & SEG1.PE.CHAN_BUS_MH_SEL)) | (SEG1.PE.CHAN_BUS_ML_SEL_WE | ((0x2 << SEG1.PE.CHAN_BUS_ML_SEL_OFFSET) & SEG1.PE.CHAN_BUS_ML_SEL)))

    # Trigger ADC on all pins with 1024 sample averaging
    # write STG PMU_ADC_CSR 0xFFF
    reg.write(SEG1.STG.PMU_ADC_CSR, SEG1.STG.PMU_ADC_CSR_GO | SEG1.STG.PMU_ADC_CSR_SMPL_WE | (0x3FF & SEG1.STG.PMU_ADC_CSR_SMPL))

print("Waiting for Vmeas1 ADC measurement completion ...")
if debug == 1:
    print("Waiting for 1st ADC measure done")
# Wait till STGPAT ADCs not busy (bit ADC_BUSY in STG STATUS register), should take 11.664mS for all pins measuring in parallel
# time.sleep(2)
timeout_cnt = 10
done = 0
while done == 0:
    timeout_cnt = timeout_cnt - 1
    if timeout_cnt < 0:
        print("Timeout happened ......... Aborting")
        sys.exit()
    done = 1
    for seg in range(3):
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"_STGSeg"+str(seg+1)))
        seg_status_adc_busy = reg.read(SEG1.STG.STATUS) & SEG1.STG.STATUS_ADC_BUSY
        if seg_status_adc_busy == SEG1.STG.STATUS_ADC_BUSY:
            done = 0
    if done == 0:
        print("STATUS_ADC_BUSY set, waiting 1 second ...")
        time.sleep(1)

print("Reading all 192 resource measurements ...")
# collect and store 192 channels of Vmeas1 from ADC (18 bit , two's complement,  LSB= 76.2929e-6 Volts)
# read STG PMU_ADC for all 192 channels
pmu_adc_lsb = SEG1.STG.PMU_ADC_ADC_LSB # 76.2939e-6
Vmeas1_buffer = [0]*(192)
for resource in range(192):
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
    Vmeas1_buffer[resource] = twos_comp_value(reg.read(SEG1.STG.PMU_ADC) & SEG1.STG.PMU_ADC_ADC, pmu_adc_lsb)

if debug == 1:
    print("-------------------------------------------------------------------------------------------------")
    print("Vmeas1         0          1          2          3          4          5          6          7    ")
    print("-------------------------------------------------------------------------------------------------")
    for spear in range(24):
        print("Spear[%2d]: " % (spear), end=' ')
        spear_resource = spear*8
        for res in range(8):
            resource = spear_resource + res
            print("%8.4f  " % (Vmeas1_buffer[resource]), end=' ')
        print()
    print("-------------------------------------------------------------------------------------------------")
    print()

# set Spear Analog mux to measure  voltage between Drive Temp_Vb and Drive Temp_Va
# write PE CHAN_BUS to 0x2424 (by writing 0xA4A4)    ## TODO: Check with Howard
for seg in range(3):
    # For all pins in the selected slot ( all 3 segments).  In general all writes
    # should be done to all pins in parallel with an "all pins" resource
    if debug == 1:
        print("seg: %d, setResource: %s" % (seg+1, "Slot"+str(slot)+"_STGSeg"+str(seg+1)))
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"_STGSeg"+str(seg+1)))

    reg.write(SEG1.PE.CHAN_BUS, (SEG1.PE.CHAN_BUS_MH_SEL_WE | ((0x1 << SEG1.PE.CHAN_BUS_MH_SELGP_OFFSET) & SEG1.PE.CHAN_BUS_MH_SELGP) | ((0x4 << SEG1.PE.CHAN_BUS_MH_SEL_OFFSET) & SEG1.PE.CHAN_BUS_MH_SEL)) | (SEG1.PE.CHAN_BUS_ML_SEL_WE | ((0x1 << SEG1.PE.CHAN_BUS_ML_SELGP_OFFSET) & SEG1.PE.CHAN_BUS_ML_SELGP) | ((0x4 << SEG1.PE.CHAN_BUS_ML_SEL_OFFSET) & SEG1.PE.CHAN_BUS_ML_SEL)))

    # Trigger ADC on all pins with 1024 sample averaging
    # write STG PMU_ADC_CSR 0xFFF
    reg.write(SEG1.STG.PMU_ADC_CSR, SEG1.STG.PMU_ADC_CSR_GO | SEG1.STG.PMU_ADC_CSR_SMPL_WE | (0x3FF & SEG1.STG.PMU_ADC_CSR_SMPL))

print("Waiting for Vmeas2 ADC measurement completion ...")
if debug == 1:
    print("Waiting for 2nd ADC measure done")
# Wait till STGPAT ADCs not busy (bit ADC_BUSY in STG STATUS register), should take 11.664mS for all pins measuring in parallel
# time.sleep(2)
timeout_cnt = 10
done = 0
while done == 0:
    timeout_cnt = timeout_cnt - 1
    if timeout_cnt < 0:
        print("Timeout happened ......... Aborting")
        sys.exit()
    done = 1
    for seg in range(3):
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"_STGSeg"+str(seg+1)))
        seg_status_adc_busy = reg.read(SEG1.STG.STATUS) & SEG1.STG.STATUS_ADC_BUSY
        if seg_status_adc_busy == SEG1.STG.STATUS_ADC_BUSY:
            done = 0
    if done == 0:
        print("STATUS_ADC_BUSY set, waiting 1 second ...")
        time.sleep(1)

print("Reading all 192 resource measurements ...")
# collect and store 192 channels of Vmeas2 from ADC (18 bit , two's complement,  LSB= 76.2929e-6 Volts)
# read STG PMU_ADC for all 192 channels
Vmeas2_buffer = [0]*(192)
for resource in range(192):
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
    Vmeas2_buffer[resource] = twos_comp_value(reg.read(SEG1.STG.PMU_ADC) & SEG1.STG.PMU_ADC_ADC, pmu_adc_lsb)

if debug == 1:
    print("-------------------------------------------------------------------------------------------------")
    print("Vmeas2         0          1          2          3          4          5          6          7    ")
    print("-------------------------------------------------------------------------------------------------")
    for spear in range(24):
        print("Spear[%2d]: " % (spear), end=' ')
        spear_resource = spear*8
        for res in range(8):
            resource = spear_resource + res
            print("%8.4f  " % (Vmeas2_buffer[resource]), end=' ')
        print()
    print("-------------------------------------------------------------------------------------------------")
    print()

print("Computing average temperature ...")
# compute and display 192 channels of spear temperatures using the following formula
# Spear Channel Temperature (in degrees C) = (1987*  (Vmeas2-Vmeas1)) - 273
resource_temp_buffer = [0]*(192)
for resource in range(192):
    resource_temp_buffer[resource] = (1987 * (Vmeas2_buffer[resource]-Vmeas1_buffer[resource])) - 273
    if debug == 1:
        print("resource: %3d, temp: %10.2f" % (resource, resource_temp_buffer[resource]))

if per_pin == 1:
    print("------------------------------------------------------------------------------------------------------------")
    print("Temperature      0          1          2          3          4          5          6          7      Average")
    print("------------------------------------------------------------------------------------------------------------")
    for spear in range(24):
        print("Spear[%2d]: " % (spear), end=' ')
        spear_resource = spear*8
        avg_spear_temp = 0
        for res in range(8):
            resource = spear_resource + res
            print("%8.2f  " % (resource_temp_buffer[resource]), end=' ')
            avg_spear_temp += resource_temp_buffer[resource]
        avg_spear_temp /= 8
        print("%8.2f" % (avg_spear_temp), end=' ')
        print()
    print("------------------------------------------------------------------------------------------------------------")
    print()

# compute and Display a single number for each of 24 Spears by averaging the 192 pin in 24 groups of 8
print()
print("--------------------------------------------------------------------------------------------")
print("Spears      0          1          2          3          4          5          6          7  ")
print("--------------------------------------------------------------------------------------------")
for seg in range(3):
    first_seg_resource = seg*64
    print("Seg%d: " % (seg), end=' ')
    for spear in range(8):
        first_spear_resource = first_seg_resource + spear*8
        avg_spear_temp = 0
        for spear_res in range(8):
            avg_spear_temp += resource_temp_buffer[first_spear_resource + spear_res]
        avg_spear_temp /= 8
        print("%8.2f  " % (avg_spear_temp), end=' ')
    print()
print("--------------------------------------------------------------------------------------------")
print()
    
for seg in range(3):
    # For all pins in the selected slot ( all 3 segments).  In general all writes
    # should be done to all pins in parallel with an "all pins" resource
    if debug == 1:
        print("seg: %d, setResource: %s" % (seg+1, "Slot"+str(slot)+"_STGSeg"+str(seg+1)))
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"_STGSeg"+str(seg+1)))

    #Optional:  Enable ADC cal.
    # write STG ADC_CAL_MODE to 0x0  (by writing 0x8)
    reg.write(SEG1.STG.ADC_CAL_MODE, SEG1.STG.ADC_CAL_MODE_ADC_CAL_INH_WE)

sys.exit()

#--------------------------------------------------------------------------------------
