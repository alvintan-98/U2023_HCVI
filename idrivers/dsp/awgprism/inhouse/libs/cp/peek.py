#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

#-------------------------------------------------------------------------------

from   ..generic.utils import ltoa,int32_t
from   ..generic.decorators import memoized, delegate
from   ..generic.registry import registry

from   .pins import Pins, PinGroup
from   .params import Params
from   .regfile import regfile

from . import find
from . import help

#-------------------------------------------------------------------------------
def peek(params):

    defaults = Params()
    defaults.update('num', 1)
    defaults.update(params)
    num = defaults('num')

    decoders = None
    dispUsage = True

    for regName in params['args'][1:]:
        dispUsage = False
        print()
        regName = regName.replace("-","_")
        regName = regName.replace(".","_")
        regName = regName.upper()

        #default
        step = 16
        resources=[]

        if not regName[0].isdigit():
            resources, step, text = find.resources(regName)
            print("Register '%s'.  Resources : %s" % (regName, text))
            print()
        else:
            regName = int(regName, 16)
            resources, text = (list(range(16)), "?")
            print("Register '0x%04x'.  Resources : %s" % (regName, text))
            print()

        if '--info' in params['options'] or '-i' in params['options'] or '--legend' in params['options'] or '-l' in params['options']:
            help.help([regName])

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

        rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
        rawLen = len(rawStr)
        lines = ["", ""]

        if format != 'raw':
            description, decode = decoders.find(regName)
            lines = description()
            pass

        channels = []
        uniqPins = Pins()
        for pin in pins:
            if resources:
                if pin.channel >= min(resources) and pin.channel < max(resources)+step:
                    if 'all' in params or 'force' in params:
                        uniqPins.append(pin)
                    else:
                        channel = (pin.slot, pin.seg, pin.channel / step)
                        if channel not in channels:
                            channels.append(channel)
                            uniqPins.append(pin)
            else:
                if pin.channel: channel = (pin.slot, pin.seg, pin.channel / step)
                else:           channel = (pin.slot, pin.seg, pin.channel)
                if channel not in channels:
                    channels.append(channel)
                    uniqPins.append(pin)


        pins = uniqPins

        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[2   ] + 1))
        tab = " "*4

        if num == 1 :
            print(("%s%*s%5s%5s%4s%4s %*s%-*s%s" % (tab, nameLen, "Pin", "Site", "Slot", "Seg", "Ch", resLen, "Resource",  rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%5s%5s%4s%4s %*s%-*s%s" % (tab, nameLen, "----","----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), rawLen, rawStr, lines[1])))
        else:
            print(("%s%*s%5s%5s%4s%4s %*s%-7s%-*s%s" % (tab, nameLen, "Pin", "Site", "Slot", "Seg", "Ch", resLen, "Resource", "Offset", rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%5s%5s%4s%4s %*s%-7s%-*s%s" % (tab, nameLen, "----","----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), "------", rawLen, rawStr, lines[1])))

        for pin in pins:
            reg = regfile(pin)
            for offset in range(num):
                value = 0
                try:
                    value = reg.peek(regName)
                    if format != 'raw':
                        lines = decode(value)
                    text = ltoa(value, radix = radix)
                except:
                    text = '     N/A'

                if num == 1:
                    print(("%s%*s%5s%5s%4s%4s %*s%-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen , pin.channelName, rawLen, text, lines[0])), end=' ')
                elif offset == 0:
                    print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, offset, rawLen, text, lines[0])), end=' ')
                else:
                    print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s%s" % (tab, nameLen, "", "", "","", "",  resLen, "", offset, rawLen, text, lines[0])), end=' ')

                if int32_t(value) & 0xFFFFFFFF == 0xDEADBAD1:
                    print("   warning DEADBAD1")
                else:
                    print()

    if dispUsage:
        print(registry['help']['commands']['peek'])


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

Examples:
    prism peek DIG_VCM_DAC_REF1               ## To peek DIG_VCM_DAC_REF1 register value
    prism peek DIG_VCM_DAC_REF1 VCM_CONNECT   ## To peek DIG_VCM_DAC_REF1 and VCM_CONNECT register value
    prism peek SRC_VCM_CAL_P -i               ## To peek SRC_VCM_CAL_P with register bit-field information
    prism peek SRC_VCM_CAL --num=8            ## To peek SRC_VCM_CAL hydrant 8 locations (FW auto-incrementing pointer)
    prism peek SMP_LEN --radix=10             ## To display SMP_LEN in base 10 radix (decimal) count
    """
    registry['commands']['peek'] = peek, 'Displays value of register'
__init__()
################################################################################
#
