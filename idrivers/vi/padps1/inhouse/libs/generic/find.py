#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

from   libs.generic.decorators import memoized
from   libs.generic.params import Params
from   libs.generic.registry import registry
from   libs.generic.utils import ltoa

#@memoized
def resources(register, size = None):
    
    if  type(register) is int:
        register = ltoa(register,16)
    
    if register[0].isdigit():
        regNum = int(register, 16)
        for key in registry['padps1_regs']:
            if registry['padps1_regs'][key]['address'] == regNum:
                if size:
                    if registry['padps1_regs'][key]['size'] == size:
                        return key, registry['padps1_regs'][key]['address'], registry['padps1_regs'][key]['size']
                else:
                    return key, registry['padps1_regs'][key]['address'], registry['padps1_regs'][key]['size']
        
    else:
        regName = register.upper()
        if regName in registry['padps1_regs']:
            if size:
                if registry['padps1_regs'][key]['size'] == size:
                    return regName, registry['padps1_regs'][regName]['address'], registry['padps1_regs'][regName]['size']
            else:        
                return regName, registry['padps1_regs'][regName]['address'], registry['padps1_regs'][regName]['size']
                
    print('No such register %s' % register)
    return None, None, None

################################################################################
#
def find(params):
    if len(params['args']) < 2:
        return

    arg = ""
    for param in params['args'][1:]:
        arg = arg + param

    if params.debug == 'find':

        print("==== Looking for '%s' ===" % (arg))

    if  arg[0].isdigit():
        try:
            regNum = int(arg, 16)
            for key in registry['padps1_regs']:
                if registry['padps1_regs'][key]['address'] == regNum:
                    print("%-40s0x%X" % (key, registry['padps1_regs'][key]['address']))
        except:
            pass

    else:
        arg = arg.upper()
        for key in registry['padps1_regs']:
            match = re.search(arg, key)
            if match:
                print("%-40s0x%X" % (key, registry['padps1_regs'][key]['address']))



################################################################################
#
def __init__():
    registry['help']['commands']['find'] = """
    find  <regex> - Prints up the register name(s) that match regular expression.
                    For details google for Python regular expressions.
                        ^ - Matches beginning  of string
                        $ - Matches end  of string
                    Example:
                        find ^STATUS$
    """
    registry['help']['commands']['lkup'] = '    Same as find. See help find.'

    registry['commands']['find'] = find, 'Same as lkup. Searches for registers'
    registry['commands']['lkup'] = find, 'Searches for registers'

__init__()

################################################################################
#
