#!/usr/bin/python3
import os, sys, random as rand
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_PD3x import *
from InstrGeneric import TesterBus
#--------------------------------------------------------------------------------------

slot = 5
start_tch = 0
stop_tch = 7
debug = 0
levels = 1
modes = 1

usage = """DumpLevels:

Example:
DumpLevelsModes.py -slot=5 -st_tch=0 -sp_tch=7 -Levels=1 -Modes=1

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 5
    -st_tch=n   : TCH start (0..319), default = 0
    -sp_tch=n   : TCH stop  (0..319), default = 7
    -levels     : Prints Levels (use -levels=0 to disable printing)
    -modes      : Prints Modes (use -modes=0 to disable printing)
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
    global debug
    global levels
    global modes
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
            elif cmd == "-levels": levels = 1
            elif cmd == "-modes": modes = 1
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
        elif cmd == "-levels":
            levels = int(asplit[1])        # debug is always decimal (Base10)
            if levels < 0 or levels > 1:
                err = 1
        elif cmd == "-modes":
            modes = int(asplit[1])        # debug is always decimal (Base10)
            if modes < 0 or modes > 1:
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

def decode_value (value, mask, lsb, offset) :
    fvalue = ((value & mask) * lsb) + offset;
    return ("%4.4f" % fvalue)

#--------------------------------------------------------------------------------------

def decode_res_value (value, mask) :
    fvalue = (value & mask);
    resValues = {
        0 : "252K",
        1 : "27K",
        2 : "3K",
        3 : "350",
        4 : "50",
    }

    return (resValues.get(fvalue,"Err"))

#--------------------------------------------------------------------------------------

def decode_cor_value (value) : 
    error_bit = " "
    if (value & SEG1.PD3.PE_ISINK_COR_VLD):
        error_bit = "!"
    return ("%s%08x" % (error_bit, value & SEG1.PD3.PE_ISINK_REF_VAL))

#--------------------------------------------------------------------------------------

def dumpLevels (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    display_header = True
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))

        if display_header:
            display_header = False
            print( "")
            print( "")
            print( "Slot:%3d    LEVELS - Reference Values                                                                                                                LEVELS - Corrected Values                                              " % (slot))
            print( "---------  ----------------------------------------------------------------------------------------------------------------------------------------  -----------------------------------------------------------------------------------------------------------------")
            print( "Pin        VOH V                  VOL V                  IOH mA                 IOL mA                 VREF V                 RLV Ohm                VOH                    VOL                    IOH                    IOL                    VREF")
            print( "---------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------")

        if resource != start_tch and resource % 8 == 0:
            print( "---------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------")

        #registers
        iol_ref_value  = reg.read(SEG1.PD3.PE_ISOURCE_REF) & 0xFFFFFFFF #PE_ISOURCE     | IOL
        ioh_ref_value  = reg.read(SEG1.PD3.PE_ISINK_REF)   & 0xFFFFFFFF #PE_ISINK       | IOH
        vref_value     = reg.read(SEG1.PD3.PE_VREF_REF)    & 0xFFFFFFFF #PE_VREF
        voh_ref_value  = reg.read(SEG1.PD3.PE_CMP_VOH_REF) & 0xFFFFFFFF #PE_CMP_VOH_REF
        vol_ref_value  = reg.read(SEG1.PD3.PE_CMP_VOL_REF) & 0xFFFFFFFF #PE_CMP_VOL_REF
        rlv_ref_value  = reg.read(SEG1.PD3.PE_RLOAD)       & 0xFFFFFFFF #PE_RLOAD       | RLV
        ioh_cor_value  = reg.read(SEG1.PD3.PE_ISINK_COR)   & 0xFFFFFFFF #PE_ISINK_COR   | IOH
        iol_cor_value  = reg.read(SEG1.PD3.PE_ISOURCE_COR) & 0xFFFFFFFF #PE_ISOURCE_COR | IOL
        vref_cor_value = reg.read(SEG1.PD3.PE_VREF_COR)    & 0xFFFFFFFF #PE_VREF_COR
        voh_cor_value  = reg.read(SEG1.PD3.PE_CMP_VOH_COR) & 0xFFFFFFFF #PE_CMP_VOH_COR
        vol_cor_value  = reg.read(SEG1.PD3.PE_CMP_VOL_COR) & 0xFFFFFFFF #PE_CMP_VOL_COR

        # TODO: remove when not supporting Triton
        mtEvansEnable  = (reg.read(SEG1.PD3.PE_CSR) & SEG1.PD3.PE_CSR_PE_DEV) >> SEG1.PD3.PE_CSR_PE_DEV_OFFSET # determine Triton or Mt. Evans

        level_offset = 0

        print( "%3d %4s %10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)%10s (0x%08x)" % (
            resource, "",
            decode_value(voh_ref_value    , SEG1.PD3.PE_CMP_VOH_REF_VAL, SEG1.PD3.PE_CMP_VOH_REF_VAL_LSB, level_offset), voh_ref_value,
            decode_value(vol_ref_value    , SEG1.PD3.PE_CMP_VOL_REF_VAL, SEG1.PD3.PE_CMP_VOL_REF_VAL_LSB, level_offset), vol_ref_value,
            decode_value(ioh_ref_value    , SEG1.PD3.PE_ISINK_REF_VAL  , SEG1.PD3.PE_ISINK_REF_VAL_LSB, level_offset), ioh_ref_value,
            decode_value(iol_ref_value    , SEG1.PD3.PE_ISOURCE_REF_VAL, SEG1.PD3.PE_ISOURCE_REF_VAL_LSB, level_offset), iol_ref_value,
            decode_value(vref_value       , SEG1.PD3.PE_VREF_REF_VAL   , SEG1.PD3.PE_VREF_REF_VAL_LSB   , level_offset), vref_value,
            decode_res_value(rlv_ref_value, SEG1.PD3.PE_RLOAD_VAL)                                                     , rlv_ref_value,
            decode_value(voh_cor_value    , SEG1.PD3.PE_CMP_VOH_COR_VAL, SEG1.PD3.PE_CMP_VOH_COR_VAL_LSB, level_offset), voh_cor_value,
            decode_value(vol_cor_value    , SEG1.PD3.PE_CMP_VOL_COR_VAL, SEG1.PD3.PE_CMP_VOL_COR_VAL_LSB, level_offset), vol_cor_value,
            decode_value(ioh_cor_value    , SEG1.PD3.PE_ISINK_COR_VAL  , SEG1.PD3.PE_ISINK_COR_VAL_LSB  , level_offset), ioh_cor_value,
            decode_value(iol_cor_value    , SEG1.PD3.PE_ISOURCE_COR_VAL, SEG1.PD3.PE_ISOURCE_COR_VAL_LSB, level_offset), iol_cor_value,
            decode_value(vref_cor_value   , SEG1.PD3.PE_VREF_COR_VAL   , SEG1.PD3.PE_VREF_COR_VAL_LSB   , level_offset), vref_cor_value
            ))
        resource = resource + 1

    print( "---------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ---------------------  ")
    print()

#--------------------------------------------------------------------------------------

def decode_dut_connect (value, mask, offset) :
    fvalue = (value & mask) >> offset;
    buffer = ""
    if mask == SEG1.PD3.PE_DUT_CONNECT_DCL_CONNECT:
        options = {
            0 : "DCL:Open",  #0 Open
            1 : "DCL:Closed" #1 Closed
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.PE_DUT_CONNECT_DCL_LOAD:
        options = {
            0 : "LOAD:NoLoad", #0 NoLoad
            1 : "LOAD:AL",     #1 AL
            2 : "LOAD:RL",     #2 RL
            3 : "LOAD:Res"     #3 Res
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.PE_DUT_CONNECT_PMU_CONNECT:
        options = {
            0 : "PMU:Open",   #0 Open
            1 : "PMU:Closed", #1 Closed
            2 : "PMU:Closed", #2 Closed
            3 : "PMU:?"       #3 Res
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.PE_DUT_CONNECT_PMU_EN:
        options = {
            0 : "PMU_EN:Res", #0 Res
            1 : "PMU_EN:FV",  #1 FV
            2 : "PMU_EN:FI",  #2 FI
            3 : "PMU_EN:Res"  #3 Res
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.PE_DUT_CONNECT_MEASURE:
        options = {
            0 : "PMU_MEAS:MI", #0 MI
            1 : "PMU_MEAS:MV"  #1 MV
        }
        buffer = options.get(fvalue)
    return (buffer)

#--------------------------------------------------------------------------------------

def decode_tg_mode_stb (value, mask, offset) :
    fvalue = (value & mask) >> offset;
    buffer = ""
    if mask == SEG1.PD3.TG_MODE_STB_STB:
        options = {
            0 : "STB:EN",  #0 EN
            1 : "STB:WFC", #1 WFC
            2 : "STB:RES", #2 Res
            3 : "STB:MASK" #3 Mask
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.TG_MODE_STB_LPBK:
        options = {
            0 : "LPBK:0", #0
            1 : "LPBK:1", #1
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.TG_MODE_STB_CLO:
        options = {
            0 : "CompLow:0", #0
            1 : "CompLow:1"  #1
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.TG_MODE_STB_CHI:
        options = {
            0 : "CompHigh:0", #0
            1 : "CompHigh:1"  #1
        }
        buffer = options.get(fvalue)
    return (buffer)

#--------------------------------------------------------------------------------------

def decode_psr_mode_stb (value, mask, offset) :
    fvalue = (value & mask) >> offset;
    buffer = ""
    if mask == SEG1.PD3.PSR_MODE_STB_MASK:
        options = {
            0 : "MASK:0",
            1 : "MASK:1"
        }
        buffer = options.get(fvalue)
    elif mask == SEG1.PD3.PSR_MODE_STB_WFCAP:
        options = {
            0 : "WFCAP:0",
            1 : "WFCAP:1"
        }
        buffer = options.get(fvalue)
    return (buffer)

#--------------------------------------------------------------------------------------

def decode_debug (value, mask, offset) :
    fvalue = (value & mask) >> offset;
    buffer = ""
    if mask == SEG1.PD3.PE_DEBUG1_PE_CONFIG:
        buffer = "CONFIG:R"+ str(fvalue)
    elif mask == SEG1.PD3.PE_DEBUG1_FOREGROUND:
        options = {
            0 : "FG:None", #0 None
            1 : "FG:RL",   #1 RL
            2 : "FG:AL",   #2 AL
            3 : "FG:PMU"   #3 PMU
        }
        buffer = options.get(fvalue)
    return (buffer)

#--------------------------------------------------------------------------------------

def dumpModes (slot, start_tch, stop_tch) :
    reg = TesterBus.Register()
    display_header = True
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))

        if display_header:
            display_header = False
            print( "")
            print( "")
            print( "Slot:%3d  MODES" % (slot))
            print( "--------  ------------------------------------------------------------------------------  ---------------------------------  --------------------------------------------------------  -----------------------------------")
            print( "Pin       PE_DUT_CONNECT                                                                  PSR_MODE_STB                       TG_MODE_STB                                               PE_DEBUG1")
            print( "--------  ------------------------------------------------------------------------------  ---------------------------------  --------------------------------------------------------  -----------------------------------")

        if resource != start_tch and resource % 8 == 0:
            print( "--------  ------------------------------------------------------------------------------  ---------------------------------  --------------------------------------------------------  -----------------------------------")

        #registers
        dut_connect_val  = reg.read(SEG1.PD3.PE_DUT_CONNECT)
        tg_mode_stb_val  = reg.read(SEG1.PD3.TG_MODE_STB)
        psr_mode_stb_val = reg.read(SEG1.PD3.PSR_MODE_STB)
        debug_val        = reg.read(SEG1.PD3.PE_DEBUG1)

        level_offset = 0

        print( "%3d %4s   %-11s  %-11s  %-11s  %-11s  %-11s  (0x%08x)   %-8s  %-8s  (0x%08x)   %-8s  %-8s  %-9s  %-10s  (0x%08x)   %-10s  %-7s  (0x%08x)" % (
            resource, "",
            decode_dut_connect(dut_connect_val, SEG1.PD3.PE_DUT_CONNECT_DCL_CONNECT, SEG1.PD3.PE_DUT_CONNECT_DCL_CONNECT_OFFSET),
            decode_dut_connect(dut_connect_val, SEG1.PD3.PE_DUT_CONNECT_DCL_LOAD   , SEG1.PD3.PE_DUT_CONNECT_DCL_LOAD_OFFSET)   ,
            decode_dut_connect(dut_connect_val, SEG1.PD3.PE_DUT_CONNECT_PMU_CONNECT, SEG1.PD3.PE_DUT_CONNECT_PMU_CONNECT_OFFSET),
            decode_dut_connect(dut_connect_val, SEG1.PD3.PE_DUT_CONNECT_PMU_EN     , SEG1.PD3.PE_DUT_CONNECT_PMU_EN_OFFSET)     ,
            decode_dut_connect(dut_connect_val, SEG1.PD3.PE_DUT_CONNECT_MEASURE    , SEG1.PD3.PE_DUT_CONNECT_MEASURE_OFFSET)    ,
            dut_connect_val,

            decode_psr_mode_stb(psr_mode_stb_val, SEG1.PD3.PSR_MODE_STB_MASK,   SEG1.PD3.PSR_MODE_STB_MASK_OFFSET),
            decode_psr_mode_stb(psr_mode_stb_val, SEG1.PD3.PSR_MODE_STB_WFCAP,  SEG1.PD3.PSR_MODE_STB_WFCAP_OFFSET),
            psr_mode_stb_val,

            decode_tg_mode_stb(tg_mode_stb_val, SEG1.PD3.TG_MODE_STB_STB,  SEG1.PD3.TG_MODE_STB_STB_OFFSET),
            decode_tg_mode_stb(tg_mode_stb_val, SEG1.PD3.TG_MODE_STB_LPBK, SEG1.PD3.TG_MODE_STB_LPBK_OFFSET),
            decode_tg_mode_stb(tg_mode_stb_val, SEG1.PD3.TG_MODE_STB_CLO,  SEG1.PD3.TG_MODE_STB_CLO_OFFSET),
            decode_tg_mode_stb(tg_mode_stb_val, SEG1.PD3.TG_MODE_STB_CHI,  SEG1.PD3.TG_MODE_STB_CHI_OFFSET),
            tg_mode_stb_val,

            decode_debug(debug_val, SEG1.PD3.PE_DEBUG1_PE_CONFIG , SEG1.PD3.PE_DEBUG1_PE_CONFIG_OFFSET ),
            decode_debug(debug_val, SEG1.PD3.PE_DEBUG1_FOREGROUND, SEG1.PD3.PE_DEBUG1_FOREGROUND_OFFSET),
            debug_val
            ))
        resource = resource + 1

    print( "--------  ------------------------------------------------------------------------------  ---------------------------------  --------------------------------------------------------  -----------------------------------")
    print()

#--------------------------------------------------------------------------------------

################################################
# MAIN:
def main():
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
    
    print()
    print( "Command: DumpLevels -slot=%d -st_tch=%d -sp_tch=%d -Levels=%d -Modes=%d" % (slot, start_tch, stop_tch, levels, modes))
    print()
    
    if (levels == 1):
        dumpLevels (slot, start_tch, stop_tch)
    
    if (modes == 1):
        dumpModes (slot, start_tch, stop_tch)
    
    sys.exit()
    
    #--------------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
    
