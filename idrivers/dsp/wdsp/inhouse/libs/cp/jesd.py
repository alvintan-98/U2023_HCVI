#!/usr/bin/python3
import os, sys, re

from ..generic.registry import registry, Registry
from ..generic.dataload import *
from ..generic.utils import ltoa
from ..generic import common
from ..generic import regaddr
from .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
from . import constants
from .plotters import *

from .dumperutil import findpath, uniqueslots

from decimal import Decimal, ROUND_HALF_UP

import time
import timeit
import numpy as np

from . import dumpers

from . import customdigregs
from time import sleep
from .common import WdspCommon
from ..recipes.dig_reset import do, sync, resync, quicksync 

## ---------------------------------------------------------------------------

################################################################################
# class provides access to support jesd functions
################################################################################
#
class WdspJESD:

    _MAX_SAMPLES_ = 0x400  # 1K (1024)
    _regSailboat = None
    _SINE_ = 'sine'
    _ALLOWED_ADC_JESD_REGISTERS_ = sorted(
        list(range(0x571, 0x575)) + 
        [0x578] + 
        list(range(0x580, 0x582)) + 
        list(range(0x583, 0x593)) + 
        list(range(0x5a0, 0x5a4)) + 
        [0x5b0] + 
        list(range(0x5b2, 0x5b4)) + 
        list(range(0x5b5, 0x5b7)) + 
        list(range(0x5bf, 0x5cc)) + 
        [0x1222] + 
        [0x1228] + 
        [0x1262]
        )
    _ALLOWED_FPGA_JESD_REGISTERS_ = sorted(
        list(range(0x0, 0x03d, 4))  + 
        list(range(0x800, 0x831, 4)) + 
        list(range(0x840, 0x871, 4)) + 
        list(range(0x880, 0x8b1, 4)) + 
        list(range(0x8c0, 0x8f1, 4)) + 
        list(range(0x900, 0x931, 4)) + 
        list(range(0x940, 0x971, 4)) + 
        list(range(0x980, 0x9b1, 4)) + 
        list(range(0x9c0, 0x9f1, 4))
        )

    _SYSREF_SETUP_SCORE_ = {
        0x00: -27, 0x01: -26, 0x02: -25, 0x03: -24, 0x04: -23, 0x05: -22,
        0x06: -21, 0x07: -20, 0x08: -12, 0x18: -11, 0x28: -10, 0x38:  -9, 
        0x48:  -8, 0x58:  -7, 0x68:  -6, 0x78:  -5, 0x80:  11, 0x88:  -4, 
        0x89:  -3, 0x8a:  -2, 0x8b:  -1, 0x8c:   0, 0x8d:   1, 0x8e:   2, 
        0x8f:   3, 0x90:  20, 0xa0:  21, 0xb0:  22, 0xc0:  23, 0xd0:  24, 
        0xe0:  25, 0xf0:  26}
    _SYSREF_SETUP_STATUS_ = {
        0x00: "Very Bad", 0x01: "Bad" , 0x02: "Bad" , 0x03: "Bad" , 0x04: "Bad" , 0x05: "Bad" ,
        0x06: "Bad"     , 0x07: "Bad" , 0x08: "OK"  , 0x18: "OK"  , 0x28: "OK"  , 0x38: "OK"  ,
        0x48: "OK"      , 0x58: "OK"  , 0x68: "OK"  , 0x78: "OK"  , 0x80: "OK"  , 0x88: "OK"  , 
        0x89: "Good"    , 0x8a: "Good", 0x8b: "Good", 0x8c: "Good", 0x8d: "Good", 0x8e: "Good",
        0x8f: "Good"    , 0x90: "Bad" , 0xa0: "Bad" , 0xb0: "Bad" , 0xc0: "Bad" , 0xd0: "Bad" , 
        0xe0: "Bad"     , 0xf0: "Bad"}

    ############################################################################
    @staticmethod
    def jesd(params):
        '''Provides access to registers and controls for the Sailboat FPGA and ADC JESD aspect of the wdsp_dig instrument.\n\nCan display a report of the JESD subsystem state.\nCan reset the JESD subsystem.\nCan set the ADC test mode and test data.\nCan load the FPGA capture memory with values, or dump the values already in memory to the console or a file.\nCan dump the JESD oriented registers for the Sailboat and ADC to a file.\n\nTo see a list of commands call wdspd jesd help -v\nwdspd jesd help -vv will give an example of each command's usage.\nwdspd jesd help -vvv will give more detailed information on each command\n'''

    ############################################################################
    # Write to DIG_JESD_PHY_DAT hydrant (using AXI-Lite interface to JESD RX PHY IP)
    @staticmethod
    def _writeToPhyJesd(reg, addr, value):
        reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)   # write to DIG_JESD_PHY_DAT_P
        reg.write(SAIL.DIG_JESD_PHY_DAT, value)  # write to DIG_JESD_PHY_DAT
        pass
    
    ############################################################################
    # Read from DIG_JESD_PHY_DAT hydrant (using AXI-Lite interface to JESD RX PHY IP)
    @staticmethod
    def _readFromPhyJesd(reg, addr):
        reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)
        return reg.read(SAIL.DIG_JESD_PHY_DAT) & SAIL.DIG_JESD_PHY_DAT_VAL

    ############################################################################
    # Write to QPLL registers in GTHE4_COMMON register space (Table C-1 in UG576), using DRP mailbox access
    @staticmethod
    def _drpWriteCmn(reg, drpAddr, drpData):
       WdspJESD._writeToPhyJesd(reg, 0x108, drpData)
       WdspJESD._writeToPhyJesd(reg, 0x104, drpAddr | 0x80000000)
    
    ############################################################################
    # Read from QPLL registers in GTHE4_COMMON register space (Table C-1 in UG576), using DRP mailbox access
    @staticmethod
    def _drpReadCmn(reg, drpAddr):
       WdspJESD._writeToPhyJesd(reg, 0x104, drpAddr | 0x40000000)
       drpRead = WdspJESD._readFromPhyJesd(reg, 0x10C) & 0xffffffff
       return drpRead
    
    ############################################################################
    # Write to PLL registers in GTHE4_CHANNEL register space (Table C-2 in UG576), using DRP mailbox access
    @staticmethod
    def _drpWriteXcvr(reg, drpAddr, drpData):
       WdspJESD._writeToPhyJesd(reg, 0x208, drpData)
       WdspJESD._writeToPhyJesd(reg, 0x204, drpAddr | 0x80000000)
    
    ############################################################################
    # Read from PLL registers in GTHE4_CHANNEL register space (Table C-2 in UG576), using DRP mailbox access
    @staticmethod
    def _drpReadXcvr(reg, drpAddr):
       WdspJESD._writeToPhyJesd(reg, 0x204, drpAddr | 0x40000000)
       drpRead = WdspJESD._readFromPhyJesd(reg, 0x20C) & 0xffffffff
       return drpRead
    
    ############################################################################
    @staticmethod
    def _getPllName(reg):
        val = WdspJESD._readFromPhyJesd(reg, 0x410) & 0x3
        retVal = ""
        if val == 0x3:
            retVal = "QPLL0"
        elif val == 0x2:
            retVal = "QPLL1"
        else: # val == 0x0
            retVal = "CPLL"
        return retVal

    ############################################################################
    @staticmethod
    def _getRxOutDiv(reg):
        retVal = ""
        for i in range(0x8):
            WdspJESD._writeToPhyJesd(reg, 0x24, i)
            if i == 0:
                readBackVal = WdspJESD._drpReadXcvr(reg, 0x63) & 0x7
            else:
                if (WdspJESD._drpReadXcvr(reg, 0x63) & 0x7) != readBackVal:
                    return "<-->"
        if readBackVal == 0:
            retVal = "1"
        elif readBackVal == 1:
            retVal = "2"
        elif readBackVal == 2:
            retVal = "4"
        elif readBackVal == 3:
            retVal = "8"
        elif readBackVal == 4:
            retVal = "16"
        else:
            retVal = "Undefined"
        return retVal

    ############################################################################
    @staticmethod
    def _getRefClkDiv(reg):
        maskedShiftedReadBackVal = 0
        retVal = ""
        pllName = WdspJESD._getPllName(reg)
        if pllName == "QPLL0":
            for i in range(0x2):
                WdspJESD._writeToPhyJesd(reg, 0x24, i)
                if i == 0:
                    maskedShiftedReadBackVal = (WdspJESD._drpReadCmn(reg, 0x18) & 0xf80) >> 7
                else:
                    if ((WdspJESD._drpReadCmn(reg, 0x18) & 0xf80) >> 7) != maskedShiftedReadBackVal:
                        return "<-->"
        elif pllName == "QPLL1":
            for i in range(0x2):
                WdspJESD._writeToPhyJesd(reg, 0x24, i)
                if i == 0:
                    maskedShiftedReadBackVal = (WdspJESD._drpReadCmn(reg, 0x98) & 0xf80) >> 7
                else:
                    if ((WdspJESD._drpReadCmn(reg, 0x98) & 0xf80) >> 7) != maskedShiftedReadBackVal:
                        return "<-->"
        else: # CPLL : Should never get here
            for i in range(0x8):
                WdspJESD._writeToPhyJesd(reg, 0x24, i)
                if i == 0:
                    maskedShiftedReadBackVal = (WdspJESD._drpReadCmn(reg, 0x2A) & 0xF800) >> 11
                else:
                    if ((WdspJESD._drpReadCmn(reg, 0x2A) & 0xF800) >> 11) != maskedShiftedReadBackVal:
                        return "<-->"
        if (maskedShiftedReadBackVal & 0x1F) == 0:
            retVal = "2"
        elif (maskedShiftedReadBackVal & 0x1F) == 1:
            retVal = "3"
        elif (maskedShiftedReadBackVal & 0x1F) == 2:
            retVal = "4"
        elif (maskedShiftedReadBackVal & 0x1F) == 16:
            retVal = "1"
        else:
            retVal = "Undefined!"
        #print ("maskedShiftedReadBackVal", maskedShiftedReadBackVal)
        return retVal

    ############################################################################
    @staticmethod
    def _getFbDiv(reg):
        cpllReadBack = False
        readBackValN1 = 0
        readBackValN2 = 0
        decodedN1 = "0"
        decodedN2 = "0"
        pllName = WdspJESD._getPllName(reg)
        if pllName == "QPLL0":
            for i in range(0x2):
                WdspJESD._writeToPhyJesd(reg, 0x24, i)
                if i == 0:
                    readBackVal = (WdspJESD._drpReadCmn(reg, 0x14) & 0xff)
                else:
                    if ((WdspJESD._drpReadCmn(reg, 0x14) & 0xff)) != readBackVal:
                        return "<-->"
        elif pllName == "QPLL1":
            for i in range(0x2):
                WdspJESD._writeToPhyJesd(reg, 0x24, i)
                if i == 0:
                    readBackVal = (WdspJESD._drpReadCmn(reg, 0x94) & 0xff)
                else:
                    if ((WdspJESD._drpReadCmn(reg, 0x94) & 0xff)) != readBackVal:
                        return "<-->"
        else: # CPLL : Should never get here
            cpllReadBack = True
            for i in range(0x8):
                WdspJESD._writeToPhyJesd(reg, 0x24, i)
                if i == 0:
                    readBackValN1 = (WdspJESD._drpReadCmn(reg, 0x28) & 0xff00) >> 8
                    readBackValN2 = (WdspJESD._drpReadCmn(reg, 0x28) & 0x80) >> 7
                else:
                    if ((WdspJESD._drpReadCmn(reg, 0x28) & 0xff00) >> 8) != readBackValN1:
                        return "<-->"
                    if ((WdspJESD._drpReadCmn(reg, 0x28) & 0x80) >> 7) != readBackValN2:
                        return "<-->"
        if cpllReadBack:
            if readBackValN1 == 0:
                decodedN1 = "2"
            elif readBackValN1 == 1:
                decodedN1 = "3"
            elif readBackValN1 == 3:
                decodedN1 = "4"
            elif readBackValN1 == 5:
                decodedN1 = "6"
            elif readBackValN1 == 6:
                decodedN1 = "8"
            elif readBackValN1 == 7:
                decodedN1 = "10"
            elif readBackValN1 == 13:
                decodedN1 = "12"
            elif readBackValN1 == 14:
                decodedN1 = "16"
            elif readBackValN1 == 15:
                decodedN1 = "20"
            elif readBackValN1 == 16:
                decodedN1 = "1"
            else:
                decodedN1 = "Invalid"

            if readBackValN2 == 0:
                decodedN2 = "4"
            elif readBackValN2 == 1:
                decodedN2 = "5"
            else:
                decodedN2 = "Invalid"
            if decodedN1 == "Invalid" or decodedN2 == "Invalid":
                retVal = "Invalid"
            else:
                retVal = str(int(decodedN1) * int(decodedN2))
        else:
            retVal = str((readBackVal & 0xff) + 2)
            #print ("readBackVal", readBackVal)
        return retVal

    ############################################################################
    @staticmethod
    def reset(params):
        """reset\n\nResets the JESD interface by running the recipe specified in dig_reset's do function."""
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1

        for slot, seg in  params.pins.units:
            if prevSlot != slot:
                print ("%s %s" % ("Resetting JESD for slot", slot))
                regs = {'fpgaS1' : WdspCommon._getSailboat(slot, 1),
                        'fpgaS2' : WdspCommon._getSailboat(slot, 2),
                         'adcS1' : WdspCommon._getDigAdcChan(slot, 1),
                         'adcS2' : WdspCommon._getDigAdcChan(slot, 2),
                         'adcS3' : WdspCommon._getDigAdcChan(slot, 3),
                         'adcS4' : WdspCommon._getDigAdcChan(slot, 4),
                           'hmc' : WdspCommon._getDigHmc(slot)}
                do(regs, slot)
                prevSlot = slot
        print ()
        return True

    ############################################################################
    # TODO : Determine WdspJESD correct behaviors for simulation in any given supported usage scenario

    @staticmethod
    def _getLanesInUse(lanes):
        ret = ""
        hexLanes = int(lanes, 16)
        if (hexLanes & 0x80):
            ret += "7"
        else:
            ret += " "
        if (hexLanes & 0x40):
            ret += "6"
        else:
            ret += " "
        if (hexLanes & 0x20):
            ret += "5"
        else:
            ret += " "
        if (hexLanes & 0x10):
            ret += "4"
        else:
            ret += " "
        if (hexLanes & 0x08):
            ret += "3"
        else:
            ret += " "
        if (hexLanes & 0x04):
            ret += "2"
        else:
            ret += " "
        if (hexLanes & 0x02):
            ret += "1"
        else:
            ret += " "
        if (hexLanes & 0x01):
            ret += "0"
        else:
            ret += " "
        return ret

    ############################################################################
    @staticmethod
    def _getAdcJesdLinkStatus(readVal):
        ret = "Test Mode<"
        intReadVal = int(readVal,16)
        if (intReadVal == 1):
            ret += "CHKRBD"
        elif (intReadVal == 2):
            ret += "1/0 word toggle"
        elif (intReadVal == 3):
            ret += "31-bit PN Seq"
        elif (intReadVal == 4):
            ret += "23-bit PN Seq"
        elif (intReadVal == 5):
            ret += "15-bit PN Seq"
        elif (intReadVal == 6):
            ret += "9-bit PN Seq"
        elif (intReadVal == 7):
            ret += "7-bit PN Seq"
        elif (intReadVal == 8):
            ret += "Ramp"
        elif (intReadVal == 14):
            ret += "Continuous User"
        elif (intReadVal == 15):
            ret += "User"
        else:
            ret += "Undefined!"
        ret += ">"
        return ret

#    ############################################################################
#    @staticmethod
#    def _getAdcSysrefSetupStatus(readVal):
#        ret = readVal + " ("
#        hexReadVal = int(readVal, 16)
#        if (hexReadVal > 0x8):
#            ret += "Good"
#        elif (hexReadVal == 0x8):
#            ret += "Ok"
#        elif (hexReadVal == 0x0):
#            ret += "Unknown"
#        else: # hexReadVal is between 0x1 and 0x7
#            ret += "Error"
#        ret += ")"
#        return ret

#    ############################################################################
#    @staticmethod
#    def _getAdcSysrefHoldStatus(readVal):
#        ret = readVal + " ("
#        hexReadVal = int(readVal, 16)
#        if (hexReadVal > 0x8):
#            ret += "Error"
#        elif (hexReadVal == 0x8) or (hexReadVal == 0x0):
#            ret += "Unknown"
#        else:
#            ret += "Ok"
#        ret += ")"
#        return ret

    ############################################################################
    @staticmethod
    def _getAdcSysrefSetupAndHoldScore(readVal):
        ret = ""
        score = WdspJESD._SYSREF_SETUP_SCORE_.get(readVal, -50)        
        ret = str(score) + " (" 
        if (score == -50):            
            ret += "Error"
        else:
            ret += WdspJESD._SYSREF_SETUP_STATUS_[readVal]

        ret += ")"
        return ret


    ############################################################################
    @staticmethod
    def _getAdcJesdParameterFStatus(readVal):
        ret = ""
        hexReadVal = int(readVal, 16)
        if (hexReadVal == 0):
            ret = "1"
        elif (hexReadVal == 1):
            ret = "2"
        elif (hexReadVal == 2):
            ret = "3"
        elif (hexReadVal == 3):
            ret = "4"
        elif (hexReadVal == 5):
            ret = "6"
        elif (hexReadVal == 7):
            ret = "8"
        elif (hexReadVal == 15):
            ret = "16"
        else:
            ret = "Undefined!"
        return ret

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterKandSStatus(readVal):
        ret = ""
        hexReadVal = int(readVal, 16)
        ret = str(hexReadVal + 1)
        return ret

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterKStatus(readVal):
        return WdspJESD._getAdcJesdParameterKandSStatus(readVal)

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterSStatus(readVal):
        return WdspJESD._getAdcJesdParameterKandSStatus(readVal)

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterLandMStatus(readVal):
        ret = ""
        hexReadVal = int(readVal, 16)
        if (hexReadVal == 0):
            ret = "1"
        elif (hexReadVal == 1):
            ret = "2"
        elif (hexReadVal == 3):
            ret = "4"
        elif (hexReadVal == 7):
            ret = "8"
        else:
            ret = "Undefined!"
        return ret

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterLStatus(readVal):
        return WdspJESD._getAdcJesdParameterLandMStatus(readVal)

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterMStatus(readVal):
        return WdspJESD._getAdcJesdParameterLandMStatus(readVal)

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterNStatus(readVal):
        ret = ""
        hexReadVal = int(readVal, 16)
        if (isSim()):
            hexReadVal = 15

        if (5 < hexReadVal and hexReadVal < 16):
            ret = str(hexReadVal + 1)
        else:
            ret = "Undefined!"
        return ret

    ############################################################################
    @staticmethod
    def _getAdcJesdParameterNNotStatus(readVal):
        ret = ""
        hexReadVal = int(readVal, 16)
        if (isSim()):
            hexReadVal = 15

        if (hexReadVal == 7):
            ret = "8"
        elif (hexReadVal == 11):
            ret = "12"
        elif (hexReadVal == 15):
            ret = "16"
        elif (hexReadVal == 0):
            ret = "0"
        else:
            ret = "Undefined!"
        return ret

    ############################################################################
    @staticmethod
    def _getChipDecimationRatio(readVal):
        ret = ""
        hexReadVal = int(readVal, 16)
        if (hexReadVal == 0):
            ret = "1"
        elif (hexReadVal == 1):
            ret = "2"
        elif (hexReadVal == 2):
            ret = "4"
        elif (hexReadVal == 3):
            ret = "8"
        elif (hexReadVal == 4):
            ret = "16"
        elif (hexReadVal == 5):
            ret = "5"
        elif (hexReadVal == 6):
            ret = "10"
        elif (hexReadVal == 7):
            ret = "15"
        elif (hexReadVal == 8):
            ret = "3"
        elif (hexReadVal == 9):
            ret = "6"
        elif (hexReadVal == 10):
            ret = "12"
        elif (hexReadVal == 11):
            ret = "24"
        elif (hexReadVal == 12):
            ret = "48"
        elif (hexReadVal == 13):
            ret = "20"
        elif (hexReadVal == 14):
            ret = "30"
        else: # hexReadVal == 15
            ret = "40"
        return ret

    ############################################################################
    @staticmethod
    def _getAdcJesdLaneRateRangeStatus(readVal):
        ret = ""
        hexReadVal = int(readVal, 16)
        if (hexReadVal == 0):
            ret = "6.75 to 13.5"
        elif (hexReadVal == 1):
            ret = "3.375 to 6.75"
        elif (hexReadVal == 3):
            ret = "13.5 to 16"
        elif (hexReadVal == 5):
            ret = "1.6875 to 3.375"
        else:
            ret = "Undefined!"
        return ret

    ############################################################################
    @staticmethod
    def display(params):
        """display\n\nDisplay a report of the FPGA and ADC JESD status.\nUsing the -v option will cause the report to also contain info about HMC channels not connected to a slice\nand all JESD registers rather than only the ones not in their default state."""

        maxFTW = 1 << 48
        clk1074 = 1 << 30
        digDivisor = 16
        digFactor = maxFTW/float(clk1074 * digDivisor)
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins
        verbose = params['verbose']
        prevSlot = -1
        fpga_pll_reg_x304 = [] # QPLL0 Power Down
        fpga_pll_reg_x308 = [] # QPLL1 Power Down
        fpga_pll_reg_x404 = [] # RXPD (RX Power Down)
        fpga_pll_reg_x410 = [] # Receive PLL Clock Select
        fpga_pll_reg_x424 = [] # RX System Reset
        fpga_pll_reg_x604 = [] # RXPOLARITY
        fpga_pll_reg_x608 = [] # RXLPMEN
        fpga_pll_reg_x60c = [] # RXDFELPMRESET
        fpga_pll_reg_x014 = [] # QPLL0 FB_DIV
        fpga_pll_reg_x018 = [] # QPLL0 REFCLK_DIV
        fpga_pll_reg_x094 = [] # QPLL1 FB_DIV
        fpga_pll_reg_x098 = [] # QPLL1 REFCLK_DIV
        fpga_pll_reg_x063 = [] # RXOUT_DIV

        for slot, seg in params.pins.units:
            if slot != prevSlot:
                reg = WdspCommon._getKayak(slot)

                data0 = int(reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
                data1 = int(reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
                data2 = int(reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
                data3 = int(reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
                digFTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
                dig_converter_clock = digFTW/digFactor # Also known as "ADC Clock Freq"

            regSail = WdspCommon._getSailboat(slot, seg)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x004)
            fpga_reg_x004 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            fpga_jesd_reset               = "Active" if (int(fpga_reg_x004 & 0x1) == 1) else "Complete"
            regSail.write(SAIL.DIG_JESD_INTREG_P,0xC)
            fpga_reg_x00C = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            fpga_jesd_scrambling          = "Enabled" if (int(fpga_reg_x00C & 0x1) == 1) else "Disabled"
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x10)
            fpga_reg_x010 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x18)
            fpga_reg_x018 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x1C)
            fpga_reg_x01C = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x20)
            fpga_reg_x020 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            fpga_jesd_parameter_f         = int(fpga_reg_x020  & 0xff)+1
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x24)
            fpga_reg_x024 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            fpga_jesd_parameter_k         = int(fpga_reg_x024 & 0x1f)+1
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x28)
            fpga_reg_x028 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            lanes_in_use = int(fpga_reg_x028 & 0xff)
            fpga_jesd_parameter_l         = hex(lanes_in_use)
            fpga_jesd_lanes_in_use        = WdspJESD._getLanesInUse(hex(lanes_in_use))
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x2C)
            fpga_reg_x02C = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x30)
            fpga_reg_x030 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x34)
            fpga_reg_x034 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x38)
            fpga_reg_x038 = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL)
            regSail.write(SAIL.DIG_JESD_INTREG_P,0x3C)
            fpga_reg_x03C = int(regSail.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL) 
            sync_status = fpga_reg_x038
            fpga_jesd_sync                = "Achieved" if ((sync_status & 0x1) == 1) else "Not Achieved"
            fpga_jesd_sysref              = "Captured" if (((sync_status & 0x10000) >> 16) == 1) else "Not Captured"
            pllName = WdspJESD._getPllName(regSail)
            refClkDiv = WdspJESD._getRefClkDiv(regSail)
            fbDiv = WdspJESD._getFbDiv(regSail)
            rxOutDiv = WdspJESD._getRxOutDiv(regSail)
            fpga_pll_reg_x008 = WdspJESD._readFromPhyJesd(regSail, 0x008)
            fpga_pll_reg_x00c = WdspJESD._readFromPhyJesd(regSail, 0x00c)
            fpga_pll_reg_x080 = WdspJESD._readFromPhyJesd(regSail, 0x080)

            for i in range(0x2):
                WdspJESD._writeToPhyJesd(regSail, 0x24, i)
                fpga_pll_reg_x304.append(WdspJESD._readFromPhyJesd(regSail, 0x304))
                fpga_pll_reg_x308.append(WdspJESD._readFromPhyJesd(regSail, 0x308))
                fpga_pll_reg_x014.append(WdspJESD._drpReadCmn(regSail, 0x014))
                fpga_pll_reg_x018.append(WdspJESD._drpReadCmn(regSail, 0x018))
                fpga_pll_reg_x094.append(WdspJESD._drpReadCmn(regSail, 0x094))
                fpga_pll_reg_x098.append(WdspJESD._drpReadCmn(regSail, 0x098))
            for i in range(0x8):
                WdspJESD._writeToPhyJesd(regSail, 0x24, i)
                fpga_pll_reg_x404.append(WdspJESD._readFromPhyJesd(regSail, 0x404))
                fpga_pll_reg_x410.append(WdspJESD._readFromPhyJesd(regSail, 0x410))
                fpga_pll_reg_x424.append(WdspJESD._readFromPhyJesd(regSail, 0x424))
                fpga_pll_reg_x604.append(WdspJESD._readFromPhyJesd(regSail, 0x604))
                fpga_pll_reg_x608.append(WdspJESD._readFromPhyJesd(regSail, 0x608))
                fpga_pll_reg_x60c.append(WdspJESD._readFromPhyJesd(regSail, 0x60c))
                fpga_pll_reg_x063.append(WdspJESD._drpReadXcvr(regSail, 0x063))

            #TODO : minimize number of reads from the same ADC JESD register
            regAdc = WdspCommon._getDigAdc(slot, seg)
            adc_clock_detected            = "Yes/Locked" if (int(regAdc.read(regaddr._CLOCK_STATUS_) & 0x1) == 1) else "No"
            adc_jesd_link = ""
            if (int(regAdc.read(regaddr._JESD_LINK_CONTROL_1_) & 0x1) == 1):
                adc_jesd_link             = "Powered Down"
            else:
                adc_jesd_link_read        = int(regAdc.read(regaddr._JESD_LINK_CONTROL_3_) & 0xf)
                if (adc_jesd_link_read == 0):
                    adc_jesd_link         = "Enabled"
                else:
                    adc_jesd_link         = WdspJESD._getAdcJesdLinkStatus(hex(adc_jesd_link_read))
            adc_sysref_count              = hex(int(regAdc.read(regaddr._SYSREF_STATUS_3_) & 0xff)) # 0x120 bits 2:1; show sysref count regardless of sysref mode
            adc_sysref_read               = regAdc.read(regaddr._SYSREF_SETUP_HOLD_ADR_)
            adc_sysref_setup              = hex(int(adc_sysref_read & 0x0f))
            adc_sysref_hold               = hex(int((adc_sysref_read >> 4) & 0x0f))
            adc_sysref_setup_hold_score   = WdspJESD._getAdcSysrefSetupAndHoldScore(adc_sysref_read)
            adc_serdes_read               = regAdc.read(regaddr._PLL_STAT_)
            adc_serdes_pll                = "Locked" if (int((adc_serdes_read & 0x80) >> 7) == 1) else "Not Locked" # bit 7
            adc_serdes_pll_lost_lock      = "Occurred" if (int((adc_serdes_read & 0x8) >> 3) == 1) else "No" # bit 3
            adc_jesd_parameter_f_read     = hex(int(regAdc.read(regaddr._JESD_FRAMES_) & 0xff))
            adc_jesd_parameter_f          = WdspJESD._getAdcJesdParameterFStatus(adc_jesd_parameter_f_read)
            adc_jesd_parameter_k_read     = hex(int(regAdc.read(regaddr._JESD_PARAM_K_) & 0x1f))
            adc_jesd_parameter_k          = WdspJESD._getAdcJesdParameterKStatus(adc_jesd_parameter_k_read)
            adc_jesd_parameter_l_read     = hex(int(regAdc.read(regaddr._JESD_PARAM_L_) & 0x1f))
            adc_jesd_parameter_l          = WdspJESD._getAdcJesdParameterLStatus(adc_jesd_parameter_l_read)
            adc_jesd_parameter_m_read     = hex(int(regAdc.read(regaddr._JESD_PARAM_M_) & 0xff))
            adc_jesd_parameter_m          = WdspJESD._getAdcJesdParameterMStatus(adc_jesd_parameter_m_read)
            adc_jesd_parameter_cs_n       = regAdc.read(regaddr._JESD_PARAM_CS_N_)
            adc_jesd_parameter_cs         = int((adc_jesd_parameter_cs_n >> 6) & 0x3)
            adc_jesd_parameter_n_read     = hex(int(adc_jesd_parameter_cs_n & 0x1f))
            adc_jesd_parameter_n          = WdspJESD._getAdcJesdParameterNStatus(adc_jesd_parameter_n_read)
            adc_jesd_parameter_n_not_read = hex(int(regAdc.read(regaddr._JESD_PARAM_N_NOT_) & 0x1f))
            adc_jesd_parameter_n_not      = WdspJESD._getAdcJesdParameterNNotStatus(adc_jesd_parameter_n_not_read)
            adc_jesd_parameter_s_read     = hex(int(regAdc.read(regaddr._JESD_PARAM_S_) & 0x1f))
            adc_jesd_parameter_s          = WdspJESD._getAdcJesdParameterSStatus(adc_jesd_parameter_s_read)
            adc_jesd_parameter_hd_cf      = regAdc.read(regaddr._JESD_PARAM_HD_CF_)
            adc_jesd_parameter_hd         = "Enabled" if (int((adc_jesd_parameter_hd_cf & 0x80) >> 7) == 1) else "Disabled" # bit 7
            adc_jesd_parameter_cf         = int(adc_jesd_parameter_hd_cf & 0x1f)
            chip_decimation_ratio_read    = hex(int(regAdc.read(regaddr._CHIP_DECIMATION_MODE_) & 0xf))
            chip_decimation_ratio         = WdspJESD._getChipDecimationRatio(chip_decimation_ratio_read)
            #adc_jesd_lane_rate_calc       = ((dig_converter_clock)/(int(chip_decimation_ratio)))*(int(adc_jesd_parameter_m)/int(adc_jesd_parameter_l,16))*(int(adc_jesd_parameter_n_not)*10)/8
            adc_jesd_lane_rate_calc       = None
            adc_jesd_lane_rate_calc_t1    = None
            adc_jesd_lane_rate_calc_t2    = None
            if (int(chip_decimation_ratio) != 0):
                adc_jesd_lane_rate_calc_t1    = ((dig_converter_clock)/(int(chip_decimation_ratio)))
                #print ("%s %s" % ("adc_jesd_lane_rate_calc_t1    = ", str(adc_jesd_lane_rate_calc_t1)))
            if (int(adc_jesd_parameter_l,16) != 0):
                adc_jesd_lane_rate_calc_t2    = float(float(adc_jesd_parameter_m)/float(int(adc_jesd_parameter_l,16)))
                #print ("%s %s" % ("adc_jesd_lane_rate_calc_t2    = ", str(adc_jesd_lane_rate_calc_t2)))
            if (adc_jesd_lane_rate_calc_t1 is not None) and (adc_jesd_lane_rate_calc_t2 is not None):
                adc_jesd_lane_rate_calc_t3    = (int(adc_jesd_parameter_n_not)*10)
                #print ("%s %s" % ("adc_jesd_lane_rate_calc_t3    = ", str(adc_jesd_lane_rate_calc_t3)))
                adc_jesd_lane_rate_calc       = ((adc_jesd_lane_rate_calc_t1)*(adc_jesd_lane_rate_calc_t2)*(adc_jesd_lane_rate_calc_t3))/8.0
            adc_jesd_lane_rate_range_read = hex(int((regAdc.read(regaddr._PLL_CTRL_) >> 4) & 0xf))
            adc_jesd_lane_rate_range      = WdspJESD._getAdcJesdLaneRateRangeStatus(adc_jesd_lane_rate_range_read)

            print ()
            print ("%s %3s %s %2s"                                            % ("Slot:", slot, "Seg:", int(seg)))
            print ("----- --- ---- ---")
            print ("%-40s | %-20s %-1s %-26s | %-20s %-1s %-10s"            % ("ADC Clock Freq (in Hz from Clock Module)",             " ADC Clock Detected",       ":", adc_clock_detected,       " JESD Format (Chip Decimation)",            ":", chip_decimation_ratio))
            print ("%-5s %-34s | %-20s %-1s %-26s | "                       % ("    :", "{:,}".format(dig_converter_clock),            " ADC JESD Link",            ":", adc_jesd_link))
            if adc_jesd_lane_rate_calc is None:
                print ("%-25s %-1s %-12s | %-20s %-1s %-26s | %-32s %-1s %-16s" % ("FPGA PLL Select",         ":", pllName,                " ADC SYSREF Count",         ":", adc_sysref_count,         " ADC JESD Lane Rate Calc", ":", "N/A"))
            else:
                print ("%-25s %-1s %-12s | %-20s %-1s %-26s | %-32s %-1s %-16s" % ("FPGA PLL Select",         ":", pllName,                " ADC SYSREF Count",         ":", adc_sysref_count,         " ADC JESD Lane Rate Calc", ":", "{:,}".format(adc_jesd_lane_rate_calc)))
            print ("%-25s %-1s %-12s | %-20s %-1s %-26s | %-30s %-1s %-10s" % ("FPGA JESD SYNC",          ":", fpga_jesd_sync,         " ADC SYSREF Setup",         ":", adc_sysref_setup,         " ADC JESD Lane Rate Range (Gbps)", ":", adc_jesd_lane_rate_range))
            print ("%-25s %-1s %-12s | %-20s %-1s %-26s | "                 % ("FPGA JESD SYSREF",        ":", fpga_jesd_sysref,       " ADC SYSREF Hold",          ":", adc_sysref_hold))
            print ("%-25s %-1s %-12s | %-20s %-1s %-26s | %-25s %-1s %-10s" % ("FPGA JESD Reset",         ":", fpga_jesd_reset,        " ADC Serdes PLL",           ":", adc_serdes_pll,           " ADC JESD Parameter (CS)",         ":", adc_jesd_parameter_cs))
            print ("%-25s %-1s %-12s | %-25s %-1s %-21s | %-25s %-1s %-10s" % ("FPGA JESD Scrambling",    ":", fpga_jesd_scrambling,   " ADC Serdes PLL Lost Lock", ":", adc_serdes_pll_lost_lock, " ADC JESD Parameter (N)",          ":", adc_jesd_parameter_n))
            print ("%-25s %-1s %-12s | %-23s %-1s %-23s | %-25s %-1s %-10s" % ("FPGA JESD Parameter (F)", ":", fpga_jesd_parameter_f,  " ADC JESD Parameter (F)",   ":", adc_jesd_parameter_f,     " ADC JESD Parameter (N')",         ":", adc_jesd_parameter_n_not))
            print ("%-25s %-1s %-12s | %-23s %-1s %-23s | %-25s %-1s %-10s" % ("FPGA JESD Parameter (K)", ":", fpga_jesd_parameter_k,  " ADC JESD Parameter (K)",   ":", adc_jesd_parameter_k,     " ADC JESD Parameter (S)",          ":", adc_jesd_parameter_s))
            print ("%-25s %-1s %-12s | %-23s %-1s %-23s | %-25s %-1s %-10s" % ("FPGA JESD Parameter (L)", ":", fpga_jesd_parameter_l,  " ADC JESD Parameter (L)",   ":", adc_jesd_parameter_l,     " ADC JESD Parameter (HD)",         ":", adc_jesd_parameter_hd))
            print ("%-25s %-1s %-12s | %-23s %-1s %-23s | %-25s %-1s %-10s" % ("FPGA JESD Lanes In Use",  ":", fpga_jesd_lanes_in_use, " ADC JESD Parameter (M)",   ":", adc_jesd_parameter_m,     " ADC JESD Parameter (CF)",         ":", adc_jesd_parameter_cf))
            print ("%-25s %-1s %-4s | " % ("FPGA PLL Parameter RXOUT_DIV  (D)",  ":", rxOutDiv))
            print ("%-25s %-1s %-4s | %-28s %-1s %-15s  |" % ("FPGA PLL Parameter REFCLK_DIV (M)",  ":", refClkDiv, " ADC SYSREF Setup & Hold Score", ":", adc_sysref_setup_hold_score))
            print ("%-25s %-1s %-4s | " % ("FPGA PLL Parameter FB_DIV     (N)",  ":", fbDiv))
            print ()

            if verbose > 0:
              jesd_dict = {
              # Addr        Exp     Flag, Val
                0x004 : [0x00000000, "", 0xFF],
                0x00C : [0x00000001, "", 0xFF],
                0x010 : [0x00000001, "", 0xFF],
                0x018 : [0x00000000, "", 0xFF],
                0x01C : [0x00000000, "", 0xFF],
                0x020 : [0x00000001, "", 0xFF],
                0x024 : [0x0000001F, "", 0xFF],
                0x028 : [0x000000FF, "", 0xFF],
                0x02C : [0x00000001, "", 0xFF],
                0x030 : [0x00000000, "", 0xFF],
                0x034 : [0x00000000, "", 0xFF],
                0x038 : [0x00010001, "", 0xFF],
                0x03C : [0xEEEEEEEE, "", 0xFF],
               # ADC Regs
                0x011B : [0x01, "", 0xFF],
                0x0120 : [0x00, "", 0xFF],
                0x0128 : [0x98, "", 0xFF],
                0x012A : [0x01, "", 0xFF],
                0x0201 : [0x00, "", 0xFF],
                0x056E : [0x00, "", 0xFF],
                0x056F : [0x80, "", 0xFF],
                0x0571 : [0x14, "", 0xFF],
                0x0573 : [0x00, "", 0xFF],
                0x0574 : [0x00, "", 0xFF],
                0x0578 : [0x00, "", 0xFF],
                0x058B : [0x87, "", 0xFF],
                0x058C : [0x01, "", 0xFF],
                0x058D : [0x1F, "", 0xFF],
                0x058E : [0x01, "", 0xFF],
                0x058F : [0x0F, "", 0xFF],
                0x0590 : [0x2F, "", 0xFF],
                0x0591 : [0x23, "", 0xFF],
                0x0592 : [0x00, "", 0xFF]
              };
              jesd_pll_dict = {
              # Addr    Exp  Flag, Val
               # FPGA PLL PHY
                0x008 : [0x02, "", 0xFF],
                0x00C : [0x08, "", 0xFF],
                0x080 : [0x03, "", 0xFF]
              };

              jesd_dict[0x004][2] = fpga_reg_x004
              jesd_dict[0x00C][2] = fpga_reg_x00C
              jesd_dict[0x010][2] = fpga_reg_x010
              jesd_dict[0x018][2] = fpga_reg_x018
              jesd_dict[0x01C][2] = fpga_reg_x01C
              jesd_dict[0x020][2] = fpga_reg_x020
              jesd_dict[0x024][2] = fpga_reg_x024
              jesd_dict[0x028][2] = fpga_reg_x028
              jesd_dict[0x02C][2] = fpga_reg_x02C
              jesd_dict[0x030][2] = fpga_reg_x030
              jesd_dict[0x034][2] = fpga_reg_x034
              jesd_dict[0x038][2] = fpga_reg_x038
              jesd_dict[0x03C][2] = fpga_reg_x03C

              jesd_dict[0x11b][2] = regAdc.read(regaddr._CLOCK_STATUS_);
              jesd_dict[0x120][2] = regAdc.read(regaddr._SYSREF_CTRL_1_);
              jesd_dict[0x128][2] = regAdc.read(regaddr._SYSREF_SETUP_HOLD_ADR_);
              jesd_dict[0x12a][2] = regAdc.read(regaddr._SYSREF_STATUS_3_);
              jesd_dict[0x201][2] = regAdc.read(regaddr._CHIP_DECIMATION_MODE_);
              jesd_dict[0x56e][2] = regAdc.read(regaddr._PLL_CTRL_);
              jesd_dict[0x56f][2] = regAdc.read(regaddr._PLL_STAT_);
              jesd_dict[0x571][2] = regAdc.read(regaddr._JESD_LINK_CONTROL_1_);
              jesd_dict[0x573][2] = regAdc.read(regaddr._JESD_LINK_CONTROL_3_);
              jesd_dict[0x574][2] = regAdc.read(regaddr._JESD_LINK_CONTROL_4_);
              jesd_dict[0x578][2] = regAdc.read(regaddr._JESD_LMFC_OFFSET_);

              jesd_dict[0x58b][2] = regAdc.read(regaddr._JESD_PARAM_L_);
              jesd_dict[0x58c][2] = regAdc.read(regaddr._JESD_FRAMES_);
              jesd_dict[0x58d][2] = regAdc.read(regaddr._JESD_PARAM_K_);
              jesd_dict[0x58e][2] = regAdc.read(regaddr._JESD_PARAM_M_);
              jesd_dict[0x58f][2] = regAdc.read(regaddr._JESD_PARAM_CS_N_);
              jesd_dict[0x590][2] = regAdc.read(regaddr._JESD_PARAM_N_NOT_);
              jesd_dict[0x591][2] = regAdc.read(regaddr._JESD_PARAM_S_);
              jesd_dict[0x592][2] = regAdc.read(regaddr._JESD_PARAM_HD_CF_);

              jesd_pll_dict[0x008][2] = fpga_pll_reg_x008
              jesd_pll_dict[0x00C][2] = fpga_pll_reg_x00c
              jesd_pll_dict[0x080][2] = fpga_pll_reg_x080

              fpga_pll_reg_x304_flag = ""
              fpga_pll_reg_x308_flag = ""
              fpga_pll_reg_x404_flag = ""
              fpga_pll_reg_x410_flag = ""
              fpga_pll_reg_x424_flag = ""
              fpga_pll_reg_x604_flag = ""
              fpga_pll_reg_x608_flag = ""
              fpga_pll_reg_x60c_flag = ""

              fpga_pll_reg_x014_flag = ""
              fpga_pll_reg_x018_flag = ""
              fpga_pll_reg_x094_flag = ""
              fpga_pll_reg_x098_flag = ""
              fpga_pll_reg_x063_flag = ""
              if all(index == fpga_pll_reg_x304[0] for index in fpga_pll_reg_x304):
                  fpga_pll_reg_x304_flag = ""
              else:
                  fpga_pll_reg_x304_flag = "<-->"
              if all(index == fpga_pll_reg_x308[0] for index in fpga_pll_reg_x308):
                  fpga_pll_reg_x308_flag = ""
              else:
                  fpga_pll_reg_x308_flag = "<-->"
              if all(index == fpga_pll_reg_x404[0] for index in fpga_pll_reg_x404):
                  fpga_pll_reg_x404_flag = ""
              else:
                  fpga_pll_reg_x404_flag = "<-->"
              if all(index == fpga_pll_reg_x410[0] for index in fpga_pll_reg_x410):
                  fpga_pll_reg_x410_flag = ""
              else:
                  fpga_pll_reg_x410_flag = "<-->"
              if all(index == fpga_pll_reg_x424[0] for index in fpga_pll_reg_x424):
                  fpga_pll_reg_x424_flag = ""
              else:
                  fpga_pll_reg_x424_flag = "<-->"
              if all(index == fpga_pll_reg_x604[0] for index in fpga_pll_reg_x604):
                  fpga_pll_reg_x604_flag = ""
              else:
                  fpga_pll_reg_x604_flag = "<-->"
              if all(index == fpga_pll_reg_x608[0] for index in fpga_pll_reg_x608):
                  fpga_pll_reg_x608_flag = ""
              else:
                  fpga_pll_reg_x608_flag = "<-->"
              if all(index == fpga_pll_reg_x60c[0] for index in fpga_pll_reg_x60c):
                  fpga_pll_reg_x60c_flag = ""
              else:
                  fpga_pll_reg_x60c_flag = "<-->"
              if all(index == fpga_pll_reg_x014[0] for index in fpga_pll_reg_x014):
                  fpga_pll_reg_x014_flag = ""
              else:
                  fpga_pll_reg_x014_flag = "<-->"
              if all(index == fpga_pll_reg_x018[0] for index in fpga_pll_reg_x018):
                  fpga_pll_reg_x018_flag = ""
              else:
                  fpga_pll_reg_x018_flag = "<-->"
              if all(index == fpga_pll_reg_x094[0] for index in fpga_pll_reg_x094):
                  fpga_pll_reg_x094_flag = ""
              else:
                  fpga_pll_reg_x094_flag = "<-->"
              if all(index == fpga_pll_reg_x098[0] for index in fpga_pll_reg_x098):
                  fpga_pll_reg_x098_flag = ""
              else:
                  fpga_pll_reg_x098_flag = "<-->"
              if all(index == fpga_pll_reg_x063[0] for index in fpga_pll_reg_x063):
                  fpga_pll_reg_x063_flag = ""
              else:
                  fpga_pll_reg_x063_flag = "<-->"

              for addr in jesd_dict:
                  if addr == 0x03C:
                      if (jesd_dict[addr][2] == 0xe) or (jesd_dict[addr][2] == 0xee) or (jesd_dict[addr][2] == 0xeeee) | (jesd_dict[addr][2] == 0xeeeeeeee):
                          pass
                      else:
                          jesd_dict[addr][1] = "<-->"
                  elif addr == 0x128:
                      upperBits = (jesd_dict[addr][2] & 0xf0) >> 4
                      lowerBits = (jesd_dict[addr][2] & 0xf)
                      if (upperBits > 8): # expected values are 0-8
                          jesd_dict[addr][1] = "<-->"
                      if (lowerBits > 0) and (lowerBits < 8): # expected values are 0 or 8-15
                          jesd_dict[addr][1] = "<-->"
                  elif jesd_dict[addr][0] != jesd_dict[addr][2]:
                      jesd_dict[addr][1] = "<-->"

              for addr in jesd_pll_dict:
                  if addr == 0x080:
                      if (jesd_pll_dict[addr][2] & 0x1 == 0x0):
                          pass
                      else:
                          jesd_pll_dict[addr][1] = "<-->"
                  elif jesd_pll_dict[addr][0] != jesd_pll_dict[addr][2]:
                      jesd_pll_dict[addr][1] = "<-->"

              if jesd_dict[0x128][2] in (0x98, 0xa8, 0xb8, 0xc8, 0xd8, 0xe8, 0xf8):
                  jesd_dict[0x128][1] = ""

              print ("%-56s %1s %-45s %1s %-70s"                                                   % ("FPGA",                                                                                         "|", "ADC",                                                                                            "|", "ADC"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("Addr",  "Value",                          "Flag",              "Register",                         "|", "Addr",   "Value",                                "Flag",              "Register",               "|", "Addr",   "Value",                               "Flag",               "Register"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("-"*5,   "-"*10,                           "-"*4,               "-"*32,                             "|", "-"*6,    "-"*5,                                  "-"*4,               "-"*23,                   "|", "-"*6,    "-"*5,                                 "-"*4,                "-"*48))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x004", "{:#010x}".format(fpga_reg_x004), jesd_dict[0x004][1], "Reset",                            "|", "0x011B", "{:#04x}".format(jesd_dict[0x11b][2]), jesd_dict[0x11b][1], "Clock Status",            "|", "0x058B", "{:#04x}".format(jesd_dict[0x58b][2]), jesd_dict[0x58b][1], "Scrambling, #Lanes (L)"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x00C", "{:#010x}".format(fpga_reg_x00C), jesd_dict[0x00C][1], "Scrambling",                       "|", "0x0120", "{:#04x}".format(jesd_dict[0x120][2]), jesd_dict[0x120][1], "SYSREF Control 1",        "|", "0x058C", "{:#04x}".format(jesd_dict[0x58c][2]), jesd_dict[0x58c][1], "JESD204B Octets per Frame (F)"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x010", "{:#010x}".format(fpga_reg_x010), jesd_dict[0x010][1], "SYSREF Handling",                  "|", "0x0128", "{:#04x}".format(jesd_dict[0x128][2]), jesd_dict[0x128][1], "SYSREF Status 1",         "|", "0x058D", "{:#04x}".format(jesd_dict[0x58d][2]), jesd_dict[0x58d][1], "JESD204B Frames per Multiframe (K)"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x018", "{:#010x}".format(fpga_reg_x018), jesd_dict[0x018][1], "Test Modes",                       "|", "0x012A", "{:#04x}".format(jesd_dict[0x12a][2]), jesd_dict[0x12a][1], "SYSREF Status 3",         "|", "0x058E", "{:#04x}".format(jesd_dict[0x58e][2]), jesd_dict[0x58e][1], "JESD204B Link #Converters (M)"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x01C", "{:#010x}".format(fpga_reg_x01C), jesd_dict[0x01C][1], "Link Error Status (Lanes 0 to 7)", "|", "0x0201", "{:#04x}".format(jesd_dict[0x201][2]), jesd_dict[0x201][1], "Chip Decimation Ratio",   "|", "0x058F", "{:#04x}".format(jesd_dict[0x58f][2]), jesd_dict[0x58f][1], "JESD204B #Control Bits (CS) & ADC Resolution (N)"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x020", "{:#010x}".format(fpga_reg_x020), jesd_dict[0x020][1], "Octets per Frame (F)",             "|", "0x056E", "{:#04x}".format(jesd_dict[0x56e][2]), jesd_dict[0x56e][1], "PLL Control",             "|", "0x0590", "{:#04x}".format(jesd_dict[0x590][2]), jesd_dict[0x590][1], "JESD204B SCV NP Config (N')"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x024", "{:#010x}".format(fpga_reg_x024), jesd_dict[0x024][1], "Frames per Multiframe (K)",        "|", "0x056F", "{:#04x}".format(jesd_dict[0x56f][2]), jesd_dict[0x56f][1], "PLL Status",              "|", "0x0591", "{:#04x}".format(jesd_dict[0x591][2]), jesd_dict[0x591][1], "JESD204B JV S Config (S)"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s %-6s %-5s %-4s %-48s"     % ("0x028", "{:#010x}".format(fpga_reg_x028), jesd_dict[0x028][1], "Lanes in Use",                     "|", "0x0571", "{:#04x}".format(jesd_dict[0x571][2]), jesd_dict[0x571][1], "JESD204B Link Control 1", "|", "0x0592", "{:#04x}".format(jesd_dict[0x592][2]), jesd_dict[0x592][1], "JESD204B HD CF Config"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s"                          % ("0x02C", "{:#010x}".format(fpga_reg_x02C), jesd_dict[0x02C][1], "Subclass Mode",                    "|", "0x0573", "{:#04x}".format(jesd_dict[0x573][2]), jesd_dict[0x573][1], "JESD204B Link Control 3", "|"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s"                          % ("0x030", "{:#010x}".format(fpga_reg_x030), jesd_dict[0x030][1], "Rx Buffer Delay",                  "|", "0x0574", "{:#04x}".format(jesd_dict[0x574][2]), jesd_dict[0x574][1], "JESD204B Link Control 4", "|"))
              print ("%-5s %-10s %-4s %-34s %1s %-6s %-5s %-4s %-27s %1s"                          % ("0x034", "{:#010x}".format(fpga_reg_x034), jesd_dict[0x034][1], "Error Reporting",                  "|", "0x0578", "{:#04x}".format(jesd_dict[0x578][2]), jesd_dict[0x578][1], "JESD204B LMFC Offset",    "|"))
              print ("%-5s %-10s %-4s %-34s %1s %45s %1s"                                          % ("0x038", "{:#010x}".format(fpga_reg_x038), jesd_dict[0x038][1], "Sync Status",                      "|", "", "|"))
              print ("%-5s %-10s %-4s %-34s %1s %45s %1s"                                          % ("0x03C", "{:#010x}".format(fpga_reg_x03C), jesd_dict[0x03C][1], "Debug Status",                     "|", "", "|"))
              print ()
              print ("%-56s %1s %-38s %1s %-10s"                                                   % ("FPGA PLL PHY",                                                                                            "|", "FPGA PLL DRP", "|", "Interface"))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("Addr",  "Value",                              "Flag",                  "Register",                         "|", "Addr",  "Flag",                  "Register",                 "|", "     0",    "     1",    "     2",    "     3",    "     4",    "     5",    "     6",    "     7"))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("-"*5,   "-"*10,                               "-"*4,                   "-"*32,                             "|", "-"*5,   "-"*4,                   "-"*23,                     "|", "-"*10, "-"*10, "-"*10, "-"*10, "-"*10, "-"*10, "-"*10, "-"*10))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s"                          % ("0x008", "{:#010x}".format(fpga_pll_reg_x008), jesd_pll_dict[0x008][1], "#Common Interfaces (QPLL's)",      "|", "0x304", fpga_pll_reg_x304_flag, "QPLL0 Power Down",         "|", "{:#010x}".format(fpga_pll_reg_x304[0]), "{:#010x}".format(fpga_pll_reg_x304[1])))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s"                          % ("0x00C", "{:#010x}".format(fpga_pll_reg_x00c), jesd_pll_dict[0x00c][1], "#Transceiver Interfaces",          "|", "0x308", fpga_pll_reg_x308_flag, "QPLL1 Power Down",         "|", "{:#010x}".format(fpga_pll_reg_x308[0]), "{:#010x}".format(fpga_pll_reg_x308[1])))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("0x080", "{:#010x}".format(fpga_pll_reg_x080), jesd_pll_dict[0x080][1], "PLL Status",                       "|", "0x404", fpga_pll_reg_x404_flag, "RXPD (RX Power Down)",     "|", "{:#010x}".format(fpga_pll_reg_x404[0]), "{:#010x}".format(fpga_pll_reg_x404[1]), "{:#010x}".format(fpga_pll_reg_x404[2]), "{:#010x}".format(fpga_pll_reg_x404[3]), "{:#010x}".format(fpga_pll_reg_x404[4]), "{:#010x}".format(fpga_pll_reg_x404[5]), "{:#010x}".format(fpga_pll_reg_x404[6]), "{:#010x}".format(fpga_pll_reg_x404[7])))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("",      "",                                   "",                      "",                                 "|", "0x410", fpga_pll_reg_x410_flag, "Receive PLL Clock Select", "|", "{:#010x}".format(fpga_pll_reg_x410[0]), "{:#010x}".format(fpga_pll_reg_x410[1]), "{:#010x}".format(fpga_pll_reg_x410[2]), "{:#010x}".format(fpga_pll_reg_x410[3]), "{:#010x}".format(fpga_pll_reg_x410[4]), "{:#010x}".format(fpga_pll_reg_x410[5]), "{:#010x}".format(fpga_pll_reg_x410[6]), "{:#010x}".format(fpga_pll_reg_x410[7])))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("",      "",                                   "",                      "",                                 "|", "0x424", fpga_pll_reg_x424_flag, "RX System Reset",          "|", "{:#010x}".format(fpga_pll_reg_x424[0]), "{:#010x}".format(fpga_pll_reg_x424[1]), "{:#010x}".format(fpga_pll_reg_x424[2]), "{:#010x}".format(fpga_pll_reg_x424[3]), "{:#010x}".format(fpga_pll_reg_x424[4]), "{:#010x}".format(fpga_pll_reg_x424[5]), "{:#010x}".format(fpga_pll_reg_x424[6]), "{:#010x}".format(fpga_pll_reg_x424[7])))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("",      "",                                   "",                      "",                                 "|", "0x604", fpga_pll_reg_x604_flag, "RXPOLARITY",               "|", "{:#010x}".format(fpga_pll_reg_x604[0]), "{:#010x}".format(fpga_pll_reg_x604[1]), "{:#010x}".format(fpga_pll_reg_x604[2]), "{:#010x}".format(fpga_pll_reg_x604[3]), "{:#010x}".format(fpga_pll_reg_x604[4]), "{:#010x}".format(fpga_pll_reg_x604[5]), "{:#010x}".format(fpga_pll_reg_x604[6]), "{:#010x}".format(fpga_pll_reg_x604[7])))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("",      "",                                   "",                      "",                                 "|", "0x608", fpga_pll_reg_x608_flag, "RXLPMEN",                  "|", "{:#010x}".format(fpga_pll_reg_x608[0]), "{:#010x}".format(fpga_pll_reg_x608[1]), "{:#010x}".format(fpga_pll_reg_x608[2]), "{:#010x}".format(fpga_pll_reg_x608[3]), "{:#010x}".format(fpga_pll_reg_x608[4]), "{:#010x}".format(fpga_pll_reg_x608[5]), "{:#010x}".format(fpga_pll_reg_x608[6]), "{:#010x}".format(fpga_pll_reg_x608[7])))
              print ("%-5s %-10s %-4s %-34s %1s %-5s %-4s %-27s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s"                          % ("",      "",                                   "",                      "",                                 "|", "0x60C", fpga_pll_reg_x60c_flag, "RXDFELPMRESET",            "|", "{:#010x}".format(fpga_pll_reg_x60c[0]), "{:#010x}".format(fpga_pll_reg_x60c[1]), "{:#010x}".format(fpga_pll_reg_x60c[2]), "{:#010x}".format(fpga_pll_reg_x60c[3]), "{:#010x}".format(fpga_pll_reg_x60c[4]), "{:#010x}".format(fpga_pll_reg_x60c[5]), "{:#010x}".format(fpga_pll_reg_x60c[6]), "{:#010x}".format(fpga_pll_reg_x60c[7])))
              print ()
              print ("%-31s %1s %-10s"                                                     % ("FPGA PLL PHY",                                                     "|", "Interface"))
              print ("%-5s %-4s %-20s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s" % ("Addr",  "Flag",                  "Register",                       "|", "     0",    "     1",    "     2",    "     3",    "     4",    "     5",    "     6",    "     7"))
              print ("%-5s %-4s %-20s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s" % ("-"*5,   "-"*4,                   "-"*20,                           "|", "-"*10, "-"*10, "-"*10, "-"*10, "-"*10, "-"*10, "-"*10, "-"*10))
              print ("%-5s %-4s %-20s %1s %-10s %-10s"                                     % ("0x014", fpga_pll_reg_x014_flag, "QPLL0 FB_DIV     (N)",            "|", "{:#010x}".format(fpga_pll_reg_x014[0]), "{:#010x}".format(fpga_pll_reg_x014[1])))
              print ("%-5s %-4s %-20s %1s %-10s %-10s"                                     % ("0x018", fpga_pll_reg_x018_flag, "QPLL0 REFCLK_DIV (M)",            "|", "{:#010x}".format(fpga_pll_reg_x018[0]), "{:#010x}".format(fpga_pll_reg_x018[1])))
              print ("%-5s %-4s %-20s %1s %-10s %-10s"                                     % ("0x094", fpga_pll_reg_x094_flag, "QPLL1 FB_DIV     (N)",            "|", "{:#010x}".format(fpga_pll_reg_x094[0]), "{:#010x}".format(fpga_pll_reg_x094[1])))
              print ("%-5s %-4s %-20s %1s %-10s %-10s"                                     % ("0x098", fpga_pll_reg_x098_flag, "QPLL1 REFCLK_DIV (M)",            "|", "{:#010x}".format(fpga_pll_reg_x098[0]), "{:#010x}".format(fpga_pll_reg_x098[1])))
              print ("%-5s %-4s %-20s %1s %-10s %-10s %-10s %-10s %-10s %-10s %-10s %-10s" % ("0x063", fpga_pll_reg_x063_flag, "RXOUT_DIV        (D)",            "|", "{:#010x}".format(fpga_pll_reg_x063[0]), "{:#010x}".format(fpga_pll_reg_x063[1]), "{:#010x}".format(fpga_pll_reg_x063[2]), "{:#010x}".format(fpga_pll_reg_x063[3]), "{:#010x}".format(fpga_pll_reg_x063[4]), "{:#010x}".format(fpga_pll_reg_x063[5]), "{:#010x}".format(fpga_pll_reg_x063[6]), "{:#010x}".format(fpga_pll_reg_x063[7])))
              print ()
              prevSlot = slot

    ############################################################################
    @staticmethod
    def _loadSine(samples, cycles, scale):
        period = samples 
        x = np.arange(cycles * period)
        y = scale * np.sin((2 * np.pi * x) / period)
        return y.tolist()

    ############################################################################
    @staticmethod
    def _doWriteSine(reg, start, data):
        reg.write(SAIL.DIG_CAP_DATA_P, start)
        shift = 2**15 - 1
        toWrite = 0
        valsToWrite = []
        for value in data:
            toWrite = int(Decimal(str(value*shift)).quantize(Decimal('1'), rounding=ROUND_HALF_UP))
            toWrite = (toWrite & 0xffff)
            valsToWrite.append(toWrite)
            toWrite = 0
        reg.dmaWrite(SAIL.DIG_CAP_DATA, valsToWrite)

    ############################################################################
    @staticmethod
    def _doWrite(reg, start, data):
        reg.write(SAIL.DIG_CAP_DATA_P, start)
        toWrite = 0
        valsToWrite = []
        for value in data:
            toWrite = int(Decimal(str(value)))
            toWrite = (toWrite & 0xffff)
            valsToWrite.append(toWrite)
            toWrite = 0
        reg.dmaWrite(SAIL.DIG_CAP_DATA, valsToWrite)

    ############################################################################
    @staticmethod
    def _loadFileSine(reg, start, data):
        lsb = SAIL.DIG_CAP_DATA_VAL_LSB * 2
        reg.write(SAIL.DIG_CAP_DATA_P, start)
        toWrite = 0
        valsToWrite = []
        for value in data:
            toWrite = int(Decimal(str((value/lsb))).quantize(Decimal('1'), rounding=ROUND_HALF_UP))
            toWrite = (toWrite & 0xffff)
            valsToWrite.append(toWrite)
            toWrite = 0
        reg.dmaWrite(SAIL.DIG_CAP_DATA, valsToWrite)

    ############################################################################
    @staticmethod
    def _loadFile(filename, start=0, samples=0):
        data = importData(filename)
        if len(data) == 0:
            return data
        if samples != 0:
            if samples < len(data):
                data = data[0:samples]
        return data

    ############################################################################
    @staticmethod
    def _clearMem(params, start, samples):
        completedResource = []
        data = [0] * samples
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = getRegister()
                reg.setResource(getResource(pin))    
                reg.write(SAIL.DIG_CAP_DATA_P, start)
                reg.dmaWrite(SAIL.DIG_CAP_DATA, data)
                print ("Clear capture memory starting from %s with %s samples for slot %d seg %s chan %s" % (start, samples, slot, int(seg), chan))
                
                completedResource.append(rsrcName)
        return True
        
    ############################################################################
    @staticmethod
    def load_mem(params):
        '''load_mem [-start=offset] [-samples=numSamples] -clear | (-filename=sine [-cycles=numCycles] [-scale=absMaxValue]) | -filename=(name.csv|name.awav)\n\nLoads the specified digitizer's FPGA capture memory with the values from the specified source\nstarting at offset and filling in the specified number of samples.\nIf filename is sine, a sine wave with period=samples will be loaded into the FPGA capture memory;\notherwise the values from the specified .csv or .awav file will be loaded into the FPAGA capture memory.\n\nIf -filename is sine, options of -cycles=numcycles and -scale=absMaxValue can be specified\n to generate numcycles of the sine data with the amplitude of absMaxValue.\nIf -cycles is not specified, the default number of cycles is 1.\nIf -scale is not specified, the default absMaxValue is 1.\n\nIf -start is not specified, the default start offset is 0.\nIf -samples is not specified, the default number of samples is 128.\n\n-clear means set the number of samples of the associated memory contents from start to 0.\n'''
        start = params['start']
        samples = params['samples']
        clear = params['clear']
        if samples is None:
            samples = 128
        if start is None:
            start = 0
        if samples < 1:
            print ("****error****: number of samples %s is less than 1" % (samples))
            return False
        if samples > WdspJESD._MAX_SAMPLES_:
            print ("****error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspJESD._MAX_SAMPLES_))
            return False
        if start < 0:
            print ("****error****: starting sample offset %s is less than 0" % (start))
            return False
        if start > WdspJESD._MAX_SAMPLES_:
            print ("****error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspJESD._MAX_SAMPLES_))
            return False
        if (start + samples) > WdspJESD._MAX_SAMPLES_:
            print ("****error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspJESD._MAX_SAMPLES_))
            return False

        if clear is True:
            return WdspJESD._clearMem(params, start, samples)
            
        filename = params['filename']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []

        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = getRegister()
                reg.setResource(getResource(pin))
                if filename == WdspJESD._SINE_:
                    cycles = params['cycles']
                    scale = params['scale']
                    if cycles is None:
                        cycles = 1
                    if scale is None:
                        scale = 1
                
                    data = WdspJESD._loadSine(samples, cycles, scale)
                    startTime = timeit.default_timer()
                    WdspJESD._doWriteSine(reg, start, data)
                    endTime = timeit.default_timer()
                    print ("Write data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                    print ("Loaded sine wave with %s cycles of %s samples per cycle to slot %d seg %s chan %s" % (cycles, samples, slot, int(seg), chan))
                elif filename is not None and os.path.isfile(filename):
                    data = WdspJESD._loadFile(filename, start, samples)
                    if len(data) == 0:
                        return False
                    if ((float(max(data)) > ((2**15 - 1) * 1.526e-5 * 2)) or (float(min(data)) < (-1 * (2**15) * 1.526e-5 * 2))):
                        startTime = timeit.default_timer()
                        WdspJESD._doWrite(reg, start, data)
                        endTime = timeit.default_timer()
                    else:
                        startTime = timeit.default_timer()
                        WdspJESD._loadFileSine(reg, start, data)
                        endTime = timeit.default_timer()
                    print ("Write data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                    print ("Loaded from file %s to slot %d seg %s chan %s" % (filename, slot, int(seg), chan))
                else:
                    print("****error****: name of file to load data from must be specified with -filename=name_of_file")
                    return False
                completedResource.append(rsrcName)
        return True

    ############################################################################
    @staticmethod
    def dump_mem(params):
        '''dump_mem [-start=offset] [-samples=numSamples] [-columns=numColumns] [-format=(hex|dec|general)] [-filename=name]\n\nWrites the values from the specified digitizer's FPGA capture memory to the console or filename specified.\nWill start at offset and dump the number of samples specified.\nIf -start is not specified, the default start offset is 0.\nIf -samples is not specified, the default number of samples is 128.\n\nIf -filename is not specified, the output will be to the console.\nIf -filename is specified and the file type is csv (as indicated by the extension on the passed-in filename)\nthe number of columns in the output file will be specified by the columns option.\n\nThis command also supports output to an awav file, but that format does not support the columns option.\n\nThe context of the command execution, based on filtering via the options -pins, -sites, -slots and -segs,\nyields a list of targets sorted first by slot, then within the slot by channel.\n\nIf -filename is specified and the name suffix is .csv or .awav, it will only dump the first entry\nin the list of targets.\n\nIf -filename is not specified or is specified and the name suffix is not .csv or .awav,\nit will dump all entries in the list of targets.\n\nformat=hex dumps the raw contents of the FPGA capture memory (this is the default format)\nformat=general dumps the contents interpreted as a voltage reading (floating point)\nformat=dec dumps the values interpreted as decimal values\n\nIf columns is not specified, the default is 16.'''
        start = params['start']
        if start is None:
            start = 0
        samples = params['samples']
        if samples is None:
            samples = 128
        columns = params['columns']
        if columns is None:
            columns = 16
        format = params['format']
        filename = params['filename']
        if samples  < 1:
            print ("****error****: number of samples %s is less than 1" % (samples))
            return False
        if samples > WdspJESD._MAX_SAMPLES_:
            print ("****error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspJESD._MAX_SAMPLES_))
            return False
        if start < 0:
            print ("****error****: starting sample offset %s is less than 0" % (start))
            return False
        if start >= WdspJESD._MAX_SAMPLES_:
            print ("****error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspJESD._MAX_SAMPLES_))
            return False
        if (start + samples) > WdspJESD._MAX_SAMPLES_:
            print ("****error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspJESD._MAX_SAMPLES_))
            return False
        if format == constants.DEFAULT:
            format = constants.HEX

        return WdspJESD._dump_mem(params, start, samples, columns, format, filename)

    ############################################################################
    @staticmethod
    def _get_data(reg, start, samples, twos_complement = True):
        adr = SAIL.DIG_CAP_DATA_P_ADR & start
        reg.write(SAIL.DIG_CAP_DATA_P, adr)
        newData = []
        data = reg.dmaRead(SAIL.DIG_CAP_DATA, samples)
        for x in range(samples):
            raw_data = data[x]
            val1 = raw_data & (0xffff)
            if twos_complement is True:
                val1 = common.untwos_complement(val1, 15)
            if format == constants.GENERAL:
                val1 = Decimal(val1)
            newData.append(val1)
        return newData

    ############################################################################
    @staticmethod
    def _dump_mem(params, start = 0, samples = 0, columns = 1, format = constants.DEC, name=None):
        export = True
        saveFirstChanOnly = False
        if name is None:
            export = False
        else:
            if len(name) >= 5 and (name[-5:] == ".awav" or name[-4:] == ".csv"):
                saveFirstChanOnly = True

        if format in (constants.DEC, constants.GENERAL):
            twos_complement = True
        else:
            twos_complement = False
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        mode = 'w'
        completedResource = []
        for slot, seg, chan, pin in  params.pins.pinContext:
            #print ("target = %s" % pin.resourceName)
            rsrcName = pin.resourceName[:-2]
            #print ("resourceName = %s" % rsrcName)
            if rsrcName not in completedResource:
                if prevSlot != -1 and saveFirstChanOnly is True:
                    print ("Warning: only one chan was saved to file %s" % (name))
                    return
                reg = getRegister()
                reg.setResource(getResource(pin))
                startTime = timeit.default_timer()
                data = WdspJESD._get_data(reg, start, samples, twos_complement)
                endTime = timeit.default_timer()
                capture = 'real'
                print ("Read data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                if export is True:
                    units ='Volts'
                    retVal, reason = dumpers.exportData(data, name, units, columns, format, lsb=SAIL.DIG_CAP_DATA_VAL_LSB*2)
                if export is False or (retVal is False and reason == dumpers.UNKNOWN_FORMAT):
                    retVal = dumpers.dumpData(data, capture, format, columns, start, samples, lsb=SAIL.DIG_CAP_DATA_VAL_LSB*2, filename=name, samplesPerAddr=1, slot=slot, seg=seg, mode=mode, chan=chan)
                    if retVal is False:
                        return retVal
                    export = False
                    saveFirstChanOnly = False
                prevSlot = slot
                mode = 'a+'
                if (retVal) and (name is not None):
                    print ("Saved from slot %s seg %s chan %s to file %s" % (slot, int(seg), chan, name))
                elif params['verbose'] >= 1:
                    print ("Dumped memory from slot %d seg %s chan %s to console" % (slot, int(seg), chan))
                completedResource.append(rsrcName)
        return retVal

    ############################################################################
    @staticmethod
    def adc_dump(params):
        '''adc_dump [-filename=file.txt]\n\nDumps the ADC internal JESD registers to either the optionally specified file or the console if no filename is specified.\nIf the -filename option is used, only invoke the command for a single segment or only the first segment processed will be contained in the file.'''
        filename = params['filename']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        completedItems = []
        for slot, seg in  params.pins.units:
            if prevSlot == -1:
                prevSlot = slot
#                if (filename is not None) & (params.pins.units > 0):
#                    print ("Warning: Can only save to file for one segment at a time, using first segment in command context.")
#                    return
            elif (filename is not None):
                print ("Warning: Can only save to file for one segment at a time, using first segment in command context.")
                return
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            #print ("_item = %s" % _item)
            if _item not in completedItems:
                reg = WdspCommon._getDigAdc(slot, seg)
                vals = []
                startTime = timeit.default_timer()
                for addr in WdspJESD._ALLOWED_ADC_JESD_REGISTERS_:
                    vals.append(reg.read(addr))
                endTime = timeit.default_timer()
                print ("Read data total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                keyVals = list(zip(WdspJESD._ALLOWED_ADC_JESD_REGISTERS_, vals))
                retVal = dumpers.dumpKeyVal(keyVals, filename, slot, seg)
                if (retVal) and (filename is not None):
                    print ("Saved ADC JESD registers from slot %d seg %s to file %s" % (slot, int(seg), filename))
                elif params['verbose'] >= 1:
                    print ("Dumped ADC JESD registers from slot %d seg %s to console" % (slot, int(seg)))
                completedItems.append(_item)
        return True

    ############################################################################
    @staticmethod
    def _get_fpga_jesd_internal_register(addr, reg):
        reg.write(SAIL.DIG_JESD_INTREG_P, addr)
        return reg.read(SAIL.DIG_JESD_INTREG) & SAIL.DIG_JESD_INTREG_VAL

#    ############################################################################
#    @staticmethod
#    def _readPhyJesd(reg, addr):
#        reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)
#        return reg.read(SAIL.DIG_JESD_PHY_DAT) & SAIL.DIG_JESD_PHY_DAT_VAL
#
#    ############################################################################
#    @staticmethod
#    def _writePhyJesd(reg, addr, val):
#        reg.write(SAIL.DIG_JESD_PHY_DAT_P, addr)
#        reg.write(SAIL.DIG_JESD_PHY_DAT, val)
#        pass
#
    ############################################################################
    @staticmethod
    def sail_dump(params):
        '''sail_dump [-filename=file.txt]\n\nDumps the FPGA internal JESD registers to either the optionally specified file or the console if no filename is specified.\nIf the -filename option is used, only invoke the command for a single segment or only the first segment processed will be contained in the file.'''
        filename = params['filename']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        completedItems = []
        for slot, seg in  params.pins.units:
            if prevSlot == -1:
                prevSlot = slot
#                if (filename is not None) and (params.pins.units > 0):
#                    print ("Warning: Can only save to file for one segment at a time, using first segment in command context.")
#                    return
            elif (filename is not None):
                print ("Warning: Can only save to file for one segment at a time, using first segment in command context.")
                return
            _item = "Slot" + str(slot) + ".Seg" + str(seg)
            #print ("_item = %s" % _item)
            if _item not in completedItems:
                reg = WdspCommon._getSailboat(slot, seg)
                vals = []
                startTime = timeit.default_timer()
                for addr in WdspJESD._ALLOWED_FPGA_JESD_REGISTERS_:
                    val = WdspJESD._get_fpga_jesd_internal_register(addr, reg)
                    vals.append(val)
                endTime = timeit.default_timer()
                print ("Read data total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                keyVals = list(zip(WdspJESD._ALLOWED_FPGA_JESD_REGISTERS_, vals))
                retVal = dumpers.dumpKeyVal(keyVals, filename, slot, seg)
                if (retVal) and (filename is not None):
                    print ("Saved FPGA JESD registers from slot %d seg %s to file %s" % (slot, int(seg), filename))
                elif params['verbose'] >= 1:
                    print ("Dumped FPGA JESD registers from slot %d seg %s to console" % (slot, int(seg)))
                completedItems.append(_item)
        return True

    ############################################################################
    @staticmethod
    def _getAdcPipelineTestModeVal(readVal):
        switcher = { # see AD9689 Datasheet for register 0x0550
            "off"        : 0x0,
            "zeros"      : 0x1,
            "+fs"        : 0x2,
            "-fs"        : 0x3,
            "chkrbd"     : 0x4,
            "pr23b"      : 0x5,
            "pr9b"       : 0x6,
            "10wtoggle"  : 0x7,
            "repeatuser" : 0x8,
            "ramp"       : 0xf,
            "user"       : 0x88,
        }
        setting = switcher.get(readVal, "Invalid")
        #print ("got setting: %s" % (setting))
        return setting

    ############################################################################
    @staticmethod
    def _getJesdBlockTestModeVal(readVal):
        switcher = { # see AD9689 Datasheet for register 0x0573
            "off"        : 0x0,
            "chkrbd"     : 0x1,
            "10wtoggle"  : 0x2,
            "pr31b"      : 0x3,
            "pr23b"      : 0x4,
            "pr15b"      : 0x5,
            "pr9b"       : 0x6,
            "pr7b"       : 0x7,
            "ramp"       : 0x8,
            "user"       : 0xf,
            "repeatuser" : 0xe,
        }
        setting = switcher.get(readVal, "Invalid")
        #print ("got setting: %s" % (setting))
        return setting

    ############################################################################
    @staticmethod
    def _setTestModePattern(regAdc,val):
        print ("setting test mode pattern %s" % (hex(val)))
        numNibbles = (len(hex(val).lstrip("0x").rstrip("L")))
        numBytes = ((numNibbles + 1) / 2)
        #print ("Pattern length = %s; Number of bytes = %s" % (numNibbles, numBytes))
        val_up1_lsb = None
        val_up1_msb = None
        val_up2_lsb = None
        val_up2_msb = None
        val_up3_lsb = None
        val_up3_msb = None
        val_up4_lsb = None
        val_up4_msb = None

        if (numNibbles == 1):
            val_up1_lsb = (val & 0xf)
        elif (numNibbles == 2):
            val_up1_lsb = (val & 0xff)
        elif (numNibbles == 3):
            val_up1_msb = (val & 0xf)
            val_up1_lsb = ((val >> 4) & 0xff)
        elif (numNibbles == 4):
            val_up1_msb = (val & 0xff)
            val_up1_lsb = ((val >> 8) & 0xff)
        elif (numNibbles == 5):
            val_up2_lsb = (val & 0xf)
            val_up1_msb = ((val >> 4) & 0xff)
            val_up1_lsb = ((val >> 12) & 0xff)
        elif (numNibbles == 6):
            val_up2_lsb = (val & 0xff)
            val_up1_msb = ((val >> 8) & 0xff)
            val_up1_lsb = ((val >> 16) & 0xff)
        elif (numNibbles == 7):
            val_up2_msb = (val & 0xf)
            val_up2_lsb = ((val >> 4) & 0xff)
            val_up1_msb = ((val >> 12) & 0xff)
            val_up1_lsb = ((val >> 20) & 0xff)
        elif (numNibbles == 8):
            val_up2_msb = (val & 0xff)
            val_up2_lsb = ((val >> 8) & 0xff)
            val_up1_msb = ((val >> 16) & 0xff)
            val_up1_lsb = ((val >> 24) & 0xff)
        elif (numNibbles == 9):
            val_up3_lsb = (val & 0xf)
            val_up2_msb = ((val >> 4) & 0xff)
            val_up2_lsb = ((val >> 12) & 0xff)
            val_up1_msb = ((val >> 20) & 0xff)
            val_up1_lsb = ((val >> 28) & 0xff)
        elif (numNibbles == 10):
            val_up3_lsb = (val & 0xff)
            val_up2_msb = ((val >> 8) & 0xff)
            val_up2_lsb = ((val >> 16) & 0xff)
            val_up1_msb = ((val >> 24) & 0xff)
            val_up1_lsb = ((val >> 32) & 0xff)
        elif (numNibbles == 11):
            val_up3_msb = (val & 0xf)
            val_up3_lsb = ((val >> 4) & 0xff)
            val_up2_msb = ((val >> 12) & 0xff)
            val_up2_lsb = ((val >> 20) & 0xff)
            val_up1_msb = ((val >> 28) & 0xff)
            val_up1_lsb = ((val >> 36) & 0xff)
        elif (numNibbles == 12):
            val_up3_msb = (val & 0xff)
            val_up3_lsb = ((val >> 8) & 0xff)
            val_up2_msb = ((val >> 16) & 0xff)
            val_up2_lsb = ((val >> 24) & 0xff)
            val_up1_msb = ((val >> 32) & 0xff)
            val_up1_lsb = ((val >> 40) & 0xff)
        elif (numNibbles == 13):
            val_up4_lsb = (val & 0xf)
            val_up3_msb = ((val >> 4) & 0xff)
            val_up3_lsb = ((val >> 12) & 0xff)
            val_up2_msb = ((val >> 20) & 0xff)
            val_up2_lsb = ((val >> 28) & 0xff)
            val_up1_msb = ((val >> 36) & 0xff)
            val_up1_lsb = ((val >> 44) & 0xff)
        elif (numNibbles == 14):
            val_up4_lsb = (val & 0xff)
            val_up3_msb = ((val >> 8) & 0xff)
            val_up3_lsb = ((val >> 16) & 0xff)
            val_up2_msb = ((val >> 24) & 0xff)
            val_up2_lsb = ((val >> 32) & 0xff)
            val_up1_msb = ((val >> 40) & 0xff)
            val_up1_lsb = ((val >> 48) & 0xff)
        elif (numNibbles == 15):
            val_up4_msb = (val & 0xf)
            val_up4_lsb = ((val >> 4) & 0xff)
            val_up3_msb = ((val >> 12) & 0xff)
            val_up3_lsb = ((val >> 20) & 0xff)
            val_up2_msb = ((val >> 28) & 0xff)
            val_up2_lsb = ((val >> 36) & 0xff)
            val_up1_msb = ((val >> 44) & 0xff)
            val_up1_lsb = ((val >> 52) & 0xff)
        elif (numNibbles == 16):
            val_up4_msb = (val & 0xff)
            val_up4_lsb = ((val >> 8) & 0xff)
            val_up3_msb = ((val >> 16) & 0xff)
            val_up3_lsb = ((val >> 24) & 0xff)
            val_up2_msb = ((val >> 32) & 0xff)
            val_up2_lsb = ((val >> 40) & 0xff)
            val_up1_msb = ((val >> 48) & 0xff)
            val_up1_lsb = ((val >> 56) & 0xff)

        if val_up1_lsb is not None: regAdc.write(regaddr._USER_PATTERN_1_LSB_,val_up1_lsb)
        if val_up1_msb is not None: regAdc.write(regaddr._USER_PATTERN_1_MSB_,val_up1_msb)
        if val_up2_lsb is not None: regAdc.write(regaddr._USER_PATTERN_2_LSB_,val_up2_lsb)
        if val_up2_msb is not None: regAdc.write(regaddr._USER_PATTERN_2_MSB_,val_up2_msb)
        if val_up3_lsb is not None: regAdc.write(regaddr._USER_PATTERN_3_LSB_,val_up3_lsb)
        if val_up3_msb is not None: regAdc.write(regaddr._USER_PATTERN_3_MSB_,val_up3_msb)
        if val_up4_lsb is not None: regAdc.write(regaddr._USER_PATTERN_4_LSB_,val_up4_lsb)
        if val_up4_msb is not None: regAdc.write(regaddr._USER_PATTERN_4_MSB_,val_up4_msb)

    ############################################################################
    @staticmethod
    def test_mode(params):
        #'''-test_mode=mode [-pattern=hexdata]\n\nSets the ADC JESD Block test mode to generate one of various test patterns or to turn off test mode.\nPossible modes are off, chkrbd, 10wtoggle, pr31b, pr23b, pr15b, pr9b, pr7b, ramp, user, repeatuser\nPattern data is used for 'user' and 'repeatuser' modes; it may contain a max of 8 bytes.'''
        '''-test_mode=mode [-pattern=hexdata]\n\nSets the ADC pipeline test mode to generate one of various test patterns or to turn off test mode.\nPossible modes are off, zeros, +fs, -fs, chkrbd, pr23b, pr9b, 10wtoggle, ramp, user, repeatuser.\nPattern data is used for 'user' and 'repeatuser' modes; it may contain a max of 8 bytes (16 hex characters).\nThe User Pattern hexdata (without spaces) is processed from left to right as UP1[7:0] UP1[15:8] UP2[7:0] UP2[15:8] UP3[7:0] UP3[15:8] UP4[7:0] UP4[15:8].'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        test_mode_param = params['test_mode']
        #print ("Received test_mode: %s" % (test_mode_param))
        #test_mode_val = WdspJESD._getJesdBlockTestModeVal(test_mode_param)
        test_mode_val = WdspJESD._getAdcPipelineTestModeVal(test_mode_param)
        if test_mode_val == "Invalid":
           print ("Invalid test_mode")
           return False
        if params['verbose'] >= 1:
            print ("test_mode val: %s" % (test_mode_val))
        pattern_param = None
        if params['pattern']:
            #print ("Pattern length = %s" % (len(params['pattern'])))
            try:
                pattern_param = int(params['pattern'], 16)
            except:
                print ("Invalid pattern input")
                return False
            if pattern_param > 0xFFFFFFFFFFFFFFFF:
                print ("Pattern input exceeded maximum allowed 16 hex characters")
                return False
        completeResource = []
        for slot, seg, chan, pin in  params.pins.pinContext:
            if pin.resourceName[:-2] not in completeResource:
                regAdc = WdspCommon._getDigAdcChan(slot, chan)
                #if (test_mode_val >= 0xe) and (pattern_param > 0x0):
                if ("user" in test_mode_param) and (pattern_param is not None):
                    WdspJESD._setTestModePattern(regAdc,pattern_param)
                print ("Setting test mode for slot %s seg %s chan %s" % (slot, int(seg), chan))
                regAdc.write(regaddr._ADC_TEST_MODE_CONTROL_LOCAL_,test_mode_val)
                # For future sprint when decimation is being used, also set test mode in register 0x573
                #regAdc.write(0x573,test_mode_val)
                completeResource.append(pin.resourceName[:-2])
        return True

    ############################################################################
    @staticmethod
    def sync(params):
        '''sync\n\nEnable Sysref timer and sync JESD accross FPGA, ADC and HMC.'''
        print ("%s" % ("Enable Sysref timer and sync JESD (Hard Reset)"))
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        for slot, seg in  params.pins.units:
            if prevSlot != slot:
                print ("%s %s" % ("sync dig JESD for slot", slot))
                regs = {'fpgaS1' : WdspCommon._getSailboat(slot, 1),
                        'fpgaS2' : WdspCommon._getSailboat(slot, 2),
                         'adcS1' : WdspCommon._getDigAdcChan(slot, 1),
                         'adcS2' : WdspCommon._getDigAdcChan(slot, 2),
                         'adcS3' : WdspCommon._getDigAdcChan(slot, 3),
                         'adcS4' : WdspCommon._getDigAdcChan(slot, 4),
                           'hmc' : WdspCommon._getDigHmc(slot)}
                sync(regs, slot)
                prevSlot = slot
        return True

    ############################################################################
    @staticmethod
    def resync(params):
        '''resync\n\nEnable Sysref timer and sync JESD accross FPGA, ADC and HMC.'''
        print ("%s" % ("enable sysref timer and sync JESD (Soft Reset)"))
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        for slot, seg in  params.pins.units: # needs to be updated for seg 2
            if prevSlot != slot:
                print ("%s %s" % ("resync dig JESD for slot", slot))
                regs = {'fpgaS1' : WdspCommon._getSailboat(slot, 1),
                        'fpgaS2' : WdspCommon._getSailboat(slot, 2),
                         'adcS1' : WdspCommon._getDigAdcChan(slot, 1),
                         'adcS2' : WdspCommon._getDigAdcChan(slot, 2),
                         'adcS3' : WdspCommon._getDigAdcChan(slot, 3),
                         'adcS4' : WdspCommon._getDigAdcChan(slot, 4),
                           'hmc' : WdspCommon._getDigHmc(slot)}
                resync(regs, slot)
                prevSlot = slot
        return True
    
    ############################################################################
    @staticmethod
    def quicksync(params):
        '''quicksync\n\nFor use in Sysref cal only'''
        print ("%s" % ("quicksync (for use in Sysref Cal only)"))
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        for slot, seg in  params.pins.units:
            if prevSlot != slot:
                print ("%s %s" % ("quicksync dig JESD for slot", slot))
                regs = {'fpgaS1' : WdspCommon._getSailboat(slot, 1),
                        'fpgaS2' : WdspCommon._getSailboat(slot, 2),
                         'adcS1' : WdspCommon._getDigAdcChan(slot, 1),
                         'adcS2' : WdspCommon._getDigAdcChan(slot, 2),
                         'adcS3' : WdspCommon._getDigAdcChan(slot, 3),
                         'adcS4' : WdspCommon._getDigAdcChan(slot, 4),
                           'hmc' : WdspCommon._getDigHmc(slot)}
                quicksync(regs, slot)
        return True
        
    ############################################################################
    @staticmethod
    def chk_sync(params):
        '''chk_sync\n\nDisplays the JESD link status\n-v option will display the JESD Sync register values in hex'''
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;

        for slot, seg  in  params.pins.units:
                regSail = WdspCommon._getSailboat(slot, seg)
                regAdc = WdspCommon._getDigAdc(slot, seg)
                allPassed = True
                numOfFails = 0

                reg38Stat = WdspJESD._get_fpga_jesd_internal_register(0x38, regSail)
                reg1cStat = WdspJESD._get_fpga_jesd_internal_register(0x1C, regSail)
                sleep(.001)
                reg1cStat = WdspJESD._get_fpga_jesd_internal_register(0x1C, regSail)
                reg3cStat = WdspJESD._get_fpga_jesd_internal_register(0x3C, regSail)
                reg4Stat  = WdspJESD._get_fpga_jesd_internal_register(0x4, regSail)
                hardReset = regSail.read(SAIL.DIG_JESD_CSR)

                reg120Stat = regAdc.read(regaddr._SYSREF_CTRL_1_)
                reg12aStat = regAdc.read(regaddr._SYSREF_STATUS_3_)
                reg56fStat = regAdc.read(regaddr._PLL_STAT_)
                jesdParamL = regAdc.read(regaddr._JESD_PARAM_L_) & 0xf
                L = jesdParamL + 1 # number of JESD Lanes

                verboseVals = {
                0x038 : "",
                0x01c : "",
                0x03c : "",
                0x004 : "",
                0x000 : "",
                0x12a : "",
                0x56f : "",
                0x120 : ""
                };

                if params['verbose'] >= 1:
                    verboseVals[0x038] = "{:#010x}".format(reg38Stat)
                    verboseVals[0x01c] = "{:#010x}".format(reg1cStat)
                    verboseVals[0x03c] = "{:#010x}".format(reg3cStat)
                    verboseVals[0x004] = "{:#010x}".format(reg4Stat)
                    verboseVals[0x000] = "{:#010x}".format(hardReset)
                    verboseVals[0x12a] = "{:#010x}".format(reg12aStat)
                    verboseVals[0x56f] = "{:#010x}".format(reg56fStat)
                    verboseVals[0x120] = "{:#010x}".format(reg120Stat)

                passFailStat = {
                0x038 : "FAIL",
                0x01c : "FAIL",
                0x03c : "FAIL",
                0x004 : "FAIL",
                0x000 : "FAIL",
                0x12a : "FAIL",
                0x56f : "FAIL",
                0x120 : "FAIL"
                };

                expectedL = 0x0
                for lane in range(L):
                    expectedL = (expectedL | 0xe << 4*lane)

                if reg38Stat == 0x10001:
                   passFailStat[0x038] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                if reg1cStat == 0:
                   passFailStat[0x01c] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                if reg3cStat == expectedL:
                   passFailStat[0x03c] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                if reg4Stat == 0:
                   passFailStat[0x004] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                if hardReset == 0:
                   passFailStat[0x000] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                if (reg12aStat & 0xff) != 0:
                   passFailStat[0x12a] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                if (reg56fStat & 0x80) == 0x80:
                   passFailStat[0x56f] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                if (reg120Stat & 0x6) == 0:
                   passFailStat[0x120] = "Pass"
                else:
                   allPassed = False
                   numOfFails = numOfFails + 1
                
                if allPassed:
                    print ("JESD Sync Status PASSED for Slot %s Seg %s" % (slot,int(seg)))
                else:
                    print ("JESD Sync Status FAILED: %s Failures for Slot %s Seg %s" % (numOfFails,slot,int(seg)))

                print ("%-35s %-1s %-12s %-12s" % ("Fpga Sync Status (0x38)",":", passFailStat[0x038], verboseVals[0x038]))
                print ("%-35s %-1s %-12s %-12s" % ("Fpga Link Status (0x1C)",":", passFailStat[0x01c], verboseVals[0x01c]))
                print ("%-35s %-1s %-12s %-12s" % ("Fpga Dbg  Status (0x3C)",":", passFailStat[0x03c], verboseVals[0x03c]))
                print ("%-35s %-1s %-12s %-12s" % ("Fpga Soft Reset  (0x04)",":", passFailStat[0x004], verboseVals[0x004]))

                print ("%-35s %-1s %-12s %-12s" % ("Fpga Hard Reset  (DIG_JESD_CSR)",":", passFailStat[0x000], verboseVals[0x000]))
                print ("%-35s %-1s %-12s %-12s" % ("Adc Sysref Count (0x12a)",":", passFailStat[0x12a], verboseVals[0x12a]))
                print ("%-35s %-1s %-12s %-12s" % ("Adc PLL Lock     (0x56f)",":", passFailStat[0x56f], verboseVals[0x56f]))
                print ("%-35s %-1s %-12s %-12s" % ("Adc Sysref State (0x120)",":", passFailStat[0x120], verboseVals[0x120]))
                print ()

    ############################################################################
    _EXCLUDED_FUNCTIONS_ = ('jesd', 'help', 'dispatch')
    _MAPPED_FUNCS_ = {# 'setDDC_ncoFreq' : 'ncomhz'
                      #,'setDDC_TestModeInput' : 'testnumber'
                      #,'setDDC_chans': 'ddcchans'
                      #,'setDDC_mode': 'ddcmode'
                      #,'ddcdec': 'decddc'
                      #,'gain': 'gaindB'
                     }
    _REVERSE_MAPPED_FUNCS_ = {v : k for k,v in _MAPPED_FUNCS_.items()}
    @staticmethod
    def _listCommands(verbose = 0):
        for func in WdspJESD.__dict__:
            seperator = ':  '
            if func[0] == '_' or func in WdspJESD._EXCLUDED_FUNCTIONS_:
                continue
            mappedname = WdspJESD._MAPPED_FUNCS_.get(func)
            if mappedname is None:
                mappedname = func
            outstr = mappedname
            if verbose > 0:
                docStr = WdspJESD.__dict__[func].__func__.__doc__
                if docStr is not None:
                    if verbose > 2:
                        docStrs = docStr.split('\n')
                        spacer = ' ' * (len(mappedname) + len(seperator))
                        outstr += seperator + docStrs[0] + '\n'
                        for i in range(1,len(docStrs)):
                            outstr += spacer + docStrs[i] + '\n'
                    elif verbose > 1:
                        outstr += seperator + docStr.split('\n')[0]
                else:
                    outstr += seperator + 'document'
            print ("%s" % (outstr))

    ############################################################################
    @staticmethod
    def help(params):
        print ("%s" %(WdspJESD.jesd.__doc__))
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            WdspJESD._listCommands(verbose)
        return True

    ############################################################################
#"""
#    Examples:
#        jesd -display                             = display jesd status
#        jesd -display -v                          = display jesd status with additional information
#        jesd -test_mode=mode [-pattern=hexdata]   = sets the ADC test mode to generate one of various test patterns or to turn off test mode
#                                                    possible modes are off, zeros, +fs, -fs, chkrbd, pr23b, pr9b, 10wtoggle, user, repeatuser, ramp
#                                                    pattern data is used for 'user' and 'repeatuser' modes; max of 8 bytes
#        jesd reset                                = executes the user contructed recipe file named dig_reset.py
#        jesd sync                                 = executes the sync recipe from dig_reset.py
#        jesd resync                               = executes the resync recipe from dig_reset.py
#        jesd adc_dump -filename=file.txt          = dump the ADC JESD relevant registers to the specified file
#        jesd sail_dump -filename=file.txt         = dump the SAILBOAT FPGA JESD relevant registers to the specified file
#        jesd load_mem [-start=offset] [-samples=numSamples] -filename=[file.csv|file.awav|sine]
#                                                  = loads Sailboat FPGA capture memory from a specified file.
#                                                    If filename is sine a sine wave with period=samples will be loaded into memory instead.
#        jesd dump_mem [-start=offset] [-samples=numSamples] [-columns=numCol] [-format=hex|dec|general] [-filename=file.csv|file.awav]
#                                                  = dumps Sailboat FPGA capture memory to a specified file
#"""
    @staticmethod
    def dispatch(params):
        params['args'].remove("jesd")
        for opt in params['options']:
            params['args'].append(opt)
            if '--display' in opt:
                params['args'].append("display")
        printHelp = True
        for funcName in params['args']:
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName[0] == '-' or funcName[0] == '_':
                continue
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in WdspJESD.__dict__:
                    print ("%s" %(WdspJESD.__dict__[funcName].__func__.__doc__))
                    return False
            if funcName in WdspJESD.__dict__:
                result = WdspJESD.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(WdspJESD.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown jesd command: %s" % (funcName))
        if printHelp is True:
            WdspJESD.help(params)

################################################################################
#
registry['commands']['jesd'] = WdspJESD.dispatch, "JESD commands"
registry['help']['commands']['jesd'] = WdspJESD.jesd.__doc__
