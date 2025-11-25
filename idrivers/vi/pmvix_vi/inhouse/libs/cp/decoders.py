#!/usr/bin/python3
# Mon Oct 11 11:06:57 2021
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class AD5560_ALARM_REG:

    @staticmethod
    def description():
        return ['%9s%11s%8s%10s%9s%11s%8s%10s%9s%11s' % ('L_TMPALM', 'DIS_TMPALM', 'L_OSALM', 'DIS_OSALM', 'L_DUTALM', 'DIS_DUTALM', 'L_CLALM', 'DIS_CLALM', 'L_GRDALM', 'DIS_GRDALM'),'%9s%11s%8s%10s%9s%11s%8s%10s%9s%11s' % ('--------', '----------', '-------', '---------', '--------', '----------', '-------', '---------', '--------', '----------')]

    @staticmethod
    def decode(AD5560_ALARM_REG):

        FIELD_L_TMPALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_L_TMPALM) >> HAWK.AD5560_ALARM_REG_L_TMPALM_OFFSET
        FIELD_DIS_TMPALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_DIS_TMPALM) >> HAWK.AD5560_ALARM_REG_DIS_TMPALM_OFFSET
        FIELD_L_OSALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_L_OSALM) >> HAWK.AD5560_ALARM_REG_L_OSALM_OFFSET
        FIELD_DIS_OSALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_DIS_OSALM) >> HAWK.AD5560_ALARM_REG_DIS_OSALM_OFFSET
        FIELD_L_DUTALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_L_DUTALM) >> HAWK.AD5560_ALARM_REG_L_DUTALM_OFFSET
        FIELD_DIS_DUTALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_DIS_DUTALM) >> HAWK.AD5560_ALARM_REG_DIS_DUTALM_OFFSET
        FIELD_L_CLALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_L_CLALM) >> HAWK.AD5560_ALARM_REG_L_CLALM_OFFSET
        FIELD_DIS_CLALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_DIS_CLALM) >> HAWK.AD5560_ALARM_REG_DIS_CLALM_OFFSET
        FIELD_L_GRDALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_L_GRDALM) >> HAWK.AD5560_ALARM_REG_L_GRDALM_OFFSET
        FIELD_DIS_GRDALM = (AD5560_ALARM_REG & HAWK.AD5560_ALARM_REG_DIS_GRDALM) >> HAWK.AD5560_ALARM_REG_DIS_GRDALM_OFFSET

        return ['%9s%11s%8s%10s%9s%11s%8s%10s%9s%11s' % (ltoa(FIELD_L_TMPALM)[-1:],ltoa(FIELD_DIS_TMPALM)[-1:],ltoa(FIELD_L_OSALM)[-1:],ltoa(FIELD_DIS_OSALM)[-1:],ltoa(FIELD_L_DUTALM)[-1:],ltoa(FIELD_DIS_DUTALM)[-1:],ltoa(FIELD_L_CLALM)[-1:],ltoa(FIELD_DIS_CLALM)[-1:],ltoa(FIELD_L_GRDALM)[-1:],ltoa(FIELD_DIS_GRDALM)[-1:])]

################################################################################
#
class AD5560_ALARM_STATUS:

    @staticmethod
    def description():
        return ['%8s%7s%7s%6s%8s%7s%7s%6s%8s%7s%5s%5s' % ('LTMPALM', 'TMPALM', 'LOSALM', 'OSALM', 'LDUTALM', 'DUTALM', 'LCLALM', 'CLALM', 'LGRDALM', 'GRDALM', 'CPOL', 'CPOH'),'%8s%7s%7s%6s%8s%7s%7s%6s%8s%7s%5s%5s' % ('-------', '------', '------', '-----', '-------', '------', '------', '-----', '-------', '------', '----', '----')]

    @staticmethod
    def decode(AD5560_ALARM_STATUS):

        FIELD_LTMPALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_LTMPALM) >> HAWK.AD5560_ALARM_STATUS_LTMPALM_OFFSET
        FIELD_TMPALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_TMPALM) >> HAWK.AD5560_ALARM_STATUS_TMPALM_OFFSET
        FIELD_LOSALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_LOSALM) >> HAWK.AD5560_ALARM_STATUS_LOSALM_OFFSET
        FIELD_OSALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_OSALM) >> HAWK.AD5560_ALARM_STATUS_OSALM_OFFSET
        FIELD_LDUTALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_LDUTALM) >> HAWK.AD5560_ALARM_STATUS_LDUTALM_OFFSET
        FIELD_DUTALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_DUTALM) >> HAWK.AD5560_ALARM_STATUS_DUTALM_OFFSET
        FIELD_LCLALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_LCLALM) >> HAWK.AD5560_ALARM_STATUS_LCLALM_OFFSET
        FIELD_CLALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_CLALM) >> HAWK.AD5560_ALARM_STATUS_CLALM_OFFSET
        FIELD_LGRDALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_LGRDALM) >> HAWK.AD5560_ALARM_STATUS_LGRDALM_OFFSET
        FIELD_GRDALM = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_GRDALM) >> HAWK.AD5560_ALARM_STATUS_GRDALM_OFFSET
        FIELD_CPOL = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_CPOL) >> HAWK.AD5560_ALARM_STATUS_CPOL_OFFSET
        FIELD_CPOH = (AD5560_ALARM_STATUS & HAWK.AD5560_ALARM_STATUS_CPOH) >> HAWK.AD5560_ALARM_STATUS_CPOH_OFFSET

        return ['%8s%7s%7s%6s%8s%7s%7s%6s%8s%7s%5s%5s' % (ltoa(FIELD_LTMPALM)[-1:],ltoa(FIELD_TMPALM)[-1:],ltoa(FIELD_LOSALM)[-1:],ltoa(FIELD_OSALM)[-1:],ltoa(FIELD_LDUTALM)[-1:],ltoa(FIELD_DUTALM)[-1:],ltoa(FIELD_LCLALM)[-1:],ltoa(FIELD_CLALM)[-1:],ltoa(FIELD_LGRDALM)[-1:],ltoa(FIELD_GRDALM)[-1:],ltoa(FIELD_CPOL)[-1:],ltoa(FIELD_CPOH)[-1:])]

################################################################################
#
class AD5560_ALARM_STATUS_CLEAR:

    @staticmethod
    def description():
        return ['%8s%7s%7s%6s%8s%7s%7s%6s%8s%7s%5s%5s' % ('LTMPALM', 'TMPALM', 'LOSALM', 'OSALM', 'LDUTALM', 'DUTALM', 'LCLALM', 'CLALM', 'LGRDALM', 'GRDALM', 'CPOL', 'CPOH'),'%8s%7s%7s%6s%8s%7s%7s%6s%8s%7s%5s%5s' % ('-------', '------', '------', '-----', '-------', '------', '------', '-----', '-------', '------', '----', '----')]

    @staticmethod
    def decode(AD5560_ALARM_STATUS_CLEAR):

        FIELD_LTMPALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_LTMPALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_LTMPALM_OFFSET
        FIELD_TMPALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_TMPALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_TMPALM_OFFSET
        FIELD_LOSALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_LOSALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_LOSALM_OFFSET
        FIELD_OSALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_OSALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_OSALM_OFFSET
        FIELD_LDUTALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_LDUTALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_LDUTALM_OFFSET
        FIELD_DUTALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_DUTALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_DUTALM_OFFSET
        FIELD_LCLALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_LCLALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_LCLALM_OFFSET
        FIELD_CLALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_CLALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_CLALM_OFFSET
        FIELD_LGRDALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_LGRDALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_LGRDALM_OFFSET
        FIELD_GRDALM = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_GRDALM) >> HAWK.AD5560_ALARM_STATUS_CLEAR_GRDALM_OFFSET
        FIELD_CPOL = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_CPOL) >> HAWK.AD5560_ALARM_STATUS_CLEAR_CPOL_OFFSET
        FIELD_CPOH = (AD5560_ALARM_STATUS_CLEAR & HAWK.AD5560_ALARM_STATUS_CLEAR_CPOH) >> HAWK.AD5560_ALARM_STATUS_CLEAR_CPOH_OFFSET

        return ['%8s%7s%7s%6s%8s%7s%7s%6s%8s%7s%5s%5s' % (ltoa(FIELD_LTMPALM)[-1:],ltoa(FIELD_TMPALM)[-1:],ltoa(FIELD_LOSALM)[-1:],ltoa(FIELD_OSALM)[-1:],ltoa(FIELD_LDUTALM)[-1:],ltoa(FIELD_DUTALM)[-1:],ltoa(FIELD_LCLALM)[-1:],ltoa(FIELD_CLALM)[-1:],ltoa(FIELD_LGRDALM)[-1:],ltoa(FIELD_GRDALM)[-1:],ltoa(FIELD_CPOL)[-1:],ltoa(FIELD_CPOH)[-1:])]

################################################################################
#
class AD5560_CLH_DAC_C:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CLH_DAC_C):

        FIELD_VAL = (AD5560_CLH_DAC_C & HAWK.AD5560_CLH_DAC_C_VAL) >> HAWK.AD5560_CLH_DAC_C_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CLH_DAC_M:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CLH_DAC_M):

        FIELD_VAL = (AD5560_CLH_DAC_M & HAWK.AD5560_CLH_DAC_M_VAL) >> HAWK.AD5560_CLH_DAC_M_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CLH_DAC_X1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CLH_DAC_X1):

        FIELD_VAL = (AD5560_CLH_DAC_X1 & HAWK.AD5560_CLH_DAC_X1_VAL) >> HAWK.AD5560_CLH_DAC_X1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CLL_DAC_C:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CLL_DAC_C):

        FIELD_VAL = (AD5560_CLL_DAC_C & HAWK.AD5560_CLL_DAC_C_VAL) >> HAWK.AD5560_CLL_DAC_C_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CLL_DAC_M:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CLL_DAC_M):

        FIELD_VAL = (AD5560_CLL_DAC_M & HAWK.AD5560_CLL_DAC_M_VAL) >> HAWK.AD5560_CLL_DAC_M_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CLL_DAC_X1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CLL_DAC_X1):

        FIELD_VAL = (AD5560_CLL_DAC_X1 & HAWK.AD5560_CLL_DAC_X1_VAL) >> HAWK.AD5560_CLL_DAC_X1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_COMP_REG1:

    @staticmethod
    def description():
        return ['%5s%4s%9s' % ('CDUT', 'ESR', 'SAFEMODE'),'%5s%4s%9s' % ('----', '---', '--------')]

    @staticmethod
    def decode(AD5560_COMP_REG1):

        FIELD_CDUT = (AD5560_COMP_REG1 & HAWK.AD5560_COMP_REG1_CDUT) >> HAWK.AD5560_COMP_REG1_CDUT_OFFSET
        FIELD_ESR = (AD5560_COMP_REG1 & HAWK.AD5560_COMP_REG1_ESR) >> HAWK.AD5560_COMP_REG1_ESR_OFFSET
        FIELD_SAFEMODE = (AD5560_COMP_REG1 & HAWK.AD5560_COMP_REG1_SAFEMODE) >> HAWK.AD5560_COMP_REG1_SAFEMODE_OFFSET

        return ['%5s%4s%9s' % (ltoa(FIELD_CDUT)[-1:],ltoa(FIELD_ESR)[-1:],ltoa(FIELD_SAFEMODE)[-1:])]

################################################################################
#
class AD5560_COMP_REG2:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s%4s%4s%4s' % ('MC', 'RZ', 'RP', 'GM', 'CF', 'CC3', 'CC2', 'CC1'),'%4s%4s%4s%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---', '---', '---', '---')]

    @staticmethod
    def decode(AD5560_COMP_REG2):

        FIELD_MC = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_MC) >> HAWK.AD5560_COMP_REG2_MC_OFFSET
        FIELD_RZ = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_RZ) >> HAWK.AD5560_COMP_REG2_RZ_OFFSET
        FIELD_RP = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_RP) >> HAWK.AD5560_COMP_REG2_RP_OFFSET
        FIELD_GM = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_GM) >> HAWK.AD5560_COMP_REG2_GM_OFFSET
        FIELD_CF = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_CF) >> HAWK.AD5560_COMP_REG2_CF_OFFSET
        FIELD_CC3 = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_CC3) >> HAWK.AD5560_COMP_REG2_CC3_OFFSET
        FIELD_CC2 = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_CC2) >> HAWK.AD5560_COMP_REG2_CC2_OFFSET
        FIELD_CC1 = (AD5560_COMP_REG2 & HAWK.AD5560_COMP_REG2_CC1) >> HAWK.AD5560_COMP_REG2_CC1_OFFSET

        return ['%4s%4s%4s%4s%4s%4s%4s%4s' % (ltoa(FIELD_MC)[-1:],ltoa(FIELD_RZ)[-1:],ltoa(FIELD_RP)[-1:],ltoa(FIELD_GM)[-1:],ltoa(FIELD_CF)[-1:],ltoa(FIELD_CC3)[-1:],ltoa(FIELD_CC2)[-1:],ltoa(FIELD_CC1)[-1:])]

################################################################################
#
class AD5560_CPH_DAC_C:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C):

        FIELD_VAL = (AD5560_CPH_DAC_C & HAWK.AD5560_CPH_DAC_C_VAL) >> HAWK.AD5560_CPH_DAC_C_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_C_250UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C_250UA):

        FIELD_VAL = (AD5560_CPH_DAC_C_250UA & HAWK.AD5560_CPH_DAC_C_250UA_VAL) >> HAWK.AD5560_CPH_DAC_C_250UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_C_25MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C_25MA):

        FIELD_VAL = (AD5560_CPH_DAC_C_25MA & HAWK.AD5560_CPH_DAC_C_25MA_VAL) >> HAWK.AD5560_CPH_DAC_C_25MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_C_25UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C_25UA):

        FIELD_VAL = (AD5560_CPH_DAC_C_25UA & HAWK.AD5560_CPH_DAC_C_25UA_VAL) >> HAWK.AD5560_CPH_DAC_C_25UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_C_2_5MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C_2_5MA):

        FIELD_VAL = (AD5560_CPH_DAC_C_2_5MA & HAWK.AD5560_CPH_DAC_C_2_5MA_VAL) >> HAWK.AD5560_CPH_DAC_C_2_5MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_C_5UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C_5UA):

        FIELD_VAL = (AD5560_CPH_DAC_C_5UA & HAWK.AD5560_CPH_DAC_C_5UA_VAL) >> HAWK.AD5560_CPH_DAC_C_5UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_C_EXT_R1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C_EXT_R1):

        FIELD_VAL = (AD5560_CPH_DAC_C_EXT_R1 & HAWK.AD5560_CPH_DAC_C_EXT_R1_VAL) >> HAWK.AD5560_CPH_DAC_C_EXT_R1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_C_EXT_R2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_C_EXT_R2):

        FIELD_VAL = (AD5560_CPH_DAC_C_EXT_R2 & HAWK.AD5560_CPH_DAC_C_EXT_R2_VAL) >> HAWK.AD5560_CPH_DAC_C_EXT_R2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M):

        FIELD_VAL = (AD5560_CPH_DAC_M & HAWK.AD5560_CPH_DAC_M_VAL) >> HAWK.AD5560_CPH_DAC_M_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M_250UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M_250UA):

        FIELD_VAL = (AD5560_CPH_DAC_M_250UA & HAWK.AD5560_CPH_DAC_M_250UA_VAL) >> HAWK.AD5560_CPH_DAC_M_250UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M_25MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M_25MA):

        FIELD_VAL = (AD5560_CPH_DAC_M_25MA & HAWK.AD5560_CPH_DAC_M_25MA_VAL) >> HAWK.AD5560_CPH_DAC_M_25MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M_25UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M_25UA):

        FIELD_VAL = (AD5560_CPH_DAC_M_25UA & HAWK.AD5560_CPH_DAC_M_25UA_VAL) >> HAWK.AD5560_CPH_DAC_M_25UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M_2_5MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M_2_5MA):

        FIELD_VAL = (AD5560_CPH_DAC_M_2_5MA & HAWK.AD5560_CPH_DAC_M_2_5MA_VAL) >> HAWK.AD5560_CPH_DAC_M_2_5MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M_5UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M_5UA):

        FIELD_VAL = (AD5560_CPH_DAC_M_5UA & HAWK.AD5560_CPH_DAC_M_5UA_VAL) >> HAWK.AD5560_CPH_DAC_M_5UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M_EXT_R1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M_EXT_R1):

        FIELD_VAL = (AD5560_CPH_DAC_M_EXT_R1 & HAWK.AD5560_CPH_DAC_M_EXT_R1_VAL) >> HAWK.AD5560_CPH_DAC_M_EXT_R1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_M_EXT_R2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_M_EXT_R2):

        FIELD_VAL = (AD5560_CPH_DAC_M_EXT_R2 & HAWK.AD5560_CPH_DAC_M_EXT_R2_VAL) >> HAWK.AD5560_CPH_DAC_M_EXT_R2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1):

        FIELD_VAL = (AD5560_CPH_DAC_X1 & HAWK.AD5560_CPH_DAC_X1_VAL) >> HAWK.AD5560_CPH_DAC_X1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1_250UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1_250UA):

        FIELD_VAL = (AD5560_CPH_DAC_X1_250UA & HAWK.AD5560_CPH_DAC_X1_250UA_VAL) >> HAWK.AD5560_CPH_DAC_X1_250UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1_25MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1_25MA):

        FIELD_VAL = (AD5560_CPH_DAC_X1_25MA & HAWK.AD5560_CPH_DAC_X1_25MA_VAL) >> HAWK.AD5560_CPH_DAC_X1_25MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1_25UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1_25UA):

        FIELD_VAL = (AD5560_CPH_DAC_X1_25UA & HAWK.AD5560_CPH_DAC_X1_25UA_VAL) >> HAWK.AD5560_CPH_DAC_X1_25UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1_2_5MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1_2_5MA):

        FIELD_VAL = (AD5560_CPH_DAC_X1_2_5MA & HAWK.AD5560_CPH_DAC_X1_2_5MA_VAL) >> HAWK.AD5560_CPH_DAC_X1_2_5MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1_5UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1_5UA):

        FIELD_VAL = (AD5560_CPH_DAC_X1_5UA & HAWK.AD5560_CPH_DAC_X1_5UA_VAL) >> HAWK.AD5560_CPH_DAC_X1_5UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1_EXT_R1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1_EXT_R1):

        FIELD_VAL = (AD5560_CPH_DAC_X1_EXT_R1 & HAWK.AD5560_CPH_DAC_X1_EXT_R1_VAL) >> HAWK.AD5560_CPH_DAC_X1_EXT_R1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPH_DAC_X1_EXT_R2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPH_DAC_X1_EXT_R2):

        FIELD_VAL = (AD5560_CPH_DAC_X1_EXT_R2 & HAWK.AD5560_CPH_DAC_X1_EXT_R2_VAL) >> HAWK.AD5560_CPH_DAC_X1_EXT_R2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C):

        FIELD_VAL = (AD5560_CPL_DAC_C & HAWK.AD5560_CPL_DAC_C_VAL) >> HAWK.AD5560_CPL_DAC_C_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C_250UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C_250UA):

        FIELD_VAL = (AD5560_CPL_DAC_C_250UA & HAWK.AD5560_CPL_DAC_C_250UA_VAL) >> HAWK.AD5560_CPL_DAC_C_250UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C_25MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C_25MA):

        FIELD_VAL = (AD5560_CPL_DAC_C_25MA & HAWK.AD5560_CPL_DAC_C_25MA_VAL) >> HAWK.AD5560_CPL_DAC_C_25MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C_25UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C_25UA):

        FIELD_VAL = (AD5560_CPL_DAC_C_25UA & HAWK.AD5560_CPL_DAC_C_25UA_VAL) >> HAWK.AD5560_CPL_DAC_C_25UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C_2_5MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C_2_5MA):

        FIELD_VAL = (AD5560_CPL_DAC_C_2_5MA & HAWK.AD5560_CPL_DAC_C_2_5MA_VAL) >> HAWK.AD5560_CPL_DAC_C_2_5MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C_5UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C_5UA):

        FIELD_VAL = (AD5560_CPL_DAC_C_5UA & HAWK.AD5560_CPL_DAC_C_5UA_VAL) >> HAWK.AD5560_CPL_DAC_C_5UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C_EXT_R1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C_EXT_R1):

        FIELD_VAL = (AD5560_CPL_DAC_C_EXT_R1 & HAWK.AD5560_CPL_DAC_C_EXT_R1_VAL) >> HAWK.AD5560_CPL_DAC_C_EXT_R1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_C_EXT_R2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_C_EXT_R2):

        FIELD_VAL = (AD5560_CPL_DAC_C_EXT_R2 & HAWK.AD5560_CPL_DAC_C_EXT_R2_VAL) >> HAWK.AD5560_CPL_DAC_C_EXT_R2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M):

        FIELD_VAL = (AD5560_CPL_DAC_M & HAWK.AD5560_CPL_DAC_M_VAL) >> HAWK.AD5560_CPL_DAC_M_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M_250UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M_250UA):

        FIELD_VAL = (AD5560_CPL_DAC_M_250UA & HAWK.AD5560_CPL_DAC_M_250UA_VAL) >> HAWK.AD5560_CPL_DAC_M_250UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M_25MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M_25MA):

        FIELD_VAL = (AD5560_CPL_DAC_M_25MA & HAWK.AD5560_CPL_DAC_M_25MA_VAL) >> HAWK.AD5560_CPL_DAC_M_25MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M_25UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M_25UA):

        FIELD_VAL = (AD5560_CPL_DAC_M_25UA & HAWK.AD5560_CPL_DAC_M_25UA_VAL) >> HAWK.AD5560_CPL_DAC_M_25UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M_2_5MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M_2_5MA):

        FIELD_VAL = (AD5560_CPL_DAC_M_2_5MA & HAWK.AD5560_CPL_DAC_M_2_5MA_VAL) >> HAWK.AD5560_CPL_DAC_M_2_5MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M_5UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M_5UA):

        FIELD_VAL = (AD5560_CPL_DAC_M_5UA & HAWK.AD5560_CPL_DAC_M_5UA_VAL) >> HAWK.AD5560_CPL_DAC_M_5UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M_EXT_R1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M_EXT_R1):

        FIELD_VAL = (AD5560_CPL_DAC_M_EXT_R1 & HAWK.AD5560_CPL_DAC_M_EXT_R1_VAL) >> HAWK.AD5560_CPL_DAC_M_EXT_R1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_M_EXT_R2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_M_EXT_R2):

        FIELD_VAL = (AD5560_CPL_DAC_M_EXT_R2 & HAWK.AD5560_CPL_DAC_M_EXT_R2_VAL) >> HAWK.AD5560_CPL_DAC_M_EXT_R2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1):

        FIELD_VAL = (AD5560_CPL_DAC_X1 & HAWK.AD5560_CPL_DAC_X1_VAL) >> HAWK.AD5560_CPL_DAC_X1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1_250UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1_250UA):

        FIELD_VAL = (AD5560_CPL_DAC_X1_250UA & HAWK.AD5560_CPL_DAC_X1_250UA_VAL) >> HAWK.AD5560_CPL_DAC_X1_250UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1_25MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1_25MA):

        FIELD_VAL = (AD5560_CPL_DAC_X1_25MA & HAWK.AD5560_CPL_DAC_X1_25MA_VAL) >> HAWK.AD5560_CPL_DAC_X1_25MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1_25UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1_25UA):

        FIELD_VAL = (AD5560_CPL_DAC_X1_25UA & HAWK.AD5560_CPL_DAC_X1_25UA_VAL) >> HAWK.AD5560_CPL_DAC_X1_25UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1_2_5MA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1_2_5MA):

        FIELD_VAL = (AD5560_CPL_DAC_X1_2_5MA & HAWK.AD5560_CPL_DAC_X1_2_5MA_VAL) >> HAWK.AD5560_CPL_DAC_X1_2_5MA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1_5UA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1_5UA):

        FIELD_VAL = (AD5560_CPL_DAC_X1_5UA & HAWK.AD5560_CPL_DAC_X1_5UA_VAL) >> HAWK.AD5560_CPL_DAC_X1_5UA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1_EXT_R1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1_EXT_R1):

        FIELD_VAL = (AD5560_CPL_DAC_X1_EXT_R1 & HAWK.AD5560_CPL_DAC_X1_EXT_R1_VAL) >> HAWK.AD5560_CPL_DAC_X1_EXT_R1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_CPL_DAC_X1_EXT_R2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_CPL_DAC_X1_EXT_R2):

        FIELD_VAL = (AD5560_CPL_DAC_X1_EXT_R2 & HAWK.AD5560_CPL_DAC_X1_EXT_R2_VAL) >> HAWK.AD5560_CPL_DAC_X1_EXT_R2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_DGS_DAC:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_DGS_DAC):

        FIELD_VAL = (AD5560_DGS_DAC & HAWK.AD5560_DGS_DAC_VAL) >> HAWK.AD5560_DGS_DAC_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_DIAG_REG:

    @staticmethod
    def description():
        return ['%5s%7s%10s' % ('DIAG', 'TSENSE', 'TESTFORCE'),'%5s%7s%10s' % ('----', '------', '---------')]

    @staticmethod
    def decode(AD5560_DIAG_REG):

        FIELD_DIAG = (AD5560_DIAG_REG & HAWK.AD5560_DIAG_REG_DIAG) >> HAWK.AD5560_DIAG_REG_DIAG_OFFSET
        FIELD_TSENSE = (AD5560_DIAG_REG & HAWK.AD5560_DIAG_REG_TSENSE) >> HAWK.AD5560_DIAG_REG_TSENSE_OFFSET
        FIELD_TESTFORCE = (AD5560_DIAG_REG & HAWK.AD5560_DIAG_REG_TESTFORCE) >> HAWK.AD5560_DIAG_REG_TESTFORCE_OFFSET

        return ['%5s%7s%10s' % (ltoa(FIELD_DIAG)[-1:],ltoa(FIELD_TSENSE)[-2:],ltoa(FIELD_TESTFORCE)[-1:])]

################################################################################
#
class AD5560_DPS_REG1:

    @staticmethod
    def description():
        return ['%7s%4s%4s%4s%4s%5s' % ('SW_INH', 'R14', 'I', 'CMP', 'ME', 'CLEN'),'%7s%4s%4s%4s%4s%5s' % ('------', '---', '---', '---', '---', '----')]

    @staticmethod
    def decode(AD5560_DPS_REG1):

        FIELD_SW_INH = (AD5560_DPS_REG1 & HAWK.AD5560_DPS_REG1_SW_INH) >> HAWK.AD5560_DPS_REG1_SW_INH_OFFSET
        FIELD_R14 = (AD5560_DPS_REG1 & HAWK.AD5560_DPS_REG1_R14) >> HAWK.AD5560_DPS_REG1_R14_OFFSET
        FIELD_I = (AD5560_DPS_REG1 & HAWK.AD5560_DPS_REG1_I) >> HAWK.AD5560_DPS_REG1_I_OFFSET
        FIELD_CMP = (AD5560_DPS_REG1 & HAWK.AD5560_DPS_REG1_CMP) >> HAWK.AD5560_DPS_REG1_CMP_OFFSET
        FIELD_ME = (AD5560_DPS_REG1 & HAWK.AD5560_DPS_REG1_ME) >> HAWK.AD5560_DPS_REG1_ME_OFFSET
        FIELD_CLEN = (AD5560_DPS_REG1 & HAWK.AD5560_DPS_REG1_CLEN) >> HAWK.AD5560_DPS_REG1_CLEN_OFFSET

        return ['%7s%4s%4s%4s%4s%5s' % (ltoa(FIELD_SW_INH)[-1:],ltoa(FIELD_R14)[-1:],ltoa(FIELD_I)[-1:],ltoa(FIELD_CMP)[-1:],ltoa(FIELD_ME)[-1:],ltoa(FIELD_CLEN)[-1:])]

################################################################################
#
class AD5560_DPS_REG2:

    @staticmethod
    def description():
        return ['%4s%4s%4s%6s%7s%6s' % ('SF0', 'SR', 'GPO', 'SLAVE', 'INT10K', 'GUARD'),'%4s%4s%4s%6s%7s%6s' % ('---', '---', '---', '-----', '------', '-----')]

    @staticmethod
    def decode(AD5560_DPS_REG2):

        FIELD_SF0 = (AD5560_DPS_REG2 & HAWK.AD5560_DPS_REG2_SF0) >> HAWK.AD5560_DPS_REG2_SF0_OFFSET
        FIELD_SR = (AD5560_DPS_REG2 & HAWK.AD5560_DPS_REG2_SR) >> HAWK.AD5560_DPS_REG2_SR_OFFSET
        FIELD_GPO = (AD5560_DPS_REG2 & HAWK.AD5560_DPS_REG2_GPO) >> HAWK.AD5560_DPS_REG2_GPO_OFFSET
        FIELD_SLAVE = (AD5560_DPS_REG2 & HAWK.AD5560_DPS_REG2_SLAVE) >> HAWK.AD5560_DPS_REG2_SLAVE_OFFSET
        FIELD_INT10K = (AD5560_DPS_REG2 & HAWK.AD5560_DPS_REG2_INT10K) >> HAWK.AD5560_DPS_REG2_INT10K_OFFSET
        FIELD_GUARD = (AD5560_DPS_REG2 & HAWK.AD5560_DPS_REG2_GUARD) >> HAWK.AD5560_DPS_REG2_GUARD_OFFSET

        return ['%4s%4s%4s%6s%7s%6s' % (ltoa(FIELD_SF0)[-1:],ltoa(FIELD_SR)[-1:],ltoa(FIELD_GPO)[-1:],ltoa(FIELD_SLAVE)[-1:],ltoa(FIELD_INT10K)[-1:],ltoa(FIELD_GUARD)[-1:])]

################################################################################
#
class AD5560_ENABLE_RAMP:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_ENABLE_RAMP):

        FIELD_VAL = (AD5560_ENABLE_RAMP & HAWK.AD5560_ENABLE_RAMP_VAL) >> HAWK.AD5560_ENABLE_RAMP_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_FIN_DAC_C:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_FIN_DAC_C):

        FIELD_VAL = (AD5560_FIN_DAC_C & HAWK.AD5560_FIN_DAC_C_VAL) >> HAWK.AD5560_FIN_DAC_C_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_FIN_DAC_M:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_FIN_DAC_M):

        FIELD_VAL = (AD5560_FIN_DAC_M & HAWK.AD5560_FIN_DAC_M_VAL) >> HAWK.AD5560_FIN_DAC_M_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_FIN_DAC_X1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_FIN_DAC_X1):

        FIELD_VAL = (AD5560_FIN_DAC_X1 & HAWK.AD5560_FIN_DAC_X1_VAL) >> HAWK.AD5560_FIN_DAC_X1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_INT_RAMP:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_INT_RAMP):

        FIELD_VAL = (AD5560_INT_RAMP & HAWK.AD5560_INT_RAMP_VAL) >> HAWK.AD5560_INT_RAMP_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_NOP:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_NOP):

        FIELD_VAL = (AD5560_NOP & HAWK.AD5560_NOP_VAL) >> HAWK.AD5560_NOP_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_OFFSET_DAC_X:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_OFFSET_DAC_X):

        FIELD_VAL = (AD5560_OFFSET_DAC_X & HAWK.AD5560_OFFSET_DAC_X_VAL) >> HAWK.AD5560_OFFSET_DAC_X_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_OSD_DAC_X:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_OSD_DAC_X):

        FIELD_VAL = (AD5560_OSD_DAC_X & HAWK.AD5560_OSD_DAC_X_VAL) >> HAWK.AD5560_OSD_DAC_X_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_RAMP_END_CODE:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_RAMP_END_CODE):

        FIELD_VAL = (AD5560_RAMP_END_CODE & HAWK.AD5560_RAMP_END_CODE_VAL) >> HAWK.AD5560_RAMP_END_CODE_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_RAMP_STEP_SIZE:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_RAMP_STEP_SIZE):

        FIELD_VAL = (AD5560_RAMP_STEP_SIZE & HAWK.AD5560_RAMP_STEP_SIZE_VAL) >> HAWK.AD5560_RAMP_STEP_SIZE_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_RCLK_DIV:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(AD5560_RCLK_DIV):

        FIELD_VAL = (AD5560_RCLK_DIV & HAWK.AD5560_RCLK_DIV_VAL) >> HAWK.AD5560_RCLK_DIV_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class AD5560_SYS_CTRL:

    @staticmethod
    def description():
        return ['%4s%5s%7s%4s%4s%5s' % ('TMP', 'GAIN', 'FINGND', 'CPO', 'PD', 'LOAD'),'%4s%5s%7s%4s%4s%5s' % ('---', '----', '------', '---', '---', '----')]

    @staticmethod
    def decode(AD5560_SYS_CTRL):

        FIELD_TMP = (AD5560_SYS_CTRL & HAWK.AD5560_SYS_CTRL_TMP) >> HAWK.AD5560_SYS_CTRL_TMP_OFFSET
        FIELD_GAIN = (AD5560_SYS_CTRL & HAWK.AD5560_SYS_CTRL_GAIN) >> HAWK.AD5560_SYS_CTRL_GAIN_OFFSET
        FIELD_FINGND = (AD5560_SYS_CTRL & HAWK.AD5560_SYS_CTRL_FINGND) >> HAWK.AD5560_SYS_CTRL_FINGND_OFFSET
        FIELD_CPO = (AD5560_SYS_CTRL & HAWK.AD5560_SYS_CTRL_CPO) >> HAWK.AD5560_SYS_CTRL_CPO_OFFSET
        FIELD_PD = (AD5560_SYS_CTRL & HAWK.AD5560_SYS_CTRL_PD) >> HAWK.AD5560_SYS_CTRL_PD_OFFSET
        FIELD_LOAD = (AD5560_SYS_CTRL & HAWK.AD5560_SYS_CTRL_LOAD) >> HAWK.AD5560_SYS_CTRL_LOAD_OFFSET

        return ['%4s%5s%7s%4s%4s%5s' % (ltoa(FIELD_TMP)[-1:],ltoa(FIELD_GAIN)[-1:],ltoa(FIELD_FINGND)[-1:],ltoa(FIELD_CPO)[-1:],ltoa(FIELD_PD)[-1:],ltoa(FIELD_LOAD)[-1:])]

################################################################################
#
class ADC_EVENTS_SKIPPED:

    @staticmethod
    def description():
        return ['%5s' % ('FAIL',),'%5s' % ('----',)]

    @staticmethod
    def decode(ADC_EVENTS_SKIPPED):

        FIELD_FAIL = (ADC_EVENTS_SKIPPED & HAWK.ADC_EVENTS_SKIPPED_FAIL) >> HAWK.ADC_EVENTS_SKIPPED_FAIL_OFFSET

        return ['%5s' % (ltoa(FIELD_FAIL)[-4:])]

################################################################################
#
class BUSY_FLAGS:

    @staticmethod
    def description():
        return ['%9s%10s%10s%10s%10s%10s%10s' % ('TMU_BUSY', 'DDR2_BUSY', 'BLK4_BUSY', 'BLK3_BUSY', 'BLK2_BUSY', 'BLK1_BUSY', 'BLK0_BUSY'),'%9s%10s%10s%10s%10s%10s%10s' % ('--------', '---------', '---------', '---------', '---------', '---------', '---------')]

    @staticmethod
    def decode(BUSY_FLAGS):

        FIELD_TMU_BUSY = (BUSY_FLAGS & HAWK.BUSY_FLAGS_TMU_BUSY) >> HAWK.BUSY_FLAGS_TMU_BUSY_OFFSET
        FIELD_DDR2_BUSY = (BUSY_FLAGS & HAWK.BUSY_FLAGS_DDR2_BUSY) >> HAWK.BUSY_FLAGS_DDR2_BUSY_OFFSET
        FIELD_BLK4_BUSY = (BUSY_FLAGS & HAWK.BUSY_FLAGS_BLK4_BUSY) >> HAWK.BUSY_FLAGS_BLK4_BUSY_OFFSET
        FIELD_BLK3_BUSY = (BUSY_FLAGS & HAWK.BUSY_FLAGS_BLK3_BUSY) >> HAWK.BUSY_FLAGS_BLK3_BUSY_OFFSET
        FIELD_BLK2_BUSY = (BUSY_FLAGS & HAWK.BUSY_FLAGS_BLK2_BUSY) >> HAWK.BUSY_FLAGS_BLK2_BUSY_OFFSET
        FIELD_BLK1_BUSY = (BUSY_FLAGS & HAWK.BUSY_FLAGS_BLK1_BUSY) >> HAWK.BUSY_FLAGS_BLK1_BUSY_OFFSET
        FIELD_BLK0_BUSY = (BUSY_FLAGS & HAWK.BUSY_FLAGS_BLK0_BUSY) >> HAWK.BUSY_FLAGS_BLK0_BUSY_OFFSET

        return ['%9s%10s%10s%10s%10s%10s%10s' % (ltoa(FIELD_TMU_BUSY)[-1:],ltoa(FIELD_DDR2_BUSY)[-1:],ltoa(FIELD_BLK4_BUSY)[-1:],ltoa(FIELD_BLK3_BUSY)[-1:],ltoa(FIELD_BLK2_BUSY)[-1:],ltoa(FIELD_BLK1_BUSY)[-1:],ltoa(FIELD_BLK0_BUSY)[-1:])]

################################################################################
#
class CAPTURE_MEMORY_DATA:

    @staticmethod
    def description():
        return ['%7s%6s%9s%10s%10s%7s' % ('M_MODE', 'RANGE', 'ADC_OVLD', 'ADC_ERROR', 'PCL_ERROR', 'M_VAL'),'%7s%6s%9s%10s%10s%7s' % ('------', '-----', '--------', '---------', '---------', '------')]

    @staticmethod
    def decode(CAPTURE_MEMORY_DATA):

        FIELD_M_MODE = (CAPTURE_MEMORY_DATA & HAWK.CAPTURE_MEMORY_DATA_M_MODE) >> HAWK.CAPTURE_MEMORY_DATA_M_MODE_OFFSET
        FIELD_RANGE = (CAPTURE_MEMORY_DATA & HAWK.CAPTURE_MEMORY_DATA_RANGE) >> HAWK.CAPTURE_MEMORY_DATA_RANGE_OFFSET
        FIELD_ADC_OVLD = (CAPTURE_MEMORY_DATA & HAWK.CAPTURE_MEMORY_DATA_ADC_OVLD) >> HAWK.CAPTURE_MEMORY_DATA_ADC_OVLD_OFFSET
        FIELD_ADC_ERROR = (CAPTURE_MEMORY_DATA & HAWK.CAPTURE_MEMORY_DATA_ADC_ERROR) >> HAWK.CAPTURE_MEMORY_DATA_ADC_ERROR_OFFSET
        FIELD_PCL_ERROR = (CAPTURE_MEMORY_DATA & HAWK.CAPTURE_MEMORY_DATA_PCL_ERROR) >> HAWK.CAPTURE_MEMORY_DATA_PCL_ERROR_OFFSET
        FIELD_M_VAL = (CAPTURE_MEMORY_DATA & HAWK.CAPTURE_MEMORY_DATA_M_VAL) >> HAWK.CAPTURE_MEMORY_DATA_M_VAL_OFFSET

        return ['%7s%6s%9s%10s%10s%7s' % (ltoa(FIELD_M_MODE)[-1:],ltoa(FIELD_RANGE)[-1:],ltoa(FIELD_ADC_OVLD)[-1:],ltoa(FIELD_ADC_ERROR)[-1:],ltoa(FIELD_PCL_ERROR)[-1:],ltoa(FIELD_M_VAL)[-6:])]

################################################################################
#
class CLH_DAC:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CLH_DAC):

        FIELD_VAL = (CLH_DAC & HAWK.CLH_DAC_VAL) >> HAWK.CLH_DAC_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class CLL_DAC:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(CLL_DAC):

        FIELD_VAL = (CLL_DAC & HAWK.CLL_DAC_VAL) >> HAWK.CLL_DAC_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DDR_CAPTURE_POINTER:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(DDR_CAPTURE_POINTER):

        FIELD_ADR = (DDR_CAPTURE_POINTER & HAWK.DDR_CAPTURE_POINTER_ADR) >> HAWK.DDR_CAPTURE_POINTER_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class DDR_SOURCE_POINTER:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(DDR_SOURCE_POINTER):

        FIELD_ADR = (DDR_SOURCE_POINTER & HAWK.DDR_SOURCE_POINTER_ADR) >> HAWK.DDR_SOURCE_POINTER_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class DDR_STATUS:

    @staticmethod
    def description():
        return ['%10s%13s%13s%16s%9s%12s%9s%12s%5s' % ('SRC_ERROR', 'SRC_OVERFLOW', 'CAP_WR_ERROR', 'CAP_WR_UNDERRUN', 'WR_ERROR', 'WR_UNDERRUN', 'RD_ERROR', 'RD_OVERFLOW', 'BUSY'),'%10s%13s%13s%16s%9s%12s%9s%12s%5s' % ('---------', '------------', '------------', '---------------', '--------', '-----------', '--------', '-----------', '----')]

    @staticmethod
    def decode(DDR_STATUS):

        FIELD_SRC_ERROR = (DDR_STATUS & HAWK.DDR_STATUS_SRC_ERROR) >> HAWK.DDR_STATUS_SRC_ERROR_OFFSET
        FIELD_SRC_OVERFLOW = (DDR_STATUS & HAWK.DDR_STATUS_SRC_OVERFLOW) >> HAWK.DDR_STATUS_SRC_OVERFLOW_OFFSET
        FIELD_CAP_WR_ERROR = (DDR_STATUS & HAWK.DDR_STATUS_CAP_WR_ERROR) >> HAWK.DDR_STATUS_CAP_WR_ERROR_OFFSET
        FIELD_CAP_WR_UNDERRUN = (DDR_STATUS & HAWK.DDR_STATUS_CAP_WR_UNDERRUN) >> HAWK.DDR_STATUS_CAP_WR_UNDERRUN_OFFSET
        FIELD_WR_ERROR = (DDR_STATUS & HAWK.DDR_STATUS_WR_ERROR) >> HAWK.DDR_STATUS_WR_ERROR_OFFSET
        FIELD_WR_UNDERRUN = (DDR_STATUS & HAWK.DDR_STATUS_WR_UNDERRUN) >> HAWK.DDR_STATUS_WR_UNDERRUN_OFFSET
        FIELD_RD_ERROR = (DDR_STATUS & HAWK.DDR_STATUS_RD_ERROR) >> HAWK.DDR_STATUS_RD_ERROR_OFFSET
        FIELD_RD_OVERFLOW = (DDR_STATUS & HAWK.DDR_STATUS_RD_OVERFLOW) >> HAWK.DDR_STATUS_RD_OVERFLOW_OFFSET
        FIELD_BUSY = (DDR_STATUS & HAWK.DDR_STATUS_BUSY) >> HAWK.DDR_STATUS_BUSY_OFFSET

        return ['%10s%13s%13s%16s%9s%12s%9s%12s%5s' % (ltoa(FIELD_SRC_ERROR)[-1:],ltoa(FIELD_SRC_OVERFLOW)[-1:],ltoa(FIELD_CAP_WR_ERROR)[-1:],ltoa(FIELD_CAP_WR_UNDERRUN)[-1:],ltoa(FIELD_WR_ERROR)[-1:],ltoa(FIELD_WR_UNDERRUN)[-1:],ltoa(FIELD_RD_ERROR)[-1:],ltoa(FIELD_RD_OVERFLOW)[-1:],ltoa(FIELD_BUSY)[-1:])]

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
class DPS_ADC_CONFIG:

    @staticmethod
    def description():
        return ['%4s' % ('OS',),'%4s' % ('---',)]

    @staticmethod
    def decode(DPS_ADC_CONFIG):

        FIELD_OS = (DPS_ADC_CONFIG & HAWK.DPS_ADC_CONFIG_OS) >> HAWK.DPS_ADC_CONFIG_OS_OFFSET

        return ['%4s' % (ltoa(FIELD_OS)[-1:])]

################################################################################
#
class DPS_ALARM_1:

    @staticmethod
    def description():
        return ['%9s' % ('ALM',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DPS_ALARM_1):

        FIELD_ALM = (DPS_ALARM_1 & HAWK.DPS_ALARM_1_ALM) >> HAWK.DPS_ALARM_1_ALM_OFFSET

        return ['%9s' % (ltoa(FIELD_ALM)[-8:])]

################################################################################
#
class DPS_ALARM_2:

    @staticmethod
    def description():
        return ['%4s' % ('ALM',),'%4s' % ('---',)]

    @staticmethod
    def decode(DPS_ALARM_2):

        FIELD_ALM = (DPS_ALARM_2 & HAWK.DPS_ALARM_2_ALM) >> HAWK.DPS_ALARM_2_ALM_OFFSET

        return ['%4s' % (ltoa(FIELD_ALM)[-2:])]

################################################################################
#
class DPS_MEASURE_CONFIG:

    @staticmethod
    def description():
        return ['%10s%10s%14s' % ('STORE_ALL', 'AVG_COUNT', 'SAMPLE_PERIOD'),'%10s%10s%14s' % ('---------', '---------', '-------------')]

    @staticmethod
    def decode(DPS_MEASURE_CONFIG):

        FIELD_STORE_ALL = (DPS_MEASURE_CONFIG & HAWK.DPS_MEASURE_CONFIG_STORE_ALL) >> HAWK.DPS_MEASURE_CONFIG_STORE_ALL_OFFSET
        FIELD_AVG_COUNT = (DPS_MEASURE_CONFIG & HAWK.DPS_MEASURE_CONFIG_AVG_COUNT) >> HAWK.DPS_MEASURE_CONFIG_AVG_COUNT_OFFSET
        FIELD_SAMPLE_PERIOD = (DPS_MEASURE_CONFIG & HAWK.DPS_MEASURE_CONFIG_SAMPLE_PERIOD) >> HAWK.DPS_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET

        return ['%10s%10s%14s' % (ltoa(FIELD_STORE_ALL)[-1:],ltoa(FIELD_AVG_COUNT)[-1:],ltoa(FIELD_SAMPLE_PERIOD)[-2:])]

################################################################################
#
class DPS_SETTLING_DELAY:

    @staticmethod
    def description():
        return ['%6s%6s' % ('RANGE', 'DELAY'),'%6s%6s' % ('-----', '-----')]

    @staticmethod
    def decode(DPS_SETTLING_DELAY):

        FIELD_RANGE = (DPS_SETTLING_DELAY & HAWK.DPS_SETTLING_DELAY_RANGE) >> HAWK.DPS_SETTLING_DELAY_RANGE_OFFSET
        FIELD_DELAY = (DPS_SETTLING_DELAY & HAWK.DPS_SETTLING_DELAY_DELAY) >> HAWK.DPS_SETTLING_DELAY_DELAY_OFFSET

        return ['%6s%6s' % (ltoa(FIELD_RANGE)[-1:],ltoa(FIELD_DELAY)[-2:])]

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
class EVENTS_SKIPPED:

    @staticmethod
    def description():
        return ['%5s' % ('FAIL',),'%5s' % ('----',)]

    @staticmethod
    def decode(EVENTS_SKIPPED):

        FIELD_FAIL = (EVENTS_SKIPPED & HAWK.EVENTS_SKIPPED_FAIL) >> HAWK.EVENTS_SKIPPED_FAIL_OFFSET

        return ['%5s' % (ltoa(FIELD_FAIL)[-4:])]

################################################################################
#
class EVENT_TIMER:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(EVENT_TIMER):

        FIELD_VAL = (EVENT_TIMER & HAWK.EVENT_TIMER_VAL) >> HAWK.EVENT_TIMER_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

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
class FORCE_EVENTS_CONFIG:

    @staticmethod
    def description():
        return ['%9s%9s%8s%8s' % ('EVNT1_EN', 'EVNT1_NO', 'EVNT_EN', 'EVNT_NO'),'%9s%9s%8s%8s' % ('--------', '--------', '-------', '-------')]

    @staticmethod
    def decode(FORCE_EVENTS_CONFIG):

        FIELD_EVNT1_EN = (FORCE_EVENTS_CONFIG & HAWK.FORCE_EVENTS_CONFIG_EVNT1_EN) >> HAWK.FORCE_EVENTS_CONFIG_EVNT1_EN_OFFSET
        FIELD_EVNT1_NO = (FORCE_EVENTS_CONFIG & HAWK.FORCE_EVENTS_CONFIG_EVNT1_NO) >> HAWK.FORCE_EVENTS_CONFIG_EVNT1_NO_OFFSET
        FIELD_EVNT_EN = (FORCE_EVENTS_CONFIG & HAWK.FORCE_EVENTS_CONFIG_EVNT_EN) >> HAWK.FORCE_EVENTS_CONFIG_EVNT_EN_OFFSET
        FIELD_EVNT_NO = (FORCE_EVENTS_CONFIG & HAWK.FORCE_EVENTS_CONFIG_EVNT_NO) >> HAWK.FORCE_EVENTS_CONFIG_EVNT_NO_OFFSET

        return ['%9s%9s%8s%8s' % (ltoa(FIELD_EVNT1_EN)[-1:],ltoa(FIELD_EVNT1_NO)[-1:],ltoa(FIELD_EVNT_EN)[-1:],ltoa(FIELD_EVNT_NO)[-1:])]

################################################################################
#
class FPGA_BUILD_DATE:

    @staticmethod
    def description():
        return ['%5s%6s%4s' % ('YEAR', 'MONTH', 'DAY'),'%5s%6s%4s' % ('----', '-----', '---')]

    @staticmethod
    def decode(FPGA_BUILD_DATE):

        FIELD_YEAR = (FPGA_BUILD_DATE & HAWK.FPGA_BUILD_DATE_YEAR) >> HAWK.FPGA_BUILD_DATE_YEAR_OFFSET
        FIELD_MONTH = (FPGA_BUILD_DATE & HAWK.FPGA_BUILD_DATE_MONTH) >> HAWK.FPGA_BUILD_DATE_MONTH_OFFSET
        FIELD_DAY = (FPGA_BUILD_DATE & HAWK.FPGA_BUILD_DATE_DAY) >> HAWK.FPGA_BUILD_DATE_DAY_OFFSET

        return ['%5s%6s%4s' % (ltoa(FIELD_YEAR)[-2:],ltoa(FIELD_MONTH)[-2:],ltoa(FIELD_DAY)[-2:])]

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
class FPGA_STATUS:

    @staticmethod
    def description():
        return ['%16s%10s%17s%8s%12s%8s%8s%9s%9s%10s%8s%8s%8s' % ('MULTI_MEAS_BUSY', 'WAVE_BUSY', 'PWR_OVLD_LATCHED', 'DDR2_HF', 'DDR2_RW_ERR', 'PCL_ALM', 'DPS_ALM', 'PWR_OVLD', 'DPS_FULL', 'EVNT_OVLD', 'TMU_BSY', 'DPS_BSY', 'MOD_BSY'),'%16s%10s%17s%8s%12s%8s%8s%9s%9s%10s%8s%8s%8s' % ('---------------', '---------', '----------------', '-------', '-----------', '-------', '-------', '--------', '--------', '---------', '-------', '-------', '-------')]

    @staticmethod
    def decode(FPGA_STATUS):

        FIELD_MULTI_MEAS_BUSY = (FPGA_STATUS & HAWK.FPGA_STATUS_MULTI_MEAS_BUSY) >> HAWK.FPGA_STATUS_MULTI_MEAS_BUSY_OFFSET
        FIELD_WAVE_BUSY = (FPGA_STATUS & HAWK.FPGA_STATUS_WAVE_BUSY) >> HAWK.FPGA_STATUS_WAVE_BUSY_OFFSET
        FIELD_PWR_OVLD_LATCHED = (FPGA_STATUS & HAWK.FPGA_STATUS_PWR_OVLD_LATCHED) >> HAWK.FPGA_STATUS_PWR_OVLD_LATCHED_OFFSET
        FIELD_DDR2_HF = (FPGA_STATUS & HAWK.FPGA_STATUS_DDR2_HF) >> HAWK.FPGA_STATUS_DDR2_HF_OFFSET
        FIELD_DDR2_RW_ERR = (FPGA_STATUS & HAWK.FPGA_STATUS_DDR2_RW_ERR) >> HAWK.FPGA_STATUS_DDR2_RW_ERR_OFFSET
        FIELD_PCL_ALM = (FPGA_STATUS & HAWK.FPGA_STATUS_PCL_ALM) >> HAWK.FPGA_STATUS_PCL_ALM_OFFSET
        FIELD_DPS_ALM = (FPGA_STATUS & HAWK.FPGA_STATUS_DPS_ALM) >> HAWK.FPGA_STATUS_DPS_ALM_OFFSET
        FIELD_PWR_OVLD = (FPGA_STATUS & HAWK.FPGA_STATUS_PWR_OVLD) >> HAWK.FPGA_STATUS_PWR_OVLD_OFFSET
        FIELD_DPS_FULL = (FPGA_STATUS & HAWK.FPGA_STATUS_DPS_FULL) >> HAWK.FPGA_STATUS_DPS_FULL_OFFSET
        FIELD_EVNT_OVLD = (FPGA_STATUS & HAWK.FPGA_STATUS_EVNT_OVLD) >> HAWK.FPGA_STATUS_EVNT_OVLD_OFFSET
        FIELD_TMU_BSY = (FPGA_STATUS & HAWK.FPGA_STATUS_TMU_BSY) >> HAWK.FPGA_STATUS_TMU_BSY_OFFSET
        FIELD_DPS_BSY = (FPGA_STATUS & HAWK.FPGA_STATUS_DPS_BSY) >> HAWK.FPGA_STATUS_DPS_BSY_OFFSET
        FIELD_MOD_BSY = (FPGA_STATUS & HAWK.FPGA_STATUS_MOD_BSY) >> HAWK.FPGA_STATUS_MOD_BSY_OFFSET

        return ['%16s%10s%17s%8s%12s%8s%8s%9s%9s%10s%8s%8s%8s' % (ltoa(FIELD_MULTI_MEAS_BUSY)[-1:],ltoa(FIELD_WAVE_BUSY)[-1:],ltoa(FIELD_PWR_OVLD_LATCHED)[-1:],ltoa(FIELD_DDR2_HF)[-1:],ltoa(FIELD_DDR2_RW_ERR)[-1:],ltoa(FIELD_PCL_ALM)[-1:],ltoa(FIELD_DPS_ALM)[-1:],ltoa(FIELD_PWR_OVLD)[-1:],ltoa(FIELD_DPS_FULL)[-1:],ltoa(FIELD_EVNT_OVLD)[-1:],ltoa(FIELD_TMU_BSY)[-1:],ltoa(FIELD_DPS_BSY)[-1:],ltoa(FIELD_MOD_BSY)[-1:])]

################################################################################
#
class GATE_EVENT_CONFIG:

    @staticmethod
    def description():
        return ['%6s%8s%8s' % ('M_CNT', 'EVNT_EN', 'EVNT_NO'),'%6s%8s%8s' % ('-----', '-------', '-------')]

    @staticmethod
    def decode(GATE_EVENT_CONFIG):

        FIELD_M_CNT = (GATE_EVENT_CONFIG & HAWK.GATE_EVENT_CONFIG_M_CNT) >> HAWK.GATE_EVENT_CONFIG_M_CNT_OFFSET
        FIELD_EVNT_EN = (GATE_EVENT_CONFIG & HAWK.GATE_EVENT_CONFIG_EVNT_EN) >> HAWK.GATE_EVENT_CONFIG_EVNT_EN_OFFSET
        FIELD_EVNT_NO = (GATE_EVENT_CONFIG & HAWK.GATE_EVENT_CONFIG_EVNT_NO) >> HAWK.GATE_EVENT_CONFIG_EVNT_NO_OFFSET

        return ['%6s%8s%8s' % (ltoa(FIELD_M_CNT)[-3:],ltoa(FIELD_EVNT_EN)[-1:],ltoa(FIELD_EVNT_NO)[-1:])]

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
class MEASURED_VALUE:

    @staticmethod
    def description():
        return ['%7s%6s%9s%10s%7s' % ('M_MODE', 'RANGE', 'ADC_OVLD', 'PCL_ERROR', 'M_VAL'),'%7s%6s%9s%10s%7s' % ('------', '-----', '--------', '---------', '------')]

    @staticmethod
    def decode(MEASURED_VALUE):

        FIELD_M_MODE = (MEASURED_VALUE & HAWK.MEASURED_VALUE_M_MODE) >> HAWK.MEASURED_VALUE_M_MODE_OFFSET
        FIELD_RANGE = (MEASURED_VALUE & HAWK.MEASURED_VALUE_RANGE) >> HAWK.MEASURED_VALUE_RANGE_OFFSET
        FIELD_ADC_OVLD = (MEASURED_VALUE & HAWK.MEASURED_VALUE_ADC_OVLD) >> HAWK.MEASURED_VALUE_ADC_OVLD_OFFSET
        FIELD_PCL_ERROR = (MEASURED_VALUE & HAWK.MEASURED_VALUE_PCL_ERROR) >> HAWK.MEASURED_VALUE_PCL_ERROR_OFFSET
        FIELD_M_VAL = (MEASURED_VALUE & HAWK.MEASURED_VALUE_M_VAL) >> HAWK.MEASURED_VALUE_M_VAL_OFFSET

        return ['%7s%6s%9s%10s%7s' % (ltoa(FIELD_M_MODE)[-1:],ltoa(FIELD_RANGE)[-1:],ltoa(FIELD_ADC_OVLD)[-1:],ltoa(FIELD_PCL_ERROR)[-1:],ltoa(FIELD_M_VAL)[-6:])]

################################################################################
#
class MEASURE_EVENTS_CONFIG:

    @staticmethod
    def description():
        return ['%11s%4s%11s%4s%11s%4s' % ('PVM_ENABLE', 'PVM', 'PCL_ENABLE', 'PCL', 'DPS_ENABLE', 'DPS'),'%11s%4s%11s%4s%11s%4s' % ('----------', '---', '----------', '---', '----------', '---')]

    @staticmethod
    def decode(MEASURE_EVENTS_CONFIG):

        FIELD_PVM_ENABLE = (MEASURE_EVENTS_CONFIG & HAWK.MEASURE_EVENTS_CONFIG_PVM_ENABLE) >> HAWK.MEASURE_EVENTS_CONFIG_PVM_ENABLE_OFFSET
        FIELD_PVM = (MEASURE_EVENTS_CONFIG & HAWK.MEASURE_EVENTS_CONFIG_PVM) >> HAWK.MEASURE_EVENTS_CONFIG_PVM_OFFSET
        FIELD_PCL_ENABLE = (MEASURE_EVENTS_CONFIG & HAWK.MEASURE_EVENTS_CONFIG_PCL_ENABLE) >> HAWK.MEASURE_EVENTS_CONFIG_PCL_ENABLE_OFFSET
        FIELD_PCL = (MEASURE_EVENTS_CONFIG & HAWK.MEASURE_EVENTS_CONFIG_PCL) >> HAWK.MEASURE_EVENTS_CONFIG_PCL_OFFSET
        FIELD_DPS_ENABLE = (MEASURE_EVENTS_CONFIG & HAWK.MEASURE_EVENTS_CONFIG_DPS_ENABLE) >> HAWK.MEASURE_EVENTS_CONFIG_DPS_ENABLE_OFFSET
        FIELD_DPS = (MEASURE_EVENTS_CONFIG & HAWK.MEASURE_EVENTS_CONFIG_DPS) >> HAWK.MEASURE_EVENTS_CONFIG_DPS_OFFSET

        return ['%11s%4s%11s%4s%11s%4s' % (ltoa(FIELD_PVM_ENABLE)[-1:],ltoa(FIELD_PVM)[-1:],ltoa(FIELD_PCL_ENABLE)[-1:],ltoa(FIELD_PCL)[-1:],ltoa(FIELD_DPS_ENABLE)[-1:],ltoa(FIELD_DPS)[-1:])]

################################################################################
#
class MEASURE_EVENTS_COUNT:

    @staticmethod
    def description():
        return ['%8s%5s%9s' % ('GATE_EN', 'LOOP', 'LOOP_CNT'),'%8s%5s%9s' % ('-------', '----', '--------')]

    @staticmethod
    def decode(MEASURE_EVENTS_COUNT):

        FIELD_GATE_EN = (MEASURE_EVENTS_COUNT & HAWK.MEASURE_EVENTS_COUNT_GATE_EN) >> HAWK.MEASURE_EVENTS_COUNT_GATE_EN_OFFSET
        FIELD_LOOP = (MEASURE_EVENTS_COUNT & HAWK.MEASURE_EVENTS_COUNT_LOOP) >> HAWK.MEASURE_EVENTS_COUNT_LOOP_OFFSET
        FIELD_LOOP_CNT = (MEASURE_EVENTS_COUNT & HAWK.MEASURE_EVENTS_COUNT_LOOP_CNT) >> HAWK.MEASURE_EVENTS_COUNT_LOOP_CNT_OFFSET

        return ['%8s%5s%9s' % (ltoa(FIELD_GATE_EN)[-1:],ltoa(FIELD_LOOP)[-1:],ltoa(FIELD_LOOP_CNT)[-3:])]

################################################################################
#
class MEAS_BUF_POINTER:

    @staticmethod
    def description():
        return ['%9s%8s' % ('OVERFLOW', 'POINTER'),'%9s%8s' % ('--------', '-------')]

    @staticmethod
    def decode(MEAS_BUF_POINTER):

        FIELD_OVERFLOW = (MEAS_BUF_POINTER & HAWK.MEAS_BUF_POINTER_OVERFLOW) >> HAWK.MEAS_BUF_POINTER_OVERFLOW_OFFSET
        FIELD_POINTER = (MEAS_BUF_POINTER & HAWK.MEAS_BUF_POINTER_POINTER) >> HAWK.MEAS_BUF_POINTER_POINTER_OFFSET

        return ['%9s%8s' % (ltoa(FIELD_OVERFLOW)[-1:],ltoa(FIELD_POINTER)[-4:])]

################################################################################
#
class PCL0_CONFIG:

    @staticmethod
    def description():
        return ['%7s%7s%6s%6s%7s%8s%8s' % ('LO_CON', 'HI_CON', 'LO_EN', 'HI_EN', 'SEL_Q4', 'CON_SNS', 'CON_FRC'),'%7s%7s%6s%6s%7s%8s%8s' % ('------', '------', '-----', '-----', '------', '-------', '-------')]

    @staticmethod
    def decode(PCL0_CONFIG):

        FIELD_LO_CON = (PCL0_CONFIG & HAWK.PCL0_CONFIG_LO_CON) >> HAWK.PCL0_CONFIG_LO_CON_OFFSET
        FIELD_HI_CON = (PCL0_CONFIG & HAWK.PCL0_CONFIG_HI_CON) >> HAWK.PCL0_CONFIG_HI_CON_OFFSET
        FIELD_LO_EN = (PCL0_CONFIG & HAWK.PCL0_CONFIG_LO_EN) >> HAWK.PCL0_CONFIG_LO_EN_OFFSET
        FIELD_HI_EN = (PCL0_CONFIG & HAWK.PCL0_CONFIG_HI_EN) >> HAWK.PCL0_CONFIG_HI_EN_OFFSET
        FIELD_SEL_Q4 = (PCL0_CONFIG & HAWK.PCL0_CONFIG_SEL_Q4) >> HAWK.PCL0_CONFIG_SEL_Q4_OFFSET
        FIELD_CON_SNS = (PCL0_CONFIG & HAWK.PCL0_CONFIG_CON_SNS) >> HAWK.PCL0_CONFIG_CON_SNS_OFFSET
        FIELD_CON_FRC = (PCL0_CONFIG & HAWK.PCL0_CONFIG_CON_FRC) >> HAWK.PCL0_CONFIG_CON_FRC_OFFSET

        return ['%7s%7s%6s%6s%7s%8s%8s' % (ltoa(FIELD_LO_CON)[-1:],ltoa(FIELD_HI_CON)[-1:],ltoa(FIELD_LO_EN)[-1:],ltoa(FIELD_HI_EN)[-1:],ltoa(FIELD_SEL_Q4)[-1:],ltoa(FIELD_CON_SNS)[-1:],ltoa(FIELD_CON_FRC)[-1:])]

################################################################################
#
class PCL1_CONFIG:

    @staticmethod
    def description():
        return ['%7s%7s%6s%6s%7s%8s%8s' % ('LO_CON', 'HI_CON', 'LO_EN', 'HI_EN', 'SEL_Q4', 'CON_SNS', 'CON_FRC'),'%7s%7s%6s%6s%7s%8s%8s' % ('------', '------', '-----', '-----', '------', '-------', '-------')]

    @staticmethod
    def decode(PCL1_CONFIG):

        FIELD_LO_CON = (PCL1_CONFIG & HAWK.PCL1_CONFIG_LO_CON) >> HAWK.PCL1_CONFIG_LO_CON_OFFSET
        FIELD_HI_CON = (PCL1_CONFIG & HAWK.PCL1_CONFIG_HI_CON) >> HAWK.PCL1_CONFIG_HI_CON_OFFSET
        FIELD_LO_EN = (PCL1_CONFIG & HAWK.PCL1_CONFIG_LO_EN) >> HAWK.PCL1_CONFIG_LO_EN_OFFSET
        FIELD_HI_EN = (PCL1_CONFIG & HAWK.PCL1_CONFIG_HI_EN) >> HAWK.PCL1_CONFIG_HI_EN_OFFSET
        FIELD_SEL_Q4 = (PCL1_CONFIG & HAWK.PCL1_CONFIG_SEL_Q4) >> HAWK.PCL1_CONFIG_SEL_Q4_OFFSET
        FIELD_CON_SNS = (PCL1_CONFIG & HAWK.PCL1_CONFIG_CON_SNS) >> HAWK.PCL1_CONFIG_CON_SNS_OFFSET
        FIELD_CON_FRC = (PCL1_CONFIG & HAWK.PCL1_CONFIG_CON_FRC) >> HAWK.PCL1_CONFIG_CON_FRC_OFFSET

        return ['%7s%7s%6s%6s%7s%8s%8s' % (ltoa(FIELD_LO_CON)[-1:],ltoa(FIELD_HI_CON)[-1:],ltoa(FIELD_LO_EN)[-1:],ltoa(FIELD_HI_EN)[-1:],ltoa(FIELD_SEL_Q4)[-1:],ltoa(FIELD_CON_SNS)[-1:],ltoa(FIELD_CON_FRC)[-1:])]

################################################################################
#
class PCL_ADC_CONFIG:

    @staticmethod
    def description():
        return ['%6s%4s' % ('RANGE', 'OS'),'%6s%4s' % ('-----', '---')]

    @staticmethod
    def decode(PCL_ADC_CONFIG):

        FIELD_RANGE = (PCL_ADC_CONFIG & HAWK.PCL_ADC_CONFIG_RANGE) >> HAWK.PCL_ADC_CONFIG_RANGE_OFFSET
        FIELD_OS = (PCL_ADC_CONFIG & HAWK.PCL_ADC_CONFIG_OS) >> HAWK.PCL_ADC_CONFIG_OS_OFFSET

        return ['%6s%4s' % (ltoa(FIELD_RANGE)[-1:],ltoa(FIELD_OS)[-1:])]

################################################################################
#
class PCL_ALARM:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % ('ALM9', 'ALM8', 'ALM7', 'ALM6', 'ALM5', 'ALM4', 'ALM3', 'ALM2', 'ALM1', 'ALM0'),'%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % ('----', '----', '----', '----', '----', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(PCL_ALARM):

        FIELD_ALM9 = (PCL_ALARM & HAWK.PCL_ALARM_ALM9) >> HAWK.PCL_ALARM_ALM9_OFFSET
        FIELD_ALM8 = (PCL_ALARM & HAWK.PCL_ALARM_ALM8) >> HAWK.PCL_ALARM_ALM8_OFFSET
        FIELD_ALM7 = (PCL_ALARM & HAWK.PCL_ALARM_ALM7) >> HAWK.PCL_ALARM_ALM7_OFFSET
        FIELD_ALM6 = (PCL_ALARM & HAWK.PCL_ALARM_ALM6) >> HAWK.PCL_ALARM_ALM6_OFFSET
        FIELD_ALM5 = (PCL_ALARM & HAWK.PCL_ALARM_ALM5) >> HAWK.PCL_ALARM_ALM5_OFFSET
        FIELD_ALM4 = (PCL_ALARM & HAWK.PCL_ALARM_ALM4) >> HAWK.PCL_ALARM_ALM4_OFFSET
        FIELD_ALM3 = (PCL_ALARM & HAWK.PCL_ALARM_ALM3) >> HAWK.PCL_ALARM_ALM3_OFFSET
        FIELD_ALM2 = (PCL_ALARM & HAWK.PCL_ALARM_ALM2) >> HAWK.PCL_ALARM_ALM2_OFFSET
        FIELD_ALM1 = (PCL_ALARM & HAWK.PCL_ALARM_ALM1) >> HAWK.PCL_ALARM_ALM1_OFFSET
        FIELD_ALM0 = (PCL_ALARM & HAWK.PCL_ALARM_ALM0) >> HAWK.PCL_ALARM_ALM0_OFFSET

        return ['%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % (ltoa(FIELD_ALM9)[-1:],ltoa(FIELD_ALM8)[-1:],ltoa(FIELD_ALM7)[-1:],ltoa(FIELD_ALM6)[-1:],ltoa(FIELD_ALM5)[-1:],ltoa(FIELD_ALM4)[-1:],ltoa(FIELD_ALM3)[-1:],ltoa(FIELD_ALM2)[-1:],ltoa(FIELD_ALM1)[-1:],ltoa(FIELD_ALM0)[-1:])]

################################################################################
#
class PCL_CONNECT:

    @staticmethod
    def description():
        return ['%8s%7s%8s%8s%8s%9s' % ('PCL_SEL', 'ENABLE', 'CON_SNS', 'CON_FRC', 'CONNECT', 'PCL_MODE'),'%8s%7s%8s%8s%8s%9s' % ('-------', '------', '-------', '-------', '-------', '--------')]

    @staticmethod
    def decode(PCL_CONNECT):

        FIELD_PCL_SEL = (PCL_CONNECT & HAWK.PCL_CONNECT_PCL_SEL) >> HAWK.PCL_CONNECT_PCL_SEL_OFFSET
        FIELD_ENABLE = (PCL_CONNECT & HAWK.PCL_CONNECT_ENABLE) >> HAWK.PCL_CONNECT_ENABLE_OFFSET
        FIELD_CON_SNS = (PCL_CONNECT & HAWK.PCL_CONNECT_CON_SNS) >> HAWK.PCL_CONNECT_CON_SNS_OFFSET
        FIELD_CON_FRC = (PCL_CONNECT & HAWK.PCL_CONNECT_CON_FRC) >> HAWK.PCL_CONNECT_CON_FRC_OFFSET
        FIELD_CONNECT = (PCL_CONNECT & HAWK.PCL_CONNECT_CONNECT) >> HAWK.PCL_CONNECT_CONNECT_OFFSET
        FIELD_PCL_MODE = (PCL_CONNECT & HAWK.PCL_CONNECT_PCL_MODE) >> HAWK.PCL_CONNECT_PCL_MODE_OFFSET

        return ['%8s%7s%8s%8s%8s%9s' % (ltoa(FIELD_PCL_SEL)[-1:],ltoa(FIELD_ENABLE)[-1:],ltoa(FIELD_CON_SNS)[-1:],ltoa(FIELD_CON_FRC)[-1:],ltoa(FIELD_CONNECT)[-1:],ltoa(FIELD_PCL_MODE)[-1:])]

################################################################################
#
class PCL_INTERNAL:

    @staticmethod
    def description():
        return ['%8s%9s' % ('CON_PCL', 'CON_STAT'),'%8s%9s' % ('-------', '--------')]

    @staticmethod
    def decode(PCL_INTERNAL):

        FIELD_CON_PCL = (PCL_INTERNAL & HAWK.PCL_INTERNAL_CON_PCL) >> HAWK.PCL_INTERNAL_CON_PCL_OFFSET
        FIELD_CON_STAT = (PCL_INTERNAL & HAWK.PCL_INTERNAL_CON_STAT) >> HAWK.PCL_INTERNAL_CON_STAT_OFFSET

        return ['%8s%9s' % (ltoa(FIELD_CON_PCL)[-1:],ltoa(FIELD_CON_STAT)[-1:])]

################################################################################
#
class PCL_LEV_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_LEV_GAIN):

        FIELD_VAL = (PCL_LEV_GAIN & HAWK.PCL_LEV_GAIN_VAL) >> HAWK.PCL_LEV_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_LEV_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_LEV_OFFSET):

        FIELD_VAL = (PCL_LEV_OFFSET & HAWK.PCL_LEV_OFFSET_VAL) >> HAWK.PCL_LEV_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_MEASURE_CONFIG:

    @staticmethod
    def description():
        return ['%10s%10s%14s' % ('STORE_ALL', 'AVG_COUNT', 'SAMPLE_PERIOD'),'%10s%10s%14s' % ('---------', '---------', '-------------')]

    @staticmethod
    def decode(PCL_MEASURE_CONFIG):

        FIELD_STORE_ALL = (PCL_MEASURE_CONFIG & HAWK.PCL_MEASURE_CONFIG_STORE_ALL) >> HAWK.PCL_MEASURE_CONFIG_STORE_ALL_OFFSET
        FIELD_AVG_COUNT = (PCL_MEASURE_CONFIG & HAWK.PCL_MEASURE_CONFIG_AVG_COUNT) >> HAWK.PCL_MEASURE_CONFIG_AVG_COUNT_OFFSET
        FIELD_SAMPLE_PERIOD = (PCL_MEASURE_CONFIG & HAWK.PCL_MEASURE_CONFIG_SAMPLE_PERIOD) >> HAWK.PCL_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET

        return ['%10s%10s%14s' % (ltoa(FIELD_STORE_ALL)[-1:],ltoa(FIELD_AVG_COUNT)[-1:],ltoa(FIELD_SAMPLE_PERIOD)[-2:])]

################################################################################
#
class PCL_Q2_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_Q2_GAIN):

        FIELD_VAL = (PCL_Q2_GAIN & HAWK.PCL_Q2_GAIN_VAL) >> HAWK.PCL_Q2_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_Q2_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_Q2_OFFSET):

        FIELD_VAL = (PCL_Q2_OFFSET & HAWK.PCL_Q2_OFFSET_VAL) >> HAWK.PCL_Q2_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_Q4_HI_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_Q4_HI_GAIN):

        FIELD_VAL = (PCL_Q4_HI_GAIN & HAWK.PCL_Q4_HI_GAIN_VAL) >> HAWK.PCL_Q4_HI_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_Q4_HI_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_Q4_HI_OFFSET):

        FIELD_VAL = (PCL_Q4_HI_OFFSET & HAWK.PCL_Q4_HI_OFFSET_VAL) >> HAWK.PCL_Q4_HI_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_Q4_LO_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_Q4_LO_GAIN):

        FIELD_VAL = (PCL_Q4_LO_GAIN & HAWK.PCL_Q4_LO_GAIN_VAL) >> HAWK.PCL_Q4_LO_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_Q4_LO_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_Q4_LO_OFFSET):

        FIELD_VAL = (PCL_Q4_LO_OFFSET & HAWK.PCL_Q4_LO_OFFSET_VAL) >> HAWK.PCL_Q4_LO_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_SETTLING_DELAY:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(PCL_SETTLING_DELAY):

        FIELD_VAL = (PCL_SETTLING_DELAY & HAWK.PCL_SETTLING_DELAY_VAL) >> HAWK.PCL_SETTLING_DELAY_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PCL_SET_CURRENT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_SET_CURRENT):

        FIELD_VAL = (PCL_SET_CURRENT & HAWK.PCL_SET_CURRENT_VAL) >> HAWK.PCL_SET_CURRENT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_SET_LEVEL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_SET_LEVEL):

        FIELD_VAL = (PCL_SET_LEVEL & HAWK.PCL_SET_LEVEL_VAL) >> HAWK.PCL_SET_LEVEL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_STATUS:

    @staticmethod
    def description():
        return ['%11s%11s%13s%7s%7s%9s%4s' % ('TSD_HI_LEV', 'TSD_LO_LEV', 'PCL_OLVD_LEV', 'TSD_HI', 'TSD_LO', 'PCL_OVLD', 'ALM'),'%11s%11s%13s%7s%7s%9s%4s' % ('----------', '----------', '------------', '------', '------', '--------', '---')]

    @staticmethod
    def decode(PCL_STATUS):

        FIELD_TSD_HI_LEV = (PCL_STATUS & HAWK.PCL_STATUS_TSD_HI_LEV) >> HAWK.PCL_STATUS_TSD_HI_LEV_OFFSET
        FIELD_TSD_LO_LEV = (PCL_STATUS & HAWK.PCL_STATUS_TSD_LO_LEV) >> HAWK.PCL_STATUS_TSD_LO_LEV_OFFSET
        FIELD_PCL_OLVD_LEV = (PCL_STATUS & HAWK.PCL_STATUS_PCL_OLVD_LEV) >> HAWK.PCL_STATUS_PCL_OLVD_LEV_OFFSET
        FIELD_TSD_HI = (PCL_STATUS & HAWK.PCL_STATUS_TSD_HI) >> HAWK.PCL_STATUS_TSD_HI_OFFSET
        FIELD_TSD_LO = (PCL_STATUS & HAWK.PCL_STATUS_TSD_LO) >> HAWK.PCL_STATUS_TSD_LO_OFFSET
        FIELD_PCL_OVLD = (PCL_STATUS & HAWK.PCL_STATUS_PCL_OVLD) >> HAWK.PCL_STATUS_PCL_OVLD_OFFSET
        FIELD_ALM = (PCL_STATUS & HAWK.PCL_STATUS_ALM) >> HAWK.PCL_STATUS_ALM_OFFSET

        return ['%11s%11s%13s%7s%7s%9s%4s' % (ltoa(FIELD_TSD_HI_LEV)[-1:],ltoa(FIELD_TSD_LO_LEV)[-1:],ltoa(FIELD_PCL_OLVD_LEV)[-1:],ltoa(FIELD_TSD_HI)[-1:],ltoa(FIELD_TSD_LO)[-1:],ltoa(FIELD_PCL_OVLD)[-1:],ltoa(FIELD_ALM)[-1:])]

################################################################################
#
class PCL_VPROT_POS_GAIN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_VPROT_POS_GAIN):

        FIELD_VAL = (PCL_VPROT_POS_GAIN & HAWK.PCL_VPROT_POS_GAIN_VAL) >> HAWK.PCL_VPROT_POS_GAIN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PCL_VPROT_POS_OFFSET:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PCL_VPROT_POS_OFFSET):

        FIELD_VAL = (PCL_VPROT_POS_OFFSET & HAWK.PCL_VPROT_POS_OFFSET_VAL) >> HAWK.PCL_VPROT_POS_OFFSET_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PORT_EXP1:

    @staticmethod
    def description():
        return ['%12s%12s%17s%12s%11s%11s%12s%17s%17s%17s%17s%17s%17s%17s%17s%17s%17s%12s%11s%17s%17s%17s%17s%12s%17s%11s' % ('PCL1_SEL_Q4', 'PCL1_HI_CON', 'PCL1_CON_FRC_CH0', 'PCL1_LO_CON', 'PCL0_HI_EN', 'PCL1_LO_EN', 'PCL0_HI_CON', 'PCL0_CON_FRC_CH2', 'PCL0_CON_FRC_CH1', 'PCL0_CON_FRC_CH3', 'PCL1_CON_FRC_CH1', 'PCL1_CON_FRC_CH2', 'PCL1_CON_SNS_CH1', 'PCL1_CON_SNS_CH0', 'PCL1_CON_SNS_CH2', 'PCL1_CON_FRC_CH3', 'PCL1_CON_SNS_CH3', 'PCL0_SEL_Q4', 'PCL0_LO_EN', 'PCL0_CON_SNS_CH2', 'PCL0_CON_SNS_CH3', 'PCL0_CON_SNS_CH1', 'PCL0_CON_SNS_CH0', 'PCL0_LO_CON', 'PCL0_CON_FRC_CH0', 'PCL1_HI_EN'),'%12s%12s%17s%12s%11s%11s%12s%17s%17s%17s%17s%17s%17s%17s%17s%17s%17s%12s%11s%17s%17s%17s%17s%12s%17s%11s' % ('-----------', '-----------', '----------------', '-----------', '----------', '----------', '-----------', '----------------', '----------------', '----------------', '----------------', '----------------', '----------------', '----------------', '----------------', '----------------', '----------------', '-----------', '----------', '----------------', '----------------', '----------------', '----------------', '-----------', '----------------', '----------')]

    @staticmethod
    def decode(PORT_EXP1):

        FIELD_PCL1_SEL_Q4 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_SEL_Q4) >> HAWK.PORT_EXP1_PCL1_SEL_Q4_OFFSET
        FIELD_PCL1_HI_CON = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_HI_CON) >> HAWK.PORT_EXP1_PCL1_HI_CON_OFFSET
        FIELD_PCL1_CON_FRC_CH0 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_FRC_CH0) >> HAWK.PORT_EXP1_PCL1_CON_FRC_CH0_OFFSET
        FIELD_PCL1_LO_CON = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_LO_CON) >> HAWK.PORT_EXP1_PCL1_LO_CON_OFFSET
        FIELD_PCL0_HI_EN = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_HI_EN) >> HAWK.PORT_EXP1_PCL0_HI_EN_OFFSET
        FIELD_PCL1_LO_EN = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_LO_EN) >> HAWK.PORT_EXP1_PCL1_LO_EN_OFFSET
        FIELD_PCL0_HI_CON = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_HI_CON) >> HAWK.PORT_EXP1_PCL0_HI_CON_OFFSET
        FIELD_PCL0_CON_FRC_CH2 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_FRC_CH2) >> HAWK.PORT_EXP1_PCL0_CON_FRC_CH2_OFFSET
        FIELD_PCL0_CON_FRC_CH1 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_FRC_CH1) >> HAWK.PORT_EXP1_PCL0_CON_FRC_CH1_OFFSET
        FIELD_PCL0_CON_FRC_CH3 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_FRC_CH3) >> HAWK.PORT_EXP1_PCL0_CON_FRC_CH3_OFFSET
        FIELD_PCL1_CON_FRC_CH1 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_FRC_CH1) >> HAWK.PORT_EXP1_PCL1_CON_FRC_CH1_OFFSET
        FIELD_PCL1_CON_FRC_CH2 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_FRC_CH2) >> HAWK.PORT_EXP1_PCL1_CON_FRC_CH2_OFFSET
        FIELD_PCL1_CON_SNS_CH1 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_SNS_CH1) >> HAWK.PORT_EXP1_PCL1_CON_SNS_CH1_OFFSET
        FIELD_PCL1_CON_SNS_CH0 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_SNS_CH0) >> HAWK.PORT_EXP1_PCL1_CON_SNS_CH0_OFFSET
        FIELD_PCL1_CON_SNS_CH2 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_SNS_CH2) >> HAWK.PORT_EXP1_PCL1_CON_SNS_CH2_OFFSET
        FIELD_PCL1_CON_FRC_CH3 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_FRC_CH3) >> HAWK.PORT_EXP1_PCL1_CON_FRC_CH3_OFFSET
        FIELD_PCL1_CON_SNS_CH3 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_CON_SNS_CH3) >> HAWK.PORT_EXP1_PCL1_CON_SNS_CH3_OFFSET
        FIELD_PCL0_SEL_Q4 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_SEL_Q4) >> HAWK.PORT_EXP1_PCL0_SEL_Q4_OFFSET
        FIELD_PCL0_LO_EN = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_LO_EN) >> HAWK.PORT_EXP1_PCL0_LO_EN_OFFSET
        FIELD_PCL0_CON_SNS_CH2 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_SNS_CH2) >> HAWK.PORT_EXP1_PCL0_CON_SNS_CH2_OFFSET
        FIELD_PCL0_CON_SNS_CH3 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_SNS_CH3) >> HAWK.PORT_EXP1_PCL0_CON_SNS_CH3_OFFSET
        FIELD_PCL0_CON_SNS_CH1 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_SNS_CH1) >> HAWK.PORT_EXP1_PCL0_CON_SNS_CH1_OFFSET
        FIELD_PCL0_CON_SNS_CH0 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_SNS_CH0) >> HAWK.PORT_EXP1_PCL0_CON_SNS_CH0_OFFSET
        FIELD_PCL0_LO_CON = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_LO_CON) >> HAWK.PORT_EXP1_PCL0_LO_CON_OFFSET
        FIELD_PCL0_CON_FRC_CH0 = (PORT_EXP1 & HAWK.PORT_EXP1_PCL0_CON_FRC_CH0) >> HAWK.PORT_EXP1_PCL0_CON_FRC_CH0_OFFSET
        FIELD_PCL1_HI_EN = (PORT_EXP1 & HAWK.PORT_EXP1_PCL1_HI_EN) >> HAWK.PORT_EXP1_PCL1_HI_EN_OFFSET

        return ['%12s%12s%17s%12s%11s%11s%12s%17s%17s%17s%17s%17s%17s%17s%17s%17s%17s%12s%11s%17s%17s%17s%17s%12s%17s%11s' % (ltoa(FIELD_PCL1_SEL_Q4)[-1:],ltoa(FIELD_PCL1_HI_CON)[-1:],ltoa(FIELD_PCL1_CON_FRC_CH0)[-1:],ltoa(FIELD_PCL1_LO_CON)[-1:],ltoa(FIELD_PCL0_HI_EN)[-1:],ltoa(FIELD_PCL1_LO_EN)[-1:],ltoa(FIELD_PCL0_HI_CON)[-1:],ltoa(FIELD_PCL0_CON_FRC_CH2)[-1:],ltoa(FIELD_PCL0_CON_FRC_CH1)[-1:],ltoa(FIELD_PCL0_CON_FRC_CH3)[-1:],ltoa(FIELD_PCL1_CON_FRC_CH1)[-1:],ltoa(FIELD_PCL1_CON_FRC_CH2)[-1:],ltoa(FIELD_PCL1_CON_SNS_CH1)[-1:],ltoa(FIELD_PCL1_CON_SNS_CH0)[-1:],ltoa(FIELD_PCL1_CON_SNS_CH2)[-1:],ltoa(FIELD_PCL1_CON_FRC_CH3)[-1:],ltoa(FIELD_PCL1_CON_SNS_CH3)[-1:],ltoa(FIELD_PCL0_SEL_Q4)[-1:],ltoa(FIELD_PCL0_LO_EN)[-1:],ltoa(FIELD_PCL0_CON_SNS_CH2)[-1:],ltoa(FIELD_PCL0_CON_SNS_CH3)[-1:],ltoa(FIELD_PCL0_CON_SNS_CH1)[-1:],ltoa(FIELD_PCL0_CON_SNS_CH0)[-1:],ltoa(FIELD_PCL0_LO_CON)[-1:],ltoa(FIELD_PCL0_CON_FRC_CH0)[-1:],ltoa(FIELD_PCL1_HI_EN)[-1:])]

################################################################################
#
class PORT_EXP2:

    @staticmethod
    def description():
        return ['%7s%5s%12s%12s%12s%12s%12s%12s%12s%12s%12s' % ('CON_BP', 'CBIT', 'DPS_CON_CAL', 'PVM_BYPASS3', 'PVM_BYPASS6', 'PVM_BYPASS4', 'PVM_BYPASS7', 'PVM_BYPASS1', 'PVM_BYPASS0', 'PVM_BYPASS2', 'PVM_BYPASS5'),'%7s%5s%12s%12s%12s%12s%12s%12s%12s%12s%12s' % ('------', '----', '-----------', '-----------', '-----------', '-----------', '-----------', '-----------', '-----------', '-----------', '-----------')]

    @staticmethod
    def decode(PORT_EXP2):

        FIELD_CON_BP = (PORT_EXP2 & HAWK.PORT_EXP2_CON_BP) >> HAWK.PORT_EXP2_CON_BP_OFFSET
        FIELD_CBIT = (PORT_EXP2 & HAWK.PORT_EXP2_CBIT) >> HAWK.PORT_EXP2_CBIT_OFFSET
        FIELD_DPS_CON_CAL = (PORT_EXP2 & HAWK.PORT_EXP2_DPS_CON_CAL) >> HAWK.PORT_EXP2_DPS_CON_CAL_OFFSET
        FIELD_PVM_BYPASS3 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS3) >> HAWK.PORT_EXP2_PVM_BYPASS3_OFFSET
        FIELD_PVM_BYPASS6 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS6) >> HAWK.PORT_EXP2_PVM_BYPASS6_OFFSET
        FIELD_PVM_BYPASS4 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS4) >> HAWK.PORT_EXP2_PVM_BYPASS4_OFFSET
        FIELD_PVM_BYPASS7 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS7) >> HAWK.PORT_EXP2_PVM_BYPASS7_OFFSET
        FIELD_PVM_BYPASS1 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS1) >> HAWK.PORT_EXP2_PVM_BYPASS1_OFFSET
        FIELD_PVM_BYPASS0 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS0) >> HAWK.PORT_EXP2_PVM_BYPASS0_OFFSET
        FIELD_PVM_BYPASS2 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS2) >> HAWK.PORT_EXP2_PVM_BYPASS2_OFFSET
        FIELD_PVM_BYPASS5 = (PORT_EXP2 & HAWK.PORT_EXP2_PVM_BYPASS5) >> HAWK.PORT_EXP2_PVM_BYPASS5_OFFSET

        return ['%7s%5s%12s%12s%12s%12s%12s%12s%12s%12s%12s' % (ltoa(FIELD_CON_BP)[-2:],ltoa(FIELD_CBIT)[-2:],ltoa(FIELD_DPS_CON_CAL)[-2:],ltoa(FIELD_PVM_BYPASS3)[-1:],ltoa(FIELD_PVM_BYPASS6)[-1:],ltoa(FIELD_PVM_BYPASS4)[-1:],ltoa(FIELD_PVM_BYPASS7)[-1:],ltoa(FIELD_PVM_BYPASS1)[-1:],ltoa(FIELD_PVM_BYPASS0)[-1:],ltoa(FIELD_PVM_BYPASS2)[-1:],ltoa(FIELD_PVM_BYPASS5)[-1:])]

################################################################################
#
class PVM_LOOP_DATA:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(PVM_LOOP_DATA):

        FIELD_VAL = (PVM_LOOP_DATA & HAWK.PVM_LOOP_DATA_VAL) >> HAWK.PVM_LOOP_DATA_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class PVM_MEASURE_CONFIG:

    @staticmethod
    def description():
        return ['%10s%9s%5s%10s%10s%14s' % ('STORE_ALL', 'LOOPBACK', 'NULL', 'AUTO_NULL', 'AVG_COUNT', 'SAMPLE_PERIOD'),'%10s%9s%5s%10s%10s%14s' % ('---------', '--------', '----', '---------', '---------', '-------------')]

    @staticmethod
    def decode(PVM_MEASURE_CONFIG):

        FIELD_STORE_ALL = (PVM_MEASURE_CONFIG & HAWK.PVM_MEASURE_CONFIG_STORE_ALL) >> HAWK.PVM_MEASURE_CONFIG_STORE_ALL_OFFSET
        FIELD_LOOPBACK = (PVM_MEASURE_CONFIG & HAWK.PVM_MEASURE_CONFIG_LOOPBACK) >> HAWK.PVM_MEASURE_CONFIG_LOOPBACK_OFFSET
        FIELD_NULL = (PVM_MEASURE_CONFIG & HAWK.PVM_MEASURE_CONFIG_NULL) >> HAWK.PVM_MEASURE_CONFIG_NULL_OFFSET
        FIELD_AUTO_NULL = (PVM_MEASURE_CONFIG & HAWK.PVM_MEASURE_CONFIG_AUTO_NULL) >> HAWK.PVM_MEASURE_CONFIG_AUTO_NULL_OFFSET
        FIELD_AVG_COUNT = (PVM_MEASURE_CONFIG & HAWK.PVM_MEASURE_CONFIG_AVG_COUNT) >> HAWK.PVM_MEASURE_CONFIG_AVG_COUNT_OFFSET
        FIELD_SAMPLE_PERIOD = (PVM_MEASURE_CONFIG & HAWK.PVM_MEASURE_CONFIG_SAMPLE_PERIOD) >> HAWK.PVM_MEASURE_CONFIG_SAMPLE_PERIOD_OFFSET

        return ['%10s%9s%5s%10s%10s%14s' % (ltoa(FIELD_STORE_ALL)[-1:],ltoa(FIELD_LOOPBACK)[-1:],ltoa(FIELD_NULL)[-1:],ltoa(FIELD_AUTO_NULL)[-1:],ltoa(FIELD_AVG_COUNT)[-1:],ltoa(FIELD_SAMPLE_PERIOD)[-2:])]

################################################################################
#
class PVM_SETTLING_DELAY:

    @staticmethod
    def description():
        return ['%5s%6s%4s' % ('MANU', 'RANGE', 'VAL'),'%5s%6s%4s' % ('----', '-----', '---')]

    @staticmethod
    def decode(PVM_SETTLING_DELAY):

        FIELD_MANU = (PVM_SETTLING_DELAY & HAWK.PVM_SETTLING_DELAY_MANU) >> HAWK.PVM_SETTLING_DELAY_MANU_OFFSET
        FIELD_RANGE = (PVM_SETTLING_DELAY & HAWK.PVM_SETTLING_DELAY_RANGE) >> HAWK.PVM_SETTLING_DELAY_RANGE_OFFSET
        FIELD_VAL = (PVM_SETTLING_DELAY & HAWK.PVM_SETTLING_DELAY_VAL) >> HAWK.PVM_SETTLING_DELAY_VAL_OFFSET

        return ['%5s%6s%4s' % (ltoa(FIELD_MANU)[-1:],ltoa(FIELD_RANGE)[-1:],ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class PWR_BLK0:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_BLK0):

        FIELD_VAL = (PWR_BLK0 & HAWK.PWR_BLK0_VAL) >> HAWK.PWR_BLK0_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_BLK1:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_BLK1):

        FIELD_VAL = (PWR_BLK1 & HAWK.PWR_BLK1_VAL) >> HAWK.PWR_BLK1_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_BLK2:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_BLK2):

        FIELD_VAL = (PWR_BLK2 & HAWK.PWR_BLK2_VAL) >> HAWK.PWR_BLK2_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_BLK3:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_BLK3):

        FIELD_VAL = (PWR_BLK3 & HAWK.PWR_BLK3_VAL) >> HAWK.PWR_BLK3_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_BLK4:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_BLK4):

        FIELD_VAL = (PWR_BLK4 & HAWK.PWR_BLK4_VAL) >> HAWK.PWR_BLK4_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_CUR_FPGA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_CUR_FPGA):

        FIELD_VAL = (PWR_CUR_FPGA & HAWK.PWR_CUR_FPGA_VAL) >> HAWK.PWR_CUR_FPGA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_LIMIT:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_LIMIT):

        FIELD_VAL = (PWR_LIMIT & HAWK.PWR_LIMIT_VAL) >> HAWK.PWR_LIMIT_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_LIMIT_CODE:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_LIMIT_CODE):

        FIELD_VAL = (PWR_LIMIT_CODE & HAWK.PWR_LIMIT_CODE_VAL) >> HAWK.PWR_LIMIT_CODE_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class PWR_OTHER_FPGA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(PWR_OTHER_FPGA):

        FIELD_VAL = (PWR_OTHER_FPGA & HAWK.PWR_OTHER_FPGA_VAL) >> HAWK.PWR_OTHER_FPGA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class READ_HW_REGISTER:

    @staticmethod
    def description():
        return ['%18s%5s' % ('BLK_SHADOW_UPDATE', 'ADDR'),'%18s%5s' % ('-----------------', '----')]

    @staticmethod
    def decode(READ_HW_REGISTER):

        FIELD_BLK_SHADOW_UPDATE = (READ_HW_REGISTER & HAWK.READ_HW_REGISTER_BLK_SHADOW_UPDATE) >> HAWK.READ_HW_REGISTER_BLK_SHADOW_UPDATE_OFFSET
        FIELD_ADDR = (READ_HW_REGISTER & HAWK.READ_HW_REGISTER_ADDR) >> HAWK.READ_HW_REGISTER_ADDR_OFFSET

        return ['%18s%5s' % (ltoa(FIELD_BLK_SHADOW_UPDATE)[-1:],ltoa(FIELD_ADDR)[-3:])]

################################################################################
#
class RESET_AD5560:

    @staticmethod
    def description():
        return ['%6s' % ('RESET',),'%6s' % ('-----',)]

    @staticmethod
    def decode(RESET_AD5560):

        FIELD_RESET = (RESET_AD5560 & HAWK.RESET_AD5560_RESET) >> HAWK.RESET_AD5560_RESET_OFFSET

        return ['%6s' % (ltoa(FIELD_RESET)[-1:])]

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
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SEG_DIAG):

        FIELD_VAL = (SEG_DIAG & HAWK.SEG_DIAG_VAL) >> HAWK.SEG_DIAG_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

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
class SOURCE_MEMORY_DATA:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SOURCE_MEMORY_DATA):

        FIELD_VAL = (SOURCE_MEMORY_DATA & HAWK.SOURCE_MEMORY_DATA_VAL) >> HAWK.SOURCE_MEMORY_DATA_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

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
class START_MEASUREMENT:

    @staticmethod
    def description():
        return ['%8s%4s%4s%4s' % ('GATE_EN', 'PVM', 'PCL', 'DPS'),'%8s%4s%4s%4s' % ('-------', '---', '---', '---')]

    @staticmethod
    def decode(START_MEASUREMENT):

        FIELD_GATE_EN = (START_MEASUREMENT & HAWK.START_MEASUREMENT_GATE_EN) >> HAWK.START_MEASUREMENT_GATE_EN_OFFSET
        FIELD_PVM = (START_MEASUREMENT & HAWK.START_MEASUREMENT_PVM) >> HAWK.START_MEASUREMENT_PVM_OFFSET
        FIELD_PCL = (START_MEASUREMENT & HAWK.START_MEASUREMENT_PCL) >> HAWK.START_MEASUREMENT_PCL_OFFSET
        FIELD_DPS = (START_MEASUREMENT & HAWK.START_MEASUREMENT_DPS) >> HAWK.START_MEASUREMENT_DPS_OFFSET

        return ['%8s%4s%4s%4s' % (ltoa(FIELD_GATE_EN)[-1:],ltoa(FIELD_PVM)[-1:],ltoa(FIELD_PCL)[-1:],ltoa(FIELD_DPS)[-1:])]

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
class SWITCH_CONTROL:

    @staticmethod
    def description():
        return ['%7s%5s%8s%8s' % ('BYPASS', 'CBIT', 'CAL_MOS', 'CON_PVM'),'%7s%5s%8s%8s' % ('------', '----', '-------', '-------')]

    @staticmethod
    def decode(SWITCH_CONTROL):

        FIELD_BYPASS = (SWITCH_CONTROL & HAWK.SWITCH_CONTROL_BYPASS) >> HAWK.SWITCH_CONTROL_BYPASS_OFFSET
        FIELD_CBIT = (SWITCH_CONTROL & HAWK.SWITCH_CONTROL_CBIT) >> HAWK.SWITCH_CONTROL_CBIT_OFFSET
        FIELD_CAL_MOS = (SWITCH_CONTROL & HAWK.SWITCH_CONTROL_CAL_MOS) >> HAWK.SWITCH_CONTROL_CAL_MOS_OFFSET
        FIELD_CON_PVM = (SWITCH_CONTROL & HAWK.SWITCH_CONTROL_CON_PVM) >> HAWK.SWITCH_CONTROL_CON_PVM_OFFSET

        return ['%7s%5s%8s%8s' % (ltoa(FIELD_BYPASS)[-1:],ltoa(FIELD_CBIT)[-1:],ltoa(FIELD_CAL_MOS)[-1:],ltoa(FIELD_CON_PVM)[-1:])]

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
class TEST_REG:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(TEST_REG):

        FIELD_VAL = (TEST_REG & HAWK.TEST_REG_VAL) >> HAWK.TEST_REG_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class TMU_LB_FREQ_CSR:

    @staticmethod
    def description():
        return ['%4s%16s%14s%16s%4s%5s%4s' % ('MB', 'TMU_WRITE_ERROR', 'RESOURCE_TYPE', 'RESOURCE_NUMBER', 'EN', 'ARMD', 'BSY'),'%4s%16s%14s%16s%4s%5s%4s' % ('---', '---------------', '-------------', '---------------', '---', '----', '---')]

    @staticmethod
    def decode(TMU_LB_FREQ_CSR):

        FIELD_MB = (TMU_LB_FREQ_CSR & HAWK.TMU_LB_FREQ_CSR_MB) >> HAWK.TMU_LB_FREQ_CSR_MB_OFFSET
        FIELD_TMU_WRITE_ERROR = (TMU_LB_FREQ_CSR & HAWK.TMU_LB_FREQ_CSR_TMU_WRITE_ERROR) >> HAWK.TMU_LB_FREQ_CSR_TMU_WRITE_ERROR_OFFSET
        FIELD_RESOURCE_TYPE = (TMU_LB_FREQ_CSR & HAWK.TMU_LB_FREQ_CSR_RESOURCE_TYPE) >> HAWK.TMU_LB_FREQ_CSR_RESOURCE_TYPE_OFFSET
        FIELD_RESOURCE_NUMBER = (TMU_LB_FREQ_CSR & HAWK.TMU_LB_FREQ_CSR_RESOURCE_NUMBER) >> HAWK.TMU_LB_FREQ_CSR_RESOURCE_NUMBER_OFFSET
        FIELD_EN = (TMU_LB_FREQ_CSR & HAWK.TMU_LB_FREQ_CSR_EN) >> HAWK.TMU_LB_FREQ_CSR_EN_OFFSET
        FIELD_ARMD = (TMU_LB_FREQ_CSR & HAWK.TMU_LB_FREQ_CSR_ARMD) >> HAWK.TMU_LB_FREQ_CSR_ARMD_OFFSET
        FIELD_BSY = (TMU_LB_FREQ_CSR & HAWK.TMU_LB_FREQ_CSR_BSY) >> HAWK.TMU_LB_FREQ_CSR_BSY_OFFSET

        return ['%4s%16s%14s%16s%4s%5s%4s' % (ltoa(FIELD_MB)[-1:],ltoa(FIELD_TMU_WRITE_ERROR)[-1:],ltoa(FIELD_RESOURCE_TYPE)[-1:],ltoa(FIELD_RESOURCE_NUMBER)[-2:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_ARMD)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class TMU_LB_FREQ_CTR:

    @staticmethod
    def description():
        return ['%4s%8s' % ('OVF', 'CTR'),'%4s%8s' % ('---', '-------')]

    @staticmethod
    def decode(TMU_LB_FREQ_CTR):

        FIELD_OVF = (TMU_LB_FREQ_CTR & HAWK.TMU_LB_FREQ_CTR_OVF) >> HAWK.TMU_LB_FREQ_CTR_OVF_OFFSET
        FIELD_CTR = (TMU_LB_FREQ_CTR & HAWK.TMU_LB_FREQ_CTR_CTR) >> HAWK.TMU_LB_FREQ_CTR_CTR_OFFSET

        return ['%4s%8s' % (ltoa(FIELD_OVF)[-1:],ltoa(FIELD_CTR)[-7:])]

################################################################################
#
class TMU_LB_FREQ_GATE:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(TMU_LB_FREQ_GATE):

        FIELD_VAL = (TMU_LB_FREQ_GATE & HAWK.TMU_LB_FREQ_GATE_VAL) >> HAWK.TMU_LB_FREQ_GATE_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class TMU_LB_GATE_DLY:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('EN', 'CMP', 'DLY'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(TMU_LB_GATE_DLY):

        FIELD_EN = (TMU_LB_GATE_DLY & HAWK.TMU_LB_GATE_DLY_EN) >> HAWK.TMU_LB_GATE_DLY_EN_OFFSET
        FIELD_CMP = (TMU_LB_GATE_DLY & HAWK.TMU_LB_GATE_DLY_CMP) >> HAWK.TMU_LB_GATE_DLY_CMP_OFFSET
        FIELD_DLY = (TMU_LB_GATE_DLY & HAWK.TMU_LB_GATE_DLY_DLY) >> HAWK.TMU_LB_GATE_DLY_DLY_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_EN)[-1:],ltoa(FIELD_CMP)[-1:],ltoa(FIELD_DLY)[-2:])]

################################################################################
#
class TOTAL_CALCULATED_POWER:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(TOTAL_CALCULATED_POWER):

        FIELD_VAL = (TOTAL_CALCULATED_POWER & HAWK.TOTAL_CALCULATED_POWER_VAL) >> HAWK.TOTAL_CALCULATED_POWER_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class TSU_LB_ADDR:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(TSU_LB_ADDR):

        FIELD_ADR = (TSU_LB_ADDR & HAWK.TSU_LB_ADDR_ADR) >> HAWK.TSU_LB_ADDR_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class TSU_LB_CAPT_ADDR:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(TSU_LB_CAPT_ADDR):

        FIELD_VAL = (TSU_LB_CAPT_ADDR & HAWK.TSU_LB_CAPT_ADDR_VAL) >> HAWK.TSU_LB_CAPT_ADDR_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class TSU_LB_CSR:

    @staticmethod
    def description():
        return ['%11s%10s%9s%4s%4s%4s' % ('TSU_WR_ERR', 'RSRC_TYPE', 'RSRC_NUM', 'EN', 'WT', 'BSY'),'%11s%10s%9s%4s%4s%4s' % ('----------', '---------', '--------', '---', '---', '---')]

    @staticmethod
    def decode(TSU_LB_CSR):

        FIELD_TSU_WR_ERR = (TSU_LB_CSR & HAWK.TSU_LB_CSR_TSU_WR_ERR) >> HAWK.TSU_LB_CSR_TSU_WR_ERR_OFFSET
        FIELD_RSRC_TYPE = (TSU_LB_CSR & HAWK.TSU_LB_CSR_RSRC_TYPE) >> HAWK.TSU_LB_CSR_RSRC_TYPE_OFFSET
        FIELD_RSRC_NUM = (TSU_LB_CSR & HAWK.TSU_LB_CSR_RSRC_NUM) >> HAWK.TSU_LB_CSR_RSRC_NUM_OFFSET
        FIELD_EN = (TSU_LB_CSR & HAWK.TSU_LB_CSR_EN) >> HAWK.TSU_LB_CSR_EN_OFFSET
        FIELD_WT = (TSU_LB_CSR & HAWK.TSU_LB_CSR_WT) >> HAWK.TSU_LB_CSR_WT_OFFSET
        FIELD_BSY = (TSU_LB_CSR & HAWK.TSU_LB_CSR_BSY) >> HAWK.TSU_LB_CSR_BSY_OFFSET

        return ['%11s%10s%9s%4s%4s%4s' % (ltoa(FIELD_TSU_WR_ERR)[-1:],ltoa(FIELD_RSRC_TYPE)[-1:],ltoa(FIELD_RSRC_NUM)[-2:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_WT)[-1:],ltoa(FIELD_BSY)[-1:])]

################################################################################
#
class TSU_LB_MEM:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%8s' % ('CHR', 'CHF', 'CLF', 'CLR', 'DATA'),'%4s%4s%4s%4s%8s' % ('---', '---', '---', '---', '-------')]

    @staticmethod
    def decode(TSU_LB_MEM):

        FIELD_CHR = (TSU_LB_MEM & HAWK.TSU_LB_MEM_CHR) >> HAWK.TSU_LB_MEM_CHR_OFFSET
        FIELD_CHF = (TSU_LB_MEM & HAWK.TSU_LB_MEM_CHF) >> HAWK.TSU_LB_MEM_CHF_OFFSET
        FIELD_CLF = (TSU_LB_MEM & HAWK.TSU_LB_MEM_CLF) >> HAWK.TSU_LB_MEM_CLF_OFFSET
        FIELD_CLR = (TSU_LB_MEM & HAWK.TSU_LB_MEM_CLR) >> HAWK.TSU_LB_MEM_CLR_OFFSET
        FIELD_DATA = (TSU_LB_MEM & HAWK.TSU_LB_MEM_DATA) >> HAWK.TSU_LB_MEM_DATA_OFFSET

        return ['%4s%4s%4s%4s%8s' % (ltoa(FIELD_CHR)[-1:],ltoa(FIELD_CHF)[-1:],ltoa(FIELD_CLF)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_DATA)[-7:])]

################################################################################
#
class TSU_LB_MODE:

    @staticmethod
    def description():
        return ['%5s%5s%4s%4s%4s%4s%4s%5s' % ('CPOH', 'CPOL', 'CHR', 'CHF', 'CLF', 'CLR', 'REC', 'BUSY'),'%5s%5s%4s%4s%4s%4s%4s%5s' % ('----', '----', '---', '---', '---', '---', '---', '----')]

    @staticmethod
    def decode(TSU_LB_MODE):

        FIELD_CPOH = (TSU_LB_MODE & HAWK.TSU_LB_MODE_CPOH) >> HAWK.TSU_LB_MODE_CPOH_OFFSET
        FIELD_CPOL = (TSU_LB_MODE & HAWK.TSU_LB_MODE_CPOL) >> HAWK.TSU_LB_MODE_CPOL_OFFSET
        FIELD_CHR = (TSU_LB_MODE & HAWK.TSU_LB_MODE_CHR) >> HAWK.TSU_LB_MODE_CHR_OFFSET
        FIELD_CHF = (TSU_LB_MODE & HAWK.TSU_LB_MODE_CHF) >> HAWK.TSU_LB_MODE_CHF_OFFSET
        FIELD_CLF = (TSU_LB_MODE & HAWK.TSU_LB_MODE_CLF) >> HAWK.TSU_LB_MODE_CLF_OFFSET
        FIELD_CLR = (TSU_LB_MODE & HAWK.TSU_LB_MODE_CLR) >> HAWK.TSU_LB_MODE_CLR_OFFSET
        FIELD_REC = (TSU_LB_MODE & HAWK.TSU_LB_MODE_REC) >> HAWK.TSU_LB_MODE_REC_OFFSET
        FIELD_BUSY = (TSU_LB_MODE & HAWK.TSU_LB_MODE_BUSY) >> HAWK.TSU_LB_MODE_BUSY_OFFSET

        return ['%5s%5s%4s%4s%4s%4s%4s%5s' % (ltoa(FIELD_CPOH)[-1:],ltoa(FIELD_CPOL)[-1:],ltoa(FIELD_CHR)[-1:],ltoa(FIELD_CHF)[-1:],ltoa(FIELD_CLF)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_REC)[-1:],ltoa(FIELD_BUSY)[-1:])]

################################################################################
#
class TSU_LB_REQ_SMPL:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(TSU_LB_REQ_SMPL):

        FIELD_VAL = (TSU_LB_REQ_SMPL & HAWK.TSU_LB_REQ_SMPL_VAL) >> HAWK.TSU_LB_REQ_SMPL_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class TSU_LB_STMP:

    @staticmethod
    def description():
        return ['%8s' % ('DAT',),'%8s' % ('-------',)]

    @staticmethod
    def decode(TSU_LB_STMP):

        FIELD_DAT = (TSU_LB_STMP & HAWK.TSU_LB_STMP_DAT) >> HAWK.TSU_LB_STMP_DAT_OFFSET

        return ['%8s' % (ltoa(FIELD_DAT)[-7:])]

################################################################################
#
class WAVE_BUF_END:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WAVE_BUF_END):

        FIELD_VAL = (WAVE_BUF_END & HAWK.WAVE_BUF_END_VAL) >> HAWK.WAVE_BUF_END_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WAVE_BUF_POINTER:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WAVE_BUF_POINTER):

        FIELD_VAL = (WAVE_BUF_POINTER & HAWK.WAVE_BUF_POINTER_VAL) >> HAWK.WAVE_BUF_POINTER_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WAVE_BUF_START:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(WAVE_BUF_START):

        FIELD_VAL = (WAVE_BUF_START & HAWK.WAVE_BUF_START_VAL) >> HAWK.WAVE_BUF_START_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class WAVE_CONFIG:

    @staticmethod
    def description():
        return ['%11s%8s%10s' % ('START_WAVE', 'PRELOAD', 'LOOPCOUNT'),'%11s%8s%10s' % ('----------', '-------', '---------')]

    @staticmethod
    def decode(WAVE_CONFIG):

        FIELD_START_WAVE = (WAVE_CONFIG & HAWK.WAVE_CONFIG_START_WAVE) >> HAWK.WAVE_CONFIG_START_WAVE_OFFSET
        FIELD_PRELOAD = (WAVE_CONFIG & HAWK.WAVE_CONFIG_PRELOAD) >> HAWK.WAVE_CONFIG_PRELOAD_OFFSET
        FIELD_LOOPCOUNT = (WAVE_CONFIG & HAWK.WAVE_CONFIG_LOOPCOUNT) >> HAWK.WAVE_CONFIG_LOOPCOUNT_OFFSET

        return ['%11s%8s%10s' % (ltoa(FIELD_START_WAVE)[-1:],ltoa(FIELD_PRELOAD)[-1:],ltoa(FIELD_LOOPCOUNT)[-2:])]

################################################################################
#
class WAVE_STATUS:

    @staticmethod
    def description():
        return ['%13s%10s' % ('STARTED_WAVE', 'LOOPCOUNT'),'%13s%10s' % ('------------', '---------')]

    @staticmethod
    def decode(WAVE_STATUS):

        FIELD_STARTED_WAVE = (WAVE_STATUS & HAWK.WAVE_STATUS_STARTED_WAVE) >> HAWK.WAVE_STATUS_STARTED_WAVE_OFFSET
        FIELD_LOOPCOUNT = (WAVE_STATUS & HAWK.WAVE_STATUS_LOOPCOUNT) >> HAWK.WAVE_STATUS_LOOPCOUNT_OFFSET

        return ['%13s%10s' % (ltoa(FIELD_STARTED_WAVE)[-1:],ltoa(FIELD_LOOPCOUNT)[-2:])]

#################################################################################
registry['decoders']['generic']['AD5560_ALARM_REG']          = AD5560_ALARM_REG.description, AD5560_ALARM_REG.decode
registry['decoders']['generic']['AD5560_ALARM_STATUS']       = AD5560_ALARM_STATUS.description, AD5560_ALARM_STATUS.decode
registry['decoders']['generic']['AD5560_ALARM_STATUS_CLEAR'] = AD5560_ALARM_STATUS_CLEAR.description, AD5560_ALARM_STATUS_CLEAR.decode
registry['decoders']['generic']['AD5560_CLH_DAC_C']          = AD5560_CLH_DAC_C.description, AD5560_CLH_DAC_C.decode
registry['decoders']['generic']['AD5560_CLH_DAC_M']          = AD5560_CLH_DAC_M.description, AD5560_CLH_DAC_M.decode
registry['decoders']['generic']['AD5560_CLH_DAC_X1']         = AD5560_CLH_DAC_X1.description, AD5560_CLH_DAC_X1.decode
registry['decoders']['generic']['AD5560_CLL_DAC_C']          = AD5560_CLL_DAC_C.description, AD5560_CLL_DAC_C.decode
registry['decoders']['generic']['AD5560_CLL_DAC_M']          = AD5560_CLL_DAC_M.description, AD5560_CLL_DAC_M.decode
registry['decoders']['generic']['AD5560_CLL_DAC_X1']         = AD5560_CLL_DAC_X1.description, AD5560_CLL_DAC_X1.decode
registry['decoders']['generic']['AD5560_COMP_REG1']          = AD5560_COMP_REG1.description, AD5560_COMP_REG1.decode
registry['decoders']['generic']['AD5560_COMP_REG2']          = AD5560_COMP_REG2.description, AD5560_COMP_REG2.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C']          = AD5560_CPH_DAC_C.description, AD5560_CPH_DAC_C.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C_250UA']    = AD5560_CPH_DAC_C_250UA.description, AD5560_CPH_DAC_C_250UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C_25MA']     = AD5560_CPH_DAC_C_25MA.description, AD5560_CPH_DAC_C_25MA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C_25UA']     = AD5560_CPH_DAC_C_25UA.description, AD5560_CPH_DAC_C_25UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C_2_5MA']    = AD5560_CPH_DAC_C_2_5MA.description, AD5560_CPH_DAC_C_2_5MA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C_5UA']      = AD5560_CPH_DAC_C_5UA.description, AD5560_CPH_DAC_C_5UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C_EXT_R1']   = AD5560_CPH_DAC_C_EXT_R1.description, AD5560_CPH_DAC_C_EXT_R1.decode
registry['decoders']['generic']['AD5560_CPH_DAC_C_EXT_R2']   = AD5560_CPH_DAC_C_EXT_R2.description, AD5560_CPH_DAC_C_EXT_R2.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M']          = AD5560_CPH_DAC_M.description, AD5560_CPH_DAC_M.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M_250UA']    = AD5560_CPH_DAC_M_250UA.description, AD5560_CPH_DAC_M_250UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M_25MA']     = AD5560_CPH_DAC_M_25MA.description, AD5560_CPH_DAC_M_25MA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M_25UA']     = AD5560_CPH_DAC_M_25UA.description, AD5560_CPH_DAC_M_25UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M_2_5MA']    = AD5560_CPH_DAC_M_2_5MA.description, AD5560_CPH_DAC_M_2_5MA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M_5UA']      = AD5560_CPH_DAC_M_5UA.description, AD5560_CPH_DAC_M_5UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M_EXT_R1']   = AD5560_CPH_DAC_M_EXT_R1.description, AD5560_CPH_DAC_M_EXT_R1.decode
registry['decoders']['generic']['AD5560_CPH_DAC_M_EXT_R2']   = AD5560_CPH_DAC_M_EXT_R2.description, AD5560_CPH_DAC_M_EXT_R2.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1']         = AD5560_CPH_DAC_X1.description, AD5560_CPH_DAC_X1.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1_250UA']   = AD5560_CPH_DAC_X1_250UA.description, AD5560_CPH_DAC_X1_250UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1_25MA']    = AD5560_CPH_DAC_X1_25MA.description, AD5560_CPH_DAC_X1_25MA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1_25UA']    = AD5560_CPH_DAC_X1_25UA.description, AD5560_CPH_DAC_X1_25UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1_2_5MA']   = AD5560_CPH_DAC_X1_2_5MA.description, AD5560_CPH_DAC_X1_2_5MA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1_5UA']     = AD5560_CPH_DAC_X1_5UA.description, AD5560_CPH_DAC_X1_5UA.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1_EXT_R1']  = AD5560_CPH_DAC_X1_EXT_R1.description, AD5560_CPH_DAC_X1_EXT_R1.decode
registry['decoders']['generic']['AD5560_CPH_DAC_X1_EXT_R2']  = AD5560_CPH_DAC_X1_EXT_R2.description, AD5560_CPH_DAC_X1_EXT_R2.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C']          = AD5560_CPL_DAC_C.description, AD5560_CPL_DAC_C.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C_250UA']    = AD5560_CPL_DAC_C_250UA.description, AD5560_CPL_DAC_C_250UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C_25MA']     = AD5560_CPL_DAC_C_25MA.description, AD5560_CPL_DAC_C_25MA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C_25UA']     = AD5560_CPL_DAC_C_25UA.description, AD5560_CPL_DAC_C_25UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C_2_5MA']    = AD5560_CPL_DAC_C_2_5MA.description, AD5560_CPL_DAC_C_2_5MA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C_5UA']      = AD5560_CPL_DAC_C_5UA.description, AD5560_CPL_DAC_C_5UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C_EXT_R1']   = AD5560_CPL_DAC_C_EXT_R1.description, AD5560_CPL_DAC_C_EXT_R1.decode
registry['decoders']['generic']['AD5560_CPL_DAC_C_EXT_R2']   = AD5560_CPL_DAC_C_EXT_R2.description, AD5560_CPL_DAC_C_EXT_R2.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M']          = AD5560_CPL_DAC_M.description, AD5560_CPL_DAC_M.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M_250UA']    = AD5560_CPL_DAC_M_250UA.description, AD5560_CPL_DAC_M_250UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M_25MA']     = AD5560_CPL_DAC_M_25MA.description, AD5560_CPL_DAC_M_25MA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M_25UA']     = AD5560_CPL_DAC_M_25UA.description, AD5560_CPL_DAC_M_25UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M_2_5MA']    = AD5560_CPL_DAC_M_2_5MA.description, AD5560_CPL_DAC_M_2_5MA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M_5UA']      = AD5560_CPL_DAC_M_5UA.description, AD5560_CPL_DAC_M_5UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M_EXT_R1']   = AD5560_CPL_DAC_M_EXT_R1.description, AD5560_CPL_DAC_M_EXT_R1.decode
registry['decoders']['generic']['AD5560_CPL_DAC_M_EXT_R2']   = AD5560_CPL_DAC_M_EXT_R2.description, AD5560_CPL_DAC_M_EXT_R2.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1']         = AD5560_CPL_DAC_X1.description, AD5560_CPL_DAC_X1.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1_250UA']   = AD5560_CPL_DAC_X1_250UA.description, AD5560_CPL_DAC_X1_250UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1_25MA']    = AD5560_CPL_DAC_X1_25MA.description, AD5560_CPL_DAC_X1_25MA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1_25UA']    = AD5560_CPL_DAC_X1_25UA.description, AD5560_CPL_DAC_X1_25UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1_2_5MA']   = AD5560_CPL_DAC_X1_2_5MA.description, AD5560_CPL_DAC_X1_2_5MA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1_5UA']     = AD5560_CPL_DAC_X1_5UA.description, AD5560_CPL_DAC_X1_5UA.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1_EXT_R1']  = AD5560_CPL_DAC_X1_EXT_R1.description, AD5560_CPL_DAC_X1_EXT_R1.decode
registry['decoders']['generic']['AD5560_CPL_DAC_X1_EXT_R2']  = AD5560_CPL_DAC_X1_EXT_R2.description, AD5560_CPL_DAC_X1_EXT_R2.decode
registry['decoders']['generic']['AD5560_DGS_DAC']            = AD5560_DGS_DAC.description, AD5560_DGS_DAC.decode
registry['decoders']['generic']['AD5560_DIAG_REG']           = AD5560_DIAG_REG.description, AD5560_DIAG_REG.decode
registry['decoders']['generic']['AD5560_DPS_REG1']           = AD5560_DPS_REG1.description, AD5560_DPS_REG1.decode
registry['decoders']['generic']['AD5560_DPS_REG2']           = AD5560_DPS_REG2.description, AD5560_DPS_REG2.decode
registry['decoders']['generic']['AD5560_ENABLE_RAMP']        = AD5560_ENABLE_RAMP.description, AD5560_ENABLE_RAMP.decode
registry['decoders']['generic']['AD5560_FIN_DAC_C']          = AD5560_FIN_DAC_C.description, AD5560_FIN_DAC_C.decode
registry['decoders']['generic']['AD5560_FIN_DAC_M']          = AD5560_FIN_DAC_M.description, AD5560_FIN_DAC_M.decode
registry['decoders']['generic']['AD5560_FIN_DAC_X1']         = AD5560_FIN_DAC_X1.description, AD5560_FIN_DAC_X1.decode
registry['decoders']['generic']['AD5560_INT_RAMP']           = AD5560_INT_RAMP.description, AD5560_INT_RAMP.decode
registry['decoders']['generic']['AD5560_NOP']                = AD5560_NOP.description, AD5560_NOP.decode
registry['decoders']['generic']['AD5560_OFFSET_DAC_X']       = AD5560_OFFSET_DAC_X.description, AD5560_OFFSET_DAC_X.decode
registry['decoders']['generic']['AD5560_OSD_DAC_X']          = AD5560_OSD_DAC_X.description, AD5560_OSD_DAC_X.decode
registry['decoders']['generic']['AD5560_RAMP_END_CODE']      = AD5560_RAMP_END_CODE.description, AD5560_RAMP_END_CODE.decode
registry['decoders']['generic']['AD5560_RAMP_STEP_SIZE']     = AD5560_RAMP_STEP_SIZE.description, AD5560_RAMP_STEP_SIZE.decode
registry['decoders']['generic']['AD5560_RCLK_DIV']           = AD5560_RCLK_DIV.description, AD5560_RCLK_DIV.decode
registry['decoders']['generic']['AD5560_SYS_CTRL']           = AD5560_SYS_CTRL.description, AD5560_SYS_CTRL.decode
registry['decoders']['generic']['ADC_EVENTS_SKIPPED']        = ADC_EVENTS_SKIPPED.description, ADC_EVENTS_SKIPPED.decode
registry['decoders']['generic']['BUSY_FLAGS']                = BUSY_FLAGS.description, BUSY_FLAGS.decode
registry['decoders']['generic']['CAPTURE_MEMORY_DATA']       = CAPTURE_MEMORY_DATA.description, CAPTURE_MEMORY_DATA.decode
registry['decoders']['generic']['CLH_DAC']                   = CLH_DAC.description, CLH_DAC.decode
registry['decoders']['generic']['CLL_DAC']                   = CLL_DAC.description, CLL_DAC.decode
registry['decoders']['generic']['DDR_CAPTURE_POINTER']       = DDR_CAPTURE_POINTER.description, DDR_CAPTURE_POINTER.decode
registry['decoders']['generic']['DDR_SOURCE_POINTER']        = DDR_SOURCE_POINTER.description, DDR_SOURCE_POINTER.decode
registry['decoders']['generic']['DDR_STATUS']                = DDR_STATUS.description, DDR_STATUS.decode
registry['decoders']['generic']['DMA_CPUL']                  = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']                  = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']                   = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DPS_ADC_CONFIG']            = DPS_ADC_CONFIG.description, DPS_ADC_CONFIG.decode
registry['decoders']['generic']['DPS_ALARM_1']               = DPS_ALARM_1.description, DPS_ALARM_1.decode
registry['decoders']['generic']['DPS_ALARM_2']               = DPS_ALARM_2.description, DPS_ALARM_2.decode
registry['decoders']['generic']['DPS_MEASURE_CONFIG']        = DPS_MEASURE_CONFIG.description, DPS_MEASURE_CONFIG.decode
registry['decoders']['generic']['DPS_SETTLING_DELAY']        = DPS_SETTLING_DELAY.description, DPS_SETTLING_DELAY.decode
registry['decoders']['generic']['DSQ_BASE']                  = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']                   = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']                  = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']                   = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']                 = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']                 = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']               = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']                  = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['EVDSQ']                     = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVENTS_SKIPPED']            = EVENTS_SKIPPED.description, EVENTS_SKIPPED.decode
registry['decoders']['generic']['EVENT_TIMER']               = EVENT_TIMER.description, EVENT_TIMER.decode
registry['decoders']['generic']['EVGEN']                     = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']                     = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']                    = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']                    = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['EVTRG_DLY']                 = EVTRG_DLY.description, EVTRG_DLY.decode
registry['decoders']['generic']['FORCE_EVENTS_CONFIG']       = FORCE_EVENTS_CONFIG.description, FORCE_EVENTS_CONFIG.decode
registry['decoders']['generic']['FPGA_BUILD_DATE']           = FPGA_BUILD_DATE.description, FPGA_BUILD_DATE.decode
registry['decoders']['generic']['FPGA_DIAG']                 = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_REV']                  = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['FPGA_STATUS']               = FPGA_STATUS.description, FPGA_STATUS.decode
registry['decoders']['generic']['GATE_EVENT_CONFIG']         = GATE_EVENT_CONFIG.description, GATE_EVENT_CONFIG.decode
registry['decoders']['generic']['GPIO']                      = GPIO.description, GPIO.decode
registry['decoders']['generic']['I2C_CSR']                   = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']                    = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']                    = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['JTAG_CSR']                  = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']                  = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']                  = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']                   = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['MEASURED_VALUE']            = MEASURED_VALUE.description, MEASURED_VALUE.decode
registry['decoders']['generic']['MEASURE_EVENTS_CONFIG']     = MEASURE_EVENTS_CONFIG.description, MEASURE_EVENTS_CONFIG.decode
registry['decoders']['generic']['MEASURE_EVENTS_COUNT']      = MEASURE_EVENTS_COUNT.description, MEASURE_EVENTS_COUNT.decode
registry['decoders']['generic']['MEAS_BUF_POINTER']          = MEAS_BUF_POINTER.description, MEAS_BUF_POINTER.decode
registry['decoders']['generic']['PCL0_CONFIG']               = PCL0_CONFIG.description, PCL0_CONFIG.decode
registry['decoders']['generic']['PCL1_CONFIG']               = PCL1_CONFIG.description, PCL1_CONFIG.decode
registry['decoders']['generic']['PCL_ADC_CONFIG']            = PCL_ADC_CONFIG.description, PCL_ADC_CONFIG.decode
registry['decoders']['generic']['PCL_ALARM']                 = PCL_ALARM.description, PCL_ALARM.decode
registry['decoders']['generic']['PCL_CONNECT']               = PCL_CONNECT.description, PCL_CONNECT.decode
registry['decoders']['generic']['PCL_INTERNAL']              = PCL_INTERNAL.description, PCL_INTERNAL.decode
registry['decoders']['generic']['PCL_LEV_GAIN']              = PCL_LEV_GAIN.description, PCL_LEV_GAIN.decode
registry['decoders']['generic']['PCL_LEV_OFFSET']            = PCL_LEV_OFFSET.description, PCL_LEV_OFFSET.decode
registry['decoders']['generic']['PCL_MEASURE_CONFIG']        = PCL_MEASURE_CONFIG.description, PCL_MEASURE_CONFIG.decode
registry['decoders']['generic']['PCL_Q2_GAIN']               = PCL_Q2_GAIN.description, PCL_Q2_GAIN.decode
registry['decoders']['generic']['PCL_Q2_OFFSET']             = PCL_Q2_OFFSET.description, PCL_Q2_OFFSET.decode
registry['decoders']['generic']['PCL_Q4_HI_GAIN']            = PCL_Q4_HI_GAIN.description, PCL_Q4_HI_GAIN.decode
registry['decoders']['generic']['PCL_Q4_HI_OFFSET']          = PCL_Q4_HI_OFFSET.description, PCL_Q4_HI_OFFSET.decode
registry['decoders']['generic']['PCL_Q4_LO_GAIN']            = PCL_Q4_LO_GAIN.description, PCL_Q4_LO_GAIN.decode
registry['decoders']['generic']['PCL_Q4_LO_OFFSET']          = PCL_Q4_LO_OFFSET.description, PCL_Q4_LO_OFFSET.decode
registry['decoders']['generic']['PCL_SETTLING_DELAY']        = PCL_SETTLING_DELAY.description, PCL_SETTLING_DELAY.decode
registry['decoders']['generic']['PCL_SET_CURRENT']           = PCL_SET_CURRENT.description, PCL_SET_CURRENT.decode
registry['decoders']['generic']['PCL_SET_LEVEL']             = PCL_SET_LEVEL.description, PCL_SET_LEVEL.decode
registry['decoders']['generic']['PCL_STATUS']                = PCL_STATUS.description, PCL_STATUS.decode
registry['decoders']['generic']['PCL_VPROT_POS_GAIN']        = PCL_VPROT_POS_GAIN.description, PCL_VPROT_POS_GAIN.decode
registry['decoders']['generic']['PCL_VPROT_POS_OFFSET']      = PCL_VPROT_POS_OFFSET.description, PCL_VPROT_POS_OFFSET.decode
registry['decoders']['generic']['PORT_EXP1']                 = PORT_EXP1.description, PORT_EXP1.decode
registry['decoders']['generic']['PORT_EXP2']                 = PORT_EXP2.description, PORT_EXP2.decode
registry['decoders']['generic']['PVM_LOOP_DATA']             = PVM_LOOP_DATA.description, PVM_LOOP_DATA.decode
registry['decoders']['generic']['PVM_MEASURE_CONFIG']        = PVM_MEASURE_CONFIG.description, PVM_MEASURE_CONFIG.decode
registry['decoders']['generic']['PVM_SETTLING_DELAY']        = PVM_SETTLING_DELAY.description, PVM_SETTLING_DELAY.decode
registry['decoders']['generic']['PWR_BLK0']                  = PWR_BLK0.description, PWR_BLK0.decode
registry['decoders']['generic']['PWR_BLK1']                  = PWR_BLK1.description, PWR_BLK1.decode
registry['decoders']['generic']['PWR_BLK2']                  = PWR_BLK2.description, PWR_BLK2.decode
registry['decoders']['generic']['PWR_BLK3']                  = PWR_BLK3.description, PWR_BLK3.decode
registry['decoders']['generic']['PWR_BLK4']                  = PWR_BLK4.description, PWR_BLK4.decode
registry['decoders']['generic']['PWR_CUR_FPGA']              = PWR_CUR_FPGA.description, PWR_CUR_FPGA.decode
registry['decoders']['generic']['PWR_LIMIT']                 = PWR_LIMIT.description, PWR_LIMIT.decode
registry['decoders']['generic']['PWR_LIMIT_CODE']            = PWR_LIMIT_CODE.description, PWR_LIMIT_CODE.decode
registry['decoders']['generic']['PWR_OTHER_FPGA']            = PWR_OTHER_FPGA.description, PWR_OTHER_FPGA.decode
registry['decoders']['generic']['READ_HW_REGISTER']          = READ_HW_REGISTER.description, READ_HW_REGISTER.decode
registry['decoders']['generic']['RESET_AD5560']              = RESET_AD5560.description, RESET_AD5560.decode
registry['decoders']['generic']['RSRC_MSK']                  = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_P']                = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['SBUS_CTL']                  = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']                 = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']                = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']                 = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG_DIAG']                  = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']                  = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']                 = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']                 = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']                 = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SOURCE_MEMORY_DATA']        = SOURCE_MEMORY_DATA.description, SOURCE_MEMORY_DATA.decode
registry['decoders']['generic']['SPI_CSR']                   = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_RD']                    = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']                = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']                    = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['START_MEASUREMENT']         = START_MEASUREMENT.description, START_MEASUREMENT.decode
registry['decoders']['generic']['STP_CSR']                   = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']                 = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']               = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['SWITCH_CONTROL']            = SWITCH_CONTROL.description, SWITCH_CONTROL.decode
registry['decoders']['generic']['TAGDELAY']                  = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TEST_REG']                  = TEST_REG.description, TEST_REG.decode
registry['decoders']['generic']['TMU_LB_FREQ_CSR']           = TMU_LB_FREQ_CSR.description, TMU_LB_FREQ_CSR.decode
registry['decoders']['generic']['TMU_LB_FREQ_CTR']           = TMU_LB_FREQ_CTR.description, TMU_LB_FREQ_CTR.decode
registry['decoders']['generic']['TMU_LB_FREQ_GATE']          = TMU_LB_FREQ_GATE.description, TMU_LB_FREQ_GATE.decode
registry['decoders']['generic']['TMU_LB_GATE_DLY']           = TMU_LB_GATE_DLY.description, TMU_LB_GATE_DLY.decode
registry['decoders']['generic']['TOTAL_CALCULATED_POWER']    = TOTAL_CALCULATED_POWER.description, TOTAL_CALCULATED_POWER.decode
registry['decoders']['generic']['TSU_LB_ADDR']               = TSU_LB_ADDR.description, TSU_LB_ADDR.decode
registry['decoders']['generic']['TSU_LB_CAPT_ADDR']          = TSU_LB_CAPT_ADDR.description, TSU_LB_CAPT_ADDR.decode
registry['decoders']['generic']['TSU_LB_CSR']                = TSU_LB_CSR.description, TSU_LB_CSR.decode
registry['decoders']['generic']['TSU_LB_MEM']                = TSU_LB_MEM.description, TSU_LB_MEM.decode
registry['decoders']['generic']['TSU_LB_MODE']               = TSU_LB_MODE.description, TSU_LB_MODE.decode
registry['decoders']['generic']['TSU_LB_REQ_SMPL']           = TSU_LB_REQ_SMPL.description, TSU_LB_REQ_SMPL.decode
registry['decoders']['generic']['TSU_LB_STMP']               = TSU_LB_STMP.description, TSU_LB_STMP.decode
registry['decoders']['generic']['WAVE_BUF_END']              = WAVE_BUF_END.description, WAVE_BUF_END.decode
registry['decoders']['generic']['WAVE_BUF_POINTER']          = WAVE_BUF_POINTER.description, WAVE_BUF_POINTER.decode
registry['decoders']['generic']['WAVE_BUF_START']            = WAVE_BUF_START.description, WAVE_BUF_START.decode
registry['decoders']['generic']['WAVE_CONFIG']               = WAVE_CONFIG.description, WAVE_CONFIG.decode
registry['decoders']['generic']['WAVE_STATUS']               = WAVE_STATUS.description, WAVE_STATUS.decode
