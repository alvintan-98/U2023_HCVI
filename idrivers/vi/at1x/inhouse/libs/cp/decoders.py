#!/usr/bin/python3
# Thu Jan 18 17:47:27 2018
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class BD_CMD_CUR_ADR:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_CMD_CUR_ADR):

        FIELD_VAL = (BD_CMD_CUR_ADR & CHEZ.BD_CMD_CUR_ADR_VAL) >> CHEZ.BD_CMD_CUR_ADR_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class BD_CMD_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(BD_CMD_MEM):

        FIELD_VAL = (BD_CMD_MEM & CHEZ.BD_CMD_MEM_VAL) >> CHEZ.BD_CMD_MEM_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class BD_CMD_MEM_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_CMD_MEM_P):

        FIELD_ADR = (BD_CMD_MEM_P & CHEZ.BD_CMD_MEM_P_ADR) >> CHEZ.BD_CMD_MEM_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class BD_CMD_STOP_ADR:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_CMD_STOP_ADR):

        FIELD_ADR = (BD_CMD_STOP_ADR & CHEZ.BD_CMD_STOP_ADR_ADR) >> CHEZ.BD_CMD_STOP_ADR_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class BD_CMD_STRT_ADR:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_CMD_STRT_ADR):

        FIELD_ADR = (BD_CMD_STRT_ADR & CHEZ.BD_CMD_STRT_ADR_ADR) >> CHEZ.BD_CMD_STRT_ADR_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class BD_CSR:

    @staticmethod
    def description():
        return ['%20s%19s%15s%9s%9s%6s%6s%7s%7s%4s%5s%10s%6s%6s%6s%6s%6s' % ('DBG_ARMED_WHEN_BUSY', 'DBG_TRIG_NOT_ARMED', 'DPOL_START_ERR', 'ICAL_DIS', 'DCAL_DIS', 'OVERI', 'ABORT', 'RUN_ST', 'SWTRIG', 'ARM', 'DPOL', 'BDMS_MODE', 'SBUSY', 'PBUSY', 'CBUSY', 'IBUSY', 'DBUSY'),'%20s%19s%15s%9s%9s%6s%6s%7s%7s%4s%5s%10s%6s%6s%6s%6s%6s' % ('-------------------', '------------------', '--------------', '--------', '--------', '-----', '-----', '------', '------', '---', '----', '---------', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(BD_CSR):

        FIELD_DBG_ARMED_WHEN_BUSY = (BD_CSR & CHEZ.BD_CSR_DBG_ARMED_WHEN_BUSY) >> CHEZ.BD_CSR_DBG_ARMED_WHEN_BUSY_OFFSET
        FIELD_DBG_TRIG_NOT_ARMED = (BD_CSR & CHEZ.BD_CSR_DBG_TRIG_NOT_ARMED) >> CHEZ.BD_CSR_DBG_TRIG_NOT_ARMED_OFFSET
        FIELD_DPOL_START_ERR = (BD_CSR & CHEZ.BD_CSR_DPOL_START_ERR) >> CHEZ.BD_CSR_DPOL_START_ERR_OFFSET
        FIELD_ICAL_DIS = (BD_CSR & CHEZ.BD_CSR_ICAL_DIS) >> CHEZ.BD_CSR_ICAL_DIS_OFFSET
        FIELD_DCAL_DIS = (BD_CSR & CHEZ.BD_CSR_DCAL_DIS) >> CHEZ.BD_CSR_DCAL_DIS_OFFSET
        FIELD_OVERI = (BD_CSR & CHEZ.BD_CSR_OVERI) >> CHEZ.BD_CSR_OVERI_OFFSET
        FIELD_ABORT = (BD_CSR & CHEZ.BD_CSR_ABORT) >> CHEZ.BD_CSR_ABORT_OFFSET
        FIELD_RUN_ST = (BD_CSR & CHEZ.BD_CSR_RUN_ST) >> CHEZ.BD_CSR_RUN_ST_OFFSET
        FIELD_SWTRIG = (BD_CSR & CHEZ.BD_CSR_SWTRIG) >> CHEZ.BD_CSR_SWTRIG_OFFSET
        FIELD_ARM = (BD_CSR & CHEZ.BD_CSR_ARM) >> CHEZ.BD_CSR_ARM_OFFSET
        FIELD_DPOL = (BD_CSR & CHEZ.BD_CSR_DPOL) >> CHEZ.BD_CSR_DPOL_OFFSET
        FIELD_BDMS_MODE = (BD_CSR & CHEZ.BD_CSR_BDMS_MODE) >> CHEZ.BD_CSR_BDMS_MODE_OFFSET
        FIELD_SBUSY = (BD_CSR & CHEZ.BD_CSR_SBUSY) >> CHEZ.BD_CSR_SBUSY_OFFSET
        FIELD_PBUSY = (BD_CSR & CHEZ.BD_CSR_PBUSY) >> CHEZ.BD_CSR_PBUSY_OFFSET
        FIELD_CBUSY = (BD_CSR & CHEZ.BD_CSR_CBUSY) >> CHEZ.BD_CSR_CBUSY_OFFSET
        FIELD_IBUSY = (BD_CSR & CHEZ.BD_CSR_IBUSY) >> CHEZ.BD_CSR_IBUSY_OFFSET
        FIELD_DBUSY = (BD_CSR & CHEZ.BD_CSR_DBUSY) >> CHEZ.BD_CSR_DBUSY_OFFSET

        return ['%20s%19s%15s%9s%9s%6s%6s%7s%7s%4s%5s%10s%6s%6s%6s%6s%6s' % (ltoa(FIELD_DBG_ARMED_WHEN_BUSY)[-1:],ltoa(FIELD_DBG_TRIG_NOT_ARMED)[-1:],ltoa(FIELD_DPOL_START_ERR)[-1:],ltoa(FIELD_ICAL_DIS)[-1:],ltoa(FIELD_DCAL_DIS)[-1:],ltoa(FIELD_OVERI)[-1:],ltoa(FIELD_ABORT)[-1:],ltoa(FIELD_RUN_ST)[-1:],ltoa(FIELD_SWTRIG)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_DPOL)[-1:],ltoa(FIELD_BDMS_MODE)[-1:],ltoa(FIELD_SBUSY)[-1:],ltoa(FIELD_PBUSY)[-1:],ltoa(FIELD_CBUSY)[-1:],ltoa(FIELD_IBUSY)[-1:],ltoa(FIELD_DBUSY)[-1:])]

################################################################################
#
class BD_DAC_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(BD_DAC_COR):

        FIELD_UNF_OVF = (BD_DAC_COR & CHEZ.BD_DAC_COR_UNF_OVF) >> CHEZ.BD_DAC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (BD_DAC_COR & CHEZ.BD_DAC_COR_VAL) >> CHEZ.BD_DAC_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_DAC_MIRROR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(BD_DAC_MIRROR):

        FIELD_UNF_OVF = (BD_DAC_MIRROR & CHEZ.BD_DAC_MIRROR_UNF_OVF) >> CHEZ.BD_DAC_MIRROR_UNF_OVF_OFFSET
        FIELD_VAL = (BD_DAC_MIRROR & CHEZ.BD_DAC_MIRROR_VAL) >> CHEZ.BD_DAC_MIRROR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_DAC_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_DAC_REF):

        FIELD_VAL = (BD_DAC_REF & CHEZ.BD_DAC_REF_VAL) >> CHEZ.BD_DAC_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_DAC_REF_PRIME:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_DAC_REF_PRIME):

        FIELD_VAL = (BD_DAC_REF_PRIME & CHEZ.BD_DAC_REF_PRIME_VAL) >> CHEZ.BD_DAC_REF_PRIME_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_DAC_STIME:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_DAC_STIME):

        FIELD_VAL = (BD_DAC_STIME & CHEZ.BD_DAC_STIME_VAL) >> CHEZ.BD_DAC_STIME_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class BD_DCAL:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_DCAL):

        FIELD_DATA = (BD_DCAL & CHEZ.BD_DCAL_DATA) >> CHEZ.BD_DCAL_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class BD_DCAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_DCAL_P):

        FIELD_ADR = (BD_DCAL_P & CHEZ.BD_DCAL_P_ADR) >> CHEZ.BD_DCAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class BD_HIST_MEM:

    @staticmethod
    def description():
        return ['%6s%6s' % ('OVERI', 'IVAL'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(BD_HIST_MEM):

        FIELD_OVERI = (BD_HIST_MEM & CHEZ.BD_HIST_MEM_OVERI) >> CHEZ.BD_HIST_MEM_OVERI_OFFSET
        FIELD_IVAL = (BD_HIST_MEM & CHEZ.BD_HIST_MEM_IVAL) >> CHEZ.BD_HIST_MEM_IVAL_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_OVERI)[-1:],ltoa(FIELD_IVAL)[-5:])]

################################################################################
#
class BD_HIST_MEM_CNT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_HIST_MEM_CNT):

        FIELD_VAL = (BD_HIST_MEM_CNT & CHEZ.BD_HIST_MEM_CNT_VAL) >> CHEZ.BD_HIST_MEM_CNT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_HIST_MEM_DMA:

    @staticmethod
    def description():
        return ['%6s%6s' % ('OVERI', 'IVAL'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(BD_HIST_MEM_DMA):

        FIELD_OVERI = (BD_HIST_MEM_DMA & CHEZ.BD_HIST_MEM_DMA_OVERI) >> CHEZ.BD_HIST_MEM_DMA_OVERI_OFFSET
        FIELD_IVAL = (BD_HIST_MEM_DMA & CHEZ.BD_HIST_MEM_DMA_IVAL) >> CHEZ.BD_HIST_MEM_DMA_IVAL_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_OVERI)[-1:],ltoa(FIELD_IVAL)[-5:])]

################################################################################
#
class BD_HIST_MEM_DMA_CHANS:

    @staticmethod
    def description():
        return ['%7s' % ('ENABLE',),'%7s' % ('------',)]

    @staticmethod
    def decode(BD_HIST_MEM_DMA_CHANS):

        FIELD_ENABLE = (BD_HIST_MEM_DMA_CHANS & CHEZ.BD_HIST_MEM_DMA_CHANS_ENABLE) >> CHEZ.BD_HIST_MEM_DMA_CHANS_ENABLE_OFFSET

        return ['%7s' % (ltoa(FIELD_ENABLE)[-1:])]

################################################################################
#
class BD_HIST_MEM_DMA_P:

    @staticmethod
    def description():
        return ['%6s' % ('ADR',),'%6s' % ('-----',)]

    @staticmethod
    def decode(BD_HIST_MEM_DMA_P):

        FIELD_ADR = (BD_HIST_MEM_DMA_P & CHEZ.BD_HIST_MEM_DMA_P_ADR) >> CHEZ.BD_HIST_MEM_DMA_P_ADR_OFFSET

        return ['%6s' % (ltoa(FIELD_ADR)[-5:])]

################################################################################
#
class BD_HIST_MEM_DMA_RDSIZE:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_HIST_MEM_DMA_RDSIZE):

        FIELD_VAL = (BD_HIST_MEM_DMA_RDSIZE & CHEZ.BD_HIST_MEM_DMA_RDSIZE_VAL) >> CHEZ.BD_HIST_MEM_DMA_RDSIZE_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_HIST_MEM_DMA_STADR:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_HIST_MEM_DMA_STADR):

        FIELD_VAL = (BD_HIST_MEM_DMA_STADR & CHEZ.BD_HIST_MEM_DMA_STADR_VAL) >> CHEZ.BD_HIST_MEM_DMA_STADR_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_HIST_MEM_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_HIST_MEM_P):

        FIELD_ADR = (BD_HIST_MEM_P & CHEZ.BD_HIST_MEM_P_ADR) >> CHEZ.BD_HIST_MEM_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class BD_ICAL:

    @staticmethod
    def description():
        return ['%6s' % ('DATA',),'%6s' % ('-----',)]

    @staticmethod
    def decode(BD_ICAL):

        FIELD_DATA = (BD_ICAL & CHEZ.BD_ICAL_DATA) >> CHEZ.BD_ICAL_DATA_OFFSET

        return ['%6s' % (ltoa(FIELD_DATA)[-5:])]

################################################################################
#
class BD_ICAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_ICAL_P):

        FIELD_ADR = (BD_ICAL_P & CHEZ.BD_ICAL_P_ADR) >> CHEZ.BD_ICAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class BD_IPEAK_FV:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_IPEAK_FV):

        FIELD_VAL = (BD_IPEAK_FV & CHEZ.BD_IPEAK_FV_VAL) >> CHEZ.BD_IPEAK_FV_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_IPEAK_MI:

    @staticmethod
    def description():
        return ['%6s%7s%8s%6s' % ('VALID', 'CAL_EN', 'UNF_OVF', 'VAL'),'%6s%7s%8s%6s' % ('-----', '------', '-------', '-----')]

    @staticmethod
    def decode(BD_IPEAK_MI):

        FIELD_VALID = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_VALID) >> CHEZ.BD_IPEAK_MI_VALID_OFFSET
        FIELD_CAL_EN = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_CAL_EN) >> CHEZ.BD_IPEAK_MI_CAL_EN_OFFSET
        FIELD_UNF_OVF = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_UNF_OVF) >> CHEZ.BD_IPEAK_MI_UNF_OVF_OFFSET
        FIELD_VAL = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_VAL) >> CHEZ.BD_IPEAK_MI_VAL_OFFSET

        return ['%6s%7s%8s%6s' % (ltoa(FIELD_VALID)[-1:],ltoa(FIELD_CAL_EN)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class BD_IPEAK_TI:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_IPEAK_TI):

        FIELD_VAL = (BD_IPEAK_TI & CHEZ.BD_IPEAK_TI_VAL) >> CHEZ.BD_IPEAK_TI_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_OVERI_FV:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_OVERI_FV):

        FIELD_VAL = (BD_OVERI_FV & CHEZ.BD_OVERI_FV_VAL) >> CHEZ.BD_OVERI_FV_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_OVERI_MI:

    @staticmethod
    def description():
        return ['%6s%7s%8s%6s' % ('OVERI', 'CAL_EN', 'UNF_OVF', 'VAL'),'%6s%7s%8s%6s' % ('-----', '------', '-------', '-----')]

    @staticmethod
    def decode(BD_OVERI_MI):

        FIELD_OVERI = (BD_OVERI_MI & CHEZ.BD_OVERI_MI_OVERI) >> CHEZ.BD_OVERI_MI_OVERI_OFFSET
        FIELD_CAL_EN = (BD_OVERI_MI & CHEZ.BD_OVERI_MI_CAL_EN) >> CHEZ.BD_OVERI_MI_CAL_EN_OFFSET
        FIELD_UNF_OVF = (BD_OVERI_MI & CHEZ.BD_OVERI_MI_UNF_OVF) >> CHEZ.BD_OVERI_MI_UNF_OVF_OFFSET
        FIELD_VAL = (BD_OVERI_MI & CHEZ.BD_OVERI_MI_VAL) >> CHEZ.BD_OVERI_MI_VAL_OFFSET

        return ['%6s%7s%8s%6s' % (ltoa(FIELD_OVERI)[-1:],ltoa(FIELD_CAL_EN)[-1:],ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class BD_OVERI_TI:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_OVERI_TI):

        FIELD_VAL = (BD_OVERI_TI & CHEZ.BD_OVERI_TI_VAL) >> CHEZ.BD_OVERI_TI_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_PINS:

    @staticmethod
    def description():
        return ['%12s%7s' % ('CLR_RESULTS', 'ENABLE'),'%12s%7s' % ('-----------', '------')]

    @staticmethod
    def decode(BD_PINS):

        FIELD_CLR_RESULTS = (BD_PINS & CHEZ.BD_PINS_CLR_RESULTS) >> CHEZ.BD_PINS_CLR_RESULTS_OFFSET
        FIELD_ENABLE = (BD_PINS & CHEZ.BD_PINS_ENABLE) >> CHEZ.BD_PINS_ENABLE_OFFSET

        return ['%12s%7s' % (ltoa(FIELD_CLR_RESULTS)[-1:],ltoa(FIELD_ENABLE)[-1:])]

################################################################################
#
class BD_RAIL_PWR_SW_TIME:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_RAIL_PWR_SW_TIME):

        FIELD_VAL = (BD_RAIL_PWR_SW_TIME & CHEZ.BD_RAIL_PWR_SW_TIME_VAL) >> CHEZ.BD_RAIL_PWR_SW_TIME_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class BD_SAMP_ACC:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(BD_SAMP_ACC):

        FIELD_VAL = (BD_SAMP_ACC & CHEZ.BD_SAMP_ACC_VAL) >> CHEZ.BD_SAMP_ACC_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class BD_SAMP_CNT:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_SAMP_CNT):

        FIELD_VAL = (BD_SAMP_CNT & CHEZ.BD_SAMP_CNT_VAL) >> CHEZ.BD_SAMP_CNT_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class BD_SAMP_INT:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_SAMP_INT):

        FIELD_VAL = (BD_SAMP_INT & CHEZ.BD_SAMP_INT_VAL) >> CHEZ.BD_SAMP_INT_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class BD_SAMP_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(BD_SAMP_MEM):

        FIELD_DATA = (BD_SAMP_MEM & CHEZ.BD_SAMP_MEM_DATA) >> CHEZ.BD_SAMP_MEM_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class BD_SAMP_MEM_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(BD_SAMP_MEM_DMA):

        FIELD_DATA = (BD_SAMP_MEM_DMA & CHEZ.BD_SAMP_MEM_DMA_DATA) >> CHEZ.BD_SAMP_MEM_DMA_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class BD_SAMP_MEM_DMA_CHANS:

    @staticmethod
    def description():
        return ['%7s' % ('ENABLE',),'%7s' % ('------',)]

    @staticmethod
    def decode(BD_SAMP_MEM_DMA_CHANS):

        FIELD_ENABLE = (BD_SAMP_MEM_DMA_CHANS & CHEZ.BD_SAMP_MEM_DMA_CHANS_ENABLE) >> CHEZ.BD_SAMP_MEM_DMA_CHANS_ENABLE_OFFSET

        return ['%7s' % (ltoa(FIELD_ENABLE)[-1:])]

################################################################################
#
class BD_SAMP_MEM_DMA_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(BD_SAMP_MEM_DMA_P):

        FIELD_ADR = (BD_SAMP_MEM_DMA_P & CHEZ.BD_SAMP_MEM_DMA_P_ADR) >> CHEZ.BD_SAMP_MEM_DMA_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class BD_SAMP_MEM_DMA_RDSIZE:

    @staticmethod
    def description():
        return ['%6s%4s' % ('IONLY', 'VAL'),'%6s%4s' % ('-----', '---')]

    @staticmethod
    def decode(BD_SAMP_MEM_DMA_RDSIZE):

        FIELD_IONLY = (BD_SAMP_MEM_DMA_RDSIZE & CHEZ.BD_SAMP_MEM_DMA_RDSIZE_IONLY) >> CHEZ.BD_SAMP_MEM_DMA_RDSIZE_IONLY_OFFSET
        FIELD_VAL = (BD_SAMP_MEM_DMA_RDSIZE & CHEZ.BD_SAMP_MEM_DMA_RDSIZE_VAL) >> CHEZ.BD_SAMP_MEM_DMA_RDSIZE_VAL_OFFSET

        return ['%6s%4s' % (ltoa(FIELD_IONLY)[-1:],ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class BD_SAMP_MEM_DMA_STADR:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_SAMP_MEM_DMA_STADR):

        FIELD_VAL = (BD_SAMP_MEM_DMA_STADR & CHEZ.BD_SAMP_MEM_DMA_STADR_VAL) >> CHEZ.BD_SAMP_MEM_DMA_STADR_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class BD_SAMP_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_SAMP_MEM_P):

        FIELD_ADR = (BD_SAMP_MEM_P & CHEZ.BD_SAMP_MEM_P_ADR) >> CHEZ.BD_SAMP_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class BD_SAMP_SIZE:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(BD_SAMP_SIZE):

        FIELD_VAL = (BD_SAMP_SIZE & CHEZ.BD_SAMP_SIZE_VAL) >> CHEZ.BD_SAMP_SIZE_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class DBG_BD_ADC_SAMP:

    @staticmethod
    def description():
        return ['%8s%7s%6s' % ('UNF_OVF', 'CAL_EN', 'VAL'),'%8s%7s%6s' % ('-------', '------', '-----')]

    @staticmethod
    def decode(DBG_BD_ADC_SAMP):

        FIELD_UNF_OVF = (DBG_BD_ADC_SAMP & CHEZ.DBG_BD_ADC_SAMP_UNF_OVF) >> CHEZ.DBG_BD_ADC_SAMP_UNF_OVF_OFFSET
        FIELD_CAL_EN = (DBG_BD_ADC_SAMP & CHEZ.DBG_BD_ADC_SAMP_CAL_EN) >> CHEZ.DBG_BD_ADC_SAMP_CAL_EN_OFFSET
        FIELD_VAL = (DBG_BD_ADC_SAMP & CHEZ.DBG_BD_ADC_SAMP_VAL) >> CHEZ.DBG_BD_ADC_SAMP_VAL_OFFSET

        return ['%8s%7s%6s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_CAL_EN)[-1:],ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class DBG_BD_IUNCAL:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DBG_BD_IUNCAL):

        FIELD_VAL = (DBG_BD_IUNCAL & CHEZ.DBG_BD_IUNCAL_VAL) >> CHEZ.DBG_BD_IUNCAL_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class DBG_BD_SHARED_BUS:

    @staticmethod
    def description():
        return ['%9s%10s%9s%10s' % ('ABORT_IN', 'ABORT_OUT', 'START_IN', 'START_OUT'),'%9s%10s%9s%10s' % ('--------', '---------', '--------', '---------')]

    @staticmethod
    def decode(DBG_BD_SHARED_BUS):

        FIELD_ABORT_IN = (DBG_BD_SHARED_BUS & CHEZ.DBG_BD_SHARED_BUS_ABORT_IN) >> CHEZ.DBG_BD_SHARED_BUS_ABORT_IN_OFFSET
        FIELD_ABORT_OUT = (DBG_BD_SHARED_BUS & CHEZ.DBG_BD_SHARED_BUS_ABORT_OUT) >> CHEZ.DBG_BD_SHARED_BUS_ABORT_OUT_OFFSET
        FIELD_START_IN = (DBG_BD_SHARED_BUS & CHEZ.DBG_BD_SHARED_BUS_START_IN) >> CHEZ.DBG_BD_SHARED_BUS_START_IN_OFFSET
        FIELD_START_OUT = (DBG_BD_SHARED_BUS & CHEZ.DBG_BD_SHARED_BUS_START_OUT) >> CHEZ.DBG_BD_SHARED_BUS_START_OUT_OFFSET

        return ['%9s%10s%9s%10s' % (ltoa(FIELD_ABORT_IN)[-1:],ltoa(FIELD_ABORT_OUT)[-1:],ltoa(FIELD_START_IN)[-1:],ltoa(FIELD_START_OUT)[-1:])]

################################################################################
#
class DBG_CALSW_STATE:

    @staticmethod
    def description():
        return ['%22s%13s%11s%7s%7s%8s%15s%13s%7s%7s%14s%13s%9s' % ('LOADBOARD_CLK_PWR_ENA', 'TREF_CONNECT', 'CLAMP_6_8V', 'MI_ENA', 'FV_ENA', 'SEG_CAL', 'CAL_100UA_LOAD', 'DAC_DIAG_MON', 'CAL_HS', 'CAL_HF', 'CAL_ATTEN_ENA', 'CAL_ATTEN_HS', 'ATTEN_HF'),'%22s%13s%11s%7s%7s%8s%15s%13s%7s%7s%14s%13s%9s' % ('---------------------', '------------', '----------', '------', '------', '-------', '--------------', '------------', '------', '------', '-------------', '------------', '--------')]

    @staticmethod
    def decode(DBG_CALSW_STATE):

        FIELD_LOADBOARD_CLK_PWR_ENA = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA) >> CHEZ.DBG_CALSW_STATE_LOADBOARD_CLK_PWR_ENA_OFFSET
        FIELD_TREF_CONNECT = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_TREF_CONNECT) >> CHEZ.DBG_CALSW_STATE_TREF_CONNECT_OFFSET
        FIELD_CLAMP_6_8V = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_CLAMP_6_8V) >> CHEZ.DBG_CALSW_STATE_CLAMP_6_8V_OFFSET
        FIELD_MI_ENA = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_MI_ENA) >> CHEZ.DBG_CALSW_STATE_MI_ENA_OFFSET
        FIELD_FV_ENA = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_FV_ENA) >> CHEZ.DBG_CALSW_STATE_FV_ENA_OFFSET
        FIELD_SEG_CAL = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_SEG_CAL) >> CHEZ.DBG_CALSW_STATE_SEG_CAL_OFFSET
        FIELD_CAL_100UA_LOAD = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_CAL_100UA_LOAD) >> CHEZ.DBG_CALSW_STATE_CAL_100UA_LOAD_OFFSET
        FIELD_DAC_DIAG_MON = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_DAC_DIAG_MON) >> CHEZ.DBG_CALSW_STATE_DAC_DIAG_MON_OFFSET
        FIELD_CAL_HS = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_CAL_HS) >> CHEZ.DBG_CALSW_STATE_CAL_HS_OFFSET
        FIELD_CAL_HF = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_CAL_HF) >> CHEZ.DBG_CALSW_STATE_CAL_HF_OFFSET
        FIELD_CAL_ATTEN_ENA = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_CAL_ATTEN_ENA) >> CHEZ.DBG_CALSW_STATE_CAL_ATTEN_ENA_OFFSET
        FIELD_CAL_ATTEN_HS = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_CAL_ATTEN_HS) >> CHEZ.DBG_CALSW_STATE_CAL_ATTEN_HS_OFFSET
        FIELD_ATTEN_HF = (DBG_CALSW_STATE & CHEZ.DBG_CALSW_STATE_ATTEN_HF) >> CHEZ.DBG_CALSW_STATE_ATTEN_HF_OFFSET

        return ['%22s%13s%11s%7s%7s%8s%15s%13s%7s%7s%14s%13s%9s' % (ltoa(FIELD_LOADBOARD_CLK_PWR_ENA)[-1:],ltoa(FIELD_TREF_CONNECT)[-1:],ltoa(FIELD_CLAMP_6_8V)[-1:],ltoa(FIELD_MI_ENA)[-1:],ltoa(FIELD_FV_ENA)[-1:],ltoa(FIELD_SEG_CAL)[-1:],ltoa(FIELD_CAL_100UA_LOAD)[-1:],ltoa(FIELD_DAC_DIAG_MON)[-1:],ltoa(FIELD_CAL_HS)[-1:],ltoa(FIELD_CAL_HF)[-1:],ltoa(FIELD_CAL_ATTEN_ENA)[-1:],ltoa(FIELD_CAL_ATTEN_HS)[-1:],ltoa(FIELD_ATTEN_HF)[-1:])]

################################################################################
#
class DBG_CHSW_STATE:

    @staticmethod
    def description():
        return ['%4s%4s%4s%5s%5s%5s%8s%12s%13s%8s%5s%10s%4s%10s%9s%10s' % ('LDR', 'DIG', 'VI', 'K_AC', 'K_DC', 'WFMS', 'HV_TERM', 'HV_TERM_500', 'HV_TERM_10NF', 'BDMS_LV', 'BDMS', 'TRANSIENT', 'CAL', '180R_DIFF', '60R_DIFF', '100C_DIFF'),'%4s%4s%4s%5s%5s%5s%8s%12s%13s%8s%5s%10s%4s%10s%9s%10s' % ('---', '---', '---', '----', '----', '----', '-------', '-----------', '------------', '-------', '----', '---------', '---', '---------', '--------', '---------')]

    @staticmethod
    def decode(DBG_CHSW_STATE):

        FIELD_LDR = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_LDR) >> CHEZ.DBG_CHSW_STATE_LDR_OFFSET
        FIELD_DIG = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_DIG) >> CHEZ.DBG_CHSW_STATE_DIG_OFFSET
        FIELD_VI = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_VI) >> CHEZ.DBG_CHSW_STATE_VI_OFFSET
        FIELD_K_AC = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_AC) >> CHEZ.DBG_CHSW_STATE_K_AC_OFFSET
        FIELD_K_DC = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_DC) >> CHEZ.DBG_CHSW_STATE_K_DC_OFFSET
        FIELD_WFMS = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_WFMS) >> CHEZ.DBG_CHSW_STATE_WFMS_OFFSET
        FIELD_HV_TERM = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM) >> CHEZ.DBG_CHSW_STATE_HV_TERM_OFFSET
        FIELD_HV_TERM_500 = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_500) >> CHEZ.DBG_CHSW_STATE_HV_TERM_500_OFFSET
        FIELD_HV_TERM_10NF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_10NF) >> CHEZ.DBG_CHSW_STATE_HV_TERM_10NF_OFFSET
        FIELD_BDMS_LV = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS_LV) >> CHEZ.DBG_CHSW_STATE_BDMS_LV_OFFSET
        FIELD_BDMS = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS) >> CHEZ.DBG_CHSW_STATE_BDMS_OFFSET
        FIELD_TRANSIENT = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_TRANSIENT) >> CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET
        FIELD_CAL = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_CAL) >> CHEZ.DBG_CHSW_STATE_CAL_OFFSET
        FIELD_180R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_180R_DIFF) >> CHEZ.DBG_CHSW_STATE_180R_DIFF_OFFSET
        FIELD_60R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_60R_DIFF) >> CHEZ.DBG_CHSW_STATE_60R_DIFF_OFFSET
        FIELD_100C_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_100C_DIFF) >> CHEZ.DBG_CHSW_STATE_100C_DIFF_OFFSET

        return ['%4s%4s%4s%5s%5s%5s%8s%12s%13s%8s%5s%10s%4s%10s%9s%10s' % (ltoa(FIELD_LDR)[-1:],ltoa(FIELD_DIG)[-1:],ltoa(FIELD_VI)[-1:],ltoa(FIELD_K_AC)[-1:],ltoa(FIELD_K_DC)[-1:],ltoa(FIELD_WFMS)[-1:],ltoa(FIELD_HV_TERM)[-1:],ltoa(FIELD_HV_TERM_500)[-1:],ltoa(FIELD_HV_TERM_10NF)[-1:],ltoa(FIELD_BDMS_LV)[-1:],ltoa(FIELD_BDMS)[-1:],ltoa(FIELD_TRANSIENT)[-1:],ltoa(FIELD_CAL)[-1:],ltoa(FIELD_180R_DIFF)[-1:],ltoa(FIELD_60R_DIFF)[-1:],ltoa(FIELD_100C_DIFF)[-1:])]

################################################################################
#
class DBG_DACRDAT:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(DBG_DACRDAT):

        FIELD_VAL = (DBG_DACRDAT & CHEZ.DBG_DACRDAT_VAL) >> CHEZ.DBG_DACRDAT_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class DBG_DACSPI:

    @staticmethod
    def description():
        return ['%5s%4s%6s%4s%4s%4s%4s%5s' % ('BUSY', 'RWN', 'ZEROS', 'A3', 'A2', 'A1', 'A0', 'DATA'),'%5s%4s%6s%4s%4s%4s%4s%5s' % ('----', '---', '-----', '---', '---', '---', '---', '----')]

    @staticmethod
    def decode(DBG_DACSPI):

        FIELD_BUSY = (DBG_DACSPI & CHEZ.DBG_DACSPI_BUSY) >> CHEZ.DBG_DACSPI_BUSY_OFFSET
        FIELD_RWN = (DBG_DACSPI & CHEZ.DBG_DACSPI_RWN) >> CHEZ.DBG_DACSPI_RWN_OFFSET
        FIELD_ZEROS = (DBG_DACSPI & CHEZ.DBG_DACSPI_ZEROS) >> CHEZ.DBG_DACSPI_ZEROS_OFFSET
        FIELD_A3 = (DBG_DACSPI & CHEZ.DBG_DACSPI_A3) >> CHEZ.DBG_DACSPI_A3_OFFSET
        FIELD_A2 = (DBG_DACSPI & CHEZ.DBG_DACSPI_A2) >> CHEZ.DBG_DACSPI_A2_OFFSET
        FIELD_A1 = (DBG_DACSPI & CHEZ.DBG_DACSPI_A1) >> CHEZ.DBG_DACSPI_A1_OFFSET
        FIELD_A0 = (DBG_DACSPI & CHEZ.DBG_DACSPI_A0) >> CHEZ.DBG_DACSPI_A0_OFFSET
        FIELD_DATA = (DBG_DACSPI & CHEZ.DBG_DACSPI_DATA) >> CHEZ.DBG_DACSPI_DATA_OFFSET

        return ['%5s%4s%6s%4s%4s%4s%4s%5s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_RWN)[-1:],ltoa(FIELD_ZEROS)[-1:],ltoa(FIELD_A3)[-1:],ltoa(FIELD_A2)[-1:],ltoa(FIELD_A1)[-1:],ltoa(FIELD_A0)[-1:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class DBG_LDR_CURRENT_DRIVE_LVL:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('CH16', 'CH15', 'CH14', 'CH13', 'CH12', 'CH11', 'CH10', 'CH9', 'CH8', 'CH7', 'CH6', 'CH5', 'CH4', 'CH3', 'CH2', 'CH1'),'%5s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('----', '----', '----', '----', '----', '----', '----', '---', '---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(DBG_LDR_CURRENT_DRIVE_LVL):

        FIELD_CH16 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH16) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH16_OFFSET
        FIELD_CH15 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH15) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH15_OFFSET
        FIELD_CH14 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH14) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH14_OFFSET
        FIELD_CH13 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH13) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH13_OFFSET
        FIELD_CH12 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH12) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH12_OFFSET
        FIELD_CH11 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH11) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH11_OFFSET
        FIELD_CH10 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH10) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH10_OFFSET
        FIELD_CH9 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH9) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH9_OFFSET
        FIELD_CH8 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH8) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH8_OFFSET
        FIELD_CH7 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH7) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH7_OFFSET
        FIELD_CH6 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH6) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH6_OFFSET
        FIELD_CH5 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH5) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH5_OFFSET
        FIELD_CH4 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH4) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH4_OFFSET
        FIELD_CH3 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH3) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH3_OFFSET
        FIELD_CH2 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH2) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH2_OFFSET
        FIELD_CH1 = (DBG_LDR_CURRENT_DRIVE_LVL & CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH1) >> CHEZ.DBG_LDR_CURRENT_DRIVE_LVL_CH1_OFFSET

        return ['%5s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_CH16)[-1:],ltoa(FIELD_CH15)[-1:],ltoa(FIELD_CH14)[-1:],ltoa(FIELD_CH13)[-1:],ltoa(FIELD_CH12)[-1:],ltoa(FIELD_CH11)[-1:],ltoa(FIELD_CH10)[-1:],ltoa(FIELD_CH9)[-1:],ltoa(FIELD_CH8)[-1:],ltoa(FIELD_CH7)[-1:],ltoa(FIELD_CH6)[-1:],ltoa(FIELD_CH5)[-1:],ltoa(FIELD_CH4)[-1:],ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:])]

################################################################################
#
class DBG_LDR_CURRENT_RX_LVL:

    @staticmethod
    def description():
        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s%5s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('CH16_TRI', 'CH15_TRI', 'CH14_TRI', 'CH13_TRI', 'CH12_TRI', 'CH11_TRI', 'CH10_TRI', 'CH9_TRI', 'CH8_TRI', 'CH7_TRI', 'CH6_TRI', 'CH5_TRI', 'CH4_TRI', 'CH3_TRI', 'CH2_TRI', 'CH1_TRI', 'CH16', 'CH15', 'CH14', 'CH13', 'CH12', 'CH11', 'CH10', 'CH9', 'CH8', 'CH7', 'CH6', 'CH5', 'CH4', 'CH3', 'CH2', 'CH1'),'%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s%5s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('--------', '--------', '--------', '--------', '--------', '--------', '--------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '----', '----', '----', '----', '----', '----', '----', '---', '---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(DBG_LDR_CURRENT_RX_LVL):

        FIELD_CH16_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH16_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH16_TRI_OFFSET
        FIELD_CH15_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH15_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH15_TRI_OFFSET
        FIELD_CH14_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH14_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH14_TRI_OFFSET
        FIELD_CH13_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH13_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH13_TRI_OFFSET
        FIELD_CH12_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH12_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH12_TRI_OFFSET
        FIELD_CH11_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH11_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH11_TRI_OFFSET
        FIELD_CH10_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH10_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH10_TRI_OFFSET
        FIELD_CH9_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH9_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH9_TRI_OFFSET
        FIELD_CH8_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH8_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH8_TRI_OFFSET
        FIELD_CH7_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH7_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH7_TRI_OFFSET
        FIELD_CH6_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH6_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH6_TRI_OFFSET
        FIELD_CH5_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH5_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH5_TRI_OFFSET
        FIELD_CH4_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH4_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH4_TRI_OFFSET
        FIELD_CH3_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH3_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH3_TRI_OFFSET
        FIELD_CH2_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH2_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH2_TRI_OFFSET
        FIELD_CH1_TRI = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH1_TRI) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH1_TRI_OFFSET
        FIELD_CH16 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH16) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH16_OFFSET
        FIELD_CH15 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH15) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH15_OFFSET
        FIELD_CH14 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH14) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH14_OFFSET
        FIELD_CH13 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH13) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH13_OFFSET
        FIELD_CH12 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH12) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH12_OFFSET
        FIELD_CH11 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH11) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH11_OFFSET
        FIELD_CH10 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH10) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH10_OFFSET
        FIELD_CH9 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH9) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH9_OFFSET
        FIELD_CH8 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH8) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH8_OFFSET
        FIELD_CH7 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH7) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH7_OFFSET
        FIELD_CH6 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH6) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH6_OFFSET
        FIELD_CH5 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH5) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH5_OFFSET
        FIELD_CH4 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH4) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH4_OFFSET
        FIELD_CH3 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH3) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH3_OFFSET
        FIELD_CH2 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH2) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH2_OFFSET
        FIELD_CH1 = (DBG_LDR_CURRENT_RX_LVL & CHEZ.DBG_LDR_CURRENT_RX_LVL_CH1) >> CHEZ.DBG_LDR_CURRENT_RX_LVL_CH1_OFFSET

        return ['%9s%9s%9s%9s%9s%9s%9s%8s%8s%8s%8s%8s%8s%8s%8s%8s%5s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_CH16_TRI)[-1:],ltoa(FIELD_CH15_TRI)[-1:],ltoa(FIELD_CH14_TRI)[-1:],ltoa(FIELD_CH13_TRI)[-1:],ltoa(FIELD_CH12_TRI)[-1:],ltoa(FIELD_CH11_TRI)[-1:],ltoa(FIELD_CH10_TRI)[-1:],ltoa(FIELD_CH9_TRI)[-1:],ltoa(FIELD_CH8_TRI)[-1:],ltoa(FIELD_CH7_TRI)[-1:],ltoa(FIELD_CH6_TRI)[-1:],ltoa(FIELD_CH5_TRI)[-1:],ltoa(FIELD_CH4_TRI)[-1:],ltoa(FIELD_CH3_TRI)[-1:],ltoa(FIELD_CH2_TRI)[-1:],ltoa(FIELD_CH1_TRI)[-1:],ltoa(FIELD_CH16)[-1:],ltoa(FIELD_CH15)[-1:],ltoa(FIELD_CH14)[-1:],ltoa(FIELD_CH13)[-1:],ltoa(FIELD_CH12)[-1:],ltoa(FIELD_CH11)[-1:],ltoa(FIELD_CH10)[-1:],ltoa(FIELD_CH9)[-1:],ltoa(FIELD_CH8)[-1:],ltoa(FIELD_CH7)[-1:],ltoa(FIELD_CH6)[-1:],ltoa(FIELD_CH5)[-1:],ltoa(FIELD_CH4)[-1:],ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:])]

################################################################################
#
class DBG_LDR_DAC_HI_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(DBG_LDR_DAC_HI_COR):

        FIELD_UNF_OVF = (DBG_LDR_DAC_HI_COR & CHEZ.DBG_LDR_DAC_HI_COR_UNF_OVF) >> CHEZ.DBG_LDR_DAC_HI_COR_UNF_OVF_OFFSET
        FIELD_VAL = (DBG_LDR_DAC_HI_COR & CHEZ.DBG_LDR_DAC_HI_COR_VAL) >> CHEZ.DBG_LDR_DAC_HI_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_LDR_DAC_HI_MIRROR:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_LDR_DAC_HI_MIRROR):

        FIELD_VAL = (DBG_LDR_DAC_HI_MIRROR & CHEZ.DBG_LDR_DAC_HI_MIRROR_VAL) >> CHEZ.DBG_LDR_DAC_HI_MIRROR_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_LDR_DAC_LO_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(DBG_LDR_DAC_LO_COR):

        FIELD_UNF_OVF = (DBG_LDR_DAC_LO_COR & CHEZ.DBG_LDR_DAC_LO_COR_UNF_OVF) >> CHEZ.DBG_LDR_DAC_LO_COR_UNF_OVF_OFFSET
        FIELD_VAL = (DBG_LDR_DAC_LO_COR & CHEZ.DBG_LDR_DAC_LO_COR_VAL) >> CHEZ.DBG_LDR_DAC_LO_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_LDR_DAC_LO_MIRROR:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_LDR_DAC_LO_MIRROR):

        FIELD_VAL = (DBG_LDR_DAC_LO_MIRROR & CHEZ.DBG_LDR_DAC_LO_MIRROR_VAL) >> CHEZ.DBG_LDR_DAC_LO_MIRROR_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_LDR_DAC_RD:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_LDR_DAC_RD):

        FIELD_VAL = (DBG_LDR_DAC_RD & CHEZ.DBG_LDR_DAC_RD_VAL) >> CHEZ.DBG_LDR_DAC_RD_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_LDR_DAC_WR:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_LDR_DAC_WR):

        FIELD_VAL = (DBG_LDR_DAC_WR & CHEZ.DBG_LDR_DAC_WR_VAL) >> CHEZ.DBG_LDR_DAC_WR_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_LDR_RX_HI_THRESHOLD:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_LDR_RX_HI_THRESHOLD):

        FIELD_VAL = (DBG_LDR_RX_HI_THRESHOLD & CHEZ.DBG_LDR_RX_HI_THRESHOLD_VAL) >> CHEZ.DBG_LDR_RX_HI_THRESHOLD_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_LDR_RX_LO_THRESHOLD:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_LDR_RX_LO_THRESHOLD):

        FIELD_VAL = (DBG_LDR_RX_LO_THRESHOLD & CHEZ.DBG_LDR_RX_LO_THRESHOLD_VAL) >> CHEZ.DBG_LDR_RX_LO_THRESHOLD_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_LDR_SET_DRIVE_LVL:

    @staticmethod
    def description():
        return ['%12s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('OVERRIDE_EN', 'CH16', 'CH15', 'CH14', 'CH13', 'CH12', 'CH11', 'CH9', 'CH8', 'CH7', 'CH6', 'CH5', 'CH4', 'CH3', 'CH2', 'CH1'),'%12s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('-----------', '----', '----', '----', '----', '----', '----', '---', '---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(DBG_LDR_SET_DRIVE_LVL):

        FIELD_OVERRIDE_EN = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_OVERRIDE_EN) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_OVERRIDE_EN_OFFSET
        FIELD_CH16 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH16) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH16_OFFSET
        FIELD_CH15 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH15) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH15_OFFSET
        FIELD_CH14 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH14) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH14_OFFSET
        FIELD_CH13 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH13) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH13_OFFSET
        FIELD_CH12 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH12) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH12_OFFSET
        FIELD_CH11 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH11) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH11_OFFSET
        FIELD_CH9 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH9) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH9_OFFSET
        FIELD_CH8 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH8) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH8_OFFSET
        FIELD_CH7 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH7) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH7_OFFSET
        FIELD_CH6 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH6) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH6_OFFSET
        FIELD_CH5 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH5) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH5_OFFSET
        FIELD_CH4 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH4) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH4_OFFSET
        FIELD_CH3 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH3) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH3_OFFSET
        FIELD_CH2 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH2) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH2_OFFSET
        FIELD_CH1 = (DBG_LDR_SET_DRIVE_LVL & CHEZ.DBG_LDR_SET_DRIVE_LVL_CH1) >> CHEZ.DBG_LDR_SET_DRIVE_LVL_CH1_OFFSET

        return ['%12s%5s%5s%5s%5s%5s%5s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_OVERRIDE_EN)[-1:],ltoa(FIELD_CH16)[-1:],ltoa(FIELD_CH15)[-1:],ltoa(FIELD_CH14)[-1:],ltoa(FIELD_CH13)[-1:],ltoa(FIELD_CH12)[-1:],ltoa(FIELD_CH11)[-1:],ltoa(FIELD_CH9)[-1:],ltoa(FIELD_CH8)[-1:],ltoa(FIELD_CH7)[-1:],ltoa(FIELD_CH6)[-1:],ltoa(FIELD_CH5)[-1:],ltoa(FIELD_CH4)[-1:],ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:])]

################################################################################
#
class DBG_TD_DAC_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(DBG_TD_DAC_COR):

        FIELD_UNF_OVF = (DBG_TD_DAC_COR & CHEZ.DBG_TD_DAC_COR_UNF_OVF) >> CHEZ.DBG_TD_DAC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (DBG_TD_DAC_COR & CHEZ.DBG_TD_DAC_COR_VAL) >> CHEZ.DBG_TD_DAC_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_TD_DAC_MIRROR:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_TD_DAC_MIRROR):

        FIELD_VAL = (DBG_TD_DAC_MIRROR & CHEZ.DBG_TD_DAC_MIRROR_VAL) >> CHEZ.DBG_TD_DAC_MIRROR_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_TD_DAC_RD:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_TD_DAC_RD):

        FIELD_VAL = (DBG_TD_DAC_RD & CHEZ.DBG_TD_DAC_RD_VAL) >> CHEZ.DBG_TD_DAC_RD_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_TD_DAC_WR:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_TD_DAC_WR):

        FIELD_VAL = (DBG_TD_DAC_WR & CHEZ.DBG_TD_DAC_WR_VAL) >> CHEZ.DBG_TD_DAC_WR_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_WF_ADC_CLK_PHASE:

    @staticmethod
    def description():
        return ['%19s%4s' % ('CLK_PHASE_RST_BUSY', 'VAL'),'%19s%4s' % ('------------------', '---')]

    @staticmethod
    def decode(DBG_WF_ADC_CLK_PHASE):

        FIELD_CLK_PHASE_RST_BUSY = (DBG_WF_ADC_CLK_PHASE & CHEZ.DBG_WF_ADC_CLK_PHASE_CLK_PHASE_RST_BUSY) >> CHEZ.DBG_WF_ADC_CLK_PHASE_CLK_PHASE_RST_BUSY_OFFSET
        FIELD_VAL = (DBG_WF_ADC_CLK_PHASE & CHEZ.DBG_WF_ADC_CLK_PHASE_VAL) >> CHEZ.DBG_WF_ADC_CLK_PHASE_VAL_OFFSET

        return ['%19s%4s' % (ltoa(FIELD_CLK_PHASE_RST_BUSY)[-1:],ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class DBG_WF_SAMP_CAL:

    @staticmethod
    def description():
        return ['%8s%7s%5s' % ('UNF_OVF', 'FREEZE', 'VAL'),'%8s%7s%5s' % ('-------', '------', '----')]

    @staticmethod
    def decode(DBG_WF_SAMP_CAL):

        FIELD_UNF_OVF = (DBG_WF_SAMP_CAL & CHEZ.DBG_WF_SAMP_CAL_UNF_OVF) >> CHEZ.DBG_WF_SAMP_CAL_UNF_OVF_OFFSET
        FIELD_FREEZE = (DBG_WF_SAMP_CAL & CHEZ.DBG_WF_SAMP_CAL_FREEZE) >> CHEZ.DBG_WF_SAMP_CAL_FREEZE_OFFSET
        FIELD_VAL = (DBG_WF_SAMP_CAL & CHEZ.DBG_WF_SAMP_CAL_VAL) >> CHEZ.DBG_WF_SAMP_CAL_VAL_OFFSET

        return ['%8s%7s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_FREEZE)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_WF_SAMP_UNCAL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_WF_SAMP_UNCAL):

        FIELD_VAL = (DBG_WF_SAMP_UNCAL & CHEZ.DBG_WF_SAMP_UNCAL_VAL) >> CHEZ.DBG_WF_SAMP_UNCAL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_WF_TREF_BANK_A:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_WF_TREF_BANK_A):

        FIELD_VAL = (DBG_WF_TREF_BANK_A & CHEZ.DBG_WF_TREF_BANK_A_VAL) >> CHEZ.DBG_WF_TREF_BANK_A_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DBG_WF_TREF_BANK_B:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_WF_TREF_BANK_B):

        FIELD_VAL = (DBG_WF_TREF_BANK_B & CHEZ.DBG_WF_TREF_BANK_B_VAL) >> CHEZ.DBG_WF_TREF_BANK_B_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DMA_CPUL:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DMA_CPUL):

        FIELD_ADR = (DMA_CPUL & CHEZ.DMA_CPUL_ADR) >> CHEZ.DMA_CPUL_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DMA_CPUU:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DMA_CPUU):

        FIELD_ADR = (DMA_CPUU & CHEZ.DMA_CPUU_ADR) >> CHEZ.DMA_CPUU_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DMA_CSR:

    @staticmethod
    def description():
        return ['%5s%8s%8s%8s%8s%8s%4s%4s%4s' % ('DT_P', 'MRX_ERR', 'RDR_ERR', 'SPF_ERR', 'CPL_ERR', 'SEQ_ERR', 'BSY', 'EN', 'SZ'),'%5s%8s%8s%8s%8s%8s%4s%4s%4s' % ('----', '-------', '-------', '-------', '-------', '-------', '---', '---', '---')]

    @staticmethod
    def decode(DMA_CSR):

        FIELD_DT_P = (DMA_CSR & CHEZ.DMA_CSR_DT_P) >> CHEZ.DMA_CSR_DT_P_OFFSET
        FIELD_MRX_ERR = (DMA_CSR & CHEZ.DMA_CSR_MRX_ERR) >> CHEZ.DMA_CSR_MRX_ERR_OFFSET
        FIELD_RDR_ERR = (DMA_CSR & CHEZ.DMA_CSR_RDR_ERR) >> CHEZ.DMA_CSR_RDR_ERR_OFFSET
        FIELD_SPF_ERR = (DMA_CSR & CHEZ.DMA_CSR_SPF_ERR) >> CHEZ.DMA_CSR_SPF_ERR_OFFSET
        FIELD_CPL_ERR = (DMA_CSR & CHEZ.DMA_CSR_CPL_ERR) >> CHEZ.DMA_CSR_CPL_ERR_OFFSET
        FIELD_SEQ_ERR = (DMA_CSR & CHEZ.DMA_CSR_SEQ_ERR) >> CHEZ.DMA_CSR_SEQ_ERR_OFFSET
        FIELD_BSY = (DMA_CSR & CHEZ.DMA_CSR_BSY) >> CHEZ.DMA_CSR_BSY_OFFSET
        FIELD_EN = (DMA_CSR & CHEZ.DMA_CSR_EN) >> CHEZ.DMA_CSR_EN_OFFSET
        FIELD_SZ = (DMA_CSR & CHEZ.DMA_CSR_SZ) >> CHEZ.DMA_CSR_SZ_OFFSET

        return ['%5s%8s%8s%8s%8s%8s%4s%4s%4s' % (ltoa(FIELD_DT_P)[-3:],ltoa(FIELD_MRX_ERR)[-1:],ltoa(FIELD_RDR_ERR)[-1:],ltoa(FIELD_SPF_ERR)[-1:],ltoa(FIELD_CPL_ERR)[-1:],ltoa(FIELD_SEQ_ERR)[-1:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_SZ)[-3:])]

################################################################################
#
class DSQ_BASE:

    @staticmethod
    def description():
        return ['%4s%7s' % ('BNK', 'OFST'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(DSQ_BASE):

        FIELD_BNK = (DSQ_BASE & CHEZ.DSQ_BASE_BNK) >> CHEZ.DSQ_BASE_BNK_OFFSET
        FIELD_OFST = (DSQ_BASE & CHEZ.DSQ_BASE_OFST) >> CHEZ.DSQ_BASE_OFST_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_BNK)[-1:],ltoa(FIELD_OFST)[-6:])]

################################################################################
#
class DSQ_CTL:

    @staticmethod
    def description():
        return ['%6s%6s%4s%7s' % ('FL_MF', 'DMAEN', 'EN', 'OFST'),'%6s%6s%4s%7s' % ('-----', '-----', '---', '------')]

    @staticmethod
    def decode(DSQ_CTL):

        FIELD_FL_MF = (DSQ_CTL & CHEZ.DSQ_CTL_FL_MF) >> CHEZ.DSQ_CTL_FL_MF_OFFSET
        FIELD_DMAEN = (DSQ_CTL & CHEZ.DSQ_CTL_DMAEN) >> CHEZ.DSQ_CTL_DMAEN_OFFSET
        FIELD_EN = (DSQ_CTL & CHEZ.DSQ_CTL_EN) >> CHEZ.DSQ_CTL_EN_OFFSET
        FIELD_OFST = (DSQ_CTL & CHEZ.DSQ_CTL_OFST) >> CHEZ.DSQ_CTL_OFST_OFFSET

        return ['%6s%6s%4s%7s' % (ltoa(FIELD_FL_MF)[-1:],ltoa(FIELD_DMAEN)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_OFST)[-6:])]

################################################################################
#
class DSQ_MCTR:

    @staticmethod
    def description():
        return ['%7s' % ('CNT',),'%7s' % ('------',)]

    @staticmethod
    def decode(DSQ_MCTR):

        FIELD_CNT = (DSQ_MCTR & CHEZ.DSQ_MCTR_CNT) >> CHEZ.DSQ_MCTR_CNT_OFFSET

        return ['%7s' % (ltoa(FIELD_CNT)[-6:])]

################################################################################
#
class DSQ_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSQ_MEM):

        FIELD_DAT = (DSQ_MEM & CHEZ.DSQ_MEM_DAT) >> CHEZ.DSQ_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSQ_MEM_P:

    @staticmethod
    def description():
        return ['%4s%7s' % ('BNK', 'ADR'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(DSQ_MEM_P):

        FIELD_BNK = (DSQ_MEM_P & CHEZ.DSQ_MEM_P_BNK) >> CHEZ.DSQ_MEM_P_BNK_OFFSET
        FIELD_ADR = (DSQ_MEM_P & CHEZ.DSQ_MEM_P_ADR) >> CHEZ.DSQ_MEM_P_ADR_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_BNK)[-1:],ltoa(FIELD_ADR)[-6:])]

################################################################################
#
class DSQ_MFIFO:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSQ_MFIFO):

        FIELD_DAT = (DSQ_MFIFO & CHEZ.DSQ_MFIFO_DAT) >> CHEZ.DSQ_MFIFO_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSQ_MFIFO_P:

    @staticmethod
    def description():
        return ['%5s%4s' % ('WCNT', 'ADR'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(DSQ_MFIFO_P):

        FIELD_WCNT = (DSQ_MFIFO_P & CHEZ.DSQ_MFIFO_P_WCNT) >> CHEZ.DSQ_MFIFO_P_WCNT_OFFSET
        FIELD_ADR = (DSQ_MFIFO_P & CHEZ.DSQ_MFIFO_P_ADR) >> CHEZ.DSQ_MFIFO_P_ADR_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_WCNT)[-3:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class DSQ_STAT:

    @staticmethod
    def description():
        return ['%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % ('MF_UF', 'P0RD_ER', 'P0WR_ER', 'LEF3', 'LEF2', 'LEF1', 'LEF0', 'EF3', 'EF2', 'EF1', 'EF0', 'TOST', 'CRST', 'T2ST', 'T1ST', 'HCND', 'SQ_ERR', 'MF_OF', 'MFC_OF', 'BSY'),'%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % ('-----', '-------', '-------', '----', '----', '----', '----', '---', '---', '---', '---', '----', '----', '----', '----', '----', '------', '-----', '------', '---')]

    @staticmethod
    def decode(DSQ_STAT):

        FIELD_MF_UF = (DSQ_STAT & CHEZ.DSQ_STAT_MF_UF) >> CHEZ.DSQ_STAT_MF_UF_OFFSET
        FIELD_P0RD_ER = (DSQ_STAT & CHEZ.DSQ_STAT_P0RD_ER) >> CHEZ.DSQ_STAT_P0RD_ER_OFFSET
        FIELD_P0WR_ER = (DSQ_STAT & CHEZ.DSQ_STAT_P0WR_ER) >> CHEZ.DSQ_STAT_P0WR_ER_OFFSET
        FIELD_LEF3 = (DSQ_STAT & CHEZ.DSQ_STAT_LEF3) >> CHEZ.DSQ_STAT_LEF3_OFFSET
        FIELD_LEF2 = (DSQ_STAT & CHEZ.DSQ_STAT_LEF2) >> CHEZ.DSQ_STAT_LEF2_OFFSET
        FIELD_LEF1 = (DSQ_STAT & CHEZ.DSQ_STAT_LEF1) >> CHEZ.DSQ_STAT_LEF1_OFFSET
        FIELD_LEF0 = (DSQ_STAT & CHEZ.DSQ_STAT_LEF0) >> CHEZ.DSQ_STAT_LEF0_OFFSET
        FIELD_EF3 = (DSQ_STAT & CHEZ.DSQ_STAT_EF3) >> CHEZ.DSQ_STAT_EF3_OFFSET
        FIELD_EF2 = (DSQ_STAT & CHEZ.DSQ_STAT_EF2) >> CHEZ.DSQ_STAT_EF2_OFFSET
        FIELD_EF1 = (DSQ_STAT & CHEZ.DSQ_STAT_EF1) >> CHEZ.DSQ_STAT_EF1_OFFSET
        FIELD_EF0 = (DSQ_STAT & CHEZ.DSQ_STAT_EF0) >> CHEZ.DSQ_STAT_EF0_OFFSET
        FIELD_TOST = (DSQ_STAT & CHEZ.DSQ_STAT_TOST) >> CHEZ.DSQ_STAT_TOST_OFFSET
        FIELD_CRST = (DSQ_STAT & CHEZ.DSQ_STAT_CRST) >> CHEZ.DSQ_STAT_CRST_OFFSET
        FIELD_T2ST = (DSQ_STAT & CHEZ.DSQ_STAT_T2ST) >> CHEZ.DSQ_STAT_T2ST_OFFSET
        FIELD_T1ST = (DSQ_STAT & CHEZ.DSQ_STAT_T1ST) >> CHEZ.DSQ_STAT_T1ST_OFFSET
        FIELD_HCND = (DSQ_STAT & CHEZ.DSQ_STAT_HCND) >> CHEZ.DSQ_STAT_HCND_OFFSET
        FIELD_SQ_ERR = (DSQ_STAT & CHEZ.DSQ_STAT_SQ_ERR) >> CHEZ.DSQ_STAT_SQ_ERR_OFFSET
        FIELD_MF_OF = (DSQ_STAT & CHEZ.DSQ_STAT_MF_OF) >> CHEZ.DSQ_STAT_MF_OF_OFFSET
        FIELD_MFC_OF = (DSQ_STAT & CHEZ.DSQ_STAT_MFC_OF) >> CHEZ.DSQ_STAT_MFC_OF_OFFSET
        FIELD_BSY = (DSQ_STAT & CHEZ.DSQ_STAT_BSY) >> CHEZ.DSQ_STAT_BSY_OFFSET

        return ['%6s%8s%8s%5s%5s%5s%5s%4s%4s%4s%4s%5s%5s%5s%5s%5s%7s%6s%7s%4s' % (ltoa(FIELD_MF_UF)[-1:],ltoa(FIELD_P0RD_ER)[-1:],ltoa(FIELD_P0WR_ER)[-1:],ltoa(FIELD_LEF3)[-1:],ltoa(FIELD_LEF2)[-1:],ltoa(FIELD_LEF1)[-1:],ltoa(FIELD_LEF0)[-1:],ltoa(FIELD_EF3)[-1:],ltoa(FIELD_EF2)[-1:],ltoa(FIELD_EF1)[-1:],ltoa(FIELD_EF0)[-1:],ltoa(FIELD_TOST)[-1:],ltoa(FIELD_CRST)[-1:],ltoa(FIELD_T2ST)[-1:],ltoa(FIELD_T1ST)[-1:],ltoa(FIELD_HCND)[-1:],ltoa(FIELD_SQ_ERR)[-1:],ltoa(FIELD_MF_OF)[-1:],ltoa(FIELD_MFC_OF)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class EVDSQ:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('PTR', 'OPC', 'EV'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(EVDSQ):

        FIELD_PTR = (EVDSQ & CHEZ.EVDSQ_PTR) >> CHEZ.EVDSQ_PTR_OFFSET
        FIELD_OPC = (EVDSQ & CHEZ.EVDSQ_OPC) >> CHEZ.EVDSQ_OPC_OFFSET
        FIELD_EV = (EVDSQ & CHEZ.EVDSQ_EV) >> CHEZ.EVDSQ_EV_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_PTR)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVGEN:

    @staticmethod
    def description():
        return ['%4s%5s%4s%4s' % ('FRM', 'DONE', 'LEV', 'EV'),'%4s%5s%4s%4s' % ('---', '----', '---', '---')]

    @staticmethod
    def decode(EVGEN):

        FIELD_FRM = (EVGEN & CHEZ.EVGEN_FRM) >> CHEZ.EVGEN_FRM_OFFSET
        FIELD_DONE = (EVGEN & CHEZ.EVGEN_DONE) >> CHEZ.EVGEN_DONE_OFFSET
        FIELD_LEV = (EVGEN & CHEZ.EVGEN_LEV) >> CHEZ.EVGEN_LEV_OFFSET
        FIELD_EV = (EVGEN & CHEZ.EVGEN_EV) >> CHEZ.EVGEN_EV_OFFSET

        return ['%4s%5s%4s%4s' % (ltoa(FIELD_FRM)[-1:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_LEV)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVMAP:

    @staticmethod
    def description():
        return ['%4s%4s%5s%6s%4s' % ('OUT', 'PTR', 'OPID', 'SHRID', 'EV'),'%4s%4s%5s%6s%4s' % ('---', '---', '----', '-----', '---')]

    @staticmethod
    def decode(EVMAP):

        FIELD_OUT = (EVMAP & CHEZ.EVMAP_OUT) >> CHEZ.EVMAP_OUT_OFFSET
        FIELD_PTR = (EVMAP & CHEZ.EVMAP_PTR) >> CHEZ.EVMAP_PTR_OFFSET
        FIELD_OPID = (EVMAP & CHEZ.EVMAP_OPID) >> CHEZ.EVMAP_OPID_OFFSET
        FIELD_SHRID = (EVMAP & CHEZ.EVMAP_SHRID) >> CHEZ.EVMAP_SHRID_OFFSET
        FIELD_EV = (EVMAP & CHEZ.EVMAP_EV) >> CHEZ.EVMAP_EV_OFFSET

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
class GPIO:

    @staticmethod
    def description():
        return ['%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % ('GPIO8_RDAT', 'GPIO8_RX', 'GPIO8_WDAT', 'GPIO7_RDAT', 'GPIO7_RX', 'GPIO7_WDAT', 'GPIO6_RDAT', 'GPIO6_RX', 'GPIO6_WDAT', 'GPIO5_RDAT', 'GPIO5_RX', 'GPIO5_WDAT', 'GPIO4_RDAT', 'GPIO4_RX', 'GPIO4_WDAT', 'GPIO3_RDAT', 'GPIO3_RX', 'GPIO3_WDAT', 'GPIO2_RDAT', 'GPIO2_RX', 'GPIO2_WDAT', 'GPIO1_RDAT', 'GPIO1_RX', 'GPIO1_WDAT'),'%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % ('----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------', '----------', '--------', '----------')]

    @staticmethod
    def decode(GPIO):

        FIELD_GPIO8_RDAT = (GPIO & CHEZ.GPIO_GPIO8_RDAT) >> CHEZ.GPIO_GPIO8_RDAT_OFFSET
        FIELD_GPIO8_RX = (GPIO & CHEZ.GPIO_GPIO8_RX) >> CHEZ.GPIO_GPIO8_RX_OFFSET
        FIELD_GPIO8_WDAT = (GPIO & CHEZ.GPIO_GPIO8_WDAT) >> CHEZ.GPIO_GPIO8_WDAT_OFFSET
        FIELD_GPIO7_RDAT = (GPIO & CHEZ.GPIO_GPIO7_RDAT) >> CHEZ.GPIO_GPIO7_RDAT_OFFSET
        FIELD_GPIO7_RX = (GPIO & CHEZ.GPIO_GPIO7_RX) >> CHEZ.GPIO_GPIO7_RX_OFFSET
        FIELD_GPIO7_WDAT = (GPIO & CHEZ.GPIO_GPIO7_WDAT) >> CHEZ.GPIO_GPIO7_WDAT_OFFSET
        FIELD_GPIO6_RDAT = (GPIO & CHEZ.GPIO_GPIO6_RDAT) >> CHEZ.GPIO_GPIO6_RDAT_OFFSET
        FIELD_GPIO6_RX = (GPIO & CHEZ.GPIO_GPIO6_RX) >> CHEZ.GPIO_GPIO6_RX_OFFSET
        FIELD_GPIO6_WDAT = (GPIO & CHEZ.GPIO_GPIO6_WDAT) >> CHEZ.GPIO_GPIO6_WDAT_OFFSET
        FIELD_GPIO5_RDAT = (GPIO & CHEZ.GPIO_GPIO5_RDAT) >> CHEZ.GPIO_GPIO5_RDAT_OFFSET
        FIELD_GPIO5_RX = (GPIO & CHEZ.GPIO_GPIO5_RX) >> CHEZ.GPIO_GPIO5_RX_OFFSET
        FIELD_GPIO5_WDAT = (GPIO & CHEZ.GPIO_GPIO5_WDAT) >> CHEZ.GPIO_GPIO5_WDAT_OFFSET
        FIELD_GPIO4_RDAT = (GPIO & CHEZ.GPIO_GPIO4_RDAT) >> CHEZ.GPIO_GPIO4_RDAT_OFFSET
        FIELD_GPIO4_RX = (GPIO & CHEZ.GPIO_GPIO4_RX) >> CHEZ.GPIO_GPIO4_RX_OFFSET
        FIELD_GPIO4_WDAT = (GPIO & CHEZ.GPIO_GPIO4_WDAT) >> CHEZ.GPIO_GPIO4_WDAT_OFFSET
        FIELD_GPIO3_RDAT = (GPIO & CHEZ.GPIO_GPIO3_RDAT) >> CHEZ.GPIO_GPIO3_RDAT_OFFSET
        FIELD_GPIO3_RX = (GPIO & CHEZ.GPIO_GPIO3_RX) >> CHEZ.GPIO_GPIO3_RX_OFFSET
        FIELD_GPIO3_WDAT = (GPIO & CHEZ.GPIO_GPIO3_WDAT) >> CHEZ.GPIO_GPIO3_WDAT_OFFSET
        FIELD_GPIO2_RDAT = (GPIO & CHEZ.GPIO_GPIO2_RDAT) >> CHEZ.GPIO_GPIO2_RDAT_OFFSET
        FIELD_GPIO2_RX = (GPIO & CHEZ.GPIO_GPIO2_RX) >> CHEZ.GPIO_GPIO2_RX_OFFSET
        FIELD_GPIO2_WDAT = (GPIO & CHEZ.GPIO_GPIO2_WDAT) >> CHEZ.GPIO_GPIO2_WDAT_OFFSET
        FIELD_GPIO1_RDAT = (GPIO & CHEZ.GPIO_GPIO1_RDAT) >> CHEZ.GPIO_GPIO1_RDAT_OFFSET
        FIELD_GPIO1_RX = (GPIO & CHEZ.GPIO_GPIO1_RX) >> CHEZ.GPIO_GPIO1_RX_OFFSET
        FIELD_GPIO1_WDAT = (GPIO & CHEZ.GPIO_GPIO1_WDAT) >> CHEZ.GPIO_GPIO1_WDAT_OFFSET

        return ['%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % (ltoa(FIELD_GPIO8_RDAT)[-1:],ltoa(FIELD_GPIO8_RX)[-1:],ltoa(FIELD_GPIO8_WDAT)[-1:],ltoa(FIELD_GPIO7_RDAT)[-1:],ltoa(FIELD_GPIO7_RX)[-1:],ltoa(FIELD_GPIO7_WDAT)[-1:],ltoa(FIELD_GPIO6_RDAT)[-1:],ltoa(FIELD_GPIO6_RX)[-1:],ltoa(FIELD_GPIO6_WDAT)[-1:],ltoa(FIELD_GPIO5_RDAT)[-1:],ltoa(FIELD_GPIO5_RX)[-1:],ltoa(FIELD_GPIO5_WDAT)[-1:],ltoa(FIELD_GPIO4_RDAT)[-1:],ltoa(FIELD_GPIO4_RX)[-1:],ltoa(FIELD_GPIO4_WDAT)[-1:],ltoa(FIELD_GPIO3_RDAT)[-1:],ltoa(FIELD_GPIO3_RX)[-1:],ltoa(FIELD_GPIO3_WDAT)[-1:],ltoa(FIELD_GPIO2_RDAT)[-1:],ltoa(FIELD_GPIO2_RX)[-1:],ltoa(FIELD_GPIO2_WDAT)[-1:],ltoa(FIELD_GPIO1_RDAT)[-1:],ltoa(FIELD_GPIO1_RX)[-1:],ltoa(FIELD_GPIO1_WDAT)[-1:])]

################################################################################
#
class I2C_CSR:

    @staticmethod
    def description():
        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('BUSY', 'ACT_IDLE', 'SM', 'RD_PTR', 'COL_ERR', 'NAK_ERR', 'NSI_ERR', 'RD_ERR', 'WR_ERR', 'SDA_DLY', 'RST', 'PORT', 'SPEED'),'%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('----', '--------', '---', '------', '-------', '-------', '-------', '------', '------', '-------', '---', '----', '-----')]

    @staticmethod
    def decode(I2C_CSR):

        FIELD_BUSY = (I2C_CSR & CHEZ.I2C_CSR_BUSY) >> CHEZ.I2C_CSR_BUSY_OFFSET
        FIELD_ACT_IDLE = (I2C_CSR & CHEZ.I2C_CSR_ACT_IDLE) >> CHEZ.I2C_CSR_ACT_IDLE_OFFSET
        FIELD_SM = (I2C_CSR & CHEZ.I2C_CSR_SM) >> CHEZ.I2C_CSR_SM_OFFSET
        FIELD_RD_PTR = (I2C_CSR & CHEZ.I2C_CSR_RD_PTR) >> CHEZ.I2C_CSR_RD_PTR_OFFSET
        FIELD_COL_ERR = (I2C_CSR & CHEZ.I2C_CSR_COL_ERR) >> CHEZ.I2C_CSR_COL_ERR_OFFSET
        FIELD_NAK_ERR = (I2C_CSR & CHEZ.I2C_CSR_NAK_ERR) >> CHEZ.I2C_CSR_NAK_ERR_OFFSET
        FIELD_NSI_ERR = (I2C_CSR & CHEZ.I2C_CSR_NSI_ERR) >> CHEZ.I2C_CSR_NSI_ERR_OFFSET
        FIELD_RD_ERR = (I2C_CSR & CHEZ.I2C_CSR_RD_ERR) >> CHEZ.I2C_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (I2C_CSR & CHEZ.I2C_CSR_WR_ERR) >> CHEZ.I2C_CSR_WR_ERR_OFFSET
        FIELD_SDA_DLY = (I2C_CSR & CHEZ.I2C_CSR_SDA_DLY) >> CHEZ.I2C_CSR_SDA_DLY_OFFSET
        FIELD_RST = (I2C_CSR & CHEZ.I2C_CSR_RST) >> CHEZ.I2C_CSR_RST_OFFSET
        FIELD_PORT = (I2C_CSR & CHEZ.I2C_CSR_PORT) >> CHEZ.I2C_CSR_PORT_OFFSET
        FIELD_SPEED = (I2C_CSR & CHEZ.I2C_CSR_SPEED) >> CHEZ.I2C_CSR_SPEED_OFFSET

        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_ACT_IDLE)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_COL_ERR)[-1:],ltoa(FIELD_NAK_ERR)[-1:],ltoa(FIELD_NSI_ERR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SDA_DLY)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class I2C_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(I2C_RD):

        FIELD_DAT = (I2C_RD & CHEZ.I2C_RD_DAT) >> CHEZ.I2C_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class I2C_WR:

    @staticmethod
    def description():
        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % ('RD_RST', 'START', 'STOP', 'MODE', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%6s%5s%5s%9s%6s%6s%6s' % ('------', '-----', '----', '----', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(I2C_WR):

        FIELD_RD_RST = (I2C_WR & CHEZ.I2C_WR_RD_RST) >> CHEZ.I2C_WR_RD_RST_OFFSET
        FIELD_START = (I2C_WR & CHEZ.I2C_WR_START) >> CHEZ.I2C_WR_START_OFFSET
        FIELD_STOP = (I2C_WR & CHEZ.I2C_WR_STOP) >> CHEZ.I2C_WR_STOP_OFFSET
        FIELD_MODE = (I2C_WR & CHEZ.I2C_WR_MODE) >> CHEZ.I2C_WR_MODE_OFFSET
        FIELD_SHFT_CNT = (I2C_WR & CHEZ.I2C_WR_SHFT_CNT) >> CHEZ.I2C_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (I2C_WR & CHEZ.I2C_WR_BYTE2) >> CHEZ.I2C_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (I2C_WR & CHEZ.I2C_WR_BYTE1) >> CHEZ.I2C_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (I2C_WR & CHEZ.I2C_WR_BYTE0) >> CHEZ.I2C_WR_BYTE0_OFFSET

        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class ILA_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%5s%5s%5s%4s' % ('MXB', 'MXP', 'LEN', 'DONE', 'TRGD', 'ARM'),'%4s%4s%5s%5s%5s%4s' % ('---', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(ILA_CSR):

        FIELD_MXB = (ILA_CSR & CHEZ.ILA_CSR_MXB) >> CHEZ.ILA_CSR_MXB_OFFSET
        FIELD_MXP = (ILA_CSR & CHEZ.ILA_CSR_MXP) >> CHEZ.ILA_CSR_MXP_OFFSET
        FIELD_LEN = (ILA_CSR & CHEZ.ILA_CSR_LEN) >> CHEZ.ILA_CSR_LEN_OFFSET
        FIELD_DONE = (ILA_CSR & CHEZ.ILA_CSR_DONE) >> CHEZ.ILA_CSR_DONE_OFFSET
        FIELD_TRGD = (ILA_CSR & CHEZ.ILA_CSR_TRGD) >> CHEZ.ILA_CSR_TRGD_OFFSET
        FIELD_ARM = (ILA_CSR & CHEZ.ILA_CSR_ARM) >> CHEZ.ILA_CSR_ARM_OFFSET

        return ['%4s%4s%5s%5s%5s%4s' % (ltoa(FIELD_MXB)[-2:],ltoa(FIELD_MXP)[-1:],ltoa(FIELD_LEN)[-4:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_TRGD)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class ILA_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_DAT):

        FIELD_DAT = (ILA_DAT & CHEZ.ILA_DAT_DAT) >> CHEZ.ILA_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_DAT_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('BLOCK', 'PTR'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(ILA_DAT_P):

        FIELD_BLOCK = (ILA_DAT_P & CHEZ.ILA_DAT_P_BLOCK) >> CHEZ.ILA_DAT_P_BLOCK_OFFSET
        FIELD_PTR = (ILA_DAT_P & CHEZ.ILA_DAT_P_PTR) >> CHEZ.ILA_DAT_P_PTR_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_BLOCK)[-2:],ltoa(FIELD_PTR)[-4:])]

################################################################################
#
class ILA_TRG_HO:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MATCHNUM', 'DAT'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(ILA_TRG_HO):

        FIELD_MATCHNUM = (ILA_TRG_HO & CHEZ.ILA_TRG_HO_MATCHNUM) >> CHEZ.ILA_TRG_HO_MATCHNUM_OFFSET
        FIELD_DAT = (ILA_TRG_HO & CHEZ.ILA_TRG_HO_DAT) >> CHEZ.ILA_TRG_HO_DAT_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MATCHNUM)[-4:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ILA_TRG_LOC:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(ILA_TRG_LOC):

        FIELD_ADR = (ILA_TRG_LOC & CHEZ.ILA_TRG_LOC_ADR) >> CHEZ.ILA_TRG_LOC_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class ILA_TRG_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_MSK):

        FIELD_DAT = (ILA_TRG_MSK & CHEZ.ILA_TRG_MSK_DAT) >> CHEZ.ILA_TRG_MSK_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_TRG_VAL:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_VAL):

        FIELD_DAT = (ILA_TRG_VAL & CHEZ.ILA_TRG_VAL_DAT) >> CHEZ.ILA_TRG_VAL_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ITRG_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % ('ERRB', 'ERRA', 'DLYIP', 'ARMED', 'BUSY', 'CTRM', 'CTR', 'DLY'),'%5s%5s%6s%6s%5s%5s%4s%6s' % ('----', '----', '-----', '-----', '----', '----', '---', '-----')]

    @staticmethod
    def decode(ITRG_CSR):

        FIELD_ERRB = (ITRG_CSR & CHEZ.ITRG_CSR_ERRB) >> CHEZ.ITRG_CSR_ERRB_OFFSET
        FIELD_ERRA = (ITRG_CSR & CHEZ.ITRG_CSR_ERRA) >> CHEZ.ITRG_CSR_ERRA_OFFSET
        FIELD_DLYIP = (ITRG_CSR & CHEZ.ITRG_CSR_DLYIP) >> CHEZ.ITRG_CSR_DLYIP_OFFSET
        FIELD_ARMED = (ITRG_CSR & CHEZ.ITRG_CSR_ARMED) >> CHEZ.ITRG_CSR_ARMED_OFFSET
        FIELD_BUSY = (ITRG_CSR & CHEZ.ITRG_CSR_BUSY) >> CHEZ.ITRG_CSR_BUSY_OFFSET
        FIELD_CTRM = (ITRG_CSR & CHEZ.ITRG_CSR_CTRM) >> CHEZ.ITRG_CSR_CTRM_OFFSET
        FIELD_CTR = (ITRG_CSR & CHEZ.ITRG_CSR_CTR) >> CHEZ.ITRG_CSR_CTR_OFFSET
        FIELD_DLY = (ITRG_CSR & CHEZ.ITRG_CSR_DLY) >> CHEZ.ITRG_CSR_DLY_OFFSET

        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % (ltoa(FIELD_ERRB)[-1:],ltoa(FIELD_ERRA)[-1:],ltoa(FIELD_DLYIP)[-1:],ltoa(FIELD_ARMED)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CTRM)[-1:],ltoa(FIELD_CTR)[-1:],ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class ITRG_CSR_P:

    @staticmethod
    def description():
        return ['%4s%6s%4s' % ('MAX', 'ENEVA', 'NUM'),'%4s%6s%4s' % ('---', '-----', '---')]

    @staticmethod
    def decode(ITRG_CSR_P):

        FIELD_MAX = (ITRG_CSR_P & CHEZ.ITRG_CSR_P_MAX) >> CHEZ.ITRG_CSR_P_MAX_OFFSET
        FIELD_ENEVA = (ITRG_CSR_P & CHEZ.ITRG_CSR_P_ENEVA) >> CHEZ.ITRG_CSR_P_ENEVA_OFFSET
        FIELD_NUM = (ITRG_CSR_P & CHEZ.ITRG_CSR_P_NUM) >> CHEZ.ITRG_CSR_P_NUM_OFFSET

        return ['%4s%6s%4s' % (ltoa(FIELD_MAX)[-1:],ltoa(FIELD_ENEVA)[-1:],ltoa(FIELD_NUM)[-1:])]

################################################################################
#
class JTAG_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % ('BUSY', 'SM', 'RD1_ERR', 'RD0_ERR', 'WR_ERR', 'GLBL_OE1', 'GLBL_OE0', 'PORT1_EN', 'PORT0_EN', 'SPEED'),'%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % ('----', '---', '-------', '-------', '------', '--------', '--------', '--------', '--------', '-----')]

    @staticmethod
    def decode(JTAG_CSR):

        FIELD_BUSY = (JTAG_CSR & CHEZ.JTAG_CSR_BUSY) >> CHEZ.JTAG_CSR_BUSY_OFFSET
        FIELD_SM = (JTAG_CSR & CHEZ.JTAG_CSR_SM) >> CHEZ.JTAG_CSR_SM_OFFSET
        FIELD_RD1_ERR = (JTAG_CSR & CHEZ.JTAG_CSR_RD1_ERR) >> CHEZ.JTAG_CSR_RD1_ERR_OFFSET
        FIELD_RD0_ERR = (JTAG_CSR & CHEZ.JTAG_CSR_RD0_ERR) >> CHEZ.JTAG_CSR_RD0_ERR_OFFSET
        FIELD_WR_ERR = (JTAG_CSR & CHEZ.JTAG_CSR_WR_ERR) >> CHEZ.JTAG_CSR_WR_ERR_OFFSET
        FIELD_GLBL_OE1 = (JTAG_CSR & CHEZ.JTAG_CSR_GLBL_OE1) >> CHEZ.JTAG_CSR_GLBL_OE1_OFFSET
        FIELD_GLBL_OE0 = (JTAG_CSR & CHEZ.JTAG_CSR_GLBL_OE0) >> CHEZ.JTAG_CSR_GLBL_OE0_OFFSET
        FIELD_PORT1_EN = (JTAG_CSR & CHEZ.JTAG_CSR_PORT1_EN) >> CHEZ.JTAG_CSR_PORT1_EN_OFFSET
        FIELD_PORT0_EN = (JTAG_CSR & CHEZ.JTAG_CSR_PORT0_EN) >> CHEZ.JTAG_CSR_PORT0_EN_OFFSET
        FIELD_SPEED = (JTAG_CSR & CHEZ.JTAG_CSR_SPEED) >> CHEZ.JTAG_CSR_SPEED_OFFSET

        return ['%5s%4s%8s%8s%7s%9s%9s%9s%9s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD1_ERR)[-1:],ltoa(FIELD_RD0_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_GLBL_OE1)[-1:],ltoa(FIELD_GLBL_OE0)[-1:],ltoa(FIELD_PORT1_EN)[-1:],ltoa(FIELD_PORT0_EN)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class JTAG_RD0:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(JTAG_RD0):

        FIELD_DAT = (JTAG_RD0 & CHEZ.JTAG_RD0_DAT) >> CHEZ.JTAG_RD0_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class JTAG_RD1:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(JTAG_RD1):

        FIELD_DAT = (JTAG_RD1 & CHEZ.JTAG_RD1_DAT) >> CHEZ.JTAG_RD1_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class JTAG_WR:

    @staticmethod
    def description():
        return ['%9s%4s%4s' % ('SHFT_CNT', 'TMS', 'TDI'),'%9s%4s%4s' % ('--------', '---', '---')]

    @staticmethod
    def decode(JTAG_WR):

        FIELD_SHFT_CNT = (JTAG_WR & CHEZ.JTAG_WR_SHFT_CNT) >> CHEZ.JTAG_WR_SHFT_CNT_OFFSET
        FIELD_TMS = (JTAG_WR & CHEZ.JTAG_WR_TMS) >> CHEZ.JTAG_WR_TMS_OFFSET
        FIELD_TDI = (JTAG_WR & CHEZ.JTAG_WR_TDI) >> CHEZ.JTAG_WR_TDI_OFFSET

        return ['%9s%4s%4s' % (ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_TMS)[-2:],ltoa(FIELD_TDI)[-2:])]

################################################################################
#
class LDR_CSR:

    @staticmethod
    def description():
        return ['%11s%21s%16s%9s%6s' % ('DRIVE_BUSY', 'RX_THRESHOLD_UNF_OVF', 'PULSE_WIDTH_ERR', 'DCAL_DIS', 'DBUSY'),'%11s%21s%16s%9s%6s' % ('----------', '--------------------', '---------------', '--------', '-----')]

    @staticmethod
    def decode(LDR_CSR):

        FIELD_DRIVE_BUSY = (LDR_CSR & CHEZ.LDR_CSR_DRIVE_BUSY) >> CHEZ.LDR_CSR_DRIVE_BUSY_OFFSET
        FIELD_RX_THRESHOLD_UNF_OVF = (LDR_CSR & CHEZ.LDR_CSR_RX_THRESHOLD_UNF_OVF) >> CHEZ.LDR_CSR_RX_THRESHOLD_UNF_OVF_OFFSET
        FIELD_PULSE_WIDTH_ERR = (LDR_CSR & CHEZ.LDR_CSR_PULSE_WIDTH_ERR) >> CHEZ.LDR_CSR_PULSE_WIDTH_ERR_OFFSET
        FIELD_DCAL_DIS = (LDR_CSR & CHEZ.LDR_CSR_DCAL_DIS) >> CHEZ.LDR_CSR_DCAL_DIS_OFFSET
        FIELD_DBUSY = (LDR_CSR & CHEZ.LDR_CSR_DBUSY) >> CHEZ.LDR_CSR_DBUSY_OFFSET

        return ['%11s%21s%16s%9s%6s' % (ltoa(FIELD_DRIVE_BUSY)[-1:],ltoa(FIELD_RX_THRESHOLD_UNF_OVF)[-1:],ltoa(FIELD_PULSE_WIDTH_ERR)[-1:],ltoa(FIELD_DCAL_DIS)[-1:],ltoa(FIELD_DBUSY)[-1:])]

################################################################################
#
class LDR_DAC_DRIVE_LVL_HI:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(LDR_DAC_DRIVE_LVL_HI):

        FIELD_VAL = (LDR_DAC_DRIVE_LVL_HI & CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL) >> CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class LDR_DAC_DRIVE_LVL_LO:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(LDR_DAC_DRIVE_LVL_LO):

        FIELD_VAL = (LDR_DAC_DRIVE_LVL_LO & CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL) >> CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class LDR_DCAL:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(LDR_DCAL):

        FIELD_DATA = (LDR_DCAL & CHEZ.LDR_DCAL_DATA) >> CHEZ.LDR_DCAL_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class LDR_DCAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(LDR_DCAL_P):

        FIELD_ADR = (LDR_DCAL_P & CHEZ.LDR_DCAL_P_ADR) >> CHEZ.LDR_DCAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class LDR_DRIVE_CSR:

    @staticmethod
    def description():
        return ['%16s%11s' % ('PULSE_WIDTH_ERR', 'DRIVE_MODE'),'%16s%11s' % ('---------------', '----------')]

    @staticmethod
    def decode(LDR_DRIVE_CSR):

        FIELD_PULSE_WIDTH_ERR = (LDR_DRIVE_CSR & CHEZ.LDR_DRIVE_CSR_PULSE_WIDTH_ERR) >> CHEZ.LDR_DRIVE_CSR_PULSE_WIDTH_ERR_OFFSET
        FIELD_DRIVE_MODE = (LDR_DRIVE_CSR & CHEZ.LDR_DRIVE_CSR_DRIVE_MODE) >> CHEZ.LDR_DRIVE_CSR_DRIVE_MODE_OFFSET

        return ['%16s%11s' % (ltoa(FIELD_PULSE_WIDTH_ERR)[-1:],ltoa(FIELD_DRIVE_MODE)[-1:])]

################################################################################
#
class LDR_DRIVE_MIN_PULSE_WIDTH:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(LDR_DRIVE_MIN_PULSE_WIDTH):

        FIELD_VAL = (LDR_DRIVE_MIN_PULSE_WIDTH & CHEZ.LDR_DRIVE_MIN_PULSE_WIDTH_VAL) >> CHEZ.LDR_DRIVE_MIN_PULSE_WIDTH_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class LDR_RECEIVE_CSR:

    @staticmethod
    def description():
        return ['%21s%21s%13s' % ('HI_THRESHOLD_UNF_OVF', 'LO_THRESHOLD_UNF_OVF', 'RECEIVE_MODE'),'%21s%21s%13s' % ('--------------------', '--------------------', '------------')]

    @staticmethod
    def decode(LDR_RECEIVE_CSR):

        FIELD_HI_THRESHOLD_UNF_OVF = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_HI_THRESHOLD_UNF_OVF) >> CHEZ.LDR_RECEIVE_CSR_HI_THRESHOLD_UNF_OVF_OFFSET
        FIELD_LO_THRESHOLD_UNF_OVF = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_LO_THRESHOLD_UNF_OVF) >> CHEZ.LDR_RECEIVE_CSR_LO_THRESHOLD_UNF_OVF_OFFSET
        FIELD_RECEIVE_MODE = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_RECEIVE_MODE) >> CHEZ.LDR_RECEIVE_CSR_RECEIVE_MODE_OFFSET

        return ['%21s%21s%13s' % (ltoa(FIELD_HI_THRESHOLD_UNF_OVF)[-1:],ltoa(FIELD_LO_THRESHOLD_UNF_OVF)[-1:],ltoa(FIELD_RECEIVE_MODE)[-1:])]

################################################################################
#
class LDR_RX_VBUS_CENTER:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(LDR_RX_VBUS_CENTER):

        FIELD_VAL = (LDR_RX_VBUS_CENTER & CHEZ.LDR_RX_VBUS_CENTER_VAL) >> CHEZ.LDR_RX_VBUS_CENTER_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class LDR_RX_VHYS:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(LDR_RX_VHYS):

        FIELD_VAL = (LDR_RX_VHYS & CHEZ.LDR_RX_VHYS_VAL) >> CHEZ.LDR_RX_VHYS_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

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
class SBSLV_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(SBSLV_REV):

        FIELD_MAJOR = (SBSLV_REV & CHEZ.SBSLV_REV_MAJOR) >> CHEZ.SBSLV_REV_MAJOR_OFFSET
        FIELD_MINOR = (SBSLV_REV & CHEZ.SBSLV_REV_MINOR) >> CHEZ.SBSLV_REV_MINOR_OFFSET
        FIELD_REV = (SBSLV_REV & CHEZ.SBSLV_REV_REV) >> CHEZ.SBSLV_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class SBUS_CTL:

    @staticmethod
    def description():
        return ['%4s%7s%7s%5s%4s' % ('RST', 'ST_DSQ', 'ST_STP', 'EEVL', 'TMO'),'%4s%7s%7s%5s%4s' % ('---', '------', '------', '----', '---')]

    @staticmethod
    def decode(SBUS_CTL):

        FIELD_RST = (SBUS_CTL & CHEZ.SBUS_CTL_RST) >> CHEZ.SBUS_CTL_RST_OFFSET
        FIELD_ST_DSQ = (SBUS_CTL & CHEZ.SBUS_CTL_ST_DSQ) >> CHEZ.SBUS_CTL_ST_DSQ_OFFSET
        FIELD_ST_STP = (SBUS_CTL & CHEZ.SBUS_CTL_ST_STP) >> CHEZ.SBUS_CTL_ST_STP_OFFSET
        FIELD_EEVL = (SBUS_CTL & CHEZ.SBUS_CTL_EEVL) >> CHEZ.SBUS_CTL_EEVL_OFFSET
        FIELD_TMO = (SBUS_CTL & CHEZ.SBUS_CTL_TMO) >> CHEZ.SBUS_CTL_TMO_OFFSET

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

        FIELD_CMQ_ST = (SBUS_STAT & CHEZ.SBUS_STAT_CMQ_ST) >> CHEZ.SBUS_STAT_CMQ_ST_OFFSET
        FIELD_REF = (SBUS_STAT & CHEZ.SBUS_STAT_REF) >> CHEZ.SBUS_STAT_REF_OFFSET
        FIELD_RATE = (SBUS_STAT & CHEZ.SBUS_STAT_RATE) >> CHEZ.SBUS_STAT_RATE_OFFSET
        FIELD_RD_TO = (SBUS_STAT & CHEZ.SBUS_STAT_RD_TO) >> CHEZ.SBUS_STAT_RD_TO_OFFSET
        FIELD_SB_ERR = (SBUS_STAT & CHEZ.SBUS_STAT_SB_ERR) >> CHEZ.SBUS_STAT_SB_ERR_OFFSET
        FIELD_SB_HLD = (SBUS_STAT & CHEZ.SBUS_STAT_SB_HLD) >> CHEZ.SBUS_STAT_SB_HLD_OFFSET
        FIELD_P0_TO = (SBUS_STAT & CHEZ.SBUS_STAT_P0_TO) >> CHEZ.SBUS_STAT_P0_TO_OFFSET
        FIELD_SB_TO = (SBUS_STAT & CHEZ.SBUS_STAT_SB_TO) >> CHEZ.SBUS_STAT_SB_TO_OFFSET
        FIELD_LFSR_ERR = (SBUS_STAT & CHEZ.SBUS_STAT_LFSR_ERR) >> CHEZ.SBUS_STAT_LFSR_ERR_OFFSET
        FIELD_SB_OFF = (SBUS_STAT & CHEZ.SBUS_STAT_SB_OFF) >> CHEZ.SBUS_STAT_SB_OFF_OFFSET

        return ['%7s%4s%5s%6s%7s%7s%6s%6s%9s%7s' % (ltoa(FIELD_CMQ_ST)[-1:],ltoa(FIELD_REF)[-1:],ltoa(FIELD_RATE)[-1:],ltoa(FIELD_RD_TO)[-1:],ltoa(FIELD_SB_ERR)[-1:],ltoa(FIELD_SB_HLD)[-1:],ltoa(FIELD_P0_TO)[-1:],ltoa(FIELD_SB_TO)[-1:],ltoa(FIELD_LFSR_ERR)[-1:],ltoa(FIELD_SB_OFF)[-1:])]

################################################################################
#
class SEG_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(SEG_DIAG):

        FIELD_B3 = (SEG_DIAG & CHEZ.SEG_DIAG_B3) >> CHEZ.SEG_DIAG_B3_OFFSET
        FIELD_B2 = (SEG_DIAG & CHEZ.SEG_DIAG_B2) >> CHEZ.SEG_DIAG_B2_OFFSET
        FIELD_B1 = (SEG_DIAG & CHEZ.SEG_DIAG_B1) >> CHEZ.SEG_DIAG_B1_OFFSET
        FIELD_N1 = (SEG_DIAG & CHEZ.SEG_DIAG_N1) >> CHEZ.SEG_DIAG_N1_OFFSET
        FIELD_N0 = (SEG_DIAG & CHEZ.SEG_DIAG_N0) >> CHEZ.SEG_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class SEG_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SEG_LFSR):

        FIELD_SEED = (SEG_LFSR & CHEZ.SEG_LFSR_SEED) >> CHEZ.SEG_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SEG_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SEG_LFSRU):

        FIELD_SEED = (SEG_LFSRU & CHEZ.SEG_LFSRU_SEED) >> CHEZ.SEG_LFSRU_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SEG_STATL:

    @staticmethod
    def description():
        return ['%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % ('PBITS', 'STL_STP', 'STL_DSQ', 'DMA_ERR', 'DMA_BUSY', 'STP_ERR', 'STP_BUSY', 'SEG_ERR', 'SGB_OFF', 'DSQ_ERR', 'DSQ_BUSY', 'MF_DATA', 'DAC_NZ'),'%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % ('-----', '-------', '-------', '-------', '--------', '-------', '--------', '-------', '-------', '-------', '--------', '-------', '------')]

    @staticmethod
    def decode(SEG_STATL):

        FIELD_PBITS = (SEG_STATL & CHEZ.SEG_STATL_PBITS) >> CHEZ.SEG_STATL_PBITS_OFFSET
        FIELD_STL_STP = (SEG_STATL & CHEZ.SEG_STATL_STL_STP) >> CHEZ.SEG_STATL_STL_STP_OFFSET
        FIELD_STL_DSQ = (SEG_STATL & CHEZ.SEG_STATL_STL_DSQ) >> CHEZ.SEG_STATL_STL_DSQ_OFFSET
        FIELD_DMA_ERR = (SEG_STATL & CHEZ.SEG_STATL_DMA_ERR) >> CHEZ.SEG_STATL_DMA_ERR_OFFSET
        FIELD_DMA_BUSY = (SEG_STATL & CHEZ.SEG_STATL_DMA_BUSY) >> CHEZ.SEG_STATL_DMA_BUSY_OFFSET
        FIELD_STP_ERR = (SEG_STATL & CHEZ.SEG_STATL_STP_ERR) >> CHEZ.SEG_STATL_STP_ERR_OFFSET
        FIELD_STP_BUSY = (SEG_STATL & CHEZ.SEG_STATL_STP_BUSY) >> CHEZ.SEG_STATL_STP_BUSY_OFFSET
        FIELD_SEG_ERR = (SEG_STATL & CHEZ.SEG_STATL_SEG_ERR) >> CHEZ.SEG_STATL_SEG_ERR_OFFSET
        FIELD_SGB_OFF = (SEG_STATL & CHEZ.SEG_STATL_SGB_OFF) >> CHEZ.SEG_STATL_SGB_OFF_OFFSET
        FIELD_DSQ_ERR = (SEG_STATL & CHEZ.SEG_STATL_DSQ_ERR) >> CHEZ.SEG_STATL_DSQ_ERR_OFFSET
        FIELD_DSQ_BUSY = (SEG_STATL & CHEZ.SEG_STATL_DSQ_BUSY) >> CHEZ.SEG_STATL_DSQ_BUSY_OFFSET
        FIELD_MF_DATA = (SEG_STATL & CHEZ.SEG_STATL_MF_DATA) >> CHEZ.SEG_STATL_MF_DATA_OFFSET
        FIELD_DAC_NZ = (SEG_STATL & CHEZ.SEG_STATL_DAC_NZ) >> CHEZ.SEG_STATL_DAC_NZ_OFFSET

        return ['%6s%8s%8s%8s%9s%8s%9s%8s%8s%8s%9s%8s%7s' % (ltoa(FIELD_PBITS)[-4:],ltoa(FIELD_STL_STP)[-1:],ltoa(FIELD_STL_DSQ)[-1:],ltoa(FIELD_DMA_ERR)[-1:],ltoa(FIELD_DMA_BUSY)[-1:],ltoa(FIELD_STP_ERR)[-1:],ltoa(FIELD_STP_BUSY)[-1:],ltoa(FIELD_SEG_ERR)[-1:],ltoa(FIELD_SGB_OFF)[-1:],ltoa(FIELD_DSQ_ERR)[-1:],ltoa(FIELD_DSQ_BUSY)[-1:],ltoa(FIELD_MF_DATA)[-1:],ltoa(FIELD_DAC_NZ)[-1:])]

################################################################################
#
class SEG_STATU:

    @staticmethod
    def description():
        return ['%4s%7s' % ('TAG', 'PBITS'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(SEG_STATU):

        FIELD_TAG = (SEG_STATU & CHEZ.SEG_STATU_TAG) >> CHEZ.SEG_STATU_TAG_OFFSET
        FIELD_PBITS = (SEG_STATU & CHEZ.SEG_STATU_PBITS) >> CHEZ.SEG_STATU_PBITS_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_TAG)[-2:],ltoa(FIELD_PBITS)[-6:])]

################################################################################
#
class SPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'SFL_SEL', 'MODE', 'GLBL_OE', 'PORT', 'HALF_SPEED', 'SPEED'),'%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('----', '---', '------', '------', '------', '-------', '----', '-------', '----', '----------', '-----')]

    @staticmethod
    def decode(SPI_CSR):

        FIELD_BUSY = (SPI_CSR & CHEZ.SPI_CSR_BUSY) >> CHEZ.SPI_CSR_BUSY_OFFSET
        FIELD_SM = (SPI_CSR & CHEZ.SPI_CSR_SM) >> CHEZ.SPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (SPI_CSR & CHEZ.SPI_CSR_RD_PTR) >> CHEZ.SPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (SPI_CSR & CHEZ.SPI_CSR_RD_ERR) >> CHEZ.SPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (SPI_CSR & CHEZ.SPI_CSR_WR_ERR) >> CHEZ.SPI_CSR_WR_ERR_OFFSET
        FIELD_SFL_SEL = (SPI_CSR & CHEZ.SPI_CSR_SFL_SEL) >> CHEZ.SPI_CSR_SFL_SEL_OFFSET
        FIELD_MODE = (SPI_CSR & CHEZ.SPI_CSR_MODE) >> CHEZ.SPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (SPI_CSR & CHEZ.SPI_CSR_GLBL_OE) >> CHEZ.SPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (SPI_CSR & CHEZ.SPI_CSR_PORT) >> CHEZ.SPI_CSR_PORT_OFFSET
        FIELD_HALF_SPEED = (SPI_CSR & CHEZ.SPI_CSR_HALF_SPEED) >> CHEZ.SPI_CSR_HALF_SPEED_OFFSET
        FIELD_SPEED = (SPI_CSR & CHEZ.SPI_CSR_SPEED) >> CHEZ.SPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SFL_SEL)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_HALF_SPEED)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class SPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SPI_RD):

        FIELD_DAT = (SPI_RD & CHEZ.SPI_RD_DAT) >> CHEZ.SPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class SPI_RD_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SPI_RD_DMA):

        FIELD_DAT = (SPI_RD_DMA & CHEZ.SPI_RD_DMA_DAT) >> CHEZ.SPI_RD_DMA_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class SPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(SPI_WR):

        FIELD_RD_RST = (SPI_WR & CHEZ.SPI_WR_RD_RST) >> CHEZ.SPI_WR_RD_RST_OFFSET
        FIELD_CS = (SPI_WR & CHEZ.SPI_WR_CS) >> CHEZ.SPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (SPI_WR & CHEZ.SPI_WR_SHFT_CNT) >> CHEZ.SPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (SPI_WR & CHEZ.SPI_WR_BYTE2) >> CHEZ.SPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (SPI_WR & CHEZ.SPI_WR_BYTE1) >> CHEZ.SPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (SPI_WR & CHEZ.SPI_WR_BYTE0) >> CHEZ.SPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class STATUS:

    @staticmethod
    def description():
        return ['%19s%10s%8s%9s%19s%9s%10s%10s' % ('WFMS_ADC_FRAME_ERR', 'I_AM_SEG1', 'SW_BUSY', 'TD_DBUSY', 'TRANSIENT_DETECTED', 'LIN_BUSY', 'BDMS_BUSY', 'WFMS_BUSY'),'%19s%10s%8s%9s%19s%9s%10s%10s' % ('------------------', '---------', '-------', '--------', '------------------', '--------', '---------', '---------')]

    @staticmethod
    def decode(STATUS):

        FIELD_WFMS_ADC_FRAME_ERR = (STATUS & CHEZ.STATUS_WFMS_ADC_FRAME_ERR) >> CHEZ.STATUS_WFMS_ADC_FRAME_ERR_OFFSET
        FIELD_I_AM_SEG1 = (STATUS & CHEZ.STATUS_I_AM_SEG1) >> CHEZ.STATUS_I_AM_SEG1_OFFSET
        FIELD_SW_BUSY = (STATUS & CHEZ.STATUS_SW_BUSY) >> CHEZ.STATUS_SW_BUSY_OFFSET
        FIELD_TD_DBUSY = (STATUS & CHEZ.STATUS_TD_DBUSY) >> CHEZ.STATUS_TD_DBUSY_OFFSET
        FIELD_TRANSIENT_DETECTED = (STATUS & CHEZ.STATUS_TRANSIENT_DETECTED) >> CHEZ.STATUS_TRANSIENT_DETECTED_OFFSET
        FIELD_LIN_BUSY = (STATUS & CHEZ.STATUS_LIN_BUSY) >> CHEZ.STATUS_LIN_BUSY_OFFSET
        FIELD_BDMS_BUSY = (STATUS & CHEZ.STATUS_BDMS_BUSY) >> CHEZ.STATUS_BDMS_BUSY_OFFSET
        FIELD_WFMS_BUSY = (STATUS & CHEZ.STATUS_WFMS_BUSY) >> CHEZ.STATUS_WFMS_BUSY_OFFSET

        return ['%19s%10s%8s%9s%19s%9s%10s%10s' % (ltoa(FIELD_WFMS_ADC_FRAME_ERR)[-1:],ltoa(FIELD_I_AM_SEG1)[-1:],ltoa(FIELD_SW_BUSY)[-1:],ltoa(FIELD_TD_DBUSY)[-1:],ltoa(FIELD_TRANSIENT_DETECTED)[-1:],ltoa(FIELD_LIN_BUSY)[-1:],ltoa(FIELD_BDMS_BUSY)[-1:],ltoa(FIELD_WFMS_BUSY)[-1:])]

################################################################################
#
class STP_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%4s%4s' % ('CPOS', 'BSY', 'RD_ERR', 'P0_ERR', 'SQ_ERR', 'EN', 'TSZ'),'%5s%4s%7s%7s%7s%4s%4s' % ('----', '---', '------', '------', '------', '---', '---')]

    @staticmethod
    def decode(STP_CSR):

        FIELD_CPOS = (STP_CSR & CHEZ.STP_CSR_CPOS) >> CHEZ.STP_CSR_CPOS_OFFSET
        FIELD_BSY = (STP_CSR & CHEZ.STP_CSR_BSY) >> CHEZ.STP_CSR_BSY_OFFSET
        FIELD_RD_ERR = (STP_CSR & CHEZ.STP_CSR_RD_ERR) >> CHEZ.STP_CSR_RD_ERR_OFFSET
        FIELD_P0_ERR = (STP_CSR & CHEZ.STP_CSR_P0_ERR) >> CHEZ.STP_CSR_P0_ERR_OFFSET
        FIELD_SQ_ERR = (STP_CSR & CHEZ.STP_CSR_SQ_ERR) >> CHEZ.STP_CSR_SQ_ERR_OFFSET
        FIELD_EN = (STP_CSR & CHEZ.STP_CSR_EN) >> CHEZ.STP_CSR_EN_OFFSET
        FIELD_TSZ = (STP_CSR & CHEZ.STP_CSR_TSZ) >> CHEZ.STP_CSR_TSZ_OFFSET

        return ['%5s%4s%7s%7s%7s%4s%4s' % (ltoa(FIELD_CPOS)[-2:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_P0_ERR)[-1:],ltoa(FIELD_SQ_ERR)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_TSZ)[-2:])]

################################################################################
#
class STP_INSTR:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(STP_INSTR):

        FIELD_DAT = (STP_INSTR & CHEZ.STP_INSTR_DAT) >> CHEZ.STP_INSTR_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class STP_INSTR_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(STP_INSTR_P):

        FIELD_ADR = (STP_INSTR_P & CHEZ.STP_INSTR_P_ADR) >> CHEZ.STP_INSTR_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class SW_CAN_RCLOAD:

    @staticmethod
    def description():
        return ['%10s%10s' % ('CAN_CLOAD', 'CAN_RLOAD'),'%10s%10s' % ('---------', '---------')]

    @staticmethod
    def decode(SW_CAN_RCLOAD):

        FIELD_CAN_CLOAD = (SW_CAN_RCLOAD & CHEZ.SW_CAN_RCLOAD_CAN_CLOAD) >> CHEZ.SW_CAN_RCLOAD_CAN_CLOAD_OFFSET
        FIELD_CAN_RLOAD = (SW_CAN_RCLOAD & CHEZ.SW_CAN_RCLOAD_CAN_RLOAD) >> CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_OFFSET

        return ['%10s%10s' % (ltoa(FIELD_CAN_CLOAD)[-1:],ltoa(FIELD_CAN_RLOAD)[-1:])]

################################################################################
#
class SW_CLAMP_CTRL:

    @staticmethod
    def description():
        return ['%11s' % ('CLAMP_6_8V',),'%11s' % ('----------',)]

    @staticmethod
    def decode(SW_CLAMP_CTRL):

        FIELD_CLAMP_6_8V = (SW_CLAMP_CTRL & CHEZ.SW_CLAMP_CTRL_CLAMP_6_8V) >> CHEZ.SW_CLAMP_CTRL_CLAMP_6_8V_OFFSET

        return ['%11s' % (ltoa(FIELD_CLAMP_6_8V)[-1:])]

################################################################################
#
class SW_DUT_CONNECT:

    @staticmethod
    def description():
        return ['%5s%8s%9s%10s%15s%12s%12s%9s%13s%13s%8s' % ('BUSY', 'INVALID', 'DUT_SAFE', 'MATRIX_DC', 'MATRIX_DIGITAL', 'DIGITAL_CAN', 'DIGITAL_LIN', 'TMU_WFMS', 'VI_DISCHARGE', 'VI_TRANSIENT', 'VI_BDMS'),'%5s%8s%9s%10s%15s%12s%12s%9s%13s%13s%8s' % ('----', '-------', '--------', '---------', '--------------', '-----------', '-----------', '--------', '------------', '------------', '-------')]

    @staticmethod
    def decode(SW_DUT_CONNECT):

        FIELD_BUSY = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_BUSY) >> CHEZ.SW_DUT_CONNECT_BUSY_OFFSET
        FIELD_INVALID = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_INVALID) >> CHEZ.SW_DUT_CONNECT_INVALID_OFFSET
        FIELD_DUT_SAFE = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DUT_SAFE) >> CHEZ.SW_DUT_CONNECT_DUT_SAFE_OFFSET
        FIELD_MATRIX_DC = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DC) >> CHEZ.SW_DUT_CONNECT_MATRIX_DC_OFFSET
        FIELD_MATRIX_DIGITAL = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL) >> CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL_OFFSET
        FIELD_DIGITAL_CAN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_CAN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_CAN_OFFSET
        FIELD_DIGITAL_LIN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_LIN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_LIN_OFFSET
        FIELD_TMU_WFMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_TMU_WFMS) >> CHEZ.SW_DUT_CONNECT_TMU_WFMS_OFFSET
        FIELD_VI_DISCHARGE = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_DISCHARGE) >> CHEZ.SW_DUT_CONNECT_VI_DISCHARGE_OFFSET
        FIELD_VI_TRANSIENT = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_TRANSIENT) >> CHEZ.SW_DUT_CONNECT_VI_TRANSIENT_OFFSET
        FIELD_VI_BDMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_BDMS) >> CHEZ.SW_DUT_CONNECT_VI_BDMS_OFFSET

        return ['%5s%8s%9s%10s%15s%12s%12s%9s%13s%13s%8s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_INVALID)[-1:],ltoa(FIELD_DUT_SAFE)[-1:],ltoa(FIELD_MATRIX_DC)[-1:],ltoa(FIELD_MATRIX_DIGITAL)[-1:],ltoa(FIELD_DIGITAL_CAN)[-1:],ltoa(FIELD_DIGITAL_LIN)[-1:],ltoa(FIELD_TMU_WFMS)[-1:],ltoa(FIELD_VI_DISCHARGE)[-1:],ltoa(FIELD_VI_TRANSIENT)[-1:],ltoa(FIELD_VI_BDMS)[-1:])]

################################################################################
#
class SW_LIN_RCLOAD:

    @staticmethod
    def description():
        return ['%10s%10s' % ('LIN_CLOAD', 'LIN_RLOAD'),'%10s%10s' % ('---------', '---------')]

    @staticmethod
    def decode(SW_LIN_RCLOAD):

        FIELD_LIN_CLOAD = (SW_LIN_RCLOAD & CHEZ.SW_LIN_RCLOAD_LIN_CLOAD) >> CHEZ.SW_LIN_RCLOAD_LIN_CLOAD_OFFSET
        FIELD_LIN_RLOAD = (SW_LIN_RCLOAD & CHEZ.SW_LIN_RCLOAD_LIN_RLOAD) >> CHEZ.SW_LIN_RCLOAD_LIN_RLOAD_OFFSET

        return ['%10s%10s' % (ltoa(FIELD_LIN_CLOAD)[-1:],ltoa(FIELD_LIN_RLOAD)[-1:])]

################################################################################
#
class SW_SETTLE_TIME:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SW_SETTLE_TIME):

        FIELD_DATA = (SW_SETTLE_TIME & CHEZ.SW_SETTLE_TIME_DATA) >> CHEZ.SW_SETTLE_TIME_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class SW_SETTLE_TIME_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(SW_SETTLE_TIME_P):

        FIELD_ADR = (SW_SETTLE_TIME_P & CHEZ.SW_SETTLE_TIME_P_ADR) >> CHEZ.SW_SETTLE_TIME_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TAGDELAY:

    @staticmethod
    def description():
        return ['%4s%7s' % ('TAG', 'DLY'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(TAGDELAY):

        FIELD_TAG = (TAGDELAY & CHEZ.TAGDELAY_TAG) >> CHEZ.TAGDELAY_TAG_OFFSET
        FIELD_DLY = (TAGDELAY & CHEZ.TAGDELAY_DLY) >> CHEZ.TAGDELAY_DLY_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_TAG)[-2:],ltoa(FIELD_DLY)[-6:])]

################################################################################
#
class TD_CSR:

    @staticmethod
    def description():
        return ['%9s%12s%19s%6s' % ('VCAL_DIS', 'RESTORE_DAC', 'TRANSIENT_DETECTED', 'DBUSY'),'%9s%12s%19s%6s' % ('--------', '-----------', '------------------', '-----')]

    @staticmethod
    def decode(TD_CSR):

        FIELD_VCAL_DIS = (TD_CSR & CHEZ.TD_CSR_VCAL_DIS) >> CHEZ.TD_CSR_VCAL_DIS_OFFSET
        FIELD_RESTORE_DAC = (TD_CSR & CHEZ.TD_CSR_RESTORE_DAC) >> CHEZ.TD_CSR_RESTORE_DAC_OFFSET
        FIELD_TRANSIENT_DETECTED = (TD_CSR & CHEZ.TD_CSR_TRANSIENT_DETECTED) >> CHEZ.TD_CSR_TRANSIENT_DETECTED_OFFSET
        FIELD_DBUSY = (TD_CSR & CHEZ.TD_CSR_DBUSY) >> CHEZ.TD_CSR_DBUSY_OFFSET

        return ['%9s%12s%19s%6s' % (ltoa(FIELD_VCAL_DIS)[-1:],ltoa(FIELD_RESTORE_DAC)[-1:],ltoa(FIELD_TRANSIENT_DETECTED)[-1:],ltoa(FIELD_DBUSY)[-1:])]

################################################################################
#
class TD_DAC_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(TD_DAC_REF):

        FIELD_VAL = (TD_DAC_REF & CHEZ.TD_DAC_REF_VAL) >> CHEZ.TD_DAC_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TD_DAC_STIME:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(TD_DAC_STIME):

        FIELD_VAL = (TD_DAC_STIME & CHEZ.TD_DAC_STIME_VAL) >> CHEZ.TD_DAC_STIME_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class TD_TRANSIENT:

    @staticmethod
    def description():
        return ['%22s%22s%23s%19s%14s%12s' % ('DBG_TRANS_LO_OCCURRED', 'DBG_TRANS_HI_OCCURRED', 'DBG_DAC_GT_DUT_CURRENT', 'TRANSIENT_DETECTED', 'DETECT_ENABLE', 'DETECT_MODE'),'%22s%22s%23s%19s%14s%12s' % ('---------------------', '---------------------', '----------------------', '------------------', '-------------', '-----------')]

    @staticmethod
    def decode(TD_TRANSIENT):

        FIELD_DBG_TRANS_LO_OCCURRED = (TD_TRANSIENT & CHEZ.TD_TRANSIENT_DBG_TRANS_LO_OCCURRED) >> CHEZ.TD_TRANSIENT_DBG_TRANS_LO_OCCURRED_OFFSET
        FIELD_DBG_TRANS_HI_OCCURRED = (TD_TRANSIENT & CHEZ.TD_TRANSIENT_DBG_TRANS_HI_OCCURRED) >> CHEZ.TD_TRANSIENT_DBG_TRANS_HI_OCCURRED_OFFSET
        FIELD_DBG_DAC_GT_DUT_CURRENT = (TD_TRANSIENT & CHEZ.TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT) >> CHEZ.TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT_OFFSET
        FIELD_TRANSIENT_DETECTED = (TD_TRANSIENT & CHEZ.TD_TRANSIENT_TRANSIENT_DETECTED) >> CHEZ.TD_TRANSIENT_TRANSIENT_DETECTED_OFFSET
        FIELD_DETECT_ENABLE = (TD_TRANSIENT & CHEZ.TD_TRANSIENT_DETECT_ENABLE) >> CHEZ.TD_TRANSIENT_DETECT_ENABLE_OFFSET
        FIELD_DETECT_MODE = (TD_TRANSIENT & CHEZ.TD_TRANSIENT_DETECT_MODE) >> CHEZ.TD_TRANSIENT_DETECT_MODE_OFFSET

        return ['%22s%22s%23s%19s%14s%12s' % (ltoa(FIELD_DBG_TRANS_LO_OCCURRED)[-1:],ltoa(FIELD_DBG_TRANS_HI_OCCURRED)[-1:],ltoa(FIELD_DBG_DAC_GT_DUT_CURRENT)[-1:],ltoa(FIELD_TRANSIENT_DETECTED)[-1:],ltoa(FIELD_DETECT_ENABLE)[-1:],ltoa(FIELD_DETECT_MODE)[-1:])]

################################################################################
#
class TD_VCAL_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(TD_VCAL_GAIN):

        FIELD_VAL = (TD_VCAL_GAIN & CHEZ.TD_VCAL_GAIN_VAL) >> CHEZ.TD_VCAL_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TD_VCAL_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(TD_VCAL_OFFSET):

        FIELD_VAL = (TD_VCAL_OFFSET & CHEZ.TD_VCAL_OFFSET_VAL) >> CHEZ.TD_VCAL_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_ADC_CLK_ALIGN_A:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_ADC_CLK_ALIGN_A):

        FIELD_VAL = (WF_ADC_CLK_ALIGN_A & CHEZ.WF_ADC_CLK_ALIGN_A_VAL) >> CHEZ.WF_ADC_CLK_ALIGN_A_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class WF_ADC_CLK_ALIGN_B:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_ADC_CLK_ALIGN_B):

        FIELD_VAL = (WF_ADC_CLK_ALIGN_B & CHEZ.WF_ADC_CLK_ALIGN_B_VAL) >> CHEZ.WF_ADC_CLK_ALIGN_B_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class WF_ADC_FRAME_ALIGN_A:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_ADC_FRAME_ALIGN_A):

        FIELD_VAL = (WF_ADC_FRAME_ALIGN_A & CHEZ.WF_ADC_FRAME_ALIGN_A_VAL) >> CHEZ.WF_ADC_FRAME_ALIGN_A_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_ADC_FRAME_ALIGN_B:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_ADC_FRAME_ALIGN_B):

        FIELD_VAL = (WF_ADC_FRAME_ALIGN_B & CHEZ.WF_ADC_FRAME_ALIGN_B_VAL) >> CHEZ.WF_ADC_FRAME_ALIGN_B_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_ADC_TRAIN_A:

    @staticmethod
    def description():
        return ['%15s%10s%10s%14s%12s%19s%14s%17s%12s%17s%12s' % ('TRAIN_RST_DONE', 'TRAIN_RST', 'FRAME_ERR', 'FRAME_DLY_VAL', 'CLK_DLY_VAL', 'FRAME_DLY_INC_DONE', 'FRAME_DLY_INC', 'CLK_DLY_DEC_DONE', 'CLK_DLY_DEC', 'CLK_DLY_INC_DONE', 'CLK_DLY_INC'),'%15s%10s%10s%14s%12s%19s%14s%17s%12s%17s%12s' % ('--------------', '---------', '---------', '-------------', '-----------', '------------------', '-------------', '----------------', '-----------', '----------------', '-----------')]

    @staticmethod
    def decode(WF_ADC_TRAIN_A):

        FIELD_TRAIN_RST_DONE = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_TRAIN_RST_DONE) >> CHEZ.WF_ADC_TRAIN_A_TRAIN_RST_DONE_OFFSET
        FIELD_TRAIN_RST = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_TRAIN_RST) >> CHEZ.WF_ADC_TRAIN_A_TRAIN_RST_OFFSET
        FIELD_FRAME_ERR = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_FRAME_ERR) >> CHEZ.WF_ADC_TRAIN_A_FRAME_ERR_OFFSET
        FIELD_FRAME_DLY_VAL = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_FRAME_DLY_VAL) >> CHEZ.WF_ADC_TRAIN_A_FRAME_DLY_VAL_OFFSET
        FIELD_CLK_DLY_VAL = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_CLK_DLY_VAL) >> CHEZ.WF_ADC_TRAIN_A_CLK_DLY_VAL_OFFSET
        FIELD_FRAME_DLY_INC_DONE = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_FRAME_DLY_INC_DONE) >> CHEZ.WF_ADC_TRAIN_A_FRAME_DLY_INC_DONE_OFFSET
        FIELD_FRAME_DLY_INC = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_FRAME_DLY_INC) >> CHEZ.WF_ADC_TRAIN_A_FRAME_DLY_INC_OFFSET
        FIELD_CLK_DLY_DEC_DONE = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_CLK_DLY_DEC_DONE) >> CHEZ.WF_ADC_TRAIN_A_CLK_DLY_DEC_DONE_OFFSET
        FIELD_CLK_DLY_DEC = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_CLK_DLY_DEC) >> CHEZ.WF_ADC_TRAIN_A_CLK_DLY_DEC_OFFSET
        FIELD_CLK_DLY_INC_DONE = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_CLK_DLY_INC_DONE) >> CHEZ.WF_ADC_TRAIN_A_CLK_DLY_INC_DONE_OFFSET
        FIELD_CLK_DLY_INC = (WF_ADC_TRAIN_A & CHEZ.WF_ADC_TRAIN_A_CLK_DLY_INC) >> CHEZ.WF_ADC_TRAIN_A_CLK_DLY_INC_OFFSET

        return ['%15s%10s%10s%14s%12s%19s%14s%17s%12s%17s%12s' % (ltoa(FIELD_TRAIN_RST_DONE)[-1:],ltoa(FIELD_TRAIN_RST)[-1:],ltoa(FIELD_FRAME_ERR)[-1:],ltoa(FIELD_FRAME_DLY_VAL)[-1:],ltoa(FIELD_CLK_DLY_VAL)[-2:],ltoa(FIELD_FRAME_DLY_INC_DONE)[-1:],ltoa(FIELD_FRAME_DLY_INC)[-1:],ltoa(FIELD_CLK_DLY_DEC_DONE)[-1:],ltoa(FIELD_CLK_DLY_DEC)[-1:],ltoa(FIELD_CLK_DLY_INC_DONE)[-1:],ltoa(FIELD_CLK_DLY_INC)[-1:])]

################################################################################
#
class WF_ADC_TRAIN_B:

    @staticmethod
    def description():
        return ['%15s%10s%10s%14s%12s%19s%14s%17s%12s%17s%12s' % ('TRAIN_RST_DONE', 'TRAIN_RST', 'FRAME_ERR', 'FRAME_DLY_VAL', 'CLK_DLY_VAL', 'FRAME_DLY_INC_DONE', 'FRAME_DLY_INC', 'CLK_DLY_DEC_DONE', 'CLK_DLY_DEC', 'CLK_DLY_INC_DONE', 'CLK_DLY_INC'),'%15s%10s%10s%14s%12s%19s%14s%17s%12s%17s%12s' % ('--------------', '---------', '---------', '-------------', '-----------', '------------------', '-------------', '----------------', '-----------', '----------------', '-----------')]

    @staticmethod
    def decode(WF_ADC_TRAIN_B):

        FIELD_TRAIN_RST_DONE = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_TRAIN_RST_DONE) >> CHEZ.WF_ADC_TRAIN_B_TRAIN_RST_DONE_OFFSET
        FIELD_TRAIN_RST = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_TRAIN_RST) >> CHEZ.WF_ADC_TRAIN_B_TRAIN_RST_OFFSET
        FIELD_FRAME_ERR = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_FRAME_ERR) >> CHEZ.WF_ADC_TRAIN_B_FRAME_ERR_OFFSET
        FIELD_FRAME_DLY_VAL = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_FRAME_DLY_VAL) >> CHEZ.WF_ADC_TRAIN_B_FRAME_DLY_VAL_OFFSET
        FIELD_CLK_DLY_VAL = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_CLK_DLY_VAL) >> CHEZ.WF_ADC_TRAIN_B_CLK_DLY_VAL_OFFSET
        FIELD_FRAME_DLY_INC_DONE = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_FRAME_DLY_INC_DONE) >> CHEZ.WF_ADC_TRAIN_B_FRAME_DLY_INC_DONE_OFFSET
        FIELD_FRAME_DLY_INC = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_FRAME_DLY_INC) >> CHEZ.WF_ADC_TRAIN_B_FRAME_DLY_INC_OFFSET
        FIELD_CLK_DLY_DEC_DONE = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_CLK_DLY_DEC_DONE) >> CHEZ.WF_ADC_TRAIN_B_CLK_DLY_DEC_DONE_OFFSET
        FIELD_CLK_DLY_DEC = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_CLK_DLY_DEC) >> CHEZ.WF_ADC_TRAIN_B_CLK_DLY_DEC_OFFSET
        FIELD_CLK_DLY_INC_DONE = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_CLK_DLY_INC_DONE) >> CHEZ.WF_ADC_TRAIN_B_CLK_DLY_INC_DONE_OFFSET
        FIELD_CLK_DLY_INC = (WF_ADC_TRAIN_B & CHEZ.WF_ADC_TRAIN_B_CLK_DLY_INC) >> CHEZ.WF_ADC_TRAIN_B_CLK_DLY_INC_OFFSET

        return ['%15s%10s%10s%14s%12s%19s%14s%17s%12s%17s%12s' % (ltoa(FIELD_TRAIN_RST_DONE)[-1:],ltoa(FIELD_TRAIN_RST)[-1:],ltoa(FIELD_FRAME_ERR)[-1:],ltoa(FIELD_FRAME_DLY_VAL)[-1:],ltoa(FIELD_CLK_DLY_VAL)[-2:],ltoa(FIELD_FRAME_DLY_INC_DONE)[-1:],ltoa(FIELD_FRAME_DLY_INC)[-1:],ltoa(FIELD_CLK_DLY_DEC_DONE)[-1:],ltoa(FIELD_CLK_DLY_DEC)[-1:],ltoa(FIELD_CLK_DLY_INC_DONE)[-1:],ltoa(FIELD_CLK_DLY_INC)[-1:])]

################################################################################
#
class WF_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%8s%9s%8s%7s%17s%6s%10s%7s%4s%9s%15s%13s' % ('I2C_ERR', 'I2C_BUSY', 'SPI_ERR', 'SPI_BUSY', 'CAL_DIS', 'RUN_ST', 'EQ_TIME_SAMPLING', 'ABORT', 'POST_PROC', 'SWTRIG', 'ARM', 'WFC_BUSY', 'POST_PROC_BUSY', 'ADC_CLK_BUSY'),'%8s%9s%8s%9s%8s%7s%17s%6s%10s%7s%4s%9s%15s%13s' % ('-------', '--------', '-------', '--------', '-------', '------', '----------------', '-----', '---------', '------', '---', '--------', '--------------', '------------')]

    @staticmethod
    def decode(WF_CSR):

        FIELD_I2C_ERR = (WF_CSR & CHEZ.WF_CSR_I2C_ERR) >> CHEZ.WF_CSR_I2C_ERR_OFFSET
        FIELD_I2C_BUSY = (WF_CSR & CHEZ.WF_CSR_I2C_BUSY) >> CHEZ.WF_CSR_I2C_BUSY_OFFSET
        FIELD_SPI_ERR = (WF_CSR & CHEZ.WF_CSR_SPI_ERR) >> CHEZ.WF_CSR_SPI_ERR_OFFSET
        FIELD_SPI_BUSY = (WF_CSR & CHEZ.WF_CSR_SPI_BUSY) >> CHEZ.WF_CSR_SPI_BUSY_OFFSET
        FIELD_CAL_DIS = (WF_CSR & CHEZ.WF_CSR_CAL_DIS) >> CHEZ.WF_CSR_CAL_DIS_OFFSET
        FIELD_RUN_ST = (WF_CSR & CHEZ.WF_CSR_RUN_ST) >> CHEZ.WF_CSR_RUN_ST_OFFSET
        FIELD_EQ_TIME_SAMPLING = (WF_CSR & CHEZ.WF_CSR_EQ_TIME_SAMPLING) >> CHEZ.WF_CSR_EQ_TIME_SAMPLING_OFFSET
        FIELD_ABORT = (WF_CSR & CHEZ.WF_CSR_ABORT) >> CHEZ.WF_CSR_ABORT_OFFSET
        FIELD_POST_PROC = (WF_CSR & CHEZ.WF_CSR_POST_PROC) >> CHEZ.WF_CSR_POST_PROC_OFFSET
        FIELD_SWTRIG = (WF_CSR & CHEZ.WF_CSR_SWTRIG) >> CHEZ.WF_CSR_SWTRIG_OFFSET
        FIELD_ARM = (WF_CSR & CHEZ.WF_CSR_ARM) >> CHEZ.WF_CSR_ARM_OFFSET
        FIELD_WFC_BUSY = (WF_CSR & CHEZ.WF_CSR_WFC_BUSY) >> CHEZ.WF_CSR_WFC_BUSY_OFFSET
        FIELD_POST_PROC_BUSY = (WF_CSR & CHEZ.WF_CSR_POST_PROC_BUSY) >> CHEZ.WF_CSR_POST_PROC_BUSY_OFFSET
        FIELD_ADC_CLK_BUSY = (WF_CSR & CHEZ.WF_CSR_ADC_CLK_BUSY) >> CHEZ.WF_CSR_ADC_CLK_BUSY_OFFSET

        return ['%8s%9s%8s%9s%8s%7s%17s%6s%10s%7s%4s%9s%15s%13s' % (ltoa(FIELD_I2C_ERR)[-1:],ltoa(FIELD_I2C_BUSY)[-1:],ltoa(FIELD_SPI_ERR)[-1:],ltoa(FIELD_SPI_BUSY)[-1:],ltoa(FIELD_CAL_DIS)[-1:],ltoa(FIELD_RUN_ST)[-1:],ltoa(FIELD_EQ_TIME_SAMPLING)[-1:],ltoa(FIELD_ABORT)[-1:],ltoa(FIELD_POST_PROC)[-1:],ltoa(FIELD_SWTRIG)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_WFC_BUSY)[-1:],ltoa(FIELD_POST_PROC_BUSY)[-1:],ltoa(FIELD_ADC_CLK_BUSY)[-1:])]

################################################################################
#
class WF_FALL_LEVEL_HIGH:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_FALL_LEVEL_HIGH):

        FIELD_VAL = (WF_FALL_LEVEL_HIGH & CHEZ.WF_FALL_LEVEL_HIGH_VAL) >> CHEZ.WF_FALL_LEVEL_HIGH_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_FALL_LEVEL_LOW:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_FALL_LEVEL_LOW):

        FIELD_VAL = (WF_FALL_LEVEL_LOW & CHEZ.WF_FALL_LEVEL_LOW_VAL) >> CHEZ.WF_FALL_LEVEL_LOW_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_FALL_LEVEL_MID:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_FALL_LEVEL_MID):

        FIELD_VAL = (WF_FALL_LEVEL_MID & CHEZ.WF_FALL_LEVEL_MID_VAL) >> CHEZ.WF_FALL_LEVEL_MID_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_I2C_CSR:

    @staticmethod
    def description():
        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('BUSY', 'ACT_IDLE', 'SM', 'RD_PTR', 'COL_ERR', 'NAK_ERR', 'NSI_ERR', 'RD_ERR', 'WR_ERR', 'SDA_DLY', 'RST', 'PORT', 'SPEED'),'%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('----', '--------', '---', '------', '-------', '-------', '-------', '------', '------', '-------', '---', '----', '-----')]

    @staticmethod
    def decode(WF_I2C_CSR):

        FIELD_BUSY = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_BUSY) >> CHEZ.WF_I2C_CSR_BUSY_OFFSET
        FIELD_ACT_IDLE = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_ACT_IDLE) >> CHEZ.WF_I2C_CSR_ACT_IDLE_OFFSET
        FIELD_SM = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_SM) >> CHEZ.WF_I2C_CSR_SM_OFFSET
        FIELD_RD_PTR = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_RD_PTR) >> CHEZ.WF_I2C_CSR_RD_PTR_OFFSET
        FIELD_COL_ERR = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_COL_ERR) >> CHEZ.WF_I2C_CSR_COL_ERR_OFFSET
        FIELD_NAK_ERR = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_NAK_ERR) >> CHEZ.WF_I2C_CSR_NAK_ERR_OFFSET
        FIELD_NSI_ERR = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_NSI_ERR) >> CHEZ.WF_I2C_CSR_NSI_ERR_OFFSET
        FIELD_RD_ERR = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_RD_ERR) >> CHEZ.WF_I2C_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_WR_ERR) >> CHEZ.WF_I2C_CSR_WR_ERR_OFFSET
        FIELD_SDA_DLY = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_SDA_DLY) >> CHEZ.WF_I2C_CSR_SDA_DLY_OFFSET
        FIELD_RST = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_RST) >> CHEZ.WF_I2C_CSR_RST_OFFSET
        FIELD_PORT = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_PORT) >> CHEZ.WF_I2C_CSR_PORT_OFFSET
        FIELD_SPEED = (WF_I2C_CSR & CHEZ.WF_I2C_CSR_SPEED) >> CHEZ.WF_I2C_CSR_SPEED_OFFSET

        return ['%5s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_ACT_IDLE)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_COL_ERR)[-1:],ltoa(FIELD_NAK_ERR)[-1:],ltoa(FIELD_NSI_ERR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SDA_DLY)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class WF_I2C_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(WF_I2C_RD):

        FIELD_DAT = (WF_I2C_RD & CHEZ.WF_I2C_RD_DAT) >> CHEZ.WF_I2C_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class WF_I2C_WR:

    @staticmethod
    def description():
        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % ('RD_RST', 'START', 'STOP', 'MODE', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%6s%5s%5s%9s%6s%6s%6s' % ('------', '-----', '----', '----', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(WF_I2C_WR):

        FIELD_RD_RST = (WF_I2C_WR & CHEZ.WF_I2C_WR_RD_RST) >> CHEZ.WF_I2C_WR_RD_RST_OFFSET
        FIELD_START = (WF_I2C_WR & CHEZ.WF_I2C_WR_START) >> CHEZ.WF_I2C_WR_START_OFFSET
        FIELD_STOP = (WF_I2C_WR & CHEZ.WF_I2C_WR_STOP) >> CHEZ.WF_I2C_WR_STOP_OFFSET
        FIELD_MODE = (WF_I2C_WR & CHEZ.WF_I2C_WR_MODE) >> CHEZ.WF_I2C_WR_MODE_OFFSET
        FIELD_SHFT_CNT = (WF_I2C_WR & CHEZ.WF_I2C_WR_SHFT_CNT) >> CHEZ.WF_I2C_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (WF_I2C_WR & CHEZ.WF_I2C_WR_BYTE2) >> CHEZ.WF_I2C_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (WF_I2C_WR & CHEZ.WF_I2C_WR_BYTE1) >> CHEZ.WF_I2C_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (WF_I2C_WR & CHEZ.WF_I2C_WR_BYTE0) >> CHEZ.WF_I2C_WR_BYTE0_OFFSET

        return ['%7s%6s%5s%5s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_START)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class WF_LEVEL_DETECT_SAMP_SZ:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_LEVEL_DETECT_SAMP_SZ):

        FIELD_VAL = (WF_LEVEL_DETECT_SAMP_SZ & CHEZ.WF_LEVEL_DETECT_SAMP_SZ_VAL) >> CHEZ.WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class WF_PINS:

    @staticmethod
    def description():
        return ['%13s%7s' % ('DIFFERENTIAL', 'ENABLE'),'%13s%7s' % ('------------', '------')]

    @staticmethod
    def decode(WF_PINS):

        FIELD_DIFFERENTIAL = (WF_PINS & CHEZ.WF_PINS_DIFFERENTIAL) >> CHEZ.WF_PINS_DIFFERENTIAL_OFFSET
        FIELD_ENABLE = (WF_PINS & CHEZ.WF_PINS_ENABLE) >> CHEZ.WF_PINS_ENABLE_OFFSET

        return ['%13s%7s' % (ltoa(FIELD_DIFFERENTIAL)[-1:],ltoa(FIELD_ENABLE)[-1:])]

################################################################################
#
class WF_POST_PROC_RES:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(WF_POST_PROC_RES):

        FIELD_DATA = (WF_POST_PROC_RES & CHEZ.WF_POST_PROC_RES_DATA) >> CHEZ.WF_POST_PROC_RES_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class WF_POST_PROC_RES_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(WF_POST_PROC_RES_CNT):

        FIELD_DATA = (WF_POST_PROC_RES_CNT & CHEZ.WF_POST_PROC_RES_CNT_DATA) >> CHEZ.WF_POST_PROC_RES_CNT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class WF_POST_PROC_RES_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_POST_PROC_RES_P):

        FIELD_ADR = (WF_POST_PROC_RES_P & CHEZ.WF_POST_PROC_RES_P_ADR) >> CHEZ.WF_POST_PROC_RES_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class WF_POST_PROC_SAMP_SZ:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_POST_PROC_SAMP_SZ):

        FIELD_VAL = (WF_POST_PROC_SAMP_SZ & CHEZ.WF_POST_PROC_SAMP_SZ_VAL) >> CHEZ.WF_POST_PROC_SAMP_SZ_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_POST_PROC_SRCH_RES:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(WF_POST_PROC_SRCH_RES):

        FIELD_DATA = (WF_POST_PROC_SRCH_RES & CHEZ.WF_POST_PROC_SRCH_RES_DATA) >> CHEZ.WF_POST_PROC_SRCH_RES_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class WF_POST_PROC_SRCH_RES_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_POST_PROC_SRCH_RES_P):

        FIELD_ADR = (WF_POST_PROC_SRCH_RES_P & CHEZ.WF_POST_PROC_SRCH_RES_P_ADR) >> CHEZ.WF_POST_PROC_SRCH_RES_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class WF_RISE_LEVEL_HIGH:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_RISE_LEVEL_HIGH):

        FIELD_VAL = (WF_RISE_LEVEL_HIGH & CHEZ.WF_RISE_LEVEL_HIGH_VAL) >> CHEZ.WF_RISE_LEVEL_HIGH_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_RISE_LEVEL_LOW:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_RISE_LEVEL_LOW):

        FIELD_VAL = (WF_RISE_LEVEL_LOW & CHEZ.WF_RISE_LEVEL_LOW_VAL) >> CHEZ.WF_RISE_LEVEL_LOW_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_RISE_LEVEL_MID:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_RISE_LEVEL_MID):

        FIELD_VAL = (WF_RISE_LEVEL_MID & CHEZ.WF_RISE_LEVEL_MID_VAL) >> CHEZ.WF_RISE_LEVEL_MID_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_SAMP_CNT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_SAMP_CNT):

        FIELD_VAL = (WF_SAMP_CNT & CHEZ.WF_SAMP_CNT_VAL) >> CHEZ.WF_SAMP_CNT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_SAMP_MEM:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(WF_SAMP_MEM):

        FIELD_UNF_OVF = (WF_SAMP_MEM & CHEZ.WF_SAMP_MEM_UNF_OVF) >> CHEZ.WF_SAMP_MEM_UNF_OVF_OFFSET
        FIELD_VAL = (WF_SAMP_MEM & CHEZ.WF_SAMP_MEM_VAL) >> CHEZ.WF_SAMP_MEM_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_SAMP_MEM_DMA:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(WF_SAMP_MEM_DMA):

        FIELD_UNF_OVF = (WF_SAMP_MEM_DMA & CHEZ.WF_SAMP_MEM_DMA_UNF_OVF) >> CHEZ.WF_SAMP_MEM_DMA_UNF_OVF_OFFSET
        FIELD_VAL = (WF_SAMP_MEM_DMA & CHEZ.WF_SAMP_MEM_DMA_VAL) >> CHEZ.WF_SAMP_MEM_DMA_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_SAMP_MEM_DMA_CHANS:

    @staticmethod
    def description():
        return ['%7s' % ('ENABLE',),'%7s' % ('------',)]

    @staticmethod
    def decode(WF_SAMP_MEM_DMA_CHANS):

        FIELD_ENABLE = (WF_SAMP_MEM_DMA_CHANS & CHEZ.WF_SAMP_MEM_DMA_CHANS_ENABLE) >> CHEZ.WF_SAMP_MEM_DMA_CHANS_ENABLE_OFFSET

        return ['%7s' % (ltoa(FIELD_ENABLE)[-1:])]

################################################################################
#
class WF_SAMP_MEM_DMA_P:

    @staticmethod
    def description():
        return ['%6s' % ('ADR',),'%6s' % ('-----',)]

    @staticmethod
    def decode(WF_SAMP_MEM_DMA_P):

        FIELD_ADR = (WF_SAMP_MEM_DMA_P & CHEZ.WF_SAMP_MEM_DMA_P_ADR) >> CHEZ.WF_SAMP_MEM_DMA_P_ADR_OFFSET

        return ['%6s' % (ltoa(FIELD_ADR)[-5:])]

################################################################################
#
class WF_SAMP_MEM_DMA_RDSIZE:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_SAMP_MEM_DMA_RDSIZE):

        FIELD_VAL = (WF_SAMP_MEM_DMA_RDSIZE & CHEZ.WF_SAMP_MEM_DMA_RDSIZE_VAL) >> CHEZ.WF_SAMP_MEM_DMA_RDSIZE_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_SAMP_MEM_DMA_STADR:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_SAMP_MEM_DMA_STADR):

        FIELD_VAL = (WF_SAMP_MEM_DMA_STADR & CHEZ.WF_SAMP_MEM_DMA_STADR_VAL) >> CHEZ.WF_SAMP_MEM_DMA_STADR_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_SAMP_MEM_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_SAMP_MEM_P):

        FIELD_ADR = (WF_SAMP_MEM_P & CHEZ.WF_SAMP_MEM_P_ADR) >> CHEZ.WF_SAMP_MEM_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class WF_SAMP_SKIP_SZ:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_SAMP_SKIP_SZ):

        FIELD_VAL = (WF_SAMP_SKIP_SZ & CHEZ.WF_SAMP_SKIP_SZ_VAL) >> CHEZ.WF_SAMP_SKIP_SZ_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class WF_SAMP_SZ:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_SAMP_SZ):

        FIELD_VAL = (WF_SAMP_SZ & CHEZ.WF_SAMP_SZ_VAL) >> CHEZ.WF_SAMP_SZ_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_SPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'SFL_SEL', 'MODE', 'GLBL_OE', 'PORT', 'HALF_SPEED', 'SPEED'),'%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % ('----', '---', '------', '------', '------', '-------', '----', '-------', '----', '----------', '-----')]

    @staticmethod
    def decode(WF_SPI_CSR):

        FIELD_BUSY = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_BUSY) >> CHEZ.WF_SPI_CSR_BUSY_OFFSET
        FIELD_SM = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_SM) >> CHEZ.WF_SPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_RD_PTR) >> CHEZ.WF_SPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_RD_ERR) >> CHEZ.WF_SPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_WR_ERR) >> CHEZ.WF_SPI_CSR_WR_ERR_OFFSET
        FIELD_SFL_SEL = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_SFL_SEL) >> CHEZ.WF_SPI_CSR_SFL_SEL_OFFSET
        FIELD_MODE = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_MODE) >> CHEZ.WF_SPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_GLBL_OE) >> CHEZ.WF_SPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_PORT) >> CHEZ.WF_SPI_CSR_PORT_OFFSET
        FIELD_HALF_SPEED = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_HALF_SPEED) >> CHEZ.WF_SPI_CSR_HALF_SPEED_OFFSET
        FIELD_SPEED = (WF_SPI_CSR & CHEZ.WF_SPI_CSR_SPEED) >> CHEZ.WF_SPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%8s%5s%8s%5s%11s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SFL_SEL)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_HALF_SPEED)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class WF_SPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(WF_SPI_RD):

        FIELD_DAT = (WF_SPI_RD & CHEZ.WF_SPI_RD_DAT) >> CHEZ.WF_SPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class WF_SPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(WF_SPI_WR):

        FIELD_RD_RST = (WF_SPI_WR & CHEZ.WF_SPI_WR_RD_RST) >> CHEZ.WF_SPI_WR_RD_RST_OFFSET
        FIELD_CS = (WF_SPI_WR & CHEZ.WF_SPI_WR_CS) >> CHEZ.WF_SPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (WF_SPI_WR & CHEZ.WF_SPI_WR_SHFT_CNT) >> CHEZ.WF_SPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (WF_SPI_WR & CHEZ.WF_SPI_WR_BYTE2) >> CHEZ.WF_SPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (WF_SPI_WR & CHEZ.WF_SPI_WR_BYTE1) >> CHEZ.WF_SPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (WF_SPI_WR & CHEZ.WF_SPI_WR_BYTE0) >> CHEZ.WF_SPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class WF_TREF_H2L_RESULT:

    @staticmethod
    def description():
        return ['%6s%17s%7s' % ('VALID', 'EQ_TIME_SAMPLING', 'VAL'),'%6s%17s%7s' % ('-----', '----------------', '------')]

    @staticmethod
    def decode(WF_TREF_H2L_RESULT):

        FIELD_VALID = (WF_TREF_H2L_RESULT & CHEZ.WF_TREF_H2L_RESULT_VALID) >> CHEZ.WF_TREF_H2L_RESULT_VALID_OFFSET
        FIELD_EQ_TIME_SAMPLING = (WF_TREF_H2L_RESULT & CHEZ.WF_TREF_H2L_RESULT_EQ_TIME_SAMPLING) >> CHEZ.WF_TREF_H2L_RESULT_EQ_TIME_SAMPLING_OFFSET
        FIELD_VAL = (WF_TREF_H2L_RESULT & CHEZ.WF_TREF_H2L_RESULT_VAL) >> CHEZ.WF_TREF_H2L_RESULT_VAL_OFFSET

        return ['%6s%17s%7s' % (ltoa(FIELD_VALID)[-1:],ltoa(FIELD_EQ_TIME_SAMPLING)[-1:],ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class WF_TREF_L2H_RESULT:

    @staticmethod
    def description():
        return ['%6s%17s%7s' % ('VALID', 'EQ_TIME_SAMPLING', 'VAL'),'%6s%17s%7s' % ('-----', '----------------', '------')]

    @staticmethod
    def decode(WF_TREF_L2H_RESULT):

        FIELD_VALID = (WF_TREF_L2H_RESULT & CHEZ.WF_TREF_L2H_RESULT_VALID) >> CHEZ.WF_TREF_L2H_RESULT_VALID_OFFSET
        FIELD_EQ_TIME_SAMPLING = (WF_TREF_L2H_RESULT & CHEZ.WF_TREF_L2H_RESULT_EQ_TIME_SAMPLING) >> CHEZ.WF_TREF_L2H_RESULT_EQ_TIME_SAMPLING_OFFSET
        FIELD_VAL = (WF_TREF_L2H_RESULT & CHEZ.WF_TREF_L2H_RESULT_VAL) >> CHEZ.WF_TREF_L2H_RESULT_VAL_OFFSET

        return ['%6s%17s%7s' % (ltoa(FIELD_VALID)[-1:],ltoa(FIELD_EQ_TIME_SAMPLING)[-1:],ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class WF_TREF_SAMP_CNT_BANK_A:

    @staticmethod
    def description():
        return ['%17s%8s%5s' % ('EQ_TIME_SAMPLING', 'SKIP_SZ', 'VAL'),'%17s%8s%5s' % ('----------------', '-------', '----')]

    @staticmethod
    def decode(WF_TREF_SAMP_CNT_BANK_A):

        FIELD_EQ_TIME_SAMPLING = (WF_TREF_SAMP_CNT_BANK_A & CHEZ.WF_TREF_SAMP_CNT_BANK_A_EQ_TIME_SAMPLING) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_EQ_TIME_SAMPLING_OFFSET
        FIELD_SKIP_SZ = (WF_TREF_SAMP_CNT_BANK_A & CHEZ.WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ_OFFSET
        FIELD_VAL = (WF_TREF_SAMP_CNT_BANK_A & CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET

        return ['%17s%8s%5s' % (ltoa(FIELD_EQ_TIME_SAMPLING)[-1:],ltoa(FIELD_SKIP_SZ)[-2:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_TREF_SAMP_CNT_BANK_B:

    @staticmethod
    def description():
        return ['%17s%8s%5s' % ('EQ_TIME_SAMPLING', 'SKIP_SZ', 'VAL'),'%17s%8s%5s' % ('----------------', '-------', '----')]

    @staticmethod
    def decode(WF_TREF_SAMP_CNT_BANK_B):

        FIELD_EQ_TIME_SAMPLING = (WF_TREF_SAMP_CNT_BANK_B & CHEZ.WF_TREF_SAMP_CNT_BANK_B_EQ_TIME_SAMPLING) >> CHEZ.WF_TREF_SAMP_CNT_BANK_B_EQ_TIME_SAMPLING_OFFSET
        FIELD_SKIP_SZ = (WF_TREF_SAMP_CNT_BANK_B & CHEZ.WF_TREF_SAMP_CNT_BANK_B_SKIP_SZ) >> CHEZ.WF_TREF_SAMP_CNT_BANK_B_SKIP_SZ_OFFSET
        FIELD_VAL = (WF_TREF_SAMP_CNT_BANK_B & CHEZ.WF_TREF_SAMP_CNT_BANK_B_VAL) >> CHEZ.WF_TREF_SAMP_CNT_BANK_B_VAL_OFFSET

        return ['%17s%8s%5s' % (ltoa(FIELD_EQ_TIME_SAMPLING)[-1:],ltoa(FIELD_SKIP_SZ)[-2:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_TREF_SAMP_MEM:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_TREF_SAMP_MEM):

        FIELD_VAL = (WF_TREF_SAMP_MEM & CHEZ.WF_TREF_SAMP_MEM_VAL) >> CHEZ.WF_TREF_SAMP_MEM_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_TREF_SAMP_MEM_P:

    @staticmethod
    def description():
        return ['%12s%5s' % ('BANK_SELECT', 'ADR'),'%12s%5s' % ('-----------', '----')]

    @staticmethod
    def decode(WF_TREF_SAMP_MEM_P):

        FIELD_BANK_SELECT = (WF_TREF_SAMP_MEM_P & CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT) >> CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT_OFFSET
        FIELD_ADR = (WF_TREF_SAMP_MEM_P & CHEZ.WF_TREF_SAMP_MEM_P_ADR) >> CHEZ.WF_TREF_SAMP_MEM_P_ADR_OFFSET

        return ['%12s%5s' % (ltoa(FIELD_BANK_SELECT)[-1:],ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class WF_TRIG_DELAY:

    @staticmethod
    def description():
        return ['%5s%5s' % ('BUSY', 'VAL'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(WF_TRIG_DELAY):

        FIELD_BUSY = (WF_TRIG_DELAY & CHEZ.WF_TRIG_DELAY_BUSY) >> CHEZ.WF_TRIG_DELAY_BUSY_OFFSET
        FIELD_VAL = (WF_TRIG_DELAY & CHEZ.WF_TRIG_DELAY_VAL) >> CHEZ.WF_TRIG_DELAY_VAL_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_VCAL_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_VCAL_GAIN):

        FIELD_VAL = (WF_VCAL_GAIN & CHEZ.WF_VCAL_GAIN_VAL) >> CHEZ.WF_VCAL_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_VCAL_GAIN_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_VCAL_GAIN_P):

        FIELD_ADR = (WF_VCAL_GAIN_P & CHEZ.WF_VCAL_GAIN_P_ADR) >> CHEZ.WF_VCAL_GAIN_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class WF_VCAL_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WF_VCAL_OFFSET):

        FIELD_VAL = (WF_VCAL_OFFSET & CHEZ.WF_VCAL_OFFSET_VAL) >> CHEZ.WF_VCAL_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WF_VCAL_OFFSET_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(WF_VCAL_OFFSET_P):

        FIELD_ADR = (WF_VCAL_OFFSET_P & CHEZ.WF_VCAL_OFFSET_P_ADR) >> CHEZ.WF_VCAL_OFFSET_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

#################################################################################
registry['decoders']['generic']['BD_CMD_CUR_ADR']            = BD_CMD_CUR_ADR.description, BD_CMD_CUR_ADR.decode
registry['decoders']['generic']['BD_CMD_MEM']                = BD_CMD_MEM.description, BD_CMD_MEM.decode
registry['decoders']['generic']['BD_CMD_MEM_P']              = BD_CMD_MEM_P.description, BD_CMD_MEM_P.decode
registry['decoders']['generic']['BD_CMD_STOP_ADR']           = BD_CMD_STOP_ADR.description, BD_CMD_STOP_ADR.decode
registry['decoders']['generic']['BD_CMD_STRT_ADR']           = BD_CMD_STRT_ADR.description, BD_CMD_STRT_ADR.decode
registry['decoders']['generic']['BD_CSR']                    = BD_CSR.description, BD_CSR.decode
registry['decoders']['generic']['BD_DAC_COR']                = BD_DAC_COR.description, BD_DAC_COR.decode
registry['decoders']['generic']['BD_DAC_MIRROR']             = BD_DAC_MIRROR.description, BD_DAC_MIRROR.decode
registry['decoders']['generic']['BD_DAC_REF']                = BD_DAC_REF.description, BD_DAC_REF.decode
registry['decoders']['generic']['BD_DAC_REF_PRIME']          = BD_DAC_REF_PRIME.description, BD_DAC_REF_PRIME.decode
registry['decoders']['generic']['BD_DAC_STIME']              = BD_DAC_STIME.description, BD_DAC_STIME.decode
registry['decoders']['generic']['BD_DCAL']                   = BD_DCAL.description, BD_DCAL.decode
registry['decoders']['generic']['BD_DCAL_P']                 = BD_DCAL_P.description, BD_DCAL_P.decode
registry['decoders']['generic']['BD_HIST_MEM']               = BD_HIST_MEM.description, BD_HIST_MEM.decode
registry['decoders']['generic']['BD_HIST_MEM_CNT']           = BD_HIST_MEM_CNT.description, BD_HIST_MEM_CNT.decode
registry['decoders']['generic']['BD_HIST_MEM_DMA']           = BD_HIST_MEM_DMA.description, BD_HIST_MEM_DMA.decode
registry['decoders']['generic']['BD_HIST_MEM_DMA_CHANS']     = BD_HIST_MEM_DMA_CHANS.description, BD_HIST_MEM_DMA_CHANS.decode
registry['decoders']['generic']['BD_HIST_MEM_DMA_P']         = BD_HIST_MEM_DMA_P.description, BD_HIST_MEM_DMA_P.decode
registry['decoders']['generic']['BD_HIST_MEM_DMA_RDSIZE']    = BD_HIST_MEM_DMA_RDSIZE.description, BD_HIST_MEM_DMA_RDSIZE.decode
registry['decoders']['generic']['BD_HIST_MEM_DMA_STADR']     = BD_HIST_MEM_DMA_STADR.description, BD_HIST_MEM_DMA_STADR.decode
registry['decoders']['generic']['BD_HIST_MEM_P']             = BD_HIST_MEM_P.description, BD_HIST_MEM_P.decode
registry['decoders']['generic']['BD_ICAL']                   = BD_ICAL.description, BD_ICAL.decode
registry['decoders']['generic']['BD_ICAL_P']                 = BD_ICAL_P.description, BD_ICAL_P.decode
registry['decoders']['generic']['BD_IPEAK_FV']               = BD_IPEAK_FV.description, BD_IPEAK_FV.decode
registry['decoders']['generic']['BD_IPEAK_MI']               = BD_IPEAK_MI.description, BD_IPEAK_MI.decode
registry['decoders']['generic']['BD_IPEAK_TI']               = BD_IPEAK_TI.description, BD_IPEAK_TI.decode
registry['decoders']['generic']['BD_OVERI_FV']               = BD_OVERI_FV.description, BD_OVERI_FV.decode
registry['decoders']['generic']['BD_OVERI_MI']               = BD_OVERI_MI.description, BD_OVERI_MI.decode
registry['decoders']['generic']['BD_OVERI_TI']               = BD_OVERI_TI.description, BD_OVERI_TI.decode
registry['decoders']['generic']['BD_PINS']                   = BD_PINS.description, BD_PINS.decode
registry['decoders']['generic']['BD_RAIL_PWR_SW_TIME']       = BD_RAIL_PWR_SW_TIME.description, BD_RAIL_PWR_SW_TIME.decode
registry['decoders']['generic']['BD_SAMP_ACC']               = BD_SAMP_ACC.description, BD_SAMP_ACC.decode
registry['decoders']['generic']['BD_SAMP_CNT']               = BD_SAMP_CNT.description, BD_SAMP_CNT.decode
registry['decoders']['generic']['BD_SAMP_INT']               = BD_SAMP_INT.description, BD_SAMP_INT.decode
registry['decoders']['generic']['BD_SAMP_MEM']               = BD_SAMP_MEM.description, BD_SAMP_MEM.decode
registry['decoders']['generic']['BD_SAMP_MEM_DMA']           = BD_SAMP_MEM_DMA.description, BD_SAMP_MEM_DMA.decode
registry['decoders']['generic']['BD_SAMP_MEM_DMA_CHANS']     = BD_SAMP_MEM_DMA_CHANS.description, BD_SAMP_MEM_DMA_CHANS.decode
registry['decoders']['generic']['BD_SAMP_MEM_DMA_P']         = BD_SAMP_MEM_DMA_P.description, BD_SAMP_MEM_DMA_P.decode
registry['decoders']['generic']['BD_SAMP_MEM_DMA_RDSIZE']    = BD_SAMP_MEM_DMA_RDSIZE.description, BD_SAMP_MEM_DMA_RDSIZE.decode
registry['decoders']['generic']['BD_SAMP_MEM_DMA_STADR']     = BD_SAMP_MEM_DMA_STADR.description, BD_SAMP_MEM_DMA_STADR.decode
registry['decoders']['generic']['BD_SAMP_MEM_P']             = BD_SAMP_MEM_P.description, BD_SAMP_MEM_P.decode
registry['decoders']['generic']['BD_SAMP_SIZE']              = BD_SAMP_SIZE.description, BD_SAMP_SIZE.decode
registry['decoders']['generic']['DBG_BD_ADC_SAMP']           = DBG_BD_ADC_SAMP.description, DBG_BD_ADC_SAMP.decode
registry['decoders']['generic']['DBG_BD_IUNCAL']             = DBG_BD_IUNCAL.description, DBG_BD_IUNCAL.decode
registry['decoders']['generic']['DBG_BD_SHARED_BUS']         = DBG_BD_SHARED_BUS.description, DBG_BD_SHARED_BUS.decode
registry['decoders']['generic']['DBG_CALSW_STATE']           = DBG_CALSW_STATE.description, DBG_CALSW_STATE.decode
registry['decoders']['generic']['DBG_CHSW_STATE']            = DBG_CHSW_STATE.description, DBG_CHSW_STATE.decode
registry['decoders']['generic']['DBG_DACRDAT']               = DBG_DACRDAT.description, DBG_DACRDAT.decode
registry['decoders']['generic']['DBG_DACSPI']                = DBG_DACSPI.description, DBG_DACSPI.decode
registry['decoders']['generic']['DBG_LDR_CURRENT_DRIVE_LVL'] = DBG_LDR_CURRENT_DRIVE_LVL.description, DBG_LDR_CURRENT_DRIVE_LVL.decode
registry['decoders']['generic']['DBG_LDR_CURRENT_RX_LVL']    = DBG_LDR_CURRENT_RX_LVL.description, DBG_LDR_CURRENT_RX_LVL.decode
registry['decoders']['generic']['DBG_LDR_DAC_HI_COR']        = DBG_LDR_DAC_HI_COR.description, DBG_LDR_DAC_HI_COR.decode
registry['decoders']['generic']['DBG_LDR_DAC_HI_MIRROR']     = DBG_LDR_DAC_HI_MIRROR.description, DBG_LDR_DAC_HI_MIRROR.decode
registry['decoders']['generic']['DBG_LDR_DAC_LO_COR']        = DBG_LDR_DAC_LO_COR.description, DBG_LDR_DAC_LO_COR.decode
registry['decoders']['generic']['DBG_LDR_DAC_LO_MIRROR']     = DBG_LDR_DAC_LO_MIRROR.description, DBG_LDR_DAC_LO_MIRROR.decode
registry['decoders']['generic']['DBG_LDR_DAC_RD']            = DBG_LDR_DAC_RD.description, DBG_LDR_DAC_RD.decode
registry['decoders']['generic']['DBG_LDR_DAC_WR']            = DBG_LDR_DAC_WR.description, DBG_LDR_DAC_WR.decode
registry['decoders']['generic']['DBG_LDR_RX_HI_THRESHOLD']   = DBG_LDR_RX_HI_THRESHOLD.description, DBG_LDR_RX_HI_THRESHOLD.decode
registry['decoders']['generic']['DBG_LDR_RX_LO_THRESHOLD']   = DBG_LDR_RX_LO_THRESHOLD.description, DBG_LDR_RX_LO_THRESHOLD.decode
registry['decoders']['generic']['DBG_LDR_SET_DRIVE_LVL']     = DBG_LDR_SET_DRIVE_LVL.description, DBG_LDR_SET_DRIVE_LVL.decode
registry['decoders']['generic']['DBG_TD_DAC_COR']            = DBG_TD_DAC_COR.description, DBG_TD_DAC_COR.decode
registry['decoders']['generic']['DBG_TD_DAC_MIRROR']         = DBG_TD_DAC_MIRROR.description, DBG_TD_DAC_MIRROR.decode
registry['decoders']['generic']['DBG_TD_DAC_RD']             = DBG_TD_DAC_RD.description, DBG_TD_DAC_RD.decode
registry['decoders']['generic']['DBG_TD_DAC_WR']             = DBG_TD_DAC_WR.description, DBG_TD_DAC_WR.decode
registry['decoders']['generic']['DBG_WF_ADC_CLK_PHASE']      = DBG_WF_ADC_CLK_PHASE.description, DBG_WF_ADC_CLK_PHASE.decode
registry['decoders']['generic']['DBG_WF_SAMP_CAL']           = DBG_WF_SAMP_CAL.description, DBG_WF_SAMP_CAL.decode
registry['decoders']['generic']['DBG_WF_SAMP_UNCAL']         = DBG_WF_SAMP_UNCAL.description, DBG_WF_SAMP_UNCAL.decode
registry['decoders']['generic']['DBG_WF_TREF_BANK_A']        = DBG_WF_TREF_BANK_A.description, DBG_WF_TREF_BANK_A.decode
registry['decoders']['generic']['DBG_WF_TREF_BANK_B']        = DBG_WF_TREF_BANK_B.description, DBG_WF_TREF_BANK_B.decode
registry['decoders']['generic']['DMA_CPUL']                  = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']                  = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']                   = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DSQ_BASE']                  = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']                   = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']                  = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']                   = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']                 = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']                 = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']               = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']                  = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['EVDSQ']                     = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVGEN']                     = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']                     = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']                    = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']                    = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['FPGA_DIAG']                 = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']                  = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['GPIO']                      = GPIO.description, GPIO.decode
registry['decoders']['generic']['I2C_CSR']                   = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']                    = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']                    = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['ILA_CSR']                   = ILA_CSR.description, ILA_CSR.decode
registry['decoders']['generic']['ILA_DAT']                   = ILA_DAT.description, ILA_DAT.decode
registry['decoders']['generic']['ILA_DAT_P']                 = ILA_DAT_P.description, ILA_DAT_P.decode
registry['decoders']['generic']['ILA_TRG_HO']                = ILA_TRG_HO.description, ILA_TRG_HO.decode
registry['decoders']['generic']['ILA_TRG_LOC']               = ILA_TRG_LOC.description, ILA_TRG_LOC.decode
registry['decoders']['generic']['ILA_TRG_MSK']               = ILA_TRG_MSK.description, ILA_TRG_MSK.decode
registry['decoders']['generic']['ILA_TRG_VAL']               = ILA_TRG_VAL.description, ILA_TRG_VAL.decode
registry['decoders']['generic']['ITRG_CSR']                  = ITRG_CSR.description, ITRG_CSR.decode
registry['decoders']['generic']['ITRG_CSR_P']                = ITRG_CSR_P.description, ITRG_CSR_P.decode
registry['decoders']['generic']['JTAG_CSR']                  = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']                  = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']                  = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']                   = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['LDR_CSR']                   = LDR_CSR.description, LDR_CSR.decode
registry['decoders']['generic']['LDR_DAC_DRIVE_LVL_HI']      = LDR_DAC_DRIVE_LVL_HI.description, LDR_DAC_DRIVE_LVL_HI.decode
registry['decoders']['generic']['LDR_DAC_DRIVE_LVL_LO']      = LDR_DAC_DRIVE_LVL_LO.description, LDR_DAC_DRIVE_LVL_LO.decode
registry['decoders']['generic']['LDR_DCAL']                  = LDR_DCAL.description, LDR_DCAL.decode
registry['decoders']['generic']['LDR_DCAL_P']                = LDR_DCAL_P.description, LDR_DCAL_P.decode
registry['decoders']['generic']['LDR_DRIVE_CSR']             = LDR_DRIVE_CSR.description, LDR_DRIVE_CSR.decode
registry['decoders']['generic']['LDR_DRIVE_MIN_PULSE_WIDTH'] = LDR_DRIVE_MIN_PULSE_WIDTH.description, LDR_DRIVE_MIN_PULSE_WIDTH.decode
registry['decoders']['generic']['LDR_RECEIVE_CSR']           = LDR_RECEIVE_CSR.description, LDR_RECEIVE_CSR.decode
registry['decoders']['generic']['LDR_RX_VBUS_CENTER']        = LDR_RX_VBUS_CENTER.description, LDR_RX_VBUS_CENTER.decode
registry['decoders']['generic']['LDR_RX_VHYS']               = LDR_RX_VHYS.description, LDR_RX_VHYS.decode
registry['decoders']['generic']['RSRC_MSK']                  = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']                = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['SBSLV_REV']                 = SBSLV_REV.description, SBSLV_REV.decode
registry['decoders']['generic']['SBUS_CTL']                  = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']                 = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']                = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']                 = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG_DIAG']                  = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']                  = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']                 = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']                 = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']                 = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SPI_CSR']                   = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']                    = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']                = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']                    = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['STATUS']                    = STATUS.description, STATUS.decode
registry['decoders']['generic']['STP_CSR']                   = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']                 = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']               = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['SW_CAN_RCLOAD']             = SW_CAN_RCLOAD.description, SW_CAN_RCLOAD.decode
registry['decoders']['generic']['SW_CLAMP_CTRL']             = SW_CLAMP_CTRL.description, SW_CLAMP_CTRL.decode
registry['decoders']['generic']['SW_DUT_CONNECT']            = SW_DUT_CONNECT.description, SW_DUT_CONNECT.decode
registry['decoders']['generic']['SW_LIN_RCLOAD']             = SW_LIN_RCLOAD.description, SW_LIN_RCLOAD.decode
registry['decoders']['generic']['SW_SETTLE_TIME']            = SW_SETTLE_TIME.description, SW_SETTLE_TIME.decode
registry['decoders']['generic']['SW_SETTLE_TIME_P']          = SW_SETTLE_TIME_P.description, SW_SETTLE_TIME_P.decode
registry['decoders']['generic']['TAGDELAY']                  = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TD_CSR']                    = TD_CSR.description, TD_CSR.decode
registry['decoders']['generic']['TD_DAC_REF']                = TD_DAC_REF.description, TD_DAC_REF.decode
registry['decoders']['generic']['TD_DAC_STIME']              = TD_DAC_STIME.description, TD_DAC_STIME.decode
registry['decoders']['generic']['TD_TRANSIENT']              = TD_TRANSIENT.description, TD_TRANSIENT.decode
registry['decoders']['generic']['TD_VCAL_GAIN']              = TD_VCAL_GAIN.description, TD_VCAL_GAIN.decode
registry['decoders']['generic']['TD_VCAL_OFFSET']            = TD_VCAL_OFFSET.description, TD_VCAL_OFFSET.decode
registry['decoders']['generic']['WF_ADC_CLK_ALIGN_A']        = WF_ADC_CLK_ALIGN_A.description, WF_ADC_CLK_ALIGN_A.decode
registry['decoders']['generic']['WF_ADC_CLK_ALIGN_B']        = WF_ADC_CLK_ALIGN_B.description, WF_ADC_CLK_ALIGN_B.decode
registry['decoders']['generic']['WF_ADC_FRAME_ALIGN_A']      = WF_ADC_FRAME_ALIGN_A.description, WF_ADC_FRAME_ALIGN_A.decode
registry['decoders']['generic']['WF_ADC_FRAME_ALIGN_B']      = WF_ADC_FRAME_ALIGN_B.description, WF_ADC_FRAME_ALIGN_B.decode
registry['decoders']['generic']['WF_ADC_TRAIN_A']            = WF_ADC_TRAIN_A.description, WF_ADC_TRAIN_A.decode
registry['decoders']['generic']['WF_ADC_TRAIN_B']            = WF_ADC_TRAIN_B.description, WF_ADC_TRAIN_B.decode
registry['decoders']['generic']['WF_CSR']                    = WF_CSR.description, WF_CSR.decode
registry['decoders']['generic']['WF_FALL_LEVEL_HIGH']        = WF_FALL_LEVEL_HIGH.description, WF_FALL_LEVEL_HIGH.decode
registry['decoders']['generic']['WF_FALL_LEVEL_LOW']         = WF_FALL_LEVEL_LOW.description, WF_FALL_LEVEL_LOW.decode
registry['decoders']['generic']['WF_FALL_LEVEL_MID']         = WF_FALL_LEVEL_MID.description, WF_FALL_LEVEL_MID.decode
registry['decoders']['generic']['WF_I2C_CSR']                = WF_I2C_CSR.description, WF_I2C_CSR.decode
registry['decoders']['generic']['WF_I2C_RD']                 = WF_I2C_RD.description, WF_I2C_RD.decode
registry['decoders']['generic']['WF_I2C_WR']                 = WF_I2C_WR.description, WF_I2C_WR.decode
registry['decoders']['generic']['WF_LEVEL_DETECT_SAMP_SZ']   = WF_LEVEL_DETECT_SAMP_SZ.description, WF_LEVEL_DETECT_SAMP_SZ.decode
registry['decoders']['generic']['WF_PINS']                   = WF_PINS.description, WF_PINS.decode
registry['decoders']['generic']['WF_POST_PROC_RES']          = WF_POST_PROC_RES.description, WF_POST_PROC_RES.decode
registry['decoders']['generic']['WF_POST_PROC_RES_CNT']      = WF_POST_PROC_RES_CNT.description, WF_POST_PROC_RES_CNT.decode
registry['decoders']['generic']['WF_POST_PROC_RES_P']        = WF_POST_PROC_RES_P.description, WF_POST_PROC_RES_P.decode
registry['decoders']['generic']['WF_POST_PROC_SAMP_SZ']      = WF_POST_PROC_SAMP_SZ.description, WF_POST_PROC_SAMP_SZ.decode
registry['decoders']['generic']['WF_POST_PROC_SRCH_RES']     = WF_POST_PROC_SRCH_RES.description, WF_POST_PROC_SRCH_RES.decode
registry['decoders']['generic']['WF_POST_PROC_SRCH_RES_P']   = WF_POST_PROC_SRCH_RES_P.description, WF_POST_PROC_SRCH_RES_P.decode
registry['decoders']['generic']['WF_RISE_LEVEL_HIGH']        = WF_RISE_LEVEL_HIGH.description, WF_RISE_LEVEL_HIGH.decode
registry['decoders']['generic']['WF_RISE_LEVEL_LOW']         = WF_RISE_LEVEL_LOW.description, WF_RISE_LEVEL_LOW.decode
registry['decoders']['generic']['WF_RISE_LEVEL_MID']         = WF_RISE_LEVEL_MID.description, WF_RISE_LEVEL_MID.decode
registry['decoders']['generic']['WF_SAMP_CNT']               = WF_SAMP_CNT.description, WF_SAMP_CNT.decode
registry['decoders']['generic']['WF_SAMP_MEM']               = WF_SAMP_MEM.description, WF_SAMP_MEM.decode
registry['decoders']['generic']['WF_SAMP_MEM_DMA']           = WF_SAMP_MEM_DMA.description, WF_SAMP_MEM_DMA.decode
registry['decoders']['generic']['WF_SAMP_MEM_DMA_CHANS']     = WF_SAMP_MEM_DMA_CHANS.description, WF_SAMP_MEM_DMA_CHANS.decode
registry['decoders']['generic']['WF_SAMP_MEM_DMA_P']         = WF_SAMP_MEM_DMA_P.description, WF_SAMP_MEM_DMA_P.decode
registry['decoders']['generic']['WF_SAMP_MEM_DMA_RDSIZE']    = WF_SAMP_MEM_DMA_RDSIZE.description, WF_SAMP_MEM_DMA_RDSIZE.decode
registry['decoders']['generic']['WF_SAMP_MEM_DMA_STADR']     = WF_SAMP_MEM_DMA_STADR.description, WF_SAMP_MEM_DMA_STADR.decode
registry['decoders']['generic']['WF_SAMP_MEM_P']             = WF_SAMP_MEM_P.description, WF_SAMP_MEM_P.decode
registry['decoders']['generic']['WF_SAMP_SKIP_SZ']           = WF_SAMP_SKIP_SZ.description, WF_SAMP_SKIP_SZ.decode
registry['decoders']['generic']['WF_SAMP_SZ']                = WF_SAMP_SZ.description, WF_SAMP_SZ.decode
registry['decoders']['generic']['WF_SPI_CSR']                = WF_SPI_CSR.description, WF_SPI_CSR.decode
registry['decoders']['generic']['WF_SPI_RD']                 = WF_SPI_RD.description, WF_SPI_RD.decode
registry['decoders']['generic']['WF_SPI_WR']                 = WF_SPI_WR.description, WF_SPI_WR.decode
registry['decoders']['generic']['WF_TREF_H2L_RESULT']        = WF_TREF_H2L_RESULT.description, WF_TREF_H2L_RESULT.decode
registry['decoders']['generic']['WF_TREF_L2H_RESULT']        = WF_TREF_L2H_RESULT.description, WF_TREF_L2H_RESULT.decode
registry['decoders']['generic']['WF_TREF_SAMP_CNT_BANK_A']   = WF_TREF_SAMP_CNT_BANK_A.description, WF_TREF_SAMP_CNT_BANK_A.decode
registry['decoders']['generic']['WF_TREF_SAMP_CNT_BANK_B']   = WF_TREF_SAMP_CNT_BANK_B.description, WF_TREF_SAMP_CNT_BANK_B.decode
registry['decoders']['generic']['WF_TREF_SAMP_MEM']          = WF_TREF_SAMP_MEM.description, WF_TREF_SAMP_MEM.decode
registry['decoders']['generic']['WF_TREF_SAMP_MEM_P']        = WF_TREF_SAMP_MEM_P.description, WF_TREF_SAMP_MEM_P.decode
registry['decoders']['generic']['WF_TRIG_DELAY']             = WF_TRIG_DELAY.description, WF_TRIG_DELAY.decode
registry['decoders']['generic']['WF_VCAL_GAIN']              = WF_VCAL_GAIN.description, WF_VCAL_GAIN.decode
registry['decoders']['generic']['WF_VCAL_GAIN_P']            = WF_VCAL_GAIN_P.description, WF_VCAL_GAIN_P.decode
registry['decoders']['generic']['WF_VCAL_OFFSET']            = WF_VCAL_OFFSET.description, WF_VCAL_OFFSET.decode
registry['decoders']['generic']['WF_VCAL_OFFSET_P']          = WF_VCAL_OFFSET_P.description, WF_VCAL_OFFSET_P.decode
