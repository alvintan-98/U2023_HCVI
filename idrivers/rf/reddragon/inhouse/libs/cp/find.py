#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

from   ..generic.decorators import memoized
from   ..generic.registry import registry
from   .params import Params
from   .tbus import MSB, RF, msb, pm1, pm2, pm3, pm4, muxA, muxB, lo 


################################################################################
def name(reg):
    if isinstance(reg, int):
        if reg < 0x100:
            lines = registry['help']['regs'].split('\n');
            for line in lines:
                match = re.search("\s*(\w*).*\|.*(0x\d+).*", line)
                if match:
                    if match.group(1) in MSB.__dict__:
                        if reg == int(match.group(2), 16):
                            return MSB, match.group(1), reg, [msb] 
            return MSB, reg, reg, [msb]
        else:           
            lines = registry['help']['regs'].split('\n');
            for line in lines:
                match = re.search("\s*(\w*).*\|.*0x(.{4}).*", line)
                if match:
                    if match.group(1) in RF.__dict__:
                        regNo = (reg - 0x100) % 0x20
                        if regNo == 0: regNo = 0x20
                        if regNo == int(match.group(2), 16):
                            modules = [(reg - 0x100) / 0x20 + 1]
                            
                            print(modules)
                            return RF, match.group(1), regNo % 0x20, modules
            return RF, reg
    else:
        if reg in RF.__dict__:
            regNo = RF.__dict__[reg]
            if 1:
                if regNo <= 0xA or regNo == 0x1F:  modules = [muxA, pm1, pm2, lo, pm3, pm4, muxB]
                elif regNo < 0x10: modules = [muxA, muxB, lo] 
                else: modules = [pm1, pm2, pm3, pm4]
            return RF, reg, RF.__dict__[reg], modules 
    
    return MSB, reg, MSB.__dict__[reg], [msb]

    
################################################################################
#
def find(params):
    if len(params['args']) < 2:
        return
    
    sections = registry['sections']
    
    for section in sections:
        arg = ""
        for param in params['args'][1:]:
            arg = arg + param

        arg = arg.upper()
        
        if params.debug == 'find':
            
            print("==== Looking for '%s' in %s ===" % (arg, section))

        if  arg[0].isdigit():
            try:
                val = int(arg, 16)
                for key in section.__dict__:
                    if val == section.__dict__[key]:
                        print("%-60s 0x%X" % ("%s : %s" % (section, key), section.__dict__[key]))
            except:
                pass

        else:
            for key in section.__dict__:
                match = re.search(arg, key)
                if match:
                    try:
                        a = hex(section.__dict__[key])
                        print("%-70s0x%X" % ("%s : %s" % (section, key), section.__dict__[key]))
                    except:
                        print("%-70s%s" % ("%s : %s" % (section, key), section.__dict__[key]))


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
