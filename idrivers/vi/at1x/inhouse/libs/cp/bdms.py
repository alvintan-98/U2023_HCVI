#!/usr/bin/python3
import sys, os, time

from  ..generic.utils import mem32, clamp, dump, nohup, feng, ltoa, scale
from ..generic.registry import registry
from  .regfile import regfile
from  .tbus import CHEZ, isSim
from  .pins import Pins
from  .params import Params
from  .mem import *
from  .parser import dispatch
import numpy as np
import matplotlib.pyplot as plt
import warnings
import numpy as np
import random
import math
import shlex

################################################################################
#
class rdict(dict):
    """recursive dictionary"""
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value

    def dump(self):
        pprint.pprint(self)

################################################################################
#
def clamp(items, min, max):
    return [item for item in items if item < max and item >= min]


################################################################################
#
def clampItems(items, Amin, Amax, Rmin = None, Rmax = None):
    if Rmin == None: Rmin = Amin
    if Rmax == None: Rmax = Amax 
    minItem = min(items)
    items = [item - minItem for item in items if item + Rmin <= Rmax and item + Rmin >= Rmin]
    return items, minItem + Rmin -Amin

################################################################################
#
def add(items, value):
    return [item + value for item in items]

################################################################################
#
class BD_DAC_REF:

    @staticmethod
    def description():
        return ['%15s' % ('Voltage',), '%15s' % ('-----------',)]

    @staticmethod
    def decode(BD_DAC_REF):
        FIELD_VAL = (BD_DAC_REF & CHEZ.BD_DAC_REF_VAL) >> CHEZ.BD_DAC_REF_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = CHEZ.BD_DAC_REF_VAL_LSB, q = 16)
        return [feng(voltage, '{0:12.4f}', 'V')]


registry['decoders']['custom']['BD_DAC_REF'] = BD_DAC_REF.description, BD_DAC_REF.decode

################################################################################
#
class BD_IPEAK_FV:

    @staticmethod
    def description():
        return ['%5s' % ('VAL',), '%15s' % ('-----------',)]

    @staticmethod
    def decode(BD_IPEAK_FV):

        FIELD_VAL = (BD_IPEAK_FV & CHEZ.BD_IPEAK_FV_VAL) >> CHEZ.BD_IPEAK_FV_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = CHEZ.BD_DAC_REF_VAL_LSB, q = 16)

        return [feng(voltage, '{0:12.4f}', 'V')]
registry['decoders']['custom']['BD_IPEAK_FV'] = BD_IPEAK_FV.description, BD_IPEAK_FV.decode
################################################################################
#
class BD_IPEAK_MI:

    @staticmethod
    def description():
        return ['%6s%7s%8s%6s%15s' % ('VALID', 'CAL_EN', 'UNF_OVF', 'VAL', 'CURRENT'), '%6s%7s%8s%6s%15s' % ('-----', '------', '-------', '-----', '----------')]

    @staticmethod
    def decode(BD_IPEAK_MI):

        FIELD_VALID = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_VALID) >> CHEZ.BD_IPEAK_MI_VALID_OFFSET
        FIELD_CAL_EN = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_CAL_EN) >> CHEZ.BD_IPEAK_MI_CAL_EN_OFFSET
        FIELD_UNF_OVF = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_UNF_OVF) >> CHEZ.BD_IPEAK_MI_UNF_OVF_OFFSET
        FIELD_VAL = (BD_IPEAK_MI & CHEZ.BD_IPEAK_MI_VAL) >> CHEZ.BD_IPEAK_MI_VAL_OFFSET
        current = scale(FIELD_VAL, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 16)

        return ['%6s%7s%8s%6s%15s' % (ltoa(FIELD_VALID)[-1:], ltoa(FIELD_CAL_EN)[-1:], ltoa(FIELD_UNF_OVF)[-1:], ltoa(FIELD_VAL)[-5:], feng(current, '{0:12.4f}', 'A'))]


registry['decoders']['custom']['BD_IPEAK_MI'] = BD_IPEAK_MI.description, BD_IPEAK_MI.decode

################################################################################
#
def vi_connect(params):
    for pin in params.pins:
        regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).poke(CHEZ.BD_PINS, CHEZ.BD_PINS_ENABLE_WE | ((1 << CHEZ.BD_PINS_ENABLE_OFFSET) & CHEZ.BD_PINS_ENABLE))

registry['commands']['vi.connect'] = vi_connect, "Connects VI (BDMS) pins"
registry['help']['commands']['vi.connect'] = """
  vi.connect [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Connects VI (BDMS) pins

  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      vi.connect 
"""

def vi_disconnect(params):
    for pin in params.pins:
        regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).poke(CHEZ.BD_PINS, CHEZ.BD_PINS_ENABLE_WE | ((0 << CHEZ.BD_PINS_ENABLE_OFFSET) & CHEZ.BD_PINS_ENABLE))
registry['commands']['vi.disconnect'] = vi_disconnect, "Disconnects VI (BDMS) pins"
registry['help']['commands']['vi.disconnect'] = """
  vi.diconnect [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Disconnects VI (BDMS) pinst

  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      vi.disconnect 
"""

################################################################################
#
def forceV(params):

    if len(params['args']) == 2:
        pins = params.pins
        if '--force' in params['options'] or '--all' in params['options']:
            pass
        else:
            pins = pins.filter(names = params.pins[0].name)
            pins.dump()

        voltage = float(params['args'][1])
        dacValue = scale(voltage, a0 = 0, a1 = 1.0 / CHEZ.BD_DAC_REF_VAL_LSB, q = 16)
        for slot, seg in  pins.units:
            defaults = Params()
            defaults.update(params)
            for _seg in range(1, 5):
                if voltage >= 0:
                    regfile(slot = slot, seg = _seg).poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DPOL_WE)
                else:
                    regfile(slot = slot, seg = _seg).poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DPOL_WE | CHEZ.BD_CSR_DPOL)
            regfile(slot = slot, seg = seg).poke(CHEZ.BD_DAC_REF, CHEZ.BD_DAC_REF_VAL_WE | ((dacValue << CHEZ.BD_DAC_REF_VAL_OFFSET) & CHEZ.BD_DAC_REF_VAL))

    pins = params.pins
    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))
    tab = " "*4

    print(("%s%*s%5s %*s%14s" % (tab, nameLen, "Pin", "Site", resLen, "Resource", "Voltage")))
    print(("%s%*s%5s %*s%14s" % (tab, nameLen, "----", "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "--------")))
    for pin in pins:
        defaults = Params()
        dacValue = (regfile(slot = pin.slot, seg = pin.seg).peek(CHEZ.BD_DAC_REF) & CHEZ.BD_DAC_REF_VAL) >> CHEZ.BD_DAC_REF_VAL_OFFSET
        voltage = scale(dacValue, a0 = 0, a1 = CHEZ.BD_DAC_REF_VAL_LSB, q = 16)
        print(("%s%*s%5s %*s%12s" % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName, feng(voltage, '{0:11.6f}', 'V'))))

################################################################################
#
def measureI(params):
    pins = params.pins
    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))
    tab = " "*4

    print(("%s%*s%5s %*s%14s" % (tab, nameLen, "Pin", "Site", resLen, "Resource", "Current")))
    print(("%s%*s%5s %*s%14s" % (tab, nameLen, "----", "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "--------")))
    for pin in pins:
        defaults = Params()
        adcValue = (regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).peek(CHEZ.DBG_BD_ADC_SAMP) & CHEZ.DBG_BD_ADC_SAMP_VAL) >> CHEZ.DBG_BD_ADC_SAMP_VAL_OFFSET
        current = scale(adcValue, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 16)
        print(("%s%*s%5s %*s%12s" % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName, feng(current, '{0:11.6f}', 'A'))))

def viplot(params):
    pins = params.pins
    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))
    tab = " "*4
    iteractive = 1

    x = []

    Vmin = -5
    Vmax = 5
    Vstep = 0.1

    if len(params['args']) > 1: Vmin = float(params['args'][1])
    if len(params['args']) > 2: Vmax = float(params['args'][2])
    if len(params['args']) > 3: Vstep = float(params['args'][3])
    numSteps = 0

    V = Vmin
    while  V < Vmax:
        x.append(V)
        V += Vstep
        numSteps += 1

#    for stepNo in range(numSteps):
#        x.append(float(stepNo - numSteps / 2) / (numSteps / 2) * 20)

    format = "%s%*s%*s%15s%15s%15s%15s%15s%15s%15s%15s"
    print((format % (tab, nameLen, "Pin", resLen, "Resource", "_1", "a0", "a1", "a2", "a3", "R", "Imin", "Imax")))
    print((format % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "-"*14,"-"*14, "-"*14, "-"*14, "-"*14, "-"*14, "-"*14, "-"*14)))
    for pin in pins:
        y = []
        reg = regfile(pin.slot, pin.seg, pin.channel)
        connectState = (reg.peek(CHEZ.BD_PINS) & CHEZ.BD_PINS_ENABLE) >> CHEZ.BD_PINS_ENABLE_OFFSET
        reg.poke(CHEZ.BD_PINS, CHEZ.BD_PINS_ENABLE_WE | ((1 << CHEZ.BD_PINS_ENABLE_OFFSET) & CHEZ.BD_PINS_ENABLE))
        for stepNo in range(numSteps):
            if x[stepNo] >= 0:
                reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DPOL_WE)
            else:
                reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DPOL_WE | CHEZ.BD_CSR_DPOL)

            dacValue = int(scale(x[stepNo], a0 = 0, a1 = 1.0 / CHEZ.BD_DAC_REF_VAL_LSB, q = 16))
            reg.poke(CHEZ.BD_DAC_REF, CHEZ.BD_DAC_REF_VAL_WE | ((dacValue << CHEZ.BD_DAC_REF_VAL_OFFSET) & CHEZ.BD_DAC_REF_VAL))

            adcValue = (reg.peek(CHEZ.DBG_BD_ADC_SAMP) & CHEZ.DBG_BD_ADC_SAMP_VAL) >> CHEZ.DBG_BD_ADC_SAMP_VAL_OFFSET
            current = scale(adcValue, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 18)
            current = 1.0*random.randint(-5, 5)#
            y.append(current)

        reg.poke(CHEZ.BD_PINS, CHEZ.BD_PINS_ENABLE_WE | ((connectState << CHEZ.BD_PINS_ENABLE_OFFSET) & CHEZ.BD_PINS_ENABLE))
        p, _1, _2, _3, _4 = np.polyfit(x, y, 3, full = True)
 #       print res,_1,_2,_3,_4
 
        print((format % (tab, nameLen, pin.name, resLen , pin.resourceName, "%12.3g"% _1,  "%12.3g" % p[3], "%12.3g" % p[2], "%12.3g" % p[1], "%12.3g" % p[0], feng(1. / p[1], '{0:11.6f}', 'Ohm'), feng(min(y), '{0:11.6f}', 'A'), feng(max(y), '{0:11.6f}', 'A'))))
        warnings.filterwarnings("ignore", category = DeprecationWarning)

        if iteractive:
            plt.ion()

        fig = plt.figure()
        fig.suptitle('Waveform Capture', fontsize = 12, fontweight = 'bold')
        sub1 = fig.add_subplot(111)
        fig.subplots_adjust(top = 0.90, bottom = 0.30)
#        ax.set_title('axes title')

        sub1.set_xlabel('Voltage (V)')
        sub1.set_ylabel('Current (A)')

        sub1.plot(x, y, 'k', linewidth = 1.5)
#        sub1.plot(x, np.polyval(p,x), 'b-', linewidth=1.5)
        sub1.grid()

        if iteractive:
            try :
                os.system("stty -echo")
                _ = input()
                os.system("stty echo")
            except:
                os.system("stty echo")
#             _ = raw_input("Press [enter] to continue.")
            pass
        else:
            plt.show()
        plt.close("all")

registry['commands']['vi.plot'] = viplot, "Displays current vs voltage plot"
registry['help']['commands']['vi.plot'] = """
  viplot  Vmin Vmax Vstep [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Displays current vs voltage plot
  
  Arguments:  
      Vmin           - min voltage
      Vmax           - max voltage
      Vstep          - step 

  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      viplot -5 5 0.01
"""


################################################################################
#
class SequencerMemory:
 
    ############################################################################
    @staticmethod
    def info(params):
        
        pins = params.pins
        
        format = "%8s%8s%16s%20s%20s%20s"
        
        print(format % ('Pin', 'Site', 'Resource', 'Start Address', 'Stop Address', 'Number of Wavelets'))
        print(format % ('---', '----', '--------', '-------------', '------------', '------------------'))
        
        for pin in pins:
            reg = regfile(slot = pin.slot, seg = pin.seg)
            firstWavelet = ((reg.peek(CHEZ.BD_CMD_STRT_ADR) & CHEZ.BD_CMD_STRT_ADR_ADR) >> CHEZ.BD_CMD_STRT_ADR_ADR_OFFSET) / 4
            lastWavelet = ((reg.peek(CHEZ.BD_CMD_STOP_ADR) & CHEZ.BD_CMD_STOP_ADR_ADR) >> CHEZ.BD_CMD_STOP_ADR_ADR_OFFSET) / 4
            numWavelets  = lastWavelet - firstWavelet + 1;
            print(format % (pin.name, pin.site, pin.resourceName, firstWavelet, lastWavelet, numWavelets))
    
    ############################################################################
    @staticmethod 
    def memclear(params):
        defaults = Params()
        defaults.update('addr', 0)
        defaults.update('num',  128*4)
        defaults.update(params)
        addr = defaults['addr']
        num = defaults['num']
            
        for slot, seg in  params.pins.units:
            print(("Slot %d, Segment %d\n" % (slot, seg)))
            mem = CMEM(slot = slot, seg = seg)
            mem.clear(addr = addr*4, num = num*4)
    
    ############################################################################
    @staticmethod 
    def dump(params):
        num = 16
        defaults = Params()
        defaults.update('addr', 0)
        defaults.update('columns', 3)
        defaults.update('addressing', 'relative')
        defaults.update('no', list(range(num)))
        defaults.update(params)
        no = defaults['no'];
        if len(no) == 0:
                return
        
        for slot, seg in  params.pins.units:
    
            addr = defaults['addr'];
            no = defaults['no'];
            columns = defaults['columns']
    
            mem = CMEM(slot = slot, seg = seg)
            reg = regfile(slot = slot, seg = seg)
    
            firstItem = ((reg.peek(CHEZ.BD_CMD_STRT_ADR) & CHEZ.BD_CMD_STRT_ADR_ADR) >> CHEZ.BD_CMD_STRT_ADR_ADR_OFFSET) / 4
            lastItem = ((reg.peek(CHEZ.BD_CMD_STOP_ADR) & CHEZ.BD_CMD_STOP_ADR_ADR) >> CHEZ.BD_CMD_STOP_ADR_ADR_OFFSET) / 4
            
            numItems = lastItem - firstItem + 1
            if numItems < 0:
                numItems += 4096;
            
            if defaults['addressing'] == 'absolute':  
                no, offset = clampItems(no, 0, 4096)
            if defaults['addressing'] == 'relative' or defaults['addressing'] == None:
                no, offset = clampItems(no, 0, 4096, Rmin = firstItem, Rmax = lastItem)
            
            if len(no) == 0:
                continue

            print(("Slot = %d, Segment = %d; First wavelet = %d, Last wavelet = %d,  Number of wavelets = %d\n" % (slot, seg, firstItem, lastItem, numItems)))
                        
            addr = addr + offset * 4;
            num = (max(no) - min(no) + 1) * 4
            
            if defaults['format'] == 'raw':
                mem.dump(addr = addr, num = num, radix = params.radix, columns = defaults['columns'])
            else:
               data = mem.read(addr = addr, num = num);

               format = "%9s%8s%12s%11s%15s%15s |%4s%14s%15s%12s%12s |%10s%13s"

               print(format % ("Wavelet", "Address", "Start Cycle", "Num Cycles", "    Start Time", "      Duration", "Pol", "     Voltage", " Current Limit", "Peak Detect", "Num Samples", " Hold Off", "Sample Delay"))
               print(format % ("-------", "-------", "-----------", "----------", "--------------", "--------------", "---", "------------", "--------------", "-----------", "-----------", "---------", "------------"))

               startCycle = 0
               startTime  = 0                
               for n in no:
                   PD_EN = (data[n * 3 + 2] >> 18) & 1
                   OI_EN = (data[n * 3 + 2] >> 17) & 1
                   CURRENT_LIMIT = (data[n * 3 + 2] >> 0) & 0x1FFFF
                   HOFF = ((data[n * 3 + 1] >> 0) & 0x1FFF)
                   SAMPLES = (data[n * 3 + 1] >> 13) & 0x3FF
                   DELAY = (data[n * 3 + 0] >> 16) & 0xFFF
                   VOLTAGE = (data[n * 3 + 0] >> 0) & 0xFFFF
                   DPOL    = (data[n * 3 + 0] >>28) & 1

                   current = scale(CURRENT_LIMIT, a0 = 0, a1 = CHEZ.BD_CMD_MEM_VAL_LSB_arr[2], q = 17)
                   voltage = scale(VOLTAGE, a0 = 0, a1 = CHEZ.BD_CMD_MEM_VAL_LSB_arr[1], q = 16)
                   numCycles = HOFF + DELAY * SAMPLES
                   duration = numCycles * 20e-6

                   memAddr = ((n + addr / 2) * 4) % 2 ** 14

                   if defaults['format'] == 'default' or defaults['format'] == 'engineering':
                       print(format % (n + offset, memAddr, startCycle, numCycles, feng(startTime ,'{0:7.3f}', 's'), feng(duration, '{0:7.0f}', 's'), DPOL, feng(voltage, '{0:11.6f}', 'V'), feng(current, '{0:11.6f}', 'A') if OI_EN else '-', PD_EN, SAMPLES, HOFF, DELAY))
                   elif defaults['format'] == 'general':
                       print(format % (n + offset, memAddr, startCycle, numCycles, '{0:11.6g}'.format(startTime), '{0:11.6g}'.format(duration), DPOL, '{0:11.6g}'.format(voltage), '{0:15.8g}'.format(current) if OI_EN else '-', PD_EN, SAMPLES, HOFF, DELAY))
                   elif defaults['format'] == 'fixed':
                       print(format % (n + offset, memAddr, startCycle, numCycles, '{0:11.6f}'.format(startTime), '{0:11.6f}'.format(duration), DPOL, '{0:11.6f}'.format(voltage), '{0:15.8f}'.format(current) if OI_EN else '-', PD_EN, SAMPLES, HOFF, DELAY))
                   elif defaults['format'] == 'hexadecimal':
                       print(format % (n + offset, memAddr, startCycle, numCycles, startTime, duration, DPOL, "0x%08X" % VOLTAGE, "0x%08X" % CURRENT_LIMIT  if OI_EN else '-' , PD_EN, SAMPLES, HOFF, DELAY))
                   elif defaults['format'] == 'scientific':
                       print(format % (n + offset, memAddr, startCycle, numCycles, '{0:11.5e}'.format(startTime), '{0:11.5e}'.format(duration), DPOL,  '{0:11.5e}'.format(voltage), '{0:15.5e}'.format(current) if OI_EN else '-', PD_EN, SAMPLES, HOFF, DELAY))
                   else:
                       print(format % (n + offset, memAddr, startCycle, numCycles, '{0:11.5e}'.format(startTime), '{0:11.5e}'.format(duration), DPOL, '{0:11.5e}'.format(voltage), '{0:15.5e}'.format(current) if OI_EN else '-', PD_EN, SAMPLES, HOFF, DELAY))

                   startTime += duration
                   startCycle += numCycles
            print()

    ############################################################################
    @staticmethod
    def plot(params):
        defaults = Params()
        defaults.update('addr', 0)
        defaults.update('addressing', 'relative')
        defaults.update('no', list(range(4096)))
        defaults.update(params)
        no = defaults['no'];
        if len(no) == 0:
                return

        for slot, seg in  params.pins.units:

            addr = defaults['addr'];
            no = defaults['no'];

            mem = CMEM(slot = slot, seg = seg)
            reg = regfile(slot = slot, seg = seg)

            firstItem = ((reg.peek(CHEZ.BD_CMD_STRT_ADR) & CHEZ.BD_CMD_STRT_ADR_ADR) >> CHEZ.BD_CMD_STRT_ADR_ADR_OFFSET) / 4
            lastItem = ((reg.peek(CHEZ.BD_CMD_STOP_ADR) & CHEZ.BD_CMD_STOP_ADR_ADR) >> CHEZ.BD_CMD_STOP_ADR_ADR_OFFSET) / 4
            
            numItems = lastItem - firstItem + 1
            if numItems < 0:
                numItems += 4096;
            
            if defaults['addressing'] == 'absolute':  
                no, offset = clampItems(no, 0, 4096)
            if defaults['addressing'] == 'relative' or defaults['addressing'] == None:
                no, offset = clampItems(no, 0, 4096, Rmin = firstItem, Rmax = lastItem)
            
            if len(no) == 0:
                continue

            addr = addr + offset * 4;
            num = (max(no) - min(no) + 1) * 4
            
            data = mem.read(addr = addr, num = num);

            startCycle = 0
            startTime = 0
            x = []
            y = []

            for n in no:
                PD_EN = (data[n * 3 + 2] >> 18) & 1
                OI_EN = (data[n * 3 + 2] >> 17) & 1
                CURRENT_LIMIT = (data[n * 3 + 2] >> 0) & 0x1FFFF
                HOFF = ((data[n * 3 + 1] >> 0) & 0x1FFF)
                SAMPLES = (data[n * 3 + 1] >> 13) & 0x3FF
                DELAY = (data[n * 3 + 0] >> 16) & 0xFFF
                VOLTAGE = (data[n * 3 + 0] >> 0) & 0xFFFF

                current = scale(CURRENT_LIMIT, a0 = 0, a1 = CHEZ.BD_CMD_MEM_VAL_LSB_arr[2], q = 17)
                voltage = scale(VOLTAGE, a0 = 0, a1 = CHEZ.BD_CMD_MEM_VAL_LSB_arr[1], q = 16)
                numCycles = HOFF + DELAY * SAMPLES
                duration = numCycles * 20e-6

                for i in range(numCycles + 1):
                    if defaults['format'] == 'decimal':   x.append(startCycle + i)
                    else:  x.append((startCycle + i) * 20)
                    y.append(voltage)

                startTime += duration
                startCycle += numCycles

            iteractive = 1
            warnings.filterwarnings("ignore", category = DeprecationWarning)
            if iteractive:
                plt.ion()

            fig = plt.figure()
            fig.suptitle('BDMS Sequencer Memory', fontsize = 12, fontweight = 'bold')
            sub1 = fig.add_subplot(111)
            fig.subplots_adjust(top = 0.90, bottom = 0.10)
            sub1.set_title("Slot %d, Segment %d. Number of wavelets = %d" % (slot, seg, numItems) , fontsize = 10)

            if defaults['format'] == 'decimal':  sub1.set_xlabel('Cycle No')
            else: sub1.set_xlabel('Time (us)')
            sub1.set_ylabel('Voltage (V)')

            sub1.plot(x, y, 'k', linewidth = 1.5)
            sub1.grid()

            if iteractive:
                try :
                    os.system("stty -echo")
                    _ = input()
                    os.system("stty echo")
                except:
                    os.system("stty echo")
                    _ = input("Press [enter] to continue.")
                pass
            else:
                plt.show()
            plt.close("all")
            
    ############################################################################
    @staticmethod
    def dispatch(params):
        """
  seq <--dump|--clear|--info> [--pins=<arg>] [--slots=<arg>] [--segs=<arg>] [--sites=<arg>] [--format=<arg>] - Displays sequencer memory (BDMC_CMD_MEM)

  Options:
      --pins=<arg>   - List of pins.      See help
      --slots=<arg>  - List of slots.     See help
      --segs=<arg>   - List of segments.  See help
      --sites=<arg>  - List of sites.     See help
      --clear        - Clears   sequencer memory
      --dump         - Displays sequencer memory
      --info         - Displays sequencer memory info
      --st=<arg>     - Specifies absolute number of starting item
      --sp=<arg>     - Specifies absolute number of ending item
      --no=<arg>     - Specifies relative number starting item
      --num=<arg>    - Specifies number of items to display
      --format=      - Controls notation. Arguments are: raw, engineering, general, fixed, decimal, hexadecimal, scientific.

  Examples:
      seq  --dump  --pins=1,2,3
      seq  --clear --pins=P00 --sites=1
      seq  --dump  --format=hex
      seq  --dump  --raw
      seq  --dump  --no=0:10
"""
        if   "--clear" in params['options']: SequencerMemory.memclear(params)
        elif "--plot" in params['options']:  SequencerMemory.plot(params)
        elif "--dump" in params['options']:  SequencerMemory.dump(params)
        elif "--info" in params['options']:  SequencerMemory.info(params)
        else:
            SequencerMemory.dump(params)

################################################################################
#
registry['commands']['seq'] = SequencerMemory.dispatch, "Displays sequencer memory (BDMC_CMD_MEM)"
registry['help']['commands']['seq'] = SequencerMemory.dispatch.__doc__
            
################################################################################
#
def ical(params):
    if '--info' in params['options'] or '-i' in params['options'] or '--legend' in params['options'] or '-l' in params['options']:
        print("""
    Legend:
        Status     - BD_CSR.ICAL_DIS.
    """)
    format = "%8s%8s%10s"
    print(format % ('Slot', 'Segment', 'Status'))
    print(format % ('----', '-------', '------'))

    for slot, seg in  params.pins.units:
        reg = regfile(slot = slot, seg = seg)
        if '--enable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_ICAL_DIS_WE | 0)
        if '--disable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_ICAL_DIS_WE | CHEZ.BD_CSR_ICAL_DIS)
        ical = not ((reg.peek(CHEZ.BD_CSR) & CHEZ.BD_CSR_ICAL_DIS) >> CHEZ.BD_CSR_ICAL_DIS_OFFSET)
        print(format % (slot, seg, ["Disabled", "Enabled"][ical]))
    # update with cal values BD_ICAL_P & BD_ICAL

################################################################################
#
def dcal(params):
    if '--info' in params['options'] or '-i' in params['options'] or '--legend' in params['options'] or '-l' in params['options']:
        print("""
    Legend:
        Status     - BD_CSR.DCAL_DIS.
    """)
    format = "%8s%8s%10s"
    print(format % ('Slot', 'Segment', 'Status'))
    print(format % ('----', '-------', '------'))

    for slot, seg in  params.pins.units:
        reg = regfile(slot = slot, seg = seg)
        if '--enable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DCAL_DIS_WE | 0)
        if '--disable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DCAL_DIS_WE | CHEZ.BD_CSR_DCAL_DIS)
        dcal = not ((reg.peek(CHEZ.BD_CSR) & CHEZ.BD_CSR_DCAL_DIS) >> CHEZ.BD_CSR_DCAL_DIS_OFFSET)
        print(format % (slot, seg, ["Disabled", "Enabled"][dcal]))
    # update with cal values BD_DCAL_P & BD_DCAL

################################################################################
#
# regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_TRANSIENT_WE | ((1 << CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET) & CHEZ.DBG_CHSW_STATE_TRANSIENT))
# regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_TRANSIENT_WE | ((0 << CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET) & CHEZ.DBG_CHSW_STATE_TRANSIENT))
        
def mv(params):

    def mv(reg0, reg, Vmin, Vmax, Veps = 0.1):
        Vref = (Vmax + Vmin) / 2.0

        reg0.poke(CHEZ.TD_DAC_REF, (scale(float(Vref), a0 = 0, a1 = 1.0 / CHEZ.TD_DAC_REF_VAL_LSB, q = 16) << CHEZ.TD_DAC_REF_VAL_OFFSET) & CHEZ.TD_DAC_REF_VAL)
        time.sleep(0.01)
        found = ((reg.peek(CHEZ.TD_TRANSIENT) & CHEZ.TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT) >> CHEZ.TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT_OFFSET)
#        print '--------------------------------------------'        
#        TransientDetect.dump(params)
#        print '--------------------------------------------', found

        
        
        if math.fabs(Vmax - Vmin) > math.fabs(Veps) :
            return mv(reg0, reg, Vmin, Vref, Veps) if found else mv(reg0, reg, Vref, Vmax, Veps)
        else:
            return Vref# if found else float('inf')

    defaults = Params()
    defaults.update('num', 1)
    defaults.update(params)
    pins = defaults.pins;
    num = defaults['num'];

    Vmin = -5
    Vmax = +5
    Veps = CHEZ.TD_DAC_REF_VAL_LSB

    if len(params['args']) > 1 : Vmin = float(params['args'][1])
    if len(params['args']) > 2 : Vmax = float(params['args'][2])
    if len(params['args']) > 3 : Veps = float(params['args'][3])

    Veps = max(Veps, CHEZ.TD_DAC_REF_VAL_LSB)

    format = "%8s%8s%16s%16s%16s%16s"
    print(format % ('Pin', 'Site', '    Resource', '        Average', '            Min', '            Max'))
    print(format % ('---', '----', '------------', '---------------', '---------------', '---------------'))

    temp = rdict()

    for pin in pins:
        reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
        reg0 = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
        if '--proto' in params['options']:
            reg0 = regfile(slot = pin.slot, seg = pin.seg, pin = 1)

        temp['TD_TRANSIENT'] = (reg.peek(CHEZ.TD_TRANSIENT) & CHEZ.TD_TRANSIENT_DETECT_ENABLE) >> CHEZ.TD_TRANSIENT_DETECT_ENABLE_OFFSET
        temp['TD_TRANSIENT_MODE'] = (reg.peek(CHEZ.TD_TRANSIENT) & CHEZ.TD_TRANSIENT_DETECT_MODE) >> CHEZ.TD_TRANSIENT_DETECT_MODE_OFFSET
        temp['TD_DAC_REF'] = (reg.peek(CHEZ.TD_DAC_REF) & CHEZ.TD_DAC_REF_VAL) >> CHEZ.TD_DAC_REF_VAL_OFFSET
        temp['DBG_CHSW_STATE_TRANSIENT'] = (reg.peek(CHEZ.DBG_CHSW_STATE ) & CHEZ.DBG_CHSW_STATE_TRANSIENT ) >>  CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET  
        
        reg.poke(CHEZ.TD_TRANSIENT, ((1 << CHEZ.TD_TRANSIENT_DETECT_ENABLE_OFFSET) & CHEZ.TD_TRANSIENT_DETECT_ENABLE) | CHEZ.TD_TRANSIENT_DETECT_ENABLE_WE)
        reg.poke(CHEZ.TD_TRANSIENT, ((0 << CHEZ.TD_TRANSIENT_DETECT_MODE_OFFSET) & CHEZ.TD_TRANSIENT_DETECT_MODE) | CHEZ.TD_TRANSIENT_DETECT_MODE_WE)
        reg.poke(CHEZ.DBG_CHSW_STATE, ((1 << CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET) & CHEZ.DBG_CHSW_STATE_TRANSIENT) | CHEZ.DBG_CHSW_STATE_TRANSIENT_WE)

        Vref = []
        Vvalid = []
        for i in range(num):
            result = mv(reg0, reg, Vmin, Vmax, Veps)
            if Vmax - result < Veps:    Vref.append(float('inf'))
            elif result - Vmin < Veps:  Vref.append(float('-inf'))
            else:
                Vref.append(result)
                Vvalid.append(result)

        if len(Vvalid) == 0: Vvalid = Vref

        if defaults['format'] == 'engineering' or defaults['format'] == 'default':
            print(format % (pin.name, pin.site, pin.resourceName, feng(np.mean(Vref), '{0:-11.6f}', 'V'), feng(min(Vref), '{0:-11.6f}', 'V'), feng(max(Vref), '{0:-11.6f}', 'V')))
        if defaults['format'] == 'scientific':
            print(format % (pin.name, pin.site, pin.resourceName, '{0:-12.5e}'.format(np.mean(Vref)), '{0:-12.5e}'.format(min(Vref)), '{0:-12.5e}'.format(max(Vref))))
        if defaults['format'] == 'general':
            print(format % (pin.name, pin.site, pin.resourceName, '{0:-11.6g}'.format(np.mean(Vref)), '{0:-11.6g}'.format(min(Vref)), '{0:-11.6g}'.format(max(Vref))))

        reg.poke(CHEZ.TD_TRANSIENT, ((temp['TD_TRANSIENT'] << CHEZ.TD_TRANSIENT_DETECT_ENABLE_OFFSET) & CHEZ.TD_TRANSIENT_DETECT_ENABLE) | CHEZ.TD_TRANSIENT_DETECT_ENABLE_WE)
        reg.poke(CHEZ.TD_TRANSIENT, ((temp['TD_TRANSIENT'] << CHEZ.TD_TRANSIENT_DETECT_MODE_OFFSET) & CHEZ.TD_TRANSIENT_DETECT_MODE) | CHEZ.TD_TRANSIENT_DETECT_MODE_WE)
        reg.poke(CHEZ.TD_DAC_REF, (temp['TD_DAC_REF'] << CHEZ.TD_DAC_REF_VAL_OFFSET) & CHEZ.TD_DAC_REF_VAL)
        reg.poke(CHEZ.DBG_CHSW_STATE, ((temp['DBG_CHSW_STATE_TRANSIENT'] << CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET) & CHEZ.DBG_CHSW_STATE_TRANSIENT) | CHEZ.DBG_CHSW_STATE_TRANSIENT_WE)


registry['commands']['mv'] = mv, "Measure voltage"
registry['help']['commands']['mv'] = """

  mv  Vmin Vmax accuracy [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Measure voltage
  Arguments:
      Vmin           - lower boundary of measuring range (default = -5.0 V) 
      Vmax           - upper boundary of measuring range (default =  5.0 V)
      accuracy       - default =  %g V 

  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      mv  --pins=P00
""" % CHEZ.TD_DAC_REF_VAL_LSB


################################################################################
#
class TransientDetect:
    @staticmethod
    def connect(params):
        pins = params.pins
        for pin in pins:
            regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_TRANSIENT_WE | ((1 << CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET) & CHEZ.DBG_CHSW_STATE_TRANSIENT))

    @staticmethod
    def disconnect(params):
        pins = params.pins
        for pin in pins:
            regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_TRANSIENT_WE | ((0 << CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET) & CHEZ.DBG_CHSW_STATE_TRANSIENT))
    
    @staticmethod
    def dump(params):
        """
     Transient detect setup and hardware status.
    
         Description:
         -------------+---------------------------------------+-----------------------------
         Column       |  Source Register(s).Bit(s)            |  Interpreted as
         -------------+---------------------------------------+-----------------------------
         Status       | TD_TRANSIENT.DETECT_ENABLE            |  0: 'Disabled', 1: 'Enabled'
         Condition    | TD_TRANSIENT.TRANSIENT_MODE           |  0: '>', 1: '<'
                      | TD_DAC_REF.VAL                        |  voltage
         Alarm        | TD_TRANSIENT.TRANSIENT_DETECTED       |  0: '-', 1: 'On'
         Comp Current | TD_TRANSIENT.DBG_DAC_GT_DUT_CURRENT   |  0: '0', 1: '1'
         Comp High    | TD_TRANSIENT.DBG_TRANS_HI_OCCURRED    |  0: '0', 1: '1'
         Comp Low     | TD_TRANSIENT.DBG_TRANS_LO_OCCURRED    |  0: '0', 1: '1'
         -------------+---------------------------------------+-----------------------------
    
     Useful commands and relevant registers:
         peek TD_CSR TD_TRANSIENT TD_DAC_REF
         peek TD_DAC_STIME DBG_TD_DAC_WR DBG_TD_DAC_RD
        """
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
    
        if defaults['format'] == 'raw':
            params.update('args', shlex.split("peek TD_CSR TD_TRANSIENT TD_DAC_REF"))
            params.update('format', 'default')
            dispatch(params)
        else:
            if '--info' in params['options']  or '-i' in params['options']:
                print(TransientDetect.dump.__doc__)
     
            format = "%8s%8s%16s%12s%20s%3s%7s%14s%10s%10s"
            print(format % ('Pin', 'Site', 'Resource', 'Status', '      Condition', '|', 'Alarm', 'Comp Current', 'Comp High', 'Comp Low'))
            print(format % ('---', '----', '--------', '------', '---------------', '+', '-----', '------------', '---------', '--------'))
    
            if '--clear' in params['options']:
                for pin  in pins:
                    reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
                    reg.poke(CHEZ.TD_TRANSIENT, CHEZ.TD_TRANSIENT_TRANSIENT_DETECTED)
    
            if '--enable' in params['options']:
                level = None
                vRef  = None
                for arg in params['args'][1:]:
                    if 'above'   ==  arg:  level = 0 
                    elif 'below' ==  arg:  level = 1 
                    else:  vRef = scale(float(arg),a0 = 0, a1 = 1.0/  CHEZ.TD_DAC_REF_VAL_LSB, q = 16)
                        
                for pin  in pins:
                    reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
                    if level != None:   reg.poke(CHEZ.TD_TRANSIENT, CHEZ.TD_TRANSIENT_DETECT_MODE_WE | ((level << CHEZ.TD_TRANSIENT_DETECT_MODE_OFFSET) & CHEZ.TD_TRANSIENT_DETECT_MODE))
                    if vRef != None:   reg.poke(CHEZ.TD_DAC_REF, (vRef << CHEZ.TD_DAC_REF_VAL_OFFSET) &  CHEZ.TD_DAC_REF_VAL)
                    reg.poke(CHEZ.TD_TRANSIENT, CHEZ.TD_TRANSIENT_DETECT_ENABLE_WE | CHEZ.TD_TRANSIENT_DETECT_ENABLE)
    
            if '--disable' in params['options']:
                for pin  in pins:
                    reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
                    reg.poke(CHEZ.TD_TRANSIENT, CHEZ.TD_TRANSIENT_DETECT_ENABLE_WE)
    
            for pin  in pins:
                reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
                TD_CSR = reg.peek(CHEZ.TD_CSR)
                TD_TRANSIENT = reg.peek(CHEZ.TD_TRANSIENT)
                TD_DAC_REF = reg.peek(CHEZ.TD_DAC_REF)
                TD_DAC_STIME = reg.peek(CHEZ.TD_DAC_STIME)
                DBG_TD_DAC_WR = reg.peek(CHEZ.DBG_TD_DAC_WR)
                DBG_TD_DAC_RD = reg.peek(CHEZ.DBG_TD_DAC_RD)
                VOLTAGE = (TD_DAC_REF & CHEZ.TD_DAC_REF_VAL) >> CHEZ.TD_DAC_REF_VAL_OFFSET
    
                status = ["Disabled", "Enabled"][(TD_TRANSIENT & CHEZ.TD_TRANSIENT_DETECT_ENABLE) >> CHEZ.TD_TRANSIENT_DETECT_ENABLE_OFFSET]
                condition = [">", "<"][(TD_TRANSIENT & CHEZ.TD_TRANSIENT_DETECT_MODE) >> CHEZ.TD_TRANSIENT_DETECT_MODE_OFFSET]
                voltage = scale(VOLTAGE, a0 = 0, a1 = CHEZ.TD_DAC_REF_VAL_LSB, q = 16)
                alarm = ["-", "On"][(TD_TRANSIENT & CHEZ.TD_TRANSIENT_TRANSIENT_DETECTED) >> CHEZ.TD_TRANSIENT_TRANSIENT_DETECTED_OFFSET]
                
                level = ["0", "1"][(TD_TRANSIENT & CHEZ.TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT) >> CHEZ.TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT_OFFSET]
                compHi = ["0", "1"][(TD_TRANSIENT & CHEZ.TD_TRANSIENT_DBG_TRANS_HI_OCCURRED) >> CHEZ.TD_TRANSIENT_DBG_TRANS_HI_OCCURRED_OFFSET]
                compLo = ["0", "1"][(TD_TRANSIENT & CHEZ.TD_TRANSIENT_DBG_TRANS_LO_OCCURRED) >> CHEZ.TD_TRANSIENT_DBG_TRANS_LO_OCCURRED_OFFSET]
                        
                if defaults['format'] == 'engineering' or defaults['format'] == 'default':
                    print(format % (pin.name, pin.site, pin.resourceName, status, condition + feng(voltage, '{0:-11.6f}', 'V'), '|' , alarm , level, compHi, compLo))
                if defaults['format'] == 'scientific':
                    print(format % (pin.name, pin.site, pin.resourceName, status, condition + '{0:-12.5e}'.format(voltage), '|' , alarm , level, compHi, compLo))
                if defaults['format'] == 'general':
                    print(format % (pin.name, pin.site, pin.resourceName, status, condition + '{0:-11.6g}'.format(voltage), '|' , alarm , level, compHi, compLo))

    ############################################################################
    @staticmethod
    def dispatch(params):
        """
  td  [--clear|--enable [arg1] [arg2] |--disable|--connect|--disconenct] [-i]  [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] [--format=<arg>] - Displays transient detect setup and hardware status
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --clear        - Clears  Transient Detect Alarms before displaying status.
      --enable       - Enables Transient Detect Alarms before displaying status.
                       Optionally changes transient detect level depending on arguments: 
                       arg1: above | below  
                       arg2: volatge     

      --disable      - Disables Transient Detect Alarms before displaying status.
      --format=      - Controls notation. Arguments are: raw, engineering, general, fixed, decimal, hexadecimal, scientific.
      --connect      - Connects transient detect pins
      --disconnect   - Disconnects transient detect pins
      --i            - Displays description of columns and values

      Examples:
          td  --pins=:
          td  --clear             
          td  --enable                  
          td  --enable  above 3.0  
          td  --enable  below 1.0
          td  --disable  

  
"""
        if "--connect" in params['options']:       TransientDetect.connect(params)
        elif "--disconnect" in params['options']:  TransientDetect.disconnect(params)
        else:  TransientDetect.dump(params);
#        if "--plot" in params['options']:  pass
#        if "--clear" in params['options']:   TransientDetect.dump(params)
#        if "--dump" in params['options']:    TransientDetect.dump(params)    
#        if "--enable" in params['options']:  TransientDetect.dump(params)
#        if "--disable" in params['options']: TransientDetect.dump(params)   
        

#-------------------------------------------------------------------------------
registry['commands']['td'] = TransientDetect.dispatch, "Displays transient detect setup and hardware status"
registry['help']['commands']['td'] = TransientDetect.dispatch.__doc__

################################################################################
#
def bddac(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    if len(params['args']) == 2:
        pins = params.pins
        if '--force' in params['options'] or '--all' in params['options']:
            pass
        else:
            pins = pins.filter(names = params.pins[0].name)
            pins.dump()

        voltage = float(params['args'][1])

        dacValue = scale(voltage, a0 = 0, a1 = 1.0 / CHEZ.BD_DAC_REF_VAL_LSB, q = 16)
        for slot, seg in  pins.units:
            defaults = Params()
            defaults.update(params)
            for _seg in range(1, 5):
                if voltage >= 0:
                    regfile(slot = slot, seg = _seg).poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DPOL_WE)
                else:
                    regfile(slot = slot, seg = _seg).poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DPOL_WE | CHEZ.BD_CSR_DPOL)
            regfile(slot = slot, seg = seg).poke(CHEZ.BD_DAC_REF, CHEZ.BD_DAC_REF_VAL_WE | ((dacValue << CHEZ.BD_DAC_REF_VAL_OFFSET) & CHEZ.BD_DAC_REF_VAL))


    pins = defaults.pins;
    tab = " "*4
    # BD_DAC_REF BD_DAC_COR

    for slot, seg in  params.pins.units:
        reg = regfile(slot = slot, seg = seg)
        if '--enable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DCAL_DIS_WE | 0)
        if '--disable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_DCAL_DIS_WE | CHEZ.BD_CSR_DCAL_DIS)

    if "--cal" in params['options']:
        format2 = "%s%6s%8s%28s%36s%83s"
        print((format2 % (tab, "Slot", "Segment", "BD_DAC_REF", "BD_DAC_COR", "BD_DCAL -  CALIBRATION TABLE")))
        print((format2 % (tab, "----", "-------", "------------------------", "--------------------------------", "-"*81)))

        format = "%s%6s%8s%12s%16s%12s%12s%12s%10s %9s%9s%9s%9s%9s%9s%9s%9s"
        print((format % (tab, "", "", "RAW", "Voltage", "RAW", "UNF_OVF", "VAL", "Status", "+a0", "+a1", "+a2", "+a3", "-a0", "-a1", "-a2", "-a3")))
        print((format % (tab, "", "", "--------", "------------", "--------", "--------", "--------", "--------", "-"*8, "-"*8, "-"*8, "-"*8, "-"*8, "-"*8, "-"*8, "-"*8)))
    else:
        format2 = "%s%6s%8s%28s%36s"
        print((format2 % (tab, "Slot", "Segment", "BD_DAC_REF", "BD_DAC_COR")))
        print((format2 % (tab, "----", "-------", "------------------------", "--------------------------------")))

        format = "%s%6s%8s%12s%16s%12s%12s%12s"
        print((format % (tab, "", "", "RAW", "Voltage", "RAW", "UNF_OVF", "VAL")))
        print((format % (tab, "", "", "--------", "------------", "--------", "--------", "--------")))

    for slot, seg in pins.units:
        reg = regfile(slot = slot, seg = seg)
        defaults = Params()
        dacValue = (reg.peek(CHEZ.BD_DAC_REF) & CHEZ.BD_DAC_REF_VAL) >> CHEZ.BD_DAC_REF_VAL_OFFSET
        voltage = scale(dacValue, a0 = 0, a1 = CHEZ.BD_DAC_REF_VAL_LSB, q = 16)

        BD_DAC_COR = reg.peek(CHEZ.BD_DAC_COR)
        FIELD_UNF_OVF = (BD_DAC_COR & CHEZ.BD_DAC_COR_UNF_OVF) >> CHEZ.BD_DAC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (BD_DAC_COR & CHEZ.BD_DAC_COR_VAL) >> CHEZ.BD_DAC_COR_VAL_OFFSET

        if "--cal" in params['options']:
            mem = DCAL(slot = slot, seg = seg, pin = 1).read(0, 8);
            dcal = not ((reg.peek(CHEZ.BD_CSR) & CHEZ.BD_CSR_DCAL_DIS) >> CHEZ.BD_CSR_DCAL_DIS_OFFSET)
            print((format % (tab, slot, seg, "%08X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "%08X" % BD_DAC_COR, FIELD_UNF_OVF, "%08X" % FIELD_VAL, ["Disabled", "Enabled"][dcal], "%08X" % mem[0], "%08X" % mem[1], "%08X" % mem[2], "%08X" % mem[3], "%08X" % mem[4], "%08X" % mem[5], "%08X" % mem[6], "%08X" % mem[7])))
        else:
            print((format % (tab, slot, seg, "%08X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "%08X" % BD_DAC_COR, FIELD_UNF_OVF, "%08X" % FIELD_VAL)))
    print()

################################################################################
#
def bdadc(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    pins = defaults.pins;
    tab = " "*4
    # BD_DAC_REF BD_DAC_COR

    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))

    for slot, seg in  params.pins.units:
        reg = regfile(slot = slot, seg = seg)
        if '--enable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_ICAL_DIS_WE | 0)
        if '--disable' in params['options']:
            reg.poke(CHEZ.BD_CSR, CHEZ.BD_CSR_ICAL_DIS_WE | CHEZ.BD_CSR_ICAL_DIS)

    if "--cal" in params['options']:
        format2 = "%s%*s%*s%28s%36s%101s"
        print((format2 % (tab, nameLen, "Pin", resLen, "Resource", "DBG_BD_ADC_SAMP", "DBG_BD_IUNCAL", "BD_ICAL -  CALIBRATION TABLE")))
        print((format2 % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "------------------------", "--------------------------------", "-"*89)))

        format = "%s%*s%*s%12s%16s%12s%12s%12s%10s %9s%9s%9s%9s%9s%9s%9s%9s%9s%9s"
        print((format % (tab, nameLen, "", resLen, "", "RAW", "Current", "RAW", "OVF", "VAL", "Status", "+a0", "+a1", "+a2", "+a3", "+cm1", "-a0", "-a1", "-a2", "-a3", "-cm1")))
        print((format % (tab, nameLen, ""*(abs(nameLen) - 1), resLen, ""*(abs(resLen) - 1), "--------", "------------", "--------", "--------", "--------", "--------", "--------", "-"*8, "-"*8, "-"*8, "-"*8, "-"*8, "-"*8, "-"*8, "-"*8, "-"*8)))
    else:
        format2 = "%s%*s%*s%28s%36s"
        print((format2 % (tab, nameLen, "Pin", resLen, "Resource", "DBG_BD_ADC_SAMP", "DBG_BD_IUNCAL")))
        print((format2 % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "------------------------", "--------------------------------")))

        format = "%s%*s%*s%12s%16s%12s%12s%12s"
        print((format % (tab, nameLen, "", resLen, "", "RAW", "Current", "RAW", "OVF", "VAL")))
        print((format % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "--------", "------------", "--------", "--------", "--------")))

    for pin in pins:
        reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
        defaults = Params()
        adcValue = (reg.peek(CHEZ.DBG_BD_ADC_SAMP) & CHEZ.DBG_BD_ADC_SAMP_VAL) >> CHEZ.DBG_BD_ADC_SAMP_VAL_OFFSET
        current = scale(adcValue, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 18)

        DBG_BD_IUNCAL = reg.peek(CHEZ.DBG_BD_IUNCAL)
        FIELD_UNF_OVF = 0
        FIELD_VAL = (DBG_BD_IUNCAL & CHEZ.DBG_BD_IUNCAL_VAL) >> CHEZ.DBG_BD_IUNCAL_VAL_OFFSET
        
        if "--cal" in params['options']:
            mem = ICAL(slot = pin.slot, seg = pin.seg, pin = pin.channel).read(0, 10);
            ical = not ((reg.peek(CHEZ.BD_CSR) & CHEZ.BD_CSR_ICAL_DIS) >> CHEZ.BD_CSR_ICAL_DIS_OFFSET)
            print((format % (tab, nameLen, pin.name, resLen , pin.resourceName, "%08X" % adcValue, feng(current, '{0:11.6f}', 'A'), "%08x" % DBG_BD_IUNCAL, FIELD_UNF_OVF, "%08X" % FIELD_VAL, ["Disabled", "Enabled"][ical], "%08X" % mem[0], "%08X" % mem[1], "%08X" % mem[2], "%08X" % mem[3], "%08X" % mem[4], "%08X" % mem[5], "%08X" % mem[6], "%08X" % mem[7], "%08X" % mem[8], "%08X" % mem[9])))
        else:
            print((format % (tab, nameLen, pin.name, resLen , pin.resourceName, "%08X" % adcValue, feng(current, '{0:11.6f}', 'A'), "%08x" % DBG_BD_IUNCAL, FIELD_UNF_OVF, "%08X" % FIELD_VAL)))
    print()

################################################################################
#
class HistoryMemory:
    
    @staticmethod
    def dump(params):
        defaults = Params()
        defaults.update('addr', 0)
        defaults.update('columns', 8)
        defaults.update('addressing', 'relative')
        defaults.update(params)
        pins = defaults.pins
        

        tab = " "*4

        for pin in pins:

            addr = defaults['addr'];
            no = defaults['no'];

            firstItem = 0
            reg = regfile(pin.slot, pin.seg, pin.channel)
            numItems = ((reg.peek(CHEZ.BD_HIST_MEM_CNT) & CHEZ.BD_HIST_MEM_CNT_VAL) >> CHEZ.BD_HIST_MEM_CNT_VAL_OFFSET)
            lastItem = firstItem + numItems - 1;

            if defaults['addressing'] == 'absolute':
                no = no if no else range(100)
                no, offset = clampItems(no, 0, 8192)
            if defaults['addressing'] == 'relative' or defaults['addressing'] == None:
                no = no if no else range(8192)
                no, offset = clampItems(no, 0, 8192, Rmin = 0, Rmax = lastItem)

            print(("Pin = %s, Site = %s, Resource = %s, History size = %s" % (pin.name, pin.site, pin.resourceName, numItems)))
            if len(no) == 0:
                continue

            addr = addr + offset;
            num = (max(no) - min(no) + 1)
            

            if defaults['format'] == 'raw':
                HMEM(pin.slot, pin.seg, pin.channel).dump(addr = addr, num = num, columns = defaults['columns'], radix = defaults['radix'])
            else:
                format = "%4s%14s |%9s %14s |%13s"
                print((format % ("No", "Time"       , ""       , "Current"      , "Over Current")))
                print((format % ("--", "-----------", "-------", "-------------", "------------")))
                mem = HMEM(pin.slot, pin.seg, pin.channel).read(addr = offset, num = num)
                for n in no:
                    time = (n + offset) * 20e-6
                    adcValue = (mem[n] & CHEZ.BD_HIST_MEM_IVAL) >> CHEZ.BD_HIST_MEM_IVAL_OFFSET
                    ovc = (mem[n] & CHEZ.BD_HIST_MEM_OVERI) >> CHEZ.BD_HIST_MEM_OVERI_OFFSET
                    current = scale(adcValue, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 16)
                    if defaults['format'] == 'engineering' or defaults['format'] == 'default':
                        print((format % (n + offset, feng(time, '{0:11.3f}', 's'), "0x%05X" % adcValue, feng(current, '{0:11.6f}', 'A'), ["No", "Yes"][ovc])))
                    if defaults['format'] == 'scientific':
                        print((format % (n + offset, '{0:11.3e}'.format(time), "0x%05X" % adcValue, '{0:11.5e}'.format(current), ["No", "Yes"][ovc])))
                    if defaults['format'] == 'general':
                        print((format % (n + offset, '{0:11.3g}'.format(time), "0x%05X" % adcValue, '{0:11.5g}'.format(current), ["No", "Yes"][ovc])))
            print()
    
    @staticmethod
    def plot(params):
        defaults = Params()
        defaults.update('addr', 0)
        defaults.update('columns', 8)
        defaults.update('addressing', 'relative')
        defaults.update(params)
        pins = defaults.pins

    
        tab = " "*4

        for pin in pins:

            addr = defaults['addr'];
            no = defaults['no'];

            firstItem = 0
            reg = regfile(pin.slot, pin.seg, pin.channel)
            numItems = ((reg.peek(CHEZ.BD_HIST_MEM_CNT) & CHEZ.BD_HIST_MEM_CNT_VAL) >> CHEZ.BD_HIST_MEM_CNT_VAL_OFFSET)
            lastItem = firstItem + numItems - 1;

            if defaults['addressing'] == 'absolute':
                no = no if no else range(100)
                no, offset = clampItems(no, 0, 8192)
            if defaults['addressing'] == 'relative' or defaults['addressing'] == None:
                no = no if no else range(8192)
                no, offset = clampItems(no, 0, 8192, Rmin = 0, Rmax = lastItem)

            if len(no) == 0:
                continue

            addr = addr + offset;
            num = (max(no) - min(no) + 1)
            
            x=[]
            y=[]
            mem = HMEM(pin.slot, pin.seg, pin.channel).read(addr = offset, num = num)
            for n in no:
                cycle = (n + offset)
                time = cycle * 20e-6
                adcValue = (mem[n] & CHEZ.BD_HIST_MEM_IVAL) >> CHEZ.BD_HIST_MEM_IVAL_OFFSET
                ovc = (mem[n] & CHEZ.BD_HIST_MEM_OVERI) >> CHEZ.BD_HIST_MEM_OVERI_OFFSET
                current = scale(adcValue, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 16)
               
                if defaults['format'] == 'decimal':  x.append(cycle)
                else: x.append(time)
                
                y.append(current * 1e3)
            
            iteractive = 1
            warnings.filterwarnings("ignore", category = DeprecationWarning)
            if iteractive:
                plt.ion()

            fig = plt.figure()
            fig.suptitle("BDMS History Memory" , fontsize = 12, fontweight = 'bold')
            sub1 = fig.add_subplot(111)
            fig.subplots_adjust(top = 0.90, bottom = 0.10)
            sub1.set_title("Pin = %s, Site = %s, Resource = %s, History Size = %d" % (pin.name, pin.site, pin.resourceName, numItems) , fontsize = 10)

            if defaults['format'] == 'decimal':  sub1.set_xlabel('Cycle No')
            else: sub1.set_xlabel('Time (us)')
            sub1.set_ylabel('Current (mA)')
            
            sub1.plot(x, y, 'g-', linewidth = 1.0)
            sub1.plot(x, y, 'k.', linewidth = 1.5)
            sub1.grid()

            if iteractive:
                try :
                    os.system("stty -echo")
                    _ = input()
                    os.system("stty echo")
                except:
                    os.system("stty echo")
                    _ = input("Press [enter] to continue.")
                pass
            else:
                plt.show()
            plt.close("all")
    
    ############################################################################
    @staticmethod
    def dispatch(params):
        """
  bdhist [--dump=<arg>] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Displays BDMS history memory
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --st=<arg>     - Specifies absolute number of starting item
      --sp=<arg>     - Specifies absolute number of ending item
      --no=<arg>     - Specifies relative number starting item 
      --num=<arg>    - Specifies number of items to display
      --format=      - Controls notation. Arguments are: raw, engineering, general, fixed, decimal, hexadecimal, scientific.
      --raw          - Displays in raw format

  Examples:
      bdhist --pins=:
      bdhist --pins=0,1 --sites=1
"""
        if 0: pass
        elif "--plot" in params['options']:  HistoryMemory.plot(params)
        elif "--dump" in params['options']:  HistoryMemory.dump(params)
#        elif "--info" in params['options']:  HistoryMemory.info(params)
        else:  HistoryMemory.dump(params)

registry['commands']['bdhist'] = HistoryMemory.dispatch, "Displays BDMS history memory"
registry['help']['commands']['bdhist'] =  HistoryMemory.dispatch.__doc__

################################################################################
#
class SampleMemory:

    @staticmethod
    def dump(params):

        defaults = Params()
        defaults.update('addr', 0)
        defaults.update('columns', 8)
        defaults.update('addressing', 'relative')
        defaults.update('no', list(range(32)))
        defaults.update(params)
        pins = defaults.pins

        no = defaults['no'];
        if len(no) == 0:
                return

        tab = " "*4

        for pin in pins:
            addr = defaults['addr'];
            no = defaults['no'];
            
            reg = regfile(pin.slot, pin.seg, pin.channel)
            firstItem = 0
            numItems = ((reg.peek(CHEZ.BD_SAMP_CNT) & CHEZ.BD_SAMP_CNT_VAL) >> CHEZ.BD_SAMP_CNT_VAL_OFFSET)
            lastItem = firstItem + numItems - 1;

            if defaults['addressing'] == 'absolute':  
                no, offset = clampItems(no, 0, 1024)
            if defaults['addressing'] == 'relative' or defaults['addressing'] == None:
                no, offset = clampItems(no, 0, 1024, Rmin = 0, Rmax = lastItem)
            
            if len(no) == 0:
                continue
                        
            addr = addr + offset;
            num = (max(no) - min(no) + 1)

            print(("Pin = %s, Site = %s, Resource = %s: Number of Samples = %s" % (pin.name, pin.site, pin.resourceName, numItems)))

            if defaults['format'] == 'raw':
                SMEM(pin.slot, pin.seg, pin.channel).dump(addr = addr * 2, num = num * 2, columns = defaults['columns'], radix = defaults['radix'])
            else:
                format = "%4s %5s %14s | %9s%14s | %9s %14s |%13s |%9s |%12s"
                print((format % ("No", "Cycle", "Time"      , ""        , "Voltage"      , ""        , "Current"      , "Over Current", "Overflow", "Calibration")))
                print((format % ("--", "-----", "----------", "--------", "-------------", "--------", "-------------", "------------", "--------", "-----------")))

                mem = SMEM(pin.slot, pin.seg, pin.channel).read(addr = addr, num = num * 2)

                for n in no:
                    oi = (mem[2 * n] >> 31) & 1
                    cal = not ((mem[2 * n] >> 30) & 1)
                    ovf = (mem[2 * n] >> 29) & 1
                    adcValue = (mem[2 * n] >> 0) & (2 ** 18 - 1)
                    current = scale(adcValue, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 18)
                    cycle = ((mem[2 * n + 1] >> 16) & (2 ** 13 - 1))
                    time = cycle * 20e-6
                    dacValue = (mem[2 * n + 1] >> 0) & (2 ** 16 - 1)
                    voltage = scale(dacValue, a0 = 0, a1 = CHEZ.BD_DAC_REF_VAL_LSB, q = 16)
                    
                    if defaults['format'] == 'default' or defaults['format'] == 'engineering':
                        print((format % (n + offset, cycle, feng(time, '{0:11.3f}', 's'), "0x%05X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "0x%05X" % adcValue, feng(current, '{0:11.6f}', 'A'), ['No', 'Yes'][oi], ['No', 'Yes'][ovf], ['Enabled', 'Disabled'][cal])))
                    elif defaults['format'] == 'general':
                       print((format % (n + offset, cycle, feng(time, '{0:11.3f}', 's'), "0x%05X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "0x%05X" % adcValue, feng(current, '{0:11.6f}', 'A'), ['No', 'Yes'][oi], ['No', 'Yes'][ovf], ['Enabled', 'Disabled'][cal])))
                    elif defaults['format'] == 'fixed':
                       print((format % (n + offset, cycle, feng(time, '{0:11.3f}', 's'), "0x%05X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "0x%05X" % adcValue, feng(current, '{0:11.6f}', 'A'), ['No', 'Yes'][oi], ['No', 'Yes'][ovf], ['Enabled', 'Disabled'][cal])))
                    elif defaults['format'] == 'hexadecimal':
                       print((format % (n + offset, cycle, feng(time, '{0:11.3f}', 's'), "0x%05X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "0x%05X" % adcValue, feng(current, '{0:11.6f}', 'A'), ['No', 'Yes'][oi], ['No', 'Yes'][ovf], ['Enabled', 'Disabled'][cal])))
                    elif defaults['format'] == 'scientific':
                       print((format % (n + offset, cycle, feng(time, '{0:11.3f}', 's'), "0x%05X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "0x%05X" % adcValue, feng(current, '{0:11.6f}', 'A'), ['No', 'Yes'][oi], ['No', 'Yes'][ovf], ['Enabled', 'Disabled'][cal])))
                    else:
                       print((format % (n + offset, cycle, feng(time, '{0:11.3f}', 's'), "0x%05X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "0x%05X" % adcValue, feng(current, '{0:11.6f}', 'A'), ['No', 'Yes'][oi], ['No', 'Yes'][ovf], ['Enabled', 'Disabled'][cal])))

            print()

    @staticmethod
    def plot(params):
        defaults = Params()
        defaults.update('addr', 0)
        defaults.update('addressing', 'relative')
        defaults.update('no', list(range(1024)))
        defaults.update(params)
        pins = defaults.pins

        no = defaults['no'];
        if len(no) == 0:
                return

        tab = " "*4

        for pin in  [pins[0]]:

            addr = defaults['addr'];
            no = defaults['no'];

            reg = regfile(pin.slot, pin.seg, pin.channel)
            firstItem = 0
            numItems = ((reg.peek(CHEZ.BD_SAMP_CNT) & CHEZ.BD_SAMP_CNT_VAL) >> CHEZ.BD_SAMP_CNT_VAL_OFFSET)
            lastItem = firstItem + numItems - 1;

            if defaults['addressing'] == 'absolute':
                no, offset = clampItems(no, 0, 1024)
            if defaults['addressing'] == 'relative' or defaults['addressing'] == None:
                no, offset = clampItems(no, 0, 1024, Rmin = 0, Rmax = lastItem)

            if len(no) == 0:
                continue

            addr = addr + offset;
            num = (max(no) - min(no) + 1)
            minNo = min(no)

            mem = SMEM(pin.slot, pin.seg, pin.channel).read(addr = addr * 2, num = num * 2)
            x = []
            y = []
            for n in range(num):
                if (n + minNo) in no:
                    oi = (mem[2 * n] >> 31) & 1
                    cal = (mem[2 * n] >> 30) & 1
                    ovf = (mem[2 * n] >> 29) & 1
                    adcValue = (mem[2 * n] >> 0) & (2 ** 18 - 1)
                    current = scale(adcValue, a0 = 0, a1 = CHEZ.DBG_BD_ADC_SAMP_VAL_LSB, q = 18)
                    cycle = ((mem[2 * n + 1] >> 16) & (2 ** 13 - 1))
                    time = cycle * 20
                    dacValue = (mem[2 * n + 1] >> 0) & (2 ** 16 - 1)
                    voltage = scale(dacValue, a0 = 0, a1 = CHEZ.BD_DAC_REF_VAL_LSB, q = 16)

                    if defaults['format'] == 'decimal':  x.append(cycle)
                    else: x.append(time)
                    y.append(current * 1e3)

            iteractive = 1
            warnings.filterwarnings("ignore", category = DeprecationWarning)
            if iteractive:
                plt.ion()

            fig = plt.figure()
            fig.suptitle("BDMS Sample Memory" , fontsize = 12, fontweight = 'bold')
            sub1 = fig.add_subplot(111)
            fig.subplots_adjust(top = 0.90, bottom = 0.10)
            sub1.set_title("Pin = %s, Site = %s, Resource = %s, Number of Samples = %d" % (pin.name, pin.site, pin.resourceName, numItems) , fontsize = 10)

            if defaults['format'] == 'decimal':  sub1.set_xlabel('Cycle No')
            else: sub1.set_xlabel('Time (us)')
            sub1.set_ylabel('Current (mA)')

            sub1.plot(x, y, 'k.', linewidth = 1.5)
            sub1.grid()

            if iteractive:
                try :
                    os.system("stty -echo")
                    _ = input()
                    os.system("stty echo")
                except:
                    os.system("stty echo")
                    _ = input("Press [enter] to continue.")
                pass
            else:
                plt.show()
            plt.close("all")

    ############################################################################
    @staticmethod
    def dispatch(params):
        """[bdsamples --pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Displays BDMS history memory
    Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --st=<arg>     - Specifies starting sample
      --sp=<arg>     - Specifies ending   sample
      --no=<arg>     - Specifies starting sample
      --num=<arg>    - Specifies number of samples
      --raw          - Displays in raw format

             Examples:
                bdsample --pins=:
                bdsample --pins=0,1 --sites=1
"""
        if 0: pass
        elif "--plot" in params['options']:  SampleMemory.plot(params)
        elif "--dump" in params['options']:  SampleMemory.dump(params)
        elif "--info" in params['options']:  SampleMemory.info(params)
        else:
            SampleMemory.dump(params)

registry['commands']['bdsamples'] = registry['commands']['bdsamples'] = SampleMemory.dispatch, "Displays BDMS sample memory"
registry['help']['commands']['bdsamples'] = SampleMemory.dispatch.__doc__

################################################################################
#
def reghelp(params):
    nohup ("firefox file:///opt/ltx/releases/$TARGET_NAME/inhouse/XDB/html/PHX/PHX_AT1x/index.htm")

################################################################################
#

registry['commands']['fv'] = forceV, "Forces voltage/ Displays voltage force"
registry['help']['commands']['fv'] = """

  fv  [arg] [--force | --all] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Forces voltage/ Displays voltage force
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --all          - Forces voltage on all selected pins. Without this option forces voltage on very first pin only.

  Examples:
      fv 10.4   ---pins=1,2,3  --all
      fv -12.2  --pins=P00
"""

registry['commands']['mi'] = measureI, "Takes single measure of current"
registry['help']['commands']['mi'] = """
  
  mi  [--force | --all] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Takes single measure of current
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
    
  Examples:
      mi  --pins=:
      mi  --pins=P00 --sites=1
"""


registry['commands']['regs'] = reghelp, "HTML register help"


registry['commands']['ical'] = ical, "Displays/Enables I CAL"
registry['help']['commands']['ical'] = """
  
  ical  [--enable] [--disable] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] [-l] - Displays/Enables I CAL
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --enable       - Enables  I cal
      --disable      - Disables I cal
    
  Examples:
      ical  --pins=:
      ical --disable  --pins=P00 --sites=1
      ical --eanabl  --pins=P00 --sites=1
"""


registry['commands']['dcal'] = dcal, "Displays/Enables D CAL"
registry['help']['commands']['dcal'] = """
  
  dcal  [--enable] [--disable] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] [-l] - Displays/Enables D CAL
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --enable       - Enables  I cal
      --disable      - Disables I cal
     
  Examples:
      dcal --pins=:
      dcal --disable --pins=P00 --sites=1
      dcal --eanable --pins=P00 --sites=1
"""

registry['commands']['bddac'] = bddac, "Forces voltage / Displays voltage force and calibartion table"
registry['help']['commands']['bd_dac'] = registry['help']['commands']['bddac'] = """

  bddac  [arg] [--force | --all] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Forces voltage / Displays voltage force and calibartion table
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --enable       - Enables  D cal
      --disable      - Disables D cal
      --cal          - Discplays calibration table
      --all          - Forces voltage on all selected pins. Without this option forces voltage on very first pin only.

  Examples:
      bddac 10.4   --pins=:
      bddac -12.2 --all --pins=0,1 --sites=1
      bddac --cal
"""

registry['commands']['bdadc'] = bdadc, "Displays single shot measurement of current and calibartion table"
registry['help']['commands']['bd_adc'] = registry['help']['commands']['bdadc'] = """
  
  bdadc  [arg] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Displays single shot measurement of current and calibartion table
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.
      --enable       - Enables  I cal
      --disable      - Disables I cal
      --cal          - Discplays calibration table

  Examples:
      bdadc --pins=:
      bdadc --pins=0,1 --sites=1
      bdadc --cal
"""


