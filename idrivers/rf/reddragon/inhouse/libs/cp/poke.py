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
from   .tbus import MSB, RF

from . import find
from . import help


################################################################################
def poke(params):

    defaults = Params()
    defaults.update('num', 1)
    defaults.update('all', False)
    defaults.update(params)
    all = defaults('all')
    num = defaults('num')
 
    if len(params['args']) < 3:
        return

    regName = params['args'][1]

    regName = regName.replace("-", "_")
    regName = regName.replace(".", "_")
    regName = regName.upper()

    # default
    doMultiple = True
    
    if regName[0].isdigit(): 
        regName = int(regName, 16)
        doMultiple = False 
    section, regName, regNo, modules = find.name(regName)

    if '--info' in params['options'] or '-i' in params['options']:
        help.help([regName])        

    defaults = Params()
    defaults.update(params)

    radix = defaults['radix']
    format = defaults['format']

    pins = params.pins
    radix = params.radix
    
    pins = pins.filter(segs=modules)

    if 'all' in params:   pass
    else: pins = [pins[0]]
        
    channels = []
    uniqPins = Pins()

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
    pins.dump()

    regValue = int (params['args'][2], radix)

    for pin in pins:
        reg = regfile(pin)
        for _ in range(num):
            reg.poke(regName, regValue)


################################################################################
#
def __init__():
    registry['help']['commands']['poke'] = """
    poke [options] <REGISTER> <VALUE>   -  Writes <VALUE> into <REGISTER>
         Options
             --force    unless the option is specified, the only <REGISTER> instance associated 
                        with the first pin will be updated.  
             --radix  = 2..16. The radix of specified VALUE.
             --num    = number of executions. Useful for writing into hydrants.  
    """
    registry['commands']['poke'] = poke, "Writes value to a specified register"


__init__()

