#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

#-------------------------------------------------------------------------------
from   libs.generic.utils import ltoa,int32_t
from   libs.generic.decorators import memoized, delegate
from   libs.generic.pins import Pins, PinGroup
from   libs.generic.params import Params
from   libs.generic.registry import registry
from   libs.generic import find
from   libs.generic import help
from   libs.padps1.common.regfile import regfile

#-------------------------------------------------------------------------------
def peek(params):

    defaults = Params()
    defaults.update('num', 1)
    defaults.update(params)
    num = defaults('num')

    decoders = None
        
    if 'all' in params['args'][1:]:
        regList = []
        regList.append(params['args'][0])
        for key in sorted(registry['padps1_regs'].keys()):
            if registry['padps1_regs'][key]['peek']:
                regList.append(key)
        params.update('args',regList)    

    for regName in params['args'][1:]:
        if regName == 'help':
            continue
        print()
        regName, regNum, regSize = find.resources(regName)
        if not (regName!=None and regNum!=None and regSize!=None): 
            return
        numRegs = 8 // regSize
        
        if '--info' in params['options'] or '-i' in params['options']:
            help.help([regName.upper()])
            
        if numRegs == 1:
            print("Register '%s' 0x%04X" % (regName, regNum))
        else:
           print("Register '%s' 0x%04X - 0x%04X (%d)" % (regName, regNum, regNum + numRegs, numRegs))    
        print()

        defaults = Params()
        defaults.update(params)

        sites = defaults['sites']
        slots = defaults['slots']
        pins = defaults['pins']
        radix = defaults['radix']
        format = defaults['format']
         
        if format == 'default':
           if '--format' not in params('options') and regName in list(registry['decoders']['custom'].keys()):
               decoders = registry['decoders']['custom']
           elif regName in list(registry['decoders']['generic'].keys()):
               decoders = registry['decoders']['generic']
           else:
               format = 'raw'

        rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
        rawLen = len(rawStr)
        lines = ["", ""]

        if format == 'default':
            description, decode = decoders.find(regName)
            lines = description()

        channels = []
        uniqPins = Pins()
        for pin in pins:
            channel = (pin.slot, pin.channel / regSize)
            if channel not in channels:
                channels.append(channel)
                uniqPins.append(pin)

        pins = uniqPins
        nameLen = - max((pins.nameLen[0]+ 2),4)
#        nameLen = -10
        resLen = -(max (9, pins.nameLen[1] + 1))
        tab = " "*4
        
        if num == 1 :
            if numRegs == 1:
                #print ("%s%*s%*s%*s%-*s%s" % (tab, nameLen, "Pin", -8, "Address", resLen, "Resource", rawLen, "RAW%s" % radix, lines[0]))
                print(("%s%-*s%s" % (tab, rawLen, "RAW%s" % radix, lines[0])))
                print(("%s%-*s%s" % (tab, rawLen, rawStr, lines[1])))
            else:
                #print ("%s%*s%*s%*s%-*s%s" % (tab, nameLen, "Pin", -8, "Address", resLen, "Resource", rawLen, "RAW%s" % radix, lines[0]))
                print(("%s%*s%*s%*s%-*s%s" % (tab, nameLen, "Pin", -5, "Site", resLen, "Resource", rawLen, "RAW%s" % radix, lines[0])))
                print(("%s%*s%*s%*s%-*s%s" % (tab, nameLen, "-"*(abs(nameLen) - 1),-5,"----", resLen, "-"*(abs(resLen) - 1), rawLen, rawStr, lines[1])))
        else:
            if numRegs == 1:
                print(("%s%-7s%-*s%s" % (tab, "Offset", rawLen, "RAW%s" % radix, lines[0])))
                print(("%s%-7s%-*s%s" % (tab, "------", rawLen, rawStr, lines[1])))
            else:    
                print(("%s%*s%*s%*s%-7s%-*s%s" % (tab, nameLen, "Pin", -5, "Site", resLen, "Resource", "Offset", rawLen, "RAW%s" % radix, lines[0])))
                print(("%s%*s%*s%*s%-7s%-*s%s" % (tab, nameLen, "-"*(abs(nameLen) - 1), -5,"----", resLen, "-"*(abs(resLen) - 1), "------", rawLen, rawStr, lines[1])))
        
        for pin in pins:
            reg = regfile(slot = pin.slot)
            for offset in range(num):
                value = 0
                try:
                    value = reg.peek(regNum + pin.pin / regSize)
                    if format == 'default':
                        lines = decode(value)
                    text = ltoa(value, radix = radix)
                except:
                    text = '     N/A'

                if num == 1:
                    if numRegs == 1:
                        print(("%s%-*s%s" % (tab, rawLen, text, lines[0])))
                    else:    
                    #print ("%s%*s%*s%*s%-*s%s" % (tab, nameLen, pin.name, -8, "0x%04X" % (regNum + pin.pin / regSize), resLen , pin.resourceName, rawLen, text, lines[0]))
                        print(("%s%*s%*s%*s%-*s%s" % (tab, nameLen, pin.name, -5, "%4d" % pin.site, resLen , pin.resourceName, rawLen, text, lines[0])))
                elif offset == 0:
                    if numRegs == 1:
                        print(("%s%6s %-*s%s" % (tab, offset, rawLen, text, lines[0])))
                    else:    
                        print(("%s%*s%*s%*s%6s %-*s%s" % (tab, nameLen, pin.name,-5, pin.site, resLen,  pin.resourceName, offset, rawLen, text, lines[0])))
                else:
                    if numRegs == 1:
                        print(("%s%6s %-*s%s" % (tab, offset, rawLen, text, lines[0])))
                    else:
                        print(("%s%*s%*s%*s%6s %-*s%s" % (tab, nameLen, "", -5, "", resLen, "", offset, rawLen, text, lines[0])))

                if int32_t(value) & 0xFFFFFFFF == 0xDEADBAD1:
                    print("program is terminated: read DEADBAD1.")
                    sys.exit(1)
    


################################################################################
def __init__():
    registry['help']['commands']['peek'] = """
    peek [options] <REGISTER> <REGISTER> ...
         Prints register value. Optionally, prints help for the register.

         Options
             --format = raw, default
                        if format is default or is not specified calls for register decoder if available.
                        Otherwise falls back to raw format.
             --raw      same as --format = raw
             --radix  = 2..16. Displays register raw value in specified radix. Default is 16.
             --num    = Number of executions. Useful for reading hydrants
    """
    registry['commands']['peek'] = peek, 'Displays value of register'

__init__()
################################################################################
#
