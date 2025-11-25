#!/usr/bin/python3
import os, sys, re

from ..generic.registry import registry, Registry
from .params import Params
from .tbus import *
from .regfile import regfile, getRegister, getRegisterBus, getSail, getDigHmc, getDigAdc, getKayak, getDigAdcChan
from .dumperutil import findpath, uniqueslots
from .common import WdspCommon

def doImports():
    findpath("clk_reset.py")
    global clk_reset
    import clk_reset
    findpath("dig_reset.py")
    global dig_reset
    import dig_reset
    findpath("hmc_reset.py")
    global hmc_reset
    import hmc_reset
    print ()

## ---------------------------------------------------------------------------

################################################################################
# class provides access to support init functions
################################################################################
#
class Init:

    @staticmethod
    def Init():
        '''init (no additional arguments)\n\nRuns the reset recipes for the clock and digitizer (HMC, ADC, and JESD)'''
        pass

    @staticmethod
    def _doImports():
        findpath("clk_reset.py")
        global clk_reset
        import clk_reset
        findpath("dig_reset.py")
        global dig_reset
        import dig_reset
        findpath("hmc_reset.py")
        global hmc_reset
        import hmc_reset
        print ()

    @staticmethod
    def _doResets(regs, slot):
        # clk
        if not clk_reset.do(regs):
          print ("*******Clk Reset Error: Exiting..*******")
          return False
        # dig reset (performs HMC, ADC, and Jesd reset)
        dig_reset.do(regs, slot)
#       xxx_reset.do(regs)
        pass

    ############################################################################
    @staticmethod
    def dispatch(params):
        """ """
        #reg = regfile(params['pins'][0])
        if 'help' in params['args']:
            print(Init.Init.__doc__)
            return
        Init._doImports()
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        prevSlot = -1
        for slot, seg in  params.pins.units:
            if prevSlot != slot:
                print ("Start Resetting Slot %s:" %slot)
                regs = {'fpgaS1' : WdspCommon._getSailboat(slot, 1),
                        'fpgaS2' : WdspCommon._getSailboat(slot, 2),
                         'adcS1' : WdspCommon._getDigAdcChan(slot, 1),
                         'adcS2' : WdspCommon._getDigAdcChan(slot, 2),
                         'adcS3' : WdspCommon._getDigAdcChan(slot, 3),
                         'adcS4' : WdspCommon._getDigAdcChan(slot, 4),
                          'kayak': WdspCommon._getKayak(slot),
                           'hmc' : WdspCommon._getDigHmc(slot)}
                Init._doResets(regs, slot)
                prevSlot = slot
        pass

registry['commands']['init'] = Init.dispatch, "initialize board"
registry['help']['commands']['init'] = Init.dispatch.__doc__
