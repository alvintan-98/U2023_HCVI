#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from  .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
from .dumperutil import findpath, uniqueslots
from .common import WdspCommon

class WdspSWITCH:
    #print globals()

    @staticmethod
    def _isOldWDSP(slot):
        name = getRegisterBus(slot, 1).getName()
        print(name)
        if (name.find("WDSP_DIG") == -1):
            return False
        return True

    @staticmethod
    def switch(params):
        '''Provides configuration options for the ADC input connection switch controller.\n\nreset disconnects all WDSP Resources and resets the switch connection error bit if it was set.\n\n-display displays the state of the user controllable switches.\n\nWhen -connect=sma|testclk100mhz|testsine100mhz is specified, the specified element will be connected to the ADC input.\n\nWhen -disconnect=sma|testclk100mhz|testsine100mhz is specified, the specified element will be disconnected from the ADC input.\n'''
        WdspSWITCH.help()
        return True

    _EXCLUDED_FUNCTIONS_ = ('switch', 'help', 'dispatch')
    _MAPPED_FUNCS_ = { 
                     }
    _REVERSE_MAPPED_FUNCS_ = {v : k for k,v in _MAPPED_FUNCS_.items()}
    @staticmethod
    def _listCommands(verbose = 0):
        for func in WdspSWITCH.__dict__:
            seperator = ':  '
            if func[0] == '_' or func in WdspSWITCH._EXCLUDED_FUNCTIONS_:
                continue
            mappedname = WdspSWITCH._MAPPED_FUNCS_.get(func)
            if mappedname is None:
                mappedname = func
            outstr = mappedname
            if verbose > 0:
                docStr = WdspSWITCH.__dict__[func].__func__.__doc__
                if docStr is not None:
                    if verbose > 2:
                        docStrs = docStr.split('\n')
                        spacer = ' ' * (len(mappedname) + len(seperator))
                        outstr += seperator + docStrs[0] + '\n'
                        for i in range(1,len(docStrs)):
                            outstr += spacer + docStrs[i] + '\n'
                    elif verbose > 1:
                        outstr += seperator + docStr.split('\n')[0]
                else:
                    outstr += seperator + 'document'
            print ("%s" % (outstr))
    
    @staticmethod
    def help(params = None):
        print(WdspSWITCH.switch.__doc__)
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            WdspSWITCH._listCommands(verbose)
        return True

    @staticmethod
    def display(params):
        '''switch -display\ndisplays the state of the user controllable switches.'''
        spaces = ' ' * 2
        completedItems = []
        for slot, seg in  params.pins.units: 
            #print ("slot = %s seg = %s" %(slot, seg))
            reg = getRegister()
            prevSlot = -1
            prevSeg = -1
            for islot, iseg, chan, pin in  params.pins.pinContext:                             
                if (islot == slot and iseg == seg):
                    #pin.dump()
                    if (prevSlot != slot and prevSeg != seg):
                        print ()
                        print ("%s  %s%s  %s%s" % ("WDSP Switch Summary", "Slot:", slot, "Seg:", seg))
                        print ()
                        print ("%-20s %-4s %-8s %-2s %-14s %-2s %-17s %-2s %-5s" % ("PinName", "Site", "Resource", "| ", "TEST_CLK100_EN", "| ", "DIG_IN_SRC", "| ", "Error"))
                        print ("%-20s %-4s %-8s %-2s %-14s %-2s %-17s %-2s %-5s " % ("-"*20, "-"*4, "-"*8, "| ", "-"*14, "| ", "-"*17, "| ", "-"*5))
                        prevSlot = slot
                        prevSeg = seg
                    #print ("%s" %(getResource(pin).display()))
                    reg.setResource(getResource(pin))
                    error = (reg.read(SAIL.SAIL_SWITCH_CTL) & SAIL.SAIL_SWITCH_CTL_ERROR) >> SAIL.SAIL_SWITCH_CTL_ERROR_OFFSET
                    errorStr = ""
                    if (error != 0):
                        errorstr = "Error"
                    dcvCtrlRead = reg.read(SAIL.SAIL_DCV_CTL) 
                    adcInput = dcvCtrlRead & SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT
                    sma = 0                        
                    if ( adcInput == 0 and error == 0 ):
                        sma = (reg.read(SAIL.SAIL_SWITCH_CTL) & SAIL.SAIL_SWITCH_CTL_CONNECT) >> SAIL.SAIL_SWITCH_CTL_CONNECT_OFFSET
                    regKayak = WdspCommon._getKayak(slot)
                    testClk100Enable = "Disable"
                    if (regKayak.read(KAYAK.KAYAK_CONTROL_Kayak) & KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN != 0):
                        testClk100Enable = "Enable"                                     
                    digInSrcStr = "Disconnect (AGND)"
                    if (adcInput != 0):
                        if (dcvCtrlRead & SAIL.SAIL_DCV_CTL_TEST_MODE):
                            digInSrcStr = "TestSine100Mhz"
                        else:
                            digInSrcStr = "TestClk100Mhz"
                    elif sma != 0:
                        digInSrcStr = "SMA (J_DIG_" + str(chan)
                        if (pin.channel % 2 == 1): # channel 1 and 3, channel is 0-based
                            digInSrcStr += "_B)"
                        else:
                            digInSrcStr += "_A)"
                    print ("%-20s %-4s %-8s %-2s %-14s %-2s %-17s %-2s %-5s " % (pin.name, pin.site, pin.channel, "| ", testClk100Enable, "| ", digInSrcStr, "| ", errorStr))
        return True

    @staticmethod
    def connect(params):
        '''switch -connect=sma|testclk100mhz|testsine100mhz\nMakes connections to the ADC input via the switch mechanism.'''
        chan1 = False
        chan2 = False
        connect = params['connect']
        if (connect != "testclk100mhz" and connect != "sma" and connect != "testsine100mhz"):
            print ("connect: switch name '%s' is not supported" % (connect))
            return False
        completedResource = []
        for slot, seg in  params.pins.units: 
            print ("Switch Connect for slot = %s seg = %s" %(slot, seg))
            res = TesterBus.Resource()
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    rsrcName = pin.resourceName[:-2]
                    #pin.dump()
                    if (pin.channel == 0 or pin.channel == 1) and (connect == "testsine100mhz"):
                        print ("****Error****: invalid connect option for pin %s" %(pin.resourceName))
                        print ()
                        return False                              
                    elif rsrcName not in completedResource:
                        #print ("%s" %(getResource(pin).display()))
                        res.logicOr(getResource(pin))
                        completedResource.append(rsrcName)
                    else:
                        if (connect == "sma"):
                            print ("****Error****: only one chan per pair A/B can be connected at a time")
                            print ()
                            return False
                    # Check if resource is currently connect to something else different
                    reg = getRegister()
                    print ("%s" %(getResource(pin).display()))
                    reg.setResource(getResource(pin))
                    if ((reg.read(SAIL.SAIL_SWITCH_CTL) & SAIL.SAIL_SWITCH_CTL_ERROR) >> SAIL.SAIL_SWITCH_CTL_ERROR_OFFSET != 0):
                        print ("****Error****: switch control status error")
                        return
                    dcvCtrlRead = reg.read(SAIL.SAIL_DCV_CTL) 
                    adcInput = dcvCtrlRead & SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT
                    if (adcInput != 0):
                        if (dcvCtrlRead & SAIL.SAIL_DCV_CTL_TEST_MODE):
                            if (connect != "testsine100mhz"):
                                print ("****Error****: Pin = %s is currently connected to TestSine100Mhz.  It has to be disconnected first before connecting to %s"%(pin.resourceName, connect))
                                return
                        else:
                            if (connect != "testclk100Mhz"):
                                print ("****Error****: Pin = %s is currently connected to TestClk100Mhz.  It has to be disconnected first before connecting to %s"%(pin.resourceName, connect))
                                return
                    elif ((reg.read(SAIL.SAIL_SWITCH_CTL) & SAIL.SAIL_SWITCH_CTL_CONNECT) >> SAIL.SAIL_SWITCH_CTL_CONNECT_OFFSET != 0):
                        if (connect != "sma"):
                            print ("****Error****: Pin = %s is currently connected to SMA.  It has to be disconnected first before connecting to %s"%(pin.resourceName, connect))
                            return                     
            reg = WdspCommon._getSailboat(slot, seg)
            reg.setResource(res) 
            if ((connect == "testclk100mhz") or (connect == "testsine100mhz")): 
                if connect == "testclk100mhz":        
                    reg.write(SAIL.SAIL_DCV_CTL, SAIL.SAIL_DCV_CTL_TEST_MODE_WE | 0 | SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT_WE | SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT);
                else:
                    reg.write(SAIL.SAIL_DCV_CTL, SAIL.SAIL_DCV_CTL_TEST_MODE_WE | SAIL.SAIL_DCV_CTL_TEST_MODE | SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT_WE | SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT);
                if (WdspSWITCH._isOldWDSP(slot)):
                    #print "Write Oldboard"
                    regKayak = WdspCommon._getKayak(slot)
                    regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | (0x0 << KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET));                        
                    regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE | KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN)                                   
                else:
                    #print "Write New board"
                    regKayak = WdspCommon._getKayak(slot) 
                    if (connect == "testclk100mhz"):
                        regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | (0x2 << KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET));                        
                    else:  # testsine100mhz
                        regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | (0x1 << KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET));                
            else:               
                regKayak = WdspCommon._getKayak(slot)
                regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE | 0)
                regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | (0x0 << KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_OFFSET));                
                reg.write(SAIL.SAIL_SWITCH_CTL, SAIL.SAIL_SWITCH_CTL_CONNECT_WE | SAIL.SAIL_SWITCH_CTL_CONNECT);                                     
            print ("Connecting %s to %s" %(res.display(), connect))
                    
        return True

    @staticmethod
    def disconnect(params):
        '''switch -disconnect=sma|testclk100mhz|testsine100mhz\nDisconnects the named items from the ADC input.'''
        disconnect = params['disconnect']
        if (disconnect != "testclk100mhz" and disconnect != "sma" and disconnect != "testsine100mhz"):
            print ("disconnect: switch name '%s' is not supported" % (disconnect))
            return False
        
        for slot, seg in  params.pins.units: 
            print ("Switch Disconnect for slot = %s seg = %s" %(slot, seg))
            reg = WdspCommon._getSailboat(slot, seg)            
            regKayak = WdspCommon._getKayak(slot)            
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    #pin.dump()
                    if (pin.channel == 0 or pin.channel == 1) and (disconnect == "testsine100mhz"):
                        print ("****Error****: invalid disconnect option for pin %s" %(pin.resourceName))
                        print ()
                        return False
                    reg.setResource(getResource(pin))                
                    if disconnect == "testclk100mhz" or disconnect == "testsine100mhz":                         
                        if (WdspSWITCH._isOldWDSP(slot)):                                      
                            regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE | 0)                                                   
                        else:
                            mask = 0x200;
                            if (disconnect == "testclk100mhz"):
                                mask = 0x400;
                            oldVal = regKayak.read(KAYAK.KAYAK_CONTROL_Kayak) & KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL; 
                            clearedVal = oldVal & ~(mask); # Clear bit disconnect
                            newVal = (0 & KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL) | clearedVal; # Set bits disconnect
                            regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | newVal);                
                        reg.write(SAIL.SAIL_DCV_CTL, SAIL.SAIL_DCV_CTL_TEST_MODE_WE | SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT_WE | 0);                    
                    else:
                        reg.write(SAIL.SAIL_SWITCH_CTL, SAIL.SAIL_SWITCH_CTL_CONNECT_WE | 0);                                                         
                    print ("Disconnecting %s from %s" %(getResource(pin).display(), disconnect))

        return True

    @staticmethod
    def reset(params):
        '''switch reset\nDisconnects all WDSP Resources and resets the switch connection error bit if it was set.'''
        for slot, seg in  params.pins.units: 
            print ("Switch reset for slot = %s seg = %s" %(slot, seg))
            reg = WdspCommon._getSailboat(slot, seg) 
            regKayak = WdspCommon._getKayak(slot)                           
            for islot, iseg, chan, pin in  params.pins.pinContext:
                if islot==slot and iseg==seg:
                    #print ("%s" %(getResource(pin).display()))
                    reg.setResource(getResource(pin)) 
                    #if error bit is set, clear it first                        
                    if (reg.read(SAIL.SAIL_SWITCH_CTL) & SAIL.SAIL_SWITCH_CTL_ERROR) != 0:
                        reg.write(SAIL.SAIL_SWITCH_CTL, SAIL.SAIL_SWITCH_CTL_ERROR);                        
                    reg.write(SAIL.SAIL_DCV_CTL, SAIL.SAIL_DCV_CTL_TEST_MODE_WE | SAIL.SAIL_DCV_CTL_DCV_ADC_INPUT_WE | 0);
                    reg.write(SAIL.SAIL_SWITCH_CTL, SAIL.SAIL_SWITCH_CTL_CONNECT_WE | 0);
            if (WdspSWITCH._isOldWDSP(slot)):
                regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_TEST_CLK100_EN_WE | 0)                                                   
            else:
                regKayak.write(KAYAK.KAYAK_CONTROL_Kayak, KAYAK.KAYAK_CONTROL_Kayak_SQR_SIN_CTL_WE | 0);                
            
                
        return True

    @staticmethod
    def dispatch(params):
        params['args'].remove("switch")
        for opt in params['options']:
            params['args'].append(opt)
            if '--display' in opt:
                params['args'].append("display")
        printHelp = True
        for funcName in params['args']:
            if funcName[0] == '_' or funcName[0] == '-':
                continue
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in WdspSWITCH.__dict__:
                    print ("%s" %(WdspSWITCH.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in WdspSWITCH.__dict__:
                result = WdspSWITCH.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(WdspSWITCH.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown switch command: %s" % (funcName))
        if printHelp is True:
            WdspSWITCH.help(params)

registry['commands']['switch'] = WdspSWITCH.dispatch, "Controls for the switches leading to the ADC input"
registry['help']['commands']['switch'] = WdspSWITCH.switch.__doc__
