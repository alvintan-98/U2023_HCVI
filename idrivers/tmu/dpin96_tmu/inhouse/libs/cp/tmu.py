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
from  .tbus import TesterBus,IC
from  .parser import dispatch
from  .dumpers  import *
from  .plotters import *
import warnings
import numpy as np
from numpy.fft import rfft as fft
import matplotlib.pyplot as plt


def uniq(pins):
    slots = []
    uniqPins = Pins()
    for pin in pins:
        slot = pin.slot
        if slot not in slots:  #
           slots.append(slot)
           uniqPins.append(pin)        
    
    return uniqPins;


################################################################################
#
class API:
        
    ############################################################################
    @staticmethod 
    def info(params):
        info = rdict()
        for pin in uniq(params.pins):
            reg = regfile(pin.slot, pin.seg, pin.channel)
            
# IC_TMU_FC_RANGE               |  0x010c  | TMU frequency counter time ranges                                              
# IC_TMU_FC_START               |  0x0114  | TMU frequency counter start register                                           
# IC_TMU_FC_STATUS              |  0x0110  | TMU frequency counter status register                                          
# IC_TMU_FC_VALUE               |  0x0108  | TMU output value of frequency counter                                          
# IC_TMU_INTC_START             |  0x011c  | TMU interval counter start register                                            
# IC_TMU_INTC_STATUS            |  0x0118  | TMU interval counter status register                                           
# IC_TMU_INTC_VALUE             |  0x0120  | TMU interval counter output value                                              
# IC_TMU_SEL_A                  |  0x0100  | TMU channel A select register                                                  
# IC_TMU_SEL_B                  |  0x0104  | TMU channel B select register
            
            info['raw']['IC_TMU_FC_RANGE'][pin] = reg.peek(IC.IC_TMU_FC_RANGE) & 0xFFFFFFFF
            info['raw']['IC_TMU_FC_START'][pin] = reg.peek(IC.IC_TMU_FC_START)       
            info['raw']['IC_TMU_FC_STATUS'][pin] = reg.peek(IC.IC_TMU_FC_STATUS)    
            info['raw']['IC_TMU_FC_VALUE'][pin] = reg.peek(IC.IC_TMU_FC_VALUE)  & 0xFFFFFFFF    
            info['raw']['IC_TMU_INTC_START'][pin] = reg.peek(IC.IC_TMU_INTC_START)   
            info['raw']['IC_TMU_INTC_STATUS'][pin] = reg.peek(IC.IC_TMU_INTC_STATUS) 
            info['raw']['IC_TMU_INTC_VALUE'][pin] = reg.peek(IC.IC_TMU_INTC_VALUE)  
            info['raw']['IC_TMU_SEL_A'] [pin] = reg.peek(IC.IC_TMU_SEL_A)       
            info['raw']['IC_TMU_SEL_B'][pin] = reg.peek(IC.IC_TMU_SEL_B)          
       
       
       
#             info['cooked']['IC_TMU_FC_RANGE'][pin] = info['raw']['IC_TMU_FC_RANGE'][pin] 
#             info['cooked']['IC_TMU_FC_START'][pin] = info['raw']['IC_TMU_FC_START'][pin] 
#             info['cooked']['IC_TMU_FC_STATUS'][pin] = info['raw']['IC_TMU_FC_STATUS'][pin]
#             info['cooked']['IC_TMU_FC_VALUE'][pin] = info['raw']['IC_TMU_FC_VALUE'][pin]
            info['cooked']['INTERVAL'][pin] = info['raw']['IC_TMU_INTC_VALUE'][pin] * 2.5e-9
            
            info['cooked']['FSTATUS'][pin] = []
            if info['raw']['IC_TMU_FC_STATUS'][pin] & IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_BUSY:         info['cooked']['FSTATUS'][pin].append("BUSY")
            if info['raw']['IC_TMU_FC_STATUS'][pin] & IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_MEASURE:      info['cooked']['FSTATUS'][pin].append("MEASURE") 
            if not info['cooked']['FSTATUS'][pin]:                                                        info['cooked']['FSTATUS'][pin].append("IDLE")       
            if info['raw']['IC_TMU_FC_STATUS'][pin] & IC.IC_TMU_FC_STATUS_IC_TMU_FC_STATUS_OVERFLOW:     info['cooked']['FSTATUS'][pin].append("OVERFLOW")
            
            
            info['cooked']['ISTATUS'][pin] = []
            if info['raw']['IC_TMU_INTC_STATUS'][pin] & IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_BUSY:         info['cooked']['ISTATUS'][pin].append("BUSY")
            if info['raw']['IC_TMU_INTC_STATUS'][pin] & IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_MEASURE:      info['cooked']['ISTATUS'][pin].append("MEASURE") 
            if not info['cooked']['ISTATUS'][pin]:                                                       info['cooked']['ISTATUS'][pin].append("IDLE")       
            if info['raw']['IC_TMU_INTC_STATUS'][pin] & IC.IC_TMU_INTC_STATUS_IC_TMU_INTC_STATUS_OVERFLOW:     info['cooked']['ISTATUS'][pin].append("OVERFLOW")
            
                        
            info['cooked']['PULSE COUNT'][pin] = info['raw']['IC_TMU_FC_VALUE'][pin]
            info['cooked']['GATE TIME'][pin] = float(info['raw']['IC_TMU_FC_RANGE'][pin]) / 100e6
           
           
            info['cooked']['START EDGE'][pin] = ["RISING","FALLING"][(info['raw']['IC_TMU_SEL_A'][pin] >> 31) & 1]
            info['cooked']['STOP EDGE'][pin] = ["RISING","FALLING"][(info['raw']['IC_TMU_SEL_B'][pin] >> 31) & 1]
            
            info['cooked']['START CHANNEL'][pin] = "%d" % ((info['raw']['IC_TMU_SEL_A'][pin] >> 0) & 0x5F)
            info['cooked']['STOP CHANNEL'][pin] = "%d" % ((info['raw']['IC_TMU_SEL_B'][pin] >> 0) & 0x5F)
            
            if info['cooked']['GATE TIME'][pin]:
                info['cooked']['FREQUENCY'][pin] = info['cooked']['PULSE COUNT'][pin]/info['cooked']['GATE TIME'][pin]
            else : 
                info['cooked']['FREQUENCY'][pin] = float('inf')   
           
            if 'general' == params['format']:
                info['cooked']['FREQUENCY'][pin] = ('{0:%d.%df}' % (14, 6)).format(info['cooked']['FREQUENCY'][pin])
                info['cooked']['INTERVAL'][pin] = ('{0:%d.%df}' % (14, 6)).format(info['cooked']['INTERVAL'][pin])
                info['cooked']['GATE TIME'][pin] = ('{0:%d.%df}' % (14, 6)).format(info['cooked']['GATE TIME'][pin])
            elif 'engineering' == params['format'] or 'default' == params['format']:
                info['cooked']['FREQUENCY'][pin] = feng(info['cooked']['FREQUENCY'][pin], format='{0:%d.%df}' % (14 , 6), unit="Hz")
                info['cooked']['INTERVAL'][pin] = feng(info['cooked']['INTERVAL'][pin], format='{0:%d.%df}' % (14 , 6), unit="s")
                info['cooked']['GATE TIME'][pin]     = feng(info['cooked']['GATE TIME'][pin] , format='{0:%d.%df}' % (14 , 6), unit="s")
            elif 'scientific' == params['format']:
                info['cooked']['FREQUENCY'][pin] = (('{0:%d.%de}') % (14, 5)).format(info['cooked']['FREQUENCY'][pin])
                info['cooked']['INTERVAL'][pin] = (('{0:%d.%de}') % (14, 5)).format(info['cooked']['INTERVAL'][pin])
                info['cooked']['GATE TIME'][pin] = (('{0:%d.%de}') % (14, 5)).format(info['cooked']['GATE TIME'][pin])    

#             info['cooked']['GATE TIME']     = info['raw']['IC_TMU_FC_RANGE'] / 100e6
        return info    

    ############################################################################
    @staticmethod
    def displayInfo(params):
        
        info = API.info(params)['raw']
        
        
        tab = "    "
        format1 = "%s%*s%5s %*s" 
        format2 = "%*s"

        pins =  uniq(params.pins)
        
        minlen = len(ltoa(0, radix=params['radix'])) + 1
        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[1] + 1))
                       
        if "--short" in params['options']:
            
            print() 
            print(format1 % (tab, nameLen, "Pin", "Site", resLen, "Resource"), ''.join([format2 % (max (len(x) + 1 , minlen), x) for x in list(info.keys())]))
            print(format1 % (tab, nameLen, "---", "----", resLen, "--------"), ''.join([format2 % (max (len(x) + 1 , minlen), '-' * (max (len(x) + 1 , minlen) - 1)) for x in list(info.keys())]))

            for pin in pins:
                print(format1 % (tab, nameLen, pin.name, pin.site, resLen, pin.resourceName), ''.join([format2 % (max (len(x) + 1 , minlen), ltoa(info[x][pin], radix=params['radix'])) for x in list(info.keys())]))
            print()

        radix = params.radix
        rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
        rawLen = len(rawStr)
        if "--long" in params['options']:
            
            for regName in list(info.keys()):
                regLen= max(rawLen, len(regName))
                
                values = info[regName]
                
                decoders = registry['decoders']['generic']
                header, decoder = decoders.find(regName)
                lines = header()
                
                print(("%s%*s%5s %*s%-*s | %s" % (tab, nameLen, "Pin", "Site", resLen, "Resource",  regLen, regName, lines[0])))
                print(("%s%*s%5s %*s%-*s | %s" % (tab, nameLen, "---", "----", resLen, "-"*(abs(resLen) - 1), regLen, '-'*regLen, lines[1])))
                for pin in pins:
                    value  = values[pin] 
                    lines = decoder(value)
                    text = ltoa(value, radix = radix)
                    print(("%s%*s%5s %*s%-*s | %s" % (tab, nameLen, pin.name, pin.site, resLen , pin.resourceName, regLen, text, lines[0])))
                print()    
            
        info = API.info(params)['cooked']
        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[1] + 1))
        
        coummnWidth = rdict()
        for columnName in  list(info.keys()):
            coummnWidth[columnName] = max([len(columnName)]+[len("%s" % info[columnName][pin]) for pin in pins])  + 1
        
        if "--short" in params['options'] or 1:
            
            print() 
            print(format1 % (tab, nameLen, "Pin", "Site", resLen, "Resource"), ' '.join([format2 % (coummnWidth[columnName], columnName) for columnName in list(info.keys())]))
            print(format1 % (tab, nameLen, "---", "----", resLen, "--------"), ' '.join([format2 % (coummnWidth[columnName], '-'*(coummnWidth[columnName])) for columnName in list(info.keys())]))

            for pin in pins:
                print(format1 % (tab, nameLen, pin.name, pin.site, resLen, pin.resourceName), ' '.join([format2 % (coummnWidth[columnName],info[columnName][pin]) for columnName in list(info.keys())]))
            print()

    ############################################################################
    @staticmethod
    def displayResults(params):
        info = API.info(params)['raw']
        minlen = len(ltoa(0, radix=params['radix'])) + 1
        tab = "    " 
        format = "%*s"

        if params['format'] == '1' or params['format'] == 'default':
            print() 
            print(tab, ''.join([format % (max (len(x) + 1 , minlen), x) for x in list(info.keys())]))
            print(tab, ''.join([format % (max (len(x) + 1 , minlen), '-' * (max (len(x) + 1 , minlen) - 1)) for x in list(info.keys())]))
            print(tab, ''.join([format % (max (len(x) + 1 , minlen), ltoa(info[x], radix=params['radix'])) for x in list(info.keys())]))
            print()

        if params['format'] == '2':
            minlen = max([ len(x) for x in list(info.keys())])
            print()
            for regName in list(info.keys()):
                x = info[regName]
                decoders = registry['decoders']['generic']
                header, decoder = decoders.find(regName)
                lines = header()
                format = "%-*s  %10s %s"
                print(tab, format % (minlen, '-' * (minlen), '-' * 10, lines[0]))
                print(tab, format % (minlen, regName, '0x%08X' % x, lines[1]))
    
                lines = decoder(x)
                print(tab, format % (minlen, '-' * (minlen), '-' * 10, lines[0]))
                print()

        info = API.info(params)['cooked']
        minlen = max([ len(x) for x in list(info.keys())])
        minlen = max(minlen, max([ len("%s"%info[x]) for x in list(info.keys())]))
        minlen += 1
        
        tab = "    " 
        format = "%*s"

        if params['format'] == '3' or 1:
            print() 
            print(tab, ''.join([format % (max (len(x) + 1 , minlen), x) for x in list(info.keys())]))
            print(tab, ''.join([format % (max (len(x) + 1 , minlen), '-' * (max (len(x) + 1 , minlen) - 1)) for x in list(info.keys())]))
            print(tab, ''.join([format % (max (len(x) + 1 , minlen), info[x]) for x in list(info.keys())]))
            print()       
                
    
    @staticmethod     
    def displayRegs(params):
#         if '--dump' in params['options']:
#             if '-i' in params['options']:
#                 os.system('dpin -h regs| grep ^IC_TMU* |  awk \'{print $1}\' | xargs -i dpin peek {} -i')
#             else:
#                 os.system('dpin -h regs| grep ^IC_TMU* |  awk \'{print $1}\' | xargs -i dpin peek {}')       
#         else:
            if '-i' in params['options']:
                os.system('dpin -h regs| grep ^IC_TMU* |  awk \'{print $1}\' | xargs -i dpin  -h {} ')
            else:
                os.system('dpin -h regs | grep ^IC_TMU*')    
            
                
            
    ############################################################################
    @staticmethod
    def dispatch(params):
        """    
    tmu  --regs                   - Displays cooked view of TMU registers
    tmu  --regs --long            - Displays raw view of TMU registers using "long" format
    tmu  --regs --short           - Displays raw view of TMU registers using "short" format
    tmu  --regs --list            - Lists TMU registers
    
    Examples:
        tmu  --regs --list
        tmu  --regs
"""

        if "--regs" in params['options'] or 1:
            if "--list" in params['options']:
                API.displayRegs(params)
            else: 
                API.displayInfo(params)
        else: pass

################################################################################
#
registry['commands']['tmu'] = API.dispatch, "TMU commands"
registry['help']['commands']['tmu'] = API.dispatch.__doc__

