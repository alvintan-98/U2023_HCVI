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
        step = 40
        resources=[]

        if not regName[0].isdigit():
            resources, step, text = find.resources(regName)
            print("Register '%s'.  Resources : %s" % (regName, text))
            print()
##            print "  resources:", resources
##            print "  step:", step
##            print "  text:", text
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
##            print ">>> pin:",
##            pin.dump()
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
    pmvi peek FPGA_STATUS         ## To read individual register (FPGA_STATUS)
    pmvi peek FPGA_STATUS -num=5  ## To read register \"num\" times
    pmvi peek FPGA_STATUS -i      ## To read individual register (FPGA_STATUS) and also display bit-chart information
    pmvi peek FPGA_REV            ## To read the FPGA_REV register
    pmvi peek FPGA_REV -raw       ## To only display raw data (skip interpreting fields)
    pmvi peek DPS_MEASURE --pins=<PinName>           ## To display DPS_MEASURE for <PinName> across all sites
    pmvi peek DPS_MEASURE --pins=<PinName> --sites=1 ## To display DPS_MEASURE for <PinName> for Site=1
    pmvi poke DDR_CAPTURE_POINTER 0; pmvi peek CAPTURE_MEMORY_DATA --pins=<PinName> --sites=1 --num=10  ## To display first 10 samples of CAPTURE_MEMORY_DATA hydrant memory for given pin/site
    pmvi peek MEASURE_EVENTS_COUNT --radix=10  ## To display MEASURE_EVENTS_COUNT in base 10 radix (decimal) count
    """
    registry['commands']['peek'] = peek, 'Displays value of register'
__init__()
################################################################################
#
