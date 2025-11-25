#!/usr/bin/python3
import os, sys, re

from ..generic.registry import registry, Registry
from .params import Params
from .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
from .dumperutil import findpath, uniqueslots
from time import sleep
from .common import WdspCommon

## ---------------------------------------------------------------------------

################################################################################
# class provides access to support clk functions
################################################################################
#
class ClkControl:
    ############################################################################
    @staticmethod
    def checkWait(reg):
        if (reg.read("KAYAK.KAYAK_STATUS_Kayak") & KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY << KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY_OFFSET) | (reg.read("KAYAK.KAYAK_STATUS_Kayak") & KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY << KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY_OFFSET) == 1:
            sleep(0.01) # sleep approximately 10ms

    ############################################################################
    @staticmethod
    def instHelp(params):
         print (" Instruction must be between 0x10 and 0x18. Enter a value as seen in table below")
         print ()
         print ("%5s%30s" % ("Inst", "Description"))
         print ("%5s%30s" % ("----", "-----------"))
         print ("%5s%30s" % ("0x10", "Serial Port Config"))
         print ("%5s%30s" % ("0x11", "Power Down and Reset"))
         print ("%5s%30s" % ("0x12", "System Clock Control"))
         print ("%5s%30s" % ("0x13", "CMOS Output Divider"))
         print ("%5s%30s" % ("0x14", "Frequency Tuning Word"))
         print ("%5s%30s" % ("0x15", "Doubler and Drivers"))
         print ("%5s%30s" % ("0x16", "DAC Calibration"))
         print ("%5s%30s" % ("0x17", "Spur A Control"))
         print ("%5s%30s" % ("0x18", "Spur B Control"))

    ############################################################################
    @staticmethod
    def freq(params):
        prevSlot = -1
        maxFTW = 1 << 48
        clk1074 = 1 << 30
        digDivisor = 16
        hundredMHzDivisor = 100000000.0
        digFactor = maxFTW/float(clk1074 * digDivisor)
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
#        print ("freq argument received!")
        rate = 0
        displayDig = 0
        displayClk1074 = 0
        if 'dig' in params['args']:
            displayDig = 1
        elif 'clk1074' in params['args']:
            displayClk1074 = 1
        else:
            print ("Specify which DDS data to use (dig|clk1074)")
            return False
        if '--rate' in params['options']:
            try:
                rate = float(params['rate'])
            except:
                rateStr = params['rate']
                try:
                    if rateStr.endswith('g'):
                        rateStr = float(rateStr[:-1])
                        rate = rateStr * 1e9
                    elif rateStr.endswith('m'):
                        rateStr = float(rateStr[:-1])
                        rate = rateStr * 1e6
                    else:
                        raise Exception('Not a valid input!')
                except:
                    print ("%s" % ("Did not understand input. Rate must be a float, engineering, or scientific unit."))
                    print ("%s" % ("Accepted engineering units are: g and m (GHz and MHz, respectively). Example: 1900000000 = 1.9g = 1.9e9"))
                    return
            if (rate <= 0):
                print ("****ERROR******: Received rate %s is invalid!" % (rate))
                return False
            if (rate < 1.8e9) or (rate > 2.7e9):
                print ("%s" % ("****warning****: Received rate is outside 1.8-2.7 GHz range!"))
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = WdspCommon._getKayak(slot)
                    if displayDig == 1:
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
                        digFreq = rate/digDivisor   # digDivisor = 16
                        digFTW = rate * digFactor
                        data0 = int(digFTW) & 0xffff
                        data1 = (int(digFTW) >> 16) & 0xffff
                        data2 = (int(digFTW) >> 32) & 0xffff
                        data3 = (int(digFTW) >> 48) & 0xffff
                        reg.write("KAYAK.CLK_DDS_DATA0_Kayak", data0)
                        reg.write("KAYAK.CLK_DDS_DATA1_Kayak", data1)
                        reg.write("KAYAK.CLK_DDS_DATA2_Kayak", data2)
                        reg.write("KAYAK.CLK_DDS_DATA3_Kayak", data3)
                        reg.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
                        digFreqVal = int(rate/hundredMHzDivisor)   # hudredMhzDivisor = 100000000.0
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DIG_FREQ_Kayak", ((digFreqVal << KAYAK.CLK_DIG_FREQ_Kayak_VAL_OFFSET) | KAYAK.CLK_DIG_FREQ_Kayak_VAL_WE))
                        print ("Slot %s - Writing dig converter clk to %s, dds to %s" % (slot, rate, digFreq))
                        prevSlot = slot
                    elif displayClk1074 == 1:
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select clk1074 dds
                        clk1074FTW = 10e6 * (maxFTW/rate)   # rate is nonzero
                        data0 = int(clk1074FTW) & 0xffff
                        data1 = (int(clk1074FTW) >> 16) & 0xffff
                        data2 = (int(clk1074FTW) >> 32) & 0xffff
                        data3 = (int(clk1074FTW) >> 48) & 0xffff
                        reg.write("KAYAK.CLK_DDS_DATA0_Kayak", data0)
                        reg.write("KAYAK.CLK_DDS_DATA1_Kayak", data1)
                        reg.write("KAYAK.CLK_DDS_DATA2_Kayak", data2)
                        reg.write("KAYAK.CLK_DDS_DATA3_Kayak", data3)
                        reg.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        print ("Slot %s - Writing clk1074 converter clk to %s" % (slot, rate))
                        prevSlot = slot
        else:
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = getRegister()
                    reg.setRegisterBus(getKayak(slot))
                    if displayDig == 1:
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
                        reg.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        data0 = int(reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
                        data1 = int(reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
                        data2 = int(reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
                        data3 = int(reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
                        digFTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
                        digFreq = "N/A"
                        if (digFactor != 0.0):
                            digFreq = digFTW/digFactor
                        print ("Slot %s - dig clk frequency setting is {:,.6f}".format(digFreq) %slot)
                        prevSlot = slot
                    elif displayClk1074 == 1:
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select clk1074 dds
                        reg.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        data0 = int(reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
                        data1 = int(reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
                        data2 = int(reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
                        data3 = int(reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
                        clk1074FTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
                        clk1074Freq = "N/A"
                        if (clk1074FTW != 0.0):
                            clk1074Freq = (10e6 * maxFTW)/clk1074FTW
                        print ("Slot %s - clk1074 clk frequency setting is {:,.6f}".format(clk1074Freq) %slot)
                        prevSlot = slot

        return True

    ############################################################################
    @staticmethod
    def dig(params):
        prevSlot = -1
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
#        print ("dig argument received!")
        rate = 0
        peekAddr = 0
        pokeAddr = 0
        pokeVal = 0
        if 'gaintable' in params['args']:
#            print ("received gaintable argument")
            if '--peek' in params['options']:
                peekAddr = params['peek']
                print ("gaintable peek on: %s" % (peekAddr))
            elif 'poke' in params:
                if len(params['args']) < 4:
                    print ("Poke command needs instr value!")
                else:
                    pokeAddr = params['poke']
                    pokeVal = params['args'][3]
                    print ("poke on: %s with: %s" % (pokeAddr, pokeVal))
            elif '--load' in params['options']:
                loadFile = params['ifile']
                print ("Loading gaintable file: " % (loadFile))
            elif '--save' in params['options']:
                saveFile = params['ofile']
                print ("Saving gaintable file: " % (saveFile))
        elif 'gain' in params:
            dig_gain_override = 0
            dig_loop_gain = 0
            gain = params['gain']
            try:
                gain = int(gain)
            except ValueError as e:
                if gain == 'off':
                   dig_gain_override = KAYAK.CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_WE
                else:
                    print ("%s" %(str(e)))
                    print ("Invalid gain option: %s valid values are off or 0 thru 15" % (gain))
                    return False
            if dig_gain_override != 0:
                print ("Disabling CLK_DIG_CTRL.GAIN_OVERRIDE")
            elif ((0 > gain) or (gain > 15)):
                print ("gain: %s" % (gain))
                print ("Invalid gain option; valid values are off or 0 thru 15")
                return False
            else:
                print ("Enabling CLK_DIG_CTRL.GAIN_OVERRIDE and setting gain to %s" % (gain))
                dig_gain_override = ((1 << KAYAK.CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_OFFSET) | (1 << KAYAK.CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_WE_OFFSET))
                dig_loop_gain = ((gain << KAYAK.CLK_DIG_CTRL_Kayak_LOOP_GAIN_OFFSET) | (1 << KAYAK.CLK_DIG_CTRL_Kayak_LOOP_GAIN_WE_OFFSET))
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = WdspCommon._getKayak(slot)
                    reg.write("KAYAK.CLK_DIG_CTRL_Kayak", (dig_gain_override | dig_loop_gain))
                    prevSlot = slot
        elif 'speedup' in params:
            speedup = params['speedup']
            if 'off' in params['speedup']:
                speedup = 0
            elif 'on' in params['speedup']:
                speedup = 1
            else:
                print ("speedup: %s" % (speedup))
                print ("Invalid speedup option; valid values are off or on")
                return False
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = WdspCommon._getKayak(slot)
                    reg.write("KAYAK.CLK_DIG_CTRL_Kayak", ((speedup << KAYAK.CLK_DIG_CTRL_Kayak_SPEEDUP_OFFSET) | (1 << KAYAK.CLK_DIG_CTRL_Kayak_SPEEDUP_WE_OFFSET)))
                    prevSlot = slot

        pass

    ############################################################################
    @staticmethod
    def calmux(params):
        prevSlot = -1
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
#        print ("calmux argument received!")
        calmux = params['calmux']
        if 'off' in params['calmux']:
            calmux = 0
        elif 'dig' in params['calmux']:
            calmux = 2
        else:
            print ("calmux: %s" % (calmux))
            print ("Invalid calmux option; valid values are off or dig")
            return False
        for slot, seg in  params.pins.units: 
            if slot != prevSlot:
                reg = WdspCommon._getKayak(slot)
                reg.write("KAYAK.CLK_CAL_MUX_Kayak", ((calmux << KAYAK.CLK_CAL_MUX_Kayak_SEL_OFFSET) | (1 << KAYAK.CLK_CAL_MUX_Kayak_SEL_WE_OFFSET)))
                prevSlot = slot

        pass

    ############################################################################
    @staticmethod
    def reset(params):
        """resets clock module to default state"""
#        print ("reset argument received!")
        findpath("clk_reset.py")
        import clk_reset
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1

        for slot, seg in  params.pins.units:         
            if prevSlot != slot:
                print ("%s %s" % ("resetting clk for slot", slot))
                regs = {'kayak': WdspCommon._getKayak(slot)}
                clk_reset.do(regs)
                prevSlot = slot
        pass

    ############################################################################
    @staticmethod
    def save(params):
        """Save command for dig|clk1074"""
#        print ("Received save!")
        saveFile = '0'
        defaults = Params()
        defaults.update('num', 1)
        defaults.update(params)
        num = defaults('num')
        pins = defaults.pins
        format = defaults['format']
        saveFile = params['ofile']
        prevSlot = -1
        saveData = 0x0
        instAddr = [0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18]
        for slot, seg in  params.pins.units: 
            if slot != prevSlot:
                if prevSlot != -1:
                    return False
                if len(params.pins.units) > 1:
                    print ("Can only save for one slot at a time, using first slot in command context.")
                reg = WdspCommon._getKayak(slot)
                for offset in range(num):
                    if 'clk1074' in params['args']:
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | (1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE_OFFSET)))
#                        print ("clk1074 save")
                    elif 'dig' in params['args']:
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | (1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE_OFFSET)))
#                        print ("dig save")
                    else:
                        print ("Specify which DDS data to save (dig|clk1074)")
                        return False
                    try:
                        with open(saveFile, 'w') as f:
                            for addr in instAddr:
                                ClkControl.checkWait(reg) # if busy, wait ~10ms
                                val = ((addr << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE)
                                val |= ((1 << KAYAK.CLK_DDS_INS_Kayak_RW_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_RW_WE) # read transaction
                                reg.write("KAYAK.CLK_DDS_INS_Kayak", val) # select instruction
                                ClkControl.checkWait(reg) # if busy, wait ~10ms
                                data0 = int(reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
                                data1 = int(reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
                                data2 = int(reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
                                data3 = int(reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
                                saveData = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
                                f.write ("address=%s value=%s\n" % (hex(addr),hex(saveData)))
                        print ("Saved to file: %s" % (saveFile))
                        prevSlot = slot
                    except Exception as e:
                        print ("Could not save to file %s because %s" % (saveFile, str(e)))
                        return False
        return True

    ############################################################################
    @staticmethod
    def load(params):
        """Load command for dig|clk1074"""
#        print ("Received load!")
        loadFile = '0'
        defaults = Params()
        defaults.update('num', 1)
        defaults.update(params)
        num = defaults('num')
        pins = defaults.pins
        format = defaults['format']
        loadFile = params['ifile']
        loadData = 0x0

        prevSlot = -1
        for slot, seg in  params.pins.units: 
            if slot != prevSlot:
                reg = WdspCommon._getKayak(slot)
                if 'clk1074' in params['args']:
                    ClkControl.checkWait(reg) # if busy, wait ~10ms
                    reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | (1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE_OFFSET)))
                    ClkControl.checkWait(reg) # if busy, wait ~10ms
        #            print ("clk1074 load")
                elif 'dig' in params['args']:
                    ClkControl.checkWait(reg) # if busy, wait ~10ms
                    reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | (1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE_OFFSET)))
                    ClkControl.checkWait(reg) # if busy, wait ~10ms
        #            print ("dig load")
                else:
                    print ("Specify which DDS data to load (dig|clk1074)")
                    return False
#                if 1:
                try:
                    with open(loadFile, 'r') as f:
                        if f.mode == 'r':
                            contents = f.readlines()
                            for line in contents:
                                foundIndex = 0
                                foundIndex = line.find(";")
                                if foundIndex == 0:
                                    continue
                                elif foundIndex != -1:
                                    splitLine = line[:foundIndex].split(" ", 1)
                                else:
                                    splitLine = line.split(" ", 1)
                                addr = int(splitLine[0].replace("address=",""), 16)
                                dataStr = splitLine[1].replace("value=0x","").strip("\n")
                                if dataStr.find(";") > -1:
                                    dataStr = dataStr[:dataStr.find(";")]
                                data0load = int(dataStr, 16) & KAYAK.CLK_DDS_DATA0_Kayak_DAT
                                data1load = (int(dataStr, 16) >> 16) & KAYAK.CLK_DDS_DATA1_Kayak_DAT
                                data2load = (int(dataStr, 16) >> 32) & KAYAK.CLK_DDS_DATA2_Kayak_DAT
                                data3load = (int(dataStr, 16) >> 48) & KAYAK.CLK_DDS_DATA3_Kayak_DAT
                                reg.write("KAYAK.CLK_DDS_DATA0_Kayak", data0load)
                                reg.write("KAYAK.CLK_DDS_DATA1_Kayak", data1load)
                                reg.write("KAYAK.CLK_DDS_DATA2_Kayak", data2load)
                                reg.write("KAYAK.CLK_DDS_DATA3_Kayak", data3load)
                                reg.write("KAYAK.CLK_DDS_INS_Kayak", ((addr << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
                                ClkControl.checkWait(reg) # if busy, wait ~10ms
                        print ("Loaded file %s for slot %s" % (loadFile, slot))
                        prevSlot = slot
                except Exception as e:
                    print ("Load of file: %s failed with error: %s" % (loadFile, e))
                    return
        return True

    ############################################################################
    @staticmethod
    def peek(params):
        """Peek command for dig|clk1074"""
        if 'gaintable' in params['args']:
            ClkControl.gaintable(params)
        else:
            if len(params['args']) < 2:
                print ("Peek command needs all arguments! See -help")
            else:
                peekAddr = int(params['peek'], 16)
                try:
#                    peekAddr = peekAddr.lstrip("0x")
                    print ("peekAddr: %s" % (hex(peekAddr)))
                    peekAddr = int(peekAddr)                  
                    if peekAddr < 16 or peekAddr > 24:
                        ClkControl.instHelp(params)
                        return
                    else:
                        defaults = Params()
                        defaults.update(params)
                        pins = defaults.pins;
                        prevSlot = -1
                        for slot, seg in  params.pins.units: 
                            if slot != prevSlot:
                                reg = WdspCommon._getKayak(slot)
                                ClkControl.checkWait(reg) # if busy, wait ~10ms
                                if 'clk1074' in params['args']:
                                    reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE))
        #                            print ("clk1074 peek")
                                elif 'dig' in params['args']:
                                    reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE))
        #                            print ("dig peek")
                                else:
                                    print ("Specify which DDS data to peek (dig|clk1074)")
                                    return False
                                reg.write("KAYAK.CLK_DDS_INS_Kayak", ((peekAddr << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
                                ClkControl.checkWait(reg) # if busy, wait ~10ms
                                data0 = reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT
                                data1 = reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT
                                data2 = reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT
                                data3 = reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT
                                print ("Peek Slot %s" %slot)
                                print ("    data0: %s" % hex(data0))
                                print ("    data1: %s" % hex(data1))
                                print ("    data2: %s" % hex(data2))
                                print ("    data3: %s" % hex(data3))
                                prevSlot = slot
                except:
                    print ("Fail")
                    ClkControl.instHelp(params)
                    return

    ############################################################################
    @staticmethod
    def poke(params):
        """Poke command for dig|clk1074"""
        if len(params['args']) < 3:
            print ("Poke command needs all arguments! See -help")
        else:
            pokeAddr = int(params['poke'], 16)
            pokeVal = int(params['args'][2], 16)
            try:
#                pokeAddr = pokeAddr.replace("0x", "")
#                pokeAddr = int(pokeAddr)
                if pokeAddr < 16 or pokeAddr > 24:
                    ClkControl.instHelp(params)
                    return
                else:
                    defaults = Params()
                    defaults.update(params)
                    pins = defaults.pins;
                    prevSlot = -1
                    for slot, seg in  params.pins.units: 
                        if slot != prevSlot:
                            reg = WdspCommon._getKayak(slot)
                            ClkControl.checkWait(reg) # if busy, wait ~10ms
                            if 'clk1074' in params['args']:
                                reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE))
        #                        print ("clk1074 poke")
                            elif 'dig' in params['args']:
                                reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE))
        #                        print ("dig poke")
                            else:
                                print ("Specify which DDS data to poke (dig|clk1074)")
                                return False
                            pokeVal0 = pokeVal & 0xffff
                            pokeVal1 = (pokeVal >> 16) & 0xffff
                            pokeVal2 = (pokeVal >> 32) & 0xffff
                            pokeVal3 = (pokeVal >> 48) & 0xffff
                            reg.write("KAYAK.CLK_DDS_DATA0_Kayak", pokeVal0)
                            reg.write("KAYAK.CLK_DDS_DATA1_Kayak", pokeVal1)
                            reg.write("KAYAK.CLK_DDS_DATA2_Kayak", pokeVal2)
                            reg.write("KAYAK.CLK_DDS_DATA3_Kayak", pokeVal3)
                            reg.write("KAYAK.CLK_DDS_INS_Kayak", ((pokeAddr << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW_WE)) # Write data
                            ClkControl.checkWait(reg) # if busy, wait ~10ms
                            reg.write("KAYAK.CLK_DDS_INS_Kayak", ((pokeAddr << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE)) # Now read back
                            ClkControl.checkWait(reg) # if busy, wait ~10ms
                            data0 = reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT
                            data1 = reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT
                            data2 = reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT
                            data3 = reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT
                            print ("Poke Slot %s" %slot)
                            print ("    data0: %s" % hex(data0))
                            print ("    data1: %s" % hex(data1))
                            print ("    data2: %s" % hex(data2))
                            print ("    data3: %s" % hex(data3))
                            print ("poke on: %s with: %s" % (hex(pokeAddr), hex(pokeVal)))
                            prevSlot = slot
            except:
                    ClkControl.instHelp(params)
                    return

    ############################################################################
    @staticmethod
    def gaintable(params):
        """Gaintable Peek command for dig"""
        prevSlot = -1
        slot = 0
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        ifPeek = 0
        ifPoke = 0
        ifSave = 0
        ifLoad = 0
        peekAddr = 0
        pokeAddr = 0
        pokeVal = 0
        ddsType = ""
        if 'dig' in params['args']:
            ddsType = "dig"
        else:
            print ("Specify which DDS data to use (dig)")
            return False
        if params['peek']:
            peekAddr = int(params['peek'])
            ifPeek = 1
        elif params['poke']:
            pokeAddr = int(params['poke'])
            try:
                pokeVal = int(params['args'][3], 0)
            except:
                print ("Did not receive expected gaintable poke arguments. See -help.")
                return False
            if pokeVal > 15:
                print ("Gaintable poke value has to be between 0x0 and 0xF")
                return
            ifPoke = 1
        elif '--save' in params['options']:
            ifSave = 1
        elif '--load' in params['options']:
            ifLoad = 1
        else:
            try:
                peekAddr = int(params['args'][4])
                ifPeek = 1
            except:
                print ("Did not receive expected gaintable arguments. See -help.")
                return False
        #################### gaintable peek ####################
        if ifPeek == 1:
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = WdspCommon._getKayak(slot)
#                    print ("gaintable peek on: %s" % (peekAddr))
                    if ddsType == "dig":
#                        print ("dig gaintable peek")
                        reg.write("KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak", (peekAddr << KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET))
                        print ("Gaintable peek on address %s is %s for slot %s" % (peekAddr, (reg.read(KAYAK.CLK_DIG_GAIN_TABLE_Kayak) & KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN) << KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN_OFFSET, slot))
                    prevSlot = slot
        #################### gaintable poke ####################
        elif ifPoke == 1:
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = WdspCommon._getKayak(slot)
                    if ddsType == "dig":
#                        print ("dig gaintable poke")
                        reg.write("KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak", (pokeAddr << KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET))
                        reg.write("KAYAK.CLK_DIG_GAIN_TABLE_Kayak", (pokeVal << KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN_OFFSET))
                    print ("Gaintable poke on address %s with value %s for slot %s" % (pokeAddr, pokeVal, slot))
                    prevSlot = slot
        #################### gaintable save ####################
        elif ifSave == 1:
            saveFile = '0'
            saveFile = params['ofile']
            prevSlot = -1
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    if prevSlot != -1:
                        return False
                    if len(params.pins.units) > 1:
                        print ("Can only save for one slot at a time, using first slot in command context.")
                    reg = WdspCommon._getKayak(slot)
                    if ddsType == "dig":
                        reg.write("KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak", (0 << KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET))
                    try:
                        with open(saveFile, 'w') as f:
                            for i in range(0,64):
                                if ddsType == "dig":
                                    f.write ("address=%s value=%s\n" % (i, hex(reg.read(KAYAK.CLK_DIG_GAIN_TABLE_Kayak) & KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN << KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN_OFFSET)))
                        print ("Saved to file: %s" % (saveFile))
                        prevSlot = slot
                    except Exception as e:
                        print ("Could not save to file %s because %s" % (saveFile,str(e)))
                        return False
        #################### gaintable load ####################
        elif ifLoad == 1:
            prevSlot = -1
            loadFile = '0'
            defaults = Params()
            defaults.update('num', 1)
            defaults.update(params)
            num = defaults('num')
            pins = defaults.pins
            format = defaults['format']
            loadFile = params['ifile']
            loadData = 0x0
            print ("Loading gaintable file: %s" % (loadFile))
            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = WdspCommon._getKayak(slot)
                    try:
                        with open(loadFile, 'r') as f:
                            if f.mode == 'r':
                                contents = f.readlines()
                                for line in contents:
                                    foundIndex = 0
                                    foundIndex = line.find(";")
                                    if foundIndex == 0:
                                        continue
                                    elif foundIndex != -1:
                                        splitLine = line[:foundIndex].split(" ", 1)
                                    else:
                                        splitLine = line.split(" ", 1)
                                    addr = int(splitLine[0].replace("address=", ""))
                                    dataStr = int(splitLine[1].replace("value=","").strip("\n"), 16)
#                                    if dataStr.find(";") > -1:
#                                        dataStr = dataStr[:dataStr.find(";")]
                                    if ddsType == "dig":
                                        reg.write("KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak", (addr << KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET))
                                        reg.write("KAYAK.CLK_DIG_GAIN_TABLE_Kayak", ((dataStr & KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN) << KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN_OFFSET))
                        prevSlot = slot
                        print ("Loaded file: %s" % loadFile)
                    except:
                        print ("Could not open file: %s" % loadFile)
                        return False

    ############################################################################
    @staticmethod
    def display(params):
        """display clock module status"""
        prevSlot = -1
        slot = 0
        displayClk1074 = 0
        displayDig = 0
        maxFTW = 1 << 48
        clk1074 = 1 << 30
        digDivisor = 16
        digFactor = maxFTW/float(clk1074 * digDivisor)
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        if 'gaintable' in params['args']:
            ClkControl.gaintableDisplay(params)
        else:
            if 'clk1074' in params['args']:
                displayClk1074 = 1
            if 'dig' in params['args']:
                displayDig = 1
            if displayClk1074 == 0 and displayDig == 0:
                displayClk1074 = 1
                displayDig = 1

            for slot, seg in  params.pins.units: 
                if slot != prevSlot:
                    reg = WdspCommon._getKayak(slot)
                    print ("Slot: %s Clock Module Status" % slot)
                    ClkControl.checkWait(reg) # if busy, wait ~10ms
                    cal_mux = (reg.read("KAYAK.CLK_CAL_MUX_Kayak") & KAYAK.CLK_CAL_MUX_Kayak_SEL) >> KAYAK.CLK_CAL_MUX_Kayak_SEL_OFFSET
        ##################### Clk1074 display table #########################
                    if displayClk1074 == 1:
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((1 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select clk1074 dds
                        reg.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE))
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        data0 = reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT
                        data1 = reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT
                        data2 = reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT
                        data3 = reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT
                        clk1074FTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
                        clk1074_freq = "N/A"
                        if (clk1074FTW != 0.0):
                            clk1074_freq = (10e6 * maxFTW)/clk1074FTW
        ##################### dig display table #########################
                    if displayDig == 1:
                        dig_drive_en      = (reg.read("KAYAK.CLK_DIG_CTRL_Kayak") & KAYAK.CLK_DIG_CTRL_Kayak_DRIVE_EN) >> KAYAK.CLK_DIG_CTRL_Kayak_DRIVE_EN_OFFSET
                        dig_gain_override = (reg.read("KAYAK.CLK_DIG_CTRL_Kayak") & KAYAK.CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE) >> KAYAK.CLK_DIG_CTRL_Kayak_GAIN_OVERRIDE_OFFSET
                        dig_loop_gain     = (reg.read("KAYAK.CLK_DIG_CTRL_Kayak") & KAYAK.CLK_DIG_CTRL_Kayak_LOOP_GAIN) >> KAYAK.CLK_DIG_CTRL_Kayak_LOOP_GAIN_OFFSET
                        dig_speedup       = (reg.read("KAYAK.CLK_DIG_CTRL_Kayak") & KAYAK.CLK_DIG_CTRL_Kayak_SPEEDUP) >> KAYAK.CLK_DIG_CTRL_Kayak_SPEEDUP_OFFSET
                        dig_gain_zero     = (reg.read("KAYAK.CLK_DIG_FREQ_Kayak") & KAYAK.CLK_DIG_FREQ_Kayak_GAIN_ZERO) >> KAYAK.CLK_DIG_FREQ_Kayak_GAIN_ZERO_OFFSET
                        dig_val           = (reg.read("KAYAK.CLK_DIG_FREQ_Kayak") & KAYAK.CLK_DIG_FREQ_Kayak_VAL) >> KAYAK.CLK_DIG_FREQ_Kayak_VAL_OFFSET
                        reg.write("KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak", dig_val << KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET)
                        dig_gain_table    = (reg.read("KAYAK.CLK_DIG_GAIN_TABLE_Kayak") & KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN) >> KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN_OFFSET
                        if dig_drive_en == 1:
                            dig_drive_en = "On"
                        else:
                            dig_drive_en = "Off"
                        if dig_speedup == 1:
                            dig_speedup = "On"
                        else:
                            dig_speedup = "Off"
                        dig_cal_mux = "Disconnected"
                        if cal_mux==2:
                            dig_cal_mux = "Connected"
                        if dig_gain_override==1:
                            dig_gain = dig_loop_gain
                        elif dig_gain_zero==1:
                            dig_gain = 0
                        else:
                            dig_gain = dig_gain_table
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        reg.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE)) # select freq tuning word
                        ClkControl.checkWait(reg) # if busy, wait ~10ms
                        data0 = int(reg.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
                        data1 = int(reg.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
                        data2 = int(reg.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
                        data3 = int(reg.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
                        dig_FTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
                        dig_converter_clock = "N/A"
                        dig_freq = "N/A"
                        if (digFactor != 0.0):
                            dig_converter_clock = dig_FTW/digFactor
                            dig_freq = dig_converter_clock/digDivisor

                        if dig_gain_override == 1:
                            dig_gain_state = "On"
                        else:
                            dig_gain_state = "Off"
                        if dig_gain_zero == 1:
                            dig_gain_zero = "On"
                        else:
                            dig_gain_zero = "Off"
        ##################### print display table #########################
                    tab = " "*2
                    print ("%s%8s%20s%2s%7s%5s%8s%13s%2s%20s%2s%6s%9s%2s%5s%2s%6s%6s%2s" % (tab, "", "", " |", "Drive ", "", "", "", " |", "", " |", "Gain ", "Override", " |", "Gain", " |", "Freq ", "Gain ", " |" ))
                    print ("%s%8s%20s%2s%7s%5s%8s%13s%2s%20s%2s%6s%9s%2s%5s%2s%6s%6s%2s" % (tab, "DDS     ", "Freq(Hz)            ", " |", "Enable", "Gain", "Speedup", "CalMux      ", " |", "ConverterClock(Hz)", " |", "State", "LoopGain", " |", "Zero", " |", "Index", "Table", " |" ))
                    print ("%s%8s%20s%2s%7s%5s%8s%13s%2s%20s%2s%6s%9s%2s%5s%2s%6s%6s%2s" % (tab, "---     ", "--------------------", " |", "------", "----", "-------", "------------", " |", "------------------", " |", "-----", "--------", " |", "----", " |", "-----", "-----", " |" ))
                    if displayClk1074 == 1:
                        print ("%s%8s%20s%2s%7s%5s%8s%13s%2s%20s%2s%6s%9s%2s%5s%2s%6s%6s%2s" % (tab, "Clk1074 ", "{:,.6f}".format(clk1074_freq), " |", "", "", "", "", " |", "", " |", "", "", " |", "", " |", "", "", " |" ))
                    if displayDig == 1:
                        print ("%s%8s%20s%2s%7s%5s%8s%13s%2s%20s%2s%6s%9s%2s%5s%2s%6s%6s%2s" % (tab, "Dig     ", "{:,.6f}".format(dig_freq), " |", dig_drive_en, dig_gain, dig_speedup, dig_cal_mux, " |", "{:,}".format(dig_converter_clock), " |", dig_gain_state, dig_loop_gain, " |", dig_gain_zero, " |", dig_val, dig_gain_table, " |" ))
                    print ()
                    prevSlot = slot
        pass

    ############################################################################
    @staticmethod
    def gaintableDisplay(params):
        """
// Mockup display of the gain table content (from command: wdsp clk dig gaintable -display)
Slot: # XXX Gain Table

Index Gain FreqRangeStart(GHz)
0     val  0
1     val  0.1
2     val  0.2
...   ...  ...
63    val  6.3
"""
#        print ("printing gaintable display")
        prevSlot = -1
        slot = 0
        displayDig = 0
        digGaintableRead = 0
        gaintableType = ""
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        if 'dig' in params['args']:
            displayDig = 1
            gaintableType = "Dig"
        else:
            print ("Specify which DDS gaintable to display (dig)")
            return False
        for slot, seg in  params.pins.units: 
            if slot != prevSlot:
                reg = getRegister()
                reg.setRegisterBus(getKayak(slot))
                print ("Slot: %s Gain Table - %s" % (slot, gaintableType))
                print ("%6s%5s%20s" % ("Index", "Gain", "FreqRangeStart(GHz)"))
                print ("%6s%5s%20s" % ("-----", "----", "-------------------"))
                if displayDig == 1:
                    reg.write("KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak", 0 << KAYAK.CLK_DIG_GAIN_TABLE_P_Kayak_ADR_OFFSET)
                for i in range(0, 64):
                    if displayDig == 1:
                        digGaintableRead = reg.read("KAYAK.CLK_DIG_GAIN_TABLE_Kayak") & KAYAK.CLK_DIG_GAIN_TABLE_Kayak_GAIN
                        print ("%6s%5s%20s" % (i, digGaintableRead, str(i/10) + "." + str(i%10)))
                prevSlot = slot
        pass

    ############################################################################
    @staticmethod
    def dispatch(params):
        """
    clk clk1074                        - commands associated with the clock module clock1074 support (see examples below)
    clk dig                            - commands associated with the clock module dig support (see examples below)

    Examples:
        clk reset                          = reset the clock module to its default state
        clk -display                       = display clock module status
        clk -calmux=off|dig                = set the state of the cal mux control
        clk clk1074|dig freq               = displays the clock frequency setting
        clk clk1074|dig freq -rate=value   = programs the specified clock frequency to value (converter rate in Hz)
        clk clk1074|dig -peek=instr        = read the specified AD9912 registers associated with the instr value
        clk clk1074|dig -poke=instr value  = write the specified AD9912 registers associated with the instr value to the specified value
        clk clk1074|dig -load=file         = load the specified AD9912 registers with instr values from file
        clk clk1074|dig -save=file         = save the specified AD9912 registers and instr values to file
        clk dig gaintable -display         = display the contents of the specified gain table
        clk dig gaintable -peek=addr       = read the contents of the gain table entry at addr
        clk dig gaintable -poke=addr value = write the value to the gain table entry at addr
        clk dig gaintable -load=file       = load the specified gain table with values from file
        clk dig gaintable -save=file       = save the specified gain table to file
        clk dig -gain=value|off            = set the specified clock loop gain (override) to the specified value (0-15) or disable gain override
        clk dig -speedup=off|on            = set the specified clock control to settle slower or faster when the frequency is changed
"""
        if   "reset"     in params['args']:    ClkControl.reset(params)
        elif "reset"     in params['options']: ClkControl.reset(params)
        elif "--display" in params['options']: ClkControl.display(params)
        elif "gaintable" in params['args']:    ClkControl.gaintable(params)
        elif "--calmux"  in params['options']: ClkControl.calmux(params)
        elif "--save"    in params['options']: ClkControl.save(params)
        elif "--load"    in params['options']: ClkControl.load(params)
        elif "--peek"    in params['options']: ClkControl.peek(params)
        elif "--poke"    in params['options']: ClkControl.poke(params)
        elif "freq"      in params['args']:    ClkControl.freq(params)
        elif "dig"       in params['args']:    ClkControl.dig(params)
        else: print ("%s" %(ClkControl.dispatch.__doc__))
        pass

################################################################################
#
registry['commands']['clk'] = ClkControl.dispatch, "Clk commands"
registry['help']['commands']['clk'] = ClkControl.dispatch.__doc__
