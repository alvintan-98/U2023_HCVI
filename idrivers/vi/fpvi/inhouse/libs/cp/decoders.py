#!/usr/bin/python3
# Wed Apr 10 16:03:19 2024
# This file is generated from ./tools/mkdecoders.py - run the following command to update this file:
# "python ./tools/mkdecoders.py > decoders.py"
# ** DO NOT MODIFY THIS FILE **
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class AWG_AMPL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_AMPL):

        FIELD_VAL = (AWG_AMPL & SEG1.FPVI.AWG_AMPL_VAL) >> SEG1.FPVI.AWG_AMPL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_CSR:

    @staticmethod
    def description():
        return ['%7s%5s%13s%4s%5s%7s%4s%4s' % ('TR_ERR', 'BUSY', 'NUM_LOOPS_EN', 'TR', 'TYPE', 'TR_SRC', 'ARM', 'RUN'),'%7s%5s%13s%4s%5s%7s%4s%4s' % ('------', '----', '------------', '---', '----', '------', '---', '---')]

    @staticmethod
    def decode(AWG_CSR):

        FIELD_TR_ERR = (AWG_CSR & SEG1.FPVI.AWG_CSR_TR_ERR) >> SEG1.FPVI.AWG_CSR_TR_ERR_OFFSET
        FIELD_BUSY = (AWG_CSR & SEG1.FPVI.AWG_CSR_BUSY) >> SEG1.FPVI.AWG_CSR_BUSY_OFFSET
        FIELD_NUM_LOOPS_EN = (AWG_CSR & SEG1.FPVI.AWG_CSR_NUM_LOOPS_EN) >> SEG1.FPVI.AWG_CSR_NUM_LOOPS_EN_OFFSET
        FIELD_TR = (AWG_CSR & SEG1.FPVI.AWG_CSR_TR) >> SEG1.FPVI.AWG_CSR_TR_OFFSET
        FIELD_TYPE = (AWG_CSR & SEG1.FPVI.AWG_CSR_TYPE) >> SEG1.FPVI.AWG_CSR_TYPE_OFFSET
        FIELD_TR_SRC = (AWG_CSR & SEG1.FPVI.AWG_CSR_TR_SRC) >> SEG1.FPVI.AWG_CSR_TR_SRC_OFFSET
        FIELD_ARM = (AWG_CSR & SEG1.FPVI.AWG_CSR_ARM) >> SEG1.FPVI.AWG_CSR_ARM_OFFSET
        FIELD_RUN = (AWG_CSR & SEG1.FPVI.AWG_CSR_RUN) >> SEG1.FPVI.AWG_CSR_RUN_OFFSET

        return ['%7s%5s%13s%4s%5s%7s%4s%4s' % (ltoa(FIELD_TR_ERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_NUM_LOOPS_EN)[-1:],ltoa(FIELD_TR)[-1:],ltoa(FIELD_TYPE)[-1:],ltoa(FIELD_TR_SRC)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_RUN)[-1:])]

################################################################################
#
class AWG_END:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_END):

        FIELD_VAL = (AWG_END & SEG1.FPVI.AWG_END_VAL) >> SEG1.FPVI.AWG_END_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_NUM_LOOPS:

    @staticmethod
    def description():
        return ['%6s' % ('LOOPS',),'%6s' % ('-----',)]

    @staticmethod
    def decode(AWG_NUM_LOOPS):

        FIELD_LOOPS = (AWG_NUM_LOOPS & SEG1.FPVI.AWG_NUM_LOOPS_LOOPS) >> SEG1.FPVI.AWG_NUM_LOOPS_LOOPS_OFFSET

        return ['%6s' % (ltoa(FIELD_LOOPS)[-5:])]

################################################################################
#
class AWG_NUM_POINTS:

    @staticmethod
    def description():
        return ['%7s' % ('POINTS',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_NUM_POINTS):

        FIELD_POINTS = (AWG_NUM_POINTS & SEG1.FPVI.AWG_NUM_POINTS_POINTS) >> SEG1.FPVI.AWG_NUM_POINTS_POINTS_OFFSET

        return ['%7s' % (ltoa(FIELD_POINTS)[-5:])]

################################################################################
#
class AWG_RAMDAT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_RAMDAT):

        FIELD_VAL = (AWG_RAMDAT & SEG1.FPVI.AWG_RAMDAT_VAL) >> SEG1.FPVI.AWG_RAMDAT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_RAMDAT_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_RAMDAT_P):

        FIELD_ADR = (AWG_RAMDAT_P & SEG1.FPVI.AWG_RAMDAT_P_ADR) >> SEG1.FPVI.AWG_RAMDAT_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class AWG_START:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AWG_START):

        FIELD_VAL = (AWG_START & SEG1.FPVI.AWG_START_VAL) >> SEG1.FPVI.AWG_START_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_STEP_SZ:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(AWG_STEP_SZ):

        FIELD_VAL = (AWG_STEP_SZ & SEG1.FPVI.AWG_STEP_SZ_VAL) >> SEG1.FPVI.AWG_STEP_SZ_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class AWG_TRG_TIMER:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_TRG_TIMER):

        FIELD_VAL = (AWG_TRG_TIMER & SEG1.FPVI.AWG_TRG_TIMER_VAL) >> SEG1.FPVI.AWG_TRG_TIMER_VAL_OFFSET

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
        return ['%15s%4s%13s%6s%15s%11s%10s%12s%11s%13s%4s%7s' % ('LIKE_PWRUP_RST', 'IE', 'CPLD_IF_BUSY', 'CH_TO', 'LB_PRESENT_ERR', 'LB_PRESENT', 'CABLE_ERR', 'CABLE_CHECK', 'PS_FAN_ERR', 'PS_FAN_CHECK', 'TO', 'SW_RST'),'%15s%4s%13s%6s%15s%11s%10s%12s%11s%13s%4s%7s' % ('--------------', '---', '------------', '-----', '--------------', '----------', '---------', '-----------', '----------', '------------', '---', '------')]

    @staticmethod
    def decode(BRD_CSR):

        FIELD_LIKE_PWRUP_RST = (BRD_CSR & SEG1.FPVI.BRD_CSR_LIKE_PWRUP_RST) >> SEG1.FPVI.BRD_CSR_LIKE_PWRUP_RST_OFFSET
        FIELD_IE = (BRD_CSR & SEG1.FPVI.BRD_CSR_IE) >> SEG1.FPVI.BRD_CSR_IE_OFFSET
        FIELD_CPLD_IF_BUSY = (BRD_CSR & SEG1.FPVI.BRD_CSR_CPLD_IF_BUSY) >> SEG1.FPVI.BRD_CSR_CPLD_IF_BUSY_OFFSET
        FIELD_CH_TO = (BRD_CSR & SEG1.FPVI.BRD_CSR_CH_TO) >> SEG1.FPVI.BRD_CSR_CH_TO_OFFSET
        FIELD_LB_PRESENT_ERR = (BRD_CSR & SEG1.FPVI.BRD_CSR_LB_PRESENT_ERR) >> SEG1.FPVI.BRD_CSR_LB_PRESENT_ERR_OFFSET
        FIELD_LB_PRESENT = (BRD_CSR & SEG1.FPVI.BRD_CSR_LB_PRESENT) >> SEG1.FPVI.BRD_CSR_LB_PRESENT_OFFSET
        FIELD_CABLE_ERR = (BRD_CSR & SEG1.FPVI.BRD_CSR_CABLE_ERR) >> SEG1.FPVI.BRD_CSR_CABLE_ERR_OFFSET
        FIELD_CABLE_CHECK = (BRD_CSR & SEG1.FPVI.BRD_CSR_CABLE_CHECK) >> SEG1.FPVI.BRD_CSR_CABLE_CHECK_OFFSET
        FIELD_PS_FAN_ERR = (BRD_CSR & SEG1.FPVI.BRD_CSR_PS_FAN_ERR) >> SEG1.FPVI.BRD_CSR_PS_FAN_ERR_OFFSET
        FIELD_PS_FAN_CHECK = (BRD_CSR & SEG1.FPVI.BRD_CSR_PS_FAN_CHECK) >> SEG1.FPVI.BRD_CSR_PS_FAN_CHECK_OFFSET
        FIELD_TO = (BRD_CSR & SEG1.FPVI.BRD_CSR_TO) >> SEG1.FPVI.BRD_CSR_TO_OFFSET
        FIELD_SW_RST = (BRD_CSR & SEG1.FPVI.BRD_CSR_SW_RST) >> SEG1.FPVI.BRD_CSR_SW_RST_OFFSET

        return ['%15s%4s%13s%6s%15s%11s%10s%12s%11s%13s%4s%7s' % (ltoa(FIELD_LIKE_PWRUP_RST)[-1:],ltoa(FIELD_IE)[-1:],ltoa(FIELD_CPLD_IF_BUSY)[-2:],ltoa(FIELD_CH_TO)[-2:],ltoa(FIELD_LB_PRESENT_ERR)[-1:],ltoa(FIELD_LB_PRESENT)[-1:],ltoa(FIELD_CABLE_ERR)[-1:],ltoa(FIELD_CABLE_CHECK)[-1:],ltoa(FIELD_PS_FAN_ERR)[-1:],ltoa(FIELD_PS_FAN_CHECK)[-1:],ltoa(FIELD_TO)[-1:],ltoa(FIELD_SW_RST)[-1:])]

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

        FIELD_WRREQ_IN_MEAS = (CHAN_RW_STAT & SEG1.FPVI.CHAN_RW_STAT_WRREQ_IN_MEAS) >> SEG1.FPVI.CHAN_RW_STAT_WRREQ_IN_MEAS_OFFSET
        FIELD_RDREQ_IN_MEAS = (CHAN_RW_STAT & SEG1.FPVI.CHAN_RW_STAT_RDREQ_IN_MEAS) >> SEG1.FPVI.CHAN_RW_STAT_RDREQ_IN_MEAS_OFFSET

        return ['%14s%14s' % (ltoa(FIELD_WRREQ_IN_MEAS)[-2:],ltoa(FIELD_RDREQ_IN_MEAS)[-2:])]

################################################################################
#
class CH_CDAC:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%7s' % ('R1', 'SPD', 'PWR', 'R0', 'C_DATA'),'%4s%4s%4s%4s%7s' % ('---', '---', '---', '---', '------')]

    @staticmethod
    def decode(CH_CDAC):

        FIELD_R1 = (CH_CDAC & SEG1.FPVI.CH_CDAC_R1) >> SEG1.FPVI.CH_CDAC_R1_OFFSET
        FIELD_SPD = (CH_CDAC & SEG1.FPVI.CH_CDAC_SPD) >> SEG1.FPVI.CH_CDAC_SPD_OFFSET
        FIELD_PWR = (CH_CDAC & SEG1.FPVI.CH_CDAC_PWR) >> SEG1.FPVI.CH_CDAC_PWR_OFFSET
        FIELD_R0 = (CH_CDAC & SEG1.FPVI.CH_CDAC_R0) >> SEG1.FPVI.CH_CDAC_R0_OFFSET
        FIELD_C_DATA = (CH_CDAC & SEG1.FPVI.CH_CDAC_C_DATA) >> SEG1.FPVI.CH_CDAC_C_DATA_OFFSET

        return ['%4s%4s%4s%4s%7s' % (ltoa(FIELD_R1)[-1:],ltoa(FIELD_SPD)[-1:],ltoa(FIELD_PWR)[-1:],ltoa(FIELD_R0)[-1:],ltoa(FIELD_C_DATA)[-3:])]

################################################################################
#
class CH_CSR:

    @staticmethod
    def description():
        return ['%9s%9s%4s' % ('LOAD_DAC', 'FIFO_RST', 'RST'),'%9s%9s%4s' % ('--------', '--------', '---')]

    @staticmethod
    def decode(CH_CSR):

        FIELD_LOAD_DAC = (CH_CSR & SEG1.FPVI.CH_CSR_LOAD_DAC) >> SEG1.FPVI.CH_CSR_LOAD_DAC_OFFSET
        FIELD_FIFO_RST = (CH_CSR & SEG1.FPVI.CH_CSR_FIFO_RST) >> SEG1.FPVI.CH_CSR_FIFO_RST_OFFSET
        FIELD_RST = (CH_CSR & SEG1.FPVI.CH_CSR_RST) >> SEG1.FPVI.CH_CSR_RST_OFFSET

        return ['%9s%9s%4s' % (ltoa(FIELD_LOAD_DAC)[-1:],ltoa(FIELD_FIFO_RST)[-1:],ltoa(FIELD_RST)[-1:])]

################################################################################
#
class CH_CSR1:

    @staticmethod
    def description():
        return ['%8s%10s%9s%4s%8s%8s%9s%10s%7s' % ('SM_BUSY', 'SAMPLE_ST', 'MEAS_ERR', 'CLT', 'GATE_ST', 'WDOG_SM', 'WDOG_ERR', 'CLAMP_ERR', 'CH_RST'),'%8s%10s%9s%4s%8s%8s%9s%10s%7s' % ('-------', '---------', '--------', '---', '-------', '-------', '--------', '---------', '------')]

    @staticmethod
    def decode(CH_CSR1):

        FIELD_SM_BUSY = (CH_CSR1 & SEG1.FPVI.CH_CSR1_SM_BUSY) >> SEG1.FPVI.CH_CSR1_SM_BUSY_OFFSET
        FIELD_SAMPLE_ST = (CH_CSR1 & SEG1.FPVI.CH_CSR1_SAMPLE_ST) >> SEG1.FPVI.CH_CSR1_SAMPLE_ST_OFFSET
        FIELD_MEAS_ERR = (CH_CSR1 & SEG1.FPVI.CH_CSR1_MEAS_ERR) >> SEG1.FPVI.CH_CSR1_MEAS_ERR_OFFSET
        FIELD_CLT = (CH_CSR1 & SEG1.FPVI.CH_CSR1_CLT) >> SEG1.FPVI.CH_CSR1_CLT_OFFSET
        FIELD_GATE_ST = (CH_CSR1 & SEG1.FPVI.CH_CSR1_GATE_ST) >> SEG1.FPVI.CH_CSR1_GATE_ST_OFFSET
        FIELD_WDOG_SM = (CH_CSR1 & SEG1.FPVI.CH_CSR1_WDOG_SM) >> SEG1.FPVI.CH_CSR1_WDOG_SM_OFFSET
        FIELD_WDOG_ERR = (CH_CSR1 & SEG1.FPVI.CH_CSR1_WDOG_ERR) >> SEG1.FPVI.CH_CSR1_WDOG_ERR_OFFSET
        FIELD_CLAMP_ERR = (CH_CSR1 & SEG1.FPVI.CH_CSR1_CLAMP_ERR) >> SEG1.FPVI.CH_CSR1_CLAMP_ERR_OFFSET
        FIELD_CH_RST = (CH_CSR1 & SEG1.FPVI.CH_CSR1_CH_RST) >> SEG1.FPVI.CH_CSR1_CH_RST_OFFSET

        return ['%8s%10s%9s%4s%8s%8s%9s%10s%7s' % (ltoa(FIELD_SM_BUSY)[-1:],ltoa(FIELD_SAMPLE_ST)[-1:],ltoa(FIELD_MEAS_ERR)[-1:],ltoa(FIELD_CLT)[-1:],ltoa(FIELD_GATE_ST)[-1:],ltoa(FIELD_WDOG_SM)[-1:],ltoa(FIELD_WDOG_ERR)[-1:],ltoa(FIELD_CLAMP_ERR)[-1:],ltoa(FIELD_CH_RST)[-1:])]

################################################################################
#
class CH_CSR2:

    @staticmethod
    def description():
        return ['%4s%11s%8s%4s%6s%11s%7s' % ('DM', 'PULSE_MODE', 'DRIVE_L', 'OM', 'R1_R0', 'MOD_IN_RLY', 'HS_RLY'),'%4s%11s%8s%4s%6s%11s%7s' % ('---', '----------', '-------', '---', '-----', '----------', '------')]

    @staticmethod
    def decode(CH_CSR2):

        FIELD_DM = (CH_CSR2 & SEG1.FPVI.CH_CSR2_DM) >> SEG1.FPVI.CH_CSR2_DM_OFFSET
        FIELD_PULSE_MODE = (CH_CSR2 & SEG1.FPVI.CH_CSR2_PULSE_MODE) >> SEG1.FPVI.CH_CSR2_PULSE_MODE_OFFSET
        FIELD_DRIVE_L = (CH_CSR2 & SEG1.FPVI.CH_CSR2_DRIVE_L) >> SEG1.FPVI.CH_CSR2_DRIVE_L_OFFSET
        FIELD_OM = (CH_CSR2 & SEG1.FPVI.CH_CSR2_OM) >> SEG1.FPVI.CH_CSR2_OM_OFFSET
        FIELD_R1_R0 = (CH_CSR2 & SEG1.FPVI.CH_CSR2_R1_R0) >> SEG1.FPVI.CH_CSR2_R1_R0_OFFSET
        FIELD_MOD_IN_RLY = (CH_CSR2 & SEG1.FPVI.CH_CSR2_MOD_IN_RLY) >> SEG1.FPVI.CH_CSR2_MOD_IN_RLY_OFFSET
        FIELD_HS_RLY = (CH_CSR2 & SEG1.FPVI.CH_CSR2_HS_RLY) >> SEG1.FPVI.CH_CSR2_HS_RLY_OFFSET

        return ['%4s%11s%8s%4s%6s%11s%7s' % (ltoa(FIELD_DM)[-1:],ltoa(FIELD_PULSE_MODE)[-1:],ltoa(FIELD_DRIVE_L)[-1:],ltoa(FIELD_OM)[-1:],ltoa(FIELD_R1_R0)[-1:],ltoa(FIELD_MOD_IN_RLY)[-1:],ltoa(FIELD_HS_RLY)[-1:])]

################################################################################
#
class CH_FDAC:

    @staticmethod
    def description():
        return ['%7s' % ('F_DATA',),'%7s' % ('------',)]

    @staticmethod
    def decode(CH_FDAC):

        FIELD_F_DATA = (CH_FDAC & SEG1.FPVI.CH_FDAC_F_DATA) >> SEG1.FPVI.CH_FDAC_F_DATA_OFFSET

        return ['%7s' % (ltoa(FIELD_F_DATA)[-4:])]

################################################################################
#
class CH_FMODE:

    @staticmethod
    def description():
        return ['%4s%4s%4s%8s%7s%8s' % ('LD', 'ST', 'AC', 'I_RANGE', 'BW_MUX', 'F_RANGE'),'%4s%4s%4s%8s%7s%8s' % ('---', '---', '---', '-------', '------', '-------')]

    @staticmethod
    def decode(CH_FMODE):

        FIELD_LD = (CH_FMODE & SEG1.FPVI.CH_FMODE_LD) >> SEG1.FPVI.CH_FMODE_LD_OFFSET
        FIELD_ST = (CH_FMODE & SEG1.FPVI.CH_FMODE_ST) >> SEG1.FPVI.CH_FMODE_ST_OFFSET
        FIELD_AC = (CH_FMODE & SEG1.FPVI.CH_FMODE_AC) >> SEG1.FPVI.CH_FMODE_AC_OFFSET
        FIELD_I_RANGE = (CH_FMODE & SEG1.FPVI.CH_FMODE_I_RANGE) >> SEG1.FPVI.CH_FMODE_I_RANGE_OFFSET
        FIELD_BW_MUX = (CH_FMODE & SEG1.FPVI.CH_FMODE_BW_MUX) >> SEG1.FPVI.CH_FMODE_BW_MUX_OFFSET
        FIELD_F_RANGE = (CH_FMODE & SEG1.FPVI.CH_FMODE_F_RANGE) >> SEG1.FPVI.CH_FMODE_F_RANGE_OFFSET

        return ['%4s%4s%4s%8s%7s%8s' % (ltoa(FIELD_LD)[-1:],ltoa(FIELD_ST)[-1:],ltoa(FIELD_AC)[-1:],ltoa(FIELD_I_RANGE)[-1:],ltoa(FIELD_BW_MUX)[-1:],ltoa(FIELD_F_RANGE)[-1:])]

################################################################################
#
class CH_GATE_OFF:

    @staticmethod
    def description():
        return ['%11s%9s%14s%4s%4s' % ('G_OFF_MODE', 'G_OFF_IR', 'MEAS_TYPE_SEL', 'SP', 'IS'),'%11s%9s%14s%4s%4s' % ('----------', '--------', '-------------', '---', '---')]

    @staticmethod
    def decode(CH_GATE_OFF):

        FIELD_G_OFF_MODE = (CH_GATE_OFF & SEG1.FPVI.CH_GATE_OFF_G_OFF_MODE) >> SEG1.FPVI.CH_GATE_OFF_G_OFF_MODE_OFFSET
        FIELD_G_OFF_IR = (CH_GATE_OFF & SEG1.FPVI.CH_GATE_OFF_G_OFF_IR) >> SEG1.FPVI.CH_GATE_OFF_G_OFF_IR_OFFSET
        FIELD_MEAS_TYPE_SEL = (CH_GATE_OFF & SEG1.FPVI.CH_GATE_OFF_MEAS_TYPE_SEL) >> SEG1.FPVI.CH_GATE_OFF_MEAS_TYPE_SEL_OFFSET
        FIELD_SP = (CH_GATE_OFF & SEG1.FPVI.CH_GATE_OFF_SP) >> SEG1.FPVI.CH_GATE_OFF_SP_OFFSET
        FIELD_IS = (CH_GATE_OFF & SEG1.FPVI.CH_GATE_OFF_IS) >> SEG1.FPVI.CH_GATE_OFF_IS_OFFSET

        return ['%11s%9s%14s%4s%4s' % (ltoa(FIELD_G_OFF_MODE)[-1:],ltoa(FIELD_G_OFF_IR)[-1:],ltoa(FIELD_MEAS_TYPE_SEL)[-1:],ltoa(FIELD_SP)[-1:],ltoa(FIELD_IS)[-1:])]

################################################################################
#
class CH_GDAC:

    @staticmethod
    def description():
        return ['%7s' % ('G_DATA',),'%7s' % ('------',)]

    @staticmethod
    def decode(CH_GDAC):

        FIELD_G_DATA = (CH_GDAC & SEG1.FPVI.CH_GDAC_G_DATA) >> SEG1.FPVI.CH_GDAC_G_DATA_OFFSET

        return ['%7s' % (ltoa(FIELD_G_DATA)[-4:])]

################################################################################
#
class CH_MDLY:

    @staticmethod
    def description():
        return ['%9s' % ('INTERVAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CH_MDLY):

        FIELD_INTERVAL = (CH_MDLY & SEG1.FPVI.CH_MDLY_INTERVAL) >> SEG1.FPVI.CH_MDLY_INTERVAL_OFFSET

        return ['%9s' % (ltoa(FIELD_INTERVAL)[-4:])]

################################################################################
#
class CH_MISC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH_MISC):

        FIELD_DATA = (CH_MISC & SEG1.FPVI.CH_MISC_DATA) >> SEG1.FPVI.CH_MISC_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class CH_MMODE:

    @staticmethod
    def description():
        return ['%10s%10s%10s%11s' % ('MEAS_MODE', 'MEAS_GAIN', 'MEAS_RAIL', 'FILTER_DIR'),'%10s%10s%10s%11s' % ('---------', '---------', '---------', '----------')]

    @staticmethod
    def decode(CH_MMODE):

        FIELD_MEAS_MODE = (CH_MMODE & SEG1.FPVI.CH_MMODE_MEAS_MODE) >> SEG1.FPVI.CH_MMODE_MEAS_MODE_OFFSET
        FIELD_MEAS_GAIN = (CH_MMODE & SEG1.FPVI.CH_MMODE_MEAS_GAIN) >> SEG1.FPVI.CH_MMODE_MEAS_GAIN_OFFSET
        FIELD_MEAS_RAIL = (CH_MMODE & SEG1.FPVI.CH_MMODE_MEAS_RAIL) >> SEG1.FPVI.CH_MMODE_MEAS_RAIL_OFFSET
        FIELD_FILTER_DIR = (CH_MMODE & SEG1.FPVI.CH_MMODE_FILTER_DIR) >> SEG1.FPVI.CH_MMODE_FILTER_DIR_OFFSET

        return ['%10s%10s%10s%11s' % (ltoa(FIELD_MEAS_MODE)[-1:],ltoa(FIELD_MEAS_GAIN)[-1:],ltoa(FIELD_MEAS_RAIL)[-1:],ltoa(FIELD_FILTER_DIR)[-1:])]

################################################################################
#
class CH_MONITOR:

    @staticmethod
    def description():
        return ['%6s%12s%6s%6s' % ('INDEX', 'I_CLMP_TEST', 'I_MON', 'V_MON'),'%6s%12s%6s%6s' % ('-----', '-----------', '-----', '-----')]

    @staticmethod
    def decode(CH_MONITOR):

        FIELD_INDEX = (CH_MONITOR & SEG1.FPVI.CH_MONITOR_INDEX) >> SEG1.FPVI.CH_MONITOR_INDEX_OFFSET
        FIELD_I_CLMP_TEST = (CH_MONITOR & SEG1.FPVI.CH_MONITOR_I_CLMP_TEST) >> SEG1.FPVI.CH_MONITOR_I_CLMP_TEST_OFFSET
        FIELD_I_MON = (CH_MONITOR & SEG1.FPVI.CH_MONITOR_I_MON) >> SEG1.FPVI.CH_MONITOR_I_MON_OFFSET
        FIELD_V_MON = (CH_MONITOR & SEG1.FPVI.CH_MONITOR_V_MON) >> SEG1.FPVI.CH_MONITOR_V_MON_OFFSET

        return ['%6s%12s%6s%6s' % (ltoa(FIELD_INDEX)[-1:],ltoa(FIELD_I_CLMP_TEST)[-1:],ltoa(FIELD_I_MON)[-2:],ltoa(FIELD_V_MON)[-1:])]

################################################################################
#
class CH_MSMPL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH_MSMPL):

        FIELD_VAL = (CH_MSMPL & SEG1.FPVI.CH_MSMPL_VAL) >> SEG1.FPVI.CH_MSMPL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CH_MSMPL_CNT:

    @staticmethod
    def description():
        return ['%13s' % ('M_SAMPLE_CNT',),'%13s' % ('------------',)]

    @staticmethod
    def decode(CH_MSMPL_CNT):

        FIELD_M_SAMPLE_CNT = (CH_MSMPL_CNT & SEG1.FPVI.CH_MSMPL_CNT_M_SAMPLE_CNT) >> SEG1.FPVI.CH_MSMPL_CNT_M_SAMPLE_CNT_OFFSET

        return ['%13s' % (ltoa(FIELD_M_SAMPLE_CNT)[-4:])]

################################################################################
#
class CH_REV:

    @staticmethod
    def description():
        return ['%5s' % ('REV',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH_REV):

        FIELD_REV = (CH_REV & SEG1.FPVI.CH_REV_REV) >> SEG1.FPVI.CH_REV_REV_OFFSET

        return ['%5s' % (ltoa(FIELD_REV)[-4:])]

################################################################################
#
class CH_TDAC_DATA:

    @staticmethod
    def description():
        return ['%8s' % ('TH_DATA',),'%8s' % ('-------',)]

    @staticmethod
    def decode(CH_TDAC_DATA):

        FIELD_TH_DATA = (CH_TDAC_DATA & SEG1.FPVI.CH_TDAC_DATA_TH_DATA) >> SEG1.FPVI.CH_TDAC_DATA_TH_DATA_OFFSET

        return ['%8s' % (ltoa(FIELD_TH_DATA)[-4:])]

################################################################################
#
class CH_THR_CTRL:

    @staticmethod
    def description():
        return ['%4s%5s%8s%8s%7s%7s%4s' % ('CLR', 'LDAC', 'DAC_REG', 'DAC_ADR', 'LTCH_H', 'LTCH_L', 'MUX'),'%4s%5s%8s%8s%7s%7s%4s' % ('---', '----', '-------', '-------', '------', '------', '---')]

    @staticmethod
    def decode(CH_THR_CTRL):

        FIELD_CLR = (CH_THR_CTRL & SEG1.FPVI.CH_THR_CTRL_CLR) >> SEG1.FPVI.CH_THR_CTRL_CLR_OFFSET
        FIELD_LDAC = (CH_THR_CTRL & SEG1.FPVI.CH_THR_CTRL_LDAC) >> SEG1.FPVI.CH_THR_CTRL_LDAC_OFFSET
        FIELD_DAC_REG = (CH_THR_CTRL & SEG1.FPVI.CH_THR_CTRL_DAC_REG) >> SEG1.FPVI.CH_THR_CTRL_DAC_REG_OFFSET
        FIELD_DAC_ADR = (CH_THR_CTRL & SEG1.FPVI.CH_THR_CTRL_DAC_ADR) >> SEG1.FPVI.CH_THR_CTRL_DAC_ADR_OFFSET
        FIELD_LTCH_H = (CH_THR_CTRL & SEG1.FPVI.CH_THR_CTRL_LTCH_H) >> SEG1.FPVI.CH_THR_CTRL_LTCH_H_OFFSET
        FIELD_LTCH_L = (CH_THR_CTRL & SEG1.FPVI.CH_THR_CTRL_LTCH_L) >> SEG1.FPVI.CH_THR_CTRL_LTCH_L_OFFSET
        FIELD_MUX = (CH_THR_CTRL & SEG1.FPVI.CH_THR_CTRL_MUX) >> SEG1.FPVI.CH_THR_CTRL_MUX_OFFSET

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
class DBG_ANY_REG:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_ANY_REG):

        FIELD_DATA = (DBG_ANY_REG & SEG1.FPVI.DBG_ANY_REG_DATA) >> SEG1.FPVI.DBG_ANY_REG_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_AWG_OUTPUT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_AWG_OUTPUT):

        FIELD_VAL = (DBG_AWG_OUTPUT & SEG1.FPVI.DBG_AWG_OUTPUT_VAL) >> SEG1.FPVI.DBG_AWG_OUTPUT_VAL_OFFSET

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
class DBG_CH_FIFO:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_CH_FIFO):

        FIELD_DATA = (DBG_CH_FIFO & SEG1.FPVI.DBG_CH_FIFO_DATA) >> SEG1.FPVI.DBG_CH_FIFO_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_CH_TEST_REG:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_CH_TEST_REG):

        FIELD_DATA = (DBG_CH_TEST_REG & SEG1.FPVI.DBG_CH_TEST_REG_DATA) >> SEG1.FPVI.DBG_CH_TEST_REG_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_INFO_CHK:

    @staticmethod
    def description():
        return ['%8s%7s' % ('SRC_SEL', 'INFO'),'%8s%7s' % ('-------', '------')]

    @staticmethod
    def decode(DBG_INFO_CHK):

        FIELD_SRC_SEL = (DBG_INFO_CHK & SEG1.FPVI.DBG_INFO_CHK_SRC_SEL) >> SEG1.FPVI.DBG_INFO_CHK_SRC_SEL_OFFSET
        FIELD_INFO = (DBG_INFO_CHK & SEG1.FPVI.DBG_INFO_CHK_INFO) >> SEG1.FPVI.DBG_INFO_CHK_INFO_OFFSET

        return ['%8s%7s' % (ltoa(FIELD_SRC_SEL)[-2:],ltoa(FIELD_INFO)[-6:])]

################################################################################
#
class DBG_TEST_REG:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_TEST_REG):

        FIELD_DATA = (DBG_TEST_REG & SEG1.FPVI.DBG_TEST_REG_DATA) >> SEG1.FPVI.DBG_TEST_REG_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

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
class DEBUG_RD_FRAME:

    @staticmethod
    def description():
        return ['%7s%7s' % ('H_DATA', 'L_DATA'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(DEBUG_RD_FRAME):

        FIELD_H_DATA = (DEBUG_RD_FRAME & SEG1.FPVI.DEBUG_RD_FRAME_H_DATA) >> SEG1.FPVI.DEBUG_RD_FRAME_H_DATA_OFFSET
        FIELD_L_DATA = (DEBUG_RD_FRAME & SEG1.FPVI.DEBUG_RD_FRAME_L_DATA) >> SEG1.FPVI.DEBUG_RD_FRAME_L_DATA_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_H_DATA)[-4:],ltoa(FIELD_L_DATA)[-4:])]

################################################################################
#
class DEBUG_WR_FRAME:

    @staticmethod
    def description():
        return ['%7s%7s' % ('H_DATA', 'L_DATA'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(DEBUG_WR_FRAME):

        FIELD_H_DATA = (DEBUG_WR_FRAME & SEG1.FPVI.DEBUG_WR_FRAME_H_DATA) >> SEG1.FPVI.DEBUG_WR_FRAME_H_DATA_OFFSET
        FIELD_L_DATA = (DEBUG_WR_FRAME & SEG1.FPVI.DEBUG_WR_FRAME_L_DATA) >> SEG1.FPVI.DEBUG_WR_FRAME_L_DATA_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_H_DATA)[-4:],ltoa(FIELD_L_DATA)[-4:])]

################################################################################
#
class DMA_CPUL:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DMA_CPUL):

        FIELD_ADR = (DMA_CPUL & SEG1.CPIN.DMA_CPUL_ADR) >> SEG1.CPIN.DMA_CPUL_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DMA_CPUU:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DMA_CPUU):

        FIELD_ADR = (DMA_CPUU & SEG1.CPIN.DMA_CPUU_ADR) >> SEG1.CPIN.DMA_CPUU_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DMA_CSR:

    @staticmethod
    def description():
        return ['%5s%8s%8s%8s%8s%8s%4s%4s%4s' % ('DT_P', 'MRX_ERR', 'RDR_ERR', 'SPF_ERR', 'CPL_ERR', 'SEQ_ERR', 'BSY', 'EN', 'SZ'),'%5s%8s%8s%8s%8s%8s%4s%4s%4s' % ('----', '-------', '-------', '-------', '-------', '-------', '---', '---', '---')]

    @staticmethod
    def decode(DMA_CSR):

        FIELD_DT_P = (DMA_CSR & SEG1.CPIN.DMA_CSR_DT_P) >> SEG1.CPIN.DMA_CSR_DT_P_OFFSET
        FIELD_MRX_ERR = (DMA_CSR & SEG1.CPIN.DMA_CSR_MRX_ERR) >> SEG1.CPIN.DMA_CSR_MRX_ERR_OFFSET
        FIELD_RDR_ERR = (DMA_CSR & SEG1.CPIN.DMA_CSR_RDR_ERR) >> SEG1.CPIN.DMA_CSR_RDR_ERR_OFFSET
        FIELD_SPF_ERR = (DMA_CSR & SEG1.CPIN.DMA_CSR_SPF_ERR) >> SEG1.CPIN.DMA_CSR_SPF_ERR_OFFSET
        FIELD_CPL_ERR = (DMA_CSR & SEG1.CPIN.DMA_CSR_CPL_ERR) >> SEG1.CPIN.DMA_CSR_CPL_ERR_OFFSET
        FIELD_SEQ_ERR = (DMA_CSR & SEG1.CPIN.DMA_CSR_SEQ_ERR) >> SEG1.CPIN.DMA_CSR_SEQ_ERR_OFFSET
        FIELD_BSY = (DMA_CSR & SEG1.CPIN.DMA_CSR_BSY) >> SEG1.CPIN.DMA_CSR_BSY_OFFSET
        FIELD_EN = (DMA_CSR & SEG1.CPIN.DMA_CSR_EN) >> SEG1.CPIN.DMA_CSR_EN_OFFSET
        FIELD_SZ = (DMA_CSR & SEG1.CPIN.DMA_CSR_SZ) >> SEG1.CPIN.DMA_CSR_SZ_OFFSET

        return ['%5s%8s%8s%8s%8s%8s%4s%4s%4s' % (ltoa(FIELD_DT_P)[-3:],ltoa(FIELD_MRX_ERR)[-1:],ltoa(FIELD_RDR_ERR)[-1:],ltoa(FIELD_SPF_ERR)[-1:],ltoa(FIELD_CPL_ERR)[-1:],ltoa(FIELD_SEQ_ERR)[-1:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_SZ)[-3:])]

################################################################################
#
class DSQ_BASE:

    @staticmethod
    def description():
        return ['%4s%7s' % ('BNK', 'OFST'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(DSQ_BASE):

        FIELD_BNK = (DSQ_BASE & SEG1.CPIN.DSQ_BASE_BNK) >> SEG1.CPIN.DSQ_BASE_BNK_OFFSET
        FIELD_OFST = (DSQ_BASE & SEG1.CPIN.DSQ_BASE_OFST) >> SEG1.CPIN.DSQ_BASE_OFST_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_BNK)[-1:],ltoa(FIELD_OFST)[-6:])]

################################################################################
#
class DSQ_CTL:

    @staticmethod
    def description():
        return ['%6s%6s%4s%7s' % ('FL_MF', 'DMAEN', 'EN', 'OFST'),'%6s%6s%4s%7s' % ('-----', '-----', '---', '------')]

    @staticmethod
    def decode(DSQ_CTL):

        FIELD_FL_MF = (DSQ_CTL & SEG1.CPIN.DSQ_CTL_FL_MF) >> SEG1.CPIN.DSQ_CTL_FL_MF_OFFSET
        FIELD_DMAEN = (DSQ_CTL & SEG1.CPIN.DSQ_CTL_DMAEN) >> SEG1.CPIN.DSQ_CTL_DMAEN_OFFSET
        FIELD_EN = (DSQ_CTL & SEG1.CPIN.DSQ_CTL_EN) >> SEG1.CPIN.DSQ_CTL_EN_OFFSET
        FIELD_OFST = (DSQ_CTL & SEG1.CPIN.DSQ_CTL_OFST) >> SEG1.CPIN.DSQ_CTL_OFST_OFFSET

        return ['%6s%6s%4s%7s' % (ltoa(FIELD_FL_MF)[-1:],ltoa(FIELD_DMAEN)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_OFST)[-6:])]

################################################################################
#
class DSQ_MCTR:

    @staticmethod
    def description():
        return ['%7s' % ('CNT',),'%7s' % ('------',)]

    @staticmethod
    def decode(DSQ_MCTR):

        FIELD_CNT = (DSQ_MCTR & SEG1.CPIN.DSQ_MCTR_CNT) >> SEG1.CPIN.DSQ_MCTR_CNT_OFFSET

        return ['%7s' % (ltoa(FIELD_CNT)[-6:])]

################################################################################
#
class DSQ_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSQ_MEM):

        FIELD_DAT = (DSQ_MEM & SEG1.CPIN.DSQ_MEM_DAT) >> SEG1.CPIN.DSQ_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSQ_MEM_P:

    @staticmethod
    def description():
        return ['%4s%7s' % ('BNK', 'ADR'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(DSQ_MEM_P):

        FIELD_BNK = (DSQ_MEM_P & SEG1.CPIN.DSQ_MEM_P_BNK) >> SEG1.CPIN.DSQ_MEM_P_BNK_OFFSET
        FIELD_ADR = (DSQ_MEM_P & SEG1.CPIN.DSQ_MEM_P_ADR) >> SEG1.CPIN.DSQ_MEM_P_ADR_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_BNK)[-1:],ltoa(FIELD_ADR)[-6:])]

################################################################################
#
class DSQ_MFIFO:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSQ_MFIFO):

        FIELD_DAT = (DSQ_MFIFO & SEG1.CPIN.DSQ_MFIFO_DAT) >> SEG1.CPIN.DSQ_MFIFO_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSQ_MFIFO_P:

    @staticmethod
    def description():
        return ['%5s%4s' % ('WCNT', 'ADR'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(DSQ_MFIFO_P):

        FIELD_WCNT = (DSQ_MFIFO_P & SEG1.CPIN.DSQ_MFIFO_P_WCNT) >> SEG1.CPIN.DSQ_MFIFO_P_WCNT_OFFSET
        FIELD_ADR = (DSQ_MFIFO_P & SEG1.CPIN.DSQ_MFIFO_P_ADR) >> SEG1.CPIN.DSQ_MFIFO_P_ADR_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_WCNT)[-3:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class DSQ_STAT:

    @staticmethod
    def description():
        return ['%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % ('MF_UF', 'P0RD_ER', 'P0WR_ER', 'LEF3', 'LEF2', 'LEF1', 'LEF0', 'EF3', 'EF2', 'EF1', 'EF0', 'TOST', 'CRST', 'T2ST', 'T1ST', 'HCND', 'SQ_ERR', 'MF_OF', 'MFC_OF', 'BSY'),'%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % ('-----', '-------', '-------', '----', '----', '----', '----', '---', '---', '---', '---', '----', '----', '----', '----', '----', '------', '-----', '------', '---')]

    @staticmethod
    def decode(DSQ_STAT):

        FIELD_MF_UF = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_MF_UF) >> SEG1.CPIN.DSQ_STAT_MF_UF_OFFSET
        FIELD_P0RD_ER = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_P0RD_ER) >> SEG1.CPIN.DSQ_STAT_P0RD_ER_OFFSET
        FIELD_P0WR_ER = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_P0WR_ER) >> SEG1.CPIN.DSQ_STAT_P0WR_ER_OFFSET
        FIELD_LEF3 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_LEF3) >> SEG1.CPIN.DSQ_STAT_LEF3_OFFSET
        FIELD_LEF2 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_LEF2) >> SEG1.CPIN.DSQ_STAT_LEF2_OFFSET
        FIELD_LEF1 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_LEF1) >> SEG1.CPIN.DSQ_STAT_LEF1_OFFSET
        FIELD_LEF0 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_LEF0) >> SEG1.CPIN.DSQ_STAT_LEF0_OFFSET
        FIELD_EF3 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_EF3) >> SEG1.CPIN.DSQ_STAT_EF3_OFFSET
        FIELD_EF2 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_EF2) >> SEG1.CPIN.DSQ_STAT_EF2_OFFSET
        FIELD_EF1 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_EF1) >> SEG1.CPIN.DSQ_STAT_EF1_OFFSET
        FIELD_EF0 = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_EF0) >> SEG1.CPIN.DSQ_STAT_EF0_OFFSET
        FIELD_TOST = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_TOST) >> SEG1.CPIN.DSQ_STAT_TOST_OFFSET
        FIELD_CRST = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_CRST) >> SEG1.CPIN.DSQ_STAT_CRST_OFFSET
        FIELD_T2ST = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_T2ST) >> SEG1.CPIN.DSQ_STAT_T2ST_OFFSET
        FIELD_T1ST = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_T1ST) >> SEG1.CPIN.DSQ_STAT_T1ST_OFFSET
        FIELD_HCND = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_HCND) >> SEG1.CPIN.DSQ_STAT_HCND_OFFSET
        FIELD_SQ_ERR = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_SQ_ERR) >> SEG1.CPIN.DSQ_STAT_SQ_ERR_OFFSET
        FIELD_MF_OF = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_MF_OF) >> SEG1.CPIN.DSQ_STAT_MF_OF_OFFSET
        FIELD_MFC_OF = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_MFC_OF) >> SEG1.CPIN.DSQ_STAT_MFC_OF_OFFSET
        FIELD_BSY = (DSQ_STAT & SEG1.CPIN.DSQ_STAT_BSY) >> SEG1.CPIN.DSQ_STAT_BSY_OFFSET

        return ['%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % (ltoa(FIELD_MF_UF)[-1:],ltoa(FIELD_P0RD_ER)[-1:],ltoa(FIELD_P0WR_ER)[-1:],ltoa(FIELD_LEF3)[-1:],ltoa(FIELD_LEF2)[-1:],ltoa(FIELD_LEF1)[-1:],ltoa(FIELD_LEF0)[-1:],ltoa(FIELD_EF3)[-1:],ltoa(FIELD_EF2)[-1:],ltoa(FIELD_EF1)[-1:],ltoa(FIELD_EF0)[-1:],ltoa(FIELD_TOST)[-1:],ltoa(FIELD_CRST)[-1:],ltoa(FIELD_T2ST)[-1:],ltoa(FIELD_T1ST)[-1:],ltoa(FIELD_HCND)[-1:],ltoa(FIELD_SQ_ERR)[-1:],ltoa(FIELD_MF_OF)[-1:],ltoa(FIELD_MFC_OF)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class EVDSQ:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('PTR', 'OPC', 'EV'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(EVDSQ):

        FIELD_PTR = (EVDSQ & SEG1.CPIN.EVDSQ_PTR) >> SEG1.CPIN.EVDSQ_PTR_OFFSET
        FIELD_OPC = (EVDSQ & SEG1.CPIN.EVDSQ_OPC) >> SEG1.CPIN.EVDSQ_OPC_OFFSET
        FIELD_EV = (EVDSQ & SEG1.CPIN.EVDSQ_EV) >> SEG1.CPIN.EVDSQ_EV_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_PTR)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVGEN:

    @staticmethod
    def description():
        return ['%4s%5s%4s%4s' % ('FRM', 'DONE', 'LEV', 'EV'),'%4s%5s%4s%4s' % ('---', '----', '---', '---')]

    @staticmethod
    def decode(EVGEN):

        FIELD_FRM = (EVGEN & SEG1.CPIN.EVGEN_FRM) >> SEG1.CPIN.EVGEN_FRM_OFFSET
        FIELD_DONE = (EVGEN & SEG1.CPIN.EVGEN_DONE) >> SEG1.CPIN.EVGEN_DONE_OFFSET
        FIELD_LEV = (EVGEN & SEG1.CPIN.EVGEN_LEV) >> SEG1.CPIN.EVGEN_LEV_OFFSET
        FIELD_EV = (EVGEN & SEG1.CPIN.EVGEN_EV) >> SEG1.CPIN.EVGEN_EV_OFFSET

        return ['%4s%5s%4s%4s' % (ltoa(FIELD_FRM)[-1:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_LEV)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVMAP:

    @staticmethod
    def description():
        return ['%4s%4s%5s%6s%4s' % ('OUT', 'PTR', 'OPID', 'SHRID', 'EV'),'%4s%4s%5s%6s%4s' % ('---', '---', '----', '-----', '---')]

    @staticmethod
    def decode(EVMAP):

        FIELD_OUT = (EVMAP & SEG1.CPIN.EVMAP_OUT) >> SEG1.CPIN.EVMAP_OUT_OFFSET
        FIELD_PTR = (EVMAP & SEG1.CPIN.EVMAP_PTR) >> SEG1.CPIN.EVMAP_PTR_OFFSET
        FIELD_OPID = (EVMAP & SEG1.CPIN.EVMAP_OPID) >> SEG1.CPIN.EVMAP_OPID_OFFSET
        FIELD_SHRID = (EVMAP & SEG1.CPIN.EVMAP_SHRID) >> SEG1.CPIN.EVMAP_SHRID_OFFSET
        FIELD_EV = (EVMAP & SEG1.CPIN.EVMAP_EV) >> SEG1.CPIN.EVMAP_EV_OFFSET

        return ['%4s%4s%5s%6s%4s' % (ltoa(FIELD_OUT)[-1:],ltoa(FIELD_PTR)[-1:],ltoa(FIELD_OPID)[-2:],ltoa(FIELD_SHRID)[-1:],ltoa(FIELD_EV)[-1:])]

################################################################################
#
class EVRDBG:

    @staticmethod
    def description():
        return ['%8s%4s%5s%5s%4s%4s%4s' % ('ALGN_EN', 'FRC', 'XDAT', 'FAIL', 'OPC', 'OPR', 'EV'),'%8s%4s%5s%5s%4s%4s%4s' % ('-------', '---', '----', '----', '---', '---', '---')]

    @staticmethod
    def decode(EVRDBG):

        FIELD_ALGN_EN = (EVRDBG & SEG1.FPVI.EVRDBG_ALGN_EN) >> SEG1.FPVI.EVRDBG_ALGN_EN_OFFSET
        FIELD_FRC = (EVRDBG & SEG1.FPVI.EVRDBG_FRC) >> SEG1.FPVI.EVRDBG_FRC_OFFSET
        FIELD_XDAT = (EVRDBG & SEG1.FPVI.EVRDBG_XDAT) >> SEG1.FPVI.EVRDBG_XDAT_OFFSET
        FIELD_FAIL = (EVRDBG & SEG1.FPVI.EVRDBG_FAIL) >> SEG1.FPVI.EVRDBG_FAIL_OFFSET
        FIELD_OPC = (EVRDBG & SEG1.FPVI.EVRDBG_OPC) >> SEG1.FPVI.EVRDBG_OPC_OFFSET
        FIELD_OPR = (EVRDBG & SEG1.FPVI.EVRDBG_OPR) >> SEG1.FPVI.EVRDBG_OPR_OFFSET
        FIELD_EV = (EVRDBG & SEG1.FPVI.EVRDBG_EV) >> SEG1.FPVI.EVRDBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVRGEN:

    @staticmethod
    def description():
        return ['%6s%5s%4s%4s' % ('FLDBG', 'DONE', 'LEV', 'EV'),'%6s%5s%4s%4s' % ('-----', '----', '---', '---')]

    @staticmethod
    def decode(EVRGEN):

        FIELD_FLDBG = (EVRGEN & SEG1.FPVI.EVRGEN_FLDBG) >> SEG1.FPVI.EVRGEN_FLDBG_OFFSET
        FIELD_DONE = (EVRGEN & SEG1.FPVI.EVRGEN_DONE) >> SEG1.FPVI.EVRGEN_DONE_OFFSET
        FIELD_LEV = (EVRGEN & SEG1.FPVI.EVRGEN_LEV) >> SEG1.FPVI.EVRGEN_LEV_OFFSET
        FIELD_EV = (EVRGEN & SEG1.FPVI.EVRGEN_EV) >> SEG1.FPVI.EVRGEN_EV_OFFSET

        return ['%6s%5s%4s%4s' % (ltoa(FIELD_FLDBG)[-1:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_LEV)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVTRG_DLY:

    @staticmethod
    def description():
        return ['%6s%6s' % ('ENEVA', 'SCDLY'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(EVTRG_DLY):

        FIELD_ENEVA = (EVTRG_DLY & SEG1.CPIN.EVTRG_DLY_ENEVA) >> SEG1.CPIN.EVTRG_DLY_ENEVA_OFFSET
        FIELD_SCDLY = (EVTRG_DLY & SEG1.CPIN.EVTRG_DLY_SCDLY) >> SEG1.CPIN.EVTRG_DLY_SCDLY_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_ENEVA)[-1:],ltoa(FIELD_SCDLY)[-2:])]

################################################################################
#
class FIFO_RD_DATA:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(FIFO_RD_DATA):

        FIELD_DATA = (FIFO_RD_DATA & SEG1.FPVI.FIFO_RD_DATA_DATA) >> SEG1.FPVI.FIFO_RD_DATA_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class FIFO_SMPL_CNT:

    @staticmethod
    def description():
        return ['%9s%9s' % ('SMPL_CNT', 'FIFO_CNT'),'%9s%9s' % ('--------', '--------')]

    @staticmethod
    def decode(FIFO_SMPL_CNT):

        FIELD_SMPL_CNT = (FIFO_SMPL_CNT & SEG1.FPVI.FIFO_SMPL_CNT_SMPL_CNT) >> SEG1.FPVI.FIFO_SMPL_CNT_SMPL_CNT_OFFSET
        FIELD_FIFO_CNT = (FIFO_SMPL_CNT & SEG1.FPVI.FIFO_SMPL_CNT_FIFO_CNT) >> SEG1.FPVI.FIFO_SMPL_CNT_FIFO_CNT_OFFSET

        return ['%9s%9s' % (ltoa(FIELD_SMPL_CNT)[-4:],ltoa(FIELD_FIFO_CNT)[-4:])]

################################################################################
#
class FIFO_STAT:

    @staticmethod
    def description():
        return ['%14s%15s%10s%11s' % ('FIFO_OVERFLOW', 'FIFO_UNDERFLOW', 'FIFO_FULL', 'FIFO_EMPTY'),'%14s%15s%10s%11s' % ('-------------', '--------------', '---------', '----------')]

    @staticmethod
    def decode(FIFO_STAT):

        FIELD_FIFO_OVERFLOW = (FIFO_STAT & SEG1.FPVI.FIFO_STAT_FIFO_OVERFLOW) >> SEG1.FPVI.FIFO_STAT_FIFO_OVERFLOW_OFFSET
        FIELD_FIFO_UNDERFLOW = (FIFO_STAT & SEG1.FPVI.FIFO_STAT_FIFO_UNDERFLOW) >> SEG1.FPVI.FIFO_STAT_FIFO_UNDERFLOW_OFFSET
        FIELD_FIFO_FULL = (FIFO_STAT & SEG1.FPVI.FIFO_STAT_FIFO_FULL) >> SEG1.FPVI.FIFO_STAT_FIFO_FULL_OFFSET
        FIELD_FIFO_EMPTY = (FIFO_STAT & SEG1.FPVI.FIFO_STAT_FIFO_EMPTY) >> SEG1.FPVI.FIFO_STAT_FIFO_EMPTY_OFFSET

        return ['%14s%15s%10s%11s' % (ltoa(FIELD_FIFO_OVERFLOW)[-1:],ltoa(FIELD_FIFO_UNDERFLOW)[-1:],ltoa(FIELD_FIFO_FULL)[-1:],ltoa(FIELD_FIFO_EMPTY)[-1:])]

################################################################################
#
class FIFO_WR_DATA:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(FIFO_WR_DATA):

        FIELD_DATA = (FIFO_WR_DATA & SEG1.FPVI.FIFO_WR_DATA_DATA) >> SEG1.FPVI.FIFO_WR_DATA_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class FPGA_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(FPGA_DIAG):

        FIELD_B3 = (FPGA_DIAG & SEG1.FPVI.FPGA_DIAG_B3) >> SEG1.FPVI.FPGA_DIAG_B3_OFFSET
        FIELD_B2 = (FPGA_DIAG & SEG1.FPVI.FPGA_DIAG_B2) >> SEG1.FPVI.FPGA_DIAG_B2_OFFSET
        FIELD_B1 = (FPGA_DIAG & SEG1.FPVI.FPGA_DIAG_B1) >> SEG1.FPVI.FPGA_DIAG_B1_OFFSET
        FIELD_N1 = (FPGA_DIAG & SEG1.FPVI.FPGA_DIAG_N1) >> SEG1.FPVI.FPGA_DIAG_N1_OFFSET
        FIELD_N0 = (FPGA_DIAG & SEG1.FPVI.FPGA_DIAG_N0) >> SEG1.FPVI.FPGA_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class FPGA_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(FPGA_REV):

        FIELD_MAJOR = (FPGA_REV & SEG1.FPVI.FPGA_REV_MAJOR) >> SEG1.FPVI.FPGA_REV_MAJOR_OFFSET
        FIELD_MINOR = (FPGA_REV & SEG1.FPVI.FPGA_REV_MINOR) >> SEG1.FPVI.FPGA_REV_MINOR_OFFSET
        FIELD_REV = (FPGA_REV & SEG1.FPVI.FPGA_REV_REV) >> SEG1.FPVI.FPGA_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class GATE_ON:

    @staticmethod
    def description():
        return ['%8s%8s' % ('GATE_ST', 'GATE_ON'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(GATE_ON):

        FIELD_GATE_ST = (GATE_ON & SEG1.FPVI.GATE_ON_GATE_ST) >> SEG1.FPVI.GATE_ON_GATE_ST_OFFSET
        FIELD_GATE_ON = (GATE_ON & SEG1.FPVI.GATE_ON_GATE_ON) >> SEG1.FPVI.GATE_ON_GATE_ON_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_GATE_ST)[-1:],ltoa(FIELD_GATE_ON)[-1:])]

################################################################################
#
class GATE_TIME:

    @staticmethod
    def description():
        return ['%7s' % ('TIME',),'%7s' % ('------',)]

    @staticmethod
    def decode(GATE_TIME):

        FIELD_TIME = (GATE_TIME & SEG1.FPVI.GATE_TIME_TIME) >> SEG1.FPVI.GATE_TIME_TIME_OFFSET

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
        return ['%5s%9s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('BUSY', 'ACT_IDLE', 'RSC_BUSY', 'SM', 'RD_PTR', 'COL_ERR', 'NAK_ERR', 'NSI_ERR', 'RD_ERR', 'WR_ERR', 'SDA_DLY', 'RST', 'PORT', 'SPEED'),'%5s%9s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('----', '--------', '--------', '---', '------', '-------', '-------', '-------', '------', '------', '-------', '---', '----', '-----')]

    @staticmethod
    def decode(I2C_CSR):

        FIELD_BUSY = (I2C_CSR & SEG1.CPIN.I2C_CSR_BUSY) >> SEG1.CPIN.I2C_CSR_BUSY_OFFSET
        FIELD_ACT_IDLE = (I2C_CSR & SEG1.CPIN.I2C_CSR_ACT_IDLE) >> SEG1.CPIN.I2C_CSR_ACT_IDLE_OFFSET
        FIELD_RSC_BUSY = (I2C_CSR & SEG1.CPIN.I2C_CSR_RSC_BUSY) >> SEG1.CPIN.I2C_CSR_RSC_BUSY_OFFSET
        FIELD_SM = (I2C_CSR & SEG1.CPIN.I2C_CSR_SM) >> SEG1.CPIN.I2C_CSR_SM_OFFSET
        FIELD_RD_PTR = (I2C_CSR & SEG1.CPIN.I2C_CSR_RD_PTR) >> SEG1.CPIN.I2C_CSR_RD_PTR_OFFSET
        FIELD_COL_ERR = (I2C_CSR & SEG1.CPIN.I2C_CSR_COL_ERR) >> SEG1.CPIN.I2C_CSR_COL_ERR_OFFSET
        FIELD_NAK_ERR = (I2C_CSR & SEG1.CPIN.I2C_CSR_NAK_ERR) >> SEG1.CPIN.I2C_CSR_NAK_ERR_OFFSET
        FIELD_NSI_ERR = (I2C_CSR & SEG1.CPIN.I2C_CSR_NSI_ERR) >> SEG1.CPIN.I2C_CSR_NSI_ERR_OFFSET
        FIELD_RD_ERR = (I2C_CSR & SEG1.CPIN.I2C_CSR_RD_ERR) >> SEG1.CPIN.I2C_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (I2C_CSR & SEG1.CPIN.I2C_CSR_WR_ERR) >> SEG1.CPIN.I2C_CSR_WR_ERR_OFFSET
        FIELD_SDA_DLY = (I2C_CSR & SEG1.CPIN.I2C_CSR_SDA_DLY) >> SEG1.CPIN.I2C_CSR_SDA_DLY_OFFSET
        FIELD_RST = (I2C_CSR & SEG1.CPIN.I2C_CSR_RST) >> SEG1.CPIN.I2C_CSR_RST_OFFSET
        FIELD_PORT = (I2C_CSR & SEG1.CPIN.I2C_CSR_PORT) >> SEG1.CPIN.I2C_CSR_PORT_OFFSET
        FIELD_SPEED = (I2C_CSR & SEG1.CPIN.I2C_CSR_SPEED) >> SEG1.CPIN.I2C_CSR_SPEED_OFFSET

        return ['%5s%9s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_ACT_IDLE)[-1:],ltoa(FIELD_RSC_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_COL_ERR)[-1:],ltoa(FIELD_NAK_ERR)[-1:],ltoa(FIELD_NSI_ERR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SDA_DLY)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class I2C_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(I2C_RD):

        FIELD_DAT = (I2C_RD & SEG1.CPIN.I2C_RD_DAT) >> SEG1.CPIN.I2C_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class I2C_WR:

    @staticmethod
    def description():
        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % ('RD_RST', 'START', 'STOP', 'MODE', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%6s%5s%5s%9s%6s%6s%6s' % ('------', '-----', '----', '----', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(I2C_WR):

        FIELD_RD_RST = (I2C_WR & SEG1.CPIN.I2C_WR_RD_RST) >> SEG1.CPIN.I2C_WR_RD_RST_OFFSET
        FIELD_START = (I2C_WR & SEG1.CPIN.I2C_WR_START) >> SEG1.CPIN.I2C_WR_START_OFFSET
        FIELD_STOP = (I2C_WR & SEG1.CPIN.I2C_WR_STOP) >> SEG1.CPIN.I2C_WR_STOP_OFFSET
        FIELD_MODE = (I2C_WR & SEG1.CPIN.I2C_WR_MODE) >> SEG1.CPIN.I2C_WR_MODE_OFFSET
        FIELD_SHFT_CNT = (I2C_WR & SEG1.CPIN.I2C_WR_SHFT_CNT) >> SEG1.CPIN.I2C_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (I2C_WR & SEG1.CPIN.I2C_WR_BYTE2) >> SEG1.CPIN.I2C_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (I2C_WR & SEG1.CPIN.I2C_WR_BYTE1) >> SEG1.CPIN.I2C_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (I2C_WR & SEG1.CPIN.I2C_WR_BYTE0) >> SEG1.CPIN.I2C_WR_BYTE0_OFFSET

        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class ILA_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%5s%5s%5s%4s' % ('MXB', 'MXP', 'LEN', 'DONE', 'TRGD', 'ARM'),'%4s%4s%5s%5s%5s%4s' % ('---', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(ILA_CSR):

        FIELD_MXB = (ILA_CSR & SEG1.FPVI.ILA_CSR_MXB) >> SEG1.FPVI.ILA_CSR_MXB_OFFSET
        FIELD_MXP = (ILA_CSR & SEG1.FPVI.ILA_CSR_MXP) >> SEG1.FPVI.ILA_CSR_MXP_OFFSET
        FIELD_LEN = (ILA_CSR & SEG1.FPVI.ILA_CSR_LEN) >> SEG1.FPVI.ILA_CSR_LEN_OFFSET
        FIELD_DONE = (ILA_CSR & SEG1.FPVI.ILA_CSR_DONE) >> SEG1.FPVI.ILA_CSR_DONE_OFFSET
        FIELD_TRGD = (ILA_CSR & SEG1.FPVI.ILA_CSR_TRGD) >> SEG1.FPVI.ILA_CSR_TRGD_OFFSET
        FIELD_ARM = (ILA_CSR & SEG1.FPVI.ILA_CSR_ARM) >> SEG1.FPVI.ILA_CSR_ARM_OFFSET

        return ['%4s%4s%5s%5s%5s%4s' % (ltoa(FIELD_MXB)[-2:],ltoa(FIELD_MXP)[-1:],ltoa(FIELD_LEN)[-4:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_TRGD)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class ILA_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_DAT):

        FIELD_DAT = (ILA_DAT & SEG1.FPVI.ILA_DAT_DAT) >> SEG1.FPVI.ILA_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_DAT_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('BLOCK', 'PTR'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(ILA_DAT_P):

        FIELD_BLOCK = (ILA_DAT_P & SEG1.FPVI.ILA_DAT_P_BLOCK) >> SEG1.FPVI.ILA_DAT_P_BLOCK_OFFSET
        FIELD_PTR = (ILA_DAT_P & SEG1.FPVI.ILA_DAT_P_PTR) >> SEG1.FPVI.ILA_DAT_P_PTR_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_BLOCK)[-2:],ltoa(FIELD_PTR)[-4:])]

################################################################################
#
class ILA_TRG_HO:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MATCHNUM', 'DAT'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(ILA_TRG_HO):

        FIELD_MATCHNUM = (ILA_TRG_HO & SEG1.FPVI.ILA_TRG_HO_MATCHNUM) >> SEG1.FPVI.ILA_TRG_HO_MATCHNUM_OFFSET
        FIELD_DAT = (ILA_TRG_HO & SEG1.FPVI.ILA_TRG_HO_DAT) >> SEG1.FPVI.ILA_TRG_HO_DAT_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MATCHNUM)[-4:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ILA_TRG_LOC:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(ILA_TRG_LOC):

        FIELD_ADR = (ILA_TRG_LOC & SEG1.FPVI.ILA_TRG_LOC_ADR) >> SEG1.FPVI.ILA_TRG_LOC_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class ILA_TRG_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_MSK):

        FIELD_DAT = (ILA_TRG_MSK & SEG1.FPVI.ILA_TRG_MSK_DAT) >> SEG1.FPVI.ILA_TRG_MSK_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_TRG_VAL:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_VAL):

        FIELD_DAT = (ILA_TRG_VAL & SEG1.FPVI.ILA_TRG_VAL_DAT) >> SEG1.FPVI.ILA_TRG_VAL_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ITRG_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % ('ERRB', 'ERRA', 'DLYIP', 'ARMED', 'BUSY', 'CTRM', 'CTR', 'DLY'),'%5s%5s%6s%6s%5s%5s%4s%6s' % ('----', '----', '-----', '-----', '----', '----', '---', '-----')]

    @staticmethod
    def decode(ITRG_CSR):

        FIELD_ERRB = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_ERRB) >> SEG1.FPVI.ITRG_CSR_ERRB_OFFSET
        FIELD_ERRA = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_ERRA) >> SEG1.FPVI.ITRG_CSR_ERRA_OFFSET
        FIELD_DLYIP = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_DLYIP) >> SEG1.FPVI.ITRG_CSR_DLYIP_OFFSET
        FIELD_ARMED = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_ARMED) >> SEG1.FPVI.ITRG_CSR_ARMED_OFFSET
        FIELD_BUSY = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_BUSY) >> SEG1.FPVI.ITRG_CSR_BUSY_OFFSET
        FIELD_CTRM = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_CTRM) >> SEG1.FPVI.ITRG_CSR_CTRM_OFFSET
        FIELD_CTR = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_CTR) >> SEG1.FPVI.ITRG_CSR_CTR_OFFSET
        FIELD_DLY = (ITRG_CSR & SEG1.FPVI.ITRG_CSR_DLY) >> SEG1.FPVI.ITRG_CSR_DLY_OFFSET

        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % (ltoa(FIELD_ERRB)[-1:],ltoa(FIELD_ERRA)[-1:],ltoa(FIELD_DLYIP)[-1:],ltoa(FIELD_ARMED)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CTRM)[-1:],ltoa(FIELD_CTR)[-1:],ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class ITRG_CSR_P:

    @staticmethod
    def description():
        return ['%4s%6s%4s' % ('MAX', 'ENEVA', 'NUM'),'%4s%6s%4s' % ('---', '-----', '---')]

    @staticmethod
    def decode(ITRG_CSR_P):

        FIELD_MAX = (ITRG_CSR_P & SEG1.FPVI.ITRG_CSR_P_MAX) >> SEG1.FPVI.ITRG_CSR_P_MAX_OFFSET
        FIELD_ENEVA = (ITRG_CSR_P & SEG1.FPVI.ITRG_CSR_P_ENEVA) >> SEG1.FPVI.ITRG_CSR_P_ENEVA_OFFSET
        FIELD_NUM = (ITRG_CSR_P & SEG1.FPVI.ITRG_CSR_P_NUM) >> SEG1.FPVI.ITRG_CSR_P_NUM_OFFSET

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
class JTAG_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % ('BUSY', 'SM', 'RD1_ERR', 'RD0_ERR', 'WR_ERR', 'GLBL_OE1', 'GLBL_OE0', 'PORT1_EN', 'PORT0_EN', 'SPEED'),'%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % ('----', '---', '-------', '-------', '------', '--------', '--------', '--------', '--------', '-----')]

    @staticmethod
    def decode(JTAG_CSR):

        FIELD_BUSY = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_BUSY) >> SEG1.CPIN.JTAG_CSR_BUSY_OFFSET
        FIELD_SM = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_SM) >> SEG1.CPIN.JTAG_CSR_SM_OFFSET
        FIELD_RD1_ERR = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_RD1_ERR) >> SEG1.CPIN.JTAG_CSR_RD1_ERR_OFFSET
        FIELD_RD0_ERR = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_RD0_ERR) >> SEG1.CPIN.JTAG_CSR_RD0_ERR_OFFSET
        FIELD_WR_ERR = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_WR_ERR) >> SEG1.CPIN.JTAG_CSR_WR_ERR_OFFSET
        FIELD_GLBL_OE1 = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_GLBL_OE1) >> SEG1.CPIN.JTAG_CSR_GLBL_OE1_OFFSET
        FIELD_GLBL_OE0 = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_GLBL_OE0) >> SEG1.CPIN.JTAG_CSR_GLBL_OE0_OFFSET
        FIELD_PORT1_EN = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_PORT1_EN) >> SEG1.CPIN.JTAG_CSR_PORT1_EN_OFFSET
        FIELD_PORT0_EN = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_PORT0_EN) >> SEG1.CPIN.JTAG_CSR_PORT0_EN_OFFSET
        FIELD_SPEED = (JTAG_CSR & SEG1.CPIN.JTAG_CSR_SPEED) >> SEG1.CPIN.JTAG_CSR_SPEED_OFFSET

        return ['%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD1_ERR)[-1:],ltoa(FIELD_RD0_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_GLBL_OE1)[-1:],ltoa(FIELD_GLBL_OE0)[-1:],ltoa(FIELD_PORT1_EN)[-1:],ltoa(FIELD_PORT0_EN)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class JTAG_RD0:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(JTAG_RD0):

        FIELD_DAT = (JTAG_RD0 & SEG1.CPIN.JTAG_RD0_DAT) >> SEG1.CPIN.JTAG_RD0_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class JTAG_RD1:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(JTAG_RD1):

        FIELD_DAT = (JTAG_RD1 & SEG1.CPIN.JTAG_RD1_DAT) >> SEG1.CPIN.JTAG_RD1_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class JTAG_WR:

    @staticmethod
    def description():
        return ['%9s%4s%4s' % ('SHFT_CNT', 'TMS', 'TDI'),'%9s%4s%4s' % ('--------', '---', '---')]

    @staticmethod
    def decode(JTAG_WR):

        FIELD_SHFT_CNT = (JTAG_WR & SEG1.CPIN.JTAG_WR_SHFT_CNT) >> SEG1.CPIN.JTAG_WR_SHFT_CNT_OFFSET
        FIELD_TMS = (JTAG_WR & SEG1.CPIN.JTAG_WR_TMS) >> SEG1.CPIN.JTAG_WR_TMS_OFFSET
        FIELD_TDI = (JTAG_WR & SEG1.CPIN.JTAG_WR_TDI) >> SEG1.CPIN.JTAG_WR_TDI_OFFSET

        return ['%9s%4s%4s' % (ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_TMS)[-2:],ltoa(FIELD_TDI)[-2:])]

################################################################################
#
class MEAS_ACCU:

    @staticmethod
    def description():
        return ['%9s%9s' % ('MEAS_ERR', 'DAT'),'%9s%9s' % ('--------', '--------')]

    @staticmethod
    def decode(MEAS_ACCU):

        FIELD_MEAS_ERR = (MEAS_ACCU & SEG1.FPVI.MEAS_ACCU_MEAS_ERR) >> SEG1.FPVI.MEAS_ACCU_MEAS_ERR_OFFSET
        FIELD_DAT = (MEAS_ACCU & SEG1.FPVI.MEAS_ACCU_DAT) >> SEG1.FPVI.MEAS_ACCU_DAT_OFFSET

        return ['%9s%9s' % (ltoa(FIELD_MEAS_ERR)[-1:],ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class MEAS_ACCU_P:

    @staticmethod
    def description():
        return ['%4s' % ('NUM',),'%4s' % ('---',)]

    @staticmethod
    def decode(MEAS_ACCU_P):

        FIELD_NUM = (MEAS_ACCU_P & SEG1.FPVI.MEAS_ACCU_P_NUM) >> SEG1.FPVI.MEAS_ACCU_P_NUM_OFFSET

        return ['%4s' % (ltoa(FIELD_NUM)[-1:])]

################################################################################
#
class MEAS_GATE:

    @staticmethod
    def description():
        return ['%10s%18s%13s%13s' % ('MEAS_MODE', 'MEAS_SYNC_TRG_SEL', 'GATE_ON_MODE', 'SYNC_TRG_SEL'),'%10s%18s%13s%13s' % ('---------', '-----------------', '------------', '------------')]

    @staticmethod
    def decode(MEAS_GATE):

        FIELD_MEAS_MODE = (MEAS_GATE & SEG1.FPVI.MEAS_GATE_MEAS_MODE) >> SEG1.FPVI.MEAS_GATE_MEAS_MODE_OFFSET
        FIELD_MEAS_SYNC_TRG_SEL = (MEAS_GATE & SEG1.FPVI.MEAS_GATE_MEAS_SYNC_TRG_SEL) >> SEG1.FPVI.MEAS_GATE_MEAS_SYNC_TRG_SEL_OFFSET
        FIELD_GATE_ON_MODE = (MEAS_GATE & SEG1.FPVI.MEAS_GATE_GATE_ON_MODE) >> SEG1.FPVI.MEAS_GATE_GATE_ON_MODE_OFFSET
        FIELD_SYNC_TRG_SEL = (MEAS_GATE & SEG1.FPVI.MEAS_GATE_SYNC_TRG_SEL) >> SEG1.FPVI.MEAS_GATE_SYNC_TRG_SEL_OFFSET

        return ['%10s%18s%13s%13s' % (ltoa(FIELD_MEAS_MODE)[-1:],ltoa(FIELD_MEAS_SYNC_TRG_SEL)[-1:],ltoa(FIELD_GATE_ON_MODE)[-1:],ltoa(FIELD_SYNC_TRG_SEL)[-1:])]

################################################################################
#
class MEAS_STAT:

    @staticmethod
    def description():
        return ['%10s' % ('RX_TRG_ST',),'%10s' % ('---------',)]

    @staticmethod
    def decode(MEAS_STAT):

        FIELD_RX_TRG_ST = (MEAS_STAT & SEG1.FPVI.MEAS_STAT_RX_TRG_ST) >> SEG1.FPVI.MEAS_STAT_RX_TRG_ST_OFFSET

        return ['%10s' % (ltoa(FIELD_RX_TRG_ST)[-2:])]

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

        FIELD_CLR_MEAS_ERR = (MSMPL_REQ & SEG1.FPVI.MSMPL_REQ_CLR_MEAS_ERR) >> SEG1.FPVI.MSMPL_REQ_CLR_MEAS_ERR_OFFSET
        FIELD_TRG = (MSMPL_REQ & SEG1.FPVI.MSMPL_REQ_TRG) >> SEG1.FPVI.MSMPL_REQ_TRG_OFFSET
        FIELD_ARM = (MSMPL_REQ & SEG1.FPVI.MSMPL_REQ_ARM) >> SEG1.FPVI.MSMPL_REQ_ARM_OFFSET
        FIELD_CH_SMPL_VAL = (MSMPL_REQ & SEG1.FPVI.MSMPL_REQ_CH_SMPL_VAL) >> SEG1.FPVI.MSMPL_REQ_CH_SMPL_VAL_OFFSET

        return ['%13s%4s%4s%12s' % (ltoa(FIELD_CLR_MEAS_ERR)[-1:],ltoa(FIELD_TRG)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_CH_SMPL_VAL)[-4:])]

################################################################################
#
class RAIL_MISC:

    @staticmethod
    def description():
        return ['%4s%10s%6s' % ('RP', 'RAIL_SW_A', 'R1_R0'),'%4s%10s%6s' % ('---', '---------', '-----')]

    @staticmethod
    def decode(RAIL_MISC):

        FIELD_RP = (RAIL_MISC & SEG1.FPVI.RAIL_MISC_RP) >> SEG1.FPVI.RAIL_MISC_RP_OFFSET
        FIELD_RAIL_SW_A = (RAIL_MISC & SEG1.FPVI.RAIL_MISC_RAIL_SW_A) >> SEG1.FPVI.RAIL_MISC_RAIL_SW_A_OFFSET
        FIELD_R1_R0 = (RAIL_MISC & SEG1.FPVI.RAIL_MISC_R1_R0) >> SEG1.FPVI.RAIL_MISC_R1_R0_OFFSET

        return ['%4s%10s%6s' % (ltoa(FIELD_RP)[-1:],ltoa(FIELD_RAIL_SW_A)[-1:],ltoa(FIELD_R1_R0)[-1:])]

################################################################################
#
class RDAC_DATA:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%5s' % ('R1', 'SPD', 'PWR', 'R0', 'DATA'),'%4s%4s%4s%4s%5s' % ('---', '---', '---', '---', '----')]

    @staticmethod
    def decode(RDAC_DATA):

        FIELD_R1 = (RDAC_DATA & SEG1.FPVI.RDAC_DATA_R1) >> SEG1.FPVI.RDAC_DATA_R1_OFFSET
        FIELD_SPD = (RDAC_DATA & SEG1.FPVI.RDAC_DATA_SPD) >> SEG1.FPVI.RDAC_DATA_SPD_OFFSET
        FIELD_PWR = (RDAC_DATA & SEG1.FPVI.RDAC_DATA_PWR) >> SEG1.FPVI.RDAC_DATA_PWR_OFFSET
        FIELD_R0 = (RDAC_DATA & SEG1.FPVI.RDAC_DATA_R0) >> SEG1.FPVI.RDAC_DATA_R0_OFFSET
        FIELD_DATA = (RDAC_DATA & SEG1.FPVI.RDAC_DATA_DATA) >> SEG1.FPVI.RDAC_DATA_DATA_OFFSET

        return ['%4s%4s%4s%4s%5s' % (ltoa(FIELD_R1)[-1:],ltoa(FIELD_SPD)[-1:],ltoa(FIELD_PWR)[-1:],ltoa(FIELD_R0)[-1:],ltoa(FIELD_DATA)[-3:])]

################################################################################
#
class RLY:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%5s%5s%4s%4s' % ('HFC', 'LFC', 'GC', 'LLS', 'RHS1', 'RLS1', 'FH1', 'FL1'),'%4s%4s%4s%4s%5s%5s%4s%4s' % ('---', '---', '---', '---', '----', '----', '---', '---')]

    @staticmethod
    def decode(RLY):

        FIELD_HFC = (RLY & SEG1.FPVI.RLY_HFC) >> SEG1.FPVI.RLY_HFC_OFFSET
        FIELD_LFC = (RLY & SEG1.FPVI.RLY_LFC) >> SEG1.FPVI.RLY_LFC_OFFSET
        FIELD_GC = (RLY & SEG1.FPVI.RLY_GC) >> SEG1.FPVI.RLY_GC_OFFSET
        FIELD_LLS = (RLY & SEG1.FPVI.RLY_LLS) >> SEG1.FPVI.RLY_LLS_OFFSET
        FIELD_RHS1 = (RLY & SEG1.FPVI.RLY_RHS1) >> SEG1.FPVI.RLY_RHS1_OFFSET
        FIELD_RLS1 = (RLY & SEG1.FPVI.RLY_RLS1) >> SEG1.FPVI.RLY_RLS1_OFFSET
        FIELD_FH1 = (RLY & SEG1.FPVI.RLY_FH1) >> SEG1.FPVI.RLY_FH1_OFFSET
        FIELD_FL1 = (RLY & SEG1.FPVI.RLY_FL1) >> SEG1.FPVI.RLY_FL1_OFFSET

        return ['%4s%4s%4s%4s%5s%5s%4s%4s' % (ltoa(FIELD_HFC)[-1:],ltoa(FIELD_LFC)[-1:],ltoa(FIELD_GC)[-1:],ltoa(FIELD_LLS)[-1:],ltoa(FIELD_RHS1)[-1:],ltoa(FIELD_RLS1)[-1:],ltoa(FIELD_FH1)[-1:],ltoa(FIELD_FL1)[-1:])]

################################################################################
#
class RLY_I_SHARE:

    @staticmethod
    def description():
        return ['%8s%8s%8s%8s%8s%8s%8s' % ('CH2MSTR', 'CH3MSTR', 'CH4MSTR', 'CH5MSTR', 'CH6MSTR', 'CH7MSTR', 'CH8MSTR'),'%8s%8s%8s%8s%8s%8s%8s' % ('-------', '-------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(RLY_I_SHARE):

        FIELD_CH2MSTR = (RLY_I_SHARE & SEG1.FPVI.RLY_I_SHARE_CH2MSTR) >> SEG1.FPVI.RLY_I_SHARE_CH2MSTR_OFFSET
        FIELD_CH3MSTR = (RLY_I_SHARE & SEG1.FPVI.RLY_I_SHARE_CH3MSTR) >> SEG1.FPVI.RLY_I_SHARE_CH3MSTR_OFFSET
        FIELD_CH4MSTR = (RLY_I_SHARE & SEG1.FPVI.RLY_I_SHARE_CH4MSTR) >> SEG1.FPVI.RLY_I_SHARE_CH4MSTR_OFFSET
        FIELD_CH5MSTR = (RLY_I_SHARE & SEG1.FPVI.RLY_I_SHARE_CH5MSTR) >> SEG1.FPVI.RLY_I_SHARE_CH5MSTR_OFFSET
        FIELD_CH6MSTR = (RLY_I_SHARE & SEG1.FPVI.RLY_I_SHARE_CH6MSTR) >> SEG1.FPVI.RLY_I_SHARE_CH6MSTR_OFFSET
        FIELD_CH7MSTR = (RLY_I_SHARE & SEG1.FPVI.RLY_I_SHARE_CH7MSTR) >> SEG1.FPVI.RLY_I_SHARE_CH7MSTR_OFFSET
        FIELD_CH8MSTR = (RLY_I_SHARE & SEG1.FPVI.RLY_I_SHARE_CH8MSTR) >> SEG1.FPVI.RLY_I_SHARE_CH8MSTR_OFFSET

        return ['%8s%8s%8s%8s%8s%8s%8s' % (ltoa(FIELD_CH2MSTR)[-1:],ltoa(FIELD_CH3MSTR)[-1:],ltoa(FIELD_CH4MSTR)[-1:],ltoa(FIELD_CH5MSTR)[-1:],ltoa(FIELD_CH6MSTR)[-1:],ltoa(FIELD_CH7MSTR)[-1:],ltoa(FIELD_CH8MSTR)[-1:])]

################################################################################
#
class RLY_I_SHARE_ERR:

    @staticmethod
    def description():
        return ['%12s%12s%12s%12s%12s%12s%12s%12s' % ('CH8MSTR_ERR', 'CH7MSTR_ERR', 'CH6MSTR_ERR', 'CH5MSTR_ERR', 'CH4MSTR_ERR', 'CH3MSTR_ERR', 'CH2MSTR_ERR', 'CH1MSTR_ERR'),'%12s%12s%12s%12s%12s%12s%12s%12s' % ('-----------', '-----------', '-----------', '-----------', '-----------', '-----------', '-----------', '-----------')]

    @staticmethod
    def decode(RLY_I_SHARE_ERR):

        FIELD_CH8MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH8MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH8MSTR_ERR_OFFSET
        FIELD_CH7MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH7MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH7MSTR_ERR_OFFSET
        FIELD_CH6MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH6MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH6MSTR_ERR_OFFSET
        FIELD_CH5MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH5MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH5MSTR_ERR_OFFSET
        FIELD_CH4MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH4MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH4MSTR_ERR_OFFSET
        FIELD_CH3MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH3MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH3MSTR_ERR_OFFSET
        FIELD_CH2MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH2MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH2MSTR_ERR_OFFSET
        FIELD_CH1MSTR_ERR = (RLY_I_SHARE_ERR & SEG1.FPVI.RLY_I_SHARE_ERR_CH1MSTR_ERR) >> SEG1.FPVI.RLY_I_SHARE_ERR_CH1MSTR_ERR_OFFSET

        return ['%12s%12s%12s%12s%12s%12s%12s%12s' % (ltoa(FIELD_CH8MSTR_ERR)[-1:],ltoa(FIELD_CH7MSTR_ERR)[-1:],ltoa(FIELD_CH6MSTR_ERR)[-1:],ltoa(FIELD_CH5MSTR_ERR)[-1:],ltoa(FIELD_CH4MSTR_ERR)[-1:],ltoa(FIELD_CH3MSTR_ERR)[-1:],ltoa(FIELD_CH2MSTR_ERR)[-1:],ltoa(FIELD_CH1MSTR_ERR)[-1:])]

################################################################################
#
class RLY_LFC_DELAY:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(RLY_LFC_DELAY):

        FIELD_VAL = (RLY_LFC_DELAY & SEG1.FPVI.RLY_LFC_DELAY_VAL) >> SEG1.FPVI.RLY_LFC_DELAY_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class RLY_LFC_DLY:

    @staticmethod
    def description():
        return ['%15s%15s' % ('RLY_LFC_DLY_ST', 'RLY_LFC_DLY_EN'),'%15s%15s' % ('--------------', '--------------')]

    @staticmethod
    def decode(RLY_LFC_DLY):

        FIELD_RLY_LFC_DLY_ST = (RLY_LFC_DLY & SEG1.FPVI.RLY_LFC_DLY_RLY_LFC_DLY_ST) >> SEG1.FPVI.RLY_LFC_DLY_RLY_LFC_DLY_ST_OFFSET
        FIELD_RLY_LFC_DLY_EN = (RLY_LFC_DLY & SEG1.FPVI.RLY_LFC_DLY_RLY_LFC_DLY_EN) >> SEG1.FPVI.RLY_LFC_DLY_RLY_LFC_DLY_EN_OFFSET

        return ['%15s%15s' % (ltoa(FIELD_RLY_LFC_DLY_ST)[-2:],ltoa(FIELD_RLY_LFC_DLY_EN)[-2:])]

################################################################################
#
class RSRC_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSRC_MSK):

        FIELD_DATA = (RSRC_MSK & SEG1.FPVI.RSRC_MSK_DATA) >> SEG1.FPVI.RSRC_MSK_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class RSRC_MSK_P:

    @staticmethod
    def description():
        return ['%14s%14s%5s%4s%4s' % ('SBUS_LFSR_SPD', 'SBUS_LFSR_ERR', 'MAXR', 'CLR', 'ADR'),'%14s%14s%5s%4s%4s' % ('-------------', '-------------', '----', '---', '---')]

    @staticmethod
    def decode(RSRC_MSK_P):

        FIELD_SBUS_LFSR_SPD = (RSRC_MSK_P & SEG1.FPVI.RSRC_MSK_P_SBUS_LFSR_SPD) >> SEG1.FPVI.RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET
        FIELD_SBUS_LFSR_ERR = (RSRC_MSK_P & SEG1.FPVI.RSRC_MSK_P_SBUS_LFSR_ERR) >> SEG1.FPVI.RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET
        FIELD_MAXR = (RSRC_MSK_P & SEG1.FPVI.RSRC_MSK_P_MAXR) >> SEG1.FPVI.RSRC_MSK_P_MAXR_OFFSET
        FIELD_CLR = (RSRC_MSK_P & SEG1.FPVI.RSRC_MSK_P_CLR) >> SEG1.FPVI.RSRC_MSK_P_CLR_OFFSET
        FIELD_ADR = (RSRC_MSK_P & SEG1.FPVI.RSRC_MSK_P_ADR) >> SEG1.FPVI.RSRC_MSK_P_ADR_OFFSET

        return ['%14s%14s%5s%4s%4s' % (ltoa(FIELD_SBUS_LFSR_SPD)[-1:],ltoa(FIELD_SBUS_LFSR_ERR)[-1:],ltoa(FIELD_MAXR)[-3:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class SBSLV_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(SBSLV_REV):

        FIELD_MAJOR = (SBSLV_REV & SEG1.FPVI.SBSLV_REV_MAJOR) >> SEG1.FPVI.SBSLV_REV_MAJOR_OFFSET
        FIELD_MINOR = (SBSLV_REV & SEG1.FPVI.SBSLV_REV_MINOR) >> SEG1.FPVI.SBSLV_REV_MINOR_OFFSET
        FIELD_REV = (SBSLV_REV & SEG1.FPVI.SBSLV_REV_REV) >> SEG1.FPVI.SBSLV_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class SBUS_CTL:

    @staticmethod
    def description():
        return ['%4s%8s%7s%7s%5s%4s' % ('RST', 'REFRATE', 'ST_DSQ', 'ST_STP', 'EEVL', 'TMO'),'%4s%8s%7s%7s%5s%4s' % ('---', '-------', '------', '------', '----', '---')]

    @staticmethod
    def decode(SBUS_CTL):

        FIELD_RST = (SBUS_CTL & SEG1.CPIN.SBUS_CTL_RST) >> SEG1.CPIN.SBUS_CTL_RST_OFFSET
        FIELD_REFRATE = (SBUS_CTL & SEG1.CPIN.SBUS_CTL_REFRATE) >> SEG1.CPIN.SBUS_CTL_REFRATE_OFFSET
        FIELD_ST_DSQ = (SBUS_CTL & SEG1.CPIN.SBUS_CTL_ST_DSQ) >> SEG1.CPIN.SBUS_CTL_ST_DSQ_OFFSET
        FIELD_ST_STP = (SBUS_CTL & SEG1.CPIN.SBUS_CTL_ST_STP) >> SEG1.CPIN.SBUS_CTL_ST_STP_OFFSET
        FIELD_EEVL = (SBUS_CTL & SEG1.CPIN.SBUS_CTL_EEVL) >> SEG1.CPIN.SBUS_CTL_EEVL_OFFSET
        FIELD_TMO = (SBUS_CTL & SEG1.CPIN.SBUS_CTL_TMO) >> SEG1.CPIN.SBUS_CTL_TMO_OFFSET

        return ['%4s%8s%7s%7s%5s%4s' % (ltoa(FIELD_RST)[-1:],ltoa(FIELD_REFRATE)[-1:],ltoa(FIELD_ST_DSQ)[-1:],ltoa(FIELD_ST_STP)[-1:],ltoa(FIELD_EEVL)[-1:],ltoa(FIELD_TMO)[-2:])]

################################################################################
#
class SBUS_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSR):

        FIELD_SEED = (SBUS_LFSR & SEG1.FPVI.SBUS_LFSR_SEED) >> SEG1.FPVI.SBUS_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SBUS_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSRU):

        FIELD_SEED = (SBUS_LFSRU & SEG1.FPVI.SBUS_LFSRU_SEED) >> SEG1.FPVI.SBUS_LFSRU_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SBUS_STAT:

    @staticmethod
    def description():
        return ['%7s%4s%5s%6s%7s%7s%6s%6s%9s%7s' % ('CMQ_ST', 'REF', 'RATE', 'RD_TO', 'SB_ERR', 'SB_HLD', 'P0_TO', 'SB_TO', 'LFSR_ERR', 'SB_OFF'),'%7s%4s%5s%6s%7s%7s%6s%6s%9s%7s' % ('------', '---', '----', '-----', '------', '------', '-----', '-----', '--------', '------')]

    @staticmethod
    def decode(SBUS_STAT):

        FIELD_CMQ_ST = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_CMQ_ST) >> SEG1.CPIN.SBUS_STAT_CMQ_ST_OFFSET
        FIELD_REF = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_REF) >> SEG1.CPIN.SBUS_STAT_REF_OFFSET
        FIELD_RATE = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_RATE) >> SEG1.CPIN.SBUS_STAT_RATE_OFFSET
        FIELD_RD_TO = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_RD_TO) >> SEG1.CPIN.SBUS_STAT_RD_TO_OFFSET
        FIELD_SB_ERR = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_SB_ERR) >> SEG1.CPIN.SBUS_STAT_SB_ERR_OFFSET
        FIELD_SB_HLD = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_SB_HLD) >> SEG1.CPIN.SBUS_STAT_SB_HLD_OFFSET
        FIELD_P0_TO = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_P0_TO) >> SEG1.CPIN.SBUS_STAT_P0_TO_OFFSET
        FIELD_SB_TO = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_SB_TO) >> SEG1.CPIN.SBUS_STAT_SB_TO_OFFSET
        FIELD_LFSR_ERR = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_LFSR_ERR) >> SEG1.CPIN.SBUS_STAT_LFSR_ERR_OFFSET
        FIELD_SB_OFF = (SBUS_STAT & SEG1.CPIN.SBUS_STAT_SB_OFF) >> SEG1.CPIN.SBUS_STAT_SB_OFF_OFFSET

        return ['%7s%4s%5s%6s%7s%7s%6s%6s%9s%7s' % (ltoa(FIELD_CMQ_ST)[-1:],ltoa(FIELD_REF)[-1:],ltoa(FIELD_RATE)[-1:],ltoa(FIELD_RD_TO)[-1:],ltoa(FIELD_SB_ERR)[-1:],ltoa(FIELD_SB_HLD)[-1:],ltoa(FIELD_P0_TO)[-1:],ltoa(FIELD_SB_TO)[-1:],ltoa(FIELD_LFSR_ERR)[-1:],ltoa(FIELD_SB_OFF)[-1:])]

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

        FIELD_B3 = (SEG_DIAG & SEG1.CPIN.SEG_DIAG_B3) >> SEG1.CPIN.SEG_DIAG_B3_OFFSET
        FIELD_B2 = (SEG_DIAG & SEG1.CPIN.SEG_DIAG_B2) >> SEG1.CPIN.SEG_DIAG_B2_OFFSET
        FIELD_B1 = (SEG_DIAG & SEG1.CPIN.SEG_DIAG_B1) >> SEG1.CPIN.SEG_DIAG_B1_OFFSET
        FIELD_N1 = (SEG_DIAG & SEG1.CPIN.SEG_DIAG_N1) >> SEG1.CPIN.SEG_DIAG_N1_OFFSET
        FIELD_N0 = (SEG_DIAG & SEG1.CPIN.SEG_DIAG_N0) >> SEG1.CPIN.SEG_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class SEG_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SEG_LFSR):

        FIELD_SEED = (SEG_LFSR & SEG1.CPIN.SEG_LFSR_SEED) >> SEG1.CPIN.SEG_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SEG_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SEG_LFSRU):

        FIELD_SEED = (SEG_LFSRU & SEG1.CPIN.SEG_LFSRU_SEED) >> SEG1.CPIN.SEG_LFSRU_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SEG_STATL:

    @staticmethod
    def description():
        return ['%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % ('PBITS', 'STL_STP', 'STL_DSQ', 'DMA_ERR', 'DMA_BUSY', 'STP_ERR', 'STP_BUSY', 'SEG_ERR', 'SGB_OFF', 'DSQ_ERR', 'DSQ_BUSY', 'MF_DATA', 'DAC_NZ'),'%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % ('-----', '-------', '-------', '-------', '--------', '-------', '--------', '-------', '-------', '-------', '--------', '-------', '------')]

    @staticmethod
    def decode(SEG_STATL):

        FIELD_PBITS = (SEG_STATL & SEG1.CPIN.SEG_STATL_PBITS) >> SEG1.CPIN.SEG_STATL_PBITS_OFFSET
        FIELD_STL_STP = (SEG_STATL & SEG1.CPIN.SEG_STATL_STL_STP) >> SEG1.CPIN.SEG_STATL_STL_STP_OFFSET
        FIELD_STL_DSQ = (SEG_STATL & SEG1.CPIN.SEG_STATL_STL_DSQ) >> SEG1.CPIN.SEG_STATL_STL_DSQ_OFFSET
        FIELD_DMA_ERR = (SEG_STATL & SEG1.CPIN.SEG_STATL_DMA_ERR) >> SEG1.CPIN.SEG_STATL_DMA_ERR_OFFSET
        FIELD_DMA_BUSY = (SEG_STATL & SEG1.CPIN.SEG_STATL_DMA_BUSY) >> SEG1.CPIN.SEG_STATL_DMA_BUSY_OFFSET
        FIELD_STP_ERR = (SEG_STATL & SEG1.CPIN.SEG_STATL_STP_ERR) >> SEG1.CPIN.SEG_STATL_STP_ERR_OFFSET
        FIELD_STP_BUSY = (SEG_STATL & SEG1.CPIN.SEG_STATL_STP_BUSY) >> SEG1.CPIN.SEG_STATL_STP_BUSY_OFFSET
        FIELD_SEG_ERR = (SEG_STATL & SEG1.CPIN.SEG_STATL_SEG_ERR) >> SEG1.CPIN.SEG_STATL_SEG_ERR_OFFSET
        FIELD_SGB_OFF = (SEG_STATL & SEG1.CPIN.SEG_STATL_SGB_OFF) >> SEG1.CPIN.SEG_STATL_SGB_OFF_OFFSET
        FIELD_DSQ_ERR = (SEG_STATL & SEG1.CPIN.SEG_STATL_DSQ_ERR) >> SEG1.CPIN.SEG_STATL_DSQ_ERR_OFFSET
        FIELD_DSQ_BUSY = (SEG_STATL & SEG1.CPIN.SEG_STATL_DSQ_BUSY) >> SEG1.CPIN.SEG_STATL_DSQ_BUSY_OFFSET
        FIELD_MF_DATA = (SEG_STATL & SEG1.CPIN.SEG_STATL_MF_DATA) >> SEG1.CPIN.SEG_STATL_MF_DATA_OFFSET
        FIELD_DAC_NZ = (SEG_STATL & SEG1.CPIN.SEG_STATL_DAC_NZ) >> SEG1.CPIN.SEG_STATL_DAC_NZ_OFFSET

        return ['%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % (ltoa(FIELD_PBITS)[-4:],ltoa(FIELD_STL_STP)[-1:],ltoa(FIELD_STL_DSQ)[-1:],ltoa(FIELD_DMA_ERR)[-1:],ltoa(FIELD_DMA_BUSY)[-1:],ltoa(FIELD_STP_ERR)[-1:],ltoa(FIELD_STP_BUSY)[-1:],ltoa(FIELD_SEG_ERR)[-1:],ltoa(FIELD_SGB_OFF)[-1:],ltoa(FIELD_DSQ_ERR)[-1:],ltoa(FIELD_DSQ_BUSY)[-1:],ltoa(FIELD_MF_DATA)[-1:],ltoa(FIELD_DAC_NZ)[-1:])]

################################################################################
#
class SEG_STATU:

    @staticmethod
    def description():
        return ['%4s%7s' % ('TAG', 'PBITS'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(SEG_STATU):

        FIELD_TAG = (SEG_STATU & SEG1.CPIN.SEG_STATU_TAG) >> SEG1.CPIN.SEG_STATU_TAG_OFFSET
        FIELD_PBITS = (SEG_STATU & SEG1.CPIN.SEG_STATU_PBITS) >> SEG1.CPIN.SEG_STATU_PBITS_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_TAG)[-2:],ltoa(FIELD_PBITS)[-6:])]

################################################################################
#
class SHADOW_REG:

    @staticmethod
    def description():
        return ['%11s' % ('RLY_MOD_IN',),'%11s' % ('----------',)]

    @staticmethod
    def decode(SHADOW_REG):

        FIELD_RLY_MOD_IN = (SHADOW_REG & SEG1.FPVI.SHADOW_REG_RLY_MOD_IN) >> SEG1.FPVI.SHADOW_REG_RLY_MOD_IN_OFFSET

        return ['%11s' % (ltoa(FIELD_RLY_MOD_IN)[-2:])]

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
        return ['%9s%9s%11s%13s%12s%14s%13s%9s' % ('MEAS_ERR', 'ADC_BUSY', 'AWG_TR_ERR', 'AWG_CTL_BUSY', 'CH_CTL_BUSY', 'RAIL_DAC_BUSY', 'CHANMSTR_ERR', 'SYS_BUSY'),'%9s%9s%11s%13s%12s%14s%13s%9s' % ('--------', '--------', '----------', '------------', '-----------', '-------------', '------------', '--------')]

    @staticmethod
    def decode(STATUS):

        FIELD_MEAS_ERR = (STATUS & SEG1.FPVI.STATUS_MEAS_ERR) >> SEG1.FPVI.STATUS_MEAS_ERR_OFFSET
        FIELD_ADC_BUSY = (STATUS & SEG1.FPVI.STATUS_ADC_BUSY) >> SEG1.FPVI.STATUS_ADC_BUSY_OFFSET
        FIELD_AWG_TR_ERR = (STATUS & SEG1.FPVI.STATUS_AWG_TR_ERR) >> SEG1.FPVI.STATUS_AWG_TR_ERR_OFFSET
        FIELD_AWG_CTL_BUSY = (STATUS & SEG1.FPVI.STATUS_AWG_CTL_BUSY) >> SEG1.FPVI.STATUS_AWG_CTL_BUSY_OFFSET
        FIELD_CH_CTL_BUSY = (STATUS & SEG1.FPVI.STATUS_CH_CTL_BUSY) >> SEG1.FPVI.STATUS_CH_CTL_BUSY_OFFSET
        FIELD_RAIL_DAC_BUSY = (STATUS & SEG1.FPVI.STATUS_RAIL_DAC_BUSY) >> SEG1.FPVI.STATUS_RAIL_DAC_BUSY_OFFSET
        FIELD_CHANMSTR_ERR = (STATUS & SEG1.FPVI.STATUS_CHANMSTR_ERR) >> SEG1.FPVI.STATUS_CHANMSTR_ERR_OFFSET
        FIELD_SYS_BUSY = (STATUS & SEG1.FPVI.STATUS_SYS_BUSY) >> SEG1.FPVI.STATUS_SYS_BUSY_OFFSET

        return ['%9s%9s%11s%13s%12s%14s%13s%9s' % (ltoa(FIELD_MEAS_ERR)[-1:],ltoa(FIELD_ADC_BUSY)[-2:],ltoa(FIELD_AWG_TR_ERR)[-1:],ltoa(FIELD_AWG_CTL_BUSY)[-1:],ltoa(FIELD_CH_CTL_BUSY)[-1:],ltoa(FIELD_RAIL_DAC_BUSY)[-1:],ltoa(FIELD_CHANMSTR_ERR)[-1:],ltoa(FIELD_SYS_BUSY)[-1:])]

################################################################################
#
class STP_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%4s%4s' % ('CPOS', 'BSY', 'RD_ERR', 'P0_ERR', 'SQ_ERR', 'EN', 'TSZ'),'%5s%4s%7s%7s%7s%4s%4s' % ('----', '---', '------', '------', '------', '---', '---')]

    @staticmethod
    def decode(STP_CSR):

        FIELD_CPOS = (STP_CSR & SEG1.CPIN.STP_CSR_CPOS) >> SEG1.CPIN.STP_CSR_CPOS_OFFSET
        FIELD_BSY = (STP_CSR & SEG1.CPIN.STP_CSR_BSY) >> SEG1.CPIN.STP_CSR_BSY_OFFSET
        FIELD_RD_ERR = (STP_CSR & SEG1.CPIN.STP_CSR_RD_ERR) >> SEG1.CPIN.STP_CSR_RD_ERR_OFFSET
        FIELD_P0_ERR = (STP_CSR & SEG1.CPIN.STP_CSR_P0_ERR) >> SEG1.CPIN.STP_CSR_P0_ERR_OFFSET
        FIELD_SQ_ERR = (STP_CSR & SEG1.CPIN.STP_CSR_SQ_ERR) >> SEG1.CPIN.STP_CSR_SQ_ERR_OFFSET
        FIELD_EN = (STP_CSR & SEG1.CPIN.STP_CSR_EN) >> SEG1.CPIN.STP_CSR_EN_OFFSET
        FIELD_TSZ = (STP_CSR & SEG1.CPIN.STP_CSR_TSZ) >> SEG1.CPIN.STP_CSR_TSZ_OFFSET

        return ['%5s%4s%7s%7s%7s%4s%4s' % (ltoa(FIELD_CPOS)[-2:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_P0_ERR)[-1:],ltoa(FIELD_SQ_ERR)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_TSZ)[-2:])]

################################################################################
#
class STP_INSTR:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(STP_INSTR):

        FIELD_DAT = (STP_INSTR & SEG1.CPIN.STP_INSTR_DAT) >> SEG1.CPIN.STP_INSTR_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class STP_INSTR_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(STP_INSTR_P):

        FIELD_ADR = (STP_INSTR_P & SEG1.CPIN.STP_INSTR_P_ADR) >> SEG1.CPIN.STP_INSTR_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class TAGDELAY:

    @staticmethod
    def description():
        return ['%4s%7s' % ('TAG', 'DLY'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(TAGDELAY):

        FIELD_TAG = (TAGDELAY & SEG1.CPIN.TAGDELAY_TAG) >> SEG1.CPIN.TAGDELAY_TAG_OFFSET
        FIELD_DLY = (TAGDELAY & SEG1.CPIN.TAGDELAY_DLY) >> SEG1.CPIN.TAGDELAY_DLY_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_TAG)[-2:],ltoa(FIELD_DLY)[-6:])]

################################################################################
#
class XMISC:

    @staticmethod
    def description():
        return ['%14s%14s%12s%9s%6s%8s%7s%5s%7s%12s%10s%10s%13s%16s%6s' % ('CKR_SB2_50REF', 'CKR_SB1_50REF', 'DUT_SITE_ON', 'HVAUTHZD', 'PROGB', 'JTAGSEL', 'JTAGEN', 'ARST', 'RSTSBB', 'STRAP_CPIXP', 'STRAP_BUS', 'STRAP_FX2', 'HVAUTHZD_OVR', 'DUT_SITE_ON_OVR', 'CLKON'),'%14s%14s%12s%9s%6s%8s%7s%5s%7s%12s%10s%10s%13s%16s%6s' % ('-------------', '-------------', '-----------', '--------', '-----', '-------', '------', '----', '------', '-----------', '---------', '---------', '------------', '---------------', '-----')]

    @staticmethod
    def decode(XMISC):

        FIELD_CKR_SB2_50REF = (XMISC & SEG1.CPINX.XMISC_CKR_SB2_50REF) >> SEG1.CPINX.XMISC_CKR_SB2_50REF_OFFSET
        FIELD_CKR_SB1_50REF = (XMISC & SEG1.CPINX.XMISC_CKR_SB1_50REF) >> SEG1.CPINX.XMISC_CKR_SB1_50REF_OFFSET
        FIELD_DUT_SITE_ON = (XMISC & SEG1.CPINX.XMISC_DUT_SITE_ON) >> SEG1.CPINX.XMISC_DUT_SITE_ON_OFFSET
        FIELD_HVAUTHZD = (XMISC & SEG1.CPINX.XMISC_HVAUTHZD) >> SEG1.CPINX.XMISC_HVAUTHZD_OFFSET
        FIELD_PROGB = (XMISC & SEG1.CPINX.XMISC_PROGB) >> SEG1.CPINX.XMISC_PROGB_OFFSET
        FIELD_JTAGSEL = (XMISC & SEG1.CPINX.XMISC_JTAGSEL) >> SEG1.CPINX.XMISC_JTAGSEL_OFFSET
        FIELD_JTAGEN = (XMISC & SEG1.CPINX.XMISC_JTAGEN) >> SEG1.CPINX.XMISC_JTAGEN_OFFSET
        FIELD_ARST = (XMISC & SEG1.CPINX.XMISC_ARST) >> SEG1.CPINX.XMISC_ARST_OFFSET
        FIELD_RSTSBB = (XMISC & SEG1.CPINX.XMISC_RSTSBB) >> SEG1.CPINX.XMISC_RSTSBB_OFFSET
        FIELD_STRAP_CPIXP = (XMISC & SEG1.CPINX.XMISC_STRAP_CPIXP) >> SEG1.CPINX.XMISC_STRAP_CPIXP_OFFSET
        FIELD_STRAP_BUS = (XMISC & SEG1.CPINX.XMISC_STRAP_BUS) >> SEG1.CPINX.XMISC_STRAP_BUS_OFFSET
        FIELD_STRAP_FX2 = (XMISC & SEG1.CPINX.XMISC_STRAP_FX2) >> SEG1.CPINX.XMISC_STRAP_FX2_OFFSET
        FIELD_HVAUTHZD_OVR = (XMISC & SEG1.CPINX.XMISC_HVAUTHZD_OVR) >> SEG1.CPINX.XMISC_HVAUTHZD_OVR_OFFSET
        FIELD_DUT_SITE_ON_OVR = (XMISC & SEG1.CPINX.XMISC_DUT_SITE_ON_OVR) >> SEG1.CPINX.XMISC_DUT_SITE_ON_OVR_OFFSET
        FIELD_CLKON = (XMISC & SEG1.CPINX.XMISC_CLKON) >> SEG1.CPINX.XMISC_CLKON_OFFSET

        return ['%14s%14s%12s%9s%6s%8s%7s%5s%7s%12s%10s%10s%13s%16s%6s' % (ltoa(FIELD_CKR_SB2_50REF)[-1:],ltoa(FIELD_CKR_SB1_50REF)[-1:],ltoa(FIELD_DUT_SITE_ON)[-1:],ltoa(FIELD_HVAUTHZD)[-1:],ltoa(FIELD_PROGB)[-1:],ltoa(FIELD_JTAGSEL)[-1:],ltoa(FIELD_JTAGEN)[-1:],ltoa(FIELD_ARST)[-1:],ltoa(FIELD_RSTSBB)[-1:],ltoa(FIELD_STRAP_CPIXP)[-1:],ltoa(FIELD_STRAP_BUS)[-1:],ltoa(FIELD_STRAP_FX2)[-1:],ltoa(FIELD_HVAUTHZD_OVR)[-1:],ltoa(FIELD_DUT_SITE_ON_OVR)[-1:],ltoa(FIELD_CLKON)[-1:])]

#################################################################################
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
registry['decoders']['generic']['DBG_ANY_REG']     = DBG_ANY_REG.description, DBG_ANY_REG.decode
registry['decoders']['generic']['DBG_AWG_OUTPUT']  = DBG_AWG_OUTPUT.description, DBG_AWG_OUTPUT.decode
registry['decoders']['generic']['DBG_AWG_STATE']   = DBG_AWG_STATE.description, DBG_AWG_STATE.decode
registry['decoders']['generic']['DBG_CH_FIFO']     = DBG_CH_FIFO.description, DBG_CH_FIFO.decode
registry['decoders']['generic']['DBG_CH_TEST_REG'] = DBG_CH_TEST_REG.description, DBG_CH_TEST_REG.decode
registry['decoders']['generic']['DBG_INFO_CHK']    = DBG_INFO_CHK.description, DBG_INFO_CHK.decode
registry['decoders']['generic']['DBG_TEST_REG']    = DBG_TEST_REG.description, DBG_TEST_REG.decode
registry['decoders']['generic']['DCSYNC_CLK']      = DCSYNC_CLK.description, DCSYNC_CLK.decode
registry['decoders']['generic']['DCSYNC_CLK2']     = DCSYNC_CLK2.description, DCSYNC_CLK2.decode
registry['decoders']['generic']['DEBUG_RD_FRAME']  = DEBUG_RD_FRAME.description, DEBUG_RD_FRAME.decode
registry['decoders']['generic']['DEBUG_WR_FRAME']  = DEBUG_WR_FRAME.description, DEBUG_WR_FRAME.decode
registry['decoders']['generic']['DMA_CPUL']        = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']        = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']         = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DSQ_BASE']        = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']         = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']        = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']         = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']       = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']       = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']     = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']        = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['EVDSQ']           = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVGEN']           = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']           = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']          = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']          = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['EVTRG_DLY']       = EVTRG_DLY.description, EVTRG_DLY.decode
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
registry['decoders']['generic']['JTAG_CSR']        = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']        = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']        = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']         = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['MEAS_ACCU']       = MEAS_ACCU.description, MEAS_ACCU.decode
registry['decoders']['generic']['MEAS_ACCU_P']     = MEAS_ACCU_P.description, MEAS_ACCU_P.decode
registry['decoders']['generic']['MEAS_GATE']       = MEAS_GATE.description, MEAS_GATE.decode
registry['decoders']['generic']['MEAS_STAT']       = MEAS_STAT.description, MEAS_STAT.decode
registry['decoders']['generic']['MIR_CPUL']        = MIR_CPUL.description, MIR_CPUL.decode
registry['decoders']['generic']['MIR_CPUU']        = MIR_CPUU.description, MIR_CPUU.decode
registry['decoders']['generic']['MSMPL_REQ']       = MSMPL_REQ.description, MSMPL_REQ.decode
registry['decoders']['generic']['RAIL_MISC']       = RAIL_MISC.description, RAIL_MISC.decode
registry['decoders']['generic']['RDAC_DATA']       = RDAC_DATA.description, RDAC_DATA.decode
registry['decoders']['generic']['RLY']             = RLY.description, RLY.decode
registry['decoders']['generic']['RLY_I_SHARE']     = RLY_I_SHARE.description, RLY_I_SHARE.decode
registry['decoders']['generic']['RLY_I_SHARE_ERR'] = RLY_I_SHARE_ERR.description, RLY_I_SHARE_ERR.decode
registry['decoders']['generic']['RLY_LFC_DELAY']   = RLY_LFC_DELAY.description, RLY_LFC_DELAY.decode
registry['decoders']['generic']['RLY_LFC_DLY']     = RLY_LFC_DLY.description, RLY_LFC_DLY.decode
registry['decoders']['generic']['RSRC_MSK']        = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']      = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['SBSLV_REV']       = SBSLV_REV.description, SBSLV_REV.decode
registry['decoders']['generic']['SBUS_CTL']        = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']       = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']      = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']       = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG0_CTL']        = SEG0_CTL.description, SEG0_CTL.decode
registry['decoders']['generic']['SEG0_STATL']      = SEG0_STATL.description, SEG0_STATL.decode
registry['decoders']['generic']['SEG0_STATU']      = SEG0_STATU.description, SEG0_STATU.decode
registry['decoders']['generic']['SEG_DIAG']        = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']        = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']       = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']       = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']       = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SHADOW_REG']      = SHADOW_REG.description, SHADOW_REG.decode
registry['decoders']['generic']['SPI_CSR']         = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']          = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']      = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']          = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['STATUS']          = STATUS.description, STATUS.decode
registry['decoders']['generic']['STP_CSR']         = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']       = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']     = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['TAGDELAY']        = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['XMISC']           = XMISC.description, XMISC.decode
