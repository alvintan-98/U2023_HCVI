#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from .tbus import *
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

class HCVISWITCH:

    @staticmethod
    def switch(params):
        '''
        Provides display information for HCVI.
        'display' command shows switch control information from HCVI to THCtl.

        HCVI Dumper can use verbose mode to show the resister register bit which controls the relay.
        ex:
            hcvi switch display -slot=7 -all -v

        HCVI relays can be closed and opened by using close or open command.

        hcvi switch -close=[relay name]
            relay name    The relays are shown by the switch display, and the resister relay name needs to use verbose mode.
            ex:
                hcvi switch -close=A_HS,HS_Bit18,MUX_0x2A0,HS_LS_CAL -slot=7 -pin=v3a
                hcvi switch -open=A_HF -slot=7 -pin=v5a
        '''
        HCVISWITCH.help()
        return True
    
    @staticmethod
    def help(params = None):
        print (HCVISWITCH.switch.__doc__)
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            HCVISWITCH._listCommands(verbose)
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
        assignReg = HCVISWITCH.assignRes(instrName, slotName, slotNum, segName)
        assignInstr = instrDic[thctl]
        
        return assignReg, assignInstr
        
    @staticmethod
    def isNewHCVI(slot) :
 
        res = TesterBus.Resource("AllSystemResources")
        slItr  = res.getSlotRsrcIter()
        
        while (slItr.atEnd() == False):
            slotId = slItr.getSlotId()
            if slotId == slot:
                instrName = slItr.getInstrInfo().getInstrId().getName()
                #instrVariation = slItr.getInstrInfo().getInstrId().getVariation() TODO: check if this is needed
                if instrName == 'PHX_HCVI' : 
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
        completedPinDUT = []
        completedPinVerbose =[]
        completedPinVerboseDUT=[]
        completedSlot = []
        testerType = HCVISWITCH.checkTHCTL()
        if (testerType) :
            thctl = TesterBus.Resource("PHX_THCTL")
        else :
            thctl = TesterBus.Resource("PHX_VBP")
        thctl_Instr0 = thctl.getFirstRsrcItem().getInstrument()
        reg = TesterBus.Register()
        count = 0
        countDUT =0
        countVerbose =0
        countVerbose_DUT=0
        thctlflag = 0
        swHFCal   = 0
        swHFCal_1 = 0
        swHFCal_2 = 0
        swHFCal_3 = 0
        swHFCal_4 = 0
        swHFCal_5 = 0
        swHFCal_6 = 0

        swLFCal   = 0
        swLFCal_1 = 0
        swLFCal_2 = 0
        swLFCal_3 = 0
        swLFCal_4 = 0
        swLFCal_5 = 0

        swHF_A   = 0
        swHF_A_1 = 0
        swHF_A_2 = 0
        swHF_A_3 = 0
        swHF_A_4 = 0
        swLF_A   = 0
        swLF_A_1 = 0
        swLF_A_2 = 0
        swLF_A_3 = 0
        swLF_A_4 = 0
        swHF_B   = 0
        swHF_B_1 = 0
        swHF_B_2 = 0
        swHF_B_3 = 0
        swHF_B_4 = 0
        swLF_B   = 0
        swLF_B_1 = 0
        swLF_B_2 = 0
        swLF_B_3 = 0
        swLF_B_4 = 0



        def check_switch_status(*switches):
            """
            Check the status of switches and return a code based on their combined state.
            
            Args:
                *switches: Variable number of boolean values representing switch states
                
            Returns:
                "Cl": If all switches are True (closed/on)
                "Cl*": If some switches are True and some are False (mixed state)
                "Op": If all switches are False (open/off)
                "N/A": If no switches were provided
            """
            # List of all switch statuses
            if not switches:
                return "N/A"
            
            # Count how many are True
            true_count = sum(switches)
            
            # Check conditions
            if true_count == len(switches):
                return "Cl"  # All switches are True
            elif true_count == 0:
                return "Op"  # All switches are False
            else:
                return "Cl*"  # Mixed state - some True, some False
        verbose = params['verbose']

        for slot, seg, chan, pin in  params.pins.pinContext:
            #reg = getRegister()
            #reg.setResource(getResource(pin))

            if (thctlflag == 0):
                cpinReg = getRegister()
                cpinReg.setResource(getCpin(slot))
                cpinRead = cpinReg.read(HCVI.SEG0.CPIN.CALBUS)
    
                # Get THCtl reg and read switch state
                thctlStr = ""
                if (testerType) :
                    if (slot < 30):
                        thctlStr = "_Slot30.PHX_THCTL"
                    else: # (slot < 62)
                        thctlStr = "_Slot62.PHX_THCTL"
                    HCVISWITCH.setSlots('PHX_THCTL', 'Seg2')
                    HCVISWITCH.findSlots()
                    thctlReg, assignInstr = HCVISWITCH.setInstrument(thctlStr, 'PHX_THCTL', 'Seg2')
                else :
                    thctlStr = "_Slot30.PHX_VBP"
                    HCVISWITCH.setSlots('PHX_VBP', 'Seg2')
                    HCVISWITCH.findSlots()
                    thctlReg, assignInstr = HCVISWITCH.setInstrument(thctlStr, 'PHX_VBP', 'Seg2')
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
                cpinBHFSHF = (cpinRead & HCVI.SEG0.CPIN.CALBUS_HF) >> HCVI.SEG0.CPIN.CALBUS_HF_OFFSET
                cpinBHSSHS = (cpinRead & HCVI.SEG0.CPIN.CALBUS_HS) >> HCVI.SEG0.CPIN.CALBUS_HS_OFFSET
                cpinBLSSLS = (cpinRead & HCVI.SEG0.CPIN.CALBUS_LS) >> HCVI.SEG0.CPIN.CALBUS_LS_OFFSET
                cpinBHGSHG = (cpinRead & HCVI.SEG0.CPIN.CALBUS_G) >> HCVI.SEG0.CPIN.CALBUS_G_OFFSET
                cpinBLFSLF = (cpinRead & HCVI.SEG0.CPIN.CALBUS_LF) >> HCVI.SEG0.CPIN.CALBUS_LF_OFFSET
                thctlflag += 1
                
            reg = getRegister()
            reg.setResource(getResource(pin))

            slotString = "slot" + str(slot)
            #print "segString: ", segString
            # Get HCVI switch state
            invert = [1, 0]
            if slotString not in completedSlot:
                rlyHFCalRead = reg.read(HCVIVIC.DBG_CAL_HFLF)
                swHF001Ohm     = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET
                swHF001Ohm_1   = (swHF001Ohm>>0) & 0x1
                swHF001Ohm_2   = (swHF001Ohm>>1) & 0x1
                swHF001Ohm_3   = (swHF001Ohm>>2) & 0x1
                swHF001Ohm_4   = (swHF001Ohm>>3) & 0x1
                swHF01Ohm      = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_5A) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_5A_OFFSET
                swHF1Ohm       = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_500MA) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_500MA_OFFSET
                swHF10Ohm      = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_50MA) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_50MA_OFFSET
                swHF100Ohm     = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_5MA) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_5MA_OFFSET
                swHF1KOhm      = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_500UA) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_500UA_OFFSET
                swHF10KOhm     = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_50UA) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_50UA_OFFSET
                swHF100KOhm    = (rlyHFCalRead & HCVIVIC.DBG_CAL_HFLF_HF_CAL_5UA) >> HCVIVIC.DBG_CAL_HFLF_HF_CAL_5UA_OFFSET

                rlyHSCalRead = reg.read(HCVIVIC.DBG_CAL_HSLS)
                swHS001Ohm  = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_30A) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_30A_OFFSET
                swHS01Ohm   = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_5A) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_5A_OFFSET
                swHS1Ohm    = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_500MA) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_500MA_OFFSET
                swHS10Ohm   = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_50MA) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_50MA_OFFSET
                swHS100Ohm  = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_5MA) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_5MA_OFFSET
                swHS1KOhm   = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_500UA) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_500UA_OFFSET
                swHS10KOhm  = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_50UA) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_50UA_OFFSET
                swHS100KOhm = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_HS_CAL_5UA) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_5UA_OFFSET
                swLS001Ohm  = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_30A) >> HCVIVIC.DBG_CAL_HSLS_LS_CAL_30A_OFFSET
                swLS01Ohm   = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_5A) >> HCVIVIC.DBG_CAL_HSLS_LS_CAL_5A_OFFSET
                swLS1Ohm    = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_500MA) >> HCVIVIC.DBG_CAL_HSLS_LS_CAL_500MA_OFFSET
                swLS10Ohm   = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_50MA) >> HCVIVIC.DBG_CAL_HSLS_LS_CAL_50MA_OFFSET
                # swLS100Ohm  = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_5MA) >> HCVIVIC.DBG_CAL_HSLS_LS_CAL_5MA_OFFSET
                # swLS1KOhm   = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_500UA) >> HCVIVIC.DBG_CAL_HSLS_LS_CAL_500UA_OFFSET
                # swLS10KOhm  = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_50UA) >> HCVIVIC.DBG_CAL_HSLS_LS_CAL_50UA_OFFSET
                # swLS100KOhm = (rlyHSCalRead & HCVIVIC.DBG_CAL_HSLS_LS_CAL_5UA) >> HCVIVIC.DBG_CAL_HSLS_HS_CAL_5UA_OFFSET
                swGnd       = (rlyHSCalRead & HCVIVIC.DBG_CAL_HFLF_GND_CAL) >> HCVIVIC.DBG_CAL_HFLF_GND_CAL_OFFSET # Active Low, 0 is closed
                completedSlot.append(slotString)

                

                

                print
                print ("{:4} {:3} {:20} {:10} {:10} {:3}".format("Slot", slot, "Calibration Resource", "", "Segment", seg))
                print
                #print ("{:9} {:11} {:5}".format("",        "TLP179D", "ADG1208"))
                #print ("{:>9} {:1} {:17} {:1} {:24} {:1} {:^10} {:1}".format(                                                  "Register", "|", "     RLY_CAL     "  , "|", "         SW_CAL         "          , "|", "CAL_BUS"      , "|"))
                print ("{:>10} {:1} {:8} {:8} {:8} {:1} {:^10} {:1} {:^23}".format(                                  "Resistor", "|", "   HF_2  ", "  HF_3  " , "  HF_4  "  , "|", "CAL BUS"      , "|", "THCtl"))
                print ("{:>10} {:1} {:8} {:8} {:9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(   "---------", "|", "--------", "--------" , "---------", "|", "-------", "--", "|", "-------", "--", "|", "-------", "--"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format("0.0167 Ohm","|", "Cl" if swHF001Ohm_2 else "Op",   "Cl" if swHF001Ohm_3 else "Op", "Cl" if swHF001Ohm_4 else "Op", "|", "BHS_SHS", "Cl" if cpinBHSSHS else "Op", "|", "","" ,"|", "BHS_DHS", "Cl" if thctlBHSDHS else "Op"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(    "     ", "|", "  HF_1  " ,"  HS  " , "  LS  ",    "|", "", "", "|", "BHS_BHF", "Cl" if thctlBHSBHF else "Op", "|", "BHS_DHF", "Cl" if thctlBHSDHF else "Op"))
                print ("{:>10} {:1} {:8} {:8} {:9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(   "---------", "|", "--------",   "--------", "--------", "|",  "-------", "--", "|", "-------", "--", "|", "-------", "--"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format("0.0167 Ohm","|", "Cl" if swHF001Ohm_1 else "Op",  "Cl" if swHS001Ohm else "Op", "Cl" if swLS001Ohm else "Op",  "|", "BHF_SHF", "Cl" if cpinBHFSHF else "Op",   "|", "","" ,"|", "BHF_DHF", "Cl" if thctlBHFDHF else "Op"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(  "0.1 Ohm", "|", "Cl" if swHF01Ohm else "Op",   "Cl" if swHS01Ohm else "Op", "Cl" if swLS01Ohm else "Op",  "|", "-------", "--", "|", "BHF_BLF", "Cl" if thctlBHFBLF else "Op", "|", "-------", "--"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(    "1 Ohm", "|", "Cl" if swHF1Ohm else "Op",  "Cl" if swHS1Ohm else "Op", "Cl" if swLS1Ohm else "Op", "|", "BLF_SLF", "Cl" if cpinBLFSLF else "Op", "|", "","", "|", "BLF_DLF", "Cl" if thctlBLFDLF else "Op"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(   "10 Ohm", "|", "Cl" if swHF10Ohm else "Op", "Cl" if swHS10Ohm else "Op", "Cl" if swLS10Ohm else "Op","|", "", "", "|", "BLS_BLF", "Cl" if thctlBLSBLF else "Op",   "|", "BLS_DLF", "Cl" if thctlBLSDLF else "Op"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(  "100 Ohm", "|", "Cl" if swHF100Ohm else "Op", "Cl" if swHS100Ohm else "Op", "-","|",  "-------", "--", "|", "-------", "--", "|", "-------", "--"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(  "1kOhm"  , "|", "Cl" if swHF1KOhm else "Op", "Cl" if swHS1KOhm else "Op", "-", "|", "BLS_SLS", "Cl" if cpinBLSSLS else "Op", "|", "BLS_GND", "Cl" if thctlBLSGND else "Op", "|", "BLS_DLS", "Cl" if thctlBLSDLS else "Op"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1} {:7} {:2} {:1} {:7} {:2} {:1} {:7} {:2}".format(  "10KOhm" , "|", "Cl" if swHF10KOhm else "Op", "Cl" if swHS10KOhm else "Op", "-", "|", "BHG_SHG", "Cl" if cpinBHGSHG else "Op",   "|", "BLF_GND", "Cl" if thctlBLFGND else "Op", "|", "BHG_DHG", "Cl" if thctlBHGDHG else "Op"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} {:1}".format("100KOhm",   "|", "Cl" if swHF100KOhm else "Op", "Cl" if swHS100KOhm else "Op","-", "|"))
                print ("{:>10} {:1} {:^8} {:^8} {:^9} ".format("---------", "|", "--------",   "--------", "--------"))
                print ("{:>10} {:1} {:^8}".format("GND_CAL"  , "|", "Cl" if swGnd else "Op"))
                print

            for islot, iseg, ichan, ipin in  params.pins.pinContext:
                if (slot == islot):
                    pinString = "slot" + str(islot) + "_" + ipin.name
                    if pinString not in completedPin:
                        #print "pinString:", pinString
                        reg = getRegister()
                        reg.setResource(getResource(ipin))
                        rlyLocalHs = reg.read(HCVIVIC.CH_CSR2)# RLY_LOCAL_HS
                        swLocalHS = (rlyLocalHs & HCVIVIC.CH_CSR2_HS_RLY) >> HCVIVIC.CH_CSR2_HS_RLY_OFFSET
                        swLocalLS = (rlyLocalHs & HCVIVIC.CH_CSR2_LLS) >> HCVIVIC.CH_CSR2_LLS_OFFSET

                        rlyHSLS = reg.read(HCVIVIC.DBG_IO_HSLS) # RLY_HS_LS
                        swHSCal   = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HS_CAL) >> HCVIVIC.DBG_IO_HSLS_HS_CAL_OFFSET
                        swHSLS    = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HS_LS) >> HCVIVIC.DBG_IO_HSLS_HS_LS_OFFSET
                        swLSCal   = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_LS_CAL) >> HCVIVIC.DBG_IO_HSLS_LS_CAL_OFFSET
                        swGndComm = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_GND_COMM) >> HCVIVIC.DBG_IO_HSLS_GND_COMM_OFFSET
                        swHHSACal = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HHS_A_CAL) >> HCVIVIC.DBG_IO_HSLS_HHS_A_CAL_OFFSET
                        swHHSBCal = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HHS_B_CAL) >> HCVIVIC.DBG_IO_HSLS_HHS_B_CAL_OFFSET
                        swLHSACal = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_LHS_A_CAL) >> HCVIVIC.DBG_IO_HSLS_LHS_A_CAL_OFFSET
                        swLHSBCal = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_LHS_B_CAL) >> HCVIVIC.DBG_IO_HSLS_LHS_B_CAL_OFFSET

                        rlyHFLHF = reg.read(HCVIVIC.DBG_IO_HFLF) # RLY_HF_LF
                        swHFCal   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_HF_CAL) >> HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET
                        swHFCal_1 = (swHFCal>>0) & 0x1
                        swHFCal_2 = (swHFCal>>1) & 0x1
                        swHFCal_3 = (swHFCal>>2) & 0x1
                        swHFCal_4 = (swHFCal>>3) & 0x1
                        swHFCal_5 = (swHFCal>>4) & 0x1
                        swHFCal_6 = (swHFCal>>5) & 0x1
                        

                        swLFCal   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_LF_CAL) >> HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET
                        swLFCal_1 = (swLFCal>>0) & 0x1
                        swLFCal_2 = (swLFCal>>1) & 0x1
                        swLFCal_3 = (swLFCal>>2) & 0x1
                        swLFCal_4 = (swLFCal>>3) & 0x1
                        swLFCal_5 = (swLFCal>>4) & 0x1
                        swLFCal_6 = (swLFCal>>5) & 0x1

                                            
                        # Call check_switch_status to determine the status of various switch groups
                        HFCalStatus = check_switch_status(swHFCal_1, swHFCal_2, swHFCal_3, swHFCal_4, swHFCal_5, swHFCal_6)
                        LFCalStatus = check_switch_status(swLFCal_1, swLFCal_2, swLFCal_3, swLFCal_4, swLFCal_5, swLFCal_6)
                        

                        colorOdd = '\033[91m'
                        colorEnd = '\033[0m'
                        if ((count % 2) == 1):
                            color = colorOdd
                        else:
                            color = colorEnd
                        if(count ==0):
                            print ("{:4} {:1} {:15}".format("     ", "", "CHANNEL RELAYS"))
                            print ("{:4} {:1} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:10} {:10} {:10} {:10}".format("---",     "|", "LOCAL_HS", "  HS_LS", "LOCAL_LS ", "  HS_CAL", " LS_CAL", "GND_COMM", " HF_CAL", " LF_CAL ", " HHS_A_CAL ", "HHS_B_CAL", "LHS_A_CAL", "LHS_B_CAL"))
                        print ("{:4} {:^1} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^10} {:^10} {:^10} {:^10}".format(color+ipin.name,  " |", "Cl" if swLocalHS else "Op",  "Cl" if swHSLS else "Op","Cl" if swLocalLS else "Op", "Cl" if swHSCal else "Op", "Cl" if swLSCal else "Op", "Cl" if swGndComm else "Op", HFCalStatus, LFCalStatus, "Cl" if swHHSACal else "Op", "Cl" if swHHSBCal else "Op", "Cl" if swLHSACal else "Op", "Cl" if swLHSBCal else "Op")+colorEnd)
                        count += 1                        
                        completedPin.append(pinString)
            
            for islot, iseg, ichan, ipin in params.pins.pinContext:
                if (slot == islot):
                    pinString = "slot" + str(islot) + "_" + ipin.name
                    if pinString not in completedPinVerbose:
                        reg = getRegister()
                        reg.setResource(getResource(ipin))
                        rlyHFLHF = reg.read(HCVIVIC.DBG_IO_HFLF) # RLY_HF_LF
                        swHFCal   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_HF_CAL) >> HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET
                        swHFCal_1 = (swHFCal>>0) & 0x1
                        swHFCal_2 = (swHFCal>>1) & 0x1
                        swHFCal_3 = (swHFCal>>2) & 0x1
                        swHFCal_4 = (swHFCal>>3) & 0x1
                        swHFCal_5 = (swHFCal>>4) & 0x1
                        swHFCal_6 = (swHFCal>>5) & 0x1
                        

                        swLFCal   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_LF_CAL) >> HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET
                        swLFCal_1 = (swLFCal>>0) & 0x1
                        swLFCal_2 = (swLFCal>>1) & 0x1
                        swLFCal_3 = (swLFCal>>2) & 0x1
                        swLFCal_4 = (swLFCal>>3) & 0x1
                        swLFCal_5 = (swLFCal>>4) & 0x1
                        swLFCal_6 = (swLFCal>>5) & 0x1


                        colorOdd = '\033[91m'
                        colorEnd = '\033[0m'
                        if ((countVerbose % 2) == 1):
                            color = colorOdd
                        else:
                            color = colorEnd
                        if (verbose):
                            if(countVerbose== 0):
                                print ("{:4} {:1} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9}".format("---",     "|", "HF_CAL_1", "LF_CAL_1", "HF_CAL_2", "LF_CAL_2", "HF_CAL_3", "LF_CAL_3", "HF_CAL_4", "LF_CAL_4", "HF_CAL_5", " LF_CAL_5", "  HF_CAL_6", "   LF_CAL_6"))
                            print ("{:4} {:^1} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^10} {:^10} {:^10} {:^10}".format(color+ipin.name,  " |", "Cl" if swHFCal_1 else "Op", "Cl" if swLFCal_1 else "Op", "Cl" if swHFCal_2 else "Op", "Cl" if swLFCal_2 else "Op", "Cl" if swHFCal_3 else "Op", "Cl" if swLFCal_3 else "Op", "Cl" if swHFCal_4 else "Op", "Cl" if swLFCal_4 else "Op", "Cl" if swHFCal_5 else "Op", "Cl" if swLFCal_5 else "Op", "Cl" if swHFCal_6 else "Op", "Cl" if swLFCal_6 else "Op")+colorEnd)
                        
                        countVerbose += 1
                        completedPinVerbose.append(pinString)                        
                      
            for islot, iseg, ichan, ipin in  params.pins.pinContext:
                if (slot == islot) :
                    pinString = "slot" + str(islot) + "_" + ipin.name
                    if pinString not in completedPinDUT:

                        reg = getRegister()
                        reg.setResource(getResource(ipin))
                        rlyHSLS = reg.read(HCVIVIC.DBG_IO_HSLS)
                        swHS_A    = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HS_A) >> HCVIVIC.DBG_IO_HSLS_HS_A_OFFSET
                        swHS_B    = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HS_B) >> HCVIVIC.DBG_IO_HSLS_HS_B_OFFSET
                        swLS_A    = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_LS_A) >> HCVIVIC.DBG_IO_HSLS_LS_A_OFFSET
                        swLS_B    = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_LS_B) >> HCVIVIC.DBG_IO_HSLS_LS_B_OFFSET
                        swHHS_A   = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HHS_A) >> HCVIVIC.DBG_IO_HSLS_HHS_A_OFFSET
                        swHHS_B   = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_HHS_B) >> HCVIVIC.DBG_IO_HSLS_HHS_B_OFFSET
                        swLHS_A   = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_LHS_A) >> HCVIVIC.DBG_IO_HSLS_LHS_A_OFFSET
                        swLHS_B   = (rlyHSLS & HCVIVIC.DBG_IO_HSLS_LHS_B) >> HCVIVIC.DBG_IO_HSLS_LHS_B_OFFSET

                        rlyHFLHF = reg.read(HCVIVIC.DBG_IO_HFLF)
                        swHF_A   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_HF_A) >> HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET
                        swHF_A_1 = (swHF_A>>0) & 0x1
                        swHF_A_2 = (swHF_A>>1) & 0x1
                        swHF_A_3 = (swHF_A>>2) & 0x1
                        swHF_A_4 = (swHF_A>>3) & 0x1
                        swLF_A   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_LF_A) >> HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET
                        swLF_A_1 = (swLF_A>>0) & 0x1
                        swLF_A_2 = (swLF_A>>1) & 0x1
                        swLF_A_3 = (swLF_A>>2) & 0x1
                        swLF_A_4 = (swLF_A>>3) & 0x1

                        swHF_B   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_HF_B) >> HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET
                        swHF_B_1 = (swHF_B>>0) & 0x1
                        swHF_B_2 = (swHF_B>>1) & 0x1
                        swHF_B_3 = (swHF_B>>2) & 0x1
                        swHF_B_4 = (swHF_B>>3) & 0x1
                        swLF_B   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_LF_B) >> HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET
                        swLF_B_1 = (swLF_B>>0) & 0x1
                        swLF_B_2 = (swLF_B>>1) & 0x1
                        swLF_B_3 = (swLF_B>>2) & 0x1
                        swLF_B_4 = (swLF_B>>3) & 0x1
                        HFAStatus   = check_switch_status(swHF_A_1, swHF_A_2, swHF_A_3, swHF_A_4)
                        LFAStatus   = check_switch_status(swLF_A_1, swLF_A_2, swLF_A_3, swLF_A_4)
                        HFBStatus   = check_switch_status(swHF_B_1, swHF_B_2, swHF_B_3, swHF_B_4)
                        LFBStatus   = check_switch_status(swLF_B_1, swLF_B_2, swLF_B_3, swLF_B_4)
                        if ((countDUT % 2) == 1):
                            color = colorOdd
                        else:
                            color = colorEnd

                        if(countDUT ==0):
                            print ("{:4} {:1} {:15}".format("     ", "", "DUT RELAYS"))
                            print ("{:4} {:1} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9}".format("---",     "|", "  HF_A", "  HS_A ", " LS_A", "  LF_A", "  HF_B", "  HS_B", "  LS_B", "  LF_B", "  HHS_A", "  LHS_A", "  HHS_B", "  LHS_B"))
                        print ("{:4} {:^1} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9}".format(color+ipin.name,  " |", HFAStatus, "Cl" if swHS_A else "Op", "Cl" if swLS_A else "Op", LFAStatus, HFBStatus, "Cl" if swHS_B else "Op", "Cl" if swLS_B else "Op", LFBStatus, "Cl" if swHHS_A else "Op", "Cl" if swLHS_A else "Op", "Cl" if swHHS_B else "Op", "Cl" if swLHS_B else "Op")+colorEnd) 
                        countDUT += 1                                                                                                                                                                                                                                                                                 
                        completedPinDUT.append(pinString)
           
            for islot, iseg, ichan, ipin in params.pins.pinContext:
                if (slot == islot):
                    pinString = "slot" + str(islot) + "_" + ipin.name
                    if pinString not in completedPinVerboseDUT:
                        reg = getRegister()
                        reg.setResource(getResource(ipin))
                        rlyHFLHF = reg.read(HCVIVIC.DBG_IO_HFLF)
                        swHF_A   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_HF_A) >> HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET
                        swHF_A_1 = (swHF_A>>0) & 0x1
                        swHF_A_2 = (swHF_A>>1) & 0x1
                        swHF_A_3 = (swHF_A>>2) & 0x1
                        swHF_A_4 = (swHF_A>>3) & 0x1
                        swLF_A   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_LF_A) >> HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET
                        swLF_A_1 = (swLF_A>>0) & 0x1
                        swLF_A_2 = (swLF_A>>1) & 0x1
                        swLF_A_3 = (swLF_A>>2) & 0x1
                        swLF_A_4 = (swLF_A>>3) & 0x1

                        swHF_B   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_HF_B) >> HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET
                        swHF_B_1 = (swHF_B>>0) & 0x1
                        swHF_B_2 = (swHF_B>>1) & 0x1
                        swHF_B_3 = (swHF_B>>2) & 0x1
                        swHF_B_4 = (swHF_B>>3) & 0x1
                        swLF_B   = (rlyHFLHF & HCVIVIC.DBG_IO_HFLF_LF_B) >> HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET
                        swLF_B_1 = (swLF_B>>0) & 0x1
                        swLF_B_2 = (swLF_B>>1) & 0x1
                        swLF_B_3 = (swLF_B>>2) & 0x1
                        swLF_B_4 = (swLF_B>>3) & 0x1
                        colorOdd = '\033[91m'
                        colorEnd = '\033[0m'
                        if ((countVerbose_DUT % 2) == 1):
                            color = colorOdd
                        else:
                            color = colorEnd
                        if(verbose):
                            if(countVerbose_DUT == 0):
                                print ("{:4} {:1} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9} {:9}".format("---",     "|", " HF_A_1", " LF_A_1", " HF_B_1", " LF_B_1", " HF_A_2", " LF_A_2", " HF_B_2", " LF_B_2", " HF_A_3", " LF_A_3", " HF_B_3", " LF_B_3", " HF_A_4", " LF_A_4", " HF_B_4", " LF_B_4"))
                            print ("{:4} {:^1} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9} {:^9}".format(color+ipin.name,  " |", "Cl" if swHF_A_1 else "Op", "Cl" if swLF_A_1 else "Op", "Cl" if swHF_B_1 else "Op", "Cl" if swLF_B_1 else "Op", "Cl" if swHF_A_2 else "Op", "Cl" if swLF_A_2 else "Op", "Cl" if swHF_B_2 else "Op", "Cl" if swLF_B_2 else "Op", "Cl" if swHF_A_3 else "Op", "Cl" if swLF_A_3 else "Op", "Cl" if swHF_B_3 else "Op", "Cl" if swLF_B_3 else "Op", "Cl" if swHF_A_4 else "Op", "Cl" if swLF_A_4 else "Op", "Cl" if swHF_B_4 else "Op", "Cl" if swLF_B_4 else "Op")+colorEnd)
                        
                        countVerbose_DUT += 1
                        completedPinVerboseDUT.append(pinString)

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
            cpinRead = cpinReg.read(HCVI.SEG0.CPIN.CALBUS)

             # Get THCtl reg and read switch state
            thctlStr = ""
            testerType = HCVISWITCH.checkTHCTL()
            if (testerType) :
                if (slot < 30):
                    thctlStr = "_Slot30.PHX_THCTL"
                else: # (slot < 62)
                    thctlStr = "_Slot62.PHX_THCTL"
                HCVISWITCH.setSlots('PHX_THCTL', 'Seg2')
                HCVISWITCH.findSlots()
                thctlReg, assignInstr = HCVISWITCH.setInstrument(thctlStr, 'PHX_THCTL', 'Seg2')
            else :
                thctlStr = "_Slot30.PHX_VBP"
                HCVISWITCH.setSlots('PHX_VBP', 'Seg2')
                HCVISWITCH.findSlots()
                thctlReg, assignInstr = HCVISWITCH.setInstrument(thctlStr, 'PHX_VBP', 'Seg2')            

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
                                if (relayName[i] == 'HF_30A'):
                                    rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A
                                    reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_1'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData |= HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE | ((1 << HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET) )
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_2'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData |= HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE | ((1 << HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET+1) )
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_3'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData |= HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE | ((1 << HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET+2) )
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_4'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData |= HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE | ((1 << HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET+3) )
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_5A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_5A_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_5A
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_500MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_500MA_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_500MA
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_50MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_50MA_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_50MA
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_5MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_5MA_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_5MA
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_500UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_500UA_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_500UA
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_50UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_50UA_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_50UA
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_5UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_5UA_WE | HCVIVIC.DBG_CAL_HFLF_HF_CAL_5UA
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HS_30A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_30A_WE | HCVIVIC.DBG_CAL_HSLS_HS_CAL_30A
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_5A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_5A_WE | HCVIVIC.DBG_CAL_HSLS_HS_CAL_5A
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_500MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_500MA_WE | HCVIVIC.DBG_CAL_HSLS_HS_CAL_500MA
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_50MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_50MA_WE | HCVIVIC.DBG_CAL_HSLS_HS_CAL_50MA
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_500UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_500UA_WE | HCVIVIC.DBG_CAL_HSLS_HS_CAL_500UA
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_50UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_50UA_WE | HCVIVIC.DBG_CAL_HSLS_HS_CAL_50UA
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_5UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_5UA_WE | HCVIVIC.DBG_CAL_HSLS_HS_CAL_5UA
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_30A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_30A_WE | HCVIVIC.DBG_CAL_HSLS_LS_CAL_30A
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_5A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_5A_WE | HCVIVIC.DBG_CAL_HSLS_LS_CAL_5A
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_500MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_500MA_WE | HCVIVIC.DBG_CAL_HSLS_LS_CAL_500MA
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_50MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_50MA_WE | HCVIVIC.DBG_CAL_HSLS_LS_CAL_50MA
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'GND_CAL'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_GND_CAL_WE | HCVIVIC.DBG_CAL_HSLS_GND_CAL
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)

                                elif (relayName[i] == 'BHS_BHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BHS_BHF_WE | THCTL.SEG2.THC.TH_DC_GLBL_R_BHS_BHF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BHF_BLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BHF_BLF_WE | THCTL.SEG2.THC.TH_DC_GLBL_R_BHF_BLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLS_BLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_BLF_WE | THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_BLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLS_GND'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_GND_WE | THCTL.SEG2.THC.TH_DC_GLBL_R_BLS_GND
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                elif (relayName[i] == 'BLF_GND'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_GLBL_R_BLF_GND_WE | THCTL.SEG2.THC.TH_DC_GLBL_R_BLF_GND
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_GLBL, thctlWrite)
                                
                                elif (relayName[i] == 'BHS_DHS'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHS_WE | THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHS
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHS_DHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHF_WE | THCTL.SEG2.THC.TH_DC_DMM_O_BHS_DHF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHF_DHF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BHF_DHF_WE | THCTL.SEG2.THC.TH_DC_DMM_R_BHF_DHF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLF_DLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BLF_DLF_WE | THCTL.SEG2.THC.TH_DC_DMM_R_BLF_DLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLS_DLF'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLF_WE | THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLF
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BLS_DLS'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLS_WE | THCTL.SEG2.THC.TH_DC_DMM_O_BLS_DLS
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)
                                elif (relayName[i] == 'BHG_DHG'):
                                    thctlWrite = THCTL.SEG2.THC.TH_DC_DMM_R_BHG_DHG_WE | THCTL.SEG2.THC.TH_DC_DMM_R_BHG_DHG
                                    thctlReg.write(THCTL.SEG2.THC.TH_DC_DMM, thctlWrite)

                                elif (relayName[i] == 'BHS_SHS'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_HS_WE | HCVI.SEG0.CPIN.CALBUS_HS
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHF_SHF'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_HF_WE | HCVI.SEG0.CPIN.CALBUS_HF
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLF_SLF'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_LF_WE | HCVI.SEG0.CPIN.CALBUS_LF
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLS_SLS'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_LS_WE | HCVI.SEG0.CPIN.CALBUS_LS
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHG_SHG'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_G_WE | HCVI.SEG0.CPIN.CALBUS_G
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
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
                                    if (relayName[i] == 'LOCAL_HS'):
                                        rlyHSLSCalData = HCVIVIC.CH_CSR2_HS_RLY_WE | HCVIVIC.CH_CSR2_HS_RLY
                                        reg.write(HCVIVIC.CH_CSR2, rlyHSLSCalData)
                                    elif (relayName[i] == 'LOCAL_LS'):
                                        rlyHSLSCalData = HCVIVIC.CH_CSR2_LLS_WE | HCVIVIC.CH_CSR2_LLS #TODO : change LOCAL_LS to 
                                        reg.write(HCVIVIC.CH_CSR2, rlyHSLSCalData)
                                    
                                    elif (relayName[i] == 'HS_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HS_CAL_WE | HCVIVIC.DBG_IO_HSLS_HS_CAL
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'HS_LS'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HS_LS_WE | HCVIVIC.DBG_IO_HSLS_HS_LS
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'LS_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_LS_CAL_WE | HCVIVIC.DBG_IO_HSLS_LS_CAL
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'GND_COMM'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_GND_COMM_WE | HCVIVIC.DBG_IO_HSLS_GND_COMM
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'HHS_A_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HHS_CAL_WE | HCVIVIC.DBG_IO_HSLS_HHS_A_CAL
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'HHS_B_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HHS_CAL_WE | HCVIVIC.DBG_IO_HSLS_HHS_B_CAL
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'LHS_B_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_LHS_CAL_WE | HCVIVIC.DBG_IO_HSLS_LHS_B_CAL
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'LHS_A_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_LHS_CAL_WE | HCVIVIC.DBG_IO_HSLS_LHS_A_CAL
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)

                                    elif (relayName[i] == 'HF_CAL'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_HF_CAL_WE | HCVIVIC.DBG_IO_HFLF_HF_CAL
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_1'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData |= HCVIVIC.DBG_IO_HFLF_HF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET) )
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_2'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData |= HCVIVIC.DBG_IO_HFLF_HF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+1))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_3'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData |= HCVIVIC.DBG_IO_HFLF_HF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+2))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_4'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData |= HCVIVIC.DBG_IO_HFLF_HF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+3))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_5'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData |= HCVIVIC.DBG_IO_HFLF_HF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+4))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_6'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData |= HCVIVIC.DBG_IO_HFLF_HF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+5))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE | HCVIVIC.DBG_IO_HFLF_LF_CAL
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_1'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_2'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+1))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_3'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+2))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_4'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+3))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_5'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+4))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_6'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+5))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)

                                    elif (relayName[i] == 'HS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HS_A_WE | HCVIVIC.DBG_IO_HSLS_HS_A
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'HS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HS_B_WE | HCVIVIC.DBG_IO_HSLS_HS_B
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LS_A_WE | HCVIVIC.DBG_IO_HSLS_LS_A
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LS_B_WE | HCVIVIC.DBG_IO_HSLS_LS_B
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'HHS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HHS_A_WE | HCVIVIC.DBG_IO_HSLS_HHS_A
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'HHS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HHS_B_WE | HCVIVIC.DBG_IO_HSLS_HHS_B
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LHS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LHS_A_WE | HCVIVIC.DBG_IO_HSLS_LHS_A
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LHS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LHS_B_WE | HCVIVIC.DBG_IO_HSLS_LHS_B
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)

                                    elif (relayName[i] == 'HF_A'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | HCVIVIC.DBG_IO_HFLF_HF_A
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_1'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_2'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET+1))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_3'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET+2))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_4'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET+3))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | HCVIVIC.DBG_IO_HFLF_LF_A
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_1'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_2'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET+1))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_3'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET+2))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_4'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET+3))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | HCVIVIC.DBG_IO_HFLF_HF_B
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_1'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_2'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET+1))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_3'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET+2))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_4'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET+3))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | HCVIVIC.DBG_IO_HFLF_LF_B
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_1'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_2'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET+1))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_3'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET+2))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_4'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE | ((1 << HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET+3))
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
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
            cpinRead = cpinReg.read(HCVI.SEG0.CPIN.CALBUS)

            # Get THCtl reg and read switch state
            thctlStr = ""
            testerType = HCVISWITCH.checkTHCTL()
            if (testerType) :
                if (slot < 30):
                    thctlStr = "_Slot30.PHX_THCTL"
                else: # (slot < 62)
                    thctlStr = "_Slot62.PHX_THCTL"
                HCVISWITCH.setSlots('PHX_THCTL', 'Seg2')
                HCVISWITCH.findSlots()
                thctlReg, assignInstr = HCVISWITCH.setInstrument(thctlStr, 'PHX_THCTL', 'Seg2')
            else :
                thctlStr = "_Slot30.PHX_VBP"
                HCVISWITCH.setSlots('PHX_VBP', 'Seg2')
                HCVISWITCH.findSlots()
                thctlReg, assignInstr = HCVISWITCH.setInstrument(thctlStr, 'PHX_VBP', 'Seg2') 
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
                                if (relayName[i] == 'HF_30A'):
                                    rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE 
                                    reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_1'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData = (rlyCalData|HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE) & (~(1 << HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET) | ~HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A)
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_2'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData = (rlyCalData|HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE) & (~(1 << (HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET+1)) | ~HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A)
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_3'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData = (rlyCalData|HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE) & (~(1 << (HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET+2)) | ~HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A)
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_30A_4'):
                                     rlyCalData = reg.read(HCVIVIC.DBG_CAL_HFLF)
                                     rlyCalData = (rlyCalData|HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_WE) & (~(1 << (HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A_OFFSET+3)) | ~HCVIVIC.DBG_CAL_HFLF_HF_CAL_30A)
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_5A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_5A_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_500MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_500MA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_50MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_50MA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_5MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_5MA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_500UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_500UA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_50UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_50UA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HF_5UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HFLF_HF_CAL_5UA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HFLF, rlyCalData)
                                elif (relayName[i] == 'HS_30A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_30A_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_5A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_5A_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_500MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_500MA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_50MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_50MA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_500UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_500UA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_50UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_50UA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'HS_5UA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_HS_CAL_5UA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_30A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_30A_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_5A'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_5A_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_500MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_500MA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'LS_50MA'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_LS_CAL_50MA_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)
                                elif (relayName[i] == 'GND_CAL'):
                                     rlyCalData = HCVIVIC.DBG_CAL_HSLS_GND_CAL_WE 
                                     reg.write(HCVIVIC.DBG_CAL_HSLS, rlyCalData)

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
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_HS_WE 
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHF_SHF'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_HF_WE 
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLF_SLF'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_LF_WE 
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BLS_SLS'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_LS_WE 
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
                                elif (relayName[i] == 'BHG_SHG'):
                                    cpinWrite = HCVI.SEG0.CPIN.CALBUS_G_WE 
                                    cpinReg.setResource(getCpin(slot))
                                    cpinReg.write(HCVI.SEG0.CPIN.CALBUS, cpinWrite)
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
                                    if (relayName[i] == 'LOCAL_HS'):
                                        rlyHSLSCalData = HCVIVIC.CH_CSR2_HS_RLY_WE 
                                        reg.write(HCVIVIC.CH_CSR2, rlyHSLSCalData)
                                    elif (relayName[i] == 'LOCAL_LS'):
                                        rlyHSLSCalData = HCVIVIC.CH_CSR2_LLS_WE 
                                        reg.write(HCVIVIC.CH_CSR2, rlyHSLSCalData)
                                    
                                    elif (relayName[i] == 'HS_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HS_CAL_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'HS_LS'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HS_LS_WE
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'LS_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_LS_CAL_WE
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'GND_COMM'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_GND_COMM_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'HHS_A_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HHS_CAL_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'HHS_B_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_HHS_CAL_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'LHS_B_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_LHS_CAL_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)
                                    elif (relayName[i] == 'LHS_A_CAL'):
                                        rlyHSLSCalData = HCVIVIC.DBG_IO_HSLS_LHS_CAL_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSCalData)

                                    elif (relayName[i] == 'HF_CAL'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_HF_CAL_WE 
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_1'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_HF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET)) | ~HCVIVIC.DBG_IO_HFLF_HF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_2'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_HF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+1)) | ~HCVIVIC.DBG_IO_HFLF_HF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_3'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_HF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+2)) | ~HCVIVIC.DBG_IO_HFLF_HF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_4'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_HF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+3)) | ~HCVIVIC.DBG_IO_HFLF_HF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_5'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_HF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+4)) | ~HCVIVIC.DBG_IO_HFLF_HF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'HF_CAL_6'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_HF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_CAL_OFFSET+5)) | ~HCVIVIC.DBG_IO_HFLF_HF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL'):
                                        rlyHFLFCalData = HCVIVIC.DBG_IO_HFLF_LF_CAL_WE 
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_1'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_LF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET)) | ~HCVIVIC.DBG_IO_HFLF_LF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_2'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_LF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+1)) | ~HCVIVIC.DBG_IO_HFLF_LF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_3'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_LF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+2)) | ~HCVIVIC.DBG_IO_HFLF_LF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_4'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_LF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+3)) | ~HCVIVIC.DBG_IO_HFLF_LF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_5'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_LF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+4)) | ~HCVIVIC.DBG_IO_HFLF_LF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)
                                    elif (relayName[i] == 'LF_CAL_6'):
                                        rlyHFLFCalData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFCalData = (rlyHFLFCalData | HCVIVIC.DBG_IO_HFLF_LF_CAL_WE) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_CAL_OFFSET+5)) | ~HCVIVIC.DBG_IO_HFLF_LF_CAL)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFCalData)

                                    elif (relayName[i] == 'HS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HS_A_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'HS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HS_B_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LS_A_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LS_B_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'HHS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HHS_A_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'HHS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_HHS_B_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LHS_A'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LHS_A_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)
                                    elif (relayName[i] == 'LHS_B'):
                                        rlyHSLSData = HCVIVIC.DBG_IO_HSLS_LHS_B_WE 
                                        reg.write(HCVIVIC.DBG_IO_HSLS, rlyHSLSData)

                                    elif (relayName[i] == 'HF_A'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE 
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_1'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET) | ~HCVIVIC.DBG_IO_HFLF_HF_A)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_2'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET+1) | ~HCVIVIC.DBG_IO_HFLF_HF_A)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_3'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET+2) | ~HCVIVIC.DBG_IO_HFLF_HF_A)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_A_4'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << HCVIVIC.DBG_IO_HFLF_HF_A_OFFSET+3) | ~HCVIVIC.DBG_IO_HFLF_HF_A)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_A_WE 
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_1'):
                                       rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                       rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET) | ~HCVIVIC.DBG_IO_HFLF_LF_A)
                                       reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_2'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET+1)) | ~HCVIVIC.DBG_IO_HFLF_LF_A)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_3'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET+2)) | ~HCVIVIC.DBG_IO_HFLF_LF_A)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_A_4'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_A_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_A_OFFSET+3)) | ~HCVIVIC.DBG_IO_HFLF_LF_A)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE 
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_1'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET)) | ~HCVIVIC.DBG_IO_HFLF_HF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_2'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET+1)) | ~HCVIVIC.DBG_IO_HFLF_HF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_3'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET+2)) | ~HCVIVIC.DBG_IO_HFLF_HF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'HF_B_4'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_HF_B_OFFSET+3)) | ~HCVIVIC.DBG_IO_HFLF_HF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B'):
                                        rlyHFLFData = HCVIVIC.DBG_IO_HFLF_HFLF_B_WE 
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_1'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET)) | ~HCVIVIC.DBG_IO_HFLF_LF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_2'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET+1)) | ~HCVIVIC.DBG_IO_HFLF_LF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_3'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET+2)) | ~HCVIVIC.DBG_IO_HFLF_LF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)
                                    elif (relayName[i] == 'LF_B_4'):
                                        rlyHFLFData = reg.read(HCVIVIC.DBG_IO_HFLF)
                                        rlyHFLFData = (rlyHFLFData|HCVIVIC.DBG_IO_HFLF_HFLF_B_WE ) & (~(1 << (HCVIVIC.DBG_IO_HFLF_LF_B_OFFSET+3)) | ~HCVIVIC.DBG_IO_HFLF_LF_B)
                                        reg.write(HCVIVIC.DBG_IO_HFLF, rlyHFLFData)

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
                if funcName in HCVISWITCH.__dict__:
                    print ("%s" %(HCVISWITCH.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in HCVISWITCH.__dict__:
                result = HCVISWITCH.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(HCVISWITCH.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown switch command: %s" % (funcName))
        if printHelp is True:
            HCVISWITCH.help(params)


registry['commands']['switch'] = HCVISWITCH.dispatch, "Displays switch information"
registry['help']['commands']['switch'] = HCVISWITCH.switch.__doc__

