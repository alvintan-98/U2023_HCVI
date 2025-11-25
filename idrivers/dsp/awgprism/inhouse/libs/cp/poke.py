#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections


from   ..generic.registry import registry
from   ..generic.utils import ltoa
from   ..generic.decorators import memoized, delegate
from   .pins import Pins, PinGroup
from   .params import Params
from   .regfile import regfile

from . import find
from . import help


################################################################################
def poke(params):

    defaults = Params()
    defaults.update('num',1)
    defaults.update('all', False)
    defaults.update(params)
    all = defaults('all')
    num = defaults('num')

    if len(params['args']) < 3:
        print(registry['help']['commands']['poke'])
        return

    regName = params['args'][1]

    step = 1
    resources=[]

    if not regName[0].isdigit():
        regName = regName.replace("-","_")
        regName = regName.replace(".","_")
        regName = regName.upper()

        resources, step, text = find.resources(regName)
#         print "Register '%s'.  Resources : %s, %s" % (regName, text, resources)
#         print
    else:
        regName = int(regName, 16)
        resources, text = (list(range(16)), "?")
#         print "Register '%s'.  Resources : %s, %s" % (regName, text, resources) 
#         print

    if '--info' in params['options'] or '-i' in params['options']:
        help.help([regName])        

    defaults = Params()
    defaults.update(params)

    radix = defaults['radix']
    format = defaults['format']

    pins = params.pins
    radix = params.radix

    channels = []
    uniqPins = Pins()
    for pin in pins:
        if resources:
            if pin.channel >= min(resources)  and pin.channel < max(resources)+step:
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
    ## pins.dump()

    if 'all' in params or 'force' in params:   pass
    else: pins = [pins[0]]

    regValue = int (params['args'][2], radix)

    for pin in pins:
        reg = regfile(pin)
        for _ in range(num):
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

################################################################################
#
def __init__():
    registry['help']['commands']['poke'] = """
    poke [options] <REGISTER> <VALUE> [--all]  -  Writes <VALUE> into <REGISTER>
         Options
             --force    unless the option is specified, the only <REGISTER> instance associated 
                        with the first pin will be updated.  
             --radix  = 2..16. The radix of specified VALUE.
             --num    = number of executions. Useful for writing into hydrants.
             --all      to write all instance of pins supplied (by defaults writes to only 1st pin)

Examples:
    prism poke SMP_LEN 800 --pins=d1 --slot=6             ## To poke SMP_LEN for pin=d1 on slot=6 with 0x800 (hex) value
    prism poke SRC_VCM_CAL_P 0                            ## To poke SRC_VCM_CAL_P to 0 (hex)
    prism poke VCM_CONNECT 0x54 --pins=a,d --slot=6       ## To poke first pin of a+d pins of slot=6 with VCM_CONNECT of 0x54
    prism poke VCM_CONNECT 0x54 --pins=a,d --slot=6 --all ## To poke all   pin of a+d pins of slot=6 with VCM_CONNECT of 0x54
    """
    registry['commands']['poke'] = poke, "Writes value to a specified register"

__init__()

