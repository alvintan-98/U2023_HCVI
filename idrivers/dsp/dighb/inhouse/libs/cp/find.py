#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

from   ..generic.decorators import memoized
from   ..generic.registry import registry
from   .params import Params


################################################################################
@memoized
def resources(register):
    sections = registry['sections']
   
    step = 16
    items = None
    txt = None
    for section in sections:
        for key in section.__dict__:
       #     print "'"+key+"'"
            
            match = re.search('^' + register + '_RESOURCES' + '$', key)
            if match:
                
                #print section.__dict__[key]
                items = []
                try:       item = section.__dict__[key]
                except:    item = hex(section.__dict__[key])

                txt = item

                val = re.split(',|-|\.\.', item)
                #val = re.split(',', item)
                if len(val) == 1:
                    items.append(int(val[0]))
                    step = 16
                elif len(val) == 2:
                    item = list(range(int(val[0]), int(val[1]) + 1, 1))
                    step = 1
                elif len(val) == 3:
                    item = list(range(int(val[0]), int(val[2]) + 1, int(val[1]) - int(val[0])))
                    step = int(val[1]) - int(val[0])
                else:
                    pass

                
                items.extend(item)
                break

#    print "%-40s%s" % (key, items)
    return items, step,  txt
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
                val = int(arg,16)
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
Examples: 
    prism find ^STAT$       - To look for whole word STAT
    prism find DAC_REF      - To look for all register and fields having DAC_REF in its name
    """
    registry['help']['commands']['lkup'] = '    Same as find. See help find.'
      
    registry['commands']['find'] = find, 'Same as lkup. Searches for registers'
    registry['commands']['lkup'] = find, 'Searches for registers'

__init__()
        
################################################################################
#
