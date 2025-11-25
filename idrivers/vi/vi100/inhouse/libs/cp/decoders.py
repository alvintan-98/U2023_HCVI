#!/usr/bin/python3
#Fri Jun 27 19:28:23 2025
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

        FIELD_TIMEOUT = (ACT_SETTLE & SEG1.VIC.ACT_SETTLE_TIMEOUT) >> SEG1.VIC.ACT_SETTLE_TIMEOUT_OFFSET
        FIELD_VAL = (ACT_SETTLE & SEG1.VIC.ACT_SETTLE_VAL) >> SEG1.VIC.ACT_SETTLE_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_TIMEOUT)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AWG_CSR:

    @staticmethod
    def description():
        return ['%4s%6s%7s%5s%13s%4s%5s%7s%4s%4s' % ('DBG', 'PRIME', 'TR_ERR', 'BUSY', 'NUM_LOOPS_EN', 'TR', 'TYPE', 'TR_SRC', 'ARM', 'RUN'),'%4s%6s%7s%5s%13s%4s%5s%7s%4s%4s' % ('---', '-----', '------', '----', '------------', '---', '----', '------', '---', '---')]

    @staticmethod
    def decode(AWG_CSR):

        FIELD_DBG = (AWG_CSR & SEG1.VIC.AWG_CSR_DBG) >> SEG1.VIC.AWG_CSR_DBG_OFFSET
        FIELD_PRIME = (AWG_CSR & SEG1.VIC.AWG_CSR_PRIME) >> SEG1.VIC.AWG_CSR_PRIME_OFFSET
        FIELD_TR_ERR = (AWG_CSR & SEG1.VIC.AWG_CSR_TR_ERR) >> SEG1.VIC.AWG_CSR_TR_ERR_OFFSET
        FIELD_BUSY = (AWG_CSR & SEG1.VIC.AWG_CSR_BUSY) >> SEG1.VIC.AWG_CSR_BUSY_OFFSET
        FIELD_NUM_LOOPS_EN = (AWG_CSR & SEG1.VIC.AWG_CSR_NUM_LOOPS_EN) >> SEG1.VIC.AWG_CSR_NUM_LOOPS_EN_OFFSET
        FIELD_TR = (AWG_CSR & SEG1.VIC.AWG_CSR_TR) >> SEG1.VIC.AWG_CSR_TR_OFFSET
        FIELD_TYPE = (AWG_CSR & SEG1.VIC.AWG_CSR_TYPE) >> SEG1.VIC.AWG_CSR_TYPE_OFFSET
        FIELD_TR_SRC = (AWG_CSR & SEG1.VIC.AWG_CSR_TR_SRC) >> SEG1.VIC.AWG_CSR_TR_SRC_OFFSET
        FIELD_ARM = (AWG_CSR & SEG1.VIC.AWG_CSR_ARM) >> SEG1.VIC.AWG_CSR_ARM_OFFSET
        FIELD_RUN = (AWG_CSR & SEG1.VIC.AWG_CSR_RUN) >> SEG1.VIC.AWG_CSR_RUN_OFFSET

        return ['%4s%6s%7s%5s%13s%4s%5s%7s%4s%4s' % (ltoa(FIELD_DBG)[-3:],ltoa(FIELD_PRIME)[-1:],ltoa(FIELD_TR_ERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_NUM_LOOPS_EN)[-1:],ltoa(FIELD_TR)[-1:],ltoa(FIELD_TYPE)[-1:],ltoa(FIELD_TR_SRC)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_RUN)[-1:])]

################################################################################
#
class AWG_END:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_END):

        FIELD_VAL = (AWG_END & SEG1.VIC.AWG_END_VAL) >> SEG1.VIC.AWG_END_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class AWG_NUM_LOOPS:

    @staticmethod
    def description():
        return ['%6s' % ('LOOPS',),'%6s' % ('-----',)]

    @staticmethod
    def decode(AWG_NUM_LOOPS):

        FIELD_LOOPS = (AWG_NUM_LOOPS & SEG1.VIC.AWG_NUM_LOOPS_LOOPS) >> SEG1.VIC.AWG_NUM_LOOPS_LOOPS_OFFSET

        return ['%6s' % (ltoa(FIELD_LOOPS)[-5:])]

################################################################################
#
class AWG_NUM_POINTS:

    @staticmethod
    def description():
        return ['%7s' % ('POINTS',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_NUM_POINTS):

        FIELD_POINTS = (AWG_NUM_POINTS & SEG1.VIC.AWG_NUM_POINTS_POINTS) >> SEG1.VIC.AWG_NUM_POINTS_POINTS_OFFSET

        return ['%7s' % (ltoa(FIELD_POINTS)[-5:])]

################################################################################
#
class AWG_START:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_START):

        FIELD_VAL = (AWG_START & SEG1.VIC.AWG_START_VAL) >> SEG1.VIC.AWG_START_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class AWG_STEP_SZ:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(AWG_STEP_SZ):

        FIELD_VAL = (AWG_STEP_SZ & SEG1.VIC.AWG_STEP_SZ_VAL) >> SEG1.VIC.AWG_STEP_SZ_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class AWG_TRG_TIMER:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(AWG_TRG_TIMER):

        FIELD_VAL = (AWG_TRG_TIMER & SEG1.VIC.AWG_TRG_TIMER_VAL) >> SEG1.VIC.AWG_TRG_TIMER_VAL_OFFSET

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
class CH_MAX:

    @staticmethod
    def description():
        return ['%11s%10s%6s' % ('FIXED_RAIL', 'EN100_AMP', 'POWER'),'%11s%10s%6s' % ('----------', '---------', '-----')]

    @staticmethod
    def decode(CH_MAX):

        FIELD_FIXED_RAIL = (CH_MAX & SEG1.VIC.CH_MAX_FIXED_RAIL) >> SEG1.VIC.CH_MAX_FIXED_RAIL_OFFSET
        FIELD_EN100_AMP = (CH_MAX & SEG1.VIC.CH_MAX_EN100_AMP) >> SEG1.VIC.CH_MAX_EN100_AMP_OFFSET
        FIELD_POWER = (CH_MAX & SEG1.VIC.CH_MAX_POWER) >> SEG1.VIC.CH_MAX_POWER_OFFSET

        return ['%11s%10s%6s' % (ltoa(FIELD_FIXED_RAIL)[-1:],ltoa(FIELD_EN100_AMP)[-3:],ltoa(FIELD_POWER)[-3:])]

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

        FIELD_CALDAT = (COEFF_CAL & SEG1.VIC.COEFF_CAL_CALDAT) >> SEG1.VIC.COEFF_CAL_CALDAT_OFFSET

        return ['%7s' % (ltoa(FIELD_CALDAT)[-5:])]

################################################################################
#
class COEFF_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(COEFF_CAL_P):

        FIELD_PTR = (COEFF_CAL_P & SEG1.VIC.COEFF_CAL_P_PTR) >> SEG1.VIC.COEFF_CAL_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-3:])]

################################################################################
#
class CONNECT_CSR:

    @staticmethod
    def description():
        return ['%8s%8s%7s%11s' % ('CON_BSY', 'CON_FSM', 'PS_DLY', 'POWER_SAVE'),'%8s%8s%7s%11s' % ('-------', '-------', '------', '----------')]

    @staticmethod
    def decode(CONNECT_CSR):

        FIELD_CON_BSY = (CONNECT_CSR & SEG1.VIC.CONNECT_CSR_CON_BSY) >> SEG1.VIC.CONNECT_CSR_CON_BSY_OFFSET
        FIELD_CON_FSM = (CONNECT_CSR & SEG1.VIC.CONNECT_CSR_CON_FSM) >> SEG1.VIC.CONNECT_CSR_CON_FSM_OFFSET
        FIELD_PS_DLY = (CONNECT_CSR & SEG1.VIC.CONNECT_CSR_PS_DLY) >> SEG1.VIC.CONNECT_CSR_PS_DLY_OFFSET
        FIELD_POWER_SAVE = (CONNECT_CSR & SEG1.VIC.CONNECT_CSR_POWER_SAVE) >> SEG1.VIC.CONNECT_CSR_POWER_SAVE_OFFSET

        return ['%8s%8s%7s%11s' % (ltoa(FIELD_CON_BSY)[-1:],ltoa(FIELD_CON_FSM)[-2:],ltoa(FIELD_PS_DLY)[-2:],ltoa(FIELD_POWER_SAVE)[-1:])]

################################################################################
#
class CONVERTER_STAT:

    @staticmethod
    def description():
        return ['%9s%9s%12s' % ('CDAC_BSY', 'FDAC_BSY', 'MVD_ADC_BSY'),'%9s%9s%12s' % ('--------', '--------', '-----------')]

    @staticmethod
    def decode(CONVERTER_STAT):

        FIELD_CDAC_BSY = (CONVERTER_STAT & SEG1.VIC.CONVERTER_STAT_CDAC_BSY) >> SEG1.VIC.CONVERTER_STAT_CDAC_BSY_OFFSET
        FIELD_FDAC_BSY = (CONVERTER_STAT & SEG1.VIC.CONVERTER_STAT_FDAC_BSY) >> SEG1.VIC.CONVERTER_STAT_FDAC_BSY_OFFSET
        FIELD_MVD_ADC_BSY = (CONVERTER_STAT & SEG1.VIC.CONVERTER_STAT_MVD_ADC_BSY) >> SEG1.VIC.CONVERTER_STAT_MVD_ADC_BSY_OFFSET

        return ['%9s%9s%12s' % (ltoa(FIELD_CDAC_BSY)[-1:],ltoa(FIELD_FDAC_BSY)[-1:],ltoa(FIELD_MVD_ADC_BSY)[-1:])]

################################################################################
#
class DAC_CSR:

    @staticmethod
    def description():
        return ['%9s%9s' % ('SLOW_SPI', 'LDAC_DLY'),'%9s%9s' % ('--------', '--------')]

    @staticmethod
    def decode(DAC_CSR):

        FIELD_SLOW_SPI = (DAC_CSR & SEG1.VIC.DAC_CSR_SLOW_SPI) >> SEG1.VIC.DAC_CSR_SLOW_SPI_OFFSET
        FIELD_LDAC_DLY = (DAC_CSR & SEG1.VIC.DAC_CSR_LDAC_DLY) >> SEG1.VIC.DAC_CSR_LDAC_DLY_OFFSET

        return ['%9s%9s' % (ltoa(FIELD_SLOW_SPI)[-1:],ltoa(FIELD_LDAC_DLY)[-2:])]

################################################################################
#
class DBG_ADC_IDLY:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % ('DLY16', 'DLY15', 'DLY14', 'DLY13', 'DLY12', 'DLY11', 'DLY10', 'DLY9', 'DLY8', 'DLY7', 'DLY6', 'DLY5', 'DLY4', 'DLY3', 'DLY2', 'DLY1'),'%6s%6s%6s%6s%6s%6s%6s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '----', '----', '----', '----', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(DBG_ADC_IDLY):

        FIELD_DLY16 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY16) >> SEG1.VIC.DBG_ADC_IDLY_DLY16_OFFSET
        FIELD_DLY15 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY15) >> SEG1.VIC.DBG_ADC_IDLY_DLY15_OFFSET
        FIELD_DLY14 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY14) >> SEG1.VIC.DBG_ADC_IDLY_DLY14_OFFSET
        FIELD_DLY13 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY13) >> SEG1.VIC.DBG_ADC_IDLY_DLY13_OFFSET
        FIELD_DLY12 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY12) >> SEG1.VIC.DBG_ADC_IDLY_DLY12_OFFSET
        FIELD_DLY11 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY11) >> SEG1.VIC.DBG_ADC_IDLY_DLY11_OFFSET
        FIELD_DLY10 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY10) >> SEG1.VIC.DBG_ADC_IDLY_DLY10_OFFSET
        FIELD_DLY9 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY9) >> SEG1.VIC.DBG_ADC_IDLY_DLY9_OFFSET
        FIELD_DLY8 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY8) >> SEG1.VIC.DBG_ADC_IDLY_DLY8_OFFSET
        FIELD_DLY7 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY7) >> SEG1.VIC.DBG_ADC_IDLY_DLY7_OFFSET
        FIELD_DLY6 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY6) >> SEG1.VIC.DBG_ADC_IDLY_DLY6_OFFSET
        FIELD_DLY5 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY5) >> SEG1.VIC.DBG_ADC_IDLY_DLY5_OFFSET
        FIELD_DLY4 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY4) >> SEG1.VIC.DBG_ADC_IDLY_DLY4_OFFSET
        FIELD_DLY3 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY3) >> SEG1.VIC.DBG_ADC_IDLY_DLY3_OFFSET
        FIELD_DLY2 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY2) >> SEG1.VIC.DBG_ADC_IDLY_DLY2_OFFSET
        FIELD_DLY1 = (DBG_ADC_IDLY & SEG1.VIC.DBG_ADC_IDLY_DLY1) >> SEG1.VIC.DBG_ADC_IDLY_DLY1_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % (ltoa(FIELD_DLY16)[-1:],ltoa(FIELD_DLY15)[-1:],ltoa(FIELD_DLY14)[-1:],ltoa(FIELD_DLY13)[-1:],ltoa(FIELD_DLY12)[-1:],ltoa(FIELD_DLY11)[-1:],ltoa(FIELD_DLY10)[-1:],ltoa(FIELD_DLY9)[-1:],ltoa(FIELD_DLY8)[-1:],ltoa(FIELD_DLY7)[-1:],ltoa(FIELD_DLY6)[-1:],ltoa(FIELD_DLY5)[-1:],ltoa(FIELD_DLY4)[-1:],ltoa(FIELD_DLY3)[-1:],ltoa(FIELD_DLY2)[-1:],ltoa(FIELD_DLY1)[-1:])]

################################################################################
#
class DBG_AWG_ARB:

    @staticmethod
    def description():
        return ['%8s%14s%13s%14s%9s%10s%8s' % ('END_OFF', 'LAST_CURR_OFF', 'LAST_END_OFF', 'LAST_LOOP_CNT', 'ARB_DONE', 'LAST_LOOP', 'LOOP_EN'),'%8s%14s%13s%14s%9s%10s%8s' % ('-------', '-------------', '------------', '-------------', '--------', '---------', '-------')]

    @staticmethod
    def decode(DBG_AWG_ARB):

        FIELD_END_OFF = (DBG_AWG_ARB & SEG1.VIC.DBG_AWG_ARB_END_OFF) >> SEG1.VIC.DBG_AWG_ARB_END_OFF_OFFSET
        FIELD_LAST_CURR_OFF = (DBG_AWG_ARB & SEG1.VIC.DBG_AWG_ARB_LAST_CURR_OFF) >> SEG1.VIC.DBG_AWG_ARB_LAST_CURR_OFF_OFFSET
        FIELD_LAST_END_OFF = (DBG_AWG_ARB & SEG1.VIC.DBG_AWG_ARB_LAST_END_OFF) >> SEG1.VIC.DBG_AWG_ARB_LAST_END_OFF_OFFSET
        FIELD_LAST_LOOP_CNT = (DBG_AWG_ARB & SEG1.VIC.DBG_AWG_ARB_LAST_LOOP_CNT) >> SEG1.VIC.DBG_AWG_ARB_LAST_LOOP_CNT_OFFSET
        FIELD_ARB_DONE = (DBG_AWG_ARB & SEG1.VIC.DBG_AWG_ARB_ARB_DONE) >> SEG1.VIC.DBG_AWG_ARB_ARB_DONE_OFFSET
        FIELD_LAST_LOOP = (DBG_AWG_ARB & SEG1.VIC.DBG_AWG_ARB_LAST_LOOP) >> SEG1.VIC.DBG_AWG_ARB_LAST_LOOP_OFFSET
        FIELD_LOOP_EN = (DBG_AWG_ARB & SEG1.VIC.DBG_AWG_ARB_LOOP_EN) >> SEG1.VIC.DBG_AWG_ARB_LOOP_EN_OFFSET

        return ['%8s%14s%13s%14s%9s%10s%8s' % (ltoa(FIELD_END_OFF)[-2:],ltoa(FIELD_LAST_CURR_OFF)[-2:],ltoa(FIELD_LAST_END_OFF)[-2:],ltoa(FIELD_LAST_LOOP_CNT)[-1:],ltoa(FIELD_ARB_DONE)[-1:],ltoa(FIELD_LAST_LOOP)[-1:],ltoa(FIELD_LOOP_EN)[-1:])]

################################################################################
#
class DBG_AWG_OUTPUT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_AWG_OUTPUT):

        FIELD_VAL = (DBG_AWG_OUTPUT & SEG1.VIC.DBG_AWG_OUTPUT_VAL) >> SEG1.VIC.DBG_AWG_OUTPUT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_AWG_STATE:

    @staticmethod
    def description():
        return ['%9s%9s%5s%10s%4s%6s' % ('CURR_OFF', 'DP_STATE', 'FILL', 'WSZ_GT128', 'WSZ', 'STATE'),'%9s%9s%5s%10s%4s%6s' % ('--------', '--------', '----', '---------', '---', '-----')]

    @staticmethod
    def decode(DBG_AWG_STATE):

        FIELD_CURR_OFF = (DBG_AWG_STATE & SEG1.VIC.DBG_AWG_STATE_CURR_OFF) >> SEG1.VIC.DBG_AWG_STATE_CURR_OFF_OFFSET
        FIELD_DP_STATE = (DBG_AWG_STATE & SEG1.VIC.DBG_AWG_STATE_DP_STATE) >> SEG1.VIC.DBG_AWG_STATE_DP_STATE_OFFSET
        FIELD_FILL = (DBG_AWG_STATE & SEG1.VIC.DBG_AWG_STATE_FILL) >> SEG1.VIC.DBG_AWG_STATE_FILL_OFFSET
        FIELD_WSZ_GT128 = (DBG_AWG_STATE & SEG1.VIC.DBG_AWG_STATE_WSZ_GT128) >> SEG1.VIC.DBG_AWG_STATE_WSZ_GT128_OFFSET
        FIELD_WSZ = (DBG_AWG_STATE & SEG1.VIC.DBG_AWG_STATE_WSZ) >> SEG1.VIC.DBG_AWG_STATE_WSZ_OFFSET
        FIELD_STATE = (DBG_AWG_STATE & SEG1.VIC.DBG_AWG_STATE_STATE) >> SEG1.VIC.DBG_AWG_STATE_STATE_OFFSET

        return ['%9s%9s%5s%10s%4s%6s' % (ltoa(FIELD_CURR_OFF)[-2:],ltoa(FIELD_DP_STATE)[-1:],ltoa(FIELD_FILL)[-3:],ltoa(FIELD_WSZ_GT128)[-1:],ltoa(FIELD_WSZ)[-2:],ltoa(FIELD_STATE)[-1:])]

################################################################################
#
class DBG_CDAC:

    @staticmethod
    def description():
        return ['%11s%8s%5s' % ('READ_WRITE', 'ADDRESS', 'DATA'),'%11s%8s%5s' % ('----------', '-------', '----')]

    @staticmethod
    def decode(DBG_CDAC):

        FIELD_READ_WRITE = (DBG_CDAC & SEG1.VIC.DBG_CDAC_READ_WRITE) >> SEG1.VIC.DBG_CDAC_READ_WRITE_OFFSET
        FIELD_ADDRESS = (DBG_CDAC & SEG1.VIC.DBG_CDAC_ADDRESS) >> SEG1.VIC.DBG_CDAC_ADDRESS_OFFSET
        FIELD_DATA = (DBG_CDAC & SEG1.VIC.DBG_CDAC_DATA) >> SEG1.VIC.DBG_CDAC_DATA_OFFSET

        return ['%11s%8s%5s' % (ltoa(FIELD_READ_WRITE)[-1:],ltoa(FIELD_ADDRESS)[-1:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_CDAC_PREV:

    @staticmethod
    def description():
        return ['%11s%8s%5s' % ('READ_WRITE', 'ADDRESS', 'DATA'),'%11s%8s%5s' % ('----------', '-------', '----')]

    @staticmethod
    def decode(DBG_CDAC_PREV):

        FIELD_READ_WRITE = (DBG_CDAC_PREV & SEG1.VIC.DBG_CDAC_PREV_READ_WRITE) >> SEG1.VIC.DBG_CDAC_PREV_READ_WRITE_OFFSET
        FIELD_ADDRESS = (DBG_CDAC_PREV & SEG1.VIC.DBG_CDAC_PREV_ADDRESS) >> SEG1.VIC.DBG_CDAC_PREV_ADDRESS_OFFSET
        FIELD_DATA = (DBG_CDAC_PREV & SEG1.VIC.DBG_CDAC_PREV_DATA) >> SEG1.VIC.DBG_CDAC_PREV_DATA_OFFSET

        return ['%11s%8s%5s' % (ltoa(FIELD_READ_WRITE)[-1:],ltoa(FIELD_ADDRESS)[-1:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_CHAN_SE:

    @staticmethod
    def description():
        return ['%5s%7s%7s%7s%7s%7s%4s%6s%7s%4s%9s%7s%8s%5s%13s%5s' % ('BUSY', 'CLP_PI', 'CLP_PV', 'CLP_NI', 'CLP_NV', 'BW_SEL', 'FI', 'FMODE', 'MV_DIV', 'FV', 'LS_GND_L', 'HS_LCL', 'HS_LS_L', 'PDWN', 'AMMETER_COMP', 'VRNG'),'%5s%7s%7s%7s%7s%7s%4s%6s%7s%4s%9s%7s%8s%5s%13s%5s' % ('----', '------', '------', '------', '------', '------', '---', '-----', '------', '---', '--------', '------', '-------', '----', '------------', '----')]

    @staticmethod
    def decode(DBG_CHAN_SE):

        FIELD_BUSY = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_BUSY) >> SEG1.VIC.DBG_CHAN_SE_BUSY_OFFSET
        FIELD_CLP_PI = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_CLP_PI) >> SEG1.VIC.DBG_CHAN_SE_CLP_PI_OFFSET
        FIELD_CLP_PV = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_CLP_PV) >> SEG1.VIC.DBG_CHAN_SE_CLP_PV_OFFSET
        FIELD_CLP_NI = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_CLP_NI) >> SEG1.VIC.DBG_CHAN_SE_CLP_NI_OFFSET
        FIELD_CLP_NV = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_CLP_NV) >> SEG1.VIC.DBG_CHAN_SE_CLP_NV_OFFSET
        FIELD_BW_SEL = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_BW_SEL) >> SEG1.VIC.DBG_CHAN_SE_BW_SEL_OFFSET
        FIELD_FI = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_FI) >> SEG1.VIC.DBG_CHAN_SE_FI_OFFSET
        FIELD_FMODE = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_FMODE) >> SEG1.VIC.DBG_CHAN_SE_FMODE_OFFSET
        FIELD_MV_DIV = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_MV_DIV) >> SEG1.VIC.DBG_CHAN_SE_MV_DIV_OFFSET
        FIELD_FV = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_FV) >> SEG1.VIC.DBG_CHAN_SE_FV_OFFSET
        FIELD_LS_GND_L = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_LS_GND_L) >> SEG1.VIC.DBG_CHAN_SE_LS_GND_L_OFFSET
        FIELD_HS_LCL = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_HS_LCL) >> SEG1.VIC.DBG_CHAN_SE_HS_LCL_OFFSET
        FIELD_HS_LS_L = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_HS_LS_L) >> SEG1.VIC.DBG_CHAN_SE_HS_LS_L_OFFSET
        FIELD_PDWN = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_PDWN) >> SEG1.VIC.DBG_CHAN_SE_PDWN_OFFSET
        FIELD_AMMETER_COMP = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_AMMETER_COMP) >> SEG1.VIC.DBG_CHAN_SE_AMMETER_COMP_OFFSET
        FIELD_VRNG = (DBG_CHAN_SE & SEG1.VIC.DBG_CHAN_SE_VRNG) >> SEG1.VIC.DBG_CHAN_SE_VRNG_OFFSET

        return ['%5s%7s%7s%7s%7s%7s%4s%6s%7s%4s%9s%7s%8s%5s%13s%5s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CLP_PI)[-1:],ltoa(FIELD_CLP_PV)[-1:],ltoa(FIELD_CLP_NI)[-1:],ltoa(FIELD_CLP_NV)[-1:],ltoa(FIELD_BW_SEL)[-1:],ltoa(FIELD_FI)[-1:],ltoa(FIELD_FMODE)[-1:],ltoa(FIELD_MV_DIV)[-1:],ltoa(FIELD_FV)[-1:],ltoa(FIELD_LS_GND_L)[-1:],ltoa(FIELD_HS_LCL)[-1:],ltoa(FIELD_HS_LS_L)[-1:],ltoa(FIELD_PDWN)[-1:],ltoa(FIELD_AMMETER_COMP)[-1:],ltoa(FIELD_VRNG)[-1:])]

################################################################################
#
class DBG_CHAN_SE_PREV:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(DBG_CHAN_SE_PREV):

        FIELD_VAL = (DBG_CHAN_SE_PREV & SEG1.VIC.DBG_CHAN_SE_PREV_VAL) >> SEG1.VIC.DBG_CHAN_SE_PREV_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class DBG_CHAN_SE_PREV_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DBG_CHAN_SE_PREV_P):

        FIELD_PTR = (DBG_CHAN_SE_PREV_P & SEG1.VIC.DBG_CHAN_SE_PREV_P_PTR) >> SEG1.VIC.DBG_CHAN_SE_PREV_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-2:])]

################################################################################
#
class DBG_CON:

    @staticmethod
    def description():
        return ['%5s%5s' % ('OC', 'CNT'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(DBG_CON):

        FIELD_OC = (DBG_CON & SEG1.VIC.DBG_CON_OC) >> SEG1.VIC.DBG_CON_OC_OFFSET
        FIELD_CNT = (DBG_CON & SEG1.VIC.DBG_CON_CNT) >> SEG1.VIC.DBG_CON_CNT_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_OC)[-4:],ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class DBG_CON_TIME:

    @staticmethod
    def description():
        return ['%6s%6s%6s' % ('CON_H', 'CON_L', 'CNT'),'%6s%6s%6s' % ('-----', '-----', '-----')]

    @staticmethod
    def decode(DBG_CON_TIME):

        FIELD_CON_H = (DBG_CON_TIME & SEG1.VIC.DBG_CON_TIME_CON_H) >> SEG1.VIC.DBG_CON_TIME_CON_H_OFFSET
        FIELD_CON_L = (DBG_CON_TIME & SEG1.VIC.DBG_CON_TIME_CON_L) >> SEG1.VIC.DBG_CON_TIME_CON_L_OFFSET
        FIELD_CNT = (DBG_CON_TIME & SEG1.VIC.DBG_CON_TIME_CNT) >> SEG1.VIC.DBG_CON_TIME_CNT_OFFSET

        return ['%6s%6s%6s' % (ltoa(FIELD_CON_H)[-1:],ltoa(FIELD_CON_L)[-1:],ltoa(FIELD_CNT)[-5:])]

################################################################################
#
class DBG_FDAC:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('COMMAND', 'ADDRESS', 'DATA'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(DBG_FDAC):

        FIELD_COMMAND = (DBG_FDAC & SEG1.VIC.DBG_FDAC_COMMAND) >> SEG1.VIC.DBG_FDAC_COMMAND_OFFSET
        FIELD_ADDRESS = (DBG_FDAC & SEG1.VIC.DBG_FDAC_ADDRESS) >> SEG1.VIC.DBG_FDAC_ADDRESS_OFFSET
        FIELD_DATA = (DBG_FDAC & SEG1.VIC.DBG_FDAC_DATA) >> SEG1.VIC.DBG_FDAC_DATA_OFFSET

        return ['%8s%8s%5s' % (ltoa(FIELD_COMMAND)[-1:],ltoa(FIELD_ADDRESS)[-1:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_FDAC_PREV:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('COMMAND', 'ADDRESS', 'DATA'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(DBG_FDAC_PREV):

        FIELD_COMMAND = (DBG_FDAC_PREV & SEG1.VIC.DBG_FDAC_PREV_COMMAND) >> SEG1.VIC.DBG_FDAC_PREV_COMMAND_OFFSET
        FIELD_ADDRESS = (DBG_FDAC_PREV & SEG1.VIC.DBG_FDAC_PREV_ADDRESS) >> SEG1.VIC.DBG_FDAC_PREV_ADDRESS_OFFSET
        FIELD_DATA = (DBG_FDAC_PREV & SEG1.VIC.DBG_FDAC_PREV_DATA) >> SEG1.VIC.DBG_FDAC_PREV_DATA_OFFSET

        return ['%8s%8s%5s' % (ltoa(FIELD_COMMAND)[-1:],ltoa(FIELD_ADDRESS)[-1:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_GATE0:

    @staticmethod
    def description():
        return ['%7s%6s%6s%6s' % ('ACTIVE', 'CON_H', 'CON_L', 'CNT'),'%7s%6s%6s%6s' % ('------', '-----', '-----', '-----')]

    @staticmethod
    def decode(DBG_GATE0):

        FIELD_ACTIVE = (DBG_GATE0 & SEG1.VIC.DBG_GATE0_ACTIVE) >> SEG1.VIC.DBG_GATE0_ACTIVE_OFFSET
        FIELD_CON_H = (DBG_GATE0 & SEG1.VIC.DBG_GATE0_CON_H) >> SEG1.VIC.DBG_GATE0_CON_H_OFFSET
        FIELD_CON_L = (DBG_GATE0 & SEG1.VIC.DBG_GATE0_CON_L) >> SEG1.VIC.DBG_GATE0_CON_L_OFFSET
        FIELD_CNT = (DBG_GATE0 & SEG1.VIC.DBG_GATE0_CNT) >> SEG1.VIC.DBG_GATE0_CNT_OFFSET

        return ['%7s%6s%6s%6s' % (ltoa(FIELD_ACTIVE)[-1:],ltoa(FIELD_CON_H)[-1:],ltoa(FIELD_CON_L)[-1:],ltoa(FIELD_CNT)[-5:])]

################################################################################
#
class DBG_GATE1:

    @staticmethod
    def description():
        return ['%7s%6s%6s%6s' % ('ACTIVE', 'CON_H', 'CON_L', 'CNT'),'%7s%6s%6s%6s' % ('------', '-----', '-----', '-----')]

    @staticmethod
    def decode(DBG_GATE1):

        FIELD_ACTIVE = (DBG_GATE1 & SEG1.VIC.DBG_GATE1_ACTIVE) >> SEG1.VIC.DBG_GATE1_ACTIVE_OFFSET
        FIELD_CON_H = (DBG_GATE1 & SEG1.VIC.DBG_GATE1_CON_H) >> SEG1.VIC.DBG_GATE1_CON_H_OFFSET
        FIELD_CON_L = (DBG_GATE1 & SEG1.VIC.DBG_GATE1_CON_L) >> SEG1.VIC.DBG_GATE1_CON_L_OFFSET
        FIELD_CNT = (DBG_GATE1 & SEG1.VIC.DBG_GATE1_CNT) >> SEG1.VIC.DBG_GATE1_CNT_OFFSET

        return ['%7s%6s%6s%6s' % (ltoa(FIELD_ACTIVE)[-1:],ltoa(FIELD_CON_H)[-1:],ltoa(FIELD_CON_L)[-1:],ltoa(FIELD_CNT)[-5:])]

################################################################################
#
class DBG_MEAS_UNF_OVF:

    @staticmethod
    def description():
        return ['%6s%11s%9s%8s%8s' % ('COUNT', 'PER_SAMPLE', 'MVD_STAT', 'MI_STAT', 'MV_STAT'),'%6s%11s%9s%8s%8s' % ('-----', '----------', '--------', '-------', '-------')]

    @staticmethod
    def decode(DBG_MEAS_UNF_OVF):

        FIELD_COUNT = (DBG_MEAS_UNF_OVF & SEG1.VIC.DBG_MEAS_UNF_OVF_COUNT) >> SEG1.VIC.DBG_MEAS_UNF_OVF_COUNT_OFFSET
        FIELD_PER_SAMPLE = (DBG_MEAS_UNF_OVF & SEG1.VIC.DBG_MEAS_UNF_OVF_PER_SAMPLE) >> SEG1.VIC.DBG_MEAS_UNF_OVF_PER_SAMPLE_OFFSET
        FIELD_MVD_STAT = (DBG_MEAS_UNF_OVF & SEG1.VIC.DBG_MEAS_UNF_OVF_MVD_STAT) >> SEG1.VIC.DBG_MEAS_UNF_OVF_MVD_STAT_OFFSET
        FIELD_MI_STAT = (DBG_MEAS_UNF_OVF & SEG1.VIC.DBG_MEAS_UNF_OVF_MI_STAT) >> SEG1.VIC.DBG_MEAS_UNF_OVF_MI_STAT_OFFSET
        FIELD_MV_STAT = (DBG_MEAS_UNF_OVF & SEG1.VIC.DBG_MEAS_UNF_OVF_MV_STAT) >> SEG1.VIC.DBG_MEAS_UNF_OVF_MV_STAT_OFFSET

        return ['%6s%11s%9s%8s%8s' % (ltoa(FIELD_COUNT)[-4:],ltoa(FIELD_PER_SAMPLE)[-1:],ltoa(FIELD_MVD_STAT)[-2:],ltoa(FIELD_MI_STAT)[-1:],ltoa(FIELD_MV_STAT)[-1:])]

################################################################################
#
class DBG_MVD_DATA:

    @staticmethod
    def description():
        return ['%6s%6s' % ('VALID', 'DATA'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(DBG_MVD_DATA):

        FIELD_VALID = (DBG_MVD_DATA & SEG1.VIC.DBG_MVD_DATA_VALID) >> SEG1.VIC.DBG_MVD_DATA_VALID_OFFSET
        FIELD_DATA = (DBG_MVD_DATA & SEG1.VIC.DBG_MVD_DATA_DATA) >> SEG1.VIC.DBG_MVD_DATA_DATA_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_VALID)[-1:],ltoa(FIELD_DATA)[-5:])]

################################################################################
#
class DBG_MVD_SSPAN:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % ('SSCH8', 'SSCH7', 'SSCH6', 'SSCH5', 'SSCH4', 'SSCH3', 'SSCH2', 'SSCH1'),'%6s%6s%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(DBG_MVD_SSPAN):

        FIELD_SSCH8 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH8) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH8_OFFSET
        FIELD_SSCH7 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH7) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH7_OFFSET
        FIELD_SSCH6 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH6) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH6_OFFSET
        FIELD_SSCH5 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH5) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH5_OFFSET
        FIELD_SSCH4 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH4) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH4_OFFSET
        FIELD_SSCH3 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH3) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH3_OFFSET
        FIELD_SSCH2 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH2) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH2_OFFSET
        FIELD_SSCH1 = (DBG_MVD_SSPAN & SEG1.VIC.DBG_MVD_SSPAN_SSCH1) >> SEG1.VIC.DBG_MVD_SSPAN_SSCH1_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_SSCH8)[-1:],ltoa(FIELD_SSCH7)[-1:],ltoa(FIELD_SSCH6)[-1:],ltoa(FIELD_SSCH5)[-1:],ltoa(FIELD_SSCH4)[-1:],ltoa(FIELD_SSCH3)[-1:],ltoa(FIELD_SSCH2)[-1:],ltoa(FIELD_SSCH1)[-1:])]

################################################################################
#
class DBG_PA_RNG:

    @staticmethod
    def description():
        return ['%9s%11s%8s%7s' % ('RNG_BUSY', 'PA_OCFLG_L', 'FV_HRNG', 'IRANGE'),'%9s%11s%8s%7s' % ('--------', '----------', '-------', '------')]

    @staticmethod
    def decode(DBG_PA_RNG):

        FIELD_RNG_BUSY = (DBG_PA_RNG & SEG1.VIC.DBG_PA_RNG_RNG_BUSY) >> SEG1.VIC.DBG_PA_RNG_RNG_BUSY_OFFSET
        FIELD_PA_OCFLG_L = (DBG_PA_RNG & SEG1.VIC.DBG_PA_RNG_PA_OCFLG_L) >> SEG1.VIC.DBG_PA_RNG_PA_OCFLG_L_OFFSET
        FIELD_FV_HRNG = (DBG_PA_RNG & SEG1.VIC.DBG_PA_RNG_FV_HRNG) >> SEG1.VIC.DBG_PA_RNG_FV_HRNG_OFFSET
        FIELD_IRANGE = (DBG_PA_RNG & SEG1.VIC.DBG_PA_RNG_IRANGE) >> SEG1.VIC.DBG_PA_RNG_IRANGE_OFFSET

        return ['%9s%11s%8s%7s' % (ltoa(FIELD_RNG_BUSY)[-1:],ltoa(FIELD_PA_OCFLG_L)[-1:],ltoa(FIELD_FV_HRNG)[-1:],ltoa(FIELD_IRANGE)[-1:])]

################################################################################
#
class DBG_PEND_RANGE:

    @staticmethod
    def description():
        return ['%9s%12s%7s%10s%5s' % ('RNG_BUSY', 'FV_RNG_PEND', 'FV_RNG', 'IRNG_PEND', 'IRNG'),'%9s%12s%7s%10s%5s' % ('--------', '-----------', '------', '---------', '----')]

    @staticmethod
    def decode(DBG_PEND_RANGE):

        FIELD_RNG_BUSY = (DBG_PEND_RANGE & SEG1.VIC.DBG_PEND_RANGE_RNG_BUSY) >> SEG1.VIC.DBG_PEND_RANGE_RNG_BUSY_OFFSET
        FIELD_FV_RNG_PEND = (DBG_PEND_RANGE & SEG1.VIC.DBG_PEND_RANGE_FV_RNG_PEND) >> SEG1.VIC.DBG_PEND_RANGE_FV_RNG_PEND_OFFSET
        FIELD_FV_RNG = (DBG_PEND_RANGE & SEG1.VIC.DBG_PEND_RANGE_FV_RNG) >> SEG1.VIC.DBG_PEND_RANGE_FV_RNG_OFFSET
        FIELD_IRNG_PEND = (DBG_PEND_RANGE & SEG1.VIC.DBG_PEND_RANGE_IRNG_PEND) >> SEG1.VIC.DBG_PEND_RANGE_IRNG_PEND_OFFSET
        FIELD_IRNG = (DBG_PEND_RANGE & SEG1.VIC.DBG_PEND_RANGE_IRNG) >> SEG1.VIC.DBG_PEND_RANGE_IRNG_OFFSET

        return ['%9s%12s%7s%10s%5s' % (ltoa(FIELD_RNG_BUSY)[-1:],ltoa(FIELD_FV_RNG_PEND)[-1:],ltoa(FIELD_FV_RNG)[-1:],ltoa(FIELD_IRNG_PEND)[-1:],ltoa(FIELD_IRNG)[-1:])]

################################################################################
#
class DBG_POWER_CHK:

    @staticmethod
    def description():
        return ['%10s%12s%12s%12s%11s%11s' % ('OVERPOWER', 'CHECK2_FAIL', 'CHECK1_FAIL', 'OVERCURRENT', 'CHK2_POWER', 'CHK1_POWER'),'%10s%12s%12s%12s%11s%11s' % ('---------', '-----------', '-----------', '-----------', '----------', '----------')]

    @staticmethod
    def decode(DBG_POWER_CHK):

        FIELD_OVERPOWER = (DBG_POWER_CHK & SEG1.VIC.DBG_POWER_CHK_OVERPOWER) >> SEG1.VIC.DBG_POWER_CHK_OVERPOWER_OFFSET
        FIELD_CHECK2_FAIL = (DBG_POWER_CHK & SEG1.VIC.DBG_POWER_CHK_CHECK2_FAIL) >> SEG1.VIC.DBG_POWER_CHK_CHECK2_FAIL_OFFSET
        FIELD_CHECK1_FAIL = (DBG_POWER_CHK & SEG1.VIC.DBG_POWER_CHK_CHECK1_FAIL) >> SEG1.VIC.DBG_POWER_CHK_CHECK1_FAIL_OFFSET
        FIELD_OVERCURRENT = (DBG_POWER_CHK & SEG1.VIC.DBG_POWER_CHK_OVERCURRENT) >> SEG1.VIC.DBG_POWER_CHK_OVERCURRENT_OFFSET
        FIELD_CHK2_POWER = (DBG_POWER_CHK & SEG1.VIC.DBG_POWER_CHK_CHK2_POWER) >> SEG1.VIC.DBG_POWER_CHK_CHK2_POWER_OFFSET
        FIELD_CHK1_POWER = (DBG_POWER_CHK & SEG1.VIC.DBG_POWER_CHK_CHK1_POWER) >> SEG1.VIC.DBG_POWER_CHK_CHK1_POWER_OFFSET

        return ['%10s%12s%12s%12s%11s%11s' % (ltoa(FIELD_OVERPOWER)[-1:],ltoa(FIELD_CHECK2_FAIL)[-1:],ltoa(FIELD_CHECK1_FAIL)[-1:],ltoa(FIELD_OVERCURRENT)[-1:],ltoa(FIELD_CHK2_POWER)[-4:],ltoa(FIELD_CHK1_POWER)[-4:])]

################################################################################
#
class DBG_PULSE:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_PULSE):

        FIELD_VAL = (DBG_PULSE & SEG1.VIC.DBG_PULSE_VAL) >> SEG1.VIC.DBG_PULSE_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_QUIESCENT:

    @staticmethod
    def description():
        return ['%13s%10s' % ('CH_ALLOW_PWR', 'POWER_CHK'),'%13s%10s' % ('------------', '---------')]

    @staticmethod
    def decode(DBG_QUIESCENT):

        FIELD_CH_ALLOW_PWR = (DBG_QUIESCENT & SEG1.VIC.DBG_QUIESCENT_CH_ALLOW_PWR) >> SEG1.VIC.DBG_QUIESCENT_CH_ALLOW_PWR_OFFSET
        FIELD_POWER_CHK = (DBG_QUIESCENT & SEG1.VIC.DBG_QUIESCENT_POWER_CHK) >> SEG1.VIC.DBG_QUIESCENT_POWER_CHK_OFFSET

        return ['%13s%10s' % (ltoa(FIELD_CH_ALLOW_PWR)[-3:],ltoa(FIELD_POWER_CHK)[-3:])]

################################################################################
#
class DBG_RAIL_DAC:

    @staticmethod
    def description():
        return ['%4s%5s%5s' % ('CMD', 'ADDR', 'DATA'),'%4s%5s%5s' % ('---', '----', '----')]

    @staticmethod
    def decode(DBG_RAIL_DAC):

        FIELD_CMD = (DBG_RAIL_DAC & SEG1.VIC.DBG_RAIL_DAC_CMD) >> SEG1.VIC.DBG_RAIL_DAC_CMD_OFFSET
        FIELD_ADDR = (DBG_RAIL_DAC & SEG1.VIC.DBG_RAIL_DAC_ADDR) >> SEG1.VIC.DBG_RAIL_DAC_ADDR_OFFSET
        FIELD_DATA = (DBG_RAIL_DAC & SEG1.VIC.DBG_RAIL_DAC_DATA) >> SEG1.VIC.DBG_RAIL_DAC_DATA_OFFSET

        return ['%4s%5s%5s' % (ltoa(FIELD_CMD)[-1:],ltoa(FIELD_ADDR)[-1:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_RAIL_DAC_PREV:

    @staticmethod
    def description():
        return ['%4s%5s%5s' % ('CMD', 'ADDR', 'DATA'),'%4s%5s%5s' % ('---', '----', '----')]

    @staticmethod
    def decode(DBG_RAIL_DAC_PREV):

        FIELD_CMD = (DBG_RAIL_DAC_PREV & SEG1.VIC.DBG_RAIL_DAC_PREV_CMD) >> SEG1.VIC.DBG_RAIL_DAC_PREV_CMD_OFFSET
        FIELD_ADDR = (DBG_RAIL_DAC_PREV & SEG1.VIC.DBG_RAIL_DAC_PREV_ADDR) >> SEG1.VIC.DBG_RAIL_DAC_PREV_ADDR_OFFSET
        FIELD_DATA = (DBG_RAIL_DAC_PREV & SEG1.VIC.DBG_RAIL_DAC_PREV_DATA) >> SEG1.VIC.DBG_RAIL_DAC_PREV_DATA_OFFSET

        return ['%4s%5s%5s' % (ltoa(FIELD_CMD)[-1:],ltoa(FIELD_ADDR)[-1:],ltoa(FIELD_DATA)[-4:])]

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
class DBG_RSRC:

    @staticmethod
    def description():
        return ['%9s' % ('RSRC',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_RSRC):

        FIELD_RSRC = (DBG_RSRC & SEG1.VIC.DBG_RSRC_RSRC) >> SEG1.VIC.DBG_RSRC_RSRC_OFFSET

        return ['%9s' % (ltoa(FIELD_RSRC)[-8:])]

################################################################################
#
class DBG_SCRATCH:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SCRATCH):

        FIELD_VAL = (DBG_SCRATCH & SEG1.VIC.DBG_SCRATCH_VAL) >> SEG1.VIC.DBG_SCRATCH_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_SETTLE:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SETTLE):

        FIELD_VAL = (DBG_SETTLE & SEG1.VIC.DBG_SETTLE_VAL) >> SEG1.VIC.DBG_SETTLE_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_SETTLE_MODE_ERR:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SETTLE_MODE_ERR):

        FIELD_VAL = (DBG_SETTLE_MODE_ERR & SEG1.VIC.DBG_SETTLE_MODE_ERR_VAL) >> SEG1.VIC.DBG_SETTLE_MODE_ERR_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_SETTLE_PREV:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SETTLE_PREV):

        FIELD_VAL = (DBG_SETTLE_PREV & SEG1.VIC.DBG_SETTLE_PREV_VAL) >> SEG1.VIC.DBG_SETTLE_PREV_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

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

        FIELD_VAL = (DDRDAT & SEG1.VIC.DDRDAT_VAL) >> SEG1.VIC.DDRDAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DDRDAT_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDRDAT_P):

        FIELD_ADR = (DDRDAT_P & SEG1.VIC.DDRDAT_P_ADR) >> SEG1.VIC.DDRDAT_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class DDR_BIST_CSR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%6s' % ('EDAT_PTR', 'ERR', 'DAT_SEL', 'START'),'%9s%4s%8s%6s' % ('--------', '---', '-------', '-----')]

    @staticmethod
    def decode(DDR_BIST_CSR):

        FIELD_EDAT_PTR = (DDR_BIST_CSR & SEG1.VIC.DDR_BIST_CSR_EDAT_PTR) >> SEG1.VIC.DDR_BIST_CSR_EDAT_PTR_OFFSET
        FIELD_ERR = (DDR_BIST_CSR & SEG1.VIC.DDR_BIST_CSR_ERR) >> SEG1.VIC.DDR_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (DDR_BIST_CSR & SEG1.VIC.DDR_BIST_CSR_DAT_SEL) >> SEG1.VIC.DDR_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (DDR_BIST_CSR & SEG1.VIC.DDR_BIST_CSR_START) >> SEG1.VIC.DDR_BIST_CSR_START_OFFSET

        return ['%9s%4s%8s%6s' % (ltoa(FIELD_EDAT_PTR)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class DDR_BIST_DPTH:

    @staticmethod
    def description():
        return ['%8s' % ('DEPTH',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_BIST_DPTH):

        FIELD_DEPTH = (DDR_BIST_DPTH & SEG1.VIC.DDR_BIST_DPTH_DEPTH) >> SEG1.VIC.DDR_BIST_DPTH_DEPTH_OFFSET

        return ['%8s' % (ltoa(FIELD_DEPTH)[-7:])]

################################################################################
#
class DDR_BIST_EADR:

    @staticmethod
    def description():
        return ['%8s' % ('ADDR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_BIST_EADR):

        FIELD_ADDR = (DDR_BIST_EADR & SEG1.VIC.DDR_BIST_EADR_ADDR) >> SEG1.VIC.DDR_BIST_EADR_ADDR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADDR)[-7:])]

################################################################################
#
class DDR_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_EDAT):

        FIELD_BITS = (DDR_BIST_EDAT & SEG1.VIC.DDR_BIST_EDAT_BITS) >> SEG1.VIC.DDR_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class DDR_CH_OFFSET:

    @staticmethod
    def description():
        return ['%8s' % ('OFFSET',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_CH_OFFSET):

        FIELD_OFFSET = (DDR_CH_OFFSET & SEG1.VIC.DDR_CH_OFFSET_OFFSET) >> SEG1.VIC.DDR_CH_OFFSET_OFFSET_OFFSET

        return ['%8s' % (ltoa(FIELD_OFFSET)[-7:])]

################################################################################
#
class DDR_CH_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DDR_CH_P):

        FIELD_ADR = (DDR_CH_P & SEG1.VIC.DDR_CH_P_ADR) >> SEG1.VIC.DDR_CH_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class DIG_AVG:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DIG_AVG):

        FIELD_COUNT = (DIG_AVG & SEG1.VIC.DIG_AVG_COUNT) >> SEG1.VIC.DIG_AVG_COUNT_OFFSET

        return ['%6s' % (ltoa(FIELD_COUNT)[-3:])]

################################################################################
#
class DIG_CSR:

    @staticmethod
    def description():
        return ['%15s%4s%4s%4s%4s%6s' % ('CLR_SAMPLE_CNT', 'ARM', 'EN', 'TRE', 'TR', 'COUNT'),'%15s%4s%4s%4s%4s%6s' % ('--------------', '---', '---', '---', '---', '-----')]

    @staticmethod
    def decode(DIG_CSR):

        FIELD_CLR_SAMPLE_CNT = (DIG_CSR & SEG1.VIC.DIG_CSR_CLR_SAMPLE_CNT) >> SEG1.VIC.DIG_CSR_CLR_SAMPLE_CNT_OFFSET
        FIELD_ARM = (DIG_CSR & SEG1.VIC.DIG_CSR_ARM) >> SEG1.VIC.DIG_CSR_ARM_OFFSET
        FIELD_EN = (DIG_CSR & SEG1.VIC.DIG_CSR_EN) >> SEG1.VIC.DIG_CSR_EN_OFFSET
        FIELD_TRE = (DIG_CSR & SEG1.VIC.DIG_CSR_TRE) >> SEG1.VIC.DIG_CSR_TRE_OFFSET
        FIELD_TR = (DIG_CSR & SEG1.VIC.DIG_CSR_TR) >> SEG1.VIC.DIG_CSR_TR_OFFSET
        FIELD_COUNT = (DIG_CSR & SEG1.VIC.DIG_CSR_COUNT) >> SEG1.VIC.DIG_CSR_COUNT_OFFSET

        return ['%15s%4s%4s%4s%4s%6s' % (ltoa(FIELD_CLR_SAMPLE_CNT)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_TRE)[-1:],ltoa(FIELD_TR)[-1:],ltoa(FIELD_COUNT)[-5:])]

################################################################################
#
class DIG_ID:

    @staticmethod
    def description():
        return ['%6s' % ('ID',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DIG_ID):

        FIELD_ID = (DIG_ID & SEG1.VIC.DIG_ID_ID) >> SEG1.VIC.DIG_ID_ID_OFFSET

        return ['%6s' % (ltoa(FIELD_ID)[-5:])]

################################################################################
#
class DIG_MI_DATA:

    @staticmethod
    def description():
        return ['%8s%9s' % ('OVF_UNF', 'DATA'),'%8s%9s' % ('-------', '--------')]

    @staticmethod
    def decode(DIG_MI_DATA):

        FIELD_OVF_UNF = (DIG_MI_DATA & SEG1.VIC.DIG_MI_DATA_OVF_UNF) >> SEG1.VIC.DIG_MI_DATA_OVF_UNF_OFFSET
        FIELD_DATA = (DIG_MI_DATA & SEG1.VIC.DIG_MI_DATA_DATA) >> SEG1.VIC.DIG_MI_DATA_DATA_OFFSET

        return ['%8s%9s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DIG_MV_DATA:

    @staticmethod
    def description():
        return ['%8s%9s' % ('OVF_UNF', 'DATA'),'%8s%9s' % ('-------', '--------')]

    @staticmethod
    def decode(DIG_MV_DATA):

        FIELD_OVF_UNF = (DIG_MV_DATA & SEG1.VIC.DIG_MV_DATA_OVF_UNF) >> SEG1.VIC.DIG_MV_DATA_OVF_UNF_OFFSET
        FIELD_DATA = (DIG_MV_DATA & SEG1.VIC.DIG_MV_DATA_DATA) >> SEG1.VIC.DIG_MV_DATA_DATA_OFFSET

        return ['%8s%9s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DIG_START:

    @staticmethod
    def description():
        return ['%6s' % ('DLY',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DIG_START):

        FIELD_DLY = (DIG_START & SEG1.VIC.DIG_START_DLY) >> SEG1.VIC.DIG_START_DLY_OFFSET

        return ['%6s' % (ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class DIG_STEP:

    @staticmethod
    def description():
        return ['%5s%7s' % ('STEP', 'DLY'),'%5s%7s' % ('----', '------')]

    @staticmethod
    def decode(DIG_STEP):

        FIELD_STEP = (DIG_STEP & SEG1.VIC.DIG_STEP_STEP) >> SEG1.VIC.DIG_STEP_STEP_OFFSET
        FIELD_DLY = (DIG_STEP & SEG1.VIC.DIG_STEP_DLY) >> SEG1.VIC.DIG_STEP_DLY_OFFSET

        return ['%5s%7s' % (ltoa(FIELD_STEP)[-1:],ltoa(FIELD_DLY)[-6:])]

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
class DUT_CONNECT:

    @staticmethod
    def description():
        return ['%8s%15s%5s%10s%5s%6s%6s' % ('UPD_INV', 'KELVIN_TEST_EN', 'MODE', 'GATE_MODE', 'GATE', 'CON_H', 'CON_L'),'%8s%15s%5s%10s%5s%6s%6s' % ('-------', '--------------', '----', '---------', '----', '-----', '-----')]

    @staticmethod
    def decode(DUT_CONNECT):

        FIELD_UPD_INV = (DUT_CONNECT & SEG1.VIC.DUT_CONNECT_UPD_INV) >> SEG1.VIC.DUT_CONNECT_UPD_INV_OFFSET
        FIELD_KELVIN_TEST_EN = (DUT_CONNECT & SEG1.VIC.DUT_CONNECT_KELVIN_TEST_EN) >> SEG1.VIC.DUT_CONNECT_KELVIN_TEST_EN_OFFSET
        FIELD_MODE = (DUT_CONNECT & SEG1.VIC.DUT_CONNECT_MODE) >> SEG1.VIC.DUT_CONNECT_MODE_OFFSET
        FIELD_GATE_MODE = (DUT_CONNECT & SEG1.VIC.DUT_CONNECT_GATE_MODE) >> SEG1.VIC.DUT_CONNECT_GATE_MODE_OFFSET
        FIELD_GATE = (DUT_CONNECT & SEG1.VIC.DUT_CONNECT_GATE) >> SEG1.VIC.DUT_CONNECT_GATE_OFFSET
        FIELD_CON_H = (DUT_CONNECT & SEG1.VIC.DUT_CONNECT_CON_H) >> SEG1.VIC.DUT_CONNECT_CON_H_OFFSET
        FIELD_CON_L = (DUT_CONNECT & SEG1.VIC.DUT_CONNECT_CON_L) >> SEG1.VIC.DUT_CONNECT_CON_L_OFFSET

        return ['%8s%15s%5s%10s%5s%6s%6s' % (ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_KELVIN_TEST_EN)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GATE_MODE)[-1:],ltoa(FIELD_GATE)[-1:],ltoa(FIELD_CON_H)[-1:],ltoa(FIELD_CON_L)[-1:])]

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

        FIELD_ALGN_EN = (EVRDBG & SEG1.VIC.EVRDBG_ALGN_EN) >> SEG1.VIC.EVRDBG_ALGN_EN_OFFSET
        FIELD_FRC = (EVRDBG & SEG1.VIC.EVRDBG_FRC) >> SEG1.VIC.EVRDBG_FRC_OFFSET
        FIELD_XDAT = (EVRDBG & SEG1.VIC.EVRDBG_XDAT) >> SEG1.VIC.EVRDBG_XDAT_OFFSET
        FIELD_FAIL = (EVRDBG & SEG1.VIC.EVRDBG_FAIL) >> SEG1.VIC.EVRDBG_FAIL_OFFSET
        FIELD_OPC = (EVRDBG & SEG1.VIC.EVRDBG_OPC) >> SEG1.VIC.EVRDBG_OPC_OFFSET
        FIELD_OPR = (EVRDBG & SEG1.VIC.EVRDBG_OPR) >> SEG1.VIC.EVRDBG_OPR_OFFSET
        FIELD_EV = (EVRDBG & SEG1.VIC.EVRDBG_EV) >> SEG1.VIC.EVRDBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVRGEN:

    @staticmethod
    def description():
        return ['%6s%5s%4s%4s' % ('FLDBG', 'DONE', 'LEV', 'EV'),'%6s%5s%4s%4s' % ('-----', '----', '---', '---')]

    @staticmethod
    def decode(EVRGEN):

        FIELD_FLDBG = (EVRGEN & SEG1.VIC.EVRGEN_FLDBG) >> SEG1.VIC.EVRGEN_FLDBG_OFFSET
        FIELD_DONE = (EVRGEN & SEG1.VIC.EVRGEN_DONE) >> SEG1.VIC.EVRGEN_DONE_OFFSET
        FIELD_LEV = (EVRGEN & SEG1.VIC.EVRGEN_LEV) >> SEG1.VIC.EVRGEN_LEV_OFFSET
        FIELD_EV = (EVRGEN & SEG1.VIC.EVRGEN_EV) >> SEG1.VIC.EVRGEN_EV_OFFSET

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
class FCM_CSR:

    @staticmethod
    def description():
        return ['%8s%4s%11s%5s%4s%7s%8s%7s%5s%8s' % ('TMR_BSY', 'BW', 'CAL_BYPASS', 'GANG', 'AMC', 'FV_RNG', 'MVD_RNG', 'MV_RNG', 'IRNG', 'FV_MODE'),'%8s%4s%11s%5s%4s%7s%8s%7s%5s%8s' % ('-------', '---', '----------', '----', '---', '------', '-------', '------', '----', '-------')]

    @staticmethod
    def decode(FCM_CSR):

        FIELD_TMR_BSY = (FCM_CSR & SEG1.VIC.FCM_CSR_TMR_BSY) >> SEG1.VIC.FCM_CSR_TMR_BSY_OFFSET
        FIELD_BW = (FCM_CSR & SEG1.VIC.FCM_CSR_BW) >> SEG1.VIC.FCM_CSR_BW_OFFSET
        FIELD_CAL_BYPASS = (FCM_CSR & SEG1.VIC.FCM_CSR_CAL_BYPASS) >> SEG1.VIC.FCM_CSR_CAL_BYPASS_OFFSET
        FIELD_GANG = (FCM_CSR & SEG1.VIC.FCM_CSR_GANG) >> SEG1.VIC.FCM_CSR_GANG_OFFSET
        FIELD_AMC = (FCM_CSR & SEG1.VIC.FCM_CSR_AMC) >> SEG1.VIC.FCM_CSR_AMC_OFFSET
        FIELD_FV_RNG = (FCM_CSR & SEG1.VIC.FCM_CSR_FV_RNG) >> SEG1.VIC.FCM_CSR_FV_RNG_OFFSET
        FIELD_MVD_RNG = (FCM_CSR & SEG1.VIC.FCM_CSR_MVD_RNG) >> SEG1.VIC.FCM_CSR_MVD_RNG_OFFSET
        FIELD_MV_RNG = (FCM_CSR & SEG1.VIC.FCM_CSR_MV_RNG) >> SEG1.VIC.FCM_CSR_MV_RNG_OFFSET
        FIELD_IRNG = (FCM_CSR & SEG1.VIC.FCM_CSR_IRNG) >> SEG1.VIC.FCM_CSR_IRNG_OFFSET
        FIELD_FV_MODE = (FCM_CSR & SEG1.VIC.FCM_CSR_FV_MODE) >> SEG1.VIC.FCM_CSR_FV_MODE_OFFSET

        return ['%8s%4s%11s%5s%4s%7s%8s%7s%5s%8s' % (ltoa(FIELD_TMR_BSY)[-1:],ltoa(FIELD_BW)[-1:],ltoa(FIELD_CAL_BYPASS)[-1:],ltoa(FIELD_GANG)[-1:],ltoa(FIELD_AMC)[-1:],ltoa(FIELD_FV_RNG)[-1:],ltoa(FIELD_MVD_RNG)[-1:],ltoa(FIELD_MV_RNG)[-1:],ltoa(FIELD_IRNG)[-1:],ltoa(FIELD_FV_MODE)[-1:])]

################################################################################
#
class FI_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('OVF_UNF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(FI_COR):

        FIELD_OVF_UNF = (FI_COR & SEG1.VIC.FI_COR_OVF_UNF) >> SEG1.VIC.FI_COR_OVF_UNF_OFFSET
        FIELD_VAL = (FI_COR & SEG1.VIC.FI_COR_VAL) >> SEG1.VIC.FI_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class FI_REF:

    @staticmethod
    def description():
        return ['%8s' % ('SET_VAL',),'%8s' % ('-------',)]

    @staticmethod
    def decode(FI_REF):

        FIELD_SET_VAL = (FI_REF & SEG1.VIC.FI_REF_SET_VAL) >> SEG1.VIC.FI_REF_SET_VAL_OFFSET

        return ['%8s' % (ltoa(FIELD_SET_VAL)[-4:])]

################################################################################
#
class FORCE_DAC_CSR:

    @staticmethod
    def description():
        return ['%12s%7s%7s%7s%7s' % ('UPDATE_PEND', 'SSPAN3', 'SSPAN2', 'SSPAN1', 'SSPAN0'),'%12s%7s%7s%7s%7s' % ('-----------', '------', '------', '------', '------')]

    @staticmethod
    def decode(FORCE_DAC_CSR):

        FIELD_UPDATE_PEND = (FORCE_DAC_CSR & SEG1.VIC.FORCE_DAC_CSR_UPDATE_PEND) >> SEG1.VIC.FORCE_DAC_CSR_UPDATE_PEND_OFFSET
        FIELD_SSPAN3 = (FORCE_DAC_CSR & SEG1.VIC.FORCE_DAC_CSR_SSPAN3) >> SEG1.VIC.FORCE_DAC_CSR_SSPAN3_OFFSET
        FIELD_SSPAN2 = (FORCE_DAC_CSR & SEG1.VIC.FORCE_DAC_CSR_SSPAN2) >> SEG1.VIC.FORCE_DAC_CSR_SSPAN2_OFFSET
        FIELD_SSPAN1 = (FORCE_DAC_CSR & SEG1.VIC.FORCE_DAC_CSR_SSPAN1) >> SEG1.VIC.FORCE_DAC_CSR_SSPAN1_OFFSET
        FIELD_SSPAN0 = (FORCE_DAC_CSR & SEG1.VIC.FORCE_DAC_CSR_SSPAN0) >> SEG1.VIC.FORCE_DAC_CSR_SSPAN0_OFFSET

        return ['%12s%7s%7s%7s%7s' % (ltoa(FIELD_UPDATE_PEND)[-1:],ltoa(FIELD_SSPAN3)[-1:],ltoa(FIELD_SSPAN2)[-1:],ltoa(FIELD_SSPAN1)[-1:],ltoa(FIELD_SSPAN0)[-1:])]

################################################################################
#
class FPGA_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(FPGA_DIAG):

        FIELD_B3 = (FPGA_DIAG & SEG1.VIC.FPGA_DIAG_B3) >> SEG1.VIC.FPGA_DIAG_B3_OFFSET
        FIELD_B2 = (FPGA_DIAG & SEG1.VIC.FPGA_DIAG_B2) >> SEG1.VIC.FPGA_DIAG_B2_OFFSET
        FIELD_B1 = (FPGA_DIAG & SEG1.VIC.FPGA_DIAG_B1) >> SEG1.VIC.FPGA_DIAG_B1_OFFSET
        FIELD_N1 = (FPGA_DIAG & SEG1.VIC.FPGA_DIAG_N1) >> SEG1.VIC.FPGA_DIAG_N1_OFFSET
        FIELD_N0 = (FPGA_DIAG & SEG1.VIC.FPGA_DIAG_N0) >> SEG1.VIC.FPGA_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class FPGA_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(FPGA_REV):

        FIELD_MAJOR = (FPGA_REV & SEG1.VIC.FPGA_REV_MAJOR) >> SEG1.VIC.FPGA_REV_MAJOR_OFFSET
        FIELD_MINOR = (FPGA_REV & SEG1.VIC.FPGA_REV_MINOR) >> SEG1.VIC.FPGA_REV_MINOR_OFFSET
        FIELD_REV = (FPGA_REV & SEG1.VIC.FPGA_REV_REV) >> SEG1.VIC.FPGA_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class FV_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('OVF_UNF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(FV_COR):

        FIELD_OVF_UNF = (FV_COR & SEG1.VIC.FV_COR_OVF_UNF) >> SEG1.VIC.FV_COR_OVF_UNF_OFFSET
        FIELD_VAL = (FV_COR & SEG1.VIC.FV_COR_VAL) >> SEG1.VIC.FV_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class FV_REF:

    @staticmethod
    def description():
        return ['%8s' % ('SET_VAL',),'%8s' % ('-------',)]

    @staticmethod
    def decode(FV_REF):

        FIELD_SET_VAL = (FV_REF & SEG1.VIC.FV_REF_SET_VAL) >> SEG1.VIC.FV_REF_SET_VAL_OFFSET

        return ['%8s' % (ltoa(FIELD_SET_VAL)[-4:])]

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
class HOTSWITCH_CHK:

    @staticmethod
    def description():
        return ['%9s%10s' % ('OPEN_ERR', 'CLOSE_ERR'),'%9s%10s' % ('--------', '---------')]

    @staticmethod
    def decode(HOTSWITCH_CHK):

        FIELD_OPEN_ERR = (HOTSWITCH_CHK & SEG1.VIC.HOTSWITCH_CHK_OPEN_ERR) >> SEG1.VIC.HOTSWITCH_CHK_OPEN_ERR_OFFSET
        FIELD_CLOSE_ERR = (HOTSWITCH_CHK & SEG1.VIC.HOTSWITCH_CHK_CLOSE_ERR) >> SEG1.VIC.HOTSWITCH_CHK_CLOSE_ERR_OFFSET

        return ['%9s%10s' % (ltoa(FIELD_OPEN_ERR)[-4:],ltoa(FIELD_CLOSE_ERR)[-4:])]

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
class ICL_COR:

    @staticmethod
    def description():
        return ['%8s%5s%5s' % ('OVF_UNF', 'SNK', 'SRC'),'%8s%5s%5s' % ('-------', '----', '----')]

    @staticmethod
    def decode(ICL_COR):

        FIELD_OVF_UNF = (ICL_COR & SEG1.VIC.ICL_COR_OVF_UNF) >> SEG1.VIC.ICL_COR_OVF_UNF_OFFSET
        FIELD_SNK = (ICL_COR & SEG1.VIC.ICL_COR_SNK) >> SEG1.VIC.ICL_COR_SNK_OFFSET
        FIELD_SRC = (ICL_COR & SEG1.VIC.ICL_COR_SRC) >> SEG1.VIC.ICL_COR_SRC_OFFSET

        return ['%8s%5s%5s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_SNK)[-4:],ltoa(FIELD_SRC)[-4:])]

################################################################################
#
class ICL_REF:

    @staticmethod
    def description():
        return ['%5s%5s' % ('SNK', 'SRC'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(ICL_REF):

        FIELD_SNK = (ICL_REF & SEG1.VIC.ICL_REF_SNK) >> SEG1.VIC.ICL_REF_SNK_OFFSET
        FIELD_SRC = (ICL_REF & SEG1.VIC.ICL_REF_SRC) >> SEG1.VIC.ICL_REF_SRC_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_SNK)[-4:],ltoa(FIELD_SRC)[-4:])]

################################################################################
#
class ILA_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%4s%5s%5s%5s%4s' % ('DRST', 'MXB', 'MXP', 'LEN', 'DONE', 'TRGD', 'ARM'),'%5s%4s%4s%5s%5s%5s%4s' % ('----', '---', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(ILA_CSR):

        FIELD_DRST = (ILA_CSR & SEG1.VIC.ILA_CSR_DRST) >> SEG1.VIC.ILA_CSR_DRST_OFFSET
        FIELD_MXB = (ILA_CSR & SEG1.VIC.ILA_CSR_MXB) >> SEG1.VIC.ILA_CSR_MXB_OFFSET
        FIELD_MXP = (ILA_CSR & SEG1.VIC.ILA_CSR_MXP) >> SEG1.VIC.ILA_CSR_MXP_OFFSET
        FIELD_LEN = (ILA_CSR & SEG1.VIC.ILA_CSR_LEN) >> SEG1.VIC.ILA_CSR_LEN_OFFSET
        FIELD_DONE = (ILA_CSR & SEG1.VIC.ILA_CSR_DONE) >> SEG1.VIC.ILA_CSR_DONE_OFFSET
        FIELD_TRGD = (ILA_CSR & SEG1.VIC.ILA_CSR_TRGD) >> SEG1.VIC.ILA_CSR_TRGD_OFFSET
        FIELD_ARM = (ILA_CSR & SEG1.VIC.ILA_CSR_ARM) >> SEG1.VIC.ILA_CSR_ARM_OFFSET

        return ['%5s%4s%4s%5s%5s%5s%4s' % (ltoa(FIELD_DRST)[-1:],ltoa(FIELD_MXB)[-2:],ltoa(FIELD_MXP)[-1:],ltoa(FIELD_LEN)[-4:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_TRGD)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class ILA_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_DAT):

        FIELD_DAT = (ILA_DAT & SEG1.VIC.ILA_DAT_DAT) >> SEG1.VIC.ILA_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_DAT_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('BLOCK', 'PTR'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(ILA_DAT_P):

        FIELD_BLOCK = (ILA_DAT_P & SEG1.VIC.ILA_DAT_P_BLOCK) >> SEG1.VIC.ILA_DAT_P_BLOCK_OFFSET
        FIELD_PTR = (ILA_DAT_P & SEG1.VIC.ILA_DAT_P_PTR) >> SEG1.VIC.ILA_DAT_P_PTR_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_BLOCK)[-2:],ltoa(FIELD_PTR)[-4:])]

################################################################################
#
class ILA_TRG_HO:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MATCHNUM', 'DAT'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(ILA_TRG_HO):

        FIELD_MATCHNUM = (ILA_TRG_HO & SEG1.VIC.ILA_TRG_HO_MATCHNUM) >> SEG1.VIC.ILA_TRG_HO_MATCHNUM_OFFSET
        FIELD_DAT = (ILA_TRG_HO & SEG1.VIC.ILA_TRG_HO_DAT) >> SEG1.VIC.ILA_TRG_HO_DAT_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MATCHNUM)[-4:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ILA_TRG_LOC:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(ILA_TRG_LOC):

        FIELD_ADR = (ILA_TRG_LOC & SEG1.VIC.ILA_TRG_LOC_ADR) >> SEG1.VIC.ILA_TRG_LOC_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class ILA_TRG_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_MSK):

        FIELD_DAT = (ILA_TRG_MSK & SEG1.VIC.ILA_TRG_MSK_DAT) >> SEG1.VIC.ILA_TRG_MSK_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_TRG_VAL:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_VAL):

        FIELD_DAT = (ILA_TRG_VAL & SEG1.VIC.ILA_TRG_VAL_DAT) >> SEG1.VIC.ILA_TRG_VAL_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class INT_DISCON_CTL:

    @staticmethod
    def description():
        return ['%11s%12s%9s' % ('FV_RNG_TMR', 'FV_MODE_TMR', 'IRNG_TMR'),'%11s%12s%9s' % ('----------', '-----------', '--------')]

    @staticmethod
    def decode(INT_DISCON_CTL):

        FIELD_FV_RNG_TMR = (INT_DISCON_CTL & SEG1.VIC.INT_DISCON_CTL_FV_RNG_TMR) >> SEG1.VIC.INT_DISCON_CTL_FV_RNG_TMR_OFFSET
        FIELD_FV_MODE_TMR = (INT_DISCON_CTL & SEG1.VIC.INT_DISCON_CTL_FV_MODE_TMR) >> SEG1.VIC.INT_DISCON_CTL_FV_MODE_TMR_OFFSET
        FIELD_IRNG_TMR = (INT_DISCON_CTL & SEG1.VIC.INT_DISCON_CTL_IRNG_TMR) >> SEG1.VIC.INT_DISCON_CTL_IRNG_TMR_OFFSET

        return ['%11s%12s%9s' % (ltoa(FIELD_FV_RNG_TMR)[-2:],ltoa(FIELD_FV_MODE_TMR)[-2:],ltoa(FIELD_IRNG_TMR)[-2:])]

################################################################################
#
class IORLY_SE:

    @staticmethod
    def description():
        return ['%5s%9s%9s%7s%9s%9s%6s%8s%5s%5s%7s%7s%7s' % ('BUSY', 'TEST_SDO', 'HS_CLS_L', 'HF_CAL', 'HS_CAL_L', 'LS_CAL_L', 'A_ALT', 'INST_HF', 'B_HF', 'A_HF', 'B_HS_L', 'A_HS_L', 'A_LS_L'),'%5s%9s%9s%7s%9s%9s%6s%8s%5s%5s%7s%7s%7s' % ('----', '--------', '--------', '------', '--------', '--------', '-----', '-------', '----', '----', '------', '------', '------')]

    @staticmethod
    def decode(IORLY_SE):

        FIELD_BUSY = (IORLY_SE & SEG1.VIC.IORLY_SE_BUSY) >> SEG1.VIC.IORLY_SE_BUSY_OFFSET
        FIELD_TEST_SDO = (IORLY_SE & SEG1.VIC.IORLY_SE_TEST_SDO) >> SEG1.VIC.IORLY_SE_TEST_SDO_OFFSET
        FIELD_HS_CLS_L = (IORLY_SE & SEG1.VIC.IORLY_SE_HS_CLS_L) >> SEG1.VIC.IORLY_SE_HS_CLS_L_OFFSET
        FIELD_HF_CAL = (IORLY_SE & SEG1.VIC.IORLY_SE_HF_CAL) >> SEG1.VIC.IORLY_SE_HF_CAL_OFFSET
        FIELD_HS_CAL_L = (IORLY_SE & SEG1.VIC.IORLY_SE_HS_CAL_L) >> SEG1.VIC.IORLY_SE_HS_CAL_L_OFFSET
        FIELD_LS_CAL_L = (IORLY_SE & SEG1.VIC.IORLY_SE_LS_CAL_L) >> SEG1.VIC.IORLY_SE_LS_CAL_L_OFFSET
        FIELD_A_ALT = (IORLY_SE & SEG1.VIC.IORLY_SE_A_ALT) >> SEG1.VIC.IORLY_SE_A_ALT_OFFSET
        FIELD_INST_HF = (IORLY_SE & SEG1.VIC.IORLY_SE_INST_HF) >> SEG1.VIC.IORLY_SE_INST_HF_OFFSET
        FIELD_B_HF = (IORLY_SE & SEG1.VIC.IORLY_SE_B_HF) >> SEG1.VIC.IORLY_SE_B_HF_OFFSET
        FIELD_A_HF = (IORLY_SE & SEG1.VIC.IORLY_SE_A_HF) >> SEG1.VIC.IORLY_SE_A_HF_OFFSET
        FIELD_B_HS_L = (IORLY_SE & SEG1.VIC.IORLY_SE_B_HS_L) >> SEG1.VIC.IORLY_SE_B_HS_L_OFFSET
        FIELD_A_HS_L = (IORLY_SE & SEG1.VIC.IORLY_SE_A_HS_L) >> SEG1.VIC.IORLY_SE_A_HS_L_OFFSET
        FIELD_A_LS_L = (IORLY_SE & SEG1.VIC.IORLY_SE_A_LS_L) >> SEG1.VIC.IORLY_SE_A_LS_L_OFFSET

        return ['%5s%9s%9s%7s%9s%9s%6s%8s%5s%5s%7s%7s%7s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_TEST_SDO)[-1:],ltoa(FIELD_HS_CLS_L)[-1:],ltoa(FIELD_HF_CAL)[-1:],ltoa(FIELD_HS_CAL_L)[-1:],ltoa(FIELD_LS_CAL_L)[-1:],ltoa(FIELD_A_ALT)[-1:],ltoa(FIELD_INST_HF)[-1:],ltoa(FIELD_B_HF)[-1:],ltoa(FIELD_A_HF)[-1:],ltoa(FIELD_B_HS_L)[-1:],ltoa(FIELD_A_HS_L)[-1:],ltoa(FIELD_A_LS_L)[-1:])]

################################################################################
#
class IO_PREV:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(IO_PREV):

        FIELD_VAL = (IO_PREV & SEG1.VIC.IO_PREV_VAL) >> SEG1.VIC.IO_PREV_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class IO_PREV_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(IO_PREV_P):

        FIELD_PTR = (IO_PREV_P & SEG1.VIC.IO_PREV_P_PTR) >> SEG1.VIC.IO_PREV_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-1:])]

################################################################################
#
class ITRG_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % ('ERRB', 'ERRA', 'DLYIP', 'ARMED', 'BUSY', 'CTRM', 'CTR', 'DLY'),'%5s%5s%6s%6s%5s%5s%4s%6s' % ('----', '----', '-----', '-----', '----', '----', '---', '-----')]

    @staticmethod
    def decode(ITRG_CSR):

        FIELD_ERRB = (ITRG_CSR & SEG1.VIC.ITRG_CSR_ERRB) >> SEG1.VIC.ITRG_CSR_ERRB_OFFSET
        FIELD_ERRA = (ITRG_CSR & SEG1.VIC.ITRG_CSR_ERRA) >> SEG1.VIC.ITRG_CSR_ERRA_OFFSET
        FIELD_DLYIP = (ITRG_CSR & SEG1.VIC.ITRG_CSR_DLYIP) >> SEG1.VIC.ITRG_CSR_DLYIP_OFFSET
        FIELD_ARMED = (ITRG_CSR & SEG1.VIC.ITRG_CSR_ARMED) >> SEG1.VIC.ITRG_CSR_ARMED_OFFSET
        FIELD_BUSY = (ITRG_CSR & SEG1.VIC.ITRG_CSR_BUSY) >> SEG1.VIC.ITRG_CSR_BUSY_OFFSET
        FIELD_CTRM = (ITRG_CSR & SEG1.VIC.ITRG_CSR_CTRM) >> SEG1.VIC.ITRG_CSR_CTRM_OFFSET
        FIELD_CTR = (ITRG_CSR & SEG1.VIC.ITRG_CSR_CTR) >> SEG1.VIC.ITRG_CSR_CTR_OFFSET
        FIELD_DLY = (ITRG_CSR & SEG1.VIC.ITRG_CSR_DLY) >> SEG1.VIC.ITRG_CSR_DLY_OFFSET

        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % (ltoa(FIELD_ERRB)[-1:],ltoa(FIELD_ERRA)[-1:],ltoa(FIELD_DLYIP)[-1:],ltoa(FIELD_ARMED)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CTRM)[-1:],ltoa(FIELD_CTR)[-1:],ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class ITRG_CSR_P:

    @staticmethod
    def description():
        return ['%4s%6s%4s' % ('MAX', 'ENEVA', 'NUM'),'%4s%6s%4s' % ('---', '-----', '---')]

    @staticmethod
    def decode(ITRG_CSR_P):

        FIELD_MAX = (ITRG_CSR_P & SEG1.VIC.ITRG_CSR_P_MAX) >> SEG1.VIC.ITRG_CSR_P_MAX_OFFSET
        FIELD_ENEVA = (ITRG_CSR_P & SEG1.VIC.ITRG_CSR_P_ENEVA) >> SEG1.VIC.ITRG_CSR_P_ENEVA_OFFSET
        FIELD_NUM = (ITRG_CSR_P & SEG1.VIC.ITRG_CSR_P_NUM) >> SEG1.VIC.ITRG_CSR_P_NUM_OFFSET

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
class MVD_ADC_CSR:

    @staticmethod
    def description():
        return ['%13s%13s' % ('MVD2_ADC_ACT', 'MVD1_ADC_ACT'),'%13s%13s' % ('------------', '------------')]

    @staticmethod
    def decode(MVD_ADC_CSR):

        FIELD_MVD2_ADC_ACT = (MVD_ADC_CSR & SEG1.VIC.MVD_ADC_CSR_MVD2_ADC_ACT) >> SEG1.VIC.MVD_ADC_CSR_MVD2_ADC_ACT_OFFSET
        FIELD_MVD1_ADC_ACT = (MVD_ADC_CSR & SEG1.VIC.MVD_ADC_CSR_MVD1_ADC_ACT) >> SEG1.VIC.MVD_ADC_CSR_MVD1_ADC_ACT_OFFSET

        return ['%13s%13s' % (ltoa(FIELD_MVD2_ADC_ACT)[-2:],ltoa(FIELD_MVD1_ADC_ACT)[-2:])]

################################################################################
#
class MVD_SAMPLE_INT:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(MVD_SAMPLE_INT):

        FIELD_VAL = (MVD_SAMPLE_INT & SEG1.VIC.MVD_SAMPLE_INT_VAL) >> SEG1.VIC.MVD_SAMPLE_INT_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PULSE_STAT:

    @staticmethod
    def description():
        return ['%5s' % ('BUSY',),'%5s' % ('----',)]

    @staticmethod
    def decode(PULSE_STAT):

        FIELD_BUSY = (PULSE_STAT & SEG1.VIC.PULSE_STAT_BUSY) >> SEG1.VIC.PULSE_STAT_BUSY_OFFSET

        return ['%5s' % (ltoa(FIELD_BUSY)[-4:])]

################################################################################
#
class RAIL_COR:

    @staticmethod
    def description():
        return ['%8s%5s%5s' % ('OVF_UNF', 'POS', 'NEG'),'%8s%5s%5s' % ('-------', '----', '----')]

    @staticmethod
    def decode(RAIL_COR):

        FIELD_OVF_UNF = (RAIL_COR & SEG1.VIC.RAIL_COR_OVF_UNF) >> SEG1.VIC.RAIL_COR_OVF_UNF_OFFSET
        FIELD_POS = (RAIL_COR & SEG1.VIC.RAIL_COR_POS) >> SEG1.VIC.RAIL_COR_POS_OFFSET
        FIELD_NEG = (RAIL_COR & SEG1.VIC.RAIL_COR_NEG) >> SEG1.VIC.RAIL_COR_NEG_OFFSET

        return ['%8s%5s%5s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_POS)[-4:],ltoa(FIELD_NEG)[-4:])]

################################################################################
#
class RAIL_CSR:

    @staticmethod
    def description():
        return ['%14s%14s%14s%14s%12s%16s%9s%7s%9s' % ('HVAUTHZD_ERR4', 'HVAUTHZD_ERR3', 'HVAUTHZD_ERR2', 'HVAUTHZD_ERR1', 'RAIL_CAL_EN', 'RAIL_SETTLE_BSY', 'SLOW_SPI', 'BYPASS', 'RAIL_BSY'),'%14s%14s%14s%14s%12s%16s%9s%7s%9s' % ('-------------', '-------------', '-------------', '-------------', '-----------', '---------------', '--------', '------', '--------')]

    @staticmethod
    def decode(RAIL_CSR):

        FIELD_HVAUTHZD_ERR4 = (RAIL_CSR & SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR4) >> SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR4_OFFSET
        FIELD_HVAUTHZD_ERR3 = (RAIL_CSR & SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR3) >> SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR3_OFFSET
        FIELD_HVAUTHZD_ERR2 = (RAIL_CSR & SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR2) >> SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR2_OFFSET
        FIELD_HVAUTHZD_ERR1 = (RAIL_CSR & SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR1) >> SEG1.VIC.RAIL_CSR_HVAUTHZD_ERR1_OFFSET
        FIELD_RAIL_CAL_EN = (RAIL_CSR & SEG1.VIC.RAIL_CSR_RAIL_CAL_EN) >> SEG1.VIC.RAIL_CSR_RAIL_CAL_EN_OFFSET
        FIELD_RAIL_SETTLE_BSY = (RAIL_CSR & SEG1.VIC.RAIL_CSR_RAIL_SETTLE_BSY) >> SEG1.VIC.RAIL_CSR_RAIL_SETTLE_BSY_OFFSET
        FIELD_SLOW_SPI = (RAIL_CSR & SEG1.VIC.RAIL_CSR_SLOW_SPI) >> SEG1.VIC.RAIL_CSR_SLOW_SPI_OFFSET
        FIELD_BYPASS = (RAIL_CSR & SEG1.VIC.RAIL_CSR_BYPASS) >> SEG1.VIC.RAIL_CSR_BYPASS_OFFSET
        FIELD_RAIL_BSY = (RAIL_CSR & SEG1.VIC.RAIL_CSR_RAIL_BSY) >> SEG1.VIC.RAIL_CSR_RAIL_BSY_OFFSET

        return ['%14s%14s%14s%14s%12s%16s%9s%7s%9s' % (ltoa(FIELD_HVAUTHZD_ERR4)[-1:],ltoa(FIELD_HVAUTHZD_ERR3)[-1:],ltoa(FIELD_HVAUTHZD_ERR2)[-1:],ltoa(FIELD_HVAUTHZD_ERR1)[-1:],ltoa(FIELD_RAIL_CAL_EN)[-1:],ltoa(FIELD_RAIL_SETTLE_BSY)[-1:],ltoa(FIELD_SLOW_SPI)[-1:],ltoa(FIELD_BYPASS)[-1:],ltoa(FIELD_RAIL_BSY)[-1:])]

################################################################################
#
class RAIL_DCSYNC_CMP:

    @staticmethod
    def description():
        return ['%5s%5s' % ('POS', 'NEG'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(RAIL_DCSYNC_CMP):

        FIELD_POS = (RAIL_DCSYNC_CMP & SEG1.VIC.RAIL_DCSYNC_CMP_POS) >> SEG1.VIC.RAIL_DCSYNC_CMP_POS_OFFSET
        FIELD_NEG = (RAIL_DCSYNC_CMP & SEG1.VIC.RAIL_DCSYNC_CMP_NEG) >> SEG1.VIC.RAIL_DCSYNC_CMP_NEG_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_POS)[-4:],ltoa(FIELD_NEG)[-4:])]

################################################################################
#
class RAIL_DCSYNC_NEG:

    @staticmethod
    def description():
        return ['%4s%4s' % ('HI', 'LO'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(RAIL_DCSYNC_NEG):

        FIELD_HI = (RAIL_DCSYNC_NEG & SEG1.VIC.RAIL_DCSYNC_NEG_HI) >> SEG1.VIC.RAIL_DCSYNC_NEG_HI_OFFSET
        FIELD_LO = (RAIL_DCSYNC_NEG & SEG1.VIC.RAIL_DCSYNC_NEG_LO) >> SEG1.VIC.RAIL_DCSYNC_NEG_LO_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_HI)[-3:],ltoa(FIELD_LO)[-3:])]

################################################################################
#
class RAIL_DCSYNC_POS:

    @staticmethod
    def description():
        return ['%4s%4s' % ('HI', 'LO'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(RAIL_DCSYNC_POS):

        FIELD_HI = (RAIL_DCSYNC_POS & SEG1.VIC.RAIL_DCSYNC_POS_HI) >> SEG1.VIC.RAIL_DCSYNC_POS_HI_OFFSET
        FIELD_LO = (RAIL_DCSYNC_POS & SEG1.VIC.RAIL_DCSYNC_POS_LO) >> SEG1.VIC.RAIL_DCSYNC_POS_LO_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_HI)[-3:],ltoa(FIELD_LO)[-3:])]

################################################################################
#
class RAIL_DCSYNC_RAMP:

    @staticmethod
    def description():
        return ['%5s%5s' % ('STEP', 'SKIP'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(RAIL_DCSYNC_RAMP):

        FIELD_STEP = (RAIL_DCSYNC_RAMP & SEG1.VIC.RAIL_DCSYNC_RAMP_STEP) >> SEG1.VIC.RAIL_DCSYNC_RAMP_STEP_OFFSET
        FIELD_SKIP = (RAIL_DCSYNC_RAMP & SEG1.VIC.RAIL_DCSYNC_RAMP_SKIP) >> SEG1.VIC.RAIL_DCSYNC_RAMP_SKIP_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_STEP)[-1:],ltoa(FIELD_SKIP)[-1:])]

################################################################################
#
class RAIL_IQ:

    @staticmethod
    def description():
        return ['%4s%4s' % ('IQ2', 'IQ1'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(RAIL_IQ):

        FIELD_IQ2 = (RAIL_IQ & SEG1.VIC.RAIL_IQ_IQ2) >> SEG1.VIC.RAIL_IQ_IQ2_OFFSET
        FIELD_IQ1 = (RAIL_IQ & SEG1.VIC.RAIL_IQ_IQ1) >> SEG1.VIC.RAIL_IQ_IQ1_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_IQ2)[-3:],ltoa(FIELD_IQ1)[-3:])]

################################################################################
#
class RAIL_NEG_COEFF:

    @staticmethod
    def description():
        return ['%5s%7s' % ('GAIN', 'OFFSET'),'%5s%7s' % ('----', '------')]

    @staticmethod
    def decode(RAIL_NEG_COEFF):

        FIELD_GAIN = (RAIL_NEG_COEFF & SEG1.VIC.RAIL_NEG_COEFF_GAIN) >> SEG1.VIC.RAIL_NEG_COEFF_GAIN_OFFSET
        FIELD_OFFSET = (RAIL_NEG_COEFF & SEG1.VIC.RAIL_NEG_COEFF_OFFSET) >> SEG1.VIC.RAIL_NEG_COEFF_OFFSET_OFFSET

        return ['%5s%7s' % (ltoa(FIELD_GAIN)[-4:],ltoa(FIELD_OFFSET)[-4:])]

################################################################################
#
class RAIL_OVF_LIM:

    @staticmethod
    def description():
        return ['%5s%5s' % ('POS', 'NEG'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(RAIL_OVF_LIM):

        FIELD_POS = (RAIL_OVF_LIM & SEG1.VIC.RAIL_OVF_LIM_POS) >> SEG1.VIC.RAIL_OVF_LIM_POS_OFFSET
        FIELD_NEG = (RAIL_OVF_LIM & SEG1.VIC.RAIL_OVF_LIM_NEG) >> SEG1.VIC.RAIL_OVF_LIM_NEG_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_POS)[-4:],ltoa(FIELD_NEG)[-4:])]

################################################################################
#
class RAIL_POS_COEFF:

    @staticmethod
    def description():
        return ['%5s%7s' % ('GAIN', 'OFFSET'),'%5s%7s' % ('----', '------')]

    @staticmethod
    def decode(RAIL_POS_COEFF):

        FIELD_GAIN = (RAIL_POS_COEFF & SEG1.VIC.RAIL_POS_COEFF_GAIN) >> SEG1.VIC.RAIL_POS_COEFF_GAIN_OFFSET
        FIELD_OFFSET = (RAIL_POS_COEFF & SEG1.VIC.RAIL_POS_COEFF_OFFSET) >> SEG1.VIC.RAIL_POS_COEFF_OFFSET_OFFSET

        return ['%5s%7s' % (ltoa(FIELD_GAIN)[-4:],ltoa(FIELD_OFFSET)[-4:])]

################################################################################
#
class RAIL_REF:

    @staticmethod
    def description():
        return ['%6s%5s%5s' % ('EN100', 'POS', 'NEG'),'%6s%5s%5s' % ('-----', '----', '----')]

    @staticmethod
    def decode(RAIL_REF):

        FIELD_EN100 = (RAIL_REF & SEG1.VIC.RAIL_REF_EN100) >> SEG1.VIC.RAIL_REF_EN100_OFFSET
        FIELD_POS = (RAIL_REF & SEG1.VIC.RAIL_REF_POS) >> SEG1.VIC.RAIL_REF_POS_OFFSET
        FIELD_NEG = (RAIL_REF & SEG1.VIC.RAIL_REF_NEG) >> SEG1.VIC.RAIL_REF_NEG_OFFSET

        return ['%6s%5s%5s' % (ltoa(FIELD_EN100)[-1:],ltoa(FIELD_POS)[-4:],ltoa(FIELD_NEG)[-4:])]

################################################################################
#
class RAIL_TIMERS:

    @staticmethod
    def description():
        return ['%5s%8s' % ('RAMP', 'HOLDOFF'),'%5s%8s' % ('----', '-------')]

    @staticmethod
    def decode(RAIL_TIMERS):

        FIELD_RAMP = (RAIL_TIMERS & SEG1.VIC.RAIL_TIMERS_RAMP) >> SEG1.VIC.RAIL_TIMERS_RAMP_OFFSET
        FIELD_HOLDOFF = (RAIL_TIMERS & SEG1.VIC.RAIL_TIMERS_HOLDOFF) >> SEG1.VIC.RAIL_TIMERS_HOLDOFF_OFFSET

        return ['%5s%8s' % (ltoa(FIELD_RAMP)[-3:],ltoa(FIELD_HOLDOFF)[-3:])]

################################################################################
#
class RAIL_VBOOST:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(RAIL_VBOOST):

        FIELD_VAL = (RAIL_VBOOST & SEG1.VIC.RAIL_VBOOST_VAL) >> SEG1.VIC.RAIL_VBOOST_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class RDSIZE:

    @staticmethod
    def description():
        return ['%7s%9s' % ('ENABLE', 'VAL'),'%7s%9s' % ('------', '--------')]

    @staticmethod
    def decode(RDSIZE):

        FIELD_ENABLE = (RDSIZE & SEG1.VIC.RDSIZE_ENABLE) >> SEG1.VIC.RDSIZE_ENABLE_OFFSET
        FIELD_VAL = (RDSIZE & SEG1.VIC.RDSIZE_VAL) >> SEG1.VIC.RDSIZE_VAL_OFFSET

        return ['%7s%9s' % (ltoa(FIELD_ENABLE)[-1:],ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class RLY_CAL:

    @staticmethod
    def description():
        return ['%15s%13s%12s%11s%13s%12s%11s%13s%15s%13s%12s%11s%13s%12s%11s%13s' % ('HS_CAL_GANGING', 'HS_CAL_500MA', 'HS_CAL_50MA', 'HS_CAL_5MA', 'HS_CAL_500UA', 'HS_CAL_50UA', 'HS_CAL_5UA', 'HS_CAL_500NA', 'HF_CAL_GANGING', 'HF_CAL_500MA', 'HF_CAL_50MA', 'HF_CAL_5MA', 'HF_CAL_500UA', 'HF_CAL_50UA', 'HF_CAL_5UA', 'HF_CAL_500NA'),'%15s%13s%12s%11s%13s%12s%11s%13s%15s%13s%12s%11s%13s%12s%11s%13s' % ('--------------', '------------', '-----------', '----------', '------------', '-----------', '----------', '------------', '--------------', '------------', '-----------', '----------', '------------', '-----------', '----------', '------------')]

    @staticmethod
    def decode(RLY_CAL):

        FIELD_HS_CAL_GANGING = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_GANGING) >> SEG1.VIC.RLY_CAL_HS_CAL_GANGING_OFFSET
        FIELD_HS_CAL_500MA = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_500MA) >> SEG1.VIC.RLY_CAL_HS_CAL_500MA_OFFSET
        FIELD_HS_CAL_50MA = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_50MA) >> SEG1.VIC.RLY_CAL_HS_CAL_50MA_OFFSET
        FIELD_HS_CAL_5MA = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_5MA) >> SEG1.VIC.RLY_CAL_HS_CAL_5MA_OFFSET
        FIELD_HS_CAL_500UA = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_500UA) >> SEG1.VIC.RLY_CAL_HS_CAL_500UA_OFFSET
        FIELD_HS_CAL_50UA = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_50UA) >> SEG1.VIC.RLY_CAL_HS_CAL_50UA_OFFSET
        FIELD_HS_CAL_5UA = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_5UA) >> SEG1.VIC.RLY_CAL_HS_CAL_5UA_OFFSET
        FIELD_HS_CAL_500NA = (RLY_CAL & SEG1.VIC.RLY_CAL_HS_CAL_500NA) >> SEG1.VIC.RLY_CAL_HS_CAL_500NA_OFFSET
        FIELD_HF_CAL_GANGING = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_GANGING) >> SEG1.VIC.RLY_CAL_HF_CAL_GANGING_OFFSET
        FIELD_HF_CAL_500MA = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_500MA) >> SEG1.VIC.RLY_CAL_HF_CAL_500MA_OFFSET
        FIELD_HF_CAL_50MA = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_50MA) >> SEG1.VIC.RLY_CAL_HF_CAL_50MA_OFFSET
        FIELD_HF_CAL_5MA = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_5MA) >> SEG1.VIC.RLY_CAL_HF_CAL_5MA_OFFSET
        FIELD_HF_CAL_500UA = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_500UA) >> SEG1.VIC.RLY_CAL_HF_CAL_500UA_OFFSET
        FIELD_HF_CAL_50UA = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_50UA) >> SEG1.VIC.RLY_CAL_HF_CAL_50UA_OFFSET
        FIELD_HF_CAL_5UA = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_5UA) >> SEG1.VIC.RLY_CAL_HF_CAL_5UA_OFFSET
        FIELD_HF_CAL_500NA = (RLY_CAL & SEG1.VIC.RLY_CAL_HF_CAL_500NA) >> SEG1.VIC.RLY_CAL_HF_CAL_500NA_OFFSET

        return ['%15s%13s%12s%11s%13s%12s%11s%13s%15s%13s%12s%11s%13s%12s%11s%13s' % (ltoa(FIELD_HS_CAL_GANGING)[-1:],ltoa(FIELD_HS_CAL_500MA)[-1:],ltoa(FIELD_HS_CAL_50MA)[-1:],ltoa(FIELD_HS_CAL_5MA)[-1:],ltoa(FIELD_HS_CAL_500UA)[-1:],ltoa(FIELD_HS_CAL_50UA)[-1:],ltoa(FIELD_HS_CAL_5UA)[-1:],ltoa(FIELD_HS_CAL_500NA)[-1:],ltoa(FIELD_HF_CAL_GANGING)[-1:],ltoa(FIELD_HF_CAL_500MA)[-1:],ltoa(FIELD_HF_CAL_50MA)[-1:],ltoa(FIELD_HF_CAL_5MA)[-1:],ltoa(FIELD_HF_CAL_500UA)[-1:],ltoa(FIELD_HF_CAL_50UA)[-1:],ltoa(FIELD_HF_CAL_5UA)[-1:],ltoa(FIELD_HF_CAL_500NA)[-1:])]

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

        FIELD_DATA = (RSRC_MSK & SEG1.VIC.RSRC_MSK_DATA) >> SEG1.VIC.RSRC_MSK_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class RSRC_MSK_P:

    @staticmethod
    def description():
        return ['%14s%14s%5s%4s%4s' % ('SBUS_LFSR_SPD', 'SBUS_LFSR_ERR', 'MAXR', 'CLR', 'ADR'),'%14s%14s%5s%4s%4s' % ('-------------', '-------------', '----', '---', '---')]

    @staticmethod
    def decode(RSRC_MSK_P):

        FIELD_SBUS_LFSR_SPD = (RSRC_MSK_P & SEG1.VIC.RSRC_MSK_P_SBUS_LFSR_SPD) >> SEG1.VIC.RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET
        FIELD_SBUS_LFSR_ERR = (RSRC_MSK_P & SEG1.VIC.RSRC_MSK_P_SBUS_LFSR_ERR) >> SEG1.VIC.RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET
        FIELD_MAXR = (RSRC_MSK_P & SEG1.VIC.RSRC_MSK_P_MAXR) >> SEG1.VIC.RSRC_MSK_P_MAXR_OFFSET
        FIELD_CLR = (RSRC_MSK_P & SEG1.VIC.RSRC_MSK_P_CLR) >> SEG1.VIC.RSRC_MSK_P_CLR_OFFSET
        FIELD_ADR = (RSRC_MSK_P & SEG1.VIC.RSRC_MSK_P_ADR) >> SEG1.VIC.RSRC_MSK_P_ADR_OFFSET

        return ['%14s%14s%5s%4s%4s' % (ltoa(FIELD_SBUS_LFSR_SPD)[-1:],ltoa(FIELD_SBUS_LFSR_ERR)[-1:],ltoa(FIELD_MAXR)[-3:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class SAMPLE_CNT:

    @staticmethod
    def description():
        return ['%11s%6s' % ('DIG_TR_ERR', 'VAL'),'%11s%6s' % ('----------', '-----')]

    @staticmethod
    def decode(SAMPLE_CNT):

        FIELD_DIG_TR_ERR = (SAMPLE_CNT & SEG1.VIC.SAMPLE_CNT_DIG_TR_ERR) >> SEG1.VIC.SAMPLE_CNT_DIG_TR_ERR_OFFSET
        FIELD_VAL = (SAMPLE_CNT & SEG1.VIC.SAMPLE_CNT_VAL) >> SEG1.VIC.SAMPLE_CNT_VAL_OFFSET

        return ['%11s%6s' % (ltoa(FIELD_DIG_TR_ERR)[-1:],ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class SBSLV_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(SBSLV_REV):

        FIELD_MAJOR = (SBSLV_REV & SEG1.VIC.SBSLV_REV_MAJOR) >> SEG1.VIC.SBSLV_REV_MAJOR_OFFSET
        FIELD_MINOR = (SBSLV_REV & SEG1.VIC.SBSLV_REV_MINOR) >> SEG1.VIC.SBSLV_REV_MINOR_OFFSET
        FIELD_REV = (SBSLV_REV & SEG1.VIC.SBSLV_REV_REV) >> SEG1.VIC.SBSLV_REV_REV_OFFSET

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

        FIELD_SEED = (SBUS_LFSR & SEG1.VIC.SBUS_LFSR_SEED) >> SEG1.VIC.SBUS_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SBUS_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSRU):

        FIELD_SEED = (SBUS_LFSRU & SEG1.VIC.SBUS_LFSRU_SEED) >> SEG1.VIC.SBUS_LFSRU_SEED_OFFSET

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
class SETTLE_CTL:

    @staticmethod
    def description():
        return ['%11s%10s%5s%17s' % ('CAPTURE_EN', 'RANGE_ERR', 'NWPS', 'CAPTURE_COMPLETE'),'%11s%10s%5s%17s' % ('----------', '---------', '----', '----------------')]

    @staticmethod
    def decode(SETTLE_CTL):

        FIELD_CAPTURE_EN = (SETTLE_CTL & SEG1.VIC.SETTLE_CTL_CAPTURE_EN) >> SEG1.VIC.SETTLE_CTL_CAPTURE_EN_OFFSET
        FIELD_RANGE_ERR = (SETTLE_CTL & SEG1.VIC.SETTLE_CTL_RANGE_ERR) >> SEG1.VIC.SETTLE_CTL_RANGE_ERR_OFFSET
        FIELD_NWPS = (SETTLE_CTL & SEG1.VIC.SETTLE_CTL_NWPS) >> SEG1.VIC.SETTLE_CTL_NWPS_OFFSET
        FIELD_CAPTURE_COMPLETE = (SETTLE_CTL & SEG1.VIC.SETTLE_CTL_CAPTURE_COMPLETE) >> SEG1.VIC.SETTLE_CTL_CAPTURE_COMPLETE_OFFSET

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
class SW_CAL:

    @staticmethod
    def description():
        return ['%12s%12s%12s%12s%10s' % ('HS_LS_MUX_0', 'HS_LS_MUX_1', 'HS_LS_MUX_2', 'HS_LS_CAL_L', 'HF_LF_CAL'),'%12s%12s%12s%12s%10s' % ('-----------', '-----------', '-----------', '-----------', '---------')]

    @staticmethod
    def decode(SW_CAL):

        FIELD_HS_LS_MUX_0 = (SW_CAL & SEG1.VIC.SW_CAL_HS_LS_MUX_0) >> SEG1.VIC.SW_CAL_HS_LS_MUX_0_OFFSET
        FIELD_HS_LS_MUX_1 = (SW_CAL & SEG1.VIC.SW_CAL_HS_LS_MUX_1) >> SEG1.VIC.SW_CAL_HS_LS_MUX_1_OFFSET
        FIELD_HS_LS_MUX_2 = (SW_CAL & SEG1.VIC.SW_CAL_HS_LS_MUX_2) >> SEG1.VIC.SW_CAL_HS_LS_MUX_2_OFFSET
        FIELD_HS_LS_CAL_L = (SW_CAL & SEG1.VIC.SW_CAL_HS_LS_CAL_L) >> SEG1.VIC.SW_CAL_HS_LS_CAL_L_OFFSET
        FIELD_HF_LF_CAL = (SW_CAL & SEG1.VIC.SW_CAL_HF_LF_CAL) >> SEG1.VIC.SW_CAL_HF_LF_CAL_OFFSET

        return ['%12s%12s%12s%12s%10s' % (ltoa(FIELD_HS_LS_MUX_0)[-1:],ltoa(FIELD_HS_LS_MUX_1)[-1:],ltoa(FIELD_HS_LS_MUX_2)[-1:],ltoa(FIELD_HS_LS_CAL_L)[-1:],ltoa(FIELD_HF_LF_CAL)[-1:])]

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
class TM_CMPH:

    @staticmethod
    def description():
        return ['%5s%5s' % ('MVMI', 'VAL'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(TM_CMPH):

        FIELD_MVMI = (TM_CMPH & SEG1.VIC.TM_CMPH_MVMI) >> SEG1.VIC.TM_CMPH_MVMI_OFFSET
        FIELD_VAL = (TM_CMPH & SEG1.VIC.TM_CMPH_VAL) >> SEG1.VIC.TM_CMPH_VAL_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_MVMI)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TM_CMPL:

    @staticmethod
    def description():
        return ['%5s%5s' % ('MVMI', 'VAL'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(TM_CMPL):

        FIELD_MVMI = (TM_CMPL & SEG1.VIC.TM_CMPL_MVMI) >> SEG1.VIC.TM_CMPL_MVMI_OFFSET
        FIELD_VAL = (TM_CMPL & SEG1.VIC.TM_CMPL_VAL) >> SEG1.VIC.TM_CMPL_VAL_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_MVMI)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TM_CMP_STAT:

    @staticmethod
    def description():
        return ['%11s%11s%11s%11s%11s%11s%11s%10s%10s%10s%10s%10s%10s%10s%10s%10s' % ('CHI_CLO_16', 'CHI_CLO_15', 'CHI_CLO_14', 'CHI_CLO_13', 'CHI_CLO_12', 'CHI_CLO_11', 'CHI_CLO_10', 'CHI_CLO_9', 'CHI_CLO_8', 'CHI_CLO_7', 'CHI_CLO_6', 'CHI_CLO_5', 'CHI_CLO_4', 'CHI_CLO_3', 'CHI_CLO_2', 'CHI_CLO_1'),'%11s%11s%11s%11s%11s%11s%11s%10s%10s%10s%10s%10s%10s%10s%10s%10s' % ('----------', '----------', '----------', '----------', '----------', '----------', '----------', '---------', '---------', '---------', '---------', '---------', '---------', '---------', '---------', '---------')]

    @staticmethod
    def decode(TM_CMP_STAT):

        FIELD_CHI_CLO_16 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_16) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_16_OFFSET
        FIELD_CHI_CLO_15 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_15) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_15_OFFSET
        FIELD_CHI_CLO_14 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_14) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_14_OFFSET
        FIELD_CHI_CLO_13 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_13) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_13_OFFSET
        FIELD_CHI_CLO_12 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_12) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_12_OFFSET
        FIELD_CHI_CLO_11 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_11) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_11_OFFSET
        FIELD_CHI_CLO_10 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_10) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_10_OFFSET
        FIELD_CHI_CLO_9 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_9) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_9_OFFSET
        FIELD_CHI_CLO_8 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_8) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_8_OFFSET
        FIELD_CHI_CLO_7 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_7) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_7_OFFSET
        FIELD_CHI_CLO_6 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_6) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_6_OFFSET
        FIELD_CHI_CLO_5 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_5) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_5_OFFSET
        FIELD_CHI_CLO_4 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_4) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_4_OFFSET
        FIELD_CHI_CLO_3 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_3) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_3_OFFSET
        FIELD_CHI_CLO_2 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_2) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_2_OFFSET
        FIELD_CHI_CLO_1 = (TM_CMP_STAT & SEG1.VIC.TM_CMP_STAT_CHI_CLO_1) >> SEG1.VIC.TM_CMP_STAT_CHI_CLO_1_OFFSET

        return ['%11s%11s%11s%11s%11s%11s%11s%10s%10s%10s%10s%10s%10s%10s%10s%10s' % (ltoa(FIELD_CHI_CLO_16)[-1:],ltoa(FIELD_CHI_CLO_15)[-1:],ltoa(FIELD_CHI_CLO_14)[-1:],ltoa(FIELD_CHI_CLO_13)[-1:],ltoa(FIELD_CHI_CLO_12)[-1:],ltoa(FIELD_CHI_CLO_11)[-1:],ltoa(FIELD_CHI_CLO_10)[-1:],ltoa(FIELD_CHI_CLO_9)[-1:],ltoa(FIELD_CHI_CLO_8)[-1:],ltoa(FIELD_CHI_CLO_7)[-1:],ltoa(FIELD_CHI_CLO_6)[-1:],ltoa(FIELD_CHI_CLO_5)[-1:],ltoa(FIELD_CHI_CLO_4)[-1:],ltoa(FIELD_CHI_CLO_3)[-1:],ltoa(FIELD_CHI_CLO_2)[-1:],ltoa(FIELD_CHI_CLO_1)[-1:])]

################################################################################
#
class TM_FREQ_CSR:

    @staticmethod
    def description():
        return ['%4s%5s%4s' % ('EN', 'ARMD', 'BSY'),'%4s%5s%4s' % ('---', '----', '---')]

    @staticmethod
    def decode(TM_FREQ_CSR):

        FIELD_EN = (TM_FREQ_CSR & SEG1.VIC.TM_FREQ_CSR_EN) >> SEG1.VIC.TM_FREQ_CSR_EN_OFFSET
        FIELD_ARMD = (TM_FREQ_CSR & SEG1.VIC.TM_FREQ_CSR_ARMD) >> SEG1.VIC.TM_FREQ_CSR_ARMD_OFFSET
        FIELD_BSY = (TM_FREQ_CSR & SEG1.VIC.TM_FREQ_CSR_BSY) >> SEG1.VIC.TM_FREQ_CSR_BSY_OFFSET

        return ['%4s%5s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_ARMD)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class TM_FREQ_CTR:

    @staticmethod
    def description():
        return ['%4s%4s%4s%5s' % ('EN', 'CMP', 'OVF', 'CTR'),'%4s%4s%4s%5s' % ('---', '---', '---', '----')]

    @staticmethod
    def decode(TM_FREQ_CTR):

        FIELD_EN = (TM_FREQ_CTR & SEG1.VIC.TM_FREQ_CTR_EN) >> SEG1.VIC.TM_FREQ_CTR_EN_OFFSET
        FIELD_CMP = (TM_FREQ_CTR & SEG1.VIC.TM_FREQ_CTR_CMP) >> SEG1.VIC.TM_FREQ_CTR_CMP_OFFSET
        FIELD_OVF = (TM_FREQ_CTR & SEG1.VIC.TM_FREQ_CTR_OVF) >> SEG1.VIC.TM_FREQ_CTR_OVF_OFFSET
        FIELD_CTR = (TM_FREQ_CTR & SEG1.VIC.TM_FREQ_CTR_CTR) >> SEG1.VIC.TM_FREQ_CTR_CTR_OFFSET

        return ['%4s%4s%4s%5s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_CMP)[-1:],ltoa(FIELD_OVF)[-1:],ltoa(FIELD_CTR)[-4:])]

################################################################################
#
class TM_FREQ_GATE:

    @staticmethod
    def description():
        return ['%7s' % ('GATE',),'%7s' % ('------',)]

    @staticmethod
    def decode(TM_FREQ_GATE):

        FIELD_GATE = (TM_FREQ_GATE & SEG1.VIC.TM_FREQ_GATE_GATE) >> SEG1.VIC.TM_FREQ_GATE_GATE_OFFSET

        return ['%7s' % (ltoa(FIELD_GATE)[-6:])]

################################################################################
#
class TM_GATE_DLY:

    @staticmethod
    def description():
        return ['%4s' % ('DLY',),'%4s' % ('---',)]

    @staticmethod
    def decode(TM_GATE_DLY):

        FIELD_DLY = (TM_GATE_DLY & SEG1.VIC.TM_GATE_DLY_DLY) >> SEG1.VIC.TM_GATE_DLY_DLY_OFFSET

        return ['%4s' % (ltoa(FIELD_DLY)[-2:])]

################################################################################
#
class TM_TRIG_CFG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%4s%8s' % ('CHR', 'CHF', 'CLR', 'CLF', 'TRE', 'TR', 'CHAN_EN'),'%4s%4s%4s%4s%4s%4s%8s' % ('---', '---', '---', '---', '---', '---', '-------')]

    @staticmethod
    def decode(TM_TRIG_CFG):

        FIELD_CHR = (TM_TRIG_CFG & SEG1.VIC.TM_TRIG_CFG_CHR) >> SEG1.VIC.TM_TRIG_CFG_CHR_OFFSET
        FIELD_CHF = (TM_TRIG_CFG & SEG1.VIC.TM_TRIG_CFG_CHF) >> SEG1.VIC.TM_TRIG_CFG_CHF_OFFSET
        FIELD_CLR = (TM_TRIG_CFG & SEG1.VIC.TM_TRIG_CFG_CLR) >> SEG1.VIC.TM_TRIG_CFG_CLR_OFFSET
        FIELD_CLF = (TM_TRIG_CFG & SEG1.VIC.TM_TRIG_CFG_CLF) >> SEG1.VIC.TM_TRIG_CFG_CLF_OFFSET
        FIELD_TRE = (TM_TRIG_CFG & SEG1.VIC.TM_TRIG_CFG_TRE) >> SEG1.VIC.TM_TRIG_CFG_TRE_OFFSET
        FIELD_TR = (TM_TRIG_CFG & SEG1.VIC.TM_TRIG_CFG_TR) >> SEG1.VIC.TM_TRIG_CFG_TR_OFFSET
        FIELD_CHAN_EN = (TM_TRIG_CFG & SEG1.VIC.TM_TRIG_CFG_CHAN_EN) >> SEG1.VIC.TM_TRIG_CFG_CHAN_EN_OFFSET

        return ['%4s%4s%4s%4s%4s%4s%8s' % (ltoa(FIELD_CHR)[-1:],ltoa(FIELD_CHF)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_CLF)[-1:],ltoa(FIELD_TRE)[-1:],ltoa(FIELD_TR)[-1:],ltoa(FIELD_CHAN_EN)[-4:])]

################################################################################
#
class TM_TSU_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('TRG', 'EN', 'WT', 'BSY'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(TM_TSU_CSR):

        FIELD_TRG = (TM_TSU_CSR & SEG1.VIC.TM_TSU_CSR_TRG) >> SEG1.VIC.TM_TSU_CSR_TRG_OFFSET
        FIELD_EN = (TM_TSU_CSR & SEG1.VIC.TM_TSU_CSR_EN) >> SEG1.VIC.TM_TSU_CSR_EN_OFFSET
        FIELD_WT = (TM_TSU_CSR & SEG1.VIC.TM_TSU_CSR_WT) >> SEG1.VIC.TM_TSU_CSR_WT_OFFSET
        FIELD_BSY = (TM_TSU_CSR & SEG1.VIC.TM_TSU_CSR_BSY) >> SEG1.VIC.TM_TSU_CSR_BSY_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_TRG)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_WT)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class TM_TSU_MEM:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%7s' % ('CHR', 'CHF', 'CLR', 'CLF', 'DAT'),'%4s%4s%4s%4s%7s' % ('---', '---', '---', '---', '------')]

    @staticmethod
    def decode(TM_TSU_MEM):

        FIELD_CHR = (TM_TSU_MEM & SEG1.VIC.TM_TSU_MEM_CHR) >> SEG1.VIC.TM_TSU_MEM_CHR_OFFSET
        FIELD_CHF = (TM_TSU_MEM & SEG1.VIC.TM_TSU_MEM_CHF) >> SEG1.VIC.TM_TSU_MEM_CHF_OFFSET
        FIELD_CLR = (TM_TSU_MEM & SEG1.VIC.TM_TSU_MEM_CLR) >> SEG1.VIC.TM_TSU_MEM_CLR_OFFSET
        FIELD_CLF = (TM_TSU_MEM & SEG1.VIC.TM_TSU_MEM_CLF) >> SEG1.VIC.TM_TSU_MEM_CLF_OFFSET
        FIELD_DAT = (TM_TSU_MEM & SEG1.VIC.TM_TSU_MEM_DAT) >> SEG1.VIC.TM_TSU_MEM_DAT_OFFSET

        return ['%4s%4s%4s%4s%7s' % (ltoa(FIELD_CHR)[-1:],ltoa(FIELD_CHF)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_CLF)[-1:],ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class TM_TSU_MODE:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%5s%5s%4s' % ('CHR', 'CHF', 'CLR', 'CLF', 'REC', 'BUSY', 'REQS', 'MAX'),'%4s%4s%4s%4s%4s%5s%5s%4s' % ('---', '---', '---', '---', '---', '----', '----', '---')]

    @staticmethod
    def decode(TM_TSU_MODE):

        FIELD_CHR = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_CHR) >> SEG1.VIC.TM_TSU_MODE_CHR_OFFSET
        FIELD_CHF = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_CHF) >> SEG1.VIC.TM_TSU_MODE_CHF_OFFSET
        FIELD_CLR = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_CLR) >> SEG1.VIC.TM_TSU_MODE_CLR_OFFSET
        FIELD_CLF = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_CLF) >> SEG1.VIC.TM_TSU_MODE_CLF_OFFSET
        FIELD_REC = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_REC) >> SEG1.VIC.TM_TSU_MODE_REC_OFFSET
        FIELD_BUSY = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_BUSY) >> SEG1.VIC.TM_TSU_MODE_BUSY_OFFSET
        FIELD_REQS = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_REQS) >> SEG1.VIC.TM_TSU_MODE_REQS_OFFSET
        FIELD_MAX = (TM_TSU_MODE & SEG1.VIC.TM_TSU_MODE_MAX) >> SEG1.VIC.TM_TSU_MODE_MAX_OFFSET

        return ['%4s%4s%4s%4s%4s%5s%5s%4s' % (ltoa(FIELD_CHR)[-1:],ltoa(FIELD_CHF)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_CLF)[-1:],ltoa(FIELD_REC)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_REQS)[-3:],ltoa(FIELD_MAX)[-1:])]

################################################################################
#
class TM_TSU_PTR:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TM_TSU_PTR):

        FIELD_ADR = (TM_TSU_PTR & SEG1.VIC.TM_TSU_PTR_ADR) >> SEG1.VIC.TM_TSU_PTR_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class TM_TSU_STMP:

    @staticmethod
    def description():
        return ['%7s' % ('DAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(TM_TSU_STMP):

        FIELD_DAT = (TM_TSU_STMP & SEG1.VIC.TM_TSU_STMP_DAT) >> SEG1.VIC.TM_TSU_STMP_DAT_OFFSET

        return ['%7s' % (ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class VCL_COR:

    @staticmethod
    def description():
        return ['%8s%5s%5s' % ('OVF_UNF', 'LO', 'HI'),'%8s%5s%5s' % ('-------', '----', '----')]

    @staticmethod
    def decode(VCL_COR):

        FIELD_OVF_UNF = (VCL_COR & SEG1.VIC.VCL_COR_OVF_UNF) >> SEG1.VIC.VCL_COR_OVF_UNF_OFFSET
        FIELD_LO = (VCL_COR & SEG1.VIC.VCL_COR_LO) >> SEG1.VIC.VCL_COR_LO_OFFSET
        FIELD_HI = (VCL_COR & SEG1.VIC.VCL_COR_HI) >> SEG1.VIC.VCL_COR_HI_OFFSET

        return ['%8s%5s%5s' % (ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_LO)[-4:],ltoa(FIELD_HI)[-4:])]

################################################################################
#
class VCL_REF:

    @staticmethod
    def description():
        return ['%5s%5s' % ('LO', 'HI'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(VCL_REF):

        FIELD_LO = (VCL_REF & SEG1.VIC.VCL_REF_LO) >> SEG1.VIC.VCL_REF_LO_OFFSET
        FIELD_HI = (VCL_REF & SEG1.VIC.VCL_REF_HI) >> SEG1.VIC.VCL_REF_HI_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_LO)[-4:],ltoa(FIELD_HI)[-4:])]

################################################################################
#
class VIC_AWG_BSY:

    @staticmethod
    def description():
        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('CH16_BSY', 'CH15_BSY', 'CH14_BSY', 'CH13_BSY', 'CH12_BSY', 'CH11_BSY', 'CH10_BSY', 'CH9_BSY', 'CH8_BSY', 'CH7_BSY', 'CH6_BSY', 'CH5_BSY', 'CH4_BSY', 'CH3_BSY', 'CH2_BSY', 'CH1_BSY'),'%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('--------', '--------', '--------', '--------', '--------', '--------', '--------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(VIC_AWG_BSY):

        FIELD_CH16_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH16_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH16_BSY_OFFSET
        FIELD_CH15_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH15_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH15_BSY_OFFSET
        FIELD_CH14_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH14_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH14_BSY_OFFSET
        FIELD_CH13_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH13_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH13_BSY_OFFSET
        FIELD_CH12_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH12_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH12_BSY_OFFSET
        FIELD_CH11_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH11_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH11_BSY_OFFSET
        FIELD_CH10_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH10_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH10_BSY_OFFSET
        FIELD_CH9_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH9_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH9_BSY_OFFSET
        FIELD_CH8_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH8_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH8_BSY_OFFSET
        FIELD_CH7_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH7_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH7_BSY_OFFSET
        FIELD_CH6_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH6_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH6_BSY_OFFSET
        FIELD_CH5_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH5_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH5_BSY_OFFSET
        FIELD_CH4_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH4_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH4_BSY_OFFSET
        FIELD_CH3_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH3_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH3_BSY_OFFSET
        FIELD_CH2_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH2_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH2_BSY_OFFSET
        FIELD_CH1_BSY = (VIC_AWG_BSY & SEG1.VIC.VIC_AWG_BSY_CH1_BSY) >> SEG1.VIC.VIC_AWG_BSY_CH1_BSY_OFFSET

        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % (ltoa(FIELD_CH16_BSY)[-1:],ltoa(FIELD_CH15_BSY)[-1:],ltoa(FIELD_CH14_BSY)[-1:],ltoa(FIELD_CH13_BSY)[-1:],ltoa(FIELD_CH12_BSY)[-1:],ltoa(FIELD_CH11_BSY)[-1:],ltoa(FIELD_CH10_BSY)[-1:],ltoa(FIELD_CH9_BSY)[-1:],ltoa(FIELD_CH8_BSY)[-1:],ltoa(FIELD_CH7_BSY)[-1:],ltoa(FIELD_CH6_BSY)[-1:],ltoa(FIELD_CH5_BSY)[-1:],ltoa(FIELD_CH4_BSY)[-1:],ltoa(FIELD_CH3_BSY)[-1:],ltoa(FIELD_CH2_BSY)[-1:],ltoa(FIELD_CH1_BSY)[-1:])]

################################################################################
#
class VIC_AWG_TR_STAT:

    @staticmethod
    def description():
        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('CH16_ERR', 'CH15_ERR', 'CH14_ERR', 'CH13_ERR', 'CH12_ERR', 'CH11_ERR', 'CH10_ERR', 'CH9_ERR', 'CH8_ERR', 'CH7_ERR', 'CH6_ERR', 'CH5_ERR', 'CH4_ERR', 'CH3_ERR', 'CH2_ERR', 'CH1_ERR'),'%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('--------', '--------', '--------', '--------', '--------', '--------', '--------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(VIC_AWG_TR_STAT):

        FIELD_CH16_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH16_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH16_ERR_OFFSET
        FIELD_CH15_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH15_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH15_ERR_OFFSET
        FIELD_CH14_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH14_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH14_ERR_OFFSET
        FIELD_CH13_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH13_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH13_ERR_OFFSET
        FIELD_CH12_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH12_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH12_ERR_OFFSET
        FIELD_CH11_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH11_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH11_ERR_OFFSET
        FIELD_CH10_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH10_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH10_ERR_OFFSET
        FIELD_CH9_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH9_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH9_ERR_OFFSET
        FIELD_CH8_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH8_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH8_ERR_OFFSET
        FIELD_CH7_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH7_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH7_ERR_OFFSET
        FIELD_CH6_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH6_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH6_ERR_OFFSET
        FIELD_CH5_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH5_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH5_ERR_OFFSET
        FIELD_CH4_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH4_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH4_ERR_OFFSET
        FIELD_CH3_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH3_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH3_ERR_OFFSET
        FIELD_CH2_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH2_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH2_ERR_OFFSET
        FIELD_CH1_ERR = (VIC_AWG_TR_STAT & SEG1.VIC.VIC_AWG_TR_STAT_CH1_ERR) >> SEG1.VIC.VIC_AWG_TR_STAT_CH1_ERR_OFFSET

        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % (ltoa(FIELD_CH16_ERR)[-1:],ltoa(FIELD_CH15_ERR)[-1:],ltoa(FIELD_CH14_ERR)[-1:],ltoa(FIELD_CH13_ERR)[-1:],ltoa(FIELD_CH12_ERR)[-1:],ltoa(FIELD_CH11_ERR)[-1:],ltoa(FIELD_CH10_ERR)[-1:],ltoa(FIELD_CH9_ERR)[-1:],ltoa(FIELD_CH8_ERR)[-1:],ltoa(FIELD_CH7_ERR)[-1:],ltoa(FIELD_CH6_ERR)[-1:],ltoa(FIELD_CH5_ERR)[-1:],ltoa(FIELD_CH4_ERR)[-1:],ltoa(FIELD_CH3_ERR)[-1:],ltoa(FIELD_CH2_ERR)[-1:],ltoa(FIELD_CH1_ERR)[-1:])]

################################################################################
#
class VIC_CAPTURE_TD_STAT:

    @staticmethod
    def description():
        return ['%12s' % ('CAPTURE_BSY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VIC_CAPTURE_TD_STAT):

        FIELD_CAPTURE_BSY = (VIC_CAPTURE_TD_STAT & SEG1.VIC.VIC_CAPTURE_TD_STAT_CAPTURE_BSY) >> SEG1.VIC.VIC_CAPTURE_TD_STAT_CAPTURE_BSY_OFFSET

        return ['%12s' % (ltoa(FIELD_CAPTURE_BSY)[-4:])]

################################################################################
#
class VIC_CHAN_BSY:

    @staticmethod
    def description():
        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('CH16_BSY', 'CH15_BSY', 'CH14_BSY', 'CH13_BSY', 'CH12_BSY', 'CH11_BSY', 'CH10_BSY', 'CH9_BSY', 'CH8_BSY', 'CH7_BSY', 'CH6_BSY', 'CH5_BSY', 'CH4_BSY', 'CH3_BSY', 'CH2_BSY', 'CH1_BSY'),'%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('--------', '--------', '--------', '--------', '--------', '--------', '--------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(VIC_CHAN_BSY):

        FIELD_CH16_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH16_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH16_BSY_OFFSET
        FIELD_CH15_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH15_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH15_BSY_OFFSET
        FIELD_CH14_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH14_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH14_BSY_OFFSET
        FIELD_CH13_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH13_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH13_BSY_OFFSET
        FIELD_CH12_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH12_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH12_BSY_OFFSET
        FIELD_CH11_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH11_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH11_BSY_OFFSET
        FIELD_CH10_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH10_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH10_BSY_OFFSET
        FIELD_CH9_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH9_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH9_BSY_OFFSET
        FIELD_CH8_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH8_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH8_BSY_OFFSET
        FIELD_CH7_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH7_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH7_BSY_OFFSET
        FIELD_CH6_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH6_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH6_BSY_OFFSET
        FIELD_CH5_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH5_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH5_BSY_OFFSET
        FIELD_CH4_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH4_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH4_BSY_OFFSET
        FIELD_CH3_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH3_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH3_BSY_OFFSET
        FIELD_CH2_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH2_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH2_BSY_OFFSET
        FIELD_CH1_BSY = (VIC_CHAN_BSY & SEG1.VIC.VIC_CHAN_BSY_CH1_BSY) >> SEG1.VIC.VIC_CHAN_BSY_CH1_BSY_OFFSET

        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % (ltoa(FIELD_CH16_BSY)[-1:],ltoa(FIELD_CH15_BSY)[-1:],ltoa(FIELD_CH14_BSY)[-1:],ltoa(FIELD_CH13_BSY)[-1:],ltoa(FIELD_CH12_BSY)[-1:],ltoa(FIELD_CH11_BSY)[-1:],ltoa(FIELD_CH10_BSY)[-1:],ltoa(FIELD_CH9_BSY)[-1:],ltoa(FIELD_CH8_BSY)[-1:],ltoa(FIELD_CH7_BSY)[-1:],ltoa(FIELD_CH6_BSY)[-1:],ltoa(FIELD_CH5_BSY)[-1:],ltoa(FIELD_CH4_BSY)[-1:],ltoa(FIELD_CH3_BSY)[-1:],ltoa(FIELD_CH2_BSY)[-1:],ltoa(FIELD_CH1_BSY)[-1:])]

################################################################################
#
class VIC_DIG_TR_STAT:

    @staticmethod
    def description():
        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('CH16_ERR', 'CH15_ERR', 'CH14_ERR', 'CH13_ERR', 'CH12_ERR', 'CH11_ERR', 'CH10_ERR', 'CH9_ERR', 'CH8_ERR', 'CH7_ERR', 'CH6_ERR', 'CH5_ERR', 'CH4_ERR', 'CH3_ERR', 'CH2_ERR', 'CH1_ERR'),'%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('--------', '--------', '--------', '--------', '--------', '--------', '--------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(VIC_DIG_TR_STAT):

        FIELD_CH16_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH16_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH16_ERR_OFFSET
        FIELD_CH15_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH15_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH15_ERR_OFFSET
        FIELD_CH14_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH14_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH14_ERR_OFFSET
        FIELD_CH13_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH13_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH13_ERR_OFFSET
        FIELD_CH12_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH12_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH12_ERR_OFFSET
        FIELD_CH11_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH11_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH11_ERR_OFFSET
        FIELD_CH10_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH10_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH10_ERR_OFFSET
        FIELD_CH9_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH9_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH9_ERR_OFFSET
        FIELD_CH8_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH8_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH8_ERR_OFFSET
        FIELD_CH7_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH7_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH7_ERR_OFFSET
        FIELD_CH6_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH6_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH6_ERR_OFFSET
        FIELD_CH5_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH5_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH5_ERR_OFFSET
        FIELD_CH4_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH4_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH4_ERR_OFFSET
        FIELD_CH3_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH3_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH3_ERR_OFFSET
        FIELD_CH2_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH2_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH2_ERR_OFFSET
        FIELD_CH1_ERR = (VIC_DIG_TR_STAT & SEG1.VIC.VIC_DIG_TR_STAT_CH1_ERR) >> SEG1.VIC.VIC_DIG_TR_STAT_CH1_ERR_OFFSET

        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % (ltoa(FIELD_CH16_ERR)[-1:],ltoa(FIELD_CH15_ERR)[-1:],ltoa(FIELD_CH14_ERR)[-1:],ltoa(FIELD_CH13_ERR)[-1:],ltoa(FIELD_CH12_ERR)[-1:],ltoa(FIELD_CH11_ERR)[-1:],ltoa(FIELD_CH10_ERR)[-1:],ltoa(FIELD_CH9_ERR)[-1:],ltoa(FIELD_CH8_ERR)[-1:],ltoa(FIELD_CH7_ERR)[-1:],ltoa(FIELD_CH6_ERR)[-1:],ltoa(FIELD_CH5_ERR)[-1:],ltoa(FIELD_CH4_ERR)[-1:],ltoa(FIELD_CH3_ERR)[-1:],ltoa(FIELD_CH2_ERR)[-1:],ltoa(FIELD_CH1_ERR)[-1:])]

################################################################################
#
class VIC_FASTCLP_FCM_ERR:

    @staticmethod
    def description():
        return ['%8s%13s' % ('FASTCLP', 'FCM_PAGE_ERR'),'%8s%13s' % ('-------', '------------')]

    @staticmethod
    def decode(VIC_FASTCLP_FCM_ERR):

        FIELD_FASTCLP = (VIC_FASTCLP_FCM_ERR & SEG1.VIC.VIC_FASTCLP_FCM_ERR_FASTCLP) >> SEG1.VIC.VIC_FASTCLP_FCM_ERR_FASTCLP_OFFSET
        FIELD_FCM_PAGE_ERR = (VIC_FASTCLP_FCM_ERR & SEG1.VIC.VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR) >> SEG1.VIC.VIC_FASTCLP_FCM_ERR_FCM_PAGE_ERR_OFFSET

        return ['%8s%13s' % (ltoa(FIELD_FASTCLP)[-4:],ltoa(FIELD_FCM_PAGE_ERR)[-4:])]

################################################################################
#
class VIC_GCSR:

    @staticmethod
    def description():
        return ['%11s%15s%19s%16s' % ('PULSE_BUSY', 'LB_PRESENT_OVR', 'LB_PRESENT_OVR_VAL', 'FCM_PAGE_ERR_EN'),'%11s%15s%19s%16s' % ('----------', '--------------', '------------------', '---------------')]

    @staticmethod
    def decode(VIC_GCSR):

        FIELD_PULSE_BUSY = (VIC_GCSR & SEG1.VIC.VIC_GCSR_PULSE_BUSY) >> SEG1.VIC.VIC_GCSR_PULSE_BUSY_OFFSET
        FIELD_LB_PRESENT_OVR = (VIC_GCSR & SEG1.VIC.VIC_GCSR_LB_PRESENT_OVR) >> SEG1.VIC.VIC_GCSR_LB_PRESENT_OVR_OFFSET
        FIELD_LB_PRESENT_OVR_VAL = (VIC_GCSR & SEG1.VIC.VIC_GCSR_LB_PRESENT_OVR_VAL) >> SEG1.VIC.VIC_GCSR_LB_PRESENT_OVR_VAL_OFFSET
        FIELD_FCM_PAGE_ERR_EN = (VIC_GCSR & SEG1.VIC.VIC_GCSR_FCM_PAGE_ERR_EN) >> SEG1.VIC.VIC_GCSR_FCM_PAGE_ERR_EN_OFFSET

        return ['%11s%15s%19s%16s' % (ltoa(FIELD_PULSE_BUSY)[-1:],ltoa(FIELD_LB_PRESENT_OVR)[-1:],ltoa(FIELD_LB_PRESENT_OVR_VAL)[-1:],ltoa(FIELD_FCM_PAGE_ERR_EN)[-1:])]

################################################################################
#
class VIC_ICL_ALM:

    @staticmethod
    def description():
        return ['%5s%5s' % ('SRC', 'SNK'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(VIC_ICL_ALM):

        FIELD_SRC = (VIC_ICL_ALM & SEG1.VIC.VIC_ICL_ALM_SRC) >> SEG1.VIC.VIC_ICL_ALM_SRC_OFFSET
        FIELD_SNK = (VIC_ICL_ALM & SEG1.VIC.VIC_ICL_ALM_SNK) >> SEG1.VIC.VIC_ICL_ALM_SNK_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_SRC)[-4:],ltoa(FIELD_SNK)[-4:])]

################################################################################
#
class VIC_OVF_STAT:

    @staticmethod
    def description():
        return ['%8s' % ('OVF_UNF',),'%8s' % ('-------',)]

    @staticmethod
    def decode(VIC_OVF_STAT):

        FIELD_OVF_UNF = (VIC_OVF_STAT & SEG1.VIC.VIC_OVF_STAT_OVF_UNF) >> SEG1.VIC.VIC_OVF_STAT_OVF_UNF_OFFSET

        return ['%8s' % (ltoa(FIELD_OVF_UNF)[-4:])]

################################################################################
#
class VIC_SAFETY:

    @staticmethod
    def description():
        return ['%15s' % ('LB_PRESENT_ERR',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(VIC_SAFETY):

        FIELD_LB_PRESENT_ERR = (VIC_SAFETY & SEG1.VIC.VIC_SAFETY_LB_PRESENT_ERR) >> SEG1.VIC.VIC_SAFETY_LB_PRESENT_ERR_OFFSET

        return ['%15s' % (ltoa(FIELD_LB_PRESENT_ERR)[-4:])]

################################################################################
#
class VIC_SETTLE:

    @staticmethod
    def description():
        return ['%8s%5s' % ('TIMEOUT', 'BUSY'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(VIC_SETTLE):

        FIELD_TIMEOUT = (VIC_SETTLE & SEG1.VIC.VIC_SETTLE_TIMEOUT) >> SEG1.VIC.VIC_SETTLE_TIMEOUT_OFFSET
        FIELD_BUSY = (VIC_SETTLE & SEG1.VIC.VIC_SETTLE_BUSY) >> SEG1.VIC.VIC_SETTLE_BUSY_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_TIMEOUT)[-4:],ltoa(FIELD_BUSY)[-4:])]

################################################################################
#
class VIC_STAT:

    @staticmethod
    def description():
        return ['%10s%14s%15s%13s%11s%15s%8s%8s%8s%13s%11s%9s%11s%8s%14s%8s%13s%9s%9s%10s%8s%9s%8s%12s%9s%9s%13s%12s%8s%8s%5s' % ('PRIME_BSY', 'HOTSWITCH_ERR', 'SETTLE_CAP_BSY', 'HVAUTHZD_ERR', 'LB_PRESENT', 'LB_PRESENT_ERR', 'ICL_ALM', 'VCL_ALM', 'FASTCLP', 'FCM_PAGE_ERR', 'AWG_TR_ERR', 'AWG_BUSY', 'DIG_TR_ERR', 'UPD_INV', 'CON_FIFO_AFUL', 'TIMEOUT', 'RAIL_OVF_UNF', 'RAIL_BSY', 'PLL_LOCK', 'OVERPOWER', 'OVF_UNF', 'HVAUTHZD', 'CON_BSY', 'CAPTURE_BSY', 'DDR_INIT', 'BIST_ERR', 'TD_TRANSIENT', 'CONVERT_BSY', 'TMR_BSY', 'FRW_ERR', 'BUSY'),'%10s%14s%15s%13s%11s%15s%8s%8s%8s%13s%11s%9s%11s%8s%14s%8s%13s%9s%9s%10s%8s%9s%8s%12s%9s%9s%13s%12s%8s%8s%5s' % ('---------', '-------------', '--------------', '------------', '----------', '--------------', '-------', '-------', '-------', '------------', '----------', '--------', '----------', '-------', '-------------', '-------', '------------', '--------', '--------', '---------', '-------', '--------', '-------', '-----------', '--------', '--------', '------------', '-----------', '-------', '-------', '----')]

    @staticmethod
    def decode(VIC_STAT):

        FIELD_PRIME_BSY = (VIC_STAT & SEG1.VIC.VIC_STAT_PRIME_BSY) >> SEG1.VIC.VIC_STAT_PRIME_BSY_OFFSET
        FIELD_HOTSWITCH_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_HOTSWITCH_ERR) >> SEG1.VIC.VIC_STAT_HOTSWITCH_ERR_OFFSET
        FIELD_SETTLE_CAP_BSY = (VIC_STAT & SEG1.VIC.VIC_STAT_SETTLE_CAP_BSY) >> SEG1.VIC.VIC_STAT_SETTLE_CAP_BSY_OFFSET
        FIELD_HVAUTHZD_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_HVAUTHZD_ERR) >> SEG1.VIC.VIC_STAT_HVAUTHZD_ERR_OFFSET
        FIELD_LB_PRESENT = (VIC_STAT & SEG1.VIC.VIC_STAT_LB_PRESENT) >> SEG1.VIC.VIC_STAT_LB_PRESENT_OFFSET
        FIELD_LB_PRESENT_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_LB_PRESENT_ERR) >> SEG1.VIC.VIC_STAT_LB_PRESENT_ERR_OFFSET
        FIELD_ICL_ALM = (VIC_STAT & SEG1.VIC.VIC_STAT_ICL_ALM) >> SEG1.VIC.VIC_STAT_ICL_ALM_OFFSET
        FIELD_VCL_ALM = (VIC_STAT & SEG1.VIC.VIC_STAT_VCL_ALM) >> SEG1.VIC.VIC_STAT_VCL_ALM_OFFSET
        FIELD_FASTCLP = (VIC_STAT & SEG1.VIC.VIC_STAT_FASTCLP) >> SEG1.VIC.VIC_STAT_FASTCLP_OFFSET
        FIELD_FCM_PAGE_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_FCM_PAGE_ERR) >> SEG1.VIC.VIC_STAT_FCM_PAGE_ERR_OFFSET
        FIELD_AWG_TR_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_AWG_TR_ERR) >> SEG1.VIC.VIC_STAT_AWG_TR_ERR_OFFSET
        FIELD_AWG_BUSY = (VIC_STAT & SEG1.VIC.VIC_STAT_AWG_BUSY) >> SEG1.VIC.VIC_STAT_AWG_BUSY_OFFSET
        FIELD_DIG_TR_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_DIG_TR_ERR) >> SEG1.VIC.VIC_STAT_DIG_TR_ERR_OFFSET
        FIELD_UPD_INV = (VIC_STAT & SEG1.VIC.VIC_STAT_UPD_INV) >> SEG1.VIC.VIC_STAT_UPD_INV_OFFSET
        FIELD_CON_FIFO_AFUL = (VIC_STAT & SEG1.VIC.VIC_STAT_CON_FIFO_AFUL) >> SEG1.VIC.VIC_STAT_CON_FIFO_AFUL_OFFSET
        FIELD_TIMEOUT = (VIC_STAT & SEG1.VIC.VIC_STAT_TIMEOUT) >> SEG1.VIC.VIC_STAT_TIMEOUT_OFFSET
        FIELD_RAIL_OVF_UNF = (VIC_STAT & SEG1.VIC.VIC_STAT_RAIL_OVF_UNF) >> SEG1.VIC.VIC_STAT_RAIL_OVF_UNF_OFFSET
        FIELD_RAIL_BSY = (VIC_STAT & SEG1.VIC.VIC_STAT_RAIL_BSY) >> SEG1.VIC.VIC_STAT_RAIL_BSY_OFFSET
        FIELD_PLL_LOCK = (VIC_STAT & SEG1.VIC.VIC_STAT_PLL_LOCK) >> SEG1.VIC.VIC_STAT_PLL_LOCK_OFFSET
        FIELD_OVERPOWER = (VIC_STAT & SEG1.VIC.VIC_STAT_OVERPOWER) >> SEG1.VIC.VIC_STAT_OVERPOWER_OFFSET
        FIELD_OVF_UNF = (VIC_STAT & SEG1.VIC.VIC_STAT_OVF_UNF) >> SEG1.VIC.VIC_STAT_OVF_UNF_OFFSET
        FIELD_HVAUTHZD = (VIC_STAT & SEG1.VIC.VIC_STAT_HVAUTHZD) >> SEG1.VIC.VIC_STAT_HVAUTHZD_OFFSET
        FIELD_CON_BSY = (VIC_STAT & SEG1.VIC.VIC_STAT_CON_BSY) >> SEG1.VIC.VIC_STAT_CON_BSY_OFFSET
        FIELD_CAPTURE_BSY = (VIC_STAT & SEG1.VIC.VIC_STAT_CAPTURE_BSY) >> SEG1.VIC.VIC_STAT_CAPTURE_BSY_OFFSET
        FIELD_DDR_INIT = (VIC_STAT & SEG1.VIC.VIC_STAT_DDR_INIT) >> SEG1.VIC.VIC_STAT_DDR_INIT_OFFSET
        FIELD_BIST_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_BIST_ERR) >> SEG1.VIC.VIC_STAT_BIST_ERR_OFFSET
        FIELD_TD_TRANSIENT = (VIC_STAT & SEG1.VIC.VIC_STAT_TD_TRANSIENT) >> SEG1.VIC.VIC_STAT_TD_TRANSIENT_OFFSET
        FIELD_CONVERT_BSY = (VIC_STAT & SEG1.VIC.VIC_STAT_CONVERT_BSY) >> SEG1.VIC.VIC_STAT_CONVERT_BSY_OFFSET
        FIELD_TMR_BSY = (VIC_STAT & SEG1.VIC.VIC_STAT_TMR_BSY) >> SEG1.VIC.VIC_STAT_TMR_BSY_OFFSET
        FIELD_FRW_ERR = (VIC_STAT & SEG1.VIC.VIC_STAT_FRW_ERR) >> SEG1.VIC.VIC_STAT_FRW_ERR_OFFSET
        FIELD_BUSY = (VIC_STAT & SEG1.VIC.VIC_STAT_BUSY) >> SEG1.VIC.VIC_STAT_BUSY_OFFSET

        return ['%10s%14s%15s%13s%11s%15s%8s%8s%8s%13s%11s%9s%11s%8s%14s%8s%13s%9s%9s%10s%8s%9s%8s%12s%9s%9s%13s%12s%8s%8s%5s' % (ltoa(FIELD_PRIME_BSY)[-1:],ltoa(FIELD_HOTSWITCH_ERR)[-1:],ltoa(FIELD_SETTLE_CAP_BSY)[-1:],ltoa(FIELD_HVAUTHZD_ERR)[-1:],ltoa(FIELD_LB_PRESENT)[-1:],ltoa(FIELD_LB_PRESENT_ERR)[-1:],ltoa(FIELD_ICL_ALM)[-1:],ltoa(FIELD_VCL_ALM)[-1:],ltoa(FIELD_FASTCLP)[-1:],ltoa(FIELD_FCM_PAGE_ERR)[-1:],ltoa(FIELD_AWG_TR_ERR)[-1:],ltoa(FIELD_AWG_BUSY)[-1:],ltoa(FIELD_DIG_TR_ERR)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_CON_FIFO_AFUL)[-1:],ltoa(FIELD_TIMEOUT)[-1:],ltoa(FIELD_RAIL_OVF_UNF)[-1:],ltoa(FIELD_RAIL_BSY)[-1:],ltoa(FIELD_PLL_LOCK)[-1:],ltoa(FIELD_OVERPOWER)[-1:],ltoa(FIELD_OVF_UNF)[-1:],ltoa(FIELD_HVAUTHZD)[-1:],ltoa(FIELD_CON_BSY)[-1:],ltoa(FIELD_CAPTURE_BSY)[-1:],ltoa(FIELD_DDR_INIT)[-1:],ltoa(FIELD_BIST_ERR)[-1:],ltoa(FIELD_TD_TRANSIENT)[-1:],ltoa(FIELD_CONVERT_BSY)[-1:],ltoa(FIELD_TMR_BSY)[-1:],ltoa(FIELD_FRW_ERR)[-1:],ltoa(FIELD_BUSY)[-1:])]

################################################################################
#
class VIC_VCL_ALM:

    @staticmethod
    def description():
        return ['%5s%5s' % ('HIGH', 'LOW'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(VIC_VCL_ALM):

        FIELD_HIGH = (VIC_VCL_ALM & SEG1.VIC.VIC_VCL_ALM_HIGH) >> SEG1.VIC.VIC_VCL_ALM_HIGH_OFFSET
        FIELD_LOW = (VIC_VCL_ALM & SEG1.VIC.VIC_VCL_ALM_LOW) >> SEG1.VIC.VIC_VCL_ALM_LOW_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_HIGH)[-4:],ltoa(FIELD_LOW)[-4:])]

################################################################################
#
class VI_ADC_CSR:

    @staticmethod
    def description():
        return ['%8s%14s' % ('CNV_DLY', 'EN_CH_ADC_CVT'),'%8s%14s' % ('-------', '-------------')]

    @staticmethod
    def decode(VI_ADC_CSR):

        FIELD_CNV_DLY = (VI_ADC_CSR & SEG1.VIC.VI_ADC_CSR_CNV_DLY) >> SEG1.VIC.VI_ADC_CSR_CNV_DLY_OFFSET
        FIELD_EN_CH_ADC_CVT = (VI_ADC_CSR & SEG1.VIC.VI_ADC_CSR_EN_CH_ADC_CVT) >> SEG1.VIC.VI_ADC_CSR_EN_CH_ADC_CVT_OFFSET

        return ['%8s%14s' % (ltoa(FIELD_CNV_DLY)[-2:],ltoa(FIELD_EN_CH_ADC_CVT)[-1:])]

################################################################################
#
class VI_ADC_DATA:

    @staticmethod
    def description():
        return ['%6s%6s' % ('VDATA', 'IDATA'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(VI_ADC_DATA):

        FIELD_VDATA = (VI_ADC_DATA & SEG1.VIC.VI_ADC_DATA_VDATA) >> SEG1.VIC.VI_ADC_DATA_VDATA_OFFSET
        FIELD_IDATA = (VI_ADC_DATA & SEG1.VIC.VI_ADC_DATA_IDATA) >> SEG1.VIC.VI_ADC_DATA_IDATA_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_VDATA)[-4:],ltoa(FIELD_IDATA)[-4:])]

################################################################################
#
class XADC_CSR:

    @staticmethod
    def description():
        return ['%12s%9s%6s%4s' % ('DBG_AMUX_EN', 'DBG_AMUX', 'STIME', 'AVG'),'%12s%9s%6s%4s' % ('-----------', '--------', '-----', '---')]

    @staticmethod
    def decode(XADC_CSR):

        FIELD_DBG_AMUX_EN = (XADC_CSR & SEG1.VIC.XADC_CSR_DBG_AMUX_EN) >> SEG1.VIC.XADC_CSR_DBG_AMUX_EN_OFFSET
        FIELD_DBG_AMUX = (XADC_CSR & SEG1.VIC.XADC_CSR_DBG_AMUX) >> SEG1.VIC.XADC_CSR_DBG_AMUX_OFFSET
        FIELD_STIME = (XADC_CSR & SEG1.VIC.XADC_CSR_STIME) >> SEG1.VIC.XADC_CSR_STIME_OFFSET
        FIELD_AVG = (XADC_CSR & SEG1.VIC.XADC_CSR_AVG) >> SEG1.VIC.XADC_CSR_AVG_OFFSET

        return ['%12s%9s%6s%4s' % (ltoa(FIELD_DBG_AMUX_EN)[-1:],ltoa(FIELD_DBG_AMUX)[-1:],ltoa(FIELD_STIME)[-1:],ltoa(FIELD_AVG)[-1:])]

################################################################################
#
class XADC_READ:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(XADC_READ):

        FIELD_VAL = (XADC_READ & SEG1.VIC.XADC_READ_VAL) >> SEG1.VIC.XADC_READ_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class XADC_READ_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(XADC_READ_P):

        FIELD_PTR = (XADC_READ_P & SEG1.VIC.XADC_READ_P_PTR) >> SEG1.VIC.XADC_READ_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-2:])]

#################################################################################
registry['decoders']['generic']['ACT_SETTLE']          = ACT_SETTLE.description, ACT_SETTLE.decode
registry['decoders']['generic']['AWG_CSR']             = AWG_CSR.description, AWG_CSR.decode
registry['decoders']['generic']['AWG_END']             = AWG_END.description, AWG_END.decode
registry['decoders']['generic']['AWG_NUM_LOOPS']       = AWG_NUM_LOOPS.description, AWG_NUM_LOOPS.decode
registry['decoders']['generic']['AWG_NUM_POINTS']      = AWG_NUM_POINTS.description, AWG_NUM_POINTS.decode
registry['decoders']['generic']['AWG_START']           = AWG_START.description, AWG_START.decode
registry['decoders']['generic']['AWG_STEP_SZ']         = AWG_STEP_SZ.description, AWG_STEP_SZ.decode
registry['decoders']['generic']['AWG_TRG_TIMER']       = AWG_TRG_TIMER.description, AWG_TRG_TIMER.decode
registry['decoders']['generic']['BAR5_MRR']            = BAR5_MRR.description, BAR5_MRR.decode
registry['decoders']['generic']['BRDCST_EN']           = BRDCST_EN.description, BRDCST_EN.decode
registry['decoders']['generic']['BRDCST_MRR']          = BRDCST_MRR.description, BRDCST_MRR.decode
registry['decoders']['generic']['BRDCST_MRW']          = BRDCST_MRW.description, BRDCST_MRW.decode
registry['decoders']['generic']['CALBUS']              = CALBUS.description, CALBUS.decode
registry['decoders']['generic']['CH_MAX']              = CH_MAX.description, CH_MAX.decode
registry['decoders']['generic']['CKR_RST']             = CKR_RST.description, CKR_RST.decode
registry['decoders']['generic']['COEFF_CAL']           = COEFF_CAL.description, COEFF_CAL.decode
registry['decoders']['generic']['COEFF_CAL_P']         = COEFF_CAL_P.description, COEFF_CAL_P.decode
registry['decoders']['generic']['CONNECT_CSR']         = CONNECT_CSR.description, CONNECT_CSR.decode
registry['decoders']['generic']['CONVERTER_STAT']      = CONVERTER_STAT.description, CONVERTER_STAT.decode
registry['decoders']['generic']['DAC_CSR']             = DAC_CSR.description, DAC_CSR.decode
registry['decoders']['generic']['DBG_ADC_IDLY']        = DBG_ADC_IDLY.description, DBG_ADC_IDLY.decode
registry['decoders']['generic']['DBG_AWG_ARB']         = DBG_AWG_ARB.description, DBG_AWG_ARB.decode
registry['decoders']['generic']['DBG_AWG_OUTPUT']      = DBG_AWG_OUTPUT.description, DBG_AWG_OUTPUT.decode
registry['decoders']['generic']['DBG_AWG_STATE']       = DBG_AWG_STATE.description, DBG_AWG_STATE.decode
registry['decoders']['generic']['DBG_CDAC']            = DBG_CDAC.description, DBG_CDAC.decode
registry['decoders']['generic']['DBG_CDAC_PREV']       = DBG_CDAC_PREV.description, DBG_CDAC_PREV.decode
registry['decoders']['generic']['DBG_CHAN_SE']         = DBG_CHAN_SE.description, DBG_CHAN_SE.decode
registry['decoders']['generic']['DBG_CHAN_SE_PREV']    = DBG_CHAN_SE_PREV.description, DBG_CHAN_SE_PREV.decode
registry['decoders']['generic']['DBG_CHAN_SE_PREV_P']  = DBG_CHAN_SE_PREV_P.description, DBG_CHAN_SE_PREV_P.decode
registry['decoders']['generic']['DBG_CON']             = DBG_CON.description, DBG_CON.decode
registry['decoders']['generic']['DBG_CON_TIME']        = DBG_CON_TIME.description, DBG_CON_TIME.decode
registry['decoders']['generic']['DBG_FDAC']            = DBG_FDAC.description, DBG_FDAC.decode
registry['decoders']['generic']['DBG_FDAC_PREV']       = DBG_FDAC_PREV.description, DBG_FDAC_PREV.decode
registry['decoders']['generic']['DBG_GATE0']           = DBG_GATE0.description, DBG_GATE0.decode
registry['decoders']['generic']['DBG_GATE1']           = DBG_GATE1.description, DBG_GATE1.decode
registry['decoders']['generic']['DBG_MEAS_UNF_OVF']    = DBG_MEAS_UNF_OVF.description, DBG_MEAS_UNF_OVF.decode
registry['decoders']['generic']['DBG_MVD_DATA']        = DBG_MVD_DATA.description, DBG_MVD_DATA.decode
registry['decoders']['generic']['DBG_MVD_SSPAN']       = DBG_MVD_SSPAN.description, DBG_MVD_SSPAN.decode
registry['decoders']['generic']['DBG_PA_RNG']          = DBG_PA_RNG.description, DBG_PA_RNG.decode
registry['decoders']['generic']['DBG_PEND_RANGE']      = DBG_PEND_RANGE.description, DBG_PEND_RANGE.decode
registry['decoders']['generic']['DBG_POWER_CHK']       = DBG_POWER_CHK.description, DBG_POWER_CHK.decode
registry['decoders']['generic']['DBG_PULSE']           = DBG_PULSE.description, DBG_PULSE.decode
registry['decoders']['generic']['DBG_QUIESCENT']       = DBG_QUIESCENT.description, DBG_QUIESCENT.decode
registry['decoders']['generic']['DBG_RAIL_DAC']        = DBG_RAIL_DAC.description, DBG_RAIL_DAC.decode
registry['decoders']['generic']['DBG_RAIL_DAC_PREV']   = DBG_RAIL_DAC_PREV.description, DBG_RAIL_DAC_PREV.decode
registry['decoders']['generic']['DBG_RAMDAT']          = DBG_RAMDAT.description, DBG_RAMDAT.decode
registry['decoders']['generic']['DBG_RAMDAT_P']        = DBG_RAMDAT_P.description, DBG_RAMDAT_P.decode
registry['decoders']['generic']['DBG_RSRC']            = DBG_RSRC.description, DBG_RSRC.decode
registry['decoders']['generic']['DBG_SCRATCH']         = DBG_SCRATCH.description, DBG_SCRATCH.decode
registry['decoders']['generic']['DBG_SETTLE']          = DBG_SETTLE.description, DBG_SETTLE.decode
registry['decoders']['generic']['DBG_SETTLE_MODE_ERR'] = DBG_SETTLE_MODE_ERR.description, DBG_SETTLE_MODE_ERR.decode
registry['decoders']['generic']['DBG_SETTLE_PREV']     = DBG_SETTLE_PREV.description, DBG_SETTLE_PREV.decode
registry['decoders']['generic']['DCSYNC_CLK']          = DCSYNC_CLK.description, DCSYNC_CLK.decode
registry['decoders']['generic']['DCSYNC_CLK2']         = DCSYNC_CLK2.description, DCSYNC_CLK2.decode
registry['decoders']['generic']['DDRDAT']              = DDRDAT.description, DDRDAT.decode
registry['decoders']['generic']['DDRDAT_P']            = DDRDAT_P.description, DDRDAT_P.decode
registry['decoders']['generic']['DDR_BIST_CSR']        = DDR_BIST_CSR.description, DDR_BIST_CSR.decode
registry['decoders']['generic']['DDR_BIST_DPTH']       = DDR_BIST_DPTH.description, DDR_BIST_DPTH.decode
registry['decoders']['generic']['DDR_BIST_EADR']       = DDR_BIST_EADR.description, DDR_BIST_EADR.decode
registry['decoders']['generic']['DDR_BIST_EDAT']       = DDR_BIST_EDAT.description, DDR_BIST_EDAT.decode
registry['decoders']['generic']['DDR_CH_OFFSET']       = DDR_CH_OFFSET.description, DDR_CH_OFFSET.decode
registry['decoders']['generic']['DDR_CH_P']            = DDR_CH_P.description, DDR_CH_P.decode
registry['decoders']['generic']['DIG_AVG']             = DIG_AVG.description, DIG_AVG.decode
registry['decoders']['generic']['DIG_CSR']             = DIG_CSR.description, DIG_CSR.decode
registry['decoders']['generic']['DIG_ID']              = DIG_ID.description, DIG_ID.decode
registry['decoders']['generic']['DIG_MI_DATA']         = DIG_MI_DATA.description, DIG_MI_DATA.decode
registry['decoders']['generic']['DIG_MV_DATA']         = DIG_MV_DATA.description, DIG_MV_DATA.decode
registry['decoders']['generic']['DIG_START']           = DIG_START.description, DIG_START.decode
registry['decoders']['generic']['DIG_STEP']            = DIG_STEP.description, DIG_STEP.decode
registry['decoders']['generic']['DMA_CPUL']            = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']            = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']             = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DSQ_BASE']            = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']             = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']            = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']             = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']           = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']           = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']         = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']            = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['DUT_CONNECT']         = DUT_CONNECT.description, DUT_CONNECT.decode
registry['decoders']['generic']['EVDSQ']               = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVGEN']               = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']               = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']              = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']              = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['EVTRG_DLY']           = EVTRG_DLY.description, EVTRG_DLY.decode
registry['decoders']['generic']['FCM_CSR']             = FCM_CSR.description, FCM_CSR.decode
registry['decoders']['generic']['FI_COR']              = FI_COR.description, FI_COR.decode
registry['decoders']['generic']['FI_REF']              = FI_REF.description, FI_REF.decode
registry['decoders']['generic']['FORCE_DAC_CSR']       = FORCE_DAC_CSR.description, FORCE_DAC_CSR.decode
registry['decoders']['generic']['FPGA_DIAG']           = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']            = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['FV_COR']              = FV_COR.description, FV_COR.decode
registry['decoders']['generic']['FV_REF']              = FV_REF.description, FV_REF.decode
registry['decoders']['generic']['GPIO']                = GPIO.description, GPIO.decode
registry['decoders']['generic']['HOTSWITCH_CHK']       = HOTSWITCH_CHK.description, HOTSWITCH_CHK.decode
registry['decoders']['generic']['I2C_CSR']             = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']              = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']              = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['ICL_COR']             = ICL_COR.description, ICL_COR.decode
registry['decoders']['generic']['ICL_REF']             = ICL_REF.description, ICL_REF.decode
registry['decoders']['generic']['ILA_CSR']             = ILA_CSR.description, ILA_CSR.decode
registry['decoders']['generic']['ILA_DAT']             = ILA_DAT.description, ILA_DAT.decode
registry['decoders']['generic']['ILA_DAT_P']           = ILA_DAT_P.description, ILA_DAT_P.decode
registry['decoders']['generic']['ILA_TRG_HO']          = ILA_TRG_HO.description, ILA_TRG_HO.decode
registry['decoders']['generic']['ILA_TRG_LOC']         = ILA_TRG_LOC.description, ILA_TRG_LOC.decode
registry['decoders']['generic']['ILA_TRG_MSK']         = ILA_TRG_MSK.description, ILA_TRG_MSK.decode
registry['decoders']['generic']['ILA_TRG_VAL']         = ILA_TRG_VAL.description, ILA_TRG_VAL.decode
registry['decoders']['generic']['INT_DISCON_CTL']      = INT_DISCON_CTL.description, INT_DISCON_CTL.decode
registry['decoders']['generic']['IORLY_SE']            = IORLY_SE.description, IORLY_SE.decode
registry['decoders']['generic']['IO_PREV']             = IO_PREV.description, IO_PREV.decode
registry['decoders']['generic']['IO_PREV_P']           = IO_PREV_P.description, IO_PREV_P.decode
registry['decoders']['generic']['ITRG_CSR']            = ITRG_CSR.description, ITRG_CSR.decode
registry['decoders']['generic']['ITRG_CSR_P']          = ITRG_CSR_P.description, ITRG_CSR_P.decode
registry['decoders']['generic']['ITR_CTL']             = ITR_CTL.description, ITR_CTL.decode
registry['decoders']['generic']['JTAG_CSR']            = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']            = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']            = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']             = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['MIR_CPUL']            = MIR_CPUL.description, MIR_CPUL.decode
registry['decoders']['generic']['MIR_CPUU']            = MIR_CPUU.description, MIR_CPUU.decode
registry['decoders']['generic']['MVD_ADC_CSR']         = MVD_ADC_CSR.description, MVD_ADC_CSR.decode
registry['decoders']['generic']['MVD_SAMPLE_INT']      = MVD_SAMPLE_INT.description, MVD_SAMPLE_INT.decode
registry['decoders']['generic']['PULSE_STAT']          = PULSE_STAT.description, PULSE_STAT.decode
registry['decoders']['generic']['RAIL_COR']            = RAIL_COR.description, RAIL_COR.decode
registry['decoders']['generic']['RAIL_CSR']            = RAIL_CSR.description, RAIL_CSR.decode
registry['decoders']['generic']['RAIL_DCSYNC_CMP']     = RAIL_DCSYNC_CMP.description, RAIL_DCSYNC_CMP.decode
registry['decoders']['generic']['RAIL_DCSYNC_NEG']     = RAIL_DCSYNC_NEG.description, RAIL_DCSYNC_NEG.decode
registry['decoders']['generic']['RAIL_DCSYNC_POS']     = RAIL_DCSYNC_POS.description, RAIL_DCSYNC_POS.decode
registry['decoders']['generic']['RAIL_DCSYNC_RAMP']    = RAIL_DCSYNC_RAMP.description, RAIL_DCSYNC_RAMP.decode
registry['decoders']['generic']['RAIL_IQ']             = RAIL_IQ.description, RAIL_IQ.decode
registry['decoders']['generic']['RAIL_NEG_COEFF']      = RAIL_NEG_COEFF.description, RAIL_NEG_COEFF.decode
registry['decoders']['generic']['RAIL_OVF_LIM']        = RAIL_OVF_LIM.description, RAIL_OVF_LIM.decode
registry['decoders']['generic']['RAIL_POS_COEFF']      = RAIL_POS_COEFF.description, RAIL_POS_COEFF.decode
registry['decoders']['generic']['RAIL_REF']            = RAIL_REF.description, RAIL_REF.decode
registry['decoders']['generic']['RAIL_TIMERS']         = RAIL_TIMERS.description, RAIL_TIMERS.decode
registry['decoders']['generic']['RAIL_VBOOST']         = RAIL_VBOOST.description, RAIL_VBOOST.decode
registry['decoders']['generic']['RDSIZE']              = RDSIZE.description, RDSIZE.decode
registry['decoders']['generic']['RLY_CAL']             = RLY_CAL.description, RLY_CAL.decode
registry['decoders']['generic']['RSC_CPI_FIFO']        = RSC_CPI_FIFO.description, RSC_CPI_FIFO.decode
registry['decoders']['generic']['RSC_CSR']             = RSC_CSR.description, RSC_CSR.decode
registry['decoders']['generic']['RSC_FRAMDAT']         = RSC_FRAMDAT.description, RSC_FRAMDAT.decode
registry['decoders']['generic']['RSC_FRAMDAT_P']       = RSC_FRAMDAT_P.description, RSC_FRAMDAT_P.decode
registry['decoders']['generic']['RSC_I2C_CSR']         = RSC_I2C_CSR.description, RSC_I2C_CSR.decode
registry['decoders']['generic']['RSC_I2C_RD']          = RSC_I2C_RD.description, RSC_I2C_RD.decode
registry['decoders']['generic']['RSC_I2C_WR']          = RSC_I2C_WR.description, RSC_I2C_WR.decode
registry['decoders']['generic']['RSRC_MSK']            = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']          = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['SAMPLE_CNT']          = SAMPLE_CNT.description, SAMPLE_CNT.decode
registry['decoders']['generic']['SBSLV_REV']           = SBSLV_REV.description, SBSLV_REV.decode
registry['decoders']['generic']['SBUS_CTL']            = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']           = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']          = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']           = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG0_CTL']            = SEG0_CTL.description, SEG0_CTL.decode
registry['decoders']['generic']['SEG0_STATL']          = SEG0_STATL.description, SEG0_STATL.decode
registry['decoders']['generic']['SEG0_STATU']          = SEG0_STATU.description, SEG0_STATU.decode
registry['decoders']['generic']['SEG_DIAG']            = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']            = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']           = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']           = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']           = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SETTLE_CTL']          = SETTLE_CTL.description, SETTLE_CTL.decode
registry['decoders']['generic']['SPI_CSR']             = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']              = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']          = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']              = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['STORAGE_LIMIT']       = STORAGE_LIMIT.description, STORAGE_LIMIT.decode
registry['decoders']['generic']['STP_CSR']             = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']           = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']         = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['SW_CAL']              = SW_CAL.description, SW_CAL.decode
registry['decoders']['generic']['TAGDELAY']            = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TM_CMPH']             = TM_CMPH.description, TM_CMPH.decode
registry['decoders']['generic']['TM_CMPL']             = TM_CMPL.description, TM_CMPL.decode
registry['decoders']['generic']['TM_CMP_STAT']         = TM_CMP_STAT.description, TM_CMP_STAT.decode
registry['decoders']['generic']['TM_FREQ_CSR']         = TM_FREQ_CSR.description, TM_FREQ_CSR.decode
registry['decoders']['generic']['TM_FREQ_CTR']         = TM_FREQ_CTR.description, TM_FREQ_CTR.decode
registry['decoders']['generic']['TM_FREQ_GATE']        = TM_FREQ_GATE.description, TM_FREQ_GATE.decode
registry['decoders']['generic']['TM_GATE_DLY']         = TM_GATE_DLY.description, TM_GATE_DLY.decode
registry['decoders']['generic']['TM_TRIG_CFG']         = TM_TRIG_CFG.description, TM_TRIG_CFG.decode
registry['decoders']['generic']['TM_TSU_CSR']          = TM_TSU_CSR.description, TM_TSU_CSR.decode
registry['decoders']['generic']['TM_TSU_MEM']          = TM_TSU_MEM.description, TM_TSU_MEM.decode
registry['decoders']['generic']['TM_TSU_MODE']         = TM_TSU_MODE.description, TM_TSU_MODE.decode
registry['decoders']['generic']['TM_TSU_PTR']          = TM_TSU_PTR.description, TM_TSU_PTR.decode
registry['decoders']['generic']['TM_TSU_STMP']         = TM_TSU_STMP.description, TM_TSU_STMP.decode
registry['decoders']['generic']['VCL_COR']             = VCL_COR.description, VCL_COR.decode
registry['decoders']['generic']['VCL_REF']             = VCL_REF.description, VCL_REF.decode
registry['decoders']['generic']['VIC_AWG_BSY']         = VIC_AWG_BSY.description, VIC_AWG_BSY.decode
registry['decoders']['generic']['VIC_AWG_TR_STAT']     = VIC_AWG_TR_STAT.description, VIC_AWG_TR_STAT.decode
registry['decoders']['generic']['VIC_CAPTURE_TD_STAT'] = VIC_CAPTURE_TD_STAT.description, VIC_CAPTURE_TD_STAT.decode
registry['decoders']['generic']['VIC_CHAN_BSY']        = VIC_CHAN_BSY.description, VIC_CHAN_BSY.decode
registry['decoders']['generic']['VIC_DIG_TR_STAT']     = VIC_DIG_TR_STAT.description, VIC_DIG_TR_STAT.decode
registry['decoders']['generic']['VIC_FASTCLP_FCM_ERR'] = VIC_FASTCLP_FCM_ERR.description, VIC_FASTCLP_FCM_ERR.decode
registry['decoders']['generic']['VIC_GCSR']            = VIC_GCSR.description, VIC_GCSR.decode
registry['decoders']['generic']['VIC_ICL_ALM']         = VIC_ICL_ALM.description, VIC_ICL_ALM.decode
registry['decoders']['generic']['VIC_OVF_STAT']        = VIC_OVF_STAT.description, VIC_OVF_STAT.decode
registry['decoders']['generic']['VIC_SAFETY']          = VIC_SAFETY.description, VIC_SAFETY.decode
registry['decoders']['generic']['VIC_SETTLE']          = VIC_SETTLE.description, VIC_SETTLE.decode
registry['decoders']['generic']['VIC_STAT']            = VIC_STAT.description, VIC_STAT.decode
registry['decoders']['generic']['VIC_VCL_ALM']         = VIC_VCL_ALM.description, VIC_VCL_ALM.decode
registry['decoders']['generic']['VI_ADC_CSR']          = VI_ADC_CSR.description, VI_ADC_CSR.decode
registry['decoders']['generic']['VI_ADC_DATA']         = VI_ADC_DATA.description, VI_ADC_DATA.decode
registry['decoders']['generic']['XADC_CSR']            = XADC_CSR.description, XADC_CSR.decode
registry['decoders']['generic']['XADC_READ']           = XADC_READ.description, XADC_READ.decode
registry['decoders']['generic']['XADC_READ_P']         = XADC_READ_P.description, XADC_READ_P.decode
