#!/usr/bin/python3
import os, sys, re
import datetime
import shlex
from time import sleep
import time
import random
import math

from ..generic import *
from ..generic.utils import int32_t
from ..generic.registry import registry, Registry
from ..generic.decorators import memoized, delegate
from  .pins import Pin, Pins, PinGroup
from  .params import Params
from  .regfile import regfile, RegFile
from  .pins import Pin, Pins, PinGroup
from  .tbus import TesterBus, PRISM, isSim
from  .parser import dispatch, parseRange
from  .dumpers  import *
from  .plotters import *
import warnings
from . import find
import numpy as np
from numpy.fft import rfft as fft
import matplotlib.pyplot as plt
from .peek import peek
from .poke import poke
from ..generic.utils import feng

################################################################################

def clamp(items, min, max):
    "returns list, containing only values that >=min and <max, from entries in items container (either list or set)"
    return [item for item in items if item < max and item >= min]

def convertGain(gain):
    gain_val = 0
    gain = int(round(gain))
    if   gain ==  2: gain_val = 1
    elif gain ==  5: gain_val = 2
    elif gain == 10: gain_val = 3
    ## print " convertGain() - gain: %d, gain_val: %d" % (gain, gain_val)
    return gain_val

def convertGainVal(gain_val):
    gain = 0
    if   gain_val == 0: gain =  1
    elif gain_val == 1: gain =  2
    elif gain_val == 2: gain =  5
    elif gain_val == 3: gain = 10
    ## print " convertGainVal() - gain_val: %d, gain: %d" % (gain_val, gain)
    return gain

################################################################################
# class provides access to DIGITIZER elements
class DIG(mem32):

    ############################################################################
    def __init__(self, pin):
        super(DIG, self).__init__(size=256) #initializes base mem32 class
        self.reg = regfile (pin)

    ############################################################################
    def read(self, addr=0, num=256):
        "reads MEMDAT hydrant"
        self.reg.poke(PRISM.MEMDAT_P,  addr)
        data = np.array(self.reg.read(PRISM.MEMDAT, num), dtype=np.int32)
        return data

    ############################################################################
    def write(self, addr=0, data=[]):
        "writes MEMDAT hydrant"
        self.reg.poke(PRISM.MEMDAT_P,  addr)
        self.reg.write(PRISM.MEMDAT, data)

    ############################################################################
    def waveform1(self, num): #test waveform
        "generate some waveform for debugging purposes"
        x = np.linspace(0, 2 * np.pi, num=num, endpoint=False)
        y = 1.0 * np.sin(num/3 * x) + 2.0 * np.sin(num/6 * x)
        return x, y

    ############################################################################
    def init(self):
        """initializes some hardware"""
        pass

    ############################################################################
    def reset(self):
        """resets some hardware"""
        pass

    ############################################################################
    def start(self):
        """starts capture"""
        ## Stop the DIG channel
        regName = "CPU"
        regValue = PRISM.CPU_TRG_WE | ((2 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
        self.reg.poke(regName, regValue)
        ## if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue)

        ## Clear alarms (if not already done by FPGA when ARM changes from 0 -> 1
        regName = "DSP_CSR"
        regValue = PRISM.DSP_CSR_TRIG_NOARM_ERR | PRISM.DSP_CSR_TRIG_BSY_ERR | PRISM.DSP_CSR_NEXT_TRIG_ERR | PRISM.DSP_CSR_STRT_TRIG_ERR | PRISM.DSP_CSR_STRT | PRISM.DSP_CSR_OVR
        self.reg.poke(regName, regValue)
        ## if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue)

        ## ARM the DIG channel
        regName = "CPU"
        regValue = PRISM.CPU_TRG_WE | ((0 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
        self.reg.poke(regName, regValue)
        ## if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue)

        ## START the DIG channel
        regName = "CPU"
        regValue = PRISM.CPU_TRG_WE | ((1 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
        self.reg.poke(regName, regValue)
        ## if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue)
        pass

    ############################################################################
    def __next__(self):
        """next capture"""
        regName = "CPU"
        regValue = PRISM.CPU_TRG_WE | ((3 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
        self.reg.poke(regName, regValue)
        ## if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue)
        pass

    ############################################################################
    def stop(self):
        """stop capture"""
        ## Stop the DIG channel
        regName = "CPU"
        regValue = PRISM.CPU_TRG_WE | ((2 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
        self.reg.poke(regName, regValue)
        ## if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue)
        pass

    ############################################################################
    @property
    def rate(self):
        """reads sample rate from hardware"""
        regName = "DDSINST"
        regValue = PRISM.DDSINST_INST_WE | (1 << PRISM.DDSINST_RW_OFFSET) & PRISM.DDSINST_RW | 0x14
        self.reg.poke("DDSINST", regValue)
        ## Wait for SPI transaction to complete
        time.sleep(0.002)
        ## if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue)
        ddscsr_value = self.reg.peek("DDSCSR") & 0xFFFFFFFF
        ## if params['verbose'] > 2: print "    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSCSR", ddscsr_value, ddscsr_value)
        ddsdat0_value = self.reg.peek("DDSDAT0") & PRISM.DDSDAT0_DAT
        ## if params['verbose'] > 2: print "    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSDAT0", ddsdat0_value, ddsdat0_value)
        ddsdat1_value = self.reg.peek("DDSDAT1") & PRISM.DDSDAT1_DAT
        ## if params['verbose'] > 2: print "    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSDAT1", ddsdat1_value, ddsdat1_value)
        ddssw_value = (self.reg.peek("DDSSW") & PRISM.DDSSW_SW) >> PRISM.DDSSW_SW_OFFSET
        ## if params['verbose'] > 2: print "    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSSW", ddssw_value, ddssw_value)
        ddr_multiplier = 1.0 if (ddssw_value == 0xA) else 2.0
        dds_ftw = ddsdat0_value | (ddsdat1_value << 32)
        sampleClk = dds_ftw * ddr_multiplier / (2**18)

        glblmode_value = self.reg.peek("GLBLMODE") ## Per segment
        decStage = (glblmode_value & PRISM.GLBLMODE_DEC) >> PRISM.GLBLMODE_DEC_OFFSET
        decRatio = 2**decStage
        sampleRate = sampleClk / decRatio
        ## sampleRate = 100.e6    ## TODO: temp. solution, till DDS readback works
        return 1.0 / sampleRate

    @rate.setter
    def rate(self, value):
        """writes sample rate into hardware"""
        pass

    ############################################################################
    @property
    def smpLen(self):
        """returns number of loaded/captured samples"""
        return  (self.reg.peek(PRISM.SMP_LEN) >> PRISM.SMP_LEN_LEN_OFFSET) & PRISM.SMP_LEN_LEN

    @smpLen.setter
    def smpLen(self, value):
        """writes the number of captured samples (debug purpose only)"""
        self.reg.poke(PRISM.SMP_LEN , (value & PRISM.SMP_LEN_LEN) << PRISM.SMP_LEN_LEN_OFFSET )
        self.reg.poke(PRISM.SMP_LEN_ACTUAL , (value & PRISM.SMP_LEN_ACTUAL_LEN) << PRISM.SMP_LEN_ACTUAL_LEN_OFFSET )
        pass

    ############################################################################
    @property
    def smpLenActual(self):
        """returns number of actual loaded/captured samples"""
        return  (self.reg.peek(PRISM.SMP_LEN_ACTUAL) >> PRISM.SMP_LEN_ACTUAL_LEN_OFFSET) & PRISM.SMP_LEN_ACTUAL_LEN

    @smpLenActual.setter
    def smpLenActual(self, value):
        """writes the number of actual captured samples (for simulator only)"""
        self.reg.poke(PRISM.SMP_LEN_ACTUAL , (value & PRISM.SMP_LEN_ACTUAL_LEN) << PRISM.SMP_LEN_ACTUAL_LEN_OFFSET )
        pass

    ############################################################################
    @property
    def smpAddr(self):
        """returns start address of capture samples"""
        return  (self.reg.peek(PRISM.SMP_ADR) >> PRISM.SMP_ADR_ADR_OFFSET) & PRISM.SMP_ADR_ADR

    @smpAddr.setter
    def smpAddr(self, value):
        """writes start address of samples to capture"""
        self.reg.poke(PRISM.SMP_ADR , (value & PRISM.SMP_ADR_ADR) << PRISM.SMP_ADR_ADR_OFFSET )
        pass

    ############################################################################
    @property
    def smpAvg(self):
        """returns number of samples averaged (UTP Average)"""
        return ((self.reg.peek(PRISM.NUM_AVG) >> PRISM.NUM_AVG_DAT_OFFSET) & PRISM.NUM_AVG_DAT) + 1

    @smpAvg.setter
    def smpAvg(self, value):
        """writes number of samples to average (UTP Average) into hardware"""
        self.reg.poke(PRISM.NUM_AVG, (value & PRISM.NUM_AVG_DAT) << PRISM.NUM_AVG_DAT_OFFSET)
        self.reg.poke(PRISM.NUM_AVG_ACTUAL, (value & PRISM.NUM_AVG_ACTUAL_DAT) << PRISM.NUM_AVG_ACTUAL_DAT_OFFSET)
        pass

    ############################################################################
    @property
    def smpAvgActual(self):
        """returns number of actual samples averaged (UTP Average)"""
        return ((self.reg.peek(PRISM.NUM_AVG_ACTUAL) >> PRISM.NUM_AVG_ACTUAL_DAT_OFFSET) & PRISM.NUM_AVG_ACTUAL_DAT) + 1

    @smpAvgActual.setter
    def smpAvgActual(self, value):
        """writes number of actual samples to average (UTP Average) (for simulator only)"""
        self.reg.poke(PRISM.NUM_AVG_ACTUAL, (value & PRISM.NUM_AVG_ACTUAL_DAT) << PRISM.NUM_AVG_ACTUAL_DAT_OFFSET)
        pass

    ############################################################################
    @property
    def smpLoop(self):
        """returns number of loop count"""
        return  (self.reg.peek(PRISM.LOOP_CNT) >> PRISM.LOOP_CNT_CNT_OFFSET) & PRISM.LOOP_CNT_CNT

    @smpLoop.setter
    def smpLoop(self, value):
        """writes the number of loop to capture"""
        self.reg.poke(PRISM.LOOP_CNT , (value & PRISM.LOOP_CNT_CNT) << PRISM.LOOP_CNT_CNT_OFFSET )
        self.reg.poke(PRISM.LOOP_CNT_ACTUAL , (value & PRISM.LOOP_CNT_ACTUAL_CNT) << PRISM.LOOP_CNT_ACTUAL_CNT_OFFSET )
        pass

    ############################################################################
    @property
    def smpLoopActual(self):
        """returns number of actual loop count"""
        return  (self.reg.peek(PRISM.LOOP_CNT_ACTUAL) >> PRISM.LOOP_CNT_ACTUAL_CNT_OFFSET) & PRISM.LOOP_CNT_ACTUAL_CNT

    @smpLoopActual.setter
    def smpLoopActual(self, value):
        """writes the number of actual loop count (for simulator only)"""
        self.reg.poke(PRISM.LOOP_CNT_ACTUAL , (value & PRISM.LOOP_CNT_ACTUAL_CNT) << PRISM.LOOP_CNT_ACTUAL_CNT_OFFSET )
        pass

    ############################################################################
    @property
    def smpGain(self):
        """returns gain of captured samples"""
        return (self.reg.peek(PRISM.DIG_REL) >> PRISM.DIG_REL_GAIN_CTL_RESET) & PRISM.DIG_REL_GAIN_CTL

    @smpGain.setter
    def smpGain(self, value):
        """writes the gain for the captured samples (debug purpose only)"""
        regValue = PRISM.DIG_REL_GAIN_CTL_WE | ((convertGain(value) << PRISM.DIG_REL_GAIN_CTL_OFFSET) & PRISM.DIG_REL_GAIN_CTL)
        self.reg.poke(PRISM.DIG_REL, regValue)
        pass


################################################################################
#
class API:

    ############################################################################
    @staticmethod
    def loadWaveform(params):
        header = None
        smpLen = None
        rate   = None
        yScale = PRISM.MEMDAT_DAT_LSB

        #opens file, specified with option --load=file and reads it line by line.
        #throws exception if file does not exist or on any error including text conversion to int or float values,
        #there is no needs to put it in try/catch block - python traceback would be more informative than any custom made catch.

        #number of samples  is specified  in file as "size = xxx", the value will be loaded in smpLen variable
        #sample rate is specified  in file as "sample_interval = xxx;", the value will be loaded in rate variable
        #lines like "-1.472437400000e+00;    !24" are the samples itself followed by !sampleNo. These will be loaded and scaled according to PRISM.MEMDAT_DAT_LSB value into yArray variable (list)

        with open(params['ifile']) as f:
            for line in f:
                if header == None : #look for header /* AWAV File */
                    match = re.search("\s*(/\*\s*AWAV\s*File\s*\*/)\s*", line)
                    if match:
                        header = match.group(1)

                if header == None : #look for header * AWAV File
                    match = re.search("\s*(\s*AWAV\s*File\s*)\s*", line)
                    if match:
                        header = match.group(1)

                if rate == None : #look for string "sample_interval  = float_value;
                    match = re.search("\s*sample_interval\s*=\s*(.*);", line)
                    if match:
                        rate = float (match.group(1))
                        #here rate can be checked on supported by hardware value.

                if smpLen == None : #look for string "size  = int_value
                    match = re.search("\s*size\s*=\s*(\d+)", line)
                    if match:
                        smpLen = int (match.group(1))
                        #here smpLen can be checked on valid value. strictly speaking it should be less than memory allocated by driver for waveform,
                        yArray = [0]*smpLen;

                match = re.search("(.+);\s*\!(\d+)", line)  #check for string "float_value; !int_value".  int_value == no of samples.
                if match:
                    floatValue  = float(match.group(1))
                    #here floatValue can be checked on supported by hardware value.
                    intValue = int(floatValue / yScale)  # TODO use scale method, I don't remember how to use the function
                    sampleNo = int(match.group(2))
                    yArray[sampleNo] = intValue

        #in a case: for debugging
        #print header
        #print rate, smpLen
        #print yArray

        if smpLen == None or header == None:
            print("The %s file has no samples or is not a valid awav file." % params['ifile'])
            return

        resources, step, text = find.resources("SMP_ADR")
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing SMP_ADR, same pins are for MEMDAT hydrant,
        pins = [pins[0]] # load only on the first filtered pin, comment the line if it is supposed to be loaded on all pins
        for pin in pins:
            dig = DIG(pin)     # DIG object - API (wrapper) for accessing DIGITAZER resources.
            dig.rate  = rate   # dig.rate - a set method, supposed to write some register(s) to set sample rate, empty for now
            if '--addr' in params['options']:
                dig.smpAddr(params['addr'])

            dig.smpLen  = len(yArray)   #dig.smpLen - a set method, that writes  PRISM.SMP_LEN register
            dig.smpAvg  = 1             #dig.smpAvg - a set method, that writes  PRISM.SMP_AVG register
            dig.write(dig.smpAddr, yArray) #loads yArray into PRISM.MEMDAT hydrant. The loading does not update PRISM.SMP_ADR register, instead, it uses it's value as a base address for loading waveform on a given pin.


    ############################################################################
    @staticmethod
    def loadWaveform1(params):
        defaults = Params();
        defaults.update('st', 0)
        defaults.update('num', 128)
        defaults.update(params)
        st  = defaults['st']
        num = defaults['num']

        resources, step, text = find.resources("SMP_ADR")
        pins = params.pins.filter(channels=resources, step=step)
        pins = [pins[0]] # only first pin
        for pin in pins:
            dig = DIG(pin)

            yScale = PRISM.MEMDAT_DAT_LSB
            xScale = dig.rate

            if '--rate' in params['options']:
                xScale = params['rate']

            xArray, yArray = dig.waveform1(num)
            yArray = np.array(np.around((yArray / yScale)), dtype=np.int32).tolist()

            dig.smpAddr = st;
            dig.smpLen  = num;          #dig.smpLen - a set method, that writes  PRISM.SMP_LEN register
            dig.smpAvg  = 1             #dig.smpAvg - a set method, that writes  PRISM.SMP_AVG register
            dig.write(st, yArray)

    ############################################################################
    @staticmethod
    def displaySamples(params):
        resources, step, text = find.resources("SMP_ADR")
        pins = params.pins.filter(channels=resources, step=step)
        pin = pins[0]

        dig = DIG(pin);

        smpGain = dig.smpGain
        yScale = 2.0 * PRISM.MEMDAT_DAT_LSB / convertGainVal(smpGain)
        xScale = dig.rate

        smpAddr    =  dig.smpAddr
        smpLen     =  dig.smpLen
        smpLenAct  =  dig.smpLenActual
        smpAvg     =  dig.smpAvg
        smpAvgAct  =  dig.smpAvgActual
        smpLoop    =  dig.smpLoop
        smpLoopAct =  dig.smpLoopActual
        ## if smpLen == 0: smpLen = 1
        ## if smpLenAct == 0: smpLenAct = 1
        if smpAvg == 0: smpAvg = 1
        if smpAvgAct == 0: smpAvgAct = 1
        if smpLoop == 0: smpLoop = 1
        if smpLoopAct == 0: smpLoopAct = 1
        if params['verbose'] > 0: print("smpAddr: %d, smpLen: %d, smpLenAct: %d, smpAvg: %d, smpAvgAct: %d, smpLoop: %d, smpLoopAct: %d" % (smpAddr, smpLen, smpLenAct, smpAvg, smpAvgAct, smpLoop, smpLoopAct))
        smpLoopAct = smpLoopAct - 1

        if '--rate' in params['options']:
            xScale = params['rate']
##        if '--st' in params['options']:
##            smpAddr = params['st']
##        if '--sp' in params['options']:
##            smpLen = params['sp'] - smpAddr
##        if '--num' in params['options']:
##            smpLen = params['num']

        if not smpLoopAct and not smpLenAct: print('No samples have been taken yet (LOOP_CNT_ACTUAL = 1, SMP_LEN_ACTUAL = 0).')
        else:
            yArray = (np.array(dig.read(smpAddr, smpLen*smpLoopAct + smpLenAct), dtype=np.int32))
            xArray = np.array(list(range(smpLen*smpLoopAct + smpLenAct)));

            if 'hex' == params['format'] or 'hexadecimal' == params['format']:
                yArray = yArray & 0xFFFFFFFF
                x = 'SampleNo', '', xArray
                y = 'Value', '', yArray
            elif 'raw' == params['format'] or 'decimal' == params['format'] :
                yArray = yArray
                x = 'SampleNo', '', xArray
                y = 'Value', '', yArray
            else:
                yArray = yArray * yScale
                xArray = xArray * xScale

            if params['average']:
                yArray /= smpAvg

            if params['range']:
                selectedSamples = clamp(parseRange(params['range'], 0, 1, smpLen*smpLoopAct + smpLenAct), 0, smpLen*smpLoopAct + smpLenAct)
                yArray = yArray[selectedSamples]
                xArray = xArray[selectedSamples]

            if '--fft' in params['options']:
                yArray = abs(fft(yArray)) * 2. / len(yArray)
                frequencyStep = 1/max(xArray)/2/ len(xArray)

                x = 'Frequency', 'Hz', np.array(list(range(len(yArray)))) * frequencyStep
                y = 'Voltage', 'V', yArray

            else:
                x = 'Time', 's', xArray
                y = 'Voltage', 'V', yArray

            dumpSamples(x, y, params)

    ############################################################################
    @staticmethod
    def plotSamples(params):
        resources, step, text = find.resources("SMP_ADR")
        pins = params.pins.filter(channels=resources, step=step)
        pin = pins[0]

        dig = DIG(pin);

        smpGain = dig.smpGain
        yScale = 2.0 * PRISM.MEMDAT_DAT_LSB / convertGainVal(smpGain)
        xScale = dig.rate
        if '--rate' in params['options']:
            xScale = params['rate']
        if 'hex' == params['format'] or 'hexadecimal' == params['format'] or 'raw' == params['format']:
            yScale = 1
            xScale = 1

        smpAddr    =  dig.smpAddr
        smpLen     =  dig.smpLen
        smpLenAct  =  dig.smpLenActual
        smpAvg     =  dig.smpAvgActual
        smpAvgAct  =  dig.smpAvgActual
        smpLoop    =  dig.smpLoop
        smpLoopAct =  dig.smpLoopActual
        ## if smpLen == 0: smpLen = 1
        ## if smpLenAct == 0: smpLenAct = 1
        if smpAvg == 0: smpAvg = 1
        if smpAvgAct == 0: smpAvgAct = 1
        if smpLoop == 0: smpLoop = 1
        if smpLoopAct == 0: smpLoopAct = 1
        if params['verbose'] > 0: print("smpAddr: %d, smpLen: %d, smpLenAct: %d, smpAvg: %d, smpLoop: %d, smpLoopAct: %d" % (smpAddr, smpLen, smpLenAct, smpAvg, smpLoop, smpLoopAct))
        smpLoopAct = smpLoopAct - 1

        if not smpLoopAct and not smpLenAct: print('No samples have been taken yet (LOOP_CNT_ACTUAL = 1, SMP_LEN_ACTUAL = 0).')
        else:
            yArray = (np.array(dig.read(smpAddr, smpLen*smpLoopAct + smpLenAct), dtype=np.int32))
            xArray = np.array(list(range(smpLen*smpLoopAct + smpLenAct)));

            yArray = yArray * yScale
            xArray = xArray * xScale

            if params['average']:
                yArray /= smpAvg

            if params['range']:
                selectedSamples = clamp(parseRange(params['range'], 0, 1, smpLen*smpLoopAct + smpLenAct), 0, smpLen*smpLoopAct + smpLenAct)
                yArray = yArray[selectedSamples]
                xArray = xArray[selectedSamples]

            if '--fft' in params['options']:
                yArray = abs(fft(yArray)) * 2. / len(yArray)
                frequencyStep = 1/max(xArray)/2/ len(xArray)

                x = 'Frequency', 'Hz', np.array(list(range(len(yArray)))) * frequencyStep
                y = 'Voltage', 'V', yArray

                options = rdict()
                options['plot']['title'] = 'Spectrum of sample memory (MEMDAT)'
                options['plot']['decription'] = ''
                options['plot']['type'] = 'vlines'

            else:
                if 'hex' == params['format'] or 'hexadecimal' == params['format'] or 'raw' == params['format'] or 'decimal' == params['format'] :
                    x = 'Samples', None, xArray
                    y = 'Number', None, yArray
                else:
                    x = 'Time', 's', xArray
                    y = 'Voltage', 'V', yArray
                options = rdict()
                options['plot']['title'] = 'Sample memory (MEMDAT)'
                options['plot']['decription'] = ''
                options['plot']['type'] = 'plot'
            plotSamples(x, y, params, options)


    ############################################################################
    @staticmethod
    def vcm1(params):
        if len(params['args']) < 3:
            params.args = [ "peek", "DIG_VCM_DAC_REF1" ]
            peek(params)
            return
        else:
            voltage = float(params['args'][2])
            regValue = scale(voltage, a0=0, a1=1.0/PRISM.DIG_VCM_DAC_REF1_VAL_LSB, q=16, signed=True) & PRISM.DIG_VCM_DAC_REF1_VAL
            ## print "voltage: %f, regValue: 0x%04x (%d)" % (voltage, regValue, regValue)
            params.args = [ "poke", "DIG_VCM_DAC_REF1", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

    ############################################################################
    @staticmethod
    def vcm2(params):
        if len(params['args']) < 3:
            params.args = [ "peek", "DIG_VCM_DAC_REF2" ]
            peek(params)
            return
        else:
            voltage = float(params['args'][2])
            regValue = scale(voltage, a0=0, a1=1.0/PRISM.DIG_VCM_DAC_REF2_VAL_LSB, q=16, signed=True) & PRISM.DIG_VCM_DAC_REF2_VAL
            ## print "voltage: %f, regValue: 0x%04x (%d)" % (voltage, regValue, regValue)
            params.args = [ "poke", "DIG_VCM_DAC_REF2", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

    ############################################################################
    @staticmethod
    def dds(params):
        ## Step A: Update the DDS setting (if required)
        if len(params['args']) > 2:
            maxDecimation = 256
            minSampleRate = 200e6 / maxDecimation
            maxSampleRate = 400e6
            sampleRate = float(params['args'][2])
            if sampleRate > maxSampleRate or sampleRate < minSampleRate:
                print("Invalid DDS SampleRate: %g supplied. Valid range is Min: %g, Max: %g" % (sampleRate, minSampleRate, maxSampleRate))
                return

            decRatio = 400e6 / sampleRate
            if   decRatio <   2: decRatio =   1
            elif decRatio <   4: decRatio =   2
            elif decRatio <   8: decRatio =   4
            elif decRatio <  16: decRatio =   8
            elif decRatio <  32: decRatio =  16
            elif decRatio <  64: decRatio =  32
            elif decRatio < 128: decRatio =  64
            elif decRatio < 256: decRatio = 128
            else:                decRatio = 256
            decStages = (int)(math.floor(math.log10(decRatio) / math.log10(2)))
            sampleClk = sampleRate * decRatio

            dds_ftw = (int)(sampleClk * (2**18) / (1 if sampleClk <= 230e6 else 2))   ## divide by 2 (for sampleClk > 230e6 as it uses DDR (dual edge) else SDR (single edge)
            ddsdat0_value = (dds_ftw >>  0) & PRISM.DDSDAT0_DAT
            ddsdat1_value = (dds_ftw >> 32) & PRISM.DDSDAT1_DAT
            ddsinst_value = PRISM.DDSINST_INST_WE | (0 << PRISM.DDSINST_RW_OFFSET) & PRISM.DDSINST_RW | 0x14
            ddssw_value   = PRISM.DDSSW_SW_WE | (((0x00A if sampleClk <= 230e6 else 0x029 if sampleClk <= 300e6 else 0x019) << PRISM.DDSSW_SW_OFFSET) & PRISM.DDSSW_SW)

            if params['verbose'] > 0: print("SampleRate: %g results in SampleClock: %g, DecRatio (Stages): %d (%d)" % (sampleRate, sampleClk, decRatio, decStages))
            if params['verbose'] > 0: print("    ddsinst: 0x%08x, ddsdat1: 0x%08x, ddsdat0: 0x%08x, ddssw: 0x%08x" % (ddsinst_value, ddsdat1_value, ddsdat0_value, ddssw_value))

            ## Build slot pin list for param.pins
            pins_s = registry['groups']['d1'].filter(slots=params.pins.slots)
            for pin_s in pins_s:
                ## Build segment list for current pins slot
                pins_d = registry['groups']['d'].filter(slots=pin_s.slot, channels=8)
                ## Build user pins for current slot from param.pins
                pins_p = params.pins.filter(slots=pin_s.slot)

## Some of the steps below are commented out based on discussion with Rich L. and in sync with programDDS() of digprism.cpp
##                ## Step 1: Need to disable DSP domain (across all segments of slot)
##                for pin_d in pins_d:
##                    reg = regfile(pin_d)
##                    regName = "RST"
##                    regValue = PRISM.RST_DSP_CLK_ENA_WE | ((0 << PRISM.RST_DSP_CLK_ENA_OFFSET) & PRISM.RST_DSP_CLK_ENA)
##                    reg.poke(regName, regValue)
##                    if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_d.name, pin_d.site, pin_d.slot, pin_d.seg, pin_d.channel, regName, regValue, regValue)

                ## Step 2 : Reset to default state for switches and filter for DDSSW (on Seg1)
                reg = regfile(pin_s)
                regName = "DDSSW"
                regValue = PRISM.DDSSW_SW_WE | ((PRISM.DDSSW_SW_RESET << PRISM.DDSSW_SW_OFFSET) & PRISM.DDSSW_SW)
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_s.name, pin_s.site, pin_s.slot, pin_s.seg, pin_s.channel, regName, regValue, regValue))

                ## Step 3 : power down / wake-up ADCs (across all segments of slot)
                for pin_d in pins_d:
                    reg = regfile(pin_d)
                    regName = "GLBLMODE"
                    regValue = (PRISM.GLBLMODE_ADCLS_PWD_WE | ((3 << PRISM.GLBLMODE_ADCLS_PWD_OFFSET) & PRISM.GLBLMODE_ADCLS_PWD) |
                                PRISM.GLBLMODE_DEC_WE       | ((decStages << PRISM.GLBLMODE_DEC_OFFSET) & PRISM.GLBLMODE_DEC))
                    reg.poke(regName, regValue)
                    if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_d.name, pin_d.site, pin_d.slot, pin_d.seg, pin_d.channel, regName, regValue, regValue))

##                ## Step 4: Reset (1 -> 0) the ADCHSCSR (on user supplied pins)
##                for pin_p in pins_p:
##                    regName = "ADCHSCSR"
##                    regValue = PRISM.ADCHSCSR_RST_WE | ((1 << PRISM.ADCHSCSR_RST_OFFSET) & PRISM.ADCHSCSR_RST)
##                    reg.poke(regName, regValue)
##                    if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_p.name, pin_p.site, pin_p.slot, pin_p.seg, pin_p.channel, regName, regValue, regValue)

##                    regValue = PRISM.ADCHSCSR_RST_WE | ((0 << PRISM.ADCHSCSR_RST_OFFSET) & PRISM.ADCHSCSR_RST)
##                    reg.poke(regName, regValue)
##                    if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_p.name, pin_p.site, pin_p.slot, pin_p.seg, pin_p.channel, regName, regValue, regValue)

                ## Step 5: program DDS tunning word (DDSDAT0, DDSDAT1, DDSINST, DDSSW) (on Seg1)
                reg = regfile(pin_s)

                regName = "DDSDAT0"
                regValue = ddsdat0_value
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_s.name, pin_s.site, pin_s.slot, pin_s.seg, pin_s.channel, regName, regValue, regValue))

                regName = "DDSDAT1"
                regValue = ddsdat1_value
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_s.name, pin_s.site, pin_s.slot, pin_s.seg, pin_s.channel, regName, regValue, regValue))

                regName = "DDSINST"
                regValue = ddsinst_value
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_s.name, pin_s.site, pin_s.slot, pin_s.seg, pin_s.channel, regName, regValue, regValue))

                regName = "DDSSW"
                regValue = ddssw_value
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_s.name, pin_s.site, pin_s.slot, pin_s.seg, pin_s.channel, regName, regValue, regValue))

##                ## Step 6 : Need to enable DSP domain (across all segments of slot)
##                for pin_d in pins_d:
##                    regName = "RST"
##                    regValue = PRISM.RST_DSP_CLK_ENA_WE | ((1 << PRISM.RST_DSP_CLK_ENA_OFFSET) & PRISM.RST_DSP_CLK_ENA)
##                    reg.poke(regName, regValue)
##                    if params['verbose'] > 2: print "    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin_d.name, pin_d.site, pin_d.slot, pin_d.seg, pin_d.channel, regName, regValue, regValue)

                pass
            pass

        ## Step B: Display the DDS setting
        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[2] + 1))
        tab = " "*4
        pin_format = '%s%*s%5s%5s%4s%4s %*s %12s%12s%18s%20s%18s' ## (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, dds1, dds0, sampClk, decimation, sampRate)
        print(pin_format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource",    "DDSDAT1",    "DDSDAT0",     "Sample Clock", "Decim Stages/Ratio",      "Sample Rate"))
        print(pin_format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------", "----------", "----------", "----------------", "------------------", "----------------"))

        ## Step B-1: Go though unique slots and reads their DDS setting
        ddsdict = rdict()
        d1_pins = registry['groups']['d1'].filter(slots=params.pins.slots)
        for pin in d1_pins:
            reg = regfile(pin)
            reg.poke("DDSINST", PRISM.DDSINST_INST_WE | (1 << PRISM.DDSINST_RW_OFFSET) & PRISM.DDSINST_RW | 0x14)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSINST", PRISM.DDSINST_INST_WE | (1 << PRISM.DDSINST_RW_OFFSET) & PRISM.DDSINST_RW | 0x14, PRISM.DDSINST_INST_WE | (1 << PRISM.DDSINST_RW_OFFSET) & PRISM.DDSINST_RW | 0x14))
            ## Wait for SPI transaction to complete
            time.sleep(0.002)
            ddscsr_value = reg.peek("DDSCSR") & 0xFFFFFFFF
            if params['verbose'] > 2: print("    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSCSR", ddscsr_value, ddscsr_value))
            ddsdat0_value = reg.peek("DDSDAT0") & PRISM.DDSDAT0_DAT
            if params['verbose'] > 2: print("    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSDAT0", ddsdat0_value, ddsdat0_value))
            ddsdat1_value = reg.peek("DDSDAT1") & PRISM.DDSDAT1_DAT
            if params['verbose'] > 2: print("    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSDAT1", ddsdat1_value, ddsdat1_value))
            ddssw_value = (reg.peek("DDSSW") & PRISM.DDSSW_SW) >> PRISM.DDSSW_SW_OFFSET
            if params['verbose'] > 2: print("    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "DDSSW", ddssw_value, ddssw_value))
            ddr_multiplier = 1.0 if (ddssw_value == 0xA) else 2.0

            dds_ftw = ddsdat0_value | (ddsdat1_value << 32)
            sampleClk = dds_ftw * ddr_multiplier / (2**18)
            ddsdict[pin.slot]['DDSDAT0'] = "0x%08x" % ddsdat0_value
            ddsdict[pin.slot]['DDSDAT1'] = "0x%08x" % ddsdat1_value
            ddsdict[pin.slot]['SampleClk'] = sampleClk
            if params['verbose'] > 0: print('%s%*s%5s%5s%4s%4s %*s >>>> Read DDSDAT0 = 0x%08x, DDSDAT1 = 0x%08x <<<<' % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, ddsdat0_value, ddsdat1_value))

        ## Step B-2: Go though unique pins and reads their Per segment/pin information
        resources, step, text = find.resources("ADCHSCSR") ## filter DIG pins
        pins = params.pins.filter(channels=resources, step=step)
        for pin in pins:
            reg = regfile(pin)
            glblmode_value = reg.peek("GLBLMODE") ## Per segment
            if params['verbose'] > 2: print("    peek(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, "GLBLMODE", glblmode_value, glblmode_value))
            decStage = (glblmode_value & PRISM.GLBLMODE_DEC) >> PRISM.GLBLMODE_DEC_OFFSET
            decRatio = 2**decStage
            sampleRate = ddsdict[pin.slot]['SampleClk'] / decRatio

            ddsdat0_value_str = ddsdict[pin.slot]['DDSDAT0']
            ddsdat1_value_str = ddsdict[pin.slot]['DDSDAT1']
            decimation_str = "%5d/%5d" % (decStage, decRatio)
            sampleClk_str = feng(ddsdict[pin.slot]['SampleClk'], format='{0:10.6f}', unit='Hz')
            sampleRate_str = feng(sampleRate, format='{0:10.6f}', unit='SPS')
            print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, ddsdat1_value_str, ddsdat0_value_str, sampleClk_str, decimation_str, sampleRate_str))
        pass

    ############################################################################
    @staticmethod
    def setup(params):
        smpLen = 0
        if '--num' in params['options']:
            smpLen = params['num']
        utpCnt = 0
        if '--utp' in params['options']:
            utpCnt = params['utp']
        loopCnt = 0
        if '--loop' in params['options']:
            loopCnt = params['loop']
        gain = 0
        if '--gain' in params['options']:
            gain = params['gain']
        if params['verbose'] > 2: print("    dig setup with samLen=%d, utpCnt=%d, loopCnt=%d, gain=%d" % (smpLen, utpCnt, loopCnt, gain))

        ## Step 1 : Update the setup (if required)
        if smpLen > 0 or utpCnt > 0 or loopCnt > 0 or gain > 0:
            resources, step, text = find.resources("CPU")
            pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing SMP_ADR, same pins are for MEMDAT hydrant,
            for pin in pins:
                reg = regfile(pin)

                ## Stop the DIG channel
                regName = "CPU"
                regValue = PRISM.CPU_TRG_WE | ((2 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

                ## Program DIG_REL Gain (1x, 2x, 5x, 10x)
                if gain > 0:
                    regName = "DIG_REL"
                    regValue = PRISM.DIG_REL_GAIN_CTL_WE | ((convertGain(gain) << PRISM.DIG_REL_GAIN_CTL_OFFSET) & PRISM.DIG_REL_GAIN_CTL)
                    reg.poke(regName, regValue)
                    if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

                ## Program UTP average (NUM_AVG)
                if utpCnt > 0:
                    regName = "NUM_AVG"
                    regValue = (((utpCnt - 1) << PRISM.NUM_AVG_DAT_OFFSET) & PRISM.NUM_AVG_DAT)
                    reg.poke(regName, regValue)
                    if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

                ## Program number of samples (SMP_LEN)
                if smpLen > 0:
                    regName = "SMP_LEN"
                    regValue = ((smpLen << PRISM.SMP_LEN_LEN_OFFSET) & PRISM.SMP_LEN_LEN)
                    reg.poke(regName, regValue)
                    if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

                ## Program loop count (LOOP_CNT)
                if loopCnt > 0:
                    regName = "LOOP_CNT"
                    regValue = ((loopCnt << PRISM.LOOP_CNT_CNT_OFFSET) & PRISM.LOOP_CNT_CNT)
                    reg.poke(regName, regValue)
                    if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

                ## Program decimation ratio/stages (GLBLMODE)
                ## Programmed as part of DDS SampleRate

                ## Start the DIG channel
                regName = "CPU"
                regValue = PRISM.CPU_START_TRG_WE | ((0 << PRISM.CPU_START_TRG_OFFSET) & PRISM.CPU_START_TRG)
                reg.poke(regName, regValue)
                if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
                pass
            pass

        ## Step 2 : Display the setup
        pin_format = '%s%*s%5s%5s%4s%4s %*s  %10s  %10s  %10s  %30s' ## (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName)
        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[2] + 1))
        tab = " "*4

        print((pin_format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen,            "Resource", "NumSamples",  "NumUTPAvg",    "LoopCnt",                       "DIG_REL")))
        print((pin_format % (tab, nameLen, "----","----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), "----------", "----------", "----------", "------------------------------")))

        resources, step, text = find.resources("CPU")
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing DIG registers
        for pin in pins:
            reg = regfile(pin)

            samp_len_value = reg.peek("SMP_LEN") & PRISM.SMP_LEN_LEN
            num_avg_value  = reg.peek("NUM_AVG") & PRISM.NUM_AVG_DAT
            loop_cnt_value = reg.peek("LOOP_CNT") & PRISM.LOOP_CNT_CNT
            dig_rel_value  = reg.peek("DIG_REL")

            if params['format'] == 'hexadecimal' or params['format'] == 'raw':
                samp_len_str = "0x%08x" % (samp_len_value)
                num_avg_str  = "0x%08x" % (num_avg_value)
                loop_cnt_str = "0x%08x" % (loop_cnt_value)
                dig_rel_str  = "0x%08x" % (dig_rel_value)
                pass
            else:
                samp_len_str = "%d" % (samp_len_value)
                num_avg_str  = "%d" % (num_avg_value + 1)
                loop_cnt_str = "%d" % (loop_cnt_value)
                dig_rel_str  = "BAL="
                dig_rel_str  += " True" if (dig_rel_value & PRISM.DIG_REL_VCM_BAL) else "False"
                dig_rel_str  += ", TERM="
                dig_rel_str  += " True" if (dig_rel_value & PRISM.DIG_REL_TERM) else "False"
                dig_rel_str  += ", GAIN="
                dig_rel_gain_ctrl_value = (dig_rel_value & PRISM.DIG_REL_GAIN_CTL) >> PRISM.DIG_REL_GAIN_CTL_OFFSET
                dig_rel_str  += " 1x" if (dig_rel_gain_ctrl_value == 0) else " 2x" if (dig_rel_gain_ctrl_value == 1) else " 5x"  if (dig_rel_gain_ctrl_value == 2) else "10x"
                pass
            print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, samp_len_str, num_avg_str, loop_cnt_str, dig_rel_str))
        pass

    ############################################################################
    @staticmethod
    def status(params):
        params.args = [ "peek", "DSP_CSR", "LOOP_CNT_ACTUAL", "SMP_LEN_ACTUAL", "NUM_AVG_ACTUAL" ]
        peek(params)
        pass

    ############################################################################
    @staticmethod
    def start(params):
        resources, step, text = find.resources("CPU")  ## same for "DSP_CSR"
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing SMP_ADR, same pins are for MEMDAT hydrant,
        for pin in pins:
            reg = regfile(pin)

            ## Stop the DIG channel
            regName = "CPU"
            regValue = PRISM.CPU_TRG_WE | ((2 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

            ## Clear alarms (if not already done by FPGA when ARM changes from 0 -> 1
            regName = "DSP_CSR"
            regValue = PRISM.DSP_CSR_TRIG_NOARM_ERR | PRISM.DSP_CSR_TRIG_BSY_ERR | PRISM.DSP_CSR_NEXT_TRIG_ERR | PRISM.DSP_CSR_STRT_TRIG_ERR | PRISM.DSP_CSR_STRT | PRISM.DSP_CSR_OVR
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

            ## ARM the DIG channel
            regName = "CPU"
            regValue = PRISM.CPU_TRG_WE | ((0 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

            ## START the DIG channel
            regName = "CPU"
            regValue = PRISM.CPU_TRG_WE | ((1 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
        pass

    ############################################################################
    @staticmethod
    def next(params):
        resources, step, text = find.resources("CPU")
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing CPU
        for pin in pins:
            reg = regfile(pin)

            ## NEXT the DIG channel
            regName = "CPU"
            regValue = PRISM.CPU_TRG_WE | ((3 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
        pass

    ############################################################################
    @staticmethod
    def stop(params):
        resources, step, text = find.resources("CPU")
        pins = params.pins.filter(channels=resources, step=step) # filters pins valid for accessing CPU
        for pin in pins:
            reg = regfile(pin)

            ## Stop the DIG channel
            regName = "CPU"
            regValue = PRISM.CPU_TRG_WE | ((2 << PRISM.CPU_TRG_OFFSET) & PRISM.CPU_TRG)
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%-12s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))
        pass

    ############################################################################
    @staticmethod
    def dispatch(params):
        """
    dig dump [options]             - Displays MEMDAT samples memory
             --comma               - Displays in comma separated spreadsheet.
             --columns=<n>         - Displays the samples in n columns.
             --format=             - Controls notation. Arguments are: raw, engineering, general, hexadecimal, scientific, awav.
             --range=first:last    - Specifies range of samples to display
        --load=file                - Loads samples from file into MEMDAT hydrant. File should be in awav fromat.
        --plot
        --fft                      - can be used with dump or plot, displays fft of captured samples  instead of samples themselves
    dig vcm | vcm1 [<float>]       - Display [Set <float>] the DIG_VCM_DAC_REF1 (used for Vcm mode = Internal DAC)
    dig vcm2 [<float>]             - Display [Set <float>] the DIG_VCM_DAC_REF2 (used for Vcm mode = Ground)
    dig dds  [<float>]             - Display [Set <float>] DDS sample rate
    dig setup [--utp=<int>] [--num=<int>] [--loop=<int>] - To setup DIG for optional \"num\" samples, optional \"utp\" averages and optional \"loop\" loops
    dig start | stop | next        - To generate CPU based start, stop, next event for the DIG channel based on last setup

Examples:
    prism dig dump  --format=scientific --columns=1 --comma      # a csv format, good for importing into excel
    prism dig dump  --format=awav                                # output captured samples in awav format
    prism dig dump  --format=awav --range=0:10:1000              # from 0 to 1000 every tenth
    prism dig dump  --format=awav --range=0:1000                 # every from 0 to 1000
    prism dig --plot                                             # To plot the samples (experimental)
    prism dig --load=`pwd`/myfiles/file.awav                     # To load the samples memory with input file data
    prism dig vcm 1.2 --pins=<PinName>                           # To program the VCM DAC to 1.2V
    prism dig dds 350e6 --pins=<PinName>                         # To program the DDS sample rate of 350MHz
    prism dig setup --num=4096 --gain=1                          # To setup DIG for NumSamples=4096, Gain (1x)
    prism dig status                                             # To dsiplay DIG channel status (DSP_CSR)
    prism dig start                                              # To start the DIG channel
    prism dig stop                                               # To stop  the DIG channel
"""

        if "--load"   in params['options']:  API.loadWaveform(params)
        elif "--plot" in params['options']:  API.plotSamples(params)
        elif "dump"   in params['args']:     API.displaySamples(params)
        elif "vcm"    in params['args']:     API.vcm1(params)
        elif "vcm1"   in params['args']:     API.vcm1(params)
        elif "vcm2"   in params['args']:     API.vcm2(params)
        elif "dds"    in params['args']:     API.dds(params)
        elif "setup"  in params['args']:     API.setup(params)
        elif "status" in params['args']:     API.status(params)
        elif "start"  in params['args']:     API.start(params)
        elif "next"   in params['args']:     API.next(params)
        elif "stop"   in params['args']:     API.stop(params)
        else: print(API.dispatch.__doc__)

################################################################################
#
registry['commands']['dig'] = API.dispatch, "Digitizer(DIG) command"
registry['help']['commands']['dig'] = API.dispatch.__doc__
