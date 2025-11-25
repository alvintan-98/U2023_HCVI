#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from  .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
#from .dumperutil import findpath, uniqueslots

class Vi100STATUS:

    @staticmethod
    def setup(params):
        '''
        Provides status information for VI100.
        'display' command shows temperature and measured rail information.
        '''
        Vi100STATUS.help()
        return True
    
    @staticmethod
    def help(params = None):
        print (Vi100STATUS.setup.__doc__)
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            Vi100STATUS._listCommands(verbose)
        return True

    @staticmethod
    def display(params):
        '''status -display\ndisplays the state of the user controllable switches.'''
        prevSlot = -1
        prevSeg = -1
        completedPin = []
        completedSlot = []
        chanList = []
        bankList = []
        slotList = []
        tempPaDict = {}
        tempDacDict = {}
        count = 0
        tempPaLsb = 63e-3
        tempDacLsb = 165e-3
        for slot, seg, chan, pin in  params.pins.pinContext:
            reg = getRegister()
            chanString = "slot" + str(slot) + "_" + str(chan)
            bank = (int(chan)-1)/4
            bankString = "slot" + str(slot) + "_" + str(bank)
            if chanString not in chanList:
                reg.setResource(getResource(pin))
                reg.write(VIC.XADC_READ_P, int(chan)-1)
                tempPaRead = reg.read(VIC.XADC_READ)
                tempPaDict[chanString] = tempPaRead*tempPaLsb
                chanList.append(chanString)
            if bankString not in bankList:
                reg.setResource(getResource(pin))
                reg.write(VIC.XADC_READ_P, bank+28)
                tempDacRead = reg.read(VIC.XADC_READ)
                tempDacDict[bankString] = tempDacRead*tempDacLsb
                bankList.append(bankString)

        for slot, seg, chan, pin in  params.pins.pinContext:
            reg = getRegister()
            if slot not in completedSlot:
                print 
                print ("{:4} {:3}".format("Slot", slot))
                print
                print ("{:4} {:1} {:9} {:10} {:16} {:16}".format("", "", "Temp (PA)", "Temp (DAC)", "+Rail (measured)", "-Rail (measured)"))
                print ("{:4} {:1} {:9} {:10} {:16} {:16}".format("", "", "---------", "----------", "----------------", "----------------"))
                for islot, iseg, ichan, ipin in  params.pins.pinContext:
                    if (slot == islot):
                        pinString = "slot" + str(islot) + "_" + str(ipin)
                        if pinString not in completedPin:
                            chanString = "slot" + str(slot) + "_" + str(chan)
                            bank = (int(chan)-1)/4
                            bankString = "slot" + str(slot) + "_" + str(bank)
                            tempPa = tempPaDict[chanString]
                            tempDac = tempDacDict[bankString]
                            railPos = "N/A"
                            dbgRailDacRead = reg.read(VIC.DBG_RAIL_DAC)
                            if ((dbgRailDacRead & VIC.DBG_RAIL_DAC_P48V_CTRL) >> VIC.DBG_RAIL_DAC_P48V_CTRL_OFFSET):
                                railPos = "110 V"
                            else:
                                reg.write(VIC.XADC_READ_P, 16)
                                xadcReadRead = reg.read(VIC.XADC_READ)
                                railPos = xadcReadRead * 13.7e-3
                            railNeg = "N/A"
                            reg.write(VIC.XADC_READ_P, 24)
                            xadcReadRead = reg.read(VIC.XADC_READ)
                            railNeg = xadcReadRead * -13.7e-3
                            colorOdd = '\033[91m'
                            colorEnd = '\033[0m'
                            if ((count % 2) == 1):
                                color = colorOdd
                            else:
                                color = colorEnd

                            print ("{:4} {:1} {:^9} {:^10} {:^16} {:^16}".format(color+ipin.name, "|", tempPa, tempDac, railPos, railNeg)+colorEnd)
                            count += 1
                            completedPin.append(pinString)
                completedSlot.append(slot)
        print

    @staticmethod
    def dispatch(params):
        params['args'].remove("status")
        for opt in params['options']:
            params['args'].append(opt)
            if '--display' in opt:
                params['args'].append("display")
        printHelp = True
        for funcName in params['args']:
            if funcName[0] == '_' or funcName[0] == '-':
                continue
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in Vi100STATUS.__dict__:
                    print ("%s" %(Vi100STATUS.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in Vi100STATUS.__dict__:
                result = Vi100STATUS.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(Vi100STATUS.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown setup command: %s" % (funcName))
        if printHelp is True:
            Vi100STATUS.help(params)


registry['commands']['status'] = Vi100STATUS.dispatch, "Displays status information"
registry['help']['commands']['status'] = Vi100STATUS.setup.__doc__



