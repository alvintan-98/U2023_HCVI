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

from .find import *
from .help import *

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

    step = 1
    resourceList=[]

    if not regName[0].isdigit():
        regName = regName.replace("-","_")
        regName = regName.replace(".","_")
        regName = regName.upper()
        if "_KAYAK" in regName[-6:]:
            regName = regName[:-6] + "_Kayak"

        resourceList, step, text = resources(regName)
#         print ("Register '%s'.  Resources : %s, %s" % (regName, text, resourceList))
#         print ()
    else:
        regName = int(regName, 16)
        resourceList, text = (list(range(16)), "?")
#         print ("Register '%s'.  Resources : %s, %s" % (regName, text, resourceList))
#         print ()

    if '--info' in params['options'] or '-i' in params['options']:
        help.help([regName])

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
        if resourceList:
            if pin.channel >= min(resourceList) and pin.channel < max(resourceList)+step:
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
    ## pins.dump()

    regValue = int (params['args'][2], radix)

    for pin in pins:
        reg = regfile(pin)
        for _ in range(num):
            reg.poke(regName, regValue)
            if params['verbose'] > 2: print ("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, int(pin.seg), pin.channel, regName, regValue, regValue))

################################################################################
#
def __init__():
    registry['help']['commands']['poke'] = """
    poke [options] <REGISTER> <VALUE>   -  Writes <VALUE> into <REGISTER>
         Options
             --force    if this option is not specified, only the <REGISTER> instance associated
                        with the first pin will be updated.
             --radix  = 2..16. The radix of specified VALUE.
             --num    = number of executions. Useful for writing into hydrants.

    NOTE: Accessing Kayak registers requires including the "_Kayak" suffix (e.g., FPGA_REV_Kayak, KAYAK_STATUS_Kayak).

    """
    registry['commands']['poke'] = poke, "Writes value to a specified register"

__init__()

