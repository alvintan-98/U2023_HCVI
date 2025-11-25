#!/usr/bin/python3
# Tue Apr 10 12:22:42 2018
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class ANS_ADC_CAL_RLY_CNTL:

    @staticmethod
    def description():
        return ['%21s' % ('ANS_ADC_CAL_RLY_CNTL',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(ANS_ADC_CAL_RLY_CNTL):

        FIELD_ANS_ADC_CAL_RLY_CNTL = (ANS_ADC_CAL_RLY_CNTL & DMD.DPIN96_IC.ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL) >> DMD.DPIN96_IC.ANS_ADC_CAL_RLY_CNTL_ANS_ADC_CAL_RLY_CNTL_OFFSET

        return ['%21s' % (ltoa(FIELD_ANS_ADC_CAL_RLY_CNTL)[-4:])]

################################################################################
#
class ANS_ADC_DAT:

    @staticmethod
    def description():
        return ['%12s' % ('ANS_ADC_DAT',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(ANS_ADC_DAT):

        FIELD_ANS_ADC_DAT = (ANS_ADC_DAT & DMD.DPIN96_IC.ANS_ADC_DAT_ANS_ADC_DAT) >> DMD.DPIN96_IC.ANS_ADC_DAT_ANS_ADC_DAT_OFFSET

        return ['%12s' % (ltoa(FIELD_ANS_ADC_DAT)[-4:])]

################################################################################
#
class ANS_ADC_IN_RLY_CNTL:

    @staticmethod
    def description():
        return ['%20s' % ('ANS_ADC_IN_RLY_CNTL',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(ANS_ADC_IN_RLY_CNTL):

        FIELD_ANS_ADC_IN_RLY_CNTL = (ANS_ADC_IN_RLY_CNTL & DMD.DPIN96_IC.ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL) >> DMD.DPIN96_IC.ANS_ADC_IN_RLY_CNTL_ANS_ADC_IN_RLY_CNTL_OFFSET

        return ['%20s' % (ltoa(FIELD_ANS_ADC_IN_RLY_CNTL)[-6:])]

################################################################################
#
class ANS_ADC_STRT:

    @staticmethod
    def description():
        return ['%13s' % ('ANS_ADC_STRT',),'%13s' % ('------------',)]

    @staticmethod
    def decode(ANS_ADC_STRT):

        FIELD_ANS_ADC_STRT = (ANS_ADC_STRT & DMD.DPIN96_IC.ANS_ADC_STRT_ANS_ADC_STRT) >> DMD.DPIN96_IC.ANS_ADC_STRT_ANS_ADC_STRT_OFFSET

        return ['%13s' % (ltoa(FIELD_ANS_ADC_STRT)[-1:])]

################################################################################
#
class IC_ADC_CSR:

    @staticmethod
    def description():
        return ['%19s%19s%17s%20s%12s%10s%11s%14s%15s%16s%15s%17s%15s%17s' % ('CNV_START_CAL_BUSY', 'START_DMA_DMA_BUSY', 'SELECT_DIAG_DATA', 'RESET_CAL_OPERATION', 'FIFO_STATUS', 'FIFO_FULL', 'FIFO_EMPTY', 'FIFO_OVERFLOW', 'FIFO_UNDERFLOW', 'CONV_SEQ_STATES', 'DMA_SEQ_STATES', 'IC_ADC_CSR_27_25', 'ADC_BUSY_ERROR', 'IC_ADC_CSR_31_29'),'%19s%19s%17s%20s%12s%10s%11s%14s%15s%16s%15s%17s%15s%17s' % ('------------------', '------------------', '----------------', '-------------------', '-----------', '---------', '----------', '-------------', '--------------', '---------------', '--------------', '----------------', '--------------', '----------------')]

    @staticmethod
    def decode(IC_ADC_CSR):

        FIELD_CNV_START_CAL_BUSY = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_CNV_START_CAL_BUSY) >> DMD.DPIN96_IC.IC_ADC_CSR_CNV_START_CAL_BUSY_OFFSET
        FIELD_START_DMA_DMA_BUSY = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_START_DMA_DMA_BUSY) >> DMD.DPIN96_IC.IC_ADC_CSR_START_DMA_DMA_BUSY_OFFSET
        FIELD_SELECT_DIAG_DATA = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_SELECT_DIAG_DATA) >> DMD.DPIN96_IC.IC_ADC_CSR_SELECT_DIAG_DATA_OFFSET
        FIELD_RESET_CAL_OPERATION = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_RESET_CAL_OPERATION) >> DMD.DPIN96_IC.IC_ADC_CSR_RESET_CAL_OPERATION_OFFSET
        FIELD_FIFO_STATUS = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_FIFO_STATUS) >> DMD.DPIN96_IC.IC_ADC_CSR_FIFO_STATUS_OFFSET
        FIELD_FIFO_FULL = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_FIFO_FULL) >> DMD.DPIN96_IC.IC_ADC_CSR_FIFO_FULL_OFFSET
        FIELD_FIFO_EMPTY = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_FIFO_EMPTY) >> DMD.DPIN96_IC.IC_ADC_CSR_FIFO_EMPTY_OFFSET
        FIELD_FIFO_OVERFLOW = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_FIFO_OVERFLOW) >> DMD.DPIN96_IC.IC_ADC_CSR_FIFO_OVERFLOW_OFFSET
        FIELD_FIFO_UNDERFLOW = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_FIFO_UNDERFLOW) >> DMD.DPIN96_IC.IC_ADC_CSR_FIFO_UNDERFLOW_OFFSET
        FIELD_CONV_SEQ_STATES = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_CONV_SEQ_STATES) >> DMD.DPIN96_IC.IC_ADC_CSR_CONV_SEQ_STATES_OFFSET
        FIELD_DMA_SEQ_STATES = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_DMA_SEQ_STATES) >> DMD.DPIN96_IC.IC_ADC_CSR_DMA_SEQ_STATES_OFFSET
        FIELD_IC_ADC_CSR_27_25 = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_IC_ADC_CSR_27_25) >> DMD.DPIN96_IC.IC_ADC_CSR_IC_ADC_CSR_27_25_OFFSET
        FIELD_ADC_BUSY_ERROR = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_ADC_BUSY_ERROR) >> DMD.DPIN96_IC.IC_ADC_CSR_ADC_BUSY_ERROR_OFFSET
        FIELD_IC_ADC_CSR_31_29 = (IC_ADC_CSR & DMD.DPIN96_IC.IC_ADC_CSR_IC_ADC_CSR_31_29) >> DMD.DPIN96_IC.IC_ADC_CSR_IC_ADC_CSR_31_29_OFFSET

        return ['%19s%19s%17s%20s%12s%10s%11s%14s%15s%16s%15s%17s%15s%17s' % (ltoa(FIELD_CNV_START_CAL_BUSY)[-1:],ltoa(FIELD_START_DMA_DMA_BUSY)[-1:],ltoa(FIELD_SELECT_DIAG_DATA)[-1:],ltoa(FIELD_RESET_CAL_OPERATION)[-1:],ltoa(FIELD_FIFO_STATUS)[-2:],ltoa(FIELD_FIFO_FULL)[-1:],ltoa(FIELD_FIFO_EMPTY)[-1:],ltoa(FIELD_FIFO_OVERFLOW)[-1:],ltoa(FIELD_FIFO_UNDERFLOW)[-1:],ltoa(FIELD_CONV_SEQ_STATES)[-1:],ltoa(FIELD_DMA_SEQ_STATES)[-2:],ltoa(FIELD_IC_ADC_CSR_27_25)[-1:],ltoa(FIELD_ADC_BUSY_ERROR)[-1:],ltoa(FIELD_IC_ADC_CSR_31_29)[-1:])]

################################################################################
#
class IC_BI_EVENT_IN_CTRL:

    @staticmethod
    def description():
        return ['%20s' % ('IC_BI_EVENT_IN_CTRL',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(IC_BI_EVENT_IN_CTRL):

        FIELD_IC_BI_EVENT_IN_CTRL = (IC_BI_EVENT_IN_CTRL & DMD.DPIN96_IC.IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL) >> DMD.DPIN96_IC.IC_BI_EVENT_IN_CTRL_IC_BI_EVENT_IN_CTRL_OFFSET

        return ['%20s' % (ltoa(FIELD_IC_BI_EVENT_IN_CTRL)[-8:])]

################################################################################
#
class IC_BI_EVENT_OUT_CTRL:

    @staticmethod
    def description():
        return ['%21s' % ('IC_BI_EVENT_OUT_CTRL',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(IC_BI_EVENT_OUT_CTRL):

        FIELD_IC_BI_EVENT_OUT_CTRL = (IC_BI_EVENT_OUT_CTRL & DMD.DPIN96_IC.IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL) >> DMD.DPIN96_IC.IC_BI_EVENT_OUT_CTRL_IC_BI_EVENT_OUT_CTRL_OFFSET

        return ['%21s' % (ltoa(FIELD_IC_BI_EVENT_OUT_CTRL)[-8:])]

################################################################################
#
class IC_BUS_CFG:

    @staticmethod
    def description():
        return ['%11s' % ('IC_BUS_CFG',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IC_BUS_CFG):

        FIELD_IC_BUS_CFG = (IC_BUS_CFG & DMD.DPIN96_IC.IC_BUS_CFG_IC_BUS_CFG) >> DMD.DPIN96_IC.IC_BUS_CFG_IC_BUS_CFG_OFFSET

        return ['%11s' % (ltoa(FIELD_IC_BUS_CFG)[-3:])]

################################################################################
#
class IC_CH_ACTIVE:

    @staticmethod
    def description():
        return ['%13s' % ('IC_CH_ACTIVE',),'%13s' % ('------------',)]

    @staticmethod
    def decode(IC_CH_ACTIVE):

        FIELD_IC_CH_ACTIVE = (IC_CH_ACTIVE & DMD.DPIN96_IC.IC_CH_ACTIVE_IC_CH_ACTIVE) >> DMD.DPIN96_IC.IC_CH_ACTIVE_IC_CH_ACTIVE_OFFSET

        return ['%13s' % (ltoa(FIELD_IC_CH_ACTIVE)[-8:])]

################################################################################
#
class IC_CH_REG:

    @staticmethod
    def description():
        return ['%10s' % ('IC_CH_REG',),'%10s' % ('---------',)]

    @staticmethod
    def decode(IC_CH_REG):

        FIELD_IC_CH_REG = (IC_CH_REG & DMD.DPIN96_IC.IC_CH_REG_IC_CH_REG) >> DMD.DPIN96_IC.IC_CH_REG_IC_CH_REG_OFFSET

        return ['%10s' % (ltoa(FIELD_IC_CH_REG)[-4:])]

################################################################################
#
class IC_COUNT_GLOBAL_SF:

    @staticmethod
    def description():
        return ['%19s' % ('IC_COUNT_GLOBAL_SF',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(IC_COUNT_GLOBAL_SF):

        FIELD_IC_COUNT_GLOBAL_SF = (IC_COUNT_GLOBAL_SF & DMD.DPIN96_IC.IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF) >> DMD.DPIN96_IC.IC_COUNT_GLOBAL_SF_IC_COUNT_GLOBAL_SF_OFFSET

        return ['%19s' % (ltoa(FIELD_IC_COUNT_GLOBAL_SF)[-8:])]

################################################################################
#
class IC_COUNT_LOCAL_SF:

    @staticmethod
    def description():
        return ['%18s' % ('IC_COUNT_LOCAL_SF',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_COUNT_LOCAL_SF):

        FIELD_IC_COUNT_LOCAL_SF = (IC_COUNT_LOCAL_SF & DMD.DPIN96_IC.IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF) >> DMD.DPIN96_IC.IC_COUNT_LOCAL_SF_IC_COUNT_LOCAL_SF_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_COUNT_LOCAL_SF)[-8:])]

################################################################################
#
class IC_COUNT_LOCAL_SF_OMNI0:

    @staticmethod
    def description():
        return ['%24s' % ('IC_COUNT_LOCAL_SF_OMNI0',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(IC_COUNT_LOCAL_SF_OMNI0):

        FIELD_IC_COUNT_LOCAL_SF_OMNI0 = (IC_COUNT_LOCAL_SF_OMNI0 & DMD.DPIN96_IC.IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0) >> DMD.DPIN96_IC.IC_COUNT_LOCAL_SF_OMNI0_IC_COUNT_LOCAL_SF_OMNI0_OFFSET

        return ['%24s' % (ltoa(FIELD_IC_COUNT_LOCAL_SF_OMNI0)[-8:])]

################################################################################
#
class IC_COUNT_LOCAL_SF_OMNI1:

    @staticmethod
    def description():
        return ['%24s' % ('IC_COUNT_LOCAL_SF_OMNI1',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(IC_COUNT_LOCAL_SF_OMNI1):

        FIELD_IC_COUNT_LOCAL_SF_OMNI1 = (IC_COUNT_LOCAL_SF_OMNI1 & DMD.DPIN96_IC.IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1) >> DMD.DPIN96_IC.IC_COUNT_LOCAL_SF_OMNI1_IC_COUNT_LOCAL_SF_OMNI1_OFFSET

        return ['%24s' % (ltoa(FIELD_IC_COUNT_LOCAL_SF_OMNI1)[-8:])]

################################################################################
#
class IC_DCM_SCRAM_CSR0:

    @staticmethod
    def description():
        return ['%18s' % ('IC_DCM_SCRAM_CSR0',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_CSR0):

        FIELD_IC_DCM_SCRAM_CSR0 = (IC_DCM_SCRAM_CSR0 & DMD.DPIN96_IC.IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0) >> DMD.DPIN96_IC.IC_DCM_SCRAM_CSR0_IC_DCM_SCRAM_CSR0_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_DCM_SCRAM_CSR0)[-4:])]

################################################################################
#
class IC_DCM_SCRAM_CSR1:

    @staticmethod
    def description():
        return ['%18s' % ('IC_DCM_SCRAM_CSR1',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_CSR1):

        FIELD_IC_DCM_SCRAM_CSR1 = (IC_DCM_SCRAM_CSR1 & DMD.DPIN96_IC.IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1) >> DMD.DPIN96_IC.IC_DCM_SCRAM_CSR1_IC_DCM_SCRAM_CSR1_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_DCM_SCRAM_CSR1)[-3:])]

################################################################################
#
class IC_DCM_SCRAM_CURR_LENGTH:

    @staticmethod
    def description():
        return ['%25s' % ('IC_DCM_SCRAM_CURR_LENGTH',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_CURR_LENGTH):

        FIELD_IC_DCM_SCRAM_CURR_LENGTH = (IC_DCM_SCRAM_CURR_LENGTH & DMD.DPIN96_IC.IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH) >> DMD.DPIN96_IC.IC_DCM_SCRAM_CURR_LENGTH_IC_DCM_SCRAM_CURR_LENGTH_OFFSET

        return ['%25s' % (ltoa(FIELD_IC_DCM_SCRAM_CURR_LENGTH)[-4:])]

################################################################################
#
class IC_DCM_SCRAM_PSB_ENABLE:

    @staticmethod
    def description():
        return ['%24s' % ('IC_DCM_SCRAM_PSB_ENABLE',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_PSB_ENABLE):

        FIELD_IC_DCM_SCRAM_PSB_ENABLE = (IC_DCM_SCRAM_PSB_ENABLE & DMD.DPIN96_IC.IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE) >> DMD.DPIN96_IC.IC_DCM_SCRAM_PSB_ENABLE_IC_DCM_SCRAM_PSB_ENABLE_OFFSET

        return ['%24s' % (ltoa(FIELD_IC_DCM_SCRAM_PSB_ENABLE)[-8:])]

################################################################################
#
class IC_DCM_SCRAM_PSB_ENABLE2:

    @staticmethod
    def description():
        return ['%25s' % ('IC_DCM_SCRAM_PSB_ENABLE2',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_PSB_ENABLE2):

        FIELD_IC_DCM_SCRAM_PSB_ENABLE2 = (IC_DCM_SCRAM_PSB_ENABLE2 & DMD.DPIN96_IC.IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2) >> DMD.DPIN96_IC.IC_DCM_SCRAM_PSB_ENABLE2_IC_DCM_SCRAM_PSB_ENABLE2_OFFSET

        return ['%25s' % (ltoa(FIELD_IC_DCM_SCRAM_PSB_ENABLE2)[-8:])]

################################################################################
#
class IC_DCM_SCRAM_REMAP_VALUE:

    @staticmethod
    def description():
        return ['%25s' % ('IC_DCM_SCRAM_REMAP_VALUE',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_REMAP_VALUE):

        FIELD_IC_DCM_SCRAM_REMAP_VALUE = (IC_DCM_SCRAM_REMAP_VALUE & DMD.DPIN96_IC.IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE) >> DMD.DPIN96_IC.IC_DCM_SCRAM_REMAP_VALUE_IC_DCM_SCRAM_REMAP_VALUE_OFFSET

        return ['%25s' % (ltoa(FIELD_IC_DCM_SCRAM_REMAP_VALUE)[-2:])]

################################################################################
#
class IC_DCM_SCRAM_REMAP_VALUE2:

    @staticmethod
    def description():
        return ['%26s' % ('IC_DCM_SCRAM_REMAP_VALUE2',),'%26s' % ('-------------------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_REMAP_VALUE2):

        FIELD_IC_DCM_SCRAM_REMAP_VALUE2 = (IC_DCM_SCRAM_REMAP_VALUE2 & DMD.DPIN96_IC.IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2) >> DMD.DPIN96_IC.IC_DCM_SCRAM_REMAP_VALUE2_IC_DCM_SCRAM_REMAP_VALUE2_OFFSET

        return ['%26s' % (ltoa(FIELD_IC_DCM_SCRAM_REMAP_VALUE2)[-2:])]

################################################################################
#
class IC_DCM_SCRAM_XFER_LENGTH:

    @staticmethod
    def description():
        return ['%25s' % ('IC_DCM_SCRAM_XFER_LENGTH',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(IC_DCM_SCRAM_XFER_LENGTH):

        FIELD_IC_DCM_SCRAM_XFER_LENGTH = (IC_DCM_SCRAM_XFER_LENGTH & DMD.DPIN96_IC.IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH) >> DMD.DPIN96_IC.IC_DCM_SCRAM_XFER_LENGTH_IC_DCM_SCRAM_XFER_LENGTH_OFFSET

        return ['%25s' % (ltoa(FIELD_IC_DCM_SCRAM_XFER_LENGTH)[-4:])]

################################################################################
#
class IC_DCM_TRANSFER_CSR0:

    @staticmethod
    def description():
        return ['%21s' % ('IC_DCM_TRANSFER_CSR0',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(IC_DCM_TRANSFER_CSR0):

        FIELD_IC_DCM_TRANSFER_CSR0 = (IC_DCM_TRANSFER_CSR0 & DMD.DPIN96_IC.IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0) >> DMD.DPIN96_IC.IC_DCM_TRANSFER_CSR0_IC_DCM_TRANSFER_CSR0_OFFSET

        return ['%21s' % (ltoa(FIELD_IC_DCM_TRANSFER_CSR0)[-8:])]

################################################################################
#
class IC_DELAY_EN:

    @staticmethod
    def description():
        return ['%12s' % ('IC_DELAY_EN',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(IC_DELAY_EN):

        FIELD_IC_DELAY_EN = (IC_DELAY_EN & DMD.DPIN96_IC.IC_DELAY_EN_IC_DELAY_EN) >> DMD.DPIN96_IC.IC_DELAY_EN_IC_DELAY_EN_OFFSET

        return ['%12s' % (ltoa(FIELD_IC_DELAY_EN)[-3:])]

################################################################################
#
class IC_EE_ADDR:

    @staticmethod
    def description():
        return ['%11s' % ('IC_EE_ADDR',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IC_EE_ADDR):

        FIELD_IC_EE_ADDR = (IC_EE_ADDR & DMD.DPIN96_IC.IC_EE_ADDR_IC_EE_ADDR) >> DMD.DPIN96_IC.IC_EE_ADDR_IC_EE_ADDR_OFFSET

        return ['%11s' % (ltoa(FIELD_IC_EE_ADDR)[-6:])]

################################################################################
#
class IC_EE_DATA:

    @staticmethod
    def description():
        return ['%11s' % ('IC_EE_DATA',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IC_EE_DATA):

        FIELD_IC_EE_DATA = (IC_EE_DATA & DMD.DPIN96_IC.IC_EE_DATA_IC_EE_DATA) >> DMD.DPIN96_IC.IC_EE_DATA_IC_EE_DATA_OFFSET

        return ['%11s' % (ltoa(FIELD_IC_EE_DATA)[-4:])]

################################################################################
#
class IC_EE_RD_DATA:

    @staticmethod
    def description():
        return ['%14s' % ('IC_EE_RD_DATA',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(IC_EE_RD_DATA):

        FIELD_IC_EE_RD_DATA = (IC_EE_RD_DATA & DMD.DPIN96_IC.IC_EE_RD_DATA_IC_EE_RD_DATA) >> DMD.DPIN96_IC.IC_EE_RD_DATA_IC_EE_RD_DATA_OFFSET

        return ['%14s' % (ltoa(FIELD_IC_EE_RD_DATA)[-4:])]

################################################################################
#
class IC_EE_SEC:

    @staticmethod
    def description():
        return ['%10s' % ('IC_EE_SEC',),'%10s' % ('---------',)]

    @staticmethod
    def decode(IC_EE_SEC):

        FIELD_IC_EE_SEC = (IC_EE_SEC & DMD.DPIN96_IC.IC_EE_SEC_IC_EE_SEC) >> DMD.DPIN96_IC.IC_EE_SEC_IC_EE_SEC_OFFSET

        return ['%10s' % (ltoa(FIELD_IC_EE_SEC)[-8:])]

################################################################################
#
class IC_EE_SEC_STRT:

    @staticmethod
    def description():
        return ['%15s' % ('IC_EE_SEC_STRT',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(IC_EE_SEC_STRT):

        FIELD_IC_EE_SEC_STRT = (IC_EE_SEC_STRT & DMD.DPIN96_IC.IC_EE_SEC_STRT_IC_EE_SEC_STRT) >> DMD.DPIN96_IC.IC_EE_SEC_STRT_IC_EE_SEC_STRT_OFFSET

        return ['%15s' % (ltoa(FIELD_IC_EE_SEC_STRT)[-6:])]

################################################################################
#
class IC_EE_SEC_SZ:

    @staticmethod
    def description():
        return ['%13s' % ('IC_EE_SEC_SZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(IC_EE_SEC_SZ):

        FIELD_IC_EE_SEC_SZ = (IC_EE_SEC_SZ & DMD.DPIN96_IC.IC_EE_SEC_SZ_IC_EE_SEC_SZ) >> DMD.DPIN96_IC.IC_EE_SEC_SZ_IC_EE_SEC_SZ_OFFSET

        return ['%13s' % (ltoa(FIELD_IC_EE_SEC_SZ)[-6:])]

################################################################################
#
class IC_EVENT_GLOBAL_CSR:

    @staticmethod
    def description():
        return ['%20s' % ('IC_EVENT_GLOBAL_CSR',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(IC_EVENT_GLOBAL_CSR):

        FIELD_IC_EVENT_GLOBAL_CSR = (IC_EVENT_GLOBAL_CSR & DMD.DPIN96_IC.IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR) >> DMD.DPIN96_IC.IC_EVENT_GLOBAL_CSR_IC_EVENT_GLOBAL_CSR_OFFSET

        return ['%20s' % (ltoa(FIELD_IC_EVENT_GLOBAL_CSR)[-8:])]

################################################################################
#
class IC_EVENT_GLOBAL_STAT:

    @staticmethod
    def description():
        return ['%21s' % ('IC_EVENT_GLOBAL_STAT',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(IC_EVENT_GLOBAL_STAT):

        FIELD_IC_EVENT_GLOBAL_STAT = (IC_EVENT_GLOBAL_STAT & DMD.DPIN96_IC.IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT) >> DMD.DPIN96_IC.IC_EVENT_GLOBAL_STAT_IC_EVENT_GLOBAL_STAT_OFFSET

        return ['%21s' % (ltoa(FIELD_IC_EVENT_GLOBAL_STAT)[-8:])]

################################################################################
#
class IC_EVENT_GLOBAL_STAT_1:

    @staticmethod
    def description():
        return ['%23s' % ('IC_EVENT_GLOBAL_STAT_1',),'%23s' % ('----------------------',)]

    @staticmethod
    def decode(IC_EVENT_GLOBAL_STAT_1):

        FIELD_IC_EVENT_GLOBAL_STAT_1 = (IC_EVENT_GLOBAL_STAT_1 & DMD.DPIN96_IC.IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1) >> DMD.DPIN96_IC.IC_EVENT_GLOBAL_STAT_1_IC_EVENT_GLOBAL_STAT_1_OFFSET

        return ['%23s' % (ltoa(FIELD_IC_EVENT_GLOBAL_STAT_1)[-8:])]

################################################################################
#
class IC_FIFO_DEPTH:

    @staticmethod
    def description():
        return ['%14s' % ('IC_FIFO_DEPTH',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(IC_FIFO_DEPTH):

        FIELD_IC_FIFO_DEPTH = (IC_FIFO_DEPTH & DMD.DPIN96_IC_32MEG.IC_FIFO_DEPTH_IC_FIFO_DEPTH) >> DMD.DPIN96_IC_32MEG.IC_FIFO_DEPTH_IC_FIFO_DEPTH_OFFSET

        return ['%14s' % (ltoa(FIELD_IC_FIFO_DEPTH)[-2:])]

################################################################################
#
class IC_FIFO_STATUS:

    @staticmethod
    def description():
        return ['%15s' % ('IC_FIFO_STATUS',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(IC_FIFO_STATUS):

        FIELD_IC_FIFO_STATUS = (IC_FIFO_STATUS & DMD.DPIN96_IC_32MEG.IC_FIFO_STATUS_IC_FIFO_STATUS) >> DMD.DPIN96_IC_32MEG.IC_FIFO_STATUS_IC_FIFO_STATUS_OFFSET

        return ['%15s' % (ltoa(FIELD_IC_FIFO_STATUS)[-4:])]

################################################################################
#
class IC_FW_REV:

    @staticmethod
    def description():
        return ['%10s' % ('IC_FW_REV',),'%10s' % ('---------',)]

    @staticmethod
    def decode(IC_FW_REV):

        FIELD_IC_FW_REV = (IC_FW_REV & DMD.DPIN96_IC.IC_FW_REV_IC_FW_REV) >> DMD.DPIN96_IC.IC_FW_REV_IC_FW_REV_OFFSET

        return ['%10s' % (ltoa(FIELD_IC_FW_REV)[-6:])]

################################################################################
#
class IC_GSF_COLLECTOR_CSR:

    @staticmethod
    def description():
        return ['%21s' % ('IC_GSF_COLLECTOR_CSR',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(IC_GSF_COLLECTOR_CSR):

        FIELD_IC_GSF_COLLECTOR_CSR = (IC_GSF_COLLECTOR_CSR & DMD.DPIN96_IC.IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR) >> DMD.DPIN96_IC.IC_GSF_COLLECTOR_CSR_IC_GSF_COLLECTOR_CSR_OFFSET

        return ['%21s' % (ltoa(FIELD_IC_GSF_COLLECTOR_CSR)[-2:])]

################################################################################
#
class IC_INV:

    @staticmethod
    def description():
        return ['%7s' % ('IC_INV',),'%7s' % ('------',)]

    @staticmethod
    def decode(IC_INV):

        FIELD_IC_INV = (IC_INV & DMD.DPIN96_IC.IC_INV_IC_INV) >> DMD.DPIN96_IC.IC_INV_IC_INV_OFFSET

        return ['%7s' % (ltoa(FIELD_IC_INV)[-1:])]

################################################################################
#
class IC_MASTER_CRC32:

    @staticmethod
    def description():
        return ['%16s' % ('IC_MASTER_CRC32',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(IC_MASTER_CRC32):

        FIELD_IC_MASTER_CRC32 = (IC_MASTER_CRC32 & DMD.DPIN96_IC.IC_MASTER_CRC32_IC_MASTER_CRC32) >> DMD.DPIN96_IC.IC_MASTER_CRC32_IC_MASTER_CRC32_OFFSET

        return ['%16s' % (ltoa(FIELD_IC_MASTER_CRC32)[-8:])]

################################################################################
#
class IC_MEAS_CH_MAP:

    @staticmethod
    def description():
        return ['%15s' % ('IC_MEAS_CH_MAP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(IC_MEAS_CH_MAP):

        FIELD_IC_MEAS_CH_MAP = (IC_MEAS_CH_MAP & DMD.DPIN96_IC_32MEG.IC_MEAS_CH_MAP_IC_MEAS_CH_MAP) >> DMD.DPIN96_IC_32MEG.IC_MEAS_CH_MAP_IC_MEAS_CH_MAP_OFFSET

        return ['%15s' % (ltoa(FIELD_IC_MEAS_CH_MAP)[-8:])]

################################################################################
#
class IC_MEAS_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('IC_MEAS_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(IC_MEAS_CSR):

        FIELD_IC_MEAS_CSR = (IC_MEAS_CSR & DMD.DPIN96_IC_32MEG.IC_MEAS_CSR_IC_MEAS_CSR) >> DMD.DPIN96_IC_32MEG.IC_MEAS_CSR_IC_MEAS_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_IC_MEAS_CSR)[-3:])]

################################################################################
#
class IC_MEAS_DLY:

    @staticmethod
    def description():
        return ['%12s' % ('IC_MEAS_DLY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(IC_MEAS_DLY):

        FIELD_IC_MEAS_DLY = (IC_MEAS_DLY & DMD.DPIN96_IC_32MEG.IC_MEAS_DLY_IC_MEAS_DLY) >> DMD.DPIN96_IC_32MEG.IC_MEAS_DLY_IC_MEAS_DLY_OFFSET

        return ['%12s' % (ltoa(FIELD_IC_MEAS_DLY)[-5:])]

################################################################################
#
class IC_OMNI_URAM_INIT_CSR:

    @staticmethod
    def description():
        return ['%22s' % ('IC_OMNI_URAM_INIT_CSR',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(IC_OMNI_URAM_INIT_CSR):

        FIELD_IC_OMNI_URAM_INIT_CSR = (IC_OMNI_URAM_INIT_CSR & DMD.DPIN96_IC.IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR) >> DMD.DPIN96_IC.IC_OMNI_URAM_INIT_CSR_IC_OMNI_URAM_INIT_CSR_OFFSET

        return ['%22s' % (ltoa(FIELD_IC_OMNI_URAM_INIT_CSR)[-3:])]

################################################################################
#
class IC_PE_CNT:

    @staticmethod
    def description():
        return ['%10s' % ('IC_PE_CNT',),'%10s' % ('---------',)]

    @staticmethod
    def decode(IC_PE_CNT):

        FIELD_IC_PE_CNT = (IC_PE_CNT & DMD.DPIN96_IC.IC_PE_CNT_IC_PE_CNT) >> DMD.DPIN96_IC.IC_PE_CNT_IC_PE_CNT_OFFSET

        return ['%10s' % (ltoa(FIELD_IC_PE_CNT)[-8:])]

################################################################################
#
class IC_PE_GN_CVA_PPMU_RNGD:

    @staticmethod
    def description():
        return ['%23s' % ('IC_PE_GN_CVA_PPMU_RNGD',),'%23s' % ('----------------------',)]

    @staticmethod
    def decode(IC_PE_GN_CVA_PPMU_RNGD):

        FIELD_IC_PE_GN_CVA_PPMU_RNGD = (IC_PE_GN_CVA_PPMU_RNGD & DMD.DPIN96_IC.IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD) >> DMD.DPIN96_IC.IC_PE_GN_CVA_PPMU_RNGD_IC_PE_GN_CVA_PPMU_RNGD_OFFSET

        return ['%23s' % (ltoa(FIELD_IC_PE_GN_CVA_PPMU_RNGD)[-4:])]

################################################################################
#
class IC_PE_GN_CVB_PPMU_RNGD:

    @staticmethod
    def description():
        return ['%23s' % ('IC_PE_GN_CVB_PPMU_RNGD',),'%23s' % ('----------------------',)]

    @staticmethod
    def decode(IC_PE_GN_CVB_PPMU_RNGD):

        FIELD_IC_PE_GN_CVB_PPMU_RNGD = (IC_PE_GN_CVB_PPMU_RNGD & DMD.DPIN96_IC.IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD) >> DMD.DPIN96_IC.IC_PE_GN_CVB_PPMU_RNGD_IC_PE_GN_CVB_PPMU_RNGD_OFFSET

        return ['%23s' % (ltoa(FIELD_IC_PE_GN_CVB_PPMU_RNGD)[-4:])]

################################################################################
#
class IC_PE_GN_V_FI_RNGD:

    @staticmethod
    def description():
        return ['%19s' % ('IC_PE_GN_V_FI_RNGD',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(IC_PE_GN_V_FI_RNGD):

        FIELD_IC_PE_GN_V_FI_RNGD = (IC_PE_GN_V_FI_RNGD & DMD.DPIN96_IC.IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD) >> DMD.DPIN96_IC.IC_PE_GN_V_FI_RNGD_IC_PE_GN_V_FI_RNGD_OFFSET

        return ['%19s' % (ltoa(FIELD_IC_PE_GN_V_FI_RNGD)[-4:])]

################################################################################
#
class IC_PE_GN_V_FV_RNGD:

    @staticmethod
    def description():
        return ['%19s' % ('IC_PE_GN_V_FV_RNGD',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(IC_PE_GN_V_FV_RNGD):

        FIELD_IC_PE_GN_V_FV_RNGD = (IC_PE_GN_V_FV_RNGD & DMD.DPIN96_IC.IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD) >> DMD.DPIN96_IC.IC_PE_GN_V_FV_RNGD_IC_PE_GN_V_FV_RNGD_OFFSET

        return ['%19s' % (ltoa(FIELD_IC_PE_GN_V_FV_RNGD)[-4:])]

################################################################################
#
class IC_PE_GRP_SEL:

    @staticmethod
    def description():
        return ['%14s' % ('IC_PE_GRP_SEL',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(IC_PE_GRP_SEL):

        FIELD_IC_PE_GRP_SEL = (IC_PE_GRP_SEL & DMD.DPIN96_IC.IC_PE_GRP_SEL_IC_PE_GRP_SEL) >> DMD.DPIN96_IC.IC_PE_GRP_SEL_IC_PE_GRP_SEL_OFFSET

        return ['%14s' % (ltoa(FIELD_IC_PE_GRP_SEL)[-1:])]

################################################################################
#
class IC_PE_OFS_CVA_PPMU_RNGD:

    @staticmethod
    def description():
        return ['%24s' % ('IC_PE_OFS_CVA_PPMU_RNGD',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(IC_PE_OFS_CVA_PPMU_RNGD):

        FIELD_IC_PE_OFS_CVA_PPMU_RNGD = (IC_PE_OFS_CVA_PPMU_RNGD & DMD.DPIN96_IC.IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD) >> DMD.DPIN96_IC.IC_PE_OFS_CVA_PPMU_RNGD_IC_PE_OFS_CVA_PPMU_RNGD_OFFSET

        return ['%24s' % (ltoa(FIELD_IC_PE_OFS_CVA_PPMU_RNGD)[-4:])]

################################################################################
#
class IC_PE_OFS_CVB_PPMU_RNGD:

    @staticmethod
    def description():
        return ['%24s' % ('IC_PE_OFS_CVB_PPMU_RNGD',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(IC_PE_OFS_CVB_PPMU_RNGD):

        FIELD_IC_PE_OFS_CVB_PPMU_RNGD = (IC_PE_OFS_CVB_PPMU_RNGD & DMD.DPIN96_IC.IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD) >> DMD.DPIN96_IC.IC_PE_OFS_CVB_PPMU_RNGD_IC_PE_OFS_CVB_PPMU_RNGD_OFFSET

        return ['%24s' % (ltoa(FIELD_IC_PE_OFS_CVB_PPMU_RNGD)[-4:])]

################################################################################
#
class IC_PE_OFS_V_FI_RNGD:

    @staticmethod
    def description():
        return ['%20s' % ('IC_PE_OFS_V_FI_RNGD',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(IC_PE_OFS_V_FI_RNGD):

        FIELD_IC_PE_OFS_V_FI_RNGD = (IC_PE_OFS_V_FI_RNGD & DMD.DPIN96_IC.IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD) >> DMD.DPIN96_IC.IC_PE_OFS_V_FI_RNGD_IC_PE_OFS_V_FI_RNGD_OFFSET

        return ['%20s' % (ltoa(FIELD_IC_PE_OFS_V_FI_RNGD)[-4:])]

################################################################################
#
class IC_PE_OFS_V_FV_RNGD:

    @staticmethod
    def description():
        return ['%20s' % ('IC_PE_OFS_V_FV_RNGD',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(IC_PE_OFS_V_FV_RNGD):

        FIELD_IC_PE_OFS_V_FV_RNGD = (IC_PE_OFS_V_FV_RNGD & DMD.DPIN96_IC.IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD) >> DMD.DPIN96_IC.IC_PE_OFS_V_FV_RNGD_IC_PE_OFS_V_FV_RNGD_OFFSET

        return ['%20s' % (ltoa(FIELD_IC_PE_OFS_V_FV_RNGD)[-4:])]

################################################################################
#
class IC_PE_PMU_RNG_CTL:

    @staticmethod
    def description():
        return ['%18s' % ('IC_PE_PMU_RNG_CTL',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_PE_PMU_RNG_CTL):

        FIELD_IC_PE_PMU_RNG_CTL = (IC_PE_PMU_RNG_CTL & DMD.DPIN96_IC.IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL) >> DMD.DPIN96_IC.IC_PE_PMU_RNG_CTL_IC_PE_PMU_RNG_CTL_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_PE_PMU_RNG_CTL)[-1:])]

################################################################################
#
class IC_PG_STOP:

    @staticmethod
    def description():
        return ['%11s' % ('IC_PG_STOP',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IC_PG_STOP):

        FIELD_IC_PG_STOP = (IC_PG_STOP & DMD.DPIN96_IC.IC_PG_STOP_IC_PG_STOP) >> DMD.DPIN96_IC.IC_PG_STOP_IC_PG_STOP_OFFSET

        return ['%11s' % (ltoa(FIELD_IC_PG_STOP)[-1:])]

################################################################################
#
class IC_PG_STRT:

    @staticmethod
    def description():
        return ['%11s' % ('IC_PG_STRT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IC_PG_STRT):

        FIELD_IC_PG_STRT = (IC_PG_STRT & DMD.DPIN96_IC.IC_PG_STRT_IC_PG_STRT) >> DMD.DPIN96_IC.IC_PG_STRT_IC_PG_STRT_OFFSET

        return ['%11s' % (ltoa(FIELD_IC_PG_STRT)[-1:])]

################################################################################
#
class IC_PMU_CFG:

    @staticmethod
    def description():
        return ['%11s' % ('IC_PMU_CFG',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IC_PMU_CFG):

        FIELD_IC_PMU_CFG = (IC_PMU_CFG & DMD.DPIN96_IC.IC_PMU_CFG_IC_PMU_CFG) >> DMD.DPIN96_IC.IC_PMU_CFG_IC_PMU_CFG_OFFSET

        return ['%11s' % (ltoa(FIELD_IC_PMU_CFG)[-4:])]

################################################################################
#
class IC_PMU_I_RNG:

    @staticmethod
    def description():
        return ['%13s' % ('IC_PMU_I_RNG',),'%13s' % ('------------',)]

    @staticmethod
    def decode(IC_PMU_I_RNG):

        FIELD_IC_PMU_I_RNG = (IC_PMU_I_RNG & DMD.DPIN96_IC.IC_PMU_I_RNG_IC_PMU_I_RNG) >> DMD.DPIN96_IC.IC_PMU_I_RNG_IC_PMU_I_RNG_OFFSET

        return ['%13s' % (ltoa(FIELD_IC_PMU_I_RNG)[-2:])]

################################################################################
#
class IC_PMU_SEL:

    @staticmethod
    def description():
        return ['%11s' % ('IC_PMU_SEL',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IC_PMU_SEL):

        FIELD_IC_PMU_SEL = (IC_PMU_SEL & DMD.DPIN96_IC.IC_PMU_SEL_IC_PMU_SEL) >> DMD.DPIN96_IC.IC_PMU_SEL_IC_PMU_SEL_OFFSET

        return ['%11s' % (ltoa(FIELD_IC_PMU_SEL)[-2:])]

################################################################################
#
class IC_PMU_V_RNG:

    @staticmethod
    def description():
        return ['%13s' % ('IC_PMU_V_RNG',),'%13s' % ('------------',)]

    @staticmethod
    def decode(IC_PMU_V_RNG):

        FIELD_IC_PMU_V_RNG = (IC_PMU_V_RNG & DMD.DPIN96_IC.IC_PMU_V_RNG_IC_PMU_V_RNG) >> DMD.DPIN96_IC.IC_PMU_V_RNG_IC_PMU_V_RNG_OFFSET

        return ['%13s' % (ltoa(FIELD_IC_PMU_V_RNG)[-3:])]

################################################################################
#
class IC_REV:

    @staticmethod
    def description():
        return ['%9s' % ('IC_REV',),'%9s' % ('--------',)]

    @staticmethod
    def decode(IC_REV):

        FIELD_IC_REV = (IC_REV & DMD.DPIN96_IC.IC_REV_IC_REV) >> DMD.DPIN96_IC.IC_REV_IC_REV_OFFSET

        return ['%9s' % (ltoa(FIELD_IC_REV)[-8:])]

################################################################################
#
class IC_RST:

    @staticmethod
    def description():
        return ['%11s%10s%10s%10s%12s%14s%16s' % ('IC_RST_GLB', 'IC_RST_IC', 'IC_RST_PG', 'IC_RST_PE', 'IC_RST_ANLG', 'IC_RST_EEPROM', 'IC_DISABLE_PCLK'),'%11s%10s%10s%10s%12s%14s%16s' % ('----------', '---------', '---------', '---------', '-----------', '-------------', '---------------')]

    @staticmethod
    def decode(IC_RST):

        FIELD_IC_RST_GLB = (IC_RST & DMD.DPIN96_IC.IC_RST_IC_RST_GLB) >> DMD.DPIN96_IC.IC_RST_IC_RST_GLB_OFFSET
        FIELD_IC_RST_IC = (IC_RST & DMD.DPIN96_IC.IC_RST_IC_RST_IC) >> DMD.DPIN96_IC.IC_RST_IC_RST_IC_OFFSET
        FIELD_IC_RST_PG = (IC_RST & DMD.DPIN96_IC.IC_RST_IC_RST_PG) >> DMD.DPIN96_IC.IC_RST_IC_RST_PG_OFFSET
        FIELD_IC_RST_PE = (IC_RST & DMD.DPIN96_IC.IC_RST_IC_RST_PE) >> DMD.DPIN96_IC.IC_RST_IC_RST_PE_OFFSET
        FIELD_IC_RST_ANLG = (IC_RST & DMD.DPIN96_IC.IC_RST_IC_RST_ANLG) >> DMD.DPIN96_IC.IC_RST_IC_RST_ANLG_OFFSET
        FIELD_IC_RST_EEPROM = (IC_RST & DMD.DPIN96_IC.IC_RST_IC_RST_EEPROM) >> DMD.DPIN96_IC.IC_RST_IC_RST_EEPROM_OFFSET
        FIELD_IC_DISABLE_PCLK = (IC_RST & DMD.DPIN96_IC.IC_RST_IC_DISABLE_PCLK) >> DMD.DPIN96_IC.IC_RST_IC_DISABLE_PCLK_OFFSET

        return ['%11s%10s%10s%10s%12s%14s%16s' % (ltoa(FIELD_IC_RST_GLB)[-1:],ltoa(FIELD_IC_RST_IC)[-1:],ltoa(FIELD_IC_RST_PG)[-1:],ltoa(FIELD_IC_RST_PE)[-1:],ltoa(FIELD_IC_RST_ANLG)[-1:],ltoa(FIELD_IC_RST_EEPROM)[-1:],ltoa(FIELD_IC_DISABLE_PCLK)[-1:])]

################################################################################
#
class IC_SCOP_TP1:

    @staticmethod
    def description():
        return ['%12s' % ('IC_SCOP_TP1',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(IC_SCOP_TP1):

        FIELD_IC_SCOP_TP1 = (IC_SCOP_TP1 & DMD.DPIN96_IC.IC_SCOP_TP1_IC_SCOP_TP1) >> DMD.DPIN96_IC.IC_SCOP_TP1_IC_SCOP_TP1_OFFSET

        return ['%12s' % (ltoa(FIELD_IC_SCOP_TP1)[-8:])]

################################################################################
#
class IC_SCOP_TP2:

    @staticmethod
    def description():
        return ['%12s' % ('IC_SCOP_TP2',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(IC_SCOP_TP2):

        FIELD_IC_SCOP_TP2 = (IC_SCOP_TP2 & DMD.DPIN96_IC.IC_SCOP_TP2_IC_SCOP_TP2) >> DMD.DPIN96_IC.IC_SCOP_TP2_IC_SCOP_TP2_OFFSET

        return ['%12s' % (ltoa(FIELD_IC_SCOP_TP2)[-8:])]

################################################################################
#
class IC_SF_BRD_LOOP_EN:

    @staticmethod
    def description():
        return ['%18s' % ('IC_SF_BRD_LOOP_EN',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_SF_BRD_LOOP_EN):

        FIELD_IC_SF_BRD_LOOP_EN = (IC_SF_BRD_LOOP_EN & DMD.DPIN96_IC.IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN) >> DMD.DPIN96_IC.IC_SF_BRD_LOOP_EN_IC_SF_BRD_LOOP_EN_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_SF_BRD_LOOP_EN)[-2:])]

################################################################################
#
class IC_SF_PIPE_DPTH:

    @staticmethod
    def description():
        return ['%16s' % ('IC_SF_PIPE_DPTH',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(IC_SF_PIPE_DPTH):

        FIELD_IC_SF_PIPE_DPTH = (IC_SF_PIPE_DPTH & DMD.DPIN96_IC.IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH) >> DMD.DPIN96_IC.IC_SF_PIPE_DPTH_IC_SF_PIPE_DPTH_OFFSET

        return ['%16s' % (ltoa(FIELD_IC_SF_PIPE_DPTH)[-7:])]

################################################################################
#
class IC_SIGNAL_ID:

    @staticmethod
    def description():
        return ['%19s%18s' % ('IC_SIGNAL_ID_VALUE', 'IC_SIGNAL_ID_NONE'),'%19s%18s' % ('------------------', '-----------------')]

    @staticmethod
    def decode(IC_SIGNAL_ID):

        FIELD_IC_SIGNAL_ID_VALUE = (IC_SIGNAL_ID & DMD.DPIN96_IC.IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE) >> DMD.DPIN96_IC.IC_SIGNAL_ID_IC_SIGNAL_ID_VALUE_OFFSET
        FIELD_IC_SIGNAL_ID_NONE = (IC_SIGNAL_ID & DMD.DPIN96_IC.IC_SIGNAL_ID_IC_SIGNAL_ID_NONE) >> DMD.DPIN96_IC.IC_SIGNAL_ID_IC_SIGNAL_ID_NONE_OFFSET

        return ['%19s%18s' % (ltoa(FIELD_IC_SIGNAL_ID_VALUE)[-3:],ltoa(FIELD_IC_SIGNAL_ID_NONE)[-1:])]

################################################################################
#
class IC_SITE_ID:

    @staticmethod
    def description():
        return ['%17s%16s' % ('IC_SITE_ID_VALUE', 'IC_SITE_ID_NONE'),'%17s%16s' % ('----------------', '---------------')]

    @staticmethod
    def decode(IC_SITE_ID):

        FIELD_IC_SITE_ID_VALUE = (IC_SITE_ID & DMD.DPIN96_IC.IC_SITE_ID_IC_SITE_ID_VALUE) >> DMD.DPIN96_IC.IC_SITE_ID_IC_SITE_ID_VALUE_OFFSET
        FIELD_IC_SITE_ID_NONE = (IC_SITE_ID & DMD.DPIN96_IC.IC_SITE_ID_IC_SITE_ID_NONE) >> DMD.DPIN96_IC.IC_SITE_ID_IC_SITE_ID_NONE_OFFSET

        return ['%17s%16s' % (ltoa(FIELD_IC_SITE_ID_VALUE)[-2:],ltoa(FIELD_IC_SITE_ID_NONE)[-1:])]

################################################################################
#
class IC_SITE_QUAL:

    @staticmethod
    def description():
        return ['%13s' % ('IC_SITE_QUAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(IC_SITE_QUAL):

        FIELD_IC_SITE_QUAL = (IC_SITE_QUAL & DMD.DPIN96_IC.IC_SITE_QUAL_IC_SITE_QUAL) >> DMD.DPIN96_IC.IC_SITE_QUAL_IC_SITE_QUAL_OFFSET

        return ['%13s' % (ltoa(FIELD_IC_SITE_QUAL)[-8:])]

################################################################################
#
class IC_SRDS_BSY:

    @staticmethod
    def description():
        return ['%12s' % ('IC_SRDS_BSY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(IC_SRDS_BSY):

        FIELD_IC_SRDS_BSY = (IC_SRDS_BSY & DMD.DPIN96_IC.IC_SRDS_BSY_IC_SRDS_BSY) >> DMD.DPIN96_IC.IC_SRDS_BSY_IC_SRDS_BSY_OFFSET

        return ['%12s' % (ltoa(FIELD_IC_SRDS_BSY)[-2:])]

################################################################################
#
class IC_TIMER1:

    @staticmethod
    def description():
        return ['%10s' % ('IC_TIMER1',),'%10s' % ('---------',)]

    @staticmethod
    def decode(IC_TIMER1):

        FIELD_IC_TIMER1 = (IC_TIMER1 & DMD.DPIN96_IC.IC_TIMER1_IC_TIMER1) >> DMD.DPIN96_IC.IC_TIMER1_IC_TIMER1_OFFSET

        return ['%10s' % (ltoa(FIELD_IC_TIMER1)[-8:])]

################################################################################
#
class IC_TIMER2:

    @staticmethod
    def description():
        return ['%10s' % ('IC_TIMER2',),'%10s' % ('---------',)]

    @staticmethod
    def decode(IC_TIMER2):

        FIELD_IC_TIMER2 = (IC_TIMER2 & DMD.DPIN96_IC.IC_TIMER2_IC_TIMER2) >> DMD.DPIN96_IC.IC_TIMER2_IC_TIMER2_OFFSET

        return ['%10s' % (ltoa(FIELD_IC_TIMER2)[-8:])]

################################################################################
#
class IC_TIMER3:

    @staticmethod
    def description():
        return ['%10s' % ('IC_TIMER3',),'%10s' % ('---------',)]

    @staticmethod
    def decode(IC_TIMER3):

        FIELD_IC_TIMER3 = (IC_TIMER3 & DMD.DPIN96_IC.IC_TIMER3_IC_TIMER3) >> DMD.DPIN96_IC.IC_TIMER3_IC_TIMER3_OFFSET

        return ['%10s' % (ltoa(FIELD_IC_TIMER3)[-8:])]

################################################################################
#
class IC_TIMER3_RST:

    @staticmethod
    def description():
        return ['%14s' % ('IC_TIMER3_RST',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(IC_TIMER3_RST):

        FIELD_IC_TIMER3_RST = (IC_TIMER3_RST & DMD.DPIN96_IC.IC_TIMER3_RST_IC_TIMER3_RST) >> DMD.DPIN96_IC.IC_TIMER3_RST_IC_TIMER3_RST_OFFSET

        return ['%14s' % (ltoa(FIELD_IC_TIMER3_RST)[-1:])]

################################################################################
#
class IC_TMU_FC_RANGE:

    @staticmethod
    def description():
        return ['%16s' % ('IC_TMU_FC_RANGE',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(IC_TMU_FC_RANGE):

        FIELD_IC_TMU_FC_RANGE = (IC_TMU_FC_RANGE & DMD.DPIN96_IC.IC_TMU_FC_RANGE_IC_TMU_FC_RANGE) >> DMD.DPIN96_IC.IC_TMU_FC_RANGE_IC_TMU_FC_RANGE_OFFSET

        return ['%16s' % (ltoa(FIELD_IC_TMU_FC_RANGE)[-8:])]

################################################################################
#
class IC_TMU_FC_START:

    @staticmethod
    def description():
        return ['%22s%31s%24s' % ('IC_TMU_FC_START_START', 'IC_TMU_FC_START_TRIG_DETERMINE', 'IC_TMU_FC_START_TRIGGER'),'%22s%31s%24s' % ('---------------------', '------------------------------', '-----------------------')]

    @staticmethod
    def decode(IC_TMU_FC_START):

        FIELD_IC_TMU_FC_START_START = (IC_TMU_FC_START & DMD.DPIN96_IC.IC_TMU_FC_START_IC_TMU_FC_START_START) >> DMD.DPIN96_IC.IC_TMU_FC_START_IC_TMU_FC_START_START_OFFSET
        FIELD_IC_TMU_FC_START_TRIG_DETERMINE = (IC_TMU_FC_START & DMD.DPIN96_IC.IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE) >> DMD.DPIN96_IC.IC_TMU_FC_START_IC_TMU_FC_START_TRIG_DETERMINE_OFFSET
        FIELD_IC_TMU_FC_START_TRIGGER = (IC_TMU_FC_START & DMD.DPIN96_IC.IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER) >> DMD.DPIN96_IC.IC_TMU_FC_START_IC_TMU_FC_START_TRIGGER_OFFSET

        return ['%22s%31s%24s' % (ltoa(FIELD_IC_TMU_FC_START_START)[-1:],ltoa(FIELD_IC_TMU_FC_START_TRIG_DETERMINE)[-1:],ltoa(FIELD_IC_TMU_FC_START_TRIGGER)[-1:])]

################################################################################
#
class IC_TMU_FC_STATUS:

    @staticmethod
    def description():
        return ['%22s%26s%25s' % ('IC_TMU_FC_STATUS_BUSY', 'IC_TMU_FC_STATUS_OVERFLOW', 'IC_TMU_FC_STATUS_MEASURE'),'%22s%26s%25s' % ('---------------------', '-------------------------', '------------------------')]

    @staticmethod
    def decode(IC_TMU_FC_STATUS):

        FIELD_IC_TMU_FC_STATUS_BUSY = (IC_TMU_FC_STATUS & DMD.DPIN96_IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY) >> DMD.DPIN96_IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY_OFFSET
        FIELD_IC_TMU_FC_STATUS_OVERFLOW = (IC_TMU_FC_STATUS & DMD.DPIN96_IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW) >> DMD.DPIN96_IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW_OFFSET
        FIELD_IC_TMU_FC_STATUS_MEASURE = (IC_TMU_FC_STATUS & DMD.DPIN96_IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE) >> DMD.DPIN96_IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE_OFFSET

        return ['%22s%26s%25s' % (ltoa(FIELD_IC_TMU_FC_STATUS_BUSY)[-1:],ltoa(FIELD_IC_TMU_FC_STATUS_OVERFLOW)[-1:],ltoa(FIELD_IC_TMU_FC_STATUS_MEASURE)[-1:])]

################################################################################
#
class IC_TMU_FC_VALUE:

    @staticmethod
    def description():
        return ['%16s' % ('IC_TMU_FC_VALUE',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(IC_TMU_FC_VALUE):

        FIELD_IC_TMU_FC_VALUE = (IC_TMU_FC_VALUE & DMD.DPIN96_IC.IC_TMU_FC_VALUE_IC_TMU_FC_VALUE) >> DMD.DPIN96_IC.IC_TMU_FC_VALUE_IC_TMU_FC_VALUE_OFFSET

        return ['%16s' % (ltoa(FIELD_IC_TMU_FC_VALUE)[-8:])]

################################################################################
#
class IC_TMU_INTC_START:

    @staticmethod
    def description():
        return ['%24s%33s%26s' % ('IC_TMU_INTC_START_START', 'IC_TMU_INTC_START_TRIG_DETERMINE', 'IC_TMU_INTC_START_TRIGGER'),'%24s%33s%26s' % ('-----------------------', '--------------------------------', '-------------------------')]

    @staticmethod
    def decode(IC_TMU_INTC_START):

        FIELD_IC_TMU_INTC_START_START = (IC_TMU_INTC_START & DMD.DPIN96_IC.IC_TMU_INTC_START_IC_TMU_INTC_START_START) >> DMD.DPIN96_IC.IC_TMU_INTC_START_IC_TMU_INTC_START_START_OFFSET
        FIELD_IC_TMU_INTC_START_TRIG_DETERMINE = (IC_TMU_INTC_START & DMD.DPIN96_IC.IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE) >> DMD.DPIN96_IC.IC_TMU_INTC_START_IC_TMU_INTC_START_TRIG_DETERMINE_OFFSET
        FIELD_IC_TMU_INTC_START_TRIGGER = (IC_TMU_INTC_START & DMD.DPIN96_IC.IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER) >> DMD.DPIN96_IC.IC_TMU_INTC_START_IC_TMU_INTC_START_TRIGGER_OFFSET

        return ['%24s%33s%26s' % (ltoa(FIELD_IC_TMU_INTC_START_START)[-1:],ltoa(FIELD_IC_TMU_INTC_START_TRIG_DETERMINE)[-1:],ltoa(FIELD_IC_TMU_INTC_START_TRIGGER)[-1:])]

################################################################################
#
class IC_TMU_INTC_STATUS:

    @staticmethod
    def description():
        return ['%24s%28s%27s' % ('IC_TMU_INTC_STATUS_BUSY', 'IC_TMU_INTC_STATUS_OVERFLOW', 'IC_TMU_INTC_STATUS_MEASURE'),'%24s%28s%27s' % ('-----------------------', '---------------------------', '--------------------------')]

    @staticmethod
    def decode(IC_TMU_INTC_STATUS):

        FIELD_IC_TMU_INTC_STATUS_BUSY = (IC_TMU_INTC_STATUS & DMD.DPIN96_IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY) >> DMD.DPIN96_IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY_OFFSET
        FIELD_IC_TMU_INTC_STATUS_OVERFLOW = (IC_TMU_INTC_STATUS & DMD.DPIN96_IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW) >> DMD.DPIN96_IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW_OFFSET
        FIELD_IC_TMU_INTC_STATUS_MEASURE = (IC_TMU_INTC_STATUS & DMD.DPIN96_IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE) >> DMD.DPIN96_IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE_OFFSET

        return ['%24s%28s%27s' % (ltoa(FIELD_IC_TMU_INTC_STATUS_BUSY)[-1:],ltoa(FIELD_IC_TMU_INTC_STATUS_OVERFLOW)[-1:],ltoa(FIELD_IC_TMU_INTC_STATUS_MEASURE)[-1:])]

################################################################################
#
class IC_TMU_INTC_VALUE:

    @staticmethod
    def description():
        return ['%18s' % ('IC_TMU_INTC_VALUE',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_TMU_INTC_VALUE):

        FIELD_IC_TMU_INTC_VALUE = (IC_TMU_INTC_VALUE & DMD.DPIN96_IC.IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE) >> DMD.DPIN96_IC.IC_TMU_INTC_VALUE_IC_TMU_INTC_VALUE_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_TMU_INTC_VALUE)[-8:])]

################################################################################
#
class IC_TMU_SEL_A:

    @staticmethod
    def description():
        return ['%13s' % ('IC_TMU_SEL_A',),'%13s' % ('------------',)]

    @staticmethod
    def decode(IC_TMU_SEL_A):

        FIELD_IC_TMU_SEL_A = (IC_TMU_SEL_A & DMD.DPIN96_IC.IC_TMU_SEL_A_IC_TMU_SEL_A) >> DMD.DPIN96_IC.IC_TMU_SEL_A_IC_TMU_SEL_A_OFFSET

        return ['%13s' % (ltoa(FIELD_IC_TMU_SEL_A)[-8:])]

################################################################################
#
class IC_TMU_SEL_B:

    @staticmethod
    def description():
        return ['%13s' % ('IC_TMU_SEL_B',),'%13s' % ('------------',)]

    @staticmethod
    def decode(IC_TMU_SEL_B):

        FIELD_IC_TMU_SEL_B = (IC_TMU_SEL_B & DMD.DPIN96_IC.IC_TMU_SEL_B_IC_TMU_SEL_B) >> DMD.DPIN96_IC.IC_TMU_SEL_B_IC_TMU_SEL_B_OFFSET

        return ['%13s' % (ltoa(FIELD_IC_TMU_SEL_B)[-8:])]

################################################################################
#
class IC_TSSR_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('IC_TSSR_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(IC_TSSR_CSR):

        FIELD_IC_TSSR_CSR = (IC_TSSR_CSR & DMD.DPIN96_IC_32MEG.IC_TSSR_CSR_IC_TSSR_CSR) >> DMD.DPIN96_IC_32MEG.IC_TSSR_CSR_IC_TSSR_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_IC_TSSR_CSR)[-8:])]

################################################################################
#
class IC_TSSR_FSET_MAP:

    @staticmethod
    def description():
        return ['%17s' % ('IC_TSSR_FSET_MAP',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(IC_TSSR_FSET_MAP):

        FIELD_IC_TSSR_FSET_MAP = (IC_TSSR_FSET_MAP & DMD.DPIN96_IC_32MEG.IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP) >> DMD.DPIN96_IC_32MEG.IC_TSSR_FSET_MAP_IC_TSSR_FSET_MAP_OFFSET

        return ['%17s' % (ltoa(FIELD_IC_TSSR_FSET_MAP)[-8:])]

################################################################################
#
class IC_TSSR_MEMORY_SIZE:

    @staticmethod
    def description():
        return ['%20s' % ('IC_TSSR_MEMORY_SIZE',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(IC_TSSR_MEMORY_SIZE):

        FIELD_IC_TSSR_MEMORY_SIZE = (IC_TSSR_MEMORY_SIZE & DMD.DPIN96_IC_32MEG.IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE) >> DMD.DPIN96_IC_32MEG.IC_TSSR_MEMORY_SIZE_IC_TSSR_MEMORY_SIZE_OFFSET

        return ['%20s' % (ltoa(FIELD_IC_TSSR_MEMORY_SIZE)[-8:])]

################################################################################
#
class IC_TSSR_TSET_MAP:

    @staticmethod
    def description():
        return ['%17s' % ('IC_TSSR_TSET_MAP',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(IC_TSSR_TSET_MAP):

        FIELD_IC_TSSR_TSET_MAP = (IC_TSSR_TSET_MAP & DMD.DPIN96_IC_32MEG.IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP) >> DMD.DPIN96_IC_32MEG.IC_TSSR_TSET_MAP_IC_TSSR_TSET_MAP_OFFSET

        return ['%17s' % (ltoa(FIELD_IC_TSSR_TSET_MAP)[-8:])]

################################################################################
#
class IC_VMC0_EVENT_IO_CTRL:

    @staticmethod
    def description():
        return ['%22s' % ('IC_VMC0_EVENT_IO_CTRL',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(IC_VMC0_EVENT_IO_CTRL):

        FIELD_IC_VMC0_EVENT_IO_CTRL = (IC_VMC0_EVENT_IO_CTRL & DMD.DPIN96_IC.IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL) >> DMD.DPIN96_IC.IC_VMC0_EVENT_IO_CTRL_IC_VMC0_EVENT_IO_CTRL_OFFSET

        return ['%22s' % (ltoa(FIELD_IC_VMC0_EVENT_IO_CTRL)[-8:])]

################################################################################
#
class IC_VMC0_EVENT_IO_CTRL_1:

    @staticmethod
    def description():
        return ['%24s' % ('IC_VMC0_EVENT_IO_CTRL_1',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(IC_VMC0_EVENT_IO_CTRL_1):

        FIELD_IC_VMC0_EVENT_IO_CTRL_1 = (IC_VMC0_EVENT_IO_CTRL_1 & DMD.DPIN96_IC.IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1) >> DMD.DPIN96_IC.IC_VMC0_EVENT_IO_CTRL_1_IC_VMC0_EVENT_IO_CTRL_1_OFFSET

        return ['%24s' % (ltoa(FIELD_IC_VMC0_EVENT_IO_CTRL_1)[-8:])]

################################################################################
#
class IC_VMC1_EVENT_IO_CTRL:

    @staticmethod
    def description():
        return ['%22s' % ('IC_VMC1_EVENT_IO_CTRL',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(IC_VMC1_EVENT_IO_CTRL):

        FIELD_IC_VMC1_EVENT_IO_CTRL = (IC_VMC1_EVENT_IO_CTRL & DMD.DPIN96_IC.IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL) >> DMD.DPIN96_IC.IC_VMC1_EVENT_IO_CTRL_IC_VMC1_EVENT_IO_CTRL_OFFSET

        return ['%22s' % (ltoa(FIELD_IC_VMC1_EVENT_IO_CTRL)[-8:])]

################################################################################
#
class IC_VMC1_EVENT_IO_CTRL_1:

    @staticmethod
    def description():
        return ['%24s' % ('IC_VMC1_EVENT_IO_CTRL_1',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(IC_VMC1_EVENT_IO_CTRL_1):

        FIELD_IC_VMC1_EVENT_IO_CTRL_1 = (IC_VMC1_EVENT_IO_CTRL_1 & DMD.DPIN96_IC.IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1) >> DMD.DPIN96_IC.IC_VMC1_EVENT_IO_CTRL_1_IC_VMC1_EVENT_IO_CTRL_1_OFFSET

        return ['%24s' % (ltoa(FIELD_IC_VMC1_EVENT_IO_CTRL_1)[-8:])]

################################################################################
#
class IC_VPM_XFER_CONTROL:

    @staticmethod
    def description():
        return ['%20s' % ('IC_VPM_XFER_CONTROL',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(IC_VPM_XFER_CONTROL):

        FIELD_IC_VPM_XFER_CONTROL = (IC_VPM_XFER_CONTROL & DMD.DPIN96_IC.IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL) >> DMD.DPIN96_IC.IC_VPM_XFER_CONTROL_IC_VPM_XFER_CONTROL_OFFSET

        return ['%20s' % (ltoa(FIELD_IC_VPM_XFER_CONTROL)[-1:])]

################################################################################
#
class IC_VPM_XFER_DEST0:

    @staticmethod
    def description():
        return ['%18s' % ('IC_VPM_XFER_DEST0',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_VPM_XFER_DEST0):

        FIELD_IC_VPM_XFER_DEST0 = (IC_VPM_XFER_DEST0 & DMD.DPIN96_IC.IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0) >> DMD.DPIN96_IC.IC_VPM_XFER_DEST0_IC_VPM_XFER_DEST0_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_VPM_XFER_DEST0)[-6:])]

################################################################################
#
class IC_VPM_XFER_DEST1:

    @staticmethod
    def description():
        return ['%18s' % ('IC_VPM_XFER_DEST1',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(IC_VPM_XFER_DEST1):

        FIELD_IC_VPM_XFER_DEST1 = (IC_VPM_XFER_DEST1 & DMD.DPIN96_IC.IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1) >> DMD.DPIN96_IC.IC_VPM_XFER_DEST1_IC_VPM_XFER_DEST1_OFFSET

        return ['%18s' % (ltoa(FIELD_IC_VPM_XFER_DEST1)[-6:])]

################################################################################
#
class IC_VP_MAP_RAM:

    @staticmethod
    def description():
        return ['%14s' % ('IC_VP_MAP_RAM',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(IC_VP_MAP_RAM):

        FIELD_IC_VP_MAP_RAM = (IC_VP_MAP_RAM & DMD.DPIN96_IC.IC_VP_MAP_RAM_IC_VP_MAP_RAM) >> DMD.DPIN96_IC.IC_VP_MAP_RAM_IC_VP_MAP_RAM_OFFSET

        return ['%14s' % (ltoa(FIELD_IC_VP_MAP_RAM)[-6:])]

################################################################################
#
class IC_VP_MAP_RAM1:

    @staticmethod
    def description():
        return ['%15s' % ('IC_VP_MAP_RAM1',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(IC_VP_MAP_RAM1):

        FIELD_IC_VP_MAP_RAM1 = (IC_VP_MAP_RAM1 & DMD.DPIN96_IC.IC_VP_MAP_RAM1_IC_VP_MAP_RAM1) >> DMD.DPIN96_IC.IC_VP_MAP_RAM1_IC_VP_MAP_RAM1_OFFSET

        return ['%15s' % (ltoa(FIELD_IC_VP_MAP_RAM1)[-6:])]

################################################################################
#
class IC_VP_MAP_RAM2:

    @staticmethod
    def description():
        return ['%15s' % ('IC_VP_MAP_RAM2',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(IC_VP_MAP_RAM2):

        FIELD_IC_VP_MAP_RAM2 = (IC_VP_MAP_RAM2 & DMD.DPIN96_IC.IC_VP_MAP_RAM2_IC_VP_MAP_RAM2) >> DMD.DPIN96_IC.IC_VP_MAP_RAM2_IC_VP_MAP_RAM2_OFFSET

        return ['%15s' % (ltoa(FIELD_IC_VP_MAP_RAM2)[-6:])]

################################################################################
#
class IC_VP_MAP_RAM3:

    @staticmethod
    def description():
        return ['%15s' % ('IC_VP_MAP_RAM3',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(IC_VP_MAP_RAM3):

        FIELD_IC_VP_MAP_RAM3 = (IC_VP_MAP_RAM3 & DMD.DPIN96_IC.IC_VP_MAP_RAM3_IC_VP_MAP_RAM3) >> DMD.DPIN96_IC.IC_VP_MAP_RAM3_IC_VP_MAP_RAM3_OFFSET

        return ['%15s' % (ltoa(FIELD_IC_VP_MAP_RAM3)[-6:])]

################################################################################
#
class OM_CH_REG:

    @staticmethod
    def description():
        return ['%10s' % ('OM_CH_REG',),'%10s' % ('---------',)]

    @staticmethod
    def decode(OM_CH_REG):

        FIELD_OM_CH_REG = (OM_CH_REG & DMD.DPIN96_OMNI.OM_CH_REG_OM_CH_REG) >> DMD.DPIN96_OMNI.OM_CH_REG_OM_CH_REG_OFFSET

        return ['%10s' % (ltoa(FIELD_OM_CH_REG)[-4:])]

################################################################################
#
class OM_DUM:

    @staticmethod
    def description():
        return ['%9s' % ('OM_DUM',),'%9s' % ('--------',)]

    @staticmethod
    def decode(OM_DUM):

        FIELD_OM_DUM = (OM_DUM & DMD.DPIN96_OMNI.OM_DUM_OM_DUM) >> DMD.DPIN96_OMNI.OM_DUM_OM_DUM_OFFSET

        return ['%9s' % (ltoa(FIELD_OM_DUM)[-8:])]

################################################################################
#
class OM_INV_RD:

    @staticmethod
    def description():
        return ['%10s' % ('OM_INV_RD',),'%10s' % ('---------',)]

    @staticmethod
    def decode(OM_INV_RD):

        FIELD_OM_INV_RD = (OM_INV_RD & DMD.DPIN96_OMNI.OM_INV_RD_OM_INV_RD) >> DMD.DPIN96_OMNI.OM_INV_RD_OM_INV_RD_OFFSET

        return ['%10s' % (ltoa(FIELD_OM_INV_RD)[-1:])]

################################################################################
#
class OM_PG_STOP:

    @staticmethod
    def description():
        return ['%11s' % ('OM_PG_STOP',),'%11s' % ('----------',)]

    @staticmethod
    def decode(OM_PG_STOP):

        FIELD_OM_PG_STOP = (OM_PG_STOP & DMD.DPIN96_OMNI.OM_PG_STOP_OM_PG_STOP) >> DMD.DPIN96_OMNI.OM_PG_STOP_OM_PG_STOP_OFFSET

        return ['%11s' % (ltoa(FIELD_OM_PG_STOP)[-1:])]

################################################################################
#
class OM_PG_STRT:

    @staticmethod
    def description():
        return ['%11s' % ('OM_PG_STRT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(OM_PG_STRT):

        FIELD_OM_PG_STRT = (OM_PG_STRT & DMD.DPIN96_OMNI.OM_PG_STRT_OM_PG_STRT) >> DMD.DPIN96_OMNI.OM_PG_STRT_OM_PG_STRT_OFFSET

        return ['%11s' % (ltoa(FIELD_OM_PG_STRT)[-1:])]

################################################################################
#
class OM_VP_RAM0:

    @staticmethod
    def description():
        return ['%11s' % ('OM_VP_RAM0',),'%11s' % ('----------',)]

    @staticmethod
    def decode(OM_VP_RAM0):

        FIELD_OM_VP_RAM0 = (OM_VP_RAM0 & DMD.DPIN96_OMNI.OM_VP_RAM0_OM_VP_RAM0) >> DMD.DPIN96_OMNI.OM_VP_RAM0_OM_VP_RAM0_OFFSET

        return ['%11s' % (ltoa(FIELD_OM_VP_RAM0)[-6:])]

################################################################################
#
class OM_VP_RAM1:

    @staticmethod
    def description():
        return ['%15s%13s%13s' % ('OM_VP_CHAN_MSB', 'OM_VP_UTIL_A', 'OM_VP_UTIL_B'),'%15s%13s%13s' % ('--------------', '------------', '------------')]

    @staticmethod
    def decode(OM_VP_RAM1):

        FIELD_OM_VP_CHAN_MSB = (OM_VP_RAM1 & DMD.DPIN96_OMNI.OM_VP_RAM1_OM_VP_CHAN_MSB) >> DMD.DPIN96_OMNI.OM_VP_RAM1_OM_VP_CHAN_MSB_OFFSET
        FIELD_OM_VP_UTIL_A = (OM_VP_RAM1 & DMD.DPIN96_OMNI.OM_VP_RAM1_OM_VP_UTIL_A) >> DMD.DPIN96_OMNI.OM_VP_RAM1_OM_VP_UTIL_A_OFFSET
        FIELD_OM_VP_UTIL_B = (OM_VP_RAM1 & DMD.DPIN96_OMNI.OM_VP_RAM1_OM_VP_UTIL_B) >> DMD.DPIN96_OMNI.OM_VP_RAM1_OM_VP_UTIL_B_OFFSET

        return ['%15s%13s%13s' % (ltoa(FIELD_OM_VP_CHAN_MSB)[-6:],ltoa(FIELD_OM_VP_UTIL_A)[-1:],ltoa(FIELD_OM_VP_UTIL_B)[-1:])]

################################################################################
#
class PE_CENT_MNTR:

    @staticmethod
    def description():
        return ['%10s%11s' % ('PE_MON_OE', 'PE_SEL_MON'),'%10s%11s' % ('---------', '----------')]

    @staticmethod
    def decode(PE_CENT_MNTR):

        FIELD_PE_MON_OE = (PE_CENT_MNTR & DMD.DPIN96_IC.PE_CENT_MNTR_PE_MON_OE) >> DMD.DPIN96_IC.PE_CENT_MNTR_PE_MON_OE_OFFSET
        FIELD_PE_SEL_MON = (PE_CENT_MNTR & DMD.DPIN96_IC.PE_CENT_MNTR_PE_SEL_MON) >> DMD.DPIN96_IC.PE_CENT_MNTR_PE_SEL_MON_OFFSET

        return ['%10s%11s' % (ltoa(FIELD_PE_MON_OE)[-1:],ltoa(FIELD_PE_SEL_MON)[-1:])]

################################################################################
#
class PE_COMP_A_DSK:

    @staticmethod
    def description():
        return ['%13s%17s%13s%17s' % ('PE_COMP_A_FD', 'PE_SEL_COMP_A_FD', 'PE_COMP_A_CD', 'PE_SEL_COMP_A_CD'),'%13s%17s%13s%17s' % ('------------', '----------------', '------------', '----------------')]

    @staticmethod
    def decode(PE_COMP_A_DSK):

        FIELD_PE_COMP_A_FD = (PE_COMP_A_DSK & DMD.DPIN96_IC.PE_COMP_A_DSK_PE_COMP_A_FD) >> DMD.DPIN96_IC.PE_COMP_A_DSK_PE_COMP_A_FD_OFFSET
        FIELD_PE_SEL_COMP_A_FD = (PE_COMP_A_DSK & DMD.DPIN96_IC.PE_COMP_A_DSK_PE_SEL_COMP_A_FD) >> DMD.DPIN96_IC.PE_COMP_A_DSK_PE_SEL_COMP_A_FD_OFFSET
        FIELD_PE_COMP_A_CD = (PE_COMP_A_DSK & DMD.DPIN96_IC.PE_COMP_A_DSK_PE_COMP_A_CD) >> DMD.DPIN96_IC.PE_COMP_A_DSK_PE_COMP_A_CD_OFFSET
        FIELD_PE_SEL_COMP_A_CD = (PE_COMP_A_DSK & DMD.DPIN96_IC.PE_COMP_A_DSK_PE_SEL_COMP_A_CD) >> DMD.DPIN96_IC.PE_COMP_A_DSK_PE_SEL_COMP_A_CD_OFFSET

        return ['%13s%17s%13s%17s' % (ltoa(FIELD_PE_COMP_A_FD)[-2:],ltoa(FIELD_PE_SEL_COMP_A_FD)[-1:],ltoa(FIELD_PE_COMP_A_CD)[-2:],ltoa(FIELD_PE_SEL_COMP_A_CD)[-1:])]

################################################################################
#
class PE_COMP_A_FEAD:

    @staticmethod
    def description():
        return ['%15s%19s' % ('PE_COMP_A_FFEA', 'PE_SEL_COMP_A_FFEA'),'%15s%19s' % ('--------------', '------------------')]

    @staticmethod
    def decode(PE_COMP_A_FEAD):

        FIELD_PE_COMP_A_FFEA = (PE_COMP_A_FEAD & DMD.DPIN96_IC.PE_COMP_A_FEAD_PE_COMP_A_FFEA) >> DMD.DPIN96_IC.PE_COMP_A_FEAD_PE_COMP_A_FFEA_OFFSET
        FIELD_PE_SEL_COMP_A_FFEA = (PE_COMP_A_FEAD & DMD.DPIN96_IC.PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA) >> DMD.DPIN96_IC.PE_COMP_A_FEAD_PE_SEL_COMP_A_FFEA_OFFSET

        return ['%15s%19s' % (ltoa(FIELD_PE_COMP_A_FFEA)[-2:],ltoa(FIELD_PE_SEL_COMP_A_FFEA)[-1:])]

################################################################################
#
class PE_COMP_B_DSK:

    @staticmethod
    def description():
        return ['%13s%17s%13s%17s' % ('PE_COMP_B_FD', 'PE_SEL_COMP_B_FD', 'PE_COMP_B_CD', 'PE_SEL_COMP_B_CD'),'%13s%17s%13s%17s' % ('------------', '----------------', '------------', '----------------')]

    @staticmethod
    def decode(PE_COMP_B_DSK):

        FIELD_PE_COMP_B_FD = (PE_COMP_B_DSK & DMD.DPIN96_IC.PE_COMP_B_DSK_PE_COMP_B_FD) >> DMD.DPIN96_IC.PE_COMP_B_DSK_PE_COMP_B_FD_OFFSET
        FIELD_PE_SEL_COMP_B_FD = (PE_COMP_B_DSK & DMD.DPIN96_IC.PE_COMP_B_DSK_PE_SEL_COMP_B_FD) >> DMD.DPIN96_IC.PE_COMP_B_DSK_PE_SEL_COMP_B_FD_OFFSET
        FIELD_PE_COMP_B_CD = (PE_COMP_B_DSK & DMD.DPIN96_IC.PE_COMP_B_DSK_PE_COMP_B_CD) >> DMD.DPIN96_IC.PE_COMP_B_DSK_PE_COMP_B_CD_OFFSET
        FIELD_PE_SEL_COMP_B_CD = (PE_COMP_B_DSK & DMD.DPIN96_IC.PE_COMP_B_DSK_PE_SEL_COMP_B_CD) >> DMD.DPIN96_IC.PE_COMP_B_DSK_PE_SEL_COMP_B_CD_OFFSET

        return ['%13s%17s%13s%17s' % (ltoa(FIELD_PE_COMP_B_FD)[-2:],ltoa(FIELD_PE_SEL_COMP_B_FD)[-1:],ltoa(FIELD_PE_COMP_B_CD)[-2:],ltoa(FIELD_PE_SEL_COMP_B_CD)[-1:])]

################################################################################
#
class PE_COMP_B_FEAD:

    @staticmethod
    def description():
        return ['%15s%19s' % ('PE_COMP_B_FFEA', 'PE_SEL_COMP_B_FFEA'),'%15s%19s' % ('--------------', '------------------')]

    @staticmethod
    def decode(PE_COMP_B_FEAD):

        FIELD_PE_COMP_B_FFEA = (PE_COMP_B_FEAD & DMD.DPIN96_IC.PE_COMP_B_FEAD_PE_COMP_B_FFEA) >> DMD.DPIN96_IC.PE_COMP_B_FEAD_PE_COMP_B_FFEA_OFFSET
        FIELD_PE_SEL_COMP_B_FFEA = (PE_COMP_B_FEAD & DMD.DPIN96_IC.PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA) >> DMD.DPIN96_IC.PE_COMP_B_FEAD_PE_SEL_COMP_B_FFEA_OFFSET

        return ['%15s%19s' % (ltoa(FIELD_PE_COMP_B_FFEA)[-2:],ltoa(FIELD_PE_SEL_COMP_B_FFEA)[-1:])]

################################################################################
#
class PE_COMP_CFG:

    @staticmethod
    def description():
        return ['%15s%19s%16s%12s%11s' % ('PE_COMP_SEL_MU', 'PE_COMP_SEL_CH_MUX', 'PE_SEL_CPU_COMP', 'PE_CPU_COMP', 'PE_COMP_BP'),'%15s%19s%16s%12s%11s' % ('--------------', '------------------', '---------------', '-----------', '----------')]

    @staticmethod
    def decode(PE_COMP_CFG):

        FIELD_PE_COMP_SEL_MU = (PE_COMP_CFG & DMD.DPIN96_IC.PE_COMP_CFG_PE_COMP_SEL_MU) >> DMD.DPIN96_IC.PE_COMP_CFG_PE_COMP_SEL_MU_OFFSET
        FIELD_PE_COMP_SEL_CH_MUX = (PE_COMP_CFG & DMD.DPIN96_IC.PE_COMP_CFG_PE_COMP_SEL_CH_MUX) >> DMD.DPIN96_IC.PE_COMP_CFG_PE_COMP_SEL_CH_MUX_OFFSET
        FIELD_PE_SEL_CPU_COMP = (PE_COMP_CFG & DMD.DPIN96_IC.PE_COMP_CFG_PE_SEL_CPU_COMP) >> DMD.DPIN96_IC.PE_COMP_CFG_PE_SEL_CPU_COMP_OFFSET
        FIELD_PE_CPU_COMP = (PE_COMP_CFG & DMD.DPIN96_IC.PE_COMP_CFG_PE_CPU_COMP) >> DMD.DPIN96_IC.PE_COMP_CFG_PE_CPU_COMP_OFFSET
        FIELD_PE_COMP_BP = (PE_COMP_CFG & DMD.DPIN96_IC.PE_COMP_CFG_PE_COMP_BP) >> DMD.DPIN96_IC.PE_COMP_CFG_PE_COMP_BP_OFFSET

        return ['%15s%19s%16s%12s%11s' % (ltoa(FIELD_PE_COMP_SEL_MU)[-1:],ltoa(FIELD_PE_COMP_SEL_CH_MUX)[-1:],ltoa(FIELD_PE_SEL_CPU_COMP)[-1:],ltoa(FIELD_PE_CPU_COMP)[-1:],ltoa(FIELD_PE_COMP_BP)[-1:])]

################################################################################
#
class PE_COMP_DIAG:

    @staticmethod
    def description():
        return ['%12s%13s%13s' % ('PE_RING_OSC', 'PE_CPU_PULSE', 'PE_SEL_MU_RT'),'%12s%13s%13s' % ('-----------', '------------', '------------')]

    @staticmethod
    def decode(PE_COMP_DIAG):

        FIELD_PE_RING_OSC = (PE_COMP_DIAG & DMD.DPIN96_IC.PE_COMP_DIAG_PE_RING_OSC) >> DMD.DPIN96_IC.PE_COMP_DIAG_PE_RING_OSC_OFFSET
        FIELD_PE_CPU_PULSE = (PE_COMP_DIAG & DMD.DPIN96_IC.PE_COMP_DIAG_PE_CPU_PULSE) >> DMD.DPIN96_IC.PE_COMP_DIAG_PE_CPU_PULSE_OFFSET
        FIELD_PE_SEL_MU_RT = (PE_COMP_DIAG & DMD.DPIN96_IC.PE_COMP_DIAG_PE_SEL_MU_RT) >> DMD.DPIN96_IC.PE_COMP_DIAG_PE_SEL_MU_RT_OFFSET

        return ['%12s%13s%13s' % (ltoa(FIELD_PE_RING_OSC)[-2:],ltoa(FIELD_PE_CPU_PULSE)[-1:],ltoa(FIELD_PE_SEL_MU_RT)[-1:])]

################################################################################
#
class PE_CPU_FORCE:

    @staticmethod
    def description():
        return ['%9s%10s%10s' % ('PE_CPU_D', 'PE_CPU_EN', 'PE_CPU_SV'),'%9s%10s%10s' % ('--------', '---------', '---------')]

    @staticmethod
    def decode(PE_CPU_FORCE):

        FIELD_PE_CPU_D = (PE_CPU_FORCE & DMD.DPIN96_IC.PE_CPU_FORCE_PE_CPU_D) >> DMD.DPIN96_IC.PE_CPU_FORCE_PE_CPU_D_OFFSET
        FIELD_PE_CPU_EN = (PE_CPU_FORCE & DMD.DPIN96_IC.PE_CPU_FORCE_PE_CPU_EN) >> DMD.DPIN96_IC.PE_CPU_FORCE_PE_CPU_EN_OFFSET
        FIELD_PE_CPU_SV = (PE_CPU_FORCE & DMD.DPIN96_IC.PE_CPU_FORCE_PE_CPU_SV) >> DMD.DPIN96_IC.PE_CPU_FORCE_PE_CPU_SV_OFFSET

        return ['%9s%10s%10s' % (ltoa(FIELD_PE_CPU_D)[-1:],ltoa(FIELD_PE_CPU_EN)[-1:],ltoa(FIELD_PE_CPU_SV)[-1:])]

################################################################################
#
class PE_DIE_ID:

    @staticmethod
    def description():
        return ['%10s' % ('PE_DIE_ID',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PE_DIE_ID):

        FIELD_PE_DIE_ID = (PE_DIE_ID & DMD.DPIN96_IC.PE_DIE_ID_PE_DIE_ID) >> DMD.DPIN96_IC.PE_DIE_ID_PE_DIE_ID_OFFSET

        return ['%10s' % (ltoa(FIELD_PE_DIE_ID)[-4:])]

################################################################################
#
class PE_DRV_CFG:

    @staticmethod
    def description():
        return ['%9s%13s%15s%12s%13s%7s' % ('PE_SEL_D', 'PE_SEL_SV_EN', 'PE_FAST_HIZ_EN', 'PE_HIZ_OVRD', 'PE_SEL_EN_OR', 'PE_XOR'),'%9s%13s%15s%12s%13s%7s' % ('--------', '------------', '--------------', '-----------', '------------', '------')]

    @staticmethod
    def decode(PE_DRV_CFG):

        FIELD_PE_SEL_D = (PE_DRV_CFG & DMD.DPIN96_IC.PE_DRV_CFG_PE_SEL_D) >> DMD.DPIN96_IC.PE_DRV_CFG_PE_SEL_D_OFFSET
        FIELD_PE_SEL_SV_EN = (PE_DRV_CFG & DMD.DPIN96_IC.PE_DRV_CFG_PE_SEL_SV_EN) >> DMD.DPIN96_IC.PE_DRV_CFG_PE_SEL_SV_EN_OFFSET
        FIELD_PE_FAST_HIZ_EN = (PE_DRV_CFG & DMD.DPIN96_IC.PE_DRV_CFG_PE_FAST_HIZ_EN) >> DMD.DPIN96_IC.PE_DRV_CFG_PE_FAST_HIZ_EN_OFFSET
        FIELD_PE_HIZ_OVRD = (PE_DRV_CFG & DMD.DPIN96_IC.PE_DRV_CFG_PE_HIZ_OVRD) >> DMD.DPIN96_IC.PE_DRV_CFG_PE_HIZ_OVRD_OFFSET
        FIELD_PE_SEL_EN_OR = (PE_DRV_CFG & DMD.DPIN96_IC.PE_DRV_CFG_PE_SEL_EN_OR) >> DMD.DPIN96_IC.PE_DRV_CFG_PE_SEL_EN_OR_OFFSET
        FIELD_PE_XOR = (PE_DRV_CFG & DMD.DPIN96_IC.PE_DRV_CFG_PE_XOR) >> DMD.DPIN96_IC.PE_DRV_CFG_PE_XOR_OFFSET

        return ['%9s%13s%15s%12s%13s%7s' % (ltoa(FIELD_PE_SEL_D)[-1:],ltoa(FIELD_PE_SEL_SV_EN)[-1:],ltoa(FIELD_PE_FAST_HIZ_EN)[-1:],ltoa(FIELD_PE_HIZ_OVRD)[-1:],ltoa(FIELD_PE_SEL_EN_OR)[-1:],ltoa(FIELD_PE_XOR)[-1:])]

################################################################################
#
class PE_DRV_CNTL:

    @staticmethod
    def description():
        return ['%16s%17s%17s%10s%9s%10s%10s' % ('PE_SEL_RT_D_CPU', 'PE_SEL_RT_EN_CPU', 'PE_SEL_RT_SV_CPU', 'PE_DR_MOD', 'PE_HLD_D', 'PE_HLD_EN', 'PE_HLD_SV'),'%16s%17s%17s%10s%9s%10s%10s' % ('---------------', '----------------', '----------------', '---------', '--------', '---------', '---------')]

    @staticmethod
    def decode(PE_DRV_CNTL):

        FIELD_PE_SEL_RT_D_CPU = (PE_DRV_CNTL & DMD.DPIN96_IC.PE_DRV_CNTL_PE_SEL_RT_D_CPU) >> DMD.DPIN96_IC.PE_DRV_CNTL_PE_SEL_RT_D_CPU_OFFSET
        FIELD_PE_SEL_RT_EN_CPU = (PE_DRV_CNTL & DMD.DPIN96_IC.PE_DRV_CNTL_PE_SEL_RT_EN_CPU) >> DMD.DPIN96_IC.PE_DRV_CNTL_PE_SEL_RT_EN_CPU_OFFSET
        FIELD_PE_SEL_RT_SV_CPU = (PE_DRV_CNTL & DMD.DPIN96_IC.PE_DRV_CNTL_PE_SEL_RT_SV_CPU) >> DMD.DPIN96_IC.PE_DRV_CNTL_PE_SEL_RT_SV_CPU_OFFSET
        FIELD_PE_DR_MOD = (PE_DRV_CNTL & DMD.DPIN96_IC.PE_DRV_CNTL_PE_DR_MOD) >> DMD.DPIN96_IC.PE_DRV_CNTL_PE_DR_MOD_OFFSET
        FIELD_PE_HLD_D = (PE_DRV_CNTL & DMD.DPIN96_IC.PE_DRV_CNTL_PE_HLD_D) >> DMD.DPIN96_IC.PE_DRV_CNTL_PE_HLD_D_OFFSET
        FIELD_PE_HLD_EN = (PE_DRV_CNTL & DMD.DPIN96_IC.PE_DRV_CNTL_PE_HLD_EN) >> DMD.DPIN96_IC.PE_DRV_CNTL_PE_HLD_EN_OFFSET
        FIELD_PE_HLD_SV = (PE_DRV_CNTL & DMD.DPIN96_IC.PE_DRV_CNTL_PE_HLD_SV) >> DMD.DPIN96_IC.PE_DRV_CNTL_PE_HLD_SV_OFFSET

        return ['%16s%17s%17s%10s%9s%10s%10s' % (ltoa(FIELD_PE_SEL_RT_D_CPU)[-1:],ltoa(FIELD_PE_SEL_RT_EN_CPU)[-1:],ltoa(FIELD_PE_SEL_RT_SV_CPU)[-1:],ltoa(FIELD_PE_DR_MOD)[-1:],ltoa(FIELD_PE_HLD_D)[-1:],ltoa(FIELD_PE_HLD_EN)[-1:],ltoa(FIELD_PE_HLD_SV)[-1:])]

################################################################################
#
class PE_DRV_DIN_T:

    @staticmethod
    def description():
        return ['%7s%8s%9s%10s' % ('PE_D_Z', 'PE_EN_Z', 'SEL_D_BP', 'SEL_EN_BP'),'%7s%8s%9s%10s' % ('------', '-------', '--------', '---------')]

    @staticmethod
    def decode(PE_DRV_DIN_T):

        FIELD_PE_D_Z = (PE_DRV_DIN_T & DMD.DPIN96_IC.PE_DRV_DIN_T_PE_D_Z) >> DMD.DPIN96_IC.PE_DRV_DIN_T_PE_D_Z_OFFSET
        FIELD_PE_EN_Z = (PE_DRV_DIN_T & DMD.DPIN96_IC.PE_DRV_DIN_T_PE_EN_Z) >> DMD.DPIN96_IC.PE_DRV_DIN_T_PE_EN_Z_OFFSET
        FIELD_SEL_D_BP = (PE_DRV_DIN_T & DMD.DPIN96_IC.PE_DRV_DIN_T_SEL_D_BP) >> DMD.DPIN96_IC.PE_DRV_DIN_T_SEL_D_BP_OFFSET
        FIELD_SEL_EN_BP = (PE_DRV_DIN_T & DMD.DPIN96_IC.PE_DRV_DIN_T_SEL_EN_BP) >> DMD.DPIN96_IC.PE_DRV_DIN_T_SEL_EN_BP_OFFSET

        return ['%7s%8s%9s%10s' % (ltoa(FIELD_PE_D_Z)[-1:],ltoa(FIELD_PE_EN_Z)[-1:],ltoa(FIELD_SEL_D_BP)[-1:],ltoa(FIELD_SEL_EN_BP)[-1:])]

################################################################################
#
class PE_DRV_DOUT_T:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('PE_RO_DVL', 'PE_RO_DVH', 'PE_RO_VTT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(PE_DRV_DOUT_T):

        FIELD_PE_RO_DVL = (PE_DRV_DOUT_T & DMD.DPIN96_IC.PE_DRV_DOUT_T_PE_RO_DVL) >> DMD.DPIN96_IC.PE_DRV_DOUT_T_PE_RO_DVL_OFFSET
        FIELD_PE_RO_DVH = (PE_DRV_DOUT_T & DMD.DPIN96_IC.PE_DRV_DOUT_T_PE_RO_DVH) >> DMD.DPIN96_IC.PE_DRV_DOUT_T_PE_RO_DVH_OFFSET
        FIELD_PE_RO_VTT = (PE_DRV_DOUT_T & DMD.DPIN96_IC.PE_DRV_DOUT_T_PE_RO_VTT) >> DMD.DPIN96_IC.PE_DRV_DOUT_T_PE_RO_VTT_OFFSET

        return ['%10s%10s%10s' % (ltoa(FIELD_PE_RO_DVL)[-2:],ltoa(FIELD_PE_RO_DVH)[-2:],ltoa(FIELD_PE_RO_VTT)[-2:])]

################################################################################
#
class PE_D_DSK:

    @staticmethod
    def description():
        return ['%8s%12s%8s%12s' % ('PE_D_FD', 'PE_SEL_D_FD', 'PE_D_CD', 'PE_SEL_D_CD'),'%8s%12s%8s%12s' % ('-------', '-----------', '-------', '-----------')]

    @staticmethod
    def decode(PE_D_DSK):

        FIELD_PE_D_FD = (PE_D_DSK & DMD.DPIN96_IC.PE_D_DSK_PE_D_FD) >> DMD.DPIN96_IC.PE_D_DSK_PE_D_FD_OFFSET
        FIELD_PE_SEL_D_FD = (PE_D_DSK & DMD.DPIN96_IC.PE_D_DSK_PE_SEL_D_FD) >> DMD.DPIN96_IC.PE_D_DSK_PE_SEL_D_FD_OFFSET
        FIELD_PE_D_CD = (PE_D_DSK & DMD.DPIN96_IC.PE_D_DSK_PE_D_CD) >> DMD.DPIN96_IC.PE_D_DSK_PE_D_CD_OFFSET
        FIELD_PE_SEL_D_CD = (PE_D_DSK & DMD.DPIN96_IC.PE_D_DSK_PE_SEL_D_CD) >> DMD.DPIN96_IC.PE_D_DSK_PE_SEL_D_CD_OFFSET

        return ['%8s%12s%8s%12s' % (ltoa(FIELD_PE_D_FD)[-2:],ltoa(FIELD_PE_SEL_D_FD)[-1:],ltoa(FIELD_PE_D_CD)[-2:],ltoa(FIELD_PE_SEL_D_CD)[-1:])]

################################################################################
#
class PE_D_FEAD:

    @staticmethod
    def description():
        return ['%10s%14s%10s%14s' % ('PE_D_FFEA', 'PE_SEL_D_FFEA', 'PE_D_CFEA', 'PE_SEL_D_CFEA'),'%10s%14s%10s%14s' % ('---------', '-------------', '---------', '-------------')]

    @staticmethod
    def decode(PE_D_FEAD):

        FIELD_PE_D_FFEA = (PE_D_FEAD & DMD.DPIN96_IC.PE_D_FEAD_PE_D_FFEA) >> DMD.DPIN96_IC.PE_D_FEAD_PE_D_FFEA_OFFSET
        FIELD_PE_SEL_D_FFEA = (PE_D_FEAD & DMD.DPIN96_IC.PE_D_FEAD_PE_SEL_D_FFEA) >> DMD.DPIN96_IC.PE_D_FEAD_PE_SEL_D_FFEA_OFFSET
        FIELD_PE_D_CFEA = (PE_D_FEAD & DMD.DPIN96_IC.PE_D_FEAD_PE_D_CFEA) >> DMD.DPIN96_IC.PE_D_FEAD_PE_D_CFEA_OFFSET
        FIELD_PE_SEL_D_CFEA = (PE_D_FEAD & DMD.DPIN96_IC.PE_D_FEAD_PE_SEL_D_CFEA) >> DMD.DPIN96_IC.PE_D_FEAD_PE_SEL_D_CFEA_OFFSET

        return ['%10s%14s%10s%14s' % (ltoa(FIELD_PE_D_FFEA)[-2:],ltoa(FIELD_PE_SEL_D_FFEA)[-1:],ltoa(FIELD_PE_D_CFEA)[-2:],ltoa(FIELD_PE_SEL_D_CFEA)[-1:])]

################################################################################
#
class PE_EN_DSK:

    @staticmethod
    def description():
        return ['%9s%13s%9s%13s' % ('PE_EN_FD', 'PE_SEL_EN_FD', 'PE_EN_CD', 'PE_SEL_EN_CD'),'%9s%13s%9s%13s' % ('--------', '------------', '--------', '------------')]

    @staticmethod
    def decode(PE_EN_DSK):

        FIELD_PE_EN_FD = (PE_EN_DSK & DMD.DPIN96_IC.PE_EN_DSK_PE_EN_FD) >> DMD.DPIN96_IC.PE_EN_DSK_PE_EN_FD_OFFSET
        FIELD_PE_SEL_EN_FD = (PE_EN_DSK & DMD.DPIN96_IC.PE_EN_DSK_PE_SEL_EN_FD) >> DMD.DPIN96_IC.PE_EN_DSK_PE_SEL_EN_FD_OFFSET
        FIELD_PE_EN_CD = (PE_EN_DSK & DMD.DPIN96_IC.PE_EN_DSK_PE_EN_CD) >> DMD.DPIN96_IC.PE_EN_DSK_PE_EN_CD_OFFSET
        FIELD_PE_SEL_EN_CD = (PE_EN_DSK & DMD.DPIN96_IC.PE_EN_DSK_PE_SEL_EN_CD) >> DMD.DPIN96_IC.PE_EN_DSK_PE_SEL_EN_CD_OFFSET

        return ['%9s%13s%9s%13s' % (ltoa(FIELD_PE_EN_FD)[-2:],ltoa(FIELD_PE_SEL_EN_FD)[-1:],ltoa(FIELD_PE_EN_CD)[-2:],ltoa(FIELD_PE_SEL_EN_CD)[-1:])]

################################################################################
#
class PE_EN_FEAD:

    @staticmethod
    def description():
        return ['%11s%15s%11s%15s' % ('PE_EN_FFEA', 'PE_SEL_EN_FFEA', 'PE_EN_CFEA', 'PE_SEL_EN_CFEA'),'%11s%15s%11s%15s' % ('----------', '--------------', '----------', '--------------')]

    @staticmethod
    def decode(PE_EN_FEAD):

        FIELD_PE_EN_FFEA = (PE_EN_FEAD & DMD.DPIN96_IC.PE_EN_FEAD_PE_EN_FFEA) >> DMD.DPIN96_IC.PE_EN_FEAD_PE_EN_FFEA_OFFSET
        FIELD_PE_SEL_EN_FFEA = (PE_EN_FEAD & DMD.DPIN96_IC.PE_EN_FEAD_PE_SEL_EN_FFEA) >> DMD.DPIN96_IC.PE_EN_FEAD_PE_SEL_EN_FFEA_OFFSET
        FIELD_PE_EN_CFEA = (PE_EN_FEAD & DMD.DPIN96_IC.PE_EN_FEAD_PE_EN_CFEA) >> DMD.DPIN96_IC.PE_EN_FEAD_PE_EN_CFEA_OFFSET
        FIELD_PE_SEL_EN_CFEA = (PE_EN_FEAD & DMD.DPIN96_IC.PE_EN_FEAD_PE_SEL_EN_CFEA) >> DMD.DPIN96_IC.PE_EN_FEAD_PE_SEL_EN_CFEA_OFFSET

        return ['%11s%15s%11s%15s' % (ltoa(FIELD_PE_EN_FFEA)[-2:],ltoa(FIELD_PE_SEL_EN_FFEA)[-1:],ltoa(FIELD_PE_EN_CFEA)[-2:],ltoa(FIELD_PE_SEL_EN_CFEA)[-1:])]

################################################################################
#
class PE_GN_CVA:

    @staticmethod
    def description():
        return ['%10s' % ('PE_GN_CVA',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PE_GN_CVA):

        FIELD_PE_GN_CVA = (PE_GN_CVA & DMD.DPIN96_IC.PE_GN_CVA_PE_GN_CVA) >> DMD.DPIN96_IC.PE_GN_CVA_PE_GN_CVA_OFFSET

        return ['%10s' % (ltoa(FIELD_PE_GN_CVA)[-4:])]

################################################################################
#
class PE_GN_CVA_PPMU:

    @staticmethod
    def description():
        return ['%15s' % ('PE_GN_CVA_PPMU',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_GN_CVA_PPMU):

        FIELD_PE_GN_CVA_PPMU = (PE_GN_CVA_PPMU & DMD.DPIN96_IC.PE_GN_CVA_PPMU_PE_GN_CVA_PPMU) >> DMD.DPIN96_IC.PE_GN_CVA_PPMU_PE_GN_CVA_PPMU_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_GN_CVA_PPMU)[-4:])]

################################################################################
#
class PE_GN_CVB:

    @staticmethod
    def description():
        return ['%10s' % ('PE_GN_CVB',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PE_GN_CVB):

        FIELD_PE_GN_CVB = (PE_GN_CVB & DMD.DPIN96_IC.PE_GN_CVB_PE_GN_CVB) >> DMD.DPIN96_IC.PE_GN_CVB_PE_GN_CVB_OFFSET

        return ['%10s' % (ltoa(FIELD_PE_GN_CVB)[-4:])]

################################################################################
#
class PE_GN_CVB_PPMU:

    @staticmethod
    def description():
        return ['%15s' % ('PE_GN_CVB_PPMU',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_GN_CVB_PPMU):

        FIELD_PE_GN_CVB_PPMU = (PE_GN_CVB_PPMU & DMD.DPIN96_IC.PE_GN_CVB_PPMU_PE_GN_CVB_PPMU) >> DMD.DPIN96_IC.PE_GN_CVB_PPMU_PE_GN_CVB_PPMU_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_GN_CVB_PPMU)[-4:])]

################################################################################
#
class PE_GN_DAC_CFG0:

    @staticmethod
    def description():
        return ['%15s' % ('PE_GN_DAC_CFG0',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_GN_DAC_CFG0):

        FIELD_PE_GN_DAC_CFG0 = (PE_GN_DAC_CFG0 & DMD.DPIN96_IC.PE_GN_DAC_CFG0_PE_GN_DAC_CFG0) >> DMD.DPIN96_IC.PE_GN_DAC_CFG0_PE_GN_DAC_CFG0_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_GN_DAC_CFG0)[-4:])]

################################################################################
#
class PE_GN_DAC_CFG1:

    @staticmethod
    def description():
        return ['%15s' % ('PE_GN_DAC_CFG1',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_GN_DAC_CFG1):

        FIELD_PE_GN_DAC_CFG1 = (PE_GN_DAC_CFG1 & DMD.DPIN96_IC.PE_GN_DAC_CFG1_PE_GN_DAC_CFG1) >> DMD.DPIN96_IC.PE_GN_DAC_CFG1_PE_GN_DAC_CFG1_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_GN_DAC_CFG1)[-4:])]

################################################################################
#
class PE_GN_DVH:

    @staticmethod
    def description():
        return ['%10s' % ('PE_GN_DVH',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PE_GN_DVH):

        FIELD_PE_GN_DVH = (PE_GN_DVH & DMD.DPIN96_IC.PE_GN_DVH_PE_GN_DVH) >> DMD.DPIN96_IC.PE_GN_DVH_PE_GN_DVH_OFFSET

        return ['%10s' % (ltoa(FIELD_PE_GN_DVH)[-4:])]

################################################################################
#
class PE_GN_DVL:

    @staticmethod
    def description():
        return ['%10s' % ('PE_GN_DVL',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PE_GN_DVL):

        FIELD_PE_GN_DVL = (PE_GN_DVL & DMD.DPIN96_IC.PE_GN_DVL_PE_GN_DVL) >> DMD.DPIN96_IC.PE_GN_DVL_PE_GN_DVL_OFFSET

        return ['%10s' % (ltoa(FIELD_PE_GN_DVL)[-4:])]

################################################################################
#
class PE_GN_VTT:

    @staticmethod
    def description():
        return ['%10s' % ('PE_GN_VTT',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PE_GN_VTT):

        FIELD_PE_GN_VTT = (PE_GN_VTT & DMD.DPIN96_IC.PE_GN_VTT_PE_GN_VTT) >> DMD.DPIN96_IC.PE_GN_VTT_PE_GN_VTT_OFFSET

        return ['%10s' % (ltoa(FIELD_PE_GN_VTT)[-4:])]

################################################################################
#
class PE_GN_V_CL_HI:

    @staticmethod
    def description():
        return ['%14s' % ('PE_GN_V_CL_HI',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PE_GN_V_CL_HI):

        FIELD_PE_GN_V_CL_HI = (PE_GN_V_CL_HI & DMD.DPIN96_IC.PE_GN_V_CL_HI_PE_GN_V_CL_HI) >> DMD.DPIN96_IC.PE_GN_V_CL_HI_PE_GN_V_CL_HI_OFFSET

        return ['%14s' % (ltoa(FIELD_PE_GN_V_CL_HI)[-4:])]

################################################################################
#
class PE_GN_V_CL_LO:

    @staticmethod
    def description():
        return ['%14s' % ('PE_GN_V_CL_LO',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PE_GN_V_CL_LO):

        FIELD_PE_GN_V_CL_LO = (PE_GN_V_CL_LO & DMD.DPIN96_IC.PE_GN_V_CL_LO_PE_GN_V_CL_LO) >> DMD.DPIN96_IC.PE_GN_V_CL_LO_PE_GN_V_CL_LO_OFFSET

        return ['%14s' % (ltoa(FIELD_PE_GN_V_CL_LO)[-4:])]

################################################################################
#
class PE_GN_V_FI:

    @staticmethod
    def description():
        return ['%11s' % ('PE_GN_V_FI',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_GN_V_FI):

        FIELD_PE_GN_V_FI = (PE_GN_V_FI & DMD.DPIN96_IC.PE_GN_V_FI_PE_GN_V_FI) >> DMD.DPIN96_IC.PE_GN_V_FI_PE_GN_V_FI_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_GN_V_FI)[-4:])]

################################################################################
#
class PE_GN_V_FV:

    @staticmethod
    def description():
        return ['%11s' % ('PE_GN_V_FV',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_GN_V_FV):

        FIELD_PE_GN_V_FV = (PE_GN_V_FV & DMD.DPIN96_IC.PE_GN_V_FV_PE_GN_V_FV) >> DMD.DPIN96_IC.PE_GN_V_FV_PE_GN_V_FV_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_GN_V_FV)[-4:])]

################################################################################
#
class PE_LOOP_EN:

    @staticmethod
    def description():
        return ['%11s' % ('PE_LOOP_EN',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_LOOP_EN):

        FIELD_PE_LOOP_EN = (PE_LOOP_EN & DMD.DPIN96_IC.PE_LOOP_EN_PE_LOOP_EN) >> DMD.DPIN96_IC.PE_LOOP_EN_PE_LOOP_EN_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_LOOP_EN)[-1:])]

################################################################################
#
class PE_LVL_CVA:

    @staticmethod
    def description():
        return ['%11s' % ('PE_LVL_CVA',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_LVL_CVA):

        FIELD_PE_LVL_CVA = (PE_LVL_CVA & DMD.DPIN96_IC.PE_LVL_CVA_PE_LVL_CVA) >> DMD.DPIN96_IC.PE_LVL_CVA_PE_LVL_CVA_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_LVL_CVA)[-4:])]

################################################################################
#
class PE_LVL_CVA_PPMU:

    @staticmethod
    def description():
        return ['%16s' % ('PE_LVL_CVA_PPMU',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_LVL_CVA_PPMU):

        FIELD_PE_LVL_CVA_PPMU = (PE_LVL_CVA_PPMU & DMD.DPIN96_IC.PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU) >> DMD.DPIN96_IC.PE_LVL_CVA_PPMU_PE_LVL_CVA_PPMU_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_LVL_CVA_PPMU)[-4:])]

################################################################################
#
class PE_LVL_CVB:

    @staticmethod
    def description():
        return ['%11s' % ('PE_LVL_CVB',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_LVL_CVB):

        FIELD_PE_LVL_CVB = (PE_LVL_CVB & DMD.DPIN96_IC.PE_LVL_CVB_PE_LVL_CVB) >> DMD.DPIN96_IC.PE_LVL_CVB_PE_LVL_CVB_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_LVL_CVB)[-4:])]

################################################################################
#
class PE_LVL_CVB_PPMU:

    @staticmethod
    def description():
        return ['%16s' % ('PE_LVL_CVB_PPMU',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_LVL_CVB_PPMU):

        FIELD_PE_LVL_CVB_PPMU = (PE_LVL_CVB_PPMU & DMD.DPIN96_IC.PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU) >> DMD.DPIN96_IC.PE_LVL_CVB_PPMU_PE_LVL_CVB_PPMU_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_LVL_CVB_PPMU)[-4:])]

################################################################################
#
class PE_LVL_DAC_CFG0:

    @staticmethod
    def description():
        return ['%16s' % ('PE_LVL_DAC_CFG0',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_LVL_DAC_CFG0):

        FIELD_PE_LVL_DAC_CFG0 = (PE_LVL_DAC_CFG0 & DMD.DPIN96_IC.PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0) >> DMD.DPIN96_IC.PE_LVL_DAC_CFG0_PE_LVL_DAC_CFG0_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_LVL_DAC_CFG0)[-4:])]

################################################################################
#
class PE_LVL_DAC_CFG1:

    @staticmethod
    def description():
        return ['%16s' % ('PE_LVL_DAC_CFG1',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_LVL_DAC_CFG1):

        FIELD_PE_LVL_DAC_CFG1 = (PE_LVL_DAC_CFG1 & DMD.DPIN96_IC.PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1) >> DMD.DPIN96_IC.PE_LVL_DAC_CFG1_PE_LVL_DAC_CFG1_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_LVL_DAC_CFG1)[-4:])]

################################################################################
#
class PE_LVL_DVH:

    @staticmethod
    def description():
        return ['%11s' % ('PE_LVL_DVH',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_LVL_DVH):

        FIELD_PE_LVL_DVH = (PE_LVL_DVH & DMD.DPIN96_IC.PE_LVL_DVH_PE_LVL_DVH) >> DMD.DPIN96_IC.PE_LVL_DVH_PE_LVL_DVH_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_LVL_DVH)[-4:])]

################################################################################
#
class PE_LVL_DVL:

    @staticmethod
    def description():
        return ['%11s' % ('PE_LVL_DVL',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_LVL_DVL):

        FIELD_PE_LVL_DVL = (PE_LVL_DVL & DMD.DPIN96_IC.PE_LVL_DVL_PE_LVL_DVL) >> DMD.DPIN96_IC.PE_LVL_DVL_PE_LVL_DVL_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_LVL_DVL)[-4:])]

################################################################################
#
class PE_LVL_VTT:

    @staticmethod
    def description():
        return ['%11s' % ('PE_LVL_VTT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_LVL_VTT):

        FIELD_PE_LVL_VTT = (PE_LVL_VTT & DMD.DPIN96_IC.PE_LVL_VTT_PE_LVL_VTT) >> DMD.DPIN96_IC.PE_LVL_VTT_PE_LVL_VTT_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_LVL_VTT)[-4:])]

################################################################################
#
class PE_LVL_V_CL_HI:

    @staticmethod
    def description():
        return ['%15s' % ('PE_LVL_V_CL_HI',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_LVL_V_CL_HI):

        FIELD_PE_LVL_V_CL_HI = (PE_LVL_V_CL_HI & DMD.DPIN96_IC.PE_LVL_V_CL_HI_PE_LVL_V_CL_HI) >> DMD.DPIN96_IC.PE_LVL_V_CL_HI_PE_LVL_V_CL_HI_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_LVL_V_CL_HI)[-4:])]

################################################################################
#
class PE_LVL_V_CL_LO:

    @staticmethod
    def description():
        return ['%15s' % ('PE_LVL_V_CL_LO',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_LVL_V_CL_LO):

        FIELD_PE_LVL_V_CL_LO = (PE_LVL_V_CL_LO & DMD.DPIN96_IC.PE_LVL_V_CL_LO_PE_LVL_V_CL_LO) >> DMD.DPIN96_IC.PE_LVL_V_CL_LO_PE_LVL_V_CL_LO_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_LVL_V_CL_LO)[-4:])]

################################################################################
#
class PE_LVL_V_FI:

    @staticmethod
    def description():
        return ['%12s' % ('PE_LVL_V_FI',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PE_LVL_V_FI):

        FIELD_PE_LVL_V_FI = (PE_LVL_V_FI & DMD.DPIN96_IC.PE_LVL_V_FI_PE_LVL_V_FI) >> DMD.DPIN96_IC.PE_LVL_V_FI_PE_LVL_V_FI_OFFSET

        return ['%12s' % (ltoa(FIELD_PE_LVL_V_FI)[-4:])]

################################################################################
#
class PE_LVL_V_FV:

    @staticmethod
    def description():
        return ['%12s' % ('PE_LVL_V_FV',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PE_LVL_V_FV):

        FIELD_PE_LVL_V_FV = (PE_LVL_V_FV & DMD.DPIN96_IC.PE_LVL_V_FV_PE_LVL_V_FV) >> DMD.DPIN96_IC.PE_LVL_V_FV_PE_LVL_V_FV_OFFSET

        return ['%12s' % (ltoa(FIELD_PE_LVL_V_FV)[-4:])]

################################################################################
#
class PE_MID_DAC_CAL:

    @staticmethod
    def description():
        return ['%15s' % ('PE_MID_DAC_CAL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_MID_DAC_CAL):

        FIELD_PE_MID_DAC_CAL = (PE_MID_DAC_CAL & DMD.DPIN96_IC.PE_MID_DAC_CAL_PE_MID_DAC_CAL) >> DMD.DPIN96_IC.PE_MID_DAC_CAL_PE_MID_DAC_CAL_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_MID_DAC_CAL)[-4:])]

################################################################################
#
class PE_OFS_CVA:

    @staticmethod
    def description():
        return ['%11s' % ('PE_OFS_CVA',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_OFS_CVA):

        FIELD_PE_OFS_CVA = (PE_OFS_CVA & DMD.DPIN96_IC.PE_OFS_CVA_PE_OFS_CVA) >> DMD.DPIN96_IC.PE_OFS_CVA_PE_OFS_CVA_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_OFS_CVA)[-4:])]

################################################################################
#
class PE_OFS_CVA_PPMU:

    @staticmethod
    def description():
        return ['%16s' % ('PE_OFS_CVA_PPMU',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_OFS_CVA_PPMU):

        FIELD_PE_OFS_CVA_PPMU = (PE_OFS_CVA_PPMU & DMD.DPIN96_IC.PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU) >> DMD.DPIN96_IC.PE_OFS_CVA_PPMU_PE_OFS_CVA_PPMU_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_OFS_CVA_PPMU)[-4:])]

################################################################################
#
class PE_OFS_CVB:

    @staticmethod
    def description():
        return ['%11s' % ('PE_OFS_CVB',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_OFS_CVB):

        FIELD_PE_OFS_CVB = (PE_OFS_CVB & DMD.DPIN96_IC.PE_OFS_CVB_PE_OFS_CVB) >> DMD.DPIN96_IC.PE_OFS_CVB_PE_OFS_CVB_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_OFS_CVB)[-4:])]

################################################################################
#
class PE_OFS_CVB_PPMU:

    @staticmethod
    def description():
        return ['%16s' % ('PE_OFS_CVB_PPMU',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_OFS_CVB_PPMU):

        FIELD_PE_OFS_CVB_PPMU = (PE_OFS_CVB_PPMU & DMD.DPIN96_IC.PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU) >> DMD.DPIN96_IC.PE_OFS_CVB_PPMU_PE_OFS_CVB_PPMU_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_OFS_CVB_PPMU)[-4:])]

################################################################################
#
class PE_OFS_DAC_CFG0:

    @staticmethod
    def description():
        return ['%16s' % ('PE_OFS_DAC_CFG0',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_OFS_DAC_CFG0):

        FIELD_PE_OFS_DAC_CFG0 = (PE_OFS_DAC_CFG0 & DMD.DPIN96_IC.PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0) >> DMD.DPIN96_IC.PE_OFS_DAC_CFG0_PE_OFS_DAC_CFG0_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_OFS_DAC_CFG0)[-4:])]

################################################################################
#
class PE_OFS_DAC_CFG1:

    @staticmethod
    def description():
        return ['%16s' % ('PE_OFS_DAC_CFG1',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PE_OFS_DAC_CFG1):

        FIELD_PE_OFS_DAC_CFG1 = (PE_OFS_DAC_CFG1 & DMD.DPIN96_IC.PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1) >> DMD.DPIN96_IC.PE_OFS_DAC_CFG1_PE_OFS_DAC_CFG1_OFFSET

        return ['%16s' % (ltoa(FIELD_PE_OFS_DAC_CFG1)[-4:])]

################################################################################
#
class PE_OFS_DVH:

    @staticmethod
    def description():
        return ['%11s' % ('PE_OFS_DVH',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_OFS_DVH):

        FIELD_PE_OFS_DVH = (PE_OFS_DVH & DMD.DPIN96_IC.PE_OFS_DVH_PE_OFS_DVH) >> DMD.DPIN96_IC.PE_OFS_DVH_PE_OFS_DVH_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_OFS_DVH)[-4:])]

################################################################################
#
class PE_OFS_DVL:

    @staticmethod
    def description():
        return ['%11s' % ('PE_OFS_DVL',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_OFS_DVL):

        FIELD_PE_OFS_DVL = (PE_OFS_DVL & DMD.DPIN96_IC.PE_OFS_DVL_PE_OFS_DVL) >> DMD.DPIN96_IC.PE_OFS_DVL_PE_OFS_DVL_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_OFS_DVL)[-4:])]

################################################################################
#
class PE_OFS_VTT:

    @staticmethod
    def description():
        return ['%11s' % ('PE_OFS_VTT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_OFS_VTT):

        FIELD_PE_OFS_VTT = (PE_OFS_VTT & DMD.DPIN96_IC.PE_OFS_VTT_PE_OFS_VTT) >> DMD.DPIN96_IC.PE_OFS_VTT_PE_OFS_VTT_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_OFS_VTT)[-4:])]

################################################################################
#
class PE_OFS_V_CL_HI:

    @staticmethod
    def description():
        return ['%15s' % ('PE_OFS_V_CL_HI',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_OFS_V_CL_HI):

        FIELD_PE_OFS_V_CL_HI = (PE_OFS_V_CL_HI & DMD.DPIN96_IC.PE_OFS_V_CL_HI_PE_OFS_V_CL_HI) >> DMD.DPIN96_IC.PE_OFS_V_CL_HI_PE_OFS_V_CL_HI_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_OFS_V_CL_HI)[-4:])]

################################################################################
#
class PE_OFS_V_CL_LO:

    @staticmethod
    def description():
        return ['%15s' % ('PE_OFS_V_CL_LO',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PE_OFS_V_CL_LO):

        FIELD_PE_OFS_V_CL_LO = (PE_OFS_V_CL_LO & DMD.DPIN96_IC.PE_OFS_V_CL_LO_PE_OFS_V_CL_LO) >> DMD.DPIN96_IC.PE_OFS_V_CL_LO_PE_OFS_V_CL_LO_OFFSET

        return ['%15s' % (ltoa(FIELD_PE_OFS_V_CL_LO)[-4:])]

################################################################################
#
class PE_OFS_V_FI:

    @staticmethod
    def description():
        return ['%12s' % ('PE_OFS_V_FI',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PE_OFS_V_FI):

        FIELD_PE_OFS_V_FI = (PE_OFS_V_FI & DMD.DPIN96_IC.PE_OFS_V_FI_PE_OFS_V_FI) >> DMD.DPIN96_IC.PE_OFS_V_FI_PE_OFS_V_FI_OFFSET

        return ['%12s' % (ltoa(FIELD_PE_OFS_V_FI)[-4:])]

################################################################################
#
class PE_OFS_V_FV:

    @staticmethod
    def description():
        return ['%12s' % ('PE_OFS_V_FV',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PE_OFS_V_FV):

        FIELD_PE_OFS_V_FV = (PE_OFS_V_FV & DMD.DPIN96_IC.PE_OFS_V_FV_PE_OFS_V_FV) >> DMD.DPIN96_IC.PE_OFS_V_FV_PE_OFS_V_FV_OFFSET

        return ['%12s' % (ltoa(FIELD_PE_OFS_V_FV)[-4:])]

################################################################################
#
class PE_PLL:

    @staticmethod
    def description():
        return ['%9s%10s%10s%11s' % ('PE_PLL_Z', 'PE_V_SWNG', 'PE_F_CLMP', 'PE_PLL_DIS'),'%9s%10s%10s%11s' % ('--------', '---------', '---------', '----------')]

    @staticmethod
    def decode(PE_PLL):

        FIELD_PE_PLL_Z = (PE_PLL & DMD.DPIN96_IC.PE_PLL_PE_PLL_Z) >> DMD.DPIN96_IC.PE_PLL_PE_PLL_Z_OFFSET
        FIELD_PE_V_SWNG = (PE_PLL & DMD.DPIN96_IC.PE_PLL_PE_V_SWNG) >> DMD.DPIN96_IC.PE_PLL_PE_V_SWNG_OFFSET
        FIELD_PE_F_CLMP = (PE_PLL & DMD.DPIN96_IC.PE_PLL_PE_F_CLMP) >> DMD.DPIN96_IC.PE_PLL_PE_F_CLMP_OFFSET
        FIELD_PE_PLL_DIS = (PE_PLL & DMD.DPIN96_IC.PE_PLL_PE_PLL_DIS) >> DMD.DPIN96_IC.PE_PLL_PE_PLL_DIS_OFFSET

        return ['%9s%10s%10s%11s' % (ltoa(FIELD_PE_PLL_Z)[-1:],ltoa(FIELD_PE_V_SWNG)[-1:],ltoa(FIELD_PE_F_CLMP)[-1:],ltoa(FIELD_PE_PLL_DIS)[-1:])]

################################################################################
#
class PE_PPMU_CFG:

    @staticmethod
    def description():
        return ['%9s%9s%13s%15s%15s%9s%11s' % ('PE_FI_FV', 'PE_MI_MV', 'PE_PPMU_LOOP', 'PE_PPMU_SEL_MU', 'PE_PPMU_SEL_MV', 'PE_CL_EN', 'PE_PPMU_EN'),'%9s%9s%13s%15s%15s%9s%11s' % ('--------', '--------', '------------', '--------------', '--------------', '--------', '----------')]

    @staticmethod
    def decode(PE_PPMU_CFG):

        FIELD_PE_FI_FV = (PE_PPMU_CFG & DMD.DPIN96_IC.PE_PPMU_CFG_PE_FI_FV) >> DMD.DPIN96_IC.PE_PPMU_CFG_PE_FI_FV_OFFSET
        FIELD_PE_MI_MV = (PE_PPMU_CFG & DMD.DPIN96_IC.PE_PPMU_CFG_PE_MI_MV) >> DMD.DPIN96_IC.PE_PPMU_CFG_PE_MI_MV_OFFSET
        FIELD_PE_PPMU_LOOP = (PE_PPMU_CFG & DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_LOOP) >> DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_LOOP_OFFSET
        FIELD_PE_PPMU_SEL_MU = (PE_PPMU_CFG & DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_SEL_MU) >> DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_SEL_MU_OFFSET
        FIELD_PE_PPMU_SEL_MV = (PE_PPMU_CFG & DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_SEL_MV) >> DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_SEL_MV_OFFSET
        FIELD_PE_CL_EN = (PE_PPMU_CFG & DMD.DPIN96_IC.PE_PPMU_CFG_PE_CL_EN) >> DMD.DPIN96_IC.PE_PPMU_CFG_PE_CL_EN_OFFSET
        FIELD_PE_PPMU_EN = (PE_PPMU_CFG & DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_EN) >> DMD.DPIN96_IC.PE_PPMU_CFG_PE_PPMU_EN_OFFSET

        return ['%9s%9s%13s%15s%15s%9s%11s' % (ltoa(FIELD_PE_FI_FV)[-1:],ltoa(FIELD_PE_MI_MV)[-1:],ltoa(FIELD_PE_PPMU_LOOP)[-1:],ltoa(FIELD_PE_PPMU_SEL_MU)[-1:],ltoa(FIELD_PE_PPMU_SEL_MV)[-1:],ltoa(FIELD_PE_CL_EN)[-1:],ltoa(FIELD_PE_PPMU_EN)[-1:])]

################################################################################
#
class PE_PPMU_DIAG:

    @staticmethod
    def description():
        return ['%8s%12s' % ('MU_DIAG', 'SEL_MU_DIAG'),'%8s%12s' % ('-------', '-----------')]

    @staticmethod
    def decode(PE_PPMU_DIAG):

        FIELD_MU_DIAG = (PE_PPMU_DIAG & DMD.DPIN96_IC.PE_PPMU_DIAG_MU_DIAG) >> DMD.DPIN96_IC.PE_PPMU_DIAG_MU_DIAG_OFFSET
        FIELD_SEL_MU_DIAG = (PE_PPMU_DIAG & DMD.DPIN96_IC.PE_PPMU_DIAG_SEL_MU_DIAG) >> DMD.DPIN96_IC.PE_PPMU_DIAG_SEL_MU_DIAG_OFFSET

        return ['%8s%12s' % (ltoa(FIELD_MU_DIAG)[-2:],ltoa(FIELD_SEL_MU_DIAG)[-1:])]

################################################################################
#
class PE_PPMU_EXT_F_S:

    @staticmethod
    def description():
        return ['%9s%13s%14s%12s' % ('EN_EXT_F', 'EN_EXT_SENSE', 'SEL_EXT_SENSE', 'SEL_EXT_DAC'),'%9s%13s%14s%12s' % ('--------', '------------', '-------------', '-----------')]

    @staticmethod
    def decode(PE_PPMU_EXT_F_S):

        FIELD_EN_EXT_F = (PE_PPMU_EXT_F_S & DMD.DPIN96_IC.PE_PPMU_EXT_F_S_EN_EXT_F) >> DMD.DPIN96_IC.PE_PPMU_EXT_F_S_EN_EXT_F_OFFSET
        FIELD_EN_EXT_SENSE = (PE_PPMU_EXT_F_S & DMD.DPIN96_IC.PE_PPMU_EXT_F_S_EN_EXT_SENSE) >> DMD.DPIN96_IC.PE_PPMU_EXT_F_S_EN_EXT_SENSE_OFFSET
        FIELD_SEL_EXT_SENSE = (PE_PPMU_EXT_F_S & DMD.DPIN96_IC.PE_PPMU_EXT_F_S_SEL_EXT_SENSE) >> DMD.DPIN96_IC.PE_PPMU_EXT_F_S_SEL_EXT_SENSE_OFFSET
        FIELD_SEL_EXT_DAC = (PE_PPMU_EXT_F_S & DMD.DPIN96_IC.PE_PPMU_EXT_F_S_SEL_EXT_DAC) >> DMD.DPIN96_IC.PE_PPMU_EXT_F_S_SEL_EXT_DAC_OFFSET

        return ['%9s%13s%14s%12s' % (ltoa(FIELD_EN_EXT_F)[-1:],ltoa(FIELD_EN_EXT_SENSE)[-1:],ltoa(FIELD_SEL_EXT_SENSE)[-1:],ltoa(FIELD_SEL_EXT_DAC)[-1:])]

################################################################################
#
class PE_PPMU_IR:

    @staticmethod
    def description():
        return ['%11s' % ('PE_PPMU_IR',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PE_PPMU_IR):

        FIELD_PE_PPMU_IR = (PE_PPMU_IR & DMD.DPIN96_IC.PE_PPMU_IR_PE_PPMU_IR) >> DMD.DPIN96_IC.PE_PPMU_IR_PE_PPMU_IR_OFFSET

        return ['%11s' % (ltoa(FIELD_PE_PPMU_IR)[-3:])]

################################################################################
#
class PE_PPMU_VR:

    @staticmethod
    def description():
        return ['%7s%8s%6s%8s' % ('VR_DRV', 'VR_COMP', 'VR_FV', 'VR_PPMU'),'%7s%8s%6s%8s' % ('------', '-------', '-----', '-------')]

    @staticmethod
    def decode(PE_PPMU_VR):

        FIELD_VR_DRV = (PE_PPMU_VR & DMD.DPIN96_IC.PE_PPMU_VR_VR_DRV) >> DMD.DPIN96_IC.PE_PPMU_VR_VR_DRV_OFFSET
        FIELD_VR_COMP = (PE_PPMU_VR & DMD.DPIN96_IC.PE_PPMU_VR_VR_COMP) >> DMD.DPIN96_IC.PE_PPMU_VR_VR_COMP_OFFSET
        FIELD_VR_FV = (PE_PPMU_VR & DMD.DPIN96_IC.PE_PPMU_VR_VR_FV) >> DMD.DPIN96_IC.PE_PPMU_VR_VR_FV_OFFSET
        FIELD_VR_PPMU = (PE_PPMU_VR & DMD.DPIN96_IC.PE_PPMU_VR_VR_PPMU) >> DMD.DPIN96_IC.PE_PPMU_VR_VR_PPMU_OFFSET

        return ['%7s%8s%6s%8s' % (ltoa(FIELD_VR_DRV)[-1:],ltoa(FIELD_VR_COMP)[-1:],ltoa(FIELD_VR_FV)[-1:],ltoa(FIELD_VR_PPMU)[-1:])]

################################################################################
#
class PE_RST:

    @staticmethod
    def description():
        return ['%7s' % ('PE_RST',),'%7s' % ('------',)]

    @staticmethod
    def decode(PE_RST):

        FIELD_PE_RST = (PE_RST & DMD.DPIN96_IC.PE_RST_PE_RST) >> DMD.DPIN96_IC.PE_RST_PE_RST_OFFSET

        return ['%7s' % (ltoa(FIELD_PE_RST)[-4:])]

################################################################################
#
class PE_UPPER_DAC_CAL:

    @staticmethod
    def description():
        return ['%17s' % ('PE_UPPER_DAC_CAL',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PE_UPPER_DAC_CAL):

        FIELD_PE_UPPER_DAC_CAL = (PE_UPPER_DAC_CAL & DMD.DPIN96_IC.PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL) >> DMD.DPIN96_IC.PE_UPPER_DAC_CAL_PE_UPPER_DAC_CAL_OFFSET

        return ['%17s' % (ltoa(FIELD_PE_UPPER_DAC_CAL)[-4:])]

################################################################################
#
class PG_ANC_ACML_OVFL:

    @staticmethod
    def description():
        return ['%17s' % ('PG_ANC_ACML_OVFL',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_ANC_ACML_OVFL):

        FIELD_PG_ANC_ACML_OVFL = (PG_ANC_ACML_OVFL & DMD.DPIN96_OMNI.PG_ANC_ACML_OVFL_PG_ANC_ACML_OVFL) >> DMD.DPIN96_OMNI.PG_ANC_ACML_OVFL_PG_ANC_ACML_OVFL_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_ANC_ACML_OVFL)[-1:])]

################################################################################
#
class PG_ANC_ACML_RAM:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ANC_ACML_RAM',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ANC_ACML_RAM):

        FIELD_PG_ANC_ACML_RAM = (PG_ANC_ACML_RAM & DMD.DPIN96_OMNI.PG_ANC_ACML_RAM_PG_ANC_ACML_RAM) >> DMD.DPIN96_OMNI.PG_ANC_ACML_RAM_PG_ANC_ACML_RAM_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ANC_ACML_RAM)[-4:])]

################################################################################
#
class PG_ANC_ACML_RAM_ADDR:

    @staticmethod
    def description():
        return ['%21s' % ('PG_ANC_ACML_RAM_ADDR',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_ANC_ACML_RAM_ADDR):

        FIELD_PG_ANC_ACML_RAM_ADDR = (PG_ANC_ACML_RAM_ADDR & DMD.DPIN96_OMNI.PG_ANC_ACML_RAM_ADDR_PG_ANC_ACML_RAM_ADDR) >> DMD.DPIN96_OMNI.PG_ANC_ACML_RAM_ADDR_PG_ANC_ACML_RAM_ADDR_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_ANC_ACML_RAM_ADDR)[-3:])]

################################################################################
#
class PG_ANC_BSY_BACK_DEL:

    @staticmethod
    def description():
        return ['%20s' % ('PG_ANC_BSY_BACK_DEL',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_BACK_DEL):

        FIELD_PG_ANC_BSY_BACK_DEL = (PG_ANC_BSY_BACK_DEL & DMD.DPIN96_OMNI.PG_ANC_BSY_BACK_DEL_PG_ANC_BSY_BACK_DEL) >> DMD.DPIN96_OMNI.PG_ANC_BSY_BACK_DEL_PG_ANC_BSY_BACK_DEL_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_ANC_BSY_BACK_DEL)[-2:])]

################################################################################
#
class PG_ANC_BSY_BACK_OUT_DEL:

    @staticmethod
    def description():
        return ['%24s' % ('PG_ANC_BSY_BACK_OUT_DEL',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_BACK_OUT_DEL):

        FIELD_PG_ANC_BSY_BACK_OUT_DEL = (PG_ANC_BSY_BACK_OUT_DEL & DMD.DPIN96_OMNI.PG_ANC_BSY_BACK_OUT_DEL_PG_ANC_BSY_BACK_OUT_DEL) >> DMD.DPIN96_OMNI.PG_ANC_BSY_BACK_OUT_DEL_PG_ANC_BSY_BACK_OUT_DEL_OFFSET

        return ['%24s' % (ltoa(FIELD_PG_ANC_BSY_BACK_OUT_DEL)[-2:])]

################################################################################
#
class PG_ANC_BSY_CLCT:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ANC_BSY_CLCT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_CLCT):

        FIELD_PG_ANC_BSY_CLCT = (PG_ANC_BSY_CLCT & DMD.DPIN96_OMNI.PG_ANC_BSY_CLCT_PG_ANC_BSY_CLCT) >> DMD.DPIN96_OMNI.PG_ANC_BSY_CLCT_PG_ANC_BSY_CLCT_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ANC_BSY_CLCT)[-2:])]

################################################################################
#
class PG_ANC_BSY_DEL:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ANC_BSY_DEL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_DEL):

        FIELD_PG_ANC_BSY_DEL = (PG_ANC_BSY_DEL & DMD.DPIN96_OMNI.PG_ANC_BSY_DEL_PG_ANC_BSY_DEL) >> DMD.DPIN96_OMNI.PG_ANC_BSY_DEL_PG_ANC_BSY_DEL_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ANC_BSY_DEL)[-2:])]

################################################################################
#
class PG_ANC_BSY_END:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ANC_BSY_END',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_END):

        FIELD_PG_ANC_BSY_END = (PG_ANC_BSY_END & DMD.DPIN96_OMNI.PG_ANC_BSY_END_PG_ANC_BSY_END) >> DMD.DPIN96_OMNI.PG_ANC_BSY_END_PG_ANC_BSY_END_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ANC_BSY_END)[-1:])]

################################################################################
#
class PG_ANC_BSY_IN_BACK_REG:

    @staticmethod
    def description():
        return ['%23s' % ('PG_ANC_BSY_IN_BACK_REG',),'%23s' % ('----------------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_IN_BACK_REG):

        FIELD_PG_ANC_BSY_IN_BACK_REG = (PG_ANC_BSY_IN_BACK_REG & DMD.DPIN96_OMNI.PG_ANC_BSY_IN_BACK_REG_PG_ANC_BSY_IN_BACK_REG) >> DMD.DPIN96_OMNI.PG_ANC_BSY_IN_BACK_REG_PG_ANC_BSY_IN_BACK_REG_OFFSET

        return ['%23s' % (ltoa(FIELD_PG_ANC_BSY_IN_BACK_REG)[-1:])]

################################################################################
#
class PG_ANC_BSY_IN_DEL:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ANC_BSY_IN_DEL',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_IN_DEL):

        FIELD_PG_ANC_BSY_IN_DEL = (PG_ANC_BSY_IN_DEL & DMD.DPIN96_OMNI.PG_ANC_BSY_IN_DEL_PG_ANC_BSY_IN_DEL) >> DMD.DPIN96_OMNI.PG_ANC_BSY_IN_DEL_PG_ANC_BSY_IN_DEL_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ANC_BSY_IN_DEL)[-2:])]

################################################################################
#
class PG_ANC_BSY_OUT_REG:

    @staticmethod
    def description():
        return ['%19s' % ('PG_ANC_BSY_OUT_REG',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_OUT_REG):

        FIELD_PG_ANC_BSY_OUT_REG = (PG_ANC_BSY_OUT_REG & DMD.DPIN96_OMNI.PG_ANC_BSY_OUT_REG_PG_ANC_BSY_OUT_REG) >> DMD.DPIN96_OMNI.PG_ANC_BSY_OUT_REG_PG_ANC_BSY_OUT_REG_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_ANC_BSY_OUT_REG)[-1:])]

################################################################################
#
class PG_ANC_BSY_STRT:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ANC_BSY_STRT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ANC_BSY_STRT):

        FIELD_PG_ANC_BSY_STRT = (PG_ANC_BSY_STRT & DMD.DPIN96_OMNI.PG_ANC_BSY_STRT_PG_ANC_BSY_STRT) >> DMD.DPIN96_OMNI.PG_ANC_BSY_STRT_PG_ANC_BSY_STRT_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ANC_BSY_STRT)[-1:])]

################################################################################
#
class PG_ARM_ADD_M_CMP0:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_ADD_M_CMP0',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_ADD_M_CMP0):

        FIELD_PG_ARM_ADD_M_CMP0 = (PG_ARM_ADD_M_CMP0 & DMD.DPIN96_OMNI.PG_ARM_ADD_M_CMP0_PG_ARM_ADD_M_CMP0) >> DMD.DPIN96_OMNI.PG_ARM_ADD_M_CMP0_PG_ARM_ADD_M_CMP0_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_ADD_M_CMP0)[-8:])]

################################################################################
#
class PG_ARM_ADD_M_CMP1:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_ADD_M_CMP1',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_ADD_M_CMP1):

        FIELD_PG_ARM_ADD_M_CMP1 = (PG_ARM_ADD_M_CMP1 & DMD.DPIN96_OMNI.PG_ARM_ADD_M_CMP1_PG_ARM_ADD_M_CMP1) >> DMD.DPIN96_OMNI.PG_ARM_ADD_M_CMP1_PG_ARM_ADD_M_CMP1_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_ADD_M_CMP1)[-2:])]

################################################################################
#
class PG_ARM_ADD_M_EN:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ARM_ADD_M_EN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ARM_ADD_M_EN):

        FIELD_PG_ARM_ADD_M_EN = (PG_ARM_ADD_M_EN & DMD.DPIN96_OMNI.PG_ARM_ADD_M_EN_PG_ARM_ADD_M_EN) >> DMD.DPIN96_OMNI.PG_ARM_ADD_M_EN_PG_ARM_ADD_M_EN_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ARM_ADD_M_EN)[-1:])]

################################################################################
#
class PG_ARM_ADD_N_CMP0:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_ADD_N_CMP0',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_ADD_N_CMP0):

        FIELD_PG_ARM_ADD_N_CMP0 = (PG_ARM_ADD_N_CMP0 & DMD.DPIN96_OMNI.PG_ARM_ADD_N_CMP0_PG_ARM_ADD_N_CMP0) >> DMD.DPIN96_OMNI.PG_ARM_ADD_N_CMP0_PG_ARM_ADD_N_CMP0_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_ADD_N_CMP0)[-8:])]

################################################################################
#
class PG_ARM_ADD_N_CMP1:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_ADD_N_CMP1',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_ADD_N_CMP1):

        FIELD_PG_ARM_ADD_N_CMP1 = (PG_ARM_ADD_N_CMP1 & DMD.DPIN96_OMNI.PG_ARM_ADD_N_CMP1_PG_ARM_ADD_N_CMP1) >> DMD.DPIN96_OMNI.PG_ARM_ADD_N_CMP1_PG_ARM_ADD_N_CMP1_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_ADD_N_CMP1)[-2:])]

################################################################################
#
class PG_ARM_ADD_N_EN:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ARM_ADD_N_EN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ARM_ADD_N_EN):

        FIELD_PG_ARM_ADD_N_EN = (PG_ARM_ADD_N_EN & DMD.DPIN96_OMNI.PG_ARM_ADD_N_EN_PG_ARM_ADD_N_EN) >> DMD.DPIN96_OMNI.PG_ARM_ADD_N_EN_PG_ARM_ADD_N_EN_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ARM_ADD_N_EN)[-1:])]

################################################################################
#
class PG_ARM_CYC_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_CYC_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_CYC_CMP):

        FIELD_PG_ARM_CYC_CMP = (PG_ARM_CYC_CMP & DMD.DPIN96_OMNI.PG_ARM_CYC_CMP_PG_ARM_CYC_CMP) >> DMD.DPIN96_OMNI.PG_ARM_CYC_CMP_PG_ARM_CYC_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_CYC_CMP)[-8:])]

################################################################################
#
class PG_ARM_CYC_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_CYC_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_CYC_EN):

        FIELD_PG_ARM_CYC_EN = (PG_ARM_CYC_EN & DMD.DPIN96_OMNI.PG_ARM_CYC_EN_PG_ARM_CYC_EN) >> DMD.DPIN96_OMNI.PG_ARM_CYC_EN_PG_ARM_CYC_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_CYC_EN)[-1:])]

################################################################################
#
class PG_ARM_DAT_M_CMP0:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_DAT_M_CMP0',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_DAT_M_CMP0):

        FIELD_PG_ARM_DAT_M_CMP0 = (PG_ARM_DAT_M_CMP0 & DMD.DPIN96_OMNI.PG_ARM_DAT_M_CMP0_PG_ARM_DAT_M_CMP0) >> DMD.DPIN96_OMNI.PG_ARM_DAT_M_CMP0_PG_ARM_DAT_M_CMP0_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_DAT_M_CMP0)[-8:])]

################################################################################
#
class PG_ARM_DAT_M_CMP1:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_DAT_M_CMP1',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_DAT_M_CMP1):

        FIELD_PG_ARM_DAT_M_CMP1 = (PG_ARM_DAT_M_CMP1 & DMD.DPIN96_OMNI.PG_ARM_DAT_M_CMP1_PG_ARM_DAT_M_CMP1) >> DMD.DPIN96_OMNI.PG_ARM_DAT_M_CMP1_PG_ARM_DAT_M_CMP1_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_DAT_M_CMP1)[-1:])]

################################################################################
#
class PG_ARM_DAT_M_EN:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ARM_DAT_M_EN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ARM_DAT_M_EN):

        FIELD_PG_ARM_DAT_M_EN = (PG_ARM_DAT_M_EN & DMD.DPIN96_OMNI.PG_ARM_DAT_M_EN_PG_ARM_DAT_M_EN) >> DMD.DPIN96_OMNI.PG_ARM_DAT_M_EN_PG_ARM_DAT_M_EN_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ARM_DAT_M_EN)[-1:])]

################################################################################
#
class PG_ARM_DAT_N_CMP0:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_DAT_N_CMP0',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_DAT_N_CMP0):

        FIELD_PG_ARM_DAT_N_CMP0 = (PG_ARM_DAT_N_CMP0 & DMD.DPIN96_OMNI.PG_ARM_DAT_N_CMP0_PG_ARM_DAT_N_CMP0) >> DMD.DPIN96_OMNI.PG_ARM_DAT_N_CMP0_PG_ARM_DAT_N_CMP0_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_DAT_N_CMP0)[-8:])]

################################################################################
#
class PG_ARM_DAT_N_CMP1:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_DAT_N_CMP1',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_DAT_N_CMP1):

        FIELD_PG_ARM_DAT_N_CMP1 = (PG_ARM_DAT_N_CMP1 & DMD.DPIN96_OMNI.PG_ARM_DAT_N_CMP1_PG_ARM_DAT_N_CMP1) >> DMD.DPIN96_OMNI.PG_ARM_DAT_N_CMP1_PG_ARM_DAT_N_CMP1_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_DAT_N_CMP1)[-1:])]

################################################################################
#
class PG_ARM_DAT_N_EN:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ARM_DAT_N_EN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ARM_DAT_N_EN):

        FIELD_PG_ARM_DAT_N_EN = (PG_ARM_DAT_N_EN & DMD.DPIN96_OMNI.PG_ARM_DAT_N_EN_PG_ARM_DAT_N_EN) >> DMD.DPIN96_OMNI.PG_ARM_DAT_N_EN_PG_ARM_DAT_N_EN_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ARM_DAT_N_EN)[-1:])]

################################################################################
#
class PG_ARM_LC0_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_LC0_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_LC0_CMP):

        FIELD_PG_ARM_LC0_CMP = (PG_ARM_LC0_CMP & DMD.DPIN96_OMNI.PG_ARM_LC0_CMP_PG_ARM_LC0_CMP) >> DMD.DPIN96_OMNI.PG_ARM_LC0_CMP_PG_ARM_LC0_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_LC0_CMP)[-8:])]

################################################################################
#
class PG_ARM_LC0_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_LC0_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_LC0_EN):

        FIELD_PG_ARM_LC0_EN = (PG_ARM_LC0_EN & DMD.DPIN96_OMNI.PG_ARM_LC0_EN_PG_ARM_LC0_EN) >> DMD.DPIN96_OMNI.PG_ARM_LC0_EN_PG_ARM_LC0_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_LC0_EN)[-1:])]

################################################################################
#
class PG_ARM_LC1_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_LC1_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_LC1_CMP):

        FIELD_PG_ARM_LC1_CMP = (PG_ARM_LC1_CMP & DMD.DPIN96_OMNI.PG_ARM_LC1_CMP_PG_ARM_LC1_CMP) >> DMD.DPIN96_OMNI.PG_ARM_LC1_CMP_PG_ARM_LC1_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_LC1_CMP)[-8:])]

################################################################################
#
class PG_ARM_LC1_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_LC1_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_LC1_EN):

        FIELD_PG_ARM_LC1_EN = (PG_ARM_LC1_EN & DMD.DPIN96_OMNI.PG_ARM_LC1_EN_PG_ARM_LC1_EN) >> DMD.DPIN96_OMNI.PG_ARM_LC1_EN_PG_ARM_LC1_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_LC1_EN)[-1:])]

################################################################################
#
class PG_ARM_LC2_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_LC2_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_LC2_CMP):

        FIELD_PG_ARM_LC2_CMP = (PG_ARM_LC2_CMP & DMD.DPIN96_OMNI.PG_ARM_LC2_CMP_PG_ARM_LC2_CMP) >> DMD.DPIN96_OMNI.PG_ARM_LC2_CMP_PG_ARM_LC2_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_LC2_CMP)[-8:])]

################################################################################
#
class PG_ARM_LC2_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_LC2_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_LC2_EN):

        FIELD_PG_ARM_LC2_EN = (PG_ARM_LC2_EN & DMD.DPIN96_OMNI.PG_ARM_LC2_EN_PG_ARM_LC2_EN) >> DMD.DPIN96_OMNI.PG_ARM_LC2_EN_PG_ARM_LC2_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_LC2_EN)[-1:])]

################################################################################
#
class PG_ARM_LC3_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_LC3_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_LC3_CMP):

        FIELD_PG_ARM_LC3_CMP = (PG_ARM_LC3_CMP & DMD.DPIN96_OMNI.PG_ARM_LC3_CMP_PG_ARM_LC3_CMP) >> DMD.DPIN96_OMNI.PG_ARM_LC3_CMP_PG_ARM_LC3_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_LC3_CMP)[-8:])]

################################################################################
#
class PG_ARM_LC3_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_LC3_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_LC3_EN):

        FIELD_PG_ARM_LC3_EN = (PG_ARM_LC3_EN & DMD.DPIN96_OMNI.PG_ARM_LC3_EN_PG_ARM_LC3_EN) >> DMD.DPIN96_OMNI.PG_ARM_LC3_EN_PG_ARM_LC3_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_LC3_EN)[-1:])]

################################################################################
#
class PG_ARM_LVM_ADD_CMP:

    @staticmethod
    def description():
        return ['%19s' % ('PG_ARM_LVM_ADD_CMP',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_ARM_LVM_ADD_CMP):

        FIELD_PG_ARM_LVM_ADD_CMP = (PG_ARM_LVM_ADD_CMP & DMD.DPIN96_OMNI.PG_ARM_LVM_ADD_CMP_PG_ARM_LVM_ADD_CMP) >> DMD.DPIN96_OMNI.PG_ARM_LVM_ADD_CMP_PG_ARM_LVM_ADD_CMP_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_ARM_LVM_ADD_CMP)[-8:])]

################################################################################
#
class PG_ARM_LVM_ADD_EN:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_LVM_ADD_EN',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_LVM_ADD_EN):

        FIELD_PG_ARM_LVM_ADD_EN = (PG_ARM_LVM_ADD_EN & DMD.DPIN96_OMNI.PG_ARM_LVM_ADD_EN_PG_ARM_LVM_ADD_EN) >> DMD.DPIN96_OMNI.PG_ARM_LVM_ADD_EN_PG_ARM_LVM_ADD_EN_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_LVM_ADD_EN)[-1:])]

################################################################################
#
class PG_ARM_LVM_CYC_CMP:

    @staticmethod
    def description():
        return ['%19s' % ('PG_ARM_LVM_CYC_CMP',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_ARM_LVM_CYC_CMP):

        FIELD_PG_ARM_LVM_CYC_CMP = (PG_ARM_LVM_CYC_CMP & DMD.DPIN96_OMNI.PG_ARM_LVM_CYC_CMP_PG_ARM_LVM_CYC_CMP) >> DMD.DPIN96_OMNI.PG_ARM_LVM_CYC_CMP_PG_ARM_LVM_CYC_CMP_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_ARM_LVM_CYC_CMP)[-8:])]

################################################################################
#
class PG_ARM_LVM_CYC_EN:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ARM_LVM_CYC_EN',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ARM_LVM_CYC_EN):

        FIELD_PG_ARM_LVM_CYC_EN = (PG_ARM_LVM_CYC_EN & DMD.DPIN96_OMNI.PG_ARM_LVM_CYC_EN_PG_ARM_LVM_CYC_EN) >> DMD.DPIN96_OMNI.PG_ARM_LVM_CYC_EN_PG_ARM_LVM_CYC_EN_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ARM_LVM_CYC_EN)[-1:])]

################################################################################
#
class PG_ARM_MAT_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_MAT_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_MAT_CMP):

        FIELD_PG_ARM_MAT_CMP = (PG_ARM_MAT_CMP & DMD.DPIN96_OMNI.PG_ARM_MAT_CMP_PG_ARM_MAT_CMP) >> DMD.DPIN96_OMNI.PG_ARM_MAT_CMP_PG_ARM_MAT_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_MAT_CMP)[-4:])]

################################################################################
#
class PG_ARM_MAT_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_MAT_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_MAT_EN):

        FIELD_PG_ARM_MAT_EN = (PG_ARM_MAT_EN & DMD.DPIN96_OMNI.PG_ARM_MAT_EN_PG_ARM_MAT_EN) >> DMD.DPIN96_OMNI.PG_ARM_MAT_EN_PG_ARM_MAT_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_MAT_EN)[-1:])]

################################################################################
#
class PG_ARM_MOD:

    @staticmethod
    def description():
        return ['%11s' % ('PG_ARM_MOD',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_ARM_MOD):

        FIELD_PG_ARM_MOD = (PG_ARM_MOD & DMD.DPIN96_OMNI.PG_ARM_MOD_PG_ARM_MOD) >> DMD.DPIN96_OMNI.PG_ARM_MOD_PG_ARM_MOD_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_ARM_MOD)[-1:])]

################################################################################
#
class PG_ARM_REF_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_REF_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_REF_CMP):

        FIELD_PG_ARM_REF_CMP = (PG_ARM_REF_CMP & DMD.DPIN96_OMNI.PG_ARM_REF_CMP_PG_ARM_REF_CMP) >> DMD.DPIN96_OMNI.PG_ARM_REF_CMP_PG_ARM_REF_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_REF_CMP)[-8:])]

################################################################################
#
class PG_ARM_REF_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_REF_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_REF_EN):

        FIELD_PG_ARM_REF_EN = (PG_ARM_REF_EN & DMD.DPIN96_OMNI.PG_ARM_REF_EN_PG_ARM_REF_EN) >> DMD.DPIN96_OMNI.PG_ARM_REF_EN_PG_ARM_REF_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_REF_EN)[-1:])]

################################################################################
#
class PG_ARM_RPT_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_RPT_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_RPT_CMP):

        FIELD_PG_ARM_RPT_CMP = (PG_ARM_RPT_CMP & DMD.DPIN96_OMNI.PG_ARM_RPT_CMP_PG_ARM_RPT_CMP) >> DMD.DPIN96_OMNI.PG_ARM_RPT_CMP_PG_ARM_RPT_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_RPT_CMP)[-8:])]

################################################################################
#
class PG_ARM_RPT_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_RPT_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_RPT_EN):

        FIELD_PG_ARM_RPT_EN = (PG_ARM_RPT_EN & DMD.DPIN96_OMNI.PG_ARM_RPT_EN_PG_ARM_RPT_EN) >> DMD.DPIN96_OMNI.PG_ARM_RPT_EN_PG_ARM_RPT_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_RPT_EN)[-1:])]

################################################################################
#
class PG_ARM_STK_CMP:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_STK_CMP',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_STK_CMP):

        FIELD_PG_ARM_STK_CMP = (PG_ARM_STK_CMP & DMD.DPIN96_OMNI.PG_ARM_STK_CMP_PG_ARM_STK_CMP) >> DMD.DPIN96_OMNI.PG_ARM_STK_CMP_PG_ARM_STK_CMP_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_STK_CMP)[-1:])]

################################################################################
#
class PG_ARM_STK_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ARM_STK_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ARM_STK_EN):

        FIELD_PG_ARM_STK_EN = (PG_ARM_STK_EN & DMD.DPIN96_OMNI.PG_ARM_STK_EN_PG_ARM_STK_EN) >> DMD.DPIN96_OMNI.PG_ARM_STK_EN_PG_ARM_STK_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ARM_STK_EN)[-1:])]

################################################################################
#
class PG_ARM_URAM_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_ARM_URAM_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_ARM_URAM_CMP):

        FIELD_PG_ARM_URAM_CMP = (PG_ARM_URAM_CMP & DMD.DPIN96_OMNI.PG_ARM_URAM_CMP_PG_ARM_URAM_CMP) >> DMD.DPIN96_OMNI.PG_ARM_URAM_CMP_PG_ARM_URAM_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_ARM_URAM_CMP)[-3:])]

################################################################################
#
class PG_ARM_URAM_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ARM_URAM_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ARM_URAM_EN):

        FIELD_PG_ARM_URAM_EN = (PG_ARM_URAM_EN & DMD.DPIN96_OMNI.PG_ARM_URAM_EN_PG_ARM_URAM_EN) >> DMD.DPIN96_OMNI.PG_ARM_URAM_EN_PG_ARM_URAM_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ARM_URAM_EN)[-1:])]

################################################################################
#
class PG_BAD_BLK_RAM0:

    @staticmethod
    def description():
        return ['%16s' % ('PG_BAD_BLK_RAM0',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_BAD_BLK_RAM0):

        FIELD_PG_BAD_BLK_RAM0 = (PG_BAD_BLK_RAM0 & DMD.DPIN96_OMNI.PG_BAD_BLK_RAM0_PG_BAD_BLK_RAM0) >> DMD.DPIN96_OMNI.PG_BAD_BLK_RAM0_PG_BAD_BLK_RAM0_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_BAD_BLK_RAM0)[-8:])]

################################################################################
#
class PG_BAD_BLK_RAM1:

    @staticmethod
    def description():
        return ['%16s' % ('PG_BAD_BLK_RAM1',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_BAD_BLK_RAM1):

        FIELD_PG_BAD_BLK_RAM1 = (PG_BAD_BLK_RAM1 & DMD.DPIN96_OMNI.PG_BAD_BLK_RAM1_PG_BAD_BLK_RAM1) >> DMD.DPIN96_OMNI.PG_BAD_BLK_RAM1_PG_BAD_BLK_RAM1_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_BAD_BLK_RAM1)[-8:])]

################################################################################
#
class PG_BLK_CNTR_SEL0:

    @staticmethod
    def description():
        return ['%17s' % ('PG_BLK_CNTR_SEL0',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_BLK_CNTR_SEL0):

        FIELD_PG_BLK_CNTR_SEL0 = (PG_BLK_CNTR_SEL0 & DMD.DPIN96_OMNI.PG_BLK_CNTR_SEL0_PG_BLK_CNTR_SEL0) >> DMD.DPIN96_OMNI.PG_BLK_CNTR_SEL0_PG_BLK_CNTR_SEL0_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_BLK_CNTR_SEL0)[-2:])]

################################################################################
#
class PG_BLK_CNTR_SEL1:

    @staticmethod
    def description():
        return ['%17s' % ('PG_BLK_CNTR_SEL1',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_BLK_CNTR_SEL1):

        FIELD_PG_BLK_CNTR_SEL1 = (PG_BLK_CNTR_SEL1 & DMD.DPIN96_OMNI.PG_BLK_CNTR_SEL1_PG_BLK_CNTR_SEL1) >> DMD.DPIN96_OMNI.PG_BLK_CNTR_SEL1_PG_BLK_CNTR_SEL1_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_BLK_CNTR_SEL1)[-2:])]

################################################################################
#
class PG_BLK_FAIL_CFG0:

    @staticmethod
    def description():
        return ['%17s' % ('PG_BLK_FAIL_CFG0',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_BLK_FAIL_CFG0):

        FIELD_PG_BLK_FAIL_CFG0 = (PG_BLK_FAIL_CFG0 & DMD.DPIN96_OMNI.PG_BLK_FAIL_CFG0_PG_BLK_FAIL_CFG0) >> DMD.DPIN96_OMNI.PG_BLK_FAIL_CFG0_PG_BLK_FAIL_CFG0_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_BLK_FAIL_CFG0)[-1:])]

################################################################################
#
class PG_BLK_FAIL_CFG1:

    @staticmethod
    def description():
        return ['%17s' % ('PG_BLK_FAIL_CFG1',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_BLK_FAIL_CFG1):

        FIELD_PG_BLK_FAIL_CFG1 = (PG_BLK_FAIL_CFG1 & DMD.DPIN96_OMNI.PG_BLK_FAIL_CFG1_PG_BLK_FAIL_CFG1) >> DMD.DPIN96_OMNI.PG_BLK_FAIL_CFG1_PG_BLK_FAIL_CFG1_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_BLK_FAIL_CFG1)[-1:])]

################################################################################
#
class PG_BLK_MD_EN:

    @staticmethod
    def description():
        return ['%13s' % ('PG_BLK_MD_EN',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_BLK_MD_EN):

        FIELD_PG_BLK_MD_EN = (PG_BLK_MD_EN & DMD.DPIN96_OMNI.PG_BLK_MD_EN_PG_BLK_MD_EN) >> DMD.DPIN96_OMNI.PG_BLK_MD_EN_PG_BLK_MD_EN_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_BLK_MD_EN)[-1:])]

################################################################################
#
class PG_BLK_PFSF_SEL:

    @staticmethod
    def description():
        return ['%16s' % ('PG_BLK_PFSF_SEL',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_BLK_PFSF_SEL):

        FIELD_PG_BLK_PFSF_SEL = (PG_BLK_PFSF_SEL & DMD.DPIN96_OMNI.PG_BLK_PFSF_SEL_PG_BLK_PFSF_SEL) >> DMD.DPIN96_OMNI.PG_BLK_PFSF_SEL_PG_BLK_PFSF_SEL_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_BLK_PFSF_SEL)[-1:])]

################################################################################
#
class PG_BRA_COND0:

    @staticmethod
    def description():
        return ['%10s%10s%11s%11s%11s%11s%10s%11s%11s%11s%14s%15s%15s%15s%12s%12s%13s%13s%14s%14s%14s%14s%13s%14s%14s%14s%17s%18s%18s%18s%15s%15s' % ('PG_BRA_SF', 'PG_BRA_PF', 'PG_BRA_LC0', 'PG_BRA_LC1', 'PG_BRA_LC2', 'PG_BRA_LC3', 'PG_BRA_CG', 'PG_BRA_FLG', 'PG_BRA_LVM', 'PG_BRA_MAT', 'PG_BRA_ANC_BZ', 'PG_BRA_DRAM_BZ', 'PG_BRA_EM0_ECR', 'PG_BRA_EM1_ECR', 'PG_BRA_BLK0', 'PG_BRA_BLK1', 'PG_BRA_NO_SF', 'PG_BRA_NO_PF', 'PG_BRA_NO_LC0', 'PG_BRA_NO_LC1', 'PG_BRA_NO_LC2', 'PG_BRA_NO_LC3', 'PG_BRA_NO_CG', 'PG_BRA_NO_FLG', 'PG_BRA_NO_LVM', 'PG_BRA_NO_MAT', 'PG_BRA_NO_ANC_BZ', 'PG_BRA_NO_DRAM_BZ', 'PG_BRA_NO_EM0_ECR', 'PG_BRA_NO_EM1_ECR', 'PG_BRA_NO_BLK0', 'PG_BRA_NO_BLK1'),'%10s%10s%11s%11s%11s%11s%10s%11s%11s%11s%14s%15s%15s%15s%12s%12s%13s%13s%14s%14s%14s%14s%13s%14s%14s%14s%17s%18s%18s%18s%15s%15s' % ('---------', '---------', '----------', '----------', '----------', '----------', '---------', '----------', '----------', '----------', '-------------', '--------------', '--------------', '--------------', '-----------', '-----------', '------------', '------------', '-------------', '-------------', '-------------', '-------------', '------------', '-------------', '-------------', '-------------', '----------------', '-----------------', '-----------------', '-----------------', '--------------', '--------------')]

    @staticmethod
    def decode(PG_BRA_COND0):

        FIELD_PG_BRA_SF = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_SF) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_SF_OFFSET
        FIELD_PG_BRA_PF = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_PF) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_PF_OFFSET
        FIELD_PG_BRA_LC0 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC0) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC0_OFFSET
        FIELD_PG_BRA_LC1 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC1) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC1_OFFSET
        FIELD_PG_BRA_LC2 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC2) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC2_OFFSET
        FIELD_PG_BRA_LC3 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC3) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LC3_OFFSET
        FIELD_PG_BRA_CG = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_CG) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_CG_OFFSET
        FIELD_PG_BRA_FLG = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_FLG) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_FLG_OFFSET
        FIELD_PG_BRA_LVM = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LVM) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_LVM_OFFSET
        FIELD_PG_BRA_MAT = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_MAT) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_MAT_OFFSET
        FIELD_PG_BRA_ANC_BZ = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_ANC_BZ) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_ANC_BZ_OFFSET
        FIELD_PG_BRA_DRAM_BZ = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_DRAM_BZ) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_DRAM_BZ_OFFSET
        FIELD_PG_BRA_EM0_ECR = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_EM0_ECR) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_EM0_ECR_OFFSET
        FIELD_PG_BRA_EM1_ECR = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_EM1_ECR) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_EM1_ECR_OFFSET
        FIELD_PG_BRA_BLK0 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_BLK0) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_BLK0_OFFSET
        FIELD_PG_BRA_BLK1 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_BLK1) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_BLK1_OFFSET
        FIELD_PG_BRA_NO_SF = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_SF) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_SF_OFFSET
        FIELD_PG_BRA_NO_PF = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_PF) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_PF_OFFSET
        FIELD_PG_BRA_NO_LC0 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC0) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC0_OFFSET
        FIELD_PG_BRA_NO_LC1 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC1) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC1_OFFSET
        FIELD_PG_BRA_NO_LC2 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC2) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC2_OFFSET
        FIELD_PG_BRA_NO_LC3 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC3) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LC3_OFFSET
        FIELD_PG_BRA_NO_CG = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_CG) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_CG_OFFSET
        FIELD_PG_BRA_NO_FLG = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_FLG) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_FLG_OFFSET
        FIELD_PG_BRA_NO_LVM = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LVM) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_LVM_OFFSET
        FIELD_PG_BRA_NO_MAT = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_MAT) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_MAT_OFFSET
        FIELD_PG_BRA_NO_ANC_BZ = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_ANC_BZ) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_ANC_BZ_OFFSET
        FIELD_PG_BRA_NO_DRAM_BZ = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_DRAM_BZ) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_DRAM_BZ_OFFSET
        FIELD_PG_BRA_NO_EM0_ECR = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_EM0_ECR) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_EM0_ECR_OFFSET
        FIELD_PG_BRA_NO_EM1_ECR = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_EM1_ECR) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_EM1_ECR_OFFSET
        FIELD_PG_BRA_NO_BLK0 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_BLK0) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_BLK0_OFFSET
        FIELD_PG_BRA_NO_BLK1 = (PG_BRA_COND0 & DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_BLK1) >> DMD.DPIN96_OMNI.PG_BRA_COND0_PG_BRA_NO_BLK1_OFFSET

        return ['%10s%10s%11s%11s%11s%11s%10s%11s%11s%11s%14s%15s%15s%15s%12s%12s%13s%13s%14s%14s%14s%14s%13s%14s%14s%14s%17s%18s%18s%18s%15s%15s' % (ltoa(FIELD_PG_BRA_SF)[-1:],ltoa(FIELD_PG_BRA_PF)[-1:],ltoa(FIELD_PG_BRA_LC0)[-1:],ltoa(FIELD_PG_BRA_LC1)[-1:],ltoa(FIELD_PG_BRA_LC2)[-1:],ltoa(FIELD_PG_BRA_LC3)[-1:],ltoa(FIELD_PG_BRA_CG)[-1:],ltoa(FIELD_PG_BRA_FLG)[-1:],ltoa(FIELD_PG_BRA_LVM)[-1:],ltoa(FIELD_PG_BRA_MAT)[-1:],ltoa(FIELD_PG_BRA_ANC_BZ)[-1:],ltoa(FIELD_PG_BRA_DRAM_BZ)[-1:],ltoa(FIELD_PG_BRA_EM0_ECR)[-1:],ltoa(FIELD_PG_BRA_EM1_ECR)[-1:],ltoa(FIELD_PG_BRA_BLK0)[-1:],ltoa(FIELD_PG_BRA_BLK1)[-1:],ltoa(FIELD_PG_BRA_NO_SF)[-1:],ltoa(FIELD_PG_BRA_NO_PF)[-1:],ltoa(FIELD_PG_BRA_NO_LC0)[-1:],ltoa(FIELD_PG_BRA_NO_LC1)[-1:],ltoa(FIELD_PG_BRA_NO_LC2)[-1:],ltoa(FIELD_PG_BRA_NO_LC3)[-1:],ltoa(FIELD_PG_BRA_NO_CG)[-1:],ltoa(FIELD_PG_BRA_NO_FLG)[-1:],ltoa(FIELD_PG_BRA_NO_LVM)[-1:],ltoa(FIELD_PG_BRA_NO_MAT)[-1:],ltoa(FIELD_PG_BRA_NO_ANC_BZ)[-1:],ltoa(FIELD_PG_BRA_NO_DRAM_BZ)[-1:],ltoa(FIELD_PG_BRA_NO_EM0_ECR)[-1:],ltoa(FIELD_PG_BRA_NO_EM1_ECR)[-1:],ltoa(FIELD_PG_BRA_NO_BLK0)[-1:],ltoa(FIELD_PG_BRA_NO_BLK1)[-1:])]

################################################################################
#
class PG_BRA_COND1:

    @staticmethod
    def description():
        return ['%11s%14s%11s' % ('PG_BRA_MDF', 'PG_BRA_NO_MDF', 'PG_BRA_INV'),'%11s%14s%11s' % ('----------', '-------------', '----------')]

    @staticmethod
    def decode(PG_BRA_COND1):

        FIELD_PG_BRA_MDF = (PG_BRA_COND1 & DMD.DPIN96_OMNI.PG_BRA_COND1_PG_BRA_MDF) >> DMD.DPIN96_OMNI.PG_BRA_COND1_PG_BRA_MDF_OFFSET
        FIELD_PG_BRA_NO_MDF = (PG_BRA_COND1 & DMD.DPIN96_OMNI.PG_BRA_COND1_PG_BRA_NO_MDF) >> DMD.DPIN96_OMNI.PG_BRA_COND1_PG_BRA_NO_MDF_OFFSET
        FIELD_PG_BRA_INV = (PG_BRA_COND1 & DMD.DPIN96_OMNI.PG_BRA_COND1_PG_BRA_INV) >> DMD.DPIN96_OMNI.PG_BRA_COND1_PG_BRA_INV_OFFSET

        return ['%11s%14s%11s' % (ltoa(FIELD_PG_BRA_MDF)[-1:],ltoa(FIELD_PG_BRA_NO_MDF)[-1:],ltoa(FIELD_PG_BRA_INV)[-1:])]

################################################################################
#
class PG_CG_AX:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_AX',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_AX):

        FIELD_PG_CG_AX = (PG_CG_AX & DMD.DPIN96_OMNI.PG_CG_AX_PG_CG_AX) >> DMD.DPIN96_OMNI.PG_CG_AX_PG_CG_AX_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_AX)[-4:])]

################################################################################
#
class PG_CG_AY:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_AY',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_AY):

        FIELD_PG_CG_AY = (PG_CG_AY & DMD.DPIN96_OMNI.PG_CG_AY_PG_CG_AY) >> DMD.DPIN96_OMNI.PG_CG_AY_PG_CG_AY_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_AY)[-4:])]

################################################################################
#
class PG_CG_AZ:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_AZ',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_AZ):

        FIELD_PG_CG_AZ = (PG_CG_AZ & DMD.DPIN96_OMNI.PG_CG_AZ_PG_CG_AZ) >> DMD.DPIN96_OMNI.PG_CG_AZ_PG_CG_AZ_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_AZ)[-2:])]

################################################################################
#
class PG_CG_BX:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_BX',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_BX):

        FIELD_PG_CG_BX = (PG_CG_BX & DMD.DPIN96_OMNI.PG_CG_BX_PG_CG_BX) >> DMD.DPIN96_OMNI.PG_CG_BX_PG_CG_BX_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_BX)[-4:])]

################################################################################
#
class PG_CG_BY:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_BY',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_BY):

        FIELD_PG_CG_BY = (PG_CG_BY & DMD.DPIN96_OMNI.PG_CG_BY_PG_CG_BY) >> DMD.DPIN96_OMNI.PG_CG_BY_PG_CG_BY_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_BY)[-4:])]

################################################################################
#
class PG_CG_BZ:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_BZ',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_BZ):

        FIELD_PG_CG_BZ = (PG_CG_BZ & DMD.DPIN96_OMNI.PG_CG_BZ_PG_CG_BZ) >> DMD.DPIN96_OMNI.PG_CG_BZ_PG_CG_BZ_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_BZ)[-2:])]

################################################################################
#
class PG_CG_CMP_AX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_AX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_AX):

        FIELD_PG_CG_CMP_AX = (PG_CG_CMP_AX & DMD.DPIN96_OMNI.PG_CG_CMP_AX_PG_CG_CMP_AX) >> DMD.DPIN96_OMNI.PG_CG_CMP_AX_PG_CG_CMP_AX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_AX)[-4:])]

################################################################################
#
class PG_CG_CMP_AY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_AY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_AY):

        FIELD_PG_CG_CMP_AY = (PG_CG_CMP_AY & DMD.DPIN96_OMNI.PG_CG_CMP_AY_PG_CG_CMP_AY) >> DMD.DPIN96_OMNI.PG_CG_CMP_AY_PG_CG_CMP_AY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_AY)[-4:])]

################################################################################
#
class PG_CG_CMP_AZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_AZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_AZ):

        FIELD_PG_CG_CMP_AZ = (PG_CG_CMP_AZ & DMD.DPIN96_OMNI.PG_CG_CMP_AZ_PG_CG_CMP_AZ) >> DMD.DPIN96_OMNI.PG_CG_CMP_AZ_PG_CG_CMP_AZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_AZ)[-2:])]

################################################################################
#
class PG_CG_CMP_BX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_BX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_BX):

        FIELD_PG_CG_CMP_BX = (PG_CG_CMP_BX & DMD.DPIN96_OMNI.PG_CG_CMP_BX_PG_CG_CMP_BX) >> DMD.DPIN96_OMNI.PG_CG_CMP_BX_PG_CG_CMP_BX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_BX)[-4:])]

################################################################################
#
class PG_CG_CMP_BY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_BY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_BY):

        FIELD_PG_CG_CMP_BY = (PG_CG_CMP_BY & DMD.DPIN96_OMNI.PG_CG_CMP_BY_PG_CG_CMP_BY) >> DMD.DPIN96_OMNI.PG_CG_CMP_BY_PG_CG_CMP_BY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_BY)[-4:])]

################################################################################
#
class PG_CG_CMP_BZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_BZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_BZ):

        FIELD_PG_CG_CMP_BZ = (PG_CG_CMP_BZ & DMD.DPIN96_OMNI.PG_CG_CMP_BZ_PG_CG_CMP_BZ) >> DMD.DPIN96_OMNI.PG_CG_CMP_BZ_PG_CG_CMP_BZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_BZ)[-2:])]

################################################################################
#
class PG_CG_CMP_CX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_CX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_CX):

        FIELD_PG_CG_CMP_CX = (PG_CG_CMP_CX & DMD.DPIN96_OMNI.PG_CG_CMP_CX_PG_CG_CMP_CX) >> DMD.DPIN96_OMNI.PG_CG_CMP_CX_PG_CG_CMP_CX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_CX)[-4:])]

################################################################################
#
class PG_CG_CMP_CY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_CY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_CY):

        FIELD_PG_CG_CMP_CY = (PG_CG_CMP_CY & DMD.DPIN96_OMNI.PG_CG_CMP_CY_PG_CG_CMP_CY) >> DMD.DPIN96_OMNI.PG_CG_CMP_CY_PG_CG_CMP_CY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_CY)[-4:])]

################################################################################
#
class PG_CG_CMP_CZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_CZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_CZ):

        FIELD_PG_CG_CMP_CZ = (PG_CG_CMP_CZ & DMD.DPIN96_OMNI.PG_CG_CMP_CZ_PG_CG_CMP_CZ) >> DMD.DPIN96_OMNI.PG_CG_CMP_CZ_PG_CG_CMP_CZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_CZ)[-2:])]

################################################################################
#
class PG_CG_CMP_DX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_DX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_DX):

        FIELD_PG_CG_CMP_DX = (PG_CG_CMP_DX & DMD.DPIN96_OMNI.PG_CG_CMP_DX_PG_CG_CMP_DX) >> DMD.DPIN96_OMNI.PG_CG_CMP_DX_PG_CG_CMP_DX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_DX)[-4:])]

################################################################################
#
class PG_CG_CMP_DY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_DY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_DY):

        FIELD_PG_CG_CMP_DY = (PG_CG_CMP_DY & DMD.DPIN96_OMNI.PG_CG_CMP_DY_PG_CG_CMP_DY) >> DMD.DPIN96_OMNI.PG_CG_CMP_DY_PG_CG_CMP_DY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_DY)[-4:])]

################################################################################
#
class PG_CG_CMP_DZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_DZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_DZ):

        FIELD_PG_CG_CMP_DZ = (PG_CG_CMP_DZ & DMD.DPIN96_OMNI.PG_CG_CMP_DZ_PG_CG_CMP_DZ) >> DMD.DPIN96_OMNI.PG_CG_CMP_DZ_PG_CG_CMP_DZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_DZ)[-2:])]

################################################################################
#
class PG_CG_CMP_EX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_EX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_EX):

        FIELD_PG_CG_CMP_EX = (PG_CG_CMP_EX & DMD.DPIN96_OMNI.PG_CG_CMP_EX_PG_CG_CMP_EX) >> DMD.DPIN96_OMNI.PG_CG_CMP_EX_PG_CG_CMP_EX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_EX)[-4:])]

################################################################################
#
class PG_CG_CMP_EY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_EY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_EY):

        FIELD_PG_CG_CMP_EY = (PG_CG_CMP_EY & DMD.DPIN96_OMNI.PG_CG_CMP_EY_PG_CG_CMP_EY) >> DMD.DPIN96_OMNI.PG_CG_CMP_EY_PG_CG_CMP_EY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_EY)[-4:])]

################################################################################
#
class PG_CG_CMP_EZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_EZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_EZ):

        FIELD_PG_CG_CMP_EZ = (PG_CG_CMP_EZ & DMD.DPIN96_OMNI.PG_CG_CMP_EZ_PG_CG_CMP_EZ) >> DMD.DPIN96_OMNI.PG_CG_CMP_EZ_PG_CG_CMP_EZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_EZ)[-2:])]

################################################################################
#
class PG_CG_CMP_FX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_FX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_FX):

        FIELD_PG_CG_CMP_FX = (PG_CG_CMP_FX & DMD.DPIN96_OMNI.PG_CG_CMP_FX_PG_CG_CMP_FX) >> DMD.DPIN96_OMNI.PG_CG_CMP_FX_PG_CG_CMP_FX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_FX)[-4:])]

################################################################################
#
class PG_CG_CMP_FY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_FY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_FY):

        FIELD_PG_CG_CMP_FY = (PG_CG_CMP_FY & DMD.DPIN96_OMNI.PG_CG_CMP_FY_PG_CG_CMP_FY) >> DMD.DPIN96_OMNI.PG_CG_CMP_FY_PG_CG_CMP_FY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_FY)[-4:])]

################################################################################
#
class PG_CG_CMP_FZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_CMP_FZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_CMP_FZ):

        FIELD_PG_CG_CMP_FZ = (PG_CG_CMP_FZ & DMD.DPIN96_OMNI.PG_CG_CMP_FZ_PG_CG_CMP_FZ) >> DMD.DPIN96_OMNI.PG_CG_CMP_FZ_PG_CG_CMP_FZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_CMP_FZ)[-2:])]

################################################################################
#
class PG_CG_CX:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_CX',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_CX):

        FIELD_PG_CG_CX = (PG_CG_CX & DMD.DPIN96_OMNI.PG_CG_CX_PG_CG_CX) >> DMD.DPIN96_OMNI.PG_CG_CX_PG_CG_CX_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_CX)[-4:])]

################################################################################
#
class PG_CG_CY:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_CY',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_CY):

        FIELD_PG_CG_CY = (PG_CG_CY & DMD.DPIN96_OMNI.PG_CG_CY_PG_CG_CY) >> DMD.DPIN96_OMNI.PG_CG_CY_PG_CG_CY_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_CY)[-4:])]

################################################################################
#
class PG_CG_CZ:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_CZ',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_CZ):

        FIELD_PG_CG_CZ = (PG_CG_CZ & DMD.DPIN96_OMNI.PG_CG_CZ_PG_CG_CZ) >> DMD.DPIN96_OMNI.PG_CG_CZ_PG_CG_CZ_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_CZ)[-2:])]

################################################################################
#
class PG_CG_DX:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_DX',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_DX):

        FIELD_PG_CG_DX = (PG_CG_DX & DMD.DPIN96_OMNI.PG_CG_DX_PG_CG_DX) >> DMD.DPIN96_OMNI.PG_CG_DX_PG_CG_DX_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_DX)[-4:])]

################################################################################
#
class PG_CG_DY:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_DY',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_DY):

        FIELD_PG_CG_DY = (PG_CG_DY & DMD.DPIN96_OMNI.PG_CG_DY_PG_CG_DY) >> DMD.DPIN96_OMNI.PG_CG_DY_PG_CG_DY_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_DY)[-4:])]

################################################################################
#
class PG_CG_DZ:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_DZ',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_DZ):

        FIELD_PG_CG_DZ = (PG_CG_DZ & DMD.DPIN96_OMNI.PG_CG_DZ_PG_CG_DZ) >> DMD.DPIN96_OMNI.PG_CG_DZ_PG_CG_DZ_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_DZ)[-2:])]

################################################################################
#
class PG_CG_EN_AX:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_AX',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_AX):

        FIELD_PG_CG_EN_AX = (PG_CG_EN_AX & DMD.DPIN96_OMNI.PG_CG_EN_AX_PG_CG_EN_AX) >> DMD.DPIN96_OMNI.PG_CG_EN_AX_PG_CG_EN_AX_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_AX)[-4:])]

################################################################################
#
class PG_CG_EN_AY:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_AY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_AY):

        FIELD_PG_CG_EN_AY = (PG_CG_EN_AY & DMD.DPIN96_OMNI.PG_CG_EN_AY_PG_CG_EN_AY) >> DMD.DPIN96_OMNI.PG_CG_EN_AY_PG_CG_EN_AY_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_AY)[-4:])]

################################################################################
#
class PG_CG_EN_AZ:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_AZ',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_AZ):

        FIELD_PG_CG_EN_AZ = (PG_CG_EN_AZ & DMD.DPIN96_OMNI.PG_CG_EN_AZ_PG_CG_EN_AZ) >> DMD.DPIN96_OMNI.PG_CG_EN_AZ_PG_CG_EN_AZ_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_AZ)[-2:])]

################################################################################
#
class PG_CG_EN_BX:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_BX',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_BX):

        FIELD_PG_CG_EN_BX = (PG_CG_EN_BX & DMD.DPIN96_OMNI.PG_CG_EN_BX_PG_CG_EN_BX) >> DMD.DPIN96_OMNI.PG_CG_EN_BX_PG_CG_EN_BX_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_BX)[-4:])]

################################################################################
#
class PG_CG_EN_BY:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_BY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_BY):

        FIELD_PG_CG_EN_BY = (PG_CG_EN_BY & DMD.DPIN96_OMNI.PG_CG_EN_BY_PG_CG_EN_BY) >> DMD.DPIN96_OMNI.PG_CG_EN_BY_PG_CG_EN_BY_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_BY)[-4:])]

################################################################################
#
class PG_CG_EN_BZ:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_BZ',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_BZ):

        FIELD_PG_CG_EN_BZ = (PG_CG_EN_BZ & DMD.DPIN96_OMNI.PG_CG_EN_BZ_PG_CG_EN_BZ) >> DMD.DPIN96_OMNI.PG_CG_EN_BZ_PG_CG_EN_BZ_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_BZ)[-2:])]

################################################################################
#
class PG_CG_EN_CX:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_CX',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_CX):

        FIELD_PG_CG_EN_CX = (PG_CG_EN_CX & DMD.DPIN96_OMNI.PG_CG_EN_CX_PG_CG_EN_CX) >> DMD.DPIN96_OMNI.PG_CG_EN_CX_PG_CG_EN_CX_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_CX)[-4:])]

################################################################################
#
class PG_CG_EN_CY:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_CY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_CY):

        FIELD_PG_CG_EN_CY = (PG_CG_EN_CY & DMD.DPIN96_OMNI.PG_CG_EN_CY_PG_CG_EN_CY) >> DMD.DPIN96_OMNI.PG_CG_EN_CY_PG_CG_EN_CY_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_CY)[-4:])]

################################################################################
#
class PG_CG_EN_CZ:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_CZ',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_CZ):

        FIELD_PG_CG_EN_CZ = (PG_CG_EN_CZ & DMD.DPIN96_OMNI.PG_CG_EN_CZ_PG_CG_EN_CZ) >> DMD.DPIN96_OMNI.PG_CG_EN_CZ_PG_CG_EN_CZ_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_CZ)[-2:])]

################################################################################
#
class PG_CG_EN_DX:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_DX',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_DX):

        FIELD_PG_CG_EN_DX = (PG_CG_EN_DX & DMD.DPIN96_OMNI.PG_CG_EN_DX_PG_CG_EN_DX) >> DMD.DPIN96_OMNI.PG_CG_EN_DX_PG_CG_EN_DX_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_DX)[-4:])]

################################################################################
#
class PG_CG_EN_DY:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_DY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_DY):

        FIELD_PG_CG_EN_DY = (PG_CG_EN_DY & DMD.DPIN96_OMNI.PG_CG_EN_DY_PG_CG_EN_DY) >> DMD.DPIN96_OMNI.PG_CG_EN_DY_PG_CG_EN_DY_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_DY)[-4:])]

################################################################################
#
class PG_CG_EN_DZ:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_DZ',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_DZ):

        FIELD_PG_CG_EN_DZ = (PG_CG_EN_DZ & DMD.DPIN96_OMNI.PG_CG_EN_DZ_PG_CG_EN_DZ) >> DMD.DPIN96_OMNI.PG_CG_EN_DZ_PG_CG_EN_DZ_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_DZ)[-2:])]

################################################################################
#
class PG_CG_EN_EX:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_EX',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_EX):

        FIELD_PG_CG_EN_EX = (PG_CG_EN_EX & DMD.DPIN96_OMNI.PG_CG_EN_EX_PG_CG_EN_EX) >> DMD.DPIN96_OMNI.PG_CG_EN_EX_PG_CG_EN_EX_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_EX)[-4:])]

################################################################################
#
class PG_CG_EN_EY:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_EY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_EY):

        FIELD_PG_CG_EN_EY = (PG_CG_EN_EY & DMD.DPIN96_OMNI.PG_CG_EN_EY_PG_CG_EN_EY) >> DMD.DPIN96_OMNI.PG_CG_EN_EY_PG_CG_EN_EY_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_EY)[-4:])]

################################################################################
#
class PG_CG_EN_EZ:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_EZ',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_EZ):

        FIELD_PG_CG_EN_EZ = (PG_CG_EN_EZ & DMD.DPIN96_OMNI.PG_CG_EN_EZ_PG_CG_EN_EZ) >> DMD.DPIN96_OMNI.PG_CG_EN_EZ_PG_CG_EN_EZ_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_EZ)[-2:])]

################################################################################
#
class PG_CG_EN_FX:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_FX',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_FX):

        FIELD_PG_CG_EN_FX = (PG_CG_EN_FX & DMD.DPIN96_OMNI.PG_CG_EN_FX_PG_CG_EN_FX) >> DMD.DPIN96_OMNI.PG_CG_EN_FX_PG_CG_EN_FX_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_FX)[-4:])]

################################################################################
#
class PG_CG_EN_FY:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_FY',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_FY):

        FIELD_PG_CG_EN_FY = (PG_CG_EN_FY & DMD.DPIN96_OMNI.PG_CG_EN_FY_PG_CG_EN_FY) >> DMD.DPIN96_OMNI.PG_CG_EN_FY_PG_CG_EN_FY_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_FY)[-4:])]

################################################################################
#
class PG_CG_EN_FZ:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CG_EN_FZ',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CG_EN_FZ):

        FIELD_PG_CG_EN_FZ = (PG_CG_EN_FZ & DMD.DPIN96_OMNI.PG_CG_EN_FZ_PG_CG_EN_FZ) >> DMD.DPIN96_OMNI.PG_CG_EN_FZ_PG_CG_EN_FZ_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CG_EN_FZ)[-2:])]

################################################################################
#
class PG_CG_EX:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_EX',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_EX):

        FIELD_PG_CG_EX = (PG_CG_EX & DMD.DPIN96_OMNI.PG_CG_EX_PG_CG_EX) >> DMD.DPIN96_OMNI.PG_CG_EX_PG_CG_EX_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_EX)[-4:])]

################################################################################
#
class PG_CG_EY:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_EY',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_EY):

        FIELD_PG_CG_EY = (PG_CG_EY & DMD.DPIN96_OMNI.PG_CG_EY_PG_CG_EY) >> DMD.DPIN96_OMNI.PG_CG_EY_PG_CG_EY_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_EY)[-4:])]

################################################################################
#
class PG_CG_EZ:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_EZ',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_EZ):

        FIELD_PG_CG_EZ = (PG_CG_EZ & DMD.DPIN96_OMNI.PG_CG_EZ_PG_CG_EZ) >> DMD.DPIN96_OMNI.PG_CG_EZ_PG_CG_EZ_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_EZ)[-2:])]

################################################################################
#
class PG_CG_FX:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_FX',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_FX):

        FIELD_PG_CG_FX = (PG_CG_FX & DMD.DPIN96_OMNI.PG_CG_FX_PG_CG_FX) >> DMD.DPIN96_OMNI.PG_CG_FX_PG_CG_FX_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_FX)[-4:])]

################################################################################
#
class PG_CG_FY:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_FY',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_FY):

        FIELD_PG_CG_FY = (PG_CG_FY & DMD.DPIN96_OMNI.PG_CG_FY_PG_CG_FY) >> DMD.DPIN96_OMNI.PG_CG_FY_PG_CG_FY_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_FY)[-4:])]

################################################################################
#
class PG_CG_FZ:

    @staticmethod
    def description():
        return ['%9s' % ('PG_CG_FZ',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_CG_FZ):

        FIELD_PG_CG_FZ = (PG_CG_FZ & DMD.DPIN96_OMNI.PG_CG_FZ_PG_CG_FZ) >> DMD.DPIN96_OMNI.PG_CG_FZ_PG_CG_FZ_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_CG_FZ)[-2:])]

################################################################################
#
class PG_CG_IDX_AX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_AX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_AX):

        FIELD_PG_CG_IDX_AX = (PG_CG_IDX_AX & DMD.DPIN96_OMNI.PG_CG_IDX_AX_PG_CG_IDX_AX) >> DMD.DPIN96_OMNI.PG_CG_IDX_AX_PG_CG_IDX_AX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_AX)[-1:])]

################################################################################
#
class PG_CG_IDX_AY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_AY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_AY):

        FIELD_PG_CG_IDX_AY = (PG_CG_IDX_AY & DMD.DPIN96_OMNI.PG_CG_IDX_AY_PG_CG_IDX_AY) >> DMD.DPIN96_OMNI.PG_CG_IDX_AY_PG_CG_IDX_AY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_AY)[-1:])]

################################################################################
#
class PG_CG_IDX_AZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_AZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_AZ):

        FIELD_PG_CG_IDX_AZ = (PG_CG_IDX_AZ & DMD.DPIN96_OMNI.PG_CG_IDX_AZ_PG_CG_IDX_AZ) >> DMD.DPIN96_OMNI.PG_CG_IDX_AZ_PG_CG_IDX_AZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_AZ)[-1:])]

################################################################################
#
class PG_CG_IDX_BX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_BX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_BX):

        FIELD_PG_CG_IDX_BX = (PG_CG_IDX_BX & DMD.DPIN96_OMNI.PG_CG_IDX_BX_PG_CG_IDX_BX) >> DMD.DPIN96_OMNI.PG_CG_IDX_BX_PG_CG_IDX_BX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_BX)[-1:])]

################################################################################
#
class PG_CG_IDX_BY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_BY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_BY):

        FIELD_PG_CG_IDX_BY = (PG_CG_IDX_BY & DMD.DPIN96_OMNI.PG_CG_IDX_BY_PG_CG_IDX_BY) >> DMD.DPIN96_OMNI.PG_CG_IDX_BY_PG_CG_IDX_BY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_BY)[-1:])]

################################################################################
#
class PG_CG_IDX_BZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_BZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_BZ):

        FIELD_PG_CG_IDX_BZ = (PG_CG_IDX_BZ & DMD.DPIN96_OMNI.PG_CG_IDX_BZ_PG_CG_IDX_BZ) >> DMD.DPIN96_OMNI.PG_CG_IDX_BZ_PG_CG_IDX_BZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_BZ)[-1:])]

################################################################################
#
class PG_CG_IDX_CX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_CX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_CX):

        FIELD_PG_CG_IDX_CX = (PG_CG_IDX_CX & DMD.DPIN96_OMNI.PG_CG_IDX_CX_PG_CG_IDX_CX) >> DMD.DPIN96_OMNI.PG_CG_IDX_CX_PG_CG_IDX_CX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_CX)[-1:])]

################################################################################
#
class PG_CG_IDX_CY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_CY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_CY):

        FIELD_PG_CG_IDX_CY = (PG_CG_IDX_CY & DMD.DPIN96_OMNI.PG_CG_IDX_CY_PG_CG_IDX_CY) >> DMD.DPIN96_OMNI.PG_CG_IDX_CY_PG_CG_IDX_CY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_CY)[-1:])]

################################################################################
#
class PG_CG_IDX_CZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_CZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_CZ):

        FIELD_PG_CG_IDX_CZ = (PG_CG_IDX_CZ & DMD.DPIN96_OMNI.PG_CG_IDX_CZ_PG_CG_IDX_CZ) >> DMD.DPIN96_OMNI.PG_CG_IDX_CZ_PG_CG_IDX_CZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_CZ)[-1:])]

################################################################################
#
class PG_CG_IDX_DX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_DX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_DX):

        FIELD_PG_CG_IDX_DX = (PG_CG_IDX_DX & DMD.DPIN96_OMNI.PG_CG_IDX_DX_PG_CG_IDX_DX) >> DMD.DPIN96_OMNI.PG_CG_IDX_DX_PG_CG_IDX_DX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_DX)[-1:])]

################################################################################
#
class PG_CG_IDX_DY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_DY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_DY):

        FIELD_PG_CG_IDX_DY = (PG_CG_IDX_DY & DMD.DPIN96_OMNI.PG_CG_IDX_DY_PG_CG_IDX_DY) >> DMD.DPIN96_OMNI.PG_CG_IDX_DY_PG_CG_IDX_DY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_DY)[-1:])]

################################################################################
#
class PG_CG_IDX_DZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_DZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_DZ):

        FIELD_PG_CG_IDX_DZ = (PG_CG_IDX_DZ & DMD.DPIN96_OMNI.PG_CG_IDX_DZ_PG_CG_IDX_DZ) >> DMD.DPIN96_OMNI.PG_CG_IDX_DZ_PG_CG_IDX_DZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_DZ)[-1:])]

################################################################################
#
class PG_CG_IDX_EX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_EX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_EX):

        FIELD_PG_CG_IDX_EX = (PG_CG_IDX_EX & DMD.DPIN96_OMNI.PG_CG_IDX_EX_PG_CG_IDX_EX) >> DMD.DPIN96_OMNI.PG_CG_IDX_EX_PG_CG_IDX_EX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_EX)[-1:])]

################################################################################
#
class PG_CG_IDX_EY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_EY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_EY):

        FIELD_PG_CG_IDX_EY = (PG_CG_IDX_EY & DMD.DPIN96_OMNI.PG_CG_IDX_EY_PG_CG_IDX_EY) >> DMD.DPIN96_OMNI.PG_CG_IDX_EY_PG_CG_IDX_EY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_EY)[-1:])]

################################################################################
#
class PG_CG_IDX_EZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_EZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_EZ):

        FIELD_PG_CG_IDX_EZ = (PG_CG_IDX_EZ & DMD.DPIN96_OMNI.PG_CG_IDX_EZ_PG_CG_IDX_EZ) >> DMD.DPIN96_OMNI.PG_CG_IDX_EZ_PG_CG_IDX_EZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_EZ)[-1:])]

################################################################################
#
class PG_CG_IDX_FX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_FX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_FX):

        FIELD_PG_CG_IDX_FX = (PG_CG_IDX_FX & DMD.DPIN96_OMNI.PG_CG_IDX_FX_PG_CG_IDX_FX) >> DMD.DPIN96_OMNI.PG_CG_IDX_FX_PG_CG_IDX_FX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_FX)[-1:])]

################################################################################
#
class PG_CG_IDX_FY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_FY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_FY):

        FIELD_PG_CG_IDX_FY = (PG_CG_IDX_FY & DMD.DPIN96_OMNI.PG_CG_IDX_FY_PG_CG_IDX_FY) >> DMD.DPIN96_OMNI.PG_CG_IDX_FY_PG_CG_IDX_FY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_FY)[-1:])]

################################################################################
#
class PG_CG_IDX_FZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_IDX_FZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_IDX_FZ):

        FIELD_PG_CG_IDX_FZ = (PG_CG_IDX_FZ & DMD.DPIN96_OMNI.PG_CG_IDX_FZ_PG_CG_IDX_FZ) >> DMD.DPIN96_OMNI.PG_CG_IDX_FZ_PG_CG_IDX_FZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_IDX_FZ)[-1:])]

################################################################################
#
class PG_CG_PRE_AX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_AX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_AX):

        FIELD_PG_CG_PRE_AX = (PG_CG_PRE_AX & DMD.DPIN96_OMNI.PG_CG_PRE_AX_PG_CG_PRE_AX) >> DMD.DPIN96_OMNI.PG_CG_PRE_AX_PG_CG_PRE_AX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_AX)[-4:])]

################################################################################
#
class PG_CG_PRE_AY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_AY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_AY):

        FIELD_PG_CG_PRE_AY = (PG_CG_PRE_AY & DMD.DPIN96_OMNI.PG_CG_PRE_AY_PG_CG_PRE_AY) >> DMD.DPIN96_OMNI.PG_CG_PRE_AY_PG_CG_PRE_AY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_AY)[-4:])]

################################################################################
#
class PG_CG_PRE_AZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_AZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_AZ):

        FIELD_PG_CG_PRE_AZ = (PG_CG_PRE_AZ & DMD.DPIN96_OMNI.PG_CG_PRE_AZ_PG_CG_PRE_AZ) >> DMD.DPIN96_OMNI.PG_CG_PRE_AZ_PG_CG_PRE_AZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_AZ)[-2:])]

################################################################################
#
class PG_CG_PRE_BX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_BX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_BX):

        FIELD_PG_CG_PRE_BX = (PG_CG_PRE_BX & DMD.DPIN96_OMNI.PG_CG_PRE_BX_PG_CG_PRE_BX) >> DMD.DPIN96_OMNI.PG_CG_PRE_BX_PG_CG_PRE_BX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_BX)[-4:])]

################################################################################
#
class PG_CG_PRE_BY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_BY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_BY):

        FIELD_PG_CG_PRE_BY = (PG_CG_PRE_BY & DMD.DPIN96_OMNI.PG_CG_PRE_BY_PG_CG_PRE_BY) >> DMD.DPIN96_OMNI.PG_CG_PRE_BY_PG_CG_PRE_BY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_BY)[-4:])]

################################################################################
#
class PG_CG_PRE_BZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_BZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_BZ):

        FIELD_PG_CG_PRE_BZ = (PG_CG_PRE_BZ & DMD.DPIN96_OMNI.PG_CG_PRE_BZ_PG_CG_PRE_BZ) >> DMD.DPIN96_OMNI.PG_CG_PRE_BZ_PG_CG_PRE_BZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_BZ)[-2:])]

################################################################################
#
class PG_CG_PRE_CX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_CX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_CX):

        FIELD_PG_CG_PRE_CX = (PG_CG_PRE_CX & DMD.DPIN96_OMNI.PG_CG_PRE_CX_PG_CG_PRE_CX) >> DMD.DPIN96_OMNI.PG_CG_PRE_CX_PG_CG_PRE_CX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_CX)[-4:])]

################################################################################
#
class PG_CG_PRE_CY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_CY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_CY):

        FIELD_PG_CG_PRE_CY = (PG_CG_PRE_CY & DMD.DPIN96_OMNI.PG_CG_PRE_CY_PG_CG_PRE_CY) >> DMD.DPIN96_OMNI.PG_CG_PRE_CY_PG_CG_PRE_CY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_CY)[-4:])]

################################################################################
#
class PG_CG_PRE_CZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_CZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_CZ):

        FIELD_PG_CG_PRE_CZ = (PG_CG_PRE_CZ & DMD.DPIN96_OMNI.PG_CG_PRE_CZ_PG_CG_PRE_CZ) >> DMD.DPIN96_OMNI.PG_CG_PRE_CZ_PG_CG_PRE_CZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_CZ)[-2:])]

################################################################################
#
class PG_CG_PRE_DX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_DX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_DX):

        FIELD_PG_CG_PRE_DX = (PG_CG_PRE_DX & DMD.DPIN96_OMNI.PG_CG_PRE_DX_PG_CG_PRE_DX) >> DMD.DPIN96_OMNI.PG_CG_PRE_DX_PG_CG_PRE_DX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_DX)[-4:])]

################################################################################
#
class PG_CG_PRE_DY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_DY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_DY):

        FIELD_PG_CG_PRE_DY = (PG_CG_PRE_DY & DMD.DPIN96_OMNI.PG_CG_PRE_DY_PG_CG_PRE_DY) >> DMD.DPIN96_OMNI.PG_CG_PRE_DY_PG_CG_PRE_DY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_DY)[-4:])]

################################################################################
#
class PG_CG_PRE_DZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_DZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_DZ):

        FIELD_PG_CG_PRE_DZ = (PG_CG_PRE_DZ & DMD.DPIN96_OMNI.PG_CG_PRE_DZ_PG_CG_PRE_DZ) >> DMD.DPIN96_OMNI.PG_CG_PRE_DZ_PG_CG_PRE_DZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_DZ)[-2:])]

################################################################################
#
class PG_CG_PRE_EX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_EX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_EX):

        FIELD_PG_CG_PRE_EX = (PG_CG_PRE_EX & DMD.DPIN96_OMNI.PG_CG_PRE_EX_PG_CG_PRE_EX) >> DMD.DPIN96_OMNI.PG_CG_PRE_EX_PG_CG_PRE_EX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_EX)[-4:])]

################################################################################
#
class PG_CG_PRE_EY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_EY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_EY):

        FIELD_PG_CG_PRE_EY = (PG_CG_PRE_EY & DMD.DPIN96_OMNI.PG_CG_PRE_EY_PG_CG_PRE_EY) >> DMD.DPIN96_OMNI.PG_CG_PRE_EY_PG_CG_PRE_EY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_EY)[-4:])]

################################################################################
#
class PG_CG_PRE_EZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_EZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_EZ):

        FIELD_PG_CG_PRE_EZ = (PG_CG_PRE_EZ & DMD.DPIN96_OMNI.PG_CG_PRE_EZ_PG_CG_PRE_EZ) >> DMD.DPIN96_OMNI.PG_CG_PRE_EZ_PG_CG_PRE_EZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_EZ)[-2:])]

################################################################################
#
class PG_CG_PRE_FX:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_FX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_FX):

        FIELD_PG_CG_PRE_FX = (PG_CG_PRE_FX & DMD.DPIN96_OMNI.PG_CG_PRE_FX_PG_CG_PRE_FX) >> DMD.DPIN96_OMNI.PG_CG_PRE_FX_PG_CG_PRE_FX_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_FX)[-4:])]

################################################################################
#
class PG_CG_PRE_FY:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_FY',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_FY):

        FIELD_PG_CG_PRE_FY = (PG_CG_PRE_FY & DMD.DPIN96_OMNI.PG_CG_PRE_FY_PG_CG_PRE_FY) >> DMD.DPIN96_OMNI.PG_CG_PRE_FY_PG_CG_PRE_FY_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_FY)[-4:])]

################################################################################
#
class PG_CG_PRE_FZ:

    @staticmethod
    def description():
        return ['%13s' % ('PG_CG_PRE_FZ',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_CG_PRE_FZ):

        FIELD_PG_CG_PRE_FZ = (PG_CG_PRE_FZ & DMD.DPIN96_OMNI.PG_CG_PRE_FZ_PG_CG_PRE_FZ) >> DMD.DPIN96_OMNI.PG_CG_PRE_FZ_PG_CG_PRE_FZ_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_CG_PRE_FZ)[-2:])]

################################################################################
#
class PG_CLR_FLG0:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CLR_FLG0',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CLR_FLG0):

        FIELD_PG_CLR_FLG0 = (PG_CLR_FLG0 & DMD.DPIN96_OMNI.PG_CLR_FLG0_PG_CLR_FLG0) >> DMD.DPIN96_OMNI.PG_CLR_FLG0_PG_CLR_FLG0_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CLR_FLG0)[-8:])]

################################################################################
#
class PG_CLR_FLG1:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CLR_FLG1',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CLR_FLG1):

        FIELD_PG_CLR_FLG1 = (PG_CLR_FLG1 & DMD.DPIN96_OMNI.PG_CLR_FLG1_PG_CLR_FLG1) >> DMD.DPIN96_OMNI.PG_CLR_FLG1_PG_CLR_FLG1_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CLR_FLG1)[-2:])]

################################################################################
#
class PG_COM_RAM0:

    @staticmethod
    def description():
        return ['%12s' % ('PG_COM_RAM0',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_COM_RAM0):

        FIELD_PG_COM_RAM0 = (PG_COM_RAM0 & DMD.DPIN96_OMNI.PG_COM_RAM0_PG_COM_RAM0) >> DMD.DPIN96_OMNI.PG_COM_RAM0_PG_COM_RAM0_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_COM_RAM0)[-8:])]

################################################################################
#
class PG_COM_RAM1:

    @staticmethod
    def description():
        return ['%12s' % ('PG_COM_RAM1',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_COM_RAM1):

        FIELD_PG_COM_RAM1 = (PG_COM_RAM1 & DMD.DPIN96_OMNI.PG_COM_RAM1_PG_COM_RAM1) >> DMD.DPIN96_OMNI.PG_COM_RAM1_PG_COM_RAM1_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_COM_RAM1)[-2:])]

################################################################################
#
class PG_COM_RAM_ADD_CNTR:

    @staticmethod
    def description():
        return ['%20s' % ('PG_COM_RAM_ADD_CNTR',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_COM_RAM_ADD_CNTR):

        FIELD_PG_COM_RAM_ADD_CNTR = (PG_COM_RAM_ADD_CNTR & DMD.DPIN96_OMNI.PG_COM_RAM_ADD_CNTR_PG_COM_RAM_ADD_CNTR) >> DMD.DPIN96_OMNI.PG_COM_RAM_ADD_CNTR_PG_COM_RAM_ADD_CNTR_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_COM_RAM_ADD_CNTR)[-3:])]

################################################################################
#
class PG_CYC_CMP:

    @staticmethod
    def description():
        return ['%11s' % ('PG_CYC_CMP',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_CYC_CMP):

        FIELD_PG_CYC_CMP = (PG_CYC_CMP & DMD.DPIN96_OMNI.PG_CYC_CMP_PG_CYC_CMP) >> DMD.DPIN96_OMNI.PG_CYC_CMP_PG_CYC_CMP_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_CYC_CMP)[-8:])]

################################################################################
#
class PG_CYC_CMP_STOP_EN:

    @staticmethod
    def description():
        return ['%19s' % ('PG_CYC_CMP_STOP_EN',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_CYC_CMP_STOP_EN):

        FIELD_PG_CYC_CMP_STOP_EN = (PG_CYC_CMP_STOP_EN & DMD.DPIN96_OMNI.PG_CYC_CMP_STOP_EN_PG_CYC_CMP_STOP_EN) >> DMD.DPIN96_OMNI.PG_CYC_CMP_STOP_EN_PG_CYC_CMP_STOP_EN_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_CYC_CMP_STOP_EN)[-1:])]

################################################################################
#
class PG_CYC_CNTR:

    @staticmethod
    def description():
        return ['%12s' % ('PG_CYC_CNTR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_CYC_CNTR):

        FIELD_PG_CYC_CNTR = (PG_CYC_CNTR & DMD.DPIN96_OMNI.PG_CYC_CNTR_PG_CYC_CNTR) >> DMD.DPIN96_OMNI.PG_CYC_CNTR_PG_CYC_CNTR_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_CYC_CNTR)[-8:])]

################################################################################
#
class PG_CYC_MOD:

    @staticmethod
    def description():
        return ['%11s' % ('PG_CYC_MOD',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_CYC_MOD):

        FIELD_PG_CYC_MOD = (PG_CYC_MOD & DMD.DPIN96_OMNI.PG_CYC_MOD_PG_CYC_MOD) >> DMD.DPIN96_OMNI.PG_CYC_MOD_PG_CYC_MOD_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_CYC_MOD)[-1:])]

################################################################################
#
class PG_DBG_CMP:

    @staticmethod
    def description():
        return ['%11s' % ('PG_DBG_CMP',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_DBG_CMP):

        FIELD_PG_DBG_CMP = (PG_DBG_CMP & DMD.DPIN96_OMNI.PG_DBG_CMP_PG_DBG_CMP) >> DMD.DPIN96_OMNI.PG_DBG_CMP_PG_DBG_CMP_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_DBG_CMP)[-8:])]

################################################################################
#
class PG_DBG_MOD:

    @staticmethod
    def description():
        return ['%11s%11s%11s%11s%11s%11s%11s%15s' % ('PG_DBG_LC0', 'PG_DBG_LC1', 'PG_DBG_LC2', 'PG_DBG_LC3', 'PG_DBG_RPT', 'PG_DBG_MAT', 'PG_DBG_REF', 'PG_DBG_LVM_CYC'),'%11s%11s%11s%11s%11s%11s%11s%15s' % ('----------', '----------', '----------', '----------', '----------', '----------', '----------', '--------------')]

    @staticmethod
    def decode(PG_DBG_MOD):

        FIELD_PG_DBG_LC0 = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC0) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC0_OFFSET
        FIELD_PG_DBG_LC1 = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC1) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC1_OFFSET
        FIELD_PG_DBG_LC2 = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC2) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC2_OFFSET
        FIELD_PG_DBG_LC3 = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC3) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LC3_OFFSET
        FIELD_PG_DBG_RPT = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_RPT) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_RPT_OFFSET
        FIELD_PG_DBG_MAT = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_MAT) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_MAT_OFFSET
        FIELD_PG_DBG_REF = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_REF) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_REF_OFFSET
        FIELD_PG_DBG_LVM_CYC = (PG_DBG_MOD & DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LVM_CYC) >> DMD.DPIN96_OMNI.PG_DBG_MOD_PG_DBG_LVM_CYC_OFFSET

        return ['%11s%11s%11s%11s%11s%11s%11s%15s' % (ltoa(FIELD_PG_DBG_LC0)[-1:],ltoa(FIELD_PG_DBG_LC1)[-1:],ltoa(FIELD_PG_DBG_LC2)[-1:],ltoa(FIELD_PG_DBG_LC3)[-1:],ltoa(FIELD_PG_DBG_RPT)[-1:],ltoa(FIELD_PG_DBG_MAT)[-1:],ltoa(FIELD_PG_DBG_REF)[-1:],ltoa(FIELD_PG_DBG_LVM_CYC)[-1:])]

################################################################################
#
class PG_DBM_ADD_MAX:

    @staticmethod
    def description():
        return ['%15s' % ('PG_DBM_ADD_MAX',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_DBM_ADD_MAX):

        FIELD_PG_DBM_ADD_MAX = (PG_DBM_ADD_MAX & DMD.DPIN96_OMNI.PG_DBM_ADD_MAX_PG_DBM_ADD_MAX) >> DMD.DPIN96_OMNI.PG_DBM_ADD_MAX_PG_DBM_ADD_MAX_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_DBM_ADD_MAX)[-8:])]

################################################################################
#
class PG_DBM_ADD_MIN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_DBM_ADD_MIN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_DBM_ADD_MIN):

        FIELD_PG_DBM_ADD_MIN = (PG_DBM_ADD_MIN & DMD.DPIN96_OMNI.PG_DBM_ADD_MIN_PG_DBM_ADD_MIN) >> DMD.DPIN96_OMNI.PG_DBM_ADD_MIN_PG_DBM_ADD_MIN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_DBM_ADD_MIN)[-8:])]

################################################################################
#
class PG_DBM_ADD_MX:

    @staticmethod
    def description():
        return ['%14s' % ('PG_DBM_ADD_MX',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_DBM_ADD_MX):

        FIELD_PG_DBM_ADD_MX = (PG_DBM_ADD_MX & DMD.DPIN96_OMNI.PG_DBM_ADD_MX_PG_DBM_ADD_MX) >> DMD.DPIN96_OMNI.PG_DBM_ADD_MX_PG_DBM_ADD_MX_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_DBM_ADD_MX)[-2:])]

################################################################################
#
class PG_DBM_ADD_SRC:

    @staticmethod
    def description():
        return ['%15s' % ('PG_DBM_ADD_SRC',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_DBM_ADD_SRC):

        FIELD_PG_DBM_ADD_SRC = (PG_DBM_ADD_SRC & DMD.DPIN96_OMNI.PG_DBM_ADD_SRC_PG_DBM_ADD_SRC) >> DMD.DPIN96_OMNI.PG_DBM_ADD_SRC_PG_DBM_ADD_SRC_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_DBM_ADD_SRC)[-1:])]

################################################################################
#
class PG_DB_DRV_EM_BTM_IN:

    @staticmethod
    def description():
        return ['%20s' % ('PG_DB_DRV_EM_BTM_IN',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_DB_DRV_EM_BTM_IN):

        FIELD_PG_DB_DRV_EM_BTM_IN = (PG_DB_DRV_EM_BTM_IN & DMD.DPIN96_OMNI.PG_DB_DRV_EM_BTM_IN_PG_DB_DRV_EM_BTM_IN) >> DMD.DPIN96_OMNI.PG_DB_DRV_EM_BTM_IN_PG_DB_DRV_EM_BTM_IN_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_DB_DRV_EM_BTM_IN)[-1:])]

################################################################################
#
class PG_DB_DRV_EM_BTM_OUT:

    @staticmethod
    def description():
        return ['%21s' % ('PG_DB_DRV_EM_BTM_OUT',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_DB_DRV_EM_BTM_OUT):

        FIELD_PG_DB_DRV_EM_BTM_OUT = (PG_DB_DRV_EM_BTM_OUT & DMD.DPIN96_OMNI.PG_DB_DRV_EM_BTM_OUT_PG_DB_DRV_EM_BTM_OUT) >> DMD.DPIN96_OMNI.PG_DB_DRV_EM_BTM_OUT_PG_DB_DRV_EM_BTM_OUT_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_DB_DRV_EM_BTM_OUT)[-1:])]

################################################################################
#
class PG_DB_DRV_EM_TOP_IN:

    @staticmethod
    def description():
        return ['%20s' % ('PG_DB_DRV_EM_TOP_IN',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_DB_DRV_EM_TOP_IN):

        FIELD_PG_DB_DRV_EM_TOP_IN = (PG_DB_DRV_EM_TOP_IN & DMD.DPIN96_OMNI.PG_DB_DRV_EM_TOP_IN_PG_DB_DRV_EM_TOP_IN) >> DMD.DPIN96_OMNI.PG_DB_DRV_EM_TOP_IN_PG_DB_DRV_EM_TOP_IN_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_DB_DRV_EM_TOP_IN)[-1:])]

################################################################################
#
class PG_DB_DRV_EM_TOP_OUT:

    @staticmethod
    def description():
        return ['%21s' % ('PG_DB_DRV_EM_TOP_OUT',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_DB_DRV_EM_TOP_OUT):

        FIELD_PG_DB_DRV_EM_TOP_OUT = (PG_DB_DRV_EM_TOP_OUT & DMD.DPIN96_OMNI.PG_DB_DRV_EM_TOP_OUT_PG_DB_DRV_EM_TOP_OUT) >> DMD.DPIN96_OMNI.PG_DB_DRV_EM_TOP_OUT_PG_DB_DRV_EM_TOP_OUT_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_DB_DRV_EM_TOP_OUT)[-1:])]

################################################################################
#
class PG_DEL_MX:

    @staticmethod
    def description():
        return ['%10s' % ('PG_DEL_MX',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PG_DEL_MX):

        FIELD_PG_DEL_MX = (PG_DEL_MX & DMD.DPIN96_OMNI.PG_DEL_MX_PG_DEL_MX) >> DMD.DPIN96_OMNI.PG_DEL_MX_PG_DEL_MX_OFFSET

        return ['%10s' % (ltoa(FIELD_PG_DEL_MX)[-1:])]

################################################################################
#
class PG_DG_MX_COIN_IN_X_M:

    @staticmethod
    def description():
        return ['%21s' % ('PG_DG_MX_COIN_IN_X_M',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_DG_MX_COIN_IN_X_M):

        FIELD_PG_DG_MX_COIN_IN_X_M = (PG_DG_MX_COIN_IN_X_M & DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_X_M_PG_DG_MX_COIN_IN_X_M) >> DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_X_M_PG_DG_MX_COIN_IN_X_M_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_DG_MX_COIN_IN_X_M)[-2:])]

################################################################################
#
class PG_DG_MX_COIN_IN_X_N:

    @staticmethod
    def description():
        return ['%21s' % ('PG_DG_MX_COIN_IN_X_N',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_DG_MX_COIN_IN_X_N):

        FIELD_PG_DG_MX_COIN_IN_X_N = (PG_DG_MX_COIN_IN_X_N & DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_X_N_PG_DG_MX_COIN_IN_X_N) >> DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_X_N_PG_DG_MX_COIN_IN_X_N_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_DG_MX_COIN_IN_X_N)[-2:])]

################################################################################
#
class PG_DG_MX_COIN_IN_Y_M:

    @staticmethod
    def description():
        return ['%21s' % ('PG_DG_MX_COIN_IN_Y_M',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_DG_MX_COIN_IN_Y_M):

        FIELD_PG_DG_MX_COIN_IN_Y_M = (PG_DG_MX_COIN_IN_Y_M & DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_Y_M_PG_DG_MX_COIN_IN_Y_M) >> DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_Y_M_PG_DG_MX_COIN_IN_Y_M_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_DG_MX_COIN_IN_Y_M)[-2:])]

################################################################################
#
class PG_DG_MX_COIN_IN_Y_N:

    @staticmethod
    def description():
        return ['%21s' % ('PG_DG_MX_COIN_IN_Y_N',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_DG_MX_COIN_IN_Y_N):

        FIELD_PG_DG_MX_COIN_IN_Y_N = (PG_DG_MX_COIN_IN_Y_N & DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_Y_N_PG_DG_MX_COIN_IN_Y_N) >> DMD.DPIN96_OMNI.PG_DG_MX_COIN_IN_Y_N_PG_DG_MX_COIN_IN_Y_N_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_DG_MX_COIN_IN_Y_N)[-2:])]

################################################################################
#
class PG_DG_MX_IN_J_M:

    @staticmethod
    def description():
        return ['%16s' % ('PG_DG_MX_IN_J_M',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_DG_MX_IN_J_M):

        FIELD_PG_DG_MX_IN_J_M = (PG_DG_MX_IN_J_M & DMD.DPIN96_OMNI.PG_DG_MX_IN_J_M_PG_DG_MX_IN_J_M) >> DMD.DPIN96_OMNI.PG_DG_MX_IN_J_M_PG_DG_MX_IN_J_M_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_DG_MX_IN_J_M)[-2:])]

################################################################################
#
class PG_DG_MX_IN_J_N:

    @staticmethod
    def description():
        return ['%16s' % ('PG_DG_MX_IN_J_N',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_DG_MX_IN_J_N):

        FIELD_PG_DG_MX_IN_J_N = (PG_DG_MX_IN_J_N & DMD.DPIN96_OMNI.PG_DG_MX_IN_J_N_PG_DG_MX_IN_J_N) >> DMD.DPIN96_OMNI.PG_DG_MX_IN_J_N_PG_DG_MX_IN_J_N_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_DG_MX_IN_J_N)[-2:])]

################################################################################
#
class PG_DG_MX_IN_K_M:

    @staticmethod
    def description():
        return ['%16s' % ('PG_DG_MX_IN_K_M',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_DG_MX_IN_K_M):

        FIELD_PG_DG_MX_IN_K_M = (PG_DG_MX_IN_K_M & DMD.DPIN96_OMNI.PG_DG_MX_IN_K_M_PG_DG_MX_IN_K_M) >> DMD.DPIN96_OMNI.PG_DG_MX_IN_K_M_PG_DG_MX_IN_K_M_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_DG_MX_IN_K_M)[-2:])]

################################################################################
#
class PG_DG_MX_IN_K_N:

    @staticmethod
    def description():
        return ['%16s' % ('PG_DG_MX_IN_K_N',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_DG_MX_IN_K_N):

        FIELD_PG_DG_MX_IN_K_N = (PG_DG_MX_IN_K_N & DMD.DPIN96_OMNI.PG_DG_MX_IN_K_N_PG_DG_MX_IN_K_N) >> DMD.DPIN96_OMNI.PG_DG_MX_IN_K_N_PG_DG_MX_IN_K_N_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_DG_MX_IN_K_N)[-2:])]

################################################################################
#
class PG_DG_RAM0_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM0_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM0_M):

        FIELD_PG_DG_RAM0_M = (PG_DG_RAM0_M & DMD.DPIN96_OMNI.PG_DG_RAM0_M_PG_DG_RAM0_M) >> DMD.DPIN96_OMNI.PG_DG_RAM0_M_PG_DG_RAM0_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM0_M)[-5:])]

################################################################################
#
class PG_DG_RAM0_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM0_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM0_N):

        FIELD_PG_DG_RAM0_N = (PG_DG_RAM0_N & DMD.DPIN96_OMNI.PG_DG_RAM0_N_PG_DG_RAM0_N) >> DMD.DPIN96_OMNI.PG_DG_RAM0_N_PG_DG_RAM0_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM0_N)[-5:])]

################################################################################
#
class PG_DG_RAM1_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM1_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM1_M):

        FIELD_PG_DG_RAM1_M = (PG_DG_RAM1_M & DMD.DPIN96_OMNI.PG_DG_RAM1_M_PG_DG_RAM1_M) >> DMD.DPIN96_OMNI.PG_DG_RAM1_M_PG_DG_RAM1_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM1_M)[-5:])]

################################################################################
#
class PG_DG_RAM1_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM1_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM1_N):

        FIELD_PG_DG_RAM1_N = (PG_DG_RAM1_N & DMD.DPIN96_OMNI.PG_DG_RAM1_N_PG_DG_RAM1_N) >> DMD.DPIN96_OMNI.PG_DG_RAM1_N_PG_DG_RAM1_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM1_N)[-5:])]

################################################################################
#
class PG_DG_RAM2_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM2_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM2_M):

        FIELD_PG_DG_RAM2_M = (PG_DG_RAM2_M & DMD.DPIN96_OMNI.PG_DG_RAM2_M_PG_DG_RAM2_M) >> DMD.DPIN96_OMNI.PG_DG_RAM2_M_PG_DG_RAM2_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM2_M)[-5:])]

################################################################################
#
class PG_DG_RAM2_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM2_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM2_N):

        FIELD_PG_DG_RAM2_N = (PG_DG_RAM2_N & DMD.DPIN96_OMNI.PG_DG_RAM2_N_PG_DG_RAM2_N) >> DMD.DPIN96_OMNI.PG_DG_RAM2_N_PG_DG_RAM2_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM2_N)[-5:])]

################################################################################
#
class PG_DG_RAM3_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM3_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM3_M):

        FIELD_PG_DG_RAM3_M = (PG_DG_RAM3_M & DMD.DPIN96_OMNI.PG_DG_RAM3_M_PG_DG_RAM3_M) >> DMD.DPIN96_OMNI.PG_DG_RAM3_M_PG_DG_RAM3_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM3_M)[-5:])]

################################################################################
#
class PG_DG_RAM3_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM3_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM3_N):

        FIELD_PG_DG_RAM3_N = (PG_DG_RAM3_N & DMD.DPIN96_OMNI.PG_DG_RAM3_N_PG_DG_RAM3_N) >> DMD.DPIN96_OMNI.PG_DG_RAM3_N_PG_DG_RAM3_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM3_N)[-5:])]

################################################################################
#
class PG_DG_RAM4_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM4_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM4_M):

        FIELD_PG_DG_RAM4_M = (PG_DG_RAM4_M & DMD.DPIN96_OMNI.PG_DG_RAM4_M_PG_DG_RAM4_M) >> DMD.DPIN96_OMNI.PG_DG_RAM4_M_PG_DG_RAM4_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM4_M)[-5:])]

################################################################################
#
class PG_DG_RAM4_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM4_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM4_N):

        FIELD_PG_DG_RAM4_N = (PG_DG_RAM4_N & DMD.DPIN96_OMNI.PG_DG_RAM4_N_PG_DG_RAM4_N) >> DMD.DPIN96_OMNI.PG_DG_RAM4_N_PG_DG_RAM4_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM4_N)[-5:])]

################################################################################
#
class PG_DG_RAM5_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM5_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM5_M):

        FIELD_PG_DG_RAM5_M = (PG_DG_RAM5_M & DMD.DPIN96_OMNI.PG_DG_RAM5_M_PG_DG_RAM5_M) >> DMD.DPIN96_OMNI.PG_DG_RAM5_M_PG_DG_RAM5_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM5_M)[-5:])]

################################################################################
#
class PG_DG_RAM5_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM5_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM5_N):

        FIELD_PG_DG_RAM5_N = (PG_DG_RAM5_N & DMD.DPIN96_OMNI.PG_DG_RAM5_N_PG_DG_RAM5_N) >> DMD.DPIN96_OMNI.PG_DG_RAM5_N_PG_DG_RAM5_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM5_N)[-5:])]

################################################################################
#
class PG_DG_RAM6_M:

    @staticmethod
    def description():
        return ['%14s%14s%12s%14s' % ('PG_ALU_FUNC_M', 'PG_SHFT_SEL_M', 'PG_DG_OUT_M', 'PG_DBM_SEL1_M'),'%14s%14s%12s%14s' % ('-------------', '-------------', '-----------', '-------------')]

    @staticmethod
    def decode(PG_DG_RAM6_M):

        FIELD_PG_ALU_FUNC_M = (PG_DG_RAM6_M & DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_ALU_FUNC_M) >> DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_ALU_FUNC_M_OFFSET
        FIELD_PG_SHFT_SEL_M = (PG_DG_RAM6_M & DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_SHFT_SEL_M) >> DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_SHFT_SEL_M_OFFSET
        FIELD_PG_DG_OUT_M = (PG_DG_RAM6_M & DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_DG_OUT_M) >> DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_DG_OUT_M_OFFSET
        FIELD_PG_DBM_SEL1_M = (PG_DG_RAM6_M & DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_DBM_SEL1_M) >> DMD.DPIN96_OMNI.PG_DG_RAM6_M_PG_DBM_SEL1_M_OFFSET

        return ['%14s%14s%12s%14s' % (ltoa(FIELD_PG_ALU_FUNC_M)[-1:],ltoa(FIELD_PG_SHFT_SEL_M)[-1:],ltoa(FIELD_PG_DG_OUT_M)[-1:],ltoa(FIELD_PG_DBM_SEL1_M)[-1:])]

################################################################################
#
class PG_DG_RAM6_N:

    @staticmethod
    def description():
        return ['%14s%14s%12s%14s' % ('PG_ALU_FUNC_N', 'PG_SHFT_SEL_N', 'PG_DG_OUT_N', 'PG_DBM_SEL1_N'),'%14s%14s%12s%14s' % ('-------------', '-------------', '-----------', '-------------')]

    @staticmethod
    def decode(PG_DG_RAM6_N):

        FIELD_PG_ALU_FUNC_N = (PG_DG_RAM6_N & DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_ALU_FUNC_N) >> DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_ALU_FUNC_N_OFFSET
        FIELD_PG_SHFT_SEL_N = (PG_DG_RAM6_N & DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_SHFT_SEL_N) >> DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_SHFT_SEL_N_OFFSET
        FIELD_PG_DG_OUT_N = (PG_DG_RAM6_N & DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_DG_OUT_N) >> DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_DG_OUT_N_OFFSET
        FIELD_PG_DBM_SEL1_N = (PG_DG_RAM6_N & DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_DBM_SEL1_N) >> DMD.DPIN96_OMNI.PG_DG_RAM6_N_PG_DBM_SEL1_N_OFFSET

        return ['%14s%14s%12s%14s' % (ltoa(FIELD_PG_ALU_FUNC_N)[-1:],ltoa(FIELD_PG_SHFT_SEL_N)[-1:],ltoa(FIELD_PG_DG_OUT_N)[-1:],ltoa(FIELD_PG_DBM_SEL1_N)[-1:])]

################################################################################
#
class PG_DG_RAM7_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM7_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM7_M):

        FIELD_PG_DG_RAM7_M = (PG_DG_RAM7_M & DMD.DPIN96_OMNI.PG_DG_RAM7_M_PG_DG_RAM7_M) >> DMD.DPIN96_OMNI.PG_DG_RAM7_M_PG_DG_RAM7_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM7_M)[-5:])]

################################################################################
#
class PG_DG_RAM7_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM7_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM7_N):

        FIELD_PG_DG_RAM7_N = (PG_DG_RAM7_N & DMD.DPIN96_OMNI.PG_DG_RAM7_N_PG_DG_RAM7_N) >> DMD.DPIN96_OMNI.PG_DG_RAM7_N_PG_DG_RAM7_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM7_N)[-5:])]

################################################################################
#
class PG_DG_RAM8_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM8_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM8_M):

        FIELD_PG_DG_RAM8_M = (PG_DG_RAM8_M & DMD.DPIN96_OMNI.PG_DG_RAM8_M_PG_DG_RAM8_M) >> DMD.DPIN96_OMNI.PG_DG_RAM8_M_PG_DG_RAM8_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM8_M)[-5:])]

################################################################################
#
class PG_DG_RAM8_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_DG_RAM8_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_DG_RAM8_N):

        FIELD_PG_DG_RAM8_N = (PG_DG_RAM8_N & DMD.DPIN96_OMNI.PG_DG_RAM8_N_PG_DG_RAM8_N) >> DMD.DPIN96_OMNI.PG_DG_RAM8_N_PG_DG_RAM8_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_DG_RAM8_N)[-5:])]

################################################################################
#
class PG_DRAM_BSY_BACK_DEL:

    @staticmethod
    def description():
        return ['%21s' % ('PG_DRAM_BSY_BACK_DEL',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_BACK_DEL):

        FIELD_PG_DRAM_BSY_BACK_DEL = (PG_DRAM_BSY_BACK_DEL & DMD.DPIN96_OMNI.PG_DRAM_BSY_BACK_DEL_PG_DRAM_BSY_BACK_DEL) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_BACK_DEL_PG_DRAM_BSY_BACK_DEL_OFFSET

        return ['%21s' % (ltoa(FIELD_PG_DRAM_BSY_BACK_DEL)[-2:])]

################################################################################
#
class PG_DRAM_BSY_BACK_OUT_DEL:

    @staticmethod
    def description():
        return ['%25s' % ('PG_DRAM_BSY_BACK_OUT_DEL',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_BACK_OUT_DEL):

        FIELD_PG_DRAM_BSY_BACK_OUT_DEL = (PG_DRAM_BSY_BACK_OUT_DEL & DMD.DPIN96_OMNI.PG_DRAM_BSY_BACK_OUT_DEL_PG_DRAM_BSY_BACK_OUT_DEL) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_BACK_OUT_DEL_PG_DRAM_BSY_BACK_OUT_DEL_OFFSET

        return ['%25s' % (ltoa(FIELD_PG_DRAM_BSY_BACK_OUT_DEL)[-2:])]

################################################################################
#
class PG_DRAM_BSY_CLCT:

    @staticmethod
    def description():
        return ['%17s' % ('PG_DRAM_BSY_CLCT',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_CLCT):

        FIELD_PG_DRAM_BSY_CLCT = (PG_DRAM_BSY_CLCT & DMD.DPIN96_OMNI.PG_DRAM_BSY_CLCT_PG_DRAM_BSY_CLCT) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_CLCT_PG_DRAM_BSY_CLCT_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_DRAM_BSY_CLCT)[-2:])]

################################################################################
#
class PG_DRAM_BSY_DEL:

    @staticmethod
    def description():
        return ['%16s' % ('PG_DRAM_BSY_DEL',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_DEL):

        FIELD_PG_DRAM_BSY_DEL = (PG_DRAM_BSY_DEL & DMD.DPIN96_OMNI.PG_DRAM_BSY_DEL_PG_DRAM_BSY_DEL) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_DEL_PG_DRAM_BSY_DEL_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_DRAM_BSY_DEL)[-2:])]

################################################################################
#
class PG_DRAM_BSY_END:

    @staticmethod
    def description():
        return ['%16s' % ('PG_DRAM_BSY_END',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_END):

        FIELD_PG_DRAM_BSY_END = (PG_DRAM_BSY_END & DMD.DPIN96_OMNI.PG_DRAM_BSY_END_PG_DRAM_BSY_END) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_END_PG_DRAM_BSY_END_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_DRAM_BSY_END)[-1:])]

################################################################################
#
class PG_DRAM_BSY_IN_BACK_REG:

    @staticmethod
    def description():
        return ['%24s' % ('PG_DRAM_BSY_IN_BACK_REG',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_IN_BACK_REG):

        FIELD_PG_DRAM_BSY_IN_BACK_REG = (PG_DRAM_BSY_IN_BACK_REG & DMD.DPIN96_OMNI.PG_DRAM_BSY_IN_BACK_REG_PG_DRAM_BSY_IN_BACK_REG) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_IN_BACK_REG_PG_DRAM_BSY_IN_BACK_REG_OFFSET

        return ['%24s' % (ltoa(FIELD_PG_DRAM_BSY_IN_BACK_REG)[-1:])]

################################################################################
#
class PG_DRAM_BSY_IN_DEL:

    @staticmethod
    def description():
        return ['%19s' % ('PG_DRAM_BSY_IN_DEL',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_IN_DEL):

        FIELD_PG_DRAM_BSY_IN_DEL = (PG_DRAM_BSY_IN_DEL & DMD.DPIN96_OMNI.PG_DRAM_BSY_IN_DEL_PG_DRAM_BSY_IN_DEL) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_IN_DEL_PG_DRAM_BSY_IN_DEL_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_DRAM_BSY_IN_DEL)[-2:])]

################################################################################
#
class PG_DRAM_BSY_OUT_REG:

    @staticmethod
    def description():
        return ['%20s' % ('PG_DRAM_BSY_OUT_REG',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_OUT_REG):

        FIELD_PG_DRAM_BSY_OUT_REG = (PG_DRAM_BSY_OUT_REG & DMD.DPIN96_OMNI.PG_DRAM_BSY_OUT_REG_PG_DRAM_BSY_OUT_REG) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_OUT_REG_PG_DRAM_BSY_OUT_REG_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_DRAM_BSY_OUT_REG)[-1:])]

################################################################################
#
class PG_DRAM_BSY_STRT:

    @staticmethod
    def description():
        return ['%17s' % ('PG_DRAM_BSY_STRT',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_DRAM_BSY_STRT):

        FIELD_PG_DRAM_BSY_STRT = (PG_DRAM_BSY_STRT & DMD.DPIN96_OMNI.PG_DRAM_BSY_STRT_PG_DRAM_BSY_STRT) >> DMD.DPIN96_OMNI.PG_DRAM_BSY_STRT_PG_DRAM_BSY_STRT_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_DRAM_BSY_STRT)[-1:])]

################################################################################
#
class PG_ECR_ADD_FF:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ECR_ADD_FF',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ECR_ADD_FF):

        FIELD_PG_ECR_ADD_FF = (PG_ECR_ADD_FF & DMD.DPIN96_OMNI.PG_ECR_ADD_FF_PG_ECR_ADD_FF) >> DMD.DPIN96_OMNI.PG_ECR_ADD_FF_PG_ECR_ADD_FF_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ECR_ADD_FF)[-8:])]

################################################################################
#
class PG_ECR_ADD_MAX:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ECR_ADD_MAX',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ECR_ADD_MAX):

        FIELD_PG_ECR_ADD_MAX = (PG_ECR_ADD_MAX & DMD.DPIN96_OMNI.PG_ECR_ADD_MAX_PG_ECR_ADD_MAX) >> DMD.DPIN96_OMNI.PG_ECR_ADD_MAX_PG_ECR_ADD_MAX_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ECR_ADD_MAX)[-8:])]

################################################################################
#
class PG_ECR_ADD_MIN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ECR_ADD_MIN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ECR_ADD_MIN):

        FIELD_PG_ECR_ADD_MIN = (PG_ECR_ADD_MIN & DMD.DPIN96_OMNI.PG_ECR_ADD_MIN_PG_ECR_ADD_MIN) >> DMD.DPIN96_OMNI.PG_ECR_ADD_MIN_PG_ECR_ADD_MIN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ECR_ADD_MIN)[-8:])]

################################################################################
#
class PG_ECR_ADD_MX:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ECR_ADD_MX',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ECR_ADD_MX):

        FIELD_PG_ECR_ADD_MX = (PG_ECR_ADD_MX & DMD.DPIN96_OMNI.PG_ECR_ADD_MX_PG_ECR_ADD_MX) >> DMD.DPIN96_OMNI.PG_ECR_ADD_MX_PG_ECR_ADD_MX_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ECR_ADD_MX)[-2:])]

################################################################################
#
class PG_ECR_ADD_SRC:

    @staticmethod
    def description():
        return ['%15s' % ('PG_ECR_ADD_SRC',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_ECR_ADD_SRC):

        FIELD_PG_ECR_ADD_SRC = (PG_ECR_ADD_SRC & DMD.DPIN96_OMNI.PG_ECR_ADD_SRC_PG_ECR_ADD_SRC) >> DMD.DPIN96_OMNI.PG_ECR_ADD_SRC_PG_ECR_ADD_SRC_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_ECR_ADD_SRC)[-1:])]

################################################################################
#
class PG_EM0_ALT_DAT_MOD:

    @staticmethod
    def description():
        return ['%19s' % ('PG_EM0_ALT_DAT_MOD',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_EM0_ALT_DAT_MOD):

        FIELD_PG_EM0_ALT_DAT_MOD = (PG_EM0_ALT_DAT_MOD & DMD.DPIN96_OMNI.PG_EM0_ALT_DAT_MOD_PG_EM0_ALT_DAT_MOD) >> DMD.DPIN96_OMNI.PG_EM0_ALT_DAT_MOD_PG_EM0_ALT_DAT_MOD_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_EM0_ALT_DAT_MOD)[-1:])]

################################################################################
#
class PG_EM0_DB_FF_A:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM0_DB_FF_A',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM0_DB_FF_A):

        FIELD_PG_EM0_DB_FF_A = (PG_EM0_DB_FF_A & DMD.DPIN96_OMNI.PG_EM0_DB_FF_A_PG_EM0_DB_FF_A) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_A_PG_EM0_DB_FF_A_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM0_DB_FF_A)[-8:])]

################################################################################
#
class PG_EM0_DB_FF_AM:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM0_DB_FF_AM',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM0_DB_FF_AM):

        FIELD_PG_EM0_DB_FF_AM = (PG_EM0_DB_FF_AM & DMD.DPIN96_OMNI.PG_EM0_DB_FF_AM_PG_EM0_DB_FF_AM) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_AM_PG_EM0_DB_FF_AM_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM0_DB_FF_AM)[-4:])]

################################################################################
#
class PG_EM0_DB_FF_B:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM0_DB_FF_B',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM0_DB_FF_B):

        FIELD_PG_EM0_DB_FF_B = (PG_EM0_DB_FF_B & DMD.DPIN96_OMNI.PG_EM0_DB_FF_B_PG_EM0_DB_FF_B) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_B_PG_EM0_DB_FF_B_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM0_DB_FF_B)[-8:])]

################################################################################
#
class PG_EM0_DB_FF_BM:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM0_DB_FF_BM',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM0_DB_FF_BM):

        FIELD_PG_EM0_DB_FF_BM = (PG_EM0_DB_FF_BM & DMD.DPIN96_OMNI.PG_EM0_DB_FF_BM_PG_EM0_DB_FF_BM) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_BM_PG_EM0_DB_FF_BM_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM0_DB_FF_BM)[-4:])]

################################################################################
#
class PG_EM0_DB_FF_ES:

    @staticmethod
    def description():
        return ['%10s%10s%11s%12s%12s' % ('PG_EM0_TS', 'PG_EM0_FS', 'PG_EM0_STV', 'PG_EM0_IGNF', 'PG_EM0_SCOP'),'%10s%10s%11s%12s%12s' % ('---------', '---------', '----------', '-----------', '-----------')]

    @staticmethod
    def decode(PG_EM0_DB_FF_ES):

        FIELD_PG_EM0_TS = (PG_EM0_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_TS) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_TS_OFFSET
        FIELD_PG_EM0_FS = (PG_EM0_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_FS) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_FS_OFFSET
        FIELD_PG_EM0_STV = (PG_EM0_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_STV) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_STV_OFFSET
        FIELD_PG_EM0_IGNF = (PG_EM0_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_IGNF) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_IGNF_OFFSET
        FIELD_PG_EM0_SCOP = (PG_EM0_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_SCOP) >> DMD.DPIN96_OMNI.PG_EM0_DB_FF_ES_PG_EM0_SCOP_OFFSET

        return ['%10s%10s%11s%12s%12s' % (ltoa(FIELD_PG_EM0_TS)[-2:],ltoa(FIELD_PG_EM0_FS)[-2:],ltoa(FIELD_PG_EM0_STV)[-1:],ltoa(FIELD_PG_EM0_IGNF)[-1:],ltoa(FIELD_PG_EM0_SCOP)[-1:])]

################################################################################
#
class PG_EM0_MAIN_DAT_MOD:

    @staticmethod
    def description():
        return ['%20s' % ('PG_EM0_MAIN_DAT_MOD',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_EM0_MAIN_DAT_MOD):

        FIELD_PG_EM0_MAIN_DAT_MOD = (PG_EM0_MAIN_DAT_MOD & DMD.DPIN96_OMNI.PG_EM0_MAIN_DAT_MOD_PG_EM0_MAIN_DAT_MOD) >> DMD.DPIN96_OMNI.PG_EM0_MAIN_DAT_MOD_PG_EM0_MAIN_DAT_MOD_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_EM0_MAIN_DAT_MOD)[-1:])]

################################################################################
#
class PG_EM1_ALT_DAT_MOD:

    @staticmethod
    def description():
        return ['%19s' % ('PG_EM1_ALT_DAT_MOD',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_EM1_ALT_DAT_MOD):

        FIELD_PG_EM1_ALT_DAT_MOD = (PG_EM1_ALT_DAT_MOD & DMD.DPIN96_OMNI.PG_EM1_ALT_DAT_MOD_PG_EM1_ALT_DAT_MOD) >> DMD.DPIN96_OMNI.PG_EM1_ALT_DAT_MOD_PG_EM1_ALT_DAT_MOD_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_EM1_ALT_DAT_MOD)[-1:])]

################################################################################
#
class PG_EM1_DB_FF_C:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM1_DB_FF_C',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM1_DB_FF_C):

        FIELD_PG_EM1_DB_FF_C = (PG_EM1_DB_FF_C & DMD.DPIN96_OMNI.PG_EM1_DB_FF_C_PG_EM1_DB_FF_C) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_C_PG_EM1_DB_FF_C_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM1_DB_FF_C)[-8:])]

################################################################################
#
class PG_EM1_DB_FF_CM:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM1_DB_FF_CM',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM1_DB_FF_CM):

        FIELD_PG_EM1_DB_FF_CM = (PG_EM1_DB_FF_CM & DMD.DPIN96_OMNI.PG_EM1_DB_FF_CM_PG_EM1_DB_FF_CM) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_CM_PG_EM1_DB_FF_CM_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM1_DB_FF_CM)[-4:])]

################################################################################
#
class PG_EM1_DB_FF_D:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM1_DB_FF_D',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM1_DB_FF_D):

        FIELD_PG_EM1_DB_FF_D = (PG_EM1_DB_FF_D & DMD.DPIN96_OMNI.PG_EM1_DB_FF_D_PG_EM1_DB_FF_D) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_D_PG_EM1_DB_FF_D_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM1_DB_FF_D)[-8:])]

################################################################################
#
class PG_EM1_DB_FF_DM:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM1_DB_FF_DM',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM1_DB_FF_DM):

        FIELD_PG_EM1_DB_FF_DM = (PG_EM1_DB_FF_DM & DMD.DPIN96_OMNI.PG_EM1_DB_FF_DM_PG_EM1_DB_FF_DM) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_DM_PG_EM1_DB_FF_DM_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM1_DB_FF_DM)[-4:])]

################################################################################
#
class PG_EM1_DB_FF_ES:

    @staticmethod
    def description():
        return ['%10s%10s%11s%12s%12s' % ('PG_EM1_TS', 'PG_EM1_FS', 'PG_EM1_STV', 'PG_EM1_IGNF', 'PG_EM1_SCOP'),'%10s%10s%11s%12s%12s' % ('---------', '---------', '----------', '-----------', '-----------')]

    @staticmethod
    def decode(PG_EM1_DB_FF_ES):

        FIELD_PG_EM1_TS = (PG_EM1_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_TS) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_TS_OFFSET
        FIELD_PG_EM1_FS = (PG_EM1_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_FS) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_FS_OFFSET
        FIELD_PG_EM1_STV = (PG_EM1_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_STV) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_STV_OFFSET
        FIELD_PG_EM1_IGNF = (PG_EM1_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_IGNF) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_IGNF_OFFSET
        FIELD_PG_EM1_SCOP = (PG_EM1_DB_FF_ES & DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_SCOP) >> DMD.DPIN96_OMNI.PG_EM1_DB_FF_ES_PG_EM1_SCOP_OFFSET

        return ['%10s%10s%11s%12s%12s' % (ltoa(FIELD_PG_EM1_TS)[-2:],ltoa(FIELD_PG_EM1_FS)[-2:],ltoa(FIELD_PG_EM1_STV)[-1:],ltoa(FIELD_PG_EM1_IGNF)[-1:],ltoa(FIELD_PG_EM1_SCOP)[-1:])]

################################################################################
#
class PG_EM1_MAIN_DAT_MOD:

    @staticmethod
    def description():
        return ['%20s' % ('PG_EM1_MAIN_DAT_MOD',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_EM1_MAIN_DAT_MOD):

        FIELD_PG_EM1_MAIN_DAT_MOD = (PG_EM1_MAIN_DAT_MOD & DMD.DPIN96_OMNI.PG_EM1_MAIN_DAT_MOD_PG_EM1_MAIN_DAT_MOD) >> DMD.DPIN96_OMNI.PG_EM1_MAIN_DAT_MOD_PG_EM1_MAIN_DAT_MOD_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_EM1_MAIN_DAT_MOD)[-1:])]

################################################################################
#
class PG_EM_ACT0:

    @staticmethod
    def description():
        return ['%11s' % ('PG_EM_ACT0',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_EM_ACT0):

        FIELD_PG_EM_ACT0 = (PG_EM_ACT0 & DMD.DPIN96_OMNI.PG_EM_ACT0_PG_EM_ACT0) >> DMD.DPIN96_OMNI.PG_EM_ACT0_PG_EM_ACT0_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_EM_ACT0)[-1:])]

################################################################################
#
class PG_EM_ACT1:

    @staticmethod
    def description():
        return ['%11s' % ('PG_EM_ACT1',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_EM_ACT1):

        FIELD_PG_EM_ACT1 = (PG_EM_ACT1 & DMD.DPIN96_OMNI.PG_EM_ACT1_PG_EM_ACT1) >> DMD.DPIN96_OMNI.PG_EM_ACT1_PG_EM_ACT1_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_EM_ACT1)[-1:])]

################################################################################
#
class PG_EM_ACT2:

    @staticmethod
    def description():
        return ['%11s' % ('PG_EM_ACT2',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_EM_ACT2):

        FIELD_PG_EM_ACT2 = (PG_EM_ACT2 & DMD.DPIN96_OMNI.PG_EM_ACT2_PG_EM_ACT2) >> DMD.DPIN96_OMNI.PG_EM_ACT2_PG_EM_ACT2_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_EM_ACT2)[-1:])]

################################################################################
#
class PG_EM_ACT3:

    @staticmethod
    def description():
        return ['%11s' % ('PG_EM_ACT3',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_EM_ACT3):

        FIELD_PG_EM_ACT3 = (PG_EM_ACT3 & DMD.DPIN96_OMNI.PG_EM_ACT3_PG_EM_ACT3) >> DMD.DPIN96_OMNI.PG_EM_ACT3_PG_EM_ACT3_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_EM_ACT3)[-1:])]

################################################################################
#
class PG_EM_ALT_ADD_MOD:

    @staticmethod
    def description():
        return ['%18s' % ('PG_EM_ALT_ADD_MOD',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_EM_ALT_ADD_MOD):

        FIELD_PG_EM_ALT_ADD_MOD = (PG_EM_ALT_ADD_MOD & DMD.DPIN96_OMNI.PG_EM_ALT_ADD_MOD_PG_EM_ALT_ADD_MOD) >> DMD.DPIN96_OMNI.PG_EM_ALT_ADD_MOD_PG_EM_ALT_ADD_MOD_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_EM_ALT_ADD_MOD)[-1:])]

################################################################################
#
class PG_EM_FF_DAT_MX0:

    @staticmethod
    def description():
        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % ('PG_EM_DGM_DBM0_MX0', 'PG_EM_DGN_DBM0_MX0', 'PG_EM_DGM_DBM1_MX0', 'PG_EM_DGN_DBM1_MX0', 'PG_EM_LVM_M_MX0', 'PG_EM_LVM_N_MX0', 'PG_EM_LVM_O_MX0', 'PG_EM_LVM_P_MX0'),'%19s%19s%19s%19s%16s%16s%16s%16s' % ('------------------', '------------------', '------------------', '------------------', '---------------', '---------------', '---------------', '---------------')]

    @staticmethod
    def decode(PG_EM_FF_DAT_MX0):

        FIELD_PG_EM_DGM_DBM0_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGM_DBM0_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGM_DBM0_MX0_OFFSET
        FIELD_PG_EM_DGN_DBM0_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGN_DBM0_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGN_DBM0_MX0_OFFSET
        FIELD_PG_EM_DGM_DBM1_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGM_DBM1_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGM_DBM1_MX0_OFFSET
        FIELD_PG_EM_DGN_DBM1_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGN_DBM1_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_DGN_DBM1_MX0_OFFSET
        FIELD_PG_EM_LVM_M_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_M_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_M_MX0_OFFSET
        FIELD_PG_EM_LVM_N_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_N_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_N_MX0_OFFSET
        FIELD_PG_EM_LVM_O_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_O_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_O_MX0_OFFSET
        FIELD_PG_EM_LVM_P_MX0 = (PG_EM_FF_DAT_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_P_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX0_PG_EM_LVM_P_MX0_OFFSET

        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % (ltoa(FIELD_PG_EM_DGM_DBM0_MX0)[-1:],ltoa(FIELD_PG_EM_DGN_DBM0_MX0)[-1:],ltoa(FIELD_PG_EM_DGM_DBM1_MX0)[-1:],ltoa(FIELD_PG_EM_DGN_DBM1_MX0)[-1:],ltoa(FIELD_PG_EM_LVM_M_MX0)[-1:],ltoa(FIELD_PG_EM_LVM_N_MX0)[-1:],ltoa(FIELD_PG_EM_LVM_O_MX0)[-1:],ltoa(FIELD_PG_EM_LVM_P_MX0)[-1:])]

################################################################################
#
class PG_EM_FF_DAT_MX1:

    @staticmethod
    def description():
        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % ('PG_EM_DGM_DBM0_MX1', 'PG_EM_DGN_DBM0_MX1', 'PG_EM_DGM_DBM1_MX1', 'PG_EM_DGN_DBM1_MX1', 'PG_EM_LVM_M_MX1', 'PG_EM_LVM_N_MX1', 'PG_EM_LVM_O_MX1', 'PG_EM_LVM_P_MX1'),'%19s%19s%19s%19s%16s%16s%16s%16s' % ('------------------', '------------------', '------------------', '------------------', '---------------', '---------------', '---------------', '---------------')]

    @staticmethod
    def decode(PG_EM_FF_DAT_MX1):

        FIELD_PG_EM_DGM_DBM0_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGM_DBM0_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGM_DBM0_MX1_OFFSET
        FIELD_PG_EM_DGN_DBM0_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGN_DBM0_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGN_DBM0_MX1_OFFSET
        FIELD_PG_EM_DGM_DBM1_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGM_DBM1_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGM_DBM1_MX1_OFFSET
        FIELD_PG_EM_DGN_DBM1_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGN_DBM1_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_DGN_DBM1_MX1_OFFSET
        FIELD_PG_EM_LVM_M_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_M_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_M_MX1_OFFSET
        FIELD_PG_EM_LVM_N_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_N_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_N_MX1_OFFSET
        FIELD_PG_EM_LVM_O_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_O_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_O_MX1_OFFSET
        FIELD_PG_EM_LVM_P_MX1 = (PG_EM_FF_DAT_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_P_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX1_PG_EM_LVM_P_MX1_OFFSET

        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % (ltoa(FIELD_PG_EM_DGM_DBM0_MX1)[-1:],ltoa(FIELD_PG_EM_DGN_DBM0_MX1)[-1:],ltoa(FIELD_PG_EM_DGM_DBM1_MX1)[-1:],ltoa(FIELD_PG_EM_DGN_DBM1_MX1)[-1:],ltoa(FIELD_PG_EM_LVM_M_MX1)[-1:],ltoa(FIELD_PG_EM_LVM_N_MX1)[-1:],ltoa(FIELD_PG_EM_LVM_O_MX1)[-1:],ltoa(FIELD_PG_EM_LVM_P_MX1)[-1:])]

################################################################################
#
class PG_EM_FF_DAT_MX2:

    @staticmethod
    def description():
        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % ('PG_EM_DGM_DBM0_MX2', 'PG_EM_DGN_DBM0_MX2', 'PG_EM_DGM_DBM1_MX2', 'PG_EM_DGN_DBM1_MX2', 'PG_EM_LVM_M_MX2', 'PG_EM_LVM_N_MX2', 'PG_EM_LVM_O_MX2', 'PG_EM_LVM_P_MX2'),'%19s%19s%19s%19s%16s%16s%16s%16s' % ('------------------', '------------------', '------------------', '------------------', '---------------', '---------------', '---------------', '---------------')]

    @staticmethod
    def decode(PG_EM_FF_DAT_MX2):

        FIELD_PG_EM_DGM_DBM0_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGM_DBM0_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGM_DBM0_MX2_OFFSET
        FIELD_PG_EM_DGN_DBM0_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGN_DBM0_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGN_DBM0_MX2_OFFSET
        FIELD_PG_EM_DGM_DBM1_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGM_DBM1_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGM_DBM1_MX2_OFFSET
        FIELD_PG_EM_DGN_DBM1_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGN_DBM1_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_DGN_DBM1_MX2_OFFSET
        FIELD_PG_EM_LVM_M_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_M_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_M_MX2_OFFSET
        FIELD_PG_EM_LVM_N_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_N_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_N_MX2_OFFSET
        FIELD_PG_EM_LVM_O_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_O_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_O_MX2_OFFSET
        FIELD_PG_EM_LVM_P_MX2 = (PG_EM_FF_DAT_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_P_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX2_PG_EM_LVM_P_MX2_OFFSET

        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % (ltoa(FIELD_PG_EM_DGM_DBM0_MX2)[-1:],ltoa(FIELD_PG_EM_DGN_DBM0_MX2)[-1:],ltoa(FIELD_PG_EM_DGM_DBM1_MX2)[-1:],ltoa(FIELD_PG_EM_DGN_DBM1_MX2)[-1:],ltoa(FIELD_PG_EM_LVM_M_MX2)[-1:],ltoa(FIELD_PG_EM_LVM_N_MX2)[-1:],ltoa(FIELD_PG_EM_LVM_O_MX2)[-1:],ltoa(FIELD_PG_EM_LVM_P_MX2)[-1:])]

################################################################################
#
class PG_EM_FF_DAT_MX3:

    @staticmethod
    def description():
        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % ('PG_EM_DGM_DBM0_MX3', 'PG_EM_DGN_DBM0_MX3', 'PG_EM_DGM_DBM1_MX3', 'PG_EM_DGN_DBM1_MX3', 'PG_EM_LVM_M_MX3', 'PG_EM_LVM_N_MX3', 'PG_EM_LVM_O_MX3', 'PG_EM_LVM_P_MX3'),'%19s%19s%19s%19s%16s%16s%16s%16s' % ('------------------', '------------------', '------------------', '------------------', '---------------', '---------------', '---------------', '---------------')]

    @staticmethod
    def decode(PG_EM_FF_DAT_MX3):

        FIELD_PG_EM_DGM_DBM0_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGM_DBM0_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGM_DBM0_MX3_OFFSET
        FIELD_PG_EM_DGN_DBM0_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGN_DBM0_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGN_DBM0_MX3_OFFSET
        FIELD_PG_EM_DGM_DBM1_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGM_DBM1_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGM_DBM1_MX3_OFFSET
        FIELD_PG_EM_DGN_DBM1_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGN_DBM1_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_DGN_DBM1_MX3_OFFSET
        FIELD_PG_EM_LVM_M_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_M_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_M_MX3_OFFSET
        FIELD_PG_EM_LVM_N_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_N_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_N_MX3_OFFSET
        FIELD_PG_EM_LVM_O_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_O_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_O_MX3_OFFSET
        FIELD_PG_EM_LVM_P_MX3 = (PG_EM_FF_DAT_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_P_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_DAT_MX3_PG_EM_LVM_P_MX3_OFFSET

        return ['%19s%19s%19s%19s%16s%16s%16s%16s' % (ltoa(FIELD_PG_EM_DGM_DBM0_MX3)[-1:],ltoa(FIELD_PG_EM_DGN_DBM0_MX3)[-1:],ltoa(FIELD_PG_EM_DGM_DBM1_MX3)[-1:],ltoa(FIELD_PG_EM_DGN_DBM1_MX3)[-1:],ltoa(FIELD_PG_EM_LVM_M_MX3)[-1:],ltoa(FIELD_PG_EM_LVM_N_MX3)[-1:],ltoa(FIELD_PG_EM_LVM_O_MX3)[-1:],ltoa(FIELD_PG_EM_LVM_P_MX3)[-1:])]

################################################################################
#
class PG_EM_FF_ES_MX0:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM_FF_ES_MX0',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM_FF_ES_MX0):

        FIELD_PG_EM_FF_ES_MX0 = (PG_EM_FF_ES_MX0 & DMD.DPIN96_OMNI.PG_EM_FF_ES_MX0_PG_EM_FF_ES_MX0) >> DMD.DPIN96_OMNI.PG_EM_FF_ES_MX0_PG_EM_FF_ES_MX0_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM_FF_ES_MX0)[-1:])]

################################################################################
#
class PG_EM_FF_ES_MX1:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM_FF_ES_MX1',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM_FF_ES_MX1):

        FIELD_PG_EM_FF_ES_MX1 = (PG_EM_FF_ES_MX1 & DMD.DPIN96_OMNI.PG_EM_FF_ES_MX1_PG_EM_FF_ES_MX1) >> DMD.DPIN96_OMNI.PG_EM_FF_ES_MX1_PG_EM_FF_ES_MX1_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM_FF_ES_MX1)[-1:])]

################################################################################
#
class PG_EM_FF_ES_MX2:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM_FF_ES_MX2',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM_FF_ES_MX2):

        FIELD_PG_EM_FF_ES_MX2 = (PG_EM_FF_ES_MX2 & DMD.DPIN96_OMNI.PG_EM_FF_ES_MX2_PG_EM_FF_ES_MX2) >> DMD.DPIN96_OMNI.PG_EM_FF_ES_MX2_PG_EM_FF_ES_MX2_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM_FF_ES_MX2)[-1:])]

################################################################################
#
class PG_EM_FF_ES_MX3:

    @staticmethod
    def description():
        return ['%16s' % ('PG_EM_FF_ES_MX3',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_EM_FF_ES_MX3):

        FIELD_PG_EM_FF_ES_MX3 = (PG_EM_FF_ES_MX3 & DMD.DPIN96_OMNI.PG_EM_FF_ES_MX3_PG_EM_FF_ES_MX3) >> DMD.DPIN96_OMNI.PG_EM_FF_ES_MX3_PG_EM_FF_ES_MX3_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_EM_FF_ES_MX3)[-1:])]

################################################################################
#
class PG_EM_MAIN_ADD_MOD:

    @staticmethod
    def description():
        return ['%19s' % ('PG_EM_MAIN_ADD_MOD',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_EM_MAIN_ADD_MOD):

        FIELD_PG_EM_MAIN_ADD_MOD = (PG_EM_MAIN_ADD_MOD & DMD.DPIN96_OMNI.PG_EM_MAIN_ADD_MOD_PG_EM_MAIN_ADD_MOD) >> DMD.DPIN96_OMNI.PG_EM_MAIN_ADD_MOD_PG_EM_MAIN_ADD_MOD_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_EM_MAIN_ADD_MOD)[-1:])]

################################################################################
#
class PG_EM_PRT_PSV0:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM_PRT_PSV0',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM_PRT_PSV0):

        FIELD_PG_EM_PRT_PSV0 = (PG_EM_PRT_PSV0 & DMD.DPIN96_OMNI.PG_EM_PRT_PSV0_PG_EM_PRT_PSV0) >> DMD.DPIN96_OMNI.PG_EM_PRT_PSV0_PG_EM_PRT_PSV0_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM_PRT_PSV0)[-1:])]

################################################################################
#
class PG_EM_PRT_PSV1:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM_PRT_PSV1',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM_PRT_PSV1):

        FIELD_PG_EM_PRT_PSV1 = (PG_EM_PRT_PSV1 & DMD.DPIN96_OMNI.PG_EM_PRT_PSV1_PG_EM_PRT_PSV1) >> DMD.DPIN96_OMNI.PG_EM_PRT_PSV1_PG_EM_PRT_PSV1_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM_PRT_PSV1)[-1:])]

################################################################################
#
class PG_EM_PRT_PSV2:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM_PRT_PSV2',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM_PRT_PSV2):

        FIELD_PG_EM_PRT_PSV2 = (PG_EM_PRT_PSV2 & DMD.DPIN96_OMNI.PG_EM_PRT_PSV2_PG_EM_PRT_PSV2) >> DMD.DPIN96_OMNI.PG_EM_PRT_PSV2_PG_EM_PRT_PSV2_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM_PRT_PSV2)[-1:])]

################################################################################
#
class PG_EM_PRT_PSV3:

    @staticmethod
    def description():
        return ['%15s' % ('PG_EM_PRT_PSV3',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_EM_PRT_PSV3):

        FIELD_PG_EM_PRT_PSV3 = (PG_EM_PRT_PSV3 & DMD.DPIN96_OMNI.PG_EM_PRT_PSV3_PG_EM_PRT_PSV3) >> DMD.DPIN96_OMNI.PG_EM_PRT_PSV3_PG_EM_PRT_PSV3_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_EM_PRT_PSV3)[-1:])]

################################################################################
#
class PG_ERL_FF_LC0:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ERL_FF_LC0',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ERL_FF_LC0):

        FIELD_PG_ERL_FF_LC0 = (PG_ERL_FF_LC0 & DMD.DPIN96_OMNI.PG_ERL_FF_LC0_PG_ERL_FF_LC0) >> DMD.DPIN96_OMNI.PG_ERL_FF_LC0_PG_ERL_FF_LC0_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ERL_FF_LC0)[-8:])]

################################################################################
#
class PG_ERL_FF_LC1:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ERL_FF_LC1',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ERL_FF_LC1):

        FIELD_PG_ERL_FF_LC1 = (PG_ERL_FF_LC1 & DMD.DPIN96_OMNI.PG_ERL_FF_LC1_PG_ERL_FF_LC1) >> DMD.DPIN96_OMNI.PG_ERL_FF_LC1_PG_ERL_FF_LC1_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ERL_FF_LC1)[-8:])]

################################################################################
#
class PG_ERL_FF_LC2:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ERL_FF_LC2',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ERL_FF_LC2):

        FIELD_PG_ERL_FF_LC2 = (PG_ERL_FF_LC2 & DMD.DPIN96_OMNI.PG_ERL_FF_LC2_PG_ERL_FF_LC2) >> DMD.DPIN96_OMNI.PG_ERL_FF_LC2_PG_ERL_FF_LC2_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ERL_FF_LC2)[-8:])]

################################################################################
#
class PG_ERL_FF_LC3:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ERL_FF_LC3',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ERL_FF_LC3):

        FIELD_PG_ERL_FF_LC3 = (PG_ERL_FF_LC3 & DMD.DPIN96_OMNI.PG_ERL_FF_LC3_PG_ERL_FF_LC3) >> DMD.DPIN96_OMNI.PG_ERL_FF_LC3_PG_ERL_FF_LC3_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ERL_FF_LC3)[-8:])]

################################################################################
#
class PG_ERL_FF_LVM_ADD:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ERL_FF_LVM_ADD',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ERL_FF_LVM_ADD):

        FIELD_PG_ERL_FF_LVM_ADD = (PG_ERL_FF_LVM_ADD & DMD.DPIN96_OMNI.PG_ERL_FF_LVM_ADD_PG_ERL_FF_LVM_ADD) >> DMD.DPIN96_OMNI.PG_ERL_FF_LVM_ADD_PG_ERL_FF_LVM_ADD_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ERL_FF_LVM_ADD)[-8:])]

################################################################################
#
class PG_ERL_FF_LVM_CYC:

    @staticmethod
    def description():
        return ['%18s' % ('PG_ERL_FF_LVM_CYC',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_ERL_FF_LVM_CYC):

        FIELD_PG_ERL_FF_LVM_CYC = (PG_ERL_FF_LVM_CYC & DMD.DPIN96_OMNI.PG_ERL_FF_LVM_CYC_PG_ERL_FF_LVM_CYC) >> DMD.DPIN96_OMNI.PG_ERL_FF_LVM_CYC_PG_ERL_FF_LVM_CYC_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_ERL_FF_LVM_CYC)[-8:])]

################################################################################
#
class PG_ERL_FF_MAT_URAM:

    @staticmethod
    def description():
        return ['%19s' % ('PG_ERL_FF_MAT_URAM',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_ERL_FF_MAT_URAM):

        FIELD_PG_ERL_FF_MAT_URAM = (PG_ERL_FF_MAT_URAM & DMD.DPIN96_OMNI.PG_ERL_FF_MAT_URAM_PG_ERL_FF_MAT_URAM) >> DMD.DPIN96_OMNI.PG_ERL_FF_MAT_URAM_PG_ERL_FF_MAT_URAM_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_ERL_FF_MAT_URAM)[-8:])]

################################################################################
#
class PG_ERL_FF_REF:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ERL_FF_REF',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ERL_FF_REF):

        FIELD_PG_ERL_FF_REF = (PG_ERL_FF_REF & DMD.DPIN96_OMNI.PG_ERL_FF_REF_PG_ERL_FF_REF) >> DMD.DPIN96_OMNI.PG_ERL_FF_REF_PG_ERL_FF_REF_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ERL_FF_REF)[-8:])]

################################################################################
#
class PG_ERL_FF_RPT:

    @staticmethod
    def description():
        return ['%14s' % ('PG_ERL_FF_RPT',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_ERL_FF_RPT):

        FIELD_PG_ERL_FF_RPT = (PG_ERL_FF_RPT & DMD.DPIN96_OMNI.PG_ERL_FF_RPT_PG_ERL_FF_RPT) >> DMD.DPIN96_OMNI.PG_ERL_FF_RPT_PG_ERL_FF_RPT_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_ERL_FF_RPT)[-8:])]

################################################################################
#
class PG_FLG0:

    @staticmethod
    def description():
        return ['%9s' % ('PG_FLG0',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_FLG0):

        FIELD_PG_FLG0 = (PG_FLG0 & DMD.DPIN96_OMNI.PG_FLG0_PG_FLG0) >> DMD.DPIN96_OMNI.PG_FLG0_PG_FLG0_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_FLG0)[-8:])]

################################################################################
#
class PG_FLG1:

    @staticmethod
    def description():
        return ['%8s' % ('PG_FLG1',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PG_FLG1):

        FIELD_PG_FLG1 = (PG_FLG1 & DMD.DPIN96_OMNI.PG_FLG1_PG_FLG1) >> DMD.DPIN96_OMNI.PG_FLG1_PG_FLG1_OFFSET

        return ['%8s' % (ltoa(FIELD_PG_FLG1)[-2:])]

################################################################################
#
class PG_FLG_DEL_SEL:

    @staticmethod
    def description():
        return ['%15s' % ('PG_FLG_DEL_SEL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_FLG_DEL_SEL):

        FIELD_PG_FLG_DEL_SEL = (PG_FLG_DEL_SEL & DMD.DPIN96_OMNI.PG_FLG_DEL_SEL_PG_FLG_DEL_SEL) >> DMD.DPIN96_OMNI.PG_FLG_DEL_SEL_PG_FLG_DEL_SEL_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_FLG_DEL_SEL)[-1:])]

################################################################################
#
class PG_FLG_EN0:

    @staticmethod
    def description():
        return ['%11s' % ('PG_FLG_EN0',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_FLG_EN0):

        FIELD_PG_FLG_EN0 = (PG_FLG_EN0 & DMD.DPIN96_OMNI.PG_FLG_EN0_PG_FLG_EN0) >> DMD.DPIN96_OMNI.PG_FLG_EN0_PG_FLG_EN0_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_FLG_EN0)[-8:])]

################################################################################
#
class PG_FLG_EN1:

    @staticmethod
    def description():
        return ['%11s' % ('PG_FLG_EN1',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_FLG_EN1):

        FIELD_PG_FLG_EN1 = (PG_FLG_EN1 & DMD.DPIN96_OMNI.PG_FLG_EN1_PG_FLG_EN1) >> DMD.DPIN96_OMNI.PG_FLG_EN1_PG_FLG_EN1_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_FLG_EN1)[-2:])]

################################################################################
#
class PG_HST_ADD:

    @staticmethod
    def description():
        return ['%11s' % ('PG_HST_ADD',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_HST_ADD):

        FIELD_PG_HST_ADD = (PG_HST_ADD & DMD.DPIN96_OMNI.PG_HST_ADD_PG_HST_ADD) >> DMD.DPIN96_OMNI.PG_HST_ADD_PG_HST_ADD_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_HST_ADD)[-2:])]

################################################################################
#
class PG_HST_CYC_CNTR:

    @staticmethod
    def description():
        return ['%16s' % ('PG_HST_CYC_CNTR',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_HST_CYC_CNTR):

        FIELD_PG_HST_CYC_CNTR = (PG_HST_CYC_CNTR & DMD.DPIN96_OMNI.PG_HST_CYC_CNTR_PG_HST_CYC_CNTR) >> DMD.DPIN96_OMNI.PG_HST_CYC_CNTR_PG_HST_CYC_CNTR_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_HST_CYC_CNTR)[-8:])]

################################################################################
#
class PG_HST_LC0:

    @staticmethod
    def description():
        return ['%11s' % ('PG_HST_LC0',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_HST_LC0):

        FIELD_PG_HST_LC0 = (PG_HST_LC0 & DMD.DPIN96_OMNI.PG_HST_LC0_PG_HST_LC0) >> DMD.DPIN96_OMNI.PG_HST_LC0_PG_HST_LC0_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_HST_LC0)[-8:])]

################################################################################
#
class PG_HST_LC1:

    @staticmethod
    def description():
        return ['%11s' % ('PG_HST_LC1',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_HST_LC1):

        FIELD_PG_HST_LC1 = (PG_HST_LC1 & DMD.DPIN96_OMNI.PG_HST_LC1_PG_HST_LC1) >> DMD.DPIN96_OMNI.PG_HST_LC1_PG_HST_LC1_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_HST_LC1)[-8:])]

################################################################################
#
class PG_HST_LC2:

    @staticmethod
    def description():
        return ['%11s' % ('PG_HST_LC2',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_HST_LC2):

        FIELD_PG_HST_LC2 = (PG_HST_LC2 & DMD.DPIN96_OMNI.PG_HST_LC2_PG_HST_LC2) >> DMD.DPIN96_OMNI.PG_HST_LC2_PG_HST_LC2_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_HST_LC2)[-8:])]

################################################################################
#
class PG_HST_LC3:

    @staticmethod
    def description():
        return ['%11s' % ('PG_HST_LC3',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_HST_LC3):

        FIELD_PG_HST_LC3 = (PG_HST_LC3 & DMD.DPIN96_OMNI.PG_HST_LC3_PG_HST_LC3) >> DMD.DPIN96_OMNI.PG_HST_LC3_PG_HST_LC3_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_HST_LC3)[-8:])]

################################################################################
#
class PG_HST_LVM_ADD:

    @staticmethod
    def description():
        return ['%15s' % ('PG_HST_LVM_ADD',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_HST_LVM_ADD):

        FIELD_PG_HST_LVM_ADD = (PG_HST_LVM_ADD & DMD.DPIN96_OMNI.PG_HST_LVM_ADD_PG_HST_LVM_ADD) >> DMD.DPIN96_OMNI.PG_HST_LVM_ADD_PG_HST_LVM_ADD_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_HST_LVM_ADD)[-8:])]

################################################################################
#
class PG_HST_LVM_CYC:

    @staticmethod
    def description():
        return ['%15s' % ('PG_HST_LVM_CYC',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_HST_LVM_CYC):

        FIELD_PG_HST_LVM_CYC = (PG_HST_LVM_CYC & DMD.DPIN96_OMNI.PG_HST_LVM_CYC_PG_HST_LVM_CYC) >> DMD.DPIN96_OMNI.PG_HST_LVM_CYC_PG_HST_LVM_CYC_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_HST_LVM_CYC)[-8:])]

################################################################################
#
class PG_HST_MOD_SOF:

    @staticmethod
    def description():
        return ['%15s' % ('PG_HST_MOD_SOF',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_HST_MOD_SOF):

        FIELD_PG_HST_MOD_SOF = (PG_HST_MOD_SOF & DMD.DPIN96_OMNI.PG_HST_MOD_SOF_PG_HST_MOD_SOF) >> DMD.DPIN96_OMNI.PG_HST_MOD_SOF_PG_HST_MOD_SOF_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_HST_MOD_SOF)[-1:])]

################################################################################
#
class PG_HST_MOD_STV:

    @staticmethod
    def description():
        return ['%15s' % ('PG_HST_MOD_STV',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_HST_MOD_STV):

        FIELD_PG_HST_MOD_STV = (PG_HST_MOD_STV & DMD.DPIN96_OMNI.PG_HST_MOD_STV_PG_HST_MOD_STV) >> DMD.DPIN96_OMNI.PG_HST_MOD_STV_PG_HST_MOD_STV_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_HST_MOD_STV)[-1:])]

################################################################################
#
class PG_HST_OVER:

    @staticmethod
    def description():
        return ['%12s' % ('PG_HST_OVER',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_HST_OVER):

        FIELD_PG_HST_OVER = (PG_HST_OVER & DMD.DPIN96_OMNI.PG_HST_OVER_PG_HST_OVER) >> DMD.DPIN96_OMNI.PG_HST_OVER_PG_HST_OVER_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_HST_OVER)[-1:])]

################################################################################
#
class PG_HST_RAM_ALL:

    @staticmethod
    def description():
        return ['%15s' % ('PG_HST_RAM_ALL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_HST_RAM_ALL):

        FIELD_PG_HST_RAM_ALL = (PG_HST_RAM_ALL & DMD.DPIN96_OMNI.PG_HST_RAM_ALL_PG_HST_RAM_ALL) >> DMD.DPIN96_OMNI.PG_HST_RAM_ALL_PG_HST_RAM_ALL_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_HST_RAM_ALL)[-8:])]

################################################################################
#
class PG_HST_REF:

    @staticmethod
    def description():
        return ['%16s%16s%16s' % ('PG_HST_REF_CNTR', 'PG_HST_DEAD_DUT', 'PG_HST_DUT_FAIL'),'%16s%16s%16s' % ('---------------', '---------------', '---------------')]

    @staticmethod
    def decode(PG_HST_REF):

        FIELD_PG_HST_REF_CNTR = (PG_HST_REF & DMD.DPIN96_OMNI.PG_HST_REF_PG_HST_REF_CNTR) >> DMD.DPIN96_OMNI.PG_HST_REF_PG_HST_REF_CNTR_OFFSET
        FIELD_PG_HST_DEAD_DUT = (PG_HST_REF & DMD.DPIN96_OMNI.PG_HST_REF_PG_HST_DEAD_DUT) >> DMD.DPIN96_OMNI.PG_HST_REF_PG_HST_DEAD_DUT_OFFSET
        FIELD_PG_HST_DUT_FAIL = (PG_HST_REF & DMD.DPIN96_OMNI.PG_HST_REF_PG_HST_DUT_FAIL) >> DMD.DPIN96_OMNI.PG_HST_REF_PG_HST_DUT_FAIL_OFFSET

        return ['%16s%16s%16s' % (ltoa(FIELD_PG_HST_REF_CNTR)[-4:],ltoa(FIELD_PG_HST_DEAD_DUT)[-2:],ltoa(FIELD_PG_HST_DUT_FAIL)[-2:])]

################################################################################
#
class PG_HST_RPT:

    @staticmethod
    def description():
        return ['%11s' % ('PG_HST_RPT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_HST_RPT):

        FIELD_PG_HST_RPT = (PG_HST_RPT & DMD.DPIN96_OMNI.PG_HST_RPT_PG_HST_RPT) >> DMD.DPIN96_OMNI.PG_HST_RPT_PG_HST_RPT_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_HST_RPT)[-8:])]

################################################################################
#
class PG_HST_STOP_CNTR:

    @staticmethod
    def description():
        return ['%17s' % ('PG_HST_STOP_CNTR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_HST_STOP_CNTR):

        FIELD_PG_HST_STOP_CNTR = (PG_HST_STOP_CNTR & DMD.DPIN96_OMNI.PG_HST_STOP_CNTR_PG_HST_STOP_CNTR) >> DMD.DPIN96_OMNI.PG_HST_STOP_CNTR_PG_HST_STOP_CNTR_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_HST_STOP_CNTR)[-2:])]

################################################################################
#
class PG_IN_ANC_BSY:

    @staticmethod
    def description():
        return ['%14s' % ('PG_IN_ANC_BSY',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_IN_ANC_BSY):

        FIELD_PG_IN_ANC_BSY = (PG_IN_ANC_BSY & DMD.DPIN96_OMNI.PG_IN_ANC_BSY_PG_IN_ANC_BSY) >> DMD.DPIN96_OMNI.PG_IN_ANC_BSY_PG_IN_ANC_BSY_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_IN_ANC_BSY)[-1:])]

################################################################################
#
class PG_IN_ANC_FAIL:

    @staticmethod
    def description():
        return ['%15s' % ('PG_IN_ANC_FAIL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_IN_ANC_FAIL):

        FIELD_PG_IN_ANC_FAIL = (PG_IN_ANC_FAIL & DMD.DPIN96_OMNI.PG_IN_ANC_FAIL_PG_IN_ANC_FAIL) >> DMD.DPIN96_OMNI.PG_IN_ANC_FAIL_PG_IN_ANC_FAIL_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_IN_ANC_FAIL)[-1:])]

################################################################################
#
class PG_IN_DRAM_BSY:

    @staticmethod
    def description():
        return ['%15s' % ('PG_IN_DRAM_BSY',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_IN_DRAM_BSY):

        FIELD_PG_IN_DRAM_BSY = (PG_IN_DRAM_BSY & DMD.DPIN96_OMNI.PG_IN_DRAM_BSY_PG_IN_DRAM_BSY) >> DMD.DPIN96_OMNI.PG_IN_DRAM_BSY_PG_IN_DRAM_BSY_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_IN_DRAM_BSY)[-1:])]

################################################################################
#
class PG_IN_EM0_A_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('PG_IN_EM0_A_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_IN_EM0_A_DAT):

        FIELD_PG_IN_EM0_A_DAT = (PG_IN_EM0_A_DAT & DMD.DPIN96_OMNI.PG_IN_EM0_A_DAT_PG_IN_EM0_A_DAT) >> DMD.DPIN96_OMNI.PG_IN_EM0_A_DAT_PG_IN_EM0_A_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_IN_EM0_A_DAT)[-8:])]

################################################################################
#
class PG_IN_EM0_A_DAT_EN:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM0_A_DAT_EN',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM0_A_DAT_EN):

        FIELD_PG_IN_EM0_A_DAT_EN = (PG_IN_EM0_A_DAT_EN & DMD.DPIN96_OMNI.PG_IN_EM0_A_DAT_EN_PG_IN_EM0_A_DAT_EN) >> DMD.DPIN96_OMNI.PG_IN_EM0_A_DAT_EN_PG_IN_EM0_A_DAT_EN_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM0_A_DAT_EN)[-1:])]

################################################################################
#
class PG_IN_EM0_A_DAT_MS:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM0_A_DAT_MS',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM0_A_DAT_MS):

        FIELD_PG_IN_EM0_A_DAT_MS = (PG_IN_EM0_A_DAT_MS & DMD.DPIN96_OMNI.PG_IN_EM0_A_DAT_MS_PG_IN_EM0_A_DAT_MS) >> DMD.DPIN96_OMNI.PG_IN_EM0_A_DAT_MS_PG_IN_EM0_A_DAT_MS_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM0_A_DAT_MS)[-4:])]

################################################################################
#
class PG_IN_EM0_B_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('PG_IN_EM0_B_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_IN_EM0_B_DAT):

        FIELD_PG_IN_EM0_B_DAT = (PG_IN_EM0_B_DAT & DMD.DPIN96_OMNI.PG_IN_EM0_B_DAT_PG_IN_EM0_B_DAT) >> DMD.DPIN96_OMNI.PG_IN_EM0_B_DAT_PG_IN_EM0_B_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_IN_EM0_B_DAT)[-8:])]

################################################################################
#
class PG_IN_EM0_B_DAT_EN:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM0_B_DAT_EN',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM0_B_DAT_EN):

        FIELD_PG_IN_EM0_B_DAT_EN = (PG_IN_EM0_B_DAT_EN & DMD.DPIN96_OMNI.PG_IN_EM0_B_DAT_EN_PG_IN_EM0_B_DAT_EN) >> DMD.DPIN96_OMNI.PG_IN_EM0_B_DAT_EN_PG_IN_EM0_B_DAT_EN_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM0_B_DAT_EN)[-1:])]

################################################################################
#
class PG_IN_EM0_B_DAT_MS:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM0_B_DAT_MS',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM0_B_DAT_MS):

        FIELD_PG_IN_EM0_B_DAT_MS = (PG_IN_EM0_B_DAT_MS & DMD.DPIN96_OMNI.PG_IN_EM0_B_DAT_MS_PG_IN_EM0_B_DAT_MS) >> DMD.DPIN96_OMNI.PG_IN_EM0_B_DAT_MS_PG_IN_EM0_B_DAT_MS_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM0_B_DAT_MS)[-4:])]

################################################################################
#
class PG_IN_EM0_ECR_FLG:

    @staticmethod
    def description():
        return ['%18s' % ('PG_IN_EM0_ECR_FLG',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_IN_EM0_ECR_FLG):

        FIELD_PG_IN_EM0_ECR_FLG = (PG_IN_EM0_ECR_FLG & DMD.DPIN96_OMNI.PG_IN_EM0_ECR_FLG_PG_IN_EM0_ECR_FLG) >> DMD.DPIN96_OMNI.PG_IN_EM0_ECR_FLG_PG_IN_EM0_ECR_FLG_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_IN_EM0_ECR_FLG)[-1:])]

################################################################################
#
class PG_IN_EM0_ES_EXT:

    @staticmethod
    def description():
        return ['%17s' % ('PG_IN_EM0_ES_EXT',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_IN_EM0_ES_EXT):

        FIELD_PG_IN_EM0_ES_EXT = (PG_IN_EM0_ES_EXT & DMD.DPIN96_OMNI.PG_IN_EM0_ES_EXT_PG_IN_EM0_ES_EXT) >> DMD.DPIN96_OMNI.PG_IN_EM0_ES_EXT_PG_IN_EM0_ES_EXT_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_IN_EM0_ES_EXT)[-5:])]

################################################################################
#
class PG_IN_EM1_C_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('PG_IN_EM1_C_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_IN_EM1_C_DAT):

        FIELD_PG_IN_EM1_C_DAT = (PG_IN_EM1_C_DAT & DMD.DPIN96_OMNI.PG_IN_EM1_C_DAT_PG_IN_EM1_C_DAT) >> DMD.DPIN96_OMNI.PG_IN_EM1_C_DAT_PG_IN_EM1_C_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_IN_EM1_C_DAT)[-8:])]

################################################################################
#
class PG_IN_EM1_C_DAT_EN:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM1_C_DAT_EN',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM1_C_DAT_EN):

        FIELD_PG_IN_EM1_C_DAT_EN = (PG_IN_EM1_C_DAT_EN & DMD.DPIN96_OMNI.PG_IN_EM1_C_DAT_EN_PG_IN_EM1_C_DAT_EN) >> DMD.DPIN96_OMNI.PG_IN_EM1_C_DAT_EN_PG_IN_EM1_C_DAT_EN_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM1_C_DAT_EN)[-1:])]

################################################################################
#
class PG_IN_EM1_C_DAT_MS:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM1_C_DAT_MS',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM1_C_DAT_MS):

        FIELD_PG_IN_EM1_C_DAT_MS = (PG_IN_EM1_C_DAT_MS & DMD.DPIN96_OMNI.PG_IN_EM1_C_DAT_MS_PG_IN_EM1_C_DAT_MS) >> DMD.DPIN96_OMNI.PG_IN_EM1_C_DAT_MS_PG_IN_EM1_C_DAT_MS_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM1_C_DAT_MS)[-4:])]

################################################################################
#
class PG_IN_EM1_D_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('PG_IN_EM1_D_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_IN_EM1_D_DAT):

        FIELD_PG_IN_EM1_D_DAT = (PG_IN_EM1_D_DAT & DMD.DPIN96_OMNI.PG_IN_EM1_D_DAT_PG_IN_EM1_D_DAT) >> DMD.DPIN96_OMNI.PG_IN_EM1_D_DAT_PG_IN_EM1_D_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_IN_EM1_D_DAT)[-8:])]

################################################################################
#
class PG_IN_EM1_D_DAT_EN:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM1_D_DAT_EN',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM1_D_DAT_EN):

        FIELD_PG_IN_EM1_D_DAT_EN = (PG_IN_EM1_D_DAT_EN & DMD.DPIN96_OMNI.PG_IN_EM1_D_DAT_EN_PG_IN_EM1_D_DAT_EN) >> DMD.DPIN96_OMNI.PG_IN_EM1_D_DAT_EN_PG_IN_EM1_D_DAT_EN_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM1_D_DAT_EN)[-1:])]

################################################################################
#
class PG_IN_EM1_D_DAT_MS:

    @staticmethod
    def description():
        return ['%19s' % ('PG_IN_EM1_D_DAT_MS',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_IN_EM1_D_DAT_MS):

        FIELD_PG_IN_EM1_D_DAT_MS = (PG_IN_EM1_D_DAT_MS & DMD.DPIN96_OMNI.PG_IN_EM1_D_DAT_MS_PG_IN_EM1_D_DAT_MS) >> DMD.DPIN96_OMNI.PG_IN_EM1_D_DAT_MS_PG_IN_EM1_D_DAT_MS_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_IN_EM1_D_DAT_MS)[-4:])]

################################################################################
#
class PG_IN_EM1_ECR_FLG:

    @staticmethod
    def description():
        return ['%18s' % ('PG_IN_EM1_ECR_FLG',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_IN_EM1_ECR_FLG):

        FIELD_PG_IN_EM1_ECR_FLG = (PG_IN_EM1_ECR_FLG & DMD.DPIN96_OMNI.PG_IN_EM1_ECR_FLG_PG_IN_EM1_ECR_FLG) >> DMD.DPIN96_OMNI.PG_IN_EM1_ECR_FLG_PG_IN_EM1_ECR_FLG_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_IN_EM1_ECR_FLG)[-1:])]

################################################################################
#
class PG_IN_EM1_ES_EXT:

    @staticmethod
    def description():
        return ['%17s' % ('PG_IN_EM1_ES_EXT',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_IN_EM1_ES_EXT):

        FIELD_PG_IN_EM1_ES_EXT = (PG_IN_EM1_ES_EXT & DMD.DPIN96_OMNI.PG_IN_EM1_ES_EXT_PG_IN_EM1_ES_EXT) >> DMD.DPIN96_OMNI.PG_IN_EM1_ES_EXT_PG_IN_EM1_ES_EXT_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_IN_EM1_ES_EXT)[-5:])]

################################################################################
#
class PG_IR_MSK0:

    @staticmethod
    def description():
        return ['%11s' % ('PG_IR_MSK0',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_IR_MSK0):

        FIELD_PG_IR_MSK0 = (PG_IR_MSK0 & DMD.DPIN96_OMNI.PG_IR_MSK0_PG_IR_MSK0) >> DMD.DPIN96_OMNI.PG_IR_MSK0_PG_IR_MSK0_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_IR_MSK0)[-8:])]

################################################################################
#
class PG_IR_MSK1:

    @staticmethod
    def description():
        return ['%11s' % ('PG_IR_MSK1',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_IR_MSK1):

        FIELD_PG_IR_MSK1 = (PG_IR_MSK1 & DMD.DPIN96_OMNI.PG_IR_MSK1_PG_IR_MSK1) >> DMD.DPIN96_OMNI.PG_IR_MSK1_PG_IR_MSK1_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_IR_MSK1)[-2:])]

################################################################################
#
class PG_IR_MSKG:

    @staticmethod
    def description():
        return ['%11s%9s%10s' % ('PG_IR_STOP', 'PG_IR_SF', 'PG_IR_FLG'),'%11s%9s%10s' % ('----------', '--------', '---------')]

    @staticmethod
    def decode(PG_IR_MSKG):

        FIELD_PG_IR_STOP = (PG_IR_MSKG & DMD.DPIN96_OMNI.PG_IR_MSKG_PG_IR_STOP) >> DMD.DPIN96_OMNI.PG_IR_MSKG_PG_IR_STOP_OFFSET
        FIELD_PG_IR_SF = (PG_IR_MSKG & DMD.DPIN96_OMNI.PG_IR_MSKG_PG_IR_SF) >> DMD.DPIN96_OMNI.PG_IR_MSKG_PG_IR_SF_OFFSET
        FIELD_PG_IR_FLG = (PG_IR_MSKG & DMD.DPIN96_OMNI.PG_IR_MSKG_PG_IR_FLG) >> DMD.DPIN96_OMNI.PG_IR_MSKG_PG_IR_FLG_OFFSET

        return ['%11s%9s%10s' % (ltoa(FIELD_PG_IR_STOP)[-1:],ltoa(FIELD_PG_IR_SF)[-1:],ltoa(FIELD_PG_IR_FLG)[-1:])]

################################################################################
#
class PG_IR_OUT:

    @staticmethod
    def description():
        return ['%10s' % ('PG_IR_OUT',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PG_IR_OUT):

        FIELD_PG_IR_OUT = (PG_IR_OUT & DMD.DPIN96_OMNI.PG_IR_OUT_PG_IR_OUT) >> DMD.DPIN96_OMNI.PG_IR_OUT_PG_IR_OUT_OFFSET

        return ['%10s' % (ltoa(FIELD_PG_IR_OUT)[-1:])]

################################################################################
#
class PG_IR_REG:

    @staticmethod
    def description():
        return ['%10s' % ('PG_IR_REG',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PG_IR_REG):

        FIELD_PG_IR_REG = (PG_IR_REG & DMD.DPIN96_OMNI.PG_IR_REG_PG_IR_REG) >> DMD.DPIN96_OMNI.PG_IR_REG_PG_IR_REG_OFFSET

        return ['%10s' % (ltoa(FIELD_PG_IR_REG)[-1:])]

################################################################################
#
class PG_K2_XA:

    @staticmethod
    def description():
        return ['%9s' % ('PG_K2_XA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_K2_XA):

        FIELD_PG_K2_XA = (PG_K2_XA & DMD.DPIN96_OMNI.PG_K2_XA_PG_K2_XA) >> DMD.DPIN96_OMNI.PG_K2_XA_PG_K2_XA_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_K2_XA)[-1:])]

################################################################################
#
class PG_LC0:

    @staticmethod
    def description():
        return ['%9s' % ('PG_LC0',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_LC0):

        FIELD_PG_LC0 = (PG_LC0 & DMD.DPIN96_OMNI.PG_LC0_PG_LC0) >> DMD.DPIN96_OMNI.PG_LC0_PG_LC0_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_LC0)[-8:])]

################################################################################
#
class PG_LC1:

    @staticmethod
    def description():
        return ['%9s' % ('PG_LC1',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_LC1):

        FIELD_PG_LC1 = (PG_LC1 & DMD.DPIN96_OMNI.PG_LC1_PG_LC1) >> DMD.DPIN96_OMNI.PG_LC1_PG_LC1_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_LC1)[-8:])]

################################################################################
#
class PG_LC2:

    @staticmethod
    def description():
        return ['%9s' % ('PG_LC2',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_LC2):

        FIELD_PG_LC2 = (PG_LC2 & DMD.DPIN96_OMNI.PG_LC2_PG_LC2) >> DMD.DPIN96_OMNI.PG_LC2_PG_LC2_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_LC2)[-8:])]

################################################################################
#
class PG_LC3:

    @staticmethod
    def description():
        return ['%9s' % ('PG_LC3',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_LC3):

        FIELD_PG_LC3 = (PG_LC3 & DMD.DPIN96_OMNI.PG_LC3_PG_LC3) >> DMD.DPIN96_OMNI.PG_LC3_PG_LC3_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_LC3)[-8:])]

################################################################################
#
class PG_LT_FF_CYC_CNTR:

    @staticmethod
    def description():
        return ['%18s' % ('PG_LT_FF_CYC_CNTR',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_LT_FF_CYC_CNTR):

        FIELD_PG_LT_FF_CYC_CNTR = (PG_LT_FF_CYC_CNTR & DMD.DPIN96_OMNI.PG_LT_FF_CYC_CNTR_PG_LT_FF_CYC_CNTR) >> DMD.DPIN96_OMNI.PG_LT_FF_CYC_CNTR_PG_LT_FF_CYC_CNTR_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_LT_FF_CYC_CNTR)[-8:])]

################################################################################
#
class PG_LT_FF_DAT0:

    @staticmethod
    def description():
        return ['%14s' % ('PG_LT_FF_DAT0',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_LT_FF_DAT0):

        FIELD_PG_LT_FF_DAT0 = (PG_LT_FF_DAT0 & DMD.DPIN96_OMNI.PG_LT_FF_DAT0_PG_LT_FF_DAT0) >> DMD.DPIN96_OMNI.PG_LT_FF_DAT0_PG_LT_FF_DAT0_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_LT_FF_DAT0)[-8:])]

################################################################################
#
class PG_LT_FF_DAT1:

    @staticmethod
    def description():
        return ['%14s' % ('PG_LT_FF_DAT1',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_LT_FF_DAT1):

        FIELD_PG_LT_FF_DAT1 = (PG_LT_FF_DAT1 & DMD.DPIN96_OMNI.PG_LT_FF_DAT1_PG_LT_FF_DAT1) >> DMD.DPIN96_OMNI.PG_LT_FF_DAT1_PG_LT_FF_DAT1_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_LT_FF_DAT1)[-8:])]

################################################################################
#
class PG_LT_FF_DAT2:

    @staticmethod
    def description():
        return ['%14s' % ('PG_LT_FF_DAT2',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_LT_FF_DAT2):

        FIELD_PG_LT_FF_DAT2 = (PG_LT_FF_DAT2 & DMD.DPIN96_OMNI.PG_LT_FF_DAT2_PG_LT_FF_DAT2) >> DMD.DPIN96_OMNI.PG_LT_FF_DAT2_PG_LT_FF_DAT2_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_LT_FF_DAT2)[-8:])]

################################################################################
#
class PG_LT_FF_DAT3:

    @staticmethod
    def description():
        return ['%14s' % ('PG_LT_FF_DAT3',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_LT_FF_DAT3):

        FIELD_PG_LT_FF_DAT3 = (PG_LT_FF_DAT3 & DMD.DPIN96_OMNI.PG_LT_FF_DAT3_PG_LT_FF_DAT3) >> DMD.DPIN96_OMNI.PG_LT_FF_DAT3_PG_LT_FF_DAT3_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_LT_FF_DAT3)[-8:])]

################################################################################
#
class PG_LT_FF_DAT4:

    @staticmethod
    def description():
        return ['%14s' % ('PG_LT_FF_DAT4',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_LT_FF_DAT4):

        FIELD_PG_LT_FF_DAT4 = (PG_LT_FF_DAT4 & DMD.DPIN96_OMNI.PG_LT_FF_DAT4_PG_LT_FF_DAT4) >> DMD.DPIN96_OMNI.PG_LT_FF_DAT4_PG_LT_FF_DAT4_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_LT_FF_DAT4)[-8:])]

################################################################################
#
class PG_LT_FF_LC0:

    @staticmethod
    def description():
        return ['%13s' % ('PG_LT_FF_LC0',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_LT_FF_LC0):

        FIELD_PG_LT_FF_LC0 = (PG_LT_FF_LC0 & DMD.DPIN96_OMNI.PG_LT_FF_LC0_PG_LT_FF_LC0) >> DMD.DPIN96_OMNI.PG_LT_FF_LC0_PG_LT_FF_LC0_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_LT_FF_LC0)[-8:])]

################################################################################
#
class PG_LT_FF_LC1:

    @staticmethod
    def description():
        return ['%13s' % ('PG_LT_FF_LC1',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_LT_FF_LC1):

        FIELD_PG_LT_FF_LC1 = (PG_LT_FF_LC1 & DMD.DPIN96_OMNI.PG_LT_FF_LC1_PG_LT_FF_LC1) >> DMD.DPIN96_OMNI.PG_LT_FF_LC1_PG_LT_FF_LC1_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_LT_FF_LC1)[-8:])]

################################################################################
#
class PG_LT_FF_LC2:

    @staticmethod
    def description():
        return ['%13s' % ('PG_LT_FF_LC2',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_LT_FF_LC2):

        FIELD_PG_LT_FF_LC2 = (PG_LT_FF_LC2 & DMD.DPIN96_OMNI.PG_LT_FF_LC2_PG_LT_FF_LC2) >> DMD.DPIN96_OMNI.PG_LT_FF_LC2_PG_LT_FF_LC2_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_LT_FF_LC2)[-8:])]

################################################################################
#
class PG_LT_FF_LC3:

    @staticmethod
    def description():
        return ['%13s' % ('PG_LT_FF_LC3',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_LT_FF_LC3):

        FIELD_PG_LT_FF_LC3 = (PG_LT_FF_LC3 & DMD.DPIN96_OMNI.PG_LT_FF_LC3_PG_LT_FF_LC3) >> DMD.DPIN96_OMNI.PG_LT_FF_LC3_PG_LT_FF_LC3_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_LT_FF_LC3)[-8:])]

################################################################################
#
class PG_LT_FF_LVM_ADD:

    @staticmethod
    def description():
        return ['%17s' % ('PG_LT_FF_LVM_ADD',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_LT_FF_LVM_ADD):

        FIELD_PG_LT_FF_LVM_ADD = (PG_LT_FF_LVM_ADD & DMD.DPIN96_OMNI.PG_LT_FF_LVM_ADD_PG_LT_FF_LVM_ADD) >> DMD.DPIN96_OMNI.PG_LT_FF_LVM_ADD_PG_LT_FF_LVM_ADD_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_LT_FF_LVM_ADD)[-8:])]

################################################################################
#
class PG_LT_FF_LVM_CYC:

    @staticmethod
    def description():
        return ['%17s' % ('PG_LT_FF_LVM_CYC',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_LT_FF_LVM_CYC):

        FIELD_PG_LT_FF_LVM_CYC = (PG_LT_FF_LVM_CYC & DMD.DPIN96_OMNI.PG_LT_FF_LVM_CYC_PG_LT_FF_LVM_CYC) >> DMD.DPIN96_OMNI.PG_LT_FF_LVM_CYC_PG_LT_FF_LVM_CYC_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_LT_FF_LVM_CYC)[-8:])]

################################################################################
#
class PG_LT_FF_MAT_URAM:

    @staticmethod
    def description():
        return ['%18s' % ('PG_LT_FF_MAT_URAM',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_LT_FF_MAT_URAM):

        FIELD_PG_LT_FF_MAT_URAM = (PG_LT_FF_MAT_URAM & DMD.DPIN96_OMNI.PG_LT_FF_MAT_URAM_PG_LT_FF_MAT_URAM) >> DMD.DPIN96_OMNI.PG_LT_FF_MAT_URAM_PG_LT_FF_MAT_URAM_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_LT_FF_MAT_URAM)[-8:])]

################################################################################
#
class PG_LT_FF_REF:

    @staticmethod
    def description():
        return ['%13s' % ('PG_LT_FF_REF',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_LT_FF_REF):

        FIELD_PG_LT_FF_REF = (PG_LT_FF_REF & DMD.DPIN96_OMNI.PG_LT_FF_REF_PG_LT_FF_REF) >> DMD.DPIN96_OMNI.PG_LT_FF_REF_PG_LT_FF_REF_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_LT_FF_REF)[-8:])]

################################################################################
#
class PG_LT_FF_RPT:

    @staticmethod
    def description():
        return ['%13s' % ('PG_LT_FF_RPT',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_LT_FF_RPT):

        FIELD_PG_LT_FF_RPT = (PG_LT_FF_RPT & DMD.DPIN96_OMNI.PG_LT_FF_RPT_PG_LT_FF_RPT) >> DMD.DPIN96_OMNI.PG_LT_FF_RPT_PG_LT_FF_RPT_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_LT_FF_RPT)[-8:])]

################################################################################
#
class PG_LVM_ADD_MAX:

    @staticmethod
    def description():
        return ['%15s' % ('PG_LVM_ADD_MAX',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_LVM_ADD_MAX):

        FIELD_PG_LVM_ADD_MAX = (PG_LVM_ADD_MAX & DMD.DPIN96_OMNI.PG_LVM_ADD_MAX_PG_LVM_ADD_MAX) >> DMD.DPIN96_OMNI.PG_LVM_ADD_MAX_PG_LVM_ADD_MAX_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_LVM_ADD_MAX)[-8:])]

################################################################################
#
class PG_LVM_ADD_MIN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_LVM_ADD_MIN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_LVM_ADD_MIN):

        FIELD_PG_LVM_ADD_MIN = (PG_LVM_ADD_MIN & DMD.DPIN96_OMNI.PG_LVM_ADD_MIN_PG_LVM_ADD_MIN) >> DMD.DPIN96_OMNI.PG_LVM_ADD_MIN_PG_LVM_ADD_MIN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_LVM_ADD_MIN)[-8:])]

################################################################################
#
class PG_MAT_FF_EARLY:

    @staticmethod
    def description():
        return ['%16s' % ('PG_MAT_FF_EARLY',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_MAT_FF_EARLY):

        FIELD_PG_MAT_FF_EARLY = (PG_MAT_FF_EARLY & DMD.DPIN96_OMNI.PG_MAT_FF_EARLY_PG_MAT_FF_EARLY) >> DMD.DPIN96_OMNI.PG_MAT_FF_EARLY_PG_MAT_FF_EARLY_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_MAT_FF_EARLY)[-4:])]

################################################################################
#
class PG_MAT_FF_LATE:

    @staticmethod
    def description():
        return ['%15s' % ('PG_MAT_FF_LATE',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_MAT_FF_LATE):

        FIELD_PG_MAT_FF_LATE = (PG_MAT_FF_LATE & DMD.DPIN96_OMNI.PG_MAT_FF_LATE_PG_MAT_FF_LATE) >> DMD.DPIN96_OMNI.PG_MAT_FF_LATE_PG_MAT_FF_LATE_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_MAT_FF_LATE)[-4:])]

################################################################################
#
class PG_MD_CFG0:

    @staticmethod
    def description():
        return ['%11s' % ('PG_MD_CFG0',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_MD_CFG0):

        FIELD_PG_MD_CFG0 = (PG_MD_CFG0 & DMD.DPIN96_OMNI.PG_MD_CFG0_PG_MD_CFG0) >> DMD.DPIN96_OMNI.PG_MD_CFG0_PG_MD_CFG0_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_MD_CFG0)[-1:])]

################################################################################
#
class PG_MD_CFG1:

    @staticmethod
    def description():
        return ['%11s' % ('PG_MD_CFG1',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_MD_CFG1):

        FIELD_PG_MD_CFG1 = (PG_MD_CFG1 & DMD.DPIN96_OMNI.PG_MD_CFG1_PG_MD_CFG1) >> DMD.DPIN96_OMNI.PG_MD_CFG1_PG_MD_CFG1_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_MD_CFG1)[-1:])]

################################################################################
#
class PG_MD_DDUT:

    @staticmethod
    def description():
        return ['%11s' % ('PG_MD_DDUT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_MD_DDUT):

        FIELD_PG_MD_DDUT = (PG_MD_DDUT & DMD.DPIN96_OMNI.PG_MD_DDUT_PG_MD_DDUT) >> DMD.DPIN96_OMNI.PG_MD_DDUT_PG_MD_DDUT_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_MD_DDUT)[-2:])]

################################################################################
#
class PG_MD_DF_INV:

    @staticmethod
    def description():
        return ['%13s' % ('PG_MD_DF_INV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_MD_DF_INV):

        FIELD_PG_MD_DF_INV = (PG_MD_DF_INV & DMD.DPIN96_OMNI.PG_MD_DF_INV_PG_MD_DF_INV) >> DMD.DPIN96_OMNI.PG_MD_DF_INV_PG_MD_DF_INV_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_MD_DF_INV)[-2:])]

################################################################################
#
class PG_MD_DUT_EN:

    @staticmethod
    def description():
        return ['%13s' % ('PG_MD_DUT_EN',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_MD_DUT_EN):

        FIELD_PG_MD_DUT_EN = (PG_MD_DUT_EN & DMD.DPIN96_OMNI.PG_MD_DUT_EN_PG_MD_DUT_EN) >> DMD.DPIN96_OMNI.PG_MD_DUT_EN_PG_MD_DUT_EN_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_MD_DUT_EN)[-2:])]

################################################################################
#
class PG_MD_FDUT:

    @staticmethod
    def description():
        return ['%11s' % ('PG_MD_FDUT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_MD_FDUT):

        FIELD_PG_MD_FDUT = (PG_MD_FDUT & DMD.DPIN96_OMNI.PG_MD_FDUT_PG_MD_FDUT) >> DMD.DPIN96_OMNI.PG_MD_FDUT_PG_MD_FDUT_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_MD_FDUT)[-2:])]

################################################################################
#
class PG_MD_LD_SEL:

    @staticmethod
    def description():
        return ['%11s%11s%11s%11s' % ('PG_MD_SET0', 'PG_MD_SET1', 'PG_MD_SET2', 'PG_MD_SET3'),'%11s%11s%11s%11s' % ('----------', '----------', '----------', '----------')]

    @staticmethod
    def decode(PG_MD_LD_SEL):

        FIELD_PG_MD_SET0 = (PG_MD_LD_SEL & DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET0) >> DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET0_OFFSET
        FIELD_PG_MD_SET1 = (PG_MD_LD_SEL & DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET1) >> DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET1_OFFSET
        FIELD_PG_MD_SET2 = (PG_MD_LD_SEL & DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET2) >> DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET2_OFFSET
        FIELD_PG_MD_SET3 = (PG_MD_LD_SEL & DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET3) >> DMD.DPIN96_OMNI.PG_MD_LD_SEL_PG_MD_SET3_OFFSET

        return ['%11s%11s%11s%11s' % (ltoa(FIELD_PG_MD_SET0)[-2:],ltoa(FIELD_PG_MD_SET1)[-2:],ltoa(FIELD_PG_MD_SET2)[-2:],ltoa(FIELD_PG_MD_SET3)[-2:])]

################################################################################
#
class PG_MD_MX_DUT0:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT0',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT0):

        FIELD_PG_MD_MX_DUT0 = (PG_MD_MX_DUT0 & DMD.DPIN96_OMNI.PG_MD_MX_DUT0_PG_MD_MX_DUT0) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT0_PG_MD_MX_DUT0_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT0)[-2:])]

################################################################################
#
class PG_MD_MX_DUT1:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT1',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT1):

        FIELD_PG_MD_MX_DUT1 = (PG_MD_MX_DUT1 & DMD.DPIN96_OMNI.PG_MD_MX_DUT1_PG_MD_MX_DUT1) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT1_PG_MD_MX_DUT1_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT1)[-2:])]

################################################################################
#
class PG_MD_MX_DUT2:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT2',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT2):

        FIELD_PG_MD_MX_DUT2 = (PG_MD_MX_DUT2 & DMD.DPIN96_OMNI.PG_MD_MX_DUT2_PG_MD_MX_DUT2) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT2_PG_MD_MX_DUT2_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT2)[-2:])]

################################################################################
#
class PG_MD_MX_DUT3:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT3',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT3):

        FIELD_PG_MD_MX_DUT3 = (PG_MD_MX_DUT3 & DMD.DPIN96_OMNI.PG_MD_MX_DUT3_PG_MD_MX_DUT3) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT3_PG_MD_MX_DUT3_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT3)[-2:])]

################################################################################
#
class PG_MD_MX_DUT4:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT4',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT4):

        FIELD_PG_MD_MX_DUT4 = (PG_MD_MX_DUT4 & DMD.DPIN96_OMNI.PG_MD_MX_DUT4_PG_MD_MX_DUT4) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT4_PG_MD_MX_DUT4_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT4)[-2:])]

################################################################################
#
class PG_MD_MX_DUT5:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT5',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT5):

        FIELD_PG_MD_MX_DUT5 = (PG_MD_MX_DUT5 & DMD.DPIN96_OMNI.PG_MD_MX_DUT5_PG_MD_MX_DUT5) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT5_PG_MD_MX_DUT5_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT5)[-2:])]

################################################################################
#
class PG_MD_MX_DUT6:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT6',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT6):

        FIELD_PG_MD_MX_DUT6 = (PG_MD_MX_DUT6 & DMD.DPIN96_OMNI.PG_MD_MX_DUT6_PG_MD_MX_DUT6) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT6_PG_MD_MX_DUT6_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT6)[-2:])]

################################################################################
#
class PG_MD_MX_DUT7:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_DUT7',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_DUT7):

        FIELD_PG_MD_MX_DUT7 = (PG_MD_MX_DUT7 & DMD.DPIN96_OMNI.PG_MD_MX_DUT7_PG_MD_MX_DUT7) >> DMD.DPIN96_OMNI.PG_MD_MX_DUT7_PG_MD_MX_DUT7_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_DUT7)[-2:])]

################################################################################
#
class PG_MD_MX_IGNF:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_MX_IGNF',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_MX_IGNF):

        FIELD_PG_MD_MX_IGNF = (PG_MD_MX_IGNF & DMD.DPIN96_OMNI.PG_MD_MX_IGNF_PG_MD_MX_IGNF) >> DMD.DPIN96_OMNI.PG_MD_MX_IGNF_PG_MD_MX_IGNF_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_MX_IGNF)[-1:])]

################################################################################
#
class PG_MD_MX_WE:

    @staticmethod
    def description():
        return ['' % (),'' % ()]

    @staticmethod
    def decode(PG_MD_MX_WE):


        return ['' % ()]

################################################################################
#
class PG_MD_PFSF_SEL:

    @staticmethod
    def description():
        return ['%15s' % ('PG_MD_PFSF_SEL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_MD_PFSF_SEL):

        FIELD_PG_MD_PFSF_SEL = (PG_MD_PFSF_SEL & DMD.DPIN96_OMNI.PG_MD_PFSF_SEL_PG_MD_PFSF_SEL) >> DMD.DPIN96_OMNI.PG_MD_PFSF_SEL_PG_MD_PFSF_SEL_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_MD_PFSF_SEL)[-1:])]

################################################################################
#
class PG_MD_RST_EN:

    @staticmethod
    def description():
        return ['%13s' % ('PG_MD_RST_EN',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_MD_RST_EN):

        FIELD_PG_MD_RST_EN = (PG_MD_RST_EN & DMD.DPIN96_OMNI.PG_MD_RST_EN_PG_MD_RST_EN) >> DMD.DPIN96_OMNI.PG_MD_RST_EN_PG_MD_RST_EN_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_MD_RST_EN)[-1:])]

################################################################################
#
class PG_MD_STOP_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_MD_STOP_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_MD_STOP_EN):

        FIELD_PG_MD_STOP_EN = (PG_MD_STOP_EN & DMD.DPIN96_OMNI.PG_MD_STOP_EN_PG_MD_STOP_EN) >> DMD.DPIN96_OMNI.PG_MD_STOP_EN_PG_MD_STOP_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_MD_STOP_EN)[-1:])]

################################################################################
#
class PG_OUT_EM0_ADD:

    @staticmethod
    def description():
        return ['%15s' % ('PG_OUT_EM0_ADD',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_ADD):

        FIELD_PG_OUT_EM0_ADD = (PG_OUT_EM0_ADD & DMD.DPIN96_OMNI.PG_OUT_EM0_ADD_PG_OUT_EM0_ADD) >> DMD.DPIN96_OMNI.PG_OUT_EM0_ADD_PG_OUT_EM0_ADD_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_OUT_EM0_ADD)[-8:])]

################################################################################
#
class PG_OUT_EM0_ADD_ALT:

    @staticmethod
    def description():
        return ['%19s' % ('PG_OUT_EM0_ADD_ALT',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_ADD_ALT):

        FIELD_PG_OUT_EM0_ADD_ALT = (PG_OUT_EM0_ADD_ALT & DMD.DPIN96_OMNI.PG_OUT_EM0_ADD_ALT_PG_OUT_EM0_ADD_ALT) >> DMD.DPIN96_OMNI.PG_OUT_EM0_ADD_ALT_PG_OUT_EM0_ADD_ALT_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_OUT_EM0_ADD_ALT)[-8:])]

################################################################################
#
class PG_OUT_EM0_BDIR_A:

    @staticmethod
    def description():
        return ['%18s' % ('PG_OUT_EM0_BDIR_A',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_BDIR_A):

        FIELD_PG_OUT_EM0_BDIR_A = (PG_OUT_EM0_BDIR_A & DMD.DPIN96_OMNI.PG_OUT_EM0_BDIR_A_PG_OUT_EM0_BDIR_A) >> DMD.DPIN96_OMNI.PG_OUT_EM0_BDIR_A_PG_OUT_EM0_BDIR_A_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_OUT_EM0_BDIR_A)[-1:])]

################################################################################
#
class PG_OUT_EM0_BDIR_B:

    @staticmethod
    def description():
        return ['%18s' % ('PG_OUT_EM0_BDIR_B',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_BDIR_B):

        FIELD_PG_OUT_EM0_BDIR_B = (PG_OUT_EM0_BDIR_B & DMD.DPIN96_OMNI.PG_OUT_EM0_BDIR_B_PG_OUT_EM0_BDIR_B) >> DMD.DPIN96_OMNI.PG_OUT_EM0_BDIR_B_PG_OUT_EM0_BDIR_B_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_OUT_EM0_BDIR_B)[-1:])]

################################################################################
#
class PG_OUT_EM0_CH_1_SF:

    @staticmethod
    def description():
        return ['%19s' % ('PG_OUT_EM0_CH_1_SF',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_CH_1_SF):

        FIELD_PG_OUT_EM0_CH_1_SF = (PG_OUT_EM0_CH_1_SF & DMD.DPIN96_OMNI.PG_OUT_EM0_CH_1_SF_PG_OUT_EM0_CH_1_SF) >> DMD.DPIN96_OMNI.PG_OUT_EM0_CH_1_SF_PG_OUT_EM0_CH_1_SF_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_OUT_EM0_CH_1_SF)[-8:])]

################################################################################
#
class PG_OUT_EM0_CH_1_SF_MS:

    @staticmethod
    def description():
        return ['%22s' % ('PG_OUT_EM0_CH_1_SF_MS',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_CH_1_SF_MS):

        FIELD_PG_OUT_EM0_CH_1_SF_MS = (PG_OUT_EM0_CH_1_SF_MS & DMD.DPIN96_OMNI.PG_OUT_EM0_CH_1_SF_MS_PG_OUT_EM0_CH_1_SF_MS) >> DMD.DPIN96_OMNI.PG_OUT_EM0_CH_1_SF_MS_PG_OUT_EM0_CH_1_SF_MS_OFFSET

        return ['%22s' % (ltoa(FIELD_PG_OUT_EM0_CH_1_SF_MS)[-4:])]

################################################################################
#
class PG_OUT_EM0_CH_2_SF:

    @staticmethod
    def description():
        return ['%19s' % ('PG_OUT_EM0_CH_2_SF',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_CH_2_SF):

        FIELD_PG_OUT_EM0_CH_2_SF = (PG_OUT_EM0_CH_2_SF & DMD.DPIN96_OMNI.PG_OUT_EM0_CH_2_SF_PG_OUT_EM0_CH_2_SF) >> DMD.DPIN96_OMNI.PG_OUT_EM0_CH_2_SF_PG_OUT_EM0_CH_2_SF_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_OUT_EM0_CH_2_SF)[-8:])]

################################################################################
#
class PG_OUT_EM0_CH_2_SF_MS:

    @staticmethod
    def description():
        return ['%22s' % ('PG_OUT_EM0_CH_2_SF_MS',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(PG_OUT_EM0_CH_2_SF_MS):

        FIELD_PG_OUT_EM0_CH_2_SF_MS = (PG_OUT_EM0_CH_2_SF_MS & DMD.DPIN96_OMNI.PG_OUT_EM0_CH_2_SF_MS_PG_OUT_EM0_CH_2_SF_MS) >> DMD.DPIN96_OMNI.PG_OUT_EM0_CH_2_SF_MS_PG_OUT_EM0_CH_2_SF_MS_OFFSET

        return ['%22s' % (ltoa(FIELD_PG_OUT_EM0_CH_2_SF_MS)[-4:])]

################################################################################
#
class PG_OUT_EM1_BDIR_C:

    @staticmethod
    def description():
        return ['%18s' % ('PG_OUT_EM1_BDIR_C',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_OUT_EM1_BDIR_C):

        FIELD_PG_OUT_EM1_BDIR_C = (PG_OUT_EM1_BDIR_C & DMD.DPIN96_OMNI.PG_OUT_EM1_BDIR_C_PG_OUT_EM1_BDIR_C) >> DMD.DPIN96_OMNI.PG_OUT_EM1_BDIR_C_PG_OUT_EM1_BDIR_C_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_OUT_EM1_BDIR_C)[-1:])]

################################################################################
#
class PG_OUT_EM1_BDIR_D:

    @staticmethod
    def description():
        return ['%18s' % ('PG_OUT_EM1_BDIR_D',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_OUT_EM1_BDIR_D):

        FIELD_PG_OUT_EM1_BDIR_D = (PG_OUT_EM1_BDIR_D & DMD.DPIN96_OMNI.PG_OUT_EM1_BDIR_D_PG_OUT_EM1_BDIR_D) >> DMD.DPIN96_OMNI.PG_OUT_EM1_BDIR_D_PG_OUT_EM1_BDIR_D_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_OUT_EM1_BDIR_D)[-1:])]

################################################################################
#
class PG_OUT_EM1_CH_1_SF:

    @staticmethod
    def description():
        return ['%19s' % ('PG_OUT_EM1_CH_1_SF',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_OUT_EM1_CH_1_SF):

        FIELD_PG_OUT_EM1_CH_1_SF = (PG_OUT_EM1_CH_1_SF & DMD.DPIN96_OMNI.PG_OUT_EM1_CH_1_SF_PG_OUT_EM1_CH_1_SF) >> DMD.DPIN96_OMNI.PG_OUT_EM1_CH_1_SF_PG_OUT_EM1_CH_1_SF_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_OUT_EM1_CH_1_SF)[-8:])]

################################################################################
#
class PG_OUT_EM1_CH_1_SF_MS:

    @staticmethod
    def description():
        return ['%22s' % ('PG_OUT_EM1_CH_1_SF_MS',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(PG_OUT_EM1_CH_1_SF_MS):

        FIELD_PG_OUT_EM1_CH_1_SF_MS = (PG_OUT_EM1_CH_1_SF_MS & DMD.DPIN96_OMNI.PG_OUT_EM1_CH_1_SF_MS_PG_OUT_EM1_CH_1_SF_MS) >> DMD.DPIN96_OMNI.PG_OUT_EM1_CH_1_SF_MS_PG_OUT_EM1_CH_1_SF_MS_OFFSET

        return ['%22s' % (ltoa(FIELD_PG_OUT_EM1_CH_1_SF_MS)[-4:])]

################################################################################
#
class PG_OUT_EM1_CH_2_SF:

    @staticmethod
    def description():
        return ['%19s' % ('PG_OUT_EM1_CH_2_SF',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_OUT_EM1_CH_2_SF):

        FIELD_PG_OUT_EM1_CH_2_SF = (PG_OUT_EM1_CH_2_SF & DMD.DPIN96_OMNI.PG_OUT_EM1_CH_2_SF_PG_OUT_EM1_CH_2_SF) >> DMD.DPIN96_OMNI.PG_OUT_EM1_CH_2_SF_PG_OUT_EM1_CH_2_SF_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_OUT_EM1_CH_2_SF)[-8:])]

################################################################################
#
class PG_OUT_EM1_CH_2_SF_MS:

    @staticmethod
    def description():
        return ['%22s' % ('PG_OUT_EM1_CH_2_SF_MS',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(PG_OUT_EM1_CH_2_SF_MS):

        FIELD_PG_OUT_EM1_CH_2_SF_MS = (PG_OUT_EM1_CH_2_SF_MS & DMD.DPIN96_OMNI.PG_OUT_EM1_CH_2_SF_MS_PG_OUT_EM1_CH_2_SF_MS) >> DMD.DPIN96_OMNI.PG_OUT_EM1_CH_2_SF_MS_PG_OUT_EM1_CH_2_SF_MS_OFFSET

        return ['%22s' % (ltoa(FIELD_PG_OUT_EM1_CH_2_SF_MS)[-4:])]

################################################################################
#
class PG_OUT_EM_ALT_XFR:

    @staticmethod
    def description():
        return ['%18s' % ('PG_OUT_EM_ALT_XFR',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_OUT_EM_ALT_XFR):

        FIELD_PG_OUT_EM_ALT_XFR = (PG_OUT_EM_ALT_XFR & DMD.DPIN96_OMNI.PG_OUT_EM_ALT_XFR_PG_OUT_EM_ALT_XFR) >> DMD.DPIN96_OMNI.PG_OUT_EM_ALT_XFR_PG_OUT_EM_ALT_XFR_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_OUT_EM_ALT_XFR)[-1:])]

################################################################################
#
class PG_OUT_EM_ALT_XFR2:

    @staticmethod
    def description():
        return ['%19s' % ('PG_OUT_EM_ALT_XFR2',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_OUT_EM_ALT_XFR2):

        FIELD_PG_OUT_EM_ALT_XFR2 = (PG_OUT_EM_ALT_XFR2 & DMD.DPIN96_OMNI.PG_OUT_EM_ALT_XFR2_PG_OUT_EM_ALT_XFR2) >> DMD.DPIN96_OMNI.PG_OUT_EM_ALT_XFR2_PG_OUT_EM_ALT_XFR2_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_OUT_EM_ALT_XFR2)[-1:])]

################################################################################
#
class PG_OUT_EM_DRAM_STRT:

    @staticmethod
    def description():
        return ['%20s' % ('PG_OUT_EM_DRAM_STRT',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_OUT_EM_DRAM_STRT):

        FIELD_PG_OUT_EM_DRAM_STRT = (PG_OUT_EM_DRAM_STRT & DMD.DPIN96_OMNI.PG_OUT_EM_DRAM_STRT_PG_OUT_EM_DRAM_STRT) >> DMD.DPIN96_OMNI.PG_OUT_EM_DRAM_STRT_PG_OUT_EM_DRAM_STRT_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_OUT_EM_DRAM_STRT)[-1:])]

################################################################################
#
class PG_OUT_EM_MEM_SEL:

    @staticmethod
    def description():
        return ['%18s' % ('PG_OUT_EM_MEM_SEL',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_OUT_EM_MEM_SEL):

        FIELD_PG_OUT_EM_MEM_SEL = (PG_OUT_EM_MEM_SEL & DMD.DPIN96_OMNI.PG_OUT_EM_MEM_SEL_PG_OUT_EM_MEM_SEL) >> DMD.DPIN96_OMNI.PG_OUT_EM_MEM_SEL_PG_OUT_EM_MEM_SEL_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_OUT_EM_MEM_SEL)[-1:])]

################################################################################
#
class PG_OUT_EM_XFR:

    @staticmethod
    def description():
        return ['%14s' % ('PG_OUT_EM_XFR',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_OUT_EM_XFR):

        FIELD_PG_OUT_EM_XFR = (PG_OUT_EM_XFR & DMD.DPIN96_OMNI.PG_OUT_EM_XFR_PG_OUT_EM_XFR) >> DMD.DPIN96_OMNI.PG_OUT_EM_XFR_PG_OUT_EM_XFR_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_OUT_EM_XFR)[-1:])]

################################################################################
#
class PG_OUT_EM_XFR2:

    @staticmethod
    def description():
        return ['%15s' % ('PG_OUT_EM_XFR2',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_OUT_EM_XFR2):

        FIELD_PG_OUT_EM_XFR2 = (PG_OUT_EM_XFR2 & DMD.DPIN96_OMNI.PG_OUT_EM_XFR2_PG_OUT_EM_XFR2) >> DMD.DPIN96_OMNI.PG_OUT_EM_XFR2_PG_OUT_EM_XFR2_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_OUT_EM_XFR2)[-1:])]

################################################################################
#
class PG_OUT_FLG_DEL:

    @staticmethod
    def description():
        return ['%15s' % ('PG_OUT_FLG_DEL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_OUT_FLG_DEL):

        FIELD_PG_OUT_FLG_DEL = (PG_OUT_FLG_DEL & DMD.DPIN96_OMNI.PG_OUT_FLG_DEL_PG_OUT_FLG_DEL) >> DMD.DPIN96_OMNI.PG_OUT_FLG_DEL_PG_OUT_FLG_DEL_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_OUT_FLG_DEL)[-1:])]

################################################################################
#
class PG_PF_END:

    @staticmethod
    def description():
        return ['%10s' % ('PG_PF_END',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PG_PF_END):

        FIELD_PG_PF_END = (PG_PF_END & DMD.DPIN96_OMNI.PG_PF_END_PG_PF_END) >> DMD.DPIN96_OMNI.PG_PF_END_PG_PF_END_OFFSET

        return ['%10s' % (ltoa(FIELD_PG_PF_END)[-1:])]

################################################################################
#
class PG_PF_STRT:

    @staticmethod
    def description():
        return ['%11s' % ('PG_PF_STRT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_PF_STRT):

        FIELD_PG_PF_STRT = (PG_PF_STRT & DMD.DPIN96_OMNI.PG_PF_STRT_PG_PF_STRT) >> DMD.DPIN96_OMNI.PG_PF_STRT_PG_PF_STRT_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_PF_STRT)[-1:])]

################################################################################
#
class PG_RAM_SUB_RTN_STCK:

    @staticmethod
    def description():
        return ['%20s' % ('PG_RAM_SUB_RTN_STCK',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_RAM_SUB_RTN_STCK):

        FIELD_PG_RAM_SUB_RTN_STCK = (PG_RAM_SUB_RTN_STCK & DMD.DPIN96_OMNI.PG_RAM_SUB_RTN_STCK_PG_RAM_SUB_RTN_STCK) >> DMD.DPIN96_OMNI.PG_RAM_SUB_RTN_STCK_PG_RAM_SUB_RTN_STCK_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_RAM_SUB_RTN_STCK)[-3:])]

################################################################################
#
class PG_REF_ADD:

    @staticmethod
    def description():
        return ['%11s' % ('PG_REF_ADD',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_REF_ADD):

        FIELD_PG_REF_ADD = (PG_REF_ADD & DMD.DPIN96_OMNI.PG_REF_ADD_PG_REF_ADD) >> DMD.DPIN96_OMNI.PG_REF_ADD_PG_REF_ADD_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_REF_ADD)[-3:])]

################################################################################
#
class PG_REF_HI16:

    @staticmethod
    def description():
        return ['%12s' % ('PG_REF_HI16',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_REF_HI16):

        FIELD_PG_REF_HI16 = (PG_REF_HI16 & DMD.DPIN96_OMNI.PG_REF_HI16_PG_REF_HI16) >> DMD.DPIN96_OMNI.PG_REF_HI16_PG_REF_HI16_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_REF_HI16)[-1:])]

################################################################################
#
class PG_REF_MOD:

    @staticmethod
    def description():
        return ['%11s' % ('PG_REF_MOD',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_REF_MOD):

        FIELD_PG_REF_MOD = (PG_REF_MOD & DMD.DPIN96_OMNI.PG_REF_MOD_PG_REF_MOD) >> DMD.DPIN96_OMNI.PG_REF_MOD_PG_REF_MOD_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_REF_MOD)[-1:])]

################################################################################
#
class PG_REF_PRE:

    @staticmethod
    def description():
        return ['%11s' % ('PG_REF_PRE',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_REF_PRE):

        FIELD_PG_REF_PRE = (PG_REF_PRE & DMD.DPIN96_OMNI.PG_REF_PRE_PG_REF_PRE) >> DMD.DPIN96_OMNI.PG_REF_PRE_PG_REF_PRE_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_REF_PRE)[-8:])]

################################################################################
#
class PG_RPT:

    @staticmethod
    def description():
        return ['%9s' % ('PG_RPT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PG_RPT):

        FIELD_PG_RPT = (PG_RPT & DMD.DPIN96_OMNI.PG_RPT_PG_RPT) >> DMD.DPIN96_OMNI.PG_RPT_PG_RPT_OFFSET

        return ['%9s' % (ltoa(FIELD_PG_RPT)[-8:])]

################################################################################
#
class PG_SCOP_MX:

    @staticmethod
    def description():
        return ['%11s' % ('PG_SCOP_MX',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_SCOP_MX):

        FIELD_PG_SCOP_MX = (PG_SCOP_MX & DMD.DPIN96_OMNI.PG_SCOP_MX_PG_SCOP_MX) >> DMD.DPIN96_OMNI.PG_SCOP_MX_PG_SCOP_MX_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_SCOP_MX)[-1:])]

################################################################################
#
class PG_SCR_DB_MX_DAT_MX:

    @staticmethod
    def description():
        return ['%20s' % ('PG_SCR_DB_MX_DAT_MX',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_DAT_MX):

        FIELD_PG_SCR_DB_MX_DAT_MX = (PG_SCR_DB_MX_DAT_MX & DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_MX_PG_SCR_DB_MX_DAT_MX) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_MX_PG_SCR_DB_MX_DAT_MX_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_SCR_DB_MX_DAT_MX)[-4:])]

################################################################################
#
class PG_SCR_DB_MX_DAT_MY:

    @staticmethod
    def description():
        return ['%20s' % ('PG_SCR_DB_MX_DAT_MY',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_DAT_MY):

        FIELD_PG_SCR_DB_MX_DAT_MY = (PG_SCR_DB_MX_DAT_MY & DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_MY_PG_SCR_DB_MX_DAT_MY) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_MY_PG_SCR_DB_MX_DAT_MY_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_SCR_DB_MX_DAT_MY)[-4:])]

################################################################################
#
class PG_SCR_DB_MX_DAT_MZ:

    @staticmethod
    def description():
        return ['%20s' % ('PG_SCR_DB_MX_DAT_MZ',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_DAT_MZ):

        FIELD_PG_SCR_DB_MX_DAT_MZ = (PG_SCR_DB_MX_DAT_MZ & DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_MZ_PG_SCR_DB_MX_DAT_MZ) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_MZ_PG_SCR_DB_MX_DAT_MZ_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_SCR_DB_MX_DAT_MZ)[-2:])]

################################################################################
#
class PG_SCR_DB_MX_DAT_NX:

    @staticmethod
    def description():
        return ['%20s' % ('PG_SCR_DB_MX_DAT_NX',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_DAT_NX):

        FIELD_PG_SCR_DB_MX_DAT_NX = (PG_SCR_DB_MX_DAT_NX & DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_NX_PG_SCR_DB_MX_DAT_NX) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_NX_PG_SCR_DB_MX_DAT_NX_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_SCR_DB_MX_DAT_NX)[-4:])]

################################################################################
#
class PG_SCR_DB_MX_DAT_NY:

    @staticmethod
    def description():
        return ['%20s' % ('PG_SCR_DB_MX_DAT_NY',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_DAT_NY):

        FIELD_PG_SCR_DB_MX_DAT_NY = (PG_SCR_DB_MX_DAT_NY & DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_NY_PG_SCR_DB_MX_DAT_NY) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_NY_PG_SCR_DB_MX_DAT_NY_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_SCR_DB_MX_DAT_NY)[-4:])]

################################################################################
#
class PG_SCR_DB_MX_DAT_NZ:

    @staticmethod
    def description():
        return ['%20s' % ('PG_SCR_DB_MX_DAT_NZ',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_DAT_NZ):

        FIELD_PG_SCR_DB_MX_DAT_NZ = (PG_SCR_DB_MX_DAT_NZ & DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_NZ_PG_SCR_DB_MX_DAT_NZ) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_DAT_NZ_PG_SCR_DB_MX_DAT_NZ_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_SCR_DB_MX_DAT_NZ)[-2:])]

################################################################################
#
class PG_SCR_DB_MX_EN_M:

    @staticmethod
    def description():
        return ['%18s' % ('PG_SCR_DB_MX_EN_M',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_EN_M):

        FIELD_PG_SCR_DB_MX_EN_M = (PG_SCR_DB_MX_EN_M & DMD.DPIN96_OMNI.PG_SCR_DB_MX_EN_M_PG_SCR_DB_MX_EN_M) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_EN_M_PG_SCR_DB_MX_EN_M_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_SCR_DB_MX_EN_M)[-1:])]

################################################################################
#
class PG_SCR_DB_MX_EN_N:

    @staticmethod
    def description():
        return ['%18s' % ('PG_SCR_DB_MX_EN_N',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_SCR_DB_MX_EN_N):

        FIELD_PG_SCR_DB_MX_EN_N = (PG_SCR_DB_MX_EN_N & DMD.DPIN96_OMNI.PG_SCR_DB_MX_EN_N_PG_SCR_DB_MX_EN_N) >> DMD.DPIN96_OMNI.PG_SCR_DB_MX_EN_N_PG_SCR_DB_MX_EN_N_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_SCR_DB_MX_EN_N)[-1:])]

################################################################################
#
class PG_SCR_MX_MA:

    @staticmethod
    def description():
        return ['%13s' % ('PG_SCR_MX_MA',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_SCR_MX_MA):

        FIELD_PG_SCR_MX_MA = (PG_SCR_MX_MA & DMD.DPIN96_OMNI.PG_SCR_MX_MA_PG_SCR_MX_MA) >> DMD.DPIN96_OMNI.PG_SCR_MX_MA_PG_SCR_MX_MA_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_SCR_MX_MA)[-2:])]

################################################################################
#
class PG_SCR_MX_MB:

    @staticmethod
    def description():
        return ['%13s' % ('PG_SCR_MX_MB',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_SCR_MX_MB):

        FIELD_PG_SCR_MX_MB = (PG_SCR_MX_MB & DMD.DPIN96_OMNI.PG_SCR_MX_MB_PG_SCR_MX_MB) >> DMD.DPIN96_OMNI.PG_SCR_MX_MB_PG_SCR_MX_MB_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_SCR_MX_MB)[-2:])]

################################################################################
#
class PG_SCR_MX_MC:

    @staticmethod
    def description():
        return ['%13s' % ('PG_SCR_MX_MC',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_SCR_MX_MC):

        FIELD_PG_SCR_MX_MC = (PG_SCR_MX_MC & DMD.DPIN96_OMNI.PG_SCR_MX_MC_PG_SCR_MX_MC) >> DMD.DPIN96_OMNI.PG_SCR_MX_MC_PG_SCR_MX_MC_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_SCR_MX_MC)[-2:])]

################################################################################
#
class PG_SCR_MX_NA:

    @staticmethod
    def description():
        return ['%13s' % ('PG_SCR_MX_NA',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_SCR_MX_NA):

        FIELD_PG_SCR_MX_NA = (PG_SCR_MX_NA & DMD.DPIN96_OMNI.PG_SCR_MX_NA_PG_SCR_MX_NA) >> DMD.DPIN96_OMNI.PG_SCR_MX_NA_PG_SCR_MX_NA_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_SCR_MX_NA)[-2:])]

################################################################################
#
class PG_SCR_MX_NB:

    @staticmethod
    def description():
        return ['%13s' % ('PG_SCR_MX_NB',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_SCR_MX_NB):

        FIELD_PG_SCR_MX_NB = (PG_SCR_MX_NB & DMD.DPIN96_OMNI.PG_SCR_MX_NB_PG_SCR_MX_NB) >> DMD.DPIN96_OMNI.PG_SCR_MX_NB_PG_SCR_MX_NB_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_SCR_MX_NB)[-2:])]

################################################################################
#
class PG_SCR_MX_NC:

    @staticmethod
    def description():
        return ['%13s' % ('PG_SCR_MX_NC',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_SCR_MX_NC):

        FIELD_PG_SCR_MX_NC = (PG_SCR_MX_NC & DMD.DPIN96_OMNI.PG_SCR_MX_NC_PG_SCR_MX_NC) >> DMD.DPIN96_OMNI.PG_SCR_MX_NC_PG_SCR_MX_NC_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_SCR_MX_NC)[-2:])]

################################################################################
#
class PG_SCR_OUT_M0:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_OUT_M0',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_OUT_M0):

        FIELD_PG_SCR_OUT_M0 = (PG_SCR_OUT_M0 & DMD.DPIN96_OMNI.PG_SCR_OUT_M0_PG_SCR_OUT_M0) >> DMD.DPIN96_OMNI.PG_SCR_OUT_M0_PG_SCR_OUT_M0_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_OUT_M0)[-8:])]

################################################################################
#
class PG_SCR_OUT_M1:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_OUT_M1',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_OUT_M1):

        FIELD_PG_SCR_OUT_M1 = (PG_SCR_OUT_M1 & DMD.DPIN96_OMNI.PG_SCR_OUT_M1_PG_SCR_OUT_M1) >> DMD.DPIN96_OMNI.PG_SCR_OUT_M1_PG_SCR_OUT_M1_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_OUT_M1)[-4:])]

################################################################################
#
class PG_SCR_OUT_N0:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_OUT_N0',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_OUT_N0):

        FIELD_PG_SCR_OUT_N0 = (PG_SCR_OUT_N0 & DMD.DPIN96_OMNI.PG_SCR_OUT_N0_PG_SCR_OUT_N0) >> DMD.DPIN96_OMNI.PG_SCR_OUT_N0_PG_SCR_OUT_N0_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_OUT_N0)[-8:])]

################################################################################
#
class PG_SCR_OUT_N1:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_OUT_N1',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_OUT_N1):

        FIELD_PG_SCR_OUT_N1 = (PG_SCR_OUT_N1 & DMD.DPIN96_OMNI.PG_SCR_OUT_N1_PG_SCR_OUT_N1) >> DMD.DPIN96_OMNI.PG_SCR_OUT_N1_PG_SCR_OUT_N1_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_OUT_N1)[-4:])]

################################################################################
#
class PG_SCR_RAM_MA:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_RAM_MA',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_RAM_MA):

        FIELD_PG_SCR_RAM_MA = (PG_SCR_RAM_MA & DMD.DPIN96_OMNI.PG_SCR_RAM_MA_PG_SCR_RAM_MA) >> DMD.DPIN96_OMNI.PG_SCR_RAM_MA_PG_SCR_RAM_MA_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_RAM_MA)[-3:])]

################################################################################
#
class PG_SCR_RAM_MB:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_RAM_MB',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_RAM_MB):

        FIELD_PG_SCR_RAM_MB = (PG_SCR_RAM_MB & DMD.DPIN96_OMNI.PG_SCR_RAM_MB_PG_SCR_RAM_MB) >> DMD.DPIN96_OMNI.PG_SCR_RAM_MB_PG_SCR_RAM_MB_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_RAM_MB)[-3:])]

################################################################################
#
class PG_SCR_RAM_MC:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_RAM_MC',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_RAM_MC):

        FIELD_PG_SCR_RAM_MC = (PG_SCR_RAM_MC & DMD.DPIN96_OMNI.PG_SCR_RAM_MC_PG_SCR_RAM_MC) >> DMD.DPIN96_OMNI.PG_SCR_RAM_MC_PG_SCR_RAM_MC_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_RAM_MC)[-3:])]

################################################################################
#
class PG_SCR_RAM_NA:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_RAM_NA',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_RAM_NA):

        FIELD_PG_SCR_RAM_NA = (PG_SCR_RAM_NA & DMD.DPIN96_OMNI.PG_SCR_RAM_NA_PG_SCR_RAM_NA) >> DMD.DPIN96_OMNI.PG_SCR_RAM_NA_PG_SCR_RAM_NA_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_RAM_NA)[-3:])]

################################################################################
#
class PG_SCR_RAM_NB:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_RAM_NB',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_RAM_NB):

        FIELD_PG_SCR_RAM_NB = (PG_SCR_RAM_NB & DMD.DPIN96_OMNI.PG_SCR_RAM_NB_PG_SCR_RAM_NB) >> DMD.DPIN96_OMNI.PG_SCR_RAM_NB_PG_SCR_RAM_NB_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_RAM_NB)[-3:])]

################################################################################
#
class PG_SCR_RAM_NC:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SCR_RAM_NC',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SCR_RAM_NC):

        FIELD_PG_SCR_RAM_NC = (PG_SCR_RAM_NC & DMD.DPIN96_OMNI.PG_SCR_RAM_NC_PG_SCR_RAM_NC) >> DMD.DPIN96_OMNI.PG_SCR_RAM_NC_PG_SCR_RAM_NC_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SCR_RAM_NC)[-3:])]

################################################################################
#
class PG_SET_FLG0:

    @staticmethod
    def description():
        return ['%12s' % ('PG_SET_FLG0',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_SET_FLG0):

        FIELD_PG_SET_FLG0 = (PG_SET_FLG0 & DMD.DPIN96_OMNI.PG_SET_FLG0_PG_SET_FLG0) >> DMD.DPIN96_OMNI.PG_SET_FLG0_PG_SET_FLG0_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_SET_FLG0)[-8:])]

################################################################################
#
class PG_SET_FLG1:

    @staticmethod
    def description():
        return ['%12s' % ('PG_SET_FLG1',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_SET_FLG1):

        FIELD_PG_SET_FLG1 = (PG_SET_FLG1 & DMD.DPIN96_OMNI.PG_SET_FLG1_PG_SET_FLG1) >> DMD.DPIN96_OMNI.PG_SET_FLG1_PG_SET_FLG1_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_SET_FLG1)[-2:])]

################################################################################
#
class PG_SF_BACK_DEL:

    @staticmethod
    def description():
        return ['%15s' % ('PG_SF_BACK_DEL',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_SF_BACK_DEL):

        FIELD_PG_SF_BACK_DEL = (PG_SF_BACK_DEL & DMD.DPIN96_OMNI.PG_SF_BACK_DEL_PG_SF_BACK_DEL) >> DMD.DPIN96_OMNI.PG_SF_BACK_DEL_PG_SF_BACK_DEL_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_SF_BACK_DEL)[-2:])]

################################################################################
#
class PG_SF_BACK_DEL_2:

    @staticmethod
    def description():
        return ['%17s' % ('PG_SF_BACK_DEL_2',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_SF_BACK_DEL_2):

        FIELD_PG_SF_BACK_DEL_2 = (PG_SF_BACK_DEL_2 & DMD.DPIN96_OMNI.PG_SF_BACK_DEL_2_PG_SF_BACK_DEL_2) >> DMD.DPIN96_OMNI.PG_SF_BACK_DEL_2_PG_SF_BACK_DEL_2_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_SF_BACK_DEL_2)[-1:])]

################################################################################
#
class PG_SF_BACK_OUT_DEL:

    @staticmethod
    def description():
        return ['%19s' % ('PG_SF_BACK_OUT_DEL',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_SF_BACK_OUT_DEL):

        FIELD_PG_SF_BACK_OUT_DEL = (PG_SF_BACK_OUT_DEL & DMD.DPIN96_OMNI.PG_SF_BACK_OUT_DEL_PG_SF_BACK_OUT_DEL) >> DMD.DPIN96_OMNI.PG_SF_BACK_OUT_DEL_PG_SF_BACK_OUT_DEL_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_SF_BACK_OUT_DEL)[-2:])]

################################################################################
#
class PG_SF_CLCT:

    @staticmethod
    def description():
        return ['%11s' % ('PG_SF_CLCT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_SF_CLCT):

        FIELD_PG_SF_CLCT = (PG_SF_CLCT & DMD.DPIN96_OMNI.PG_SF_CLCT_PG_SF_CLCT) >> DMD.DPIN96_OMNI.PG_SF_CLCT_PG_SF_CLCT_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_SF_CLCT)[-2:])]

################################################################################
#
class PG_SF_DEL:

    @staticmethod
    def description():
        return ['%10s' % ('PG_SF_DEL',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PG_SF_DEL):

        FIELD_PG_SF_DEL = (PG_SF_DEL & DMD.DPIN96_OMNI.PG_SF_DEL_PG_SF_DEL) >> DMD.DPIN96_OMNI.PG_SF_DEL_PG_SF_DEL_OFFSET

        return ['%10s' % (ltoa(FIELD_PG_SF_DEL)[-2:])]

################################################################################
#
class PG_SF_DEL_2:

    @staticmethod
    def description():
        return ['%12s' % ('PG_SF_DEL_2',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_SF_DEL_2):

        FIELD_PG_SF_DEL_2 = (PG_SF_DEL_2 & DMD.DPIN96_OMNI.PG_SF_DEL_2_PG_SF_DEL_2) >> DMD.DPIN96_OMNI.PG_SF_DEL_2_PG_SF_DEL_2_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_SF_DEL_2)[-1:])]

################################################################################
#
class PG_SF_END:

    @staticmethod
    def description():
        return ['%10s' % ('PG_SF_END',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PG_SF_END):

        FIELD_PG_SF_END = (PG_SF_END & DMD.DPIN96_OMNI.PG_SF_END_PG_SF_END) >> DMD.DPIN96_OMNI.PG_SF_END_PG_SF_END_OFFSET

        return ['%10s' % (ltoa(FIELD_PG_SF_END)[-1:])]

################################################################################
#
class PG_SF_IN_BACK_REG:

    @staticmethod
    def description():
        return ['%18s' % ('PG_SF_IN_BACK_REG',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_SF_IN_BACK_REG):

        FIELD_PG_SF_IN_BACK_REG = (PG_SF_IN_BACK_REG & DMD.DPIN96_OMNI.PG_SF_IN_BACK_REG_PG_SF_IN_BACK_REG) >> DMD.DPIN96_OMNI.PG_SF_IN_BACK_REG_PG_SF_IN_BACK_REG_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_SF_IN_BACK_REG)[-1:])]

################################################################################
#
class PG_SF_IN_DEL:

    @staticmethod
    def description():
        return ['%13s' % ('PG_SF_IN_DEL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_SF_IN_DEL):

        FIELD_PG_SF_IN_DEL = (PG_SF_IN_DEL & DMD.DPIN96_OMNI.PG_SF_IN_DEL_PG_SF_IN_DEL) >> DMD.DPIN96_OMNI.PG_SF_IN_DEL_PG_SF_IN_DEL_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_SF_IN_DEL)[-2:])]

################################################################################
#
class PG_SF_OUT_REG:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SF_OUT_REG',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SF_OUT_REG):

        FIELD_PG_SF_OUT_REG = (PG_SF_OUT_REG & DMD.DPIN96_OMNI.PG_SF_OUT_REG_PG_SF_OUT_REG) >> DMD.DPIN96_OMNI.PG_SF_OUT_REG_PG_SF_OUT_REG_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SF_OUT_REG)[-1:])]

################################################################################
#
class PG_SF_STRT:

    @staticmethod
    def description():
        return ['%11s' % ('PG_SF_STRT',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_SF_STRT):

        FIELD_PG_SF_STRT = (PG_SF_STRT & DMD.DPIN96_OMNI.PG_SF_STRT_PG_SF_STRT) >> DMD.DPIN96_OMNI.PG_SF_STRT_PG_SF_STRT_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_SF_STRT)[-1:])]

################################################################################
#
class PG_SHTC_DG_FF:

    @staticmethod
    def description():
        return ['%14s' % ('PG_SHTC_DG_FF',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_SHTC_DG_FF):

        FIELD_PG_SHTC_DG_FF = (PG_SHTC_DG_FF & DMD.DPIN96_OMNI.PG_SHTC_DG_FF_PG_SHTC_DG_FF) >> DMD.DPIN96_OMNI.PG_SHTC_DG_FF_PG_SHTC_DG_FF_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_SHTC_DG_FF)[-8:])]

################################################################################
#
class PG_SHTC_DG_FF_MSB:

    @staticmethod
    def description():
        return ['%18s' % ('PG_SHTC_DG_FF_MSB',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(PG_SHTC_DG_FF_MSB):

        FIELD_PG_SHTC_DG_FF_MSB = (PG_SHTC_DG_FF_MSB & DMD.DPIN96_OMNI.PG_SHTC_DG_FF_MSB_PG_SHTC_DG_FF_MSB) >> DMD.DPIN96_OMNI.PG_SHTC_DG_FF_MSB_PG_SHTC_DG_FF_MSB_OFFSET

        return ['%18s' % (ltoa(FIELD_PG_SHTC_DG_FF_MSB)[-4:])]

################################################################################
#
class PG_STAT:

    @staticmethod
    def description():
        return ['%8s' % ('PG_BUSY',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PG_STAT):

        FIELD_PG_BUSY = (PG_STAT & DMD.DPIN96_OMNI.PG_STAT_PG_BUSY) >> DMD.DPIN96_OMNI.PG_STAT_PG_BUSY_OFFSET

        return ['%8s' % (ltoa(FIELD_PG_BUSY)[-1:])]

################################################################################
#
class PG_STOP_COND:

    @staticmethod
    def description():
        return ['%13s%12s%15s%12s%13s%12s%11s' % ('PG_STOP_URAM', 'PG_STOP_BRA', 'PG_STOP_NO_BRA', 'PG_STOP_CYC', 'PG_STOP_FAIL', 'PG_STOP_MAT', 'PG_STOP_MD'),'%13s%12s%15s%12s%13s%12s%11s' % ('------------', '-----------', '--------------', '-----------', '------------', '-----------', '----------')]

    @staticmethod
    def decode(PG_STOP_COND):

        FIELD_PG_STOP_URAM = (PG_STOP_COND & DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_URAM) >> DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_URAM_OFFSET
        FIELD_PG_STOP_BRA = (PG_STOP_COND & DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_BRA) >> DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_BRA_OFFSET
        FIELD_PG_STOP_NO_BRA = (PG_STOP_COND & DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_NO_BRA) >> DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_NO_BRA_OFFSET
        FIELD_PG_STOP_CYC = (PG_STOP_COND & DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_CYC) >> DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_CYC_OFFSET
        FIELD_PG_STOP_FAIL = (PG_STOP_COND & DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_FAIL) >> DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_FAIL_OFFSET
        FIELD_PG_STOP_MAT = (PG_STOP_COND & DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_MAT) >> DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_MAT_OFFSET
        FIELD_PG_STOP_MD = (PG_STOP_COND & DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_MD) >> DMD.DPIN96_OMNI.PG_STOP_COND_PG_STOP_MD_OFFSET

        return ['%13s%12s%15s%12s%13s%12s%11s' % (ltoa(FIELD_PG_STOP_URAM)[-1:],ltoa(FIELD_PG_STOP_BRA)[-1:],ltoa(FIELD_PG_STOP_NO_BRA)[-1:],ltoa(FIELD_PG_STOP_CYC)[-1:],ltoa(FIELD_PG_STOP_FAIL)[-1:],ltoa(FIELD_PG_STOP_MAT)[-1:],ltoa(FIELD_PG_STOP_MD)[-1:])]

################################################################################
#
class PG_STOP_SF:

    @staticmethod
    def description():
        return ['%11s' % ('PG_STOP_SF',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_STOP_SF):

        FIELD_PG_STOP_SF = (PG_STOP_SF & DMD.DPIN96_OMNI.PG_STOP_SF_PG_STOP_SF) >> DMD.DPIN96_OMNI.PG_STOP_SF_PG_STOP_SF_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_STOP_SF)[-1:])]

################################################################################
#
class PG_TOT_SF_SEL:

    @staticmethod
    def description():
        return ['%14s' % ('PG_TOT_SF_SEL',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_TOT_SF_SEL):

        FIELD_PG_TOT_SF_SEL = (PG_TOT_SF_SEL & DMD.DPIN96_OMNI.PG_TOT_SF_SEL_PG_TOT_SF_SEL) >> DMD.DPIN96_OMNI.PG_TOT_SF_SEL_PG_TOT_SF_SEL_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_TOT_SF_SEL)[-1:])]

################################################################################
#
class PG_TP_MIX_M:

    @staticmethod
    def description():
        return ['%13s%13s' % ('PG_TP_MIX_MA', 'PG_TP_MIX_MB'),'%13s%13s' % ('------------', '------------')]

    @staticmethod
    def decode(PG_TP_MIX_M):

        FIELD_PG_TP_MIX_MA = (PG_TP_MIX_M & DMD.DPIN96_OMNI.PG_TP_MIX_M_PG_TP_MIX_MA) >> DMD.DPIN96_OMNI.PG_TP_MIX_M_PG_TP_MIX_MA_OFFSET
        FIELD_PG_TP_MIX_MB = (PG_TP_MIX_M & DMD.DPIN96_OMNI.PG_TP_MIX_M_PG_TP_MIX_MB) >> DMD.DPIN96_OMNI.PG_TP_MIX_M_PG_TP_MIX_MB_OFFSET

        return ['%13s%13s' % (ltoa(FIELD_PG_TP_MIX_MA)[-2:],ltoa(FIELD_PG_TP_MIX_MB)[-2:])]

################################################################################
#
class PG_TP_MIX_N:

    @staticmethod
    def description():
        return ['%13s%13s' % ('PG_TP_MIX_NA', 'PG_TP_MIX_NB'),'%13s%13s' % ('------------', '------------')]

    @staticmethod
    def decode(PG_TP_MIX_N):

        FIELD_PG_TP_MIX_NA = (PG_TP_MIX_N & DMD.DPIN96_OMNI.PG_TP_MIX_N_PG_TP_MIX_NA) >> DMD.DPIN96_OMNI.PG_TP_MIX_N_PG_TP_MIX_NA_OFFSET
        FIELD_PG_TP_MIX_NB = (PG_TP_MIX_N & DMD.DPIN96_OMNI.PG_TP_MIX_N_PG_TP_MIX_NB) >> DMD.DPIN96_OMNI.PG_TP_MIX_N_PG_TP_MIX_NB_OFFSET

        return ['%13s%13s' % (ltoa(FIELD_PG_TP_MIX_NA)[-2:],ltoa(FIELD_PG_TP_MIX_NB)[-2:])]

################################################################################
#
class PG_TP_MX_M:

    @staticmethod
    def description():
        return ['%11s' % ('PG_TP_MX_M',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_TP_MX_M):

        FIELD_PG_TP_MX_M = (PG_TP_MX_M & DMD.DPIN96_OMNI.PG_TP_MX_M_PG_TP_MX_M) >> DMD.DPIN96_OMNI.PG_TP_MX_M_PG_TP_MX_M_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_TP_MX_M)[-2:])]

################################################################################
#
class PG_TP_MX_N:

    @staticmethod
    def description():
        return ['%11s' % ('PG_TP_MX_N',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_TP_MX_N):

        FIELD_PG_TP_MX_N = (PG_TP_MX_N & DMD.DPIN96_OMNI.PG_TP_MX_N_PG_TP_MX_N) >> DMD.DPIN96_OMNI.PG_TP_MX_N_PG_TP_MX_N_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_TP_MX_N)[-2:])]

################################################################################
#
class PG_TP_RAM0_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_TP_RAM0_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_TP_RAM0_M):

        FIELD_PG_TP_RAM0_M = (PG_TP_RAM0_M & DMD.DPIN96_OMNI.PG_TP_RAM0_M_PG_TP_RAM0_M) >> DMD.DPIN96_OMNI.PG_TP_RAM0_M_PG_TP_RAM0_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_TP_RAM0_M)[-5:])]

################################################################################
#
class PG_TP_RAM0_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_TP_RAM0_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_TP_RAM0_N):

        FIELD_PG_TP_RAM0_N = (PG_TP_RAM0_N & DMD.DPIN96_OMNI.PG_TP_RAM0_N_PG_TP_RAM0_N) >> DMD.DPIN96_OMNI.PG_TP_RAM0_N_PG_TP_RAM0_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_TP_RAM0_N)[-5:])]

################################################################################
#
class PG_TP_RAM1_M:

    @staticmethod
    def description():
        return ['%13s' % ('PG_TP_RAM1_M',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_TP_RAM1_M):

        FIELD_PG_TP_RAM1_M = (PG_TP_RAM1_M & DMD.DPIN96_OMNI.PG_TP_RAM1_M_PG_TP_RAM1_M) >> DMD.DPIN96_OMNI.PG_TP_RAM1_M_PG_TP_RAM1_M_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_TP_RAM1_M)[-5:])]

################################################################################
#
class PG_TP_RAM1_N:

    @staticmethod
    def description():
        return ['%13s' % ('PG_TP_RAM1_N',),'%13s' % ('------------',)]

    @staticmethod
    def decode(PG_TP_RAM1_N):

        FIELD_PG_TP_RAM1_N = (PG_TP_RAM1_N & DMD.DPIN96_OMNI.PG_TP_RAM1_N_PG_TP_RAM1_N) >> DMD.DPIN96_OMNI.PG_TP_RAM1_N_PG_TP_RAM1_N_OFFSET

        return ['%13s' % (ltoa(FIELD_PG_TP_RAM1_N)[-5:])]

################################################################################
#
class PG_TP_SW_M:

    @staticmethod
    def description():
        return ['%11s' % ('PG_TP_SW_M',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_TP_SW_M):

        FIELD_PG_TP_SW_M = (PG_TP_SW_M & DMD.DPIN96_OMNI.PG_TP_SW_M_PG_TP_SW_M) >> DMD.DPIN96_OMNI.PG_TP_SW_M_PG_TP_SW_M_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_TP_SW_M)[-1:])]

################################################################################
#
class PG_TP_SW_N:

    @staticmethod
    def description():
        return ['%11s' % ('PG_TP_SW_N',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_TP_SW_N):

        FIELD_PG_TP_SW_N = (PG_TP_SW_N & DMD.DPIN96_OMNI.PG_TP_SW_N_PG_TP_SW_N) >> DMD.DPIN96_OMNI.PG_TP_SW_N_PG_TP_SW_N_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_TP_SW_N)[-1:])]

################################################################################
#
class PG_TP_SW_O:

    @staticmethod
    def description():
        return ['%11s' % ('PG_TP_SW_O',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_TP_SW_O):

        FIELD_PG_TP_SW_O = (PG_TP_SW_O & DMD.DPIN96_OMNI.PG_TP_SW_O_PG_TP_SW_O) >> DMD.DPIN96_OMNI.PG_TP_SW_O_PG_TP_SW_O_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_TP_SW_O)[-1:])]

################################################################################
#
class PG_TP_SW_P:

    @staticmethod
    def description():
        return ['%11s' % ('PG_TP_SW_P',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_TP_SW_P):

        FIELD_PG_TP_SW_P = (PG_TP_SW_P & DMD.DPIN96_OMNI.PG_TP_SW_P_PG_TP_SW_P) >> DMD.DPIN96_OMNI.PG_TP_SW_P_PG_TP_SW_P_OFFSET

        return ['%11s' % (ltoa(FIELD_PG_TP_SW_P)[-1:])]

################################################################################
#
class PG_TRIG_ADD_M_CMP0:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_ADD_M_CMP0',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_ADD_M_CMP0):

        FIELD_PG_TRIG_ADD_M_CMP0 = (PG_TRIG_ADD_M_CMP0 & DMD.DPIN96_OMNI.PG_TRIG_ADD_M_CMP0_PG_TRIG_ADD_M_CMP0) >> DMD.DPIN96_OMNI.PG_TRIG_ADD_M_CMP0_PG_TRIG_ADD_M_CMP0_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_ADD_M_CMP0)[-8:])]

################################################################################
#
class PG_TRIG_ADD_M_CMP1:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_ADD_M_CMP1',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_ADD_M_CMP1):

        FIELD_PG_TRIG_ADD_M_CMP1 = (PG_TRIG_ADD_M_CMP1 & DMD.DPIN96_OMNI.PG_TRIG_ADD_M_CMP1_PG_TRIG_ADD_M_CMP1) >> DMD.DPIN96_OMNI.PG_TRIG_ADD_M_CMP1_PG_TRIG_ADD_M_CMP1_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_ADD_M_CMP1)[-2:])]

################################################################################
#
class PG_TRIG_ADD_M_EN:

    @staticmethod
    def description():
        return ['%17s' % ('PG_TRIG_ADD_M_EN',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_TRIG_ADD_M_EN):

        FIELD_PG_TRIG_ADD_M_EN = (PG_TRIG_ADD_M_EN & DMD.DPIN96_OMNI.PG_TRIG_ADD_M_EN_PG_TRIG_ADD_M_EN) >> DMD.DPIN96_OMNI.PG_TRIG_ADD_M_EN_PG_TRIG_ADD_M_EN_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_TRIG_ADD_M_EN)[-1:])]

################################################################################
#
class PG_TRIG_ADD_N_CMP0:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_ADD_N_CMP0',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_ADD_N_CMP0):

        FIELD_PG_TRIG_ADD_N_CMP0 = (PG_TRIG_ADD_N_CMP0 & DMD.DPIN96_OMNI.PG_TRIG_ADD_N_CMP0_PG_TRIG_ADD_N_CMP0) >> DMD.DPIN96_OMNI.PG_TRIG_ADD_N_CMP0_PG_TRIG_ADD_N_CMP0_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_ADD_N_CMP0)[-8:])]

################################################################################
#
class PG_TRIG_ADD_N_CMP1:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_ADD_N_CMP1',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_ADD_N_CMP1):

        FIELD_PG_TRIG_ADD_N_CMP1 = (PG_TRIG_ADD_N_CMP1 & DMD.DPIN96_OMNI.PG_TRIG_ADD_N_CMP1_PG_TRIG_ADD_N_CMP1) >> DMD.DPIN96_OMNI.PG_TRIG_ADD_N_CMP1_PG_TRIG_ADD_N_CMP1_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_ADD_N_CMP1)[-2:])]

################################################################################
#
class PG_TRIG_ADD_N_EN:

    @staticmethod
    def description():
        return ['%17s' % ('PG_TRIG_ADD_N_EN',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_TRIG_ADD_N_EN):

        FIELD_PG_TRIG_ADD_N_EN = (PG_TRIG_ADD_N_EN & DMD.DPIN96_OMNI.PG_TRIG_ADD_N_EN_PG_TRIG_ADD_N_EN) >> DMD.DPIN96_OMNI.PG_TRIG_ADD_N_EN_PG_TRIG_ADD_N_EN_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_TRIG_ADD_N_EN)[-1:])]

################################################################################
#
class PG_TRIG_CYC_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_CYC_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_CYC_CMP):

        FIELD_PG_TRIG_CYC_CMP = (PG_TRIG_CYC_CMP & DMD.DPIN96_OMNI.PG_TRIG_CYC_CMP_PG_TRIG_CYC_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_CYC_CMP_PG_TRIG_CYC_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_CYC_CMP)[-8:])]

################################################################################
#
class PG_TRIG_CYC_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_CYC_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_CYC_EN):

        FIELD_PG_TRIG_CYC_EN = (PG_TRIG_CYC_EN & DMD.DPIN96_OMNI.PG_TRIG_CYC_EN_PG_TRIG_CYC_EN) >> DMD.DPIN96_OMNI.PG_TRIG_CYC_EN_PG_TRIG_CYC_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_CYC_EN)[-1:])]

################################################################################
#
class PG_TRIG_DAT_M_CMP0:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_DAT_M_CMP0',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_DAT_M_CMP0):

        FIELD_PG_TRIG_DAT_M_CMP0 = (PG_TRIG_DAT_M_CMP0 & DMD.DPIN96_OMNI.PG_TRIG_DAT_M_CMP0_PG_TRIG_DAT_M_CMP0) >> DMD.DPIN96_OMNI.PG_TRIG_DAT_M_CMP0_PG_TRIG_DAT_M_CMP0_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_DAT_M_CMP0)[-8:])]

################################################################################
#
class PG_TRIG_DAT_M_CMP1:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_DAT_M_CMP1',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_DAT_M_CMP1):

        FIELD_PG_TRIG_DAT_M_CMP1 = (PG_TRIG_DAT_M_CMP1 & DMD.DPIN96_OMNI.PG_TRIG_DAT_M_CMP1_PG_TRIG_DAT_M_CMP1) >> DMD.DPIN96_OMNI.PG_TRIG_DAT_M_CMP1_PG_TRIG_DAT_M_CMP1_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_DAT_M_CMP1)[-1:])]

################################################################################
#
class PG_TRIG_DAT_M_EN:

    @staticmethod
    def description():
        return ['%17s' % ('PG_TRIG_DAT_M_EN',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_TRIG_DAT_M_EN):

        FIELD_PG_TRIG_DAT_M_EN = (PG_TRIG_DAT_M_EN & DMD.DPIN96_OMNI.PG_TRIG_DAT_M_EN_PG_TRIG_DAT_M_EN) >> DMD.DPIN96_OMNI.PG_TRIG_DAT_M_EN_PG_TRIG_DAT_M_EN_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_TRIG_DAT_M_EN)[-1:])]

################################################################################
#
class PG_TRIG_DAT_N_CMP0:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_DAT_N_CMP0',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_DAT_N_CMP0):

        FIELD_PG_TRIG_DAT_N_CMP0 = (PG_TRIG_DAT_N_CMP0 & DMD.DPIN96_OMNI.PG_TRIG_DAT_N_CMP0_PG_TRIG_DAT_N_CMP0) >> DMD.DPIN96_OMNI.PG_TRIG_DAT_N_CMP0_PG_TRIG_DAT_N_CMP0_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_DAT_N_CMP0)[-8:])]

################################################################################
#
class PG_TRIG_DAT_N_CMP1:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_DAT_N_CMP1',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_DAT_N_CMP1):

        FIELD_PG_TRIG_DAT_N_CMP1 = (PG_TRIG_DAT_N_CMP1 & DMD.DPIN96_OMNI.PG_TRIG_DAT_N_CMP1_PG_TRIG_DAT_N_CMP1) >> DMD.DPIN96_OMNI.PG_TRIG_DAT_N_CMP1_PG_TRIG_DAT_N_CMP1_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_DAT_N_CMP1)[-1:])]

################################################################################
#
class PG_TRIG_DAT_N_EN:

    @staticmethod
    def description():
        return ['%17s' % ('PG_TRIG_DAT_N_EN',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_TRIG_DAT_N_EN):

        FIELD_PG_TRIG_DAT_N_EN = (PG_TRIG_DAT_N_EN & DMD.DPIN96_OMNI.PG_TRIG_DAT_N_EN_PG_TRIG_DAT_N_EN) >> DMD.DPIN96_OMNI.PG_TRIG_DAT_N_EN_PG_TRIG_DAT_N_EN_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_TRIG_DAT_N_EN)[-1:])]

################################################################################
#
class PG_TRIG_LC0_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_LC0_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_LC0_CMP):

        FIELD_PG_TRIG_LC0_CMP = (PG_TRIG_LC0_CMP & DMD.DPIN96_OMNI.PG_TRIG_LC0_CMP_PG_TRIG_LC0_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_LC0_CMP_PG_TRIG_LC0_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_LC0_CMP)[-8:])]

################################################################################
#
class PG_TRIG_LC0_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_LC0_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_LC0_EN):

        FIELD_PG_TRIG_LC0_EN = (PG_TRIG_LC0_EN & DMD.DPIN96_OMNI.PG_TRIG_LC0_EN_PG_TRIG_LC0_EN) >> DMD.DPIN96_OMNI.PG_TRIG_LC0_EN_PG_TRIG_LC0_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_LC0_EN)[-1:])]

################################################################################
#
class PG_TRIG_LC1_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_LC1_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_LC1_CMP):

        FIELD_PG_TRIG_LC1_CMP = (PG_TRIG_LC1_CMP & DMD.DPIN96_OMNI.PG_TRIG_LC1_CMP_PG_TRIG_LC1_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_LC1_CMP_PG_TRIG_LC1_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_LC1_CMP)[-8:])]

################################################################################
#
class PG_TRIG_LC1_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_LC1_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_LC1_EN):

        FIELD_PG_TRIG_LC1_EN = (PG_TRIG_LC1_EN & DMD.DPIN96_OMNI.PG_TRIG_LC1_EN_PG_TRIG_LC1_EN) >> DMD.DPIN96_OMNI.PG_TRIG_LC1_EN_PG_TRIG_LC1_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_LC1_EN)[-1:])]

################################################################################
#
class PG_TRIG_LC2_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_LC2_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_LC2_CMP):

        FIELD_PG_TRIG_LC2_CMP = (PG_TRIG_LC2_CMP & DMD.DPIN96_OMNI.PG_TRIG_LC2_CMP_PG_TRIG_LC2_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_LC2_CMP_PG_TRIG_LC2_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_LC2_CMP)[-8:])]

################################################################################
#
class PG_TRIG_LC2_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_LC2_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_LC2_EN):

        FIELD_PG_TRIG_LC2_EN = (PG_TRIG_LC2_EN & DMD.DPIN96_OMNI.PG_TRIG_LC2_EN_PG_TRIG_LC2_EN) >> DMD.DPIN96_OMNI.PG_TRIG_LC2_EN_PG_TRIG_LC2_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_LC2_EN)[-1:])]

################################################################################
#
class PG_TRIG_LC3_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_LC3_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_LC3_CMP):

        FIELD_PG_TRIG_LC3_CMP = (PG_TRIG_LC3_CMP & DMD.DPIN96_OMNI.PG_TRIG_LC3_CMP_PG_TRIG_LC3_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_LC3_CMP_PG_TRIG_LC3_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_LC3_CMP)[-8:])]

################################################################################
#
class PG_TRIG_LC3_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_LC3_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_LC3_EN):

        FIELD_PG_TRIG_LC3_EN = (PG_TRIG_LC3_EN & DMD.DPIN96_OMNI.PG_TRIG_LC3_EN_PG_TRIG_LC3_EN) >> DMD.DPIN96_OMNI.PG_TRIG_LC3_EN_PG_TRIG_LC3_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_LC3_EN)[-1:])]

################################################################################
#
class PG_TRIG_LVM_ADD_CMP:

    @staticmethod
    def description():
        return ['%20s' % ('PG_TRIG_LVM_ADD_CMP',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_TRIG_LVM_ADD_CMP):

        FIELD_PG_TRIG_LVM_ADD_CMP = (PG_TRIG_LVM_ADD_CMP & DMD.DPIN96_OMNI.PG_TRIG_LVM_ADD_CMP_PG_TRIG_LVM_ADD_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_LVM_ADD_CMP_PG_TRIG_LVM_ADD_CMP_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_TRIG_LVM_ADD_CMP)[-8:])]

################################################################################
#
class PG_TRIG_LVM_ADD_EN:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_LVM_ADD_EN',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_LVM_ADD_EN):

        FIELD_PG_TRIG_LVM_ADD_EN = (PG_TRIG_LVM_ADD_EN & DMD.DPIN96_OMNI.PG_TRIG_LVM_ADD_EN_PG_TRIG_LVM_ADD_EN) >> DMD.DPIN96_OMNI.PG_TRIG_LVM_ADD_EN_PG_TRIG_LVM_ADD_EN_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_LVM_ADD_EN)[-1:])]

################################################################################
#
class PG_TRIG_LVM_CYC_CMP:

    @staticmethod
    def description():
        return ['%20s' % ('PG_TRIG_LVM_CYC_CMP',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(PG_TRIG_LVM_CYC_CMP):

        FIELD_PG_TRIG_LVM_CYC_CMP = (PG_TRIG_LVM_CYC_CMP & DMD.DPIN96_OMNI.PG_TRIG_LVM_CYC_CMP_PG_TRIG_LVM_CYC_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_LVM_CYC_CMP_PG_TRIG_LVM_CYC_CMP_OFFSET

        return ['%20s' % (ltoa(FIELD_PG_TRIG_LVM_CYC_CMP)[-8:])]

################################################################################
#
class PG_TRIG_LVM_CYC_EN:

    @staticmethod
    def description():
        return ['%19s' % ('PG_TRIG_LVM_CYC_EN',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(PG_TRIG_LVM_CYC_EN):

        FIELD_PG_TRIG_LVM_CYC_EN = (PG_TRIG_LVM_CYC_EN & DMD.DPIN96_OMNI.PG_TRIG_LVM_CYC_EN_PG_TRIG_LVM_CYC_EN) >> DMD.DPIN96_OMNI.PG_TRIG_LVM_CYC_EN_PG_TRIG_LVM_CYC_EN_OFFSET

        return ['%19s' % (ltoa(FIELD_PG_TRIG_LVM_CYC_EN)[-1:])]

################################################################################
#
class PG_TRIG_MAT_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_MAT_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_MAT_CMP):

        FIELD_PG_TRIG_MAT_CMP = (PG_TRIG_MAT_CMP & DMD.DPIN96_OMNI.PG_TRIG_MAT_CMP_PG_TRIG_MAT_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_MAT_CMP_PG_TRIG_MAT_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_MAT_CMP)[-4:])]

################################################################################
#
class PG_TRIG_MAT_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_MAT_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_MAT_EN):

        FIELD_PG_TRIG_MAT_EN = (PG_TRIG_MAT_EN & DMD.DPIN96_OMNI.PG_TRIG_MAT_EN_PG_TRIG_MAT_EN) >> DMD.DPIN96_OMNI.PG_TRIG_MAT_EN_PG_TRIG_MAT_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_MAT_EN)[-1:])]

################################################################################
#
class PG_TRIG_MOD:

    @staticmethod
    def description():
        return ['%12s' % ('PG_TRIG_MOD',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_TRIG_MOD):

        FIELD_PG_TRIG_MOD = (PG_TRIG_MOD & DMD.DPIN96_OMNI.PG_TRIG_MOD_PG_TRIG_MOD) >> DMD.DPIN96_OMNI.PG_TRIG_MOD_PG_TRIG_MOD_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_TRIG_MOD)[-1:])]

################################################################################
#
class PG_TRIG_REF_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_REF_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_REF_CMP):

        FIELD_PG_TRIG_REF_CMP = (PG_TRIG_REF_CMP & DMD.DPIN96_OMNI.PG_TRIG_REF_CMP_PG_TRIG_REF_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_REF_CMP_PG_TRIG_REF_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_REF_CMP)[-8:])]

################################################################################
#
class PG_TRIG_REF_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_REF_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_REF_EN):

        FIELD_PG_TRIG_REF_EN = (PG_TRIG_REF_EN & DMD.DPIN96_OMNI.PG_TRIG_REF_EN_PG_TRIG_REF_EN) >> DMD.DPIN96_OMNI.PG_TRIG_REF_EN_PG_TRIG_REF_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_REF_EN)[-1:])]

################################################################################
#
class PG_TRIG_RPT_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_RPT_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_RPT_CMP):

        FIELD_PG_TRIG_RPT_CMP = (PG_TRIG_RPT_CMP & DMD.DPIN96_OMNI.PG_TRIG_RPT_CMP_PG_TRIG_RPT_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_RPT_CMP_PG_TRIG_RPT_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_RPT_CMP)[-8:])]

################################################################################
#
class PG_TRIG_RPT_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_RPT_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_RPT_EN):

        FIELD_PG_TRIG_RPT_EN = (PG_TRIG_RPT_EN & DMD.DPIN96_OMNI.PG_TRIG_RPT_EN_PG_TRIG_RPT_EN) >> DMD.DPIN96_OMNI.PG_TRIG_RPT_EN_PG_TRIG_RPT_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_RPT_EN)[-1:])]

################################################################################
#
class PG_TRIG_SF_EN:

    @staticmethod
    def description():
        return ['%14s' % ('PG_TRIG_SF_EN',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(PG_TRIG_SF_EN):

        FIELD_PG_TRIG_SF_EN = (PG_TRIG_SF_EN & DMD.DPIN96_OMNI.PG_TRIG_SF_EN_PG_TRIG_SF_EN) >> DMD.DPIN96_OMNI.PG_TRIG_SF_EN_PG_TRIG_SF_EN_OFFSET

        return ['%14s' % (ltoa(FIELD_PG_TRIG_SF_EN)[-1:])]

################################################################################
#
class PG_TRIG_STK_CMP:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_STK_CMP',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_STK_CMP):

        FIELD_PG_TRIG_STK_CMP = (PG_TRIG_STK_CMP & DMD.DPIN96_OMNI.PG_TRIG_STK_CMP_PG_TRIG_STK_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_STK_CMP_PG_TRIG_STK_CMP_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_STK_CMP)[-1:])]

################################################################################
#
class PG_TRIG_STK_EN:

    @staticmethod
    def description():
        return ['%15s' % ('PG_TRIG_STK_EN',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(PG_TRIG_STK_EN):

        FIELD_PG_TRIG_STK_EN = (PG_TRIG_STK_EN & DMD.DPIN96_OMNI.PG_TRIG_STK_EN_PG_TRIG_STK_EN) >> DMD.DPIN96_OMNI.PG_TRIG_STK_EN_PG_TRIG_STK_EN_OFFSET

        return ['%15s' % (ltoa(FIELD_PG_TRIG_STK_EN)[-1:])]

################################################################################
#
class PG_TRIG_URAM_CMP:

    @staticmethod
    def description():
        return ['%17s' % ('PG_TRIG_URAM_CMP',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(PG_TRIG_URAM_CMP):

        FIELD_PG_TRIG_URAM_CMP = (PG_TRIG_URAM_CMP & DMD.DPIN96_OMNI.PG_TRIG_URAM_CMP_PG_TRIG_URAM_CMP) >> DMD.DPIN96_OMNI.PG_TRIG_URAM_CMP_PG_TRIG_URAM_CMP_OFFSET

        return ['%17s' % (ltoa(FIELD_PG_TRIG_URAM_CMP)[-3:])]

################################################################################
#
class PG_TRIG_URAM_EN:

    @staticmethod
    def description():
        return ['%16s' % ('PG_TRIG_URAM_EN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(PG_TRIG_URAM_EN):

        FIELD_PG_TRIG_URAM_EN = (PG_TRIG_URAM_EN & DMD.DPIN96_OMNI.PG_TRIG_URAM_EN_PG_TRIG_URAM_EN) >> DMD.DPIN96_OMNI.PG_TRIG_URAM_EN_PG_TRIG_URAM_EN_OFFSET

        return ['%16s' % (ltoa(FIELD_PG_TRIG_URAM_EN)[-1:])]

################################################################################
#
class PG_URAM1:

    @staticmethod
    def description():
        return ['%12s%13s%12s%12s%13s%12s%12s%13s%12s%10s%12s%13s%12s' % ('UR_CGAX_INV', 'UR_CGAX_MAIN', 'UR_CGAX_ALT', 'UR_CGAY_INV', 'UR_CGAY_MAIN', 'UR_CGAY_ALT', 'UR_CGAZ_INV', 'UR_CGAZ_MAIN', 'UR_CGAZ_ALT', 'UR_CGA_LK', 'UR_CGBX_INV', 'UR_CGBX_MAIN', 'UR_CGBX_ALT'),'%12s%13s%12s%12s%13s%12s%12s%13s%12s%10s%12s%13s%12s' % ('-----------', '------------', '-----------', '-----------', '------------', '-----------', '-----------', '------------', '-----------', '---------', '-----------', '------------', '-----------')]

    @staticmethod
    def decode(PG_URAM1):

        FIELD_UR_CGAX_INV = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAX_INV) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAX_INV_OFFSET
        FIELD_UR_CGAX_MAIN = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAX_MAIN) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAX_MAIN_OFFSET
        FIELD_UR_CGAX_ALT = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAX_ALT) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAX_ALT_OFFSET
        FIELD_UR_CGAY_INV = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAY_INV) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAY_INV_OFFSET
        FIELD_UR_CGAY_MAIN = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAY_MAIN) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAY_MAIN_OFFSET
        FIELD_UR_CGAY_ALT = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAY_ALT) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAY_ALT_OFFSET
        FIELD_UR_CGAZ_INV = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAZ_INV) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAZ_INV_OFFSET
        FIELD_UR_CGAZ_MAIN = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAZ_MAIN) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAZ_MAIN_OFFSET
        FIELD_UR_CGAZ_ALT = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGAZ_ALT) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGAZ_ALT_OFFSET
        FIELD_UR_CGA_LK = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGA_LK) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGA_LK_OFFSET
        FIELD_UR_CGBX_INV = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGBX_INV) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGBX_INV_OFFSET
        FIELD_UR_CGBX_MAIN = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGBX_MAIN) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGBX_MAIN_OFFSET
        FIELD_UR_CGBX_ALT = (PG_URAM1 & DMD.DPIN96_OMNI.PG_URAM1_UR_CGBX_ALT) >> DMD.DPIN96_OMNI.PG_URAM1_UR_CGBX_ALT_OFFSET

        return ['%12s%13s%12s%12s%13s%12s%12s%13s%12s%10s%12s%13s%12s' % (ltoa(FIELD_UR_CGAX_INV)[-1:],ltoa(FIELD_UR_CGAX_MAIN)[-1:],ltoa(FIELD_UR_CGAX_ALT)[-1:],ltoa(FIELD_UR_CGAY_INV)[-1:],ltoa(FIELD_UR_CGAY_MAIN)[-1:],ltoa(FIELD_UR_CGAY_ALT)[-1:],ltoa(FIELD_UR_CGAZ_INV)[-1:],ltoa(FIELD_UR_CGAZ_MAIN)[-1:],ltoa(FIELD_UR_CGAZ_ALT)[-1:],ltoa(FIELD_UR_CGA_LK)[-1:],ltoa(FIELD_UR_CGBX_INV)[-1:],ltoa(FIELD_UR_CGBX_MAIN)[-1:],ltoa(FIELD_UR_CGBX_ALT)[-1:])]

################################################################################
#
class PG_URAM10:

    @staticmethod
    def description():
        return ['%10s' % ('PG_URAM10',),'%10s' % ('---------',)]

    @staticmethod
    def decode(PG_URAM10):

        FIELD_PG_URAM10 = (PG_URAM10 & DMD.DPIN96_OMNI.PG_URAM10_PG_URAM10) >> DMD.DPIN96_OMNI.PG_URAM10_PG_URAM10_OFFSET

        return ['%10s' % (ltoa(FIELD_PG_URAM10)[-8:])]

################################################################################
#
class PG_URAM11:

    @staticmethod
    def description():
        return ['%8s%9s%9s%9s%9s%14s%10s%10s%15s%14s%17s%11s%14s%11s%15s%10s%10s' % ('UR_DS_N', 'UR_ADD_M', 'UR_ADD_N', 'UR_DAT_M', 'UR_DAT_N', 'UR_CG_INV_EOC', 'UR_BRA_PF', 'UR_BRA_SF', 'UR_STOP_NO_BRA', 'UR_BRA_ANC_BZ', 'UR_BRA_NO_ANC_BZ', 'UR_BRA_LVM', 'UR_BRA_NO_LVM', 'UR_BRA_INV', 'UR_LVM_CNTR_EN', 'UR_DBM_EN', 'UR_ECR_EN'),'%8s%9s%9s%9s%9s%14s%10s%10s%15s%14s%17s%11s%14s%11s%15s%10s%10s' % ('-------', '--------', '--------', '--------', '--------', '-------------', '---------', '---------', '--------------', '-------------', '----------------', '----------', '-------------', '----------', '--------------', '---------', '---------')]

    @staticmethod
    def decode(PG_URAM11):

        FIELD_UR_DS_N = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_DS_N) >> DMD.DPIN96_OMNI.PG_URAM11_UR_DS_N_OFFSET
        FIELD_UR_ADD_M = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_ADD_M) >> DMD.DPIN96_OMNI.PG_URAM11_UR_ADD_M_OFFSET
        FIELD_UR_ADD_N = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_ADD_N) >> DMD.DPIN96_OMNI.PG_URAM11_UR_ADD_N_OFFSET
        FIELD_UR_DAT_M = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_DAT_M) >> DMD.DPIN96_OMNI.PG_URAM11_UR_DAT_M_OFFSET
        FIELD_UR_DAT_N = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_DAT_N) >> DMD.DPIN96_OMNI.PG_URAM11_UR_DAT_N_OFFSET
        FIELD_UR_CG_INV_EOC = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_CG_INV_EOC) >> DMD.DPIN96_OMNI.PG_URAM11_UR_CG_INV_EOC_OFFSET
        FIELD_UR_BRA_PF = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_PF) >> DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_PF_OFFSET
        FIELD_UR_BRA_SF = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_SF) >> DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_SF_OFFSET
        FIELD_UR_STOP_NO_BRA = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_STOP_NO_BRA) >> DMD.DPIN96_OMNI.PG_URAM11_UR_STOP_NO_BRA_OFFSET
        FIELD_UR_BRA_ANC_BZ = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_ANC_BZ) >> DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_ANC_BZ_OFFSET
        FIELD_UR_BRA_NO_ANC_BZ = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_NO_ANC_BZ) >> DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_NO_ANC_BZ_OFFSET
        FIELD_UR_BRA_LVM = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_LVM) >> DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_LVM_OFFSET
        FIELD_UR_BRA_NO_LVM = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_NO_LVM) >> DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_NO_LVM_OFFSET
        FIELD_UR_BRA_INV = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_INV) >> DMD.DPIN96_OMNI.PG_URAM11_UR_BRA_INV_OFFSET
        FIELD_UR_LVM_CNTR_EN = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_LVM_CNTR_EN) >> DMD.DPIN96_OMNI.PG_URAM11_UR_LVM_CNTR_EN_OFFSET
        FIELD_UR_DBM_EN = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_DBM_EN) >> DMD.DPIN96_OMNI.PG_URAM11_UR_DBM_EN_OFFSET
        FIELD_UR_ECR_EN = (PG_URAM11 & DMD.DPIN96_OMNI.PG_URAM11_UR_ECR_EN) >> DMD.DPIN96_OMNI.PG_URAM11_UR_ECR_EN_OFFSET

        return ['%8s%9s%9s%9s%9s%14s%10s%10s%15s%14s%17s%11s%14s%11s%15s%10s%10s' % (ltoa(FIELD_UR_DS_N)[-2:],ltoa(FIELD_UR_ADD_M)[-1:],ltoa(FIELD_UR_ADD_N)[-1:],ltoa(FIELD_UR_DAT_M)[-1:],ltoa(FIELD_UR_DAT_N)[-1:],ltoa(FIELD_UR_CG_INV_EOC)[-1:],ltoa(FIELD_UR_BRA_PF)[-1:],ltoa(FIELD_UR_BRA_SF)[-1:],ltoa(FIELD_UR_STOP_NO_BRA)[-1:],ltoa(FIELD_UR_BRA_ANC_BZ)[-1:],ltoa(FIELD_UR_BRA_NO_ANC_BZ)[-1:],ltoa(FIELD_UR_BRA_LVM)[-1:],ltoa(FIELD_UR_BRA_NO_LVM)[-1:],ltoa(FIELD_UR_BRA_INV)[-1:],ltoa(FIELD_UR_LVM_CNTR_EN)[-1:],ltoa(FIELD_UR_DBM_EN)[-1:],ltoa(FIELD_UR_ECR_EN)[-1:])]

################################################################################
#
class PG_URAM12:

    @staticmethod
    def description():
        return ['%7s%10s%10s%14s%15s%18s%13s%14s%15s%18s%15s%18s' % ('UR_MAT', 'UR_BRA_CG', 'UR_LD_OPC', 'UR_EM_CFG_SEL', 'UR_BRA_DRAM_BZ', 'UR_BRA_NO_DRAM_BZ', 'UR_REF_LD_EN', 'UR_REF_CNT_EN', 'UR_BRA_EM0_ECR', 'UR_BRA_NO_EM0_ECR', 'UR_BRA_EM1_ECR', 'UR_BRA_NO_EM1_ECR'),'%7s%10s%10s%14s%15s%18s%13s%14s%15s%18s%15s%18s' % ('------', '---------', '---------', '-------------', '--------------', '-----------------', '------------', '-------------', '--------------', '-----------------', '--------------', '-----------------')]

    @staticmethod
    def decode(PG_URAM12):

        FIELD_UR_MAT = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_MAT) >> DMD.DPIN96_OMNI.PG_URAM12_UR_MAT_OFFSET
        FIELD_UR_BRA_CG = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_CG) >> DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_CG_OFFSET
        FIELD_UR_LD_OPC = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_LD_OPC) >> DMD.DPIN96_OMNI.PG_URAM12_UR_LD_OPC_OFFSET
        FIELD_UR_EM_CFG_SEL = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_EM_CFG_SEL) >> DMD.DPIN96_OMNI.PG_URAM12_UR_EM_CFG_SEL_OFFSET
        FIELD_UR_BRA_DRAM_BZ = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_DRAM_BZ) >> DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_DRAM_BZ_OFFSET
        FIELD_UR_BRA_NO_DRAM_BZ = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_NO_DRAM_BZ) >> DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_NO_DRAM_BZ_OFFSET
        FIELD_UR_REF_LD_EN = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_REF_LD_EN) >> DMD.DPIN96_OMNI.PG_URAM12_UR_REF_LD_EN_OFFSET
        FIELD_UR_REF_CNT_EN = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_REF_CNT_EN) >> DMD.DPIN96_OMNI.PG_URAM12_UR_REF_CNT_EN_OFFSET
        FIELD_UR_BRA_EM0_ECR = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_EM0_ECR) >> DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_EM0_ECR_OFFSET
        FIELD_UR_BRA_NO_EM0_ECR = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_NO_EM0_ECR) >> DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_NO_EM0_ECR_OFFSET
        FIELD_UR_BRA_EM1_ECR = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_EM1_ECR) >> DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_EM1_ECR_OFFSET
        FIELD_UR_BRA_NO_EM1_ECR = (PG_URAM12 & DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_NO_EM1_ECR) >> DMD.DPIN96_OMNI.PG_URAM12_UR_BRA_NO_EM1_ECR_OFFSET

        return ['%7s%10s%10s%14s%15s%18s%13s%14s%15s%18s%15s%18s' % (ltoa(FIELD_UR_MAT)[-4:],ltoa(FIELD_UR_BRA_CG)[-1:],ltoa(FIELD_UR_LD_OPC)[-2:],ltoa(FIELD_UR_EM_CFG_SEL)[-1:],ltoa(FIELD_UR_BRA_DRAM_BZ)[-1:],ltoa(FIELD_UR_BRA_NO_DRAM_BZ)[-1:],ltoa(FIELD_UR_REF_LD_EN)[-1:],ltoa(FIELD_UR_REF_CNT_EN)[-1:],ltoa(FIELD_UR_BRA_EM0_ECR)[-1:],ltoa(FIELD_UR_BRA_NO_EM0_ECR)[-1:],ltoa(FIELD_UR_BRA_EM1_ECR)[-1:],ltoa(FIELD_UR_BRA_NO_EM1_ECR)[-1:])]

################################################################################
#
class PG_URAM13:

    @staticmethod
    def description():
        return ['%11s%11s%11s%11s%11s%12s%15s%15s%12s%15s%11s%14s%14s%14s%13s%14s%6s' % ('UR_RST_LC0', 'UR_RST_LC1', 'UR_RST_LC2', 'UR_RST_LC3', 'UR_RST_MAT', 'UR_BRA_BLK0', 'UR_BRA_NO_BLK0', 'UR_EMU_MEM_SEL', 'UR_BRA_BLK1', 'UR_BRA_NO_BLK1', 'UR_BRA_MDF', 'UR_BRA_NO_MDF', 'UR_MD_MDF_SEL', 'UR_MD_SET_SEL', 'UR_MD_SET_EN', 'UR_CYC_CNT_EN', 'UR_FS'),'%11s%11s%11s%11s%11s%12s%15s%15s%12s%15s%11s%14s%14s%14s%13s%14s%6s' % ('----------', '----------', '----------', '----------', '----------', '-----------', '--------------', '--------------', '-----------', '--------------', '----------', '-------------', '-------------', '-------------', '------------', '-------------', '-----')]

    @staticmethod
    def decode(PG_URAM13):

        FIELD_UR_RST_LC0 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC0) >> DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC0_OFFSET
        FIELD_UR_RST_LC1 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC1) >> DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC1_OFFSET
        FIELD_UR_RST_LC2 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC2) >> DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC2_OFFSET
        FIELD_UR_RST_LC3 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC3) >> DMD.DPIN96_OMNI.PG_URAM13_UR_RST_LC3_OFFSET
        FIELD_UR_RST_MAT = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_RST_MAT) >> DMD.DPIN96_OMNI.PG_URAM13_UR_RST_MAT_OFFSET
        FIELD_UR_BRA_BLK0 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_BLK0) >> DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_BLK0_OFFSET
        FIELD_UR_BRA_NO_BLK0 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_NO_BLK0) >> DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_NO_BLK0_OFFSET
        FIELD_UR_EMU_MEM_SEL = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_EMU_MEM_SEL) >> DMD.DPIN96_OMNI.PG_URAM13_UR_EMU_MEM_SEL_OFFSET
        FIELD_UR_BRA_BLK1 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_BLK1) >> DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_BLK1_OFFSET
        FIELD_UR_BRA_NO_BLK1 = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_NO_BLK1) >> DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_NO_BLK1_OFFSET
        FIELD_UR_BRA_MDF = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_MDF) >> DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_MDF_OFFSET
        FIELD_UR_BRA_NO_MDF = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_NO_MDF) >> DMD.DPIN96_OMNI.PG_URAM13_UR_BRA_NO_MDF_OFFSET
        FIELD_UR_MD_MDF_SEL = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_MD_MDF_SEL) >> DMD.DPIN96_OMNI.PG_URAM13_UR_MD_MDF_SEL_OFFSET
        FIELD_UR_MD_SET_SEL = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_MD_SET_SEL) >> DMD.DPIN96_OMNI.PG_URAM13_UR_MD_SET_SEL_OFFSET
        FIELD_UR_MD_SET_EN = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_MD_SET_EN) >> DMD.DPIN96_OMNI.PG_URAM13_UR_MD_SET_EN_OFFSET
        FIELD_UR_CYC_CNT_EN = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_CYC_CNT_EN) >> DMD.DPIN96_OMNI.PG_URAM13_UR_CYC_CNT_EN_OFFSET
        FIELD_UR_FS = (PG_URAM13 & DMD.DPIN96_OMNI.PG_URAM13_UR_FS) >> DMD.DPIN96_OMNI.PG_URAM13_UR_FS_OFFSET

        return ['%11s%11s%11s%11s%11s%12s%15s%15s%12s%15s%11s%14s%14s%14s%13s%14s%6s' % (ltoa(FIELD_UR_RST_LC0)[-1:],ltoa(FIELD_UR_RST_LC1)[-1:],ltoa(FIELD_UR_RST_LC2)[-1:],ltoa(FIELD_UR_RST_LC3)[-1:],ltoa(FIELD_UR_RST_MAT)[-1:],ltoa(FIELD_UR_BRA_BLK0)[-1:],ltoa(FIELD_UR_BRA_NO_BLK0)[-1:],ltoa(FIELD_UR_EMU_MEM_SEL)[-1:],ltoa(FIELD_UR_BRA_BLK1)[-1:],ltoa(FIELD_UR_BRA_NO_BLK1)[-1:],ltoa(FIELD_UR_BRA_MDF)[-1:],ltoa(FIELD_UR_BRA_NO_MDF)[-1:],ltoa(FIELD_UR_MD_MDF_SEL)[-1:],ltoa(FIELD_UR_MD_SET_SEL)[-1:],ltoa(FIELD_UR_MD_SET_EN)[-1:],ltoa(FIELD_UR_CYC_CNT_EN)[-1:],ltoa(FIELD_UR_FS)[-2:])]

################################################################################
#
class PG_URAM2:

    @staticmethod
    def description():
        return ['%12s%13s%12s%12s%13s%12s%10s%12s%13s%12s%12s%13s%12s' % ('UR_CGBY_INV', 'UR_CGBY_MAIN', 'UR_CGBY_ALT', 'UR_CGBZ_INV', 'UR_CGBZ_MAIN', 'UR_CGBZ_ALT', 'UR_CGB_LK', 'UR_CGCX_INV', 'UR_CGCX_MAIN', 'UR_CGCX_ALT', 'UR_CGCY_INV', 'UR_CGCY_MAIN', 'UR_CGCY_ALT'),'%12s%13s%12s%12s%13s%12s%10s%12s%13s%12s%12s%13s%12s' % ('-----------', '------------', '-----------', '-----------', '------------', '-----------', '---------', '-----------', '------------', '-----------', '-----------', '------------', '-----------')]

    @staticmethod
    def decode(PG_URAM2):

        FIELD_UR_CGBY_INV = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGBY_INV) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGBY_INV_OFFSET
        FIELD_UR_CGBY_MAIN = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGBY_MAIN) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGBY_MAIN_OFFSET
        FIELD_UR_CGBY_ALT = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGBY_ALT) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGBY_ALT_OFFSET
        FIELD_UR_CGBZ_INV = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGBZ_INV) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGBZ_INV_OFFSET
        FIELD_UR_CGBZ_MAIN = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGBZ_MAIN) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGBZ_MAIN_OFFSET
        FIELD_UR_CGBZ_ALT = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGBZ_ALT) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGBZ_ALT_OFFSET
        FIELD_UR_CGB_LK = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGB_LK) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGB_LK_OFFSET
        FIELD_UR_CGCX_INV = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGCX_INV) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGCX_INV_OFFSET
        FIELD_UR_CGCX_MAIN = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGCX_MAIN) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGCX_MAIN_OFFSET
        FIELD_UR_CGCX_ALT = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGCX_ALT) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGCX_ALT_OFFSET
        FIELD_UR_CGCY_INV = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGCY_INV) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGCY_INV_OFFSET
        FIELD_UR_CGCY_MAIN = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGCY_MAIN) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGCY_MAIN_OFFSET
        FIELD_UR_CGCY_ALT = (PG_URAM2 & DMD.DPIN96_OMNI.PG_URAM2_UR_CGCY_ALT) >> DMD.DPIN96_OMNI.PG_URAM2_UR_CGCY_ALT_OFFSET

        return ['%12s%13s%12s%12s%13s%12s%10s%12s%13s%12s%12s%13s%12s' % (ltoa(FIELD_UR_CGBY_INV)[-1:],ltoa(FIELD_UR_CGBY_MAIN)[-1:],ltoa(FIELD_UR_CGBY_ALT)[-1:],ltoa(FIELD_UR_CGBZ_INV)[-1:],ltoa(FIELD_UR_CGBZ_MAIN)[-1:],ltoa(FIELD_UR_CGBZ_ALT)[-1:],ltoa(FIELD_UR_CGB_LK)[-1:],ltoa(FIELD_UR_CGCX_INV)[-1:],ltoa(FIELD_UR_CGCX_MAIN)[-1:],ltoa(FIELD_UR_CGCX_ALT)[-1:],ltoa(FIELD_UR_CGCY_INV)[-1:],ltoa(FIELD_UR_CGCY_MAIN)[-1:],ltoa(FIELD_UR_CGCY_ALT)[-1:])]

################################################################################
#
class PG_URAM3:

    @staticmethod
    def description():
        return ['%12s%13s%12s%10s%12s%13s%12s%12s%13s%12s%12s%13s%12s' % ('UR_CGCZ_INV', 'UR_CGCZ_MAIN', 'UR_CGCZ_ALT', 'UR_CGC_LK', 'UR_CGDX_INV', 'UR_CGDX_MAIN', 'UR_CGDX_ALT', 'UR_CGDY_INV', 'UR_CGDY_MAIN', 'UR_CGDY_ALT', 'UR_CGDZ_INV', 'UR_CGDZ_MAIN', 'UR_CGDZ_ALT'),'%12s%13s%12s%10s%12s%13s%12s%12s%13s%12s%12s%13s%12s' % ('-----------', '------------', '-----------', '---------', '-----------', '------------', '-----------', '-----------', '------------', '-----------', '-----------', '------------', '-----------')]

    @staticmethod
    def decode(PG_URAM3):

        FIELD_UR_CGCZ_INV = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGCZ_INV) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGCZ_INV_OFFSET
        FIELD_UR_CGCZ_MAIN = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGCZ_MAIN) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGCZ_MAIN_OFFSET
        FIELD_UR_CGCZ_ALT = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGCZ_ALT) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGCZ_ALT_OFFSET
        FIELD_UR_CGC_LK = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGC_LK) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGC_LK_OFFSET
        FIELD_UR_CGDX_INV = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDX_INV) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDX_INV_OFFSET
        FIELD_UR_CGDX_MAIN = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDX_MAIN) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDX_MAIN_OFFSET
        FIELD_UR_CGDX_ALT = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDX_ALT) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDX_ALT_OFFSET
        FIELD_UR_CGDY_INV = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDY_INV) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDY_INV_OFFSET
        FIELD_UR_CGDY_MAIN = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDY_MAIN) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDY_MAIN_OFFSET
        FIELD_UR_CGDY_ALT = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDY_ALT) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDY_ALT_OFFSET
        FIELD_UR_CGDZ_INV = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDZ_INV) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDZ_INV_OFFSET
        FIELD_UR_CGDZ_MAIN = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDZ_MAIN) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDZ_MAIN_OFFSET
        FIELD_UR_CGDZ_ALT = (PG_URAM3 & DMD.DPIN96_OMNI.PG_URAM3_UR_CGDZ_ALT) >> DMD.DPIN96_OMNI.PG_URAM3_UR_CGDZ_ALT_OFFSET

        return ['%12s%13s%12s%10s%12s%13s%12s%12s%13s%12s%12s%13s%12s' % (ltoa(FIELD_UR_CGCZ_INV)[-1:],ltoa(FIELD_UR_CGCZ_MAIN)[-1:],ltoa(FIELD_UR_CGCZ_ALT)[-1:],ltoa(FIELD_UR_CGC_LK)[-1:],ltoa(FIELD_UR_CGDX_INV)[-1:],ltoa(FIELD_UR_CGDX_MAIN)[-1:],ltoa(FIELD_UR_CGDX_ALT)[-1:],ltoa(FIELD_UR_CGDY_INV)[-1:],ltoa(FIELD_UR_CGDY_MAIN)[-1:],ltoa(FIELD_UR_CGDY_ALT)[-1:],ltoa(FIELD_UR_CGDZ_INV)[-1:],ltoa(FIELD_UR_CGDZ_MAIN)[-1:],ltoa(FIELD_UR_CGDZ_ALT)[-1:])]

################################################################################
#
class PG_URAM4:

    @staticmethod
    def description():
        return ['%10s%12s%13s%12s%12s%13s%12s%12s%13s%12s%10s%13s' % ('UR_CGD_LK', 'UR_CGEX_INV', 'UR_CGEX_MAIN', 'UR_CGEX_ALT', 'UR_CGEY_INV', 'UR_CGEY_MAIN', 'UR_CGEY_ALT', 'UR_CGEZ_INV', 'UR_CGEZ_MAIN', 'UR_CGEZ_ALT', 'UR_CGE_LK', 'UR_CGFX_MAIN'),'%10s%12s%13s%12s%12s%13s%12s%12s%13s%12s%10s%13s' % ('---------', '-----------', '------------', '-----------', '-----------', '------------', '-----------', '-----------', '------------', '-----------', '---------', '------------')]

    @staticmethod
    def decode(PG_URAM4):

        FIELD_UR_CGD_LK = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGD_LK) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGD_LK_OFFSET
        FIELD_UR_CGEX_INV = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEX_INV) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEX_INV_OFFSET
        FIELD_UR_CGEX_MAIN = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEX_MAIN) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEX_MAIN_OFFSET
        FIELD_UR_CGEX_ALT = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEX_ALT) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEX_ALT_OFFSET
        FIELD_UR_CGEY_INV = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEY_INV) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEY_INV_OFFSET
        FIELD_UR_CGEY_MAIN = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEY_MAIN) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEY_MAIN_OFFSET
        FIELD_UR_CGEY_ALT = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEY_ALT) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEY_ALT_OFFSET
        FIELD_UR_CGEZ_INV = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEZ_INV) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEZ_INV_OFFSET
        FIELD_UR_CGEZ_MAIN = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEZ_MAIN) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEZ_MAIN_OFFSET
        FIELD_UR_CGEZ_ALT = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGEZ_ALT) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGEZ_ALT_OFFSET
        FIELD_UR_CGE_LK = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGE_LK) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGE_LK_OFFSET
        FIELD_UR_CGFX_MAIN = (PG_URAM4 & DMD.DPIN96_OMNI.PG_URAM4_UR_CGFX_MAIN) >> DMD.DPIN96_OMNI.PG_URAM4_UR_CGFX_MAIN_OFFSET

        return ['%10s%12s%13s%12s%12s%13s%12s%12s%13s%12s%10s%13s' % (ltoa(FIELD_UR_CGD_LK)[-1:],ltoa(FIELD_UR_CGEX_INV)[-1:],ltoa(FIELD_UR_CGEX_MAIN)[-1:],ltoa(FIELD_UR_CGEX_ALT)[-1:],ltoa(FIELD_UR_CGEY_INV)[-1:],ltoa(FIELD_UR_CGEY_MAIN)[-1:],ltoa(FIELD_UR_CGEY_ALT)[-1:],ltoa(FIELD_UR_CGEZ_INV)[-1:],ltoa(FIELD_UR_CGEZ_MAIN)[-1:],ltoa(FIELD_UR_CGEZ_ALT)[-1:],ltoa(FIELD_UR_CGE_LK)[-1:],ltoa(FIELD_UR_CGFX_MAIN)[-1:])]

################################################################################
#
class PG_URAM5:

    @staticmethod
    def description():
        return ['%12s%12s%12s%13s%12s%12s%13s%12s%10s%10s%10s%10s%10s%10s%10s%11s%11s%11s%10s' % ('UR_CGFX_INV', 'UR_CGFX_ALT', 'UR_CGFY_INV', 'UR_CGFY_MAIN', 'UR_CGFY_ALT', 'UR_CGFZ_INV', 'UR_CGFZ_MAIN', 'UR_CGFZ_ALT', 'UR_CGF_LK', 'UR_LD_CGA', 'UR_LD_CGB', 'UR_LD_CGC', 'UR_LD_CGD', 'UR_LD_CGE', 'UR_LD_CGF', 'UR_LD_CG_X', 'UR_LD_CG_Y', 'UR_LD_CG_Z', 'UR_LD_LC3'),'%12s%12s%12s%13s%12s%12s%13s%12s%10s%10s%10s%10s%10s%10s%10s%11s%11s%11s%10s' % ('-----------', '-----------', '-----------', '------------', '-----------', '-----------', '------------', '-----------', '---------', '---------', '---------', '---------', '---------', '---------', '---------', '----------', '----------', '----------', '---------')]

    @staticmethod
    def decode(PG_URAM5):

        FIELD_UR_CGFX_INV = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFX_INV) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFX_INV_OFFSET
        FIELD_UR_CGFX_ALT = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFX_ALT) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFX_ALT_OFFSET
        FIELD_UR_CGFY_INV = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFY_INV) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFY_INV_OFFSET
        FIELD_UR_CGFY_MAIN = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFY_MAIN) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFY_MAIN_OFFSET
        FIELD_UR_CGFY_ALT = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFY_ALT) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFY_ALT_OFFSET
        FIELD_UR_CGFZ_INV = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFZ_INV) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFZ_INV_OFFSET
        FIELD_UR_CGFZ_MAIN = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFZ_MAIN) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFZ_MAIN_OFFSET
        FIELD_UR_CGFZ_ALT = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGFZ_ALT) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGFZ_ALT_OFFSET
        FIELD_UR_CGF_LK = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_CGF_LK) >> DMD.DPIN96_OMNI.PG_URAM5_UR_CGF_LK_OFFSET
        FIELD_UR_LD_CGA = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGA) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGA_OFFSET
        FIELD_UR_LD_CGB = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGB) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGB_OFFSET
        FIELD_UR_LD_CGC = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGC) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGC_OFFSET
        FIELD_UR_LD_CGD = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGD) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGD_OFFSET
        FIELD_UR_LD_CGE = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGE) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGE_OFFSET
        FIELD_UR_LD_CGF = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGF) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CGF_OFFSET
        FIELD_UR_LD_CG_X = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CG_X) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CG_X_OFFSET
        FIELD_UR_LD_CG_Y = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CG_Y) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CG_Y_OFFSET
        FIELD_UR_LD_CG_Z = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CG_Z) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_CG_Z_OFFSET
        FIELD_UR_LD_LC3 = (PG_URAM5 & DMD.DPIN96_OMNI.PG_URAM5_UR_LD_LC3) >> DMD.DPIN96_OMNI.PG_URAM5_UR_LD_LC3_OFFSET

        return ['%12s%12s%12s%13s%12s%12s%13s%12s%10s%10s%10s%10s%10s%10s%10s%11s%11s%11s%10s' % (ltoa(FIELD_UR_CGFX_INV)[-1:],ltoa(FIELD_UR_CGFX_ALT)[-1:],ltoa(FIELD_UR_CGFY_INV)[-1:],ltoa(FIELD_UR_CGFY_MAIN)[-1:],ltoa(FIELD_UR_CGFY_ALT)[-1:],ltoa(FIELD_UR_CGFZ_INV)[-1:],ltoa(FIELD_UR_CGFZ_MAIN)[-1:],ltoa(FIELD_UR_CGFZ_ALT)[-1:],ltoa(FIELD_UR_CGF_LK)[-1:],ltoa(FIELD_UR_LD_CGA)[-1:],ltoa(FIELD_UR_LD_CGB)[-1:],ltoa(FIELD_UR_LD_CGC)[-1:],ltoa(FIELD_UR_LD_CGD)[-1:],ltoa(FIELD_UR_LD_CGE)[-1:],ltoa(FIELD_UR_LD_CGF)[-1:],ltoa(FIELD_UR_LD_CG_X)[-1:],ltoa(FIELD_UR_LD_CG_Y)[-1:],ltoa(FIELD_UR_LD_CG_Z)[-1:],ltoa(FIELD_UR_LD_LC3)[-1:])]

################################################################################
#
class PG_URAM6:

    @staticmethod
    def description():
        return ['%11s' % ('UR_LD_DAT0',),'%11s' % ('----------',)]

    @staticmethod
    def decode(PG_URAM6):

        FIELD_UR_LD_DAT0 = (PG_URAM6 & DMD.DPIN96_OMNI.PG_URAM6_UR_LD_DAT0) >> DMD.DPIN96_OMNI.PG_URAM6_UR_LD_DAT0_OFFSET

        return ['%11s' % (ltoa(FIELD_UR_LD_DAT0)[-8:])]

################################################################################
#
class PG_URAM7:

    @staticmethod
    def description():
        return ['%11s%9s%10s%14s%7s%8s%11s%11s%11s%6s%6s' % ('UR_LD_DAT1', 'UR_LD_EN', 'UR_LD_EOC', 'UR_REF_BRA_EN', 'UR_RPT', 'UR_STOP', 'UR_CG_CMPX', 'UR_CG_CMPY', 'UR_CG_CMPZ', 'UR_TS', 'UR_SS'),'%11s%9s%10s%14s%7s%8s%11s%11s%11s%6s%6s' % ('----------', '--------', '---------', '-------------', '------', '-------', '----------', '----------', '----------', '-----', '-----')]

    @staticmethod
    def decode(PG_URAM7):

        FIELD_UR_LD_DAT1 = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_LD_DAT1) >> DMD.DPIN96_OMNI.PG_URAM7_UR_LD_DAT1_OFFSET
        FIELD_UR_LD_EN = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_LD_EN) >> DMD.DPIN96_OMNI.PG_URAM7_UR_LD_EN_OFFSET
        FIELD_UR_LD_EOC = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_LD_EOC) >> DMD.DPIN96_OMNI.PG_URAM7_UR_LD_EOC_OFFSET
        FIELD_UR_REF_BRA_EN = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_REF_BRA_EN) >> DMD.DPIN96_OMNI.PG_URAM7_UR_REF_BRA_EN_OFFSET
        FIELD_UR_RPT = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_RPT) >> DMD.DPIN96_OMNI.PG_URAM7_UR_RPT_OFFSET
        FIELD_UR_STOP = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_STOP) >> DMD.DPIN96_OMNI.PG_URAM7_UR_STOP_OFFSET
        FIELD_UR_CG_CMPX = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_CG_CMPX) >> DMD.DPIN96_OMNI.PG_URAM7_UR_CG_CMPX_OFFSET
        FIELD_UR_CG_CMPY = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_CG_CMPY) >> DMD.DPIN96_OMNI.PG_URAM7_UR_CG_CMPY_OFFSET
        FIELD_UR_CG_CMPZ = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_CG_CMPZ) >> DMD.DPIN96_OMNI.PG_URAM7_UR_CG_CMPZ_OFFSET
        FIELD_UR_TS = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_TS) >> DMD.DPIN96_OMNI.PG_URAM7_UR_TS_OFFSET
        FIELD_UR_SS = (PG_URAM7 & DMD.DPIN96_OMNI.PG_URAM7_UR_SS) >> DMD.DPIN96_OMNI.PG_URAM7_UR_SS_OFFSET

        return ['%11s%9s%10s%14s%7s%8s%11s%11s%11s%6s%6s' % (ltoa(FIELD_UR_LD_DAT1)[-2:],ltoa(FIELD_UR_LD_EN)[-1:],ltoa(FIELD_UR_LD_EOC)[-1:],ltoa(FIELD_UR_REF_BRA_EN)[-1:],ltoa(FIELD_UR_RPT)[-1:],ltoa(FIELD_UR_STOP)[-1:],ltoa(FIELD_UR_CG_CMPX)[-1:],ltoa(FIELD_UR_CG_CMPY)[-1:],ltoa(FIELD_UR_CG_CMPZ)[-1:],ltoa(FIELD_UR_TS)[-2:],ltoa(FIELD_UR_SS)[-2:])]

################################################################################
#
class PG_URAM8:

    @staticmethod
    def description():
        return ['%13s%12s%11s%14s%9s%8s%7s%8s%10s%8s%12s%7s%11s%13s%14s%14s%14s%14s%14s%13s%13s%11s%12s%11s%12s' % ('UR_STOP_FAIL', 'UR_STOP_MAT', 'UR_BRA_MAT', 'UR_BRA_NO_MAT', 'UR_PF_EN', 'UR_SCOP', 'UR_STV', 'UR_IGNF', 'UR_LVM_EN', 'UR_DS_M', 'UR_STOP_BRA', 'UR_HLD', 'UR_BRA_HLD', 'UR_BRA_NO_CG', 'UR_BRA_NO_FLG', 'UR_BRA_NO_LC3', 'UR_BRA_NO_LC2', 'UR_BRA_NO_LC1', 'UR_BRA_NO_LC0', 'UR_BRA_NO_PF', 'UR_BRA_NO_SF', 'UR_FC_A_EN', 'UR_FC_A_RST', 'UR_FC_B_EN', 'UR_FC_B_RST'),'%13s%12s%11s%14s%9s%8s%7s%8s%10s%8s%12s%7s%11s%13s%14s%14s%14s%14s%14s%13s%13s%11s%12s%11s%12s' % ('------------', '-----------', '----------', '-------------', '--------', '-------', '------', '-------', '---------', '-------', '-----------', '------', '----------', '------------', '-------------', '-------------', '-------------', '-------------', '-------------', '------------', '------------', '----------', '-----------', '----------', '-----------')]

    @staticmethod
    def decode(PG_URAM8):

        FIELD_UR_STOP_FAIL = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_STOP_FAIL) >> DMD.DPIN96_OMNI.PG_URAM8_UR_STOP_FAIL_OFFSET
        FIELD_UR_STOP_MAT = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_STOP_MAT) >> DMD.DPIN96_OMNI.PG_URAM8_UR_STOP_MAT_OFFSET
        FIELD_UR_BRA_MAT = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_MAT) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_MAT_OFFSET
        FIELD_UR_BRA_NO_MAT = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_MAT) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_MAT_OFFSET
        FIELD_UR_PF_EN = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_PF_EN) >> DMD.DPIN96_OMNI.PG_URAM8_UR_PF_EN_OFFSET
        FIELD_UR_SCOP = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_SCOP) >> DMD.DPIN96_OMNI.PG_URAM8_UR_SCOP_OFFSET
        FIELD_UR_STV = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_STV) >> DMD.DPIN96_OMNI.PG_URAM8_UR_STV_OFFSET
        FIELD_UR_IGNF = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_IGNF) >> DMD.DPIN96_OMNI.PG_URAM8_UR_IGNF_OFFSET
        FIELD_UR_LVM_EN = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_LVM_EN) >> DMD.DPIN96_OMNI.PG_URAM8_UR_LVM_EN_OFFSET
        FIELD_UR_DS_M = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_DS_M) >> DMD.DPIN96_OMNI.PG_URAM8_UR_DS_M_OFFSET
        FIELD_UR_STOP_BRA = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_STOP_BRA) >> DMD.DPIN96_OMNI.PG_URAM8_UR_STOP_BRA_OFFSET
        FIELD_UR_HLD = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_HLD) >> DMD.DPIN96_OMNI.PG_URAM8_UR_HLD_OFFSET
        FIELD_UR_BRA_HLD = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_HLD) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_HLD_OFFSET
        FIELD_UR_BRA_NO_CG = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_CG) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_CG_OFFSET
        FIELD_UR_BRA_NO_FLG = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_FLG) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_FLG_OFFSET
        FIELD_UR_BRA_NO_LC3 = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC3) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC3_OFFSET
        FIELD_UR_BRA_NO_LC2 = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC2) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC2_OFFSET
        FIELD_UR_BRA_NO_LC1 = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC1) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC1_OFFSET
        FIELD_UR_BRA_NO_LC0 = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC0) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_LC0_OFFSET
        FIELD_UR_BRA_NO_PF = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_PF) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_PF_OFFSET
        FIELD_UR_BRA_NO_SF = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_SF) >> DMD.DPIN96_OMNI.PG_URAM8_UR_BRA_NO_SF_OFFSET
        FIELD_UR_FC_A_EN = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_FC_A_EN) >> DMD.DPIN96_OMNI.PG_URAM8_UR_FC_A_EN_OFFSET
        FIELD_UR_FC_A_RST = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_FC_A_RST) >> DMD.DPIN96_OMNI.PG_URAM8_UR_FC_A_RST_OFFSET
        FIELD_UR_FC_B_EN = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_FC_B_EN) >> DMD.DPIN96_OMNI.PG_URAM8_UR_FC_B_EN_OFFSET
        FIELD_UR_FC_B_RST = (PG_URAM8 & DMD.DPIN96_OMNI.PG_URAM8_UR_FC_B_RST) >> DMD.DPIN96_OMNI.PG_URAM8_UR_FC_B_RST_OFFSET

        return ['%13s%12s%11s%14s%9s%8s%7s%8s%10s%8s%12s%7s%11s%13s%14s%14s%14s%14s%14s%13s%13s%11s%12s%11s%12s' % (ltoa(FIELD_UR_STOP_FAIL)[-1:],ltoa(FIELD_UR_STOP_MAT)[-1:],ltoa(FIELD_UR_BRA_MAT)[-1:],ltoa(FIELD_UR_BRA_NO_MAT)[-1:],ltoa(FIELD_UR_PF_EN)[-1:],ltoa(FIELD_UR_SCOP)[-1:],ltoa(FIELD_UR_STV)[-1:],ltoa(FIELD_UR_IGNF)[-1:],ltoa(FIELD_UR_LVM_EN)[-1:],ltoa(FIELD_UR_DS_M)[-2:],ltoa(FIELD_UR_STOP_BRA)[-1:],ltoa(FIELD_UR_HLD)[-1:],ltoa(FIELD_UR_BRA_HLD)[-1:],ltoa(FIELD_UR_BRA_NO_CG)[-1:],ltoa(FIELD_UR_BRA_NO_FLG)[-1:],ltoa(FIELD_UR_BRA_NO_LC3)[-1:],ltoa(FIELD_UR_BRA_NO_LC2)[-1:],ltoa(FIELD_UR_BRA_NO_LC1)[-1:],ltoa(FIELD_UR_BRA_NO_LC0)[-1:],ltoa(FIELD_UR_BRA_NO_PF)[-1:],ltoa(FIELD_UR_BRA_NO_SF)[-1:],ltoa(FIELD_UR_FC_A_EN)[-1:],ltoa(FIELD_UR_FC_A_RST)[-1:],ltoa(FIELD_UR_FC_B_EN)[-1:],ltoa(FIELD_UR_FC_B_RST)[-1:])]

################################################################################
#
class PG_URAM9:

    @staticmethod
    def description():
        return ['%11s%11s%13s' % ('UR_MC_ADDR', 'UR_MC_HOLD', 'UR_MC_BRANCH'),'%11s%11s%13s' % ('----------', '----------', '------------')]

    @staticmethod
    def decode(PG_URAM9):

        FIELD_UR_MC_ADDR = (PG_URAM9 & DMD.DPIN96_OMNI.PG_URAM9_UR_MC_ADDR) >> DMD.DPIN96_OMNI.PG_URAM9_UR_MC_ADDR_OFFSET
        FIELD_UR_MC_HOLD = (PG_URAM9 & DMD.DPIN96_OMNI.PG_URAM9_UR_MC_HOLD) >> DMD.DPIN96_OMNI.PG_URAM9_UR_MC_HOLD_OFFSET
        FIELD_UR_MC_BRANCH = (PG_URAM9 & DMD.DPIN96_OMNI.PG_URAM9_UR_MC_BRANCH) >> DMD.DPIN96_OMNI.PG_URAM9_UR_MC_BRANCH_OFFSET

        return ['%11s%11s%13s' % (ltoa(FIELD_UR_MC_ADDR)[-6:],ltoa(FIELD_UR_MC_HOLD)[-1:],ltoa(FIELD_UR_MC_BRANCH)[-1:])]

################################################################################
#
class PG_URAM_ADD:

    @staticmethod
    def description():
        return ['%12s' % ('PG_URAM_ADD',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(PG_URAM_ADD):

        FIELD_PG_URAM_ADD = (PG_URAM_ADD & DMD.DPIN96_OMNI.PG_URAM_ADD_PG_URAM_ADD) >> DMD.DPIN96_OMNI.PG_URAM_ADD_PG_URAM_ADD_OFFSET

        return ['%12s' % (ltoa(FIELD_PG_URAM_ADD)[-3:])]

################################################################################
#
class TG_ALL_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%19s' % ('TG_ALL_VRN_CAL_RAM',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(TG_ALL_VRN_CAL_RAM):

        FIELD_TG_ALL_VRN_CAL_RAM = (TG_ALL_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_ALL_VRN_CAL_RAM_TG_ALL_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_ALL_VRN_CAL_RAM_TG_ALL_VRN_CAL_RAM_OFFSET

        return ['%19s' % (ltoa(FIELD_TG_ALL_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_A_DRV_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_A_DRV_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_A_DRV_CAL):

        FIELD_TG_A_DRV_CAL = (TG_A_DRV_CAL & DMD.DPIN96_OMNI.TG_A_DRV_CAL_TG_A_DRV_CAL) >> DMD.DPIN96_OMNI.TG_A_DRV_CAL_TG_A_DRV_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_A_DRV_CAL)[-2:])]

################################################################################
#
class TG_A_DRV_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_A_DRV_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_A_DRV_VRN_CAL_RAM):

        FIELD_TG_A_DRV_VRN_CAL_RAM = (TG_A_DRV_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_A_DRV_VRN_CAL_RAM_TG_A_DRV_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_A_DRV_VRN_CAL_RAM_TG_A_DRV_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_A_DRV_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_A_DRV_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_A_DRV_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_A_DRV_VRN_CFG):

        FIELD_TG_A_DRV_VRN_CFG = (TG_A_DRV_VRN_CFG & DMD.DPIN96_OMNI.TG_A_DRV_VRN_CFG_TG_A_DRV_VRN_CFG) >> DMD.DPIN96_OMNI.TG_A_DRV_VRN_CFG_TG_A_DRV_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_A_DRV_VRN_CFG)[-1:])]

################################################################################
#
class TG_A_EXP_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_A_EXP_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_A_EXP_CAL):

        FIELD_TG_A_EXP_CAL = (TG_A_EXP_CAL & DMD.DPIN96_OMNI.TG_A_EXP_CAL_TG_A_EXP_CAL) >> DMD.DPIN96_OMNI.TG_A_EXP_CAL_TG_A_EXP_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_A_EXP_CAL)[-2:])]

################################################################################
#
class TG_A_EXP_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_A_EXP_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_A_EXP_VRN_CAL_RAM):

        FIELD_TG_A_EXP_VRN_CAL_RAM = (TG_A_EXP_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_A_EXP_VRN_CAL_RAM_TG_A_EXP_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_A_EXP_VRN_CAL_RAM_TG_A_EXP_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_A_EXP_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_A_EXP_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_A_EXP_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_A_EXP_VRN_CFG):

        FIELD_TG_A_EXP_VRN_CFG = (TG_A_EXP_VRN_CFG & DMD.DPIN96_OMNI.TG_A_EXP_VRN_CFG_TG_A_EXP_VRN_CFG) >> DMD.DPIN96_OMNI.TG_A_EXP_VRN_CFG_TG_A_EXP_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_A_EXP_VRN_CFG)[-1:])]

################################################################################
#
class TG_A_FF_DRV_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_A_FF_DRV_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_A_FF_DRV_DAT):

        FIELD_TG_A_FF_DRV_DAT = (TG_A_FF_DRV_DAT & DMD.DPIN96_OMNI.TG_A_FF_DRV_DAT_TG_A_FF_DRV_DAT) >> DMD.DPIN96_OMNI.TG_A_FF_DRV_DAT_TG_A_FF_DRV_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_A_FF_DRV_DAT)[-1:])]

################################################################################
#
class TG_A_FF_DRV_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_A_FF_DRV_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_A_FF_DRV_VRN):

        FIELD_TG_A_FF_DRV_VRN = (TG_A_FF_DRV_VRN & DMD.DPIN96_OMNI.TG_A_FF_DRV_VRN_TG_A_FF_DRV_VRN) >> DMD.DPIN96_OMNI.TG_A_FF_DRV_VRN_TG_A_FF_DRV_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_A_FF_DRV_VRN)[-2:])]

################################################################################
#
class TG_A_FF_EXP_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_A_FF_EXP_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_A_FF_EXP_DAT):

        FIELD_TG_A_FF_EXP_DAT = (TG_A_FF_EXP_DAT & DMD.DPIN96_OMNI.TG_A_FF_EXP_DAT_TG_A_FF_EXP_DAT) >> DMD.DPIN96_OMNI.TG_A_FF_EXP_DAT_TG_A_FF_EXP_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_A_FF_EXP_DAT)[-2:])]

################################################################################
#
class TG_A_FF_EXP_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_A_FF_EXP_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_A_FF_EXP_VRN):

        FIELD_TG_A_FF_EXP_VRN = (TG_A_FF_EXP_VRN & DMD.DPIN96_OMNI.TG_A_FF_EXP_VRN_TG_A_FF_EXP_VRN) >> DMD.DPIN96_OMNI.TG_A_FF_EXP_VRN_TG_A_FF_EXP_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_A_FF_EXP_VRN)[-2:])]

################################################################################
#
class TG_A_FF_STB:

    @staticmethod
    def description():
        return ['%12s' % ('TG_A_FF_STB',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_A_FF_STB):

        FIELD_TG_A_FF_STB = (TG_A_FF_STB & DMD.DPIN96_OMNI.TG_A_FF_STB_TG_A_FF_STB) >> DMD.DPIN96_OMNI.TG_A_FF_STB_TG_A_FF_STB_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_A_FF_STB)[-2:])]

################################################################################
#
class TG_A_FP_STB_RD:

    @staticmethod
    def description():
        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % ('TG_A_FP_LO_COMP_DAT', 'TG_A_FP_HI_COMP_DAT', 'TG_A_FP_LO_COMP_EXP', 'TG_A_FP_HI_COMP_EXP', 'TG_A_FP_LO_COMP_GLIT', 'TG_A_FP_HI_COMP_GLIT', 'TG_A_FP_IGNF', 'TG_A_FP_FRC_FAIL'),'%20s%20s%20s%20s%21s%21s%13s%17s' % ('-------------------', '-------------------', '-------------------', '-------------------', '--------------------', '--------------------', '------------', '----------------')]

    @staticmethod
    def decode(TG_A_FP_STB_RD):

        FIELD_TG_A_FP_LO_COMP_DAT = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_LO_COMP_DAT) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_LO_COMP_DAT_OFFSET
        FIELD_TG_A_FP_HI_COMP_DAT = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_HI_COMP_DAT) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_HI_COMP_DAT_OFFSET
        FIELD_TG_A_FP_LO_COMP_EXP = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_LO_COMP_EXP) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_LO_COMP_EXP_OFFSET
        FIELD_TG_A_FP_HI_COMP_EXP = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_HI_COMP_EXP) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_HI_COMP_EXP_OFFSET
        FIELD_TG_A_FP_LO_COMP_GLIT = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_LO_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_LO_COMP_GLIT_OFFSET
        FIELD_TG_A_FP_HI_COMP_GLIT = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_HI_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_HI_COMP_GLIT_OFFSET
        FIELD_TG_A_FP_IGNF = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_IGNF) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_IGNF_OFFSET
        FIELD_TG_A_FP_FRC_FAIL = (TG_A_FP_STB_RD & DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_FRC_FAIL) >> DMD.DPIN96_OMNI.TG_A_FP_STB_RD_TG_A_FP_FRC_FAIL_OFFSET

        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % (ltoa(FIELD_TG_A_FP_LO_COMP_DAT)[-1:],ltoa(FIELD_TG_A_FP_HI_COMP_DAT)[-1:],ltoa(FIELD_TG_A_FP_LO_COMP_EXP)[-1:],ltoa(FIELD_TG_A_FP_HI_COMP_EXP)[-1:],ltoa(FIELD_TG_A_FP_LO_COMP_GLIT)[-1:],ltoa(FIELD_TG_A_FP_HI_COMP_GLIT)[-1:],ltoa(FIELD_TG_A_FP_IGNF)[-1:],ltoa(FIELD_TG_A_FP_FRC_FAIL)[-1:])]

################################################################################
#
class TG_B_DRV_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_B_DRV_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_B_DRV_CAL):

        FIELD_TG_B_DRV_CAL = (TG_B_DRV_CAL & DMD.DPIN96_OMNI.TG_B_DRV_CAL_TG_B_DRV_CAL) >> DMD.DPIN96_OMNI.TG_B_DRV_CAL_TG_B_DRV_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_B_DRV_CAL)[-2:])]

################################################################################
#
class TG_B_DRV_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_B_DRV_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_B_DRV_VRN_CAL_RAM):

        FIELD_TG_B_DRV_VRN_CAL_RAM = (TG_B_DRV_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_B_DRV_VRN_CAL_RAM_TG_B_DRV_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_B_DRV_VRN_CAL_RAM_TG_B_DRV_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_B_DRV_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_B_DRV_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_B_DRV_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_B_DRV_VRN_CFG):

        FIELD_TG_B_DRV_VRN_CFG = (TG_B_DRV_VRN_CFG & DMD.DPIN96_OMNI.TG_B_DRV_VRN_CFG_TG_B_DRV_VRN_CFG) >> DMD.DPIN96_OMNI.TG_B_DRV_VRN_CFG_TG_B_DRV_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_B_DRV_VRN_CFG)[-1:])]

################################################################################
#
class TG_B_EXP_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_B_EXP_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_B_EXP_CAL):

        FIELD_TG_B_EXP_CAL = (TG_B_EXP_CAL & DMD.DPIN96_OMNI.TG_B_EXP_CAL_TG_B_EXP_CAL) >> DMD.DPIN96_OMNI.TG_B_EXP_CAL_TG_B_EXP_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_B_EXP_CAL)[-2:])]

################################################################################
#
class TG_B_EXP_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_B_EXP_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_B_EXP_VRN_CAL_RAM):

        FIELD_TG_B_EXP_VRN_CAL_RAM = (TG_B_EXP_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_B_EXP_VRN_CAL_RAM_TG_B_EXP_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_B_EXP_VRN_CAL_RAM_TG_B_EXP_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_B_EXP_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_B_EXP_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_B_EXP_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_B_EXP_VRN_CFG):

        FIELD_TG_B_EXP_VRN_CFG = (TG_B_EXP_VRN_CFG & DMD.DPIN96_OMNI.TG_B_EXP_VRN_CFG_TG_B_EXP_VRN_CFG) >> DMD.DPIN96_OMNI.TG_B_EXP_VRN_CFG_TG_B_EXP_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_B_EXP_VRN_CFG)[-1:])]

################################################################################
#
class TG_B_FF_DRV_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_B_FF_DRV_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_B_FF_DRV_DAT):

        FIELD_TG_B_FF_DRV_DAT = (TG_B_FF_DRV_DAT & DMD.DPIN96_OMNI.TG_B_FF_DRV_DAT_TG_B_FF_DRV_DAT) >> DMD.DPIN96_OMNI.TG_B_FF_DRV_DAT_TG_B_FF_DRV_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_B_FF_DRV_DAT)[-1:])]

################################################################################
#
class TG_B_FF_DRV_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_B_FF_DRV_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_B_FF_DRV_VRN):

        FIELD_TG_B_FF_DRV_VRN = (TG_B_FF_DRV_VRN & DMD.DPIN96_OMNI.TG_B_FF_DRV_VRN_TG_B_FF_DRV_VRN) >> DMD.DPIN96_OMNI.TG_B_FF_DRV_VRN_TG_B_FF_DRV_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_B_FF_DRV_VRN)[-2:])]

################################################################################
#
class TG_B_FF_EXP_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_B_FF_EXP_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_B_FF_EXP_DAT):

        FIELD_TG_B_FF_EXP_DAT = (TG_B_FF_EXP_DAT & DMD.DPIN96_OMNI.TG_B_FF_EXP_DAT_TG_B_FF_EXP_DAT) >> DMD.DPIN96_OMNI.TG_B_FF_EXP_DAT_TG_B_FF_EXP_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_B_FF_EXP_DAT)[-2:])]

################################################################################
#
class TG_B_FF_EXP_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_B_FF_EXP_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_B_FF_EXP_VRN):

        FIELD_TG_B_FF_EXP_VRN = (TG_B_FF_EXP_VRN & DMD.DPIN96_OMNI.TG_B_FF_EXP_VRN_TG_B_FF_EXP_VRN) >> DMD.DPIN96_OMNI.TG_B_FF_EXP_VRN_TG_B_FF_EXP_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_B_FF_EXP_VRN)[-2:])]

################################################################################
#
class TG_B_FF_STB:

    @staticmethod
    def description():
        return ['%12s' % ('TG_B_FF_STB',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_B_FF_STB):

        FIELD_TG_B_FF_STB = (TG_B_FF_STB & DMD.DPIN96_OMNI.TG_B_FF_STB_TG_B_FF_STB) >> DMD.DPIN96_OMNI.TG_B_FF_STB_TG_B_FF_STB_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_B_FF_STB)[-2:])]

################################################################################
#
class TG_B_FP_STB_RD:

    @staticmethod
    def description():
        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % ('TG_B_FP_LO_COMP_DAT', 'TG_B_FP_HI_COMP_DAT', 'TG_B_FP_LO_COMP_EXP', 'TG_B_FP_HI_COMP_EXP', 'TG_B_FP_LO_COMP_GLIT', 'TG_B_FP_HI_COMP_GLIT', 'TG_B_FP_IGNF', 'TG_B_FP_FRC_FAIL'),'%20s%20s%20s%20s%21s%21s%13s%17s' % ('-------------------', '-------------------', '-------------------', '-------------------', '--------------------', '--------------------', '------------', '----------------')]

    @staticmethod
    def decode(TG_B_FP_STB_RD):

        FIELD_TG_B_FP_LO_COMP_DAT = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_LO_COMP_DAT) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_LO_COMP_DAT_OFFSET
        FIELD_TG_B_FP_HI_COMP_DAT = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_HI_COMP_DAT) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_HI_COMP_DAT_OFFSET
        FIELD_TG_B_FP_LO_COMP_EXP = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_LO_COMP_EXP) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_LO_COMP_EXP_OFFSET
        FIELD_TG_B_FP_HI_COMP_EXP = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_HI_COMP_EXP) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_HI_COMP_EXP_OFFSET
        FIELD_TG_B_FP_LO_COMP_GLIT = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_LO_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_LO_COMP_GLIT_OFFSET
        FIELD_TG_B_FP_HI_COMP_GLIT = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_HI_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_HI_COMP_GLIT_OFFSET
        FIELD_TG_B_FP_IGNF = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_IGNF) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_IGNF_OFFSET
        FIELD_TG_B_FP_FRC_FAIL = (TG_B_FP_STB_RD & DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_FRC_FAIL) >> DMD.DPIN96_OMNI.TG_B_FP_STB_RD_TG_B_FP_FRC_FAIL_OFFSET

        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % (ltoa(FIELD_TG_B_FP_LO_COMP_DAT)[-1:],ltoa(FIELD_TG_B_FP_HI_COMP_DAT)[-1:],ltoa(FIELD_TG_B_FP_LO_COMP_EXP)[-1:],ltoa(FIELD_TG_B_FP_HI_COMP_EXP)[-1:],ltoa(FIELD_TG_B_FP_LO_COMP_GLIT)[-1:],ltoa(FIELD_TG_B_FP_HI_COMP_GLIT)[-1:],ltoa(FIELD_TG_B_FP_IGNF)[-1:],ltoa(FIELD_TG_B_FP_FRC_FAIL)[-1:])]

################################################################################
#
class TG_CAL_MOD:

    @staticmethod
    def description():
        return ['%13s%13s' % ('TG_EXP_4_DRV', 'TG_DRV_4_EXP'),'%13s%13s' % ('------------', '------------')]

    @staticmethod
    def decode(TG_CAL_MOD):

        FIELD_TG_EXP_4_DRV = (TG_CAL_MOD & DMD.DPIN96_OMNI.TG_CAL_MOD_TG_EXP_4_DRV) >> DMD.DPIN96_OMNI.TG_CAL_MOD_TG_EXP_4_DRV_OFFSET
        FIELD_TG_DRV_4_EXP = (TG_CAL_MOD & DMD.DPIN96_OMNI.TG_CAL_MOD_TG_DRV_4_EXP) >> DMD.DPIN96_OMNI.TG_CAL_MOD_TG_DRV_4_EXP_OFFSET

        return ['%13s%13s' % (ltoa(FIELD_TG_EXP_4_DRV)[-1:],ltoa(FIELD_TG_DRV_4_EXP)[-1:])]

################################################################################
#
class TG_CAL_RAM:

    @staticmethod
    def description():
        return ['%11s' % ('TG_CAL_RAM',),'%11s' % ('----------',)]

    @staticmethod
    def decode(TG_CAL_RAM):

        FIELD_TG_CAL_RAM = (TG_CAL_RAM & DMD.DPIN96_OMNI.TG_CAL_RAM_TG_CAL_RAM) >> DMD.DPIN96_OMNI.TG_CAL_RAM_TG_CAL_RAM_OFFSET

        return ['%11s' % (ltoa(FIELD_TG_CAL_RAM)[-3:])]

################################################################################
#
class TG_CAL_RAM0:

    @staticmethod
    def description():
        return ['%12s' % ('TG_CAL_RAM0',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_CAL_RAM0):

        FIELD_TG_CAL_RAM0 = (TG_CAL_RAM0 & DMD.DPIN96_OMNI.TG_CAL_RAM0_TG_CAL_RAM0) >> DMD.DPIN96_OMNI.TG_CAL_RAM0_TG_CAL_RAM0_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_CAL_RAM0)[-3:])]

################################################################################
#
class TG_CAL_RAM1:

    @staticmethod
    def description():
        return ['%12s' % ('TG_CAL_RAM1',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_CAL_RAM1):

        FIELD_TG_CAL_RAM1 = (TG_CAL_RAM1 & DMD.DPIN96_OMNI.TG_CAL_RAM1_TG_CAL_RAM1) >> DMD.DPIN96_OMNI.TG_CAL_RAM1_TG_CAL_RAM1_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_CAL_RAM1)[-3:])]

################################################################################
#
class TG_CAL_RAM2:

    @staticmethod
    def description():
        return ['%12s' % ('TG_CAL_RAM2',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_CAL_RAM2):

        FIELD_TG_CAL_RAM2 = (TG_CAL_RAM2 & DMD.DPIN96_OMNI.TG_CAL_RAM2_TG_CAL_RAM2) >> DMD.DPIN96_OMNI.TG_CAL_RAM2_TG_CAL_RAM2_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_CAL_RAM2)[-3:])]

################################################################################
#
class TG_CAL_RAM3:

    @staticmethod
    def description():
        return ['%12s' % ('TG_CAL_RAM3',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_CAL_RAM3):

        FIELD_TG_CAL_RAM3 = (TG_CAL_RAM3 & DMD.DPIN96_OMNI.TG_CAL_RAM3_TG_CAL_RAM3) >> DMD.DPIN96_OMNI.TG_CAL_RAM3_TG_CAL_RAM3_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_CAL_RAM3)[-3:])]

################################################################################
#
class TG_CLK10_2P5_CAL_CNTR:

    @staticmethod
    def description():
        return ['%22s' % ('TG_CLK10_2P5_CAL_CNTR',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(TG_CLK10_2P5_CAL_CNTR):

        FIELD_TG_CLK10_2P5_CAL_CNTR = (TG_CLK10_2P5_CAL_CNTR & DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_CNTR_TG_CLK10_2P5_CAL_CNTR) >> DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_CNTR_TG_CLK10_2P5_CAL_CNTR_OFFSET

        return ['%22s' % (ltoa(FIELD_TG_CLK10_2P5_CAL_CNTR)[-2:])]

################################################################################
#
class TG_CLK10_2P5_CAL_MOD:

    @staticmethod
    def description():
        return ['%21s' % ('TG_CLK10_2P5_CAL_MOD',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_CLK10_2P5_CAL_MOD):

        FIELD_TG_CLK10_2P5_CAL_MOD = (TG_CLK10_2P5_CAL_MOD & DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_MOD_TG_CLK10_2P5_CAL_MOD) >> DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_MOD_TG_CLK10_2P5_CAL_MOD_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_CLK10_2P5_CAL_MOD)[-1:])]

################################################################################
#
class TG_CLK10_2P5_CAL_RDBK:

    @staticmethod
    def description():
        return ['%22s' % ('TG_CLK10_2P5_CAL_RDBK',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(TG_CLK10_2P5_CAL_RDBK):

        FIELD_TG_CLK10_2P5_CAL_RDBK = (TG_CLK10_2P5_CAL_RDBK & DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_RDBK_TG_CLK10_2P5_CAL_RDBK) >> DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_RDBK_TG_CLK10_2P5_CAL_RDBK_OFFSET

        return ['%22s' % (ltoa(FIELD_TG_CLK10_2P5_CAL_RDBK)[-1:])]

################################################################################
#
class TG_CLK10_2P5_CAL_VAL:

    @staticmethod
    def description():
        return ['%21s' % ('TG_CLK10_2P5_CAL_VAL',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_CLK10_2P5_CAL_VAL):

        FIELD_TG_CLK10_2P5_CAL_VAL = (TG_CLK10_2P5_CAL_VAL & DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_VAL_TG_CLK10_2P5_CAL_VAL) >> DMD.DPIN96_OMNI.TG_CLK10_2P5_CAL_VAL_TG_CLK10_2P5_CAL_VAL_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_CLK10_2P5_CAL_VAL)[-5:])]

################################################################################
#
class TG_C_DRV_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_C_DRV_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_C_DRV_CAL):

        FIELD_TG_C_DRV_CAL = (TG_C_DRV_CAL & DMD.DPIN96_OMNI.TG_C_DRV_CAL_TG_C_DRV_CAL) >> DMD.DPIN96_OMNI.TG_C_DRV_CAL_TG_C_DRV_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_C_DRV_CAL)[-2:])]

################################################################################
#
class TG_C_DRV_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_C_DRV_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_C_DRV_VRN_CAL_RAM):

        FIELD_TG_C_DRV_VRN_CAL_RAM = (TG_C_DRV_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_C_DRV_VRN_CAL_RAM_TG_C_DRV_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_C_DRV_VRN_CAL_RAM_TG_C_DRV_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_C_DRV_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_C_DRV_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_C_DRV_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_C_DRV_VRN_CFG):

        FIELD_TG_C_DRV_VRN_CFG = (TG_C_DRV_VRN_CFG & DMD.DPIN96_OMNI.TG_C_DRV_VRN_CFG_TG_C_DRV_VRN_CFG) >> DMD.DPIN96_OMNI.TG_C_DRV_VRN_CFG_TG_C_DRV_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_C_DRV_VRN_CFG)[-1:])]

################################################################################
#
class TG_C_EXP_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_C_EXP_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_C_EXP_CAL):

        FIELD_TG_C_EXP_CAL = (TG_C_EXP_CAL & DMD.DPIN96_OMNI.TG_C_EXP_CAL_TG_C_EXP_CAL) >> DMD.DPIN96_OMNI.TG_C_EXP_CAL_TG_C_EXP_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_C_EXP_CAL)[-2:])]

################################################################################
#
class TG_C_EXP_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_C_EXP_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_C_EXP_VRN_CAL_RAM):

        FIELD_TG_C_EXP_VRN_CAL_RAM = (TG_C_EXP_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_C_EXP_VRN_CAL_RAM_TG_C_EXP_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_C_EXP_VRN_CAL_RAM_TG_C_EXP_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_C_EXP_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_C_EXP_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_C_EXP_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_C_EXP_VRN_CFG):

        FIELD_TG_C_EXP_VRN_CFG = (TG_C_EXP_VRN_CFG & DMD.DPIN96_OMNI.TG_C_EXP_VRN_CFG_TG_C_EXP_VRN_CFG) >> DMD.DPIN96_OMNI.TG_C_EXP_VRN_CFG_TG_C_EXP_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_C_EXP_VRN_CFG)[-1:])]

################################################################################
#
class TG_C_FF_DRV_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_C_FF_DRV_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_C_FF_DRV_DAT):

        FIELD_TG_C_FF_DRV_DAT = (TG_C_FF_DRV_DAT & DMD.DPIN96_OMNI.TG_C_FF_DRV_DAT_TG_C_FF_DRV_DAT) >> DMD.DPIN96_OMNI.TG_C_FF_DRV_DAT_TG_C_FF_DRV_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_C_FF_DRV_DAT)[-1:])]

################################################################################
#
class TG_C_FF_DRV_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_C_FF_DRV_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_C_FF_DRV_VRN):

        FIELD_TG_C_FF_DRV_VRN = (TG_C_FF_DRV_VRN & DMD.DPIN96_OMNI.TG_C_FF_DRV_VRN_TG_C_FF_DRV_VRN) >> DMD.DPIN96_OMNI.TG_C_FF_DRV_VRN_TG_C_FF_DRV_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_C_FF_DRV_VRN)[-2:])]

################################################################################
#
class TG_C_FF_EXP_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_C_FF_EXP_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_C_FF_EXP_DAT):

        FIELD_TG_C_FF_EXP_DAT = (TG_C_FF_EXP_DAT & DMD.DPIN96_OMNI.TG_C_FF_EXP_DAT_TG_C_FF_EXP_DAT) >> DMD.DPIN96_OMNI.TG_C_FF_EXP_DAT_TG_C_FF_EXP_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_C_FF_EXP_DAT)[-2:])]

################################################################################
#
class TG_C_FF_EXP_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_C_FF_EXP_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_C_FF_EXP_VRN):

        FIELD_TG_C_FF_EXP_VRN = (TG_C_FF_EXP_VRN & DMD.DPIN96_OMNI.TG_C_FF_EXP_VRN_TG_C_FF_EXP_VRN) >> DMD.DPIN96_OMNI.TG_C_FF_EXP_VRN_TG_C_FF_EXP_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_C_FF_EXP_VRN)[-2:])]

################################################################################
#
class TG_C_FF_STB:

    @staticmethod
    def description():
        return ['%12s' % ('TG_C_FF_STB',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_C_FF_STB):

        FIELD_TG_C_FF_STB = (TG_C_FF_STB & DMD.DPIN96_OMNI.TG_C_FF_STB_TG_C_FF_STB) >> DMD.DPIN96_OMNI.TG_C_FF_STB_TG_C_FF_STB_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_C_FF_STB)[-2:])]

################################################################################
#
class TG_C_FP_STB_RD:

    @staticmethod
    def description():
        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % ('TG_C_FP_LO_COMP_DAT', 'TG_C_FP_HI_COMP_DAT', 'TG_C_FP_LO_COMP_EXP', 'TG_C_FP_HI_COMP_EXP', 'TG_C_FP_LO_COMP_GLIT', 'TG_C_FP_HI_COMP_GLIT', 'TG_C_FP_IGNF', 'TG_C_FP_FRC_FAIL'),'%20s%20s%20s%20s%21s%21s%13s%17s' % ('-------------------', '-------------------', '-------------------', '-------------------', '--------------------', '--------------------', '------------', '----------------')]

    @staticmethod
    def decode(TG_C_FP_STB_RD):

        FIELD_TG_C_FP_LO_COMP_DAT = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_LO_COMP_DAT) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_LO_COMP_DAT_OFFSET
        FIELD_TG_C_FP_HI_COMP_DAT = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_HI_COMP_DAT) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_HI_COMP_DAT_OFFSET
        FIELD_TG_C_FP_LO_COMP_EXP = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_LO_COMP_EXP) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_LO_COMP_EXP_OFFSET
        FIELD_TG_C_FP_HI_COMP_EXP = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_HI_COMP_EXP) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_HI_COMP_EXP_OFFSET
        FIELD_TG_C_FP_LO_COMP_GLIT = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_LO_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_LO_COMP_GLIT_OFFSET
        FIELD_TG_C_FP_HI_COMP_GLIT = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_HI_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_HI_COMP_GLIT_OFFSET
        FIELD_TG_C_FP_IGNF = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_IGNF) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_IGNF_OFFSET
        FIELD_TG_C_FP_FRC_FAIL = (TG_C_FP_STB_RD & DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_FRC_FAIL) >> DMD.DPIN96_OMNI.TG_C_FP_STB_RD_TG_C_FP_FRC_FAIL_OFFSET

        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % (ltoa(FIELD_TG_C_FP_LO_COMP_DAT)[-1:],ltoa(FIELD_TG_C_FP_HI_COMP_DAT)[-1:],ltoa(FIELD_TG_C_FP_LO_COMP_EXP)[-1:],ltoa(FIELD_TG_C_FP_HI_COMP_EXP)[-1:],ltoa(FIELD_TG_C_FP_LO_COMP_GLIT)[-1:],ltoa(FIELD_TG_C_FP_HI_COMP_GLIT)[-1:],ltoa(FIELD_TG_C_FP_IGNF)[-1:],ltoa(FIELD_TG_C_FP_FRC_FAIL)[-1:])]

################################################################################
#
class TG_DBG_HI_CMPR:

    @staticmethod
    def description():
        return ['%18s%18s' % ('TG_DBG_HI_CMPR_MX', 'TG_DBG_HI_CMPR_EN'),'%18s%18s' % ('-----------------', '-----------------')]

    @staticmethod
    def decode(TG_DBG_HI_CMPR):

        FIELD_TG_DBG_HI_CMPR_MX = (TG_DBG_HI_CMPR & DMD.DPIN96_OMNI.TG_DBG_HI_CMPR_TG_DBG_HI_CMPR_MX) >> DMD.DPIN96_OMNI.TG_DBG_HI_CMPR_TG_DBG_HI_CMPR_MX_OFFSET
        FIELD_TG_DBG_HI_CMPR_EN = (TG_DBG_HI_CMPR & DMD.DPIN96_OMNI.TG_DBG_HI_CMPR_TG_DBG_HI_CMPR_EN) >> DMD.DPIN96_OMNI.TG_DBG_HI_CMPR_TG_DBG_HI_CMPR_EN_OFFSET

        return ['%18s%18s' % (ltoa(FIELD_TG_DBG_HI_CMPR_MX)[-1:],ltoa(FIELD_TG_DBG_HI_CMPR_EN)[-1:])]

################################################################################
#
class TG_DBG_LO_CMPR:

    @staticmethod
    def description():
        return ['%18s%18s' % ('TG_DBG_LO_CMPR_MX', 'TG_DBG_LO_CMPR_EN'),'%18s%18s' % ('-----------------', '-----------------')]

    @staticmethod
    def decode(TG_DBG_LO_CMPR):

        FIELD_TG_DBG_LO_CMPR_MX = (TG_DBG_LO_CMPR & DMD.DPIN96_OMNI.TG_DBG_LO_CMPR_TG_DBG_LO_CMPR_MX) >> DMD.DPIN96_OMNI.TG_DBG_LO_CMPR_TG_DBG_LO_CMPR_MX_OFFSET
        FIELD_TG_DBG_LO_CMPR_EN = (TG_DBG_LO_CMPR & DMD.DPIN96_OMNI.TG_DBG_LO_CMPR_TG_DBG_LO_CMPR_EN) >> DMD.DPIN96_OMNI.TG_DBG_LO_CMPR_TG_DBG_LO_CMPR_EN_OFFSET

        return ['%18s%18s' % (ltoa(FIELD_TG_DBG_LO_CMPR_MX)[-1:],ltoa(FIELD_TG_DBG_LO_CMPR_EN)[-1:])]

################################################################################
#
class TG_DBG_SS_DATA_MX:

    @staticmethod
    def description():
        return ['%18s' % ('TG_DBG_SS_DATA_MX',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(TG_DBG_SS_DATA_MX):

        FIELD_TG_DBG_SS_DATA_MX = (TG_DBG_SS_DATA_MX & DMD.DPIN96_OMNI.TG_DBG_SS_DATA_MX_TG_DBG_SS_DATA_MX) >> DMD.DPIN96_OMNI.TG_DBG_SS_DATA_MX_TG_DBG_SS_DATA_MX_OFFSET

        return ['%18s' % (ltoa(FIELD_TG_DBG_SS_DATA_MX)[-7:])]

################################################################################
#
class TG_DBG_SS_DATA_RDBK:

    @staticmethod
    def description():
        return ['%20s' % ('TG_DBG_SS_DATA_RDBK',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(TG_DBG_SS_DATA_RDBK):

        FIELD_TG_DBG_SS_DATA_RDBK = (TG_DBG_SS_DATA_RDBK & DMD.DPIN96_OMNI.TG_DBG_SS_DATA_RDBK_TG_DBG_SS_DATA_RDBK) >> DMD.DPIN96_OMNI.TG_DBG_SS_DATA_RDBK_TG_DBG_SS_DATA_RDBK_OFFSET

        return ['%20s' % (ltoa(FIELD_TG_DBG_SS_DATA_RDBK)[-4:])]

################################################################################
#
class TG_DBG_SW_CFG:

    @staticmethod
    def description():
        return ['%10s%9s' % ('TG_SW_TIM', 'TG_SW_PW'),'%10s%9s' % ('---------', '--------')]

    @staticmethod
    def decode(TG_DBG_SW_CFG):

        FIELD_TG_SW_TIM = (TG_DBG_SW_CFG & DMD.DPIN96_OMNI.TG_DBG_SW_CFG_TG_SW_TIM) >> DMD.DPIN96_OMNI.TG_DBG_SW_CFG_TG_SW_TIM_OFFSET
        FIELD_TG_SW_PW = (TG_DBG_SW_CFG & DMD.DPIN96_OMNI.TG_DBG_SW_CFG_TG_SW_PW) >> DMD.DPIN96_OMNI.TG_DBG_SW_CFG_TG_SW_PW_OFFSET

        return ['%10s%9s' % (ltoa(FIELD_TG_SW_TIM)[-1:],ltoa(FIELD_TG_SW_PW)[-1:])]

################################################################################
#
class TG_DBG_SW_MX:

    @staticmethod
    def description():
        return ['%13s' % ('TG_DBG_SW_MX',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_DBG_SW_MX):

        FIELD_TG_DBG_SW_MX = (TG_DBG_SW_MX & DMD.DPIN96_OMNI.TG_DBG_SW_MX_TG_DBG_SW_MX) >> DMD.DPIN96_OMNI.TG_DBG_SW_MX_TG_DBG_SW_MX_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_DBG_SW_MX)[-1:])]

################################################################################
#
class TG_DFLT_PER_VAL:

    @staticmethod
    def description():
        return ['%16s' % ('TG_DFLT_PER_VAL',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_DFLT_PER_VAL):

        FIELD_TG_DFLT_PER_VAL = (TG_DFLT_PER_VAL & DMD.DPIN96_OMNI.TG_DFLT_PER_VAL_TG_DFLT_PER_VAL) >> DMD.DPIN96_OMNI.TG_DFLT_PER_VAL_TG_DFLT_PER_VAL_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_DFLT_PER_VAL)[-6:])]

################################################################################
#
class TG_D_DRV_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_D_DRV_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_D_DRV_CAL):

        FIELD_TG_D_DRV_CAL = (TG_D_DRV_CAL & DMD.DPIN96_OMNI.TG_D_DRV_CAL_TG_D_DRV_CAL) >> DMD.DPIN96_OMNI.TG_D_DRV_CAL_TG_D_DRV_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_D_DRV_CAL)[-2:])]

################################################################################
#
class TG_D_DRV_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_D_DRV_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_D_DRV_VRN_CAL_RAM):

        FIELD_TG_D_DRV_VRN_CAL_RAM = (TG_D_DRV_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_D_DRV_VRN_CAL_RAM_TG_D_DRV_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_D_DRV_VRN_CAL_RAM_TG_D_DRV_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_D_DRV_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_D_DRV_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_D_DRV_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_D_DRV_VRN_CFG):

        FIELD_TG_D_DRV_VRN_CFG = (TG_D_DRV_VRN_CFG & DMD.DPIN96_OMNI.TG_D_DRV_VRN_CFG_TG_D_DRV_VRN_CFG) >> DMD.DPIN96_OMNI.TG_D_DRV_VRN_CFG_TG_D_DRV_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_D_DRV_VRN_CFG)[-1:])]

################################################################################
#
class TG_D_EXP_CAL:

    @staticmethod
    def description():
        return ['%13s' % ('TG_D_EXP_CAL',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_D_EXP_CAL):

        FIELD_TG_D_EXP_CAL = (TG_D_EXP_CAL & DMD.DPIN96_OMNI.TG_D_EXP_CAL_TG_D_EXP_CAL) >> DMD.DPIN96_OMNI.TG_D_EXP_CAL_TG_D_EXP_CAL_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_D_EXP_CAL)[-2:])]

################################################################################
#
class TG_D_EXP_VRN_CAL_RAM:

    @staticmethod
    def description():
        return ['%21s' % ('TG_D_EXP_VRN_CAL_RAM',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(TG_D_EXP_VRN_CAL_RAM):

        FIELD_TG_D_EXP_VRN_CAL_RAM = (TG_D_EXP_VRN_CAL_RAM & DMD.DPIN96_OMNI.TG_D_EXP_VRN_CAL_RAM_TG_D_EXP_VRN_CAL_RAM) >> DMD.DPIN96_OMNI.TG_D_EXP_VRN_CAL_RAM_TG_D_EXP_VRN_CAL_RAM_OFFSET

        return ['%21s' % (ltoa(FIELD_TG_D_EXP_VRN_CAL_RAM)[-3:])]

################################################################################
#
class TG_D_EXP_VRN_CFG:

    @staticmethod
    def description():
        return ['%17s' % ('TG_D_EXP_VRN_CFG',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(TG_D_EXP_VRN_CFG):

        FIELD_TG_D_EXP_VRN_CFG = (TG_D_EXP_VRN_CFG & DMD.DPIN96_OMNI.TG_D_EXP_VRN_CFG_TG_D_EXP_VRN_CFG) >> DMD.DPIN96_OMNI.TG_D_EXP_VRN_CFG_TG_D_EXP_VRN_CFG_OFFSET

        return ['%17s' % (ltoa(FIELD_TG_D_EXP_VRN_CFG)[-1:])]

################################################################################
#
class TG_D_FF_DRV_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_D_FF_DRV_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_D_FF_DRV_DAT):

        FIELD_TG_D_FF_DRV_DAT = (TG_D_FF_DRV_DAT & DMD.DPIN96_OMNI.TG_D_FF_DRV_DAT_TG_D_FF_DRV_DAT) >> DMD.DPIN96_OMNI.TG_D_FF_DRV_DAT_TG_D_FF_DRV_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_D_FF_DRV_DAT)[-1:])]

################################################################################
#
class TG_D_FF_DRV_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_D_FF_DRV_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_D_FF_DRV_VRN):

        FIELD_TG_D_FF_DRV_VRN = (TG_D_FF_DRV_VRN & DMD.DPIN96_OMNI.TG_D_FF_DRV_VRN_TG_D_FF_DRV_VRN) >> DMD.DPIN96_OMNI.TG_D_FF_DRV_VRN_TG_D_FF_DRV_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_D_FF_DRV_VRN)[-2:])]

################################################################################
#
class TG_D_FF_EXP_DAT:

    @staticmethod
    def description():
        return ['%16s' % ('TG_D_FF_EXP_DAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_D_FF_EXP_DAT):

        FIELD_TG_D_FF_EXP_DAT = (TG_D_FF_EXP_DAT & DMD.DPIN96_OMNI.TG_D_FF_EXP_DAT_TG_D_FF_EXP_DAT) >> DMD.DPIN96_OMNI.TG_D_FF_EXP_DAT_TG_D_FF_EXP_DAT_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_D_FF_EXP_DAT)[-2:])]

################################################################################
#
class TG_D_FF_EXP_VRN:

    @staticmethod
    def description():
        return ['%16s' % ('TG_D_FF_EXP_VRN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_D_FF_EXP_VRN):

        FIELD_TG_D_FF_EXP_VRN = (TG_D_FF_EXP_VRN & DMD.DPIN96_OMNI.TG_D_FF_EXP_VRN_TG_D_FF_EXP_VRN) >> DMD.DPIN96_OMNI.TG_D_FF_EXP_VRN_TG_D_FF_EXP_VRN_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_D_FF_EXP_VRN)[-2:])]

################################################################################
#
class TG_D_FF_STB:

    @staticmethod
    def description():
        return ['%12s' % ('TG_D_FF_STB',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_D_FF_STB):

        FIELD_TG_D_FF_STB = (TG_D_FF_STB & DMD.DPIN96_OMNI.TG_D_FF_STB_TG_D_FF_STB) >> DMD.DPIN96_OMNI.TG_D_FF_STB_TG_D_FF_STB_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_D_FF_STB)[-2:])]

################################################################################
#
class TG_D_FP_STB_RD:

    @staticmethod
    def description():
        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % ('TG_D_FP_LO_COMP_DAT', 'TG_D_FP_HI_COMP_DAT', 'TG_D_FP_LO_COMP_EXP', 'TG_D_FP_HI_COMP_EXP', 'TG_D_FP_LO_COMP_GLIT', 'TG_D_FP_HI_COMP_GLIT', 'TG_D_FP_IGNF', 'TG_D_FP_FRC_FAIL'),'%20s%20s%20s%20s%21s%21s%13s%17s' % ('-------------------', '-------------------', '-------------------', '-------------------', '--------------------', '--------------------', '------------', '----------------')]

    @staticmethod
    def decode(TG_D_FP_STB_RD):

        FIELD_TG_D_FP_LO_COMP_DAT = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_LO_COMP_DAT) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_LO_COMP_DAT_OFFSET
        FIELD_TG_D_FP_HI_COMP_DAT = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_HI_COMP_DAT) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_HI_COMP_DAT_OFFSET
        FIELD_TG_D_FP_LO_COMP_EXP = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_LO_COMP_EXP) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_LO_COMP_EXP_OFFSET
        FIELD_TG_D_FP_HI_COMP_EXP = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_HI_COMP_EXP) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_HI_COMP_EXP_OFFSET
        FIELD_TG_D_FP_LO_COMP_GLIT = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_LO_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_LO_COMP_GLIT_OFFSET
        FIELD_TG_D_FP_HI_COMP_GLIT = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_HI_COMP_GLIT) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_HI_COMP_GLIT_OFFSET
        FIELD_TG_D_FP_IGNF = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_IGNF) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_IGNF_OFFSET
        FIELD_TG_D_FP_FRC_FAIL = (TG_D_FP_STB_RD & DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_FRC_FAIL) >> DMD.DPIN96_OMNI.TG_D_FP_STB_RD_TG_D_FP_FRC_FAIL_OFFSET

        return ['%20s%20s%20s%20s%21s%21s%13s%17s' % (ltoa(FIELD_TG_D_FP_LO_COMP_DAT)[-1:],ltoa(FIELD_TG_D_FP_HI_COMP_DAT)[-1:],ltoa(FIELD_TG_D_FP_LO_COMP_EXP)[-1:],ltoa(FIELD_TG_D_FP_HI_COMP_EXP)[-1:],ltoa(FIELD_TG_D_FP_LO_COMP_GLIT)[-1:],ltoa(FIELD_TG_D_FP_HI_COMP_GLIT)[-1:],ltoa(FIELD_TG_D_FP_IGNF)[-1:],ltoa(FIELD_TG_D_FP_FRC_FAIL)[-1:])]

################################################################################
#
class TG_EDGES_DIS:

    @staticmethod
    def description():
        return ['%13s' % ('TG_EDGES_DIS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(TG_EDGES_DIS):

        FIELD_TG_EDGES_DIS = (TG_EDGES_DIS & DMD.DPIN96_OMNI.TG_EDGES_DIS_TG_EDGES_DIS) >> DMD.DPIN96_OMNI.TG_EDGES_DIS_TG_EDGES_DIS_OFFSET

        return ['%13s' % (ltoa(FIELD_TG_EDGES_DIS)[-1:])]

################################################################################
#
class TG_EVEN_ODD_CH_MX_MOD:

    @staticmethod
    def description():
        return ['%16s%17s%16s%17s%18s' % ('TG_DRV_MX_IN_EN', 'TG_DRV_MX_OUT_EN', 'TG_EXP_MX_IN_EN', 'TG_EXP_MX_OUT_EN', 'TG_DRV_TO_PAD_DIS'),'%16s%17s%16s%17s%18s' % ('---------------', '----------------', '---------------', '----------------', '-----------------')]

    @staticmethod
    def decode(TG_EVEN_ODD_CH_MX_MOD):

        FIELD_TG_DRV_MX_IN_EN = (TG_EVEN_ODD_CH_MX_MOD & DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_DRV_MX_IN_EN) >> DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_DRV_MX_IN_EN_OFFSET
        FIELD_TG_DRV_MX_OUT_EN = (TG_EVEN_ODD_CH_MX_MOD & DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_DRV_MX_OUT_EN) >> DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_DRV_MX_OUT_EN_OFFSET
        FIELD_TG_EXP_MX_IN_EN = (TG_EVEN_ODD_CH_MX_MOD & DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_EXP_MX_IN_EN) >> DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_EXP_MX_IN_EN_OFFSET
        FIELD_TG_EXP_MX_OUT_EN = (TG_EVEN_ODD_CH_MX_MOD & DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_EXP_MX_OUT_EN) >> DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_EXP_MX_OUT_EN_OFFSET
        FIELD_TG_DRV_TO_PAD_DIS = (TG_EVEN_ODD_CH_MX_MOD & DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_DRV_TO_PAD_DIS) >> DMD.DPIN96_OMNI.TG_EVEN_ODD_CH_MX_MOD_TG_DRV_TO_PAD_DIS_OFFSET

        return ['%16s%17s%16s%17s%18s' % (ltoa(FIELD_TG_DRV_MX_IN_EN)[-1:],ltoa(FIELD_TG_DRV_MX_OUT_EN)[-1:],ltoa(FIELD_TG_EXP_MX_IN_EN)[-1:],ltoa(FIELD_TG_EXP_MX_OUT_EN)[-1:],ltoa(FIELD_TG_DRV_TO_PAD_DIS)[-1:])]

################################################################################
#
class TG_FAIL_MX_PF:

    @staticmethod
    def description():
        return ['%14s' % ('TG_FAIL_MX_PF',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_FAIL_MX_PF):

        FIELD_TG_FAIL_MX_PF = (TG_FAIL_MX_PF & DMD.DPIN96_OMNI.TG_FAIL_MX_PF_TG_FAIL_MX_PF) >> DMD.DPIN96_OMNI.TG_FAIL_MX_PF_TG_FAIL_MX_PF_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_FAIL_MX_PF)[-1:])]

################################################################################
#
class TG_FMT_DRV_DD:

    @staticmethod
    def description():
        return ['%14s' % ('TG_FMT_DRV_DD',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_FMT_DRV_DD):

        FIELD_TG_FMT_DRV_DD = (TG_FMT_DRV_DD & DMD.DPIN96_OMNI.TG_FMT_DRV_DD_TG_FMT_DRV_DD) >> DMD.DPIN96_OMNI.TG_FMT_DRV_DD_TG_FMT_DRV_DD_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_FMT_DRV_DD)[-1:])]

################################################################################
#
class TG_FMT_DRV_HIZ:

    @staticmethod
    def description():
        return ['%15s' % ('TG_FMT_DRV_HIZ',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_FMT_DRV_HIZ):

        FIELD_TG_FMT_DRV_HIZ = (TG_FMT_DRV_HIZ & DMD.DPIN96_OMNI.TG_FMT_DRV_HIZ_TG_FMT_DRV_HIZ) >> DMD.DPIN96_OMNI.TG_FMT_DRV_HIZ_TG_FMT_DRV_HIZ_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_FMT_DRV_HIZ)[-1:])]

################################################################################
#
class TG_FMT_DRV_MISC:

    @staticmethod
    def description():
        return ['%16s' % ('TG_FMT_DRV_MISC',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_FMT_DRV_MISC):

        FIELD_TG_FMT_DRV_MISC = (TG_FMT_DRV_MISC & DMD.DPIN96_OMNI.TG_FMT_DRV_MISC_TG_FMT_DRV_MISC) >> DMD.DPIN96_OMNI.TG_FMT_DRV_MISC_TG_FMT_DRV_MISC_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_FMT_DRV_MISC)[-1:])]

################################################################################
#
class TG_FMT_EXP_HIZ:

    @staticmethod
    def description():
        return ['%15s' % ('TG_FMT_EXP_HIZ',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_FMT_EXP_HIZ):

        FIELD_TG_FMT_EXP_HIZ = (TG_FMT_EXP_HIZ & DMD.DPIN96_OMNI.TG_FMT_EXP_HIZ_TG_FMT_EXP_HIZ) >> DMD.DPIN96_OMNI.TG_FMT_EXP_HIZ_TG_FMT_EXP_HIZ_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_FMT_EXP_HIZ)[-1:])]

################################################################################
#
class TG_FMT_EXP_WIND:

    @staticmethod
    def description():
        return ['%20s%20s%17s' % ('TG_FMT_WIND_HI_COMP', 'TG_FMT_WIND_LO_COMP', 'TG_FMT_WIND_OPEN'),'%20s%20s%17s' % ('-------------------', '-------------------', '----------------')]

    @staticmethod
    def decode(TG_FMT_EXP_WIND):

        FIELD_TG_FMT_WIND_HI_COMP = (TG_FMT_EXP_WIND & DMD.DPIN96_OMNI.TG_FMT_EXP_WIND_TG_FMT_WIND_HI_COMP) >> DMD.DPIN96_OMNI.TG_FMT_EXP_WIND_TG_FMT_WIND_HI_COMP_OFFSET
        FIELD_TG_FMT_WIND_LO_COMP = (TG_FMT_EXP_WIND & DMD.DPIN96_OMNI.TG_FMT_EXP_WIND_TG_FMT_WIND_LO_COMP) >> DMD.DPIN96_OMNI.TG_FMT_EXP_WIND_TG_FMT_WIND_LO_COMP_OFFSET
        FIELD_TG_FMT_WIND_OPEN = (TG_FMT_EXP_WIND & DMD.DPIN96_OMNI.TG_FMT_EXP_WIND_TG_FMT_WIND_OPEN) >> DMD.DPIN96_OMNI.TG_FMT_EXP_WIND_TG_FMT_WIND_OPEN_OFFSET

        return ['%20s%20s%17s' % (ltoa(FIELD_TG_FMT_WIND_HI_COMP)[-1:],ltoa(FIELD_TG_FMT_WIND_LO_COMP)[-1:],ltoa(FIELD_TG_FMT_WIND_OPEN)[-1:])]

################################################################################
#
class TG_FMT_FAIL_MOD:

    @staticmethod
    def description():
        return ['%14s%14s%14s%14s' % ('TG_A_FAIL_MOD', 'TG_B_FAIL_MOD', 'TG_C_FAIL_MOD', 'TG_D_FAIL_MOD'),'%14s%14s%14s%14s' % ('-------------', '-------------', '-------------', '-------------')]

    @staticmethod
    def decode(TG_FMT_FAIL_MOD):

        FIELD_TG_A_FAIL_MOD = (TG_FMT_FAIL_MOD & DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_A_FAIL_MOD) >> DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_A_FAIL_MOD_OFFSET
        FIELD_TG_B_FAIL_MOD = (TG_FMT_FAIL_MOD & DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_B_FAIL_MOD) >> DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_B_FAIL_MOD_OFFSET
        FIELD_TG_C_FAIL_MOD = (TG_FMT_FAIL_MOD & DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_C_FAIL_MOD) >> DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_C_FAIL_MOD_OFFSET
        FIELD_TG_D_FAIL_MOD = (TG_FMT_FAIL_MOD & DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_D_FAIL_MOD) >> DMD.DPIN96_OMNI.TG_FMT_FAIL_MOD_TG_D_FAIL_MOD_OFFSET

        return ['%14s%14s%14s%14s' % (ltoa(FIELD_TG_A_FAIL_MOD)[-1:],ltoa(FIELD_TG_B_FAIL_MOD)[-1:],ltoa(FIELD_TG_C_FAIL_MOD)[-1:],ltoa(FIELD_TG_D_FAIL_MOD)[-1:])]

################################################################################
#
class TG_FMT_HIZ_MOD:

    @staticmethod
    def description():
        return ['%15s' % ('TG_FMT_HIZ_MOD',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_FMT_HIZ_MOD):

        FIELD_TG_FMT_HIZ_MOD = (TG_FMT_HIZ_MOD & DMD.DPIN96_OMNI.TG_FMT_HIZ_MOD_TG_FMT_HIZ_MOD) >> DMD.DPIN96_OMNI.TG_FMT_HIZ_MOD_TG_FMT_HIZ_MOD_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_FMT_HIZ_MOD)[-1:])]

################################################################################
#
class TG_FMT_LOG_RAM0:

    @staticmethod
    def description():
        return ['%11s%15s%12s%16s%11s%15s%10s%14s%10s' % ('TG_FMT_DRV', 'TG_FMT_INV_DRV', 'TG_FMT_MISC', 'TG_FMT_INV_MISC', 'TG_FMT_HIZ', 'TG_FMT_INV_HIZ', 'TG_FMT_HI', 'TG_FMT_INV_HI', 'TG_FMT_LO'),'%11s%15s%12s%16s%11s%15s%10s%14s%10s' % ('----------', '--------------', '-----------', '---------------', '----------', '--------------', '---------', '-------------', '---------')]

    @staticmethod
    def decode(TG_FMT_LOG_RAM0):

        FIELD_TG_FMT_DRV = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_DRV) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_DRV_OFFSET
        FIELD_TG_FMT_INV_DRV = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_DRV) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_DRV_OFFSET
        FIELD_TG_FMT_MISC = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_MISC) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_MISC_OFFSET
        FIELD_TG_FMT_INV_MISC = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_MISC) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_MISC_OFFSET
        FIELD_TG_FMT_HIZ = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_HIZ) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_HIZ_OFFSET
        FIELD_TG_FMT_INV_HIZ = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_HIZ) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_HIZ_OFFSET
        FIELD_TG_FMT_HI = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_HI) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_HI_OFFSET
        FIELD_TG_FMT_INV_HI = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_HI) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_INV_HI_OFFSET
        FIELD_TG_FMT_LO = (TG_FMT_LOG_RAM0 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_LO) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM0_TG_FMT_LO_OFFSET

        return ['%11s%15s%12s%16s%11s%15s%10s%14s%10s' % (ltoa(FIELD_TG_FMT_DRV)[-1:],ltoa(FIELD_TG_FMT_INV_DRV)[-1:],ltoa(FIELD_TG_FMT_MISC)[-1:],ltoa(FIELD_TG_FMT_INV_MISC)[-1:],ltoa(FIELD_TG_FMT_HIZ)[-1:],ltoa(FIELD_TG_FMT_INV_HIZ)[-1:],ltoa(FIELD_TG_FMT_HI)[-1:],ltoa(FIELD_TG_FMT_INV_HI)[-1:],ltoa(FIELD_TG_FMT_LO)[-1:])]

################################################################################
#
class TG_FMT_LOG_RAM1:

    @staticmethod
    def description():
        return ['%14s%10s%14s%11s%15s%12s%16s%12s%16s%11s%15s%11s%15s%15s' % ('TG_FMT_INV_LO', 'TG_FMT_OP', 'TG_FMT_INV_OP', 'TG_FMT_CLO', 'TG_FMT_INV_CLO', 'TG_FMT_FAIL', 'TG_FMT_INV_FAIL', 'TG_FMT_IGNF', 'TG_FMT_INV_IGNF', 'TG_FMT_CAL', 'TG_FMT_INV_CAL', 'TG_FMT_FMX', 'TG_FMT_INV_FMX', 'TG_FMT_DRV_EXP'),'%14s%10s%14s%11s%15s%12s%16s%12s%16s%11s%15s%11s%15s%15s' % ('-------------', '---------', '-------------', '----------', '--------------', '-----------', '---------------', '-----------', '---------------', '----------', '--------------', '----------', '--------------', '--------------')]

    @staticmethod
    def decode(TG_FMT_LOG_RAM1):

        FIELD_TG_FMT_INV_LO = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_LO) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_LO_OFFSET
        FIELD_TG_FMT_OP = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_OP) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_OP_OFFSET
        FIELD_TG_FMT_INV_OP = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_OP) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_OP_OFFSET
        FIELD_TG_FMT_CLO = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_CLO) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_CLO_OFFSET
        FIELD_TG_FMT_INV_CLO = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_CLO) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_CLO_OFFSET
        FIELD_TG_FMT_FAIL = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_FAIL) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_FAIL_OFFSET
        FIELD_TG_FMT_INV_FAIL = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_FAIL) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_FAIL_OFFSET
        FIELD_TG_FMT_IGNF = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_IGNF) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_IGNF_OFFSET
        FIELD_TG_FMT_INV_IGNF = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_IGNF) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_IGNF_OFFSET
        FIELD_TG_FMT_CAL = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_CAL) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_CAL_OFFSET
        FIELD_TG_FMT_INV_CAL = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_CAL) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_CAL_OFFSET
        FIELD_TG_FMT_FMX = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_FMX) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_FMX_OFFSET
        FIELD_TG_FMT_INV_FMX = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_FMX) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_INV_FMX_OFFSET
        FIELD_TG_FMT_DRV_EXP = (TG_FMT_LOG_RAM1 & DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_DRV_EXP) >> DMD.DPIN96_OMNI.TG_FMT_LOG_RAM1_TG_FMT_DRV_EXP_OFFSET

        return ['%14s%10s%14s%11s%15s%12s%16s%12s%16s%11s%15s%11s%15s%15s' % (ltoa(FIELD_TG_FMT_INV_LO)[-1:],ltoa(FIELD_TG_FMT_OP)[-1:],ltoa(FIELD_TG_FMT_INV_OP)[-1:],ltoa(FIELD_TG_FMT_CLO)[-1:],ltoa(FIELD_TG_FMT_INV_CLO)[-1:],ltoa(FIELD_TG_FMT_FAIL)[-1:],ltoa(FIELD_TG_FMT_INV_FAIL)[-1:],ltoa(FIELD_TG_FMT_IGNF)[-1:],ltoa(FIELD_TG_FMT_INV_IGNF)[-1:],ltoa(FIELD_TG_FMT_CAL)[-1:],ltoa(FIELD_TG_FMT_INV_CAL)[-1:],ltoa(FIELD_TG_FMT_FMX)[-1:],ltoa(FIELD_TG_FMT_INV_FMX)[-1:],ltoa(FIELD_TG_FMT_DRV_EXP)[-1:])]

################################################################################
#
class TG_FMT_RST_EN:

    @staticmethod
    def description():
        return ['%14s%19s%16s%19s%16s' % ('TG_FMT_RST_DD', 'TG_FMT_RST_HIZ_DRV', 'TG_FMT_RST_MISC', 'TG_FMT_RST_HIZ_EXP', 'TG_FMT_RST_WIND'),'%14s%19s%16s%19s%16s' % ('-------------', '------------------', '---------------', '------------------', '---------------')]

    @staticmethod
    def decode(TG_FMT_RST_EN):

        FIELD_TG_FMT_RST_DD = (TG_FMT_RST_EN & DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_DD) >> DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_DD_OFFSET
        FIELD_TG_FMT_RST_HIZ_DRV = (TG_FMT_RST_EN & DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_HIZ_DRV) >> DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_HIZ_DRV_OFFSET
        FIELD_TG_FMT_RST_MISC = (TG_FMT_RST_EN & DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_MISC) >> DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_MISC_OFFSET
        FIELD_TG_FMT_RST_HIZ_EXP = (TG_FMT_RST_EN & DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_HIZ_EXP) >> DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_HIZ_EXP_OFFSET
        FIELD_TG_FMT_RST_WIND = (TG_FMT_RST_EN & DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_WIND) >> DMD.DPIN96_OMNI.TG_FMT_RST_EN_TG_FMT_RST_WIND_OFFSET

        return ['%14s%19s%16s%19s%16s' % (ltoa(FIELD_TG_FMT_RST_DD)[-1:],ltoa(FIELD_TG_FMT_RST_HIZ_DRV)[-1:],ltoa(FIELD_TG_FMT_RST_MISC)[-1:],ltoa(FIELD_TG_FMT_RST_HIZ_EXP)[-1:],ltoa(FIELD_TG_FMT_RST_WIND)[-1:])]

################################################################################
#
class TG_FP_ACCU_FAIL:

    @staticmethod
    def description():
        return ['%16s' % ('TG_FP_ACCU_FAIL',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_FP_ACCU_FAIL):

        FIELD_TG_FP_ACCU_FAIL = (TG_FP_ACCU_FAIL & DMD.DPIN96_OMNI.TG_FP_ACCU_FAIL_TG_FP_ACCU_FAIL) >> DMD.DPIN96_OMNI.TG_FP_ACCU_FAIL_TG_FP_ACCU_FAIL_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_FP_ACCU_FAIL)[-1:])]

################################################################################
#
class TG_FP_FC_A:

    @staticmethod
    def description():
        return ['%8s%13s' % ('TG_FC_A', 'TG_FC_A_OVER'),'%8s%13s' % ('-------', '------------')]

    @staticmethod
    def decode(TG_FP_FC_A):

        FIELD_TG_FC_A = (TG_FP_FC_A & DMD.DPIN96_OMNI.TG_FP_FC_A_TG_FC_A) >> DMD.DPIN96_OMNI.TG_FP_FC_A_TG_FC_A_OFFSET
        FIELD_TG_FC_A_OVER = (TG_FP_FC_A & DMD.DPIN96_OMNI.TG_FP_FC_A_TG_FC_A_OVER) >> DMD.DPIN96_OMNI.TG_FP_FC_A_TG_FC_A_OVER_OFFSET

        return ['%8s%13s' % (ltoa(FIELD_TG_FC_A)[-4:],ltoa(FIELD_TG_FC_A_OVER)[-1:])]

################################################################################
#
class TG_FP_FC_B:

    @staticmethod
    def description():
        return ['%8s%13s' % ('TG_FC_B', 'TG_FC_B_OVER'),'%8s%13s' % ('-------', '------------')]

    @staticmethod
    def decode(TG_FP_FC_B):

        FIELD_TG_FC_B = (TG_FP_FC_B & DMD.DPIN96_OMNI.TG_FP_FC_B_TG_FC_B) >> DMD.DPIN96_OMNI.TG_FP_FC_B_TG_FC_B_OFFSET
        FIELD_TG_FC_B_OVER = (TG_FP_FC_B & DMD.DPIN96_OMNI.TG_FP_FC_B_TG_FC_B_OVER) >> DMD.DPIN96_OMNI.TG_FP_FC_B_TG_FC_B_OVER_OFFSET

        return ['%8s%13s' % (ltoa(FIELD_TG_FC_B)[-4:],ltoa(FIELD_TG_FC_B_OVER)[-1:])]

################################################################################
#
class TG_FP_LF_SHFT:

    @staticmethod
    def description():
        return ['%14s' % ('TG_FP_LF_SHFT',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_FP_LF_SHFT):

        FIELD_TG_FP_LF_SHFT = (TG_FP_LF_SHFT & DMD.DPIN96_OMNI.TG_FP_LF_SHFT_TG_FP_LF_SHFT) >> DMD.DPIN96_OMNI.TG_FP_LF_SHFT_TG_FP_LF_SHFT_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_FP_LF_SHFT)[-4:])]

################################################################################
#
class TG_FRC_DFLT_PER:

    @staticmethod
    def description():
        return ['%16s' % ('TG_FRC_DFLT_PER',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(TG_FRC_DFLT_PER):

        FIELD_TG_FRC_DFLT_PER = (TG_FRC_DFLT_PER & DMD.DPIN96_OMNI.TG_FRC_DFLT_PER_TG_FRC_DFLT_PER) >> DMD.DPIN96_OMNI.TG_FRC_DFLT_PER_TG_FRC_DFLT_PER_OFFSET

        return ['%16s' % (ltoa(FIELD_TG_FRC_DFLT_PER)[-1:])]

################################################################################
#
class TG_FS_RAM:

    @staticmethod
    def description():
        return ['%13s%13s%13s%13s' % ('TG_FS_MAIN_A', 'TG_FS_MAIN_B', 'TG_FS_MAIN_C', 'TG_FS_MAIN_D'),'%13s%13s%13s%13s' % ('------------', '------------', '------------', '------------')]

    @staticmethod
    def decode(TG_FS_RAM):

        FIELD_TG_FS_MAIN_A = (TG_FS_RAM & DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_A) >> DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_A_OFFSET
        FIELD_TG_FS_MAIN_B = (TG_FS_RAM & DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_B) >> DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_B_OFFSET
        FIELD_TG_FS_MAIN_C = (TG_FS_RAM & DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_C) >> DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_C_OFFSET
        FIELD_TG_FS_MAIN_D = (TG_FS_RAM & DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_D) >> DMD.DPIN96_OMNI.TG_FS_RAM_TG_FS_MAIN_D_OFFSET

        return ['%13s%13s%13s%13s' % (ltoa(FIELD_TG_FS_MAIN_A)[-2:],ltoa(FIELD_TG_FS_MAIN_B)[-2:],ltoa(FIELD_TG_FS_MAIN_C)[-2:],ltoa(FIELD_TG_FS_MAIN_D)[-2:])]

################################################################################
#
class TG_FS_RAM_A:

    @staticmethod
    def description():
        return ['%9s%9s%9s' % ('TG_FMT_A', 'TG_DIS_A', 'TG_STB_A'),'%9s%9s%9s' % ('--------', '--------', '--------')]

    @staticmethod
    def decode(TG_FS_RAM_A):

        FIELD_TG_FMT_A = (TG_FS_RAM_A & DMD.DPIN96_OMNI.TG_FS_RAM_A_TG_FMT_A) >> DMD.DPIN96_OMNI.TG_FS_RAM_A_TG_FMT_A_OFFSET
        FIELD_TG_DIS_A = (TG_FS_RAM_A & DMD.DPIN96_OMNI.TG_FS_RAM_A_TG_DIS_A) >> DMD.DPIN96_OMNI.TG_FS_RAM_A_TG_DIS_A_OFFSET
        FIELD_TG_STB_A = (TG_FS_RAM_A & DMD.DPIN96_OMNI.TG_FS_RAM_A_TG_STB_A) >> DMD.DPIN96_OMNI.TG_FS_RAM_A_TG_STB_A_OFFSET

        return ['%9s%9s%9s' % (ltoa(FIELD_TG_FMT_A)[-2:],ltoa(FIELD_TG_DIS_A)[-1:],ltoa(FIELD_TG_STB_A)[-1:])]

################################################################################
#
class TG_FS_RAM_B:

    @staticmethod
    def description():
        return ['%9s%9s%9s' % ('TG_FMT_B', 'TG_DIS_B', 'TG_STB_B'),'%9s%9s%9s' % ('--------', '--------', '--------')]

    @staticmethod
    def decode(TG_FS_RAM_B):

        FIELD_TG_FMT_B = (TG_FS_RAM_B & DMD.DPIN96_OMNI.TG_FS_RAM_B_TG_FMT_B) >> DMD.DPIN96_OMNI.TG_FS_RAM_B_TG_FMT_B_OFFSET
        FIELD_TG_DIS_B = (TG_FS_RAM_B & DMD.DPIN96_OMNI.TG_FS_RAM_B_TG_DIS_B) >> DMD.DPIN96_OMNI.TG_FS_RAM_B_TG_DIS_B_OFFSET
        FIELD_TG_STB_B = (TG_FS_RAM_B & DMD.DPIN96_OMNI.TG_FS_RAM_B_TG_STB_B) >> DMD.DPIN96_OMNI.TG_FS_RAM_B_TG_STB_B_OFFSET

        return ['%9s%9s%9s' % (ltoa(FIELD_TG_FMT_B)[-2:],ltoa(FIELD_TG_DIS_B)[-1:],ltoa(FIELD_TG_STB_B)[-1:])]

################################################################################
#
class TG_FS_RAM_C:

    @staticmethod
    def description():
        return ['%9s%9s%9s' % ('TG_FMT_C', 'TG_DIS_C', 'TG_STB_C'),'%9s%9s%9s' % ('--------', '--------', '--------')]

    @staticmethod
    def decode(TG_FS_RAM_C):

        FIELD_TG_FMT_C = (TG_FS_RAM_C & DMD.DPIN96_OMNI.TG_FS_RAM_C_TG_FMT_C) >> DMD.DPIN96_OMNI.TG_FS_RAM_C_TG_FMT_C_OFFSET
        FIELD_TG_DIS_C = (TG_FS_RAM_C & DMD.DPIN96_OMNI.TG_FS_RAM_C_TG_DIS_C) >> DMD.DPIN96_OMNI.TG_FS_RAM_C_TG_DIS_C_OFFSET
        FIELD_TG_STB_C = (TG_FS_RAM_C & DMD.DPIN96_OMNI.TG_FS_RAM_C_TG_STB_C) >> DMD.DPIN96_OMNI.TG_FS_RAM_C_TG_STB_C_OFFSET

        return ['%9s%9s%9s' % (ltoa(FIELD_TG_FMT_C)[-2:],ltoa(FIELD_TG_DIS_C)[-1:],ltoa(FIELD_TG_STB_C)[-1:])]

################################################################################
#
class TG_FS_RAM_D:

    @staticmethod
    def description():
        return ['%9s%9s%9s' % ('TG_FMT_D', 'TG_DIS_D', 'TG_STB_D'),'%9s%9s%9s' % ('--------', '--------', '--------')]

    @staticmethod
    def decode(TG_FS_RAM_D):

        FIELD_TG_FMT_D = (TG_FS_RAM_D & DMD.DPIN96_OMNI.TG_FS_RAM_D_TG_FMT_D) >> DMD.DPIN96_OMNI.TG_FS_RAM_D_TG_FMT_D_OFFSET
        FIELD_TG_DIS_D = (TG_FS_RAM_D & DMD.DPIN96_OMNI.TG_FS_RAM_D_TG_DIS_D) >> DMD.DPIN96_OMNI.TG_FS_RAM_D_TG_DIS_D_OFFSET
        FIELD_TG_STB_D = (TG_FS_RAM_D & DMD.DPIN96_OMNI.TG_FS_RAM_D_TG_STB_D) >> DMD.DPIN96_OMNI.TG_FS_RAM_D_TG_STB_D_OFFSET

        return ['%9s%9s%9s' % (ltoa(FIELD_TG_FMT_D)[-2:],ltoa(FIELD_TG_DIS_D)[-1:],ltoa(FIELD_TG_STB_D)[-1:])]

################################################################################
#
class TG_HST_ADD:

    @staticmethod
    def description():
        return ['%11s' % ('TG_HST_ADD',),'%11s' % ('----------',)]

    @staticmethod
    def decode(TG_HST_ADD):

        FIELD_TG_HST_ADD = (TG_HST_ADD & DMD.DPIN96_OMNI.TG_HST_ADD_TG_HST_ADD) >> DMD.DPIN96_OMNI.TG_HST_ADD_TG_HST_ADD_OFFSET

        return ['%11s' % (ltoa(FIELD_TG_HST_ADD)[-2:])]

################################################################################
#
class TG_HST_MOD:

    @staticmethod
    def description():
        return ['%13s%13s%13s%13s' % ('TG_A_HST_MOD', 'TG_B_HST_MOD', 'TG_C_HST_MOD', 'TG_D_HST_MOD'),'%13s%13s%13s%13s' % ('------------', '------------', '------------', '------------')]

    @staticmethod
    def decode(TG_HST_MOD):

        FIELD_TG_A_HST_MOD = (TG_HST_MOD & DMD.DPIN96_OMNI.TG_HST_MOD_TG_A_HST_MOD) >> DMD.DPIN96_OMNI.TG_HST_MOD_TG_A_HST_MOD_OFFSET
        FIELD_TG_B_HST_MOD = (TG_HST_MOD & DMD.DPIN96_OMNI.TG_HST_MOD_TG_B_HST_MOD) >> DMD.DPIN96_OMNI.TG_HST_MOD_TG_B_HST_MOD_OFFSET
        FIELD_TG_C_HST_MOD = (TG_HST_MOD & DMD.DPIN96_OMNI.TG_HST_MOD_TG_C_HST_MOD) >> DMD.DPIN96_OMNI.TG_HST_MOD_TG_C_HST_MOD_OFFSET
        FIELD_TG_D_HST_MOD = (TG_HST_MOD & DMD.DPIN96_OMNI.TG_HST_MOD_TG_D_HST_MOD) >> DMD.DPIN96_OMNI.TG_HST_MOD_TG_D_HST_MOD_OFFSET

        return ['%13s%13s%13s%13s' % (ltoa(FIELD_TG_A_HST_MOD)[-1:],ltoa(FIELD_TG_B_HST_MOD)[-1:],ltoa(FIELD_TG_C_HST_MOD)[-1:],ltoa(FIELD_TG_D_HST_MOD)[-1:])]

################################################################################
#
class TG_HST_RAM:

    @staticmethod
    def description():
        return ['%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s' % ('TG_A_HST_HI_GLIT', 'TG_A_HST_LO_GLIT', 'TG_A_HST_HI_COMP', 'TG_A_HST_LO_COMP', 'TG_A_HST_FAIL', 'TG_A_HST_STB', 'TG_B_HST_HI_GLIT', 'TG_B_HST_LO_GLIT', 'TG_B_HST_HI_COMP', 'TG_B_HST_LO_COMP', 'TG_B_HST_FAIL', 'TG_B_HST_STB', 'TG_C_HST_HI_GLIT', 'TG_C_HST_LO_GLIT', 'TG_C_HST_HI_COMP', 'TG_C_HST_LO_COMP', 'TG_C_HST_FAIL', 'TG_C_HST_STB', 'TG_D_HST_HI_GLIT', 'TG_D_HST_LO_GLIT', 'TG_D_HST_HI_COMP', 'TG_D_HST_LO_COMP', 'TG_D_HST_FAIL', 'TG_D_HST_STB'),'%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s' % ('----------------', '----------------', '----------------', '----------------', '-------------', '------------', '----------------', '----------------', '----------------', '----------------', '-------------', '------------', '----------------', '----------------', '----------------', '----------------', '-------------', '------------', '----------------', '----------------', '----------------', '----------------', '-------------', '------------')]

    @staticmethod
    def decode(TG_HST_RAM):

        FIELD_TG_A_HST_HI_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_HI_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_HI_GLIT_OFFSET
        FIELD_TG_A_HST_LO_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_LO_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_LO_GLIT_OFFSET
        FIELD_TG_A_HST_HI_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_HI_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_HI_COMP_OFFSET
        FIELD_TG_A_HST_LO_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_LO_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_LO_COMP_OFFSET
        FIELD_TG_A_HST_FAIL = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_FAIL) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_FAIL_OFFSET
        FIELD_TG_A_HST_STB = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_STB) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_A_HST_STB_OFFSET
        FIELD_TG_B_HST_HI_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_HI_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_HI_GLIT_OFFSET
        FIELD_TG_B_HST_LO_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_LO_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_LO_GLIT_OFFSET
        FIELD_TG_B_HST_HI_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_HI_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_HI_COMP_OFFSET
        FIELD_TG_B_HST_LO_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_LO_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_LO_COMP_OFFSET
        FIELD_TG_B_HST_FAIL = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_FAIL) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_FAIL_OFFSET
        FIELD_TG_B_HST_STB = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_STB) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_B_HST_STB_OFFSET
        FIELD_TG_C_HST_HI_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_HI_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_HI_GLIT_OFFSET
        FIELD_TG_C_HST_LO_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_LO_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_LO_GLIT_OFFSET
        FIELD_TG_C_HST_HI_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_HI_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_HI_COMP_OFFSET
        FIELD_TG_C_HST_LO_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_LO_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_LO_COMP_OFFSET
        FIELD_TG_C_HST_FAIL = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_FAIL) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_FAIL_OFFSET
        FIELD_TG_C_HST_STB = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_STB) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_C_HST_STB_OFFSET
        FIELD_TG_D_HST_HI_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_HI_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_HI_GLIT_OFFSET
        FIELD_TG_D_HST_LO_GLIT = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_LO_GLIT) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_LO_GLIT_OFFSET
        FIELD_TG_D_HST_HI_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_HI_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_HI_COMP_OFFSET
        FIELD_TG_D_HST_LO_COMP = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_LO_COMP) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_LO_COMP_OFFSET
        FIELD_TG_D_HST_FAIL = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_FAIL) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_FAIL_OFFSET
        FIELD_TG_D_HST_STB = (TG_HST_RAM & DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_STB) >> DMD.DPIN96_OMNI.TG_HST_RAM_TG_D_HST_STB_OFFSET

        return ['%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s%17s%17s%17s%17s%14s%13s' % (ltoa(FIELD_TG_A_HST_HI_GLIT)[-1:],ltoa(FIELD_TG_A_HST_LO_GLIT)[-1:],ltoa(FIELD_TG_A_HST_HI_COMP)[-1:],ltoa(FIELD_TG_A_HST_LO_COMP)[-1:],ltoa(FIELD_TG_A_HST_FAIL)[-1:],ltoa(FIELD_TG_A_HST_STB)[-1:],ltoa(FIELD_TG_B_HST_HI_GLIT)[-1:],ltoa(FIELD_TG_B_HST_LO_GLIT)[-1:],ltoa(FIELD_TG_B_HST_HI_COMP)[-1:],ltoa(FIELD_TG_B_HST_LO_COMP)[-1:],ltoa(FIELD_TG_B_HST_FAIL)[-1:],ltoa(FIELD_TG_B_HST_STB)[-1:],ltoa(FIELD_TG_C_HST_HI_GLIT)[-1:],ltoa(FIELD_TG_C_HST_LO_GLIT)[-1:],ltoa(FIELD_TG_C_HST_HI_COMP)[-1:],ltoa(FIELD_TG_C_HST_LO_COMP)[-1:],ltoa(FIELD_TG_C_HST_FAIL)[-1:],ltoa(FIELD_TG_C_HST_STB)[-1:],ltoa(FIELD_TG_D_HST_HI_GLIT)[-1:],ltoa(FIELD_TG_D_HST_LO_GLIT)[-1:],ltoa(FIELD_TG_D_HST_HI_COMP)[-1:],ltoa(FIELD_TG_D_HST_LO_COMP)[-1:],ltoa(FIELD_TG_D_HST_FAIL)[-1:],ltoa(FIELD_TG_D_HST_STB)[-1:])]

################################################################################
#
class TG_IN_MX_ADD_M:

    @staticmethod
    def description():
        return ['%15s' % ('TG_IN_MX_ADD_M',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_IN_MX_ADD_M):

        FIELD_TG_IN_MX_ADD_M = (TG_IN_MX_ADD_M & DMD.DPIN96_OMNI.TG_IN_MX_ADD_M_TG_IN_MX_ADD_M) >> DMD.DPIN96_OMNI.TG_IN_MX_ADD_M_TG_IN_MX_ADD_M_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_IN_MX_ADD_M)[-2:])]

################################################################################
#
class TG_IN_MX_ADD_N:

    @staticmethod
    def description():
        return ['%15s' % ('TG_IN_MX_ADD_N',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_IN_MX_ADD_N):

        FIELD_TG_IN_MX_ADD_N = (TG_IN_MX_ADD_N & DMD.DPIN96_OMNI.TG_IN_MX_ADD_N_TG_IN_MX_ADD_N) >> DMD.DPIN96_OMNI.TG_IN_MX_ADD_N_TG_IN_MX_ADD_N_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_IN_MX_ADD_N)[-2:])]

################################################################################
#
class TG_IN_MX_DAT_M:

    @staticmethod
    def description():
        return ['%15s' % ('TG_IN_MX_DAT_M',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_IN_MX_DAT_M):

        FIELD_TG_IN_MX_DAT_M = (TG_IN_MX_DAT_M & DMD.DPIN96_OMNI.TG_IN_MX_DAT_M_TG_IN_MX_DAT_M) >> DMD.DPIN96_OMNI.TG_IN_MX_DAT_M_TG_IN_MX_DAT_M_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_IN_MX_DAT_M)[-2:])]

################################################################################
#
class TG_IN_MX_DAT_N:

    @staticmethod
    def description():
        return ['%15s' % ('TG_IN_MX_DAT_N',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_IN_MX_DAT_N):

        FIELD_TG_IN_MX_DAT_N = (TG_IN_MX_DAT_N & DMD.DPIN96_OMNI.TG_IN_MX_DAT_N_TG_IN_MX_DAT_N) >> DMD.DPIN96_OMNI.TG_IN_MX_DAT_N_TG_IN_MX_DAT_N_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_IN_MX_DAT_N)[-2:])]

################################################################################
#
class TG_IN_MX_DAT_O:

    @staticmethod
    def description():
        return ['%15s' % ('TG_IN_MX_DAT_O',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_IN_MX_DAT_O):

        FIELD_TG_IN_MX_DAT_O = (TG_IN_MX_DAT_O & DMD.DPIN96_OMNI.TG_IN_MX_DAT_O_TG_IN_MX_DAT_O) >> DMD.DPIN96_OMNI.TG_IN_MX_DAT_O_TG_IN_MX_DAT_O_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_IN_MX_DAT_O)[-2:])]

################################################################################
#
class TG_IN_MX_DAT_P:

    @staticmethod
    def description():
        return ['%15s' % ('TG_IN_MX_DAT_P',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_IN_MX_DAT_P):

        FIELD_TG_IN_MX_DAT_P = (TG_IN_MX_DAT_P & DMD.DPIN96_OMNI.TG_IN_MX_DAT_P_TG_IN_MX_DAT_P) >> DMD.DPIN96_OMNI.TG_IN_MX_DAT_P_TG_IN_MX_DAT_P_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_IN_MX_DAT_P)[-2:])]

################################################################################
#
class TG_LATE_FF_RAM:

    @staticmethod
    def description():
        return ['%15s' % ('TG_LATE_FF_RAM',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_LATE_FF_RAM):

        FIELD_TG_LATE_FF_RAM = (TG_LATE_FF_RAM & DMD.DPIN96_OMNI.TG_LATE_FF_RAM_TG_LATE_FF_RAM) >> DMD.DPIN96_OMNI.TG_LATE_FF_RAM_TG_LATE_FF_RAM_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_LATE_FF_RAM)[-6:])]

################################################################################
#
class TG_OUT_MX_A:

    @staticmethod
    def description():
        return ['%12s' % ('TG_OUT_MX_A',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_OUT_MX_A):

        FIELD_TG_OUT_MX_A = (TG_OUT_MX_A & DMD.DPIN96_OMNI.TG_OUT_MX_A_TG_OUT_MX_A) >> DMD.DPIN96_OMNI.TG_OUT_MX_A_TG_OUT_MX_A_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_OUT_MX_A)[-1:])]

################################################################################
#
class TG_OUT_MX_B:

    @staticmethod
    def description():
        return ['%12s' % ('TG_OUT_MX_B',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_OUT_MX_B):

        FIELD_TG_OUT_MX_B = (TG_OUT_MX_B & DMD.DPIN96_OMNI.TG_OUT_MX_B_TG_OUT_MX_B) >> DMD.DPIN96_OMNI.TG_OUT_MX_B_TG_OUT_MX_B_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_OUT_MX_B)[-1:])]

################################################################################
#
class TG_OUT_MX_C:

    @staticmethod
    def description():
        return ['%12s' % ('TG_OUT_MX_C',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_OUT_MX_C):

        FIELD_TG_OUT_MX_C = (TG_OUT_MX_C & DMD.DPIN96_OMNI.TG_OUT_MX_C_TG_OUT_MX_C) >> DMD.DPIN96_OMNI.TG_OUT_MX_C_TG_OUT_MX_C_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_OUT_MX_C)[-1:])]

################################################################################
#
class TG_OUT_MX_D:

    @staticmethod
    def description():
        return ['%12s' % ('TG_OUT_MX_D',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_OUT_MX_D):

        FIELD_TG_OUT_MX_D = (TG_OUT_MX_D & DMD.DPIN96_OMNI.TG_OUT_MX_D_TG_OUT_MX_D) >> DMD.DPIN96_OMNI.TG_OUT_MX_D_TG_OUT_MX_D_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_OUT_MX_D)[-1:])]

################################################################################
#
class TG_PER_EXP_RAM:

    @staticmethod
    def description():
        return ['%15s' % ('TG_PER_EXP_RAM',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_PER_EXP_RAM):

        FIELD_TG_PER_EXP_RAM = (TG_PER_EXP_RAM & DMD.DPIN96_OMNI.TG_PER_EXP_RAM_TG_PER_EXP_RAM) >> DMD.DPIN96_OMNI.TG_PER_EXP_RAM_TG_PER_EXP_RAM_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_PER_EXP_RAM)[-8:])]

################################################################################
#
class TG_PER_RAM:

    @staticmethod
    def description():
        return ['%11s' % ('TG_PER_RAM',),'%11s' % ('----------',)]

    @staticmethod
    def decode(TG_PER_RAM):

        FIELD_TG_PER_RAM = (TG_PER_RAM & DMD.DPIN96_OMNI.TG_PER_RAM_TG_PER_RAM) >> DMD.DPIN96_OMNI.TG_PER_RAM_TG_PER_RAM_OFFSET

        return ['%11s' % (ltoa(FIELD_TG_PER_RAM)[-6:])]

################################################################################
#
class TG_RAM_SPARE0:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE0',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE0):

        FIELD_TG_RAM_SPARE0 = (TG_RAM_SPARE0 & DMD.DPIN96_OMNI.TG_RAM_SPARE0_TG_RAM_SPARE0) >> DMD.DPIN96_OMNI.TG_RAM_SPARE0_TG_RAM_SPARE0_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE0)[-3:])]

################################################################################
#
class TG_RAM_SPARE1:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE1',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE1):

        FIELD_TG_RAM_SPARE1 = (TG_RAM_SPARE1 & DMD.DPIN96_OMNI.TG_RAM_SPARE1_TG_RAM_SPARE1) >> DMD.DPIN96_OMNI.TG_RAM_SPARE1_TG_RAM_SPARE1_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE1)[-2:])]

################################################################################
#
class TG_RAM_SPARE2:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE2',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE2):

        FIELD_TG_RAM_SPARE2 = (TG_RAM_SPARE2 & DMD.DPIN96_OMNI.TG_RAM_SPARE2_TG_RAM_SPARE2) >> DMD.DPIN96_OMNI.TG_RAM_SPARE2_TG_RAM_SPARE2_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE2)[-2:])]

################################################################################
#
class TG_RAM_SPARE3:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE3',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE3):

        FIELD_TG_RAM_SPARE3 = (TG_RAM_SPARE3 & DMD.DPIN96_OMNI.TG_RAM_SPARE3_TG_RAM_SPARE3) >> DMD.DPIN96_OMNI.TG_RAM_SPARE3_TG_RAM_SPARE3_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE3)[-2:])]

################################################################################
#
class TG_RAM_SPARE4:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE4',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE4):

        FIELD_TG_RAM_SPARE4 = (TG_RAM_SPARE4 & DMD.DPIN96_OMNI.TG_RAM_SPARE4_TG_RAM_SPARE4) >> DMD.DPIN96_OMNI.TG_RAM_SPARE4_TG_RAM_SPARE4_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE4)[-2:])]

################################################################################
#
class TG_RAM_SPARE5:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE5',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE5):

        FIELD_TG_RAM_SPARE5 = (TG_RAM_SPARE5 & DMD.DPIN96_OMNI.TG_RAM_SPARE5_TG_RAM_SPARE5) >> DMD.DPIN96_OMNI.TG_RAM_SPARE5_TG_RAM_SPARE5_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE5)[-2:])]

################################################################################
#
class TG_RAM_SPARE6:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE6',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE6):

        FIELD_TG_RAM_SPARE6 = (TG_RAM_SPARE6 & DMD.DPIN96_OMNI.TG_RAM_SPARE6_TG_RAM_SPARE6) >> DMD.DPIN96_OMNI.TG_RAM_SPARE6_TG_RAM_SPARE6_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE6)[-2:])]

################################################################################
#
class TG_RAM_SPARE7:

    @staticmethod
    def description():
        return ['%14s' % ('TG_RAM_SPARE7',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_RAM_SPARE7):

        FIELD_TG_RAM_SPARE7 = (TG_RAM_SPARE7 & DMD.DPIN96_OMNI.TG_RAM_SPARE7_TG_RAM_SPARE7) >> DMD.DPIN96_OMNI.TG_RAM_SPARE7_TG_RAM_SPARE7_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_RAM_SPARE7)[-2:])]

################################################################################
#
class TG_SCF_CMP:

    @staticmethod
    def description():
        return ['%11s' % ('TG_SCF_CMP',),'%11s' % ('----------',)]

    @staticmethod
    def decode(TG_SCF_CMP):

        FIELD_TG_SCF_CMP = (TG_SCF_CMP & DMD.DPIN96_OMNI.TG_SCF_CMP_TG_SCF_CMP) >> DMD.DPIN96_OMNI.TG_SCF_CMP_TG_SCF_CMP_OFFSET

        return ['%11s' % (ltoa(FIELD_TG_SCF_CMP)[-4:])]

################################################################################
#
class TG_SPARE0:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE0',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE0):

        FIELD_TG_SPARE0 = (TG_SPARE0 & DMD.DPIN96_OMNI.TG_SPARE0_TG_SPARE0) >> DMD.DPIN96_OMNI.TG_SPARE0_TG_SPARE0_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE0)[-2:])]

################################################################################
#
class TG_SPARE1:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE1',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE1):

        FIELD_TG_SPARE1 = (TG_SPARE1 & DMD.DPIN96_OMNI.TG_SPARE1_TG_SPARE1) >> DMD.DPIN96_OMNI.TG_SPARE1_TG_SPARE1_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE1)[-2:])]

################################################################################
#
class TG_SPARE2:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE2',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE2):

        FIELD_TG_SPARE2 = (TG_SPARE2 & DMD.DPIN96_OMNI.TG_SPARE2_TG_SPARE2) >> DMD.DPIN96_OMNI.TG_SPARE2_TG_SPARE2_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE2)[-2:])]

################################################################################
#
class TG_SPARE3:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE3',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE3):

        FIELD_TG_SPARE3 = (TG_SPARE3 & DMD.DPIN96_OMNI.TG_SPARE3_TG_SPARE3) >> DMD.DPIN96_OMNI.TG_SPARE3_TG_SPARE3_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE3)[-2:])]

################################################################################
#
class TG_SPARE4:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE4',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE4):

        FIELD_TG_SPARE4 = (TG_SPARE4 & DMD.DPIN96_OMNI.TG_SPARE4_TG_SPARE4) >> DMD.DPIN96_OMNI.TG_SPARE4_TG_SPARE4_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE4)[-2:])]

################################################################################
#
class TG_SPARE5:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE5',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE5):

        FIELD_TG_SPARE5 = (TG_SPARE5 & DMD.DPIN96_OMNI.TG_SPARE5_TG_SPARE5) >> DMD.DPIN96_OMNI.TG_SPARE5_TG_SPARE5_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE5)[-2:])]

################################################################################
#
class TG_SPARE6:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE6',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE6):

        FIELD_TG_SPARE6 = (TG_SPARE6 & DMD.DPIN96_OMNI.TG_SPARE6_TG_SPARE6) >> DMD.DPIN96_OMNI.TG_SPARE6_TG_SPARE6_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE6)[-2:])]

################################################################################
#
class TG_SPARE7:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE7',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE7):

        FIELD_TG_SPARE7 = (TG_SPARE7 & DMD.DPIN96_OMNI.TG_SPARE7_TG_SPARE7) >> DMD.DPIN96_OMNI.TG_SPARE7_TG_SPARE7_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE7)[-2:])]

################################################################################
#
class TG_SPARE8:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE8',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE8):

        FIELD_TG_SPARE8 = (TG_SPARE8 & DMD.DPIN96_OMNI.TG_SPARE8_TG_SPARE8) >> DMD.DPIN96_OMNI.TG_SPARE8_TG_SPARE8_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE8)[-2:])]

################################################################################
#
class TG_SPARE9:

    @staticmethod
    def description():
        return ['%10s' % ('TG_SPARE9',),'%10s' % ('---------',)]

    @staticmethod
    def decode(TG_SPARE9):

        FIELD_TG_SPARE9 = (TG_SPARE9 & DMD.DPIN96_OMNI.TG_SPARE9_TG_SPARE9) >> DMD.DPIN96_OMNI.TG_SPARE9_TG_SPARE9_OFFSET

        return ['%10s' % (ltoa(FIELD_TG_SPARE9)[-2:])]

################################################################################
#
class TG_SS_RAM:

    @staticmethod
    def description():
        return ['%7s%7s' % ('TG_SS0', 'TG_SS1'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(TG_SS_RAM):

        FIELD_TG_SS0 = (TG_SS_RAM & DMD.DPIN96_OMNI.TG_SS_RAM_TG_SS0) >> DMD.DPIN96_OMNI.TG_SS_RAM_TG_SS0_OFFSET
        FIELD_TG_SS1 = (TG_SS_RAM & DMD.DPIN96_OMNI.TG_SS_RAM_TG_SS1) >> DMD.DPIN96_OMNI.TG_SS_RAM_TG_SS1_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_TG_SS0)[-1:],ltoa(FIELD_TG_SS1)[-1:])]

################################################################################
#
class TG_STRT_PER:

    @staticmethod
    def description():
        return ['%12s' % ('TG_STRT_PER',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_STRT_PER):

        FIELD_TG_STRT_PER = (TG_STRT_PER & DMD.DPIN96_OMNI.TG_STRT_PER_TG_STRT_PER) >> DMD.DPIN96_OMNI.TG_STRT_PER_TG_STRT_PER_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_STRT_PER)[-1:])]

################################################################################
#
class TG_SW_CLK_SRC:

    @staticmethod
    def description():
        return ['%14s' % ('TG_SW_CLK_SRC',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(TG_SW_CLK_SRC):

        FIELD_TG_SW_CLK_SRC = (TG_SW_CLK_SRC & DMD.DPIN96_OMNI.TG_SW_CLK_SRC_TG_SW_CLK_SRC) >> DMD.DPIN96_OMNI.TG_SW_CLK_SRC_TG_SW_CLK_SRC_OFFSET

        return ['%14s' % (ltoa(FIELD_TG_SW_CLK_SRC)[-1:])]

################################################################################
#
class TG_TS_RAM_A:

    @staticmethod
    def description():
        return ['%12s' % ('TG_TS_RAM_A',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_TS_RAM_A):

        FIELD_TG_TS_RAM_A = (TG_TS_RAM_A & DMD.DPIN96_OMNI.TG_TS_RAM_A_TG_TS_RAM_A) >> DMD.DPIN96_OMNI.TG_TS_RAM_A_TG_TS_RAM_A_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_TS_RAM_A)[-6:])]

################################################################################
#
class TG_TS_RAM_B:

    @staticmethod
    def description():
        return ['%12s' % ('TG_TS_RAM_B',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_TS_RAM_B):

        FIELD_TG_TS_RAM_B = (TG_TS_RAM_B & DMD.DPIN96_OMNI.TG_TS_RAM_B_TG_TS_RAM_B) >> DMD.DPIN96_OMNI.TG_TS_RAM_B_TG_TS_RAM_B_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_TS_RAM_B)[-6:])]

################################################################################
#
class TG_TS_RAM_C:

    @staticmethod
    def description():
        return ['%12s' % ('TG_TS_RAM_C',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_TS_RAM_C):

        FIELD_TG_TS_RAM_C = (TG_TS_RAM_C & DMD.DPIN96_OMNI.TG_TS_RAM_C_TG_TS_RAM_C) >> DMD.DPIN96_OMNI.TG_TS_RAM_C_TG_TS_RAM_C_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_TS_RAM_C)[-6:])]

################################################################################
#
class TG_TS_RAM_D:

    @staticmethod
    def description():
        return ['%12s' % ('TG_TS_RAM_D',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(TG_TS_RAM_D):

        FIELD_TG_TS_RAM_D = (TG_TS_RAM_D & DMD.DPIN96_OMNI.TG_TS_RAM_D_TG_TS_RAM_D) >> DMD.DPIN96_OMNI.TG_TS_RAM_D_TG_TS_RAM_D_OFFSET

        return ['%12s' % (ltoa(FIELD_TG_TS_RAM_D)[-6:])]

################################################################################
#
class TG_VRN_SDB_MOD:

    @staticmethod
    def description():
        return ['%15s' % ('TG_VRN_SDB_MOD',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(TG_VRN_SDB_MOD):

        FIELD_TG_VRN_SDB_MOD = (TG_VRN_SDB_MOD & DMD.DPIN96_OMNI.TG_VRN_SDB_MOD_TG_VRN_SDB_MOD) >> DMD.DPIN96_OMNI.TG_VRN_SDB_MOD_TG_VRN_SDB_MOD_OFFSET

        return ['%15s' % (ltoa(FIELD_TG_VRN_SDB_MOD)[-1:])]

################################################################################
#
class VGEN_FRAME:

    @staticmethod
    def description():
        return ['%11s' % ('VGEN_FRAME',),'%11s' % ('----------',)]

    @staticmethod
    def decode(VGEN_FRAME):

        FIELD_VGEN_FRAME = (VGEN_FRAME & DMD.DPIN96_VMC_32MEG.VGEN_FRAME_VGEN_FRAME) >> DMD.DPIN96_VMC_32MEG.VGEN_FRAME_VGEN_FRAME_OFFSET

        return ['%11s' % (ltoa(FIELD_VGEN_FRAME)[-4:])]

################################################################################
#
class VMC_CAPTURE_COUNT:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_CAPTURE_COUNT',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_CAPTURE_COUNT):

        FIELD_VMC_CAPTURE_COUNT = (VMC_CAPTURE_COUNT & DMD.DPIN96_VMC.VMC_CAPTURE_COUNT_VMC_CAPTURE_COUNT) >> DMD.DPIN96_VMC.VMC_CAPTURE_COUNT_VMC_CAPTURE_COUNT_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_CAPTURE_COUNT)[-7:])]

################################################################################
#
class VMC_CAPTURE_COUNT_DC:

    @staticmethod
    def description():
        return ['%21s' % ('VMC_CAPTURE_COUNT_DC',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(VMC_CAPTURE_COUNT_DC):

        FIELD_VMC_CAPTURE_COUNT_DC = (VMC_CAPTURE_COUNT_DC & DMD.DPIN96_VMC.VMC_CAPTURE_COUNT_DC_VMC_CAPTURE_COUNT_DC) >> DMD.DPIN96_VMC.VMC_CAPTURE_COUNT_DC_VMC_CAPTURE_COUNT_DC_OFFSET

        return ['%21s' % (ltoa(FIELD_VMC_CAPTURE_COUNT_DC)[-7:])]

################################################################################
#
class VMC_CAPTURE_COUNT_FC:

    @staticmethod
    def description():
        return ['%21s' % ('VMC_CAPTURE_COUNT_FC',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(VMC_CAPTURE_COUNT_FC):

        FIELD_VMC_CAPTURE_COUNT_FC = (VMC_CAPTURE_COUNT_FC & DMD.DPIN96_VMC.VMC_CAPTURE_COUNT_FC_VMC_CAPTURE_COUNT_FC) >> DMD.DPIN96_VMC.VMC_CAPTURE_COUNT_FC_VMC_CAPTURE_COUNT_FC_OFFSET

        return ['%21s' % (ltoa(FIELD_VMC_CAPTURE_COUNT_FC)[-7:])]

################################################################################
#
class VMC_CGEN_ARM_ADDR:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_CGEN_ARM_ADDR',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_CGEN_ARM_ADDR):

        FIELD_VMC_CGEN_ARM_ADDR = (VMC_CGEN_ARM_ADDR & DMD.DPIN96_VMC.VMC_CGEN_ARM_ADDR_VMC_CGEN_ARM_ADDR) >> DMD.DPIN96_VMC.VMC_CGEN_ARM_ADDR_VMC_CGEN_ARM_ADDR_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_CGEN_ARM_ADDR)[-7:])]

################################################################################
#
class VMC_CGEN_CAPTURE_LENGTH:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_CGEN_CAPTURE_LENGTH',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_CGEN_CAPTURE_LENGTH):

        FIELD_VMC_CGEN_CAPTURE_LENGTH = (VMC_CGEN_CAPTURE_LENGTH & DMD.DPIN96_VMC.VMC_CGEN_CAPTURE_LENGTH_VMC_CGEN_CAPTURE_LENGTH) >> DMD.DPIN96_VMC.VMC_CGEN_CAPTURE_LENGTH_VMC_CGEN_CAPTURE_LENGTH_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_CGEN_CAPTURE_LENGTH)[-7:])]

################################################################################
#
class VMC_CGEN_CSR:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_CGEN_CSR',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_CGEN_CSR):

        FIELD_VMC_CGEN_CSR = (VMC_CGEN_CSR & DMD.DPIN96_VMC.VMC_CGEN_CSR_VMC_CGEN_CSR) >> DMD.DPIN96_VMC.VMC_CGEN_CSR_VMC_CGEN_CSR_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_CGEN_CSR)[-5:])]

################################################################################
#
class VMC_CGEN_CYCLE_COUNT:

    @staticmethod
    def description():
        return ['%21s' % ('VMC_CGEN_CYCLE_COUNT',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(VMC_CGEN_CYCLE_COUNT):

        FIELD_VMC_CGEN_CYCLE_COUNT = (VMC_CGEN_CYCLE_COUNT & DMD.DPIN96_VMC.VMC_CGEN_CYCLE_COUNT_VMC_CGEN_CYCLE_COUNT) >> DMD.DPIN96_VMC.VMC_CGEN_CYCLE_COUNT_VMC_CGEN_CYCLE_COUNT_OFFSET

        return ['%21s' % (ltoa(FIELD_VMC_CGEN_CYCLE_COUNT)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_CAPTURE_ADDR:

    @staticmethod
    def description():
        return ['%26s' % ('VMC_CGEN_DBG_CAPTURE_ADDR',),'%26s' % ('-------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_CAPTURE_ADDR):

        FIELD_VMC_CGEN_DBG_CAPTURE_ADDR = (VMC_CGEN_DBG_CAPTURE_ADDR & DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_ADDR_VMC_CGEN_DBG_CAPTURE_ADDR) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_ADDR_VMC_CGEN_DBG_CAPTURE_ADDR_OFFSET

        return ['%26s' % (ltoa(FIELD_VMC_CGEN_DBG_CAPTURE_ADDR)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_CAPTURE_CRC32_HI:

    @staticmethod
    def description():
        return ['%30s' % ('VMC_CGEN_DBG_CAPTURE_CRC32_HI',),'%30s' % ('-----------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_CAPTURE_CRC32_HI):

        FIELD_VMC_CGEN_DBG_CAPTURE_CRC32_HI = (VMC_CGEN_DBG_CAPTURE_CRC32_HI & DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_CRC32_HI_VMC_CGEN_DBG_CAPTURE_CRC32_HI) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_CRC32_HI_VMC_CGEN_DBG_CAPTURE_CRC32_HI_OFFSET

        return ['%30s' % (ltoa(FIELD_VMC_CGEN_DBG_CAPTURE_CRC32_HI)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_CAPTURE_CRC32_LO:

    @staticmethod
    def description():
        return ['%30s' % ('VMC_CGEN_DBG_CAPTURE_CRC32_LO',),'%30s' % ('-----------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_CAPTURE_CRC32_LO):

        FIELD_VMC_CGEN_DBG_CAPTURE_CRC32_LO = (VMC_CGEN_DBG_CAPTURE_CRC32_LO & DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_CRC32_LO_VMC_CGEN_DBG_CAPTURE_CRC32_LO) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_CRC32_LO_VMC_CGEN_DBG_CAPTURE_CRC32_LO_OFFSET

        return ['%30s' % (ltoa(FIELD_VMC_CGEN_DBG_CAPTURE_CRC32_LO)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_CAPTURE_DATA0:

    @staticmethod
    def description():
        return ['%27s' % ('VMC_CGEN_DBG_CAPTURE_DATA0',),'%27s' % ('--------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_CAPTURE_DATA0):

        FIELD_VMC_CGEN_DBG_CAPTURE_DATA0 = (VMC_CGEN_DBG_CAPTURE_DATA0 & DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_DATA0_VMC_CGEN_DBG_CAPTURE_DATA0) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_DATA0_VMC_CGEN_DBG_CAPTURE_DATA0_OFFSET

        return ['%27s' % (ltoa(FIELD_VMC_CGEN_DBG_CAPTURE_DATA0)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_CAPTURE_DATA1:

    @staticmethod
    def description():
        return ['%27s' % ('VMC_CGEN_DBG_CAPTURE_DATA1',),'%27s' % ('--------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_CAPTURE_DATA1):

        FIELD_VMC_CGEN_DBG_CAPTURE_DATA1 = (VMC_CGEN_DBG_CAPTURE_DATA1 & DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_DATA1_VMC_CGEN_DBG_CAPTURE_DATA1) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_CAPTURE_DATA1_VMC_CGEN_DBG_CAPTURE_DATA1_OFFSET

        return ['%27s' % (ltoa(FIELD_VMC_CGEN_DBG_CAPTURE_DATA1)[-4:])]

################################################################################
#
class VMC_CGEN_DBG_CONTEXT_DATA0:

    @staticmethod
    def description():
        return ['%27s' % ('VMC_CGEN_DBG_CONTEXT_DATA0',),'%27s' % ('--------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_CONTEXT_DATA0):

        FIELD_VMC_CGEN_DBG_CONTEXT_DATA0 = (VMC_CGEN_DBG_CONTEXT_DATA0 & DMD.DPIN96_VMC.VMC_CGEN_DBG_CONTEXT_DATA0_VMC_CGEN_DBG_CONTEXT_DATA0) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_CONTEXT_DATA0_VMC_CGEN_DBG_CONTEXT_DATA0_OFFSET

        return ['%27s' % (ltoa(FIELD_VMC_CGEN_DBG_CONTEXT_DATA0)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_CONTEXT_DATA1:

    @staticmethod
    def description():
        return ['%27s' % ('VMC_CGEN_DBG_CONTEXT_DATA1',),'%27s' % ('--------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_CONTEXT_DATA1):

        FIELD_VMC_CGEN_DBG_CONTEXT_DATA1 = (VMC_CGEN_DBG_CONTEXT_DATA1 & DMD.DPIN96_VMC.VMC_CGEN_DBG_CONTEXT_DATA1_VMC_CGEN_DBG_CONTEXT_DATA1) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_CONTEXT_DATA1_VMC_CGEN_DBG_CONTEXT_DATA1_OFFSET

        return ['%27s' % (ltoa(FIELD_VMC_CGEN_DBG_CONTEXT_DATA1)[-4:])]

################################################################################
#
class VMC_CGEN_DBG_STORE_DATA0:

    @staticmethod
    def description():
        return ['%25s' % ('VMC_CGEN_DBG_STORE_DATA0',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_STORE_DATA0):

        FIELD_VMC_CGEN_DBG_STORE_DATA0 = (VMC_CGEN_DBG_STORE_DATA0 & DMD.DPIN96_VMC.VMC_CGEN_DBG_STORE_DATA0_VMC_CGEN_DBG_STORE_DATA0) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_STORE_DATA0_VMC_CGEN_DBG_STORE_DATA0_OFFSET

        return ['%25s' % (ltoa(FIELD_VMC_CGEN_DBG_STORE_DATA0)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_STORE_DATA1:

    @staticmethod
    def description():
        return ['%25s' % ('VMC_CGEN_DBG_STORE_DATA1',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_STORE_DATA1):

        FIELD_VMC_CGEN_DBG_STORE_DATA1 = (VMC_CGEN_DBG_STORE_DATA1 & DMD.DPIN96_VMC.VMC_CGEN_DBG_STORE_DATA1_VMC_CGEN_DBG_STORE_DATA1) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_STORE_DATA1_VMC_CGEN_DBG_STORE_DATA1_OFFSET

        return ['%25s' % (ltoa(FIELD_VMC_CGEN_DBG_STORE_DATA1)[-8:])]

################################################################################
#
class VMC_CGEN_DBG_STORE_DATA2:

    @staticmethod
    def description():
        return ['%25s' % ('VMC_CGEN_DBG_STORE_DATA2',),'%25s' % ('------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DBG_STORE_DATA2):

        FIELD_VMC_CGEN_DBG_STORE_DATA2 = (VMC_CGEN_DBG_STORE_DATA2 & DMD.DPIN96_VMC.VMC_CGEN_DBG_STORE_DATA2_VMC_CGEN_DBG_STORE_DATA2) >> DMD.DPIN96_VMC.VMC_CGEN_DBG_STORE_DATA2_VMC_CGEN_DBG_STORE_DATA2_OFFSET

        return ['%25s' % (ltoa(FIELD_VMC_CGEN_DBG_STORE_DATA2)[-8:])]

################################################################################
#
class VMC_CGEN_DES0:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_CGEN_DES0',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES0):

        FIELD_VMC_CGEN_DES0 = (VMC_CGEN_DES0 & DMD.DPIN96_VMC.VMC_CGEN_DES0_VMC_CGEN_DES0) >> DMD.DPIN96_VMC.VMC_CGEN_DES0_VMC_CGEN_DES0_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_CGEN_DES0)[-8:])]

################################################################################
#
class VMC_CGEN_DES0_COUNT:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_CGEN_DES0_COUNT',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES0_COUNT):

        FIELD_VMC_CGEN_DES0_COUNT = (VMC_CGEN_DES0_COUNT & DMD.DPIN96_VMC.VMC_CGEN_DES0_COUNT_VMC_CGEN_DES0_COUNT) >> DMD.DPIN96_VMC.VMC_CGEN_DES0_COUNT_VMC_CGEN_DES0_COUNT_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_CGEN_DES0_COUNT)[-8:])]

################################################################################
#
class VMC_CGEN_DES1:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_CGEN_DES1',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES1):

        FIELD_VMC_CGEN_DES1 = (VMC_CGEN_DES1 & DMD.DPIN96_VMC.VMC_CGEN_DES1_VMC_CGEN_DES1) >> DMD.DPIN96_VMC.VMC_CGEN_DES1_VMC_CGEN_DES1_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_CGEN_DES1)[-8:])]

################################################################################
#
class VMC_CGEN_DES1_COUNT:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_CGEN_DES1_COUNT',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES1_COUNT):

        FIELD_VMC_CGEN_DES1_COUNT = (VMC_CGEN_DES1_COUNT & DMD.DPIN96_VMC.VMC_CGEN_DES1_COUNT_VMC_CGEN_DES1_COUNT) >> DMD.DPIN96_VMC.VMC_CGEN_DES1_COUNT_VMC_CGEN_DES1_COUNT_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_CGEN_DES1_COUNT)[-8:])]

################################################################################
#
class VMC_CGEN_DES2:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_CGEN_DES2',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES2):

        FIELD_VMC_CGEN_DES2 = (VMC_CGEN_DES2 & DMD.DPIN96_VMC.VMC_CGEN_DES2_VMC_CGEN_DES2) >> DMD.DPIN96_VMC.VMC_CGEN_DES2_VMC_CGEN_DES2_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_CGEN_DES2)[-8:])]

################################################################################
#
class VMC_CGEN_DES2_COUNT:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_CGEN_DES2_COUNT',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES2_COUNT):

        FIELD_VMC_CGEN_DES2_COUNT = (VMC_CGEN_DES2_COUNT & DMD.DPIN96_VMC.VMC_CGEN_DES2_COUNT_VMC_CGEN_DES2_COUNT) >> DMD.DPIN96_VMC.VMC_CGEN_DES2_COUNT_VMC_CGEN_DES2_COUNT_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_CGEN_DES2_COUNT)[-8:])]

################################################################################
#
class VMC_CGEN_DES3:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_CGEN_DES3',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES3):

        FIELD_VMC_CGEN_DES3 = (VMC_CGEN_DES3 & DMD.DPIN96_VMC.VMC_CGEN_DES3_VMC_CGEN_DES3) >> DMD.DPIN96_VMC.VMC_CGEN_DES3_VMC_CGEN_DES3_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_CGEN_DES3)[-8:])]

################################################################################
#
class VMC_CGEN_DES3_COUNT:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_CGEN_DES3_COUNT',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES3_COUNT):

        FIELD_VMC_CGEN_DES3_COUNT = (VMC_CGEN_DES3_COUNT & DMD.DPIN96_VMC.VMC_CGEN_DES3_COUNT_VMC_CGEN_DES3_COUNT) >> DMD.DPIN96_VMC.VMC_CGEN_DES3_COUNT_VMC_CGEN_DES3_COUNT_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_CGEN_DES3_COUNT)[-8:])]

################################################################################
#
class VMC_CGEN_DES_COUNT:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_CGEN_DES_COUNT',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES_COUNT):

        FIELD_VMC_CGEN_DES_COUNT = (VMC_CGEN_DES_COUNT & DMD.DPIN96_VMC.VMC_CGEN_DES_COUNT_VMC_CGEN_DES_COUNT) >> DMD.DPIN96_VMC.VMC_CGEN_DES_COUNT_VMC_CGEN_DES_COUNT_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_CGEN_DES_COUNT)[-8:])]

################################################################################
#
class VMC_CGEN_DES_CSR:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_CGEN_DES_CSR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES_CSR):

        FIELD_VMC_CGEN_DES_CSR = (VMC_CGEN_DES_CSR & DMD.DPIN96_VMC.VMC_CGEN_DES_CSR_VMC_CGEN_DES_CSR) >> DMD.DPIN96_VMC.VMC_CGEN_DES_CSR_VMC_CGEN_DES_CSR_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_CGEN_DES_CSR)[-8:])]

################################################################################
#
class VMC_CGEN_DES_SEQNUM:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_CGEN_DES_SEQNUM',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_CGEN_DES_SEQNUM):

        FIELD_VMC_CGEN_DES_SEQNUM = (VMC_CGEN_DES_SEQNUM & DMD.DPIN96_VMC.VMC_CGEN_DES_SEQNUM_VMC_CGEN_DES_SEQNUM) >> DMD.DPIN96_VMC.VMC_CGEN_DES_SEQNUM_VMC_CGEN_DES_SEQNUM_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_CGEN_DES_SEQNUM)[-8:])]

################################################################################
#
class VMC_CGEN_INPUT_FILTER_CSR:

    @staticmethod
    def description():
        return ['%26s' % ('VMC_CGEN_INPUT_FILTER_CSR',),'%26s' % ('-------------------------',)]

    @staticmethod
    def decode(VMC_CGEN_INPUT_FILTER_CSR):

        FIELD_VMC_CGEN_INPUT_FILTER_CSR = (VMC_CGEN_INPUT_FILTER_CSR & DMD.DPIN96_VMC.VMC_CGEN_INPUT_FILTER_CSR_VMC_CGEN_INPUT_FILTER_CSR) >> DMD.DPIN96_VMC.VMC_CGEN_INPUT_FILTER_CSR_VMC_CGEN_INPUT_FILTER_CSR_OFFSET

        return ['%26s' % (ltoa(FIELD_VMC_CGEN_INPUT_FILTER_CSR)[-7:])]

################################################################################
#
class VMC_CGEN_TRIGGER_COUNT:

    @staticmethod
    def description():
        return ['%23s' % ('VMC_CGEN_TRIGGER_COUNT',),'%23s' % ('----------------------',)]

    @staticmethod
    def decode(VMC_CGEN_TRIGGER_COUNT):

        FIELD_VMC_CGEN_TRIGGER_COUNT = (VMC_CGEN_TRIGGER_COUNT & DMD.DPIN96_VMC.VMC_CGEN_TRIGGER_COUNT_VMC_CGEN_TRIGGER_COUNT) >> DMD.DPIN96_VMC.VMC_CGEN_TRIGGER_COUNT_VMC_CGEN_TRIGGER_COUNT_OFFSET

        return ['%23s' % (ltoa(FIELD_VMC_CGEN_TRIGGER_COUNT)[-8:])]

################################################################################
#
class VMC_CLC_AUTO_INC:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_CLC_AUTO_INC',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_CLC_AUTO_INC):

        FIELD_VMC_CLC_AUTO_INC = (VMC_CLC_AUTO_INC & DMD.DPIN96_VMC.VMC_CLC_AUTO_INC_VMC_CLC_AUTO_INC) >> DMD.DPIN96_VMC.VMC_CLC_AUTO_INC_VMC_CLC_AUTO_INC_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_CLC_AUTO_INC)[-2:])]

################################################################################
#
class VMC_CLC_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CLC_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CLC_CSR):

        FIELD_VMC_CLC_CSR = (VMC_CLC_CSR & DMD.DPIN96_VMC.VMC_CLC_CSR_VMC_CLC_CSR) >> DMD.DPIN96_VMC.VMC_CLC_CSR_VMC_CLC_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CLC_CSR)[-8:])]

################################################################################
#
class VMC_CLC_DIRECT_ACCESS:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_CLC_DIRECT_ACCESS',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_CLC_DIRECT_ACCESS):

        FIELD_VMC_CLC_DIRECT_ACCESS = (VMC_CLC_DIRECT_ACCESS & DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_VMC_CLC_DIRECT_ACCESS) >> DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_VMC_CLC_DIRECT_ACCESS_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_CLC_DIRECT_ACCESS)[-8:])]

################################################################################
#
class VMC_CLC_DIRECT_ACCESS_0:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_CLC_DIRECT_ACCESS_0',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_CLC_DIRECT_ACCESS_0):

        FIELD_VMC_CLC_DIRECT_ACCESS_0 = (VMC_CLC_DIRECT_ACCESS_0 & DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS_0) >> DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_0_VMC_CLC_DIRECT_ACCESS_0_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_CLC_DIRECT_ACCESS_0)[-8:])]

################################################################################
#
class VMC_CLC_DIRECT_ACCESS_1:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_CLC_DIRECT_ACCESS_1',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_CLC_DIRECT_ACCESS_1):

        FIELD_VMC_CLC_DIRECT_ACCESS_1 = (VMC_CLC_DIRECT_ACCESS_1 & DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS_1) >> DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_1_VMC_CLC_DIRECT_ACCESS_1_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_CLC_DIRECT_ACCESS_1)[-8:])]

################################################################################
#
class VMC_CLC_DIRECT_ACCESS_2:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_CLC_DIRECT_ACCESS_2',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_CLC_DIRECT_ACCESS_2):

        FIELD_VMC_CLC_DIRECT_ACCESS_2 = (VMC_CLC_DIRECT_ACCESS_2 & DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_2_VMC_CLC_DIRECT_ACCESS_2) >> DMD.DPIN96_VMC.VMC_CLC_DIRECT_ACCESS_2_VMC_CLC_DIRECT_ACCESS_2_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_CLC_DIRECT_ACCESS_2)[-8:])]

################################################################################
#
class VMC_CLC_PTR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CLC_PTR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CLC_PTR):

        FIELD_VMC_CLC_PTR = (VMC_CLC_PTR & DMD.DPIN96_VMC.VMC_CLC_PTR_VMC_CLC_PTR) >> DMD.DPIN96_VMC.VMC_CLC_PTR_VMC_CLC_PTR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CLC_PTR)[-7:])]

################################################################################
#
class VMC_CMM_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CMM_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CMM_CSR):

        FIELD_VMC_CMM_CSR = (VMC_CMM_CSR & DMD.DPIN96_VMC_32MEG.VMC_CMM_CSR_VMC_CMM_CSR) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_CSR_VMC_CMM_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CMM_CSR)[-8:])]

################################################################################
#
class VMC_CMM_DA:

    @staticmethod
    def description():
        return ['%11s' % ('VMC_CMM_DA',),'%11s' % ('----------',)]

    @staticmethod
    def decode(VMC_CMM_DA):

        FIELD_VMC_CMM_DA = (VMC_CMM_DA & DMD.DPIN96_VMC_32MEG.VMC_CMM_DA_VMC_CMM_DA) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_DA_VMC_CMM_DA_OFFSET

        return ['%11s' % (ltoa(FIELD_VMC_CMM_DA)[-8:])]

################################################################################
#
class VMC_CMM_DA0:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CMM_DA0',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CMM_DA0):

        FIELD_VMC_CMM_DA0 = (VMC_CMM_DA0 & DMD.DPIN96_VMC_32MEG.VMC_CMM_DA0_VMC_CMM_DA0) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_DA0_VMC_CMM_DA0_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CMM_DA0)[-8:])]

################################################################################
#
class VMC_CMM_DA1:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CMM_DA1',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CMM_DA1):

        FIELD_VMC_CMM_DA1 = (VMC_CMM_DA1 & DMD.DPIN96_VMC_32MEG.VMC_CMM_DA1_VMC_CMM_DA1) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_DA1_VMC_CMM_DA1_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CMM_DA1)[-8:])]

################################################################################
#
class VMC_CMM_DA2:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CMM_DA2',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CMM_DA2):

        FIELD_VMC_CMM_DA2 = (VMC_CMM_DA2 & DMD.DPIN96_VMC_32MEG.VMC_CMM_DA2_VMC_CMM_DA2) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_DA2_VMC_CMM_DA2_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CMM_DA2)[-8:])]

################################################################################
#
class VMC_CMM_ERR_ADDR:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_CMM_ERR_ADDR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_CMM_ERR_ADDR):

        FIELD_VMC_CMM_ERR_ADDR = (VMC_CMM_ERR_ADDR & DMD.DPIN96_VMC_32MEG.VMC_CMM_ERR_ADDR_VMC_CMM_ERR_ADDR) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_ERR_ADDR_VMC_CMM_ERR_ADDR_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_CMM_ERR_ADDR)[-7:])]

################################################################################
#
class VMC_CMM_EXP:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CMM_EXP',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CMM_EXP):

        FIELD_VMC_CMM_EXP = (VMC_CMM_EXP & DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP_VMC_CMM_EXP) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP_VMC_CMM_EXP_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CMM_EXP)[-8:])]

################################################################################
#
class VMC_CMM_EXP0:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_CMM_EXP0',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_CMM_EXP0):

        FIELD_VMC_CMM_EXP0 = (VMC_CMM_EXP0 & DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP0_VMC_CMM_EXP0) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP0_VMC_CMM_EXP0_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_CMM_EXP0)[-8:])]

################################################################################
#
class VMC_CMM_EXP1:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_CMM_EXP1',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_CMM_EXP1):

        FIELD_VMC_CMM_EXP1 = (VMC_CMM_EXP1 & DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP1_VMC_CMM_EXP1) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP1_VMC_CMM_EXP1_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_CMM_EXP1)[-8:])]

################################################################################
#
class VMC_CMM_EXP2:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_CMM_EXP2',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_CMM_EXP2):

        FIELD_VMC_CMM_EXP2 = (VMC_CMM_EXP2 & DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP2_VMC_CMM_EXP2) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_EXP2_VMC_CMM_EXP2_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_CMM_EXP2)[-8:])]

################################################################################
#
class VMC_CMM_MEM_ERR_CNT:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_CMM_MEM_ERR_CNT',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_CMM_MEM_ERR_CNT):

        FIELD_VMC_CMM_MEM_ERR_CNT = (VMC_CMM_MEM_ERR_CNT & DMD.DPIN96_VMC_32MEG.VMC_CMM_MEM_ERR_CNT_VMC_CMM_MEM_ERR_CNT) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_MEM_ERR_CNT_VMC_CMM_MEM_ERR_CNT_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_CMM_MEM_ERR_CNT)[-7:])]

################################################################################
#
class VMC_CMM_MSK:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CMM_MSK',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CMM_MSK):

        FIELD_VMC_CMM_MSK = (VMC_CMM_MSK & DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK_VMC_CMM_MSK) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK_VMC_CMM_MSK_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CMM_MSK)[-8:])]

################################################################################
#
class VMC_CMM_MSK0:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_CMM_MSK0',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_CMM_MSK0):

        FIELD_VMC_CMM_MSK0 = (VMC_CMM_MSK0 & DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK0_VMC_CMM_MSK0) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK0_VMC_CMM_MSK0_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_CMM_MSK0)[-8:])]

################################################################################
#
class VMC_CMM_MSK1:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_CMM_MSK1',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_CMM_MSK1):

        FIELD_VMC_CMM_MSK1 = (VMC_CMM_MSK1 & DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK1_VMC_CMM_MSK1) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK1_VMC_CMM_MSK1_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_CMM_MSK1)[-8:])]

################################################################################
#
class VMC_CMM_MSK2:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_CMM_MSK2',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_CMM_MSK2):

        FIELD_VMC_CMM_MSK2 = (VMC_CMM_MSK2 & DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK2_VMC_CMM_MSK2) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_MSK2_VMC_CMM_MSK2_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_CMM_MSK2)[-8:])]

################################################################################
#
class VMC_CMM_START_PTR:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_CMM_START_PTR',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_CMM_START_PTR):

        FIELD_VMC_CMM_START_PTR = (VMC_CMM_START_PTR & DMD.DPIN96_VMC_32MEG.VMC_CMM_START_PTR_VMC_CMM_START_PTR) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_START_PTR_VMC_CMM_START_PTR_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_CMM_START_PTR)[-7:])]

################################################################################
#
class VMC_CMM_STOP_PTR:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_CMM_STOP_PTR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_CMM_STOP_PTR):

        FIELD_VMC_CMM_STOP_PTR = (VMC_CMM_STOP_PTR & DMD.DPIN96_VMC_32MEG.VMC_CMM_STOP_PTR_VMC_CMM_STOP_PTR) >> DMD.DPIN96_VMC_32MEG.VMC_CMM_STOP_PTR_VMC_CMM_STOP_PTR_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_CMM_STOP_PTR)[-7:])]

################################################################################
#
class VMC_CSC_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CSC_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CSC_CSR):

        FIELD_VMC_CSC_CSR = (VMC_CSC_CSR & DMD.DPIN96_VMC.VMC_CSC_CSR_VMC_CSC_CSR) >> DMD.DPIN96_VMC.VMC_CSC_CSR_VMC_CSC_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CSC_CSR)[-7:])]

################################################################################
#
class VMC_CSC_PTR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_CSC_PTR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_CSC_PTR):

        FIELD_VMC_CSC_PTR = (VMC_CSC_PTR & DMD.DPIN96_VMC.VMC_CSC_PTR_VMC_CSC_PTR) >> DMD.DPIN96_VMC.VMC_CSC_PTR_VMC_CSC_PTR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_CSC_PTR)[-7:])]

################################################################################
#
class VMC_DCM_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_DCM_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_DCM_CSR):

        FIELD_VMC_DCM_CSR = (VMC_DCM_CSR & DMD.DPIN96_VMC.VMC_DCM_CSR_VMC_DCM_CSR) >> DMD.DPIN96_VMC.VMC_DCM_CSR_VMC_DCM_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_DCM_CSR)[-8:])]

################################################################################
#
class VMC_DCM_DES_FILTER:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_DCM_DES_FILTER',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_DCM_DES_FILTER):

        FIELD_VMC_DCM_DES_FILTER = (VMC_DCM_DES_FILTER & DMD.DPIN96_VMC.VMC_DCM_DES_FILTER_VMC_DCM_DES_FILTER) >> DMD.DPIN96_VMC.VMC_DCM_DES_FILTER_VMC_DCM_DES_FILTER_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_DCM_DES_FILTER)[-8:])]

################################################################################
#
class VMC_DCM_DES_SEQNUM:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_DCM_DES_SEQNUM',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_DCM_DES_SEQNUM):

        FIELD_VMC_DCM_DES_SEQNUM = (VMC_DCM_DES_SEQNUM & DMD.DPIN96_VMC.VMC_DCM_DES_SEQNUM_VMC_DCM_DES_SEQNUM) >> DMD.DPIN96_VMC.VMC_DCM_DES_SEQNUM_VMC_DCM_DES_SEQNUM_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_DCM_DES_SEQNUM)[-8:])]

################################################################################
#
class VMC_DCM_HIT_COUNT:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_DCM_HIT_COUNT',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_DCM_HIT_COUNT):

        FIELD_VMC_DCM_HIT_COUNT = (VMC_DCM_HIT_COUNT & DMD.DPIN96_VMC.VMC_DCM_HIT_COUNT_VMC_DCM_HIT_COUNT) >> DMD.DPIN96_VMC.VMC_DCM_HIT_COUNT_VMC_DCM_HIT_COUNT_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_DCM_HIT_COUNT)[-7:])]

################################################################################
#
class VMC_DCM_RANGE_START:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_DCM_RANGE_START',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_DCM_RANGE_START):

        FIELD_VMC_DCM_RANGE_START = (VMC_DCM_RANGE_START & DMD.DPIN96_VMC.VMC_DCM_RANGE_START_VMC_DCM_RANGE_START) >> DMD.DPIN96_VMC.VMC_DCM_RANGE_START_VMC_DCM_RANGE_START_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_DCM_RANGE_START)[-7:])]

################################################################################
#
class VMC_DCM_RANGE_STOP:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_DCM_RANGE_STOP',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_DCM_RANGE_STOP):

        FIELD_VMC_DCM_RANGE_STOP = (VMC_DCM_RANGE_STOP & DMD.DPIN96_VMC.VMC_DCM_RANGE_STOP_VMC_DCM_RANGE_STOP) >> DMD.DPIN96_VMC.VMC_DCM_RANGE_STOP_VMC_DCM_RANGE_STOP_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_DCM_RANGE_STOP)[-7:])]

################################################################################
#
class VMC_FCC_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_FCC_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_FCC_CSR):

        FIELD_VMC_FCC_CSR = (VMC_FCC_CSR & DMD.DPIN96_VMC_32MEG.VMC_FCC_CSR_VMC_FCC_CSR) >> DMD.DPIN96_VMC_32MEG.VMC_FCC_CSR_VMC_FCC_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_FCC_CSR)[-3:])]

################################################################################
#
class VMC_FCC_IFC:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_FCC_IFC',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_FCC_IFC):

        FIELD_VMC_FCC_IFC = (VMC_FCC_IFC & DMD.DPIN96_VMC_32MEG.VMC_FCC_IFC_VMC_FCC_IFC) >> DMD.DPIN96_VMC_32MEG.VMC_FCC_IFC_VMC_FCC_IFC_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_FCC_IFC)[-8:])]

################################################################################
#
class VMC_FCC_TRC:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_FCC_TRC',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_FCC_TRC):

        FIELD_VMC_FCC_TRC = (VMC_FCC_TRC & DMD.DPIN96_VMC_32MEG.VMC_FCC_TRC_VMC_FCC_TRC) >> DMD.DPIN96_VMC_32MEG.VMC_FCC_TRC_VMC_FCC_TRC_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_FCC_TRC)[-8:])]

################################################################################
#
class VMC_FCC_TSTCA:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_FCC_TSTCA',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_FCC_TSTCA):

        FIELD_VMC_FCC_TSTCA = (VMC_FCC_TSTCA & DMD.DPIN96_VMC_32MEG.VMC_FCC_TSTCA_VMC_FCC_TSTCA) >> DMD.DPIN96_VMC_32MEG.VMC_FCC_TSTCA_VMC_FCC_TSTCA_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_FCC_TSTCA)[-8:])]

################################################################################
#
class VMC_FCC_TSTCB:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_FCC_TSTCB',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_FCC_TSTCB):

        FIELD_VMC_FCC_TSTCB = (VMC_FCC_TSTCB & DMD.DPIN96_VMC_32MEG.VMC_FCC_TSTCB_VMC_FCC_TSTCB) >> DMD.DPIN96_VMC_32MEG.VMC_FCC_TSTCB_VMC_FCC_TSTCB_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_FCC_TSTCB)[-8:])]

################################################################################
#
class VMC_FUNC_CSR:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_FUNC_CSR',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_FUNC_CSR):

        FIELD_VMC_FUNC_CSR = (VMC_FUNC_CSR & DMD.DPIN96_VMC_32MEG.VMC_FUNC_CSR_VMC_FUNC_CSR) >> DMD.DPIN96_VMC_32MEG.VMC_FUNC_CSR_VMC_FUNC_CSR_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_FUNC_CSR)[-2:])]

################################################################################
#
class VMC_FW_REV:

    @staticmethod
    def description():
        return ['%11s' % ('VMC_FW_REV',),'%11s' % ('----------',)]

    @staticmethod
    def decode(VMC_FW_REV):

        FIELD_VMC_FW_REV = (VMC_FW_REV & DMD.DPIN96_VMC.VMC_FW_REV_VMC_FW_REV) >> DMD.DPIN96_VMC.VMC_FW_REV_VMC_FW_REV_OFFSET

        return ['%11s' % (ltoa(FIELD_VMC_FW_REV)[-6:])]

################################################################################
#
class VMC_PAT_START_CSR:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_PAT_START_CSR',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_PAT_START_CSR):

        FIELD_VMC_PAT_START_CSR = (VMC_PAT_START_CSR & DMD.DPIN96_VMC_32MEG.VMC_PAT_START_CSR_VMC_PAT_START_CSR) >> DMD.DPIN96_VMC_32MEG.VMC_PAT_START_CSR_VMC_PAT_START_CSR_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_PAT_START_CSR)[-2:])]

################################################################################
#
class VMC_PFC_FAIL_COUNT:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_PFC_FAIL_COUNT',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_PFC_FAIL_COUNT):

        FIELD_VMC_PFC_FAIL_COUNT = (VMC_PFC_FAIL_COUNT & DMD.DPIN96_VMC_32MEG.VMC_PFC_FAIL_COUNT_VMC_PFC_FAIL_COUNT) >> DMD.DPIN96_VMC_32MEG.VMC_PFC_FAIL_COUNT_VMC_PFC_FAIL_COUNT_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_PFC_FAIL_COUNT)[-8:])]

################################################################################
#
class VMC_PFC_FAIL_FLAG:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_PFC_FAIL_FLAG',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_PFC_FAIL_FLAG):

        FIELD_VMC_PFC_FAIL_FLAG = (VMC_PFC_FAIL_FLAG & DMD.DPIN96_VMC_32MEG.VMC_PFC_FAIL_FLAG_VMC_PFC_FAIL_FLAG) >> DMD.DPIN96_VMC_32MEG.VMC_PFC_FAIL_FLAG_VMC_PFC_FAIL_FLAG_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_PFC_FAIL_FLAG)[-6:])]

################################################################################
#
class VMC_PVC_RUN_BASE:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_PVC_RUN_BASE',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_PVC_RUN_BASE):

        FIELD_VMC_PVC_RUN_BASE = (VMC_PVC_RUN_BASE & DMD.DPIN96_VMC.VMC_PVC_RUN_BASE_VMC_PVC_RUN_BASE) >> DMD.DPIN96_VMC.VMC_PVC_RUN_BASE_VMC_PVC_RUN_BASE_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_PVC_RUN_BASE)[-5:])]

################################################################################
#
class VMC_PVC_RUN_PTR:

    @staticmethod
    def description():
        return ['%16s' % ('VMC_PVC_RUN_PTR',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(VMC_PVC_RUN_PTR):

        FIELD_VMC_PVC_RUN_PTR = (VMC_PVC_RUN_PTR & DMD.DPIN96_VMC.VMC_PVC_RUN_PTR_VMC_PVC_RUN_PTR) >> DMD.DPIN96_VMC.VMC_PVC_RUN_PTR_VMC_PVC_RUN_PTR_OFFSET

        return ['%16s' % (ltoa(FIELD_VMC_PVC_RUN_PTR)[-7:])]

################################################################################
#
class VMC_PVL_STREAM:

    @staticmethod
    def description():
        return ['%15s' % ('VMC_PVL_STREAM',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(VMC_PVL_STREAM):

        FIELD_VMC_PVL_STREAM = (VMC_PVL_STREAM & DMD.DPIN96_VMC.VMC_PVL_STREAM_VMC_PVL_STREAM) >> DMD.DPIN96_VMC.VMC_PVL_STREAM_VMC_PVL_STREAM_OFFSET

        return ['%15s' % (ltoa(FIELD_VMC_PVL_STREAM)[-8:])]

################################################################################
#
class VMC_RESUME_CSR:

    @staticmethod
    def description():
        return ['%15s' % ('VMC_RESUME_CSR',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(VMC_RESUME_CSR):

        FIELD_VMC_RESUME_CSR = (VMC_RESUME_CSR & DMD.DPIN96_VMC_32MEG.VMC_RESUME_CSR_VMC_RESUME_CSR) >> DMD.DPIN96_VMC_32MEG.VMC_RESUME_CSR_VMC_RESUME_CSR_OFFSET

        return ['%15s' % (ltoa(FIELD_VMC_RESUME_CSR)[-2:])]

################################################################################
#
class VMC_RESUME_LATENCY_CNT:

    @staticmethod
    def description():
        return ['%23s' % ('VMC_RESUME_LATENCY_CNT',),'%23s' % ('----------------------',)]

    @staticmethod
    def decode(VMC_RESUME_LATENCY_CNT):

        FIELD_VMC_RESUME_LATENCY_CNT = (VMC_RESUME_LATENCY_CNT & DMD.DPIN96_VMC_32MEG.VMC_RESUME_LATENCY_CNT_VMC_RESUME_LATENCY_CNT) >> DMD.DPIN96_VMC_32MEG.VMC_RESUME_LATENCY_CNT_VMC_RESUME_LATENCY_CNT_OFFSET

        return ['%23s' % (ltoa(FIELD_VMC_RESUME_LATENCY_CNT)[-7:])]

################################################################################
#
class VMC_RESUME_LATENCY_MEAS:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_RESUME_LATENCY_MEAS',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_RESUME_LATENCY_MEAS):

        FIELD_VMC_RESUME_LATENCY_MEAS = (VMC_RESUME_LATENCY_MEAS & DMD.DPIN96_VMC_32MEG.VMC_RESUME_LATENCY_MEAS_VMC_RESUME_LATENCY_MEAS) >> DMD.DPIN96_VMC_32MEG.VMC_RESUME_LATENCY_MEAS_VMC_RESUME_LATENCY_MEAS_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_RESUME_LATENCY_MEAS)[-6:])]

################################################################################
#
class VMC_RST:

    @staticmethod
    def description():
        return ['%8s' % ('VMC_RST',),'%8s' % ('-------',)]

    @staticmethod
    def decode(VMC_RST):

        FIELD_VMC_RST = (VMC_RST & DMD.DPIN96_VMC.VMC_RST_VMC_RST) >> DMD.DPIN96_VMC.VMC_RST_VMC_RST_OFFSET

        return ['%8s' % (ltoa(FIELD_VMC_RST)[-1:])]

################################################################################
#
class VMC_RTE_IN_CSR0:

    @staticmethod
    def description():
        return ['%16s' % ('VMC_RTE_IN_CSR0',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(VMC_RTE_IN_CSR0):

        FIELD_VMC_RTE_IN_CSR0 = (VMC_RTE_IN_CSR0 & DMD.DPIN96_VMC.VMC_RTE_IN_CSR0_VMC_RTE_IN_CSR0) >> DMD.DPIN96_VMC.VMC_RTE_IN_CSR0_VMC_RTE_IN_CSR0_OFFSET

        return ['%16s' % (ltoa(FIELD_VMC_RTE_IN_CSR0)[-8:])]

################################################################################
#
class VMC_RTE_IO_CTRL:

    @staticmethod
    def description():
        return ['%16s' % ('VMC_RTE_IO_CTRL',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(VMC_RTE_IO_CTRL):

        FIELD_VMC_RTE_IO_CTRL = (VMC_RTE_IO_CTRL & DMD.DPIN96_VMC.VMC_RTE_IO_CTRL_VMC_RTE_IO_CTRL) >> DMD.DPIN96_VMC.VMC_RTE_IO_CTRL_VMC_RTE_IO_CTRL_OFFSET

        return ['%16s' % (ltoa(FIELD_VMC_RTE_IO_CTRL)[-8:])]

################################################################################
#
class VMC_RTE_IO_CTRL_1:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_RTE_IO_CTRL_1',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_RTE_IO_CTRL_1):

        FIELD_VMC_RTE_IO_CTRL_1 = (VMC_RTE_IO_CTRL_1 & DMD.DPIN96_VMC_32MEG.VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL_1) >> DMD.DPIN96_VMC_32MEG.VMC_RTE_IO_CTRL_1_VMC_RTE_IO_CTRL_1_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_RTE_IO_CTRL_1)[-8:])]

################################################################################
#
class VMC_SCAN_CFG_BUS:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_SCAN_CFG_BUS',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_SCAN_CFG_BUS):

        FIELD_VMC_SCAN_CFG_BUS = (VMC_SCAN_CFG_BUS & DMD.DPIN96_VMC.VMC_SCAN_CFG_BUS_VMC_SCAN_CFG_BUS) >> DMD.DPIN96_VMC.VMC_SCAN_CFG_BUS_VMC_SCAN_CFG_BUS_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_SCAN_CFG_BUS)[-4:])]

################################################################################
#
class VMC_SCAN_CSR:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_SCAN_CSR',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_SCAN_CSR):

        FIELD_VMC_SCAN_CSR = (VMC_SCAN_CSR & DMD.DPIN96_VMC.VMC_SCAN_CSR_VMC_SCAN_CSR) >> DMD.DPIN96_VMC.VMC_SCAN_CSR_VMC_SCAN_CSR_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_SCAN_CSR)[-5:])]

################################################################################
#
class VMC_SCAN_ID:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_SCAN_ID',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_SCAN_ID):

        FIELD_VMC_SCAN_ID = (VMC_SCAN_ID & DMD.DPIN96_VMC.VMC_SCAN_ID_VMC_SCAN_ID) >> DMD.DPIN96_VMC.VMC_SCAN_ID_VMC_SCAN_ID_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_SCAN_ID)[-2:])]

################################################################################
#
class VMC_SCAN_RUN_OFFSET:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_SCAN_RUN_OFFSET',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_SCAN_RUN_OFFSET):

        FIELD_VMC_SCAN_RUN_OFFSET = (VMC_SCAN_RUN_OFFSET & DMD.DPIN96_VMC.VMC_SCAN_RUN_OFFSET_VMC_SCAN_RUN_OFFSET) >> DMD.DPIN96_VMC.VMC_SCAN_RUN_OFFSET_VMC_SCAN_RUN_OFFSET_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_SCAN_RUN_OFFSET)[-2:])]

################################################################################
#
class VMC_SCAN_RUN_PTR:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_SCAN_RUN_PTR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_SCAN_RUN_PTR):

        FIELD_VMC_SCAN_RUN_PTR = (VMC_SCAN_RUN_PTR & DMD.DPIN96_VMC.VMC_SCAN_RUN_PTR_VMC_SCAN_RUN_PTR) >> DMD.DPIN96_VMC.VMC_SCAN_RUN_PTR_VMC_SCAN_RUN_PTR_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_SCAN_RUN_PTR)[-7:])]

################################################################################
#
class VMC_SEQ_CURR_IPTR:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_SEQ_CURR_IPTR',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_SEQ_CURR_IPTR):

        FIELD_VMC_SEQ_CURR_IPTR = (VMC_SEQ_CURR_IPTR & DMD.DPIN96_VMC.VMC_SEQ_CURR_IPTR_VMC_SEQ_CURR_IPTR) >> DMD.DPIN96_VMC.VMC_SEQ_CURR_IPTR_VMC_SEQ_CURR_IPTR_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_SEQ_CURR_IPTR)[-8:])]

################################################################################
#
class VMC_SEQ_GOTO_PTR_4:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_SEQ_GOTO_PTR_4',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_SEQ_GOTO_PTR_4):

        FIELD_VMC_SEQ_GOTO_PTR_4 = (VMC_SEQ_GOTO_PTR_4 & DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_4_VMC_SEQ_GOTO_PTR_4) >> DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_4_VMC_SEQ_GOTO_PTR_4_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_SEQ_GOTO_PTR_4)[-7:])]

################################################################################
#
class VMC_SEQ_GOTO_PTR_5:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_SEQ_GOTO_PTR_5',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_SEQ_GOTO_PTR_5):

        FIELD_VMC_SEQ_GOTO_PTR_5 = (VMC_SEQ_GOTO_PTR_5 & DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_5_VMC_SEQ_GOTO_PTR_5) >> DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_5_VMC_SEQ_GOTO_PTR_5_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_SEQ_GOTO_PTR_5)[-7:])]

################################################################################
#
class VMC_SEQ_GOTO_PTR_6:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_SEQ_GOTO_PTR_6',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_SEQ_GOTO_PTR_6):

        FIELD_VMC_SEQ_GOTO_PTR_6 = (VMC_SEQ_GOTO_PTR_6 & DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_6_VMC_SEQ_GOTO_PTR_6) >> DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_6_VMC_SEQ_GOTO_PTR_6_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_SEQ_GOTO_PTR_6)[-7:])]

################################################################################
#
class VMC_SEQ_GOTO_PTR_7:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_SEQ_GOTO_PTR_7',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_SEQ_GOTO_PTR_7):

        FIELD_VMC_SEQ_GOTO_PTR_7 = (VMC_SEQ_GOTO_PTR_7 & DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_7_VMC_SEQ_GOTO_PTR_7) >> DMD.DPIN96_VMC.VMC_SEQ_GOTO_PTR_7_VMC_SEQ_GOTO_PTR_7_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_SEQ_GOTO_PTR_7)[-7:])]

################################################################################
#
class VMC_SEQ_IPTR_CHKSUM:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_SEQ_IPTR_CHKSUM',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_SEQ_IPTR_CHKSUM):

        FIELD_VMC_SEQ_IPTR_CHKSUM = (VMC_SEQ_IPTR_CHKSUM & DMD.DPIN96_VMC.VMC_SEQ_IPTR_CHKSUM_VMC_SEQ_IPTR_CHKSUM) >> DMD.DPIN96_VMC.VMC_SEQ_IPTR_CHKSUM_VMC_SEQ_IPTR_CHKSUM_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_SEQ_IPTR_CHKSUM)[-8:])]

################################################################################
#
class VMC_SIGNAL_ID:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_SIGNAL_ID',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_SIGNAL_ID):

        FIELD_VMC_SIGNAL_ID = (VMC_SIGNAL_ID & DMD.DPIN96_VMC.VMC_SIGNAL_ID_VMC_SIGNAL_ID) >> DMD.DPIN96_VMC.VMC_SIGNAL_ID_VMC_SIGNAL_ID_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_SIGNAL_ID)[-4:])]

################################################################################
#
class VMC_SITE_ID:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_SITE_ID',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_SITE_ID):

        FIELD_VMC_SITE_ID = (VMC_SITE_ID & DMD.DPIN96_VMC.VMC_SITE_ID_VMC_SITE_ID) >> DMD.DPIN96_VMC.VMC_SITE_ID_VMC_SITE_ID_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_SITE_ID)[-3:])]

################################################################################
#
class VMC_STAT_FLG:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_STAT_FLG',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_STAT_FLG):

        FIELD_VMC_STAT_FLG = (VMC_STAT_FLG & DMD.DPIN96_VMC.VMC_STAT_FLG_VMC_STAT_FLG) >> DMD.DPIN96_VMC.VMC_STAT_FLG_VMC_STAT_FLG_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_STAT_FLG)[-2:])]

################################################################################
#
class VMC_STAT_FLG_CLR:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_STAT_FLG_CLR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_STAT_FLG_CLR):

        FIELD_VMC_STAT_FLG_CLR = (VMC_STAT_FLG_CLR & DMD.DPIN96_VMC.VMC_STAT_FLG_CLR_VMC_STAT_FLG_CLR) >> DMD.DPIN96_VMC.VMC_STAT_FLG_CLR_VMC_STAT_FLG_CLR_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_STAT_FLG_CLR)[-2:])]

################################################################################
#
class VMC_STAT_FLG_SET:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_STAT_FLG_SET',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_STAT_FLG_SET):

        FIELD_VMC_STAT_FLG_SET = (VMC_STAT_FLG_SET & DMD.DPIN96_VMC.VMC_STAT_FLG_SET_VMC_STAT_FLG_SET) >> DMD.DPIN96_VMC.VMC_STAT_FLG_SET_VMC_STAT_FLG_SET_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_STAT_FLG_SET)[-2:])]

################################################################################
#
class VMC_SVL_STREAM:

    @staticmethod
    def description():
        return ['%15s' % ('VMC_SVL_STREAM',),'%15s' % ('--------------',)]

    @staticmethod
    def decode(VMC_SVL_STREAM):

        FIELD_VMC_SVL_STREAM = (VMC_SVL_STREAM & DMD.DPIN96_VMC.VMC_SVL_STREAM_VMC_SVL_STREAM) >> DMD.DPIN96_VMC.VMC_SVL_STREAM_VMC_SVL_STREAM_OFFSET

        return ['%15s' % (ltoa(FIELD_VMC_SVL_STREAM)[-8:])]

################################################################################
#
class VMC_TEST_POINT_REG:

    @staticmethod
    def description():
        return ['%19s' % ('VMC_TEST_POINT_REG',),'%19s' % ('------------------',)]

    @staticmethod
    def decode(VMC_TEST_POINT_REG):

        FIELD_VMC_TEST_POINT_REG = (VMC_TEST_POINT_REG & DMD.DPIN96_VMC.VMC_TEST_POINT_REG_VMC_TEST_POINT_REG) >> DMD.DPIN96_VMC.VMC_TEST_POINT_REG_VMC_TEST_POINT_REG_OFFSET

        return ['%19s' % (ltoa(FIELD_VMC_TEST_POINT_REG)[-1:])]

################################################################################
#
class VMC_TEST_REG:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_TEST_REG',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_TEST_REG):

        FIELD_VMC_TEST_REG = (VMC_TEST_REG & DMD.DPIN96_VMC.VMC_TEST_REG_VMC_TEST_REG) >> DMD.DPIN96_VMC.VMC_TEST_REG_VMC_TEST_REG_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_TEST_REG)[-8:])]

################################################################################
#
class VMC_TRIG_FLG_EN:

    @staticmethod
    def description():
        return ['%16s' % ('VMC_TRIG_FLG_EN',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(VMC_TRIG_FLG_EN):

        FIELD_VMC_TRIG_FLG_EN = (VMC_TRIG_FLG_EN & DMD.DPIN96_VMC.VMC_TRIG_FLG_EN_VMC_TRIG_FLG_EN) >> DMD.DPIN96_VMC.VMC_TRIG_FLG_EN_VMC_TRIG_FLG_EN_OFFSET

        return ['%16s' % (ltoa(FIELD_VMC_TRIG_FLG_EN)[-2:])]

################################################################################
#
class VMC_TRIG_FLG_GEN:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_TRIG_FLG_GEN',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_TRIG_FLG_GEN):

        FIELD_VMC_TRIG_FLG_GEN = (VMC_TRIG_FLG_GEN & DMD.DPIN96_VMC.VMC_TRIG_FLG_GEN_VMC_TRIG_FLG_GEN) >> DMD.DPIN96_VMC.VMC_TRIG_FLG_GEN_VMC_TRIG_FLG_GEN_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_TRIG_FLG_GEN)[-2:])]

################################################################################
#
class VMC_VGEN_CACHE_STATUS:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VGEN_CACHE_STATUS',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VGEN_CACHE_STATUS):

        FIELD_VMC_VGEN_CACHE_STATUS = (VMC_VGEN_CACHE_STATUS & DMD.DPIN96_VMC.VMC_VGEN_CACHE_STATUS_VMC_VGEN_CACHE_STATUS) >> DMD.DPIN96_VMC.VMC_VGEN_CACHE_STATUS_VMC_VGEN_CACHE_STATUS_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VGEN_CACHE_STATUS)[-8:])]

################################################################################
#
class VMC_VGEN_CONCURRENT_COUNT:

    @staticmethod
    def description():
        return ['%26s' % ('VMC_VGEN_CONCURRENT_COUNT',),'%26s' % ('-------------------------',)]

    @staticmethod
    def decode(VMC_VGEN_CONCURRENT_COUNT):

        FIELD_VMC_VGEN_CONCURRENT_COUNT = (VMC_VGEN_CONCURRENT_COUNT & DMD.DPIN96_VMC.VMC_VGEN_CONCURRENT_COUNT_VMC_VGEN_CONCURRENT_COUNT) >> DMD.DPIN96_VMC.VMC_VGEN_CONCURRENT_COUNT_VMC_VGEN_CONCURRENT_COUNT_OFFSET

        return ['%26s' % (ltoa(FIELD_VMC_VGEN_CONCURRENT_COUNT)[-8:])]

################################################################################
#
class VMC_VGEN_CONCURRENT_ERR_VAL:

    @staticmethod
    def description():
        return ['%28s' % ('VMC_VGEN_CONCURRENT_ERR_VAL',),'%28s' % ('---------------------------',)]

    @staticmethod
    def decode(VMC_VGEN_CONCURRENT_ERR_VAL):

        FIELD_VMC_VGEN_CONCURRENT_ERR_VAL = (VMC_VGEN_CONCURRENT_ERR_VAL & DMD.DPIN96_VMC.VMC_VGEN_CONCURRENT_ERR_VAL_VMC_VGEN_CONCURRENT_ERR_VAL) >> DMD.DPIN96_VMC.VMC_VGEN_CONCURRENT_ERR_VAL_VMC_VGEN_CONCURRENT_ERR_VAL_OFFSET

        return ['%28s' % (ltoa(FIELD_VMC_VGEN_CONCURRENT_ERR_VAL)[-8:])]

################################################################################
#
class VMC_VGEN_CSR:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VGEN_CSR',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VGEN_CSR):

        FIELD_VMC_VGEN_CSR = (VMC_VGEN_CSR & DMD.DPIN96_VMC.VMC_VGEN_CSR_VMC_VGEN_CSR) >> DMD.DPIN96_VMC.VMC_VGEN_CSR_VMC_VGEN_CSR_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VGEN_CSR)[-8:])]

################################################################################
#
class VMC_VGEN_CSR2:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_VGEN_CSR2',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_VGEN_CSR2):

        FIELD_VMC_VGEN_CSR2 = (VMC_VGEN_CSR2 & DMD.DPIN96_VMC.VMC_VGEN_CSR2_VMC_VGEN_CSR2) >> DMD.DPIN96_VMC.VMC_VGEN_CSR2_VMC_VGEN_CSR2_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_VGEN_CSR2)[-8:])]

################################################################################
#
class VMC_VGEN_DBG_EMU_ADDR:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VGEN_DBG_EMU_ADDR',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VGEN_DBG_EMU_ADDR):

        FIELD_VMC_VGEN_DBG_EMU_ADDR = (VMC_VGEN_DBG_EMU_ADDR & DMD.DPIN96_VMC.VMC_VGEN_DBG_EMU_ADDR_VMC_VGEN_DBG_EMU_ADDR) >> DMD.DPIN96_VMC.VMC_VGEN_DBG_EMU_ADDR_VMC_VGEN_DBG_EMU_ADDR_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VGEN_DBG_EMU_ADDR)[-8:])]

################################################################################
#
class VMC_VGEN_LOCAL_CTRLR:

    @staticmethod
    def description():
        return ['%21s' % ('VMC_VGEN_LOCAL_CTRLR',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(VMC_VGEN_LOCAL_CTRLR):

        FIELD_VMC_VGEN_LOCAL_CTRLR = (VMC_VGEN_LOCAL_CTRLR & DMD.DPIN96_VMC.VMC_VGEN_LOCAL_CTRLR_VMC_VGEN_LOCAL_CTRLR) >> DMD.DPIN96_VMC.VMC_VGEN_LOCAL_CTRLR_VMC_VGEN_LOCAL_CTRLR_OFFSET

        return ['%21s' % (ltoa(FIELD_VMC_VGEN_LOCAL_CTRLR)[-8:])]

################################################################################
#
class VMC_VGEN_STAT:

    @staticmethod
    def description():
        return ['%14s' % ('VMC_VGEN_STAT',),'%14s' % ('-------------',)]

    @staticmethod
    def decode(VMC_VGEN_STAT):

        FIELD_VMC_VGEN_STAT = (VMC_VGEN_STAT & DMD.DPIN96_VMC.VMC_VGEN_STAT_VMC_VGEN_STAT) >> DMD.DPIN96_VMC.VMC_VGEN_STAT_VMC_VGEN_STAT_OFFSET

        return ['%14s' % (ltoa(FIELD_VMC_VGEN_STAT)[-8:])]

################################################################################
#
class VMC_VGEN_TAGGED_COUNT_OMNI:

    @staticmethod
    def description():
        return ['%27s' % ('VMC_VGEN_TAGGED_COUNT_OMNI',),'%27s' % ('--------------------------',)]

    @staticmethod
    def decode(VMC_VGEN_TAGGED_COUNT_OMNI):

        FIELD_VMC_VGEN_TAGGED_COUNT_OMNI = (VMC_VGEN_TAGGED_COUNT_OMNI & DMD.DPIN96_VMC.VMC_VGEN_TAGGED_COUNT_OMNI_VMC_VGEN_TAGGED_COUNT_OMNI) >> DMD.DPIN96_VMC.VMC_VGEN_TAGGED_COUNT_OMNI_VMC_VGEN_TAGGED_COUNT_OMNI_OFFSET

        return ['%27s' % (ltoa(FIELD_VMC_VGEN_TAGGED_COUNT_OMNI)[-8:])]

################################################################################
#
class VMC_VGEN_TAGGED_COUNT_VMC:

    @staticmethod
    def description():
        return ['%26s' % ('VMC_VGEN_TAGGED_COUNT_VMC',),'%26s' % ('-------------------------',)]

    @staticmethod
    def decode(VMC_VGEN_TAGGED_COUNT_VMC):

        FIELD_VMC_VGEN_TAGGED_COUNT_VMC = (VMC_VGEN_TAGGED_COUNT_VMC & DMD.DPIN96_VMC.VMC_VGEN_TAGGED_COUNT_VMC_VMC_VGEN_TAGGED_COUNT_VMC) >> DMD.DPIN96_VMC.VMC_VGEN_TAGGED_COUNT_VMC_VMC_VGEN_TAGGED_COUNT_VMC_OFFSET

        return ['%26s' % (ltoa(FIELD_VMC_VGEN_TAGGED_COUNT_VMC)[-8:])]

################################################################################
#
class VMC_VLC_AUTO_INC:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_VLC_AUTO_INC',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_VLC_AUTO_INC):

        FIELD_VMC_VLC_AUTO_INC = (VMC_VLC_AUTO_INC & DMD.DPIN96_VMC.VMC_VLC_AUTO_INC_VMC_VLC_AUTO_INC) >> DMD.DPIN96_VMC.VMC_VLC_AUTO_INC_VMC_VLC_AUTO_INC_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_VLC_AUTO_INC)[-4:])]

################################################################################
#
class VMC_VLC_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VLC_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VLC_CSR):

        FIELD_VMC_VLC_CSR = (VMC_VLC_CSR & DMD.DPIN96_VMC.VMC_VLC_CSR_VMC_VLC_CSR) >> DMD.DPIN96_VMC.VMC_VLC_CSR_VMC_VLC_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VLC_CSR)[-8:])]

################################################################################
#
class VMC_VLC_DA_MASK:

    @staticmethod
    def description():
        return ['%16s' % ('VMC_VLC_DA_MASK',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(VMC_VLC_DA_MASK):

        FIELD_VMC_VLC_DA_MASK = (VMC_VLC_DA_MASK & DMD.DPIN96_VMC.VMC_VLC_DA_MASK_VMC_VLC_DA_MASK) >> DMD.DPIN96_VMC.VMC_VLC_DA_MASK_VMC_VLC_DA_MASK_OFFSET

        return ['%16s' % (ltoa(FIELD_VMC_VLC_DA_MASK)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_DIRECT_ACCESS',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS):

        FIELD_VMC_VLC_DIRECT_ACCESS = (VMC_VLC_DIRECT_ACCESS & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_VMC_VLC_DIRECT_ACCESS) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_VMC_VLC_DIRECT_ACCESS_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS_0:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLC_DIRECT_ACCESS_0',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS_0):

        FIELD_VMC_VLC_DIRECT_ACCESS_0 = (VMC_VLC_DIRECT_ACCESS_0 & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS_0) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_0_VMC_VLC_DIRECT_ACCESS_0_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS_0)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS_1:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLC_DIRECT_ACCESS_1',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS_1):

        FIELD_VMC_VLC_DIRECT_ACCESS_1 = (VMC_VLC_DIRECT_ACCESS_1 & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS_1) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_1_VMC_VLC_DIRECT_ACCESS_1_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS_1)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS_2:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLC_DIRECT_ACCESS_2',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS_2):

        FIELD_VMC_VLC_DIRECT_ACCESS_2 = (VMC_VLC_DIRECT_ACCESS_2 & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_2_VMC_VLC_DIRECT_ACCESS_2) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_2_VMC_VLC_DIRECT_ACCESS_2_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS_2)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS_3:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLC_DIRECT_ACCESS_3',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS_3):

        FIELD_VMC_VLC_DIRECT_ACCESS_3 = (VMC_VLC_DIRECT_ACCESS_3 & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_3_VMC_VLC_DIRECT_ACCESS_3) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_3_VMC_VLC_DIRECT_ACCESS_3_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS_3)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS_4:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLC_DIRECT_ACCESS_4',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS_4):

        FIELD_VMC_VLC_DIRECT_ACCESS_4 = (VMC_VLC_DIRECT_ACCESS_4 & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_4_VMC_VLC_DIRECT_ACCESS_4) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_4_VMC_VLC_DIRECT_ACCESS_4_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS_4)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS_5:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLC_DIRECT_ACCESS_5',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS_5):

        FIELD_VMC_VLC_DIRECT_ACCESS_5 = (VMC_VLC_DIRECT_ACCESS_5 & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_5_VMC_VLC_DIRECT_ACCESS_5) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_5_VMC_VLC_DIRECT_ACCESS_5_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS_5)[-8:])]

################################################################################
#
class VMC_VLC_DIRECT_ACCESS_6:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLC_DIRECT_ACCESS_6',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLC_DIRECT_ACCESS_6):

        FIELD_VMC_VLC_DIRECT_ACCESS_6 = (VMC_VLC_DIRECT_ACCESS_6 & DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_6_VMC_VLC_DIRECT_ACCESS_6) >> DMD.DPIN96_VMC.VMC_VLC_DIRECT_ACCESS_6_VMC_VLC_DIRECT_ACCESS_6_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLC_DIRECT_ACCESS_6)[-8:])]

################################################################################
#
class VMC_VLC_LFSR:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VLC_LFSR',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VLC_LFSR):

        FIELD_VMC_VLC_LFSR = (VMC_VLC_LFSR & DMD.DPIN96_VMC_32MEG.VMC_VLC_LFSR_VMC_VLC_LFSR) >> DMD.DPIN96_VMC_32MEG.VMC_VLC_LFSR_VMC_VLC_LFSR_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VLC_LFSR)[-8:])]

################################################################################
#
class VMC_VLC_STOP_VECTOR_0:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_STOP_VECTOR_0',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_STOP_VECTOR_0):

        FIELD_VMC_VLC_STOP_VECTOR_0 = (VMC_VLC_STOP_VECTOR_0 & DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_0_VMC_VLC_STOP_VECTOR_0) >> DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_0_VMC_VLC_STOP_VECTOR_0_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_STOP_VECTOR_0)[-8:])]

################################################################################
#
class VMC_VLC_STOP_VECTOR_1:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_STOP_VECTOR_1',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_STOP_VECTOR_1):

        FIELD_VMC_VLC_STOP_VECTOR_1 = (VMC_VLC_STOP_VECTOR_1 & DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_1_VMC_VLC_STOP_VECTOR_1) >> DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_1_VMC_VLC_STOP_VECTOR_1_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_STOP_VECTOR_1)[-8:])]

################################################################################
#
class VMC_VLC_STOP_VECTOR_2:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_STOP_VECTOR_2',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_STOP_VECTOR_2):

        FIELD_VMC_VLC_STOP_VECTOR_2 = (VMC_VLC_STOP_VECTOR_2 & DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_2_VMC_VLC_STOP_VECTOR_2) >> DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_2_VMC_VLC_STOP_VECTOR_2_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_STOP_VECTOR_2)[-8:])]

################################################################################
#
class VMC_VLC_STOP_VECTOR_3:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_STOP_VECTOR_3',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_STOP_VECTOR_3):

        FIELD_VMC_VLC_STOP_VECTOR_3 = (VMC_VLC_STOP_VECTOR_3 & DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_3_VMC_VLC_STOP_VECTOR_3) >> DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_3_VMC_VLC_STOP_VECTOR_3_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_STOP_VECTOR_3)[-8:])]

################################################################################
#
class VMC_VLC_STOP_VECTOR_4:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_STOP_VECTOR_4',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_STOP_VECTOR_4):

        FIELD_VMC_VLC_STOP_VECTOR_4 = (VMC_VLC_STOP_VECTOR_4 & DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_4_VMC_VLC_STOP_VECTOR_4) >> DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_4_VMC_VLC_STOP_VECTOR_4_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_STOP_VECTOR_4)[-8:])]

################################################################################
#
class VMC_VLC_STOP_VECTOR_5:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_STOP_VECTOR_5',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_STOP_VECTOR_5):

        FIELD_VMC_VLC_STOP_VECTOR_5 = (VMC_VLC_STOP_VECTOR_5 & DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_5_VMC_VLC_STOP_VECTOR_5) >> DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_5_VMC_VLC_STOP_VECTOR_5_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_STOP_VECTOR_5)[-8:])]

################################################################################
#
class VMC_VLC_STOP_VECTOR_6:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLC_STOP_VECTOR_6',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLC_STOP_VECTOR_6):

        FIELD_VMC_VLC_STOP_VECTOR_6 = (VMC_VLC_STOP_VECTOR_6 & DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_6_VMC_VLC_STOP_VECTOR_6) >> DMD.DPIN96_VMC.VMC_VLC_STOP_VECTOR_6_VMC_VLC_STOP_VECTOR_6_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLC_STOP_VECTOR_6)[-8:])]

################################################################################
#
class VMC_VLD_BAD_CRC16_1ST_ERR:

    @staticmethod
    def description():
        return ['%26s' % ('VMC_VLD_BAD_CRC16_1ST_ERR',),'%26s' % ('-------------------------',)]

    @staticmethod
    def decode(VMC_VLD_BAD_CRC16_1ST_ERR):

        FIELD_VMC_VLD_BAD_CRC16_1ST_ERR = (VMC_VLD_BAD_CRC16_1ST_ERR & DMD.DPIN96_VMC.VMC_VLD_BAD_CRC16_1ST_ERR_VMC_VLD_BAD_CRC16_1ST_ERR) >> DMD.DPIN96_VMC.VMC_VLD_BAD_CRC16_1ST_ERR_VMC_VLD_BAD_CRC16_1ST_ERR_OFFSET

        return ['%26s' % (ltoa(FIELD_VMC_VLD_BAD_CRC16_1ST_ERR)[-7:])]

################################################################################
#
class VMC_VLD_BAD_CRC16_COUNT:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLD_BAD_CRC16_COUNT',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLD_BAD_CRC16_COUNT):

        FIELD_VMC_VLD_BAD_CRC16_COUNT = (VMC_VLD_BAD_CRC16_COUNT & DMD.DPIN96_VMC.VMC_VLD_BAD_CRC16_COUNT_VMC_VLD_BAD_CRC16_COUNT) >> DMD.DPIN96_VMC.VMC_VLD_BAD_CRC16_COUNT_VMC_VLD_BAD_CRC16_COUNT_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLD_BAD_CRC16_COUNT)[-7:])]

################################################################################
#
class VMC_VLD_BAD_HDR_1ST_ERR:

    @staticmethod
    def description():
        return ['%24s' % ('VMC_VLD_BAD_HDR_1ST_ERR',),'%24s' % ('-----------------------',)]

    @staticmethod
    def decode(VMC_VLD_BAD_HDR_1ST_ERR):

        FIELD_VMC_VLD_BAD_HDR_1ST_ERR = (VMC_VLD_BAD_HDR_1ST_ERR & DMD.DPIN96_VMC.VMC_VLD_BAD_HDR_1ST_ERR_VMC_VLD_BAD_HDR_1ST_ERR) >> DMD.DPIN96_VMC.VMC_VLD_BAD_HDR_1ST_ERR_VMC_VLD_BAD_HDR_1ST_ERR_OFFSET

        return ['%24s' % (ltoa(FIELD_VMC_VLD_BAD_HDR_1ST_ERR)[-7:])]

################################################################################
#
class VMC_VLD_BAD_HDR_COUNT:

    @staticmethod
    def description():
        return ['%22s' % ('VMC_VLD_BAD_HDR_COUNT',),'%22s' % ('---------------------',)]

    @staticmethod
    def decode(VMC_VLD_BAD_HDR_COUNT):

        FIELD_VMC_VLD_BAD_HDR_COUNT = (VMC_VLD_BAD_HDR_COUNT & DMD.DPIN96_VMC.VMC_VLD_BAD_HDR_COUNT_VMC_VLD_BAD_HDR_COUNT) >> DMD.DPIN96_VMC.VMC_VLD_BAD_HDR_COUNT_VMC_VLD_BAD_HDR_COUNT_OFFSET

        return ['%22s' % (ltoa(FIELD_VMC_VLD_BAD_HDR_COUNT)[-7:])]

################################################################################
#
class VMC_VLD_COUNT_ACTUAL:

    @staticmethod
    def description():
        return ['%21s' % ('VMC_VLD_COUNT_ACTUAL',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(VMC_VLD_COUNT_ACTUAL):

        FIELD_VMC_VLD_COUNT_ACTUAL = (VMC_VLD_COUNT_ACTUAL & DMD.DPIN96_VMC.VMC_VLD_COUNT_ACTUAL_VMC_VLD_COUNT_ACTUAL) >> DMD.DPIN96_VMC.VMC_VLD_COUNT_ACTUAL_VMC_VLD_COUNT_ACTUAL_OFFSET

        return ['%21s' % (ltoa(FIELD_VMC_VLD_COUNT_ACTUAL)[-7:])]

################################################################################
#
class VMC_VLD_COUNT_EXPECT:

    @staticmethod
    def description():
        return ['%21s' % ('VMC_VLD_COUNT_EXPECT',),'%21s' % ('--------------------',)]

    @staticmethod
    def decode(VMC_VLD_COUNT_EXPECT):

        FIELD_VMC_VLD_COUNT_EXPECT = (VMC_VLD_COUNT_EXPECT & DMD.DPIN96_VMC.VMC_VLD_COUNT_EXPECT_VMC_VLD_COUNT_EXPECT) >> DMD.DPIN96_VMC.VMC_VLD_COUNT_EXPECT_VMC_VLD_COUNT_EXPECT_OFFSET

        return ['%21s' % (ltoa(FIELD_VMC_VLD_COUNT_EXPECT)[-7:])]

################################################################################
#
class VMC_VLD_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VLD_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VLD_CSR):

        FIELD_VMC_VLD_CSR = (VMC_VLD_CSR & DMD.DPIN96_VMC.VMC_VLD_CSR_VMC_VLD_CSR) >> DMD.DPIN96_VMC.VMC_VLD_CSR_VMC_VLD_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VLD_CSR)[-8:])]

################################################################################
#
class VMC_VLD_FINAL_CRC16:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_VLD_FINAL_CRC16',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_VLD_FINAL_CRC16):

        FIELD_VMC_VLD_FINAL_CRC16 = (VMC_VLD_FINAL_CRC16 & DMD.DPIN96_VMC.VMC_VLD_FINAL_CRC16_VMC_VLD_FINAL_CRC16) >> DMD.DPIN96_VMC.VMC_VLD_FINAL_CRC16_VMC_VLD_FINAL_CRC16_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_VLD_FINAL_CRC16)[-4:])]

################################################################################
#
class VMC_VLD_FINAL_CRC32:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_VLD_FINAL_CRC32',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_VLD_FINAL_CRC32):

        FIELD_VMC_VLD_FINAL_CRC32 = (VMC_VLD_FINAL_CRC32 & DMD.DPIN96_VMC.VMC_VLD_FINAL_CRC32_VMC_VLD_FINAL_CRC32) >> DMD.DPIN96_VMC.VMC_VLD_FINAL_CRC32_VMC_VLD_FINAL_CRC32_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_VLD_FINAL_CRC32)[-8:])]

################################################################################
#
class VMC_VLD_PTR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VLD_PTR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VLD_PTR):

        FIELD_VMC_VLD_PTR = (VMC_VLD_PTR & DMD.DPIN96_VMC.VMC_VLD_PTR_VMC_VLD_PTR) >> DMD.DPIN96_VMC.VMC_VLD_PTR_VMC_VLD_PTR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VLD_PTR)[-7:])]

################################################################################
#
class VMC_VMM_CSR:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_CSR',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_CSR):

        FIELD_VMC_VMM_CSR = (VMC_VMM_CSR & DMD.DPIN96_VMC_32MEG.VMC_VMM_CSR_VMC_VMM_CSR) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_CSR_VMC_VMM_CSR_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_CSR)[-8:])]

################################################################################
#
class VMC_VMM_DA:

    @staticmethod
    def description():
        return ['%11s' % ('VMC_VMM_DA',),'%11s' % ('----------',)]

    @staticmethod
    def decode(VMC_VMM_DA):

        FIELD_VMC_VMM_DA = (VMC_VMM_DA & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA_VMC_VMM_DA) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA_VMC_VMM_DA_OFFSET

        return ['%11s' % (ltoa(FIELD_VMC_VMM_DA)[-8:])]

################################################################################
#
class VMC_VMM_DA0:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_DA0',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_DA0):

        FIELD_VMC_VMM_DA0 = (VMC_VMM_DA0 & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA0_VMC_VMM_DA0) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA0_VMC_VMM_DA0_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_DA0)[-8:])]

################################################################################
#
class VMC_VMM_DA1:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_DA1',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_DA1):

        FIELD_VMC_VMM_DA1 = (VMC_VMM_DA1 & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA1_VMC_VMM_DA1) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA1_VMC_VMM_DA1_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_DA1)[-8:])]

################################################################################
#
class VMC_VMM_DA2:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_DA2',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_DA2):

        FIELD_VMC_VMM_DA2 = (VMC_VMM_DA2 & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA2_VMC_VMM_DA2) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA2_VMC_VMM_DA2_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_DA2)[-8:])]

################################################################################
#
class VMC_VMM_DA3:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_DA3',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_DA3):

        FIELD_VMC_VMM_DA3 = (VMC_VMM_DA3 & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA3_VMC_VMM_DA3) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA3_VMC_VMM_DA3_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_DA3)[-8:])]

################################################################################
#
class VMC_VMM_DA4:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_DA4',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_DA4):

        FIELD_VMC_VMM_DA4 = (VMC_VMM_DA4 & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA4_VMC_VMM_DA4) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA4_VMC_VMM_DA4_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_DA4)[-8:])]

################################################################################
#
class VMC_VMM_DA5:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_DA5',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_DA5):

        FIELD_VMC_VMM_DA5 = (VMC_VMM_DA5 & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA5_VMC_VMM_DA5) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA5_VMC_VMM_DA5_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_DA5)[-8:])]

################################################################################
#
class VMC_VMM_DA6:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_DA6',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_DA6):

        FIELD_VMC_VMM_DA6 = (VMC_VMM_DA6 & DMD.DPIN96_VMC_32MEG.VMC_VMM_DA6_VMC_VMM_DA6) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_DA6_VMC_VMM_DA6_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_DA6)[-8:])]

################################################################################
#
class VMC_VMM_ERR_ADDR:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_VMM_ERR_ADDR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_VMM_ERR_ADDR):

        FIELD_VMC_VMM_ERR_ADDR = (VMC_VMM_ERR_ADDR & DMD.DPIN96_VMC_32MEG.VMC_VMM_ERR_ADDR_VMC_VMM_ERR_ADDR) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_ERR_ADDR_VMC_VMM_ERR_ADDR_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_VMM_ERR_ADDR)[-7:])]

################################################################################
#
class VMC_VMM_EXP:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_EXP',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_EXP):

        FIELD_VMC_VMM_EXP = (VMC_VMM_EXP & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP_VMC_VMM_EXP) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP_VMC_VMM_EXP_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_EXP)[-8:])]

################################################################################
#
class VMC_VMM_EXP0:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_EXP0',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_EXP0):

        FIELD_VMC_VMM_EXP0 = (VMC_VMM_EXP0 & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP0_VMC_VMM_EXP0) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP0_VMC_VMM_EXP0_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_EXP0)[-8:])]

################################################################################
#
class VMC_VMM_EXP1:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_EXP1',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_EXP1):

        FIELD_VMC_VMM_EXP1 = (VMC_VMM_EXP1 & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP1_VMC_VMM_EXP1) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP1_VMC_VMM_EXP1_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_EXP1)[-8:])]

################################################################################
#
class VMC_VMM_EXP2:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_EXP2',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_EXP2):

        FIELD_VMC_VMM_EXP2 = (VMC_VMM_EXP2 & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP2_VMC_VMM_EXP2) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP2_VMC_VMM_EXP2_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_EXP2)[-8:])]

################################################################################
#
class VMC_VMM_EXP3:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_EXP3',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_EXP3):

        FIELD_VMC_VMM_EXP3 = (VMC_VMM_EXP3 & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP3_VMC_VMM_EXP3) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP3_VMC_VMM_EXP3_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_EXP3)[-8:])]

################################################################################
#
class VMC_VMM_EXP4:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_EXP4',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_EXP4):

        FIELD_VMC_VMM_EXP4 = (VMC_VMM_EXP4 & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP4_VMC_VMM_EXP4) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP4_VMC_VMM_EXP4_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_EXP4)[-8:])]

################################################################################
#
class VMC_VMM_EXP5:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_EXP5',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_EXP5):

        FIELD_VMC_VMM_EXP5 = (VMC_VMM_EXP5 & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP5_VMC_VMM_EXP5) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP5_VMC_VMM_EXP5_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_EXP5)[-8:])]

################################################################################
#
class VMC_VMM_EXP6:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_EXP6',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_EXP6):

        FIELD_VMC_VMM_EXP6 = (VMC_VMM_EXP6 & DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP6_VMC_VMM_EXP6) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_EXP6_VMC_VMM_EXP6_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_EXP6)[-8:])]

################################################################################
#
class VMC_VMM_MEM_ERR_CNT:

    @staticmethod
    def description():
        return ['%20s' % ('VMC_VMM_MEM_ERR_CNT',),'%20s' % ('-------------------',)]

    @staticmethod
    def decode(VMC_VMM_MEM_ERR_CNT):

        FIELD_VMC_VMM_MEM_ERR_CNT = (VMC_VMM_MEM_ERR_CNT & DMD.DPIN96_VMC_32MEG.VMC_VMM_MEM_ERR_CNT_VMC_VMM_MEM_ERR_CNT) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MEM_ERR_CNT_VMC_VMM_MEM_ERR_CNT_OFFSET

        return ['%20s' % (ltoa(FIELD_VMC_VMM_MEM_ERR_CNT)[-7:])]

################################################################################
#
class VMC_VMM_MSK:

    @staticmethod
    def description():
        return ['%12s' % ('VMC_VMM_MSK',),'%12s' % ('-----------',)]

    @staticmethod
    def decode(VMC_VMM_MSK):

        FIELD_VMC_VMM_MSK = (VMC_VMM_MSK & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK_VMC_VMM_MSK) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK_VMC_VMM_MSK_OFFSET

        return ['%12s' % (ltoa(FIELD_VMC_VMM_MSK)[-8:])]

################################################################################
#
class VMC_VMM_MSK0:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_MSK0',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_MSK0):

        FIELD_VMC_VMM_MSK0 = (VMC_VMM_MSK0 & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK0_VMC_VMM_MSK0) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK0_VMC_VMM_MSK0_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_MSK0)[-8:])]

################################################################################
#
class VMC_VMM_MSK1:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_MSK1',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_MSK1):

        FIELD_VMC_VMM_MSK1 = (VMC_VMM_MSK1 & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK1_VMC_VMM_MSK1) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK1_VMC_VMM_MSK1_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_MSK1)[-8:])]

################################################################################
#
class VMC_VMM_MSK2:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_MSK2',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_MSK2):

        FIELD_VMC_VMM_MSK2 = (VMC_VMM_MSK2 & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK2_VMC_VMM_MSK2) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK2_VMC_VMM_MSK2_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_MSK2)[-8:])]

################################################################################
#
class VMC_VMM_MSK3:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_MSK3',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_MSK3):

        FIELD_VMC_VMM_MSK3 = (VMC_VMM_MSK3 & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK3_VMC_VMM_MSK3) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK3_VMC_VMM_MSK3_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_MSK3)[-8:])]

################################################################################
#
class VMC_VMM_MSK4:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_MSK4',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_MSK4):

        FIELD_VMC_VMM_MSK4 = (VMC_VMM_MSK4 & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK4_VMC_VMM_MSK4) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK4_VMC_VMM_MSK4_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_MSK4)[-8:])]

################################################################################
#
class VMC_VMM_MSK5:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_MSK5',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_MSK5):

        FIELD_VMC_VMM_MSK5 = (VMC_VMM_MSK5 & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK5_VMC_VMM_MSK5) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK5_VMC_VMM_MSK5_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_MSK5)[-8:])]

################################################################################
#
class VMC_VMM_MSK6:

    @staticmethod
    def description():
        return ['%13s' % ('VMC_VMM_MSK6',),'%13s' % ('------------',)]

    @staticmethod
    def decode(VMC_VMM_MSK6):

        FIELD_VMC_VMM_MSK6 = (VMC_VMM_MSK6 & DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK6_VMC_VMM_MSK6) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_MSK6_VMC_VMM_MSK6_OFFSET

        return ['%13s' % (ltoa(FIELD_VMC_VMM_MSK6)[-8:])]

################################################################################
#
class VMC_VMM_START_PTR:

    @staticmethod
    def description():
        return ['%18s' % ('VMC_VMM_START_PTR',),'%18s' % ('-----------------',)]

    @staticmethod
    def decode(VMC_VMM_START_PTR):

        FIELD_VMC_VMM_START_PTR = (VMC_VMM_START_PTR & DMD.DPIN96_VMC_32MEG.VMC_VMM_START_PTR_VMC_VMM_START_PTR) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_START_PTR_VMC_VMM_START_PTR_OFFSET

        return ['%18s' % (ltoa(FIELD_VMC_VMM_START_PTR)[-7:])]

################################################################################
#
class VMC_VMM_STOP_PTR:

    @staticmethod
    def description():
        return ['%17s' % ('VMC_VMM_STOP_PTR',),'%17s' % ('----------------',)]

    @staticmethod
    def decode(VMC_VMM_STOP_PTR):

        FIELD_VMC_VMM_STOP_PTR = (VMC_VMM_STOP_PTR & DMD.DPIN96_VMC_32MEG.VMC_VMM_STOP_PTR_VMC_VMM_STOP_PTR) >> DMD.DPIN96_VMC_32MEG.VMC_VMM_STOP_PTR_VMC_VMM_STOP_PTR_OFFSET

        return ['%17s' % (ltoa(FIELD_VMC_VMM_STOP_PTR)[-7:])]

#################################################################################
registry['decoders']['generic']['ANS_ADC_CAL_RLY_CNTL']          = ANS_ADC_CAL_RLY_CNTL.description, ANS_ADC_CAL_RLY_CNTL.decode
registry['decoders']['generic']['ANS_ADC_DAT']                   = ANS_ADC_DAT.description, ANS_ADC_DAT.decode
registry['decoders']['generic']['ANS_ADC_IN_RLY_CNTL']           = ANS_ADC_IN_RLY_CNTL.description, ANS_ADC_IN_RLY_CNTL.decode
registry['decoders']['generic']['ANS_ADC_STRT']                  = ANS_ADC_STRT.description, ANS_ADC_STRT.decode
registry['decoders']['generic']['IC_ADC_CSR']                    = IC_ADC_CSR.description, IC_ADC_CSR.decode
registry['decoders']['generic']['IC_BI_EVENT_IN_CTRL']           = IC_BI_EVENT_IN_CTRL.description, IC_BI_EVENT_IN_CTRL.decode
registry['decoders']['generic']['IC_BI_EVENT_OUT_CTRL']          = IC_BI_EVENT_OUT_CTRL.description, IC_BI_EVENT_OUT_CTRL.decode
registry['decoders']['generic']['IC_BUS_CFG']                    = IC_BUS_CFG.description, IC_BUS_CFG.decode
registry['decoders']['generic']['IC_CH_ACTIVE']                  = IC_CH_ACTIVE.description, IC_CH_ACTIVE.decode
registry['decoders']['generic']['IC_CH_REG']                     = IC_CH_REG.description, IC_CH_REG.decode
registry['decoders']['generic']['IC_COUNT_GLOBAL_SF']            = IC_COUNT_GLOBAL_SF.description, IC_COUNT_GLOBAL_SF.decode
registry['decoders']['generic']['IC_COUNT_LOCAL_SF']             = IC_COUNT_LOCAL_SF.description, IC_COUNT_LOCAL_SF.decode
registry['decoders']['generic']['IC_COUNT_LOCAL_SF_OMNI0']       = IC_COUNT_LOCAL_SF_OMNI0.description, IC_COUNT_LOCAL_SF_OMNI0.decode
registry['decoders']['generic']['IC_COUNT_LOCAL_SF_OMNI1']       = IC_COUNT_LOCAL_SF_OMNI1.description, IC_COUNT_LOCAL_SF_OMNI1.decode
registry['decoders']['generic']['IC_DCM_SCRAM_CSR0']             = IC_DCM_SCRAM_CSR0.description, IC_DCM_SCRAM_CSR0.decode
registry['decoders']['generic']['IC_DCM_SCRAM_CSR1']             = IC_DCM_SCRAM_CSR1.description, IC_DCM_SCRAM_CSR1.decode
registry['decoders']['generic']['IC_DCM_SCRAM_CURR_LENGTH']      = IC_DCM_SCRAM_CURR_LENGTH.description, IC_DCM_SCRAM_CURR_LENGTH.decode
registry['decoders']['generic']['IC_DCM_SCRAM_PSB_ENABLE']       = IC_DCM_SCRAM_PSB_ENABLE.description, IC_DCM_SCRAM_PSB_ENABLE.decode
registry['decoders']['generic']['IC_DCM_SCRAM_PSB_ENABLE2']      = IC_DCM_SCRAM_PSB_ENABLE2.description, IC_DCM_SCRAM_PSB_ENABLE2.decode
registry['decoders']['generic']['IC_DCM_SCRAM_REMAP_VALUE']      = IC_DCM_SCRAM_REMAP_VALUE.description, IC_DCM_SCRAM_REMAP_VALUE.decode
registry['decoders']['generic']['IC_DCM_SCRAM_REMAP_VALUE2']     = IC_DCM_SCRAM_REMAP_VALUE2.description, IC_DCM_SCRAM_REMAP_VALUE2.decode
registry['decoders']['generic']['IC_DCM_SCRAM_XFER_LENGTH']      = IC_DCM_SCRAM_XFER_LENGTH.description, IC_DCM_SCRAM_XFER_LENGTH.decode
registry['decoders']['generic']['IC_DCM_TRANSFER_CSR0']          = IC_DCM_TRANSFER_CSR0.description, IC_DCM_TRANSFER_CSR0.decode
registry['decoders']['generic']['IC_DELAY_EN']                   = IC_DELAY_EN.description, IC_DELAY_EN.decode
registry['decoders']['generic']['IC_EE_ADDR']                    = IC_EE_ADDR.description, IC_EE_ADDR.decode
registry['decoders']['generic']['IC_EE_DATA']                    = IC_EE_DATA.description, IC_EE_DATA.decode
registry['decoders']['generic']['IC_EE_RD_DATA']                 = IC_EE_RD_DATA.description, IC_EE_RD_DATA.decode
registry['decoders']['generic']['IC_EE_SEC']                     = IC_EE_SEC.description, IC_EE_SEC.decode
registry['decoders']['generic']['IC_EE_SEC_STRT']                = IC_EE_SEC_STRT.description, IC_EE_SEC_STRT.decode
registry['decoders']['generic']['IC_EE_SEC_SZ']                  = IC_EE_SEC_SZ.description, IC_EE_SEC_SZ.decode
registry['decoders']['generic']['IC_EVENT_GLOBAL_CSR']           = IC_EVENT_GLOBAL_CSR.description, IC_EVENT_GLOBAL_CSR.decode
registry['decoders']['generic']['IC_EVENT_GLOBAL_STAT']          = IC_EVENT_GLOBAL_STAT.description, IC_EVENT_GLOBAL_STAT.decode
registry['decoders']['generic']['IC_EVENT_GLOBAL_STAT_1']        = IC_EVENT_GLOBAL_STAT_1.description, IC_EVENT_GLOBAL_STAT_1.decode
registry['decoders']['generic']['IC_FIFO_DEPTH']                 = IC_FIFO_DEPTH.description, IC_FIFO_DEPTH.decode
registry['decoders']['generic']['IC_FIFO_STATUS']                = IC_FIFO_STATUS.description, IC_FIFO_STATUS.decode
registry['decoders']['generic']['IC_FW_REV']                     = IC_FW_REV.description, IC_FW_REV.decode
registry['decoders']['generic']['IC_GSF_COLLECTOR_CSR']          = IC_GSF_COLLECTOR_CSR.description, IC_GSF_COLLECTOR_CSR.decode
registry['decoders']['generic']['IC_INV']                        = IC_INV.description, IC_INV.decode
registry['decoders']['generic']['IC_MASTER_CRC32']               = IC_MASTER_CRC32.description, IC_MASTER_CRC32.decode
registry['decoders']['generic']['IC_MEAS_CH_MAP']                = IC_MEAS_CH_MAP.description, IC_MEAS_CH_MAP.decode
registry['decoders']['generic']['IC_MEAS_CSR']                   = IC_MEAS_CSR.description, IC_MEAS_CSR.decode
registry['decoders']['generic']['IC_MEAS_DLY']                   = IC_MEAS_DLY.description, IC_MEAS_DLY.decode
registry['decoders']['generic']['IC_OMNI_URAM_INIT_CSR']         = IC_OMNI_URAM_INIT_CSR.description, IC_OMNI_URAM_INIT_CSR.decode
registry['decoders']['generic']['IC_PE_CNT']                     = IC_PE_CNT.description, IC_PE_CNT.decode
registry['decoders']['generic']['IC_PE_GN_CVA_PPMU_RNGD']        = IC_PE_GN_CVA_PPMU_RNGD.description, IC_PE_GN_CVA_PPMU_RNGD.decode
registry['decoders']['generic']['IC_PE_GN_CVB_PPMU_RNGD']        = IC_PE_GN_CVB_PPMU_RNGD.description, IC_PE_GN_CVB_PPMU_RNGD.decode
registry['decoders']['generic']['IC_PE_GN_V_FI_RNGD']            = IC_PE_GN_V_FI_RNGD.description, IC_PE_GN_V_FI_RNGD.decode
registry['decoders']['generic']['IC_PE_GN_V_FV_RNGD']            = IC_PE_GN_V_FV_RNGD.description, IC_PE_GN_V_FV_RNGD.decode
registry['decoders']['generic']['IC_PE_GRP_SEL']                 = IC_PE_GRP_SEL.description, IC_PE_GRP_SEL.decode
registry['decoders']['generic']['IC_PE_OFS_CVA_PPMU_RNGD']       = IC_PE_OFS_CVA_PPMU_RNGD.description, IC_PE_OFS_CVA_PPMU_RNGD.decode
registry['decoders']['generic']['IC_PE_OFS_CVB_PPMU_RNGD']       = IC_PE_OFS_CVB_PPMU_RNGD.description, IC_PE_OFS_CVB_PPMU_RNGD.decode
registry['decoders']['generic']['IC_PE_OFS_V_FI_RNGD']           = IC_PE_OFS_V_FI_RNGD.description, IC_PE_OFS_V_FI_RNGD.decode
registry['decoders']['generic']['IC_PE_OFS_V_FV_RNGD']           = IC_PE_OFS_V_FV_RNGD.description, IC_PE_OFS_V_FV_RNGD.decode
registry['decoders']['generic']['IC_PE_PMU_RNG_CTL']             = IC_PE_PMU_RNG_CTL.description, IC_PE_PMU_RNG_CTL.decode
registry['decoders']['generic']['IC_PG_STOP']                    = IC_PG_STOP.description, IC_PG_STOP.decode
registry['decoders']['generic']['IC_PG_STRT']                    = IC_PG_STRT.description, IC_PG_STRT.decode
registry['decoders']['generic']['IC_PMU_CFG']                    = IC_PMU_CFG.description, IC_PMU_CFG.decode
registry['decoders']['generic']['IC_PMU_I_RNG']                  = IC_PMU_I_RNG.description, IC_PMU_I_RNG.decode
registry['decoders']['generic']['IC_PMU_SEL']                    = IC_PMU_SEL.description, IC_PMU_SEL.decode
registry['decoders']['generic']['IC_PMU_V_RNG']                  = IC_PMU_V_RNG.description, IC_PMU_V_RNG.decode
registry['decoders']['generic']['IC_REV']                        = IC_REV.description, IC_REV.decode
registry['decoders']['generic']['IC_RST']                        = IC_RST.description, IC_RST.decode
registry['decoders']['generic']['IC_SCOP_TP1']                   = IC_SCOP_TP1.description, IC_SCOP_TP1.decode
registry['decoders']['generic']['IC_SCOP_TP2']                   = IC_SCOP_TP2.description, IC_SCOP_TP2.decode
registry['decoders']['generic']['IC_SF_BRD_LOOP_EN']             = IC_SF_BRD_LOOP_EN.description, IC_SF_BRD_LOOP_EN.decode
registry['decoders']['generic']['IC_SF_PIPE_DPTH']               = IC_SF_PIPE_DPTH.description, IC_SF_PIPE_DPTH.decode
registry['decoders']['generic']['IC_SIGNAL_ID']                  = IC_SIGNAL_ID.description, IC_SIGNAL_ID.decode
registry['decoders']['generic']['IC_SITE_ID']                    = IC_SITE_ID.description, IC_SITE_ID.decode
registry['decoders']['generic']['IC_SITE_QUAL']                  = IC_SITE_QUAL.description, IC_SITE_QUAL.decode
registry['decoders']['generic']['IC_SRDS_BSY']                   = IC_SRDS_BSY.description, IC_SRDS_BSY.decode
registry['decoders']['generic']['IC_TIMER1']                     = IC_TIMER1.description, IC_TIMER1.decode
registry['decoders']['generic']['IC_TIMER2']                     = IC_TIMER2.description, IC_TIMER2.decode
registry['decoders']['generic']['IC_TIMER3']                     = IC_TIMER3.description, IC_TIMER3.decode
registry['decoders']['generic']['IC_TIMER3_RST']                 = IC_TIMER3_RST.description, IC_TIMER3_RST.decode
registry['decoders']['generic']['IC_TMU_FC_RANGE']               = IC_TMU_FC_RANGE.description, IC_TMU_FC_RANGE.decode
registry['decoders']['generic']['IC_TMU_FC_START']               = IC_TMU_FC_START.description, IC_TMU_FC_START.decode
registry['decoders']['generic']['IC_TMU_FC_STATUS']              = IC_TMU_FC_STATUS.description, IC_TMU_FC_STATUS.decode
registry['decoders']['generic']['IC_TMU_FC_VALUE']               = IC_TMU_FC_VALUE.description, IC_TMU_FC_VALUE.decode
registry['decoders']['generic']['IC_TMU_INTC_START']             = IC_TMU_INTC_START.description, IC_TMU_INTC_START.decode
registry['decoders']['generic']['IC_TMU_INTC_STATUS']            = IC_TMU_INTC_STATUS.description, IC_TMU_INTC_STATUS.decode
registry['decoders']['generic']['IC_TMU_INTC_VALUE']             = IC_TMU_INTC_VALUE.description, IC_TMU_INTC_VALUE.decode
registry['decoders']['generic']['IC_TMU_SEL_A']                  = IC_TMU_SEL_A.description, IC_TMU_SEL_A.decode
registry['decoders']['generic']['IC_TMU_SEL_B']                  = IC_TMU_SEL_B.description, IC_TMU_SEL_B.decode
registry['decoders']['generic']['IC_TSSR_CSR']                   = IC_TSSR_CSR.description, IC_TSSR_CSR.decode
registry['decoders']['generic']['IC_TSSR_FSET_MAP']              = IC_TSSR_FSET_MAP.description, IC_TSSR_FSET_MAP.decode
registry['decoders']['generic']['IC_TSSR_MEMORY_SIZE']           = IC_TSSR_MEMORY_SIZE.description, IC_TSSR_MEMORY_SIZE.decode
registry['decoders']['generic']['IC_TSSR_TSET_MAP']              = IC_TSSR_TSET_MAP.description, IC_TSSR_TSET_MAP.decode
registry['decoders']['generic']['IC_VMC0_EVENT_IO_CTRL']         = IC_VMC0_EVENT_IO_CTRL.description, IC_VMC0_EVENT_IO_CTRL.decode
registry['decoders']['generic']['IC_VMC0_EVENT_IO_CTRL_1']       = IC_VMC0_EVENT_IO_CTRL_1.description, IC_VMC0_EVENT_IO_CTRL_1.decode
registry['decoders']['generic']['IC_VMC1_EVENT_IO_CTRL']         = IC_VMC1_EVENT_IO_CTRL.description, IC_VMC1_EVENT_IO_CTRL.decode
registry['decoders']['generic']['IC_VMC1_EVENT_IO_CTRL_1']       = IC_VMC1_EVENT_IO_CTRL_1.description, IC_VMC1_EVENT_IO_CTRL_1.decode
registry['decoders']['generic']['IC_VPM_XFER_CONTROL']           = IC_VPM_XFER_CONTROL.description, IC_VPM_XFER_CONTROL.decode
registry['decoders']['generic']['IC_VPM_XFER_DEST0']             = IC_VPM_XFER_DEST0.description, IC_VPM_XFER_DEST0.decode
registry['decoders']['generic']['IC_VPM_XFER_DEST1']             = IC_VPM_XFER_DEST1.description, IC_VPM_XFER_DEST1.decode
registry['decoders']['generic']['IC_VP_MAP_RAM']                 = IC_VP_MAP_RAM.description, IC_VP_MAP_RAM.decode
registry['decoders']['generic']['IC_VP_MAP_RAM1']                = IC_VP_MAP_RAM1.description, IC_VP_MAP_RAM1.decode
registry['decoders']['generic']['IC_VP_MAP_RAM2']                = IC_VP_MAP_RAM2.description, IC_VP_MAP_RAM2.decode
registry['decoders']['generic']['IC_VP_MAP_RAM3']                = IC_VP_MAP_RAM3.description, IC_VP_MAP_RAM3.decode
registry['decoders']['generic']['OM_CH_REG']                     = OM_CH_REG.description, OM_CH_REG.decode
registry['decoders']['generic']['OM_DUM']                        = OM_DUM.description, OM_DUM.decode
registry['decoders']['generic']['OM_INV_RD']                     = OM_INV_RD.description, OM_INV_RD.decode
registry['decoders']['generic']['OM_PG_STOP']                    = OM_PG_STOP.description, OM_PG_STOP.decode
registry['decoders']['generic']['OM_PG_STRT']                    = OM_PG_STRT.description, OM_PG_STRT.decode
registry['decoders']['generic']['OM_VP_RAM0']                    = OM_VP_RAM0.description, OM_VP_RAM0.decode
registry['decoders']['generic']['OM_VP_RAM1']                    = OM_VP_RAM1.description, OM_VP_RAM1.decode
registry['decoders']['generic']['PE_CENT_MNTR']                  = PE_CENT_MNTR.description, PE_CENT_MNTR.decode
registry['decoders']['generic']['PE_COMP_A_DSK']                 = PE_COMP_A_DSK.description, PE_COMP_A_DSK.decode
registry['decoders']['generic']['PE_COMP_A_FEAD']                = PE_COMP_A_FEAD.description, PE_COMP_A_FEAD.decode
registry['decoders']['generic']['PE_COMP_B_DSK']                 = PE_COMP_B_DSK.description, PE_COMP_B_DSK.decode
registry['decoders']['generic']['PE_COMP_B_FEAD']                = PE_COMP_B_FEAD.description, PE_COMP_B_FEAD.decode
registry['decoders']['generic']['PE_COMP_CFG']                   = PE_COMP_CFG.description, PE_COMP_CFG.decode
registry['decoders']['generic']['PE_COMP_DIAG']                  = PE_COMP_DIAG.description, PE_COMP_DIAG.decode
registry['decoders']['generic']['PE_CPU_FORCE']                  = PE_CPU_FORCE.description, PE_CPU_FORCE.decode
registry['decoders']['generic']['PE_DIE_ID']                     = PE_DIE_ID.description, PE_DIE_ID.decode
registry['decoders']['generic']['PE_DRV_CFG']                    = PE_DRV_CFG.description, PE_DRV_CFG.decode
registry['decoders']['generic']['PE_DRV_CNTL']                   = PE_DRV_CNTL.description, PE_DRV_CNTL.decode
registry['decoders']['generic']['PE_DRV_DIN_T']                  = PE_DRV_DIN_T.description, PE_DRV_DIN_T.decode
registry['decoders']['generic']['PE_DRV_DOUT_T']                 = PE_DRV_DOUT_T.description, PE_DRV_DOUT_T.decode
registry['decoders']['generic']['PE_D_DSK']                      = PE_D_DSK.description, PE_D_DSK.decode
registry['decoders']['generic']['PE_D_FEAD']                     = PE_D_FEAD.description, PE_D_FEAD.decode
registry['decoders']['generic']['PE_EN_DSK']                     = PE_EN_DSK.description, PE_EN_DSK.decode
registry['decoders']['generic']['PE_EN_FEAD']                    = PE_EN_FEAD.description, PE_EN_FEAD.decode
registry['decoders']['generic']['PE_GN_CVA']                     = PE_GN_CVA.description, PE_GN_CVA.decode
registry['decoders']['generic']['PE_GN_CVA_PPMU']                = PE_GN_CVA_PPMU.description, PE_GN_CVA_PPMU.decode
registry['decoders']['generic']['PE_GN_CVB']                     = PE_GN_CVB.description, PE_GN_CVB.decode
registry['decoders']['generic']['PE_GN_CVB_PPMU']                = PE_GN_CVB_PPMU.description, PE_GN_CVB_PPMU.decode
registry['decoders']['generic']['PE_GN_DAC_CFG0']                = PE_GN_DAC_CFG0.description, PE_GN_DAC_CFG0.decode
registry['decoders']['generic']['PE_GN_DAC_CFG1']                = PE_GN_DAC_CFG1.description, PE_GN_DAC_CFG1.decode
registry['decoders']['generic']['PE_GN_DVH']                     = PE_GN_DVH.description, PE_GN_DVH.decode
registry['decoders']['generic']['PE_GN_DVL']                     = PE_GN_DVL.description, PE_GN_DVL.decode
registry['decoders']['generic']['PE_GN_VTT']                     = PE_GN_VTT.description, PE_GN_VTT.decode
registry['decoders']['generic']['PE_GN_V_CL_HI']                 = PE_GN_V_CL_HI.description, PE_GN_V_CL_HI.decode
registry['decoders']['generic']['PE_GN_V_CL_LO']                 = PE_GN_V_CL_LO.description, PE_GN_V_CL_LO.decode
registry['decoders']['generic']['PE_GN_V_FI']                    = PE_GN_V_FI.description, PE_GN_V_FI.decode
registry['decoders']['generic']['PE_GN_V_FV']                    = PE_GN_V_FV.description, PE_GN_V_FV.decode
registry['decoders']['generic']['PE_LOOP_EN']                    = PE_LOOP_EN.description, PE_LOOP_EN.decode
registry['decoders']['generic']['PE_LVL_CVA']                    = PE_LVL_CVA.description, PE_LVL_CVA.decode
registry['decoders']['generic']['PE_LVL_CVA_PPMU']               = PE_LVL_CVA_PPMU.description, PE_LVL_CVA_PPMU.decode
registry['decoders']['generic']['PE_LVL_CVB']                    = PE_LVL_CVB.description, PE_LVL_CVB.decode
registry['decoders']['generic']['PE_LVL_CVB_PPMU']               = PE_LVL_CVB_PPMU.description, PE_LVL_CVB_PPMU.decode
registry['decoders']['generic']['PE_LVL_DAC_CFG0']               = PE_LVL_DAC_CFG0.description, PE_LVL_DAC_CFG0.decode
registry['decoders']['generic']['PE_LVL_DAC_CFG1']               = PE_LVL_DAC_CFG1.description, PE_LVL_DAC_CFG1.decode
registry['decoders']['generic']['PE_LVL_DVH']                    = PE_LVL_DVH.description, PE_LVL_DVH.decode
registry['decoders']['generic']['PE_LVL_DVL']                    = PE_LVL_DVL.description, PE_LVL_DVL.decode
registry['decoders']['generic']['PE_LVL_VTT']                    = PE_LVL_VTT.description, PE_LVL_VTT.decode
registry['decoders']['generic']['PE_LVL_V_CL_HI']                = PE_LVL_V_CL_HI.description, PE_LVL_V_CL_HI.decode
registry['decoders']['generic']['PE_LVL_V_CL_LO']                = PE_LVL_V_CL_LO.description, PE_LVL_V_CL_LO.decode
registry['decoders']['generic']['PE_LVL_V_FI']                   = PE_LVL_V_FI.description, PE_LVL_V_FI.decode
registry['decoders']['generic']['PE_LVL_V_FV']                   = PE_LVL_V_FV.description, PE_LVL_V_FV.decode
registry['decoders']['generic']['PE_MID_DAC_CAL']                = PE_MID_DAC_CAL.description, PE_MID_DAC_CAL.decode
registry['decoders']['generic']['PE_OFS_CVA']                    = PE_OFS_CVA.description, PE_OFS_CVA.decode
registry['decoders']['generic']['PE_OFS_CVA_PPMU']               = PE_OFS_CVA_PPMU.description, PE_OFS_CVA_PPMU.decode
registry['decoders']['generic']['PE_OFS_CVB']                    = PE_OFS_CVB.description, PE_OFS_CVB.decode
registry['decoders']['generic']['PE_OFS_CVB_PPMU']               = PE_OFS_CVB_PPMU.description, PE_OFS_CVB_PPMU.decode
registry['decoders']['generic']['PE_OFS_DAC_CFG0']               = PE_OFS_DAC_CFG0.description, PE_OFS_DAC_CFG0.decode
registry['decoders']['generic']['PE_OFS_DAC_CFG1']               = PE_OFS_DAC_CFG1.description, PE_OFS_DAC_CFG1.decode
registry['decoders']['generic']['PE_OFS_DVH']                    = PE_OFS_DVH.description, PE_OFS_DVH.decode
registry['decoders']['generic']['PE_OFS_DVL']                    = PE_OFS_DVL.description, PE_OFS_DVL.decode
registry['decoders']['generic']['PE_OFS_VTT']                    = PE_OFS_VTT.description, PE_OFS_VTT.decode
registry['decoders']['generic']['PE_OFS_V_CL_HI']                = PE_OFS_V_CL_HI.description, PE_OFS_V_CL_HI.decode
registry['decoders']['generic']['PE_OFS_V_CL_LO']                = PE_OFS_V_CL_LO.description, PE_OFS_V_CL_LO.decode
registry['decoders']['generic']['PE_OFS_V_FI']                   = PE_OFS_V_FI.description, PE_OFS_V_FI.decode
registry['decoders']['generic']['PE_OFS_V_FV']                   = PE_OFS_V_FV.description, PE_OFS_V_FV.decode
registry['decoders']['generic']['PE_PLL']                        = PE_PLL.description, PE_PLL.decode
registry['decoders']['generic']['PE_PPMU_CFG']                   = PE_PPMU_CFG.description, PE_PPMU_CFG.decode
registry['decoders']['generic']['PE_PPMU_DIAG']                  = PE_PPMU_DIAG.description, PE_PPMU_DIAG.decode
registry['decoders']['generic']['PE_PPMU_EXT_F_S']               = PE_PPMU_EXT_F_S.description, PE_PPMU_EXT_F_S.decode
registry['decoders']['generic']['PE_PPMU_IR']                    = PE_PPMU_IR.description, PE_PPMU_IR.decode
registry['decoders']['generic']['PE_PPMU_VR']                    = PE_PPMU_VR.description, PE_PPMU_VR.decode
registry['decoders']['generic']['PE_RST']                        = PE_RST.description, PE_RST.decode
registry['decoders']['generic']['PE_UPPER_DAC_CAL']              = PE_UPPER_DAC_CAL.description, PE_UPPER_DAC_CAL.decode
registry['decoders']['generic']['PG_ANC_ACML_OVFL']              = PG_ANC_ACML_OVFL.description, PG_ANC_ACML_OVFL.decode
registry['decoders']['generic']['PG_ANC_ACML_RAM']               = PG_ANC_ACML_RAM.description, PG_ANC_ACML_RAM.decode
registry['decoders']['generic']['PG_ANC_ACML_RAM_ADDR']          = PG_ANC_ACML_RAM_ADDR.description, PG_ANC_ACML_RAM_ADDR.decode
registry['decoders']['generic']['PG_ANC_BSY_BACK_DEL']           = PG_ANC_BSY_BACK_DEL.description, PG_ANC_BSY_BACK_DEL.decode
registry['decoders']['generic']['PG_ANC_BSY_BACK_OUT_DEL']       = PG_ANC_BSY_BACK_OUT_DEL.description, PG_ANC_BSY_BACK_OUT_DEL.decode
registry['decoders']['generic']['PG_ANC_BSY_CLCT']               = PG_ANC_BSY_CLCT.description, PG_ANC_BSY_CLCT.decode
registry['decoders']['generic']['PG_ANC_BSY_DEL']                = PG_ANC_BSY_DEL.description, PG_ANC_BSY_DEL.decode
registry['decoders']['generic']['PG_ANC_BSY_END']                = PG_ANC_BSY_END.description, PG_ANC_BSY_END.decode
registry['decoders']['generic']['PG_ANC_BSY_IN_BACK_REG']        = PG_ANC_BSY_IN_BACK_REG.description, PG_ANC_BSY_IN_BACK_REG.decode
registry['decoders']['generic']['PG_ANC_BSY_IN_DEL']             = PG_ANC_BSY_IN_DEL.description, PG_ANC_BSY_IN_DEL.decode
registry['decoders']['generic']['PG_ANC_BSY_OUT_REG']            = PG_ANC_BSY_OUT_REG.description, PG_ANC_BSY_OUT_REG.decode
registry['decoders']['generic']['PG_ANC_BSY_STRT']               = PG_ANC_BSY_STRT.description, PG_ANC_BSY_STRT.decode
registry['decoders']['generic']['PG_ARM_ADD_M_CMP0']             = PG_ARM_ADD_M_CMP0.description, PG_ARM_ADD_M_CMP0.decode
registry['decoders']['generic']['PG_ARM_ADD_M_CMP1']             = PG_ARM_ADD_M_CMP1.description, PG_ARM_ADD_M_CMP1.decode
registry['decoders']['generic']['PG_ARM_ADD_M_EN']               = PG_ARM_ADD_M_EN.description, PG_ARM_ADD_M_EN.decode
registry['decoders']['generic']['PG_ARM_ADD_N_CMP0']             = PG_ARM_ADD_N_CMP0.description, PG_ARM_ADD_N_CMP0.decode
registry['decoders']['generic']['PG_ARM_ADD_N_CMP1']             = PG_ARM_ADD_N_CMP1.description, PG_ARM_ADD_N_CMP1.decode
registry['decoders']['generic']['PG_ARM_ADD_N_EN']               = PG_ARM_ADD_N_EN.description, PG_ARM_ADD_N_EN.decode
registry['decoders']['generic']['PG_ARM_CYC_CMP']                = PG_ARM_CYC_CMP.description, PG_ARM_CYC_CMP.decode
registry['decoders']['generic']['PG_ARM_CYC_EN']                 = PG_ARM_CYC_EN.description, PG_ARM_CYC_EN.decode
registry['decoders']['generic']['PG_ARM_DAT_M_CMP0']             = PG_ARM_DAT_M_CMP0.description, PG_ARM_DAT_M_CMP0.decode
registry['decoders']['generic']['PG_ARM_DAT_M_CMP1']             = PG_ARM_DAT_M_CMP1.description, PG_ARM_DAT_M_CMP1.decode
registry['decoders']['generic']['PG_ARM_DAT_M_EN']               = PG_ARM_DAT_M_EN.description, PG_ARM_DAT_M_EN.decode
registry['decoders']['generic']['PG_ARM_DAT_N_CMP0']             = PG_ARM_DAT_N_CMP0.description, PG_ARM_DAT_N_CMP0.decode
registry['decoders']['generic']['PG_ARM_DAT_N_CMP1']             = PG_ARM_DAT_N_CMP1.description, PG_ARM_DAT_N_CMP1.decode
registry['decoders']['generic']['PG_ARM_DAT_N_EN']               = PG_ARM_DAT_N_EN.description, PG_ARM_DAT_N_EN.decode
registry['decoders']['generic']['PG_ARM_LC0_CMP']                = PG_ARM_LC0_CMP.description, PG_ARM_LC0_CMP.decode
registry['decoders']['generic']['PG_ARM_LC0_EN']                 = PG_ARM_LC0_EN.description, PG_ARM_LC0_EN.decode
registry['decoders']['generic']['PG_ARM_LC1_CMP']                = PG_ARM_LC1_CMP.description, PG_ARM_LC1_CMP.decode
registry['decoders']['generic']['PG_ARM_LC1_EN']                 = PG_ARM_LC1_EN.description, PG_ARM_LC1_EN.decode
registry['decoders']['generic']['PG_ARM_LC2_CMP']                = PG_ARM_LC2_CMP.description, PG_ARM_LC2_CMP.decode
registry['decoders']['generic']['PG_ARM_LC2_EN']                 = PG_ARM_LC2_EN.description, PG_ARM_LC2_EN.decode
registry['decoders']['generic']['PG_ARM_LC3_CMP']                = PG_ARM_LC3_CMP.description, PG_ARM_LC3_CMP.decode
registry['decoders']['generic']['PG_ARM_LC3_EN']                 = PG_ARM_LC3_EN.description, PG_ARM_LC3_EN.decode
registry['decoders']['generic']['PG_ARM_LVM_ADD_CMP']            = PG_ARM_LVM_ADD_CMP.description, PG_ARM_LVM_ADD_CMP.decode
registry['decoders']['generic']['PG_ARM_LVM_ADD_EN']             = PG_ARM_LVM_ADD_EN.description, PG_ARM_LVM_ADD_EN.decode
registry['decoders']['generic']['PG_ARM_LVM_CYC_CMP']            = PG_ARM_LVM_CYC_CMP.description, PG_ARM_LVM_CYC_CMP.decode
registry['decoders']['generic']['PG_ARM_LVM_CYC_EN']             = PG_ARM_LVM_CYC_EN.description, PG_ARM_LVM_CYC_EN.decode
registry['decoders']['generic']['PG_ARM_MAT_CMP']                = PG_ARM_MAT_CMP.description, PG_ARM_MAT_CMP.decode
registry['decoders']['generic']['PG_ARM_MAT_EN']                 = PG_ARM_MAT_EN.description, PG_ARM_MAT_EN.decode
registry['decoders']['generic']['PG_ARM_MOD']                    = PG_ARM_MOD.description, PG_ARM_MOD.decode
registry['decoders']['generic']['PG_ARM_REF_CMP']                = PG_ARM_REF_CMP.description, PG_ARM_REF_CMP.decode
registry['decoders']['generic']['PG_ARM_REF_EN']                 = PG_ARM_REF_EN.description, PG_ARM_REF_EN.decode
registry['decoders']['generic']['PG_ARM_RPT_CMP']                = PG_ARM_RPT_CMP.description, PG_ARM_RPT_CMP.decode
registry['decoders']['generic']['PG_ARM_RPT_EN']                 = PG_ARM_RPT_EN.description, PG_ARM_RPT_EN.decode
registry['decoders']['generic']['PG_ARM_STK_CMP']                = PG_ARM_STK_CMP.description, PG_ARM_STK_CMP.decode
registry['decoders']['generic']['PG_ARM_STK_EN']                 = PG_ARM_STK_EN.description, PG_ARM_STK_EN.decode
registry['decoders']['generic']['PG_ARM_URAM_CMP']               = PG_ARM_URAM_CMP.description, PG_ARM_URAM_CMP.decode
registry['decoders']['generic']['PG_ARM_URAM_EN']                = PG_ARM_URAM_EN.description, PG_ARM_URAM_EN.decode
registry['decoders']['generic']['PG_BAD_BLK_RAM0']               = PG_BAD_BLK_RAM0.description, PG_BAD_BLK_RAM0.decode
registry['decoders']['generic']['PG_BAD_BLK_RAM1']               = PG_BAD_BLK_RAM1.description, PG_BAD_BLK_RAM1.decode
registry['decoders']['generic']['PG_BLK_CNTR_SEL0']              = PG_BLK_CNTR_SEL0.description, PG_BLK_CNTR_SEL0.decode
registry['decoders']['generic']['PG_BLK_CNTR_SEL1']              = PG_BLK_CNTR_SEL1.description, PG_BLK_CNTR_SEL1.decode
registry['decoders']['generic']['PG_BLK_FAIL_CFG0']              = PG_BLK_FAIL_CFG0.description, PG_BLK_FAIL_CFG0.decode
registry['decoders']['generic']['PG_BLK_FAIL_CFG1']              = PG_BLK_FAIL_CFG1.description, PG_BLK_FAIL_CFG1.decode
registry['decoders']['generic']['PG_BLK_MD_EN']                  = PG_BLK_MD_EN.description, PG_BLK_MD_EN.decode
registry['decoders']['generic']['PG_BLK_PFSF_SEL']               = PG_BLK_PFSF_SEL.description, PG_BLK_PFSF_SEL.decode
registry['decoders']['generic']['PG_BRA_COND0']                  = PG_BRA_COND0.description, PG_BRA_COND0.decode
registry['decoders']['generic']['PG_BRA_COND1']                  = PG_BRA_COND1.description, PG_BRA_COND1.decode
registry['decoders']['generic']['PG_CG_AX']                      = PG_CG_AX.description, PG_CG_AX.decode
registry['decoders']['generic']['PG_CG_AY']                      = PG_CG_AY.description, PG_CG_AY.decode
registry['decoders']['generic']['PG_CG_AZ']                      = PG_CG_AZ.description, PG_CG_AZ.decode
registry['decoders']['generic']['PG_CG_BX']                      = PG_CG_BX.description, PG_CG_BX.decode
registry['decoders']['generic']['PG_CG_BY']                      = PG_CG_BY.description, PG_CG_BY.decode
registry['decoders']['generic']['PG_CG_BZ']                      = PG_CG_BZ.description, PG_CG_BZ.decode
registry['decoders']['generic']['PG_CG_CMP_AX']                  = PG_CG_CMP_AX.description, PG_CG_CMP_AX.decode
registry['decoders']['generic']['PG_CG_CMP_AY']                  = PG_CG_CMP_AY.description, PG_CG_CMP_AY.decode
registry['decoders']['generic']['PG_CG_CMP_AZ']                  = PG_CG_CMP_AZ.description, PG_CG_CMP_AZ.decode
registry['decoders']['generic']['PG_CG_CMP_BX']                  = PG_CG_CMP_BX.description, PG_CG_CMP_BX.decode
registry['decoders']['generic']['PG_CG_CMP_BY']                  = PG_CG_CMP_BY.description, PG_CG_CMP_BY.decode
registry['decoders']['generic']['PG_CG_CMP_BZ']                  = PG_CG_CMP_BZ.description, PG_CG_CMP_BZ.decode
registry['decoders']['generic']['PG_CG_CMP_CX']                  = PG_CG_CMP_CX.description, PG_CG_CMP_CX.decode
registry['decoders']['generic']['PG_CG_CMP_CY']                  = PG_CG_CMP_CY.description, PG_CG_CMP_CY.decode
registry['decoders']['generic']['PG_CG_CMP_CZ']                  = PG_CG_CMP_CZ.description, PG_CG_CMP_CZ.decode
registry['decoders']['generic']['PG_CG_CMP_DX']                  = PG_CG_CMP_DX.description, PG_CG_CMP_DX.decode
registry['decoders']['generic']['PG_CG_CMP_DY']                  = PG_CG_CMP_DY.description, PG_CG_CMP_DY.decode
registry['decoders']['generic']['PG_CG_CMP_DZ']                  = PG_CG_CMP_DZ.description, PG_CG_CMP_DZ.decode
registry['decoders']['generic']['PG_CG_CMP_EX']                  = PG_CG_CMP_EX.description, PG_CG_CMP_EX.decode
registry['decoders']['generic']['PG_CG_CMP_EY']                  = PG_CG_CMP_EY.description, PG_CG_CMP_EY.decode
registry['decoders']['generic']['PG_CG_CMP_EZ']                  = PG_CG_CMP_EZ.description, PG_CG_CMP_EZ.decode
registry['decoders']['generic']['PG_CG_CMP_FX']                  = PG_CG_CMP_FX.description, PG_CG_CMP_FX.decode
registry['decoders']['generic']['PG_CG_CMP_FY']                  = PG_CG_CMP_FY.description, PG_CG_CMP_FY.decode
registry['decoders']['generic']['PG_CG_CMP_FZ']                  = PG_CG_CMP_FZ.description, PG_CG_CMP_FZ.decode
registry['decoders']['generic']['PG_CG_CX']                      = PG_CG_CX.description, PG_CG_CX.decode
registry['decoders']['generic']['PG_CG_CY']                      = PG_CG_CY.description, PG_CG_CY.decode
registry['decoders']['generic']['PG_CG_CZ']                      = PG_CG_CZ.description, PG_CG_CZ.decode
registry['decoders']['generic']['PG_CG_DX']                      = PG_CG_DX.description, PG_CG_DX.decode
registry['decoders']['generic']['PG_CG_DY']                      = PG_CG_DY.description, PG_CG_DY.decode
registry['decoders']['generic']['PG_CG_DZ']                      = PG_CG_DZ.description, PG_CG_DZ.decode
registry['decoders']['generic']['PG_CG_EN_AX']                   = PG_CG_EN_AX.description, PG_CG_EN_AX.decode
registry['decoders']['generic']['PG_CG_EN_AY']                   = PG_CG_EN_AY.description, PG_CG_EN_AY.decode
registry['decoders']['generic']['PG_CG_EN_AZ']                   = PG_CG_EN_AZ.description, PG_CG_EN_AZ.decode
registry['decoders']['generic']['PG_CG_EN_BX']                   = PG_CG_EN_BX.description, PG_CG_EN_BX.decode
registry['decoders']['generic']['PG_CG_EN_BY']                   = PG_CG_EN_BY.description, PG_CG_EN_BY.decode
registry['decoders']['generic']['PG_CG_EN_BZ']                   = PG_CG_EN_BZ.description, PG_CG_EN_BZ.decode
registry['decoders']['generic']['PG_CG_EN_CX']                   = PG_CG_EN_CX.description, PG_CG_EN_CX.decode
registry['decoders']['generic']['PG_CG_EN_CY']                   = PG_CG_EN_CY.description, PG_CG_EN_CY.decode
registry['decoders']['generic']['PG_CG_EN_CZ']                   = PG_CG_EN_CZ.description, PG_CG_EN_CZ.decode
registry['decoders']['generic']['PG_CG_EN_DX']                   = PG_CG_EN_DX.description, PG_CG_EN_DX.decode
registry['decoders']['generic']['PG_CG_EN_DY']                   = PG_CG_EN_DY.description, PG_CG_EN_DY.decode
registry['decoders']['generic']['PG_CG_EN_DZ']                   = PG_CG_EN_DZ.description, PG_CG_EN_DZ.decode
registry['decoders']['generic']['PG_CG_EN_EX']                   = PG_CG_EN_EX.description, PG_CG_EN_EX.decode
registry['decoders']['generic']['PG_CG_EN_EY']                   = PG_CG_EN_EY.description, PG_CG_EN_EY.decode
registry['decoders']['generic']['PG_CG_EN_EZ']                   = PG_CG_EN_EZ.description, PG_CG_EN_EZ.decode
registry['decoders']['generic']['PG_CG_EN_FX']                   = PG_CG_EN_FX.description, PG_CG_EN_FX.decode
registry['decoders']['generic']['PG_CG_EN_FY']                   = PG_CG_EN_FY.description, PG_CG_EN_FY.decode
registry['decoders']['generic']['PG_CG_EN_FZ']                   = PG_CG_EN_FZ.description, PG_CG_EN_FZ.decode
registry['decoders']['generic']['PG_CG_EX']                      = PG_CG_EX.description, PG_CG_EX.decode
registry['decoders']['generic']['PG_CG_EY']                      = PG_CG_EY.description, PG_CG_EY.decode
registry['decoders']['generic']['PG_CG_EZ']                      = PG_CG_EZ.description, PG_CG_EZ.decode
registry['decoders']['generic']['PG_CG_FX']                      = PG_CG_FX.description, PG_CG_FX.decode
registry['decoders']['generic']['PG_CG_FY']                      = PG_CG_FY.description, PG_CG_FY.decode
registry['decoders']['generic']['PG_CG_FZ']                      = PG_CG_FZ.description, PG_CG_FZ.decode
registry['decoders']['generic']['PG_CG_IDX_AX']                  = PG_CG_IDX_AX.description, PG_CG_IDX_AX.decode
registry['decoders']['generic']['PG_CG_IDX_AY']                  = PG_CG_IDX_AY.description, PG_CG_IDX_AY.decode
registry['decoders']['generic']['PG_CG_IDX_AZ']                  = PG_CG_IDX_AZ.description, PG_CG_IDX_AZ.decode
registry['decoders']['generic']['PG_CG_IDX_BX']                  = PG_CG_IDX_BX.description, PG_CG_IDX_BX.decode
registry['decoders']['generic']['PG_CG_IDX_BY']                  = PG_CG_IDX_BY.description, PG_CG_IDX_BY.decode
registry['decoders']['generic']['PG_CG_IDX_BZ']                  = PG_CG_IDX_BZ.description, PG_CG_IDX_BZ.decode
registry['decoders']['generic']['PG_CG_IDX_CX']                  = PG_CG_IDX_CX.description, PG_CG_IDX_CX.decode
registry['decoders']['generic']['PG_CG_IDX_CY']                  = PG_CG_IDX_CY.description, PG_CG_IDX_CY.decode
registry['decoders']['generic']['PG_CG_IDX_CZ']                  = PG_CG_IDX_CZ.description, PG_CG_IDX_CZ.decode
registry['decoders']['generic']['PG_CG_IDX_DX']                  = PG_CG_IDX_DX.description, PG_CG_IDX_DX.decode
registry['decoders']['generic']['PG_CG_IDX_DY']                  = PG_CG_IDX_DY.description, PG_CG_IDX_DY.decode
registry['decoders']['generic']['PG_CG_IDX_DZ']                  = PG_CG_IDX_DZ.description, PG_CG_IDX_DZ.decode
registry['decoders']['generic']['PG_CG_IDX_EX']                  = PG_CG_IDX_EX.description, PG_CG_IDX_EX.decode
registry['decoders']['generic']['PG_CG_IDX_EY']                  = PG_CG_IDX_EY.description, PG_CG_IDX_EY.decode
registry['decoders']['generic']['PG_CG_IDX_EZ']                  = PG_CG_IDX_EZ.description, PG_CG_IDX_EZ.decode
registry['decoders']['generic']['PG_CG_IDX_FX']                  = PG_CG_IDX_FX.description, PG_CG_IDX_FX.decode
registry['decoders']['generic']['PG_CG_IDX_FY']                  = PG_CG_IDX_FY.description, PG_CG_IDX_FY.decode
registry['decoders']['generic']['PG_CG_IDX_FZ']                  = PG_CG_IDX_FZ.description, PG_CG_IDX_FZ.decode
registry['decoders']['generic']['PG_CG_PRE_AX']                  = PG_CG_PRE_AX.description, PG_CG_PRE_AX.decode
registry['decoders']['generic']['PG_CG_PRE_AY']                  = PG_CG_PRE_AY.description, PG_CG_PRE_AY.decode
registry['decoders']['generic']['PG_CG_PRE_AZ']                  = PG_CG_PRE_AZ.description, PG_CG_PRE_AZ.decode
registry['decoders']['generic']['PG_CG_PRE_BX']                  = PG_CG_PRE_BX.description, PG_CG_PRE_BX.decode
registry['decoders']['generic']['PG_CG_PRE_BY']                  = PG_CG_PRE_BY.description, PG_CG_PRE_BY.decode
registry['decoders']['generic']['PG_CG_PRE_BZ']                  = PG_CG_PRE_BZ.description, PG_CG_PRE_BZ.decode
registry['decoders']['generic']['PG_CG_PRE_CX']                  = PG_CG_PRE_CX.description, PG_CG_PRE_CX.decode
registry['decoders']['generic']['PG_CG_PRE_CY']                  = PG_CG_PRE_CY.description, PG_CG_PRE_CY.decode
registry['decoders']['generic']['PG_CG_PRE_CZ']                  = PG_CG_PRE_CZ.description, PG_CG_PRE_CZ.decode
registry['decoders']['generic']['PG_CG_PRE_DX']                  = PG_CG_PRE_DX.description, PG_CG_PRE_DX.decode
registry['decoders']['generic']['PG_CG_PRE_DY']                  = PG_CG_PRE_DY.description, PG_CG_PRE_DY.decode
registry['decoders']['generic']['PG_CG_PRE_DZ']                  = PG_CG_PRE_DZ.description, PG_CG_PRE_DZ.decode
registry['decoders']['generic']['PG_CG_PRE_EX']                  = PG_CG_PRE_EX.description, PG_CG_PRE_EX.decode
registry['decoders']['generic']['PG_CG_PRE_EY']                  = PG_CG_PRE_EY.description, PG_CG_PRE_EY.decode
registry['decoders']['generic']['PG_CG_PRE_EZ']                  = PG_CG_PRE_EZ.description, PG_CG_PRE_EZ.decode
registry['decoders']['generic']['PG_CG_PRE_FX']                  = PG_CG_PRE_FX.description, PG_CG_PRE_FX.decode
registry['decoders']['generic']['PG_CG_PRE_FY']                  = PG_CG_PRE_FY.description, PG_CG_PRE_FY.decode
registry['decoders']['generic']['PG_CG_PRE_FZ']                  = PG_CG_PRE_FZ.description, PG_CG_PRE_FZ.decode
registry['decoders']['generic']['PG_CLR_FLG0']                   = PG_CLR_FLG0.description, PG_CLR_FLG0.decode
registry['decoders']['generic']['PG_CLR_FLG1']                   = PG_CLR_FLG1.description, PG_CLR_FLG1.decode
registry['decoders']['generic']['PG_COM_RAM0']                   = PG_COM_RAM0.description, PG_COM_RAM0.decode
registry['decoders']['generic']['PG_COM_RAM1']                   = PG_COM_RAM1.description, PG_COM_RAM1.decode
registry['decoders']['generic']['PG_COM_RAM_ADD_CNTR']           = PG_COM_RAM_ADD_CNTR.description, PG_COM_RAM_ADD_CNTR.decode
registry['decoders']['generic']['PG_CYC_CMP']                    = PG_CYC_CMP.description, PG_CYC_CMP.decode
registry['decoders']['generic']['PG_CYC_CMP_STOP_EN']            = PG_CYC_CMP_STOP_EN.description, PG_CYC_CMP_STOP_EN.decode
registry['decoders']['generic']['PG_CYC_CNTR']                   = PG_CYC_CNTR.description, PG_CYC_CNTR.decode
registry['decoders']['generic']['PG_CYC_MOD']                    = PG_CYC_MOD.description, PG_CYC_MOD.decode
registry['decoders']['generic']['PG_DBG_CMP']                    = PG_DBG_CMP.description, PG_DBG_CMP.decode
registry['decoders']['generic']['PG_DBG_MOD']                    = PG_DBG_MOD.description, PG_DBG_MOD.decode
registry['decoders']['generic']['PG_DBM_ADD_MAX']                = PG_DBM_ADD_MAX.description, PG_DBM_ADD_MAX.decode
registry['decoders']['generic']['PG_DBM_ADD_MIN']                = PG_DBM_ADD_MIN.description, PG_DBM_ADD_MIN.decode
registry['decoders']['generic']['PG_DBM_ADD_MX']                 = PG_DBM_ADD_MX.description, PG_DBM_ADD_MX.decode
registry['decoders']['generic']['PG_DBM_ADD_SRC']                = PG_DBM_ADD_SRC.description, PG_DBM_ADD_SRC.decode
registry['decoders']['generic']['PG_DB_DRV_EM_BTM_IN']           = PG_DB_DRV_EM_BTM_IN.description, PG_DB_DRV_EM_BTM_IN.decode
registry['decoders']['generic']['PG_DB_DRV_EM_BTM_OUT']          = PG_DB_DRV_EM_BTM_OUT.description, PG_DB_DRV_EM_BTM_OUT.decode
registry['decoders']['generic']['PG_DB_DRV_EM_TOP_IN']           = PG_DB_DRV_EM_TOP_IN.description, PG_DB_DRV_EM_TOP_IN.decode
registry['decoders']['generic']['PG_DB_DRV_EM_TOP_OUT']          = PG_DB_DRV_EM_TOP_OUT.description, PG_DB_DRV_EM_TOP_OUT.decode
registry['decoders']['generic']['PG_DEL_MX']                     = PG_DEL_MX.description, PG_DEL_MX.decode
registry['decoders']['generic']['PG_DG_MX_COIN_IN_X_M']          = PG_DG_MX_COIN_IN_X_M.description, PG_DG_MX_COIN_IN_X_M.decode
registry['decoders']['generic']['PG_DG_MX_COIN_IN_X_N']          = PG_DG_MX_COIN_IN_X_N.description, PG_DG_MX_COIN_IN_X_N.decode
registry['decoders']['generic']['PG_DG_MX_COIN_IN_Y_M']          = PG_DG_MX_COIN_IN_Y_M.description, PG_DG_MX_COIN_IN_Y_M.decode
registry['decoders']['generic']['PG_DG_MX_COIN_IN_Y_N']          = PG_DG_MX_COIN_IN_Y_N.description, PG_DG_MX_COIN_IN_Y_N.decode
registry['decoders']['generic']['PG_DG_MX_IN_J_M']               = PG_DG_MX_IN_J_M.description, PG_DG_MX_IN_J_M.decode
registry['decoders']['generic']['PG_DG_MX_IN_J_N']               = PG_DG_MX_IN_J_N.description, PG_DG_MX_IN_J_N.decode
registry['decoders']['generic']['PG_DG_MX_IN_K_M']               = PG_DG_MX_IN_K_M.description, PG_DG_MX_IN_K_M.decode
registry['decoders']['generic']['PG_DG_MX_IN_K_N']               = PG_DG_MX_IN_K_N.description, PG_DG_MX_IN_K_N.decode
registry['decoders']['generic']['PG_DG_RAM0_M']                  = PG_DG_RAM0_M.description, PG_DG_RAM0_M.decode
registry['decoders']['generic']['PG_DG_RAM0_N']                  = PG_DG_RAM0_N.description, PG_DG_RAM0_N.decode
registry['decoders']['generic']['PG_DG_RAM1_M']                  = PG_DG_RAM1_M.description, PG_DG_RAM1_M.decode
registry['decoders']['generic']['PG_DG_RAM1_N']                  = PG_DG_RAM1_N.description, PG_DG_RAM1_N.decode
registry['decoders']['generic']['PG_DG_RAM2_M']                  = PG_DG_RAM2_M.description, PG_DG_RAM2_M.decode
registry['decoders']['generic']['PG_DG_RAM2_N']                  = PG_DG_RAM2_N.description, PG_DG_RAM2_N.decode
registry['decoders']['generic']['PG_DG_RAM3_M']                  = PG_DG_RAM3_M.description, PG_DG_RAM3_M.decode
registry['decoders']['generic']['PG_DG_RAM3_N']                  = PG_DG_RAM3_N.description, PG_DG_RAM3_N.decode
registry['decoders']['generic']['PG_DG_RAM4_M']                  = PG_DG_RAM4_M.description, PG_DG_RAM4_M.decode
registry['decoders']['generic']['PG_DG_RAM4_N']                  = PG_DG_RAM4_N.description, PG_DG_RAM4_N.decode
registry['decoders']['generic']['PG_DG_RAM5_M']                  = PG_DG_RAM5_M.description, PG_DG_RAM5_M.decode
registry['decoders']['generic']['PG_DG_RAM5_N']                  = PG_DG_RAM5_N.description, PG_DG_RAM5_N.decode
registry['decoders']['generic']['PG_DG_RAM6_M']                  = PG_DG_RAM6_M.description, PG_DG_RAM6_M.decode
registry['decoders']['generic']['PG_DG_RAM6_N']                  = PG_DG_RAM6_N.description, PG_DG_RAM6_N.decode
registry['decoders']['generic']['PG_DG_RAM7_M']                  = PG_DG_RAM7_M.description, PG_DG_RAM7_M.decode
registry['decoders']['generic']['PG_DG_RAM7_N']                  = PG_DG_RAM7_N.description, PG_DG_RAM7_N.decode
registry['decoders']['generic']['PG_DG_RAM8_M']                  = PG_DG_RAM8_M.description, PG_DG_RAM8_M.decode
registry['decoders']['generic']['PG_DG_RAM8_N']                  = PG_DG_RAM8_N.description, PG_DG_RAM8_N.decode
registry['decoders']['generic']['PG_DRAM_BSY_BACK_DEL']          = PG_DRAM_BSY_BACK_DEL.description, PG_DRAM_BSY_BACK_DEL.decode
registry['decoders']['generic']['PG_DRAM_BSY_BACK_OUT_DEL']      = PG_DRAM_BSY_BACK_OUT_DEL.description, PG_DRAM_BSY_BACK_OUT_DEL.decode
registry['decoders']['generic']['PG_DRAM_BSY_CLCT']              = PG_DRAM_BSY_CLCT.description, PG_DRAM_BSY_CLCT.decode
registry['decoders']['generic']['PG_DRAM_BSY_DEL']               = PG_DRAM_BSY_DEL.description, PG_DRAM_BSY_DEL.decode
registry['decoders']['generic']['PG_DRAM_BSY_END']               = PG_DRAM_BSY_END.description, PG_DRAM_BSY_END.decode
registry['decoders']['generic']['PG_DRAM_BSY_IN_BACK_REG']       = PG_DRAM_BSY_IN_BACK_REG.description, PG_DRAM_BSY_IN_BACK_REG.decode
registry['decoders']['generic']['PG_DRAM_BSY_IN_DEL']            = PG_DRAM_BSY_IN_DEL.description, PG_DRAM_BSY_IN_DEL.decode
registry['decoders']['generic']['PG_DRAM_BSY_OUT_REG']           = PG_DRAM_BSY_OUT_REG.description, PG_DRAM_BSY_OUT_REG.decode
registry['decoders']['generic']['PG_DRAM_BSY_STRT']              = PG_DRAM_BSY_STRT.description, PG_DRAM_BSY_STRT.decode
registry['decoders']['generic']['PG_ECR_ADD_FF']                 = PG_ECR_ADD_FF.description, PG_ECR_ADD_FF.decode
registry['decoders']['generic']['PG_ECR_ADD_MAX']                = PG_ECR_ADD_MAX.description, PG_ECR_ADD_MAX.decode
registry['decoders']['generic']['PG_ECR_ADD_MIN']                = PG_ECR_ADD_MIN.description, PG_ECR_ADD_MIN.decode
registry['decoders']['generic']['PG_ECR_ADD_MX']                 = PG_ECR_ADD_MX.description, PG_ECR_ADD_MX.decode
registry['decoders']['generic']['PG_ECR_ADD_SRC']                = PG_ECR_ADD_SRC.description, PG_ECR_ADD_SRC.decode
registry['decoders']['generic']['PG_EM0_ALT_DAT_MOD']            = PG_EM0_ALT_DAT_MOD.description, PG_EM0_ALT_DAT_MOD.decode
registry['decoders']['generic']['PG_EM0_DB_FF_A']                = PG_EM0_DB_FF_A.description, PG_EM0_DB_FF_A.decode
registry['decoders']['generic']['PG_EM0_DB_FF_AM']               = PG_EM0_DB_FF_AM.description, PG_EM0_DB_FF_AM.decode
registry['decoders']['generic']['PG_EM0_DB_FF_B']                = PG_EM0_DB_FF_B.description, PG_EM0_DB_FF_B.decode
registry['decoders']['generic']['PG_EM0_DB_FF_BM']               = PG_EM0_DB_FF_BM.description, PG_EM0_DB_FF_BM.decode
registry['decoders']['generic']['PG_EM0_DB_FF_ES']               = PG_EM0_DB_FF_ES.description, PG_EM0_DB_FF_ES.decode
registry['decoders']['generic']['PG_EM0_MAIN_DAT_MOD']           = PG_EM0_MAIN_DAT_MOD.description, PG_EM0_MAIN_DAT_MOD.decode
registry['decoders']['generic']['PG_EM1_ALT_DAT_MOD']            = PG_EM1_ALT_DAT_MOD.description, PG_EM1_ALT_DAT_MOD.decode
registry['decoders']['generic']['PG_EM1_DB_FF_C']                = PG_EM1_DB_FF_C.description, PG_EM1_DB_FF_C.decode
registry['decoders']['generic']['PG_EM1_DB_FF_CM']               = PG_EM1_DB_FF_CM.description, PG_EM1_DB_FF_CM.decode
registry['decoders']['generic']['PG_EM1_DB_FF_D']                = PG_EM1_DB_FF_D.description, PG_EM1_DB_FF_D.decode
registry['decoders']['generic']['PG_EM1_DB_FF_DM']               = PG_EM1_DB_FF_DM.description, PG_EM1_DB_FF_DM.decode
registry['decoders']['generic']['PG_EM1_DB_FF_ES']               = PG_EM1_DB_FF_ES.description, PG_EM1_DB_FF_ES.decode
registry['decoders']['generic']['PG_EM1_MAIN_DAT_MOD']           = PG_EM1_MAIN_DAT_MOD.description, PG_EM1_MAIN_DAT_MOD.decode
registry['decoders']['generic']['PG_EM_ACT0']                    = PG_EM_ACT0.description, PG_EM_ACT0.decode
registry['decoders']['generic']['PG_EM_ACT1']                    = PG_EM_ACT1.description, PG_EM_ACT1.decode
registry['decoders']['generic']['PG_EM_ACT2']                    = PG_EM_ACT2.description, PG_EM_ACT2.decode
registry['decoders']['generic']['PG_EM_ACT3']                    = PG_EM_ACT3.description, PG_EM_ACT3.decode
registry['decoders']['generic']['PG_EM_ALT_ADD_MOD']             = PG_EM_ALT_ADD_MOD.description, PG_EM_ALT_ADD_MOD.decode
registry['decoders']['generic']['PG_EM_FF_DAT_MX0']              = PG_EM_FF_DAT_MX0.description, PG_EM_FF_DAT_MX0.decode
registry['decoders']['generic']['PG_EM_FF_DAT_MX1']              = PG_EM_FF_DAT_MX1.description, PG_EM_FF_DAT_MX1.decode
registry['decoders']['generic']['PG_EM_FF_DAT_MX2']              = PG_EM_FF_DAT_MX2.description, PG_EM_FF_DAT_MX2.decode
registry['decoders']['generic']['PG_EM_FF_DAT_MX3']              = PG_EM_FF_DAT_MX3.description, PG_EM_FF_DAT_MX3.decode
registry['decoders']['generic']['PG_EM_FF_ES_MX0']               = PG_EM_FF_ES_MX0.description, PG_EM_FF_ES_MX0.decode
registry['decoders']['generic']['PG_EM_FF_ES_MX1']               = PG_EM_FF_ES_MX1.description, PG_EM_FF_ES_MX1.decode
registry['decoders']['generic']['PG_EM_FF_ES_MX2']               = PG_EM_FF_ES_MX2.description, PG_EM_FF_ES_MX2.decode
registry['decoders']['generic']['PG_EM_FF_ES_MX3']               = PG_EM_FF_ES_MX3.description, PG_EM_FF_ES_MX3.decode
registry['decoders']['generic']['PG_EM_MAIN_ADD_MOD']            = PG_EM_MAIN_ADD_MOD.description, PG_EM_MAIN_ADD_MOD.decode
registry['decoders']['generic']['PG_EM_PRT_PSV0']                = PG_EM_PRT_PSV0.description, PG_EM_PRT_PSV0.decode
registry['decoders']['generic']['PG_EM_PRT_PSV1']                = PG_EM_PRT_PSV1.description, PG_EM_PRT_PSV1.decode
registry['decoders']['generic']['PG_EM_PRT_PSV2']                = PG_EM_PRT_PSV2.description, PG_EM_PRT_PSV2.decode
registry['decoders']['generic']['PG_EM_PRT_PSV3']                = PG_EM_PRT_PSV3.description, PG_EM_PRT_PSV3.decode
registry['decoders']['generic']['PG_ERL_FF_LC0']                 = PG_ERL_FF_LC0.description, PG_ERL_FF_LC0.decode
registry['decoders']['generic']['PG_ERL_FF_LC1']                 = PG_ERL_FF_LC1.description, PG_ERL_FF_LC1.decode
registry['decoders']['generic']['PG_ERL_FF_LC2']                 = PG_ERL_FF_LC2.description, PG_ERL_FF_LC2.decode
registry['decoders']['generic']['PG_ERL_FF_LC3']                 = PG_ERL_FF_LC3.description, PG_ERL_FF_LC3.decode
registry['decoders']['generic']['PG_ERL_FF_LVM_ADD']             = PG_ERL_FF_LVM_ADD.description, PG_ERL_FF_LVM_ADD.decode
registry['decoders']['generic']['PG_ERL_FF_LVM_CYC']             = PG_ERL_FF_LVM_CYC.description, PG_ERL_FF_LVM_CYC.decode
registry['decoders']['generic']['PG_ERL_FF_MAT_URAM']            = PG_ERL_FF_MAT_URAM.description, PG_ERL_FF_MAT_URAM.decode
registry['decoders']['generic']['PG_ERL_FF_REF']                 = PG_ERL_FF_REF.description, PG_ERL_FF_REF.decode
registry['decoders']['generic']['PG_ERL_FF_RPT']                 = PG_ERL_FF_RPT.description, PG_ERL_FF_RPT.decode
registry['decoders']['generic']['PG_FLG0']                       = PG_FLG0.description, PG_FLG0.decode
registry['decoders']['generic']['PG_FLG1']                       = PG_FLG1.description, PG_FLG1.decode
registry['decoders']['generic']['PG_FLG_DEL_SEL']                = PG_FLG_DEL_SEL.description, PG_FLG_DEL_SEL.decode
registry['decoders']['generic']['PG_FLG_EN0']                    = PG_FLG_EN0.description, PG_FLG_EN0.decode
registry['decoders']['generic']['PG_FLG_EN1']                    = PG_FLG_EN1.description, PG_FLG_EN1.decode
registry['decoders']['generic']['PG_HST_ADD']                    = PG_HST_ADD.description, PG_HST_ADD.decode
registry['decoders']['generic']['PG_HST_CYC_CNTR']               = PG_HST_CYC_CNTR.description, PG_HST_CYC_CNTR.decode
registry['decoders']['generic']['PG_HST_LC0']                    = PG_HST_LC0.description, PG_HST_LC0.decode
registry['decoders']['generic']['PG_HST_LC1']                    = PG_HST_LC1.description, PG_HST_LC1.decode
registry['decoders']['generic']['PG_HST_LC2']                    = PG_HST_LC2.description, PG_HST_LC2.decode
registry['decoders']['generic']['PG_HST_LC3']                    = PG_HST_LC3.description, PG_HST_LC3.decode
registry['decoders']['generic']['PG_HST_LVM_ADD']                = PG_HST_LVM_ADD.description, PG_HST_LVM_ADD.decode
registry['decoders']['generic']['PG_HST_LVM_CYC']                = PG_HST_LVM_CYC.description, PG_HST_LVM_CYC.decode
registry['decoders']['generic']['PG_HST_MOD_SOF']                = PG_HST_MOD_SOF.description, PG_HST_MOD_SOF.decode
registry['decoders']['generic']['PG_HST_MOD_STV']                = PG_HST_MOD_STV.description, PG_HST_MOD_STV.decode
registry['decoders']['generic']['PG_HST_OVER']                   = PG_HST_OVER.description, PG_HST_OVER.decode
registry['decoders']['generic']['PG_HST_RAM_ALL']                = PG_HST_RAM_ALL.description, PG_HST_RAM_ALL.decode
registry['decoders']['generic']['PG_HST_REF']                    = PG_HST_REF.description, PG_HST_REF.decode
registry['decoders']['generic']['PG_HST_RPT']                    = PG_HST_RPT.description, PG_HST_RPT.decode
registry['decoders']['generic']['PG_HST_STOP_CNTR']              = PG_HST_STOP_CNTR.description, PG_HST_STOP_CNTR.decode
registry['decoders']['generic']['PG_IN_ANC_BSY']                 = PG_IN_ANC_BSY.description, PG_IN_ANC_BSY.decode
registry['decoders']['generic']['PG_IN_ANC_FAIL']                = PG_IN_ANC_FAIL.description, PG_IN_ANC_FAIL.decode
registry['decoders']['generic']['PG_IN_DRAM_BSY']                = PG_IN_DRAM_BSY.description, PG_IN_DRAM_BSY.decode
registry['decoders']['generic']['PG_IN_EM0_A_DAT']               = PG_IN_EM0_A_DAT.description, PG_IN_EM0_A_DAT.decode
registry['decoders']['generic']['PG_IN_EM0_A_DAT_EN']            = PG_IN_EM0_A_DAT_EN.description, PG_IN_EM0_A_DAT_EN.decode
registry['decoders']['generic']['PG_IN_EM0_A_DAT_MS']            = PG_IN_EM0_A_DAT_MS.description, PG_IN_EM0_A_DAT_MS.decode
registry['decoders']['generic']['PG_IN_EM0_B_DAT']               = PG_IN_EM0_B_DAT.description, PG_IN_EM0_B_DAT.decode
registry['decoders']['generic']['PG_IN_EM0_B_DAT_EN']            = PG_IN_EM0_B_DAT_EN.description, PG_IN_EM0_B_DAT_EN.decode
registry['decoders']['generic']['PG_IN_EM0_B_DAT_MS']            = PG_IN_EM0_B_DAT_MS.description, PG_IN_EM0_B_DAT_MS.decode
registry['decoders']['generic']['PG_IN_EM0_ECR_FLG']             = PG_IN_EM0_ECR_FLG.description, PG_IN_EM0_ECR_FLG.decode
registry['decoders']['generic']['PG_IN_EM0_ES_EXT']              = PG_IN_EM0_ES_EXT.description, PG_IN_EM0_ES_EXT.decode
registry['decoders']['generic']['PG_IN_EM1_C_DAT']               = PG_IN_EM1_C_DAT.description, PG_IN_EM1_C_DAT.decode
registry['decoders']['generic']['PG_IN_EM1_C_DAT_EN']            = PG_IN_EM1_C_DAT_EN.description, PG_IN_EM1_C_DAT_EN.decode
registry['decoders']['generic']['PG_IN_EM1_C_DAT_MS']            = PG_IN_EM1_C_DAT_MS.description, PG_IN_EM1_C_DAT_MS.decode
registry['decoders']['generic']['PG_IN_EM1_D_DAT']               = PG_IN_EM1_D_DAT.description, PG_IN_EM1_D_DAT.decode
registry['decoders']['generic']['PG_IN_EM1_D_DAT_EN']            = PG_IN_EM1_D_DAT_EN.description, PG_IN_EM1_D_DAT_EN.decode
registry['decoders']['generic']['PG_IN_EM1_D_DAT_MS']            = PG_IN_EM1_D_DAT_MS.description, PG_IN_EM1_D_DAT_MS.decode
registry['decoders']['generic']['PG_IN_EM1_ECR_FLG']             = PG_IN_EM1_ECR_FLG.description, PG_IN_EM1_ECR_FLG.decode
registry['decoders']['generic']['PG_IN_EM1_ES_EXT']              = PG_IN_EM1_ES_EXT.description, PG_IN_EM1_ES_EXT.decode
registry['decoders']['generic']['PG_IR_MSK0']                    = PG_IR_MSK0.description, PG_IR_MSK0.decode
registry['decoders']['generic']['PG_IR_MSK1']                    = PG_IR_MSK1.description, PG_IR_MSK1.decode
registry['decoders']['generic']['PG_IR_MSKG']                    = PG_IR_MSKG.description, PG_IR_MSKG.decode
registry['decoders']['generic']['PG_IR_OUT']                     = PG_IR_OUT.description, PG_IR_OUT.decode
registry['decoders']['generic']['PG_IR_REG']                     = PG_IR_REG.description, PG_IR_REG.decode
registry['decoders']['generic']['PG_K2_XA']                      = PG_K2_XA.description, PG_K2_XA.decode
registry['decoders']['generic']['PG_LC0']                        = PG_LC0.description, PG_LC0.decode
registry['decoders']['generic']['PG_LC1']                        = PG_LC1.description, PG_LC1.decode
registry['decoders']['generic']['PG_LC2']                        = PG_LC2.description, PG_LC2.decode
registry['decoders']['generic']['PG_LC3']                        = PG_LC3.description, PG_LC3.decode
registry['decoders']['generic']['PG_LT_FF_CYC_CNTR']             = PG_LT_FF_CYC_CNTR.description, PG_LT_FF_CYC_CNTR.decode
registry['decoders']['generic']['PG_LT_FF_DAT0']                 = PG_LT_FF_DAT0.description, PG_LT_FF_DAT0.decode
registry['decoders']['generic']['PG_LT_FF_DAT1']                 = PG_LT_FF_DAT1.description, PG_LT_FF_DAT1.decode
registry['decoders']['generic']['PG_LT_FF_DAT2']                 = PG_LT_FF_DAT2.description, PG_LT_FF_DAT2.decode
registry['decoders']['generic']['PG_LT_FF_DAT3']                 = PG_LT_FF_DAT3.description, PG_LT_FF_DAT3.decode
registry['decoders']['generic']['PG_LT_FF_DAT4']                 = PG_LT_FF_DAT4.description, PG_LT_FF_DAT4.decode
registry['decoders']['generic']['PG_LT_FF_LC0']                  = PG_LT_FF_LC0.description, PG_LT_FF_LC0.decode
registry['decoders']['generic']['PG_LT_FF_LC1']                  = PG_LT_FF_LC1.description, PG_LT_FF_LC1.decode
registry['decoders']['generic']['PG_LT_FF_LC2']                  = PG_LT_FF_LC2.description, PG_LT_FF_LC2.decode
registry['decoders']['generic']['PG_LT_FF_LC3']                  = PG_LT_FF_LC3.description, PG_LT_FF_LC3.decode
registry['decoders']['generic']['PG_LT_FF_LVM_ADD']              = PG_LT_FF_LVM_ADD.description, PG_LT_FF_LVM_ADD.decode
registry['decoders']['generic']['PG_LT_FF_LVM_CYC']              = PG_LT_FF_LVM_CYC.description, PG_LT_FF_LVM_CYC.decode
registry['decoders']['generic']['PG_LT_FF_MAT_URAM']             = PG_LT_FF_MAT_URAM.description, PG_LT_FF_MAT_URAM.decode
registry['decoders']['generic']['PG_LT_FF_REF']                  = PG_LT_FF_REF.description, PG_LT_FF_REF.decode
registry['decoders']['generic']['PG_LT_FF_RPT']                  = PG_LT_FF_RPT.description, PG_LT_FF_RPT.decode
registry['decoders']['generic']['PG_LVM_ADD_MAX']                = PG_LVM_ADD_MAX.description, PG_LVM_ADD_MAX.decode
registry['decoders']['generic']['PG_LVM_ADD_MIN']                = PG_LVM_ADD_MIN.description, PG_LVM_ADD_MIN.decode
registry['decoders']['generic']['PG_MAT_FF_EARLY']               = PG_MAT_FF_EARLY.description, PG_MAT_FF_EARLY.decode
registry['decoders']['generic']['PG_MAT_FF_LATE']                = PG_MAT_FF_LATE.description, PG_MAT_FF_LATE.decode
registry['decoders']['generic']['PG_MD_CFG0']                    = PG_MD_CFG0.description, PG_MD_CFG0.decode
registry['decoders']['generic']['PG_MD_CFG1']                    = PG_MD_CFG1.description, PG_MD_CFG1.decode
registry['decoders']['generic']['PG_MD_DDUT']                    = PG_MD_DDUT.description, PG_MD_DDUT.decode
registry['decoders']['generic']['PG_MD_DF_INV']                  = PG_MD_DF_INV.description, PG_MD_DF_INV.decode
registry['decoders']['generic']['PG_MD_DUT_EN']                  = PG_MD_DUT_EN.description, PG_MD_DUT_EN.decode
registry['decoders']['generic']['PG_MD_FDUT']                    = PG_MD_FDUT.description, PG_MD_FDUT.decode
registry['decoders']['generic']['PG_MD_LD_SEL']                  = PG_MD_LD_SEL.description, PG_MD_LD_SEL.decode
registry['decoders']['generic']['PG_MD_MX_DUT0']                 = PG_MD_MX_DUT0.description, PG_MD_MX_DUT0.decode
registry['decoders']['generic']['PG_MD_MX_DUT1']                 = PG_MD_MX_DUT1.description, PG_MD_MX_DUT1.decode
registry['decoders']['generic']['PG_MD_MX_DUT2']                 = PG_MD_MX_DUT2.description, PG_MD_MX_DUT2.decode
registry['decoders']['generic']['PG_MD_MX_DUT3']                 = PG_MD_MX_DUT3.description, PG_MD_MX_DUT3.decode
registry['decoders']['generic']['PG_MD_MX_DUT4']                 = PG_MD_MX_DUT4.description, PG_MD_MX_DUT4.decode
registry['decoders']['generic']['PG_MD_MX_DUT5']                 = PG_MD_MX_DUT5.description, PG_MD_MX_DUT5.decode
registry['decoders']['generic']['PG_MD_MX_DUT6']                 = PG_MD_MX_DUT6.description, PG_MD_MX_DUT6.decode
registry['decoders']['generic']['PG_MD_MX_DUT7']                 = PG_MD_MX_DUT7.description, PG_MD_MX_DUT7.decode
registry['decoders']['generic']['PG_MD_MX_IGNF']                 = PG_MD_MX_IGNF.description, PG_MD_MX_IGNF.decode
registry['decoders']['generic']['PG_MD_MX_WE']                   = PG_MD_MX_WE.description, PG_MD_MX_WE.decode
registry['decoders']['generic']['PG_MD_PFSF_SEL']                = PG_MD_PFSF_SEL.description, PG_MD_PFSF_SEL.decode
registry['decoders']['generic']['PG_MD_RST_EN']                  = PG_MD_RST_EN.description, PG_MD_RST_EN.decode
registry['decoders']['generic']['PG_MD_STOP_EN']                 = PG_MD_STOP_EN.description, PG_MD_STOP_EN.decode
registry['decoders']['generic']['PG_OUT_EM0_ADD']                = PG_OUT_EM0_ADD.description, PG_OUT_EM0_ADD.decode
registry['decoders']['generic']['PG_OUT_EM0_ADD_ALT']            = PG_OUT_EM0_ADD_ALT.description, PG_OUT_EM0_ADD_ALT.decode
registry['decoders']['generic']['PG_OUT_EM0_BDIR_A']             = PG_OUT_EM0_BDIR_A.description, PG_OUT_EM0_BDIR_A.decode
registry['decoders']['generic']['PG_OUT_EM0_BDIR_B']             = PG_OUT_EM0_BDIR_B.description, PG_OUT_EM0_BDIR_B.decode
registry['decoders']['generic']['PG_OUT_EM0_CH_1_SF']            = PG_OUT_EM0_CH_1_SF.description, PG_OUT_EM0_CH_1_SF.decode
registry['decoders']['generic']['PG_OUT_EM0_CH_1_SF_MS']         = PG_OUT_EM0_CH_1_SF_MS.description, PG_OUT_EM0_CH_1_SF_MS.decode
registry['decoders']['generic']['PG_OUT_EM0_CH_2_SF']            = PG_OUT_EM0_CH_2_SF.description, PG_OUT_EM0_CH_2_SF.decode
registry['decoders']['generic']['PG_OUT_EM0_CH_2_SF_MS']         = PG_OUT_EM0_CH_2_SF_MS.description, PG_OUT_EM0_CH_2_SF_MS.decode
registry['decoders']['generic']['PG_OUT_EM1_BDIR_C']             = PG_OUT_EM1_BDIR_C.description, PG_OUT_EM1_BDIR_C.decode
registry['decoders']['generic']['PG_OUT_EM1_BDIR_D']             = PG_OUT_EM1_BDIR_D.description, PG_OUT_EM1_BDIR_D.decode
registry['decoders']['generic']['PG_OUT_EM1_CH_1_SF']            = PG_OUT_EM1_CH_1_SF.description, PG_OUT_EM1_CH_1_SF.decode
registry['decoders']['generic']['PG_OUT_EM1_CH_1_SF_MS']         = PG_OUT_EM1_CH_1_SF_MS.description, PG_OUT_EM1_CH_1_SF_MS.decode
registry['decoders']['generic']['PG_OUT_EM1_CH_2_SF']            = PG_OUT_EM1_CH_2_SF.description, PG_OUT_EM1_CH_2_SF.decode
registry['decoders']['generic']['PG_OUT_EM1_CH_2_SF_MS']         = PG_OUT_EM1_CH_2_SF_MS.description, PG_OUT_EM1_CH_2_SF_MS.decode
registry['decoders']['generic']['PG_OUT_EM_ALT_XFR']             = PG_OUT_EM_ALT_XFR.description, PG_OUT_EM_ALT_XFR.decode
registry['decoders']['generic']['PG_OUT_EM_ALT_XFR2']            = PG_OUT_EM_ALT_XFR2.description, PG_OUT_EM_ALT_XFR2.decode
registry['decoders']['generic']['PG_OUT_EM_DRAM_STRT']           = PG_OUT_EM_DRAM_STRT.description, PG_OUT_EM_DRAM_STRT.decode
registry['decoders']['generic']['PG_OUT_EM_MEM_SEL']             = PG_OUT_EM_MEM_SEL.description, PG_OUT_EM_MEM_SEL.decode
registry['decoders']['generic']['PG_OUT_EM_XFR']                 = PG_OUT_EM_XFR.description, PG_OUT_EM_XFR.decode
registry['decoders']['generic']['PG_OUT_EM_XFR2']                = PG_OUT_EM_XFR2.description, PG_OUT_EM_XFR2.decode
registry['decoders']['generic']['PG_OUT_FLG_DEL']                = PG_OUT_FLG_DEL.description, PG_OUT_FLG_DEL.decode
registry['decoders']['generic']['PG_PF_END']                     = PG_PF_END.description, PG_PF_END.decode
registry['decoders']['generic']['PG_PF_STRT']                    = PG_PF_STRT.description, PG_PF_STRT.decode
registry['decoders']['generic']['PG_RAM_SUB_RTN_STCK']           = PG_RAM_SUB_RTN_STCK.description, PG_RAM_SUB_RTN_STCK.decode
registry['decoders']['generic']['PG_REF_ADD']                    = PG_REF_ADD.description, PG_REF_ADD.decode
registry['decoders']['generic']['PG_REF_HI16']                   = PG_REF_HI16.description, PG_REF_HI16.decode
registry['decoders']['generic']['PG_REF_MOD']                    = PG_REF_MOD.description, PG_REF_MOD.decode
registry['decoders']['generic']['PG_REF_PRE']                    = PG_REF_PRE.description, PG_REF_PRE.decode
registry['decoders']['generic']['PG_RPT']                        = PG_RPT.description, PG_RPT.decode
registry['decoders']['generic']['PG_SCOP_MX']                    = PG_SCOP_MX.description, PG_SCOP_MX.decode
registry['decoders']['generic']['PG_SCR_DB_MX_DAT_MX']           = PG_SCR_DB_MX_DAT_MX.description, PG_SCR_DB_MX_DAT_MX.decode
registry['decoders']['generic']['PG_SCR_DB_MX_DAT_MY']           = PG_SCR_DB_MX_DAT_MY.description, PG_SCR_DB_MX_DAT_MY.decode
registry['decoders']['generic']['PG_SCR_DB_MX_DAT_MZ']           = PG_SCR_DB_MX_DAT_MZ.description, PG_SCR_DB_MX_DAT_MZ.decode
registry['decoders']['generic']['PG_SCR_DB_MX_DAT_NX']           = PG_SCR_DB_MX_DAT_NX.description, PG_SCR_DB_MX_DAT_NX.decode
registry['decoders']['generic']['PG_SCR_DB_MX_DAT_NY']           = PG_SCR_DB_MX_DAT_NY.description, PG_SCR_DB_MX_DAT_NY.decode
registry['decoders']['generic']['PG_SCR_DB_MX_DAT_NZ']           = PG_SCR_DB_MX_DAT_NZ.description, PG_SCR_DB_MX_DAT_NZ.decode
registry['decoders']['generic']['PG_SCR_DB_MX_EN_M']             = PG_SCR_DB_MX_EN_M.description, PG_SCR_DB_MX_EN_M.decode
registry['decoders']['generic']['PG_SCR_DB_MX_EN_N']             = PG_SCR_DB_MX_EN_N.description, PG_SCR_DB_MX_EN_N.decode
registry['decoders']['generic']['PG_SCR_MX_MA']                  = PG_SCR_MX_MA.description, PG_SCR_MX_MA.decode
registry['decoders']['generic']['PG_SCR_MX_MB']                  = PG_SCR_MX_MB.description, PG_SCR_MX_MB.decode
registry['decoders']['generic']['PG_SCR_MX_MC']                  = PG_SCR_MX_MC.description, PG_SCR_MX_MC.decode
registry['decoders']['generic']['PG_SCR_MX_NA']                  = PG_SCR_MX_NA.description, PG_SCR_MX_NA.decode
registry['decoders']['generic']['PG_SCR_MX_NB']                  = PG_SCR_MX_NB.description, PG_SCR_MX_NB.decode
registry['decoders']['generic']['PG_SCR_MX_NC']                  = PG_SCR_MX_NC.description, PG_SCR_MX_NC.decode
registry['decoders']['generic']['PG_SCR_OUT_M0']                 = PG_SCR_OUT_M0.description, PG_SCR_OUT_M0.decode
registry['decoders']['generic']['PG_SCR_OUT_M1']                 = PG_SCR_OUT_M1.description, PG_SCR_OUT_M1.decode
registry['decoders']['generic']['PG_SCR_OUT_N0']                 = PG_SCR_OUT_N0.description, PG_SCR_OUT_N0.decode
registry['decoders']['generic']['PG_SCR_OUT_N1']                 = PG_SCR_OUT_N1.description, PG_SCR_OUT_N1.decode
registry['decoders']['generic']['PG_SCR_RAM_MA']                 = PG_SCR_RAM_MA.description, PG_SCR_RAM_MA.decode
registry['decoders']['generic']['PG_SCR_RAM_MB']                 = PG_SCR_RAM_MB.description, PG_SCR_RAM_MB.decode
registry['decoders']['generic']['PG_SCR_RAM_MC']                 = PG_SCR_RAM_MC.description, PG_SCR_RAM_MC.decode
registry['decoders']['generic']['PG_SCR_RAM_NA']                 = PG_SCR_RAM_NA.description, PG_SCR_RAM_NA.decode
registry['decoders']['generic']['PG_SCR_RAM_NB']                 = PG_SCR_RAM_NB.description, PG_SCR_RAM_NB.decode
registry['decoders']['generic']['PG_SCR_RAM_NC']                 = PG_SCR_RAM_NC.description, PG_SCR_RAM_NC.decode
registry['decoders']['generic']['PG_SET_FLG0']                   = PG_SET_FLG0.description, PG_SET_FLG0.decode
registry['decoders']['generic']['PG_SET_FLG1']                   = PG_SET_FLG1.description, PG_SET_FLG1.decode
registry['decoders']['generic']['PG_SF_BACK_DEL']                = PG_SF_BACK_DEL.description, PG_SF_BACK_DEL.decode
registry['decoders']['generic']['PG_SF_BACK_DEL_2']              = PG_SF_BACK_DEL_2.description, PG_SF_BACK_DEL_2.decode
registry['decoders']['generic']['PG_SF_BACK_OUT_DEL']            = PG_SF_BACK_OUT_DEL.description, PG_SF_BACK_OUT_DEL.decode
registry['decoders']['generic']['PG_SF_CLCT']                    = PG_SF_CLCT.description, PG_SF_CLCT.decode
registry['decoders']['generic']['PG_SF_DEL']                     = PG_SF_DEL.description, PG_SF_DEL.decode
registry['decoders']['generic']['PG_SF_DEL_2']                   = PG_SF_DEL_2.description, PG_SF_DEL_2.decode
registry['decoders']['generic']['PG_SF_END']                     = PG_SF_END.description, PG_SF_END.decode
registry['decoders']['generic']['PG_SF_IN_BACK_REG']             = PG_SF_IN_BACK_REG.description, PG_SF_IN_BACK_REG.decode
registry['decoders']['generic']['PG_SF_IN_DEL']                  = PG_SF_IN_DEL.description, PG_SF_IN_DEL.decode
registry['decoders']['generic']['PG_SF_OUT_REG']                 = PG_SF_OUT_REG.description, PG_SF_OUT_REG.decode
registry['decoders']['generic']['PG_SF_STRT']                    = PG_SF_STRT.description, PG_SF_STRT.decode
registry['decoders']['generic']['PG_SHTC_DG_FF']                 = PG_SHTC_DG_FF.description, PG_SHTC_DG_FF.decode
registry['decoders']['generic']['PG_SHTC_DG_FF_MSB']             = PG_SHTC_DG_FF_MSB.description, PG_SHTC_DG_FF_MSB.decode
registry['decoders']['generic']['PG_STAT']                       = PG_STAT.description, PG_STAT.decode
registry['decoders']['generic']['PG_STOP_COND']                  = PG_STOP_COND.description, PG_STOP_COND.decode
registry['decoders']['generic']['PG_STOP_SF']                    = PG_STOP_SF.description, PG_STOP_SF.decode
registry['decoders']['generic']['PG_TOT_SF_SEL']                 = PG_TOT_SF_SEL.description, PG_TOT_SF_SEL.decode
registry['decoders']['generic']['PG_TP_MIX_M']                   = PG_TP_MIX_M.description, PG_TP_MIX_M.decode
registry['decoders']['generic']['PG_TP_MIX_N']                   = PG_TP_MIX_N.description, PG_TP_MIX_N.decode
registry['decoders']['generic']['PG_TP_MX_M']                    = PG_TP_MX_M.description, PG_TP_MX_M.decode
registry['decoders']['generic']['PG_TP_MX_N']                    = PG_TP_MX_N.description, PG_TP_MX_N.decode
registry['decoders']['generic']['PG_TP_RAM0_M']                  = PG_TP_RAM0_M.description, PG_TP_RAM0_M.decode
registry['decoders']['generic']['PG_TP_RAM0_N']                  = PG_TP_RAM0_N.description, PG_TP_RAM0_N.decode
registry['decoders']['generic']['PG_TP_RAM1_M']                  = PG_TP_RAM1_M.description, PG_TP_RAM1_M.decode
registry['decoders']['generic']['PG_TP_RAM1_N']                  = PG_TP_RAM1_N.description, PG_TP_RAM1_N.decode
registry['decoders']['generic']['PG_TP_SW_M']                    = PG_TP_SW_M.description, PG_TP_SW_M.decode
registry['decoders']['generic']['PG_TP_SW_N']                    = PG_TP_SW_N.description, PG_TP_SW_N.decode
registry['decoders']['generic']['PG_TP_SW_O']                    = PG_TP_SW_O.description, PG_TP_SW_O.decode
registry['decoders']['generic']['PG_TP_SW_P']                    = PG_TP_SW_P.description, PG_TP_SW_P.decode
registry['decoders']['generic']['PG_TRIG_ADD_M_CMP0']            = PG_TRIG_ADD_M_CMP0.description, PG_TRIG_ADD_M_CMP0.decode
registry['decoders']['generic']['PG_TRIG_ADD_M_CMP1']            = PG_TRIG_ADD_M_CMP1.description, PG_TRIG_ADD_M_CMP1.decode
registry['decoders']['generic']['PG_TRIG_ADD_M_EN']              = PG_TRIG_ADD_M_EN.description, PG_TRIG_ADD_M_EN.decode
registry['decoders']['generic']['PG_TRIG_ADD_N_CMP0']            = PG_TRIG_ADD_N_CMP0.description, PG_TRIG_ADD_N_CMP0.decode
registry['decoders']['generic']['PG_TRIG_ADD_N_CMP1']            = PG_TRIG_ADD_N_CMP1.description, PG_TRIG_ADD_N_CMP1.decode
registry['decoders']['generic']['PG_TRIG_ADD_N_EN']              = PG_TRIG_ADD_N_EN.description, PG_TRIG_ADD_N_EN.decode
registry['decoders']['generic']['PG_TRIG_CYC_CMP']               = PG_TRIG_CYC_CMP.description, PG_TRIG_CYC_CMP.decode
registry['decoders']['generic']['PG_TRIG_CYC_EN']                = PG_TRIG_CYC_EN.description, PG_TRIG_CYC_EN.decode
registry['decoders']['generic']['PG_TRIG_DAT_M_CMP0']            = PG_TRIG_DAT_M_CMP0.description, PG_TRIG_DAT_M_CMP0.decode
registry['decoders']['generic']['PG_TRIG_DAT_M_CMP1']            = PG_TRIG_DAT_M_CMP1.description, PG_TRIG_DAT_M_CMP1.decode
registry['decoders']['generic']['PG_TRIG_DAT_M_EN']              = PG_TRIG_DAT_M_EN.description, PG_TRIG_DAT_M_EN.decode
registry['decoders']['generic']['PG_TRIG_DAT_N_CMP0']            = PG_TRIG_DAT_N_CMP0.description, PG_TRIG_DAT_N_CMP0.decode
registry['decoders']['generic']['PG_TRIG_DAT_N_CMP1']            = PG_TRIG_DAT_N_CMP1.description, PG_TRIG_DAT_N_CMP1.decode
registry['decoders']['generic']['PG_TRIG_DAT_N_EN']              = PG_TRIG_DAT_N_EN.description, PG_TRIG_DAT_N_EN.decode
registry['decoders']['generic']['PG_TRIG_LC0_CMP']               = PG_TRIG_LC0_CMP.description, PG_TRIG_LC0_CMP.decode
registry['decoders']['generic']['PG_TRIG_LC0_EN']                = PG_TRIG_LC0_EN.description, PG_TRIG_LC0_EN.decode
registry['decoders']['generic']['PG_TRIG_LC1_CMP']               = PG_TRIG_LC1_CMP.description, PG_TRIG_LC1_CMP.decode
registry['decoders']['generic']['PG_TRIG_LC1_EN']                = PG_TRIG_LC1_EN.description, PG_TRIG_LC1_EN.decode
registry['decoders']['generic']['PG_TRIG_LC2_CMP']               = PG_TRIG_LC2_CMP.description, PG_TRIG_LC2_CMP.decode
registry['decoders']['generic']['PG_TRIG_LC2_EN']                = PG_TRIG_LC2_EN.description, PG_TRIG_LC2_EN.decode
registry['decoders']['generic']['PG_TRIG_LC3_CMP']               = PG_TRIG_LC3_CMP.description, PG_TRIG_LC3_CMP.decode
registry['decoders']['generic']['PG_TRIG_LC3_EN']                = PG_TRIG_LC3_EN.description, PG_TRIG_LC3_EN.decode
registry['decoders']['generic']['PG_TRIG_LVM_ADD_CMP']           = PG_TRIG_LVM_ADD_CMP.description, PG_TRIG_LVM_ADD_CMP.decode
registry['decoders']['generic']['PG_TRIG_LVM_ADD_EN']            = PG_TRIG_LVM_ADD_EN.description, PG_TRIG_LVM_ADD_EN.decode
registry['decoders']['generic']['PG_TRIG_LVM_CYC_CMP']           = PG_TRIG_LVM_CYC_CMP.description, PG_TRIG_LVM_CYC_CMP.decode
registry['decoders']['generic']['PG_TRIG_LVM_CYC_EN']            = PG_TRIG_LVM_CYC_EN.description, PG_TRIG_LVM_CYC_EN.decode
registry['decoders']['generic']['PG_TRIG_MAT_CMP']               = PG_TRIG_MAT_CMP.description, PG_TRIG_MAT_CMP.decode
registry['decoders']['generic']['PG_TRIG_MAT_EN']                = PG_TRIG_MAT_EN.description, PG_TRIG_MAT_EN.decode
registry['decoders']['generic']['PG_TRIG_MOD']                   = PG_TRIG_MOD.description, PG_TRIG_MOD.decode
registry['decoders']['generic']['PG_TRIG_REF_CMP']               = PG_TRIG_REF_CMP.description, PG_TRIG_REF_CMP.decode
registry['decoders']['generic']['PG_TRIG_REF_EN']                = PG_TRIG_REF_EN.description, PG_TRIG_REF_EN.decode
registry['decoders']['generic']['PG_TRIG_RPT_CMP']               = PG_TRIG_RPT_CMP.description, PG_TRIG_RPT_CMP.decode
registry['decoders']['generic']['PG_TRIG_RPT_EN']                = PG_TRIG_RPT_EN.description, PG_TRIG_RPT_EN.decode
registry['decoders']['generic']['PG_TRIG_SF_EN']                 = PG_TRIG_SF_EN.description, PG_TRIG_SF_EN.decode
registry['decoders']['generic']['PG_TRIG_STK_CMP']               = PG_TRIG_STK_CMP.description, PG_TRIG_STK_CMP.decode
registry['decoders']['generic']['PG_TRIG_STK_EN']                = PG_TRIG_STK_EN.description, PG_TRIG_STK_EN.decode
registry['decoders']['generic']['PG_TRIG_URAM_CMP']              = PG_TRIG_URAM_CMP.description, PG_TRIG_URAM_CMP.decode
registry['decoders']['generic']['PG_TRIG_URAM_EN']               = PG_TRIG_URAM_EN.description, PG_TRIG_URAM_EN.decode
registry['decoders']['generic']['PG_URAM1']                      = PG_URAM1.description, PG_URAM1.decode
registry['decoders']['generic']['PG_URAM10']                     = PG_URAM10.description, PG_URAM10.decode
registry['decoders']['generic']['PG_URAM11']                     = PG_URAM11.description, PG_URAM11.decode
registry['decoders']['generic']['PG_URAM12']                     = PG_URAM12.description, PG_URAM12.decode
registry['decoders']['generic']['PG_URAM13']                     = PG_URAM13.description, PG_URAM13.decode
registry['decoders']['generic']['PG_URAM2']                      = PG_URAM2.description, PG_URAM2.decode
registry['decoders']['generic']['PG_URAM3']                      = PG_URAM3.description, PG_URAM3.decode
registry['decoders']['generic']['PG_URAM4']                      = PG_URAM4.description, PG_URAM4.decode
registry['decoders']['generic']['PG_URAM5']                      = PG_URAM5.description, PG_URAM5.decode
registry['decoders']['generic']['PG_URAM6']                      = PG_URAM6.description, PG_URAM6.decode
registry['decoders']['generic']['PG_URAM7']                      = PG_URAM7.description, PG_URAM7.decode
registry['decoders']['generic']['PG_URAM8']                      = PG_URAM8.description, PG_URAM8.decode
registry['decoders']['generic']['PG_URAM9']                      = PG_URAM9.description, PG_URAM9.decode
registry['decoders']['generic']['PG_URAM_ADD']                   = PG_URAM_ADD.description, PG_URAM_ADD.decode
registry['decoders']['generic']['TG_ALL_VRN_CAL_RAM']            = TG_ALL_VRN_CAL_RAM.description, TG_ALL_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_A_DRV_CAL']                  = TG_A_DRV_CAL.description, TG_A_DRV_CAL.decode
registry['decoders']['generic']['TG_A_DRV_VRN_CAL_RAM']          = TG_A_DRV_VRN_CAL_RAM.description, TG_A_DRV_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_A_DRV_VRN_CFG']              = TG_A_DRV_VRN_CFG.description, TG_A_DRV_VRN_CFG.decode
registry['decoders']['generic']['TG_A_EXP_CAL']                  = TG_A_EXP_CAL.description, TG_A_EXP_CAL.decode
registry['decoders']['generic']['TG_A_EXP_VRN_CAL_RAM']          = TG_A_EXP_VRN_CAL_RAM.description, TG_A_EXP_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_A_EXP_VRN_CFG']              = TG_A_EXP_VRN_CFG.description, TG_A_EXP_VRN_CFG.decode
registry['decoders']['generic']['TG_A_FF_DRV_DAT']               = TG_A_FF_DRV_DAT.description, TG_A_FF_DRV_DAT.decode
registry['decoders']['generic']['TG_A_FF_DRV_VRN']               = TG_A_FF_DRV_VRN.description, TG_A_FF_DRV_VRN.decode
registry['decoders']['generic']['TG_A_FF_EXP_DAT']               = TG_A_FF_EXP_DAT.description, TG_A_FF_EXP_DAT.decode
registry['decoders']['generic']['TG_A_FF_EXP_VRN']               = TG_A_FF_EXP_VRN.description, TG_A_FF_EXP_VRN.decode
registry['decoders']['generic']['TG_A_FF_STB']                   = TG_A_FF_STB.description, TG_A_FF_STB.decode
registry['decoders']['generic']['TG_A_FP_STB_RD']                = TG_A_FP_STB_RD.description, TG_A_FP_STB_RD.decode
registry['decoders']['generic']['TG_B_DRV_CAL']                  = TG_B_DRV_CAL.description, TG_B_DRV_CAL.decode
registry['decoders']['generic']['TG_B_DRV_VRN_CAL_RAM']          = TG_B_DRV_VRN_CAL_RAM.description, TG_B_DRV_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_B_DRV_VRN_CFG']              = TG_B_DRV_VRN_CFG.description, TG_B_DRV_VRN_CFG.decode
registry['decoders']['generic']['TG_B_EXP_CAL']                  = TG_B_EXP_CAL.description, TG_B_EXP_CAL.decode
registry['decoders']['generic']['TG_B_EXP_VRN_CAL_RAM']          = TG_B_EXP_VRN_CAL_RAM.description, TG_B_EXP_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_B_EXP_VRN_CFG']              = TG_B_EXP_VRN_CFG.description, TG_B_EXP_VRN_CFG.decode
registry['decoders']['generic']['TG_B_FF_DRV_DAT']               = TG_B_FF_DRV_DAT.description, TG_B_FF_DRV_DAT.decode
registry['decoders']['generic']['TG_B_FF_DRV_VRN']               = TG_B_FF_DRV_VRN.description, TG_B_FF_DRV_VRN.decode
registry['decoders']['generic']['TG_B_FF_EXP_DAT']               = TG_B_FF_EXP_DAT.description, TG_B_FF_EXP_DAT.decode
registry['decoders']['generic']['TG_B_FF_EXP_VRN']               = TG_B_FF_EXP_VRN.description, TG_B_FF_EXP_VRN.decode
registry['decoders']['generic']['TG_B_FF_STB']                   = TG_B_FF_STB.description, TG_B_FF_STB.decode
registry['decoders']['generic']['TG_B_FP_STB_RD']                = TG_B_FP_STB_RD.description, TG_B_FP_STB_RD.decode
registry['decoders']['generic']['TG_CAL_MOD']                    = TG_CAL_MOD.description, TG_CAL_MOD.decode
registry['decoders']['generic']['TG_CAL_RAM']                    = TG_CAL_RAM.description, TG_CAL_RAM.decode
registry['decoders']['generic']['TG_CAL_RAM0']                   = TG_CAL_RAM0.description, TG_CAL_RAM0.decode
registry['decoders']['generic']['TG_CAL_RAM1']                   = TG_CAL_RAM1.description, TG_CAL_RAM1.decode
registry['decoders']['generic']['TG_CAL_RAM2']                   = TG_CAL_RAM2.description, TG_CAL_RAM2.decode
registry['decoders']['generic']['TG_CAL_RAM3']                   = TG_CAL_RAM3.description, TG_CAL_RAM3.decode
registry['decoders']['generic']['TG_CLK10_2P5_CAL_CNTR']         = TG_CLK10_2P5_CAL_CNTR.description, TG_CLK10_2P5_CAL_CNTR.decode
registry['decoders']['generic']['TG_CLK10_2P5_CAL_MOD']          = TG_CLK10_2P5_CAL_MOD.description, TG_CLK10_2P5_CAL_MOD.decode
registry['decoders']['generic']['TG_CLK10_2P5_CAL_RDBK']         = TG_CLK10_2P5_CAL_RDBK.description, TG_CLK10_2P5_CAL_RDBK.decode
registry['decoders']['generic']['TG_CLK10_2P5_CAL_VAL']          = TG_CLK10_2P5_CAL_VAL.description, TG_CLK10_2P5_CAL_VAL.decode
registry['decoders']['generic']['TG_C_DRV_CAL']                  = TG_C_DRV_CAL.description, TG_C_DRV_CAL.decode
registry['decoders']['generic']['TG_C_DRV_VRN_CAL_RAM']          = TG_C_DRV_VRN_CAL_RAM.description, TG_C_DRV_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_C_DRV_VRN_CFG']              = TG_C_DRV_VRN_CFG.description, TG_C_DRV_VRN_CFG.decode
registry['decoders']['generic']['TG_C_EXP_CAL']                  = TG_C_EXP_CAL.description, TG_C_EXP_CAL.decode
registry['decoders']['generic']['TG_C_EXP_VRN_CAL_RAM']          = TG_C_EXP_VRN_CAL_RAM.description, TG_C_EXP_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_C_EXP_VRN_CFG']              = TG_C_EXP_VRN_CFG.description, TG_C_EXP_VRN_CFG.decode
registry['decoders']['generic']['TG_C_FF_DRV_DAT']               = TG_C_FF_DRV_DAT.description, TG_C_FF_DRV_DAT.decode
registry['decoders']['generic']['TG_C_FF_DRV_VRN']               = TG_C_FF_DRV_VRN.description, TG_C_FF_DRV_VRN.decode
registry['decoders']['generic']['TG_C_FF_EXP_DAT']               = TG_C_FF_EXP_DAT.description, TG_C_FF_EXP_DAT.decode
registry['decoders']['generic']['TG_C_FF_EXP_VRN']               = TG_C_FF_EXP_VRN.description, TG_C_FF_EXP_VRN.decode
registry['decoders']['generic']['TG_C_FF_STB']                   = TG_C_FF_STB.description, TG_C_FF_STB.decode
registry['decoders']['generic']['TG_C_FP_STB_RD']                = TG_C_FP_STB_RD.description, TG_C_FP_STB_RD.decode
registry['decoders']['generic']['TG_DBG_HI_CMPR']                = TG_DBG_HI_CMPR.description, TG_DBG_HI_CMPR.decode
registry['decoders']['generic']['TG_DBG_LO_CMPR']                = TG_DBG_LO_CMPR.description, TG_DBG_LO_CMPR.decode
registry['decoders']['generic']['TG_DBG_SS_DATA_MX']             = TG_DBG_SS_DATA_MX.description, TG_DBG_SS_DATA_MX.decode
registry['decoders']['generic']['TG_DBG_SS_DATA_RDBK']           = TG_DBG_SS_DATA_RDBK.description, TG_DBG_SS_DATA_RDBK.decode
registry['decoders']['generic']['TG_DBG_SW_CFG']                 = TG_DBG_SW_CFG.description, TG_DBG_SW_CFG.decode
registry['decoders']['generic']['TG_DBG_SW_MX']                  = TG_DBG_SW_MX.description, TG_DBG_SW_MX.decode
registry['decoders']['generic']['TG_DFLT_PER_VAL']               = TG_DFLT_PER_VAL.description, TG_DFLT_PER_VAL.decode
registry['decoders']['generic']['TG_D_DRV_CAL']                  = TG_D_DRV_CAL.description, TG_D_DRV_CAL.decode
registry['decoders']['generic']['TG_D_DRV_VRN_CAL_RAM']          = TG_D_DRV_VRN_CAL_RAM.description, TG_D_DRV_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_D_DRV_VRN_CFG']              = TG_D_DRV_VRN_CFG.description, TG_D_DRV_VRN_CFG.decode
registry['decoders']['generic']['TG_D_EXP_CAL']                  = TG_D_EXP_CAL.description, TG_D_EXP_CAL.decode
registry['decoders']['generic']['TG_D_EXP_VRN_CAL_RAM']          = TG_D_EXP_VRN_CAL_RAM.description, TG_D_EXP_VRN_CAL_RAM.decode
registry['decoders']['generic']['TG_D_EXP_VRN_CFG']              = TG_D_EXP_VRN_CFG.description, TG_D_EXP_VRN_CFG.decode
registry['decoders']['generic']['TG_D_FF_DRV_DAT']               = TG_D_FF_DRV_DAT.description, TG_D_FF_DRV_DAT.decode
registry['decoders']['generic']['TG_D_FF_DRV_VRN']               = TG_D_FF_DRV_VRN.description, TG_D_FF_DRV_VRN.decode
registry['decoders']['generic']['TG_D_FF_EXP_DAT']               = TG_D_FF_EXP_DAT.description, TG_D_FF_EXP_DAT.decode
registry['decoders']['generic']['TG_D_FF_EXP_VRN']               = TG_D_FF_EXP_VRN.description, TG_D_FF_EXP_VRN.decode
registry['decoders']['generic']['TG_D_FF_STB']                   = TG_D_FF_STB.description, TG_D_FF_STB.decode
registry['decoders']['generic']['TG_D_FP_STB_RD']                = TG_D_FP_STB_RD.description, TG_D_FP_STB_RD.decode
registry['decoders']['generic']['TG_EDGES_DIS']                  = TG_EDGES_DIS.description, TG_EDGES_DIS.decode
registry['decoders']['generic']['TG_EVEN_ODD_CH_MX_MOD']         = TG_EVEN_ODD_CH_MX_MOD.description, TG_EVEN_ODD_CH_MX_MOD.decode
registry['decoders']['generic']['TG_FAIL_MX_PF']                 = TG_FAIL_MX_PF.description, TG_FAIL_MX_PF.decode
registry['decoders']['generic']['TG_FMT_DRV_DD']                 = TG_FMT_DRV_DD.description, TG_FMT_DRV_DD.decode
registry['decoders']['generic']['TG_FMT_DRV_HIZ']                = TG_FMT_DRV_HIZ.description, TG_FMT_DRV_HIZ.decode
registry['decoders']['generic']['TG_FMT_DRV_MISC']               = TG_FMT_DRV_MISC.description, TG_FMT_DRV_MISC.decode
registry['decoders']['generic']['TG_FMT_EXP_HIZ']                = TG_FMT_EXP_HIZ.description, TG_FMT_EXP_HIZ.decode
registry['decoders']['generic']['TG_FMT_EXP_WIND']               = TG_FMT_EXP_WIND.description, TG_FMT_EXP_WIND.decode
registry['decoders']['generic']['TG_FMT_FAIL_MOD']               = TG_FMT_FAIL_MOD.description, TG_FMT_FAIL_MOD.decode
registry['decoders']['generic']['TG_FMT_HIZ_MOD']                = TG_FMT_HIZ_MOD.description, TG_FMT_HIZ_MOD.decode
registry['decoders']['generic']['TG_FMT_LOG_RAM0']               = TG_FMT_LOG_RAM0.description, TG_FMT_LOG_RAM0.decode
registry['decoders']['generic']['TG_FMT_LOG_RAM1']               = TG_FMT_LOG_RAM1.description, TG_FMT_LOG_RAM1.decode
registry['decoders']['generic']['TG_FMT_RST_EN']                 = TG_FMT_RST_EN.description, TG_FMT_RST_EN.decode
registry['decoders']['generic']['TG_FP_ACCU_FAIL']               = TG_FP_ACCU_FAIL.description, TG_FP_ACCU_FAIL.decode
registry['decoders']['generic']['TG_FP_FC_A']                    = TG_FP_FC_A.description, TG_FP_FC_A.decode
registry['decoders']['generic']['TG_FP_FC_B']                    = TG_FP_FC_B.description, TG_FP_FC_B.decode
registry['decoders']['generic']['TG_FP_LF_SHFT']                 = TG_FP_LF_SHFT.description, TG_FP_LF_SHFT.decode
registry['decoders']['generic']['TG_FRC_DFLT_PER']               = TG_FRC_DFLT_PER.description, TG_FRC_DFLT_PER.decode
registry['decoders']['generic']['TG_FS_RAM']                     = TG_FS_RAM.description, TG_FS_RAM.decode
registry['decoders']['generic']['TG_FS_RAM_A']                   = TG_FS_RAM_A.description, TG_FS_RAM_A.decode
registry['decoders']['generic']['TG_FS_RAM_B']                   = TG_FS_RAM_B.description, TG_FS_RAM_B.decode
registry['decoders']['generic']['TG_FS_RAM_C']                   = TG_FS_RAM_C.description, TG_FS_RAM_C.decode
registry['decoders']['generic']['TG_FS_RAM_D']                   = TG_FS_RAM_D.description, TG_FS_RAM_D.decode
registry['decoders']['generic']['TG_HST_ADD']                    = TG_HST_ADD.description, TG_HST_ADD.decode
registry['decoders']['generic']['TG_HST_MOD']                    = TG_HST_MOD.description, TG_HST_MOD.decode
registry['decoders']['generic']['TG_HST_RAM']                    = TG_HST_RAM.description, TG_HST_RAM.decode
registry['decoders']['generic']['TG_IN_MX_ADD_M']                = TG_IN_MX_ADD_M.description, TG_IN_MX_ADD_M.decode
registry['decoders']['generic']['TG_IN_MX_ADD_N']                = TG_IN_MX_ADD_N.description, TG_IN_MX_ADD_N.decode
registry['decoders']['generic']['TG_IN_MX_DAT_M']                = TG_IN_MX_DAT_M.description, TG_IN_MX_DAT_M.decode
registry['decoders']['generic']['TG_IN_MX_DAT_N']                = TG_IN_MX_DAT_N.description, TG_IN_MX_DAT_N.decode
registry['decoders']['generic']['TG_IN_MX_DAT_O']                = TG_IN_MX_DAT_O.description, TG_IN_MX_DAT_O.decode
registry['decoders']['generic']['TG_IN_MX_DAT_P']                = TG_IN_MX_DAT_P.description, TG_IN_MX_DAT_P.decode
registry['decoders']['generic']['TG_LATE_FF_RAM']                = TG_LATE_FF_RAM.description, TG_LATE_FF_RAM.decode
registry['decoders']['generic']['TG_OUT_MX_A']                   = TG_OUT_MX_A.description, TG_OUT_MX_A.decode
registry['decoders']['generic']['TG_OUT_MX_B']                   = TG_OUT_MX_B.description, TG_OUT_MX_B.decode
registry['decoders']['generic']['TG_OUT_MX_C']                   = TG_OUT_MX_C.description, TG_OUT_MX_C.decode
registry['decoders']['generic']['TG_OUT_MX_D']                   = TG_OUT_MX_D.description, TG_OUT_MX_D.decode
registry['decoders']['generic']['TG_PER_EXP_RAM']                = TG_PER_EXP_RAM.description, TG_PER_EXP_RAM.decode
registry['decoders']['generic']['TG_PER_RAM']                    = TG_PER_RAM.description, TG_PER_RAM.decode
registry['decoders']['generic']['TG_RAM_SPARE0']                 = TG_RAM_SPARE0.description, TG_RAM_SPARE0.decode
registry['decoders']['generic']['TG_RAM_SPARE1']                 = TG_RAM_SPARE1.description, TG_RAM_SPARE1.decode
registry['decoders']['generic']['TG_RAM_SPARE2']                 = TG_RAM_SPARE2.description, TG_RAM_SPARE2.decode
registry['decoders']['generic']['TG_RAM_SPARE3']                 = TG_RAM_SPARE3.description, TG_RAM_SPARE3.decode
registry['decoders']['generic']['TG_RAM_SPARE4']                 = TG_RAM_SPARE4.description, TG_RAM_SPARE4.decode
registry['decoders']['generic']['TG_RAM_SPARE5']                 = TG_RAM_SPARE5.description, TG_RAM_SPARE5.decode
registry['decoders']['generic']['TG_RAM_SPARE6']                 = TG_RAM_SPARE6.description, TG_RAM_SPARE6.decode
registry['decoders']['generic']['TG_RAM_SPARE7']                 = TG_RAM_SPARE7.description, TG_RAM_SPARE7.decode
registry['decoders']['generic']['TG_SCF_CMP']                    = TG_SCF_CMP.description, TG_SCF_CMP.decode
registry['decoders']['generic']['TG_SPARE0']                     = TG_SPARE0.description, TG_SPARE0.decode
registry['decoders']['generic']['TG_SPARE1']                     = TG_SPARE1.description, TG_SPARE1.decode
registry['decoders']['generic']['TG_SPARE2']                     = TG_SPARE2.description, TG_SPARE2.decode
registry['decoders']['generic']['TG_SPARE3']                     = TG_SPARE3.description, TG_SPARE3.decode
registry['decoders']['generic']['TG_SPARE4']                     = TG_SPARE4.description, TG_SPARE4.decode
registry['decoders']['generic']['TG_SPARE5']                     = TG_SPARE5.description, TG_SPARE5.decode
registry['decoders']['generic']['TG_SPARE6']                     = TG_SPARE6.description, TG_SPARE6.decode
registry['decoders']['generic']['TG_SPARE7']                     = TG_SPARE7.description, TG_SPARE7.decode
registry['decoders']['generic']['TG_SPARE8']                     = TG_SPARE8.description, TG_SPARE8.decode
registry['decoders']['generic']['TG_SPARE9']                     = TG_SPARE9.description, TG_SPARE9.decode
registry['decoders']['generic']['TG_SS_RAM']                     = TG_SS_RAM.description, TG_SS_RAM.decode
registry['decoders']['generic']['TG_STRT_PER']                   = TG_STRT_PER.description, TG_STRT_PER.decode
registry['decoders']['generic']['TG_SW_CLK_SRC']                 = TG_SW_CLK_SRC.description, TG_SW_CLK_SRC.decode
registry['decoders']['generic']['TG_TS_RAM_A']                   = TG_TS_RAM_A.description, TG_TS_RAM_A.decode
registry['decoders']['generic']['TG_TS_RAM_B']                   = TG_TS_RAM_B.description, TG_TS_RAM_B.decode
registry['decoders']['generic']['TG_TS_RAM_C']                   = TG_TS_RAM_C.description, TG_TS_RAM_C.decode
registry['decoders']['generic']['TG_TS_RAM_D']                   = TG_TS_RAM_D.description, TG_TS_RAM_D.decode
registry['decoders']['generic']['TG_VRN_SDB_MOD']                = TG_VRN_SDB_MOD.description, TG_VRN_SDB_MOD.decode
registry['decoders']['generic']['VGEN_FRAME']                    = VGEN_FRAME.description, VGEN_FRAME.decode
registry['decoders']['generic']['VMC_CAPTURE_COUNT']             = VMC_CAPTURE_COUNT.description, VMC_CAPTURE_COUNT.decode
registry['decoders']['generic']['VMC_CAPTURE_COUNT_DC']          = VMC_CAPTURE_COUNT_DC.description, VMC_CAPTURE_COUNT_DC.decode
registry['decoders']['generic']['VMC_CAPTURE_COUNT_FC']          = VMC_CAPTURE_COUNT_FC.description, VMC_CAPTURE_COUNT_FC.decode
registry['decoders']['generic']['VMC_CGEN_ARM_ADDR']             = VMC_CGEN_ARM_ADDR.description, VMC_CGEN_ARM_ADDR.decode
registry['decoders']['generic']['VMC_CGEN_CAPTURE_LENGTH']       = VMC_CGEN_CAPTURE_LENGTH.description, VMC_CGEN_CAPTURE_LENGTH.decode
registry['decoders']['generic']['VMC_CGEN_CSR']                  = VMC_CGEN_CSR.description, VMC_CGEN_CSR.decode
registry['decoders']['generic']['VMC_CGEN_CYCLE_COUNT']          = VMC_CGEN_CYCLE_COUNT.description, VMC_CGEN_CYCLE_COUNT.decode
registry['decoders']['generic']['VMC_CGEN_DBG_CAPTURE_ADDR']     = VMC_CGEN_DBG_CAPTURE_ADDR.description, VMC_CGEN_DBG_CAPTURE_ADDR.decode
registry['decoders']['generic']['VMC_CGEN_DBG_CAPTURE_CRC32_HI'] = VMC_CGEN_DBG_CAPTURE_CRC32_HI.description, VMC_CGEN_DBG_CAPTURE_CRC32_HI.decode
registry['decoders']['generic']['VMC_CGEN_DBG_CAPTURE_CRC32_LO'] = VMC_CGEN_DBG_CAPTURE_CRC32_LO.description, VMC_CGEN_DBG_CAPTURE_CRC32_LO.decode
registry['decoders']['generic']['VMC_CGEN_DBG_CAPTURE_DATA0']    = VMC_CGEN_DBG_CAPTURE_DATA0.description, VMC_CGEN_DBG_CAPTURE_DATA0.decode
registry['decoders']['generic']['VMC_CGEN_DBG_CAPTURE_DATA1']    = VMC_CGEN_DBG_CAPTURE_DATA1.description, VMC_CGEN_DBG_CAPTURE_DATA1.decode
registry['decoders']['generic']['VMC_CGEN_DBG_CONTEXT_DATA0']    = VMC_CGEN_DBG_CONTEXT_DATA0.description, VMC_CGEN_DBG_CONTEXT_DATA0.decode
registry['decoders']['generic']['VMC_CGEN_DBG_CONTEXT_DATA1']    = VMC_CGEN_DBG_CONTEXT_DATA1.description, VMC_CGEN_DBG_CONTEXT_DATA1.decode
registry['decoders']['generic']['VMC_CGEN_DBG_STORE_DATA0']      = VMC_CGEN_DBG_STORE_DATA0.description, VMC_CGEN_DBG_STORE_DATA0.decode
registry['decoders']['generic']['VMC_CGEN_DBG_STORE_DATA1']      = VMC_CGEN_DBG_STORE_DATA1.description, VMC_CGEN_DBG_STORE_DATA1.decode
registry['decoders']['generic']['VMC_CGEN_DBG_STORE_DATA2']      = VMC_CGEN_DBG_STORE_DATA2.description, VMC_CGEN_DBG_STORE_DATA2.decode
registry['decoders']['generic']['VMC_CGEN_DES0']                 = VMC_CGEN_DES0.description, VMC_CGEN_DES0.decode
registry['decoders']['generic']['VMC_CGEN_DES0_COUNT']           = VMC_CGEN_DES0_COUNT.description, VMC_CGEN_DES0_COUNT.decode
registry['decoders']['generic']['VMC_CGEN_DES1']                 = VMC_CGEN_DES1.description, VMC_CGEN_DES1.decode
registry['decoders']['generic']['VMC_CGEN_DES1_COUNT']           = VMC_CGEN_DES1_COUNT.description, VMC_CGEN_DES1_COUNT.decode
registry['decoders']['generic']['VMC_CGEN_DES2']                 = VMC_CGEN_DES2.description, VMC_CGEN_DES2.decode
registry['decoders']['generic']['VMC_CGEN_DES2_COUNT']           = VMC_CGEN_DES2_COUNT.description, VMC_CGEN_DES2_COUNT.decode
registry['decoders']['generic']['VMC_CGEN_DES3']                 = VMC_CGEN_DES3.description, VMC_CGEN_DES3.decode
registry['decoders']['generic']['VMC_CGEN_DES3_COUNT']           = VMC_CGEN_DES3_COUNT.description, VMC_CGEN_DES3_COUNT.decode
registry['decoders']['generic']['VMC_CGEN_DES_COUNT']            = VMC_CGEN_DES_COUNT.description, VMC_CGEN_DES_COUNT.decode
registry['decoders']['generic']['VMC_CGEN_DES_CSR']              = VMC_CGEN_DES_CSR.description, VMC_CGEN_DES_CSR.decode
registry['decoders']['generic']['VMC_CGEN_DES_SEQNUM']           = VMC_CGEN_DES_SEQNUM.description, VMC_CGEN_DES_SEQNUM.decode
registry['decoders']['generic']['VMC_CGEN_INPUT_FILTER_CSR']     = VMC_CGEN_INPUT_FILTER_CSR.description, VMC_CGEN_INPUT_FILTER_CSR.decode
registry['decoders']['generic']['VMC_CGEN_TRIGGER_COUNT']        = VMC_CGEN_TRIGGER_COUNT.description, VMC_CGEN_TRIGGER_COUNT.decode
registry['decoders']['generic']['VMC_CLC_AUTO_INC']              = VMC_CLC_AUTO_INC.description, VMC_CLC_AUTO_INC.decode
registry['decoders']['generic']['VMC_CLC_CSR']                   = VMC_CLC_CSR.description, VMC_CLC_CSR.decode
registry['decoders']['generic']['VMC_CLC_DIRECT_ACCESS']         = VMC_CLC_DIRECT_ACCESS.description, VMC_CLC_DIRECT_ACCESS.decode
registry['decoders']['generic']['VMC_CLC_DIRECT_ACCESS_0']       = VMC_CLC_DIRECT_ACCESS_0.description, VMC_CLC_DIRECT_ACCESS_0.decode
registry['decoders']['generic']['VMC_CLC_DIRECT_ACCESS_1']       = VMC_CLC_DIRECT_ACCESS_1.description, VMC_CLC_DIRECT_ACCESS_1.decode
registry['decoders']['generic']['VMC_CLC_DIRECT_ACCESS_2']       = VMC_CLC_DIRECT_ACCESS_2.description, VMC_CLC_DIRECT_ACCESS_2.decode
registry['decoders']['generic']['VMC_CLC_PTR']                   = VMC_CLC_PTR.description, VMC_CLC_PTR.decode
registry['decoders']['generic']['VMC_CMM_CSR']                   = VMC_CMM_CSR.description, VMC_CMM_CSR.decode
registry['decoders']['generic']['VMC_CMM_DA']                    = VMC_CMM_DA.description, VMC_CMM_DA.decode
registry['decoders']['generic']['VMC_CMM_DA0']                   = VMC_CMM_DA0.description, VMC_CMM_DA0.decode
registry['decoders']['generic']['VMC_CMM_DA1']                   = VMC_CMM_DA1.description, VMC_CMM_DA1.decode
registry['decoders']['generic']['VMC_CMM_DA2']                   = VMC_CMM_DA2.description, VMC_CMM_DA2.decode
registry['decoders']['generic']['VMC_CMM_ERR_ADDR']              = VMC_CMM_ERR_ADDR.description, VMC_CMM_ERR_ADDR.decode
registry['decoders']['generic']['VMC_CMM_EXP']                   = VMC_CMM_EXP.description, VMC_CMM_EXP.decode
registry['decoders']['generic']['VMC_CMM_EXP0']                  = VMC_CMM_EXP0.description, VMC_CMM_EXP0.decode
registry['decoders']['generic']['VMC_CMM_EXP1']                  = VMC_CMM_EXP1.description, VMC_CMM_EXP1.decode
registry['decoders']['generic']['VMC_CMM_EXP2']                  = VMC_CMM_EXP2.description, VMC_CMM_EXP2.decode
registry['decoders']['generic']['VMC_CMM_MEM_ERR_CNT']           = VMC_CMM_MEM_ERR_CNT.description, VMC_CMM_MEM_ERR_CNT.decode
registry['decoders']['generic']['VMC_CMM_MSK']                   = VMC_CMM_MSK.description, VMC_CMM_MSK.decode
registry['decoders']['generic']['VMC_CMM_MSK0']                  = VMC_CMM_MSK0.description, VMC_CMM_MSK0.decode
registry['decoders']['generic']['VMC_CMM_MSK1']                  = VMC_CMM_MSK1.description, VMC_CMM_MSK1.decode
registry['decoders']['generic']['VMC_CMM_MSK2']                  = VMC_CMM_MSK2.description, VMC_CMM_MSK2.decode
registry['decoders']['generic']['VMC_CMM_START_PTR']             = VMC_CMM_START_PTR.description, VMC_CMM_START_PTR.decode
registry['decoders']['generic']['VMC_CMM_STOP_PTR']              = VMC_CMM_STOP_PTR.description, VMC_CMM_STOP_PTR.decode
registry['decoders']['generic']['VMC_CSC_CSR']                   = VMC_CSC_CSR.description, VMC_CSC_CSR.decode
registry['decoders']['generic']['VMC_CSC_PTR']                   = VMC_CSC_PTR.description, VMC_CSC_PTR.decode
registry['decoders']['generic']['VMC_DCM_CSR']                   = VMC_DCM_CSR.description, VMC_DCM_CSR.decode
registry['decoders']['generic']['VMC_DCM_DES_FILTER']            = VMC_DCM_DES_FILTER.description, VMC_DCM_DES_FILTER.decode
registry['decoders']['generic']['VMC_DCM_DES_SEQNUM']            = VMC_DCM_DES_SEQNUM.description, VMC_DCM_DES_SEQNUM.decode
registry['decoders']['generic']['VMC_DCM_HIT_COUNT']             = VMC_DCM_HIT_COUNT.description, VMC_DCM_HIT_COUNT.decode
registry['decoders']['generic']['VMC_DCM_RANGE_START']           = VMC_DCM_RANGE_START.description, VMC_DCM_RANGE_START.decode
registry['decoders']['generic']['VMC_DCM_RANGE_STOP']            = VMC_DCM_RANGE_STOP.description, VMC_DCM_RANGE_STOP.decode
registry['decoders']['generic']['VMC_FCC_CSR']                   = VMC_FCC_CSR.description, VMC_FCC_CSR.decode
registry['decoders']['generic']['VMC_FCC_IFC']                   = VMC_FCC_IFC.description, VMC_FCC_IFC.decode
registry['decoders']['generic']['VMC_FCC_TRC']                   = VMC_FCC_TRC.description, VMC_FCC_TRC.decode
registry['decoders']['generic']['VMC_FCC_TSTCA']                 = VMC_FCC_TSTCA.description, VMC_FCC_TSTCA.decode
registry['decoders']['generic']['VMC_FCC_TSTCB']                 = VMC_FCC_TSTCB.description, VMC_FCC_TSTCB.decode
registry['decoders']['generic']['VMC_FUNC_CSR']                  = VMC_FUNC_CSR.description, VMC_FUNC_CSR.decode
registry['decoders']['generic']['VMC_FW_REV']                    = VMC_FW_REV.description, VMC_FW_REV.decode
registry['decoders']['generic']['VMC_PAT_START_CSR']             = VMC_PAT_START_CSR.description, VMC_PAT_START_CSR.decode
registry['decoders']['generic']['VMC_PFC_FAIL_COUNT']            = VMC_PFC_FAIL_COUNT.description, VMC_PFC_FAIL_COUNT.decode
registry['decoders']['generic']['VMC_PFC_FAIL_FLAG']             = VMC_PFC_FAIL_FLAG.description, VMC_PFC_FAIL_FLAG.decode
registry['decoders']['generic']['VMC_PVC_RUN_BASE']              = VMC_PVC_RUN_BASE.description, VMC_PVC_RUN_BASE.decode
registry['decoders']['generic']['VMC_PVC_RUN_PTR']               = VMC_PVC_RUN_PTR.description, VMC_PVC_RUN_PTR.decode
registry['decoders']['generic']['VMC_PVL_STREAM']                = VMC_PVL_STREAM.description, VMC_PVL_STREAM.decode
registry['decoders']['generic']['VMC_RESUME_CSR']                = VMC_RESUME_CSR.description, VMC_RESUME_CSR.decode
registry['decoders']['generic']['VMC_RESUME_LATENCY_CNT']        = VMC_RESUME_LATENCY_CNT.description, VMC_RESUME_LATENCY_CNT.decode
registry['decoders']['generic']['VMC_RESUME_LATENCY_MEAS']       = VMC_RESUME_LATENCY_MEAS.description, VMC_RESUME_LATENCY_MEAS.decode
registry['decoders']['generic']['VMC_RST']                       = VMC_RST.description, VMC_RST.decode
registry['decoders']['generic']['VMC_RTE_IN_CSR0']               = VMC_RTE_IN_CSR0.description, VMC_RTE_IN_CSR0.decode
registry['decoders']['generic']['VMC_RTE_IO_CTRL']               = VMC_RTE_IO_CTRL.description, VMC_RTE_IO_CTRL.decode
registry['decoders']['generic']['VMC_RTE_IO_CTRL_1']             = VMC_RTE_IO_CTRL_1.description, VMC_RTE_IO_CTRL_1.decode
registry['decoders']['generic']['VMC_SCAN_CFG_BUS']              = VMC_SCAN_CFG_BUS.description, VMC_SCAN_CFG_BUS.decode
registry['decoders']['generic']['VMC_SCAN_CSR']                  = VMC_SCAN_CSR.description, VMC_SCAN_CSR.decode
registry['decoders']['generic']['VMC_SCAN_ID']                   = VMC_SCAN_ID.description, VMC_SCAN_ID.decode
registry['decoders']['generic']['VMC_SCAN_RUN_OFFSET']           = VMC_SCAN_RUN_OFFSET.description, VMC_SCAN_RUN_OFFSET.decode
registry['decoders']['generic']['VMC_SCAN_RUN_PTR']              = VMC_SCAN_RUN_PTR.description, VMC_SCAN_RUN_PTR.decode
registry['decoders']['generic']['VMC_SEQ_CURR_IPTR']             = VMC_SEQ_CURR_IPTR.description, VMC_SEQ_CURR_IPTR.decode
registry['decoders']['generic']['VMC_SEQ_GOTO_PTR_4']            = VMC_SEQ_GOTO_PTR_4.description, VMC_SEQ_GOTO_PTR_4.decode
registry['decoders']['generic']['VMC_SEQ_GOTO_PTR_5']            = VMC_SEQ_GOTO_PTR_5.description, VMC_SEQ_GOTO_PTR_5.decode
registry['decoders']['generic']['VMC_SEQ_GOTO_PTR_6']            = VMC_SEQ_GOTO_PTR_6.description, VMC_SEQ_GOTO_PTR_6.decode
registry['decoders']['generic']['VMC_SEQ_GOTO_PTR_7']            = VMC_SEQ_GOTO_PTR_7.description, VMC_SEQ_GOTO_PTR_7.decode
registry['decoders']['generic']['VMC_SEQ_IPTR_CHKSUM']           = VMC_SEQ_IPTR_CHKSUM.description, VMC_SEQ_IPTR_CHKSUM.decode
registry['decoders']['generic']['VMC_SIGNAL_ID']                 = VMC_SIGNAL_ID.description, VMC_SIGNAL_ID.decode
registry['decoders']['generic']['VMC_SITE_ID']                   = VMC_SITE_ID.description, VMC_SITE_ID.decode
registry['decoders']['generic']['VMC_STAT_FLG']                  = VMC_STAT_FLG.description, VMC_STAT_FLG.decode
registry['decoders']['generic']['VMC_STAT_FLG_CLR']              = VMC_STAT_FLG_CLR.description, VMC_STAT_FLG_CLR.decode
registry['decoders']['generic']['VMC_STAT_FLG_SET']              = VMC_STAT_FLG_SET.description, VMC_STAT_FLG_SET.decode
registry['decoders']['generic']['VMC_SVL_STREAM']                = VMC_SVL_STREAM.description, VMC_SVL_STREAM.decode
registry['decoders']['generic']['VMC_TEST_POINT_REG']            = VMC_TEST_POINT_REG.description, VMC_TEST_POINT_REG.decode
registry['decoders']['generic']['VMC_TEST_REG']                  = VMC_TEST_REG.description, VMC_TEST_REG.decode
registry['decoders']['generic']['VMC_TRIG_FLG_EN']               = VMC_TRIG_FLG_EN.description, VMC_TRIG_FLG_EN.decode
registry['decoders']['generic']['VMC_TRIG_FLG_GEN']              = VMC_TRIG_FLG_GEN.description, VMC_TRIG_FLG_GEN.decode
registry['decoders']['generic']['VMC_VGEN_CACHE_STATUS']         = VMC_VGEN_CACHE_STATUS.description, VMC_VGEN_CACHE_STATUS.decode
registry['decoders']['generic']['VMC_VGEN_CONCURRENT_COUNT']     = VMC_VGEN_CONCURRENT_COUNT.description, VMC_VGEN_CONCURRENT_COUNT.decode
registry['decoders']['generic']['VMC_VGEN_CONCURRENT_ERR_VAL']   = VMC_VGEN_CONCURRENT_ERR_VAL.description, VMC_VGEN_CONCURRENT_ERR_VAL.decode
registry['decoders']['generic']['VMC_VGEN_CSR']                  = VMC_VGEN_CSR.description, VMC_VGEN_CSR.decode
registry['decoders']['generic']['VMC_VGEN_CSR2']                 = VMC_VGEN_CSR2.description, VMC_VGEN_CSR2.decode
registry['decoders']['generic']['VMC_VGEN_DBG_EMU_ADDR']         = VMC_VGEN_DBG_EMU_ADDR.description, VMC_VGEN_DBG_EMU_ADDR.decode
registry['decoders']['generic']['VMC_VGEN_LOCAL_CTRLR']          = VMC_VGEN_LOCAL_CTRLR.description, VMC_VGEN_LOCAL_CTRLR.decode
registry['decoders']['generic']['VMC_VGEN_STAT']                 = VMC_VGEN_STAT.description, VMC_VGEN_STAT.decode
registry['decoders']['generic']['VMC_VGEN_TAGGED_COUNT_OMNI']    = VMC_VGEN_TAGGED_COUNT_OMNI.description, VMC_VGEN_TAGGED_COUNT_OMNI.decode
registry['decoders']['generic']['VMC_VGEN_TAGGED_COUNT_VMC']     = VMC_VGEN_TAGGED_COUNT_VMC.description, VMC_VGEN_TAGGED_COUNT_VMC.decode
registry['decoders']['generic']['VMC_VLC_AUTO_INC']              = VMC_VLC_AUTO_INC.description, VMC_VLC_AUTO_INC.decode
registry['decoders']['generic']['VMC_VLC_CSR']                   = VMC_VLC_CSR.description, VMC_VLC_CSR.decode
registry['decoders']['generic']['VMC_VLC_DA_MASK']               = VMC_VLC_DA_MASK.description, VMC_VLC_DA_MASK.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS']         = VMC_VLC_DIRECT_ACCESS.description, VMC_VLC_DIRECT_ACCESS.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS_0']       = VMC_VLC_DIRECT_ACCESS_0.description, VMC_VLC_DIRECT_ACCESS_0.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS_1']       = VMC_VLC_DIRECT_ACCESS_1.description, VMC_VLC_DIRECT_ACCESS_1.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS_2']       = VMC_VLC_DIRECT_ACCESS_2.description, VMC_VLC_DIRECT_ACCESS_2.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS_3']       = VMC_VLC_DIRECT_ACCESS_3.description, VMC_VLC_DIRECT_ACCESS_3.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS_4']       = VMC_VLC_DIRECT_ACCESS_4.description, VMC_VLC_DIRECT_ACCESS_4.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS_5']       = VMC_VLC_DIRECT_ACCESS_5.description, VMC_VLC_DIRECT_ACCESS_5.decode
registry['decoders']['generic']['VMC_VLC_DIRECT_ACCESS_6']       = VMC_VLC_DIRECT_ACCESS_6.description, VMC_VLC_DIRECT_ACCESS_6.decode
registry['decoders']['generic']['VMC_VLC_LFSR']                  = VMC_VLC_LFSR.description, VMC_VLC_LFSR.decode
registry['decoders']['generic']['VMC_VLC_STOP_VECTOR_0']         = VMC_VLC_STOP_VECTOR_0.description, VMC_VLC_STOP_VECTOR_0.decode
registry['decoders']['generic']['VMC_VLC_STOP_VECTOR_1']         = VMC_VLC_STOP_VECTOR_1.description, VMC_VLC_STOP_VECTOR_1.decode
registry['decoders']['generic']['VMC_VLC_STOP_VECTOR_2']         = VMC_VLC_STOP_VECTOR_2.description, VMC_VLC_STOP_VECTOR_2.decode
registry['decoders']['generic']['VMC_VLC_STOP_VECTOR_3']         = VMC_VLC_STOP_VECTOR_3.description, VMC_VLC_STOP_VECTOR_3.decode
registry['decoders']['generic']['VMC_VLC_STOP_VECTOR_4']         = VMC_VLC_STOP_VECTOR_4.description, VMC_VLC_STOP_VECTOR_4.decode
registry['decoders']['generic']['VMC_VLC_STOP_VECTOR_5']         = VMC_VLC_STOP_VECTOR_5.description, VMC_VLC_STOP_VECTOR_5.decode
registry['decoders']['generic']['VMC_VLC_STOP_VECTOR_6']         = VMC_VLC_STOP_VECTOR_6.description, VMC_VLC_STOP_VECTOR_6.decode
registry['decoders']['generic']['VMC_VLD_BAD_CRC16_1ST_ERR']     = VMC_VLD_BAD_CRC16_1ST_ERR.description, VMC_VLD_BAD_CRC16_1ST_ERR.decode
registry['decoders']['generic']['VMC_VLD_BAD_CRC16_COUNT']       = VMC_VLD_BAD_CRC16_COUNT.description, VMC_VLD_BAD_CRC16_COUNT.decode
registry['decoders']['generic']['VMC_VLD_BAD_HDR_1ST_ERR']       = VMC_VLD_BAD_HDR_1ST_ERR.description, VMC_VLD_BAD_HDR_1ST_ERR.decode
registry['decoders']['generic']['VMC_VLD_BAD_HDR_COUNT']         = VMC_VLD_BAD_HDR_COUNT.description, VMC_VLD_BAD_HDR_COUNT.decode
registry['decoders']['generic']['VMC_VLD_COUNT_ACTUAL']          = VMC_VLD_COUNT_ACTUAL.description, VMC_VLD_COUNT_ACTUAL.decode
registry['decoders']['generic']['VMC_VLD_COUNT_EXPECT']          = VMC_VLD_COUNT_EXPECT.description, VMC_VLD_COUNT_EXPECT.decode
registry['decoders']['generic']['VMC_VLD_CSR']                   = VMC_VLD_CSR.description, VMC_VLD_CSR.decode
registry['decoders']['generic']['VMC_VLD_FINAL_CRC16']           = VMC_VLD_FINAL_CRC16.description, VMC_VLD_FINAL_CRC16.decode
registry['decoders']['generic']['VMC_VLD_FINAL_CRC32']           = VMC_VLD_FINAL_CRC32.description, VMC_VLD_FINAL_CRC32.decode
registry['decoders']['generic']['VMC_VLD_PTR']                   = VMC_VLD_PTR.description, VMC_VLD_PTR.decode
registry['decoders']['generic']['VMC_VMM_CSR']                   = VMC_VMM_CSR.description, VMC_VMM_CSR.decode
registry['decoders']['generic']['VMC_VMM_DA']                    = VMC_VMM_DA.description, VMC_VMM_DA.decode
registry['decoders']['generic']['VMC_VMM_DA0']                   = VMC_VMM_DA0.description, VMC_VMM_DA0.decode
registry['decoders']['generic']['VMC_VMM_DA1']                   = VMC_VMM_DA1.description, VMC_VMM_DA1.decode
registry['decoders']['generic']['VMC_VMM_DA2']                   = VMC_VMM_DA2.description, VMC_VMM_DA2.decode
registry['decoders']['generic']['VMC_VMM_DA3']                   = VMC_VMM_DA3.description, VMC_VMM_DA3.decode
registry['decoders']['generic']['VMC_VMM_DA4']                   = VMC_VMM_DA4.description, VMC_VMM_DA4.decode
registry['decoders']['generic']['VMC_VMM_DA5']                   = VMC_VMM_DA5.description, VMC_VMM_DA5.decode
registry['decoders']['generic']['VMC_VMM_DA6']                   = VMC_VMM_DA6.description, VMC_VMM_DA6.decode
registry['decoders']['generic']['VMC_VMM_ERR_ADDR']              = VMC_VMM_ERR_ADDR.description, VMC_VMM_ERR_ADDR.decode
registry['decoders']['generic']['VMC_VMM_EXP']                   = VMC_VMM_EXP.description, VMC_VMM_EXP.decode
registry['decoders']['generic']['VMC_VMM_EXP0']                  = VMC_VMM_EXP0.description, VMC_VMM_EXP0.decode
registry['decoders']['generic']['VMC_VMM_EXP1']                  = VMC_VMM_EXP1.description, VMC_VMM_EXP1.decode
registry['decoders']['generic']['VMC_VMM_EXP2']                  = VMC_VMM_EXP2.description, VMC_VMM_EXP2.decode
registry['decoders']['generic']['VMC_VMM_EXP3']                  = VMC_VMM_EXP3.description, VMC_VMM_EXP3.decode
registry['decoders']['generic']['VMC_VMM_EXP4']                  = VMC_VMM_EXP4.description, VMC_VMM_EXP4.decode
registry['decoders']['generic']['VMC_VMM_EXP5']                  = VMC_VMM_EXP5.description, VMC_VMM_EXP5.decode
registry['decoders']['generic']['VMC_VMM_EXP6']                  = VMC_VMM_EXP6.description, VMC_VMM_EXP6.decode
registry['decoders']['generic']['VMC_VMM_MEM_ERR_CNT']           = VMC_VMM_MEM_ERR_CNT.description, VMC_VMM_MEM_ERR_CNT.decode
registry['decoders']['generic']['VMC_VMM_MSK']                   = VMC_VMM_MSK.description, VMC_VMM_MSK.decode
registry['decoders']['generic']['VMC_VMM_MSK0']                  = VMC_VMM_MSK0.description, VMC_VMM_MSK0.decode
registry['decoders']['generic']['VMC_VMM_MSK1']                  = VMC_VMM_MSK1.description, VMC_VMM_MSK1.decode
registry['decoders']['generic']['VMC_VMM_MSK2']                  = VMC_VMM_MSK2.description, VMC_VMM_MSK2.decode
registry['decoders']['generic']['VMC_VMM_MSK3']                  = VMC_VMM_MSK3.description, VMC_VMM_MSK3.decode
registry['decoders']['generic']['VMC_VMM_MSK4']                  = VMC_VMM_MSK4.description, VMC_VMM_MSK4.decode
registry['decoders']['generic']['VMC_VMM_MSK5']                  = VMC_VMM_MSK5.description, VMC_VMM_MSK5.decode
registry['decoders']['generic']['VMC_VMM_MSK6']                  = VMC_VMM_MSK6.description, VMC_VMM_MSK6.decode
registry['decoders']['generic']['VMC_VMM_START_PTR']             = VMC_VMM_START_PTR.description, VMC_VMM_START_PTR.decode
registry['decoders']['generic']['VMC_VMM_STOP_PTR']              = VMC_VMM_STOP_PTR.description, VMC_VMM_STOP_PTR.decode
