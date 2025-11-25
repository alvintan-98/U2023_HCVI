#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

from   libs.generic import help as help
from   libs.generic.utils import ltoa
from   libs.generic.decorators import memoized, delegate
from   libs.generic.pins import Pins, PinGroup
from   libs.generic.params import Params
from   libs.gx.common.regfile import regfile
from   libs.generic import find
from   libs.generic.registry import registry

################################################################################
def poke(params):

    defaults = Params()
    defaults.update('num',1)
    defaults.update('all', False)
    defaults.update(params)
    all = defaults('all')
    num = defaults('num')

    if len(params['args']) < 3:
        return

    regName = params['args'][1]

    if not regName[0].isdigit():
        regName = regName.upper()
        resources, step, text = find.resources(regName)
#        print "Register '%s'.  Resources : %s" % (regName, text)
    else:
        regName = int(regName, 16)
        resources, text = (list(range(64)), "?")
 #       print "Register 0x%x.  Resources : %s" % (regName, text)

    defaults = Params()
    defaults.update(params)

    radix = defaults['radix']
    format = defaults['format']

    pins = params.pins
    radix = params.radix

    if 'all' in params or 'force' in params:   pass
    else: pins = [pins[0]]
        
    channels = []
    uniqPins = Pins()
    for pin in pins:
        channel = (pin.slot, pin.seg, pin.channel // step)
        if channel not in channels:
            channels.append(channel)
            uniqPins.append(pin)
    pins = uniqPins

    regValue = int (params['args'][2], radix)

    for pin in pins:
        reg = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel)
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
    registry['commands']['poke'] = poke, "Writes value to a specified register'"

__init__()

