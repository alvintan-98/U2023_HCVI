#!/usr/bin/python3
# Mon Apr  3 13:19:09 2023
from libs.gx.common.tbus import *
from libs.generic.registry import registry
from libs.generic.utils import ltoa
################################################################################
#
class ADCBUS_SEL:

    @staticmethod
    def description():
        return ['%6s%6s' % ('CH_ML', 'CH_MH'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(ADCBUS_SEL):

        FIELD_CH_ML = (ADCBUS_SEL & SPEAR.ADCBUS_SEL_CH_ML) >> SPEAR.ADCBUS_SEL_CH_ML_OFFSET
        FIELD_CH_MH = (ADCBUS_SEL & SPEAR.ADCBUS_SEL_CH_MH) >> SPEAR.ADCBUS_SEL_CH_MH_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_CH_ML)[-2:],ltoa(FIELD_CH_MH)[-2:])]

################################################################################
#
class ADCBUS_XCTRL:

    @staticmethod
    def description():
        return ['%10s%10s%8s%8s' % ('CALML_ENA', 'CALMH_ENA', 'MXH_ENA', 'MXL_ENA'),'%10s%10s%8s%8s' % ('---------', '---------', '-------', '-------')]

    @staticmethod
    def decode(ADCBUS_XCTRL):

        FIELD_CALML_ENA = (ADCBUS_XCTRL & SPEAR.ADCBUS_XCTRL_CALML_ENA) >> SPEAR.ADCBUS_XCTRL_CALML_ENA_OFFSET
        FIELD_CALMH_ENA = (ADCBUS_XCTRL & SPEAR.ADCBUS_XCTRL_CALMH_ENA) >> SPEAR.ADCBUS_XCTRL_CALMH_ENA_OFFSET
        FIELD_MXH_ENA = (ADCBUS_XCTRL & SPEAR.ADCBUS_XCTRL_MXH_ENA) >> SPEAR.ADCBUS_XCTRL_MXH_ENA_OFFSET
        FIELD_MXL_ENA = (ADCBUS_XCTRL & SPEAR.ADCBUS_XCTRL_MXL_ENA) >> SPEAR.ADCBUS_XCTRL_MXL_ENA_OFFSET

        return ['%10s%10s%8s%8s' % (ltoa(FIELD_CALML_ENA)[-1:],ltoa(FIELD_CALMH_ENA)[-1:],ltoa(FIELD_MXH_ENA)[-1:],ltoa(FIELD_MXL_ENA)[-1:])]

################################################################################
#
class ADC_CAL_MODE:

    @staticmethod
    def description():
        return ['%12s%15s' % ('ADC_CAL_INH', 'ADC_CAL_CM_INH'),'%12s%15s' % ('-----------', '--------------')]

    @staticmethod
    def decode(ADC_CAL_MODE):

        FIELD_ADC_CAL_INH = (ADC_CAL_MODE & STGPAT.ADC_CAL_MODE_ADC_CAL_INH) >> STGPAT.ADC_CAL_MODE_ADC_CAL_INH_OFFSET
        FIELD_ADC_CAL_CM_INH = (ADC_CAL_MODE & STGPAT.ADC_CAL_MODE_ADC_CAL_CM_INH) >> STGPAT.ADC_CAL_MODE_ADC_CAL_CM_INH_OFFSET

        return ['%12s%15s' % (ltoa(FIELD_ADC_CAL_INH)[-1:],ltoa(FIELD_ADC_CAL_CM_INH)[-1:])]

################################################################################
#
class ADC_MEAS:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ADC_MEAS):

        FIELD_DAT = (ADC_MEAS & STGPAT.ADC_MEAS_DAT) >> STGPAT.ADC_MEAS_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class ADC_MEAS_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(ADC_MEAS_P):

        FIELD_ADR = (ADC_MEAS_P & STGPAT.ADC_MEAS_P_ADR) >> STGPAT.ADC_MEAS_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class ADC_MEAS_STIME:

    @staticmethod
    def description():
        return ['%5s' % ('DLY',),'%5s' % ('----',)]

    @staticmethod
    def decode(ADC_MEAS_STIME):

        FIELD_DLY = (ADC_MEAS_STIME & STGPAT.ADC_MEAS_STIME_DLY) >> STGPAT.ADC_MEAS_STIME_DLY_OFFSET

        return ['%5s' % (ltoa(FIELD_DLY)[-4:])]

################################################################################
#
class ANA_MISC:

    @staticmethod
    def description():
        return ['%9s%16s%11s%11s' % ('PMU_GAIN', 'LOW_LEAK_DRIVER', 'CLK200DMUX', 'RO_SRCSINK'),'%9s%16s%11s%11s' % ('--------', '---------------', '----------', '----------')]

    @staticmethod
    def decode(ANA_MISC):

        FIELD_PMU_GAIN = (ANA_MISC & SPEAR.ANA_MISC_PMU_GAIN) >> SPEAR.ANA_MISC_PMU_GAIN_OFFSET
        FIELD_LOW_LEAK_DRIVER = (ANA_MISC & SPEAR.ANA_MISC_LOW_LEAK_DRIVER) >> SPEAR.ANA_MISC_LOW_LEAK_DRIVER_OFFSET
        FIELD_CLK200DMUX = (ANA_MISC & SPEAR.ANA_MISC_CLK200DMUX) >> SPEAR.ANA_MISC_CLK200DMUX_OFFSET
        FIELD_RO_SRCSINK = (ANA_MISC & SPEAR.ANA_MISC_RO_SRCSINK) >> SPEAR.ANA_MISC_RO_SRCSINK_OFFSET

        return ['%9s%16s%11s%11s' % (ltoa(FIELD_PMU_GAIN)[-1:],ltoa(FIELD_LOW_LEAK_DRIVER)[-1:],ltoa(FIELD_CLK200DMUX)[-1:],ltoa(FIELD_RO_SRCSINK)[-1:])]

################################################################################
#
class CALBUS_FRC:

    @staticmethod
    def description():
        return ['%8s%4s' % ('OUT_ENA', 'SEL'),'%8s%4s' % ('-------', '---')]

    @staticmethod
    def decode(CALBUS_FRC):

        FIELD_OUT_ENA = (CALBUS_FRC & SPEAR.CALBUS_FRC_OUT_ENA) >> SPEAR.CALBUS_FRC_OUT_ENA_OFFSET
        FIELD_SEL = (CALBUS_FRC & SPEAR.CALBUS_FRC_SEL) >> SPEAR.CALBUS_FRC_SEL_OFFSET

        return ['%8s%4s' % (ltoa(FIELD_OUT_ENA)[-1:],ltoa(FIELD_SEL)[-2:])]

################################################################################
#
class CAP_VERN:

    @staticmethod
    def description():
        return ['%5s%5s' % ('TMUV', 'WFCV'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(CAP_VERN):

        FIELD_TMUV = (CAP_VERN & SPEAR.CAP_VERN_TMUV) >> SPEAR.CAP_VERN_TMUV_OFFSET
        FIELD_WFCV = (CAP_VERN & SPEAR.CAP_VERN_WFCV) >> SPEAR.CAP_VERN_WFCV_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_TMUV)[-1:],ltoa(FIELD_WFCV)[-3:])]

################################################################################
#
class CGEN_ARM_ADR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CGEN_ARM_ADR):

        FIELD_ADR = (CGEN_ARM_ADR & STGPAT.CGEN_ARM_ADR_ADR) >> STGPAT.CGEN_ARM_ADR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class CGEN_CSR:

    @staticmethod
    def description():
        return ['%6s%9s%12s%5s' % ('CDONE', 'SOFT_RST', 'CAPTURE_SRC', 'MODE'),'%6s%9s%12s%5s' % ('-----', '--------', '-----------', '----')]

    @staticmethod
    def decode(CGEN_CSR):

        FIELD_CDONE = (CGEN_CSR & STGPAT.CGEN_CSR_CDONE) >> STGPAT.CGEN_CSR_CDONE_OFFSET
        FIELD_SOFT_RST = (CGEN_CSR & STGPAT.CGEN_CSR_SOFT_RST) >> STGPAT.CGEN_CSR_SOFT_RST_OFFSET
        FIELD_CAPTURE_SRC = (CGEN_CSR & STGPAT.CGEN_CSR_CAPTURE_SRC) >> STGPAT.CGEN_CSR_CAPTURE_SRC_OFFSET
        FIELD_MODE = (CGEN_CSR & STGPAT.CGEN_CSR_MODE) >> STGPAT.CGEN_CSR_MODE_OFFSET

        return ['%6s%9s%12s%5s' % (ltoa(FIELD_CDONE)[-1:],ltoa(FIELD_SOFT_RST)[-1:],ltoa(FIELD_CAPTURE_SRC)[-1:],ltoa(FIELD_MODE)[-1:])]

################################################################################
#
class CGEN_CYC_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CGEN_CYC_CNT):

        FIELD_VAL = (CGEN_CYC_CNT & STGPAT.CGEN_CYC_CNT_VAL) >> STGPAT.CGEN_CYC_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class CGEN_INPUT_FILT_CSR:

    @staticmethod
    def description():
        return ['%10s%5s%4s%11s%8s%7s' % ('LEN_REACH', 'TRIG', 'ARM', 'DC_QUAL_MD', 'TRIG_MD', 'ARM_MD'),'%10s%5s%4s%11s%8s%7s' % ('---------', '----', '---', '----------', '-------', '------')]

    @staticmethod
    def decode(CGEN_INPUT_FILT_CSR):

        FIELD_LEN_REACH = (CGEN_INPUT_FILT_CSR & STGPAT.CGEN_INPUT_FILT_CSR_LEN_REACH) >> STGPAT.CGEN_INPUT_FILT_CSR_LEN_REACH_OFFSET
        FIELD_TRIG = (CGEN_INPUT_FILT_CSR & STGPAT.CGEN_INPUT_FILT_CSR_TRIG) >> STGPAT.CGEN_INPUT_FILT_CSR_TRIG_OFFSET
        FIELD_ARM = (CGEN_INPUT_FILT_CSR & STGPAT.CGEN_INPUT_FILT_CSR_ARM) >> STGPAT.CGEN_INPUT_FILT_CSR_ARM_OFFSET
        FIELD_DC_QUAL_MD = (CGEN_INPUT_FILT_CSR & STGPAT.CGEN_INPUT_FILT_CSR_DC_QUAL_MD) >> STGPAT.CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET
        FIELD_TRIG_MD = (CGEN_INPUT_FILT_CSR & STGPAT.CGEN_INPUT_FILT_CSR_TRIG_MD) >> STGPAT.CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET
        FIELD_ARM_MD = (CGEN_INPUT_FILT_CSR & STGPAT.CGEN_INPUT_FILT_CSR_ARM_MD) >> STGPAT.CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET

        return ['%10s%5s%4s%11s%8s%7s' % (ltoa(FIELD_LEN_REACH)[-1:],ltoa(FIELD_TRIG)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_DC_QUAL_MD)[-1:],ltoa(FIELD_TRIG_MD)[-1:],ltoa(FIELD_ARM_MD)[-1:])]

################################################################################
#
class CGEN_LEN:

    @staticmethod
    def description():
        return ['%8s' % ('VAL',),'%8s' % ('-------',)]

    @staticmethod
    def decode(CGEN_LEN):

        FIELD_VAL = (CGEN_LEN & STGPAT.CGEN_LEN_VAL) >> STGPAT.CGEN_LEN_VAL_OFFSET

        return ['%8s' % (ltoa(FIELD_VAL)[-7:])]

################################################################################
#
class CGEN_TRIG_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CGEN_TRIG_CNT):

        FIELD_VAL = (CGEN_TRIG_CNT & STGPAT.CGEN_TRIG_CNT_VAL) >> STGPAT.CGEN_TRIG_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class CHAN_BUS:

    @staticmethod
    def description():
        return ['%9s%7s%9s%7s' % ('MH_SELGP', 'MH_SEL', 'ML_SELGP', 'ML_SEL'),'%9s%7s%9s%7s' % ('--------', '------', '--------', '------')]

    @staticmethod
    def decode(CHAN_BUS):

        FIELD_MH_SELGP = (CHAN_BUS & SPEAR.CHAN_BUS_MH_SELGP) >> SPEAR.CHAN_BUS_MH_SELGP_OFFSET
        FIELD_MH_SEL = (CHAN_BUS & SPEAR.CHAN_BUS_MH_SEL) >> SPEAR.CHAN_BUS_MH_SEL_OFFSET
        FIELD_ML_SELGP = (CHAN_BUS & SPEAR.CHAN_BUS_ML_SELGP) >> SPEAR.CHAN_BUS_ML_SELGP_OFFSET
        FIELD_ML_SEL = (CHAN_BUS & SPEAR.CHAN_BUS_ML_SEL) >> SPEAR.CHAN_BUS_ML_SEL_OFFSET

        return ['%9s%7s%9s%7s' % (ltoa(FIELD_MH_SELGP)[-1:],ltoa(FIELD_MH_SEL)[-2:],ltoa(FIELD_ML_SELGP)[-1:],ltoa(FIELD_ML_SEL)[-2:])]

################################################################################
#
class CLC_CSR:

    @staticmethod
    def description():
        return ['%6s%9s%6s%6s%8s%5s%10s%10s%11s%11s' % ('CL_OF', 'CLCTL_SM', 'DIRTY', 'VALID', 'CLC_RST', 'MODE', 'FLUSH_NOW', 'FETCH_NOW', 'AUTO_FLUSH', 'AUTO_FETCH'),'%6s%9s%6s%6s%8s%5s%10s%10s%11s%11s' % ('-----', '--------', '-----', '-----', '-------', '----', '---------', '---------', '----------', '----------')]

    @staticmethod
    def decode(CLC_CSR):

        FIELD_CL_OF = (CLC_CSR & STGPAT.CLC_CSR_CL_OF) >> STGPAT.CLC_CSR_CL_OF_OFFSET
        FIELD_CLCTL_SM = (CLC_CSR & STGPAT.CLC_CSR_CLCTL_SM) >> STGPAT.CLC_CSR_CLCTL_SM_OFFSET
        FIELD_DIRTY = (CLC_CSR & STGPAT.CLC_CSR_DIRTY) >> STGPAT.CLC_CSR_DIRTY_OFFSET
        FIELD_VALID = (CLC_CSR & STGPAT.CLC_CSR_VALID) >> STGPAT.CLC_CSR_VALID_OFFSET
        FIELD_CLC_RST = (CLC_CSR & STGPAT.CLC_CSR_CLC_RST) >> STGPAT.CLC_CSR_CLC_RST_OFFSET
        FIELD_MODE = (CLC_CSR & STGPAT.CLC_CSR_MODE) >> STGPAT.CLC_CSR_MODE_OFFSET
        FIELD_FLUSH_NOW = (CLC_CSR & STGPAT.CLC_CSR_FLUSH_NOW) >> STGPAT.CLC_CSR_FLUSH_NOW_OFFSET
        FIELD_FETCH_NOW = (CLC_CSR & STGPAT.CLC_CSR_FETCH_NOW) >> STGPAT.CLC_CSR_FETCH_NOW_OFFSET
        FIELD_AUTO_FLUSH = (CLC_CSR & STGPAT.CLC_CSR_AUTO_FLUSH) >> STGPAT.CLC_CSR_AUTO_FLUSH_OFFSET
        FIELD_AUTO_FETCH = (CLC_CSR & STGPAT.CLC_CSR_AUTO_FETCH) >> STGPAT.CLC_CSR_AUTO_FETCH_OFFSET

        return ['%6s%9s%6s%6s%8s%5s%10s%10s%11s%11s' % (ltoa(FIELD_CL_OF)[-1:],ltoa(FIELD_CLCTL_SM)[-1:],ltoa(FIELD_DIRTY)[-1:],ltoa(FIELD_VALID)[-1:],ltoa(FIELD_CLC_RST)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_FLUSH_NOW)[-1:],ltoa(FIELD_FETCH_NOW)[-1:],ltoa(FIELD_AUTO_FLUSH)[-1:],ltoa(FIELD_AUTO_FETCH)[-1:])]

################################################################################
#
class CLC_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CLC_DAT):

        FIELD_DATA = (CLC_DAT & STGPAT.CLC_DAT_DATA) >> STGPAT.CLC_DAT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class CLC_DAT_P:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(CLC_DAT_P):

        FIELD_ADR = (CLC_DAT_P & STGPAT.CLC_DAT_P_ADR) >> STGPAT.CLC_DAT_P_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class CLC_MAP:

    @staticmethod
    def description():
        return ['%4s%4s' % ('EN', 'SEL'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(CLC_MAP):

        FIELD_EN = (CLC_MAP & STGPAT.CLC_MAP_EN) >> STGPAT.CLC_MAP_EN_OFFSET
        FIELD_SEL = (CLC_MAP & STGPAT.CLC_MAP_SEL) >> STGPAT.CLC_MAP_SEL_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_SEL)[-2:])]

################################################################################
#
class CLC_MAP_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('WORDN', 'BITN'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(CLC_MAP_P):

        FIELD_WORDN = (CLC_MAP_P & STGPAT.CLC_MAP_P_WORDN) >> STGPAT.CLC_MAP_P_WORDN_OFFSET
        FIELD_BITN = (CLC_MAP_P & STGPAT.CLC_MAP_P_BITN) >> STGPAT.CLC_MAP_P_BITN_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_WORDN)[-1:],ltoa(FIELD_BITN)[-2:])]

################################################################################
#
class CLC_PSERIAL:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('MSB', 'SZ', 'CHN'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(CLC_PSERIAL):

        FIELD_MSB = (CLC_PSERIAL & STGPAT.CLC_PSERIAL_MSB) >> STGPAT.CLC_PSERIAL_MSB_OFFSET
        FIELD_SZ = (CLC_PSERIAL & STGPAT.CLC_PSERIAL_SZ) >> STGPAT.CLC_PSERIAL_SZ_OFFSET
        FIELD_CHN = (CLC_PSERIAL & STGPAT.CLC_PSERIAL_CHN) >> STGPAT.CLC_PSERIAL_CHN_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_MSB)[-1:],ltoa(FIELD_SZ)[-2:],ltoa(FIELD_CHN)[-2:])]

################################################################################
#
class CMPH:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CMPH):

        FIELD_VAL = (CMPH & SPEAR.CMPH_VAL) >> SPEAR.CMPH_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CMPH_TH_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('DAC_ERR', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(CMPH_TH_COR):

        FIELD_DAC_ERR = (CMPH_TH_COR & STGPAT.CMPH_TH_COR_DAC_ERR) >> STGPAT.CMPH_TH_COR_DAC_ERR_OFFSET
        FIELD_VAL = (CMPH_TH_COR & STGPAT.CMPH_TH_COR_VAL) >> STGPAT.CMPH_TH_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_DAC_ERR)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CMPH_TH_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CMPH_TH_REF):

        FIELD_VAL = (CMPH_TH_REF & STGPAT.CMPH_TH_REF_VAL) >> STGPAT.CMPH_TH_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CMPL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CMPL):

        FIELD_VAL = (CMPL & SPEAR.CMPL_VAL) >> SPEAR.CMPL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CMPL_TH_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('DAC_ERR', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(CMPL_TH_COR):

        FIELD_DAC_ERR = (CMPL_TH_COR & STGPAT.CMPL_TH_COR_DAC_ERR) >> STGPAT.CMPL_TH_COR_DAC_ERR_OFFSET
        FIELD_VAL = (CMPL_TH_COR & STGPAT.CMPL_TH_COR_VAL) >> STGPAT.CMPL_TH_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_DAC_ERR)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CMPL_TH_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CMPL_TH_REF):

        FIELD_VAL = (CMPL_TH_REF & STGPAT.CMPL_TH_REF_VAL) >> STGPAT.CMPL_TH_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CMP_CFG:

    @staticmethod
    def description():
        return ['%11s%14s%8s%10s%6s%6s' % ('RING_PULSE', 'RLOAD_SRCSINK', 'RING_EN', 'FRC_CV_EN', 'CVH_D', 'CVL_D'),'%11s%14s%8s%10s%6s%6s' % ('----------', '-------------', '-------', '---------', '-----', '-----')]

    @staticmethod
    def decode(CMP_CFG):

        FIELD_RING_PULSE = (CMP_CFG & SPEAR.CMP_CFG_RING_PULSE) >> SPEAR.CMP_CFG_RING_PULSE_OFFSET
        FIELD_RLOAD_SRCSINK = (CMP_CFG & SPEAR.CMP_CFG_RLOAD_SRCSINK) >> SPEAR.CMP_CFG_RLOAD_SRCSINK_OFFSET
        FIELD_RING_EN = (CMP_CFG & SPEAR.CMP_CFG_RING_EN) >> SPEAR.CMP_CFG_RING_EN_OFFSET
        FIELD_FRC_CV_EN = (CMP_CFG & SPEAR.CMP_CFG_FRC_CV_EN) >> SPEAR.CMP_CFG_FRC_CV_EN_OFFSET
        FIELD_CVH_D = (CMP_CFG & SPEAR.CMP_CFG_CVH_D) >> SPEAR.CMP_CFG_CVH_D_OFFSET
        FIELD_CVL_D = (CMP_CFG & SPEAR.CMP_CFG_CVL_D) >> SPEAR.CMP_CFG_CVL_D_OFFSET

        return ['%11s%14s%8s%10s%6s%6s' % (ltoa(FIELD_RING_PULSE)[-1:],ltoa(FIELD_RLOAD_SRCSINK)[-2:],ltoa(FIELD_RING_EN)[-1:],ltoa(FIELD_FRC_CV_EN)[-1:],ltoa(FIELD_CVH_D)[-1:],ltoa(FIELD_CVL_D)[-1:])]

################################################################################
#
class CMP_DIAG:

    @staticmethod
    def description():
        return ['%11s%11s%7s%7s%4s%4s' % ('COMPLO_MUX', 'COMPHI_MUX', 'STRBLO', 'STRBHI', 'CH', 'CL'),'%11s%11s%7s%7s%4s%4s' % ('----------', '----------', '------', '------', '---', '---')]

    @staticmethod
    def decode(CMP_DIAG):

        FIELD_COMPLO_MUX = (CMP_DIAG & SPEAR.CMP_DIAG_COMPLO_MUX) >> SPEAR.CMP_DIAG_COMPLO_MUX_OFFSET
        FIELD_COMPHI_MUX = (CMP_DIAG & SPEAR.CMP_DIAG_COMPHI_MUX) >> SPEAR.CMP_DIAG_COMPHI_MUX_OFFSET
        FIELD_STRBLO = (CMP_DIAG & SPEAR.CMP_DIAG_STRBLO) >> SPEAR.CMP_DIAG_STRBLO_OFFSET
        FIELD_STRBHI = (CMP_DIAG & SPEAR.CMP_DIAG_STRBHI) >> SPEAR.CMP_DIAG_STRBHI_OFFSET
        FIELD_CH = (CMP_DIAG & SPEAR.CMP_DIAG_CH) >> SPEAR.CMP_DIAG_CH_OFFSET
        FIELD_CL = (CMP_DIAG & SPEAR.CMP_DIAG_CL) >> SPEAR.CMP_DIAG_CL_OFFSET

        return ['%11s%11s%7s%7s%4s%4s' % (ltoa(FIELD_COMPLO_MUX)[-1:],ltoa(FIELD_COMPHI_MUX)[-1:],ltoa(FIELD_STRBLO)[-1:],ltoa(FIELD_STRBHI)[-1:],ltoa(FIELD_CH)[-1:],ltoa(FIELD_CL)[-1:])]

################################################################################
#
class CM_BIST_CSR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%6s' % ('EDAT_PTR', 'ERR', 'DAT_SEL', 'START'),'%9s%4s%8s%6s' % ('--------', '---', '-------', '-----')]

    @staticmethod
    def decode(CM_BIST_CSR):

        FIELD_EDAT_PTR = (CM_BIST_CSR & STGPAT.CM_BIST_CSR_EDAT_PTR) >> STGPAT.CM_BIST_CSR_EDAT_PTR_OFFSET
        FIELD_ERR = (CM_BIST_CSR & STGPAT.CM_BIST_CSR_ERR) >> STGPAT.CM_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (CM_BIST_CSR & STGPAT.CM_BIST_CSR_DAT_SEL) >> STGPAT.CM_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (CM_BIST_CSR & STGPAT.CM_BIST_CSR_START) >> STGPAT.CM_BIST_CSR_START_OFFSET

        return ['%9s%4s%8s%6s' % (ltoa(FIELD_EDAT_PTR)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class CM_BIST_DPTH:

    @staticmethod
    def description():
        return ['%9s' % ('DEPTH',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CM_BIST_DPTH):

        FIELD_DEPTH = (CM_BIST_DPTH & STGPAT.CM_BIST_DPTH_DEPTH) >> STGPAT.CM_BIST_DPTH_DEPTH_OFFSET

        return ['%9s' % (ltoa(FIELD_DEPTH)[-8:])]

################################################################################
#
class CM_BIST_EADR:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CM_BIST_EADR):

        FIELD_ADDR = (CM_BIST_EADR & STGPAT.CM_BIST_EADR_ADDR) >> STGPAT.CM_BIST_EADR_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class CM_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CM_BIST_EDAT):

        FIELD_BITS = (CM_BIST_EDAT & STGPAT.CM_BIST_EDAT_BITS) >> STGPAT.CM_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class CM_ERR:

    @staticmethod
    def description():
        return ['%8s' % ('PLL_LCK',),'%8s' % ('-------',)]

    @staticmethod
    def decode(CM_ERR):

        FIELD_PLL_LCK = (CM_ERR & STGPAT.CM_ERR_PLL_LCK) >> STGPAT.CM_ERR_PLL_LCK_OFFSET

        return ['%8s' % (ltoa(FIELD_PLL_LCK)[-1:])]

################################################################################
#
class CSC_CSR:

    @staticmethod
    def description():
        return ['%11s%9s%9s%12s%6s%8s%10s%11s' % ('CSC_MEM_WR', 'CSCTL_SM', 'CAPT_OVF', 'CSC_MEM_END', 'DIRTY', 'CSC_RST', 'FLUSH_NOW', 'AUTO_FLUSH'),'%11s%9s%9s%12s%6s%8s%10s%11s' % ('----------', '--------', '--------', '-----------', '-----', '-------', '---------', '----------')]

    @staticmethod
    def decode(CSC_CSR):

        FIELD_CSC_MEM_WR = (CSC_CSR & STGPAT.CSC_CSR_CSC_MEM_WR) >> STGPAT.CSC_CSR_CSC_MEM_WR_OFFSET
        FIELD_CSCTL_SM = (CSC_CSR & STGPAT.CSC_CSR_CSCTL_SM) >> STGPAT.CSC_CSR_CSCTL_SM_OFFSET
        FIELD_CAPT_OVF = (CSC_CSR & STGPAT.CSC_CSR_CAPT_OVF) >> STGPAT.CSC_CSR_CAPT_OVF_OFFSET
        FIELD_CSC_MEM_END = (CSC_CSR & STGPAT.CSC_CSR_CSC_MEM_END) >> STGPAT.CSC_CSR_CSC_MEM_END_OFFSET
        FIELD_DIRTY = (CSC_CSR & STGPAT.CSC_CSR_DIRTY) >> STGPAT.CSC_CSR_DIRTY_OFFSET
        FIELD_CSC_RST = (CSC_CSR & STGPAT.CSC_CSR_CSC_RST) >> STGPAT.CSC_CSR_CSC_RST_OFFSET
        FIELD_FLUSH_NOW = (CSC_CSR & STGPAT.CSC_CSR_FLUSH_NOW) >> STGPAT.CSC_CSR_FLUSH_NOW_OFFSET
        FIELD_AUTO_FLUSH = (CSC_CSR & STGPAT.CSC_CSR_AUTO_FLUSH) >> STGPAT.CSC_CSR_AUTO_FLUSH_OFFSET

        return ['%11s%9s%9s%12s%6s%8s%10s%11s' % (ltoa(FIELD_CSC_MEM_WR)[-1:],ltoa(FIELD_CSCTL_SM)[-1:],ltoa(FIELD_CAPT_OVF)[-1:],ltoa(FIELD_CSC_MEM_END)[-1:],ltoa(FIELD_DIRTY)[-1:],ltoa(FIELD_CSC_RST)[-1:],ltoa(FIELD_FLUSH_NOW)[-1:],ltoa(FIELD_AUTO_FLUSH)[-1:])]

################################################################################
#
class CSC_PTR:

    @staticmethod
    def description():
        return ['%8s' % ('ADR',),'%8s' % ('-------',)]

    @staticmethod
    def decode(CSC_PTR):

        FIELD_ADR = (CSC_PTR & STGPAT.CSC_PTR_ADR) >> STGPAT.CSC_PTR_ADR_OFFSET

        return ['%8s' % (ltoa(FIELD_ADR)[-7:])]

################################################################################
#
class DAC_CTRL:

    @staticmethod
    def description():
        return ['%7s%7s%7s%6s%6s%6s%6s%5s' % ('OS_DVH', 'OS_DVL', 'OS_VTT', 'OS_CH', 'OS_CL', 'OS_FI', 'OS_FV', 'GAIN'),'%7s%7s%7s%6s%6s%6s%6s%5s' % ('------', '------', '------', '-----', '-----', '-----', '-----', '----')]

    @staticmethod
    def decode(DAC_CTRL):

        FIELD_OS_DVH = (DAC_CTRL & SPEAR.DAC_CTRL_OS_DVH) >> SPEAR.DAC_CTRL_OS_DVH_OFFSET
        FIELD_OS_DVL = (DAC_CTRL & SPEAR.DAC_CTRL_OS_DVL) >> SPEAR.DAC_CTRL_OS_DVL_OFFSET
        FIELD_OS_VTT = (DAC_CTRL & SPEAR.DAC_CTRL_OS_VTT) >> SPEAR.DAC_CTRL_OS_VTT_OFFSET
        FIELD_OS_CH = (DAC_CTRL & SPEAR.DAC_CTRL_OS_CH) >> SPEAR.DAC_CTRL_OS_CH_OFFSET
        FIELD_OS_CL = (DAC_CTRL & SPEAR.DAC_CTRL_OS_CL) >> SPEAR.DAC_CTRL_OS_CL_OFFSET
        FIELD_OS_FI = (DAC_CTRL & SPEAR.DAC_CTRL_OS_FI) >> SPEAR.DAC_CTRL_OS_FI_OFFSET
        FIELD_OS_FV = (DAC_CTRL & SPEAR.DAC_CTRL_OS_FV) >> SPEAR.DAC_CTRL_OS_FV_OFFSET
        FIELD_GAIN = (DAC_CTRL & SPEAR.DAC_CTRL_GAIN) >> SPEAR.DAC_CTRL_GAIN_OFFSET

        return ['%7s%7s%7s%6s%6s%6s%6s%5s' % (ltoa(FIELD_OS_DVH)[-1:],ltoa(FIELD_OS_DVL)[-1:],ltoa(FIELD_OS_VTT)[-1:],ltoa(FIELD_OS_CH)[-1:],ltoa(FIELD_OS_CL)[-1:],ltoa(FIELD_OS_FI)[-1:],ltoa(FIELD_OS_FV)[-1:],ltoa(FIELD_GAIN)[-1:])]

################################################################################
#
class DAC_PWRCTL:

    @staticmethod
    def description():
        return ['%7s%7s%7s%7s%8s%8s%8s' % ('FI_ENA', 'FV_ENA', 'CH_ENA', 'CL_ENA', 'DVH_ENA', 'DVL_ENA', 'VTT_ENA'),'%7s%7s%7s%7s%8s%8s%8s' % ('------', '------', '------', '------', '-------', '-------', '-------')]

    @staticmethod
    def decode(DAC_PWRCTL):

        FIELD_FI_ENA = (DAC_PWRCTL & SPEAR.DAC_PWRCTL_FI_ENA) >> SPEAR.DAC_PWRCTL_FI_ENA_OFFSET
        FIELD_FV_ENA = (DAC_PWRCTL & SPEAR.DAC_PWRCTL_FV_ENA) >> SPEAR.DAC_PWRCTL_FV_ENA_OFFSET
        FIELD_CH_ENA = (DAC_PWRCTL & SPEAR.DAC_PWRCTL_CH_ENA) >> SPEAR.DAC_PWRCTL_CH_ENA_OFFSET
        FIELD_CL_ENA = (DAC_PWRCTL & SPEAR.DAC_PWRCTL_CL_ENA) >> SPEAR.DAC_PWRCTL_CL_ENA_OFFSET
        FIELD_DVH_ENA = (DAC_PWRCTL & SPEAR.DAC_PWRCTL_DVH_ENA) >> SPEAR.DAC_PWRCTL_DVH_ENA_OFFSET
        FIELD_DVL_ENA = (DAC_PWRCTL & SPEAR.DAC_PWRCTL_DVL_ENA) >> SPEAR.DAC_PWRCTL_DVL_ENA_OFFSET
        FIELD_VTT_ENA = (DAC_PWRCTL & SPEAR.DAC_PWRCTL_VTT_ENA) >> SPEAR.DAC_PWRCTL_VTT_ENA_OFFSET

        return ['%7s%7s%7s%7s%8s%8s%8s' % (ltoa(FIELD_FI_ENA)[-1:],ltoa(FIELD_FV_ENA)[-1:],ltoa(FIELD_CH_ENA)[-1:],ltoa(FIELD_CL_ENA)[-1:],ltoa(FIELD_DVH_ENA)[-1:],ltoa(FIELD_DVL_ENA)[-1:],ltoa(FIELD_VTT_ENA)[-1:])]

################################################################################
#
class DAT_SEL_CFG:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s' % ('HOLD', 'RSPG', 'RSPC', 'DSPG', 'DSPC'),'%5s%5s%5s%5s%5s' % ('----', '----', '----', '----', '----')]

    @staticmethod
    def decode(DAT_SEL_CFG):

        FIELD_HOLD = (DAT_SEL_CFG & STGPAT.DAT_SEL_CFG_HOLD) >> STGPAT.DAT_SEL_CFG_HOLD_OFFSET
        FIELD_RSPG = (DAT_SEL_CFG & STGPAT.DAT_SEL_CFG_RSPG) >> STGPAT.DAT_SEL_CFG_RSPG_OFFSET
        FIELD_RSPC = (DAT_SEL_CFG & STGPAT.DAT_SEL_CFG_RSPC) >> STGPAT.DAT_SEL_CFG_RSPC_OFFSET
        FIELD_DSPG = (DAT_SEL_CFG & STGPAT.DAT_SEL_CFG_DSPG) >> STGPAT.DAT_SEL_CFG_DSPG_OFFSET
        FIELD_DSPC = (DAT_SEL_CFG & STGPAT.DAT_SEL_CFG_DSPC) >> STGPAT.DAT_SEL_CFG_DSPC_OFFSET

        return ['%5s%5s%5s%5s%5s' % (ltoa(FIELD_HOLD)[-1:],ltoa(FIELD_RSPG)[-1:],ltoa(FIELD_RSPC)[-1:],ltoa(FIELD_DSPG)[-1:],ltoa(FIELD_DSPC)[-1:])]

################################################################################
#
class DCMP_CSR:

    @staticmethod
    def description():
        return ['%5s%15s%9s%8s%9s%10s%8s%8s%8s%5s%11s%4s%5s' % ('LITE', 'VMIF_FIFO_FULL', 'INST_ERR', 'FRM_ERR', 'CRC8_ERR', 'CRC32_ERR', 'VMIF_ST', 'VGEN_ST', 'DCMP_ST', 'BUSY', 'FLUSH_PIPE', 'RST', 'MODE'),'%5s%15s%9s%8s%9s%10s%8s%8s%8s%5s%11s%4s%5s' % ('----', '--------------', '--------', '-------', '--------', '---------', '-------', '-------', '-------', '----', '----------', '---', '----')]

    @staticmethod
    def decode(DCMP_CSR):

        FIELD_LITE = (DCMP_CSR & STGPAT.DCMP_CSR_LITE) >> STGPAT.DCMP_CSR_LITE_OFFSET
        FIELD_VMIF_FIFO_FULL = (DCMP_CSR & STGPAT.DCMP_CSR_VMIF_FIFO_FULL) >> STGPAT.DCMP_CSR_VMIF_FIFO_FULL_OFFSET
        FIELD_INST_ERR = (DCMP_CSR & STGPAT.DCMP_CSR_INST_ERR) >> STGPAT.DCMP_CSR_INST_ERR_OFFSET
        FIELD_FRM_ERR = (DCMP_CSR & STGPAT.DCMP_CSR_FRM_ERR) >> STGPAT.DCMP_CSR_FRM_ERR_OFFSET
        FIELD_CRC8_ERR = (DCMP_CSR & STGPAT.DCMP_CSR_CRC8_ERR) >> STGPAT.DCMP_CSR_CRC8_ERR_OFFSET
        FIELD_CRC32_ERR = (DCMP_CSR & STGPAT.DCMP_CSR_CRC32_ERR) >> STGPAT.DCMP_CSR_CRC32_ERR_OFFSET
        FIELD_VMIF_ST = (DCMP_CSR & STGPAT.DCMP_CSR_VMIF_ST) >> STGPAT.DCMP_CSR_VMIF_ST_OFFSET
        FIELD_VGEN_ST = (DCMP_CSR & STGPAT.DCMP_CSR_VGEN_ST) >> STGPAT.DCMP_CSR_VGEN_ST_OFFSET
        FIELD_DCMP_ST = (DCMP_CSR & STGPAT.DCMP_CSR_DCMP_ST) >> STGPAT.DCMP_CSR_DCMP_ST_OFFSET
        FIELD_BUSY = (DCMP_CSR & STGPAT.DCMP_CSR_BUSY) >> STGPAT.DCMP_CSR_BUSY_OFFSET
        FIELD_FLUSH_PIPE = (DCMP_CSR & STGPAT.DCMP_CSR_FLUSH_PIPE) >> STGPAT.DCMP_CSR_FLUSH_PIPE_OFFSET
        FIELD_RST = (DCMP_CSR & STGPAT.DCMP_CSR_RST) >> STGPAT.DCMP_CSR_RST_OFFSET
        FIELD_MODE = (DCMP_CSR & STGPAT.DCMP_CSR_MODE) >> STGPAT.DCMP_CSR_MODE_OFFSET

        return ['%5s%15s%9s%8s%9s%10s%8s%8s%8s%5s%11s%4s%5s' % (ltoa(FIELD_LITE)[-1:],ltoa(FIELD_VMIF_FIFO_FULL)[-1:],ltoa(FIELD_INST_ERR)[-1:],ltoa(FIELD_FRM_ERR)[-1:],ltoa(FIELD_CRC8_ERR)[-1:],ltoa(FIELD_CRC32_ERR)[-1:],ltoa(FIELD_VMIF_ST)[-1:],ltoa(FIELD_VGEN_ST)[-1:],ltoa(FIELD_DCMP_ST)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_FLUSH_PIPE)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_MODE)[-1:])]

################################################################################
#
class DCMP_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('CDAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DCMP_DAT):

        FIELD_CDAT = (DCMP_DAT & STGPAT.DCMP_DAT_CDAT) >> STGPAT.DCMP_DAT_CDAT_OFFSET

        return ['%9s' % (ltoa(FIELD_CDAT)[-8:])]

################################################################################
#
class DDSCSR:

    @staticmethod
    def description():
        return ['%5s%4s%4s' % ('BSYM', 'RST', 'EN'),'%5s%4s%4s' % ('----', '---', '---')]

    @staticmethod
    def decode(DDSCSR):

        FIELD_BSYM = (DDSCSR & STGPAT.DDSCSR_BSYM) >> STGPAT.DDSCSR_BSYM_OFFSET
        FIELD_RST = (DDSCSR & STGPAT.DDSCSR_RST) >> STGPAT.DDSCSR_RST_OFFSET
        FIELD_EN = (DDSCSR & STGPAT.DDSCSR_EN) >> STGPAT.DDSCSR_EN_OFFSET

        return ['%5s%4s%4s' % (ltoa(FIELD_BSYM)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class DDSDAT0:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDSDAT0):

        FIELD_DAT = (DDSDAT0 & STGPAT.DDSDAT0_DAT) >> STGPAT.DDSDAT0_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDSDAT1:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DDSDAT1):

        FIELD_DAT = (DDSDAT1 & STGPAT.DDSDAT1_DAT) >> STGPAT.DDSDAT1_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DDSINST:

    @staticmethod
    def description():
        return ['%4s%4s%5s' % ('SEL', 'RW', 'INST'),'%4s%4s%5s' % ('---', '---', '----')]

    @staticmethod
    def decode(DDSINST):

        FIELD_SEL = (DDSINST & STGPAT.DDSINST_SEL) >> STGPAT.DDSINST_SEL_OFFSET
        FIELD_RW = (DDSINST & STGPAT.DDSINST_RW) >> STGPAT.DDSINST_RW_OFFSET
        FIELD_INST = (DDSINST & STGPAT.DDSINST_INST) >> STGPAT.DDSINST_INST_OFFSET

        return ['%4s%4s%5s' % (ltoa(FIELD_SEL)[-1:],ltoa(FIELD_RW)[-1:],ltoa(FIELD_INST)[-2:])]

################################################################################
#
class DEV_ID:

    @staticmethod
    def description():
        return ['%8s' % ('CHIP_ID',),'%8s' % ('-------',)]

    @staticmethod
    def decode(DEV_ID):

        FIELD_CHIP_ID = (DEV_ID & SPEAR.DEV_ID_CHIP_ID) >> SPEAR.DEV_ID_CHIP_ID_OFFSET

        return ['%8s' % (ltoa(FIELD_CHIP_ID)[-3:])]

################################################################################
#
class DEV_REV:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('MAJOR_REV', 'MINOR_REV', 'BUILD_REV'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(DEV_REV):

        FIELD_MAJOR_REV = (DEV_REV & SPEAR.DEV_REV_MAJOR_REV) >> SPEAR.DEV_REV_MAJOR_REV_OFFSET
        FIELD_MINOR_REV = (DEV_REV & SPEAR.DEV_REV_MINOR_REV) >> SPEAR.DEV_REV_MINOR_REV_OFFSET
        FIELD_BUILD_REV = (DEV_REV & SPEAR.DEV_REV_BUILD_REV) >> SPEAR.DEV_REV_BUILD_REV_OFFSET

        return ['%10s%10s%10s' % (ltoa(FIELD_MAJOR_REV)[-1:],ltoa(FIELD_MINOR_REV)[-1:],ltoa(FIELD_BUILD_REV)[-1:])]

################################################################################
#
class DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('B1', 'N1', 'N0'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(DIAG):

        FIELD_B1 = (DIAG & SPEAR.DIAG_B1) >> SPEAR.DIAG_B1_OFFSET
        FIELD_N1 = (DIAG & SPEAR.DIAG_N1) >> SPEAR.DIAG_N1_OFFSET
        FIELD_N0 = (DIAG & SPEAR.DIAG_N0) >> SPEAR.DIAG_N0_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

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
class DMUX0:

    @staticmethod
    def description():
        return ['%4s%5s%5s%4s' % ('ENA', 'CHAN', 'GLBL', 'SEL'),'%4s%5s%5s%4s' % ('---', '----', '----', '---')]

    @staticmethod
    def decode(DMUX0):

        FIELD_ENA = (DMUX0 & SPEAR.DMUX0_ENA) >> SPEAR.DMUX0_ENA_OFFSET
        FIELD_CHAN = (DMUX0 & SPEAR.DMUX0_CHAN) >> SPEAR.DMUX0_CHAN_OFFSET
        FIELD_GLBL = (DMUX0 & SPEAR.DMUX0_GLBL) >> SPEAR.DMUX0_GLBL_OFFSET
        FIELD_SEL = (DMUX0 & SPEAR.DMUX0_SEL) >> SPEAR.DMUX0_SEL_OFFSET

        return ['%4s%5s%5s%4s' % (ltoa(FIELD_ENA)[-1:],ltoa(FIELD_CHAN)[-1:],ltoa(FIELD_GLBL)[-1:],ltoa(FIELD_SEL)[-2:])]

################################################################################
#
class DMUX1:

    @staticmethod
    def description():
        return ['%4s%5s%5s%4s' % ('ENA', 'CHAN', 'GLBL', 'SEL'),'%4s%5s%5s%4s' % ('---', '----', '----', '---')]

    @staticmethod
    def decode(DMUX1):

        FIELD_ENA = (DMUX1 & SPEAR.DMUX1_ENA) >> SPEAR.DMUX1_ENA_OFFSET
        FIELD_CHAN = (DMUX1 & SPEAR.DMUX1_CHAN) >> SPEAR.DMUX1_CHAN_OFFSET
        FIELD_GLBL = (DMUX1 & SPEAR.DMUX1_GLBL) >> SPEAR.DMUX1_GLBL_OFFSET
        FIELD_SEL = (DMUX1 & SPEAR.DMUX1_SEL) >> SPEAR.DMUX1_SEL_OFFSET

        return ['%4s%5s%5s%4s' % (ltoa(FIELD_ENA)[-1:],ltoa(FIELD_CHAN)[-1:],ltoa(FIELD_GLBL)[-1:],ltoa(FIELD_SEL)[-2:])]

################################################################################
#
class DRH_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('DAC_ERR', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(DRH_COR):

        FIELD_DAC_ERR = (DRH_COR & STGPAT.DRH_COR_DAC_ERR) >> STGPAT.DRH_COR_DAC_ERR_OFFSET
        FIELD_VAL = (DRH_COR & STGPAT.DRH_COR_VAL) >> STGPAT.DRH_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_DAC_ERR)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DRH_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DRH_REF):

        FIELD_VAL = (DRH_REF & STGPAT.DRH_REF_VAL) >> STGPAT.DRH_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DRL_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('DAC_ERR', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(DRL_COR):

        FIELD_DAC_ERR = (DRL_COR & STGPAT.DRL_COR_DAC_ERR) >> STGPAT.DRL_COR_DAC_ERR_OFFSET
        FIELD_VAL = (DRL_COR & STGPAT.DRL_COR_VAL) >> STGPAT.DRL_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_DAC_ERR)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DRL_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DRL_REF):

        FIELD_VAL = (DRL_REF & STGPAT.DRL_REF_VAL) >> STGPAT.DRL_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DRVH:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DRVH):

        FIELD_VAL = (DRVH & SPEAR.DRVH_VAL) >> SPEAR.DRVH_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DRVL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DRVL):

        FIELD_VAL = (DRVL & SPEAR.DRVL_VAL) >> SPEAR.DRVL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DRVR_MODE:

    @staticmethod
    def description():
        return ['%11s%5s%4s' % ('SS_CAL_ENA', 'SLEW', 'LEV'),'%11s%5s%4s' % ('----------', '----', '---')]

    @staticmethod
    def decode(DRVR_MODE):

        FIELD_SS_CAL_ENA = (DRVR_MODE & STGPAT.DRVR_MODE_SS_CAL_ENA) >> STGPAT.DRVR_MODE_SS_CAL_ENA_OFFSET
        FIELD_SLEW = (DRVR_MODE & STGPAT.DRVR_MODE_SLEW) >> STGPAT.DRVR_MODE_SLEW_OFFSET
        FIELD_LEV = (DRVR_MODE & STGPAT.DRVR_MODE_LEV) >> STGPAT.DRVR_MODE_LEV_OFFSET

        return ['%11s%5s%4s' % (ltoa(FIELD_SS_CAL_ENA)[-1:],ltoa(FIELD_SLEW)[-1:],ltoa(FIELD_LEV)[-1:])]

################################################################################
#
class DRVR_PWRCTL:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % ('SLEW7', 'BIAS7', 'SLEW6', 'BIAS6', 'SLEW5', 'BIAS5', 'SLEW4', 'BIAS4', 'SLEW3', 'BIAS3', 'SLEW2', 'BIAS2', 'SLEW1', 'BIAS1', 'SLEW0', 'BIAS0'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(DRVR_PWRCTL):

        FIELD_SLEW7 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW7) >> STGPAT.DRVR_PWRCTL_SLEW7_OFFSET
        FIELD_BIAS7 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS7) >> STGPAT.DRVR_PWRCTL_BIAS7_OFFSET
        FIELD_SLEW6 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW6) >> STGPAT.DRVR_PWRCTL_SLEW6_OFFSET
        FIELD_BIAS6 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS6) >> STGPAT.DRVR_PWRCTL_BIAS6_OFFSET
        FIELD_SLEW5 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW5) >> STGPAT.DRVR_PWRCTL_SLEW5_OFFSET
        FIELD_BIAS5 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS5) >> STGPAT.DRVR_PWRCTL_BIAS5_OFFSET
        FIELD_SLEW4 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW4) >> STGPAT.DRVR_PWRCTL_SLEW4_OFFSET
        FIELD_BIAS4 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS4) >> STGPAT.DRVR_PWRCTL_BIAS4_OFFSET
        FIELD_SLEW3 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW3) >> STGPAT.DRVR_PWRCTL_SLEW3_OFFSET
        FIELD_BIAS3 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS3) >> STGPAT.DRVR_PWRCTL_BIAS3_OFFSET
        FIELD_SLEW2 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW2) >> STGPAT.DRVR_PWRCTL_SLEW2_OFFSET
        FIELD_BIAS2 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS2) >> STGPAT.DRVR_PWRCTL_BIAS2_OFFSET
        FIELD_SLEW1 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW1) >> STGPAT.DRVR_PWRCTL_SLEW1_OFFSET
        FIELD_BIAS1 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS1) >> STGPAT.DRVR_PWRCTL_BIAS1_OFFSET
        FIELD_SLEW0 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_SLEW0) >> STGPAT.DRVR_PWRCTL_SLEW0_OFFSET
        FIELD_BIAS0 = (DRVR_PWRCTL & STGPAT.DRVR_PWRCTL_BIAS0) >> STGPAT.DRVR_PWRCTL_BIAS0_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_SLEW7)[-1:],ltoa(FIELD_BIAS7)[-1:],ltoa(FIELD_SLEW6)[-1:],ltoa(FIELD_BIAS6)[-1:],ltoa(FIELD_SLEW5)[-1:],ltoa(FIELD_BIAS5)[-1:],ltoa(FIELD_SLEW4)[-1:],ltoa(FIELD_BIAS4)[-1:],ltoa(FIELD_SLEW3)[-1:],ltoa(FIELD_BIAS3)[-1:],ltoa(FIELD_SLEW2)[-1:],ltoa(FIELD_BIAS2)[-1:],ltoa(FIELD_SLEW1)[-1:],ltoa(FIELD_BIAS1)[-1:],ltoa(FIELD_SLEW0)[-1:],ltoa(FIELD_BIAS0)[-1:])]

################################################################################
#
class DRV_ROUT:

    @staticmethod
    def description():
        return ['%7s%8s' % ('RO_SRC', 'RO_SINK'),'%7s%8s' % ('------', '-------')]

    @staticmethod
    def decode(DRV_ROUT):

        FIELD_RO_SRC = (DRV_ROUT & SPEAR.DRV_ROUT_RO_SRC) >> SPEAR.DRV_ROUT_RO_SRC_OFFSET
        FIELD_RO_SINK = (DRV_ROUT & SPEAR.DRV_ROUT_RO_SINK) >> SPEAR.DRV_ROUT_RO_SINK_OFFSET

        return ['%7s%8s' % (ltoa(FIELD_RO_SRC)[-1:],ltoa(FIELD_RO_SINK)[-1:])]

################################################################################
#
class DRV_TGMSK:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(DRV_TGMSK):

        FIELD_DAT = (DRV_TGMSK & SPEAR.DRV_TGMSK_DAT) >> SPEAR.DRV_TGMSK_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class DSPSOT_LEN:

    @staticmethod
    def description():
        return ['%4s%5s' % ('EN', 'LGTH'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(DSPSOT_LEN):

        FIELD_EN = (DSPSOT_LEN & STGPAT.DSPSOT_LEN_EN) >> STGPAT.DSPSOT_LEN_EN_OFFSET
        FIELD_LGTH = (DSPSOT_LEN & STGPAT.DSPSOT_LEN_LGTH) >> STGPAT.DSPSOT_LEN_LGTH_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_LGTH)[-3:])]

################################################################################
#
class DSPSOT_PTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSPSOT_PTR):

        FIELD_ADR = (DSPSOT_PTR & STGPAT.DSPSOT_PTR_ADR) >> STGPAT.DSPSOT_PTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DSP_CEN_CFG:

    @staticmethod
    def description():
        return ['%6s%5s%5s' % ('MSPEN', 'DSPG', 'DSPC'),'%6s%5s%5s' % ('-----', '----', '----')]

    @staticmethod
    def decode(DSP_CEN_CFG):

        FIELD_MSPEN = (DSP_CEN_CFG & STGPAT.DSP_CEN_CFG_MSPEN) >> STGPAT.DSP_CEN_CFG_MSPEN_OFFSET
        FIELD_DSPG = (DSP_CEN_CFG & STGPAT.DSP_CEN_CFG_DSPG) >> STGPAT.DSP_CEN_CFG_DSPG_OFFSET
        FIELD_DSPC = (DSP_CEN_CFG & STGPAT.DSP_CEN_CFG_DSPC) >> STGPAT.DSP_CEN_CFG_DSPC_OFFSET

        return ['%6s%5s%5s' % (ltoa(FIELD_MSPEN)[-1:],ltoa(FIELD_DSPG)[-1:],ltoa(FIELD_DSPC)[-1:])]

################################################################################
#
class DSP_CHN_CFG:

    @staticmethod
    def description():
        return ['%5s' % ('MSPG',),'%5s' % ('----',)]

    @staticmethod
    def decode(DSP_CHN_CFG):

        FIELD_MSPG = (DSP_CHN_CFG & STGPAT.DSP_CHN_CFG_MSPG) >> STGPAT.DSP_CHN_CFG_MSPG_OFFSET

        return ['%5s' % (ltoa(FIELD_MSPG)[-1:])]

################################################################################
#
class DSP_IPTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSP_IPTR):

        FIELD_ADR = (DSP_IPTR & STGPAT.DSP_IPTR_ADR) >> STGPAT.DSP_IPTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DSP_ISEG:

    @staticmethod
    def description():
        return ['%6s%4s' % ('FETCH', 'ADR'),'%6s%4s' % ('-----', '---')]

    @staticmethod
    def decode(DSP_ISEG):

        FIELD_FETCH = (DSP_ISEG & STGPAT.DSP_ISEG_FETCH) >> STGPAT.DSP_ISEG_FETCH_OFFSET
        FIELD_ADR = (DSP_ISEG & STGPAT.DSP_ISEG_ADR) >> STGPAT.DSP_ISEG_ADR_OFFSET

        return ['%6s%4s' % (ltoa(FIELD_FETCH)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class DSP_MEM:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(DSP_MEM):

        FIELD_DAT = (DSP_MEM & STGPAT.DSP_MEM_DAT) >> STGPAT.DSP_MEM_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class DSP_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DSP_MEM_P):

        FIELD_ADR = (DSP_MEM_P & STGPAT.DSP_MEM_P_ADR) >> STGPAT.DSP_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class DSP_SOC:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSP_SOC):

        FIELD_DAT = (DSP_SOC & STGPAT.DSP_SOC_DAT) >> STGPAT.DSP_SOC_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DSP_SOC_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DSP_SOC_P):

        FIELD_ADR = (DSP_SOC_P & STGPAT.DSP_SOC_P_ADR) >> STGPAT.DSP_SOC_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class DSP_STPC:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DSP_STPC):

        FIELD_DAT = (DSP_STPC & STGPAT.DSP_STPC_DAT) >> STGPAT.DSP_STPC_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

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
        return ['%9s%8s%8s%8s' % ('DBG_MODE', 'SAFE_EN', 'PMU_CON', 'DCL_CON'),'%9s%8s%8s%8s' % ('--------', '-------', '-------', '-------')]

    @staticmethod
    def decode(DUT_CONNECT):

        FIELD_DBG_MODE = (DUT_CONNECT & STGPAT.DUT_CONNECT_DBG_MODE) >> STGPAT.DUT_CONNECT_DBG_MODE_OFFSET
        FIELD_SAFE_EN = (DUT_CONNECT & STGPAT.DUT_CONNECT_SAFE_EN) >> STGPAT.DUT_CONNECT_SAFE_EN_OFFSET
        FIELD_PMU_CON = (DUT_CONNECT & STGPAT.DUT_CONNECT_PMU_CON) >> STGPAT.DUT_CONNECT_PMU_CON_OFFSET
        FIELD_DCL_CON = (DUT_CONNECT & STGPAT.DUT_CONNECT_DCL_CON) >> STGPAT.DUT_CONNECT_DCL_CON_OFFSET

        return ['%9s%8s%8s%8s' % (ltoa(FIELD_DBG_MODE)[-1:],ltoa(FIELD_SAFE_EN)[-1:],ltoa(FIELD_PMU_CON)[-1:],ltoa(FIELD_DCL_CON)[-1:])]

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
class EXTPLL_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%5s' % ('SYNC', 'ENA', 'UNLOCK', 'LOCK'),'%5s%4s%7s%5s' % ('----', '---', '------', '----')]

    @staticmethod
    def decode(EXTPLL_CSR):

        FIELD_SYNC = (EXTPLL_CSR & STGPAT.EXTPLL_CSR_SYNC) >> STGPAT.EXTPLL_CSR_SYNC_OFFSET
        FIELD_ENA = (EXTPLL_CSR & STGPAT.EXTPLL_CSR_ENA) >> STGPAT.EXTPLL_CSR_ENA_OFFSET
        FIELD_UNLOCK = (EXTPLL_CSR & STGPAT.EXTPLL_CSR_UNLOCK) >> STGPAT.EXTPLL_CSR_UNLOCK_OFFSET
        FIELD_LOCK = (EXTPLL_CSR & STGPAT.EXTPLL_CSR_LOCK) >> STGPAT.EXTPLL_CSR_LOCK_OFFSET

        return ['%5s%4s%7s%5s' % (ltoa(FIELD_SYNC)[-1:],ltoa(FIELD_ENA)[-1:],ltoa(FIELD_UNLOCK)[-1:],ltoa(FIELD_LOCK)[-1:])]

################################################################################
#
class EXT_TREF_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('DLY', 'PER', 'BYP'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(EXT_TREF_CSR):

        FIELD_DLY = (EXT_TREF_CSR & STGPAT.EXT_TREF_CSR_DLY) >> STGPAT.EXT_TREF_CSR_DLY_OFFSET
        FIELD_PER = (EXT_TREF_CSR & STGPAT.EXT_TREF_CSR_PER) >> STGPAT.EXT_TREF_CSR_PER_OFFSET
        FIELD_BYP = (EXT_TREF_CSR & STGPAT.EXT_TREF_CSR_BYP) >> STGPAT.EXT_TREF_CSR_BYP_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_DLY)[-2:],ltoa(FIELD_PER)[-2:],ltoa(FIELD_BYP)[-1:])]

################################################################################
#
class FCC_CSR:

    @staticmethod
    def description():
        return ['%4s%7s%11s%8s%11s%12s%11s%9s%10s%9s%6s%10s%9s' % ('SM', 'STPERR', 'ST_HALT_FL', 'ST_HALT', 'TRIG_RSVD2', 'TRIG_ON_CNT', 'TRIG_RSVD1', 'IF_RSVD2', 'IF_ON_CNT', 'IF_RSVD1', 'ST_FL', 'ST_ON_CNT', 'ST_RSVD1'),'%4s%7s%11s%8s%11s%12s%11s%9s%10s%9s%6s%10s%9s' % ('---', '------', '----------', '-------', '----------', '-----------', '----------', '--------', '---------', '--------', '-----', '---------', '--------')]

    @staticmethod
    def decode(FCC_CSR):

        FIELD_SM = (FCC_CSR & STGPAT.FCC_CSR_SM) >> STGPAT.FCC_CSR_SM_OFFSET
        FIELD_STPERR = (FCC_CSR & STGPAT.FCC_CSR_STPERR) >> STGPAT.FCC_CSR_STPERR_OFFSET
        FIELD_ST_HALT_FL = (FCC_CSR & STGPAT.FCC_CSR_ST_HALT_FL) >> STGPAT.FCC_CSR_ST_HALT_FL_OFFSET
        FIELD_ST_HALT = (FCC_CSR & STGPAT.FCC_CSR_ST_HALT) >> STGPAT.FCC_CSR_ST_HALT_OFFSET
        FIELD_TRIG_RSVD2 = (FCC_CSR & STGPAT.FCC_CSR_TRIG_RSVD2) >> STGPAT.FCC_CSR_TRIG_RSVD2_OFFSET
        FIELD_TRIG_ON_CNT = (FCC_CSR & STGPAT.FCC_CSR_TRIG_ON_CNT) >> STGPAT.FCC_CSR_TRIG_ON_CNT_OFFSET
        FIELD_TRIG_RSVD1 = (FCC_CSR & STGPAT.FCC_CSR_TRIG_RSVD1) >> STGPAT.FCC_CSR_TRIG_RSVD1_OFFSET
        FIELD_IF_RSVD2 = (FCC_CSR & STGPAT.FCC_CSR_IF_RSVD2) >> STGPAT.FCC_CSR_IF_RSVD2_OFFSET
        FIELD_IF_ON_CNT = (FCC_CSR & STGPAT.FCC_CSR_IF_ON_CNT) >> STGPAT.FCC_CSR_IF_ON_CNT_OFFSET
        FIELD_IF_RSVD1 = (FCC_CSR & STGPAT.FCC_CSR_IF_RSVD1) >> STGPAT.FCC_CSR_IF_RSVD1_OFFSET
        FIELD_ST_FL = (FCC_CSR & STGPAT.FCC_CSR_ST_FL) >> STGPAT.FCC_CSR_ST_FL_OFFSET
        FIELD_ST_ON_CNT = (FCC_CSR & STGPAT.FCC_CSR_ST_ON_CNT) >> STGPAT.FCC_CSR_ST_ON_CNT_OFFSET
        FIELD_ST_RSVD1 = (FCC_CSR & STGPAT.FCC_CSR_ST_RSVD1) >> STGPAT.FCC_CSR_ST_RSVD1_OFFSET

        return ['%4s%7s%11s%8s%11s%12s%11s%9s%10s%9s%6s%10s%9s' % (ltoa(FIELD_SM)[-1:],ltoa(FIELD_STPERR)[-1:],ltoa(FIELD_ST_HALT_FL)[-1:],ltoa(FIELD_ST_HALT)[-1:],ltoa(FIELD_TRIG_RSVD2)[-1:],ltoa(FIELD_TRIG_ON_CNT)[-1:],ltoa(FIELD_TRIG_RSVD1)[-1:],ltoa(FIELD_IF_RSVD2)[-1:],ltoa(FIELD_IF_ON_CNT)[-1:],ltoa(FIELD_IF_RSVD1)[-1:],ltoa(FIELD_ST_FL)[-1:],ltoa(FIELD_ST_ON_CNT)[-1:],ltoa(FIELD_ST_RSVD1)[-1:])]

################################################################################
#
class FCC_IFC:

    @staticmethod
    def description():
        return ['%9s' % ('CNT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(FCC_IFC):

        FIELD_CNT = (FCC_IFC & STGPAT.FCC_IFC_CNT) >> STGPAT.FCC_IFC_CNT_OFFSET

        return ['%9s' % (ltoa(FIELD_CNT)[-8:])]

################################################################################
#
class FCC_SOC:

    @staticmethod
    def description():
        return ['%9s' % ('CNT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(FCC_SOC):

        FIELD_CNT = (FCC_SOC & STGPAT.FCC_SOC_CNT) >> STGPAT.FCC_SOC_CNT_OFFSET

        return ['%9s' % (ltoa(FIELD_CNT)[-8:])]

################################################################################
#
class FCC_TRC:

    @staticmethod
    def description():
        return ['%9s' % ('CNT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(FCC_TRC):

        FIELD_CNT = (FCC_TRC & STGPAT.FCC_TRC_CNT) >> STGPAT.FCC_TRC_CNT_OFFSET

        return ['%9s' % (ltoa(FIELD_CNT)[-8:])]

################################################################################
#
class FCC_TSTCA:

    @staticmethod
    def description():
        return ['%9s' % ('CNT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(FCC_TSTCA):

        FIELD_CNT = (FCC_TSTCA & STGPAT.FCC_TSTCA_CNT) >> STGPAT.FCC_TSTCA_CNT_OFFSET

        return ['%9s' % (ltoa(FIELD_CNT)[-8:])]

################################################################################
#
class FCC_TSTCB:

    @staticmethod
    def description():
        return ['%9s' % ('CNT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(FCC_TSTCB):

        FIELD_CNT = (FCC_TSTCB & STGPAT.FCC_TSTCB_CNT) >> STGPAT.FCC_TSTCB_CNT_OFFSET

        return ['%9s' % (ltoa(FIELD_CNT)[-8:])]

################################################################################
#
class FEATURE:

    @staticmethod
    def description():
        return ['%4s%5s%8s' % ('SSC', 'MSPG', 'DEFAULT'),'%4s%5s%8s' % ('---', '----', '-------')]

    @staticmethod
    def decode(FEATURE):

        FIELD_SSC = (FEATURE & STGPAT.FEATURE_SSC) >> STGPAT.FEATURE_SSC_OFFSET
        FIELD_MSPG = (FEATURE & STGPAT.FEATURE_MSPG) >> STGPAT.FEATURE_MSPG_OFFSET
        FIELD_DEFAULT = (FEATURE & STGPAT.FEATURE_DEFAULT) >> STGPAT.FEATURE_DEFAULT_OFFSET

        return ['%4s%5s%8s' % (ltoa(FIELD_SSC)[-1:],ltoa(FIELD_MSPG)[-1:],ltoa(FIELD_DEFAULT)[-1:])]

################################################################################
#
class FI:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(FI):

        FIELD_VAL = (FI & SPEAR.FI_VAL) >> SPEAR.FI_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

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
class FV:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(FV):

        FIELD_VAL = (FV & SPEAR.FV_VAL) >> SPEAR.FV_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class GFC_FAIL_CNT:

    @staticmethod
    def description():
        return ['%5s%9s' % ('WRAP', 'VAL'),'%5s%9s' % ('----', '--------')]

    @staticmethod
    def decode(GFC_FAIL_CNT):

        FIELD_WRAP = (GFC_FAIL_CNT & STGPAT.GFC_FAIL_CNT_WRAP) >> STGPAT.GFC_FAIL_CNT_WRAP_OFFSET
        FIELD_VAL = (GFC_FAIL_CNT & STGPAT.GFC_FAIL_CNT_VAL) >> STGPAT.GFC_FAIL_CNT_VAL_OFFSET

        return ['%5s%9s' % (ltoa(FIELD_WRAP)[-1:],ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class GLBL_CTRL:

    @staticmethod
    def description():
        return ['%10s%14s%8s%6s%8s%9s' % ('RB_INVERT', 'CLK200_INVERT', 'LJC_FRC', 'RESET', 'PIPERST', 'VERN_OVR'),'%10s%14s%8s%6s%8s%9s' % ('---------', '-------------', '-------', '-----', '-------', '--------')]

    @staticmethod
    def decode(GLBL_CTRL):

        FIELD_RB_INVERT = (GLBL_CTRL & SPEAR.GLBL_CTRL_RB_INVERT) >> SPEAR.GLBL_CTRL_RB_INVERT_OFFSET
        FIELD_CLK200_INVERT = (GLBL_CTRL & SPEAR.GLBL_CTRL_CLK200_INVERT) >> SPEAR.GLBL_CTRL_CLK200_INVERT_OFFSET
        FIELD_LJC_FRC = (GLBL_CTRL & SPEAR.GLBL_CTRL_LJC_FRC) >> SPEAR.GLBL_CTRL_LJC_FRC_OFFSET
        FIELD_RESET = (GLBL_CTRL & SPEAR.GLBL_CTRL_RESET) >> SPEAR.GLBL_CTRL_RESET_OFFSET
        FIELD_PIPERST = (GLBL_CTRL & SPEAR.GLBL_CTRL_PIPERST) >> SPEAR.GLBL_CTRL_PIPERST_OFFSET
        FIELD_VERN_OVR = (GLBL_CTRL & SPEAR.GLBL_CTRL_VERN_OVR) >> SPEAR.GLBL_CTRL_VERN_OVR_OFFSET

        return ['%10s%14s%8s%6s%8s%9s' % (ltoa(FIELD_RB_INVERT)[-1:],ltoa(FIELD_CLK200_INVERT)[-1:],ltoa(FIELD_LJC_FRC)[-1:],ltoa(FIELD_RESET)[-1:],ltoa(FIELD_PIPERST)[-1:],ltoa(FIELD_VERN_OVR)[-1:])]

################################################################################
#
class GLBL_STAT:

    @staticmethod
    def description():
        return ['%9s%8s%10s' % ('LFSR_ERR', 'SPI_ERR', 'SPI_CKERR'),'%9s%8s%10s' % ('--------', '-------', '---------')]

    @staticmethod
    def decode(GLBL_STAT):

        FIELD_LFSR_ERR = (GLBL_STAT & SPEAR.GLBL_STAT_LFSR_ERR) >> SPEAR.GLBL_STAT_LFSR_ERR_OFFSET
        FIELD_SPI_ERR = (GLBL_STAT & SPEAR.GLBL_STAT_SPI_ERR) >> SPEAR.GLBL_STAT_SPI_ERR_OFFSET
        FIELD_SPI_CKERR = (GLBL_STAT & SPEAR.GLBL_STAT_SPI_CKERR) >> SPEAR.GLBL_STAT_SPI_CKERR_OFFSET

        return ['%9s%8s%10s' % (ltoa(FIELD_LFSR_ERR)[-1:],ltoa(FIELD_SPI_ERR)[-1:],ltoa(FIELD_SPI_CKERR)[-1:])]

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
class GWID_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(GWID_DAT):

        FIELD_DAT = (GWID_DAT & STGPAT.GWID_DAT_DAT) >> STGPAT.GWID_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class GWID_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(GWID_P):

        FIELD_PTR = (GWID_P & STGPAT.GWID_P_PTR) >> STGPAT.GWID_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-3:])]

################################################################################
#
class GWID_SCAN_DAT:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(GWID_SCAN_DAT):

        FIELD_DAT = (GWID_SCAN_DAT & STGPAT.GWID_SCAN_DAT_DAT) >> STGPAT.GWID_SCAN_DAT_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-2:])]

################################################################################
#
class HIST_ARM_CTR:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(HIST_ARM_CTR):

        FIELD_DAT = (HIST_ARM_CTR & STGPAT.HIST_ARM_CTR_DAT) >> STGPAT.HIST_ARM_CTR_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class HIST_CHI_CLO:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(HIST_CHI_CLO):

        FIELD_DAT = (HIST_CHI_CLO & STGPAT.HIST_CHI_CLO_DAT) >> STGPAT.HIST_CHI_CLO_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class HIST_CHI_CLO_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_CHI_CLO_P):

        FIELD_ADR = (HIST_CHI_CLO_P & STGPAT.HIST_CHI_CLO_P_ADR) >> STGPAT.HIST_CHI_CLO_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_CSR:

    @staticmethod
    def description():
        return ['%9s%4s%5s%4s%5s%4s' % ('MAX_FAIL', 'KAP', 'TRIG', 'ARM', 'WRAP', 'ALL'),'%9s%4s%5s%4s%5s%4s' % ('--------', '---', '----', '---', '----', '---')]

    @staticmethod
    def decode(HIST_CSR):

        FIELD_MAX_FAIL = (HIST_CSR & STGPAT.HIST_CSR_MAX_FAIL) >> STGPAT.HIST_CSR_MAX_FAIL_OFFSET
        FIELD_KAP = (HIST_CSR & STGPAT.HIST_CSR_KAP) >> STGPAT.HIST_CSR_KAP_OFFSET
        FIELD_TRIG = (HIST_CSR & STGPAT.HIST_CSR_TRIG) >> STGPAT.HIST_CSR_TRIG_OFFSET
        FIELD_ARM = (HIST_CSR & STGPAT.HIST_CSR_ARM) >> STGPAT.HIST_CSR_ARM_OFFSET
        FIELD_WRAP = (HIST_CSR & STGPAT.HIST_CSR_WRAP) >> STGPAT.HIST_CSR_WRAP_OFFSET
        FIELD_ALL = (HIST_CSR & STGPAT.HIST_CSR_ALL) >> STGPAT.HIST_CSR_ALL_OFFSET

        return ['%9s%4s%5s%4s%5s%4s' % (ltoa(FIELD_MAX_FAIL)[-1:],ltoa(FIELD_KAP)[-1:],ltoa(FIELD_TRIG)[-1:],ltoa(FIELD_ARM)[-1:],ltoa(FIELD_WRAP)[-1:],ltoa(FIELD_ALL)[-1:])]

################################################################################
#
class HIST_DSPGCNT:

    @staticmethod
    def description():
        return ['%7s' % ('DAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(HIST_DSPGCNT):

        FIELD_DAT = (HIST_DSPGCNT & STGPAT.HIST_DSPGCNT_DAT) >> STGPAT.HIST_DSPGCNT_DAT_OFFSET

        return ['%7s' % (ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class HIST_DSPGCNT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_DSPGCNT_P):

        FIELD_ADR = (HIST_DSPGCNT_P & STGPAT.HIST_DSPGCNT_P_ADR) >> STGPAT.HIST_DSPGCNT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_DSPG_RSPG_ADR:

    @staticmethod
    def description():
        return ['%5s%5s' % ('DSPG', 'RSPG'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(HIST_DSPG_RSPG_ADR):

        FIELD_DSPG = (HIST_DSPG_RSPG_ADR & STGPAT.HIST_DSPG_RSPG_ADR_DSPG) >> STGPAT.HIST_DSPG_RSPG_ADR_DSPG_OFFSET
        FIELD_RSPG = (HIST_DSPG_RSPG_ADR & STGPAT.HIST_DSPG_RSPG_ADR_RSPG) >> STGPAT.HIST_DSPG_RSPG_ADR_RSPG_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_DSPG)[-2:],ltoa(FIELD_RSPG)[-3:])]

################################################################################
#
class HIST_DSPG_RSPG_ADR_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_DSPG_RSPG_ADR_P):

        FIELD_ADR = (HIST_DSPG_RSPG_ADR_P & STGPAT.HIST_DSPG_RSPG_ADR_P_ADR) >> STGPAT.HIST_DSPG_RSPG_ADR_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_FAILDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(HIST_FAILDAT):

        FIELD_DAT = (HIST_FAILDAT & STGPAT.HIST_FAILDAT_DAT) >> STGPAT.HIST_FAILDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class HIST_FAILDAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_FAILDAT_P):

        FIELD_ADR = (HIST_FAILDAT_P & STGPAT.HIST_FAILDAT_P_ADR) >> STGPAT.HIST_FAILDAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_FAILS:

    @staticmethod
    def description():
        return ['%12s%9s%9s' % ('FAIL_CNT_EN', 'FAIL_IGF', 'FAIL_GLB'),'%12s%9s%9s' % ('-----------', '--------', '--------')]

    @staticmethod
    def decode(HIST_FAILS):

        FIELD_FAIL_CNT_EN = (HIST_FAILS & STGPAT.HIST_FAILS_FAIL_CNT_EN) >> STGPAT.HIST_FAILS_FAIL_CNT_EN_OFFSET
        FIELD_FAIL_IGF = (HIST_FAILS & STGPAT.HIST_FAILS_FAIL_IGF) >> STGPAT.HIST_FAILS_FAIL_IGF_OFFSET
        FIELD_FAIL_GLB = (HIST_FAILS & STGPAT.HIST_FAILS_FAIL_GLB) >> STGPAT.HIST_FAILS_FAIL_GLB_OFFSET

        return ['%12s%9s%9s' % (ltoa(FIELD_FAIL_CNT_EN)[-1:],ltoa(FIELD_FAIL_IGF)[-1:],ltoa(FIELD_FAIL_GLB)[-1:])]

################################################################################
#
class HIST_FAILS_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_FAILS_P):

        FIELD_ADR = (HIST_FAILS_P & STGPAT.HIST_FAILS_P_ADR) >> STGPAT.HIST_FAILS_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_MSPGADR:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_MSPGADR):

        FIELD_DAT = (HIST_MSPGADR & STGPAT.HIST_MSPGADR_DAT) >> STGPAT.HIST_MSPGADR_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class HIST_MSPGADR_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_MSPGADR_P):

        FIELD_ADR = (HIST_MSPGADR_P & STGPAT.HIST_MSPGADR_P_ADR) >> STGPAT.HIST_MSPGADR_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_PATDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(HIST_PATDAT):

        FIELD_DAT = (HIST_PATDAT & STGPAT.HIST_PATDAT_DAT) >> STGPAT.HIST_PATDAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class HIST_PATDAT_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(HIST_PATDAT_P):

        FIELD_ADR = (HIST_PATDAT_P & STGPAT.HIST_PATDAT_P_ADR) >> STGPAT.HIST_PATDAT_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class HIST_PVPGADR:

    @staticmethod
    def description():
        return ['%9s%9s' % ('DC_STATE', 'PVPGADR'),'%9s%9s' % ('--------', '--------')]

    @staticmethod
    def decode(HIST_PVPGADR):

        FIELD_DC_STATE = (HIST_PVPGADR & STGPAT.HIST_PVPGADR_DC_STATE) >> STGPAT.HIST_PVPGADR_DC_STATE_OFFSET
        FIELD_PVPGADR = (HIST_PVPGADR & STGPAT.HIST_PVPGADR_PVPGADR) >> STGPAT.HIST_PVPGADR_PVPGADR_OFFSET

        return ['%9s%9s' % (ltoa(FIELD_DC_STATE)[-1:],ltoa(FIELD_PVPGADR)[-8:])]

################################################################################
#
class HIST_PVPGADR_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_PVPGADR_P):

        FIELD_ADR = (HIST_PVPGADR_P & STGPAT.HIST_PVPGADR_P_ADR) >> STGPAT.HIST_PVPGADR_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_TCI_MSP:

    @staticmethod
    def description():
        return ['%7s%4s' % ('MSP_EN', 'TCI'),'%7s%4s' % ('------', '---')]

    @staticmethod
    def decode(HIST_TCI_MSP):

        FIELD_MSP_EN = (HIST_TCI_MSP & STGPAT.HIST_TCI_MSP_MSP_EN) >> STGPAT.HIST_TCI_MSP_MSP_EN_OFFSET
        FIELD_TCI = (HIST_TCI_MSP & STGPAT.HIST_TCI_MSP_TCI) >> STGPAT.HIST_TCI_MSP_TCI_OFFSET

        return ['%7s%4s' % (ltoa(FIELD_MSP_EN)[-1:],ltoa(FIELD_TCI)[-1:])]

################################################################################
#
class HIST_TCI_MSP_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_TCI_MSP_P):

        FIELD_ADR = (HIST_TCI_MSP_P & STGPAT.HIST_TCI_MSP_P_ADR) >> STGPAT.HIST_TCI_MSP_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_TSADR:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_TSADR):

        FIELD_DAT = (HIST_TSADR & STGPAT.HIST_TSADR_DAT) >> STGPAT.HIST_TSADR_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-2:])]

################################################################################
#
class HIST_TSADR_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_TSADR_P):

        FIELD_ADR = (HIST_TSADR_P & STGPAT.HIST_TSADR_P_ADR) >> STGPAT.HIST_TSADR_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_TSTC:

    @staticmethod
    def description():
        return ['%9s' % ('TSTC',),'%9s' % ('--------',)]

    @staticmethod
    def decode(HIST_TSTC):

        FIELD_TSTC = (HIST_TSTC & STGPAT.HIST_TSTC_TSTC) >> STGPAT.HIST_TSTC_TSTC_OFFSET

        return ['%9s' % (ltoa(FIELD_TSTC)[-8:])]

################################################################################
#
class HIST_TSTC_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(HIST_TSTC_P):

        FIELD_ADR = (HIST_TSTC_P & STGPAT.HIST_TSTC_P_ADR) >> STGPAT.HIST_TSTC_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HIST_WADR:

    @staticmethod
    def description():
        return ['%5s%5s%4s' % ('WRTN', 'WRAP', 'ADR'),'%5s%5s%4s' % ('----', '----', '---')]

    @staticmethod
    def decode(HIST_WADR):

        FIELD_WRTN = (HIST_WADR & STGPAT.HIST_WADR_WRTN) >> STGPAT.HIST_WADR_WRTN_OFFSET
        FIELD_WRAP = (HIST_WADR & STGPAT.HIST_WADR_WRAP) >> STGPAT.HIST_WADR_WRAP_OFFSET
        FIELD_ADR = (HIST_WADR & STGPAT.HIST_WADR_ADR) >> STGPAT.HIST_WADR_ADR_OFFSET

        return ['%5s%5s%4s' % (ltoa(FIELD_WRTN)[-1:],ltoa(FIELD_WRAP)[-1:],ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class HS_MODE:

    @staticmethod
    def description():
        return ['%8s' % ('HS_MODE',),'%8s' % ('-------',)]

    @staticmethod
    def decode(HS_MODE):

        FIELD_HS_MODE = (HS_MODE & STGPAT.HS_MODE_HS_MODE) >> STGPAT.HS_MODE_HS_MODE_OFFSET

        return ['%8s' % (ltoa(FIELD_HS_MODE)[-1:])]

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
class IOE_TGMSK:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(IOE_TGMSK):

        FIELD_DAT = (IOE_TGMSK & SPEAR.IOE_TGMSK_DAT) >> SPEAR.IOE_TGMSK_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ITRG_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % ('ERRB', 'ERRA', 'DLYIP', 'ARMED', 'BUSY', 'CTRM', 'CTR', 'DLY'),'%5s%5s%6s%6s%5s%5s%4s%6s' % ('----', '----', '-----', '-----', '----', '----', '---', '-----')]

    @staticmethod
    def decode(ITRG_CSR):

        FIELD_ERRB = (ITRG_CSR & CPIN.ITRG_CSR_ERRB) >> CPIN.ITRG_CSR_ERRB_OFFSET
        FIELD_ERRA = (ITRG_CSR & CPIN.ITRG_CSR_ERRA) >> CPIN.ITRG_CSR_ERRA_OFFSET
        FIELD_DLYIP = (ITRG_CSR & CPIN.ITRG_CSR_DLYIP) >> CPIN.ITRG_CSR_DLYIP_OFFSET
        FIELD_ARMED = (ITRG_CSR & CPIN.ITRG_CSR_ARMED) >> CPIN.ITRG_CSR_ARMED_OFFSET
        FIELD_BUSY = (ITRG_CSR & CPIN.ITRG_CSR_BUSY) >> CPIN.ITRG_CSR_BUSY_OFFSET
        FIELD_CTRM = (ITRG_CSR & CPIN.ITRG_CSR_CTRM) >> CPIN.ITRG_CSR_CTRM_OFFSET
        FIELD_CTR = (ITRG_CSR & CPIN.ITRG_CSR_CTR) >> CPIN.ITRG_CSR_CTR_OFFSET
        FIELD_DLY = (ITRG_CSR & CPIN.ITRG_CSR_DLY) >> CPIN.ITRG_CSR_DLY_OFFSET

        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % (ltoa(FIELD_ERRB)[-1:],ltoa(FIELD_ERRA)[-1:],ltoa(FIELD_DLYIP)[-1:],ltoa(FIELD_ARMED)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CTRM)[-1:],ltoa(FIELD_CTR)[-1:],ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class ITRG_CSR_P:

    @staticmethod
    def description():
        return ['%4s%6s%4s' % ('MAX', 'ENEVA', 'NUM'),'%4s%6s%4s' % ('---', '-----', '---')]

    @staticmethod
    def decode(ITRG_CSR_P):

        FIELD_MAX = (ITRG_CSR_P & CPIN.ITRG_CSR_P_MAX) >> CPIN.ITRG_CSR_P_MAX_OFFSET
        FIELD_ENEVA = (ITRG_CSR_P & CPIN.ITRG_CSR_P_ENEVA) >> CPIN.ITRG_CSR_P_ENEVA_OFFSET
        FIELD_NUM = (ITRG_CSR_P & CPIN.ITRG_CSR_P_NUM) >> CPIN.ITRG_CSR_P_NUM_OFFSET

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
class KAPVEC_LEN:

    @staticmethod
    def description():
        return ['%4s%5s' % ('EN', 'LGTH'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(KAPVEC_LEN):

        FIELD_EN = (KAPVEC_LEN & STGPAT.KAPVEC_LEN_EN) >> STGPAT.KAPVEC_LEN_EN_OFFSET
        FIELD_LGTH = (KAPVEC_LEN & STGPAT.KAPVEC_LEN_LGTH) >> STGPAT.KAPVEC_LEN_LGTH_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_LGTH)[-3:])]

################################################################################
#
class KAPVEC_PTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(KAPVEC_PTR):

        FIELD_ADR = (KAPVEC_PTR & STGPAT.KAPVEC_PTR_ADR) >> STGPAT.KAPVEC_PTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class KAP_IPTR:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(KAP_IPTR):

        FIELD_ADR = (KAP_IPTR & STGPAT.KAP_IPTR_ADR) >> STGPAT.KAP_IPTR_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class KAP_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(KAP_MEM):

        FIELD_DAT = (KAP_MEM & STGPAT.KAP_MEM_DAT) >> STGPAT.KAP_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class KAP_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(KAP_MEM_P):

        FIELD_ADR = (KAP_MEM_P & STGPAT.KAP_MEM_P_ADR) >> STGPAT.KAP_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class LFSR:

    @staticmethod
    def description():
        return ['%5s' % ('SEED',),'%5s' % ('----',)]

    @staticmethod
    def decode(LFSR):

        FIELD_SEED = (LFSR & SPEAR.LFSR_SEED) >> SPEAR.LFSR_SEED_OFFSET

        return ['%5s' % (ltoa(FIELD_SEED)[-4:])]

################################################################################
#
class LST_XFER:

    @staticmethod
    def description():
        return ['%4s%5s%5s' % ('CMD', 'RSRC', 'ADDR'),'%4s%5s%5s' % ('---', '----', '----')]

    @staticmethod
    def decode(LST_XFER):

        FIELD_CMD = (LST_XFER & SPEAR.LST_XFER_CMD) >> SPEAR.LST_XFER_CMD_OFFSET
        FIELD_RSRC = (LST_XFER & SPEAR.LST_XFER_RSRC) >> SPEAR.LST_XFER_RSRC_OFFSET
        FIELD_ADDR = (LST_XFER & SPEAR.LST_XFER_ADDR) >> SPEAR.LST_XFER_ADDR_OFFSET

        return ['%4s%5s%5s' % (ltoa(FIELD_CMD)[-1:],ltoa(FIELD_RSRC)[-1:],ltoa(FIELD_ADDR)[-2:])]

################################################################################
#
class LVL_CAL:

    @staticmethod
    def description():
        return ['%5s%6s' % ('GAIN', 'DAC'),'%5s%6s' % ('----', '-----')]

    @staticmethod
    def decode(LVL_CAL):

        FIELD_GAIN = (LVL_CAL & STGPAT.LVL_CAL_GAIN) >> STGPAT.LVL_CAL_GAIN_OFFSET
        FIELD_DAC = (LVL_CAL & STGPAT.LVL_CAL_DAC) >> STGPAT.LVL_CAL_DAC_OFFSET

        return ['%5s%6s' % (ltoa(FIELD_GAIN)[-3:],ltoa(FIELD_DAC)[-5:])]

################################################################################
#
class LVL_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(LVL_CAL_P):

        FIELD_ADR = (LVL_CAL_P & STGPAT.LVL_CAL_P_ADR) >> STGPAT.LVL_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class LVL_CAL_SS:

    @staticmethod
    def description():
        return ['%5s%6s' % ('GAIN', 'DAC'),'%5s%6s' % ('----', '-----')]

    @staticmethod
    def decode(LVL_CAL_SS):

        FIELD_GAIN = (LVL_CAL_SS & STGPAT.LVL_CAL_SS_GAIN) >> STGPAT.LVL_CAL_SS_GAIN_OFFSET
        FIELD_DAC = (LVL_CAL_SS & STGPAT.LVL_CAL_SS_DAC) >> STGPAT.LVL_CAL_SS_DAC_OFFSET

        return ['%5s%6s' % (ltoa(FIELD_GAIN)[-3:],ltoa(FIELD_DAC)[-5:])]

################################################################################
#
class LVL_CAL_SS_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(LVL_CAL_SS_P):

        FIELD_ADR = (LVL_CAL_SS_P & STGPAT.LVL_CAL_SS_P_ADR) >> STGPAT.LVL_CAL_SS_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class LVL_STATUS:

    @staticmethod
    def description():
        return ['%8s%8s%8s%9s%9s' % ('PE_BERR', 'CAL_ERR', 'PE_BUSY', 'ADC_BUSY', 'DAC_BUSY'),'%8s%8s%8s%9s%9s' % ('-------', '-------', '-------', '--------', '--------')]

    @staticmethod
    def decode(LVL_STATUS):

        FIELD_PE_BERR = (LVL_STATUS & STGPAT.LVL_STATUS_PE_BERR) >> STGPAT.LVL_STATUS_PE_BERR_OFFSET
        FIELD_CAL_ERR = (LVL_STATUS & STGPAT.LVL_STATUS_CAL_ERR) >> STGPAT.LVL_STATUS_CAL_ERR_OFFSET
        FIELD_PE_BUSY = (LVL_STATUS & STGPAT.LVL_STATUS_PE_BUSY) >> STGPAT.LVL_STATUS_PE_BUSY_OFFSET
        FIELD_ADC_BUSY = (LVL_STATUS & STGPAT.LVL_STATUS_ADC_BUSY) >> STGPAT.LVL_STATUS_ADC_BUSY_OFFSET
        FIELD_DAC_BUSY = (LVL_STATUS & STGPAT.LVL_STATUS_DAC_BUSY) >> STGPAT.LVL_STATUS_DAC_BUSY_OFFSET

        return ['%8s%8s%8s%9s%9s' % (ltoa(FIELD_PE_BERR)[-1:],ltoa(FIELD_CAL_ERR)[-1:],ltoa(FIELD_PE_BUSY)[-1:],ltoa(FIELD_ADC_BUSY)[-1:],ltoa(FIELD_DAC_BUSY)[-1:])]

################################################################################
#
class MOON_REF50_CNT:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MSYNC_EN', 'CVAL'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(MOON_REF50_CNT):

        FIELD_MSYNC_EN = (MOON_REF50_CNT & STGPAT.MOON_REF50_CNT_MSYNC_EN) >> STGPAT.MOON_REF50_CNT_MSYNC_EN_OFFSET
        FIELD_CVAL = (MOON_REF50_CNT & STGPAT.MOON_REF50_CNT_CVAL) >> STGPAT.MOON_REF50_CNT_CVAL_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MSYNC_EN)[-1:],ltoa(FIELD_CVAL)[-4:])]

################################################################################
#
class MSPVEC_LEN:

    @staticmethod
    def description():
        return ['%4s%5s' % ('EN', 'LGTH'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(MSPVEC_LEN):

        FIELD_EN = (MSPVEC_LEN & STGPAT.MSPVEC_LEN_EN) >> STGPAT.MSPVEC_LEN_EN_OFFSET
        FIELD_LGTH = (MSPVEC_LEN & STGPAT.MSPVEC_LEN_LGTH) >> STGPAT.MSPVEC_LEN_LGTH_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_LGTH)[-3:])]

################################################################################
#
class MSPVEC_PTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MSPVEC_PTR):

        FIELD_ADR = (MSPVEC_PTR & STGPAT.MSPVEC_PTR_ADR) >> STGPAT.MSPVEC_PTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class MSP_CHN_CFG:

    @staticmethod
    def description():
        return ['%8s%6s%4s%4s' % ('MSPGBSY', 'MSPID', 'PVG', 'CHN'),'%8s%6s%4s%4s' % ('-------', '-----', '---', '---')]

    @staticmethod
    def decode(MSP_CHN_CFG):

        FIELD_MSPGBSY = (MSP_CHN_CFG & STGPAT.MSP_CHN_CFG_MSPGBSY) >> STGPAT.MSP_CHN_CFG_MSPGBSY_OFFSET
        FIELD_MSPID = (MSP_CHN_CFG & STGPAT.MSP_CHN_CFG_MSPID) >> STGPAT.MSP_CHN_CFG_MSPID_OFFSET
        FIELD_PVG = (MSP_CHN_CFG & STGPAT.MSP_CHN_CFG_PVG) >> STGPAT.MSP_CHN_CFG_PVG_OFFSET
        FIELD_CHN = (MSP_CHN_CFG & STGPAT.MSP_CHN_CFG_CHN) >> STGPAT.MSP_CHN_CFG_CHN_OFFSET

        return ['%8s%6s%4s%4s' % (ltoa(FIELD_MSPGBSY)[-1:],ltoa(FIELD_MSPID)[-1:],ltoa(FIELD_PVG)[-1:],ltoa(FIELD_CHN)[-1:])]

################################################################################
#
class MSP_FRAME:

    @staticmethod
    def description():
        return ['%5s%5s' % ('CTR', 'LGTH'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(MSP_FRAME):

        FIELD_CTR = (MSP_FRAME & STGPAT.MSP_FRAME_CTR) >> STGPAT.MSP_FRAME_CTR_OFFSET
        FIELD_LGTH = (MSP_FRAME & STGPAT.MSP_FRAME_LGTH) >> STGPAT.MSP_FRAME_LGTH_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_CTR)[-4:],ltoa(FIELD_LGTH)[-4:])]

################################################################################
#
class MSP_IPTR:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(MSP_IPTR):

        FIELD_ADR = (MSP_IPTR & STGPAT.MSP_IPTR_ADR) >> STGPAT.MSP_IPTR_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class MSP_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(MSP_MEM):

        FIELD_DAT = (MSP_MEM & STGPAT.MSP_MEM_DAT) >> STGPAT.MSP_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class MSP_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(MSP_MEM_P):

        FIELD_ADR = (MSP_MEM_P & STGPAT.MSP_MEM_P_ADR) >> STGPAT.MSP_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class MSP_STAT:

    @staticmethod
    def description():
        return ['%10s%6s%7s%8s%5s%5s%4s%5s%8s' % ('TRUE_FAIL', 'LP_TO', 'RPT_TO', 'MTCH_TO', 'DDUT', 'MBSY', 'FRM', 'SEQF', 'SEQ_FLG'),'%10s%6s%7s%8s%5s%5s%4s%5s%8s' % ('---------', '-----', '------', '-------', '----', '----', '---', '----', '-------')]

    @staticmethod
    def decode(MSP_STAT):

        FIELD_TRUE_FAIL = (MSP_STAT & STGPAT.MSP_STAT_TRUE_FAIL) >> STGPAT.MSP_STAT_TRUE_FAIL_OFFSET
        FIELD_LP_TO = (MSP_STAT & STGPAT.MSP_STAT_LP_TO) >> STGPAT.MSP_STAT_LP_TO_OFFSET
        FIELD_RPT_TO = (MSP_STAT & STGPAT.MSP_STAT_RPT_TO) >> STGPAT.MSP_STAT_RPT_TO_OFFSET
        FIELD_MTCH_TO = (MSP_STAT & STGPAT.MSP_STAT_MTCH_TO) >> STGPAT.MSP_STAT_MTCH_TO_OFFSET
        FIELD_DDUT = (MSP_STAT & STGPAT.MSP_STAT_DDUT) >> STGPAT.MSP_STAT_DDUT_OFFSET
        FIELD_MBSY = (MSP_STAT & STGPAT.MSP_STAT_MBSY) >> STGPAT.MSP_STAT_MBSY_OFFSET
        FIELD_FRM = (MSP_STAT & STGPAT.MSP_STAT_FRM) >> STGPAT.MSP_STAT_FRM_OFFSET
        FIELD_SEQF = (MSP_STAT & STGPAT.MSP_STAT_SEQF) >> STGPAT.MSP_STAT_SEQF_OFFSET
        FIELD_SEQ_FLG = (MSP_STAT & STGPAT.MSP_STAT_SEQ_FLG) >> STGPAT.MSP_STAT_SEQ_FLG_OFFSET

        return ['%10s%6s%7s%8s%5s%5s%4s%5s%8s' % (ltoa(FIELD_TRUE_FAIL)[-1:],ltoa(FIELD_LP_TO)[-1:],ltoa(FIELD_RPT_TO)[-1:],ltoa(FIELD_MTCH_TO)[-1:],ltoa(FIELD_DDUT)[-1:],ltoa(FIELD_MBSY)[-1:],ltoa(FIELD_FRM)[-1:],ltoa(FIELD_SEQF)[-1:],ltoa(FIELD_SEQ_FLG)[-2:])]

################################################################################
#
class MSYNC_DLY:

    @staticmethod
    def description():
        return ['%5s' % ('DLY',),'%5s' % ('----',)]

    @staticmethod
    def decode(MSYNC_DLY):

        FIELD_DLY = (MSYNC_DLY & STGPAT.MSYNC_DLY_DLY) >> STGPAT.MSYNC_DLY_DLY_OFFSET

        return ['%5s' % (ltoa(FIELD_DLY)[-4:])]

################################################################################
#
class PAT_RST:

    @staticmethod
    def description():
        return ['%7s%11s%10s%7s%11s%11s%11s%9s' % ('ULCK50', 'TGPEIF_TRI', 'MAINT_ZQS', 'DO_ZQS', 'TGPEPF_RST', 'TGPEPH_RST', 'TGPEIF_RST', 'MEMC_RST'),'%7s%11s%10s%7s%11s%11s%11s%9s' % ('------', '----------', '---------', '------', '----------', '----------', '----------', '--------')]

    @staticmethod
    def decode(PAT_RST):

        FIELD_ULCK50 = (PAT_RST & STGPAT.PAT_RST_ULCK50) >> STGPAT.PAT_RST_ULCK50_OFFSET
        FIELD_TGPEIF_TRI = (PAT_RST & STGPAT.PAT_RST_TGPEIF_TRI) >> STGPAT.PAT_RST_TGPEIF_TRI_OFFSET
        FIELD_MAINT_ZQS = (PAT_RST & STGPAT.PAT_RST_MAINT_ZQS) >> STGPAT.PAT_RST_MAINT_ZQS_OFFSET
        FIELD_DO_ZQS = (PAT_RST & STGPAT.PAT_RST_DO_ZQS) >> STGPAT.PAT_RST_DO_ZQS_OFFSET
        FIELD_TGPEPF_RST = (PAT_RST & STGPAT.PAT_RST_TGPEPF_RST) >> STGPAT.PAT_RST_TGPEPF_RST_OFFSET
        FIELD_TGPEPH_RST = (PAT_RST & STGPAT.PAT_RST_TGPEPH_RST) >> STGPAT.PAT_RST_TGPEPH_RST_OFFSET
        FIELD_TGPEIF_RST = (PAT_RST & STGPAT.PAT_RST_TGPEIF_RST) >> STGPAT.PAT_RST_TGPEIF_RST_OFFSET
        FIELD_MEMC_RST = (PAT_RST & STGPAT.PAT_RST_MEMC_RST) >> STGPAT.PAT_RST_MEMC_RST_OFFSET

        return ['%7s%11s%10s%7s%11s%11s%11s%9s' % (ltoa(FIELD_ULCK50)[-1:],ltoa(FIELD_TGPEIF_TRI)[-1:],ltoa(FIELD_MAINT_ZQS)[-1:],ltoa(FIELD_DO_ZQS)[-1:],ltoa(FIELD_TGPEPF_RST)[-1:],ltoa(FIELD_TGPEPH_RST)[-1:],ltoa(FIELD_TGPEIF_RST)[-1:],ltoa(FIELD_MEMC_RST)[-1:])]

################################################################################
#
class PAT_SEL:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%4s%4s%4s' % ('PS7', 'PS6', 'PS5', 'PS4', 'PS3', 'PS2', 'PS1', 'PS0'),'%4s%4s%4s%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(PAT_SEL):

        FIELD_PS7 = (PAT_SEL & STGPAT.PAT_SEL_PS7) >> STGPAT.PAT_SEL_PS7_OFFSET
        FIELD_PS6 = (PAT_SEL & STGPAT.PAT_SEL_PS6) >> STGPAT.PAT_SEL_PS6_OFFSET
        FIELD_PS5 = (PAT_SEL & STGPAT.PAT_SEL_PS5) >> STGPAT.PAT_SEL_PS5_OFFSET
        FIELD_PS4 = (PAT_SEL & STGPAT.PAT_SEL_PS4) >> STGPAT.PAT_SEL_PS4_OFFSET
        FIELD_PS3 = (PAT_SEL & STGPAT.PAT_SEL_PS3) >> STGPAT.PAT_SEL_PS3_OFFSET
        FIELD_PS2 = (PAT_SEL & STGPAT.PAT_SEL_PS2) >> STGPAT.PAT_SEL_PS2_OFFSET
        FIELD_PS1 = (PAT_SEL & STGPAT.PAT_SEL_PS1) >> STGPAT.PAT_SEL_PS1_OFFSET
        FIELD_PS0 = (PAT_SEL & STGPAT.PAT_SEL_PS0) >> STGPAT.PAT_SEL_PS0_OFFSET

        return ['%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_PS7)[-1:],ltoa(FIELD_PS6)[-1:],ltoa(FIELD_PS5)[-1:],ltoa(FIELD_PS4)[-1:],ltoa(FIELD_PS3)[-1:],ltoa(FIELD_PS2)[-1:],ltoa(FIELD_PS1)[-1:],ltoa(FIELD_PS0)[-1:])]

################################################################################
#
class PAT_SEL_CFG:

    @staticmethod
    def description():
        return ['%8s' % ('HLD_TSA',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAT_SEL_CFG):

        FIELD_HLD_TSA = (PAT_SEL_CFG & STGPAT.PAT_SEL_CFG_HLD_TSA) >> STGPAT.PAT_SEL_CFG_HLD_TSA_OFFSET

        return ['%8s' % (ltoa(FIELD_HLD_TSA)[-1:])]

################################################################################
#
class PAT_SEL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PAT_SEL_P):

        FIELD_ADR = (PAT_SEL_P & STGPAT.PAT_SEL_P_ADR) >> STGPAT.PAT_SEL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class PAT_START_CLK_CNT:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAT_START_CLK_CNT):

        FIELD_VAL = (PAT_START_CLK_CNT & STGPAT.PAT_START_CLK_CNT_VAL) >> STGPAT.PAT_START_CLK_CNT_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PAT_START_CSR:

    @staticmethod
    def description():
        return ['%6s%5s' % ('PSCTR', 'MOON'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(PAT_START_CSR):

        FIELD_PSCTR = (PAT_START_CSR & STGPAT.PAT_START_CSR_PSCTR) >> STGPAT.PAT_START_CSR_PSCTR_OFFSET
        FIELD_MOON = (PAT_START_CSR & STGPAT.PAT_START_CSR_MOON) >> STGPAT.PAT_START_CSR_MOON_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_PSCTR)[-1:],ltoa(FIELD_MOON)[-1:])]

################################################################################
#
class PAT_START_INST_T0:

    @staticmethod
    def description():
        return ['%4s%5s' % ('SLT', 'DAT'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(PAT_START_INST_T0):

        FIELD_SLT = (PAT_START_INST_T0 & STGPAT.PAT_START_INST_T0_SLT) >> STGPAT.PAT_START_INST_T0_SLT_OFFSET
        FIELD_DAT = (PAT_START_INST_T0 & STGPAT.PAT_START_INST_T0_DAT) >> STGPAT.PAT_START_INST_T0_DAT_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_SLT)[-1:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class PAT_START_MOON_CNT:

    @staticmethod
    def description():
        return ['%9s%6s' % ('MSYNC_EN', 'VAL'),'%9s%6s' % ('--------', '-----')]

    @staticmethod
    def decode(PAT_START_MOON_CNT):

        FIELD_MSYNC_EN = (PAT_START_MOON_CNT & STGPAT.PAT_START_MOON_CNT_MSYNC_EN) >> STGPAT.PAT_START_MOON_CNT_MSYNC_EN_OFFSET
        FIELD_VAL = (PAT_START_MOON_CNT & STGPAT.PAT_START_MOON_CNT_VAL) >> STGPAT.PAT_START_MOON_CNT_VAL_OFFSET

        return ['%9s%6s' % (ltoa(FIELD_MSYNC_EN)[-1:],ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class PAT_START_PM:

    @staticmethod
    def description():
        return ['%5s' % ('DLY',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAT_START_PM):

        FIELD_DLY = (PAT_START_PM & STGPAT.PAT_START_PM_DLY) >> STGPAT.PAT_START_PM_DLY_OFFSET

        return ['%5s' % (ltoa(FIELD_DLY)[-4:])]

################################################################################
#
class PAT_TRG_DLY:

    @staticmethod
    def description():
        return ['%4s' % ('DLY',),'%4s' % ('---',)]

    @staticmethod
    def decode(PAT_TRG_DLY):

        FIELD_DLY = (PAT_TRG_DLY & STGPAT.PAT_TRG_DLY_DLY) >> STGPAT.PAT_TRG_DLY_DLY_OFFSET

        return ['%4s' % (ltoa(FIELD_DLY)[-1:])]

################################################################################
#
class PE_C2_INVERT:

    @staticmethod
    def description():
        return ['%8s%9s%4s' % ('DBG_WNR', 'DBG_RDLY', 'GO'),'%8s%9s%4s' % ('-------', '--------', '---')]

    @staticmethod
    def decode(PE_C2_INVERT):

        FIELD_DBG_WNR = (PE_C2_INVERT & STGPAT.PE_C2_INVERT_DBG_WNR) >> STGPAT.PE_C2_INVERT_DBG_WNR_OFFSET
        FIELD_DBG_RDLY = (PE_C2_INVERT & STGPAT.PE_C2_INVERT_DBG_RDLY) >> STGPAT.PE_C2_INVERT_DBG_RDLY_OFFSET
        FIELD_GO = (PE_C2_INVERT & STGPAT.PE_C2_INVERT_GO) >> STGPAT.PE_C2_INVERT_GO_OFFSET

        return ['%8s%9s%4s' % (ltoa(FIELD_DBG_WNR)[-1:],ltoa(FIELD_DBG_RDLY)[-1:],ltoa(FIELD_GO)[-1:])]

################################################################################
#
class PE_C2_RSLT:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('NOK', 'N3', 'N2', 'N1', 'N0', 'POK', 'P3', 'P2', 'P1', 'P0'),'%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(PE_C2_RSLT):

        FIELD_NOK = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_NOK) >> STGPAT.PE_C2_RSLT_NOK_OFFSET
        FIELD_N3 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_N3) >> STGPAT.PE_C2_RSLT_N3_OFFSET
        FIELD_N2 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_N2) >> STGPAT.PE_C2_RSLT_N2_OFFSET
        FIELD_N1 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_N1) >> STGPAT.PE_C2_RSLT_N1_OFFSET
        FIELD_N0 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_N0) >> STGPAT.PE_C2_RSLT_N0_OFFSET
        FIELD_POK = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_POK) >> STGPAT.PE_C2_RSLT_POK_OFFSET
        FIELD_P3 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_P3) >> STGPAT.PE_C2_RSLT_P3_OFFSET
        FIELD_P2 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_P2) >> STGPAT.PE_C2_RSLT_P2_OFFSET
        FIELD_P1 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_P1) >> STGPAT.PE_C2_RSLT_P1_OFFSET
        FIELD_P0 = (PE_C2_RSLT & STGPAT.PE_C2_RSLT_P0) >> STGPAT.PE_C2_RSLT_P0_OFFSET

        return ['%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_NOK)[-1:],ltoa(FIELD_N3)[-1:],ltoa(FIELD_N2)[-1:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:],ltoa(FIELD_POK)[-1:],ltoa(FIELD_P3)[-1:],ltoa(FIELD_P2)[-1:],ltoa(FIELD_P1)[-1:],ltoa(FIELD_P0)[-1:])]

################################################################################
#
class PE_C2_TRAIN_CSR:

    @staticmethod
    def description():
        return ['%9s%7s%5s%8s%11s%8s%5s%5s%4s' % ('PHS_MEAS', 'PHS_RX', 'RXRT', 'PHS_DET', 'PHS_TARGET', 'INV_SPR', 'TERR', 'BUSY', 'GO'),'%9s%7s%5s%8s%11s%8s%5s%5s%4s' % ('--------', '------', '----', '-------', '----------', '-------', '----', '----', '---')]

    @staticmethod
    def decode(PE_C2_TRAIN_CSR):

        FIELD_PHS_MEAS = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_PHS_MEAS) >> STGPAT.PE_C2_TRAIN_CSR_PHS_MEAS_OFFSET
        FIELD_PHS_RX = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_PHS_RX) >> STGPAT.PE_C2_TRAIN_CSR_PHS_RX_OFFSET
        FIELD_RXRT = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_RXRT) >> STGPAT.PE_C2_TRAIN_CSR_RXRT_OFFSET
        FIELD_PHS_DET = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_PHS_DET) >> STGPAT.PE_C2_TRAIN_CSR_PHS_DET_OFFSET
        FIELD_PHS_TARGET = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_PHS_TARGET) >> STGPAT.PE_C2_TRAIN_CSR_PHS_TARGET_OFFSET
        FIELD_INV_SPR = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_INV_SPR) >> STGPAT.PE_C2_TRAIN_CSR_INV_SPR_OFFSET
        FIELD_TERR = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_TERR) >> STGPAT.PE_C2_TRAIN_CSR_TERR_OFFSET
        FIELD_BUSY = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_BUSY) >> STGPAT.PE_C2_TRAIN_CSR_BUSY_OFFSET
        FIELD_GO = (PE_C2_TRAIN_CSR & STGPAT.PE_C2_TRAIN_CSR_GO) >> STGPAT.PE_C2_TRAIN_CSR_GO_OFFSET

        return ['%9s%7s%5s%8s%11s%8s%5s%5s%4s' % (ltoa(FIELD_PHS_MEAS)[-1:],ltoa(FIELD_PHS_RX)[-1:],ltoa(FIELD_RXRT)[-2:],ltoa(FIELD_PHS_DET)[-1:],ltoa(FIELD_PHS_TARGET)[-1:],ltoa(FIELD_INV_SPR)[-1:],ltoa(FIELD_TERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_GO)[-1:])]

################################################################################
#
class PE_LPBK_PHASE:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_LPBK_PHASE):

        FIELD_VAL = (PE_LPBK_PHASE & STGPAT.PE_LPBK_PHASE_VAL) >> STGPAT.PE_LPBK_PHASE_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PE_LPBK_RSLT:

    @staticmethod
    def description():
        return ['%4s' % ('DLY',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_LPBK_RSLT):

        FIELD_DLY = (PE_LPBK_RSLT & STGPAT.PE_LPBK_RSLT_DLY) >> STGPAT.PE_LPBK_RSLT_DLY_OFFSET

        return ['%4s' % (ltoa(FIELD_DLY)[-2:])]

################################################################################
#
class PE_RX_BIT_SHIFT:

    @staticmethod
    def description():
        return ['%4s%4s' % ('WS', 'BS'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(PE_RX_BIT_SHIFT):

        FIELD_WS = (PE_RX_BIT_SHIFT & STGPAT.PE_RX_BIT_SHIFT_WS) >> STGPAT.PE_RX_BIT_SHIFT_WS_OFFSET
        FIELD_BS = (PE_RX_BIT_SHIFT & STGPAT.PE_RX_BIT_SHIFT_BS) >> STGPAT.PE_RX_BIT_SHIFT_BS_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_WS)[-1:],ltoa(FIELD_BS)[-1:])]

################################################################################
#
class PE_RX_PHASE:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_RX_PHASE):

        FIELD_VAL = (PE_RX_PHASE & STGPAT.PE_RX_PHASE_VAL) >> STGPAT.PE_RX_PHASE_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PE_RX_PHASE_MEAS:

    @staticmethod
    def description():
        return ['%7s%7s%7s%7s' % ('M1_VAL', 'M0_VAL', 'E1_VAL', 'E0_VAL'),'%7s%7s%7s%7s' % ('------', '------', '------', '------')]

    @staticmethod
    def decode(PE_RX_PHASE_MEAS):

        FIELD_M1_VAL = (PE_RX_PHASE_MEAS & STGPAT.PE_RX_PHASE_MEAS_M1_VAL) >> STGPAT.PE_RX_PHASE_MEAS_M1_VAL_OFFSET
        FIELD_M0_VAL = (PE_RX_PHASE_MEAS & STGPAT.PE_RX_PHASE_MEAS_M0_VAL) >> STGPAT.PE_RX_PHASE_MEAS_M0_VAL_OFFSET
        FIELD_E1_VAL = (PE_RX_PHASE_MEAS & STGPAT.PE_RX_PHASE_MEAS_E1_VAL) >> STGPAT.PE_RX_PHASE_MEAS_E1_VAL_OFFSET
        FIELD_E0_VAL = (PE_RX_PHASE_MEAS & STGPAT.PE_RX_PHASE_MEAS_E0_VAL) >> STGPAT.PE_RX_PHASE_MEAS_E0_VAL_OFFSET

        return ['%7s%7s%7s%7s' % (ltoa(FIELD_M1_VAL)[-2:],ltoa(FIELD_M0_VAL)[-2:],ltoa(FIELD_E1_VAL)[-2:],ltoa(FIELD_E0_VAL)[-2:])]

################################################################################
#
class PE_RX_RB:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('CH1', 'CL1', 'CH0', 'CL0'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(PE_RX_RB):

        FIELD_CH1 = (PE_RX_RB & STGPAT.PE_RX_RB_CH1) >> STGPAT.PE_RX_RB_CH1_OFFSET
        FIELD_CL1 = (PE_RX_RB & STGPAT.PE_RX_RB_CL1) >> STGPAT.PE_RX_RB_CL1_OFFSET
        FIELD_CH0 = (PE_RX_RB & STGPAT.PE_RX_RB_CH0) >> STGPAT.PE_RX_RB_CH0_OFFSET
        FIELD_CL0 = (PE_RX_RB & STGPAT.PE_RX_RB_CL0) >> STGPAT.PE_RX_RB_CL0_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_CH1)[-1:],ltoa(FIELD_CL1)[-1:],ltoa(FIELD_CH0)[-1:],ltoa(FIELD_CL0)[-1:])]

################################################################################
#
class PE_RX_SWP_LTCH_L:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_RX_SWP_LTCH_L):

        FIELD_VAL = (PE_RX_SWP_LTCH_L & STGPAT.PE_RX_SWP_LTCH_L_VAL) >> STGPAT.PE_RX_SWP_LTCH_L_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_RX_SWP_LTCH_U:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_RX_SWP_LTCH_U):

        FIELD_VAL = (PE_RX_SWP_LTCH_U & STGPAT.PE_RX_SWP_LTCH_U_VAL) >> STGPAT.PE_RX_SWP_LTCH_U_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_RX_SWP_VAL_L:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_RX_SWP_VAL_L):

        FIELD_VAL = (PE_RX_SWP_VAL_L & STGPAT.PE_RX_SWP_VAL_L_VAL) >> STGPAT.PE_RX_SWP_VAL_L_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_RX_SWP_VAL_U:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_RX_SWP_VAL_U):

        FIELD_VAL = (PE_RX_SWP_VAL_U & STGPAT.PE_RX_SWP_VAL_U_VAL) >> STGPAT.PE_RX_SWP_VAL_U_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_RX_TRAIN_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%5s%4s' % ('MERR', 'TERR', 'BUSY', 'RX'),'%5s%5s%5s%4s' % ('----', '----', '----', '---')]

    @staticmethod
    def decode(PE_RX_TRAIN_CSR):

        FIELD_MERR = (PE_RX_TRAIN_CSR & STGPAT.PE_RX_TRAIN_CSR_MERR) >> STGPAT.PE_RX_TRAIN_CSR_MERR_OFFSET
        FIELD_TERR = (PE_RX_TRAIN_CSR & STGPAT.PE_RX_TRAIN_CSR_TERR) >> STGPAT.PE_RX_TRAIN_CSR_TERR_OFFSET
        FIELD_BUSY = (PE_RX_TRAIN_CSR & STGPAT.PE_RX_TRAIN_CSR_BUSY) >> STGPAT.PE_RX_TRAIN_CSR_BUSY_OFFSET
        FIELD_RX = (PE_RX_TRAIN_CSR & STGPAT.PE_RX_TRAIN_CSR_RX) >> STGPAT.PE_RX_TRAIN_CSR_RX_OFFSET

        return ['%5s%5s%5s%4s' % (ltoa(FIELD_MERR)[-1:],ltoa(FIELD_TERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_RX)[-1:])]

################################################################################
#
class PE_TRAIN_EN:

    @staticmethod
    def description():
        return ['%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%9s%9s%8s%8s%8s%8s%9s%9s' % ('VAL_LP1', 'VAL_LP0', 'VAL_CH1', 'VAL_CL1', 'VAL_CH0', 'VAL_CL0', 'VAL_BOC', 'VAL_ST1', 'VAL_IO1', 'VAL_DR1', 'VAL_IOE1', 'VAL_DAT1', 'VAL_TSA', 'VAL_ST0', 'VAL_IO0', 'VAL_DR0', 'VAL_IOE0', 'VAL_DAT0'),'%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%9s%9s%8s%8s%8s%8s%9s%9s' % ('-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '--------', '--------', '-------', '-------', '-------', '-------', '--------', '--------')]

    @staticmethod
    def decode(PE_TRAIN_EN):

        FIELD_VAL_LP1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_LP1) >> STGPAT.PE_TRAIN_EN_VAL_LP1_OFFSET
        FIELD_VAL_LP0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_LP0) >> STGPAT.PE_TRAIN_EN_VAL_LP0_OFFSET
        FIELD_VAL_CH1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_CH1) >> STGPAT.PE_TRAIN_EN_VAL_CH1_OFFSET
        FIELD_VAL_CL1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_CL1) >> STGPAT.PE_TRAIN_EN_VAL_CL1_OFFSET
        FIELD_VAL_CH0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_CH0) >> STGPAT.PE_TRAIN_EN_VAL_CH0_OFFSET
        FIELD_VAL_CL0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_CL0) >> STGPAT.PE_TRAIN_EN_VAL_CL0_OFFSET
        FIELD_VAL_BOC = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_BOC) >> STGPAT.PE_TRAIN_EN_VAL_BOC_OFFSET
        FIELD_VAL_ST1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_ST1) >> STGPAT.PE_TRAIN_EN_VAL_ST1_OFFSET
        FIELD_VAL_IO1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_IO1) >> STGPAT.PE_TRAIN_EN_VAL_IO1_OFFSET
        FIELD_VAL_DR1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_DR1) >> STGPAT.PE_TRAIN_EN_VAL_DR1_OFFSET
        FIELD_VAL_IOE1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_IOE1) >> STGPAT.PE_TRAIN_EN_VAL_IOE1_OFFSET
        FIELD_VAL_DAT1 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_DAT1) >> STGPAT.PE_TRAIN_EN_VAL_DAT1_OFFSET
        FIELD_VAL_TSA = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_TSA) >> STGPAT.PE_TRAIN_EN_VAL_TSA_OFFSET
        FIELD_VAL_ST0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_ST0) >> STGPAT.PE_TRAIN_EN_VAL_ST0_OFFSET
        FIELD_VAL_IO0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_IO0) >> STGPAT.PE_TRAIN_EN_VAL_IO0_OFFSET
        FIELD_VAL_DR0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_DR0) >> STGPAT.PE_TRAIN_EN_VAL_DR0_OFFSET
        FIELD_VAL_IOE0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_IOE0) >> STGPAT.PE_TRAIN_EN_VAL_IOE0_OFFSET
        FIELD_VAL_DAT0 = (PE_TRAIN_EN & STGPAT.PE_TRAIN_EN_VAL_DAT0) >> STGPAT.PE_TRAIN_EN_VAL_DAT0_OFFSET

        return ['%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%9s%9s%8s%8s%8s%8s%9s%9s' % (ltoa(FIELD_VAL_LP1)[-1:],ltoa(FIELD_VAL_LP0)[-1:],ltoa(FIELD_VAL_CH1)[-1:],ltoa(FIELD_VAL_CL1)[-1:],ltoa(FIELD_VAL_CH0)[-1:],ltoa(FIELD_VAL_CL0)[-1:],ltoa(FIELD_VAL_BOC)[-1:],ltoa(FIELD_VAL_ST1)[-1:],ltoa(FIELD_VAL_IO1)[-1:],ltoa(FIELD_VAL_DR1)[-1:],ltoa(FIELD_VAL_IOE1)[-1:],ltoa(FIELD_VAL_DAT1)[-1:],ltoa(FIELD_VAL_TSA)[-1:],ltoa(FIELD_VAL_ST0)[-1:],ltoa(FIELD_VAL_IO0)[-1:],ltoa(FIELD_VAL_DR0)[-1:],ltoa(FIELD_VAL_IOE0)[-1:],ltoa(FIELD_VAL_DAT0)[-1:])]

################################################################################
#
class PE_TX_BIT_SHIFT:

    @staticmethod
    def description():
        return ['%4s%4s' % ('WS', 'BS'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(PE_TX_BIT_SHIFT):

        FIELD_WS = (PE_TX_BIT_SHIFT & STGPAT.PE_TX_BIT_SHIFT_WS) >> STGPAT.PE_TX_BIT_SHIFT_WS_OFFSET
        FIELD_BS = (PE_TX_BIT_SHIFT & STGPAT.PE_TX_BIT_SHIFT_BS) >> STGPAT.PE_TX_BIT_SHIFT_BS_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_WS)[-1:],ltoa(FIELD_BS)[-1:])]

################################################################################
#
class PE_TX_FRC:

    @staticmethod
    def description():
        return ['%8s%7s%7s%7s%8s%8s' % ('DAT_TSA', 'DAT_ST', 'DAT_IO', 'DAT_DR', 'DAT_IOE', 'DAT_DAT'),'%8s%7s%7s%7s%8s%8s' % ('-------', '------', '------', '------', '-------', '-------')]

    @staticmethod
    def decode(PE_TX_FRC):

        FIELD_DAT_TSA = (PE_TX_FRC & STGPAT.PE_TX_FRC_DAT_TSA) >> STGPAT.PE_TX_FRC_DAT_TSA_OFFSET
        FIELD_DAT_ST = (PE_TX_FRC & STGPAT.PE_TX_FRC_DAT_ST) >> STGPAT.PE_TX_FRC_DAT_ST_OFFSET
        FIELD_DAT_IO = (PE_TX_FRC & STGPAT.PE_TX_FRC_DAT_IO) >> STGPAT.PE_TX_FRC_DAT_IO_OFFSET
        FIELD_DAT_DR = (PE_TX_FRC & STGPAT.PE_TX_FRC_DAT_DR) >> STGPAT.PE_TX_FRC_DAT_DR_OFFSET
        FIELD_DAT_IOE = (PE_TX_FRC & STGPAT.PE_TX_FRC_DAT_IOE) >> STGPAT.PE_TX_FRC_DAT_IOE_OFFSET
        FIELD_DAT_DAT = (PE_TX_FRC & STGPAT.PE_TX_FRC_DAT_DAT) >> STGPAT.PE_TX_FRC_DAT_DAT_OFFSET

        return ['%8s%7s%7s%7s%8s%8s' % (ltoa(FIELD_DAT_TSA)[-1:],ltoa(FIELD_DAT_ST)[-1:],ltoa(FIELD_DAT_IO)[-1:],ltoa(FIELD_DAT_DR)[-1:],ltoa(FIELD_DAT_IOE)[-1:],ltoa(FIELD_DAT_DAT)[-1:])]

################################################################################
#
class PE_TX_FRC_MODE:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('EXP', 'DAT', 'SEL'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(PE_TX_FRC_MODE):

        FIELD_EXP = (PE_TX_FRC_MODE & STGPAT.PE_TX_FRC_MODE_EXP) >> STGPAT.PE_TX_FRC_MODE_EXP_OFFSET
        FIELD_DAT = (PE_TX_FRC_MODE & STGPAT.PE_TX_FRC_MODE_DAT) >> STGPAT.PE_TX_FRC_MODE_DAT_OFFSET
        FIELD_SEL = (PE_TX_FRC_MODE & STGPAT.PE_TX_FRC_MODE_SEL) >> STGPAT.PE_TX_FRC_MODE_SEL_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_EXP)[-1:],ltoa(FIELD_DAT)[-1:],ltoa(FIELD_SEL)[-1:])]

################################################################################
#
class PE_TX_PHASE:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PE_TX_PHASE):

        FIELD_VAL = (PE_TX_PHASE & STGPAT.PE_TX_PHASE_VAL) >> STGPAT.PE_TX_PHASE_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PE_TX_PHASE_MEAS:

    @staticmethod
    def description():
        return ['%7s%7s%7s%7s' % ('M1_VAL', 'M0_VAL', 'E1_VAL', 'E0_VAL'),'%7s%7s%7s%7s' % ('------', '------', '------', '------')]

    @staticmethod
    def decode(PE_TX_PHASE_MEAS):

        FIELD_M1_VAL = (PE_TX_PHASE_MEAS & STGPAT.PE_TX_PHASE_MEAS_M1_VAL) >> STGPAT.PE_TX_PHASE_MEAS_M1_VAL_OFFSET
        FIELD_M0_VAL = (PE_TX_PHASE_MEAS & STGPAT.PE_TX_PHASE_MEAS_M0_VAL) >> STGPAT.PE_TX_PHASE_MEAS_M0_VAL_OFFSET
        FIELD_E1_VAL = (PE_TX_PHASE_MEAS & STGPAT.PE_TX_PHASE_MEAS_E1_VAL) >> STGPAT.PE_TX_PHASE_MEAS_E1_VAL_OFFSET
        FIELD_E0_VAL = (PE_TX_PHASE_MEAS & STGPAT.PE_TX_PHASE_MEAS_E0_VAL) >> STGPAT.PE_TX_PHASE_MEAS_E0_VAL_OFFSET

        return ['%7s%7s%7s%7s' % (ltoa(FIELD_M1_VAL)[-2:],ltoa(FIELD_M0_VAL)[-2:],ltoa(FIELD_E1_VAL)[-2:],ltoa(FIELD_E0_VAL)[-2:])]

################################################################################
#
class PE_TX_SWP_LTCH_L:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_TX_SWP_LTCH_L):

        FIELD_VAL = (PE_TX_SWP_LTCH_L & STGPAT.PE_TX_SWP_LTCH_L_VAL) >> STGPAT.PE_TX_SWP_LTCH_L_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_TX_SWP_LTCH_U:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_TX_SWP_LTCH_U):

        FIELD_VAL = (PE_TX_SWP_LTCH_U & STGPAT.PE_TX_SWP_LTCH_U_VAL) >> STGPAT.PE_TX_SWP_LTCH_U_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_TX_SWP_VAL_L:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_TX_SWP_VAL_L):

        FIELD_VAL = (PE_TX_SWP_VAL_L & STGPAT.PE_TX_SWP_VAL_L_VAL) >> STGPAT.PE_TX_SWP_VAL_L_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_TX_SWP_VAL_U:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PE_TX_SWP_VAL_U):

        FIELD_VAL = (PE_TX_SWP_VAL_U & STGPAT.PE_TX_SWP_VAL_U_VAL) >> STGPAT.PE_TX_SWP_VAL_U_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PE_TX_TRAIN_CSR:

    @staticmethod
    def description():
        return ['%6s%4s%5s%5s%5s%4s' % ('MXPHS', 'LVL', 'MERR', 'TERR', 'BUSY', 'TX'),'%6s%4s%5s%5s%5s%4s' % ('-----', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(PE_TX_TRAIN_CSR):

        FIELD_MXPHS = (PE_TX_TRAIN_CSR & STGPAT.PE_TX_TRAIN_CSR_MXPHS) >> STGPAT.PE_TX_TRAIN_CSR_MXPHS_OFFSET
        FIELD_LVL = (PE_TX_TRAIN_CSR & STGPAT.PE_TX_TRAIN_CSR_LVL) >> STGPAT.PE_TX_TRAIN_CSR_LVL_OFFSET
        FIELD_MERR = (PE_TX_TRAIN_CSR & STGPAT.PE_TX_TRAIN_CSR_MERR) >> STGPAT.PE_TX_TRAIN_CSR_MERR_OFFSET
        FIELD_TERR = (PE_TX_TRAIN_CSR & STGPAT.PE_TX_TRAIN_CSR_TERR) >> STGPAT.PE_TX_TRAIN_CSR_TERR_OFFSET
        FIELD_BUSY = (PE_TX_TRAIN_CSR & STGPAT.PE_TX_TRAIN_CSR_BUSY) >> STGPAT.PE_TX_TRAIN_CSR_BUSY_OFFSET
        FIELD_TX = (PE_TX_TRAIN_CSR & STGPAT.PE_TX_TRAIN_CSR_TX) >> STGPAT.PE_TX_TRAIN_CSR_TX_OFFSET

        return ['%6s%4s%5s%5s%5s%4s' % (ltoa(FIELD_MXPHS)[-2:],ltoa(FIELD_LVL)[-1:],ltoa(FIELD_MERR)[-1:],ltoa(FIELD_TERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_TX)[-1:])]

################################################################################
#
class PFC_DEAD_DUT:

    @staticmethod
    def description():
        return ['%5s%5s' % ('SEQF', 'DEAD'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(PFC_DEAD_DUT):

        FIELD_SEQF = (PFC_DEAD_DUT & STGPAT.PFC_DEAD_DUT_SEQF) >> STGPAT.PFC_DEAD_DUT_SEQF_OFFSET
        FIELD_DEAD = (PFC_DEAD_DUT & STGPAT.PFC_DEAD_DUT_DEAD) >> STGPAT.PFC_DEAD_DUT_DEAD_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_SEQF)[-2:],ltoa(FIELD_DEAD)[-2:])]

################################################################################
#
class PFC_FAIL:

    @staticmethod
    def description():
        return ['%9s' % ('FAIL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PFC_FAIL):

        FIELD_FAIL = (PFC_FAIL & STGPAT.PFC_FAIL_FAIL) >> STGPAT.PFC_FAIL_FAIL_OFFSET

        return ['%9s' % (ltoa(FIELD_FAIL)[-8:])]

################################################################################
#
class PFC_FAIL_CNTA:

    @staticmethod
    def description():
        return ['%5s%9s' % ('WRAP', 'VAL'),'%5s%9s' % ('----', '--------')]

    @staticmethod
    def decode(PFC_FAIL_CNTA):

        FIELD_WRAP = (PFC_FAIL_CNTA & STGPAT.PFC_FAIL_CNTA_WRAP) >> STGPAT.PFC_FAIL_CNTA_WRAP_OFFSET
        FIELD_VAL = (PFC_FAIL_CNTA & STGPAT.PFC_FAIL_CNTA_VAL) >> STGPAT.PFC_FAIL_CNTA_VAL_OFFSET

        return ['%5s%9s' % (ltoa(FIELD_WRAP)[-1:],ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PFC_FAIL_CNTB:

    @staticmethod
    def description():
        return ['%5s%9s' % ('WRAP', 'VAL'),'%5s%9s' % ('----', '--------')]

    @staticmethod
    def decode(PFC_FAIL_CNTB):

        FIELD_WRAP = (PFC_FAIL_CNTB & STGPAT.PFC_FAIL_CNTB_WRAP) >> STGPAT.PFC_FAIL_CNTB_WRAP_OFFSET
        FIELD_VAL = (PFC_FAIL_CNTB & STGPAT.PFC_FAIL_CNTB_VAL) >> STGPAT.PFC_FAIL_CNTB_VAL_OFFSET

        return ['%5s%9s' % (ltoa(FIELD_WRAP)[-1:],ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class PMU_ADC:

    @staticmethod
    def description():
        return ['%10s%6s' % ('TRIGGERED', 'ADC'),'%10s%6s' % ('---------', '-----')]

    @staticmethod
    def decode(PMU_ADC):

        FIELD_TRIGGERED = (PMU_ADC & STGPAT.PMU_ADC_TRIGGERED) >> STGPAT.PMU_ADC_TRIGGERED_OFFSET
        FIELD_ADC = (PMU_ADC & STGPAT.PMU_ADC_ADC) >> STGPAT.PMU_ADC_ADC_OFFSET

        return ['%10s%6s' % (ltoa(FIELD_TRIGGERED)[-1:],ltoa(FIELD_ADC)[-5:])]

################################################################################
#
class PMU_ADC_CAL:

    @staticmethod
    def description():
        return ['%6s' % ('CN',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PMU_ADC_CAL):

        FIELD_CN = (PMU_ADC_CAL & STGPAT.PMU_ADC_CAL_CN) >> STGPAT.PMU_ADC_CAL_CN_OFFSET

        return ['%6s' % (ltoa(FIELD_CN)[-5:])]

################################################################################
#
class PMU_ADC_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PMU_ADC_CAL_P):

        FIELD_ADR = (PMU_ADC_CAL_P & STGPAT.PMU_ADC_CAL_P_ADR) >> STGPAT.PMU_ADC_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class PMU_ADC_CSR:

    @staticmethod
    def description():
        return ['%6s%4s%5s' % ('ABORT', 'GO', 'SMPL'),'%6s%4s%5s' % ('-----', '---', '----')]

    @staticmethod
    def decode(PMU_ADC_CSR):

        FIELD_ABORT = (PMU_ADC_CSR & STGPAT.PMU_ADC_CSR_ABORT) >> STGPAT.PMU_ADC_CSR_ABORT_OFFSET
        FIELD_GO = (PMU_ADC_CSR & STGPAT.PMU_ADC_CSR_GO) >> STGPAT.PMU_ADC_CSR_GO_OFFSET
        FIELD_SMPL = (PMU_ADC_CSR & STGPAT.PMU_ADC_CSR_SMPL) >> STGPAT.PMU_ADC_CSR_SMPL_OFFSET

        return ['%6s%4s%5s' % (ltoa(FIELD_ABORT)[-1:],ltoa(FIELD_GO)[-1:],ltoa(FIELD_SMPL)[-3:])]

################################################################################
#
class PMU_CAL:

    @staticmethod
    def description():
        return ['%5s%6s' % ('GAIN', 'ISRC'),'%5s%6s' % ('----', '-----')]

    @staticmethod
    def decode(PMU_CAL):

        FIELD_GAIN = (PMU_CAL & STGPAT.PMU_CAL_GAIN) >> STGPAT.PMU_CAL_GAIN_OFFSET
        FIELD_ISRC = (PMU_CAL & STGPAT.PMU_CAL_ISRC) >> STGPAT.PMU_CAL_ISRC_OFFSET

        return ['%5s%6s' % (ltoa(FIELD_GAIN)[-3:],ltoa(FIELD_ISRC)[-5:])]

################################################################################
#
class PMU_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PMU_CAL_P):

        FIELD_ADR = (PMU_CAL_P & STGPAT.PMU_CAL_P_ADR) >> STGPAT.PMU_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class PMU_CFG:

    @staticmethod
    def description():
        return ['%14s%14s%7s%4s%5s%6s%8s' % ('DISC_COMP_OUT', 'CON_COMP_RSEN', 'REMOTE', 'FB', 'LOOP', 'FI_FV', 'CONNECT'),'%14s%14s%7s%4s%5s%6s%8s' % ('-------------', '-------------', '------', '---', '----', '-----', '-------')]

    @staticmethod
    def decode(PMU_CFG):

        FIELD_DISC_COMP_OUT = (PMU_CFG & SPEAR.PMU_CFG_DISC_COMP_OUT) >> SPEAR.PMU_CFG_DISC_COMP_OUT_OFFSET
        FIELD_CON_COMP_RSEN = (PMU_CFG & SPEAR.PMU_CFG_CON_COMP_RSEN) >> SPEAR.PMU_CFG_CON_COMP_RSEN_OFFSET
        FIELD_REMOTE = (PMU_CFG & SPEAR.PMU_CFG_REMOTE) >> SPEAR.PMU_CFG_REMOTE_OFFSET
        FIELD_FB = (PMU_CFG & SPEAR.PMU_CFG_FB) >> SPEAR.PMU_CFG_FB_OFFSET
        FIELD_LOOP = (PMU_CFG & SPEAR.PMU_CFG_LOOP) >> SPEAR.PMU_CFG_LOOP_OFFSET
        FIELD_FI_FV = (PMU_CFG & SPEAR.PMU_CFG_FI_FV) >> SPEAR.PMU_CFG_FI_FV_OFFSET
        FIELD_CONNECT = (PMU_CFG & SPEAR.PMU_CFG_CONNECT) >> SPEAR.PMU_CFG_CONNECT_OFFSET

        return ['%14s%14s%7s%4s%5s%6s%8s' % (ltoa(FIELD_DISC_COMP_OUT)[-1:],ltoa(FIELD_CON_COMP_RSEN)[-1:],ltoa(FIELD_REMOTE)[-1:],ltoa(FIELD_FB)[-1:],ltoa(FIELD_LOOP)[-1:],ltoa(FIELD_FI_FV)[-1:],ltoa(FIELD_CONNECT)[-1:])]

################################################################################
#
class PMU_CFGN:

    @staticmethod
    def description():
        return ['%6s' % ('MI_MV',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PMU_CFGN):

        FIELD_MI_MV = (PMU_CFGN & STGPAT.PMU_CFGN_MI_MV) >> STGPAT.PMU_CFGN_MI_MV_OFFSET

        return ['%6s' % (ltoa(FIELD_MI_MV)[-1:])]

################################################################################
#
class PMU_FI_COR:

    @staticmethod
    def description():
        return ['%9s%5s' % ('REALIZED', 'VAL'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(PMU_FI_COR):

        FIELD_REALIZED = (PMU_FI_COR & STGPAT.PMU_FI_COR_REALIZED) >> STGPAT.PMU_FI_COR_REALIZED_OFFSET
        FIELD_VAL = (PMU_FI_COR & STGPAT.PMU_FI_COR_VAL) >> STGPAT.PMU_FI_COR_VAL_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_FI_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PMU_FI_REF):

        FIELD_VAL = (PMU_FI_REF & STGPAT.PMU_FI_REF_VAL) >> STGPAT.PMU_FI_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_FI_VCH:

    @staticmethod
    def description():
        return ['%10s%8s%4s' % ('RLOAD_SRC', 'CLH_DIS', 'CLH'),'%10s%8s%4s' % ('---------', '-------', '---')]

    @staticmethod
    def decode(PMU_FI_VCH):

        FIELD_RLOAD_SRC = (PMU_FI_VCH & SPEAR.PMU_FI_VCH_RLOAD_SRC) >> SPEAR.PMU_FI_VCH_RLOAD_SRC_OFFSET
        FIELD_CLH_DIS = (PMU_FI_VCH & SPEAR.PMU_FI_VCH_CLH_DIS) >> SPEAR.PMU_FI_VCH_CLH_DIS_OFFSET
        FIELD_CLH = (PMU_FI_VCH & SPEAR.PMU_FI_VCH_CLH) >> SPEAR.PMU_FI_VCH_CLH_OFFSET

        return ['%10s%8s%4s' % (ltoa(FIELD_RLOAD_SRC)[-1:],ltoa(FIELD_CLH_DIS)[-1:],ltoa(FIELD_CLH)[-2:])]

################################################################################
#
class PMU_FI_VCL:

    @staticmethod
    def description():
        return ['%11s%8s%4s' % ('RLOAD_SINK', 'CLL_DIS', 'CLL'),'%11s%8s%4s' % ('----------', '-------', '---')]

    @staticmethod
    def decode(PMU_FI_VCL):

        FIELD_RLOAD_SINK = (PMU_FI_VCL & SPEAR.PMU_FI_VCL_RLOAD_SINK) >> SPEAR.PMU_FI_VCL_RLOAD_SINK_OFFSET
        FIELD_CLL_DIS = (PMU_FI_VCL & SPEAR.PMU_FI_VCL_CLL_DIS) >> SPEAR.PMU_FI_VCL_CLL_DIS_OFFSET
        FIELD_CLL = (PMU_FI_VCL & SPEAR.PMU_FI_VCL_CLL) >> SPEAR.PMU_FI_VCL_CLL_OFFSET

        return ['%11s%8s%4s' % (ltoa(FIELD_RLOAD_SINK)[-1:],ltoa(FIELD_CLL_DIS)[-1:],ltoa(FIELD_CLL)[-2:])]

################################################################################
#
class PMU_FV_COR:

    @staticmethod
    def description():
        return ['%9s%5s' % ('REALIZED', 'VAL'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(PMU_FV_COR):

        FIELD_REALIZED = (PMU_FV_COR & STGPAT.PMU_FV_COR_REALIZED) >> STGPAT.PMU_FV_COR_REALIZED_OFFSET
        FIELD_VAL = (PMU_FV_COR & STGPAT.PMU_FV_COR_VAL) >> STGPAT.PMU_FV_COR_VAL_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_FV_ICLMP:

    @staticmethod
    def description():
        return ['%13s%11s%9s%4s' % ('PMU_TESTMODE', 'ICL_METHOD', 'ICL_HYST', 'ICL'),'%13s%11s%9s%4s' % ('------------', '----------', '--------', '---')]

    @staticmethod
    def decode(PMU_FV_ICLMP):

        FIELD_PMU_TESTMODE = (PMU_FV_ICLMP & SPEAR.PMU_FV_ICLMP_PMU_TESTMODE) >> SPEAR.PMU_FV_ICLMP_PMU_TESTMODE_OFFSET
        FIELD_ICL_METHOD = (PMU_FV_ICLMP & SPEAR.PMU_FV_ICLMP_ICL_METHOD) >> SPEAR.PMU_FV_ICLMP_ICL_METHOD_OFFSET
        FIELD_ICL_HYST = (PMU_FV_ICLMP & SPEAR.PMU_FV_ICLMP_ICL_HYST) >> SPEAR.PMU_FV_ICLMP_ICL_HYST_OFFSET
        FIELD_ICL = (PMU_FV_ICLMP & SPEAR.PMU_FV_ICLMP_ICL) >> SPEAR.PMU_FV_ICLMP_ICL_OFFSET

        return ['%13s%11s%9s%4s' % (ltoa(FIELD_PMU_TESTMODE)[-1:],ltoa(FIELD_ICL_METHOD)[-1:],ltoa(FIELD_ICL_HYST)[-1:],ltoa(FIELD_ICL)[-1:])]

################################################################################
#
class PMU_FV_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PMU_FV_REF):

        FIELD_VAL = (PMU_FV_REF & STGPAT.PMU_FV_REF_VAL) >> STGPAT.PMU_FV_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_IC_COR:

    @staticmethod
    def description():
        return ['%9s%4s' % ('REALIZED', 'VAL'),'%9s%4s' % ('--------', '---')]

    @staticmethod
    def decode(PMU_IC_COR):

        FIELD_REALIZED = (PMU_IC_COR & STGPAT.PMU_IC_COR_REALIZED) >> STGPAT.PMU_IC_COR_REALIZED_OFFSET
        FIELD_VAL = (PMU_IC_COR & STGPAT.PMU_IC_COR_VAL) >> STGPAT.PMU_IC_COR_VAL_OFFSET

        return ['%9s%4s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PMU_IRNG:

    @staticmethod
    def description():
        return ['%12s%13s%6s%4s' % ('CCOMPC_RSEN', 'DISC_COMP_OS', 'COMPC', 'RNG'),'%12s%13s%6s%4s' % ('-----------', '------------', '-----', '---')]

    @staticmethod
    def decode(PMU_IRNG):

        FIELD_CCOMPC_RSEN = (PMU_IRNG & SPEAR.PMU_IRNG_CCOMPC_RSEN) >> SPEAR.PMU_IRNG_CCOMPC_RSEN_OFFSET
        FIELD_DISC_COMP_OS = (PMU_IRNG & SPEAR.PMU_IRNG_DISC_COMP_OS) >> SPEAR.PMU_IRNG_DISC_COMP_OS_OFFSET
        FIELD_COMPC = (PMU_IRNG & SPEAR.PMU_IRNG_COMPC) >> SPEAR.PMU_IRNG_COMPC_OFFSET
        FIELD_RNG = (PMU_IRNG & SPEAR.PMU_IRNG_RNG) >> SPEAR.PMU_IRNG_RNG_OFFSET

        return ['%12s%13s%6s%4s' % (ltoa(FIELD_CCOMPC_RSEN)[-1:],ltoa(FIELD_DISC_COMP_OS)[-1:],ltoa(FIELD_COMPC)[-2:],ltoa(FIELD_RNG)[-2:])]

################################################################################
#
class PMU_TERM:

    @staticmethod
    def description():
        return ['%5s%4s%4s' % ('CTRL', 'RES', 'RNG'),'%5s%4s%4s' % ('----', '---', '---')]

    @staticmethod
    def decode(PMU_TERM):

        FIELD_CTRL = (PMU_TERM & SPEAR.PMU_TERM_CTRL) >> SPEAR.PMU_TERM_CTRL_OFFSET
        FIELD_RES = (PMU_TERM & SPEAR.PMU_TERM_RES) >> SPEAR.PMU_TERM_RES_OFFSET
        FIELD_RNG = (PMU_TERM & SPEAR.PMU_TERM_RNG) >> SPEAR.PMU_TERM_RNG_OFFSET

        return ['%5s%4s%4s' % (ltoa(FIELD_CTRL)[-1:],ltoa(FIELD_RES)[-2:],ltoa(FIELD_RNG)[-2:])]

################################################################################
#
class PMU_VCH_COR:

    @staticmethod
    def description():
        return ['%9s%4s' % ('REALIZED', 'VAL'),'%9s%4s' % ('--------', '---')]

    @staticmethod
    def decode(PMU_VCH_COR):

        FIELD_REALIZED = (PMU_VCH_COR & STGPAT.PMU_VCH_COR_REALIZED) >> STGPAT.PMU_VCH_COR_REALIZED_OFFSET
        FIELD_VAL = (PMU_VCH_COR & STGPAT.PMU_VCH_COR_VAL) >> STGPAT.PMU_VCH_COR_VAL_OFFSET

        return ['%9s%4s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PMU_VCH_REF:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PMU_VCH_REF):

        FIELD_VAL = (PMU_VCH_REF & STGPAT.PMU_VCH_REF_VAL) >> STGPAT.PMU_VCH_REF_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class PMU_VCL_COR:

    @staticmethod
    def description():
        return ['%9s%4s' % ('REALIZED', 'VAL'),'%9s%4s' % ('--------', '---')]

    @staticmethod
    def decode(PMU_VCL_COR):

        FIELD_REALIZED = (PMU_VCL_COR & STGPAT.PMU_VCL_COR_REALIZED) >> STGPAT.PMU_VCL_COR_REALIZED_OFFSET
        FIELD_VAL = (PMU_VCL_COR & STGPAT.PMU_VCL_COR_VAL) >> STGPAT.PMU_VCL_COR_VAL_OFFSET

        return ['%9s%4s' % (ltoa(FIELD_REALIZED)[-1:],ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PMU_VCL_REF:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PMU_VCL_REF):

        FIELD_VAL = (PMU_VCL_REF & STGPAT.PMU_VCL_REF_VAL) >> STGPAT.PMU_VCL_REF_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class PSR_MODE_STB:

    @staticmethod
    def description():
        return ['%6s%5s%4s%5s' % ('WFCAP', 'SYNC', 'TSU', 'MASK'),'%6s%5s%4s%5s' % ('-----', '----', '---', '----')]

    @staticmethod
    def decode(PSR_MODE_STB):

        FIELD_WFCAP = (PSR_MODE_STB & STGPAT.PSR_MODE_STB_WFCAP) >> STGPAT.PSR_MODE_STB_WFCAP_OFFSET
        FIELD_SYNC = (PSR_MODE_STB & STGPAT.PSR_MODE_STB_SYNC) >> STGPAT.PSR_MODE_STB_SYNC_OFFSET
        FIELD_TSU = (PSR_MODE_STB & STGPAT.PSR_MODE_STB_TSU) >> STGPAT.PSR_MODE_STB_TSU_OFFSET
        FIELD_MASK = (PSR_MODE_STB & STGPAT.PSR_MODE_STB_MASK) >> STGPAT.PSR_MODE_STB_MASK_OFFSET

        return ['%6s%5s%4s%5s' % (ltoa(FIELD_WFCAP)[-1:],ltoa(FIELD_SYNC)[-1:],ltoa(FIELD_TSU)[-1:],ltoa(FIELD_MASK)[-1:])]

################################################################################
#
class PVPC_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PVPC_MEM):

        FIELD_DAT = (PVPC_MEM & STGPAT.PVPC_MEM_DAT) >> STGPAT.PVPC_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class PVPC_MEM_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(PVPC_MEM_P):

        FIELD_ADR = (PVPC_MEM_P & STGPAT.PVPC_MEM_P_ADR) >> STGPAT.PVPC_MEM_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class PVP_IPTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PVP_IPTR):

        FIELD_ADR = (PVP_IPTR & STGPAT.PVP_IPTR_ADR) >> STGPAT.PVP_IPTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class PVP_ISEG:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PVP_ISEG):

        FIELD_ADR = (PVP_ISEG & STGPAT.PVP_ISEG_ADR) >> STGPAT.PVP_ISEG_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class PVSOT_LEN:

    @staticmethod
    def description():
        return ['%4s%5s' % ('EN', 'LGTH'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(PVSOT_LEN):

        FIELD_EN = (PVSOT_LEN & STGPAT.PVSOT_LEN_EN) >> STGPAT.PVSOT_LEN_EN_OFFSET
        FIELD_LGTH = (PVSOT_LEN & STGPAT.PVSOT_LEN_LGTH) >> STGPAT.PVSOT_LEN_LGTH_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_LGTH)[-3:])]

################################################################################
#
class PVSOT_PTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PVSOT_PTR):

        FIELD_ADR = (PVSOT_PTR & STGPAT.PVSOT_PTR_ADR) >> STGPAT.PVSOT_PTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class PV_SOC:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PV_SOC):

        FIELD_DAT = (PV_SOC & STGPAT.PV_SOC_DAT) >> STGPAT.PV_SOC_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class PV_SOC_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PV_SOC_P):

        FIELD_ADR = (PV_SOC_P & STGPAT.PV_SOC_P_ADR) >> STGPAT.PV_SOC_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class PWRCTL:

    @staticmethod
    def description():
        return ['%5s%5s%13s%13s%10s%10s%8s%8s%15s' % ('SLEW', 'BIAS', 'VERN_DRV_BYP', 'VERN_STB_BYP', 'COMPH_ENA', 'COMPL_ENA', 'DRV_ENA', 'PMU_ENA', 'PMU_TERM_LIMIT'),'%5s%5s%13s%13s%10s%10s%8s%8s%15s' % ('----', '----', '------------', '------------', '---------', '---------', '-------', '-------', '--------------')]

    @staticmethod
    def decode(PWRCTL):

        FIELD_SLEW = (PWRCTL & SPEAR.PWRCTL_SLEW) >> SPEAR.PWRCTL_SLEW_OFFSET
        FIELD_BIAS = (PWRCTL & SPEAR.PWRCTL_BIAS) >> SPEAR.PWRCTL_BIAS_OFFSET
        FIELD_VERN_DRV_BYP = (PWRCTL & SPEAR.PWRCTL_VERN_DRV_BYP) >> SPEAR.PWRCTL_VERN_DRV_BYP_OFFSET
        FIELD_VERN_STB_BYP = (PWRCTL & SPEAR.PWRCTL_VERN_STB_BYP) >> SPEAR.PWRCTL_VERN_STB_BYP_OFFSET
        FIELD_COMPH_ENA = (PWRCTL & SPEAR.PWRCTL_COMPH_ENA) >> SPEAR.PWRCTL_COMPH_ENA_OFFSET
        FIELD_COMPL_ENA = (PWRCTL & SPEAR.PWRCTL_COMPL_ENA) >> SPEAR.PWRCTL_COMPL_ENA_OFFSET
        FIELD_DRV_ENA = (PWRCTL & SPEAR.PWRCTL_DRV_ENA) >> SPEAR.PWRCTL_DRV_ENA_OFFSET
        FIELD_PMU_ENA = (PWRCTL & SPEAR.PWRCTL_PMU_ENA) >> SPEAR.PWRCTL_PMU_ENA_OFFSET
        FIELD_PMU_TERM_LIMIT = (PWRCTL & SPEAR.PWRCTL_PMU_TERM_LIMIT) >> SPEAR.PWRCTL_PMU_TERM_LIMIT_OFFSET

        return ['%5s%5s%13s%13s%10s%10s%8s%8s%15s' % (ltoa(FIELD_SLEW)[-1:],ltoa(FIELD_BIAS)[-1:],ltoa(FIELD_VERN_DRV_BYP)[-1:],ltoa(FIELD_VERN_STB_BYP)[-1:],ltoa(FIELD_COMPH_ENA)[-1:],ltoa(FIELD_COMPL_ENA)[-1:],ltoa(FIELD_DRV_ENA)[-1:],ltoa(FIELD_PMU_ENA)[-1:],ltoa(FIELD_PMU_TERM_LIMIT)[-1:])]

################################################################################
#
class RESUME_CSR:

    @staticmethod
    def description():
        return ['%7s%5s' % ('RESCTR', 'MOON'),'%7s%5s' % ('------', '----')]

    @staticmethod
    def decode(RESUME_CSR):

        FIELD_RESCTR = (RESUME_CSR & STGPAT.RESUME_CSR_RESCTR) >> STGPAT.RESUME_CSR_RESCTR_OFFSET
        FIELD_MOON = (RESUME_CSR & STGPAT.RESUME_CSR_MOON) >> STGPAT.RESUME_CSR_MOON_OFFSET

        return ['%7s%5s' % (ltoa(FIELD_RESCTR)[-1:],ltoa(FIELD_MOON)[-1:])]

################################################################################
#
class RES_LATENCY_CNT:

    @staticmethod
    def description():
        return ['%4s%4s' % ('CYC', 'DLY'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(RES_LATENCY_CNT):

        FIELD_CYC = (RES_LATENCY_CNT & STGPAT.RES_LATENCY_CNT_CYC) >> STGPAT.RES_LATENCY_CNT_CYC_OFFSET
        FIELD_DLY = (RES_LATENCY_CNT & STGPAT.RES_LATENCY_CNT_DLY) >> STGPAT.RES_LATENCY_CNT_DLY_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_CYC)[-2:],ltoa(FIELD_DLY)[-2:])]

################################################################################
#
class RES_LATENCY_MEAS:

    @staticmethod
    def description():
        return ['%4s%4s' % ('CYC', 'DLY'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(RES_LATENCY_MEAS):

        FIELD_CYC = (RES_LATENCY_MEAS & STGPAT.RES_LATENCY_MEAS_CYC) >> STGPAT.RES_LATENCY_MEAS_CYC_OFFSET
        FIELD_DLY = (RES_LATENCY_MEAS & STGPAT.RES_LATENCY_MEAS_DLY) >> STGPAT.RES_LATENCY_MEAS_DLY_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_CYC)[-2:],ltoa(FIELD_DLY)[-3:])]

################################################################################
#
class RLOAD_CAL:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(RLOAD_CAL):

        FIELD_VAL = (RLOAD_CAL & STGPAT.RLOAD_CAL_VAL) >> STGPAT.RLOAD_CAL_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class RLOAD_CAL_P:

    @staticmethod
    def description():
        return ['%7s%4s' % ('ADR_SS', 'ADR'),'%7s%4s' % ('------', '---')]

    @staticmethod
    def decode(RLOAD_CAL_P):

        FIELD_ADR_SS = (RLOAD_CAL_P & STGPAT.RLOAD_CAL_P_ADR_SS) >> STGPAT.RLOAD_CAL_P_ADR_SS_OFFSET
        FIELD_ADR = (RLOAD_CAL_P & STGPAT.RLOAD_CAL_P_ADR) >> STGPAT.RLOAD_CAL_P_ADR_OFFSET

        return ['%7s%4s' % (ltoa(FIELD_ADR_SS)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class RLOAD_VAL:

    @staticmethod
    def description():
        return ['%4s' % ('RES',),'%4s' % ('---',)]

    @staticmethod
    def decode(RLOAD_VAL):

        FIELD_RES = (RLOAD_VAL & STGPAT.RLOAD_VAL_RES) >> STGPAT.RLOAD_VAL_RES_OFFSET

        return ['%4s' % (ltoa(FIELD_RES)[-1:])]

################################################################################
#
class RLYCTRL0:

    @staticmethod
    def description():
        return ['%6s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('DIRTY', 'R14', 'R13', 'R12', 'R11', 'R08', 'R07', 'R06', 'R05', 'R04', 'R03', 'R02', 'R01'),'%6s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('-----', '---', '---', '---', '---', '---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(RLYCTRL0):

        FIELD_DIRTY = (RLYCTRL0 & STGPAT.RLYCTRL0_DIRTY) >> STGPAT.RLYCTRL0_DIRTY_OFFSET
        FIELD_R14 = (RLYCTRL0 & STGPAT.RLYCTRL0_R14) >> STGPAT.RLYCTRL0_R14_OFFSET
        FIELD_R13 = (RLYCTRL0 & STGPAT.RLYCTRL0_R13) >> STGPAT.RLYCTRL0_R13_OFFSET
        FIELD_R12 = (RLYCTRL0 & STGPAT.RLYCTRL0_R12) >> STGPAT.RLYCTRL0_R12_OFFSET
        FIELD_R11 = (RLYCTRL0 & STGPAT.RLYCTRL0_R11) >> STGPAT.RLYCTRL0_R11_OFFSET
        FIELD_R08 = (RLYCTRL0 & STGPAT.RLYCTRL0_R08) >> STGPAT.RLYCTRL0_R08_OFFSET
        FIELD_R07 = (RLYCTRL0 & STGPAT.RLYCTRL0_R07) >> STGPAT.RLYCTRL0_R07_OFFSET
        FIELD_R06 = (RLYCTRL0 & STGPAT.RLYCTRL0_R06) >> STGPAT.RLYCTRL0_R06_OFFSET
        FIELD_R05 = (RLYCTRL0 & STGPAT.RLYCTRL0_R05) >> STGPAT.RLYCTRL0_R05_OFFSET
        FIELD_R04 = (RLYCTRL0 & STGPAT.RLYCTRL0_R04) >> STGPAT.RLYCTRL0_R04_OFFSET
        FIELD_R03 = (RLYCTRL0 & STGPAT.RLYCTRL0_R03) >> STGPAT.RLYCTRL0_R03_OFFSET
        FIELD_R02 = (RLYCTRL0 & STGPAT.RLYCTRL0_R02) >> STGPAT.RLYCTRL0_R02_OFFSET
        FIELD_R01 = (RLYCTRL0 & STGPAT.RLYCTRL0_R01) >> STGPAT.RLYCTRL0_R01_OFFSET

        return ['%6s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_DIRTY)[-1:],ltoa(FIELD_R14)[-1:],ltoa(FIELD_R13)[-1:],ltoa(FIELD_R12)[-1:],ltoa(FIELD_R11)[-1:],ltoa(FIELD_R08)[-1:],ltoa(FIELD_R07)[-1:],ltoa(FIELD_R06)[-1:],ltoa(FIELD_R05)[-1:],ltoa(FIELD_R04)[-1:],ltoa(FIELD_R03)[-1:],ltoa(FIELD_R02)[-1:],ltoa(FIELD_R01)[-1:])]

################################################################################
#
class RLYCTRL1:

    @staticmethod
    def description():
        return ['%6s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('DIRTY', 'R28', 'R27', 'R26', 'R25', 'R24', 'R23', 'R22', 'R21', 'R18', 'R17', 'R16', 'R15'),'%6s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % ('-----', '---', '---', '---', '---', '---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(RLYCTRL1):

        FIELD_DIRTY = (RLYCTRL1 & STGPAT.RLYCTRL1_DIRTY) >> STGPAT.RLYCTRL1_DIRTY_OFFSET
        FIELD_R28 = (RLYCTRL1 & STGPAT.RLYCTRL1_R28) >> STGPAT.RLYCTRL1_R28_OFFSET
        FIELD_R27 = (RLYCTRL1 & STGPAT.RLYCTRL1_R27) >> STGPAT.RLYCTRL1_R27_OFFSET
        FIELD_R26 = (RLYCTRL1 & STGPAT.RLYCTRL1_R26) >> STGPAT.RLYCTRL1_R26_OFFSET
        FIELD_R25 = (RLYCTRL1 & STGPAT.RLYCTRL1_R25) >> STGPAT.RLYCTRL1_R25_OFFSET
        FIELD_R24 = (RLYCTRL1 & STGPAT.RLYCTRL1_R24) >> STGPAT.RLYCTRL1_R24_OFFSET
        FIELD_R23 = (RLYCTRL1 & STGPAT.RLYCTRL1_R23) >> STGPAT.RLYCTRL1_R23_OFFSET
        FIELD_R22 = (RLYCTRL1 & STGPAT.RLYCTRL1_R22) >> STGPAT.RLYCTRL1_R22_OFFSET
        FIELD_R21 = (RLYCTRL1 & STGPAT.RLYCTRL1_R21) >> STGPAT.RLYCTRL1_R21_OFFSET
        FIELD_R18 = (RLYCTRL1 & STGPAT.RLYCTRL1_R18) >> STGPAT.RLYCTRL1_R18_OFFSET
        FIELD_R17 = (RLYCTRL1 & STGPAT.RLYCTRL1_R17) >> STGPAT.RLYCTRL1_R17_OFFSET
        FIELD_R16 = (RLYCTRL1 & STGPAT.RLYCTRL1_R16) >> STGPAT.RLYCTRL1_R16_OFFSET
        FIELD_R15 = (RLYCTRL1 & STGPAT.RLYCTRL1_R15) >> STGPAT.RLYCTRL1_R15_OFFSET

        return ['%6s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_DIRTY)[-1:],ltoa(FIELD_R28)[-1:],ltoa(FIELD_R27)[-1:],ltoa(FIELD_R26)[-1:],ltoa(FIELD_R25)[-1:],ltoa(FIELD_R24)[-1:],ltoa(FIELD_R23)[-1:],ltoa(FIELD_R22)[-1:],ltoa(FIELD_R21)[-1:],ltoa(FIELD_R18)[-1:],ltoa(FIELD_R17)[-1:],ltoa(FIELD_R16)[-1:],ltoa(FIELD_R15)[-1:])]

################################################################################
#
class RLYCTRL_RB:

    @staticmethod
    def description():
        return ['%5s%5s%5s' % ('DAT3', 'DAT2', 'DAT1'),'%5s%5s%5s' % ('----', '----', '----')]

    @staticmethod
    def decode(RLYCTRL_RB):

        FIELD_DAT3 = (RLYCTRL_RB & STGPAT.RLYCTRL_RB_DAT3) >> STGPAT.RLYCTRL_RB_DAT3_OFFSET
        FIELD_DAT2 = (RLYCTRL_RB & STGPAT.RLYCTRL_RB_DAT2) >> STGPAT.RLYCTRL_RB_DAT2_OFFSET
        FIELD_DAT1 = (RLYCTRL_RB & STGPAT.RLYCTRL_RB_DAT1) >> STGPAT.RLYCTRL_RB_DAT1_OFFSET

        return ['%5s%5s%5s' % (ltoa(FIELD_DAT3)[-2:],ltoa(FIELD_DAT2)[-2:],ltoa(FIELD_DAT1)[-2:])]

################################################################################
#
class ROUT_CAL:

    @staticmethod
    def description():
        return ['%14s%11s%10s%14s%11s%10s' % ('HS_RO_SRCSINK', 'HS_RO_SINK', 'HS_RO_SRC', 'HV_RO_SRCSINK', 'HV_RO_SINK', 'HV_RO_SRC'),'%14s%11s%10s%14s%11s%10s' % ('-------------', '----------', '---------', '-------------', '----------', '---------')]

    @staticmethod
    def decode(ROUT_CAL):

        FIELD_HS_RO_SRCSINK = (ROUT_CAL & STGPAT.ROUT_CAL_HS_RO_SRCSINK) >> STGPAT.ROUT_CAL_HS_RO_SRCSINK_OFFSET
        FIELD_HS_RO_SINK = (ROUT_CAL & STGPAT.ROUT_CAL_HS_RO_SINK) >> STGPAT.ROUT_CAL_HS_RO_SINK_OFFSET
        FIELD_HS_RO_SRC = (ROUT_CAL & STGPAT.ROUT_CAL_HS_RO_SRC) >> STGPAT.ROUT_CAL_HS_RO_SRC_OFFSET
        FIELD_HV_RO_SRCSINK = (ROUT_CAL & STGPAT.ROUT_CAL_HV_RO_SRCSINK) >> STGPAT.ROUT_CAL_HV_RO_SRCSINK_OFFSET
        FIELD_HV_RO_SINK = (ROUT_CAL & STGPAT.ROUT_CAL_HV_RO_SINK) >> STGPAT.ROUT_CAL_HV_RO_SINK_OFFSET
        FIELD_HV_RO_SRC = (ROUT_CAL & STGPAT.ROUT_CAL_HV_RO_SRC) >> STGPAT.ROUT_CAL_HV_RO_SRC_OFFSET

        return ['%14s%11s%10s%14s%11s%10s' % (ltoa(FIELD_HS_RO_SRCSINK)[-1:],ltoa(FIELD_HS_RO_SINK)[-1:],ltoa(FIELD_HS_RO_SRC)[-1:],ltoa(FIELD_HV_RO_SRCSINK)[-1:],ltoa(FIELD_HV_RO_SINK)[-1:],ltoa(FIELD_HV_RO_SRC)[-1:])]

################################################################################
#
class ROUT_CAL_SS:

    @staticmethod
    def description():
        return ['%14s%11s%10s' % ('SS_RO_SRCSINK', 'SS_RO_SINK', 'SS_RO_SRC'),'%14s%11s%10s' % ('-------------', '----------', '---------')]

    @staticmethod
    def decode(ROUT_CAL_SS):

        FIELD_SS_RO_SRCSINK = (ROUT_CAL_SS & STGPAT.ROUT_CAL_SS_SS_RO_SRCSINK) >> STGPAT.ROUT_CAL_SS_SS_RO_SRCSINK_OFFSET
        FIELD_SS_RO_SINK = (ROUT_CAL_SS & STGPAT.ROUT_CAL_SS_SS_RO_SINK) >> STGPAT.ROUT_CAL_SS_SS_RO_SINK_OFFSET
        FIELD_SS_RO_SRC = (ROUT_CAL_SS & STGPAT.ROUT_CAL_SS_SS_RO_SRC) >> STGPAT.ROUT_CAL_SS_SS_RO_SRC_OFFSET

        return ['%14s%11s%10s' % (ltoa(FIELD_SS_RO_SRCSINK)[-1:],ltoa(FIELD_SS_RO_SINK)[-1:],ltoa(FIELD_SS_RO_SRC)[-1:])]

################################################################################
#
class RPTI_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RPTI_MEM):

        FIELD_DAT = (RPTI_MEM & STGPAT.RPTI_MEM_DAT) >> STGPAT.RPTI_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class RPTI_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(RPTI_MEM_P):

        FIELD_ADR = (RPTI_MEM_P & STGPAT.RPTI_MEM_P_ADR) >> STGPAT.RPTI_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class RSP_CEN_CFG:

    @staticmethod
    def description():
        return ['%5s%5s' % ('RSPM', 'RSPC'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(RSP_CEN_CFG):

        FIELD_RSPM = (RSP_CEN_CFG & STGPAT.RSP_CEN_CFG_RSPM) >> STGPAT.RSP_CEN_CFG_RSPM_OFFSET
        FIELD_RSPC = (RSP_CEN_CFG & STGPAT.RSP_CEN_CFG_RSPC) >> STGPAT.RSP_CEN_CFG_RSPC_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_RSPM)[-1:],ltoa(FIELD_RSPC)[-1:])]

################################################################################
#
class RSP_CHN_CFG:

    @staticmethod
    def description():
        return ['%5s' % ('MSPG',),'%5s' % ('----',)]

    @staticmethod
    def decode(RSP_CHN_CFG):

        FIELD_MSPG = (RSP_CHN_CFG & STGPAT.RSP_CHN_CFG_MSPG) >> STGPAT.RSP_CHN_CFG_MSPG_OFFSET

        return ['%5s' % (ltoa(FIELD_MSPG)[-1:])]

################################################################################
#
class RSP_IPTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSP_IPTR):

        FIELD_ADR = (RSP_IPTR & STGPAT.RSP_IPTR_ADR) >> STGPAT.RSP_IPTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class RSP_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSP_MEM):

        FIELD_DAT = (RSP_MEM & STGPAT.RSP_MEM_DAT) >> STGPAT.RSP_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class RSP_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(RSP_MEM_P):

        FIELD_ADR = (RSP_MEM_P & STGPAT.RSP_MEM_P_ADR) >> STGPAT.RSP_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class RSP_SOC:

    @staticmethod
    def description():
        return ['%4s%5s%4s' % ('EN', 'LGTH', 'STA'),'%4s%5s%4s' % ('---', '----', '---')]

    @staticmethod
    def decode(RSP_SOC):

        FIELD_EN = (RSP_SOC & STGPAT.RSP_SOC_EN) >> STGPAT.RSP_SOC_EN_OFFSET
        FIELD_LGTH = (RSP_SOC & STGPAT.RSP_SOC_LGTH) >> STGPAT.RSP_SOC_LGTH_OFFSET
        FIELD_STA = (RSP_SOC & STGPAT.RSP_SOC_STA) >> STGPAT.RSP_SOC_STA_OFFSET

        return ['%4s%5s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_LGTH)[-3:],ltoa(FIELD_STA)[-3:])]

################################################################################
#
class RSP_STPC:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSP_STPC):

        FIELD_DAT = (RSP_STPC & STGPAT.RSP_STPC_DAT) >> STGPAT.RSP_STPC_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class RSRC:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(RSRC):

        FIELD_DAT = (RSRC & SPEAR.RSRC_DAT) >> SPEAR.RSRC_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-2:])]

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

        FIELD_MAJOR = (SBSLV_REV & CPIN.SBSLV_REV_MAJOR) >> CPIN.SBSLV_REV_MAJOR_OFFSET
        FIELD_MINOR = (SBSLV_REV & CPIN.SBSLV_REV_MINOR) >> CPIN.SBSLV_REV_MINOR_OFFSET
        FIELD_REV = (SBSLV_REV & CPIN.SBSLV_REV_REV) >> CPIN.SBSLV_REV_REV_OFFSET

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
class SEQ_GOTO_PTR:

    @staticmethod
    def description():
        return ['%4s%9s' % ('EN', 'ADR'),'%4s%9s' % ('---', '--------')]

    @staticmethod
    def decode(SEQ_GOTO_PTR):

        FIELD_EN = (SEQ_GOTO_PTR & STGPAT.SEQ_GOTO_PTR_EN) >> STGPAT.SEQ_GOTO_PTR_EN_OFFSET
        FIELD_ADR = (SEQ_GOTO_PTR & STGPAT.SEQ_GOTO_PTR_ADR) >> STGPAT.SEQ_GOTO_PTR_ADR_OFFSET

        return ['%4s%9s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class SEQ_GOTO_PTR_P:

    @staticmethod
    def description():
        return ['%5s' % ('CNUM',),'%5s' % ('----',)]

    @staticmethod
    def decode(SEQ_GOTO_PTR_P):

        FIELD_CNUM = (SEQ_GOTO_PTR_P & STGPAT.SEQ_GOTO_PTR_P_CNUM) >> STGPAT.SEQ_GOTO_PTR_P_CNUM_OFFSET

        return ['%5s' % (ltoa(FIELD_CNUM)[-2:])]

################################################################################
#
class SEQ_JSRI:

    @staticmethod
    def description():
        return ['%6s%5s%5s' % ('SHORT', 'INDX', 'OFFS'),'%6s%5s%5s' % ('-----', '----', '----')]

    @staticmethod
    def decode(SEQ_JSRI):

        FIELD_SHORT = (SEQ_JSRI & STGPAT.SEQ_JSRI_SHORT) >> STGPAT.SEQ_JSRI_SHORT_OFFSET
        FIELD_INDX = (SEQ_JSRI & STGPAT.SEQ_JSRI_INDX) >> STGPAT.SEQ_JSRI_INDX_OFFSET
        FIELD_OFFS = (SEQ_JSRI & STGPAT.SEQ_JSRI_OFFS) >> STGPAT.SEQ_JSRI_OFFS_OFFSET

        return ['%6s%5s%5s' % (ltoa(FIELD_SHORT)[-1:],ltoa(FIELD_INDX)[-2:],ltoa(FIELD_OFFS)[-2:])]

################################################################################
#
class SEQ_STAT_FLG:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(SEQ_STAT_FLG):

        FIELD_VAL = (SEQ_STAT_FLG & STGPAT.SEQ_STAT_FLG_VAL) >> STGPAT.SEQ_STAT_FLG_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class SEQ_STAT_FLG_CLR:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(SEQ_STAT_FLG_CLR):

        FIELD_VAL = (SEQ_STAT_FLG_CLR & STGPAT.SEQ_STAT_FLG_CLR_VAL) >> STGPAT.SEQ_STAT_FLG_CLR_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class SEQ_STAT_FLG_SET:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(SEQ_STAT_FLG_SET):

        FIELD_VAL = (SEQ_STAT_FLG_SET & STGPAT.SEQ_STAT_FLG_SET_VAL) >> STGPAT.SEQ_STAT_FLG_SET_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class SIG_ID:

    @staticmethod
    def description():
        return ['%4s%4s' % ('EN', 'ID'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(SIG_ID):

        FIELD_EN = (SIG_ID & STGPAT.SIG_ID_EN) >> STGPAT.SIG_ID_EN_OFFSET
        FIELD_ID = (SIG_ID & STGPAT.SIG_ID_ID) >> STGPAT.SIG_ID_ID_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_ID)[-3:])]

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
class STATUS:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%8s%8s%9s%9s%9s%5s%4s%4s%4s%6s%9s%4s%5s%7s' % ('PGERR', 'TGERR', 'PSERR', 'SPERR', 'DCRDY', 'VMRDY', 'PE_BERR', 'DAC_ERR', 'LVL_BUSY', 'ADC_BUSY', 'CAP_DONE', 'CFLG', 'F3', 'F2', 'F1', 'PDONE', 'INIT_SEQ', 'KAP', 'BUSY', 'RUN_EN'),'%6s%6s%6s%6s%6s%6s%8s%8s%9s%9s%9s%5s%4s%4s%4s%6s%9s%4s%5s%7s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-------', '-------', '--------', '--------', '--------', '----', '---', '---', '---', '-----', '--------', '---', '----', '------')]

    @staticmethod
    def decode(STATUS):

        FIELD_PGERR = (STATUS & STGPAT.STATUS_PGERR) >> STGPAT.STATUS_PGERR_OFFSET
        FIELD_TGERR = (STATUS & STGPAT.STATUS_TGERR) >> STGPAT.STATUS_TGERR_OFFSET
        FIELD_PSERR = (STATUS & STGPAT.STATUS_PSERR) >> STGPAT.STATUS_PSERR_OFFSET
        FIELD_SPERR = (STATUS & STGPAT.STATUS_SPERR) >> STGPAT.STATUS_SPERR_OFFSET
        FIELD_DCRDY = (STATUS & STGPAT.STATUS_DCRDY) >> STGPAT.STATUS_DCRDY_OFFSET
        FIELD_VMRDY = (STATUS & STGPAT.STATUS_VMRDY) >> STGPAT.STATUS_VMRDY_OFFSET
        FIELD_PE_BERR = (STATUS & STGPAT.STATUS_PE_BERR) >> STGPAT.STATUS_PE_BERR_OFFSET
        FIELD_DAC_ERR = (STATUS & STGPAT.STATUS_DAC_ERR) >> STGPAT.STATUS_DAC_ERR_OFFSET
        FIELD_LVL_BUSY = (STATUS & STGPAT.STATUS_LVL_BUSY) >> STGPAT.STATUS_LVL_BUSY_OFFSET
        FIELD_ADC_BUSY = (STATUS & STGPAT.STATUS_ADC_BUSY) >> STGPAT.STATUS_ADC_BUSY_OFFSET
        FIELD_CAP_DONE = (STATUS & STGPAT.STATUS_CAP_DONE) >> STGPAT.STATUS_CAP_DONE_OFFSET
        FIELD_CFLG = (STATUS & STGPAT.STATUS_CFLG) >> STGPAT.STATUS_CFLG_OFFSET
        FIELD_F3 = (STATUS & STGPAT.STATUS_F3) >> STGPAT.STATUS_F3_OFFSET
        FIELD_F2 = (STATUS & STGPAT.STATUS_F2) >> STGPAT.STATUS_F2_OFFSET
        FIELD_F1 = (STATUS & STGPAT.STATUS_F1) >> STGPAT.STATUS_F1_OFFSET
        FIELD_PDONE = (STATUS & STGPAT.STATUS_PDONE) >> STGPAT.STATUS_PDONE_OFFSET
        FIELD_INIT_SEQ = (STATUS & STGPAT.STATUS_INIT_SEQ) >> STGPAT.STATUS_INIT_SEQ_OFFSET
        FIELD_KAP = (STATUS & STGPAT.STATUS_KAP) >> STGPAT.STATUS_KAP_OFFSET
        FIELD_BUSY = (STATUS & STGPAT.STATUS_BUSY) >> STGPAT.STATUS_BUSY_OFFSET
        FIELD_RUN_EN = (STATUS & STGPAT.STATUS_RUN_EN) >> STGPAT.STATUS_RUN_EN_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%8s%8s%9s%9s%9s%5s%4s%4s%4s%6s%9s%4s%5s%7s' % (ltoa(FIELD_PGERR)[-1:],ltoa(FIELD_TGERR)[-1:],ltoa(FIELD_PSERR)[-1:],ltoa(FIELD_SPERR)[-1:],ltoa(FIELD_DCRDY)[-1:],ltoa(FIELD_VMRDY)[-1:],ltoa(FIELD_PE_BERR)[-1:],ltoa(FIELD_DAC_ERR)[-1:],ltoa(FIELD_LVL_BUSY)[-1:],ltoa(FIELD_ADC_BUSY)[-1:],ltoa(FIELD_CAP_DONE)[-1:],ltoa(FIELD_CFLG)[-1:],ltoa(FIELD_F3)[-1:],ltoa(FIELD_F2)[-1:],ltoa(FIELD_F1)[-1:],ltoa(FIELD_PDONE)[-1:],ltoa(FIELD_INIT_SEQ)[-1:],ltoa(FIELD_KAP)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_RUN_EN)[-1:])]

################################################################################
#
class STB_TGMSK:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(STB_TGMSK):

        FIELD_DAT = (STB_TGMSK & SPEAR.STB_TGMSK_DAT) >> SPEAR.STB_TGMSK_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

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
class TESTMEM_D:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(TESTMEM_D):

        FIELD_DAT = (TESTMEM_D & SPEAR.TESTMEM_D_DAT) >> SPEAR.TESTMEM_D_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class TESTMEM_I:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(TESTMEM_I):

        FIELD_DAT = (TESTMEM_I & SPEAR.TESTMEM_I_DAT) >> SPEAR.TESTMEM_I_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class TESTMEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TESTMEM_P):

        FIELD_ADR = (TESTMEM_P & SPEAR.TESTMEM_P_ADR) >> SPEAR.TESTMEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TESTMEM_S:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(TESTMEM_S):

        FIELD_DAT = (TESTMEM_S & SPEAR.TESTMEM_S_DAT) >> SPEAR.TESTMEM_S_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class TEST_CFG:

    @staticmethod
    def description():
        return ['%6s%5s%4s%10s' % ('COUNT', 'STEP', 'RUN', 'TEST_MODE'),'%6s%5s%4s%10s' % ('-----', '----', '---', '---------')]

    @staticmethod
    def decode(TEST_CFG):

        FIELD_COUNT = (TEST_CFG & SPEAR.TEST_CFG_COUNT) >> SPEAR.TEST_CFG_COUNT_OFFSET
        FIELD_STEP = (TEST_CFG & SPEAR.TEST_CFG_STEP) >> SPEAR.TEST_CFG_STEP_OFFSET
        FIELD_RUN = (TEST_CFG & SPEAR.TEST_CFG_RUN) >> SPEAR.TEST_CFG_RUN_OFFSET
        FIELD_TEST_MODE = (TEST_CFG & SPEAR.TEST_CFG_TEST_MODE) >> SPEAR.TEST_CFG_TEST_MODE_OFFSET

        return ['%6s%5s%4s%10s' % (ltoa(FIELD_COUNT)[-2:],ltoa(FIELD_STEP)[-1:],ltoa(FIELD_RUN)[-1:],ltoa(FIELD_TEST_MODE)[-1:])]

################################################################################
#
class TGCAL_DAT0:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_DAT0):

        FIELD_DAT = (TGCAL_DAT0 & SPEAR.TGCAL_DAT0_DAT) >> SPEAR.TGCAL_DAT0_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_DAT1:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_DAT1):

        FIELD_DAT = (TGCAL_DAT1 & SPEAR.TGCAL_DAT1_DAT) >> SPEAR.TGCAL_DAT1_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_IOD0:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_IOD0):

        FIELD_DAT = (TGCAL_IOD0 & SPEAR.TGCAL_IOD0_DAT) >> SPEAR.TGCAL_IOD0_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_IOD1:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_IOD1):

        FIELD_DAT = (TGCAL_IOD1 & SPEAR.TGCAL_IOD1_DAT) >> SPEAR.TGCAL_IOD1_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_IOE0:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_IOE0):

        FIELD_DAT = (TGCAL_IOE0 & SPEAR.TGCAL_IOE0_DAT) >> SPEAR.TGCAL_IOE0_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_IOE1:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_IOE1):

        FIELD_DAT = (TGCAL_IOE1 & SPEAR.TGCAL_IOE1_DAT) >> SPEAR.TGCAL_IOE1_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_STB0A:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_STB0A):

        FIELD_DAT = (TGCAL_STB0A & SPEAR.TGCAL_STB0A_DAT) >> SPEAR.TGCAL_STB0A_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_STB0B:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_STB0B):

        FIELD_DAT = (TGCAL_STB0B & SPEAR.TGCAL_STB0B_DAT) >> SPEAR.TGCAL_STB0B_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_STB1A:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_STB1A):

        FIELD_DAT = (TGCAL_STB1A & SPEAR.TGCAL_STB1A_DAT) >> SPEAR.TGCAL_STB1A_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGCAL_STB1B:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGCAL_STB1B):

        FIELD_DAT = (TGCAL_STB1B & SPEAR.TGCAL_STB1B_DAT) >> SPEAR.TGCAL_STB1B_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGDRV:

    @staticmethod
    def description():
        return ['%7s%4s' % ('MSKDRV', 'DAT'),'%7s%4s' % ('------', '---')]

    @staticmethod
    def decode(TGDRV):

        FIELD_MSKDRV = (TGDRV & SPEAR.TGDRV_MSKDRV) >> SPEAR.TGDRV_MSKDRV_OFFSET
        FIELD_DAT = (TGDRV & SPEAR.TGDRV_DAT) >> SPEAR.TGDRV_DAT_OFFSET

        return ['%7s%4s' % (ltoa(FIELD_MSKDRV)[-1:],ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGFMT:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s%4s%4s%4s%4s' % ('FIOE', 'FDAT', 'HOLD', 'SIOE', 'SDAT', 'CH', 'CL', 'I', 'D'),'%5s%5s%5s%5s%5s%4s%4s%4s%4s' % ('----', '----', '----', '----', '----', '---', '---', '---', '---')]

    @staticmethod
    def decode(TGFMT):

        FIELD_FIOE = (TGFMT & SPEAR.TGFMT_FIOE) >> SPEAR.TGFMT_FIOE_OFFSET
        FIELD_FDAT = (TGFMT & SPEAR.TGFMT_FDAT) >> SPEAR.TGFMT_FDAT_OFFSET
        FIELD_HOLD = (TGFMT & SPEAR.TGFMT_HOLD) >> SPEAR.TGFMT_HOLD_OFFSET
        FIELD_SIOE = (TGFMT & SPEAR.TGFMT_SIOE) >> SPEAR.TGFMT_SIOE_OFFSET
        FIELD_SDAT = (TGFMT & SPEAR.TGFMT_SDAT) >> SPEAR.TGFMT_SDAT_OFFSET
        FIELD_CH = (TGFMT & SPEAR.TGFMT_CH) >> SPEAR.TGFMT_CH_OFFSET
        FIELD_CL = (TGFMT & SPEAR.TGFMT_CL) >> SPEAR.TGFMT_CL_OFFSET
        FIELD_I = (TGFMT & SPEAR.TGFMT_I) >> SPEAR.TGFMT_I_OFFSET
        FIELD_D = (TGFMT & SPEAR.TGFMT_D) >> SPEAR.TGFMT_D_OFFSET

        return ['%5s%5s%5s%5s%5s%4s%4s%4s%4s' % (ltoa(FIELD_FIOE)[-1:],ltoa(FIELD_FDAT)[-1:],ltoa(FIELD_HOLD)[-1:],ltoa(FIELD_SIOE)[-1:],ltoa(FIELD_SDAT)[-1:],ltoa(FIELD_CH)[-1:],ltoa(FIELD_CL)[-1:],ltoa(FIELD_I)[-1:],ltoa(FIELD_D)[-1:])]

################################################################################
#
class TGIOE:

    @staticmethod
    def description():
        return ['%7s%4s' % ('MSKIOE', 'DAT'),'%7s%4s' % ('------', '---')]

    @staticmethod
    def decode(TGIOE):

        FIELD_MSKIOE = (TGIOE & SPEAR.TGIOE_MSKIOE) >> SPEAR.TGIOE_MSKIOE_OFFSET
        FIELD_DAT = (TGIOE & SPEAR.TGIOE_DAT) >> SPEAR.TGIOE_DAT_OFFSET

        return ['%7s%4s' % (ltoa(FIELD_MSKIOE)[-1:],ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGMODE_DRV:

    @staticmethod
    def description():
        return ['%7s%12s%8s%11s%9s' % ('LJCDIV', 'DRIVER_MODE', 'CLKMODE', 'TERM_RLOAD', 'TERM_VTT'),'%7s%12s%8s%11s%9s' % ('------', '-----------', '-------', '----------', '--------')]

    @staticmethod
    def decode(TGMODE_DRV):

        FIELD_LJCDIV = (TGMODE_DRV & SPEAR.TGMODE_DRV_LJCDIV) >> SPEAR.TGMODE_DRV_LJCDIV_OFFSET
        FIELD_DRIVER_MODE = (TGMODE_DRV & SPEAR.TGMODE_DRV_DRIVER_MODE) >> SPEAR.TGMODE_DRV_DRIVER_MODE_OFFSET
        FIELD_CLKMODE = (TGMODE_DRV & SPEAR.TGMODE_DRV_CLKMODE) >> SPEAR.TGMODE_DRV_CLKMODE_OFFSET
        FIELD_TERM_RLOAD = (TGMODE_DRV & SPEAR.TGMODE_DRV_TERM_RLOAD) >> SPEAR.TGMODE_DRV_TERM_RLOAD_OFFSET
        FIELD_TERM_VTT = (TGMODE_DRV & SPEAR.TGMODE_DRV_TERM_VTT) >> SPEAR.TGMODE_DRV_TERM_VTT_OFFSET

        return ['%7s%12s%8s%11s%9s' % (ltoa(FIELD_LJCDIV)[-1:],ltoa(FIELD_DRIVER_MODE)[-1:],ltoa(FIELD_CLKMODE)[-1:],ltoa(FIELD_TERM_RLOAD)[-1:],ltoa(FIELD_TERM_VTT)[-1:])]

################################################################################
#
class TGMODE_STB:

    @staticmethod
    def description():
        return ['%7s%9s%9s%8s%9s%4s%4s' % ('FRCPTR', 'DDS_STBL', 'DDS_STBH', 'LOW_SEL', 'HIGH_SEL', 'PRE', 'STB'),'%7s%9s%9s%8s%9s%4s%4s' % ('------', '--------', '--------', '-------', '--------', '---', '---')]

    @staticmethod
    def decode(TGMODE_STB):

        FIELD_FRCPTR = (TGMODE_STB & SPEAR.TGMODE_STB_FRCPTR) >> SPEAR.TGMODE_STB_FRCPTR_OFFSET
        FIELD_DDS_STBL = (TGMODE_STB & SPEAR.TGMODE_STB_DDS_STBL) >> SPEAR.TGMODE_STB_DDS_STBL_OFFSET
        FIELD_DDS_STBH = (TGMODE_STB & SPEAR.TGMODE_STB_DDS_STBH) >> SPEAR.TGMODE_STB_DDS_STBH_OFFSET
        FIELD_LOW_SEL = (TGMODE_STB & SPEAR.TGMODE_STB_LOW_SEL) >> SPEAR.TGMODE_STB_LOW_SEL_OFFSET
        FIELD_HIGH_SEL = (TGMODE_STB & SPEAR.TGMODE_STB_HIGH_SEL) >> SPEAR.TGMODE_STB_HIGH_SEL_OFFSET
        FIELD_PRE = (TGMODE_STB & SPEAR.TGMODE_STB_PRE) >> SPEAR.TGMODE_STB_PRE_OFFSET
        FIELD_STB = (TGMODE_STB & SPEAR.TGMODE_STB_STB) >> SPEAR.TGMODE_STB_STB_OFFSET

        return ['%7s%9s%9s%8s%9s%4s%4s' % (ltoa(FIELD_FRCPTR)[-1:],ltoa(FIELD_DDS_STBL)[-1:],ltoa(FIELD_DDS_STBH)[-1:],ltoa(FIELD_LOW_SEL)[-1:],ltoa(FIELD_HIGH_SEL)[-1:],ltoa(FIELD_PRE)[-1:],ltoa(FIELD_STB)[-1:])]

################################################################################
#
class TGMODE_TST:

    @staticmethod
    def description():
        return ['%12s%12s' % ('COMPHI_SSEL', 'COMPLO_SSEL'),'%12s%12s' % ('-----------', '-----------')]

    @staticmethod
    def decode(TGMODE_TST):

        FIELD_COMPHI_SSEL = (TGMODE_TST & SPEAR.TGMODE_TST_COMPHI_SSEL) >> SPEAR.TGMODE_TST_COMPHI_SSEL_OFFSET
        FIELD_COMPLO_SSEL = (TGMODE_TST & SPEAR.TGMODE_TST_COMPLO_SSEL) >> SPEAR.TGMODE_TST_COMPLO_SSEL_OFFSET

        return ['%12s%12s' % (ltoa(FIELD_COMPHI_SSEL)[-1:],ltoa(FIELD_COMPLO_SSEL)[-1:])]

################################################################################
#
class TGMSK:

    @staticmethod
    def description():
        return ['%7s%7s%7s' % ('MSKSTB', 'MSKIOE', 'MSKDRV'),'%7s%7s%7s' % ('------', '------', '------')]

    @staticmethod
    def decode(TGMSK):

        FIELD_MSKSTB = (TGMSK & SPEAR.TGMSK_MSKSTB) >> SPEAR.TGMSK_MSKSTB_OFFSET
        FIELD_MSKIOE = (TGMSK & SPEAR.TGMSK_MSKIOE) >> SPEAR.TGMSK_MSKIOE_OFFSET
        FIELD_MSKDRV = (TGMSK & SPEAR.TGMSK_MSKDRV) >> SPEAR.TGMSK_MSKDRV_OFFSET

        return ['%7s%7s%7s' % (ltoa(FIELD_MSKSTB)[-1:],ltoa(FIELD_MSKIOE)[-1:],ltoa(FIELD_MSKDRV)[-1:])]

################################################################################
#
class TGOVR_DAT:

    @staticmethod
    def description():
        return ['%5s%5s' % ('DAT1', 'DAT0'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(TGOVR_DAT):

        FIELD_DAT1 = (TGOVR_DAT & SPEAR.TGOVR_DAT_DAT1) >> SPEAR.TGOVR_DAT_DAT1_OFFSET
        FIELD_DAT0 = (TGOVR_DAT & SPEAR.TGOVR_DAT_DAT0) >> SPEAR.TGOVR_DAT_DAT0_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_DAT1)[-2:],ltoa(FIELD_DAT0)[-2:])]

################################################################################
#
class TGOVR_IOE:

    @staticmethod
    def description():
        return ['%5s%5s' % ('IOE1', 'IOE0'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(TGOVR_IOE):

        FIELD_IOE1 = (TGOVR_IOE & SPEAR.TGOVR_IOE_IOE1) >> SPEAR.TGOVR_IOE_IOE1_OFFSET
        FIELD_IOE0 = (TGOVR_IOE & SPEAR.TGOVR_IOE_IOE0) >> SPEAR.TGOVR_IOE_IOE0_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_IOE1)[-2:],ltoa(FIELD_IOE0)[-2:])]

################################################################################
#
class TGOVR_STB0:

    @staticmethod
    def description():
        return ['%4s%4s' % ('A', 'B'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(TGOVR_STB0):

        FIELD_A = (TGOVR_STB0 & SPEAR.TGOVR_STB0_A) >> SPEAR.TGOVR_STB0_A_OFFSET
        FIELD_B = (TGOVR_STB0 & SPEAR.TGOVR_STB0_B) >> SPEAR.TGOVR_STB0_B_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_A)[-2:],ltoa(FIELD_B)[-2:])]

################################################################################
#
class TGOVR_STB1:

    @staticmethod
    def description():
        return ['%4s%4s' % ('A', 'B'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(TGOVR_STB1):

        FIELD_A = (TGOVR_STB1 & SPEAR.TGOVR_STB1_A) >> SPEAR.TGOVR_STB1_A_OFFSET
        FIELD_B = (TGOVR_STB1 & SPEAR.TGOVR_STB1_B) >> SPEAR.TGOVR_STB1_B_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_A)[-2:],ltoa(FIELD_B)[-2:])]

################################################################################
#
class TGPERIOD:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGPERIOD):

        FIELD_DAT = (TGPERIOD & SPEAR.TGPERIOD_DAT) >> SPEAR.TGPERIOD_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TGPERIOD_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGPERIOD_P):

        FIELD_ADR = (TGPERIOD_P & SPEAR.TGPERIOD_P_ADR) >> SPEAR.TGPERIOD_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TGPTR:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TGPTR):

        FIELD_ADR = (TGPTR & SPEAR.TGPTR_ADR) >> SPEAR.TGPTR_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TGSTB:

    @staticmethod
    def description():
        return ['%7s%4s' % ('MSKSTB', 'DAT'),'%7s%4s' % ('------', '---')]

    @staticmethod
    def decode(TGSTB):

        FIELD_MSKSTB = (TGSTB & SPEAR.TGSTB_MSKSTB) >> SPEAR.TGSTB_MSKSTB_OFFSET
        FIELD_DAT = (TGSTB & SPEAR.TGSTB_DAT) >> SPEAR.TGSTB_DAT_OFFSET

        return ['%7s%4s' % (ltoa(FIELD_MSKSTB)[-1:],ltoa(FIELD_DAT)[-3:])]

################################################################################
#
class TG_COMP_TRIG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%4s' % ('LVL', 'EN', 'EV', 'CMP', 'POL', 'CH'),'%4s%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(TG_COMP_TRIG):

        FIELD_LVL = (TG_COMP_TRIG & STGPAT.TG_COMP_TRIG_LVL) >> STGPAT.TG_COMP_TRIG_LVL_OFFSET
        FIELD_EN = (TG_COMP_TRIG & STGPAT.TG_COMP_TRIG_EN) >> STGPAT.TG_COMP_TRIG_EN_OFFSET
        FIELD_EV = (TG_COMP_TRIG & STGPAT.TG_COMP_TRIG_EV) >> STGPAT.TG_COMP_TRIG_EV_OFFSET
        FIELD_CMP = (TG_COMP_TRIG & STGPAT.TG_COMP_TRIG_CMP) >> STGPAT.TG_COMP_TRIG_CMP_OFFSET
        FIELD_POL = (TG_COMP_TRIG & STGPAT.TG_COMP_TRIG_POL) >> STGPAT.TG_COMP_TRIG_POL_OFFSET
        FIELD_CH = (TG_COMP_TRIG & STGPAT.TG_COMP_TRIG_CH) >> STGPAT.TG_COMP_TRIG_CH_OFFSET

        return ['%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_LVL)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_EV)[-1:],ltoa(FIELD_CMP)[-1:],ltoa(FIELD_POL)[-1:],ltoa(FIELD_CH)[-2:])]

################################################################################
#
class TG_CSR:

    @staticmethod
    def description():
        return ['%8s%5s%5s%5s%7s%10s%4s' % ('SAW_ERR', 'SERR', 'IERR', 'DERR', 'TSUERR', 'INH_TGERR', 'PFM'),'%8s%5s%5s%5s%7s%10s%4s' % ('-------', '----', '----', '----', '------', '---------', '---')]

    @staticmethod
    def decode(TG_CSR):

        FIELD_SAW_ERR = (TG_CSR & STGPAT.TG_CSR_SAW_ERR) >> STGPAT.TG_CSR_SAW_ERR_OFFSET
        FIELD_SERR = (TG_CSR & STGPAT.TG_CSR_SERR) >> STGPAT.TG_CSR_SERR_OFFSET
        FIELD_IERR = (TG_CSR & STGPAT.TG_CSR_IERR) >> STGPAT.TG_CSR_IERR_OFFSET
        FIELD_DERR = (TG_CSR & STGPAT.TG_CSR_DERR) >> STGPAT.TG_CSR_DERR_OFFSET
        FIELD_TSUERR = (TG_CSR & STGPAT.TG_CSR_TSUERR) >> STGPAT.TG_CSR_TSUERR_OFFSET
        FIELD_INH_TGERR = (TG_CSR & STGPAT.TG_CSR_INH_TGERR) >> STGPAT.TG_CSR_INH_TGERR_OFFSET
        FIELD_PFM = (TG_CSR & STGPAT.TG_CSR_PFM) >> STGPAT.TG_CSR_PFM_OFFSET

        return ['%8s%5s%5s%5s%7s%10s%4s' % (ltoa(FIELD_SAW_ERR)[-1:],ltoa(FIELD_SERR)[-1:],ltoa(FIELD_IERR)[-1:],ltoa(FIELD_DERR)[-1:],ltoa(FIELD_TSUERR)[-1:],ltoa(FIELD_INH_TGERR)[-1:],ltoa(FIELD_PFM)[-1:])]

################################################################################
#
class TG_DAC_PWRCTL:

    @staticmethod
    def description():
        return ['%7s' % ('FV_ENA',),'%7s' % ('------',)]

    @staticmethod
    def decode(TG_DAC_PWRCTL):

        FIELD_FV_ENA = (TG_DAC_PWRCTL & STGPAT.TG_DAC_PWRCTL_FV_ENA) >> STGPAT.TG_DAC_PWRCTL_FV_ENA_OFFSET

        return ['%7s' % (ltoa(FIELD_FV_ENA)[-1:])]

################################################################################
#
class TG_DRV:

    @staticmethod
    def description():
        return ['%4s%7s' % ('MSK', 'DAT'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(TG_DRV):

        FIELD_MSK = (TG_DRV & STGPAT.TG_DRV_MSK) >> STGPAT.TG_DRV_MSK_OFFSET
        FIELD_DAT = (TG_DRV & STGPAT.TG_DRV_DAT) >> STGPAT.TG_DRV_DAT_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_MSK)[-1:],ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class TG_DRVDAT_T0:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_DRVDAT_T0):

        FIELD_DAT = (TG_DRVDAT_T0 & STGPAT.TG_DRVDAT_T0_DAT) >> STGPAT.TG_DRVDAT_T0_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-1:])]

################################################################################
#
class TG_FMT:

    @staticmethod
    def description():
        return ['%5s%4s%4s%4s' % ('IOEN', 'DAT', 'EXP', 'MSK'),'%5s%4s%4s%4s' % ('----', '---', '---', '---')]

    @staticmethod
    def decode(TG_FMT):

        FIELD_IOEN = (TG_FMT & STGPAT.TG_FMT_IOEN) >> STGPAT.TG_FMT_IOEN_OFFSET
        FIELD_DAT = (TG_FMT & STGPAT.TG_FMT_DAT) >> STGPAT.TG_FMT_DAT_OFFSET
        FIELD_EXP = (TG_FMT & STGPAT.TG_FMT_EXP) >> STGPAT.TG_FMT_EXP_OFFSET
        FIELD_MSK = (TG_FMT & STGPAT.TG_FMT_MSK) >> STGPAT.TG_FMT_MSK_OFFSET

        return ['%5s%4s%4s%4s' % (ltoa(FIELD_IOEN)[-1:],ltoa(FIELD_DAT)[-1:],ltoa(FIELD_EXP)[-1:],ltoa(FIELD_MSK)[-1:])]

################################################################################
#
class TG_FMT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_FMT_P):

        FIELD_ADR = (TG_FMT_P & STGPAT.TG_FMT_P_ADR) >> STGPAT.TG_FMT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class TG_IOCK_T0:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_IOCK_T0):

        FIELD_DAT = (TG_IOCK_T0 & STGPAT.TG_IOCK_T0_DAT) >> STGPAT.TG_IOCK_T0_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-1:])]

################################################################################
#
class TG_IOE:

    @staticmethod
    def description():
        return ['%4s%7s' % ('MSK', 'DAT'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(TG_IOE):

        FIELD_MSK = (TG_IOE & STGPAT.TG_IOE_MSK) >> STGPAT.TG_IOE_MSK_OFFSET
        FIELD_DAT = (TG_IOE & STGPAT.TG_IOE_DAT) >> STGPAT.TG_IOE_DAT_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_MSK)[-1:],ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class TG_IOEN_T0:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_IOEN_T0):

        FIELD_DAT = (TG_IOEN_T0 & STGPAT.TG_IOEN_T0_DAT) >> STGPAT.TG_IOEN_T0_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-1:])]

################################################################################
#
class TG_LJC_DIV:

    @staticmethod
    def description():
        return ['%4s' % ('DIV',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_LJC_DIV):

        FIELD_DIV = (TG_LJC_DIV & STGPAT.TG_LJC_DIV_DIV) >> STGPAT.TG_LJC_DIV_DIV_OFFSET

        return ['%4s' % (ltoa(FIELD_DIV)[-1:])]

################################################################################
#
class TG_LTSA:

    @staticmethod
    def description():
        return ['%5s' % ('LTSA',),'%5s' % ('----',)]

    @staticmethod
    def decode(TG_LTSA):

        FIELD_LTSA = (TG_LTSA & STGPAT.TG_LTSA_LTSA) >> STGPAT.TG_LTSA_LTSA_OFFSET

        return ['%5s' % (ltoa(FIELD_LTSA)[-2:])]

################################################################################
#
class TG_LTSA_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_LTSA_P):

        FIELD_ADR = (TG_LTSA_P & STGPAT.TG_LTSA_P_ADR) >> STGPAT.TG_LTSA_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TG_MASK:

    @staticmethod
    def description():
        return ['%7s%7s%7s' % ('MSKSTB', 'MSKIOE', 'MSKDRV'),'%7s%7s%7s' % ('------', '------', '------')]

    @staticmethod
    def decode(TG_MASK):

        FIELD_MSKSTB = (TG_MASK & STGPAT.TG_MASK_MSKSTB) >> STGPAT.TG_MASK_MSKSTB_OFFSET
        FIELD_MSKIOE = (TG_MASK & STGPAT.TG_MASK_MSKIOE) >> STGPAT.TG_MASK_MSKIOE_OFFSET
        FIELD_MSKDRV = (TG_MASK & STGPAT.TG_MASK_MSKDRV) >> STGPAT.TG_MASK_MSKDRV_OFFSET

        return ['%7s%7s%7s' % (ltoa(FIELD_MSKSTB)[-1:],ltoa(FIELD_MSKIOE)[-1:],ltoa(FIELD_MSKDRV)[-1:])]

################################################################################
#
class TG_MODE_DRV:

    @staticmethod
    def description():
        return ['%7s%12s%8s%11s%9s' % ('LJCDIV', 'DRIVER_MODE', 'CLKMODE', 'TERM_RLOAD', 'TERM_VTT'),'%7s%12s%8s%11s%9s' % ('------', '-----------', '-------', '----------', '--------')]

    @staticmethod
    def decode(TG_MODE_DRV):

        FIELD_LJCDIV = (TG_MODE_DRV & STGPAT.TG_MODE_DRV_LJCDIV) >> STGPAT.TG_MODE_DRV_LJCDIV_OFFSET
        FIELD_DRIVER_MODE = (TG_MODE_DRV & STGPAT.TG_MODE_DRV_DRIVER_MODE) >> STGPAT.TG_MODE_DRV_DRIVER_MODE_OFFSET
        FIELD_CLKMODE = (TG_MODE_DRV & STGPAT.TG_MODE_DRV_CLKMODE) >> STGPAT.TG_MODE_DRV_CLKMODE_OFFSET
        FIELD_TERM_RLOAD = (TG_MODE_DRV & STGPAT.TG_MODE_DRV_TERM_RLOAD) >> STGPAT.TG_MODE_DRV_TERM_RLOAD_OFFSET
        FIELD_TERM_VTT = (TG_MODE_DRV & STGPAT.TG_MODE_DRV_TERM_VTT) >> STGPAT.TG_MODE_DRV_TERM_VTT_OFFSET

        return ['%7s%12s%8s%11s%9s' % (ltoa(FIELD_LJCDIV)[-1:],ltoa(FIELD_DRIVER_MODE)[-1:],ltoa(FIELD_CLKMODE)[-1:],ltoa(FIELD_TERM_RLOAD)[-1:],ltoa(FIELD_TERM_VTT)[-1:])]

################################################################################
#
class TG_MODE_STB:

    @staticmethod
    def description():
        return ['%7s%4s%7s%9s%9s%8s%9s%4s%4s' % ('SSC_FA', 'SSC', 'FRCPTR', 'DDS_STBL', 'DDS_STBH', 'LOW_SEL', 'HIGH_SEL', 'PRE', 'STB'),'%7s%4s%7s%9s%9s%8s%9s%4s%4s' % ('------', '---', '------', '--------', '--------', '-------', '--------', '---', '---')]

    @staticmethod
    def decode(TG_MODE_STB):

        FIELD_SSC_FA = (TG_MODE_STB & STGPAT.TG_MODE_STB_SSC_FA) >> STGPAT.TG_MODE_STB_SSC_FA_OFFSET
        FIELD_SSC = (TG_MODE_STB & STGPAT.TG_MODE_STB_SSC) >> STGPAT.TG_MODE_STB_SSC_OFFSET
        FIELD_FRCPTR = (TG_MODE_STB & STGPAT.TG_MODE_STB_FRCPTR) >> STGPAT.TG_MODE_STB_FRCPTR_OFFSET
        FIELD_DDS_STBL = (TG_MODE_STB & STGPAT.TG_MODE_STB_DDS_STBL) >> STGPAT.TG_MODE_STB_DDS_STBL_OFFSET
        FIELD_DDS_STBH = (TG_MODE_STB & STGPAT.TG_MODE_STB_DDS_STBH) >> STGPAT.TG_MODE_STB_DDS_STBH_OFFSET
        FIELD_LOW_SEL = (TG_MODE_STB & STGPAT.TG_MODE_STB_LOW_SEL) >> STGPAT.TG_MODE_STB_LOW_SEL_OFFSET
        FIELD_HIGH_SEL = (TG_MODE_STB & STGPAT.TG_MODE_STB_HIGH_SEL) >> STGPAT.TG_MODE_STB_HIGH_SEL_OFFSET
        FIELD_PRE = (TG_MODE_STB & STGPAT.TG_MODE_STB_PRE) >> STGPAT.TG_MODE_STB_PRE_OFFSET
        FIELD_STB = (TG_MODE_STB & STGPAT.TG_MODE_STB_STB) >> STGPAT.TG_MODE_STB_STB_OFFSET

        return ['%7s%4s%7s%9s%9s%8s%9s%4s%4s' % (ltoa(FIELD_SSC_FA)[-1:],ltoa(FIELD_SSC)[-1:],ltoa(FIELD_FRCPTR)[-1:],ltoa(FIELD_DDS_STBL)[-1:],ltoa(FIELD_DDS_STBH)[-1:],ltoa(FIELD_LOW_SEL)[-1:],ltoa(FIELD_HIGH_SEL)[-1:],ltoa(FIELD_PRE)[-1:],ltoa(FIELD_STB)[-1:])]

################################################################################
#
class TG_PEFMT:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s' % ('FIOE', 'FDAT', 'HOLD', 'SIOE', 'SDAT'),'%5s%5s%5s%5s%5s' % ('----', '----', '----', '----', '----')]

    @staticmethod
    def decode(TG_PEFMT):

        FIELD_FIOE = (TG_PEFMT & STGPAT.TG_PEFMT_FIOE) >> STGPAT.TG_PEFMT_FIOE_OFFSET
        FIELD_FDAT = (TG_PEFMT & STGPAT.TG_PEFMT_FDAT) >> STGPAT.TG_PEFMT_FDAT_OFFSET
        FIELD_HOLD = (TG_PEFMT & STGPAT.TG_PEFMT_HOLD) >> STGPAT.TG_PEFMT_HOLD_OFFSET
        FIELD_SIOE = (TG_PEFMT & STGPAT.TG_PEFMT_SIOE) >> STGPAT.TG_PEFMT_SIOE_OFFSET
        FIELD_SDAT = (TG_PEFMT & STGPAT.TG_PEFMT_SDAT) >> STGPAT.TG_PEFMT_SDAT_OFFSET

        return ['%5s%5s%5s%5s%5s' % (ltoa(FIELD_FIOE)[-1:],ltoa(FIELD_FDAT)[-1:],ltoa(FIELD_HOLD)[-1:],ltoa(FIELD_SIOE)[-1:],ltoa(FIELD_SDAT)[-1:])]

################################################################################
#
class TG_PERIOD:

    @staticmethod
    def description():
        return ['%7s' % ('DAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(TG_PERIOD):

        FIELD_DAT = (TG_PERIOD & STGPAT.TG_PERIOD_DAT) >> STGPAT.TG_PERIOD_DAT_OFFSET

        return ['%7s' % (ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class TG_PERIOD_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_PERIOD_P):

        FIELD_ADR = (TG_PERIOD_P & STGPAT.TG_PERIOD_P_ADR) >> STGPAT.TG_PERIOD_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TG_PMU_CFG:

    @staticmethod
    def description():
        return ['%14s%14s%7s%4s%5s%6s%8s' % ('DISC_COMP_OUT', 'CON_COMP_RSEN', 'REMOTE', 'FB', 'LOOP', 'FI_FV', 'CONNECT'),'%14s%14s%7s%4s%5s%6s%8s' % ('-------------', '-------------', '------', '---', '----', '-----', '-------')]

    @staticmethod
    def decode(TG_PMU_CFG):

        FIELD_DISC_COMP_OUT = (TG_PMU_CFG & STGPAT.TG_PMU_CFG_DISC_COMP_OUT) >> STGPAT.TG_PMU_CFG_DISC_COMP_OUT_OFFSET
        FIELD_CON_COMP_RSEN = (TG_PMU_CFG & STGPAT.TG_PMU_CFG_CON_COMP_RSEN) >> STGPAT.TG_PMU_CFG_CON_COMP_RSEN_OFFSET
        FIELD_REMOTE = (TG_PMU_CFG & STGPAT.TG_PMU_CFG_REMOTE) >> STGPAT.TG_PMU_CFG_REMOTE_OFFSET
        FIELD_FB = (TG_PMU_CFG & STGPAT.TG_PMU_CFG_FB) >> STGPAT.TG_PMU_CFG_FB_OFFSET
        FIELD_LOOP = (TG_PMU_CFG & STGPAT.TG_PMU_CFG_LOOP) >> STGPAT.TG_PMU_CFG_LOOP_OFFSET
        FIELD_FI_FV = (TG_PMU_CFG & STGPAT.TG_PMU_CFG_FI_FV) >> STGPAT.TG_PMU_CFG_FI_FV_OFFSET
        FIELD_CONNECT = (TG_PMU_CFG & STGPAT.TG_PMU_CFG_CONNECT) >> STGPAT.TG_PMU_CFG_CONNECT_OFFSET

        return ['%14s%14s%7s%4s%5s%6s%8s' % (ltoa(FIELD_DISC_COMP_OUT)[-1:],ltoa(FIELD_CON_COMP_RSEN)[-1:],ltoa(FIELD_REMOTE)[-1:],ltoa(FIELD_FB)[-1:],ltoa(FIELD_LOOP)[-1:],ltoa(FIELD_FI_FV)[-1:],ltoa(FIELD_CONNECT)[-1:])]

################################################################################
#
class TG_PMU_IRNG:

    @staticmethod
    def description():
        return ['%12s%13s%6s%4s' % ('CCOMPC_RSEN', 'DISC_COMP_OS', 'COMPC', 'RNG'),'%12s%13s%6s%4s' % ('-----------', '------------', '-----', '---')]

    @staticmethod
    def decode(TG_PMU_IRNG):

        FIELD_CCOMPC_RSEN = (TG_PMU_IRNG & STGPAT.TG_PMU_IRNG_CCOMPC_RSEN) >> STGPAT.TG_PMU_IRNG_CCOMPC_RSEN_OFFSET
        FIELD_DISC_COMP_OS = (TG_PMU_IRNG & STGPAT.TG_PMU_IRNG_DISC_COMP_OS) >> STGPAT.TG_PMU_IRNG_DISC_COMP_OS_OFFSET
        FIELD_COMPC = (TG_PMU_IRNG & STGPAT.TG_PMU_IRNG_COMPC) >> STGPAT.TG_PMU_IRNG_COMPC_OFFSET
        FIELD_RNG = (TG_PMU_IRNG & STGPAT.TG_PMU_IRNG_RNG) >> STGPAT.TG_PMU_IRNG_RNG_OFFSET

        return ['%12s%13s%6s%4s' % (ltoa(FIELD_CCOMPC_RSEN)[-1:],ltoa(FIELD_DISC_COMP_OS)[-1:],ltoa(FIELD_COMPC)[-2:],ltoa(FIELD_RNG)[-2:])]

################################################################################
#
class TG_RTDFF:

    @staticmethod
    def description():
        return ['%5s' % ('WDLY',),'%5s' % ('----',)]

    @staticmethod
    def decode(TG_RTDFF):

        FIELD_WDLY = (TG_RTDFF & STGPAT.TG_RTDFF_WDLY) >> STGPAT.TG_RTDFF_WDLY_OFFSET

        return ['%5s' % (ltoa(FIELD_WDLY)[-2:])]

################################################################################
#
class TG_STB:

    @staticmethod
    def description():
        return ['%4s%7s' % ('MSK', 'DAT'),'%4s%7s' % ('---', '------')]

    @staticmethod
    def decode(TG_STB):

        FIELD_MSK = (TG_STB & STGPAT.TG_STB_MSK) >> STGPAT.TG_STB_MSK_OFFSET
        FIELD_DAT = (TG_STB & STGPAT.TG_STB_DAT) >> STGPAT.TG_STB_DAT_OFFSET

        return ['%4s%7s' % (ltoa(FIELD_MSK)[-1:],ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class TG_STROBE_T0:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_STROBE_T0):

        FIELD_DAT = (TG_STROBE_T0 & STGPAT.TG_STROBE_T0_DAT) >> STGPAT.TG_STROBE_T0_DAT_OFFSET

        return ['%4s' % (ltoa(FIELD_DAT)[-1:])]

################################################################################
#
class TG_TIMESET_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TG_TIMESET_P):

        FIELD_ADR = (TG_TIMESET_P & STGPAT.TG_TIMESET_P_ADR) >> STGPAT.TG_TIMESET_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TG_WFCAP:

    @staticmethod
    def description():
        return ['%5s%5s%5s' % ('MODE', 'TMUV', 'WFCV'),'%5s%5s%5s' % ('----', '----', '----')]

    @staticmethod
    def decode(TG_WFCAP):

        FIELD_MODE = (TG_WFCAP & STGPAT.TG_WFCAP_MODE) >> STGPAT.TG_WFCAP_MODE_OFFSET
        FIELD_TMUV = (TG_WFCAP & STGPAT.TG_WFCAP_TMUV) >> STGPAT.TG_WFCAP_TMUV_OFFSET
        FIELD_WFCV = (TG_WFCAP & STGPAT.TG_WFCAP_WFCV) >> STGPAT.TG_WFCAP_WFCV_OFFSET

        return ['%5s%5s%5s' % (ltoa(FIELD_MODE)[-1:],ltoa(FIELD_TMUV)[-1:],ltoa(FIELD_WFCV)[-3:])]

################################################################################
#
class TM_FREQ_CSR:

    @staticmethod
    def description():
        return ['%4s%5s%4s' % ('EN', 'ARMD', 'BSY'),'%4s%5s%4s' % ('---', '----', '---')]

    @staticmethod
    def decode(TM_FREQ_CSR):

        FIELD_EN = (TM_FREQ_CSR & STGPAT.TM_FREQ_CSR_EN) >> STGPAT.TM_FREQ_CSR_EN_OFFSET
        FIELD_ARMD = (TM_FREQ_CSR & STGPAT.TM_FREQ_CSR_ARMD) >> STGPAT.TM_FREQ_CSR_ARMD_OFFSET
        FIELD_BSY = (TM_FREQ_CSR & STGPAT.TM_FREQ_CSR_BSY) >> STGPAT.TM_FREQ_CSR_BSY_OFFSET

        return ['%4s%5s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_ARMD)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class TM_FREQ_CTR:

    @staticmethod
    def description():
        return ['%4s%4s%4s%7s' % ('EN', 'CMP', 'OVF', 'CTR'),'%4s%4s%4s%7s' % ('---', '---', '---', '------')]

    @staticmethod
    def decode(TM_FREQ_CTR):

        FIELD_EN = (TM_FREQ_CTR & STGPAT.TM_FREQ_CTR_EN) >> STGPAT.TM_FREQ_CTR_EN_OFFSET
        FIELD_CMP = (TM_FREQ_CTR & STGPAT.TM_FREQ_CTR_CMP) >> STGPAT.TM_FREQ_CTR_CMP_OFFSET
        FIELD_OVF = (TM_FREQ_CTR & STGPAT.TM_FREQ_CTR_OVF) >> STGPAT.TM_FREQ_CTR_OVF_OFFSET
        FIELD_CTR = (TM_FREQ_CTR & STGPAT.TM_FREQ_CTR_CTR) >> STGPAT.TM_FREQ_CTR_CTR_OFFSET

        return ['%4s%4s%4s%7s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_CMP)[-1:],ltoa(FIELD_OVF)[-1:],ltoa(FIELD_CTR)[-6:])]

################################################################################
#
class TM_FREQ_GATE:

    @staticmethod
    def description():
        return ['%9s' % ('GATE',),'%9s' % ('--------',)]

    @staticmethod
    def decode(TM_FREQ_GATE):

        FIELD_GATE = (TM_FREQ_GATE & STGPAT.TM_FREQ_GATE_GATE) >> STGPAT.TM_FREQ_GATE_GATE_OFFSET

        return ['%9s' % (ltoa(FIELD_GATE)[-8:])]

################################################################################
#
class TM_GATE_DLY:

    @staticmethod
    def description():
        return ['%4s' % ('DLY',),'%4s' % ('---',)]

    @staticmethod
    def decode(TM_GATE_DLY):

        FIELD_DLY = (TM_GATE_DLY & STGPAT.TM_GATE_DLY_DLY) >> STGPAT.TM_GATE_DLY_DLY_OFFSET

        return ['%4s' % (ltoa(FIELD_DLY)[-2:])]

################################################################################
#
class TM_SAMPL_CSR:

    @staticmethod
    def description():
        return ['%4s%4s' % ('PER', 'DLY'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(TM_SAMPL_CSR):

        FIELD_PER = (TM_SAMPL_CSR & STGPAT.TM_SAMPL_CSR_PER) >> STGPAT.TM_SAMPL_CSR_PER_OFFSET
        FIELD_DLY = (TM_SAMPL_CSR & STGPAT.TM_SAMPL_CSR_DLY) >> STGPAT.TM_SAMPL_CSR_DLY_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_PER)[-2:],ltoa(FIELD_DLY)[-2:])]

################################################################################
#
class TM_TSU_CSR:

    @staticmethod
    def description():
        return ['%7s%4s%4s%4s%4s' % ('IN_MUX', 'TRG', 'EN', 'WT', 'BSY'),'%7s%4s%4s%4s%4s' % ('------', '---', '---', '---', '---')]

    @staticmethod
    def decode(TM_TSU_CSR):

        FIELD_IN_MUX = (TM_TSU_CSR & STGPAT.TM_TSU_CSR_IN_MUX) >> STGPAT.TM_TSU_CSR_IN_MUX_OFFSET
        FIELD_TRG = (TM_TSU_CSR & STGPAT.TM_TSU_CSR_TRG) >> STGPAT.TM_TSU_CSR_TRG_OFFSET
        FIELD_EN = (TM_TSU_CSR & STGPAT.TM_TSU_CSR_EN) >> STGPAT.TM_TSU_CSR_EN_OFFSET
        FIELD_WT = (TM_TSU_CSR & STGPAT.TM_TSU_CSR_WT) >> STGPAT.TM_TSU_CSR_WT_OFFSET
        FIELD_BSY = (TM_TSU_CSR & STGPAT.TM_TSU_CSR_BSY) >> STGPAT.TM_TSU_CSR_BSY_OFFSET

        return ['%7s%4s%4s%4s%4s' % (ltoa(FIELD_IN_MUX)[-1:],ltoa(FIELD_TRG)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_WT)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class TM_TSU_MEM:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%7s' % ('CHR', 'CHF', 'CLR', 'CLF', 'DAT'),'%4s%4s%4s%4s%7s' % ('---', '---', '---', '---', '------')]

    @staticmethod
    def decode(TM_TSU_MEM):

        FIELD_CHR = (TM_TSU_MEM & STGPAT.TM_TSU_MEM_CHR) >> STGPAT.TM_TSU_MEM_CHR_OFFSET
        FIELD_CHF = (TM_TSU_MEM & STGPAT.TM_TSU_MEM_CHF) >> STGPAT.TM_TSU_MEM_CHF_OFFSET
        FIELD_CLR = (TM_TSU_MEM & STGPAT.TM_TSU_MEM_CLR) >> STGPAT.TM_TSU_MEM_CLR_OFFSET
        FIELD_CLF = (TM_TSU_MEM & STGPAT.TM_TSU_MEM_CLF) >> STGPAT.TM_TSU_MEM_CLF_OFFSET
        FIELD_DAT = (TM_TSU_MEM & STGPAT.TM_TSU_MEM_DAT) >> STGPAT.TM_TSU_MEM_DAT_OFFSET

        return ['%4s%4s%4s%4s%7s' % (ltoa(FIELD_CHR)[-1:],ltoa(FIELD_CHF)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_CLF)[-1:],ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class TM_TSU_MODE:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%5s%5s%4s%4s' % ('CHR', 'CHF', 'CLR', 'CLF', 'REC', 'BUSY', 'REQS', 'MAX', 'ADR'),'%4s%4s%4s%4s%4s%5s%5s%4s%4s' % ('---', '---', '---', '---', '---', '----', '----', '---', '---')]

    @staticmethod
    def decode(TM_TSU_MODE):

        FIELD_CHR = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_CHR) >> STGPAT.TM_TSU_MODE_CHR_OFFSET
        FIELD_CHF = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_CHF) >> STGPAT.TM_TSU_MODE_CHF_OFFSET
        FIELD_CLR = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_CLR) >> STGPAT.TM_TSU_MODE_CLR_OFFSET
        FIELD_CLF = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_CLF) >> STGPAT.TM_TSU_MODE_CLF_OFFSET
        FIELD_REC = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_REC) >> STGPAT.TM_TSU_MODE_REC_OFFSET
        FIELD_BUSY = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_BUSY) >> STGPAT.TM_TSU_MODE_BUSY_OFFSET
        FIELD_REQS = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_REQS) >> STGPAT.TM_TSU_MODE_REQS_OFFSET
        FIELD_MAX = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_MAX) >> STGPAT.TM_TSU_MODE_MAX_OFFSET
        FIELD_ADR = (TM_TSU_MODE & STGPAT.TM_TSU_MODE_ADR) >> STGPAT.TM_TSU_MODE_ADR_OFFSET

        return ['%4s%4s%4s%4s%4s%5s%5s%4s%4s' % (ltoa(FIELD_CHR)[-1:],ltoa(FIELD_CHF)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_CLF)[-1:],ltoa(FIELD_REC)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_REQS)[-2:],ltoa(FIELD_MAX)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class TM_TSU_STMP:

    @staticmethod
    def description():
        return ['%7s' % ('DAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(TM_TSU_STMP):

        FIELD_DAT = (TM_TSU_STMP & STGPAT.TM_TSU_STMP_DAT) >> STGPAT.TM_TSU_STMP_DAT_OFFSET

        return ['%7s' % (ltoa(FIELD_DAT)[-6:])]

################################################################################
#
class TRIG_FLG_EN:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(TRIG_FLG_EN):

        FIELD_VAL = (TRIG_FLG_EN & STGPAT.TRIG_FLG_EN_VAL) >> STGPAT.TRIG_FLG_EN_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class TRIG_FLG_GEN:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(TRIG_FLG_GEN):

        FIELD_VAL = (TRIG_FLG_GEN & STGPAT.TRIG_FLG_GEN_VAL) >> STGPAT.TRIG_FLG_GEN_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class TXRX_ALIGN:

    @staticmethod
    def description():
        return ['%5s%5s%8s' % ('ALGN', 'LPBK', 'LPBK_EN'),'%5s%5s%8s' % ('----', '----', '-------')]

    @staticmethod
    def decode(TXRX_ALIGN):

        FIELD_ALGN = (TXRX_ALIGN & SPEAR.TXRX_ALIGN_ALGN) >> SPEAR.TXRX_ALIGN_ALGN_OFFSET
        FIELD_LPBK = (TXRX_ALIGN & SPEAR.TXRX_ALIGN_LPBK) >> SPEAR.TXRX_ALIGN_LPBK_OFFSET
        FIELD_LPBK_EN = (TXRX_ALIGN & SPEAR.TXRX_ALIGN_LPBK_EN) >> SPEAR.TXRX_ALIGN_LPBK_EN_OFFSET

        return ['%5s%5s%8s' % (ltoa(FIELD_ALGN)[-1:],ltoa(FIELD_LPBK)[-1:],ltoa(FIELD_LPBK_EN)[-1:])]

################################################################################
#
class VDAT:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(VDAT):

        FIELD_VAL = (VDAT & SPEAR.VDAT_VAL) >> SPEAR.VDAT_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class VDATPTR:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(VDATPTR):

        FIELD_ADR = (VDATPTR & SPEAR.VDATPTR_ADR) >> SPEAR.VDATPTR_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class VERN_FIX_SPAN:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(VERN_FIX_SPAN):

        FIELD_VAL = (VERN_FIX_SPAN & SPEAR.VERN_FIX_SPAN_VAL) >> SPEAR.VERN_FIX_SPAN_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class VERN_FIX_SPAN_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(VERN_FIX_SPAN_P):

        FIELD_ADR = (VERN_FIX_SPAN_P & SPEAR.VERN_FIX_SPAN_P_ADR) >> SPEAR.VERN_FIX_SPAN_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class VERN_SPAN:

    @staticmethod
    def description():
        return ['%4s%4s' % ('BYP', 'VAL'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(VERN_SPAN):

        FIELD_BYP = (VERN_SPAN & SPEAR.VERN_SPAN_BYP) >> SPEAR.VERN_SPAN_BYP_OFFSET
        FIELD_VAL = (VERN_SPAN & SPEAR.VERN_SPAN_VAL) >> SPEAR.VERN_SPAN_VAL_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_BYP)[-1:],ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class VERN_SPAN_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(VERN_SPAN_P):

        FIELD_ADR = (VERN_SPAN_P & SPEAR.VERN_SPAN_P_ADR) >> SPEAR.VERN_SPAN_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class VGEN_CACHE_LOG:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VGEN_CACHE_LOG):

        FIELD_DAT = (VGEN_CACHE_LOG & STGPAT.VGEN_CACHE_LOG_DAT) >> STGPAT.VGEN_CACHE_LOG_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VGEN_CACHE_LOG_P:

    @staticmethod
    def description():
        return ['%5s%4s%4s' % ('WADR', 'EN', 'ADR'),'%5s%4s%4s' % ('----', '---', '---')]

    @staticmethod
    def decode(VGEN_CACHE_LOG_P):

        FIELD_WADR = (VGEN_CACHE_LOG_P & STGPAT.VGEN_CACHE_LOG_P_WADR) >> STGPAT.VGEN_CACHE_LOG_P_WADR_OFFSET
        FIELD_EN = (VGEN_CACHE_LOG_P & STGPAT.VGEN_CACHE_LOG_P_EN) >> STGPAT.VGEN_CACHE_LOG_P_EN_OFFSET
        FIELD_ADR = (VGEN_CACHE_LOG_P & STGPAT.VGEN_CACHE_LOG_P_ADR) >> STGPAT.VGEN_CACHE_LOG_P_ADR_OFFSET

        return ['%5s%4s%4s' % (ltoa(FIELD_WADR)[-2:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class VGEN_CACHE_STAT:

    @staticmethod
    def description():
        return ['%8s%4s%4s' % ('ADR', 'ERR', 'ST'),'%8s%4s%4s' % ('-------', '---', '---')]

    @staticmethod
    def decode(VGEN_CACHE_STAT):

        FIELD_ADR = (VGEN_CACHE_STAT & STGPAT.VGEN_CACHE_STAT_ADR) >> STGPAT.VGEN_CACHE_STAT_ADR_OFFSET
        FIELD_ERR = (VGEN_CACHE_STAT & STGPAT.VGEN_CACHE_STAT_ERR) >> STGPAT.VGEN_CACHE_STAT_ERR_OFFSET
        FIELD_ST = (VGEN_CACHE_STAT & STGPAT.VGEN_CACHE_STAT_ST) >> STGPAT.VGEN_CACHE_STAT_ST_OFFSET

        return ['%8s%4s%4s' % (ltoa(FIELD_ADR)[-7:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_ST)[-1:])]

################################################################################
#
class VGEN_CACHE_STAT_P:

    @staticmethod
    def description():
        return ['%5s' % ('CNUM',),'%5s' % ('----',)]

    @staticmethod
    def decode(VGEN_CACHE_STAT_P):

        FIELD_CNUM = (VGEN_CACHE_STAT_P & STGPAT.VGEN_CACHE_STAT_P_CNUM) >> STGPAT.VGEN_CACHE_STAT_P_CNUM_OFFSET

        return ['%5s' % (ltoa(FIELD_CNUM)[-2:])]

################################################################################
#
class VGEN_CSR:

    @staticmethod
    def description():
        return ['%8s%10s%8s%8s%8s%8s%8s%8s%9s%8s%10s%8s%9s%8s%7s%5s%6s%9s%4s%5s%7s' % ('ADR_ERR', 'CACHE_ERR', 'FRM_ERR', 'JSR_ERR', 'RET_ERR', 'LPH_ERR', 'LPT_ERR', 'SEQ_ERR', 'MTCH_ERR', 'DSP_ERR', 'FRMTO_ERR', 'CLR_PAT', 'CPU_HALT', 'DSP_SEG', 'EN_KAP', 'KAPC', 'PDONE', 'INIT_SEQ', 'KAP', 'BUSY', 'RUN_EN'),'%8s%10s%8s%8s%8s%8s%8s%8s%9s%8s%10s%8s%9s%8s%7s%5s%6s%9s%4s%5s%7s' % ('-------', '---------', '-------', '-------', '-------', '-------', '-------', '-------', '--------', '-------', '---------', '-------', '--------', '-------', '------', '----', '-----', '--------', '---', '----', '------')]

    @staticmethod
    def decode(VGEN_CSR):

        FIELD_ADR_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_ADR_ERR) >> STGPAT.VGEN_CSR_ADR_ERR_OFFSET
        FIELD_CACHE_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_CACHE_ERR) >> STGPAT.VGEN_CSR_CACHE_ERR_OFFSET
        FIELD_FRM_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_FRM_ERR) >> STGPAT.VGEN_CSR_FRM_ERR_OFFSET
        FIELD_JSR_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_JSR_ERR) >> STGPAT.VGEN_CSR_JSR_ERR_OFFSET
        FIELD_RET_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_RET_ERR) >> STGPAT.VGEN_CSR_RET_ERR_OFFSET
        FIELD_LPH_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_LPH_ERR) >> STGPAT.VGEN_CSR_LPH_ERR_OFFSET
        FIELD_LPT_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_LPT_ERR) >> STGPAT.VGEN_CSR_LPT_ERR_OFFSET
        FIELD_SEQ_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_SEQ_ERR) >> STGPAT.VGEN_CSR_SEQ_ERR_OFFSET
        FIELD_MTCH_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_MTCH_ERR) >> STGPAT.VGEN_CSR_MTCH_ERR_OFFSET
        FIELD_DSP_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_DSP_ERR) >> STGPAT.VGEN_CSR_DSP_ERR_OFFSET
        FIELD_FRMTO_ERR = (VGEN_CSR & STGPAT.VGEN_CSR_FRMTO_ERR) >> STGPAT.VGEN_CSR_FRMTO_ERR_OFFSET
        FIELD_CLR_PAT = (VGEN_CSR & STGPAT.VGEN_CSR_CLR_PAT) >> STGPAT.VGEN_CSR_CLR_PAT_OFFSET
        FIELD_CPU_HALT = (VGEN_CSR & STGPAT.VGEN_CSR_CPU_HALT) >> STGPAT.VGEN_CSR_CPU_HALT_OFFSET
        FIELD_DSP_SEG = (VGEN_CSR & STGPAT.VGEN_CSR_DSP_SEG) >> STGPAT.VGEN_CSR_DSP_SEG_OFFSET
        FIELD_EN_KAP = (VGEN_CSR & STGPAT.VGEN_CSR_EN_KAP) >> STGPAT.VGEN_CSR_EN_KAP_OFFSET
        FIELD_KAPC = (VGEN_CSR & STGPAT.VGEN_CSR_KAPC) >> STGPAT.VGEN_CSR_KAPC_OFFSET
        FIELD_PDONE = (VGEN_CSR & STGPAT.VGEN_CSR_PDONE) >> STGPAT.VGEN_CSR_PDONE_OFFSET
        FIELD_INIT_SEQ = (VGEN_CSR & STGPAT.VGEN_CSR_INIT_SEQ) >> STGPAT.VGEN_CSR_INIT_SEQ_OFFSET
        FIELD_KAP = (VGEN_CSR & STGPAT.VGEN_CSR_KAP) >> STGPAT.VGEN_CSR_KAP_OFFSET
        FIELD_BUSY = (VGEN_CSR & STGPAT.VGEN_CSR_BUSY) >> STGPAT.VGEN_CSR_BUSY_OFFSET
        FIELD_RUN_EN = (VGEN_CSR & STGPAT.VGEN_CSR_RUN_EN) >> STGPAT.VGEN_CSR_RUN_EN_OFFSET

        return ['%8s%10s%8s%8s%8s%8s%8s%8s%9s%8s%10s%8s%9s%8s%7s%5s%6s%9s%4s%5s%7s' % (ltoa(FIELD_ADR_ERR)[-1:],ltoa(FIELD_CACHE_ERR)[-1:],ltoa(FIELD_FRM_ERR)[-1:],ltoa(FIELD_JSR_ERR)[-1:],ltoa(FIELD_RET_ERR)[-1:],ltoa(FIELD_LPH_ERR)[-1:],ltoa(FIELD_LPT_ERR)[-1:],ltoa(FIELD_SEQ_ERR)[-1:],ltoa(FIELD_MTCH_ERR)[-1:],ltoa(FIELD_DSP_ERR)[-1:],ltoa(FIELD_FRMTO_ERR)[-1:],ltoa(FIELD_CLR_PAT)[-1:],ltoa(FIELD_CPU_HALT)[-1:],ltoa(FIELD_DSP_SEG)[-1:],ltoa(FIELD_EN_KAP)[-1:],ltoa(FIELD_KAPC)[-1:],ltoa(FIELD_PDONE)[-1:],ltoa(FIELD_INIT_SEQ)[-1:],ltoa(FIELD_KAP)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_RUN_EN)[-1:])]

################################################################################
#
class VGEN_FRAME:

    @staticmethod
    def description():
        return ['%5s%5s' % ('CTR', 'LGTH'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(VGEN_FRAME):

        FIELD_CTR = (VGEN_FRAME & STGPAT.VGEN_FRAME_CTR) >> STGPAT.VGEN_FRAME_CTR_OFFSET
        FIELD_LGTH = (VGEN_FRAME & STGPAT.VGEN_FRAME_LGTH) >> STGPAT.VGEN_FRAME_LGTH_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_CTR)[-4:],ltoa(FIELD_LGTH)[-4:])]

################################################################################
#
class VGEN_STAT:

    @staticmethod
    def description():
        return ['%10s%6s%7s%8s%5s%5s%4s%5s%13s' % ('TRUE_FAIL', 'LP_TO', 'RPT_TO', 'MTCH_TO', 'DDUT', 'MBSY', 'FRM', 'SEQF', 'VGEN_SEQ_FLG'),'%10s%6s%7s%8s%5s%5s%4s%5s%13s' % ('---------', '-----', '------', '-------', '----', '----', '---', '----', '------------')]

    @staticmethod
    def decode(VGEN_STAT):

        FIELD_TRUE_FAIL = (VGEN_STAT & STGPAT.VGEN_STAT_TRUE_FAIL) >> STGPAT.VGEN_STAT_TRUE_FAIL_OFFSET
        FIELD_LP_TO = (VGEN_STAT & STGPAT.VGEN_STAT_LP_TO) >> STGPAT.VGEN_STAT_LP_TO_OFFSET
        FIELD_RPT_TO = (VGEN_STAT & STGPAT.VGEN_STAT_RPT_TO) >> STGPAT.VGEN_STAT_RPT_TO_OFFSET
        FIELD_MTCH_TO = (VGEN_STAT & STGPAT.VGEN_STAT_MTCH_TO) >> STGPAT.VGEN_STAT_MTCH_TO_OFFSET
        FIELD_DDUT = (VGEN_STAT & STGPAT.VGEN_STAT_DDUT) >> STGPAT.VGEN_STAT_DDUT_OFFSET
        FIELD_MBSY = (VGEN_STAT & STGPAT.VGEN_STAT_MBSY) >> STGPAT.VGEN_STAT_MBSY_OFFSET
        FIELD_FRM = (VGEN_STAT & STGPAT.VGEN_STAT_FRM) >> STGPAT.VGEN_STAT_FRM_OFFSET
        FIELD_SEQF = (VGEN_STAT & STGPAT.VGEN_STAT_SEQF) >> STGPAT.VGEN_STAT_SEQF_OFFSET
        FIELD_VGEN_SEQ_FLG = (VGEN_STAT & STGPAT.VGEN_STAT_VGEN_SEQ_FLG) >> STGPAT.VGEN_STAT_VGEN_SEQ_FLG_OFFSET

        return ['%10s%6s%7s%8s%5s%5s%4s%5s%13s' % (ltoa(FIELD_TRUE_FAIL)[-1:],ltoa(FIELD_LP_TO)[-2:],ltoa(FIELD_RPT_TO)[-1:],ltoa(FIELD_MTCH_TO)[-1:],ltoa(FIELD_DDUT)[-1:],ltoa(FIELD_MBSY)[-1:],ltoa(FIELD_FRM)[-1:],ltoa(FIELD_SEQF)[-1:],ltoa(FIELD_VGEN_SEQ_FLG)[-2:])]

################################################################################
#
class VLC_CSR:

    @staticmethod
    def description():
        return ['%7s%6s%11s%9s%4s%8s%6s%6s%6s%6s%6s' % ('INSTRM', 'INPRM', 'VLD_PTR_OF', 'VLCTL_SM', 'GB', 'VLC_RST', 'FLUSH', 'FETCH', 'AFTCH', 'AFLSH', 'DIRTY'),'%7s%6s%11s%9s%4s%8s%6s%6s%6s%6s%6s' % ('------', '-----', '----------', '--------', '---', '-------', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(VLC_CSR):

        FIELD_INSTRM = (VLC_CSR & STGPAT.VLC_CSR_INSTRM) >> STGPAT.VLC_CSR_INSTRM_OFFSET
        FIELD_INPRM = (VLC_CSR & STGPAT.VLC_CSR_INPRM) >> STGPAT.VLC_CSR_INPRM_OFFSET
        FIELD_VLD_PTR_OF = (VLC_CSR & STGPAT.VLC_CSR_VLD_PTR_OF) >> STGPAT.VLC_CSR_VLD_PTR_OF_OFFSET
        FIELD_VLCTL_SM = (VLC_CSR & STGPAT.VLC_CSR_VLCTL_SM) >> STGPAT.VLC_CSR_VLCTL_SM_OFFSET
        FIELD_GB = (VLC_CSR & STGPAT.VLC_CSR_GB) >> STGPAT.VLC_CSR_GB_OFFSET
        FIELD_VLC_RST = (VLC_CSR & STGPAT.VLC_CSR_VLC_RST) >> STGPAT.VLC_CSR_VLC_RST_OFFSET
        FIELD_FLUSH = (VLC_CSR & STGPAT.VLC_CSR_FLUSH) >> STGPAT.VLC_CSR_FLUSH_OFFSET
        FIELD_FETCH = (VLC_CSR & STGPAT.VLC_CSR_FETCH) >> STGPAT.VLC_CSR_FETCH_OFFSET
        FIELD_AFTCH = (VLC_CSR & STGPAT.VLC_CSR_AFTCH) >> STGPAT.VLC_CSR_AFTCH_OFFSET
        FIELD_AFLSH = (VLC_CSR & STGPAT.VLC_CSR_AFLSH) >> STGPAT.VLC_CSR_AFLSH_OFFSET
        FIELD_DIRTY = (VLC_CSR & STGPAT.VLC_CSR_DIRTY) >> STGPAT.VLC_CSR_DIRTY_OFFSET

        return ['%7s%6s%11s%9s%4s%8s%6s%6s%6s%6s%6s' % (ltoa(FIELD_INSTRM)[-1:],ltoa(FIELD_INPRM)[-1:],ltoa(FIELD_VLD_PTR_OF)[-1:],ltoa(FIELD_VLCTL_SM)[-1:],ltoa(FIELD_GB)[-2:],ltoa(FIELD_VLC_RST)[-1:],ltoa(FIELD_FLUSH)[-1:],ltoa(FIELD_FETCH)[-1:],ltoa(FIELD_AFTCH)[-1:],ltoa(FIELD_AFLSH)[-1:],ltoa(FIELD_DIRTY)[-1:])]

################################################################################
#
class VLD_CNT_ACT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(VLD_CNT_ACT):

        FIELD_VAL = (VLD_CNT_ACT & STGPAT.VLD_CNT_ACT_VAL) >> STGPAT.VLD_CNT_ACT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class VLD_CNT_EXP:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(VLD_CNT_EXP):

        FIELD_VAL = (VLD_CNT_EXP & STGPAT.VLD_CNT_EXP_VAL) >> STGPAT.VLD_CNT_EXP_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class VLD_CSR:

    @staticmethod
    def description():
        return ['%7s%10s%15s%10s%5s%4s%13s%4s%5s%10s' % ('VLD_SM', 'CACHE_ERR', 'V_CNT_MISMATCH', 'BAD_CRC32', 'BUSY', 'RST', 'FLUSH_PIPELN', 'RSP', 'MODE', 'CRC32_CHK'),'%7s%10s%15s%10s%5s%4s%13s%4s%5s%10s' % ('------', '---------', '--------------', '---------', '----', '---', '------------', '---', '----', '---------')]

    @staticmethod
    def decode(VLD_CSR):

        FIELD_VLD_SM = (VLD_CSR & STGPAT.VLD_CSR_VLD_SM) >> STGPAT.VLD_CSR_VLD_SM_OFFSET
        FIELD_CACHE_ERR = (VLD_CSR & STGPAT.VLD_CSR_CACHE_ERR) >> STGPAT.VLD_CSR_CACHE_ERR_OFFSET
        FIELD_V_CNT_MISMATCH = (VLD_CSR & STGPAT.VLD_CSR_V_CNT_MISMATCH) >> STGPAT.VLD_CSR_V_CNT_MISMATCH_OFFSET
        FIELD_BAD_CRC32 = (VLD_CSR & STGPAT.VLD_CSR_BAD_CRC32) >> STGPAT.VLD_CSR_BAD_CRC32_OFFSET
        FIELD_BUSY = (VLD_CSR & STGPAT.VLD_CSR_BUSY) >> STGPAT.VLD_CSR_BUSY_OFFSET
        FIELD_RST = (VLD_CSR & STGPAT.VLD_CSR_RST) >> STGPAT.VLD_CSR_RST_OFFSET
        FIELD_FLUSH_PIPELN = (VLD_CSR & STGPAT.VLD_CSR_FLUSH_PIPELN) >> STGPAT.VLD_CSR_FLUSH_PIPELN_OFFSET
        FIELD_RSP = (VLD_CSR & STGPAT.VLD_CSR_RSP) >> STGPAT.VLD_CSR_RSP_OFFSET
        FIELD_MODE = (VLD_CSR & STGPAT.VLD_CSR_MODE) >> STGPAT.VLD_CSR_MODE_OFFSET
        FIELD_CRC32_CHK = (VLD_CSR & STGPAT.VLD_CSR_CRC32_CHK) >> STGPAT.VLD_CSR_CRC32_CHK_OFFSET

        return ['%7s%10s%15s%10s%5s%4s%13s%4s%5s%10s' % (ltoa(FIELD_VLD_SM)[-2:],ltoa(FIELD_CACHE_ERR)[-1:],ltoa(FIELD_V_CNT_MISMATCH)[-1:],ltoa(FIELD_BAD_CRC32)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_FLUSH_PIPELN)[-1:],ltoa(FIELD_RSP)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_CRC32_CHK)[-1:])]

################################################################################
#
class VLD_DSP_BIT:

    @staticmethod
    def description():
        return ['%4s%4s' % ('EN', 'BIT'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(VLD_DSP_BIT):

        FIELD_EN = (VLD_DSP_BIT & STGPAT.VLD_DSP_BIT_EN) >> STGPAT.VLD_DSP_BIT_EN_OFFSET
        FIELD_BIT = (VLD_DSP_BIT & STGPAT.VLD_DSP_BIT_BIT) >> STGPAT.VLD_DSP_BIT_BIT_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_BIT)[-2:])]

################################################################################
#
class VLD_DSP_CSR:

    @staticmethod
    def description():
        return ['%9s%5s%5s%4s%4s' % ('VBIT_CLR', 'DSPC', 'VBIT', 'CH', 'MAX'),'%9s%5s%5s%4s%4s' % ('--------', '----', '----', '---', '---')]

    @staticmethod
    def decode(VLD_DSP_CSR):

        FIELD_VBIT_CLR = (VLD_DSP_CSR & STGPAT.VLD_DSP_CSR_VBIT_CLR) >> STGPAT.VLD_DSP_CSR_VBIT_CLR_OFFSET
        FIELD_DSPC = (VLD_DSP_CSR & STGPAT.VLD_DSP_CSR_DSPC) >> STGPAT.VLD_DSP_CSR_DSPC_OFFSET
        FIELD_VBIT = (VLD_DSP_CSR & STGPAT.VLD_DSP_CSR_VBIT) >> STGPAT.VLD_DSP_CSR_VBIT_OFFSET
        FIELD_CH = (VLD_DSP_CSR & STGPAT.VLD_DSP_CSR_CH) >> STGPAT.VLD_DSP_CSR_CH_OFFSET
        FIELD_MAX = (VLD_DSP_CSR & STGPAT.VLD_DSP_CSR_MAX) >> STGPAT.VLD_DSP_CSR_MAX_OFFSET

        return ['%9s%5s%5s%4s%4s' % (ltoa(FIELD_VBIT_CLR)[-1:],ltoa(FIELD_DSPC)[-2:],ltoa(FIELD_VBIT)[-1:],ltoa(FIELD_CH)[-2:],ltoa(FIELD_MAX)[-2:])]

################################################################################
#
class VLD_FINAL_CRC32:

    @staticmethod
    def description():
        return ['%9s' % ('CRC32',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VLD_FINAL_CRC32):

        FIELD_CRC32 = (VLD_FINAL_CRC32 & STGPAT.VLD_FINAL_CRC32_CRC32) >> STGPAT.VLD_FINAL_CRC32_CRC32_OFFSET

        return ['%9s' % (ltoa(FIELD_CRC32)[-8:])]

################################################################################
#
class VLD_PTR:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VLD_PTR):

        FIELD_ADR = (VLD_PTR & STGPAT.VLD_PTR_ADR) >> STGPAT.VLD_PTR_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class VLD_SCAN_ID:

    @staticmethod
    def description():
        return ['%4s%4s' % ('EN', 'NUM'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(VLD_SCAN_ID):

        FIELD_EN = (VLD_SCAN_ID & STGPAT.VLD_SCAN_ID_EN) >> STGPAT.VLD_SCAN_ID_EN_OFFSET
        FIELD_NUM = (VLD_SCAN_ID & STGPAT.VLD_SCAN_ID_NUM) >> STGPAT.VLD_SCAN_ID_NUM_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_NUM)[-3:])]

################################################################################
#
class VLD_SCAP:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VLD_SCAP):

        FIELD_DAT = (VLD_SCAP & STGPAT.VLD_SCAP_DAT) >> STGPAT.VLD_SCAP_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VLD_SCAP_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(VLD_SCAP_P):

        FIELD_ADR = (VLD_SCAP_P & STGPAT.VLD_SCAP_P_ADR) >> STGPAT.VLD_SCAP_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class VLD_SIGNAL_ID:

    @staticmethod
    def description():
        return ['%4s%4s' % ('EN', 'NUM'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(VLD_SIGNAL_ID):

        FIELD_EN = (VLD_SIGNAL_ID & STGPAT.VLD_SIGNAL_ID_EN) >> STGPAT.VLD_SIGNAL_ID_EN_OFFSET
        FIELD_NUM = (VLD_SIGNAL_ID & STGPAT.VLD_SIGNAL_ID_NUM) >> STGPAT.VLD_SIGNAL_ID_NUM_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_NUM)[-3:])]

################################################################################
#
class VLD_STREAM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VLD_STREAM):

        FIELD_DAT = (VLD_STREAM & STGPAT.VLD_STREAM_DAT) >> STGPAT.VLD_STREAM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_BIST_CSR:

    @staticmethod
    def description():
        return ['%12s%11s%9s%4s%8s%6s' % ('PAT_DAT_SEL', 'DAT_SEL_HI', 'EDAT_PTR', 'ERR', 'DAT_SEL', 'START'),'%12s%11s%9s%4s%8s%6s' % ('-----------', '----------', '--------', '---', '-------', '-----')]

    @staticmethod
    def decode(VMC_BIST_CSR):

        FIELD_PAT_DAT_SEL = (VMC_BIST_CSR & STGPAT.VMC_BIST_CSR_PAT_DAT_SEL) >> STGPAT.VMC_BIST_CSR_PAT_DAT_SEL_OFFSET
        FIELD_DAT_SEL_HI = (VMC_BIST_CSR & STGPAT.VMC_BIST_CSR_DAT_SEL_HI) >> STGPAT.VMC_BIST_CSR_DAT_SEL_HI_OFFSET
        FIELD_EDAT_PTR = (VMC_BIST_CSR & STGPAT.VMC_BIST_CSR_EDAT_PTR) >> STGPAT.VMC_BIST_CSR_EDAT_PTR_OFFSET
        FIELD_ERR = (VMC_BIST_CSR & STGPAT.VMC_BIST_CSR_ERR) >> STGPAT.VMC_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (VMC_BIST_CSR & STGPAT.VMC_BIST_CSR_DAT_SEL) >> STGPAT.VMC_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (VMC_BIST_CSR & STGPAT.VMC_BIST_CSR_START) >> STGPAT.VMC_BIST_CSR_START_OFFSET

        return ['%12s%11s%9s%4s%8s%6s' % (ltoa(FIELD_PAT_DAT_SEL)[-2:],ltoa(FIELD_DAT_SEL_HI)[-1:],ltoa(FIELD_EDAT_PTR)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class VMC_BIST_DPTH:

    @staticmethod
    def description():
        return ['%9s' % ('DEPTH',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_DPTH):

        FIELD_DEPTH = (VMC_BIST_DPTH & STGPAT.VMC_BIST_DPTH_DEPTH) >> STGPAT.VMC_BIST_DPTH_DEPTH_OFFSET

        return ['%9s' % (ltoa(FIELD_DEPTH)[-8:])]

################################################################################
#
class VMC_BIST_EADR:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_EADR):

        FIELD_ADDR = (VMC_BIST_EADR & STGPAT.VMC_BIST_EADR_ADDR) >> STGPAT.VMC_BIST_EADR_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class VMC_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_EDAT):

        FIELD_BITS = (VMC_BIST_EDAT & STGPAT.VMC_BIST_EDAT_BITS) >> STGPAT.VMC_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class VMC_BIST_EXP_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_EXP_DAT):

        FIELD_DAT = (VMC_BIST_EXP_DAT & STGPAT.VMC_BIST_EXP_DAT_DAT) >> STGPAT.VMC_BIST_EXP_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_BIST_PAT_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_PAT_DAT):

        FIELD_DAT = (VMC_BIST_PAT_DAT & STGPAT.VMC_BIST_PAT_DAT_DAT) >> STGPAT.VMC_BIST_PAT_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_BIST_RDMSK_H:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_RDMSK_H):

        FIELD_DAT = (VMC_BIST_RDMSK_H & STGPAT.VMC_BIST_RDMSK_H_DAT) >> STGPAT.VMC_BIST_RDMSK_H_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_BIST_RDMSK_L:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_RDMSK_L):

        FIELD_DAT = (VMC_BIST_RDMSK_L & STGPAT.VMC_BIST_RDMSK_L_DAT) >> STGPAT.VMC_BIST_RDMSK_L_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_BIST_WRMSK_H:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_WRMSK_H):

        FIELD_DAT = (VMC_BIST_WRMSK_H & STGPAT.VMC_BIST_WRMSK_H_DAT) >> STGPAT.VMC_BIST_WRMSK_H_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_BIST_WRMSK_L:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_BIST_WRMSK_L):

        FIELD_DAT = (VMC_BIST_WRMSK_L & STGPAT.VMC_BIST_WRMSK_L_DAT) >> STGPAT.VMC_BIST_WRMSK_L_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_DBG_IPTR_CRC:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_DBG_IPTR_CRC):

        FIELD_DAT = (VMC_DBG_IPTR_CRC & STGPAT.VMC_DBG_IPTR_CRC_DAT) >> STGPAT.VMC_DBG_IPTR_CRC_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_DBG_PCHK_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%5s%4s%4s%4s%4s' % ('IERR', 'VERR', 'WERR', 'PI', 'PV', 'PW', 'PTR'),'%5s%5s%5s%4s%4s%4s%4s' % ('----', '----', '----', '---', '---', '---', '---')]

    @staticmethod
    def decode(VMC_DBG_PCHK_CSR):

        FIELD_IERR = (VMC_DBG_PCHK_CSR & STGPAT.VMC_DBG_PCHK_CSR_IERR) >> STGPAT.VMC_DBG_PCHK_CSR_IERR_OFFSET
        FIELD_VERR = (VMC_DBG_PCHK_CSR & STGPAT.VMC_DBG_PCHK_CSR_VERR) >> STGPAT.VMC_DBG_PCHK_CSR_VERR_OFFSET
        FIELD_WERR = (VMC_DBG_PCHK_CSR & STGPAT.VMC_DBG_PCHK_CSR_WERR) >> STGPAT.VMC_DBG_PCHK_CSR_WERR_OFFSET
        FIELD_PI = (VMC_DBG_PCHK_CSR & STGPAT.VMC_DBG_PCHK_CSR_PI) >> STGPAT.VMC_DBG_PCHK_CSR_PI_OFFSET
        FIELD_PV = (VMC_DBG_PCHK_CSR & STGPAT.VMC_DBG_PCHK_CSR_PV) >> STGPAT.VMC_DBG_PCHK_CSR_PV_OFFSET
        FIELD_PW = (VMC_DBG_PCHK_CSR & STGPAT.VMC_DBG_PCHK_CSR_PW) >> STGPAT.VMC_DBG_PCHK_CSR_PW_OFFSET
        FIELD_PTR = (VMC_DBG_PCHK_CSR & STGPAT.VMC_DBG_PCHK_CSR_PTR) >> STGPAT.VMC_DBG_PCHK_CSR_PTR_OFFSET

        return ['%5s%5s%5s%4s%4s%4s%4s' % (ltoa(FIELD_IERR)[-1:],ltoa(FIELD_VERR)[-1:],ltoa(FIELD_WERR)[-1:],ltoa(FIELD_PI)[-1:],ltoa(FIELD_PV)[-1:],ltoa(FIELD_PW)[-1:],ltoa(FIELD_PTR)[-2:])]

################################################################################
#
class VMC_DBG_PCHK_RSLT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_DBG_PCHK_RSLT):

        FIELD_DAT = (VMC_DBG_PCHK_RSLT & STGPAT.VMC_DBG_PCHK_RSLT_DAT) >> STGPAT.VMC_DBG_PCHK_RSLT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_DBG_VD_CRC:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMC_DBG_VD_CRC):

        FIELD_DAT = (VMC_DBG_VD_CRC & STGPAT.VMC_DBG_VD_CRC_DAT) >> STGPAT.VMC_DBG_VD_CRC_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMC_DBG_VD_CRC_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(VMC_DBG_VD_CRC_P):

        FIELD_ADR = (VMC_DBG_VD_CRC_P & STGPAT.VMC_DBG_VD_CRC_P_ADR) >> STGPAT.VMC_DBG_VD_CRC_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class VMC_GSF_CSR:

    @staticmethod
    def description():
        return ['%7s%5s%4s%5s%4s' % ('PINGED', 'PING', 'RTD', 'LPBK', 'DLY'),'%7s%5s%4s%5s%4s' % ('------', '----', '---', '----', '---')]

    @staticmethod
    def decode(VMC_GSF_CSR):

        FIELD_PINGED = (VMC_GSF_CSR & STGPAT.VMC_GSF_CSR_PINGED) >> STGPAT.VMC_GSF_CSR_PINGED_OFFSET
        FIELD_PING = (VMC_GSF_CSR & STGPAT.VMC_GSF_CSR_PING) >> STGPAT.VMC_GSF_CSR_PING_OFFSET
        FIELD_RTD = (VMC_GSF_CSR & STGPAT.VMC_GSF_CSR_RTD) >> STGPAT.VMC_GSF_CSR_RTD_OFFSET
        FIELD_LPBK = (VMC_GSF_CSR & STGPAT.VMC_GSF_CSR_LPBK) >> STGPAT.VMC_GSF_CSR_LPBK_OFFSET
        FIELD_DLY = (VMC_GSF_CSR & STGPAT.VMC_GSF_CSR_DLY) >> STGPAT.VMC_GSF_CSR_DLY_OFFSET

        return ['%7s%5s%4s%5s%4s' % (ltoa(FIELD_PINGED)[-1:],ltoa(FIELD_PING)[-1:],ltoa(FIELD_RTD)[-2:],ltoa(FIELD_LPBK)[-1:],ltoa(FIELD_DLY)[-1:])]

################################################################################
#
class VMC_PI_FRC:

    @staticmethod
    def description():
        return ['%4s%5s%5s%5s%5s%5s' % ('FRC', 'INDX', 'RDAT', 'WDAT', 'WREN', 'RDEN'),'%4s%5s%5s%5s%5s%5s' % ('---', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(VMC_PI_FRC):

        FIELD_FRC = (VMC_PI_FRC & STGPAT.VMC_PI_FRC_FRC) >> STGPAT.VMC_PI_FRC_FRC_OFFSET
        FIELD_INDX = (VMC_PI_FRC & STGPAT.VMC_PI_FRC_INDX) >> STGPAT.VMC_PI_FRC_INDX_OFFSET
        FIELD_RDAT = (VMC_PI_FRC & STGPAT.VMC_PI_FRC_RDAT) >> STGPAT.VMC_PI_FRC_RDAT_OFFSET
        FIELD_WDAT = (VMC_PI_FRC & STGPAT.VMC_PI_FRC_WDAT) >> STGPAT.VMC_PI_FRC_WDAT_OFFSET
        FIELD_WREN = (VMC_PI_FRC & STGPAT.VMC_PI_FRC_WREN) >> STGPAT.VMC_PI_FRC_WREN_OFFSET
        FIELD_RDEN = (VMC_PI_FRC & STGPAT.VMC_PI_FRC_RDEN) >> STGPAT.VMC_PI_FRC_RDEN_OFFSET

        return ['%4s%5s%5s%5s%5s%5s' % (ltoa(FIELD_FRC)[-1:],ltoa(FIELD_INDX)[-1:],ltoa(FIELD_RDAT)[-2:],ltoa(FIELD_WDAT)[-2:],ltoa(FIELD_WREN)[-1:],ltoa(FIELD_RDEN)[-1:])]

################################################################################
#
class VMC_PRIME_DBG:

    @staticmethod
    def description():
        return ['%11s%11s%11s%11s%11s%12s%11s%7s%9s' % ('PVG_FRM_ST', 'PVG_LOP_ST', 'PVG_RPT_ST', 'PVG_PVC_ST', 'VLD_PRM_ST', 'PVPG_PRM_ST', 'VMC_ARB_ST', 'NO_DSP', 'NO_START'),'%11s%11s%11s%11s%11s%12s%11s%7s%9s' % ('----------', '----------', '----------', '----------', '----------', '-----------', '----------', '------', '--------')]

    @staticmethod
    def decode(VMC_PRIME_DBG):

        FIELD_PVG_FRM_ST = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_PVG_FRM_ST) >> STGPAT.VMC_PRIME_DBG_PVG_FRM_ST_OFFSET
        FIELD_PVG_LOP_ST = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_PVG_LOP_ST) >> STGPAT.VMC_PRIME_DBG_PVG_LOP_ST_OFFSET
        FIELD_PVG_RPT_ST = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_PVG_RPT_ST) >> STGPAT.VMC_PRIME_DBG_PVG_RPT_ST_OFFSET
        FIELD_PVG_PVC_ST = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_PVG_PVC_ST) >> STGPAT.VMC_PRIME_DBG_PVG_PVC_ST_OFFSET
        FIELD_VLD_PRM_ST = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_VLD_PRM_ST) >> STGPAT.VMC_PRIME_DBG_VLD_PRM_ST_OFFSET
        FIELD_PVPG_PRM_ST = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_PVPG_PRM_ST) >> STGPAT.VMC_PRIME_DBG_PVPG_PRM_ST_OFFSET
        FIELD_VMC_ARB_ST = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_VMC_ARB_ST) >> STGPAT.VMC_PRIME_DBG_VMC_ARB_ST_OFFSET
        FIELD_NO_DSP = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_NO_DSP) >> STGPAT.VMC_PRIME_DBG_NO_DSP_OFFSET
        FIELD_NO_START = (VMC_PRIME_DBG & STGPAT.VMC_PRIME_DBG_NO_START) >> STGPAT.VMC_PRIME_DBG_NO_START_OFFSET

        return ['%11s%11s%11s%11s%11s%12s%11s%7s%9s' % (ltoa(FIELD_PVG_FRM_ST)[-1:],ltoa(FIELD_PVG_LOP_ST)[-1:],ltoa(FIELD_PVG_RPT_ST)[-1:],ltoa(FIELD_PVG_PVC_ST)[-1:],ltoa(FIELD_VLD_PRM_ST)[-2:],ltoa(FIELD_PVPG_PRM_ST)[-1:],ltoa(FIELD_VMC_ARB_ST)[-1:],ltoa(FIELD_NO_DSP)[-1:],ltoa(FIELD_NO_START)[-1:])]

################################################################################
#
class VMC_REF_CSR:

    @staticmethod
    def description():
        return ['%16s%12s%6s%6s%5s' % ('MAX_CNT_REACHED', 'REF_MAX_CNT', 'PHASE', 'TIMER', 'MODE'),'%16s%12s%6s%6s%5s' % ('---------------', '-----------', '-----', '-----', '----')]

    @staticmethod
    def decode(VMC_REF_CSR):

        FIELD_MAX_CNT_REACHED = (VMC_REF_CSR & STGPAT.VMC_REF_CSR_MAX_CNT_REACHED) >> STGPAT.VMC_REF_CSR_MAX_CNT_REACHED_OFFSET
        FIELD_REF_MAX_CNT = (VMC_REF_CSR & STGPAT.VMC_REF_CSR_REF_MAX_CNT) >> STGPAT.VMC_REF_CSR_REF_MAX_CNT_OFFSET
        FIELD_PHASE = (VMC_REF_CSR & STGPAT.VMC_REF_CSR_PHASE) >> STGPAT.VMC_REF_CSR_PHASE_OFFSET
        FIELD_TIMER = (VMC_REF_CSR & STGPAT.VMC_REF_CSR_TIMER) >> STGPAT.VMC_REF_CSR_TIMER_OFFSET
        FIELD_MODE = (VMC_REF_CSR & STGPAT.VMC_REF_CSR_MODE) >> STGPAT.VMC_REF_CSR_MODE_OFFSET

        return ['%16s%12s%6s%6s%5s' % (ltoa(FIELD_MAX_CNT_REACHED)[-1:],ltoa(FIELD_REF_MAX_CNT)[-2:],ltoa(FIELD_PHASE)[-3:],ltoa(FIELD_TIMER)[-1:],ltoa(FIELD_MODE)[-1:])]

################################################################################
#
class VMEM_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMEM_DAT):

        FIELD_DAT = (VMEM_DAT & STGPAT.VMEM_DAT_DAT) >> STGPAT.VMEM_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class VMEM_DAT_P:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(VMEM_DAT_P):

        FIELD_ADR = (VMEM_DAT_P & STGPAT.VMEM_DAT_P_ADR) >> STGPAT.VMEM_DAT_P_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class VMEM_PAGE:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(VMEM_PAGE):

        FIELD_ADR = (VMEM_PAGE & STGPAT.VMEM_PAGE_ADR) >> STGPAT.VMEM_PAGE_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class VTERM:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(VTERM):

        FIELD_VAL = (VTERM & SPEAR.VTERM_VAL) >> SPEAR.VTERM_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class VTERM_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('DAC_ERR', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(VTERM_COR):

        FIELD_DAC_ERR = (VTERM_COR & STGPAT.VTERM_COR_DAC_ERR) >> STGPAT.VTERM_COR_DAC_ERR_OFFSET
        FIELD_VAL = (VTERM_COR & STGPAT.VTERM_COR_VAL) >> STGPAT.VTERM_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_DAC_ERR)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class VTERM_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(VTERM_REF):

        FIELD_VAL = (VTERM_REF & STGPAT.VTERM_REF_VAL) >> STGPAT.VTERM_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

#################################################################################
registry['decoders']['generic']['ADCBUS_SEL']           = ADCBUS_SEL.description, ADCBUS_SEL.decode
registry['decoders']['generic']['ADCBUS_XCTRL']         = ADCBUS_XCTRL.description, ADCBUS_XCTRL.decode
registry['decoders']['generic']['ADC_CAL_MODE']         = ADC_CAL_MODE.description, ADC_CAL_MODE.decode
registry['decoders']['generic']['ADC_MEAS']             = ADC_MEAS.description, ADC_MEAS.decode
registry['decoders']['generic']['ADC_MEAS_P']           = ADC_MEAS_P.description, ADC_MEAS_P.decode
registry['decoders']['generic']['ADC_MEAS_STIME']       = ADC_MEAS_STIME.description, ADC_MEAS_STIME.decode
registry['decoders']['generic']['ANA_MISC']             = ANA_MISC.description, ANA_MISC.decode
registry['decoders']['generic']['CALBUS_FRC']           = CALBUS_FRC.description, CALBUS_FRC.decode
registry['decoders']['generic']['CAP_VERN']             = CAP_VERN.description, CAP_VERN.decode
registry['decoders']['generic']['CGEN_ARM_ADR']         = CGEN_ARM_ADR.description, CGEN_ARM_ADR.decode
registry['decoders']['generic']['CGEN_CSR']             = CGEN_CSR.description, CGEN_CSR.decode
registry['decoders']['generic']['CGEN_CYC_CNT']         = CGEN_CYC_CNT.description, CGEN_CYC_CNT.decode
registry['decoders']['generic']['CGEN_INPUT_FILT_CSR']  = CGEN_INPUT_FILT_CSR.description, CGEN_INPUT_FILT_CSR.decode
registry['decoders']['generic']['CGEN_LEN']             = CGEN_LEN.description, CGEN_LEN.decode
registry['decoders']['generic']['CGEN_TRIG_CNT']        = CGEN_TRIG_CNT.description, CGEN_TRIG_CNT.decode
registry['decoders']['generic']['CHAN_BUS']             = CHAN_BUS.description, CHAN_BUS.decode
registry['decoders']['generic']['CLC_CSR']              = CLC_CSR.description, CLC_CSR.decode
registry['decoders']['generic']['CLC_DAT']              = CLC_DAT.description, CLC_DAT.decode
registry['decoders']['generic']['CLC_DAT_P']            = CLC_DAT_P.description, CLC_DAT_P.decode
registry['decoders']['generic']['CLC_MAP']              = CLC_MAP.description, CLC_MAP.decode
registry['decoders']['generic']['CLC_MAP_P']            = CLC_MAP_P.description, CLC_MAP_P.decode
registry['decoders']['generic']['CLC_PSERIAL']          = CLC_PSERIAL.description, CLC_PSERIAL.decode
registry['decoders']['generic']['CMPH']                 = CMPH.description, CMPH.decode
registry['decoders']['generic']['CMPH_TH_COR']          = CMPH_TH_COR.description, CMPH_TH_COR.decode
registry['decoders']['generic']['CMPH_TH_REF']          = CMPH_TH_REF.description, CMPH_TH_REF.decode
registry['decoders']['generic']['CMPL']                 = CMPL.description, CMPL.decode
registry['decoders']['generic']['CMPL_TH_COR']          = CMPL_TH_COR.description, CMPL_TH_COR.decode
registry['decoders']['generic']['CMPL_TH_REF']          = CMPL_TH_REF.description, CMPL_TH_REF.decode
registry['decoders']['generic']['CMP_CFG']              = CMP_CFG.description, CMP_CFG.decode
registry['decoders']['generic']['CMP_DIAG']             = CMP_DIAG.description, CMP_DIAG.decode
registry['decoders']['generic']['CM_BIST_CSR']          = CM_BIST_CSR.description, CM_BIST_CSR.decode
registry['decoders']['generic']['CM_BIST_DPTH']         = CM_BIST_DPTH.description, CM_BIST_DPTH.decode
registry['decoders']['generic']['CM_BIST_EADR']         = CM_BIST_EADR.description, CM_BIST_EADR.decode
registry['decoders']['generic']['CM_BIST_EDAT']         = CM_BIST_EDAT.description, CM_BIST_EDAT.decode
registry['decoders']['generic']['CM_ERR']               = CM_ERR.description, CM_ERR.decode
registry['decoders']['generic']['CSC_CSR']              = CSC_CSR.description, CSC_CSR.decode
registry['decoders']['generic']['CSC_PTR']              = CSC_PTR.description, CSC_PTR.decode
registry['decoders']['generic']['DAC_CTRL']             = DAC_CTRL.description, DAC_CTRL.decode
registry['decoders']['generic']['DAC_PWRCTL']           = DAC_PWRCTL.description, DAC_PWRCTL.decode
registry['decoders']['generic']['DAT_SEL_CFG']          = DAT_SEL_CFG.description, DAT_SEL_CFG.decode
registry['decoders']['generic']['DCMP_CSR']             = DCMP_CSR.description, DCMP_CSR.decode
registry['decoders']['generic']['DCMP_DAT']             = DCMP_DAT.description, DCMP_DAT.decode
registry['decoders']['generic']['DDSCSR']               = DDSCSR.description, DDSCSR.decode
registry['decoders']['generic']['DDSDAT0']              = DDSDAT0.description, DDSDAT0.decode
registry['decoders']['generic']['DDSDAT1']              = DDSDAT1.description, DDSDAT1.decode
registry['decoders']['generic']['DDSINST']              = DDSINST.description, DDSINST.decode
registry['decoders']['generic']['DEV_ID']               = DEV_ID.description, DEV_ID.decode
registry['decoders']['generic']['DEV_REV']              = DEV_REV.description, DEV_REV.decode
registry['decoders']['generic']['DIAG']                 = DIAG.description, DIAG.decode
registry['decoders']['generic']['DMA_CPUL']             = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']             = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']              = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DMUX0']                = DMUX0.description, DMUX0.decode
registry['decoders']['generic']['DMUX1']                = DMUX1.description, DMUX1.decode
registry['decoders']['generic']['DRH_COR']              = DRH_COR.description, DRH_COR.decode
registry['decoders']['generic']['DRH_REF']              = DRH_REF.description, DRH_REF.decode
registry['decoders']['generic']['DRL_COR']              = DRL_COR.description, DRL_COR.decode
registry['decoders']['generic']['DRL_REF']              = DRL_REF.description, DRL_REF.decode
registry['decoders']['generic']['DRVH']                 = DRVH.description, DRVH.decode
registry['decoders']['generic']['DRVL']                 = DRVL.description, DRVL.decode
registry['decoders']['generic']['DRVR_MODE']            = DRVR_MODE.description, DRVR_MODE.decode
registry['decoders']['generic']['DRVR_PWRCTL']          = DRVR_PWRCTL.description, DRVR_PWRCTL.decode
registry['decoders']['generic']['DRV_ROUT']             = DRV_ROUT.description, DRV_ROUT.decode
registry['decoders']['generic']['DRV_TGMSK']            = DRV_TGMSK.description, DRV_TGMSK.decode
registry['decoders']['generic']['DSPSOT_LEN']           = DSPSOT_LEN.description, DSPSOT_LEN.decode
registry['decoders']['generic']['DSPSOT_PTR']           = DSPSOT_PTR.description, DSPSOT_PTR.decode
registry['decoders']['generic']['DSP_CEN_CFG']          = DSP_CEN_CFG.description, DSP_CEN_CFG.decode
registry['decoders']['generic']['DSP_CHN_CFG']          = DSP_CHN_CFG.description, DSP_CHN_CFG.decode
registry['decoders']['generic']['DSP_IPTR']             = DSP_IPTR.description, DSP_IPTR.decode
registry['decoders']['generic']['DSP_ISEG']             = DSP_ISEG.description, DSP_ISEG.decode
registry['decoders']['generic']['DSP_MEM']              = DSP_MEM.description, DSP_MEM.decode
registry['decoders']['generic']['DSP_MEM_P']            = DSP_MEM_P.description, DSP_MEM_P.decode
registry['decoders']['generic']['DSP_SOC']              = DSP_SOC.description, DSP_SOC.decode
registry['decoders']['generic']['DSP_SOC_P']            = DSP_SOC_P.description, DSP_SOC_P.decode
registry['decoders']['generic']['DSP_STPC']             = DSP_STPC.description, DSP_STPC.decode
registry['decoders']['generic']['DSQ_BASE']             = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']              = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']             = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']              = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']            = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']            = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']          = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']             = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['DUT_CONNECT']          = DUT_CONNECT.description, DUT_CONNECT.decode
registry['decoders']['generic']['EVDSQ']                = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVGEN']                = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']                = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']               = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']               = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['EVTRG_DLY']            = EVTRG_DLY.description, EVTRG_DLY.decode
registry['decoders']['generic']['EXTPLL_CSR']           = EXTPLL_CSR.description, EXTPLL_CSR.decode
registry['decoders']['generic']['EXT_TREF_CSR']         = EXT_TREF_CSR.description, EXT_TREF_CSR.decode
registry['decoders']['generic']['FCC_CSR']              = FCC_CSR.description, FCC_CSR.decode
registry['decoders']['generic']['FCC_IFC']              = FCC_IFC.description, FCC_IFC.decode
registry['decoders']['generic']['FCC_SOC']              = FCC_SOC.description, FCC_SOC.decode
registry['decoders']['generic']['FCC_TRC']              = FCC_TRC.description, FCC_TRC.decode
registry['decoders']['generic']['FCC_TSTCA']            = FCC_TSTCA.description, FCC_TSTCA.decode
registry['decoders']['generic']['FCC_TSTCB']            = FCC_TSTCB.description, FCC_TSTCB.decode
registry['decoders']['generic']['FEATURE']              = FEATURE.description, FEATURE.decode
registry['decoders']['generic']['FI']                   = FI.description, FI.decode
registry['decoders']['generic']['FPGA_DIAG']            = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']             = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['FV']                   = FV.description, FV.decode
registry['decoders']['generic']['GFC_FAIL_CNT']         = GFC_FAIL_CNT.description, GFC_FAIL_CNT.decode
registry['decoders']['generic']['GLBL_CTRL']            = GLBL_CTRL.description, GLBL_CTRL.decode
registry['decoders']['generic']['GLBL_STAT']            = GLBL_STAT.description, GLBL_STAT.decode
registry['decoders']['generic']['GPIO']                 = GPIO.description, GPIO.decode
registry['decoders']['generic']['GWID_DAT']             = GWID_DAT.description, GWID_DAT.decode
registry['decoders']['generic']['GWID_P']               = GWID_P.description, GWID_P.decode
registry['decoders']['generic']['GWID_SCAN_DAT']        = GWID_SCAN_DAT.description, GWID_SCAN_DAT.decode
registry['decoders']['generic']['HIST_ARM_CTR']         = HIST_ARM_CTR.description, HIST_ARM_CTR.decode
registry['decoders']['generic']['HIST_CHI_CLO']         = HIST_CHI_CLO.description, HIST_CHI_CLO.decode
registry['decoders']['generic']['HIST_CHI_CLO_P']       = HIST_CHI_CLO_P.description, HIST_CHI_CLO_P.decode
registry['decoders']['generic']['HIST_CSR']             = HIST_CSR.description, HIST_CSR.decode
registry['decoders']['generic']['HIST_DSPGCNT']         = HIST_DSPGCNT.description, HIST_DSPGCNT.decode
registry['decoders']['generic']['HIST_DSPGCNT_P']       = HIST_DSPGCNT_P.description, HIST_DSPGCNT_P.decode
registry['decoders']['generic']['HIST_DSPG_RSPG_ADR']   = HIST_DSPG_RSPG_ADR.description, HIST_DSPG_RSPG_ADR.decode
registry['decoders']['generic']['HIST_DSPG_RSPG_ADR_P'] = HIST_DSPG_RSPG_ADR_P.description, HIST_DSPG_RSPG_ADR_P.decode
registry['decoders']['generic']['HIST_FAILDAT']         = HIST_FAILDAT.description, HIST_FAILDAT.decode
registry['decoders']['generic']['HIST_FAILDAT_P']       = HIST_FAILDAT_P.description, HIST_FAILDAT_P.decode
registry['decoders']['generic']['HIST_FAILS']           = HIST_FAILS.description, HIST_FAILS.decode
registry['decoders']['generic']['HIST_FAILS_P']         = HIST_FAILS_P.description, HIST_FAILS_P.decode
registry['decoders']['generic']['HIST_MSPGADR']         = HIST_MSPGADR.description, HIST_MSPGADR.decode
registry['decoders']['generic']['HIST_MSPGADR_P']       = HIST_MSPGADR_P.description, HIST_MSPGADR_P.decode
registry['decoders']['generic']['HIST_PATDAT']          = HIST_PATDAT.description, HIST_PATDAT.decode
registry['decoders']['generic']['HIST_PATDAT_P']        = HIST_PATDAT_P.description, HIST_PATDAT_P.decode
registry['decoders']['generic']['HIST_PVPGADR']         = HIST_PVPGADR.description, HIST_PVPGADR.decode
registry['decoders']['generic']['HIST_PVPGADR_P']       = HIST_PVPGADR_P.description, HIST_PVPGADR_P.decode
registry['decoders']['generic']['HIST_TCI_MSP']         = HIST_TCI_MSP.description, HIST_TCI_MSP.decode
registry['decoders']['generic']['HIST_TCI_MSP_P']       = HIST_TCI_MSP_P.description, HIST_TCI_MSP_P.decode
registry['decoders']['generic']['HIST_TSADR']           = HIST_TSADR.description, HIST_TSADR.decode
registry['decoders']['generic']['HIST_TSADR_P']         = HIST_TSADR_P.description, HIST_TSADR_P.decode
registry['decoders']['generic']['HIST_TSTC']            = HIST_TSTC.description, HIST_TSTC.decode
registry['decoders']['generic']['HIST_TSTC_P']          = HIST_TSTC_P.description, HIST_TSTC_P.decode
registry['decoders']['generic']['HIST_WADR']            = HIST_WADR.description, HIST_WADR.decode
registry['decoders']['generic']['HS_MODE']              = HS_MODE.description, HS_MODE.decode
registry['decoders']['generic']['I2C_CSR']              = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']               = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']               = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['IOE_TGMSK']            = IOE_TGMSK.description, IOE_TGMSK.decode
registry['decoders']['generic']['ITRG_CSR']             = ITRG_CSR.description, ITRG_CSR.decode
registry['decoders']['generic']['ITRG_CSR_P']           = ITRG_CSR_P.description, ITRG_CSR_P.decode
registry['decoders']['generic']['JTAG_CSR']             = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']             = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']             = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']              = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['KAPVEC_LEN']           = KAPVEC_LEN.description, KAPVEC_LEN.decode
registry['decoders']['generic']['KAPVEC_PTR']           = KAPVEC_PTR.description, KAPVEC_PTR.decode
registry['decoders']['generic']['KAP_IPTR']             = KAP_IPTR.description, KAP_IPTR.decode
registry['decoders']['generic']['KAP_MEM']              = KAP_MEM.description, KAP_MEM.decode
registry['decoders']['generic']['KAP_MEM_P']            = KAP_MEM_P.description, KAP_MEM_P.decode
registry['decoders']['generic']['LFSR']                 = LFSR.description, LFSR.decode
registry['decoders']['generic']['LST_XFER']             = LST_XFER.description, LST_XFER.decode
registry['decoders']['generic']['LVL_CAL']              = LVL_CAL.description, LVL_CAL.decode
registry['decoders']['generic']['LVL_CAL_P']            = LVL_CAL_P.description, LVL_CAL_P.decode
registry['decoders']['generic']['LVL_CAL_SS']           = LVL_CAL_SS.description, LVL_CAL_SS.decode
registry['decoders']['generic']['LVL_CAL_SS_P']         = LVL_CAL_SS_P.description, LVL_CAL_SS_P.decode
registry['decoders']['generic']['LVL_STATUS']           = LVL_STATUS.description, LVL_STATUS.decode
registry['decoders']['generic']['MOON_REF50_CNT']       = MOON_REF50_CNT.description, MOON_REF50_CNT.decode
registry['decoders']['generic']['MSPVEC_LEN']           = MSPVEC_LEN.description, MSPVEC_LEN.decode
registry['decoders']['generic']['MSPVEC_PTR']           = MSPVEC_PTR.description, MSPVEC_PTR.decode
registry['decoders']['generic']['MSP_CHN_CFG']          = MSP_CHN_CFG.description, MSP_CHN_CFG.decode
registry['decoders']['generic']['MSP_FRAME']            = MSP_FRAME.description, MSP_FRAME.decode
registry['decoders']['generic']['MSP_IPTR']             = MSP_IPTR.description, MSP_IPTR.decode
registry['decoders']['generic']['MSP_MEM']              = MSP_MEM.description, MSP_MEM.decode
registry['decoders']['generic']['MSP_MEM_P']            = MSP_MEM_P.description, MSP_MEM_P.decode
registry['decoders']['generic']['MSP_STAT']             = MSP_STAT.description, MSP_STAT.decode
registry['decoders']['generic']['MSYNC_DLY']            = MSYNC_DLY.description, MSYNC_DLY.decode
registry['decoders']['generic']['PAT_RST']              = PAT_RST.description, PAT_RST.decode
registry['decoders']['generic']['PAT_SEL']              = PAT_SEL.description, PAT_SEL.decode
registry['decoders']['generic']['PAT_SEL_CFG']          = PAT_SEL_CFG.description, PAT_SEL_CFG.decode
registry['decoders']['generic']['PAT_SEL_P']            = PAT_SEL_P.description, PAT_SEL_P.decode
registry['decoders']['generic']['PAT_START_CLK_CNT']    = PAT_START_CLK_CNT.description, PAT_START_CLK_CNT.decode
registry['decoders']['generic']['PAT_START_CSR']        = PAT_START_CSR.description, PAT_START_CSR.decode
registry['decoders']['generic']['PAT_START_INST_T0']    = PAT_START_INST_T0.description, PAT_START_INST_T0.decode
registry['decoders']['generic']['PAT_START_MOON_CNT']   = PAT_START_MOON_CNT.description, PAT_START_MOON_CNT.decode
registry['decoders']['generic']['PAT_START_PM']         = PAT_START_PM.description, PAT_START_PM.decode
registry['decoders']['generic']['PAT_TRG_DLY']          = PAT_TRG_DLY.description, PAT_TRG_DLY.decode
registry['decoders']['generic']['PE_C2_INVERT']         = PE_C2_INVERT.description, PE_C2_INVERT.decode
registry['decoders']['generic']['PE_C2_RSLT']           = PE_C2_RSLT.description, PE_C2_RSLT.decode
registry['decoders']['generic']['PE_C2_TRAIN_CSR']      = PE_C2_TRAIN_CSR.description, PE_C2_TRAIN_CSR.decode
registry['decoders']['generic']['PE_LPBK_PHASE']        = PE_LPBK_PHASE.description, PE_LPBK_PHASE.decode
registry['decoders']['generic']['PE_LPBK_RSLT']         = PE_LPBK_RSLT.description, PE_LPBK_RSLT.decode
registry['decoders']['generic']['PE_RX_BIT_SHIFT']      = PE_RX_BIT_SHIFT.description, PE_RX_BIT_SHIFT.decode
registry['decoders']['generic']['PE_RX_PHASE']          = PE_RX_PHASE.description, PE_RX_PHASE.decode
registry['decoders']['generic']['PE_RX_PHASE_MEAS']     = PE_RX_PHASE_MEAS.description, PE_RX_PHASE_MEAS.decode
registry['decoders']['generic']['PE_RX_RB']             = PE_RX_RB.description, PE_RX_RB.decode
registry['decoders']['generic']['PE_RX_SWP_LTCH_L']     = PE_RX_SWP_LTCH_L.description, PE_RX_SWP_LTCH_L.decode
registry['decoders']['generic']['PE_RX_SWP_LTCH_U']     = PE_RX_SWP_LTCH_U.description, PE_RX_SWP_LTCH_U.decode
registry['decoders']['generic']['PE_RX_SWP_VAL_L']      = PE_RX_SWP_VAL_L.description, PE_RX_SWP_VAL_L.decode
registry['decoders']['generic']['PE_RX_SWP_VAL_U']      = PE_RX_SWP_VAL_U.description, PE_RX_SWP_VAL_U.decode
registry['decoders']['generic']['PE_RX_TRAIN_CSR']      = PE_RX_TRAIN_CSR.description, PE_RX_TRAIN_CSR.decode
registry['decoders']['generic']['PE_TRAIN_EN']          = PE_TRAIN_EN.description, PE_TRAIN_EN.decode
registry['decoders']['generic']['PE_TX_BIT_SHIFT']      = PE_TX_BIT_SHIFT.description, PE_TX_BIT_SHIFT.decode
registry['decoders']['generic']['PE_TX_FRC']            = PE_TX_FRC.description, PE_TX_FRC.decode
registry['decoders']['generic']['PE_TX_FRC_MODE']       = PE_TX_FRC_MODE.description, PE_TX_FRC_MODE.decode
registry['decoders']['generic']['PE_TX_PHASE']          = PE_TX_PHASE.description, PE_TX_PHASE.decode
registry['decoders']['generic']['PE_TX_PHASE_MEAS']     = PE_TX_PHASE_MEAS.description, PE_TX_PHASE_MEAS.decode
registry['decoders']['generic']['PE_TX_SWP_LTCH_L']     = PE_TX_SWP_LTCH_L.description, PE_TX_SWP_LTCH_L.decode
registry['decoders']['generic']['PE_TX_SWP_LTCH_U']     = PE_TX_SWP_LTCH_U.description, PE_TX_SWP_LTCH_U.decode
registry['decoders']['generic']['PE_TX_SWP_VAL_L']      = PE_TX_SWP_VAL_L.description, PE_TX_SWP_VAL_L.decode
registry['decoders']['generic']['PE_TX_SWP_VAL_U']      = PE_TX_SWP_VAL_U.description, PE_TX_SWP_VAL_U.decode
registry['decoders']['generic']['PE_TX_TRAIN_CSR']      = PE_TX_TRAIN_CSR.description, PE_TX_TRAIN_CSR.decode
registry['decoders']['generic']['PFC_DEAD_DUT']         = PFC_DEAD_DUT.description, PFC_DEAD_DUT.decode
registry['decoders']['generic']['PFC_FAIL']             = PFC_FAIL.description, PFC_FAIL.decode
registry['decoders']['generic']['PFC_FAIL_CNTA']        = PFC_FAIL_CNTA.description, PFC_FAIL_CNTA.decode
registry['decoders']['generic']['PFC_FAIL_CNTB']        = PFC_FAIL_CNTB.description, PFC_FAIL_CNTB.decode
registry['decoders']['generic']['PMU_ADC']              = PMU_ADC.description, PMU_ADC.decode
registry['decoders']['generic']['PMU_ADC_CAL']          = PMU_ADC_CAL.description, PMU_ADC_CAL.decode
registry['decoders']['generic']['PMU_ADC_CAL_P']        = PMU_ADC_CAL_P.description, PMU_ADC_CAL_P.decode
registry['decoders']['generic']['PMU_ADC_CSR']          = PMU_ADC_CSR.description, PMU_ADC_CSR.decode
registry['decoders']['generic']['PMU_CAL']              = PMU_CAL.description, PMU_CAL.decode
registry['decoders']['generic']['PMU_CAL_P']            = PMU_CAL_P.description, PMU_CAL_P.decode
registry['decoders']['generic']['PMU_CFG']              = PMU_CFG.description, PMU_CFG.decode
registry['decoders']['generic']['PMU_CFGN']             = PMU_CFGN.description, PMU_CFGN.decode
registry['decoders']['generic']['PMU_FI_COR']           = PMU_FI_COR.description, PMU_FI_COR.decode
registry['decoders']['generic']['PMU_FI_REF']           = PMU_FI_REF.description, PMU_FI_REF.decode
registry['decoders']['generic']['PMU_FI_VCH']           = PMU_FI_VCH.description, PMU_FI_VCH.decode
registry['decoders']['generic']['PMU_FI_VCL']           = PMU_FI_VCL.description, PMU_FI_VCL.decode
registry['decoders']['generic']['PMU_FV_COR']           = PMU_FV_COR.description, PMU_FV_COR.decode
registry['decoders']['generic']['PMU_FV_ICLMP']         = PMU_FV_ICLMP.description, PMU_FV_ICLMP.decode
registry['decoders']['generic']['PMU_FV_REF']           = PMU_FV_REF.description, PMU_FV_REF.decode
registry['decoders']['generic']['PMU_IC_COR']           = PMU_IC_COR.description, PMU_IC_COR.decode
registry['decoders']['generic']['PMU_IRNG']             = PMU_IRNG.description, PMU_IRNG.decode
registry['decoders']['generic']['PMU_TERM']             = PMU_TERM.description, PMU_TERM.decode
registry['decoders']['generic']['PMU_VCH_COR']          = PMU_VCH_COR.description, PMU_VCH_COR.decode
registry['decoders']['generic']['PMU_VCH_REF']          = PMU_VCH_REF.description, PMU_VCH_REF.decode
registry['decoders']['generic']['PMU_VCL_COR']          = PMU_VCL_COR.description, PMU_VCL_COR.decode
registry['decoders']['generic']['PMU_VCL_REF']          = PMU_VCL_REF.description, PMU_VCL_REF.decode
registry['decoders']['generic']['PSR_MODE_STB']         = PSR_MODE_STB.description, PSR_MODE_STB.decode
registry['decoders']['generic']['PVPC_MEM']             = PVPC_MEM.description, PVPC_MEM.decode
registry['decoders']['generic']['PVPC_MEM_P']           = PVPC_MEM_P.description, PVPC_MEM_P.decode
registry['decoders']['generic']['PVP_IPTR']             = PVP_IPTR.description, PVP_IPTR.decode
registry['decoders']['generic']['PVP_ISEG']             = PVP_ISEG.description, PVP_ISEG.decode
registry['decoders']['generic']['PVSOT_LEN']            = PVSOT_LEN.description, PVSOT_LEN.decode
registry['decoders']['generic']['PVSOT_PTR']            = PVSOT_PTR.description, PVSOT_PTR.decode
registry['decoders']['generic']['PV_SOC']               = PV_SOC.description, PV_SOC.decode
registry['decoders']['generic']['PV_SOC_P']             = PV_SOC_P.description, PV_SOC_P.decode
registry['decoders']['generic']['PWRCTL']               = PWRCTL.description, PWRCTL.decode
registry['decoders']['generic']['RESUME_CSR']           = RESUME_CSR.description, RESUME_CSR.decode
registry['decoders']['generic']['RES_LATENCY_CNT']      = RES_LATENCY_CNT.description, RES_LATENCY_CNT.decode
registry['decoders']['generic']['RES_LATENCY_MEAS']     = RES_LATENCY_MEAS.description, RES_LATENCY_MEAS.decode
registry['decoders']['generic']['RLOAD_CAL']            = RLOAD_CAL.description, RLOAD_CAL.decode
registry['decoders']['generic']['RLOAD_CAL_P']          = RLOAD_CAL_P.description, RLOAD_CAL_P.decode
registry['decoders']['generic']['RLOAD_VAL']            = RLOAD_VAL.description, RLOAD_VAL.decode
registry['decoders']['generic']['RLYCTRL0']             = RLYCTRL0.description, RLYCTRL0.decode
registry['decoders']['generic']['RLYCTRL1']             = RLYCTRL1.description, RLYCTRL1.decode
registry['decoders']['generic']['RLYCTRL_RB']           = RLYCTRL_RB.description, RLYCTRL_RB.decode
registry['decoders']['generic']['ROUT_CAL']             = ROUT_CAL.description, ROUT_CAL.decode
registry['decoders']['generic']['ROUT_CAL_SS']          = ROUT_CAL_SS.description, ROUT_CAL_SS.decode
registry['decoders']['generic']['RPTI_MEM']             = RPTI_MEM.description, RPTI_MEM.decode
registry['decoders']['generic']['RPTI_MEM_P']           = RPTI_MEM_P.description, RPTI_MEM_P.decode
registry['decoders']['generic']['RSP_CEN_CFG']          = RSP_CEN_CFG.description, RSP_CEN_CFG.decode
registry['decoders']['generic']['RSP_CHN_CFG']          = RSP_CHN_CFG.description, RSP_CHN_CFG.decode
registry['decoders']['generic']['RSP_IPTR']             = RSP_IPTR.description, RSP_IPTR.decode
registry['decoders']['generic']['RSP_MEM']              = RSP_MEM.description, RSP_MEM.decode
registry['decoders']['generic']['RSP_MEM_P']            = RSP_MEM_P.description, RSP_MEM_P.decode
registry['decoders']['generic']['RSP_SOC']              = RSP_SOC.description, RSP_SOC.decode
registry['decoders']['generic']['RSP_STPC']             = RSP_STPC.description, RSP_STPC.decode
registry['decoders']['generic']['RSRC']                 = RSRC.description, RSRC.decode
registry['decoders']['generic']['RSRC_MSK']             = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']           = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['SBSLV_REV']            = SBSLV_REV.description, SBSLV_REV.decode
registry['decoders']['generic']['SBUS_CTL']             = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']            = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']           = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']            = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG_DIAG']             = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']             = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']            = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']            = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']            = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SEQ_GOTO_PTR']         = SEQ_GOTO_PTR.description, SEQ_GOTO_PTR.decode
registry['decoders']['generic']['SEQ_GOTO_PTR_P']       = SEQ_GOTO_PTR_P.description, SEQ_GOTO_PTR_P.decode
registry['decoders']['generic']['SEQ_JSRI']             = SEQ_JSRI.description, SEQ_JSRI.decode
registry['decoders']['generic']['SEQ_STAT_FLG']         = SEQ_STAT_FLG.description, SEQ_STAT_FLG.decode
registry['decoders']['generic']['SEQ_STAT_FLG_CLR']     = SEQ_STAT_FLG_CLR.description, SEQ_STAT_FLG_CLR.decode
registry['decoders']['generic']['SEQ_STAT_FLG_SET']     = SEQ_STAT_FLG_SET.description, SEQ_STAT_FLG_SET.decode
registry['decoders']['generic']['SIG_ID']               = SIG_ID.description, SIG_ID.decode
registry['decoders']['generic']['SPI_CSR']              = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']               = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']           = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']               = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['STATUS']               = STATUS.description, STATUS.decode
registry['decoders']['generic']['STB_TGMSK']            = STB_TGMSK.description, STB_TGMSK.decode
registry['decoders']['generic']['STP_CSR']              = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']            = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']          = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['TAGDELAY']             = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TESTMEM_D']            = TESTMEM_D.description, TESTMEM_D.decode
registry['decoders']['generic']['TESTMEM_I']            = TESTMEM_I.description, TESTMEM_I.decode
registry['decoders']['generic']['TESTMEM_P']            = TESTMEM_P.description, TESTMEM_P.decode
registry['decoders']['generic']['TESTMEM_S']            = TESTMEM_S.description, TESTMEM_S.decode
registry['decoders']['generic']['TEST_CFG']             = TEST_CFG.description, TEST_CFG.decode
registry['decoders']['generic']['TGCAL_DAT0']           = TGCAL_DAT0.description, TGCAL_DAT0.decode
registry['decoders']['generic']['TGCAL_DAT1']           = TGCAL_DAT1.description, TGCAL_DAT1.decode
registry['decoders']['generic']['TGCAL_IOD0']           = TGCAL_IOD0.description, TGCAL_IOD0.decode
registry['decoders']['generic']['TGCAL_IOD1']           = TGCAL_IOD1.description, TGCAL_IOD1.decode
registry['decoders']['generic']['TGCAL_IOE0']           = TGCAL_IOE0.description, TGCAL_IOE0.decode
registry['decoders']['generic']['TGCAL_IOE1']           = TGCAL_IOE1.description, TGCAL_IOE1.decode
registry['decoders']['generic']['TGCAL_STB0A']          = TGCAL_STB0A.description, TGCAL_STB0A.decode
registry['decoders']['generic']['TGCAL_STB0B']          = TGCAL_STB0B.description, TGCAL_STB0B.decode
registry['decoders']['generic']['TGCAL_STB1A']          = TGCAL_STB1A.description, TGCAL_STB1A.decode
registry['decoders']['generic']['TGCAL_STB1B']          = TGCAL_STB1B.description, TGCAL_STB1B.decode
registry['decoders']['generic']['TGDRV']                = TGDRV.description, TGDRV.decode
registry['decoders']['generic']['TGFMT']                = TGFMT.description, TGFMT.decode
registry['decoders']['generic']['TGIOE']                = TGIOE.description, TGIOE.decode
registry['decoders']['generic']['TGMODE_DRV']           = TGMODE_DRV.description, TGMODE_DRV.decode
registry['decoders']['generic']['TGMODE_STB']           = TGMODE_STB.description, TGMODE_STB.decode
registry['decoders']['generic']['TGMODE_TST']           = TGMODE_TST.description, TGMODE_TST.decode
registry['decoders']['generic']['TGMSK']                = TGMSK.description, TGMSK.decode
registry['decoders']['generic']['TGOVR_DAT']            = TGOVR_DAT.description, TGOVR_DAT.decode
registry['decoders']['generic']['TGOVR_IOE']            = TGOVR_IOE.description, TGOVR_IOE.decode
registry['decoders']['generic']['TGOVR_STB0']           = TGOVR_STB0.description, TGOVR_STB0.decode
registry['decoders']['generic']['TGOVR_STB1']           = TGOVR_STB1.description, TGOVR_STB1.decode
registry['decoders']['generic']['TGPERIOD']             = TGPERIOD.description, TGPERIOD.decode
registry['decoders']['generic']['TGPERIOD_P']           = TGPERIOD_P.description, TGPERIOD_P.decode
registry['decoders']['generic']['TGPTR']                = TGPTR.description, TGPTR.decode
registry['decoders']['generic']['TGSTB']                = TGSTB.description, TGSTB.decode
registry['decoders']['generic']['TG_COMP_TRIG']         = TG_COMP_TRIG.description, TG_COMP_TRIG.decode
registry['decoders']['generic']['TG_CSR']               = TG_CSR.description, TG_CSR.decode
registry['decoders']['generic']['TG_DAC_PWRCTL']        = TG_DAC_PWRCTL.description, TG_DAC_PWRCTL.decode
registry['decoders']['generic']['TG_DRV']               = TG_DRV.description, TG_DRV.decode
registry['decoders']['generic']['TG_DRVDAT_T0']         = TG_DRVDAT_T0.description, TG_DRVDAT_T0.decode
registry['decoders']['generic']['TG_FMT']               = TG_FMT.description, TG_FMT.decode
registry['decoders']['generic']['TG_FMT_P']             = TG_FMT_P.description, TG_FMT_P.decode
registry['decoders']['generic']['TG_IOCK_T0']           = TG_IOCK_T0.description, TG_IOCK_T0.decode
registry['decoders']['generic']['TG_IOE']               = TG_IOE.description, TG_IOE.decode
registry['decoders']['generic']['TG_IOEN_T0']           = TG_IOEN_T0.description, TG_IOEN_T0.decode
registry['decoders']['generic']['TG_LJC_DIV']           = TG_LJC_DIV.description, TG_LJC_DIV.decode
registry['decoders']['generic']['TG_LTSA']              = TG_LTSA.description, TG_LTSA.decode
registry['decoders']['generic']['TG_LTSA_P']            = TG_LTSA_P.description, TG_LTSA_P.decode
registry['decoders']['generic']['TG_MASK']              = TG_MASK.description, TG_MASK.decode
registry['decoders']['generic']['TG_MODE_DRV']          = TG_MODE_DRV.description, TG_MODE_DRV.decode
registry['decoders']['generic']['TG_MODE_STB']          = TG_MODE_STB.description, TG_MODE_STB.decode
registry['decoders']['generic']['TG_PEFMT']             = TG_PEFMT.description, TG_PEFMT.decode
registry['decoders']['generic']['TG_PERIOD']            = TG_PERIOD.description, TG_PERIOD.decode
registry['decoders']['generic']['TG_PERIOD_P']          = TG_PERIOD_P.description, TG_PERIOD_P.decode
registry['decoders']['generic']['TG_PMU_CFG']           = TG_PMU_CFG.description, TG_PMU_CFG.decode
registry['decoders']['generic']['TG_PMU_IRNG']          = TG_PMU_IRNG.description, TG_PMU_IRNG.decode
registry['decoders']['generic']['TG_RTDFF']             = TG_RTDFF.description, TG_RTDFF.decode
registry['decoders']['generic']['TG_STB']               = TG_STB.description, TG_STB.decode
registry['decoders']['generic']['TG_STROBE_T0']         = TG_STROBE_T0.description, TG_STROBE_T0.decode
registry['decoders']['generic']['TG_TIMESET_P']         = TG_TIMESET_P.description, TG_TIMESET_P.decode
registry['decoders']['generic']['TG_WFCAP']             = TG_WFCAP.description, TG_WFCAP.decode
registry['decoders']['generic']['TM_FREQ_CSR']          = TM_FREQ_CSR.description, TM_FREQ_CSR.decode
registry['decoders']['generic']['TM_FREQ_CTR']          = TM_FREQ_CTR.description, TM_FREQ_CTR.decode
registry['decoders']['generic']['TM_FREQ_GATE']         = TM_FREQ_GATE.description, TM_FREQ_GATE.decode
registry['decoders']['generic']['TM_GATE_DLY']          = TM_GATE_DLY.description, TM_GATE_DLY.decode
registry['decoders']['generic']['TM_SAMPL_CSR']         = TM_SAMPL_CSR.description, TM_SAMPL_CSR.decode
registry['decoders']['generic']['TM_TSU_CSR']           = TM_TSU_CSR.description, TM_TSU_CSR.decode
registry['decoders']['generic']['TM_TSU_MEM']           = TM_TSU_MEM.description, TM_TSU_MEM.decode
registry['decoders']['generic']['TM_TSU_MODE']          = TM_TSU_MODE.description, TM_TSU_MODE.decode
registry['decoders']['generic']['TM_TSU_STMP']          = TM_TSU_STMP.description, TM_TSU_STMP.decode
registry['decoders']['generic']['TRIG_FLG_EN']          = TRIG_FLG_EN.description, TRIG_FLG_EN.decode
registry['decoders']['generic']['TRIG_FLG_GEN']         = TRIG_FLG_GEN.description, TRIG_FLG_GEN.decode
registry['decoders']['generic']['TXRX_ALIGN']           = TXRX_ALIGN.description, TXRX_ALIGN.decode
registry['decoders']['generic']['VDAT']                 = VDAT.description, VDAT.decode
registry['decoders']['generic']['VDATPTR']              = VDATPTR.description, VDATPTR.decode
registry['decoders']['generic']['VERN_FIX_SPAN']        = VERN_FIX_SPAN.description, VERN_FIX_SPAN.decode
registry['decoders']['generic']['VERN_FIX_SPAN_P']      = VERN_FIX_SPAN_P.description, VERN_FIX_SPAN_P.decode
registry['decoders']['generic']['VERN_SPAN']            = VERN_SPAN.description, VERN_SPAN.decode
registry['decoders']['generic']['VERN_SPAN_P']          = VERN_SPAN_P.description, VERN_SPAN_P.decode
registry['decoders']['generic']['VGEN_CACHE_LOG']       = VGEN_CACHE_LOG.description, VGEN_CACHE_LOG.decode
registry['decoders']['generic']['VGEN_CACHE_LOG_P']     = VGEN_CACHE_LOG_P.description, VGEN_CACHE_LOG_P.decode
registry['decoders']['generic']['VGEN_CACHE_STAT']      = VGEN_CACHE_STAT.description, VGEN_CACHE_STAT.decode
registry['decoders']['generic']['VGEN_CACHE_STAT_P']    = VGEN_CACHE_STAT_P.description, VGEN_CACHE_STAT_P.decode
registry['decoders']['generic']['VGEN_CSR']             = VGEN_CSR.description, VGEN_CSR.decode
registry['decoders']['generic']['VGEN_FRAME']           = VGEN_FRAME.description, VGEN_FRAME.decode
registry['decoders']['generic']['VGEN_STAT']            = VGEN_STAT.description, VGEN_STAT.decode
registry['decoders']['generic']['VLC_CSR']              = VLC_CSR.description, VLC_CSR.decode
registry['decoders']['generic']['VLD_CNT_ACT']          = VLD_CNT_ACT.description, VLD_CNT_ACT.decode
registry['decoders']['generic']['VLD_CNT_EXP']          = VLD_CNT_EXP.description, VLD_CNT_EXP.decode
registry['decoders']['generic']['VLD_CSR']              = VLD_CSR.description, VLD_CSR.decode
registry['decoders']['generic']['VLD_DSP_BIT']          = VLD_DSP_BIT.description, VLD_DSP_BIT.decode
registry['decoders']['generic']['VLD_DSP_CSR']          = VLD_DSP_CSR.description, VLD_DSP_CSR.decode
registry['decoders']['generic']['VLD_FINAL_CRC32']      = VLD_FINAL_CRC32.description, VLD_FINAL_CRC32.decode
registry['decoders']['generic']['VLD_PTR']              = VLD_PTR.description, VLD_PTR.decode
registry['decoders']['generic']['VLD_SCAN_ID']          = VLD_SCAN_ID.description, VLD_SCAN_ID.decode
registry['decoders']['generic']['VLD_SCAP']             = VLD_SCAP.description, VLD_SCAP.decode
registry['decoders']['generic']['VLD_SCAP_P']           = VLD_SCAP_P.description, VLD_SCAP_P.decode
registry['decoders']['generic']['VLD_SIGNAL_ID']        = VLD_SIGNAL_ID.description, VLD_SIGNAL_ID.decode
registry['decoders']['generic']['VLD_STREAM']           = VLD_STREAM.description, VLD_STREAM.decode
registry['decoders']['generic']['VMC_BIST_CSR']         = VMC_BIST_CSR.description, VMC_BIST_CSR.decode
registry['decoders']['generic']['VMC_BIST_DPTH']        = VMC_BIST_DPTH.description, VMC_BIST_DPTH.decode
registry['decoders']['generic']['VMC_BIST_EADR']        = VMC_BIST_EADR.description, VMC_BIST_EADR.decode
registry['decoders']['generic']['VMC_BIST_EDAT']        = VMC_BIST_EDAT.description, VMC_BIST_EDAT.decode
registry['decoders']['generic']['VMC_BIST_EXP_DAT']     = VMC_BIST_EXP_DAT.description, VMC_BIST_EXP_DAT.decode
registry['decoders']['generic']['VMC_BIST_PAT_DAT']     = VMC_BIST_PAT_DAT.description, VMC_BIST_PAT_DAT.decode
registry['decoders']['generic']['VMC_BIST_RDMSK_H']     = VMC_BIST_RDMSK_H.description, VMC_BIST_RDMSK_H.decode
registry['decoders']['generic']['VMC_BIST_RDMSK_L']     = VMC_BIST_RDMSK_L.description, VMC_BIST_RDMSK_L.decode
registry['decoders']['generic']['VMC_BIST_WRMSK_H']     = VMC_BIST_WRMSK_H.description, VMC_BIST_WRMSK_H.decode
registry['decoders']['generic']['VMC_BIST_WRMSK_L']     = VMC_BIST_WRMSK_L.description, VMC_BIST_WRMSK_L.decode
registry['decoders']['generic']['VMC_DBG_IPTR_CRC']     = VMC_DBG_IPTR_CRC.description, VMC_DBG_IPTR_CRC.decode
registry['decoders']['generic']['VMC_DBG_PCHK_CSR']     = VMC_DBG_PCHK_CSR.description, VMC_DBG_PCHK_CSR.decode
registry['decoders']['generic']['VMC_DBG_PCHK_RSLT']    = VMC_DBG_PCHK_RSLT.description, VMC_DBG_PCHK_RSLT.decode
registry['decoders']['generic']['VMC_DBG_VD_CRC']       = VMC_DBG_VD_CRC.description, VMC_DBG_VD_CRC.decode
registry['decoders']['generic']['VMC_DBG_VD_CRC_P']     = VMC_DBG_VD_CRC_P.description, VMC_DBG_VD_CRC_P.decode
registry['decoders']['generic']['VMC_GSF_CSR']          = VMC_GSF_CSR.description, VMC_GSF_CSR.decode
registry['decoders']['generic']['VMC_PI_FRC']           = VMC_PI_FRC.description, VMC_PI_FRC.decode
registry['decoders']['generic']['VMC_PRIME_DBG']        = VMC_PRIME_DBG.description, VMC_PRIME_DBG.decode
registry['decoders']['generic']['VMC_REF_CSR']          = VMC_REF_CSR.description, VMC_REF_CSR.decode
registry['decoders']['generic']['VMEM_DAT']             = VMEM_DAT.description, VMEM_DAT.decode
registry['decoders']['generic']['VMEM_DAT_P']           = VMEM_DAT_P.description, VMEM_DAT_P.decode
registry['decoders']['generic']['VMEM_PAGE']            = VMEM_PAGE.description, VMEM_PAGE.decode
registry['decoders']['generic']['VTERM']                = VTERM.description, VTERM.decode
registry['decoders']['generic']['VTERM_COR']            = VTERM_COR.description, VTERM_COR.decode
registry['decoders']['generic']['VTERM_REF']            = VTERM_REF.description, VTERM_REF.decode
