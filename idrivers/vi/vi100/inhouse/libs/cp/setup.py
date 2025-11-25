#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from  .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
#from .dumperutil import findpath, uniqueslots

class Vi100SETUP:

    @staticmethod
    def setup(params):
        '''
        Provides setup information for VI100.
        'display' command shows VIC_STAT reading and setup of VI100.

        VI100 Dumper supports showing DBG_POWER_CHK, DBG_QUIESCENT, and VI_ADC_DATA state by using verbose mode.
        Verbose Options:
          -v  Displays contents of VI_ADC_DATA (uncalibrated live reading of the ADC, displayed as "VDATA" and "IDATA")
          -vv Displays the DBG_POWER_CHK and DBG_QUIESCENT content

        ex:
            vi100 setup display -slot=7 -all -v
        '''
        Vi100SETUP.help()
        return True
    
    @staticmethod
    def help(params = None):
        print (Vi100SETUP.setup.__doc__)
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            Vi100SETUP._listCommands(verbose)
        return True

    @staticmethod
    def display(params):
        '''switch -display\ndisplays the state of the user controllable switches.'''
        prevSlot = -1
        prevSeg = -1
        completedPin = []
        completedSlot = []
        completedSeg = []
        completedSeg1 = []
        completedPin2 = []
        completedSlot2 = []
        count = 0
        hvauthzdState = 0
        displayCount1 = 0
        displayCount2 = 0

        for slot, seg, chan, pin in  params.pins.pinContext:
            reg = getRegister()
            # Get VIC_STAT for each segment
            if slot not in completedSlot:
                print 
                print ("{:4} {:3}".format("Slot", slot))
                print
                #print ("{:16} {:1} {:10} {:14} {:7} {:7} {:7} {:12} {:10} {:8} {:10} {:7} {:13} {:7} {:12} {:7} {:8} {:9} {:7} {:8} {:7} {:11} {:8} {:8} {:12} {:11} {:7} {:7} {:4}".format("VIC_STAT",         "|", "LB_PRESENT", "LB_PRESENT_ERR", "ICL_ALM", "VCL_ALM", "FASTCLP", "FCM_PAGE_ERR", "AWG_TR_ERR", "AWG_BUSY", "DIG_TR_ERR", "UPD_INV", "CON_FIFO_AFUL", "TIMEOUT", "RAIL_OVF_UNF", "RAILBSY", "PLLLOCK", "OVERPOWER", "OVF_UNF", "HVAUTHZD", "CON_BSY", "CAPTURE_BSY", "DDR_INIT", "BIST_ERR", "TD_TRANSIENT", "CONVERT_BSY", "TMR_BSY", "FWR_ERR", "BUSY"))
                #print ("{:16} {:1} {:10} {:14} {:7} {:7} {:7} {:12} {:10} {:8} {:10} {:7} {:13} {:7} {:12} {:7} {:8} {:9} {:7} {:8} {:7} {:11} {:8} {:8} {:12} {:11} {:7} {:7} {:4}".format("----------------", "|", "----------", "--------------", "-------", "-------", "-------", "------------", "----------", "--------", "----------", "-------", "-------------", "-------", "------------", "-------", "-------", "---------", "-------", "--------", "-------", "-----------", "--------", "--------", "------------", "-----------", "-------", "-------", "----"))
                for islot, iseg, ichan, ipin in  params.pins.pinContext:
                    if (slot == islot):
                        segString = "slot" + str(islot) + "_" + str(iseg)
                        #print("%s" % segString)
                        if segString not in completedSeg:
                            if (displayCount1 == 0):
                                print ("{:16} {:1} {:10} {:14} {:7} {:7} {:7} {:12} {:10} {:8} {:10} {:7} {:13} {:7} {:12} {:7} {:8} {:9} {:7} {:8} {:7} {:11} {:8} {:8} {:12} {:11} {:7} {:7} {:4}".format("VIC_STAT",         "|", "LB_PRESENT", "LB_PRESENT_ERR", "ICL_ALM", "VCL_ALM", "FASTCLP", "FCM_PAGE_ERR", "AWG_TR_ERR", "AWG_BUSY", "DIG_TR_ERR", "UPD_INV", "CON_FIFO_AFUL", "TIMEOUT", "RAIL_OVF_UNF", "RAILBSY", "PLLLOCK", "OVERPOWER", "OVF_UNF", "HVAUTHZD", "CON_BSY", "CAPTURE_BSY", "DDR_INIT", "BIST_ERR", "TD_TRANSIENT", "CONVERT_BSY", "TMR_BSY", "FWR_ERR", "BUSY"))
                                print ("{:16} {:1} {:10} {:14} {:7} {:7} {:7} {:12} {:10} {:8} {:10} {:7} {:13} {:7} {:12} {:7} {:8} {:9} {:7} {:8} {:7} {:11} {:8} {:8} {:12} {:11} {:7} {:7} {:4}".format("----------------", "|", "----------", "--------------", "-------", "-------", "-------", "------------", "----------", "--------", "----------", "-------", "-------------", "-------", "------------", "-------", "-------", "---------", "-------", "--------", "-------", "-----------", "--------", "--------", "------------", "-----------", "-------", "-------", "----"))
                            reg.setResource(getResource(ipin))
                            vicStatRead = reg.read(VIC.VIC_STAT)
                            lbPresent = (vicStatRead & VIC.VIC_STAT_LB_PRESENT) >> VIC.VIC_STAT_LB_PRESENT_OFFSET
                            lbPresentErr = (vicStatRead & VIC.VIC_STAT_LB_PRESENT_ERR) >> VIC.VIC_STAT_LB_PRESENT_ERR_OFFSET
                            iclAlm = (vicStatRead & VIC.VIC_STAT_ICL_ALM) >> VIC.VIC_STAT_ICL_ALM_OFFSET
                            vclAlm = (vicStatRead & VIC.VIC_STAT_VCL_ALM) >> VIC.VIC_STAT_VCL_ALM_OFFSET
                            fastClp = (vicStatRead & VIC.VIC_STAT_FASTCLP) >> VIC.VIC_STAT_FASTCLP_OFFSET
                            fcmPageErr = (vicStatRead & VIC.VIC_STAT_FCM_PAGE_ERR) >> VIC.VIC_STAT_FCM_PAGE_ERR_OFFSET
                            awgTrErr = (vicStatRead & VIC.VIC_STAT_AWG_TR_ERR) >> VIC.VIC_STAT_AWG_TR_ERR_OFFSET
                            awgBusy = (vicStatRead & VIC.VIC_STAT_AWG_BUSY) >> VIC.VIC_STAT_AWG_BUSY_OFFSET
                            digTrErr = (vicStatRead & VIC.VIC_STAT_DIG_TR_ERR) >> VIC.VIC_STAT_DIG_TR_ERR_OFFSET
                            updInv = (vicStatRead & VIC.VIC_STAT_UPD_INV) >> VIC.VIC_STAT_UPD_INV_OFFSET
                            conFifoAful = (vicStatRead & VIC.VIC_STAT_CON_FIFO_AFUL) >> VIC.VIC_STAT_CON_FIFO_AFUL_OFFSET
                            timeout = (vicStatRead & VIC.VIC_STAT_TIMEOUT) >> VIC.VIC_STAT_TIMEOUT_OFFSET
                            railOvfUnf = (vicStatRead & VIC.VIC_STAT_RAIL_OVF_UNF) >> VIC.VIC_STAT_RAIL_OVF_UNF_OFFSET
                            railBsy = (vicStatRead & VIC.VIC_STAT_RAIL_BSY) >> VIC.VIC_STAT_RAIL_BSY_OFFSET
                            pllLock = (vicStatRead & VIC.VIC_STAT_PLL_LOCK) >> VIC.VIC_STAT_PLL_LOCK_OFFSET
                            overPower = (vicStatRead & VIC.VIC_STAT_OVERPOWER) >> VIC.VIC_STAT_OVERPOWER_OFFSET
                            ovfUnf = (vicStatRead & VIC.VIC_STAT_OVF_UNF) >> VIC.VIC_STAT_OVF_UNF_OFFSET
                            hvauthzd = (vicStatRead & VIC.VIC_STAT_HVAUTHZD) >> VIC.VIC_STAT_HVAUTHZD_OFFSET
                            conBsy = (vicStatRead & VIC.VIC_STAT_CON_BSY) >> VIC.VIC_STAT_CON_BSY_OFFSET
                            captureBsy = (vicStatRead & VIC.VIC_STAT_CAPTURE_BSY) >> VIC.VIC_STAT_CAPTURE_BSY_OFFSET
                            ddrInit = (vicStatRead & VIC.VIC_STAT_DDR_INIT) >> VIC.VIC_STAT_DDR_INIT_OFFSET
                            bistErr = (vicStatRead & VIC.VIC_STAT_BIST_ERR) >> VIC.VIC_STAT_BIST_ERR_OFFSET
                            tdTransient = (vicStatRead & VIC.VIC_STAT_TD_TRANSIENT) >> VIC.VIC_STAT_TD_TRANSIENT_OFFSET
                            convertBsy = (vicStatRead & VIC.VIC_STAT_CONVERT_BSY) >> VIC.VIC_STAT_CONVERT_BSY_OFFSET
                            tmrBsy = (vicStatRead & VIC.VIC_STAT_TMR_BSY) >> VIC.VIC_STAT_TMR_BSY_OFFSET
                            fwrErr = (vicStatRead & VIC.VIC_STAT_FRW_ERR) >> VIC.VIC_STAT_FRW_ERR_OFFSET
                            busy = (vicStatRead & VIC.VIC_STAT_BUSY) >> VIC.VIC_STAT_BUSY_OFFSET
                            hvauthzdState = hvauthzd
                            print ("{:3} {:<1} {:<10} {:^1} {:^10} {:^14} {:^7} {:^7} {:^7} {:^12} {:^10} {:^8} {:^10} {:^7} {:^13} {:^7} {:^12} {:^7} {:^8} {:^9} {:^7} {:^8} {:^7} {:^11} {:^8} {:^8} {:^12} {:^11} {:^7} {:^7} {:^4}".format("Seg", iseg, hex(vicStatRead), "|", lbPresent, lbPresentErr, iclAlm, vclAlm, fastClp, fcmPageErr, awgTrErr, awgBusy, digTrErr, updInv, conFifoAful, timeout, railOvfUnf, railBsy, pllLock, overPower, ovfUnf, hvauthzd, conBsy, captureBsy, ddrInit, bistErr, tdTransient, convertBsy, tmrBsy, fwrErr, busy))
                            displayCount1 += 1
                            completedSeg.append(segString)
                        
                        if segString not in completedSeg1:
                            if (displayCount2 == 0):
                                print ("{:16} {:1} {:14} {:18} {:15}".format("VIC_GCSR",         "|", "LB_PRESENT_OVR", "LB_PRESENT_OVR_VAL", "FCM_PAGE_ERR_EN"))
                                print ("{:16} {:1} {:14} {:18} {:15}".format("----------------", "|", "--------------", "------------------", "---------------"))
                            reg.setResource(getResource(ipin))
                            vicGcsrRead = reg.read(VIC.VIC_GCSR)
                            lbPresentOvr = (vicGcsrRead & VIC.VIC_GCSR_LB_PRESENT_OVR) >> VIC.VIC_GCSR_LB_PRESENT_OVR_OFFSET
                            lbPresentOvrVal = (vicGcsrRead & VIC.VIC_GCSR_LB_PRESENT_OVR_VAL) >> VIC.VIC_GCSR_LB_PRESENT_OVR_VAL_OFFSET
                            fcmPageErrEn = (vicGcsrRead & VIC.VIC_GCSR_FCM_PAGE_ERR_EN) >> VIC.VIC_GCSR_FCM_PAGE_ERR_EN_OFFSET
                            
                            print ("{:3} {:<1} {:<10} {:^1} {:^14} {:^18} {:^15} ".format("Seg", iseg, hex(vicGcsrRead), "|", lbPresentOvr, lbPresentOvrVal, fcmPageErrEn))
                            displayCount2 += 1
                            completedSeg1.append(segString)

                        if params['verbose'] >= 2 :
                            pinString = "slot" + str(slot) + "_" + ipin.name
                            #print("%s" % pinString)
                            if (count == 0):
                                print
                                #print ("{:13} {:1} {:9} {:11} {:11} {:11} {:10} {:10}".format("DBG_POWER_CHK", "|", "OVERPOWER", "CHECK2_FAIL", "CHECK1_FAIL", "OVERCURRENT", "CHK2_POWER", "CHK1_POWER"))
                                #print ("{:13} {:1} {:9} {:11} {:11} {:11} {:10} {:10}".format("-------------", "|", "---------", "-----------", "-----------", "-----------", "----------", "----------"))
                                print ("{:13} {:1} {:12} {:9} {:11} {:10} {:10} {:10} {:10} {:1} {:13} {:1} {:12} {:9}".format("DBG_POWER_CHK", "|", "CH_MAX_POWER", "OVERPOWER", "OVERCURRENT", "CHK1_POWER", "  CHECK1  ", "CHK2_POWER", "  CHECK2  ", "|", "DBG_QUIESCENT", "|", "CH_ALLOW_PWR", "POWER_CHK"))
                                print ("{:13} {:1} {:12} {:9} {:11} {:10} {:10} {:10} {:10} {:1} {:13} {:1} {:12} {:9}".format("-------------", "|", "------------", "---------", "-----------", "----------", "----------", "----------", "----------", "|", "-------------", "|", "------------", "---------"))
                            if pinString not in completedPin:
                                reg.setResource(getResource(ipin))
                                dbgPowerChkRead = reg.read(VIC.DBG_POWER_CHK)
                                overpower = (dbgPowerChkRead & VIC.DBG_POWER_CHK_OVERPOWER) >> VIC.DBG_POWER_CHK_OVERPOWER_OFFSET
                                check2Fail = (dbgPowerChkRead & VIC.DBG_POWER_CHK_CHECK2_FAIL) >> VIC.DBG_POWER_CHK_CHECK2_FAIL_OFFSET
                                check1Fail = (dbgPowerChkRead & VIC.DBG_POWER_CHK_CHECK1_FAIL) >> VIC.DBG_POWER_CHK_CHECK1_FAIL_OFFSET
                                overCurrent = (dbgPowerChkRead & VIC.DBG_POWER_CHK_OVERCURRENT) >> VIC.DBG_POWER_CHK_OVERCURRENT_OFFSET
                                chk2Power = (dbgPowerChkRead & VIC.DBG_POWER_CHK_CHK2_POWER) >> VIC.DBG_POWER_CHK_CHK2_POWER_OFFSET
                                chk1Power = (dbgPowerChkRead & VIC.DBG_POWER_CHK_CHK1_POWER) >> VIC.DBG_POWER_CHK_CHK1_POWER_OFFSET
                                powerLsb = 0.00212
                                chk2Power *= powerLsb
                                chk1Power *= powerLsb
                                
                                chMaxRead = reg.read(VIC.CH_MAX)
                                chMaxPower = (chMaxRead & VIC.CH_MAX_POWER) >> VIC.CH_MAX_POWER_OFFSET
                                chMaxPower *= powerLsb

                                dbgQuiescent = reg.read(VIC.DBG_QUIESCENT)
                                chAllowPwr = (dbgQuiescent & VIC.DBG_QUIESCENT_CH_ALLOW_PWR) >> VIC.DBG_QUIESCENT_CH_ALLOW_PWR_OFFSET
                                powerChk = (dbgQuiescent & VIC.DBG_QUIESCENT_POWER_CHK) >> VIC.DBG_QUIESCENT_POWER_CHK_OFFSET
                                chAllowPwr *= powerLsb
                                powerChk *= powerLsb

                                colorOdd = '\033[91m'
                                colorEnd = '\033[0m'
                                if ((count % 2) == 1):
                                    color = colorOdd
                                else:
                                    color = colorEnd
                                #print ("{:^4} {:^1} {:^1} {:^9} {:^11} {:^11} {:^11} {:^10} {:^10}".format(color+ipin.name, "         ", "|", overpower, check2Fail, check1Fail, overCurrent, chk2Power, chk1Power)+colorEnd)
                                print ("{:^4} {:^1} {:^1} {:^12} {:^9} {:^11} {:^10} {:^10} {:^10} {:^10} {:^1} {:^13} {:^1} {:^12} {:^9}".format(color+ipin.name, "         ", "|", chMaxPower, overpower, overCurrent, chk1Power, "FAIL" if check1Fail else "PASS", chk2Power, "FAIL" if check2Fail else "PASS", "|", "", "|", chAllowPwr, powerChk)+colorEnd)
                                #print ("{:4} {:^1}".format(color+ipin.name, "")+colorEnd)
                                count += 1

                                completedPin.append(pinString)
                completedSlot.append(slot)

            count = 0
            # Get VI100 setup state
            if slot not in completedSlot2:
                print
                #print ("{:3} {:1} {:5} {:6} {:8} {:14 {:}15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14}".format( "", "", "FMode", "IRange", "FV Range", "Force         ", "ClampL      ", "ClampH      ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", "MMode   ", "MI            ", "MV            ", "MV Range      "))
                #print ("{:3} {:1} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14}".format( "", "", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------------"))
                for islot, iseg, ichan, ipin in  params.pins.pinContext:
                    if (slot == islot):
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin2:
                            reg.setResource(getResource(ipin))
                            fcmCsrRead = reg.read(VIC.FCM_CSR)
                            gang = (fcmCsrRead & VIC.FCM_CSR_GANG) >> VIC.FCM_CSR_GANG_OFFSET
                            mode = (fcmCsrRead & VIC.FCM_CSR_FV_MODE) >> VIC.FCM_CSR_FV_MODE_OFFSET
                            irange = (fcmCsrRead & VIC.FCM_CSR_IRNG) >> VIC.FCM_CSR_IRNG_OFFSET
                            irangeStr = "N/A"
                            miLsb = 0
                            iclSrcLsb = 0
                            iclSnkLsb = 0
                            fiLsb = 0
                            ficonvert = 0
                            if (irange == 0):
                                irangeStr = "500 nA"
                                miLsb = VIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                iclSrcLsb = VIC.ICL_REF_SRC_LSB_arr[irange]
                                iclSnkLsb = VIC.ICL_REF_SNK_LSB_arr[irange]
                                fiLsb = VIC.FI_REF_SET_VAL_LSB_arr[irange]
                                ficonvert = 0.0000005
                            elif (irange == 1):
                                irangeStr = "5 uA"
                                miLsb = VIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                iclSrcLsb = VIC.ICL_REF_SRC_LSB_arr[irange]
                                iclSnkLsb = VIC.ICL_REF_SNK_LSB_arr[irange]
                                fiLsb = VIC.FI_REF_SET_VAL_LSB_arr[irange]
                                ficonvert = 0.000005
                            elif (irange == 2):
                                irangeStr = "50 uA"
                                miLsb = VIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                iclSrcLsb = VIC.ICL_REF_SRC_LSB_arr[irange]
                                iclSnkLsb = VIC.ICL_REF_SNK_LSB_arr[irange]
                                fiLsb = VIC.FI_REF_SET_VAL_LSB_arr[irange]
                                ficonvert = 0.00005
                            elif (irange == 3):
                                irangeStr = "500 uA"
                                miLsb = VIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                iclSrcLsb = VIC.ICL_REF_SRC_LSB_arr[irange]
                                iclSnkLsb = VIC.ICL_REF_SNK_LSB_arr[irange]
                                fiLsb = VIC.FI_REF_SET_VAL_LSB_arr[irange]
                                ficonvert = 0.0005
                            elif (irange == 4):
                                irangeStr = "5 mA"
                                miLsb = VIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                iclSrcLsb = VIC.ICL_REF_SRC_LSB_arr[irange]
                                iclSnkLsb = VIC.ICL_REF_SNK_LSB_arr[irange]
                                fiLsb = VIC.FI_REF_SET_VAL_LSB_arr[irange]
                                ficonvert = 0.005
                            elif (irange == 5):
                                irangeStr = "50 mA"
                                miLsb = VIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                iclSrcLsb = VIC.ICL_REF_SRC_LSB_arr[irange]
                                iclSnkLsb = VIC.ICL_REF_SNK_LSB_arr[irange]
                                fiLsb = VIC.FI_REF_SET_VAL_LSB_arr[irange]
                                ficonvert = 0.05
                            elif (irange == 6):
                                irangeStr = "500 mA"
                                miLsb = VIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                iclSrcLsb = VIC.ICL_REF_SRC_LSB_arr[irange]
                                iclSnkLsb = VIC.ICL_REF_SNK_LSB_arr[irange]
                                fiLsb = VIC.FI_REF_SET_VAL_LSB_arr[irange]
                                ficonvert = 0.5
                            fvrange = (fcmCsrRead & VIC.FCM_CSR_FV_RNG) >> VIC.FCM_CSR_FV_RNG_OFFSET
                            fvrangeStr = "N/A"
                            fvLsb = 0
                            fvconvert = 0;
                            if (fvrange == 1):
                                fvrangeStr = "2.5 V"
                                fvLsb = VIC.FV_REF_SET_VAL_LSB_arr[fvrange - 1]
                                fvconvert = 2.5
                            elif (fvrange == 2):
                                fvrangeStr = "5 V"
                                fvLsb = VIC.FV_REF_SET_VAL_LSB_arr[fvrange - 1]
                                fvconvert = 5.0
                            elif (fvrange == 3):
                                fvrangeStr = "10 V"
                                fvLsb = VIC.FV_REF_SET_VAL_LSB_arr[fvrange - 1]
                                fvconvert = 10.0
                            elif (fvrange == 4):
                                fvrangeStr = "25 V"
                                fvLsb = VIC.FV_REF_SET_VAL_LSB_arr[fvrange - 1]
                                fvconvert = 25.0
                            elif (fvrange == 5):
                                fvrangeStr = "50 V"
                                fvLsb = VIC.FV_REF_SET_VAL_LSB_arr[fvrange - 1]
                                fvconvert = 50.0
                            elif (fvrange == 6):
                                fvrangeStr = "100 V"
                                fvLsb = VIC.FV_REF_SET_VAL_LSB_arr[fvrange - 1]
                                fvconvert = 100.0
                            force = "N/A"
                            forceRef = 0
                            if ((fcmCsrRead & VIC.FCM_CSR_FV_MODE) >> VIC.FCM_CSR_FV_MODE_OFFSET):
                                fvRefRead = reg.read(VIC.FV_REF)
                                if (fvRefRead & 0x8000):
                                    forceRef = ((~fvRefRead & 0xffff)+1) * fvLsb * (-1)
                                else:
                                    forceRef = fvRefRead * fvLsb
                                    
                                force = str(round(forceRef, 9)) + " V"
                            else:
                                fiRefRead = reg.read(VIC.FI_REF)
                                if (fiRefRead & 0x8000):
                                    forceRef = ((~fiRefRead & 0xffff)+1) * fiLsb * (-1)
                                else:
                                    forceRef = fiRefRead * fiLsb
                                
                                force = str(round(forceRef, 9)) + " A"
                            clampl = "N/A"
                            clamph = "N/A"
                            vclLsb = VIC.VCL_REF_HI_LSB
                            if mode:
                                iclSrcRead = (reg.read(VIC.ICL_REF) & VIC.ICL_REF_SRC) >> VIC.ICL_REF_SRC_OFFSET;
                                iclSnkRead = (reg.read(VIC.ICL_REF) & VIC.ICL_REF_SNK) >> VIC.ICL_REF_SNK_OFFSET;
                                iclSrc = iclSrcRead * iclSrcLsb
                                iclSnk = iclSnkRead * iclSnkLsb
                                clampl = str(round(iclSnk, 9)) + " A"
                                clamph = str(round(iclSrc, 9)) + " A"
                            else:
                                vclHiRead = (reg.read(VIC.VCL_REF) & VIC.VCL_REF_HI) >> VIC.VCL_REF_HI_OFFSET;
                                vclLoRead = (reg.read(VIC.VCL_REF) & VIC.VCL_REF_LO) >> VIC.VCL_REF_LO_OFFSET;
                                vclHi = vclHiRead * vclLsb
                                vclLo = vclLoRead * (-vclLsb)
                                clampl = str(round(vclLo, 9)) + " V"
                                clamph = str(round(vclHi, 9)) + " V"
                                
                            railPos = "N/A"
                            railRef = reg.read(VIC.RAIL_REF)
                            if (((railRef & VIC.RAIL_REF_EN100) >> VIC.RAIL_REF_EN100_OFFSET) and hvauthzdState):
                                railPos = "100 V"
                            else:
                                railHiRead = (railRef & VIC.RAIL_REF_POS) >> VIC.RAIL_REF_POS_OFFSET
                                railHiLsb = VIC.RAIL_REF_POS_LSB
                                railPos = railHiRead * railHiLsb
                            railNeg = "N/A"
                            railLoRead = (railRef & VIC.RAIL_REF_NEG) >> VIC.RAIL_REF_NEG_OFFSET
                            railLoLsb = VIC.RAIL_REF_NEG_LSB
                            railNeg = railLoRead * railLoLsb
                            digCsrRead = reg.read(VIC.DIG_CSR)
                            samples = (digCsrRead & VIC.DIG_CSR_COUNT) >> VIC.DIG_CSR_COUNT_OFFSET
                            if (samples == 0):
                                samples = 262144
                            average = ((reg.read(VIC.DIG_AVG) & VIC.DIG_AVG_COUNT) >> VIC.DIG_AVG_COUNT_OFFSET) + 1
                            digCsrEn = (digCsrRead & VIC.DIG_CSR_EN) >> VIC.DIG_CSR_EN_OFFSET
                            mMode = "N/A"
                            isDiff = False
                            calByPass = (fcmCsrRead & VIC.FCM_CSR_CAL_BYPASS) >> VIC.FCM_CSR_CAL_BYPASS_OFFSET
                            #invert = [1, -1]
                            if (digCsrEn == 1): # 0x1 = capture current, differential ignored
                                mMode = "MI"
                            elif (digCsrEn == 2): # 0x10 = capture voltage, differential ignored
                                mMode = "MV"
                            elif (digCsrEn == 3): # 0x11 = capture voltage and current, differential ignored
                                mMode = "MV MI"
                            elif (digCsrEn == 4): # 0x100 = differential
                                isDiff = True
                                mMode = "Diff"
                            elif (digCsrEn == 5): # 0x101 = differential, capture current
                                isDiff = True
                                mMode = "Diff MI"
                            miStr = "N/A"
                            miRead = (reg.read(VIC.DIG_MI_DATA) & VIC.DIG_MI_DATA_DATA) >> VIC.DIG_MI_DATA_DATA_OFFSET
                            if(samples == 1 and (samples * average <= 4096)): #FW
                                if(miRead & 0x40000000):
                                    mi = (((~miRead & 0x7fffffff)+1) * miLsb) / (samples * average) * (-1)
                                else:
                                    mi = ((miRead & 0x7fffffff) * miLsb) / (samples * average)
                            else: #SW
                                if(miRead & 0x40000000):
                                    mi = (((~miRead & 0x7fffffff)+1) * miLsb) / (samples * average) * (-1)#2's complement
                                else:
                                    mi = ((miRead & 0x7fffffff) * miLsb) / (samples * average)

                            miStr = str(round(mi, 9)) + " A"
                            mvStr = "N/A"
                            diffRange = (fcmCsrRead & VIC.FCM_CSR_MVD_RNG) >> VIC.FCM_CSR_MVD_RNG_OFFSET
                            diffRangeStr = ""
                            mvRangeStr = "N/A"
                            diffMvRangeStr = "N/A"
                            #if not isDiff:
                            mvRangeRead = (fcmCsrRead & VIC.FCM_CSR_MV_RNG) >> VIC.FCM_CSR_MV_RNG_OFFSET
                            if (mvRangeRead == 0):
                                mvRangeStr = "+/- 1.25V"
                                mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[mvRangeRead]
                            elif (mvRangeRead == 1):
                                mvRangeStr = "+/- 2.5V"
                                mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[mvRangeRead]
                            elif (mvRangeRead == 2):
                                mvRangeStr = "+/- 5V"
                                mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[mvRangeRead]
                            elif (mvRangeRead == 3):
                                mvRangeStr = "+/- 10V"
                                mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[mvRangeRead]
                            elif (mvRangeRead == 4):
                                mvRangeStr = "+/- 25V"
                                mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[mvRangeRead]
                            elif (mvRangeRead == 5):
                                mvRangeStr = "-45V to +50V"
                                mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[mvRangeRead]
                            elif (mvRangeRead == 6):
                                mvRangeStr = "-45V to +100V"
                                mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[mvRangeRead]
                            if not isDiff:    
                                mvRead = (reg.read(VIC.DIG_MV_DATA) & VIC.DIG_MV_DATA_DATA) >> VIC.DIG_MV_DATA_DATA_OFFSET

                                if(samples == 1 and (samples * average <= 4096)): #FW
                                    if(mvRead & 0x40000000):
                                        mv = (((~mvRead & 0x7fffffff)+1) * mvLsb) / (samples * average) * (-1)
                                    else:
                                        mv = ((mvRead & 0x7fffffff) * mvLsb) / (samples * average)
                                else: #SW
                                    if(mvRead & 0x40000000):
                                        mv = (((~mvRead & 0x7fffffff)+1) * mvLsb) / (samples * average) * (-1)#2's complement
                                    else:
                                        mv = ((mvRead & 0x7fffffff) * mvLsb) / (samples * average)
                                mvStr = str(round(mv, 9)) + " V"
#                            elif (digCsrEn == 5): # (isDiff == True) && Capture Current mode
                            else: # isDiff == True
                                if (diffRange == 0):
                                    diffMvRangeStr = "0V - +3V"
                                    mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[diffRange+7]
                                elif (diffRange == 1):
                                    diffMvRangeStr = "-3V - +3V"
                                    mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[diffRange+7]
                                if (diffRange == 2):
                                    diffMvRangeStr = "-6V - +6V"
                                    mvLsb = VIC.DIG_MV_DATA_DATA_LSB_arr[diffRange+7]
                                mvRead = (reg.read(VIC.DIG_MV_DATA) & VIC.DIG_MV_DATA_DATA) >> VIC.DIG_MV_DATA_DATA_OFFSET
                                if(samples == 1 and (samples * average <= 4096)): #FW
                                    if(mvRead & 0x40000000):
                                        mv = (((~mvRead & 0x7fffffff)+1) * mvLsb) / (samples * average) * (-1)
                                    else:
                                        mv = ((mvRead & 0x7fffffff) * mvLsb) / (samples * average)
                                else: #SW
                                    if(mvRead & 0x40000000):
                                        mv = (((~mvRead & 0x7fffffff)+1) * mvLsb) / (samples * average) * (-1)
                                    else:
                                        mv = ((mvRead & 0x7fffffff) * mvLsb) / (samples * average)
                                mvStr = str(round(mv, 9)) + " V"
                            #VI_ADC_DATA
                            viAdcVDataRead = (reg.read(VIC.VI_ADC_DATA) & VIC.VI_ADC_DATA_VDATA) >> VIC.VI_ADC_DATA_VDATA_OFFSET
                            if(viAdcVDataRead & 0x8000):
                                viAdcVData = ((~viAdcVDataRead & 0xffff)+1) * mvLsb * (-1)
                            else:
                                viAdcVData = (viAdcVDataRead & 0xffff) * mvLsb
                            viAdcVStr = str(round(viAdcVData, 9)) + " V"
                            viAdcIDataRead = (reg.read(VIC.VI_ADC_DATA) & VIC.VI_ADC_DATA_IDATA) >> VIC.VI_ADC_DATA_IDATA_OFFSET
                            if(viAdcIDataRead & 0x8000):
                                viAdcIData = ((~viAdcIDataRead & 0xffff)+1) * miLsb * (-1)
                            else:
                                viAdcIData = (viAdcIDataRead & 0xffff) * miLsb
                            viAdcIStr = str(round(viAdcIData, 9)) + " A"
                            
                            #DBG_MVD_DATA
                            viAdcMvdStr = 0
                            mvdAdcDataValid = (reg.read(VIC.DBG_MVD_DATA) & VIC.DBG_MVD_DATA_VALID) >> VIC.DBG_MVD_DATA_VALID_OFFSET
                            if mvdAdcDataValid:
                                viAdcMvdDataRead = (reg.read(VIC.DBG_MVD_DATA) & VIC.DBG_MVD_DATA_DATA) >> VIC.DBG_MVD_DATA_DATA_OFFSET
                                if(viAdcMvdDataRead & 0x20000):
                                    viAdcMvdData = ((~viAdcMvdDataRead & 0x3ffff)+1) * mvLsb * (-1)
                                else:
                                    viAdcMvdData = (viAdcMvdDataRead & 0x3ffff) * mvLsb
                                viAdcMvdStr = str(round(viAdcMvdData, 9)) + " V"

                            dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE)
                            bwrange = (dbgChanSeRead & VIC.DBG_CHAN_SE_BW_SEL) >> VIC.DBG_CHAN_SE_BW_SEL_OFFSET
                            bwrangeStr = "N/A"
                            ficonvert = 0
                            if (bwrange == 0):
                                bwrangeStr = "5 kHz"
                            elif (bwrange == 1):
                                bwrangeStr = "10 kHz"
                            elif (bwrange == 2):
                                bwrangeStr = "20 kHz"
                            elif (bwrange == 3):
                                bwrangeStr = "40 kHz"
                            elif (bwrange == 4):
                                bwrangeStr = "80 kHz"
                            elif (bwrange == 5):
                                bwrangeStr = "160 kHz"
                            elif ((bwrange == 6) & (mode == 0)):
                                bwrangeStr = "320 kHz"
                            elif ((bwrange == 7) & (mode == 0)):
                                bwrangeStr = "640 kHz"
                            elif ((bwrange == 6) & (mode == 1)):
                                bwrangeStr = "fv no sup 320 kHz"
                            elif ((bwrange == 7) & (mode == 1)):
                                bwrangeStr = "fv no sup 640 kHz"
                                
                            dutConnectRead = reg.read(VIC.DUT_CONNECT)
                            gate = (dutConnectRead & VIC.DUT_CONNECT_GATE) >> VIC.DUT_CONNECT_GATE_OFFSET
                            gateMode = (dutConnectRead & VIC.DUT_CONNECT_GATE_MODE) >> VIC.DUT_CONNECT_GATE_MODE_OFFSET
                            gateStr = "N/A"
                            if ((gate == 0) & (gateMode == 0)):
                                gateStr = "OFF_LOZ"
                            elif ((gate == 0) & (gateMode == 1)):
                                gateStr = "OFF_HIZ"
                            elif (gate == 1):
                                gateStr = "ON"
                                
                            colorOdd = '\033[91m'
                            colorEnd = '\033[0m'
                            if ((count % 2) == 1):
                                color = colorOdd
                            else:
                                color = colorEnd

                            verbose = params['verbose']

                            if (digCsrEn == 0 or digCsrEn == 1):#MI
                                if verbose > 0:
                                    if (count == 0):
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MI      ", "    VDATA     " if verbose else "", "    IDATA     " if verbose else "", "   MV Range   ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------" if verbose else "", "--------------" if verbose else "", "--------------", "--------"))
                                    print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^14} {:^14} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, miStr,  viAdcVStr if verbose else "", viAdcIStr if verbose else "", mvRangeStr, gateStr)+colorEnd)
                                else:
                                    if (count == 0):
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MI      ", "   MV Range   ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------"))
                                    print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, miStr, mvRangeStr, gateStr)+colorEnd)
                            elif (digCsrEn == 5):#DIFF MI
                                if verbose > 0:
                                    if (count == 0):
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:14} {:14} {:15} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MI      ", "   Diff MV    ", "  Diff VDATA  " if verbose else "", "    VDATA     " if verbose else "", "    IDATA     " if verbose else "", "   MV Range   ", " Diff MV Range ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:14} {:14} {:15} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------------" if verbose else "", "--------------" if verbose else "", "--------------" if verbose else "", "--------------", "---------------", "--------"))
                                    print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^14} {:^14} {:^14} {:^14} {:^15} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, miStr, mvStr, viAdcMvdStr if verbose else "", viAdcVStr if verbose else "", viAdcIStr if verbose else "", mvRangeStr, diffMvRangeStr, gateStr)+colorEnd)
                                else:
                                    if (count == 0):
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:15} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MI      ", "   Diff MV    ", "   MV Range   ", " Diff MV Range ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:15} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------------", "---------------", "--------"))
                                    print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^14} {:^15} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, miStr, mvStr, mvRangeStr, diffMvRangeStr, gateStr)+colorEnd)
                            elif (digCsrEn == 2 or digCsrEn == 4):#MV, DIFF MV
                                if verbose > 0:
                                    if (count == 0 and isDiff == False):#MV
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MV      ", "    VDATA     " if verbose else "", "    IDATA     " if verbose else "", "   MV Range   ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------" if verbose else "", "--------------" if verbose else "", "--------------", "--------"))
                                    elif (count == 0 and isDiff == True):#DIFF MV
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:14} {:15} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "   Diff MV    ", "  Diff VDATA  " if verbose else "", "    VDATA     " if verbose else "", "    IDATA     " if verbose else "", "   MV Range   ", " Diff MV Range ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:14} {:15} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------" if verbose else "", "--------------" if verbose else "", "--------------" if verbose else "", "--------------", "---------------", "--------"))
                                    if (isDiff == True):#DIFF MV
                                        print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^14} {:^14} {:^14} {:^15} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, mvStr, viAdcMvdStr if verbose else "", viAdcVStr if verbose else "", viAdcIStr if verbose else "", mvRangeStr, diffMvRangeStr, gateStr)+colorEnd)
                                    else:#MV
                                        print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^14} {:^14} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, mvStr, viAdcVStr if verbose else "", viAdcIStr if verbose else "", mvRangeStr, gateStr)+colorEnd)
                                else:
                                    if (count == 0 and isDiff == False):#MV
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MV      ", "   MV Range   ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:8}".format( "", "", "-------", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------"))
                                    elif (count == 0 and isDiff == True):#DIFF MV
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:15} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "   Diff MV    ", "   MV Range   ", " Diff MV Range ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:15} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "---------------", "--------"))
                                    if (isDiff == True):#DIFF MV
                                        print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^15} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, mvStr, mvRangeStr, diffMvRangeStr, gateStr)+colorEnd)
                                    else:#MV
                                        print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, mvStr, mvRangeStr, gateStr)+colorEnd)
                            elif (digCsrEn == 3):#MV,MI
                                if verbose > 0:
                                    if (count == 0):
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:14} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MI      ", "      MV      ", "    VDATA     " if verbose else "", "    IDATA     " if verbose else "", "   MV Range   ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:14} {:14} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------------" if verbose else "", "--------------" if verbose else "", "--------------", "--------"))
                                    print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^14} {:^14} {:^14} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, miStr, mvStr, viAdcVStr if verbose else "", viAdcIStr if verbose else "", mvRangeStr, gateStr)+colorEnd)
                                else:
                                    if (count == 0):
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:8}".format( "", "", "Gang", "FMode", "IRange", "FV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "      MI      ", "      MV      ", "   MV Range   ", "  Gate  "))
                                        print ("{:3} {:1} {:4} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14} {:8}".format( "", "", "----", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------------", "--------"))
                                    print ("{:4} {:^1} {:^4} {:^5} {:^6} {:^8} {:^14} {:^15} {:^15} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^14} {:^8}".format(color+ipin.name, "", gang, "FV" if mode else "FI", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, miStr, mvStr, mvRangeStr, gateStr)+colorEnd)
                            count += 1
                            completedPin2.append(pinString)
                completedSlot2.append(slot)
        print

    @staticmethod
    def dispatch(params):
        params['args'].remove("setup")
        for opt in params['options']:
            params['args'].append(opt)
            if '--display' in opt:
                params['args'].append("display")
        printHelp = True
        for funcName in params['args']:
            if funcName[0] == '_' or funcName[0] == '-':
                continue
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in Vi100SETUP.__dict__:
                    print ("%s" %(Vi100SETUP.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in Vi100SETUP.__dict__:
                result = Vi100SETUP.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(Vi100SETUP.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown setup command: %s" % (funcName))
        if printHelp is True:
            Vi100SETUP.help(params)


registry['commands']['setup'] = Vi100SETUP.dispatch, "Displays setup information"
registry['help']['commands']['setup'] = Vi100SETUP.setup.__doc__


