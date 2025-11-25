#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

#-------------------------------------------------------------------------------

from   ..generic.utils import ltoa, int32_t
from   ..generic.decorators import memoized, delegate
from   ..generic.registry import registry

from   .pins import Pins, PinGroup
from   .params import Params
from   .regfile import regfile
from   .tbus import MSB, RF

from . import find
from . import help


#-------------------------------------------------------------------------------
def peek(params):

    defaults = Params()
    defaults.update('num', 1)
    defaults.update(params)
    num = defaults('num')

    decoders = None

    for regName in params['args'][1:]:
        print()
        
        regName = regName.replace("-", "_")
        regName = regName.replace(".", "_")
        regName = regName.upper()

        # default
        doMultiple = True
        
        if regName[0].isdigit(): 
            regName = int(regName, 16)
            doMultiple = False 
        section, regName, regNo, modules = find.name(regName)

        if isinstance(regName, int):  print("Register '0x%04x'." % (regName))
        else:                        print("Register '%s' (0x%04x)" % (regName, regNo))

        if '--info' in params['options'] or '-i' in params['options']:
            help.help([regName])
        else:
            print()

        defaults = Params()
        defaults.update(params)

        sites = defaults['sites']
        slots = defaults['slots']
        segs = defaults['segs']
        pins = defaults['pins']
        radix = defaults['radix']
        format = defaults['format']
        
        if regName in list(registry['decoders']['custom'].keys()):
            decoders = registry['decoders']['custom']
        elif regName in list(registry['decoders']['generic'].keys()):
            decoders = registry['decoders']['generic']
        else:
            format = 'raw'
            pass

        rawStr = ltoa(0, radix=radix, abc="--------------------------------")
        rawLen = len(rawStr)
        lines = ["", ""]

        if format != 'raw':
            description, decode = decoders.find(regName)
            lines = description()
            pass

        channels = []
        uniqPins = Pins()
        pins = pins.filter(segs=modules)
        
        if section == RF:
            if doMultiple:
                for pin in pins:
                    channel = (pin.slot, pin.seg, (pin.channel - 1) / 4)
                    if channel not in channels:
                        channels.append(channel)
                        uniqPins.append(pin)
            else:
                for pin in pins:
                    channel = (pin.slot)
                    if channel not in channels:
                        channels.append(channel)
                        uniqPins.append(pin)
                            
        else:          
            uniqPins.append(pins)          

        pins = uniqPins

        nameLen = -max((pins.nameLen[0] + 1), 4)
        resLen = -(max (9, pins.nameLen[2   ] + 1))
        tab = " "*4

        if num == 1 :
            print(("%s%*s%5s%5s%4s%4s %*s%-*s%s" % (tab, nameLen, "Pin", "Site", "Slot", "Mod", "Ch", resLen, "Resource", rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%5s%5s%4s%4s %*s%-*s%s" % (tab, nameLen, "----", "----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), rawLen, rawStr, lines[1])))
        else:
            print(("%s%*s%5s%5s%4s%4s %*s%-7s%-*s%s" % (tab, nameLen, "Pin", "Site", "Slot", "Mod", "Ch", resLen, "Resource", "Offset", rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%5s%5s%4s%4s %*s%-7s%-*s%s" % (tab, nameLen, "----", "----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), "------", rawLen, rawStr, lines[1])))

        for pin in pins:
            reg = regfile(pin)
            for offset in range(num):
                try:
                    value = reg.peek(regName)
                    if format != 'raw':
                        lines = decode(value)
                    text = ltoa(value, radix=radix)
                except:
                    value = 0
                    text = '     N/A'

                if num == 1:
                    print(("%s%*s%5s%5s%4s%4s %*s%-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen , pin.channelName, rawLen, text, lines[0])), end=' ')
                elif offset == 0:
                    print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, offset, rawLen, text, lines[0])), end=' ')
                else:
                    print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s%s" % (tab, nameLen, "", "", "", "", "", resLen, "", offset, rawLen, text, lines[0])), end=' ')

                if int32_t(value) & 0xFFFFFFFF == 0xDEADBAD1:
                    print("   warning DEADBAD1")
                else:
                    print()


################################################################################
def __init__():
    registry['help']['commands']['peek'] = """
    peek [options] <REGISTER> <REGISTER> [-i] ...
        Prints register value. Optionally, prints help for the register.

        Options
            --format = raw, default
            --raw      same as --format = raw
            --radix  = 2..16. Displays register raw value in specified radix. Default is 16.
            --num    = Number of executions. Useful for reading hydrants
            
    %s -h regs | awk '{print $1}' | tail -n +4 | xargs -i %s peek {}      - displays all registers
    %s -h regs | awk '{print $1}' | tail -n +4 | xargs -i %s peek {} -i   - displays all registers with help
    """ % (sys.argv[0],sys.argv[0],sys.argv[0],sys.argv[0])
    registry['commands']['peek'] = peek, 'Displays value of register'


__init__()
################################################################################
#
