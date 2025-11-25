#!/usr/bin/python3
# Fri Feb 21 19:40:19 2020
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

        FIELD_RST = (ADCHSCSR & SEG.ADCHSCSR_RST) >> SEG.ADCHSCSR_RST_OFFSET

        return ['%4s' % (ltoa(FIELD_RST)[-1:])]

################################################################################
#
class ADCSPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%5s%8s%5s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'MODE', 'GLBL_OE', 'PORT', 'SPEED'),'%5s%4s%7s%7s%7s%5s%8s%5s%6s' % ('----', '---', '------', '------', '------', '----', '-------', '----', '-----')]

    @staticmethod
    def decode(ADCSPI_CSR):

        FIELD_BUSY = (ADCSPI_CSR & SEG.ADCSPI_CSR_BUSY) >> SEG.ADCSPI_CSR_BUSY_OFFSET
        FIELD_SM = (ADCSPI_CSR & SEG.ADCSPI_CSR_SM) >> SEG.ADCSPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (ADCSPI_CSR & SEG.ADCSPI_CSR_RD_PTR) >> SEG.ADCSPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (ADCSPI_CSR & SEG.ADCSPI_CSR_RD_ERR) >> SEG.ADCSPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (ADCSPI_CSR & SEG.ADCSPI_CSR_WR_ERR) >> SEG.ADCSPI_CSR_WR_ERR_OFFSET
        FIELD_MODE = (ADCSPI_CSR & SEG.ADCSPI_CSR_MODE) >> SEG.ADCSPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (ADCSPI_CSR & SEG.ADCSPI_CSR_GLBL_OE) >> SEG.ADCSPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (ADCSPI_CSR & SEG.ADCSPI_CSR_PORT) >> SEG.ADCSPI_CSR_PORT_OFFSET
        FIELD_SPEED = (ADCSPI_CSR & SEG.ADCSPI_CSR_SPEED) >> SEG.ADCSPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%5s%8s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class ADCSPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ADCSPI_RD):

        FIELD_DAT = (ADCSPI_RD & SEG.ADCSPI_RD_DAT) >> SEG.ADCSPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ADCSPI_RD_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ADCSPI_RD_DMA):

        FIELD_DAT = (ADCSPI_RD_DMA & SEG.ADCSPI_RD_DMA_DAT) >> SEG.ADCSPI_RD_DMA_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ADCSPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(ADCSPI_WR):

        FIELD_RD_RST = (ADCSPI_WR & SEG.ADCSPI_WR_RD_RST) >> SEG.ADCSPI_WR_RD_RST_OFFSET
        FIELD_CS = (ADCSPI_WR & SEG.ADCSPI_WR_CS) >> SEG.ADCSPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (ADCSPI_WR & SEG.ADCSPI_WR_SHFT_CNT) >> SEG.ADCSPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (ADCSPI_WR & SEG.ADCSPI_WR_BYTE2) >> SEG.ADCSPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (ADCSPI_WR & SEG.ADCSPI_WR_BYTE1) >> SEG.ADCSPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (ADCSPI_WR & SEG.ADCSPI_WR_BYTE0) >> SEG.ADCSPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class ADCTAP:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s' % ('LSDEC', 'LSINC', 'LSTAP', 'HSDEC', 'HSINC', 'HSTAP'),'%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(ADCTAP):

        FIELD_LSDEC = (ADCTAP & SEG.ADCTAP_LSDEC) >> SEG.ADCTAP_LSDEC_OFFSET
        FIELD_LSINC = (ADCTAP & SEG.ADCTAP_LSINC) >> SEG.ADCTAP_LSINC_OFFSET
        FIELD_LSTAP = (ADCTAP & SEG.ADCTAP_LSTAP) >> SEG.ADCTAP_LSTAP_OFFSET
        FIELD_HSDEC = (ADCTAP & SEG.ADCTAP_HSDEC) >> SEG.ADCTAP_HSDEC_OFFSET
        FIELD_HSINC = (ADCTAP & SEG.ADCTAP_HSINC) >> SEG.ADCTAP_HSINC_OFFSET
        FIELD_HSTAP = (ADCTAP & SEG.ADCTAP_HSTAP) >> SEG.ADCTAP_HSTAP_OFFSET

        return ['%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_LSDEC)[-1:],ltoa(FIELD_LSINC)[-1:],ltoa(FIELD_LSTAP)[-2:],ltoa(FIELD_HSDEC)[-1:],ltoa(FIELD_HSINC)[-1:],ltoa(FIELD_HSTAP)[-2:])]

################################################################################
#
class ADC_MAX:

    @staticmethod
    def description():
        return ['%8s%8s' % ('CH1_MAX', 'CH0_MAX'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(ADC_MAX):

        FIELD_CH1_MAX = (ADC_MAX & SEG.ADC_MAX_CH1_MAX) >> SEG.ADC_MAX_CH1_MAX_OFFSET
        FIELD_CH0_MAX = (ADC_MAX & SEG.ADC_MAX_CH0_MAX) >> SEG.ADC_MAX_CH0_MAX_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_CH1_MAX)[-4:],ltoa(FIELD_CH0_MAX)[-4:])]

################################################################################
#
class ARM_SEL:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('CH3', 'CH2', 'CH1', 'CH0'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(ARM_SEL):

        FIELD_CH3 = (ARM_SEL & CPLD.ARM_SEL_CH3) >> CPLD.ARM_SEL_CH3_OFFSET
        FIELD_CH2 = (ARM_SEL & CPLD.ARM_SEL_CH2) >> CPLD.ARM_SEL_CH2_OFFSET
        FIELD_CH1 = (ARM_SEL & CPLD.ARM_SEL_CH1) >> CPLD.ARM_SEL_CH1_OFFSET
        FIELD_CH0 = (ARM_SEL & CPLD.ARM_SEL_CH0) >> CPLD.ARM_SEL_CH0_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:],ltoa(FIELD_CH0)[-1:])]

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
class CPU:

    @staticmethod
    def description():
        return ['%13s%10s%4s' % ('MASTER_START', 'START_TRG', 'TRG'),'%13s%10s%4s' % ('------------', '---------', '---')]

    @staticmethod
    def decode(CPU):

        FIELD_MASTER_START = (CPU & SEG.CPU_MASTER_START) >> SEG.CPU_MASTER_START_OFFSET
        FIELD_START_TRG = (CPU & SEG.CPU_START_TRG) >> SEG.CPU_START_TRG_OFFSET
        FIELD_TRG = (CPU & SEG.CPU_TRG) >> SEG.CPU_TRG_OFFSET

        return ['%13s%10s%4s' % (ltoa(FIELD_MASTER_START)[-1:],ltoa(FIELD_START_TRG)[-1:],ltoa(FIELD_TRG)[-1:])]

################################################################################
#
class CSA_CALTBL:

    @staticmethod
    def description():
        return ['%7s' % ('TAPDLY',),'%7s' % ('------',)]

    @staticmethod
    def decode(CSA_CALTBL):

        FIELD_TAPDLY = (CSA_CALTBL & SEG.CSA_CALTBL_TAPDLY) >> SEG.CSA_CALTBL_TAPDLY_OFFSET

        return ['%7s' % (ltoa(FIELD_TAPDLY)[-2:])]

################################################################################
#
class CSA_CALTBL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(CSA_CALTBL_P):

        FIELD_ADR = (CSA_CALTBL_P & SEG.CSA_CALTBL_P_ADR) >> SEG.CSA_CALTBL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class CSA_CSR:

    @staticmethod
    def description():
        return ['%5s%11s%15s%18s%4s%7s%14s%15s%10s%9s' % ('MODE', 'CAL_ENABLE', 'CAL_PULSE_INIT', 'CAL_PULSE_DET_BSY', 'TAP', 'TPHASE', 'FORCE_DDC_RST', 'FORCE_FIFO_RST', 'TRIG_MSTR', 'FREQ_SEL'),'%5s%11s%15s%18s%4s%7s%14s%15s%10s%9s' % ('----', '----------', '--------------', '-----------------', '---', '------', '-------------', '--------------', '---------', '--------')]

    @staticmethod
    def decode(CSA_CSR):

        FIELD_MODE = (CSA_CSR & SEG.CSA_CSR_MODE) >> SEG.CSA_CSR_MODE_OFFSET
        FIELD_CAL_ENABLE = (CSA_CSR & SEG.CSA_CSR_CAL_ENABLE) >> SEG.CSA_CSR_CAL_ENABLE_OFFSET
        FIELD_CAL_PULSE_INIT = (CSA_CSR & SEG.CSA_CSR_CAL_PULSE_INIT) >> SEG.CSA_CSR_CAL_PULSE_INIT_OFFSET
        FIELD_CAL_PULSE_DET_BSY = (CSA_CSR & SEG.CSA_CSR_CAL_PULSE_DET_BSY) >> SEG.CSA_CSR_CAL_PULSE_DET_BSY_OFFSET
        FIELD_TAP = (CSA_CSR & SEG.CSA_CSR_TAP) >> SEG.CSA_CSR_TAP_OFFSET
        FIELD_TPHASE = (CSA_CSR & SEG.CSA_CSR_TPHASE) >> SEG.CSA_CSR_TPHASE_OFFSET
        FIELD_FORCE_DDC_RST = (CSA_CSR & SEG.CSA_CSR_FORCE_DDC_RST) >> SEG.CSA_CSR_FORCE_DDC_RST_OFFSET
        FIELD_FORCE_FIFO_RST = (CSA_CSR & SEG.CSA_CSR_FORCE_FIFO_RST) >> SEG.CSA_CSR_FORCE_FIFO_RST_OFFSET
        FIELD_TRIG_MSTR = (CSA_CSR & SEG.CSA_CSR_TRIG_MSTR) >> SEG.CSA_CSR_TRIG_MSTR_OFFSET
        FIELD_FREQ_SEL = (CSA_CSR & SEG.CSA_CSR_FREQ_SEL) >> SEG.CSA_CSR_FREQ_SEL_OFFSET

        return ['%5s%11s%15s%18s%4s%7s%14s%15s%10s%9s' % (ltoa(FIELD_MODE)[-1:],ltoa(FIELD_CAL_ENABLE)[-1:],ltoa(FIELD_CAL_PULSE_INIT)[-1:],ltoa(FIELD_CAL_PULSE_DET_BSY)[-1:],ltoa(FIELD_TAP)[-2:],ltoa(FIELD_TPHASE)[-1:],ltoa(FIELD_FORCE_DDC_RST)[-1:],ltoa(FIELD_FORCE_FIFO_RST)[-1:],ltoa(FIELD_TRIG_MSTR)[-1:],ltoa(FIELD_FREQ_SEL)[-2:])]

################################################################################
#
class CSA_FIFORST_CAL:

    @staticmethod
    def description():
        return ['%14s%7s%7s' % ('PULSE_DET_BSY', 'NEGCNT', 'POSCNT'),'%14s%7s%7s' % ('-------------', '------', '------')]

    @staticmethod
    def decode(CSA_FIFORST_CAL):

        FIELD_PULSE_DET_BSY = (CSA_FIFORST_CAL & SEG.CSA_FIFORST_CAL_PULSE_DET_BSY) >> SEG.CSA_FIFORST_CAL_PULSE_DET_BSY_OFFSET
        FIELD_NEGCNT = (CSA_FIFORST_CAL & SEG.CSA_FIFORST_CAL_NEGCNT) >> SEG.CSA_FIFORST_CAL_NEGCNT_OFFSET
        FIELD_POSCNT = (CSA_FIFORST_CAL & SEG.CSA_FIFORST_CAL_POSCNT) >> SEG.CSA_FIFORST_CAL_POSCNT_OFFSET

        return ['%14s%7s%7s' % (ltoa(FIELD_PULSE_DET_BSY)[-1:],ltoa(FIELD_NEGCNT)[-2:],ltoa(FIELD_POSCNT)[-2:])]

################################################################################
#
class CSA_HS0FIFORST_CAL:

    @staticmethod
    def description():
        return ['%14s%7s%7s' % ('PULSE_DET_BSY', 'NEGCNT', 'POSCNT'),'%14s%7s%7s' % ('-------------', '------', '------')]

    @staticmethod
    def decode(CSA_HS0FIFORST_CAL):

        FIELD_PULSE_DET_BSY = (CSA_HS0FIFORST_CAL & SEG.CSA_HS0FIFORST_CAL_PULSE_DET_BSY) >> SEG.CSA_HS0FIFORST_CAL_PULSE_DET_BSY_OFFSET
        FIELD_NEGCNT = (CSA_HS0FIFORST_CAL & SEG.CSA_HS0FIFORST_CAL_NEGCNT) >> SEG.CSA_HS0FIFORST_CAL_NEGCNT_OFFSET
        FIELD_POSCNT = (CSA_HS0FIFORST_CAL & SEG.CSA_HS0FIFORST_CAL_POSCNT) >> SEG.CSA_HS0FIFORST_CAL_POSCNT_OFFSET

        return ['%14s%7s%7s' % (ltoa(FIELD_PULSE_DET_BSY)[-1:],ltoa(FIELD_NEGCNT)[-2:],ltoa(FIELD_POSCNT)[-2:])]

################################################################################
#
class CSA_HS1FIFORST_CAL:

    @staticmethod
    def description():
        return ['%14s%7s%7s' % ('PULSE_DET_BSY', 'NEGCNT', 'POSCNT'),'%14s%7s%7s' % ('-------------', '------', '------')]

    @staticmethod
    def decode(CSA_HS1FIFORST_CAL):

        FIELD_PULSE_DET_BSY = (CSA_HS1FIFORST_CAL & SEG.CSA_HS1FIFORST_CAL_PULSE_DET_BSY) >> SEG.CSA_HS1FIFORST_CAL_PULSE_DET_BSY_OFFSET
        FIELD_NEGCNT = (CSA_HS1FIFORST_CAL & SEG.CSA_HS1FIFORST_CAL_NEGCNT) >> SEG.CSA_HS1FIFORST_CAL_NEGCNT_OFFSET
        FIELD_POSCNT = (CSA_HS1FIFORST_CAL & SEG.CSA_HS1FIFORST_CAL_POSCNT) >> SEG.CSA_HS1FIFORST_CAL_POSCNT_OFFSET

        return ['%14s%7s%7s' % (ltoa(FIELD_PULSE_DET_BSY)[-1:],ltoa(FIELD_NEGCNT)[-2:],ltoa(FIELD_POSCNT)[-2:])]

################################################################################
#
class CSA_LSFIFORST_CAL:

    @staticmethod
    def description():
        return ['%14s%7s%7s' % ('PULSE_DET_BSY', 'NEGCNT', 'POSCNT'),'%14s%7s%7s' % ('-------------', '------', '------')]

    @staticmethod
    def decode(CSA_LSFIFORST_CAL):

        FIELD_PULSE_DET_BSY = (CSA_LSFIFORST_CAL & SEG.CSA_LSFIFORST_CAL_PULSE_DET_BSY) >> SEG.CSA_LSFIFORST_CAL_PULSE_DET_BSY_OFFSET
        FIELD_NEGCNT = (CSA_LSFIFORST_CAL & SEG.CSA_LSFIFORST_CAL_NEGCNT) >> SEG.CSA_LSFIFORST_CAL_NEGCNT_OFFSET
        FIELD_POSCNT = (CSA_LSFIFORST_CAL & SEG.CSA_LSFIFORST_CAL_POSCNT) >> SEG.CSA_LSFIFORST_CAL_POSCNT_OFFSET

        return ['%14s%7s%7s' % (ltoa(FIELD_PULSE_DET_BSY)[-1:],ltoa(FIELD_NEGCNT)[-2:],ltoa(FIELD_POSCNT)[-2:])]

################################################################################
#
class CSA_SYNCDDCRST_CAL:

    @staticmethod
    def description():
        return ['%14s%7s%7s' % ('PULSE_DET_BSY', 'NEGCNT', 'POSCNT'),'%14s%7s%7s' % ('-------------', '------', '------')]

    @staticmethod
    def decode(CSA_SYNCDDCRST_CAL):

        FIELD_PULSE_DET_BSY = (CSA_SYNCDDCRST_CAL & SEG.CSA_SYNCDDCRST_CAL_PULSE_DET_BSY) >> SEG.CSA_SYNCDDCRST_CAL_PULSE_DET_BSY_OFFSET
        FIELD_NEGCNT = (CSA_SYNCDDCRST_CAL & SEG.CSA_SYNCDDCRST_CAL_NEGCNT) >> SEG.CSA_SYNCDDCRST_CAL_NEGCNT_OFFSET
        FIELD_POSCNT = (CSA_SYNCDDCRST_CAL & SEG.CSA_SYNCDDCRST_CAL_POSCNT) >> SEG.CSA_SYNCDDCRST_CAL_POSCNT_OFFSET

        return ['%14s%7s%7s' % (ltoa(FIELD_PULSE_DET_BSY)[-1:],ltoa(FIELD_NEGCNT)[-2:],ltoa(FIELD_POSCNT)[-2:])]

################################################################################
#
class CSA_SYNCTRIG_CAL:

    @staticmethod
    def description():
        return ['%14s%7s%7s' % ('PULSE_DET_BSY', 'NEGCNT', 'POSCNT'),'%14s%7s%7s' % ('-------------', '------', '------')]

    @staticmethod
    def decode(CSA_SYNCTRIG_CAL):

        FIELD_PULSE_DET_BSY = (CSA_SYNCTRIG_CAL & SEG.CSA_SYNCTRIG_CAL_PULSE_DET_BSY) >> SEG.CSA_SYNCTRIG_CAL_PULSE_DET_BSY_OFFSET
        FIELD_NEGCNT = (CSA_SYNCTRIG_CAL & SEG.CSA_SYNCTRIG_CAL_NEGCNT) >> SEG.CSA_SYNCTRIG_CAL_NEGCNT_OFFSET
        FIELD_POSCNT = (CSA_SYNCTRIG_CAL & SEG.CSA_SYNCTRIG_CAL_POSCNT) >> SEG.CSA_SYNCTRIG_CAL_POSCNT_OFFSET

        return ['%14s%7s%7s' % (ltoa(FIELD_PULSE_DET_BSY)[-1:],ltoa(FIELD_NEGCNT)[-2:],ltoa(FIELD_POSCNT)[-2:])]

################################################################################
#
class DBG_CSA_IDLY_RB:

    @staticmethod
    def description():
        return ['%8s%9s%10s%11s%11s%8s' % ('SYNCDDC', 'SYNCTRIG', 'LSFIFORST', 'HS1FIFORST', 'HS0FIFORST', 'FIFORST'),'%8s%9s%10s%11s%11s%8s' % ('-------', '--------', '---------', '----------', '----------', '-------')]

    @staticmethod
    def decode(DBG_CSA_IDLY_RB):

        FIELD_SYNCDDC = (DBG_CSA_IDLY_RB & SEG.DBG_CSA_IDLY_RB_SYNCDDC) >> SEG.DBG_CSA_IDLY_RB_SYNCDDC_OFFSET
        FIELD_SYNCTRIG = (DBG_CSA_IDLY_RB & SEG.DBG_CSA_IDLY_RB_SYNCTRIG) >> SEG.DBG_CSA_IDLY_RB_SYNCTRIG_OFFSET
        FIELD_LSFIFORST = (DBG_CSA_IDLY_RB & SEG.DBG_CSA_IDLY_RB_LSFIFORST) >> SEG.DBG_CSA_IDLY_RB_LSFIFORST_OFFSET
        FIELD_HS1FIFORST = (DBG_CSA_IDLY_RB & SEG.DBG_CSA_IDLY_RB_HS1FIFORST) >> SEG.DBG_CSA_IDLY_RB_HS1FIFORST_OFFSET
        FIELD_HS0FIFORST = (DBG_CSA_IDLY_RB & SEG.DBG_CSA_IDLY_RB_HS0FIFORST) >> SEG.DBG_CSA_IDLY_RB_HS0FIFORST_OFFSET
        FIELD_FIFORST = (DBG_CSA_IDLY_RB & SEG.DBG_CSA_IDLY_RB_FIFORST) >> SEG.DBG_CSA_IDLY_RB_FIFORST_OFFSET

        return ['%8s%9s%10s%11s%11s%8s' % (ltoa(FIELD_SYNCDDC)[-2:],ltoa(FIELD_SYNCTRIG)[-2:],ltoa(FIELD_LSFIFORST)[-2:],ltoa(FIELD_HS1FIFORST)[-2:],ltoa(FIELD_HS0FIFORST)[-2:],ltoa(FIELD_FIFORST)[-2:])]

################################################################################
#
class DBG_CSA_IOMUX:

    @staticmethod
    def description():
        return ['%5s%5s' % ('SEL1', 'SEL0'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(DBG_CSA_IOMUX):

        FIELD_SEL1 = (DBG_CSA_IOMUX & SEG.DBG_CSA_IOMUX_SEL1) >> SEG.DBG_CSA_IOMUX_SEL1_OFFSET
        FIELD_SEL0 = (DBG_CSA_IOMUX & SEG.DBG_CSA_IOMUX_SEL0) >> SEG.DBG_CSA_IOMUX_SEL0_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_SEL1)[-2:],ltoa(FIELD_SEL0)[-2:])]

################################################################################
#
class DBG_CSA_IO_OVRD:

    @staticmethod
    def description():
        return ['%11s%13s%13s%15s%12s%14s' % ('DDCRST_SEL', 'DDCRST_RDVAL', 'SYNCTRIG_SEL', 'SYNCTRIG_RDVAL', 'FIFORST_SEL', 'FIFORST_RDVAL'),'%11s%13s%13s%15s%12s%14s' % ('----------', '------------', '------------', '--------------', '-----------', '-------------')]

    @staticmethod
    def decode(DBG_CSA_IO_OVRD):

        FIELD_DDCRST_SEL = (DBG_CSA_IO_OVRD & SEG.DBG_CSA_IO_OVRD_DDCRST_SEL) >> SEG.DBG_CSA_IO_OVRD_DDCRST_SEL_OFFSET
        FIELD_DDCRST_RDVAL = (DBG_CSA_IO_OVRD & SEG.DBG_CSA_IO_OVRD_DDCRST_RDVAL) >> SEG.DBG_CSA_IO_OVRD_DDCRST_RDVAL_OFFSET
        FIELD_SYNCTRIG_SEL = (DBG_CSA_IO_OVRD & SEG.DBG_CSA_IO_OVRD_SYNCTRIG_SEL) >> SEG.DBG_CSA_IO_OVRD_SYNCTRIG_SEL_OFFSET
        FIELD_SYNCTRIG_RDVAL = (DBG_CSA_IO_OVRD & SEG.DBG_CSA_IO_OVRD_SYNCTRIG_RDVAL) >> SEG.DBG_CSA_IO_OVRD_SYNCTRIG_RDVAL_OFFSET
        FIELD_FIFORST_SEL = (DBG_CSA_IO_OVRD & SEG.DBG_CSA_IO_OVRD_FIFORST_SEL) >> SEG.DBG_CSA_IO_OVRD_FIFORST_SEL_OFFSET
        FIELD_FIFORST_RDVAL = (DBG_CSA_IO_OVRD & SEG.DBG_CSA_IO_OVRD_FIFORST_RDVAL) >> SEG.DBG_CSA_IO_OVRD_FIFORST_RDVAL_OFFSET

        return ['%11s%13s%13s%15s%12s%14s' % (ltoa(FIELD_DDCRST_SEL)[-1:],ltoa(FIELD_DDCRST_RDVAL)[-1:],ltoa(FIELD_SYNCTRIG_SEL)[-1:],ltoa(FIELD_SYNCTRIG_RDVAL)[-1:],ltoa(FIELD_FIFORST_SEL)[-1:],ltoa(FIELD_FIFORST_RDVAL)[-1:])]

################################################################################
#
class DBG_CSA_MEM:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_CSA_MEM):

        FIELD_DAT = (DBG_CSA_MEM & SEG.DBG_CSA_MEM_DAT) >> SEG.DBG_CSA_MEM_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class DBG_CSA_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DBG_CSA_MEM_P):

        FIELD_ADR = (DBG_CSA_MEM_P & SEG.DBG_CSA_MEM_P_ADR) >> SEG.DBG_CSA_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class DBG_UTP_TDLY:

    @staticmethod
    def description():
        return ['%6s%9s' % ('STAGE', 'TRIG_DLY'),'%6s%9s' % ('-----', '--------')]

    @staticmethod
    def decode(DBG_UTP_TDLY):

        FIELD_STAGE = (DBG_UTP_TDLY & SEG.DBG_UTP_TDLY_STAGE) >> SEG.DBG_UTP_TDLY_STAGE_OFFSET
        FIELD_TRIG_DLY = (DBG_UTP_TDLY & SEG.DBG_UTP_TDLY_TRIG_DLY) >> SEG.DBG_UTP_TDLY_TRIG_DLY_OFFSET

        return ['%6s%9s' % (ltoa(FIELD_STAGE)[-1:],ltoa(FIELD_TRIG_DLY)[-4:])]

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
class DDC_DEBUG:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDC_DEBUG):

        FIELD_DAT = (DDC_DEBUG & SEG.DDC_DEBUG_DAT) >> SEG.DDC_DEBUG_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDR_BIST_CSR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%6s' % ('EDAT_PTR', 'ERR', 'DAT_SEL', 'START'),'%9s%4s%8s%6s' % ('--------', '---', '-------', '-----')]

    @staticmethod
    def decode(DDR_BIST_CSR):

        FIELD_EDAT_PTR = (DDR_BIST_CSR & SEG.DDR_BIST_CSR_EDAT_PTR) >> SEG.DDR_BIST_CSR_EDAT_PTR_OFFSET
        FIELD_ERR = (DDR_BIST_CSR & SEG.DDR_BIST_CSR_ERR) >> SEG.DDR_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (DDR_BIST_CSR & SEG.DDR_BIST_CSR_DAT_SEL) >> SEG.DDR_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (DDR_BIST_CSR & SEG.DDR_BIST_CSR_START) >> SEG.DDR_BIST_CSR_START_OFFSET

        return ['%9s%4s%8s%6s' % (ltoa(FIELD_EDAT_PTR)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class DDR_BIST_DPTH:

    @staticmethod
    def description():
        return ['%9s' % ('DEPTH',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_DPTH):

        FIELD_DEPTH = (DDR_BIST_DPTH & SEG.DDR_BIST_DPTH_DEPTH) >> SEG.DDR_BIST_DPTH_DEPTH_OFFSET

        return ['%9s' % (ltoa(FIELD_DEPTH)[-8:])]

################################################################################
#
class DDR_BIST_EADR:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_EADR):

        FIELD_ADDR = (DDR_BIST_EADR & SEG.DDR_BIST_EADR_ADDR) >> SEG.DDR_BIST_EADR_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class DDR_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDR_BIST_EDAT):

        FIELD_BITS = (DDR_BIST_EDAT & SEG.DDR_BIST_EDAT_BITS) >> SEG.DDR_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class DDSCSR:

    @staticmethod
    def description():
        return ['%5s%4s' % ('BSYM', 'RST'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(DDSCSR):

        FIELD_BSYM = (DDSCSR & SEG.DDSCSR_BSYM) >> SEG.DDSCSR_BSYM_OFFSET
        FIELD_RST = (DDSCSR & SEG.DDSCSR_RST) >> SEG.DDSCSR_RST_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_BSYM)[-1:],ltoa(FIELD_RST)[-1:])]

################################################################################
#
class DDSDAT0:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDSDAT0):

        FIELD_DAT = (DDSDAT0 & SEG.DDSDAT0_DAT) >> SEG.DDSDAT0_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDSDAT1:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDSDAT1):

        FIELD_DAT = (DDSDAT1 & SEG.DDSDAT1_DAT) >> SEG.DDSDAT1_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDSINST:

    @staticmethod
    def description():
        return ['%4s%5s' % ('RW', 'INST'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(DDSINST):

        FIELD_RW = (DDSINST & SEG.DDSINST_RW) >> SEG.DDSINST_RW_OFFSET
        FIELD_INST = (DDSINST & SEG.DDSINST_INST) >> SEG.DDSINST_INST_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_RW)[-1:],ltoa(FIELD_INST)[-2:])]

################################################################################
#
class DDSSW:

    @staticmethod
    def description():
        return ['%4s' % ('SW',),'%4s' % ('---',)]

    @staticmethod
    def decode(DDSSW):

        FIELD_SW = (DDSSW & SEG.DDSSW_SW) >> SEG.DDSSW_SW_OFFSET

        return ['%4s' % (ltoa(FIELD_SW)[-3:])]

################################################################################
#
class DDS_DEL:

    @staticmethod
    def description():
        return ['%5s' % ('DEL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DDS_DEL):

        FIELD_DEL = (DDS_DEL & SEG.DDS_DEL_DEL) >> SEG.DDS_DEL_DEL_OFFSET

        return ['%5s' % (ltoa(FIELD_DEL)[-4:])]

################################################################################
#
class DSPDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSPDAT):

        FIELD_DAT = (DSPDAT & SEG.DSPDAT_DAT) >> SEG.DSPDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSPDAT_CSR:

    @staticmethod
    def description():
        return ['%9s%8s%5s%6s%8s%9s%9s%5s%6s%9s%10s%6s' % ('DSP_CMPL', 'PARKREQ', 'PARK', 'DECIM', 'DDC_ENA', 'FILT_ENA', 'MEM_CMPL', 'LPRB', 'SWCTL', 'BACK_IGN', 'DIVBY_ENA', 'DIVBY'),'%9s%8s%5s%6s%8s%9s%9s%5s%6s%9s%10s%6s' % ('--------', '-------', '----', '-----', '-------', '--------', '--------', '----', '-----', '--------', '---------', '-----')]

    @staticmethod
    def decode(DSPDAT_CSR):

        FIELD_DSP_CMPL = (DSPDAT_CSR & SEG.DSPDAT_CSR_DSP_CMPL) >> SEG.DSPDAT_CSR_DSP_CMPL_OFFSET
        FIELD_PARKREQ = (DSPDAT_CSR & SEG.DSPDAT_CSR_PARKREQ) >> SEG.DSPDAT_CSR_PARKREQ_OFFSET
        FIELD_PARK = (DSPDAT_CSR & SEG.DSPDAT_CSR_PARK) >> SEG.DSPDAT_CSR_PARK_OFFSET
        FIELD_DECIM = (DSPDAT_CSR & SEG.DSPDAT_CSR_DECIM) >> SEG.DSPDAT_CSR_DECIM_OFFSET
        FIELD_DDC_ENA = (DSPDAT_CSR & SEG.DSPDAT_CSR_DDC_ENA) >> SEG.DSPDAT_CSR_DDC_ENA_OFFSET
        FIELD_FILT_ENA = (DSPDAT_CSR & SEG.DSPDAT_CSR_FILT_ENA) >> SEG.DSPDAT_CSR_FILT_ENA_OFFSET
        FIELD_MEM_CMPL = (DSPDAT_CSR & SEG.DSPDAT_CSR_MEM_CMPL) >> SEG.DSPDAT_CSR_MEM_CMPL_OFFSET
        FIELD_LPRB = (DSPDAT_CSR & SEG.DSPDAT_CSR_LPRB) >> SEG.DSPDAT_CSR_LPRB_OFFSET
        FIELD_SWCTL = (DSPDAT_CSR & SEG.DSPDAT_CSR_SWCTL) >> SEG.DSPDAT_CSR_SWCTL_OFFSET
        FIELD_BACK_IGN = (DSPDAT_CSR & SEG.DSPDAT_CSR_BACK_IGN) >> SEG.DSPDAT_CSR_BACK_IGN_OFFSET
        FIELD_DIVBY_ENA = (DSPDAT_CSR & SEG.DSPDAT_CSR_DIVBY_ENA) >> SEG.DSPDAT_CSR_DIVBY_ENA_OFFSET
        FIELD_DIVBY = (DSPDAT_CSR & SEG.DSPDAT_CSR_DIVBY) >> SEG.DSPDAT_CSR_DIVBY_OFFSET

        return ['%9s%8s%5s%6s%8s%9s%9s%5s%6s%9s%10s%6s' % (ltoa(FIELD_DSP_CMPL)[-1:],ltoa(FIELD_PARKREQ)[-1:],ltoa(FIELD_PARK)[-1:],ltoa(FIELD_DECIM)[-1:],ltoa(FIELD_DDC_ENA)[-1:],ltoa(FIELD_FILT_ENA)[-1:],ltoa(FIELD_MEM_CMPL)[-1:],ltoa(FIELD_LPRB)[-1:],ltoa(FIELD_SWCTL)[-1:],ltoa(FIELD_BACK_IGN)[-1:],ltoa(FIELD_DIVBY_ENA)[-1:],ltoa(FIELD_DIVBY)[-3:])]

################################################################################
#
class DSPDAT_ENA:

    @staticmethod
    def description():
        return ['%8s%8s%4s' % ('ACC_ERR', 'PRK_ERR', 'ENA'),'%8s%8s%4s' % ('-------', '-------', '---')]

    @staticmethod
    def decode(DSPDAT_ENA):

        FIELD_ACC_ERR = (DSPDAT_ENA & SEG.DSPDAT_ENA_ACC_ERR) >> SEG.DSPDAT_ENA_ACC_ERR_OFFSET
        FIELD_PRK_ERR = (DSPDAT_ENA & SEG.DSPDAT_ENA_PRK_ERR) >> SEG.DSPDAT_ENA_PRK_ERR_OFFSET
        FIELD_ENA = (DSPDAT_ENA & SEG.DSPDAT_ENA_ENA) >> SEG.DSPDAT_ENA_ENA_OFFSET

        return ['%8s%8s%4s' % (ltoa(FIELD_ACC_ERR)[-1:],ltoa(FIELD_PRK_ERR)[-1:],ltoa(FIELD_ENA)[-1:])]

################################################################################
#
class DSPDAT_LEN:

    @staticmethod
    def description():
        return ['%8s' % ('LEN',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DSPDAT_LEN):

        FIELD_LEN = (DSPDAT_LEN & SEG.DSPDAT_LEN_LEN) >> SEG.DSPDAT_LEN_LEN_OFFSET

        return ['%8s' % (ltoa(FIELD_LEN)[-7:])]

################################################################################
#
class DSPDAT_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DSPDAT_P):

        FIELD_ADR = (DSPDAT_P & SEG.DSPDAT_P_ADR) >> SEG.DSPDAT_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class DSPDAT_RESEQ:

    @staticmethod
    def description():
        return ['%4s%8s' % ('ENA', 'LEN'),'%4s%8s' % ('---', '-------')]

    @staticmethod
    def decode(DSPDAT_RESEQ):

        FIELD_ENA = (DSPDAT_RESEQ & SEG.DSPDAT_RESEQ_ENA) >> SEG.DSPDAT_RESEQ_ENA_OFFSET
        FIELD_LEN = (DSPDAT_RESEQ & SEG.DSPDAT_RESEQ_LEN) >> SEG.DSPDAT_RESEQ_LEN_OFFSET

        return ['%4s%8s' % (ltoa(FIELD_ENA)[-1:],ltoa(FIELD_LEN)[-7:])]

################################################################################
#
class DSP_CSR:

    @staticmethod
    def description():
        return ['%4s%5s%4s' % ('CUR', 'STRT', 'OVR'),'%4s%5s%4s' % ('---', '----', '---')]

    @staticmethod
    def decode(DSP_CSR):

        FIELD_CUR = (DSP_CSR & SEG.DSP_CSR_CUR) >> SEG.DSP_CSR_CUR_OFFSET
        FIELD_STRT = (DSP_CSR & SEG.DSP_CSR_STRT) >> SEG.DSP_CSR_STRT_OFFSET
        FIELD_OVR = (DSP_CSR & SEG.DSP_CSR_OVR) >> SEG.DSP_CSR_OVR_OFFSET

        return ['%4s%5s%4s' % (ltoa(FIELD_CUR)[-1:],ltoa(FIELD_STRT)[-1:],ltoa(FIELD_OVR)[-1:])]

################################################################################
#
class DSP_DBG:

    @staticmethod
    def description():
        return ['%7s%8s' % ('ADC_SM', 'CUR_TRG'),'%7s%8s' % ('------', '-------')]

    @staticmethod
    def decode(DSP_DBG):

        FIELD_ADC_SM = (DSP_DBG & SEG.DSP_DBG_ADC_SM) >> SEG.DSP_DBG_ADC_SM_OFFSET
        FIELD_CUR_TRG = (DSP_DBG & SEG.DSP_DBG_CUR_TRG) >> SEG.DSP_DBG_CUR_TRG_OFFSET

        return ['%7s%8s' % (ltoa(FIELD_ADC_SM)[-1:],ltoa(FIELD_CUR_TRG)[-4:])]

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
class EVENT:

    @staticmethod
    def description():
        return ['%11s%11s%8s%9s%7s%8s%9s%10s' % ('STRAP_DMDX', 'STRAP_FPGA', 'STOP_EN', 'STOP_SEL', 'ARM_EN', 'ARM_SEL', 'START_EN', 'START_SEL'),'%11s%11s%8s%9s%7s%8s%9s%10s' % ('----------', '----------', '-------', '--------', '------', '-------', '--------', '---------')]

    @staticmethod
    def decode(EVENT):

        FIELD_STRAP_DMDX = (EVENT & SEG.EVENT_STRAP_DMDX) >> SEG.EVENT_STRAP_DMDX_OFFSET
        FIELD_STRAP_FPGA = (EVENT & SEG.EVENT_STRAP_FPGA) >> SEG.EVENT_STRAP_FPGA_OFFSET
        FIELD_STOP_EN = (EVENT & SEG.EVENT_STOP_EN) >> SEG.EVENT_STOP_EN_OFFSET
        FIELD_STOP_SEL = (EVENT & SEG.EVENT_STOP_SEL) >> SEG.EVENT_STOP_SEL_OFFSET
        FIELD_ARM_EN = (EVENT & SEG.EVENT_ARM_EN) >> SEG.EVENT_ARM_EN_OFFSET
        FIELD_ARM_SEL = (EVENT & SEG.EVENT_ARM_SEL) >> SEG.EVENT_ARM_SEL_OFFSET
        FIELD_START_EN = (EVENT & SEG.EVENT_START_EN) >> SEG.EVENT_START_EN_OFFSET
        FIELD_START_SEL = (EVENT & SEG.EVENT_START_SEL) >> SEG.EVENT_START_SEL_OFFSET

        return ['%11s%11s%8s%9s%7s%8s%9s%10s' % (ltoa(FIELD_STRAP_DMDX)[-1:],ltoa(FIELD_STRAP_FPGA)[-1:],ltoa(FIELD_STOP_EN)[-1:],ltoa(FIELD_STOP_SEL)[-1:],ltoa(FIELD_ARM_EN)[-1:],ltoa(FIELD_ARM_SEL)[-1:],ltoa(FIELD_START_EN)[-1:],ltoa(FIELD_START_SEL)[-1:])]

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
class FILT:

    @staticmethod
    def description():
        return ['%6s' % ('COEF',),'%6s' % ('-----',)]

    @staticmethod
    def decode(FILT):

        FIELD_COEF = (FILT & SEG.FILT_COEF) >> SEG.FILT_COEF_OFFSET

        return ['%6s' % (ltoa(FIELD_COEF)[-5:])]

################################################################################
#
class FILT_CSR:

    @staticmethod
    def description():
        return ['%10s%10s%5s%4s%6s%4s' % ('UFLOW_ERR', 'OFLOW_ERR', 'LOAD', 'BSY', 'DIRTY', 'ENA'),'%10s%10s%5s%4s%6s%4s' % ('---------', '---------', '----', '---', '-----', '---')]

    @staticmethod
    def decode(FILT_CSR):

        FIELD_UFLOW_ERR = (FILT_CSR & SEG.FILT_CSR_UFLOW_ERR) >> SEG.FILT_CSR_UFLOW_ERR_OFFSET
        FIELD_OFLOW_ERR = (FILT_CSR & SEG.FILT_CSR_OFLOW_ERR) >> SEG.FILT_CSR_OFLOW_ERR_OFFSET
        FIELD_LOAD = (FILT_CSR & SEG.FILT_CSR_LOAD) >> SEG.FILT_CSR_LOAD_OFFSET
        FIELD_BSY = (FILT_CSR & SEG.FILT_CSR_BSY) >> SEG.FILT_CSR_BSY_OFFSET
        FIELD_DIRTY = (FILT_CSR & SEG.FILT_CSR_DIRTY) >> SEG.FILT_CSR_DIRTY_OFFSET
        FIELD_ENA = (FILT_CSR & SEG.FILT_CSR_ENA) >> SEG.FILT_CSR_ENA_OFFSET

        return ['%10s%10s%5s%4s%6s%4s' % (ltoa(FIELD_UFLOW_ERR)[-1:],ltoa(FIELD_OFLOW_ERR)[-1:],ltoa(FIELD_LOAD)[-1:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_DIRTY)[-1:],ltoa(FIELD_ENA)[-1:])]

################################################################################
#
class FILT_P:

    @staticmethod
    def description():
        return ['%4s' % ('TAP',),'%4s' % ('---',)]

    @staticmethod
    def decode(FILT_P):

        FIELD_TAP = (FILT_P & SEG.FILT_P_TAP) >> SEG.FILT_P_TAP_OFFSET

        return ['%4s' % (ltoa(FIELD_TAP)[-2:])]

################################################################################
#
class FPGA_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('B1', 'N1', 'N0'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(FPGA_DIAG):

        FIELD_B1 = (FPGA_DIAG & CPLD.FPGA_DIAG_B1) >> CPLD.FPGA_DIAG_B1_OFFSET
        FIELD_N1 = (FPGA_DIAG & CPLD.FPGA_DIAG_N1) >> CPLD.FPGA_DIAG_N1_OFFSET
        FIELD_N0 = (FPGA_DIAG & CPLD.FPGA_DIAG_N0) >> CPLD.FPGA_DIAG_N0_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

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

        FIELD_PRND_UTP_OFF = (GLBLMODE & SEG.GLBLMODE_PRND_UTP_OFF) >> SEG.GLBLMODE_PRND_UTP_OFF_OFFSET
        FIELD_PRND_DEYE_OFF = (GLBLMODE & SEG.GLBLMODE_PRND_DEYE_OFF) >> SEG.GLBLMODE_PRND_DEYE_OFF_OFFSET
        FIELD_DEC_PWR = (GLBLMODE & SEG.GLBLMODE_DEC_PWR) >> SEG.GLBLMODE_DEC_PWR_OFFSET
        FIELD_ADCLS_PWD = (GLBLMODE & SEG.GLBLMODE_ADCLS_PWD) >> SEG.GLBLMODE_ADCLS_PWD_OFFSET
        FIELD_ADC400 = (GLBLMODE & SEG.GLBLMODE_ADC400) >> SEG.GLBLMODE_ADC400_OFFSET
        FIELD_DEC = (GLBLMODE & SEG.GLBLMODE_DEC) >> SEG.GLBLMODE_DEC_OFFSET
        FIELD_CPLX = (GLBLMODE & SEG.GLBLMODE_CPLX) >> SEG.GLBLMODE_CPLX_OFFSET

        return ['%13s%14s%8s%10s%7s%4s%5s' % (ltoa(FIELD_PRND_UTP_OFF)[-1:],ltoa(FIELD_PRND_DEYE_OFF)[-1:],ltoa(FIELD_DEC_PWR)[-1:],ltoa(FIELD_ADCLS_PWD)[-1:],ltoa(FIELD_ADC400)[-1:],ltoa(FIELD_DEC)[-1:],ltoa(FIELD_CPLX)[-1:])]

################################################################################
#
class HBDIG_P2:

    @staticmethod
    def description():
        return ['%4s' % ('HBP',),'%4s' % ('---',)]

    @staticmethod
    def decode(HBDIG_P2):

        FIELD_HBP = (HBDIG_P2 & SEG.HBDIG_P2_HBP) >> SEG.HBDIG_P2_HBP_OFFSET

        return ['%4s' % (ltoa(FIELD_HBP)[-1:])]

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
class LOOP_CNT:

    @staticmethod
    def description():
        return ['%5s' % ('CNT',),'%5s' % ('----',)]

    @staticmethod
    def decode(LOOP_CNT):

        FIELD_CNT = (LOOP_CNT & SEG.LOOP_CNT_CNT) >> SEG.LOOP_CNT_CNT_OFFSET

        return ['%5s' % (ltoa(FIELD_CNT)[-4:])]

################################################################################
#
class MEMDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MEMDAT):

        FIELD_DAT = (MEMDAT & SEG.MEMDAT_DAT) >> SEG.MEMDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class MEMDAT_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(MEMDAT_P):

        FIELD_ADR = (MEMDAT_P & SEG.MEMDAT_P_ADR) >> SEG.MEMDAT_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class MEM_CSR:

    @staticmethod
    def description():
        return ['%7s%7s%8s%8s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s' % ('RSTCPU', 'RSTUTP', 'BIST_ER', 'CPU_ERR', 'CCEMP_N', 'CCUND', 'CCOVF', 'CREMP_N', 'CRUND', 'CROVF', 'CFEMP_N', 'CFUND', 'CFOVF', 'WFEMP_N', 'WFUND', 'WFOVF', 'RFEMP_N', 'RFUND', 'RFOVF', 'AFEMP_N', 'AFUND', 'AFOVF'),'%7s%7s%8s%8s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s' % ('------', '------', '-------', '-------', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----', '-------', '-----', '-----')]

    @staticmethod
    def decode(MEM_CSR):

        FIELD_RSTCPU = (MEM_CSR & SEG.MEM_CSR_RSTCPU) >> SEG.MEM_CSR_RSTCPU_OFFSET
        FIELD_RSTUTP = (MEM_CSR & SEG.MEM_CSR_RSTUTP) >> SEG.MEM_CSR_RSTUTP_OFFSET
        FIELD_BIST_ER = (MEM_CSR & SEG.MEM_CSR_BIST_ER) >> SEG.MEM_CSR_BIST_ER_OFFSET
        FIELD_CPU_ERR = (MEM_CSR & SEG.MEM_CSR_CPU_ERR) >> SEG.MEM_CSR_CPU_ERR_OFFSET
        FIELD_CCEMP_N = (MEM_CSR & SEG.MEM_CSR_CCEMP_N) >> SEG.MEM_CSR_CCEMP_N_OFFSET
        FIELD_CCUND = (MEM_CSR & SEG.MEM_CSR_CCUND) >> SEG.MEM_CSR_CCUND_OFFSET
        FIELD_CCOVF = (MEM_CSR & SEG.MEM_CSR_CCOVF) >> SEG.MEM_CSR_CCOVF_OFFSET
        FIELD_CREMP_N = (MEM_CSR & SEG.MEM_CSR_CREMP_N) >> SEG.MEM_CSR_CREMP_N_OFFSET
        FIELD_CRUND = (MEM_CSR & SEG.MEM_CSR_CRUND) >> SEG.MEM_CSR_CRUND_OFFSET
        FIELD_CROVF = (MEM_CSR & SEG.MEM_CSR_CROVF) >> SEG.MEM_CSR_CROVF_OFFSET
        FIELD_CFEMP_N = (MEM_CSR & SEG.MEM_CSR_CFEMP_N) >> SEG.MEM_CSR_CFEMP_N_OFFSET
        FIELD_CFUND = (MEM_CSR & SEG.MEM_CSR_CFUND) >> SEG.MEM_CSR_CFUND_OFFSET
        FIELD_CFOVF = (MEM_CSR & SEG.MEM_CSR_CFOVF) >> SEG.MEM_CSR_CFOVF_OFFSET
        FIELD_WFEMP_N = (MEM_CSR & SEG.MEM_CSR_WFEMP_N) >> SEG.MEM_CSR_WFEMP_N_OFFSET
        FIELD_WFUND = (MEM_CSR & SEG.MEM_CSR_WFUND) >> SEG.MEM_CSR_WFUND_OFFSET
        FIELD_WFOVF = (MEM_CSR & SEG.MEM_CSR_WFOVF) >> SEG.MEM_CSR_WFOVF_OFFSET
        FIELD_RFEMP_N = (MEM_CSR & SEG.MEM_CSR_RFEMP_N) >> SEG.MEM_CSR_RFEMP_N_OFFSET
        FIELD_RFUND = (MEM_CSR & SEG.MEM_CSR_RFUND) >> SEG.MEM_CSR_RFUND_OFFSET
        FIELD_RFOVF = (MEM_CSR & SEG.MEM_CSR_RFOVF) >> SEG.MEM_CSR_RFOVF_OFFSET
        FIELD_AFEMP_N = (MEM_CSR & SEG.MEM_CSR_AFEMP_N) >> SEG.MEM_CSR_AFEMP_N_OFFSET
        FIELD_AFUND = (MEM_CSR & SEG.MEM_CSR_AFUND) >> SEG.MEM_CSR_AFUND_OFFSET
        FIELD_AFOVF = (MEM_CSR & SEG.MEM_CSR_AFOVF) >> SEG.MEM_CSR_AFOVF_OFFSET

        return ['%7s%7s%8s%8s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s%8s%6s%6s' % (ltoa(FIELD_RSTCPU)[-1:],ltoa(FIELD_RSTUTP)[-1:],ltoa(FIELD_BIST_ER)[-1:],ltoa(FIELD_CPU_ERR)[-1:],ltoa(FIELD_CCEMP_N)[-1:],ltoa(FIELD_CCUND)[-1:],ltoa(FIELD_CCOVF)[-1:],ltoa(FIELD_CREMP_N)[-1:],ltoa(FIELD_CRUND)[-1:],ltoa(FIELD_CROVF)[-1:],ltoa(FIELD_CFEMP_N)[-1:],ltoa(FIELD_CFUND)[-1:],ltoa(FIELD_CFOVF)[-1:],ltoa(FIELD_WFEMP_N)[-1:],ltoa(FIELD_WFUND)[-1:],ltoa(FIELD_WFOVF)[-1:],ltoa(FIELD_RFEMP_N)[-1:],ltoa(FIELD_RFUND)[-1:],ltoa(FIELD_RFOVF)[-1:],ltoa(FIELD_AFEMP_N)[-1:],ltoa(FIELD_AFUND)[-1:],ltoa(FIELD_AFOVF)[-1:])]

################################################################################
#
class MEM_DBG:

    @staticmethod
    def description():
        return ['%7s%7s' % ('ARB_SM', 'UTP_SM'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(MEM_DBG):

        FIELD_ARB_SM = (MEM_DBG & SEG.MEM_DBG_ARB_SM) >> SEG.MEM_DBG_ARB_SM_OFFSET
        FIELD_UTP_SM = (MEM_DBG & SEG.MEM_DBG_UTP_SM) >> SEG.MEM_DBG_UTP_SM_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_ARB_SM)[-1:],ltoa(FIELD_UTP_SM)[-1:])]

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
class NUM_AVG:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(NUM_AVG):

        FIELD_DAT = (NUM_AVG & SEG.NUM_AVG_DAT) >> SEG.NUM_AVG_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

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
class PWRDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PWRDAT):

        FIELD_DAT = (PWRDAT & SEG.PWRDAT_DAT) >> SEG.PWRDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class PWRDAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PWRDAT_P):

        FIELD_ADR = (PWRDAT_P & SEG.PWRDAT_P_ADR) >> SEG.PWRDAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class PWRHLD:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PWRHLD):

        FIELD_VAL = (PWRHLD & SEG.PWRHLD_VAL) >> SEG.PWRHLD_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PWRWIN:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PWRWIN):

        FIELD_VAL = (PWRWIN & SEG.PWRWIN_VAL) >> SEG.PWRWIN_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class REL_CHN:

    @staticmethod
    def description():
        return ['%14s%14s%18s%16s%15s%13s%21s%21s%8s%21s%21s%8s%16s%15s%12s%12s%9s%9s%14s%9s%9s' % ('NU_ADC_400_TP', 'NU_ADC_400_SE', 'NU_ADC_400_DC_CPL', 'FLTR_BP_300_OUT', 'FLTR_BP_300_IN', 'FLTR_BYP_OUT', 'NU_ADC_400_XFRM_OUTN', 'NU_ADC_400_XFRM_OUTP', 'ADC_400', 'NU_ADC_250_XFRM_OUTN', 'NU_ADC_250_XFRM_OUTP', 'ADC_250', 'FLTR_BP_120_OUT', 'FLTR_BP_120_IN', 'FLTR_BYP_IN', 'COAX_CD_COM', 'COAX_IFD', 'COAX_IFC', 'COAX_IFAB_COM', 'COAX_IFB', 'COAX_IFA'),'%14s%14s%18s%16s%15s%13s%21s%21s%8s%21s%21s%8s%16s%15s%12s%12s%9s%9s%14s%9s%9s' % ('-------------', '-------------', '-----------------', '---------------', '--------------', '------------', '--------------------', '--------------------', '-------', '--------------------', '--------------------', '-------', '---------------', '--------------', '-----------', '-----------', '--------', '--------', '-------------', '--------', '--------')]

    @staticmethod
    def decode(REL_CHN):

        FIELD_NU_ADC_400_TP = (REL_CHN & SEG.REL_CHN_NU_ADC_400_TP) >> SEG.REL_CHN_NU_ADC_400_TP_OFFSET
        FIELD_NU_ADC_400_SE = (REL_CHN & SEG.REL_CHN_NU_ADC_400_SE) >> SEG.REL_CHN_NU_ADC_400_SE_OFFSET
        FIELD_NU_ADC_400_DC_CPL = (REL_CHN & SEG.REL_CHN_NU_ADC_400_DC_CPL) >> SEG.REL_CHN_NU_ADC_400_DC_CPL_OFFSET
        FIELD_FLTR_BP_300_OUT = (REL_CHN & SEG.REL_CHN_FLTR_BP_300_OUT) >> SEG.REL_CHN_FLTR_BP_300_OUT_OFFSET
        FIELD_FLTR_BP_300_IN = (REL_CHN & SEG.REL_CHN_FLTR_BP_300_IN) >> SEG.REL_CHN_FLTR_BP_300_IN_OFFSET
        FIELD_FLTR_BYP_OUT = (REL_CHN & SEG.REL_CHN_FLTR_BYP_OUT) >> SEG.REL_CHN_FLTR_BYP_OUT_OFFSET
        FIELD_NU_ADC_400_XFRM_OUTN = (REL_CHN & SEG.REL_CHN_NU_ADC_400_XFRM_OUTN) >> SEG.REL_CHN_NU_ADC_400_XFRM_OUTN_OFFSET
        FIELD_NU_ADC_400_XFRM_OUTP = (REL_CHN & SEG.REL_CHN_NU_ADC_400_XFRM_OUTP) >> SEG.REL_CHN_NU_ADC_400_XFRM_OUTP_OFFSET
        FIELD_ADC_400 = (REL_CHN & SEG.REL_CHN_ADC_400) >> SEG.REL_CHN_ADC_400_OFFSET
        FIELD_NU_ADC_250_XFRM_OUTN = (REL_CHN & SEG.REL_CHN_NU_ADC_250_XFRM_OUTN) >> SEG.REL_CHN_NU_ADC_250_XFRM_OUTN_OFFSET
        FIELD_NU_ADC_250_XFRM_OUTP = (REL_CHN & SEG.REL_CHN_NU_ADC_250_XFRM_OUTP) >> SEG.REL_CHN_NU_ADC_250_XFRM_OUTP_OFFSET
        FIELD_ADC_250 = (REL_CHN & SEG.REL_CHN_ADC_250) >> SEG.REL_CHN_ADC_250_OFFSET
        FIELD_FLTR_BP_120_OUT = (REL_CHN & SEG.REL_CHN_FLTR_BP_120_OUT) >> SEG.REL_CHN_FLTR_BP_120_OUT_OFFSET
        FIELD_FLTR_BP_120_IN = (REL_CHN & SEG.REL_CHN_FLTR_BP_120_IN) >> SEG.REL_CHN_FLTR_BP_120_IN_OFFSET
        FIELD_FLTR_BYP_IN = (REL_CHN & SEG.REL_CHN_FLTR_BYP_IN) >> SEG.REL_CHN_FLTR_BYP_IN_OFFSET
        FIELD_COAX_CD_COM = (REL_CHN & SEG.REL_CHN_COAX_CD_COM) >> SEG.REL_CHN_COAX_CD_COM_OFFSET
        FIELD_COAX_IFD = (REL_CHN & SEG.REL_CHN_COAX_IFD) >> SEG.REL_CHN_COAX_IFD_OFFSET
        FIELD_COAX_IFC = (REL_CHN & SEG.REL_CHN_COAX_IFC) >> SEG.REL_CHN_COAX_IFC_OFFSET
        FIELD_COAX_IFAB_COM = (REL_CHN & SEG.REL_CHN_COAX_IFAB_COM) >> SEG.REL_CHN_COAX_IFAB_COM_OFFSET
        FIELD_COAX_IFB = (REL_CHN & SEG.REL_CHN_COAX_IFB) >> SEG.REL_CHN_COAX_IFB_OFFSET
        FIELD_COAX_IFA = (REL_CHN & SEG.REL_CHN_COAX_IFA) >> SEG.REL_CHN_COAX_IFA_OFFSET

        return ['%14s%14s%18s%16s%15s%13s%21s%21s%8s%21s%21s%8s%16s%15s%12s%12s%9s%9s%14s%9s%9s' % (ltoa(FIELD_NU_ADC_400_TP)[-1:],ltoa(FIELD_NU_ADC_400_SE)[-1:],ltoa(FIELD_NU_ADC_400_DC_CPL)[-1:],ltoa(FIELD_FLTR_BP_300_OUT)[-1:],ltoa(FIELD_FLTR_BP_300_IN)[-1:],ltoa(FIELD_FLTR_BYP_OUT)[-1:],ltoa(FIELD_NU_ADC_400_XFRM_OUTN)[-1:],ltoa(FIELD_NU_ADC_400_XFRM_OUTP)[-1:],ltoa(FIELD_ADC_400)[-1:],ltoa(FIELD_NU_ADC_250_XFRM_OUTN)[-1:],ltoa(FIELD_NU_ADC_250_XFRM_OUTP)[-1:],ltoa(FIELD_ADC_250)[-1:],ltoa(FIELD_FLTR_BP_120_OUT)[-1:],ltoa(FIELD_FLTR_BP_120_IN)[-1:],ltoa(FIELD_FLTR_BYP_IN)[-1:],ltoa(FIELD_COAX_CD_COM)[-1:],ltoa(FIELD_COAX_IFD)[-1:],ltoa(FIELD_COAX_IFC)[-1:],ltoa(FIELD_COAX_IFAB_COM)[-1:],ltoa(FIELD_COAX_IFB)[-1:],ltoa(FIELD_COAX_IFA)[-1:])]

################################################################################
#
class REL_CSR:

    @staticmethod
    def description():
        return ['%8s%8s' % ('BSY_CHN', 'BSY_GBL'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(REL_CSR):

        FIELD_BSY_CHN = (REL_CSR & SEG.REL_CSR_BSY_CHN) >> SEG.REL_CSR_BSY_CHN_OFFSET
        FIELD_BSY_GBL = (REL_CSR & SEG.REL_CSR_BSY_GBL) >> SEG.REL_CSR_BSY_GBL_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_BSY_CHN)[-1:],ltoa(FIELD_BSY_GBL)[-1:])]

################################################################################
#
class REL_DLY:

    @staticmethod
    def description():
        return ['%8s' % ('REL_DEL',),'%8s' % ('-------',)]

    @staticmethod
    def decode(REL_DLY):

        FIELD_REL_DEL = (REL_DLY & SEG.REL_DLY_REL_DEL) >> SEG.REL_DLY_REL_DEL_OFFSET

        return ['%8s' % (ltoa(FIELD_REL_DEL)[-3:])]

################################################################################
#
class REL_GBL:

    @staticmethod
    def description():
        return ['%13s%10s%10s' % ('COAX_CAL_COM', 'COAX_CALB', 'COAX_CALA'),'%13s%10s%10s' % ('------------', '---------', '---------')]

    @staticmethod
    def decode(REL_GBL):

        FIELD_COAX_CAL_COM = (REL_GBL & SEG.REL_GBL_COAX_CAL_COM) >> SEG.REL_GBL_COAX_CAL_COM_OFFSET
        FIELD_COAX_CALB = (REL_GBL & SEG.REL_GBL_COAX_CALB) >> SEG.REL_GBL_COAX_CALB_OFFSET
        FIELD_COAX_CALA = (REL_GBL & SEG.REL_GBL_COAX_CALA) >> SEG.REL_GBL_COAX_CALA_OFFSET

        return ['%13s%10s%10s' % (ltoa(FIELD_COAX_CAL_COM)[-1:],ltoa(FIELD_COAX_CALB)[-1:],ltoa(FIELD_COAX_CALA)[-1:])]

################################################################################
#
class RSRC_MSK:

    @staticmethod
    def description():
        return ['' % (),'' % ()]

    @staticmethod
    def decode(RSRC_MSK):


        return ['' % ()]

################################################################################
#
class RSRC_MSK_P:

    @staticmethod
    def description():
        return ['%5s%14s' % ('MAXR', 'SBUS_LFSR_ERR'),'%5s%14s' % ('----', '-------------')]

    @staticmethod
    def decode(RSRC_MSK_P):

        FIELD_MAXR = (RSRC_MSK_P & CPLD.RSRC_MSK_P_MAXR) >> CPLD.RSRC_MSK_P_MAXR_OFFSET
        FIELD_SBUS_LFSR_ERR = (RSRC_MSK_P & CPLD.RSRC_MSK_P_SBUS_LFSR_ERR) >> CPLD.RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET

        return ['%5s%14s' % (ltoa(FIELD_MAXR)[-1:],ltoa(FIELD_SBUS_LFSR_ERR)[-1:])]

################################################################################
#
class RSSI:

    @staticmethod
    def description():
        return ['%7s%5s%5s' % ('POSEDG', 'WIN2', 'WIN1'),'%7s%5s%5s' % ('------', '----', '----')]

    @staticmethod
    def decode(RSSI):

        FIELD_POSEDG = (RSSI & SEG.RSSI_POSEDG) >> SEG.RSSI_POSEDG_OFFSET
        FIELD_WIN2 = (RSSI & SEG.RSSI_WIN2) >> SEG.RSSI_WIN2_OFFSET
        FIELD_WIN1 = (RSSI & SEG.RSSI_WIN1) >> SEG.RSSI_WIN1_OFFSET

        return ['%7s%5s%5s' % (ltoa(FIELD_POSEDG)[-1:],ltoa(FIELD_WIN2)[-3:],ltoa(FIELD_WIN1)[-3:])]

################################################################################
#
class RST:

    @staticmethod
    def description():
        return ['%12s%4s' % ('DSP_CLK_ENA', 'MEM'),'%12s%4s' % ('-----------', '---')]

    @staticmethod
    def decode(RST):

        FIELD_DSP_CLK_ENA = (RST & SEG.RST_DSP_CLK_ENA) >> SEG.RST_DSP_CLK_ENA_OFFSET
        FIELD_MEM = (RST & SEG.RST_MEM) >> SEG.RST_MEM_OFFSET

        return ['%12s%4s' % (ltoa(FIELD_DSP_CLK_ENA)[-1:],ltoa(FIELD_MEM)[-1:])]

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
class SBUS_LFSR:

    @staticmethod
    def description():
        return ['%5s' % ('SEED',),'%5s' % ('----',)]

    @staticmethod
    def decode(SBUS_LFSR):

        FIELD_SEED = (SBUS_LFSR & CPLD.SBUS_LFSR_SEED) >> CPLD.SBUS_LFSR_SEED_OFFSET

        return ['%5s' % (ltoa(FIELD_SEED)[-4:])]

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
class SLV:

    @staticmethod
    def description():
        return ['%8s%7s' % ('FPGASLV', 'CH1TRG'),'%8s%7s' % ('-------', '------')]

    @staticmethod
    def decode(SLV):

        FIELD_FPGASLV = (SLV & SEG.SLV_FPGASLV) >> SEG.SLV_FPGASLV_OFFSET
        FIELD_CH1TRG = (SLV & SEG.SLV_CH1TRG) >> SEG.SLV_CH1TRG_OFFSET

        return ['%8s%7s' % (ltoa(FIELD_FPGASLV)[-1:],ltoa(FIELD_CH1TRG)[-1:])]

################################################################################
#
class SMP_ADR:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SMP_ADR):

        FIELD_ADR = (SMP_ADR & SEG.SMP_ADR_ADR) >> SEG.SMP_ADR_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class SMP_LEN:

    @staticmethod
    def description():
        return ['%8s' % ('LEN',),'%8s' % ('-------',)]

    @staticmethod
    def decode(SMP_LEN):

        FIELD_LEN = (SMP_LEN & SEG.SMP_LEN_LEN) >> SEG.SMP_LEN_LEN_OFFSET

        return ['%8s' % (ltoa(FIELD_LEN)[-7:])]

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
class START_SEL:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('CH3', 'CH2', 'CH1', 'CH0'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(START_SEL):

        FIELD_CH3 = (START_SEL & CPLD.START_SEL_CH3) >> CPLD.START_SEL_CH3_OFFSET
        FIELD_CH2 = (START_SEL & CPLD.START_SEL_CH2) >> CPLD.START_SEL_CH2_OFFSET
        FIELD_CH1 = (START_SEL & CPLD.START_SEL_CH1) >> CPLD.START_SEL_CH1_OFFSET
        FIELD_CH0 = (START_SEL & CPLD.START_SEL_CH0) >> CPLD.START_SEL_CH0_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:],ltoa(FIELD_CH0)[-1:])]

################################################################################
#
class STAT:

    @staticmethod
    def description():
        return ['%12s%12s%5s%5s%7s%8s%8s%9s%11s%11s%6s%6s%9s%9s%9s%10s%9s%9s' % ('LOCK_LS_ERR', 'LOCK_HS_ERR', 'OVR1', 'OVR0', 'MEM_OU', 'BIST_ER', 'CPU_ERR', 'LOCK_ERR', 'CPUEMPTY_N', 'UTPEMPTY_N', 'STRT1', 'STRT0', 'DSP1_CUR', 'DSP0_CUR', 'DDR_BUSY', 'BIST_BUSY', 'REL_BUSY', 'DDS_BUSY'),'%12s%12s%5s%5s%7s%8s%8s%9s%11s%11s%6s%6s%9s%9s%9s%10s%9s%9s' % ('-----------', '-----------', '----', '----', '------', '-------', '-------', '--------', '----------', '----------', '-----', '-----', '--------', '--------', '--------', '---------', '--------', '--------')]

    @staticmethod
    def decode(STAT):

        FIELD_LOCK_LS_ERR = (STAT & SEG.STAT_LOCK_LS_ERR) >> SEG.STAT_LOCK_LS_ERR_OFFSET
        FIELD_LOCK_HS_ERR = (STAT & SEG.STAT_LOCK_HS_ERR) >> SEG.STAT_LOCK_HS_ERR_OFFSET
        FIELD_OVR1 = (STAT & SEG.STAT_OVR1) >> SEG.STAT_OVR1_OFFSET
        FIELD_OVR0 = (STAT & SEG.STAT_OVR0) >> SEG.STAT_OVR0_OFFSET
        FIELD_MEM_OU = (STAT & SEG.STAT_MEM_OU) >> SEG.STAT_MEM_OU_OFFSET
        FIELD_BIST_ER = (STAT & SEG.STAT_BIST_ER) >> SEG.STAT_BIST_ER_OFFSET
        FIELD_CPU_ERR = (STAT & SEG.STAT_CPU_ERR) >> SEG.STAT_CPU_ERR_OFFSET
        FIELD_LOCK_ERR = (STAT & SEG.STAT_LOCK_ERR) >> SEG.STAT_LOCK_ERR_OFFSET
        FIELD_CPUEMPTY_N = (STAT & SEG.STAT_CPUEMPTY_N) >> SEG.STAT_CPUEMPTY_N_OFFSET
        FIELD_UTPEMPTY_N = (STAT & SEG.STAT_UTPEMPTY_N) >> SEG.STAT_UTPEMPTY_N_OFFSET
        FIELD_STRT1 = (STAT & SEG.STAT_STRT1) >> SEG.STAT_STRT1_OFFSET
        FIELD_STRT0 = (STAT & SEG.STAT_STRT0) >> SEG.STAT_STRT0_OFFSET
        FIELD_DSP1_CUR = (STAT & SEG.STAT_DSP1_CUR) >> SEG.STAT_DSP1_CUR_OFFSET
        FIELD_DSP0_CUR = (STAT & SEG.STAT_DSP0_CUR) >> SEG.STAT_DSP0_CUR_OFFSET
        FIELD_DDR_BUSY = (STAT & SEG.STAT_DDR_BUSY) >> SEG.STAT_DDR_BUSY_OFFSET
        FIELD_BIST_BUSY = (STAT & SEG.STAT_BIST_BUSY) >> SEG.STAT_BIST_BUSY_OFFSET
        FIELD_REL_BUSY = (STAT & SEG.STAT_REL_BUSY) >> SEG.STAT_REL_BUSY_OFFSET
        FIELD_DDS_BUSY = (STAT & SEG.STAT_DDS_BUSY) >> SEG.STAT_DDS_BUSY_OFFSET

        return ['%12s%12s%5s%5s%7s%8s%8s%9s%11s%11s%6s%6s%9s%9s%9s%10s%9s%9s' % (ltoa(FIELD_LOCK_LS_ERR)[-1:],ltoa(FIELD_LOCK_HS_ERR)[-1:],ltoa(FIELD_OVR1)[-1:],ltoa(FIELD_OVR0)[-1:],ltoa(FIELD_MEM_OU)[-1:],ltoa(FIELD_BIST_ER)[-1:],ltoa(FIELD_CPU_ERR)[-1:],ltoa(FIELD_LOCK_ERR)[-1:],ltoa(FIELD_CPUEMPTY_N)[-1:],ltoa(FIELD_UTPEMPTY_N)[-1:],ltoa(FIELD_STRT1)[-1:],ltoa(FIELD_STRT0)[-1:],ltoa(FIELD_DSP1_CUR)[-1:],ltoa(FIELD_DSP0_CUR)[-1:],ltoa(FIELD_DDR_BUSY)[-1:],ltoa(FIELD_BIST_BUSY)[-1:],ltoa(FIELD_REL_BUSY)[-1:],ltoa(FIELD_DDS_BUSY)[-1:])]

################################################################################
#
class STATUS:

    @staticmethod
    def description():
        return ['%7s%7s' % ('CAGEID', 'SLOTID'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(STATUS):

        FIELD_CAGEID = (STATUS & CPLD.STATUS_CAGEID) >> CPLD.STATUS_CAGEID_OFFSET
        FIELD_SLOTID = (STATUS & CPLD.STATUS_SLOTID) >> CPLD.STATUS_SLOTID_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_CAGEID)[-1:],ltoa(FIELD_SLOTID)[-2:])]

################################################################################
#
class STOP_SEL:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('CH3', 'CH2', 'CH1', 'CH0'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(STOP_SEL):

        FIELD_CH3 = (STOP_SEL & CPLD.STOP_SEL_CH3) >> CPLD.STOP_SEL_CH3_OFFSET
        FIELD_CH2 = (STOP_SEL & CPLD.STOP_SEL_CH2) >> CPLD.STOP_SEL_CH2_OFFSET
        FIELD_CH1 = (STOP_SEL & CPLD.STOP_SEL_CH1) >> CPLD.STOP_SEL_CH1_OFFSET
        FIELD_CH0 = (STOP_SEL & CPLD.STOP_SEL_CH0) >> CPLD.STOP_SEL_CH0_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:],ltoa(FIELD_CH0)[-1:])]

################################################################################
#
class SW_DEL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(SW_DEL):

        FIELD_VAL = (SW_DEL & SEG.SW_DEL_VAL) >> SEG.SW_DEL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SYNC:

    @staticmethod
    def description():
        return ['%5s%6s%4s' % ('STOP', 'START', 'ARM'),'%5s%6s%4s' % ('----', '-----', '---')]

    @staticmethod
    def decode(SYNC):

        FIELD_STOP = (SYNC & SEG.SYNC_STOP) >> SEG.SYNC_STOP_OFFSET
        FIELD_START = (SYNC & SEG.SYNC_START) >> SEG.SYNC_START_OFFSET
        FIELD_ARM = (SYNC & SEG.SYNC_ARM) >> SEG.SYNC_ARM_OFFSET

        return ['%5s%6s%4s' % (ltoa(FIELD_STOP)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class SYN_EXT_RCV:

    @staticmethod
    def description():
        return ['%4s' % ('SEL',),'%4s' % ('---',)]

    @staticmethod
    def decode(SYN_EXT_RCV):

        FIELD_SEL = (SYN_EXT_RCV & CPLD.SYN_EXT_RCV_SEL) >> CPLD.SYN_EXT_RCV_SEL_OFFSET

        return ['%4s' % (ltoa(FIELD_SEL)[-2:])]

################################################################################
#
class SYN_INT_RCV:

    @staticmethod
    def description():
        return ['%4s' % ('SEL',),'%4s' % ('---',)]

    @staticmethod
    def decode(SYN_INT_RCV):

        FIELD_SEL = (SYN_INT_RCV & CPLD.SYN_INT_RCV_SEL) >> CPLD.SYN_INT_RCV_SEL_OFFSET

        return ['%4s' % (ltoa(FIELD_SEL)[-2:])]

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

        FIELD_VAL = (THRESHOLD1 & SEG.THRESHOLD1_VAL) >> SEG.THRESHOLD1_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class THRESHOLD2:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(THRESHOLD2):

        FIELD_VAL = (THRESHOLD2 & SEG.THRESHOLD2_VAL) >> SEG.THRESHOLD2_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class TRG_ANEG:

    @staticmethod
    def description():
        return ['%5s' % ('ACT',),'%5s' % ('----',)]

    @staticmethod
    def decode(TRG_ANEG):

        FIELD_ACT = (TRG_ANEG & SEG.TRG_ANEG_ACT) >> SEG.TRG_ANEG_ACT_OFFSET

        return ['%5s' % (ltoa(FIELD_ACT)[-4:])]

################################################################################
#
class TRG_APOS:

    @staticmethod
    def description():
        return ['%7s' % ('ACT',),'%7s' % ('------',)]

    @staticmethod
    def decode(TRG_APOS):

        FIELD_ACT = (TRG_APOS & SEG.TRG_APOS_ACT) >> SEG.TRG_APOS_ACT_OFFSET

        return ['%7s' % (ltoa(FIELD_ACT)[-6:])]

################################################################################
#
class TRG_DEL:

    @staticmethod
    def description():
        return ['%4s%6s' % ('NEG', 'POS'),'%4s%6s' % ('---', '-----')]

    @staticmethod
    def decode(TRG_DEL):

        FIELD_NEG = (TRG_DEL & SEG.TRG_DEL_NEG) >> SEG.TRG_DEL_NEG_OFFSET
        FIELD_POS = (TRG_DEL & SEG.TRG_DEL_POS) >> SEG.TRG_DEL_POS_OFFSET

        return ['%4s%6s' % (ltoa(FIELD_NEG)[-3:],ltoa(FIELD_POS)[-5:])]

################################################################################
#
class TRG_NEG:

    @staticmethod
    def description():
        return ['%5s' % ('NEG',),'%5s' % ('----',)]

    @staticmethod
    def decode(TRG_NEG):

        FIELD_NEG = (TRG_NEG & SEG.TRG_NEG_NEG) >> SEG.TRG_NEG_NEG_OFFSET

        return ['%5s' % (ltoa(FIELD_NEG)[-4:])]

################################################################################
#
class TRG_POS:

    @staticmethod
    def description():
        return ['%6s' % ('POS',),'%6s' % ('-----',)]

    @staticmethod
    def decode(TRG_POS):

        FIELD_POS = (TRG_POS & SEG.TRG_POS_POS) >> SEG.TRG_POS_POS_OFFSET

        return ['%6s' % (ltoa(FIELD_POS)[-5:])]

################################################################################
#
class TUNE_H:

    @staticmethod
    def description():
        return ['%5s' % ('DATH',),'%5s' % ('----',)]

    @staticmethod
    def decode(TUNE_H):

        FIELD_DATH = (TUNE_H & SEG.TUNE_H_DATH) >> SEG.TUNE_H_DATH_OFFSET

        return ['%5s' % (ltoa(FIELD_DATH)[-4:])]

################################################################################
#
class TUNE_L:

    @staticmethod
    def description():
        return ['%9s' % ('DATL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(TUNE_L):

        FIELD_DATL = (TUNE_L & SEG.TUNE_L_DATL) >> SEG.TUNE_L_DATL_OFFSET

        return ['%9s' % (ltoa(FIELD_DATL)[-8:])]

################################################################################
#
class UTP_TRIG:

    @staticmethod
    def description():
        return ['%4s%8s' % ('ENA', 'CNT'),'%4s%8s' % ('---', '-------')]

    @staticmethod
    def decode(UTP_TRIG):

        FIELD_ENA = (UTP_TRIG & SEG.UTP_TRIG_ENA) >> SEG.UTP_TRIG_ENA_OFFSET
        FIELD_CNT = (UTP_TRIG & SEG.UTP_TRIG_CNT) >> SEG.UTP_TRIG_CNT_OFFSET

        return ['%4s%8s' % (ltoa(FIELD_ENA)[-1:],ltoa(FIELD_CNT)[-7:])]

#################################################################################
registry['decoders']['generic']['ADCHSCSR']           = ADCHSCSR.description, ADCHSCSR.decode
registry['decoders']['generic']['ADCSPI_CSR']         = ADCSPI_CSR.description, ADCSPI_CSR.decode
registry['decoders']['generic']['ADCSPI_RD']          = ADCSPI_RD.description, ADCSPI_RD.decode
registry['decoders']['generic']['ADCSPI_RD_DMA']      = ADCSPI_RD_DMA.description, ADCSPI_RD_DMA.decode
registry['decoders']['generic']['ADCSPI_WR']          = ADCSPI_WR.description, ADCSPI_WR.decode
registry['decoders']['generic']['ADCTAP']             = ADCTAP.description, ADCTAP.decode
registry['decoders']['generic']['ADC_MAX']            = ADC_MAX.description, ADC_MAX.decode
registry['decoders']['generic']['ARM_SEL']            = ARM_SEL.description, ARM_SEL.decode
registry['decoders']['generic']['CALBUS']             = CALBUS.description, CALBUS.decode
registry['decoders']['generic']['CKR_RST']            = CKR_RST.description, CKR_RST.decode
registry['decoders']['generic']['CPU']                = CPU.description, CPU.decode
registry['decoders']['generic']['CSA_CALTBL']         = CSA_CALTBL.description, CSA_CALTBL.decode
registry['decoders']['generic']['CSA_CALTBL_P']       = CSA_CALTBL_P.description, CSA_CALTBL_P.decode
registry['decoders']['generic']['CSA_CSR']            = CSA_CSR.description, CSA_CSR.decode
registry['decoders']['generic']['CSA_FIFORST_CAL']    = CSA_FIFORST_CAL.description, CSA_FIFORST_CAL.decode
registry['decoders']['generic']['CSA_HS0FIFORST_CAL'] = CSA_HS0FIFORST_CAL.description, CSA_HS0FIFORST_CAL.decode
registry['decoders']['generic']['CSA_HS1FIFORST_CAL'] = CSA_HS1FIFORST_CAL.description, CSA_HS1FIFORST_CAL.decode
registry['decoders']['generic']['CSA_LSFIFORST_CAL']  = CSA_LSFIFORST_CAL.description, CSA_LSFIFORST_CAL.decode
registry['decoders']['generic']['CSA_SYNCDDCRST_CAL'] = CSA_SYNCDDCRST_CAL.description, CSA_SYNCDDCRST_CAL.decode
registry['decoders']['generic']['CSA_SYNCTRIG_CAL']   = CSA_SYNCTRIG_CAL.description, CSA_SYNCTRIG_CAL.decode
registry['decoders']['generic']['DBG_CSA_IDLY_RB']    = DBG_CSA_IDLY_RB.description, DBG_CSA_IDLY_RB.decode
registry['decoders']['generic']['DBG_CSA_IOMUX']      = DBG_CSA_IOMUX.description, DBG_CSA_IOMUX.decode
registry['decoders']['generic']['DBG_CSA_IO_OVRD']    = DBG_CSA_IO_OVRD.description, DBG_CSA_IO_OVRD.decode
registry['decoders']['generic']['DBG_CSA_MEM']        = DBG_CSA_MEM.description, DBG_CSA_MEM.decode
registry['decoders']['generic']['DBG_CSA_MEM_P']      = DBG_CSA_MEM_P.description, DBG_CSA_MEM_P.decode
registry['decoders']['generic']['DBG_UTP_TDLY']       = DBG_UTP_TDLY.description, DBG_UTP_TDLY.decode
registry['decoders']['generic']['DCSYNC_CLK']         = DCSYNC_CLK.description, DCSYNC_CLK.decode
registry['decoders']['generic']['DDC_DEBUG']          = DDC_DEBUG.description, DDC_DEBUG.decode
registry['decoders']['generic']['DDR_BIST_CSR']       = DDR_BIST_CSR.description, DDR_BIST_CSR.decode
registry['decoders']['generic']['DDR_BIST_DPTH']      = DDR_BIST_DPTH.description, DDR_BIST_DPTH.decode
registry['decoders']['generic']['DDR_BIST_EADR']      = DDR_BIST_EADR.description, DDR_BIST_EADR.decode
registry['decoders']['generic']['DDR_BIST_EDAT']      = DDR_BIST_EDAT.description, DDR_BIST_EDAT.decode
registry['decoders']['generic']['DDSCSR']             = DDSCSR.description, DDSCSR.decode
registry['decoders']['generic']['DDSDAT0']            = DDSDAT0.description, DDSDAT0.decode
registry['decoders']['generic']['DDSDAT1']            = DDSDAT1.description, DDSDAT1.decode
registry['decoders']['generic']['DDSINST']            = DDSINST.description, DDSINST.decode
registry['decoders']['generic']['DDSSW']              = DDSSW.description, DDSSW.decode
registry['decoders']['generic']['DDS_DEL']            = DDS_DEL.description, DDS_DEL.decode
registry['decoders']['generic']['DSPDAT']             = DSPDAT.description, DSPDAT.decode
registry['decoders']['generic']['DSPDAT_CSR']         = DSPDAT_CSR.description, DSPDAT_CSR.decode
registry['decoders']['generic']['DSPDAT_ENA']         = DSPDAT_ENA.description, DSPDAT_ENA.decode
registry['decoders']['generic']['DSPDAT_LEN']         = DSPDAT_LEN.description, DSPDAT_LEN.decode
registry['decoders']['generic']['DSPDAT_P']           = DSPDAT_P.description, DSPDAT_P.decode
registry['decoders']['generic']['DSPDAT_RESEQ']       = DSPDAT_RESEQ.description, DSPDAT_RESEQ.decode
registry['decoders']['generic']['DSP_CSR']            = DSP_CSR.description, DSP_CSR.decode
registry['decoders']['generic']['DSP_DBG']            = DSP_DBG.description, DSP_DBG.decode
registry['decoders']['generic']['ELOGTRG']            = ELOGTRG.description, ELOGTRG.decode
registry['decoders']['generic']['ELTRG_HO']           = ELTRG_HO.description, ELTRG_HO.decode
registry['decoders']['generic']['EMSYNC_OP']          = EMSYNC_OP.description, EMSYNC_OP.decode
registry['decoders']['generic']['ERTC']               = ERTC.description, ERTC.decode
registry['decoders']['generic']['ERXLOG']             = ERXLOG.description, ERXLOG.decode
registry['decoders']['generic']['ERXLOGFTR']          = ERXLOGFTR.description, ERXLOGFTR.decode
registry['decoders']['generic']['ERXLOG_P']           = ERXLOG_P.description, ERXLOG_P.decode
registry['decoders']['generic']['ERXLTMSK']           = ERXLTMSK.description, ERXLTMSK.decode
registry['decoders']['generic']['ERXLTRG']            = ERXLTRG.description, ERXLTRG.decode
registry['decoders']['generic']['ERX_CSR']            = ERX_CSR.description, ERX_CSR.decode
registry['decoders']['generic']['ERX_ECTR']           = ERX_ECTR.description, ERX_ECTR.decode
registry['decoders']['generic']['ERX_EDAT']           = ERX_EDAT.description, ERX_EDAT.decode
registry['decoders']['generic']['ERX_SOC']            = ERX_SOC.description, ERX_SOC.decode
registry['decoders']['generic']['ETFRCERR']           = ETFRCERR.description, ETFRCERR.decode
registry['decoders']['generic']['ETFRCXOR']           = ETFRCXOR.description, ETFRCXOR.decode
registry['decoders']['generic']['ETPRBS']             = ETPRBS.description, ETPRBS.decode
registry['decoders']['generic']['ETST_CSR']           = ETST_CSR.description, ETST_CSR.decode
registry['decoders']['generic']['ETXLOG']             = ETXLOG.description, ETXLOG.decode
registry['decoders']['generic']['ETXLOGFTR']          = ETXLOGFTR.description, ETXLOGFTR.decode
registry['decoders']['generic']['ETXLOG_P']           = ETXLOG_P.description, ETXLOG_P.decode
registry['decoders']['generic']['ETXLTMSK']           = ETXLTMSK.description, ETXLTMSK.decode
registry['decoders']['generic']['ETXLTRG']            = ETXLTRG.description, ETXLTRG.decode
registry['decoders']['generic']['ETX_CSR']            = ETX_CSR.description, ETX_CSR.decode
registry['decoders']['generic']['EV1DBG']             = EV1DBG.description, EV1DBG.decode
registry['decoders']['generic']['EV1FRMCTR']          = EV1FRMCTR.description, EV1FRMCTR.decode
registry['decoders']['generic']['EV2DBG']             = EV2DBG.description, EV2DBG.decode
registry['decoders']['generic']['EV2FRMCTR']          = EV2FRMCTR.description, EV2FRMCTR.decode
registry['decoders']['generic']['EVDONE_DBG']         = EVDONE_DBG.description, EVDONE_DBG.decode
registry['decoders']['generic']['EVENT']              = EVENT.description, EVENT.decode
registry['decoders']['generic']['EVFRM_DBG']          = EVFRM_DBG.description, EVFRM_DBG.decode
registry['decoders']['generic']['FILT']               = FILT.description, FILT.decode
registry['decoders']['generic']['FILT_CSR']           = FILT_CSR.description, FILT_CSR.decode
registry['decoders']['generic']['FILT_P']             = FILT_P.description, FILT_P.decode
registry['decoders']['generic']['FPGA_DIAG']          = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']           = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['GLBLMODE']           = GLBLMODE.description, GLBLMODE.decode
registry['decoders']['generic']['HBDIG_P2']           = HBDIG_P2.description, HBDIG_P2.decode
registry['decoders']['generic']['IPP_LOG_CMP0']       = IPP_LOG_CMP0.description, IPP_LOG_CMP0.decode
registry['decoders']['generic']['IPP_LOG_CMP1']       = IPP_LOG_CMP1.description, IPP_LOG_CMP1.decode
registry['decoders']['generic']['IPP_LOG_CMP2']       = IPP_LOG_CMP2.description, IPP_LOG_CMP2.decode
registry['decoders']['generic']['IPP_LOG_CMP3']       = IPP_LOG_CMP3.description, IPP_LOG_CMP3.decode
registry['decoders']['generic']['IPP_LOG_CSR']        = IPP_LOG_CSR.description, IPP_LOG_CSR.decode
registry['decoders']['generic']['IPP_LOG_FILT']       = IPP_LOG_FILT.description, IPP_LOG_FILT.decode
registry['decoders']['generic']['IPP_LOG_MSK0']       = IPP_LOG_MSK0.description, IPP_LOG_MSK0.decode
registry['decoders']['generic']['IPP_LOG_MSK1']       = IPP_LOG_MSK1.description, IPP_LOG_MSK1.decode
registry['decoders']['generic']['IPP_LOG_MSK2']       = IPP_LOG_MSK2.description, IPP_LOG_MSK2.decode
registry['decoders']['generic']['IPP_LOG_MSK3']       = IPP_LOG_MSK3.description, IPP_LOG_MSK3.decode
registry['decoders']['generic']['IPP_LOG_PTR']        = IPP_LOG_PTR.description, IPP_LOG_PTR.decode
registry['decoders']['generic']['IPP_LOG_RDAT']       = IPP_LOG_RDAT.description, IPP_LOG_RDAT.decode
registry['decoders']['generic']['IPP_PKT_ERR']        = IPP_PKT_ERR.description, IPP_PKT_ERR.decode
registry['decoders']['generic']['ITR_CTL']            = ITR_CTL.description, ITR_CTL.decode
registry['decoders']['generic']['LOOP_CNT']           = LOOP_CNT.description, LOOP_CNT.decode
registry['decoders']['generic']['MEMDAT']             = MEMDAT.description, MEMDAT.decode
registry['decoders']['generic']['MEMDAT_P']           = MEMDAT_P.description, MEMDAT_P.decode
registry['decoders']['generic']['MEM_CSR']            = MEM_CSR.description, MEM_CSR.decode
registry['decoders']['generic']['MEM_DBG']            = MEM_DBG.description, MEM_DBG.decode
registry['decoders']['generic']['MIR_CPUL']           = MIR_CPUL.description, MIR_CPUL.decode
registry['decoders']['generic']['MIR_CPUU']           = MIR_CPUU.description, MIR_CPUU.decode
registry['decoders']['generic']['NUM_AVG']            = NUM_AVG.description, NUM_AVG.decode
registry['decoders']['generic']['OPA_LOG_CMP0']       = OPA_LOG_CMP0.description, OPA_LOG_CMP0.decode
registry['decoders']['generic']['OPA_LOG_CMP1']       = OPA_LOG_CMP1.description, OPA_LOG_CMP1.decode
registry['decoders']['generic']['OPA_LOG_CMP2']       = OPA_LOG_CMP2.description, OPA_LOG_CMP2.decode
registry['decoders']['generic']['OPA_LOG_CMP3']       = OPA_LOG_CMP3.description, OPA_LOG_CMP3.decode
registry['decoders']['generic']['OPA_LOG_CSR']        = OPA_LOG_CSR.description, OPA_LOG_CSR.decode
registry['decoders']['generic']['OPA_LOG_FILT']       = OPA_LOG_FILT.description, OPA_LOG_FILT.decode
registry['decoders']['generic']['OPA_LOG_MSK0']       = OPA_LOG_MSK0.description, OPA_LOG_MSK0.decode
registry['decoders']['generic']['OPA_LOG_MSK1']       = OPA_LOG_MSK1.description, OPA_LOG_MSK1.decode
registry['decoders']['generic']['OPA_LOG_MSK2']       = OPA_LOG_MSK2.description, OPA_LOG_MSK2.decode
registry['decoders']['generic']['OPA_LOG_MSK3']       = OPA_LOG_MSK3.description, OPA_LOG_MSK3.decode
registry['decoders']['generic']['OPA_LOG_PTR']        = OPA_LOG_PTR.description, OPA_LOG_PTR.decode
registry['decoders']['generic']['OPA_LOG_RDAT']       = OPA_LOG_RDAT.description, OPA_LOG_RDAT.decode
registry['decoders']['generic']['OPA_PKT_ERR']        = OPA_PKT_ERR.description, OPA_PKT_ERR.decode
registry['decoders']['generic']['PWRDAT']             = PWRDAT.description, PWRDAT.decode
registry['decoders']['generic']['PWRDAT_P']           = PWRDAT_P.description, PWRDAT_P.decode
registry['decoders']['generic']['PWRHLD']             = PWRHLD.description, PWRHLD.decode
registry['decoders']['generic']['PWRWIN']             = PWRWIN.description, PWRWIN.decode
registry['decoders']['generic']['REL_CHN']            = REL_CHN.description, REL_CHN.decode
registry['decoders']['generic']['REL_CSR']            = REL_CSR.description, REL_CSR.decode
registry['decoders']['generic']['REL_DLY']            = REL_DLY.description, REL_DLY.decode
registry['decoders']['generic']['REL_GBL']            = REL_GBL.description, REL_GBL.decode
registry['decoders']['generic']['RSRC_MSK']           = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']         = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['RSSI']               = RSSI.description, RSSI.decode
registry['decoders']['generic']['RST']                = RST.description, RST.decode
registry['decoders']['generic']['RTC']                = RTC.description, RTC.decode
registry['decoders']['generic']['SBUS_LFSR']          = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SEG0STATS_MAXIOCTR'] = SEG0STATS_MAXIOCTR.description, SEG0STATS_MAXIOCTR.decode
registry['decoders']['generic']['SEG0_CTL']           = SEG0_CTL.description, SEG0_CTL.decode
registry['decoders']['generic']['SEG0_STATL']         = SEG0_STATL.description, SEG0_STATL.decode
registry['decoders']['generic']['SEG0_STATU']         = SEG0_STATU.description, SEG0_STATU.decode
registry['decoders']['generic']['SEG_DIAG']           = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SLV']                = SLV.description, SLV.decode
registry['decoders']['generic']['SMP_ADR']            = SMP_ADR.description, SMP_ADR.decode
registry['decoders']['generic']['SMP_LEN']            = SMP_LEN.description, SMP_LEN.decode
registry['decoders']['generic']['SQR_BIST_CSR']       = SQR_BIST_CSR.description, SQR_BIST_CSR.decode
registry['decoders']['generic']['SQR_BIST_DPTH']      = SQR_BIST_DPTH.description, SQR_BIST_DPTH.decode
registry['decoders']['generic']['SQR_BIST_EADR']      = SQR_BIST_EADR.description, SQR_BIST_EADR.decode
registry['decoders']['generic']['SQR_BIST_EDAT']      = SQR_BIST_EDAT.description, SQR_BIST_EDAT.decode
registry['decoders']['generic']['SQR_CSR_ADR']        = SQR_CSR_ADR.description, SQR_CSR_ADR.decode
registry['decoders']['generic']['SQR_CSR_DAT']        = SQR_CSR_DAT.description, SQR_CSR_DAT.decode
registry['decoders']['generic']['SQR_ERR']            = SQR_ERR.description, SQR_ERR.decode
registry['decoders']['generic']['SQR_SG0_DPADR']      = SQR_SG0_DPADR.description, SQR_SG0_DPADR.decode
registry['decoders']['generic']['SQR_SG0_DPDAT']      = SQR_SG0_DPDAT.description, SQR_SG0_DPDAT.decode
registry['decoders']['generic']['START_SEL']          = START_SEL.description, START_SEL.decode
registry['decoders']['generic']['STAT']               = STAT.description, STAT.decode
registry['decoders']['generic']['STATUS']             = STATUS.description, STATUS.decode
registry['decoders']['generic']['STOP_SEL']           = STOP_SEL.description, STOP_SEL.decode
registry['decoders']['generic']['SW_DEL']             = SW_DEL.description, SW_DEL.decode
registry['decoders']['generic']['SYNC']               = SYNC.description, SYNC.decode
registry['decoders']['generic']['SYN_EXT_RCV']        = SYN_EXT_RCV.description, SYN_EXT_RCV.decode
registry['decoders']['generic']['SYN_INT_RCV']        = SYN_INT_RCV.description, SYN_INT_RCV.decode
registry['decoders']['generic']['TAGDELAY']           = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['THRESHOLD1']         = THRESHOLD1.description, THRESHOLD1.decode
registry['decoders']['generic']['THRESHOLD2']         = THRESHOLD2.description, THRESHOLD2.decode
registry['decoders']['generic']['TRG_ANEG']           = TRG_ANEG.description, TRG_ANEG.decode
registry['decoders']['generic']['TRG_APOS']           = TRG_APOS.description, TRG_APOS.decode
registry['decoders']['generic']['TRG_DEL']            = TRG_DEL.description, TRG_DEL.decode
registry['decoders']['generic']['TRG_NEG']            = TRG_NEG.description, TRG_NEG.decode
registry['decoders']['generic']['TRG_POS']            = TRG_POS.description, TRG_POS.decode
registry['decoders']['generic']['TUNE_H']             = TUNE_H.description, TUNE_H.decode
registry['decoders']['generic']['TUNE_L']             = TUNE_L.description, TUNE_L.decode
registry['decoders']['generic']['UTP_TRIG']           = UTP_TRIG.description, UTP_TRIG.decode
