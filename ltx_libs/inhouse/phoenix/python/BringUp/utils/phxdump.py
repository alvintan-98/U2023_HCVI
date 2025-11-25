#!/usr/bin/python3


# Import modules.
import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import getopt, traceback, string, time, re
from stat import *
from optparse import OptionParser

# connection with CAP server

import InstrGeneric
from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.


# pass over all available slots and store 
#   slots:
#       for each slot
#           segmenets:
#               for each segment:
#                   registers
#slotIdName = {slotId:[slotName,instrumentName],...} 
#           {slot index : slot name and instrument name,...}
#slotIdSeg = {slotId:[segId,...],...} 
#           {slot index : slot segments,...}
#segIdName = {segId:segName,...}
#          { segment index : segment name,...}
#segIdFuncName = {segId:segFuncList,...}
#          {segment index : segment function list,...}
#segIdFuncAddr = {segId:segAddrList,...}
#          {segment index : segment address list,...}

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
#segNameId = {}
segNameToRun = {} 
beginRsrc ={}
endRsrc ={}

### read register names from the file
def parseReg(input) :

    regLst = []
    for line in input :
        if not line:
            return regLst

        regLst.append(line.strip())
        
    return regLst

### start to store all slot information
def storeSlot(slotStore) :
    res = TesterBus.Resource("AllSystemResources")
    slotLst =  res.listSlots()
    
    slItr  = res.getSlotRsrcIter()

    while (slItr.atEnd() == False):
        slotId = slItr.getSlotId()
        if slotStore != None:
            if slotId != slotStore:
                next(slItr)
                continue
        slotName = slItr.getIterName()
        
        instr = slItr.getInstrument()
        #instrInfo(instr)
        instrName = instr.getName()
        slotIdName[slotId] = [slotName,instrName]
        slotNameId[slotName] = slotId
        resSl = TesterBus.Resource(slotName)                
        busLst = instr.listRegisterBuss()
        
        if len(busLst) > 0 and busLst[0] != '<NULL>' and busLst[0] != '0' :
            segIdLst = []
            for bus in busLst :
                regBus = instr.getRegisterBus(bus)
                rBusId = regBus.getId()
                segIdLst.append(rBusId)
                rBusName = regBus.getName()
                segIdName[rBusId] = bus
                #segNameId[slotName+bus] = rBusId
                
                segmentReg = TesterBus.Register()
                busReg    = instr.getRegisterBus(bus)
                segmentReg.setRegisterBus(busReg)   
                segIdFuncName[rBusId] = segmentReg.listFuncNames()
                #segIdFuncAddr[rBusId] = segmentReg.listFuncAddr()
            
            slotIdSeg[slotId] = segIdLst

        next(slItr)


def getResSlot(instrName, slotNum) :
    """
        getResSlot - get the instrument
                     
        Input      - instrName, slotNum
        
        Return     - slItr.getInstrument()
        
    """

    res = TesterBus.Resource("AllSystemResources")
    slotLst =  res.listSlots()
    slItr  = res.getSlotRsrcIter()

    while (slItr.atEnd() == False):
        slotId = slItr.getSlotId()
        if slotId != slotNum :
            next(slItr)
        else :
            break
   
    instr = slItr.getInstrument()
    
    name = instr.getName()
    if  name != instrName :
        return False
    
    return instr
  
def getSegment(instr, segName) :
    """
        getSegment - return the segment register bus
                     
        Input      - instr, segName
        
        Return     - TesterBus.Register()
        
    """
    
    regBus = instr.getRegisterBus(segName)
    rBusId = regBus.getId()
    rBusName = regBus.getName()
    
    segmentReg = TesterBus.Register()
    busReg    = instr.getRegisterBus(segName)
    segmentReg.setRegisterBus(busReg)   
        
    return segmentReg
              

def regREAD(argLst):
    
    segmentReg = argLst[0]
    regName = argLst[1]
    readVal = segmentReg.read(regName)
    
    if readVal < 0 :
        readVal = 0xffffffff + readVal + 1
            
    return readVal
  
def getRegXdb(instr, segName, regName) :
    """
        getRegXdb - get the registers for this instrument from the XDB
                     
        Input      - instr, segName, regName
        
        Return     - the XDB register list
        
    """
    regBus = instr.getRegisterBus(segName)
    rBusName = regBus.getName()
    
    segmentReg = TesterBus.Register()
    busReg    = instr.getRegisterBus(segName)

    segmentReg.setRegisterBus(busReg)   
    segmentReg._cap.setS("Function", regName)

    regXdb = segmentReg._cap.getArea("Function")

    return regXdb
    
        
def doRsrcRegs(instr, segName, regName, regXdb) :
    """
        doRsrcRegs - read the resourced registers here if the register is a resourced (per instance) register
                     
        Input      - instr, segName, regName, regXdb
        
        Return     - 1 if the register is an instance resource and 0 otherwize 
        
    """
    regBus = instr.getRegisterBus(segName)
    rBusName = regBus.getName()
    
    segmentReg = TesterBus.Register()
    busReg    = instr.getRegisterBus(segName)

    segmentReg.setRegisterBus(busReg)   
    segmentReg._cap.setS("Function", regName)
    
    regRsrcList = regXdb.getIarray("Resource",0,0)
    
    rsrcGrpName = regBus.getBusResourceGroup().getName()
    
    if len(regRsrcList)!=0 :
      argLst = [segmentReg] + [regName]
      
      #resource Groupe name
      #print (" resource Group name %s" %rsrcGrpName + '\n')
      idx=0
      for rsrcId in regRsrcList :
        regRsrcListIdx = regRsrcList[idx]-regRsrcList[0]
        idx+=1
        if ( (beginRsrc > regRsrcListIdx)|(endRsrc < regRsrcListIdx)) :
          continue
        
        idxStr='['+str(regRsrcListIdx)+']'
        rsrcStr = rsrcGrpName+idxStr
        #print (" resource rsrcId = %d" %rsrcId + " rsrcStr = %s" %rsrcStr)
        
        segmentReg.setResource(rsrcStr)
        argLst = [segmentReg] + [regName]
        readVal = regREAD(argLst)

        size = len(regName+'_'+segName +idxStr)
        sp = 40 - size
        hxOut = '0x%0*x' %(8, readVal)
        str1 = '\t\t%s' %regName +' '+segName +idxStr +\
              ' '*sp + hxOut  + \
              ' '*(14-len(hxOut)) +' 0b'+ format (readVal, '032b')
        
        if output == None :
          print(str1)
        else :
          output.write (str1 + '\n')
            
      return 1
        
    return 0


### skipReg - a list of the registers that should be skipped    
def outputReg(output, skipReg, addReg):

    for slotId, slotVal in list(slotIdName.items()) :
        slotName = slotVal[0]
        instrName = slotVal[1]
        slotNum = slotNameId[slotName]
          
        str = 'Slot# %d' %slotId + ' Slot name %s' %slotName +\
         ' Instrument name %s' %instrName
        if output == None :
            print(str)
        else :
            output.write (str + '\n')
            
        instr= getResSlot(instrName, slotNum)
        if  instr == False :
          return

        slotInfo=instr.display(1)
        if output == None :
          print(slotInfo)
        else :
          output.write (slotInfo + '\n')

        if slotId in  list(slotIdSeg.keys()) :
            for segId in slotIdSeg[slotId] :
                str = '\tSegment %s' %segIdName[segId]
                if output == None :
                    print(str)
                else :
                    output.write (str + '\n')

                #if the segment is specified then only do that segment, otherwise do all    
                if segNameToRun != None :
                  if (segIdName[segId] != segNameToRun) :
                    continue
    
                segName = segIdName[segId]
                segmentReg =  getSegment(instr, segName)
                if segmentReg != False :
                    for regName in segIdFuncName[segId] :
                        # If a file is provided with the list of registers then only read those registers
                        if (len(addReg) > 0) :
                          if ((regName in addReg) ==False) :
                            continue
                          
                        # skip register if it is in a skipping list
                        if (regName in skipReg) :
                            #skipReg.remove(regName) #Should not remove a register from the skipped list as it may exist on the second segment
                            continue
                        #temporary until SPR161213 is resolved
                        if (regName != "CPIN.SBUS_LFSRU") :
                            regXdb = getRegXdb(instr, segName, regName)
                            isHydrant = regXdb.getB("Hydrant")
                            if ( isHydrant) :
                              continue
                            
                            isRsrcList = doRsrcRegs(instr, segName, regName, regXdb)
                            
                            if isRsrcList == 0 :
                              argLst = [segmentReg] + [regName]
                              readVal = regREAD(argLst)
                            
                              size = len(regName)
                              sp = 40 - size
                              hxOut = '0x%0*x' %(8, readVal)
                              str = '\t\t%s' %regName + \
                                    ' '*sp + hxOut  + \
                                    ' '*(14-len(hxOut)) +' 0b'+ format (readVal, '032b')
                              
                              if output == None :
                                print(str)
                              else :
                                output.write (str + '\n')
    
    
####################


if __name__ == "__main__":
    
    """
        Main entry.
    """
    
    parser = OptionParser()
    parser.add_option("-f", "--file", dest = "fileName",
                    help = "write report to FILE", metavar = "FILE" )
    parser.add_option("-s", "--slot", dest = "slot",
                    help = "generate report for SLOT", metavar = "SLOT" )
    parser.add_option("-r", "--reg", dest = "reg",
                    help = "skip registers listed in the file", metavar = "REG" )
    parser.add_option("-a", "--regAdd", dest = "regAdd",
                    help = "Read only registers listed in the file", metavar = "REGADD" )
    parser.add_option("-n", "--segName", dest = "segmentName",
                    help = "Only run the selected segment", metavar = "SEGNAME" )
    parser.add_option("-b", "--beginRsr", dest = "beginRsrc",
                    help = "Only run from the begin resource within a segment", metavar = "BEGINRSRC" )
    parser.add_option("-e", "--endRsr", dest = "endRsrc",
                    help = "To the End Resource within a segment", metavar = "ENDRSRC" )
    
    (options,args) = parser.parse_args()     
    slotStr = options.slot
    fileOut = options.fileName
    regFile = options.reg
    regFileAdd = options.regAdd
    segNameToRunStr = options.segmentName
    beginRsrcStr   = options.beginRsrc
    endRsrcStr     = options.endRsrc
    
    if fileOut != None :
        try:
            output = open(fileOut, "w")
        except IOError:
            sys.stderr.write('Open "%s" error.\n' %fileOut)
            sys.exit(1)
    else:
        output = None
        
    if regFile != None :
        try:
            regSkipFile = open(regFile, "r")
        except IOError:
            sys.stderr.write('Open "%s" error.\n' %regFile)
            regSkipFile = None
    else :
        regSkipFile = None
        
    if regFileAdd != None :
        try:
            regAddFile = open(regFileAdd, "r")
        except IOError:
            sys.stderr.write('Open "%s" error.\n' %regFileAdd)
            regAddFile = None
    else :
        regAddFile = None
    
    if slotStr != None :
        try:
            slotId = int(slotStr)
        except:
            sys.stderr.write('Slot is not integer.\n')
            sys.exit(1)
    else :
        slotId = None
        
    if segNameToRunStr != None :
      segNameToRun = segNameToRunStr
    else :
      segNameToRun = None


    if beginRsrcStr != None :
      try:
        beginRsrc = int(beginRsrcStr)
      except:
        sys.stderr.write(' beginRsrc is not integer.\n')
        sys.exit(1)
    else :
      beginRsrc = 0

    if endRsrcStr != None :
      try:
        endRsrc = int(endRsrcStr)
      except:
        sys.stderr.write(' endRsrc is not integer.\n')
        sys.exit(1)
    else :
      endRsrc = 999 #max. Run all

    if (endRsrc!=None) :
      if beginRsrc>endRsrc :
        sys.stderr.write(' beginRsrc is bigger than endRsrc.\n')
        sys.exit(1)
    
    regLst = []
    if (regSkipFile != None) :
        regLst = parseReg(regSkipFile)
        
    regLstAdd = []
    if (regAddFile != None) :
        regLstAdd = parseReg(regAddFile)
    
    storeSlot(slotId)
    if len(slotIdName) == 0 :
        print("Slot %d" %slotId, "is empty")
    else :
        outputReg(output, regLst, regLstAdd)
    
    
    
    
    

