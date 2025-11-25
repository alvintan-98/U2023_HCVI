#!/usr/bin/python3
# Tue Mar  7 14:05:34 2023
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class ADCHSCSR:

    @staticmethod
    def description():
        return ['%4s' % ('RST',),'%4s' % ('---',)]

    @staticmethod
    def decode(ADCHSCSR):

        FIELD_RST = (ADCHSCSR & PRISM.ADCHSCSR_RST) >> PRISM.ADCHSCSR_RST_OFFSET

        return ['%4s' % (ltoa(FIELD_RST)[-1:])]

################################################################################
#
class ADCSPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%5s%8s%5s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'MODE', 'GLBL_OE', 'PORT', 'SPEED'),'%5s%4s%7s%7s%7s%5s%8s%5s%6s' % ('----', '---', '------', '------', '------', '----', '-------', '----', '-----')]

    @staticmethod
    def decode(ADCSPI_CSR):

        FIELD_BUSY = (ADCSPI_CSR & PRISM.ADCSPI_CSR_BUSY) >> PRISM.ADCSPI_CSR_BUSY_OFFSET
        FIELD_SM = (ADCSPI_CSR & PRISM.ADCSPI_CSR_SM) >> PRISM.ADCSPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (ADCSPI_CSR & PRISM.ADCSPI_CSR_RD_PTR) >> PRISM.ADCSPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (ADCSPI_CSR & PRISM.ADCSPI_CSR_RD_ERR) >> PRISM.ADCSPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (ADCSPI_CSR & PRISM.ADCSPI_CSR_WR_ERR) >> PRISM.ADCSPI_CSR_WR_ERR_OFFSET
        FIELD_MODE = (ADCSPI_CSR & PRISM.ADCSPI_CSR_MODE) >> PRISM.ADCSPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (ADCSPI_CSR & PRISM.ADCSPI_CSR_GLBL_OE) >> PRISM.ADCSPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (ADCSPI_CSR & PRISM.ADCSPI_CSR_PORT) >> PRISM.ADCSPI_CSR_PORT_OFFSET
        FIELD_SPEED = (ADCSPI_CSR & PRISM.ADCSPI_CSR_SPEED) >> PRISM.ADCSPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%5s%8s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class ADCSPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ADCSPI_RD):

        FIELD_DAT = (ADCSPI_RD & PRISM.ADCSPI_RD_DAT) >> PRISM.ADCSPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ADCSPI_RD_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ADCSPI_RD_DMA):

        FIELD_DAT = (ADCSPI_RD_DMA & PRISM.ADCSPI_RD_DMA_DAT) >> PRISM.ADCSPI_RD_DMA_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ADCSPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(ADCSPI_WR):

        FIELD_RD_RST = (ADCSPI_WR & PRISM.ADCSPI_WR_RD_RST) >> PRISM.ADCSPI_WR_RD_RST_OFFSET
        FIELD_CS = (ADCSPI_WR & PRISM.ADCSPI_WR_CS) >> PRISM.ADCSPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (ADCSPI_WR & PRISM.ADCSPI_WR_SHFT_CNT) >> PRISM.ADCSPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (ADCSPI_WR & PRISM.ADCSPI_WR_BYTE2) >> PRISM.ADCSPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (ADCSPI_WR & PRISM.ADCSPI_WR_BYTE1) >> PRISM.ADCSPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (ADCSPI_WR & PRISM.ADCSPI_WR_BYTE0) >> PRISM.ADCSPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class ADCTAP:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s' % ('LSDEC', 'LSINC', 'LSTAP', 'HSDEC', 'HSINC', 'HSTAP'),'%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(ADCTAP):

        FIELD_LSDEC = (ADCTAP & PRISM.ADCTAP_LSDEC) >> PRISM.ADCTAP_LSDEC_OFFSET
        FIELD_LSINC = (ADCTAP & PRISM.ADCTAP_LSINC) >> PRISM.ADCTAP_LSINC_OFFSET
        FIELD_LSTAP = (ADCTAP & PRISM.ADCTAP_LSTAP) >> PRISM.ADCTAP_LSTAP_OFFSET
        FIELD_HSDEC = (ADCTAP & PRISM.ADCTAP_HSDEC) >> PRISM.ADCTAP_HSDEC_OFFSET
        FIELD_HSINC = (ADCTAP & PRISM.ADCTAP_HSINC) >> PRISM.ADCTAP_HSINC_OFFSET
        FIELD_HSTAP = (ADCTAP & PRISM.ADCTAP_HSTAP) >> PRISM.ADCTAP_HSTAP_OFFSET

        return ['%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_LSDEC)[-1:],ltoa(FIELD_LSINC)[-1:],ltoa(FIELD_LSTAP)[-2:],ltoa(FIELD_HSDEC)[-1:],ltoa(FIELD_HSINC)[-1:],ltoa(FIELD_HSTAP)[-2:])]

################################################################################
#
class ADC_MAX:

    @staticmethod
    def description():
        return ['%8s%8s' % ('CH1_MAX', 'CH0_MAX'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(ADC_MAX):

        FIELD_CH1_MAX = (ADC_MAX & PRISM.ADC_MAX_CH1_MAX) >> PRISM.ADC_MAX_CH1_MAX_OFFSET
        FIELD_CH0_MAX = (ADC_MAX & PRISM.ADC_MAX_CH0_MAX) >> PRISM.ADC_MAX_CH0_MAX_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_CH1_MAX)[-4:],ltoa(FIELD_CH0_MAX)[-4:])]

################################################################################
#
class CAL_CSR:

    @staticmethod
    def description():
        return ['%16s%16s%16s%16s%20s%24s%24s%24s%6s%6s' % ('DIG_ADC_CAL_DIS', 'DIG_VCM_CAL_DIS', 'SRC_VOS_CAL_DIS', 'SRC_VCM_CAL_DIS', 'DIG_ADC_COR_UNF_OVF', 'DIG_VCM_DAC_COR_UNF_OVF', 'SRC_VOS_DAC_COR_UNF_OVF', 'SRC_VCM_DAC_COR_UNF_OVF', 'DBUSY', 'SBUSY'),'%16s%16s%16s%16s%20s%24s%24s%24s%6s%6s' % ('---------------', '---------------', '---------------', '---------------', '-------------------', '-----------------------', '-----------------------', '-----------------------', '-----', '-----')]

    @staticmethod
    def decode(CAL_CSR):

        FIELD_DIG_ADC_CAL_DIS = (CAL_CSR & PRISM.CAL_CSR_DIG_ADC_CAL_DIS) >> PRISM.CAL_CSR_DIG_ADC_CAL_DIS_OFFSET
        FIELD_DIG_VCM_CAL_DIS = (CAL_CSR & PRISM.CAL_CSR_DIG_VCM_CAL_DIS) >> PRISM.CAL_CSR_DIG_VCM_CAL_DIS_OFFSET
        FIELD_SRC_VOS_CAL_DIS = (CAL_CSR & PRISM.CAL_CSR_SRC_VOS_CAL_DIS) >> PRISM.CAL_CSR_SRC_VOS_CAL_DIS_OFFSET
        FIELD_SRC_VCM_CAL_DIS = (CAL_CSR & PRISM.CAL_CSR_SRC_VCM_CAL_DIS) >> PRISM.CAL_CSR_SRC_VCM_CAL_DIS_OFFSET
        FIELD_DIG_ADC_COR_UNF_OVF = (CAL_CSR & PRISM.CAL_CSR_DIG_ADC_COR_UNF_OVF) >> PRISM.CAL_CSR_DIG_ADC_COR_UNF_OVF_OFFSET
        FIELD_DIG_VCM_DAC_COR_UNF_OVF = (CAL_CSR & PRISM.CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF) >> PRISM.CAL_CSR_DIG_VCM_DAC_COR_UNF_OVF_OFFSET
        FIELD_SRC_VOS_DAC_COR_UNF_OVF = (CAL_CSR & PRISM.CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF) >> PRISM.CAL_CSR_SRC_VOS_DAC_COR_UNF_OVF_OFFSET
        FIELD_SRC_VCM_DAC_COR_UNF_OVF = (CAL_CSR & PRISM.CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF) >> PRISM.CAL_CSR_SRC_VCM_DAC_COR_UNF_OVF_OFFSET
        FIELD_DBUSY = (CAL_CSR & PRISM.CAL_CSR_DBUSY) >> PRISM.CAL_CSR_DBUSY_OFFSET
        FIELD_SBUSY = (CAL_CSR & PRISM.CAL_CSR_SBUSY) >> PRISM.CAL_CSR_SBUSY_OFFSET

        return ['%16s%16s%16s%16s%20s%24s%24s%24s%6s%6s' % (ltoa(FIELD_DIG_ADC_CAL_DIS)[-1:],ltoa(FIELD_DIG_VCM_CAL_DIS)[-1:],ltoa(FIELD_SRC_VOS_CAL_DIS)[-1:],ltoa(FIELD_SRC_VCM_CAL_DIS)[-1:],ltoa(FIELD_DIG_ADC_COR_UNF_OVF)[-1:],ltoa(FIELD_DIG_VCM_DAC_COR_UNF_OVF)[-1:],ltoa(FIELD_SRC_VOS_DAC_COR_UNF_OVF)[-1:],ltoa(FIELD_SRC_VCM_DAC_COR_UNF_OVF)[-1:],ltoa(FIELD_DBUSY)[-1:],ltoa(FIELD_SBUSY)[-1:])]

################################################################################
#
class CAL_REL:

    @staticmethod
    def description():
        return ['%5s%8s%7s%7s' % ('BUSY', 'UPD_INV', 'CAL_LO', 'CAL_HI'),'%5s%8s%7s%7s' % ('----', '-------', '------', '------')]

    @staticmethod
    def decode(CAL_REL):

        FIELD_BUSY = (CAL_REL & PRISM.CAL_REL_BUSY) >> PRISM.CAL_REL_BUSY_OFFSET
        FIELD_UPD_INV = (CAL_REL & PRISM.CAL_REL_UPD_INV) >> PRISM.CAL_REL_UPD_INV_OFFSET
        FIELD_CAL_LO = (CAL_REL & PRISM.CAL_REL_CAL_LO) >> PRISM.CAL_REL_CAL_LO_OFFSET
        FIELD_CAL_HI = (CAL_REL & PRISM.CAL_REL_CAL_HI) >> PRISM.CAL_REL_CAL_HI_OFFSET

        return ['%5s%8s%7s%7s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_CAL_LO)[-1:],ltoa(FIELD_CAL_HI)[-1:])]

################################################################################
#
class CPU:

    @staticmethod
    def description():
        return ['%10s%4s' % ('START_TRG', 'TRG'),'%10s%4s' % ('---------', '---')]

    @staticmethod
    def decode(CPU):

        FIELD_START_TRG = (CPU & PRISM.CPU_START_TRG) >> PRISM.CPU_START_TRG_OFFSET
        FIELD_TRG = (CPU & PRISM.CPU_TRG) >> PRISM.CPU_TRG_OFFSET

        return ['%10s%4s' % (ltoa(FIELD_START_TRG)[-1:],ltoa(FIELD_TRG)[-1:])]

################################################################################
#
class DBG_DIG_CONNECT:

    @staticmethod
    def description():
        return ['%13s%11s%11s' % ('DIG_TERM_BAL', 'DIG_TERM_N', 'DIG_TERM_P'),'%13s%11s%11s' % ('------------', '----------', '----------')]

    @staticmethod
    def decode(DBG_DIG_CONNECT):

        FIELD_DIG_TERM_BAL = (DBG_DIG_CONNECT & PRISM.DBG_DIG_CONNECT_DIG_TERM_BAL) >> PRISM.DBG_DIG_CONNECT_DIG_TERM_BAL_OFFSET
        FIELD_DIG_TERM_N = (DBG_DIG_CONNECT & PRISM.DBG_DIG_CONNECT_DIG_TERM_N) >> PRISM.DBG_DIG_CONNECT_DIG_TERM_N_OFFSET
        FIELD_DIG_TERM_P = (DBG_DIG_CONNECT & PRISM.DBG_DIG_CONNECT_DIG_TERM_P) >> PRISM.DBG_DIG_CONNECT_DIG_TERM_P_OFFSET

        return ['%13s%11s%11s' % (ltoa(FIELD_DIG_TERM_BAL)[-1:],ltoa(FIELD_DIG_TERM_N)[-1:],ltoa(FIELD_DIG_TERM_P)[-1:])]

################################################################################
#
class DBG_DIG_DAC_RD:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(DBG_DIG_DAC_RD):

        FIELD_VAL = (DBG_DIG_DAC_RD & PRISM.DBG_DIG_DAC_RD_VAL) >> PRISM.DBG_DIG_DAC_RD_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class DBG_DIG_DAC_WR:

    @staticmethod
    def description():
        return ['%7s' % ('DATA',),'%7s' % ('------',)]

    @staticmethod
    def decode(DBG_DIG_DAC_WR):

        FIELD_DATA = (DBG_DIG_DAC_WR & PRISM.DBG_DIG_DAC_WR_DATA) >> PRISM.DBG_DIG_DAC_WR_DATA_OFFSET

        return ['%7s' % (ltoa(FIELD_DATA)[-6:])]

################################################################################
#
class DBG_DUT_CONNECT_1:

    @staticmethod
    def description():
        return ['%12s%7s%8s%10s%10s%10s%7s%5s%7s%7s%10s%7s%5s%7s%7s' % ('DUT_VCM_ALT', 'MB_VCM', 'VCM_DAC', 'DUT_VCM_2', 'DUT_VCM_1', 'DUT_ALT_N', 'LOOP_N', 'MB_N', 'DUT_BN', 'DUT_AN', 'DUT_ALT_P', 'LOOP_P', 'MB_P', 'DUT_BP', 'DUT_AP'),'%12s%7s%8s%10s%10s%10s%7s%5s%7s%7s%10s%7s%5s%7s%7s' % ('-----------', '------', '-------', '---------', '---------', '---------', '------', '----', '------', '------', '---------', '------', '----', '------', '------')]

    @staticmethod
    def decode(DBG_DUT_CONNECT_1):

        FIELD_DUT_VCM_ALT = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_VCM_ALT) >> PRISM.DBG_DUT_CONNECT_1_DUT_VCM_ALT_OFFSET
        FIELD_MB_VCM = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_MB_VCM) >> PRISM.DBG_DUT_CONNECT_1_MB_VCM_OFFSET
        FIELD_VCM_DAC = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_VCM_DAC) >> PRISM.DBG_DUT_CONNECT_1_VCM_DAC_OFFSET
        FIELD_DUT_VCM_2 = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_VCM_2) >> PRISM.DBG_DUT_CONNECT_1_DUT_VCM_2_OFFSET
        FIELD_DUT_VCM_1 = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_VCM_1) >> PRISM.DBG_DUT_CONNECT_1_DUT_VCM_1_OFFSET
        FIELD_DUT_ALT_N = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_ALT_N) >> PRISM.DBG_DUT_CONNECT_1_DUT_ALT_N_OFFSET
        FIELD_LOOP_N = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_LOOP_N) >> PRISM.DBG_DUT_CONNECT_1_LOOP_N_OFFSET
        FIELD_MB_N = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_MB_N) >> PRISM.DBG_DUT_CONNECT_1_MB_N_OFFSET
        FIELD_DUT_BN = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_BN) >> PRISM.DBG_DUT_CONNECT_1_DUT_BN_OFFSET
        FIELD_DUT_AN = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_AN) >> PRISM.DBG_DUT_CONNECT_1_DUT_AN_OFFSET
        FIELD_DUT_ALT_P = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_ALT_P) >> PRISM.DBG_DUT_CONNECT_1_DUT_ALT_P_OFFSET
        FIELD_LOOP_P = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_LOOP_P) >> PRISM.DBG_DUT_CONNECT_1_LOOP_P_OFFSET
        FIELD_MB_P = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_MB_P) >> PRISM.DBG_DUT_CONNECT_1_MB_P_OFFSET
        FIELD_DUT_BP = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_BP) >> PRISM.DBG_DUT_CONNECT_1_DUT_BP_OFFSET
        FIELD_DUT_AP = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_AP) >> PRISM.DBG_DUT_CONNECT_1_DUT_AP_OFFSET

        return ['%12s%7s%8s%10s%10s%10s%7s%5s%7s%7s%10s%7s%5s%7s%7s' % (ltoa(FIELD_DUT_VCM_ALT)[-1:],ltoa(FIELD_MB_VCM)[-1:],ltoa(FIELD_VCM_DAC)[-1:],ltoa(FIELD_DUT_VCM_2)[-1:],ltoa(FIELD_DUT_VCM_1)[-1:],ltoa(FIELD_DUT_ALT_N)[-1:],ltoa(FIELD_LOOP_N)[-1:],ltoa(FIELD_MB_N)[-1:],ltoa(FIELD_DUT_BN)[-1:],ltoa(FIELD_DUT_AN)[-1:],ltoa(FIELD_DUT_ALT_P)[-1:],ltoa(FIELD_LOOP_P)[-1:],ltoa(FIELD_MB_P)[-1:],ltoa(FIELD_DUT_BP)[-1:],ltoa(FIELD_DUT_AP)[-1:])]

################################################################################
#
class DBG_DUT_CONNECT_2:

    @staticmethod
    def description():
        return ['%7s%7s' % ('SAFE_N', 'SAFE_P'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(DBG_DUT_CONNECT_2):

        FIELD_SAFE_N = (DBG_DUT_CONNECT_2 & PRISM.DBG_DUT_CONNECT_2_SAFE_N) >> PRISM.DBG_DUT_CONNECT_2_SAFE_N_OFFSET
        FIELD_SAFE_P = (DBG_DUT_CONNECT_2 & PRISM.DBG_DUT_CONNECT_2_SAFE_P) >> PRISM.DBG_DUT_CONNECT_2_SAFE_P_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_SAFE_N)[-1:],ltoa(FIELD_SAFE_P)[-1:])]

################################################################################
#
class DBG_SRC_DAC_RD:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(DBG_SRC_DAC_RD):

        FIELD_VAL = (DBG_SRC_DAC_RD & PRISM.DBG_SRC_DAC_RD_VAL) >> PRISM.DBG_SRC_DAC_RD_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class DBG_SRC_DAC_WR:

    @staticmethod
    def description():
        return ['%7s' % ('DATA',),'%7s' % ('------',)]

    @staticmethod
    def decode(DBG_SRC_DAC_WR):

        FIELD_DATA = (DBG_SRC_DAC_WR & PRISM.DBG_SRC_DAC_WR_DATA) >> PRISM.DBG_SRC_DAC_WR_DATA_OFFSET

        return ['%7s' % (ltoa(FIELD_DATA)[-6:])]

################################################################################
#
class DBG_SRC_DDS_CFR1:

    @staticmethod
    def description():
        return ['%7s%14s%16s%19s%17s%13s%9s%20s%18s%16s%14s%9s%11s%9s%12s%12s%15s%16s%12s%13s%10s' % ('RAM_EN', 'RAM_PLBK_DEST', 'MANUAL_OSK_CTRL', 'INV_SINC_FILTER_EN', 'INT_PROFILE_CTRL', 'SEL_DDS_SINE', 'LOAD_LRR', 'AUTOCLR_DIG_RMP_ACC', 'AUTOCLR_PHASE_ACC', 'CLR_DIG_RMP_ACC', 'CLR_PHASE_ACC', 'LOAD_ARR', 'OSK_ENABLE', 'AUTO_OSK', 'DIG_PWR_DWN', 'DAC_PWR_DWN', 'REFCLK_PWR_DWN', 'AUX_DAC_PWR_DWN', 'EXT_PWR_DWN', 'SDIO_IN_ONLY', 'LSB_FIRST'),'%7s%14s%16s%19s%17s%13s%9s%20s%18s%16s%14s%9s%11s%9s%12s%12s%15s%16s%12s%13s%10s' % ('------', '-------------', '---------------', '------------------', '----------------', '------------', '--------', '-------------------', '-----------------', '---------------', '-------------', '--------', '----------', '--------', '-----------', '-----------', '--------------', '---------------', '-----------', '------------', '---------')]

    @staticmethod
    def decode(DBG_SRC_DDS_CFR1):

        FIELD_RAM_EN = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_RAM_EN) >> PRISM.DBG_SRC_DDS_CFR1_RAM_EN_OFFSET
        FIELD_RAM_PLBK_DEST = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_RAM_PLBK_DEST) >> PRISM.DBG_SRC_DDS_CFR1_RAM_PLBK_DEST_OFFSET
        FIELD_MANUAL_OSK_CTRL = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_MANUAL_OSK_CTRL) >> PRISM.DBG_SRC_DDS_CFR1_MANUAL_OSK_CTRL_OFFSET
        FIELD_INV_SINC_FILTER_EN = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_INV_SINC_FILTER_EN) >> PRISM.DBG_SRC_DDS_CFR1_INV_SINC_FILTER_EN_OFFSET
        FIELD_INT_PROFILE_CTRL = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_INT_PROFILE_CTRL) >> PRISM.DBG_SRC_DDS_CFR1_INT_PROFILE_CTRL_OFFSET
        FIELD_SEL_DDS_SINE = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_SEL_DDS_SINE) >> PRISM.DBG_SRC_DDS_CFR1_SEL_DDS_SINE_OFFSET
        FIELD_LOAD_LRR = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_LOAD_LRR) >> PRISM.DBG_SRC_DDS_CFR1_LOAD_LRR_OFFSET
        FIELD_AUTOCLR_DIG_RMP_ACC = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_AUTOCLR_DIG_RMP_ACC) >> PRISM.DBG_SRC_DDS_CFR1_AUTOCLR_DIG_RMP_ACC_OFFSET
        FIELD_AUTOCLR_PHASE_ACC = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_AUTOCLR_PHASE_ACC) >> PRISM.DBG_SRC_DDS_CFR1_AUTOCLR_PHASE_ACC_OFFSET
        FIELD_CLR_DIG_RMP_ACC = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_CLR_DIG_RMP_ACC) >> PRISM.DBG_SRC_DDS_CFR1_CLR_DIG_RMP_ACC_OFFSET
        FIELD_CLR_PHASE_ACC = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_CLR_PHASE_ACC) >> PRISM.DBG_SRC_DDS_CFR1_CLR_PHASE_ACC_OFFSET
        FIELD_LOAD_ARR = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_LOAD_ARR) >> PRISM.DBG_SRC_DDS_CFR1_LOAD_ARR_OFFSET
        FIELD_OSK_ENABLE = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_OSK_ENABLE) >> PRISM.DBG_SRC_DDS_CFR1_OSK_ENABLE_OFFSET
        FIELD_AUTO_OSK = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_AUTO_OSK) >> PRISM.DBG_SRC_DDS_CFR1_AUTO_OSK_OFFSET
        FIELD_DIG_PWR_DWN = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_DIG_PWR_DWN) >> PRISM.DBG_SRC_DDS_CFR1_DIG_PWR_DWN_OFFSET
        FIELD_DAC_PWR_DWN = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_DAC_PWR_DWN) >> PRISM.DBG_SRC_DDS_CFR1_DAC_PWR_DWN_OFFSET
        FIELD_REFCLK_PWR_DWN = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_REFCLK_PWR_DWN) >> PRISM.DBG_SRC_DDS_CFR1_REFCLK_PWR_DWN_OFFSET
        FIELD_AUX_DAC_PWR_DWN = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_AUX_DAC_PWR_DWN) >> PRISM.DBG_SRC_DDS_CFR1_AUX_DAC_PWR_DWN_OFFSET
        FIELD_EXT_PWR_DWN = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_EXT_PWR_DWN) >> PRISM.DBG_SRC_DDS_CFR1_EXT_PWR_DWN_OFFSET
        FIELD_SDIO_IN_ONLY = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_SDIO_IN_ONLY) >> PRISM.DBG_SRC_DDS_CFR1_SDIO_IN_ONLY_OFFSET
        FIELD_LSB_FIRST = (DBG_SRC_DDS_CFR1 & PRISM.DBG_SRC_DDS_CFR1_LSB_FIRST) >> PRISM.DBG_SRC_DDS_CFR1_LSB_FIRST_OFFSET

        return ['%7s%14s%16s%19s%17s%13s%9s%20s%18s%16s%14s%9s%11s%9s%12s%12s%15s%16s%12s%13s%10s' % (ltoa(FIELD_RAM_EN)[-1:],ltoa(FIELD_RAM_PLBK_DEST)[-1:],ltoa(FIELD_MANUAL_OSK_CTRL)[-1:],ltoa(FIELD_INV_SINC_FILTER_EN)[-1:],ltoa(FIELD_INT_PROFILE_CTRL)[-1:],ltoa(FIELD_SEL_DDS_SINE)[-1:],ltoa(FIELD_LOAD_LRR)[-1:],ltoa(FIELD_AUTOCLR_DIG_RMP_ACC)[-1:],ltoa(FIELD_AUTOCLR_PHASE_ACC)[-1:],ltoa(FIELD_CLR_DIG_RMP_ACC)[-1:],ltoa(FIELD_CLR_PHASE_ACC)[-1:],ltoa(FIELD_LOAD_ARR)[-1:],ltoa(FIELD_OSK_ENABLE)[-1:],ltoa(FIELD_AUTO_OSK)[-1:],ltoa(FIELD_DIG_PWR_DWN)[-1:],ltoa(FIELD_DAC_PWR_DWN)[-1:],ltoa(FIELD_REFCLK_PWR_DWN)[-1:],ltoa(FIELD_AUX_DAC_PWR_DWN)[-1:],ltoa(FIELD_EXT_PWR_DWN)[-1:],ltoa(FIELD_SDIO_IN_ONLY)[-1:],ltoa(FIELD_LSB_FIRST)[-1:])]

################################################################################
#
class DBG_SRC_DDS_CFR2:

    @staticmethod
    def description():
        return ['%19s%21s%12s%18s%16s%22s%21s%13s%15s%9s%10s%14s%16s%20s%20s%17s%8s' % ('AMPLITUDE_SCALE_EN', 'INT_IO_UPDATE_ACTIVE', 'SYNC_CLK_EN', 'DIGITAL_RAMP_DEST', 'DIGITAL_RAMP_EN', 'DIG_RAMP_NODWELL_HIGH', 'DIG_RAMP_NODWELL_LOW', 'READ_EFF_FTW', 'IO_UPDATE_RATE', 'PDCLK_EN', 'PDCLK_INV', 'TX_ENABLE_INV', 'MTCH_LATENCY_EN', 'DATA_ASMBLR_HLD_VAL', 'SYNC_TIMING_VAL_DIS', 'PARALLEL_PORT_EN', 'FM_GAIN'),'%19s%21s%12s%18s%16s%22s%21s%13s%15s%9s%10s%14s%16s%20s%20s%17s%8s' % ('------------------', '--------------------', '-----------', '-----------------', '---------------', '---------------------', '--------------------', '------------', '--------------', '--------', '---------', '-------------', '---------------', '-------------------', '-------------------', '----------------', '-------')]

    @staticmethod
    def decode(DBG_SRC_DDS_CFR2):

        FIELD_AMPLITUDE_SCALE_EN = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_AMPLITUDE_SCALE_EN) >> PRISM.DBG_SRC_DDS_CFR2_AMPLITUDE_SCALE_EN_OFFSET
        FIELD_INT_IO_UPDATE_ACTIVE = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_INT_IO_UPDATE_ACTIVE) >> PRISM.DBG_SRC_DDS_CFR2_INT_IO_UPDATE_ACTIVE_OFFSET
        FIELD_SYNC_CLK_EN = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_SYNC_CLK_EN) >> PRISM.DBG_SRC_DDS_CFR2_SYNC_CLK_EN_OFFSET
        FIELD_DIGITAL_RAMP_DEST = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_DIGITAL_RAMP_DEST) >> PRISM.DBG_SRC_DDS_CFR2_DIGITAL_RAMP_DEST_OFFSET
        FIELD_DIGITAL_RAMP_EN = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_DIGITAL_RAMP_EN) >> PRISM.DBG_SRC_DDS_CFR2_DIGITAL_RAMP_EN_OFFSET
        FIELD_DIG_RAMP_NODWELL_HIGH = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_DIG_RAMP_NODWELL_HIGH) >> PRISM.DBG_SRC_DDS_CFR2_DIG_RAMP_NODWELL_HIGH_OFFSET
        FIELD_DIG_RAMP_NODWELL_LOW = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_DIG_RAMP_NODWELL_LOW) >> PRISM.DBG_SRC_DDS_CFR2_DIG_RAMP_NODWELL_LOW_OFFSET
        FIELD_READ_EFF_FTW = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_READ_EFF_FTW) >> PRISM.DBG_SRC_DDS_CFR2_READ_EFF_FTW_OFFSET
        FIELD_IO_UPDATE_RATE = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_IO_UPDATE_RATE) >> PRISM.DBG_SRC_DDS_CFR2_IO_UPDATE_RATE_OFFSET
        FIELD_PDCLK_EN = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_PDCLK_EN) >> PRISM.DBG_SRC_DDS_CFR2_PDCLK_EN_OFFSET
        FIELD_PDCLK_INV = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_PDCLK_INV) >> PRISM.DBG_SRC_DDS_CFR2_PDCLK_INV_OFFSET
        FIELD_TX_ENABLE_INV = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_TX_ENABLE_INV) >> PRISM.DBG_SRC_DDS_CFR2_TX_ENABLE_INV_OFFSET
        FIELD_MTCH_LATENCY_EN = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_MTCH_LATENCY_EN) >> PRISM.DBG_SRC_DDS_CFR2_MTCH_LATENCY_EN_OFFSET
        FIELD_DATA_ASMBLR_HLD_VAL = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_DATA_ASMBLR_HLD_VAL) >> PRISM.DBG_SRC_DDS_CFR2_DATA_ASMBLR_HLD_VAL_OFFSET
        FIELD_SYNC_TIMING_VAL_DIS = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_SYNC_TIMING_VAL_DIS) >> PRISM.DBG_SRC_DDS_CFR2_SYNC_TIMING_VAL_DIS_OFFSET
        FIELD_PARALLEL_PORT_EN = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_PARALLEL_PORT_EN) >> PRISM.DBG_SRC_DDS_CFR2_PARALLEL_PORT_EN_OFFSET
        FIELD_FM_GAIN = (DBG_SRC_DDS_CFR2 & PRISM.DBG_SRC_DDS_CFR2_FM_GAIN) >> PRISM.DBG_SRC_DDS_CFR2_FM_GAIN_OFFSET

        return ['%19s%21s%12s%18s%16s%22s%21s%13s%15s%9s%10s%14s%16s%20s%20s%17s%8s' % (ltoa(FIELD_AMPLITUDE_SCALE_EN)[-1:],ltoa(FIELD_INT_IO_UPDATE_ACTIVE)[-1:],ltoa(FIELD_SYNC_CLK_EN)[-1:],ltoa(FIELD_DIGITAL_RAMP_DEST)[-1:],ltoa(FIELD_DIGITAL_RAMP_EN)[-1:],ltoa(FIELD_DIG_RAMP_NODWELL_HIGH)[-1:],ltoa(FIELD_DIG_RAMP_NODWELL_LOW)[-1:],ltoa(FIELD_READ_EFF_FTW)[-1:],ltoa(FIELD_IO_UPDATE_RATE)[-1:],ltoa(FIELD_PDCLK_EN)[-1:],ltoa(FIELD_PDCLK_INV)[-1:],ltoa(FIELD_TX_ENABLE_INV)[-1:],ltoa(FIELD_MTCH_LATENCY_EN)[-1:],ltoa(FIELD_DATA_ASMBLR_HLD_VAL)[-1:],ltoa(FIELD_SYNC_TIMING_VAL_DIS)[-1:],ltoa(FIELD_PARALLEL_PORT_EN)[-1:],ltoa(FIELD_FM_GAIN)[-1:])]

################################################################################
#
class DBG_SRC_DDS_CFR3:

    @staticmethod
    def description():
        return ['%5s%8s%4s%18s%16s%8s%7s%4s' % ('DRV0', 'VCO_SEL', 'ICP', 'REFCLK_DIV_BYPASS', 'REFCLK_DIV_RSTB', 'PFD_RST', 'PLL_EN', 'N'),'%5s%8s%4s%18s%16s%8s%7s%4s' % ('----', '-------', '---', '-----------------', '---------------', '-------', '------', '---')]

    @staticmethod
    def decode(DBG_SRC_DDS_CFR3):

        FIELD_DRV0 = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_DRV0) >> PRISM.DBG_SRC_DDS_CFR3_DRV0_OFFSET
        FIELD_VCO_SEL = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_VCO_SEL) >> PRISM.DBG_SRC_DDS_CFR3_VCO_SEL_OFFSET
        FIELD_ICP = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_ICP) >> PRISM.DBG_SRC_DDS_CFR3_ICP_OFFSET
        FIELD_REFCLK_DIV_BYPASS = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_REFCLK_DIV_BYPASS) >> PRISM.DBG_SRC_DDS_CFR3_REFCLK_DIV_BYPASS_OFFSET
        FIELD_REFCLK_DIV_RSTB = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_REFCLK_DIV_RSTB) >> PRISM.DBG_SRC_DDS_CFR3_REFCLK_DIV_RSTB_OFFSET
        FIELD_PFD_RST = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_PFD_RST) >> PRISM.DBG_SRC_DDS_CFR3_PFD_RST_OFFSET
        FIELD_PLL_EN = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_PLL_EN) >> PRISM.DBG_SRC_DDS_CFR3_PLL_EN_OFFSET
        FIELD_N = (DBG_SRC_DDS_CFR3 & PRISM.DBG_SRC_DDS_CFR3_N) >> PRISM.DBG_SRC_DDS_CFR3_N_OFFSET

        return ['%5s%8s%4s%18s%16s%8s%7s%4s' % (ltoa(FIELD_DRV0)[-1:],ltoa(FIELD_VCO_SEL)[-1:],ltoa(FIELD_ICP)[-1:],ltoa(FIELD_REFCLK_DIV_BYPASS)[-1:],ltoa(FIELD_REFCLK_DIV_RSTB)[-1:],ltoa(FIELD_PFD_RST)[-1:],ltoa(FIELD_PLL_EN)[-1:],ltoa(FIELD_N)[-2:])]

################################################################################
#
class DBG_SRC_DDS_RDATA_H:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SRC_DDS_RDATA_H):

        FIELD_DATA = (DBG_SRC_DDS_RDATA_H & PRISM.DBG_SRC_DDS_RDATA_H_DATA) >> PRISM.DBG_SRC_DDS_RDATA_H_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DBG_SRC_DDS_RDATA_L:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SRC_DDS_RDATA_L):

        FIELD_DATA = (DBG_SRC_DDS_RDATA_L & PRISM.DBG_SRC_DDS_RDATA_L_DATA) >> PRISM.DBG_SRC_DDS_RDATA_L_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DBG_SRC_DDS_SIO_CTRL:

    @staticmethod
    def description():
        return ['%18s%5s%14s%10s%11s%9s%10s%5s%5s' % ('START_RW_XFER_ERR', 'BUSY', 'START_RW_XFER', 'IO_UPDATE', 'MSTR_RESET', 'IO_RESET', 'NUM_BYTES', 'RW_N', 'ADDR'),'%18s%5s%14s%10s%11s%9s%10s%5s%5s' % ('-----------------', '----', '-------------', '---------', '----------', '--------', '---------', '----', '----')]

    @staticmethod
    def decode(DBG_SRC_DDS_SIO_CTRL):

        FIELD_START_RW_XFER_ERR = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_START_RW_XFER_ERR) >> PRISM.DBG_SRC_DDS_SIO_CTRL_START_RW_XFER_ERR_OFFSET
        FIELD_BUSY = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_BUSY) >> PRISM.DBG_SRC_DDS_SIO_CTRL_BUSY_OFFSET
        FIELD_START_RW_XFER = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_START_RW_XFER) >> PRISM.DBG_SRC_DDS_SIO_CTRL_START_RW_XFER_OFFSET
        FIELD_IO_UPDATE = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_IO_UPDATE) >> PRISM.DBG_SRC_DDS_SIO_CTRL_IO_UPDATE_OFFSET
        FIELD_MSTR_RESET = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_MSTR_RESET) >> PRISM.DBG_SRC_DDS_SIO_CTRL_MSTR_RESET_OFFSET
        FIELD_IO_RESET = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_IO_RESET) >> PRISM.DBG_SRC_DDS_SIO_CTRL_IO_RESET_OFFSET
        FIELD_NUM_BYTES = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_NUM_BYTES) >> PRISM.DBG_SRC_DDS_SIO_CTRL_NUM_BYTES_OFFSET
        FIELD_RW_N = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_RW_N) >> PRISM.DBG_SRC_DDS_SIO_CTRL_RW_N_OFFSET
        FIELD_ADDR = (DBG_SRC_DDS_SIO_CTRL & PRISM.DBG_SRC_DDS_SIO_CTRL_ADDR) >> PRISM.DBG_SRC_DDS_SIO_CTRL_ADDR_OFFSET

        return ['%18s%5s%14s%10s%11s%9s%10s%5s%5s' % (ltoa(FIELD_START_RW_XFER_ERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_START_RW_XFER)[-1:],ltoa(FIELD_IO_UPDATE)[-1:],ltoa(FIELD_MSTR_RESET)[-1:],ltoa(FIELD_IO_RESET)[-1:],ltoa(FIELD_NUM_BYTES)[-1:],ltoa(FIELD_RW_N)[-1:],ltoa(FIELD_ADDR)[-2:])]

################################################################################
#
class DBG_SRC_DDS_WDATA_H:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SRC_DDS_WDATA_H):

        FIELD_DATA = (DBG_SRC_DDS_WDATA_H & PRISM.DBG_SRC_DDS_WDATA_H_DATA) >> PRISM.DBG_SRC_DDS_WDATA_H_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DBG_SRC_DDS_WDATA_L:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_SRC_DDS_WDATA_L):

        FIELD_DATA = (DBG_SRC_DDS_WDATA_L & PRISM.DBG_SRC_DDS_WDATA_L_DATA) >> PRISM.DBG_SRC_DDS_WDATA_L_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DDC_DEBUG:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDC_DEBUG):

        FIELD_DAT = (DDC_DEBUG & PRISM.DDC_DEBUG_DAT) >> PRISM.DDC_DEBUG_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDR_BIST_CSR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%6s' % ('EDAT_PTR', 'ERR', 'DAT_SEL', 'START'),'%9s%4s%8s%6s' % ('--------', '---', '-------', '-----')]

    @staticmethod
    def decode(DDR_BIST_CSR):

        FIELD_EDAT_PTR = (DDR_BIST_CSR & PRISM.DDR_BIST_CSR_EDAT_PTR) >> PRISM.DDR_BIST_CSR_EDAT_PTR_OFFSET
        FIELD_ERR = (DDR_BIST_CSR & PRISM.DDR_BIST_CSR_ERR) >> PRISM.DDR_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (DDR_BIST_CSR & PRISM.DDR_BIST_CSR_DAT_SEL) >> PRISM.DDR_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (DDR_BIST_CSR & PRISM.DDR_BIST_CSR_START) >> PRISM.DDR_BIST_CSR_START_OFFSET

        return ['%9s%4s%8s%6s' % (ltoa(FIELD_EDAT_PTR)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class DDR_BIST_DPTH:

    @staticmethod
    def description():
        return ['%9s' % ('DEPTH',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_DPTH):

        FIELD_DEPTH = (DDR_BIST_DPTH & PRISM.DDR_BIST_DPTH_DEPTH) >> PRISM.DDR_BIST_DPTH_DEPTH_OFFSET

        return ['%9s' % (ltoa(FIELD_DEPTH)[-8:])]

################################################################################
#
class DDR_BIST_EADR:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_EADR):

        FIELD_ADDR = (DDR_BIST_EADR & PRISM.DDR_BIST_EADR_ADDR) >> PRISM.DDR_BIST_EADR_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class DDR_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_EDAT):

        FIELD_BITS = (DDR_BIST_EDAT & PRISM.DDR_BIST_EDAT_BITS) >> PRISM.DDR_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class DDSCSR:

    @staticmethod
    def description():
        return ['%5s%4s' % ('BSYM', 'RST'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(DDSCSR):

        FIELD_BSYM = (DDSCSR & PRISM.DDSCSR_BSYM) >> PRISM.DDSCSR_BSYM_OFFSET
        FIELD_RST = (DDSCSR & PRISM.DDSCSR_RST) >> PRISM.DDSCSR_RST_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_BSYM)[-1:],ltoa(FIELD_RST)[-1:])]

################################################################################
#
class DDSDAT0:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDSDAT0):

        FIELD_DAT = (DDSDAT0 & PRISM.DDSDAT0_DAT) >> PRISM.DDSDAT0_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDSDAT1:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDSDAT1):

        FIELD_DAT = (DDSDAT1 & PRISM.DDSDAT1_DAT) >> PRISM.DDSDAT1_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDSINST:

    @staticmethod
    def description():
        return ['%4s%5s' % ('RW', 'INST'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(DDSINST):

        FIELD_RW = (DDSINST & PRISM.DDSINST_RW) >> PRISM.DDSINST_RW_OFFSET
        FIELD_INST = (DDSINST & PRISM.DDSINST_INST) >> PRISM.DDSINST_INST_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_RW)[-1:],ltoa(FIELD_INST)[-2:])]

################################################################################
#
class DDSSW:

    @staticmethod
    def description():
        return ['%4s' % ('SW',),'%4s' % ('---',)]

    @staticmethod
    def decode(DDSSW):

        FIELD_SW = (DDSSW & PRISM.DDSSW_SW) >> PRISM.DDSSW_SW_OFFSET

        return ['%4s' % (ltoa(FIELD_SW)[-3:])]

################################################################################
#
class DDS_DEL:

    @staticmethod
    def description():
        return ['%5s' % ('DEL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DDS_DEL):

        FIELD_DEL = (DDS_DEL & PRISM.DDS_DEL_DEL) >> PRISM.DDS_DEL_DEL_OFFSET

        return ['%5s' % (ltoa(FIELD_DEL)[-4:])]

################################################################################
#
class DIG_ADC_CAL:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_ADC_CAL):

        FIELD_DATA = (DIG_ADC_CAL & PRISM.DIG_ADC_CAL_DATA) >> PRISM.DIG_ADC_CAL_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DIG_ADC_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_ADC_CAL_P):

        FIELD_ADR = (DIG_ADC_CAL_P & PRISM.DIG_ADC_CAL_P_ADR) >> PRISM.DIG_ADC_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class DIG_DAC_STIME:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_DAC_STIME):

        FIELD_VAL = (DIG_DAC_STIME & PRISM.DIG_DAC_STIME_VAL) >> PRISM.DIG_DAC_STIME_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class DIG_REL:

    @staticmethod
    def description():
        return ['%5s%8s%8s%5s%9s' % ('BUSY', 'UPD_INV', 'VCM_BAL', 'TERM', 'GAIN_CTL'),'%5s%8s%8s%5s%9s' % ('----', '-------', '-------', '----', '--------')]

    @staticmethod
    def decode(DIG_REL):

        FIELD_BUSY = (DIG_REL & PRISM.DIG_REL_BUSY) >> PRISM.DIG_REL_BUSY_OFFSET
        FIELD_UPD_INV = (DIG_REL & PRISM.DIG_REL_UPD_INV) >> PRISM.DIG_REL_UPD_INV_OFFSET
        FIELD_VCM_BAL = (DIG_REL & PRISM.DIG_REL_VCM_BAL) >> PRISM.DIG_REL_VCM_BAL_OFFSET
        FIELD_TERM = (DIG_REL & PRISM.DIG_REL_TERM) >> PRISM.DIG_REL_TERM_OFFSET
        FIELD_GAIN_CTL = (DIG_REL & PRISM.DIG_REL_GAIN_CTL) >> PRISM.DIG_REL_GAIN_CTL_OFFSET

        return ['%5s%8s%8s%5s%9s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_VCM_BAL)[-1:],ltoa(FIELD_TERM)[-1:],ltoa(FIELD_GAIN_CTL)[-1:])]

################################################################################
#
class DIG_VCM_CAL:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_VCM_CAL):

        FIELD_DATA = (DIG_VCM_CAL & PRISM.DIG_VCM_CAL_DATA) >> PRISM.DIG_VCM_CAL_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DIG_VCM_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_VCM_CAL_P):

        FIELD_ADR = (DIG_VCM_CAL_P & PRISM.DIG_VCM_CAL_P_ADR) >> PRISM.DIG_VCM_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class DIG_VCM_DAC_COR:

    @staticmethod
    def description():
        return ['%8s%8s%8s%8s%5s' % ('UNF_OVF', 'COR_DIS', 'CAL_REF', 'CAL_RNG', 'VAL'),'%8s%8s%8s%8s%5s' % ('-------', '-------', '-------', '-------', '----')]

    @staticmethod
    def decode(DIG_VCM_DAC_COR):

        FIELD_UNF_OVF = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_UNF_OVF) >> PRISM.DIG_VCM_DAC_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_COR_DIS) >> PRISM.DIG_VCM_DAC_COR_COR_DIS_OFFSET
        FIELD_CAL_REF = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_CAL_REF) >> PRISM.DIG_VCM_DAC_COR_CAL_REF_OFFSET
        FIELD_CAL_RNG = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_CAL_RNG) >> PRISM.DIG_VCM_DAC_COR_CAL_RNG_OFFSET
        FIELD_VAL = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_VAL) >> PRISM.DIG_VCM_DAC_COR_VAL_OFFSET

        return ['%8s%8s%8s%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_REF)[-1:],ltoa(FIELD_CAL_RNG)[-2:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DIG_VCM_DAC_REF1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_VCM_DAC_REF1):

        FIELD_VAL = (DIG_VCM_DAC_REF1 & PRISM.DIG_VCM_DAC_REF1_VAL) >> PRISM.DIG_VCM_DAC_REF1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DIG_VCM_DAC_REF2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_VCM_DAC_REF2):

        FIELD_VAL = (DIG_VCM_DAC_REF2 & PRISM.DIG_VCM_DAC_REF2_VAL) >> PRISM.DIG_VCM_DAC_REF2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DMA_CPUL:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DMA_CPUL):

        FIELD_ADR = (DMA_CPUL & CPIN.DMA_CPUL_ADR) >> CPIN.DMA_CPUL_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DMA_CPUU:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DMA_CPUU):

        FIELD_ADR = (DMA_CPUU & CPIN.DMA_CPUU_ADR) >> CPIN.DMA_CPUU_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DMA_CSR:

    @staticmethod
    def description():
        return ['%5s%8s%8s%8s%8s%8s%4s%4s%4s' % ('DT_P', 'MRX_ERR', 'RDR_ERR', 'SPF_ERR', 'CPL_ERR', 'SEQ_ERR', 'BSY', 'EN', 'SZ'),'%5s%8s%8s%8s%8s%8s%4s%4s%4s' % ('----', '-------', '-------', '-------', '-------', '-------', '---', '---', '---')]

    @staticmethod
    def decode(DMA_CSR):

        FIELD_DT_P = (DMA_CSR & CPIN.DMA_CSR_DT_P) >> CPIN.DMA_CSR_DT_P_OFFSET
        FIELD_MRX_ERR = (DMA_CSR & CPIN.DMA_CSR_MRX_ERR) >> CPIN.DMA_CSR_MRX_ERR_OFFSET
        FIELD_RDR_ERR = (DMA_CSR & CPIN.DMA_CSR_RDR_ERR) >> CPIN.DMA_CSR_RDR_ERR_OFFSET
        FIELD_SPF_ERR = (DMA_CSR & CPIN.DMA_CSR_SPF_ERR) >> CPIN.DMA_CSR_SPF_ERR_OFFSET
        FIELD_CPL_ERR = (DMA_CSR & CPIN.DMA_CSR_CPL_ERR) >> CPIN.DMA_CSR_CPL_ERR_OFFSET
        FIELD_SEQ_ERR = (DMA_CSR & CPIN.DMA_CSR_SEQ_ERR) >> CPIN.DMA_CSR_SEQ_ERR_OFFSET
        FIELD_BSY = (DMA_CSR & CPIN.DMA_CSR_BSY) >> CPIN.DMA_CSR_BSY_OFFSET
        FIELD_EN = (DMA_CSR & CPIN.DMA_CSR_EN) >> CPIN.DMA_CSR_EN_OFFSET
        FIELD_SZ = (DMA_CSR & CPIN.DMA_CSR_SZ) >> CPIN.DMA_CSR_SZ_OFFSET

        return ['%5s%8s%8s%8s%8s%8s%4s%4s%4s' % (ltoa(FIELD_DT_P)[-3:],ltoa(FIELD_MRX_ERR)[-1:],ltoa(FIELD_RDR_ERR)[-1:],ltoa(FIELD_SPF_ERR)[-1:],ltoa(FIELD_CPL_ERR)[-1:],ltoa(FIELD_SEQ_ERR)[-1:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_SZ)[-3:])]

################################################################################
#
class DSPDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSPDAT):

        FIELD_DAT = (DSPDAT & PRISM.DSPDAT_DAT) >> PRISM.DSPDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSPDAT_CSR:

    @staticmethod
    def description():
        return ['%9s%8s%5s%6s%8s%9s%9s%5s%6s%9s%10s%6s' % ('DSP_CMPL', 'PARKREQ', 'PARK', 'DECIM', 'DDC_ENA', 'FILT_ENA', 'MEM_CMPL', 'LPRB', 'SWCTL', 'BACK_IGN', 'DIVBY_ENA', 'DIVBY'),'%9s%8s%5s%6s%8s%9s%9s%5s%6s%9s%10s%6s' % ('--------', '-------', '----', '-----', '-------', '--------', '--------', '----', '-----', '--------', '---------', '-----')]

    @staticmethod
    def decode(DSPDAT_CSR):

        FIELD_DSP_CMPL = (DSPDAT_CSR & PRISM.DSPDAT_CSR_DSP_CMPL) >> PRISM.DSPDAT_CSR_DSP_CMPL_OFFSET
        FIELD_PARKREQ = (DSPDAT_CSR & PRISM.DSPDAT_CSR_PARKREQ) >> PRISM.DSPDAT_CSR_PARKREQ_OFFSET
        FIELD_PARK = (DSPDAT_CSR & PRISM.DSPDAT_CSR_PARK) >> PRISM.DSPDAT_CSR_PARK_OFFSET
        FIELD_DECIM = (DSPDAT_CSR & PRISM.DSPDAT_CSR_DECIM) >> PRISM.DSPDAT_CSR_DECIM_OFFSET
        FIELD_DDC_ENA = (DSPDAT_CSR & PRISM.DSPDAT_CSR_DDC_ENA) >> PRISM.DSPDAT_CSR_DDC_ENA_OFFSET
        FIELD_FILT_ENA = (DSPDAT_CSR & PRISM.DSPDAT_CSR_FILT_ENA) >> PRISM.DSPDAT_CSR_FILT_ENA_OFFSET
        FIELD_MEM_CMPL = (DSPDAT_CSR & PRISM.DSPDAT_CSR_MEM_CMPL) >> PRISM.DSPDAT_CSR_MEM_CMPL_OFFSET
        FIELD_LPRB = (DSPDAT_CSR & PRISM.DSPDAT_CSR_LPRB) >> PRISM.DSPDAT_CSR_LPRB_OFFSET
        FIELD_SWCTL = (DSPDAT_CSR & PRISM.DSPDAT_CSR_SWCTL) >> PRISM.DSPDAT_CSR_SWCTL_OFFSET
        FIELD_BACK_IGN = (DSPDAT_CSR & PRISM.DSPDAT_CSR_BACK_IGN) >> PRISM.DSPDAT_CSR_BACK_IGN_OFFSET
        FIELD_DIVBY_ENA = (DSPDAT_CSR & PRISM.DSPDAT_CSR_DIVBY_ENA) >> PRISM.DSPDAT_CSR_DIVBY_ENA_OFFSET
        FIELD_DIVBY = (DSPDAT_CSR & PRISM.DSPDAT_CSR_DIVBY) >> PRISM.DSPDAT_CSR_DIVBY_OFFSET

        return ['%9s%8s%5s%6s%8s%9s%9s%5s%6s%9s%10s%6s' % (ltoa(FIELD_DSP_CMPL)[-1:],ltoa(FIELD_PARKREQ)[-1:],ltoa(FIELD_PARK)[-1:],ltoa(FIELD_DECIM)[-1:],ltoa(FIELD_DDC_ENA)[-1:],ltoa(FIELD_FILT_ENA)[-1:],ltoa(FIELD_MEM_CMPL)[-1:],ltoa(FIELD_LPRB)[-1:],ltoa(FIELD_SWCTL)[-1:],ltoa(FIELD_BACK_IGN)[-1:],ltoa(FIELD_DIVBY_ENA)[-1:],ltoa(FIELD_DIVBY)[-3:])]

################################################################################
#
class DSPDAT_ENA:

    @staticmethod
    def description():
        return ['%8s%8s%4s' % ('ACC_ERR', 'PRK_ERR', 'ENA'),'%8s%8s%4s' % ('-------', '-------', '---')]

    @staticmethod
    def decode(DSPDAT_ENA):

        FIELD_ACC_ERR = (DSPDAT_ENA & PRISM.DSPDAT_ENA_ACC_ERR) >> PRISM.DSPDAT_ENA_ACC_ERR_OFFSET
        FIELD_PRK_ERR = (DSPDAT_ENA & PRISM.DSPDAT_ENA_PRK_ERR) >> PRISM.DSPDAT_ENA_PRK_ERR_OFFSET
        FIELD_ENA = (DSPDAT_ENA & PRISM.DSPDAT_ENA_ENA) >> PRISM.DSPDAT_ENA_ENA_OFFSET

        return ['%8s%8s%4s' % (ltoa(FIELD_ACC_ERR)[-1:],ltoa(FIELD_PRK_ERR)[-1:],ltoa(FIELD_ENA)[-1:])]

################################################################################
#
class DSPDAT_LEN:

    @staticmethod
    def description():
        return ['%8s' % ('LEN',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DSPDAT_LEN):

        FIELD_LEN = (DSPDAT_LEN & PRISM.DSPDAT_LEN_LEN) >> PRISM.DSPDAT_LEN_LEN_OFFSET

        return ['%8s' % (ltoa(FIELD_LEN)[-7:])]

################################################################################
#
class DSPDAT_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DSPDAT_P):

        FIELD_ADR = (DSPDAT_P & PRISM.DSPDAT_P_ADR) >> PRISM.DSPDAT_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class DSPDAT_RESEQ:

    @staticmethod
    def description():
        return ['%4s%8s' % ('ENA', 'LEN'),'%4s%8s' % ('---', '-------')]

    @staticmethod
    def decode(DSPDAT_RESEQ):

        FIELD_ENA = (DSPDAT_RESEQ & PRISM.DSPDAT_RESEQ_ENA) >> PRISM.DSPDAT_RESEQ_ENA_OFFSET
        FIELD_LEN = (DSPDAT_RESEQ & PRISM.DSPDAT_RESEQ_LEN) >> PRISM.DSPDAT_RESEQ_LEN_OFFSET

        return ['%4s%8s' % (ltoa(FIELD_ENA)[-1:],ltoa(FIELD_LEN)[-7:])]

################################################################################
#
class DSP_CSR:

    @staticmethod
    def description():
        return ['%15s%13s%14s%14s%4s%5s%4s' % ('TRIG_NOARM_ERR', 'TRIG_BSY_ERR', 'NEXT_TRIG_ERR', 'STRT_TRIG_ERR', 'CUR', 'STRT', 'OVR'),'%15s%13s%14s%14s%4s%5s%4s' % ('--------------', '------------', '-------------', '-------------', '---', '----', '---')]

    @staticmethod
    def decode(DSP_CSR):

        FIELD_TRIG_NOARM_ERR = (DSP_CSR & PRISM.DSP_CSR_TRIG_NOARM_ERR) >> PRISM.DSP_CSR_TRIG_NOARM_ERR_OFFSET
        FIELD_TRIG_BSY_ERR = (DSP_CSR & PRISM.DSP_CSR_TRIG_BSY_ERR) >> PRISM.DSP_CSR_TRIG_BSY_ERR_OFFSET
        FIELD_NEXT_TRIG_ERR = (DSP_CSR & PRISM.DSP_CSR_NEXT_TRIG_ERR) >> PRISM.DSP_CSR_NEXT_TRIG_ERR_OFFSET
        FIELD_STRT_TRIG_ERR = (DSP_CSR & PRISM.DSP_CSR_STRT_TRIG_ERR) >> PRISM.DSP_CSR_STRT_TRIG_ERR_OFFSET
        FIELD_CUR = (DSP_CSR & PRISM.DSP_CSR_CUR) >> PRISM.DSP_CSR_CUR_OFFSET
        FIELD_STRT = (DSP_CSR & PRISM.DSP_CSR_STRT) >> PRISM.DSP_CSR_STRT_OFFSET
        FIELD_OVR = (DSP_CSR & PRISM.DSP_CSR_OVR) >> PRISM.DSP_CSR_OVR_OFFSET

        return ['%15s%13s%14s%14s%4s%5s%4s' % (ltoa(FIELD_TRIG_NOARM_ERR)[-1:],ltoa(FIELD_TRIG_BSY_ERR)[-1:],ltoa(FIELD_NEXT_TRIG_ERR)[-1:],ltoa(FIELD_STRT_TRIG_ERR)[-1:],ltoa(FIELD_CUR)[-1:],ltoa(FIELD_STRT)[-1:],ltoa(FIELD_OVR)[-1:])]

################################################################################
#
class DSP_DBG:

    @staticmethod
    def description():
        return ['%7s%8s' % ('ADC_SM', 'CUR_TRG'),'%7s%8s' % ('------', '-------')]

    @staticmethod
    def decode(DSP_DBG):

        FIELD_ADC_SM = (DSP_DBG & PRISM.DSP_DBG_ADC_SM) >> PRISM.DSP_DBG_ADC_SM_OFFSET
        FIELD_CUR_TRG = (DSP_DBG & PRISM.DSP_DBG_CUR_TRG) >> PRISM.DSP_DBG_CUR_TRG_OFFSET

        return ['%7s%8s' % (ltoa(FIELD_ADC_SM)[-1:],ltoa(FIELD_CUR_TRG)[-4:])]

################################################################################
#
class DSQ_BASE:

    @staticmethod
    def description():
        return ['%4s%7s' % ('BNK', 'OFST'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(DSQ_BASE):

        FIELD_BNK = (DSQ_BASE & CPIN.DSQ_BASE_BNK) >> CPIN.DSQ_BASE_BNK_OFFSET
        FIELD_OFST = (DSQ_BASE & CPIN.DSQ_BASE_OFST) >> CPIN.DSQ_BASE_OFST_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_BNK)[-1:],ltoa(FIELD_OFST)[-6:])]

################################################################################
#
class DSQ_CTL:

    @staticmethod
    def description():
        return ['%6s%6s%4s%7s' % ('FL_MF', 'DMAEN', 'EN', 'OFST'),'%6s%6s%4s%7s' % ('-----', '-----', '---', '------')]

    @staticmethod
    def decode(DSQ_CTL):

        FIELD_FL_MF = (DSQ_CTL & CPIN.DSQ_CTL_FL_MF) >> CPIN.DSQ_CTL_FL_MF_OFFSET
        FIELD_DMAEN = (DSQ_CTL & CPIN.DSQ_CTL_DMAEN) >> CPIN.DSQ_CTL_DMAEN_OFFSET
        FIELD_EN = (DSQ_CTL & CPIN.DSQ_CTL_EN) >> CPIN.DSQ_CTL_EN_OFFSET
        FIELD_OFST = (DSQ_CTL & CPIN.DSQ_CTL_OFST) >> CPIN.DSQ_CTL_OFST_OFFSET

        return ['%6s%6s%4s%7s' % (ltoa(FIELD_FL_MF)[-1:],ltoa(FIELD_DMAEN)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_OFST)[-6:])]

################################################################################
#
class DSQ_MCTR:

    @staticmethod
    def description():
        return ['%7s' % ('CNT',),'%7s' % ('------',)]

    @staticmethod
    def decode(DSQ_MCTR):

        FIELD_CNT = (DSQ_MCTR & CPIN.DSQ_MCTR_CNT) >> CPIN.DSQ_MCTR_CNT_OFFSET

        return ['%7s' % (ltoa(FIELD_CNT)[-6:])]

################################################################################
#
class DSQ_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSQ_MEM):

        FIELD_DAT = (DSQ_MEM & CPIN.DSQ_MEM_DAT) >> CPIN.DSQ_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSQ_MEM_P:

    @staticmethod
    def description():
        return ['%4s%7s' % ('BNK', 'ADR'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(DSQ_MEM_P):

        FIELD_BNK = (DSQ_MEM_P & CPIN.DSQ_MEM_P_BNK) >> CPIN.DSQ_MEM_P_BNK_OFFSET
        FIELD_ADR = (DSQ_MEM_P & CPIN.DSQ_MEM_P_ADR) >> CPIN.DSQ_MEM_P_ADR_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_BNK)[-1:],ltoa(FIELD_ADR)[-6:])]

################################################################################
#
class DSQ_MFIFO:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSQ_MFIFO):

        FIELD_DAT = (DSQ_MFIFO & CPIN.DSQ_MFIFO_DAT) >> CPIN.DSQ_MFIFO_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSQ_MFIFO_P:

    @staticmethod
    def description():
        return ['%5s%4s' % ('WCNT', 'ADR'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(DSQ_MFIFO_P):

        FIELD_WCNT = (DSQ_MFIFO_P & CPIN.DSQ_MFIFO_P_WCNT) >> CPIN.DSQ_MFIFO_P_WCNT_OFFSET
        FIELD_ADR = (DSQ_MFIFO_P & CPIN.DSQ_MFIFO_P_ADR) >> CPIN.DSQ_MFIFO_P_ADR_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_WCNT)[-3:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class DSQ_STAT:

    @staticmethod
    def description():
        return ['%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % ('MF_UF', 'P0RD_ER', 'P0WR_ER', 'LEF3', 'LEF2', 'LEF1', 'LEF0', 'EF3', 'EF2', 'EF1', 'EF0', 'TOST', 'CRST', 'T2ST', 'T1ST', 'HCND', 'SQ_ERR', 'MF_OF', 'MFC_OF', 'BSY'),'%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % ('-----', '-------', '-------', '----', '----', '----', '----', '---', '---', '---', '---', '----', '----', '----', '----', '----', '------', '-----', '------', '---')]

    @staticmethod
    def decode(DSQ_STAT):

        FIELD_MF_UF = (DSQ_STAT & CPIN.DSQ_STAT_MF_UF) >> CPIN.DSQ_STAT_MF_UF_OFFSET
        FIELD_P0RD_ER = (DSQ_STAT & CPIN.DSQ_STAT_P0RD_ER) >> CPIN.DSQ_STAT_P0RD_ER_OFFSET
        FIELD_P0WR_ER = (DSQ_STAT & CPIN.DSQ_STAT_P0WR_ER) >> CPIN.DSQ_STAT_P0WR_ER_OFFSET
        FIELD_LEF3 = (DSQ_STAT & CPIN.DSQ_STAT_LEF3) >> CPIN.DSQ_STAT_LEF3_OFFSET
        FIELD_LEF2 = (DSQ_STAT & CPIN.DSQ_STAT_LEF2) >> CPIN.DSQ_STAT_LEF2_OFFSET
        FIELD_LEF1 = (DSQ_STAT & CPIN.DSQ_STAT_LEF1) >> CPIN.DSQ_STAT_LEF1_OFFSET
        FIELD_LEF0 = (DSQ_STAT & CPIN.DSQ_STAT_LEF0) >> CPIN.DSQ_STAT_LEF0_OFFSET
        FIELD_EF3 = (DSQ_STAT & CPIN.DSQ_STAT_EF3) >> CPIN.DSQ_STAT_EF3_OFFSET
        FIELD_EF2 = (DSQ_STAT & CPIN.DSQ_STAT_EF2) >> CPIN.DSQ_STAT_EF2_OFFSET
        FIELD_EF1 = (DSQ_STAT & CPIN.DSQ_STAT_EF1) >> CPIN.DSQ_STAT_EF1_OFFSET
        FIELD_EF0 = (DSQ_STAT & CPIN.DSQ_STAT_EF0) >> CPIN.DSQ_STAT_EF0_OFFSET
        FIELD_TOST = (DSQ_STAT & CPIN.DSQ_STAT_TOST) >> CPIN.DSQ_STAT_TOST_OFFSET
        FIELD_CRST = (DSQ_STAT & CPIN.DSQ_STAT_CRST) >> CPIN.DSQ_STAT_CRST_OFFSET
        FIELD_T2ST = (DSQ_STAT & CPIN.DSQ_STAT_T2ST) >> CPIN.DSQ_STAT_T2ST_OFFSET
        FIELD_T1ST = (DSQ_STAT & CPIN.DSQ_STAT_T1ST) >> CPIN.DSQ_STAT_T1ST_OFFSET
        FIELD_HCND = (DSQ_STAT & CPIN.DSQ_STAT_HCND) >> CPIN.DSQ_STAT_HCND_OFFSET
        FIELD_SQ_ERR = (DSQ_STAT & CPIN.DSQ_STAT_SQ_ERR) >> CPIN.DSQ_STAT_SQ_ERR_OFFSET
        FIELD_MF_OF = (DSQ_STAT & CPIN.DSQ_STAT_MF_OF) >> CPIN.DSQ_STAT_MF_OF_OFFSET
        FIELD_MFC_OF = (DSQ_STAT & CPIN.DSQ_STAT_MFC_OF) >> CPIN.DSQ_STAT_MFC_OF_OFFSET
        FIELD_BSY = (DSQ_STAT & CPIN.DSQ_STAT_BSY) >> CPIN.DSQ_STAT_BSY_OFFSET

        return ['%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % (ltoa(FIELD_MF_UF)[-1:],ltoa(FIELD_P0RD_ER)[-1:],ltoa(FIELD_P0WR_ER)[-1:],ltoa(FIELD_LEF3)[-1:],ltoa(FIELD_LEF2)[-1:],ltoa(FIELD_LEF1)[-1:],ltoa(FIELD_LEF0)[-1:],ltoa(FIELD_EF3)[-1:],ltoa(FIELD_EF2)[-1:],ltoa(FIELD_EF1)[-1:],ltoa(FIELD_EF0)[-1:],ltoa(FIELD_TOST)[-1:],ltoa(FIELD_CRST)[-1:],ltoa(FIELD_T2ST)[-1:],ltoa(FIELD_T1ST)[-1:],ltoa(FIELD_HCND)[-1:],ltoa(FIELD_SQ_ERR)[-1:],ltoa(FIELD_MF_OF)[-1:],ltoa(FIELD_MFC_OF)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class DUT_CONNECT:

    @staticmethod
    def description():
        return ['%5s%8s%8s' % ('BUSY', 'UPD_INV', 'DUT_CON'),'%5s%8s%8s' % ('----', '-------', '-------')]

    @staticmethod
    def decode(DUT_CONNECT):

        FIELD_BUSY = (DUT_CONNECT & PRISM.DUT_CONNECT_BUSY) >> PRISM.DUT_CONNECT_BUSY_OFFSET
        FIELD_UPD_INV = (DUT_CONNECT & PRISM.DUT_CONNECT_UPD_INV) >> PRISM.DUT_CONNECT_UPD_INV_OFFSET
        FIELD_DUT_CON = (DUT_CONNECT & PRISM.DUT_CONNECT_DUT_CON) >> PRISM.DUT_CONNECT_DUT_CON_OFFSET

        return ['%5s%8s%8s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_DUT_CON)[-1:])]

################################################################################
#
class EVDSQ:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('PTR', 'OPC', 'EV'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(EVDSQ):

        FIELD_PTR = (EVDSQ & CPIN.EVDSQ_PTR) >> CPIN.EVDSQ_PTR_OFFSET
        FIELD_OPC = (EVDSQ & CPIN.EVDSQ_OPC) >> CPIN.EVDSQ_OPC_OFFSET
        FIELD_EV = (EVDSQ & CPIN.EVDSQ_EV) >> CPIN.EVDSQ_EV_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_PTR)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVENT:

    @staticmethod
    def description():
        return ['%11s%11s%8s%8s%9s%7s%8s%8s%9s%10s' % ('STRAP_DMDX', 'STRAP_FPGA', 'MB_MODE', 'STOP_EN', 'STOP_SEL', 'ARM_EN', 'ARM_SEL', 'NEXT_EN', 'START_EN', 'START_SEL'),'%11s%11s%8s%8s%9s%7s%8s%8s%9s%10s' % ('----------', '----------', '-------', '-------', '--------', '------', '-------', '-------', '--------', '---------')]

    @staticmethod
    def decode(EVENT):

        FIELD_STRAP_DMDX = (EVENT & PRISM.EVENT_STRAP_DMDX) >> PRISM.EVENT_STRAP_DMDX_OFFSET
        FIELD_STRAP_FPGA = (EVENT & PRISM.EVENT_STRAP_FPGA) >> PRISM.EVENT_STRAP_FPGA_OFFSET
        FIELD_MB_MODE = (EVENT & PRISM.EVENT_MB_MODE) >> PRISM.EVENT_MB_MODE_OFFSET
        FIELD_STOP_EN = (EVENT & PRISM.EVENT_STOP_EN) >> PRISM.EVENT_STOP_EN_OFFSET
        FIELD_STOP_SEL = (EVENT & PRISM.EVENT_STOP_SEL) >> PRISM.EVENT_STOP_SEL_OFFSET
        FIELD_ARM_EN = (EVENT & PRISM.EVENT_ARM_EN) >> PRISM.EVENT_ARM_EN_OFFSET
        FIELD_ARM_SEL = (EVENT & PRISM.EVENT_ARM_SEL) >> PRISM.EVENT_ARM_SEL_OFFSET
        FIELD_NEXT_EN = (EVENT & PRISM.EVENT_NEXT_EN) >> PRISM.EVENT_NEXT_EN_OFFSET
        FIELD_START_EN = (EVENT & PRISM.EVENT_START_EN) >> PRISM.EVENT_START_EN_OFFSET
        FIELD_START_SEL = (EVENT & PRISM.EVENT_START_SEL) >> PRISM.EVENT_START_SEL_OFFSET

        return ['%11s%11s%8s%8s%9s%7s%8s%8s%9s%10s' % (ltoa(FIELD_STRAP_DMDX)[-1:],ltoa(FIELD_STRAP_FPGA)[-1:],ltoa(FIELD_MB_MODE)[-1:],ltoa(FIELD_STOP_EN)[-1:],ltoa(FIELD_STOP_SEL)[-1:],ltoa(FIELD_ARM_EN)[-1:],ltoa(FIELD_ARM_SEL)[-1:],ltoa(FIELD_NEXT_EN)[-1:],ltoa(FIELD_START_EN)[-1:],ltoa(FIELD_START_SEL)[-1:])]

################################################################################
#
class EVGEN:

    @staticmethod
    def description():
        return ['%4s%5s%4s%4s' % ('FRM', 'DONE', 'LEV', 'EV'),'%4s%5s%4s%4s' % ('---', '----', '---', '---')]

    @staticmethod
    def decode(EVGEN):

        FIELD_FRM = (EVGEN & CPIN.EVGEN_FRM) >> CPIN.EVGEN_FRM_OFFSET
        FIELD_DONE = (EVGEN & CPIN.EVGEN_DONE) >> CPIN.EVGEN_DONE_OFFSET
        FIELD_LEV = (EVGEN & CPIN.EVGEN_LEV) >> CPIN.EVGEN_LEV_OFFSET
        FIELD_EV = (EVGEN & CPIN.EVGEN_EV) >> CPIN.EVGEN_EV_OFFSET

        return ['%4s%5s%4s%4s' % (ltoa(FIELD_FRM)[-1:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_LEV)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVMAP:

    @staticmethod
    def description():
        return ['%4s%4s%5s%6s%4s' % ('OUT', 'PTR', 'OPID', 'SHRID', 'EV'),'%4s%4s%5s%6s%4s' % ('---', '---', '----', '-----', '---')]

    @staticmethod
    def decode(EVMAP):

        FIELD_OUT = (EVMAP & CPIN.EVMAP_OUT) >> CPIN.EVMAP_OUT_OFFSET
        FIELD_PTR = (EVMAP & CPIN.EVMAP_PTR) >> CPIN.EVMAP_PTR_OFFSET
        FIELD_OPID = (EVMAP & CPIN.EVMAP_OPID) >> CPIN.EVMAP_OPID_OFFSET
        FIELD_SHRID = (EVMAP & CPIN.EVMAP_SHRID) >> CPIN.EVMAP_SHRID_OFFSET
        FIELD_EV = (EVMAP & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET

        return ['%4s%4s%5s%6s%4s' % (ltoa(FIELD_OUT)[-1:],ltoa(FIELD_PTR)[-1:],ltoa(FIELD_OPID)[-2:],ltoa(FIELD_SHRID)[-1:],ltoa(FIELD_EV)[-1:])]

################################################################################
#
class EVRDBG:

    @staticmethod
    def description():
        return ['%8s%4s%5s%5s%4s%4s%4s' % ('ALGN_EN', 'FRC', 'XDAT', 'FAIL', 'OPC', 'OPR', 'EV'),'%8s%4s%5s%5s%4s%4s%4s' % ('-------', '---', '----', '----', '---', '---', '---')]

    @staticmethod
    def decode(EVRDBG):

        FIELD_ALGN_EN = (EVRDBG & CPIN.EVRDBG_ALGN_EN) >> CPIN.EVRDBG_ALGN_EN_OFFSET
        FIELD_FRC = (EVRDBG & CPIN.EVRDBG_FRC) >> CPIN.EVRDBG_FRC_OFFSET
        FIELD_XDAT = (EVRDBG & CPIN.EVRDBG_XDAT) >> CPIN.EVRDBG_XDAT_OFFSET
        FIELD_FAIL = (EVRDBG & CPIN.EVRDBG_FAIL) >> CPIN.EVRDBG_FAIL_OFFSET
        FIELD_OPC = (EVRDBG & CPIN.EVRDBG_OPC) >> CPIN.EVRDBG_OPC_OFFSET
        FIELD_OPR = (EVRDBG & CPIN.EVRDBG_OPR) >> CPIN.EVRDBG_OPR_OFFSET
        FIELD_EV = (EVRDBG & CPIN.EVRDBG_EV) >> CPIN.EVRDBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVRGEN:

    @staticmethod
    def description():
        return ['%6s%5s%4s%4s' % ('FLDBG', 'DONE', 'LEV', 'EV'),'%6s%5s%4s%4s' % ('-----', '----', '---', '---')]

    @staticmethod
    def decode(EVRGEN):

        FIELD_FLDBG = (EVRGEN & CPIN.EVRGEN_FLDBG) >> CPIN.EVRGEN_FLDBG_OFFSET
        FIELD_DONE = (EVRGEN & CPIN.EVRGEN_DONE) >> CPIN.EVRGEN_DONE_OFFSET
        FIELD_LEV = (EVRGEN & CPIN.EVRGEN_LEV) >> CPIN.EVRGEN_LEV_OFFSET
        FIELD_EV = (EVRGEN & CPIN.EVRGEN_EV) >> CPIN.EVRGEN_EV_OFFSET

        return ['%6s%5s%4s%4s' % (ltoa(FIELD_FLDBG)[-1:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_LEV)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVTRG_DLY:

    @staticmethod
    def description():
        return ['%6s%6s' % ('ENEVA', 'SCDLY'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(EVTRG_DLY):

        FIELD_ENEVA = (EVTRG_DLY & CPIN.EVTRG_DLY_ENEVA) >> CPIN.EVTRG_DLY_ENEVA_OFFSET
        FIELD_SCDLY = (EVTRG_DLY & CPIN.EVTRG_DLY_SCDLY) >> CPIN.EVTRG_DLY_SCDLY_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_ENEVA)[-1:],ltoa(FIELD_SCDLY)[-2:])]

################################################################################
#
class FILT:

    @staticmethod
    def description():
        return ['%6s' % ('COEF',),'%6s' % ('-----',)]

    @staticmethod
    def decode(FILT):

        FIELD_COEF = (FILT & PRISM.FILT_COEF) >> PRISM.FILT_COEF_OFFSET

        return ['%6s' % (ltoa(FIELD_COEF)[-5:])]

################################################################################
#
class FILT_CSR:

    @staticmethod
    def description():
        return ['%10s%10s%5s%4s%6s%4s' % ('UFLOW_ERR', 'OFLOW_ERR', 'LOAD', 'BSY', 'DIRTY', 'ENA'),'%10s%10s%5s%4s%6s%4s' % ('---------', '---------', '----', '---', '-----', '---')]

    @staticmethod
    def decode(FILT_CSR):

        FIELD_UFLOW_ERR = (FILT_CSR & PRISM.FILT_CSR_UFLOW_ERR) >> PRISM.FILT_CSR_UFLOW_ERR_OFFSET
        FIELD_OFLOW_ERR = (FILT_CSR & PRISM.FILT_CSR_OFLOW_ERR) >> PRISM.FILT_CSR_OFLOW_ERR_OFFSET
        FIELD_LOAD = (FILT_CSR & PRISM.FILT_CSR_LOAD) >> PRISM.FILT_CSR_LOAD_OFFSET
        FIELD_BSY = (FILT_CSR & PRISM.FILT_CSR_BSY) >> PRISM.FILT_CSR_BSY_OFFSET
        FIELD_DIRTY = (FILT_CSR & PRISM.FILT_CSR_DIRTY) >> PRISM.FILT_CSR_DIRTY_OFFSET
        FIELD_ENA = (FILT_CSR & PRISM.FILT_CSR_ENA) >> PRISM.FILT_CSR_ENA_OFFSET

        return ['%10s%10s%5s%4s%6s%4s' % (ltoa(FIELD_UFLOW_ERR)[-1:],ltoa(FIELD_OFLOW_ERR)[-1:],ltoa(FIELD_LOAD)[-1:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_DIRTY)[-1:],ltoa(FIELD_ENA)[-1:])]

################################################################################
#
class FILT_P:

    @staticmethod
    def description():
        return ['%4s' % ('TAP',),'%4s' % ('---',)]

    @staticmethod
    def decode(FILT_P):

        FIELD_TAP = (FILT_P & PRISM.FILT_P_TAP) >> PRISM.FILT_P_TAP_OFFSET

        return ['%4s' % (ltoa(FIELD_TAP)[-2:])]

################################################################################
#
class FPGA_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(FPGA_DIAG):

        FIELD_B3 = (FPGA_DIAG & CPIN.FPGA_DIAG_B3) >> CPIN.FPGA_DIAG_B3_OFFSET
        FIELD_B2 = (FPGA_DIAG & CPIN.FPGA_DIAG_B2) >> CPIN.FPGA_DIAG_B2_OFFSET
        FIELD_B1 = (FPGA_DIAG & CPIN.FPGA_DIAG_B1) >> CPIN.FPGA_DIAG_B1_OFFSET
        FIELD_N1 = (FPGA_DIAG & CPIN.FPGA_DIAG_N1) >> CPIN.FPGA_DIAG_N1_OFFSET
        FIELD_N0 = (FPGA_DIAG & CPIN.FPGA_DIAG_N0) >> CPIN.FPGA_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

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
class GLBLMODE:

    @staticmethod
    def description():
        return ['%13s%14s%8s%10s%7s%4s%5s' % ('PRND_UTP_OFF', 'PRND_DEYE_OFF', 'DEC_PWR', 'ADCLS_PWD', 'ADC400', 'DEC', 'CPLX'),'%13s%14s%8s%10s%7s%4s%5s' % ('------------', '-------------', '-------', '---------', '------', '---', '----')]

    @staticmethod
    def decode(GLBLMODE):

        FIELD_PRND_UTP_OFF = (GLBLMODE & PRISM.GLBLMODE_PRND_UTP_OFF) >> PRISM.GLBLMODE_PRND_UTP_OFF_OFFSET
        FIELD_PRND_DEYE_OFF = (GLBLMODE & PRISM.GLBLMODE_PRND_DEYE_OFF) >> PRISM.GLBLMODE_PRND_DEYE_OFF_OFFSET
        FIELD_DEC_PWR = (GLBLMODE & PRISM.GLBLMODE_DEC_PWR) >> PRISM.GLBLMODE_DEC_PWR_OFFSET
        FIELD_ADCLS_PWD = (GLBLMODE & PRISM.GLBLMODE_ADCLS_PWD) >> PRISM.GLBLMODE_ADCLS_PWD_OFFSET
        FIELD_ADC400 = (GLBLMODE & PRISM.GLBLMODE_ADC400) >> PRISM.GLBLMODE_ADC400_OFFSET
        FIELD_DEC = (GLBLMODE & PRISM.GLBLMODE_DEC) >> PRISM.GLBLMODE_DEC_OFFSET
        FIELD_CPLX = (GLBLMODE & PRISM.GLBLMODE_CPLX) >> PRISM.GLBLMODE_CPLX_OFFSET

        return ['%13s%14s%8s%10s%7s%4s%5s' % (ltoa(FIELD_PRND_UTP_OFF)[-1:],ltoa(FIELD_PRND_DEYE_OFF)[-1:],ltoa(FIELD_DEC_PWR)[-1:],ltoa(FIELD_ADCLS_PWD)[-1:],ltoa(FIELD_ADC400)[-1:],ltoa(FIELD_DEC)[-1:],ltoa(FIELD_CPLX)[-1:])]

################################################################################
#
class GPIO:

    @staticmethod
    def description():
        return ['%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % ('GPIO8_RDAT', 'GPIO8_RX', 'GPIO8_WDAT', 'GPIO7_RDAT', 'GPIO7_RX', 'GPIO7_WDAT', 'GPIO6_RDAT', 'GPIO6_RX', 'GPIO6_WDAT', 'GPIO5_RDAT', 'GPIO5_RX', 'GPIO5_WDAT', 'GPIO4_RDAT', 'GPIO4_RX', 'GPIO4_WDAT', 'GPIO3_RDAT', 'GPIO3_RX', 'GPIO3_WDAT', 'GPIO2_RDAT', 'GPIO2_RX', 'GPIO2_WDAT', 'GPIO1_RDAT', 'GPIO1_RX', 'GPIO1_WDAT'),'%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % ('----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------')]

    @staticmethod
    def decode(GPIO):

        FIELD_GPIO8_RDAT = (GPIO & CPIN.GPIO_GPIO8_RDAT) >> CPIN.GPIO_GPIO8_RDAT_OFFSET
        FIELD_GPIO8_RX = (GPIO & CPIN.GPIO_GPIO8_RX) >> CPIN.GPIO_GPIO8_RX_OFFSET
        FIELD_GPIO8_WDAT = (GPIO & CPIN.GPIO_GPIO8_WDAT) >> CPIN.GPIO_GPIO8_WDAT_OFFSET
        FIELD_GPIO7_RDAT = (GPIO & CPIN.GPIO_GPIO7_RDAT) >> CPIN.GPIO_GPIO7_RDAT_OFFSET
        FIELD_GPIO7_RX = (GPIO & CPIN.GPIO_GPIO7_RX) >> CPIN.GPIO_GPIO7_RX_OFFSET
        FIELD_GPIO7_WDAT = (GPIO & CPIN.GPIO_GPIO7_WDAT) >> CPIN.GPIO_GPIO7_WDAT_OFFSET
        FIELD_GPIO6_RDAT = (GPIO & CPIN.GPIO_GPIO6_RDAT) >> CPIN.GPIO_GPIO6_RDAT_OFFSET
        FIELD_GPIO6_RX = (GPIO & CPIN.GPIO_GPIO6_RX) >> CPIN.GPIO_GPIO6_RX_OFFSET
        FIELD_GPIO6_WDAT = (GPIO & CPIN.GPIO_GPIO6_WDAT) >> CPIN.GPIO_GPIO6_WDAT_OFFSET
        FIELD_GPIO5_RDAT = (GPIO & CPIN.GPIO_GPIO5_RDAT) >> CPIN.GPIO_GPIO5_RDAT_OFFSET
        FIELD_GPIO5_RX = (GPIO & CPIN.GPIO_GPIO5_RX) >> CPIN.GPIO_GPIO5_RX_OFFSET
        FIELD_GPIO5_WDAT = (GPIO & CPIN.GPIO_GPIO5_WDAT) >> CPIN.GPIO_GPIO5_WDAT_OFFSET
        FIELD_GPIO4_RDAT = (GPIO & CPIN.GPIO_GPIO4_RDAT) >> CPIN.GPIO_GPIO4_RDAT_OFFSET
        FIELD_GPIO4_RX = (GPIO & CPIN.GPIO_GPIO4_RX) >> CPIN.GPIO_GPIO4_RX_OFFSET
        FIELD_GPIO4_WDAT = (GPIO & CPIN.GPIO_GPIO4_WDAT) >> CPIN.GPIO_GPIO4_WDAT_OFFSET
        FIELD_GPIO3_RDAT = (GPIO & CPIN.GPIO_GPIO3_RDAT) >> CPIN.GPIO_GPIO3_RDAT_OFFSET
        FIELD_GPIO3_RX = (GPIO & CPIN.GPIO_GPIO3_RX) >> CPIN.GPIO_GPIO3_RX_OFFSET
        FIELD_GPIO3_WDAT = (GPIO & CPIN.GPIO_GPIO3_WDAT) >> CPIN.GPIO_GPIO3_WDAT_OFFSET
        FIELD_GPIO2_RDAT = (GPIO & CPIN.GPIO_GPIO2_RDAT) >> CPIN.GPIO_GPIO2_RDAT_OFFSET
        FIELD_GPIO2_RX = (GPIO & CPIN.GPIO_GPIO2_RX) >> CPIN.GPIO_GPIO2_RX_OFFSET
        FIELD_GPIO2_WDAT = (GPIO & CPIN.GPIO_GPIO2_WDAT) >> CPIN.GPIO_GPIO2_WDAT_OFFSET
        FIELD_GPIO1_RDAT = (GPIO & CPIN.GPIO_GPIO1_RDAT) >> CPIN.GPIO_GPIO1_RDAT_OFFSET
        FIELD_GPIO1_RX = (GPIO & CPIN.GPIO_GPIO1_RX) >> CPIN.GPIO_GPIO1_RX_OFFSET
        FIELD_GPIO1_WDAT = (GPIO & CPIN.GPIO_GPIO1_WDAT) >> CPIN.GPIO_GPIO1_WDAT_OFFSET

        return ['%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % (ltoa(FIELD_GPIO8_RDAT)[-1:],ltoa(FIELD_GPIO8_RX)[-1:],ltoa(FIELD_GPIO8_WDAT)[-1:],ltoa(FIELD_GPIO7_RDAT)[-1:],ltoa(FIELD_GPIO7_RX)[-1:],ltoa(FIELD_GPIO7_WDAT)[-1:],ltoa(FIELD_GPIO6_RDAT)[-1:],ltoa(FIELD_GPIO6_RX)[-1:],ltoa(FIELD_GPIO6_WDAT)[-1:],ltoa(FIELD_GPIO5_RDAT)[-1:],ltoa(FIELD_GPIO5_RX)[-1:],ltoa(FIELD_GPIO5_WDAT)[-1:],ltoa(FIELD_GPIO4_RDAT)[-1:],ltoa(FIELD_GPIO4_RX)[-1:],ltoa(FIELD_GPIO4_WDAT)[-1:],ltoa(FIELD_GPIO3_RDAT)[-1:],ltoa(FIELD_GPIO3_RX)[-1:],ltoa(FIELD_GPIO3_WDAT)[-1:],ltoa(FIELD_GPIO2_RDAT)[-1:],ltoa(FIELD_GPIO2_RX)[-1:],ltoa(FIELD_GPIO2_WDAT)[-1:],ltoa(FIELD_GPIO1_RDAT)[-1:],ltoa(FIELD_GPIO1_RX)[-1:],ltoa(FIELD_GPIO1_WDAT)[-1:])]

################################################################################
#
class HBDIG_P2:

    @staticmethod
    def description():
        return ['%4s' % ('HBP',),'%4s' % ('---',)]

    @staticmethod
    def decode(HBDIG_P2):

        FIELD_HBP = (HBDIG_P2 & PRISM.HBDIG_P2_HBP) >> PRISM.HBDIG_P2_HBP_OFFSET

        return ['%4s' % (ltoa(FIELD_HBP)[-1:])]

################################################################################
#
class I2C_CSR:

    @staticmethod
    def description():
        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('BUSY', 'ACT_IDLE', 'SM', 'RD_PTR', 'COL_ERR', 'NAK_ERR', 'NSI_ERR', 'RD_ERR', 'WR_ERR', 'SDA_DLY', 'RST', 'PORT', 'SPEED'),'%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('----', '--------', '---', '------', '-------', '-------', '-------', '------', '------', '-------', '---', '----', '-----')]

    @staticmethod
    def decode(I2C_CSR):

        FIELD_BUSY = (I2C_CSR & CPIN.I2C_CSR_BUSY) >> CPIN.I2C_CSR_BUSY_OFFSET
        FIELD_ACT_IDLE = (I2C_CSR & CPIN.I2C_CSR_ACT_IDLE) >> CPIN.I2C_CSR_ACT_IDLE_OFFSET
        FIELD_SM = (I2C_CSR & CPIN.I2C_CSR_SM) >> CPIN.I2C_CSR_SM_OFFSET
        FIELD_RD_PTR = (I2C_CSR & CPIN.I2C_CSR_RD_PTR) >> CPIN.I2C_CSR_RD_PTR_OFFSET
        FIELD_COL_ERR = (I2C_CSR & CPIN.I2C_CSR_COL_ERR) >> CPIN.I2C_CSR_COL_ERR_OFFSET
        FIELD_NAK_ERR = (I2C_CSR & CPIN.I2C_CSR_NAK_ERR) >> CPIN.I2C_CSR_NAK_ERR_OFFSET
        FIELD_NSI_ERR = (I2C_CSR & CPIN.I2C_CSR_NSI_ERR) >> CPIN.I2C_CSR_NSI_ERR_OFFSET
        FIELD_RD_ERR = (I2C_CSR & CPIN.I2C_CSR_RD_ERR) >> CPIN.I2C_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (I2C_CSR & CPIN.I2C_CSR_WR_ERR) >> CPIN.I2C_CSR_WR_ERR_OFFSET
        FIELD_SDA_DLY = (I2C_CSR & CPIN.I2C_CSR_SDA_DLY) >> CPIN.I2C_CSR_SDA_DLY_OFFSET
        FIELD_RST = (I2C_CSR & CPIN.I2C_CSR_RST) >> CPIN.I2C_CSR_RST_OFFSET
        FIELD_PORT = (I2C_CSR & CPIN.I2C_CSR_PORT) >> CPIN.I2C_CSR_PORT_OFFSET
        FIELD_SPEED = (I2C_CSR & CPIN.I2C_CSR_SPEED) >> CPIN.I2C_CSR_SPEED_OFFSET

        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_ACT_IDLE)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_COL_ERR)[-1:],ltoa(FIELD_NAK_ERR)[-1:],ltoa(FIELD_NSI_ERR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SDA_DLY)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class I2C_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(I2C_RD):

        FIELD_DAT = (I2C_RD & CPIN.I2C_RD_DAT) >> CPIN.I2C_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class I2C_WR:

    @staticmethod
    def description():
        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % ('RD_RST', 'START', 'STOP', 'MODE', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%6s%5s%5s%9s%6s%6s%6s' % ('------', '-----', '----', '----', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(I2C_WR):

        FIELD_RD_RST = (I2C_WR & CPIN.I2C_WR_RD_RST) >> CPIN.I2C_WR_RD_RST_OFFSET
        FIELD_START = (I2C_WR & CPIN.I2C_WR_START) >> CPIN.I2C_WR_START_OFFSET
        FIELD_STOP = (I2C_WR & CPIN.I2C_WR_STOP) >> CPIN.I2C_WR_STOP_OFFSET
        FIELD_MODE = (I2C_WR & CPIN.I2C_WR_MODE) >> CPIN.I2C_WR_MODE_OFFSET
        FIELD_SHFT_CNT = (I2C_WR & CPIN.I2C_WR_SHFT_CNT) >> CPIN.I2C_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (I2C_WR & CPIN.I2C_WR_BYTE2) >> CPIN.I2C_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (I2C_WR & CPIN.I2C_WR_BYTE1) >> CPIN.I2C_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (I2C_WR & CPIN.I2C_WR_BYTE0) >> CPIN.I2C_WR_BYTE0_OFFSET

        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class ITRG_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % ('ERRB', 'ERRA', 'DLYIP', 'ARMED', 'BUSY', 'CTRM', 'CTR', 'DLY'),'%5s%5s%6s%6s%5s%5s%4s%6s' % ('----', '----', '-----', '-----', '----', '----', '---', '-----')]

    @staticmethod
    def decode(ITRG_CSR):

        FIELD_ERRB = (ITRG_CSR & PRISM.ITRG_CSR_ERRB) >> PRISM.ITRG_CSR_ERRB_OFFSET
        FIELD_ERRA = (ITRG_CSR & PRISM.ITRG_CSR_ERRA) >> PRISM.ITRG_CSR_ERRA_OFFSET
        FIELD_DLYIP = (ITRG_CSR & PRISM.ITRG_CSR_DLYIP) >> PRISM.ITRG_CSR_DLYIP_OFFSET
        FIELD_ARMED = (ITRG_CSR & PRISM.ITRG_CSR_ARMED) >> PRISM.ITRG_CSR_ARMED_OFFSET
        FIELD_BUSY = (ITRG_CSR & PRISM.ITRG_CSR_BUSY) >> PRISM.ITRG_CSR_BUSY_OFFSET
        FIELD_CTRM = (ITRG_CSR & PRISM.ITRG_CSR_CTRM) >> PRISM.ITRG_CSR_CTRM_OFFSET
        FIELD_CTR = (ITRG_CSR & PRISM.ITRG_CSR_CTR) >> PRISM.ITRG_CSR_CTR_OFFSET
        FIELD_DLY = (ITRG_CSR & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET

        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % (ltoa(FIELD_ERRB)[-1:],ltoa(FIELD_ERRA)[-1:],ltoa(FIELD_DLYIP)[-1:],ltoa(FIELD_ARMED)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CTRM)[-1:],ltoa(FIELD_CTR)[-1:],ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class ITRG_CSR_P:

    @staticmethod
    def description():
        return ['%4s%6s%4s' % ('MAX', 'ENEVA', 'NUM'),'%4s%6s%4s' % ('---', '-----', '---')]

    @staticmethod
    def decode(ITRG_CSR_P):

        FIELD_MAX = (ITRG_CSR_P & PRISM.ITRG_CSR_P_MAX) >> PRISM.ITRG_CSR_P_MAX_OFFSET
        FIELD_ENEVA = (ITRG_CSR_P & PRISM.ITRG_CSR_P_ENEVA) >> PRISM.ITRG_CSR_P_ENEVA_OFFSET
        FIELD_NUM = (ITRG_CSR_P & PRISM.ITRG_CSR_P_NUM) >> PRISM.ITRG_CSR_P_NUM_OFFSET

        return ['%4s%6s%4s' % (ltoa(FIELD_MAX)[-1:],ltoa(FIELD_ENEVA)[-1:],ltoa(FIELD_NUM)[-1:])]

################################################################################
#
class JTAG_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % ('BUSY', 'SM', 'RD1_ERR', 'RD0_ERR', 'WR_ERR', 'GLBL_OE1', 'GLBL_OE0', 'PORT1_EN', 'PORT0_EN', 'SPEED'),'%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % ('----', '---', '-------', '-------', '------', '--------', '--------', '--------', '--------', '-----')]

    @staticmethod
    def decode(JTAG_CSR):

        FIELD_BUSY = (JTAG_CSR & CPIN.JTAG_CSR_BUSY) >> CPIN.JTAG_CSR_BUSY_OFFSET
        FIELD_SM = (JTAG_CSR & CPIN.JTAG_CSR_SM) >> CPIN.JTAG_CSR_SM_OFFSET
        FIELD_RD1_ERR = (JTAG_CSR & CPIN.JTAG_CSR_RD1_ERR) >> CPIN.JTAG_CSR_RD1_ERR_OFFSET
        FIELD_RD0_ERR = (JTAG_CSR & CPIN.JTAG_CSR_RD0_ERR) >> CPIN.JTAG_CSR_RD0_ERR_OFFSET
        FIELD_WR_ERR = (JTAG_CSR & CPIN.JTAG_CSR_WR_ERR) >> CPIN.JTAG_CSR_WR_ERR_OFFSET
        FIELD_GLBL_OE1 = (JTAG_CSR & CPIN.JTAG_CSR_GLBL_OE1) >> CPIN.JTAG_CSR_GLBL_OE1_OFFSET
        FIELD_GLBL_OE0 = (JTAG_CSR & CPIN.JTAG_CSR_GLBL_OE0) >> CPIN.JTAG_CSR_GLBL_OE0_OFFSET
        FIELD_PORT1_EN = (JTAG_CSR & CPIN.JTAG_CSR_PORT1_EN) >> CPIN.JTAG_CSR_PORT1_EN_OFFSET
        FIELD_PORT0_EN = (JTAG_CSR & CPIN.JTAG_CSR_PORT0_EN) >> CPIN.JTAG_CSR_PORT0_EN_OFFSET
        FIELD_SPEED = (JTAG_CSR & CPIN.JTAG_CSR_SPEED) >> CPIN.JTAG_CSR_SPEED_OFFSET

        return ['%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD1_ERR)[-1:],ltoa(FIELD_RD0_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_GLBL_OE1)[-1:],ltoa(FIELD_GLBL_OE0)[-1:],ltoa(FIELD_PORT1_EN)[-1:],ltoa(FIELD_PORT0_EN)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class JTAG_RD0:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(JTAG_RD0):

        FIELD_DAT = (JTAG_RD0 & CPIN.JTAG_RD0_DAT) >> CPIN.JTAG_RD0_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class JTAG_RD1:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(JTAG_RD1):

        FIELD_DAT = (JTAG_RD1 & CPIN.JTAG_RD1_DAT) >> CPIN.JTAG_RD1_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class JTAG_WR:

    @staticmethod
    def description():
        return ['%9s%4s%4s' % ('SHFT_CNT', 'TMS', 'TDI'),'%9s%4s%4s' % ('--------', '---', '---')]

    @staticmethod
    def decode(JTAG_WR):

        FIELD_SHFT_CNT = (JTAG_WR & CPIN.JTAG_WR_SHFT_CNT) >> CPIN.JTAG_WR_SHFT_CNT_OFFSET
        FIELD_TMS = (JTAG_WR & CPIN.JTAG_WR_TMS) >> CPIN.JTAG_WR_TMS_OFFSET
        FIELD_TDI = (JTAG_WR & CPIN.JTAG_WR_TDI) >> CPIN.JTAG_WR_TDI_OFFSET

        return ['%9s%4s%4s' % (ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_TMS)[-2:],ltoa(FIELD_TDI)[-2:])]

################################################################################
#
class LOOP_CNT:

    @staticmethod
    def description():
        return ['%5s' % ('CNT',),'%5s' % ('----',)]

    @staticmethod
    def decode(LOOP_CNT):

        FIELD_CNT = (LOOP_CNT & PRISM.LOOP_CNT_CNT) >> PRISM.LOOP_CNT_CNT_OFFSET

        return ['%5s' % (ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class LOOP_CNT_ACTUAL:

    @staticmethod
    def description():
        return ['%5s' % ('CNT',),'%5s' % ('----',)]

    @staticmethod
    def decode(LOOP_CNT_ACTUAL):

        FIELD_CNT = (LOOP_CNT_ACTUAL & PRISM.LOOP_CNT_ACTUAL_CNT) >> PRISM.LOOP_CNT_ACTUAL_CNT_OFFSET

        return ['%5s' % (ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class MEMDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MEMDAT):

        FIELD_DAT = (MEMDAT & PRISM.MEMDAT_DAT) >> PRISM.MEMDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class MEMDAT_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(MEMDAT_P):

        FIELD_ADR = (MEMDAT_P & PRISM.MEMDAT_P_ADR) >> PRISM.MEMDAT_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class MEM_CSR:

    @staticmethod
    def description():
        return ['%7s%7s%8s%8s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s' % ('RSTCPU', 'RSTUTP', 'BIST_ER', 'CPU_ERR', 'CCEMP_N', 'CCUND', 'CCOVF', 'CREMP_N', 'CRUND', 'CROVF', 'CFEMP_N', 'CFUND', 'CFOVF', 'WFEMP_N', 'WFUND', 'WFOVF', 'RFEMP_N', 'RFUND', 'RFOVF', 'AFEMP_N', 'AFUND', 'AFOVF'),'%7s%7s%8s%8s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s' % ('------', '------', '-------', '-------', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----')]

    @staticmethod
    def decode(MEM_CSR):

        FIELD_RSTCPU = (MEM_CSR & PRISM.MEM_CSR_RSTCPU) >> PRISM.MEM_CSR_RSTCPU_OFFSET
        FIELD_RSTUTP = (MEM_CSR & PRISM.MEM_CSR_RSTUTP) >> PRISM.MEM_CSR_RSTUTP_OFFSET
        FIELD_BIST_ER = (MEM_CSR & PRISM.MEM_CSR_BIST_ER) >> PRISM.MEM_CSR_BIST_ER_OFFSET
        FIELD_CPU_ERR = (MEM_CSR & PRISM.MEM_CSR_CPU_ERR) >> PRISM.MEM_CSR_CPU_ERR_OFFSET
        FIELD_CCEMP_N = (MEM_CSR & PRISM.MEM_CSR_CCEMP_N) >> PRISM.MEM_CSR_CCEMP_N_OFFSET
        FIELD_CCUND = (MEM_CSR & PRISM.MEM_CSR_CCUND) >> PRISM.MEM_CSR_CCUND_OFFSET
        FIELD_CCOVF = (MEM_CSR & PRISM.MEM_CSR_CCOVF) >> PRISM.MEM_CSR_CCOVF_OFFSET
        FIELD_CREMP_N = (MEM_CSR & PRISM.MEM_CSR_CREMP_N) >> PRISM.MEM_CSR_CREMP_N_OFFSET
        FIELD_CRUND = (MEM_CSR & PRISM.MEM_CSR_CRUND) >> PRISM.MEM_CSR_CRUND_OFFSET
        FIELD_CROVF = (MEM_CSR & PRISM.MEM_CSR_CROVF) >> PRISM.MEM_CSR_CROVF_OFFSET
        FIELD_CFEMP_N = (MEM_CSR & PRISM.MEM_CSR_CFEMP_N) >> PRISM.MEM_CSR_CFEMP_N_OFFSET
        FIELD_CFUND = (MEM_CSR & PRISM.MEM_CSR_CFUND) >> PRISM.MEM_CSR_CFUND_OFFSET
        FIELD_CFOVF = (MEM_CSR & PRISM.MEM_CSR_CFOVF) >> PRISM.MEM_CSR_CFOVF_OFFSET
        FIELD_WFEMP_N = (MEM_CSR & PRISM.MEM_CSR_WFEMP_N) >> PRISM.MEM_CSR_WFEMP_N_OFFSET
        FIELD_WFUND = (MEM_CSR & PRISM.MEM_CSR_WFUND) >> PRISM.MEM_CSR_WFUND_OFFSET
        FIELD_WFOVF = (MEM_CSR & PRISM.MEM_CSR_WFOVF) >> PRISM.MEM_CSR_WFOVF_OFFSET
        FIELD_RFEMP_N = (MEM_CSR & PRISM.MEM_CSR_RFEMP_N) >> PRISM.MEM_CSR_RFEMP_N_OFFSET
        FIELD_RFUND = (MEM_CSR & PRISM.MEM_CSR_RFUND) >> PRISM.MEM_CSR_RFUND_OFFSET
        FIELD_RFOVF = (MEM_CSR & PRISM.MEM_CSR_RFOVF) >> PRISM.MEM_CSR_RFOVF_OFFSET
        FIELD_AFEMP_N = (MEM_CSR & PRISM.MEM_CSR_AFEMP_N) >> PRISM.MEM_CSR_AFEMP_N_OFFSET
        FIELD_AFUND = (MEM_CSR & PRISM.MEM_CSR_AFUND) >> PRISM.MEM_CSR_AFUND_OFFSET
        FIELD_AFOVF = (MEM_CSR & PRISM.MEM_CSR_AFOVF) >> PRISM.MEM_CSR_AFOVF_OFFSET

        return ['%7s%7s%8s%8s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s' % (ltoa(FIELD_RSTCPU)[-1:],ltoa(FIELD_RSTUTP)[-1:],ltoa(FIELD_BIST_ER)[-1:],ltoa(FIELD_CPU_ERR)[-1:],ltoa(FIELD_CCEMP_N)[-1:],ltoa(FIELD_CCUND)[-1:],ltoa(FIELD_CCOVF)[-1:],ltoa(FIELD_CREMP_N)[-1:],ltoa(FIELD_CRUND)[-1:],ltoa(FIELD_CROVF)[-1:],ltoa(FIELD_CFEMP_N)[-1:],ltoa(FIELD_CFUND)[-1:],ltoa(FIELD_CFOVF)[-1:],ltoa(FIELD_WFEMP_N)[-1:],ltoa(FIELD_WFUND)[-1:],ltoa(FIELD_WFOVF)[-1:],ltoa(FIELD_RFEMP_N)[-1:],ltoa(FIELD_RFUND)[-1:],ltoa(FIELD_RFOVF)[-1:],ltoa(FIELD_AFEMP_N)[-1:],ltoa(FIELD_AFUND)[-1:],ltoa(FIELD_AFOVF)[-1:])]

################################################################################
#
class MEM_DBG:

    @staticmethod
    def description():
        return ['%7s%7s' % ('ARB_SM', 'UTP_SM'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(MEM_DBG):

        FIELD_ARB_SM = (MEM_DBG & PRISM.MEM_DBG_ARB_SM) >> PRISM.MEM_DBG_ARB_SM_OFFSET
        FIELD_UTP_SM = (MEM_DBG & PRISM.MEM_DBG_UTP_SM) >> PRISM.MEM_DBG_UTP_SM_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_ARB_SM)[-1:],ltoa(FIELD_UTP_SM)[-1:])]

################################################################################
#
class NUM_AVG:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(NUM_AVG):

        FIELD_DAT = (NUM_AVG & PRISM.NUM_AVG_DAT) >> PRISM.NUM_AVG_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class NUM_AVG_ACTUAL:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(NUM_AVG_ACTUAL):

        FIELD_DAT = (NUM_AVG_ACTUAL & PRISM.NUM_AVG_ACTUAL_DAT) >> PRISM.NUM_AVG_ACTUAL_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class PWRDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PWRDAT):

        FIELD_DAT = (PWRDAT & PRISM.PWRDAT_DAT) >> PRISM.PWRDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class PWRDAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PWRDAT_P):

        FIELD_ADR = (PWRDAT_P & PRISM.PWRDAT_P_ADR) >> PRISM.PWRDAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class PWRHLD:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PWRHLD):

        FIELD_VAL = (PWRHLD & PRISM.PWRHLD_VAL) >> PRISM.PWRHLD_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PWRWIN:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PWRWIN):

        FIELD_VAL = (PWRWIN & PRISM.PWRWIN_VAL) >> PRISM.PWRWIN_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class REL_1_STIME:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(REL_1_STIME):

        FIELD_VAL = (REL_1_STIME & PRISM.REL_1_STIME_VAL) >> PRISM.REL_1_STIME_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class REL_2_STIME:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(REL_2_STIME):

        FIELD_VAL = (REL_2_STIME & PRISM.REL_2_STIME_VAL) >> PRISM.REL_2_STIME_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class REL_CHN:

    @staticmethod
    def description():
        return ['%14s%14s%18s%16s%15s%13s%21s%21s%8s%21s%21s%8s%16s%15s%12s%12s%9s%9s%14s%9s%9s' % ('NU_ADC_400_TP', 'NU_ADC_400_SE', 'NU_ADC_400_DC_CPL', 'FLTR_BP_300_OUT', 'FLTR_BP_300_IN', 'FLTR_BYP_OUT', 'NU_ADC_400_XFRM_OUTN', 'NU_ADC_400_XFRM_OUTP', 'ADC_400', 'NU_ADC_250_XFRM_OUTN', 'NU_ADC_250_XFRM_OUTP', 'ADC_250', 'FLTR_BP_120_OUT', 'FLTR_BP_120_IN', 'FLTR_BYP_IN', 'COAX_CD_COM', 'COAX_IFD', 'COAX_IFC', 'COAX_IFAB_COM', 'COAX_IFB', 'COAX_IFA'),'%14s%14s%18s%16s%15s%13s%21s%21s%8s%21s%21s%8s%16s%15s%12s%12s%9s%9s%14s%9s%9s' % ('-------------', '-------------', '-----------------', '---------------', '--------------', '------------', '--------------------', '--------------------', '-------', '--------------------', '--------------------', '-------', '---------------', '--------------', '-----------', '-----------', '--------', '--------', '-------------', '--------', '--------')]

    @staticmethod
    def decode(REL_CHN):

        FIELD_NU_ADC_400_TP = (REL_CHN & PRISM.REL_CHN_NU_ADC_400_TP) >> PRISM.REL_CHN_NU_ADC_400_TP_OFFSET
        FIELD_NU_ADC_400_SE = (REL_CHN & PRISM.REL_CHN_NU_ADC_400_SE) >> PRISM.REL_CHN_NU_ADC_400_SE_OFFSET
        FIELD_NU_ADC_400_DC_CPL = (REL_CHN & PRISM.REL_CHN_NU_ADC_400_DC_CPL) >> PRISM.REL_CHN_NU_ADC_400_DC_CPL_OFFSET
        FIELD_FLTR_BP_300_OUT = (REL_CHN & PRISM.REL_CHN_FLTR_BP_300_OUT) >> PRISM.REL_CHN_FLTR_BP_300_OUT_OFFSET
        FIELD_FLTR_BP_300_IN = (REL_CHN & PRISM.REL_CHN_FLTR_BP_300_IN) >> PRISM.REL_CHN_FLTR_BP_300_IN_OFFSET
        FIELD_FLTR_BYP_OUT = (REL_CHN & PRISM.REL_CHN_FLTR_BYP_OUT) >> PRISM.REL_CHN_FLTR_BYP_OUT_OFFSET
        FIELD_NU_ADC_400_XFRM_OUTN = (REL_CHN & PRISM.REL_CHN_NU_ADC_400_XFRM_OUTN) >> PRISM.REL_CHN_NU_ADC_400_XFRM_OUTN_OFFSET
        FIELD_NU_ADC_400_XFRM_OUTP = (REL_CHN & PRISM.REL_CHN_NU_ADC_400_XFRM_OUTP) >> PRISM.REL_CHN_NU_ADC_400_XFRM_OUTP_OFFSET
        FIELD_ADC_400 = (REL_CHN & PRISM.REL_CHN_ADC_400) >> PRISM.REL_CHN_ADC_400_OFFSET
        FIELD_NU_ADC_250_XFRM_OUTN = (REL_CHN & PRISM.REL_CHN_NU_ADC_250_XFRM_OUTN) >> PRISM.REL_CHN_NU_ADC_250_XFRM_OUTN_OFFSET
        FIELD_NU_ADC_250_XFRM_OUTP = (REL_CHN & PRISM.REL_CHN_NU_ADC_250_XFRM_OUTP) >> PRISM.REL_CHN_NU_ADC_250_XFRM_OUTP_OFFSET
        FIELD_ADC_250 = (REL_CHN & PRISM.REL_CHN_ADC_250) >> PRISM.REL_CHN_ADC_250_OFFSET
        FIELD_FLTR_BP_120_OUT = (REL_CHN & PRISM.REL_CHN_FLTR_BP_120_OUT) >> PRISM.REL_CHN_FLTR_BP_120_OUT_OFFSET
        FIELD_FLTR_BP_120_IN = (REL_CHN & PRISM.REL_CHN_FLTR_BP_120_IN) >> PRISM.REL_CHN_FLTR_BP_120_IN_OFFSET
        FIELD_FLTR_BYP_IN = (REL_CHN & PRISM.REL_CHN_FLTR_BYP_IN) >> PRISM.REL_CHN_FLTR_BYP_IN_OFFSET
        FIELD_COAX_CD_COM = (REL_CHN & PRISM.REL_CHN_COAX_CD_COM) >> PRISM.REL_CHN_COAX_CD_COM_OFFSET
        FIELD_COAX_IFD = (REL_CHN & PRISM.REL_CHN_COAX_IFD) >> PRISM.REL_CHN_COAX_IFD_OFFSET
        FIELD_COAX_IFC = (REL_CHN & PRISM.REL_CHN_COAX_IFC) >> PRISM.REL_CHN_COAX_IFC_OFFSET
        FIELD_COAX_IFAB_COM = (REL_CHN & PRISM.REL_CHN_COAX_IFAB_COM) >> PRISM.REL_CHN_COAX_IFAB_COM_OFFSET
        FIELD_COAX_IFB = (REL_CHN & PRISM.REL_CHN_COAX_IFB) >> PRISM.REL_CHN_COAX_IFB_OFFSET
        FIELD_COAX_IFA = (REL_CHN & PRISM.REL_CHN_COAX_IFA) >> PRISM.REL_CHN_COAX_IFA_OFFSET

        return ['%14s%14s%18s%16s%15s%13s%21s%21s%8s%21s%21s%8s%16s%15s%12s%12s%9s%9s%14s%9s%9s' % (ltoa(FIELD_NU_ADC_400_TP)[-1:],ltoa(FIELD_NU_ADC_400_SE)[-1:],ltoa(FIELD_NU_ADC_400_DC_CPL)[-1:],ltoa(FIELD_FLTR_BP_300_OUT)[-1:],ltoa(FIELD_FLTR_BP_300_IN)[-1:],ltoa(FIELD_FLTR_BYP_OUT)[-1:],ltoa(FIELD_NU_ADC_400_XFRM_OUTN)[-1:],ltoa(FIELD_NU_ADC_400_XFRM_OUTP)[-1:],ltoa(FIELD_ADC_400)[-1:],ltoa(FIELD_NU_ADC_250_XFRM_OUTN)[-1:],ltoa(FIELD_NU_ADC_250_XFRM_OUTP)[-1:],ltoa(FIELD_ADC_250)[-1:],ltoa(FIELD_FLTR_BP_120_OUT)[-1:],ltoa(FIELD_FLTR_BP_120_IN)[-1:],ltoa(FIELD_FLTR_BYP_IN)[-1:],ltoa(FIELD_COAX_CD_COM)[-1:],ltoa(FIELD_COAX_IFD)[-1:],ltoa(FIELD_COAX_IFC)[-1:],ltoa(FIELD_COAX_IFAB_COM)[-1:],ltoa(FIELD_COAX_IFB)[-1:],ltoa(FIELD_COAX_IFA)[-1:])]

################################################################################
#
class REL_CSR:

    @staticmethod
    def description():
        return ['%8s%8s' % ('BSY_CHN', 'BSY_GBL'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(REL_CSR):

        FIELD_BSY_CHN = (REL_CSR & PRISM.REL_CSR_BSY_CHN) >> PRISM.REL_CSR_BSY_CHN_OFFSET
        FIELD_BSY_GBL = (REL_CSR & PRISM.REL_CSR_BSY_GBL) >> PRISM.REL_CSR_BSY_GBL_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_BSY_CHN)[-1:],ltoa(FIELD_BSY_GBL)[-1:])]

################################################################################
#
class REL_DLY:

    @staticmethod
    def description():
        return ['%8s' % ('REL_DEL',),'%8s' % ('-------',)]

    @staticmethod
    def decode(REL_DLY):

        FIELD_REL_DEL = (REL_DLY & PRISM.REL_DLY_REL_DEL) >> PRISM.REL_DLY_REL_DEL_OFFSET

        return ['%8s' % (ltoa(FIELD_REL_DEL)[-3:])]

################################################################################
#
class REL_GBL:

    @staticmethod
    def description():
        return ['%13s%10s%10s' % ('COAX_CAL_COM', 'COAX_CALB', 'COAX_CALA'),'%13s%10s%10s' % ('------------', '---------', '---------')]

    @staticmethod
    def decode(REL_GBL):

        FIELD_COAX_CAL_COM = (REL_GBL & PRISM.REL_GBL_COAX_CAL_COM) >> PRISM.REL_GBL_COAX_CAL_COM_OFFSET
        FIELD_COAX_CALB = (REL_GBL & PRISM.REL_GBL_COAX_CALB) >> PRISM.REL_GBL_COAX_CALB_OFFSET
        FIELD_COAX_CALA = (REL_GBL & PRISM.REL_GBL_COAX_CALA) >> PRISM.REL_GBL_COAX_CALA_OFFSET

        return ['%13s%10s%10s' % (ltoa(FIELD_COAX_CAL_COM)[-1:],ltoa(FIELD_COAX_CALB)[-1:],ltoa(FIELD_COAX_CALA)[-1:])]

################################################################################
#
class RSRC_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSRC_MSK):

        FIELD_DATA = (RSRC_MSK & CPIN.RSRC_MSK_DATA) >> CPIN.RSRC_MSK_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class RSRC_MSK_P:

    @staticmethod
    def description():
        return ['%14s%14s%5s%4s%4s' % ('SBUS_LFSR_SPD', 'SBUS_LFSR_ERR', 'MAXR', 'CLR', 'ADR'),'%14s%14s%5s%4s%4s' % ('-------------', '-------------', '----', '---', '---')]

    @staticmethod
    def decode(RSRC_MSK_P):

        FIELD_SBUS_LFSR_SPD = (RSRC_MSK_P & CPIN.RSRC_MSK_P_SBUS_LFSR_SPD) >> CPIN.RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET
        FIELD_SBUS_LFSR_ERR = (RSRC_MSK_P & CPIN.RSRC_MSK_P_SBUS_LFSR_ERR) >> CPIN.RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET
        FIELD_MAXR = (RSRC_MSK_P & CPIN.RSRC_MSK_P_MAXR) >> CPIN.RSRC_MSK_P_MAXR_OFFSET
        FIELD_CLR = (RSRC_MSK_P & CPIN.RSRC_MSK_P_CLR) >> CPIN.RSRC_MSK_P_CLR_OFFSET
        FIELD_ADR = (RSRC_MSK_P & CPIN.RSRC_MSK_P_ADR) >> CPIN.RSRC_MSK_P_ADR_OFFSET

        return ['%14s%14s%5s%4s%4s' % (ltoa(FIELD_SBUS_LFSR_SPD)[-1:],ltoa(FIELD_SBUS_LFSR_ERR)[-1:],ltoa(FIELD_MAXR)[-3:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class RSSI:

    @staticmethod
    def description():
        return ['%7s%5s%5s' % ('POSEDG', 'WIN2', 'WIN1'),'%7s%5s%5s' % ('------', '----', '----')]

    @staticmethod
    def decode(RSSI):

        FIELD_POSEDG = (RSSI & PRISM.RSSI_POSEDG) >> PRISM.RSSI_POSEDG_OFFSET
        FIELD_WIN2 = (RSSI & PRISM.RSSI_WIN2) >> PRISM.RSSI_WIN2_OFFSET
        FIELD_WIN1 = (RSSI & PRISM.RSSI_WIN1) >> PRISM.RSSI_WIN1_OFFSET

        return ['%7s%5s%5s' % (ltoa(FIELD_POSEDG)[-1:],ltoa(FIELD_WIN2)[-3:],ltoa(FIELD_WIN1)[-3:])]

################################################################################
#
class RST:

    @staticmethod
    def description():
        return ['%12s%12s%4s' % ('SRC_DDS_PWD', 'DSP_CLK_ENA', 'MEM'),'%12s%12s%4s' % ('-----------', '-----------', '---')]

    @staticmethod
    def decode(RST):

        FIELD_SRC_DDS_PWD = (RST & PRISM.RST_SRC_DDS_PWD) >> PRISM.RST_SRC_DDS_PWD_OFFSET
        FIELD_DSP_CLK_ENA = (RST & PRISM.RST_DSP_CLK_ENA) >> PRISM.RST_DSP_CLK_ENA_OFFSET
        FIELD_MEM = (RST & PRISM.RST_MEM) >> PRISM.RST_MEM_OFFSET

        return ['%12s%12s%4s' % (ltoa(FIELD_SRC_DDS_PWD)[-1:],ltoa(FIELD_DSP_CLK_ENA)[-1:],ltoa(FIELD_MEM)[-1:])]

################################################################################
#
class SBSLV_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(SBSLV_REV):

        FIELD_MAJOR = (SBSLV_REV & PRISM.SBSLV_REV_MAJOR) >> PRISM.SBSLV_REV_MAJOR_OFFSET
        FIELD_MINOR = (SBSLV_REV & PRISM.SBSLV_REV_MINOR) >> PRISM.SBSLV_REV_MINOR_OFFSET
        FIELD_REV = (SBSLV_REV & PRISM.SBSLV_REV_REV) >> PRISM.SBSLV_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class SBUS_CTL:

    @staticmethod
    def description():
        return ['%4s%7s%7s%5s%4s' % ('RST', 'ST_DSQ', 'ST_STP', 'EEVL', 'TMO'),'%4s%7s%7s%5s%4s' % ('---', '------', '------', '----', '---')]

    @staticmethod
    def decode(SBUS_CTL):

        FIELD_RST = (SBUS_CTL & CPIN.SBUS_CTL_RST) >> CPIN.SBUS_CTL_RST_OFFSET
        FIELD_ST_DSQ = (SBUS_CTL & CPIN.SBUS_CTL_ST_DSQ) >> CPIN.SBUS_CTL_ST_DSQ_OFFSET
        FIELD_ST_STP = (SBUS_CTL & CPIN.SBUS_CTL_ST_STP) >> CPIN.SBUS_CTL_ST_STP_OFFSET
        FIELD_EEVL = (SBUS_CTL & CPIN.SBUS_CTL_EEVL) >> CPIN.SBUS_CTL_EEVL_OFFSET
        FIELD_TMO = (SBUS_CTL & CPIN.SBUS_CTL_TMO) >> CPIN.SBUS_CTL_TMO_OFFSET

        return ['%4s%7s%7s%5s%4s' % (ltoa(FIELD_RST)[-1:],ltoa(FIELD_ST_DSQ)[-1:],ltoa(FIELD_ST_STP)[-1:],ltoa(FIELD_EEVL)[-1:],ltoa(FIELD_TMO)[-2:])]

################################################################################
#
class SBUS_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSR):

        FIELD_SEED = (SBUS_LFSR & CPIN.SBUS_LFSR_SEED) >> CPIN.SBUS_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SBUS_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSRU):

        FIELD_SEED = (SBUS_LFSRU & CPIN.SBUS_LFSRU_SEED) >> CPIN.SBUS_LFSRU_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SBUS_STAT:

    @staticmethod
    def description():
        return ['%7s%4s%5s%6s%7s%7s%6s%6s%9s%7s' % ('CMQ_ST', 'REF', 'RATE', 'RD_TO', 'SB_ERR', 'SB_HLD', 'P0_TO', 'SB_TO', 'LFSR_ERR', 'SB_OFF'),'%7s%4s%5s%6s%7s%7s%6s%6s%9s%7s' % ('------', '---', '----', '-----', '------', '------', '-----', '-----', '--------', '------')]

    @staticmethod
    def decode(SBUS_STAT):

        FIELD_CMQ_ST = (SBUS_STAT & CPIN.SBUS_STAT_CMQ_ST) >> CPIN.SBUS_STAT_CMQ_ST_OFFSET
        FIELD_REF = (SBUS_STAT & CPIN.SBUS_STAT_REF) >> CPIN.SBUS_STAT_REF_OFFSET
        FIELD_RATE = (SBUS_STAT & CPIN.SBUS_STAT_RATE) >> CPIN.SBUS_STAT_RATE_OFFSET
        FIELD_RD_TO = (SBUS_STAT & CPIN.SBUS_STAT_RD_TO) >> CPIN.SBUS_STAT_RD_TO_OFFSET
        FIELD_SB_ERR = (SBUS_STAT & CPIN.SBUS_STAT_SB_ERR) >> CPIN.SBUS_STAT_SB_ERR_OFFSET
        FIELD_SB_HLD = (SBUS_STAT & CPIN.SBUS_STAT_SB_HLD) >> CPIN.SBUS_STAT_SB_HLD_OFFSET
        FIELD_P0_TO = (SBUS_STAT & CPIN.SBUS_STAT_P0_TO) >> CPIN.SBUS_STAT_P0_TO_OFFSET
        FIELD_SB_TO = (SBUS_STAT & CPIN.SBUS_STAT_SB_TO) >> CPIN.SBUS_STAT_SB_TO_OFFSET
        FIELD_LFSR_ERR = (SBUS_STAT & CPIN.SBUS_STAT_LFSR_ERR) >> CPIN.SBUS_STAT_LFSR_ERR_OFFSET
        FIELD_SB_OFF = (SBUS_STAT & CPIN.SBUS_STAT_SB_OFF) >> CPIN.SBUS_STAT_SB_OFF_OFFSET

        return ['%7s%4s%5s%6s%7s%7s%6s%6s%9s%7s' % (ltoa(FIELD_CMQ_ST)[-1:],ltoa(FIELD_REF)[-1:],ltoa(FIELD_RATE)[-1:],ltoa(FIELD_RD_TO)[-1:],ltoa(FIELD_SB_ERR)[-1:],ltoa(FIELD_SB_HLD)[-1:],ltoa(FIELD_P0_TO)[-1:],ltoa(FIELD_SB_TO)[-1:],ltoa(FIELD_LFSR_ERR)[-1:],ltoa(FIELD_SB_OFF)[-1:])]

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
class SEG_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SEG_LFSR):

        FIELD_SEED = (SEG_LFSR & CPIN.SEG_LFSR_SEED) >> CPIN.SEG_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SEG_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SEG_LFSRU):

        FIELD_SEED = (SEG_LFSRU & CPIN.SEG_LFSRU_SEED) >> CPIN.SEG_LFSRU_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SEG_STATL:

    @staticmethod
    def description():
        return ['%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % ('PBITS', 'STL_STP', 'STL_DSQ', 'DMA_ERR', 'DMA_BUSY', 'STP_ERR', 'STP_BUSY', 'SEG_ERR', 'SGB_OFF', 'DSQ_ERR', 'DSQ_BUSY', 'MF_DATA', 'DAC_NZ'),'%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % ('-----', '-------', '-------', '-------', '--------', '-------', '--------', '-------', '-------', '-------', '--------', '-------', '------')]

    @staticmethod
    def decode(SEG_STATL):

        FIELD_PBITS = (SEG_STATL & CPIN.SEG_STATL_PBITS) >> CPIN.SEG_STATL_PBITS_OFFSET
        FIELD_STL_STP = (SEG_STATL & CPIN.SEG_STATL_STL_STP) >> CPIN.SEG_STATL_STL_STP_OFFSET
        FIELD_STL_DSQ = (SEG_STATL & CPIN.SEG_STATL_STL_DSQ) >> CPIN.SEG_STATL_STL_DSQ_OFFSET
        FIELD_DMA_ERR = (SEG_STATL & CPIN.SEG_STATL_DMA_ERR) >> CPIN.SEG_STATL_DMA_ERR_OFFSET
        FIELD_DMA_BUSY = (SEG_STATL & CPIN.SEG_STATL_DMA_BUSY) >> CPIN.SEG_STATL_DMA_BUSY_OFFSET
        FIELD_STP_ERR = (SEG_STATL & CPIN.SEG_STATL_STP_ERR) >> CPIN.SEG_STATL_STP_ERR_OFFSET
        FIELD_STP_BUSY = (SEG_STATL & CPIN.SEG_STATL_STP_BUSY) >> CPIN.SEG_STATL_STP_BUSY_OFFSET
        FIELD_SEG_ERR = (SEG_STATL & CPIN.SEG_STATL_SEG_ERR) >> CPIN.SEG_STATL_SEG_ERR_OFFSET
        FIELD_SGB_OFF = (SEG_STATL & CPIN.SEG_STATL_SGB_OFF) >> CPIN.SEG_STATL_SGB_OFF_OFFSET
        FIELD_DSQ_ERR = (SEG_STATL & CPIN.SEG_STATL_DSQ_ERR) >> CPIN.SEG_STATL_DSQ_ERR_OFFSET
        FIELD_DSQ_BUSY = (SEG_STATL & CPIN.SEG_STATL_DSQ_BUSY) >> CPIN.SEG_STATL_DSQ_BUSY_OFFSET
        FIELD_MF_DATA = (SEG_STATL & CPIN.SEG_STATL_MF_DATA) >> CPIN.SEG_STATL_MF_DATA_OFFSET
        FIELD_DAC_NZ = (SEG_STATL & CPIN.SEG_STATL_DAC_NZ) >> CPIN.SEG_STATL_DAC_NZ_OFFSET

        return ['%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % (ltoa(FIELD_PBITS)[-4:],ltoa(FIELD_STL_STP)[-1:],ltoa(FIELD_STL_DSQ)[-1:],ltoa(FIELD_DMA_ERR)[-1:],ltoa(FIELD_DMA_BUSY)[-1:],ltoa(FIELD_STP_ERR)[-1:],ltoa(FIELD_STP_BUSY)[-1:],ltoa(FIELD_SEG_ERR)[-1:],ltoa(FIELD_SGB_OFF)[-1:],ltoa(FIELD_DSQ_ERR)[-1:],ltoa(FIELD_DSQ_BUSY)[-1:],ltoa(FIELD_MF_DATA)[-1:],ltoa(FIELD_DAC_NZ)[-1:])]

################################################################################
#
class SEG_STATU:

    @staticmethod
    def description():
        return ['%4s%7s' % ('TAG', 'PBITS'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(SEG_STATU):

        FIELD_TAG = (SEG_STATU & CPIN.SEG_STATU_TAG) >> CPIN.SEG_STATU_TAG_OFFSET
        FIELD_PBITS = (SEG_STATU & CPIN.SEG_STATU_PBITS) >> CPIN.SEG_STATU_PBITS_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_TAG)[-2:],ltoa(FIELD_PBITS)[-6:])]

################################################################################
#
class SLV:

    @staticmethod
    def description():
        return ['%8s%7s' % ('FPGASLV', 'CH1TRG'),'%8s%7s' % ('-------', '------')]

    @staticmethod
    def decode(SLV):

        FIELD_FPGASLV = (SLV & PRISM.SLV_FPGASLV) >> PRISM.SLV_FPGASLV_OFFSET
        FIELD_CH1TRG = (SLV & PRISM.SLV_CH1TRG) >> PRISM.SLV_CH1TRG_OFFSET

        return ['%8s%7s' % (ltoa(FIELD_FPGASLV)[-1:],ltoa(FIELD_CH1TRG)[-1:])]

################################################################################
#
class SMP_ADR:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SMP_ADR):

        FIELD_ADR = (SMP_ADR & PRISM.SMP_ADR_ADR) >> PRISM.SMP_ADR_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class SMP_LEN:

    @staticmethod
    def description():
        return ['%8s' % ('LEN',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SMP_LEN):

        FIELD_LEN = (SMP_LEN & PRISM.SMP_LEN_LEN) >> PRISM.SMP_LEN_LEN_OFFSET

        return ['%8s' % (ltoa(FIELD_LEN)[-7:])]

################################################################################
#
class SMP_LEN_ACTUAL:

    @staticmethod
    def description():
        return ['%8s' % ('LEN',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SMP_LEN_ACTUAL):

        FIELD_LEN = (SMP_LEN_ACTUAL & PRISM.SMP_LEN_ACTUAL_LEN) >> PRISM.SMP_LEN_ACTUAL_LEN_OFFSET

        return ['%8s' % (ltoa(FIELD_LEN)[-7:])]

################################################################################
#
class SPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'SFL_SEL', 'MODE', 'GLBL_OE', 'PORT', 'HALF_SPEED', 'SPEED'),'%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('----', '---', '------', '------', '------', '-------', '----', '-------', '----', '----------', '-----')]

    @staticmethod
    def decode(SPI_CSR):

        FIELD_BUSY = (SPI_CSR & CPIN.SPI_CSR_BUSY) >> CPIN.SPI_CSR_BUSY_OFFSET
        FIELD_SM = (SPI_CSR & CPIN.SPI_CSR_SM) >> CPIN.SPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (SPI_CSR & CPIN.SPI_CSR_RD_PTR) >> CPIN.SPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (SPI_CSR & CPIN.SPI_CSR_RD_ERR) >> CPIN.SPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (SPI_CSR & CPIN.SPI_CSR_WR_ERR) >> CPIN.SPI_CSR_WR_ERR_OFFSET
        FIELD_SFL_SEL = (SPI_CSR & CPIN.SPI_CSR_SFL_SEL) >> CPIN.SPI_CSR_SFL_SEL_OFFSET
        FIELD_MODE = (SPI_CSR & CPIN.SPI_CSR_MODE) >> CPIN.SPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (SPI_CSR & CPIN.SPI_CSR_GLBL_OE) >> CPIN.SPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (SPI_CSR & CPIN.SPI_CSR_PORT) >> CPIN.SPI_CSR_PORT_OFFSET
        FIELD_HALF_SPEED = (SPI_CSR & CPIN.SPI_CSR_HALF_SPEED) >> CPIN.SPI_CSR_HALF_SPEED_OFFSET
        FIELD_SPEED = (SPI_CSR & CPIN.SPI_CSR_SPEED) >> CPIN.SPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SFL_SEL)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_HALF_SPEED)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class SPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SPI_RD):

        FIELD_DAT = (SPI_RD & CPIN.SPI_RD_DAT) >> CPIN.SPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class SPI_RD_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SPI_RD_DMA):

        FIELD_DAT = (SPI_RD_DMA & CPIN.SPI_RD_DMA_DAT) >> CPIN.SPI_RD_DMA_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class SPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(SPI_WR):

        FIELD_RD_RST = (SPI_WR & CPIN.SPI_WR_RD_RST) >> CPIN.SPI_WR_RD_RST_OFFSET
        FIELD_CS = (SPI_WR & CPIN.SPI_WR_CS) >> CPIN.SPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (SPI_WR & CPIN.SPI_WR_SHFT_CNT) >> CPIN.SPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (SPI_WR & CPIN.SPI_WR_BYTE2) >> CPIN.SPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (SPI_WR & CPIN.SPI_WR_BYTE1) >> CPIN.SPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (SPI_WR & CPIN.SPI_WR_BYTE0) >> CPIN.SPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class SRC_CSR:

    @staticmethod
    def description():
        return ['%13s%11s%13s%20s%11s%12s%12s%14s%13s%15s%15s%16s%12s%13s%7s%4s%8s%9s%7s' % ('CFRX_INVALID', 'CFRX_DIRTY', 'DDS_FREQ_OVR', 'DDS_ASF_CAL_UNF_OVF', 'BP_NEXT_EN', 'BP_START_EN', 'SEQ_MEM_OVR', 'STRT_TRIG_ERR', 'NXT_TRIG_ERR', 'TRIG_WHEN_BUSY', 'TRIG_NOT_ARMED', 'DDS_ASF_CAL_DIS', 'SW_NXT_TRIG', 'SW_STRT_TRIG', 'RUN_ST', 'ARM', 'TONE_EN', 'SEQ_BUSY', 'DPBUSY'),'%13s%11s%13s%20s%11s%12s%12s%14s%13s%15s%15s%16s%12s%13s%7s%4s%8s%9s%7s' % ('------------', '----------', '------------', '-------------------', '----------', '-----------', '-----------', '-------------', '------------', '--------------', '--------------', '---------------', '-----------', '------------', '------', '---', '-------', '--------', '------')]

    @staticmethod
    def decode(SRC_CSR):

        FIELD_CFRX_INVALID = (SRC_CSR & PRISM.SRC_CSR_CFRX_INVALID) >> PRISM.SRC_CSR_CFRX_INVALID_OFFSET
        FIELD_CFRX_DIRTY = (SRC_CSR & PRISM.SRC_CSR_CFRX_DIRTY) >> PRISM.SRC_CSR_CFRX_DIRTY_OFFSET
        FIELD_DDS_FREQ_OVR = (SRC_CSR & PRISM.SRC_CSR_DDS_FREQ_OVR) >> PRISM.SRC_CSR_DDS_FREQ_OVR_OFFSET
        FIELD_DDS_ASF_CAL_UNF_OVF = (SRC_CSR & PRISM.SRC_CSR_DDS_ASF_CAL_UNF_OVF) >> PRISM.SRC_CSR_DDS_ASF_CAL_UNF_OVF_OFFSET
        FIELD_BP_NEXT_EN = (SRC_CSR & PRISM.SRC_CSR_BP_NEXT_EN) >> PRISM.SRC_CSR_BP_NEXT_EN_OFFSET
        FIELD_BP_START_EN = (SRC_CSR & PRISM.SRC_CSR_BP_START_EN) >> PRISM.SRC_CSR_BP_START_EN_OFFSET
        FIELD_SEQ_MEM_OVR = (SRC_CSR & PRISM.SRC_CSR_SEQ_MEM_OVR) >> PRISM.SRC_CSR_SEQ_MEM_OVR_OFFSET
        FIELD_STRT_TRIG_ERR = (SRC_CSR & PRISM.SRC_CSR_STRT_TRIG_ERR) >> PRISM.SRC_CSR_STRT_TRIG_ERR_OFFSET
        FIELD_NXT_TRIG_ERR = (SRC_CSR & PRISM.SRC_CSR_NXT_TRIG_ERR) >> PRISM.SRC_CSR_NXT_TRIG_ERR_OFFSET
        FIELD_TRIG_WHEN_BUSY = (SRC_CSR & PRISM.SRC_CSR_TRIG_WHEN_BUSY) >> PRISM.SRC_CSR_TRIG_WHEN_BUSY_OFFSET
        FIELD_TRIG_NOT_ARMED = (SRC_CSR & PRISM.SRC_CSR_TRIG_NOT_ARMED) >> PRISM.SRC_CSR_TRIG_NOT_ARMED_OFFSET
        FIELD_DDS_ASF_CAL_DIS = (SRC_CSR & PRISM.SRC_CSR_DDS_ASF_CAL_DIS) >> PRISM.SRC_CSR_DDS_ASF_CAL_DIS_OFFSET
        FIELD_SW_NXT_TRIG = (SRC_CSR & PRISM.SRC_CSR_SW_NXT_TRIG) >> PRISM.SRC_CSR_SW_NXT_TRIG_OFFSET
        FIELD_SW_STRT_TRIG = (SRC_CSR & PRISM.SRC_CSR_SW_STRT_TRIG) >> PRISM.SRC_CSR_SW_STRT_TRIG_OFFSET
        FIELD_RUN_ST = (SRC_CSR & PRISM.SRC_CSR_RUN_ST) >> PRISM.SRC_CSR_RUN_ST_OFFSET
        FIELD_ARM = (SRC_CSR & PRISM.SRC_CSR_ARM) >> PRISM.SRC_CSR_ARM_OFFSET
        FIELD_TONE_EN = (SRC_CSR & PRISM.SRC_CSR_TONE_EN) >> PRISM.SRC_CSR_TONE_EN_OFFSET
        FIELD_SEQ_BUSY = (SRC_CSR & PRISM.SRC_CSR_SEQ_BUSY) >> PRISM.SRC_CSR_SEQ_BUSY_OFFSET
        FIELD_DPBUSY = (SRC_CSR & PRISM.SRC_CSR_DPBUSY) >> PRISM.SRC_CSR_DPBUSY_OFFSET

        return ['%13s%11s%13s%20s%11s%12s%12s%14s%13s%15s%15s%16s%12s%13s%7s%4s%8s%9s%7s' % (ltoa(FIELD_CFRX_INVALID)[-1:],ltoa(FIELD_CFRX_DIRTY)[-1:],ltoa(FIELD_DDS_FREQ_OVR)[-1:],ltoa(FIELD_DDS_ASF_CAL_UNF_OVF)[-1:],ltoa(FIELD_BP_NEXT_EN)[-1:],ltoa(FIELD_BP_START_EN)[-1:],ltoa(FIELD_SEQ_MEM_OVR)[-1:],ltoa(FIELD_STRT_TRIG_ERR)[-1:],ltoa(FIELD_NXT_TRIG_ERR)[-1:],ltoa(FIELD_TRIG_WHEN_BUSY)[-1:],ltoa(FIELD_TRIG_NOT_ARMED)[-1:],ltoa(FIELD_DDS_ASF_CAL_DIS)[-1:],ltoa(FIELD_SW_NXT_TRIG)[-1:],ltoa(FIELD_SW_STRT_TRIG)[-1:],ltoa(FIELD_RUN_ST)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_TONE_EN)[-1:],ltoa(FIELD_SEQ_BUSY)[-1:],ltoa(FIELD_DPBUSY)[-1:])]

################################################################################
#
class SRC_DAC_STIME:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(SRC_DAC_STIME):

        FIELD_VAL = (SRC_DAC_STIME & PRISM.SRC_DAC_STIME_VAL) >> PRISM.SRC_DAC_STIME_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class SRC_DDS_ASF_CAL:

    @staticmethod
    def description():
        return ['%6s' % ('DATA',),'%6s' % ('-----',)]

    @staticmethod
    def decode(SRC_DDS_ASF_CAL):

        FIELD_DATA = (SRC_DDS_ASF_CAL & PRISM.SRC_DDS_ASF_CAL_DATA) >> PRISM.SRC_DDS_ASF_CAL_DATA_OFFSET

        return ['%6s' % (ltoa(FIELD_DATA)[-5:])]

################################################################################
#
class SRC_DDS_ASF_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(SRC_DDS_ASF_CAL_P):

        FIELD_ADR = (SRC_DDS_ASF_CAL_P & PRISM.SRC_DDS_ASF_CAL_P_ADR) >> PRISM.SRC_DDS_ASF_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class SRC_REL:

    @staticmethod
    def description():
        return ['%13s%8s' % ('RNG_SEL_BUSY', 'RNG_SEL'),'%13s%8s' % ('------------', '-------')]

    @staticmethod
    def decode(SRC_REL):

        FIELD_RNG_SEL_BUSY = (SRC_REL & PRISM.SRC_REL_RNG_SEL_BUSY) >> PRISM.SRC_REL_RNG_SEL_BUSY_OFFSET
        FIELD_RNG_SEL = (SRC_REL & PRISM.SRC_REL_RNG_SEL) >> PRISM.SRC_REL_RNG_SEL_OFFSET

        return ['%13s%8s' % (ltoa(FIELD_RNG_SEL_BUSY)[-1:],ltoa(FIELD_RNG_SEL)[-1:])]

################################################################################
#
class SRC_TONE_ASF_COR:

    @staticmethod
    def description():
        return ['%8s%8s%8s%5s' % ('UNF_OVF', 'COR_DIS', 'CAL_RNG', 'VAL'),'%8s%8s%8s%5s' % ('-------', '-------', '-------', '----')]

    @staticmethod
    def decode(SRC_TONE_ASF_COR):

        FIELD_UNF_OVF = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_UNF_OVF) >> PRISM.SRC_TONE_ASF_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_COR_DIS) >> PRISM.SRC_TONE_ASF_COR_COR_DIS_OFFSET
        FIELD_CAL_RNG = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_CAL_RNG) >> PRISM.SRC_TONE_ASF_COR_CAL_RNG_OFFSET
        FIELD_VAL = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_VAL) >> PRISM.SRC_TONE_ASF_COR_VAL_OFFSET

        return ['%8s%8s%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_RNG)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SRC_TONE_CUR_PROF0_H:

    @staticmethod
    def description():
        return ['%5s%5s' % ('ASF', 'POW'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(SRC_TONE_CUR_PROF0_H):

        FIELD_ASF = (SRC_TONE_CUR_PROF0_H & PRISM.SRC_TONE_CUR_PROF0_H_ASF) >> PRISM.SRC_TONE_CUR_PROF0_H_ASF_OFFSET
        FIELD_POW = (SRC_TONE_CUR_PROF0_H & PRISM.SRC_TONE_CUR_PROF0_H_POW) >> PRISM.SRC_TONE_CUR_PROF0_H_POW_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_ASF)[-4:],ltoa(FIELD_POW)[-4:])]

################################################################################
#
class SRC_TONE_CUR_PROF0_L:

    @staticmethod
    def description():
        return ['%9s' % ('FTW',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SRC_TONE_CUR_PROF0_L):

        FIELD_FTW = (SRC_TONE_CUR_PROF0_L & PRISM.SRC_TONE_CUR_PROF0_L_FTW) >> PRISM.SRC_TONE_CUR_PROF0_L_FTW_OFFSET

        return ['%9s' % (ltoa(FIELD_FTW)[-8:])]

################################################################################
#
class SRC_TONE_SEQ:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SRC_TONE_SEQ):

        FIELD_DATA = (SRC_TONE_SEQ & PRISM.SRC_TONE_SEQ_DATA) >> PRISM.SRC_TONE_SEQ_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class SRC_TONE_SEQ_CTRL:

    @staticmethod
    def description():
        return ['%16s%10s%10s' % ('STEP_NUM_IN_SEQ', 'NUM_STEPS', 'STRT_ADDR'),'%16s%10s%10s' % ('---------------', '---------', '---------')]

    @staticmethod
    def decode(SRC_TONE_SEQ_CTRL):

        FIELD_STEP_NUM_IN_SEQ = (SRC_TONE_SEQ_CTRL & PRISM.SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ) >> PRISM.SRC_TONE_SEQ_CTRL_STEP_NUM_IN_SEQ_OFFSET
        FIELD_NUM_STEPS = (SRC_TONE_SEQ_CTRL & PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS) >> PRISM.SRC_TONE_SEQ_CTRL_NUM_STEPS_OFFSET
        FIELD_STRT_ADDR = (SRC_TONE_SEQ_CTRL & PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR) >> PRISM.SRC_TONE_SEQ_CTRL_STRT_ADDR_OFFSET

        return ['%16s%10s%10s' % (ltoa(FIELD_STEP_NUM_IN_SEQ)[-3:],ltoa(FIELD_NUM_STEPS)[-3:],ltoa(FIELD_STRT_ADDR)[-3:])]

################################################################################
#
class SRC_TONE_SEQ_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADDR',),'%5s' % ('----',)]

    @staticmethod
    def decode(SRC_TONE_SEQ_P):

        FIELD_ADDR = (SRC_TONE_SEQ_P & PRISM.SRC_TONE_SEQ_P_ADDR) >> PRISM.SRC_TONE_SEQ_P_ADDR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADDR)[-3:])]

################################################################################
#
class SRC_TONE_TERM_PROF0_H:

    @staticmethod
    def description():
        return ['%5s%5s' % ('ASF', 'POW'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(SRC_TONE_TERM_PROF0_H):

        FIELD_ASF = (SRC_TONE_TERM_PROF0_H & PRISM.SRC_TONE_TERM_PROF0_H_ASF) >> PRISM.SRC_TONE_TERM_PROF0_H_ASF_OFFSET
        FIELD_POW = (SRC_TONE_TERM_PROF0_H & PRISM.SRC_TONE_TERM_PROF0_H_POW) >> PRISM.SRC_TONE_TERM_PROF0_H_POW_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_ASF)[-4:],ltoa(FIELD_POW)[-4:])]

################################################################################
#
class SRC_TONE_TERM_PROF0_L:

    @staticmethod
    def description():
        return ['%9s' % ('FTW',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SRC_TONE_TERM_PROF0_L):

        FIELD_FTW = (SRC_TONE_TERM_PROF0_L & PRISM.SRC_TONE_TERM_PROF0_L_FTW) >> PRISM.SRC_TONE_TERM_PROF0_L_FTW_OFFSET

        return ['%9s' % (ltoa(FIELD_FTW)[-8:])]

################################################################################
#
class SRC_VCM_CAL:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(SRC_VCM_CAL):

        FIELD_DATA = (SRC_VCM_CAL & PRISM.SRC_VCM_CAL_DATA) >> PRISM.SRC_VCM_CAL_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class SRC_VCM_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(SRC_VCM_CAL_P):

        FIELD_ADR = (SRC_VCM_CAL_P & PRISM.SRC_VCM_CAL_P_ADR) >> PRISM.SRC_VCM_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class SRC_VCM_DAC_COR:

    @staticmethod
    def description():
        return ['%8s%8s%8s%8s%5s' % ('UNF_OVF', 'COR_DIS', 'CAL_REF', 'CAL_RNG', 'VAL'),'%8s%8s%8s%8s%5s' % ('-------', '-------', '-------', '-------', '----')]

    @staticmethod
    def decode(SRC_VCM_DAC_COR):

        FIELD_UNF_OVF = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_UNF_OVF) >> PRISM.SRC_VCM_DAC_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_COR_DIS) >> PRISM.SRC_VCM_DAC_COR_COR_DIS_OFFSET
        FIELD_CAL_REF = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_CAL_REF) >> PRISM.SRC_VCM_DAC_COR_CAL_REF_OFFSET
        FIELD_CAL_RNG = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_CAL_RNG) >> PRISM.SRC_VCM_DAC_COR_CAL_RNG_OFFSET
        FIELD_VAL = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_VAL) >> PRISM.SRC_VCM_DAC_COR_VAL_OFFSET

        return ['%8s%8s%8s%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_REF)[-1:],ltoa(FIELD_CAL_RNG)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SRC_VCM_DAC_REF1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(SRC_VCM_DAC_REF1):

        FIELD_VAL = (SRC_VCM_DAC_REF1 & PRISM.SRC_VCM_DAC_REF1_VAL) >> PRISM.SRC_VCM_DAC_REF1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SRC_VCM_DAC_REF2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(SRC_VCM_DAC_REF2):

        FIELD_VAL = (SRC_VCM_DAC_REF2 & PRISM.SRC_VCM_DAC_REF2_VAL) >> PRISM.SRC_VCM_DAC_REF2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SRC_VOS_CAL:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(SRC_VOS_CAL):

        FIELD_DATA = (SRC_VOS_CAL & PRISM.SRC_VOS_CAL_DATA) >> PRISM.SRC_VOS_CAL_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class SRC_VOS_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(SRC_VOS_CAL_P):

        FIELD_ADR = (SRC_VOS_CAL_P & PRISM.SRC_VOS_CAL_P_ADR) >> PRISM.SRC_VOS_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class SRC_VOS_DAC_COR:

    @staticmethod
    def description():
        return ['%8s%8s%8s%5s' % ('UNF_OVF', 'COR_DIS', 'CAL_RNG', 'VAL'),'%8s%8s%8s%5s' % ('-------', '-------', '-------', '----')]

    @staticmethod
    def decode(SRC_VOS_DAC_COR):

        FIELD_UNF_OVF = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_UNF_OVF) >> PRISM.SRC_VOS_DAC_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_COR_DIS) >> PRISM.SRC_VOS_DAC_COR_COR_DIS_OFFSET
        FIELD_CAL_RNG = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_CAL_RNG) >> PRISM.SRC_VOS_DAC_COR_CAL_RNG_OFFSET
        FIELD_VAL = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_VAL) >> PRISM.SRC_VOS_DAC_COR_VAL_OFFSET

        return ['%8s%8s%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_RNG)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SRC_VOS_DAC_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(SRC_VOS_DAC_REF):

        FIELD_VAL = (SRC_VOS_DAC_REF & PRISM.SRC_VOS_DAC_REF_VAL) >> PRISM.SRC_VOS_DAC_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class STAT:

    @staticmethod
    def description():
        return ['%9s%13s%12s%13s%16s%12s%17s%17s%12s%12s%5s%5s%7s%8s%8s%9s%11s%11s%6s%6s%9s%9s%9s%10s%9s%9s' % ('SRC_BUSY', 'SRC_SPI_BUSY', 'SRC_SEQ_ERR', 'DUT_CON_BUSY', 'DDS_ASF_UNF_OVF', 'CAL_UNF_OVF', 'DIG_CAL_DAC_BUSY', 'SRC_CAL_DAC_BUSY', 'LOCK_LS_ERR', 'LOCK_HS_ERR', 'OVR1', 'OVR0', 'MEM_OU', 'BIST_ER', 'CPU_ERR', 'LOCK_ERR', 'CPUEMPTY_N', 'UTPEMPTY_N', 'STRT1', 'STRT0', 'DSP1_CUR', 'DSP0_CUR', 'DDR_BUSY', 'BIST_BUSY', 'REL_BUSY', 'DDS_BUSY'),'%9s%13s%12s%13s%16s%12s%17s%17s%12s%12s%5s%5s%7s%8s%8s%9s%11s%11s%6s%6s%9s%9s%9s%10s%9s%9s' % ('--------', '------------', '-----------', '------------', '---------------', '-----------', '----------------', '----------------', '-----------', '-----------', '----', '----', '------', '-------', '-------', '--------', '----------', '----------', '-----', '-----', '--------', '--------', '--------', '---------', '--------', '--------')]

    @staticmethod
    def decode(STAT):

        FIELD_SRC_BUSY = (STAT & PRISM.STAT_SRC_BUSY) >> PRISM.STAT_SRC_BUSY_OFFSET
        FIELD_SRC_SPI_BUSY = (STAT & PRISM.STAT_SRC_SPI_BUSY) >> PRISM.STAT_SRC_SPI_BUSY_OFFSET
        FIELD_SRC_SEQ_ERR = (STAT & PRISM.STAT_SRC_SEQ_ERR) >> PRISM.STAT_SRC_SEQ_ERR_OFFSET
        FIELD_DUT_CON_BUSY = (STAT & PRISM.STAT_DUT_CON_BUSY) >> PRISM.STAT_DUT_CON_BUSY_OFFSET
        FIELD_DDS_ASF_UNF_OVF = (STAT & PRISM.STAT_DDS_ASF_UNF_OVF) >> PRISM.STAT_DDS_ASF_UNF_OVF_OFFSET
        FIELD_CAL_UNF_OVF = (STAT & PRISM.STAT_CAL_UNF_OVF) >> PRISM.STAT_CAL_UNF_OVF_OFFSET
        FIELD_DIG_CAL_DAC_BUSY = (STAT & PRISM.STAT_DIG_CAL_DAC_BUSY) >> PRISM.STAT_DIG_CAL_DAC_BUSY_OFFSET
        FIELD_SRC_CAL_DAC_BUSY = (STAT & PRISM.STAT_SRC_CAL_DAC_BUSY) >> PRISM.STAT_SRC_CAL_DAC_BUSY_OFFSET
        FIELD_LOCK_LS_ERR = (STAT & PRISM.STAT_LOCK_LS_ERR) >> PRISM.STAT_LOCK_LS_ERR_OFFSET
        FIELD_LOCK_HS_ERR = (STAT & PRISM.STAT_LOCK_HS_ERR) >> PRISM.STAT_LOCK_HS_ERR_OFFSET
        FIELD_OVR1 = (STAT & PRISM.STAT_OVR1) >> PRISM.STAT_OVR1_OFFSET
        FIELD_OVR0 = (STAT & PRISM.STAT_OVR0) >> PRISM.STAT_OVR0_OFFSET
        FIELD_MEM_OU = (STAT & PRISM.STAT_MEM_OU) >> PRISM.STAT_MEM_OU_OFFSET
        FIELD_BIST_ER = (STAT & PRISM.STAT_BIST_ER) >> PRISM.STAT_BIST_ER_OFFSET
        FIELD_CPU_ERR = (STAT & PRISM.STAT_CPU_ERR) >> PRISM.STAT_CPU_ERR_OFFSET
        FIELD_LOCK_ERR = (STAT & PRISM.STAT_LOCK_ERR) >> PRISM.STAT_LOCK_ERR_OFFSET
        FIELD_CPUEMPTY_N = (STAT & PRISM.STAT_CPUEMPTY_N) >> PRISM.STAT_CPUEMPTY_N_OFFSET
        FIELD_UTPEMPTY_N = (STAT & PRISM.STAT_UTPEMPTY_N) >> PRISM.STAT_UTPEMPTY_N_OFFSET
        FIELD_STRT1 = (STAT & PRISM.STAT_STRT1) >> PRISM.STAT_STRT1_OFFSET
        FIELD_STRT0 = (STAT & PRISM.STAT_STRT0) >> PRISM.STAT_STRT0_OFFSET
        FIELD_DSP1_CUR = (STAT & PRISM.STAT_DSP1_CUR) >> PRISM.STAT_DSP1_CUR_OFFSET
        FIELD_DSP0_CUR = (STAT & PRISM.STAT_DSP0_CUR) >> PRISM.STAT_DSP0_CUR_OFFSET
        FIELD_DDR_BUSY = (STAT & PRISM.STAT_DDR_BUSY) >> PRISM.STAT_DDR_BUSY_OFFSET
        FIELD_BIST_BUSY = (STAT & PRISM.STAT_BIST_BUSY) >> PRISM.STAT_BIST_BUSY_OFFSET
        FIELD_REL_BUSY = (STAT & PRISM.STAT_REL_BUSY) >> PRISM.STAT_REL_BUSY_OFFSET
        FIELD_DDS_BUSY = (STAT & PRISM.STAT_DDS_BUSY) >> PRISM.STAT_DDS_BUSY_OFFSET

        return ['%9s%13s%12s%13s%16s%12s%17s%17s%12s%12s%5s%5s%7s%8s%8s%9s%11s%11s%6s%6s%9s%9s%9s%10s%9s%9s' % (ltoa(FIELD_SRC_BUSY)[-1:],ltoa(FIELD_SRC_SPI_BUSY)[-1:],ltoa(FIELD_SRC_SEQ_ERR)[-1:],ltoa(FIELD_DUT_CON_BUSY)[-1:],ltoa(FIELD_DDS_ASF_UNF_OVF)[-1:],ltoa(FIELD_CAL_UNF_OVF)[-1:],ltoa(FIELD_DIG_CAL_DAC_BUSY)[-1:],ltoa(FIELD_SRC_CAL_DAC_BUSY)[-1:],ltoa(FIELD_LOCK_LS_ERR)[-1:],ltoa(FIELD_LOCK_HS_ERR)[-1:],ltoa(FIELD_OVR1)[-1:],ltoa(FIELD_OVR0)[-1:],ltoa(FIELD_MEM_OU)[-1:],ltoa(FIELD_BIST_ER)[-1:],ltoa(FIELD_CPU_ERR)[-1:],ltoa(FIELD_LOCK_ERR)[-1:],ltoa(FIELD_CPUEMPTY_N)[-1:],ltoa(FIELD_UTPEMPTY_N)[-1:],ltoa(FIELD_STRT1)[-1:],ltoa(FIELD_STRT0)[-1:],ltoa(FIELD_DSP1_CUR)[-1:],ltoa(FIELD_DSP0_CUR)[-1:],ltoa(FIELD_DDR_BUSY)[-1:],ltoa(FIELD_BIST_BUSY)[-1:],ltoa(FIELD_REL_BUSY)[-1:],ltoa(FIELD_DDS_BUSY)[-1:])]

################################################################################
#
class STP_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%4s%4s' % ('CPOS', 'BSY', 'RD_ERR', 'P0_ERR', 'SQ_ERR', 'EN', 'TSZ'),'%5s%4s%7s%7s%7s%4s%4s' % ('----', '---', '------', '------', '------', '---', '---')]

    @staticmethod
    def decode(STP_CSR):

        FIELD_CPOS = (STP_CSR & CPIN.STP_CSR_CPOS) >> CPIN.STP_CSR_CPOS_OFFSET
        FIELD_BSY = (STP_CSR & CPIN.STP_CSR_BSY) >> CPIN.STP_CSR_BSY_OFFSET
        FIELD_RD_ERR = (STP_CSR & CPIN.STP_CSR_RD_ERR) >> CPIN.STP_CSR_RD_ERR_OFFSET
        FIELD_P0_ERR = (STP_CSR & CPIN.STP_CSR_P0_ERR) >> CPIN.STP_CSR_P0_ERR_OFFSET
        FIELD_SQ_ERR = (STP_CSR & CPIN.STP_CSR_SQ_ERR) >> CPIN.STP_CSR_SQ_ERR_OFFSET
        FIELD_EN = (STP_CSR & CPIN.STP_CSR_EN) >> CPIN.STP_CSR_EN_OFFSET
        FIELD_TSZ = (STP_CSR & CPIN.STP_CSR_TSZ) >> CPIN.STP_CSR_TSZ_OFFSET

        return ['%5s%4s%7s%7s%7s%4s%4s' % (ltoa(FIELD_CPOS)[-2:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_P0_ERR)[-1:],ltoa(FIELD_SQ_ERR)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_TSZ)[-2:])]

################################################################################
#
class STP_INSTR:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(STP_INSTR):

        FIELD_DAT = (STP_INSTR & CPIN.STP_INSTR_DAT) >> CPIN.STP_INSTR_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class STP_INSTR_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(STP_INSTR_P):

        FIELD_ADR = (STP_INSTR_P & CPIN.STP_INSTR_P_ADR) >> CPIN.STP_INSTR_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class SW_DEL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(SW_DEL):

        FIELD_VAL = (SW_DEL & PRISM.SW_DEL_VAL) >> PRISM.SW_DEL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SW_MEM_STIME:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(SW_MEM_STIME):

        FIELD_VAL = (SW_MEM_STIME & PRISM.SW_MEM_STIME_VAL) >> PRISM.SW_MEM_STIME_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SYNC:

    @staticmethod
    def description():
        return ['%5s%6s%4s' % ('STOP', 'START', 'ARM'),'%5s%6s%4s' % ('----', '-----', '---')]

    @staticmethod
    def decode(SYNC):

        FIELD_STOP = (SYNC & PRISM.SYNC_STOP) >> PRISM.SYNC_STOP_OFFSET
        FIELD_START = (SYNC & PRISM.SYNC_START) >> PRISM.SYNC_START_OFFSET
        FIELD_ARM = (SYNC & PRISM.SYNC_ARM) >> PRISM.SYNC_ARM_OFFSET

        return ['%5s%6s%4s' % (ltoa(FIELD_STOP)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_ARM)[-1:])]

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
class THRESHOLD1:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(THRESHOLD1):

        FIELD_VAL = (THRESHOLD1 & PRISM.THRESHOLD1_VAL) >> PRISM.THRESHOLD1_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class THRESHOLD2:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(THRESHOLD2):

        FIELD_VAL = (THRESHOLD2 & PRISM.THRESHOLD2_VAL) >> PRISM.THRESHOLD2_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class TRG_ANEG:

    @staticmethod
    def description():
        return ['%5s' % ('ACT',),'%5s' % ('----',)]

    @staticmethod
    def decode(TRG_ANEG):

        FIELD_ACT = (TRG_ANEG & PRISM.TRG_ANEG_ACT) >> PRISM.TRG_ANEG_ACT_OFFSET

        return ['%5s' % (ltoa(FIELD_ACT)[-4:])]

################################################################################
#
class TRG_APOS:

    @staticmethod
    def description():
        return ['%7s' % ('ACT',),'%7s' % ('------',)]

    @staticmethod
    def decode(TRG_APOS):

        FIELD_ACT = (TRG_APOS & PRISM.TRG_APOS_ACT) >> PRISM.TRG_APOS_ACT_OFFSET

        return ['%7s' % (ltoa(FIELD_ACT)[-6:])]

################################################################################
#
class TRG_DEL:

    @staticmethod
    def description():
        return ['%4s%6s' % ('NEG', 'POS'),'%4s%6s' % ('---', '-----')]

    @staticmethod
    def decode(TRG_DEL):

        FIELD_NEG = (TRG_DEL & PRISM.TRG_DEL_NEG) >> PRISM.TRG_DEL_NEG_OFFSET
        FIELD_POS = (TRG_DEL & PRISM.TRG_DEL_POS) >> PRISM.TRG_DEL_POS_OFFSET

        return ['%4s%6s' % (ltoa(FIELD_NEG)[-3:],ltoa(FIELD_POS)[-5:])]

################################################################################
#
class TRG_NEG:

    @staticmethod
    def description():
        return ['%5s' % ('NEG',),'%5s' % ('----',)]

    @staticmethod
    def decode(TRG_NEG):

        FIELD_NEG = (TRG_NEG & PRISM.TRG_NEG_NEG) >> PRISM.TRG_NEG_NEG_OFFSET

        return ['%5s' % (ltoa(FIELD_NEG)[-4:])]

################################################################################
#
class TRG_POS:

    @staticmethod
    def description():
        return ['%6s' % ('POS',),'%6s' % ('-----',)]

    @staticmethod
    def decode(TRG_POS):

        FIELD_POS = (TRG_POS & PRISM.TRG_POS_POS) >> PRISM.TRG_POS_POS_OFFSET

        return ['%6s' % (ltoa(FIELD_POS)[-5:])]

################################################################################
#
class TUNE_H:

    @staticmethod
    def description():
        return ['%5s' % ('DATH',),'%5s' % ('----',)]

    @staticmethod
    def decode(TUNE_H):

        FIELD_DATH = (TUNE_H & PRISM.TUNE_H_DATH) >> PRISM.TUNE_H_DATH_OFFSET

        return ['%5s' % (ltoa(FIELD_DATH)[-4:])]

################################################################################
#
class TUNE_L:

    @staticmethod
    def description():
        return ['%9s' % ('DATL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(TUNE_L):

        FIELD_DATL = (TUNE_L & PRISM.TUNE_L_DATL) >> PRISM.TUNE_L_DATL_OFFSET

        return ['%9s' % (ltoa(FIELD_DATL)[-8:])]

################################################################################
#
class UTP_TRIG:

    @staticmethod
    def description():
        return ['%4s%8s' % ('ENA', 'CNT'),'%4s%8s' % ('---', '-------')]

    @staticmethod
    def decode(UTP_TRIG):

        FIELD_ENA = (UTP_TRIG & PRISM.UTP_TRIG_ENA) >> PRISM.UTP_TRIG_ENA_OFFSET
        FIELD_CNT = (UTP_TRIG & PRISM.UTP_TRIG_CNT) >> PRISM.UTP_TRIG_CNT_OFFSET

        return ['%4s%8s' % (ltoa(FIELD_ENA)[-1:],ltoa(FIELD_CNT)[-7:])]

################################################################################
#
class VCM_CONNECT:

    @staticmethod
    def description():
        return ['%5s%8s%8s%8s%8s' % ('BUSY', 'UPD_INV', 'VCM_MUX', 'VCM_ALT', 'VCM_CON'),'%5s%8s%8s%8s%8s' % ('----', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(VCM_CONNECT):

        FIELD_BUSY = (VCM_CONNECT & PRISM.VCM_CONNECT_BUSY) >> PRISM.VCM_CONNECT_BUSY_OFFSET
        FIELD_UPD_INV = (VCM_CONNECT & PRISM.VCM_CONNECT_UPD_INV) >> PRISM.VCM_CONNECT_UPD_INV_OFFSET
        FIELD_VCM_MUX = (VCM_CONNECT & PRISM.VCM_CONNECT_VCM_MUX) >> PRISM.VCM_CONNECT_VCM_MUX_OFFSET
        FIELD_VCM_ALT = (VCM_CONNECT & PRISM.VCM_CONNECT_VCM_ALT) >> PRISM.VCM_CONNECT_VCM_ALT_OFFSET
        FIELD_VCM_CON = (VCM_CONNECT & PRISM.VCM_CONNECT_VCM_CON) >> PRISM.VCM_CONNECT_VCM_CON_OFFSET

        return ['%5s%8s%8s%8s%8s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_VCM_MUX)[-1:],ltoa(FIELD_VCM_ALT)[-1:],ltoa(FIELD_VCM_CON)[-1:])]

#################################################################################
registry['decoders']['generic']['ADCHSCSR']              = ADCHSCSR.description, ADCHSCSR.decode
registry['decoders']['generic']['ADCSPI_CSR']            = ADCSPI_CSR.description, ADCSPI_CSR.decode
registry['decoders']['generic']['ADCSPI_RD']             = ADCSPI_RD.description, ADCSPI_RD.decode
registry['decoders']['generic']['ADCSPI_RD_DMA']         = ADCSPI_RD_DMA.description, ADCSPI_RD_DMA.decode
registry['decoders']['generic']['ADCSPI_WR']             = ADCSPI_WR.description, ADCSPI_WR.decode
registry['decoders']['generic']['ADCTAP']                = ADCTAP.description, ADCTAP.decode
registry['decoders']['generic']['ADC_MAX']               = ADC_MAX.description, ADC_MAX.decode
registry['decoders']['generic']['CAL_CSR']               = CAL_CSR.description, CAL_CSR.decode
registry['decoders']['generic']['CAL_REL']               = CAL_REL.description, CAL_REL.decode
registry['decoders']['generic']['CPU']                   = CPU.description, CPU.decode
registry['decoders']['generic']['DBG_DIG_CONNECT']       = DBG_DIG_CONNECT.description, DBG_DIG_CONNECT.decode
registry['decoders']['generic']['DBG_DIG_DAC_RD']        = DBG_DIG_DAC_RD.description, DBG_DIG_DAC_RD.decode
registry['decoders']['generic']['DBG_DIG_DAC_WR']        = DBG_DIG_DAC_WR.description, DBG_DIG_DAC_WR.decode
registry['decoders']['generic']['DBG_DUT_CONNECT_1']     = DBG_DUT_CONNECT_1.description, DBG_DUT_CONNECT_1.decode
registry['decoders']['generic']['DBG_DUT_CONNECT_2']     = DBG_DUT_CONNECT_2.description, DBG_DUT_CONNECT_2.decode
registry['decoders']['generic']['DBG_SRC_DAC_RD']        = DBG_SRC_DAC_RD.description, DBG_SRC_DAC_RD.decode
registry['decoders']['generic']['DBG_SRC_DAC_WR']        = DBG_SRC_DAC_WR.description, DBG_SRC_DAC_WR.decode
registry['decoders']['generic']['DBG_SRC_DDS_CFR1']      = DBG_SRC_DDS_CFR1.description, DBG_SRC_DDS_CFR1.decode
registry['decoders']['generic']['DBG_SRC_DDS_CFR2']      = DBG_SRC_DDS_CFR2.description, DBG_SRC_DDS_CFR2.decode
registry['decoders']['generic']['DBG_SRC_DDS_CFR3']      = DBG_SRC_DDS_CFR3.description, DBG_SRC_DDS_CFR3.decode
registry['decoders']['generic']['DBG_SRC_DDS_RDATA_H']   = DBG_SRC_DDS_RDATA_H.description, DBG_SRC_DDS_RDATA_H.decode
registry['decoders']['generic']['DBG_SRC_DDS_RDATA_L']   = DBG_SRC_DDS_RDATA_L.description, DBG_SRC_DDS_RDATA_L.decode
registry['decoders']['generic']['DBG_SRC_DDS_SIO_CTRL']  = DBG_SRC_DDS_SIO_CTRL.description, DBG_SRC_DDS_SIO_CTRL.decode
registry['decoders']['generic']['DBG_SRC_DDS_WDATA_H']   = DBG_SRC_DDS_WDATA_H.description, DBG_SRC_DDS_WDATA_H.decode
registry['decoders']['generic']['DBG_SRC_DDS_WDATA_L']   = DBG_SRC_DDS_WDATA_L.description, DBG_SRC_DDS_WDATA_L.decode
registry['decoders']['generic']['DDC_DEBUG']             = DDC_DEBUG.description, DDC_DEBUG.decode
registry['decoders']['generic']['DDR_BIST_CSR']          = DDR_BIST_CSR.description, DDR_BIST_CSR.decode
registry['decoders']['generic']['DDR_BIST_DPTH']         = DDR_BIST_DPTH.description, DDR_BIST_DPTH.decode
registry['decoders']['generic']['DDR_BIST_EADR']         = DDR_BIST_EADR.description, DDR_BIST_EADR.decode
registry['decoders']['generic']['DDR_BIST_EDAT']         = DDR_BIST_EDAT.description, DDR_BIST_EDAT.decode
registry['decoders']['generic']['DDSCSR']                = DDSCSR.description, DDSCSR.decode
registry['decoders']['generic']['DDSDAT0']               = DDSDAT0.description, DDSDAT0.decode
registry['decoders']['generic']['DDSDAT1']               = DDSDAT1.description, DDSDAT1.decode
registry['decoders']['generic']['DDSINST']               = DDSINST.description, DDSINST.decode
registry['decoders']['generic']['DDSSW']                 = DDSSW.description, DDSSW.decode
registry['decoders']['generic']['DDS_DEL']               = DDS_DEL.description, DDS_DEL.decode
registry['decoders']['generic']['DIG_ADC_CAL']           = DIG_ADC_CAL.description, DIG_ADC_CAL.decode
registry['decoders']['generic']['DIG_ADC_CAL_P']         = DIG_ADC_CAL_P.description, DIG_ADC_CAL_P.decode
registry['decoders']['generic']['DIG_DAC_STIME']         = DIG_DAC_STIME.description, DIG_DAC_STIME.decode
registry['decoders']['generic']['DIG_REL']               = DIG_REL.description, DIG_REL.decode
registry['decoders']['generic']['DIG_VCM_CAL']           = DIG_VCM_CAL.description, DIG_VCM_CAL.decode
registry['decoders']['generic']['DIG_VCM_CAL_P']         = DIG_VCM_CAL_P.description, DIG_VCM_CAL_P.decode
registry['decoders']['generic']['DIG_VCM_DAC_COR']       = DIG_VCM_DAC_COR.description, DIG_VCM_DAC_COR.decode
registry['decoders']['generic']['DIG_VCM_DAC_REF1']      = DIG_VCM_DAC_REF1.description, DIG_VCM_DAC_REF1.decode
registry['decoders']['generic']['DIG_VCM_DAC_REF2']      = DIG_VCM_DAC_REF2.description, DIG_VCM_DAC_REF2.decode
registry['decoders']['generic']['DMA_CPUL']              = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']              = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']               = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DSPDAT']                = DSPDAT.description, DSPDAT.decode
registry['decoders']['generic']['DSPDAT_CSR']            = DSPDAT_CSR.description, DSPDAT_CSR.decode
registry['decoders']['generic']['DSPDAT_ENA']            = DSPDAT_ENA.description, DSPDAT_ENA.decode
registry['decoders']['generic']['DSPDAT_LEN']            = DSPDAT_LEN.description, DSPDAT_LEN.decode
registry['decoders']['generic']['DSPDAT_P']              = DSPDAT_P.description, DSPDAT_P.decode
registry['decoders']['generic']['DSPDAT_RESEQ']          = DSPDAT_RESEQ.description, DSPDAT_RESEQ.decode
registry['decoders']['generic']['DSP_CSR']               = DSP_CSR.description, DSP_CSR.decode
registry['decoders']['generic']['DSP_DBG']               = DSP_DBG.description, DSP_DBG.decode
registry['decoders']['generic']['DSQ_BASE']              = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']               = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']              = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']               = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']             = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']             = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']           = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']              = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['DUT_CONNECT']           = DUT_CONNECT.description, DUT_CONNECT.decode
registry['decoders']['generic']['EVDSQ']                 = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVENT']                 = EVENT.description, EVENT.decode
registry['decoders']['generic']['EVGEN']                 = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']                 = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']                = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']                = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['EVTRG_DLY']             = EVTRG_DLY.description, EVTRG_DLY.decode
registry['decoders']['generic']['FILT']                  = FILT.description, FILT.decode
registry['decoders']['generic']['FILT_CSR']              = FILT_CSR.description, FILT_CSR.decode
registry['decoders']['generic']['FILT_P']                = FILT_P.description, FILT_P.decode
registry['decoders']['generic']['FPGA_DIAG']             = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']              = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['GLBLMODE']              = GLBLMODE.description, GLBLMODE.decode
registry['decoders']['generic']['GPIO']                  = GPIO.description, GPIO.decode
registry['decoders']['generic']['HBDIG_P2']              = HBDIG_P2.description, HBDIG_P2.decode
registry['decoders']['generic']['I2C_CSR']               = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']                = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']                = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['ITRG_CSR']              = ITRG_CSR.description, ITRG_CSR.decode
registry['decoders']['generic']['ITRG_CSR_P']            = ITRG_CSR_P.description, ITRG_CSR_P.decode
registry['decoders']['generic']['JTAG_CSR']              = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']              = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']              = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']               = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['LOOP_CNT']              = LOOP_CNT.description, LOOP_CNT.decode
registry['decoders']['generic']['LOOP_CNT_ACTUAL']       = LOOP_CNT_ACTUAL.description, LOOP_CNT_ACTUAL.decode
registry['decoders']['generic']['MEMDAT']                = MEMDAT.description, MEMDAT.decode
registry['decoders']['generic']['MEMDAT_P']              = MEMDAT_P.description, MEMDAT_P.decode
registry['decoders']['generic']['MEM_CSR']               = MEM_CSR.description, MEM_CSR.decode
registry['decoders']['generic']['MEM_DBG']               = MEM_DBG.description, MEM_DBG.decode
registry['decoders']['generic']['NUM_AVG']               = NUM_AVG.description, NUM_AVG.decode
registry['decoders']['generic']['NUM_AVG_ACTUAL']        = NUM_AVG_ACTUAL.description, NUM_AVG_ACTUAL.decode
registry['decoders']['generic']['PWRDAT']                = PWRDAT.description, PWRDAT.decode
registry['decoders']['generic']['PWRDAT_P']              = PWRDAT_P.description, PWRDAT_P.decode
registry['decoders']['generic']['PWRHLD']                = PWRHLD.description, PWRHLD.decode
registry['decoders']['generic']['PWRWIN']                = PWRWIN.description, PWRWIN.decode
registry['decoders']['generic']['REL_1_STIME']           = REL_1_STIME.description, REL_1_STIME.decode
registry['decoders']['generic']['REL_2_STIME']           = REL_2_STIME.description, REL_2_STIME.decode
registry['decoders']['generic']['REL_CHN']               = REL_CHN.description, REL_CHN.decode
registry['decoders']['generic']['REL_CSR']               = REL_CSR.description, REL_CSR.decode
registry['decoders']['generic']['REL_DLY']               = REL_DLY.description, REL_DLY.decode
registry['decoders']['generic']['REL_GBL']               = REL_GBL.description, REL_GBL.decode
registry['decoders']['generic']['RSRC_MSK']              = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']            = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['RSSI']                  = RSSI.description, RSSI.decode
registry['decoders']['generic']['RST']                   = RST.description, RST.decode
registry['decoders']['generic']['SBSLV_REV']             = SBSLV_REV.description, SBSLV_REV.decode
registry['decoders']['generic']['SBUS_CTL']              = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']             = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']            = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']             = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG_DIAG']              = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']              = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']             = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']             = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']             = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SLV']                   = SLV.description, SLV.decode
registry['decoders']['generic']['SMP_ADR']               = SMP_ADR.description, SMP_ADR.decode
registry['decoders']['generic']['SMP_LEN']               = SMP_LEN.description, SMP_LEN.decode
registry['decoders']['generic']['SMP_LEN_ACTUAL']        = SMP_LEN_ACTUAL.description, SMP_LEN_ACTUAL.decode
registry['decoders']['generic']['SPI_CSR']               = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']                = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']            = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']                = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['SRC_CSR']               = SRC_CSR.description, SRC_CSR.decode
registry['decoders']['generic']['SRC_DAC_STIME']         = SRC_DAC_STIME.description, SRC_DAC_STIME.decode
registry['decoders']['generic']['SRC_DDS_ASF_CAL']       = SRC_DDS_ASF_CAL.description, SRC_DDS_ASF_CAL.decode
registry['decoders']['generic']['SRC_DDS_ASF_CAL_P']     = SRC_DDS_ASF_CAL_P.description, SRC_DDS_ASF_CAL_P.decode
registry['decoders']['generic']['SRC_REL']               = SRC_REL.description, SRC_REL.decode
registry['decoders']['generic']['SRC_TONE_ASF_COR']      = SRC_TONE_ASF_COR.description, SRC_TONE_ASF_COR.decode
registry['decoders']['generic']['SRC_TONE_CUR_PROF0_H']  = SRC_TONE_CUR_PROF0_H.description, SRC_TONE_CUR_PROF0_H.decode
registry['decoders']['generic']['SRC_TONE_CUR_PROF0_L']  = SRC_TONE_CUR_PROF0_L.description, SRC_TONE_CUR_PROF0_L.decode
registry['decoders']['generic']['SRC_TONE_SEQ']          = SRC_TONE_SEQ.description, SRC_TONE_SEQ.decode
registry['decoders']['generic']['SRC_TONE_SEQ_CTRL']     = SRC_TONE_SEQ_CTRL.description, SRC_TONE_SEQ_CTRL.decode
registry['decoders']['generic']['SRC_TONE_SEQ_P']        = SRC_TONE_SEQ_P.description, SRC_TONE_SEQ_P.decode
registry['decoders']['generic']['SRC_TONE_TERM_PROF0_H'] = SRC_TONE_TERM_PROF0_H.description, SRC_TONE_TERM_PROF0_H.decode
registry['decoders']['generic']['SRC_TONE_TERM_PROF0_L'] = SRC_TONE_TERM_PROF0_L.description, SRC_TONE_TERM_PROF0_L.decode
registry['decoders']['generic']['SRC_VCM_CAL']           = SRC_VCM_CAL.description, SRC_VCM_CAL.decode
registry['decoders']['generic']['SRC_VCM_CAL_P']         = SRC_VCM_CAL_P.description, SRC_VCM_CAL_P.decode
registry['decoders']['generic']['SRC_VCM_DAC_COR']       = SRC_VCM_DAC_COR.description, SRC_VCM_DAC_COR.decode
registry['decoders']['generic']['SRC_VCM_DAC_REF1']      = SRC_VCM_DAC_REF1.description, SRC_VCM_DAC_REF1.decode
registry['decoders']['generic']['SRC_VCM_DAC_REF2']      = SRC_VCM_DAC_REF2.description, SRC_VCM_DAC_REF2.decode
registry['decoders']['generic']['SRC_VOS_CAL']           = SRC_VOS_CAL.description, SRC_VOS_CAL.decode
registry['decoders']['generic']['SRC_VOS_CAL_P']         = SRC_VOS_CAL_P.description, SRC_VOS_CAL_P.decode
registry['decoders']['generic']['SRC_VOS_DAC_COR']       = SRC_VOS_DAC_COR.description, SRC_VOS_DAC_COR.decode
registry['decoders']['generic']['SRC_VOS_DAC_REF']       = SRC_VOS_DAC_REF.description, SRC_VOS_DAC_REF.decode
registry['decoders']['generic']['STAT']                  = STAT.description, STAT.decode
registry['decoders']['generic']['STP_CSR']               = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']             = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']           = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['SW_DEL']                = SW_DEL.description, SW_DEL.decode
registry['decoders']['generic']['SW_MEM_STIME']          = SW_MEM_STIME.description, SW_MEM_STIME.decode
registry['decoders']['generic']['SYNC']                  = SYNC.description, SYNC.decode
registry['decoders']['generic']['TAGDELAY']              = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['THRESHOLD1']            = THRESHOLD1.description, THRESHOLD1.decode
registry['decoders']['generic']['THRESHOLD2']            = THRESHOLD2.description, THRESHOLD2.decode
registry['decoders']['generic']['TRG_ANEG']              = TRG_ANEG.description, TRG_ANEG.decode
registry['decoders']['generic']['TRG_APOS']              = TRG_APOS.description, TRG_APOS.decode
registry['decoders']['generic']['TRG_DEL']               = TRG_DEL.description, TRG_DEL.decode
registry['decoders']['generic']['TRG_NEG']               = TRG_NEG.description, TRG_NEG.decode
registry['decoders']['generic']['TRG_POS']               = TRG_POS.description, TRG_POS.decode
registry['decoders']['generic']['TUNE_H']                = TUNE_H.description, TUNE_H.decode
registry['decoders']['generic']['TUNE_L']                = TUNE_L.description, TUNE_L.decode
registry['decoders']['generic']['UTP_TRIG']              = UTP_TRIG.description, UTP_TRIG.decode
registry['decoders']['generic']['VCM_CONNECT']           = VCM_CONNECT.description, VCM_CONNECT.decode
