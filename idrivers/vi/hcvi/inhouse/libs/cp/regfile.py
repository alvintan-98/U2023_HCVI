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
def getCpin(slot):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("SEG0")

# FIXME: confirm this routine is not necessary
# @memoized
# def getVic(slot, seg):
#     #return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("SEG1")
#     return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("SEG" + str(seg))

@memoized
def getResource(pin):
    return TesterBus.Resource("Slot%s.%s" % (pin.slot, pin.resourceName))

class regfile(object):

    def __init__(self, pin):

        self.pin = pin
        self.reg = getRegister()

    def peek(self, addr):
        reg = getRegister()
        if self.pin.channel == None: reg.setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg))
        else:                        reg.setResource(getResource(self.pin))
        returnVal = 0
        try:
            returnVal = reg.read(addr)
        except:
            reg.setRegisterBus(getCpin(self.pin.slot))
            returnVal = reg.read(addr)
        return returnVal

    def poke(self, addr, val):
        reg = getRegister()
        if self.pin.channel == None: reg.setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg))
        else:                        reg.setResource(getResource(self.pin))
        try:
            reg.write(addr, val)
        except:
            reg.setRegisterBus(getCpin(self.pin.slot))
            reg.write(addr, val)
            #print("Fail to write register address 0x{:x}.".format(addr))

    def read(self, addr, num):
        reg = getRegister()
        if self.pin.channel == None: reg.setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg))
        else:                        reg.setResource(getResource(self.pin))
        returnVal = 0
        try:
            returnVal = reg.dmaRead(addr, num)
        except:
            print("Fail to read register address 0x{:x}.".format(addr))
            returnVal = -1
        return returnVal

    def write(self, addr, val):
        reg = getRegister()
        if self.pin.channel == None: reg.setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg))
        else:                        reg.setResource(getResource(self.pin))
        try:
            reg.dmaWrite(addr, val)
        except:
            print("Fail to do DMA write to register address 0x{:x}.".format(addr))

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
