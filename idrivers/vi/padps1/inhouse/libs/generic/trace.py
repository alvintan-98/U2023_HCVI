#!/usr/bin/python3

import os, sys, re
import random
import operator
import datetime
import collections

try:
    from  libs.padps1.common.tbus import TesterBus
except:
    pass

from   libs.generic.params import Params
from   libs.generic.registry import registry

################################################################################
def trace(params):
    
    TesterBus.tbus.setB("TracingEnable", 1) 
    
    if len(params['args']) < 2:
        return

    state = params['args'][1]
    state = state.upper() 
    
    if "ON" == state or "1" == state:
#        TesterBus.CAP.CapArea("").setI("Debug.Trace.Enable",31)
        TesterBus.tbus.setB("TracingEnable", 1)
    else: 
        TesterBus.tbus.setB("TracingEnable", 0)    
 
    
################################################################################
#
def __init__():
    registry['help']['commands']['trace'] = """
    trace  <VALUE>
        VALUE = ON/OFF
    """
    registry['commands']['trace'] = trace, "Enables/ disables simTrace'"

__init__()

