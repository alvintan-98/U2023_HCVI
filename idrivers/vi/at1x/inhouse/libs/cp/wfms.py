#!/usr/bin/python3
import sys, os, itertools, datetime
from  .parser import parse, dispatch
from  ..generic.utils import mem32, clamp, dump, nohup, feng, ltoa, rdict, scale
from ..generic.registry import registry
from  .regfile import regfile
from  .tbus import CHEZ, isSim
from  .pins import Pins
from  .params import Params
from  .mem import *
import time as date

# import matplotlib.pyplot as plt
import random
import math
import pprint

try:
    import warnings
    import numpy as np
    import matplotlib.pyplot as plt
except:
    pass


################################################################################
#
def clamp(items, min, max):
    return [item for item in items if item < max and item >= min]

################################################################################
#
def clampItems(items, Amin, Amax, Rmin = None, Rmax = None):
    if Rmin == None: Rmin = Amin
    if Rmax == None: Rmax = Amax
    if len(items):
        minItem = min(items)
        items = [item - minItem for item in items if item + Rmin <= Rmax and item + Rmin >= Rmin]
        return items, minItem + Rmin - Amin
    else:
        return items, None

################################################################################
#
def add(items, value):
    return [item + value for item in items]


################################################################################
#
class WF_MEM(mem32):
    def __init__(self, slot, seg, pin):
        super(WF_MEM, self).__init__(size = 8192)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        regfile(slot = self.slot, seg = self.seg).poke(CHEZ.WF_SAMP_MEM_P, addr)
        data = regfile(slot = self.slot, seg = self.seg, pin = self.pin).read(CHEZ.WF_SAMP_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        regfile(slot = self.slot, seg = self.seg).poke(CHEZ.WF_SAMP_MEM_P, addr)
        regfile(slot = self.slot, seg = self.seg, pin = self.pin).write(CHEZ.WF_SAMP_MEM, data)

################################################################################
#
class WF_TREF(mem32):
    def __init__(self, slot, seg, pin):
        super(WF_TREF, self).__init__(size = 8192)
        self.slot = slot
        self.seg = seg
        self.pin = pin
        self.bank = (pin - 1) / 8

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg)
        bank = (self.bank << CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT_OFFSET) & CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT
        addr = (addr << CHEZ.WF_TREF_SAMP_MEM_P_ADR_OFFSET) & CHEZ.WF_TREF_SAMP_MEM_P_ADR
        reg.poke(CHEZ.WF_TREF_SAMP_MEM_P, CHEZ.WF_TREF_SAMP_MEM_P_ADR_WE | CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT_WE | addr | bank)
        data = reg.read(CHEZ.WF_TREF_SAMP_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg)
        bank = (self.bank << CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT_OFFSET) & CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT
        addr = (addr << CHEZ.WF_TREF_SAMP_MEM_P_ADR_OFFSET) & CHEZ.WF_TREF_SAMP_MEM_P_ADR
        reg.poke(CHEZ.WF_TREF_SAMP_MEM_P, CHEZ.WF_TREF_SAMP_MEM_P_ADR_WE | CHEZ.WF_TREF_SAMP_MEM_P_BANK_SELECT_WE | addr | bank)
        reg.write(CHEZ.WF_TREF_SAMP_MEM, data)

def memTest(params):
    for pin in params.pins:
        print("WF_SAMPLE_MEM memory test. Slot = %d; Segment = %d; Channel = %d." % (pin.slot, pin.seg, pin.pin))
        mem = WF_MEM(pin.slot, pin.seg, pin.pin)
        mem.test(mask = 2 ** 15 - 1)

################################################################################
#
class WF_POST_PROC_RES(mem32):
    def __init__(self, slot, seg, pin):
        super(WF_POST_PROC_RES, self).__init__(size = 12)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(CHEZ.WF_POST_PROC_RES_P, addr)
        data = reg.read(CHEZ.WF_POST_PROC_RES, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(CHEZ.WF_POST_PROC_RES_P, addr)
        reg.write(CHEZ.WF_POST_PROC_RES, data)

################################################################################
#
class WF_POST_PROC_SRCH_RES(mem32):
    def __init__(self, slot, seg, pin):
        super(WF_POST_PROC_SRCH_RES, self).__init__(size = 192)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(CHEZ.WF_POST_PROC_SRCH_RES_P, addr)
        data = reg.read(CHEZ.WF_POST_PROC_SRCH_RES, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(CHEZ.WF_POST_PROC_SRCH_RES_P, addr)
        reg.write(CHEZ.WF_POST_PROC_SRCH_RES, data)

################################################################################
#
def dumpCalTable(params):
    
    format1  = "%8s%8s%12s"
    format2  = "%19s%21s%21s%21s%21s%21s%21s%21s"
    print(format1 % ("", "", ""), end=' ') 
    print(format2 % ("-8192 to -6145","-6144 to -4097","-4096 to -2049","-2048 to -1","0 to 2047","2048 to 4095","4096 to 6143","6144 to 8191" ))
    print(format1 % ("Pin", "Site", "Resource"), end=' ')
    print(format2 % ("gain    offset","gain    offset","gain    offset","gain    offset","gain    offset","gain    offset","gain    offset","gain    offset"))
    print(format1 % ("---", "----", "--------"), end=' ') 
    print(format2 % ("-"*19,"-"*19,"-"*19,"-"*19,"-"*19,"-"*19,"-"*19,"-"*19 ))
    for pin in params.pins:
        reg = regfile(pin.slot, pin.seg, pin.pin)
        reg.write(CHEZ.WF_VCAL_GAIN_P, 0)
        gain = reg.read(CHEZ.WF_VCAL_GAIN,   8)
        reg.write(CHEZ.WF_VCAL_OFFSET_P, 0)
        offset = reg.read(CHEZ.WF_VCAL_OFFSET,   8)
        print(format1 % (pin.name, pin.site, pin.resourceName), end=' ')
        for i in range(8):
            if 'general'== params['format']:
                print(" %8.6g, %8.6g " % (scale(gain[i], 0, CHEZ.WF_VCAL_GAIN_VAL_LSB, 15), scale(offset[i], 0, CHEZ.WF_VCAL_OFFSET_VAL_LSB, 14)), end=' ')
            else:
                print(" %08x, %08x "  %(gain[i],offset[i]), end=' ')    
        
        print()    
            
    pass

################################################################################
#
def retrieveSearchResults(params):
    defaults = Params();
    defaults.update(params)
    results = rdict()
    for pin in params.pins:
        reg = regfile(pin.slot, pin.seg, pin.pin)
        resolution = 20e-9
        if (reg.peek(CHEZ.WF_CSR) & CHEZ.WF_CSR_EQ_TIME_SAMPLING) >> CHEZ.WF_CSR_EQ_TIME_SAMPLING_OFFSET :
            resolution = 1e-9
        else:
            resolution = resolution * (((reg.peek(CHEZ.WF_SAMP_SKIP_SZ) & CHEZ.WF_SAMP_SKIP_SZ_VAL) >> CHEZ.WF_SAMP_SKIP_SZ_VAL_OFFSET) + 1)
        mem = WF_POST_PROC_SRCH_RES(pin.slot, pin.seg, pin.pin)
        searchResults  = mem.read(0, 192)
        results[pin]['rare'] = searchResults;
        
        a0 = 0
        a1 = CHEZ.WF_POST_PROC_RES_DATA_LSB
        Q = 15

        for levelNo in range(6):
            data = searchResults[32 * levelNo:32 * levelNo + 32]
            results[pin]['raw'][["Trl","Trm","Trh","Tfl","Tfm","Tfh"][levelNo]]['integer values'] = []
            results[pin]['raw'][["Trl","Trm","Trh","Tfl","Tfm","Tfh"][levelNo]]['float values'] = []
            results[pin]['levels'][["Trl","Trm","Trh","Tfl","Tfm","Tfh"][levelNo]] = scale(((regfile(pin.slot, pin.seg, pin.pin).peek([CHEZ.WF_RISE_LEVEL_LOW,CHEZ.WF_RISE_LEVEL_MID,CHEZ.WF_RISE_LEVEL_HIGH, CHEZ.WF_FALL_LEVEL_LOW, CHEZ.WF_FALL_LEVEL_MID, CHEZ.WF_FALL_LEVEL_HIGH][levelNo]) & CHEZ.WF_RISE_LEVEL_LOW_VAL) >> CHEZ.WF_RISE_LEVEL_LOW_VAL_OFFSET)& 0x7FFF, a0, a1, Q)
                         
            results[pin]['levels'][["Trl", "Trm", "Trh", "Tfl", "Tfm", "Tfh"][levelNo]] += 1e-11 * levelNo;
                         
            for i in range(16):
                word0 = data[2 * i + 0];
                word1 = data[2 * i + 1];
                if word0 & 0x8000:
                    sampleNo = word0 & 0x1FFF
                    levelAfter  = scale((word1 >> 16) & 0x7FFF , a0, a1, Q)
                    levelBefore = scale(word1 & 0x7FFF, a0, a1, Q);
                    level   = results[pin]['levels'][["Trl","Trm","Trh","Tfl","Tfm","Tfh"][levelNo]]
                    edgeTime = (sampleNo - (levelAfter - level) / (levelAfter - levelBefore)) * resolution;
                    """
        ------- E - SKIP_SZ V --          Time    O           Above O           Below
        3322222 2 2 2221111 1 11 1110000000000    3 322222222221111 1 111110000000000
        1098765 4 3 2109876 5 43 2109876543210    1 098765432109876 5 432109876543210
        ------- - - ------- - -- -------------    - --------------- - ---------------
     0: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
     2: 0000000 0 0 0000000 1 00 0000000000101    0 111101111011101 0 111101001111100
     4: 0000000 0 0 0000000 1 00 0000000000111    0 111111010011111 0 111110100111110
     6: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
     8: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
    10: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
        0000000 0 0 0000000 1 00 0000001100100
        0000000 1 0 0000000 1 00 0000000110010
    """
                    E = (word0 >> 24) & 1
                    SKIP_SZ =  (word0 >> 16) & 0x7F      
                    
                    results[pin]['raw'][["Trl","Trm","Trh","Tfl","Tfm","Tfh"][levelNo]]['integer values'].append({'E':E, 'SKIP_SZ':SKIP_SZ, 'sample':sampleNo , 'before': (word1 & 0x7FFF), 'after':(word1 >> 16)})
                    results[pin]['raw'][["Trl","Trm","Trh","Tfl","Tfm","Tfh"][levelNo]]['float values'].append({'E':E, 'SKIP_SZ':SKIP_SZ, 'sample':(word0 & 0x1FFF)* resolution , 'before':levelBefore, 'after': levelAfter, 'time':edgeTime})
                    results[pin]['well-done'][edgeTime]=["Trl","Trm","Trh","Tfl","Tfm","Tfh"][levelNo]
                        
        ########################################################################
        # Tref
        registers = results[pin]['Registers']
        registers['WF_TREF_SAMP_CNT'] = (reg.peek(CHEZ.WF_TREF_SAMP_CNT_BANK_A) & CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET
        registers['WF_TREF_H2L_RESULT'] = reg.peek(CHEZ.WF_TREF_H2L_RESULT)
        registers['WF_TREF_L2H_RESULT'] = reg.peek(CHEZ.WF_TREF_L2H_RESULT)
            
        tref = results[pin]['Tref']

        tref["Count"] = (registers['WF_TREF_SAMP_CNT'] & CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET;
        tref["Decimation"] = (registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ_OFFSET
        tref["Rate"] = 1e-9 / 7 if ((registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_H2L_RESULT_EQ_TIME_SAMPLING) >> CHEZ.WF_TREF_H2L_RESULT_EQ_TIME_SAMPLING_OFFSET)  else 20e-9 / 14

        tref["Rise"]['SampleNo'] = (registers['WF_TREF_L2H_RESULT'] & CHEZ.WF_TREF_L2H_RESULT_VAL) >> CHEZ.WF_TREF_L2H_RESULT_VAL_OFFSET
        tref["Rise"]['Time'] = float('nan')

        if registers['WF_TREF_L2H_RESULT'] & CHEZ.WF_TREF_L2H_RESULT_VALID:
            tref["Rise"]['Time'] = tref["Rate"] * tref["Rise"]['SampleNo']

        tref["Fall"]['SampleNo'] = (registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_H2L_RESULT_VAL) >> CHEZ.WF_TREF_H2L_RESULT_VAL_OFFSET;
        tref["Fall"]['Time'] = float('nan')

        if registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_H2L_RESULT_VALID:
                tref["Fall"]['Time'] = tref["Rate"] * tref["Fall"]['SampleNo']

            
#    results.dump()
    return results                    
    

def dumpSearchResults(params):

    defaults = Params();
    defaults.update('columns',8);
    defaults.update('doneness',"well-done");
    defaults.update(params)
    results = retrieveSearchResults(params);
    doneness = defaults['doneness']
    columns = defaults['columns']
    radix = defaults['radix'] 
    
    if doneness == 'rare':
        for pin in params.pins:
            dump(results[pin]['rare'],columns=columns, radix=params.radix)

    elif doneness == 'raw':        
        if  'general' == params['format'] or 'scientific' == params['format'] or 'ehginnering' == params['format']:
            format = "%10s%6s%14s%10s%10s%16s%16s%16s%10s%8s"
            if "--comma" in params['options']:
                format = "s,".join(format.split("s"))
            print(format %("Pin", "Site", "Resource", "Event", "No", "  Time", "Level Before", "Level After","EQ_SAMP", "SKIP_SZ" ))
            print(format %("---", "----", "--------", "-----", "--", "------", "------------", "-----------","-------", "-------" ))

        else:
                
            format = "%10s%6s%14s%10s%10s%16s%16s%16s%10s%8s"
            if "--comma" in params['options']:
                format = "s,".join(format.split("s"))
            print(format %("Pin", "Site", "Resource", "Event", "No", "Sample", "Level Before", "Level After","EQ_SAMP", "SKIP_SZ"  ))
            print(format %("---", "----", "--------", "-----", "--", "------", "------------", "-----------", "-------", "-------" ))
        
        for pin in params.pins:
            for item in results[pin][doneness]:
                if  'general' == params['format']:
                    vals = results[pin][doneness][item]['float values']
                    for i in range(len(vals)):
                        print(format % (pin.name, pin.site, pin.resourceName, item, i, "%14.8g" % vals[i]['sample'],  "%14.8g"% vals[i]['before'], "%14.8g"% vals[i]['after'], "%1d" % vals[i]['E'], "%3d" % vals[i]['SKIP_SZ']))
                elif 'scientific' == params['format']:
                    vals = results[pin][doneness][item]['float values']
                    for i in range(len(vals)):
                        print(format % (pin.name, pin.site, pin.resourceName, item, i, "%14.7e" % vals[i]['sample'],  "%14.7e"% vals[i]['before'], "%14.7e"% vals[i]['after'], "%1d" % vals[i]['E'], "%3d" % vals[i]['SKIP_SZ']))        
                elif 'engineering' == params['format'] or  'default' == params['format']:
                    vals = results[pin][doneness][item]['float values']
                    for i in range(len(vals)):
                        print(format % (pin.name, pin.site, pin.resourceName, item, i, feng(vals[i]['sample'], format = '{0:%d.%df}' % (12, 4), unit = 's'), feng(vals[i]['before'], format = '{0:%d.%df}' % (12, 4), unit = 'V'), feng(vals[i]['after'], format = '{0:%d.%df}' % (12, 4), unit = 'V'), "%1d" % vals[i]['E'], "%3d" % vals[i]['SKIP_SZ']))        
                else:
                    vals = results[pin][doneness][item]['integer values']
                    for i in range(len(vals)):
                        print(format % (pin.name, pin.site, pin.resourceName, item, i, vals[i]['sample'],  ltoa(vals[i]['before'], radix=radix),  ltoa(vals[i]['after'],radix=radix), "%1d" % vals[i]['E'], "%3d" % vals[i]['SKIP_SZ']))
    elif doneness == 'well-done':
        format = "%10s%6s%14s%16s%16s%16s%16s%16s%16s%16s%16s"
        if "--comma" in params['options']:
            format = "s,".join(format.split("s"))
        print(format %("Pin", "Site", "Resource", "Tref Rise", "Tref Fall", "Trl", "Trm", "Trh", "Tfh", "Tfm", "Tfl" ))
        print(format %("---", "----", "--------", "---------", "---------",  "---", "---", "---", "---", "---", "---" ))
        
        for pin in params.pins:
            lineNo = 0
            lines = rdict()
            lines[lineNo] = [None,None,None,None,None,None]

            prev = -999
            for item in sorted(results[pin]['well-done']):
                curr = {"Trl":0, "Trm":1, "Trh":2, "Tfh":3, "Tfm":4, "Tfl":5}[results[pin]['well-done'][item]];
                if curr <= prev:
                    lineNo += 1; 
                    lines[lineNo] = [None,None,None,None,None,None]
                prev = curr    
                
                if results[pin]['well-done'][item] == 'Trl': lines[lineNo][0] = item;
                elif results[pin]['well-done'][item] == 'Trm': lines[lineNo][1] = item;
                elif results[pin]['well-done'][item] == 'Trh': lines[lineNo][2] = item;
                elif results[pin]['well-done'][item] == 'Tfh': lines[lineNo][3] = item;
                elif results[pin]['well-done'][item] == 'Tfm': lines[lineNo][4] = item;
                elif results[pin]['well-done'][item] == 'Tfl': lines[lineNo][5] = item;
            
            if lines[lineNo] == [None,None,None,None,None,None]: del lines[lineNo]
            
            tref = results[pin]['Tref']
            
            if  'general' == params['format']:  
                Trref = "%14.8g" % tref["Rise"]['Time']
                Tfref = "%14.8g" % tref["Fall"]['Time']
            elif 'scientific' == params['format']: 
                Trref = "%14.5e" % tref["Rise"]['Time']
                Tfref = "%14.5e" % tref["Fall"]['Time']
            else: #elif 'engineering' == params['format'] or  'default' == params['format']:  
                Trref =  feng(tref["Rise"]['Time'], format = '{0:%d.%df}' % (12, 4), unit = 's')
                Tfref =  feng(tref["Fall"]['Time'], format = '{0:%d.%df}' % (12, 4), unit = 's')
            
            tref["Rise"]['Time']
            tref["Fall"]['Time']
            
            for lineNo in range(len(lines)):        
                for i in range(6):
                    if lines[lineNo][i]:
                        if  'general' == params['format']:  lines[lineNo][i] = "%14.8g" % lines[lineNo][i]
                        elif 'scientific' == params['format']:  lines[lineNo][i] = "%14.7e" % lines[lineNo][i]
                        elif 'engineering' == params['format'] or  'default' == params['format']:  lines[lineNo][i] = feng(lines[lineNo][i], format = '{0:%d.%df}' % (12, 4), unit = 's')
                    else: lines[lineNo][i] = "-"
                    
            for lineNo in range(len(lines)):        
                if lineNo == 0:
                    print(format % ((pin.name, pin.site, pin.resourceName, Trref, Tfref) +  tuple(lines[lineNo])))
                else:   
                    print(format % (("", "", "","","") + tuple(lines[lineNo])))
            if lineNo > 1: print()    

    print()        


################################################################################
#
def dumpSamples(params):

    defaults = Params();
    defaults.update('width', 132);
    defaults.update('addressing', 'relative')
    defaults.update(params)

    addr = defaults['addr']
    abc = defaults['abc']
    radix = defaults['radix']
    columns = defaults['columns']
    width = defaults['width']

    if 'raw' == defaults['format']:
        for pin in defaults.pins:
            no = defaults['no'];
            no = no if no else range(128)
            no, offset = clampItems(no, 0, 16384)
            addr = min(no) + offset
            num = max(no) - min(no) + 1
            if num:
                print("Pin = %s; Site = %s; Resource = %s;" % (pin.name, pin.site, pin.resourceName))
                mem = WF_MEM(pin.slot, pin.seg, pin.pin)
                mem.dump(addr = addr, num = num, radix = radix, abc = abc, columns = columns)

    else:
        for pin in defaults.pins:
            firstItem = 0
            reg = regfile(pin.slot, pin.seg, pin.channel)
            numItems = ((reg.peek(CHEZ.WF_SAMP_CNT) & CHEZ.WF_SAMP_CNT_VAL) >> CHEZ.WF_SAMP_CNT_VAL_OFFSET)
            lastItem = numItems + firstItem - 1

            no = defaults['no'];
            if defaults['addressing'] == 'absolute':
                no = no if no else range(128)
                no, offset = clampItems(no, 0, 16384)
            if defaults['addressing'] == 'relative' or defaults['addressing'] == None:
                no = no if no else range(16384)
                no, offset = clampItems(no, 0, 16384, Rmin = 0, Rmax = lastItem)

            print("Pin = %s; Site = %s; Resource = %s; Number of samples = %d" % (pin.name, pin.site, pin.resourceName, numItems))

            if len(no) == 0:
                continue

            addr = min(no) + offset
            num = max(no) - min(no) + 1


            resolution = 20e-9
            if (regfile(pin.slot, pin.seg, pin.pin).peek(CHEZ.WF_CSR) & CHEZ.WF_CSR_EQ_TIME_SAMPLING) >> CHEZ.WF_CSR_EQ_TIME_SAMPLING_OFFSET :
                resolution = 1e-9
            else:
                resolution = resolution * (((regfile(pin.slot, pin.seg, pin.pin).peek(CHEZ.WF_SAMP_SKIP_SZ) & CHEZ.WF_SAMP_SKIP_SZ_VAL) >> CHEZ.WF_SAMP_SKIP_SZ_VAL_OFFSET) + 1)


            mem = WF_MEM(pin.slot, pin.seg, pin.pin)
            data = mem.read(addr, num = num)

            time = addr * resolution

            if columns == None:
                 columns = 10
            format = "%7s%13s %s"
            separator = ' '
            if "--comma" in params['options']:
                format = "s,".join(format.split("s"))
                separator = ', '

            if 'engineering' == defaults['format'] or 'default' == defaults['format']:
                print((format % ("No", "Time", separator.join(feng(resolution * col, format = '{0:%d.%df}' % (12, 4), unit = 's') for col in range(columns)))))
                print((format % ("--", "----", separator.join(" --------------" for col in range(columns)))))
            elif 'general' == defaults['format']:
                print((format % ("No", "Time", separator.join((('{0:%d.%df}') % (12, 9)).format(resolution * col) for col in range(columns)))))
                print((format % ("--", "----", separator.join("-"*12 for col in range(columns)))))
            elif 'scientific' == defaults['format']:
                print((format % ("No", "Time", separator.join((('{0:%d.%de}') % (13, 5)).format(resolution * col) for col in range(columns)))))
                print((format % ("--", "----", separator.join("-"*13 for col in range(columns)))))
            elif 'hex' == defaults['format'] or 'hexadecimal' == defaults['format']:
                print((format % ("No", "Time", separator.join(('{0:+%dx}' % (13)).format(1 * col) for col in range(columns)))))
                print((format % ("--", "----", separator.join("-"*13 for col in range(columns)))))    

            format = "%6s %s %s"
            separator = ' '
            if "--comma" in params['options']:
                format = "s,".join(format.split("s"))
                separator = ', '

            while data:
                line = data[:columns]
                data = data[columns:]
                
                if 'engineering' == defaults['format'] or 'default' == defaults['format']:
                    print((format % (addr, feng(time, format = '{0:%d.%df}' % (10, 4), unit = 's'), separator.join(feng(scale(val & 0x7FFF, 0, CHEZ.WF_SAMP_MEM_VAL_LSB, q = 15), format = '{0:%d.%df}' % (12, 3), unit = 'V') for val in line))))
                elif 'general' == defaults['format']:
                    print((format % (addr, ('{0:%d.%df}' % (13, 8)).format(time), separator.join(('{0:%d.%dg}' % (12, 8)).format(scale(val & 0x7FFF, 0, CHEZ.WF_SAMP_MEM_VAL_LSB, q = 15)) for val in line))))
                elif 'scientific' == defaults['format']:
                    print((format % (addr, ('{0:%d.%de}' % (13, 3)).format(time), separator.join(('{0:%d.%de}' % (13, 5)).format(scale(val & 0x7FFF, 0, CHEZ.WF_SAMP_MEM_VAL_LSB, q = 15)) for val in line))))
                elif 'hex' == defaults['format'] or 'hexadecimal' == defaults['format']:
                    print((format % (addr, ('{0:%d.%de}' % (13, 3)).format(time), separator.join(('   0x%08x'% val) for val in line))))    
                addr += columns
                time += columns * resolution
            print()

################################################################################
#
def dumpAwav(params):

    defaults = Params();
    defaults.update(params)
    no = params['no']

    if '--samples' in params['options']:
        samples = retrieveWaveformSamples(params)

        for pin in params.pins:
            rate = samples[pin]['waveform']['rate'] * (samples[pin]['waveform']['no'][1] - samples[pin]['waveform']['no'][0])
            offset = samples[pin]['waveform']['rate'] * samples[pin]['waveform']['no'][0]
            print("""/* AWAV File */
version awav 0 2 0;
date %s;
time %s;
name = "%s";
type = rrect;
size = %d;
sample_interval = %20.15e;
offset = %e;
x_units = "s ";
y_units = "V ";
pattern;
!Value""" % ("%s" % date.strftime("%d %m %Y") , "%s" % date.strftime("%H %M %S") , "Pin = %s; Site = %s; Resource = %s; Number of samples = %d" % (pin.name, pin.site, pin.resourceName, samples[pin]['waveform']['num']), len(samples[pin]['waveform']['no']), rate, offset))
            for n, v in zip(samples[pin]['waveform']['no'], samples[pin]['waveform']['value']):
                print(('{0:+%d.%de};' % (0, 12)).format(v), "\t!%d" % n)
            print ('pattern_end;')

################################################################################
    elif  '--tref' in params['options']:
        samples = retrieveTrefSamples(params.pins, no)

        for pin in params.pins:
            rate = samples[pin]['time'][1] - samples[pin]['time'][0]
            offset = samples[pin]['no'][0]
            print("""/* AWAV File */
version awav 0 2 0;
date %s;
time %s;
name = "%s";
type = rrect;
size = %d;
sample_interval = %20.15e;
offset = %e;
x_units = "s ";
y_units = "V ";
pattern;
!Value""" % ("%s" % date.strftime("%d %m %Y") , "%s" % date.strftime("%H %M %S") , "Pin = %s; Site = %s; Resource = %s; Number of samples = %d" % (pin.name, pin.site, pin.resourceName, samples[pin]['num']), len(samples[pin]['no']), rate, offset))
            for n, v in zip(samples[pin]['no'], samples[pin]['value']):
                print(('{0:+%d.%de};' % (0, 12)).format(v), "\t!%d" % n)
            print ('pattern_end;')

def dumpTref(params):

    defaults = Params();
    defaults.update('columns', 1)
    defaults.update(params)

    addr = defaults['addr']
    abc = defaults['abc']
    radix = defaults['radix']
    num = defaults['num']
    columns = defaults['columns']
    width = defaults['width']
    no = defaults['no']
    pins = defaults.pins


    tref = retrieveTrefSamples(pins, no=no)

    if 'raw' == defaults['format']:
        for pin in defaults.pins:
            print("Pin = %s; Site = %s; Resource = %s;" % (pin.name, pin.site, pin.resourceName))
            dump(tref[pin]['raw'], addr = 0, radix = 2, abc = abc, columns = 1)

    else:
        for pin in defaults.pins:
            print("Pin = %s; Site = %s; Resource = %s; Number of samples = %d" % (pin.name, pin.site, pin.resourceName, tref[pin]['num'])) 
            if len(tref[pin]['no']) == 0:
                continue

            if columns == None:
                 columns = 10

            format = "%7s%15s%8s"
            separator = ' '
            if "--comma" in params['options']:
                format = "s,".join(format.split("s"))

            print((format % ("No", "Time", "Value")))
            print((format % ("--", "----", " ----")))

            format = "%7s%15s%8s"
            if "--comma" in params['options']:
                format = "s,".join(format.split("s"))
                separator = ', '

            for i in zip(tref[pin]['no'], tref[pin]['time'], tref[pin]['value']):
                print((format % (i[0], "%15.7e" % i[1], i[2])))


################################################################################
#
def retrieveSetup(pins):
    setup = rdict();

    for pin in pins:
        reg = regfile(pin.slot, pin.seg, pin.pin)

        registers = setup[pin]['Registers']
        registers['WF_CSR'] = reg.peek(CHEZ.WF_CSR);
        registers['WF_PINS'] = reg.peek(CHEZ.WF_PINS)
        registers['WF_SAMP_SZ'] = reg.peek(CHEZ.WF_SAMP_SZ)
        registers['WF_SAMP_SKIP_SZ'] = reg.peek(CHEZ.WF_SAMP_SKIP_SZ)
        registers['WF_SAMP_CNT'] = reg.peek(CHEZ.WF_SAMP_CNT)
        registers['WF_POST_PROC_SAMP_SZ'] = reg.peek(CHEZ.WF_POST_PROC_SAMP_SZ)
        registers['WF_LEVEL_DETECT_SAMP_SZ'] = reg.peek(CHEZ.WF_LEVEL_DETECT_SAMP_SZ)

        if (registers['WF_CSR'] & CHEZ.WF_CSR_EQ_TIME_SAMPLING) >> CHEZ.WF_CSR_EQ_TIME_SAMPLING_OFFSET :
            sampleRate = 1e-9
        else:
            sampleRate = (((registers['WF_SAMP_SKIP_SZ'] & CHEZ.WF_SAMP_SKIP_SZ_VAL) >> CHEZ.WF_SAMP_SKIP_SZ_VAL_OFFSET) + 1) * 20e-9

        setup[pin]['Rate'] = sampleRate
        setup[pin]['Samples'] = ((registers['WF_SAMP_SZ'] & CHEZ.WF_SAMP_SZ_VAL) >> CHEZ.WF_SAMP_SZ_VAL_OFFSET)
        if (registers['WF_CSR'] & CHEZ.WF_CSR_EQ_TIME_SAMPLING) >> CHEZ.WF_CSR_EQ_TIME_SAMPLING_OFFSET :
            setup[pin]['Samples'] *= 20;
        if not setup[pin]['Samples']: setup[pin]['Samples'] = 8192

        levels = setup[pin]['Levels']

        levels['Raw']['Rise']['Vol'] = (reg.peek(CHEZ.WF_RISE_LEVEL_LOW) & CHEZ.WF_RISE_LEVEL_LOW_VAL) >> CHEZ.WF_RISE_LEVEL_LOW_VAL_OFFSET
        levels['Raw']['Rise']['Vmid'] = (reg.peek(CHEZ.WF_RISE_LEVEL_MID) & CHEZ.WF_RISE_LEVEL_MID_VAL) >> CHEZ.WF_RISE_LEVEL_MID_VAL_OFFSET
        levels['Raw']['Rise']['Voh'] = (reg.peek(CHEZ.WF_RISE_LEVEL_HIGH) & CHEZ.WF_RISE_LEVEL_HIGH_VAL) >> CHEZ.WF_RISE_LEVEL_HIGH_VAL_OFFSET
        levels['Raw']['Fall']['Vol'] = (reg.peek(CHEZ.WF_FALL_LEVEL_LOW) & CHEZ.WF_FALL_LEVEL_LOW_VAL) >> CHEZ.WF_FALL_LEVEL_LOW_VAL_OFFSET
        levels['Raw']['Fall']['Vmid'] = (reg.peek(CHEZ.WF_FALL_LEVEL_MID) & CHEZ.WF_FALL_LEVEL_MID_VAL) >> CHEZ.WF_FALL_LEVEL_MID_VAL_OFFSET
        levels['Raw']['Fall']['Voh'] = (reg.peek(CHEZ.WF_FALL_LEVEL_HIGH) & CHEZ.WF_FALL_LEVEL_HIGH_VAL) >> CHEZ.WF_FALL_LEVEL_HIGH_VAL_OFFSET

        Q = 15


        if 1:
            levels['Real']['Rise']['Vol'] = scale(levels['Raw']['Rise']['Vol'] , 0 , CHEZ.WF_RISE_LEVEL_LOW_VAL_LSB, Q);
            levels['Real']['Rise']['Vmid'] = scale(levels['Raw']['Rise']['Vmid'], 0 , CHEZ.WF_RISE_LEVEL_MID_VAL_LSB, Q);
            levels['Real']['Rise']['Voh'] = scale(levels['Raw']['Rise']['Voh'] , 0 , CHEZ.WF_RISE_LEVEL_HIGH_VAL_LSB, Q);
            levels['Real']['Fall']['Vol'] = scale(levels['Raw']['Fall']['Vol'] , 0 , CHEZ.WF_FALL_LEVEL_LOW_VAL_LSB, Q);
            levels['Real']['Fall']['Vmid'] = scale(levels['Raw']['Fall']['Vmid'], 0 , CHEZ.WF_FALL_LEVEL_MID_VAL_LSB, Q);
            levels['Real']['Fall']['Voh'] = scale(levels['Raw']['Fall']['Voh'] , 0 , CHEZ.WF_FALL_LEVEL_HIGH_VAL_LSB, Q);
        else:
            levels['Real']['Rise']['Vol'] = scale(levels['Raw']['Rise']['Vol'] , 0 , 1.77e-3, Q);
            levels['Real']['Rise']['Vmid'] = scale(levels['Raw']['Rise']['Vmid'], 0 , 1.77e-3, Q);
            levels['Real']['Rise']['Voh'] = scale(levels['Raw']['Rise']['Voh'] , 0 , 1.77e-3, Q);
            levels['Real']['Fall']['Vol'] = scale(levels['Raw']['Fall']['Vol'] , 0 , 1.77e-3, Q);
            levels['Real']['Fall']['Vmid'] = scale(levels['Raw']['Fall']['Vmid'], 0 , 1.77e-3, Q);
            levels['Real']['Fall']['Voh'] = scale(levels['Raw']['Fall']['Voh'] , 0 , 1.77e-3, Q);

    return setup

################################################################################
#

def retrieveResults(pins):
    """
        ------- E - SKIP_SZ V --          Time    O           Above O           Below
        3322222 2 2 2221111 1 11 1110000000000    3 322222222221111 1 111110000000000
        1098765 4 3 2109876 5 43 2109876543210    1 098765432109876 5 432109876543210
        ------- - - ------- - -- -------------    - --------------- - ---------------
     0: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
     2: 0000000 0 0 0000000 1 00 0000000000101    0 111101111011101 0 111101001111100
     4: 0000000 0 0 0000000 1 00 0000000000111    0 111111010011111 0 111110100111110
     6: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
     8: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
    10: 0000000 0 0 0000000 0 00 0000000000000    0 000000000000000 0 000000000000000
    """
    results = rdict();
    setup = retrieveSetup(pins)

    for pin in pins:
        buffer = WF_POST_PROC_RES(pin.slot, pin.seg, pin.pin).read(0, 12)
#        buffer = [0]*12

        registers = results[pin]['Registers']
        registers['EQ_TIME_SAMPLING'] = (buffer[0] >> 24) & 1
        registers['WF_SAMP_DECIMATION'] = ((buffer[0] >> 16) & 0x7F)

        reg = regfile(pin.slot, pin.seg, pin.pin)
        registers['WF_SAMP_CNT'] = (reg.peek(CHEZ.WF_SAMP_CNT) & CHEZ.WF_SAMP_CNT_VAL) >> CHEZ.WF_SAMP_CNT_VAL_OFFSET
        if 1:
            registers['WF_TREF_SAMP_CNT'] = (reg.peek(CHEZ.WF_TREF_SAMP_CNT_BANK_A) & CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET
            registers['WF_TREF_H2L_RESULT'] = reg.peek(CHEZ.WF_TREF_H2L_RESULT)
            registers['WF_TREF_L2H_RESULT'] = reg.peek(CHEZ.WF_TREF_L2H_RESULT)
        else:
            registers['WF_TREF_SAMP_CNT'] = 0
            registers['WF_TREF_H2L_RESULT'] = 0
            registers['WF_TREF_L2H_RESULT'] = 0

        if not registers['EQ_TIME_SAMPLING']:
            sampleRate = 20e-9 * (registers['WF_SAMP_DECIMATION'] + 1)
        else:
            sampleRate = 1e-9

        results[pin]['Count'] = registers['WF_SAMP_CNT'];
        if isSim(): results[pin]['Count'] = setup[pin]['Samples']
        results[pin]['Rate'] = sampleRate;

        Q = 15
        shift = 16
        mask = 2 ** Q - 1
        levels = results[pin]['Levels']

        levels['Above']['Raw']['Rise']['Vol'] = (buffer[1] >> shift) & mask
        levels['Above']['Raw']['Rise']['Vmid'] = (buffer[3] >> shift) & mask
        levels['Above']['Raw']['Rise']['Voh'] = (buffer[5] >> shift) & mask
        levels['Below']['Raw']['Fall']['Vol'] = (buffer[7] >> shift) & mask
        levels['Below']['Raw']['Fall']['Vmid'] = (buffer[9] >> shift) & mask
        levels['Below']['Raw']['Fall']['Voh'] = (buffer[11] >> shift) & mask

        shift = 0

        levels['Below']['Raw']['Rise']['Vol'] = (buffer[1] >> shift) & mask
        levels['Below']['Raw']['Rise']['Vmid'] = (buffer[3] >> shift) & mask
        levels['Below']['Raw']['Rise']['Voh'] = (buffer[5] >> shift) & mask
        levels['Above']['Raw']['Fall']['Vol'] = (buffer[7] >> shift) & mask
        levels['Above']['Raw']['Fall']['Vmid'] = (buffer[9] >> shift) & mask
        levels['Above']['Raw']['Fall']['Voh'] = (buffer[11] >> shift) & mask

        if 1:
            a0 = 0
            a1 = CHEZ.WF_RISE_LEVEL_LOW_VAL_LSB
            levels = results[pin]['Levels']['Above']

            levels['Real']['Rise']['Vol'] = scale(levels['Raw']  ['Rise']['Vol'] , a0, a1, Q)
            levels['Real']['Rise']['Vmid'] = scale(levels['Raw'] ['Rise']['Vmid'], a0, a1, Q)
            levels['Real']['Rise']['Voh'] = scale(levels['Raw']  ['Rise']['Voh'], a0, a1, Q)
            levels['Real']['Fall']['Vol'] = scale (levels['Raw'] ['Fall']['Vol'], a0, a1, Q)
            levels['Real']['Fall']['Vmid'] = scale(levels['Raw'] ['Fall']['Vmid'], a0, a1, Q)
            levels['Real']['Fall']['Voh'] = scale (levels['Raw'] ['Fall']['Voh'] , a0, a1, Q)

            levels = results[pin]['Levels']['Below']

            levels['Real']['Rise']['Vol'] = scale(levels['Raw'] ['Rise'] ['Vol'] , a0, a1, Q)
            levels['Real']['Rise']['Vmid'] = scale(levels['Raw']['Rise'] ['Vmid'], a0, a1, Q)
            levels['Real']['Rise']['Voh'] = scale(levels['Raw'] ['Rise'] ['Voh'], a0, a1, Q)
            levels['Real']['Fall']['Vol'] = scale (levels['Raw']['Fall'] ['Vol'], a0, a1, Q)
            levels['Real']['Fall']['Vmid'] = scale(levels['Raw']['Fall']['Vmid'], a0, a1, Q)
            levels['Real']['Fall']['Voh'] = scale (levels['Raw']['Fall'] ['Voh'] , a0, a1, Q)

        if '--sim' in registry['params']['options']:  # qqq

            levels = results[pin]['Levels']
            for edge, level in [('Rise', 'Vol'), ('Rise', 'Vmid'), ('Rise', 'Voh'), ('Fall', 'Vol'), ('Fall', 'Vmid'), ('Fall', 'Voh')]:
                levels['Above']['Real'][edge][level] = setup[pin]['Levels']['Real'][edge][level] + 0.5
                levels['Below']['Real'][edge][level] = setup[pin]['Levels']['Real'][edge][level] - 0.5


        mask = 0xFFF
        shift = 0
        times = results[pin]['Times']
        times['Above']['Raw']['Rise']['Vol'] = (buffer[0] >> shift) & mask
        times['Above']['Raw']['Rise']['Vmid'] = (buffer[2] >> shift) & mask
        times['Above']['Raw']['Rise']['Voh'] = (buffer[4] >> shift) & mask

        times['Below']['Raw']['Fall']['Vol'] = (buffer[6] >> shift) & mask
        times['Below']['Raw']['Fall']['Vmid'] = (buffer[8] >> shift) & mask
        times['Below']['Raw']['Fall']['Voh'] = (buffer[10] >> shift) & mask

        times['Above']['Real']['Rise']['Vol'] = float('nan');
        times['Above']['Real']['Rise']['Vmid'] = float('nan');
        times['Above']['Real']['Rise']['Voh'] = float('nan');

        times['Below']['Real']['Fall']['Vol'] = float('nan');
        times['Below']['Real']['Fall']['Vmid'] = float('nan');
        times['Below']['Real']['Fall']['Voh'] = float('nan');


        if buffer[0] & 0x8000: times['Above']['Real']['Rise']['Vol'] = times['Above']['Raw']['Rise']['Vol'] * sampleRate
        if buffer[2] & 0x8000: times['Above']['Real']['Rise']['Vmid'] = times['Above']['Raw']['Rise']['Vmid'] * sampleRate
        if buffer[4] & 0x8000: times['Above']['Real']['Rise']['Voh'] = times['Above']['Raw']['Rise']['Voh'] * sampleRate

        if buffer[6] & 0x8000: times['Below']['Real']['Fall']['Vol'] = times['Below']['Raw']['Fall']['Vol'] * sampleRate
        if buffer[8] & 0x8000:times['Below']['Real']['Fall']['Vmid'] = times['Below']['Raw']['Fall']['Vmid'] * sampleRate
        if buffer[10] & 0x8000: times['Below']['Real']['Fall']['Voh'] = times['Below']['Raw']['Fall']['Voh'] * sampleRate

        if '--sim' in registry['params']['options']:  # qqq
            times['Above']['Real']['Rise']['Vol'] = 10 * sampleRate
            times['Above']['Real']['Rise']['Vmid'] = 20 * sampleRate
            times['Above']['Real']['Rise']['Voh'] = 30 * sampleRate
            times['Below']['Real']['Fall']['Vol'] = 45 * sampleRate
            times['Below']['Real']['Fall']['Vmid'] = 50 * sampleRate
            times['Below']['Real']['Fall']['Voh'] = 60 * sampleRate


        times['Below']['Real']['Rise']['Vol'] = times['Above']['Real']['Rise']['Vol'] - sampleRate
        times['Below']['Real']['Rise']['Vmid'] = times['Above']['Real']['Rise']['Vmid'] - sampleRate
        times['Below']['Real']['Rise']['Voh'] = times['Above']['Real']['Rise']['Voh'] - sampleRate

        times['Above']['Real']['Fall']['Vol'] = times['Below']['Real']['Fall']['Vol'] - sampleRate
        times['Above']['Real']['Fall']['Vmid'] = times['Below']['Real']['Fall']['Vmid'] - sampleRate
        times['Above']['Real']['Fall']['Voh'] = times['Below']['Real']['Fall']['Voh'] - sampleRate


        levels = setup[pin]['Levels']['Real']
        levelsAbove = results[pin]['Levels']['Above']['Real']
        levelsBelow = results[pin]['Levels']['Below']['Real']

        # interpolation
        for edge, level in [('Rise', 'Vol'), ('Rise', 'Vmid'), ('Rise', 'Voh')]:
            try:                       times['Real'][edge][level] = times['Above'] ['Real'][edge][level] - (levelsAbove[edge][level] - levels[edge][level]) / (levelsAbove[edge][level] - levelsBelow[edge][level]) * sampleRate
            except ZeroDivisionError:  times['Real'][edge][level] = float('nan')


        for edge, level in [('Fall', 'Vol'), ('Fall', 'Vmid'), ('Fall', 'Voh')]:
            try:                       times['Real'][edge][level] = times['Below'] ['Real'][edge][level] - (levels[edge][level] - levelsBelow[edge][level]) / (levelsAbove[edge][level] - levelsBelow[edge][level]) * sampleRate
            except ZeroDivisionError:  times['Real'][edge][level] = float('nan')

        ########################################################################
        # Tref
        tref = results[pin]['Tref']

        tref["Count"] = (registers['WF_TREF_SAMP_CNT'] & CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET;
        tref["Decimation"] = (registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_SKIP_SZ_OFFSET
        tref["Rate"] = 1e-9 / 7 if ((registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_H2L_RESULT_EQ_TIME_SAMPLING) >> CHEZ.WF_TREF_H2L_RESULT_EQ_TIME_SAMPLING_OFFSET)  else 20e-9 / 14

        tref["Rise"]['SampleNo'] = (registers['WF_TREF_L2H_RESULT'] & CHEZ.WF_TREF_L2H_RESULT_VAL) >> CHEZ.WF_TREF_L2H_RESULT_VAL_OFFSET
        tref["Rise"]['Time'] = float('nan')

        if registers['WF_TREF_L2H_RESULT'] & CHEZ.WF_TREF_L2H_RESULT_VALID:
            tref["Rise"]['Time'] = tref["Rate"] * tref["Rise"]['SampleNo']

        tref["Fall"]['SampleNo'] = (registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_H2L_RESULT_VAL) >> CHEZ.WF_TREF_H2L_RESULT_VAL_OFFSET;
        tref["Fall"]['Time'] = float('nan')

        if registers['WF_TREF_H2L_RESULT'] & CHEZ.WF_TREF_H2L_RESULT_VALID:
                tref["Fall"]['Time'] = tref["Rate"] * tref["Fall"]['SampleNo']

    return results


################################################################################
#
def retrieveWaveformSamples(params):
    """
    """
    pins = params.pins

    samples = rdict();
    setup = retrieveSetup(pins)
    results = retrieveResults(pins)

    for pin in pins:
        no = list(range(results[pin]['Count']))
        if params['no']:  
            no = clamp(params['no'], 0, results[pin]['Count'])

        addr = 0
        num = max(no) + 1

        sampleRate = results[pin]['Rate']
        samples[pin]['waveform']['rate'] = sampleRate
        samples[pin]['waveform']['num'] = results[pin]['Count']
        samples[pin]['waveform']['time'] = [x * sampleRate for x in no]
        samples[pin]['waveform']['no'] = no

        mem = WF_MEM(pin.slot, pin.seg, pin.pin)
        data = mem.read(addr = addr, num = num)
        data = [data[i] for i in no]

        samples[pin]['waveform']['value'] = [scale(val & 0x7FFF, 0, CHEZ.WF_SAMP_MEM_VAL_LSB, q = 15) for val in data]
        if "--differential" in params['options']:
            mem = WF_MEM(pin.slot, pin.seg, ((pin.pin - 1) ^ 1) + 1)
            data = mem.read(addr = addr, num = num)

            data = [data[i] for i in no]
            y1 = [scale(val & 0x7FFF, 0, CHEZ.WF_SAMP_MEM_VAL_LSB, q = 15) for val in data]
            for i in range(num):
                samples[pin]['waveform']['value'][i] = samples[pin]['waveform']['value'][i] - y1[i];

    return samples;


################################################################################
#
def retrieveTrefSamples(pins, no = None):
    """
    """
    #---------------------------------------------------------------------------
    #
    def pack(x, numSamples, resolution = 1e-9):
        resolution = int(round(resolution / 1e-9))
        decimation = resolution // 20

        if resolution == 1:
            y = [0] * 10 * numSamples;
            for sweepNo in range(10):
                for sampleNo in range(numSamples):
                    temp = 0;
                    for bitNo in range(14):
                        i = (10 * (bitNo + sampleNo * 14) + 7 * sweepNo) % (10 * numSamples * 14)
                        temp |= x[i] << bitNo;
                    y[sweepNo * numSamples + sampleNo] = temp;
            return y
        else:
            y = [0] * numSamples;
            for sampleNo in range(0, len(x), 14):
                z = 0
                for bitNo in range(14):
                    if x[sampleNo]:
                        z |= 1 << bitNo;
                y[sampleNo / 140] = z
            return  y

    #---------------------------------------------------------------------------
    #
    def unpack(x, numSamples, resolution = 1e-9, no = None):
        no = clamp(no, 0, numSamples) if no else range(numSamples)
        resolution = int(round(resolution / 1e-9))
        decimation = resolution // 20
    #    print numSamples, resolution, decimation

        y = [0] * numSamples
        t = [0] * numSamples
        n = [0] * numSamples

        if resolution == 1:
            numSamples = numSamples // 140;

            for sweepNo, sampleNo, bitNo in itertools.product(range(10), range(numSamples), range(14)):
                    i = (10 * (bitNo + sampleNo * 14) + 7 * sweepNo) % (10 * numSamples * 14)
                    y[i] = (x[sweepNo * numSamples + sampleNo] >> bitNo) & 1 ;
                    t[i] = i * 1e-9 / 7
                    n[i] = i
        else:
            for sampleNo in range(numSamples):
                n[sampleNo] = sampleNo // 14 * decimation * 14 + (sampleNo % 14)
                t[sampleNo] = n[sampleNo] * 20.0e-9 / 14
                y[sampleNo] = (x[sampleNo // 14] >> (sampleNo % 14)) & 1

        return [n[i] for i in no], [t[i] for i in no], [y[i] for i in no]

    #---------------------------------------------------------------------------
    samples = rdict();
    setup = retrieveSetup(pins)
    results = retrieveResults(pins)

    for pin in pins:
        rate = int(round(setup[pin]['Rate'] / 1e-9))
        decimation = rate // 20
        numSamples = setup[pin]['Samples']

        mem = WF_TREF(pin.slot, pin.seg, pin.pin)
#            mem = mem32()

        if rate == 1:
            numSamples = numSamples // 20
            data = mem.read(addr = 0, num = numSamples * 20)
            if 0 or isSim():
                x = [0] * numSamples * 140
                for i in range(numSamples * 40, numSamples * 100):
                    x[i] = 1
                data = pack(x, numSamples, rate * 1e-9)
            numSamples = numSamples * 140
        else:
            data = mem.read(addr = 0, num = numSamples)
            if 0 or isSim():
                x = [0] * numSamples * 140
                for i in range(numSamples * 40, numSamples * 100):
                    x[i] = 1
                data = pack(x, numSamples, rate * 1e-9)
            numSamples = numSamples * 14

        samples[pin]['rate'] = rate
        samples[pin]['decimation'] = decimation
        samples[pin]['raw'] = data
        samples[pin]['num'] = (regfile(pin.slot, pin.seg, pin.pin).peek(CHEZ.WF_TREF_SAMP_CNT_BANK_A) & CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL) >> CHEZ.WF_TREF_SAMP_CNT_BANK_A_VAL_OFFSET
        samples[pin]['no'], samples[pin]['time'], samples[pin]['value'] = unpack(data, numSamples, resolution = rate * 1e-9, no = no)

    return samples;


################################################################################
#
def plotSamples(params):
    iteractive = 1
    if "--all" in params['options']:
        pins = params.pins
    else:
        pins = [params.pins[0]]


    warnings.filterwarnings("ignore", category = DeprecationWarning)

    setup = retrieveSetup(pins)
    results = retrieveResults(pins)
    searchResults = retrieveSearchResults(params)
    samples = retrieveWaveformSamples(params)
    if "--tref" in params['options']:
        tref = retrieveTrefSamples(pins)

    for pin in pins:
        if len(samples[pin]['waveform']['no']) == 0: continue

        tmin =  samples[pin]['waveform']['time'][0]
        tmax =  samples[pin]['waveform']['time'][-1]  

        warnings.filterwarnings("ignore", category = DeprecationWarning)

        if iteractive:
            plt.ion()

        fig = plt.figure()
        fig.suptitle('Waveform Capture', fontsize = 12, fontweight = 'bold')

        sub1 = fig.add_subplot(111)
        fig.subplots_adjust(top = 0.90, bottom = 0.10)
#        fig.subplots_adjust(top = 0.90, bottom = 0.10)
        sub1.set_title("Pin = %s, Site = %s, Resource = %s. Rate = %g, Number of samples = %d" % (pin.name, pin.site, pin.resourceName, setup[pin]['Rate'], samples[pin]['waveform']['num']) , fontsize = 10)
#        ax.set_title('axes title')

        sub1.set_xlabel('Time (s)')
        sub1.set_ylabel('Voltage (V)')

        sub1.get_xaxis().set_major_formatter(plt.FormatStrFormatter('%g'))
#        sub1.get_xaxis().set_major_formatter(plt.FuncFormatter(...))

        if "--samples" in params['options']:
            sub1.plot(samples[pin]['waveform']['time'], samples[pin]['waveform']['value'], 'k', linewidth = 1.5)
        #
        # sub1.plot(tref[pin]['time'], tref[pin]['value'], 'b.', linewidth = 0.5)
        
        if "--tref" in params['options']:
            trefx  = [ tref[pin]['time'][i] for i in range(len(tref[pin]['time']))  if tref[pin]['time'][i]>=tmin and tref[pin]['time'][i]<=tmax ]
            trefy  = [ tref[pin]['value'][i] for i in range(len(tref[pin]['time']))  if tref[pin]['time'][i]>=tmin and tref[pin]['time'][i]<=tmax ]
            
            if tref[pin]['decimation'] > 1:
                sub1.scatter(trefx, trefy, marker = 'o', color = 'g', s = 0.5, alpha = 0.8)
#                sub1.plot(trefx, trefy, linewidth = 1.0, color = 'g', alpha = 1.0)
#                sub1.scatter(tref[pin]['time'], tref[pin]['value'], marker = 'o', color = 'g', s = 0.5, alpha = 0.8)
            else:
                sub1.plot(trefx, trefy, linewidth = 1.0, color = 'g', alpha = 1.0)
#                sub1.plot(tref[pin]['time'], tref[pin]['value'], linewidth = 1.0, color = 'g', alpha = 1.0)
                pass

        times = results[pin]['Times']
        levels = results[pin]['Levels']

        if 1:
            fontname = "Courier"
            fontsize = 12
            xoffs = 0
            yoffs = -20
            heigh = -10
            format = (9, 3)

            plt.annotate('Rise Levels', (0, 0), (xoffs + 160, yoffs + heigh * 0), xycoords = 'axes fraction', fontname = fontname, textcoords = 'offset points', va = 'top', ha = 'right', fontsize = fontsize , fontweight = 'normal', color = 'r')
            plt.annotate('Fall Levels', (0, 0), (xoffs + 380, yoffs + heigh * 0), xycoords = 'axes fraction', fontname = fontname, textcoords = 'offset points', va = 'top', ha = 'right', fontsize = fontsize , fontweight = 'normal', color = 'g')

        if "--samples" in params['options']:

            linewidth = 0.3
            num = len(samples[pin]['waveform']['time'])
            if not params['opts'] or "0" not in params['opts']:
                sub1.plot(samples[pin]['waveform']['time'], [setup[pin]['Levels']['Real']['Rise']['Vol']] * num, 'r--', linewidth = linewidth)
                sub1.plot(samples[pin]['waveform']['time'], [setup[pin]['Levels']['Real']['Rise']['Vmid']] * num, 'r--', linewidth = linewidth)
                sub1.plot(samples[pin]['waveform']['time'], [setup[pin]['Levels']['Real']['Rise']['Voh']] * num, 'r--', linewidth = linewidth)
                sub1.plot(samples[pin]['waveform']['time'], [setup[pin]['Levels']['Real']['Fall']['Vol']] * num, 'g-.', linewidth = linewidth)
                sub1.plot(samples[pin]['waveform']['time'], [setup[pin]['Levels']['Real']['Fall']['Vmid']] * num, 'g-.', linewidth = linewidth)
                sub1.plot(samples[pin]['waveform']['time'], [setup[pin]['Levels']['Real']['Fall']['Voh']] * num, 'g-.', linewidth = linewidth)
                
                times  = []
                levels = []
                for item in searchResults[pin]['well-done']:
                    if item >=tmin and item<= tmax:
                        event = searchResults[pin]['well-done'][item]
                        times.append(item);
                        if event == 'Trl' : levels.append(setup[pin]['Levels']['Real']['Rise']['Vol'])
                        elif event == 'Trm' : levels.append(setup[pin]['Levels']['Real']['Rise']['Vmid'])
                        elif event == 'Trh' : levels.append(setup[pin]['Levels']['Real']['Rise']['Voh'])
                        elif event == 'Tfl' : levels.append(setup[pin]['Levels']['Real']['Fall']['Vol'])
                        elif event == 'Tfm' : levels.append(setup[pin]['Levels']['Real']['Fall']['Vmid'])
                        elif event == 'Tfh' : levels.append(setup[pin]['Levels']['Real']['Fall']['Voh'])

                sub1.plot(times , levels, 'wo')    

        sub1.grid()

        if iteractive:
            _ = input("Press [enter] to continue.")
        else:
            plt.show()



################################################################################
#
def regDump(params):
    args = params
    args.update('args', ['peek', 'WF_CSR', 'WF_PINS', 'WF_SAMP_SZ', 'WF_SAMP_SKIP_SZ', 'WF_SAMP_CNT', 'WF_POST_PROC_SAMP_SZ', 'WF_LEVEL_DETECT_SAMP_SZ'])
    dispatch(args)
    args.update('args', ['peek', 'WF_RISE_LEVEL_LOW', 'WF_RISE_LEVEL_MID', ' WF_RISE_LEVEL_HIGH', 'WF_FALL_LEVEL_LOW', 'WF_FALL_LEVEL_MID', 'WF_FALL_LEVEL_HIGH'])
    dispatch(args)
    for pin in args.pins:
        reg = regfile(pin.slot, pin.seg, pin.pin)
        reg.poke (CHEZ.WF_POST_PROC_RES_P, 0)
        reg.poke (CHEZ.WF_SAMP_MEM_P, 0)
    args.update('args', ['peek', 'WF_POST_PROC_RES'])
    args.update('num', 12)
    dispatch(args)
    for pin in [args.pins[0]]:
       reg = regfile(pin.slot, pin.seg, pin.pin)
       num = reg.peek (CHEZ.WF_SAMP_CNT)
    if num:
        args.update('args', ['peek', 'WF_SAMP_MEM'])
        args.update('num', num)
        dispatch(args)
    else:
        print("\nRegister 'WF_SAMP_MEM' - no samples available")

#      WF_VCAL_OFFSET
#      WF_VCAL_GAIN

################################################################################
#
def dumpSetup(params):
    defaults = Params();
    defaults.update('num', 32);
    defaults.update('addr', 0);
    defaults.update(params)
    pins = defaults.pins
    radix = defaults['radix']
    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))
    tab = " "*4

    setup = retrieveSetup(pins)

    ############################################################################
    #
    print("Registers:")
    format = "%s%*s%5s %*s%11s%11s%11s%17s%13s%22s%25s"
    if '--comma' in params['options']:
        format = "s,".join(format.split("s"))

    print((format % (tab, nameLen, "Pin", "Site", resLen, "Resource", "WF_CSR", "WF_PINS", "WF_SAMP_SZ", "WF_SAMP_SKIP_SZ", "WF_SAMP_CNT", "WF_POST_PROC_SAMP_SZ", "WF_LEVEL_DETECT_SAMP_SZ")))
    print((format % (tab, nameLen, "-"*(abs(nameLen) - 1),"----", resLen, "-"*(abs(resLen) - 1), "-"*10, "-"*10, "-"*10, "-"*16, "-"*12, "-"*21, "-"*24)))

    for pin in pins:
        registers = setup[pin]['Registers']
        if radix == 10 or 'decimal' == defaults['format'] :
            print((format % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName,
                            "0x%08x" % registers['WF_CSR'],
                            "0x%08x" % registers['WF_PINS'],
                            "%10d" % registers['WF_SAMP_SZ'],
                            "%10d" % registers['WF_SAMP_SKIP_SZ'],
                            "%10d" % registers['WF_SAMP_CNT'],
                            "%10d" % registers['WF_POST_PROC_SAMP_SZ'],
                            "%10d" % registers['WF_LEVEL_DETECT_SAMP_SZ'],
                            )))
        else:
            print((format % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName,
                            "0x%08x" % registers['WF_CSR'],
                            "0x%08x" % registers['WF_PINS'],
                            "0x%08x" % registers['WF_SAMP_SZ'],
                            "0x%08x" % registers['WF_SAMP_SKIP_SZ'],
                            "0x%08x" % registers['WF_SAMP_CNT'],
                            "0x%08x" % registers['WF_POST_PROC_SAMP_SZ'],
                            "0x%08x" % registers['WF_LEVEL_DETECT_SAMP_SZ'],
                            )))

    ############################################################################
    #
    print("Levels:")
    format = "%s%*s%5s %*s%16s%16s%16s%16s%16s%16s%11s%11s%16s"
    if '--comma' in params['options']:
        format = "s,".join(format.split("s"))
    # format = "%s,%*s,%*s,%16s,%16s,%16s,%16s,%16s,%16s,%11s,%11s,%16s"
    print((format % (tab, nameLen, "Pin", "Site",  resLen, "Resource", "Rise Vol", "Rise Vmid", "Rise Voh", "Fall Vol", "Fall Vmid", "Fall Voh", "Requested", "Captured", "Sample Rate")))
    print((format % (tab, nameLen, "-"*(abs(nameLen) - 1), "----", resLen, "-"*(abs(resLen) - 1), "-"*15, "-"*15, "-"*15, "-"*15, "-"*15, "-"*15, "-"*10, "-"*10, "-"*15)))

    for pin in pins:
        reg = regfile(pin.slot, pin.seg, pin.pin)

        samples = ((reg.peek(CHEZ.WF_SAMP_SZ) & CHEZ.WF_SAMP_SZ_VAL) >> CHEZ.WF_SAMP_SZ_VAL_OFFSET)
        count = (reg.peek(CHEZ.WF_SAMP_CNT) & CHEZ.WF_SAMP_CNT_VAL) >> CHEZ.WF_SAMP_CNT_VAL_OFFSET

        if samples == 0: samples = 8192

        sampleRate = setup[pin]['Rate']
        if 'scientific' == defaults['format']:
            levels = setup[pin]['Levels']['Real']
            print((format % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName,
                             ('{0:%d.%de}' % (12, 3)).format(levels['Rise']['Vol']),
                             ('{0:%d.%de}' % (12, 3)).format(levels['Rise']['Vmid']),
                             ('{0:%d.%de}' % (12, 3)).format(levels['Rise']['Voh']),
                             ('{0:%d.%de}' % (12, 3)).format(levels['Fall']['Vol']),
                             ('{0:%d.%de}' % (12, 3)).format(levels['Fall']['Vmid']),
                             ('{0:%d.%de}' % (12, 3)).format(levels['Fall']['Voh']),
                             samples,
                             count,
                             ('{0:%d.%de}' % (12, 3)).format(sampleRate))))
        elif 'general' == defaults['format']:
            levels = setup[pin]['Levels']['Real']
            print((format % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName,
                             ('{0:%d.%dg}' % (12, 8)).format(levels['Rise']['Vol']),
                             ('{0:%d.%dg}' % (12, 8)).format(levels['Rise']['Vmid']),
                             ('{0:%d.%dg}' % (12, 8)).format(levels['Rise']['Voh']),
                             ('{0:%d.%dg}' % (12, 8)).format(levels['Fall']['Vol']),
                             ('{0:%d.%dg}' % (12, 8)).format(levels['Fall']['Vmid']),
                             ('{0:%d.%dg}' % (12, 8)).format(levels['Fall']['Voh']),
                             samples,
                             count,
                             ('{0:%d.%de}' % (12, 3)).format(sampleRate))))

        elif 'engineering' == defaults['format'] or 'default' == defaults['format'] or 'decimal' == defaults['format'] :
            levels = setup[pin]['Levels']['Real']
            print((format % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName,
                             feng(levels['Rise']['Vol'], format = '{0:%d.%df}' % (12, 3), unit = 'V'),
                             feng(levels['Rise']['Vmid'], format = '{0:%d.%df}' % (12, 3), unit = 'V'),
                             feng(levels['Rise']['Voh'], format = '{0:%d.%df}' % (12, 3), unit = 'V'),
                             feng(levels['Fall']['Vol'], format = '{0:%d.%df}' % (12, 3), unit = 'V'),
                             feng(levels['Fall']['Vmid'], format = '{0:%d.%df}' % (12, 3), unit = 'V'),
                             feng(levels['Fall']['Voh'], format = '{0:%d.%df}' % (12, 3), unit = 'V'),
                             samples,
                             count,
                             feng(sampleRate, format = '{0:%d.%df}' % (12, 3), unit = 's'),
                             )))
        elif 'raw' == defaults['format']:
            if  radix == 16: fmt = "0x%04x"
            if  radix == 10: fmt = "%d"

            levels = setup[pin]['Levels']['Raw']
            print((format % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName,
                             fmt % levels['Rise']['Vol'],
                             fmt % levels['Rise']['Vmid'],
                             fmt % levels['Rise']['Voh'],
                             fmt % levels['Fall']['Vol'],
                             fmt % levels['Fall']['Vmid'],
                             fmt % levels['Fall']['Voh'],
                             fmt % samples,
                             fmt % count,
                             sampleRate)))


def capture(params):
    defaults = Params();
    defaults.update(params)
    pins = defaults.pins

    temp = defaults['capture'].split(',')
    num = 32
    resolution = 20

    if len(temp) >= 1:  num = int(temp[0])
    if len(temp) >= 2:  resolution = float(temp[1])

    measureMode = 'TMU_MEASURE_SE'
    waveformCount = num

    wfCsrRegValue = CHEZ.WF_CSR_POST_PROC_WE | (1 << CHEZ.WF_CSR_POST_PROC_OFFSET) | CHEZ.WF_CSR_SWTRIG | CHEZ.WF_CSR_ARM_WE | CHEZ.WF_CSR_ARM;
    wfPinsRegValue = CHEZ.WF_PINS_ENABLE_WE | CHEZ.WF_PINS_ENABLE;

    wfSampleSzRegValue = 0;
    wfSampleSkipSzRegValue = 0;

    if resolution > 1 :
        skipSamples = int(math.trunc(resolution / 20)) - 1;
        wfSampleSzRegValue = CHEZ.WF_SAMP_SZ_VAL_WE | ((waveformCount << CHEZ.WF_SAMP_SZ_VAL_OFFSET) & CHEZ.WF_SAMP_SZ_VAL);
        wfSampleSkipSzRegValue = CHEZ.WF_SAMP_SKIP_SZ_VAL_WE | ((skipSamples << CHEZ.WF_SAMP_SKIP_SZ_VAL_OFFSET) & CHEZ.WF_SAMP_SKIP_SZ_VAL);
        wfCsrRegValue |= CHEZ.WF_CSR_EQ_TIME_SAMPLING_WE | (0 << CHEZ.WF_CSR_EQ_TIME_SAMPLING_OFFSET);
    else:
        wfSampleSzRegValue = CHEZ.WF_SAMP_SZ_VAL_WE | (((waveformCount / 20) << CHEZ.WF_SAMP_SZ_VAL_OFFSET) & CHEZ.WF_SAMP_SZ_VAL);
        wfSampleSkipSzRegValue = CHEZ.WF_SAMP_SKIP_SZ_VAL_WE | ((0 << CHEZ.WF_SAMP_SKIP_SZ_VAL_OFFSET) & CHEZ.WF_SAMP_SKIP_SZ_VAL);
        wfCsrRegValue |= CHEZ.WF_CSR_EQ_TIME_SAMPLING_WE | (1 << CHEZ.WF_CSR_EQ_TIME_SAMPLING_OFFSET);

    wfPostProcSampSzRegValue = CHEZ.WF_POST_PROC_SAMP_SZ_VAL_WE | (((int(waveformCount * 1.10)) << CHEZ.WF_POST_PROC_SAMP_SZ_VAL_OFFSET) & CHEZ.WF_POST_PROC_SAMP_SZ_VAL);
    wfDetectSampSzRegValue = CHEZ.WF_LEVEL_DETECT_SAMP_SZ_VAL_WE | ((max(5, (int (waveformCount * 0.10))) << CHEZ.WF_LEVEL_DETECT_SAMP_SZ_VAL_OFFSET) & CHEZ.WF_LEVEL_DETECT_SAMP_SZ_VAL);

    for pin in pins:
        reg = regfile(pin.slot, pin.seg, pin.channel)
        if measureMode == 'TMU_MEASURE_DIFF':    reg.poke(CHEZ.WF_PINS, CHEZ.WF_PINS_DIFFERENTIAL_WE | (1 << CHEZ.WF_PINS_DIFFERENTIAL_WE_OFFSET));
        elif measureMode == 'TMU_MEASURE_SE':    reg.poke(CHEZ.WF_PINS, CHEZ.WF_PINS_DIFFERENTIAL_WE | (0 << CHEZ.WF_PINS_DIFFERENTIAL_WE_OFFSET));

        reg.poke(CHEZ.WF_SAMP_SZ, wfSampleSzRegValue);
        reg.poke(CHEZ.WF_SAMP_SKIP_SZ, wfSampleSkipSzRegValue);
        reg.poke(CHEZ.WF_POST_PROC_SAMP_SZ, wfPostProcSampSzRegValue);
        reg.poke(CHEZ.WF_LEVEL_DETECT_SAMP_SZ, wfDetectSampSzRegValue);
        reg.poke(CHEZ.WF_PINS, wfPinsRegValue);
        reg.poke(CHEZ.WF_CSR, wfCsrRegValue);


def levels(params):
    defaults = Params();
    defaults.update(params)
    pins = defaults.pins

    temp = defaults['levels'].split(',')

    print(temp)


    rVol = None
    rVmid = None
    rVoh = None
    fVol = None
    fVmid = None
    fVoh = None

    if len(temp) >= 1 and len(temp[0]) > 0: rVol = float(temp[0])
    if len(temp) >= 2 and len(temp[1]) > 0: rVmid = float(temp[1])
    if len(temp) >= 3 and len(temp[2]) > 0: rVoh = float(temp[2])
    if len(temp) >= 4 and len(temp[3]) > 0: fVol = float(temp[3])
    if len(temp) >= 5 and len(temp[4]) > 0: fVmid = float(temp[4])
    if len(temp) >= 6 and len(temp[5]) > 0: fVoh = float(temp[5])

    Q = 15
    a0 = 0

    if rVol != None :rVol = scale(rVol , a0, 1. / CHEZ.WF_RISE_LEVEL_LOW_VAL_LSB, Q);
    if rVmid != None :rVmid = scale(rVmid, a0, 1. / CHEZ.WF_RISE_LEVEL_MID_VAL_LSB, Q);
    if rVoh != None :rVoh = scale(rVoh , a0, 1. / CHEZ.WF_RISE_LEVEL_HIGH_VAL_LSB, Q);
    if fVol != None :fVol = scale(fVol , a0, 1. / CHEZ.WF_FALL_LEVEL_LOW_VAL_LSB, Q);
    if fVmid != None :fVmid = scale(fVmid, a0, 1. / CHEZ.WF_FALL_LEVEL_MID_VAL_LSB, Q);
    if fVoh != None :fVoh = scale(fVoh , a0, 1. / CHEZ.WF_FALL_LEVEL_HIGH_VAL_LSB, Q);
    
    for pin in pins:
        reg = regfile(pin.slot, pin.seg, pin.channel)

        if rVol != None :reg.poke(CHEZ.WF_RISE_LEVEL_LOW , CHEZ.WF_RISE_LEVEL_LOW_VAL_WE | ((rVol << CHEZ.WF_RISE_LEVEL_LOW_VAL_OFFSET) & CHEZ.WF_RISE_LEVEL_LOW_VAL))
        if rVmid != None :reg.poke(CHEZ.WF_RISE_LEVEL_MID , CHEZ.WF_RISE_LEVEL_MID_VAL_WE | ((rVmid << CHEZ.WF_RISE_LEVEL_MID_VAL_OFFSET) & CHEZ.WF_RISE_LEVEL_MID_VAL))
        if rVoh != None :reg.poke(CHEZ.WF_RISE_LEVEL_HIGH, CHEZ.WF_RISE_LEVEL_HIGH_VAL_WE | ((rVoh << CHEZ.WF_RISE_LEVEL_HIGH_VAL_OFFSET) & CHEZ.WF_RISE_LEVEL_HIGH_VAL))
        if fVol != None :reg.poke(CHEZ.WF_FALL_LEVEL_LOW , CHEZ.WF_FALL_LEVEL_LOW_VAL_WE | ((fVol << CHEZ.WF_FALL_LEVEL_LOW_VAL_OFFSET) & CHEZ.WF_FALL_LEVEL_LOW_VAL))
        if fVmid != None :reg.poke(CHEZ.WF_FALL_LEVEL_MID , CHEZ.WF_FALL_LEVEL_MID_VAL_WE | ((fVmid << CHEZ.WF_FALL_LEVEL_MID_VAL_OFFSET) & CHEZ.WF_FALL_LEVEL_MID_VAL))
        if fVoh != None :reg.poke(CHEZ.WF_FALL_LEVEL_HIGH, CHEZ.WF_FALL_LEVEL_HIGH_VAL_WE | ((fVoh << CHEZ.WF_FALL_LEVEL_HIGH_VAL_OFFSET) & CHEZ.WF_FALL_LEVEL_HIGH_VAL))



################################################################################
#
def wfmsDispatch(params):
    if "--cal" in params['options']:
        dumpCalTable(params)
    elif "--test" in params['options']:
        memTest(params)
    elif "--levels" in params['options']:
        levels(params)
    elif "--capture" in params['options']:
        capture(params)
    
    elif "--regs" in params['options']:
        regDump(params)
    elif "--setup" in params['options'] or "--info" in params['options']:
        dumpSetup(params)
    elif "--results" in params['options']:
        dumpSearchResults(params)
    elif "--plot" in params['options']:  plotSamples(params)
    elif "--dump" in params['options']:
        if "--samples" in params['options']:
            if "awav" == params['format']: dumpAwav(params)
            else: dumpSamples(params)
        if "--tref" in params['options']:
            dumpTref(params)
    else:
        if "awav" == params['format']: dumpAwav(params)
        elif "--samples" in params['options']:
            dumpSamples(params)
        elif "--tref" in params['options']:
            dumpTref(params)
#        else: dumpSearchResults(params)


def tmu_connect(params):
    for pin in params.pins:
        reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
        reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_K_AC_WE | ((1 << CHEZ.DBG_CHSW_STATE_K_AC_OFFSET) & CHEZ.DBG_CHSW_STATE_K_AC) | CHEZ.DBG_CHSW_STATE_WFMS_WE | ((1 << CHEZ.DBG_CHSW_STATE_WFMS_OFFSET) & CHEZ.DBG_CHSW_STATE_WFMS))

registry['commands']['tmu.connect'] = tmu_connect, "Connects TMU pins"
registry['help']['commands']['tmu.connect'] = """
  tmu.connect [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Connects TMU pins

  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      tmu.connect
"""

def tmu_disconnect(params):
    for pin in params.pins:
        reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
        reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_K_AC_WE | ((1 << CHEZ.DBG_CHSW_STATE_K_AC_OFFSET) & CHEZ.DBG_CHSW_STATE_K_AC) | CHEZ.DBG_CHSW_STATE_WFMS_WE | ((1 << CHEZ.DBG_CHSW_STATE_WFMS_OFFSET) & CHEZ.DBG_CHSW_STATE_WFMS))

registry['commands']['tmu.disconnect'] = tmu_connect, "Disconnects TMU pins"
registry['help']['commands']['tmu.disconnect'] = """
  tmu.disconnect [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Disconnects TMU pins

  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      tmu.disconnect
"""

################################################################################
#
registry['commands']['tmu'] = wfmsDispatch, "TMU commands"
registry['help']['commands']['tmu'] = """
    tmu  --setup                   - Displays WFMS setup
              --format=            - Controls notation. Arguments are: engineering, general, decimal, scientific
    tmu  --dump [options]          - Displays WFMS capture memory
              --samples            - Displays WFMS signal sample  memory.
                    --comma        - Displays in comma separated spreadsheet.
                    --columns=<n>  - Displays the samples in n columns.
                    --format=      - Controls notation. Arguments are: raw, engineering, general, hexadecimal, scientific, awav.
              --tref               - Displays WFMS tref sample  memory.
 
        The following options work togeter --samples or --tref:
              --st=<arg>           - Specifies starting sample to display
              --sp=<arg>           - Specifies ending   sample to display
              --num=<arg>          - Specifies number of samples to display
 
    tmu  --results                 - Displays WFMS results
    tmu  --capture=<n,resolution>  - Captures n samples with provided resolution
    tmu  --cal                     - Displays calibration table
    
 
    Examples:
        tmu  --results  --pins=1,2,3
        tmu  --dump --samples --format=scientific --columns=1 --comma
        tmu  --dump --tref    --no=0:2:100     # from 0 to 100 every second
        tmu  --dump --samples --format=awav
        tmu  --dump --tref    --format=awav
        tmu  --dump --samples --format=awav --no=0:10:1000     # from 0 to 1000 every tenth
"""

