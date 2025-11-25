#!/usr/bin/python3
import time
from . import find
import math

from .tbus import *
from ..generic.registry import registry
from ..generic.utils import mem32, ltoa, feng, scale
from .regfile import *
from .mem import *
from .peek import peek
from .poke import poke

TEMP_SRC_TONE_SEQ_FTW_LSB = (PRISM.SRC_TONE_SEQ_DATA_LSB_arr[0]) ## (0.25)
TEMP_SRC_TONE_SEQ_ASF_LSB = (PRISM.SRC_TONE_SEQ_DATA_LSB_arr[1]) ## 81.17676 (as defined in PPS Table 2: DDS DAC Parameters) = (1.0 / (2**14))
TEMP_SRC_TONE_SEQ_POW_LSB = (PRISM.SRC_TONE_SEQ_DATA_LSB_arr[2]) ## 95.877 uRad = ((2.0 * math.pi) / (2**16))

################################################################################
################################################################################
################################################################################

def decode_SRC_TONE_SEQ_CTRL(regValue):
    strt_addr       = (regValue & PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR)       >> PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR_OFFSET
    num_steps       = (regValue & PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS)       >> PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET
    step_num_in_seq = (regValue & PRISM.SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ) >> PRISM.SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ_OFFSET

    return ("Start: %d, NumSteps: %d, CurStep: %d" % (strt_addr, num_steps, step_num_in_seq))

################################################################################

dict_SRC_CSR_RUN_ST_Name = {
    0 : "IDLE",
    1 : "CFRx",
    2 : "CFRx_NXT",
    3 : "CFRX_WT",
    4 : "SEQ_STRT",
    5 : "PROF0",
    6 : "PROF0_NXT",
    7 : "PROF0_WT",
    8 : "TRIG_WT",
    9 : "SEQ_WT",
    10: "TERM",
    11: "TERM_WT"
    }

def decode_SRC_CSR_RUN_ST(run_st):
    try:
        return (dict_SRC_CSR_RUN_ST_Name[run_st])
    except:
        return ("Invalid")

# ---------------------------------------------------------------------------

def decode_SRC_CSR(regValue):
    src_csr_str = ""

    arm                 = (regValue & PRISM.SRC_CSR_ARM) >> PRISM.SRC_CSR_ARM_OFFSET
    src_csr_str += ("ARM: %-8s" % ("Armed" if arm else "Disarmed"))
    tone_en             = (regValue & PRISM.SRC_CSR_TONE_EN) >> PRISM.SRC_CSR_TONE_EN_OFFSET
    src_csr_str += (", TONE_EN: %-8s" % ("Enabled" if tone_en else "Disabled"))
    seq_busy            = (regValue & PRISM.SRC_CSR_SEQ_BUSY) >> PRISM.SRC_CSR_SEQ_BUSY_OFFSET
    src_csr_str += (", SEQ_BUSY: %-8s" % ("Busy" if seq_busy else "Idle"))
    bp_start_en         = (regValue & PRISM.SRC_CSR_BP_START_EN) >> PRISM.SRC_CSR_BP_START_EN_OFFSET
    src_csr_str += (", BP_START: %-8s" % ("Enabled" if bp_start_en else "Disabled"))
    bp_next_en          = (regValue & PRISM.SRC_CSR_BP_NEXT_EN) >> PRISM.SRC_CSR_BP_NEXT_EN_OFFSET
    src_csr_str += (", BP_NEXT: %-8s" % ("Enabled" if bp_next_en else "Disabled"))
    run_st              = (regValue & PRISM.SRC_CSR_RUN_ST) >> PRISM.SRC_CSR_RUN_ST_OFFSET
    src_csr_str += (", RUN ST: %-8s" % (decode_SRC_CSR_RUN_ST(run_st)))
    dpbusy              = (regValue & PRISM.SRC_CSR_DPBUSY) >> PRISM.SRC_CSR_DPBUSY_OFFSET
    src_csr_str += (", DPBYSY: %-8s" % ("Busy" if dpbusy else "Idle"))
    dds_asf_cal_dis     = (regValue & PRISM.SRC_CSR_DDS_ASF_CAL_DIS) >> PRISM.SRC_CSR_DDS_ASF_CAL_DIS_OFFSET
    src_csr_str += (", ASF Cal: %-8s" % ("Disabled" if dds_asf_cal_dis else "Enabled"))
##    sw_nxt_trig         = (regValue & PRISM.SRC_CSR_SW_NXT_TRIG) >> PRISM.SRC_CSR_SW_NXT_TRIG_OFFSET
##    src_csr_str += (", SW_NXT_TRIG: %-8s" % ("True" if sw_nxt_trig else "False"))
##    sw_strt_trig        = (regValue & PRISM.SRC_CSR_SW_STRT_TRIG) >> PRISM.SRC_CSR_SW_STRT_TRIG_OFFSET
##    src_csr_str += (", SW_STRT_TRIG: %-8s" % ("True" if sw_strt_trig else "False"))

    src_csr_str += ", Status: ["
    cfrx_dirty          = (regValue & PRISM.SRC_CSR_CFRX_DIRTY) >> PRISM.SRC_CSR_CFRX_DIRTY_OFFSET
    src_csr_str += "cfrx_dirty, " if cfrx_dirty else ""
    dds_freq_ovr        = (regValue & PRISM.SRC_CSR_DDS_FREQ_OVR) >> PRISM.SRC_CSR_DDS_FREQ_OVR_OFFSET
    src_csr_str += "dds_freq_ovr, " if dds_freq_ovr else ""
    dds_asf_cal_unf_ovf = (regValue & PRISM.SRC_CSR_DDS_ASF_CAL_UNF_OVF) >> PRISM.SRC_CSR_DDS_ASF_CAL_UNF_OVF_OFFSET
    src_csr_str += "dds_asf_cal_unf_ovf, " if dds_asf_cal_unf_ovf else ""
    seq_mem_ovr         = (regValue & PRISM.SRC_CSR_SEQ_MEM_OVR) >> PRISM.SRC_CSR_SEQ_MEM_OVR_OFFSET
    src_csr_str += "seq_mem_ovr, " if seq_mem_ovr else ""
    strt_trig_err       = (regValue & PRISM.SRC_CSR_STRT_TRIG_ERR) >> PRISM.SRC_CSR_STRT_TRIG_ERR_OFFSET
    src_csr_str += "strt_trig_err, " if strt_trig_err else ""
    nxt_trig_err        = (regValue & PRISM.SRC_CSR_NXT_TRIG_ERR) >> PRISM.SRC_CSR_NXT_TRIG_ERR_OFFSET
    src_csr_str += "nxt_trig_err, " if nxt_trig_err else ""
    trig_when_busy      = (regValue & PRISM.SRC_CSR_TRIG_WHEN_BUSY) >> PRISM.SRC_CSR_TRIG_WHEN_BUSY_OFFSET
    src_csr_str += "trig_when_busy, " if trig_when_busy else ""
    trig_not_armed      = (regValue & PRISM.SRC_CSR_TRIG_NOT_ARMED) >> PRISM.SRC_CSR_TRIG_NOT_ARMED_OFFSET
    src_csr_str += "trig_not_armed, " if trig_not_armed else ""
    src_csr_str += " ]"

    return src_csr_str;

################################################################################

dict_DUT_CON_Name = {
    0x0 : "Disconnect",
    0x9 : "DSP SE",
    0xA : "ALT SE",
    0xB : "LB  SE",
    0xD : "DSP DIFF",
    0xE : "ALT DIFF",
    0xF : "LB  DIFF"
    }

def decode_DUT_CONNECT_DUT_CON(dut_con):
    try:
        return (dict_DUT_CON_Name[dut_con])
    except:
        return ("Invalid")

# ---------------------------------------------------------------------------

def decode_DUT_CONNECT(regValue):
    dut_connect_str = ""

    dut_con = (regValue & PRISM.DUT_CONNECT_DUT_CON) >> PRISM.DUT_CONNECT_DUT_CON_OFFSET
    dut_connect_str += "CON: %-10s" % (decode_DUT_CONNECT_DUT_CON(dut_con))
    busy = (regValue & PRISM.DUT_CONNECT_BUSY) >> PRISM.DUT_CONNECT_BUSY_OFFSET
    dut_connect_str += ", Busy" if busy else ""
    upd_inv = (regValue & PRISM.DUT_CONNECT_UPD_INV) >> PRISM.DUT_CONNECT_UPD_INV_OFFSET
    dut_connect_str += ", UpdInv" if busy else ""

    return dut_connect_str

################################################################################

dict_VCM_CON_Name = {
    0x0 : "Ground",
    0x1 : "Internal",
    0x2 : "DUT Vcm",
    0x3 : "DUT Vcm"
    }

def decode_VCM_CONNECT_VCM_CON(dut_con):
    try:
        return (dict_VCM_CON_Name[dut_con])
    except:
        return ("Invalid")

# ---------------------------------------------------------------------------

def decode_VCM_CONNECT(regValue):
    vcm_connect_str = ""

    vcm_con = (regValue & PRISM.VCM_CONNECT_VCM_CON) >> PRISM.VCM_CONNECT_VCM_CON_OFFSET
    vcm_connect_str += "CON: %-8s" % (decode_VCM_CONNECT_VCM_CON(vcm_con))
    vcm_alt = (regValue & PRISM.VCM_CONNECT_VCM_ALT) >> PRISM.VCM_CONNECT_VCM_ALT_OFFSET
    vcm_connect_str += ", VcmAlt: %-12s" % ("Connected" if vcm_alt else "Disconnected")
    vcm_mux = (regValue & PRISM.VCM_CONNECT_VCM_MUX) >> PRISM.VCM_CONNECT_VCM_MUX_OFFSET
    vcm_connect_str += ", VcmMux: %-8s" % ("Vcm2" if vcm_mux else "Vcm1")
    busy = (regValue & PRISM.VCM_CONNECT_BUSY) >> PRISM.VCM_CONNECT_BUSY_OFFSET
    vcm_connect_str += ", Busy" if busy else ""
    upd_inv = (regValue & PRISM.VCM_CONNECT_UPD_INV) >> PRISM.VCM_CONNECT_UPD_INV_OFFSET
    vcm_connect_str += ", UpdInv" if busy else ""

    return vcm_connect_str

################################################################################

def decode_SRC_VOS_DAC_COR(regValue, params):
    src_vos_dac_cor_str = "*" if regValue & PRISM.SRC_VOS_DAC_COR_UNF_OVF else ""
    if  params['format'] == 'hexadecimal' or params['format'] == 'raw':
        src_vos_dac_cor_str += "0x%04x" % (regValue)
    elif params['format'] == 'scientific' or params['format'] == 'general':
        fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
        src_vos_dac_cor_str += fmtstr % scale(regValue, a0=0, a1=PRISM.SRC_VOS_DAC_COR_VAL_LSB, q=16, signed=True)
    else: ## params['format'] == 'default'
        src_vos_dac_cor_str += "%s" % feng(scale(regValue, a0=0, a1=PRISM.SRC_VOS_DAC_COR_VAL_LSB, q=16, signed=True), '{0:8.4f}', 'V' )
    return src_vos_dac_cor_str

################################################################################

def decode_SRC_VOS_DAC_REF(regValue, params):
    src_vos_dac_ref_str = ""
    if  params['format'] == 'hexadecimal' or params['format'] == 'raw':
        src_vos_dac_ref_str += "0x%04x" % (regValue)
    elif params['format'] == 'scientific' or params['format'] == 'general':
        fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
        src_vos_dac_ref_str += fmtstr % scale(regValue, a0=0, a1=PRISM.SRC_VOS_DAC_REF_VAL_LSB, q=16, signed=True)
    else: ## params['format'] == 'default'
        src_vos_dac_ref_str += "%s" % feng(scale(regValue, a0=0, a1=PRISM.SRC_VOS_DAC_REF_VAL_LSB, q=16, signed=True), '{0:8.4f}', 'V' )
    return src_vos_dac_ref_str

################################################################################

def decode_SRC_VCM_DAC_COR(regValue, params):
    src_vcm_dac_cor_str = "*" if regValue & PRISM.SRC_VCM_DAC_COR_UNF_OVF else ""
    if  params['format'] == 'hexadecimal' or params['format'] == 'raw':
        src_vcm_dac_cor_str += "0x%04x" % (regValue)
    elif params['format'] == 'scientific' or params['format'] == 'general':
        fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
        src_vcm_dac_cor_str += fmtstr % scale(regValue, a0=0, a1=PRISM.SRC_VCM_DAC_COR_VAL_LSB, q=16, signed=True)
    else: ## params['format'] == 'default'
        src_vcm_dac_cor_str += "%s" % feng(scale(regValue, a0=0, a1=PRISM.SRC_VCM_DAC_COR_VAL_LSB, q=16, signed=True), '{0:8.4f}', 'V' )
    return src_vcm_dac_cor_str

################################################################################

def decode_SRC_VCM_DAC_REF1(regValue, params):
    src_vcm_dac_ref1_str = ""
    if  params['format'] == 'hexadecimal' or params['format'] == 'raw':
        src_vcm_dac_ref1_str += "0x%04x" % (regValue)
    elif params['format'] == 'scientific' or params['format'] == 'general':
        fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
        src_vcm_dac_ref1_str += fmtstr % scale(regValue, a0=0, a1=PRISM.SRC_VCM_DAC_REF1_VAL_LSB, q=16, signed=True)
    else: ## params['format'] == 'default'
        src_vcm_dac_ref1_str += "%s" % feng(scale(regValue, a0=0, a1=PRISM.SRC_VCM_DAC_REF1_VAL_LSB, q=16, signed=True), '{0:8.4f}', 'V' )
    return src_vcm_dac_ref1_str

################################################################################

def decode_SRC_VCM_DAC_REF2(regValue, params):
    src_vcm_dac_ref2_str = ""
    if  params['format'] == 'hexadecimal' or params['format'] == 'raw':
        src_vcm_dac_ref2_str += "0x%04x" % (regValue)
    elif params['format'] == 'scientific' or params['format'] == 'general':
        fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
        src_vcm_dac_ref2_str += fmtstr % scale(regValue, a0=0, a1=PRISM.SRC_VCM_DAC_REF2_VAL_LSB, q=16, signed=True)
    else: ## params['format'] == 'default'
        src_vcm_dac_ref2_str += "%s" % feng(scale(regValue, a0=0, a1=PRISM.SRC_VCM_DAC_REF2_VAL_LSB, q=16, signed=True), '{0:8.4f}', 'V' )
    return src_vcm_dac_ref2_str

################################################################################

dict_RNG_SEL_Name = {
    0x0 : "20dB (0.1V)",
    0x1 : "6dB (0.5V)",
    0x2 : "Bypass (1.0V)",
    0x3 : "Disconn.(DBG)"
    }

def decode_SRC_REL_RNG_SEL(rng_sel):
    try:
        return (dict_RNG_SEL_Name[rng_sel])
    except:
        return ("Invalid")

# ---------------------------------------------------------------------------

def decode_SRC_REL(regValue):
    src_rel_str = ""

    rng_sel = (regValue & PRISM.SRC_REL_RNG_SEL) >> PRISM.SRC_REL_RNG_SEL_OFFSET
    src_rel_str += "RNG: %-13s" % (decode_SRC_REL_RNG_SEL(rng_sel))
    busy = (regValue & PRISM.SRC_REL_RNG_SEL_BUSY) >> PRISM.SRC_REL_RNG_SEL_BUSY_OFFSET
    src_rel_str += ", Busy" if busy else ""

    return src_rel_str

################################################################################
################################################################################

class SRC:
    ############################################################################
    @staticmethod
    def seq(params):
        ##
        ## SRC_TONE_SEQ_CTRL: STEP_NUM_IN_SEQ, NUM_STEPS, START_ADDR
        ## SRC_TONE_SEQ     : For sequencer dump (FTW, ASF, POW)
        ##
        resources, step, text = find.resources("SRC_TONE_SEQ_CTRL")
        pins = params.pins.filter(channels=resources, step=step)
        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[2] + 1))
        tab = " "*4
        format = "%s%*s%5s%5s%4s%4s %*s%20s  %8s %15s%15s%30s"

        print(format % (tab, nameLen,    "",     "",     "",    "",    "", resLen,         "", "SRC_TONE_SEQ_CTRL ",         "",              "",              "",                             ""))
        print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource", "START/NUM/CUR/    ", "Loc/Addr",           "FTW",           "ASF",              "POW (rad / deg)"))
        print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------", "-----/---/---/----", "--------", "-------------", "-------------", "----------------------------"))

        for pin in pins:
            reg = regfile(pin)
            src_tone_seq_ctrl_value = reg.peek(PRISM.SRC_TONE_SEQ_CTRL) & 0xFFFFFFFF
            src_tone_seq_ctrl_strt_addr_value = (src_tone_seq_ctrl_value & PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR      ) >> PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR_OFFSET
            src_tone_seq_ctrl_num_steps_value = (src_tone_seq_ctrl_value & PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS      ) >> PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET
            src_tone_seq_ctrl_step_num_in_seq = (src_tone_seq_ctrl_value & PRISM.SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ) >> PRISM.SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ_OFFSET

            start_loc = params['st'] if "st" in params else src_tone_seq_ctrl_strt_addr_value
            num_entries = params['sp'] - start_loc + 1 if "sp" in params else src_tone_seq_ctrl_num_steps_value
            num_entries = params['num'] if "num" in params else num_entries

            seq_data = SRC_TONE_SEQ(pin).read(addr = start_loc*2, num = num_entries*2);

            for ii in range(num_entries):
                location = start_loc + ii
                loc_addr_str = "%3s/%4s" % (location, location*2)
                src_tone_seq_ctrl_str = "%7d/%3d/%3d/    " % (src_tone_seq_ctrl_strt_addr_value, src_tone_seq_ctrl_num_steps_value, src_tone_seq_ctrl_step_num_in_seq)

                FTW_ii = ((seq_data[ii * 2 + 0]) & 0xFFFFFFFF) >>  0
                ASF_ii = ((seq_data[ii * 2 + 1]) & 0x3FFF0000) >> 16
                POW_ii = ((seq_data[ii * 2 + 1]) & 0x0000FFFF) >>  0
                if  params['format'] == 'hexadecimal' or params['format'] == 'raw':
                    FTW_ii_str = "0x%08x" % (FTW_ii)
                    ASF_ii_str = "0x%04x" % (ASF_ii)
                    POW_ii_str = "0x%04x" % (POW_ii)
                    pass
                elif params['format'] == 'scientific' or params['format'] == 'general':
                    fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
                    FTW_ii_str = fmtstr % scale(FTW_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_FTW_LSB, q=32, signed=False)
                    ASF_ii_str = fmtstr % scale(ASF_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_ASF_LSB, q=14, signed=False)
                    POW_ii_str = fmtstr % scale(POW_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_POW_LSB, q=16, signed=False)
                    POW_ii_str += " / "
                    POW_ii_str += fmtstr % (scale(POW_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_POW_LSB, q=16, signed=False) * 180 / math.pi)
                    pass
                else: ## params['format'] == 'default'
                    ## feng(stime, '{0:8.4f}', 'S')
                    FTW_ii_str = "%s" % feng(scale(FTW_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_FTW_LSB, q=32, signed=False), '{0:8.4f}', 'Hz' )
                    ASF_ii_str = "%s" % feng(scale(ASF_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_ASF_LSB, q=14, signed=False), '{0:8.4f}', 'V'  )
                    POW_ii_str = "%s" % feng(scale(POW_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_POW_LSB, q=16, signed=False), '{0:8.4f}', 'rad')
                    POW_ii_str += " / "
                    POW_ii_str += "%s" % feng(scale(POW_ii, a0=0, a1=TEMP_SRC_TONE_SEQ_POW_LSB, q=16, signed=False) * 180 / math.pi, '{0:8.4f}', 'deg')
                    pass

                if ii == 0:
                    print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, src_tone_seq_ctrl_str, loc_addr_str, FTW_ii_str, ASF_ii_str, POW_ii_str))
                else:
                    print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen,              "",                    "", loc_addr_str, FTW_ii_str, ASF_ii_str, POW_ii_str))
            pass
        pass

    ############################################################################
    @staticmethod
    def seqclear(params):
        ##
        ## SRC_TONE_SEQ     : Sequencer memory clearing
        ##
        resources, step, text = find.resources("SRC_TONE_SEQ")
        pins = params.pins.filter(channels=resources, step=step)
        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[2] + 1))
        tab = " "*4
        format = "%s%*s%5s%5s%4s%4s %*s"

        start_loc = params['st'] if "st" in params else 0
        num_entries = params['sp'] - start_loc + 1 if "sp" in params else 512 - start_loc
        num_entries = params['num'] if "num" in params else num_entries

        print("Clearing SRC_TONE_SEQ (Loc/Address: %d/%d, NumSeqEntries:%d) for:" % (start_loc, start_loc*2, num_entries))
        print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource"))
        print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------"))

        zerodata = [0]*num_entries*2
        for pin in pins:
            print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName))
            reg = regfile(pin)
            SRC_TONE_SEQ(pin).write(addr = start_loc*2, data = zerodata);
        pass

    ############################################################################
    @staticmethod
    def start(params):
        ## Step 1 : Stop the existing pins
        SRC.stop(params)

        resources, step, text = find.resources("SRC_CSR")
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing SRC_CSR
        for pin in pins:
            reg = regfile(pin)

            ## Step 2 : Clear the alarms
            ## reg.write(SRC_CSR, SRC_CSR_DDS_FREQ_OVR | SRC_CSR_DDS_ASF_CAL_UNF_OVF); // clear alarms
            regName = "SRC_CSR"
            regValue = (((1 << PRISM.SRC_CSR_DDS_FREQ_OVR_OFFSET       ) & PRISM.SRC_CSR_DDS_FREQ_OVR       ) |
                        ((1 << PRISM.SRC_CSR_DDS_ASF_CAL_UNF_OVF_OFFSET) & PRISM.SRC_CSR_DDS_ASF_CAL_UNF_OVF))
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

            ## Step 3 : ARM the SRC (enable & disarm followed by arm)
            regName = "SRC_CSR"
            regValue = ((PRISM.SRC_CSR_TONE_EN_WE | ((1 << PRISM.SRC_CSR_TONE_EN_OFFSET) & PRISM.SRC_CSR_TONE_EN)) |
                        (PRISM.SRC_CSR_ARM_WE     | ((0 << PRISM.SRC_CSR_ARM_OFFSET    ) & PRISM.SRC_CSR_ARM)))
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
            regValue = ((PRISM.SRC_CSR_ARM_WE     | ((1 << PRISM.SRC_CSR_ARM_OFFSET    ) & PRISM.SRC_CSR_ARM)))
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

            ## Step 4 : Wait for settling
            time.sleep(0.002)

            ## Step 5 : Perform CPU start
            regName = "SRC_CSR"
            regValue = (1 << PRISM.SRC_CSR_SW_STRT_TRIG_OFFSET) & PRISM.SRC_CSR_SW_STRT_TRIG
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
        pass

    ############################################################################
    @staticmethod
    def next(params):
        resources, step, text = find.resources("SRC_CSR")
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing SRC_CSR
        for pin in pins:
            reg = regfile(pin)

            ## CPU Next command
            regName = "SRC_CSR"
            regValue = (1 << PRISM.SRC_CSR_SW_NXT_TRIG_OFFSET) & PRISM.SRC_CSR_SW_NXT_TRIG
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
        pass

    ############################################################################
    @staticmethod
    def stop(params):
        resources, step, text = find.resources("SRC_CSR")
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing SRC_CSR
        for pin in pins:
            reg = regfile(pin)

            ## Stop the SRC channel (disable & disarm)
            regName = "SRC_CSR"
            regValue = ((PRISM.SRC_CSR_TONE_EN_WE | ((0 << PRISM.SRC_CSR_TONE_EN_OFFSET) & PRISM.SRC_CSR_TONE_EN)) |
                        (PRISM.SRC_CSR_ARM_WE     | ((0 << PRISM.SRC_CSR_ARM_WE_OFFSET ) & PRISM.SRC_CSR_ARM    )))
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
        pass

    ############################################################################
    @staticmethod
    def setup(params):
        ##
        ## SRC_TONE_SEQ_CTRL: STEP_NUM_IN_SEQ, NUM_STEPS, START_ADDR
        ## SRC_CSR control: BP_EVENT_DIS, DDS_ASF_CAL_DIS, ARM, TONE_EN
        ## Other setup:
        ##                  DUT_CONNECT, VCM_CONNECT
        ##                  SRC_VOS_DAC_COR, SRC_VOS_DAC_REF
        ##                  SRC_VCM_DAC_COR, SRC_VCM_DAC_REF1, SRC_VCM_DAC_REF2
        ##                  SRC_REL, EVMAP, Trigger Delay
        ##

        user_defined_setup = False
        dds_ftw = 100e6
        if '--ftw' in params['options']:
            dds_ftw = params['ftw']
            user_defined_setup = True
        dds_asf = 1
        if '--asf' in params['options']:
            dds_asf = params['asf']
            user_defined_setup = True
        dds_pow = 0
        if '--pow' in params['options']:
            dds_pow = params['pow']
            user_defined_setup = True
        if '--pow_deg' in params['options']:
            dds_pow = params['pow_deg'] * math.pi / 180
            user_defined_setup = True
        if params['verbose'] > 2: print("    src setup with dds_ftw=%f, dds_asf=%f, dds_pow=%f" % (dds_ftw, dds_asf, dds_pow))

        ## Step 1 : Update the setup (if required)
        if user_defined_setup:
            min_dds_ftw = 0
            max_dds_ftw = 200e6
            if dds_ftw < min_dds_ftw or dds_ftw > max_dds_ftw:
                print("Invalid DDS Frequency Tuning Word (FTW): %g supplied. Valid range is Min: %g, Max: %g" % (dds_ftw, min_dds_ftw, max_dds_ftw))
                return
            min_dds_asf = 0
            max_dds_asf = 1
            if dds_asf < min_dds_asf or dds_asf > max_dds_asf:
                print("Invalid DDS Amplitude Sclaing Factor (ASF): %g supplied. Valid range is Min: %g, Max: %g" % (dds_asf, min_dds_asf, max_dds_asf))
                return

            # Stop the SRC channel
            SRC.stop(params)

            resources, step, text = find.resources("SRC_TONE_SEQ")
            pins = params.pins.filter(channels=resources, step=step)
            for pin in pins:
                reg = regfile(pin)
                # Program SRC_REL          (use "prism switch --connect=SRC_RNG_20DB" to select correct range)
                # Program SRC_VOS_DAC_REF  (use "prism src vos <float>" to setup correct VOS value)
                # Program SRC_VCM_DAC_REF1 (use "prism src vcm <float>" to setup correct VCM value)
                # Program SRC_TONE_SEQ with FTW, ASF and POW value (at SRC_TONE_SEQ_P=100
                src_tone_seq_ftw = (int(dds_ftw / TEMP_SRC_TONE_SEQ_FTW_LSB) <<  0) & 0xFFFFFFFF
                src_tone_seq_asf = (int(dds_asf / TEMP_SRC_TONE_SEQ_ASF_LSB) << 16) & 0x3FFF0000
                src_tone_seq_pow = (int(dds_pow / TEMP_SRC_TONE_SEQ_POW_LSB) <<  0) & 0x0000FFFF
                regName = "SRC_TONE_SEQ_P"
                regValue = 100*2
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-17s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
                
                regName = "SRC_TONE_SEQ"
                regValue = src_tone_seq_ftw
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-17s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

                regName = "SRC_TONE_SEQ"
                regValue = src_tone_seq_asf | src_tone_seq_pow
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-17s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

                # Program SRC_TONE_SEQ_CTRL with STRT_ADDR=100, NUM_STEPS=1
                regName = "SRC_TONE_SEQ_CTRL"
                regValue = (PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS_WE | ((  1 << PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET) & PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS) |
                            PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR_WE | ((100 << PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR_OFFSET) & PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR));
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-17s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
                pass
            pass
        
        ## Step 2 : Display the setup
        resources, step, text = find.resources("SRC_TONE_SEQ_CTRL")
        pins = params.pins.filter(channels=resources, step=step)
        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[2] + 1))
        tab = " "*4
        format = "%s%*s%5s%5s%4s%4s %*s"

        print(format % (tab, nameLen,    "",     "",     "",    "",    "", resLen,         ""))
        print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource"))
        print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------"))

        for pin in pins:
            print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName))
            print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------"))

            reg = regfile(pin)
            src_tone_seq_ctrl_value = reg.peek(PRISM.SRC_TONE_SEQ_CTRL) & 0xFFFFFFFF
            src_csr_value           = reg.peek(PRISM.SRC_CSR)           & 0xFFFFFFFF
            dut_connect_value       = reg.peek(PRISM.DUT_CONNECT)       & 0xFFFFFFFF
            vcm_connect_value       = reg.peek(PRISM.VCM_CONNECT)       & 0xFFFFFFFF
            src_vos_dac_cor_value   = reg.peek(PRISM.SRC_VOS_DAC_COR)   & PRISM.SRC_VOS_DAC_COR_VAL
            src_vos_dac_ref_value   = reg.peek(PRISM.SRC_VOS_DAC_REF)   & PRISM.SRC_VOS_DAC_REF_VAL
            src_vcm_dac_cor_value   = reg.peek(PRISM.SRC_VCM_DAC_COR)   & PRISM.SRC_VCM_DAC_COR_VAL
            src_vcm_dac_ref1_value  = reg.peek(PRISM.SRC_VCM_DAC_REF1)  & PRISM.SRC_VCM_DAC_REF1_VAL
            src_vcm_dac_ref2_value  = reg.peek(PRISM.SRC_VCM_DAC_REF2)  & PRISM.SRC_VCM_DAC_REF2_VAL
            src_rel_value           = reg.peek(PRISM.SRC_REL)           & 0xFFFFFFFF
            print("%s%s%20s (0x%08x): %s" % (tab, tab, 'SRC_TONE_SEQ_CTRL', src_tone_seq_ctrl_value, decode_SRC_TONE_SEQ_CTRL(src_tone_seq_ctrl_value)))
            print("%s%s%20s (0x%08x): %s" % (tab, tab, 'SRC_CSR',           src_csr_value,           decode_SRC_CSR(src_csr_value)))
            print("%s%s%20s (0x%08x): %s" % (tab, tab, 'DUT_CONNECT',       dut_connect_value,       decode_DUT_CONNECT(dut_connect_value)))
            print("%s%s%20s (0x%08x): %s" % (tab, tab, 'VCM_CONNECT',       vcm_connect_value,       decode_VCM_CONNECT(vcm_connect_value)))
            print("%s%s%20s (0x%08x): %s, %20s (0x%08x): %s" % (tab, tab,
                                                                'SRC_VOS_DAC_COR', src_vos_dac_cor_value, decode_SRC_VOS_DAC_COR(src_vos_dac_cor_value, params),
                                                                'SRC_VOS_DAC_REF', src_vos_dac_ref_value, decode_SRC_VOS_DAC_REF(src_vos_dac_ref_value, params)))
            print("%s%s%20s (0x%08x): %s, %20s (0x%08x): %s, %20s (0x%08x): %s" % (tab, tab,
                                                                                   'SRC_VCM_DAC_COR',  src_vcm_dac_cor_value,  decode_SRC_VCM_DAC_COR (src_vcm_dac_cor_value,  params),
                                                                                   'SRC_VCM_DAC_REF1', src_vcm_dac_ref1_value, decode_SRC_VCM_DAC_REF1(src_vcm_dac_ref1_value, params),
                                                                                   'SRC_VCM_DAC_REF2', src_vcm_dac_ref2_value, decode_SRC_VCM_DAC_REF2(src_vcm_dac_ref2_value, params)))
            print("%s%s%20s (0x%08x): %s" % (tab, tab, 'SRC_REL',           src_rel_value,           decode_SRC_REL(src_rel_value)))
            print("%s%s%20s (0x%08x): %s" % (tab, tab, 'TRIGGER',                       0,           "Use \"prism trigger dump\" for trigger setup"))
            print()
            pass
        pass

    ############################################################################
    @staticmethod
    def vcm1(params):
        if len(params['args']) < 3:
            params.args = [ "peek", "SRC_VCM_DAC_REF1" ]
            peek(params)
            return
        else:
            voltage = float(params['args'][2])
            regValue = scale(voltage, a0=0, a1=1.0/PRISM.SRC_VCM_DAC_REF1_VAL_LSB, q=16, signed=True) & PRISM.SRC_VCM_DAC_REF1_VAL
            ## print "voltage: %f, regValue: 0x%04x (%d)" % (voltage, regValue, regValue)
            params.args = [ "poke", "SRC_VCM_DAC_REF1", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

    ############################################################################
    @staticmethod
    def vcm2(params):
        if len(params['args']) < 3:
            params.args = [ "peek", "SRC_VCM_DAC_REF2" ]
            peek(params)
            return
        else:
            voltage = float(params['args'][2])
            regValue = scale(voltage, a0=0, a1=1.0/PRISM.SRC_VCM_DAC_REF2_VAL_LSB, q=16, signed=True) & PRISM.SRC_VCM_DAC_REF2_VAL
            ## print "voltage: %f, regValue: 0x%04x (%d)" % (voltage, regValue, regValue)
            params.args = [ "poke", "SRC_VCM_DAC_REF2", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

    ############################################################################
    @staticmethod
    def vos(params):
        if len(params['args']) < 3:
            params.args = [ "peek", "SRC_VOS_DAC_REF" ]
            peek(params)
            return
        else:
            voltage = float(params['args'][2])
            regValue = scale(voltage, a0=0, a1=1.0/PRISM.SRC_VOS_DAC_REF_VAL_LSB, q=16, signed=True) & PRISM.SRC_VOS_DAC_REF_VAL
            ## print "voltage: %f, regValue: 0x%04x (%d)" % (voltage, regValue, regValue)
            params.args = [ "poke", "SRC_VOS_DAC_REF", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

    ############################################################################
    @staticmethod
    def usage(params):
        print(registry['help']['commands']['src'])

    ############################################################################
    @staticmethod
    def dispatch(params):
        if   "seq"      in params['args']: SRC.seq(params)
        elif "seqclear" in params['args']: SRC.seqclear(params)
        elif "setup"    in params['args']: SRC.setup(params)
        elif "start"    in params['args']: SRC.start(params)
        elif "next"     in params['args']: SRC.next(params)
        elif "stop"     in params['args']: SRC.stop(params)
        elif "vcm"      in params['args']: SRC.vcm1(params)
        elif "vcm1"     in params['args']: SRC.vcm1(params)
        elif "vcm2"     in params['args']: SRC.vcm2(params)
        elif "vos"      in params['args']: SRC.vos(params)
        else: SRC.usage(params)
        pass


################################################################################
################################################################################

registry['commands']['src'] = SRC.dispatch, "SRC(AWG) commands"
registry['help']['commands']['src'] = """
    src setup [--ftw=<float>] [--asf=<float>] [--pow=<float> | --pow_deg=<float>] - To setup / displays SRC execution setup (includes SRC_CSR, SRC_TONE_SEQ_CTRL, DUT_CONNECT, VCM_CONNECT, SRC_VOS_DAC*, SRC_VCM_DAC*, SRC_REL)
    src seq [options]          - Displays SRC sequence  setup (includes SRC_TONE_SEQ_CTRL, SRC_TONE_SEQ)
    src start | stop | next    - To generate CPU based start, stop, next event for the SRC channel based on last setup
    src seqclear [options]     - Clears SRC sequence memory
    src vcm | vcm1 [<float>]   - Display [Set <float>] the SRC_VCM_DAC_REF1 (used for Vcm mode = Internal DAC)
    src vcm2 [<float>]         - Display [Set <float>] the SRC_VCM_DAC_REF2 (used for Vcm mode = Ground)
    src vos  [<float>]         - Display [Set <float>] the SRC_VOS_DAC_REF

        Options
            --format = raw, default
            --raw      same as --format = raw
            --radix  = 2..16. Displays register raw value in specified radix. Default is 16.
            --st     = #num     // Start location for sequence (defaults to SRC_TONE_SEQ_CTRL.STRT_ADDR)
            --sp     = #num     // Stop  location for sequence
            --num    = #num     // Number of sequence locations (default to SRC_TONE_SEQ_CTRL.NUM_STEPS)

Examples:
    prism src seq      --pins=<PinName>   # To display SRC sequence for given <PinName>
    prism src setup    --pins=<PinName>   # To display SRC setup information for given <PinName>
    prism src setup --ftw=180e6 --asf=0.4 --pow_deg=90 --pins=<PinName>   # To setup SRC for given <PinName>, ASF=180MHz, ASF=0.4, POW=90 degree
    prism src seqclear --pins=<PinName>   # To clear the SRC sequence for given <PinName>
    prism src vcm 1.2  --pins=<PinName>   # To program the VCM DAC to 1.2V
    prism src vos -0.2 --pins=<PinName>   # To program the VOS DAC to -0.2V
    prism src start                       # To start the SRC channel
    prism src stop                        # To stop  the SRC channel
"""

################################################################################
