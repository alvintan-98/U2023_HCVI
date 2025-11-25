#!/usr/bin/python3
# Wed Jan 23 17:56:15 2019
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class ADC_ACCUM:

    @staticmethod
    def description():
        return ['%8s%10s%9s' % ('UNF_OVF', 'TRIGGERED', 'ADC_READ'),'%8s%10s%9s' % ('-------', '---------', '--------')]

    @staticmethod
    def decode(ADC_ACCUM):

        FIELD_UNF_OVF = (ADC_ACCUM & HSI2x.ADC_ACCUM_UNF_OVF) >> HSI2x.ADC_ACCUM_UNF_OVF_OFFSET
        FIELD_TRIGGERED = (ADC_ACCUM & HSI2x.ADC_ACCUM_TRIGGERED) >> HSI2x.ADC_ACCUM_TRIGGERED_OFFSET
        FIELD_ADC_READ = (ADC_ACCUM & HSI2x.ADC_ACCUM_ADC_READ) >> HSI2x.ADC_ACCUM_ADC_READ_OFFSET

        return ['%8s%10s%9s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_TRIGGERED)[-1:],ltoa(FIELD_ADC_READ)[-8:])]

################################################################################
#
class ADC_CAL:

    @staticmethod
    def description():
        return ['%7s' % ('CALDAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(ADC_CAL):

        FIELD_CALDAT = (ADC_CAL & HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET

        return ['%7s' % (ltoa(FIELD_CALDAT)[-5:])]

################################################################################
#
class ADC_CAL_MODE:

    @staticmethod
    def description():
        return ['%12s%15s' % ('ADC_CAL_INH', 'ADC_CAL_CM_INH'),'%12s%15s' % ('-----------', '--------------')]

    @staticmethod
    def decode(ADC_CAL_MODE):

        FIELD_ADC_CAL_INH = (ADC_CAL_MODE & HSI2x.ADC_CAL_MODE_ADC_CAL_INH) >> HSI2x.ADC_CAL_MODE_ADC_CAL_INH_OFFSET
        FIELD_ADC_CAL_CM_INH = (ADC_CAL_MODE & HSI2x.ADC_CAL_MODE_ADC_CAL_CM_INH) >> HSI2x.ADC_CAL_MODE_ADC_CAL_CM_INH_OFFSET

        return ['%12s%15s' % (ltoa(FIELD_ADC_CAL_INH)[-1:],ltoa(FIELD_ADC_CAL_CM_INH)[-1:])]

################################################################################
#
class ADC_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(ADC_CAL_P):

        FIELD_ADR = (ADC_CAL_P & HSI2x.ADC_CAL_P_ADR) >> HSI2x.ADC_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class ADC_CSR:

    @staticmethod
    def description():
        return ['%10s%7s%6s%4s%5s' % ('DBG_RANGE', 'DBG_OS', 'ABORT', 'GO', 'SMPL'),'%10s%7s%6s%4s%5s' % ('---------', '------', '-----', '---', '----')]

    @staticmethod
    def decode(ADC_CSR):

        FIELD_DBG_RANGE = (ADC_CSR & HSI2x.ADC_CSR_DBG_RANGE) >> HSI2x.ADC_CSR_DBG_RANGE_OFFSET
        FIELD_DBG_OS = (ADC_CSR & HSI2x.ADC_CSR_DBG_OS) >> HSI2x.ADC_CSR_DBG_OS_OFFSET
        FIELD_ABORT = (ADC_CSR & HSI2x.ADC_CSR_ABORT) >> HSI2x.ADC_CSR_ABORT_OFFSET
        FIELD_GO = (ADC_CSR & HSI2x.ADC_CSR_GO) >> HSI2x.ADC_CSR_GO_OFFSET
        FIELD_SMPL = (ADC_CSR & HSI2x.ADC_CSR_SMPL) >> HSI2x.ADC_CSR_SMPL_OFFSET

        return ['%10s%7s%6s%4s%5s' % (ltoa(FIELD_DBG_RANGE)[-1:],ltoa(FIELD_DBG_OS)[-1:],ltoa(FIELD_ABORT)[-1:],ltoa(FIELD_GO)[-1:],ltoa(FIELD_SMPL)[-3:])]

################################################################################
#
class ADC_MEAS:

    @staticmethod
    def description():
        return ['%6s' % ('DAT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(ADC_MEAS):

        FIELD_DAT = (ADC_MEAS & HSI2x.ADC_MEAS_DAT) >> HSI2x.ADC_MEAS_DAT_OFFSET

        return ['%6s' % (ltoa(FIELD_DAT)[-5:])]

################################################################################
#
class ADC_MEAS_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(ADC_MEAS_P):

        FIELD_ADR = (ADC_MEAS_P & HSI2x.ADC_MEAS_P_ADR) >> HSI2x.ADC_MEAS_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class ADC_MEAS_STIME:

    @staticmethod
    def description():
        return ['%7s' % ('DLY',),'%7s' % ('------',)]

    @staticmethod
    def decode(ADC_MEAS_STIME):

        FIELD_DLY = (ADC_MEAS_STIME & HSI2x.ADC_MEAS_STIME_DLY) >> HSI2x.ADC_MEAS_STIME_DLY_OFFSET

        return ['%7s' % (ltoa(FIELD_DLY)[-6:])]

################################################################################
#
class CAL_RLY_0_STIME:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(CAL_RLY_0_STIME):

        FIELD_VAL = (CAL_RLY_0_STIME & HSI2x.CAL_RLY_0_STIME_VAL) >> HSI2x.CAL_RLY_0_STIME_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class CAL_RLY_1_STIME:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(CAL_RLY_1_STIME):

        FIELD_VAL = (CAL_RLY_1_STIME & HSI2x.CAL_RLY_1_STIME_VAL) >> HSI2x.CAL_RLY_1_STIME_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class CAL_RLY_CAL_0:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%7s%7s%8s%7s%7s%8s' % ('EF1_F', 'EF2_F', 'EF3_F', 'EF4_F', 'EF5_F', 'EF6_F', 'EF7_F', 'EF8_F', 'EF9_F', 'EF10_F', 'SPARE1', 'SPARE2', 'R24P9_F', 'R100_F', 'R499_F', 'R2K37_F'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%7s%7s%8s%7s%7s%8s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '------', '------', '------', '-------', '------', '------', '-------')]

    @staticmethod
    def decode(CAL_RLY_CAL_0):

        FIELD_EF1_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF1_F) >> HSI2x.CAL_RLY_CAL_0_EF1_F_OFFSET
        FIELD_EF2_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF2_F) >> HSI2x.CAL_RLY_CAL_0_EF2_F_OFFSET
        FIELD_EF3_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF3_F) >> HSI2x.CAL_RLY_CAL_0_EF3_F_OFFSET
        FIELD_EF4_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF4_F) >> HSI2x.CAL_RLY_CAL_0_EF4_F_OFFSET
        FIELD_EF5_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF5_F) >> HSI2x.CAL_RLY_CAL_0_EF5_F_OFFSET
        FIELD_EF6_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF6_F) >> HSI2x.CAL_RLY_CAL_0_EF6_F_OFFSET
        FIELD_EF7_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF7_F) >> HSI2x.CAL_RLY_CAL_0_EF7_F_OFFSET
        FIELD_EF8_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF8_F) >> HSI2x.CAL_RLY_CAL_0_EF8_F_OFFSET
        FIELD_EF9_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF9_F) >> HSI2x.CAL_RLY_CAL_0_EF9_F_OFFSET
        FIELD_EF10_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_EF10_F) >> HSI2x.CAL_RLY_CAL_0_EF10_F_OFFSET
        FIELD_SPARE1 = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_SPARE1) >> HSI2x.CAL_RLY_CAL_0_SPARE1_OFFSET
        FIELD_SPARE2 = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_SPARE2) >> HSI2x.CAL_RLY_CAL_0_SPARE2_OFFSET
        FIELD_R24P9_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_R24P9_F) >> HSI2x.CAL_RLY_CAL_0_R24P9_F_OFFSET
        FIELD_R100_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_R100_F) >> HSI2x.CAL_RLY_CAL_0_R100_F_OFFSET
        FIELD_R499_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_R499_F) >> HSI2x.CAL_RLY_CAL_0_R499_F_OFFSET
        FIELD_R2K37_F = (CAL_RLY_CAL_0 & HSI2x.CAL_RLY_CAL_0_R2K37_F) >> HSI2x.CAL_RLY_CAL_0_R2K37_F_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%7s%7s%8s%7s%7s%8s' % (ltoa(FIELD_EF1_F)[-1:],ltoa(FIELD_EF2_F)[-1:],ltoa(FIELD_EF3_F)[-1:],ltoa(FIELD_EF4_F)[-1:],ltoa(FIELD_EF5_F)[-1:],ltoa(FIELD_EF6_F)[-1:],ltoa(FIELD_EF7_F)[-1:],ltoa(FIELD_EF8_F)[-1:],ltoa(FIELD_EF9_F)[-1:],ltoa(FIELD_EF10_F)[-1:],ltoa(FIELD_SPARE1)[-1:],ltoa(FIELD_SPARE2)[-1:],ltoa(FIELD_R24P9_F)[-1:],ltoa(FIELD_R100_F)[-1:],ltoa(FIELD_R499_F)[-1:],ltoa(FIELD_R2K37_F)[-1:])]

################################################################################
#
class CAL_RLY_CAL_0_PREV:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%7s%7s%8s%7s%7s%8s' % ('EF1_F', 'EF2_F', 'EF3_F', 'EF4_F', 'EF5_F', 'EF6_F', 'EF7_F', 'EF8_F', 'EF9_F', 'EF10_F', 'SPARE1', 'SPARE2', 'R24P9_F', 'R100_F', 'R499_F', 'R2K37_F'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%7s%7s%8s%7s%7s%8s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '------', '------', '------', '-------', '------', '------', '-------')]

    @staticmethod
    def decode(CAL_RLY_CAL_0_PREV):

        FIELD_EF1_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF1_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF1_F_OFFSET
        FIELD_EF2_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF2_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF2_F_OFFSET
        FIELD_EF3_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF3_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF3_F_OFFSET
        FIELD_EF4_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF4_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF4_F_OFFSET
        FIELD_EF5_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF5_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF5_F_OFFSET
        FIELD_EF6_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF6_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF6_F_OFFSET
        FIELD_EF7_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF7_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF7_F_OFFSET
        FIELD_EF8_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF8_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF8_F_OFFSET
        FIELD_EF9_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF9_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF9_F_OFFSET
        FIELD_EF10_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_EF10_F) >> HSI2x.CAL_RLY_CAL_0_PREV_EF10_F_OFFSET
        FIELD_SPARE1 = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_SPARE1) >> HSI2x.CAL_RLY_CAL_0_PREV_SPARE1_OFFSET
        FIELD_SPARE2 = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_SPARE2) >> HSI2x.CAL_RLY_CAL_0_PREV_SPARE2_OFFSET
        FIELD_R24P9_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_R24P9_F) >> HSI2x.CAL_RLY_CAL_0_PREV_R24P9_F_OFFSET
        FIELD_R100_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_R100_F) >> HSI2x.CAL_RLY_CAL_0_PREV_R100_F_OFFSET
        FIELD_R499_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_R499_F) >> HSI2x.CAL_RLY_CAL_0_PREV_R499_F_OFFSET
        FIELD_R2K37_F = (CAL_RLY_CAL_0_PREV & HSI2x.CAL_RLY_CAL_0_PREV_R2K37_F) >> HSI2x.CAL_RLY_CAL_0_PREV_R2K37_F_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%7s%7s%8s%7s%7s%8s' % (ltoa(FIELD_EF1_F)[-1:],ltoa(FIELD_EF2_F)[-1:],ltoa(FIELD_EF3_F)[-1:],ltoa(FIELD_EF4_F)[-1:],ltoa(FIELD_EF5_F)[-1:],ltoa(FIELD_EF6_F)[-1:],ltoa(FIELD_EF7_F)[-1:],ltoa(FIELD_EF8_F)[-1:],ltoa(FIELD_EF9_F)[-1:],ltoa(FIELD_EF10_F)[-1:],ltoa(FIELD_SPARE1)[-1:],ltoa(FIELD_SPARE2)[-1:],ltoa(FIELD_R24P9_F)[-1:],ltoa(FIELD_R100_F)[-1:],ltoa(FIELD_R499_F)[-1:],ltoa(FIELD_R2K37_F)[-1:])]

################################################################################
#
class CAL_RLY_CAL_1A:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%10s%5s%12s%11s%13s%14s' % ('EF1_S', 'EF2_S', 'EF3_S', 'EF4_S', 'EF5_S', 'EF6_S', 'EF7_S', 'EF8_S', 'EF9_S', 'EF10_S', 'N2V25_RAW', 'BDGS', 'CAL_DAC_MUX', 'V4V75_TEMP', 'NEG2V25_TEMP', 'MONITOR_TO_HF'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%10s%5s%12s%11s%13s%14s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '------', '---------', '----', '-----------', '----------', '------------', '-------------')]

    @staticmethod
    def decode(CAL_RLY_CAL_1A):

        FIELD_EF1_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF1_S) >> HSI2x.CAL_RLY_CAL_1A_EF1_S_OFFSET
        FIELD_EF2_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF2_S) >> HSI2x.CAL_RLY_CAL_1A_EF2_S_OFFSET
        FIELD_EF3_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF3_S) >> HSI2x.CAL_RLY_CAL_1A_EF3_S_OFFSET
        FIELD_EF4_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF4_S) >> HSI2x.CAL_RLY_CAL_1A_EF4_S_OFFSET
        FIELD_EF5_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF5_S) >> HSI2x.CAL_RLY_CAL_1A_EF5_S_OFFSET
        FIELD_EF6_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF6_S) >> HSI2x.CAL_RLY_CAL_1A_EF6_S_OFFSET
        FIELD_EF7_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF7_S) >> HSI2x.CAL_RLY_CAL_1A_EF7_S_OFFSET
        FIELD_EF8_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF8_S) >> HSI2x.CAL_RLY_CAL_1A_EF8_S_OFFSET
        FIELD_EF9_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF9_S) >> HSI2x.CAL_RLY_CAL_1A_EF9_S_OFFSET
        FIELD_EF10_S = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_EF10_S) >> HSI2x.CAL_RLY_CAL_1A_EF10_S_OFFSET
        FIELD_N2V25_RAW = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_N2V25_RAW) >> HSI2x.CAL_RLY_CAL_1A_N2V25_RAW_OFFSET
        FIELD_BDGS = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_BDGS) >> HSI2x.CAL_RLY_CAL_1A_BDGS_OFFSET
        FIELD_CAL_DAC_MUX = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_CAL_DAC_MUX) >> HSI2x.CAL_RLY_CAL_1A_CAL_DAC_MUX_OFFSET
        FIELD_V4V75_TEMP = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_V4V75_TEMP) >> HSI2x.CAL_RLY_CAL_1A_V4V75_TEMP_OFFSET
        FIELD_NEG2V25_TEMP = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_NEG2V25_TEMP) >> HSI2x.CAL_RLY_CAL_1A_NEG2V25_TEMP_OFFSET
        FIELD_MONITOR_TO_HF = (CAL_RLY_CAL_1A & HSI2x.CAL_RLY_CAL_1A_MONITOR_TO_HF) >> HSI2x.CAL_RLY_CAL_1A_MONITOR_TO_HF_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%10s%5s%12s%11s%13s%14s' % (ltoa(FIELD_EF1_S)[-1:],ltoa(FIELD_EF2_S)[-1:],ltoa(FIELD_EF3_S)[-1:],ltoa(FIELD_EF4_S)[-1:],ltoa(FIELD_EF5_S)[-1:],ltoa(FIELD_EF6_S)[-1:],ltoa(FIELD_EF7_S)[-1:],ltoa(FIELD_EF8_S)[-1:],ltoa(FIELD_EF9_S)[-1:],ltoa(FIELD_EF10_S)[-1:],ltoa(FIELD_N2V25_RAW)[-1:],ltoa(FIELD_BDGS)[-1:],ltoa(FIELD_CAL_DAC_MUX)[-1:],ltoa(FIELD_V4V75_TEMP)[-1:],ltoa(FIELD_NEG2V25_TEMP)[-1:],ltoa(FIELD_MONITOR_TO_HF)[-1:])]

################################################################################
#
class CAL_RLY_CAL_1B:

    @staticmethod
    def description():
        return ['%11s%9s%14s%9s%8s%8s%8s%8s%8s%7s%7s%8s%8s%8s%8s%8s' % ('VLOW_2V375', 'VLOW_GND', 'VLOW_NEG1V125', 'GSEN_0V1', 'R10K2_F', 'R47K5_F', 'R200K_F', 'R953K_F', 'R24P9_S', 'R100_S', 'R499_S', 'R2K37_S', 'R10K2_S', 'R47K5_S', 'R200K_S', 'R953K_S'),'%11s%9s%14s%9s%8s%8s%8s%8s%8s%7s%7s%8s%8s%8s%8s%8s' % ('----------', '--------', '-------------', '--------', '-------', '-------', '-------', '-------', '-------', '------', '------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(CAL_RLY_CAL_1B):

        FIELD_VLOW_2V375 = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_VLOW_2V375) >> HSI2x.CAL_RLY_CAL_1B_VLOW_2V375_OFFSET
        FIELD_VLOW_GND = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_VLOW_GND) >> HSI2x.CAL_RLY_CAL_1B_VLOW_GND_OFFSET
        FIELD_VLOW_NEG1V125 = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_VLOW_NEG1V125) >> HSI2x.CAL_RLY_CAL_1B_VLOW_NEG1V125_OFFSET
        FIELD_GSEN_0V1 = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_GSEN_0V1) >> HSI2x.CAL_RLY_CAL_1B_GSEN_0V1_OFFSET
        FIELD_R10K2_F = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R10K2_F) >> HSI2x.CAL_RLY_CAL_1B_R10K2_F_OFFSET
        FIELD_R47K5_F = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R47K5_F) >> HSI2x.CAL_RLY_CAL_1B_R47K5_F_OFFSET
        FIELD_R200K_F = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R200K_F) >> HSI2x.CAL_RLY_CAL_1B_R200K_F_OFFSET
        FIELD_R953K_F = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R953K_F) >> HSI2x.CAL_RLY_CAL_1B_R953K_F_OFFSET
        FIELD_R24P9_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R24P9_S) >> HSI2x.CAL_RLY_CAL_1B_R24P9_S_OFFSET
        FIELD_R100_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R100_S) >> HSI2x.CAL_RLY_CAL_1B_R100_S_OFFSET
        FIELD_R499_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R499_S) >> HSI2x.CAL_RLY_CAL_1B_R499_S_OFFSET
        FIELD_R2K37_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R2K37_S) >> HSI2x.CAL_RLY_CAL_1B_R2K37_S_OFFSET
        FIELD_R10K2_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R10K2_S) >> HSI2x.CAL_RLY_CAL_1B_R10K2_S_OFFSET
        FIELD_R47K5_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R47K5_S) >> HSI2x.CAL_RLY_CAL_1B_R47K5_S_OFFSET
        FIELD_R200K_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R200K_S) >> HSI2x.CAL_RLY_CAL_1B_R200K_S_OFFSET
        FIELD_R953K_S = (CAL_RLY_CAL_1B & HSI2x.CAL_RLY_CAL_1B_R953K_S) >> HSI2x.CAL_RLY_CAL_1B_R953K_S_OFFSET

        return ['%11s%9s%14s%9s%8s%8s%8s%8s%8s%7s%7s%8s%8s%8s%8s%8s' % (ltoa(FIELD_VLOW_2V375)[-1:],ltoa(FIELD_VLOW_GND)[-1:],ltoa(FIELD_VLOW_NEG1V125)[-1:],ltoa(FIELD_GSEN_0V1)[-1:],ltoa(FIELD_R10K2_F)[-1:],ltoa(FIELD_R47K5_F)[-1:],ltoa(FIELD_R200K_F)[-1:],ltoa(FIELD_R953K_F)[-1:],ltoa(FIELD_R24P9_S)[-1:],ltoa(FIELD_R100_S)[-1:],ltoa(FIELD_R499_S)[-1:],ltoa(FIELD_R2K37_S)[-1:],ltoa(FIELD_R10K2_S)[-1:],ltoa(FIELD_R47K5_S)[-1:],ltoa(FIELD_R200K_S)[-1:],ltoa(FIELD_R953K_S)[-1:])]

################################################################################
#
class CAL_RLY_CAL_1_PREV:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%10s%5s%12s%11s%13s%14s%11s%9s%14s%9s%8s%8s%8s%8s%8s%7s%7s%8s%8s%8s%8s%8s' % ('EF1_S', 'EF2_S', 'EF3_S', 'EF4_S', 'EF5_S', 'EF6_S', 'EF7_S', 'EF8_S', 'EF9_S', 'EF10_S', 'N2V25_RAW', 'BDGS', 'CAL_DAC_MUX', 'V4V75_TEMP', 'NEG2V25_TEMP', 'MONITOR_TO_HF', 'VLOW_2V375', 'VLOW_GND', 'VLOW_NEG1V125', 'GSEN_0V1', 'R10K2_F', 'R47K5_F', 'R200K_F', 'R953K_F', 'R24P9_S', 'R100_S', 'R499_S', 'R2K37_S', 'R10K2_S', 'R47K5_S', 'R200K_S', 'R953K_S'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%10s%5s%12s%11s%13s%14s%11s%9s%14s%9s%8s%8s%8s%8s%8s%7s%7s%8s%8s%8s%8s%8s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '------', '---------', '----', '-----------', '----------', '------------', '-------------', '----------', '--------', '-------------', '--------', '-------', '-------', '-------', '-------', '-------', '------', '------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(CAL_RLY_CAL_1_PREV):

        FIELD_EF1_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF1_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF1_S_OFFSET
        FIELD_EF2_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF2_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF2_S_OFFSET
        FIELD_EF3_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF3_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF3_S_OFFSET
        FIELD_EF4_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF4_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF4_S_OFFSET
        FIELD_EF5_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF5_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF5_S_OFFSET
        FIELD_EF6_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF6_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF6_S_OFFSET
        FIELD_EF7_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF7_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF7_S_OFFSET
        FIELD_EF8_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF8_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF8_S_OFFSET
        FIELD_EF9_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF9_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF9_S_OFFSET
        FIELD_EF10_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_EF10_S) >> HSI2x.CAL_RLY_CAL_1_PREV_EF10_S_OFFSET
        FIELD_N2V25_RAW = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_N2V25_RAW) >> HSI2x.CAL_RLY_CAL_1_PREV_N2V25_RAW_OFFSET
        FIELD_BDGS = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_BDGS) >> HSI2x.CAL_RLY_CAL_1_PREV_BDGS_OFFSET
        FIELD_CAL_DAC_MUX = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_CAL_DAC_MUX) >> HSI2x.CAL_RLY_CAL_1_PREV_CAL_DAC_MUX_OFFSET
        FIELD_V4V75_TEMP = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_V4V75_TEMP) >> HSI2x.CAL_RLY_CAL_1_PREV_V4V75_TEMP_OFFSET
        FIELD_NEG2V25_TEMP = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_NEG2V25_TEMP) >> HSI2x.CAL_RLY_CAL_1_PREV_NEG2V25_TEMP_OFFSET
        FIELD_MONITOR_TO_HF = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_MONITOR_TO_HF) >> HSI2x.CAL_RLY_CAL_1_PREV_MONITOR_TO_HF_OFFSET
        FIELD_VLOW_2V375 = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_VLOW_2V375) >> HSI2x.CAL_RLY_CAL_1_PREV_VLOW_2V375_OFFSET
        FIELD_VLOW_GND = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_VLOW_GND) >> HSI2x.CAL_RLY_CAL_1_PREV_VLOW_GND_OFFSET
        FIELD_VLOW_NEG1V125 = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_VLOW_NEG1V125) >> HSI2x.CAL_RLY_CAL_1_PREV_VLOW_NEG1V125_OFFSET
        FIELD_GSEN_0V1 = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_GSEN_0V1) >> HSI2x.CAL_RLY_CAL_1_PREV_GSEN_0V1_OFFSET
        FIELD_R10K2_F = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R10K2_F) >> HSI2x.CAL_RLY_CAL_1_PREV_R10K2_F_OFFSET
        FIELD_R47K5_F = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R47K5_F) >> HSI2x.CAL_RLY_CAL_1_PREV_R47K5_F_OFFSET
        FIELD_R200K_F = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R200K_F) >> HSI2x.CAL_RLY_CAL_1_PREV_R200K_F_OFFSET
        FIELD_R953K_F = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R953K_F) >> HSI2x.CAL_RLY_CAL_1_PREV_R953K_F_OFFSET
        FIELD_R24P9_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R24P9_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R24P9_S_OFFSET
        FIELD_R100_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R100_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R100_S_OFFSET
        FIELD_R499_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R499_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R499_S_OFFSET
        FIELD_R2K37_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R2K37_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R2K37_S_OFFSET
        FIELD_R10K2_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R10K2_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R10K2_S_OFFSET
        FIELD_R47K5_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R47K5_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R47K5_S_OFFSET
        FIELD_R200K_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R200K_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R200K_S_OFFSET
        FIELD_R953K_S = (CAL_RLY_CAL_1_PREV & HSI2x.CAL_RLY_CAL_1_PREV_R953K_S) >> HSI2x.CAL_RLY_CAL_1_PREV_R953K_S_OFFSET

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%7s%10s%5s%12s%11s%13s%14s%11s%9s%14s%9s%8s%8s%8s%8s%8s%7s%7s%8s%8s%8s%8s%8s' % (ltoa(FIELD_EF1_S)[-1:],ltoa(FIELD_EF2_S)[-1:],ltoa(FIELD_EF3_S)[-1:],ltoa(FIELD_EF4_S)[-1:],ltoa(FIELD_EF5_S)[-1:],ltoa(FIELD_EF6_S)[-1:],ltoa(FIELD_EF7_S)[-1:],ltoa(FIELD_EF8_S)[-1:],ltoa(FIELD_EF9_S)[-1:],ltoa(FIELD_EF10_S)[-1:],ltoa(FIELD_N2V25_RAW)[-1:],ltoa(FIELD_BDGS)[-1:],ltoa(FIELD_CAL_DAC_MUX)[-1:],ltoa(FIELD_V4V75_TEMP)[-1:],ltoa(FIELD_NEG2V25_TEMP)[-1:],ltoa(FIELD_MONITOR_TO_HF)[-1:],ltoa(FIELD_VLOW_2V375)[-1:],ltoa(FIELD_VLOW_GND)[-1:],ltoa(FIELD_VLOW_NEG1V125)[-1:],ltoa(FIELD_GSEN_0V1)[-1:],ltoa(FIELD_R10K2_F)[-1:],ltoa(FIELD_R47K5_F)[-1:],ltoa(FIELD_R200K_F)[-1:],ltoa(FIELD_R953K_F)[-1:],ltoa(FIELD_R24P9_S)[-1:],ltoa(FIELD_R100_S)[-1:],ltoa(FIELD_R499_S)[-1:],ltoa(FIELD_R2K37_S)[-1:],ltoa(FIELD_R10K2_S)[-1:],ltoa(FIELD_R47K5_S)[-1:],ltoa(FIELD_R200K_S)[-1:],ltoa(FIELD_R953K_S)[-1:])]

################################################################################
#
class CAL_RLY_CTL:

    @staticmethod
    def description():
        return ['%11s%14s%11s%14s' % ('CAL_0_BUSY', 'CAL_0_UPD_INV', 'CAL_1_BUSY', 'CAL_1_UPD_INV'),'%11s%14s%11s%14s' % ('----------', '-------------', '----------', '-------------')]

    @staticmethod
    def decode(CAL_RLY_CTL):

        FIELD_CAL_0_BUSY = (CAL_RLY_CTL & HSI2x.CAL_RLY_CTL_CAL_0_BUSY) >> HSI2x.CAL_RLY_CTL_CAL_0_BUSY_OFFSET
        FIELD_CAL_0_UPD_INV = (CAL_RLY_CTL & HSI2x.CAL_RLY_CTL_CAL_0_UPD_INV) >> HSI2x.CAL_RLY_CTL_CAL_0_UPD_INV_OFFSET
        FIELD_CAL_1_BUSY = (CAL_RLY_CTL & HSI2x.CAL_RLY_CTL_CAL_1_BUSY) >> HSI2x.CAL_RLY_CTL_CAL_1_BUSY_OFFSET
        FIELD_CAL_1_UPD_INV = (CAL_RLY_CTL & HSI2x.CAL_RLY_CTL_CAL_1_UPD_INV) >> HSI2x.CAL_RLY_CTL_CAL_1_UPD_INV_OFFSET

        return ['%11s%14s%11s%14s' % (ltoa(FIELD_CAL_0_BUSY)[-1:],ltoa(FIELD_CAL_0_UPD_INV)[-1:],ltoa(FIELD_CAL_1_BUSY)[-1:],ltoa(FIELD_CAL_1_UPD_INV)[-1:])]

################################################################################
#
class CM_DAC_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(CM_DAC_COR):

        FIELD_UNF_OVF = (CM_DAC_COR & HSI2x.CM_DAC_COR_UNF_OVF) >> HSI2x.CM_DAC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (CM_DAC_COR & HSI2x.CM_DAC_COR_VAL) >> HSI2x.CM_DAC_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CM_DAC_CSR:

    @staticmethod
    def description():
        return ['%15s%6s' % ('CM_DAC_CAL_INH', 'DBUSY'),'%15s%6s' % ('--------------', '-----')]

    @staticmethod
    def decode(CM_DAC_CSR):

        FIELD_CM_DAC_CAL_INH = (CM_DAC_CSR & HSI2x.CM_DAC_CSR_CM_DAC_CAL_INH) >> HSI2x.CM_DAC_CSR_CM_DAC_CAL_INH_OFFSET
        FIELD_DBUSY = (CM_DAC_CSR & HSI2x.CM_DAC_CSR_DBUSY) >> HSI2x.CM_DAC_CSR_DBUSY_OFFSET

        return ['%15s%6s' % (ltoa(FIELD_CM_DAC_CAL_INH)[-1:],ltoa(FIELD_DBUSY)[-1:])]

################################################################################
#
class CM_DAC_NOM:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CM_DAC_NOM):

        FIELD_VAL = (CM_DAC_NOM & HSI2x.CM_DAC_NOM_VAL) >> HSI2x.CM_DAC_NOM_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CM_DAC_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CM_DAC_REF):

        FIELD_VAL = (CM_DAC_REF & HSI2x.CM_DAC_REF_VAL) >> HSI2x.CM_DAC_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CM_DAC_STIME:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(CM_DAC_STIME):

        FIELD_VAL = (CM_DAC_STIME & HSI2x.CM_DAC_STIME_VAL) >> HSI2x.CM_DAC_STIME_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class CM_VCAL_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CM_VCAL_GAIN):

        FIELD_VAL = (CM_VCAL_GAIN & HSI2x.CM_VCAL_GAIN_VAL) >> HSI2x.CM_VCAL_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class CM_VCAL_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(CM_VCAL_OFFSET):

        FIELD_VAL = (CM_VCAL_OFFSET & HSI2x.CM_VCAL_OFFSET_VAL) >> HSI2x.CM_VCAL_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DAC_F0_OVERLAP:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(DAC_F0_OVERLAP):

        FIELD_VAL = (DAC_F0_OVERLAP & HSI2x.DAC_F0_OVERLAP_VAL) >> HSI2x.DAC_F0_OVERLAP_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class DAC_F1_OVERLAP:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(DAC_F1_OVERLAP):

        FIELD_VAL = (DAC_F1_OVERLAP & HSI2x.DAC_F1_OVERLAP_VAL) >> HSI2x.DAC_F1_OVERLAP_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class DAC_F2_OVERLAP:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(DAC_F2_OVERLAP):

        FIELD_VAL = (DAC_F2_OVERLAP & HSI2x.DAC_F2_OVERLAP_VAL) >> HSI2x.DAC_F2_OVERLAP_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class DBG_CM_DAC_RD:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_CM_DAC_RD):

        FIELD_VAL = (DBG_CM_DAC_RD & HSI2x.DBG_CM_DAC_RD_VAL) >> HSI2x.DBG_CM_DAC_RD_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_CM_DAC_WR:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_CM_DAC_WR):

        FIELD_VAL = (DBG_CM_DAC_WR & HSI2x.DBG_CM_DAC_WR_VAL) >> HSI2x.DBG_CM_DAC_WR_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DBG_DUT_CONNECT:

    @staticmethod
    def description():
        return ['%14s%8s%9s%16s%9s%12s%12s%8s%8s' % ('DUT_SAFE_BUSY', 'SE_BUSY', 'DUT_SAFE', 'SP_DRV_RCV_CTRL', 'PMU_CTRL', 'CM_DUT_CTRL', 'CM_DRV_CTRL', 'DC_CTRL', 'AC_CTRL'),'%14s%8s%9s%16s%9s%12s%12s%8s%8s' % ('-------------', '-------', '--------', '---------------', '--------', '-----------', '-----------', '-------', '-------')]

    @staticmethod
    def decode(DBG_DUT_CONNECT):

        FIELD_DUT_SAFE_BUSY = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_DUT_SAFE_BUSY) >> HSI2x.DBG_DUT_CONNECT_DUT_SAFE_BUSY_OFFSET
        FIELD_SE_BUSY = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_SE_BUSY) >> HSI2x.DBG_DUT_CONNECT_SE_BUSY_OFFSET
        FIELD_DUT_SAFE = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_DUT_SAFE) >> HSI2x.DBG_DUT_CONNECT_DUT_SAFE_OFFSET
        FIELD_SP_DRV_RCV_CTRL = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_SP_DRV_RCV_CTRL) >> HSI2x.DBG_DUT_CONNECT_SP_DRV_RCV_CTRL_OFFSET
        FIELD_PMU_CTRL = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_PMU_CTRL) >> HSI2x.DBG_DUT_CONNECT_PMU_CTRL_OFFSET
        FIELD_CM_DUT_CTRL = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_CM_DUT_CTRL) >> HSI2x.DBG_DUT_CONNECT_CM_DUT_CTRL_OFFSET
        FIELD_CM_DRV_CTRL = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_CM_DRV_CTRL) >> HSI2x.DBG_DUT_CONNECT_CM_DRV_CTRL_OFFSET
        FIELD_DC_CTRL = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_DC_CTRL) >> HSI2x.DBG_DUT_CONNECT_DC_CTRL_OFFSET
        FIELD_AC_CTRL = (DBG_DUT_CONNECT & HSI2x.DBG_DUT_CONNECT_AC_CTRL) >> HSI2x.DBG_DUT_CONNECT_AC_CTRL_OFFSET

        return ['%14s%8s%9s%16s%9s%12s%12s%8s%8s' % (ltoa(FIELD_DUT_SAFE_BUSY)[-1:],ltoa(FIELD_SE_BUSY)[-1:],ltoa(FIELD_DUT_SAFE)[-1:],ltoa(FIELD_SP_DRV_RCV_CTRL)[-1:],ltoa(FIELD_PMU_CTRL)[-1:],ltoa(FIELD_CM_DUT_CTRL)[-1:],ltoa(FIELD_CM_DRV_CTRL)[-1:],ltoa(FIELD_DC_CTRL)[-1:],ltoa(FIELD_AC_CTRL)[-1:])]

################################################################################
#
class DBG_PE_SPI_CMD:

    @staticmethod
    def description():
        return ['%4s%5s%4s' % ('RW', 'ADDR', 'CH'),'%4s%5s%4s' % ('---', '----', '---')]

    @staticmethod
    def decode(DBG_PE_SPI_CMD):

        FIELD_RW = (DBG_PE_SPI_CMD & HSI2x.DBG_PE_SPI_CMD_RW) >> HSI2x.DBG_PE_SPI_CMD_RW_OFFSET
        FIELD_ADDR = (DBG_PE_SPI_CMD & HSI2x.DBG_PE_SPI_CMD_ADDR) >> HSI2x.DBG_PE_SPI_CMD_ADDR_OFFSET
        FIELD_CH = (DBG_PE_SPI_CMD & HSI2x.DBG_PE_SPI_CMD_CH) >> HSI2x.DBG_PE_SPI_CMD_CH_OFFSET

        return ['%4s%5s%4s' % (ltoa(FIELD_RW)[-1:],ltoa(FIELD_ADDR)[-2:],ltoa(FIELD_CH)[-3:])]

################################################################################
#
class DBG_PE_SPI_DATA:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(DBG_PE_SPI_DATA):

        FIELD_DATA = (DBG_PE_SPI_DATA & HSI2x.DBG_PE_SPI_DATA_DATA) >> HSI2x.DBG_PE_SPI_DATA_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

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
        return ['%5s%8s%9s%10s%8s%8s' % ('BUSY', 'UPD_INV', 'DUT_SAFE', 'VCOM_MODE', 'PMU_CON', 'DRV_CON'),'%5s%8s%9s%10s%8s%8s' % ('----', '-------', '--------', '---------', '-------', '-------')]

    @staticmethod
    def decode(DUT_CONNECT):

        FIELD_BUSY = (DUT_CONNECT & HSI2x.DUT_CONNECT_BUSY) >> HSI2x.DUT_CONNECT_BUSY_OFFSET
        FIELD_UPD_INV = (DUT_CONNECT & HSI2x.DUT_CONNECT_UPD_INV) >> HSI2x.DUT_CONNECT_UPD_INV_OFFSET
        FIELD_DUT_SAFE = (DUT_CONNECT & HSI2x.DUT_CONNECT_DUT_SAFE) >> HSI2x.DUT_CONNECT_DUT_SAFE_OFFSET
        FIELD_VCOM_MODE = (DUT_CONNECT & HSI2x.DUT_CONNECT_VCOM_MODE) >> HSI2x.DUT_CONNECT_VCOM_MODE_OFFSET
        FIELD_PMU_CON = (DUT_CONNECT & HSI2x.DUT_CONNECT_PMU_CON) >> HSI2x.DUT_CONNECT_PMU_CON_OFFSET
        FIELD_DRV_CON = (DUT_CONNECT & HSI2x.DUT_CONNECT_DRV_CON) >> HSI2x.DUT_CONNECT_DRV_CON_OFFSET

        return ['%5s%8s%9s%10s%8s%8s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_DUT_SAFE)[-1:],ltoa(FIELD_VCOM_MODE)[-1:],ltoa(FIELD_PMU_CON)[-1:],ltoa(FIELD_DRV_CON)[-1:])]

################################################################################
#
class DUT_CONNECT_STIME:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DUT_CONNECT_STIME):

        FIELD_VAL = (DUT_CONNECT_STIME & HSI2x.DUT_CONNECT_STIME_VAL) >> HSI2x.DUT_CONNECT_STIME_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

################################################################################
#
class DUT_SAFE_STIME:

    @staticmethod
    def description():
        return ['%6s' % ('VAL',),'%6s' % ('-----',)]

    @staticmethod
    def decode(DUT_SAFE_STIME):

        FIELD_VAL = (DUT_SAFE_STIME & HSI2x.DUT_SAFE_STIME_VAL) >> HSI2x.DUT_SAFE_STIME_VAL_OFFSET

        return ['%6s' % (ltoa(FIELD_VAL)[-5:])]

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

        FIELD_GPIO8_RDAT = (GPIO & HSI2x.GPIO_GPIO8_RDAT) >> HSI2x.GPIO_GPIO8_RDAT_OFFSET
        FIELD_GPIO8_RX = (GPIO & HSI2x.GPIO_GPIO8_RX) >> HSI2x.GPIO_GPIO8_RX_OFFSET
        FIELD_GPIO8_WDAT = (GPIO & HSI2x.GPIO_GPIO8_WDAT) >> HSI2x.GPIO_GPIO8_WDAT_OFFSET
        FIELD_GPIO7_RDAT = (GPIO & HSI2x.GPIO_GPIO7_RDAT) >> HSI2x.GPIO_GPIO7_RDAT_OFFSET
        FIELD_GPIO7_RX = (GPIO & HSI2x.GPIO_GPIO7_RX) >> HSI2x.GPIO_GPIO7_RX_OFFSET
        FIELD_GPIO7_WDAT = (GPIO & HSI2x.GPIO_GPIO7_WDAT) >> HSI2x.GPIO_GPIO7_WDAT_OFFSET
        FIELD_GPIO6_RDAT = (GPIO & HSI2x.GPIO_GPIO6_RDAT) >> HSI2x.GPIO_GPIO6_RDAT_OFFSET
        FIELD_GPIO6_RX = (GPIO & HSI2x.GPIO_GPIO6_RX) >> HSI2x.GPIO_GPIO6_RX_OFFSET
        FIELD_GPIO6_WDAT = (GPIO & HSI2x.GPIO_GPIO6_WDAT) >> HSI2x.GPIO_GPIO6_WDAT_OFFSET
        FIELD_GPIO5_RDAT = (GPIO & HSI2x.GPIO_GPIO5_RDAT) >> HSI2x.GPIO_GPIO5_RDAT_OFFSET
        FIELD_GPIO5_RX = (GPIO & HSI2x.GPIO_GPIO5_RX) >> HSI2x.GPIO_GPIO5_RX_OFFSET
        FIELD_GPIO5_WDAT = (GPIO & HSI2x.GPIO_GPIO5_WDAT) >> HSI2x.GPIO_GPIO5_WDAT_OFFSET
        FIELD_GPIO4_RDAT = (GPIO & HSI2x.GPIO_GPIO4_RDAT) >> HSI2x.GPIO_GPIO4_RDAT_OFFSET
        FIELD_GPIO4_RX = (GPIO & HSI2x.GPIO_GPIO4_RX) >> HSI2x.GPIO_GPIO4_RX_OFFSET
        FIELD_GPIO4_WDAT = (GPIO & HSI2x.GPIO_GPIO4_WDAT) >> HSI2x.GPIO_GPIO4_WDAT_OFFSET
        FIELD_GPIO3_RDAT = (GPIO & HSI2x.GPIO_GPIO3_RDAT) >> HSI2x.GPIO_GPIO3_RDAT_OFFSET
        FIELD_GPIO3_RX = (GPIO & HSI2x.GPIO_GPIO3_RX) >> HSI2x.GPIO_GPIO3_RX_OFFSET
        FIELD_GPIO3_WDAT = (GPIO & HSI2x.GPIO_GPIO3_WDAT) >> HSI2x.GPIO_GPIO3_WDAT_OFFSET
        FIELD_GPIO2_RDAT = (GPIO & HSI2x.GPIO_GPIO2_RDAT) >> HSI2x.GPIO_GPIO2_RDAT_OFFSET
        FIELD_GPIO2_RX = (GPIO & HSI2x.GPIO_GPIO2_RX) >> HSI2x.GPIO_GPIO2_RX_OFFSET
        FIELD_GPIO2_WDAT = (GPIO & HSI2x.GPIO_GPIO2_WDAT) >> HSI2x.GPIO_GPIO2_WDAT_OFFSET
        FIELD_GPIO1_RDAT = (GPIO & HSI2x.GPIO_GPIO1_RDAT) >> HSI2x.GPIO_GPIO1_RDAT_OFFSET
        FIELD_GPIO1_RX = (GPIO & HSI2x.GPIO_GPIO1_RX) >> HSI2x.GPIO_GPIO1_RX_OFFSET
        FIELD_GPIO1_WDAT = (GPIO & HSI2x.GPIO_GPIO1_WDAT) >> HSI2x.GPIO_GPIO1_WDAT_OFFSET

        return ['%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s%11s%9s%11s' % (ltoa(FIELD_GPIO8_RDAT)[-1:],ltoa(FIELD_GPIO8_RX)[-1:],ltoa(FIELD_GPIO8_WDAT)[-1:],ltoa(FIELD_GPIO7_RDAT)[-1:],ltoa(FIELD_GPIO7_RX)[-1:],ltoa(FIELD_GPIO7_WDAT)[-1:],ltoa(FIELD_GPIO6_RDAT)[-1:],ltoa(FIELD_GPIO6_RX)[-1:],ltoa(FIELD_GPIO6_WDAT)[-1:],ltoa(FIELD_GPIO5_RDAT)[-1:],ltoa(FIELD_GPIO5_RX)[-1:],ltoa(FIELD_GPIO5_WDAT)[-1:],ltoa(FIELD_GPIO4_RDAT)[-1:],ltoa(FIELD_GPIO4_RX)[-1:],ltoa(FIELD_GPIO4_WDAT)[-1:],ltoa(FIELD_GPIO3_RDAT)[-1:],ltoa(FIELD_GPIO3_RX)[-1:],ltoa(FIELD_GPIO3_WDAT)[-1:],ltoa(FIELD_GPIO2_RDAT)[-1:],ltoa(FIELD_GPIO2_RX)[-1:],ltoa(FIELD_GPIO2_WDAT)[-1:],ltoa(FIELD_GPIO1_RDAT)[-1:],ltoa(FIELD_GPIO1_RX)[-1:],ltoa(FIELD_GPIO1_WDAT)[-1:])]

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
class ILA_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%4s%5s%5s%5s%4s' % ('DRST', 'MXB', 'MXP', 'LEN', 'DONE', 'TRGD', 'ARM'),'%5s%4s%4s%5s%5s%5s%4s' % ('----', '---', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(ILA_CSR):

        FIELD_DRST = (ILA_CSR & HSI2x.ILA_CSR_DRST) >> HSI2x.ILA_CSR_DRST_OFFSET
        FIELD_MXB = (ILA_CSR & HSI2x.ILA_CSR_MXB) >> HSI2x.ILA_CSR_MXB_OFFSET
        FIELD_MXP = (ILA_CSR & HSI2x.ILA_CSR_MXP) >> HSI2x.ILA_CSR_MXP_OFFSET
        FIELD_LEN = (ILA_CSR & HSI2x.ILA_CSR_LEN) >> HSI2x.ILA_CSR_LEN_OFFSET
        FIELD_DONE = (ILA_CSR & HSI2x.ILA_CSR_DONE) >> HSI2x.ILA_CSR_DONE_OFFSET
        FIELD_TRGD = (ILA_CSR & HSI2x.ILA_CSR_TRGD) >> HSI2x.ILA_CSR_TRGD_OFFSET
        FIELD_ARM = (ILA_CSR & HSI2x.ILA_CSR_ARM) >> HSI2x.ILA_CSR_ARM_OFFSET

        return ['%5s%4s%4s%5s%5s%5s%4s' % (ltoa(FIELD_DRST)[-1:],ltoa(FIELD_MXB)[-2:],ltoa(FIELD_MXP)[-1:],ltoa(FIELD_LEN)[-4:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_TRGD)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class ILA_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_DAT):

        FIELD_DAT = (ILA_DAT & HSI2x.ILA_DAT_DAT) >> HSI2x.ILA_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_DAT_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('BLOCK', 'PTR'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(ILA_DAT_P):

        FIELD_BLOCK = (ILA_DAT_P & HSI2x.ILA_DAT_P_BLOCK) >> HSI2x.ILA_DAT_P_BLOCK_OFFSET
        FIELD_PTR = (ILA_DAT_P & HSI2x.ILA_DAT_P_PTR) >> HSI2x.ILA_DAT_P_PTR_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_BLOCK)[-2:],ltoa(FIELD_PTR)[-4:])]

################################################################################
#
class ILA_TRG_HO:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MATCHNUM', 'DAT'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(ILA_TRG_HO):

        FIELD_MATCHNUM = (ILA_TRG_HO & HSI2x.ILA_TRG_HO_MATCHNUM) >> HSI2x.ILA_TRG_HO_MATCHNUM_OFFSET
        FIELD_DAT = (ILA_TRG_HO & HSI2x.ILA_TRG_HO_DAT) >> HSI2x.ILA_TRG_HO_DAT_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MATCHNUM)[-4:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ILA_TRG_LOC:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(ILA_TRG_LOC):

        FIELD_ADR = (ILA_TRG_LOC & HSI2x.ILA_TRG_LOC_ADR) >> HSI2x.ILA_TRG_LOC_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class ILA_TRG_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_MSK):

        FIELD_DAT = (ILA_TRG_MSK & HSI2x.ILA_TRG_MSK_DAT) >> HSI2x.ILA_TRG_MSK_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_TRG_VAL:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_VAL):

        FIELD_DAT = (ILA_TRG_VAL & HSI2x.ILA_TRG_VAL_DAT) >> HSI2x.ILA_TRG_VAL_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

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
class LVL_STATUS:

    @staticmethod
    def description():
        return ['%9s%9s%13s%9s%13s' % ('PMU_BERR', 'RLY_BUSY', 'PMU_SPI_BUSY', 'ADC_BUSY', 'PMU_LVL_BUSY'),'%9s%9s%13s%9s%13s' % ('--------', '--------', '------------', '--------', '------------')]

    @staticmethod
    def decode(LVL_STATUS):

        FIELD_PMU_BERR = (LVL_STATUS & HSI2x.LVL_STATUS_PMU_BERR) >> HSI2x.LVL_STATUS_PMU_BERR_OFFSET
        FIELD_RLY_BUSY = (LVL_STATUS & HSI2x.LVL_STATUS_RLY_BUSY) >> HSI2x.LVL_STATUS_RLY_BUSY_OFFSET
        FIELD_PMU_SPI_BUSY = (LVL_STATUS & HSI2x.LVL_STATUS_PMU_SPI_BUSY) >> HSI2x.LVL_STATUS_PMU_SPI_BUSY_OFFSET
        FIELD_ADC_BUSY = (LVL_STATUS & HSI2x.LVL_STATUS_ADC_BUSY) >> HSI2x.LVL_STATUS_ADC_BUSY_OFFSET
        FIELD_PMU_LVL_BUSY = (LVL_STATUS & HSI2x.LVL_STATUS_PMU_LVL_BUSY) >> HSI2x.LVL_STATUS_PMU_LVL_BUSY_OFFSET

        return ['%9s%9s%13s%9s%13s' % (ltoa(FIELD_PMU_BERR)[-1:],ltoa(FIELD_RLY_BUSY)[-1:],ltoa(FIELD_PMU_SPI_BUSY)[-1:],ltoa(FIELD_ADC_BUSY)[-1:],ltoa(FIELD_PMU_LVL_BUSY)[-1:])]

################################################################################
#
class PE_CEN_CHIP_ID:

    @staticmethod
    def description():
        return ['%8s%8s' % ('DIE_REV', 'CHIP_ID'),'%8s%8s' % ('-------', '-------')]

    @staticmethod
    def decode(PE_CEN_CHIP_ID):

        FIELD_DIE_REV = (PE_CEN_CHIP_ID & HSI2x.PE_CEN_CHIP_ID_DIE_REV) >> HSI2x.PE_CEN_CHIP_ID_DIE_REV_OFFSET
        FIELD_CHIP_ID = (PE_CEN_CHIP_ID & HSI2x.PE_CEN_CHIP_ID_CHIP_ID) >> HSI2x.PE_CEN_CHIP_ID_CHIP_ID_OFFSET

        return ['%8s%8s' % (ltoa(FIELD_DIE_REV)[-2:],ltoa(FIELD_CHIP_ID)[-2:])]

################################################################################
#
class PE_CEN_INT_ALARM:

    @staticmethod
    def description():
        return ['%8s' % ('INT_ALM',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PE_CEN_INT_ALARM):

        FIELD_INT_ALM = (PE_CEN_INT_ALARM & HSI2x.PE_CEN_INT_ALARM_INT_ALM) >> HSI2x.PE_CEN_INT_ALARM_INT_ALM_OFFSET

        return ['%8s' % (ltoa(FIELD_INT_ALM)[-3:])]

################################################################################
#
class PE_CEN_MON_CTL:

    @staticmethod
    def description():
        return ['%11s%11s%14s%12s%11s%7s%7s%14s%8s%7s' % ('AUX_MON_BP', 'AUX_MON_ON', 'CON_INT_EF_EF', 'SEL_AUX_MON', 'AUX_MON_OE', 'MON_BP', 'MON_ON', 'CON_INT_ES_ES', 'SEL_MON', 'MON_OE'),'%11s%11s%14s%12s%11s%7s%7s%14s%8s%7s' % ('----------', '----------', '-------------', '-----------', '----------', '------', '------', '-------------', '-------', '------')]

    @staticmethod
    def decode(PE_CEN_MON_CTL):

        FIELD_AUX_MON_BP = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_AUX_MON_BP) >> HSI2x.PE_CEN_MON_CTL_AUX_MON_BP_OFFSET
        FIELD_AUX_MON_ON = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_AUX_MON_ON) >> HSI2x.PE_CEN_MON_CTL_AUX_MON_ON_OFFSET
        FIELD_CON_INT_EF_EF = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_CON_INT_EF_EF) >> HSI2x.PE_CEN_MON_CTL_CON_INT_EF_EF_OFFSET
        FIELD_SEL_AUX_MON = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_SEL_AUX_MON) >> HSI2x.PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET
        FIELD_AUX_MON_OE = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_AUX_MON_OE) >> HSI2x.PE_CEN_MON_CTL_AUX_MON_OE_OFFSET
        FIELD_MON_BP = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_MON_BP) >> HSI2x.PE_CEN_MON_CTL_MON_BP_OFFSET
        FIELD_MON_ON = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_MON_ON) >> HSI2x.PE_CEN_MON_CTL_MON_ON_OFFSET
        FIELD_CON_INT_ES_ES = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_CON_INT_ES_ES) >> HSI2x.PE_CEN_MON_CTL_CON_INT_ES_ES_OFFSET
        FIELD_SEL_MON = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_SEL_MON) >> HSI2x.PE_CEN_MON_CTL_SEL_MON_OFFSET
        FIELD_MON_OE = (PE_CEN_MON_CTL & HSI2x.PE_CEN_MON_CTL_MON_OE) >> HSI2x.PE_CEN_MON_CTL_MON_OE_OFFSET

        return ['%11s%11s%14s%12s%11s%7s%7s%14s%8s%7s' % (ltoa(FIELD_AUX_MON_BP)[-1:],ltoa(FIELD_AUX_MON_ON)[-1:],ltoa(FIELD_CON_INT_EF_EF)[-1:],ltoa(FIELD_SEL_AUX_MON)[-1:],ltoa(FIELD_AUX_MON_OE)[-1:],ltoa(FIELD_MON_BP)[-1:],ltoa(FIELD_MON_ON)[-1:],ltoa(FIELD_CON_INT_ES_ES)[-1:],ltoa(FIELD_SEL_MON)[-1:],ltoa(FIELD_MON_OE)[-1:])]

################################################################################
#
class PE_CEN_PWR_CTL:

    @staticmethod
    def description():
        return ['%10s%6s%14s%12s%13s%13s%10s%6s' % ('R_CK_TERM', 'IO_ON', 'ALT_T_CK_TERM', 'CEN_BIAS_ON', 'PLL_T_MAX_ON', 'PLL_T_MIN_ON', 'T_CK_TERM', 'AL_PU'),'%10s%6s%14s%12s%13s%13s%10s%6s' % ('---------', '-----', '-------------', '-----------', '------------', '------------', '---------', '-----')]

    @staticmethod
    def decode(PE_CEN_PWR_CTL):

        FIELD_R_CK_TERM = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_R_CK_TERM) >> HSI2x.PE_CEN_PWR_CTL_R_CK_TERM_OFFSET
        FIELD_IO_ON = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_IO_ON) >> HSI2x.PE_CEN_PWR_CTL_IO_ON_OFFSET
        FIELD_ALT_T_CK_TERM = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_ALT_T_CK_TERM) >> HSI2x.PE_CEN_PWR_CTL_ALT_T_CK_TERM_OFFSET
        FIELD_CEN_BIAS_ON = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_CEN_BIAS_ON) >> HSI2x.PE_CEN_PWR_CTL_CEN_BIAS_ON_OFFSET
        FIELD_PLL_T_MAX_ON = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_PLL_T_MAX_ON) >> HSI2x.PE_CEN_PWR_CTL_PLL_T_MAX_ON_OFFSET
        FIELD_PLL_T_MIN_ON = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_PLL_T_MIN_ON) >> HSI2x.PE_CEN_PWR_CTL_PLL_T_MIN_ON_OFFSET
        FIELD_T_CK_TERM = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_T_CK_TERM) >> HSI2x.PE_CEN_PWR_CTL_T_CK_TERM_OFFSET
        FIELD_AL_PU = (PE_CEN_PWR_CTL & HSI2x.PE_CEN_PWR_CTL_AL_PU) >> HSI2x.PE_CEN_PWR_CTL_AL_PU_OFFSET

        return ['%10s%6s%14s%12s%13s%13s%10s%6s' % (ltoa(FIELD_R_CK_TERM)[-1:],ltoa(FIELD_IO_ON)[-1:],ltoa(FIELD_ALT_T_CK_TERM)[-1:],ltoa(FIELD_CEN_BIAS_ON)[-1:],ltoa(FIELD_PLL_T_MAX_ON)[-1:],ltoa(FIELD_PLL_T_MIN_ON)[-1:],ltoa(FIELD_T_CK_TERM)[-1:],ltoa(FIELD_AL_PU)[-1:])]

################################################################################
#
class PE_CEN_PWR_DN1:

    @staticmethod
    def description():
        return ['%8s%10s%8s%11s%10s%8s%9s%8s' % ('UNUSED4', 'SEL_OT_TH', 'UNUSED3', 'SP_CEN_RST', 'CEN_TJ_ON', 'UNUSED2', 'V_REF_ON', 'UNUSED1'),'%8s%10s%8s%11s%10s%8s%9s%8s' % ('-------', '---------', '-------', '----------', '---------', '-------', '--------', '-------')]

    @staticmethod
    def decode(PE_CEN_PWR_DN1):

        FIELD_UNUSED4 = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_UNUSED4) >> HSI2x.PE_CEN_PWR_DN1_UNUSED4_OFFSET
        FIELD_SEL_OT_TH = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_SEL_OT_TH) >> HSI2x.PE_CEN_PWR_DN1_SEL_OT_TH_OFFSET
        FIELD_UNUSED3 = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_UNUSED3) >> HSI2x.PE_CEN_PWR_DN1_UNUSED3_OFFSET
        FIELD_SP_CEN_RST = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_SP_CEN_RST) >> HSI2x.PE_CEN_PWR_DN1_SP_CEN_RST_OFFSET
        FIELD_CEN_TJ_ON = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_CEN_TJ_ON) >> HSI2x.PE_CEN_PWR_DN1_CEN_TJ_ON_OFFSET
        FIELD_UNUSED2 = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_UNUSED2) >> HSI2x.PE_CEN_PWR_DN1_UNUSED2_OFFSET
        FIELD_V_REF_ON = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_V_REF_ON) >> HSI2x.PE_CEN_PWR_DN1_V_REF_ON_OFFSET
        FIELD_UNUSED1 = (PE_CEN_PWR_DN1 & HSI2x.PE_CEN_PWR_DN1_UNUSED1) >> HSI2x.PE_CEN_PWR_DN1_UNUSED1_OFFSET

        return ['%8s%10s%8s%11s%10s%8s%9s%8s' % (ltoa(FIELD_UNUSED4)[-1:],ltoa(FIELD_SEL_OT_TH)[-1:],ltoa(FIELD_UNUSED3)[-1:],ltoa(FIELD_SP_CEN_RST)[-1:],ltoa(FIELD_CEN_TJ_ON)[-1:],ltoa(FIELD_UNUSED2)[-1:],ltoa(FIELD_V_REF_ON)[-1:],ltoa(FIELD_UNUSED1)[-1:])]

################################################################################
#
class PE_CH_ANALOG_CTL:

    @staticmethod
    def description():
        return ['%4s%10s%10s%10s%11s' % ('IM', 'SEL_S_GND', 'SEL_F_GND', 'R_OUT_ADJ', 'SEL_MI_0_4'),'%4s%10s%10s%10s%11s' % ('---', '---------', '---------', '---------', '----------')]

    @staticmethod
    def decode(PE_CH_ANALOG_CTL):

        FIELD_IM = (PE_CH_ANALOG_CTL & HSI2x.PE_CH_ANALOG_CTL_IM) >> HSI2x.PE_CH_ANALOG_CTL_IM_OFFSET
        FIELD_SEL_S_GND = (PE_CH_ANALOG_CTL & HSI2x.PE_CH_ANALOG_CTL_SEL_S_GND) >> HSI2x.PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET
        FIELD_SEL_F_GND = (PE_CH_ANALOG_CTL & HSI2x.PE_CH_ANALOG_CTL_SEL_F_GND) >> HSI2x.PE_CH_ANALOG_CTL_SEL_F_GND_OFFSET
        FIELD_R_OUT_ADJ = (PE_CH_ANALOG_CTL & HSI2x.PE_CH_ANALOG_CTL_R_OUT_ADJ) >> HSI2x.PE_CH_ANALOG_CTL_R_OUT_ADJ_OFFSET
        FIELD_SEL_MI_0_4 = (PE_CH_ANALOG_CTL & HSI2x.PE_CH_ANALOG_CTL_SEL_MI_0_4) >> HSI2x.PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET

        return ['%4s%10s%10s%10s%11s' % (ltoa(FIELD_IM)[-2:],ltoa(FIELD_SEL_S_GND)[-1:],ltoa(FIELD_SEL_F_GND)[-1:],ltoa(FIELD_R_OUT_ADJ)[-2:],ltoa(FIELD_SEL_MI_0_4)[-1:])]

################################################################################
#
class PE_CH_DA_PATH_CTL:

    @staticmethod
    def description():
        return ['%8s%7s%10s%8s%11s%10s%15s%11s%13s%13s%9s%11s%11s%5s' % ('1_2_POL', 'HIZ_MD', 'HOLD_DATA', 'HOLD_EN', 'SEL_FEA_DA', 'SEL_FD_DA', 'SEL_SYNC_D_SRC', 'SEL_PAT_FB', 'SEL_PE_BP_FB', 'SEL_ASYNC_DA', 'SEL_T_CK', 'SEL_PAT_DA', 'SEL_DIAG_D', 'SP_D'),'%8s%7s%10s%8s%11s%10s%15s%11s%13s%13s%9s%11s%11s%5s' % ('-------', '------', '---------', '-------', '----------', '---------', '--------------', '----------', '------------', '------------', '--------', '----------', '----------', '----')]

    @staticmethod
    def decode(PE_CH_DA_PATH_CTL):

        FIELD_1_2_POL = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_1_2_POL) >> HSI2x.PE_CH_DA_PATH_CTL_1_2_POL_OFFSET
        FIELD_HIZ_MD = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_HIZ_MD) >> HSI2x.PE_CH_DA_PATH_CTL_HIZ_MD_OFFSET
        FIELD_HOLD_DATA = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_HOLD_DATA) >> HSI2x.PE_CH_DA_PATH_CTL_HOLD_DATA_OFFSET
        FIELD_HOLD_EN = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_HOLD_EN) >> HSI2x.PE_CH_DA_PATH_CTL_HOLD_EN_OFFSET
        FIELD_SEL_FEA_DA = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_FEA_DA) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_FEA_DA_OFFSET
        FIELD_SEL_FD_DA = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_FD_DA) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_FD_DA_OFFSET
        FIELD_SEL_SYNC_D_SRC = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET
        FIELD_SEL_PAT_FB = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_PAT_FB) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_PAT_FB_OFFSET
        FIELD_SEL_PE_BP_FB = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_PE_BP_FB) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_OFFSET
        FIELD_SEL_ASYNC_DA = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_ASYNC_DA) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_OFFSET
        FIELD_SEL_T_CK = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_T_CK) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_T_CK_OFFSET
        FIELD_SEL_PAT_DA = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_PAT_DA) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_PAT_DA_OFFSET
        FIELD_SEL_DIAG_D = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SEL_DIAG_D) >> HSI2x.PE_CH_DA_PATH_CTL_SEL_DIAG_D_OFFSET
        FIELD_SP_D = (PE_CH_DA_PATH_CTL & HSI2x.PE_CH_DA_PATH_CTL_SP_D) >> HSI2x.PE_CH_DA_PATH_CTL_SP_D_OFFSET

        return ['%8s%7s%10s%8s%11s%10s%15s%11s%13s%13s%9s%11s%11s%5s' % (ltoa(FIELD_1_2_POL)[-1:],ltoa(FIELD_HIZ_MD)[-1:],ltoa(FIELD_HOLD_DATA)[-1:],ltoa(FIELD_HOLD_EN)[-1:],ltoa(FIELD_SEL_FEA_DA)[-1:],ltoa(FIELD_SEL_FD_DA)[-1:],ltoa(FIELD_SEL_SYNC_D_SRC)[-1:],ltoa(FIELD_SEL_PAT_FB)[-1:],ltoa(FIELD_SEL_PE_BP_FB)[-1:],ltoa(FIELD_SEL_ASYNC_DA)[-1:],ltoa(FIELD_SEL_T_CK)[-1:],ltoa(FIELD_SEL_PAT_DA)[-1:],ltoa(FIELD_SEL_DIAG_D)[-1:],ltoa(FIELD_SP_D)[-1:])]

################################################################################
#
class PE_CH_DIAG:

    @staticmethod
    def description():
        return ['%15s%15s%12s%7s' % ('CON_PMU_INT_ES', 'CON_PMU_INT_EF', 'I_CL_FILTER', 'SEL_AD'),'%15s%15s%12s%7s' % ('--------------', '--------------', '-----------', '------')]

    @staticmethod
    def decode(PE_CH_DIAG):

        FIELD_CON_PMU_INT_ES = (PE_CH_DIAG & HSI2x.PE_CH_DIAG_CON_PMU_INT_ES) >> HSI2x.PE_CH_DIAG_CON_PMU_INT_ES_OFFSET
        FIELD_CON_PMU_INT_EF = (PE_CH_DIAG & HSI2x.PE_CH_DIAG_CON_PMU_INT_EF) >> HSI2x.PE_CH_DIAG_CON_PMU_INT_EF_OFFSET
        FIELD_I_CL_FILTER = (PE_CH_DIAG & HSI2x.PE_CH_DIAG_I_CL_FILTER) >> HSI2x.PE_CH_DIAG_I_CL_FILTER_OFFSET
        FIELD_SEL_AD = (PE_CH_DIAG & HSI2x.PE_CH_DIAG_SEL_AD) >> HSI2x.PE_CH_DIAG_SEL_AD_OFFSET

        return ['%15s%15s%12s%7s' % (ltoa(FIELD_CON_PMU_INT_ES)[-1:],ltoa(FIELD_CON_PMU_INT_EF)[-1:],ltoa(FIELD_I_CL_FILTER)[-1:],ltoa(FIELD_SEL_AD)[-2:])]

################################################################################
#
class PE_CH_EN_PATH_CTL:

    @staticmethod
    def description():
        return ['%11s%10s%12s%13s%10s%11s%12s%6s' % ('SEL_FEA_EN', 'SEL_FD_EN', 'SEL_SYNC_EN', 'SEL_ASYNC_EN', 'SEL_RT_CA', 'SEL_PAT_EN', 'SEL_DIAG_EN', 'SP_EN'),'%11s%10s%12s%13s%10s%11s%12s%6s' % ('----------', '---------', '-----------', '------------', '---------', '----------', '-----------', '-----')]

    @staticmethod
    def decode(PE_CH_EN_PATH_CTL):

        FIELD_SEL_FEA_EN = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SEL_FEA_EN) >> HSI2x.PE_CH_EN_PATH_CTL_SEL_FEA_EN_OFFSET
        FIELD_SEL_FD_EN = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SEL_FD_EN) >> HSI2x.PE_CH_EN_PATH_CTL_SEL_FD_EN_OFFSET
        FIELD_SEL_SYNC_EN = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SEL_SYNC_EN) >> HSI2x.PE_CH_EN_PATH_CTL_SEL_SYNC_EN_OFFSET
        FIELD_SEL_ASYNC_EN = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SEL_ASYNC_EN) >> HSI2x.PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_OFFSET
        FIELD_SEL_RT_CA = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SEL_RT_CA) >> HSI2x.PE_CH_EN_PATH_CTL_SEL_RT_CA_OFFSET
        FIELD_SEL_PAT_EN = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SEL_PAT_EN) >> HSI2x.PE_CH_EN_PATH_CTL_SEL_PAT_EN_OFFSET
        FIELD_SEL_DIAG_EN = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SEL_DIAG_EN) >> HSI2x.PE_CH_EN_PATH_CTL_SEL_DIAG_EN_OFFSET
        FIELD_SP_EN = (PE_CH_EN_PATH_CTL & HSI2x.PE_CH_EN_PATH_CTL_SP_EN) >> HSI2x.PE_CH_EN_PATH_CTL_SP_EN_OFFSET

        return ['%11s%10s%12s%13s%10s%11s%12s%6s' % (ltoa(FIELD_SEL_FEA_EN)[-1:],ltoa(FIELD_SEL_FD_EN)[-1:],ltoa(FIELD_SEL_SYNC_EN)[-1:],ltoa(FIELD_SEL_ASYNC_EN)[-1:],ltoa(FIELD_SEL_RT_CA)[-1:],ltoa(FIELD_SEL_PAT_EN)[-1:],ltoa(FIELD_SEL_DIAG_EN)[-1:],ltoa(FIELD_SP_EN)[-1:])]

################################################################################
#
class PE_CH_FLG_STAT:

    @staticmethod
    def description():
        return ['%5s%6s%11s%7s%10s%9s%11s%10s' % ('L_OT', 'RT_OT', 'RAW_DIFF_C', 'RAW_CA', 'L_ICL_SRC', 'L_ICL_SK', 'RT_ICL_SRC', 'RT_ICL_SK'),'%5s%6s%11s%7s%10s%9s%11s%10s' % ('----', '-----', '----------', '------', '---------', '--------', '----------', '---------')]

    @staticmethod
    def decode(PE_CH_FLG_STAT):

        FIELD_L_OT = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_L_OT) >> HSI2x.PE_CH_FLG_STAT_L_OT_OFFSET
        FIELD_RT_OT = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_RT_OT) >> HSI2x.PE_CH_FLG_STAT_RT_OT_OFFSET
        FIELD_RAW_DIFF_C = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_RAW_DIFF_C) >> HSI2x.PE_CH_FLG_STAT_RAW_DIFF_C_OFFSET
        FIELD_RAW_CA = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_RAW_CA) >> HSI2x.PE_CH_FLG_STAT_RAW_CA_OFFSET
        FIELD_L_ICL_SRC = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_L_ICL_SRC) >> HSI2x.PE_CH_FLG_STAT_L_ICL_SRC_OFFSET
        FIELD_L_ICL_SK = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_L_ICL_SK) >> HSI2x.PE_CH_FLG_STAT_L_ICL_SK_OFFSET
        FIELD_RT_ICL_SRC = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_RT_ICL_SRC) >> HSI2x.PE_CH_FLG_STAT_RT_ICL_SRC_OFFSET
        FIELD_RT_ICL_SK = (PE_CH_FLG_STAT & HSI2x.PE_CH_FLG_STAT_RT_ICL_SK) >> HSI2x.PE_CH_FLG_STAT_RT_ICL_SK_OFFSET

        return ['%5s%6s%11s%7s%10s%9s%11s%10s' % (ltoa(FIELD_L_OT)[-1:],ltoa(FIELD_RT_OT)[-1:],ltoa(FIELD_RAW_DIFF_C)[-1:],ltoa(FIELD_RAW_CA)[-1:],ltoa(FIELD_L_ICL_SRC)[-1:],ltoa(FIELD_L_ICL_SK)[-1:],ltoa(FIELD_RT_ICL_SRC)[-1:],ltoa(FIELD_RT_ICL_SK)[-1:])]

################################################################################
#
class PE_CH_ICLAMP_DPC_CTL:

    @staticmethod
    def description():
        return ['%10s%10s%7s%7s%6s' % ('DPC_FL_EN', 'DPC_RS_EN', 'DPC_FL', 'DPC_RS', 'ICLMP'),'%10s%10s%7s%7s%6s' % ('---------', '---------', '------', '------', '-----')]

    @staticmethod
    def decode(PE_CH_ICLAMP_DPC_CTL):

        FIELD_DPC_FL_EN = (PE_CH_ICLAMP_DPC_CTL & HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN) >> HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_OFFSET
        FIELD_DPC_RS_EN = (PE_CH_ICLAMP_DPC_CTL & HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN) >> HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_OFFSET
        FIELD_DPC_FL = (PE_CH_ICLAMP_DPC_CTL & HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_FL) >> HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_FL_OFFSET
        FIELD_DPC_RS = (PE_CH_ICLAMP_DPC_CTL & HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_RS) >> HSI2x.PE_CH_ICLAMP_DPC_CTL_DPC_RS_OFFSET
        FIELD_ICLMP = (PE_CH_ICLAMP_DPC_CTL & HSI2x.PE_CH_ICLAMP_DPC_CTL_ICLMP) >> HSI2x.PE_CH_ICLAMP_DPC_CTL_ICLMP_OFFSET

        return ['%10s%10s%7s%7s%6s' % (ltoa(FIELD_DPC_FL_EN)[-1:],ltoa(FIELD_DPC_RS_EN)[-1:],ltoa(FIELD_DPC_FL)[-1:],ltoa(FIELD_DPC_RS)[-1:],ltoa(FIELD_ICLMP)[-2:])]

################################################################################
#
class PE_CH_LVL_SEL_PMU_CTL:

    @staticmethod
    def description():
        return ['%12s%17s%11s%10s%8s%8s' % ('CON_C_INT_1', 'CON_PMU_COMP_CAP', 'SEL_MI_ICL', 'I_CL_FILT', 'SEL_VTT', 'SEL_CVA'),'%12s%17s%11s%10s%8s%8s' % ('-----------', '----------------', '----------', '---------', '-------', '-------')]

    @staticmethod
    def decode(PE_CH_LVL_SEL_PMU_CTL):

        FIELD_CON_C_INT_1 = (PE_CH_LVL_SEL_PMU_CTL & HSI2x.PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1) >> HSI2x.PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_OFFSET
        FIELD_CON_PMU_COMP_CAP = (PE_CH_LVL_SEL_PMU_CTL & HSI2x.PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP) >> HSI2x.PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_OFFSET
        FIELD_SEL_MI_ICL = (PE_CH_LVL_SEL_PMU_CTL & HSI2x.PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL) >> HSI2x.PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_OFFSET
        FIELD_I_CL_FILT = (PE_CH_LVL_SEL_PMU_CTL & HSI2x.PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT) >> HSI2x.PE_CH_LVL_SEL_PMU_CTL_I_CL_FILT_OFFSET
        FIELD_SEL_VTT = (PE_CH_LVL_SEL_PMU_CTL & HSI2x.PE_CH_LVL_SEL_PMU_CTL_SEL_VTT) >> HSI2x.PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_OFFSET
        FIELD_SEL_CVA = (PE_CH_LVL_SEL_PMU_CTL & HSI2x.PE_CH_LVL_SEL_PMU_CTL_SEL_CVA) >> HSI2x.PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_OFFSET

        return ['%12s%17s%11s%10s%8s%8s' % (ltoa(FIELD_CON_C_INT_1)[-1:],ltoa(FIELD_CON_PMU_COMP_CAP)[-1:],ltoa(FIELD_SEL_MI_ICL)[-1:],ltoa(FIELD_I_CL_FILT)[-1:],ltoa(FIELD_SEL_VTT)[-1:],ltoa(FIELD_SEL_CVA)[-1:])]

################################################################################
#
class PE_CH_MON_CTL:

    @staticmethod
    def description():
        return ['%14s%14s%10s%10s' % ('SEL_AUX_MON_N', 'SEL_AUX_MON_P', 'SEL_MON_N', 'SEL_MON_P'),'%14s%14s%10s%10s' % ('-------------', '-------------', '---------', '---------')]

    @staticmethod
    def decode(PE_CH_MON_CTL):

        FIELD_SEL_AUX_MON_N = (PE_CH_MON_CTL & HSI2x.PE_CH_MON_CTL_SEL_AUX_MON_N) >> HSI2x.PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET
        FIELD_SEL_AUX_MON_P = (PE_CH_MON_CTL & HSI2x.PE_CH_MON_CTL_SEL_AUX_MON_P) >> HSI2x.PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET
        FIELD_SEL_MON_N = (PE_CH_MON_CTL & HSI2x.PE_CH_MON_CTL_SEL_MON_N) >> HSI2x.PE_CH_MON_CTL_SEL_MON_N_OFFSET
        FIELD_SEL_MON_P = (PE_CH_MON_CTL & HSI2x.PE_CH_MON_CTL_SEL_MON_P) >> HSI2x.PE_CH_MON_CTL_SEL_MON_P_OFFSET

        return ['%14s%14s%10s%10s' % (ltoa(FIELD_SEL_AUX_MON_N)[-1:],ltoa(FIELD_SEL_AUX_MON_P)[-1:],ltoa(FIELD_SEL_MON_N)[-1:],ltoa(FIELD_SEL_MON_P)[-1:])]

################################################################################
#
class PE_CH_PMU_CTL:

    @staticmethod
    def description():
        return ['%11s%12s%7s%7s%13s%12s%11s%9s%11s' % ('SEL_PMU_FV', 'CON_C_INT_0', 'PMU_GM', 'PMU_AV', 'SEL_ICL_SINK', 'SEL_ICL_SRC', 'CON_PMU_FS', 'CON_FS_S', 'SEL_PMU_FB'),'%11s%12s%7s%7s%13s%12s%11s%9s%11s' % ('----------', '-----------', '------', '------', '------------', '-----------', '----------', '--------', '----------')]

    @staticmethod
    def decode(PE_CH_PMU_CTL):

        FIELD_SEL_PMU_FV = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_SEL_PMU_FV) >> HSI2x.PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET
        FIELD_CON_C_INT_0 = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_CON_C_INT_0) >> HSI2x.PE_CH_PMU_CTL_CON_C_INT_0_OFFSET
        FIELD_PMU_GM = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_PMU_GM) >> HSI2x.PE_CH_PMU_CTL_PMU_GM_OFFSET
        FIELD_PMU_AV = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_PMU_AV) >> HSI2x.PE_CH_PMU_CTL_PMU_AV_OFFSET
        FIELD_SEL_ICL_SINK = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_SEL_ICL_SINK) >> HSI2x.PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET
        FIELD_SEL_ICL_SRC = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_SEL_ICL_SRC) >> HSI2x.PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET
        FIELD_CON_PMU_FS = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_CON_PMU_FS) >> HSI2x.PE_CH_PMU_CTL_CON_PMU_FS_OFFSET
        FIELD_CON_FS_S = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_CON_FS_S) >> HSI2x.PE_CH_PMU_CTL_CON_FS_S_OFFSET
        FIELD_SEL_PMU_FB = (PE_CH_PMU_CTL & HSI2x.PE_CH_PMU_CTL_SEL_PMU_FB) >> HSI2x.PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET

        return ['%11s%12s%7s%7s%13s%12s%11s%9s%11s' % (ltoa(FIELD_SEL_PMU_FV)[-1:],ltoa(FIELD_CON_C_INT_0)[-1:],ltoa(FIELD_PMU_GM)[-1:],ltoa(FIELD_PMU_AV)[-1:],ltoa(FIELD_SEL_ICL_SINK)[-1:],ltoa(FIELD_SEL_ICL_SRC)[-1:],ltoa(FIELD_CON_PMU_FS)[-1:],ltoa(FIELD_CON_FS_S)[-1:],ltoa(FIELD_SEL_PMU_FB)[-1:])]

################################################################################
#
class PE_CH_PWR_DN1:

    @staticmethod
    def description():
        return ['%6s%10s%7s%9s%9s%10s%12s%11s%10s%10s%13s%7s%7s%7s%11s%11s' % ('TJ_ON', 'MI_ILC_ON', 'ILC_ON', 'S_GND_ON', 'F_GND_ON', 'F2_LVL_ON', 'CLMP_LVL_ON', 'VTT_LVL_ON', 'F1_LVL_ON', 'F0_LVL_ON', 'MI_FI_ICI_ON', 'ICL_ON', 'PMU_ON', 'DRV_ON', 'CH_BIAS_ON', 'DAC_CEN_ON'),'%6s%10s%7s%9s%9s%10s%12s%11s%10s%10s%13s%7s%7s%7s%11s%11s' % ('-----', '---------', '------', '--------', '--------', '---------', '-----------', '----------', '---------', '---------', '------------', '------', '------', '------', '----------', '----------')]

    @staticmethod
    def decode(PE_CH_PWR_DN1):

        FIELD_TJ_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_TJ_ON) >> HSI2x.PE_CH_PWR_DN1_TJ_ON_OFFSET
        FIELD_MI_ILC_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_MI_ILC_ON) >> HSI2x.PE_CH_PWR_DN1_MI_ILC_ON_OFFSET
        FIELD_ILC_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_ILC_ON) >> HSI2x.PE_CH_PWR_DN1_ILC_ON_OFFSET
        FIELD_S_GND_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_S_GND_ON) >> HSI2x.PE_CH_PWR_DN1_S_GND_ON_OFFSET
        FIELD_F_GND_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_F_GND_ON) >> HSI2x.PE_CH_PWR_DN1_F_GND_ON_OFFSET
        FIELD_F2_LVL_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_F2_LVL_ON) >> HSI2x.PE_CH_PWR_DN1_F2_LVL_ON_OFFSET
        FIELD_CLMP_LVL_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_CLMP_LVL_ON) >> HSI2x.PE_CH_PWR_DN1_CLMP_LVL_ON_OFFSET
        FIELD_VTT_LVL_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_VTT_LVL_ON) >> HSI2x.PE_CH_PWR_DN1_VTT_LVL_ON_OFFSET
        FIELD_F1_LVL_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_F1_LVL_ON) >> HSI2x.PE_CH_PWR_DN1_F1_LVL_ON_OFFSET
        FIELD_F0_LVL_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_F0_LVL_ON) >> HSI2x.PE_CH_PWR_DN1_F0_LVL_ON_OFFSET
        FIELD_MI_FI_ICI_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_MI_FI_ICI_ON) >> HSI2x.PE_CH_PWR_DN1_MI_FI_ICI_ON_OFFSET
        FIELD_ICL_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_ICL_ON) >> HSI2x.PE_CH_PWR_DN1_ICL_ON_OFFSET
        FIELD_PMU_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_PMU_ON) >> HSI2x.PE_CH_PWR_DN1_PMU_ON_OFFSET
        FIELD_DRV_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_DRV_ON) >> HSI2x.PE_CH_PWR_DN1_DRV_ON_OFFSET
        FIELD_CH_BIAS_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_CH_BIAS_ON) >> HSI2x.PE_CH_PWR_DN1_CH_BIAS_ON_OFFSET
        FIELD_DAC_CEN_ON = (PE_CH_PWR_DN1 & HSI2x.PE_CH_PWR_DN1_DAC_CEN_ON) >> HSI2x.PE_CH_PWR_DN1_DAC_CEN_ON_OFFSET

        return ['%6s%10s%7s%9s%9s%10s%12s%11s%10s%10s%13s%7s%7s%7s%11s%11s' % (ltoa(FIELD_TJ_ON)[-1:],ltoa(FIELD_MI_ILC_ON)[-1:],ltoa(FIELD_ILC_ON)[-1:],ltoa(FIELD_S_GND_ON)[-1:],ltoa(FIELD_F_GND_ON)[-1:],ltoa(FIELD_F2_LVL_ON)[-1:],ltoa(FIELD_CLMP_LVL_ON)[-1:],ltoa(FIELD_VTT_LVL_ON)[-1:],ltoa(FIELD_F1_LVL_ON)[-1:],ltoa(FIELD_F0_LVL_ON)[-1:],ltoa(FIELD_MI_FI_ICI_ON)[-1:],ltoa(FIELD_ICL_ON)[-1:],ltoa(FIELD_PMU_ON)[-1:],ltoa(FIELD_DRV_ON)[-1:],ltoa(FIELD_CH_BIAS_ON)[-1:],ltoa(FIELD_DAC_CEN_ON)[-1:])]

################################################################################
#
class PE_CH_PWR_DN2:

    @staticmethod
    def description():
        return ['%10s%13s%13s%20s%19s%16s%17s%20s%19s%16s' % ('FD_FEA_SG', 'EN_FD_FEA_ON', 'DA_FD_FEA_ON', 'RTIO_EN_ASYNC_MD_ON', 'RTIO_EN_SYNC_MD_ON', 'RTIO_EN_BASE_ON', 'RTIO_DA_FO_MD_ON', 'RTIO_DA_ASYNC_MD_ON', 'RTIO_DA_SYNC_MD_ON', 'RTIO_DA_BASE_ON'),'%10s%13s%13s%20s%19s%16s%17s%20s%19s%16s' % ('---------', '------------', '------------', '-------------------', '------------------', '---------------', '----------------', '-------------------', '------------------', '---------------')]

    @staticmethod
    def decode(PE_CH_PWR_DN2):

        FIELD_FD_FEA_SG = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_FD_FEA_SG) >> HSI2x.PE_CH_PWR_DN2_FD_FEA_SG_OFFSET
        FIELD_EN_FD_FEA_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_EN_FD_FEA_ON) >> HSI2x.PE_CH_PWR_DN2_EN_FD_FEA_ON_OFFSET
        FIELD_DA_FD_FEA_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_DA_FD_FEA_ON) >> HSI2x.PE_CH_PWR_DN2_DA_FD_FEA_ON_OFFSET
        FIELD_RTIO_EN_ASYNC_MD_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON) >> HSI2x.PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_OFFSET
        FIELD_RTIO_EN_SYNC_MD_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON) >> HSI2x.PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_OFFSET
        FIELD_RTIO_EN_BASE_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_RTIO_EN_BASE_ON) >> HSI2x.PE_CH_PWR_DN2_RTIO_EN_BASE_ON_OFFSET
        FIELD_RTIO_DA_FO_MD_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON) >> HSI2x.PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_OFFSET
        FIELD_RTIO_DA_ASYNC_MD_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON) >> HSI2x.PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_OFFSET
        FIELD_RTIO_DA_SYNC_MD_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON) >> HSI2x.PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_OFFSET
        FIELD_RTIO_DA_BASE_ON = (PE_CH_PWR_DN2 & HSI2x.PE_CH_PWR_DN2_RTIO_DA_BASE_ON) >> HSI2x.PE_CH_PWR_DN2_RTIO_DA_BASE_ON_OFFSET

        return ['%10s%13s%13s%20s%19s%16s%17s%20s%19s%16s' % (ltoa(FIELD_FD_FEA_SG)[-1:],ltoa(FIELD_EN_FD_FEA_ON)[-1:],ltoa(FIELD_DA_FD_FEA_ON)[-1:],ltoa(FIELD_RTIO_EN_ASYNC_MD_ON)[-1:],ltoa(FIELD_RTIO_EN_SYNC_MD_ON)[-1:],ltoa(FIELD_RTIO_EN_BASE_ON)[-1:],ltoa(FIELD_RTIO_DA_FO_MD_ON)[-1:],ltoa(FIELD_RTIO_DA_ASYNC_MD_ON)[-1:],ltoa(FIELD_RTIO_DA_SYNC_MD_ON)[-1:],ltoa(FIELD_RTIO_DA_BASE_ON)[-1:])]

################################################################################
#
class PE_CH_PWR_DN3:

    @staticmethod
    def description():
        return ['%13s%18s%18s%13s%10s' % ('CA_FD_FEA_ON', 'RTIO_COMP_PH_2_ON', 'RTIO_COMP_BASE_ON', 'DIFF_COMP_ON', 'COMP_A_ON'),'%13s%18s%18s%13s%10s' % ('------------', '-----------------', '-----------------', '------------', '---------')]

    @staticmethod
    def decode(PE_CH_PWR_DN3):

        FIELD_CA_FD_FEA_ON = (PE_CH_PWR_DN3 & HSI2x.PE_CH_PWR_DN3_CA_FD_FEA_ON) >> HSI2x.PE_CH_PWR_DN3_CA_FD_FEA_ON_OFFSET
        FIELD_RTIO_COMP_PH_2_ON = (PE_CH_PWR_DN3 & HSI2x.PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON) >> HSI2x.PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_OFFSET
        FIELD_RTIO_COMP_BASE_ON = (PE_CH_PWR_DN3 & HSI2x.PE_CH_PWR_DN3_RTIO_COMP_BASE_ON) >> HSI2x.PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_OFFSET
        FIELD_DIFF_COMP_ON = (PE_CH_PWR_DN3 & HSI2x.PE_CH_PWR_DN3_DIFF_COMP_ON) >> HSI2x.PE_CH_PWR_DN3_DIFF_COMP_ON_OFFSET
        FIELD_COMP_A_ON = (PE_CH_PWR_DN3 & HSI2x.PE_CH_PWR_DN3_COMP_A_ON) >> HSI2x.PE_CH_PWR_DN3_COMP_A_ON_OFFSET

        return ['%13s%18s%18s%13s%10s' % (ltoa(FIELD_CA_FD_FEA_ON)[-1:],ltoa(FIELD_RTIO_COMP_PH_2_ON)[-1:],ltoa(FIELD_RTIO_COMP_BASE_ON)[-1:],ltoa(FIELD_DIFF_COMP_ON)[-1:],ltoa(FIELD_COMP_A_ON)[-1:])]

################################################################################
#
class PE_CH_RAF_CTL:

    @staticmethod
    def description():
        return ['%6s%7s%6s%8s%11s%11s%11s%7s%7s%8s%10s' % ('SP_OT', 'SEL_OT', 'OT_EN', 'SEL_ICL', 'ICL_FLG_EN', 'EXT_ALM_EN', 'INT_ALM_EN', 'SP_FLG', 'OT_RST', 'ICL_RST', 'SP_CH_RST'),'%6s%7s%6s%8s%11s%11s%11s%7s%7s%8s%10s' % ('-----', '------', '-----', '-------', '----------', '----------', '----------', '------', '------', '-------', '---------')]

    @staticmethod
    def decode(PE_CH_RAF_CTL):

        FIELD_SP_OT = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_SP_OT) >> HSI2x.PE_CH_RAF_CTL_SP_OT_OFFSET
        FIELD_SEL_OT = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_SEL_OT) >> HSI2x.PE_CH_RAF_CTL_SEL_OT_OFFSET
        FIELD_OT_EN = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_OT_EN) >> HSI2x.PE_CH_RAF_CTL_OT_EN_OFFSET
        FIELD_SEL_ICL = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_SEL_ICL) >> HSI2x.PE_CH_RAF_CTL_SEL_ICL_OFFSET
        FIELD_ICL_FLG_EN = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_ICL_FLG_EN) >> HSI2x.PE_CH_RAF_CTL_ICL_FLG_EN_OFFSET
        FIELD_EXT_ALM_EN = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_EXT_ALM_EN) >> HSI2x.PE_CH_RAF_CTL_EXT_ALM_EN_OFFSET
        FIELD_INT_ALM_EN = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_INT_ALM_EN) >> HSI2x.PE_CH_RAF_CTL_INT_ALM_EN_OFFSET
        FIELD_SP_FLG = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_SP_FLG) >> HSI2x.PE_CH_RAF_CTL_SP_FLG_OFFSET
        FIELD_OT_RST = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_OT_RST) >> HSI2x.PE_CH_RAF_CTL_OT_RST_OFFSET
        FIELD_ICL_RST = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_ICL_RST) >> HSI2x.PE_CH_RAF_CTL_ICL_RST_OFFSET
        FIELD_SP_CH_RST = (PE_CH_RAF_CTL & HSI2x.PE_CH_RAF_CTL_SP_CH_RST) >> HSI2x.PE_CH_RAF_CTL_SP_CH_RST_OFFSET

        return ['%6s%7s%6s%8s%11s%11s%11s%7s%7s%8s%10s' % (ltoa(FIELD_SP_OT)[-1:],ltoa(FIELD_SEL_OT)[-1:],ltoa(FIELD_OT_EN)[-1:],ltoa(FIELD_SEL_ICL)[-1:],ltoa(FIELD_ICL_FLG_EN)[-1:],ltoa(FIELD_EXT_ALM_EN)[-1:],ltoa(FIELD_INT_ALM_EN)[-1:],ltoa(FIELD_SP_FLG)[-1:],ltoa(FIELD_OT_RST)[-1:],ltoa(FIELD_ICL_RST)[-1:],ltoa(FIELD_SP_CH_RST)[-1:])]

################################################################################
#
class PE_FAULT:

    @staticmethod
    def description():
        return ['%8s' % ('AL_FLAG',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PE_FAULT):

        FIELD_AL_FLAG = (PE_FAULT & HSI2x.PE_FAULT_AL_FLAG) >> HSI2x.PE_FAULT_AL_FLAG_OFFSET

        return ['%8s' % (ltoa(FIELD_AL_FLAG)[-1:])]

################################################################################
#
class PLL_STAT:

    @staticmethod
    def description():
        return ['%15s%16s' % ('PLL_CLK100_ERR', 'PLL_CLK100_LOCK'),'%15s%16s' % ('--------------', '---------------')]

    @staticmethod
    def decode(PLL_STAT):

        FIELD_PLL_CLK100_ERR = (PLL_STAT & HSI2x.PLL_STAT_PLL_CLK100_ERR) >> HSI2x.PLL_STAT_PLL_CLK100_ERR_OFFSET
        FIELD_PLL_CLK100_LOCK = (PLL_STAT & HSI2x.PLL_STAT_PLL_CLK100_LOCK) >> HSI2x.PLL_STAT_PLL_CLK100_LOCK_OFFSET

        return ['%15s%16s' % (ltoa(FIELD_PLL_CLK100_ERR)[-1:],ltoa(FIELD_PLL_CLK100_LOCK)[-1:])]

################################################################################
#
class PMU_CAL:

    @staticmethod
    def description():
        return ['%7s' % ('CALDAT',),'%7s' % ('------',)]

    @staticmethod
    def decode(PMU_CAL):

        FIELD_CALDAT = (PMU_CAL & HSI2x.PMU_CAL_CALDAT) >> HSI2x.PMU_CAL_CALDAT_OFFSET

        return ['%7s' % (ltoa(FIELD_CALDAT)[-4:])]

################################################################################
#
class PMU_CAL_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PMU_CAL_P):

        FIELD_ADR = (PMU_CAL_P & HSI2x.PMU_CAL_P_ADR) >> HSI2x.PMU_CAL_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class PMU_CFG:

    @staticmethod
    def description():
        return ['%5s%5s' % ('MVMI', 'FVFI'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(PMU_CFG):

        FIELD_MVMI = (PMU_CFG & HSI2x.PMU_CFG_MVMI) >> HSI2x.PMU_CFG_MVMI_OFFSET
        FIELD_FVFI = (PMU_CFG & HSI2x.PMU_CFG_FVFI) >> HSI2x.PMU_CFG_FVFI_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_MVMI)[-1:],ltoa(FIELD_FVFI)[-1:])]

################################################################################
#
class PMU_FI_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(PMU_FI_COR):

        FIELD_UNF_OVF = (PMU_FI_COR & HSI2x.PMU_FI_COR_UNF_OVF) >> HSI2x.PMU_FI_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_FI_COR & HSI2x.PMU_FI_COR_VAL) >> HSI2x.PMU_FI_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_FI_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PMU_FI_REF):

        FIELD_VAL = (PMU_FI_REF & HSI2x.PMU_FI_REF_VAL) >> HSI2x.PMU_FI_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_FV_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(PMU_FV_COR):

        FIELD_UNF_OVF = (PMU_FV_COR & HSI2x.PMU_FV_COR_UNF_OVF) >> HSI2x.PMU_FV_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_FV_COR & HSI2x.PMU_FV_COR_VAL) >> HSI2x.PMU_FV_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_FV_REF:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PMU_FV_REF):

        FIELD_VAL = (PMU_FV_REF & HSI2x.PMU_FV_REF_VAL) >> HSI2x.PMU_FV_REF_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_IC_COR:

    @staticmethod
    def description():
        return ['%8s%4s' % ('UNF_OVF', 'VAL'),'%8s%4s' % ('-------', '---')]

    @staticmethod
    def decode(PMU_IC_COR):

        FIELD_UNF_OVF = (PMU_IC_COR & HSI2x.PMU_IC_COR_UNF_OVF) >> HSI2x.PMU_IC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_IC_COR & HSI2x.PMU_IC_COR_VAL) >> HSI2x.PMU_IC_COR_VAL_OFFSET

        return ['%8s%4s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PMU_IC_REF:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PMU_IC_REF):

        FIELD_VAL = (PMU_IC_REF & HSI2x.PMU_IC_REF_VAL) >> HSI2x.PMU_IC_REF_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PMU_VC_COR:

    @staticmethod
    def description():
        return ['%8s%5s' % ('UNF_OVF', 'VAL'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(PMU_VC_COR):

        FIELD_UNF_OVF = (PMU_VC_COR & HSI2x.PMU_VC_COR_UNF_OVF) >> HSI2x.PMU_VC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_VC_COR & HSI2x.PMU_VC_COR_VAL) >> HSI2x.PMU_VC_COR_VAL_OFFSET

        return ['%8s%5s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PMU_VC_REF:

    @staticmethod
    def description():
        return ['%4s%4s' % ('VCH', 'VCL'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(PMU_VC_REF):

        FIELD_VCH = (PMU_VC_REF & HSI2x.PMU_VC_REF_VCH) >> HSI2x.PMU_VC_REF_VCH_OFFSET
        FIELD_VCL = (PMU_VC_REF & HSI2x.PMU_VC_REF_VCL) >> HSI2x.PMU_VC_REF_VCL_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_VCH)[-3:],ltoa(FIELD_VCL)[-3:])]

################################################################################
#
class PREV_DUT_CONNECT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(PREV_DUT_CONNECT):

        FIELD_DATA = (PREV_DUT_CONNECT & HSI2x.PREV_DUT_CONNECT_DATA) >> HSI2x.PREV_DUT_CONNECT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class PREV_DUT_CONNECT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(PREV_DUT_CONNECT_P):

        FIELD_ADR = (PREV_DUT_CONNECT_P & HSI2x.PREV_DUT_CONNECT_P_ADR) >> HSI2x.PREV_DUT_CONNECT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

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
class SE_RLY_PWR:

    @staticmethod
    def description():
        return ['%7s%7s' % ('RX_DIS', 'TX_DIS'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(SE_RLY_PWR):

        FIELD_RX_DIS = (SE_RLY_PWR & HSI2x.SE_RLY_PWR_RX_DIS) >> HSI2x.SE_RLY_PWR_RX_DIS_OFFSET
        FIELD_TX_DIS = (SE_RLY_PWR & HSI2x.SE_RLY_PWR_TX_DIS) >> HSI2x.SE_RLY_PWR_TX_DIS_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_RX_DIS)[-1:],ltoa(FIELD_TX_DIS)[-1:])]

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
        return ['%9s%13s%8s%9s%13s%9s%9s%9s%12s%11s%11s%15s%15s%10s%14s%15s%15s' % ('LVL_BUSY', 'SPI_RLY_BUSY', 'AL_FLAG', 'PMU_BERR', 'LVL_RLY_BUSY', 'PMU_BUSY', 'ADC_BUSY', 'DAC_BUSY', 'CM_DAC_BUSY', 'TRIG_ERR_2', 'TRIG_ERR_1', 'TRIG_CSR_ARM_2', 'TRIG_CSR_ARM_1', 'SV_CSR_OF', 'SV_CSR_SV_BSY', 'SV_CSR_DB_RDYB', 'SV_CSR_DB_RDYA'),'%9s%13s%8s%9s%13s%9s%9s%9s%12s%11s%11s%15s%15s%10s%14s%15s%15s' % ('--------', '------------', '-------', '--------', '------------', '--------', '--------', '--------', '-----------', '----------', '----------', '--------------', '--------------', '---------', '-------------', '--------------', '--------------')]

    @staticmethod
    def decode(STATUS):

        FIELD_LVL_BUSY = (STATUS & HSI2x.STATUS_LVL_BUSY) >> HSI2x.STATUS_LVL_BUSY_OFFSET
        FIELD_SPI_RLY_BUSY = (STATUS & HSI2x.STATUS_SPI_RLY_BUSY) >> HSI2x.STATUS_SPI_RLY_BUSY_OFFSET
        FIELD_AL_FLAG = (STATUS & HSI2x.STATUS_AL_FLAG) >> HSI2x.STATUS_AL_FLAG_OFFSET
        FIELD_PMU_BERR = (STATUS & HSI2x.STATUS_PMU_BERR) >> HSI2x.STATUS_PMU_BERR_OFFSET
        FIELD_LVL_RLY_BUSY = (STATUS & HSI2x.STATUS_LVL_RLY_BUSY) >> HSI2x.STATUS_LVL_RLY_BUSY_OFFSET
        FIELD_PMU_BUSY = (STATUS & HSI2x.STATUS_PMU_BUSY) >> HSI2x.STATUS_PMU_BUSY_OFFSET
        FIELD_ADC_BUSY = (STATUS & HSI2x.STATUS_ADC_BUSY) >> HSI2x.STATUS_ADC_BUSY_OFFSET
        FIELD_DAC_BUSY = (STATUS & HSI2x.STATUS_DAC_BUSY) >> HSI2x.STATUS_DAC_BUSY_OFFSET
        FIELD_CM_DAC_BUSY = (STATUS & HSI2x.STATUS_CM_DAC_BUSY) >> HSI2x.STATUS_CM_DAC_BUSY_OFFSET
        FIELD_TRIG_ERR_2 = (STATUS & HSI2x.STATUS_TRIG_ERR_2) >> HSI2x.STATUS_TRIG_ERR_2_OFFSET
        FIELD_TRIG_ERR_1 = (STATUS & HSI2x.STATUS_TRIG_ERR_1) >> HSI2x.STATUS_TRIG_ERR_1_OFFSET
        FIELD_TRIG_CSR_ARM_2 = (STATUS & HSI2x.STATUS_TRIG_CSR_ARM_2) >> HSI2x.STATUS_TRIG_CSR_ARM_2_OFFSET
        FIELD_TRIG_CSR_ARM_1 = (STATUS & HSI2x.STATUS_TRIG_CSR_ARM_1) >> HSI2x.STATUS_TRIG_CSR_ARM_1_OFFSET
        FIELD_SV_CSR_OF = (STATUS & HSI2x.STATUS_SV_CSR_OF) >> HSI2x.STATUS_SV_CSR_OF_OFFSET
        FIELD_SV_CSR_SV_BSY = (STATUS & HSI2x.STATUS_SV_CSR_SV_BSY) >> HSI2x.STATUS_SV_CSR_SV_BSY_OFFSET
        FIELD_SV_CSR_DB_RDYB = (STATUS & HSI2x.STATUS_SV_CSR_DB_RDYB) >> HSI2x.STATUS_SV_CSR_DB_RDYB_OFFSET
        FIELD_SV_CSR_DB_RDYA = (STATUS & HSI2x.STATUS_SV_CSR_DB_RDYA) >> HSI2x.STATUS_SV_CSR_DB_RDYA_OFFSET

        return ['%9s%13s%8s%9s%13s%9s%9s%9s%12s%11s%11s%15s%15s%10s%14s%15s%15s' % (ltoa(FIELD_LVL_BUSY)[-1:],ltoa(FIELD_SPI_RLY_BUSY)[-1:],ltoa(FIELD_AL_FLAG)[-1:],ltoa(FIELD_PMU_BERR)[-1:],ltoa(FIELD_LVL_RLY_BUSY)[-1:],ltoa(FIELD_PMU_BUSY)[-1:],ltoa(FIELD_ADC_BUSY)[-1:],ltoa(FIELD_DAC_BUSY)[-1:],ltoa(FIELD_CM_DAC_BUSY)[-1:],ltoa(FIELD_TRIG_ERR_2)[-1:],ltoa(FIELD_TRIG_ERR_1)[-1:],ltoa(FIELD_TRIG_CSR_ARM_2)[-1:],ltoa(FIELD_TRIG_CSR_ARM_1)[-1:],ltoa(FIELD_SV_CSR_OF)[-1:],ltoa(FIELD_SV_CSR_SV_BSY)[-1:],ltoa(FIELD_SV_CSR_DB_RDYB)[-1:],ltoa(FIELD_SV_CSR_DB_RDYA)[-1:])]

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
class SV_CSR:

    @staticmethod
    def description():
        return ['%4s%4s%8s%7s%8s%8s' % ('RST', 'OF', 'SPI_SEL', 'SV_BSY', 'DB_RDYB', 'DB_RDYA'),'%4s%4s%8s%7s%8s%8s' % ('---', '---', '-------', '------', '-------', '-------')]

    @staticmethod
    def decode(SV_CSR):

        FIELD_RST = (SV_CSR & HSI2x.SV_CSR_RST) >> HSI2x.SV_CSR_RST_OFFSET
        FIELD_OF = (SV_CSR & HSI2x.SV_CSR_OF) >> HSI2x.SV_CSR_OF_OFFSET
        FIELD_SPI_SEL = (SV_CSR & HSI2x.SV_CSR_SPI_SEL) >> HSI2x.SV_CSR_SPI_SEL_OFFSET
        FIELD_SV_BSY = (SV_CSR & HSI2x.SV_CSR_SV_BSY) >> HSI2x.SV_CSR_SV_BSY_OFFSET
        FIELD_DB_RDYB = (SV_CSR & HSI2x.SV_CSR_DB_RDYB) >> HSI2x.SV_CSR_DB_RDYB_OFFSET
        FIELD_DB_RDYA = (SV_CSR & HSI2x.SV_CSR_DB_RDYA) >> HSI2x.SV_CSR_DB_RDYA_OFFSET

        return ['%4s%4s%8s%7s%8s%8s' % (ltoa(FIELD_RST)[-1:],ltoa(FIELD_OF)[-1:],ltoa(FIELD_SPI_SEL)[-1:],ltoa(FIELD_SV_BSY)[-1:],ltoa(FIELD_DB_RDYB)[-1:],ltoa(FIELD_DB_RDYA)[-1:])]

################################################################################
#
class SV_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SV_DAT):

        FIELD_DAT = (SV_DAT & HSI2x.SV_DAT_DAT) >> HSI2x.SV_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class SV_DAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(SV_DAT_P):

        FIELD_PTR = (SV_DAT_P & HSI2x.SV_DAT_P_PTR) >> HSI2x.SV_DAT_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-3:])]

################################################################################
#
class SV_PTI_CNT:

    @staticmethod
    def description():
        return ['%4s%5s' % ('EN', 'VAL'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(SV_PTI_CNT):

        FIELD_EN = (SV_PTI_CNT & HSI2x.SV_PTI_CNT_EN) >> HSI2x.SV_PTI_CNT_EN_OFFSET
        FIELD_VAL = (SV_PTI_CNT & HSI2x.SV_PTI_CNT_VAL) >> HSI2x.SV_PTI_CNT_VAL_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SV_PTI_P:

    @staticmethod
    def description():
        return ['%4s' % ('PTR',),'%4s' % ('---',)]

    @staticmethod
    def decode(SV_PTI_P):

        FIELD_PTR = (SV_PTI_P & HSI2x.SV_PTI_P_PTR) >> HSI2x.SV_PTI_P_PTR_OFFSET

        return ['%4s' % (ltoa(FIELD_PTR)[-3:])]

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
class TRIG_CSR:

    @staticmethod
    def description():
        return ['%8s%8s%11s%11s%12s%12s%10s%10s%6s%6s%11s%11s%9s%9s' % ('EV_RB_2', 'EV_RB_1', 'TRIG_ERR_2', 'TRIG_ERR_1', 'HWTRIG_EN_2', 'HWTRIG_EN_1', 'SW_TRIG_2', 'SW_TRIG_1', 'ARM_2', 'ARM_1', 'TRIG_SEL_2', 'TRIG_SEL_1', 'EV_SEL_2', 'EV_SEL_1'),'%8s%8s%11s%11s%12s%12s%10s%10s%6s%6s%11s%11s%9s%9s' % ('-------', '-------', '----------', '----------', '-----------', '-----------', '---------', '---------', '-----', '-----', '----------', '----------', '--------', '--------')]

    @staticmethod
    def decode(TRIG_CSR):

        FIELD_EV_RB_2 = (TRIG_CSR & HSI2x.TRIG_CSR_EV_RB_2) >> HSI2x.TRIG_CSR_EV_RB_2_OFFSET
        FIELD_EV_RB_1 = (TRIG_CSR & HSI2x.TRIG_CSR_EV_RB_1) >> HSI2x.TRIG_CSR_EV_RB_1_OFFSET
        FIELD_TRIG_ERR_2 = (TRIG_CSR & HSI2x.TRIG_CSR_TRIG_ERR_2) >> HSI2x.TRIG_CSR_TRIG_ERR_2_OFFSET
        FIELD_TRIG_ERR_1 = (TRIG_CSR & HSI2x.TRIG_CSR_TRIG_ERR_1) >> HSI2x.TRIG_CSR_TRIG_ERR_1_OFFSET
        FIELD_HWTRIG_EN_2 = (TRIG_CSR & HSI2x.TRIG_CSR_HWTRIG_EN_2) >> HSI2x.TRIG_CSR_HWTRIG_EN_2_OFFSET
        FIELD_HWTRIG_EN_1 = (TRIG_CSR & HSI2x.TRIG_CSR_HWTRIG_EN_1) >> HSI2x.TRIG_CSR_HWTRIG_EN_1_OFFSET
        FIELD_SW_TRIG_2 = (TRIG_CSR & HSI2x.TRIG_CSR_SW_TRIG_2) >> HSI2x.TRIG_CSR_SW_TRIG_2_OFFSET
        FIELD_SW_TRIG_1 = (TRIG_CSR & HSI2x.TRIG_CSR_SW_TRIG_1) >> HSI2x.TRIG_CSR_SW_TRIG_1_OFFSET
        FIELD_ARM_2 = (TRIG_CSR & HSI2x.TRIG_CSR_ARM_2) >> HSI2x.TRIG_CSR_ARM_2_OFFSET
        FIELD_ARM_1 = (TRIG_CSR & HSI2x.TRIG_CSR_ARM_1) >> HSI2x.TRIG_CSR_ARM_1_OFFSET
        FIELD_TRIG_SEL_2 = (TRIG_CSR & HSI2x.TRIG_CSR_TRIG_SEL_2) >> HSI2x.TRIG_CSR_TRIG_SEL_2_OFFSET
        FIELD_TRIG_SEL_1 = (TRIG_CSR & HSI2x.TRIG_CSR_TRIG_SEL_1) >> HSI2x.TRIG_CSR_TRIG_SEL_1_OFFSET
        FIELD_EV_SEL_2 = (TRIG_CSR & HSI2x.TRIG_CSR_EV_SEL_2) >> HSI2x.TRIG_CSR_EV_SEL_2_OFFSET
        FIELD_EV_SEL_1 = (TRIG_CSR & HSI2x.TRIG_CSR_EV_SEL_1) >> HSI2x.TRIG_CSR_EV_SEL_1_OFFSET

        return ['%8s%8s%11s%11s%12s%12s%10s%10s%6s%6s%11s%11s%9s%9s' % (ltoa(FIELD_EV_RB_2)[-1:],ltoa(FIELD_EV_RB_1)[-1:],ltoa(FIELD_TRIG_ERR_2)[-1:],ltoa(FIELD_TRIG_ERR_1)[-1:],ltoa(FIELD_HWTRIG_EN_2)[-1:],ltoa(FIELD_HWTRIG_EN_1)[-1:],ltoa(FIELD_SW_TRIG_2)[-1:],ltoa(FIELD_SW_TRIG_1)[-1:],ltoa(FIELD_ARM_2)[-1:],ltoa(FIELD_ARM_1)[-1:],ltoa(FIELD_TRIG_SEL_2)[-1:],ltoa(FIELD_TRIG_SEL_1)[-1:],ltoa(FIELD_EV_SEL_2)[-1:],ltoa(FIELD_EV_SEL_1)[-1:])]

################################################################################
#
class TRIG_DLY_1:

    @staticmethod
    def description():
        return ['%7s' % ('DVAL_1',),'%7s' % ('------',)]

    @staticmethod
    def decode(TRIG_DLY_1):

        FIELD_DVAL_1 = (TRIG_DLY_1 & HSI2x.TRIG_DLY_1_DVAL_1) >> HSI2x.TRIG_DLY_1_DVAL_1_OFFSET

        return ['%7s' % (ltoa(FIELD_DVAL_1)[-4:])]

################################################################################
#
class TRIG_DLY_2:

    @staticmethod
    def description():
        return ['%7s' % ('DVAL_2',),'%7s' % ('------',)]

    @staticmethod
    def decode(TRIG_DLY_2):

        FIELD_DVAL_2 = (TRIG_DLY_2 & HSI2x.TRIG_DLY_2_DVAL_2) >> HSI2x.TRIG_DLY_2_DVAL_2_OFFSET

        return ['%7s' % (ltoa(FIELD_DVAL_2)[-4:])]

#################################################################################
registry['decoders']['generic']['ADC_ACCUM']             = ADC_ACCUM.description, ADC_ACCUM.decode
registry['decoders']['generic']['ADC_CAL']               = ADC_CAL.description, ADC_CAL.decode
registry['decoders']['generic']['ADC_CAL_MODE']          = ADC_CAL_MODE.description, ADC_CAL_MODE.decode
registry['decoders']['generic']['ADC_CAL_P']             = ADC_CAL_P.description, ADC_CAL_P.decode
registry['decoders']['generic']['ADC_CSR']               = ADC_CSR.description, ADC_CSR.decode
registry['decoders']['generic']['ADC_MEAS']              = ADC_MEAS.description, ADC_MEAS.decode
registry['decoders']['generic']['ADC_MEAS_P']            = ADC_MEAS_P.description, ADC_MEAS_P.decode
registry['decoders']['generic']['ADC_MEAS_STIME']        = ADC_MEAS_STIME.description, ADC_MEAS_STIME.decode
registry['decoders']['generic']['CAL_RLY_0_STIME']       = CAL_RLY_0_STIME.description, CAL_RLY_0_STIME.decode
registry['decoders']['generic']['CAL_RLY_1_STIME']       = CAL_RLY_1_STIME.description, CAL_RLY_1_STIME.decode
registry['decoders']['generic']['CAL_RLY_CAL_0']         = CAL_RLY_CAL_0.description, CAL_RLY_CAL_0.decode
registry['decoders']['generic']['CAL_RLY_CAL_0_PREV']    = CAL_RLY_CAL_0_PREV.description, CAL_RLY_CAL_0_PREV.decode
registry['decoders']['generic']['CAL_RLY_CAL_1A']        = CAL_RLY_CAL_1A.description, CAL_RLY_CAL_1A.decode
registry['decoders']['generic']['CAL_RLY_CAL_1B']        = CAL_RLY_CAL_1B.description, CAL_RLY_CAL_1B.decode
registry['decoders']['generic']['CAL_RLY_CAL_1_PREV']    = CAL_RLY_CAL_1_PREV.description, CAL_RLY_CAL_1_PREV.decode
registry['decoders']['generic']['CAL_RLY_CTL']           = CAL_RLY_CTL.description, CAL_RLY_CTL.decode
registry['decoders']['generic']['CM_DAC_COR']            = CM_DAC_COR.description, CM_DAC_COR.decode
registry['decoders']['generic']['CM_DAC_CSR']            = CM_DAC_CSR.description, CM_DAC_CSR.decode
registry['decoders']['generic']['CM_DAC_NOM']            = CM_DAC_NOM.description, CM_DAC_NOM.decode
registry['decoders']['generic']['CM_DAC_REF']            = CM_DAC_REF.description, CM_DAC_REF.decode
registry['decoders']['generic']['CM_DAC_STIME']          = CM_DAC_STIME.description, CM_DAC_STIME.decode
registry['decoders']['generic']['CM_VCAL_GAIN']          = CM_VCAL_GAIN.description, CM_VCAL_GAIN.decode
registry['decoders']['generic']['CM_VCAL_OFFSET']        = CM_VCAL_OFFSET.description, CM_VCAL_OFFSET.decode
registry['decoders']['generic']['DAC_F0_OVERLAP']        = DAC_F0_OVERLAP.description, DAC_F0_OVERLAP.decode
registry['decoders']['generic']['DAC_F1_OVERLAP']        = DAC_F1_OVERLAP.description, DAC_F1_OVERLAP.decode
registry['decoders']['generic']['DAC_F2_OVERLAP']        = DAC_F2_OVERLAP.description, DAC_F2_OVERLAP.decode
registry['decoders']['generic']['DBG_CM_DAC_RD']         = DBG_CM_DAC_RD.description, DBG_CM_DAC_RD.decode
registry['decoders']['generic']['DBG_CM_DAC_WR']         = DBG_CM_DAC_WR.description, DBG_CM_DAC_WR.decode
registry['decoders']['generic']['DBG_DUT_CONNECT']       = DBG_DUT_CONNECT.description, DBG_DUT_CONNECT.decode
registry['decoders']['generic']['DBG_PE_SPI_CMD']        = DBG_PE_SPI_CMD.description, DBG_PE_SPI_CMD.decode
registry['decoders']['generic']['DBG_PE_SPI_DATA']       = DBG_PE_SPI_DATA.description, DBG_PE_SPI_DATA.decode
registry['decoders']['generic']['DMA_CPUL']              = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']              = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']               = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DSQ_BASE']              = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']               = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']              = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']               = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']             = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']             = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']           = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']              = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['DUT_CONNECT']           = DUT_CONNECT.description, DUT_CONNECT.decode
registry['decoders']['generic']['DUT_CONNECT_STIME']     = DUT_CONNECT_STIME.description, DUT_CONNECT_STIME.decode
registry['decoders']['generic']['DUT_SAFE_STIME']        = DUT_SAFE_STIME.description, DUT_SAFE_STIME.decode
registry['decoders']['generic']['EVDSQ']                 = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVGEN']                 = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']                 = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']                = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']                = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['FPGA_DIAG']             = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']              = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['GPIO']                  = GPIO.description, GPIO.decode
registry['decoders']['generic']['I2C_CSR']               = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']                = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']                = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['ILA_CSR']               = ILA_CSR.description, ILA_CSR.decode
registry['decoders']['generic']['ILA_DAT']               = ILA_DAT.description, ILA_DAT.decode
registry['decoders']['generic']['ILA_DAT_P']             = ILA_DAT_P.description, ILA_DAT_P.decode
registry['decoders']['generic']['ILA_TRG_HO']            = ILA_TRG_HO.description, ILA_TRG_HO.decode
registry['decoders']['generic']['ILA_TRG_LOC']           = ILA_TRG_LOC.description, ILA_TRG_LOC.decode
registry['decoders']['generic']['ILA_TRG_MSK']           = ILA_TRG_MSK.description, ILA_TRG_MSK.decode
registry['decoders']['generic']['ILA_TRG_VAL']           = ILA_TRG_VAL.description, ILA_TRG_VAL.decode
registry['decoders']['generic']['JTAG_CSR']              = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']              = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']              = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']               = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['LVL_STATUS']            = LVL_STATUS.description, LVL_STATUS.decode
registry['decoders']['generic']['PE_CEN_CHIP_ID']        = PE_CEN_CHIP_ID.description, PE_CEN_CHIP_ID.decode
registry['decoders']['generic']['PE_CEN_INT_ALARM']      = PE_CEN_INT_ALARM.description, PE_CEN_INT_ALARM.decode
registry['decoders']['generic']['PE_CEN_MON_CTL']        = PE_CEN_MON_CTL.description, PE_CEN_MON_CTL.decode
registry['decoders']['generic']['PE_CEN_PWR_CTL']        = PE_CEN_PWR_CTL.description, PE_CEN_PWR_CTL.decode
registry['decoders']['generic']['PE_CEN_PWR_DN1']        = PE_CEN_PWR_DN1.description, PE_CEN_PWR_DN1.decode
registry['decoders']['generic']['PE_CH_ANALOG_CTL']      = PE_CH_ANALOG_CTL.description, PE_CH_ANALOG_CTL.decode
registry['decoders']['generic']['PE_CH_DA_PATH_CTL']     = PE_CH_DA_PATH_CTL.description, PE_CH_DA_PATH_CTL.decode
registry['decoders']['generic']['PE_CH_DIAG']            = PE_CH_DIAG.description, PE_CH_DIAG.decode
registry['decoders']['generic']['PE_CH_EN_PATH_CTL']     = PE_CH_EN_PATH_CTL.description, PE_CH_EN_PATH_CTL.decode
registry['decoders']['generic']['PE_CH_FLG_STAT']        = PE_CH_FLG_STAT.description, PE_CH_FLG_STAT.decode
registry['decoders']['generic']['PE_CH_ICLAMP_DPC_CTL']  = PE_CH_ICLAMP_DPC_CTL.description, PE_CH_ICLAMP_DPC_CTL.decode
registry['decoders']['generic']['PE_CH_LVL_SEL_PMU_CTL'] = PE_CH_LVL_SEL_PMU_CTL.description, PE_CH_LVL_SEL_PMU_CTL.decode
registry['decoders']['generic']['PE_CH_MON_CTL']         = PE_CH_MON_CTL.description, PE_CH_MON_CTL.decode
registry['decoders']['generic']['PE_CH_PMU_CTL']         = PE_CH_PMU_CTL.description, PE_CH_PMU_CTL.decode
registry['decoders']['generic']['PE_CH_PWR_DN1']         = PE_CH_PWR_DN1.description, PE_CH_PWR_DN1.decode
registry['decoders']['generic']['PE_CH_PWR_DN2']         = PE_CH_PWR_DN2.description, PE_CH_PWR_DN2.decode
registry['decoders']['generic']['PE_CH_PWR_DN3']         = PE_CH_PWR_DN3.description, PE_CH_PWR_DN3.decode
registry['decoders']['generic']['PE_CH_RAF_CTL']         = PE_CH_RAF_CTL.description, PE_CH_RAF_CTL.decode
registry['decoders']['generic']['PE_FAULT']              = PE_FAULT.description, PE_FAULT.decode
registry['decoders']['generic']['PLL_STAT']              = PLL_STAT.description, PLL_STAT.decode
registry['decoders']['generic']['PMU_CAL']               = PMU_CAL.description, PMU_CAL.decode
registry['decoders']['generic']['PMU_CAL_P']             = PMU_CAL_P.description, PMU_CAL_P.decode
registry['decoders']['generic']['PMU_CFG']               = PMU_CFG.description, PMU_CFG.decode
registry['decoders']['generic']['PMU_FI_COR']            = PMU_FI_COR.description, PMU_FI_COR.decode
registry['decoders']['generic']['PMU_FI_REF']            = PMU_FI_REF.description, PMU_FI_REF.decode
registry['decoders']['generic']['PMU_FV_COR']            = PMU_FV_COR.description, PMU_FV_COR.decode
registry['decoders']['generic']['PMU_FV_REF']            = PMU_FV_REF.description, PMU_FV_REF.decode
registry['decoders']['generic']['PMU_IC_COR']            = PMU_IC_COR.description, PMU_IC_COR.decode
registry['decoders']['generic']['PMU_IC_REF']            = PMU_IC_REF.description, PMU_IC_REF.decode
registry['decoders']['generic']['PMU_VC_COR']            = PMU_VC_COR.description, PMU_VC_COR.decode
registry['decoders']['generic']['PMU_VC_REF']            = PMU_VC_REF.description, PMU_VC_REF.decode
registry['decoders']['generic']['PREV_DUT_CONNECT']      = PREV_DUT_CONNECT.description, PREV_DUT_CONNECT.decode
registry['decoders']['generic']['PREV_DUT_CONNECT_P']    = PREV_DUT_CONNECT_P.description, PREV_DUT_CONNECT_P.decode
registry['decoders']['generic']['RSRC_MSK']              = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']            = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['SBUS_CTL']              = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']             = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']            = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']             = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG_DIAG']              = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']              = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']             = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']             = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']             = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SE_RLY_PWR']            = SE_RLY_PWR.description, SE_RLY_PWR.decode
registry['decoders']['generic']['SPI_CSR']               = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']                = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']            = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']                = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['STATUS']                = STATUS.description, STATUS.decode
registry['decoders']['generic']['STP_CSR']               = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']             = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']           = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['SV_CSR']                = SV_CSR.description, SV_CSR.decode
registry['decoders']['generic']['SV_DAT']                = SV_DAT.description, SV_DAT.decode
registry['decoders']['generic']['SV_DAT_P']              = SV_DAT_P.description, SV_DAT_P.decode
registry['decoders']['generic']['SV_PTI_CNT']            = SV_PTI_CNT.description, SV_PTI_CNT.decode
registry['decoders']['generic']['SV_PTI_P']              = SV_PTI_P.description, SV_PTI_P.decode
registry['decoders']['generic']['TAGDELAY']              = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TRIG_CSR']              = TRIG_CSR.description, TRIG_CSR.decode
registry['decoders']['generic']['TRIG_DLY_1']            = TRIG_DLY_1.description, TRIG_DLY_1.decode
registry['decoders']['generic']['TRIG_DLY_2']            = TRIG_DLY_2.description, TRIG_DLY_2.decode
