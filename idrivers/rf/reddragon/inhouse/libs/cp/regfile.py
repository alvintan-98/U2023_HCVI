#!/usr/bin/python3
import re

################################################################################

from  ..generic.decorators import memoized
from  ..generic.registry import registry  #
from  .tbus import TesterBus, RF, MSB 


################################################################################
# 
@memoized
def getRegister():
    return TesterBus.Register()


@memoized
def getRegisterBus(slot):
    return TesterBus.Resource("Slot" + str(slot)).getFirstRsrcItem().getInstrument().getRegisterBus("BigBus")


################################################################################
@memoized
def trueAddr(register, pin):
    if isinstance(register, str):
        sections = registry['sections']
        for section in sections:
            if section == RF:
                for key in section.__dict__:
                    match = re.search('^' + register + '$', key)
                    if match: 
                        return  (section.__dict__[key]) + 0x100 - 0x20 + 0x20 * pin.seg
    
            if section == MSB:
                for key in section.__dict__:
                    match = re.search('^' + register + '$', key)
                    if match: 
                        return   section.__dict__[key]
                        
    return register            


################################################################################
# 
class regfile(object):

    def __init__(self, pin):
        self.pin = pin

    def peek(self, addr):
        getRegister().setRegisterBus(getRegisterBus(self.pin.slot))
        return  [getRegister().read(trueAddr(addr, self.pin)) for _ in range(3)][2]

    def poke(self, addr, val):
        getRegister().setRegisterBus(getRegisterBus(self.pin.slot))
        for _ in range(3): getRegister().write(trueAddr(addr, self.pin), val)

    def read(self, addr, num):
        getRegister().setRegisterBus(getRegisterBus(self.pin.slot))
        return getRegister().dmaRead(trueAddr(addr, self.pin), num)

    def write(self, addr, val):
        getRegister().setRegisterBus(getRegisterBus(self.pin.slot))
        getRegister().dmaWrite(trueAddr(addr, self.pin), val)
