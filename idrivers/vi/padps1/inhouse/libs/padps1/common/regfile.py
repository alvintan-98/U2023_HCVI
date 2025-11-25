#!/usr/bin/python3
import os, sys, re
import random
import operator
import datetime
import collections

################################################################################
#
try:
    from  libs.padps1.common.tbus import TesterBus
except:
    pass
     
from  libs.generic.decorators import memoized,delegate
from  libs.generic.find       import resources
from  libs.generic.find       import registry

################################################################################
# register file
################################################################################

@memoized
def getRegister():
    return TesterBus.Register()

@memoized
def getRegisterBus(slot):
#    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg))
    return TesterBus.Resource("Slot" + str(slot)).getFirstRsrcItem().getInstrument().getRegisterBus("BigBus")

@memoized
def getResource(slot, pin):
    return TesterBus.Resource("Slot" + str(slot) + "[" + str(pin) + "]")

class regfile(object):

    def __init__(self, slot = None):

        self.slot = slot
        self.reg = getRegister()

    def peek(self, addr):
        getRegister().setRegisterBus(getRegisterBus(self.slot))
        val= getRegister().read(addr)
        if 'bus' in registry['debug']:
            regName, regAddr, regSize = resources(addr, size = 8)
            print("peek(%s) = 0x%04x" % (regName, val))
        return  val

    def poke(self, addr, val):
        if 'bus' in registry['debug']:
            regName, regAddr, regSize = resources(addr,size=8)
            print("poke(%s, 0x%04x)" % (regName, val))
        getRegister().setRegisterBus(getRegisterBus(self.slot))
        getRegister().write(addr, val)

    def read(self, addr, num):
        getRegister().setRegisterBus(getRegisterBus(self.slot))
        return getRegister().dmaRead(addr, num)

    def write(self, addr, val):
        getRegister().setRegisterBus(getRegisterBus(self.slot))
        getRegister().dmaWrite(addr, val)

        
