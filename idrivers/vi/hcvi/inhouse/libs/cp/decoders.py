#!/usr/bin/python3
#Tue Oct 28 17:15:17 2025
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class ACT_SETTLE:

    @staticmethod
    def description():
        return ['%8s%5s' % ('TIMEOUT', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(ACT_SETTLE):

        FIELD_TIMEOUT = (ACT_SETTLE & SEG1.HCVI.ACT_SETTLE_TIMEOUT) >> SEG1.HCVI.ACT_SETTLE_TIMEOUT_OFFSET
        FIELD_VAL = (ACT_SETTLE & SEG1.HCVI.ACT_SETTLE_VAL) >> SEG1.HCVI.ACT_SETTLE_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_TIMEOUT)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_AMPL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_AMPL):

        FIELD_VAL = (AWG_AMPL & SEG1.HCVI.AWG_AMPL_VAL) >> SEG1.HCVI.AWG_AMPL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_CSR:

    @staticmethod
    def description():
        return ['%7s%5s%13s%4s%5s%7s%4s%4s' % ('TR_ERR', 'BUSY', 'NUM_LOOPS_EN', 'TR', 'TYPE', 'TR_SRC', 'ARM', 'RUN'),'%7s%5s%13s%4s%5s%7s%4s%4s' % ('------', '----', '------------', '---', '----', '------', '---', '---')]

    @staticmethod
    def decode(AWG_CSR):

        FIELD_TR_ERR = (AWG_CSR & SEG1.HCVI.AWG_CSR_TR_ERR) >> SEG1.HCVI.AWG_CSR_TR_ERR_OFFSET
        FIELD_BUSY = (AWG_CSR & SEG1.HCVI.AWG_CSR_BUSY) >> SEG1.HCVI.AWG_CSR_BUSY_OFFSET
        FIELD_NUM_LOOPS_EN = (AWG_CSR & SEG1.HCVI.AWG_CSR_NUM_LOOPS_EN) >> SEG1.HCVI.AWG_CSR_NUM_LOOPS_EN_OFFSET
        FIELD_TR = (AWG_CSR & SEG1.HCVI.AWG_CSR_TR) >> SEG1.HCVI.AWG_CSR_TR_OFFSET
        FIELD_TYPE = (AWG_CSR & SEG1.HCVI.AWG_CSR_TYPE) >> SEG1.HCVI.AWG_CSR_TYPE_OFFSET
        FIELD_TR_SRC = (AWG_CSR & SEG1.HCVI.AWG_CSR_TR_SRC) >> SEG1.HCVI.AWG_CSR_TR_SRC_OFFSET
        FIELD_ARM = (AWG_CSR & SEG1.HCVI.AWG_CSR_ARM) >> SEG1.HCVI.AWG_CSR_ARM_OFFSET
        FIELD_RUN = (AWG_CSR & SEG1.HCVI.AWG_CSR_RUN) >> SEG1.HCVI.AWG_CSR_RUN_OFFSET

        return ['%7s%5s%13s%4s%5s%7s%4s%4s' % (ltoa(FIELD_TR_ERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_NUM_LOOPS_EN)[-1:],ltoa(FIELD_TR)[-1:],ltoa(FIELD_TYPE)[-1:],ltoa(FIELD_TR_SRC)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_RUN)[-1:])]

################################################################################
#
class AWG_END:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_END):

        FIELD_VAL = (AWG_END & SEG1.HCVI.AWG_END_VAL) >> SEG1.HCVI.AWG_END_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_NUM_LOOPS:

    @staticmethod
    def description():
        return ['%6s' % ('LOOPS',),'%6s' % ('-----',)]

    @staticmethod
    def decode(AWG_NUM_LOOPS):

        FIELD_LOOPS = (AWG_NUM_LOOPS & SEG1.HCVI.AWG_NUM_LOOPS_LOOPS) >> SEG1.HCVI.AWG_NUM_LOOPS_LOOPS_OFFSET

        return ['%6s' % (ltoa(FIELD_LOOPS)[-5:])]

################################################################################
#
class AWG_NUM_POINTS:

    @staticmethod
    def description():
        return ['%7s' % ('POINTS',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_NUM_POINTS):

        FIELD_POINTS = (AWG_NUM_POINTS & SEG1.HCVI.AWG_NUM_POINTS_POINTS) >> SEG1.HCVI.AWG_NUM_POINTS_POINTS_OFFSET

        return ['%7s' % (ltoa(FIELD_POINTS)[-5:])]

################################################################################
#
class AWG_RAMDAT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_RAMDAT):

        FIELD_VAL = (AWG_RAMDAT & SEG1.HCVI.AWG_RAMDAT_VAL) >> SEG1.HCVI.AWG_RAMDAT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_RAMDAT_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_RAMDAT_P):

        FIELD_ADR = (AWG_RAMDAT_P & SEG1.HCVI.AWG_RAMDAT_P_ADR) >> SEG1.HCVI.AWG_RAMDAT_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class AWG_START:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_START):

        FIELD_VAL = (AWG_START & SEG1.HCVI.AWG_START_VAL) >> SEG1.HCVI.AWG_START_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_STEP_SZ:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(AWG_STEP_SZ):

        FIELD_VAL = (AWG_STEP_SZ & SEG1.HCVI.AWG_STEP_SZ_VAL) >> SEG1.HCVI.AWG_STEP_SZ_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class AWG_TRG_TIMER:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_TRG_TIMER):

        FIELD_VAL = (AWG_TRG_TIMER & SEG1.HCVI.AWG_TRG_TIMER_VAL) >> SEG1.HCVI.AWG_TRG_TIMER_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class BAR5_MRR:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(BAR5_MRR):

        FIELD_DAT = (BAR5_MRR & SEG0.CPIN.BAR5_MRR_DAT) >> SEG0.CPIN.BAR5_MRR_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class BRDCST_EN:

    @staticmethod
    def description():
        return ['%4s' % ('SEG',),'%4s' % ('---',)]

    @staticmethod
    def decode(BRDCST_EN):

        FIELD_SEG = (BRDCST_EN & SEG0.CPIN.BRDCST_EN_SEG) >> SEG0.CPIN.BRDCST_EN_SEG_OFFSET

        return ['%4s' % (ltoa(FIELD_SEG)[-1:])]

################################################################################
#
class BRDCST_MRR:

    @staticmethod
    def description():
        return ['%5s' % ('CNT',),'%5s' % ('----',)]

    @staticmethod
    def decode(BRDCST_MRR):

        FIELD_CNT = (BRDCST_MRR & SEG0.CPIN.BRDCST_MRR_CNT) >> SEG0.CPIN.BRDCST_MRR_CNT_OFFSET

        return ['%5s' % (ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class BRDCST_MRW:

    @staticmethod
    def description():
        return ['%5s' % ('CNT',),'%5s' % ('----',)]

    @staticmethod
    def decode(BRDCST_MRW):

        FIELD_CNT = (BRDCST_MRW & SEG0.CPIN.BRDCST_MRW_CNT) >> SEG0.CPIN.BRDCST_MRW_CNT_OFFSET

        return ['%5s' % (ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class BRD_CSR:

    @staticmethod
    def description():
        return ['%4s%14s%6s%15s%11s%11s%11s%13s%13s%11s%13s%11s' % ('IE', 'FCBUS_IF_BUSY', 'CH_TO', 'LB_PRESENT_ERR', 'LB_PRESENT', 'CABLE_ERR2', 'CABLE_ERR1', 'CABLE_CHECK2', 'CABLE_CHECK1', 'PS_IRQ_ERR', 'PS_IRQ_CHECK', 'PER_SAMPLE'),'%4s%14s%6s%15s%11s%11s%11s%13s%13s%11s%13s%11s' % ('---', '-------------', '-----', '--------------', '----------', '----------', '----------', '------------', '------------', '----------', '------------', '----------')]

    @staticmethod
    def decode(BRD_CSR):

        FIELD_IE = (BRD_CSR & SEG1.HCVI.BRD_CSR_IE) >> SEG1.HCVI.BRD_CSR_IE_OFFSET
        FIELD_FCBUS_IF_BUSY = (BRD_CSR & SEG1.HCVI.BRD_CSR_FCBUS_IF_BUSY) >> SEG1.HCVI.BRD_CSR_FCBUS_IF_BUSY_OFFSET
        FIELD_CH_TO = (BRD_CSR & SEG1.HCVI.BRD_CSR_CH_TO) >> SEG1.HCVI.BRD_CSR_CH_TO_OFFSET
        FIELD_LB_PRESENT_ERR = (BRD_CSR & SEG1.HCVI.BRD_CSR_LB_PRESENT_ERR) >> SEG1.HCVI.BRD_CSR_LB_PRESENT_ERR_OFFSET
        FIELD_LB_PRESENT = (BRD_CSR & SEG1.HCVI.BRD_CSR_LB_PRESENT) >> SEG1.HCVI.BRD_CSR_LB_PRESENT_OFFSET
        FIELD_CABLE_ERR2 = (BRD_CSR & SEG1.HCVI.BRD_CSR_CABLE_ERR2) >> SEG1.HCVI.BRD_CSR_CABLE_ERR2_OFFSET
        FIELD_CABLE_ERR1 = (BRD_CSR & SEG1.HCVI.BRD_CSR_CABLE_ERR1) >> SEG1.HCVI.BRD_CSR_CABLE_ERR1_OFFSET
        FIELD_CABLE_CHECK2 = (BRD_CSR & SEG1.HCVI.BRD_CSR_CABLE_CHECK2) >> SEG1.HCVI.BRD_CSR_CABLE_CHECK2_OFFSET
        FIELD_CABLE_CHECK1 = (BRD_CSR & SEG1.HCVI.BRD_CSR_CABLE_CHECK1) >> SEG1.HCVI.BRD_CSR_CABLE_CHECK1_OFFSET
        FIELD_PS_IRQ_ERR = (BRD_CSR & SEG1.HCVI.BRD_CSR_PS_IRQ_ERR) >> SEG1.HCVI.BRD_CSR_PS_IRQ_ERR_OFFSET
        FIELD_PS_IRQ_CHECK = (BRD_CSR & SEG1.HCVI.BRD_CSR_PS_IRQ_CHECK) >> SEG1.HCVI.BRD_CSR_PS_IRQ_CHECK_OFFSET
        FIELD_PER_SAMPLE = (BRD_CSR & SEG1.HCVI.BRD_CSR_PER_SAMPLE) >> SEG1.HCVI.BRD_CSR_PER_SAMPLE_OFFSET

        return ['%4s%14s%6s%15s%11s%11s%11s%13s%13s%11s%13s%11s' % (ltoa(FIELD_IE)[-1:],ltoa(FIELD_FCBUS_IF_BUSY)[-1:],ltoa(FIELD_CH_TO)[-1:],ltoa(FIELD_LB_PRESENT_ERR)[-1:],ltoa(FIELD_LB_PRESENT)[-1:],ltoa(FIELD_CABLE_ERR2)[-1:],ltoa(FIELD_CABLE_ERR1)[-1:],ltoa(FIELD_CABLE_CHECK2)[-1:],ltoa(FIELD_CABLE_CHECK1)[-1:],ltoa(FIELD_PS_IRQ_ERR)[-1:],ltoa(FIELD_PS_IRQ_CHECK)[-1:],ltoa(FIELD_PER_SAMPLE)[-1:])]

################################################################################
#
class CALBUS:

    @staticmethod
    def description():
        return ['%5s%10s%6s%6s%4s%4s%4s%4s%4s' % ('CVAL', 'STORE_ALL', 'CBRST', 'CBUSY', 'G', 'LS', 'HS', 'LF', 'HF'),'%5s%10s%6s%6s%4s%4s%4s%4s%4s' % ('----', '---------', '-----', '-----', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(CALBUS):

        FIELD_CVAL = (CALBUS & SEG0.CPIN.CALBUS_CVAL) >> SEG0.CPIN.CALBUS_CVAL_OFFSET
        FIELD_STORE_ALL = (CALBUS & SEG0.CPIN.CALBUS_STORE_ALL) >> SEG0.CPIN.CALBUS_STORE_ALL_OFFSET
        FIELD_CBRST = (CALBUS & SEG0.CPIN.CALBUS_CBRST) >> SEG0.CPIN.CALBUS_CBRST_OFFSET
        FIELD_CBUSY = (CALBUS & SEG0.CPIN.CALBUS_CBUSY) >> SEG0.CPIN.CALBUS_CBUSY_OFFSET
        FIELD_G = (CALBUS & SEG0.CPIN.CALBUS_G) >> SEG0.CPIN.CALBUS_G_OFFSET
        FIELD_LS = (CALBUS & SEG0.CPIN.CALBUS_LS) >> SEG0.CPIN.CALBUS_LS_OFFSET
        FIELD_HS = (CALBUS & SEG0.CPIN.CALBUS_HS) >> SEG0.CPIN.CALBUS_HS_OFFSET
        FIELD_LF = (CALBUS & SEG0.CPIN.CALBUS_LF) >> SEG0.CPIN.CALBUS_LF_OFFSET
        FIELD_HF = (CALBUS & SEG0.CPIN.CALBUS_HF) >> SEG0.CPIN.CALBUS_HF_OFFSET

        return ['%5s%10s%6s%6s%4s%4s%4s%4s%4s' % (ltoa(FIELD_CVAL)[-4:],ltoa(FIELD_STORE_ALL)[-1:],ltoa(FIELD_CBRST)[-1:],ltoa(FIELD_CBUSY)[-1:],ltoa(FIELD_G)[-1:],ltoa(FIELD_LS)[-1:],ltoa(FIELD_HS)[-1:],ltoa(FIELD_LF)[-1:],ltoa(FIELD_HF)[-1:])]

################################################################################
#
class CHAN_RW_STAT:

    @staticmethod
    def description():
        return ['%14s%14s' % ('WRREQ_IN_MEAS', 'RDREQ_IN_MEAS'),'%14s%14s' % ('-------------', '-------------')]

    @staticmethod
    def decode(CHAN_RW_STAT):

        FIELD_WRREQ_IN_MEAS = (CHAN_RW_STAT & SEG1.HCVI.CHAN_RW_STAT_WRREQ_IN_MEAS) >> SEG1.HCVI.CHAN_RW_STAT_WRREQ_IN_MEAS_OFFSET
        FIELD_RDREQ_IN_MEAS = (CHAN_RW_STAT & SEG1.HCVI.CHAN_RW_STAT_RDREQ_IN_MEAS) >> SEG1.HCVI.CHAN_RW_STAT_RDREQ_IN_MEAS_OFFSET

        return ['%14s%14s' % (ltoa(FIELD_WRREQ_IN_MEAS)[-2:],ltoa(FIELD_RDREQ_IN_MEAS)[-2:])]

################################################################################
#
class CH_CDAC:

    @staticmethod
    def description():
        return ['%4s%7s' % ('R1', 'C_DATA'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(CH_CDAC):

        FIELD_R1 = (CH_CDAC & SEG1.HCVI.CH_CDAC_R1) >> SEG1.HCVI.CH_CDAC_R1_OFFSET
        FIELD_C_DATA = (CH_CDAC & SEG1.HCVI.CH_CDAC_C_DATA) >> SEG1.HCVI.CH_CDAC_C_DATA_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_R1)[-1:],ltoa(FIELD_C_DATA)[-4:])]

################################################################################
#
class CH_CSR:

    @staticmethod
    def description():
        return ['%9s%9s%4s' % ('LOAD_DAC', 'FIFO_RST', 'RST'),'%9s%9s%4s' % ('--------', '--------', '---')]

    @staticmethod
    def decode(CH_CSR):

        FIELD_LOAD_DAC = (CH_CSR & SEG1.HCVI.CH_CSR_LOAD_DAC) >> SEG1.HCVI.CH_CSR_LOAD_DAC_OFFSET
        FIELD_FIFO_RST = (CH_CSR & SEG1.HCVI.CH_CSR_FIFO_RST) >> SEG1.HCVI.CH_CSR_FIFO_RST_OFFSET
        FIELD_RST = (CH_CSR & SEG1.HCVI.CH_CSR_RST) >> SEG1.HCVI.CH_CSR_RST_OFFSET

        return ['%9s%9s%4s' % (ltoa(FIELD_LOAD_DAC)[-1:],ltoa(FIELD_FIFO_RST)[-1:],ltoa(FIELD_RST)[-1:])]

################################################################################
#
class CH_CSR1:

    @staticmethod
    def description():
        return ['%8s%10s%9s%4s%8s%8s%9s%10s%7s' % ('SM_BUSY', 'SAMPLE_ST', 'MEAS_ERR', 'CLT', 'GATE_ST', 'WDOG_SM', 'WDOG_ERR', 'CLAMP_ERR', 'CH_RST'),'%8s%10s%9s%4s%8s%8s%9s%10s%7s' % ('-------', '---------', '--------', '---', '-------', '-------', '--------', '---------', '------')]

    @staticmethod
    def decode(CH_CSR1):

        FIELD_SM_BUSY = (CH_CSR1 & SEG1.HCVI.CH_CSR1_SM_BUSY) >> SEG1.HCVI.CH_CSR1_SM_BUSY_OFFSET
        FIELD_SAMPLE_ST = (CH_CSR1 & SEG1.HCVI.CH_CSR1_SAMPLE_ST) >> SEG1.HCVI.CH_CSR1_SAMPLE_ST_OFFSET
        FIELD_MEAS_ERR = (CH_CSR1 & SEG1.HCVI.CH_CSR1_MEAS_ERR) >> SEG1.HCVI.CH_CSR1_MEAS_ERR_OFFSET
        FIELD_CLT = (CH_CSR1 & SEG1.HCVI.CH_CSR1_CLT) >> SEG1.HCVI.CH_CSR1_CLT_OFFSET
        FIELD_GATE_ST = (CH_CSR1 & SEG1.HCVI.CH_CSR1_GATE_ST) >> SEG1.HCVI.CH_CSR1_GATE_ST_OFFSET
        FIELD_WDOG_SM = (CH_CSR1 & SEG1.HCVI.CH_CSR1_WDOG_SM) >> SEG1.HCVI.CH_CSR1_WDOG_SM_OFFSET
        FIELD_WDOG_ERR = (CH_CSR1 & SEG1.HCVI.CH_CSR1_WDOG_ERR) >> SEG1.HCVI.CH_CSR1_WDOG_ERR_OFFSET
        FIELD_CLAMP_ERR = (CH_CSR1 & SEG1.HCVI.CH_CSR1_CLAMP_ERR) >> SEG1.HCVI.CH_CSR1_CLAMP_ERR_OFFSET
        FIELD_CH_RST = (CH_CSR1 & SEG1.HCVI.CH_CSR1_CH_RST) >> SEG1.HCVI.CH_CSR1_CH_RST_OFFSET

        return ['%8s%10s%9s%4s%8s%8s%9s%10s%7s' % (ltoa(FIELD_SM_BUSY)[-1:],ltoa(FIELD_SAMPLE_ST)[-1:],ltoa(FIELD_MEAS_ERR)[-1:],ltoa(FIELD_CLT)[-1:],ltoa(FIELD_GATE_ST)[-1:],ltoa(FIELD_WDOG_SM)[-1:],ltoa(FIELD_WDOG_ERR)[-1:],ltoa(FIELD_CLAMP_ERR)[-1:],ltoa(FIELD_CH_RST)[-1:])]

################################################################################
#
class CH_CSR2:

    @staticmethod
    def description():
        return ['%4s%11s%8s%4s%4s%7s' % ('DM', 'PULSE_MODE', 'DRIVE_L', 'R1', 'LLS', 'HS_RLY'),'%4s%11s%8s%4s%4s%7s' % ('---', '----------', '-------', '---', '---', '------')]

    @staticmethod
    def decode(CH_CSR2):

        FIELD_DM = (CH_CSR2 & SEG1.HCVI.CH_CSR2_DM) >> SEG1.HCVI.CH_CSR2_DM_OFFSET
        FIELD_PULSE_MODE = (CH_CSR2 & SEG1.HCVI.CH_CSR2_PULSE_MODE) >> SEG1.HCVI.CH_CSR2_PULSE_MODE_OFFSET
        FIELD_DRIVE_L = (CH_CSR2 & SEG1.HCVI.CH_CSR2_DRIVE_L) >> SEG1.HCVI.CH_CSR2_DRIVE_L_OFFSET
        FIELD_R1 = (CH_CSR2 & SEG1.HCVI.CH_CSR2_R1) >> SEG1.HCVI.CH_CSR2_R1_OFFSET
        FIELD_LLS = (CH_CSR2 & SEG1.HCVI.CH_CSR2_LLS) >> SEG1.HCVI.CH_CSR2_LLS_OFFSET
        FIELD_HS_RLY = (CH_CSR2 & SEG1.HCVI.CH_CSR2_HS_RLY) >> SEG1.HCVI.CH_CSR2_HS_RLY_OFFSET

        return ['%4s%11s%8s%4s%4s%7s' % (ltoa(FIELD_DM)[-1:],ltoa(FIELD_PULSE_MODE)[-1:],ltoa(FIELD_DRIVE_L)[-1:],ltoa(FIELD_R1)[-1:],ltoa(FIELD_LLS)[-1:],ltoa(FIELD_HS_RLY)[-1:])]

################################################################################
#
class CH_FDAC:

    @staticmethod
    def description():
        return ['%7s' % ('F_DATA',),'%7s' % ('------',)]

    @staticmethod
    def decode(CH_FDAC):

        FIELD_F_DATA = (CH_FDAC & SEG1.HCVI.CH_FDAC_F_DATA) >> SEG1.HCVI.CH_FDAC_F_DATA_OFFSET

        return ['%7s' % (ltoa(FIELD_F_DATA)[-4:])]

################################################################################
#
class CH_FDAC_IMM:

    @staticmethod
    def description():
        return ['%7s' % ('F_DATA',),'%7s' % ('------',)]

    @staticmethod
    def decode(CH_FDAC_IMM):

        FIELD_F_DATA = (CH_FDAC_IMM & SEG1.HCVI.CH_FDAC_IMM_F_DATA) >> SEG1.HCVI.CH_FDAC_IMM_F_DATA_OFFSET

        return ['%7s' % (ltoa(FIELD_F_DATA)[-4:])]

################################################################################
#
class CH_FMODE:

    @staticmethod
    def description():
        return ['%4s%4s%4s%8s%7s%8s' % ('LD', 'ST', 'AC', 'I_RANGE', 'BW_MUX', 'F_RANGE'),'%4s%4s%4s%8s%7s%8s' % ('---', '---', '---', '-------', '------', '-------')]

    @staticmethod
    def decode(CH_FMODE):

        FIELD_LD = (CH_FMODE & SEG1.HCVI.CH_FMODE_LD) >> SEG1.HCVI.CH_FMODE_LD_OFFSET
        FIELD_ST = (CH_FMODE & SEG1.HCVI.CH_FMODE_ST) >> SEG1.HCVI.CH_FMODE_ST_OFFSET
        FIELD_AC = (CH_FMODE & SEG1.HCVI.CH_FMODE_AC) >> SEG1.HCVI.CH_FMODE_AC_OFFSET
        FIELD_I_RANGE = (CH_FMODE & SEG1.HCVI.CH_FMODE_I_RANGE) >> SEG1.HCVI.CH_FMODE_I_RANGE_OFFSET
        FIELD_BW_MUX = (CH_FMODE & SEG1.HCVI.CH_FMODE_BW_MUX) >> SEG1.HCVI.CH_FMODE_BW_MUX_OFFSET
        FIELD_F_RANGE = (CH_FMODE & SEG1.HCVI.CH_FMODE_F_RANGE) >> SEG1.HCVI.CH_FMODE_F_RANGE_OFFSET

        return ['%4s%4s%4s%8s%7s%8s' % (ltoa(FIELD_LD)[-1:],ltoa(FIELD_ST)[-1:],ltoa(FIELD_AC)[-1:],ltoa(FIELD_I_RANGE)[-1:],ltoa(FIELD_BW_MUX)[-1:],ltoa(FIELD_F_RANGE)[-1:])]

################################################################################
#
class CH_GATE_OFF:

    @staticmethod
    def description():
        return ['%11s%14s%4s%4s' % ('G_OFF_MODE', 'MEAS_TYPE_SEL', 'SP', 'IS'),'%11s%14s%4s%4s' % ('----------', '-------------', '---', '---')]

    @staticmethod
    def decode(CH_GATE_OFF):

        FIELD_G_OFF_MODE = (CH_GATE_OFF & SEG1.HCVI.CH_GATE_OFF_G_OFF_MODE) >> SEG1.HCVI.CH_GATE_OFF_G_OFF_MODE_OFFSET
        FIELD_MEAS_TYPE_SEL = (CH_GATE_OFF & SEG1.HCVI.CH_GATE_OFF_MEAS_TYPE_SEL) >> SEG1.HCVI.CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET
        FIELD_SP = (CH_GATE_OFF & SEG1.HCVI.CH_GATE_OFF_SP) >> SEG1.HCVI.CH_GATE_OFF_SP_OFFSET
        FIELD_IS = (CH_GATE_OFF & SEG1.HCVI.CH_GATE_OFF_IS) >> SEG1.HCVI.CH_GATE_OFF_IS_OFFSET

        return ['%11s%14s%4s%4s' % (ltoa(FIELD_G_OFF_MODE)[-1:],ltoa(FIELD_MEAS_TYPE_SEL)[-1:],ltoa(FIELD_SP)[-1:],ltoa(FIELD_IS)[-1:])]

################################################################################
#
class CH_GDAC:

    @staticmethod
    def description():
        return ['%7s' % ('G_DATA',),'%7s' % ('------',)]

    @staticmethod
    def decode(CH_GDAC):

        FIELD_G_DATA = (CH_GDAC & SEG1.HCVI.CH_GDAC_G_DATA) >> SEG1.HCVI.CH_GDAC_G_DATA_OFFSET

        return ['%7s' % (ltoa(FIELD_G_DATA)[-4:])]

################################################################################
#
class CH_MDLY:

    @staticmethod
    def description():
        return ['%9s' % ('INTERVAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CH_MDLY):

        FIELD_INTERVAL = (CH_MDLY & SEG1.HCVI.CH_MDLY_INTERVAL) >> SEG1.HCVI.CH_MDLY_INTERVAL_OFFSET

        return ['%9s' % (ltoa(FIELD_INTERVAL)[-4:])]

################################################################################
#
class CH_MISC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH_MISC):

        FIELD_DATA = (CH_MISC & SEG1.HCVI.CH_MISC_DATA) >> SEG1.HCVI.CH_MISC_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class CH_MMODE:

    @staticmethod
    def description():
        return ['%10s%10s%10s%7s' % ('MEAS_MODE', 'MEAS_GAIN', 'MEAS_RAIL', 'MV_GND'),'%10s%10s%10s%7s' % ('---------', '---------', '---------', '------')]

    @staticmethod
    def decode(CH_MMODE):

        FIELD_MEAS_MODE = (CH_MMODE & SEG1.HCVI.CH_MMODE_MEAS_MODE) >> SEG1.HCVI.CH_MMODE_MEAS_MODE_OFFSET
        FIELD_MEAS_GAIN = (CH_MMODE & SEG1.HCVI.CH_MMODE_MEAS_GAIN) >> SEG1.HCVI.CH_MMODE_MEAS_GAIN_OFFSET
        FIELD_MEAS_RAIL = (CH_MMODE & SEG1.HCVI.CH_MMODE_MEAS_RAIL) >> SEG1.HCVI.CH_MMODE_MEAS_RAIL_OFFSET
        FIELD_MV_GND = (CH_MMODE & SEG1.HCVI.CH_MMODE_MV_GND) >> SEG1.HCVI.CH_MMODE_MV_GND_OFFSET

        return ['%10s%10s%10s%7s' % (ltoa(FIELD_MEAS_MODE)[-1:],ltoa(FIELD_MEAS_GAIN)[-1:],ltoa(FIELD_MEAS_RAIL)[-1:],ltoa(FIELD_MV_GND)[-1:])]

################################################################################
#
class CH_MONITOR:

    @staticmethod
    def description():
        return ['%12s%6s%6s' % ('I_CLMP_TEST', 'I_MON', 'V_MON'),'%12s%6s%6s' % ('-----------', '-----', '-----')]

    @staticmethod
    def decode(CH_MONITOR):

        FIELD_I_CLMP_TEST = (CH_MONITOR & SEG1.HCVI.CH_MONITOR_I_CLMP_TEST) >> SEG1.HCVI.CH_MONITOR_I_CLMP_TEST_OFFSET
        FIELD_I_MON = (CH_MONITOR & SEG1.HCVI.CH_MONITOR_I_MON) >> SEG1.HCVI.CH_MONITOR_I_MON_OFFSET
        FIELD_V_MON = (CH_MONITOR & SEG1.HCVI.CH_MONITOR_V_MON) >> SEG1.HCVI.CH_MONITOR_V_MON_OFFSET

        return ['%12s%6s%6s' % (ltoa(FIELD_I_CLMP_TEST)[-1:],ltoa(FIELD_I_MON)[-2:],ltoa(FIELD_V_MON)[-1:])]

################################################################################
#
class CH_MSMPL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH_MSMPL):

        FIELD_VAL = (CH_MSMPL & SEG1.HCVI.CH_MSMPL_VAL) >> SEG1.HCVI.CH_MSMPL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CH_MSMPL_CNT:

    @staticmethod
    def description():
        return ['%13s' % ('M_SAMPLE_CNT',),'%13s' % ('------------',)]

    @staticmethod
    def decode(CH_MSMPL_CNT):

        FIELD_M_SAMPLE_CNT = (CH_MSMPL_CNT & SEG1.HCVI.CH_MSMPL_CNT_M_SAMPLE_CNT) >> SEG1.HCVI.CH_MSMPL_CNT_M_SAMPLE_CNT_OFFSET

        return ['%13s' % (ltoa(FIELD_M_SAMPLE_CNT)[-4:])]

################################################################################
#
class CH_REV:

    @staticmethod
    def description():
        return ['%5s' % ('REV',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH_REV):

        FIELD_REV = (CH_REV & SEG1.HCVI.CH_REV_REV) >> SEG1.HCVI.CH_REV_REV_OFFSET

        return ['%5s' % (ltoa(FIELD_REV)[-4:])]

################################################################################
#
class CH_TDAC_DATA:

    @staticmethod
    def description():
        return ['%8s' % ('TH_DATA',),'%8s' % ('-------',)]

    @staticmethod
    def decode(CH_TDAC_DATA):

        FIELD_TH_DATA = (CH_TDAC_DATA & SEG1.HCVI.CH_TDAC_DATA_TH_DATA) >> SEG1.HCVI.CH_TDAC_DATA_TH_DATA_OFFSET

        return ['%8s' % (ltoa(FIELD_TH_DATA)[-4:])]

################################################################################
#
class CH_THR_CTRL:

    @staticmethod
    def description():
        return ['%4s%5s%8s%8s%7s%7s%4s' % ('CLR', 'LDAC', 'DAC_REG', 'DAC_ADR', 'LTCH_H', 'LTCH_L', 'MUX'),'%4s%5s%8s%8s%7s%7s%4s' % ('---', '----', '-------', '-------', '------', '------', '---')]

    @staticmethod
    def decode(CH_THR_CTRL):

        FIELD_CLR = (CH_THR_CTRL & SEG1.HCVI.CH_THR_CTRL_CLR) >> SEG1.HCVI.CH_THR_CTRL_CLR_OFFSET
        FIELD_LDAC = (CH_THR_CTRL & SEG1.HCVI.CH_THR_CTRL_LDAC) >> SEG1.HCVI.CH_THR_CTRL_LDAC_OFFSET
        FIELD_DAC_REG = (CH_THR_CTRL & SEG1.HCVI.CH_THR_CTRL_DAC_REG) >> SEG1.HCVI.CH_THR_CTRL_DAC_REG_OFFSET
        FIELD_DAC_ADR = (CH_THR_CTRL & SEG1.HCVI.CH_THR_CTRL_DAC_ADR) >> SEG1.HCVI.CH_THR_CTRL_DAC_ADR_OFFSET
        FIELD_LTCH_H = (CH_THR_CTRL & SEG1.HCVI.CH_THR_CTRL_LTCH_H) >> SEG1.HCVI.CH_THR_CTRL_LTCH_H_OFFSET
        FIELD_LTCH_L = (CH_THR_CTRL & SEG1.HCVI.CH_THR_CTRL_LTCH_L) >> SEG1.HCVI.CH_THR_CTRL_LTCH_L_OFFSET
        FIELD_MUX = (CH_THR_CTRL & SEG1.HCVI.CH_THR_CTRL_MUX) >> SEG1.HCVI.CH_THR_CTRL_MUX_OFFSET

        return ['%4s%5s%8s%8s%7s%7s%4s' % (ltoa(FIELD_CLR)[-1:],ltoa(FIELD_LDAC)[-1:],ltoa(FIELD_DAC_REG)[-1:],ltoa(FIELD_DAC_ADR)[-1:],ltoa(FIELD_LTCH_H)[-1:],ltoa(FIELD_LTCH_L)[-1:],ltoa(FIELD_MUX)[-1:])]

################################################################################
#
class CKR_RST:

    @staticmethod
    def description():
        return ['%9s%8s%8s%9s' % ('PCIE_RST', 'SDR_RST', 'LCL_RST', 'GLBL_RST'),'%9s%8s%8s%9s' % ('--------', '-------', '-------', '--------')]

    @staticmethod
    def decode(CKR_RST):

        FIELD_PCIE_RST = (CKR_RST & SEG0.CPIN.CKR_RST_PCIE_RST) >> SEG0.CPIN.CKR_RST_PCIE_RST_OFFSET
        FIELD_SDR_RST = (CKR_RST & SEG0.CPIN.CKR_RST_SDR_RST) >> SEG0.CPIN.CKR_RST_SDR_RST_OFFSET
        FIELD_LCL_RST = (CKR_RST & SEG0.CPIN.CKR_RST_LCL_RST) >> SEG0.CPIN.CKR_RST_LCL_RST_OFFSET
        FIELD_GLBL_RST = (CKR_RST & SEG0.CPIN.CKR_RST_GLBL_RST) >> SEG0.CPIN.CKR_RST_GLBL_RST_OFFSET

        return ['%9s%8s%8s%9s' % (ltoa(FIELD_PCIE_RST)[-1:],ltoa(FIELD_SDR_RST)[-1:],ltoa(FIELD_LCL_RST)[-1:],ltoa(FIELD_GLBL_RST)[-1:])]

################################################################################
#
class COEFF_CAL:

    @staticmethod
    def description():
        return ['%7s' % ('CALDAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(COEFF_CAL):

        FIELD_CALDAT = (COEFF_CAL & SEG1.HCVI.COEFF_CAL_CALDAT) >> SEG1.HCVI.COEFF_CAL_CALDAT_OFFSET

        return ['%7s' % (ltoa(FIELD_CALDAT)[-4:])]

################################################################################
#
class COEFF_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(COEFF_CAL_P):

        FIELD_PTR = (COEFF_CAL_P & SEG1.HCVI.COEFF_CAL_P_PTR) >> SEG1.HCVI.COEFF_CAL_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-3:])]

################################################################################
#
class DBG_ANY_REG:

    @staticmethod
    def description():
        return ['%5s%5s' % ('STAT', 'DATA'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(DBG_ANY_REG):

        FIELD_STAT = (DBG_ANY_REG & SEG1.HCVI.DBG_ANY_REG_STAT) >> SEG1.HCVI.DBG_ANY_REG_STAT_OFFSET
        FIELD_DATA = (DBG_ANY_REG & SEG1.HCVI.DBG_ANY_REG_DATA) >> SEG1.HCVI.DBG_ANY_REG_DATA_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_STAT)[-4:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_AWG_OUTPUT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_AWG_OUTPUT):

        FIELD_VAL = (DBG_AWG_OUTPUT & SEG1.HCVI.DBG_AWG_OUTPUT_VAL) >> SEG1.HCVI.DBG_AWG_OUTPUT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_AWG_STATE:

    @staticmethod
    def description():
        return ['' % (),'' % ()]

    @staticmethod
    def decode(DBG_AWG_STATE):


        return ['' % ()]

################################################################################
#
class DBG_CAL_HFLF:

    @staticmethod
    def description():
        return ['%8s%11s%10s%13s%12s%11s%13s%12s%11s' % ('GND_CAL', 'HF_CAL_30A', 'HF_CAL_5A', 'HF_CAL_500MA', 'HF_CAL_50MA', 'HF_CAL_5MA', 'HF_CAL_500UA', 'HF_CAL_50UA', 'HF_CAL_5UA'),'%8s%11s%10s%13s%12s%11s%13s%12s%11s' % ('-------', '----------', '---------', '------------', '-----------', '----------', '------------', '-----------', '----------')]

    @staticmethod
    def decode(DBG_CAL_HFLF):

        FIELD_GND_CAL = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_GND_CAL) >> SEG1.HCVI.DBG_CAL_HFLF_GND_CAL_OFFSET
        FIELD_HF_CAL_30A = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_30A) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_30A_OFFSET
        FIELD_HF_CAL_5A = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_5A) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_5A_OFFSET
        FIELD_HF_CAL_500MA = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_500MA) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_500MA_OFFSET
        FIELD_HF_CAL_50MA = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_50MA) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_50MA_OFFSET
        FIELD_HF_CAL_5MA = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_5MA) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_5MA_OFFSET
        FIELD_HF_CAL_500UA = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_500UA) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_500UA_OFFSET
        FIELD_HF_CAL_50UA = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_50UA) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_50UA_OFFSET
        FIELD_HF_CAL_5UA = (DBG_CAL_HFLF & SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_5UA) >> SEG1.HCVI.DBG_CAL_HFLF_HF_CAL_5UA_OFFSET

        return ['%8s%11s%10s%13s%12s%11s%13s%12s%11s' % (ltoa(FIELD_GND_CAL)[-1:],ltoa(FIELD_HF_CAL_30A)[-1:],ltoa(FIELD_HF_CAL_5A)[-1:],ltoa(FIELD_HF_CAL_500MA)[-1:],ltoa(FIELD_HF_CAL_50MA)[-1:],ltoa(FIELD_HF_CAL_5MA)[-1:],ltoa(FIELD_HF_CAL_500UA)[-1:],ltoa(FIELD_HF_CAL_50UA)[-1:],ltoa(FIELD_HF_CAL_5UA)[-1:])]

################################################################################
#
class DBG_CAL_HSLS:

    @staticmethod
    def description():
        return ['%11s%10s%13s%12s%11s%10s%13s%12s%11s%13s%12s%11s' % ('LS_CAL_30A', 'LS_CAL_5A', 'LS_CAL_500MA', 'LS_CAL_50MA', 'HS_CAL_30A', 'HS_CAL_5A', 'HS_CAL_500MA', 'HS_CAL_50MA', 'HS_CAL_5MA', 'HS_CAL_500UA', 'HS_CAL_50UA', 'HS_CAL_5UA'),'%11s%10s%13s%12s%11s%10s%13s%12s%11s%13s%12s%11s' % ('----------', '---------', '------------', '-----------', '----------', '---------', '------------', '-----------', '----------', '------------', '-----------', '----------')]

    @staticmethod
    def decode(DBG_CAL_HSLS):

        FIELD_LS_CAL_30A = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_30A) >> SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_30A_OFFSET
        FIELD_LS_CAL_5A = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_5A) >> SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_5A_OFFSET
        FIELD_LS_CAL_500MA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_500MA) >> SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_500MA_OFFSET
        FIELD_LS_CAL_50MA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_50MA) >> SEG1.HCVI.DBG_CAL_HSLS_LS_CAL_50MA_OFFSET
        FIELD_HS_CAL_30A = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_30A) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_30A_OFFSET
        FIELD_HS_CAL_5A = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_5A) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_5A_OFFSET
        FIELD_HS_CAL_500MA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_500MA) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_500MA_OFFSET
        FIELD_HS_CAL_50MA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_50MA) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_50MA_OFFSET
        FIELD_HS_CAL_5MA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_5MA) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_5MA_OFFSET
        FIELD_HS_CAL_500UA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_500UA) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_500UA_OFFSET
        FIELD_HS_CAL_50UA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_50UA) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_50UA_OFFSET
        FIELD_HS_CAL_5UA = (DBG_CAL_HSLS & SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_5UA) >> SEG1.HCVI.DBG_CAL_HSLS_HS_CAL_5UA_OFFSET

        return ['%11s%10s%13s%12s%11s%10s%13s%12s%11s%13s%12s%11s' % (ltoa(FIELD_LS_CAL_30A)[-1:],ltoa(FIELD_LS_CAL_5A)[-1:],ltoa(FIELD_LS_CAL_500MA)[-1:],ltoa(FIELD_LS_CAL_50MA)[-1:],ltoa(FIELD_HS_CAL_30A)[-1:],ltoa(FIELD_HS_CAL_5A)[-1:],ltoa(FIELD_HS_CAL_500MA)[-1:],ltoa(FIELD_HS_CAL_50MA)[-1:],ltoa(FIELD_HS_CAL_5MA)[-1:],ltoa(FIELD_HS_CAL_500UA)[-1:],ltoa(FIELD_HS_CAL_50UA)[-1:],ltoa(FIELD_HS_CAL_5UA)[-1:])]

################################################################################
#
class DBG_CH_FIFO:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_CH_FIFO):

        FIELD_DATA = (DBG_CH_FIFO & SEG1.HCVI.DBG_CH_FIFO_DATA) >> SEG1.HCVI.DBG_CH_FIFO_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_CH_TEST_REG:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_CH_TEST_REG):

        FIELD_DATA = (DBG_CH_TEST_REG & SEG1.HCVI.DBG_CH_TEST_REG_DATA) >> SEG1.HCVI.DBG_CH_TEST_REG_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_ICL_MAX_SNK:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_ICL_MAX_SNK):

        FIELD_DATA = (DBG_ICL_MAX_SNK & SEG1.HCVI.DBG_ICL_MAX_SNK_DATA) >> SEG1.HCVI.DBG_ICL_MAX_SNK_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_ICL_MAX_SRC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_ICL_MAX_SRC):

        FIELD_DATA = (DBG_ICL_MAX_SRC & SEG1.HCVI.DBG_ICL_MAX_SRC_DATA) >> SEG1.HCVI.DBG_ICL_MAX_SRC_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_INFO_CHK:

    @staticmethod
    def description():
        return ['%8s%7s' % ('SRC_SEL', 'INFO'),'%8s%7s' % ('-------', '------')]

    @staticmethod
    def decode(DBG_INFO_CHK):

        FIELD_SRC_SEL = (DBG_INFO_CHK & SEG1.HCVI.DBG_INFO_CHK_SRC_SEL) >> SEG1.HCVI.DBG_INFO_CHK_SRC_SEL_OFFSET
        FIELD_INFO = (DBG_INFO_CHK & SEG1.HCVI.DBG_INFO_CHK_INFO) >> SEG1.HCVI.DBG_INFO_CHK_INFO_OFFSET

        return ['%8s%7s' % (ltoa(FIELD_SRC_SEL)[-2:],ltoa(FIELD_INFO)[-6:])]

################################################################################
#
class DBG_IO_HFLF:

    @staticmethod
    def description():
        return ['%7s%7s%5s%5s%5s%5s' % ('LF_CAL', 'HF_CAL', 'LF_B', 'HF_B', 'LF_A', 'HF_A'),'%7s%7s%5s%5s%5s%5s' % ('------', '------', '----', '----', '----', '----')]

    @staticmethod
    def decode(DBG_IO_HFLF):

        FIELD_LF_CAL = (DBG_IO_HFLF & SEG1.HCVI.DBG_IO_HFLF_LF_CAL) >> SEG1.HCVI.DBG_IO_HFLF_LF_CAL_OFFSET
        FIELD_HF_CAL = (DBG_IO_HFLF & SEG1.HCVI.DBG_IO_HFLF_HF_CAL) >> SEG1.HCVI.DBG_IO_HFLF_HF_CAL_OFFSET
        FIELD_LF_B = (DBG_IO_HFLF & SEG1.HCVI.DBG_IO_HFLF_LF_B) >> SEG1.HCVI.DBG_IO_HFLF_LF_B_OFFSET
        FIELD_HF_B = (DBG_IO_HFLF & SEG1.HCVI.DBG_IO_HFLF_HF_B) >> SEG1.HCVI.DBG_IO_HFLF_HF_B_OFFSET
        FIELD_LF_A = (DBG_IO_HFLF & SEG1.HCVI.DBG_IO_HFLF_LF_A) >> SEG1.HCVI.DBG_IO_HFLF_LF_A_OFFSET
        FIELD_HF_A = (DBG_IO_HFLF & SEG1.HCVI.DBG_IO_HFLF_HF_A) >> SEG1.HCVI.DBG_IO_HFLF_HF_A_OFFSET

        return ['%7s%7s%5s%5s%5s%5s' % (ltoa(FIELD_LF_CAL)[-2:],ltoa(FIELD_HF_CAL)[-2:],ltoa(FIELD_LF_B)[-1:],ltoa(FIELD_HF_B)[-1:],ltoa(FIELD_LF_A)[-1:],ltoa(FIELD_HF_A)[-1:])]

################################################################################
#
class DBG_IO_HSLS:

    @staticmethod
    def description():
        return ['%10s%10s%10s%10s%7s%7s%9s%6s%6s%5s%6s%5s%6s%5s%6s%5s' % ('LHS_B_CAL', 'LHS_A_CAL', 'HHS_B_CAL', 'HHS_A_CAL', 'LS_CAL', 'HS_CAL', 'GND_COMM', 'HS_LS', 'LHS_B', 'LS_B', 'HHS_B', 'HS_B', 'LHS_A', 'LS_A', 'HHS_A', 'HS_A'),'%10s%10s%10s%10s%7s%7s%9s%6s%6s%5s%6s%5s%6s%5s%6s%5s' % ('---------', '---------', '---------', '---------', '------', '------', '--------', '-----', '-----', '----', '-----', '----', '-----', '----', '-----', '----')]

    @staticmethod
    def decode(DBG_IO_HSLS):

        FIELD_LHS_B_CAL = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_LHS_B_CAL) >> SEG1.HCVI.DBG_IO_HSLS_LHS_B_CAL_OFFSET
        FIELD_LHS_A_CAL = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_LHS_A_CAL) >> SEG1.HCVI.DBG_IO_HSLS_LHS_A_CAL_OFFSET
        FIELD_HHS_B_CAL = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HHS_B_CAL) >> SEG1.HCVI.DBG_IO_HSLS_HHS_B_CAL_OFFSET
        FIELD_HHS_A_CAL = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HHS_A_CAL) >> SEG1.HCVI.DBG_IO_HSLS_HHS_A_CAL_OFFSET
        FIELD_LS_CAL = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_LS_CAL) >> SEG1.HCVI.DBG_IO_HSLS_LS_CAL_OFFSET
        FIELD_HS_CAL = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HS_CAL) >> SEG1.HCVI.DBG_IO_HSLS_HS_CAL_OFFSET
        FIELD_GND_COMM = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_GND_COMM) >> SEG1.HCVI.DBG_IO_HSLS_GND_COMM_OFFSET
        FIELD_HS_LS = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HS_LS) >> SEG1.HCVI.DBG_IO_HSLS_HS_LS_OFFSET
        FIELD_LHS_B = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_LHS_B) >> SEG1.HCVI.DBG_IO_HSLS_LHS_B_OFFSET
        FIELD_LS_B = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_LS_B) >> SEG1.HCVI.DBG_IO_HSLS_LS_B_OFFSET
        FIELD_HHS_B = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HHS_B) >> SEG1.HCVI.DBG_IO_HSLS_HHS_B_OFFSET
        FIELD_HS_B = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HS_B) >> SEG1.HCVI.DBG_IO_HSLS_HS_B_OFFSET
        FIELD_LHS_A = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_LHS_A) >> SEG1.HCVI.DBG_IO_HSLS_LHS_A_OFFSET
        FIELD_LS_A = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_LS_A) >> SEG1.HCVI.DBG_IO_HSLS_LS_A_OFFSET
        FIELD_HHS_A = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HHS_A) >> SEG1.HCVI.DBG_IO_HSLS_HHS_A_OFFSET
        FIELD_HS_A = (DBG_IO_HSLS & SEG1.HCVI.DBG_IO_HSLS_HS_A) >> SEG1.HCVI.DBG_IO_HSLS_HS_A_OFFSET

        return ['%10s%10s%10s%10s%7s%7s%9s%6s%6s%5s%6s%5s%6s%5s%6s%5s' % (ltoa(FIELD_LHS_B_CAL)[-1:],ltoa(FIELD_LHS_A_CAL)[-1:],ltoa(FIELD_HHS_B_CAL)[-1:],ltoa(FIELD_HHS_A_CAL)[-1:],ltoa(FIELD_LS_CAL)[-1:],ltoa(FIELD_HS_CAL)[-1:],ltoa(FIELD_GND_COMM)[-1:],ltoa(FIELD_HS_LS)[-1:],ltoa(FIELD_LHS_B)[-1:],ltoa(FIELD_LS_B)[-1:],ltoa(FIELD_HHS_B)[-1:],ltoa(FIELD_HS_B)[-1:],ltoa(FIELD_LHS_A)[-1:],ltoa(FIELD_LS_A)[-1:],ltoa(FIELD_HHS_A)[-1:],ltoa(FIELD_HS_A)[-1:])]

################################################################################
#
class DBG_RAMDAT:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(DBG_RAMDAT):

        FIELD_VAL = (DBG_RAMDAT & SEG1.RSC.DBG_RAMDAT_VAL) >> SEG1.RSC.DBG_RAMDAT_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class DBG_RAMDAT_P:

    @staticmethod
    def description():
        return ['%4s%7s%6s' % ('ADR', 'DBG_EN', 'INDEX'),'%4s%7s%6s' % ('---', '------', '-----')]

    @staticmethod
    def decode(DBG_RAMDAT_P):

        FIELD_ADR = (DBG_RAMDAT_P & SEG1.RSC.DBG_RAMDAT_P_ADR) >> SEG1.RSC.DBG_RAMDAT_P_ADR_OFFSET
        FIELD_DBG_EN = (DBG_RAMDAT_P & SEG1.RSC.DBG_RAMDAT_P_DBG_EN) >> SEG1.RSC.DBG_RAMDAT_P_DBG_EN_OFFSET
        FIELD_INDEX = (DBG_RAMDAT_P & SEG1.RSC.DBG_RAMDAT_P_INDEX) >> SEG1.RSC.DBG_RAMDAT_P_INDEX_OFFSET

        return ['%4s%7s%6s' % (ltoa(FIELD_ADR)[-3:],ltoa(FIELD_DBG_EN)[-1:],ltoa(FIELD_INDEX)[-2:])]

################################################################################
#
class DBG_RLY_TEST:

    @staticmethod
    def description():
        return ['%14s%14s%14s%14s%14s%14s%13s%13s%13s%13s%13s%13s%13s%13s%13s' % ('RD_CAL_TEST_4', 'RD_CAL_TEST_3', 'RD_CAL_TEST_2', 'RD_CAL_TEST_1', 'RD_IO_TEST_11', 'RD_IO_TEST_10', 'RD_IO_TEST_9', 'RD_IO_TEST_8', 'RD_IO_TEST_7', 'RD_IO_TEST_6', 'RD_IO_TEST_5', 'RD_IO_TEST_4', 'RD_IO_TEST_3', 'RD_IO_TEST_2', 'RD_IO_TEST_1'),'%14s%14s%14s%14s%14s%14s%13s%13s%13s%13s%13s%13s%13s%13s%13s' % ('-------------', '-------------', '-------------', '-------------', '-------------', '-------------', '------------', '------------', '------------', '------------', '------------', '------------', '------------', '------------', '------------')]

    @staticmethod
    def decode(DBG_RLY_TEST):

        FIELD_RD_CAL_TEST_4 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_4) >> SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_4_OFFSET
        FIELD_RD_CAL_TEST_3 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_3) >> SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_3_OFFSET
        FIELD_RD_CAL_TEST_2 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_2) >> SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_2_OFFSET
        FIELD_RD_CAL_TEST_1 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_1) >> SEG1.HCVI.DBG_RLY_TEST_RD_CAL_TEST_1_OFFSET
        FIELD_RD_IO_TEST_11 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_11) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_11_OFFSET
        FIELD_RD_IO_TEST_10 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_10) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_10_OFFSET
        FIELD_RD_IO_TEST_9 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_9) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_9_OFFSET
        FIELD_RD_IO_TEST_8 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_8) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_8_OFFSET
        FIELD_RD_IO_TEST_7 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_7) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_7_OFFSET
        FIELD_RD_IO_TEST_6 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_6) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_6_OFFSET
        FIELD_RD_IO_TEST_5 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_5) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_5_OFFSET
        FIELD_RD_IO_TEST_4 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_4) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_4_OFFSET
        FIELD_RD_IO_TEST_3 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_3) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_3_OFFSET
        FIELD_RD_IO_TEST_2 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_2) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_2_OFFSET
        FIELD_RD_IO_TEST_1 = (DBG_RLY_TEST & SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_1) >> SEG1.HCVI.DBG_RLY_TEST_RD_IO_TEST_1_OFFSET

        return ['%14s%14s%14s%14s%14s%14s%13s%13s%13s%13s%13s%13s%13s%13s%13s' % (ltoa(FIELD_RD_CAL_TEST_4)[-1:],ltoa(FIELD_RD_CAL_TEST_3)[-1:],ltoa(FIELD_RD_CAL_TEST_2)[-1:],ltoa(FIELD_RD_CAL_TEST_1)[-1:],ltoa(FIELD_RD_IO_TEST_11)[-1:],ltoa(FIELD_RD_IO_TEST_10)[-1:],ltoa(FIELD_RD_IO_TEST_9)[-1:],ltoa(FIELD_RD_IO_TEST_8)[-1:],ltoa(FIELD_RD_IO_TEST_7)[-1:],ltoa(FIELD_RD_IO_TEST_6)[-1:],ltoa(FIELD_RD_IO_TEST_5)[-1:],ltoa(FIELD_RD_IO_TEST_4)[-1:],ltoa(FIELD_RD_IO_TEST_3)[-1:],ltoa(FIELD_RD_IO_TEST_2)[-1:],ltoa(FIELD_RD_IO_TEST_1)[-1:])]

################################################################################
#
class DBG_SETTLE:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SETTLE):

        FIELD_VAL = (DBG_SETTLE & SEG1.HCVI.DBG_SETTLE_VAL) >> SEG1.HCVI.DBG_SETTLE_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_SETTLE_PREV:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SETTLE_PREV):

        FIELD_VAL = (DBG_SETTLE_PREV & SEG1.HCVI.DBG_SETTLE_PREV_VAL) >> SEG1.HCVI.DBG_SETTLE_PREV_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_TEST_REG:

    @staticmethod
    def description():
        return ['%5s%5s' % ('STAT', 'DATA'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(DBG_TEST_REG):

        FIELD_STAT = (DBG_TEST_REG & SEG1.HCVI.DBG_TEST_REG_STAT) >> SEG1.HCVI.DBG_TEST_REG_STAT_OFFSET
        FIELD_DATA = (DBG_TEST_REG & SEG1.HCVI.DBG_TEST_REG_DATA) >> SEG1.HCVI.DBG_TEST_REG_DATA_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_STAT)[-4:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DCSYNC_CLK:

    @staticmethod
    def description():
        return ['%5s' % ('CNT',),'%5s' % ('----',)]

    @staticmethod
    def decode(DCSYNC_CLK):

        FIELD_CNT = (DCSYNC_CLK & SEG0.CPIN.DCSYNC_CLK_CNT) >> SEG0.CPIN.DCSYNC_CLK_CNT_OFFSET

        return ['%5s' % (ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class DCSYNC_CLK2:

    @staticmethod
    def description():
        return ['%5s%7s%4s%4s%4s%6s%5s' % ('MODE', 'SWMODE', 'SEL', 'EN', 'RST', 'PHASE', 'CNT'),'%5s%7s%4s%4s%4s%6s%5s' % ('----', '------', '---', '---', '---', '-----', '----')]

    @staticmethod
    def decode(DCSYNC_CLK2):

        FIELD_MODE = (DCSYNC_CLK2 & SEG0.CPIN.DCSYNC_CLK2_MODE) >> SEG0.CPIN.DCSYNC_CLK2_MODE_OFFSET
        FIELD_SWMODE = (DCSYNC_CLK2 & SEG0.CPIN.DCSYNC_CLK2_SWMODE) >> SEG0.CPIN.DCSYNC_CLK2_SWMODE_OFFSET
        FIELD_SEL = (DCSYNC_CLK2 & SEG0.CPIN.DCSYNC_CLK2_SEL) >> SEG0.CPIN.DCSYNC_CLK2_SEL_OFFSET
        FIELD_EN = (DCSYNC_CLK2 & SEG0.CPIN.DCSYNC_CLK2_EN) >> SEG0.CPIN.DCSYNC_CLK2_EN_OFFSET
        FIELD_RST = (DCSYNC_CLK2 & SEG0.CPIN.DCSYNC_CLK2_RST) >> SEG0.CPIN.DCSYNC_CLK2_RST_OFFSET
        FIELD_PHASE = (DCSYNC_CLK2 & SEG0.CPIN.DCSYNC_CLK2_PHASE) >> SEG0.CPIN.DCSYNC_CLK2_PHASE_OFFSET
        FIELD_CNT = (DCSYNC_CLK2 & SEG0.CPIN.DCSYNC_CLK2_CNT) >> SEG0.CPIN.DCSYNC_CLK2_CNT_OFFSET

        return ['%5s%7s%4s%4s%4s%6s%5s' % (ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SWMODE)[-1:],ltoa(FIELD_SEL)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PHASE)[-1:],ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class DDRDAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDRDAT):

        FIELD_VAL = (DDRDAT & SEG1.HCVI.DDRDAT_VAL) >> SEG1.HCVI.DDRDAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DDRDAT_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDRDAT_P):

        FIELD_ADR = (DDRDAT_P & SEG1.HCVI.DDRDAT_P_ADR) >> SEG1.HCVI.DDRDAT_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class DDR_BIST_CSR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%6s' % ('EDAT_PTR', 'ERR', 'DAT_SEL', 'START'),'%9s%4s%8s%6s' % ('--------', '---', '-------', '-----')]

    @staticmethod
    def decode(DDR_BIST_CSR):

        FIELD_EDAT_PTR = (DDR_BIST_CSR & SEG1.HCVI.DDR_BIST_CSR_EDAT_PTR) >> SEG1.HCVI.DDR_BIST_CSR_EDAT_PTR_OFFSET
        FIELD_ERR = (DDR_BIST_CSR & SEG1.HCVI.DDR_BIST_CSR_ERR) >> SEG1.HCVI.DDR_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (DDR_BIST_CSR & SEG1.HCVI.DDR_BIST_CSR_DAT_SEL) >> SEG1.HCVI.DDR_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (DDR_BIST_CSR & SEG1.HCVI.DDR_BIST_CSR_START) >> SEG1.HCVI.DDR_BIST_CSR_START_OFFSET

        return ['%9s%4s%8s%6s' % (ltoa(FIELD_EDAT_PTR)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class DDR_BIST_DPTH:

    @staticmethod
    def description():
        return ['%8s' % ('DEPTH',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_BIST_DPTH):

        FIELD_DEPTH = (DDR_BIST_DPTH & SEG1.HCVI.DDR_BIST_DPTH_DEPTH) >> SEG1.HCVI.DDR_BIST_DPTH_DEPTH_OFFSET

        return ['%8s' % (ltoa(FIELD_DEPTH)[-7:])]

################################################################################
#
class DDR_BIST_EADR:

    @staticmethod
    def description():
        return ['%8s' % ('ADDR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_BIST_EADR):

        FIELD_ADDR = (DDR_BIST_EADR & SEG1.HCVI.DDR_BIST_EADR_ADDR) >> SEG1.HCVI.DDR_BIST_EADR_ADDR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADDR)[-7:])]

################################################################################
#
class DDR_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_EDAT):

        FIELD_BITS = (DDR_BIST_EDAT & SEG1.HCVI.DDR_BIST_EDAT_BITS) >> SEG1.HCVI.DDR_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class DDR_CH_OFFSET:

    @staticmethod
    def description():
        return ['%8s' % ('OFFSET',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_CH_OFFSET):

        FIELD_OFFSET = (DDR_CH_OFFSET & SEG1.HCVI.DDR_CH_OFFSET_OFFSET) >> SEG1.HCVI.DDR_CH_OFFSET_OFFSET_OFFSET

        return ['%8s' % (ltoa(FIELD_OFFSET)[-7:])]

################################################################################
#
class DDR_CH_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_CH_P):

        FIELD_ADR = (DDR_CH_P & SEG1.HCVI.DDR_CH_P_ADR) >> SEG1.HCVI.DDR_CH_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class DEBUG_RD_FRAME:

    @staticmethod
    def description():
        return ['%7s%7s' % ('H_DATA', 'L_DATA'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(DEBUG_RD_FRAME):

        FIELD_H_DATA = (DEBUG_RD_FRAME & SEG1.HCVI.DEBUG_RD_FRAME_H_DATA) >> SEG1.HCVI.DEBUG_RD_FRAME_H_DATA_OFFSET
        FIELD_L_DATA = (DEBUG_RD_FRAME & SEG1.HCVI.DEBUG_RD_FRAME_L_DATA) >> SEG1.HCVI.DEBUG_RD_FRAME_L_DATA_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_H_DATA)[-3:],ltoa(FIELD_L_DATA)[-4:])]

################################################################################
#
class DEBUG_WR_FRAME:

    @staticmethod
    def description():
        return ['%7s%7s' % ('H_DATA', 'L_DATA'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(DEBUG_WR_FRAME):

        FIELD_H_DATA = (DEBUG_WR_FRAME & SEG1.HCVI.DEBUG_WR_FRAME_H_DATA) >> SEG1.HCVI.DEBUG_WR_FRAME_H_DATA_OFFSET
        FIELD_L_DATA = (DEBUG_WR_FRAME & SEG1.HCVI.DEBUG_WR_FRAME_L_DATA) >> SEG1.HCVI.DEBUG_WR_FRAME_L_DATA_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_H_DATA)[-3:],ltoa(FIELD_L_DATA)[-4:])]

################################################################################
#
class DIG_AVG:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DIG_AVG):

        FIELD_COUNT = (DIG_AVG & SEG1.HCVI.DIG_AVG_COUNT) >> SEG1.HCVI.DIG_AVG_COUNT_OFFSET

        return ['%6s' % (ltoa(FIELD_COUNT)[-3:])]

################################################################################
#
class DIG_CSR:

    @staticmethod
    def description():
        return ['%15s%11s%4s%4s%4s%4s%6s' % ('CLR_SAMPLE_CNT', 'CAL_BYPASS', 'ARM', 'EN', 'TRE', 'TR', 'COUNT'),'%15s%11s%4s%4s%4s%4s%6s' % ('--------------', '----------', '---', '---', '---', '---', '-----')]

    @staticmethod
    def decode(DIG_CSR):

        FIELD_CLR_SAMPLE_CNT = (DIG_CSR & SEG1.HCVI.DIG_CSR_CLR_SAMPLE_CNT) >> SEG1.HCVI.DIG_CSR_CLR_SAMPLE_CNT_OFFSET
        FIELD_CAL_BYPASS = (DIG_CSR & SEG1.HCVI.DIG_CSR_CAL_BYPASS) >> SEG1.HCVI.DIG_CSR_CAL_BYPASS_OFFSET
        FIELD_ARM = (DIG_CSR & SEG1.HCVI.DIG_CSR_ARM) >> SEG1.HCVI.DIG_CSR_ARM_OFFSET
        FIELD_EN = (DIG_CSR & SEG1.HCVI.DIG_CSR_EN) >> SEG1.HCVI.DIG_CSR_EN_OFFSET
        FIELD_TRE = (DIG_CSR & SEG1.HCVI.DIG_CSR_TRE) >> SEG1.HCVI.DIG_CSR_TRE_OFFSET
        FIELD_TR = (DIG_CSR & SEG1.HCVI.DIG_CSR_TR) >> SEG1.HCVI.DIG_CSR_TR_OFFSET
        FIELD_COUNT = (DIG_CSR & SEG1.HCVI.DIG_CSR_COUNT) >> SEG1.HCVI.DIG_CSR_COUNT_OFFSET

        return ['%15s%11s%4s%4s%4s%4s%6s' % (ltoa(FIELD_CLR_SAMPLE_CNT)[-1:],ltoa(FIELD_CAL_BYPASS)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_TRE)[-1:],ltoa(FIELD_TR)[-1:],ltoa(FIELD_COUNT)[-5:])]

################################################################################
#
class DIG_ID:

    @staticmethod
    def description():
        return ['%6s' % ('ID',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DIG_ID):

        FIELD_ID = (DIG_ID & SEG1.HCVI.DIG_ID_ID) >> SEG1.HCVI.DIG_ID_ID_OFFSET

        return ['%6s' % (ltoa(FIELD_ID)[-5:])]

################################################################################
#
class DIG_MI_DATA:

    @staticmethod
    def description():
        return ['%8s%12s%9s' % ('OVF_UNF', 'SMP_OVF_UNF', 'DATA'),'%8s%12s%9s' % ('-------', '-----------', '--------')]

    @staticmethod
    def decode(DIG_MI_DATA):

        FIELD_OVF_UNF = (DIG_MI_DATA & SEG1.HCVI.DIG_MI_DATA_OVF_UNF) >> SEG1.HCVI.DIG_MI_DATA_OVF_UNF_OFFSET
        FIELD_SMP_OVF_UNF = (DIG_MI_DATA & SEG1.HCVI.DIG_MI_DATA_SMP_OVF_UNF) >> SEG1.HCVI.DIG_MI_DATA_SMP_OVF_UNF_OFFSET
        FIELD_DATA = (DIG_MI_DATA & SEG1.HCVI.DIG_MI_DATA_DATA) >> SEG1.HCVI.DIG_MI_DATA_DATA_OFFSET

        return ['%8s%12s%9s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_SMP_OVF_UNF)[-1:],ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DIG_MV_DATA:

    @staticmethod
    def description():
        return ['%8s%12s%9s' % ('OVF_UNF', 'SMP_OVF_UNF', 'DATA'),'%8s%12s%9s' % ('-------', '-----------', '--------')]

    @staticmethod
    def decode(DIG_MV_DATA):

        FIELD_OVF_UNF = (DIG_MV_DATA & SEG1.HCVI.DIG_MV_DATA_OVF_UNF) >> SEG1.HCVI.DIG_MV_DATA_OVF_UNF_OFFSET
        FIELD_SMP_OVF_UNF = (DIG_MV_DATA & SEG1.HCVI.DIG_MV_DATA_SMP_OVF_UNF) >> SEG1.HCVI.DIG_MV_DATA_SMP_OVF_UNF_OFFSET
        FIELD_DATA = (DIG_MV_DATA & SEG1.HCVI.DIG_MV_DATA_DATA) >> SEG1.HCVI.DIG_MV_DATA_DATA_OFFSET

        return ['%8s%12s%9s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_SMP_OVF_UNF)[-1:],ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DIG_START:

    @staticmethod
    def description():
        return ['%6s' % ('DLY',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DIG_START):

        FIELD_DLY = (DIG_START & SEG1.HCVI.DIG_START_DLY) >> SEG1.HCVI.DIG_START_DLY_OFFSET

        return ['%6s' % (ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class DIG_STEP:

    @staticmethod
    def description():
        return ['%5s%7s' % ('STEP', 'DLY'),'%5s%7s' % ('----', '------')]

    @staticmethod
    def decode(DIG_STEP):

        FIELD_STEP = (DIG_STEP & SEG1.HCVI.DIG_STEP_STEP) >> SEG1.HCVI.DIG_STEP_STEP_OFFSET
        FIELD_DLY = (DIG_STEP & SEG1.HCVI.DIG_STEP_DLY) >> SEG1.HCVI.DIG_STEP_DLY_OFFSET

        return ['%5s%7s' % (ltoa(FIELD_STEP)[-1:],ltoa(FIELD_DLY)[-6:])]

################################################################################
#
class EVRDBG:

    @staticmethod
    def description():
        return ['%8s%4s%5s%5s%4s%4s%4s' % ('ALGN_EN', 'FRC', 'XDAT', 'FAIL', 'OPC', 'OPR', 'EV'),'%8s%4s%5s%5s%4s%4s%4s' % ('-------', '---', '----', '----', '---', '---', '---')]

    @staticmethod
    def decode(EVRDBG):

        FIELD_ALGN_EN = (EVRDBG & SEG1.CPIN.EVRDBG_ALGN_EN) >> SEG1.CPIN.EVRDBG_ALGN_EN_OFFSET
        FIELD_FRC = (EVRDBG & SEG1.CPIN.EVRDBG_FRC) >> SEG1.CPIN.EVRDBG_FRC_OFFSET
        FIELD_XDAT = (EVRDBG & SEG1.CPIN.EVRDBG_XDAT) >> SEG1.CPIN.EVRDBG_XDAT_OFFSET
        FIELD_FAIL = (EVRDBG & SEG1.CPIN.EVRDBG_FAIL) >> SEG1.CPIN.EVRDBG_FAIL_OFFSET
        FIELD_OPC = (EVRDBG & SEG1.CPIN.EVRDBG_OPC) >> SEG1.CPIN.EVRDBG_OPC_OFFSET
        FIELD_OPR = (EVRDBG & SEG1.CPIN.EVRDBG_OPR) >> SEG1.CPIN.EVRDBG_OPR_OFFSET
        FIELD_EV = (EVRDBG & SEG1.CPIN.EVRDBG_EV) >> SEG1.CPIN.EVRDBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVRGEN:

    @staticmethod
    def description():
        return ['%6s%5s%4s%4s' % ('FLDBG', 'DONE', 'LEV', 'EV'),'%6s%5s%4s%4s' % ('-----', '----', '---', '---')]

    @staticmethod
    def decode(EVRGEN):

        FIELD_FLDBG = (EVRGEN & SEG1.CPIN.EVRGEN_FLDBG) >> SEG1.CPIN.EVRGEN_FLDBG_OFFSET
        FIELD_DONE = (EVRGEN & SEG1.CPIN.EVRGEN_DONE) >> SEG1.CPIN.EVRGEN_DONE_OFFSET
        FIELD_LEV = (EVRGEN & SEG1.CPIN.EVRGEN_LEV) >> SEG1.CPIN.EVRGEN_LEV_OFFSET
        FIELD_EV = (EVRGEN & SEG1.CPIN.EVRGEN_EV) >> SEG1.CPIN.EVRGEN_EV_OFFSET

        return ['%6s%5s%4s%4s' % (ltoa(FIELD_FLDBG)[-1:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_LEV)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class FIFO_RD_DATA:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(FIFO_RD_DATA):

        FIELD_DATA = (FIFO_RD_DATA & SEG1.HCVI.FIFO_RD_DATA_DATA) >> SEG1.HCVI.FIFO_RD_DATA_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class FIFO_SMPL_CNT:

    @staticmethod
    def description():
        return ['%9s%9s' % ('SMPL_CNT', 'FIFO_CNT'),'%9s%9s' % ('--------', '--------')]

    @staticmethod
    def decode(FIFO_SMPL_CNT):

        FIELD_SMPL_CNT = (FIFO_SMPL_CNT & SEG1.HCVI.FIFO_SMPL_CNT_SMPL_CNT) >> SEG1.HCVI.FIFO_SMPL_CNT_SMPL_CNT_OFFSET
        FIELD_FIFO_CNT = (FIFO_SMPL_CNT & SEG1.HCVI.FIFO_SMPL_CNT_FIFO_CNT) >> SEG1.HCVI.FIFO_SMPL_CNT_FIFO_CNT_OFFSET

        return ['%9s%9s' % (ltoa(FIELD_SMPL_CNT)[-4:],ltoa(FIELD_FIFO_CNT)[-4:])]

################################################################################
#
class FIFO_STAT:

    @staticmethod
    def description():
        return ['%14s%15s%10s%11s' % ('FIFO_OVERFLOW', 'FIFO_UNDERFLOW', 'FIFO_FULL', 'FIFO_EMPTY'),'%14s%15s%10s%11s' % ('-------------', '--------------', '---------', '----------')]

    @staticmethod
    def decode(FIFO_STAT):

        FIELD_FIFO_OVERFLOW = (FIFO_STAT & SEG1.HCVI.FIFO_STAT_FIFO_OVERFLOW) >> SEG1.HCVI.FIFO_STAT_FIFO_OVERFLOW_OFFSET
        FIELD_FIFO_UNDERFLOW = (FIFO_STAT & SEG1.HCVI.FIFO_STAT_FIFO_UNDERFLOW) >> SEG1.HCVI.FIFO_STAT_FIFO_UNDERFLOW_OFFSET
        FIELD_FIFO_FULL = (FIFO_STAT & SEG1.HCVI.FIFO_STAT_FIFO_FULL) >> SEG1.HCVI.FIFO_STAT_FIFO_FULL_OFFSET
        FIELD_FIFO_EMPTY = (FIFO_STAT & SEG1.HCVI.FIFO_STAT_FIFO_EMPTY) >> SEG1.HCVI.FIFO_STAT_FIFO_EMPTY_OFFSET

        return ['%14s%15s%10s%11s' % (ltoa(FIELD_FIFO_OVERFLOW)[-1:],ltoa(FIELD_FIFO_UNDERFLOW)[-1:],ltoa(FIELD_FIFO_FULL)[-1:],ltoa(FIELD_FIFO_EMPTY)[-1:])]

################################################################################
#
class FIFO_WR_DATA:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(FIFO_WR_DATA):

        FIELD_DATA = (FIFO_WR_DATA & SEG1.HCVI.FIFO_WR_DATA_DATA) >> SEG1.HCVI.FIFO_WR_DATA_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class FPGA_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(FPGA_DIAG):

        FIELD_B3 = (FPGA_DIAG & SEG1.CPIN.FPGA_DIAG_B3) >> SEG1.CPIN.FPGA_DIAG_B3_OFFSET
        FIELD_B2 = (FPGA_DIAG & SEG1.CPIN.FPGA_DIAG_B2) >> SEG1.CPIN.FPGA_DIAG_B2_OFFSET
        FIELD_B1 = (FPGA_DIAG & SEG1.CPIN.FPGA_DIAG_B1) >> SEG1.CPIN.FPGA_DIAG_B1_OFFSET
        FIELD_N1 = (FPGA_DIAG & SEG1.CPIN.FPGA_DIAG_N1) >> SEG1.CPIN.FPGA_DIAG_N1_OFFSET
        FIELD_N0 = (FPGA_DIAG & SEG1.CPIN.FPGA_DIAG_N0) >> SEG1.CPIN.FPGA_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class FPGA_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(FPGA_REV):

        FIELD_MAJOR = (FPGA_REV & SEG1.CPIN.FPGA_REV_MAJOR) >> SEG1.CPIN.FPGA_REV_MAJOR_OFFSET
        FIELD_MINOR = (FPGA_REV & SEG1.CPIN.FPGA_REV_MINOR) >> SEG1.CPIN.FPGA_REV_MINOR_OFFSET
        FIELD_REV = (FPGA_REV & SEG1.CPIN.FPGA_REV_REV) >> SEG1.CPIN.FPGA_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class GATE_ON:

    @staticmethod
    def description():
        return ['%8s%8s' % ('GATE_ST', 'GATE_ON'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(GATE_ON):

        FIELD_GATE_ST = (GATE_ON & SEG1.HCVI.GATE_ON_GATE_ST) >> SEG1.HCVI.GATE_ON_GATE_ST_OFFSET
        FIELD_GATE_ON = (GATE_ON & SEG1.HCVI.GATE_ON_GATE_ON) >> SEG1.HCVI.GATE_ON_GATE_ON_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_GATE_ST)[-1:],ltoa(FIELD_GATE_ON)[-1:])]

################################################################################
#
class GATE_TIME:

    @staticmethod
    def description():
        return ['%7s' % ('TIME',),'%7s' % ('------',)]

    @staticmethod
    def decode(GATE_TIME):

        FIELD_TIME = (GATE_TIME & SEG1.HCVI.GATE_TIME_TIME) >> SEG1.HCVI.GATE_TIME_TIME_OFFSET

        return ['%7s' % (ltoa(FIELD_TIME)[-6:])]

################################################################################
#
class GPIO:

    @staticmethod
    def description():
        return ['%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % ('GPIO8_RDAT', 'GPIO8_RX', 'GPIO8_WDAT', 'GPIO7_RDAT', 'GPIO7_RX', 'GPIO7_WDAT', 'GPIO6_RDAT', 'GPIO6_RX', 'GPIO6_WDAT', 'GPIO5_RDAT', 'GPIO5_RX', 'GPIO5_WDAT', 'GPIO4_RDAT', 'GPIO4_RX', 'GPIO4_WDAT', 'GPIO3_RDAT', 'GPIO3_RX', 'GPIO3_WDAT', 'GPIO2_RDAT', 'GPIO2_RX', 'GPIO2_WDAT', 'GPIO1_RDAT', 'GPIO1_RX', 'GPIO1_WDAT'),'%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % ('----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------')]

    @staticmethod
    def decode(GPIO):

        FIELD_GPIO8_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO8_RDAT) >> SEG1.CPIN.GPIO_GPIO8_RDAT_OFFSET
        FIELD_GPIO8_RX = (GPIO & SEG1.CPIN.GPIO_GPIO8_RX) >> SEG1.CPIN.GPIO_GPIO8_RX_OFFSET
        FIELD_GPIO8_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO8_WDAT) >> SEG1.CPIN.GPIO_GPIO8_WDAT_OFFSET
        FIELD_GPIO7_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO7_RDAT) >> SEG1.CPIN.GPIO_GPIO7_RDAT_OFFSET
        FIELD_GPIO7_RX = (GPIO & SEG1.CPIN.GPIO_GPIO7_RX) >> SEG1.CPIN.GPIO_GPIO7_RX_OFFSET
        FIELD_GPIO7_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO7_WDAT) >> SEG1.CPIN.GPIO_GPIO7_WDAT_OFFSET
        FIELD_GPIO6_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO6_RDAT) >> SEG1.CPIN.GPIO_GPIO6_RDAT_OFFSET
        FIELD_GPIO6_RX = (GPIO & SEG1.CPIN.GPIO_GPIO6_RX) >> SEG1.CPIN.GPIO_GPIO6_RX_OFFSET
        FIELD_GPIO6_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO6_WDAT) >> SEG1.CPIN.GPIO_GPIO6_WDAT_OFFSET
        FIELD_GPIO5_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO5_RDAT) >> SEG1.CPIN.GPIO_GPIO5_RDAT_OFFSET
        FIELD_GPIO5_RX = (GPIO & SEG1.CPIN.GPIO_GPIO5_RX) >> SEG1.CPIN.GPIO_GPIO5_RX_OFFSET
        FIELD_GPIO5_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO5_WDAT) >> SEG1.CPIN.GPIO_GPIO5_WDAT_OFFSET
        FIELD_GPIO4_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO4_RDAT) >> SEG1.CPIN.GPIO_GPIO4_RDAT_OFFSET
        FIELD_GPIO4_RX = (GPIO & SEG1.CPIN.GPIO_GPIO4_RX) >> SEG1.CPIN.GPIO_GPIO4_RX_OFFSET
        FIELD_GPIO4_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO4_WDAT) >> SEG1.CPIN.GPIO_GPIO4_WDAT_OFFSET
        FIELD_GPIO3_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO3_RDAT) >> SEG1.CPIN.GPIO_GPIO3_RDAT_OFFSET
        FIELD_GPIO3_RX = (GPIO & SEG1.CPIN.GPIO_GPIO3_RX) >> SEG1.CPIN.GPIO_GPIO3_RX_OFFSET
        FIELD_GPIO3_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO3_WDAT) >> SEG1.CPIN.GPIO_GPIO3_WDAT_OFFSET
        FIELD_GPIO2_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO2_RDAT) >> SEG1.CPIN.GPIO_GPIO2_RDAT_OFFSET
        FIELD_GPIO2_RX = (GPIO & SEG1.CPIN.GPIO_GPIO2_RX) >> SEG1.CPIN.GPIO_GPIO2_RX_OFFSET
        FIELD_GPIO2_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO2_WDAT) >> SEG1.CPIN.GPIO_GPIO2_WDAT_OFFSET
        FIELD_GPIO1_RDAT = (GPIO & SEG1.CPIN.GPIO_GPIO1_RDAT) >> SEG1.CPIN.GPIO_GPIO1_RDAT_OFFSET
        FIELD_GPIO1_RX = (GPIO & SEG1.CPIN.GPIO_GPIO1_RX) >> SEG1.CPIN.GPIO_GPIO1_RX_OFFSET
        FIELD_GPIO1_WDAT = (GPIO & SEG1.CPIN.GPIO_GPIO1_WDAT) >> SEG1.CPIN.GPIO_GPIO1_WDAT_OFFSET

        return ['%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % (ltoa(FIELD_GPIO8_RDAT)[-1:],ltoa(FIELD_GPIO8_RX)[-1:],ltoa(FIELD_GPIO8_WDAT)[-1:],ltoa(FIELD_GPIO7_RDAT)[-1:],ltoa(FIELD_GPIO7_RX)[-1:],ltoa(FIELD_GPIO7_WDAT)[-1:],ltoa(FIELD_GPIO6_RDAT)[-1:],ltoa(FIELD_GPIO6_RX)[-1:],ltoa(FIELD_GPIO6_WDAT)[-1:],ltoa(FIELD_GPIO5_RDAT)[-1:],ltoa(FIELD_GPIO5_RX)[-1:],ltoa(FIELD_GPIO5_WDAT)[-1:],ltoa(FIELD_GPIO4_RDAT)[-1:],ltoa(FIELD_GPIO4_RX)[-1:],ltoa(FIELD_GPIO4_WDAT)[-1:],ltoa(FIELD_GPIO3_RDAT)[-1:],ltoa(FIELD_GPIO3_RX)[-1:],ltoa(FIELD_GPIO3_WDAT)[-1:],ltoa(FIELD_GPIO2_RDAT)[-1:],ltoa(FIELD_GPIO2_RX)[-1:],ltoa(FIELD_GPIO2_WDAT)[-1:],ltoa(FIELD_GPIO1_RDAT)[-1:],ltoa(FIELD_GPIO1_RX)[-1:],ltoa(FIELD_GPIO1_WDAT)[-1:])]

################################################################################
#
class I2C_CSR:

    @staticmethod
    def description():
        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('BUSY', 'ACT_IDLE', 'SM', 'RD_PTR', 'COL_ERR', 'NAK_ERR', 'NSI_ERR', 'RD_ERR', 'WR_ERR', 'SDA_DLY', 'RST', 'PORT', 'SPEED'),'%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('----', '--------', '---', '------', '-------', '-------', '-------', '------', '------', '-------', '---', '----', '-----')]

    @staticmethod
    def decode(I2C_CSR):

        FIELD_BUSY = (I2C_CSR & SEG1.HCVI.I2C_CSR_BUSY) >> SEG1.HCVI.I2C_CSR_BUSY_OFFSET
        FIELD_ACT_IDLE = (I2C_CSR & SEG1.HCVI.I2C_CSR_ACT_IDLE) >> SEG1.HCVI.I2C_CSR_ACT_IDLE_OFFSET
        FIELD_SM = (I2C_CSR & SEG1.HCVI.I2C_CSR_SM) >> SEG1.HCVI.I2C_CSR_SM_OFFSET
        FIELD_RD_PTR = (I2C_CSR & SEG1.HCVI.I2C_CSR_RD_PTR) >> SEG1.HCVI.I2C_CSR_RD_PTR_OFFSET
        FIELD_COL_ERR = (I2C_CSR & SEG1.HCVI.I2C_CSR_COL_ERR) >> SEG1.HCVI.I2C_CSR_COL_ERR_OFFSET
        FIELD_NAK_ERR = (I2C_CSR & SEG1.HCVI.I2C_CSR_NAK_ERR) >> SEG1.HCVI.I2C_CSR_NAK_ERR_OFFSET
        FIELD_NSI_ERR = (I2C_CSR & SEG1.HCVI.I2C_CSR_NSI_ERR) >> SEG1.HCVI.I2C_CSR_NSI_ERR_OFFSET
        FIELD_RD_ERR = (I2C_CSR & SEG1.HCVI.I2C_CSR_RD_ERR) >> SEG1.HCVI.I2C_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (I2C_CSR & SEG1.HCVI.I2C_CSR_WR_ERR) >> SEG1.HCVI.I2C_CSR_WR_ERR_OFFSET
        FIELD_SDA_DLY = (I2C_CSR & SEG1.HCVI.I2C_CSR_SDA_DLY) >> SEG1.HCVI.I2C_CSR_SDA_DLY_OFFSET
        FIELD_RST = (I2C_CSR & SEG1.HCVI.I2C_CSR_RST) >> SEG1.HCVI.I2C_CSR_RST_OFFSET
        FIELD_PORT = (I2C_CSR & SEG1.HCVI.I2C_CSR_PORT) >> SEG1.HCVI.I2C_CSR_PORT_OFFSET
        FIELD_SPEED = (I2C_CSR & SEG1.HCVI.I2C_CSR_SPEED) >> SEG1.HCVI.I2C_CSR_SPEED_OFFSET

        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_ACT_IDLE)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_COL_ERR)[-1:],ltoa(FIELD_NAK_ERR)[-1:],ltoa(FIELD_NSI_ERR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SDA_DLY)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class I2C_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(I2C_RD):

        FIELD_DAT = (I2C_RD & SEG1.HCVI.I2C_RD_DAT) >> SEG1.HCVI.I2C_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class I2C_WR:

    @staticmethod
    def description():
        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % ('RD_RST', 'START', 'STOP', 'MODE', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%6s%5s%5s%9s%6s%6s%6s' % ('------', '-----', '----', '----', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(I2C_WR):

        FIELD_RD_RST = (I2C_WR & SEG1.HCVI.I2C_WR_RD_RST) >> SEG1.HCVI.I2C_WR_RD_RST_OFFSET
        FIELD_START = (I2C_WR & SEG1.HCVI.I2C_WR_START) >> SEG1.HCVI.I2C_WR_START_OFFSET
        FIELD_STOP = (I2C_WR & SEG1.HCVI.I2C_WR_STOP) >> SEG1.HCVI.I2C_WR_STOP_OFFSET
        FIELD_MODE = (I2C_WR & SEG1.HCVI.I2C_WR_MODE) >> SEG1.HCVI.I2C_WR_MODE_OFFSET
        FIELD_SHFT_CNT = (I2C_WR & SEG1.HCVI.I2C_WR_SHFT_CNT) >> SEG1.HCVI.I2C_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (I2C_WR & SEG1.HCVI.I2C_WR_BYTE2) >> SEG1.HCVI.I2C_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (I2C_WR & SEG1.HCVI.I2C_WR_BYTE1) >> SEG1.HCVI.I2C_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (I2C_WR & SEG1.HCVI.I2C_WR_BYTE0) >> SEG1.HCVI.I2C_WR_BYTE0_OFFSET

        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class ILA_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%5s%5s%5s%4s' % ('MXB', 'MXP', 'LEN', 'DONE', 'TRGD', 'ARM'),'%4s%4s%5s%5s%5s%4s' % ('---', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(ILA_CSR):

        FIELD_MXB = (ILA_CSR & SEG1.HCVI.ILA_CSR_MXB) >> SEG1.HCVI.ILA_CSR_MXB_OFFSET
        FIELD_MXP = (ILA_CSR & SEG1.HCVI.ILA_CSR_MXP) >> SEG1.HCVI.ILA_CSR_MXP_OFFSET
        FIELD_LEN = (ILA_CSR & SEG1.HCVI.ILA_CSR_LEN) >> SEG1.HCVI.ILA_CSR_LEN_OFFSET
        FIELD_DONE = (ILA_CSR & SEG1.HCVI.ILA_CSR_DONE) >> SEG1.HCVI.ILA_CSR_DONE_OFFSET
        FIELD_TRGD = (ILA_CSR & SEG1.HCVI.ILA_CSR_TRGD) >> SEG1.HCVI.ILA_CSR_TRGD_OFFSET
        FIELD_ARM = (ILA_CSR & SEG1.HCVI.ILA_CSR_ARM) >> SEG1.HCVI.ILA_CSR_ARM_OFFSET

        return ['%4s%4s%5s%5s%5s%4s' % (ltoa(FIELD_MXB)[-2:],ltoa(FIELD_MXP)[-1:],ltoa(FIELD_LEN)[-4:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_TRGD)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class ILA_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_DAT):

        FIELD_DAT = (ILA_DAT & SEG1.HCVI.ILA_DAT_DAT) >> SEG1.HCVI.ILA_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_DAT_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('BLOCK', 'PTR'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(ILA_DAT_P):

        FIELD_BLOCK = (ILA_DAT_P & SEG1.HCVI.ILA_DAT_P_BLOCK) >> SEG1.HCVI.ILA_DAT_P_BLOCK_OFFSET
        FIELD_PTR = (ILA_DAT_P & SEG1.HCVI.ILA_DAT_P_PTR) >> SEG1.HCVI.ILA_DAT_P_PTR_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_BLOCK)[-2:],ltoa(FIELD_PTR)[-4:])]

################################################################################
#
class ILA_TRG_HO:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MATCHNUM', 'DAT'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(ILA_TRG_HO):

        FIELD_MATCHNUM = (ILA_TRG_HO & SEG1.HCVI.ILA_TRG_HO_MATCHNUM) >> SEG1.HCVI.ILA_TRG_HO_MATCHNUM_OFFSET
        FIELD_DAT = (ILA_TRG_HO & SEG1.HCVI.ILA_TRG_HO_DAT) >> SEG1.HCVI.ILA_TRG_HO_DAT_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MATCHNUM)[-4:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ILA_TRG_LOC:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(ILA_TRG_LOC):

        FIELD_ADR = (ILA_TRG_LOC & SEG1.HCVI.ILA_TRG_LOC_ADR) >> SEG1.HCVI.ILA_TRG_LOC_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class ILA_TRG_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_MSK):

        FIELD_DAT = (ILA_TRG_MSK & SEG1.HCVI.ILA_TRG_MSK_DAT) >> SEG1.HCVI.ILA_TRG_MSK_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_TRG_VAL:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_VAL):

        FIELD_DAT = (ILA_TRG_VAL & SEG1.HCVI.ILA_TRG_VAL_DAT) >> SEG1.HCVI.ILA_TRG_VAL_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ITRG_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % ('ERRB', 'ERRA', 'DLYIP', 'ARMED', 'BUSY', 'CTRM', 'CTR', 'DLY'),'%5s%5s%6s%6s%5s%5s%4s%6s' % ('----', '----', '-----', '-----', '----', '----', '---', '-----')]

    @staticmethod
    def decode(ITRG_CSR):

        FIELD_ERRB = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_ERRB) >> SEG1.HCVI.ITRG_CSR_ERRB_OFFSET
        FIELD_ERRA = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_ERRA) >> SEG1.HCVI.ITRG_CSR_ERRA_OFFSET
        FIELD_DLYIP = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_DLYIP) >> SEG1.HCVI.ITRG_CSR_DLYIP_OFFSET
        FIELD_ARMED = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_ARMED) >> SEG1.HCVI.ITRG_CSR_ARMED_OFFSET
        FIELD_BUSY = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_BUSY) >> SEG1.HCVI.ITRG_CSR_BUSY_OFFSET
        FIELD_CTRM = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_CTRM) >> SEG1.HCVI.ITRG_CSR_CTRM_OFFSET
        FIELD_CTR = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_CTR) >> SEG1.HCVI.ITRG_CSR_CTR_OFFSET
        FIELD_DLY = (ITRG_CSR & SEG1.HCVI.ITRG_CSR_DLY) >> SEG1.HCVI.ITRG_CSR_DLY_OFFSET

        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % (ltoa(FIELD_ERRB)[-1:],ltoa(FIELD_ERRA)[-1:],ltoa(FIELD_DLYIP)[-1:],ltoa(FIELD_ARMED)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CTRM)[-1:],ltoa(FIELD_CTR)[-1:],ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class ITRG_CSR_P:

    @staticmethod
    def description():
        return ['%4s%6s%4s' % ('MAX', 'ENEVA', 'NUM'),'%4s%6s%4s' % ('---', '-----', '---')]

    @staticmethod
    def decode(ITRG_CSR_P):

        FIELD_MAX = (ITRG_CSR_P & SEG1.HCVI.ITRG_CSR_P_MAX) >> SEG1.HCVI.ITRG_CSR_P_MAX_OFFSET
        FIELD_ENEVA = (ITRG_CSR_P & SEG1.HCVI.ITRG_CSR_P_ENEVA) >> SEG1.HCVI.ITRG_CSR_P_ENEVA_OFFSET
        FIELD_NUM = (ITRG_CSR_P & SEG1.HCVI.ITRG_CSR_P_NUM) >> SEG1.HCVI.ITRG_CSR_P_NUM_OFFSET

        return ['%4s%6s%4s' % (ltoa(FIELD_MAX)[-1:],ltoa(FIELD_ENEVA)[-1:],ltoa(FIELD_NUM)[-1:])]

################################################################################
#
class ITR_CTL:

    @staticmethod
    def description():
        return ['%8s%11s%10s%7s%8s%9s%9s' % ('MSI_INC', 'INTRPT_MSI', 'INTRPT_EN', 'MIR_EN', 'CLR_ERR', 'HOLD_OFF', 'WD_TIMER'),'%8s%11s%10s%7s%8s%9s%9s' % ('-------', '----------', '---------', '------', '-------', '--------', '--------')]

    @staticmethod
    def decode(ITR_CTL):

        FIELD_MSI_INC = (ITR_CTL & SEG0.CPIN.ITR_CTL_MSI_INC) >> SEG0.CPIN.ITR_CTL_MSI_INC_OFFSET
        FIELD_INTRPT_MSI = (ITR_CTL & SEG0.CPIN.ITR_CTL_INTRPT_MSI) >> SEG0.CPIN.ITR_CTL_INTRPT_MSI_OFFSET
        FIELD_INTRPT_EN = (ITR_CTL & SEG0.CPIN.ITR_CTL_INTRPT_EN) >> SEG0.CPIN.ITR_CTL_INTRPT_EN_OFFSET
        FIELD_MIR_EN = (ITR_CTL & SEG0.CPIN.ITR_CTL_MIR_EN) >> SEG0.CPIN.ITR_CTL_MIR_EN_OFFSET
        FIELD_CLR_ERR = (ITR_CTL & SEG0.CPIN.ITR_CTL_CLR_ERR) >> SEG0.CPIN.ITR_CTL_CLR_ERR_OFFSET
        FIELD_HOLD_OFF = (ITR_CTL & SEG0.CPIN.ITR_CTL_HOLD_OFF) >> SEG0.CPIN.ITR_CTL_HOLD_OFF_OFFSET
        FIELD_WD_TIMER = (ITR_CTL & SEG0.CPIN.ITR_CTL_WD_TIMER) >> SEG0.CPIN.ITR_CTL_WD_TIMER_OFFSET

        return ['%8s%11s%10s%7s%8s%9s%9s' % (ltoa(FIELD_MSI_INC)[-1:],ltoa(FIELD_INTRPT_MSI)[-1:],ltoa(FIELD_INTRPT_EN)[-1:],ltoa(FIELD_MIR_EN)[-1:],ltoa(FIELD_CLR_ERR)[-1:],ltoa(FIELD_HOLD_OFF)[-1:],ltoa(FIELD_WD_TIMER)[-1:])]

################################################################################
#
class MEAS_ACCU:

    @staticmethod
    def description():
        return ['%9s%9s' % ('MEAS_ERR', 'DAT'),'%9s%9s' % ('--------', '--------')]

    @staticmethod
    def decode(MEAS_ACCU):

        FIELD_MEAS_ERR = (MEAS_ACCU & SEG1.HCVI.MEAS_ACCU_MEAS_ERR) >> SEG1.HCVI.MEAS_ACCU_MEAS_ERR_OFFSET
        FIELD_DAT = (MEAS_ACCU & SEG1.HCVI.MEAS_ACCU_DAT) >> SEG1.HCVI.MEAS_ACCU_DAT_OFFSET

        return ['%9s%9s' % (ltoa(FIELD_MEAS_ERR)[-1:],ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class MEAS_ACCU_P:

    @staticmethod
    def description():
        return ['%4s' % ('NUM',),'%4s' % ('---',)]

    @staticmethod
    def decode(MEAS_ACCU_P):

        FIELD_NUM = (MEAS_ACCU_P & SEG1.HCVI.MEAS_ACCU_P_NUM) >> SEG1.HCVI.MEAS_ACCU_P_NUM_OFFSET

        return ['%4s' % (ltoa(FIELD_NUM)[-1:])]

################################################################################
#
class MEAS_GATE:

    @staticmethod
    def description():
        return ['%10s%18s%13s%13s' % ('MEAS_MODE', 'MEAS_SYNC_TRG_SEL', 'GATE_ON_MODE', 'SYNC_TRG_SEL'),'%10s%18s%13s%13s' % ('---------', '-----------------', '------------', '------------')]

    @staticmethod
    def decode(MEAS_GATE):

        FIELD_MEAS_MODE = (MEAS_GATE & SEG1.HCVI.MEAS_GATE_MEAS_MODE) >> SEG1.HCVI.MEAS_GATE_MEAS_MODE_OFFSET
        FIELD_MEAS_SYNC_TRG_SEL = (MEAS_GATE & SEG1.HCVI.MEAS_GATE_MEAS_SYNC_TRG_SEL) >> SEG1.HCVI.MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET
        FIELD_GATE_ON_MODE = (MEAS_GATE & SEG1.HCVI.MEAS_GATE_GATE_ON_MODE) >> SEG1.HCVI.MEAS_GATE_GATE_ON_MODE_OFFSET
        FIELD_SYNC_TRG_SEL = (MEAS_GATE & SEG1.HCVI.MEAS_GATE_SYNC_TRG_SEL) >> SEG1.HCVI.MEAS_GATE_SYNC_TRG_SEL_OFFSET

        return ['%10s%18s%13s%13s' % (ltoa(FIELD_MEAS_MODE)[-1:],ltoa(FIELD_MEAS_SYNC_TRG_SEL)[-1:],ltoa(FIELD_GATE_ON_MODE)[-1:],ltoa(FIELD_SYNC_TRG_SEL)[-1:])]

################################################################################
#
class MEAS_STAT:

    @staticmethod
    def description():
        return ['%10s' % ('RX_TRG_ST',),'%10s' % ('---------',)]

    @staticmethod
    def decode(MEAS_STAT):

        FIELD_RX_TRG_ST = (MEAS_STAT & SEG1.HCVI.MEAS_STAT_RX_TRG_ST) >> SEG1.HCVI.MEAS_STAT_RX_TRG_ST_OFFSET

        return ['%10s' % (ltoa(FIELD_RX_TRG_ST)[-1:])]

################################################################################
#
class MIR_CPUL:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MIR_CPUL):

        FIELD_ADDR = (MIR_CPUL & SEG0.CPIN.MIR_CPUL_ADDR) >> SEG0.CPIN.MIR_CPUL_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class MIR_CPUU:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MIR_CPUU):

        FIELD_ADDR = (MIR_CPUU & SEG0.CPIN.MIR_CPUU_ADDR) >> SEG0.CPIN.MIR_CPUU_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class MSMPL_REQ:

    @staticmethod
    def description():
        return ['%13s%4s%4s%12s' % ('CLR_MEAS_ERR', 'TRG', 'ARM', 'CH_SMPL_VAL'),'%13s%4s%4s%12s' % ('------------', '---', '---', '-----------')]

    @staticmethod
    def decode(MSMPL_REQ):

        FIELD_CLR_MEAS_ERR = (MSMPL_REQ & SEG1.HCVI.MSMPL_REQ_CLR_MEAS_ERR) >> SEG1.HCVI.MSMPL_REQ_CLR_MEAS_ERR_OFFSET
        FIELD_TRG = (MSMPL_REQ & SEG1.HCVI.MSMPL_REQ_TRG) >> SEG1.HCVI.MSMPL_REQ_TRG_OFFSET
        FIELD_ARM = (MSMPL_REQ & SEG1.HCVI.MSMPL_REQ_ARM) >> SEG1.HCVI.MSMPL_REQ_ARM_OFFSET
        FIELD_CH_SMPL_VAL = (MSMPL_REQ & SEG1.HCVI.MSMPL_REQ_CH_SMPL_VAL) >> SEG1.HCVI.MSMPL_REQ_CH_SMPL_VAL_OFFSET

        return ['%13s%4s%4s%12s' % (ltoa(FIELD_CLR_MEAS_ERR)[-1:],ltoa(FIELD_TRG)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_CH_SMPL_VAL)[-4:])]

################################################################################
#
class RAIL_MISC:

    @staticmethod
    def description():
        return ['%4s%18s%18s%18s%18s%4s%14s%11s%11s%12s%13s%11s%4s%4s%5s%7s%10s' % ('RP', 'NRAIL_BAL_TOO_BIG', 'PRAIL_BAL_TOO_BIG', 'NRAIL_30A_TOO_BIG', 'PRAIL_30A_TOO_BIG', 'ID', 'TEMP_GT_75DEG', 'SW_SPI_BSY', 'DBG_SPI_SM', 'DBG_SPI_XFR', 'SW_SPI_STATE', 'WR_BSY_ERR', 'SPD', 'PWR', 'VREF', '30A_EN', 'RAIL_SW_A'),'%4s%18s%18s%18s%18s%4s%14s%11s%11s%12s%13s%11s%4s%4s%5s%7s%10s' % ('---', '-----------------', '-----------------', '-----------------', '-----------------', '---', '-------------', '----------', '----------', '-----------', '------------', '----------', '---', '---', '----', '------', '---------')]

    @staticmethod
    def decode(RAIL_MISC):

        FIELD_RP = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_RP) >> SEG1.HCVI.RAIL_MISC_RP_OFFSET
        FIELD_NRAIL_BAL_TOO_BIG = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_NRAIL_BAL_TOO_BIG) >> SEG1.HCVI.RAIL_MISC_NRAIL_BAL_TOO_BIG_OFFSET
        FIELD_PRAIL_BAL_TOO_BIG = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_PRAIL_BAL_TOO_BIG) >> SEG1.HCVI.RAIL_MISC_PRAIL_BAL_TOO_BIG_OFFSET
        FIELD_NRAIL_30A_TOO_BIG = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_NRAIL_30A_TOO_BIG) >> SEG1.HCVI.RAIL_MISC_NRAIL_30A_TOO_BIG_OFFSET
        FIELD_PRAIL_30A_TOO_BIG = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_PRAIL_30A_TOO_BIG) >> SEG1.HCVI.RAIL_MISC_PRAIL_30A_TOO_BIG_OFFSET
        FIELD_ID = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_ID) >> SEG1.HCVI.RAIL_MISC_ID_OFFSET
        FIELD_TEMP_GT_75DEG = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_TEMP_GT_75DEG) >> SEG1.HCVI.RAIL_MISC_TEMP_GT_75DEG_OFFSET
        FIELD_SW_SPI_BSY = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_SW_SPI_BSY) >> SEG1.HCVI.RAIL_MISC_SW_SPI_BSY_OFFSET
        FIELD_DBG_SPI_SM = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_DBG_SPI_SM) >> SEG1.HCVI.RAIL_MISC_DBG_SPI_SM_OFFSET
        FIELD_DBG_SPI_XFR = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_DBG_SPI_XFR) >> SEG1.HCVI.RAIL_MISC_DBG_SPI_XFR_OFFSET
        FIELD_SW_SPI_STATE = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_SW_SPI_STATE) >> SEG1.HCVI.RAIL_MISC_SW_SPI_STATE_OFFSET
        FIELD_WR_BSY_ERR = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_WR_BSY_ERR) >> SEG1.HCVI.RAIL_MISC_WR_BSY_ERR_OFFSET
        FIELD_SPD = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_SPD) >> SEG1.HCVI.RAIL_MISC_SPD_OFFSET
        FIELD_PWR = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_PWR) >> SEG1.HCVI.RAIL_MISC_PWR_OFFSET
        FIELD_VREF = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_VREF) >> SEG1.HCVI.RAIL_MISC_VREF_OFFSET
        FIELD_30A_EN = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_30A_EN) >> SEG1.HCVI.RAIL_MISC_30A_EN_OFFSET
        FIELD_RAIL_SW_A = (RAIL_MISC & SEG1.HCVI.RAIL_MISC_RAIL_SW_A) >> SEG1.HCVI.RAIL_MISC_RAIL_SW_A_OFFSET

        return ['%4s%18s%18s%18s%18s%4s%14s%11s%11s%12s%13s%11s%4s%4s%5s%7s%10s' % (ltoa(FIELD_RP)[-1:],ltoa(FIELD_NRAIL_BAL_TOO_BIG)[-1:],ltoa(FIELD_PRAIL_BAL_TOO_BIG)[-1:],ltoa(FIELD_NRAIL_30A_TOO_BIG)[-1:],ltoa(FIELD_PRAIL_30A_TOO_BIG)[-1:],ltoa(FIELD_ID)[-1:],ltoa(FIELD_TEMP_GT_75DEG)[-1:],ltoa(FIELD_SW_SPI_BSY)[-1:],ltoa(FIELD_DBG_SPI_SM)[-1:],ltoa(FIELD_DBG_SPI_XFR)[-1:],ltoa(FIELD_SW_SPI_STATE)[-1:],ltoa(FIELD_WR_BSY_ERR)[-1:],ltoa(FIELD_SPD)[-1:],ltoa(FIELD_PWR)[-1:],ltoa(FIELD_VREF)[-1:],ltoa(FIELD_30A_EN)[-1:],ltoa(FIELD_RAIL_SW_A)[-1:])]

################################################################################
#
class RDAC_DATA:

    @staticmethod
    def description():
        return ['%17s%4s%17s%4s' % ('NEG_RAMP_DISABLE', 'NEG', 'POS_RAMP_DISABLE', 'POS'),'%17s%4s%17s%4s' % ('----------------', '---', '----------------', '---')]

    @staticmethod
    def decode(RDAC_DATA):

        FIELD_NEG_RAMP_DISABLE = (RDAC_DATA & SEG1.HCVI.RDAC_DATA_NEG_RAMP_DISABLE) >> SEG1.HCVI.RDAC_DATA_NEG_RAMP_DISABLE_OFFSET
        FIELD_NEG = (RDAC_DATA & SEG1.HCVI.RDAC_DATA_NEG) >> SEG1.HCVI.RDAC_DATA_NEG_OFFSET
        FIELD_POS_RAMP_DISABLE = (RDAC_DATA & SEG1.HCVI.RDAC_DATA_POS_RAMP_DISABLE) >> SEG1.HCVI.RDAC_DATA_POS_RAMP_DISABLE_OFFSET
        FIELD_POS = (RDAC_DATA & SEG1.HCVI.RDAC_DATA_POS) >> SEG1.HCVI.RDAC_DATA_POS_OFFSET

        return ['%17s%4s%17s%4s' % (ltoa(FIELD_NEG_RAMP_DISABLE)[-1:],ltoa(FIELD_NEG)[-3:],ltoa(FIELD_POS_RAMP_DISABLE)[-1:],ltoa(FIELD_POS)[-3:])]

################################################################################
#
class RDSIZE:

    @staticmethod
    def description():
        return ['%7s%9s' % ('ENABLE', 'VAL'),'%7s%9s' % ('------', '--------')]

    @staticmethod
    def decode(RDSIZE):

        FIELD_ENABLE = (RDSIZE & SEG1.HCVI.RDSIZE_ENABLE) >> SEG1.HCVI.RDSIZE_ENABLE_OFFSET
        FIELD_VAL = (RDSIZE & SEG1.HCVI.RDSIZE_VAL) >> SEG1.HCVI.RDSIZE_VAL_OFFSET

        return ['%7s%9s' % (ltoa(FIELD_ENABLE)[-1:],ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class RLY:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%5s%5s%4s%4s' % ('HHS', 'LHS', 'HFC', 'LFC', 'GC', 'RHS1', 'RLS1', 'FH1', 'FL1'),'%4s%4s%4s%4s%4s%5s%5s%4s%4s' % ('---', '---', '---', '---', '---', '----', '----', '---', '---')]

    @staticmethod
    def decode(RLY):

        FIELD_HHS = (RLY & SEG1.HCVI.RLY_HHS) >> SEG1.HCVI.RLY_HHS_OFFSET
        FIELD_LHS = (RLY & SEG1.HCVI.RLY_LHS) >> SEG1.HCVI.RLY_LHS_OFFSET
        FIELD_HFC = (RLY & SEG1.HCVI.RLY_HFC) >> SEG1.HCVI.RLY_HFC_OFFSET
        FIELD_LFC = (RLY & SEG1.HCVI.RLY_LFC) >> SEG1.HCVI.RLY_LFC_OFFSET
        FIELD_GC = (RLY & SEG1.HCVI.RLY_GC) >> SEG1.HCVI.RLY_GC_OFFSET
        FIELD_RHS1 = (RLY & SEG1.HCVI.RLY_RHS1) >> SEG1.HCVI.RLY_RHS1_OFFSET
        FIELD_RLS1 = (RLY & SEG1.HCVI.RLY_RLS1) >> SEG1.HCVI.RLY_RLS1_OFFSET
        FIELD_FH1 = (RLY & SEG1.HCVI.RLY_FH1) >> SEG1.HCVI.RLY_FH1_OFFSET
        FIELD_FL1 = (RLY & SEG1.HCVI.RLY_FL1) >> SEG1.HCVI.RLY_FL1_OFFSET

        return ['%4s%4s%4s%4s%4s%5s%5s%4s%4s' % (ltoa(FIELD_HHS)[-1:],ltoa(FIELD_LHS)[-1:],ltoa(FIELD_HFC)[-1:],ltoa(FIELD_LFC)[-1:],ltoa(FIELD_GC)[-1:],ltoa(FIELD_RHS1)[-1:],ltoa(FIELD_RLS1)[-1:],ltoa(FIELD_FH1)[-1:],ltoa(FIELD_FL1)[-1:])]

################################################################################
#
class RLY_CSR:

    @staticmethod
    def description():
        return ['%5s%9s%7s%7s' % ('BUSY', 'TEST_SDO', 'PDCD_L', 'SPLD_L'),'%5s%9s%7s%7s' % ('----', '--------', '------', '------')]

    @staticmethod
    def decode(RLY_CSR):

        FIELD_BUSY = (RLY_CSR & SEG1.HCVI.RLY_CSR_BUSY) >> SEG1.HCVI.RLY_CSR_BUSY_OFFSET
        FIELD_TEST_SDO = (RLY_CSR & SEG1.HCVI.RLY_CSR_TEST_SDO) >> SEG1.HCVI.RLY_CSR_TEST_SDO_OFFSET
        FIELD_PDCD_L = (RLY_CSR & SEG1.HCVI.RLY_CSR_PDCD_L) >> SEG1.HCVI.RLY_CSR_PDCD_L_OFFSET
        FIELD_SPLD_L = (RLY_CSR & SEG1.HCVI.RLY_CSR_SPLD_L) >> SEG1.HCVI.RLY_CSR_SPLD_L_OFFSET

        return ['%5s%9s%7s%7s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_TEST_SDO)[-1:],ltoa(FIELD_PDCD_L)[-1:],ltoa(FIELD_SPLD_L)[-1:])]

################################################################################
#
class RLY_I_SHARE:

    @staticmethod
    def description():
        return ['%8s%8s' % ('CH1MSTR', 'CH2MSTR'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(RLY_I_SHARE):

        FIELD_CH1MSTR = (RLY_I_SHARE & SEG1.HCVI.RLY_I_SHARE_CH1MSTR) >> SEG1.HCVI.RLY_I_SHARE_CH1MSTR_OFFSET
        FIELD_CH2MSTR = (RLY_I_SHARE & SEG1.HCVI.RLY_I_SHARE_CH2MSTR) >> SEG1.HCVI.RLY_I_SHARE_CH2MSTR_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_CH1MSTR)[-1:],ltoa(FIELD_CH2MSTR)[-1:])]

################################################################################
#
class RLY_I_SHARE_ERR:

    @staticmethod
    def description():
        return ['%12s%12s' % ('CH2MSTR_ERR', 'CH1MSTR_ERR'),'%12s%12s' % ('-----------', '-----------')]

    @staticmethod
    def decode(RLY_I_SHARE_ERR):

        FIELD_CH2MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.HCVI.RLY_I_SHARE_ERR_CH2MSTR_ERR) >> SEG1.HCVI.RLY_I_SHARE_ERR_CH2MSTR_ERR_OFFSET
        FIELD_CH1MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.HCVI.RLY_I_SHARE_ERR_CH1MSTR_ERR) >> SEG1.HCVI.RLY_I_SHARE_ERR_CH1MSTR_ERR_OFFSET

        return ['%12s%12s' % (ltoa(FIELD_CH2MSTR_ERR)[-1:],ltoa(FIELD_CH1MSTR_ERR)[-1:])]

################################################################################
#
class RLY_LFC_DELAY:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(RLY_LFC_DELAY):

        FIELD_VAL = (RLY_LFC_DELAY & SEG1.HCVI.RLY_LFC_DELAY_VAL) >> SEG1.HCVI.RLY_LFC_DELAY_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class RLY_LFC_DLY:

    @staticmethod
    def description():
        return ['%15s%15s' % ('RLY_LFC_DLY_ST', 'RLY_LFC_DLY_EN'),'%15s%15s' % ('--------------', '--------------')]

    @staticmethod
    def decode(RLY_LFC_DLY):

        FIELD_RLY_LFC_DLY_ST = (RLY_LFC_DLY & SEG1.HCVI.RLY_LFC_DLY_RLY_LFC_DLY_ST) >> SEG1.HCVI.RLY_LFC_DLY_RLY_LFC_DLY_ST_OFFSET
        FIELD_RLY_LFC_DLY_EN = (RLY_LFC_DLY & SEG1.HCVI.RLY_LFC_DLY_RLY_LFC_DLY_EN) >> SEG1.HCVI.RLY_LFC_DLY_RLY_LFC_DLY_EN_OFFSET

        return ['%15s%15s' % (ltoa(FIELD_RLY_LFC_DLY_ST)[-1:],ltoa(FIELD_RLY_LFC_DLY_EN)[-1:])]

################################################################################
#
class RSC_CPI_FIFO:

    @staticmethod
    def description():
        return ['%12s%14s%7s' % ('CNT_FIFO_WR', 'CNT_STORE_ALL', 'DATA'),'%12s%14s%7s' % ('-----------', '-------------', '------')]

    @staticmethod
    def decode(RSC_CPI_FIFO):

        FIELD_CNT_FIFO_WR = (RSC_CPI_FIFO & SEG1.RSC.RSC_CPI_FIFO_CNT_FIFO_WR) >> SEG1.RSC.RSC_CPI_FIFO_CNT_FIFO_WR_OFFSET
        FIELD_CNT_STORE_ALL = (RSC_CPI_FIFO & SEG1.RSC.RSC_CPI_FIFO_CNT_STORE_ALL) >> SEG1.RSC.RSC_CPI_FIFO_CNT_STORE_ALL_OFFSET
        FIELD_DATA = (RSC_CPI_FIFO & SEG1.RSC.RSC_CPI_FIFO_DATA) >> SEG1.RSC.RSC_CPI_FIFO_DATA_OFFSET

        return ['%12s%14s%7s' % (ltoa(FIELD_CNT_FIFO_WR)[-2:],ltoa(FIELD_CNT_STORE_ALL)[-1:],ltoa(FIELD_DATA)[-6:])]

################################################################################
#
class RSC_CSR:

    @staticmethod
    def description():
        return ['%9s%9s%10s%11s%9s%13s%8s%8s%13s%8s%13s%10s' % ('FIFO_OVF', 'FIFO_UNF', 'FIFO_FULL', 'FIFO_EMPTY', 'ACCU_BSY', 'I2C_CTRL_BSY', 'I2C_BSY', 'RSC_BSY', 'I2C_CTRL_RST', 'RSC_RST', 'FACTORY_MODE', 'STORE_ALL'),'%9s%9s%10s%11s%9s%13s%8s%8s%13s%8s%13s%10s' % ('--------', '--------', '---------', '----------', '--------', '------------', '-------', '-------', '------------', '-------', '------------', '---------')]

    @staticmethod
    def decode(RSC_CSR):

        FIELD_FIFO_OVF = (RSC_CSR & SEG1.RSC.RSC_CSR_FIFO_OVF) >> SEG1.RSC.RSC_CSR_FIFO_OVF_OFFSET
        FIELD_FIFO_UNF = (RSC_CSR & SEG1.RSC.RSC_CSR_FIFO_UNF) >> SEG1.RSC.RSC_CSR_FIFO_UNF_OFFSET
        FIELD_FIFO_FULL = (RSC_CSR & SEG1.RSC.RSC_CSR_FIFO_FULL) >> SEG1.RSC.RSC_CSR_FIFO_FULL_OFFSET
        FIELD_FIFO_EMPTY = (RSC_CSR & SEG1.RSC.RSC_CSR_FIFO_EMPTY) >> SEG1.RSC.RSC_CSR_FIFO_EMPTY_OFFSET
        FIELD_ACCU_BSY = (RSC_CSR & SEG1.RSC.RSC_CSR_ACCU_BSY) >> SEG1.RSC.RSC_CSR_ACCU_BSY_OFFSET
        FIELD_I2C_CTRL_BSY = (RSC_CSR & SEG1.RSC.RSC_CSR_I2C_CTRL_BSY) >> SEG1.RSC.RSC_CSR_I2C_CTRL_BSY_OFFSET
        FIELD_I2C_BSY = (RSC_CSR & SEG1.RSC.RSC_CSR_I2C_BSY) >> SEG1.RSC.RSC_CSR_I2C_BSY_OFFSET
        FIELD_RSC_BSY = (RSC_CSR & SEG1.RSC.RSC_CSR_RSC_BSY) >> SEG1.RSC.RSC_CSR_RSC_BSY_OFFSET
        FIELD_I2C_CTRL_RST = (RSC_CSR & SEG1.RSC.RSC_CSR_I2C_CTRL_RST) >> SEG1.RSC.RSC_CSR_I2C_CTRL_RST_OFFSET
        FIELD_RSC_RST = (RSC_CSR & SEG1.RSC.RSC_CSR_RSC_RST) >> SEG1.RSC.RSC_CSR_RSC_RST_OFFSET
        FIELD_FACTORY_MODE = (RSC_CSR & SEG1.RSC.RSC_CSR_FACTORY_MODE) >> SEG1.RSC.RSC_CSR_FACTORY_MODE_OFFSET
        FIELD_STORE_ALL = (RSC_CSR & SEG1.RSC.RSC_CSR_STORE_ALL) >> SEG1.RSC.RSC_CSR_STORE_ALL_OFFSET

        return ['%9s%9s%10s%11s%9s%13s%8s%8s%13s%8s%13s%10s' % (ltoa(FIELD_FIFO_OVF)[-1:],ltoa(FIELD_FIFO_UNF)[-1:],ltoa(FIELD_FIFO_FULL)[-1:],ltoa(FIELD_FIFO_EMPTY)[-1:],ltoa(FIELD_ACCU_BSY)[-1:],ltoa(FIELD_I2C_CTRL_BSY)[-1:],ltoa(FIELD_I2C_BSY)[-1:],ltoa(FIELD_RSC_BSY)[-1:],ltoa(FIELD_I2C_CTRL_RST)[-1:],ltoa(FIELD_RSC_RST)[-1:],ltoa(FIELD_FACTORY_MODE)[-1:],ltoa(FIELD_STORE_ALL)[-1:])]

################################################################################
#
class RSC_FRAMDAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSC_FRAMDAT):

        FIELD_VAL = (RSC_FRAMDAT & SEG1.RSC.RSC_FRAMDAT_VAL) >> SEG1.RSC.RSC_FRAMDAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class RSC_FRAMDAT_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(RSC_FRAMDAT_P):

        FIELD_ADR = (RSC_FRAMDAT_P & SEG1.RSC.RSC_FRAMDAT_P_ADR) >> SEG1.RSC.RSC_FRAMDAT_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class RSC_I2C_CSR:

    @staticmethod
    def description():
        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s' % ('BUSY', 'ACT_IDLE', 'SM', 'RD_PTR', 'COL_ERR', 'NAK_ERR', 'NSI_ERR', 'RD_ERR', 'WR_ERR', 'SDA_DLY', 'RST'),'%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s' % ('----', '--------', '---', '------', '-------', '-------', '-------', '------', '------', '-------', '---')]

    @staticmethod
    def decode(RSC_I2C_CSR):

        FIELD_BUSY = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_BUSY) >> SEG1.RSC.RSC_I2C_CSR_BUSY_OFFSET
        FIELD_ACT_IDLE = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_ACT_IDLE) >> SEG1.RSC.RSC_I2C_CSR_ACT_IDLE_OFFSET
        FIELD_SM = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_SM) >> SEG1.RSC.RSC_I2C_CSR_SM_OFFSET
        FIELD_RD_PTR = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_RD_PTR) >> SEG1.RSC.RSC_I2C_CSR_RD_PTR_OFFSET
        FIELD_COL_ERR = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_COL_ERR) >> SEG1.RSC.RSC_I2C_CSR_COL_ERR_OFFSET
        FIELD_NAK_ERR = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_NAK_ERR) >> SEG1.RSC.RSC_I2C_CSR_NAK_ERR_OFFSET
        FIELD_NSI_ERR = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_NSI_ERR) >> SEG1.RSC.RSC_I2C_CSR_NSI_ERR_OFFSET
        FIELD_RD_ERR = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_RD_ERR) >> SEG1.RSC.RSC_I2C_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_WR_ERR) >> SEG1.RSC.RSC_I2C_CSR_WR_ERR_OFFSET
        FIELD_SDA_DLY = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_SDA_DLY) >> SEG1.RSC.RSC_I2C_CSR_SDA_DLY_OFFSET
        FIELD_RST = (RSC_I2C_CSR & SEG1.RSC.RSC_I2C_CSR_RST) >> SEG1.RSC.RSC_I2C_CSR_RST_OFFSET

        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_ACT_IDLE)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_COL_ERR)[-1:],ltoa(FIELD_NAK_ERR)[-1:],ltoa(FIELD_NSI_ERR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SDA_DLY)[-1:],ltoa(FIELD_RST)[-1:])]

################################################################################
#
class RSC_I2C_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSC_I2C_RD):

        FIELD_DAT = (RSC_I2C_RD & SEG1.RSC.RSC_I2C_RD_DAT) >> SEG1.RSC.RSC_I2C_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class RSC_I2C_WR:

    @staticmethod
    def description():
        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % ('RD_RST', 'START', 'STOP', 'MODE', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%6s%5s%5s%9s%6s%6s%6s' % ('------', '-----', '----', '----', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(RSC_I2C_WR):

        FIELD_RD_RST = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_RD_RST) >> SEG1.RSC.RSC_I2C_WR_RD_RST_OFFSET
        FIELD_START = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_START) >> SEG1.RSC.RSC_I2C_WR_START_OFFSET
        FIELD_STOP = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_STOP) >> SEG1.RSC.RSC_I2C_WR_STOP_OFFSET
        FIELD_MODE = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_MODE) >> SEG1.RSC.RSC_I2C_WR_MODE_OFFSET
        FIELD_SHFT_CNT = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_SHFT_CNT) >> SEG1.RSC.RSC_I2C_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_BYTE2) >> SEG1.RSC.RSC_I2C_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_BYTE1) >> SEG1.RSC.RSC_I2C_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (RSC_I2C_WR & SEG1.RSC.RSC_I2C_WR_BYTE0) >> SEG1.RSC.RSC_I2C_WR_BYTE0_OFFSET

        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class RSRC_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSRC_MSK):

        FIELD_DATA = (RSRC_MSK & SEG1.CPIN.RSRC_MSK_DATA) >> SEG1.CPIN.RSRC_MSK_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class RSRC_MSK_P:

    @staticmethod
    def description():
        return ['%7s%6s%6s%14s%14s%5s%4s%4s' % ('RM_EXT', 'RM_WR', 'RM_RD', 'SBUS_LFSR_SPD', 'SBUS_LFSR_ERR', 'MAXR', 'CLR', 'ADR'),'%7s%6s%6s%14s%14s%5s%4s%4s' % ('------', '-----', '-----', '-------------', '-------------', '----', '---', '---')]

    @staticmethod
    def decode(RSRC_MSK_P):

        FIELD_RM_EXT = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_RM_EXT) >> SEG1.CPIN.RSRC_MSK_P_RM_EXT_OFFSET
        FIELD_RM_WR = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_RM_WR) >> SEG1.CPIN.RSRC_MSK_P_RM_WR_OFFSET
        FIELD_RM_RD = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_RM_RD) >> SEG1.CPIN.RSRC_MSK_P_RM_RD_OFFSET
        FIELD_SBUS_LFSR_SPD = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_SBUS_LFSR_SPD) >> SEG1.CPIN.RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET
        FIELD_SBUS_LFSR_ERR = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_SBUS_LFSR_ERR) >> SEG1.CPIN.RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET
        FIELD_MAXR = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_MAXR) >> SEG1.CPIN.RSRC_MSK_P_MAXR_OFFSET
        FIELD_CLR = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_CLR) >> SEG1.CPIN.RSRC_MSK_P_CLR_OFFSET
        FIELD_ADR = (RSRC_MSK_P & SEG1.CPIN.RSRC_MSK_P_ADR) >> SEG1.CPIN.RSRC_MSK_P_ADR_OFFSET

        return ['%7s%6s%6s%14s%14s%5s%4s%4s' % (ltoa(FIELD_RM_EXT)[-1:],ltoa(FIELD_RM_WR)[-1:],ltoa(FIELD_RM_RD)[-1:],ltoa(FIELD_SBUS_LFSR_SPD)[-1:],ltoa(FIELD_SBUS_LFSR_ERR)[-1:],ltoa(FIELD_MAXR)[-3:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class SAMPLE_CNT:

    @staticmethod
    def description():
        return ['%11s%6s' % ('DIG_TR_ERR', 'VAL'),'%11s%6s' % ('----------', '-----')]

    @staticmethod
    def decode(SAMPLE_CNT):

        FIELD_DIG_TR_ERR = (SAMPLE_CNT & SEG1.HCVI.SAMPLE_CNT_DIG_TR_ERR) >> SEG1.HCVI.SAMPLE_CNT_DIG_TR_ERR_OFFSET
        FIELD_VAL = (SAMPLE_CNT & SEG1.HCVI.SAMPLE_CNT_VAL) >> SEG1.HCVI.SAMPLE_CNT_VAL_OFFSET

        return ['%11s%6s' % (ltoa(FIELD_DIG_TR_ERR)[-1:],ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class SBSLV_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(SBSLV_REV):

        FIELD_MAJOR = (SBSLV_REV & SEG1.HCVI.SBSLV_REV_MAJOR) >> SEG1.HCVI.SBSLV_REV_MAJOR_OFFSET
        FIELD_MINOR = (SBSLV_REV & SEG1.HCVI.SBSLV_REV_MINOR) >> SEG1.HCVI.SBSLV_REV_MINOR_OFFSET
        FIELD_REV = (SBSLV_REV & SEG1.HCVI.SBSLV_REV_REV) >> SEG1.HCVI.SBSLV_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class SBUS_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSR):

        FIELD_SEED = (SBUS_LFSR & SEG1.CPIN.SBUS_LFSR_SEED) >> SEG1.CPIN.SBUS_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SBUS_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSRU):

        FIELD_SEED = (SBUS_LFSRU & SEG1.CPIN.SBUS_LFSRU_SEED) >> SEG1.CPIN.SBUS_LFSRU_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SEG0_CTL:

    @staticmethod
    def description():
        return ['%15s%13s%12s%12s%4s' % ('BP_HVAUTHZD_NC', 'HVAUTHZD_OVR', 'IC_HVAUTHZD', 'BP_HVAUTHZD', 'TMO'),'%15s%13s%12s%12s%4s' % ('--------------', '------------', '-----------', '-----------', '---')]

    @staticmethod
    def decode(SEG0_CTL):

        FIELD_BP_HVAUTHZD_NC = (SEG0_CTL & SEG0.CPIN.SEG0_CTL_BP_HVAUTHZD_NC) >> SEG0.CPIN.SEG0_CTL_BP_HVAUTHZD_NC_OFFSET
        FIELD_HVAUTHZD_OVR = (SEG0_CTL & SEG0.CPIN.SEG0_CTL_HVAUTHZD_OVR) >> SEG0.CPIN.SEG0_CTL_HVAUTHZD_OVR_OFFSET
        FIELD_IC_HVAUTHZD = (SEG0_CTL & SEG0.CPIN.SEG0_CTL_IC_HVAUTHZD) >> SEG0.CPIN.SEG0_CTL_IC_HVAUTHZD_OFFSET
        FIELD_BP_HVAUTHZD = (SEG0_CTL & SEG0.CPIN.SEG0_CTL_BP_HVAUTHZD) >> SEG0.CPIN.SEG0_CTL_BP_HVAUTHZD_OFFSET
        FIELD_TMO = (SEG0_CTL & SEG0.CPIN.SEG0_CTL_TMO) >> SEG0.CPIN.SEG0_CTL_TMO_OFFSET

        return ['%15s%13s%12s%12s%4s' % (ltoa(FIELD_BP_HVAUTHZD_NC)[-1:],ltoa(FIELD_HVAUTHZD_OVR)[-1:],ltoa(FIELD_IC_HVAUTHZD)[-1:],ltoa(FIELD_BP_HVAUTHZD)[-1:],ltoa(FIELD_TMO)[-2:])]

################################################################################
#
class SEG0_STATL:

    @staticmethod
    def description():
        return ['%9s%10s%11s%7s%15s%19s' % ('EVC_STAT', 'OPA_STAUS', 'IPP_STATUS', 'WCHDOG', 'TIMEOUT_STATUS', 'MSI_TIMEOUT_STATUS'),'%9s%10s%11s%7s%15s%19s' % ('--------', '---------', '----------', '------', '--------------', '------------------')]

    @staticmethod
    def decode(SEG0_STATL):

        FIELD_EVC_STAT = (SEG0_STATL & SEG0.CPIN.SEG0_STATL_EVC_STAT) >> SEG0.CPIN.SEG0_STATL_EVC_STAT_OFFSET
        FIELD_OPA_STAUS = (SEG0_STATL & SEG0.CPIN.SEG0_STATL_OPA_STAUS) >> SEG0.CPIN.SEG0_STATL_OPA_STAUS_OFFSET
        FIELD_IPP_STATUS = (SEG0_STATL & SEG0.CPIN.SEG0_STATL_IPP_STATUS) >> SEG0.CPIN.SEG0_STATL_IPP_STATUS_OFFSET
        FIELD_WCHDOG = (SEG0_STATL & SEG0.CPIN.SEG0_STATL_WCHDOG) >> SEG0.CPIN.SEG0_STATL_WCHDOG_OFFSET
        FIELD_TIMEOUT_STATUS = (SEG0_STATL & SEG0.CPIN.SEG0_STATL_TIMEOUT_STATUS) >> SEG0.CPIN.SEG0_STATL_TIMEOUT_STATUS_OFFSET
        FIELD_MSI_TIMEOUT_STATUS = (SEG0_STATL & SEG0.CPIN.SEG0_STATL_MSI_TIMEOUT_STATUS) >> SEG0.CPIN.SEG0_STATL_MSI_TIMEOUT_STATUS_OFFSET

        return ['%9s%10s%11s%7s%15s%19s' % (ltoa(FIELD_EVC_STAT)[-2:],ltoa(FIELD_OPA_STAUS)[-2:],ltoa(FIELD_IPP_STATUS)[-2:],ltoa(FIELD_WCHDOG)[-1:],ltoa(FIELD_TIMEOUT_STATUS)[-1:],ltoa(FIELD_MSI_TIMEOUT_STATUS)[-1:])]

################################################################################
#
class SEG0_STATU:

    @staticmethod
    def description():
        return ['%8s%9s' % ('SEG_TAG', 'SQR_STAT'),'%8s%9s' % ('-------', '--------')]

    @staticmethod
    def decode(SEG0_STATU):

        FIELD_SEG_TAG = (SEG0_STATU & SEG0.CPIN.SEG0_STATU_SEG_TAG) >> SEG0.CPIN.SEG0_STATU_SEG_TAG_OFFSET
        FIELD_SQR_STAT = (SEG0_STATU & SEG0.CPIN.SEG0_STATU_SQR_STAT) >> SEG0.CPIN.SEG0_STATU_SQR_STAT_OFFSET

        return ['%8s%9s' % (ltoa(FIELD_SEG_TAG)[-2:],ltoa(FIELD_SQR_STAT)[-2:])]

################################################################################
#
class SEG_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(SEG_DIAG):

        FIELD_B3 = (SEG_DIAG & SEG0.CPIN.SEG_DIAG_B3) >> SEG0.CPIN.SEG_DIAG_B3_OFFSET
        FIELD_B2 = (SEG_DIAG & SEG0.CPIN.SEG_DIAG_B2) >> SEG0.CPIN.SEG_DIAG_B2_OFFSET
        FIELD_B1 = (SEG_DIAG & SEG0.CPIN.SEG_DIAG_B1) >> SEG0.CPIN.SEG_DIAG_B1_OFFSET
        FIELD_N1 = (SEG_DIAG & SEG0.CPIN.SEG_DIAG_N1) >> SEG0.CPIN.SEG_DIAG_N1_OFFSET
        FIELD_N0 = (SEG_DIAG & SEG0.CPIN.SEG_DIAG_N0) >> SEG0.CPIN.SEG_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class SETTLE_CTL:

    @staticmethod
    def description():
        return ['%11s%10s%5s%17s' % ('CAPTURE_EN', 'RANGE_ERR', 'NWPS', 'CAPTURE_COMPLETE'),'%11s%10s%5s%17s' % ('----------', '---------', '----', '----------------')]

    @staticmethod
    def decode(SETTLE_CTL):

        FIELD_CAPTURE_EN = (SETTLE_CTL & SEG1.HCVI.SETTLE_CTL_CAPTURE_EN) >> SEG1.HCVI.SETTLE_CTL_CAPTURE_EN_OFFSET
        FIELD_RANGE_ERR = (SETTLE_CTL & SEG1.HCVI.SETTLE_CTL_RANGE_ERR) >> SEG1.HCVI.SETTLE_CTL_RANGE_ERR_OFFSET
        FIELD_NWPS = (SETTLE_CTL & SEG1.HCVI.SETTLE_CTL_NWPS) >> SEG1.HCVI.SETTLE_CTL_NWPS_OFFSET
        FIELD_CAPTURE_COMPLETE = (SETTLE_CTL & SEG1.HCVI.SETTLE_CTL_CAPTURE_COMPLETE) >> SEG1.HCVI.SETTLE_CTL_CAPTURE_COMPLETE_OFFSET

        return ['%11s%10s%5s%17s' % (ltoa(FIELD_CAPTURE_EN)[-1:],ltoa(FIELD_RANGE_ERR)[-1:],ltoa(FIELD_NWPS)[-3:],ltoa(FIELD_CAPTURE_COMPLETE)[-1:])]

################################################################################
#
class SPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'SFL_SEL', 'MODE', 'GLBL_OE', 'PORT', 'HALF_SPEED', 'SPEED'),'%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('----', '---', '------', '------', '------', '-------', '----', '-------', '----', '----------', '-----')]

    @staticmethod
    def decode(SPI_CSR):

        FIELD_BUSY = (SPI_CSR & SEG1.CPIN.SPI_CSR_BUSY) >> SEG1.CPIN.SPI_CSR_BUSY_OFFSET
        FIELD_SM = (SPI_CSR & SEG1.CPIN.SPI_CSR_SM) >> SEG1.CPIN.SPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (SPI_CSR & SEG1.CPIN.SPI_CSR_RD_PTR) >> SEG1.CPIN.SPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (SPI_CSR & SEG1.CPIN.SPI_CSR_RD_ERR) >> SEG1.CPIN.SPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (SPI_CSR & SEG1.CPIN.SPI_CSR_WR_ERR) >> SEG1.CPIN.SPI_CSR_WR_ERR_OFFSET
        FIELD_SFL_SEL = (SPI_CSR & SEG1.CPIN.SPI_CSR_SFL_SEL) >> SEG1.CPIN.SPI_CSR_SFL_SEL_OFFSET
        FIELD_MODE = (SPI_CSR & SEG1.CPIN.SPI_CSR_MODE) >> SEG1.CPIN.SPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (SPI_CSR & SEG1.CPIN.SPI_CSR_GLBL_OE) >> SEG1.CPIN.SPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (SPI_CSR & SEG1.CPIN.SPI_CSR_PORT) >> SEG1.CPIN.SPI_CSR_PORT_OFFSET
        FIELD_HALF_SPEED = (SPI_CSR & SEG1.CPIN.SPI_CSR_HALF_SPEED) >> SEG1.CPIN.SPI_CSR_HALF_SPEED_OFFSET
        FIELD_SPEED = (SPI_CSR & SEG1.CPIN.SPI_CSR_SPEED) >> SEG1.CPIN.SPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SFL_SEL)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_HALF_SPEED)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class SPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SPI_RD):

        FIELD_DAT = (SPI_RD & SEG1.CPIN.SPI_RD_DAT) >> SEG1.CPIN.SPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class SPI_RD_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SPI_RD_DMA):

        FIELD_DAT = (SPI_RD_DMA & SEG1.CPIN.SPI_RD_DMA_DAT) >> SEG1.CPIN.SPI_RD_DMA_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class SPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(SPI_WR):

        FIELD_RD_RST = (SPI_WR & SEG1.CPIN.SPI_WR_RD_RST) >> SEG1.CPIN.SPI_WR_RD_RST_OFFSET
        FIELD_CS = (SPI_WR & SEG1.CPIN.SPI_WR_CS) >> SEG1.CPIN.SPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (SPI_WR & SEG1.CPIN.SPI_WR_SHFT_CNT) >> SEG1.CPIN.SPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (SPI_WR & SEG1.CPIN.SPI_WR_BYTE2) >> SEG1.CPIN.SPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (SPI_WR & SEG1.CPIN.SPI_WR_BYTE1) >> SEG1.CPIN.SPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (SPI_WR & SEG1.CPIN.SPI_WR_BYTE0) >> SEG1.CPIN.SPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class STATUS:

    @staticmethod
    def description():
        return ['%8s%11s%12s%9s%9s%9s%9s%11s%13s%12s%14s%13s%9s' % ('OVF_UNF', 'DIG_TR_ERR', 'CAPTURE_BSY', 'DDR_INIT', 'BIST_ERR', 'MEAS_ERR', 'ADC_BUSY', 'AWG_TR_ERR', 'AWG_CTL_BUSY', 'CH_CTL_BUSY', 'RAIL_DAC_BUSY', 'CHANMSTR_ERR', 'SYS_BUSY'),'%8s%11s%12s%9s%9s%9s%9s%11s%13s%12s%14s%13s%9s' % ('-------', '----------', '-----------', '--------', '--------', '--------', '--------', '----------', '------------', '-----------', '-------------', '------------', '--------')]

    @staticmethod
    def decode(STATUS):

        FIELD_OVF_UNF = (STATUS & SEG1.HCVI.STATUS_OVF_UNF) >> SEG1.HCVI.STATUS_OVF_UNF_OFFSET
        FIELD_DIG_TR_ERR = (STATUS & SEG1.HCVI.STATUS_DIG_TR_ERR) >> SEG1.HCVI.STATUS_DIG_TR_ERR_OFFSET
        FIELD_CAPTURE_BSY = (STATUS & SEG1.HCVI.STATUS_CAPTURE_BSY) >> SEG1.HCVI.STATUS_CAPTURE_BSY_OFFSET
        FIELD_DDR_INIT = (STATUS & SEG1.HCVI.STATUS_DDR_INIT) >> SEG1.HCVI.STATUS_DDR_INIT_OFFSET
        FIELD_BIST_ERR = (STATUS & SEG1.HCVI.STATUS_BIST_ERR) >> SEG1.HCVI.STATUS_BIST_ERR_OFFSET
        FIELD_MEAS_ERR = (STATUS & SEG1.HCVI.STATUS_MEAS_ERR) >> SEG1.HCVI.STATUS_MEAS_ERR_OFFSET
        FIELD_ADC_BUSY = (STATUS & SEG1.HCVI.STATUS_ADC_BUSY) >> SEG1.HCVI.STATUS_ADC_BUSY_OFFSET
        FIELD_AWG_TR_ERR = (STATUS & SEG1.HCVI.STATUS_AWG_TR_ERR) >> SEG1.HCVI.STATUS_AWG_TR_ERR_OFFSET
        FIELD_AWG_CTL_BUSY = (STATUS & SEG1.HCVI.STATUS_AWG_CTL_BUSY) >> SEG1.HCVI.STATUS_AWG_CTL_BUSY_OFFSET
        FIELD_CH_CTL_BUSY = (STATUS & SEG1.HCVI.STATUS_CH_CTL_BUSY) >> SEG1.HCVI.STATUS_CH_CTL_BUSY_OFFSET
        FIELD_RAIL_DAC_BUSY = (STATUS & SEG1.HCVI.STATUS_RAIL_DAC_BUSY) >> SEG1.HCVI.STATUS_RAIL_DAC_BUSY_OFFSET
        FIELD_CHANMSTR_ERR = (STATUS & SEG1.HCVI.STATUS_CHANMSTR_ERR) >> SEG1.HCVI.STATUS_CHANMSTR_ERR_OFFSET
        FIELD_SYS_BUSY = (STATUS & SEG1.HCVI.STATUS_SYS_BUSY) >> SEG1.HCVI.STATUS_SYS_BUSY_OFFSET

        return ['%8s%11s%12s%9s%9s%9s%9s%11s%13s%12s%14s%13s%9s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_DIG_TR_ERR)[-1:],ltoa(FIELD_CAPTURE_BSY)[-1:],ltoa(FIELD_DDR_INIT)[-1:],ltoa(FIELD_BIST_ERR)[-1:],ltoa(FIELD_MEAS_ERR)[-1:],ltoa(FIELD_ADC_BUSY)[-1:],ltoa(FIELD_AWG_TR_ERR)[-1:],ltoa(FIELD_AWG_CTL_BUSY)[-1:],ltoa(FIELD_CH_CTL_BUSY)[-1:],ltoa(FIELD_RAIL_DAC_BUSY)[-1:],ltoa(FIELD_CHANMSTR_ERR)[-1:],ltoa(FIELD_SYS_BUSY)[-1:])]

################################################################################
#
class STORAGE_LIMIT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(STORAGE_LIMIT):

        FIELD_VAL = (STORAGE_LIMIT & SEG1.RSC.STORAGE_LIMIT_VAL) >> SEG1.RSC.STORAGE_LIMIT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class TAGDELAY:

    @staticmethod
    def description():
        return ['%4s%7s' % ('TAG', 'DLY'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(TAGDELAY):

        FIELD_TAG = (TAGDELAY & SEG0.CPIN.TAGDELAY_TAG) >> SEG0.CPIN.TAGDELAY_TAG_OFFSET
        FIELD_DLY = (TAGDELAY & SEG0.CPIN.TAGDELAY_DLY) >> SEG0.CPIN.TAGDELAY_DLY_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_TAG)[-2:],ltoa(FIELD_DLY)[-6:])]

################################################################################
#
class TM_CMPH:

    @staticmethod
    def description():
        return ['%5s%5s' % ('MVMI', 'VAL'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(TM_CMPH):

        FIELD_MVMI = (TM_CMPH & SEG1.HCVI.TM_CMPH_MVMI) >> SEG1.HCVI.TM_CMPH_MVMI_OFFSET
        FIELD_VAL = (TM_CMPH & SEG1.HCVI.TM_CMPH_VAL) >> SEG1.HCVI.TM_CMPH_VAL_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_MVMI)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TM_CMPL:

    @staticmethod
    def description():
        return ['%5s%5s' % ('MVMI', 'VAL'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(TM_CMPL):

        FIELD_MVMI = (TM_CMPL & SEG1.HCVI.TM_CMPL_MVMI) >> SEG1.HCVI.TM_CMPL_MVMI_OFFSET
        FIELD_VAL = (TM_CMPL & SEG1.HCVI.TM_CMPL_VAL) >> SEG1.HCVI.TM_CMPL_VAL_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_MVMI)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TS_CSR:

    @staticmethod
    def description():
        return ['%10s%10s%12s%13s' % ('DUT_ALERT', 'PWR_ALERT', 'INLET_ALERT', 'OUTLET_ALERT'),'%10s%10s%12s%13s' % ('---------', '---------', '-----------', '------------')]

    @staticmethod
    def decode(TS_CSR):

        FIELD_DUT_ALERT = (TS_CSR & SEG1.HCVI.TS_CSR_DUT_ALERT) >> SEG1.HCVI.TS_CSR_DUT_ALERT_OFFSET
        FIELD_PWR_ALERT = (TS_CSR & SEG1.HCVI.TS_CSR_PWR_ALERT) >> SEG1.HCVI.TS_CSR_PWR_ALERT_OFFSET
        FIELD_INLET_ALERT = (TS_CSR & SEG1.HCVI.TS_CSR_INLET_ALERT) >> SEG1.HCVI.TS_CSR_INLET_ALERT_OFFSET
        FIELD_OUTLET_ALERT = (TS_CSR & SEG1.HCVI.TS_CSR_OUTLET_ALERT) >> SEG1.HCVI.TS_CSR_OUTLET_ALERT_OFFSET

        return ['%10s%10s%12s%13s' % (ltoa(FIELD_DUT_ALERT)[-1:],ltoa(FIELD_PWR_ALERT)[-1:],ltoa(FIELD_INLET_ALERT)[-1:],ltoa(FIELD_OUTLET_ALERT)[-1:])]

################################################################################
#
class VI_ADC_DATA:

    @staticmethod
    def description():
        return ['%6s%6s' % ('VDATA', 'IDATA'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(VI_ADC_DATA):

        FIELD_VDATA = (VI_ADC_DATA & SEG1.HCVI.VI_ADC_DATA_VDATA) >> SEG1.HCVI.VI_ADC_DATA_VDATA_OFFSET
        FIELD_IDATA = (VI_ADC_DATA & SEG1.HCVI.VI_ADC_DATA_IDATA) >> SEG1.HCVI.VI_ADC_DATA_IDATA_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_VDATA)[-4:],ltoa(FIELD_IDATA)[-4:])]

################################################################################
#
class XADC_CSR:

    @staticmethod
    def description():
        return ['%4s' % ('AVG',),'%4s' % ('---',)]

    @staticmethod
    def decode(XADC_CSR):

        FIELD_AVG = (XADC_CSR & SEG1.HCVI.XADC_CSR_AVG) >> SEG1.HCVI.XADC_CSR_AVG_OFFSET

        return ['%4s' % (ltoa(FIELD_AVG)[-1:])]

################################################################################
#
class XADC_READ:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(XADC_READ):

        FIELD_VAL = (XADC_READ & SEG1.HCVI.XADC_READ_VAL) >> SEG1.HCVI.XADC_READ_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class XADC_READ_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(XADC_READ_P):

        FIELD_PTR = (XADC_READ_P & SEG1.HCVI.XADC_READ_P_PTR) >> SEG1.HCVI.XADC_READ_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-2:])]

#################################################################################
registry['decoders']['generic']['ACT_SETTLE']      = ACT_SETTLE.description, ACT_SETTLE.decode
registry['decoders']['generic']['AWG_AMPL']        = AWG_AMPL.description, AWG_AMPL.decode
registry['decoders']['generic']['AWG_CSR']         = AWG_CSR.description, AWG_CSR.decode
registry['decoders']['generic']['AWG_END']         = AWG_END.description, AWG_END.decode
registry['decoders']['generic']['AWG_NUM_LOOPS']   = AWG_NUM_LOOPS.description, AWG_NUM_LOOPS.decode
registry['decoders']['generic']['AWG_NUM_POINTS']  = AWG_NUM_POINTS.description, AWG_NUM_POINTS.decode
registry['decoders']['generic']['AWG_RAMDAT']      = AWG_RAMDAT.description, AWG_RAMDAT.decode
registry['decoders']['generic']['AWG_RAMDAT_P']    = AWG_RAMDAT_P.description, AWG_RAMDAT_P.decode
registry['decoders']['generic']['AWG_START']       = AWG_START.description, AWG_START.decode
registry['decoders']['generic']['AWG_STEP_SZ']     = AWG_STEP_SZ.description, AWG_STEP_SZ.decode
registry['decoders']['generic']['AWG_TRG_TIMER']   = AWG_TRG_TIMER.description, AWG_TRG_TIMER.decode
registry['decoders']['generic']['BAR5_MRR']        = BAR5_MRR.description, BAR5_MRR.decode
registry['decoders']['generic']['BRDCST_EN']       = BRDCST_EN.description, BRDCST_EN.decode
registry['decoders']['generic']['BRDCST_MRR']      = BRDCST_MRR.description, BRDCST_MRR.decode
registry['decoders']['generic']['BRDCST_MRW']      = BRDCST_MRW.description, BRDCST_MRW.decode
registry['decoders']['generic']['BRD_CSR']         = BRD_CSR.description, BRD_CSR.decode
registry['decoders']['generic']['CALBUS']          = CALBUS.description, CALBUS.decode
registry['decoders']['generic']['CHAN_RW_STAT']    = CHAN_RW_STAT.description, CHAN_RW_STAT.decode
registry['decoders']['generic']['CH_CDAC']         = CH_CDAC.description, CH_CDAC.decode
registry['decoders']['generic']['CH_CSR']          = CH_CSR.description, CH_CSR.decode
registry['decoders']['generic']['CH_CSR1']         = CH_CSR1.description, CH_CSR1.decode
registry['decoders']['generic']['CH_CSR2']         = CH_CSR2.description, CH_CSR2.decode
registry['decoders']['generic']['CH_FDAC']         = CH_FDAC.description, CH_FDAC.decode
registry['decoders']['generic']['CH_FDAC_IMM']     = CH_FDAC_IMM.description, CH_FDAC_IMM.decode
registry['decoders']['generic']['CH_FMODE']        = CH_FMODE.description, CH_FMODE.decode
registry['decoders']['generic']['CH_GATE_OFF']     = CH_GATE_OFF.description, CH_GATE_OFF.decode
registry['decoders']['generic']['CH_GDAC']         = CH_GDAC.description, CH_GDAC.decode
registry['decoders']['generic']['CH_MDLY']         = CH_MDLY.description, CH_MDLY.decode
registry['decoders']['generic']['CH_MISC']         = CH_MISC.description, CH_MISC.decode
registry['decoders']['generic']['CH_MMODE']        = CH_MMODE.description, CH_MMODE.decode
registry['decoders']['generic']['CH_MONITOR']      = CH_MONITOR.description, CH_MONITOR.decode
registry['decoders']['generic']['CH_MSMPL']        = CH_MSMPL.description, CH_MSMPL.decode
registry['decoders']['generic']['CH_MSMPL_CNT']    = CH_MSMPL_CNT.description, CH_MSMPL_CNT.decode
registry['decoders']['generic']['CH_REV']          = CH_REV.description, CH_REV.decode
registry['decoders']['generic']['CH_TDAC_DATA']    = CH_TDAC_DATA.description, CH_TDAC_DATA.decode
registry['decoders']['generic']['CH_THR_CTRL']     = CH_THR_CTRL.description, CH_THR_CTRL.decode
registry['decoders']['generic']['CKR_RST']         = CKR_RST.description, CKR_RST.decode
registry['decoders']['generic']['COEFF_CAL']       = COEFF_CAL.description, COEFF_CAL.decode
registry['decoders']['generic']['COEFF_CAL_P']     = COEFF_CAL_P.description, COEFF_CAL_P.decode
registry['decoders']['generic']['DBG_ANY_REG']     = DBG_ANY_REG.description, DBG_ANY_REG.decode
registry['decoders']['generic']['DBG_AWG_OUTPUT']  = DBG_AWG_OUTPUT.description, DBG_AWG_OUTPUT.decode
registry['decoders']['generic']['DBG_AWG_STATE']   = DBG_AWG_STATE.description, DBG_AWG_STATE.decode
registry['decoders']['generic']['DBG_CAL_HFLF']    = DBG_CAL_HFLF.description, DBG_CAL_HFLF.decode
registry['decoders']['generic']['DBG_CAL_HSLS']    = DBG_CAL_HSLS.description, DBG_CAL_HSLS.decode
registry['decoders']['generic']['DBG_CH_FIFO']     = DBG_CH_FIFO.description, DBG_CH_FIFO.decode
registry['decoders']['generic']['DBG_CH_TEST_REG'] = DBG_CH_TEST_REG.description, DBG_CH_TEST_REG.decode
registry['decoders']['generic']['DBG_ICL_MAX_SNK'] = DBG_ICL_MAX_SNK.description, DBG_ICL_MAX_SNK.decode
registry['decoders']['generic']['DBG_ICL_MAX_SRC'] = DBG_ICL_MAX_SRC.description, DBG_ICL_MAX_SRC.decode
registry['decoders']['generic']['DBG_INFO_CHK']    = DBG_INFO_CHK.description, DBG_INFO_CHK.decode
registry['decoders']['generic']['DBG_IO_HFLF']     = DBG_IO_HFLF.description, DBG_IO_HFLF.decode
registry['decoders']['generic']['DBG_IO_HSLS']     = DBG_IO_HSLS.description, DBG_IO_HSLS.decode
registry['decoders']['generic']['DBG_RAMDAT']      = DBG_RAMDAT.description, DBG_RAMDAT.decode
registry['decoders']['generic']['DBG_RAMDAT_P']    = DBG_RAMDAT_P.description, DBG_RAMDAT_P.decode
registry['decoders']['generic']['DBG_RLY_TEST']    = DBG_RLY_TEST.description, DBG_RLY_TEST.decode
registry['decoders']['generic']['DBG_SETTLE']      = DBG_SETTLE.description, DBG_SETTLE.decode
registry['decoders']['generic']['DBG_SETTLE_PREV'] = DBG_SETTLE_PREV.description, DBG_SETTLE_PREV.decode
registry['decoders']['generic']['DBG_TEST_REG']    = DBG_TEST_REG.description, DBG_TEST_REG.decode
registry['decoders']['generic']['DCSYNC_CLK']      = DCSYNC_CLK.description, DCSYNC_CLK.decode
registry['decoders']['generic']['DCSYNC_CLK2']     = DCSYNC_CLK2.description, DCSYNC_CLK2.decode
registry['decoders']['generic']['DDRDAT']          = DDRDAT.description, DDRDAT.decode
registry['decoders']['generic']['DDRDAT_P']        = DDRDAT_P.description, DDRDAT_P.decode
registry['decoders']['generic']['DDR_BIST_CSR']    = DDR_BIST_CSR.description, DDR_BIST_CSR.decode
registry['decoders']['generic']['DDR_BIST_DPTH']   = DDR_BIST_DPTH.description, DDR_BIST_DPTH.decode
registry['decoders']['generic']['DDR_BIST_EADR']   = DDR_BIST_EADR.description, DDR_BIST_EADR.decode
registry['decoders']['generic']['DDR_BIST_EDAT']   = DDR_BIST_EDAT.description, DDR_BIST_EDAT.decode
registry['decoders']['generic']['DDR_CH_OFFSET']   = DDR_CH_OFFSET.description, DDR_CH_OFFSET.decode
registry['decoders']['generic']['DDR_CH_P']        = DDR_CH_P.description, DDR_CH_P.decode
registry['decoders']['generic']['DEBUG_RD_FRAME']  = DEBUG_RD_FRAME.description, DEBUG_RD_FRAME.decode
registry['decoders']['generic']['DEBUG_WR_FRAME']  = DEBUG_WR_FRAME.description, DEBUG_WR_FRAME.decode
registry['decoders']['generic']['DIG_AVG']         = DIG_AVG.description, DIG_AVG.decode
registry['decoders']['generic']['DIG_CSR']         = DIG_CSR.description, DIG_CSR.decode
registry['decoders']['generic']['DIG_ID']          = DIG_ID.description, DIG_ID.decode
registry['decoders']['generic']['DIG_MI_DATA']     = DIG_MI_DATA.description, DIG_MI_DATA.decode
registry['decoders']['generic']['DIG_MV_DATA']     = DIG_MV_DATA.description, DIG_MV_DATA.decode
registry['decoders']['generic']['DIG_START']       = DIG_START.description, DIG_START.decode
registry['decoders']['generic']['DIG_STEP']        = DIG_STEP.description, DIG_STEP.decode
registry['decoders']['generic']['EVRDBG']          = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']          = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['FIFO_RD_DATA']    = FIFO_RD_DATA.description, FIFO_RD_DATA.decode
registry['decoders']['generic']['FIFO_SMPL_CNT']   = FIFO_SMPL_CNT.description, FIFO_SMPL_CNT.decode
registry['decoders']['generic']['FIFO_STAT']       = FIFO_STAT.description, FIFO_STAT.decode
registry['decoders']['generic']['FIFO_WR_DATA']    = FIFO_WR_DATA.description, FIFO_WR_DATA.decode
registry['decoders']['generic']['FPGA_DIAG']       = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']        = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['GATE_ON']         = GATE_ON.description, GATE_ON.decode
registry['decoders']['generic']['GATE_TIME']       = GATE_TIME.description, GATE_TIME.decode
registry['decoders']['generic']['GPIO']            = GPIO.description, GPIO.decode
registry['decoders']['generic']['I2C_CSR']         = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']          = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']          = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['ILA_CSR']         = ILA_CSR.description, ILA_CSR.decode
registry['decoders']['generic']['ILA_DAT']         = ILA_DAT.description, ILA_DAT.decode
registry['decoders']['generic']['ILA_DAT_P']       = ILA_DAT_P.description, ILA_DAT_P.decode
registry['decoders']['generic']['ILA_TRG_HO']      = ILA_TRG_HO.description, ILA_TRG_HO.decode
registry['decoders']['generic']['ILA_TRG_LOC']     = ILA_TRG_LOC.description, ILA_TRG_LOC.decode
registry['decoders']['generic']['ILA_TRG_MSK']     = ILA_TRG_MSK.description, ILA_TRG_MSK.decode
registry['decoders']['generic']['ILA_TRG_VAL']     = ILA_TRG_VAL.description, ILA_TRG_VAL.decode
registry['decoders']['generic']['ITRG_CSR']        = ITRG_CSR.description, ITRG_CSR.decode
registry['decoders']['generic']['ITRG_CSR_P']      = ITRG_CSR_P.description, ITRG_CSR_P.decode
registry['decoders']['generic']['ITR_CTL']         = ITR_CTL.description, ITR_CTL.decode
registry['decoders']['generic']['MEAS_ACCU']       = MEAS_ACCU.description, MEAS_ACCU.decode
registry['decoders']['generic']['MEAS_ACCU_P']     = MEAS_ACCU_P.description, MEAS_ACCU_P.decode
registry['decoders']['generic']['MEAS_GATE']       = MEAS_GATE.description, MEAS_GATE.decode
registry['decoders']['generic']['MEAS_STAT']       = MEAS_STAT.description, MEAS_STAT.decode
registry['decoders']['generic']['MIR_CPUL']        = MIR_CPUL.description, MIR_CPUL.decode
registry['decoders']['generic']['MIR_CPUU']        = MIR_CPUU.description, MIR_CPUU.decode
registry['decoders']['generic']['MSMPL_REQ']       = MSMPL_REQ.description, MSMPL_REQ.decode
registry['decoders']['generic']['RAIL_MISC']       = RAIL_MISC.description, RAIL_MISC.decode
registry['decoders']['generic']['RDAC_DATA']       = RDAC_DATA.description, RDAC_DATA.decode
registry['decoders']['generic']['RDSIZE']          = RDSIZE.description, RDSIZE.decode
registry['decoders']['generic']['RLY']             = RLY.description, RLY.decode
registry['decoders']['generic']['RLY_CSR']         = RLY_CSR.description, RLY_CSR.decode
registry['decoders']['generic']['RLY_I_SHARE']     = RLY_I_SHARE.description, RLY_I_SHARE.decode
registry['decoders']['generic']['RLY_I_SHARE_ERR'] = RLY_I_SHARE_ERR.description, RLY_I_SHARE_ERR.decode
registry['decoders']['generic']['RLY_LFC_DELAY']   = RLY_LFC_DELAY.description, RLY_LFC_DELAY.decode
registry['decoders']['generic']['RLY_LFC_DLY']     = RLY_LFC_DLY.description, RLY_LFC_DLY.decode
registry['decoders']['generic']['RSC_CPI_FIFO']    = RSC_CPI_FIFO.description, RSC_CPI_FIFO.decode
registry['decoders']['generic']['RSC_CSR']         = RSC_CSR.description, RSC_CSR.decode
registry['decoders']['generic']['RSC_FRAMDAT']     = RSC_FRAMDAT.description, RSC_FRAMDAT.decode
registry['decoders']['generic']['RSC_FRAMDAT_P']   = RSC_FRAMDAT_P.description, RSC_FRAMDAT_P.decode
registry['decoders']['generic']['RSC_I2C_CSR']     = RSC_I2C_CSR.description, RSC_I2C_CSR.decode
registry['decoders']['generic']['RSC_I2C_RD']      = RSC_I2C_RD.description, RSC_I2C_RD.decode
registry['decoders']['generic']['RSC_I2C_WR']      = RSC_I2C_WR.description, RSC_I2C_WR.decode
registry['decoders']['generic']['RSRC_MSK']        = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']      = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['SAMPLE_CNT']      = SAMPLE_CNT.description, SAMPLE_CNT.decode
registry['decoders']['generic']['SBSLV_REV']       = SBSLV_REV.description, SBSLV_REV.decode
registry['decoders']['generic']['SBUS_LFSR']       = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']      = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SEG0_CTL']        = SEG0_CTL.description, SEG0_CTL.decode
registry['decoders']['generic']['SEG0_STATL']      = SEG0_STATL.description, SEG0_STATL.decode
registry['decoders']['generic']['SEG0_STATU']      = SEG0_STATU.description, SEG0_STATU.decode
registry['decoders']['generic']['SEG_DIAG']        = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SETTLE_CTL']      = SETTLE_CTL.description, SETTLE_CTL.decode
registry['decoders']['generic']['SPI_CSR']         = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']          = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']      = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']          = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['STATUS']          = STATUS.description, STATUS.decode
registry['decoders']['generic']['STORAGE_LIMIT']   = STORAGE_LIMIT.description, STORAGE_LIMIT.decode
registry['decoders']['generic']['TAGDELAY']        = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TM_CMPH']         = TM_CMPH.description, TM_CMPH.decode
registry['decoders']['generic']['TM_CMPL']         = TM_CMPL.description, TM_CMPL.decode
registry['decoders']['generic']['TS_CSR']          = TS_CSR.description, TS_CSR.decode
registry['decoders']['generic']['VI_ADC_DATA']     = VI_ADC_DATA.description, VI_ADC_DATA.decode
registry['decoders']['generic']['XADC_CSR']        = XADC_CSR.description, XADC_CSR.decode
registry['decoders']['generic']['XADC_READ']       = XADC_READ.description, XADC_READ.decode
registry['decoders']['generic']['XADC_READ_P']     = XADC_READ_P.description, XADC_READ_P.decode
