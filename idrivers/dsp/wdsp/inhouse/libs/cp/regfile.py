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

def getRegister():
    return TesterBus.Register()

def getRegisterBus(slot, seg):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg))

def getCpin(slot):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("SEG0")

def getSail(slot):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("SEG1")

def getKayak(slot):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("KAYAK")

def getDigHmc(slot):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("DigClkBus")

def getDigAdc(slot, seg):
    return TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("AD9689Seg" + str(seg))

def getDigAdcChan(slot, chan):
    return TesterBus.Resource("Slot%s.DIGADC_%s" % (slot, chan))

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
            if addr == "CPIN_FPGA_REV":
                reg.setRegisterBus(getCpin(self.pin.slot))
                addr = 0xfc
            else:
                reg.setRegisterBus(getKayak(self.pin.slot))
            returnVal = reg.read(addr)
        return returnVal

    def poke(self, addr, val):
        reg = getRegister()
        if self.pin.channel == None: reg.setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg))
        else:                        reg.setResource(getResource(self.pin))
        try:
            reg.write(addr, val)
        except:
            reg.setRegisterBus(getKayak(self.pin.slot))
            reg.write(addr, val)

    def read(self, addr, num):
        reg = getRegister()
        if self.pin.channel == None: reg.setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg))
        else:                        reg.setResource(getResource(self.pin))
        returnVal = 0
        try:
            returnVal = reg.dmaRead(addr, num)
        except:
            reg.setRegisterBus(getKayak(self.pin.slot))
            returnVal = reg.dmaRead(addr, num)
        return returnVal

    def write(self, addr, val):
        reg = getRegister()
        if self.pin.channel == None: reg.setRegisterBus(getRegisterBus(self.pin.slot, self.pin.seg))
        else:                        reg.setResource(getResource(self.pin))
        try:
            reg.dmaWrite(addr, val)
        except:
            reg.setRegisterBus(getKayak(self.pin.slot))
            reg.dmaWrite(addr, val)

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
