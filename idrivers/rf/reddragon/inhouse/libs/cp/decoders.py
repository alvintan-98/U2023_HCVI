#!/usr/bin/python3
# Tue Jun 25 15:53:09 2019
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class ADC_CONF:

    @staticmethod
    def description():
        return ['%14s%12s%9s%10s%12s%10s%12s' % ('CONFIG_UPDATE', 'CHAN_CONFIG', 'CHAN_SEL', 'BANDWIDTH', 'REF_BUF_SEL', 'SEQUENCER', 'READ_CONFIG'),'%14s%12s%9s%10s%12s%10s%12s' % ('-------------', '-----------', '--------', '---------', '-----------', '---------', '-----------')]

    @staticmethod
    def decode(ADC_CONF):

        FIELD_CONFIG_UPDATE = (ADC_CONF & 0x2000) >> 13
        FIELD_CHAN_CONFIG = (ADC_CONF & 0x1c00) >> 10
        FIELD_CHAN_SEL = (ADC_CONF & 0x380) >> 7
        FIELD_BANDWIDTH = (ADC_CONF & 0x40) >> 6
        FIELD_REF_BUF_SEL = (ADC_CONF & 0x38) >> 3
        FIELD_SEQUENCER = (ADC_CONF & 0x6) >> 1
        FIELD_READ_CONFIG = (ADC_CONF & 0x1) >> 0

        return ['%14s%12s%9s%10s%12s%10s%12s' % (ltoa(FIELD_CONFIG_UPDATE)[-1:],ltoa(FIELD_CHAN_CONFIG)[-1:],ltoa(FIELD_CHAN_SEL)[-1:],ltoa(FIELD_BANDWIDTH)[-1:],ltoa(FIELD_REF_BUF_SEL)[-1:],ltoa(FIELD_SEQUENCER)[-1:],ltoa(FIELD_READ_CONFIG)[-1:])]

################################################################################
#
class ADC_CONFIG:

    @staticmethod
    def description():
        return ['%7s%9s%9s%10s%12s%10s%9s' % ('UPDATE', 'CHAN_CFG', 'CHAN_SEL', 'BANDWIDTH', 'REF_BUF_SEL', 'SEQUENCER', 'READ_CFG'),'%7s%9s%9s%10s%12s%10s%9s' % ('------', '--------', '--------', '---------', '-----------', '---------', '--------')]

    @staticmethod
    def decode(ADC_CONFIG):

        FIELD_UPDATE = (ADC_CONFIG & 0x2000) >> 13
        FIELD_CHAN_CFG = (ADC_CONFIG & 0x1c00) >> 10
        FIELD_CHAN_SEL = (ADC_CONFIG & 0x380) >> 7
        FIELD_BANDWIDTH = (ADC_CONFIG & 0x40) >> 6
        FIELD_REF_BUF_SEL = (ADC_CONFIG & 0x38) >> 3
        FIELD_SEQUENCER = (ADC_CONFIG & 0x6) >> 1
        FIELD_READ_CFG = (ADC_CONFIG & 0x1) >> 0

        return ['%7s%9s%9s%10s%12s%10s%9s' % (ltoa(FIELD_UPDATE)[-1:],ltoa(FIELD_CHAN_CFG)[-1:],ltoa(FIELD_CHAN_SEL)[-1:],ltoa(FIELD_BANDWIDTH)[-1:],ltoa(FIELD_REF_BUF_SEL)[-1:],ltoa(FIELD_SEQUENCER)[-1:],ltoa(FIELD_READ_CFG)[-1:])]

################################################################################
#
class ADC_DAT:

    @staticmethod
    def description():
        return ['%9s%7s%5s' % ('SOFTINIT', 'DATVAL', 'DATA'),'%9s%7s%5s' % ('--------', '------', '----')]

    @staticmethod
    def decode(ADC_DAT):

        FIELD_SOFTINIT = (ADC_DAT & 0x8000) >> 15
        FIELD_DATVAL = (ADC_DAT & 0x4000) >> 14
        FIELD_DATA = (ADC_DAT & 0x3fff) >> 0

        return ['%9s%7s%5s' % (ltoa(FIELD_SOFTINIT)[-1:],ltoa(FIELD_DATVAL)[-1:],ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class ADC_DATA:

    @staticmethod
    def description():
        return ['%22s%15s%13s' % ('MSB_ADC_SOFTINIT_DONE', 'MSB_ADC_DATVAL', 'MSB_ADC_DATA'),'%22s%15s%13s' % ('---------------------', '--------------', '------------')]

    @staticmethod
    def decode(ADC_DATA):

        FIELD_MSB_ADC_SOFTINIT_DONE = (ADC_DATA & 0x8000) >> 15
        FIELD_MSB_ADC_DATVAL = (ADC_DATA & 0x4000) >> 14
        FIELD_MSB_ADC_DATA = (ADC_DATA & 0x3fff) >> 0

        return ['%22s%15s%13s' % (ltoa(FIELD_MSB_ADC_SOFTINIT_DONE)[-1:],ltoa(FIELD_MSB_ADC_DATVAL)[-1:],ltoa(FIELD_MSB_ADC_DATA)[-4:])]

################################################################################
#
class ANA_MUX:

    @staticmethod
    def description():
        return ['%12s%11s%12s%11s' % ('ANAMUX_EN_C', 'ANAMUX_A_C', 'ANAMUX_EN_B', 'ANAMUX_A_B'),'%12s%11s%12s%11s' % ('-----------', '----------', '-----------', '----------')]

    @staticmethod
    def decode(ANA_MUX):

        FIELD_ANAMUX_EN_C = (ANA_MUX & 0x2000) >> 13
        FIELD_ANAMUX_A_C = (ANA_MUX & 0x1c00) >> 10
        FIELD_ANAMUX_EN_B = (ANA_MUX & 0x100) >> 8
        FIELD_ANAMUX_A_B = (ANA_MUX & 0xe0) >> 5

        return ['%12s%11s%12s%11s' % (ltoa(FIELD_ANAMUX_EN_C)[-1:],ltoa(FIELD_ANAMUX_A_C)[-1:],ltoa(FIELD_ANAMUX_EN_B)[-1:],ltoa(FIELD_ANAMUX_A_B)[-1:])]

################################################################################
#
class ATTEN:

    @staticmethod
    def description():
        return ['%8s%9s%9s' % ('ATEN_LE', 'ATEN_SEL', 'ATEN_DAT'),'%8s%9s%9s' % ('-------', '--------', '--------')]

    @staticmethod
    def decode(ATTEN):

        FIELD_ATEN_LE = (ATTEN & 0x2000) >> 13
        FIELD_ATEN_SEL = (ATTEN & 0xf00) >> 8
        FIELD_ATEN_DAT = (ATTEN & 0x7f) >> 0

        return ['%8s%9s%9s' % (ltoa(FIELD_ATEN_LE)[-1:],ltoa(FIELD_ATEN_SEL)[-1:],ltoa(FIELD_ATEN_DAT)[-2:])]

################################################################################
#
class BDID:

    @staticmethod
    def description():
        return ['%13s%9s' % ('MANUFACTURER', 'BOARD_ID'),'%13s%9s' % ('------------', '--------')]

    @staticmethod
    def decode(BDID):

        FIELD_MANUFACTURER = (BDID & 0x4000) >> 14
        FIELD_BOARD_ID = (BDID & 0x3fff) >> 0

        return ['%13s%9s' % (ltoa(FIELD_MANUFACTURER)[-1:],ltoa(FIELD_BOARD_ID)[-4:])]

################################################################################
#
class BRD_CSR:

    @staticmethod
    def description():
        return ['%13s%12s' % ('MSB_FPGA_RST', 'ALL_MOD_RST'),'%13s%12s' % ('------------', '-----------')]

    @staticmethod
    def decode(BRD_CSR):

        FIELD_MSB_FPGA_RST = (BRD_CSR & 0x8000) >> 15
        FIELD_ALL_MOD_RST = (BRD_CSR & 0x1) >> 0

        return ['%13s%12s' % (ltoa(FIELD_MSB_FPGA_RST)[-1:],ltoa(FIELD_ALL_MOD_RST)[-1:])]

################################################################################
#
class DET_ENA:

    @staticmethod
    def description():
        return ['%9s%9s%9s%9s%9s' % ('DETECT_5', 'DETECT_4', 'DETECT_3', 'DETECT_2', 'DETECT_1'),'%9s%9s%9s%9s%9s' % ('--------', '--------', '--------', '--------', '--------')]

    @staticmethod
    def decode(DET_ENA):

        FIELD_DETECT_5 = (DET_ENA & 0x10) >> 4
        FIELD_DETECT_4 = (DET_ENA & 0x8) >> 3
        FIELD_DETECT_3 = (DET_ENA & 0x4) >> 2
        FIELD_DETECT_2 = (DET_ENA & 0x2) >> 1
        FIELD_DETECT_1 = (DET_ENA & 0x1) >> 0

        return ['%9s%9s%9s%9s%9s' % (ltoa(FIELD_DETECT_5)[-1:],ltoa(FIELD_DETECT_4)[-1:],ltoa(FIELD_DETECT_3)[-1:],ltoa(FIELD_DETECT_2)[-1:],ltoa(FIELD_DETECT_1)[-1:])]

################################################################################
#
class DIGIPOT0:

    @staticmethod
    def description():
        return ['%12s%13s%10s' % ('DP0_RDACBIT', 'DP0_SHUTDOWN', 'DP0_SCALE'),'%12s%13s%10s' % ('-----------', '------------', '---------')]

    @staticmethod
    def decode(DIGIPOT0):

        FIELD_DP0_RDACBIT = (DIGIPOT0 & 0x200) >> 9
        FIELD_DP0_SHUTDOWN = (DIGIPOT0 & 0x100) >> 8
        FIELD_DP0_SCALE = (DIGIPOT0 & 0xff) >> 0

        return ['%12s%13s%10s' % (ltoa(FIELD_DP0_RDACBIT)[-1:],ltoa(FIELD_DP0_SHUTDOWN)[-1:],ltoa(FIELD_DP0_SCALE)[-2:])]

################################################################################
#
class DIGIPOT1:

    @staticmethod
    def description():
        return ['%12s%13s%10s' % ('DP1_RDACBIT', 'DP1_SHUTDOWN', 'DP1_SCALE'),'%12s%13s%10s' % ('-----------', '------------', '---------')]

    @staticmethod
    def decode(DIGIPOT1):

        FIELD_DP1_RDACBIT = (DIGIPOT1 & 0x200) >> 9
        FIELD_DP1_SHUTDOWN = (DIGIPOT1 & 0x100) >> 8
        FIELD_DP1_SCALE = (DIGIPOT1 & 0xff) >> 0

        return ['%12s%13s%10s' % (ltoa(FIELD_DP1_RDACBIT)[-1:],ltoa(FIELD_DP1_SHUTDOWN)[-1:],ltoa(FIELD_DP1_SCALE)[-2:])]

################################################################################
#
class DSA_CH:

    @staticmethod
    def description():
        return ['%4s' % ('DAT',),'%4s' % ('---',)]

    @staticmethod
    def decode(DSA_CH):

        FIELD_DAT = (DSA_CH & 0x7f) >> 0

        return ['%4s' % (ltoa(FIELD_DAT)[-2:])]

################################################################################
#
class DSA_CH_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DSA_CH_P):

        FIELD_ADR = (DSA_CH_P & 0xff) >> 0

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class D_IN_MODE:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s' % ('SW116', 'SW115', 'SW112', 'SW111'),'%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(D_IN_MODE):

        FIELD_SW116 = (D_IN_MODE & 0x40) >> 6
        FIELD_SW115 = (D_IN_MODE & 0x10) >> 4
        FIELD_SW112 = (D_IN_MODE & 0x4) >> 2
        FIELD_SW111 = (D_IN_MODE & 0x1) >> 0

        return ['%6s%6s%6s%6s' % (ltoa(FIELD_SW116)[-1:],ltoa(FIELD_SW115)[-1:],ltoa(FIELD_SW112)[-1:],ltoa(FIELD_SW111)[-1:])]

################################################################################
#
class D_OUT_MODE1:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % ('SW129', 'SW125', 'SW126', 'SW128', 'SW134', 'SW130', 'SW131', 'SW133'),'%6s%6s%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(D_OUT_MODE1):

        FIELD_SW129 = (D_OUT_MODE1 & 0x1000) >> 12
        FIELD_SW125 = (D_OUT_MODE1 & 0x400) >> 10
        FIELD_SW126 = (D_OUT_MODE1 & 0x200) >> 9
        FIELD_SW128 = (D_OUT_MODE1 & 0x100) >> 8
        FIELD_SW134 = (D_OUT_MODE1 & 0x10) >> 4
        FIELD_SW130 = (D_OUT_MODE1 & 0x4) >> 2
        FIELD_SW131 = (D_OUT_MODE1 & 0x2) >> 1
        FIELD_SW133 = (D_OUT_MODE1 & 0x1) >> 0

        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_SW129)[-1:],ltoa(FIELD_SW125)[-1:],ltoa(FIELD_SW126)[-1:],ltoa(FIELD_SW128)[-1:],ltoa(FIELD_SW134)[-1:],ltoa(FIELD_SW130)[-1:],ltoa(FIELD_SW131)[-1:],ltoa(FIELD_SW133)[-1:])]

################################################################################
#
class D_OUT_MODE2:

    @staticmethod
    def description():
        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % ('SW139', 'SW135', 'SW136', 'SW138', 'SW144', 'SW140', 'SW141', 'SW143'),'%6s%6s%6s%6s%6s%6s%6s%6s' % ('-----', '-----', '-----', '-----', '-----', '-----', '-----', '-----')]

    @staticmethod
    def decode(D_OUT_MODE2):

        FIELD_SW139 = (D_OUT_MODE2 & 0x1000) >> 12
        FIELD_SW135 = (D_OUT_MODE2 & 0x400) >> 10
        FIELD_SW136 = (D_OUT_MODE2 & 0x200) >> 9
        FIELD_SW138 = (D_OUT_MODE2 & 0x100) >> 8
        FIELD_SW144 = (D_OUT_MODE2 & 0x10) >> 4
        FIELD_SW140 = (D_OUT_MODE2 & 0x4) >> 2
        FIELD_SW141 = (D_OUT_MODE2 & 0x2) >> 1
        FIELD_SW143 = (D_OUT_MODE2 & 0x1) >> 0

        return ['%6s%6s%6s%6s%6s%6s%6s%6s' % (ltoa(FIELD_SW139)[-1:],ltoa(FIELD_SW135)[-1:],ltoa(FIELD_SW136)[-1:],ltoa(FIELD_SW138)[-1:],ltoa(FIELD_SW144)[-1:],ltoa(FIELD_SW140)[-1:],ltoa(FIELD_SW141)[-1:],ltoa(FIELD_SW143)[-1:])]

################################################################################
#
class EEPROM_REV:

    @staticmethod
    def description():
        return ['%9s%15s%14s%13s%15s' % ('FPGA_REV', 'BRD_I2C_RD_DAT', 'BRD_I2C_WR_EN', 'BRD_I2C_SCLK', 'BRD_I2C_WR_DAT'),'%9s%15s%14s%13s%15s' % ('--------', '--------------', '-------------', '------------', '--------------')]

    @staticmethod
    def decode(EEPROM_REV):

        FIELD_FPGA_REV = (EEPROM_REV & 0xff00) >> 8
        FIELD_BRD_I2C_RD_DAT = (EEPROM_REV & 0x80) >> 7
        FIELD_BRD_I2C_WR_EN = (EEPROM_REV & 0x4) >> 2
        FIELD_BRD_I2C_SCLK = (EEPROM_REV & 0x2) >> 1
        FIELD_BRD_I2C_WR_DAT = (EEPROM_REV & 0x1) >> 0

        return ['%9s%15s%14s%13s%15s' % (ltoa(FIELD_FPGA_REV)[-2:],ltoa(FIELD_BRD_I2C_RD_DAT)[-1:],ltoa(FIELD_BRD_I2C_WR_EN)[-1:],ltoa(FIELD_BRD_I2C_SCLK)[-1:],ltoa(FIELD_BRD_I2C_WR_DAT)[-1:])]

################################################################################
#
class INVENTORY:

    @staticmethod
    def description():
        return ['%11s%10s' % ('EEPROM_SCL', 'EEROM_SDA'),'%11s%10s' % ('----------', '---------')]

    @staticmethod
    def decode(INVENTORY):

        FIELD_EEPROM_SCL = (INVENTORY & 0x2) >> 1
        FIELD_EEROM_SDA = (INVENTORY & 0x1) >> 0

        return ['%11s%10s' % (ltoa(FIELD_EEPROM_SCL)[-1:],ltoa(FIELD_EEROM_SDA)[-1:])]

################################################################################
#
class JTAG_OVER:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('ENA', 'TDI', 'TDO', 'TMS', 'TCK'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(JTAG_OVER):

        FIELD_ENA = (JTAG_OVER & 0x80) >> 7
        FIELD_TDI = (JTAG_OVER & 0x8) >> 3
        FIELD_TDO = (JTAG_OVER & 0x4) >> 2
        FIELD_TMS = (JTAG_OVER & 0x2) >> 1
        FIELD_TCK = (JTAG_OVER & 0x1) >> 0

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_ENA)[-1:],ltoa(FIELD_TDI)[-1:],ltoa(FIELD_TDO)[-1:],ltoa(FIELD_TMS)[-1:],ltoa(FIELD_TCK)[-1:])]

################################################################################
#
class MOD0_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD0_BASE_ADDR):

        FIELD_UNUSED = (MOD0_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD0_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD0_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD0_CLKCNTS):

        FIELD_MOD0_CLKCNTS = (MOD0_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD0_CLKCNTS)[-4:])]

################################################################################
#
class MOD0_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD0_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD0_CLKCNTV):

        FIELD_MOD0_CLKCNTV = (MOD0_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD0_CLKCNTV)[-4:])]

################################################################################
#
class MOD0_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M0I2CRDAT', 'M0I2CSCLK', 'M0I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD0_EEPROM):

        FIELD_M0I2CRDAT = (MOD0_EEPROM & 0x80) >> 7
        FIELD_M0I2CSCLK = (MOD0_EEPROM & 0x2) >> 1
        FIELD_M0I2CWDAT = (MOD0_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M0I2CRDAT)[-1:],ltoa(FIELD_M0I2CSCLK)[-1:],ltoa(FIELD_M0I2CWDAT)[-1:])]

################################################################################
#
class MOD1_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD1_BASE_ADDR):

        FIELD_UNUSED = (MOD1_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD1_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD1_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD1_CLKCNTS):

        FIELD_MOD1_CLKCNTS = (MOD1_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD1_CLKCNTS)[-4:])]

################################################################################
#
class MOD1_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD1_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD1_CLKCNTV):

        FIELD_MOD1_CLKCNTV = (MOD1_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD1_CLKCNTV)[-4:])]

################################################################################
#
class MOD1_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M1I2CRDAT', 'M1I2CSCLK', 'M1I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD1_EEPROM):

        FIELD_M1I2CRDAT = (MOD1_EEPROM & 0x80) >> 7
        FIELD_M1I2CSCLK = (MOD1_EEPROM & 0x2) >> 1
        FIELD_M1I2CWDAT = (MOD1_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M1I2CRDAT)[-1:],ltoa(FIELD_M1I2CSCLK)[-1:],ltoa(FIELD_M1I2CWDAT)[-1:])]

################################################################################
#
class MOD2_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD2_BASE_ADDR):

        FIELD_UNUSED = (MOD2_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD2_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD2_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD2_CLKCNTS):

        FIELD_MOD2_CLKCNTS = (MOD2_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD2_CLKCNTS)[-4:])]

################################################################################
#
class MOD2_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD2_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD2_CLKCNTV):

        FIELD_MOD2_CLKCNTV = (MOD2_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD2_CLKCNTV)[-4:])]

################################################################################
#
class MOD2_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M2I2CRDAT', 'M2I2CSCLK', 'M2I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD2_EEPROM):

        FIELD_M2I2CRDAT = (MOD2_EEPROM & 0x80) >> 7
        FIELD_M2I2CSCLK = (MOD2_EEPROM & 0x2) >> 1
        FIELD_M2I2CWDAT = (MOD2_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M2I2CRDAT)[-1:],ltoa(FIELD_M2I2CSCLK)[-1:],ltoa(FIELD_M2I2CWDAT)[-1:])]

################################################################################
#
class MOD3_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD3_BASE_ADDR):

        FIELD_UNUSED = (MOD3_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD3_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD3_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD3_CLKCNTS):

        FIELD_MOD3_CLKCNTS = (MOD3_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD3_CLKCNTS)[-4:])]

################################################################################
#
class MOD3_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD3_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD3_CLKCNTV):

        FIELD_MOD3_CLKCNTV = (MOD3_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD3_CLKCNTV)[-4:])]

################################################################################
#
class MOD3_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M3I2CRDAT', 'M3I2CSCLK', 'M3I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD3_EEPROM):

        FIELD_M3I2CRDAT = (MOD3_EEPROM & 0x80) >> 7
        FIELD_M3I2CSCLK = (MOD3_EEPROM & 0x2) >> 1
        FIELD_M3I2CWDAT = (MOD3_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M3I2CRDAT)[-1:],ltoa(FIELD_M3I2CSCLK)[-1:],ltoa(FIELD_M3I2CWDAT)[-1:])]

################################################################################
#
class MOD4_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD4_BASE_ADDR):

        FIELD_UNUSED = (MOD4_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD4_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD4_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD4_CLKCNTS):

        FIELD_MOD4_CLKCNTS = (MOD4_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD4_CLKCNTS)[-4:])]

################################################################################
#
class MOD4_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD4_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD4_CLKCNTV):

        FIELD_MOD4_CLKCNTV = (MOD4_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD4_CLKCNTV)[-4:])]

################################################################################
#
class MOD4_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M4I2CRDAT', 'M4I2CSCLK', 'M4I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD4_EEPROM):

        FIELD_M4I2CRDAT = (MOD4_EEPROM & 0x80) >> 7
        FIELD_M4I2CSCLK = (MOD4_EEPROM & 0x2) >> 1
        FIELD_M4I2CWDAT = (MOD4_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M4I2CRDAT)[-1:],ltoa(FIELD_M4I2CSCLK)[-1:],ltoa(FIELD_M4I2CWDAT)[-1:])]

################################################################################
#
class MOD5_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD5_BASE_ADDR):

        FIELD_UNUSED = (MOD5_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD5_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD5_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD5_CLKCNTS):

        FIELD_MOD5_CLKCNTS = (MOD5_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD5_CLKCNTS)[-4:])]

################################################################################
#
class MOD5_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD5_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD5_CLKCNTV):

        FIELD_MOD5_CLKCNTV = (MOD5_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD5_CLKCNTV)[-4:])]

################################################################################
#
class MOD5_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M5I2CRDAT', 'M5I2CSCLK', 'M5I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD5_EEPROM):

        FIELD_M5I2CRDAT = (MOD5_EEPROM & 0x80) >> 7
        FIELD_M5I2CSCLK = (MOD5_EEPROM & 0x2) >> 1
        FIELD_M5I2CWDAT = (MOD5_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M5I2CRDAT)[-1:],ltoa(FIELD_M5I2CSCLK)[-1:],ltoa(FIELD_M5I2CWDAT)[-1:])]

################################################################################
#
class MOD6_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD6_BASE_ADDR):

        FIELD_UNUSED = (MOD6_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD6_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD6_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD6_CLKCNTS):

        FIELD_MOD6_CLKCNTS = (MOD6_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD6_CLKCNTS)[-4:])]

################################################################################
#
class MOD6_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD6_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD6_CLKCNTV):

        FIELD_MOD6_CLKCNTV = (MOD6_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD6_CLKCNTV)[-4:])]

################################################################################
#
class MOD6_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M6I2CRDAT', 'M6I2CSCLK', 'M6I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD6_EEPROM):

        FIELD_M6I2CRDAT = (MOD6_EEPROM & 0x80) >> 7
        FIELD_M6I2CSCLK = (MOD6_EEPROM & 0x2) >> 1
        FIELD_M6I2CWDAT = (MOD6_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M6I2CRDAT)[-1:],ltoa(FIELD_M6I2CSCLK)[-1:],ltoa(FIELD_M6I2CWDAT)[-1:])]

################################################################################
#
class MOD7_BASE_ADDR:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD7_BASE_ADDR):

        FIELD_UNUSED = (MOD7_BASE_ADDR & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD7_CLKCNTS:

    @staticmethod
    def description():
        return ['%13s' % ('MOD7_CLKCNTS',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD7_CLKCNTS):

        FIELD_MOD7_CLKCNTS = (MOD7_CLKCNTS & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD7_CLKCNTS)[-4:])]

################################################################################
#
class MOD7_CLKCNTV:

    @staticmethod
    def description():
        return ['%13s' % ('MOD7_CLKCNTV',),'%13s' % ('------------',)]

    @staticmethod
    def decode(MOD7_CLKCNTV):

        FIELD_MOD7_CLKCNTV = (MOD7_CLKCNTV & 0xffff) >> 0

        return ['%13s' % (ltoa(FIELD_MOD7_CLKCNTV)[-4:])]

################################################################################
#
class MOD7_EEPROM:

    @staticmethod
    def description():
        return ['%10s%10s%10s' % ('M7I2CRDAT', 'M7I2CSCLK', 'M7I2CWDAT'),'%10s%10s%10s' % ('---------', '---------', '---------')]

    @staticmethod
    def decode(MOD7_EEPROM):

        FIELD_M7I2CRDAT = (MOD7_EEPROM & 0x80) >> 7
        FIELD_M7I2CSCLK = (MOD7_EEPROM & 0x2) >> 1
        FIELD_M7I2CWDAT = (MOD7_EEPROM & 0x1) >> 0

        return ['%10s%10s%10s' % (ltoa(FIELD_M7I2CRDAT)[-1:],ltoa(FIELD_M7I2CSCLK)[-1:],ltoa(FIELD_M7I2CWDAT)[-1:])]

################################################################################
#
class MOD_ALL_STAT:

    @staticmethod
    def description():
        return ['%16s%16s%16s%16s%16s%16s%16s%16s' % ('MOD7_CLK_ACTIVE', 'MOD6_CLK_ACTIVE', 'MOD5_CLK_ACTIVE', 'MOD4_CLK_ACTIVE', 'MOD3_CLK_ACTIVE', 'MOD2_CLK_ACTIVE', 'MOD1_CLK_ACTIVE', 'MOD0_CLK_ACTIVE'),'%16s%16s%16s%16s%16s%16s%16s%16s' % ('---------------', '---------------', '---------------', '---------------', '---------------', '---------------', '---------------', '---------------')]

    @staticmethod
    def decode(MOD_ALL_STAT):

        FIELD_MOD7_CLK_ACTIVE = (MOD_ALL_STAT & 0x80) >> 7
        FIELD_MOD6_CLK_ACTIVE = (MOD_ALL_STAT & 0x40) >> 6
        FIELD_MOD5_CLK_ACTIVE = (MOD_ALL_STAT & 0x20) >> 5
        FIELD_MOD4_CLK_ACTIVE = (MOD_ALL_STAT & 0x10) >> 4
        FIELD_MOD3_CLK_ACTIVE = (MOD_ALL_STAT & 0x8) >> 3
        FIELD_MOD2_CLK_ACTIVE = (MOD_ALL_STAT & 0x4) >> 2
        FIELD_MOD1_CLK_ACTIVE = (MOD_ALL_STAT & 0x2) >> 1
        FIELD_MOD0_CLK_ACTIVE = (MOD_ALL_STAT & 0x1) >> 0

        return ['%16s%16s%16s%16s%16s%16s%16s%16s' % (ltoa(FIELD_MOD7_CLK_ACTIVE)[-1:],ltoa(FIELD_MOD6_CLK_ACTIVE)[-1:],ltoa(FIELD_MOD5_CLK_ACTIVE)[-1:],ltoa(FIELD_MOD4_CLK_ACTIVE)[-1:],ltoa(FIELD_MOD3_CLK_ACTIVE)[-1:],ltoa(FIELD_MOD2_CLK_ACTIVE)[-1:],ltoa(FIELD_MOD1_CLK_ACTIVE)[-1:],ltoa(FIELD_MOD0_CLK_ACTIVE)[-1:])]

################################################################################
#
class MOD_BWR_BASE:

    @staticmethod
    def description():
        return ['%7s' % ('UNUSED',),'%7s' % ('------',)]

    @staticmethod
    def decode(MOD_BWR_BASE):

        FIELD_UNUSED = (MOD_BWR_BASE & 0xffff) >> 0

        return ['%7s' % (ltoa(FIELD_UNUSED)[-4:])]

################################################################################
#
class MOD_BWR_CFG:

    @staticmethod
    def description():
        return ['%13s%13s%13s%13s%13s%13s%13s%13s' % ('MOD7_BWR_SEL', 'MOD6_BWR_SEL', 'MOD5_BWR_SEL', 'MOD4_BWR_SEL', 'MOD3_BWR_SEL', 'MOD2_BWR_SEL', 'MOD1_BWR_SEL', 'MOD0_BWR_SEL'),'%13s%13s%13s%13s%13s%13s%13s%13s' % ('------------', '------------', '------------', '------------', '------------', '------------', '------------', '------------')]

    @staticmethod
    def decode(MOD_BWR_CFG):

        FIELD_MOD7_BWR_SEL = (MOD_BWR_CFG & 0x80) >> 7
        FIELD_MOD6_BWR_SEL = (MOD_BWR_CFG & 0x40) >> 6
        FIELD_MOD5_BWR_SEL = (MOD_BWR_CFG & 0x20) >> 5
        FIELD_MOD4_BWR_SEL = (MOD_BWR_CFG & 0x10) >> 4
        FIELD_MOD3_BWR_SEL = (MOD_BWR_CFG & 0x8) >> 3
        FIELD_MOD2_BWR_SEL = (MOD_BWR_CFG & 0x4) >> 2
        FIELD_MOD1_BWR_SEL = (MOD_BWR_CFG & 0x2) >> 1
        FIELD_MOD0_BWR_SEL = (MOD_BWR_CFG & 0x1) >> 0

        return ['%13s%13s%13s%13s%13s%13s%13s%13s' % (ltoa(FIELD_MOD7_BWR_SEL)[-1:],ltoa(FIELD_MOD6_BWR_SEL)[-1:],ltoa(FIELD_MOD5_BWR_SEL)[-1:],ltoa(FIELD_MOD4_BWR_SEL)[-1:],ltoa(FIELD_MOD3_BWR_SEL)[-1:],ltoa(FIELD_MOD2_BWR_SEL)[-1:],ltoa(FIELD_MOD1_BWR_SEL)[-1:],ltoa(FIELD_MOD0_BWR_SEL)[-1:])]

################################################################################
#
class PWR_ENA:

    @staticmethod
    def description():
        return ['%13s%13s%11s%9s%10s' % ('POWER_10V_LO', 'POWER_10V_IF', 'POWER_4P5V', 'POWER_8V', 'POWER_10V'),'%13s%13s%11s%9s%10s' % ('------------', '------------', '----------', '--------', '---------')]

    @staticmethod
    def decode(PWR_ENA):

        FIELD_POWER_10V_LO = (PWR_ENA & 0x100) >> 8
        FIELD_POWER_10V_IF = (PWR_ENA & 0x40) >> 6
        FIELD_POWER_4P5V = (PWR_ENA & 0x10) >> 4
        FIELD_POWER_8V = (PWR_ENA & 0x4) >> 2
        FIELD_POWER_10V = (PWR_ENA & 0x1) >> 0

        return ['%13s%13s%11s%9s%10s' % (ltoa(FIELD_POWER_10V_LO)[-1:],ltoa(FIELD_POWER_10V_IF)[-1:],ltoa(FIELD_POWER_4P5V)[-1:],ltoa(FIELD_POWER_8V)[-1:],ltoa(FIELD_POWER_10V)[-1:])]

################################################################################
#
class P_P11P5_SW_CTRL:

    @staticmethod
    def description():
        return ['%6s' % ('P11P5',),'%6s' % ('-----',)]

    @staticmethod
    def decode(P_P11P5_SW_CTRL):

        FIELD_P11P5 = (P_P11P5_SW_CTRL & 0x1) >> 0

        return ['%6s' % (ltoa(FIELD_P11P5)[-1:])]

################################################################################
#
class REV_RESET:

    @staticmethod
    def description():
        return ['%6s%7s%7s%4s' % ('RESET', 'UFMCLK', 'MODREV', 'REV'),'%6s%7s%7s%4s' % ('-----', '------', '------', '---')]

    @staticmethod
    def decode(REV_RESET):

        FIELD_RESET = (REV_RESET & 0x8000) >> 15
        FIELD_UFMCLK = (REV_RESET & 0x2000) >> 13
        FIELD_MODREV = (REV_RESET & 0x700) >> 8
        FIELD_REV = (REV_RESET & 0xff) >> 0

        return ['%6s%7s%7s%4s' % (ltoa(FIELD_RESET)[-1:],ltoa(FIELD_UFMCLK)[-1:],ltoa(FIELD_MODREV)[-1:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class SWITCH0:

    @staticmethod
    def description():
        return ['%29s%29s%29s%29s%29s%29s%29s%29s' % ('CTRL_PMD_U23_SW223_V2_FLT_IN', 'CTRL_PMD_U23_SW223_V1_FLT_IN', 'CTRL_PMC_U20_SW220_V2_FLT_IN', 'CTRL_PMC_U20_SW220_V1_FLT_IN', 'CTRL_PMB_U18_SW218_V2_FLT_IN', 'CTRL_PMB_U18_SW218_V1_FLT_IN', 'CTRL_PMA_U16_SW216_V2_FLT_IN', 'CTRL_PMA_U16_SW216_V1_FLT_IN'),'%29s%29s%29s%29s%29s%29s%29s%29s' % ('----------------------------', '----------------------------', '----------------------------', '----------------------------', '----------------------------', '----------------------------', '----------------------------', '----------------------------')]

    @staticmethod
    def decode(SWITCH0):

        FIELD_CTRL_PMD_U23_SW223_V2_FLT_IN = (SWITCH0 & 0x2000) >> 13
        FIELD_CTRL_PMD_U23_SW223_V1_FLT_IN = (SWITCH0 & 0x1000) >> 12
        FIELD_CTRL_PMC_U20_SW220_V2_FLT_IN = (SWITCH0 & 0x200) >> 9
        FIELD_CTRL_PMC_U20_SW220_V1_FLT_IN = (SWITCH0 & 0x100) >> 8
        FIELD_CTRL_PMB_U18_SW218_V2_FLT_IN = (SWITCH0 & 0x20) >> 5
        FIELD_CTRL_PMB_U18_SW218_V1_FLT_IN = (SWITCH0 & 0x10) >> 4
        FIELD_CTRL_PMA_U16_SW216_V2_FLT_IN = (SWITCH0 & 0x2) >> 1
        FIELD_CTRL_PMA_U16_SW216_V1_FLT_IN = (SWITCH0 & 0x1) >> 0

        return ['%29s%29s%29s%29s%29s%29s%29s%29s' % (ltoa(FIELD_CTRL_PMD_U23_SW223_V2_FLT_IN)[-1:],ltoa(FIELD_CTRL_PMD_U23_SW223_V1_FLT_IN)[-1:],ltoa(FIELD_CTRL_PMC_U20_SW220_V2_FLT_IN)[-1:],ltoa(FIELD_CTRL_PMC_U20_SW220_V1_FLT_IN)[-1:],ltoa(FIELD_CTRL_PMB_U18_SW218_V2_FLT_IN)[-1:],ltoa(FIELD_CTRL_PMB_U18_SW218_V1_FLT_IN)[-1:],ltoa(FIELD_CTRL_PMA_U16_SW216_V2_FLT_IN)[-1:],ltoa(FIELD_CTRL_PMA_U16_SW216_V1_FLT_IN)[-1:])]

################################################################################
#
class SWITCH1:

    @staticmethod
    def description():
        return ['%19s%19s%19s%19s%22s%22s%19s' % ('CTRL_SPDT_U8_SW208', 'CTRL_SPDT_U6_SW206', 'CTRL_SPDT_U4_SW204', 'CTRL_SPDT_U3_SW203', 'CTRL_SP4T_U1_SW201_V2', 'CTRL_SP4T_U1_SW201_V1', 'CTRL_SPDT_U2_SW202'),'%19s%19s%19s%19s%22s%22s%19s' % ('------------------', '------------------', '------------------', '------------------', '---------------------', '---------------------', '------------------')]

    @staticmethod
    def decode(SWITCH1):

        FIELD_CTRL_SPDT_U8_SW208 = (SWITCH1 & 0x4000) >> 14
        FIELD_CTRL_SPDT_U6_SW206 = (SWITCH1 & 0x1000) >> 12
        FIELD_CTRL_SPDT_U4_SW204 = (SWITCH1 & 0x400) >> 10
        FIELD_CTRL_SPDT_U3_SW203 = (SWITCH1 & 0x100) >> 8
        FIELD_CTRL_SP4T_U1_SW201_V2 = (SWITCH1 & 0x8) >> 3
        FIELD_CTRL_SP4T_U1_SW201_V1 = (SWITCH1 & 0x4) >> 2
        FIELD_CTRL_SPDT_U2_SW202 = (SWITCH1 & 0x1) >> 0

        return ['%19s%19s%19s%19s%22s%22s%19s' % (ltoa(FIELD_CTRL_SPDT_U8_SW208)[-1:],ltoa(FIELD_CTRL_SPDT_U6_SW206)[-1:],ltoa(FIELD_CTRL_SPDT_U4_SW204)[-1:],ltoa(FIELD_CTRL_SPDT_U3_SW203)[-1:],ltoa(FIELD_CTRL_SP4T_U1_SW201_V2)[-1:],ltoa(FIELD_CTRL_SP4T_U1_SW201_V1)[-1:],ltoa(FIELD_CTRL_SPDT_U2_SW202)[-1:])]

################################################################################
#
class SWITCH2:

    @staticmethod
    def description():
        return ['' % (),'' % ()]

    @staticmethod
    def decode(SWITCH2):


        return ['' % ()]

################################################################################
#
class SWITCH3:

    @staticmethod
    def description():
        return ['' % (),'' % ()]

    @staticmethod
    def decode(SWITCH3):


        return ['' % ()]

################################################################################
#
class SWITCH4:

    @staticmethod
    def description():
        return ['%30s%30s%30s%30s%30s%30s%30s%30s' % ('CTRL_PMD_U24_SW224_V2_FLT_OUT', 'CTRL_PMD_U24_SW224_V1_FLT_OUT', 'CTRL_PMC_U22_SW222_V2_FLT_OUT', 'CTRL_PMC_U22_SW222_V1_FLT_OUT', 'CTRL_PMB_U19_SW219_V2_FLT_OUT', 'CTRL_PMB_U19_SW219_V1_FLT_OUT', 'CTRL_PMA_U17_SW217_V2_FLT_OUT', 'CTRL_PMA_U17_SW217_V1_FLT_OUT'),'%30s%30s%30s%30s%30s%30s%30s%30s' % ('-----------------------------', '-----------------------------', '-----------------------------', '-----------------------------', '-----------------------------', '-----------------------------', '-----------------------------', '-----------------------------')]

    @staticmethod
    def decode(SWITCH4):

        FIELD_CTRL_PMD_U24_SW224_V2_FLT_OUT = (SWITCH4 & 0x2000) >> 13
        FIELD_CTRL_PMD_U24_SW224_V1_FLT_OUT = (SWITCH4 & 0x1000) >> 12
        FIELD_CTRL_PMC_U22_SW222_V2_FLT_OUT = (SWITCH4 & 0x200) >> 9
        FIELD_CTRL_PMC_U22_SW222_V1_FLT_OUT = (SWITCH4 & 0x100) >> 8
        FIELD_CTRL_PMB_U19_SW219_V2_FLT_OUT = (SWITCH4 & 0x20) >> 5
        FIELD_CTRL_PMB_U19_SW219_V1_FLT_OUT = (SWITCH4 & 0x10) >> 4
        FIELD_CTRL_PMA_U17_SW217_V2_FLT_OUT = (SWITCH4 & 0x2) >> 1
        FIELD_CTRL_PMA_U17_SW217_V1_FLT_OUT = (SWITCH4 & 0x1) >> 0

        return ['%30s%30s%30s%30s%30s%30s%30s%30s' % (ltoa(FIELD_CTRL_PMD_U24_SW224_V2_FLT_OUT)[-1:],ltoa(FIELD_CTRL_PMD_U24_SW224_V1_FLT_OUT)[-1:],ltoa(FIELD_CTRL_PMC_U22_SW222_V2_FLT_OUT)[-1:],ltoa(FIELD_CTRL_PMC_U22_SW222_V1_FLT_OUT)[-1:],ltoa(FIELD_CTRL_PMB_U19_SW219_V2_FLT_OUT)[-1:],ltoa(FIELD_CTRL_PMB_U19_SW219_V1_FLT_OUT)[-1:],ltoa(FIELD_CTRL_PMA_U17_SW217_V2_FLT_OUT)[-1:],ltoa(FIELD_CTRL_PMA_U17_SW217_V1_FLT_OUT)[-1:])]

################################################################################
#
class SWITCH_A:

    @staticmethod
    def description():
        return ['%9s%5s%5s%5s%5s%5s%5s' % ('NOISE_ON', 'SW01', 'SW15', 'SW16', 'SW10', 'SW17', 'SW18'),'%9s%5s%5s%5s%5s%5s%5s' % ('--------', '----', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(SWITCH_A):

        FIELD_NOISE_ON = (SWITCH_A & 0x100) >> 8
        FIELD_SW01 = (SWITCH_A & 0x40) >> 6
        FIELD_SW15 = (SWITCH_A & 0x20) >> 5
        FIELD_SW16 = (SWITCH_A & 0x10) >> 4
        FIELD_SW10 = (SWITCH_A & 0x4) >> 2
        FIELD_SW17 = (SWITCH_A & 0x2) >> 1
        FIELD_SW18 = (SWITCH_A & 0x1) >> 0

        return ['%9s%5s%5s%5s%5s%5s%5s' % (ltoa(FIELD_NOISE_ON)[-1:],ltoa(FIELD_SW01)[-1:],ltoa(FIELD_SW15)[-1:],ltoa(FIELD_SW16)[-1:],ltoa(FIELD_SW10)[-1:],ltoa(FIELD_SW17)[-1:],ltoa(FIELD_SW18)[-1:])]

################################################################################
#
class SWITCH_B:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s%5s%5s' % ('SW11', 'SW12', 'SW19', 'SW09', 'SW02', 'SW08', 'SW04'),'%5s%5s%5s%5s%5s%5s%5s' % ('----', '----', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(SWITCH_B):

        FIELD_SW11 = (SWITCH_B & 0x400) >> 10
        FIELD_SW12 = (SWITCH_B & 0x200) >> 9
        FIELD_SW19 = (SWITCH_B & 0x100) >> 8
        FIELD_SW09 = (SWITCH_B & 0x40) >> 6
        FIELD_SW02 = (SWITCH_B & 0x10) >> 4
        FIELD_SW08 = (SWITCH_B & 0x4) >> 2
        FIELD_SW04 = (SWITCH_B & 0x1) >> 0

        return ['%5s%5s%5s%5s%5s%5s%5s' % (ltoa(FIELD_SW11)[-1:],ltoa(FIELD_SW12)[-1:],ltoa(FIELD_SW19)[-1:],ltoa(FIELD_SW09)[-1:],ltoa(FIELD_SW02)[-1:],ltoa(FIELD_SW08)[-1:],ltoa(FIELD_SW04)[-1:])]

################################################################################
#
class SWITCH_C:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % ('SW20', 'SW21', 'SW22', 'SW23', 'SW24', 'SW25', 'SW26', 'SW27', 'SW28', 'SW29', 'SW30', 'SW31'),'%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % ('----', '----', '----', '----', '----', '----', '----', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(SWITCH_C):

        FIELD_SW20 = (SWITCH_C & 0x4000) >> 14
        FIELD_SW21 = (SWITCH_C & 0x2000) >> 13
        FIELD_SW22 = (SWITCH_C & 0x1000) >> 12
        FIELD_SW23 = (SWITCH_C & 0x400) >> 10
        FIELD_SW24 = (SWITCH_C & 0x200) >> 9
        FIELD_SW25 = (SWITCH_C & 0x100) >> 8
        FIELD_SW26 = (SWITCH_C & 0x40) >> 6
        FIELD_SW27 = (SWITCH_C & 0x20) >> 5
        FIELD_SW28 = (SWITCH_C & 0x10) >> 4
        FIELD_SW29 = (SWITCH_C & 0x4) >> 2
        FIELD_SW30 = (SWITCH_C & 0x2) >> 1
        FIELD_SW31 = (SWITCH_C & 0x1) >> 0

        return ['%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s%5s' % (ltoa(FIELD_SW20)[-1:],ltoa(FIELD_SW21)[-1:],ltoa(FIELD_SW22)[-1:],ltoa(FIELD_SW23)[-1:],ltoa(FIELD_SW24)[-1:],ltoa(FIELD_SW25)[-1:],ltoa(FIELD_SW26)[-1:],ltoa(FIELD_SW27)[-1:],ltoa(FIELD_SW28)[-1:],ltoa(FIELD_SW29)[-1:],ltoa(FIELD_SW30)[-1:],ltoa(FIELD_SW31)[-1:])]

################################################################################
#
class SWITCH_D:

    @staticmethod
    def description():
        return ['%5s%5s%5s' % ('SW32', 'SW33', 'SW34'),'%5s%5s%5s' % ('----', '----', '----')]

    @staticmethod
    def decode(SWITCH_D):

        FIELD_SW32 = (SWITCH_D & 0x10) >> 4
        FIELD_SW33 = (SWITCH_D & 0x4) >> 2
        FIELD_SW34 = (SWITCH_D & 0x1) >> 0

        return ['%5s%5s%5s' % (ltoa(FIELD_SW32)[-1:],ltoa(FIELD_SW33)[-1:],ltoa(FIELD_SW34)[-1:])]

################################################################################
#
class SWITCH_E:

    @staticmethod
    def description():
        return ['%5s%5s%5s%5s%5s%5s%5s%5s' % ('SW35', 'SW36', 'SW37', 'SW38', 'SW07', 'SW06', 'SW05', 'SW03'),'%5s%5s%5s%5s%5s%5s%5s%5s' % ('----', '----', '----', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(SWITCH_E):

        FIELD_SW35 = (SWITCH_E & 0x4000) >> 14
        FIELD_SW36 = (SWITCH_E & 0x1000) >> 12
        FIELD_SW37 = (SWITCH_E & 0x400) >> 10
        FIELD_SW38 = (SWITCH_E & 0x100) >> 8
        FIELD_SW07 = (SWITCH_E & 0x40) >> 6
        FIELD_SW06 = (SWITCH_E & 0x10) >> 4
        FIELD_SW05 = (SWITCH_E & 0x4) >> 2
        FIELD_SW03 = (SWITCH_E & 0x1) >> 0

        return ['%5s%5s%5s%5s%5s%5s%5s%5s' % (ltoa(FIELD_SW35)[-1:],ltoa(FIELD_SW36)[-1:],ltoa(FIELD_SW37)[-1:],ltoa(FIELD_SW38)[-1:],ltoa(FIELD_SW07)[-1:],ltoa(FIELD_SW06)[-1:],ltoa(FIELD_SW05)[-1:],ltoa(FIELD_SW03)[-1:])]

################################################################################
#
class SWITCH_F:

    @staticmethod
    def description():
        return ['%8s%8s%8s%8s%5s%5s%5s%5s%5s%5s' % ('SW39_V1', 'SW40_V1', 'SW39_V2', 'SW40_V2', 'SW43', 'SW44', 'SW45', 'SW46', 'SW47', 'SW48'),'%8s%8s%8s%8s%5s%5s%5s%5s%5s%5s' % ('-------', '-------', '-------', '-------', '----', '----', '----', '----', '----', '----')]

    @staticmethod
    def decode(SWITCH_F):

        FIELD_SW39_V1 = (SWITCH_F & 0x1000) >> 12
        FIELD_SW40_V1 = (SWITCH_F & 0x800) >> 11
        FIELD_SW39_V2 = (SWITCH_F & 0x200) >> 9
        FIELD_SW40_V2 = (SWITCH_F & 0x100) >> 8
        FIELD_SW43 = (SWITCH_F & 0x40) >> 6
        FIELD_SW44 = (SWITCH_F & 0x20) >> 5
        FIELD_SW45 = (SWITCH_F & 0x10) >> 4
        FIELD_SW46 = (SWITCH_F & 0x4) >> 2
        FIELD_SW47 = (SWITCH_F & 0x2) >> 1
        FIELD_SW48 = (SWITCH_F & 0x1) >> 0

        return ['%8s%8s%8s%8s%5s%5s%5s%5s%5s%5s' % (ltoa(FIELD_SW39_V1)[-1:],ltoa(FIELD_SW40_V1)[-1:],ltoa(FIELD_SW39_V2)[-1:],ltoa(FIELD_SW40_V2)[-1:],ltoa(FIELD_SW43)[-1:],ltoa(FIELD_SW44)[-1:],ltoa(FIELD_SW45)[-1:],ltoa(FIELD_SW46)[-1:],ltoa(FIELD_SW47)[-1:],ltoa(FIELD_SW48)[-1:])]

################################################################################
#
class SWITCH_G:

    @staticmethod
    def description():
        return ['%5s%5s%5s' % ('SW49', 'SW50', 'SW51'),'%5s%5s%5s' % ('----', '----', '----')]

    @staticmethod
    def decode(SWITCH_G):

        FIELD_SW49 = (SWITCH_G & 0x8) >> 3
        FIELD_SW50 = (SWITCH_G & 0x2) >> 1
        FIELD_SW51 = (SWITCH_G & 0x1) >> 0

        return ['%5s%5s%5s' % (ltoa(FIELD_SW49)[-1:],ltoa(FIELD_SW50)[-1:],ltoa(FIELD_SW51)[-1:])]

################################################################################
#
class SWITCH_H:

    @staticmethod
    def description():
        return ['%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('SW56_V3', 'SW58_V3', 'SW13_V3', 'SW14_V3', 'SW58_V1', 'SW56_V1', 'SW56_V2', 'SW58_V2', 'SW13_V2', 'SW13_V1', 'SW14_V2', 'SW14_V1'),'%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % ('-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------', '-------')]

    @staticmethod
    def decode(SWITCH_H):

        FIELD_SW56_V3 = (SWITCH_H & 0x4000) >> 14
        FIELD_SW58_V3 = (SWITCH_H & 0x2000) >> 13
        FIELD_SW13_V3 = (SWITCH_H & 0x800) >> 11
        FIELD_SW14_V3 = (SWITCH_H & 0x400) >> 10
        FIELD_SW58_V1 = (SWITCH_H & 0x100) >> 8
        FIELD_SW56_V1 = (SWITCH_H & 0x80) >> 7
        FIELD_SW56_V2 = (SWITCH_H & 0x40) >> 6
        FIELD_SW58_V2 = (SWITCH_H & 0x20) >> 5
        FIELD_SW13_V2 = (SWITCH_H & 0x8) >> 3
        FIELD_SW13_V1 = (SWITCH_H & 0x4) >> 2
        FIELD_SW14_V2 = (SWITCH_H & 0x2) >> 1
        FIELD_SW14_V1 = (SWITCH_H & 0x1) >> 0

        return ['%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s%8s' % (ltoa(FIELD_SW56_V3)[-1:],ltoa(FIELD_SW58_V3)[-1:],ltoa(FIELD_SW13_V3)[-1:],ltoa(FIELD_SW14_V3)[-1:],ltoa(FIELD_SW58_V1)[-1:],ltoa(FIELD_SW56_V1)[-1:],ltoa(FIELD_SW56_V2)[-1:],ltoa(FIELD_SW58_V2)[-1:],ltoa(FIELD_SW13_V2)[-1:],ltoa(FIELD_SW13_V1)[-1:],ltoa(FIELD_SW14_V2)[-1:],ltoa(FIELD_SW14_V1)[-1:])]

################################################################################
#
class TEST:

    @staticmethod
    def description():
        return ['%5s' % ('TEST',),'%5s' % ('----',)]

    @staticmethod
    def decode(TEST):

        FIELD_TEST = (TEST & 0xffff) >> 0

        return ['%5s' % (ltoa(FIELD_TEST)[-4:])]

################################################################################
#
class TEST_REG2:

    @staticmethod
    def description():
        return ['%5s' % ('TR2',),'%5s' % ('----',)]

    @staticmethod
    def decode(TEST_REG2):

        FIELD_TR2 = (TEST_REG2 & 0xffff) >> 0

        return ['%5s' % (ltoa(FIELD_TR2)[-4:])]

################################################################################
#
class UFM_RDAT:

    @staticmethod
    def description():
        return ['%16s' % ('RF32PD_UFM_RDAT',),'%16s' % ('---------------',)]

    @staticmethod
    def decode(UFM_RDAT):

        FIELD_RF32PD_UFM_RDAT = (UFM_RDAT & 0xffff) >> 0

        return ['%16s' % (ltoa(FIELD_RF32PD_UFM_RDAT)[-4:])]

################################################################################
#
class UFM_SETUP:

    @staticmethod
    def description():
        return ['%9s%7s%11s%11s%11s%9s' % ('UFM_BUSY', 'UFM_DV', 'UFM_RD_REQ', 'UFM_WR_REQ', 'UFM_ER_REQ', 'UFM_ADDR'),'%9s%7s%11s%11s%11s%9s' % ('--------', '------', '----------', '----------', '----------', '--------')]

    @staticmethod
    def decode(UFM_SETUP):

        FIELD_UFM_BUSY = (UFM_SETUP & 0x8000) >> 15
        FIELD_UFM_DV = (UFM_SETUP & 0x4000) >> 14
        FIELD_UFM_RD_REQ = (UFM_SETUP & 0x2000) >> 13
        FIELD_UFM_WR_REQ = (UFM_SETUP & 0x1000) >> 12
        FIELD_UFM_ER_REQ = (UFM_SETUP & 0x800) >> 11
        FIELD_UFM_ADDR = (UFM_SETUP & 0x1ff) >> 0

        return ['%9s%7s%11s%11s%11s%9s' % (ltoa(FIELD_UFM_BUSY)[-1:],ltoa(FIELD_UFM_DV)[-1:],ltoa(FIELD_UFM_RD_REQ)[-1:],ltoa(FIELD_UFM_WR_REQ)[-1:],ltoa(FIELD_UFM_ER_REQ)[-1:],ltoa(FIELD_UFM_ADDR)[-3:])]

################################################################################
#
class UFM_WDAT:

    @staticmethod
    def description():
        return ['%9s' % ('UFM_WDAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(UFM_WDAT):

        FIELD_UFM_WDAT = (UFM_WDAT & 0xffff) >> 0

        return ['%9s' % (ltoa(FIELD_UFM_WDAT)[-4:])]

#################################################################################
registry['decoders']['generic']['ADC_CONF']        = ADC_CONF.description, ADC_CONF.decode
registry['decoders']['generic']['ADC_CONFIG']      = ADC_CONFIG.description, ADC_CONFIG.decode
registry['decoders']['generic']['ADC_DAT']         = ADC_DAT.description, ADC_DAT.decode
registry['decoders']['generic']['ADC_DATA']        = ADC_DATA.description, ADC_DATA.decode
registry['decoders']['generic']['ANA_MUX']         = ANA_MUX.description, ANA_MUX.decode
registry['decoders']['generic']['ATTEN']           = ATTEN.description, ATTEN.decode
registry['decoders']['generic']['BDID']            = BDID.description, BDID.decode
registry['decoders']['generic']['BRD_CSR']         = BRD_CSR.description, BRD_CSR.decode
registry['decoders']['generic']['DET_ENA']         = DET_ENA.description, DET_ENA.decode
registry['decoders']['generic']['DIGIPOT0']        = DIGIPOT0.description, DIGIPOT0.decode
registry['decoders']['generic']['DIGIPOT1']        = DIGIPOT1.description, DIGIPOT1.decode
registry['decoders']['generic']['DSA_CH']          = DSA_CH.description, DSA_CH.decode
registry['decoders']['generic']['DSA_CH_P']        = DSA_CH_P.description, DSA_CH_P.decode
registry['decoders']['generic']['D_IN_MODE']       = D_IN_MODE.description, D_IN_MODE.decode
registry['decoders']['generic']['D_OUT_MODE1']     = D_OUT_MODE1.description, D_OUT_MODE1.decode
registry['decoders']['generic']['D_OUT_MODE2']     = D_OUT_MODE2.description, D_OUT_MODE2.decode
registry['decoders']['generic']['EEPROM_REV']      = EEPROM_REV.description, EEPROM_REV.decode
registry['decoders']['generic']['INVENTORY']       = INVENTORY.description, INVENTORY.decode
registry['decoders']['generic']['JTAG_OVER']       = JTAG_OVER.description, JTAG_OVER.decode
registry['decoders']['generic']['MOD0_BASE_ADDR']  = MOD0_BASE_ADDR.description, MOD0_BASE_ADDR.decode
registry['decoders']['generic']['MOD0_CLKCNTS']    = MOD0_CLKCNTS.description, MOD0_CLKCNTS.decode
registry['decoders']['generic']['MOD0_CLKCNTV']    = MOD0_CLKCNTV.description, MOD0_CLKCNTV.decode
registry['decoders']['generic']['MOD0_EEPROM']     = MOD0_EEPROM.description, MOD0_EEPROM.decode
registry['decoders']['generic']['MOD1_BASE_ADDR']  = MOD1_BASE_ADDR.description, MOD1_BASE_ADDR.decode
registry['decoders']['generic']['MOD1_CLKCNTS']    = MOD1_CLKCNTS.description, MOD1_CLKCNTS.decode
registry['decoders']['generic']['MOD1_CLKCNTV']    = MOD1_CLKCNTV.description, MOD1_CLKCNTV.decode
registry['decoders']['generic']['MOD1_EEPROM']     = MOD1_EEPROM.description, MOD1_EEPROM.decode
registry['decoders']['generic']['MOD2_BASE_ADDR']  = MOD2_BASE_ADDR.description, MOD2_BASE_ADDR.decode
registry['decoders']['generic']['MOD2_CLKCNTS']    = MOD2_CLKCNTS.description, MOD2_CLKCNTS.decode
registry['decoders']['generic']['MOD2_CLKCNTV']    = MOD2_CLKCNTV.description, MOD2_CLKCNTV.decode
registry['decoders']['generic']['MOD2_EEPROM']     = MOD2_EEPROM.description, MOD2_EEPROM.decode
registry['decoders']['generic']['MOD3_BASE_ADDR']  = MOD3_BASE_ADDR.description, MOD3_BASE_ADDR.decode
registry['decoders']['generic']['MOD3_CLKCNTS']    = MOD3_CLKCNTS.description, MOD3_CLKCNTS.decode
registry['decoders']['generic']['MOD3_CLKCNTV']    = MOD3_CLKCNTV.description, MOD3_CLKCNTV.decode
registry['decoders']['generic']['MOD3_EEPROM']     = MOD3_EEPROM.description, MOD3_EEPROM.decode
registry['decoders']['generic']['MOD4_BASE_ADDR']  = MOD4_BASE_ADDR.description, MOD4_BASE_ADDR.decode
registry['decoders']['generic']['MOD4_CLKCNTS']    = MOD4_CLKCNTS.description, MOD4_CLKCNTS.decode
registry['decoders']['generic']['MOD4_CLKCNTV']    = MOD4_CLKCNTV.description, MOD4_CLKCNTV.decode
registry['decoders']['generic']['MOD4_EEPROM']     = MOD4_EEPROM.description, MOD4_EEPROM.decode
registry['decoders']['generic']['MOD5_BASE_ADDR']  = MOD5_BASE_ADDR.description, MOD5_BASE_ADDR.decode
registry['decoders']['generic']['MOD5_CLKCNTS']    = MOD5_CLKCNTS.description, MOD5_CLKCNTS.decode
registry['decoders']['generic']['MOD5_CLKCNTV']    = MOD5_CLKCNTV.description, MOD5_CLKCNTV.decode
registry['decoders']['generic']['MOD5_EEPROM']     = MOD5_EEPROM.description, MOD5_EEPROM.decode
registry['decoders']['generic']['MOD6_BASE_ADDR']  = MOD6_BASE_ADDR.description, MOD6_BASE_ADDR.decode
registry['decoders']['generic']['MOD6_CLKCNTS']    = MOD6_CLKCNTS.description, MOD6_CLKCNTS.decode
registry['decoders']['generic']['MOD6_CLKCNTV']    = MOD6_CLKCNTV.description, MOD6_CLKCNTV.decode
registry['decoders']['generic']['MOD6_EEPROM']     = MOD6_EEPROM.description, MOD6_EEPROM.decode
registry['decoders']['generic']['MOD7_BASE_ADDR']  = MOD7_BASE_ADDR.description, MOD7_BASE_ADDR.decode
registry['decoders']['generic']['MOD7_CLKCNTS']    = MOD7_CLKCNTS.description, MOD7_CLKCNTS.decode
registry['decoders']['generic']['MOD7_CLKCNTV']    = MOD7_CLKCNTV.description, MOD7_CLKCNTV.decode
registry['decoders']['generic']['MOD7_EEPROM']     = MOD7_EEPROM.description, MOD7_EEPROM.decode
registry['decoders']['generic']['MOD_ALL_STAT']    = MOD_ALL_STAT.description, MOD_ALL_STAT.decode
registry['decoders']['generic']['MOD_BWR_BASE']    = MOD_BWR_BASE.description, MOD_BWR_BASE.decode
registry['decoders']['generic']['MOD_BWR_CFG']     = MOD_BWR_CFG.description, MOD_BWR_CFG.decode
registry['decoders']['generic']['PWR_ENA']         = PWR_ENA.description, PWR_ENA.decode
registry['decoders']['generic']['P_P11P5_SW_CTRL'] = P_P11P5_SW_CTRL.description, P_P11P5_SW_CTRL.decode
registry['decoders']['generic']['REV_RESET']       = REV_RESET.description, REV_RESET.decode
registry['decoders']['generic']['SWITCH0']         = SWITCH0.description, SWITCH0.decode
registry['decoders']['generic']['SWITCH1']         = SWITCH1.description, SWITCH1.decode
registry['decoders']['generic']['SWITCH2']         = SWITCH2.description, SWITCH2.decode
registry['decoders']['generic']['SWITCH3']         = SWITCH3.description, SWITCH3.decode
registry['decoders']['generic']['SWITCH4']         = SWITCH4.description, SWITCH4.decode
registry['decoders']['generic']['SWITCH_A']        = SWITCH_A.description, SWITCH_A.decode
registry['decoders']['generic']['SWITCH_B']        = SWITCH_B.description, SWITCH_B.decode
registry['decoders']['generic']['SWITCH_C']        = SWITCH_C.description, SWITCH_C.decode
registry['decoders']['generic']['SWITCH_D']        = SWITCH_D.description, SWITCH_D.decode
registry['decoders']['generic']['SWITCH_E']        = SWITCH_E.description, SWITCH_E.decode
registry['decoders']['generic']['SWITCH_F']        = SWITCH_F.description, SWITCH_F.decode
registry['decoders']['generic']['SWITCH_G']        = SWITCH_G.description, SWITCH_G.decode
registry['decoders']['generic']['SWITCH_H']        = SWITCH_H.description, SWITCH_H.decode
registry['decoders']['generic']['TEST']            = TEST.description, TEST.decode
registry['decoders']['generic']['TEST_REG2']       = TEST_REG2.description, TEST_REG2.decode
registry['decoders']['generic']['UFM_RDAT']        = UFM_RDAT.description, UFM_RDAT.decode
registry['decoders']['generic']['UFM_SETUP']       = UFM_SETUP.description, UFM_SETUP.decode
registry['decoders']['generic']['UFM_WDAT']        = UFM_WDAT.description, UFM_WDAT.decode
