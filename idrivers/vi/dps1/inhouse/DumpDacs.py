#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_DPS1 import *
from InstrGeneric import TesterBus
#--------------------------------------------------------------------------------------

slot = 9
start_tch = 0
stop_tch = 15
cal = 0
debug = 0

usage = """DumpLevels:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -st_tch=n   : TCH start (0..15), default = 0
    -sp_tch=n   : TCH stop  (0..15), default = 15
    -cal        : To display CAL table for the DAC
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
            if ((start_tch < 0) or (start_tch >= 15)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch >= 15)) :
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
#
#def decode_HS_MODE (value) :
#    if value == 1:
#        return "HS"
#    else:
#        return "HV"
#
#--------------------------------------------------------------------------------------

def decode_value (value, mask, lsb, offset) :
    fvalue = ((value & mask) * lsb) + offset;
    return ("%4.4f" % fvalue)

#--------------------------------------------------------------------------------------

def decode_cor_value (value) :
    return ("%04x" % (value & SEG1.STG.DAC_V_COR_VAL))

#--------------------------------------------------------------------------------------

def decode_gain(gain, gain_lsb):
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
    value_2 = twos_comp(value, 16)
    fvalue = (value_2 * value_lsb) + offset
    return ("%4.5g" % fvalue)

#--------------------------------------------------------------------------------------

def decode_vcal_value(value, range):
    """format single cal value for dumping"""
    gain_lsb   = 1.0 / (32768)
    if (range == 1):
        offset_lsb = 6.159908 / 65535.0
        dac_offset = 0.0
        gain   = (value & SEG1.HHOG.DAC_V_HI_CAL_GAIN)   >> SEG1.HHOG.DAC_V_HI_CAL_GAIN_OFFSET
        offset = (value & SEG1.HHOG.DAC_V_HI_CAL_OFFSET) >> SEG1.HHOG.DAC_V_HI_CAL_OFFSET_OFFSET
    else :
        offset_lsb = 1.564679 / 65535.0
        dac_offset = 0.0
        gain   = (value & SEG1.HHOG.DAC_V_LO_CAL_GAIN)   >> SEG1.HHOG.DAC_V_LO_CAL_GAIN_OFFSET
        offset = (value & SEG1.HHOG.DAC_V_LO_CAL_OFFSET) >> SEG1.HHOG.DAC_V_LO_CAL_OFFSET_OFFSET

    return "0x%04x %04x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))

#--------------------------------------------------------------------------------------

def decode_ical_value(value):
    """format single cal value for dumping"""
    gain_lsb   = 1.0 / (32768)
    offset_lsb = 8.279566 / 65535.0
    dac_offset = 0.0

    gain   = (value & SEG1.HHOG.DAC_I_CAL_GAIN)   >> SEG1.HHOG.DAC_I_CAL_GAIN_OFFSET
    offset = (value & SEG1.HHOG.DAC_I_CAL_OFFSET) >> SEG1.HHOG.DAC_I_CAL_OFFSET_OFFSET
    return "0x%04x %04x (%8s, %8s)" % (gain, offset, decode_gain(gain, gain_lsb), decode_offset(offset, offset_lsb, dac_offset))


#--------------------------------------------------------------------------------------

def dumpDacCalData (slot, resource) :
    """dump the DAC calibration table for given slot / resource"""
    reg = TesterBus.Register()
    #reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(0)+"]"))
    reg.setResource(TesterBus.Resource("Slot"+str(slot)))
    ##print "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]")

    reg.write(SEG1.HHOG.DAC_CAL_P, 0x10 | resource)
    dac_v_lo_cal_buffer = reg.read(SEG1.HHOG.DAC_V_LO_CAL)

    reg.write(SEG1.HHOG.DAC_CAL_P, 0x10 | resource)
    dac_v_hi_cal_buffer = reg.read(SEG1.HHOG.DAC_V_HI_CAL)

    reg.write(SEG1.HHOG.DAC_CAL_P, 0x10 | resource)
    dac_i_cal_buffer    = reg.read(SEG1.HHOG.DAC_I_CAL)

    dac_v_lo_cal_value   = dac_v_lo_cal_buffer   & 0xFFFFFFFF
    dac_v_hi_cal_value   = dac_v_hi_cal_buffer   & 0xFFFFFFFF
    dac_i_cal_value      = dac_i_cal_buffer      & 0xFFFFFFFF

    print("%4d   %30s   %30s   %30s" % (resource, decode_vcal_value(dac_v_lo_cal_value, 0), decode_vcal_value(dac_v_hi_cal_value, 1), decode_ical_value(dac_i_cal_value)))


#--------------------------------------------------------------------------------------

def dumpDacVal (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    global cal
    display_reg_header = True
    display_cal_header = True

    if (cal == 0):
        resource = start_tch
        while resource <= stop_tch :
            reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
            ## print "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]")

            if (resource == 0):
                print()
                print("-------------------------------------------------------------------------------------------------")
                print("Slot: %3d  Reference Values                                             							  " % slot)
                print("-------------------------------------------------------------------------------------------------")
                voh_value = reg.read(SEG1.HHOG.VOH) & 0x00003FFF
                voh_string = decode_value(voh_value, 0x00003FFF, SEG1.HHOG.VOH_VAL_LSB, 0.0)
                print("VOH       = 0x%X (%s)" %(voh_value, voh_string))
                voh_value = reg.read(SEG1.HHOG.PRES_8A) & 0x00003FFF
                voh_string = decode_value(voh_value, 0x00003FFF, SEG1.HHOG.PRES_8A_VAL_LSB, 0.0)
                print("PRES_8A   = 0x%X (%s)" %(voh_value, voh_string))
                voh_value = reg.read(SEG1.HHOG.PRES_2A) & 0x00003FFF
                voh_string = decode_value(voh_value, 0x00003FFF, SEG1.HHOG.PRES_2A_VAL_LSB, 0.0)
                print("PRES_2A   = 0x%X (%s)" %(voh_value, voh_string))
                voh_value = reg.read(SEG1.HHOG.PRES_LT2A) & 0x00003FFF
                voh_string = decode_value(voh_value, 0x00003FFF, SEG1.HHOG.PRES_LT2A_VAL_LSB, 0.0)
                print("PRES_LT2A = 0x%X (%s)" %(voh_value, voh_string))

            if display_reg_header:
                display_reg_header = False
                print()
                print("-------------------------------------------------------------------------------------------------")
                print("Slot: %3d  Reference Values                                             							  " % slot)
                print("-------------------------------------------------------------------------------------------------")
                print("chan  Mode   Rng     DACV( Hex)         DACV_COR( Hex)        DACI( Hex)        DACI_COR( Hex)")
                print("---- ------  ---  -----------------  --------------------  -----------------  -------------------")

            bypass_mode = " "
            if (reg.read(SEG1.HHOG.DAC_CSR) & SEG1.HHOG.DAC_CSR_CAL_BYPASS_MODE):
                bypass_mode = "bypass"
            range_value = 0
            if (reg.read(SEG1.HHOG.DAC_CSR) & SEG1.HHOG.DAC_CSR_DAC_RNG):
       	        range_value = 1
            dac_v_value         = reg.read(SEG1.HHOG.DAC_V_REF)

            dac_v_string	= decode_value(dac_v_value, 0x0000FFFF, 0.000093, 0.0)
            if (range_value):
                dac_v_string	= decode_value(dac_v_value, 0x0000FFFF, 0.000093 / 4.0, 0.0)
            dac_v_cor_value     = reg.read(SEG1.HHOG.DAC_V_COR)
            dac_v_cor_string	= decode_value(dac_v_cor_value, 0x0000FFFF, 93.994e-6, -0.049328)
            if (range_value):
                dac_v_cor_string= decode_value(dac_v_cor_value, 0x0000FFFF, 23.875e-6, -0.030929)
            dac_i_value         = reg.read(SEG1.HHOG.DAC_I_REF)
            dac_i_string	    = decode_value(dac_i_value, 0x0000FFFF, 8.0 / 65535.0, 0.0)
            dac_i_cor_value     = reg.read(SEG1.HHOG.DAC_I_COR)
            dac_i_cor_string	= decode_value(dac_i_cor_value, 0x0000FFFF, 126.34e-6, -0.049826)

            print("%2d  %6s  %01x     %8s (%04x)    %8s (%04x)       %8s (%04x)   %8s (%04x)" % (resource,bypass_mode,range_value,dac_v_string,dac_v_value,dac_v_cor_string,dac_v_cor_value,dac_i_string,dac_i_value,dac_i_cor_string,dac_i_cor_value))
            resource = resource + 1
        display_reg_header = True

    if cal == 1:
        resource = start_tch
        while resource <= stop_tch :
            #reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(0)+"]"))
            reg.setResource(TesterBus.Resource("Slot"+str(slot)))
            ## print "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]")

            if display_cal_header:
                display_cal_header = False
                print()
                print("-------------------------------------------------------------------------------------------------------")
                print("Slot: %3d  Reference Values                                             							  " % slot)
                print("---------  --------------------------------------------------------------------------------------------")
                print("chan         DAC_V_LO_CAL                       DAC_V_HI_CAL                       DAC_I_CAL        ")
                print("             (Gain, Offset)                     (Gain, Offset)                    (Gain, Offset)    ")
                print("----   --------------------------------   --------------------------------   --------------------------------")

            dumpDacCalData (slot, resource)
            resource = resource + 1

        display_cal_header = True

    print("-------------------------------------------------------------------------------------------------------")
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
    
    dumpDacVal (slot, start_tch, stop_tch)
    
    sys.exit()
    
    #--------------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
    
