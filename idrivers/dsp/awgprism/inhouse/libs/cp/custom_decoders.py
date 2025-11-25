#!/usr/bin/python3
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa, feng, scale

################################################################################
#
class DIG_DAC_STIME:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.DIG_DAC_STIME_VAL_LSB, '{0:8.4f}', 'S'))
        return ['%4s%13s%16s' % ('VAL', 'Time', feng_lsb),'%5s%13s' % ('---', '------------')]

    @staticmethod
    def decode(DIG_DAC_STIME):

        FIELD_VAL = (DIG_DAC_STIME & PRISM.DIG_DAC_STIME_VAL) >> PRISM.DIG_DAC_STIME_VAL_OFFSET
        stime = scale(FIELD_VAL, a0 = 0, a1 = PRISM.DIG_DAC_STIME_VAL_LSB, q = 13)

        return ['%4s%13s' % (ltoa(FIELD_VAL)[-3:], feng(stime, '{0:8.4f}', 'S'))]

registry['decoders']['custom']['DIG_DAC_STIME']         = DIG_DAC_STIME.description, DIG_DAC_STIME.decode

################################################################################
#
class DIG_VCM_DAC_COR:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.DIG_VCM_DAC_COR_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%8s%8s%8s%8s%5s%13s%16s' % ('UNF_OVF', 'COR_DIS', 'CAL_REF', 'CAL_RNG', 'VAL', 'Voltage', feng_lsb),'%8s%8s%8s%8s%5s%13s' % ('-------', '-------', '-------', '-------', '----', '------------')]

    @staticmethod
    def decode(DIG_VCM_DAC_COR):

        FIELD_UNF_OVF = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_UNF_OVF) >> PRISM.DIG_VCM_DAC_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_COR_DIS) >> PRISM.DIG_VCM_DAC_COR_COR_DIS_OFFSET
        FIELD_CAL_REF = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_CAL_REF) >> PRISM.DIG_VCM_DAC_COR_CAL_REF_OFFSET
        FIELD_CAL_RNG = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_CAL_RNG) >> PRISM.DIG_VCM_DAC_COR_CAL_RNG_OFFSET
        FIELD_VAL = (DIG_VCM_DAC_COR & PRISM.DIG_VCM_DAC_COR_VAL) >> PRISM.DIG_VCM_DAC_COR_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.DIG_VCM_DAC_COR_VAL_LSB, q = 16)

        return ['%8s%8s%8s%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_REF)[-1:],ltoa(FIELD_CAL_RNG)[-2:],ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['DIG_VCM_DAC_COR']       = DIG_VCM_DAC_COR.description, DIG_VCM_DAC_COR.decode

################################################################################
#
class DIG_VCM_DAC_REF1:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.DIG_VCM_DAC_REF1_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%5s%13s%16s' % ('VAL', 'Voltage', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(DIG_VCM_DAC_REF1):

        FIELD_VAL = (DIG_VCM_DAC_REF1 & PRISM.DIG_VCM_DAC_REF1_VAL) >> PRISM.DIG_VCM_DAC_REF1_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.DIG_VCM_DAC_REF1_VAL_LSB, q = PRISM.DIG_VCM_DAC_REF1_VAL_SIGN)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['DIG_VCM_DAC_REF1']      = DIG_VCM_DAC_REF1.description, DIG_VCM_DAC_REF1.decode

################################################################################
#
class DIG_VCM_DAC_REF2:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.DIG_VCM_DAC_REF2_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%5s%13s%16s' % ('VAL', 'Voltage', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(DIG_VCM_DAC_REF2):

        FIELD_VAL = (DIG_VCM_DAC_REF2 & PRISM.DIG_VCM_DAC_REF2_VAL) >> PRISM.DIG_VCM_DAC_REF2_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.DIG_VCM_DAC_REF2_VAL_LSB, q = PRISM.DIG_VCM_DAC_REF2_VAL_SIGN)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['DIG_VCM_DAC_REF2']      = DIG_VCM_DAC_REF2.description, DIG_VCM_DAC_REF2.decode

################################################################################
#
class REL_1_STIME:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.REL_1_STIME_VAL_LSB, '{0:8.4f}', 'S'))
        return ['%5s%13s%16s' % ('VAL', 'Time', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(REL_1_STIME):

        FIELD_VAL = (REL_1_STIME & PRISM.REL_1_STIME_VAL) >> PRISM.REL_1_STIME_VAL_OFFSET
        stime = scale(FIELD_VAL, a0 = 0, a1 = PRISM.REL_1_STIME_VAL_LSB, q = 16)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(stime, '{0:8.4f}', 'S'))]

registry['decoders']['custom']['REL_1_STIME']           = REL_1_STIME.description, REL_1_STIME.decode

################################################################################
#
class REL_2_STIME:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.REL_2_STIME_VAL_LSB, '{0:8.4f}', 'S'))
        return ['%5s%13s%16s' % ('VAL', 'Time', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(REL_2_STIME):

        FIELD_VAL = (REL_2_STIME & PRISM.REL_2_STIME_VAL) >> PRISM.REL_2_STIME_VAL_OFFSET
        stime = scale(FIELD_VAL, a0 = 0, a1 = PRISM.REL_2_STIME_VAL_LSB, q = 16)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(stime, '{0:8.4f}', 'S'))]

registry['decoders']['custom']['REL_2_STIME']           = REL_2_STIME.description, REL_2_STIME.decode

################################################################################
#
class SRC_DAC_STIME:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SRC_DAC_STIME_VAL_LSB, '{0:8.4f}', 'S'))
        return ['%4s%13s%16s' % ('VAL', 'Time', feng_lsb),'%5s%13s' % ('---', '------------')]

    @staticmethod
    def decode(SRC_DAC_STIME):

        FIELD_VAL = (SRC_DAC_STIME & PRISM.SRC_DAC_STIME_VAL) >> PRISM.SRC_DAC_STIME_VAL_OFFSET
        stime = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SRC_DAC_STIME_VAL_LSB, q = 13)

        return ['%4s%13s' % (ltoa(FIELD_VAL)[-3:], feng(stime, '{0:8.4f}', 'S'))]

registry['decoders']['custom']['SRC_DAC_STIME']         = SRC_DAC_STIME.description, SRC_DAC_STIME.decode

################################################################################
#
class SRC_TONE_ASF_COR:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SRC_TONE_ASF_COR_VAL_LSB, '{0:8.4f}', 'A'))
        return ['%8s%8s%8s%5s%13s%16s' % ('UNF_OVF', 'COR_DIS', 'CAL_RNG', 'VAL', 'Current', feng_lsb),'%8s%8s%8s%5s%13s' % ('-------', '-------', '-------', '----', '------------')]

    @staticmethod
    def decode(SRC_TONE_ASF_COR):

        FIELD_UNF_OVF = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_UNF_OVF) >> PRISM.SRC_TONE_ASF_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_COR_DIS) >> PRISM.SRC_TONE_ASF_COR_COR_DIS_OFFSET
        FIELD_CAL_RNG = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_CAL_RNG) >> PRISM.SRC_TONE_ASF_COR_CAL_RNG_OFFSET
        FIELD_VAL = (SRC_TONE_ASF_COR & PRISM.SRC_TONE_ASF_COR_VAL) >> PRISM.SRC_TONE_ASF_COR_VAL_OFFSET
        current = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SRC_TONE_ASF_COR_VAL_LSB, q = 14)

        return ['%8s%8s%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_RNG)[-1:],ltoa(FIELD_VAL)[-4:], feng(current, '{0:8.4f}', 'A'))]

registry['decoders']['custom']['SRC_TONE_ASF_COR']      = SRC_TONE_ASF_COR.description, SRC_TONE_ASF_COR.decode

################################################################################
#
class SRC_VCM_DAC_COR:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SRC_VCM_DAC_COR_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%8s%8s%8s%8s%5s%13s%16s' % ('UNF_OVF', 'COR_DIS', 'CAL_REF', 'CAL_RNG', 'VAL', 'Voltage', feng_lsb),'%8s%8s%8s%8s%5s%13s' % ('-------', '-------', '-------', '-------', '----', '------------')]

    @staticmethod
    def decode(SRC_VCM_DAC_COR):

        FIELD_UNF_OVF = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_UNF_OVF) >> PRISM.SRC_VCM_DAC_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_COR_DIS) >> PRISM.SRC_VCM_DAC_COR_COR_DIS_OFFSET
        FIELD_CAL_REF = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_CAL_REF) >> PRISM.SRC_VCM_DAC_COR_CAL_REF_OFFSET
        FIELD_CAL_RNG = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_CAL_RNG) >> PRISM.SRC_VCM_DAC_COR_CAL_RNG_OFFSET
        FIELD_VAL = (SRC_VCM_DAC_COR & PRISM.SRC_VCM_DAC_COR_VAL) >> PRISM.SRC_VCM_DAC_COR_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SRC_VCM_DAC_COR_VAL_LSB, q = PRISM.SRC_VCM_DAC_COR_VAL_SIGN)

        return ['%8s%8s%8s%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_REF)[-1:],ltoa(FIELD_CAL_RNG)[-1:],ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['SRC_VCM_DAC_COR']       = SRC_VCM_DAC_COR.description, SRC_VCM_DAC_COR.decode

################################################################################
#
class SRC_VCM_DAC_REF1:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SRC_VCM_DAC_REF1_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%5s%13s%16s' % ('VAL', 'Voltage', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(SRC_VCM_DAC_REF1):

        FIELD_VAL = (SRC_VCM_DAC_REF1 & PRISM.SRC_VCM_DAC_REF1_VAL) >> PRISM.SRC_VCM_DAC_REF1_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SRC_VCM_DAC_REF1_VAL_LSB, q = PRISM.SRC_VCM_DAC_REF1_VAL_SIGN)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['SRC_VCM_DAC_REF1']      = SRC_VCM_DAC_REF1.description, SRC_VCM_DAC_REF1.decode

################################################################################
#
class SRC_VCM_DAC_REF2:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SRC_VCM_DAC_REF2_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%5s%13s%16s' % ('VAL', 'Voltage', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(SRC_VCM_DAC_REF2):

        FIELD_VAL = (SRC_VCM_DAC_REF2 & PRISM.SRC_VCM_DAC_REF2_VAL) >> PRISM.SRC_VCM_DAC_REF2_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SRC_VCM_DAC_REF2_VAL_LSB, q = PRISM.SRC_VCM_DAC_REF2_VAL_SIGN)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['SRC_VCM_DAC_REF2']      = SRC_VCM_DAC_REF2.description, SRC_VCM_DAC_REF2.decode

################################################################################
#
class SRC_VOS_DAC_COR:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SRC_VOS_DAC_COR_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%8s%8s%8s%5s%13s%16s' % ('UNF_OVF', 'COR_DIS', 'CAL_RNG', 'VAL', 'Voltage', feng_lsb),'%8s%8s%8s%5s%13s' % ('-------', '-------', '-------', '----', '------------')]

    @staticmethod
    def decode(SRC_VOS_DAC_COR):

        FIELD_UNF_OVF = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_UNF_OVF) >> PRISM.SRC_VOS_DAC_COR_UNF_OVF_OFFSET
        FIELD_COR_DIS = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_COR_DIS) >> PRISM.SRC_VOS_DAC_COR_COR_DIS_OFFSET
        FIELD_CAL_RNG = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_CAL_RNG) >> PRISM.SRC_VOS_DAC_COR_CAL_RNG_OFFSET
        FIELD_VAL = (SRC_VOS_DAC_COR & PRISM.SRC_VOS_DAC_COR_VAL) >> PRISM.SRC_VOS_DAC_COR_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SRC_VOS_DAC_COR_VAL_LSB, q = PRISM.SRC_VOS_DAC_COR_VAL_SIGN)

        return ['%8s%8s%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_COR_DIS)[-1:],ltoa(FIELD_CAL_RNG)[-1:],ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['SRC_VOS_DAC_COR']       = SRC_VOS_DAC_COR.description, SRC_VOS_DAC_COR.decode

################################################################################
#
class SRC_VOS_DAC_REF:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SRC_VOS_DAC_REF_VAL_LSB, '{0:8.4f}', 'V'))
        return ['%5s%13s%16s' % ('VAL', 'Voltage', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(SRC_VOS_DAC_REF):

        FIELD_VAL = (SRC_VOS_DAC_REF & PRISM.SRC_VOS_DAC_REF_VAL) >> PRISM.SRC_VOS_DAC_REF_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SRC_VOS_DAC_REF_VAL_LSB, q = PRISM.SRC_VOS_DAC_REF_VAL_SIGN)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['SRC_VOS_DAC_REF']       = SRC_VOS_DAC_REF.description, SRC_VOS_DAC_REF.decode

################################################################################
#
class SW_MEM_STIME:

    @staticmethod
    def description():
        feng_lsb = 'Lsb={}'.format(feng(PRISM.SW_MEM_STIME_VAL_LSB, '{0:8.4f}', 'S'))
        return ['%5s%13s%16s' % ('VAL', 'Time', feng_lsb),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(SW_MEM_STIME):

        FIELD_VAL = (SW_MEM_STIME & PRISM.SW_MEM_STIME_VAL) >> PRISM.SW_MEM_STIME_VAL_OFFSET
        stime = scale(FIELD_VAL, a0 = 0, a1 = PRISM.SW_MEM_STIME_VAL_LSB, q = 16)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(stime, '{0:8.4f}', 'S'))]

registry['decoders']['custom']['SW_MEM_STIME']          = SW_MEM_STIME.description, SW_MEM_STIME.decode

################################################################################
#

dict_DUT_CONNECT__DUT_CON_Name = {
    0 : "Disconnect",
    1 : "Disconnect DSP to DUT",
    2 : "Disconnect ALT to DUT",
    3 : "Disconnect LOOPBACK",
    4 : "Disconnect",
    5 : "Disconnect DSP to DUT",
    6 : "Disconnect ALT to DUT",
    7 : "Disconnect LOOPBACK",
    8 : "NOP",
    9 : "Connect DUT to DSP SE",
    10: "Connect DUT to ALT SE",
    11: "Connect LOOPBACK SE",
    12: "NOP",
    13: "Connect DUT to DSP DIFF",
    14: "Connect DUT to ALT DIFF",
    15: "Connect LOOPBACK DIFF",
    }

def DUT_CONNECT__DUT_CON_Name (code):
    try:
        return (dict_DUT_CONNECT__DUT_CON_Name[code])
    except:
        return ("Invalid")

class DUT_CONNECT:

    @staticmethod
    def description():
        return ['%5s%8s%8s %-25s' % ('BUSY', 'UPD_INV', 'DUT_CON', 'Description'),'%5s%8s%8s %-25s' % ('----', '-------', '-------', '-------------------')]

    @staticmethod
    def decode(DUT_CONNECT):

        FIELD_BUSY = (DUT_CONNECT & PRISM.DUT_CONNECT_BUSY) >> PRISM.DUT_CONNECT_BUSY_OFFSET
        FIELD_UPD_INV = (DUT_CONNECT & PRISM.DUT_CONNECT_UPD_INV) >> PRISM.DUT_CONNECT_UPD_INV_OFFSET
        FIELD_DUT_CON = (DUT_CONNECT & PRISM.DUT_CONNECT_DUT_CON) >> PRISM.DUT_CONNECT_DUT_CON_OFFSET
        FIELD_DUT_CON_STR = DUT_CONNECT__DUT_CON_Name(FIELD_DUT_CON)

        return ['%5s%8s%8s %-25s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_DUT_CON)[-1:],FIELD_DUT_CON_STR)]

registry['decoders']['custom']['DUT_CONNECT']          = DUT_CONNECT.description, DUT_CONNECT.decode

################################################################################
#
