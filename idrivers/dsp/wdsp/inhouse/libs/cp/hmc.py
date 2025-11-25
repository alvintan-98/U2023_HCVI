#!/usr/bin/python3
import os, sys, re

from ..generic.registry import registry, Registry
from   ..generic.utils import ltoa,int32_t
from ..generic import regaddr
from .params import Params
from .regfile import *
from .clk import ClkControl
from .dumperutil import findpath, uniqueslots
from .tbus import *
from .peek import peek
from .poke import poke
from .common import WdspCommon
from ..recipes.hmc_reset import sysref, reseed, entimer, dig_reset, dig_jesd_reset

validRegs = list(range(0,0xC))+[0x46,0x50,0x54]+list(range(0x5A,0x5E))+[0x64, 0x65]+[0x71]+list(range(0x78,0x7C))+[0x7D,0x7F,0x91,0x98,0x99]+list(range(0x9D,0xA1))+list(range(0xA2,0xA5))+[0xAD]+list(range(0xB5,0xB9))+list(range(0xC8,0xD1))+list(range(0xD2,0xDB))+list(range(0xDC,0xE5))+list(range(0xE6,0xEF))+list(range(0xF0,0xF9))+list(range(0xFA,0x103))+list(range(0x104,0x10D))+list(range(0x10E,0x117))+list(range(0x118,0x121))+list(range(0x122,0x12B))+list(range(0x12C,0x135))+list(range(0x136,0x13F))+list(range(0x140,0x149))+list(range(0x14A,0x153))
validSet = sorted(set(validRegs))

## ---------------------------------------------------------------------------


################################################################################
# class provides access to support hmc functions
################################################################################
#
class HmcControl:

    _DIVIDER_ = ' | '
   
    ############################################################################
    @staticmethod
    def peekTable(params):
        """
        print (" Address valid range is 0x0 to 0x152")
        """

    ############################################################################
    @staticmethod
    def printValidRegs():
        print ("valid register addresses are:")
        index = 0
        for validReg in validSet:
            print ("%s\t" % (hex(validReg)))
            if index == 8:
                print ()
                index = 0
            else:
                index = index + 1
        print ()
        pass

    @staticmethod
    def _load(params, defaults, loadFile = ''):
        radix = defaults['radix']
        slots = defaults['slots']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;

        numErr = 0
        try:
            prevSlot = -1
            for slot, seg in  params.pins.units:
                if prevSlot != slot:
                    with open(loadFile, 'r') as f:
                        if f.mode == 'r':
                            reg = WdspCommon._getDigHmc(slot)
                            tab = " "*4
                            rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
                            if params['verbose'] >= 1:
                                print ("%s%4s %4s %s" % (tab, "Slot", "Addr", rawStr))
                            contents = f.readlines()
                            for line in contents:
                                splitLine = line.split(" ", 1)
                                addr = int(splitLine[0].replace("address=",""), 16)
                                data = int(splitLine[1].replace("value=",""), 16)
                                if params['verbose'] >= 1:
                                    print ("%s%4s %4s %s" % (tab, slot, hex(addr), ltoa(data, radix = radix)))
                                if (addr in validSet):
                                    reg.write(addr, data)
                                else:
                                    print ("**WARNING**: Load file contains an illegal register address = %s" % (hex(addr)))
                                    numErr += 1
                            print ("Loaded %d lines from file %s to slot %d" % ((len(contents)-numErr),loadFile,slot))
                            prevSlot = slot
        except Exception as e:
            print ("Could not open file %s because %s" % (loadFile, str(e)))

    @staticmethod
    def _save(params, defaults):
        saveFile = params['ofile']
        saveData = 0x0
        radix = defaults['radix']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        completedSlots = []
        for slot, seg in  params.pins.units:
            if len(completedSlots) > 0:
                print ("Can only save for one slot at a time, using first slot in command context.")
                return
            if slot not in completedSlots:
                reg = WdspCommon._getDigHmc(slot)
                try:
                    with open(saveFile, 'w') as f:
                        tab = " "*4
                        rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
                        if params['verbose'] >= 1:
                            print ("%s%4s %4s %s" % (tab, "Slot", "Addr", rawStr))
                        for addr in validRegs:
                            saveData = reg.read(addr)
                            f.write ("address=%s value=%s\n" % (hex(addr),hex(saveData)))
                            if params['verbose'] >= 1:
                                print ("%s%4s %4s %s" % (tab, slot, hex(addr), ltoa(saveData, radix = radix)))
                    print ("Saved %d registers from slot %d to file %s" % (len(validSet),slot,saveFile))
                    prevSlot = slot
                except Exception as e:
                    print ("Could not save to file %s because %s" % (saveFile, str(e)))
                    return False
                completedSlots.append(slot)

    @staticmethod
    def _peek(params, defaults):
        peekAddr = params['peek']
        radix = defaults['radix']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        try:
            peekAddr = int(peekAddr,radix)
            if (peekAddr not in validSet):
                print ("%s%d%s" % ("**WARNING**: Register ", peekAddr, " is not a valid register."))
                HmcControl.printValidRegs()
                return False
            tab = " "*4
            rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
            print ("%s%4s %4s %s" % (tab, "Slot", "Addr", rawStr))
            prevSlot = -1
            for slot, seg in  params.pins.units:
                if prevSlot != slot:               
                    reg = WdspCommon._getDigHmc(slot)
                    print ("%s%4s %4s %s" % (tab, slot, hex(peekAddr), ltoa(reg.read(peekAddr), radix = radix)))
                    prevSlot = slot
        except:
            print (sys.exc_info()[0],"occured.")
            pass
            
    @staticmethod
    def _poke(params, defaults):
        if len(params['args']) < 2:
            print ("Poke command needs address value!")
        else:
            pokeAddr = params['poke']
            pokeVal = params['args'][1]
            radix = defaults['radix']
            defaults = Params()
            defaults.update(params)
            pins = defaults.pins;
            try:
                pokeAddr = int(pokeAddr, radix)
                pokeVal = int(pokeVal, radix)
                if (pokeAddr not in validSet):
                    print ("%s%d%s" % ("**WARNING**: Register ", pokeAddr, " is not a valid register."))
                    HmcControl.printValidRegs()
                    return False
                if ((0 > pokeVal) or (pokeVal > 255)):
                    print (" Value must be in the range 0x0 to 0xFF")
                    return False
                tab = " "*4
                rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
                if params['verbose'] >= 1:
                    print ("%s%4s %4s %s" % (tab, "Slot", "Addr", rawStr))
                prevSlot = -1
                for slot, seg in  params.pins.units:
                    if prevSlot != slot:                        
                        reg = WdspCommon._getDigHmc(slot)
                        reg.write(pokeAddr, pokeVal)
                        if params['verbose'] >= 1:
                            print ("%s%4s %4s %s" % (tab, slot, hex(pokeAddr), ltoa(pokeVal, radix = radix)))
                        prevSlot = slot
            except:
                print (sys.exc_info()[0],"occured.")
                pass

    @staticmethod
    def _chan(params, defaults):
        peekAddr = int(params['whichdig'])
        if ((0 > peekAddr) or (peekAddr > 13)):
            print ("invalid channel option; valid channel numbers are 0 thru 13")
            sys.exit()
        radix = defaults['radix']
        enable = params['enable']
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;        
        chanAddr = 0xC8  + (10 * peekAddr)  # see DumperSupport sprint 7 row 117-162
        prevSlot = -1
        tab = " "*4
        if enable is None: # -display
            print ("%s%4s %4s %8s" % (tab, "Slot", "Chan", "State"))
            print ("%s%4s %4s %8s" % (tab, "----", "----", "--------"))
        for slot, seg in  params.pins.units:
            if prevSlot != slot:                        
                reg = WdspCommon._getDigHmc(slot)
                originalRead = reg.read(chanAddr)
                if enable is None: # -display
                    if (originalRead & 0x1) == 1:
                        state = "Enabled"
                    else:
                        state = "Disabled"
                    print ("%s%4s %4s %8s" % (tab, slot, peekAddr, state))
                else:
                    if enable == 1: # -enable
                        regWrite = originalRead | 0x1
                    else: # -disable
                        regWrite = originalRead & 0xfffffffe
                    reg.write(chanAddr, regWrite)
                prevSlot = slot

    _DEFAULT_CHANS_ = [0, 1, 2, 3, 8, 9, 10, 11]
    _DEFAULT_CHANS_WDSP_ = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13]
    _ALL_CHANS_ = [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13]
    _SIGNAL_REF_STRS_ = ['N/C', #0
                      'N/C', #1
                      'P33_SR2TST_JCLK_P/N', #2
                      'N/C', #3
                      'P33_SR2SL2_JCLK_DIG_P/N', #4
                      'P33_SR2SL2_SYSREF_DIG_P/N', #5
                      'P33_SR2SL1_JCLK_DIG_P/N', #6
                      'P33_SR2SL1_SYSREF_DIG_P/N', #7
                      'N/C', #8
                      'N/C', #9
                      'P33_SR2DIG1_CLK_P/N', #10
                      'P33_SR2DIG1_SYSREF_P/N', #11
                      'P33_SR2DIG2_CLK_P/N', #12
                      'P33_SR2DIG2_SYSREF_P/N' #13
                     ]

    @staticmethod
    def _getChanControlReg(chan):
        addrs = [0x00c8, 0x00d2, 0x00dc, 0x00e6, 0x00f0, 0x00fa, 0x0104, 0x010e, 0x0118, 0x0122, 0x012c, 0x0136, 0x0140, 0x014a]
        return addrs[chan]

    @staticmethod
    def _getChanStatus(slot, chan):
        reg = WdspCommon._getDigHmc(slot)
        chanShift = int(chan/2) # 0 and 1 share a bit, 2 and 3, etc.
        reg4Val = reg.read(regaddr._GLOBAL_ENABLE_CTRL_1_) & (1 << chanShift)
        enabled = False
        if reg4Val != 0:
            regAddr = HmcControl._getChanControlReg(chan)
            val = reg.read(regAddr) & 0x01
            if val == 0x01:
                enabled = True
        return enabled

    @staticmethod
    def _getChanStatusStrs(chans, slot):
        cummulativeStrs = []
        for chan in chans:
            val = HmcControl._getChanStatus(slot, chan)
            if val is False:
                val = 'Disabled'
            else:
                val = ' Enabled'
            cummulativeStrs.append(val)
        return cummulativeStrs

    _PULSE_GENERATOR_CONTROL_VALUES_ = {0x0:'Level',
                                        0x1:'1 Pulse',
                                        0x2:'2 Pulses',
                                        0x3:'4 Pulses',
                                        0x4:'8 Pulses',
                                        0x5:'16 Pulses',
                                        0x6:'16 Pulses',
                                        0x7:'Continuous'
                                       }

    @staticmethod
    def _getSysRefTimerControl(slot):
        reg = WdspCommon._getDigHmc(slot)
        lowerBits = reg.read(regaddr._SYSREF_TIMER_CTRL_0_) & 0xff
        upperBits = reg.read(regaddr._SYSREF_TIMER_CTRL_1_) & 0xff
        combinedValue = lowerBits | (upperBits << 8)
        return combinedValue

    @staticmethod
    def _getClkFreq(slot):
        digFactor = (1 << 48)/float((1 << 30) * 16)
        digDivisor = 16
        reg = WdspCommon._getKayak(slot)
        ClkControl.checkWait(reg) # if busy, wait ~10ms
        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
        reg.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
        ClkControl.checkWait(reg) # if busy, wait ~10ms
        data0 = int(reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
        data1 = int(reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
        data2 = int(reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
        data3 = int(reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
        digFTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
        dig_converter_clock = digFTW/digFactor
        dig_freq = dig_converter_clock/digDivisor
#        print ("digclkfreq {:,.6f}".format(dig_freq))
        return dig_freq

    @staticmethod
    def _getSysRefFreq(slot):
        adc_freq = HmcControl._getClkFreq(slot) * 16  # Fadc
        timer_divide_ratio = HmcControl._getSysRefTimerControl(slot)
        if (timer_divide_ratio != 0):
            val = (adc_freq/timer_divide_ratio)
        else:
            print ("***Error***: got %s for the timer divide ratio\nCheck if Kayak FW is loaded." % (timer_divide_ratio))
            val = "N/A"
        return val

    @staticmethod
    def _getSysRefDelay(slot, slice):
        reg = WdspCommon._getDigHmc(slot)
        fineDelay = 0.0
        coarseDelay = 0.0
        fine = 0
        coarse = 0
        if (slice == 1):
            fine = min(reg.read(regaddr._SEG_1_ADC_FINE_DELAY_) & 0xf, 23)
            coarse = min(reg.read(regaddr._SEG_1_ADC_COURSE_DELAY_) & 0xf, 17)
        else:
            fine = min(reg.read(regaddr._SEG_2_ADC_FINE_DELAY_) & 0xf, 23)
            coarse = min(reg.read(regaddr._SEG_2_ADC_COURSE_DELAY_) & 0xf, 17)
        fineDelay = float(fine * 25)       # 25 * fineticks
        #print ("clk Freq = %s"%(HmcControl._getClkFreq(slot)))
        coarseDelay = (float((HmcControl._getClkFreq(slot) * 16)/2.0)) * coarse  # 1/2 converterclk * coarse ticks
        totalDelay = fineDelay + coarseDelay
        return (fine, fineDelay, coarse, coarseDelay, totalDelay)
    
    @staticmethod
    def _getSysrefInfoStrs(entries, slot):
        reg = WdspCommon._getDigHmc(slot)
        fine, fineDelay, coarse, coarseDelay, totalDelay = HmcControl._getSysRefDelay(slot, 1);
        #print ("fine = %s fineDelay = %s coarse = %s coarseDelay = %s totalDelay = %s"%(fine, fineDelay, coarse, coarseDelay, totalDelay))
        
        retStrs = []
        retStrs.append('Mode : ' + HmcControl._PULSE_GENERATOR_CONTROL_VALUES_[reg.read(regaddr._PULSE_GEN_CTRL_) & 0x7])
        timeControlVal = HmcControl._getSysRefTimerControl(slot)
        retStrs.append('Timer Divide Ratio : ' + hex(timeControlVal) + ' (' + str(timeControlVal) + ')')
        retStrs.append('Freq(Hz) : ' + str("{:,.6f}".format(HmcControl._getSysRefFreq(slot))))
        retStrs.append('')
        retStrs.append('ADC SYSREF Alignment Delay')
        retStrs.append('----------------------------------------')
        retStrs.append('Slice 1 Total Delay (ps): ' + str("{:,.3f}".format(totalDelay)))
        retStrs.append('Coarse (ticks): ' + str(coarse).rjust(2) + '  (ps): ' + str("{:,.3f}".format(coarseDelay)))
        retStrs.append('Fine   (ticks): ' + str(fine).rjust(2)  + '  (ps): ' + str("{:,.3f}".format(fineDelay))) 
        retStrs.append('')
        fine, fineDelay, coarse, coarseDelay, totalDelay = HmcControl._getSysRefDelay(slot, 2);
        #print ("fine = %s fineDelay = %s coarse = %s coarseDelay = %s totalDelay = %s"%(fine, fineDelay, coarse, coarseDelay, totalDelay))
        retStrs.append('Slice 2 Total Delay (ps): ' + str("{:,.3f}".format(totalDelay)))
        retStrs.append('Coarse (ticks): ' + str(coarse).rjust(2) + '  (ps): ' + str("{:,.3f}".format(coarseDelay)))
        retStrs.append('Fine   (ticks): ' + str(fine).rjust(2)   + '  (ps): ' + str("{:,.3f}".format(fineDelay))) 

        while len(retStrs) < entries: # fill in unused lines
            retStrs.append('')
        return retStrs

    @staticmethod
    def _getSliceFields():
        retStrs = []
        retStrs.append('ADC Clk Div Ratio : ')
        retStrs.append('ADC Clk Freq(Hz) : ')
        retStrs.append('ADC SYSREF Div Ratio : ')
        retStrs.append('ADC SYSREF Freq(Hz) : ')
        retStrs.append('')
        retStrs.append('')
        retStrs.append('')
        retStrs.append('')
        retStrs.append('FPGA Clk Div Ratio : ')
        retStrs.append('FPGA Clk Freq(Hz) : ')
        retStrs.append('FPGA SYSREF Div Ratio : ')
        retStrs.append('FPGA SYSREF Freq(Hz) : ')
        retStrs.append('')
        retStrs.append('')
        return retStrs

    @staticmethod
    def _getOutputMuxSelect(slot, address):
#        print ("_getOutputMuxSelect address = %s" %hex(address))
        reg = WdspCommon._getDigHmc(slot)
        return reg.read(address)

    @staticmethod
    def _getCummulativeValue(slot, addresses):
#        for x in addresses:
#            print ("_getCummulativeValue address = %s" %hex(x))
        reg = WdspCommon._getDigHmc(slot)
        lowerBits = reg.read(addresses[0]) & 0xff
        upperBits = reg.read(addresses[1]) & 0xff
        combinedValue = lowerBits | (upperBits << 0x8)
#        print ("hibits = %s lowbits = %s com = %s" %(hex(upperBits), hex(lowerBits), hex(combinedValue)))
        return combinedValue

    @staticmethod
    def _getInfo(slot, chan, clkFreq, strs, index):
        regAddForChan = (0xA * chan)
        chanEnabled = HmcControl._getChanStatus(slot, chan)
        outputMuxSelect = HmcControl._getOutputMuxSelect(slot, 0xcf + regAddForChan)
#        print ("chan = %s Enabled = %s outputMux = %s" %(chan, chanEnabled, outputMuxSelect))
#        if (chanEnabled is False):
#            strs[index] += 'DISABLED'
#            strs[index+1] += str("{:,.6f}".format(clkFreq))
        if (outputMuxSelect == 0x3):
            strs[index] += 'BYPASSED'
            strs[index+1] += str("{:,.6f}".format(clkFreq))
        else:
            clkDivRatio = HmcControl._getCummulativeValue(slot, [0xc9 + regAddForChan, 0xca + regAddForChan])
            strs[index] += hex(clkDivRatio) + ' (' + str(clkDivRatio) + ')'
            if (clkDivRatio != 0):
                strs[index+1] += str("{:,.6f}".format(clkFreq/float(clkDivRatio)))
            else:
                strs[index+1] += 'N/A'

    @staticmethod
    def _getSliceInfoStrs(whichSlice, entries, slot):
        strs = HmcControl._getSliceFields()
        name = getRegisterBus(slot, 1).getName()
        clkFreq = HmcControl._getClkFreq(slot) * 16              # Fadc
        if whichSlice == 1:
            HmcControl._getInfo(slot, 10, clkFreq, strs, 0);  # ADC Clk
            HmcControl._getInfo(slot, 11, clkFreq, strs, 2) # ADC SYSREF
            HmcControl._getInfo(slot, 6, clkFreq, strs, 8) # FPGA CLK
            HmcControl._getInfo(slot, 7, clkFreq, strs, 10) # FPGA SYSREF
        else:
            HmcControl._getInfo(slot, 12, clkFreq, strs, 0);  # ADC Clk
            HmcControl._getInfo(slot, 13, clkFreq, strs, 2) # ADC SYSREF
            HmcControl._getInfo(slot, 4, clkFreq, strs, 8) # FPGA CLK
            HmcControl._getInfo(slot, 5, clkFreq, strs, 10) # FPGA SYSREF
        return strs

    @staticmethod
    def _displayHeader():
        tab = ' '*2
        format = "%s%-6s%-10s%-30s%s%-40s%s%-45s%s%-45s"
        print (format % (tab, "Chan", "State", "SignalRef", " | ", "SYSREF", " | ", "Slice 1", " | ", "Slice 2"))
        print (format % (tab, "-----", "---------", "------------------------------", "   " , "----------------------------------------", "   " , "---------------------------------------------", "   " , "---------------------------------------------"))

    @staticmethod
    def _displayRegDumpHeader():
        tab = ' '*2
        format = "%s%-8s%-6s%-6s%-40s"
        print (format % (tab, "Addr", "Value", "Flag", "Register"))
        print (format % (tab, "------", "-----", "----", "-----------------------------"))

    @staticmethod
    def _displayRegDump(params,slot):
        verbose = params['verbose']
        name = getRegisterBus(slot, 1).getName()
        reg = WdspCommon._getDigHmc(slot)
        tab = ' '*2
        hmc_dict_wdsp = {
#          Addr    Exp  Flag          Register
          0x0000: [0x00, "", "Global Soft Reset Control"],
          0x0001: [0x40, "", "Global Request & Mode Control"],
          0x0003: [0x10, "", "Global Enable Control"],
          0x0004: [0x6C, "", "Global Enable Control (output ch pairs)"],
          0x000A: [0x03, "", "CLKIN0 Input Buffer Control"],
          0x005A: [0x03, "", "Pulse Generator Control"],
          0x005B: [0x00, "", "SYNC Control"],
          0x005C: [0x00, "", "SYSREF Timer Control (LSB)"],
          0x005D: [0x0C, "", "SYSREF Timer Control (MSB)"],
          0x0064: [0x00, "", "Clock Inout Control"],
          0x0071: [0x10, "", "Alarm Mask"],
          0x007D: [0x00, "", "Alarm Readback"],
          0x009F: [0x4D, "", "Bias Setting"],
          0x00A0: [0xDF, "", "Bias Setting"],
          0x00C8: [0x90, "", "Ch 0 Output Control (Ch Enable)"],
          0x00C9: [0x04, "", "Ch 0 Output Control (Ch Divider LSB)"],
          0x00CA: [0x00, "", "Ch 0 Output Control (Ch Divider MSB)"],
          0x00CF: [0x03, "", "Ch 0 Output Control (output mux select)"],
          0x00D0: [0x09, "", "Ch 0 Output Control"],
          0x00D2: [0x90, "", "Ch 1 Output Control (Ch Enable)"],
          0x00D3: [0x00, "", "Ch 1 Output Control (Ch Divider LSB)"],
          0x00D4: [0x01, "", "Ch 1 Output Control (Ch Divider MSB)"],
          0x00D9: [0x03, "", "Ch 1 Output Control (output mux select)"],
          0x00DA: [0x09, "", "Ch 1 Output Control"],
          0x00DC: [0x90, "", "Ch 2 Output Control (Ch Enable)"],
          0x00DD: [0x08, "", "Ch 2 Output Control (Ch Divider LSB)"],
          0x00DE: [0x00, "", "Ch 2 Output Control (Ch Divider MSB)"],
          0x00E3: [0x03, "", "Ch 2 Output Control (output mux select)"],
          0x00E4: [0x09, "", "Ch 2 Output Control"],
          0x00E6: [0x90, "", "Ch 3 Output Control (Ch Enable)"],
          0x00E7: [0x00, "", "Ch 3 Output Control (Ch Divider LSB)"],
          0x00E8: [0x01, "", "Ch 3 Output Control (Ch Divider MSB)"],
          0x00ED: [0x03, "", "Ch 3 Output Control (output mux select)"],
          0x00EE: [0x09, "", "Ch 3 Output Control"],
          0x00F0: [0xD1, "", "Ch 4 Output Control (FPGA2 Clk Enable)"],
          0x00F1: [0x08, "", "Ch 4 Output Control (FPGA2 Clk Divider LSB)"],
          0x00F2: [0x00, "", "Ch 4 Output Control (FPGA2 Clk Divider MSB)"],
          0x00F7: [0x00, "", "Ch 4 Output Control (FPGA2 Clk output mux select)"],
          0x00F8: [0x09, "", "Ch 4 Output Control (FPGA2 Clk output type)"],
          0x00FA: [0xDD, "", "Ch 5 Output Control (FPGA2 Sysref Enable)"],
          0x00FB: [0x00, "", "Ch 5 Output Control (FPGA2 Sysref Divider LSB)"],
          0x00FC: [0x0C, "", "Ch 5 Output Control (FPGA2 Sysref Divider MSB)"],
          0x0101: [0x00, "", "Ch 5 Output Control (FPGA2 Sysref output mux select)"],
          0x0102: [0x89, "", "Ch 5 Output Control (FPGA2 Sysref output type)"],
          0x0104: [0xD1, "", "Ch 6 Output Control (FPGA1 Clk Enable)"],
          0x0105: [0x08, "", "Ch 6 Output Control (FPGA1 Clk Divider LSB)"],
          0x0106: [0x00, "", "Ch 6 Output Control (FPGA1 Clk Divider MSB)"],
          0x010B: [0x00, "", "Ch 6 Output Control (FPGA1 Clk output mux select)"],
          0x010C: [0x09, "", "Ch 6 Output Control (FPGA1 Clk output type)"],
          0x010E: [0xDD, "", "Ch 7 Output Control (FPGA1 Sysref Enable)"],
          0x010F: [0x00, "", "Ch 7 Output Control (FPGA1 Sysref Divider LSB)"],
          0x0110: [0x0C, "", "Ch 7 Output Control (FPGA1 Sysref Divider MSB)"],
          0x0115: [0x00, "", "Ch 7 Output Control (FPGA1 Sysref output mux select)"],
          0x0116: [0x89, "", "Ch 7 Output Control (FPGA1 Sysref output type)"],
          0x0118: [0x90, "", "Ch 8 Output Control"],
          0x0122: [0x90, "", "Ch 9 Output Control"],
          0x012C: [0x91, "", "Ch 10 Output Control (ADC1 Clk Enable)"],
          0x012D: [0x00, "", "Ch 10 Output Control (ADC1 Clk Divider LSB)"],
          0x012E: [0x00, "", "Ch 10 Output Control (ADC1 Clk Divider MSB)"],
          0x0133: [0x03, "", "Ch 10 Output Control (ADC1 Clk output mux select)"],
          0x0134: [0x09, "", "Ch 10 Output Control (ADC1 Clk output type)"],
          0x0136: [0xDD, "", "Ch 11 Output Control (ADC1 Sysref Enable)"],
          0x0137: [0x00, "", "Ch 11 Output Control (ADC1 Sysref Divider LSB)"],
          0x0138: [0x0C, "", "Ch 11 Output Control (ADC1 Sysref Divider MSB)"],
          0x0139: [0x00, "", "Ch 11 Output Control (ADC1 Sysref Fine Analog Delay)"],
          0x013A: [0x00, "", "Ch 11 Output Control (ADC1 Sysref Coarse Digital Delay)"],         
          0x013D: [0x01, "", "Ch 11 Output Control (ADC1 Sysref output mux select)"],
          0x013E: [0x89, "", "Ch 11 Output Control (ADC1 Sysref output type)"],
          0x0140: [0x91, "", "Ch 12 Output Control (ADC2 Clk Enable)"],
          0x0141: [0x00, "", "Ch 12 Output Control (ADC2 Clk Divider LSB)"],
          0x0142: [0x00, "", "Ch 12 Output Control (ADC2 Clk Divider MSB)"],
          0x0147: [0x03, "", "Ch 12 Output Control (ADC2 Clk output mux select)"],
          0x0148: [0x09, "", "Ch 12 Output Control (ADC2 Clk output type)"],
          0x014A: [0xDD, "", "Ch 13 Output Control (ADC2 Sysref Enable)"],
          0x014B: [0x00, "", "Ch 13 Output Control (ADC2 Sysref Divider LSB)"],
          0x014C: [0x0C, "", "Ch 13 Output Control (ADC2 Sysref Divider MSB)"],
          0x014D: [0x00, "", "Ch 13 Output Control (ADC2 Sysref Fine Analog Delay)"],
          0x014E: [0x00, "", "Ch 13 Output Control (ADC2 Sysref Coarse Digital Delay)"],                   
          0x0151: [0x01, "", "Ch 13 Output Control (ADC2 Sysref output mux select)"],
          0x0152: [0x89, "", "Ch 13 Output Control (ADC2 Sysref output type)"]
          #TODO: For WDSP/D, add additional HMC registers
        };
        sorted_hmc_wdsp_list = sorted(list(hmc_dict_wdsp.items()), key=operator.itemgetter(0))
        isGood = True
        for addr, value in sorted_hmc_wdsp_list:
            val = reg.read(addr) & 0xff
            if (addr == 0x0139 or addr == 0x014D):
                if (val > 23):
                   hmc_dict_wdsp[addr][1] = "<-->"   
            elif (addr == 0x013A or addr == 0x014E):
                if (val > 17):
                   hmc_dict_wdsp[addr][1] = "<-->"                   
            elif val != hmc_dict_wdsp[addr][0]:
                hmc_dict_wdsp[addr][1] = "<-->"
            if verbose > 0:
                format = "%s%-8s%-6s%-6s%-40s"
                print (format % (tab,'{:#06x}'.format(addr), '{:#04x}'.format(val), hmc_dict_wdsp[addr][1], hmc_dict_wdsp[addr][2]))
            else:
                if hmc_dict_wdsp[addr][1] == "<-->":
                    isGood = False
                    format = "%s%-8s%-6s%-6s%-40s"
                    print (format % (tab,'{:#06x}'.format(addr), '{:#04x}'.format(val), hmc_dict_wdsp[addr][1], hmc_dict_wdsp[addr][2]))
        if verbose == 0 and isGood:
          print ("All HMC registers are at the correct init state\n")

    @staticmethod
    def _display(params):
#        params.dump()
        verbose = params['verbose']

        tab = ' '*2
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        for slot, seg in  params.pins.units:
            if prevSlot != slot:
                print ("Slot: %s Clock Buffer Control\n" %slot)
                name = getRegisterBus(slot, 1).getName()
                if verbose > 0:
                    chans = HmcControl._ALL_CHANS_
                else:
                    chans = HmcControl._DEFAULT_CHANS_WDSP_
                entries = len(chans)
                HmcControl._displayHeader()
                chanEnableSigRefStrs = HmcControl._getChanStatusStrs(chans, slot)
                sysrefStrs = HmcControl._getSysrefInfoStrs(entries, slot)
                sliceOneInfoStrs = HmcControl._getSliceInfoStrs(1, entries, slot)
                format = "%s%-6s%-10s%-30s%s%-40s%s%-45s%s%-45s"
                sliceTwoInfoStrs = HmcControl._getSliceInfoStrs(2, entries, slot)
                for index in range(0, entries):
                    print (format %(tab, chans[index], chanEnableSigRefStrs[index], HmcControl._SIGNAL_REF_STRS_[chans[index]], HmcControl._DIVIDER_, sysrefStrs[index], HmcControl._DIVIDER_, sliceOneInfoStrs[chans[index]], HmcControl._DIVIDER_, sliceTwoInfoStrs[chans[index]]))
                print (format % (tab, "-----", "---------", "------------------------------", "   " , "----------------------------------------", "   " , "---------------------------------------------", "   " , "---------------------------------------------"))
                prevSlot = slot

                print ()
                HmcControl._displayRegDumpHeader()
                HmcControl._displayRegDump(params,slot)
                print ()

    ############################################################################
    @staticmethod
    def hmc(params):
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        rate = 0
        peekAddr = 0
        pokeAddr = 0
        pokeVal = 0
        loadFile = '0'
        saveFile = '0'
        numErr = 0
        if '--load' in params['options']:
            loadFile = params['ifile']
            HmcControl._load(params, defaults, loadFile)
        elif '--save' in params['options']:
            HmcControl._save(params, defaults)
        elif '--peek' in params['options']:
            HmcControl._peek(params, defaults)
        elif 'poke' in params:
            HmcControl._poke(params, defaults)
        elif '--chan' in params['options']:
            HmcControl._chan(params, defaults)
        elif params['display'] is not None:
            HmcControl._display(params)
        elif 'reset' in params['options']:
            #defaults.dump()
            HmcControl.reset(params)
        elif 'reset' in params['args']:
            #defaults.dump()
            HmcControl.reset(params)
        elif 'display' in params['args']:
            HmcControl._display(params) 
        elif 'reseed' in params['args']:
            HmcControl.reseed(params) 
        elif 'sysref' in params['args']:
            HmcControl.sysref(params) 
        elif 'entimer' in params['args']:
            HmcControl.entimer(params)             
        else: print(HmcControl.dispatch.__doc__)
        pass
        
        pass

    ############################################################################
    @staticmethod
    def reseed(params):
        found = False
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1

        for slot, seg in  params.pins.units:                
            if prevSlot != slot:
                print ("%s %s" % ("HMC Reseed for slot", slot))
                regs = {'fpga' : WdspCommon._getSailboat(slot, seg),
                        'hmc' : WdspCommon._getDigHmc(slot),
                        'adc' : WdspCommon._getDigAdc(slot, seg)}                        
                reseed(regs, slot)            
        pass

    ############################################################################
    @staticmethod
    def sysref(params):
        #findpath("hmc_reset.py")
        #import hmc_reset
        
        found = False
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1

        for slot, seg in  params.pins.units:                
            if prevSlot != slot:
                print ("%s %s" % ("HMC sysref for slot", slot))
                regs = {'fpga' : WdspCommon._getSailboat(slot, seg),
                        'hmc' : WdspCommon._getDigHmc(slot),
                        'adc' : WdspCommon._getDigAdc(slot, seg)}                        
                sysref(regs, slot)
        pass

    ############################################################################
    @staticmethod
    def entimer(params):
        #findpath("hmc_reset.py")
        #import hmc_reset
        found = False
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1

        for slot, seg in  params.pins.units:                
            if prevSlot != slot:
                print ("%s %s" % ("HMC entimer for slot", slot))
                regs = {'fpga' : WdspCommon._getSailboat(slot, seg),
                        'hmc' : WdspCommon._getDigHmc(slot),
                        'adc' : WdspCommon._getDigAdc(slot, seg)}                        
                entimer(regs, slot)
        pass

    ############################################################################
    @staticmethod
    def reset(params):
        """resets HMC7043 device to its default state"""
#       TODO: Add in functionality for resetting Seg2.
#             Currently this is not supported and is working only for Seg1.
        #findpath("hmc_reset.py")
        #import hmc_reset
        found = False
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1

        for slot, seg in  params.pins.units:                
            if prevSlot != slot:
                print ("%s %s" % ("Resetting HMC for slot", slot))
                regSail = getRegister()
                regSail.setRegisterBus(getRegisterBus(slot, seg)) # On WDSP_DIG, clock control is in SAILBOAT
                regs = {'hmc' : WdspCommon._getDigHmc(slot),
                        'adc' : WdspCommon._getDigAdc(slot, seg)}
                if 'dig' in params['args']:
                    dig_reset(slot, regs)
                    found = True
                if 'dig_jesd' in params['args']:
                    dig_jesd_reset(regs)
                    found = True
                if found is False:
                    dig_reset(slot, regs)
                prevSlot = slot
        pass

    ############################################################################
    @staticmethod
    def dispatch(params):
        """
    hmc                           - commands associated with the HMC7043 that supports the dig (see examples below)

    Examples:
        hmc reset [dig|dig_jesd]   = reset the HMC7043 device to its default state (the dig option is the default)
        hmc reseed                 = turn on sysref timer, restart and reseed HMC dividers
        hmc sysref                 = send sysref pulse and turn off sysref timer
        hmc entimer                = turn on sysref timer
        hmc -peek=addr             = read the contents of the specified HMC7043 register
        hmc -poke=addr value       = write the specified HMC7043 register with the specified value
        hmc -load=file             = load the specified HMC7043 registers with values from file
        hmc -save=file             = save all the specified HMC7043 registers and values to file

        hmc -chan=number [-display|-disable|-enable] = display, disable or enable the specified channel number
                                                       (display is the default behavior)

        hmc -display [-verbose]    = output a summary of the current HMC status. The verbose option will cause
                                     all of the HMC channels and all of HMC register values to be shown. Without
                                     the verbose option only the channels wired to a segment will be shown and only
                                     the HMC registers that are not at their default value will be shown.
"""
        if  "hmc"     in params['args']: HmcControl.hmc(params)
        else: print(HmcControl.dispatch.__doc__)
        pass

################################################################################
#
registry['commands']['hmc'] = HmcControl.dispatch, "HMC commands"
registry['help']['commands']['hmc'] = HmcControl.dispatch.__doc__
