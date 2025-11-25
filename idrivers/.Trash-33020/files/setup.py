#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
#from .dumperutil import findpath, uniqueslots

class HCVISETUP:

    

    @staticmethod
    def get_fv_range_info():
        
        return {
            1: ("2.5 V",  2.56  * 2  / HCVIVIC.CH_FDAC_F_DATA ,2.56),
            2: ("5 V"  ,  5.2   * 2  / HCVIVIC.CH_FDAC_F_DATA ,5.2),
            3: ("10 V" , 10.502 * 2  / HCVIVIC.CH_FDAC_F_DATA ,10.502),
            4: ("25 V" , 25.60  * 2  / HCVIVIC.CH_FDAC_F_DATA ,25.60),
            5: ("60 V" , 61.44  * 2  / HCVIVIC.CH_FDAC_F_DATA ,61.44)
        }
    @staticmethod
    def get_ci_range_info():
        
        return {
            1: ("5 uA"   ,  6.5283e-6 / HCVIVIC.CH_CDAC_C_DATA ),
            2: ("50 uA"  ,  65.284e-6 / HCVIVIC.CH_CDAC_C_DATA ),
            3: ("500 uA" ,  652.89e-6 / HCVIVIC.CH_CDAC_C_DATA ),
            4: ("5 mA"   ,  6.5348e-3 / HCVIVIC.CH_CDAC_C_DATA ),
            5: ("50 mA"  ,  65.936e-3 / HCVIVIC.CH_CDAC_C_DATA ),
            6: ("500 mA" ,  659.36e-3 / HCVIVIC.CH_CDAC_C_DATA ),
            7: ("5 A"    ,  6.5935744 / HCVIVIC.CH_CDAC_C_DATA ),
            8: ("30 A"   ,  39.482481 / HCVIVIC.CH_CDAC_C_DATA )
        }
    
    @staticmethod
    def get_cv_range_info(): return{1: ("60 V",  77.115176 / HCVIVIC.CH_CDAC_C_DATA )}

    @staticmethod
    def get_fi_range_info():
        
        return {
            1: ("5 uA"   ,  5.63040e-6 * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 5.63040e-6),
            2: ("50 uA"  ,  56.3092e-6 * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 56.3092e-6),
            3: ("500 uA" ,  563.645e-6 * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 563.645e-6),
            4: ("5 mA"   ,  5.69236e-3 * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 5.69236e-3),
            5: ("50 mA"  ,  56.8779e-3 * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 56.8779e-3),
            6: ("500 mA" ,  569.287e-3 * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 569.287e-3),
            7: ("5 A"    ,  5.69287    * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 5.69287),
            8: ("30 A"   ,  34.1572    * 2.0 / HCVIVIC.CH_FDAC_F_DATA, 34.1572)
        }

    def d2uFDAC(voltage,fullLsb):
        CH_FDAC_F_DATA_ZERO=0x8000
        halfLSB = fullLsb / 2.0
        val = (voltage + halfLSB) / fullLsb
        return int(val + CH_FDAC_F_DATA_ZERO)

    @staticmethod
    def setup(params):
        '''
        Provides setup information for HCVI.
        'display' command shows VIC_STAT reading and setup of HCVI.

        HCVI Dumper supports showing DBG_POWER_CHK, DBG_QUIESCENT, and VI_ADC_DATA state by using verbose mode.
        Verbose Options:
          -v  Displays contents of VI_ADC_DATA (uncalibrated live reading of the ADC, displayed as "VDATA" and "IDATA")
          -vv Displays the DBG_POWER_CHK and DBG_QUIESCENT content

        ex:
            HCVI setup display -slot=7 -all -v
        '''
        HCVISETUP.help()
        return True
    
    @staticmethod
    def help(params = None):
        print (HCVISETUP.setup.__doc__)
        print (HCVISETUP.fv.__doc__)
        print (HCVISETUP.fcurrent.__doc__)
        print (HCVISETUP.bw.__doc__)
        print (HCVISETUP.posrail.__doc__)
        print (HCVISETUP.negrail.__doc__)
        print (HCVISETUP.lbpresent.__doc__)
        print (HCVISETUP.iclampL.__doc__)
        print (HCVISETUP.iclampH.__doc__)
        print (HCVISETUP.vclampL.__doc__)
        print (HCVISETUP.vclampH.__doc__)
        print (HCVISETUP.mv.__doc__)
        print (HCVISETUP.mi.__doc__)
        print (HCVISETUP.gate.__doc__)
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            HCVISETUP._listCommands(verbose)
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

        def to_engineering_notation(value, unit, sig_figs=3):

         import math
     
      
     
         if value == 0:
     
             return f"0 {unit}"


         # SI prefixes for engineering notation

         prefixes = {

             -24: 'y', -21: 'z', -18: 'a', -15: 'f', -12: 'p', -9: 'n',
     
             -6: 'u', -3: 'm', 0: '', 3: 'k', 6: 'M', 9: 'G', 12: 'T',
     
             15: 'P', 18: 'E', 21: 'Z', 24: 'Y'
         }

         exponent = int(math.floor(math.log10(abs(value)) // 3 * 3))
 
         exponent = max(min(exponent, 24), -24)
     
         scaled = value / (10 ** exponent)
     
         prefix = prefixes.get(exponent, '')
     
     
     
         # Format with significant figures
     
         fmt = f"{{:.{sig_figs}g}}"
     
         return f"{fmt.format(scaled)} {prefix}{unit}"

        for slot, seg, chan, pin in  params.pins.pinContext:
            reg = getRegister()
            # Get VSTATUS for each segment
            if slot not in completedSlot:
                print 
                print ("{:4} {:3}".format("Slot", slot))
                print
                for islot, iseg, ichan, ipin in  params.pins.pinContext:
                    if (slot == islot):
                        segString = "slot" + str(islot) + "_" + str(iseg)
                        #print("%s" % segString)
                        if segString not in completedSeg:
                            if (displayCount1 == 0):
                                print ("{:<16} {:1} {:^10} {:^14} {:^14} {:^14} {:^14} {:^14}".format("STAT",             "|", "LB_PRESENT", "LB_PRESENT_ERR","CABLE_CHECK1","CABLE_ERROR1","FAN_CHECK","FAN_ERROR"))
                                print ("{:<16} {:<1} {:<10} {:<14} {:<14} {:<14} {:<14} {:<14}".format("----------------", "|", "----------", "--------------","--------------","--------------","--------------","--------------"))
                            reg.setResource(getResource(ipin))
                            StatRead = reg.read(HCVIVIC.BRD_CSR)
                            lbPresent = (StatRead & HCVIVIC.BRD_CSR_LB_PRESENT) >> HCVIVIC.BRD_CSR_LB_PRESENT_OFFSET
                            lbPresentErr = (StatRead & HCVIVIC.BRD_CSR_LB_PRESENT_ERR) >> HCVIVIC.BRD_CSR_LB_PRESENT_ERR_OFFSET
                            cblCheck = (StatRead & HCVIVIC.BRD_CSR_CABLE_CHECK1) >> HCVIVIC.BRD_CSR_CABLE_CHECK1_OFFSET
                            cblError = (StatRead & HCVIVIC.BRD_CSR_CABLE_ERR1) >> HCVIVIC.BRD_CSR_CABLE_ERR1_OFFSET
                            fanCheck = (StatRead & HCVIVIC.BRD_CSR_PS_IRQ_CHECK) >> HCVIVIC.BRD_CSR_PS_IRQ_CHECK_OFFSET
                            fanError = (StatRead & HCVIVIC.BRD_CSR_PS_IRQ_ERR) >> HCVIVIC.BRD_CSR_PS_IRQ_ERR_OFFSET

                            print ("{:3} {:<1} {:<10} {:^1} {:^10} {:^14} {:^14} {:^14} {:^14} {:^14}".format("Seg", iseg, hex(StatRead), "|", lbPresent, lbPresentErr, cblCheck, cblError, fanCheck, fanError))
                            displayCount1 += 1
                            completedSeg.append(segString)
                        
                            
                completedSlot.append(slot)

            count = 0
            # Get HCVI setup state
            if slot not in completedSlot2:
                print
                #print ("{:3} {:1} {:5} {:6} {:8} {:14 {:}15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14}".format( "", "", "FMode", "IRange", "FV Range", "Force         ", "ClampL      ", "ClampH      ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", "MMode   ", "MI            ", "MV            ", "MV Range      "))
                #print ("{:3} {:1} {:5} {:6} {:8} {:14} {:15} {:15} {:9} {:9} {:9} {:8} {:8} {:8} {:14} {:14} {:14}".format( "", "", "-----", "------", "--------", "--------------", "------------", "------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------------"))
                for islot, iseg, ichan, ipin in  params.pins.pinContext:
                    if (slot == islot):
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin2:
                            reg.setResource(getResource(ipin))
                            chCsrRead = reg.read(HCVIVIC.CH_FMODE)
                            mode = (chCsrRead & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET
                            irange = (chCsrRead & HCVIVIC.CH_FMODE_I_RANGE) >> HCVIVIC.CH_FMODE_I_RANGE_OFFSET
                            irangeStr = "N/A"
                            icLSB = 0
                            fiLSB = 0
                            fifullScale = 0
                            # if (irange == 0):
                            #     irangeStr = "500 nA"
                            #     miLsb = HCVI.DIG_MI_DATA_DATA_LSB_arr[irange]
                                
                            if (irange == 0):
                                irangeStr = "5 uA"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[1][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[1][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[1][2]
                            elif (irange == 1):
                                irangeStr = "50 uA"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[2][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[2][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[2][2]
                            elif (irange == 2):
                                irangeStr = "500 uA"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[3][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[3][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[3][2]
                            elif (irange == 3):
                                irangeStr = "5 mA"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[4][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[4][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[4][2]
                            elif (irange == 4):
                                irangeStr = "50 mA"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[5][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[5][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[5][2]
                            elif (irange == 5):
                                irangeStr = "500 mA"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[6][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[6][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[6][2]
                            elif (irange == 6):
                                irangeStr = "5 A"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[7][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[7][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[7][2]
                            elif (irange == 7):
                                irangeStr = "30 A"
                                miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]
                                icLSB = HCVISETUP.get_ci_range_info()[8][1]
                                fiLSB = HCVISETUP.get_fi_range_info()[8][1]
                                fifullScale = HCVISETUP.get_fi_range_info()[8][2]

                            fvrange = (chCsrRead & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET
                            fvrangeStr = "N/A"
                            fvfullScale=0
                            fvLsb = 0
                            if (fvrange == 1):
                                fvrangeStr = "2.5 V"
                                fvLsb = HCVISETUP.get_fv_range_info()[1][1]
                                fvfullScale = HCVISETUP.get_fv_range_info()[1][2]
                            elif (fvrange == 2):
                                fvrangeStr = "5 V"
                                fvLsb = HCVISETUP.get_fv_range_info()[2][1]
                                fvfullScale = HCVISETUP.get_fv_range_info()[2][2]
                            elif (fvrange == 3):
                                fvrangeStr = "10 V"
                                fvLsb = HCVISETUP.get_fv_range_info()[3][1]
                                fvfullScale = HCVISETUP.get_fv_range_info()[3][2]
                            elif (fvrange == 4):
                                fvrangeStr = "25 V"
                                fvLsb = HCVISETUP.get_fv_range_info()[4][1]
                                fvfullScale = HCVISETUP.get_fv_range_info()[4][2]
                            elif (fvrange == 5):
                                fvrangeStr = "60 V"
                                fvLsb = HCVISETUP.get_fv_range_info()[5][1]
                                fvfullScale = HCVISETUP.get_fv_range_info()[5][2]

                            force = "N/A"
                            forceRef = 0
                            verbose = params['verbose']
                            decimal_places = 10 if verbose > 0 else 4
                            if (((chCsrRead & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET)==6):
                                fiDACRead = reg.read(HCVIVIC.CH_FDAC)
                                forceRef = fiDACRead * fiLSB-fifullScale
                                force = to_engineering_notation(forceRef, "A", decimal_places)
                            else:
                                fvDACRead = reg.read(HCVIVIC.CH_FDAC)
                                forceRef = fvDACRead * fvLsb-fvfullScale
                                force = to_engineering_notation(forceRef, "V", decimal_places)

                            clampl = "N/A"
                            clamph = "N/A"
                            vcLSB=HCVISETUP.get_cv_range_info()[1][1]
                            if (mode==6):
                                reg.write(HCVIVIC.CH_CSR2,0xC0)
                                vclHiRead = (reg.read(HCVIVIC.CH_CDAC) & HCVIVIC.CH_CDAC_C_DATA )
                                reg.write(HCVIVIC.CH_CSR2,0x80)
                                vclLoRead = (reg.read(HCVIVIC.CH_CDAC) & HCVIVIC.CH_CDAC_C_DATA )
                                vclHi = vclHiRead * vcLSB
                                vclLo = (vclLoRead * vcLSB)*(-1)
                                clampl = to_engineering_notation(vclLo, "V", decimal_places)
                                clamph = to_engineering_notation(vclHi, "V", decimal_places)

                            else:
                                reg.write(HCVIVIC.CH_CSR2,0xC0)
                                iclHiRead =  (reg.read(HCVIVIC.CH_CDAC) & HCVIVIC.CH_CDAC_C_DATA )
                                reg.write(HCVIVIC.CH_CSR2,0x80)
                                iclLoRead = (reg.read(HCVIVIC.CH_CDAC) & HCVIVIC.CH_CDAC_C_DATA )
                                iclHi = iclHiRead * icLSB
                                iclLo = iclLoRead * icLSB*(-1)
                                clampl = to_engineering_notation(iclLo, "A", decimal_places)
                                clamph = to_engineering_notation(iclHi, "A", decimal_places)
 
                            railPos = "N/A"
                            railData = reg.read(HCVIVIC.RDAC_DATA)
                            railHiRead = (railData & HCVIVIC.RDAC_DATA_POS) >> HCVIVIC.RDAC_DATA_POS_OFFSET
                            railPos = to_engineering_notation(45.9-(railHiRead *37.7/(HCVIVIC.RDAC_DATA_POS+1)), "V", decimal_places)

                            railNeg = "N/A"
                            railLoRead = (railData & HCVIVIC.RDAC_DATA_NEG) >> HCVIVIC.RDAC_DATA_NEG_OFFSET
                            railNeg = to_engineering_notation(-(45.9-(railLoRead *37.7/(HCVIVIC.RDAC_DATA_POS+1))), "V", decimal_places)

                            states = {
                                0: 'split',
                                1: 'Pos',
                                2: 'Neg ',
                                3: 'N/A'
                            }
                            railMode = "N/A"
                            railModeData = reg.read(HCVIVIC.RAIL_MISC)
                            railModeRead = (railModeData & HCVIVIC.RAIL_MISC_RAIL_SW_A) >> HCVIVIC.RAIL_MISC_RAIL_SW_A_OFFSET
                            railMode = states.get(railModeRead,"")

                            digCsrRead = reg.read(HCVIVIC.DIG_CSR)
                            samples = (digCsrRead & HCVIVIC.DIG_CSR_COUNT) >> HCVIVIC.DIG_CSR_COUNT_OFFSET
                            if (samples == 0):
                                samples = 262144
                            
                            average = ((reg.read(HCVIVIC.DIG_AVG) & HCVIVIC.DIG_AVG_COUNT) >> HCVIVIC.DIG_AVG_COUNT_OFFSET) + 1
                            mMode = "N/A"
                           
                            chCsrReadM= reg.read(HCVIVIC.CH_MMODE)
                            mvRangeStr = "N/A"
                            mvRangeRead = (chCsrReadM & HCVIVIC.CH_MMODE_MEAS_GAIN) >> HCVIVIC.CH_MMODE_MEAS_GAIN_OFFSET
                            if (mvRangeRead == 0):
                                mvRangeStr = "60V"
                                mvLsb = 2.2980e-3
                            elif (mvRangeRead == 1):
                                mvRangeStr = "25V"
                                mvLsb = 969.4275e-6
                            elif (mvRangeRead == 2):
                                mvRangeStr = "10V"
                                mvLsb = 381.4697e-6
                            elif (mvRangeRead == 3):
                                mvRangeStr = "5V"
                                mvLsb = 195.6255e-6
                            elif (mvRangeRead == 5):
                                mvRangeStr = "100mV"
                                mvLsb = 3.8147e-6
                            elif (mvRangeRead == 6):
                                mvRangeStr = "1V"
                                mvLsb = 38.1470e-6
                            elif (mvRangeRead == 7):
                                mvRangeStr = "2.5V"
                                mvLsb = 96.9428e-6

                            #VI_ADC_DATA
                            viAdcVStr = "N/A"
                            viAdcIStr = "N/A"
                            viAdcVDataRead = (reg.read(HCVIVIC.VI_ADC_DATA) & HCVIVIC.VI_ADC_DATA_VDATA) >> HCVIVIC.VI_ADC_DATA_VDATA_OFFSET
                            if(viAdcVDataRead & 0x8000):
                                viAdcVData = ((~viAdcVDataRead & 0xffff)+1) * mvLsb * (-1)
                            else:
                                viAdcVData = (viAdcVDataRead & 0xffff) * mvLsb
                            viAdcVStr = to_engineering_notation(viAdcVData,"V",decimal_places)
                            
                            viAdcIDataRead = (reg.read(HCVIVIC.VI_ADC_DATA) & HCVIVIC.VI_ADC_DATA_IDATA) >> HCVIVIC.VI_ADC_DATA_IDATA_OFFSET
                            if(viAdcIDataRead & 0x8000):
                                viAdcIData = ((~viAdcIDataRead & 0xffff)+1) * miLsb * (-1)
                            else:
                                viAdcIData = (viAdcIDataRead & 0xffff) * miLsb
                            viAdcIStr = to_engineering_notation(viAdcIData,"A",decimal_places)
                            
                            dbgChanSeRead = reg.read(HCVIVIC.CH_FMODE)
                            bwrange = (dbgChanSeRead & HCVIVIC.CH_FMODE_BW_MUX) >> HCVIVIC.CH_FMODE_BW_MUX_OFFSET
                            bwrangeStr = "N/A"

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
                            elif ((bwrange == 6) & (mode == 6)):
                                bwrangeStr = "320 kHz"
                            elif ((bwrange == 7) & (mode == 6)):
                                bwrangeStr = "640 kHz"
                            elif ((bwrange == 6) & (mode == 1)):
                                bwrangeStr = "fv no sup 320 kHz"
                            elif ((bwrange == 7) & (mode == 1)):
                                bwrangeStr = "fv no sup 640 kHz"
                                
                            gateST = reg.read(HCVIVIC.GATE_ON)
                            gate = (gateST & HCVIVIC.GATE_ON_GATE_ON) >> HCVIVIC.GATE_ON_GATE_ON_OFFSET
                            gateMode = reg.read(HCVIVIC.CH_GATE_OFF)
                            gateModeSt= (gateMode & HCVIVIC.CH_GATE_OFF_G_OFF_MODE) >> HCVIVIC.CH_GATE_OFF_G_OFF_MODE_OFFSET
                            gateStr = "N/A"
                            if ((gate == 0) & (gateModeSt == 0)):
                                gateStr = "OFF_LOZ"
                            elif ((gate == 0) & (gateModeSt == 1)):
                                gateStr = "OFF_HIZ"
                            elif (gate == 1):
                                gateStr = "ON"
                            reg.read(HCVIVIC.CH_CSR1)
                            negClampErr =0
                            posClampErr =0
                            clmErrReg = (reg.read(HCVIVIC.CH_CSR1) & HCVIVIC.CH_CSR1_CLAMP_ERR) >> HCVIVIC.CH_CSR1_CLAMP_ERR_OFFSET
                            if (clmErrReg == 1):
                                posClampErr = 1
                            elif (clmErrReg == 2):
                                negClampErr = 1

                            colorOdd = '\033[91m'
                            colorEnd = '\033[0m'
                            if ((count % 2) == 1):
                                color = colorOdd
                            else:
                                color = colorEnd

                            #if (digCsrEn == 0 or digCsrEn == 1):#MI
                            if verbose>0:
                                if (count == 0):
                                    print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^15} {:^15} {:^15} {:^9} {:^15} {:^15} {:^9} {:^8} {:^8} {:^15} {:^15} {:^8} {:^9} {:^9}".format( "", "", "FMode", "IRange", "FV Range", "MV Range","Force", "ClampL", "ClampH", "Bandwidth", "Pos Rail", "Neg Rail", "Rail Mode", "Samples ", "Averages",  "    VDATA     ", "    IDATA     ", "Gate","PosCl_Err", "NegCl_Err"))
                                    print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^15} {:^15} {:^15} {:^9} {:^15} {:^15} {:^9} {:^8} {:^8} {:^15} {:^15} {:^8} {:^9} {:^9}".format( "", "", "-----", "------", "--------", "--------", "---------------", "---------------", "---------------", "---------", "--------------", "--------------", "---------", "--------", "--------",  "---------------", "---------------",  "-------","---------","---------"))
                                print ("{:^4} {:^1} {:^5} {:^6} {:^8} {:^8} {:^15} {:^15} {:^15} {:^9} {:^15} {:^15} {:^9} {:^8} {:^8} {:^15} {:^15} {:^8} {:^9} {:^9}".format(color+ipin.name, "", "FV" if 1 <= mode <= 5 else "FI" if mode == 6 else "N/A", irangeStr, fvrangeStr, mvRangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, railMode, samples, average, viAdcVStr, viAdcIStr, gateStr, posClampErr, negClampErr)+colorEnd)
                            else:
                                 if (count == 0):
                                     print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^10} {:^10} {:^10} {:^9} {:^9} {:^9} {:^8} {:^8} {:^6} {:^6} {:^8} {:^9} {:^9} {:^9}".format( "", "", "FMode", "IRange", "FV Range", "MV Range","Force", "ClampL", "ClampH", "Bandwidth", "PosRail", "NegRail", "Rail Mode", "Samples ", "Averages", " VDATA", "  IDATA", "Gate","PosCl_Err", "NegCl_Err"))
                                     print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^10} {:^10} {:^10} {:^9} {:^9} {:^9} {:^8} {:^8} {:^6} {:^6} {:^8} {:^9} {:^9} {:^9}".format( "", "", "-----", "------", "--------", "--------","------","-------","-------","---------", "---------", "---------", "---------", "--------", "--------", "-------", "------","--------","---------","---------"))
                                 print ("{:^4} {:^1} {:^5} {:^6} {:^8} {:^8} {:^10} {:^10} {:^10} {:^9} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^8} {:^8} {:^9} {:^9}".format(color+ipin.name, "", "FV" if 1 <= mode <= 5 else "FI" if mode == 6 else "N/A", irangeStr, fvrangeStr, mvRangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, railMode, samples, average, viAdcVStr, viAdcIStr, gateStr, posClampErr, negClampErr)+colorEnd)

                            # elif (digCsrEn == 2 or digCsrEn == 4):#MV, DIFF MV
                                
                            #     if (count == 0 and isDiff == False):#MV
                            #         print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^14} {:^14} {:^14} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^7} {:^9} {:^9}".format( "", "", "FMode", "IRange", "FV Range", "MV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "    VDATA     ", "    IDATA     ",  "  Gate  ", "PosCl_Err", "NegCl_Err"))
                            #         print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^14} {:^14} {:^14} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^7} {:^9} {:^9}".format( "", "", "-----", "------", "--------", "--------", "--------------", "--------------", "--------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------", "---------","---------"))
                            #     print ("{:^4} {:^1} {:^5} {:^6} {:^8} {:^8} {:^14} {:^14} {:^14} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^7} {:^9} {:^9}".format(color+ipin.name, "", "FV" if 1 <= mode <= 5 else "FI" if mode == 6 else "Invalid", irangeStr, fvrangeStr, mvRangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, viAdcVStr, viAdcIStr, gateStr, posClampErr, negClampErr)+colorEnd)
                               
                            # elif (digCsrEn == 3):#MV,MI
                                
                            #     if (count == 0):
                            #         print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^14} {:^14} {:^14} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^7} {:^9} {:^9}".format( "", "", "FMode", "IRange", "FV Range", "MV Range", "    Force     ", "   ClampL   ", "   ClampH   ", "Bandwidth", "Rail (+V)", "Rail (-V)", "Samples ", "Averages", " MMode  ", "    VDATA     ", "    IDATA     ",  "  Gate  ", "PosCl_Err","NegCl_Err"))
                            #         print ("{:^3} {:^1} {:^5} {:^6} {:^8} {:^8} {:^14} {:^14} {:^14} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^7} {:^9} {:^9}".format( "", "", "-----", "------", "--------", "--------", "--------------", "--------------", "--------------", "---------", "---------", "---------", "--------", "--------", "--------", "--------------", "--------------", "--------", "---------","---------"))
                            #     print ("{:^4} {:^1} {:^5} {:^6} {:^8} {:^8} {:^14} {:^14} {:^14} {:^9} {:^9} {:^9} {:^8} {:^8} {:^8} {:^14} {:^14} {:^7} {:^9} {:^9}".format(color+ipin.name, "", "FV" if 1 <= mode <= 5 else "FI" if mode == 6 else "Invalid", irangeStr, fvrangeStr, force, clampl, clamph, bwrangeStr, railPos, railNeg, samples, average, mMode, miStr, mvStr, viAdcVStr, viAdcIStr, mvRangeStr, gateStr, posClampErr, negClampErr)+colorEnd)
                                
                            count += 1
                            completedPin2.append(pinString)
                completedSlot2.append(slot)
        print
    
    @staticmethod
    def fv(params):
        '''
        
        -fv
        Set a specific force voltage for HCVI pins.

        Usage: 
            hcvi setup --fv=<voltage> [--pins=pin] [--slots=slot]

        Parameters:
            voltage: Value in volts to force (-60V to +60V)

        Notes:
            Automatically selects the appropriate voltage range for the requested voltage.
            Range selection: 2.5V, 5V, 10V, 25V, or 60V based on the absolute voltage value.

        Examples:
            hcvi setup --fv=3.3 --pins=v1a  # Force 3.3V (selects 5V range)
            hcvi setup --fv=-5.0 --pins=v2a # Force -5.0V (selects 10V range)
        '''
        # Check if the parameter exists and is not empty
        if 'fv' not in params or params['fv'] == '':
            print("Error: Force voltage (--fv) must be specified")
            return False

        try:
            voltage = float(params['fv'])
        except ValueError:
            print("Error: Force voltage must be a number")
            return False

        # Check voltage is within absolute maximum range
        if abs(voltage) > 60:
            print(f"Error: Requested voltage {voltage}V exceeds maximum range of ±60V")
            return False

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Determine appropriate voltage range based on requested voltage
                            abs_voltage = abs(voltage)

                            if abs_voltage <= 2.5:
                                best_fmode = 1  # 2.5V range
                            elif abs_voltage <= 5:
                                best_fmode = 2  # 5V range
                            elif abs_voltage <= 10:
                                best_fmode = 3  # 10V range
                            elif abs_voltage <= 25:
                                best_fmode = 4  # 25V range
                            else:  # abs_voltage <= 60
                                best_fmode = 5  # 60V range

                            # Read current FMODE register
                            current_fmode = reg.read(HCVIVIC.CH_FMODE)
                            current_mode = (current_fmode & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET

                            # If pin is in current mode or wrong voltage range, set to appropriate voltage range
                            if current_mode < 1 or current_mode > 5 or current_mode != best_fmode:
                                # Set appropriate voltage force mode
                                new_fmode = current_fmode & ~HCVIVIC.CH_FMODE_F_RANGE
                                new_fmode |= (best_fmode << HCVIVIC.CH_FMODE_F_RANGE_OFFSET) & HCVIVIC.CH_FMODE_F_RANGE
                                new_fmode |= HCVIVIC.CH_FMODE_F_RANGE_WE  # Enable force mode change

                                # Write the updated register value
                                reg.write(HCVIVIC.CH_FMODE, new_fmode)

                                print(f"Changed {ipin.name} to force mode {best_fmode} ({HCVISETUP.get_fv_range_info()[best_fmode][0]})")

                            # Get LSB for the selected voltage range
                            fvLsb = HCVISETUP.get_fv_range_info()[best_fmode][1]

                            # Write the voltage to the force DAC register
                            reg.write(HCVIVIC.CH_FDAC, HCVIVIC.CH_FDAC_F_DATA & HCVISETUP.d2uFDAC(voltage, fvLsb))

                            # Print confirmation
                            mode_names = {1: "2.5V", 2: "5V", 3: "10V", 4: "25V", 5: "60V"}
                            print(f"Set {ipin.name} to {voltage}V in {mode_names.get(best_fmode, 'Unknown')} range")

                            completedPin.append(pinString)
                    completedSlot.append(slot)

        return True
        
    @staticmethod
    def fcurrent(params):
        '''
        
        -fcurrent
        Set a specific force current for HCVI pins.

        Usage: 
            hcvi setup --fcurrent=<current> [--pins=pin] [--slots=slot]

        Parameters:
            current: Value in amps to force (5uA to 30A depending on range)
                     Use scientific notation for small values (e.g., 1e-6 for 1uA)

        Examples:
            hcvi setup --fcurrent=0.001 --pins=v1a        # Force 1mA
            hcvi setup --fcurrent=1e-6 --pins=v2a         # Force 1uA
            hcvi setup --fcurrent=5 --pins=v1a,v2a        # Force 5A on multiple pins
        '''
        # Check if the parameter exists and is not empty
        if 'fcurrent' not in params or params['fcurrent'] == '':
            print("Error: Force current (--fcurrent) must be specified")
            return False

        try:
            current = float(params['fcurrent'])
            if current < 0:
                print("Warning: Negative current not supported, using absolute value")
                current = abs(current)
            if current > 30.0:
                print("Error: Maximum current is 30A")
                return False
        except ValueError:
            print("Error: Force current must be a number")
            return False

        # Determine the appropriate current range
        irange = 0  # Default to 5uA range

        if current <= 5e-6:
            irange = 0  # 5uA range
        elif current <= 50e-6:
            irange = 1  # 50uA range
        elif current <= 500e-6:
            irange = 2  # 500uA range
        elif current <= 5e-3:
            irange = 3  # 5mA range
        elif current <= 50e-3:
            irange = 4  # 50mA range
        elif current <= 500e-3:
            irange = 5  # 500mA range
        elif current <= 5.0:
            irange = 6  # 5A range
        else:  # current <= 30.0
            irange = 7  # 30A range

        # Define current range parameters
        irange_info = {
            0: {"name": "5uA", "fullScale": 5.63040e-6, "lsb": 5.63040e-6 * 2.0 / 0xFFFF},
            1: {"name": "50uA", "fullScale": 56.3092e-6, "lsb": 56.3092e-6 * 2.0 / 0xFFFF},
            2: {"name": "500uA", "fullScale": 563.645e-6, "lsb": 563.645e-6 * 2.0 / 0xFFFF},
            3: {"name": "5mA", "fullScale": 5.69236e-3, "lsb": 5.69236e-3 * 2.0 / 0xFFFF},
            4: {"name": "50mA", "fullScale": 56.8779e-3, "lsb": 56.8779e-3 * 2.0 / 0xFFFF},
            5: {"name": "500mA", "fullScale": 569.287e-3, "lsb": 569.287e-3 * 2.0 / 0xFFFF},
            6: {"name": "5A", "fullScale": 5.69287, "lsb": 5.69287 * 2.0 / 0xFFFF},
            7: {"name": "30A", "fullScale": 34.1572, "lsb": 34.1572 * 2.0 / 0xFFFF}
        }

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Set force mode to 6 (current mode) with the selected current range
                            fmode_reg_val = (
                                HCVIVIC.CH_FMODE_F_RANGE_WE | 
                                (HCVIVIC.CH_FMODE_F_RANGE & (6 << HCVIVIC.CH_FMODE_F_RANGE_OFFSET)) | 
                                HCVIVIC.CH_FMODE_I_RANGE_WE | 
                                (HCVIVIC.CH_FMODE_I_RANGE & (irange << HCVIVIC.CH_FMODE_I_RANGE_OFFSET))
                            )
                            reg.write(HCVIVIC.CH_FMODE, fmode_reg_val)

                            # Calculate DAC value for the current
                            CH_FDAC_F_DATA_ZERO = 0x8000  # 32768 in decimal
                            fullLsb = irange_info[irange]["lsb"]
                            halfLsb = fullLsb / 2.0

                            # Using a simplified d2uFDAC calculation
                            # In a real implementation, you'd use calibration coefficients
                            val = current
                            dac_val = int((val + halfLsb) / fullLsb + CH_FDAC_F_DATA_ZERO)

                            # Clamp to valid range
                            if dac_val < 0:
                                dac_val = 0
                            elif dac_val > 0xFFFF:
                                dac_val = 0xFFFF

                            # Write the current to the force DAC register
                            reg.write(HCVIVIC.CH_FDAC, dac_val)

                            # Print confirmation
                            print(f"Set {ipin.name} to {current}A in {irange_info[irange]['name']} range (FI mode)")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True   
    
    @staticmethod
    def bw(params):
        '''
        
        -bw
        Set the measurement bandwidth for HCVI pins.

        Usage: 
            hcvi setup --bw=<bandwidth> [--pins=pin] [--slots=slot]

        Bandwidth options:
            0: 5 kHz
            1: 10 kHz
            2: 20 kHz
            3: 40 kHz
            4: 80 kHz
            5: 160 kHz
            6: 320 kHz (only fully supported in FI mode)
            7: 640 kHz (only fully supported in FI mode)

        You can also use frequency values, e.g.:
            hcvi setup --bw=10kHz --pins=v1a
            hcvi setup --bw=160000 --pins=v1a
            hcvi setup --bw=320khz --pins=v1a

        Examples:
            hcvi setup --bw=3 --pins=v1a         # Set 40kHz bandwidth
            hcvi setup --bw=5 --pins=v2a,v3a     # Set 160kHz bandwidth on multiple pins
            hcvi setup --bw=10kHz --pins=v1a     # Set 10kHz bandwidth
        '''
        # Accept both index and frequency string
        bw_map = {
            0: 5000,
            1: 10000,
            2: 20000,
            3: 40000,
            4: 80000,
            5: 160000,
            6: 320000,
            7: 640000
        }
        freq_to_idx = {v: k for k, v in bw_map.items()}

        if 'bw' not in params or params['bw'] == '':
            print("Error: Bandwidth (--bw) must be specified")
            return False

        bw_setting = None
        bw_input = str(params['bw']).lower().replace(' ', '')

        # Try to parse as integer index
        try:
            idx = int(bw_input)
            if idx in bw_map:
                bw_setting = idx
        except ValueError:
            pass

        # Try to parse as frequency string
        if bw_setting is None:
            bw_input_clean = bw_input.replace('khz', '000').replace('k', '000').replace('hz', '')
            try:
                freq = int(bw_input_clean)
                if freq in freq_to_idx:
                    bw_setting = freq_to_idx[freq]
                else:
                    closest = min(bw_map.values(), key=lambda x: abs(x - freq))
                    bw_setting = freq_to_idx[closest]
                    print(f"Requested {freq}Hz, using closest supported bandwidth: {closest}Hz")
            except ValueError:
                print("Error: Bandwidth must be an index (0-7) or frequency (e.g., 10kHz, 160000)")
                return False

        # Check for valid bandwidth and mode
        if bw_setting is None or bw_setting not in bw_map:
            print("Error: Invalid bandwidth selection.")
            return False
        if bw_setting in [6, 7]:
            print("Note: 320kHz and 640kHz bandwidths are only fully supported in FI mode.")

        completedPin = []
        completedSlot = []

        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            current_fmode = reg.read(HCVIVIC.CH_FMODE)
                            mode = (current_fmode & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET

                            # Check mode compatibility for high bandwidths
                            if bw_setting in [6, 7] and mode != 6:
                                print(f"Warning: {ipin.name} is not in FI mode. {bw_map[bw_setting]//1000}kHz bandwidth may not be fully supported.")

                            new_fmode = current_fmode & ~HCVIVIC.CH_FMODE_BW_MUX
                            new_fmode |= (bw_setting << HCVIVIC.CH_FMODE_BW_MUX_OFFSET) & HCVIVIC.CH_FMODE_BW_MUX
                            new_fmode |= HCVIVIC.CH_FMODE_BW_MUX_WE

                            reg.write(HCVIVIC.CH_FMODE, new_fmode)

                            bw_str = f"{bw_map[bw_setting]//1000} kHz"
                            mode_type = "FV" if 1 <= mode <= 5 else "FI" if mode == 6 else "Unknown"
                            print(f"Set {ipin.name} to bandwidth {bw_setting} ({bw_str}) in {mode_type} mode")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True
    
    @staticmethod
    def posrail(params):
        '''
        
        -posrail
        Set the positive rail voltage for HCVI pins.

        Usage: 
            hcvi setup --posrail=<voltage> [--pins=pin] [--slots=slot]

        Parameters:
            voltage: Positive rail voltage in volts (8.2V to 45.9V)

        Examples:
            hcvi setup --posrail=12 --pins=v1a      # Set positive rail to 12V
            hcvi setup --posrail=30 --pins=v2a,v3a  # Set positive rail to 30V
        '''
        # Check if the parameter exists and is not empty
        if 'posrail' not in params or params['posrail'] == '':
            print("Error: Positive rail voltage (--posrail) must be specified")
            return False

        try:
            voltage = float(params['posrail'])
            if voltage < 8.2 or voltage > 45.9:
                print(f"Error: Positive rail voltage must be between 8.2V and 45.9V")
                return False
        except ValueError:
            print("Error: Positive rail voltage must be a number")
            return False

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if (slot == islot):
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Read current RDAC_DATA register to preserve negative rail setting
                            current_rdac = reg.read(HCVIVIC.RDAC_DATA)

                            # Calculate the register value for the desired voltage
                            # Formula derived from display function: voltage = 45.9 - (railHiRead * 37.7 / (RDAC_DATA_POS+1))
                            # So: railHiRead = (45.9 - voltage) * (RDAC_DATA_POS+1) / 37.7
                            rail_value = int((45.9 - voltage) * (HCVIVIC.RDAC_DATA_POS+1) / 37.7)

                            # Ensure value is within valid range
                            rail_value = max(0, min(rail_value, HCVIVIC.RDAC_DATA_POS))

                            # Clear positive rail bits and set new value while preserving negative rail
                            new_rdac = (current_rdac & ~HCVIVIC.RDAC_DATA_POS) | ((rail_value << HCVIVIC.RDAC_DATA_POS_OFFSET) & HCVIVIC.RDAC_DATA_POS)
                            new_rdac |= HCVIVIC.RDAC_DATA_POS_WE  # Enable positive rail change

                            # Write the updated register value
                            reg.write(HCVIVIC.RDAC_DATA, new_rdac)

                            # Calculate actual voltage set (due to register value rounding)
                            actual_voltage = 45.9 - (rail_value * 37.7 / (HCVIVIC.RDAC_DATA_POS+1))

                            # Print confirmation message
                            print(f"Set {ipin.name} positive rail to {actual_voltage:.2f}V (requested {voltage:.2f}V)")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True

    @staticmethod
    def negrail(params):
        '''

        -negrail
        Set the negative rail voltage for HCVI pins.

        Usage: 
            hcvi setup --negrail=<voltage> [--pins=pin] [--slots=slot]

        Parameters:
            voltage: Negative rail voltage in volts (8.2V to 45.9V)
            Note: Enter the absolute value (positive number) for the negative rail

        Examples:
            hcvi setup --negrail=12 --pins=v1a      # Set negative rail to -12V
            hcvi setup --negrail=30 --pins=v2a,v3a  # Set negative rail to -30V
        '''
        # Check if the parameter exists and is not empty
        if 'negrail' not in params or params['negrail'] == '':
            print("Error: Negative rail voltage (--negrail) must be specified")
            return False

        try:
            voltage = float(params['negrail'])
            if voltage < 8.2 or voltage > 45.9:
                print(f"Error: Negative rail voltage must be between 8.2V and 45.9V")
                return False
        except ValueError:
            print("Error: Negative rail voltage must be a number")
            return False

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Read current RDAC_DATA register to preserve positive rail setting
                            current_rdac = reg.read(HCVIVIC.RDAC_DATA)

                            # Calculate the register value for the desired voltage
                            # Formula derived from display function: voltage = 45.9 - (railLoRead * 37.7 / (RDAC_DATA_POS+1))
                            # So: railLoRead = (45.9 - voltage) * (RDAC_DATA_POS+1) / 37.7
                            rail_value = int((45.9 - voltage) * (HCVIVIC.RDAC_DATA_POS+1) / 37.7)

                            # Ensure value is within valid range
                            rail_value = max(0, min(rail_value, HCVIVIC.RDAC_DATA_NEG))

                            # Clear negative rail bits and set new value while preserving positive rail
                            new_rdac = (current_rdac & ~HCVIVIC.RDAC_DATA_NEG) | ((rail_value << HCVIVIC.RDAC_DATA_NEG_OFFSET) & HCVIVIC.RDAC_DATA_NEG)
                            new_rdac |= HCVIVIC.RDAC_DATA_NEG_WE # Enable negative rail change

                            # Write the updated register value
                            reg.write(HCVIVIC.RDAC_DATA, new_rdac)

                            # Calculate actual voltage set (due to register value rounding)
                            actual_voltage = 45.9 - (rail_value * 37.7 / (HCVIVIC.RDAC_DATA_POS+1))

                            # Print confirmation message
                            print(f"Set {ipin.name} negative rail to -{actual_voltage:.2f}V (requested -{voltage:.2f}V)")

                            completedPin.append(pinString)
            completedSlot.append(slot)

        return True
    
    @staticmethod
    def lbpresent(params):
        '''
        
        -lbpresent
        Check if load board is present for HCVI pins.

        Usage: 
            hcvi setup --lbpresent [--pins=pin] [--slots=slot]

        Output:
            1: Load board is present
            0: Load board is not present

        Examples:
            hcvi setup --lbpresent --pins=v1a       # Check if load board is present for v1a
            hcvi setup --lbpresent --slots=7        # Check all pins in slot 7
        '''
        completedSlot = []

        for slot, seg, chan, pin in params.pins.pinContext:
            
            if slot not in completedSlot:
                print(f"\nSlot {slot} Load Board Status:")
                print("{:<12} {:<15} {:<15}".format("Segment", "LB_PRESENT", "LB_PRESENT_ERR"))
                print("{:<12} {:<15} {:<15}".format("--------", "-----------", "---------------"))

                # Track segments we've already reported on
                completedSeg = []

                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if (slot == islot):
                        segString = f"slot{islot}_seg{iseg}"
                        if segString not in completedSeg:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Read the STATUS register
                            StatRead = reg.read(HCVIVIC.STATUS)

                            # Extract load board present bit
                            lbPresent = (StatRead & HCVIVIC.BRD_CSR_LB_PRESENT) >> HCVIVIC.BRD_CSR_LB_PRESENT_OFFSET
                            lbPresentErr = (StatRead & HCVIVIC.BRD_CSR_LB_PRESENT_ERR) >> HCVIVIC.BRD_CSR_LB_PRESENT_ERR_OFFSET

                            # Format and print result
                            status = "Present" if lbPresent else "Not Present"
                            error = "Error" if lbPresentErr else "No Error"

                            print("{:<12} {:<15} {:<15}".format(f"Seg {iseg}", f"{lbPresent} ({status})", f"{lbPresentErr} ({error})"))

                            completedSeg.append(segString)

                completedSlot.append(slot)
        return True

    @staticmethod
    def iclampL(params):
        '''

        -iclampL
        Set the lower current clamp limit for HCVI pins in force voltage mode.

        Usage: 
            hcvi setup --iclampL=<current> [--pins=pin] [--slots=slot]

        Parameters:
            current: Lower current limit in amps (negative value)
                     Use scientific notation for small values (e.g., -1e-6 for -1uA)

        Notes:
            Requires gate to be in ON or OFF_HIZ state.
            In OFF_LOZ state, current clamps are not available.

        Examples:
            hcvi setup --iclampL=-0.001 --pins=v1a  # Set -1mA low current clamp
            hcvi setup --iclampL=-1e-3 --pins=v2a   # Same as above
        '''
        # Check if the parameter exists and is not empty
        if 'iclampL' not in params or params['iclampL'] == '':
            print("Error: Lower current clamp (--iclampL) must be specified")
            return False

        try:
            current = float(params['iclampL'])
            if current >= 0:
                print("Warning: Lower current clamp should be negative, using negative value")
                current = -abs(current)
        except ValueError:
            print("Error: Current clamp must be a number")
            return False

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Check gate state first
                            gateST = reg.read(HCVIVIC.CH_CSR1)
                            gate = (gateST & HCVIVIC.CH_CSR1_GATE_ST) >> HCVIVIC.CH_CSR1_GATE_ST_OFFSET
                            gateMode = reg.read(HCVIVIC.CH_GATE_OFF)
                            gateModeSt = (gateMode & HCVIVIC.CH_GATE_OFF_G_OFF_MODE) >> HCVIVIC.CH_GATE_OFF_G_OFF_MODE_OFFSET

                            # Only allow current clamp if gate is ON or OFF_HIZ
                            if gate == 0 and gateModeSt == 0:  # OFF_LOZ
                                print(f"Error: Cannot set current clamp for {ipin.name} - gate is in OFF_LOZ state. Only voltage clamps are available.")
                                continue
                            
                            # Check if pin is in voltage force mode (1-5)
                            current_fmode = reg.read(HCVIVIC.CH_FMODE)
                            mode = (current_fmode & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET

                            if mode < 1 or mode > 5:
                                print(f"Error: {ipin.name} is not in voltage force mode. Use --fmode=1..5 first.")
                                continue
                            
                            # Get the irange value to determine current LSB
                            irange = (current_fmode & HCVIVIC.CH_FMODE_I_RANGE) >> HCVIVIC.CH_FMODE_I_RANGE_OFFSET
                            icLSB = HCVISETUP.get_ci_range_info()[irange+1][1]  # +1 because the range index starts at 1 in the dict

                            # Calculate DAC value - clamp value is positive for negative current
                            # Negative current clamp is stored as positive value in register
                            clamp_value = int(abs(current) / icLSB)

                            # Select low clamp
                            reg.write(HCVIVIC.CH_CSR2, 0x80)

                            # Write the clamp value
                            reg.write(HCVIVIC.CH_CDAC, clamp_value & HCVIVIC.CH_CDAC_C_DATA)

                            # Print confirmation
                            actual_current = -(clamp_value * icLSB)
                            print(f"Set {ipin.name} lower current clamp to {actual_current:.6g}A")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True

    @staticmethod
    def iclampH(params):
        '''

        -iclampH
        Set the upper current clamp limit for HCVI pins in force voltage mode.

        Usage: 
            hcvi setup --iclampH=<current> [--pins=pin] [--slots=slot]

        Parameters:
            current: Upper current limit in amps (positive value)
                     Use scientific notation for small values (e.g., 1e-6 for 1uA)

        Notes:
            Requires gate to be in ON or OFF_HIZ state.
            In OFF_LOZ state, current clamps are not available.

        Examples:
            hcvi setup --iclampH=0.001 --pins=v1a  # Set 1mA high current clamp
            hcvi setup --iclampH=1e-3 --pins=v2a   # Same as above
        '''
        # Check if the parameter exists and is not empty
        if 'iclampH' not in params or params['iclampH'] == '':
            print("Error: Upper current clamp (--iclampH) must be specified")
            return False

        try:
            current = float(params['iclampH'])
            if current < 0:
                print("Warning: Upper current clamp should be positive, using absolute value")
                current = abs(current)
        except ValueError:
            print("Error: Current clamp must be a number")
            return False

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Check gate state first
                            gateST = reg.read(HCVIVIC.CH_CSR1)
                            gate = (gateST & HCVIVIC.CH_CSR1_GATE_ST) >> HCVIVIC.CH_CSR1_GATE_ST_OFFSET
                            gateMode = reg.read(HCVIVIC.CH_GATE_OFF)
                            gateModeSt = (gateMode & HCVIVIC.CH_GATE_OFF_G_OFF_MODE) >> HCVIVIC.CH_GATE_OFF_G_OFF_MODE_OFFSET

                            # Only allow current clamp if gate is ON or OFF_HIZ
                            if gate == 0 and gateModeSt == 0:  # OFF_LOZ
                                print(f"Error: Cannot set current clamp for {ipin.name} - gate is in OFF_LOZ state. Only voltage clamps are available.")
                                continue
                            
                            # Check if pin is in voltage force mode (1-5)
                            current_fmode = reg.read(HCVIVIC.CH_FMODE)
                            mode = (current_fmode & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET

                            if mode < 1 or mode > 5:
                                print(f"Error: {ipin.name} is not in voltage force mode. Use --fmode=1..5 first.")
                                continue
                            
                            # Get the irange value to determine current LSB
                            irange = (current_fmode & HCVIVIC.CH_FMODE_I_RANGE) >> HCVIVIC.CH_FMODE_I_RANGE_OFFSET
                            icLSB = HCVISETUP.get_ci_range_info()[irange+1][1]  # +1 because the range index starts at 1 in the dict

                            # Calculate DAC value
                            clamp_value = int(current / icLSB)

                            # Select high clamp
                            reg.write(HCVIVIC.CH_CSR2, 0xC0)

                            # Write the clamp value
                            reg.write(HCVIVIC.CH_CDAC, clamp_value & HCVIVIC.CH_CDAC_C_DATA)

                            # Print confirmation
                            actual_current = clamp_value * icLSB
                            print(f"Set {ipin.name} upper current clamp to {actual_current:.6g}A")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True

    @staticmethod
    def vclampL(params):
        '''

        -vclampL
        Set the lower voltage clamp limit for HCVI pins in force current mode.

        Usage: 
            hcvi setup --vclampL=<voltage> [--pins=pin] [--slots=slot]

        Parameters:
            voltage: Lower voltage limit in volts (negative value)

        Notes:
            Requires gate to be in ON or OFF_LOZ state.
            In OFF_HIZ state, voltage clamps are not available.

        Examples:
            hcvi setup --vclampL=-5 --pins=v1a   # Set -5V low voltage clamp
            hcvi setup --vclampL=-10 --pins=v2a  # Set -10V low voltage clamp
        '''
        # Check if the parameter exists and is not empty
        if 'vclampL' not in params or params['vclampL'] == '':
            print("Error: Lower voltage clamp (--vclampL) must be specified")
            return False

        try:
            voltage = float(params['vclampL'])
            if voltage >= 0:
                print("Warning: Lower voltage clamp should be negative, using negative value")
                voltage = -abs(voltage)
        except ValueError:
            print("Error: Voltage clamp must be a number")
            return False

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Check gate state first
                            gateST = reg.read(HCVIVIC.CH_CSR1)
                            gate = (gateST & HCVIVIC.CH_CSR1_GATE_ST) >> HCVIVIC.CH_CSR1_GATE_ST_OFFSET
                            gateMode = reg.read(HCVIVIC.CH_GATE_OFF)
                            gateModeSt = (gateMode & HCVIVIC.CH_GATE_OFF_G_OFF_MODE) >> HCVIVIC.CH_GATE_OFF_G_OFF_MODE_OFFSET

                            # Only allow voltage clamp if gate is ON or OFF_LOZ
                            if gate == 0 and gateModeSt == 1:  # OFF_HIZ
                                print(f"Error: Cannot set voltage clamp for {ipin.name} - gate is in OFF_HIZ state. Only current clamps are available.")
                                continue
                            
                            # Check if pin is in current force mode (6)
                            current_fmode = reg.read(HCVIVIC.CH_FMODE)
                            mode = (current_fmode & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET

                            if mode != 6:
                                print(f"Error: {ipin.name} is not in current force mode. Use --fmode=6 first.")
                                continue
                            
                            # Get voltage clamp LSB
                            vcLSB = HCVISETUP.get_cv_range_info()[1][1]

                            # Calculate DAC value - clamp value is positive for negative voltage
                            # Negative voltage clamp is stored as positive value in register
                            clamp_value = int(abs(voltage) / vcLSB)

                            # Select low clamp
                            reg.write(HCVIVIC.CH_CSR2, 0x80)

                            # Write the clamp value
                            reg.write(HCVIVIC.CH_CDAC, clamp_value & HCVIVIC.CH_CDAC_C_DATA)

                            # Print confirmation
                            actual_voltage = -(clamp_value * vcLSB)
                            print(f"Set {ipin.name} lower voltage clamp to {actual_voltage:.2f}V")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True

    @staticmethod
    def vclampH(params):
        '''
        
        -vclampH
        Set the upper voltage clamp limit for HCVI pins in force current mode.

        Usage: 
            hcvi setup --vclampH=<voltage> [--pins=pin] [--slots=slot]

        Parameters:
            voltage: Upper voltage limit in volts (positive value)

        Notes:
            Requires gate to be in ON or OFF_LOZ state.
            In OFF_HIZ state, voltage clamps are not available.

        Examples:
            hcvi setup --vclampH=5 --pins=v1a   # Set 5V high voltage clamp
            hcvi setup --vclampH=10 --pins=v2a  # Set 10V high voltage clamp
        '''
        # Check if the parameter exists and is not empty
        if 'vclampH' not in params or params['vclampH'] == '':
            print("Error: Upper voltage clamp (--vclampH) must be specified")
            return False

        try:
            voltage = float(params['vclampH'])
            if voltage < 0:
                print("Warning: Upper voltage clamp should be positive, using absolute value")
                voltage = abs(voltage)
        except ValueError:
            print("Error: Voltage clamp must be a number")
            return False

        completedPin = []
        completedSlot = []

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Check gate state first
                            gateST = reg.read(HCVIVIC.CH_CSR1)
                            gate = (gateST & HCVIVIC.CH_CSR1_GATE_ST) >> HCVIVIC.CH_CSR1_GATE_ST_OFFSET
                            gateMode = reg.read(HCVIVIC.CH_GATE_OFF)
                            gateModeSt = (gateMode & HCVIVIC.CH_GATE_OFF_G_OFF_MODE) >> HCVIVIC.CH_GATE_OFF_G_OFF_MODE_OFFSET

                            # Only allow voltage clamp if gate is ON or OFF_LOZ
                            if gate == 0 and gateModeSt == 1:  # OFF_HIZ
                                print(f"Error: Cannot set voltage clamp for {ipin.name} - gate is in OFF_HIZ state. Only current clamps are available.")
                                continue
                            
                            # Check if pin is in current force mode (6)
                            current_fmode = reg.read(HCVIVIC.CH_FMODE)
                            mode = (current_fmode & HCVIVIC.CH_FMODE_F_RANGE) >> HCVIVIC.CH_FMODE_F_RANGE_OFFSET

                            if mode != 6:
                                print(f"Error: {ipin.name} is not in current force mode. Use --fmode=6 first.")
                                continue
                            
                            # Get voltage clamp LSB
                            vcLSB = HCVISETUP.get_cv_range_info()[1][1]

                            # Calculate DAC value
                            clamp_value = int(voltage / vcLSB)

                            # Select high clamp
                            reg.write(HCVIVIC.CH_CSR2, 0xC0)

                            # Write the clamp value
                            reg.write(HCVIVIC.CH_CDAC, clamp_value & HCVIVIC.CH_CDAC_C_DATA)

                            # Print confirmation
                            actual_voltage = clamp_value * vcLSB
                            print(f"Set {ipin.name} upper voltage clamp to {actual_voltage:.2f}V")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True

    @staticmethod
    def mv(params):
        '''
        
        -mv
        Measure voltage with averaging and looping capabilities.

        Usage: 
            hcvi setup --mv=<samples> [--loop=<iterations>] [--pins=pin] [--slots=slot]

        Parameters:
            samples: Number of samples to average for each measurement
            iterations: Number of times to repeat the measurement (default: 1)

        Examples:
            hcvi setup --mv=100 --pins=v1a          # Take one measurement averaging 100 samples
            hcvi setup --mv=100 --loop=5 --pins=v2a  # Take 5 measurements, each averaging 100 samples
        '''
        # Check if mv parameter exists and is not empty
        if 'mv' not in params or params['mv'] == '':
            print("Error: Measurement samples (--mv) must be specified")
            return False

        try:
            samples = int(params['mv'])
            if samples <= 0:
                print("Error: Number of samples must be positive")
                return False
        except ValueError:
            print("Error: Number of samples must be an integer")
            return False

        # Get loop count (default to 1 if not specified)
        loop_count = 1
        if 'loop' in params and params['loop']:
            try:
                loop_count = int(params['loop'])
                if loop_count <= 0:
                    print("Error: Loop count must be positive")
                    return False
            except ValueError:
                print("Error: Loop count must be an integer")
                return False

        completedPin = []
        completedSlot = []

        # Display header
        print("\nVoltage Measurement Results:")
        print("{:<10} {:<15} {:<10}".format("Pin", "Range", "Loop #"))
        print("-" * 60)

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Get the measurement voltage range
                            chCsrReadM = reg.read(HCVIVIC.CH_MMODE)
                            mvRangeRead = (chCsrReadM & HCVIVIC.CH_MMODE_MEAS_GAIN) >> HCVIVIC.CH_MMODE_MEAS_GAIN_OFFSET

                            # Determine the range and LSB value
                            mvRangeStr = "N/A"
                            if mvRangeRead == 0:
                                mvRangeStr = "60V"
                                mvLsb = HCVIVIC.DIG_MV_DATA_DATA_LSB_arr[6]
                            elif mvRangeRead == 1:
                                mvRangeStr = "25V"
                                mvLsb = HCVIVIC.DIG_MV_DATA_DATA_LSB_arr[5]
                            elif mvRangeRead == 2:
                                mvRangeStr = "10V"
                                mvLsb = HCVIVIC.DIG_MV_DATA_DATA_LSB_arr[4]
                            elif mvRangeRead == 3:
                                mvRangeStr = "5V"
                                mvLsb = HCVIVIC.DIG_MV_DATA_DATA_LSB_arr[3]
                            elif mvRangeRead == 5:
                                mvRangeStr = "100mV"
                                mvLsb = HCVIVIC.DIG_MV_DATA_DATA_LSB_arr[0]
                            elif mvRangeRead == 6:
                                mvRangeStr = "1V"
                                mvLsb = HCVIVIC.DIG_MV_DATA_DATA_LSB_arr[1]
                            elif mvRangeRead == 7:
                                mvRangeStr = "2.5V"
                                mvLsb = HCVIVIC.DIG_MV_DATA_DATA_LSB_arr[2]

                            # Perform the measurement loops
                            for loop in range(1, loop_count + 1):
                                print("{:<10} {:<15} {:<10}".format(ipin.name, mvRangeStr, loop))

                                # Take multiple measurements and average them
                                total_voltage = 0.0

                                for _ in range(samples):                                 
                                    viAdcVDataRead = (reg.read(HCVIVIC.VI_ADC_DATA) & HCVIVIC.VI_ADC_DATA_VDATA) >> HCVIVIC.VI_ADC_DATA_VDATA_OFFSET
                                    if(viAdcVDataRead & 0x8000):
                                        viAdcVData = ((~viAdcVDataRead & 0xffff)+1) * mvLsb * (-1)
                                    else:
                                        viAdcVData = (viAdcVDataRead & 0xffff) * mvLsb
                                    

                                    total_voltage += viAdcVData

                                # Calculate average
                                avg_voltage = total_voltage / samples

                                # Display the result with engineering notation
                                def to_engineering_notation(value, unit, sig_figs=6):
                                    import math

                                    if value == 0:
                                        return f"0 {unit}"

                                    # SI prefixes for engineering notation
                                    prefixes = {
                                        -24: 'y', -21: 'z', -18: 'a', -15: 'f', -12: 'p', -9: 'n',
                                        -6: 'u', -3: 'm', 0: '', 3: 'k', 6: 'M', 9: 'G', 12: 'T',
                                        15: 'P', 18: 'E', 21: 'Z', 24: 'Y'
                                    }

                                    exponent = int(math.floor(math.log10(abs(value)) // 3 * 3))
                                    exponent = max(min(exponent, 24), -24)
                                    scaled = value / (10 ** exponent)
                                    prefix = prefixes.get(exponent, '')

                                    # Format with significant figures
                                    fmt = f"{{:.{sig_figs}g}}"
                                    return f"{fmt.format(scaled)} {prefix}{unit}"

                                voltage_str = to_engineering_notation(avg_voltage, "V")
                                print(f"    Average Voltage: {voltage_str}\n")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True
    
    @staticmethod
    def mi(params):
        '''
        
        -mi
        Measure current with averaging and looping capabilities.

        Usage: 
            hcvi setup --mi=<samples> [--loop=<iterations>] [--pins=pin] [--slots=slot]

        Parameters:
            samples: Number of samples to average for each measurement
            iterations: Number of times to repeat the measurement (default: 1)

        Examples:
            hcvi setup --mi=100 --pins=v1a          # Take one measurement averaging 100 samples
            hcvi setup --mi=100 --loop=5 --pins=v2a  # Take 5 measurements, each averaging 100 samples
        '''
        # Check if mi parameter exists and is not empty
        if 'mi' not in params or params['mi'] == '':
            print("Error: Measurement samples (--mi) must be specified")
            return False

        try:
            samples = int(params['mi'])
            if samples <= 0:
                print("Error: Number of samples must be positive")
                return False
        except ValueError:
            print("Error: Number of samples must be an integer")
            return False

        # Get loop count (default to 1 if not specified)
        loop_count = 1
        if 'loop' in params and params['loop']:
            try:
                loop_count = int(params['loop'])
                if loop_count <= 0:
                    print("Error: Loop count must be positive")
                    return False
            except ValueError:
                print("Error: Loop count must be an integer")
                return False

        completedPin = []
        completedSlot = []

        # Display header
        print("\nCurrent Measurement Results:")
        print("{:<10} {:<15} {:<10}".format("Pin", "Range", "Loop #"))
        print("-" * 60)

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            # Get register for this pin
                            reg = getRegister()
                            reg.setResource(getResource(ipin))

                            # Get the current range from FMODE register
                            current_fmode = reg.read(HCVIVIC.CH_FMODE)
                            irange = (current_fmode & HCVIVIC.CH_FMODE_I_RANGE) >> HCVIVIC.CH_FMODE_I_RANGE_OFFSET

                            # Determine the range and LSB value
                            irangeStr = "N/A"
                            if irange == 0:
                                irangeStr = "5 uA"
                            elif irange == 1:
                                irangeStr = "50 uA"
                            elif irange == 2:
                                irangeStr = "500 uA"
                            elif irange == 3:
                                irangeStr = "5 mA"
                            elif irange == 4:
                                irangeStr = "50 mA"
                            elif irange == 5:
                                irangeStr = "500 mA"
                            elif irange == 6:
                                irangeStr = "5 A"
                            elif irange == 7:
                                irangeStr = "30 A"
                            miLsb = HCVIVIC.DIG_MI_DATA_DATA_LSB_arr[irange]


                            # Perform the measurement loops
                            for loop in range(1, loop_count + 1):
                                print("{:<10} {:<15} {:<10}".format(ipin.name, irangeStr, loop))

                                # Take multiple measurements and average them
                                total_current = 0.0

                                for _ in range(samples):
                                    
                                    viAdcIDataRead = (reg.read(HCVIVIC.VI_ADC_DATA) & HCVIVIC.VI_ADC_DATA_IDATA) >> HCVIVIC.VI_ADC_DATA_IDATA_OFFSET
                                    if(viAdcIDataRead & 0x8000):
                                        viAdcIData = ((~viAdcIDataRead & 0xffff)+1) * miLsb * (-1)
                                    else:
                                        viAdcIData = (viAdcIDataRead & 0xffff) * miLsb
                            
                                    total_current += viAdcIData

                                # Calculate average
                                avg_current = total_current / samples

                                # Display the result with engineering notation
                                def to_engineering_notation(value, unit, sig_figs=6):
                                    import math

                                    if value == 0:
                                        return f"0 {unit}"

                                    # SI prefixes for engineering notation
                                    prefixes = {
                                        -24: 'y', -21: 'z', -18: 'a', -15: 'f', -12: 'p', -9: 'n',
                                        -6: 'u', -3: 'm', 0: '', 3: 'k', 6: 'M', 9: 'G', 12: 'T',
                                        15: 'P', 18: 'E', 21: 'Z', 24: 'Y'
                                    }

                                    exponent = int(math.floor(math.log10(abs(value)) // 3 * 3))
                                    exponent = max(min(exponent, 24), -24)
                                    scaled = value / (10 ** exponent)
                                    prefix = prefixes.get(exponent, '')

                                    # Format with significant figures
                                    fmt = f"{{:.{sig_figs}g}}"
                                    return f"{fmt.format(scaled)} {prefix}{unit}"

                                current_str = to_engineering_notation(avg_current, "A")
                                print(f"    Average Current: {current_str}\n")

                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True
    
    @staticmethod
    def gate(params):
        '''
        
        -gate
        Set the gate status for HCVI pins.

        Usage:
            hcvi setup --gate=on [--pins=pin] [--slots=slot]
            hcvi setup --gate=off_loz [--pins=pin] [--slots=slot]
            hcvi setup --gate=off_hiz [--pins=pin] [--slots=slot]

        Output:
            ON: Gate is enabled (normal operating state)
            OFF_LOZ: Gate is disabled in low impedance mode
            OFF_HIZ: Gate is disabled in high impedance mode

        Notes:
            Gate state affects which clamps are available:
            - ON: Both current and voltage clamps available
            - OFF_HIZ: Only current clamps available
            - OFF_LOZ: Only voltage clamps available

        Examples:
            hcvi setup --gate=on --pins=v1a        # Set gate ON for v1a
            hcvi setup --gate=off_loz --pins=v1a   # Set gate OFF_LOZ for v1a
            hcvi setup --gate=off_hiz --pins=v1a   # Set gate OFF_HIZ for v1a
        '''
        completedPin = []
        completedSlot = []

        # Determine if user wants to set the gate state
        gate_action = None
        if 'gate' in params and params['gate']:
            gate_param = str(params['gate']).lower()

        # Process each pin in the pin context
        for slot, seg, chan, pin in params.pins.pinContext:
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in params.pins.pinContext:
                    if slot == islot:
                        pinString = "slot" + str(slot) + "_" + ipin.name
                        if pinString not in completedPin:
                            reg = getRegister()
                            reg.setResource(getResource(ipin))
                            # Set gate state
                            if gate_param == 'on':
                                reg.write(HCVIVIC.GATE_ON, 0x3)  # Set gate ON
                                print(f"Set gate ON for {ipin.name}")
                            elif gate_param == 'off_loz':
                                reg.write(HCVIVIC.GATE_ON, 0x2)
                                reg.write(HCVIVIC.CH_GATE_OFF, HCVIVIC.CH_GATE_OFF_G_OFF_MODE_WE)  # OFF_LOZ mode
                                print(f"Set gate OFF_LOZ for {ipin.name}")
                            elif gate_param == 'off_hiz':
                                reg.write(HCVIVIC.GATE_ON, 0x2)
                                reg.write(HCVIVIC.CH_GATE_OFF, 0xA000)  # OFF_HIZ mode
                                print(f"Set gate OFF_HIZ for {ipin.name}")


                            completedPin.append(pinString)
                completedSlot.append(slot)

        return True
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
                if funcName in HCVISETUP.__dict__:
                    print ("%s" %(HCVISETUP.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in HCVISETUP.__dict__:
                result = HCVISETUP.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(HCVISETUP.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown setup command: %s" % (funcName))
        if printHelp is True:
            HCVISETUP.help(params)


registry['commands']['setup'] = HCVISETUP.dispatch, "Displays setup information"
registry['help']['commands']['setup'] = HCVISETUP.setup.__doc__


