#!/usr/bin/python3
# Wed Oct 19 12:15:55 2022
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class ADCREF_SW:

    @staticmethod
    def description():
        return ['%5s%5s%8s' % ('BUSY', 'HRNG', 'GND_DGS'),'%5s%5s%8s' % ('----', '----', '-------')]

    @staticmethod
    def decode(ADCREF_SW):

        FIELD_BUSY = (ADCREF_SW & SEG.ADCREF_SW_BUSY) >> SEG.ADCREF_SW_BUSY_OFFSET
        FIELD_HRNG = (ADCREF_SW & SEG.ADCREF_SW_HRNG) >> SEG.ADCREF_SW_HRNG_OFFSET
        FIELD_GND_DGS = (ADCREF_SW & SEG.ADCREF_SW_GND_DGS) >> SEG.ADCREF_SW_GND_DGS_OFFSET

        return ['%5s%5s%8s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_HRNG)[-1:],ltoa(FIELD_GND_DGS)[-1:])]

################################################################################
#
class ADC_CAL:

    @staticmethod
    def description():
        return ['%7s' % ('CALDAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(ADC_CAL):

        FIELD_CALDAT = (ADC_CAL & SEG.ADC_CAL_CALDAT) >> SEG.ADC_CAL_CALDAT_OFFSET

        return ['%7s' % (ltoa(FIELD_CALDAT)[-5:])]

################################################################################
#
class ADC_CAL_MODE:

    @staticmethod
    def description():
        return ['%8s%12s%15s' % ('UNF_OVF', 'ADC_CAL_INH', 'ADC_CAL_CM_INH'),'%8s%12s%15s' % ('-------', '-----------', '--------------')]

    @staticmethod
    def decode(ADC_CAL_MODE):

        FIELD_UNF_OVF = (ADC_CAL_MODE & SEG.ADC_CAL_MODE_UNF_OVF) >> SEG.ADC_CAL_MODE_UNF_OVF_OFFSET
        FIELD_ADC_CAL_INH = (ADC_CAL_MODE & SEG.ADC_CAL_MODE_ADC_CAL_INH) >> SEG.ADC_CAL_MODE_ADC_CAL_INH_OFFSET
        FIELD_ADC_CAL_CM_INH = (ADC_CAL_MODE & SEG.ADC_CAL_MODE_ADC_CAL_CM_INH) >> SEG.ADC_CAL_MODE_ADC_CAL_CM_INH_OFFSET

        return ['%8s%12s%15s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_ADC_CAL_INH)[-1:],ltoa(FIELD_ADC_CAL_CM_INH)[-1:])]

################################################################################
#
class ADC_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(ADC_CAL_P):

        FIELD_ADR = (ADC_CAL_P & SEG.ADC_CAL_P_ADR) >> SEG.ADC_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class ADC_CFG:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % ('SSCH8', 'SSCH7', 'SSCH6', 'SSCH5', 'SSCH4', 'SSCH3', 'SSCH2', 'SSCH1'),'%6s%6s%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(ADC_CFG):

        FIELD_SSCH8 = (ADC_CFG & SEG.ADC_CFG_SSCH8) >> SEG.ADC_CFG_SSCH8_OFFSET
        FIELD_SSCH7 = (ADC_CFG & SEG.ADC_CFG_SSCH7) >> SEG.ADC_CFG_SSCH7_OFFSET
        FIELD_SSCH6 = (ADC_CFG & SEG.ADC_CFG_SSCH6) >> SEG.ADC_CFG_SSCH6_OFFSET
        FIELD_SSCH5 = (ADC_CFG & SEG.ADC_CFG_SSCH5) >> SEG.ADC_CFG_SSCH5_OFFSET
        FIELD_SSCH4 = (ADC_CFG & SEG.ADC_CFG_SSCH4) >> SEG.ADC_CFG_SSCH4_OFFSET
        FIELD_SSCH3 = (ADC_CFG & SEG.ADC_CFG_SSCH3) >> SEG.ADC_CFG_SSCH3_OFFSET
        FIELD_SSCH2 = (ADC_CFG & SEG.ADC_CFG_SSCH2) >> SEG.ADC_CFG_SSCH2_OFFSET
        FIELD_SSCH1 = (ADC_CFG & SEG.ADC_CFG_SSCH1) >> SEG.ADC_CFG_SSCH1_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_SSCH8)[-1:],ltoa(FIELD_SSCH7)[-1:],ltoa(FIELD_SSCH6)[-1:],ltoa(FIELD_SSCH5)[-1:],ltoa(FIELD_SSCH4)[-1:],ltoa(FIELD_SSCH3)[-1:],ltoa(FIELD_SSCH2)[-1:],ltoa(FIELD_SSCH1)[-1:])]

################################################################################
#
class ADC_RAW_DAT:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(ADC_RAW_DAT):

        FIELD_VAL = (ADC_RAW_DAT & SEG.ADC_RAW_DAT_VAL) >> SEG.ADC_RAW_DAT_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class AVG_CNT:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(AVG_CNT):

        FIELD_VAL = (AVG_CNT & SEG.AVG_CNT_VAL) >> SEG.AVG_CNT_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class AVG_SIZE:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(AVG_SIZE):

        FIELD_VAL = (AVG_SIZE & SEG.AVG_SIZE_VAL) >> SEG.AVG_SIZE_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class CALBUS:

    @staticmethod
    def description():
        return ['%5s%6s%6s%4s%4s%4s%4s%4s' % ('CVAL', 'CBRST', 'CBUSY', 'G', 'LS', 'HS', 'LF', 'HF'),'%5s%6s%6s%4s%4s%4s%4s%4s' % ('----', '-----', '-----', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(CALBUS):

        FIELD_CVAL = (CALBUS & CPIN.CALBUS_CVAL) >> CPIN.CALBUS_CVAL_OFFSET
        FIELD_CBRST = (CALBUS & CPIN.CALBUS_CBRST) >> CPIN.CALBUS_CBRST_OFFSET
        FIELD_CBUSY = (CALBUS & CPIN.CALBUS_CBUSY) >> CPIN.CALBUS_CBUSY_OFFSET
        FIELD_G = (CALBUS & CPIN.CALBUS_G) >> CPIN.CALBUS_G_OFFSET
        FIELD_LS = (CALBUS & CPIN.CALBUS_LS) >> CPIN.CALBUS_LS_OFFSET
        FIELD_HS = (CALBUS & CPIN.CALBUS_HS) >> CPIN.CALBUS_HS_OFFSET
        FIELD_LF = (CALBUS & CPIN.CALBUS_LF) >> CPIN.CALBUS_LF_OFFSET
        FIELD_HF = (CALBUS & CPIN.CALBUS_HF) >> CPIN.CALBUS_HF_OFFSET

        return ['%5s%6s%6s%4s%4s%4s%4s%4s' % (ltoa(FIELD_CVAL)[-4:],ltoa(FIELD_CBRST)[-1:],ltoa(FIELD_CBUSY)[-1:],ltoa(FIELD_G)[-1:],ltoa(FIELD_LS)[-1:],ltoa(FIELD_HS)[-1:],ltoa(FIELD_LF)[-1:],ltoa(FIELD_HF)[-1:])]

################################################################################
#
class CHSW_CSR:

    @staticmethod
    def description():
        return ['%8s%5s%5s' % ('PENDING', 'BUSY', 'PROG'),'%8s%5s%5s' % ('-------', '----', '----')]

    @staticmethod
    def decode(CHSW_CSR):

        FIELD_PENDING = (CHSW_CSR & SEG.CHSW_CSR_PENDING) >> SEG.CHSW_CSR_PENDING_OFFSET
        FIELD_BUSY = (CHSW_CSR & SEG.CHSW_CSR_BUSY) >> SEG.CHSW_CSR_BUSY_OFFSET
        FIELD_PROG = (CHSW_CSR & SEG.CHSW_CSR_PROG) >> SEG.CHSW_CSR_PROG_OFFSET

        return ['%8s%5s%5s' % (ltoa(FIELD_PENDING)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_PROG)[-1:])]

################################################################################
#
class CHSW_PREV:

    @staticmethod
    def description():
        return ['%6s%6s' % ('K_ADC', 'K_PMU'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(CHSW_PREV):

        FIELD_K_ADC = (CHSW_PREV & SEG.CHSW_PREV_K_ADC) >> SEG.CHSW_PREV_K_ADC_OFFSET
        FIELD_K_PMU = (CHSW_PREV & SEG.CHSW_PREV_K_PMU) >> SEG.CHSW_PREV_K_PMU_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_K_ADC)[-1:],ltoa(FIELD_K_PMU)[-1:])]

################################################################################
#
class CHSW_STATE:

    @staticmethod
    def description():
        return ['%8s%6s%6s' % ('PENDING', 'K_ADC', 'K_PMU'),'%8s%6s%6s' % ('-------', '-----', '-----')]

    @staticmethod
    def decode(CHSW_STATE):

        FIELD_PENDING = (CHSW_STATE & SEG.CHSW_STATE_PENDING) >> SEG.CHSW_STATE_PENDING_OFFSET
        FIELD_K_ADC = (CHSW_STATE & SEG.CHSW_STATE_K_ADC) >> SEG.CHSW_STATE_K_ADC_OFFSET
        FIELD_K_PMU = (CHSW_STATE & SEG.CHSW_STATE_K_PMU) >> SEG.CHSW_STATE_K_PMU_OFFSET

        return ['%8s%6s%6s' % (ltoa(FIELD_PENDING)[-1:],ltoa(FIELD_K_ADC)[-1:],ltoa(FIELD_K_PMU)[-1:])]

################################################################################
#
class CH_ACC:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CH_ACC):

        FIELD_VAL = (CH_ACC & SEG.CH_ACC_VAL) >> SEG.CH_ACC_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class CH_ACC_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADDR',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH_ACC_P):

        FIELD_ADDR = (CH_ACC_P & SEG.CH_ACC_P_ADDR) >> SEG.CH_ACC_P_ADDR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADDR)[-1:])]

################################################################################
#
class CKR_RST:

    @staticmethod
    def description():
        return ['%9s%8s%8s%9s' % ('PCIE_RST', 'SDR_RST', 'LCL_RST', 'GLBL_RST'),'%9s%8s%8s%9s' % ('--------', '-------', '-------', '--------')]

    @staticmethod
    def decode(CKR_RST):

        FIELD_PCIE_RST = (CKR_RST & CPIN.CKR_RST_PCIE_RST) >> CPIN.CKR_RST_PCIE_RST_OFFSET
        FIELD_SDR_RST = (CKR_RST & CPIN.CKR_RST_SDR_RST) >> CPIN.CKR_RST_SDR_RST_OFFSET
        FIELD_LCL_RST = (CKR_RST & CPIN.CKR_RST_LCL_RST) >> CPIN.CKR_RST_LCL_RST_OFFSET
        FIELD_GLBL_RST = (CKR_RST & CPIN.CKR_RST_GLBL_RST) >> CPIN.CKR_RST_GLBL_RST_OFFSET

        return ['%9s%8s%8s%9s' % (ltoa(FIELD_PCIE_RST)[-1:],ltoa(FIELD_SDR_RST)[-1:],ltoa(FIELD_LCL_RST)[-1:],ltoa(FIELD_GLBL_RST)[-1:])]

################################################################################
#
class CNV_RESYNC_INT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CNV_RESYNC_INT):

        FIELD_VAL = (CNV_RESYNC_INT & SEG.CNV_RESYNC_INT_VAL) >> SEG.CNV_RESYNC_INT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CONTROL:

    @staticmethod
    def description():
        return ['%5s' % ('MODE',),'%5s' % ('----',)]

    @staticmethod
    def decode(CONTROL):

        FIELD_MODE = (CONTROL & SEG.CONTROL_MODE) >> SEG.CONTROL_MODE_OFFSET

        return ['%5s' % (ltoa(FIELD_MODE)[-1:])]

################################################################################
#
class CPSW_CSR:

    @staticmethod
    def description():
        return ['%9s%8s%5s%5s' % ('CFG_DONE', 'PENDING', 'BUSY', 'PROG'),'%9s%8s%5s%5s' % ('--------', '-------', '----', '----')]

    @staticmethod
    def decode(CPSW_CSR):

        FIELD_CFG_DONE = (CPSW_CSR & SEG.CPSW_CSR_CFG_DONE) >> SEG.CPSW_CSR_CFG_DONE_OFFSET
        FIELD_PENDING = (CPSW_CSR & SEG.CPSW_CSR_PENDING) >> SEG.CPSW_CSR_PENDING_OFFSET
        FIELD_BUSY = (CPSW_CSR & SEG.CPSW_CSR_BUSY) >> SEG.CPSW_CSR_BUSY_OFFSET
        FIELD_PROG = (CPSW_CSR & SEG.CPSW_CSR_PROG) >> SEG.CPSW_CSR_PROG_OFFSET

        return ['%9s%8s%5s%5s' % (ltoa(FIELD_CFG_DONE)[-1:],ltoa(FIELD_PENDING)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_PROG)[-1:])]

################################################################################
#
class CPSW_PREV0:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%11s%11s%11s%11s%11s%11s%11s%11s%15s%11s%11s%9s%8s%8s%8s%8s' % ('953KS', '200KS', '47K5S', '10K2S', '2K37S', '499RS', '100RS', '24R9S', '953KF', '200KF', '47K5F', '10K2F', '2K37F', '499RF', '100RF', '24R9F', 'GND_SENSE4', 'GND_SENSE3', 'GND_SENSE2', 'GND_SENSE1', 'CAL_SENSE4', 'CAL_SENSE3', 'CAL_SENSE2', 'CAL_SENSE1', 'BD_CAL_MON_REF', 'BD_CAL_MON', 'CAL_HS_TIE', 'CDAC_TIE', 'GS4_TIE', 'GS3_TIE', 'GS2_TIE', 'GS1_TIE'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%11s%11s%11s%11s%11s%11s%11s%11s%15s%11s%11s%9s%8s%8s%8s%8s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '----------', '----------', '----------', '----------', '----------', '----------', '----------', '----------', '--------------', '----------', '----------', '--------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(CPSW_PREV0):

        FIELD_953KS = (CPSW_PREV0 & SEG.CPSW_PREV0_953KS) >> SEG.CPSW_PREV0_953KS_OFFSET
        FIELD_200KS = (CPSW_PREV0 & SEG.CPSW_PREV0_200KS) >> SEG.CPSW_PREV0_200KS_OFFSET
        FIELD_47K5S = (CPSW_PREV0 & SEG.CPSW_PREV0_47K5S) >> SEG.CPSW_PREV0_47K5S_OFFSET
        FIELD_10K2S = (CPSW_PREV0 & SEG.CPSW_PREV0_10K2S) >> SEG.CPSW_PREV0_10K2S_OFFSET
        FIELD_2K37S = (CPSW_PREV0 & SEG.CPSW_PREV0_2K37S) >> SEG.CPSW_PREV0_2K37S_OFFSET
        FIELD_499RS = (CPSW_PREV0 & SEG.CPSW_PREV0_499RS) >> SEG.CPSW_PREV0_499RS_OFFSET
        FIELD_100RS = (CPSW_PREV0 & SEG.CPSW_PREV0_100RS) >> SEG.CPSW_PREV0_100RS_OFFSET
        FIELD_24R9S = (CPSW_PREV0 & SEG.CPSW_PREV0_24R9S) >> SEG.CPSW_PREV0_24R9S_OFFSET
        FIELD_953KF = (CPSW_PREV0 & SEG.CPSW_PREV0_953KF) >> SEG.CPSW_PREV0_953KF_OFFSET
        FIELD_200KF = (CPSW_PREV0 & SEG.CPSW_PREV0_200KF) >> SEG.CPSW_PREV0_200KF_OFFSET
        FIELD_47K5F = (CPSW_PREV0 & SEG.CPSW_PREV0_47K5F) >> SEG.CPSW_PREV0_47K5F_OFFSET
        FIELD_10K2F = (CPSW_PREV0 & SEG.CPSW_PREV0_10K2F) >> SEG.CPSW_PREV0_10K2F_OFFSET
        FIELD_2K37F = (CPSW_PREV0 & SEG.CPSW_PREV0_2K37F) >> SEG.CPSW_PREV0_2K37F_OFFSET
        FIELD_499RF = (CPSW_PREV0 & SEG.CPSW_PREV0_499RF) >> SEG.CPSW_PREV0_499RF_OFFSET
        FIELD_100RF = (CPSW_PREV0 & SEG.CPSW_PREV0_100RF) >> SEG.CPSW_PREV0_100RF_OFFSET
        FIELD_24R9F = (CPSW_PREV0 & SEG.CPSW_PREV0_24R9F) >> SEG.CPSW_PREV0_24R9F_OFFSET
        FIELD_GND_SENSE4 = (CPSW_PREV0 & SEG.CPSW_PREV0_GND_SENSE4) >> SEG.CPSW_PREV0_GND_SENSE4_OFFSET
        FIELD_GND_SENSE3 = (CPSW_PREV0 & SEG.CPSW_PREV0_GND_SENSE3) >> SEG.CPSW_PREV0_GND_SENSE3_OFFSET
        FIELD_GND_SENSE2 = (CPSW_PREV0 & SEG.CPSW_PREV0_GND_SENSE2) >> SEG.CPSW_PREV0_GND_SENSE2_OFFSET
        FIELD_GND_SENSE1 = (CPSW_PREV0 & SEG.CPSW_PREV0_GND_SENSE1) >> SEG.CPSW_PREV0_GND_SENSE1_OFFSET
        FIELD_CAL_SENSE4 = (CPSW_PREV0 & SEG.CPSW_PREV0_CAL_SENSE4) >> SEG.CPSW_PREV0_CAL_SENSE4_OFFSET
        FIELD_CAL_SENSE3 = (CPSW_PREV0 & SEG.CPSW_PREV0_CAL_SENSE3) >> SEG.CPSW_PREV0_CAL_SENSE3_OFFSET
        FIELD_CAL_SENSE2 = (CPSW_PREV0 & SEG.CPSW_PREV0_CAL_SENSE2) >> SEG.CPSW_PREV0_CAL_SENSE2_OFFSET
        FIELD_CAL_SENSE1 = (CPSW_PREV0 & SEG.CPSW_PREV0_CAL_SENSE1) >> SEG.CPSW_PREV0_CAL_SENSE1_OFFSET
        FIELD_BD_CAL_MON_REF = (CPSW_PREV0 & SEG.CPSW_PREV0_BD_CAL_MON_REF) >> SEG.CPSW_PREV0_BD_CAL_MON_REF_OFFSET
        FIELD_BD_CAL_MON = (CPSW_PREV0 & SEG.CPSW_PREV0_BD_CAL_MON) >> SEG.CPSW_PREV0_BD_CAL_MON_OFFSET
        FIELD_CAL_HS_TIE = (CPSW_PREV0 & SEG.CPSW_PREV0_CAL_HS_TIE) >> SEG.CPSW_PREV0_CAL_HS_TIE_OFFSET
        FIELD_CDAC_TIE = (CPSW_PREV0 & SEG.CPSW_PREV0_CDAC_TIE) >> SEG.CPSW_PREV0_CDAC_TIE_OFFSET
        FIELD_GS4_TIE = (CPSW_PREV0 & SEG.CPSW_PREV0_GS4_TIE) >> SEG.CPSW_PREV0_GS4_TIE_OFFSET
        FIELD_GS3_TIE = (CPSW_PREV0 & SEG.CPSW_PREV0_GS3_TIE) >> SEG.CPSW_PREV0_GS3_TIE_OFFSET
        FIELD_GS2_TIE = (CPSW_PREV0 & SEG.CPSW_PREV0_GS2_TIE) >> SEG.CPSW_PREV0_GS2_TIE_OFFSET
        FIELD_GS1_TIE = (CPSW_PREV0 & SEG.CPSW_PREV0_GS1_TIE) >> SEG.CPSW_PREV0_GS1_TIE_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%11s%11s%11s%11s%11s%11s%11s%11s%15s%11s%11s%9s%8s%8s%8s%8s' % (ltoa(FIELD_953KS)[-1:],ltoa(FIELD_200KS)[-1:],ltoa(FIELD_47K5S)[-1:],ltoa(FIELD_10K2S)[-1:],ltoa(FIELD_2K37S)[-1:],ltoa(FIELD_499RS)[-1:],ltoa(FIELD_100RS)[-1:],ltoa(FIELD_24R9S)[-1:],ltoa(FIELD_953KF)[-1:],ltoa(FIELD_200KF)[-1:],ltoa(FIELD_47K5F)[-1:],ltoa(FIELD_10K2F)[-1:],ltoa(FIELD_2K37F)[-1:],ltoa(FIELD_499RF)[-1:],ltoa(FIELD_100RF)[-1:],ltoa(FIELD_24R9F)[-1:],ltoa(FIELD_GND_SENSE4)[-1:],ltoa(FIELD_GND_SENSE3)[-1:],ltoa(FIELD_GND_SENSE2)[-1:],ltoa(FIELD_GND_SENSE1)[-1:],ltoa(FIELD_CAL_SENSE4)[-1:],ltoa(FIELD_CAL_SENSE3)[-1:],ltoa(FIELD_CAL_SENSE2)[-1:],ltoa(FIELD_CAL_SENSE1)[-1:],ltoa(FIELD_BD_CAL_MON_REF)[-1:],ltoa(FIELD_BD_CAL_MON)[-1:],ltoa(FIELD_CAL_HS_TIE)[-1:],ltoa(FIELD_CDAC_TIE)[-1:],ltoa(FIELD_GS4_TIE)[-1:],ltoa(FIELD_GS3_TIE)[-1:],ltoa(FIELD_GS2_TIE)[-1:],ltoa(FIELD_GS1_TIE)[-1:])]

################################################################################
#
class CPSW_PREV1:

    @staticmethod
    def description():
        return ['%7s%9s%8s%8s%6s%6s%6s%6s%10s%10s%10s%10s%9s%9s%9s%9s%6s%6s%5s%5s%5s%5s%7s%5s' % ('GND_LS', 'R_COM_LS', 'CDAC_HS', 'CDAC_HR', 'CX_51', 'CX_50', 'CX_49', 'CX_48', 'CDAC4_CF4', 'CDAC3_CF3', 'CDAC2_CF2', 'CDAC1_CF1', 'CDAC4_HS', 'CDAC3_HS', 'CDAC2_HS', 'CDAC1_HS', 'CX_39', 'CX_38', 'K_F3', 'K_F2', 'K_F1', 'K_F0', 'R_2P5V', 'R_0V'),'%7s%9s%8s%8s%6s%6s%6s%6s%10s%10s%10s%10s%9s%9s%9s%9s%6s%6s%5s%5s%5s%5s%7s%5s' % ('------', '--------', '-------', '-------', '-----', '-----', '-----', '-----', '---------', '---------', '---------', '---------', '--------', '--------', '--------', '--------', '-----', '-----', '----', '----', '----', '----', '------', '----')]

    @staticmethod
    def decode(CPSW_PREV1):

        FIELD_GND_LS = (CPSW_PREV1 & SEG.CPSW_PREV1_GND_LS) >> SEG.CPSW_PREV1_GND_LS_OFFSET
        FIELD_R_COM_LS = (CPSW_PREV1 & SEG.CPSW_PREV1_R_COM_LS) >> SEG.CPSW_PREV1_R_COM_LS_OFFSET
        FIELD_CDAC_HS = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC_HS) >> SEG.CPSW_PREV1_CDAC_HS_OFFSET
        FIELD_CDAC_HR = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC_HR) >> SEG.CPSW_PREV1_CDAC_HR_OFFSET
        FIELD_CX_51 = (CPSW_PREV1 & SEG.CPSW_PREV1_CX_51) >> SEG.CPSW_PREV1_CX_51_OFFSET
        FIELD_CX_50 = (CPSW_PREV1 & SEG.CPSW_PREV1_CX_50) >> SEG.CPSW_PREV1_CX_50_OFFSET
        FIELD_CX_49 = (CPSW_PREV1 & SEG.CPSW_PREV1_CX_49) >> SEG.CPSW_PREV1_CX_49_OFFSET
        FIELD_CX_48 = (CPSW_PREV1 & SEG.CPSW_PREV1_CX_48) >> SEG.CPSW_PREV1_CX_48_OFFSET
        FIELD_CDAC4_CF4 = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC4_CF4) >> SEG.CPSW_PREV1_CDAC4_CF4_OFFSET
        FIELD_CDAC3_CF3 = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC3_CF3) >> SEG.CPSW_PREV1_CDAC3_CF3_OFFSET
        FIELD_CDAC2_CF2 = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC2_CF2) >> SEG.CPSW_PREV1_CDAC2_CF2_OFFSET
        FIELD_CDAC1_CF1 = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC1_CF1) >> SEG.CPSW_PREV1_CDAC1_CF1_OFFSET
        FIELD_CDAC4_HS = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC4_HS) >> SEG.CPSW_PREV1_CDAC4_HS_OFFSET
        FIELD_CDAC3_HS = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC3_HS) >> SEG.CPSW_PREV1_CDAC3_HS_OFFSET
        FIELD_CDAC2_HS = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC2_HS) >> SEG.CPSW_PREV1_CDAC2_HS_OFFSET
        FIELD_CDAC1_HS = (CPSW_PREV1 & SEG.CPSW_PREV1_CDAC1_HS) >> SEG.CPSW_PREV1_CDAC1_HS_OFFSET
        FIELD_CX_39 = (CPSW_PREV1 & SEG.CPSW_PREV1_CX_39) >> SEG.CPSW_PREV1_CX_39_OFFSET
        FIELD_CX_38 = (CPSW_PREV1 & SEG.CPSW_PREV1_CX_38) >> SEG.CPSW_PREV1_CX_38_OFFSET
        FIELD_K_F3 = (CPSW_PREV1 & SEG.CPSW_PREV1_K_F3) >> SEG.CPSW_PREV1_K_F3_OFFSET
        FIELD_K_F2 = (CPSW_PREV1 & SEG.CPSW_PREV1_K_F2) >> SEG.CPSW_PREV1_K_F2_OFFSET
        FIELD_K_F1 = (CPSW_PREV1 & SEG.CPSW_PREV1_K_F1) >> SEG.CPSW_PREV1_K_F1_OFFSET
        FIELD_K_F0 = (CPSW_PREV1 & SEG.CPSW_PREV1_K_F0) >> SEG.CPSW_PREV1_K_F0_OFFSET
        FIELD_R_2P5V = (CPSW_PREV1 & SEG.CPSW_PREV1_R_2P5V) >> SEG.CPSW_PREV1_R_2P5V_OFFSET
        FIELD_R_0V = (CPSW_PREV1 & SEG.CPSW_PREV1_R_0V) >> SEG.CPSW_PREV1_R_0V_OFFSET

        return ['%7s%9s%8s%8s%6s%6s%6s%6s%10s%10s%10s%10s%9s%9s%9s%9s%6s%6s%5s%5s%5s%5s%7s%5s' % (ltoa(FIELD_GND_LS)[-1:],ltoa(FIELD_R_COM_LS)[-1:],ltoa(FIELD_CDAC_HS)[-1:],ltoa(FIELD_CDAC_HR)[-1:],ltoa(FIELD_CX_51)[-1:],ltoa(FIELD_CX_50)[-1:],ltoa(FIELD_CX_49)[-1:],ltoa(FIELD_CX_48)[-1:],ltoa(FIELD_CDAC4_CF4)[-1:],ltoa(FIELD_CDAC3_CF3)[-1:],ltoa(FIELD_CDAC2_CF2)[-1:],ltoa(FIELD_CDAC1_CF1)[-1:],ltoa(FIELD_CDAC4_HS)[-1:],ltoa(FIELD_CDAC3_HS)[-1:],ltoa(FIELD_CDAC2_HS)[-1:],ltoa(FIELD_CDAC1_HS)[-1:],ltoa(FIELD_CX_39)[-1:],ltoa(FIELD_CX_38)[-1:],ltoa(FIELD_K_F3)[-1:],ltoa(FIELD_K_F2)[-1:],ltoa(FIELD_K_F1)[-1:],ltoa(FIELD_K_F0)[-1:],ltoa(FIELD_R_2P5V)[-1:],ltoa(FIELD_R_0V)[-1:])]

################################################################################
#
class CPSW_ST0:

    @staticmethod
    def description():
        return ['%11s%11s%11s%11s%11s%11s%11s%11s%15s%11s%11s%9s%8s%8s%8s%8s' % ('GND_SENSE4', 'GND_SENSE3', 'GND_SENSE2', 'GND_SENSE1', 'CAL_SENSE4', 'CAL_SENSE3', 'CAL_SENSE2', 'CAL_SENSE1', 'BD_CAL_MON_REF', 'BD_CAL_MON', 'CAL_HS_TIE', 'CDAC_TIE', 'GS4_TIE', 'GS3_TIE', 'GS2_TIE', 'GS1_TIE'),'%11s%11s%11s%11s%11s%11s%11s%11s%15s%11s%11s%9s%8s%8s%8s%8s' % ('----------', '----------', '----------', '----------', '----------', '----------', '----------', '----------', '--------------', '----------', '----------', '--------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(CPSW_ST0):

        FIELD_GND_SENSE4 = (CPSW_ST0 & SEG.CPSW_ST0_GND_SENSE4) >> SEG.CPSW_ST0_GND_SENSE4_OFFSET
        FIELD_GND_SENSE3 = (CPSW_ST0 & SEG.CPSW_ST0_GND_SENSE3) >> SEG.CPSW_ST0_GND_SENSE3_OFFSET
        FIELD_GND_SENSE2 = (CPSW_ST0 & SEG.CPSW_ST0_GND_SENSE2) >> SEG.CPSW_ST0_GND_SENSE2_OFFSET
        FIELD_GND_SENSE1 = (CPSW_ST0 & SEG.CPSW_ST0_GND_SENSE1) >> SEG.CPSW_ST0_GND_SENSE1_OFFSET
        FIELD_CAL_SENSE4 = (CPSW_ST0 & SEG.CPSW_ST0_CAL_SENSE4) >> SEG.CPSW_ST0_CAL_SENSE4_OFFSET
        FIELD_CAL_SENSE3 = (CPSW_ST0 & SEG.CPSW_ST0_CAL_SENSE3) >> SEG.CPSW_ST0_CAL_SENSE3_OFFSET
        FIELD_CAL_SENSE2 = (CPSW_ST0 & SEG.CPSW_ST0_CAL_SENSE2) >> SEG.CPSW_ST0_CAL_SENSE2_OFFSET
        FIELD_CAL_SENSE1 = (CPSW_ST0 & SEG.CPSW_ST0_CAL_SENSE1) >> SEG.CPSW_ST0_CAL_SENSE1_OFFSET
        FIELD_BD_CAL_MON_REF = (CPSW_ST0 & SEG.CPSW_ST0_BD_CAL_MON_REF) >> SEG.CPSW_ST0_BD_CAL_MON_REF_OFFSET
        FIELD_BD_CAL_MON = (CPSW_ST0 & SEG.CPSW_ST0_BD_CAL_MON) >> SEG.CPSW_ST0_BD_CAL_MON_OFFSET
        FIELD_CAL_HS_TIE = (CPSW_ST0 & SEG.CPSW_ST0_CAL_HS_TIE) >> SEG.CPSW_ST0_CAL_HS_TIE_OFFSET
        FIELD_CDAC_TIE = (CPSW_ST0 & SEG.CPSW_ST0_CDAC_TIE) >> SEG.CPSW_ST0_CDAC_TIE_OFFSET
        FIELD_GS4_TIE = (CPSW_ST0 & SEG.CPSW_ST0_GS4_TIE) >> SEG.CPSW_ST0_GS4_TIE_OFFSET
        FIELD_GS3_TIE = (CPSW_ST0 & SEG.CPSW_ST0_GS3_TIE) >> SEG.CPSW_ST0_GS3_TIE_OFFSET
        FIELD_GS2_TIE = (CPSW_ST0 & SEG.CPSW_ST0_GS2_TIE) >> SEG.CPSW_ST0_GS2_TIE_OFFSET
        FIELD_GS1_TIE = (CPSW_ST0 & SEG.CPSW_ST0_GS1_TIE) >> SEG.CPSW_ST0_GS1_TIE_OFFSET

        return ['%11s%11s%11s%11s%11s%11s%11s%11s%15s%11s%11s%9s%8s%8s%8s%8s' % (ltoa(FIELD_GND_SENSE4)[-1:],ltoa(FIELD_GND_SENSE3)[-1:],ltoa(FIELD_GND_SENSE2)[-1:],ltoa(FIELD_GND_SENSE1)[-1:],ltoa(FIELD_CAL_SENSE4)[-1:],ltoa(FIELD_CAL_SENSE3)[-1:],ltoa(FIELD_CAL_SENSE2)[-1:],ltoa(FIELD_CAL_SENSE1)[-1:],ltoa(FIELD_BD_CAL_MON_REF)[-1:],ltoa(FIELD_BD_CAL_MON)[-1:],ltoa(FIELD_CAL_HS_TIE)[-1:],ltoa(FIELD_CDAC_TIE)[-1:],ltoa(FIELD_GS4_TIE)[-1:],ltoa(FIELD_GS3_TIE)[-1:],ltoa(FIELD_GS2_TIE)[-1:],ltoa(FIELD_GS1_TIE)[-1:])]

################################################################################
#
class CPSW_ST1:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % ('953KS', '200KS', '47K5S', '10K2S', '2K37S', '499RS', '100RS', '24R9S', '953KF', '200KF', '47K5F', '10K2F', '2K37F', '499RF', '100RF', '24R9F'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(CPSW_ST1):

        FIELD_953KS = (CPSW_ST1 & SEG.CPSW_ST1_953KS) >> SEG.CPSW_ST1_953KS_OFFSET
        FIELD_200KS = (CPSW_ST1 & SEG.CPSW_ST1_200KS) >> SEG.CPSW_ST1_200KS_OFFSET
        FIELD_47K5S = (CPSW_ST1 & SEG.CPSW_ST1_47K5S) >> SEG.CPSW_ST1_47K5S_OFFSET
        FIELD_10K2S = (CPSW_ST1 & SEG.CPSW_ST1_10K2S) >> SEG.CPSW_ST1_10K2S_OFFSET
        FIELD_2K37S = (CPSW_ST1 & SEG.CPSW_ST1_2K37S) >> SEG.CPSW_ST1_2K37S_OFFSET
        FIELD_499RS = (CPSW_ST1 & SEG.CPSW_ST1_499RS) >> SEG.CPSW_ST1_499RS_OFFSET
        FIELD_100RS = (CPSW_ST1 & SEG.CPSW_ST1_100RS) >> SEG.CPSW_ST1_100RS_OFFSET
        FIELD_24R9S = (CPSW_ST1 & SEG.CPSW_ST1_24R9S) >> SEG.CPSW_ST1_24R9S_OFFSET
        FIELD_953KF = (CPSW_ST1 & SEG.CPSW_ST1_953KF) >> SEG.CPSW_ST1_953KF_OFFSET
        FIELD_200KF = (CPSW_ST1 & SEG.CPSW_ST1_200KF) >> SEG.CPSW_ST1_200KF_OFFSET
        FIELD_47K5F = (CPSW_ST1 & SEG.CPSW_ST1_47K5F) >> SEG.CPSW_ST1_47K5F_OFFSET
        FIELD_10K2F = (CPSW_ST1 & SEG.CPSW_ST1_10K2F) >> SEG.CPSW_ST1_10K2F_OFFSET
        FIELD_2K37F = (CPSW_ST1 & SEG.CPSW_ST1_2K37F) >> SEG.CPSW_ST1_2K37F_OFFSET
        FIELD_499RF = (CPSW_ST1 & SEG.CPSW_ST1_499RF) >> SEG.CPSW_ST1_499RF_OFFSET
        FIELD_100RF = (CPSW_ST1 & SEG.CPSW_ST1_100RF) >> SEG.CPSW_ST1_100RF_OFFSET
        FIELD_24R9F = (CPSW_ST1 & SEG.CPSW_ST1_24R9F) >> SEG.CPSW_ST1_24R9F_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_953KS)[-1:],ltoa(FIELD_200KS)[-1:],ltoa(FIELD_47K5S)[-1:],ltoa(FIELD_10K2S)[-1:],ltoa(FIELD_2K37S)[-1:],ltoa(FIELD_499RS)[-1:],ltoa(FIELD_100RS)[-1:],ltoa(FIELD_24R9S)[-1:],ltoa(FIELD_953KF)[-1:],ltoa(FIELD_200KF)[-1:],ltoa(FIELD_47K5F)[-1:],ltoa(FIELD_10K2F)[-1:],ltoa(FIELD_2K37F)[-1:],ltoa(FIELD_499RF)[-1:],ltoa(FIELD_100RF)[-1:],ltoa(FIELD_24R9F)[-1:])]

################################################################################
#
class CPSW_ST2:

    @staticmethod
    def description():
        return ['%10s%10s%10s%10s%9s%9s%9s%9s%6s%6s%5s%5s%5s%5s%7s%5s' % ('CDAC4_CF4', 'CDAC3_CF3', 'CDAC2_CF2', 'CDAC1_CF1', 'CDAC4_HS', 'CDAC3_HS', 'CDAC2_HS', 'CDAC1_HS', 'CX_39', 'CX_38', 'K_F3', 'K_F2', 'K_F1', 'K_F0', 'R_2P5V', 'R_0V'),'%10s%10s%10s%10s%9s%9s%9s%9s%6s%6s%5s%5s%5s%5s%7s%5s' % ('---------', '---------', '---------', '---------', '--------', '--------', '--------', '--------', '-----', '-----', '----', '----', '----', '----', '------', '----')]

    @staticmethod
    def decode(CPSW_ST2):

        FIELD_CDAC4_CF4 = (CPSW_ST2 & SEG.CPSW_ST2_CDAC4_CF4) >> SEG.CPSW_ST2_CDAC4_CF4_OFFSET
        FIELD_CDAC3_CF3 = (CPSW_ST2 & SEG.CPSW_ST2_CDAC3_CF3) >> SEG.CPSW_ST2_CDAC3_CF3_OFFSET
        FIELD_CDAC2_CF2 = (CPSW_ST2 & SEG.CPSW_ST2_CDAC2_CF2) >> SEG.CPSW_ST2_CDAC2_CF2_OFFSET
        FIELD_CDAC1_CF1 = (CPSW_ST2 & SEG.CPSW_ST2_CDAC1_CF1) >> SEG.CPSW_ST2_CDAC1_CF1_OFFSET
        FIELD_CDAC4_HS = (CPSW_ST2 & SEG.CPSW_ST2_CDAC4_HS) >> SEG.CPSW_ST2_CDAC4_HS_OFFSET
        FIELD_CDAC3_HS = (CPSW_ST2 & SEG.CPSW_ST2_CDAC3_HS) >> SEG.CPSW_ST2_CDAC3_HS_OFFSET
        FIELD_CDAC2_HS = (CPSW_ST2 & SEG.CPSW_ST2_CDAC2_HS) >> SEG.CPSW_ST2_CDAC2_HS_OFFSET
        FIELD_CDAC1_HS = (CPSW_ST2 & SEG.CPSW_ST2_CDAC1_HS) >> SEG.CPSW_ST2_CDAC1_HS_OFFSET
        FIELD_CX_39 = (CPSW_ST2 & SEG.CPSW_ST2_CX_39) >> SEG.CPSW_ST2_CX_39_OFFSET
        FIELD_CX_38 = (CPSW_ST2 & SEG.CPSW_ST2_CX_38) >> SEG.CPSW_ST2_CX_38_OFFSET
        FIELD_K_F3 = (CPSW_ST2 & SEG.CPSW_ST2_K_F3) >> SEG.CPSW_ST2_K_F3_OFFSET
        FIELD_K_F2 = (CPSW_ST2 & SEG.CPSW_ST2_K_F2) >> SEG.CPSW_ST2_K_F2_OFFSET
        FIELD_K_F1 = (CPSW_ST2 & SEG.CPSW_ST2_K_F1) >> SEG.CPSW_ST2_K_F1_OFFSET
        FIELD_K_F0 = (CPSW_ST2 & SEG.CPSW_ST2_K_F0) >> SEG.CPSW_ST2_K_F0_OFFSET
        FIELD_R_2P5V = (CPSW_ST2 & SEG.CPSW_ST2_R_2P5V) >> SEG.CPSW_ST2_R_2P5V_OFFSET
        FIELD_R_0V = (CPSW_ST2 & SEG.CPSW_ST2_R_0V) >> SEG.CPSW_ST2_R_0V_OFFSET

        return ['%10s%10s%10s%10s%9s%9s%9s%9s%6s%6s%5s%5s%5s%5s%7s%5s' % (ltoa(FIELD_CDAC4_CF4)[-1:],ltoa(FIELD_CDAC3_CF3)[-1:],ltoa(FIELD_CDAC2_CF2)[-1:],ltoa(FIELD_CDAC1_CF1)[-1:],ltoa(FIELD_CDAC4_HS)[-1:],ltoa(FIELD_CDAC3_HS)[-1:],ltoa(FIELD_CDAC2_HS)[-1:],ltoa(FIELD_CDAC1_HS)[-1:],ltoa(FIELD_CX_39)[-1:],ltoa(FIELD_CX_38)[-1:],ltoa(FIELD_K_F3)[-1:],ltoa(FIELD_K_F2)[-1:],ltoa(FIELD_K_F1)[-1:],ltoa(FIELD_K_F0)[-1:],ltoa(FIELD_R_2P5V)[-1:],ltoa(FIELD_R_0V)[-1:])]

################################################################################
#
class CPSW_ST3:

    @staticmethod
    def description():
        return ['%7s%9s%8s%8s%6s%6s%6s%6s' % ('GND_LS', 'R_COM_LS', 'CDAC_HS', 'CDAC_HR', 'CX_51', 'CX_50', 'CX_49', 'CX_48'),'%7s%9s%8s%8s%6s%6s%6s%6s' % ('------', '--------', '-------', '-------', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(CPSW_ST3):

        FIELD_GND_LS = (CPSW_ST3 & SEG.CPSW_ST3_GND_LS) >> SEG.CPSW_ST3_GND_LS_OFFSET
        FIELD_R_COM_LS = (CPSW_ST3 & SEG.CPSW_ST3_R_COM_LS) >> SEG.CPSW_ST3_R_COM_LS_OFFSET
        FIELD_CDAC_HS = (CPSW_ST3 & SEG.CPSW_ST3_CDAC_HS) >> SEG.CPSW_ST3_CDAC_HS_OFFSET
        FIELD_CDAC_HR = (CPSW_ST3 & SEG.CPSW_ST3_CDAC_HR) >> SEG.CPSW_ST3_CDAC_HR_OFFSET
        FIELD_CX_51 = (CPSW_ST3 & SEG.CPSW_ST3_CX_51) >> SEG.CPSW_ST3_CX_51_OFFSET
        FIELD_CX_50 = (CPSW_ST3 & SEG.CPSW_ST3_CX_50) >> SEG.CPSW_ST3_CX_50_OFFSET
        FIELD_CX_49 = (CPSW_ST3 & SEG.CPSW_ST3_CX_49) >> SEG.CPSW_ST3_CX_49_OFFSET
        FIELD_CX_48 = (CPSW_ST3 & SEG.CPSW_ST3_CX_48) >> SEG.CPSW_ST3_CX_48_OFFSET

        return ['%7s%9s%8s%8s%6s%6s%6s%6s' % (ltoa(FIELD_GND_LS)[-1:],ltoa(FIELD_R_COM_LS)[-1:],ltoa(FIELD_CDAC_HS)[-1:],ltoa(FIELD_CDAC_HR)[-1:],ltoa(FIELD_CX_51)[-1:],ltoa(FIELD_CX_50)[-1:],ltoa(FIELD_CX_49)[-1:],ltoa(FIELD_CX_48)[-1:])]

################################################################################
#
class DAC0_LVL:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DAC0_LVL):

        FIELD_VAL = (DAC0_LVL & SEG.DAC0_LVL_VAL) >> SEG.DAC0_LVL_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class DAC0_READ:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(DAC0_READ):

        FIELD_VAL = (DAC0_READ & SEG.DAC0_READ_VAL) >> SEG.DAC0_READ_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class DAC0_STIME:

    @staticmethod
    def description():
        return ['%5s%5s' % ('BUSY', 'VAL'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(DAC0_STIME):

        FIELD_BUSY = (DAC0_STIME & SEG.DAC0_STIME_BUSY) >> SEG.DAC0_STIME_BUSY_OFFSET
        FIELD_VAL = (DAC0_STIME & SEG.DAC0_STIME_VAL) >> SEG.DAC0_STIME_VAL_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DCSYNC_CLK:

    @staticmethod
    def description():
        return ['%5s' % ('CNT',),'%5s' % ('----',)]

    @staticmethod
    def decode(DCSYNC_CLK):

        FIELD_CNT = (DCSYNC_CLK & CPIN.DCSYNC_CLK_CNT) >> CPIN.DCSYNC_CLK_CNT_OFFSET

        return ['%5s' % (ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class DCSYNC_CLK2:

    @staticmethod
    def description():
        return ['%5s%7s%4s%4s%4s%6s%5s' % ('MODE', 'SWMODE', 'SEL', 'EN', 'RST', 'PHASE', 'CNT'),'%5s%7s%4s%4s%4s%6s%5s' % ('----', '------', '---', '---', '---', '-----', '----')]

    @staticmethod
    def decode(DCSYNC_CLK2):

        FIELD_MODE = (DCSYNC_CLK2 & CPIN.DCSYNC_CLK2_MODE) >> CPIN.DCSYNC_CLK2_MODE_OFFSET
        FIELD_SWMODE = (DCSYNC_CLK2 & CPIN.DCSYNC_CLK2_SWMODE) >> CPIN.DCSYNC_CLK2_SWMODE_OFFSET
        FIELD_SEL = (DCSYNC_CLK2 & CPIN.DCSYNC_CLK2_SEL) >> CPIN.DCSYNC_CLK2_SEL_OFFSET
        FIELD_EN = (DCSYNC_CLK2 & CPIN.DCSYNC_CLK2_EN) >> CPIN.DCSYNC_CLK2_EN_OFFSET
        FIELD_RST = (DCSYNC_CLK2 & CPIN.DCSYNC_CLK2_RST) >> CPIN.DCSYNC_CLK2_RST_OFFSET
        FIELD_PHASE = (DCSYNC_CLK2 & CPIN.DCSYNC_CLK2_PHASE) >> CPIN.DCSYNC_CLK2_PHASE_OFFSET
        FIELD_CNT = (DCSYNC_CLK2 & CPIN.DCSYNC_CLK2_CNT) >> CPIN.DCSYNC_CLK2_CNT_OFFSET

        return ['%5s%7s%4s%4s%4s%6s%5s' % (ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SWMODE)[-1:],ltoa(FIELD_SEL)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PHASE)[-1:],ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class DDRDAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDRDAT):

        FIELD_VAL = (DDRDAT & SEG.DDRDAT_VAL) >> SEG.DDRDAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DDRDAT_P:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDRDAT_P):

        FIELD_ADR = (DDRDAT_P & SEG.DDRDAT_P_ADR) >> SEG.DDRDAT_P_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class EFAILRTD:

    @staticmethod
    def description():
        return ['%4s' % ('RTD',),'%4s' % ('---',)]

    @staticmethod
    def decode(EFAILRTD):

        FIELD_RTD = (EFAILRTD & CPIN.EFAILRTD_RTD) >> CPIN.EFAILRTD_RTD_OFFSET

        return ['%4s' % (ltoa(FIELD_RTD)[-1:])]

################################################################################
#
class EFAILXP:

    @staticmethod
    def description():
        return ['%10s%10s%10s%10s' % ('FAIL3_MSK', 'FAIL2_MSK', 'FAIL1_MSK', 'FAIL0_MSK'),'%10s%10s%10s%10s' % ('---------', '---------', '---------', '---------')]

    @staticmethod
    def decode(EFAILXP):

        FIELD_FAIL3_MSK = (EFAILXP & CPIN.EFAILXP_FAIL3_MSK) >> CPIN.EFAILXP_FAIL3_MSK_OFFSET
        FIELD_FAIL2_MSK = (EFAILXP & CPIN.EFAILXP_FAIL2_MSK) >> CPIN.EFAILXP_FAIL2_MSK_OFFSET
        FIELD_FAIL1_MSK = (EFAILXP & CPIN.EFAILXP_FAIL1_MSK) >> CPIN.EFAILXP_FAIL1_MSK_OFFSET
        FIELD_FAIL0_MSK = (EFAILXP & CPIN.EFAILXP_FAIL0_MSK) >> CPIN.EFAILXP_FAIL0_MSK_OFFSET

        return ['%10s%10s%10s%10s' % (ltoa(FIELD_FAIL3_MSK)[-1:],ltoa(FIELD_FAIL2_MSK)[-1:],ltoa(FIELD_FAIL1_MSK)[-1:],ltoa(FIELD_FAIL0_MSK)[-1:])]

################################################################################
#
class ELOGTRG:

    @staticmethod
    def description():
        return ['%5s%4s%8s%8s%4s%4s%6s%4s%4s%4s' % ('SHRD', 'TRG', 'TRGT_EN', 'TRGR_EN', 'NOP', 'CRC', 'CP_SZ', 'GBL', 'SEL', 'EN'),'%5s%4s%8s%8s%4s%4s%6s%4s%4s%4s' % ('----', '---', '-------', '-------', '---', '---', '-----', '---', '---', '---')]

    @staticmethod
    def decode(ELOGTRG):

        FIELD_SHRD = (ELOGTRG & CPIN.ELOGTRG_SHRD) >> CPIN.ELOGTRG_SHRD_OFFSET
        FIELD_TRG = (ELOGTRG & CPIN.ELOGTRG_TRG) >> CPIN.ELOGTRG_TRG_OFFSET
        FIELD_TRGT_EN = (ELOGTRG & CPIN.ELOGTRG_TRGT_EN) >> CPIN.ELOGTRG_TRGT_EN_OFFSET
        FIELD_TRGR_EN = (ELOGTRG & CPIN.ELOGTRG_TRGR_EN) >> CPIN.ELOGTRG_TRGR_EN_OFFSET
        FIELD_NOP = (ELOGTRG & CPIN.ELOGTRG_NOP) >> CPIN.ELOGTRG_NOP_OFFSET
        FIELD_CRC = (ELOGTRG & CPIN.ELOGTRG_CRC) >> CPIN.ELOGTRG_CRC_OFFSET
        FIELD_CP_SZ = (ELOGTRG & CPIN.ELOGTRG_CP_SZ) >> CPIN.ELOGTRG_CP_SZ_OFFSET
        FIELD_GBL = (ELOGTRG & CPIN.ELOGTRG_GBL) >> CPIN.ELOGTRG_GBL_OFFSET
        FIELD_SEL = (ELOGTRG & CPIN.ELOGTRG_SEL) >> CPIN.ELOGTRG_SEL_OFFSET
        FIELD_EN = (ELOGTRG & CPIN.ELOGTRG_EN) >> CPIN.ELOGTRG_EN_OFFSET

        return ['%5s%4s%8s%8s%4s%4s%6s%4s%4s%4s' % (ltoa(FIELD_SHRD)[-1:],ltoa(FIELD_TRG)[-1:],ltoa(FIELD_TRGT_EN)[-1:],ltoa(FIELD_TRGR_EN)[-1:],ltoa(FIELD_NOP)[-1:],ltoa(FIELD_CRC)[-1:],ltoa(FIELD_CP_SZ)[-3:],ltoa(FIELD_GBL)[-1:],ltoa(FIELD_SEL)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class ELTRG_HO:

    @staticmethod
    def description():
        return ['%5s%5s' % ('TCTR', 'TVAL'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(ELTRG_HO):

        FIELD_TCTR = (ELTRG_HO & CPIN.ELTRG_HO_TCTR) >> CPIN.ELTRG_HO_TCTR_OFFSET
        FIELD_TVAL = (ELTRG_HO & CPIN.ELTRG_HO_TVAL) >> CPIN.ELTRG_HO_TVAL_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_TCTR)[-4:],ltoa(FIELD_TVAL)[-4:])]

################################################################################
#
class EMSYNC_OP:

    @staticmethod
    def description():
        return ['%7s%5s%4s' % ('LMSYNC', 'LAST', 'DAT'),'%7s%5s%4s' % ('------', '----', '---')]

    @staticmethod
    def decode(EMSYNC_OP):

        FIELD_LMSYNC = (EMSYNC_OP & CPIN.EMSYNC_OP_LMSYNC) >> CPIN.EMSYNC_OP_LMSYNC_OFFSET
        FIELD_LAST = (EMSYNC_OP & CPIN.EMSYNC_OP_LAST) >> CPIN.EMSYNC_OP_LAST_OFFSET
        FIELD_DAT = (EMSYNC_OP & CPIN.EMSYNC_OP_DAT) >> CPIN.EMSYNC_OP_DAT_OFFSET

        return ['%7s%5s%4s' % (ltoa(FIELD_LMSYNC)[-1:],ltoa(FIELD_LAST)[-3:],ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class ERTC:

    @staticmethod
    def description():
        return ['%8s' % ('DAT',),'%8s' % ('-------',)]

    @staticmethod
    def decode(ERTC):

        FIELD_DAT = (ERTC & CPIN.ERTC_DAT) >> CPIN.ERTC_DAT_OFFSET

        return ['%8s' % (ltoa(FIELD_DAT)[-7:])]

################################################################################
#
class ERXLOG:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ERXLOG):

        FIELD_DAT = (ERXLOG & CPIN.ERXLOG_DAT) >> CPIN.ERXLOG_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ERXLOGFTR:

    @staticmethod
    def description():
        return ['%7s' % ('DAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(ERXLOGFTR):

        FIELD_DAT = (ERXLOGFTR & CPIN.ERXLOGFTR_DAT) >> CPIN.ERXLOGFTR_DAT_OFFSET

        return ['%7s' % (ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class ERXLOG_P:

    @staticmethod
    def description():
        return ['%5s%4s' % ('WADR', 'ADR'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(ERXLOG_P):

        FIELD_WADR = (ERXLOG_P & CPIN.ERXLOG_P_WADR) >> CPIN.ERXLOG_P_WADR_OFFSET
        FIELD_ADR = (ERXLOG_P & CPIN.ERXLOG_P_ADR) >> CPIN.ERXLOG_P_ADR_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_WADR)[-3:],ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class ERXLTMSK:

    @staticmethod
    def description():
        return ['%7s' % ('DAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(ERXLTMSK):

        FIELD_DAT = (ERXLTMSK & CPIN.ERXLTMSK_DAT) >> CPIN.ERXLTMSK_DAT_OFFSET

        return ['%7s' % (ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class ERXLTRG:

    @staticmethod
    def description():
        return ['%7s' % ('DAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(ERXLTRG):

        FIELD_DAT = (ERXLTRG & CPIN.ERXLTRG_DAT) >> CPIN.ERXLTRG_DAT_OFFSET

        return ['%7s' % (ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class ERX_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%5s%4s%6s%4s%9s%5s%7s%6s%6s%6s%6s%5s%5s%7s' % ('RXD', 'LP', 'RPHS', 'SM', 'PLLEN', 'EN', 'CHKR_SOE', 'CHKR', 'CHKERR', 'APEND', 'ABUSY', 'ADONE', 'AULCK', 'ALCK', 'AERR', 'LNKERR'),'%4s%4s%5s%4s%6s%4s%9s%5s%7s%6s%6s%6s%6s%5s%5s%7s' % ('---', '---', '----', '---', '-----', '---', '--------', '----', '------', '-----', '-----', '-----', '-----', '----', '----', '------')]

    @staticmethod
    def decode(ERX_CSR):

        FIELD_RXD = (ERX_CSR & CPIN.ERX_CSR_RXD) >> CPIN.ERX_CSR_RXD_OFFSET
        FIELD_LP = (ERX_CSR & CPIN.ERX_CSR_LP) >> CPIN.ERX_CSR_LP_OFFSET
        FIELD_RPHS = (ERX_CSR & CPIN.ERX_CSR_RPHS) >> CPIN.ERX_CSR_RPHS_OFFSET
        FIELD_SM = (ERX_CSR & CPIN.ERX_CSR_SM) >> CPIN.ERX_CSR_SM_OFFSET
        FIELD_PLLEN = (ERX_CSR & CPIN.ERX_CSR_PLLEN) >> CPIN.ERX_CSR_PLLEN_OFFSET
        FIELD_EN = (ERX_CSR & CPIN.ERX_CSR_EN) >> CPIN.ERX_CSR_EN_OFFSET
        FIELD_CHKR_SOE = (ERX_CSR & CPIN.ERX_CSR_CHKR_SOE) >> CPIN.ERX_CSR_CHKR_SOE_OFFSET
        FIELD_CHKR = (ERX_CSR & CPIN.ERX_CSR_CHKR) >> CPIN.ERX_CSR_CHKR_OFFSET
        FIELD_CHKERR = (ERX_CSR & CPIN.ERX_CSR_CHKERR) >> CPIN.ERX_CSR_CHKERR_OFFSET
        FIELD_APEND = (ERX_CSR & CPIN.ERX_CSR_APEND) >> CPIN.ERX_CSR_APEND_OFFSET
        FIELD_ABUSY = (ERX_CSR & CPIN.ERX_CSR_ABUSY) >> CPIN.ERX_CSR_ABUSY_OFFSET
        FIELD_ADONE = (ERX_CSR & CPIN.ERX_CSR_ADONE) >> CPIN.ERX_CSR_ADONE_OFFSET
        FIELD_AULCK = (ERX_CSR & CPIN.ERX_CSR_AULCK) >> CPIN.ERX_CSR_AULCK_OFFSET
        FIELD_ALCK = (ERX_CSR & CPIN.ERX_CSR_ALCK) >> CPIN.ERX_CSR_ALCK_OFFSET
        FIELD_AERR = (ERX_CSR & CPIN.ERX_CSR_AERR) >> CPIN.ERX_CSR_AERR_OFFSET
        FIELD_LNKERR = (ERX_CSR & CPIN.ERX_CSR_LNKERR) >> CPIN.ERX_CSR_LNKERR_OFFSET

        return ['%4s%4s%5s%4s%6s%4s%9s%5s%7s%6s%6s%6s%6s%5s%5s%7s' % (ltoa(FIELD_RXD)[-2:],ltoa(FIELD_LP)[-1:],ltoa(FIELD_RPHS)[-1:],ltoa(FIELD_SM)[-2:],ltoa(FIELD_PLLEN)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_CHKR_SOE)[-1:],ltoa(FIELD_CHKR)[-1:],ltoa(FIELD_CHKERR)[-1:],ltoa(FIELD_APEND)[-1:],ltoa(FIELD_ABUSY)[-1:],ltoa(FIELD_ADONE)[-1:],ltoa(FIELD_AULCK)[-1:],ltoa(FIELD_ALCK)[-1:],ltoa(FIELD_AERR)[-1:],ltoa(FIELD_LNKERR)[-1:])]

################################################################################
#
class ERX_ECTR:

    @staticmethod
    def description():
        return ['%4s%4s' % ('OVF', 'DAT'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(ERX_ECTR):

        FIELD_OVF = (ERX_ECTR & CPIN.ERX_ECTR_OVF) >> CPIN.ERX_ECTR_OVF_OFFSET
        FIELD_DAT = (ERX_ECTR & CPIN.ERX_ECTR_DAT) >> CPIN.ERX_ECTR_DAT_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_OVF)[-1:],ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class ERX_EDAT:

    @staticmethod
    def description():
        return ['%6s%4s' % ('EXP', 'ACT'),'%6s%4s' % ('-----', '---')]

    @staticmethod
    def decode(ERX_EDAT):

        FIELD_EXP = (ERX_EDAT & CPIN.ERX_EDAT_EXP) >> CPIN.ERX_EDAT_EXP_OFFSET
        FIELD_ACT = (ERX_EDAT & CPIN.ERX_EDAT_ACT) >> CPIN.ERX_EDAT_ACT_OFFSET

        return ['%6s%4s' % (ltoa(FIELD_EXP)[-5:],ltoa(FIELD_ACT)[-2:])]

################################################################################
#
class ERX_SOC:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(ERX_SOC):

        FIELD_DAT = (ERX_SOC & CPIN.ERX_SOC_DAT) >> CPIN.ERX_SOC_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class ETFRCERR:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ETFRCERR):

        FIELD_DAT = (ETFRCERR & CPIN.ETFRCERR_DAT) >> CPIN.ETFRCERR_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class ETFRCXOR:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ETFRCXOR):

        FIELD_DAT = (ETFRCXOR & CPIN.ETFRCXOR_DAT) >> CPIN.ETFRCXOR_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class ETPRBS:

    @staticmethod
    def description():
        return ['%6s' % ('PAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ETPRBS):

        FIELD_PAT = (ETPRBS & CPIN.ETPRBS_PAT) >> CPIN.ETPRBS_PAT_OFFSET

        return ['%6s' % (ltoa(FIELD_PAT)[-5:])]

################################################################################
#
class ETST_CSR:

    @staticmethod
    def description():
        return ['%8s%6s' % ('FRC_ERR', 'START'),'%8s%6s' % ('-------', '-----')]

    @staticmethod
    def decode(ETST_CSR):

        FIELD_FRC_ERR = (ETST_CSR & CPIN.ETST_CSR_FRC_ERR) >> CPIN.ETST_CSR_FRC_ERR_OFFSET
        FIELD_START = (ETST_CSR & CPIN.ETST_CSR_START) >> CPIN.ETST_CSR_START_OFFSET

        return ['%8s%6s' % (ltoa(FIELD_FRC_ERR)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class ETXLOG:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ETXLOG):

        FIELD_DAT = (ETXLOG & CPIN.ETXLOG_DAT) >> CPIN.ETXLOG_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ETXLOGFTR:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ETXLOGFTR):

        FIELD_DAT = (ETXLOGFTR & CPIN.ETXLOGFTR_DAT) >> CPIN.ETXLOGFTR_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class ETXLOG_P:

    @staticmethod
    def description():
        return ['%5s%4s' % ('WADR', 'ADR'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(ETXLOG_P):

        FIELD_WADR = (ETXLOG_P & CPIN.ETXLOG_P_WADR) >> CPIN.ETXLOG_P_WADR_OFFSET
        FIELD_ADR = (ETXLOG_P & CPIN.ETXLOG_P_ADR) >> CPIN.ETXLOG_P_ADR_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_WADR)[-3:],ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class ETXLTMSK:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ETXLTMSK):

        FIELD_DAT = (ETXLTMSK & CPIN.ETXLTMSK_DAT) >> CPIN.ETXLTMSK_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class ETXLTRG:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ETXLTRG):

        FIELD_DAT = (ETXLTRG & CPIN.ETXLTRG_DAT) >> CPIN.ETXLTRG_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class ETX_CSR:

    @staticmethod
    def description():
        return ['%5s%6s%4s%6s%4s' % ('FDAT', 'FLDBG', 'TXI', 'PLLCK', 'SRC'),'%5s%6s%4s%6s%4s' % ('----', '-----', '---', '-----', '---')]

    @staticmethod
    def decode(ETX_CSR):

        FIELD_FDAT = (ETX_CSR & CPIN.ETX_CSR_FDAT) >> CPIN.ETX_CSR_FDAT_OFFSET
        FIELD_FLDBG = (ETX_CSR & CPIN.ETX_CSR_FLDBG) >> CPIN.ETX_CSR_FLDBG_OFFSET
        FIELD_TXI = (ETX_CSR & CPIN.ETX_CSR_TXI) >> CPIN.ETX_CSR_TXI_OFFSET
        FIELD_PLLCK = (ETX_CSR & CPIN.ETX_CSR_PLLCK) >> CPIN.ETX_CSR_PLLCK_OFFSET
        FIELD_SRC = (ETX_CSR & CPIN.ETX_CSR_SRC) >> CPIN.ETX_CSR_SRC_OFFSET

        return ['%5s%6s%4s%6s%4s' % (ltoa(FIELD_FDAT)[-2:],ltoa(FIELD_FLDBG)[-1:],ltoa(FIELD_TXI)[-1:],ltoa(FIELD_PLLCK)[-1:],ltoa(FIELD_SRC)[-1:])]

################################################################################
#
class EV1DBG:

    @staticmethod
    def description():
        return ['%8s%4s%5s%5s%4s%4s%4s' % ('ALGN_EN', 'FRC', 'XDAT', 'FAIL', 'OPC', 'OPR', 'EV'),'%8s%4s%5s%5s%4s%4s%4s' % ('-------', '---', '----', '----', '---', '---', '---')]

    @staticmethod
    def decode(EV1DBG):

        FIELD_ALGN_EN = (EV1DBG & CPIN.EV1DBG_ALGN_EN) >> CPIN.EV1DBG_ALGN_EN_OFFSET
        FIELD_FRC = (EV1DBG & CPIN.EV1DBG_FRC) >> CPIN.EV1DBG_FRC_OFFSET
        FIELD_XDAT = (EV1DBG & CPIN.EV1DBG_XDAT) >> CPIN.EV1DBG_XDAT_OFFSET
        FIELD_FAIL = (EV1DBG & CPIN.EV1DBG_FAIL) >> CPIN.EV1DBG_FAIL_OFFSET
        FIELD_OPC = (EV1DBG & CPIN.EV1DBG_OPC) >> CPIN.EV1DBG_OPC_OFFSET
        FIELD_OPR = (EV1DBG & CPIN.EV1DBG_OPR) >> CPIN.EV1DBG_OPR_OFFSET
        FIELD_EV = (EV1DBG & CPIN.EV1DBG_EV) >> CPIN.EV1DBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EV1FRMCTR:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(EV1FRMCTR):

        FIELD_DAT = (EV1FRMCTR & CPIN.EV1FRMCTR_DAT) >> CPIN.EV1FRMCTR_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class EV2DBG:

    @staticmethod
    def description():
        return ['%8s%4s%5s%5s%4s%4s%4s' % ('ALGN_EN', 'FRC', 'XDAT', 'FAIL', 'OPC', 'OPR', 'EV'),'%8s%4s%5s%5s%4s%4s%4s' % ('-------', '---', '----', '----', '---', '---', '---')]

    @staticmethod
    def decode(EV2DBG):

        FIELD_ALGN_EN = (EV2DBG & CPIN.EV2DBG_ALGN_EN) >> CPIN.EV2DBG_ALGN_EN_OFFSET
        FIELD_FRC = (EV2DBG & CPIN.EV2DBG_FRC) >> CPIN.EV2DBG_FRC_OFFSET
        FIELD_XDAT = (EV2DBG & CPIN.EV2DBG_XDAT) >> CPIN.EV2DBG_XDAT_OFFSET
        FIELD_FAIL = (EV2DBG & CPIN.EV2DBG_FAIL) >> CPIN.EV2DBG_FAIL_OFFSET
        FIELD_OPC = (EV2DBG & CPIN.EV2DBG_OPC) >> CPIN.EV2DBG_OPC_OFFSET
        FIELD_OPR = (EV2DBG & CPIN.EV2DBG_OPR) >> CPIN.EV2DBG_OPR_OFFSET
        FIELD_EV = (EV2DBG & CPIN.EV2DBG_EV) >> CPIN.EV2DBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EV2FRMCTR:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(EV2FRMCTR):

        FIELD_DAT = (EV2FRMCTR & CPIN.EV2FRMCTR_DAT) >> CPIN.EV2FRMCTR_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class EV3DBG:

    @staticmethod
    def description():
        return ['%8s%4s%5s%5s%4s%4s%4s' % ('ALGN_EN', 'FRC', 'XDAT', 'FAIL', 'OPC', 'OPR', 'EV'),'%8s%4s%5s%5s%4s%4s%4s' % ('-------', '---', '----', '----', '---', '---', '---')]

    @staticmethod
    def decode(EV3DBG):

        FIELD_ALGN_EN = (EV3DBG & CPIN.EV3DBG_ALGN_EN) >> CPIN.EV3DBG_ALGN_EN_OFFSET
        FIELD_FRC = (EV3DBG & CPIN.EV3DBG_FRC) >> CPIN.EV3DBG_FRC_OFFSET
        FIELD_XDAT = (EV3DBG & CPIN.EV3DBG_XDAT) >> CPIN.EV3DBG_XDAT_OFFSET
        FIELD_FAIL = (EV3DBG & CPIN.EV3DBG_FAIL) >> CPIN.EV3DBG_FAIL_OFFSET
        FIELD_OPC = (EV3DBG & CPIN.EV3DBG_OPC) >> CPIN.EV3DBG_OPC_OFFSET
        FIELD_OPR = (EV3DBG & CPIN.EV3DBG_OPR) >> CPIN.EV3DBG_OPR_OFFSET
        FIELD_EV = (EV3DBG & CPIN.EV3DBG_EV) >> CPIN.EV3DBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EV3FRMCTR:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(EV3FRMCTR):

        FIELD_DAT = (EV3FRMCTR & CPIN.EV3FRMCTR_DAT) >> CPIN.EV3FRMCTR_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class EV4DBG:

    @staticmethod
    def description():
        return ['%8s%4s%5s%5s%4s%4s%4s' % ('ALGN_EN', 'FRC', 'XDAT', 'FAIL', 'OPC', 'OPR', 'EV'),'%8s%4s%5s%5s%4s%4s%4s' % ('-------', '---', '----', '----', '---', '---', '---')]

    @staticmethod
    def decode(EV4DBG):

        FIELD_ALGN_EN = (EV4DBG & CPIN.EV4DBG_ALGN_EN) >> CPIN.EV4DBG_ALGN_EN_OFFSET
        FIELD_FRC = (EV4DBG & CPIN.EV4DBG_FRC) >> CPIN.EV4DBG_FRC_OFFSET
        FIELD_XDAT = (EV4DBG & CPIN.EV4DBG_XDAT) >> CPIN.EV4DBG_XDAT_OFFSET
        FIELD_FAIL = (EV4DBG & CPIN.EV4DBG_FAIL) >> CPIN.EV4DBG_FAIL_OFFSET
        FIELD_OPC = (EV4DBG & CPIN.EV4DBG_OPC) >> CPIN.EV4DBG_OPC_OFFSET
        FIELD_OPR = (EV4DBG & CPIN.EV4DBG_OPR) >> CPIN.EV4DBG_OPR_OFFSET
        FIELD_EV = (EV4DBG & CPIN.EV4DBG_EV) >> CPIN.EV4DBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EV4FRMCTR:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(EV4FRMCTR):

        FIELD_DAT = (EV4FRMCTR & CPIN.EV4FRMCTR_DAT) >> CPIN.EV4FRMCTR_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class EVDONE_DBG:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%4s%4s%4s%4s' % ('ISD4', 'ISD3', 'ISD2', 'ISD1', 'ID4', 'ID3', 'ID2', 'ID1'),'%5s%5s%5s%5s%4s%4s%4s%4s' % ('----', '----', '----', '----', '---', '---', '---', '---')]

    @staticmethod
    def decode(EVDONE_DBG):

        FIELD_ISD4 = (EVDONE_DBG & CPIN.EVDONE_DBG_ISD4) >> CPIN.EVDONE_DBG_ISD4_OFFSET
        FIELD_ISD3 = (EVDONE_DBG & CPIN.EVDONE_DBG_ISD3) >> CPIN.EVDONE_DBG_ISD3_OFFSET
        FIELD_ISD2 = (EVDONE_DBG & CPIN.EVDONE_DBG_ISD2) >> CPIN.EVDONE_DBG_ISD2_OFFSET
        FIELD_ISD1 = (EVDONE_DBG & CPIN.EVDONE_DBG_ISD1) >> CPIN.EVDONE_DBG_ISD1_OFFSET
        FIELD_ID4 = (EVDONE_DBG & CPIN.EVDONE_DBG_ID4) >> CPIN.EVDONE_DBG_ID4_OFFSET
        FIELD_ID3 = (EVDONE_DBG & CPIN.EVDONE_DBG_ID3) >> CPIN.EVDONE_DBG_ID3_OFFSET
        FIELD_ID2 = (EVDONE_DBG & CPIN.EVDONE_DBG_ID2) >> CPIN.EVDONE_DBG_ID2_OFFSET
        FIELD_ID1 = (EVDONE_DBG & CPIN.EVDONE_DBG_ID1) >> CPIN.EVDONE_DBG_ID1_OFFSET

        return ['%5s%5s%5s%5s%4s%4s%4s%4s' % (ltoa(FIELD_ISD4)[-1:],ltoa(FIELD_ISD3)[-1:],ltoa(FIELD_ISD2)[-1:],ltoa(FIELD_ISD1)[-1:],ltoa(FIELD_ID4)[-1:],ltoa(FIELD_ID3)[-1:],ltoa(FIELD_ID2)[-1:],ltoa(FIELD_ID1)[-1:])]

################################################################################
#
class EVFRM_DBG:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%4s%4s%4s%4s' % ('ISF4', 'ISF3', 'ISF2', 'ISF1', 'ID4', 'ID3', 'ID2', 'ID1'),'%5s%5s%5s%5s%4s%4s%4s%4s' % ('----', '----', '----', '----', '---', '---', '---', '---')]

    @staticmethod
    def decode(EVFRM_DBG):

        FIELD_ISF4 = (EVFRM_DBG & CPIN.EVFRM_DBG_ISF4) >> CPIN.EVFRM_DBG_ISF4_OFFSET
        FIELD_ISF3 = (EVFRM_DBG & CPIN.EVFRM_DBG_ISF3) >> CPIN.EVFRM_DBG_ISF3_OFFSET
        FIELD_ISF2 = (EVFRM_DBG & CPIN.EVFRM_DBG_ISF2) >> CPIN.EVFRM_DBG_ISF2_OFFSET
        FIELD_ISF1 = (EVFRM_DBG & CPIN.EVFRM_DBG_ISF1) >> CPIN.EVFRM_DBG_ISF1_OFFSET
        FIELD_ID4 = (EVFRM_DBG & CPIN.EVFRM_DBG_ID4) >> CPIN.EVFRM_DBG_ID4_OFFSET
        FIELD_ID3 = (EVFRM_DBG & CPIN.EVFRM_DBG_ID3) >> CPIN.EVFRM_DBG_ID3_OFFSET
        FIELD_ID2 = (EVFRM_DBG & CPIN.EVFRM_DBG_ID2) >> CPIN.EVFRM_DBG_ID2_OFFSET
        FIELD_ID1 = (EVFRM_DBG & CPIN.EVFRM_DBG_ID1) >> CPIN.EVFRM_DBG_ID1_OFFSET

        return ['%5s%5s%5s%5s%4s%4s%4s%4s' % (ltoa(FIELD_ISF4)[-1:],ltoa(FIELD_ISF3)[-1:],ltoa(FIELD_ISF2)[-1:],ltoa(FIELD_ISF1)[-1:],ltoa(FIELD_ID4)[-1:],ltoa(FIELD_ID3)[-1:],ltoa(FIELD_ID2)[-1:],ltoa(FIELD_ID1)[-1:])]

################################################################################
#
class FPGA_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(FPGA_REV):

        FIELD_MAJOR = (FPGA_REV & CPIN.FPGA_REV_MAJOR) >> CPIN.FPGA_REV_MAJOR_OFFSET
        FIELD_MINOR = (FPGA_REV & CPIN.FPGA_REV_MINOR) >> CPIN.FPGA_REV_MINOR_OFFSET
        FIELD_REV = (FPGA_REV & CPIN.FPGA_REV_REV) >> CPIN.FPGA_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class GLBPWRSEG1:

    @staticmethod
    def description():
        return ['%5s%12s%14s' % ('K_OS', 'MODE_CHANGE', '25V_RANGE_ENA'),'%5s%12s%14s' % ('----', '-----------', '-------------')]

    @staticmethod
    def decode(GLBPWRSEG1):

        FIELD_K_OS = (GLBPWRSEG1 & SEG.GLBPWRSEG1_K_OS) >> SEG.GLBPWRSEG1_K_OS_OFFSET
        FIELD_MODE_CHANGE = (GLBPWRSEG1 & SEG.GLBPWRSEG1_MODE_CHANGE) >> SEG.GLBPWRSEG1_MODE_CHANGE_OFFSET
        FIELD_25V_RANGE_ENA = (GLBPWRSEG1 & SEG.GLBPWRSEG1_25V_RANGE_ENA) >> SEG.GLBPWRSEG1_25V_RANGE_ENA_OFFSET

        return ['%5s%12s%14s' % (ltoa(FIELD_K_OS)[-1:],ltoa(FIELD_MODE_CHANGE)[-1:],ltoa(FIELD_25V_RANGE_ENA)[-1:])]

################################################################################
#
class ILA_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%5s%5s%5s%4s' % ('MXB', 'MXP', 'LEN', 'DONE', 'TRGD', 'ARM'),'%4s%4s%5s%5s%5s%4s' % ('---', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(ILA_CSR):

        FIELD_MXB = (ILA_CSR & SEG.ILA_CSR_MXB) >> SEG.ILA_CSR_MXB_OFFSET
        FIELD_MXP = (ILA_CSR & SEG.ILA_CSR_MXP) >> SEG.ILA_CSR_MXP_OFFSET
        FIELD_LEN = (ILA_CSR & SEG.ILA_CSR_LEN) >> SEG.ILA_CSR_LEN_OFFSET
        FIELD_DONE = (ILA_CSR & SEG.ILA_CSR_DONE) >> SEG.ILA_CSR_DONE_OFFSET
        FIELD_TRGD = (ILA_CSR & SEG.ILA_CSR_TRGD) >> SEG.ILA_CSR_TRGD_OFFSET
        FIELD_ARM = (ILA_CSR & SEG.ILA_CSR_ARM) >> SEG.ILA_CSR_ARM_OFFSET

        return ['%4s%4s%5s%5s%5s%4s' % (ltoa(FIELD_MXB)[-2:],ltoa(FIELD_MXP)[-1:],ltoa(FIELD_LEN)[-4:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_TRGD)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class ILA_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_DAT):

        FIELD_DAT = (ILA_DAT & SEG.ILA_DAT_DAT) >> SEG.ILA_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_DAT_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('BLOCK', 'PTR'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(ILA_DAT_P):

        FIELD_BLOCK = (ILA_DAT_P & SEG.ILA_DAT_P_BLOCK) >> SEG.ILA_DAT_P_BLOCK_OFFSET
        FIELD_PTR = (ILA_DAT_P & SEG.ILA_DAT_P_PTR) >> SEG.ILA_DAT_P_PTR_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_BLOCK)[-2:],ltoa(FIELD_PTR)[-4:])]

################################################################################
#
class ILA_TRG_HO:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MATCHNUM', 'DAT'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(ILA_TRG_HO):

        FIELD_MATCHNUM = (ILA_TRG_HO & SEG.ILA_TRG_HO_MATCHNUM) >> SEG.ILA_TRG_HO_MATCHNUM_OFFSET
        FIELD_DAT = (ILA_TRG_HO & SEG.ILA_TRG_HO_DAT) >> SEG.ILA_TRG_HO_DAT_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MATCHNUM)[-4:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ILA_TRG_LOC:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(ILA_TRG_LOC):

        FIELD_ADR = (ILA_TRG_LOC & SEG.ILA_TRG_LOC_ADR) >> SEG.ILA_TRG_LOC_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class ILA_TRG_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_MSK):

        FIELD_DAT = (ILA_TRG_MSK & SEG.ILA_TRG_MSK_DAT) >> SEG.ILA_TRG_MSK_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_TRG_VAL:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_VAL):

        FIELD_DAT = (ILA_TRG_VAL & SEG.ILA_TRG_VAL_DAT) >> SEG.ILA_TRG_VAL_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class IPP_LOG_CMP0:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_CMP0):

        FIELD_CMP = (IPP_LOG_CMP0 & CPIN.IPP_LOG_CMP0_CMP) >> CPIN.IPP_LOG_CMP0_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class IPP_LOG_CMP1:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_CMP1):

        FIELD_CMP = (IPP_LOG_CMP1 & CPIN.IPP_LOG_CMP1_CMP) >> CPIN.IPP_LOG_CMP1_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class IPP_LOG_CMP2:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_CMP2):

        FIELD_CMP = (IPP_LOG_CMP2 & CPIN.IPP_LOG_CMP2_CMP) >> CPIN.IPP_LOG_CMP2_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class IPP_LOG_CMP3:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_CMP3):

        FIELD_CMP = (IPP_LOG_CMP3 & CPIN.IPP_LOG_CMP3_CMP) >> CPIN.IPP_LOG_CMP3_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class IPP_LOG_CSR:

    @staticmethod
    def description():
        return ['%10s%8s%10s%8s%5s%4s%4s%4s' % ('BAR_MSK34', 'BAR_MSK', 'BAR_CMP34', 'BAR_CMP', 'SIZE', 'GBL', 'SEL', 'EN'),'%10s%8s%10s%8s%5s%4s%4s%4s' % ('---------', '-------', '---------', '-------', '----', '---', '---', '---')]

    @staticmethod
    def decode(IPP_LOG_CSR):

        FIELD_BAR_MSK34 = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_BAR_MSK34) >> CPIN.IPP_LOG_CSR_BAR_MSK34_OFFSET
        FIELD_BAR_MSK = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_BAR_MSK) >> CPIN.IPP_LOG_CSR_BAR_MSK_OFFSET
        FIELD_BAR_CMP34 = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_BAR_CMP34) >> CPIN.IPP_LOG_CSR_BAR_CMP34_OFFSET
        FIELD_BAR_CMP = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_BAR_CMP) >> CPIN.IPP_LOG_CSR_BAR_CMP_OFFSET
        FIELD_SIZE = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_SIZE) >> CPIN.IPP_LOG_CSR_SIZE_OFFSET
        FIELD_GBL = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_GBL) >> CPIN.IPP_LOG_CSR_GBL_OFFSET
        FIELD_SEL = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_SEL) >> CPIN.IPP_LOG_CSR_SEL_OFFSET
        FIELD_EN = (IPP_LOG_CSR & CPIN.IPP_LOG_CSR_EN) >> CPIN.IPP_LOG_CSR_EN_OFFSET

        return ['%10s%8s%10s%8s%5s%4s%4s%4s' % (ltoa(FIELD_BAR_MSK34)[-1:],ltoa(FIELD_BAR_MSK)[-1:],ltoa(FIELD_BAR_CMP34)[-1:],ltoa(FIELD_BAR_CMP)[-1:],ltoa(FIELD_SIZE)[-2:],ltoa(FIELD_GBL)[-1:],ltoa(FIELD_SEL)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class IPP_LOG_FILT:

    @staticmethod
    def description():
        return ['%6s%4s%8s%7s%8s%8s%8s%8s%4s' % ('BAR34', 'BAR', 'CPLD_EN', 'CPL_EN', 'MW64_EN', 'MW32_EN', 'MR64_EN', 'MR32_EN', 'EN'),'%6s%4s%8s%7s%8s%8s%8s%8s%4s' % ('-----', '---', '-------', '------', '-------', '-------', '-------', '-------', '---')]

    @staticmethod
    def decode(IPP_LOG_FILT):

        FIELD_BAR34 = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_BAR34) >> CPIN.IPP_LOG_FILT_BAR34_OFFSET
        FIELD_BAR = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_BAR) >> CPIN.IPP_LOG_FILT_BAR_OFFSET
        FIELD_CPLD_EN = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_CPLD_EN) >> CPIN.IPP_LOG_FILT_CPLD_EN_OFFSET
        FIELD_CPL_EN = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_CPL_EN) >> CPIN.IPP_LOG_FILT_CPL_EN_OFFSET
        FIELD_MW64_EN = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_MW64_EN) >> CPIN.IPP_LOG_FILT_MW64_EN_OFFSET
        FIELD_MW32_EN = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_MW32_EN) >> CPIN.IPP_LOG_FILT_MW32_EN_OFFSET
        FIELD_MR64_EN = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_MR64_EN) >> CPIN.IPP_LOG_FILT_MR64_EN_OFFSET
        FIELD_MR32_EN = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_MR32_EN) >> CPIN.IPP_LOG_FILT_MR32_EN_OFFSET
        FIELD_EN = (IPP_LOG_FILT & CPIN.IPP_LOG_FILT_EN) >> CPIN.IPP_LOG_FILT_EN_OFFSET

        return ['%6s%4s%8s%7s%8s%8s%8s%8s%4s' % (ltoa(FIELD_BAR34)[-1:],ltoa(FIELD_BAR)[-1:],ltoa(FIELD_CPLD_EN)[-1:],ltoa(FIELD_CPL_EN)[-1:],ltoa(FIELD_MW64_EN)[-1:],ltoa(FIELD_MW32_EN)[-1:],ltoa(FIELD_MR64_EN)[-1:],ltoa(FIELD_MR32_EN)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class IPP_LOG_MSK0:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_MSK0):

        FIELD_MSK = (IPP_LOG_MSK0 & CPIN.IPP_LOG_MSK0_MSK) >> CPIN.IPP_LOG_MSK0_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class IPP_LOG_MSK1:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_MSK1):

        FIELD_MSK = (IPP_LOG_MSK1 & CPIN.IPP_LOG_MSK1_MSK) >> CPIN.IPP_LOG_MSK1_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class IPP_LOG_MSK2:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_MSK2):

        FIELD_MSK = (IPP_LOG_MSK2 & CPIN.IPP_LOG_MSK2_MSK) >> CPIN.IPP_LOG_MSK2_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class IPP_LOG_MSK3:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_MSK3):

        FIELD_MSK = (IPP_LOG_MSK3 & CPIN.IPP_LOG_MSK3_MSK) >> CPIN.IPP_LOG_MSK3_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class IPP_LOG_PTR:

    @staticmethod
    def description():
        return ['%5s%5s' % ('WADR', 'RADR'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(IPP_LOG_PTR):

        FIELD_WADR = (IPP_LOG_PTR & CPIN.IPP_LOG_PTR_WADR) >> CPIN.IPP_LOG_PTR_WADR_OFFSET
        FIELD_RADR = (IPP_LOG_PTR & CPIN.IPP_LOG_PTR_RADR) >> CPIN.IPP_LOG_PTR_RADR_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_WADR)[-3:],ltoa(FIELD_RADR)[-3:])]

################################################################################
#
class IPP_LOG_RDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IPP_LOG_RDAT):

        FIELD_DATA = (IPP_LOG_RDAT & CPIN.IPP_LOG_RDAT_DATA) >> CPIN.IPP_LOG_RDAT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class IPP_PKT_ERR:

    @staticmethod
    def description():
        return ['%5s%5s%5s%4s%4s%5s' % ('BYTE', 'TYPE', 'POIS', 'LEN', 'FRM', 'PCIE'),'%5s%5s%5s%4s%4s%5s' % ('----', '----', '----', '---', '---', '----')]

    @staticmethod
    def decode(IPP_PKT_ERR):

        FIELD_BYTE = (IPP_PKT_ERR & CPIN.IPP_PKT_ERR_BYTE) >> CPIN.IPP_PKT_ERR_BYTE_OFFSET
        FIELD_TYPE = (IPP_PKT_ERR & CPIN.IPP_PKT_ERR_TYPE) >> CPIN.IPP_PKT_ERR_TYPE_OFFSET
        FIELD_POIS = (IPP_PKT_ERR & CPIN.IPP_PKT_ERR_POIS) >> CPIN.IPP_PKT_ERR_POIS_OFFSET
        FIELD_LEN = (IPP_PKT_ERR & CPIN.IPP_PKT_ERR_LEN) >> CPIN.IPP_PKT_ERR_LEN_OFFSET
        FIELD_FRM = (IPP_PKT_ERR & CPIN.IPP_PKT_ERR_FRM) >> CPIN.IPP_PKT_ERR_FRM_OFFSET
        FIELD_PCIE = (IPP_PKT_ERR & CPIN.IPP_PKT_ERR_PCIE) >> CPIN.IPP_PKT_ERR_PCIE_OFFSET

        return ['%5s%5s%5s%4s%4s%5s' % (ltoa(FIELD_BYTE)[-1:],ltoa(FIELD_TYPE)[-1:],ltoa(FIELD_POIS)[-1:],ltoa(FIELD_LEN)[-1:],ltoa(FIELD_FRM)[-1:],ltoa(FIELD_PCIE)[-1:])]

################################################################################
#
class ITR_CTL:

    @staticmethod
    def description():
        return ['%8s%11s%10s%7s%8s%9s%9s' % ('MSI_INC', 'INTRPT_MSI', 'INTRPT_EN', 'MIR_EN', 'CLR_ERR', 'HOLD_OFF', 'WD_TIMER'),'%8s%11s%10s%7s%8s%9s%9s' % ('-------', '----------', '---------', '------', '-------', '--------', '--------')]

    @staticmethod
    def decode(ITR_CTL):

        FIELD_MSI_INC = (ITR_CTL & CPIN.ITR_CTL_MSI_INC) >> CPIN.ITR_CTL_MSI_INC_OFFSET
        FIELD_INTRPT_MSI = (ITR_CTL & CPIN.ITR_CTL_INTRPT_MSI) >> CPIN.ITR_CTL_INTRPT_MSI_OFFSET
        FIELD_INTRPT_EN = (ITR_CTL & CPIN.ITR_CTL_INTRPT_EN) >> CPIN.ITR_CTL_INTRPT_EN_OFFSET
        FIELD_MIR_EN = (ITR_CTL & CPIN.ITR_CTL_MIR_EN) >> CPIN.ITR_CTL_MIR_EN_OFFSET
        FIELD_CLR_ERR = (ITR_CTL & CPIN.ITR_CTL_CLR_ERR) >> CPIN.ITR_CTL_CLR_ERR_OFFSET
        FIELD_HOLD_OFF = (ITR_CTL & CPIN.ITR_CTL_HOLD_OFF) >> CPIN.ITR_CTL_HOLD_OFF_OFFSET
        FIELD_WD_TIMER = (ITR_CTL & CPIN.ITR_CTL_WD_TIMER) >> CPIN.ITR_CTL_WD_TIMER_OFFSET

        return ['%8s%11s%10s%7s%8s%9s%9s' % (ltoa(FIELD_MSI_INC)[-1:],ltoa(FIELD_INTRPT_MSI)[-1:],ltoa(FIELD_INTRPT_EN)[-1:],ltoa(FIELD_MIR_EN)[-1:],ltoa(FIELD_CLR_ERR)[-1:],ltoa(FIELD_HOLD_OFF)[-1:],ltoa(FIELD_WD_TIMER)[-1:])]

################################################################################
#
class MEASURE_CNT:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(MEASURE_CNT):

        FIELD_VAL = (MEASURE_CNT & SEG.MEASURE_CNT_VAL) >> SEG.MEASURE_CNT_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class MEASURE_CSR:

    @staticmethod
    def description():
        return ['%12s%12s%10s%12s%7s%8s%8s%10s%11s%9s%8s%5s%8s%4s%5s' % ('ADC_CH_MODE', 'ADC_PD_BUSY', 'HWTRIG_EN', 'ADC_FRC_CNV', 'ADC_PD', 'CNV_ERR', 'SS_PEND', 'ADC_RESET', 'CONVERT_EN', 'TRIG_ERR', 'TRIG_ST', 'STOP', 'TRIGGER', 'ARM', 'BUSY'),'%12s%12s%10s%12s%7s%8s%8s%10s%11s%9s%8s%5s%8s%4s%5s' % ('-----------', '-----------', '---------', '-----------', '------', '-------', '-------', '---------', '----------', '--------', '-------', '----', '-------', '---', '----')]

    @staticmethod
    def decode(MEASURE_CSR):

        FIELD_ADC_CH_MODE = (MEASURE_CSR & SEG.MEASURE_CSR_ADC_CH_MODE) >> SEG.MEASURE_CSR_ADC_CH_MODE_OFFSET
        FIELD_ADC_PD_BUSY = (MEASURE_CSR & SEG.MEASURE_CSR_ADC_PD_BUSY) >> SEG.MEASURE_CSR_ADC_PD_BUSY_OFFSET
        FIELD_HWTRIG_EN = (MEASURE_CSR & SEG.MEASURE_CSR_HWTRIG_EN) >> SEG.MEASURE_CSR_HWTRIG_EN_OFFSET
        FIELD_ADC_FRC_CNV = (MEASURE_CSR & SEG.MEASURE_CSR_ADC_FRC_CNV) >> SEG.MEASURE_CSR_ADC_FRC_CNV_OFFSET
        FIELD_ADC_PD = (MEASURE_CSR & SEG.MEASURE_CSR_ADC_PD) >> SEG.MEASURE_CSR_ADC_PD_OFFSET
        FIELD_CNV_ERR = (MEASURE_CSR & SEG.MEASURE_CSR_CNV_ERR) >> SEG.MEASURE_CSR_CNV_ERR_OFFSET
        FIELD_SS_PEND = (MEASURE_CSR & SEG.MEASURE_CSR_SS_PEND) >> SEG.MEASURE_CSR_SS_PEND_OFFSET
        FIELD_ADC_RESET = (MEASURE_CSR & SEG.MEASURE_CSR_ADC_RESET) >> SEG.MEASURE_CSR_ADC_RESET_OFFSET
        FIELD_CONVERT_EN = (MEASURE_CSR & SEG.MEASURE_CSR_CONVERT_EN) >> SEG.MEASURE_CSR_CONVERT_EN_OFFSET
        FIELD_TRIG_ERR = (MEASURE_CSR & SEG.MEASURE_CSR_TRIG_ERR) >> SEG.MEASURE_CSR_TRIG_ERR_OFFSET
        FIELD_TRIG_ST = (MEASURE_CSR & SEG.MEASURE_CSR_TRIG_ST) >> SEG.MEASURE_CSR_TRIG_ST_OFFSET
        FIELD_STOP = (MEASURE_CSR & SEG.MEASURE_CSR_STOP) >> SEG.MEASURE_CSR_STOP_OFFSET
        FIELD_TRIGGER = (MEASURE_CSR & SEG.MEASURE_CSR_TRIGGER) >> SEG.MEASURE_CSR_TRIGGER_OFFSET
        FIELD_ARM = (MEASURE_CSR & SEG.MEASURE_CSR_ARM) >> SEG.MEASURE_CSR_ARM_OFFSET
        FIELD_BUSY = (MEASURE_CSR & SEG.MEASURE_CSR_BUSY) >> SEG.MEASURE_CSR_BUSY_OFFSET

        return ['%12s%12s%10s%12s%7s%8s%8s%10s%11s%9s%8s%5s%8s%4s%5s' % (ltoa(FIELD_ADC_CH_MODE)[-1:],ltoa(FIELD_ADC_PD_BUSY)[-1:],ltoa(FIELD_HWTRIG_EN)[-1:],ltoa(FIELD_ADC_FRC_CNV)[-1:],ltoa(FIELD_ADC_PD)[-1:],ltoa(FIELD_CNV_ERR)[-1:],ltoa(FIELD_SS_PEND)[-1:],ltoa(FIELD_ADC_RESET)[-1:],ltoa(FIELD_CONVERT_EN)[-1:],ltoa(FIELD_TRIG_ERR)[-1:],ltoa(FIELD_TRIG_ST)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_TRIGGER)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_BUSY)[-1:])]

################################################################################
#
class MEASURE_SIZE:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(MEASURE_SIZE):

        FIELD_VAL = (MEASURE_SIZE & SEG.MEASURE_SIZE_VAL) >> SEG.MEASURE_SIZE_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class MEMDAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MEMDAT):

        FIELD_VAL = (MEMDAT & SEG.MEMDAT_VAL) >> SEG.MEMDAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class MEMDAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(MEMDAT_P):

        FIELD_ADR = (MEMDAT_P & SEG.MEMDAT_P_ADR) >> SEG.MEMDAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class MIR_CPUL:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MIR_CPUL):

        FIELD_ADDR = (MIR_CPUL & CPIN.MIR_CPUL_ADDR) >> CPIN.MIR_CPUL_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class MIR_CPUU:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MIR_CPUU):

        FIELD_ADDR = (MIR_CPUU & CPIN.MIR_CPUU_ADDR) >> CPIN.MIR_CPUU_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class OPA_LOG_CMP0:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_CMP0):

        FIELD_CMP = (OPA_LOG_CMP0 & CPIN.OPA_LOG_CMP0_CMP) >> CPIN.OPA_LOG_CMP0_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class OPA_LOG_CMP1:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_CMP1):

        FIELD_CMP = (OPA_LOG_CMP1 & CPIN.OPA_LOG_CMP1_CMP) >> CPIN.OPA_LOG_CMP1_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class OPA_LOG_CMP2:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_CMP2):

        FIELD_CMP = (OPA_LOG_CMP2 & CPIN.OPA_LOG_CMP2_CMP) >> CPIN.OPA_LOG_CMP2_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class OPA_LOG_CMP3:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_CMP3):

        FIELD_CMP = (OPA_LOG_CMP3 & CPIN.OPA_LOG_CMP3_CMP) >> CPIN.OPA_LOG_CMP3_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class OPA_LOG_CSR:

    @staticmethod
    def description():
        return ['%11s%9s%10s%8s%5s%4s%4s%4s' % ('BAR_MASK34', 'BAR_MASK', 'BAR_CMP34', 'BAR_CMP', 'SIZE', 'GBL', 'SEL', 'EN'),'%11s%9s%10s%8s%5s%4s%4s%4s' % ('----------', '--------', '---------', '-------', '----', '---', '---', '---')]

    @staticmethod
    def decode(OPA_LOG_CSR):

        FIELD_BAR_MASK34 = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_BAR_MASK34) >> CPIN.OPA_LOG_CSR_BAR_MASK34_OFFSET
        FIELD_BAR_MASK = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_BAR_MASK) >> CPIN.OPA_LOG_CSR_BAR_MASK_OFFSET
        FIELD_BAR_CMP34 = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_BAR_CMP34) >> CPIN.OPA_LOG_CSR_BAR_CMP34_OFFSET
        FIELD_BAR_CMP = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_BAR_CMP) >> CPIN.OPA_LOG_CSR_BAR_CMP_OFFSET
        FIELD_SIZE = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_SIZE) >> CPIN.OPA_LOG_CSR_SIZE_OFFSET
        FIELD_GBL = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_GBL) >> CPIN.OPA_LOG_CSR_GBL_OFFSET
        FIELD_SEL = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_SEL) >> CPIN.OPA_LOG_CSR_SEL_OFFSET
        FIELD_EN = (OPA_LOG_CSR & CPIN.OPA_LOG_CSR_EN) >> CPIN.OPA_LOG_CSR_EN_OFFSET

        return ['%11s%9s%10s%8s%5s%4s%4s%4s' % (ltoa(FIELD_BAR_MASK34)[-1:],ltoa(FIELD_BAR_MASK)[-1:],ltoa(FIELD_BAR_CMP34)[-1:],ltoa(FIELD_BAR_CMP)[-1:],ltoa(FIELD_SIZE)[-2:],ltoa(FIELD_GBL)[-1:],ltoa(FIELD_SEL)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class OPA_LOG_FILT:

    @staticmethod
    def description():
        return ['%6s%4s%8s%7s%8s%8s%8s%8s%7s' % ('BAR34', 'BAR', 'CPLD_EN', 'CPL_EN', 'MW64_EN', 'MW32_EN', 'MR64_EN', 'MR32_EN', 'CAP_EN'),'%6s%4s%8s%7s%8s%8s%8s%8s%7s' % ('-----', '---', '-------', '------', '-------', '-------', '-------', '-------', '------')]

    @staticmethod
    def decode(OPA_LOG_FILT):

        FIELD_BAR34 = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_BAR34) >> CPIN.OPA_LOG_FILT_BAR34_OFFSET
        FIELD_BAR = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_BAR) >> CPIN.OPA_LOG_FILT_BAR_OFFSET
        FIELD_CPLD_EN = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_CPLD_EN) >> CPIN.OPA_LOG_FILT_CPLD_EN_OFFSET
        FIELD_CPL_EN = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_CPL_EN) >> CPIN.OPA_LOG_FILT_CPL_EN_OFFSET
        FIELD_MW64_EN = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_MW64_EN) >> CPIN.OPA_LOG_FILT_MW64_EN_OFFSET
        FIELD_MW32_EN = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_MW32_EN) >> CPIN.OPA_LOG_FILT_MW32_EN_OFFSET
        FIELD_MR64_EN = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_MR64_EN) >> CPIN.OPA_LOG_FILT_MR64_EN_OFFSET
        FIELD_MR32_EN = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_MR32_EN) >> CPIN.OPA_LOG_FILT_MR32_EN_OFFSET
        FIELD_CAP_EN = (OPA_LOG_FILT & CPIN.OPA_LOG_FILT_CAP_EN) >> CPIN.OPA_LOG_FILT_CAP_EN_OFFSET

        return ['%6s%4s%8s%7s%8s%8s%8s%8s%7s' % (ltoa(FIELD_BAR34)[-1:],ltoa(FIELD_BAR)[-1:],ltoa(FIELD_CPLD_EN)[-1:],ltoa(FIELD_CPL_EN)[-1:],ltoa(FIELD_MW64_EN)[-1:],ltoa(FIELD_MW32_EN)[-1:],ltoa(FIELD_MR64_EN)[-1:],ltoa(FIELD_MR32_EN)[-1:],ltoa(FIELD_CAP_EN)[-1:])]

################################################################################
#
class OPA_LOG_MSK0:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_MSK0):

        FIELD_MSK = (OPA_LOG_MSK0 & CPIN.OPA_LOG_MSK0_MSK) >> CPIN.OPA_LOG_MSK0_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class OPA_LOG_MSK1:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_MSK1):

        FIELD_MSK = (OPA_LOG_MSK1 & CPIN.OPA_LOG_MSK1_MSK) >> CPIN.OPA_LOG_MSK1_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class OPA_LOG_MSK2:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_MSK2):

        FIELD_MSK = (OPA_LOG_MSK2 & CPIN.OPA_LOG_MSK2_MSK) >> CPIN.OPA_LOG_MSK2_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class OPA_LOG_MSK3:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_MSK3):

        FIELD_MSK = (OPA_LOG_MSK3 & CPIN.OPA_LOG_MSK3_MSK) >> CPIN.OPA_LOG_MSK3_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class OPA_LOG_PTR:

    @staticmethod
    def description():
        return ['%5s%5s' % ('WADR', 'RADR'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(OPA_LOG_PTR):

        FIELD_WADR = (OPA_LOG_PTR & CPIN.OPA_LOG_PTR_WADR) >> CPIN.OPA_LOG_PTR_WADR_OFFSET
        FIELD_RADR = (OPA_LOG_PTR & CPIN.OPA_LOG_PTR_RADR) >> CPIN.OPA_LOG_PTR_RADR_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_WADR)[-3:],ltoa(FIELD_RADR)[-3:])]

################################################################################
#
class OPA_LOG_RDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OPA_LOG_RDAT):

        FIELD_DATA = (OPA_LOG_RDAT & CPIN.OPA_LOG_RDAT_DATA) >> CPIN.OPA_LOG_RDAT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class OPA_PKT_ERR:

    @staticmethod
    def description():
        return ['%7s%5s%4s%4s%4s' % ('CRDCNT', 'CRED', 'LEN', 'ARB', 'CMD'),'%7s%5s%4s%4s%4s' % ('------', '----', '---', '---', '---')]

    @staticmethod
    def decode(OPA_PKT_ERR):

        FIELD_CRDCNT = (OPA_PKT_ERR & CPIN.OPA_PKT_ERR_CRDCNT) >> CPIN.OPA_PKT_ERR_CRDCNT_OFFSET
        FIELD_CRED = (OPA_PKT_ERR & CPIN.OPA_PKT_ERR_CRED) >> CPIN.OPA_PKT_ERR_CRED_OFFSET
        FIELD_LEN = (OPA_PKT_ERR & CPIN.OPA_PKT_ERR_LEN) >> CPIN.OPA_PKT_ERR_LEN_OFFSET
        FIELD_ARB = (OPA_PKT_ERR & CPIN.OPA_PKT_ERR_ARB) >> CPIN.OPA_PKT_ERR_ARB_OFFSET
        FIELD_CMD = (OPA_PKT_ERR & CPIN.OPA_PKT_ERR_CMD) >> CPIN.OPA_PKT_ERR_CMD_OFFSET

        return ['%7s%5s%4s%4s%4s' % (ltoa(FIELD_CRDCNT)[-3:],ltoa(FIELD_CRED)[-1:],ltoa(FIELD_LEN)[-1:],ltoa(FIELD_ARB)[-1:],ltoa(FIELD_CMD)[-1:])]

################################################################################
#
class PE_CAL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_CAL):

        FIELD_VAL = (PE_CAL & SEG.PE_CAL_VAL) >> SEG.PE_CAL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_CAL_P):

        FIELD_ADR = (PE_CAL_P & SEG.PE_CAL_P_ADR) >> SEG.PE_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class PE_CMP_VOH_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_CMP_VOH_COR):

        FIELD_REALIZED = (PE_CMP_VOH_COR & SEG.PE_CMP_VOH_COR_REALIZED) >> SEG.PE_CMP_VOH_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_CMP_VOH_COR & SEG.PE_CMP_VOH_COR_VLD) >> SEG.PE_CMP_VOH_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_CMP_VOH_COR & SEG.PE_CMP_VOH_COR_UNF_OVF) >> SEG.PE_CMP_VOH_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_CMP_VOH_COR & SEG.PE_CMP_VOH_COR_VAL) >> SEG.PE_CMP_VOH_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_CMP_VOH_REF:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PE_CMP_VOH_REF):

        FIELD_VAL = (PE_CMP_VOH_REF & SEG.PE_CMP_VOH_REF_VAL) >> SEG.PE_CMP_VOH_REF_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PE_CMP_VOL_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_CMP_VOL_COR):

        FIELD_REALIZED = (PE_CMP_VOL_COR & SEG.PE_CMP_VOL_COR_REALIZED) >> SEG.PE_CMP_VOL_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_CMP_VOL_COR & SEG.PE_CMP_VOL_COR_VLD) >> SEG.PE_CMP_VOL_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_CMP_VOL_COR & SEG.PE_CMP_VOL_COR_UNF_OVF) >> SEG.PE_CMP_VOL_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_CMP_VOL_COR & SEG.PE_CMP_VOL_COR_VAL) >> SEG.PE_CMP_VOL_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_CMP_VOL_REF:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PE_CMP_VOL_REF):

        FIELD_VAL = (PE_CMP_VOL_REF & SEG.PE_CMP_VOL_REF_VAL) >> SEG.PE_CMP_VOL_REF_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PE_CSR:

    @staticmethod
    def description():
        return ['%8s%12s%7s%15s%8s%9s%10s%11s%10s' % ('SCK_DIS', 'SCK_OFF_DIS', 'PE_DEV', 'PE_CAL_UNF_OVF', 'PE_BUSY', 'DAC_BUSY', 'COMM_BUSY', 'PE_CAL_INH', 'MV_HV_RNG'),'%8s%12s%7s%15s%8s%9s%10s%11s%10s' % ('-------', '-----------', '------', '--------------', '-------', '--------', '---------', '----------', '---------')]

    @staticmethod
    def decode(PE_CSR):

        FIELD_SCK_DIS = (PE_CSR & SEG.PE_CSR_SCK_DIS) >> SEG.PE_CSR_SCK_DIS_OFFSET
        FIELD_SCK_OFF_DIS = (PE_CSR & SEG.PE_CSR_SCK_OFF_DIS) >> SEG.PE_CSR_SCK_OFF_DIS_OFFSET
        FIELD_PE_DEV = (PE_CSR & SEG.PE_CSR_PE_DEV) >> SEG.PE_CSR_PE_DEV_OFFSET
        FIELD_PE_CAL_UNF_OVF = (PE_CSR & SEG.PE_CSR_PE_CAL_UNF_OVF) >> SEG.PE_CSR_PE_CAL_UNF_OVF_OFFSET
        FIELD_PE_BUSY = (PE_CSR & SEG.PE_CSR_PE_BUSY) >> SEG.PE_CSR_PE_BUSY_OFFSET
        FIELD_DAC_BUSY = (PE_CSR & SEG.PE_CSR_DAC_BUSY) >> SEG.PE_CSR_DAC_BUSY_OFFSET
        FIELD_COMM_BUSY = (PE_CSR & SEG.PE_CSR_COMM_BUSY) >> SEG.PE_CSR_COMM_BUSY_OFFSET
        FIELD_PE_CAL_INH = (PE_CSR & SEG.PE_CSR_PE_CAL_INH) >> SEG.PE_CSR_PE_CAL_INH_OFFSET
        FIELD_MV_HV_RNG = (PE_CSR & SEG.PE_CSR_MV_HV_RNG) >> SEG.PE_CSR_MV_HV_RNG_OFFSET

        return ['%8s%12s%7s%15s%8s%9s%10s%11s%10s' % (ltoa(FIELD_SCK_DIS)[-1:],ltoa(FIELD_SCK_OFF_DIS)[-1:],ltoa(FIELD_PE_DEV)[-1:],ltoa(FIELD_PE_CAL_UNF_OVF)[-1:],ltoa(FIELD_PE_BUSY)[-1:],ltoa(FIELD_DAC_BUSY)[-1:],ltoa(FIELD_COMM_BUSY)[-1:],ltoa(FIELD_PE_CAL_INH)[-1:],ltoa(FIELD_MV_HV_RNG)[-1:])]

################################################################################
#
class PE_DEBUG1:

    @staticmethod
    def description():
        return ['%11s%10s' % ('FOREGROUND', 'PE_CONFIG'),'%11s%10s' % ('----------', '---------')]

    @staticmethod
    def decode(PE_DEBUG1):

        FIELD_FOREGROUND = (PE_DEBUG1 & SEG.PE_DEBUG1_FOREGROUND) >> SEG.PE_DEBUG1_FOREGROUND_OFFSET
        FIELD_PE_CONFIG = (PE_DEBUG1 & SEG.PE_DEBUG1_PE_CONFIG) >> SEG.PE_DEBUG1_PE_CONFIG_OFFSET

        return ['%11s%10s' % (ltoa(FIELD_FOREGROUND)[-1:],ltoa(FIELD_PE_CONFIG)[-2:])]

################################################################################
#
class PE_DEBUG2:

    @staticmethod
    def description():
        return ['%11s%14s%13s' % ('PE_SLCQ_AF', 'DAC_UPD_STATE', 'MIX_SM_STATE'),'%11s%14s%13s' % ('----------', '-------------', '------------')]

    @staticmethod
    def decode(PE_DEBUG2):

        FIELD_PE_SLCQ_AF = (PE_DEBUG2 & SEG.PE_DEBUG2_PE_SLCQ_AF) >> SEG.PE_DEBUG2_PE_SLCQ_AF_OFFSET
        FIELD_DAC_UPD_STATE = (PE_DEBUG2 & SEG.PE_DEBUG2_DAC_UPD_STATE) >> SEG.PE_DEBUG2_DAC_UPD_STATE_OFFSET
        FIELD_MIX_SM_STATE = (PE_DEBUG2 & SEG.PE_DEBUG2_MIX_SM_STATE) >> SEG.PE_DEBUG2_MIX_SM_STATE_OFFSET

        return ['%11s%14s%13s' % (ltoa(FIELD_PE_SLCQ_AF)[-1:],ltoa(FIELD_DAC_UPD_STATE)[-1:],ltoa(FIELD_MIX_SM_STATE)[-2:])]

################################################################################
#
class PE_DEBUG3:

    @staticmethod
    def description():
        return ['%15s' % ('DCON_UPD_STATE',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_DEBUG3):

        FIELD_DCON_UPD_STATE = (PE_DEBUG3 & SEG.PE_DEBUG3_DCON_UPD_STATE) >> SEG.PE_DEBUG3_DCON_UPD_STATE_OFFSET

        return ['%15s' % (ltoa(FIELD_DCON_UPD_STATE)[-2:])]

################################################################################
#
class PE_DUT_CONNECT:

    @staticmethod
    def description():
        return ['%8s%7s%9s%12s%12s' % ('MEASURE', 'PMU_EN', 'DCL_LOAD', 'PMU_CONNECT', 'DCL_CONNECT'),'%8s%7s%9s%12s%12s' % ('-------', '------', '--------', '-----------', '-----------')]

    @staticmethod
    def decode(PE_DUT_CONNECT):

        FIELD_MEASURE = (PE_DUT_CONNECT & SEG.PE_DUT_CONNECT_MEASURE) >> SEG.PE_DUT_CONNECT_MEASURE_OFFSET
        FIELD_PMU_EN = (PE_DUT_CONNECT & SEG.PE_DUT_CONNECT_PMU_EN) >> SEG.PE_DUT_CONNECT_PMU_EN_OFFSET
        FIELD_DCL_LOAD = (PE_DUT_CONNECT & SEG.PE_DUT_CONNECT_DCL_LOAD) >> SEG.PE_DUT_CONNECT_DCL_LOAD_OFFSET
        FIELD_PMU_CONNECT = (PE_DUT_CONNECT & SEG.PE_DUT_CONNECT_PMU_CONNECT) >> SEG.PE_DUT_CONNECT_PMU_CONNECT_OFFSET
        FIELD_DCL_CONNECT = (PE_DUT_CONNECT & SEG.PE_DUT_CONNECT_DCL_CONNECT) >> SEG.PE_DUT_CONNECT_DCL_CONNECT_OFFSET

        return ['%8s%7s%9s%12s%12s' % (ltoa(FIELD_MEASURE)[-1:],ltoa(FIELD_PMU_EN)[-1:],ltoa(FIELD_DCL_LOAD)[-1:],ltoa(FIELD_PMU_CONNECT)[-1:],ltoa(FIELD_DCL_CONNECT)[-1:])]

################################################################################
#
class PE_FIH_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_FIH_COR):

        FIELD_REALIZED = (PE_FIH_COR & SEG.PE_FIH_COR_REALIZED) >> SEG.PE_FIH_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_FIH_COR & SEG.PE_FIH_COR_VLD) >> SEG.PE_FIH_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_FIH_COR & SEG.PE_FIH_COR_UNF_OVF) >> SEG.PE_FIH_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_FIH_COR & SEG.PE_FIH_COR_VAL) >> SEG.PE_FIH_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_FIL_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_FIL_COR):

        FIELD_REALIZED = (PE_FIL_COR & SEG.PE_FIL_COR_REALIZED) >> SEG.PE_FIL_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_FIL_COR & SEG.PE_FIL_COR_VLD) >> SEG.PE_FIL_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_FIL_COR & SEG.PE_FIL_COR_UNF_OVF) >> SEG.PE_FIL_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_FIL_COR & SEG.PE_FIL_COR_VAL) >> SEG.PE_FIL_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_FI_REF:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PE_FI_REF):

        FIELD_VAL = (PE_FI_REF & SEG.PE_FI_REF_VAL) >> SEG.PE_FI_REF_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PE_FV0_STIME:

    @staticmethod
    def description():
        return ['%10s%5s%4s' % ('THRESHOLD', 'GTEQ', 'LT'),'%10s%5s%4s' % ('---------', '----', '---')]

    @staticmethod
    def decode(PE_FV0_STIME):

        FIELD_THRESHOLD = (PE_FV0_STIME & SEG.PE_FV0_STIME_THRESHOLD) >> SEG.PE_FV0_STIME_THRESHOLD_OFFSET
        FIELD_GTEQ = (PE_FV0_STIME & SEG.PE_FV0_STIME_GTEQ) >> SEG.PE_FV0_STIME_GTEQ_OFFSET
        FIELD_LT = (PE_FV0_STIME & SEG.PE_FV0_STIME_LT) >> SEG.PE_FV0_STIME_LT_OFFSET

        return ['%10s%5s%4s' % (ltoa(FIELD_THRESHOLD)[-4:],ltoa(FIELD_GTEQ)[-2:],ltoa(FIELD_LT)[-2:])]

################################################################################
#
class PE_FV0_STIME_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_FV0_STIME_P):

        FIELD_ADR = (PE_FV0_STIME_P & SEG.PE_FV0_STIME_P_ADR) >> SEG.PE_FV0_STIME_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class PE_FV_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_FV_COR):

        FIELD_REALIZED = (PE_FV_COR & SEG.PE_FV_COR_REALIZED) >> SEG.PE_FV_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_FV_COR & SEG.PE_FV_COR_VLD) >> SEG.PE_FV_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_FV_COR & SEG.PE_FV_COR_UNF_OVF) >> SEG.PE_FV_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_FV_COR & SEG.PE_FV_COR_VAL) >> SEG.PE_FV_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_FV_REF:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PE_FV_REF):

        FIELD_VAL = (PE_FV_REF & SEG.PE_FV_REF_VAL) >> SEG.PE_FV_REF_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PE_HW_CFG:

    @staticmethod
    def description():
        return ['%8s%6s%4s%7s%5s%4s%7s%9s%9s%10s%9s%7s%6s%6s' % ('ISOURCE', 'ISINK', 'FV0', 'CPU_EN', 'I_EN', 'IRX', 'SEL_FB', 'SEL_VNEG', 'SEL_VPOS', 'MON_SCALE', 'MON_SHFT', 'MON_OE', 'K_ADC', 'K_PMU'),'%8s%6s%4s%7s%5s%4s%7s%9s%9s%10s%9s%7s%6s%6s' % ('-------', '-----', '---', '------', '----', '---', '------', '--------', '--------', '---------', '--------', '------', '-----', '-----')]

    @staticmethod
    def decode(PE_HW_CFG):

        FIELD_ISOURCE = (PE_HW_CFG & SEG.PE_HW_CFG_ISOURCE) >> SEG.PE_HW_CFG_ISOURCE_OFFSET
        FIELD_ISINK = (PE_HW_CFG & SEG.PE_HW_CFG_ISINK) >> SEG.PE_HW_CFG_ISINK_OFFSET
        FIELD_FV0 = (PE_HW_CFG & SEG.PE_HW_CFG_FV0) >> SEG.PE_HW_CFG_FV0_OFFSET
        FIELD_CPU_EN = (PE_HW_CFG & SEG.PE_HW_CFG_CPU_EN) >> SEG.PE_HW_CFG_CPU_EN_OFFSET
        FIELD_I_EN = (PE_HW_CFG & SEG.PE_HW_CFG_I_EN) >> SEG.PE_HW_CFG_I_EN_OFFSET
        FIELD_IRX = (PE_HW_CFG & SEG.PE_HW_CFG_IRX) >> SEG.PE_HW_CFG_IRX_OFFSET
        FIELD_SEL_FB = (PE_HW_CFG & SEG.PE_HW_CFG_SEL_FB) >> SEG.PE_HW_CFG_SEL_FB_OFFSET
        FIELD_SEL_VNEG = (PE_HW_CFG & SEG.PE_HW_CFG_SEL_VNEG) >> SEG.PE_HW_CFG_SEL_VNEG_OFFSET
        FIELD_SEL_VPOS = (PE_HW_CFG & SEG.PE_HW_CFG_SEL_VPOS) >> SEG.PE_HW_CFG_SEL_VPOS_OFFSET
        FIELD_MON_SCALE = (PE_HW_CFG & SEG.PE_HW_CFG_MON_SCALE) >> SEG.PE_HW_CFG_MON_SCALE_OFFSET
        FIELD_MON_SHFT = (PE_HW_CFG & SEG.PE_HW_CFG_MON_SHFT) >> SEG.PE_HW_CFG_MON_SHFT_OFFSET
        FIELD_MON_OE = (PE_HW_CFG & SEG.PE_HW_CFG_MON_OE) >> SEG.PE_HW_CFG_MON_OE_OFFSET
        FIELD_K_ADC = (PE_HW_CFG & SEG.PE_HW_CFG_K_ADC) >> SEG.PE_HW_CFG_K_ADC_OFFSET
        FIELD_K_PMU = (PE_HW_CFG & SEG.PE_HW_CFG_K_PMU) >> SEG.PE_HW_CFG_K_PMU_OFFSET

        return ['%8s%6s%4s%7s%5s%4s%7s%9s%9s%10s%9s%7s%6s%6s' % (ltoa(FIELD_ISOURCE)[-1:],ltoa(FIELD_ISINK)[-1:],ltoa(FIELD_FV0)[-1:],ltoa(FIELD_CPU_EN)[-1:],ltoa(FIELD_I_EN)[-1:],ltoa(FIELD_IRX)[-1:],ltoa(FIELD_SEL_FB)[-1:],ltoa(FIELD_SEL_VNEG)[-1:],ltoa(FIELD_SEL_VPOS)[-1:],ltoa(FIELD_MON_SCALE)[-1:],ltoa(FIELD_MON_SHFT)[-1:],ltoa(FIELD_MON_OE)[-1:],ltoa(FIELD_K_ADC)[-1:],ltoa(FIELD_K_PMU)[-1:])]

################################################################################
#
class PE_ICLAMPH_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_ICLAMPH_COR):

        FIELD_REALIZED = (PE_ICLAMPH_COR & SEG.PE_ICLAMPH_COR_REALIZED) >> SEG.PE_ICLAMPH_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_ICLAMPH_COR & SEG.PE_ICLAMPH_COR_VLD) >> SEG.PE_ICLAMPH_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_ICLAMPH_COR & SEG.PE_ICLAMPH_COR_UNF_OVF) >> SEG.PE_ICLAMPH_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_ICLAMPH_COR & SEG.PE_ICLAMPH_COR_VAL) >> SEG.PE_ICLAMPH_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ICLAMPL_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_ICLAMPL_COR):

        FIELD_REALIZED = (PE_ICLAMPL_COR & SEG.PE_ICLAMPL_COR_REALIZED) >> SEG.PE_ICLAMPL_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_ICLAMPL_COR & SEG.PE_ICLAMPL_COR_VLD) >> SEG.PE_ICLAMPL_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_ICLAMPL_COR & SEG.PE_ICLAMPL_COR_UNF_OVF) >> SEG.PE_ICLAMPL_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_ICLAMPL_COR & SEG.PE_ICLAMPL_COR_VAL) >> SEG.PE_ICLAMPL_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ICLAMP_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_ICLAMP_REF):

        FIELD_VAL = (PE_ICLAMP_REF & SEG.PE_ICLAMP_REF_VAL) >> SEG.PE_ICLAMP_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ISINK_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_ISINK_COR):

        FIELD_REALIZED = (PE_ISINK_COR & SEG.PE_ISINK_COR_REALIZED) >> SEG.PE_ISINK_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_ISINK_COR & SEG.PE_ISINK_COR_VLD) >> SEG.PE_ISINK_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_ISINK_COR & SEG.PE_ISINK_COR_UNF_OVF) >> SEG.PE_ISINK_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_ISINK_COR & SEG.PE_ISINK_COR_VAL) >> SEG.PE_ISINK_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ISINK_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_ISINK_REF):

        FIELD_VAL = (PE_ISINK_REF & SEG.PE_ISINK_REF_VAL) >> SEG.PE_ISINK_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ISNK_COEFF_THRSH:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_ISNK_COEFF_THRSH):

        FIELD_VAL = (PE_ISNK_COEFF_THRSH & SEG.PE_ISNK_COEFF_THRSH_VAL) >> SEG.PE_ISNK_COEFF_THRSH_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ISNK_STIME:

    @staticmethod
    def description():
        return ['%10s%5s%4s' % ('THRESHOLD', 'GTEQ', 'LT'),'%10s%5s%4s' % ('---------', '----', '---')]

    @staticmethod
    def decode(PE_ISNK_STIME):

        FIELD_THRESHOLD = (PE_ISNK_STIME & SEG.PE_ISNK_STIME_THRESHOLD) >> SEG.PE_ISNK_STIME_THRESHOLD_OFFSET
        FIELD_GTEQ = (PE_ISNK_STIME & SEG.PE_ISNK_STIME_GTEQ) >> SEG.PE_ISNK_STIME_GTEQ_OFFSET
        FIELD_LT = (PE_ISNK_STIME & SEG.PE_ISNK_STIME_LT) >> SEG.PE_ISNK_STIME_LT_OFFSET

        return ['%10s%5s%4s' % (ltoa(FIELD_THRESHOLD)[-4:],ltoa(FIELD_GTEQ)[-2:],ltoa(FIELD_LT)[-2:])]

################################################################################
#
class PE_ISNK_STIME_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_ISNK_STIME_P):

        FIELD_ADR = (PE_ISNK_STIME_P & SEG.PE_ISNK_STIME_P_ADR) >> SEG.PE_ISNK_STIME_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class PE_ISOURCE_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_ISOURCE_COR):

        FIELD_REALIZED = (PE_ISOURCE_COR & SEG.PE_ISOURCE_COR_REALIZED) >> SEG.PE_ISOURCE_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_ISOURCE_COR & SEG.PE_ISOURCE_COR_VLD) >> SEG.PE_ISOURCE_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_ISOURCE_COR & SEG.PE_ISOURCE_COR_UNF_OVF) >> SEG.PE_ISOURCE_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_ISOURCE_COR & SEG.PE_ISOURCE_COR_VAL) >> SEG.PE_ISOURCE_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ISOURCE_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_ISOURCE_REF):

        FIELD_VAL = (PE_ISOURCE_REF & SEG.PE_ISOURCE_REF_VAL) >> SEG.PE_ISOURCE_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ISRC_COEFF_THRSH:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_ISRC_COEFF_THRSH):

        FIELD_VAL = (PE_ISRC_COEFF_THRSH & SEG.PE_ISRC_COEFF_THRSH_VAL) >> SEG.PE_ISRC_COEFF_THRSH_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_ISRC_STIME:

    @staticmethod
    def description():
        return ['%10s%5s%4s' % ('THRESHOLD', 'GTEQ', 'LT'),'%10s%5s%4s' % ('---------', '----', '---')]

    @staticmethod
    def decode(PE_ISRC_STIME):

        FIELD_THRESHOLD = (PE_ISRC_STIME & SEG.PE_ISRC_STIME_THRESHOLD) >> SEG.PE_ISRC_STIME_THRESHOLD_OFFSET
        FIELD_GTEQ = (PE_ISRC_STIME & SEG.PE_ISRC_STIME_GTEQ) >> SEG.PE_ISRC_STIME_GTEQ_OFFSET
        FIELD_LT = (PE_ISRC_STIME & SEG.PE_ISRC_STIME_LT) >> SEG.PE_ISRC_STIME_LT_OFFSET

        return ['%10s%5s%4s' % (ltoa(FIELD_THRESHOLD)[-4:],ltoa(FIELD_GTEQ)[-2:],ltoa(FIELD_LT)[-2:])]

################################################################################
#
class PE_ISRC_STIME_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_ISRC_STIME_P):

        FIELD_ADR = (PE_ISRC_STIME_P & SEG.PE_ISRC_STIME_P_ADR) >> SEG.PE_ISRC_STIME_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class PE_MSTR_DAC_LOOKUP:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_MSTR_DAC_LOOKUP):

        FIELD_VAL = (PE_MSTR_DAC_LOOKUP & SEG.PE_MSTR_DAC_LOOKUP_VAL) >> SEG.PE_MSTR_DAC_LOOKUP_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class PE_MSTR_DAC_LOOKUP_P:

    @staticmethod
    def description():
        return ['%6s%4s' % ('LU_EN', 'ADR'),'%6s%4s' % ('-----', '---')]

    @staticmethod
    def decode(PE_MSTR_DAC_LOOKUP_P):

        FIELD_LU_EN = (PE_MSTR_DAC_LOOKUP_P & SEG.PE_MSTR_DAC_LOOKUP_P_LU_EN) >> SEG.PE_MSTR_DAC_LOOKUP_P_LU_EN_OFFSET
        FIELD_ADR = (PE_MSTR_DAC_LOOKUP_P & SEG.PE_MSTR_DAC_LOOKUP_P_ADR) >> SEG.PE_MSTR_DAC_LOOKUP_P_ADR_OFFSET

        return ['%6s%4s' % (ltoa(FIELD_LU_EN)[-1:],ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class PE_PMU_MEASURE:

    @staticmethod
    def description():
        return ['%14s' % ('DGS_GND_DIRTY',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PE_PMU_MEASURE):

        FIELD_DGS_GND_DIRTY = (PE_PMU_MEASURE & SEG.PE_PMU_MEASURE_DGS_GND_DIRTY) >> SEG.PE_PMU_MEASURE_DGS_GND_DIRTY_OFFSET

        return ['%14s' % (ltoa(FIELD_DGS_GND_DIRTY)[-1:])]

################################################################################
#
class PE_RLOAD:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_RLOAD):

        FIELD_VAL = (PE_RLOAD & SEG.PE_RLOAD_VAL) >> SEG.PE_RLOAD_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-1:])]

################################################################################
#
class PE_RLOADIH_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_RLOADIH_COR):

        FIELD_REALIZED = (PE_RLOADIH_COR & SEG.PE_RLOADIH_COR_REALIZED) >> SEG.PE_RLOADIH_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_RLOADIH_COR & SEG.PE_RLOADIH_COR_VLD) >> SEG.PE_RLOADIH_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_RLOADIH_COR & SEG.PE_RLOADIH_COR_UNF_OVF) >> SEG.PE_RLOADIH_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_RLOADIH_COR & SEG.PE_RLOADIH_COR_VAL) >> SEG.PE_RLOADIH_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_RLOADIL_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_RLOADIL_COR):

        FIELD_REALIZED = (PE_RLOADIL_COR & SEG.PE_RLOADIL_COR_REALIZED) >> SEG.PE_RLOADIL_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_RLOADIL_COR & SEG.PE_RLOADIL_COR_VLD) >> SEG.PE_RLOADIL_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_RLOADIL_COR & SEG.PE_RLOADIL_COR_UNF_OVF) >> SEG.PE_RLOADIL_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_RLOADIL_COR & SEG.PE_RLOADIL_COR_VAL) >> SEG.PE_RLOADIL_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_RLOADI_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_RLOADI_REF):

        FIELD_VAL = (PE_RLOADI_REF & SEG.PE_RLOADI_REF_VAL) >> SEG.PE_RLOADI_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_RNG:

    @staticmethod
    def description():
        return ['%10s%4s' % ('MV_LV_RNG', 'MI'),'%10s%4s' % ('---------', '---')]

    @staticmethod
    def decode(PE_RNG):

        FIELD_MV_LV_RNG = (PE_RNG & SEG.PE_RNG_MV_LV_RNG) >> SEG.PE_RNG_MV_LV_RNG_OFFSET
        FIELD_MI = (PE_RNG & SEG.PE_RNG_MI) >> SEG.PE_RNG_MI_OFFSET

        return ['%10s%4s' % (ltoa(FIELD_MV_LV_RNG)[-1:],ltoa(FIELD_MI)[-1:])]

################################################################################
#
class PE_SPI_CMD:

    @staticmethod
    def description():
        return ['%4s%4s%4s%5s%5s%4s%4s' % ('RW', 'PL', 'REG', 'CENT', 'ADDR', 'DAC', 'RA'),'%4s%4s%4s%5s%5s%4s%4s' % ('---', '---', '---', '----', '----', '---', '---')]

    @staticmethod
    def decode(PE_SPI_CMD):

        FIELD_RW = (PE_SPI_CMD & SEG.PE_SPI_CMD_RW) >> SEG.PE_SPI_CMD_RW_OFFSET
        FIELD_PL = (PE_SPI_CMD & SEG.PE_SPI_CMD_PL) >> SEG.PE_SPI_CMD_PL_OFFSET
        FIELD_REG = (PE_SPI_CMD & SEG.PE_SPI_CMD_REG) >> SEG.PE_SPI_CMD_REG_OFFSET
        FIELD_CENT = (PE_SPI_CMD & SEG.PE_SPI_CMD_CENT) >> SEG.PE_SPI_CMD_CENT_OFFSET
        FIELD_ADDR = (PE_SPI_CMD & SEG.PE_SPI_CMD_ADDR) >> SEG.PE_SPI_CMD_ADDR_OFFSET
        FIELD_DAC = (PE_SPI_CMD & SEG.PE_SPI_CMD_DAC) >> SEG.PE_SPI_CMD_DAC_OFFSET
        FIELD_RA = (PE_SPI_CMD & SEG.PE_SPI_CMD_RA) >> SEG.PE_SPI_CMD_RA_OFFSET

        return ['%4s%4s%4s%5s%5s%4s%4s' % (ltoa(FIELD_RW)[-1:],ltoa(FIELD_PL)[-1:],ltoa(FIELD_REG)[-1:],ltoa(FIELD_CENT)[-1:],ltoa(FIELD_ADDR)[-2:],ltoa(FIELD_DAC)[-1:],ltoa(FIELD_RA)[-2:])]

################################################################################
#
class PE_SPI_RDAT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_SPI_RDAT):

        FIELD_VAL = (PE_SPI_RDAT & SEG.PE_SPI_RDAT_VAL) >> SEG.PE_SPI_RDAT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_SPI_WDAT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PE_SPI_WDAT):

        FIELD_VAL = (PE_SPI_WDAT & SEG.PE_SPI_WDAT_VAL) >> SEG.PE_SPI_WDAT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_STIME1:

    @staticmethod
    def description():
        return ['%11s%11s%11s%11s' % ('K_PMU_RISE', 'K_PMU_FALL', 'K_ADC_RISE', 'K_ADC_FALL'),'%11s%11s%11s%11s' % ('----------', '----------', '----------', '----------')]

    @staticmethod
    def decode(PE_STIME1):

        FIELD_K_PMU_RISE = (PE_STIME1 & SEG.PE_STIME1_K_PMU_RISE) >> SEG.PE_STIME1_K_PMU_RISE_OFFSET
        FIELD_K_PMU_FALL = (PE_STIME1 & SEG.PE_STIME1_K_PMU_FALL) >> SEG.PE_STIME1_K_PMU_FALL_OFFSET
        FIELD_K_ADC_RISE = (PE_STIME1 & SEG.PE_STIME1_K_ADC_RISE) >> SEG.PE_STIME1_K_ADC_RISE_OFFSET
        FIELD_K_ADC_FALL = (PE_STIME1 & SEG.PE_STIME1_K_ADC_FALL) >> SEG.PE_STIME1_K_ADC_FALL_OFFSET

        return ['%11s%11s%11s%11s' % (ltoa(FIELD_K_PMU_RISE)[-2:],ltoa(FIELD_K_PMU_FALL)[-2:],ltoa(FIELD_K_ADC_RISE)[-2:],ltoa(FIELD_K_ADC_FALL)[-2:])]

################################################################################
#
class PE_STIME_GND_DGS:

    @staticmethod
    def description():
        return ['%5s%8s' % ('DACU', 'GND_DGS'),'%5s%8s' % ('----', '-------')]

    @staticmethod
    def decode(PE_STIME_GND_DGS):

        FIELD_DACU = (PE_STIME_GND_DGS & SEG.PE_STIME_GND_DGS_DACU) >> SEG.PE_STIME_GND_DGS_DACU_OFFSET
        FIELD_GND_DGS = (PE_STIME_GND_DGS & SEG.PE_STIME_GND_DGS_GND_DGS) >> SEG.PE_STIME_GND_DGS_GND_DGS_OFFSET

        return ['%5s%8s' % (ltoa(FIELD_DACU)[-4:],ltoa(FIELD_GND_DGS)[-2:])]

################################################################################
#
class PE_VCH_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_VCH_COR):

        FIELD_REALIZED = (PE_VCH_COR & SEG.PE_VCH_COR_REALIZED) >> SEG.PE_VCH_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_VCH_COR & SEG.PE_VCH_COR_VLD) >> SEG.PE_VCH_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_VCH_COR & SEG.PE_VCH_COR_UNF_OVF) >> SEG.PE_VCH_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_VCH_COR & SEG.PE_VCH_COR_VAL) >> SEG.PE_VCH_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_VCH_REF:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PE_VCH_REF):

        FIELD_VAL = (PE_VCH_REF & SEG.PE_VCH_REF_VAL) >> SEG.PE_VCH_REF_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PE_VCL_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_VCL_COR):

        FIELD_REALIZED = (PE_VCL_COR & SEG.PE_VCL_COR_REALIZED) >> SEG.PE_VCL_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_VCL_COR & SEG.PE_VCL_COR_VLD) >> SEG.PE_VCL_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_VCL_COR & SEG.PE_VCL_COR_UNF_OVF) >> SEG.PE_VCL_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_VCL_COR & SEG.PE_VCL_COR_VAL) >> SEG.PE_VCL_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_VCL_REF:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PE_VCL_REF):

        FIELD_VAL = (PE_VCL_REF & SEG.PE_VCL_REF_VAL) >> SEG.PE_VCL_REF_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PE_VREF_COR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%5s' % ('REALIZED', 'VLD', 'UNF_OVF', 'VAL'),'%9s%4s%8s%5s' % ('--------', '---', '-------', '----')]

    @staticmethod
    def decode(PE_VREF_COR):

        FIELD_REALIZED = (PE_VREF_COR & SEG.PE_VREF_COR_REALIZED) >> SEG.PE_VREF_COR_REALIZED_OFFSET
        FIELD_VLD = (PE_VREF_COR & SEG.PE_VREF_COR_VLD) >> SEG.PE_VREF_COR_VLD_OFFSET
        FIELD_UNF_OVF = (PE_VREF_COR & SEG.PE_VREF_COR_UNF_OVF) >> SEG.PE_VREF_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PE_VREF_COR & SEG.PE_VREF_COR_VAL) >> SEG.PE_VREF_COR_VAL_OFFSET

        return ['%9s%4s%8s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VLD)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PE_VREF_REF:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PE_VREF_REF):

        FIELD_VAL = (PE_VREF_REF & SEG.PE_VREF_REF_VAL) >> SEG.PE_VREF_REF_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class RTC:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(RTC):

        FIELD_DAT = (RTC & CPIN.RTC_DAT) >> CPIN.RTC_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class SAMPLE_INT:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(SAMPLE_INT):

        FIELD_VAL = (SAMPLE_INT & SEG.SAMPLE_INT_VAL) >> SEG.SAMPLE_INT_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class SEG0STATS_MAXIOCTR:

    @staticmethod
    def description():
        return ['%10s%14s%14s' % ('SGS_RESET', 'SGS_RDAWRDCTR', 'SGS_INFWRDCTR'),'%10s%14s%14s' % ('---------', '-------------', '-------------')]

    @staticmethod
    def decode(SEG0STATS_MAXIOCTR):

        FIELD_SGS_RESET = (SEG0STATS_MAXIOCTR & CPIN.SEG0STATS_MAXIOCTR_SGS_RESET) >> CPIN.SEG0STATS_MAXIOCTR_SGS_RESET_OFFSET
        FIELD_SGS_RDAWRDCTR = (SEG0STATS_MAXIOCTR & CPIN.SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR) >> CPIN.SEG0STATS_MAXIOCTR_SGS_RDAWRDCTR_OFFSET
        FIELD_SGS_INFWRDCTR = (SEG0STATS_MAXIOCTR & CPIN.SEG0STATS_MAXIOCTR_SGS_INFWRDCTR) >> CPIN.SEG0STATS_MAXIOCTR_SGS_INFWRDCTR_OFFSET

        return ['%10s%14s%14s' % (ltoa(FIELD_SGS_RESET)[-1:],ltoa(FIELD_SGS_RDAWRDCTR)[-3:],ltoa(FIELD_SGS_INFWRDCTR)[-3:])]

################################################################################
#
class SEG0_CTL:

    @staticmethod
    def description():
        return ['%15s%13s%12s%12s%4s' % ('BP_HVAUTHZD_NC', 'HVAUTHZD_OVR', 'IC_HVAUTHZD', 'BP_HVAUTHZD', 'TMO'),'%15s%13s%12s%12s%4s' % ('--------------', '------------', '-----------', '-----------', '---')]

    @staticmethod
    def decode(SEG0_CTL):

        FIELD_BP_HVAUTHZD_NC = (SEG0_CTL & CPIN.SEG0_CTL_BP_HVAUTHZD_NC) >> CPIN.SEG0_CTL_BP_HVAUTHZD_NC_OFFSET
        FIELD_HVAUTHZD_OVR = (SEG0_CTL & CPIN.SEG0_CTL_HVAUTHZD_OVR) >> CPIN.SEG0_CTL_HVAUTHZD_OVR_OFFSET
        FIELD_IC_HVAUTHZD = (SEG0_CTL & CPIN.SEG0_CTL_IC_HVAUTHZD) >> CPIN.SEG0_CTL_IC_HVAUTHZD_OFFSET
        FIELD_BP_HVAUTHZD = (SEG0_CTL & CPIN.SEG0_CTL_BP_HVAUTHZD) >> CPIN.SEG0_CTL_BP_HVAUTHZD_OFFSET
        FIELD_TMO = (SEG0_CTL & CPIN.SEG0_CTL_TMO) >> CPIN.SEG0_CTL_TMO_OFFSET

        return ['%15s%13s%12s%12s%4s' % (ltoa(FIELD_BP_HVAUTHZD_NC)[-1:],ltoa(FIELD_HVAUTHZD_OVR)[-1:],ltoa(FIELD_IC_HVAUTHZD)[-1:],ltoa(FIELD_BP_HVAUTHZD)[-1:],ltoa(FIELD_TMO)[-2:])]

################################################################################
#
class SEG0_STATL:

    @staticmethod
    def description():
        return ['%9s%10s%11s%7s%15s%19s' % ('EVC_STAT', 'OPA_STAUS', 'IPP_STATUS', 'WCHDOG', 'TIMEOUT_STATUS', 'MSI_TIMEOUT_STATUS'),'%9s%10s%11s%7s%15s%19s' % ('--------', '---------', '----------', '------', '--------------', '------------------')]

    @staticmethod
    def decode(SEG0_STATL):

        FIELD_EVC_STAT = (SEG0_STATL & CPIN.SEG0_STATL_EVC_STAT) >> CPIN.SEG0_STATL_EVC_STAT_OFFSET
        FIELD_OPA_STAUS = (SEG0_STATL & CPIN.SEG0_STATL_OPA_STAUS) >> CPIN.SEG0_STATL_OPA_STAUS_OFFSET
        FIELD_IPP_STATUS = (SEG0_STATL & CPIN.SEG0_STATL_IPP_STATUS) >> CPIN.SEG0_STATL_IPP_STATUS_OFFSET
        FIELD_WCHDOG = (SEG0_STATL & CPIN.SEG0_STATL_WCHDOG) >> CPIN.SEG0_STATL_WCHDOG_OFFSET
        FIELD_TIMEOUT_STATUS = (SEG0_STATL & CPIN.SEG0_STATL_TIMEOUT_STATUS) >> CPIN.SEG0_STATL_TIMEOUT_STATUS_OFFSET
        FIELD_MSI_TIMEOUT_STATUS = (SEG0_STATL & CPIN.SEG0_STATL_MSI_TIMEOUT_STATUS) >> CPIN.SEG0_STATL_MSI_TIMEOUT_STATUS_OFFSET

        return ['%9s%10s%11s%7s%15s%19s' % (ltoa(FIELD_EVC_STAT)[-2:],ltoa(FIELD_OPA_STAUS)[-2:],ltoa(FIELD_IPP_STATUS)[-2:],ltoa(FIELD_WCHDOG)[-1:],ltoa(FIELD_TIMEOUT_STATUS)[-1:],ltoa(FIELD_MSI_TIMEOUT_STATUS)[-1:])]

################################################################################
#
class SEG0_STATU:

    @staticmethod
    def description():
        return ['%8s%9s' % ('SEG_TAG', 'SQR_STAT'),'%8s%9s' % ('-------', '--------')]

    @staticmethod
    def decode(SEG0_STATU):

        FIELD_SEG_TAG = (SEG0_STATU & CPIN.SEG0_STATU_SEG_TAG) >> CPIN.SEG0_STATU_SEG_TAG_OFFSET
        FIELD_SQR_STAT = (SEG0_STATU & CPIN.SEG0_STATU_SQR_STAT) >> CPIN.SEG0_STATU_SQR_STAT_OFFSET

        return ['%8s%9s' % (ltoa(FIELD_SEG_TAG)[-2:],ltoa(FIELD_SQR_STAT)[-2:])]

################################################################################
#
class SEG_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(SEG_DIAG):

        FIELD_B3 = (SEG_DIAG & CPIN.SEG_DIAG_B3) >> CPIN.SEG_DIAG_B3_OFFSET
        FIELD_B2 = (SEG_DIAG & CPIN.SEG_DIAG_B2) >> CPIN.SEG_DIAG_B2_OFFSET
        FIELD_B1 = (SEG_DIAG & CPIN.SEG_DIAG_B1) >> CPIN.SEG_DIAG_B1_OFFSET
        FIELD_N1 = (SEG_DIAG & CPIN.SEG_DIAG_N1) >> CPIN.SEG_DIAG_N1_OFFSET
        FIELD_N0 = (SEG_DIAG & CPIN.SEG_DIAG_N0) >> CPIN.SEG_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class SQR_BIST_CSR:

    @staticmethod
    def description():
        return ['%4s%8s%6s' % ('ERR', 'DAT_SEL', 'START'),'%4s%8s%6s' % ('---', '-------', '-----')]

    @staticmethod
    def decode(SQR_BIST_CSR):

        FIELD_ERR = (SQR_BIST_CSR & CPIN.SQR_BIST_CSR_ERR) >> CPIN.SQR_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (SQR_BIST_CSR & CPIN.SQR_BIST_CSR_DAT_SEL) >> CPIN.SQR_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (SQR_BIST_CSR & CPIN.SQR_BIST_CSR_START) >> CPIN.SQR_BIST_CSR_START_OFFSET

        return ['%4s%8s%6s' % (ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class SQR_BIST_DPTH:

    @staticmethod
    def description():
        return ['%8s' % ('DEPTH',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SQR_BIST_DPTH):

        FIELD_DEPTH = (SQR_BIST_DPTH & CPIN.SQR_BIST_DPTH_DEPTH) >> CPIN.SQR_BIST_DPTH_DEPTH_OFFSET

        return ['%8s' % (ltoa(FIELD_DEPTH)[-7:])]

################################################################################
#
class SQR_BIST_EADR:

    @staticmethod
    def description():
        return ['%8s' % ('ADDR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SQR_BIST_EADR):

        FIELD_ADDR = (SQR_BIST_EADR & CPIN.SQR_BIST_EADR_ADDR) >> CPIN.SQR_BIST_EADR_ADDR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADDR)[-7:])]

################################################################################
#
class SQR_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SQR_BIST_EDAT):

        FIELD_BITS = (SQR_BIST_EDAT & CPIN.SQR_BIST_EDAT_BITS) >> CPIN.SQR_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class SQR_CSR_ADR:

    @staticmethod
    def description():
        return ['%5s' % ('ADDR',),'%5s' % ('----',)]

    @staticmethod
    def decode(SQR_CSR_ADR):

        FIELD_ADDR = (SQR_CSR_ADR & CPIN.SQR_CSR_ADR_ADDR) >> CPIN.SQR_CSR_ADR_ADDR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADDR)[-4:])]

################################################################################
#
class SQR_CSR_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SQR_CSR_DAT):

        FIELD_BITS = (SQR_CSR_DAT & CPIN.SQR_CSR_DAT_BITS) >> CPIN.SQR_CSR_DAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class SQR_ERR:

    @staticmethod
    def description():
        return ['%7s%7s%7s%7s%8s%7s%7s%7s%7s' % ('S4_DLY', 'S3_DLY', 'S4_TIM', 'S3_TIM', 'PLL_LCK', 'S2_DLY', 'S1_DLY', 'S2_TIM', 'S1_TIM'),'%7s%7s%7s%7s%8s%7s%7s%7s%7s' % ('------', '------', '------', '------', '-------', '------', '------', '------', '------')]

    @staticmethod
    def decode(SQR_ERR):

        FIELD_S4_DLY = (SQR_ERR & CPIN.SQR_ERR_S4_DLY) >> CPIN.SQR_ERR_S4_DLY_OFFSET
        FIELD_S3_DLY = (SQR_ERR & CPIN.SQR_ERR_S3_DLY) >> CPIN.SQR_ERR_S3_DLY_OFFSET
        FIELD_S4_TIM = (SQR_ERR & CPIN.SQR_ERR_S4_TIM) >> CPIN.SQR_ERR_S4_TIM_OFFSET
        FIELD_S3_TIM = (SQR_ERR & CPIN.SQR_ERR_S3_TIM) >> CPIN.SQR_ERR_S3_TIM_OFFSET
        FIELD_PLL_LCK = (SQR_ERR & CPIN.SQR_ERR_PLL_LCK) >> CPIN.SQR_ERR_PLL_LCK_OFFSET
        FIELD_S2_DLY = (SQR_ERR & CPIN.SQR_ERR_S2_DLY) >> CPIN.SQR_ERR_S2_DLY_OFFSET
        FIELD_S1_DLY = (SQR_ERR & CPIN.SQR_ERR_S1_DLY) >> CPIN.SQR_ERR_S1_DLY_OFFSET
        FIELD_S2_TIM = (SQR_ERR & CPIN.SQR_ERR_S2_TIM) >> CPIN.SQR_ERR_S2_TIM_OFFSET
        FIELD_S1_TIM = (SQR_ERR & CPIN.SQR_ERR_S1_TIM) >> CPIN.SQR_ERR_S1_TIM_OFFSET

        return ['%7s%7s%7s%7s%8s%7s%7s%7s%7s' % (ltoa(FIELD_S4_DLY)[-1:],ltoa(FIELD_S3_DLY)[-1:],ltoa(FIELD_S4_TIM)[-1:],ltoa(FIELD_S3_TIM)[-1:],ltoa(FIELD_PLL_LCK)[-1:],ltoa(FIELD_S2_DLY)[-1:],ltoa(FIELD_S1_DLY)[-1:],ltoa(FIELD_S2_TIM)[-1:],ltoa(FIELD_S1_TIM)[-1:])]

################################################################################
#
class SQR_SG0_DPADR:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SQR_SG0_DPADR):

        FIELD_ADR = (SQR_SG0_DPADR & CPIN.SQR_SG0_DPADR_ADR) >> CPIN.SQR_SG0_DPADR_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class SQR_SG0_DPDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SQR_SG0_DPDAT):

        FIELD_DATA = (SQR_SG0_DPDAT & CPIN.SQR_SG0_DPDAT_DATA) >> CPIN.SQR_SG0_DPDAT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class STATUS:

    @staticmethod
    def description():
        return ['%9s%6s%6s%5s%4s%4s%4s%6s%9s%4s%5s%7s%15s%16s%8s%8s%12s%7s%9s%9s%9s%11s%9s%8s%13s%10s%13s%10s%10s%13s%13s%8s' % ('CAP_DONE', 'TGERR', 'PSERR', 'CFLG', 'F3', 'F2', 'F1', 'PDONE', 'INIT_SEQ', 'KAP', 'BUSY', 'RUN_EN', 'PE_CAL_UNF_OVF', 'ADC_CAL_UNF_OVF', 'PE_BUSY', 'SS_PEND', 'ADC_PD_BUSY', 'ADC_PD', 'TRIG_ERR', 'DDR_INIT', 'BIST_ERR', 'DAC0_RFLAG', 'DAC0_CLR', 'CNV_ERR', 'CHSW_PENDING', 'CHSW_BUSY', 'CPSW_PENDING', 'CPSW_BUSY', 'DAC0_BUSY', 'PMU_SPI_BUSY', 'MEASURE_BUSY', 'PLL_ERR'),'%9s%6s%6s%5s%4s%4s%4s%6s%9s%4s%5s%7s%15s%16s%8s%8s%12s%7s%9s%9s%9s%11s%9s%8s%13s%10s%13s%10s%10s%13s%13s%8s' % ('--------', '-----', '-----', '----', '---', '---', '---', '-----', '--------', '---', '----', '------', '--------------', '---------------', '-------', '-------', '-----------', '------', '--------', '--------', '--------', '----------', '--------', '-------', '------------', '---------', '------------', '---------', '---------', '------------', '------------', '-------')]

    @staticmethod
    def decode(STATUS):

        FIELD_CAP_DONE = (STATUS & SEG.STATUS_CAP_DONE) >> SEG.STATUS_CAP_DONE_OFFSET
        FIELD_TGERR = (STATUS & SEG.STATUS_TGERR) >> SEG.STATUS_TGERR_OFFSET
        FIELD_PSERR = (STATUS & SEG.STATUS_PSERR) >> SEG.STATUS_PSERR_OFFSET
        FIELD_CFLG = (STATUS & SEG.STATUS_CFLG) >> SEG.STATUS_CFLG_OFFSET
        FIELD_F3 = (STATUS & SEG.STATUS_F3) >> SEG.STATUS_F3_OFFSET
        FIELD_F2 = (STATUS & SEG.STATUS_F2) >> SEG.STATUS_F2_OFFSET
        FIELD_F1 = (STATUS & SEG.STATUS_F1) >> SEG.STATUS_F1_OFFSET
        FIELD_PDONE = (STATUS & SEG.STATUS_PDONE) >> SEG.STATUS_PDONE_OFFSET
        FIELD_INIT_SEQ = (STATUS & SEG.STATUS_INIT_SEQ) >> SEG.STATUS_INIT_SEQ_OFFSET
        FIELD_KAP = (STATUS & SEG.STATUS_KAP) >> SEG.STATUS_KAP_OFFSET
        FIELD_BUSY = (STATUS & SEG.STATUS_BUSY) >> SEG.STATUS_BUSY_OFFSET
        FIELD_RUN_EN = (STATUS & SEG.STATUS_RUN_EN) >> SEG.STATUS_RUN_EN_OFFSET
        FIELD_PE_CAL_UNF_OVF = (STATUS & SEG.STATUS_PE_CAL_UNF_OVF) >> SEG.STATUS_PE_CAL_UNF_OVF_OFFSET
        FIELD_ADC_CAL_UNF_OVF = (STATUS & SEG.STATUS_ADC_CAL_UNF_OVF) >> SEG.STATUS_ADC_CAL_UNF_OVF_OFFSET
        FIELD_PE_BUSY = (STATUS & SEG.STATUS_PE_BUSY) >> SEG.STATUS_PE_BUSY_OFFSET
        FIELD_SS_PEND = (STATUS & SEG.STATUS_SS_PEND) >> SEG.STATUS_SS_PEND_OFFSET
        FIELD_ADC_PD_BUSY = (STATUS & SEG.STATUS_ADC_PD_BUSY) >> SEG.STATUS_ADC_PD_BUSY_OFFSET
        FIELD_ADC_PD = (STATUS & SEG.STATUS_ADC_PD) >> SEG.STATUS_ADC_PD_OFFSET
        FIELD_TRIG_ERR = (STATUS & SEG.STATUS_TRIG_ERR) >> SEG.STATUS_TRIG_ERR_OFFSET
        FIELD_DDR_INIT = (STATUS & SEG.STATUS_DDR_INIT) >> SEG.STATUS_DDR_INIT_OFFSET
        FIELD_BIST_ERR = (STATUS & SEG.STATUS_BIST_ERR) >> SEG.STATUS_BIST_ERR_OFFSET
        FIELD_DAC0_RFLAG = (STATUS & SEG.STATUS_DAC0_RFLAG) >> SEG.STATUS_DAC0_RFLAG_OFFSET
        FIELD_DAC0_CLR = (STATUS & SEG.STATUS_DAC0_CLR) >> SEG.STATUS_DAC0_CLR_OFFSET
        FIELD_CNV_ERR = (STATUS & SEG.STATUS_CNV_ERR) >> SEG.STATUS_CNV_ERR_OFFSET
        FIELD_CHSW_PENDING = (STATUS & SEG.STATUS_CHSW_PENDING) >> SEG.STATUS_CHSW_PENDING_OFFSET
        FIELD_CHSW_BUSY = (STATUS & SEG.STATUS_CHSW_BUSY) >> SEG.STATUS_CHSW_BUSY_OFFSET
        FIELD_CPSW_PENDING = (STATUS & SEG.STATUS_CPSW_PENDING) >> SEG.STATUS_CPSW_PENDING_OFFSET
        FIELD_CPSW_BUSY = (STATUS & SEG.STATUS_CPSW_BUSY) >> SEG.STATUS_CPSW_BUSY_OFFSET
        FIELD_DAC0_BUSY = (STATUS & SEG.STATUS_DAC0_BUSY) >> SEG.STATUS_DAC0_BUSY_OFFSET
        FIELD_PMU_SPI_BUSY = (STATUS & SEG.STATUS_PMU_SPI_BUSY) >> SEG.STATUS_PMU_SPI_BUSY_OFFSET
        FIELD_MEASURE_BUSY = (STATUS & SEG.STATUS_MEASURE_BUSY) >> SEG.STATUS_MEASURE_BUSY_OFFSET
        FIELD_PLL_ERR = (STATUS & SEG.STATUS_PLL_ERR) >> SEG.STATUS_PLL_ERR_OFFSET

        return ['%9s%6s%6s%5s%4s%4s%4s%6s%9s%4s%5s%7s%15s%16s%8s%8s%12s%7s%9s%9s%9s%11s%9s%8s%13s%10s%13s%10s%10s%13s%13s%8s' % (ltoa(FIELD_CAP_DONE)[-1:],ltoa(FIELD_TGERR)[-1:],ltoa(FIELD_PSERR)[-1:],ltoa(FIELD_CFLG)[-1:],ltoa(FIELD_F3)[-1:],ltoa(FIELD_F2)[-1:],ltoa(FIELD_F1)[-1:],ltoa(FIELD_PDONE)[-1:],ltoa(FIELD_INIT_SEQ)[-1:],ltoa(FIELD_KAP)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_RUN_EN)[-1:],ltoa(FIELD_PE_CAL_UNF_OVF)[-1:],ltoa(FIELD_ADC_CAL_UNF_OVF)[-1:],ltoa(FIELD_PE_BUSY)[-1:],ltoa(FIELD_SS_PEND)[-1:],ltoa(FIELD_ADC_PD_BUSY)[-1:],ltoa(FIELD_ADC_PD)[-1:],ltoa(FIELD_TRIG_ERR)[-1:],ltoa(FIELD_DDR_INIT)[-1:],ltoa(FIELD_BIST_ERR)[-1:],ltoa(FIELD_DAC0_RFLAG)[-1:],ltoa(FIELD_DAC0_CLR)[-1:],ltoa(FIELD_CNV_ERR)[-1:],ltoa(FIELD_CHSW_PENDING)[-1:],ltoa(FIELD_CHSW_BUSY)[-1:],ltoa(FIELD_CPSW_PENDING)[-1:],ltoa(FIELD_CPSW_BUSY)[-1:],ltoa(FIELD_DAC0_BUSY)[-1:],ltoa(FIELD_PMU_SPI_BUSY)[-1:],ltoa(FIELD_MEASURE_BUSY)[-1:],ltoa(FIELD_PLL_ERR)[-1:])]

################################################################################
#
class TAGDELAY:

    @staticmethod
    def description():
        return ['%4s%7s' % ('TAG', 'DLY'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(TAGDELAY):

        FIELD_TAG = (TAGDELAY & CPIN.TAGDELAY_TAG) >> CPIN.TAGDELAY_TAG_OFFSET
        FIELD_DLY = (TAGDELAY & CPIN.TAGDELAY_DLY) >> CPIN.TAGDELAY_DLY_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_TAG)[-2:],ltoa(FIELD_DLY)[-6:])]

################################################################################
#
class TRIG_CNT:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(TRIG_CNT):

        FIELD_VAL = (TRIG_CNT & SEG.TRIG_CNT_VAL) >> SEG.TRIG_CNT_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class TRIG_DLY:

    @staticmethod
    def description():
        return ['%4s%5s' % ('EN', 'VAL'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(TRIG_DLY):

        FIELD_EN = (TRIG_DLY & SEG.TRIG_DLY_EN) >> SEG.TRIG_DLY_EN_OFFSET
        FIELD_VAL = (TRIG_DLY & SEG.TRIG_DLY_VAL) >> SEG.TRIG_DLY_VAL_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TRIG_SIZE:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(TRIG_SIZE):

        FIELD_VAL = (TRIG_SIZE & SEG.TRIG_SIZE_VAL) >> SEG.TRIG_SIZE_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

#################################################################################
registry['decoders']['generic']['ADCREF_SW']            = ADCREF_SW.description, ADCREF_SW.decode
registry['decoders']['generic']['ADC_CAL']              = ADC_CAL.description, ADC_CAL.decode
registry['decoders']['generic']['ADC_CAL_MODE']         = ADC_CAL_MODE.description, ADC_CAL_MODE.decode
registry['decoders']['generic']['ADC_CAL_P']            = ADC_CAL_P.description, ADC_CAL_P.decode
registry['decoders']['generic']['ADC_CFG']              = ADC_CFG.description, ADC_CFG.decode
registry['decoders']['generic']['ADC_RAW_DAT']          = ADC_RAW_DAT.description, ADC_RAW_DAT.decode
registry['decoders']['generic']['AVG_CNT']              = AVG_CNT.description, AVG_CNT.decode
registry['decoders']['generic']['AVG_SIZE']             = AVG_SIZE.description, AVG_SIZE.decode
registry['decoders']['generic']['CALBUS']               = CALBUS.description, CALBUS.decode
registry['decoders']['generic']['CHSW_CSR']             = CHSW_CSR.description, CHSW_CSR.decode
registry['decoders']['generic']['CHSW_PREV']            = CHSW_PREV.description, CHSW_PREV.decode
registry['decoders']['generic']['CHSW_STATE']           = CHSW_STATE.description, CHSW_STATE.decode
registry['decoders']['generic']['CH_ACC']               = CH_ACC.description, CH_ACC.decode
registry['decoders']['generic']['CH_ACC_P']             = CH_ACC_P.description, CH_ACC_P.decode
registry['decoders']['generic']['CKR_RST']              = CKR_RST.description, CKR_RST.decode
registry['decoders']['generic']['CNV_RESYNC_INT']       = CNV_RESYNC_INT.description, CNV_RESYNC_INT.decode
registry['decoders']['generic']['CONTROL']              = CONTROL.description, CONTROL.decode
registry['decoders']['generic']['CPSW_CSR']             = CPSW_CSR.description, CPSW_CSR.decode
registry['decoders']['generic']['CPSW_PREV0']           = CPSW_PREV0.description, CPSW_PREV0.decode
registry['decoders']['generic']['CPSW_PREV1']           = CPSW_PREV1.description, CPSW_PREV1.decode
registry['decoders']['generic']['CPSW_ST0']             = CPSW_ST0.description, CPSW_ST0.decode
registry['decoders']['generic']['CPSW_ST1']             = CPSW_ST1.description, CPSW_ST1.decode
registry['decoders']['generic']['CPSW_ST2']             = CPSW_ST2.description, CPSW_ST2.decode
registry['decoders']['generic']['CPSW_ST3']             = CPSW_ST3.description, CPSW_ST3.decode
registry['decoders']['generic']['DAC0_LVL']             = DAC0_LVL.description, DAC0_LVL.decode
registry['decoders']['generic']['DAC0_READ']            = DAC0_READ.description, DAC0_READ.decode
registry['decoders']['generic']['DAC0_STIME']           = DAC0_STIME.description, DAC0_STIME.decode
registry['decoders']['generic']['DCSYNC_CLK']           = DCSYNC_CLK.description, DCSYNC_CLK.decode
registry['decoders']['generic']['DCSYNC_CLK2']          = DCSYNC_CLK2.description, DCSYNC_CLK2.decode
registry['decoders']['generic']['DDRDAT']               = DDRDAT.description, DDRDAT.decode
registry['decoders']['generic']['DDRDAT_P']             = DDRDAT_P.description, DDRDAT_P.decode
registry['decoders']['generic']['EFAILRTD']             = EFAILRTD.description, EFAILRTD.decode
registry['decoders']['generic']['EFAILXP']              = EFAILXP.description, EFAILXP.decode
registry['decoders']['generic']['ELOGTRG']              = ELOGTRG.description, ELOGTRG.decode
registry['decoders']['generic']['ELTRG_HO']             = ELTRG_HO.description, ELTRG_HO.decode
registry['decoders']['generic']['EMSYNC_OP']            = EMSYNC_OP.description, EMSYNC_OP.decode
registry['decoders']['generic']['ERTC']                 = ERTC.description, ERTC.decode
registry['decoders']['generic']['ERXLOG']               = ERXLOG.description, ERXLOG.decode
registry['decoders']['generic']['ERXLOGFTR']            = ERXLOGFTR.description, ERXLOGFTR.decode
registry['decoders']['generic']['ERXLOG_P']             = ERXLOG_P.description, ERXLOG_P.decode
registry['decoders']['generic']['ERXLTMSK']             = ERXLTMSK.description, ERXLTMSK.decode
registry['decoders']['generic']['ERXLTRG']              = ERXLTRG.description, ERXLTRG.decode
registry['decoders']['generic']['ERX_CSR']              = ERX_CSR.description, ERX_CSR.decode
registry['decoders']['generic']['ERX_ECTR']             = ERX_ECTR.description, ERX_ECTR.decode
registry['decoders']['generic']['ERX_EDAT']             = ERX_EDAT.description, ERX_EDAT.decode
registry['decoders']['generic']['ERX_SOC']              = ERX_SOC.description, ERX_SOC.decode
registry['decoders']['generic']['ETFRCERR']             = ETFRCERR.description, ETFRCERR.decode
registry['decoders']['generic']['ETFRCXOR']             = ETFRCXOR.description, ETFRCXOR.decode
registry['decoders']['generic']['ETPRBS']               = ETPRBS.description, ETPRBS.decode
registry['decoders']['generic']['ETST_CSR']             = ETST_CSR.description, ETST_CSR.decode
registry['decoders']['generic']['ETXLOG']               = ETXLOG.description, ETXLOG.decode
registry['decoders']['generic']['ETXLOGFTR']            = ETXLOGFTR.description, ETXLOGFTR.decode
registry['decoders']['generic']['ETXLOG_P']             = ETXLOG_P.description, ETXLOG_P.decode
registry['decoders']['generic']['ETXLTMSK']             = ETXLTMSK.description, ETXLTMSK.decode
registry['decoders']['generic']['ETXLTRG']              = ETXLTRG.description, ETXLTRG.decode
registry['decoders']['generic']['ETX_CSR']              = ETX_CSR.description, ETX_CSR.decode
registry['decoders']['generic']['EV1DBG']               = EV1DBG.description, EV1DBG.decode
registry['decoders']['generic']['EV1FRMCTR']            = EV1FRMCTR.description, EV1FRMCTR.decode
registry['decoders']['generic']['EV2DBG']               = EV2DBG.description, EV2DBG.decode
registry['decoders']['generic']['EV2FRMCTR']            = EV2FRMCTR.description, EV2FRMCTR.decode
registry['decoders']['generic']['EV3DBG']               = EV3DBG.description, EV3DBG.decode
registry['decoders']['generic']['EV3FRMCTR']            = EV3FRMCTR.description, EV3FRMCTR.decode
registry['decoders']['generic']['EV4DBG']               = EV4DBG.description, EV4DBG.decode
registry['decoders']['generic']['EV4FRMCTR']            = EV4FRMCTR.description, EV4FRMCTR.decode
registry['decoders']['generic']['EVDONE_DBG']           = EVDONE_DBG.description, EVDONE_DBG.decode
registry['decoders']['generic']['EVFRM_DBG']            = EVFRM_DBG.description, EVFRM_DBG.decode
registry['decoders']['generic']['FPGA_REV']             = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['GLBPWRSEG1']           = GLBPWRSEG1.description, GLBPWRSEG1.decode
registry['decoders']['generic']['ILA_CSR']              = ILA_CSR.description, ILA_CSR.decode
registry['decoders']['generic']['ILA_DAT']              = ILA_DAT.description, ILA_DAT.decode
registry['decoders']['generic']['ILA_DAT_P']            = ILA_DAT_P.description, ILA_DAT_P.decode
registry['decoders']['generic']['ILA_TRG_HO']           = ILA_TRG_HO.description, ILA_TRG_HO.decode
registry['decoders']['generic']['ILA_TRG_LOC']          = ILA_TRG_LOC.description, ILA_TRG_LOC.decode
registry['decoders']['generic']['ILA_TRG_MSK']          = ILA_TRG_MSK.description, ILA_TRG_MSK.decode
registry['decoders']['generic']['ILA_TRG_VAL']          = ILA_TRG_VAL.description, ILA_TRG_VAL.decode
registry['decoders']['generic']['IPP_LOG_CMP0']         = IPP_LOG_CMP0.description, IPP_LOG_CMP0.decode
registry['decoders']['generic']['IPP_LOG_CMP1']         = IPP_LOG_CMP1.description, IPP_LOG_CMP1.decode
registry['decoders']['generic']['IPP_LOG_CMP2']         = IPP_LOG_CMP2.description, IPP_LOG_CMP2.decode
registry['decoders']['generic']['IPP_LOG_CMP3']         = IPP_LOG_CMP3.description, IPP_LOG_CMP3.decode
registry['decoders']['generic']['IPP_LOG_CSR']          = IPP_LOG_CSR.description, IPP_LOG_CSR.decode
registry['decoders']['generic']['IPP_LOG_FILT']         = IPP_LOG_FILT.description, IPP_LOG_FILT.decode
registry['decoders']['generic']['IPP_LOG_MSK0']         = IPP_LOG_MSK0.description, IPP_LOG_MSK0.decode
registry['decoders']['generic']['IPP_LOG_MSK1']         = IPP_LOG_MSK1.description, IPP_LOG_MSK1.decode
registry['decoders']['generic']['IPP_LOG_MSK2']         = IPP_LOG_MSK2.description, IPP_LOG_MSK2.decode
registry['decoders']['generic']['IPP_LOG_MSK3']         = IPP_LOG_MSK3.description, IPP_LOG_MSK3.decode
registry['decoders']['generic']['IPP_LOG_PTR']          = IPP_LOG_PTR.description, IPP_LOG_PTR.decode
registry['decoders']['generic']['IPP_LOG_RDAT']         = IPP_LOG_RDAT.description, IPP_LOG_RDAT.decode
registry['decoders']['generic']['IPP_PKT_ERR']          = IPP_PKT_ERR.description, IPP_PKT_ERR.decode
registry['decoders']['generic']['ITR_CTL']              = ITR_CTL.description, ITR_CTL.decode
registry['decoders']['generic']['MEASURE_CNT']          = MEASURE_CNT.description, MEASURE_CNT.decode
registry['decoders']['generic']['MEASURE_CSR']          = MEASURE_CSR.description, MEASURE_CSR.decode
registry['decoders']['generic']['MEASURE_SIZE']         = MEASURE_SIZE.description, MEASURE_SIZE.decode
registry['decoders']['generic']['MEMDAT']               = MEMDAT.description, MEMDAT.decode
registry['decoders']['generic']['MEMDAT_P']             = MEMDAT_P.description, MEMDAT_P.decode
registry['decoders']['generic']['MIR_CPUL']             = MIR_CPUL.description, MIR_CPUL.decode
registry['decoders']['generic']['MIR_CPUU']             = MIR_CPUU.description, MIR_CPUU.decode
registry['decoders']['generic']['OPA_LOG_CMP0']         = OPA_LOG_CMP0.description, OPA_LOG_CMP0.decode
registry['decoders']['generic']['OPA_LOG_CMP1']         = OPA_LOG_CMP1.description, OPA_LOG_CMP1.decode
registry['decoders']['generic']['OPA_LOG_CMP2']         = OPA_LOG_CMP2.description, OPA_LOG_CMP2.decode
registry['decoders']['generic']['OPA_LOG_CMP3']         = OPA_LOG_CMP3.description, OPA_LOG_CMP3.decode
registry['decoders']['generic']['OPA_LOG_CSR']          = OPA_LOG_CSR.description, OPA_LOG_CSR.decode
registry['decoders']['generic']['OPA_LOG_FILT']         = OPA_LOG_FILT.description, OPA_LOG_FILT.decode
registry['decoders']['generic']['OPA_LOG_MSK0']         = OPA_LOG_MSK0.description, OPA_LOG_MSK0.decode
registry['decoders']['generic']['OPA_LOG_MSK1']         = OPA_LOG_MSK1.description, OPA_LOG_MSK1.decode
registry['decoders']['generic']['OPA_LOG_MSK2']         = OPA_LOG_MSK2.description, OPA_LOG_MSK2.decode
registry['decoders']['generic']['OPA_LOG_MSK3']         = OPA_LOG_MSK3.description, OPA_LOG_MSK3.decode
registry['decoders']['generic']['OPA_LOG_PTR']          = OPA_LOG_PTR.description, OPA_LOG_PTR.decode
registry['decoders']['generic']['OPA_LOG_RDAT']         = OPA_LOG_RDAT.description, OPA_LOG_RDAT.decode
registry['decoders']['generic']['OPA_PKT_ERR']          = OPA_PKT_ERR.description, OPA_PKT_ERR.decode
registry['decoders']['generic']['PE_CAL']               = PE_CAL.description, PE_CAL.decode
registry['decoders']['generic']['PE_CAL_P']             = PE_CAL_P.description, PE_CAL_P.decode
registry['decoders']['generic']['PE_CMP_VOH_COR']       = PE_CMP_VOH_COR.description, PE_CMP_VOH_COR.decode
registry['decoders']['generic']['PE_CMP_VOH_REF']       = PE_CMP_VOH_REF.description, PE_CMP_VOH_REF.decode
registry['decoders']['generic']['PE_CMP_VOL_COR']       = PE_CMP_VOL_COR.description, PE_CMP_VOL_COR.decode
registry['decoders']['generic']['PE_CMP_VOL_REF']       = PE_CMP_VOL_REF.description, PE_CMP_VOL_REF.decode
registry['decoders']['generic']['PE_CSR']               = PE_CSR.description, PE_CSR.decode
registry['decoders']['generic']['PE_DEBUG1']            = PE_DEBUG1.description, PE_DEBUG1.decode
registry['decoders']['generic']['PE_DEBUG2']            = PE_DEBUG2.description, PE_DEBUG2.decode
registry['decoders']['generic']['PE_DEBUG3']            = PE_DEBUG3.description, PE_DEBUG3.decode
registry['decoders']['generic']['PE_DUT_CONNECT']       = PE_DUT_CONNECT.description, PE_DUT_CONNECT.decode
registry['decoders']['generic']['PE_FIH_COR']           = PE_FIH_COR.description, PE_FIH_COR.decode
registry['decoders']['generic']['PE_FIL_COR']           = PE_FIL_COR.description, PE_FIL_COR.decode
registry['decoders']['generic']['PE_FI_REF']            = PE_FI_REF.description, PE_FI_REF.decode
registry['decoders']['generic']['PE_FV0_STIME']         = PE_FV0_STIME.description, PE_FV0_STIME.decode
registry['decoders']['generic']['PE_FV0_STIME_P']       = PE_FV0_STIME_P.description, PE_FV0_STIME_P.decode
registry['decoders']['generic']['PE_FV_COR']            = PE_FV_COR.description, PE_FV_COR.decode
registry['decoders']['generic']['PE_FV_REF']            = PE_FV_REF.description, PE_FV_REF.decode
registry['decoders']['generic']['PE_HW_CFG']            = PE_HW_CFG.description, PE_HW_CFG.decode
registry['decoders']['generic']['PE_ICLAMPH_COR']       = PE_ICLAMPH_COR.description, PE_ICLAMPH_COR.decode
registry['decoders']['generic']['PE_ICLAMPL_COR']       = PE_ICLAMPL_COR.description, PE_ICLAMPL_COR.decode
registry['decoders']['generic']['PE_ICLAMP_REF']        = PE_ICLAMP_REF.description, PE_ICLAMP_REF.decode
registry['decoders']['generic']['PE_ISINK_COR']         = PE_ISINK_COR.description, PE_ISINK_COR.decode
registry['decoders']['generic']['PE_ISINK_REF']         = PE_ISINK_REF.description, PE_ISINK_REF.decode
registry['decoders']['generic']['PE_ISNK_COEFF_THRSH']  = PE_ISNK_COEFF_THRSH.description, PE_ISNK_COEFF_THRSH.decode
registry['decoders']['generic']['PE_ISNK_STIME']        = PE_ISNK_STIME.description, PE_ISNK_STIME.decode
registry['decoders']['generic']['PE_ISNK_STIME_P']      = PE_ISNK_STIME_P.description, PE_ISNK_STIME_P.decode
registry['decoders']['generic']['PE_ISOURCE_COR']       = PE_ISOURCE_COR.description, PE_ISOURCE_COR.decode
registry['decoders']['generic']['PE_ISOURCE_REF']       = PE_ISOURCE_REF.description, PE_ISOURCE_REF.decode
registry['decoders']['generic']['PE_ISRC_COEFF_THRSH']  = PE_ISRC_COEFF_THRSH.description, PE_ISRC_COEFF_THRSH.decode
registry['decoders']['generic']['PE_ISRC_STIME']        = PE_ISRC_STIME.description, PE_ISRC_STIME.decode
registry['decoders']['generic']['PE_ISRC_STIME_P']      = PE_ISRC_STIME_P.description, PE_ISRC_STIME_P.decode
registry['decoders']['generic']['PE_MSTR_DAC_LOOKUP']   = PE_MSTR_DAC_LOOKUP.description, PE_MSTR_DAC_LOOKUP.decode
registry['decoders']['generic']['PE_MSTR_DAC_LOOKUP_P'] = PE_MSTR_DAC_LOOKUP_P.description, PE_MSTR_DAC_LOOKUP_P.decode
registry['decoders']['generic']['PE_PMU_MEASURE']       = PE_PMU_MEASURE.description, PE_PMU_MEASURE.decode
registry['decoders']['generic']['PE_RLOAD']             = PE_RLOAD.description, PE_RLOAD.decode
registry['decoders']['generic']['PE_RLOADIH_COR']       = PE_RLOADIH_COR.description, PE_RLOADIH_COR.decode
registry['decoders']['generic']['PE_RLOADIL_COR']       = PE_RLOADIL_COR.description, PE_RLOADIL_COR.decode
registry['decoders']['generic']['PE_RLOADI_REF']        = PE_RLOADI_REF.description, PE_RLOADI_REF.decode
registry['decoders']['generic']['PE_RNG']               = PE_RNG.description, PE_RNG.decode
registry['decoders']['generic']['PE_SPI_CMD']           = PE_SPI_CMD.description, PE_SPI_CMD.decode
registry['decoders']['generic']['PE_SPI_RDAT']          = PE_SPI_RDAT.description, PE_SPI_RDAT.decode
registry['decoders']['generic']['PE_SPI_WDAT']          = PE_SPI_WDAT.description, PE_SPI_WDAT.decode
registry['decoders']['generic']['PE_STIME1']            = PE_STIME1.description, PE_STIME1.decode
registry['decoders']['generic']['PE_STIME_GND_DGS']     = PE_STIME_GND_DGS.description, PE_STIME_GND_DGS.decode
registry['decoders']['generic']['PE_VCH_COR']           = PE_VCH_COR.description, PE_VCH_COR.decode
registry['decoders']['generic']['PE_VCH_REF']           = PE_VCH_REF.description, PE_VCH_REF.decode
registry['decoders']['generic']['PE_VCL_COR']           = PE_VCL_COR.description, PE_VCL_COR.decode
registry['decoders']['generic']['PE_VCL_REF']           = PE_VCL_REF.description, PE_VCL_REF.decode
registry['decoders']['generic']['PE_VREF_COR']          = PE_VREF_COR.description, PE_VREF_COR.decode
registry['decoders']['generic']['PE_VREF_REF']          = PE_VREF_REF.description, PE_VREF_REF.decode
registry['decoders']['generic']['RTC']                  = RTC.description, RTC.decode
registry['decoders']['generic']['SAMPLE_INT']           = SAMPLE_INT.description, SAMPLE_INT.decode
registry['decoders']['generic']['SEG0STATS_MAXIOCTR']   = SEG0STATS_MAXIOCTR.description, SEG0STATS_MAXIOCTR.decode
registry['decoders']['generic']['SEG0_CTL']             = SEG0_CTL.description, SEG0_CTL.decode
registry['decoders']['generic']['SEG0_STATL']           = SEG0_STATL.description, SEG0_STATL.decode
registry['decoders']['generic']['SEG0_STATU']           = SEG0_STATU.description, SEG0_STATU.decode
registry['decoders']['generic']['SEG_DIAG']             = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SQR_BIST_CSR']         = SQR_BIST_CSR.description, SQR_BIST_CSR.decode
registry['decoders']['generic']['SQR_BIST_DPTH']        = SQR_BIST_DPTH.description, SQR_BIST_DPTH.decode
registry['decoders']['generic']['SQR_BIST_EADR']        = SQR_BIST_EADR.description, SQR_BIST_EADR.decode
registry['decoders']['generic']['SQR_BIST_EDAT']        = SQR_BIST_EDAT.description, SQR_BIST_EDAT.decode
registry['decoders']['generic']['SQR_CSR_ADR']          = SQR_CSR_ADR.description, SQR_CSR_ADR.decode
registry['decoders']['generic']['SQR_CSR_DAT']          = SQR_CSR_DAT.description, SQR_CSR_DAT.decode
registry['decoders']['generic']['SQR_ERR']              = SQR_ERR.description, SQR_ERR.decode
registry['decoders']['generic']['SQR_SG0_DPADR']        = SQR_SG0_DPADR.description, SQR_SG0_DPADR.decode
registry['decoders']['generic']['SQR_SG0_DPDAT']        = SQR_SG0_DPDAT.description, SQR_SG0_DPDAT.decode
registry['decoders']['generic']['STATUS']               = STATUS.description, STATUS.decode
registry['decoders']['generic']['TAGDELAY']             = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TRIG_CNT']             = TRIG_CNT.description, TRIG_CNT.decode
registry['decoders']['generic']['TRIG_DLY']             = TRIG_DLY.description, TRIG_DLY.decode
registry['decoders']['generic']['TRIG_SIZE']            = TRIG_SIZE.description, TRIG_SIZE.decode
