
import InstrGeneric
from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.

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

def setInstrument(thctl, instrName, segName) :

    lst = thctl.split(".")
    slotName = lst[0]
    slotNum = slotNameId[slotName]
    assignReg = assignRes(instrName, slotName, slotNum, segName)
    assignInstr = instrDic[thctl]
    return assignReg, assignInstr
    

def setSlots(instrFind, segFind) :
    res = TesterBus.Resource("AllSystemResources")
    slotLst =  res.listSlots()
    
    slItr  = res.getSlotRsrcIter()

    #i = 0
    altName = ""
    if instrFind == "PHX_THCTL": altName = "PHX_THCTL3"
    while (slItr.atEnd() == False):
        slotId = slItr.getSlotId()
        slotName = slItr.getIterName()
        
        # maybe it will be needed for 'Temp_sense_DC' 
        #slotNumNameId[i] = [slotName,slotId]
        #i += 1
        
        instr = slItr.getInstrument()
        #instrInfo(instr)
        instrName = instr.getName()
        if ( instrName != instrFind and instrName != altName) :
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
#################################################################

def setCpinSlots() :
    res = TesterBus.Resource("AllSystemResources")
    slotLst =  res.listSlots()

    slItr  = res.getSlotRsrcIter()

    while (slItr.atEnd() == False):
        slotId = slItr.getSlotId()
        slotName = slItr.getIterName()

        instr = slItr.getInstrument()

        instrName = instr.getName()
        instrDic[slotName + "." + instrName] = slItr.getInstrument()
        
        for mName in instr.listModules() :
            if mName.startswith("CPI") :
                slotIdName[slotId] = [slotName,instrName]
                slotNameId[slotName] = slotId
                break

        slItr.next()
#################################################################

def setVtmcSlots() :
    res = TesterBus.Resource("AllSystemResources")
    slotLst =  res.listSlots()

    slItr  = res.getSlotRsrcIter()

    while (slItr.atEnd() == False):
        slotId = slItr.getSlotId()
        slotName = slItr.getIterName()

        instr = slItr.getInstrument()

        instrName = instr.getName()
        instrDic[slotName + "." + instrName] = slItr.getInstrument()
        
        for mName in instr.listModules() :
            if mName.startswith("VTM") :
                slotIdName[slotId] = [slotName,instrName]
                slotNameId[slotName] = slotId
                break

        slItr.next()
#################################################################
    

#################################################################
##### assign current THCTL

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
    altName = ""
    if instrName == "PHX_THCTL": altName = "PHX_THCTL3"
    if  name != instrName and name != altName :
        print ("Script error")
        
    resSl = TesterBus.Resource(slotName)        
    
    regBus = instr.getRegisterBus(segName)
    rBusId = regBus.getId()
    rBusName = regBus.getName()
    
    segmentReg = TesterBus.Register()
    busReg    = instr.getRegisterBus(segName)
    segmentReg.setRegisterBus(busReg)   
        
    return segmentReg
    
#################################################################

