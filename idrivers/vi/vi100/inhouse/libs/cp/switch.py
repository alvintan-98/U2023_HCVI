#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from  .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
#from .dumperutil import findpath, uniqueslots

#import InstrGeneric
import THCTL  # import the THCTL registers,

slotIdName = {}
slotIdSeg = {}
segIdName = {}
segIdFuncName = {}
segIdFuncAddr = {}

#extra dictionary for parsing GUI line
#slotNameId = {slotName:slotId,...} 
#segNameId = {slotName+segName:segId,...}
#slotName+segName is unique
slotNameId = {} 
segNameId = {} 

#instrDic = {slotName+segName:instrument,...}
instrDic = {}

#from InstrGeneric import TesterBus # Make testerBus local for access.
#from TesterBus import CAP # Make Cap local for access.

class Vi100SWITCH:

    @staticmethod
    def switch(params):
        '''
        Provides display information for VI100.
        'display' command shows switch control information from VI100 to THCtl.

        VI100 Dumper can use verbose mode to show the resister register bit which controls the relay.
        ex:
            vi100 switch display -slot=7 -all -v

        VI100 relays can be closed and opened by using close or open command.

        vi100 switch -close=[relay name]
            relay name    The relays are shown by the switch display, and the resister relay name needs to use verbose mode.
            ex:
                vi100 switch -close=A_HS,HS_Bit18,MUX_0x2A0,HS_LS_CAL -slot=7 -pin=v3a
                vi100 switch -open=A_HF -slot=7 -pin=v5a
        '''
        Vi100SWITCH.help()
        return True
    
    @staticmethod
    def help(params = None):
        print (Vi100SWITCH.switch.__doc__)
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            Vi100SWITCH._listCommands(verbose)
        return True

    @staticmethod
    def findSlots() :
    
        retLst = []
        for lst in slotIdName.values() :
            retLst.append(lst[0] + "." + lst[1])
        
        return retLst

    @staticmethod
    def setSlots(instrFind, segFind) :
        res = TesterBus.Resource("AllSystemResources")
        slotLst =  res.listSlots()
        
        slItr  = res.getSlotRsrcIter()
    
        #i = 0
        while (slItr.atEnd() == False):
            slotId = slItr.getSlotId()
            slotName = slItr.getIterName()
            
            # maybe it will be needed for 'Temp_sense_DC' 
            #slotNumNameId[i] = [slotName,slotId]
            #i += 1
            
            instr = slItr.getInstrument()
            #instrInfo(instr)
            instrName = instr.getName()
            if ( instrName != instrFind) :
                slItr.next()
                continue
            
            slotIdName[slotId] = [slotName,instrName]
            slotNameId[slotName] = slotId
            resSl = TesterBus.Resource(slotName)                
            busLst = instr.listRegisterBuss()
            
            instrDic[slotName + "." + instrName] = slItr.getInstrument()
            
            if len(busLst) > 0 and busLst[0] != '<NULL>' and busLst[0] != '0' :
                segIdLst = []
                for bus in busLst :
                    if bus != segFind :
                        continue
                    regBus = instr.getRegisterBus(bus)
                    rBusId = regBus.getId()
                    segIdLst.append(rBusId)
                    rBusName = regBus.getName()
                    segIdName[rBusId] = bus
                    segNameId[slotName+bus] = rBusId
                    
                    segmentReg = TesterBus.Register()
                    busReg    = instr.getRegisterBus(bus)
                    segmentReg.setRegisterBus(busReg)   
                    segIdFuncName[rBusId] = segmentReg.listFuncNames()
                    #segIdFuncAddr[rBusId] = segmentReg.listFuncAddr()
                
                slotIdSeg[slotId] = segIdLst
    
    
            slItr.next()
    
    @staticmethod
    def setInstrument(thctl, instrName, segName) :
    
        lst = thctl.split(".")
        slotName = lst[0]
        slotNum = slotNameId[slotName]
        assignReg = Vi100SWITCH.assignRes(instrName, slotName, slotNum, segName)
        assignInstr = instrDic[thctl]
        
        return assignReg, assignInstr
        
    @staticmethod
    def isNewVI100(slot) :
 
        res = TesterBus.Resource("AllSystemResources")
        slItr  = res.getSlotRsrcIter()
        
        while (slItr.atEnd() == False):
            slotId = slItr.getSlotId()
            if slotId == slot:
                instrName = slItr.getInstrInfo().getInstrId().getName()
                instrVariation = slItr.getInstrInfo().getInstrId().getVariation()
                if instrName == 'PHX_VI100_16' and instrVariation >= '04': #It uses for resistor relay.
                    return True
                elif instrName == 'PHX_VI100_32' and instrVariation >= '01':
                    return True
                else:
                    return False
            else :
                slItr.next()

    #################################################################
    ##### assign current THCTL
    
    @staticmethod
    def assignRes(instrName, slotName, slotNum, segName) :
        """
            assignRes - set necessary resources for r/w commands
                         
            Input      - instrName, slotName, slotNum, segName
            
            Return     - TesterBus.Register() set
            
        """
    
        
        res = TesterBus.Resource("AllSystemResources")
        slotLst =  res.listSlots()
        slItr  = res.getSlotRsrcIter()
    
        while (slItr.atEnd() == False):
            slotId = slItr.getSlotId()
            if slotId != slotNum :
                slItr.next()
            else :
                break
       
        instr = slItr.getInstrument()
        name = instr.getName()
        if  name != instrName :
            print ("Script error")
            
        resSl = TesterBus.Resource(slotName)        
        
        regBus = instr.getRegisterBus(segName)
        rBusId = regBus.getId()
        rBusName = regBus.getName()
        
        segmentReg = TesterBus.Register()
        busReg    = instr.getRegisterBus(segName)
        segmentReg.setRegisterBus(busReg)   
            
        return segmentReg

    @staticmethod
    def checkTHCTL() :
        
        thctl = TesterBus.Resource("AllSystemResources")
        slItr  = thctl.getSlotRsrcIter()
        
        while (slItr.atEnd() == False):
            slotId = slItr.getSlotId()
            instr = slItr.getInstrument()
            instrName = instr.getName()
            if slotId == 30:
                if instrName == 'PHX_THCTL' :
                    return True
                else :
                    return False
            else :
                slItr.next()
        
    @staticmethod
    def display(params):
        '''switch -display\ndisplays the state of the user controllable switches.'''
        completedPin = []
        completedSeg = []
        testerType = Vi100SWITCH.checkTHCTL()
        if (testerType) :
            thctl = TesterBus.Resource("PHX_THCTL")
        else :
            thctl = TesterBus.Resource("PHX_VBP")
        thctl_Instr0 = thctl.getFirstRsrcItem().getInstrument()
        reg = TesterBus.Register()
        count = 0
        thctlflag = 0

        for slot, seg, chan, pin in  params.pins.pinContext:
            #reg = getRegister()
            #reg.setResource(getResource(pin))

            if (thctlflag == 0):
                cpinReg = getRegister()
                cpinReg.setResource(getCpin(slot))
                cpinRead = cpinReg.read(VI100.SEG0.CPIN.CALBUS)
    
                # Get THCtl reg and read switch state
                thctlStr = ""
                if (testerType) :
                    if (slot < 30):
                        thctlStr = "_Slot30.PHX_THCTL"
                    else: # (slot < 62)
                        thctlStr = "_Slot62.PHX_THCTL"
                    Vi100SWITCH.setSlots('PHX_THCTL', 'Seg2')
                    Vi100SWITCH.findSlots()
                    thctlReg, assignInstr = Vi100SWITCH.setInstrument(thctlStr, 'PHX_THCTL', 'Seg2')
                else :
                    thctlStr = "_Slot30.PHX_VBP"
                    Vi100SWITCH.setSlots('PHX_VBP', 'Seg2')
                    Vi100SWITCH.findSlots()
                    thctlReg, assignInstr = Vi100SWITCH.setInstrument(thctlStr, 'PHX_VBP', 'Seg2')
                thDcGlblRead = thctlReg.read(THCTL.SEG2.THC.TH_DC_GLBL)
                thctlBHFBLF = (thDcGlblRead & THCTL.SEG2.THC.TH_DC_GLBL_R_BHF_BLF) >> THCTL.SEG2.THC.TH_DC_GLBL_R_BHF_BLF_OFFSET
                thctlBHSBHF = (thDcGlblRead & THCTL.SEG2.THC.TH_DC_GLBL_R_BHS_BHF) >> THCTL.SEG2.THC.TH_DC_GLBL_R_BHS_BHF_OFFSET
                thctlBLSGND = (thDcGlblRead & THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_GND) >> THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_GND_OFFSET
                thctlBLSBLF = (thDcGlblRead & THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_BLF) >> THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_BLF_OFFSET
                thctlBLFGND = (thDcGlblRead & THCTL.SEG2.THC.TH_DC_GLBL_R_BLF_GND) >> THCTL.SEG2.THC.TH_DC_GLBL_R_BLF_GND_OFFSET
                thDcDmmRead = thctlReg.read(THCTL.SEG2.THC.TH_DC_DMM)
                thctlBHFDHF = (thDcDmmRead & THCTL.SEG2.THC.TH_DC_DMM_R_BHF_DHF) >> THCTL.SEG2.THC.TH_DC_DMM_R_BHF_DHF_OFFSET
                thctlBHSDHS = (thDcDmmRead & THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHS) >> THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHS_OFFSET
                thctlBHSDHF = (thDcDmmRead & THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHF) >> THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHF_OFFSET
                thctlBLSDLS = (thDcDmmRead & THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLS) >> THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLS_OFFSET
                thctlBLSDLF = (thDcDmmRead & THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLF) >> THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLF_OFFSET
                thctlBHGDHG = (thDcDmmRead & THCTL.SEG2.THC.TH_DC_DMM_R_BHG_DHG) >> THCTL.SEG2.THC.TH_DC_DMM_R_BHG_DHG_OFFSET
                thctlBLFDLF = (thDcDmmRead & THCTL.SEG2.THC.TH_DC_DMM_R_BLF_DLF) >> THCTL.SEG2.THC.TH_DC_DMM_R_BLF_DLF_OFFSET
                cpinBHFSHF = (cpinRead & VI100.SEG0.CPIN.CALBUS_HF) >> VI100.SEG0.CPIN.CALBUS_HF_OFFSET
                cpinBHSSHS = (cpinRead & VI100.SEG0.CPIN.CALBUS_HS) >> VI100.SEG0.CPIN.CALBUS_HS_OFFSET
                cpinBLSSLS = (cpinRead & VI100.SEG0.CPIN.CALBUS_LS) >> VI100.SEG0.CPIN.CALBUS_LS_OFFSET
                cpinBHGSHG = (cpinRead & VI100.SEG0.CPIN.CALBUS_G) >> VI100.SEG0.CPIN.CALBUS_G_OFFSET
                cpinBLFSLF = (cpinRead & VI100.SEG0.CPIN.CALBUS_LF) >> VI100.SEG0.CPIN.CALBUS_LF_OFFSET
                thctlflag += 1
                
            reg = getRegister()
            reg.setResource(getResource(pin))

            segString = "slot" + str(slot) + "_seg" + str(seg)
            #print "segString: ", segString
            # Get VI100 switch state
            invert = [1, 0]
            if segString not in completedSeg:
                rlyCalRead = reg.read(VIC.RLY_CAL)
                swHF05Ohm   = (rlyCalRead & VIC.RLY_CAL_HF_CAL_GANGING) >> VIC.RLY_CAL_HF_CAL_GANGING_OFFSET
                swHF1Ohm    = (rlyCalRead & VIC.RLY_CAL_HF_CAL_500MA) >> VIC.RLY_CAL_HF_CAL_500MA_OFFSET
                swHF10Ohm   = (rlyCalRead & VIC.RLY_CAL_HF_CAL_50MA) >> VIC.RLY_CAL_HF_CAL_50MA_OFFSET
                swHF100Ohm  = (rlyCalRead & VIC.RLY_CAL_HF_CAL_5MA) >> VIC.RLY_CAL_HF_CAL_5MA_OFFSET
                swHF1KOhm   = (rlyCalRead & VIC.RLY_CAL_HF_CAL_500UA) >> VIC.RLY_CAL_HF_CAL_500UA_OFFSET
                swHF10KOhm  = (rlyCalRead & VIC.RLY_CAL_HF_CAL_50UA) >> VIC.RLY_CAL_HF_CAL_50UA_OFFSET
                swHF100KOhm = (rlyCalRead & VIC.RLY_CAL_HF_CAL_5UA) >> VIC.RLY_CAL_HF_CAL_5UA_OFFSET
                swHF1MOhm   = (rlyCalRead & VIC.RLY_CAL_HF_CAL_500NA) >> VIC.RLY_CAL_HF_CAL_500NA_OFFSET
                swHS05Ohm   = (rlyCalRead & VIC.RLY_CAL_HS_CAL_GANGING) >> VIC.RLY_CAL_HS_CAL_GANGING_OFFSET
                swHS1Ohm    = (rlyCalRead & VIC.RLY_CAL_HS_CAL_500MA) >> VIC.RLY_CAL_HS_CAL_500MA_OFFSET
                swHS10Ohm   = (rlyCalRead & VIC.RLY_CAL_HS_CAL_50MA) >> VIC.RLY_CAL_HS_CAL_50MA_OFFSET
                swHS100Ohm  = (rlyCalRead & VIC.RLY_CAL_HS_CAL_5MA) >> VIC.RLY_CAL_HS_CAL_5MA_OFFSET
                swHS1KOhm   = (rlyCalRead & VIC.RLY_CAL_HS_CAL_500UA) >> VIC.RLY_CAL_HS_CAL_500UA_OFFSET
                swHS10KOhm  = (rlyCalRead & VIC.RLY_CAL_HS_CAL_50UA) >> VIC.RLY_CAL_HS_CAL_50UA_OFFSET
                swHS100KOhm = (rlyCalRead & VIC.RLY_CAL_HS_CAL_5UA) >> VIC.RLY_CAL_HS_CAL_5UA_OFFSET
                swHS1MOhm   = (rlyCalRead & VIC.RLY_CAL_HS_CAL_500NA) >> VIC.RLY_CAL_HS_CAL_500NA_OFFSET

                swCalRead = reg.read(VIC.SW_CAL)
                swHSLSMUX0Cal = (swCalRead & VIC.SW_CAL_HS_LS_MUX_0) >> VIC.SW_CAL_HS_LS_MUX_0_OFFSET
                swHSLSMUX1Cal = (swCalRead & VIC.SW_CAL_HS_LS_MUX_1) >> VIC.SW_CAL_HS_LS_MUX_1_OFFSET
                swHSLSMUX2Cal = (swCalRead & VIC.SW_CAL_HS_LS_MUX_2) >> VIC.SW_CAL_HS_LS_MUX_2_OFFSET
                if Vi100SWITCH.isNewVI100(slot) == False:
                    swLS050Ohm = invert[swHSLSMUX2Cal] & invert[swHSLSMUX1Cal] & invert[swHSLSMUX0Cal]
                    swLS1Ohm = invert[swHSLSMUX2Cal] & invert[swHSLSMUX1Cal] & swHSLSMUX0Cal
                    swLS10Ohm = invert[swHSLSMUX2Cal] & swHSLSMUX1Cal & invert[swHSLSMUX0Cal]
                    swLS100Ohm = invert[swHSLSMUX2Cal] & swHSLSMUX1Cal & swHSLSMUX0Cal
                    swLS1KOhm = swHSLSMUX2Cal & invert[swHSLSMUX1Cal] & invert[swHSLSMUX0Cal]
                    swLS10KOhm = swHSLSMUX2Cal & invert[swHSLSMUX1Cal] & swHSLSMUX0Cal
                    swLS100KOhm = swHSLSMUX2Cal & swHSLSMUX1Cal & invert[swHSLSMUX0Cal]
                    swLS1MOhm = swHSLSMUX2Cal & swHSLSMUX1Cal & swHSLSMUX0Cal
                else:
                    swLS050Ohm = invert[swHSLSMUX0Cal]
                    swLS1Ohm = invert[swHSLSMUX1Cal]
                    swLS10Ohm = invert[swHSLSMUX2Cal]
                    swLS100Ohm = invert[swHSLSMUX2Cal]
                    swLS1KOhm = invert[swHSLSMUX2Cal]
                    swLS10KOhm = invert[swHSLSMUX2Cal]
                    swLS100KOhm = invert[swHSLSMUX2Cal]
                    swLS1MOhm = invert[swHSLSMUX2Cal]
                swHFLFCal = (swCalRead & VIC.SW_CAL_HF_LF_CAL) >> VIC.SW_CAL_HF_LF_CAL_OFFSET
                swHSLSCal = invert[(swCalRead & VIC.SW_CAL_HS_LS_CAL_L) >> VIC.SW_CAL_HS_LS_CAL_L_OFFSET] # Active Low, 0 is closed
                prgCalRead = reg.read(VIC.RAIL_CSR)
                prgCal = (prgCalRead & VIC.RAIL_CSR_RAIL_CAL_EN) >> VIC.RAIL_CSR_RAIL_CAL_EN_OFFSET
                dbgAMuxRead = reg.read(VIC.XADC_CSR)
                dbgAMux = (dbgAMuxRead & VIC.XADC_CSR_DBG_AMUX) >> VIC.XADC_CSR_DBG_AMUX_OFFSET
                dbgAMuxEn = (dbgAMuxRead & VIC.XADC_CSR_DBG_AMUX_EN) >> VIC.XADC_CSR_DBG_AMUX_EN_OFFSET
                completedSeg.append(segString)

                verbose = params['verbose']

                print
                print ("{:4} {:3} {:20} {:10} {:10} {:3}".format("Slot", slot, "Calibration Resource", "", "Segment", seg))
                print
                #print ("{:9} {:11} {:5}".format("",        "TLP179D", "ADG1208"))
                print ("{:>9} {:1} {:17} {:1} {:24} {:1} {:^10} {:1}".format(                                                  "Register", "|", "     RLY_CAL     "  , "|", "         SW_CAL         "          , "|", "CAL_BUS"      , "|"))
                print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:12} {:1} {:^10} {:1} {:^23}".format(                             "Resistor", "|", "   HF   ", "   HS   ", " ", "   LS    ", "|", "   SEG RLY  "   , "|", "CAL BUS"      , "|", "THCtl"))
                print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(   "---------", "|", "--------", "--------", " ", "---------", "|", "---------", "--", "|", "-------", "--", "|", "-------", "--", "|", "-------", "--"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(        "", "|", "HF_Bit14", "HS_Bit30", " ", "MUX_0x2A0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(  "0.5 Ohm", "|", "Cl" if swHF05Ohm else "Op",   "Cl" if swHS05Ohm else "Op",  "|", "Cl" if swLS050Ohm else "Op",  "|", "HF_LF_CAL", "Cl" if swHFLFCal else "Op", "|", "BHS_SHS", "Cl" if cpinBHSSHS else "Op", "|", "BHS_BHF", "Cl" if thctlBHSBHF else "Op", "|", "BHS_DHS", "Cl" if thctlBHSDHS else "Op"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", "HF_Bit12", "HS_Bit28", " ", "MUX_0x2B0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(    "1 Ohm", "|", "Cl" if swHF1Ohm else "Op",    "Cl" if swHS1Ohm else "Op",   "|", "Cl" if swLS1Ohm else "Op",    "|", "---------", "--", "|", "", "", "|", "", "", "|", "BHS_DHF", "Cl" if thctlBHSDHF else "Op"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", "HF_Bit10", "HS_Bit26", " ", "MUX_0x2E0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(   "10 Ohm", "|", "Cl" if swHF10Ohm else "Op",   "Cl" if swHS10Ohm else "Op",  "|", "Cl" if swLS10Ohm else "Op",   "|", "HS_LS_CAL", "Cl" if swHSLSCal else "Op", "|", "-------", "--", "|", "-------", "--", "|", "-------", "--"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", "HF_Bit8", "HS_Bit24", " ", "MUX_0x2F0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(  "100 Ohm", "|", "Cl" if swHF100Ohm else "Op",  "Cl" if swHS100Ohm else "Op", "|", "Cl" if swLS100Ohm else "Op",  "|", "",          "",   "|", "BHF_SHF", "Cl" if cpinBHFSHF else "Op",   "|", "BHF_BLF", "Cl" if thctlBHFBLF else "Op", "|", "BHF_DHF", "Cl" if thctlBHFDHF else "Op"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", "HF_Bit6", "HS_Bit22", " ", "MUX_0x3A0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(   "1K Ohm", "|", "Cl" if swHF1KOhm else "Op",   "Cl" if swHS1KOhm else "Op",  "|", "Cl" if swLS1KOhm else "Op",   "|", "",          "",   "|", "-------", "--", "|", "-------", "--", "|", "-------", "--"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", "HF_Bit4", "HS_Bit20", " ", "MUX_0x3B0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(  "10K Ohm", "|", "Cl" if swHF10KOhm else "Op",  "Cl" if swHS10KOhm else "Op", "|", "Cl" if swLS10KOhm else "Op",  "|", "",          "",   "|", "BLF_SLF", "Cl" if cpinBLFSLF else "Op", "|", "BLS_BLF", "Cl" if thctlBLSBLF else "Op", "|", "BLF_DLF", "Cl" if thctlBLFDLF else "Op"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", "HF_Bit2", "HS_Bit18", " ", "MUX_0x3E0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format( "100K Ohm", "|", "Cl" if swHF100KOhm else "Op", "Cl" if swHS100KOhm else "Op","|", "Cl" if swLS100KOhm else "Op", "|", "",          "",   "|", "", "", "|", "",        "",   "|", "BLS_DLF", "Cl" if thctlBLSDLF else "Op"))
                if (verbose):
                    print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", "HF_Bit0", "HS_Bit16", " ", "MUX_0x3F0", "|", "", "", "|", "", "", "|", "", "", "|", "", ""))
                print ("{:>9} {:1} {:^8} {:^8} {:1} {:^9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(   "1M Ohm", "|", "Cl" if swHF1MOhm else "Op",   "Cl" if swHS1MOhm else "Op",  "|", "Cl" if swLS1MOhm else "Op",   "|", "",          "",   "|", "-------", "",   "|", "-------", "--", "|", "-------", "--"))
                print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", ""                         ,                             "", "|",                            "",                            "|", "",          "",   "|", "BLS_SLS", "Cl" if cpinBLSSLS else "Op", "|", "BLS_GND", "Cl" if thctlBLSGND else "Op", "|", "BLS_DLS", "Cl" if thctlBLSDLS else "Op"))
                print ("{:>9} {:1} {:8} {:8} {:1} {:9} {:1} {:9} {:2} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(            "", "|", ""                         ,                             "", "|",                            "",                            "|", "",          "",   "|", "BHG_SHG", "Cl" if cpinBHGSHG else "Op",   "|", "BLF_GND", "Cl" if thctlBLFGND else "Op", "|", "BHG_DHG", "Cl" if thctlBHGDHG else "Op"))
                print
                print ("{:7} {:1} {:7} {:1} {:^4}".format("Segment", seg, "PRG_CAL", "|", "Cl" if prgCal else "Op"))
                if(seg == 1):
                    analogMux = ["Bank1+", "Bank2+", "Bank3+", "Bank4+", "GND", "GND", "GND", "GND", "Bank1-", "Bank2-", "Bank3-", "Bank4-"]
                else:
                    analogMux = ["Bank5+", "Bank6+", "Bank7+", "Bank8+", "GND", "GND", "GND", "GND", "Bank5-", "Bank6-", "Bank7-", "Bank8-"]
                print ("{:^17} {:1} {:^5}".format("Analog MUX", "|", analogMux[dbgAMux] if dbgAMuxEn else "None"))
                print
                print ("{:4} {:1} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6}".format("",     "|", "HS_LCL", "HS_LS ", "LS_GND", "HS_CLS", "HF_CAL", "HS_CAL", "LS_CAL", " B_HF ", " A_HF ", " B_HS ", " A_HS ", " A_LS "))
                print ("{:4} {:1} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6} {:6}".format("----", "|", "------", "------", "------", "------", "------", "------", "------", "------", "------", "------", "------", "------"))
            for islot, iseg, ichan, ipin in  params.pins.pinContext:
                if (slot == islot) and (seg == iseg):
                    pinString = "slot" + str(islot) + "_" + ipin.name
                    if pinString not in completedPin:
                        #print "pinString:", pinString
                        reg = getRegister()
                        reg.setResource(getResource(ipin))
                        dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE)
                        swHSLCL = (dbgChanSeRead & VIC.DBG_CHAN_SE_HS_LCL) >> VIC.DBG_CHAN_SE_HS_LCL_OFFSET
                        swHSLS  = invert[(dbgChanSeRead & VIC.DBG_CHAN_SE_HS_LS_L) >> VIC.DBG_CHAN_SE_HS_LS_L_OFFSET]
                        swLSGND = invert[(dbgChanSeRead & VIC.DBG_CHAN_SE_LS_GND_L) >> VIC.DBG_CHAN_SE_LS_GND_L_OFFSET]
                        iorlySeRead = reg.read(VIC.IORLY_SE)
                        swHSCLS = invert[(iorlySeRead & VIC.IORLY_SE_HS_CLS_L) >> VIC.IORLY_SE_HS_CLS_L_OFFSET]
                        swHFCAL = (iorlySeRead & VIC.IORLY_SE_HF_CAL) >> VIC.IORLY_SE_HF_CAL_OFFSET
                        swHSCAL = invert[(iorlySeRead & VIC.IORLY_SE_HS_CAL_L) >> VIC.IORLY_SE_HS_CAL_L_OFFSET]
                        swLSCAL = invert[(iorlySeRead & VIC.IORLY_SE_LS_CAL_L) >> VIC.IORLY_SE_LS_CAL_L_OFFSET]                        
                        swBHF   = (iorlySeRead & VIC.IORLY_SE_B_HF) >> VIC.IORLY_SE_B_HF_OFFSET
                        swAHF   = (iorlySeRead & VIC.IORLY_SE_A_HF) >> VIC.IORLY_SE_A_HF_OFFSET
                        swBHS   = invert[(iorlySeRead & VIC.IORLY_SE_B_HS_L) >> VIC.IORLY_SE_B_HS_L_OFFSET]
                        swAHS   = invert[(iorlySeRead & VIC.IORLY_SE_A_HS_L) >> VIC.IORLY_SE_A_HS_L_OFFSET]
                        swALS   = invert[(iorlySeRead & VIC.IORLY_SE_A_LS_L) >> VIC.IORLY_SE_A_LS_L_OFFSET]
                        colorOdd = '\033[91m'
                        colorEnd = '\033[0m'
                        if ((count % 2) == 1):
                            color = colorOdd
                        else:
                            color = colorEnd

                        print ("{:4} {:^1} {:^6} {:^6} {:^6} {:^6} {:^6} {:^6} {:^6} {:^6} {:^6} {:^6} {:^6} {:^6}".format(color+ipin.name,  " |", "Cl" if swHSLCL else "Op", "Cl" if swHSLS else "Op", "Cl" if swLSGND else "Op", "Cl" if swHSCLS else "Op", "Cl" if swHFCAL else "Op", "Cl" if swHSCAL else "Op", "Cl" if swLSCAL else "Op", "Cl" if swBHF else "Op", "Cl" if swAHF else "Op", "Cl" if swBHS else "Op", "Cl" if swAHS else "Op", "Cl" if swALS else "Op")+colorEnd)
                        count += 1                                                                                                                                                                                                                                                                                   
                        completedPin.append(pinString)
        print


    @staticmethod
    def close(params):
        relayBits = params['close']
        relayName=""
        relayName = relayBits.split(',')
        completedPin = []
        completedSlot = []
        completedSeg = []
        count = 0

        for slot, seg, chan, pin in  params.pins.pinContext:
            reg = getRegister()

            cpinReg = getRegister()
            cpinReg.setResource(getCpin(slot))
            cpinRead = cpinReg.read(VI100.SEG0.CPIN.CALBUS)

             # Get THCtl reg and read switch state
            thctlStr = ""
            testerType = Vi100SWITCH.checkTHCTL()
            if (testerType) :
                if (slot < 30):
                    thctlStr = "_Slot30.PHX_THCTL"
                else: # (slot < 62)
                    thctlStr = "_Slot62.PHX_THCTL"
                Vi100SWITCH.setSlots('PHX_THCTL', 'Seg2')
                Vi100SWITCH.findSlots()
                thctlReg, assignInstr = Vi100SWITCH.setInstrument(thctlStr, 'PHX_THCTL', 'Seg2')
            else :
                thctlStr = "_Slot30.PHX_VBP"
                Vi100SWITCH.setSlots('PHX_VBP', 'Seg2')
                Vi100SWITCH.findSlots()
                thctlReg, assignInstr = Vi100SWITCH.setInstrument(thctlStr, 'PHX_VBP', 'Seg2')            

            # Get VIC_STAT for each segment
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in  params.pins.pinContext:
                    if (slot == islot):
                        segString = "slot" + str(islot) + "_" + str(iseg)
                        #print("%s" % segString)
                        if segString not in completedSeg:
                            reg.setResource(getResource(ipin))
                            for i in range(0, len(relayName)):
                                #print(relayName[i])
                                if (relayName[i] == 'HS_Bit30'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_GANGING_WE + VIC.RLY_CAL_HS_CAL_GANGING
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit28'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_500MA_WE + VIC.RLY_CAL_HS_CAL_500MA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit26'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_50MA_WE + VIC.RLY_CAL_HS_CAL_50MA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit24'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_5MA_WE + VIC.RLY_CAL_HS_CAL_5MA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit22'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_500UA_WE + VIC.RLY_CAL_HS_CAL_500UA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit20'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_50UA_WE + VIC.RLY_CAL_HS_CAL_50UA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit18'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_5UA_WE + VIC.RLY_CAL_HS_CAL_5UA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit16'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_500NA_WE + VIC.RLY_CAL_HS_CAL_500NA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit14'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_GANGING_WE + VIC.RLY_CAL_HF_CAL_GANGING
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit12'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_500MA_WE + VIC.RLY_CAL_HF_CAL_500MA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit10'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_50MA_WE + VIC.RLY_CAL_HF_CAL_50MA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit8'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_5MA_WE + VIC.RLY_CAL_HF_CAL_5MA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit6'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_500UA_WE + VIC.RLY_CAL_HF_CAL_500UA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit4'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_50UA_WE + VIC.RLY_CAL_HF_CAL_50UA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit2'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_5UA_WE + VIC.RLY_CAL_HF_CAL_5UA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit0'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_500NA_WE + VIC.RLY_CAL_HF_CAL_500NA
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2A0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_0_WE
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2B0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_1_WE
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2E0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE 
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2F0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE 
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3A0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE 
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3B0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE 
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3E0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE 
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3F0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_LS_CAL'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_CAL_L_WE
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_LF_CAL'):
                                    rlyCalData = VIC.SW_CAL_HF_LF_CAL_WE + VIC.SW_CAL_HF_LF_CAL
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'BHS_BHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BHS_BHF_WE + THCTL.SEG2.THC.TH_DC_GLBL_R_BHS_BHF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BHF_BLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BHF_BLF_WE + THCTL.SEG2.THC.TH_DC_GLBL_R_BHF_BLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLS_BLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_BLF_WE + THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_BLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLS_GND'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_GND_WE + THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_GND
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLF_GND'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLF_GND_WE + THCTL.SEG2.THC.TH_DC_GLBL_R_BLF_GND
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                
                                elif (relayName[i] == 'BHS_DHS'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHS_WE + THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHS
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHS_DHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHF_WE + THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHF_DHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BHF_DHF_WE + THCTL.SEG2.THC.TH_DC_DMM_R_BHF_DHF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLF_DLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BLF_DLF_WE + THCTL.SEG2.THC.TH_DC_DMM_R_BLF_DLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLS_DLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLF_WE + THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLS_DLS'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLS_WE + THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLS
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHG_DHG'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BHG_DHG_WE + THCTL.SEG2.THC.TH_DC_DMM_R_BHG_DHG
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                
                                elif (relayName[i] == 'BHS_SHS'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_HS_WE + VI100.SEG0.CPIN.CALBUS_HS
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHF_SHF'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_HF_WE + VI100.SEG0.CPIN.CALBUS_HF
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLF_SLF'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_LF_WE + VI100.SEG0.CPIN.CALBUS_LF
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLS_SLS'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_LS_WE + VI100.SEG0.CPIN.CALBUS_LS
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHG_SHG'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_HG_WE + VI100.SEG0.CPIN.CALBUS_HG
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                #else:
                                #    print("Not a valid selection")
                                
                        #    vicStatRead = reg.read(VIC.VIC_STAT)
                        #    print ("{:3} {:<1} {:<10} {:^1} {:^7} {:^8} {:^9} {:^7} {:^8} {:^7} {:^11} {:^8} {:^8} {:^12} {:^11} {:^7} {:^7} {:^4}".format("Seg", iseg, hex(vicStatRead), "|", railBsy, pllLock, overPower, ovfUnf, hvauthzd, conBsy, captureBsy, ddrInit, bistErr, tdTransient, convertBsy, tmrBsy, fwrErr, busy))
                            completedSeg.append(segString)

                        if params['close'] != '' :
                            pinString = "slot" + str(slot) + "_" + ipin.name
                            #print("%s" % pinString)
                            if pinString not in completedPin:
                                reg.setResource(getResource(ipin))
                                for i in range(0, len(relayName)):
                                    #print(relayName[i])
                                    if (relayName[i] == 'HS_LCL'):
                                        dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE) & 0x500#register bit 9
                                        dbgChanSeData = VIC.DBG_CHAN_SE_KELVIN_WE + (dbgChanSeRead | VIC.DBG_CHAN_SE_HS_LCL)
                                        reg.write(VIC.DBG_CHAN_SE, dbgChanSeData)
                                    elif (relayName[i] == 'HS_LS'):
                                        dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE) & 0x600#register bit 8
                                        dbgChanSeData = VIC.DBG_CHAN_SE_KELVIN_WE + dbgChanSeRead
                                        reg.write(VIC.DBG_CHAN_SE, dbgChanSeData)
                                    elif (relayName[i] == 'LS_GND'):
                                        dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE) & 0x300#register bit 10
                                        dbgChanSeData = VIC.DBG_CHAN_SE_KELVIN_WE + dbgChanSeRead
                                        reg.write(VIC.DBG_CHAN_SE, dbgChanSeData)
                                    elif (relayName[i] == 'HS_CLS'):
                                        iorlySeData = VIC.IORLY_SE_HS_CLS_L_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'HF_CAL'):
                                        iorlySeData = VIC.IORLY_SE_HF_CAL_WE + VIC.IORLY_SE_HF_CAL
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'HS_CAL'):
                                        iorlySeData = VIC.IORLY_SE_HS_CAL_L_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'LS_CAL'):
                                        iorlySeData = VIC.IORLY_SE_LS_CAL_L_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'B_HF'):
                                        iorlySeData = VIC.IORLY_SE_B_HF_WE + VIC.IORLY_SE_B_HF
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'A_HF'):
                                        iorlySeData = VIC.IORLY_SE_A_HF_WE + VIC.IORLY_SE_A_HF
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'B_HS'):
                                        iorlySeData = VIC.IORLY_SE_B_HS_L_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'A_HS'):
                                        iorlySeData = VIC.IORLY_SE_A_HS_L_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'A_LS'):
                                        iorlySeData = VIC.IORLY_SE_A_LS_L_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                completedPin.append(pinString)
                completedSlot.append(slot)

    @staticmethod
    def open(params):
        relayBits = params['open']
        relayName=""
        relayName = relayBits.split(',')
        completedPin = []
        completedSlot = []
        completedSeg = []
        count = 0

        for slot, seg, chan, pin in  params.pins.pinContext:
            reg = getRegister()

            cpinReg = getRegister()
            cpinReg.setResource(getCpin(slot))
            cpinRead = cpinReg.read(VI100.SEG0.CPIN.CALBUS)

            # Get THCtl reg and read switch state
            thctlStr = ""
            testerType = Vi100SWITCH.checkTHCTL()
            if (testerType) :
                if (slot < 30):
                    thctlStr = "_Slot30.PHX_THCTL"
                else: # (slot < 62)
                    thctlStr = "_Slot62.PHX_THCTL"
                Vi100SWITCH.setSlots('PHX_THCTL', 'Seg2')
                Vi100SWITCH.findSlots()
                thctlReg, assignInstr = Vi100SWITCH.setInstrument(thctlStr, 'PHX_THCTL', 'Seg2')
            else :
                thctlStr = "_Slot30.PHX_VBP"
                Vi100SWITCH.setSlots('PHX_VBP', 'Seg2')
                Vi100SWITCH.findSlots()
                thctlReg, assignInstr = Vi100SWITCH.setInstrument(thctlStr, 'PHX_VBP', 'Seg2') 
            # Get VIC_STAT for each segment
            if slot not in completedSlot:
                for islot, iseg, ichan, ipin in  params.pins.pinContext:
                    if (slot == islot):
                        segString = "slot" + str(islot) + "_" + str(iseg)
                        #print("%s" % segString)
                        if segString not in completedSeg:
                            reg.setResource(getResource(ipin))
                            for i in range(0, len(relayName)):
                                #print(relayName[i])
                                if (relayName[i] == 'HS_Bit30'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_GANGING_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                    print(rlyCalData)
                                elif (relayName[i] == 'HS_Bit28'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_500MA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit26'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_50MA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit24'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_5MA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit22'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_500UA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit20'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_50UA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit18'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_5UA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_Bit16'):
                                    rlyCalData = VIC.RLY_CAL_HS_CAL_500NA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit14'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_GANGING_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit12'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_500MA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit10'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_50MA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit8'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_5MA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit6'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_500UA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit4'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_50UA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit2'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_5UA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_Bit0'):
                                    rlyCalData = VIC.RLY_CAL_HF_CAL_500NA_WE
                                    reg.write(VIC.RLY_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2A0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_0_WE + VIC.SW_CAL_HS_LS_MUX_0
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2B0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_1_WE + VIC.SW_CAL_HS_LS_MUX_1
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2E0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE + VIC.SW_CAL_HS_LS_MUX_2
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x2F0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE + VIC.SW_CAL_HS_LS_MUX_2
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3A0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE + VIC.SW_CAL_HS_LS_MUX_2
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3B0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE + VIC.SW_CAL_HS_LS_MUX_2
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3E0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE + VIC.SW_CAL_HS_LS_MUX_2
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'MUX_0x3F0'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_MUX_2_WE + VIC.SW_CAL_HS_LS_MUX_2
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'HS_LS_CAL'):
                                    rlyCalData = VIC.SW_CAL_HS_LS_CAL_L_WE + VIC.SW_CAL_HS_LS_CAL_L
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'HF_LF_CAL'):
                                    rlyCalData = VIC.SW_CAL_HF_LF_CAL_WE
                                    reg.write(VIC.SW_CAL, rlyCalData)
                                elif (relayName[i] == 'BHS_BHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BHS_BHF_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BHF_BLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BHF_BLF_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLS_BLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_BLF_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLS_GND'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_GND_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLF_GND'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLF_GND_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BHS_DHS'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHS_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHS_DHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHF_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHF_DHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BHF_DHF_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLF_DLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BLF_DLF_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLS_DLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLF_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLS_DLS'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLS_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHG_DHG'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BHG_DHG_WE
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHS_SHS'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_HS_WE
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHF_SHF'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_HF_WE
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLF_SLF'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_LF_WE
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLS_SLS'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_LS_WE
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHG_SHG'):
                                    cpinWrite = VI100.SEG0.CPIN.CALBUS_HG_WE
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(VI100.SEG0.CPIN.CALBUS, cpinWrite)
                                #else:
                                #    print("Not a valid selection")
                            #reg.setResource(getResource(ipin))
                            #vicStatRead = reg.read(VIC.VIC_STAT)
                            #print ("{:3} {:<1} {:<10} {:^1} {:^7} {:^8} {:^9} {:^7} {:^8} {:^7} {:^11} {:^8} {:^8} {:^12} {:^11} {:^7} {:^7} {:^4}".format("Seg", iseg, hex(vicStatRead), "|", railBsy, pllLock, overPower, ovfUnf, hvauthzd, conBsy, captureBsy, ddrInit, bistErr, tdTransient, convertBsy, tmrBsy, fwrErr, busy))
                            completedSeg.append(segString)

                        if params['open'] != '' :
                            pinString = "slot" + str(slot) + "_" + ipin.name
                            #print("%s" % pinString)
                            if pinString not in completedPin:
                                reg.setResource(getResource(ipin))
                                for i in range(0, len(relayName)):
                                    #print(relayName[i])
                                    if (relayName[i] == 'HS_LCL'):
                                        dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE) & 0x500#register bit 9
                                        dbgChanSeData = VIC.DBG_CHAN_SE_KELVIN_WE + dbgChanSeRead 
                                        reg.write(VIC.DBG_CHAN_SE, dbgChanSeData)
                                    elif (relayName[i] == 'HS_LS'):
                                        dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE) & 0x600#register bit 8
                                        dbgChanSeData = VIC.DBG_CHAN_SE_KELVIN_WE + (dbgChanSeRead | VIC.DBG_CHAN_SE_HS_LS_L)
                                        reg.write(VIC.DBG_CHAN_SE, dbgChanSeData)
                                    elif (relayName[i] == 'LS_GND'):
                                        dbgChanSeRead = reg.read(VIC.DBG_CHAN_SE) & 0x300#register bit 10
                                        dbgChanSeData = VIC.DBG_CHAN_SE_KELVIN_WE + (dbgChanSeRead | VIC.DBG_CHAN_SE_LS_GND_L)
                                        reg.write(VIC.DBG_CHAN_SE, dbgChanSeData)
                                    elif(relayName[i] == 'HS_CLS'):
                                        iorlySeData = VIC.IORLY_SE_HS_CLS_L_WE + VIC.IORLY_SE_HS_CLS_L
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif(relayName[i] == 'HF_CAL'):
                                        iorlySeData = VIC.IORLY_SE_HF_CAL_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif(relayName[i] == 'HS_CAL'):
                                        iorlySeData = VIC.IORLY_SE_HS_CAL_L_WE + VIC.IORLY_SE_HS_CAL_L
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'LS_CAL'):
                                        iorlySeData = VIC.IORLY_SE_LS_CAL_L_WE + VIC.IORLY_SE_LS_CAL_L
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'B_HF'):
                                        iorlySeData = VIC.IORLY_SE_B_HF_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'A_HF'):
                                        iorlySeData = VIC.IORLY_SE_A_HF_WE
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'B_HS'):
                                        iorlySeData = VIC.IORLY_SE_B_HS_L_WE + VIC.IORLY_SE_B_HS_L
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'A_HS'):
                                        iorlySeData = VIC.IORLY_SE_A_HS_L_WE + VIC.IORLY_SE_A_HS_L
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                    elif (relayName[i] == 'A_LS'):
                                        iorlySeData = VIC.IORLY_SE_A_LS_L_WE + VIC.IORLY_SE_A_LS_L
                                        reg.write(VIC.IORLY_SE, iorlySeData)
                                completedPin.append(pinString)
                completedSlot.append(slot)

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
                if funcName in Vi100SWITCH.__dict__:
                    print ("%s" %(Vi100SWITCH.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in Vi100SWITCH.__dict__:
                result = Vi100SWITCH.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(Vi100SWITCH.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown switch command: %s" % (funcName))
        if printHelp is True:
            Vi100SWITCH.help(params)


registry['commands']['switch'] = Vi100SWITCH.dispatch, "Displays switch information"
registry['help']['commands']['switch'] = Vi100SWITCH.switch.__doc__

