#!/usr/bin/python3
#Tue Oct  8 13:13:20 2024
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa
################################################################################
#
class CLK_CAL_MUX_Kayak:

    @staticmethod
    def description():
        return ['%4s' % ('SEL',),'%4s' % ('---',)]

    @staticmethod
    def decode(CLK_CAL_MUX_Kayak):

        FIELD_SEL = (CLK_CAL_MUX_Kayak & KAYAK.CLK_CAL_MUX_Kayak_SEL) >> KAYAK.CLK_CAL_MUX_Kayak_SEL_OFFSET

        return ['%4s' % (ltoa(FIELD_SEL)[-1:])]

################################################################################
#
class CLK_DDS_CSR_Kayak:

    @staticmethod
    def description():
        return ['%8s%5s%8s' % ('DDS_RST', 'BUSY', 'DDS_SEL'),'%8s%5s%8s' % ('-------', '----', '-------')]

    @staticmethod
    def decode(CLK_DDS_CSR_Kayak):

        FIELD_DDS_RST = (CLK_DDS_CSR_Kayak & KAYAK.CLK_DDS_CSR_Kayak_DDS_RST) >> KAYAK.CLK_DDS_CSR_Kayak_DDS_RST_OFFSET
        FIELD_BUSY = (CLK_DDS_CSR_Kayak & KAYAK.CLK_DDS_CSR_Kayak_BUSY) >> KAYAK.CLK_DDS_CSR_Kayak_BUSY_OFFSET
        FIELD_DDS_SEL = (CLK_DDS_CSR_Kayak & KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL) >> KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET

        return ['%8s%5s%8s' % (ltoa(FIELD_DDS_RST)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_DDS_SEL)[-1:])]

################################################################################
#
class CLK_DDS_DATA0_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(CLK_DDS_DATA0_Kayak):

        FIELD_DAT = (CLK_DDS_DATA0_Kayak & KAYAK.CLK_DDS_DATA0_Kayak_DAT) >> KAYAK.CLK_DDS_DATA0_Kayak_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class CLK_DDS_DATA1_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(CLK_DDS_DATA1_Kayak):

        FIELD_DAT = (CLK_DDS_DATA1_Kayak & KAYAK.CLK_DDS_DATA1_Kayak_DAT) >> KAYAK.CLK_DDS_DATA1_Kayak_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class CLK_DDS_DATA2_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(CLK_DDS_DATA2_Kayak):

        FIELD_DAT = (CLK_DDS_DATA2_Kayak & KAYAK.CLK_DDS_DATA2_Kayak_DAT) >> KAYAK.CLK_DDS_DATA2_Kayak_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class CLK_DDS_DATA3_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('DAT',),'%5s' % ('----',)]

    @staticmethod
    def decode(CLK_DDS_DATA3_Kayak):

        FIELD_DAT = (CLK_DDS_DATA3_Kayak & KAYAK.CLK_DDS_DATA3_Kayak_DAT) >> KAYAK.CLK_DDS_DATA3_Kayak_DAT_OFFSET

        return ['%5s' % (ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class CLK_DDS_INS_Kayak:

    @staticmethod
    def description():
        return ['%4s%5s' % ('RW', 'INST'),'%4s%5s' % ('---', '----')]

    @staticmethod
    def decode(CLK_DDS_INS_Kayak):

        FIELD_RW = (CLK_DDS_INS_Kayak & KAYAK.CLK_DDS_INS_Kayak_RW) >> KAYAK.CLK_DDS_INS_Kayak_RW_OFFSET
        FIELD_INST = (CLK_DDS_INS_Kayak & KAYAK.CLK_DDS_INS_Kayak_INST) >> KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET

        return ['%4s%5s' % (ltoa(FIELD_RW)[-1:],ltoa(FIELD_INST)[-2:])]

################################################################################
#
class CLK_DDS_SETTLE_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('TIME',),'%5s' % ('----',)]

    @staticmethod
    def decode(CLK_DDS_SETTLE_Kayak):

        FIELD_TIME = (CLK_DDS_SETTLE_Kayak & KAYAK.CLK_DDS_SETTLE_Kayak_TIME) >> KAYAK.CLK_DDS_SETTLE_Kayak_TIME_OFFSET

        return ['%5s' % (ltoa(FIELD_TIME)[-3:])]

################################################################################
#
class CLK_DIG_CTRL_Kayak:

    @staticmethod
    def description():
        return ['%9s%14s%10s%8s' % ('DRIVE_EN', 'GAIN_OVERRIDE', 'LOOP_GAIN', 'SPEEDUP'),'%9s%14s%10s%8s' % ('--------', '-------------', '---------', '-------')]

    @staticmethod
    def decode(CLK_DIG_CTRL_Kayak):

        FIELD_DRIVE_EN = (CLK_DIG_CTRL_Kayak & KAYAK.CLK_DIG_CTRL_Kayak_DRIVE_EN) >> KAYAK.CLK_DIG_CTRL_Kayak_DRIVE_EN_OFFSET
        FIELD_GAIN_OVERRIDE = (CLK_DIG_CTRL_Kayak & KAYAK.CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE) >> KAYAK.CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_OFFSET
        FIELD_LOOP_GAIN = (CLK_DIG_CTRL_Kayak & KAYAK.CLK_DIG_CTRL_Kayak_LOOP_GAIN) >> KAYAK.CLK_DIG_CTRL_Kayak_LOOP_GAIN_OFFSET
        FIELD_SPEEDUP = (CLK_DIG_CTRL_Kayak & KAYAK.CLK_DIG_CTRL_Kayak_SPEEDUP) >> KAYAK.CLK_DIG_CTRL_Kayak_SPEEDUP_OFFSET

        return ['%9s%14s%10s%8s' % (ltoa(FIELD_DRIVE_EN)[-1:],ltoa(FIELD_GAIN_OVERRIDE)[-1:],ltoa(FIELD_LOOP_GAIN)[-1:],ltoa(FIELD_SPEEDUP)[-1:])]

################################################################################
#
class CLK_DIG_CTRL_RD_Kayak:

    @staticmethod
    def description():
        return ['%10s%8s%8s' % ('LOOP_GAIN', 'SPEEDUP', 'CAL_MUX'),'%10s%8s%8s' % ('---------', '-------', '-------')]

    @staticmethod
    def decode(CLK_DIG_CTRL_RD_Kayak):

        FIELD_LOOP_GAIN = (CLK_DIG_CTRL_RD_Kayak & KAYAK.CLK_DIG_CTRL_RD_Kayak_LOOP_GAIN) >> KAYAK.CLK_DIG_CTRL_RD_Kayak_LOOP_GAIN_OFFSET
        FIELD_SPEEDUP = (CLK_DIG_CTRL_RD_Kayak & KAYAK.CLK_DIG_CTRL_RD_Kayak_SPEEDUP) >> KAYAK.CLK_DIG_CTRL_RD_Kayak_SPEEDUP_OFFSET
        FIELD_CAL_MUX = (CLK_DIG_CTRL_RD_Kayak & KAYAK.CLK_DIG_CTRL_RD_Kayak_CAL_MUX) >> KAYAK.CLK_DIG_CTRL_RD_Kayak_CAL_MUX_OFFSET

        return ['%10s%8s%8s' % (ltoa(FIELD_LOOP_GAIN)[-1:],ltoa(FIELD_SPEEDUP)[-1:],ltoa(FIELD_CAL_MUX)[-1:])]

################################################################################
#
class CLK_DIG_FREQ_Kayak:

    @staticmethod
    def description():
        return ['%10s%4s' % ('GAIN_ZERO', 'VAL'),'%10s%4s' % ('---------', '---')]

    @staticmethod
    def decode(CLK_DIG_FREQ_Kayak):

        FIELD_GAIN_ZERO = (CLK_DIG_FREQ_Kayak & KAYAK.CLK_DIG_FREQ_Kayak_GAIN_ZERO) >> KAYAK.CLK_DIG_FREQ_Kayak_GAIN_ZERO_OFFSET
        FIELD_VAL = (CLK_DIG_FREQ_Kayak & KAYAK.CLK_DIG_FREQ_Kayak_VAL) >> KAYAK.CLK_DIG_FREQ_Kayak_VAL_OFFSET

        return ['%10s%4s' % (ltoa(FIELD_GAIN_ZERO)[-1:],ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class CLK_DIG_GAIN_TABLE_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('GAIN',),'%5s' % ('----',)]

    @staticmethod
    def decode(CLK_DIG_GAIN_TABLE_Kayak):

        FIELD_GAIN = (CLK_DIG_GAIN_TABLE_Kayak & KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN) >> KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN_OFFSET

        return ['%5s' % (ltoa(FIELD_GAIN)[-1:])]

################################################################################
#
class CLK_DIG_GAIN_TABLE_P_Kayak:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(CLK_DIG_GAIN_TABLE_P_Kayak):

        FIELD_ADR = (CLK_DIG_GAIN_TABLE_P_Kayak & KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR) >> KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class CLK_JESD_ADR_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(CLK_JESD_ADR_Kayak):

        FIELD_ADR = (CLK_JESD_ADR_Kayak & KAYAK.CLK_JESD_ADR_Kayak_ADR) >> KAYAK.CLK_JESD_ADR_Kayak_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class CLK_JESD_CSR_Kayak:

    @staticmethod
    def description():
        return ['%17s%4s%9s' % ('DIG_JESD_CLK_RST', 'RW', 'JESD_SEL'),'%17s%4s%9s' % ('----------------', '---', '--------')]

    @staticmethod
    def decode(CLK_JESD_CSR_Kayak):

        FIELD_DIG_JESD_CLK_RST = (CLK_JESD_CSR_Kayak & KAYAK.CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST) >> KAYAK.CLK_JESD_CSR_Kayak_DIG_JESD_CLK_RST_OFFSET
        FIELD_RW = (CLK_JESD_CSR_Kayak & KAYAK.CLK_JESD_CSR_Kayak_RW) >> KAYAK.CLK_JESD_CSR_Kayak_RW_OFFSET
        FIELD_JESD_SEL = (CLK_JESD_CSR_Kayak & KAYAK.CLK_JESD_CSR_Kayak_JESD_SEL) >> KAYAK.CLK_JESD_CSR_Kayak_JESD_SEL_OFFSET

        return ['%17s%4s%9s' % (ltoa(FIELD_DIG_JESD_CLK_RST)[-1:],ltoa(FIELD_RW)[-1:],ltoa(FIELD_JESD_SEL)[-1:])]

################################################################################
#
class CLK_JESD_RDATA_Kayak:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(CLK_JESD_RDATA_Kayak):

        FIELD_VAL = (CLK_JESD_RDATA_Kayak & KAYAK.CLK_JESD_RDATA_Kayak_VAL) >> KAYAK.CLK_JESD_RDATA_Kayak_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class CLK_JESD_WDATA_Kayak:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(CLK_JESD_WDATA_Kayak):

        FIELD_VAL = (CLK_JESD_WDATA_Kayak & KAYAK.CLK_JESD_WDATA_Kayak_VAL) >> KAYAK.CLK_JESD_WDATA_Kayak_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-2:])]

################################################################################
#
class DBG_DIG_DCV:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DBG_DIG_DCV):

        FIELD_VAL = (DBG_DIG_DCV & SAIL.DBG_DIG_DCV_VAL) >> SAIL.DBG_DIG_DCV_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DCV_SYNC_MON_Kayak:

    @staticmethod
    def description():
        return ['%9s%9s%9s%9s%9s%9s%9s%9s%10s%10s%10s%10s%10s%10s%10s%10s' % ('IN_CLK_8', 'IN_CLK_7', 'IN_CLK_6', 'IN_CLK_5', 'IN_CLK_4', 'IN_CLK_3', 'IN_CLK_2', 'IN_CLK_1', 'IN_EVNT_8', 'IN_EVNT_7', 'IN_EVNT_6', 'IN_EVNT_5', 'IN_EVNT_4', 'IN_EVNT_3', 'IN_EVNT_2', 'IN_EVNT_1'),'%9s%9s%9s%9s%9s%9s%9s%9s%10s%10s%10s%10s%10s%10s%10s%10s' % ('--------', '--------', '--------', '--------', '--------', '--------', '--------', '--------', '---------', '---------', '---------', '---------', '---------', '---------', '---------', '---------')]

    @staticmethod
    def decode(DCV_SYNC_MON_Kayak):

        FIELD_IN_CLK_8 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_8) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_8_OFFSET
        FIELD_IN_CLK_7 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_7) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_7_OFFSET
        FIELD_IN_CLK_6 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_6) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_6_OFFSET
        FIELD_IN_CLK_5 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_5) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_5_OFFSET
        FIELD_IN_CLK_4 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_4) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_4_OFFSET
        FIELD_IN_CLK_3 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_3) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_3_OFFSET
        FIELD_IN_CLK_2 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_2) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_2_OFFSET
        FIELD_IN_CLK_1 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_1) >> KAYAK.DCV_SYNC_MON_Kayak_IN_CLK_1_OFFSET
        FIELD_IN_EVNT_8 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_8) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_8_OFFSET
        FIELD_IN_EVNT_7 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_7) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_7_OFFSET
        FIELD_IN_EVNT_6 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_6) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_6_OFFSET
        FIELD_IN_EVNT_5 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_5) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_5_OFFSET
        FIELD_IN_EVNT_4 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_4) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_4_OFFSET
        FIELD_IN_EVNT_3 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_3) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_3_OFFSET
        FIELD_IN_EVNT_2 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_2) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_2_OFFSET
        FIELD_IN_EVNT_1 = (DCV_SYNC_MON_Kayak & KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_1) >> KAYAK.DCV_SYNC_MON_Kayak_IN_EVNT_1_OFFSET

        return ['%9s%9s%9s%9s%9s%9s%9s%9s%10s%10s%10s%10s%10s%10s%10s%10s' % (ltoa(FIELD_IN_CLK_8)[-1:],ltoa(FIELD_IN_CLK_7)[-1:],ltoa(FIELD_IN_CLK_6)[-1:],ltoa(FIELD_IN_CLK_5)[-1:],ltoa(FIELD_IN_CLK_4)[-1:],ltoa(FIELD_IN_CLK_3)[-1:],ltoa(FIELD_IN_CLK_2)[-1:],ltoa(FIELD_IN_CLK_1)[-1:],ltoa(FIELD_IN_EVNT_8)[-1:],ltoa(FIELD_IN_EVNT_7)[-1:],ltoa(FIELD_IN_EVNT_6)[-1:],ltoa(FIELD_IN_EVNT_5)[-1:],ltoa(FIELD_IN_EVNT_4)[-1:],ltoa(FIELD_IN_EVNT_3)[-1:],ltoa(FIELD_IN_EVNT_2)[-1:],ltoa(FIELD_IN_EVNT_1)[-1:])]

################################################################################
#
class DCV_TRIG_FRC_SEG1_Kayak:

    @staticmethod
    def description():
        return ['%15s%15s%14s%14s%16s%16s%9s%9s' % ('CH2_STOP_PULSE', 'CH1_STOP_PULSE', 'CH2_ARM_PULSE', 'CH1_ARM_PULSE', 'CH2_START_PULSE', 'CH1_START_PULSE', 'SEG1_FRC', 'SEG1_VAL'),'%15s%15s%14s%14s%16s%16s%9s%9s' % ('--------------', '--------------', '-------------', '-------------', '---------------', '---------------', '--------', '--------')]

    @staticmethod
    def decode(DCV_TRIG_FRC_SEG1_Kayak):

        FIELD_CH2_STOP_PULSE = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH2_STOP_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH2_STOP_PULSE_OFFSET
        FIELD_CH1_STOP_PULSE = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH1_STOP_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH1_STOP_PULSE_OFFSET
        FIELD_CH2_ARM_PULSE = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH2_ARM_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH2_ARM_PULSE_OFFSET
        FIELD_CH1_ARM_PULSE = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH1_ARM_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH1_ARM_PULSE_OFFSET
        FIELD_CH2_START_PULSE = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH2_START_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH2_START_PULSE_OFFSET
        FIELD_CH1_START_PULSE = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH1_START_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_CH1_START_PULSE_OFFSET
        FIELD_SEG1_FRC = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_SEG1_FRC_OFFSET
        FIELD_SEG1_VAL = (DCV_TRIG_FRC_SEG1_Kayak & KAYAK.DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL) >> KAYAK.DCV_TRIG_FRC_SEG1_Kayak_SEG1_VAL_OFFSET

        return ['%15s%15s%14s%14s%16s%16s%9s%9s' % (ltoa(FIELD_CH2_STOP_PULSE)[-1:],ltoa(FIELD_CH1_STOP_PULSE)[-1:],ltoa(FIELD_CH2_ARM_PULSE)[-1:],ltoa(FIELD_CH1_ARM_PULSE)[-1:],ltoa(FIELD_CH2_START_PULSE)[-1:],ltoa(FIELD_CH1_START_PULSE)[-1:],ltoa(FIELD_SEG1_FRC)[-1:],ltoa(FIELD_SEG1_VAL)[-2:])]

################################################################################
#
class DCV_TRIG_FRC_SEG2_Kayak:

    @staticmethod
    def description():
        return ['%15s%15s%14s%14s%16s%16s%9s%9s' % ('CH2_STOP_PULSE', 'CH1_STOP_PULSE', 'CH2_ARM_PULSE', 'CH1_ARM_PULSE', 'CH2_START_PULSE', 'CH1_START_PULSE', 'SEG2_FRC', 'SEG2_VAL'),'%15s%15s%14s%14s%16s%16s%9s%9s' % ('--------------', '--------------', '-------------', '-------------', '---------------', '---------------', '--------', '--------')]

    @staticmethod
    def decode(DCV_TRIG_FRC_SEG2_Kayak):

        FIELD_CH2_STOP_PULSE = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH2_STOP_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH2_STOP_PULSE_OFFSET
        FIELD_CH1_STOP_PULSE = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH1_STOP_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH1_STOP_PULSE_OFFSET
        FIELD_CH2_ARM_PULSE = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH2_ARM_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH2_ARM_PULSE_OFFSET
        FIELD_CH1_ARM_PULSE = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH1_ARM_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH1_ARM_PULSE_OFFSET
        FIELD_CH2_START_PULSE = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH2_START_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH2_START_PULSE_OFFSET
        FIELD_CH1_START_PULSE = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH1_START_PULSE) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_CH1_START_PULSE_OFFSET
        FIELD_SEG2_FRC = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_SEG2_FRC_OFFSET
        FIELD_SEG2_VAL = (DCV_TRIG_FRC_SEG2_Kayak & KAYAK.DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL) >> KAYAK.DCV_TRIG_FRC_SEG2_Kayak_SEG2_VAL_OFFSET

        return ['%15s%15s%14s%14s%16s%16s%9s%9s' % (ltoa(FIELD_CH2_STOP_PULSE)[-1:],ltoa(FIELD_CH1_STOP_PULSE)[-1:],ltoa(FIELD_CH2_ARM_PULSE)[-1:],ltoa(FIELD_CH1_ARM_PULSE)[-1:],ltoa(FIELD_CH2_START_PULSE)[-1:],ltoa(FIELD_CH1_START_PULSE)[-1:],ltoa(FIELD_SEG2_FRC)[-1:],ltoa(FIELD_SEG2_VAL)[-2:])]

################################################################################
#
class DCV_TRIG_MON_SEG1_Kayak:

    @staticmethod
    def description():
        return ['%8s%9s%9s%9s%8s%8s%10s%10s' % ('SEG1_OE', 'SEG1_CLK', 'CH2_STOP', 'CH1_STOP', 'CH2_ARM', 'CH1_ARM', 'CH2_START', 'CH1_START'),'%8s%9s%9s%9s%8s%8s%10s%10s' % ('-------', '--------', '--------', '--------', '-------', '-------', '---------', '---------')]

    @staticmethod
    def decode(DCV_TRIG_MON_SEG1_Kayak):

        FIELD_SEG1_OE = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_SEG1_OE) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_SEG1_OE_OFFSET
        FIELD_SEG1_CLK = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_SEG1_CLK) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_SEG1_CLK_OFFSET
        FIELD_CH2_STOP = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH2_STOP) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH2_STOP_OFFSET
        FIELD_CH1_STOP = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH1_STOP) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH1_STOP_OFFSET
        FIELD_CH2_ARM = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH2_ARM) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH2_ARM_OFFSET
        FIELD_CH1_ARM = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH1_ARM) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH1_ARM_OFFSET
        FIELD_CH2_START = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH2_START) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH2_START_OFFSET
        FIELD_CH1_START = (DCV_TRIG_MON_SEG1_Kayak & KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH1_START) >> KAYAK.DCV_TRIG_MON_SEG1_Kayak_CH1_START_OFFSET

        return ['%8s%9s%9s%9s%8s%8s%10s%10s' % (ltoa(FIELD_SEG1_OE)[-1:],ltoa(FIELD_SEG1_CLK)[-1:],ltoa(FIELD_CH2_STOP)[-1:],ltoa(FIELD_CH1_STOP)[-1:],ltoa(FIELD_CH2_ARM)[-1:],ltoa(FIELD_CH1_ARM)[-1:],ltoa(FIELD_CH2_START)[-1:],ltoa(FIELD_CH1_START)[-1:])]

################################################################################
#
class DCV_TRIG_MON_SEG2_Kayak:

    @staticmethod
    def description():
        return ['%8s%9s%9s%9s%8s%8s%10s%10s' % ('SEG2_OE', 'SEG2_CLK', 'CH2_STOP', 'CH1_STOP', 'CH2_ARM', 'CH1_ARM', 'CH2_START', 'CH1_START'),'%8s%9s%9s%9s%8s%8s%10s%10s' % ('-------', '--------', '--------', '--------', '-------', '-------', '---------', '---------')]

    @staticmethod
    def decode(DCV_TRIG_MON_SEG2_Kayak):

        FIELD_SEG2_OE = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_SEG2_OE) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_SEG2_OE_OFFSET
        FIELD_SEG2_CLK = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_SEG2_CLK) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_SEG2_CLK_OFFSET
        FIELD_CH2_STOP = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH2_STOP) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH2_STOP_OFFSET
        FIELD_CH1_STOP = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH1_STOP) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH1_STOP_OFFSET
        FIELD_CH2_ARM = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH2_ARM) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH2_ARM_OFFSET
        FIELD_CH1_ARM = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH1_ARM) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH1_ARM_OFFSET
        FIELD_CH2_START = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH2_START) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH2_START_OFFSET
        FIELD_CH1_START = (DCV_TRIG_MON_SEG2_Kayak & KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH1_START) >> KAYAK.DCV_TRIG_MON_SEG2_Kayak_CH1_START_OFFSET

        return ['%8s%9s%9s%9s%8s%8s%10s%10s' % (ltoa(FIELD_SEG2_OE)[-1:],ltoa(FIELD_SEG2_CLK)[-1:],ltoa(FIELD_CH2_STOP)[-1:],ltoa(FIELD_CH1_STOP)[-1:],ltoa(FIELD_CH2_ARM)[-1:],ltoa(FIELD_CH1_ARM)[-1:],ltoa(FIELD_CH2_START)[-1:],ltoa(FIELD_CH1_START)[-1:])]

################################################################################
#
class DFA_CFG_MEM:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_CFG_MEM):

        FIELD_DAT = (DFA_CFG_MEM & DFA.DFA_CFG_MEM_DAT) >> DFA.DFA_CFG_MEM_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DFA_CFG_MEM_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DFA_CFG_MEM_P):

        FIELD_ADR = (DFA_CFG_MEM_P & DFA.DFA_CFG_MEM_P_ADR) >> DFA.DFA_CFG_MEM_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class DFA_CSR:

    @staticmethod
    def description():
        return ['%9s%6s%7s%5s%4s%7s%4s' % ('LFSR_ERR', 'CBEMT', 'LNK_UP', 'DRST', 'REX', 'DBG_DT', 'DBG'),'%9s%6s%7s%5s%4s%7s%4s' % ('--------', '-----', '------', '----', '---', '------', '---')]

    @staticmethod
    def decode(DFA_CSR):

        FIELD_LFSR_ERR = (DFA_CSR & DFA.DFA_CSR_LFSR_ERR) >> DFA.DFA_CSR_LFSR_ERR_OFFSET
        FIELD_CBEMT = (DFA_CSR & DFA.DFA_CSR_CBEMT) >> DFA.DFA_CSR_CBEMT_OFFSET
        FIELD_LNK_UP = (DFA_CSR & DFA.DFA_CSR_LNK_UP) >> DFA.DFA_CSR_LNK_UP_OFFSET
        FIELD_DRST = (DFA_CSR & DFA.DFA_CSR_DRST) >> DFA.DFA_CSR_DRST_OFFSET
        FIELD_REX = (DFA_CSR & DFA.DFA_CSR_REX) >> DFA.DFA_CSR_REX_OFFSET
        FIELD_DBG_DT = (DFA_CSR & DFA.DFA_CSR_DBG_DT) >> DFA.DFA_CSR_DBG_DT_OFFSET
        FIELD_DBG = (DFA_CSR & DFA.DFA_CSR_DBG) >> DFA.DFA_CSR_DBG_OFFSET

        return ['%9s%6s%7s%5s%4s%7s%4s' % (ltoa(FIELD_LFSR_ERR)[-1:],ltoa(FIELD_CBEMT)[-1:],ltoa(FIELD_LNK_UP)[-1:],ltoa(FIELD_DRST)[-1:],ltoa(FIELD_REX)[-2:],ltoa(FIELD_DBG_DT)[-1:],ltoa(FIELD_DBG)[-1:])]

################################################################################
#
class DFA_DBG_DCPL:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_DBG_DCPL):

        FIELD_DATA = (DFA_DBG_DCPL & DFA.DFA_DBG_DCPL_DATA) >> DFA.DFA_DBG_DCPL_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DFA_DBG_DCPL_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(DFA_DBG_DCPL_P):

        FIELD_ADR = (DFA_DBG_DCPL_P & DFA.DFA_DBG_DCPL_P_ADR) >> DFA.DFA_DBG_DCPL_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class DFA_DBG_DMRX:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_DBG_DMRX):

        FIELD_DATA = (DFA_DBG_DMRX & DFA.DFA_DBG_DMRX_DATA) >> DFA.DFA_DBG_DMRX_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DFA_DBG_DMRX_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DFA_DBG_DMRX_P):

        FIELD_ADR = (DFA_DBG_DMRX_P & DFA.DFA_DBG_DMRX_P_ADR) >> DFA.DFA_DBG_DMRX_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class DFA_DBG_DTA:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_DBG_DTA):

        FIELD_DATA = (DFA_DBG_DTA & DFA.DFA_DBG_DTA_DATA) >> DFA.DFA_DBG_DTA_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DFA_DBG_DTA_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(DFA_DBG_DTA_P):

        FIELD_ADR = (DFA_DBG_DTA_P & DFA.DFA_DBG_DTA_P_ADR) >> DFA.DFA_DBG_DTA_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class DFA_DBG_ISDC:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_DBG_ISDC):

        FIELD_DATA = (DFA_DBG_ISDC & DFA.DFA_DBG_ISDC_DATA) >> DFA.DFA_DBG_ISDC_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DFA_DBG_ISDC_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DFA_DBG_ISDC_P):

        FIELD_ADR = (DFA_DBG_ISDC_P & DFA.DFA_DBG_ISDC_P_ADR) >> DFA.DFA_DBG_ISDC_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class DFA_DMA_CPU_L:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_DMA_CPU_L):

        FIELD_ADR = (DFA_DMA_CPU_L & DFA.DFA_DMA_CPU_L_ADR) >> DFA.DFA_DMA_CPU_L_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DFA_DMA_CPU_U:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_DMA_CPU_U):

        FIELD_ADR = (DFA_DMA_CPU_U & DFA.DFA_DMA_CPU_U_ADR) >> DFA.DFA_DMA_CPU_U_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DFA_DMA_CSR:

    @staticmethod
    def description():
        return ['%8s%8s%8s%8s%4s%4s%4s' % ('MRX_ERR', 'RDR_ERR', 'CPL_ERR', 'SEQ_ERR', 'BSY', 'EN', 'SZ'),'%8s%8s%8s%8s%4s%4s%4s' % ('-------', '-------', '-------', '-------', '---', '---', '---')]

    @staticmethod
    def decode(DFA_DMA_CSR):

        FIELD_MRX_ERR = (DFA_DMA_CSR & DFA.DFA_DMA_CSR_MRX_ERR) >> DFA.DFA_DMA_CSR_MRX_ERR_OFFSET
        FIELD_RDR_ERR = (DFA_DMA_CSR & DFA.DFA_DMA_CSR_RDR_ERR) >> DFA.DFA_DMA_CSR_RDR_ERR_OFFSET
        FIELD_CPL_ERR = (DFA_DMA_CSR & DFA.DFA_DMA_CSR_CPL_ERR) >> DFA.DFA_DMA_CSR_CPL_ERR_OFFSET
        FIELD_SEQ_ERR = (DFA_DMA_CSR & DFA.DFA_DMA_CSR_SEQ_ERR) >> DFA.DFA_DMA_CSR_SEQ_ERR_OFFSET
        FIELD_BSY = (DFA_DMA_CSR & DFA.DFA_DMA_CSR_BSY) >> DFA.DFA_DMA_CSR_BSY_OFFSET
        FIELD_EN = (DFA_DMA_CSR & DFA.DFA_DMA_CSR_EN) >> DFA.DFA_DMA_CSR_EN_OFFSET
        FIELD_SZ = (DFA_DMA_CSR & DFA.DFA_DMA_CSR_SZ) >> DFA.DFA_DMA_CSR_SZ_OFFSET

        return ['%8s%8s%8s%8s%4s%4s%4s' % (ltoa(FIELD_MRX_ERR)[-1:],ltoa(FIELD_RDR_ERR)[-1:],ltoa(FIELD_CPL_ERR)[-1:],ltoa(FIELD_SEQ_ERR)[-1:],ltoa(FIELD_BSY)[-1:],ltoa(FIELD_EN)[-1:],ltoa(FIELD_SZ)[-3:])]

################################################################################
#
class DFA_IPP_LOG_CMP0:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_IPP_LOG_CMP0):

        FIELD_CMP = (DFA_IPP_LOG_CMP0 & DFA.DFA_IPP_LOG_CMP0_CMP) >> DFA.DFA_IPP_LOG_CMP0_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class DFA_IPP_LOG_CMP1:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_IPP_LOG_CMP1):

        FIELD_CMP = (DFA_IPP_LOG_CMP1 & DFA.DFA_IPP_LOG_CMP1_CMP) >> DFA.DFA_IPP_LOG_CMP1_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class DFA_IPP_LOG_CMP2:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_IPP_LOG_CMP2):

        FIELD_CMP = (DFA_IPP_LOG_CMP2 & DFA.DFA_IPP_LOG_CMP2_CMP) >> DFA.DFA_IPP_LOG_CMP2_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class DFA_IPP_LOG_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%4s%4s' % ('SIZE', 'GBL', 'SEL', 'EN'),'%5s%4s%4s%4s' % ('----', '---', '---', '---')]

    @staticmethod
    def decode(DFA_IPP_LOG_CSR):

        FIELD_SIZE = (DFA_IPP_LOG_CSR & DFA.DFA_IPP_LOG_CSR_SIZE) >> DFA.DFA_IPP_LOG_CSR_SIZE_OFFSET
        FIELD_GBL = (DFA_IPP_LOG_CSR & DFA.DFA_IPP_LOG_CSR_GBL) >> DFA.DFA_IPP_LOG_CSR_GBL_OFFSET
        FIELD_SEL = (DFA_IPP_LOG_CSR & DFA.DFA_IPP_LOG_CSR_SEL) >> DFA.DFA_IPP_LOG_CSR_SEL_OFFSET
        FIELD_EN = (DFA_IPP_LOG_CSR & DFA.DFA_IPP_LOG_CSR_EN) >> DFA.DFA_IPP_LOG_CSR_EN_OFFSET

        return ['%5s%4s%4s%4s' % (ltoa(FIELD_SIZE)[-2:],ltoa(FIELD_GBL)[-1:],ltoa(FIELD_SEL)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class DFA_IPP_LOG_FILT:

    @staticmethod
    def description():
        return ['%8s%7s%8s%8s%8s%8s%4s' % ('CPLD_EN', 'CPL_EN', 'MW64_EN', 'MW32_EN', 'MR64_EN', 'MR32_EN', 'EN'),'%8s%7s%8s%8s%8s%8s%4s' % ('-------', '------', '-------', '-------', '-------', '-------', '---')]

    @staticmethod
    def decode(DFA_IPP_LOG_FILT):

        FIELD_CPLD_EN = (DFA_IPP_LOG_FILT & DFA.DFA_IPP_LOG_FILT_CPLD_EN) >> DFA.DFA_IPP_LOG_FILT_CPLD_EN_OFFSET
        FIELD_CPL_EN = (DFA_IPP_LOG_FILT & DFA.DFA_IPP_LOG_FILT_CPL_EN) >> DFA.DFA_IPP_LOG_FILT_CPL_EN_OFFSET
        FIELD_MW64_EN = (DFA_IPP_LOG_FILT & DFA.DFA_IPP_LOG_FILT_MW64_EN) >> DFA.DFA_IPP_LOG_FILT_MW64_EN_OFFSET
        FIELD_MW32_EN = (DFA_IPP_LOG_FILT & DFA.DFA_IPP_LOG_FILT_MW32_EN) >> DFA.DFA_IPP_LOG_FILT_MW32_EN_OFFSET
        FIELD_MR64_EN = (DFA_IPP_LOG_FILT & DFA.DFA_IPP_LOG_FILT_MR64_EN) >> DFA.DFA_IPP_LOG_FILT_MR64_EN_OFFSET
        FIELD_MR32_EN = (DFA_IPP_LOG_FILT & DFA.DFA_IPP_LOG_FILT_MR32_EN) >> DFA.DFA_IPP_LOG_FILT_MR32_EN_OFFSET
        FIELD_EN = (DFA_IPP_LOG_FILT & DFA.DFA_IPP_LOG_FILT_EN) >> DFA.DFA_IPP_LOG_FILT_EN_OFFSET

        return ['%8s%7s%8s%8s%8s%8s%4s' % (ltoa(FIELD_CPLD_EN)[-1:],ltoa(FIELD_CPL_EN)[-1:],ltoa(FIELD_MW64_EN)[-1:],ltoa(FIELD_MW32_EN)[-1:],ltoa(FIELD_MR64_EN)[-1:],ltoa(FIELD_MR32_EN)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class DFA_IPP_LOG_MSK0:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_IPP_LOG_MSK0):

        FIELD_MSK = (DFA_IPP_LOG_MSK0 & DFA.DFA_IPP_LOG_MSK0_MSK) >> DFA.DFA_IPP_LOG_MSK0_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class DFA_IPP_LOG_MSK1:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_IPP_LOG_MSK1):

        FIELD_MSK = (DFA_IPP_LOG_MSK1 & DFA.DFA_IPP_LOG_MSK1_MSK) >> DFA.DFA_IPP_LOG_MSK1_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class DFA_IPP_LOG_MSK2:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_IPP_LOG_MSK2):

        FIELD_MSK = (DFA_IPP_LOG_MSK2 & DFA.DFA_IPP_LOG_MSK2_MSK) >> DFA.DFA_IPP_LOG_MSK2_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class DFA_IPP_LOG_PTR:

    @staticmethod
    def description():
        return ['%5s%5s' % ('WADR', 'RADR'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(DFA_IPP_LOG_PTR):

        FIELD_WADR = (DFA_IPP_LOG_PTR & DFA.DFA_IPP_LOG_PTR_WADR) >> DFA.DFA_IPP_LOG_PTR_WADR_OFFSET
        FIELD_RADR = (DFA_IPP_LOG_PTR & DFA.DFA_IPP_LOG_PTR_RADR) >> DFA.DFA_IPP_LOG_PTR_RADR_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_WADR)[-3:],ltoa(FIELD_RADR)[-4:])]

################################################################################
#
class DFA_IPP_LOG_RDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_IPP_LOG_RDAT):

        FIELD_DATA = (DFA_IPP_LOG_RDAT & DFA.DFA_IPP_LOG_RDAT_DATA) >> DFA.DFA_IPP_LOG_RDAT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DFA_IPP_PKT_ERR:

    @staticmethod
    def description():
        return ['%5s%5s%5s%4s%4s%5s' % ('BYTE', 'TYPE', 'POIS', 'LEN', 'FRM', 'PCIE'),'%5s%5s%5s%4s%4s%5s' % ('----', '----', '----', '---', '---', '----')]

    @staticmethod
    def decode(DFA_IPP_PKT_ERR):

        FIELD_BYTE = (DFA_IPP_PKT_ERR & DFA.DFA_IPP_PKT_ERR_BYTE) >> DFA.DFA_IPP_PKT_ERR_BYTE_OFFSET
        FIELD_TYPE = (DFA_IPP_PKT_ERR & DFA.DFA_IPP_PKT_ERR_TYPE) >> DFA.DFA_IPP_PKT_ERR_TYPE_OFFSET
        FIELD_POIS = (DFA_IPP_PKT_ERR & DFA.DFA_IPP_PKT_ERR_POIS) >> DFA.DFA_IPP_PKT_ERR_POIS_OFFSET
        FIELD_LEN = (DFA_IPP_PKT_ERR & DFA.DFA_IPP_PKT_ERR_LEN) >> DFA.DFA_IPP_PKT_ERR_LEN_OFFSET
        FIELD_FRM = (DFA_IPP_PKT_ERR & DFA.DFA_IPP_PKT_ERR_FRM) >> DFA.DFA_IPP_PKT_ERR_FRM_OFFSET
        FIELD_PCIE = (DFA_IPP_PKT_ERR & DFA.DFA_IPP_PKT_ERR_PCIE) >> DFA.DFA_IPP_PKT_ERR_PCIE_OFFSET

        return ['%5s%5s%5s%4s%4s%5s' % (ltoa(FIELD_BYTE)[-1:],ltoa(FIELD_TYPE)[-1:],ltoa(FIELD_POIS)[-1:],ltoa(FIELD_LEN)[-1:],ltoa(FIELD_FRM)[-1:],ltoa(FIELD_PCIE)[-1:])]

################################################################################
#
class DFA_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_LFSR):

        FIELD_SEED = (DFA_LFSR & DFA.DFA_LFSR_SEED) >> DFA.DFA_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class DFA_LINK_STAT0:

    @staticmethod
    def description():
        return ['%6s%4s%4s%5s%4s%10s%8s%8s%6s%6s%5s%4s' % ('LTSSM', 'LEC', 'FED', 'NFED', 'CED', 'PWR_STATE', 'MXRDREQ', 'MXPAYLD', 'SPEED', 'WIDTH', 'STAT', 'DWN'),'%6s%4s%4s%5s%4s%10s%8s%8s%6s%6s%5s%4s' % ('-----', '---', '---', '----', '---', '---------', '-------', '-------', '-----', '-----', '----', '---')]

    @staticmethod
    def decode(DFA_LINK_STAT0):

        FIELD_LTSSM = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_LTSSM) >> DFA.DFA_LINK_STAT0_LTSSM_OFFSET
        FIELD_LEC = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_LEC) >> DFA.DFA_LINK_STAT0_LEC_OFFSET
        FIELD_FED = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_FED) >> DFA.DFA_LINK_STAT0_FED_OFFSET
        FIELD_NFED = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_NFED) >> DFA.DFA_LINK_STAT0_NFED_OFFSET
        FIELD_CED = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_CED) >> DFA.DFA_LINK_STAT0_CED_OFFSET
        FIELD_PWR_STATE = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_PWR_STATE) >> DFA.DFA_LINK_STAT0_PWR_STATE_OFFSET
        FIELD_MXRDREQ = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_MXRDREQ) >> DFA.DFA_LINK_STAT0_MXRDREQ_OFFSET
        FIELD_MXPAYLD = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_MXPAYLD) >> DFA.DFA_LINK_STAT0_MXPAYLD_OFFSET
        FIELD_SPEED = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_SPEED) >> DFA.DFA_LINK_STAT0_SPEED_OFFSET
        FIELD_WIDTH = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_WIDTH) >> DFA.DFA_LINK_STAT0_WIDTH_OFFSET
        FIELD_STAT = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_STAT) >> DFA.DFA_LINK_STAT0_STAT_OFFSET
        FIELD_DWN = (DFA_LINK_STAT0 & DFA.DFA_LINK_STAT0_DWN) >> DFA.DFA_LINK_STAT0_DWN_OFFSET

        return ['%6s%4s%4s%5s%4s%10s%8s%8s%6s%6s%5s%4s' % (ltoa(FIELD_LTSSM)[-2:],ltoa(FIELD_LEC)[-2:],ltoa(FIELD_FED)[-1:],ltoa(FIELD_NFED)[-1:],ltoa(FIELD_CED)[-1:],ltoa(FIELD_PWR_STATE)[-1:],ltoa(FIELD_MXRDREQ)[-1:],ltoa(FIELD_MXPAYLD)[-1:],ltoa(FIELD_SPEED)[-1:],ltoa(FIELD_WIDTH)[-1:],ltoa(FIELD_STAT)[-1:],ltoa(FIELD_DWN)[-1:])]

################################################################################
#
class DFA_LINK_STAT1:

    @staticmethod
    def description():
        return ['%5s%8s%8s' % ('BUSN', 'TXSTATE', 'RXSTATE'),'%5s%8s%8s' % ('----', '-------', '-------')]

    @staticmethod
    def decode(DFA_LINK_STAT1):

        FIELD_BUSN = (DFA_LINK_STAT1 & DFA.DFA_LINK_STAT1_BUSN) >> DFA.DFA_LINK_STAT1_BUSN_OFFSET
        FIELD_TXSTATE = (DFA_LINK_STAT1 & DFA.DFA_LINK_STAT1_TXSTATE) >> DFA.DFA_LINK_STAT1_TXSTATE_OFFSET
        FIELD_RXSTATE = (DFA_LINK_STAT1 & DFA.DFA_LINK_STAT1_RXSTATE) >> DFA.DFA_LINK_STAT1_RXSTATE_OFFSET

        return ['%5s%8s%8s' % (ltoa(FIELD_BUSN)[-2:],ltoa(FIELD_TXSTATE)[-1:],ltoa(FIELD_RXSTATE)[-1:])]

################################################################################
#
class DFA_OPA_LOG_CMP0:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_CMP0):

        FIELD_CMP = (DFA_OPA_LOG_CMP0 & DFA.DFA_OPA_LOG_CMP0_CMP) >> DFA.DFA_OPA_LOG_CMP0_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class DFA_OPA_LOG_CMP1:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_CMP1):

        FIELD_CMP = (DFA_OPA_LOG_CMP1 & DFA.DFA_OPA_LOG_CMP1_CMP) >> DFA.DFA_OPA_LOG_CMP1_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class DFA_OPA_LOG_CMP2:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_CMP2):

        FIELD_CMP = (DFA_OPA_LOG_CMP2 & DFA.DFA_OPA_LOG_CMP2_CMP) >> DFA.DFA_OPA_LOG_CMP2_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class DFA_OPA_LOG_CMP3:

    @staticmethod
    def description():
        return ['%9s' % ('CMP',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_CMP3):

        FIELD_CMP = (DFA_OPA_LOG_CMP3 & DFA.DFA_OPA_LOG_CMP3_CMP) >> DFA.DFA_OPA_LOG_CMP3_CMP_OFFSET

        return ['%9s' % (ltoa(FIELD_CMP)[-8:])]

################################################################################
#
class DFA_OPA_LOG_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%4s%4s' % ('SIZE', 'GBL', 'SEL', 'EN'),'%5s%4s%4s%4s' % ('----', '---', '---', '---')]

    @staticmethod
    def decode(DFA_OPA_LOG_CSR):

        FIELD_SIZE = (DFA_OPA_LOG_CSR & DFA.DFA_OPA_LOG_CSR_SIZE) >> DFA.DFA_OPA_LOG_CSR_SIZE_OFFSET
        FIELD_GBL = (DFA_OPA_LOG_CSR & DFA.DFA_OPA_LOG_CSR_GBL) >> DFA.DFA_OPA_LOG_CSR_GBL_OFFSET
        FIELD_SEL = (DFA_OPA_LOG_CSR & DFA.DFA_OPA_LOG_CSR_SEL) >> DFA.DFA_OPA_LOG_CSR_SEL_OFFSET
        FIELD_EN = (DFA_OPA_LOG_CSR & DFA.DFA_OPA_LOG_CSR_EN) >> DFA.DFA_OPA_LOG_CSR_EN_OFFSET

        return ['%5s%4s%4s%4s' % (ltoa(FIELD_SIZE)[-2:],ltoa(FIELD_GBL)[-1:],ltoa(FIELD_SEL)[-1:],ltoa(FIELD_EN)[-1:])]

################################################################################
#
class DFA_OPA_LOG_FILT:

    @staticmethod
    def description():
        return ['%8s%7s%8s%8s%8s%8s%7s' % ('CPLD_EN', 'CPL_EN', 'MW64_EN', 'MW32_EN', 'MR64_EN', 'MR32_EN', 'CAP_EN'),'%8s%7s%8s%8s%8s%8s%7s' % ('-------', '------', '-------', '-------', '-------', '-------', '------')]

    @staticmethod
    def decode(DFA_OPA_LOG_FILT):

        FIELD_CPLD_EN = (DFA_OPA_LOG_FILT & DFA.DFA_OPA_LOG_FILT_CPLD_EN) >> DFA.DFA_OPA_LOG_FILT_CPLD_EN_OFFSET
        FIELD_CPL_EN = (DFA_OPA_LOG_FILT & DFA.DFA_OPA_LOG_FILT_CPL_EN) >> DFA.DFA_OPA_LOG_FILT_CPL_EN_OFFSET
        FIELD_MW64_EN = (DFA_OPA_LOG_FILT & DFA.DFA_OPA_LOG_FILT_MW64_EN) >> DFA.DFA_OPA_LOG_FILT_MW64_EN_OFFSET
        FIELD_MW32_EN = (DFA_OPA_LOG_FILT & DFA.DFA_OPA_LOG_FILT_MW32_EN) >> DFA.DFA_OPA_LOG_FILT_MW32_EN_OFFSET
        FIELD_MR64_EN = (DFA_OPA_LOG_FILT & DFA.DFA_OPA_LOG_FILT_MR64_EN) >> DFA.DFA_OPA_LOG_FILT_MR64_EN_OFFSET
        FIELD_MR32_EN = (DFA_OPA_LOG_FILT & DFA.DFA_OPA_LOG_FILT_MR32_EN) >> DFA.DFA_OPA_LOG_FILT_MR32_EN_OFFSET
        FIELD_CAP_EN = (DFA_OPA_LOG_FILT & DFA.DFA_OPA_LOG_FILT_CAP_EN) >> DFA.DFA_OPA_LOG_FILT_CAP_EN_OFFSET

        return ['%8s%7s%8s%8s%8s%8s%7s' % (ltoa(FIELD_CPLD_EN)[-1:],ltoa(FIELD_CPL_EN)[-1:],ltoa(FIELD_MW64_EN)[-1:],ltoa(FIELD_MW32_EN)[-1:],ltoa(FIELD_MR64_EN)[-1:],ltoa(FIELD_MR32_EN)[-1:],ltoa(FIELD_CAP_EN)[-1:])]

################################################################################
#
class DFA_OPA_LOG_MSK0:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_MSK0):

        FIELD_MSK = (DFA_OPA_LOG_MSK0 & DFA.DFA_OPA_LOG_MSK0_MSK) >> DFA.DFA_OPA_LOG_MSK0_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class DFA_OPA_LOG_MSK1:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_MSK1):

        FIELD_MSK = (DFA_OPA_LOG_MSK1 & DFA.DFA_OPA_LOG_MSK1_MSK) >> DFA.DFA_OPA_LOG_MSK1_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class DFA_OPA_LOG_MSK2:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_MSK2):

        FIELD_MSK = (DFA_OPA_LOG_MSK2 & DFA.DFA_OPA_LOG_MSK2_MSK) >> DFA.DFA_OPA_LOG_MSK2_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class DFA_OPA_LOG_MSK3:

    @staticmethod
    def description():
        return ['%9s' % ('MSK',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_MSK3):

        FIELD_MSK = (DFA_OPA_LOG_MSK3 & DFA.DFA_OPA_LOG_MSK3_MSK) >> DFA.DFA_OPA_LOG_MSK3_MSK_OFFSET

        return ['%9s' % (ltoa(FIELD_MSK)[-8:])]

################################################################################
#
class DFA_OPA_LOG_PTR:

    @staticmethod
    def description():
        return ['%5s%5s' % ('WADR', 'RADR'),'%5s%5s' % ('----', '----')]

    @staticmethod
    def decode(DFA_OPA_LOG_PTR):

        FIELD_WADR = (DFA_OPA_LOG_PTR & DFA.DFA_OPA_LOG_PTR_WADR) >> DFA.DFA_OPA_LOG_PTR_WADR_OFFSET
        FIELD_RADR = (DFA_OPA_LOG_PTR & DFA.DFA_OPA_LOG_PTR_RADR) >> DFA.DFA_OPA_LOG_PTR_RADR_OFFSET

        return ['%5s%5s' % (ltoa(FIELD_WADR)[-3:],ltoa(FIELD_RADR)[-4:])]

################################################################################
#
class DFA_OPA_LOG_RDAT:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DFA_OPA_LOG_RDAT):

        FIELD_DATA = (DFA_OPA_LOG_RDAT & DFA.DFA_OPA_LOG_RDAT_DATA) >> DFA.DFA_OPA_LOG_RDAT_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class DFA_OPA_PKT_ERR:

    @staticmethod
    def description():
        return ['%4s%4s' % ('LEN', 'CMD'),'%4s%4s' % ('---', '---')]

    @staticmethod
    def decode(DFA_OPA_PKT_ERR):

        FIELD_LEN = (DFA_OPA_PKT_ERR & DFA.DFA_OPA_PKT_ERR_LEN) >> DFA.DFA_OPA_PKT_ERR_LEN_OFFSET
        FIELD_CMD = (DFA_OPA_PKT_ERR & DFA.DFA_OPA_PKT_ERR_CMD) >> DFA.DFA_OPA_PKT_ERR_CMD_OFFSET

        return ['%4s%4s' % (ltoa(FIELD_LEN)[-1:],ltoa(FIELD_CMD)[-1:])]

################################################################################
#
class DIG_ADC_IMM_DATA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_ADC_IMM_DATA):

        FIELD_VAL = (DIG_ADC_IMM_DATA & SAIL.DIG_ADC_IMM_DATA_VAL) >> SAIL.DIG_ADC_IMM_DATA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DIG_CAPTURE_ADR:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_CAPTURE_ADR):

        FIELD_VAL = (DIG_CAPTURE_ADR & SAIL.DIG_CAPTURE_ADR_VAL) >> SAIL.DIG_CAPTURE_ADR_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_CAPTURE_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_CAPTURE_CNT):

        FIELD_VAL = (DIG_CAPTURE_CNT & SAIL.DIG_CAPTURE_CNT_VAL) >> SAIL.DIG_CAPTURE_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_CAPTURE_SZ:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_CAPTURE_SZ):

        FIELD_VAL = (DIG_CAPTURE_SZ & SAIL.DIG_CAPTURE_SZ_VAL) >> SAIL.DIG_CAPTURE_SZ_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_CAP_DATA:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_CAP_DATA):

        FIELD_VAL = (DIG_CAP_DATA & SAIL.DIG_CAP_DATA_VAL) >> SAIL.DIG_CAP_DATA_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DIG_CAP_DATA_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_CAP_DATA_P):

        FIELD_ADR = (DIG_CAP_DATA_P & SAIL.DIG_CAP_DATA_P_ADR) >> SAIL.DIG_CAP_DATA_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class DIG_CONTROL:

    @staticmethod
    def description():
        return ['%7s%14s%12s%16s%12s%8s%12s%10s%13s%13s%7s%11s%12s%16s%18s%13s%14s' % ('DDC_EN', 'XSEG_START_EN', 'TEST_DDS_EN', 'PWR_DEL_COMP_EN', 'PATGEN_SYNC', 'DSP_RST', 'PATGEN_RATE', 'PATGEN_EN', 'TEST_RAMP_EN', 'ARM_DELAY_EN', 'UTP_EN', 'START_MODE', 'CAPTURE_ARM', 'ADC_DATA_INVERT', 'ADC_OVERRANGE_CLR', 'CAPTURE_STOP', 'CAPTURE_START'),'%7s%14s%12s%16s%12s%8s%12s%10s%13s%13s%7s%11s%12s%16s%18s%13s%14s' % ('------', '-------------', '-----------', '---------------', '-----------', '-------', '-----------', '---------', '------------', '------------', '------', '----------', '-----------', '---------------', '-----------------', '------------', '-------------')]

    @staticmethod
    def decode(DIG_CONTROL):

        FIELD_DDC_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_DDC_EN) >> SAIL.DIG_CONTROL_DDC_EN_OFFSET
        FIELD_XSEG_START_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_XSEG_START_EN) >> SAIL.DIG_CONTROL_XSEG_START_EN_OFFSET
        FIELD_TEST_DDS_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_TEST_DDS_EN) >> SAIL.DIG_CONTROL_TEST_DDS_EN_OFFSET
        FIELD_PWR_DEL_COMP_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_PWR_DEL_COMP_EN) >> SAIL.DIG_CONTROL_PWR_DEL_COMP_EN_OFFSET
        FIELD_PATGEN_SYNC = (DIG_CONTROL & SAIL.DIG_CONTROL_PATGEN_SYNC) >> SAIL.DIG_CONTROL_PATGEN_SYNC_OFFSET
        FIELD_DSP_RST = (DIG_CONTROL & SAIL.DIG_CONTROL_DSP_RST) >> SAIL.DIG_CONTROL_DSP_RST_OFFSET
        FIELD_PATGEN_RATE = (DIG_CONTROL & SAIL.DIG_CONTROL_PATGEN_RATE) >> SAIL.DIG_CONTROL_PATGEN_RATE_OFFSET
        FIELD_PATGEN_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_PATGEN_EN) >> SAIL.DIG_CONTROL_PATGEN_EN_OFFSET
        FIELD_TEST_RAMP_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_TEST_RAMP_EN) >> SAIL.DIG_CONTROL_TEST_RAMP_EN_OFFSET
        FIELD_ARM_DELAY_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_ARM_DELAY_EN) >> SAIL.DIG_CONTROL_ARM_DELAY_EN_OFFSET
        FIELD_UTP_EN = (DIG_CONTROL & SAIL.DIG_CONTROL_UTP_EN) >> SAIL.DIG_CONTROL_UTP_EN_OFFSET
        FIELD_START_MODE = (DIG_CONTROL & SAIL.DIG_CONTROL_START_MODE) >> SAIL.DIG_CONTROL_START_MODE_OFFSET
        FIELD_CAPTURE_ARM = (DIG_CONTROL & SAIL.DIG_CONTROL_CAPTURE_ARM) >> SAIL.DIG_CONTROL_CAPTURE_ARM_OFFSET
        FIELD_ADC_DATA_INVERT = (DIG_CONTROL & SAIL.DIG_CONTROL_ADC_DATA_INVERT) >> SAIL.DIG_CONTROL_ADC_DATA_INVERT_OFFSET
        FIELD_ADC_OVERRANGE_CLR = (DIG_CONTROL & SAIL.DIG_CONTROL_ADC_OVERRANGE_CLR) >> SAIL.DIG_CONTROL_ADC_OVERRANGE_CLR_OFFSET
        FIELD_CAPTURE_STOP = (DIG_CONTROL & SAIL.DIG_CONTROL_CAPTURE_STOP) >> SAIL.DIG_CONTROL_CAPTURE_STOP_OFFSET
        FIELD_CAPTURE_START = (DIG_CONTROL & SAIL.DIG_CONTROL_CAPTURE_START) >> SAIL.DIG_CONTROL_CAPTURE_START_OFFSET

        return ['%7s%14s%12s%16s%12s%8s%12s%10s%13s%13s%7s%11s%12s%16s%18s%13s%14s' % (ltoa(FIELD_DDC_EN)[-1:],ltoa(FIELD_XSEG_START_EN)[-1:],ltoa(FIELD_TEST_DDS_EN)[-1:],ltoa(FIELD_PWR_DEL_COMP_EN)[-1:],ltoa(FIELD_PATGEN_SYNC)[-1:],ltoa(FIELD_DSP_RST)[-1:],ltoa(FIELD_PATGEN_RATE)[-1:],ltoa(FIELD_PATGEN_EN)[-1:],ltoa(FIELD_TEST_RAMP_EN)[-1:],ltoa(FIELD_ARM_DELAY_EN)[-1:],ltoa(FIELD_UTP_EN)[-1:],ltoa(FIELD_START_MODE)[-1:],ltoa(FIELD_CAPTURE_ARM)[-1:],ltoa(FIELD_ADC_DATA_INVERT)[-1:],ltoa(FIELD_ADC_OVERRANGE_CLR)[-1:],ltoa(FIELD_CAPTURE_STOP)[-1:],ltoa(FIELD_CAPTURE_START)[-1:])]

################################################################################
#
class DIG_DDR_BIST_CSR:

    @staticmethod
    def description():
        return ['%9s%4s%8s%6s' % ('EDAT_PTR', 'ERR', 'DAT_SEL', 'START'),'%9s%4s%8s%6s' % ('--------', '---', '-------', '-----')]

    @staticmethod
    def decode(DIG_DDR_BIST_CSR):

        FIELD_EDAT_PTR = (DIG_DDR_BIST_CSR & SAIL.DIG_DDR_BIST_CSR_EDAT_PTR) >> SAIL.DIG_DDR_BIST_CSR_EDAT_PTR_OFFSET
        FIELD_ERR = (DIG_DDR_BIST_CSR & SAIL.DIG_DDR_BIST_CSR_ERR) >> SAIL.DIG_DDR_BIST_CSR_ERR_OFFSET
        FIELD_DAT_SEL = (DIG_DDR_BIST_CSR & SAIL.DIG_DDR_BIST_CSR_DAT_SEL) >> SAIL.DIG_DDR_BIST_CSR_DAT_SEL_OFFSET
        FIELD_START = (DIG_DDR_BIST_CSR & SAIL.DIG_DDR_BIST_CSR_START) >> SAIL.DIG_DDR_BIST_CSR_START_OFFSET

        return ['%9s%4s%8s%6s' % (ltoa(FIELD_EDAT_PTR)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_DAT_SEL)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class DIG_DDR_BIST_DPTH:

    @staticmethod
    def description():
        return ['%9s' % ('DEPTH',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_DDR_BIST_DPTH):

        FIELD_DEPTH = (DIG_DDR_BIST_DPTH & SAIL.DIG_DDR_BIST_DPTH_DEPTH) >> SAIL.DIG_DDR_BIST_DPTH_DEPTH_OFFSET

        return ['%9s' % (ltoa(FIELD_DEPTH)[-8:])]

################################################################################
#
class DIG_DDR_BIST_EADR:

    @staticmethod
    def description():
        return ['%9s' % ('ADDR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_DDR_BIST_EADR):

        FIELD_ADDR = (DIG_DDR_BIST_EADR & SAIL.DIG_DDR_BIST_EADR_ADDR) >> SAIL.DIG_DDR_BIST_EADR_ADDR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADDR)[-8:])]

################################################################################
#
class DIG_DDR_BIST_EDAT:

    @staticmethod
    def description():
        return ['%9s' % ('BITS',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_DDR_BIST_EDAT):

        FIELD_BITS = (DIG_DDR_BIST_EDAT & SAIL.DIG_DDR_BIST_EDAT_BITS) >> SAIL.DIG_DDR_BIST_EDAT_BITS_OFFSET

        return ['%9s' % (ltoa(FIELD_BITS)[-8:])]

################################################################################
#
class DIG_DPATH_DEL:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_DPATH_DEL):

        FIELD_VAL = (DIG_DPATH_DEL & SAIL.DIG_DPATH_DEL_VAL) >> SAIL.DIG_DPATH_DEL_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DIG_DSP:

    @staticmethod
    def description():
        return ['%8s%12s%22s%16s%8s%15s%14s%15s' % ('DDC_DBG', 'DDC_TEST_EN', 'ADC_MAX_CODE_DETECTED', 'GAIN_2X_OVF_UNF', 'GAIN_2X', 'FPGA_PWR_DECIM', 'REAL_OR_CMPLX', 'FPGA_DSP_DECIM'),'%8s%12s%22s%16s%8s%15s%14s%15s' % ('-------', '-----------', '---------------------', '---------------', '-------', '--------------', '-------------', '--------------')]

    @staticmethod
    def decode(DIG_DSP):

        FIELD_DDC_DBG = (DIG_DSP & SAIL.DIG_DSP_DDC_DBG) >> SAIL.DIG_DSP_DDC_DBG_OFFSET
        FIELD_DDC_TEST_EN = (DIG_DSP & SAIL.DIG_DSP_DDC_TEST_EN) >> SAIL.DIG_DSP_DDC_TEST_EN_OFFSET
        FIELD_ADC_MAX_CODE_DETECTED = (DIG_DSP & SAIL.DIG_DSP_ADC_MAX_CODE_DETECTED) >> SAIL.DIG_DSP_ADC_MAX_CODE_DETECTED_OFFSET
        FIELD_GAIN_2X_OVF_UNF = (DIG_DSP & SAIL.DIG_DSP_GAIN_2X_OVF_UNF) >> SAIL.DIG_DSP_GAIN_2X_OVF_UNF_OFFSET
        FIELD_GAIN_2X = (DIG_DSP & SAIL.DIG_DSP_GAIN_2X) >> SAIL.DIG_DSP_GAIN_2X_OFFSET
        FIELD_FPGA_PWR_DECIM = (DIG_DSP & SAIL.DIG_DSP_FPGA_PWR_DECIM) >> SAIL.DIG_DSP_FPGA_PWR_DECIM_OFFSET
        FIELD_REAL_OR_CMPLX = (DIG_DSP & SAIL.DIG_DSP_REAL_OR_CMPLX) >> SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET
        FIELD_FPGA_DSP_DECIM = (DIG_DSP & SAIL.DIG_DSP_FPGA_DSP_DECIM) >> SAIL.DIG_DSP_FPGA_DSP_DECIM_OFFSET

        return ['%8s%12s%22s%16s%8s%15s%14s%15s' % (ltoa(FIELD_DDC_DBG)[-1:],ltoa(FIELD_DDC_TEST_EN)[-1:],ltoa(FIELD_ADC_MAX_CODE_DETECTED)[-1:],ltoa(FIELD_GAIN_2X_OVF_UNF)[-1:],ltoa(FIELD_GAIN_2X)[-1:],ltoa(FIELD_FPGA_PWR_DECIM)[-1:],ltoa(FIELD_REAL_OR_CMPLX)[-1:],ltoa(FIELD_FPGA_DSP_DECIM)[-1:])]

################################################################################
#
class DIG_JESD_CLK_FREQ:

    @staticmethod
    def description():
        return ['%8s%5s%8s%7s%7s%7s' % ('CNT_OVF', 'BUSY', 'CLK_DET', 'CNT_RB', 'WINDOW', 'CNT_EN'),'%8s%5s%8s%7s%7s%7s' % ('-------', '----', '-------', '------', '------', '------')]

    @staticmethod
    def decode(DIG_JESD_CLK_FREQ):

        FIELD_CNT_OVF = (DIG_JESD_CLK_FREQ & SAIL.DIG_JESD_CLK_FREQ_CNT_OVF) >> SAIL.DIG_JESD_CLK_FREQ_CNT_OVF_OFFSET
        FIELD_BUSY = (DIG_JESD_CLK_FREQ & SAIL.DIG_JESD_CLK_FREQ_BUSY) >> SAIL.DIG_JESD_CLK_FREQ_BUSY_OFFSET
        FIELD_CLK_DET = (DIG_JESD_CLK_FREQ & SAIL.DIG_JESD_CLK_FREQ_CLK_DET) >> SAIL.DIG_JESD_CLK_FREQ_CLK_DET_OFFSET
        FIELD_CNT_RB = (DIG_JESD_CLK_FREQ & SAIL.DIG_JESD_CLK_FREQ_CNT_RB) >> SAIL.DIG_JESD_CLK_FREQ_CNT_RB_OFFSET
        FIELD_WINDOW = (DIG_JESD_CLK_FREQ & SAIL.DIG_JESD_CLK_FREQ_WINDOW) >> SAIL.DIG_JESD_CLK_FREQ_WINDOW_OFFSET
        FIELD_CNT_EN = (DIG_JESD_CLK_FREQ & SAIL.DIG_JESD_CLK_FREQ_CNT_EN) >> SAIL.DIG_JESD_CLK_FREQ_CNT_EN_OFFSET

        return ['%8s%5s%8s%7s%7s%7s' % (ltoa(FIELD_CNT_OVF)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CLK_DET)[-1:],ltoa(FIELD_CNT_RB)[-4:],ltoa(FIELD_WINDOW)[-2:],ltoa(FIELD_CNT_EN)[-1:])]

################################################################################
#
class DIG_JESD_CSR:

    @staticmethod
    def description():
        return ['%13s%14s%9s' % ('JESD_REG_RST', 'JESD_RST_BUSY', 'JESD_RST'),'%13s%14s%9s' % ('------------', '-------------', '--------')]

    @staticmethod
    def decode(DIG_JESD_CSR):

        FIELD_JESD_REG_RST = (DIG_JESD_CSR & SAIL.DIG_JESD_CSR_JESD_REG_RST) >> SAIL.DIG_JESD_CSR_JESD_REG_RST_OFFSET
        FIELD_JESD_RST_BUSY = (DIG_JESD_CSR & SAIL.DIG_JESD_CSR_JESD_RST_BUSY) >> SAIL.DIG_JESD_CSR_JESD_RST_BUSY_OFFSET
        FIELD_JESD_RST = (DIG_JESD_CSR & SAIL.DIG_JESD_CSR_JESD_RST) >> SAIL.DIG_JESD_CSR_JESD_RST_OFFSET

        return ['%13s%14s%9s' % (ltoa(FIELD_JESD_REG_RST)[-1:],ltoa(FIELD_JESD_RST_BUSY)[-1:],ltoa(FIELD_JESD_RST)[-1:])]

################################################################################
#
class DIG_JESD_INTREG:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_JESD_INTREG):

        FIELD_VAL = (DIG_JESD_INTREG & SAIL.DIG_JESD_INTREG_VAL) >> SAIL.DIG_JESD_INTREG_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_JESD_INTREG_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_JESD_INTREG_P):

        FIELD_ADR = (DIG_JESD_INTREG_P & SAIL.DIG_JESD_INTREG_P_ADR) >> SAIL.DIG_JESD_INTREG_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class DIG_JESD_PHY_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_JESD_PHY_DAT):

        FIELD_VAL = (DIG_JESD_PHY_DAT & SAIL.DIG_JESD_PHY_DAT_VAL) >> SAIL.DIG_JESD_PHY_DAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_JESD_PHY_DAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_JESD_PHY_DAT_P):

        FIELD_ADR = (DIG_JESD_PHY_DAT_P & SAIL.DIG_JESD_PHY_DAT_P_ADR) >> SAIL.DIG_JESD_PHY_DAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class DIG_MEMDAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_MEMDAT):

        FIELD_VAL = (DIG_MEMDAT & SAIL.DIG_MEMDAT_VAL) >> SAIL.DIG_MEMDAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_MEMDAT_P:

    @staticmethod
    def description():
        return ['%9s' % ('ADR',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_MEMDAT_P):

        FIELD_ADR = (DIG_MEMDAT_P & SAIL.DIG_MEMDAT_P_ADR) >> SAIL.DIG_MEMDAT_P_ADR_OFFSET

        return ['%9s' % (ltoa(FIELD_ADR)[-8:])]

################################################################################
#
class DIG_MEM_CSR:

    @staticmethod
    def description():
        return ['%13s%13s%15s%15s%15s%17s%14s%15s%9s%15s' % ('CPU_RW_Q_UNF', 'CPU_RW_Q_OVF', 'CPU_RW_Q_EMPTY', 'CPU_RDAT_Q_UNF', 'CPU_RDAT_Q_OVF', 'CPU_RDAT_Q_EMPTY', 'CPU_COLLISION', 'BIST_COLLISION', 'DDR4_RST', 'DDR4_INIT_DONE'),'%13s%13s%15s%15s%15s%17s%14s%15s%9s%15s' % ('------------', '------------', '--------------', '--------------', '--------------', '----------------', '-------------', '--------------', '--------', '--------------')]

    @staticmethod
    def decode(DIG_MEM_CSR):

        FIELD_CPU_RW_Q_UNF = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_CPU_RW_Q_UNF) >> SAIL.DIG_MEM_CSR_CPU_RW_Q_UNF_OFFSET
        FIELD_CPU_RW_Q_OVF = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_CPU_RW_Q_OVF) >> SAIL.DIG_MEM_CSR_CPU_RW_Q_OVF_OFFSET
        FIELD_CPU_RW_Q_EMPTY = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_CPU_RW_Q_EMPTY) >> SAIL.DIG_MEM_CSR_CPU_RW_Q_EMPTY_OFFSET
        FIELD_CPU_RDAT_Q_UNF = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_CPU_RDAT_Q_UNF) >> SAIL.DIG_MEM_CSR_CPU_RDAT_Q_UNF_OFFSET
        FIELD_CPU_RDAT_Q_OVF = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_CPU_RDAT_Q_OVF) >> SAIL.DIG_MEM_CSR_CPU_RDAT_Q_OVF_OFFSET
        FIELD_CPU_RDAT_Q_EMPTY = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_CPU_RDAT_Q_EMPTY) >> SAIL.DIG_MEM_CSR_CPU_RDAT_Q_EMPTY_OFFSET
        FIELD_CPU_COLLISION = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_CPU_COLLISION) >> SAIL.DIG_MEM_CSR_CPU_COLLISION_OFFSET
        FIELD_BIST_COLLISION = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_BIST_COLLISION) >> SAIL.DIG_MEM_CSR_BIST_COLLISION_OFFSET
        FIELD_DDR4_RST = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_DDR4_RST) >> SAIL.DIG_MEM_CSR_DDR4_RST_OFFSET
        FIELD_DDR4_INIT_DONE = (DIG_MEM_CSR & SAIL.DIG_MEM_CSR_DDR4_INIT_DONE) >> SAIL.DIG_MEM_CSR_DDR4_INIT_DONE_OFFSET

        return ['%13s%13s%15s%15s%15s%17s%14s%15s%9s%15s' % (ltoa(FIELD_CPU_RW_Q_UNF)[-1:],ltoa(FIELD_CPU_RW_Q_OVF)[-1:],ltoa(FIELD_CPU_RW_Q_EMPTY)[-1:],ltoa(FIELD_CPU_RDAT_Q_UNF)[-1:],ltoa(FIELD_CPU_RDAT_Q_OVF)[-1:],ltoa(FIELD_CPU_RDAT_Q_EMPTY)[-1:],ltoa(FIELD_CPU_COLLISION)[-1:],ltoa(FIELD_BIST_COLLISION)[-1:],ltoa(FIELD_DDR4_RST)[-1:],ltoa(FIELD_DDR4_INIT_DONE)[-1:])]

################################################################################
#
class DIG_NUM_AVG_ACT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_NUM_AVG_ACT):

        FIELD_VAL = (DIG_NUM_AVG_ACT & SAIL.DIG_NUM_AVG_ACT_VAL) >> SAIL.DIG_NUM_AVG_ACT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_NUM_AVG_REQ:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_NUM_AVG_REQ):

        FIELD_VAL = (DIG_NUM_AVG_REQ & SAIL.DIG_NUM_AVG_REQ_VAL) >> SAIL.DIG_NUM_AVG_REQ_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DIG_NUM_LOOPS_ACT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_NUM_LOOPS_ACT):

        FIELD_VAL = (DIG_NUM_LOOPS_ACT & SAIL.DIG_NUM_LOOPS_ACT_VAL) >> SAIL.DIG_NUM_LOOPS_ACT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_NUM_LOOPS_REQ:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_NUM_LOOPS_REQ):

        FIELD_VAL = (DIG_NUM_LOOPS_REQ & SAIL.DIG_NUM_LOOPS_REQ_VAL) >> SAIL.DIG_NUM_LOOPS_REQ_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class DIG_PRBS23_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%5s%5s%6s' % ('MODE', 'ERR', 'BUSY', 'STOP', 'START'),'%5s%4s%5s%5s%6s' % ('----', '---', '----', '----', '-----')]

    @staticmethod
    def decode(DIG_PRBS23_CSR):

        FIELD_MODE = (DIG_PRBS23_CSR & SAIL.DIG_PRBS23_CSR_MODE) >> SAIL.DIG_PRBS23_CSR_MODE_OFFSET
        FIELD_ERR = (DIG_PRBS23_CSR & SAIL.DIG_PRBS23_CSR_ERR) >> SAIL.DIG_PRBS23_CSR_ERR_OFFSET
        FIELD_BUSY = (DIG_PRBS23_CSR & SAIL.DIG_PRBS23_CSR_BUSY) >> SAIL.DIG_PRBS23_CSR_BUSY_OFFSET
        FIELD_STOP = (DIG_PRBS23_CSR & SAIL.DIG_PRBS23_CSR_STOP) >> SAIL.DIG_PRBS23_CSR_STOP_OFFSET
        FIELD_START = (DIG_PRBS23_CSR & SAIL.DIG_PRBS23_CSR_START) >> SAIL.DIG_PRBS23_CSR_START_OFFSET

        return ['%5s%4s%5s%5s%6s' % (ltoa(FIELD_MODE)[-1:],ltoa(FIELD_ERR)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_STOP)[-1:],ltoa(FIELD_START)[-1:])]

################################################################################
#
class DIG_PRBS23_ERR_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_PRBS23_ERR_CNT):

        FIELD_VAL = (DIG_PRBS23_ERR_CNT & SAIL.DIG_PRBS23_ERR_CNT_VAL) >> SAIL.DIG_PRBS23_ERR_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_PRBS23_LEN:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_PRBS23_LEN):

        FIELD_VAL = (DIG_PRBS23_LEN & SAIL.DIG_PRBS23_LEN_VAL) >> SAIL.DIG_PRBS23_LEN_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_PWR_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_PWR_DAT):

        FIELD_VAL = (DIG_PWR_DAT & SAIL.DIG_PWR_DAT_VAL) >> SAIL.DIG_PWR_DAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_PWR_DAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_PWR_DAT_P):

        FIELD_ADR = (DIG_PWR_DAT_P & SAIL.DIG_PWR_DAT_P_ADR) >> SAIL.DIG_PWR_DAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class DIG_PWR_HOLDOFF:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_PWR_HOLDOFF):

        FIELD_VAL = (DIG_PWR_HOLDOFF & SAIL.DIG_PWR_HOLDOFF_VAL) >> SAIL.DIG_PWR_HOLDOFF_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_PWR_TRG_CTL:

    @staticmethod
    def description():
        return ['%14s%13s%8s%8s' % ('PWR_TRG_STATE', 'RISE_OR_FALL', 'WINDOW2', 'WINDOW1'),'%14s%13s%8s%8s' % ('-------------', '------------', '-------', '-------')]

    @staticmethod
    def decode(DIG_PWR_TRG_CTL):

        FIELD_PWR_TRG_STATE = (DIG_PWR_TRG_CTL & SAIL.DIG_PWR_TRG_CTL_PWR_TRG_STATE) >> SAIL.DIG_PWR_TRG_CTL_PWR_TRG_STATE_OFFSET
        FIELD_RISE_OR_FALL = (DIG_PWR_TRG_CTL & SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL) >> SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL_OFFSET
        FIELD_WINDOW2 = (DIG_PWR_TRG_CTL & SAIL.DIG_PWR_TRG_CTL_WINDOW2) >> SAIL.DIG_PWR_TRG_CTL_WINDOW2_OFFSET
        FIELD_WINDOW1 = (DIG_PWR_TRG_CTL & SAIL.DIG_PWR_TRG_CTL_WINDOW1) >> SAIL.DIG_PWR_TRG_CTL_WINDOW1_OFFSET

        return ['%14s%13s%8s%8s' % (ltoa(FIELD_PWR_TRG_STATE)[-1:],ltoa(FIELD_RISE_OR_FALL)[-1:],ltoa(FIELD_WINDOW2)[-3:],ltoa(FIELD_WINDOW1)[-3:])]

################################################################################
#
class DIG_PWR_TRG_LVL1:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_PWR_TRG_LVL1):

        FIELD_VAL = (DIG_PWR_TRG_LVL1 & SAIL.DIG_PWR_TRG_LVL1_VAL) >> SAIL.DIG_PWR_TRG_LVL1_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_PWR_TRG_LVL2:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_PWR_TRG_LVL2):

        FIELD_VAL = (DIG_PWR_TRG_LVL2 & SAIL.DIG_PWR_TRG_LVL2_VAL) >> SAIL.DIG_PWR_TRG_LVL2_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_PWR_WINDOW:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_PWR_WINDOW):

        FIELD_VAL = (DIG_PWR_WINDOW & SAIL.DIG_PWR_WINDOW_VAL) >> SAIL.DIG_PWR_WINDOW_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_REORDER_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_REORDER_DAT):

        FIELD_VAL = (DIG_REORDER_DAT & SAIL.DIG_REORDER_DAT_VAL) >> SAIL.DIG_REORDER_DAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_REORDER_DAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_REORDER_DAT_P):

        FIELD_ADR = (DIG_REORDER_DAT_P & SAIL.DIG_REORDER_DAT_P_ADR) >> SAIL.DIG_REORDER_DAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-1:])]

################################################################################
#
class DIG_SPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%4s%5s%8s%5s%11s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'SFL', 'MODE', 'GLBL_OE', 'PORT', 'HALF_SPEED', 'SPEED'),'%5s%4s%7s%7s%7s%4s%5s%8s%5s%11s%6s' % ('----', '---', '------', '------', '------', '---', '----', '-------', '----', '----------', '-----')]

    @staticmethod
    def decode(DIG_SPI_CSR):

        FIELD_BUSY = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_BUSY) >> SAIL.DIG_SPI_CSR_BUSY_OFFSET
        FIELD_SM = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_SM) >> SAIL.DIG_SPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_RD_PTR) >> SAIL.DIG_SPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_RD_ERR) >> SAIL.DIG_SPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_WR_ERR) >> SAIL.DIG_SPI_CSR_WR_ERR_OFFSET
        FIELD_SFL = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_SFL) >> SAIL.DIG_SPI_CSR_SFL_OFFSET
        FIELD_MODE = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_MODE) >> SAIL.DIG_SPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_GLBL_OE) >> SAIL.DIG_SPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_PORT) >> SAIL.DIG_SPI_CSR_PORT_OFFSET
        FIELD_HALF_SPEED = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_HALF_SPEED) >> SAIL.DIG_SPI_CSR_HALF_SPEED_OFFSET
        FIELD_SPEED = (DIG_SPI_CSR & SAIL.DIG_SPI_CSR_SPEED) >> SAIL.DIG_SPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%4s%5s%8s%5s%11s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SFL)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_HALF_SPEED)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class DIG_SPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_SPI_RD):

        FIELD_DAT = (DIG_SPI_RD & SAIL.DIG_SPI_RD_DAT) >> SAIL.DIG_SPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DIG_SPI_RD_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_SPI_RD_DMA):

        FIELD_DAT = (DIG_SPI_RD_DMA & SAIL.DIG_SPI_RD_DMA_DAT) >> SAIL.DIG_SPI_RD_DMA_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class DIG_SPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(DIG_SPI_WR):

        FIELD_RD_RST = (DIG_SPI_WR & SAIL.DIG_SPI_WR_RD_RST) >> SAIL.DIG_SPI_WR_RD_RST_OFFSET
        FIELD_CS = (DIG_SPI_WR & SAIL.DIG_SPI_WR_CS) >> SAIL.DIG_SPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (DIG_SPI_WR & SAIL.DIG_SPI_WR_SHFT_CNT) >> SAIL.DIG_SPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (DIG_SPI_WR & SAIL.DIG_SPI_WR_BYTE2) >> SAIL.DIG_SPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (DIG_SPI_WR & SAIL.DIG_SPI_WR_BYTE1) >> SAIL.DIG_SPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (DIG_SPI_WR & SAIL.DIG_SPI_WR_BYTE0) >> SAIL.DIG_SPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class DIG_STATUS:

    @staticmethod
    def description():
        return ['%13s%16s%14s%14s%13s' % ('MEMORY_STATE', 'DFA_CLK_PRESENT', 'CAPTURE_STATE', 'ADC_OVERRANGE', 'CAPTURE_BUSY'),'%13s%16s%14s%14s%13s' % ('------------', '---------------', '-------------', '-------------', '------------')]

    @staticmethod
    def decode(DIG_STATUS):

        FIELD_MEMORY_STATE = (DIG_STATUS & SAIL.DIG_STATUS_MEMORY_STATE) >> SAIL.DIG_STATUS_MEMORY_STATE_OFFSET
        FIELD_DFA_CLK_PRESENT = (DIG_STATUS & SAIL.DIG_STATUS_DFA_CLK_PRESENT) >> SAIL.DIG_STATUS_DFA_CLK_PRESENT_OFFSET
        FIELD_CAPTURE_STATE = (DIG_STATUS & SAIL.DIG_STATUS_CAPTURE_STATE) >> SAIL.DIG_STATUS_CAPTURE_STATE_OFFSET
        FIELD_ADC_OVERRANGE = (DIG_STATUS & SAIL.DIG_STATUS_ADC_OVERRANGE) >> SAIL.DIG_STATUS_ADC_OVERRANGE_OFFSET
        FIELD_CAPTURE_BUSY = (DIG_STATUS & SAIL.DIG_STATUS_CAPTURE_BUSY) >> SAIL.DIG_STATUS_CAPTURE_BUSY_OFFSET

        return ['%13s%16s%14s%14s%13s' % (ltoa(FIELD_MEMORY_STATE)[-1:],ltoa(FIELD_DFA_CLK_PRESENT)[-1:],ltoa(FIELD_CAPTURE_STATE)[-1:],ltoa(FIELD_ADC_OVERRANGE)[-1:],ltoa(FIELD_CAPTURE_BUSY)[-1:])]

################################################################################
#
class DIG_SYNC_BUS:

    @staticmethod
    def description():
        return ['%12s%13s%11s' % ('STOP_ENABLE', 'START_ENABLE', 'ARM_ENABLE'),'%12s%13s%11s' % ('-----------', '------------', '----------')]

    @staticmethod
    def decode(DIG_SYNC_BUS):

        FIELD_STOP_ENABLE = (DIG_SYNC_BUS & SAIL.DIG_SYNC_BUS_STOP_ENABLE) >> SAIL.DIG_SYNC_BUS_STOP_ENABLE_OFFSET
        FIELD_START_ENABLE = (DIG_SYNC_BUS & SAIL.DIG_SYNC_BUS_START_ENABLE) >> SAIL.DIG_SYNC_BUS_START_ENABLE_OFFSET
        FIELD_ARM_ENABLE = (DIG_SYNC_BUS & SAIL.DIG_SYNC_BUS_ARM_ENABLE) >> SAIL.DIG_SYNC_BUS_ARM_ENABLE_OFFSET

        return ['%12s%13s%11s' % (ltoa(FIELD_STOP_ENABLE)[-1:],ltoa(FIELD_START_ENABLE)[-1:],ltoa(FIELD_ARM_ENABLE)[-1:])]

################################################################################
#
class DIG_TEST_AUX:

    @staticmethod
    def description():
        return ['%16s%16s%14s%14s%17s%16s' % ('UTP_FIRST_SAMP2', 'UTP_FIRST_SAMP1', 'BLOCK2_BYPASS', 'TEST_DDS_MODE', 'PWR_MEASURE_TEST', 'PATGEN_RATE_EXT'),'%16s%16s%14s%14s%17s%16s' % ('---------------', '---------------', '-------------', '-------------', '----------------', '---------------')]

    @staticmethod
    def decode(DIG_TEST_AUX):

        FIELD_UTP_FIRST_SAMP2 = (DIG_TEST_AUX & SAIL.DIG_TEST_AUX_UTP_FIRST_SAMP2) >> SAIL.DIG_TEST_AUX_UTP_FIRST_SAMP2_OFFSET
        FIELD_UTP_FIRST_SAMP1 = (DIG_TEST_AUX & SAIL.DIG_TEST_AUX_UTP_FIRST_SAMP1) >> SAIL.DIG_TEST_AUX_UTP_FIRST_SAMP1_OFFSET
        FIELD_BLOCK2_BYPASS = (DIG_TEST_AUX & SAIL.DIG_TEST_AUX_BLOCK2_BYPASS) >> SAIL.DIG_TEST_AUX_BLOCK2_BYPASS_OFFSET
        FIELD_TEST_DDS_MODE = (DIG_TEST_AUX & SAIL.DIG_TEST_AUX_TEST_DDS_MODE) >> SAIL.DIG_TEST_AUX_TEST_DDS_MODE_OFFSET
        FIELD_PWR_MEASURE_TEST = (DIG_TEST_AUX & SAIL.DIG_TEST_AUX_PWR_MEASURE_TEST) >> SAIL.DIG_TEST_AUX_PWR_MEASURE_TEST_OFFSET
        FIELD_PATGEN_RATE_EXT = (DIG_TEST_AUX & SAIL.DIG_TEST_AUX_PATGEN_RATE_EXT) >> SAIL.DIG_TEST_AUX_PATGEN_RATE_EXT_OFFSET

        return ['%16s%16s%14s%14s%17s%16s' % (ltoa(FIELD_UTP_FIRST_SAMP2)[-1:],ltoa(FIELD_UTP_FIRST_SAMP1)[-1:],ltoa(FIELD_BLOCK2_BYPASS)[-1:],ltoa(FIELD_TEST_DDS_MODE)[-1:],ltoa(FIELD_PWR_MEASURE_TEST)[-1:],ltoa(FIELD_PATGEN_RATE_EXT)[-1:])]

################################################################################
#
class DIG_TEST_DDS_CTL:

    @staticmethod
    def description():
        return ['%10s' % ('PHASE_INC',),'%10s' % ('---------',)]

    @staticmethod
    def decode(DIG_TEST_DDS_CTL):

        FIELD_PHASE_INC = (DIG_TEST_DDS_CTL & SAIL.DIG_TEST_DDS_CTL_PHASE_INC) >> SAIL.DIG_TEST_DDS_CTL_PHASE_INC_OFFSET

        return ['%10s' % (ltoa(FIELD_PHASE_INC)[-8:])]

################################################################################
#
class DIG_TEST_RAMP_GEN:

    @staticmethod
    def description():
        return ['%16s%10s' % ('SAMPLES_PER_CLK', 'INCREMENT'),'%16s%10s' % ('---------------', '---------')]

    @staticmethod
    def decode(DIG_TEST_RAMP_GEN):

        FIELD_SAMPLES_PER_CLK = (DIG_TEST_RAMP_GEN & SAIL.DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK) >> SAIL.DIG_TEST_RAMP_GEN_SAMPLES_PER_CLK_OFFSET
        FIELD_INCREMENT = (DIG_TEST_RAMP_GEN & SAIL.DIG_TEST_RAMP_GEN_INCREMENT) >> SAIL.DIG_TEST_RAMP_GEN_INCREMENT_OFFSET

        return ['%16s%10s' % (ltoa(FIELD_SAMPLES_PER_CLK)[-1:],ltoa(FIELD_INCREMENT)[-1:])]

################################################################################
#
class DIG_TRG_CPU_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_TRG_CPU_CNT):

        FIELD_VAL = (DIG_TRG_CPU_CNT & SAIL.DIG_TRG_CPU_CNT_VAL) >> SAIL.DIG_TRG_CPU_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_TRG_LOG_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_TRG_LOG_CNT):

        FIELD_VAL = (DIG_TRG_LOG_CNT & SAIL.DIG_TRG_LOG_CNT_VAL) >> SAIL.DIG_TRG_LOG_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_TRG_LOG_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_TRG_LOG_DAT):

        FIELD_VAL = (DIG_TRG_LOG_DAT & SAIL.DIG_TRG_LOG_DAT_VAL) >> SAIL.DIG_TRG_LOG_DAT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_TRG_LOG_DAT_P:

    @staticmethod
    def description():
        return ['%4s' % ('ADR',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_TRG_LOG_DAT_P):

        FIELD_ADR = (DIG_TRG_LOG_DAT_P & SAIL.DIG_TRG_LOG_DAT_P_ADR) >> SAIL.DIG_TRG_LOG_DAT_P_ADR_OFFSET

        return ['%4s' % (ltoa(FIELD_ADR)[-3:])]

################################################################################
#
class DIG_TRG_NEG_DEL:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(DIG_TRG_NEG_DEL):

        FIELD_VAL = (DIG_TRG_NEG_DEL & SAIL.DIG_TRG_NEG_DEL_VAL) >> SAIL.DIG_TRG_NEG_DEL_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class DIG_TRG_POS_DEL:

    @staticmethod
    def description():
        return ['%7s' % ('VAL',),'%7s' % ('------',)]

    @staticmethod
    def decode(DIG_TRG_POS_DEL):

        FIELD_VAL = (DIG_TRG_POS_DEL & SAIL.DIG_TRG_POS_DEL_VAL) >> SAIL.DIG_TRG_POS_DEL_VAL_OFFSET

        return ['%7s' % (ltoa(FIELD_VAL)[-6:])]

################################################################################
#
class DIG_TRG_PWR_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_TRG_PWR_CNT):

        FIELD_VAL = (DIG_TRG_PWR_CNT & SAIL.DIG_TRG_PWR_CNT_VAL) >> SAIL.DIG_TRG_PWR_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_TRG_SYNC_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_TRG_SYNC_CNT):

        FIELD_VAL = (DIG_TRG_SYNC_CNT & SAIL.DIG_TRG_SYNC_CNT_VAL) >> SAIL.DIG_TRG_SYNC_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_TUNE_H:

    @staticmethod
    def description():
        return ['%5s' % ('DATH',),'%5s' % ('----',)]

    @staticmethod
    def decode(DIG_TUNE_H):

        FIELD_DATH = (DIG_TUNE_H & SAIL.DIG_TUNE_H_DATH) >> SAIL.DIG_TUNE_H_DATH_OFFSET

        return ['%5s' % (ltoa(FIELD_DATH)[-4:])]

################################################################################
#
class DIG_TUNE_L:

    @staticmethod
    def description():
        return ['%9s' % ('DATL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_TUNE_L):

        FIELD_DATL = (DIG_TUNE_L & SAIL.DIG_TUNE_L_DATL) >> SAIL.DIG_TUNE_L_DATL_OFFSET

        return ['%9s' % (ltoa(FIELD_DATL)[-8:])]

################################################################################
#
class DIG_UTP_CSR:

    @staticmethod
    def description():
        return ['%20s%13s%14s%14s%15s%14s%12s' % ('UTP_READ_WHILE_IDLE', 'UTP_READ_RDY', 'UTP_READ_BUSY', 'UTP_READ_STOP', 'UTP_READ_START', 'UTP_READ_PORT', 'UTP_READ_CH'),'%20s%13s%14s%14s%15s%14s%12s' % ('-------------------', '------------', '-------------', '-------------', '--------------', '-------------', '-----------')]

    @staticmethod
    def decode(DIG_UTP_CSR):

        FIELD_UTP_READ_WHILE_IDLE = (DIG_UTP_CSR & SAIL.DIG_UTP_CSR_UTP_READ_WHILE_IDLE) >> SAIL.DIG_UTP_CSR_UTP_READ_WHILE_IDLE_OFFSET
        FIELD_UTP_READ_RDY = (DIG_UTP_CSR & SAIL.DIG_UTP_CSR_UTP_READ_RDY) >> SAIL.DIG_UTP_CSR_UTP_READ_RDY_OFFSET
        FIELD_UTP_READ_BUSY = (DIG_UTP_CSR & SAIL.DIG_UTP_CSR_UTP_READ_BUSY) >> SAIL.DIG_UTP_CSR_UTP_READ_BUSY_OFFSET
        FIELD_UTP_READ_STOP = (DIG_UTP_CSR & SAIL.DIG_UTP_CSR_UTP_READ_STOP) >> SAIL.DIG_UTP_CSR_UTP_READ_STOP_OFFSET
        FIELD_UTP_READ_START = (DIG_UTP_CSR & SAIL.DIG_UTP_CSR_UTP_READ_START) >> SAIL.DIG_UTP_CSR_UTP_READ_START_OFFSET
        FIELD_UTP_READ_PORT = (DIG_UTP_CSR & SAIL.DIG_UTP_CSR_UTP_READ_PORT) >> SAIL.DIG_UTP_CSR_UTP_READ_PORT_OFFSET
        FIELD_UTP_READ_CH = (DIG_UTP_CSR & SAIL.DIG_UTP_CSR_UTP_READ_CH) >> SAIL.DIG_UTP_CSR_UTP_READ_CH_OFFSET

        return ['%20s%13s%14s%14s%15s%14s%12s' % (ltoa(FIELD_UTP_READ_WHILE_IDLE)[-1:],ltoa(FIELD_UTP_READ_RDY)[-1:],ltoa(FIELD_UTP_READ_BUSY)[-1:],ltoa(FIELD_UTP_READ_STOP)[-1:],ltoa(FIELD_UTP_READ_START)[-1:],ltoa(FIELD_UTP_READ_PORT)[-1:],ltoa(FIELD_UTP_READ_CH)[-1:])]

################################################################################
#
class DIG_UTP_DATA:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_UTP_DATA):

        FIELD_VAL = (DIG_UTP_DATA & SAIL.DIG_UTP_DATA_VAL) >> SAIL.DIG_UTP_DATA_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_UTP_DBG:

    @staticmethod
    def description():
        return ['%12s%11s%11s%15s%15s%16s%15s%16s%16s%17s%16s%16s%16s%17s%16s%15s%15s%16s%15s%15s%15s%16s%15s' % ('RDREQ_STATE', 'PPWR_STATE', 'PPRD_STATE', 'SEGWR_FIFO_OVF', 'SEGWR_FIFO_UNF', 'SEGWR_FIFO_FULL', 'SEGWR_FIFO_EMP', 'PPWR_FIFO_1_OVF', 'PPWR_FIFO_1_UNF', 'PPWR_FIFO_1_FULL', 'PPWR_FIFO_1_EMP', 'PPWR_FIFO_2_OVF', 'PPWR_FIFO_2_UNF', 'PPWR_FIFO_2_FULL', 'PPWR_FIFO_2_EMP', 'RDRET_FIFO_OVF', 'RDRET_FIFO_UNF', 'RDRET_FIFO_FULL', 'RDRET_FIFO_EMP', 'RDREQ_FIFO_OVF', 'RDREQ_FIFO_UNF', 'RDREQ_FIFO_FULL', 'RDREQ_FIFO_EMP'),'%12s%11s%11s%15s%15s%16s%15s%16s%16s%17s%16s%16s%16s%17s%16s%15s%15s%16s%15s%15s%15s%16s%15s' % ('-----------', '----------', '----------', '--------------', '--------------', '---------------', '--------------', '---------------', '---------------', '----------------', '---------------', '---------------', '---------------', '----------------', '---------------', '--------------', '--------------', '---------------', '--------------', '--------------', '--------------', '---------------', '--------------')]

    @staticmethod
    def decode(DIG_UTP_DBG):

        FIELD_RDREQ_STATE = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDREQ_STATE) >> SAIL.DIG_UTP_DBG_RDREQ_STATE_OFFSET
        FIELD_PPWR_STATE = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_STATE) >> SAIL.DIG_UTP_DBG_PPWR_STATE_OFFSET
        FIELD_PPRD_STATE = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPRD_STATE) >> SAIL.DIG_UTP_DBG_PPRD_STATE_OFFSET
        FIELD_SEGWR_FIFO_OVF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_SEGWR_FIFO_OVF) >> SAIL.DIG_UTP_DBG_SEGWR_FIFO_OVF_OFFSET
        FIELD_SEGWR_FIFO_UNF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_SEGWR_FIFO_UNF) >> SAIL.DIG_UTP_DBG_SEGWR_FIFO_UNF_OFFSET
        FIELD_SEGWR_FIFO_FULL = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_SEGWR_FIFO_FULL) >> SAIL.DIG_UTP_DBG_SEGWR_FIFO_FULL_OFFSET
        FIELD_SEGWR_FIFO_EMP = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_SEGWR_FIFO_EMP) >> SAIL.DIG_UTP_DBG_SEGWR_FIFO_EMP_OFFSET
        FIELD_PPWR_FIFO_1_OVF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_1_OVF) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_1_OVF_OFFSET
        FIELD_PPWR_FIFO_1_UNF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_1_UNF) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_1_UNF_OFFSET
        FIELD_PPWR_FIFO_1_FULL = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_1_FULL) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_1_FULL_OFFSET
        FIELD_PPWR_FIFO_1_EMP = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_1_EMP) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_1_EMP_OFFSET
        FIELD_PPWR_FIFO_2_OVF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_2_OVF) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_2_OVF_OFFSET
        FIELD_PPWR_FIFO_2_UNF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_2_UNF) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_2_UNF_OFFSET
        FIELD_PPWR_FIFO_2_FULL = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_2_FULL) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_2_FULL_OFFSET
        FIELD_PPWR_FIFO_2_EMP = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_PPWR_FIFO_2_EMP) >> SAIL.DIG_UTP_DBG_PPWR_FIFO_2_EMP_OFFSET
        FIELD_RDRET_FIFO_OVF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDRET_FIFO_OVF) >> SAIL.DIG_UTP_DBG_RDRET_FIFO_OVF_OFFSET
        FIELD_RDRET_FIFO_UNF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDRET_FIFO_UNF) >> SAIL.DIG_UTP_DBG_RDRET_FIFO_UNF_OFFSET
        FIELD_RDRET_FIFO_FULL = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDRET_FIFO_FULL) >> SAIL.DIG_UTP_DBG_RDRET_FIFO_FULL_OFFSET
        FIELD_RDRET_FIFO_EMP = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDRET_FIFO_EMP) >> SAIL.DIG_UTP_DBG_RDRET_FIFO_EMP_OFFSET
        FIELD_RDREQ_FIFO_OVF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDREQ_FIFO_OVF) >> SAIL.DIG_UTP_DBG_RDREQ_FIFO_OVF_OFFSET
        FIELD_RDREQ_FIFO_UNF = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDREQ_FIFO_UNF) >> SAIL.DIG_UTP_DBG_RDREQ_FIFO_UNF_OFFSET
        FIELD_RDREQ_FIFO_FULL = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDREQ_FIFO_FULL) >> SAIL.DIG_UTP_DBG_RDREQ_FIFO_FULL_OFFSET
        FIELD_RDREQ_FIFO_EMP = (DIG_UTP_DBG & SAIL.DIG_UTP_DBG_RDREQ_FIFO_EMP) >> SAIL.DIG_UTP_DBG_RDREQ_FIFO_EMP_OFFSET

        return ['%12s%11s%11s%15s%15s%16s%15s%16s%16s%17s%16s%16s%16s%17s%16s%15s%15s%16s%15s%15s%15s%16s%15s' % (ltoa(FIELD_RDREQ_STATE)[-1:],ltoa(FIELD_PPWR_STATE)[-1:],ltoa(FIELD_PPRD_STATE)[-1:],ltoa(FIELD_SEGWR_FIFO_OVF)[-1:],ltoa(FIELD_SEGWR_FIFO_UNF)[-1:],ltoa(FIELD_SEGWR_FIFO_FULL)[-1:],ltoa(FIELD_SEGWR_FIFO_EMP)[-1:],ltoa(FIELD_PPWR_FIFO_1_OVF)[-1:],ltoa(FIELD_PPWR_FIFO_1_UNF)[-1:],ltoa(FIELD_PPWR_FIFO_1_FULL)[-1:],ltoa(FIELD_PPWR_FIFO_1_EMP)[-1:],ltoa(FIELD_PPWR_FIFO_2_OVF)[-1:],ltoa(FIELD_PPWR_FIFO_2_UNF)[-1:],ltoa(FIELD_PPWR_FIFO_2_FULL)[-1:],ltoa(FIELD_PPWR_FIFO_2_EMP)[-1:],ltoa(FIELD_RDRET_FIFO_OVF)[-1:],ltoa(FIELD_RDRET_FIFO_UNF)[-1:],ltoa(FIELD_RDRET_FIFO_FULL)[-1:],ltoa(FIELD_RDRET_FIFO_EMP)[-1:],ltoa(FIELD_RDREQ_FIFO_OVF)[-1:],ltoa(FIELD_RDREQ_FIFO_UNF)[-1:],ltoa(FIELD_RDREQ_FIFO_FULL)[-1:],ltoa(FIELD_RDREQ_FIFO_EMP)[-1:])]

################################################################################
#
class DIG_UTP_DBG2:

    @staticmethod
    def description():
        return ['%21s%21s%13s%13s%14s%13s' % ('CAP_START_SAMP_CH3_4', 'CAP_START_SAMP_CH1_2', 'DFA_FIFO_OVF', 'DFA_FIFO_UNF', 'DFA_FIFO_FULL', 'DFA_FIFO_EMP'),'%21s%21s%13s%13s%14s%13s' % ('--------------------', '--------------------', '------------', '------------', '-------------', '------------')]

    @staticmethod
    def decode(DIG_UTP_DBG2):

        FIELD_CAP_START_SAMP_CH3_4 = (DIG_UTP_DBG2 & SAIL.DIG_UTP_DBG2_CAP_START_SAMP_CH3_4) >> SAIL.DIG_UTP_DBG2_CAP_START_SAMP_CH3_4_OFFSET
        FIELD_CAP_START_SAMP_CH1_2 = (DIG_UTP_DBG2 & SAIL.DIG_UTP_DBG2_CAP_START_SAMP_CH1_2) >> SAIL.DIG_UTP_DBG2_CAP_START_SAMP_CH1_2_OFFSET
        FIELD_DFA_FIFO_OVF = (DIG_UTP_DBG2 & SAIL.DIG_UTP_DBG2_DFA_FIFO_OVF) >> SAIL.DIG_UTP_DBG2_DFA_FIFO_OVF_OFFSET
        FIELD_DFA_FIFO_UNF = (DIG_UTP_DBG2 & SAIL.DIG_UTP_DBG2_DFA_FIFO_UNF) >> SAIL.DIG_UTP_DBG2_DFA_FIFO_UNF_OFFSET
        FIELD_DFA_FIFO_FULL = (DIG_UTP_DBG2 & SAIL.DIG_UTP_DBG2_DFA_FIFO_FULL) >> SAIL.DIG_UTP_DBG2_DFA_FIFO_FULL_OFFSET
        FIELD_DFA_FIFO_EMP = (DIG_UTP_DBG2 & SAIL.DIG_UTP_DBG2_DFA_FIFO_EMP) >> SAIL.DIG_UTP_DBG2_DFA_FIFO_EMP_OFFSET

        return ['%21s%21s%13s%13s%14s%13s' % (ltoa(FIELD_CAP_START_SAMP_CH3_4)[-1:],ltoa(FIELD_CAP_START_SAMP_CH1_2)[-1:],ltoa(FIELD_DFA_FIFO_OVF)[-1:],ltoa(FIELD_DFA_FIFO_UNF)[-1:],ltoa(FIELD_DFA_FIFO_FULL)[-1:],ltoa(FIELD_DFA_FIFO_EMP)[-1:])]

################################################################################
#
class DIG_UTP_MULT_FAC0:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_UTP_MULT_FAC0):

        FIELD_VAL = (DIG_UTP_MULT_FAC0 & SAIL.DIG_UTP_MULT_FAC0_VAL) >> SAIL.DIG_UTP_MULT_FAC0_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_UTP_MULT_FAC1:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_UTP_MULT_FAC1):

        FIELD_VAL = (DIG_UTP_MULT_FAC1 & SAIL.DIG_UTP_MULT_FAC1_VAL) >> SAIL.DIG_UTP_MULT_FAC1_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_UTP_PERIOD:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_UTP_PERIOD):

        FIELD_VAL = (DIG_UTP_PERIOD & SAIL.DIG_UTP_PERIOD_VAL) >> SAIL.DIG_UTP_PERIOD_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_UTP_RDREQ_CNT:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_UTP_RDREQ_CNT):

        FIELD_VAL = (DIG_UTP_RDREQ_CNT & SAIL.DIG_UTP_RDREQ_CNT_VAL) >> SAIL.DIG_UTP_RDREQ_CNT_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_UTP_SAMPLES:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_UTP_SAMPLES):

        FIELD_VAL = (DIG_UTP_SAMPLES & SAIL.DIG_UTP_SAMPLES_VAL) >> SAIL.DIG_UTP_SAMPLES_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_UTP_START_ADR:

    @staticmethod
    def description():
        return ['%9s' % ('VAL',),'%9s' % ('--------',)]

    @staticmethod
    def decode(DIG_UTP_START_ADR):

        FIELD_VAL = (DIG_UTP_START_ADR & SAIL.DIG_UTP_START_ADR_VAL) >> SAIL.DIG_UTP_START_ADR_VAL_OFFSET

        return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

################################################################################
#
class DIG_XSEG_CTL:

    @staticmethod
    def description():
        return ['%7s%14s%12s%12s%12s%12s%9s%17s%13s' % ('DDC_EN', 'SYSREF_RST_EN', 'SL2SL_1_VAL', 'SL2SL_0_VAL', 'SL2SL_1_DRV', 'SL2SL_0_DRV', 'UTP_SYNC', 'START_MASTER_SRC', 'START_MASTER'),'%7s%14s%12s%12s%12s%12s%9s%17s%13s' % ('------', '-------------', '-----------', '-----------', '-----------', '-----------', '--------', '----------------', '------------')]

    @staticmethod
    def decode(DIG_XSEG_CTL):

        FIELD_DDC_EN = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_DDC_EN) >> SAIL.DIG_XSEG_CTL_DDC_EN_OFFSET
        FIELD_SYSREF_RST_EN = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_SYSREF_RST_EN) >> SAIL.DIG_XSEG_CTL_SYSREF_RST_EN_OFFSET
        FIELD_SL2SL_1_VAL = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_SL2SL_1_VAL) >> SAIL.DIG_XSEG_CTL_SL2SL_1_VAL_OFFSET
        FIELD_SL2SL_0_VAL = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_SL2SL_0_VAL) >> SAIL.DIG_XSEG_CTL_SL2SL_0_VAL_OFFSET
        FIELD_SL2SL_1_DRV = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_SL2SL_1_DRV) >> SAIL.DIG_XSEG_CTL_SL2SL_1_DRV_OFFSET
        FIELD_SL2SL_0_DRV = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_SL2SL_0_DRV) >> SAIL.DIG_XSEG_CTL_SL2SL_0_DRV_OFFSET
        FIELD_UTP_SYNC = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_UTP_SYNC) >> SAIL.DIG_XSEG_CTL_UTP_SYNC_OFFSET
        FIELD_START_MASTER_SRC = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_START_MASTER_SRC) >> SAIL.DIG_XSEG_CTL_START_MASTER_SRC_OFFSET
        FIELD_START_MASTER = (DIG_XSEG_CTL & SAIL.DIG_XSEG_CTL_START_MASTER) >> SAIL.DIG_XSEG_CTL_START_MASTER_OFFSET

        return ['%7s%14s%12s%12s%12s%12s%9s%17s%13s' % (ltoa(FIELD_DDC_EN)[-1:],ltoa(FIELD_SYSREF_RST_EN)[-1:],ltoa(FIELD_SL2SL_1_VAL)[-1:],ltoa(FIELD_SL2SL_0_VAL)[-1:],ltoa(FIELD_SL2SL_1_DRV)[-1:],ltoa(FIELD_SL2SL_0_DRV)[-1:],ltoa(FIELD_UTP_SYNC)[-1:],ltoa(FIELD_START_MASTER_SRC)[-1:],ltoa(FIELD_START_MASTER)[-1:])]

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

        FIELD_ALGN_EN = (EVRDBG & SAIL.EVRDBG_ALGN_EN) >> SAIL.EVRDBG_ALGN_EN_OFFSET
        FIELD_FRC = (EVRDBG & SAIL.EVRDBG_FRC) >> SAIL.EVRDBG_FRC_OFFSET
        FIELD_XDAT = (EVRDBG & SAIL.EVRDBG_XDAT) >> SAIL.EVRDBG_XDAT_OFFSET
        FIELD_FAIL = (EVRDBG & SAIL.EVRDBG_FAIL) >> SAIL.EVRDBG_FAIL_OFFSET
        FIELD_OPC = (EVRDBG & SAIL.EVRDBG_OPC) >> SAIL.EVRDBG_OPC_OFFSET
        FIELD_OPR = (EVRDBG & SAIL.EVRDBG_OPR) >> SAIL.EVRDBG_OPR_OFFSET
        FIELD_EV = (EVRDBG & SAIL.EVRDBG_EV) >> SAIL.EVRDBG_EV_OFFSET

        return ['%8s%4s%5s%5s%4s%4s%4s' % (ltoa(FIELD_ALGN_EN)[-1:],ltoa(FIELD_FRC)[-1:],ltoa(FIELD_XDAT)[-2:],ltoa(FIELD_FAIL)[-1:],ltoa(FIELD_OPC)[-1:],ltoa(FIELD_OPR)[-2:],ltoa(FIELD_EV)[-2:])]

################################################################################
#
class EVRGEN:

    @staticmethod
    def description():
        return ['%6s%5s%4s%4s' % ('FLDBG', 'DONE', 'LEV', 'EV'),'%6s%5s%4s%4s' % ('-----', '----', '---', '---')]

    @staticmethod
    def decode(EVRGEN):

        FIELD_FLDBG = (EVRGEN & SAIL.EVRGEN_FLDBG) >> SAIL.EVRGEN_FLDBG_OFFSET
        FIELD_DONE = (EVRGEN & SAIL.EVRGEN_DONE) >> SAIL.EVRGEN_DONE_OFFSET
        FIELD_LEV = (EVRGEN & SAIL.EVRGEN_LEV) >> SAIL.EVRGEN_LEV_OFFSET
        FIELD_EV = (EVRGEN & SAIL.EVRGEN_EV) >> SAIL.EVRGEN_EV_OFFSET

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
class FLASH_SPI_CSR:

    @staticmethod
    def description():
        return ['%5s%4s%7s%7s%7s%5s%8s%5s%6s' % ('BUSY', 'SM', 'RD_PTR', 'RD_ERR', 'WR_ERR', 'MODE', 'GLBL_OE', 'PORT', 'SPEED'),'%5s%4s%7s%7s%7s%5s%8s%5s%6s' % ('----', '---', '------', '------', '------', '----', '-------', '----', '-----')]

    @staticmethod
    def decode(FLASH_SPI_CSR):

        FIELD_BUSY = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_BUSY) >> SAIL.FLASH_SPI_CSR_BUSY_OFFSET
        FIELD_SM = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_SM) >> SAIL.FLASH_SPI_CSR_SM_OFFSET
        FIELD_RD_PTR = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_RD_PTR) >> SAIL.FLASH_SPI_CSR_RD_PTR_OFFSET
        FIELD_RD_ERR = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_RD_ERR) >> SAIL.FLASH_SPI_CSR_RD_ERR_OFFSET
        FIELD_WR_ERR = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_WR_ERR) >> SAIL.FLASH_SPI_CSR_WR_ERR_OFFSET
        FIELD_MODE = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_MODE) >> SAIL.FLASH_SPI_CSR_MODE_OFFSET
        FIELD_GLBL_OE = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_GLBL_OE) >> SAIL.FLASH_SPI_CSR_GLBL_OE_OFFSET
        FIELD_PORT = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_PORT) >> SAIL.FLASH_SPI_CSR_PORT_OFFSET
        FIELD_SPEED = (FLASH_SPI_CSR & SAIL.FLASH_SPI_CSR_SPEED) >> SAIL.FLASH_SPI_CSR_SPEED_OFFSET

        return ['%5s%4s%7s%7s%7s%5s%8s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_MODE)[-1:],ltoa(FIELD_GLBL_OE)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

################################################################################
#
class FLASH_SPI_RD:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(FLASH_SPI_RD):

        FIELD_DAT = (FLASH_SPI_RD & SAIL.FLASH_SPI_RD_DAT) >> SAIL.FLASH_SPI_RD_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class FLASH_SPI_RD_DMA:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(FLASH_SPI_RD_DMA):

        FIELD_DAT = (FLASH_SPI_RD_DMA & SAIL.FLASH_SPI_RD_DMA_DAT) >> SAIL.FLASH_SPI_RD_DMA_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class FLASH_SPI_WR:

    @staticmethod
    def description():
        return ['%7s%4s%9s%6s%6s%6s' % ('RD_RST', 'CS', 'SHFT_CNT', 'BYTE2', 'BYTE1', 'BYTE0'),'%7s%4s%9s%6s%6s%6s' % ('------', '---', '--------', '-----', '-----', '-----')]

    @staticmethod
    def decode(FLASH_SPI_WR):

        FIELD_RD_RST = (FLASH_SPI_WR & SAIL.FLASH_SPI_WR_RD_RST) >> SAIL.FLASH_SPI_WR_RD_RST_OFFSET
        FIELD_CS = (FLASH_SPI_WR & SAIL.FLASH_SPI_WR_CS) >> SAIL.FLASH_SPI_WR_CS_OFFSET
        FIELD_SHFT_CNT = (FLASH_SPI_WR & SAIL.FLASH_SPI_WR_SHFT_CNT) >> SAIL.FLASH_SPI_WR_SHFT_CNT_OFFSET
        FIELD_BYTE2 = (FLASH_SPI_WR & SAIL.FLASH_SPI_WR_BYTE2) >> SAIL.FLASH_SPI_WR_BYTE2_OFFSET
        FIELD_BYTE1 = (FLASH_SPI_WR & SAIL.FLASH_SPI_WR_BYTE1) >> SAIL.FLASH_SPI_WR_BYTE1_OFFSET
        FIELD_BYTE0 = (FLASH_SPI_WR & SAIL.FLASH_SPI_WR_BYTE0) >> SAIL.FLASH_SPI_WR_BYTE0_OFFSET

        return ['%7s%4s%9s%6s%6s%6s' % (ltoa(FIELD_RD_RST)[-1:],ltoa(FIELD_CS)[-1:],ltoa(FIELD_SHFT_CNT)[-1:],ltoa(FIELD_BYTE2)[-2:],ltoa(FIELD_BYTE1)[-2:],ltoa(FIELD_BYTE0)[-2:])]

################################################################################
#
class FPGA_DIAG:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s%4s' % ('B3', 'B2', 'B1', 'N1', 'N0'),'%4s%4s%4s%4s%4s' % ('---', '---', '---', '---', '---')]

    @staticmethod
    def decode(FPGA_DIAG):

        FIELD_B3 = (FPGA_DIAG & SAIL.FPGA_DIAG_B3) >> SAIL.FPGA_DIAG_B3_OFFSET
        FIELD_B2 = (FPGA_DIAG & SAIL.FPGA_DIAG_B2) >> SAIL.FPGA_DIAG_B2_OFFSET
        FIELD_B1 = (FPGA_DIAG & SAIL.FPGA_DIAG_B1) >> SAIL.FPGA_DIAG_B1_OFFSET
        FIELD_N1 = (FPGA_DIAG & SAIL.FPGA_DIAG_N1) >> SAIL.FPGA_DIAG_N1_OFFSET
        FIELD_N0 = (FPGA_DIAG & SAIL.FPGA_DIAG_N0) >> SAIL.FPGA_DIAG_N0_OFFSET

        return ['%4s%4s%4s%4s%4s' % (ltoa(FIELD_B3)[-2:],ltoa(FIELD_B2)[-2:],ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class FPGA_DIAG_Kayak:

    @staticmethod
    def description():
        return ['%4s%4s%4s' % ('B1', 'N1', 'N0'),'%4s%4s%4s' % ('---', '---', '---')]

    @staticmethod
    def decode(FPGA_DIAG_Kayak):

        FIELD_B1 = (FPGA_DIAG_Kayak & KAYAK.FPGA_DIAG_Kayak_B1) >> KAYAK.FPGA_DIAG_Kayak_B1_OFFSET
        FIELD_N1 = (FPGA_DIAG_Kayak & KAYAK.FPGA_DIAG_Kayak_N1) >> KAYAK.FPGA_DIAG_Kayak_N1_OFFSET
        FIELD_N0 = (FPGA_DIAG_Kayak & KAYAK.FPGA_DIAG_Kayak_N0) >> KAYAK.FPGA_DIAG_Kayak_N0_OFFSET

        return ['%4s%4s%4s' % (ltoa(FIELD_B1)[-2:],ltoa(FIELD_N1)[-1:],ltoa(FIELD_N0)[-1:])]

################################################################################
#
class FPGA_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(FPGA_REV):

        FIELD_MAJOR = (FPGA_REV & SAIL.FPGA_REV_MAJOR) >> SAIL.FPGA_REV_MAJOR_OFFSET
        FIELD_MINOR = (FPGA_REV & SAIL.FPGA_REV_MINOR) >> SAIL.FPGA_REV_MINOR_OFFSET
        FIELD_REV = (FPGA_REV & SAIL.FPGA_REV_REV) >> SAIL.FPGA_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class FPGA_REV_Kayak:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(FPGA_REV_Kayak):

        FIELD_MAJOR = (FPGA_REV_Kayak & KAYAK.FPGA_REV_Kayak_MAJOR) >> KAYAK.FPGA_REV_Kayak_MAJOR_OFFSET
        FIELD_MINOR = (FPGA_REV_Kayak & KAYAK.FPGA_REV_Kayak_MINOR) >> KAYAK.FPGA_REV_Kayak_MINOR_OFFSET
        FIELD_REV = (FPGA_REV_Kayak & KAYAK.FPGA_REV_Kayak_REV) >> KAYAK.FPGA_REV_Kayak_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-1:],ltoa(FIELD_MINOR)[-1:],ltoa(FIELD_REV)[-2:])]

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
        return ['%5s%9s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('BUSY', 'ACT_IDLE', 'RSC_BUSY', 'SM', 'RD_PTR', 'COL_ERR', 'NAK_ERR', 'NSI_ERR', 'RD_ERR', 'WR_ERR', 'SDA_DLY', 'RST', 'PORT', 'SPEED'),'%5s%9s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % ('----', '--------', '--------', '---', '------', '-------', '-------', '-------', '------', '------', '-------', '---', '----', '-----')]

    @staticmethod
    def decode(I2C_CSR):

        FIELD_BUSY = (I2C_CSR & CPIN.I2C_CSR_BUSY) >> CPIN.I2C_CSR_BUSY_OFFSET
        FIELD_ACT_IDLE = (I2C_CSR & CPIN.I2C_CSR_ACT_IDLE) >> CPIN.I2C_CSR_ACT_IDLE_OFFSET
        FIELD_RSC_BUSY = (I2C_CSR & CPIN.I2C_CSR_RSC_BUSY) >> CPIN.I2C_CSR_RSC_BUSY_OFFSET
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

        return ['%5s%9s%9s%4s%7s%8s%8s%8s%7s%7s%8s%4s%5s%6s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_ACT_IDLE)[-1:],ltoa(FIELD_RSC_BUSY)[-1:],ltoa(FIELD_SM)[-1:],ltoa(FIELD_RD_PTR)[-1:],ltoa(FIELD_COL_ERR)[-1:],ltoa(FIELD_NAK_ERR)[-1:],ltoa(FIELD_NSI_ERR)[-1:],ltoa(FIELD_RD_ERR)[-1:],ltoa(FIELD_WR_ERR)[-1:],ltoa(FIELD_SDA_DLY)[-1:],ltoa(FIELD_RST)[-1:],ltoa(FIELD_PORT)[-1:],ltoa(FIELD_SPEED)[-1:])]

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
        return ['%4s%4s%5s%5s%5s%4s' % ('MXB', 'MXP', 'LEN', 'DONE', 'TRGD', 'ARM'),'%4s%4s%5s%5s%5s%4s' % ('---', '---', '----', '----', '----', '---')]

    @staticmethod
    def decode(ILA_CSR):

        FIELD_MXB = (ILA_CSR & SAIL.ILA_CSR_MXB) >> SAIL.ILA_CSR_MXB_OFFSET
        FIELD_MXP = (ILA_CSR & SAIL.ILA_CSR_MXP) >> SAIL.ILA_CSR_MXP_OFFSET
        FIELD_LEN = (ILA_CSR & SAIL.ILA_CSR_LEN) >> SAIL.ILA_CSR_LEN_OFFSET
        FIELD_DONE = (ILA_CSR & SAIL.ILA_CSR_DONE) >> SAIL.ILA_CSR_DONE_OFFSET
        FIELD_TRGD = (ILA_CSR & SAIL.ILA_CSR_TRGD) >> SAIL.ILA_CSR_TRGD_OFFSET
        FIELD_ARM = (ILA_CSR & SAIL.ILA_CSR_ARM) >> SAIL.ILA_CSR_ARM_OFFSET

        return ['%4s%4s%5s%5s%5s%4s' % (ltoa(FIELD_MXB)[-2:],ltoa(FIELD_MXP)[-1:],ltoa(FIELD_LEN)[-4:],ltoa(FIELD_DONE)[-1:],ltoa(FIELD_TRGD)[-1:],ltoa(FIELD_ARM)[-1:])]

################################################################################
#
class ILA_DAT:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_DAT):

        FIELD_DAT = (ILA_DAT & SAIL.ILA_DAT_DAT) >> SAIL.ILA_DAT_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_DAT_P:

    @staticmethod
    def description():
        return ['%6s%5s' % ('BLOCK', 'PTR'),'%6s%5s' % ('-----', '----')]

    @staticmethod
    def decode(ILA_DAT_P):

        FIELD_BLOCK = (ILA_DAT_P & SAIL.ILA_DAT_P_BLOCK) >> SAIL.ILA_DAT_P_BLOCK_OFFSET
        FIELD_PTR = (ILA_DAT_P & SAIL.ILA_DAT_P_PTR) >> SAIL.ILA_DAT_P_PTR_OFFSET

        return ['%6s%5s' % (ltoa(FIELD_BLOCK)[-2:],ltoa(FIELD_PTR)[-4:])]

################################################################################
#
class ILA_TRG_HO:

    @staticmethod
    def description():
        return ['%9s%5s' % ('MATCHNUM', 'DAT'),'%9s%5s' % ('--------', '----')]

    @staticmethod
    def decode(ILA_TRG_HO):

        FIELD_MATCHNUM = (ILA_TRG_HO & SAIL.ILA_TRG_HO_MATCHNUM) >> SAIL.ILA_TRG_HO_MATCHNUM_OFFSET
        FIELD_DAT = (ILA_TRG_HO & SAIL.ILA_TRG_HO_DAT) >> SAIL.ILA_TRG_HO_DAT_OFFSET

        return ['%9s%5s' % (ltoa(FIELD_MATCHNUM)[-4:],ltoa(FIELD_DAT)[-4:])]

################################################################################
#
class ILA_TRG_LOC:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(ILA_TRG_LOC):

        FIELD_ADR = (ILA_TRG_LOC & SAIL.ILA_TRG_LOC_ADR) >> SAIL.ILA_TRG_LOC_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class ILA_TRG_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_MSK):

        FIELD_DAT = (ILA_TRG_MSK & SAIL.ILA_TRG_MSK_DAT) >> SAIL.ILA_TRG_MSK_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ILA_TRG_VAL:

    @staticmethod
    def description():
        return ['%9s' % ('DAT',),'%9s' % ('--------',)]

    @staticmethod
    def decode(ILA_TRG_VAL):

        FIELD_DAT = (ILA_TRG_VAL & SAIL.ILA_TRG_VAL_DAT) >> SAIL.ILA_TRG_VAL_DAT_OFFSET

        return ['%9s' % (ltoa(FIELD_DAT)[-8:])]

################################################################################
#
class ITRG_CSR:

    @staticmethod
    def description():
        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % ('ERRB', 'ERRA', 'DLYIP', 'ARMED', 'BUSY', 'CTRM', 'CTR', 'DLY'),'%5s%5s%6s%6s%5s%5s%4s%6s' % ('----', '----', '-----', '-----', '----', '----', '---', '-----')]

    @staticmethod
    def decode(ITRG_CSR):

        FIELD_ERRB = (ITRG_CSR & SAIL.ITRG_CSR_ERRB) >> SAIL.ITRG_CSR_ERRB_OFFSET
        FIELD_ERRA = (ITRG_CSR & SAIL.ITRG_CSR_ERRA) >> SAIL.ITRG_CSR_ERRA_OFFSET
        FIELD_DLYIP = (ITRG_CSR & SAIL.ITRG_CSR_DLYIP) >> SAIL.ITRG_CSR_DLYIP_OFFSET
        FIELD_ARMED = (ITRG_CSR & SAIL.ITRG_CSR_ARMED) >> SAIL.ITRG_CSR_ARMED_OFFSET
        FIELD_BUSY = (ITRG_CSR & SAIL.ITRG_CSR_BUSY) >> SAIL.ITRG_CSR_BUSY_OFFSET
        FIELD_CTRM = (ITRG_CSR & SAIL.ITRG_CSR_CTRM) >> SAIL.ITRG_CSR_CTRM_OFFSET
        FIELD_CTR = (ITRG_CSR & SAIL.ITRG_CSR_CTR) >> SAIL.ITRG_CSR_CTR_OFFSET
        FIELD_DLY = (ITRG_CSR & SAIL.ITRG_CSR_DLY) >> SAIL.ITRG_CSR_DLY_OFFSET

        return ['%5s%5s%6s%6s%5s%5s%4s%6s' % (ltoa(FIELD_ERRB)[-1:],ltoa(FIELD_ERRA)[-1:],ltoa(FIELD_DLYIP)[-1:],ltoa(FIELD_ARMED)[-1:],ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_CTRM)[-1:],ltoa(FIELD_CTR)[-1:],ltoa(FIELD_DLY)[-5:])]

################################################################################
#
class ITRG_CSR_P:

    @staticmethod
    def description():
        return ['%4s%6s%4s' % ('MAX', 'ENEVA', 'NUM'),'%4s%6s%4s' % ('---', '-----', '---')]

    @staticmethod
    def decode(ITRG_CSR_P):

        FIELD_MAX = (ITRG_CSR_P & SAIL.ITRG_CSR_P_MAX) >> SAIL.ITRG_CSR_P_MAX_OFFSET
        FIELD_ENEVA = (ITRG_CSR_P & SAIL.ITRG_CSR_P_ENEVA) >> SAIL.ITRG_CSR_P_ENEVA_OFFSET
        FIELD_NUM = (ITRG_CSR_P & SAIL.ITRG_CSR_P_NUM) >> SAIL.ITRG_CSR_P_NUM_OFFSET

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
class KAYAK_CONTROL_Kayak:

    @staticmethod
    def description():
        return ['%16s%12s%16s%19s%16s%12s%15s' % ('TRG_SYNC_NEW_EN', 'SQR_SIN_CTL', 'PWR_ADC_SDA_MON', 'PWR_ADC_SDA_FRC_EN', 'PWR_ADC_SDA_FRC', 'PWR_ADC_SCL', 'TEST_CLK100_EN'),'%16s%12s%16s%19s%16s%12s%15s' % ('---------------', '-----------', '---------------', '------------------', '---------------', '-----------', '--------------')]

    @staticmethod
    def decode(KAYAK_CONTROL_Kayak):

        FIELD_TRG_SYNC_NEW_EN = (KAYAK_CONTROL_Kayak & KAYAK.KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN) >> KAYAK.KAYAK_CONTROL_Kayak_TRG_SYNC_NEW_EN_OFFSET
        FIELD_SQR_SIN_CTL = (KAYAK_CONTROL_Kayak & KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL) >> KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET
        FIELD_PWR_ADC_SDA_MON = (KAYAK_CONTROL_Kayak & KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SDA_MON) >> KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SDA_MON_OFFSET
        FIELD_PWR_ADC_SDA_FRC_EN = (KAYAK_CONTROL_Kayak & KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN) >> KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_EN_OFFSET
        FIELD_PWR_ADC_SDA_FRC = (KAYAK_CONTROL_Kayak & KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC) >> KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SDA_FRC_OFFSET
        FIELD_PWR_ADC_SCL = (KAYAK_CONTROL_Kayak & KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SCL) >> KAYAK.KAYAK_CONTROL_Kayak_PWR_ADC_SCL_OFFSET
        FIELD_TEST_CLK100_EN = (KAYAK_CONTROL_Kayak & KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN) >> KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN_OFFSET

        return ['%16s%12s%16s%19s%16s%12s%15s' % (ltoa(FIELD_TRG_SYNC_NEW_EN)[-1:],ltoa(FIELD_SQR_SIN_CTL)[-1:],ltoa(FIELD_PWR_ADC_SDA_MON)[-1:],ltoa(FIELD_PWR_ADC_SDA_FRC_EN)[-1:],ltoa(FIELD_PWR_ADC_SDA_FRC)[-1:],ltoa(FIELD_PWR_ADC_SCL)[-1:],ltoa(FIELD_TEST_CLK100_EN)[-1:])]

################################################################################
#
class KAYAK_STATUS_Kayak:

    @staticmethod
    def description():
        return ['%13s%13s%13s%14s' % ('TRG_SYNC_NEW', 'DIG_CLK_BUSY', 'CLK_DDS_BUSY', 'CLK_JESD_BUSY'),'%13s%13s%13s%14s' % ('------------', '------------', '------------', '-------------')]

    @staticmethod
    def decode(KAYAK_STATUS_Kayak):

        FIELD_TRG_SYNC_NEW = (KAYAK_STATUS_Kayak & KAYAK.KAYAK_STATUS_Kayak_TRG_SYNC_NEW) >> KAYAK.KAYAK_STATUS_Kayak_TRG_SYNC_NEW_OFFSET
        FIELD_DIG_CLK_BUSY = (KAYAK_STATUS_Kayak & KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY) >> KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY_OFFSET
        FIELD_CLK_DDS_BUSY = (KAYAK_STATUS_Kayak & KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY) >> KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY_OFFSET
        FIELD_CLK_JESD_BUSY = (KAYAK_STATUS_Kayak & KAYAK.KAYAK_STATUS_Kayak_CLK_JESD_BUSY) >> KAYAK.KAYAK_STATUS_Kayak_CLK_JESD_BUSY_OFFSET

        return ['%13s%13s%13s%14s' % (ltoa(FIELD_TRG_SYNC_NEW)[-1:],ltoa(FIELD_DIG_CLK_BUSY)[-1:],ltoa(FIELD_CLK_DDS_BUSY)[-1:],ltoa(FIELD_CLK_JESD_BUSY)[-1:])]

################################################################################
#
class KAYAK_TEST_TEMP_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(KAYAK_TEST_TEMP_Kayak):

        FIELD_DATA = (KAYAK_TEST_TEMP_Kayak & KAYAK.KAYAK_TEST_TEMP_Kayak_DATA) >> KAYAK.KAYAK_TEST_TEMP_Kayak_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class RSRC_MSK:

    @staticmethod
    def description():
        return ['%9s' % ('DATA',),'%9s' % ('--------',)]

    @staticmethod
    def decode(RSRC_MSK):

        FIELD_DATA = (RSRC_MSK & SAIL.RSRC_MSK_DATA) >> SAIL.RSRC_MSK_DATA_OFFSET

        return ['%9s' % (ltoa(FIELD_DATA)[-8:])]

################################################################################
#
class RSRC_MSK_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('DATA',),'%5s' % ('----',)]

    @staticmethod
    def decode(RSRC_MSK_Kayak):

        FIELD_DATA = (RSRC_MSK_Kayak & KAYAK.RSRC_MSK_Kayak_DATA) >> KAYAK.RSRC_MSK_Kayak_DATA_OFFSET

        return ['%5s' % (ltoa(FIELD_DATA)[-4:])]

################################################################################
#
class RSRC_MSK_P:

    @staticmethod
    def description():
        return ['%14s%14s%5s%4s%4s' % ('SBUS_LFSR_SPD', 'SBUS_LFSR_ERR', 'MAXR', 'CLR', 'ADR'),'%14s%14s%5s%4s%4s' % ('-------------', '-------------', '----', '---', '---')]

    @staticmethod
    def decode(RSRC_MSK_P):

        FIELD_SBUS_LFSR_SPD = (RSRC_MSK_P & SAIL.RSRC_MSK_P_SBUS_LFSR_SPD) >> SAIL.RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET
        FIELD_SBUS_LFSR_ERR = (RSRC_MSK_P & SAIL.RSRC_MSK_P_SBUS_LFSR_ERR) >> SAIL.RSRC_MSK_P_SBUS_LFSR_ERR_OFFSET
        FIELD_MAXR = (RSRC_MSK_P & SAIL.RSRC_MSK_P_MAXR) >> SAIL.RSRC_MSK_P_MAXR_OFFSET
        FIELD_CLR = (RSRC_MSK_P & SAIL.RSRC_MSK_P_CLR) >> SAIL.RSRC_MSK_P_CLR_OFFSET
        FIELD_ADR = (RSRC_MSK_P & SAIL.RSRC_MSK_P_ADR) >> SAIL.RSRC_MSK_P_ADR_OFFSET

        return ['%14s%14s%5s%4s%4s' % (ltoa(FIELD_SBUS_LFSR_SPD)[-1:],ltoa(FIELD_SBUS_LFSR_ERR)[-1:],ltoa(FIELD_MAXR)[-3:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class RSRC_MSK_P_Kayak:

    @staticmethod
    def description():
        return ['%5s%7s%13s%4s%4s' % ('MAXR', 'UNUSED', 'SPI_LFSR_ERR', 'CLR', 'ADR'),'%5s%7s%13s%4s%4s' % ('----', '------', '------------', '---', '---')]

    @staticmethod
    def decode(RSRC_MSK_P_Kayak):

        FIELD_MAXR = (RSRC_MSK_P_Kayak & KAYAK.RSRC_MSK_P_Kayak_MAXR) >> KAYAK.RSRC_MSK_P_Kayak_MAXR_OFFSET
        FIELD_UNUSED = (RSRC_MSK_P_Kayak & KAYAK.RSRC_MSK_P_Kayak_UNUSED) >> KAYAK.RSRC_MSK_P_Kayak_UNUSED_OFFSET
        FIELD_SPI_LFSR_ERR = (RSRC_MSK_P_Kayak & KAYAK.RSRC_MSK_P_Kayak_SPI_LFSR_ERR) >> KAYAK.RSRC_MSK_P_Kayak_SPI_LFSR_ERR_OFFSET
        FIELD_CLR = (RSRC_MSK_P_Kayak & KAYAK.RSRC_MSK_P_Kayak_CLR) >> KAYAK.RSRC_MSK_P_Kayak_CLR_OFFSET
        FIELD_ADR = (RSRC_MSK_P_Kayak & KAYAK.RSRC_MSK_P_Kayak_ADR) >> KAYAK.RSRC_MSK_P_Kayak_ADR_OFFSET

        return ['%5s%7s%13s%4s%4s' % (ltoa(FIELD_MAXR)[-1:],ltoa(FIELD_UNUSED)[-1:],ltoa(FIELD_SPI_LFSR_ERR)[-1:],ltoa(FIELD_CLR)[-1:],ltoa(FIELD_ADR)[-2:])]

################################################################################
#
class SAIL_CONTROL:

    @staticmethod
    def description():
        return ['%16s%14s%12s%16s%11s%14s' % ('TRG_SYNC_NEW_EN', 'CH1_START_TRG', 'TRG_LOG_RST', 'TRG_LOG_NO_WRAP', 'TRG_LOG_EN', 'CH2_START_TRG'),'%16s%14s%12s%16s%11s%14s' % ('---------------', '-------------', '-----------', '---------------', '----------', '-------------')]

    @staticmethod
    def decode(SAIL_CONTROL):

        FIELD_TRG_SYNC_NEW_EN = (SAIL_CONTROL & SAIL.SAIL_CONTROL_TRG_SYNC_NEW_EN) >> SAIL.SAIL_CONTROL_TRG_SYNC_NEW_EN_OFFSET
        FIELD_CH1_START_TRG = (SAIL_CONTROL & SAIL.SAIL_CONTROL_CH1_START_TRG) >> SAIL.SAIL_CONTROL_CH1_START_TRG_OFFSET
        FIELD_TRG_LOG_RST = (SAIL_CONTROL & SAIL.SAIL_CONTROL_TRG_LOG_RST) >> SAIL.SAIL_CONTROL_TRG_LOG_RST_OFFSET
        FIELD_TRG_LOG_NO_WRAP = (SAIL_CONTROL & SAIL.SAIL_CONTROL_TRG_LOG_NO_WRAP) >> SAIL.SAIL_CONTROL_TRG_LOG_NO_WRAP_OFFSET
        FIELD_TRG_LOG_EN = (SAIL_CONTROL & SAIL.SAIL_CONTROL_TRG_LOG_EN) >> SAIL.SAIL_CONTROL_TRG_LOG_EN_OFFSET
        FIELD_CH2_START_TRG = (SAIL_CONTROL & SAIL.SAIL_CONTROL_CH2_START_TRG) >> SAIL.SAIL_CONTROL_CH2_START_TRG_OFFSET

        return ['%16s%14s%12s%16s%11s%14s' % (ltoa(FIELD_TRG_SYNC_NEW_EN)[-1:],ltoa(FIELD_CH1_START_TRG)[-1:],ltoa(FIELD_TRG_LOG_RST)[-1:],ltoa(FIELD_TRG_LOG_NO_WRAP)[-1:],ltoa(FIELD_TRG_LOG_EN)[-1:],ltoa(FIELD_CH2_START_TRG)[-1:])]

################################################################################
#
class SAIL_DCV_CTL:

    @staticmethod
    def description():
        return ['%10s%14s' % ('TEST_MODE', 'DCV_ADC_INPUT'),'%10s%14s' % ('---------', '-------------')]

    @staticmethod
    def decode(SAIL_DCV_CTL):

        FIELD_TEST_MODE = (SAIL_DCV_CTL & SAIL.SAIL_DCV_CTL_TEST_MODE) >> SAIL.SAIL_DCV_CTL_TEST_MODE_OFFSET
        FIELD_DCV_ADC_INPUT = (SAIL_DCV_CTL & SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT) >> SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT_OFFSET

        return ['%10s%14s' % (ltoa(FIELD_TEST_MODE)[-1:],ltoa(FIELD_DCV_ADC_INPUT)[-1:])]

################################################################################
#
class SAIL_PATGEN:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',),'%5s' % ('----',)]

    @staticmethod
    def decode(SAIL_PATGEN):

        FIELD_VAL = (SAIL_PATGEN & SAIL.SAIL_PATGEN_VAL) >> SAIL.SAIL_PATGEN_VAL_OFFSET

        return ['%5s' % (ltoa(FIELD_VAL)[-4:])]

################################################################################
#
class SAIL_PATGEN_P:

    @staticmethod
    def description():
        return ['%5s' % ('ADR',),'%5s' % ('----',)]

    @staticmethod
    def decode(SAIL_PATGEN_P):

        FIELD_ADR = (SAIL_PATGEN_P & SAIL.SAIL_PATGEN_P_ADR) >> SAIL.SAIL_PATGEN_P_ADR_OFFSET

        return ['%5s' % (ltoa(FIELD_ADR)[-4:])]

################################################################################
#
class SAIL_PATGEN_SZ:

    @staticmethod
    def description():
        return ['%4s' % ('VAL',),'%4s' % ('---',)]

    @staticmethod
    def decode(SAIL_PATGEN_SZ):

        FIELD_VAL = (SAIL_PATGEN_SZ & SAIL.SAIL_PATGEN_SZ_VAL) >> SAIL.SAIL_PATGEN_SZ_VAL_OFFSET

        return ['%4s' % (ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class SAIL_STATUS:

    @staticmethod
    def description():
        return ['%13s%16s%19s%19s%13s%14s%13s%12s%21s%21s%18s%13s%16s%17s%18s%18s%18s' % ('TRG_SYNC_NEW', 'MOD2_CAPTURE_EN', 'XSEG_UTP_SYNC_BUSY', 'OVERRANGE_DETECTED', 'UTP_READ_RDY', 'UTP_READ_BUSY', 'DFA_DMA_BUSY', 'SWITCH_BUSY', 'DIG_CAPTURE_CH2_BUSY', 'DIG_CAPTURE_CH1_BUSY', 'DIG_JESD_RST_BUSY', 'DIG_SPI_BUSY', 'DIG_PRBS23_BUSY', 'DIG_CAPTURE_BUSY', 'DIG_DDR_INIT_DONE', 'DIG_DDR_BIST_BUSY', 'DIG_CLK_FREQ_BUSY'),'%13s%16s%19s%19s%13s%14s%13s%12s%21s%21s%18s%13s%16s%17s%18s%18s%18s' % ('------------', '---------------', '------------------', '------------------', '------------', '-------------', '------------', '-----------', '--------------------', '--------------------', '-----------------', '------------', '---------------', '----------------', '-----------------', '-----------------', '-----------------')]

    @staticmethod
    def decode(SAIL_STATUS):

        FIELD_TRG_SYNC_NEW = (SAIL_STATUS & SAIL.SAIL_STATUS_TRG_SYNC_NEW) >> SAIL.SAIL_STATUS_TRG_SYNC_NEW_OFFSET
        FIELD_MOD2_CAPTURE_EN = (SAIL_STATUS & SAIL.SAIL_STATUS_MOD2_CAPTURE_EN) >> SAIL.SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET
        FIELD_XSEG_UTP_SYNC_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_XSEG_UTP_SYNC_BUSY) >> SAIL.SAIL_STATUS_XSEG_UTP_SYNC_BUSY_OFFSET
        FIELD_OVERRANGE_DETECTED = (SAIL_STATUS & SAIL.SAIL_STATUS_OVERRANGE_DETECTED) >> SAIL.SAIL_STATUS_OVERRANGE_DETECTED_OFFSET
        FIELD_UTP_READ_RDY = (SAIL_STATUS & SAIL.SAIL_STATUS_UTP_READ_RDY) >> SAIL.SAIL_STATUS_UTP_READ_RDY_OFFSET
        FIELD_UTP_READ_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_UTP_READ_BUSY) >> SAIL.SAIL_STATUS_UTP_READ_BUSY_OFFSET
        FIELD_DFA_DMA_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DFA_DMA_BUSY) >> SAIL.SAIL_STATUS_DFA_DMA_BUSY_OFFSET
        FIELD_SWITCH_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_SWITCH_BUSY) >> SAIL.SAIL_STATUS_SWITCH_BUSY_OFFSET
        FIELD_DIG_CAPTURE_CH2_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_CAPTURE_CH2_BUSY) >> SAIL.SAIL_STATUS_DIG_CAPTURE_CH2_BUSY_OFFSET
        FIELD_DIG_CAPTURE_CH1_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_CAPTURE_CH1_BUSY) >> SAIL.SAIL_STATUS_DIG_CAPTURE_CH1_BUSY_OFFSET
        FIELD_DIG_JESD_RST_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_JESD_RST_BUSY) >> SAIL.SAIL_STATUS_DIG_JESD_RST_BUSY_OFFSET
        FIELD_DIG_SPI_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_SPI_BUSY) >> SAIL.SAIL_STATUS_DIG_SPI_BUSY_OFFSET
        FIELD_DIG_PRBS23_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_PRBS23_BUSY) >> SAIL.SAIL_STATUS_DIG_PRBS23_BUSY_OFFSET
        FIELD_DIG_CAPTURE_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_CAPTURE_BUSY) >> SAIL.SAIL_STATUS_DIG_CAPTURE_BUSY_OFFSET
        FIELD_DIG_DDR_INIT_DONE = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_DDR_INIT_DONE) >> SAIL.SAIL_STATUS_DIG_DDR_INIT_DONE_OFFSET
        FIELD_DIG_DDR_BIST_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_DDR_BIST_BUSY) >> SAIL.SAIL_STATUS_DIG_DDR_BIST_BUSY_OFFSET
        FIELD_DIG_CLK_FREQ_BUSY = (SAIL_STATUS & SAIL.SAIL_STATUS_DIG_CLK_FREQ_BUSY) >> SAIL.SAIL_STATUS_DIG_CLK_FREQ_BUSY_OFFSET

        return ['%13s%16s%19s%19s%13s%14s%13s%12s%21s%21s%18s%13s%16s%17s%18s%18s%18s' % (ltoa(FIELD_TRG_SYNC_NEW)[-1:],ltoa(FIELD_MOD2_CAPTURE_EN)[-1:],ltoa(FIELD_XSEG_UTP_SYNC_BUSY)[-1:],ltoa(FIELD_OVERRANGE_DETECTED)[-1:],ltoa(FIELD_UTP_READ_RDY)[-1:],ltoa(FIELD_UTP_READ_BUSY)[-1:],ltoa(FIELD_DFA_DMA_BUSY)[-1:],ltoa(FIELD_SWITCH_BUSY)[-1:],ltoa(FIELD_DIG_CAPTURE_CH2_BUSY)[-1:],ltoa(FIELD_DIG_CAPTURE_CH1_BUSY)[-1:],ltoa(FIELD_DIG_JESD_RST_BUSY)[-1:],ltoa(FIELD_DIG_SPI_BUSY)[-1:],ltoa(FIELD_DIG_PRBS23_BUSY)[-1:],ltoa(FIELD_DIG_CAPTURE_BUSY)[-1:],ltoa(FIELD_DIG_DDR_INIT_DONE)[-1:],ltoa(FIELD_DIG_DDR_BIST_BUSY)[-1:],ltoa(FIELD_DIG_CLK_FREQ_BUSY)[-1:])]

################################################################################
#
class SAIL_SWITCH_CTL:

    @staticmethod
    def description():
        return ['%6s%8s' % ('ERROR', 'CONNECT'),'%6s%8s' % ('-----', '-------')]

    @staticmethod
    def decode(SAIL_SWITCH_CTL):

        FIELD_ERROR = (SAIL_SWITCH_CTL & SAIL.SAIL_SWITCH_CTL_ERROR) >> SAIL.SAIL_SWITCH_CTL_ERROR_OFFSET
        FIELD_CONNECT = (SAIL_SWITCH_CTL & SAIL.SAIL_SWITCH_CTL_CONNECT) >> SAIL.SAIL_SWITCH_CTL_CONNECT_OFFSET

        return ['%6s%8s' % (ltoa(FIELD_ERROR)[-1:],ltoa(FIELD_CONNECT)[-1:])]

################################################################################
#
class SAIL_SWITCH_DEL:

    @staticmethod
    def description():
        return ['%5s%4s' % ('BUSY', 'VAL'),'%5s%4s' % ('----', '---')]

    @staticmethod
    def decode(SAIL_SWITCH_DEL):

        FIELD_BUSY = (SAIL_SWITCH_DEL & SAIL.SAIL_SWITCH_DEL_BUSY) >> SAIL.SAIL_SWITCH_DEL_BUSY_OFFSET
        FIELD_VAL = (SAIL_SWITCH_DEL & SAIL.SAIL_SWITCH_DEL_VAL) >> SAIL.SAIL_SWITCH_DEL_VAL_OFFSET

        return ['%5s%4s' % (ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_VAL)[-3:])]

################################################################################
#
class SAIL_TEST_TEMP:

    @staticmethod
    def description():
        return ['%15s%15s%13s%13s%10s' % ('DIG_TEST_SRC_A', 'DIG_TEST_SRC_B', 'DIG_IN_SRC_A', 'DIG_IN_SRC_B', 'TEST_DATA'),'%15s%15s%13s%13s%10s' % ('--------------', '--------------', '------------', '------------', '---------')]

    @staticmethod
    def decode(SAIL_TEST_TEMP):

        FIELD_DIG_TEST_SRC_A = (SAIL_TEST_TEMP & SAIL.SAIL_TEST_TEMP_DIG_TEST_SRC_A) >> SAIL.SAIL_TEST_TEMP_DIG_TEST_SRC_A_OFFSET
        FIELD_DIG_TEST_SRC_B = (SAIL_TEST_TEMP & SAIL.SAIL_TEST_TEMP_DIG_TEST_SRC_B) >> SAIL.SAIL_TEST_TEMP_DIG_TEST_SRC_B_OFFSET
        FIELD_DIG_IN_SRC_A = (SAIL_TEST_TEMP & SAIL.SAIL_TEST_TEMP_DIG_IN_SRC_A) >> SAIL.SAIL_TEST_TEMP_DIG_IN_SRC_A_OFFSET
        FIELD_DIG_IN_SRC_B = (SAIL_TEST_TEMP & SAIL.SAIL_TEST_TEMP_DIG_IN_SRC_B) >> SAIL.SAIL_TEST_TEMP_DIG_IN_SRC_B_OFFSET
        FIELD_TEST_DATA = (SAIL_TEST_TEMP & SAIL.SAIL_TEST_TEMP_TEST_DATA) >> SAIL.SAIL_TEST_TEMP_TEST_DATA_OFFSET

        return ['%15s%15s%13s%13s%10s' % (ltoa(FIELD_DIG_TEST_SRC_A)[-1:],ltoa(FIELD_DIG_TEST_SRC_B)[-1:],ltoa(FIELD_DIG_IN_SRC_A)[-1:],ltoa(FIELD_DIG_IN_SRC_B)[-1:],ltoa(FIELD_TEST_DATA)[-7:])]

################################################################################
#
class SAIL_TRG_TEST:

    @staticmethod
    def description():
        return ['%15s%12s%14s%13s%13s%12s%12s%14s%14s' % ('TRG_BUS_FRC_EN', 'TRG_BUS_FRC', 'KYK_CLK33_MON', 'CH2_STOP_MON', 'CH1_STOP_MON', 'CH2_ARM_MON', 'CH1_ARM_MON', 'CH2_START_MON', 'CH1_START_MON'),'%15s%12s%14s%13s%13s%12s%12s%14s%14s' % ('--------------', '-----------', '-------------', '------------', '------------', '-----------', '-----------', '-------------', '-------------')]

    @staticmethod
    def decode(SAIL_TRG_TEST):

        FIELD_TRG_BUS_FRC_EN = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_TRG_BUS_FRC_EN) >> SAIL.SAIL_TRG_TEST_TRG_BUS_FRC_EN_OFFSET
        FIELD_TRG_BUS_FRC = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_TRG_BUS_FRC) >> SAIL.SAIL_TRG_TEST_TRG_BUS_FRC_OFFSET
        FIELD_KYK_CLK33_MON = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_KYK_CLK33_MON) >> SAIL.SAIL_TRG_TEST_KYK_CLK33_MON_OFFSET
        FIELD_CH2_STOP_MON = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_CH2_STOP_MON) >> SAIL.SAIL_TRG_TEST_CH2_STOP_MON_OFFSET
        FIELD_CH1_STOP_MON = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_CH1_STOP_MON) >> SAIL.SAIL_TRG_TEST_CH1_STOP_MON_OFFSET
        FIELD_CH2_ARM_MON = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_CH2_ARM_MON) >> SAIL.SAIL_TRG_TEST_CH2_ARM_MON_OFFSET
        FIELD_CH1_ARM_MON = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_CH1_ARM_MON) >> SAIL.SAIL_TRG_TEST_CH1_ARM_MON_OFFSET
        FIELD_CH2_START_MON = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_CH2_START_MON) >> SAIL.SAIL_TRG_TEST_CH2_START_MON_OFFSET
        FIELD_CH1_START_MON = (SAIL_TRG_TEST & SAIL.SAIL_TRG_TEST_CH1_START_MON) >> SAIL.SAIL_TRG_TEST_CH1_START_MON_OFFSET

        return ['%15s%12s%14s%13s%13s%12s%12s%14s%14s' % (ltoa(FIELD_TRG_BUS_FRC_EN)[-1:],ltoa(FIELD_TRG_BUS_FRC)[-2:],ltoa(FIELD_KYK_CLK33_MON)[-1:],ltoa(FIELD_CH2_STOP_MON)[-1:],ltoa(FIELD_CH1_STOP_MON)[-1:],ltoa(FIELD_CH2_ARM_MON)[-1:],ltoa(FIELD_CH1_ARM_MON)[-1:],ltoa(FIELD_CH2_START_MON)[-1:],ltoa(FIELD_CH1_START_MON)[-1:])]

################################################################################
#
class SBSLV_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(SBSLV_REV):

        FIELD_MAJOR = (SBSLV_REV & SAIL.SBSLV_REV_MAJOR) >> SAIL.SBSLV_REV_MAJOR_OFFSET
        FIELD_MINOR = (SBSLV_REV & SAIL.SBSLV_REV_MINOR) >> SAIL.SBSLV_REV_MINOR_OFFSET
        FIELD_REV = (SBSLV_REV & SAIL.SBSLV_REV_REV) >> SAIL.SBSLV_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-2:],ltoa(FIELD_MINOR)[-2:],ltoa(FIELD_REV)[-2:])]

################################################################################
#
class SBUS_CTL:

    @staticmethod
    def description():
        return ['%4s%8s%7s%7s%5s%4s' % ('RST', 'REFRATE', 'ST_DSQ', 'ST_STP', 'EEVL', 'TMO'),'%4s%8s%7s%7s%5s%4s' % ('---', '-------', '------', '------', '----', '---')]

    @staticmethod
    def decode(SBUS_CTL):

        FIELD_RST = (SBUS_CTL & CPIN.SBUS_CTL_RST) >> CPIN.SBUS_CTL_RST_OFFSET
        FIELD_REFRATE = (SBUS_CTL & CPIN.SBUS_CTL_REFRATE) >> CPIN.SBUS_CTL_REFRATE_OFFSET
        FIELD_ST_DSQ = (SBUS_CTL & CPIN.SBUS_CTL_ST_DSQ) >> CPIN.SBUS_CTL_ST_DSQ_OFFSET
        FIELD_ST_STP = (SBUS_CTL & CPIN.SBUS_CTL_ST_STP) >> CPIN.SBUS_CTL_ST_STP_OFFSET
        FIELD_EEVL = (SBUS_CTL & CPIN.SBUS_CTL_EEVL) >> CPIN.SBUS_CTL_EEVL_OFFSET
        FIELD_TMO = (SBUS_CTL & CPIN.SBUS_CTL_TMO) >> CPIN.SBUS_CTL_TMO_OFFSET

        return ['%4s%8s%7s%7s%5s%4s' % (ltoa(FIELD_RST)[-1:],ltoa(FIELD_REFRATE)[-1:],ltoa(FIELD_ST_DSQ)[-1:],ltoa(FIELD_ST_STP)[-1:],ltoa(FIELD_EEVL)[-1:],ltoa(FIELD_TMO)[-2:])]

################################################################################
#
class SBUS_LFSR:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSR):

        FIELD_SEED = (SBUS_LFSR & SAIL.SBUS_LFSR_SEED) >> SAIL.SBUS_LFSR_SEED_OFFSET

        return ['%9s' % (ltoa(FIELD_SEED)[-8:])]

################################################################################
#
class SBUS_LFSRU:

    @staticmethod
    def description():
        return ['%9s' % ('SEED',),'%9s' % ('--------',)]

    @staticmethod
    def decode(SBUS_LFSRU):

        FIELD_SEED = (SBUS_LFSRU & SAIL.SBUS_LFSRU_SEED) >> SAIL.SBUS_LFSRU_SEED_OFFSET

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
class SPI_LFSR_Kayak:

    @staticmethod
    def description():
        return ['%5s' % ('SEED',),'%5s' % ('----',)]

    @staticmethod
    def decode(SPI_LFSR_Kayak):

        FIELD_SEED = (SPI_LFSR_Kayak & KAYAK.SPI_LFSR_Kayak_SEED) >> KAYAK.SPI_LFSR_Kayak_SEED_OFFSET

        return ['%5s' % (ltoa(FIELD_SEED)[-4:])]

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
class STATUS_Kayak:

    @staticmethod
    def description():
        return ['%7s%7s' % ('CAGEID', 'SLOTID'),'%7s%7s' % ('------', '------')]

    @staticmethod
    def decode(STATUS_Kayak):

        FIELD_CAGEID = (STATUS_Kayak & KAYAK.STATUS_Kayak_CAGEID) >> KAYAK.STATUS_Kayak_CAGEID_OFFSET
        FIELD_SLOTID = (STATUS_Kayak & KAYAK.STATUS_Kayak_SLOTID) >> KAYAK.STATUS_Kayak_SLOTID_OFFSET

        return ['%7s%7s' % (ltoa(FIELD_CAGEID)[-1:],ltoa(FIELD_SLOTID)[-2:])]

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
class TRG_ARM_SEL_Kayak:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('CH4', 'CH3', 'CH2', 'CH1'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(TRG_ARM_SEL_Kayak):

        FIELD_CH4 = (TRG_ARM_SEL_Kayak & KAYAK.TRG_ARM_SEL_Kayak_CH4) >> KAYAK.TRG_ARM_SEL_Kayak_CH4_OFFSET
        FIELD_CH3 = (TRG_ARM_SEL_Kayak & KAYAK.TRG_ARM_SEL_Kayak_CH3) >> KAYAK.TRG_ARM_SEL_Kayak_CH3_OFFSET
        FIELD_CH2 = (TRG_ARM_SEL_Kayak & KAYAK.TRG_ARM_SEL_Kayak_CH2) >> KAYAK.TRG_ARM_SEL_Kayak_CH2_OFFSET
        FIELD_CH1 = (TRG_ARM_SEL_Kayak & KAYAK.TRG_ARM_SEL_Kayak_CH1) >> KAYAK.TRG_ARM_SEL_Kayak_CH1_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_CH4)[-1:],ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:])]

################################################################################
#
class TRG_EXT_RCV_Kayak:

    @staticmethod
    def description():
        return ['%4s' % ('SEL',),'%4s' % ('---',)]

    @staticmethod
    def decode(TRG_EXT_RCV_Kayak):

        FIELD_SEL = (TRG_EXT_RCV_Kayak & KAYAK.TRG_EXT_RCV_Kayak_SEL) >> KAYAK.TRG_EXT_RCV_Kayak_SEL_OFFSET

        return ['%4s' % (ltoa(FIELD_SEL)[-2:])]

################################################################################
#
class TRG_INT_RCV_Kayak:

    @staticmethod
    def description():
        return ['%4s' % ('SEL',),'%4s' % ('---',)]

    @staticmethod
    def decode(TRG_INT_RCV_Kayak):

        FIELD_SEL = (TRG_INT_RCV_Kayak & KAYAK.TRG_INT_RCV_Kayak_SEL) >> KAYAK.TRG_INT_RCV_Kayak_SEL_OFFSET

        return ['%4s' % (ltoa(FIELD_SEL)[-2:])]

################################################################################
#
class TRG_START_SEL_Kayak:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('CH4', 'CH3', 'CH2', 'CH1'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(TRG_START_SEL_Kayak):

        FIELD_CH4 = (TRG_START_SEL_Kayak & KAYAK.TRG_START_SEL_Kayak_CH4) >> KAYAK.TRG_START_SEL_Kayak_CH4_OFFSET
        FIELD_CH3 = (TRG_START_SEL_Kayak & KAYAK.TRG_START_SEL_Kayak_CH3) >> KAYAK.TRG_START_SEL_Kayak_CH3_OFFSET
        FIELD_CH2 = (TRG_START_SEL_Kayak & KAYAK.TRG_START_SEL_Kayak_CH2) >> KAYAK.TRG_START_SEL_Kayak_CH2_OFFSET
        FIELD_CH1 = (TRG_START_SEL_Kayak & KAYAK.TRG_START_SEL_Kayak_CH1) >> KAYAK.TRG_START_SEL_Kayak_CH1_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_CH4)[-1:],ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:])]

################################################################################
#
class TRG_STOP_SEL_Kayak:

    @staticmethod
    def description():
        return ['%4s%4s%4s%4s' % ('CH4', 'CH3', 'CH2', 'CH1'),'%4s%4s%4s%4s' % ('---', '---', '---', '---')]

    @staticmethod
    def decode(TRG_STOP_SEL_Kayak):

        FIELD_CH4 = (TRG_STOP_SEL_Kayak & KAYAK.TRG_STOP_SEL_Kayak_CH4) >> KAYAK.TRG_STOP_SEL_Kayak_CH4_OFFSET
        FIELD_CH3 = (TRG_STOP_SEL_Kayak & KAYAK.TRG_STOP_SEL_Kayak_CH3) >> KAYAK.TRG_STOP_SEL_Kayak_CH3_OFFSET
        FIELD_CH2 = (TRG_STOP_SEL_Kayak & KAYAK.TRG_STOP_SEL_Kayak_CH2) >> KAYAK.TRG_STOP_SEL_Kayak_CH2_OFFSET
        FIELD_CH1 = (TRG_STOP_SEL_Kayak & KAYAK.TRG_STOP_SEL_Kayak_CH1) >> KAYAK.TRG_STOP_SEL_Kayak_CH1_OFFSET

        return ['%4s%4s%4s%4s' % (ltoa(FIELD_CH4)[-1:],ltoa(FIELD_CH3)[-1:],ltoa(FIELD_CH2)[-1:],ltoa(FIELD_CH1)[-1:])]

#################################################################################
registry['decoders']['generic']['CLK_CAL_MUX_Kayak']          = CLK_CAL_MUX_Kayak.description, CLK_CAL_MUX_Kayak.decode
registry['decoders']['generic']['CLK_DDS_CSR_Kayak']          = CLK_DDS_CSR_Kayak.description, CLK_DDS_CSR_Kayak.decode
registry['decoders']['generic']['CLK_DDS_DATA0_Kayak']        = CLK_DDS_DATA0_Kayak.description, CLK_DDS_DATA0_Kayak.decode
registry['decoders']['generic']['CLK_DDS_DATA1_Kayak']        = CLK_DDS_DATA1_Kayak.description, CLK_DDS_DATA1_Kayak.decode
registry['decoders']['generic']['CLK_DDS_DATA2_Kayak']        = CLK_DDS_DATA2_Kayak.description, CLK_DDS_DATA2_Kayak.decode
registry['decoders']['generic']['CLK_DDS_DATA3_Kayak']        = CLK_DDS_DATA3_Kayak.description, CLK_DDS_DATA3_Kayak.decode
registry['decoders']['generic']['CLK_DDS_INS_Kayak']          = CLK_DDS_INS_Kayak.description, CLK_DDS_INS_Kayak.decode
registry['decoders']['generic']['CLK_DDS_SETTLE_Kayak']       = CLK_DDS_SETTLE_Kayak.description, CLK_DDS_SETTLE_Kayak.decode
registry['decoders']['generic']['CLK_DIG_CTRL_Kayak']         = CLK_DIG_CTRL_Kayak.description, CLK_DIG_CTRL_Kayak.decode
registry['decoders']['generic']['CLK_DIG_CTRL_RD_Kayak']      = CLK_DIG_CTRL_RD_Kayak.description, CLK_DIG_CTRL_RD_Kayak.decode
registry['decoders']['generic']['CLK_DIG_FREQ_Kayak']         = CLK_DIG_FREQ_Kayak.description, CLK_DIG_FREQ_Kayak.decode
registry['decoders']['generic']['CLK_DIG_GAIN_TABLE_Kayak']   = CLK_DIG_GAIN_TABLE_Kayak.description, CLK_DIG_GAIN_TABLE_Kayak.decode
registry['decoders']['generic']['CLK_DIG_GAIN_TABLE_P_Kayak'] = CLK_DIG_GAIN_TABLE_P_Kayak.description, CLK_DIG_GAIN_TABLE_P_Kayak.decode
registry['decoders']['generic']['CLK_JESD_ADR_Kayak']         = CLK_JESD_ADR_Kayak.description, CLK_JESD_ADR_Kayak.decode
registry['decoders']['generic']['CLK_JESD_CSR_Kayak']         = CLK_JESD_CSR_Kayak.description, CLK_JESD_CSR_Kayak.decode
registry['decoders']['generic']['CLK_JESD_RDATA_Kayak']       = CLK_JESD_RDATA_Kayak.description, CLK_JESD_RDATA_Kayak.decode
registry['decoders']['generic']['CLK_JESD_WDATA_Kayak']       = CLK_JESD_WDATA_Kayak.description, CLK_JESD_WDATA_Kayak.decode
registry['decoders']['generic']['DBG_DIG_DCV']                = DBG_DIG_DCV.description, DBG_DIG_DCV.decode
registry['decoders']['generic']['DCV_SYNC_MON_Kayak']         = DCV_SYNC_MON_Kayak.description, DCV_SYNC_MON_Kayak.decode
registry['decoders']['generic']['DCV_TRIG_FRC_SEG1_Kayak']    = DCV_TRIG_FRC_SEG1_Kayak.description, DCV_TRIG_FRC_SEG1_Kayak.decode
registry['decoders']['generic']['DCV_TRIG_FRC_SEG2_Kayak']    = DCV_TRIG_FRC_SEG2_Kayak.description, DCV_TRIG_FRC_SEG2_Kayak.decode
registry['decoders']['generic']['DCV_TRIG_MON_SEG1_Kayak']    = DCV_TRIG_MON_SEG1_Kayak.description, DCV_TRIG_MON_SEG1_Kayak.decode
registry['decoders']['generic']['DCV_TRIG_MON_SEG2_Kayak']    = DCV_TRIG_MON_SEG2_Kayak.description, DCV_TRIG_MON_SEG2_Kayak.decode
registry['decoders']['generic']['DFA_CFG_MEM']                = DFA_CFG_MEM.description, DFA_CFG_MEM.decode
registry['decoders']['generic']['DFA_CFG_MEM_P']              = DFA_CFG_MEM_P.description, DFA_CFG_MEM_P.decode
registry['decoders']['generic']['DFA_CSR']                    = DFA_CSR.description, DFA_CSR.decode
registry['decoders']['generic']['DFA_DBG_DCPL']               = DFA_DBG_DCPL.description, DFA_DBG_DCPL.decode
registry['decoders']['generic']['DFA_DBG_DCPL_P']             = DFA_DBG_DCPL_P.description, DFA_DBG_DCPL_P.decode
registry['decoders']['generic']['DFA_DBG_DMRX']               = DFA_DBG_DMRX.description, DFA_DBG_DMRX.decode
registry['decoders']['generic']['DFA_DBG_DMRX_P']             = DFA_DBG_DMRX_P.description, DFA_DBG_DMRX_P.decode
registry['decoders']['generic']['DFA_DBG_DTA']                = DFA_DBG_DTA.description, DFA_DBG_DTA.decode
registry['decoders']['generic']['DFA_DBG_DTA_P']              = DFA_DBG_DTA_P.description, DFA_DBG_DTA_P.decode
registry['decoders']['generic']['DFA_DBG_ISDC']               = DFA_DBG_ISDC.description, DFA_DBG_ISDC.decode
registry['decoders']['generic']['DFA_DBG_ISDC_P']             = DFA_DBG_ISDC_P.description, DFA_DBG_ISDC_P.decode
registry['decoders']['generic']['DFA_DMA_CPU_L']              = DFA_DMA_CPU_L.description, DFA_DMA_CPU_L.decode
registry['decoders']['generic']['DFA_DMA_CPU_U']              = DFA_DMA_CPU_U.description, DFA_DMA_CPU_U.decode
registry['decoders']['generic']['DFA_DMA_CSR']                = DFA_DMA_CSR.description, DFA_DMA_CSR.decode
registry['decoders']['generic']['DFA_IPP_LOG_CMP0']           = DFA_IPP_LOG_CMP0.description, DFA_IPP_LOG_CMP0.decode
registry['decoders']['generic']['DFA_IPP_LOG_CMP1']           = DFA_IPP_LOG_CMP1.description, DFA_IPP_LOG_CMP1.decode
registry['decoders']['generic']['DFA_IPP_LOG_CMP2']           = DFA_IPP_LOG_CMP2.description, DFA_IPP_LOG_CMP2.decode
registry['decoders']['generic']['DFA_IPP_LOG_CSR']            = DFA_IPP_LOG_CSR.description, DFA_IPP_LOG_CSR.decode
registry['decoders']['generic']['DFA_IPP_LOG_FILT']           = DFA_IPP_LOG_FILT.description, DFA_IPP_LOG_FILT.decode
registry['decoders']['generic']['DFA_IPP_LOG_MSK0']           = DFA_IPP_LOG_MSK0.description, DFA_IPP_LOG_MSK0.decode
registry['decoders']['generic']['DFA_IPP_LOG_MSK1']           = DFA_IPP_LOG_MSK1.description, DFA_IPP_LOG_MSK1.decode
registry['decoders']['generic']['DFA_IPP_LOG_MSK2']           = DFA_IPP_LOG_MSK2.description, DFA_IPP_LOG_MSK2.decode
registry['decoders']['generic']['DFA_IPP_LOG_PTR']            = DFA_IPP_LOG_PTR.description, DFA_IPP_LOG_PTR.decode
registry['decoders']['generic']['DFA_IPP_LOG_RDAT']           = DFA_IPP_LOG_RDAT.description, DFA_IPP_LOG_RDAT.decode
registry['decoders']['generic']['DFA_IPP_PKT_ERR']            = DFA_IPP_PKT_ERR.description, DFA_IPP_PKT_ERR.decode
registry['decoders']['generic']['DFA_LFSR']                   = DFA_LFSR.description, DFA_LFSR.decode
registry['decoders']['generic']['DFA_LINK_STAT0']             = DFA_LINK_STAT0.description, DFA_LINK_STAT0.decode
registry['decoders']['generic']['DFA_LINK_STAT1']             = DFA_LINK_STAT1.description, DFA_LINK_STAT1.decode
registry['decoders']['generic']['DFA_OPA_LOG_CMP0']           = DFA_OPA_LOG_CMP0.description, DFA_OPA_LOG_CMP0.decode
registry['decoders']['generic']['DFA_OPA_LOG_CMP1']           = DFA_OPA_LOG_CMP1.description, DFA_OPA_LOG_CMP1.decode
registry['decoders']['generic']['DFA_OPA_LOG_CMP2']           = DFA_OPA_LOG_CMP2.description, DFA_OPA_LOG_CMP2.decode
registry['decoders']['generic']['DFA_OPA_LOG_CMP3']           = DFA_OPA_LOG_CMP3.description, DFA_OPA_LOG_CMP3.decode
registry['decoders']['generic']['DFA_OPA_LOG_CSR']            = DFA_OPA_LOG_CSR.description, DFA_OPA_LOG_CSR.decode
registry['decoders']['generic']['DFA_OPA_LOG_FILT']           = DFA_OPA_LOG_FILT.description, DFA_OPA_LOG_FILT.decode
registry['decoders']['generic']['DFA_OPA_LOG_MSK0']           = DFA_OPA_LOG_MSK0.description, DFA_OPA_LOG_MSK0.decode
registry['decoders']['generic']['DFA_OPA_LOG_MSK1']           = DFA_OPA_LOG_MSK1.description, DFA_OPA_LOG_MSK1.decode
registry['decoders']['generic']['DFA_OPA_LOG_MSK2']           = DFA_OPA_LOG_MSK2.description, DFA_OPA_LOG_MSK2.decode
registry['decoders']['generic']['DFA_OPA_LOG_MSK3']           = DFA_OPA_LOG_MSK3.description, DFA_OPA_LOG_MSK3.decode
registry['decoders']['generic']['DFA_OPA_LOG_PTR']            = DFA_OPA_LOG_PTR.description, DFA_OPA_LOG_PTR.decode
registry['decoders']['generic']['DFA_OPA_LOG_RDAT']           = DFA_OPA_LOG_RDAT.description, DFA_OPA_LOG_RDAT.decode
registry['decoders']['generic']['DFA_OPA_PKT_ERR']            = DFA_OPA_PKT_ERR.description, DFA_OPA_PKT_ERR.decode
registry['decoders']['generic']['DIG_ADC_IMM_DATA']           = DIG_ADC_IMM_DATA.description, DIG_ADC_IMM_DATA.decode
registry['decoders']['generic']['DIG_CAPTURE_ADR']            = DIG_CAPTURE_ADR.description, DIG_CAPTURE_ADR.decode
registry['decoders']['generic']['DIG_CAPTURE_CNT']            = DIG_CAPTURE_CNT.description, DIG_CAPTURE_CNT.decode
registry['decoders']['generic']['DIG_CAPTURE_SZ']             = DIG_CAPTURE_SZ.description, DIG_CAPTURE_SZ.decode
registry['decoders']['generic']['DIG_CAP_DATA']               = DIG_CAP_DATA.description, DIG_CAP_DATA.decode
registry['decoders']['generic']['DIG_CAP_DATA_P']             = DIG_CAP_DATA_P.description, DIG_CAP_DATA_P.decode
registry['decoders']['generic']['DIG_CONTROL']                = DIG_CONTROL.description, DIG_CONTROL.decode
registry['decoders']['generic']['DIG_DDR_BIST_CSR']           = DIG_DDR_BIST_CSR.description, DIG_DDR_BIST_CSR.decode
registry['decoders']['generic']['DIG_DDR_BIST_DPTH']          = DIG_DDR_BIST_DPTH.description, DIG_DDR_BIST_DPTH.decode
registry['decoders']['generic']['DIG_DDR_BIST_EADR']          = DIG_DDR_BIST_EADR.description, DIG_DDR_BIST_EADR.decode
registry['decoders']['generic']['DIG_DDR_BIST_EDAT']          = DIG_DDR_BIST_EDAT.description, DIG_DDR_BIST_EDAT.decode
registry['decoders']['generic']['DIG_DPATH_DEL']              = DIG_DPATH_DEL.description, DIG_DPATH_DEL.decode
registry['decoders']['generic']['DIG_DSP']                    = DIG_DSP.description, DIG_DSP.decode
registry['decoders']['generic']['DIG_JESD_CLK_FREQ']          = DIG_JESD_CLK_FREQ.description, DIG_JESD_CLK_FREQ.decode
registry['decoders']['generic']['DIG_JESD_CSR']               = DIG_JESD_CSR.description, DIG_JESD_CSR.decode
registry['decoders']['generic']['DIG_JESD_INTREG']            = DIG_JESD_INTREG.description, DIG_JESD_INTREG.decode
registry['decoders']['generic']['DIG_JESD_INTREG_P']          = DIG_JESD_INTREG_P.description, DIG_JESD_INTREG_P.decode
registry['decoders']['generic']['DIG_JESD_PHY_DAT']           = DIG_JESD_PHY_DAT.description, DIG_JESD_PHY_DAT.decode
registry['decoders']['generic']['DIG_JESD_PHY_DAT_P']         = DIG_JESD_PHY_DAT_P.description, DIG_JESD_PHY_DAT_P.decode
registry['decoders']['generic']['DIG_MEMDAT']                 = DIG_MEMDAT.description, DIG_MEMDAT.decode
registry['decoders']['generic']['DIG_MEMDAT_P']               = DIG_MEMDAT_P.description, DIG_MEMDAT_P.decode
registry['decoders']['generic']['DIG_MEM_CSR']                = DIG_MEM_CSR.description, DIG_MEM_CSR.decode
registry['decoders']['generic']['DIG_NUM_AVG_ACT']            = DIG_NUM_AVG_ACT.description, DIG_NUM_AVG_ACT.decode
registry['decoders']['generic']['DIG_NUM_AVG_REQ']            = DIG_NUM_AVG_REQ.description, DIG_NUM_AVG_REQ.decode
registry['decoders']['generic']['DIG_NUM_LOOPS_ACT']          = DIG_NUM_LOOPS_ACT.description, DIG_NUM_LOOPS_ACT.decode
registry['decoders']['generic']['DIG_NUM_LOOPS_REQ']          = DIG_NUM_LOOPS_REQ.description, DIG_NUM_LOOPS_REQ.decode
registry['decoders']['generic']['DIG_PRBS23_CSR']             = DIG_PRBS23_CSR.description, DIG_PRBS23_CSR.decode
registry['decoders']['generic']['DIG_PRBS23_ERR_CNT']         = DIG_PRBS23_ERR_CNT.description, DIG_PRBS23_ERR_CNT.decode
registry['decoders']['generic']['DIG_PRBS23_LEN']             = DIG_PRBS23_LEN.description, DIG_PRBS23_LEN.decode
registry['decoders']['generic']['DIG_PWR_DAT']                = DIG_PWR_DAT.description, DIG_PWR_DAT.decode
registry['decoders']['generic']['DIG_PWR_DAT_P']              = DIG_PWR_DAT_P.description, DIG_PWR_DAT_P.decode
registry['decoders']['generic']['DIG_PWR_HOLDOFF']            = DIG_PWR_HOLDOFF.description, DIG_PWR_HOLDOFF.decode
registry['decoders']['generic']['DIG_PWR_TRG_CTL']            = DIG_PWR_TRG_CTL.description, DIG_PWR_TRG_CTL.decode
registry['decoders']['generic']['DIG_PWR_TRG_LVL1']           = DIG_PWR_TRG_LVL1.description, DIG_PWR_TRG_LVL1.decode
registry['decoders']['generic']['DIG_PWR_TRG_LVL2']           = DIG_PWR_TRG_LVL2.description, DIG_PWR_TRG_LVL2.decode
registry['decoders']['generic']['DIG_PWR_WINDOW']             = DIG_PWR_WINDOW.description, DIG_PWR_WINDOW.decode
registry['decoders']['generic']['DIG_REORDER_DAT']            = DIG_REORDER_DAT.description, DIG_REORDER_DAT.decode
registry['decoders']['generic']['DIG_REORDER_DAT_P']          = DIG_REORDER_DAT_P.description, DIG_REORDER_DAT_P.decode
registry['decoders']['generic']['DIG_SPI_CSR']                = DIG_SPI_CSR.description, DIG_SPI_CSR.decode
registry['decoders']['generic']['DIG_SPI_RD']                 = DIG_SPI_RD.description, DIG_SPI_RD.decode
registry['decoders']['generic']['DIG_SPI_RD_DMA']             = DIG_SPI_RD_DMA.description, DIG_SPI_RD_DMA.decode
registry['decoders']['generic']['DIG_SPI_WR']                 = DIG_SPI_WR.description, DIG_SPI_WR.decode
registry['decoders']['generic']['DIG_STATUS']                 = DIG_STATUS.description, DIG_STATUS.decode
registry['decoders']['generic']['DIG_SYNC_BUS']               = DIG_SYNC_BUS.description, DIG_SYNC_BUS.decode
registry['decoders']['generic']['DIG_TEST_AUX']               = DIG_TEST_AUX.description, DIG_TEST_AUX.decode
registry['decoders']['generic']['DIG_TEST_DDS_CTL']           = DIG_TEST_DDS_CTL.description, DIG_TEST_DDS_CTL.decode
registry['decoders']['generic']['DIG_TEST_RAMP_GEN']          = DIG_TEST_RAMP_GEN.description, DIG_TEST_RAMP_GEN.decode
registry['decoders']['generic']['DIG_TRG_CPU_CNT']            = DIG_TRG_CPU_CNT.description, DIG_TRG_CPU_CNT.decode
registry['decoders']['generic']['DIG_TRG_LOG_CNT']            = DIG_TRG_LOG_CNT.description, DIG_TRG_LOG_CNT.decode
registry['decoders']['generic']['DIG_TRG_LOG_DAT']            = DIG_TRG_LOG_DAT.description, DIG_TRG_LOG_DAT.decode
registry['decoders']['generic']['DIG_TRG_LOG_DAT_P']          = DIG_TRG_LOG_DAT_P.description, DIG_TRG_LOG_DAT_P.decode
registry['decoders']['generic']['DIG_TRG_NEG_DEL']            = DIG_TRG_NEG_DEL.description, DIG_TRG_NEG_DEL.decode
registry['decoders']['generic']['DIG_TRG_POS_DEL']            = DIG_TRG_POS_DEL.description, DIG_TRG_POS_DEL.decode
registry['decoders']['generic']['DIG_TRG_PWR_CNT']            = DIG_TRG_PWR_CNT.description, DIG_TRG_PWR_CNT.decode
registry['decoders']['generic']['DIG_TRG_SYNC_CNT']           = DIG_TRG_SYNC_CNT.description, DIG_TRG_SYNC_CNT.decode
registry['decoders']['generic']['DIG_TUNE_H']                 = DIG_TUNE_H.description, DIG_TUNE_H.decode
registry['decoders']['generic']['DIG_TUNE_L']                 = DIG_TUNE_L.description, DIG_TUNE_L.decode
registry['decoders']['generic']['DIG_UTP_CSR']                = DIG_UTP_CSR.description, DIG_UTP_CSR.decode
registry['decoders']['generic']['DIG_UTP_DATA']               = DIG_UTP_DATA.description, DIG_UTP_DATA.decode
registry['decoders']['generic']['DIG_UTP_DBG']                = DIG_UTP_DBG.description, DIG_UTP_DBG.decode
registry['decoders']['generic']['DIG_UTP_DBG2']               = DIG_UTP_DBG2.description, DIG_UTP_DBG2.decode
registry['decoders']['generic']['DIG_UTP_MULT_FAC0']          = DIG_UTP_MULT_FAC0.description, DIG_UTP_MULT_FAC0.decode
registry['decoders']['generic']['DIG_UTP_MULT_FAC1']          = DIG_UTP_MULT_FAC1.description, DIG_UTP_MULT_FAC1.decode
registry['decoders']['generic']['DIG_UTP_PERIOD']             = DIG_UTP_PERIOD.description, DIG_UTP_PERIOD.decode
registry['decoders']['generic']['DIG_UTP_RDREQ_CNT']          = DIG_UTP_RDREQ_CNT.description, DIG_UTP_RDREQ_CNT.decode
registry['decoders']['generic']['DIG_UTP_SAMPLES']            = DIG_UTP_SAMPLES.description, DIG_UTP_SAMPLES.decode
registry['decoders']['generic']['DIG_UTP_START_ADR']          = DIG_UTP_START_ADR.description, DIG_UTP_START_ADR.decode
registry['decoders']['generic']['DIG_XSEG_CTL']               = DIG_XSEG_CTL.description, DIG_XSEG_CTL.decode
registry['decoders']['generic']['DMA_CPUL']                   = DMA_CPUL.description, DMA_CPUL.decode
registry['decoders']['generic']['DMA_CPUU']                   = DMA_CPUU.description, DMA_CPUU.decode
registry['decoders']['generic']['DMA_CSR']                    = DMA_CSR.description, DMA_CSR.decode
registry['decoders']['generic']['DSQ_BASE']                   = DSQ_BASE.description, DSQ_BASE.decode
registry['decoders']['generic']['DSQ_CTL']                    = DSQ_CTL.description, DSQ_CTL.decode
registry['decoders']['generic']['DSQ_MCTR']                   = DSQ_MCTR.description, DSQ_MCTR.decode
registry['decoders']['generic']['DSQ_MEM']                    = DSQ_MEM.description, DSQ_MEM.decode
registry['decoders']['generic']['DSQ_MEM_P']                  = DSQ_MEM_P.description, DSQ_MEM_P.decode
registry['decoders']['generic']['DSQ_MFIFO']                  = DSQ_MFIFO.description, DSQ_MFIFO.decode
registry['decoders']['generic']['DSQ_MFIFO_P']                = DSQ_MFIFO_P.description, DSQ_MFIFO_P.decode
registry['decoders']['generic']['DSQ_STAT']                   = DSQ_STAT.description, DSQ_STAT.decode
registry['decoders']['generic']['EVDSQ']                      = EVDSQ.description, EVDSQ.decode
registry['decoders']['generic']['EVGEN']                      = EVGEN.description, EVGEN.decode
registry['decoders']['generic']['EVMAP']                      = EVMAP.description, EVMAP.decode
registry['decoders']['generic']['EVRDBG']                     = EVRDBG.description, EVRDBG.decode
registry['decoders']['generic']['EVRGEN']                     = EVRGEN.description, EVRGEN.decode
registry['decoders']['generic']['EVTRG_DLY']                  = EVTRG_DLY.description, EVTRG_DLY.decode
registry['decoders']['generic']['FLASH_SPI_CSR']              = FLASH_SPI_CSR.description, FLASH_SPI_CSR.decode
registry['decoders']['generic']['FLASH_SPI_RD']               = FLASH_SPI_RD.description, FLASH_SPI_RD.decode
registry['decoders']['generic']['FLASH_SPI_RD_DMA']           = FLASH_SPI_RD_DMA.description, FLASH_SPI_RD_DMA.decode
registry['decoders']['generic']['FLASH_SPI_WR']               = FLASH_SPI_WR.description, FLASH_SPI_WR.decode
registry['decoders']['generic']['FPGA_DIAG']                  = FPGA_DIAG.description, FPGA_DIAG.decode
registry['decoders']['generic']['FPGA_DIAG_Kayak']            = FPGA_DIAG_Kayak.description, FPGA_DIAG_Kayak.decode
registry['decoders']['generic']['FPGA_REV']                   = FPGA_REV.description, FPGA_REV.decode
registry['decoders']['generic']['FPGA_REV_Kayak']             = FPGA_REV_Kayak.description, FPGA_REV_Kayak.decode
registry['decoders']['generic']['GPIO']                       = GPIO.description, GPIO.decode
registry['decoders']['generic']['I2C_CSR']                    = I2C_CSR.description, I2C_CSR.decode
registry['decoders']['generic']['I2C_RD']                     = I2C_RD.description, I2C_RD.decode
registry['decoders']['generic']['I2C_WR']                     = I2C_WR.description, I2C_WR.decode
registry['decoders']['generic']['ILA_CSR']                    = ILA_CSR.description, ILA_CSR.decode
registry['decoders']['generic']['ILA_DAT']                    = ILA_DAT.description, ILA_DAT.decode
registry['decoders']['generic']['ILA_DAT_P']                  = ILA_DAT_P.description, ILA_DAT_P.decode
registry['decoders']['generic']['ILA_TRG_HO']                 = ILA_TRG_HO.description, ILA_TRG_HO.decode
registry['decoders']['generic']['ILA_TRG_LOC']                = ILA_TRG_LOC.description, ILA_TRG_LOC.decode
registry['decoders']['generic']['ILA_TRG_MSK']                = ILA_TRG_MSK.description, ILA_TRG_MSK.decode
registry['decoders']['generic']['ILA_TRG_VAL']                = ILA_TRG_VAL.description, ILA_TRG_VAL.decode
registry['decoders']['generic']['ITRG_CSR']                   = ITRG_CSR.description, ITRG_CSR.decode
registry['decoders']['generic']['ITRG_CSR_P']                 = ITRG_CSR_P.description, ITRG_CSR_P.decode
registry['decoders']['generic']['JTAG_CSR']                   = JTAG_CSR.description, JTAG_CSR.decode
registry['decoders']['generic']['JTAG_RD0']                   = JTAG_RD0.description, JTAG_RD0.decode
registry['decoders']['generic']['JTAG_RD1']                   = JTAG_RD1.description, JTAG_RD1.decode
registry['decoders']['generic']['JTAG_WR']                    = JTAG_WR.description, JTAG_WR.decode
registry['decoders']['generic']['KAYAK_CONTROL_Kayak']        = KAYAK_CONTROL_Kayak.description, KAYAK_CONTROL_Kayak.decode
registry['decoders']['generic']['KAYAK_STATUS_Kayak']         = KAYAK_STATUS_Kayak.description, KAYAK_STATUS_Kayak.decode
registry['decoders']['generic']['KAYAK_TEST_TEMP_Kayak']      = KAYAK_TEST_TEMP_Kayak.description, KAYAK_TEST_TEMP_Kayak.decode
registry['decoders']['generic']['RSRC_MSK']                   = RSRC_MSK.description, RSRC_MSK.decode
registry['decoders']['generic']['RSRC_MSK_Kayak']             = RSRC_MSK_Kayak.description, RSRC_MSK_Kayak.decode
registry['decoders']['generic']['RSRC_MSK_P']                 = RSRC_MSK_P.description, RSRC_MSK_P.decode
registry['decoders']['generic']['RSRC_MSK_P_Kayak']           = RSRC_MSK_P_Kayak.description, RSRC_MSK_P_Kayak.decode
registry['decoders']['generic']['SAIL_CONTROL']               = SAIL_CONTROL.description, SAIL_CONTROL.decode
registry['decoders']['generic']['SAIL_DCV_CTL']               = SAIL_DCV_CTL.description, SAIL_DCV_CTL.decode
registry['decoders']['generic']['SAIL_PATGEN']                = SAIL_PATGEN.description, SAIL_PATGEN.decode
registry['decoders']['generic']['SAIL_PATGEN_P']              = SAIL_PATGEN_P.description, SAIL_PATGEN_P.decode
registry['decoders']['generic']['SAIL_PATGEN_SZ']             = SAIL_PATGEN_SZ.description, SAIL_PATGEN_SZ.decode
registry['decoders']['generic']['SAIL_STATUS']                = SAIL_STATUS.description, SAIL_STATUS.decode
registry['decoders']['generic']['SAIL_SWITCH_CTL']            = SAIL_SWITCH_CTL.description, SAIL_SWITCH_CTL.decode
registry['decoders']['generic']['SAIL_SWITCH_DEL']            = SAIL_SWITCH_DEL.description, SAIL_SWITCH_DEL.decode
registry['decoders']['generic']['SAIL_TEST_TEMP']             = SAIL_TEST_TEMP.description, SAIL_TEST_TEMP.decode
registry['decoders']['generic']['SAIL_TRG_TEST']              = SAIL_TRG_TEST.description, SAIL_TRG_TEST.decode
registry['decoders']['generic']['SBSLV_REV']                  = SBSLV_REV.description, SBSLV_REV.decode
registry['decoders']['generic']['SBUS_CTL']                   = SBUS_CTL.description, SBUS_CTL.decode
registry['decoders']['generic']['SBUS_LFSR']                  = SBUS_LFSR.description, SBUS_LFSR.decode
registry['decoders']['generic']['SBUS_LFSRU']                 = SBUS_LFSRU.description, SBUS_LFSRU.decode
registry['decoders']['generic']['SBUS_STAT']                  = SBUS_STAT.description, SBUS_STAT.decode
registry['decoders']['generic']['SEG_DIAG']                   = SEG_DIAG.description, SEG_DIAG.decode
registry['decoders']['generic']['SEG_LFSR']                   = SEG_LFSR.description, SEG_LFSR.decode
registry['decoders']['generic']['SEG_LFSRU']                  = SEG_LFSRU.description, SEG_LFSRU.decode
registry['decoders']['generic']['SEG_STATL']                  = SEG_STATL.description, SEG_STATL.decode
registry['decoders']['generic']['SEG_STATU']                  = SEG_STATU.description, SEG_STATU.decode
registry['decoders']['generic']['SPI_CSR']                    = SPI_CSR.description, SPI_CSR.decode
registry['decoders']['generic']['SPI_LFSR_Kayak']             = SPI_LFSR_Kayak.description, SPI_LFSR_Kayak.decode
registry['decoders']['generic']['SPI_RD']                     = SPI_RD.description, SPI_RD.decode
registry['decoders']['generic']['SPI_RD_DMA']                 = SPI_RD_DMA.description, SPI_RD_DMA.decode
registry['decoders']['generic']['SPI_WR']                     = SPI_WR.description, SPI_WR.decode
registry['decoders']['generic']['STATUS_Kayak']               = STATUS_Kayak.description, STATUS_Kayak.decode
registry['decoders']['generic']['STP_CSR']                    = STP_CSR.description, STP_CSR.decode
registry['decoders']['generic']['STP_INSTR']                  = STP_INSTR.description, STP_INSTR.decode
registry['decoders']['generic']['STP_INSTR_P']                = STP_INSTR_P.description, STP_INSTR_P.decode
registry['decoders']['generic']['TAGDELAY']                   = TAGDELAY.description, TAGDELAY.decode
registry['decoders']['generic']['TRG_ARM_SEL_Kayak']          = TRG_ARM_SEL_Kayak.description, TRG_ARM_SEL_Kayak.decode
registry['decoders']['generic']['TRG_EXT_RCV_Kayak']          = TRG_EXT_RCV_Kayak.description, TRG_EXT_RCV_Kayak.decode
registry['decoders']['generic']['TRG_INT_RCV_Kayak']          = TRG_INT_RCV_Kayak.description, TRG_INT_RCV_Kayak.decode
registry['decoders']['generic']['TRG_START_SEL_Kayak']        = TRG_START_SEL_Kayak.description, TRG_START_SEL_Kayak.decode
registry['decoders']['generic']['TRG_STOP_SEL_Kayak']         = TRG_STOP_SEL_Kayak.description, TRG_STOP_SEL_Kayak.decode
