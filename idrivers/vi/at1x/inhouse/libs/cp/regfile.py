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
def getResource(slot, seg, pin):
#    print "Slot" + str(slot) + "[" + str(pin - 1 +  (seg-1) * 16) + "]"
    return TesterBus.Resource("Slot" + str(slot) + "[" + str(pin -1 +  (seg-1 ) * 48) + "]")

class regfile(object):

    def __init__(self, slot = None, seg = None, pin = None):

        self.slot = slot
        self.seg = seg
        self.pin = pin
        self.reg = getRegister()

    def peek(self, addr):
        if self.pin == None:  getRegister().setRegisterBus(getRegisterBus(self.slot, self.seg))
        else:                 getRegister().setResource(getResource(self.slot, self.seg, self.pin))
        return getRegister().read(addr)

    def poke(self, addr, val):
        if self.pin == None:  getRegister().setRegisterBus(getRegisterBus(self.slot, self.seg))
        else:                 getRegister().setResource(getResource(self.slot, self.seg, self.pin))
        getRegister().write(addr, val)

    def read(self, addr, num):
        if self.pin == None:  getRegister().setRegisterBus(getRegisterBus(self.slot, self.seg))
        else:                 getRegister().setResource(getResource(self.slot, self.seg, self.pin))
        return getRegister().dmaRead(addr, num)

    def write(self, addr, val):
        if self.pin == None:  getRegister().setRegisterBus(getRegisterBus(self.slot, self.seg))
        else:                 getRegister().setResource(getResource(self.slot, self.seg, self.pin))
        getRegister().dmaWrite(addr, val)

class RegFile(regfile):

    def __init__(self, slot = None, seg = None, pin = None):
        super(RegFile, self).__init__(slot, seg, pin)

    def read(self, addr):
        return super(RegFile, self).peek(addr)

    def write(self, addr, val):
        super(RegFile, self).poke(addr, val)

    def dmaRead(self, addr, num):
        return super(RegFile, self).read(addr, num)

    def dmaWrite(self, addr, val):
        super(RegFile, self).write(addr, val)
        
        
