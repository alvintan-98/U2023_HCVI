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

MEMDAT_VAL_LSB = 95.367e-6

#-------------------------------------------------------------------------------
def peek(params):

    defaults = Params()
    defaults.update('num', 1)
    defaults.update(params)
    num = defaults('num')

    decoders = None
    helpOpt = False


    for regName in params['args'][1:]:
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
            resources, text = (list(range(2)), "?")
            print("Register '0x%x'.  Resources : %s" % (regName, text)) 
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
            format = 'custom'
        elif regName in list(registry['decoders']['generic'].keys()):
            decoders = registry['decoders']['generic']
            format = 'generic'
        else:
            format = 'raw'
            

        rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
        rawLen = len(rawStr)
        lines = ["", ""]
        
        if format != 'raw':
            description, decode = decoders.find(regName)
            lines = description()

        nameLen = -max((pins.nameLen[0]+ 1), 4)
        resLen = -(max (9, pins.nameLen[2   ] + 1))
        tab = " "*4
       
        if num == 1 :
            print(("%s%*s%5s%5s%4s%4s %*s%-*s     %s" % (tab, nameLen, "Pin", "Site", "Slot", "Seg", "Ch", resLen, "Resource",  rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%5s%5s%4s%4s %*s%-*s     %s" % (tab, nameLen, "----","----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), rawLen, rawStr, lines[1])))
        else:
            print(("%s%*s%5s%5s%4s%4s %*s%-7s%-*s     %s" % (tab, nameLen, "Pin", "Site", "Slot", "Seg", "Ch", resLen, "Resource", "Offset", rawLen, "RAW%s" % radix, lines[0])))
            print(("%s%*s%5s%5s%4s%4s %*s%-7s%-*s     %s" % (tab, nameLen, "----","----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), "------", rawLen, rawStr, lines[1])))

        
            
        for pin in pins:
            reg = regfile(pin)
            channel = pin.channel if pin.channel!=None else ''
            segment = pin.seg     if pin.seg    !=None else '' 
            #value = reg.peek(regName)
            acc_value = 0
            acc_max_value = -13000000
            acc_min_value = 13000000
            for offset in range(num):
                value = 0
                value17 = .1
                try:
                    value = reg.peek(regName)
                    #value = 0xfc0000
                    regn = regName
                    if format != 'raw':
                        lines = decode(value)
                    text = ltoa(value, radix = radix)
                except:
                    text = '     N/A'
                if (regn == "MEMDAT"):
                       # GEW temporary hack
                       CH_value = (value & 0x1c0000) >> 18
                       SS_value = (value & 0xe00000) >> 21
                       value = value & 0x3FFFF
                       negative = (value >> 17)
                       value17 = ((((value & 0x1FFFF) + ((value >> 17) * -131072)) * MEMDAT_VAL_LSB ) * 1000000)
                       #value1 = ((value & 0x1FFFF) + (((value & 0x3FFFF) >> 17 )* -131072) )
                       #lines = decode(value17)
                       acc_value = (acc_value + value17)
                       if (value17 > acc_max_value): acc_max_value = value17
                       if (value17 < acc_min_value): acc_min_value = value17
                       lines[0] = value17

                       if num == 1:
                            print(("%s%*s%5s%5s%4s%4s %*s%-*s %s %s     %s" % (tab, nameLen, pin.name, pin.site, pin.slot, segment, channel, resLen , pin.channelName, rawLen, text, SS_value, CH_value, lines[0])), end=' ')
                       elif offset == 0:
                            print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s %s %s     %s" % (tab, nameLen, pin.name, pin.site, pin.slot, segment, channel, resLen, pin.channelName, offset, rawLen, text, SS_value, CH_value, lines[0])), end=' ')
                       else:
                            print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s %d %s     %s" % (tab, nameLen, ",",      ",",      ",",      ",",     ",",     resLen, pin.channelName,             offset, rawLen, text, SS_value, CH_value, lines[0])), end=' ')
                        #add  mean, std dev, min , max, p-p
                else:
                    if num == 1:
                         print(("%s%*s%5s%5s%4s%4s %*s%-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, segment, channel, resLen , pin.channelName, rawLen, text, lines[0])), end=' ')
                    elif offset == 0:
                         print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s%s" % (tab, nameLen, pin.name, pin.site, pin.slot, segment, channel, resLen, pin.channelName, offset, rawLen, text, lines[0])), end=' ')
                    else:
                         print(("%s%*s%5s%5s%4s%4s %*s%6s %-*s%s" % (tab, nameLen, "", "", "","", "",  resLen, "", offset, rawLen, text, lines[0])), end=' ')


                if int32_t(value) & 0xFFFFFFFF == 0xDEADBAD1:
                    print("   warning DEADBAD1")
                else:
                    print()
            if ((regn == "MEMDAT") & (num!=1)):
                mean = (acc_value/num)
                print("Statistical INFO  MEAN =  %10d , MAX = %10d , MIN = %10d , num %4d" %(mean, acc_max_value, acc_min_value, num))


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
