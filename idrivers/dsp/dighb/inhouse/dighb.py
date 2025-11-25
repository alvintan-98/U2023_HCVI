#!/usr/bin/python3
#
import os, sys, re
import datetime
import shlex
import time

import libs
from libs.generic import *
from libs.generic.registry import registry
from libs.generic.utils import clamp
from libs.cp import *  
from libs.cp.pins import Pin, Pins, PinGroup
from libs.cp import parser
from libs.cp.tbus import *

################################################################################
# main
################################################################################
def main():
    registry['sections'] = [CPIN, SEG, CPLD]
    registry['groups'] = PinGroup() 
    registry['importPins'](registry['groups'], ["DIGHB", "PHX_DIGHB"])
    registry['pins'] = registry['groups']['.']
    
  
    if os.path.isfile('startup'):  
        libs.cp.execute.execLine('exec startup')
                
    params = parser.parse(sys.argv[1:])
    parser.dispatch(params)

if __name__ == '__main__':
    main()

