#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_MP1 import *

#--------------------------------------------------------------------------------------

marker_lsb = 1.220703125
pins_per_port = 12

slot = 17
start_tch = 0
stop_tch = 11
debug = 0

usage = """DumpMptTiming dumps the low speed setup and timing registers for the MP1 digital instrument.

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 17
    -st_tch=n   : TCH start (0..83), default = 0
    -sp_tch=n   : TCH stop  (0..83), default = 11
    -debug=1    : To print additional debug information
"""

#--------------------------------------------------------------------------------------

def intOrHexConvert (param) :
    if (param.startswith("0x")) :
        return int(param, 16)
    else :
        return int(param)

#--------------------------------------------------------------------------------------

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
        if (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = intOrHexConvert(asplit[1])
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-st_tch"):
            start_tch = intOrHexConvert(asplit[1])
            if ((start_tch < 0) or (start_tch > 83)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = intOrHexConvert(asplit[1])
            if ((stop_tch < 0) or (stop_tch > 83)) :
                err = 1
        elif (cmd == "-debug"):
            debug = intOrHexConvert(asplit[1])
            if ((debug < 0) or (debug > 1)) :
                err = 1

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

def decode_PE_DRV_CTL(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_DRV_CTL_DIG_CON):
        buffer += "DIG_CON=1, "
    else :
        buffer += "DIG_CON=0, "

    if (value & SEG1.PAT.PE_DRV_CTL_VI_CON):
        buffer += "VI_CON=1, "
    else :
        buffer += "VI_CON=0, "

    if (value & SEG1.PAT.PE_DRV_CTL_DBG_MODE):
        buffer += "In debug mode, "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_PE_DRV_CTL(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_DRV_CTL_DIG_CON):
        buffer += "DIG_CON=1, "
    else :
        buffer += "DIG_CON=0, "

    if (value & SEG1.PAT.PE_DRV_CTL_VI_CON):
        buffer += "VI_CON=1, "
    else :
        buffer += "VI_CON=0, "

    if (value & SEG1.PAT.PE_DRV_CTL_DBG_MODE):
        buffer += "In debug mode, "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

dict_DUT_PIN_CFG = {
    0 : "Input, ",
    1 : "Output, ",
    2 : "Bi-directional, "
    }

def DUT_PIN_CFG_Name (code) :
    try :
        return (dict_DUT_PIN_CFG[code])
    except :
        return ("DUT_PIN_CFG=??, ")

def decode_DUT_PIN_CFG(value) :
    buffer = "("

    buffer += DUT_PIN_CFG_Name(value & SEG1.PAT.DUT_PIN_MODE_MODE)
        
    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_PE_ALIGN_CSR(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_ALIGN_CSR_EN):
        buffer += "ALIGN-EN=1, "
    else:
        buffer += "ALIGN-EN=0, "

    if (value & SEG1.PAT.PE_ALIGN_CSR_EN):
        if (value & SEG1.PAT.PE_ALIGN_CSR_CTL):
            buffer += "MSTR, "
        else:
            buffer += "SLAVE_TO_PORT="
            data = value & SEG1.PAT.PE_ALIGN_CSR_SLV_SEL
            buffer += str(data >> SEG1.PAT.PE_ALIGN_CSR_SLV_SEL_OFFSET)
            buffer += ", "

    if (value & SEG1.PAT.PE_ALIGN_CSR_UI_OS):
        buffer += "UI_OS=1 (180 deg), "
    else:
        buffer += "UI_OS=0 (0 deg), "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_PE_RX_PHASE_SHIFT(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_RX_PHASE_SHIFT_HALFUI):
        buffer += "HALFUI=1 (180 deg), "
    else:
        buffer += "HALFUI=0 (0 deg), "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_PE_CH_CMP_PATH_CTL(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC):
        buffer += "DIFF=1, "
    else:
        buffer += "DIFF=0, "

    if not (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_SEL_CA_SRC):  ## only expect mux selection 1
        buffer += "SEL_CA_SRC=??, "

    if (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_TOGGLE_MODE):  ## only expect mux selection 0
        buffer += "TOGGLE_MODE=??, "

    if (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_SEL_SYNCH_CA_OUT):  ## only expect mux selection 0
        buffer += "SEL_SYNCH_CA_OUT=??, "

    if not (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT):  ## only expect mux selection 1
        buffer += "SEL_COMP_A_OUT=??, "

    if (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_SEL_FEA_CA):
        buffer += "FEA=1, "
    else:
        buffer += "FEA=0, "

    if (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_SEL_CA):
        buffer += "FD=1, "
    else:
        buffer += "FD=0, "

    if (value & SEG1.PAT.PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY):
        buffer += "CK_POL=1 (180 deg), "
    else:
        buffer += "CK_POL=0 (0 deg), "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

dict_SEL_SYNC_D_SRC = {
    0 : "DIFF=0, ",
    1 : "DIFF=1, "
    }

def SEL_SYNC_D_SRC_Name (code) :
    try :
        return (dict_SEL_SYNC_D_SRC[code])
    except :
        return ("DIFF=??, ")

    
def decode_PE_CH_DA_PATH_CTL(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_SEL_PAT_DA):
        buffer += "Synch-Data-Path, " ## normal pattern data path
        differential = (value & SEG1.PAT.PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC) >> SEG1.PAT.PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET
        buffer += SEL_SYNC_D_SRC_Name(differential)
        if (differential == 1):
            if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_1_2_POL):
                buffer += "POL=1, "
            else:
                buffer += "POL=0, "
    else:
        buffer += "Asynch-Data-Path, " ## forced low speed data path
        if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_SEL_ASYNC_DA): ## only expect mux selection 0
            buffer += "SEL_ASYNC_DA=??, "
        else:
            if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_SEL_DIAG_D): ## only expect mux selection 0
                buffer += "SEL_DIAG_D=??, "
            else:
                if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_SP_D):
                    buffer += "Static-Low, "
                else:
                    buffer += "Static-High, "

    if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_SEL_FEA_DA):
        buffer += "FEA=1, "
    else:
        buffer += "FEA=0, "

    if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_SEL_FD_DA):
        buffer += "FD=1, "
    else:
        buffer += "FD=0, "

    if (value & SEG1.PAT.PE_CH_DA_PATH_CTL_HIZ_MD):
        buffer += "Vtt, "
    else:
        buffer += "HiZ, "
        
    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_PE_CH_EN_PATH_CTL(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_CH_EN_PATH_CTL_SEL_PAT_EN):
        buffer += "Synch-En-Path, " ## normal pattern enable path
        if not (value & SEG1.PAT.PE_CH_EN_PATH_CTL_SEL_ASYNC_EN):  ## only expect mux selection 1
            buffer += "SEL_SYNC_EN=??, "
            
    else:
        buffer += "Asynch-En-Path, " ## forced low speed enable path
        if (value & SEG1.PAT.PE_CH_EN_PATH_CTL_SEL_ASYNC_EN):
            buffer += "SEL_ASYNC_EN=??, "
        else:
            if (value & SEG1.PAT.PE_CH_EN_PATH_CTL_SEL_DIAG_EN): ## only expect mux selection 0
                buffer += "SEL_DIAG_EN=??, "
            else:
                if (value & SEG1.PAT.PE_CH_EN_PATH_CTL_SP_EN):
                    buffer += "Static-On, "
                else:
                    buffer += "Static-Off, "

    if (value & SEG1.PAT.PE_CH_EN_PATH_CTL_SEL_FEA_EN):
        buffer += "FEA=1, "
    else:
        buffer += "FEA=0, "

    if (value & SEG1.PAT.PE_CH_EN_PATH_CTL_SEL_FD_EN):
        buffer += "FD=1, "
    else:
        buffer += "FD=0, "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_PE_CH_PWR_DN3(value) :
    buffer = "("

    if (value & SEG1.PAT.PE_CH_PWR_DN3_DIFF_COMP_ON):
        buffer += "DIFF-CMP-PWR=1, "
    else:
        buffer += "DIFF-CMP-PWR=0, "

    if (value & SEG1.PAT.PE_CH_PWR_DN3_COMP_A_ON):
        buffer += "CMP-PWR=1, "
    else:
        buffer += "CMP-PWR=0, "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_PIN_STATE(value) :
    buffer = "("

    if (value & SEG1.PAT.PIN_STATE_CMP_EN):
        buffer += "CMP=Pattern, "
    else:
        buffer += "CMP=Mask, "

    if (value & SEG1.PAT.PIN_STATE_DRV_EN):
        buffer += "DRV-EN=On, "
    else:
        buffer += "DRV-EN=Off, "

    if (value & SEG1.PAT.PIN_STATE_DRV_DAT):
        buffer += "DRV-DAT=High, "
    else:
        buffer += "DRV-DAT=Low, "

    if (value & SEG1.PAT.PIN_STATE_XOR_EN):
        if ((value & SEG1.PAT.PIN_STATE_XOR_EN)>>6 == 0x1):
            buffer += "XOR=EN_MAP_A, "
        elif ((value & SEG1.PAT.PIN_STATE_XOR_EN)>>7 == 0x1):
            buffer += "XOR=EN_MAP_B, "
    else:
        buffer += "XOR=DISABLED, "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_DUT_PIN_MODE(value) :
    buffer = "("
    if (value & SEG1.PAT.DUT_PIN_MODE_MODE):
        buffer += "SDR, "
    else :
        buffer += "DDR, "

    buffer = buffer.rstrip("\,\ ")
    buffer = buffer + ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_TX_T0_OFFSET_PE(value) :

    buffer = ""
    fvalue = ((value >> SEG1.PAT.TX_T0_OFFSET_PE_VAL_OFFSET) & SEG1.PAT.TX_T0_OFFSET_PE_VAL) * marker_lsb
    if (fvalue < 1000.0):
        buffer += "(%fps)" % (fvalue)
    elif (fvalue < 1000000.0):
        fvalue = fvalue / 1000.0
        buffer += "(%fns)" % (fvalue)
    else:
        buffer += "(*ERR*)"

    return buffer

#--------------------------------------------------------------------------------------

def decode_RX_T0_OFFSET_PE(value) :

    buffer = ""
    fvalue = ((value >> SEG1.PAT.RX_T0_OFFSET_PE_VAL_OFFSET) & SEG1.PAT.RX_T0_OFFSET_PE_VAL) * marker_lsb
    if (fvalue < 1000.0):
        buffer += "(%fps)" % (fvalue)
    elif (fvalue < 1000000.0):
        fvalue = fvalue / 1000.0
        buffer += "(%fns)" % (fvalue)
    else:
        buffer += "(*ERR*)"

    return buffer

#--------------------------------------------------------------------------------------

def decode_PE_ALIGN_STEPS(value) :

    buffer = ""
    ivalue = (value & SEG1.PAT.PE_ALIGN_STEPS_BIG) >> SEG1.PAT.PE_ALIGN_STEPS_BIG_OFFSET
    fvalue = ivalue * marker_lsb
    buffer += "BIG: %d (%fps), " % (ivalue, fvalue)

    ivalue = (value & SEG1.PAT.PE_ALIGN_STEPS_MED) >> SEG1.PAT.PE_ALIGN_STEPS_MED_OFFSET
    fvalue = ivalue * marker_lsb
    buffer += "MED: %d (%fps), " % (ivalue, fvalue)

    ivalue = (value & SEG1.PAT.PE_ALIGN_STEPS_SM) >> SEG1.PAT.PE_ALIGN_STEPS_SM_OFFSET
    fvalue = ivalue * marker_lsb
    buffer += "SM: %d (%fps)" % (ivalue, fvalue)

    return buffer

#--------------------------------------------------------------------------------------

def dumpSetup (slot, start_tch, stop_tch) :
    resource = start_tch
    do_once = 1
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        dut_pin_cfg =        reg.read(SEG1.PAT.DUT_PIN_CFG)
        pe_drv_ctl =         reg.read(SEG1.PAT.PE_DRV_CTL)
        dut_pin_mode =       reg.read(SEG1.PAT.DUT_PIN_MODE)
        pe_align_csr =       reg.read(SEG1.PAT.PE_ALIGN_CSR)
        pe_rx_phase_shift =  reg.read(SEG1.PAT.PE_RX_PHASE_SHIFT)
        pe_ch_cmp_path_ctl = reg.read(SEG1.PAT.PE_CH_CMP_PATH_CTL)
        pe_ch_da_path_ctl =  reg.read(SEG1.PAT.PE_CH_DA_PATH_CTL)
        pe_ch_en_path_ctl =  reg.read(SEG1.PAT.PE_CH_EN_PATH_CTL)
        pe_ch_pwr_dn3 =      reg.read(SEG1.PAT.PE_CH_PWR_DN3)
        pin_state =          reg.read(SEG1.PAT.PIN_STATE)
        tx_t0_offset_pe =    reg.read(SEG1.PAT.TX_T0_OFFSET_PE)
        rx_t0_offset_pe =    reg.read(SEG1.PAT.RX_T0_OFFSET_PE)
        pe_align_steps =     reg.read(SEG1.PAT.PE_ALIGN_STEPS)

        port = resource / pins_per_port
        port_chan = resource % pins_per_port
        if (port_chan == 10):
            print("Slot: %2d, P%dCP, Channel: %2d" % (slot, port, resource))
        elif (port_chan == 11):
            print("Slot: %2d, P%dCN, Channel: %2d" % (slot, port, resource))
        else:
            print("Slot: %2d, P%dD%d, Channel: %2d" % (slot, port, port_chan, resource))

        if (do_once == 1):
            reg.write(SEG1.PAT.DDS_INST, (1 << SEG1.PAT.DDS_INST_RW_CTRL_OFFSET) | (6 << SEG1.PAT.DDS_INST_INST_OFFSET));
            ddsL = reg.read(SEG1.PAT.DDS_DATA_L);
            ddsU = reg.read(SEG1.PAT.DDS_DATA_U);
            FTW = ((ddsU & 0xFFFF) << 32) | ddsL;
            hw_per = ((2.0 * 80.0e-9 * FTW) / (1 << 48));
            print("    HW period:           %fns" % (hw_per * 1.0e9))
            print("    Bit cell period:     %fns" % (hw_per * 1.0e9 / 8.0))
            repdec_rate = reg.read(SEG1.PAT.REPDEC_RATE);
            print("    REPDEC_RATE:         %d" % (repdec_rate))
            mode = reg.read(SEG1.PAT.MPAT_CSR)
            if mode & SEG1.PAT.MPAT_CSR_HS_RC:
                print("    MODE:                1066Mb (4 port)\n")
            else :
                print("    MODE:                800Mb (7 port)\n")
            do_once = 0
            
        print("    DUT_PIN_CFG          0x%08x %s" % (dut_pin_cfg,        decode_DUT_PIN_CFG(dut_pin_cfg)))
        print("    PE_DRV_CTL           0x%08x %s" % (pe_drv_ctl,         decode_PE_DRV_CTL(pe_drv_ctl)))
        print("    PE_CH_DA_PATH_CTL    0x%08x %s" % (pe_ch_da_path_ctl,  decode_PE_CH_DA_PATH_CTL(pe_ch_da_path_ctl)))
        print("    PE_CH_EN_PATH_CTL    0x%08x %s" % (pe_ch_en_path_ctl,  decode_PE_CH_EN_PATH_CTL(pe_ch_en_path_ctl)))
        print("    PE_CH_CMP_PATH_CTL   0x%08x %s" % (pe_ch_cmp_path_ctl, decode_PE_CH_CMP_PATH_CTL(pe_ch_cmp_path_ctl)))
        print("    PIN_STATE            0x%08x %s" % (pin_state,          decode_PIN_STATE(pin_state)))
        print("    PE_CH_PWR_DN3        0x%08x %s" % (pe_ch_pwr_dn3,      decode_PE_CH_PWR_DN3(pe_ch_pwr_dn3)))
        print("    PE_ALIGN_CSR         0x%08x %s" % (pe_align_csr,       decode_PE_ALIGN_CSR(pe_align_csr)))
        print("    PE_RX_PHASE_SHIFT    0x%08x %s" % (pe_rx_phase_shift,  decode_PE_RX_PHASE_SHIFT(pe_rx_phase_shift)))
        print("    DUT_PIN_MODE         0x%08x %s" % (dut_pin_mode,       decode_DUT_PIN_MODE(dut_pin_mode)))
        print("    TX_T0_OFFSET_PE      0x%08x %s" % (tx_t0_offset_pe,    decode_TX_T0_OFFSET_PE(tx_t0_offset_pe)))
        print("    RX_T0_OFFSET_PE      0x%08x %s" % (rx_t0_offset_pe,    decode_RX_T0_OFFSET_PE(rx_t0_offset_pe)))
        print("    PE_ALIGN_STEPS       0x%08x %s" % (pe_align_steps,     decode_PE_ALIGN_STEPS(pe_align_steps)))
        
        resource = resource + 1

    # the following code is the Gremlin detector
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(start_tch)+"]"))
    rx_clk_dly_os_init_val = reg.read(SEG1.PAT.RX_CLK_DLY_OS) & SEG1.PAT.RX_CLK_DLY_OS_ACT
    for x in range(0, 20):
        rx_clk_dly_os_val = reg.read(SEG1.PAT.RX_CLK_DLY_OS) & SEG1.PAT.RX_CLK_DLY_OS_ACT
        if (rx_clk_dly_os_val != rx_clk_dly_os_init_val):
            print("\n")
            print("*************************************************")
            print("Unstable timing engine detected via RX_CLK_DLY_OS")
            print("*************************************************")
            print("\n")
            break;
    
#--------------------------------------------------------------------------------------

if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import CAP
import time
import InstrGeneric
from InstrGeneric import TesterBus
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
    # Display available buses on the instrument
    print("  RegBus's=",instr.listRegisterBuss())
    print()
reg = TesterBus.Register()

# --------------------------------------------------

print()
print("Command: DumpMptTiming.py -slot=%d -st_tch=%d -sp_tch=%d" % (slot, start_tch, stop_tch))
print()

dumpSetup(slot, start_tch, stop_tch)
sys.exit()

#--------------------------------------------------------------------------------------
