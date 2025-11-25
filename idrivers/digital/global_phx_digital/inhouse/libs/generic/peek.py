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
from   libs.gx.common.regfile import regfile

#-------------------------------------------------------------------------------
def peek(params):

    defaults = Params()
    defaults.update('num', 1)
    defaults.update(params)
    num = defaults('num')

    decoders = None
    helpOpt = False

    if 'help' in params['args'][1:]:
        helpOpt = True

    for regName in params['args'][1:]:
        if regName == 'help':
            continue

        print()

        regName = regName.upper()
        step = 1
        if not regName[0].isdigit():
            resources, step, text = find.resources(regName)
            print("Register '%s'.  Resources : %s" % (regName, text))
            print()
        else:
            helpOpt = False
            regName = int(regName, 16)
            resources, text = (list(range(64)), "?")
            print("Register 0x%x.  Resources : %s" % (regName, text))
            print()

        defaults = Params()
        defaults.update(params)
        
        sites = defaults['sites']
        slots = defaults['slots']
        segs = defaults['segs']
        pins = defaults['pins']
        radix = defaults['radix']
        format = defaults['format']
        
        if '--info' in params['options'] or '-i' in params['options'] or 'help' in params('args') :
            help.help([regName]) 
         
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
            channel = (pin.slot, pin.seg, pin.channel // step)
            if channel not in channels:
                channels.append(channel)
                uniqPins.append(pin)

        pins = uniqPins

        if helpOpt == True:
            help.help([regName])


        nameLen = -(pins.nameLen[0]+ 1)
        resLen = -(max (9, pins.nameLen[1] + 1))
        tab = " "*4

        if num == 1 :
            print(("%s%*s%*s%-*s%s" % (tab, nameLen, "Pin", resLen, "Resource", rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%*s%-*s%s" % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), rawLen, rawStr, lines[1])))
        else:
            print(("%s%*s%*s%-7s%-*s%s" % (tab, nameLen, "Pin", resLen, "Resource", "Offset", rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%*s%-7s%-*s%s" % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "------", rawLen, rawStr, lines[1])))

        for pin in pins:
            reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.pin)
            for offset in range(num):
                value = 0
                try:
                    value = reg.peek(regName)
                    if format == 'default':
                        lines = decode(value)
                    text = ltoa(value, radix = radix)
                except:
                    text = '     N/A'

                if num == 1:
                    print(("%s%*s%*s%-*s%s" % (tab, nameLen, pin.name, resLen , pin.resourceName, rawLen, text, lines[0])))
                elif offset == 0:
                    print(("%s%*s%*s%6s %-*s%s" % (tab, nameLen, pin.name, resLen, pin.resourceName, offset, rawLen, text, lines[0])))
                else:
                    print(("%s%*s%*s%6s %-*s%s" % (tab, nameLen, "", resLen, "", offset, rawLen, text, lines[0])))

                if int32_t(value) & 0xFFFFFFFF == 0xDEADBAD1:
                    print("program is terminated: read DEADBAD1.")
                    sys.exit(1)


################################################################################
def __init__():
    registry['help']['commands']['peek'] = """
    peek [options] <REGISTER> <REGISTER> [help] ...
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
