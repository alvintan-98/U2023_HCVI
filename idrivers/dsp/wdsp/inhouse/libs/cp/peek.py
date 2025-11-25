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
from   .regfile import *
from   .common import WdspCommon

from .find import *
from .help import *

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
        print ()
        regName = regName.replace("-","_")
        regName = regName.replace(".","_")
        regName = regName.upper()
        if "_KAYAK" in regName[-6:]:
            regName = regName[:-6] + "_Kayak"

        #default
        step = 16
        resourceList=[]

        if not regName[0].isdigit():
            resourceList, step, text = resources(regName)
            print ("Register '%s'.  Resources : %s" % (regName, text))
            print ()
        else:
            regName = int(regName, 16)
            resourceList, text = (list(range(16)), "?")
            print ("Register '0x%04x'.  Resources : %s" % (regName, text))
            print ()

        if '--info' in params['options'] or '-i' in params['options'] or '--legend' in params['options'] or '-l' in params['options']:
            help([regName])

        defaults = Params()
        defaults.update(params)

        sites = defaults['sites']
        slots = defaults['slots']
        segs = defaults['segs']
        pins = defaults['pins']
        radix = defaults['radix']
        format = defaults['format']

        if regName in list(registry['decoders']['complex'].keys()):
            decoders = registry['decoders']['complex']
            format = 'complex'
        elif regName in list(registry['decoders']['custom'].keys()):
            decoders = registry['decoders']['custom']
            format = 'custom'
        elif regName in list(registry['decoders']['generic'].keys()):
            decoders = registry['decoders']['generic']
            format = 'generic'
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
            if resourceList:
                if pin.channel >= min(resourceList) and pin.channel < max(resourceList)+step:
                    if 'all' in params or 'force' in params:
                        uniqPins.append(pin)
                    else:
                        channel = (pin.slot, pin.seg, pin.channel // step)
                        if channel not in channels:
                            channels.append(channel)
                            uniqPins.append(pin)
            else:
                if pin.channel: channel = (pin.slot, pin.seg, pin.channel // step)
                else:           channel = (pin.slot, pin.seg, pin.channel)
                if channel not in channels:
                    channels.append(channel)
                    uniqPins.append(pin)


        pins = uniqPins

        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[2   ] + 1))
        tab = " "*4

        if num == 1 :
            print ("%s%*s%5s%5s%4s%7s %*s%-*s%s" % (tab, nameLen, "Pin", "Site", "Slot", "Seg", "RelRsc", resLen, "Resource",  rawLen, "RAW%s" % radix, lines[0]))
            print ("%s%*s%5s%5s%4s%7s %*s%-*s%s" % (tab, nameLen, "----","----", "----", "---", "------", resLen, "-"*(abs(resLen) - 1), rawLen, rawStr, lines[1]))
        else:
            print ("%s%*s%5s%5s%4s%7s %*s%-7s%-*s%s" % (tab, nameLen, "Pin", "Site", "Slot", "Seg", "RelRsc", resLen, "Resource", "Offset", rawLen, "RAW%s" % radix, lines[0]))
            print ("%s%*s%5s%5s%4s%7s %*s%-7s%-*s%s" % (tab, nameLen, "----","----", "----", "---", "------", resLen, "-"*(abs(resLen) - 1), "------", rawLen, rawStr, lines[1]))

        for pin in pins:
            chan = pin.resourceName[-3]
            slot = pin.slot
            seg = pin.seg
            regSail = getRegister()
            regSail.setResource(getResource(pin))
            regAdc = WdspCommon._getDigAdcChan(slot, chan)
            regKayak = WdspCommon._getKayak(slot)
            regHmc = WdspCommon._getDigHmc(slot)
            reg = regfile(pin)
            for offset in range(num):
                value = 0
                try:
                    value = reg.peek(regName)
                    #print ("regName: %s" % (regName))
                    #print ("value: %s" % (value))
                    if format == 'custom':
                        lines = decode(value)
                    elif format == 'complex':
                        lines = decode(value, regSail, regKayak, regAdc, regHmc, slot, seg)
                    elif format != 'raw':
                        lines = decode(value)
                    #print ("lines: %s" % (lines))
                    text = ltoa(value, radix = radix)
                except:
                    text = '     N/A'

                if num == 1:
                    print (("%s%*s%5s%5s%4s%7s %*s%-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, int(pin.seg), pin.channel, resLen , pin.channelName, rawLen, text, lines[0])), end=' ')
                elif offset == 0:
                    print (("%s%*s%5s%5s%4s%7s %*s%6s %-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, int(pin.seg), pin.channel, resLen, pin.channelName, offset, rawLen, text, lines[0])), end=' ')
                else:
                    print (("%s%*s%5s%5s%4s%7s %*s%6s %-*s%s" % (tab, nameLen, "", "", "","", "",  resLen, "", offset, rawLen, text, lines[0])), end=' ')

                if int32_t(value) & 0xFFFFFFFF == 0xDEADBAD1:
                    print ("   warning DEADBAD1")
                else:
                    print ()

    if dispUsage:
        print ("%s" %(registry['help']['commands']['peek']))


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

    NOTE: Accessing Kayak registers requires including the "_Kayak" suffix (e.g., FPGA_REV_Kayak, KAYAK_STATUS_Kayak).

    """
    registry['commands']['peek'] = peek, 'Displays value of register'
__init__()
################################################################################
#
