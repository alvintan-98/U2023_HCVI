#!/usr/bin/python3
from libs.padps1.common.tbus import *
from libs.generic.registry import registry
from libs.generic.utils import ltoa
################################################################################
#
class AB_RELAY:

    @staticmethod
    def description():
        return ['%7s%8s%8s%8s%8s' % ('CALBUS', 'AB_RLY4', 'AB_RLY3', 'AB_RLY2', 'AB_RLY1'),'%7s%8s%8s%8s%8s' % ('------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(AB_RELAY):

        CALBUS = (AB_RELAY & 0x10) >> 4
        AB_RLY4 = (AB_RELAY & 0x8) >> 3
        AB_RLY3 = (AB_RELAY & 0x4) >> 2
        AB_RLY2 = (AB_RELAY & 0x2) >> 1
        AB_RLY1 = (AB_RELAY & 0x1) >> 0

        return ['%7s%8s%8s%8s%8s' % (ltoa(CALBUS)[-1:],ltoa(AB_RLY4)[-1:],ltoa(AB_RLY3)[-1:],ltoa(AB_RLY2)[-1:],ltoa(AB_RLY1)[-1:])]

################################################################################
#
class ALARM:

    @staticmethod
    def description():
        return ['%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s' % ('CH8_MINUS', 'CH8_PLUS', 'CH7_MINUS', 'CH7_PLUS', 'CH6_MINUS', 'CH6_PLUS', 'CH5_MINUS', 'CH5_PLUS', 'CH4_MINUS', 'CH4_PLUS', 'CH3_MINUS', 'CH3_PLUS', 'CH2_MINUS', 'CH2_PLUS', 'CH1_MINUS', 'CH1_PLUS'),'%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s' % ('---------', '--------', '---------', '--------', '---------', '--------', '---------', '--------', '---------', '--------', '---------', '--------', '---------', '--------', '---------', '--------')]

    @staticmethod
    def decode(ALARM):

        CH8_MINUS_ERR = (ALARM & 0x8000) >> 15
        CH8_PLUS_ERR = (ALARM & 0x4000) >> 14
        CH7_MINUS_ERR = (ALARM & 0x2000) >> 13
        CH7_PLUS_ERR = (ALARM & 0x1000) >> 12
        CH6_MINUS_ERR = (ALARM & 0x800) >> 11
        CH6_PLUS_ERR = (ALARM & 0x400) >> 10
        CH5_MINUS_ERR = (ALARM & 0x200) >> 9
        CH5_PLUS_ERR = (ALARM & 0x100) >> 8
        CH4_MINUS_ERR = (ALARM & 0x80) >> 7
        CH4_PLUS_ERR = (ALARM & 0x40) >> 6
        CH3_MINUS_ERR = (ALARM & 0x20) >> 5
        CH3_PLUS_ERR = (ALARM & 0x10) >> 4
        CH2_MINUS_ERR = (ALARM & 0x8) >> 3
        CH2_PLUS_ERR = (ALARM & 0x4) >> 2
        CH1_MINUS_ERR = (ALARM & 0x2) >> 1
        CH1_PLUS_ERR = (ALARM & 0x1) >> 0

        return ['%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s%10s%9s' % (ltoa(CH8_MINUS_ERR)[-1:],ltoa(CH8_PLUS_ERR)[-1:],ltoa(CH7_MINUS_ERR)[-1:],ltoa(CH7_PLUS_ERR)[-1:],ltoa(CH6_MINUS_ERR)[-1:],ltoa(CH6_PLUS_ERR)[-1:],ltoa(CH5_MINUS_ERR)[-1:],ltoa(CH5_PLUS_ERR)[-1:],ltoa(CH4_MINUS_ERR)[-1:],ltoa(CH4_PLUS_ERR)[-1:],ltoa(CH3_MINUS_ERR)[-1:],ltoa(CH3_PLUS_ERR)[-1:],ltoa(CH2_MINUS_ERR)[-1:],ltoa(CH2_PLUS_ERR)[-1:],ltoa(CH1_MINUS_ERR)[-1:],ltoa(CH1_PLUS_ERR)[-1:])]

################################################################################
#
class BOARD_CSR:

    @staticmethod
    def description():
        return ['%12s%15s%15s%12s%13s%13s%9s' % ('BOARD_RESET', 'CLAMP_FLAG_SET', 'CPU_TRIG_START', 'ALARM_CLEAR', 'CLR_TEMP_ERR', 'EXT_RESET_EN', 'ALARM_EN'),'%12s%15s%15s%12s%13s%13s%9s' % ('-----------', '--------------', '--------------', '-----------', '------------', '------------', '--------')]

    @staticmethod
    def decode(BOARD_CSR):

        BOARD_RESET = (BOARD_CSR & 0x8000) >> 15
        CLAMP_FLAG_SET = (BOARD_CSR & 0x4000) >> 14
        CPU_TRIG_START = (BOARD_CSR & 0x1000) >> 12
        ALARM_CLEAR = (BOARD_CSR & 0x800) >> 11
        CLR_TEMP_ERR = (BOARD_CSR & 0x200) >> 9
        EXT_RESET_EN = (BOARD_CSR & 0x4) >> 2
        ALARM_EN = (BOARD_CSR & 0x2) >> 1

        return ['%12s%15s%15s%12s%13s%13s%9s' % (ltoa(BOARD_RESET)[-1:],ltoa(CLAMP_FLAG_SET)[-1:],ltoa(CPU_TRIG_START)[-1:],ltoa(ALARM_CLEAR)[-1:],ltoa(CLR_TEMP_ERR)[-1:],ltoa(EXT_RESET_EN)[-1:],ltoa(ALARM_EN)[-1:])]

################################################################################
#
class CA_RELAY:

    @staticmethod
    def description():
        return ['%4s' % ('CH',),'%4s' % ('---',)]

    @staticmethod
    def decode(CA_RELAY):

        CH = (CA_RELAY & 0xff) >> 0

        return ['%4s' % (ltoa(CH)[-2:])]

################################################################################
#
class CH1_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH1_COMP):

        DC_TEST = (CH1_COMP & 0x1000) >> 12
        COMP_16 = (CH1_COMP & 0x100) >> 8
        COMP = (CH1_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH1_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH1_CSR):

        I_RANGE = (CH1_CSR & 0x70) >> 4
        FV_RANGE = (CH1_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH1_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH1_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH1_FORCEDAC):

        DATA = (CH1_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CH2_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH2_COMP):

        DC_TEST = (CH2_COMP & 0x1000) >> 12
        COMP_16 = (CH2_COMP & 0x100) >> 8
        COMP = (CH2_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH2_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH2_CSR):

        I_RANGE = (CH2_CSR & 0x70) >> 4
        FV_RANGE = (CH2_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH2_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH2_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH2_FORCEDAC):

        DATA = (CH2_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CH3_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH3_COMP):

        DC_TEST = (CH3_COMP & 0x1000) >> 12
        COMP_16 = (CH3_COMP & 0x100) >> 8
        COMP = (CH3_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH3_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH3_CSR):

        I_RANGE = (CH3_CSR & 0x70) >> 4
        FV_RANGE = (CH3_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH3_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH3_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH3_FORCEDAC):

        DATA = (CH3_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CH4_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH4_COMP):

        DC_TEST = (CH4_COMP & 0x1000) >> 12
        COMP_16 = (CH4_COMP & 0x100) >> 8
        COMP = (CH4_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH4_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH4_CSR):

        I_RANGE = (CH4_CSR & 0x70) >> 4
        FV_RANGE = (CH4_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH4_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH4_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH4_FORCEDAC):

        DATA = (CH4_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CH5_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH5_COMP):

        DC_TEST = (CH5_COMP & 0x1000) >> 12
        COMP_16 = (CH5_COMP & 0x100) >> 8
        COMP = (CH5_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH5_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH5_CSR):

        I_RANGE = (CH5_CSR & 0x70) >> 4
        FV_RANGE = (CH5_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH5_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH5_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH5_FORCEDAC):

        DATA = (CH5_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CH6_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH6_COMP):

        DC_TEST = (CH6_COMP & 0x1000) >> 12
        COMP_16 = (CH6_COMP & 0x100) >> 8
        COMP = (CH6_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH6_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH6_CSR):

        I_RANGE = (CH6_CSR & 0x70) >> 4
        FV_RANGE = (CH6_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH6_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH6_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH6_FORCEDAC):

        DATA = (CH6_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CH7_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH7_COMP):

        DC_TEST = (CH7_COMP & 0x1000) >> 12
        COMP_16 = (CH7_COMP & 0x100) >> 8
        COMP = (CH7_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH7_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH7_CSR):

        I_RANGE = (CH7_CSR & 0x70) >> 4
        FV_RANGE = (CH7_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH7_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH7_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH7_FORCEDAC):

        DATA = (CH7_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CH8_COMP:

    @staticmethod
    def description():
        return ['%8s%8s%5s' % ('DC_TEST', 'COMP_16', 'COMP'),'%8s%8s%5s' % ('-------', '-------', '----')]

    @staticmethod
    def decode(CH8_COMP):

        DC_TEST = (CH8_COMP & 0x1000) >> 12
        COMP_16 = (CH8_COMP & 0x100) >> 8
        COMP = (CH8_COMP & 0xff) >> 0

        return ['%8s%8s%5s' % (ltoa(DC_TEST)[-1:],ltoa(COMP_16)[-1:],ltoa(COMP)[-2:])]

################################################################################
#
class CH8_CSR:

    @staticmethod
    def description():
        return ['%8s%9s%14s' % ('I_RANGE', 'FV_RANGE', 'FORCE_VOLTAGE'),'%8s%9s%14s' % ('-------', '--------', '-------------')]

    @staticmethod
    def decode(CH8_CSR):

        I_RANGE = (CH8_CSR & 0x70) >> 4
        FV_RANGE = (CH8_CSR & 0xc) >> 2
        FORCE_VOLTAGE = (CH8_CSR & 0x2) >> 1

        return ['%8s%9s%14s' % (ltoa(I_RANGE)[-1:],ltoa(FV_RANGE)[-1:],ltoa(FORCE_VOLTAGE)[-1:])]

################################################################################
#
class CH8_FORCEDAC:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(CH8_FORCEDAC):

        DATA = (CH8_FORCEDAC & 0xffff) >> 0

        return ['%5s' % (ltoa(DATA)[-4:])]

################################################################################
#
class CLAMPDAC_1_4:

    @staticmethod
    def description():
        return ['%8s%5s' % ('REG_SEL', 'DATA'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(CLAMPDAC_1_4):

        REG_SEL = (CLAMPDAC_1_4 & 0xf000) >> 12
        DATA = (CLAMPDAC_1_4 & 0xfff) >> 0

        return ['%8s%5s' % (ltoa(REG_SEL)[-1:],ltoa(DATA)[-3:])]

################################################################################
#
class CLAMPDAC_5_8:

    @staticmethod
    def description():
        return ['%8s%5s' % ('REG_SEL', 'DATA'),'%8s%5s' % ('-------', '----')]

    @staticmethod
    def decode(CLAMPDAC_5_8):

        REG_SEL = (CLAMPDAC_5_8 & 0xf000) >> 12
        DATA = (CLAMPDAC_5_8 & 0xfff) >> 0

        return ['%8s%5s' % (ltoa(REG_SEL)[-1:],ltoa(DATA)[-3:])]

################################################################################
#
class DIFF_RELAY:

    @staticmethod
    def description():
        return ['%4s' % ('CH',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIFF_RELAY):

        CH = (DIFF_RELAY & 0xff) >> 0

        return ['%4s' % (ltoa(CH)[-2:])]

################################################################################
#
class FO_RELAY:

    @staticmethod
    def description():
        return ['%10s' % ('FORCE_RLY',),'%10s' % ('---------',)]

    @staticmethod
    def decode(FO_RELAY):

        FORCE_RLY = (FO_RELAY & 0xff) >> 0

        return ['%10s' % (ltoa(FORCE_RLY)[-2:])]

################################################################################
#
class GATEOFF:

    @staticmethod
    def description():
        return ['%8s%4s' % ('LED_OFF', 'CH'),'%8s%4s' % ('-------', '---')]

    @staticmethod
    def decode(GATEOFF):

        LED_OFF = (GATEOFF & 0x8000) >> 15
        CH = (GATEOFF & 0xff) >> 0

        return ['%8s%4s' % (ltoa(LED_OFF)[-1:],ltoa(CH)[-2:])]

################################################################################
#
class GATEON:

    @staticmethod
    def description():
        return ['%7s%4s' % ('LED_ON', 'CH'),'%7s%4s' % ('------', '---')]

    @staticmethod
    def decode(GATEON):

        LED_ON = (GATEON & 0x8000) >> 15
        CH = (GATEON & 0xff) >> 0

        return ['%7s%4s' % (ltoa(LED_ON)[-1:],ltoa(CH)[-2:])]

################################################################################
#
class IDENT:

    @staticmethod
    def description():
        return ['%11s' % ('BOARD_TYPE',),'%11s' % ('----------',)]

    @staticmethod
    def decode(IDENT):

        BOARD_TYPE = (IDENT & 0xffff) >> 0

        return ['%11s' % (ltoa(BOARD_TYPE)[-4:])]

################################################################################
#
class IDPROM:

    @staticmethod
    def description():
        return ['%9s%11s%12s%9s%11s' % ('FPGA_REV', 'EE_RD_DATA', 'EE_WRITE_EN', 'EE_CLOCK', 'EE_WR_DATA'),'%9s%11s%12s%9s%11s' % ('--------', '----------', '-----------', '--------', '----------')]

    @staticmethod
    def decode(IDPROM):

        FPGA_REV = (IDPROM & 0xff00) >> 8
        EE_RD_DATA = (IDPROM & 0x80) >> 7
        EE_WRITE_EN = (IDPROM & 0x4) >> 2
        EE_CLOCK = (IDPROM & 0x2) >> 1
        EE_WR_DATA = (IDPROM & 0x1) >> 0

        return ['%9s%11s%12s%9s%11s' % (ltoa(FPGA_REV)[-2:],ltoa(EE_RD_DATA)[-1:],ltoa(EE_WRITE_EN)[-1:],ltoa(EE_CLOCK)[-1:],ltoa(EE_WR_DATA)[-1:])]

################################################################################
#
class ISHARE_EXTERNAL:

    @staticmethod
    def description():
        return ['%11s%10s%10s' % ('MST_OUT_EN', 'MST_IN_EN', 'M_EXT_SLV'),'%11s%10s%10s' % ('----------', '---------', '---------')]

    @staticmethod
    def decode(ISHARE_EXTERNAL):

        MST_OUT_EN = (ISHARE_EXTERNAL & 0xf000) >> 12
        MST_IN_EN = (ISHARE_EXTERNAL & 0xf00) >> 8
        M_EXT_SLV = (ISHARE_EXTERNAL & 0xff) >> 0

        return ['%11s%10s%10s' % (ltoa(MST_OUT_EN)[-1:],ltoa(MST_IN_EN)[-1:],ltoa(M_EXT_SLV)[-2:])]

################################################################################
#
class ISHARE_INTERNAL:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % ('M7_S8', 'M3_S4', 'M5_S8', 'M5_S7', 'M5_S6', 'M1_S8', 'M1_S7', 'M1_S6', 'M1_S5', 'M1_S4', 'M1_S3', 'M1_S2'),'%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(ISHARE_INTERNAL):

        M7_S8 = (ISHARE_INTERNAL & 0x8000) >> 15
        M3_S4 = (ISHARE_INTERNAL & 0x2000) >> 13
        M5_S8 = (ISHARE_INTERNAL & 0x800) >> 11
        M5_S7 = (ISHARE_INTERNAL & 0x400) >> 10
        M5_S6 = (ISHARE_INTERNAL & 0x200) >> 9
        M1_S8 = (ISHARE_INTERNAL & 0x80) >> 7
        M1_S7 = (ISHARE_INTERNAL & 0x40) >> 6
        M1_S6 = (ISHARE_INTERNAL & 0x20) >> 5
        M1_S5 = (ISHARE_INTERNAL & 0x10) >> 4
        M1_S4 = (ISHARE_INTERNAL & 0x8) >> 3
        M1_S3 = (ISHARE_INTERNAL & 0x4) >> 2
        M1_S2 = (ISHARE_INTERNAL & 0x2) >> 1

        return ['%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s%6s' % (ltoa(M7_S8)[-1:],ltoa(M3_S4)[-1:],ltoa(M5_S8)[-1:],ltoa(M5_S7)[-1:],ltoa(M5_S6)[-1:],ltoa(M1_S8)[-1:],ltoa(M1_S7)[-1:],ltoa(M1_S6)[-1:],ltoa(M1_S5)[-1:],ltoa(M1_S4)[-1:],ltoa(M1_S3)[-1:],ltoa(M1_S2)[-1:])]

################################################################################
#
class MELTDOWN:

    @staticmethod
    def description():
        return ['%6s' % ('TFLAG',),'%6s' % ('-----',)]

    @staticmethod
    def decode(MELTDOWN):

        TFLAG = (MELTDOWN & 0xff) >> 0

        return ['%6s' % (ltoa(TFLAG)[-2:])]

################################################################################
#
class P20V_POS_RAIL_EN:

    @staticmethod
    def description():
        return ['%4s' % ('CH',),'%4s' % ('---',)]

    @staticmethod
    def decode(P20V_POS_RAIL_EN):

        CH = (P20V_POS_RAIL_EN & 0xff) >> 0

        return ['%4s' % (ltoa(CH)[-2:])]

################################################################################
#
class PAR_ADC_CSR:

    @staticmethod
    def description():
        return ['%7s%9s%5s%4s%8s%6s' % ('ADC_SM', 'ST_MBUSY', 'STRT', 'ET', 'WEADCCR', 'ADCCR'),'%7s%9s%5s%4s%8s%6s' % ('------', '--------', '----', '---', '-------', '-----')]

    @staticmethod
    def decode(PAR_ADC_CSR):

        ADC_SM = (PAR_ADC_CSR & 0x7000) >> 12
        ST_MBUSY = (PAR_ADC_CSR & 0x200) >> 9
        STRT = (PAR_ADC_CSR & 0x80) >> 7
        ET = (PAR_ADC_CSR & 0x20) >> 5
        WEADCCR = (PAR_ADC_CSR & 0x10) >> 4
        ADCCR = (PAR_ADC_CSR & 0xf) >> 0

        return ['%7s%9s%5s%4s%8s%6s' % (ltoa(ADC_SM)[-1:],ltoa(ST_MBUSY)[-1:],ltoa(STRT)[-1:],ltoa(ET)[-1:],ltoa(WEADCCR)[-1:],ltoa(ADCCR)[-1:])]

################################################################################
#
class PAR_CSR_1:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_1):

        MEAS_CLR = (PAR_CSR_1 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_1 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_1 & 0x600) >> 9
        MRANGE = (PAR_CSR_1 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_1 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_CSR_2:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_2):

        MEAS_CLR = (PAR_CSR_2 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_2 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_2 & 0x600) >> 9
        MRANGE = (PAR_CSR_2 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_2 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_CSR_3:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_3):

        MEAS_CLR = (PAR_CSR_3 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_3 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_3 & 0x600) >> 9
        MRANGE = (PAR_CSR_3 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_3 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_CSR_4:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_4):

        MEAS_CLR = (PAR_CSR_4 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_4 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_4 & 0x600) >> 9
        MRANGE = (PAR_CSR_4 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_4 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_CSR_5:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_5):

        MEAS_CLR = (PAR_CSR_5 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_5 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_5 & 0x600) >> 9
        MRANGE = (PAR_CSR_5 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_5 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_CSR_6:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_6):

        MEAS_CLR = (PAR_CSR_6 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_6 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_6 & 0x600) >> 9
        MRANGE = (PAR_CSR_6 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_6 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_CSR_7:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_7):

        MEAS_CLR = (PAR_CSR_7 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_7 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_7 & 0x600) >> 9
        MRANGE = (PAR_CSR_7 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_7 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_CSR_8:

    @staticmethod
    def description():
        return ['%9s%10s%9s%7s%9s' % ('MEAS_CLR', 'CAP_STATE', 'CAP_MODE', 'MRANGE', 'SYNC_SEL'),'%9s%10s%9s%7s%9s' % ('--------', '---------', '--------', '------', '--------')]

    @staticmethod
    def decode(PAR_CSR_8):

        MEAS_CLR = (PAR_CSR_8 & 0x8000) >> 15
        CAP_STATE = (PAR_CSR_8 & 0x7000) >> 12
        CAP_MODE = (PAR_CSR_8 & 0x600) >> 9
        MRANGE = (PAR_CSR_8 & 0xf0) >> 4
        SYNC_SEL = (PAR_CSR_8 & 0x7) >> 0

        return ['%9s%10s%9s%7s%9s' % (ltoa(MEAS_CLR)[-1:],ltoa(CAP_STATE)[-1:],ltoa(CAP_MODE)[-1:],ltoa(MRANGE)[-1:],ltoa(SYNC_SEL)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_1:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_1):

        FIRST = (PAR_FIFO_MTAG_1 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_1 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_1 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_1 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_2:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_2):

        FIRST = (PAR_FIFO_MTAG_2 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_2 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_2 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_2 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_3:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_3):

        FIRST = (PAR_FIFO_MTAG_3 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_3 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_3 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_3 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_4:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_4):

        FIRST = (PAR_FIFO_MTAG_4 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_4 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_4 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_4 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_5:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_5):

        FIRST = (PAR_FIFO_MTAG_5 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_5 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_5 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_5 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_6:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_6):

        FIRST = (PAR_FIFO_MTAG_6 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_6 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_6 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_6 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_7:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_7):

        FIRST = (PAR_FIFO_MTAG_7 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_7 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_7 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_7 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_MTAG_8:

    @staticmethod
    def description():
        return ['%6s%5s%5s%7s' % ('FIRST', 'SYNC', 'LAST', 'MRANGE'),'%6s%5s%5s%7s' % ('-----', '----', '----', '------')]

    @staticmethod
    def decode(PAR_FIFO_MTAG_8):

        FIRST = (PAR_FIFO_MTAG_8 & 0x80) >> 7
        SYNC = (PAR_FIFO_MTAG_8 & 0x40) >> 6
        LAST = (PAR_FIFO_MTAG_8 & 0x20) >> 5
        MRANGE = (PAR_FIFO_MTAG_8 & 0xf) >> 0

        return ['%6s%5s%5s%7s' % (ltoa(FIRST)[-1:],ltoa(SYNC)[-1:],ltoa(LAST)[-1:],ltoa(MRANGE)[-1:])]

################################################################################
#
class PAR_FIFO_RESULT_1:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_1):

        ADC = (PAR_FIFO_RESULT_1 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_RESULT_2:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_2):

        ADC = (PAR_FIFO_RESULT_2 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_RESULT_3:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_3):

        ADC = (PAR_FIFO_RESULT_3 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_RESULT_4:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_4):

        ADC = (PAR_FIFO_RESULT_4 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_RESULT_5:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_5):

        ADC = (PAR_FIFO_RESULT_5 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_RESULT_6:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_6):

        ADC = (PAR_FIFO_RESULT_6 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_RESULT_7:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_7):

        ADC = (PAR_FIFO_RESULT_7 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_RESULT_8:

    @staticmethod
    def description():
        return ['%5s' % ('ADC',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_FIFO_RESULT_8):

        ADC = (PAR_FIFO_RESULT_8 & 0xffff) >> 0

        return ['%5s' % (ltoa(ADC)[-4:])]

################################################################################
#
class PAR_FIFO_SAMPLES_1:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_1):

        COUNT = (PAR_FIFO_SAMPLES_1 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_FIFO_SAMPLES_2:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_2):

        COUNT = (PAR_FIFO_SAMPLES_2 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_FIFO_SAMPLES_3:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_3):

        COUNT = (PAR_FIFO_SAMPLES_3 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_FIFO_SAMPLES_4:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_4):

        COUNT = (PAR_FIFO_SAMPLES_4 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_FIFO_SAMPLES_5:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_5):

        COUNT = (PAR_FIFO_SAMPLES_5 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_FIFO_SAMPLES_6:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_6):

        COUNT = (PAR_FIFO_SAMPLES_6 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_FIFO_SAMPLES_7:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_7):

        COUNT = (PAR_FIFO_SAMPLES_7 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_FIFO_SAMPLES_8:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_FIFO_SAMPLES_8):

        COUNT = (PAR_FIFO_SAMPLES_8 & 0xfff) >> 0

        return ['%6s' % (ltoa(COUNT)[-3:])]

################################################################################
#
class PAR_NUM_SAMPLES_1:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_1):

        SAMPLES = (PAR_NUM_SAMPLES_1 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_NUM_SAMPLES_2:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_2):

        SAMPLES = (PAR_NUM_SAMPLES_2 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_NUM_SAMPLES_3:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_3):

        SAMPLES = (PAR_NUM_SAMPLES_3 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_NUM_SAMPLES_4:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_4):

        SAMPLES = (PAR_NUM_SAMPLES_4 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_NUM_SAMPLES_5:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_5):

        SAMPLES = (PAR_NUM_SAMPLES_5 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_NUM_SAMPLES_6:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_6):

        SAMPLES = (PAR_NUM_SAMPLES_6 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_NUM_SAMPLES_7:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_7):

        SAMPLES = (PAR_NUM_SAMPLES_7 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_NUM_SAMPLES_8:

    @staticmethod
    def description():
        return ['%8s' % ('SAMPLES',),'%8s' % ('-------',)]

    @staticmethod
    def decode(PAR_NUM_SAMPLES_8):

        SAMPLES = (PAR_NUM_SAMPLES_8 & 0xffff) >> 0

        return ['%8s' % (ltoa(SAMPLES)[-4:])]

################################################################################
#
class PAR_SKIP_1:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_1):

        COUNT = (PAR_SKIP_1 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SKIP_2:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_2):

        COUNT = (PAR_SKIP_2 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SKIP_3:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_3):

        COUNT = (PAR_SKIP_3 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SKIP_4:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_4):

        COUNT = (PAR_SKIP_4 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SKIP_5:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_5):

        COUNT = (PAR_SKIP_5 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SKIP_6:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_6):

        COUNT = (PAR_SKIP_6 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SKIP_7:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_7):

        COUNT = (PAR_SKIP_7 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SKIP_8:

    @staticmethod
    def description():
        return ['%6s' % ('COUNT',),'%6s' % ('-----',)]

    @staticmethod
    def decode(PAR_SKIP_8):

        COUNT = (PAR_SKIP_8 & 0xffff) >> 0

        return ['%6s' % (ltoa(COUNT)[-4:])]

################################################################################
#
class PAR_SRATE:

    @staticmethod
    def description():
        return ['%5s' % ('SR',),'%5s' % ('----',)]

    @staticmethod
    def decode(PAR_SRATE):

        SR = (PAR_SRATE & 0xffff) >> 0

        return ['%5s' % (ltoa(SR)[-4:])]

################################################################################
#
class SE_RELAY:

    @staticmethod
    def description():
        return ['%10s%10s' % ('GS_TO_GND', 'SENSE_RLY'),'%10s%10s' % ('---------', '---------')]

    @staticmethod
    def decode(SE_RELAY):

        GS_TO_GND = (SE_RELAY & 0x8000) >> 15
        SENSE_RLY = (SE_RELAY & 0xff) >> 0

        return ['%10s%10s' % (ltoa(GS_TO_GND)[-1:],ltoa(SENSE_RLY)[-2:])]

#################################################################################
registry['decoders']['generic']['AB_RELAY']           = AB_RELAY.description, AB_RELAY.decode
registry['decoders']['generic']['ALARM']              = ALARM.description, ALARM.decode
registry['decoders']['generic']['BOARD_CSR']          = BOARD_CSR.description, BOARD_CSR.decode
registry['decoders']['generic']['CA_RELAY']           = CA_RELAY.description, CA_RELAY.decode
registry['decoders']['generic']['CH1_COMP']           = CH1_COMP.description, CH1_COMP.decode
registry['decoders']['generic']['CH1_CSR']            = CH1_CSR.description, CH1_CSR.decode
registry['decoders']['generic']['CH1_FORCEDAC']       = CH1_FORCEDAC.description, CH1_FORCEDAC.decode
registry['decoders']['generic']['CH2_COMP']           = CH2_COMP.description, CH2_COMP.decode
registry['decoders']['generic']['CH2_CSR']            = CH2_CSR.description, CH2_CSR.decode
registry['decoders']['generic']['CH2_FORCEDAC']       = CH2_FORCEDAC.description, CH2_FORCEDAC.decode
registry['decoders']['generic']['CH3_COMP']           = CH3_COMP.description, CH3_COMP.decode
registry['decoders']['generic']['CH3_CSR']            = CH3_CSR.description, CH3_CSR.decode
registry['decoders']['generic']['CH3_FORCEDAC']       = CH3_FORCEDAC.description, CH3_FORCEDAC.decode
registry['decoders']['generic']['CH4_COMP']           = CH4_COMP.description, CH4_COMP.decode
registry['decoders']['generic']['CH4_CSR']            = CH4_CSR.description, CH4_CSR.decode
registry['decoders']['generic']['CH4_FORCEDAC']       = CH4_FORCEDAC.description, CH4_FORCEDAC.decode
registry['decoders']['generic']['CH5_COMP']           = CH5_COMP.description, CH5_COMP.decode
registry['decoders']['generic']['CH5_CSR']            = CH5_CSR.description, CH5_CSR.decode
registry['decoders']['generic']['CH5_FORCEDAC']       = CH5_FORCEDAC.description, CH5_FORCEDAC.decode
registry['decoders']['generic']['CH6_COMP']           = CH6_COMP.description, CH6_COMP.decode
registry['decoders']['generic']['CH6_CSR']            = CH6_CSR.description, CH6_CSR.decode
registry['decoders']['generic']['CH6_FORCEDAC']       = CH6_FORCEDAC.description, CH6_FORCEDAC.decode
registry['decoders']['generic']['CH7_COMP']           = CH7_COMP.description, CH7_COMP.decode
registry['decoders']['generic']['CH7_CSR']            = CH7_CSR.description, CH7_CSR.decode
registry['decoders']['generic']['CH7_FORCEDAC']       = CH7_FORCEDAC.description, CH7_FORCEDAC.decode
registry['decoders']['generic']['CH8_COMP']           = CH8_COMP.description, CH8_COMP.decode
registry['decoders']['generic']['CH8_CSR']            = CH8_CSR.description, CH8_CSR.decode
registry['decoders']['generic']['CH8_FORCEDAC']       = CH8_FORCEDAC.description, CH8_FORCEDAC.decode
registry['decoders']['generic']['CLAMPDAC_1_4']       = CLAMPDAC_1_4.description, CLAMPDAC_1_4.decode
registry['decoders']['generic']['CLAMPDAC_5_8']       = CLAMPDAC_5_8.description, CLAMPDAC_5_8.decode
registry['decoders']['generic']['DIFF_RELAY']         = DIFF_RELAY.description, DIFF_RELAY.decode
registry['decoders']['generic']['FO_RELAY']           = FO_RELAY.description, FO_RELAY.decode
registry['decoders']['generic']['GATEOFF']            = GATEOFF.description, GATEOFF.decode
registry['decoders']['generic']['GATEON']             = GATEON.description, GATEON.decode
registry['decoders']['generic']['IDENT']              = IDENT.description, IDENT.decode
registry['decoders']['generic']['IDPROM']             = IDPROM.description, IDPROM.decode
registry['decoders']['generic']['ISHARE_EXTERNAL']    = ISHARE_EXTERNAL.description, ISHARE_EXTERNAL.decode
registry['decoders']['generic']['ISHARE_INTERNAL']    = ISHARE_INTERNAL.description, ISHARE_INTERNAL.decode
registry['decoders']['generic']['MELTDOWN']           = MELTDOWN.description, MELTDOWN.decode
registry['decoders']['generic']['P20V_POS_RAIL_EN']   = P20V_POS_RAIL_EN.description, P20V_POS_RAIL_EN.decode
registry['decoders']['generic']['PAR_ADC_CSR']        = PAR_ADC_CSR.description, PAR_ADC_CSR.decode
registry['decoders']['generic']['PAR_CSR_1']          = PAR_CSR_1.description, PAR_CSR_1.decode
registry['decoders']['generic']['PAR_CSR_2']          = PAR_CSR_2.description, PAR_CSR_2.decode
registry['decoders']['generic']['PAR_CSR_3']          = PAR_CSR_3.description, PAR_CSR_3.decode
registry['decoders']['generic']['PAR_CSR_4']          = PAR_CSR_4.description, PAR_CSR_4.decode
registry['decoders']['generic']['PAR_CSR_5']          = PAR_CSR_5.description, PAR_CSR_5.decode
registry['decoders']['generic']['PAR_CSR_6']          = PAR_CSR_6.description, PAR_CSR_6.decode
registry['decoders']['generic']['PAR_CSR_7']          = PAR_CSR_7.description, PAR_CSR_7.decode
registry['decoders']['generic']['PAR_CSR_8']          = PAR_CSR_8.description, PAR_CSR_8.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_1']    = PAR_FIFO_MTAG_1.description, PAR_FIFO_MTAG_1.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_2']    = PAR_FIFO_MTAG_2.description, PAR_FIFO_MTAG_2.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_3']    = PAR_FIFO_MTAG_3.description, PAR_FIFO_MTAG_3.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_4']    = PAR_FIFO_MTAG_4.description, PAR_FIFO_MTAG_4.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_5']    = PAR_FIFO_MTAG_5.description, PAR_FIFO_MTAG_5.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_6']    = PAR_FIFO_MTAG_6.description, PAR_FIFO_MTAG_6.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_7']    = PAR_FIFO_MTAG_7.description, PAR_FIFO_MTAG_7.decode
registry['decoders']['generic']['PAR_FIFO_MTAG_8']    = PAR_FIFO_MTAG_8.description, PAR_FIFO_MTAG_8.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_1']  = PAR_FIFO_RESULT_1.description, PAR_FIFO_RESULT_1.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_2']  = PAR_FIFO_RESULT_2.description, PAR_FIFO_RESULT_2.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_3']  = PAR_FIFO_RESULT_3.description, PAR_FIFO_RESULT_3.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_4']  = PAR_FIFO_RESULT_4.description, PAR_FIFO_RESULT_4.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_5']  = PAR_FIFO_RESULT_5.description, PAR_FIFO_RESULT_5.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_6']  = PAR_FIFO_RESULT_6.description, PAR_FIFO_RESULT_6.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_7']  = PAR_FIFO_RESULT_7.description, PAR_FIFO_RESULT_7.decode
registry['decoders']['generic']['PAR_FIFO_RESULT_8']  = PAR_FIFO_RESULT_8.description, PAR_FIFO_RESULT_8.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_1'] = PAR_FIFO_SAMPLES_1.description, PAR_FIFO_SAMPLES_1.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_2'] = PAR_FIFO_SAMPLES_2.description, PAR_FIFO_SAMPLES_2.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_3'] = PAR_FIFO_SAMPLES_3.description, PAR_FIFO_SAMPLES_3.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_4'] = PAR_FIFO_SAMPLES_4.description, PAR_FIFO_SAMPLES_4.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_5'] = PAR_FIFO_SAMPLES_5.description, PAR_FIFO_SAMPLES_5.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_6'] = PAR_FIFO_SAMPLES_6.description, PAR_FIFO_SAMPLES_6.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_7'] = PAR_FIFO_SAMPLES_7.description, PAR_FIFO_SAMPLES_7.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES_8'] = PAR_FIFO_SAMPLES_8.description, PAR_FIFO_SAMPLES_8.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_1']  = PAR_NUM_SAMPLES_1.description, PAR_NUM_SAMPLES_1.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_2']  = PAR_NUM_SAMPLES_2.description, PAR_NUM_SAMPLES_2.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_3']  = PAR_NUM_SAMPLES_3.description, PAR_NUM_SAMPLES_3.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_4']  = PAR_NUM_SAMPLES_4.description, PAR_NUM_SAMPLES_4.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_5']  = PAR_NUM_SAMPLES_5.description, PAR_NUM_SAMPLES_5.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_6']  = PAR_NUM_SAMPLES_6.description, PAR_NUM_SAMPLES_6.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_7']  = PAR_NUM_SAMPLES_7.description, PAR_NUM_SAMPLES_7.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES_8']  = PAR_NUM_SAMPLES_8.description, PAR_NUM_SAMPLES_8.decode
registry['decoders']['generic']['PAR_SKIP_1']         = PAR_SKIP_1.description, PAR_SKIP_1.decode
registry['decoders']['generic']['PAR_SKIP_2']         = PAR_SKIP_2.description, PAR_SKIP_2.decode
registry['decoders']['generic']['PAR_SKIP_3']         = PAR_SKIP_3.description, PAR_SKIP_3.decode
registry['decoders']['generic']['PAR_SKIP_4']         = PAR_SKIP_4.description, PAR_SKIP_4.decode
registry['decoders']['generic']['PAR_SKIP_5']         = PAR_SKIP_5.description, PAR_SKIP_5.decode
registry['decoders']['generic']['PAR_SKIP_6']         = PAR_SKIP_6.description, PAR_SKIP_6.decode
registry['decoders']['generic']['PAR_SKIP_7']         = PAR_SKIP_7.description, PAR_SKIP_7.decode
registry['decoders']['generic']['PAR_SKIP_8']         = PAR_SKIP_8.description, PAR_SKIP_8.decode
registry['decoders']['generic']['PAR_SRATE']          = PAR_SRATE.description, PAR_SRATE.decode
registry['decoders']['generic']['SE_RELAY']           = SE_RELAY.description, SE_RELAY.decode


#################################################################################
registry['decoders']['generic']['CSR']                = CH1_CSR.description, CH1_CSR.decode
registry['decoders']['generic']['COMP']               = CH1_COMP.description, CH1_COMP.decode
registry['decoders']['generic']['FORCEDAC']           = CH1_FORCEDAC.description, CH1_FORCEDAC.decode
registry['decoders']['generic']['CLAMPDAC']           = CLAMPDAC_1_4.description, CLAMPDAC_1_4.decode
registry['decoders']['generic']['PAR_CSR']            = PAR_CSR_2.description, PAR_CSR_2.decode
registry['decoders']['generic']['PAR_FIFO_MTAG']      = PAR_FIFO_MTAG_2.description, PAR_FIFO_MTAG_2.decode
registry['decoders']['generic']['PAR_FIFO_RESULT']    = PAR_FIFO_RESULT_2.description, PAR_FIFO_RESULT_2.decode
registry['decoders']['generic']['PAR_FIFO_SAMPLES']   = PAR_FIFO_SAMPLES_2.description, PAR_FIFO_SAMPLES_2.decode
registry['decoders']['generic']['PAR_NUM_SAMPLES']    = PAR_NUM_SAMPLES_1.description, PAR_NUM_SAMPLES_1.decode
registry['decoders']['generic']['PAR_SKIP']           = PAR_SKIP_1.description, PAR_SKIP_1.decode
