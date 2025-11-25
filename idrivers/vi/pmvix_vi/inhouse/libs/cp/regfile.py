#!/usr/bin/python3
import os, sys, re
import random
import operator
import datetime
import collections

################################################################################
#
from  ..generic.decorators import memoized,delegate
from  .tbus import TesterBus

################################################################################
# register file
################################################################################

@memoized
def getRegister():
    return TesterBus.Register()

@memoized
def getRegisterBus(slot, seg):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg))

@memoized
def getResource(pin):
   # return TesterBus.Resource("Slot%s[%s]" % (pin.slot, pin.seg*64+pin.channel))
    return TesterBus.Resource("Slot%s.%s" % (pin.slot, pin.resourceName))

class regfile(object):

    def __init__(self, pin):

        self.pin = pin
        self.reg = getRegister()

    def peek(self, addr):
        if self.pin.channel == None: getRegister().setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg)) 
        else:                        getRegister().setResource(getResource(self.pin))
        return getRegister().read(addr)

    def poke(self, addr, val):
        if self.pin.channel == None: getRegister().setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg)) 
        else:                        getRegister().setResource(getResource(self.pin))
        getRegister().write(addr, val)

    def read(self, addr, num):
        if self.pin.channel == None: getRegister().setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg)) 
        else:                        getRegister().setResource(getResource(self.pin))
        return getRegister().dmaRead(addr, num)

    def write(self, addr, val):
        if self.pin.channel == None: getRegister().setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg)) 
        else:                        getRegister().setResource(getResource(self.pin))
        getRegister().dmaWrite(addr, val)

class RegFile(regfile):

    def __init__(self, pin):
        super(RegFile, self).__init__(pin)

    def read(self, addr):
        return super(RegFile, self).peek(addr)

    def write(self, addr, val):
        super(RegFile, self).poke(addr, val)

    def dmaRead(self, addr, num):
        return super(RegFile, self).read(addr, num)

    def dmaWrite(self, addr, val):
        super(RegFile, self).write(addr, val)
        
        
