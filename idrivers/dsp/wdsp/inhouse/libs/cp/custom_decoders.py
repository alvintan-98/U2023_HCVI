#!/usr/bin/python3
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa, feng, scale
from ..generic import common
from time import sleep
from .regfile import *
import math

LSB = 1.526e-5
_CHIP_DECIMATION_ADR_    = 0x0201
_JESD_PARAM_L_ = 0x058b
_JESD_PARAM_M_ = 0x058e
_N_PRIME_ = 16

_CH4_OUT_CTRL_1_ = 0x0f1
_CH6_OUT_CTRL_1_ = 0x105    

_CHIP_DECIMATION_RATIOS_ = { 0x00 : 1 #pg 103
                            ,0x01 : 2
                            ,0x08 : 3
                            ,0x02 : 4
                            ,0x05 : 5
                            ,0x09 : 6
                            ,0x03 : 8
                            ,0x06 : 10
                            ,0x0a : 12
                            ,0x07 : 15
                            ,0x04 : 16
                            ,0x0d : 20
                            ,0x0b : 24
                            ,0x0e : 30
                            ,0x0f : 40
                            ,0x0c : 48
                           }

_DDCs_ = (0, 1, 2, 3)
_DDC_ADRS_ = { 0 : (0x310, 0x311, 0x0327)
              ,1 : (0x330, 0x331, 0x0347)
              ,2 : (0x350, 0x351, 0x0367)
              ,3 : (0x370, 0x371, 0x0387)
             }

_DDC_DECIMATION_COMPLEX_REAL_ENABLE_ = 0x8 #bit 4
_DDC_DECIMATION_WIDTH_ = 0x7
_DDC_DECIMATION_CHECK_SECOND_REGISTER_ = _DDC_DECIMATION_WIDTH_
_DDC_DECIMATION_OFFSET_SECOND_REGISTER_ = 4
_DDC_DECIMATION_WIDTH_SECOND_REGISTER_ = 0xf

#        complex to real :                  enabled, disabled
_DDC_DECIMATION_FIRST_REG_VALUES_ = { 0x0 : ( 2,  4)
                                     ,0x1 : ( 4,  8)
                                     ,0x2 : ( 8, 16)
                                     ,0x3 : ( 1,  2)
                                     ,0x4 : ( 3,  6)
                                     ,0x5 : ( 6, 12)
                                     ,0x6 : (12, 24)
                                    }
_DDC_DECIMATION_SECOND_REG_VALUES_ = { 0x0 : (24, 48)
                                      ,0x2 : ( 5, 10)
                                      ,0x3 : (10, 20)
                                      ,0x4 : (20, 40)
                                      ,0x7 : ( 3,  3)
                                      ,0x8 : (15, 15)
                                      ,0x9 : (30, 30)
                                     }


def _checkFirstDdcRegister(val, complex_to_real_enable):
    if complex_to_real_enable is True: # should never happen
        index = 0
    else:
        index = 1
    val = val & _DDC_DECIMATION_WIDTH_
    return _DDC_DECIMATION_FIRST_REG_VALUES_[val][index]

def _checkSecondDdcRegister(reg, adr, complex_to_real_enable):
    if complex_to_real_enable is True: # should never happen
        index = 0
    else:
        index = 1
    val = reg.read(adr)
    val = val >> _DDC_DECIMATION_OFFSET_SECOND_REGISTER_
    val = val & _DDC_DECIMATION_WIDTH_SECOND_REGISTER_
    return _DDC_DECIMATION_SECOND_REG_VALUES_[val][index]

def _getDecimation(reg, ddc):
    whichadrs = _DDC_ADRS_[ddc]
    val = reg.read(whichadrs[0])
    complex_to_real_enable = val & _DDC_DECIMATION_COMPLEX_REAL_ENABLE_ != 0
    if val & _DDC_DECIMATION_WIDTH_ is _DDC_DECIMATION_CHECK_SECOND_REGISTER_:
        return _checkSecondDdcRegister(reg, whichadrs[1], complex_to_real_enable)
    else:
        return _checkFirstDdcRegister(val, complex_to_real_enable)


def _checkWait(reg):
    if (reg.read(KAYAK.KAYAK_STATUS_Kayak) & KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY << KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY_OFFSET) | (reg.read(KAYAK.KAYAK_STATUS_Kayak) & KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY << KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY_OFFSET) == 1:
        sleep(0.01) # sleep approximately 10ms
                
def _getConverterRate(regKayak):
    # get converterRate
    maxFTW = 1 << 48
    clk1074 = 1 << 30
    digDivisor = 16
    digFactor = maxFTW/float(clk1074 * digDivisor)
    _checkWait(regKayak) # if busy, wait ~10ms
    regKayak.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
    _checkWait(regKayak) # if busy, wait ~10ms
    regKayak.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE)) # select freq tuning word
    _checkWait(regKayak) # if busy, wait ~10ms
    data0 = int(regKayak.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
    data1 = int(regKayak.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
    data2 = int(regKayak.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
    data3 = int(regKayak.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
    digFTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
    digConverterClock = digFTW/digFactor
    if digConverterClock == 0:
        print ("***Error***: got %s for the dig converter clock\nCheck if Kayak FW is loaded." % (digConverterClock))
    return digConverterClock

def _getJesdClkCycleMultiplier(regKayak, regAdc, regHmc, slot, seg):
    digConverterClock = _getConverterRate(regKayak)
    fpgaClkDiv = _getFpgaClkDiv(regHmc, seg)
    multiplier = float(fpgaClkDiv/digConverterClock)
    return multiplier

def _getFpgaClkDiv(regHmc, slice):
    retVal = 0
    if slice == 1:
        retVal =  regHmc.read(_CH6_OUT_CTRL_1_) & 0xff 
    else:
        retVal =  regHmc.read(_CH4_OUT_CTRL_1_) & 0xff  
    return retVal

################################################################################
#

class CPIN_FPGA_REV:

    @staticmethod
    def description():
        return ['%6s%6s%4s' % ('MAJOR', 'MINOR', 'REV'),'%6s%6s%4s' % ('-----', '-----', '---')]

    @staticmethod
    def decode(CPIN_FPGA_REV):

        FIELD_MAJOR = (CPIN_FPGA_REV & CPIN.FPGA_REV_MAJOR) >> CPIN.FPGA_REV_MAJOR_OFFSET
        FIELD_MINOR = (CPIN_FPGA_REV & CPIN.FPGA_REV_MINOR) >> CPIN.FPGA_REV_MINOR_OFFSET
        FIELD_REV   = (CPIN_FPGA_REV & CPIN.FPGA_REV_REV)   >> CPIN.FPGA_REV_REV_OFFSET

        return ['%6s%6s%4s' % (ltoa(FIELD_MAJOR)[-1:],ltoa(FIELD_MINOR)[-1:],ltoa(FIELD_REV)[-2:])]

registry['decoders']['custom']['CPIN_FPGA_REV'] = CPIN_FPGA_REV.description, CPIN_FPGA_REV.decode

################################################################################
#

class CLK_DDS_INS_Kayak:

    @staticmethod
    def description():
        return ['%4s%5s%24s' % ('RW', 'INST', "INSTRUCTION_DESCRIPTION"),'%4s%5s%24s' % ('---', '----', "-----------------------")]

    @staticmethod
    def decode(CLK_DDS_INS_Kayak):
        switcher = {
            10: "Serial Port Config",
            11: "Power Down and Reset",
            12: "System Clock Control",
            13: "CMOS Output Divider",
            14: "Frequency Tuning Word",
            15: "Doubler and Drivers",
            16: "DAC Calibration",
            17: "Spur A Control",
            18: "Spur B Control"
        }

        FIELD_RW         = (CLK_DDS_INS_Kayak & KAYAK.CLK_DDS_INS_Kayak_RW)   >> KAYAK.CLK_DDS_INS_Kayak_RW_OFFSET
        if FIELD_RW == 1:
            FIELD_RW     = "R"
        else:
            FIELD_RW     = "W"
        FIELD_INST       = (CLK_DDS_INS_Kayak & KAYAK.CLK_DDS_INS_Kayak_INST) >> KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET
        INST_DESCRIPTION = switcher.get(FIELD_INST-6, "Invalid INST")

        return ['%4s%5s%24s' % ((FIELD_RW)[-1:],ltoa(FIELD_INST)[-2:],(INST_DESCRIPTION))]

registry['decoders']['custom']['CLK_DDS_INS_Kayak'] = CLK_DDS_INS_Kayak.description, CLK_DDS_INS_Kayak.decode

################################################################################
#

class CLK_DDS_SETTLE_Kayak:

    @staticmethod
    def description():
        return ['%5s%12s' % ('TIME', 'TIME(u sec)'),'%5s%12s' % ('----', '-----------')]

    @staticmethod
    def decode(CLK_DDS_SETTLE_Kayak):

        FIELD_TIME     = (CLK_DDS_SETTLE_Kayak & KAYAK.CLK_DDS_SETTLE_Kayak_TIME) >> KAYAK.CLK_DDS_SETTLE_Kayak_TIME_OFFSET
        FIELD_TIME_INT = (FIELD_TIME) # print without 'ltoa' to print integer

        return ['%5s%12s' % (ltoa(FIELD_TIME)[-4:],(FIELD_TIME_INT))]

registry['decoders']['custom']['CLK_DDS_SETTLE_Kayak'] = CLK_DDS_SETTLE_Kayak.description, CLK_DDS_SETTLE_Kayak.decode

################################################################################
#

class CLK_DIG_FREQ_Kayak:

    @staticmethod
    def description():
        return ['%10s%4s%8s' % ('GAIN_ZERO', 'VAL', 'VAL_GHz'),'%10s%4s%8s' % ('---------', '---', '-------')]

    @staticmethod
    def decode(CLK_DIG_FREQ_Kayak):

        FIELD_GAIN_ZERO = (CLK_DIG_FREQ_Kayak & KAYAK.CLK_DIG_FREQ_Kayak_GAIN_ZERO)    >> KAYAK.CLK_DIG_FREQ_Kayak_GAIN_ZERO_OFFSET
        FIELD_VAL       = (CLK_DIG_FREQ_Kayak & KAYAK.CLK_DIG_FREQ_Kayak_VAL)          >> KAYAK.CLK_DIG_FREQ_Kayak_VAL_OFFSET
        FIELD_VAL_GHZ   = str(FIELD_VAL / 10) + "." + str(FIELD_VAL % 10)

        return ['%10s%4s%8s' % (ltoa(FIELD_GAIN_ZERO)[-1:],ltoa(FIELD_VAL)[-2:],(FIELD_VAL_GHZ)[-3:])]

registry['decoders']['custom']['CLK_DIG_FREQ_Kayak'] = CLK_DIG_FREQ_Kayak.description, CLK_DIG_FREQ_Kayak.decode

################################################################################
#

class DIG_ADC_IMM_DATA:

    @staticmethod
    def description():
        return [' %-7s %-15s' % ('VAL','REAL'),' %-7s %-15s' % ('------','--------------',)]

    @staticmethod
    def decode(DIG_ADC_IMM_DATA):

        FIELD_VAL = ((DIG_ADC_IMM_DATA & SAIL.DIG_ADC_IMM_DATA_VAL) >> SAIL.DIG_ADC_IMM_DATA_VAL_OFFSET)
        FIELD_VAL_SWAPPED = (((FIELD_VAL & 0xFF00) >> 8) | ((FIELD_VAL & 0x00FF) << 8))

        return [' %-7s %-15s' % (hex(FIELD_VAL_SWAPPED),common.twos_complement(FIELD_VAL_SWAPPED, 15)*LSB)]

registry['decoders']['custom']['DIG_ADC_IMM_DATA'] = DIG_ADC_IMM_DATA.description, DIG_ADC_IMM_DATA.decode

################################################################################
#

class DIG_CAP_DATA:

    @staticmethod
    def description():
        return [' %--5s' % ('REAL',),' %-15s' % ('--------------',)]

    @staticmethod
    def decode(DIG_CAP_DATA):

        FIELD_VAL = (DIG_CAP_DATA & SAIL.DIG_CAP_DATA_VAL) >> SAIL.DIG_CAP_DATA_VAL_OFFSET

        return [' %-15s' % (common.twos_complement(FIELD_VAL, 15)*LSB)]

registry['decoders']['custom']['DIG_CAP_DATA'] = DIG_CAP_DATA.description, DIG_CAP_DATA.decode

################################################################################
#

class DIG_TRG_POS_DEL:

    @staticmethod
    def description():
        return [' %-8s' % ('DELAY(s)',),' %8s' % ('--------',)]

    @staticmethod
    def decodex(DIG_TRG_POS_DEL, reg, regKayak, regAdc, regHmc, slot, seg):

        #FIELD_VAL = (DIG_TRG_POS_DEL & SAIL.DIG_TRG_POS_DEL_VAL) >> SAIL.DIG_TRG_POS_DEL_VAL_OFFSET
        digTrgPosDelRead = (reg.read(SAIL.DIG_TRG_POS_DEL) & SAIL.DIG_TRG_POS_DEL_VAL) >> SAIL.DIG_TRG_POS_DEL_VAL_OFFSET
        jesdClkCycleMultiplier = _getJesdClkCycleMultiplier(regKayak, regAdc, regHmc, slot, seg)
        trigPosDelay = float(jesdClkCycleMultiplier*digTrgPosDelRead)

        return [' %-8s' % ("{0:.2E}".format(trigPosDelay))]

registry['decoders']['complex']['DIG_TRG_POS_DEL'] = DIG_TRG_POS_DEL.description, DIG_TRG_POS_DEL.decodex

################################################################################
#

class DIG_TRG_NEG_DEL:

    @staticmethod
    def description():
        return [' %-9s' % ('DELAY(s)',),' %9s' % ('---------',)]

    @staticmethod
    def decodex(DIG_TRG_NEG_DEL, reg, regKayak, regAdc, regHmc, slot, seg):

        #FIELD_VAL = (DIG_TRG_NEG_DEL & SAIL.DIG_TRG_NEG_DEL_VAL) >> SAIL.DIG_TRG_NEG_DEL_VAL_OFFSET
        digTrgNegDelRead = (reg.read(SAIL.DIG_TRG_NEG_DEL) & SAIL.DIG_TRG_NEG_DEL_VAL) >> SAIL.DIG_TRG_NEG_DEL_VAL_OFFSET
        jesdClkCycleMultiplier = _getJesdClkCycleMultiplier(regKayak, regAdc, regHmc, slot, seg)
        trigNegDelay = float(jesdClkCycleMultiplier*digTrgNegDelRead)
        if digTrgNegDelRead > 1:
            trigNegDelay = -1*trigNegDelay

        return [' %-9s' % ("{0:.2E}".format(trigNegDelay))]

registry['decoders']['complex']['DIG_TRG_NEG_DEL'] = DIG_TRG_NEG_DEL.description, DIG_TRG_NEG_DEL.decodex

################################################################################
#

class DIG_DPATH_DEL:

    @staticmethod
    def description():
        return [' %-8s' % ('DELAY(s)',),' %8s' % ('--------',)]

    @staticmethod
    def decodex(DIG_DPATH_DEL, reg, regKayak, regAdc, regHmc, slot, seg):

        #FIELD_VAL = (DIG_DPATH_DEL & SAIL.DIG_DPATH_DEL_VAL) >> SAIL.DIG_DPATH_DEL_VAL_OFFSET
        digDpathDelRead = (reg.read(SAIL.DIG_DPATH_DEL) & SAIL.DIG_DPATH_DEL_VAL) >> SAIL.DIG_DPATH_DEL_VAL_OFFSET
        jesdClkCycleMultiplier = _getJesdClkCycleMultiplier(regKayak, regAdc, regHmc, slot, seg)
        dpathDelay = float(jesdClkCycleMultiplier*digDpathDelRead)

        return [' %-8s' % ("{0:.2E}".format(dpathDelay))]

registry['decoders']['complex']['DIG_DPATH_DEL'] = DIG_DPATH_DEL.description, DIG_DPATH_DEL.decodex

################################################################################
#

class DIG_UTP_PERIOD:

    @staticmethod
    def description():
        return [' %9s' % ('PERIOD(s)',),' %9s' % ('---------',)]

    @staticmethod
    def decodex(DIG_UTP_PERIOD, reg, regKayak, regAdc, regHmc, slot, seg):

        #FIELD_VAL = (DIG_UTP_PERIOD & SAIL.DIG_UTP_PERIOD_VAL) >> SAIL.DIG_UTP_PERIOD_VAL_OFFSET
        digTrgPosDelRead = (reg.read(SAIL.DIG_UTP_PERIOD) & SAIL.DIG_UTP_PERIOD_VAL) >> SAIL.DIG_UTP_PERIOD_VAL_OFFSET
        jesdClkCycleMultiplier = _getJesdClkCycleMultiplier(regKayak, regAdc, regHmc, slot, seg)
        utpPeriod = float(jesdClkCycleMultiplier*digTrgPosDelRead)

        return [' %-9s' % ("{0:.2E}".format(utpPeriod))]

        #return ['%9s' % (ltoa(FIELD_VAL)[-8:])]

registry['decoders']['complex']['DIG_UTP_PERIOD'] = DIG_UTP_PERIOD.description, DIG_UTP_PERIOD.decodex

################################################################################
#

class DIG_PWR_TRG_CTL:

    @staticmethod
    def description():
        return ['%14s%13s%8s %8s %8s %8s' % ('PWR_TRG_STATE', 'RISE_OR_FALL', 'WIN2RAW', 'WIN2VAL', 'WIN1RAW', 'WIN1VAL'),'%14s%13s%8s %8s %8s %8s' % ('-------------', '------------', '-------', '-------', '-------', '-------')]
        
    @staticmethod
    def decodex(DIG_PWR_TRG_CTL, reg, regKayak, regAdc, regHmc, slot, seg):

        FIELD_VAL = DIG_PWR_TRG_CTL
        FIELD_PWR_TRG_STATE = (FIELD_VAL & SAIL.DIG_PWR_TRG_CTL_PWR_TRG_STATE) >> SAIL.DIG_PWR_TRG_CTL_PWR_TRG_STATE_OFFSET
        FIELD_RISE_OR_FALL = (FIELD_VAL & SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL) >> SAIL.DIG_PWR_TRG_CTL_RISE_OR_FALL_OFFSET
        FIELD_WINDOW2 = (FIELD_VAL & SAIL.DIG_PWR_TRG_CTL_WINDOW2) >> SAIL.DIG_PWR_TRG_CTL_WINDOW2_OFFSET
        if FIELD_WINDOW2 == 0:
            FIELD_WINDOW2 = 4096

        digConverterClock = _getConverterRate(regKayak)
        decimationReadAdc = regAdc.read(_CHIP_DECIMATION_ADR_) & 0xf
        decimationAdc = _CHIP_DECIMATION_RATIOS_[decimationReadAdc]
        if decimationAdc != 1:
            decimationAdc = _getDecimation(regAdc, 0) # DDC0
        decimationFpgaRead = (reg.read(SAIL.DIG_DSP) & SAIL.DIG_DSP_FPGA_DSP_DECIM) >> SAIL.DIG_DSP_FPGA_DSP_DECIM_OFFSET
        decimationFpga = 2**decimationFpgaRead
        decimationTotal = decimationAdc * decimationFpga
        sampleRate = float(digConverterClock/1e6)
        if decimationTotal != 0:
            sampleRate = float((digConverterClock/decimationTotal)/1e6)
        FIELD_WINDOW1 = (FIELD_VAL & SAIL.DIG_PWR_TRG_CTL_WINDOW1) >> SAIL.DIG_PWR_TRG_CTL_WINDOW1_OFFSET
        if FIELD_WINDOW1 == 0:
            FIELD_WINDOW1 = 4096
            
        floatWin2 = "N/A"
        floatWin1 = "N/A"
        if (sampleRate != 0.0):    
            floatWin2 = float(FIELD_WINDOW2 / sampleRate)            
            floatWin1 = float(FIELD_WINDOW1 / sampleRate)
        return ['%14s%13s%8s %-8s %8s %-8s' % (ltoa(FIELD_PWR_TRG_STATE)[-1:],ltoa(FIELD_RISE_OR_FALL)[-1:],ltoa(FIELD_WINDOW2)[-3:],"{0:.2E}".format(floatWin2), ltoa(FIELD_WINDOW1)[-3:], "{0:.2E}".format(floatWin1))]

registry['decoders']['complex']['DIG_PWR_TRG_CTL'] = DIG_PWR_TRG_CTL.description, DIG_PWR_TRG_CTL.decodex

################################################################################
#

class DIG_PWR_TRG_LVL1:

    @staticmethod
    def description():
        return ['%9s%18s' % ('VAL', 'FloatVal(dBm)'),'%9s%18s' % ('--------', '-------------')]

    @staticmethod
    def decode(DIG_PWR_TRG_LVL1):

        FIELD_VAL = (DIG_PWR_TRG_LVL1 & SAIL.DIG_PWR_TRG_LVL1_VAL) >> SAIL.DIG_PWR_TRG_LVL1_VAL_OFFSET
        floatValRead = 1e-21
        if (FIELD_VAL != 0):
            floatValRead = float(FIELD_VAL)
        floatVal = float(10 * math.log10((floatValRead * (SAIL.DIG_MEMDAT_VAL_LSB*SAIL.DIG_MEMDAT_VAL_LSB)) * 1000 * 4096))
        return ['%9s%13s' % (ltoa(FIELD_VAL)[-8:], "{0:.2E}".format(floatVal))]

registry['decoders']['custom']['DIG_PWR_TRG_LVL1'] = DIG_PWR_TRG_LVL1.description, DIG_PWR_TRG_LVL1.decode

################################################################################
#

class DIG_PWR_TRG_LVL2:

    @staticmethod
    def description():
        return ['%9s%18s' % ('VAL', 'FloatVal(dBm)'),'%9s%18s' % ('--------', '-------------')]

    @staticmethod
    def decode(DIG_PWR_TRG_LVL2):

        FIELD_VAL = (DIG_PWR_TRG_LVL2 & SAIL.DIG_PWR_TRG_LVL2_VAL) >> SAIL.DIG_PWR_TRG_LVL2_VAL_OFFSET
        floatValRead = 1e-21
        if (FIELD_VAL != 0):
            floatValRead = float(FIELD_VAL)
        floatVal = float(10 * math.log10((floatValRead * (SAIL.DIG_MEMDAT_VAL_LSB*SAIL.DIG_MEMDAT_VAL_LSB)) * 1000 * 4096))
        return ['%9s%13s' % (ltoa(FIELD_VAL)[-8:], "{0:.2E}".format(floatVal))]

registry['decoders']['custom']['DIG_PWR_TRG_LVL2'] = DIG_PWR_TRG_LVL2.description, DIG_PWR_TRG_LVL2.decode

################################################################################
#

