#!/usr/bin/python3


# Import modules.
import sys, getopt, traceback, os, string, time, re
from stat import *


sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

if (latest_build is not None):
    cust_inhouse_phx = os.path.realpath(latest_build + "/../inhouse/python/PHX")
    if (cust_inhouse_phx is not None):
        if (os.path.exists(cust_inhouse_phx)):
            sys.path.append(cust_inhouse_phx)

ltx_inhouse_phx = os.path.realpath("/ltx/../inhouse/python/PHX")
if (ltx_inhouse_phx is not None):
    if (os.path.exists(ltx_inhouse_phx)):
        sys.path.append(ltx_inhouse_phx)

# connection with CAP server
#processTHCTL = True
#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"

try :
    import InstrGeneric
except :
    #processTHCTL = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print('CAP server is offline. ')

#if processTHCTL :
from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.

import pin_gui

global instrument_name
instrument_name = None 

global seg_name
seg_name = None

global slot_name
slot_name = None 

global slot_num
slot_num = None

pindict={}

global groupName


# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0

__isError = False
__isWarning = False


# For GUI output (back reference to caller GUI application):
tkApp = None

# Delay for loop (in seconds), used in cmdLoop()
loopDelay = 0.1

# read/write commnad register definition format
#           SlotX.InstName.SegX.RegName 
# where:
#           Slotx    - slot number
#           InstName - instrument name
#           Segx     - segment number
#           RegName  - register name
# Example,
#           SLOT7.SDU.SEG1.SDU.CBIT00_OUT


# pass over all available slots and store 
#   slots:
#       for each slot
#           segmenets:
#               for each segment:
#                   registers
#slotIdName = {slotId:[slotName,instrumentName],...} 
#           {slot index : slot name and instrument name,...}

slotIdName = {}
slotNameId = {} 


# if this variable is set "True"
# Read command will output register name and its content 
# to the console
comLineItrfc = False

# Used to control loop from GUI part
# Indicates that we have a loop running in a separate thread
loopRun  = False
# Stop flag (checked by GUI to stop the thread when True)
loopStop = False


########################################################
# create  slot list
def collectSlots():

    sysRes = TesterBus.Resource("AllSystemResources")
    
    slotLst =  sysRes.listSlots()
    
    slItr  = sysRes.getSlotRsrcIter()

    while (slItr.atEnd() == False):
        slotId               = slItr.getSlotId()
        slotName             = slItr.getIterName()        
        instr                = slItr.getInstrument()
        instrName            = instr.getName()
        slotIdName[slotId]   = [slotName,instrName]
        slotNameId[slotName] = slotId        
        next(slItr)

    return slotLst


########################################################
# find bus list of slot
def collectBuses(slot):

    slot = slot.replace(':','.')
    
    busList =[]
    try:
        tBusRes    = TesterBus.Resource(slot)
    except:
        return busList, None
    
    
    resItem    = tBusRes.getFirstRsrcItem()
    instrument = resItem.getInstrument()
    #slotNumber    = instr.getSlotId()
    
    busList = instrument.listRegisterBuss()   
    if (len(busList) == 1 and busList[0] == '0') :
        busList = []
            
    return busList, instrument
  
########################################################
# find resources
def collectResources(slot,bus) :
    
    
    lst = (slot.replace('_','')).split(':')
    
    regBus     = TesterBus.Resource(lst[0])
    slotId     = regBus.getSlotId()
    resItem    = regBus.getFirstRsrcItem()
    instrument = resItem.getInstrument()
    
    segBus            = instrument.getRegisterBus(bus)
    rBusId            = segBus.getId()
    segBusRsrcs       = segBus.getBusResourceGroup() # it is TesterBus.Resource(...)
    
    resNumItem = segBusRsrcs.getNumResourceItems() 
    resName = segBusRsrcs.getName()

    lst = []
    lst.append('GLOBAL')
    if  (resNumItem > 1) : #  Resource based regBus = Multiple Resources
        lst = lst + segBusRsrcs.listIntersectingRsrcs()
    #else:
    #    lst.append('GLOBAL')
        
    #if (resNumItem == 0)     :
    #    lst.append('ZERO')
        
    return lst
    
########################################################
# find bus' resource number 
def segmentResources(slot,bus) :
    
    #print ('segmentResources', slot,bus)
    
    
    lst = (slot.replace('_','')).split(':')
    
    regBus     = TesterBus.Resource(lst[0])
    slotId     = regBus.getSlotId()
    resItem    = regBus.getFirstRsrcItem()
    instrument = resItem.getInstrument()
    
    segBus            = instrument.getRegisterBus(bus)
    rBusId            = segBus.getId()
    segBusRsrcs       = segBus.getBusResourceGroup() # it is TesterBus.Resource(...)
    
    resNumItem = segBusRsrcs.getNumResourceItems() 
    resName = segBusRsrcs.getName()

    return resNumItem, resName
    
########################################################
# find registers of bus
def collectRegisters(slotName, bus):


    lst = (slotName.replace('_','')).split(':')
    
    segResCnt, resName = segmentResources(slotName,bus)
    if (segResCnt > 1):
        segmentReg, instr = regAccess_setResource(lst[0], bus, resName)
    else:
        segmentReg, instr = regAccess_setRegBus(lst[0], bus)
    
    busReg     = instr.getRegisterBus(bus)
   
    rBusId = busReg.getId()
    lstN = segmentReg.listFuncNames()
    lstN.sort()
    lstA = []
    lstA_N = []
    for l in lstN:
        funcAddr = segmentReg.getFuncAddr(l)
        print(l, hex(funcAddr))
        #addrStr = '0x' + hex(funcAddr)
        lstA.append(funcAddr)
        lstA_N.append(hex(funcAddr) + '      ' + l)
        
    return lstN, lstA, lstA_N, segmentReg



########################################################
# sort register list by address and names
def sortRegisters(slotName, bus, res):


    lst = (slotName.replace('_','')).split(':')
    
    if (res != 'GLOBAL') :
        #print ('sortRegisters', lst[0], bus, res)
        segmentReg, instr = regAccess_setResource(lst[0], bus, res)
    else :
        segmentReg, instr = regAccess_setRegBus(lst[0], bus)
        
    busReg     = instr.getRegisterBus(bus)
   
    rBusId = busReg.getId()
    
    lstA = []
    lstN = []
    
    lstN = segmentReg.listFuncNames()
    lstN.sort()
    sortedByName = []
    sortedByAddr = []
    addrName = {}
    for funcName in lstN:
        funcAddr = segmentReg.getFuncAddr(funcName)
        lstA.append(funcAddr)
        hexStr  = hex(funcAddr)
        sizeStr = len(hexStr)
        padChar = ' '*(11 - sizeStr)
        strOut  = hexStr + padChar + funcName
        sortedByName.append(strOut)
        addrName[funcAddr] = funcName
    
    lstA.sort()
    for funcAddr in lstA:
        funcName = addrName[funcAddr]
        hexStr   = hex(funcAddr)
        sizeStr  = len(hexStr)
        padChar  = ' '*(11 - sizeStr)
        strOut   = hexStr + padChar + funcName
        sortedByAddr.append(strOut)
        
    return sortedByName, sortedByAddr


########################################################        
# 
def slotdetials(instr_name,slot_ID,slot_no,seg_n):
        
    #--------------store the slot details localy from GUI========
    global instrument_name, slot_name, slot_num, seg_name

    instrument_name=instr_name
    slot_name=slot_ID
    slot_num=slot_no
    seg_name= seg_n            

    return True


# error list        
errorLst = []

# READ command value
readVal = ''

# command stack - contains r/w commands with their arguments, 
#               segmentReg.setRegisterBus value, and register name.
# READ/WRITE commands use setRegisterBus value  and register name 
#               when they are called from LOOP command.
# commandStack = {number : [argLst] - {command number: its run arguments,...}
commandStack = {}
commandLines = {}


def printError(reason, warn = False):
    """
        printError - output error message
                     
        Input      - string meassge
        
        Return     - none
        
    """
    if warn == True:
        errorLst.append(reason)
    else:
        errorLst.append('ERROR: ' + reason)



def getCommand():
    """
        getCommand - it is a command line interface. It allows to run Peek-Poke panel 
                     without GUI. Input cycle will be broken by input 'e' or 'end' in 
                     'Input command:' prompt.
                     r/w/ dialog starts if entered line does not contain 'LOOP'.
                     Enter 'r' for 'READ' command and
                     'w' for 'WRITE'.
                     
        Input      - none
        
        Return     - none
        
    """
    
    globals()["comLineItrfc"] = False
    
    line       = ''
    savedLine  = ''
    segmentReg = None
    changeSlot = True
    changeSeg  = True
    #changeReg  = True
    slotName   = ''
    instrName  = ''
    segName    = ''
    regName    = ''
    lastLoop   = False
    comFromStack = False

    while line != 'end' and line != 'e' :
        
        print("Command Stack(ID,Command,Value,Register):")
        commandStackLen = len(commandStack)
        if (commandStackLen == 0):
            print("\tStack is empty")
   
        for key, val in list(commandStack.items()) :
            if val[0] == 'WRITE' :
                print('\t', key, val[:3])
            elif val[0] == 'LOOP' :
                print('\t', key, val[:-3], 'repeat count:', val[-3])
            elif val[0] == 'READ' :
                print('\t', key, val[:2])
            else :
                pass
        
        line = input('Input command(e,h,r/rs/rg/rr,w/ws/wg/wr or loop): ').lstrip(' ').rstrip(' ')
        if line == 'end' or line =='e' :
            continue
              
        if (commandStackLen == 0 or lastLoop):
            changeSlot = True
            changeSeg  = True
            #changeReg  = True
        else :
            changeSlot = False
            changeSeg  = False
            #changeReg  = False
                
        line = line.replace(',',' ')
        line = line.replace(':','-')
        line = line.replace('to','-')
        line = line.upper()
        
        if (line.find('RS') != -1 or line.find('WS') != -1) :
            changeSlot = True
            changeSeg  = True
            #changeReg  = True
        if (line.find('RG') != -1 or line.find('WG') != -1) :
            changeSeg = True
            #changeReg = True
        #if (line.find('RR') != -1 or line.find('WR') != -1) :
        #     changeReg = True
                
        if (line.find('H') != -1 ) :
            outHelp()
            continue
                
        if (commandStackLen != 0) :
            if line.isdigit() :
                comNum = int(line)
                if (comNum < commandStackLen) :
                    line = 'LOOP ' + line + ' x1'
                    comFromStack = True
                else :
                    print('Wrong command number')
                    continue
                
        if line.find('LOOP') == -1 :
            lastLoop = False
            
            if (changeSlot) :
                slotName, instrName, slotNum = defineSlot()
                if (slotName == '') :
                    continue
                
            comLine =  slotName + "." + instrName
            print("Slot.Instrument:",comLine)
            
            if (changeSeg) :
                segName = defineSegment(slotName)
                if (segName == '') :
                    continue
            
            comLine += "." + segName
            print("Slot:Instrument.Segment - ", comLine)
                        
            #if (changeReg) :
            regName, regAddr, segmentReg = defineReg(slotName, segName)
            if (regName == None or regAddr == None) :
                continue
                
            
            comLine += "." + regName
            print("Slot.Instrument.Segment.FPGA.Register:", comLine, ' RegAddr:', hex(regAddr))
            
            comLine += ' ' + line
            #print ("comLine: ", comLine)
            
        else :
            comLine = line
            segmentReg = None
            regName = ''
            changeSlot = True
            changeSeg  = True
            #changeReg  = True
            
        
        # input line should contain at least two words
        argLst = comLine.split(' ')
        if len(argLst) < 2 :
            print('Wrong command') 
            continue
        else :        
            if (argLst[1] == "W" or argLst[1] == "WR" or \
                    argLst[1] == "WG" or argLst[1] == "WS"):
                cmd = "WRITE"
            elif (argLst[1] == "R" or argLst[1] == "RR" or \
                    argLst[1] == "RG" or argLst[1] == "RS"):
                cmd = "READ"
            elif argLst[0] == "LOOP" :
                cmd = "LOOP"
            else :
                print('Unknown command')
                continue
            
        # check commands
        str = 'check' + cmd + '(argLst)'
        # check commands transform argLst to retLst.
        # register name is moved to the list end.
        retVal, retLst = eval(str)
        if not retVal:
            for err in errorLst:
                print(err)
            globals()["errorLst"] = []
            continue
        
        # run commands. The commands can work with different segments and registers.
        # For this purpose enetered register name and assigneRes() returned segmentReg  
        # are passed to the calling command
        retLst = retLst + [segmentReg] + [regName]
        str = 'cmd' + cmd + '(retLst)'
        
        retVal = eval(str)
        if not retVal:
            for err in errorLst:
                print(err)
            globals()["errorLst"] = []


##################################################################
            
                        
def defineSlot() :

    for key, val in  list(slotIdName.items()) :
        print("Slot ID:" , key, "SlotName:", val[0], "InstrName:", val[1])

    slotN = input('Input slot ID:').lstrip(' ').rstrip(' ')
    try :
        slotNum = int(slotN)
    except :
        print('Slot wrong number')
        return '','',''
    
    
    slotName = slotIdName[slotNum][0] 
    instrName = slotIdName[slotNum][1]
    
    return slotName, instrName, slotNum

def defineSegment(slotName) :
    
    #slotName = 'Slot' + str(slot)
    segLst,instr = collectBuses(slotName)
    segSize = len(segLst)
    for i in  range(segSize) :
        name = segLst[i]
        print("Segment number:" , i,  "Name:", name)
                
    segN = input('Input segment number:').lstrip(' ').rstrip(' ')
    try :
        segNum = int(segN)
    except :
        print('Segment number should be an integer')
        return '',''
        
    if (segNum < segSize and segNum >= 0) :
        segName = segLst[segNum]
    else :
        print('Segment wrong number')
        return ''

    return segName
    

def defineReg(slotName, segName) :

    regNameLst, regAddrLst, lstA_N, segmentReg = collectRegisters(slotName, segName)

    if len(regNameLst) == 0 :
        print(('No register in the segment ' + segName))
        return None, None, None
    
    isName = input('Name(1) or Addr(0):')
    
    outStr = 'Input register number:'
    regOutLst = None
    tab = 5
    if (isName != '0') :
        regOutLst =  regNameLst
        print("Number          Name")
    else :
        outStr = 'Input register number or hex address(0x****):'
        regOutLst =  regAddrLst
        tab = 10
        print("Number          Address")
    
    print("=======================")
    
    size = len(regOutLst)
    flr = size // tab
    rem = size % tab
    if flr != 0 :
        for flrIx in range(flr) :
            str = flrIx*tab
            end = str + tab
            if (isName != '0') :
                print('%s-%s' %(str,end - 1),regOutLst[str:end])
            else :
                lst = regOutLst[str:end]
                print('%s-%s ' %(str,end - 1), end=' ')
                for l in lst:
                    print(hex(l), end=' ')
                print()
    
    if rem != 0 :
        str = flr*tab
        end = str + rem
        if (isName != '0') :
                print('%s-%s' %(str, end -1),regOutLst[str:])
        else :
            lst = regOutLst[str:]
            print('%s-%s ' %(str,end - 1), end=' ')
            for l in lst:
                print(hex(l), end=' ')
            print()
        
    regN = input(outStr).lstrip(' ').rstrip(' ')
    regName = ''
    regAddr = None
    try :
        regNum = int(regN)
        regName = regNameLst[regNum]
        regAddr = regAddrLst[regNum]
        if (regNum >= size or regNum < 0) :
            print('Segment wrong number')
            return '',None, None
    except :
        regN = regN.upper()
        if ( regN.find('0X') != -1) :
            regN = regN.replace('0X','')
            regNum = 0
            for regAddr in regAddrLst:
                strConv = '%X' % regAddr
                if (strConv == regN) :
                    break
                regNum += 1
                
            if ( regNum < len(regNameLst)) :
                regName = regNameLst[regNum]
                
            else :
                print('Register wrong address')
                regAddr = None
        else :
            print('Register wrong number')
        
    return regName, regAddr, segmentReg
    
    
def outHelp():
    
    print('=====COMMAND INFO=====')
    print("available both uper/low case symbols for input")
    print('\th - help info')
    
    print('FORMAT of WRITE command:')
    print('\tw - this command does not change resource assignment')
    print('\tw val, where val is decimal or hexadecimal numder:')
    print('Example, w 255')
    print('Example, w 0xff')
    
    print('FORMAT of READ command:')
    print('\tr - this command does not change resource assignment')
    print('Example, r')
    
    print('FORMAT of change resource commands:')
    print('\trs/ws - change slot. segment and register should be re-defined.')
    print('Example, rs/ws - change slot, segment and register')
    print('\trg/wg - change segment. register should be re-defined.')
    print('Example, rg/wg - change segment and register. slot is not changed')
    print('\trr/wr - change register. register should be re-defined.')
    print('Example, rr/wr - change register. slot and segment are not changed')
    
    print('FORMAT of LOOP command:')
    print('\tloop command_list xN, where xN is a repeat count, if "N" is "x" then loop is an infinit')
    print('Example, loop 1-3 12 7-11 x7')
    print('\tcommand sequence 1 2 3  12 7 8 9 11 will be executed seven times.')
    print('Example, loop 1-3 12 7-11 xx')
    print('\tcommand sequence 1 2 3  12 7 8 9 11 will be executed infinitely')
    print('===================')            


##################################################################
def getAddrGUI(line, isLoop = False, warn = False) :
    
    lineSplt = line.split(':')
    slot = lineSplt[0]
    lst = line.split(' ')
    slotSeg = lst[0].split('.')
    segment = slotSeg[1]
    newLst = []
    for l in lst :
        if (l != ''):
            newLst.append(l)
    if (len(newLst) < 2) :
        return False
    #print (newLst)
    pos = len(commandStack)
    retVal = True
    strAddr = newLst[1]
    if (len(newLst) == 3) :
        retVal, checkLst, warn = checkADDR(slot, segment, strAddr)
        if (retVal == True) :
            checkLst.append(slot)
            checkLst.append(segment)
            retVal = addrREAD(checkLst, isLoop)
        else :
            return False
    else :
        strVal = newLst[3]
        retVal, checkLst, warn = checkADDR(slot, segment, strAddr)
        if (retVal == True) :
            retVal, regVal = checkWriteVal(strVal)
            if (retVal == True) :
                checkLst.append(slot)
                checkLst.append(segment)
                checkLst.append(regVal)
                retVal = addrWRITE(checkLst, isLoop)
            else:
                return False
        else :
            return False
    
    if (retVal == True and isLoop == False) :
        commandLines[pos] = line
        commandStack[pos] = line
    
    return retVal, warn
    
# check address
def checkADDR(slot, segment, strAddr, warn = False):
        
    resObj     = TesterBus.Resource(slot)
    #instrObj   = resObj.getInstrument()    
    #busReg     = instrObj.getRegisterBus(segment)
    #segmentReg = TesterBus.Register()
    #segmentReg.setRegisterBus(instrObj.getRegisterBus(segment))
    
    resItem, resName = segmentResources(slot, segment)
    
    if (resItem > 1):
        segmentReg, instrObj = regAccess_setResource(slot, segment, resName)
    else:
        segmentReg, instrObj = regAccess_setRegBus(slot, segment)
    
    
    instrName = instrObj.getName()    
    
    addr = 0
    #strAddrPrt = strAddr
    oX = strAddr[:2].upper()
    #print ('hi')
    if (oX == '0X'):
        strAddr = strAddr[2:]
        try:
            addr = int(strAddr,16)
        except:
            printError('Wrong address')
            return False, None
    else :
        try :
            addr = int(strAddr)
        except:
            try:
                addr = int(strAddr,16)
            except:
                printError('Wrong address')
                return False, None
    
    # BigBus register addresses are not mode4 based
    if (segment != 'BigBus') :
        if ( (addr % 4) != 0) :
            printError('Wrong address, must be mode4 based')
            return False, None


    ############################
    # try to find register name
    # and check register address
    regName = ''
    try:
        regName = segmentReg.getFuncName(addr)
    except:
        try:
            # almost all resources have 0 address register
            regName = segmentReg.getFuncName(0)
            #print (regName)
            if (regName != '') :
                regName = 'NoName'
                warn = True
                printError('Warning, reading/writing to new/nonexistent register', warn)
                #return False, None
        except:
            if (segment == 'DmdBus') :
                try:
                    # DmdBus HVVI, VIS16, and MULTIWAVE do not have 0 address register
                    # but have 0x30 address register
                    regName = segmentReg.getFuncName(0x30)
                    if (regName != '') :
                        printError('Wrong address')
                        return False, None
                except:
                    printError('Wrong address')
                    return False, None
            else:
                regName = 'NoName'
    ############################
       
    retLst = [addr, regName, instrName, segmentReg, resObj]
    return True, retLst, warn

#Check write argument
def checkWriteVal(strVal):
    #print (strVal)
    oX = strVal[:2].upper()
    #print (oX)
    if (oX == '0X'):
        strVal = strVal[2:]
        try:
            regVal  = int(strVal,16)
        except:
            printError('Write value is not hex/decimal number')
            return False, None
    else :
        try:
            regVal  = int(strVal)
        except:
            try:
                regVal  = int(strVal,16)
            except:
                printError('Write value is not hex/decimal number')
                return False, None
    
    return True, regVal


def addrREAD(checkLst, isLoop):
        
    #checkLst = [addr, strAddr, regName, instrName, segmentReg, resObj, slot, segment]
    addr       = checkLst[0]
    regName    = checkLst[1]
    instrName  = checkLst[2]
    segmentReg = checkLst[3]
    resObj     = checkLst[4]
    slot       = checkLst[5]
    segment    = checkLst[6]
    
    readVal = segmentReg.read(addr)
    
    if readVal < 0 :
        readVal = 0xffffffff + readVal + 1
    
    if comLineItrfc == True :
        print(regName, '= %#x %#s' %(readVal, readVal))
    
    pos = len(commandStack)
    strOut = slot + ':' + instrName + ':' + segment + ':' + regName + '(addr-' + hex(addr) + ')'
    hexAddrStr = ' 0X'
    if tkApp is not None:        
        if (isLoop == True):
            strOut += ('   r  ' + hex(readVal) + (' %d' %readVal)  )
            tkApp.OutputCommandLineAddr(strOut, pos, isLoop)
        else:
            argLst = ['READ', strOut, resObj , ' ' + hexAddrStr]
            tkApp.OutputCommandLineA('READ', argLst,  pos, isLoop, readVal)
        
    else:
        print("READ", regName, 'value %#x %#s' %(readVal, readVal))
        
    return True
    

def addrWRITE(checkLst, isLoop):
        
    #checkLst = [addr, regName, instrName, segmentReg, resObj, slot, segment, regVal]    
    addr       = checkLst[0]
    regName    = checkLst[1]
    instrName  = checkLst[2]
    segmentReg = checkLst[3]
    resObj     = checkLst[4]
    slot       = checkLst[5]
    segment    = checkLst[6]
    regVal     = checkLst[7]
    
    segmentReg.write(addr, regVal)

    pos = len(commandStack)
    
    strOut = slot + ':' + instrName + ':' + segment + ':' + regName + '(addr-' + hex(addr) + ')'
    if tkApp is not None:        
        if (isLoop == True):
            strOut += ('   w  ' + hex(regVal) + (' %d' %regVal)  )
            tkApp.OutputCommandLineAddr(strOut, pos, isLoop)
        else:
            argLst = ['WRITE', regVal, strOut, resObj , ' ' + regName]
            tkApp.OutputCommandLineA('WRITE', argLst,  pos, isLoop, regVal)
    else :
        print("WRITE in", regName, 'value %#x %#s' %(regBits, regVal))
        
    return True


def getStrGUI(line) :

    """
        getStrGUI  - this function is intended for GUI only. It repeats
                     getCommand() functionality.
                     GUI calls this one and passes user input line.
                     User can input the line by two ways:
                     1. Using dialig windows. In this case slot name, 
                     instrument name etc... are correct. 
                     But because there is possible manual input the 
                     extra checks should be done. 
                     2.Input line manually. In this case GUI passes 
                     a line and the line should be checked. 
                     
        Input      - string line
        
        Return     - True/False. In case "False" GUI outputs "errorList".
        
    """
    globals()["errorLst"] = []
    globals()["loopRun"] = False
    
    line = line.replace(',',' ')
    
    #line = line.replace(':','.')
    line = line.replace('to','-')
        
    lineLst = line.split(' ')
    lineLst = re.split('\s+', line)
    first = lineLst[0]
    #firstLst = first.split('.')
    firstLst = first.split(':')
        
    comArg = ''
    
    # input line should contain at least two words
    size = len(lineLst)
    lst0 = lineLst[0].upper()
    lst1 = lineLst[1].upper()
    if  size < 2 :
        printError('Wrong command')
        return False
    else :
        if lst1 == "W" :
            if size < 3 :
                printError('Write command should have the argument')
                return False
            cmd = "WRITE"
            comArg =  'w ' + lineLst[2]
        elif lst1 == "R" :
            cmd = "READ"
            comArg = 'r '
        elif lst0 == "LOOP" :
            cmd = "LOOP"
        else :
            printError('Unknown command')
            return False
            
    segName = ''
    regName = ''
        
    if lst0 != 'LOOP' : 
        slotName = firstLst[0]
        if ( slotName not in slotNameId) :
            printError('Wrong slot')
            return False
        slotNum = slotNameId[slotName]
        instrName = slotIdName[slotNum][1]
        segName = firstLst[2]

        comLine =  slotName + ":" + instrName
        comLine += ":" + segName
        
        regName = firstLst[3] + '.' + firstLst[4]
       
        comLine += ":" + regName        
        comLine += ' ' + comArg
        
        # GEO 
        #print ('getStrGUI reg:', regName,'res:',firstLst[3])
        #segmentReg, instrObj = regAccess_setRegBus(slotName, segName)
        resName = firstLst[3]
        if ( resName == 'GLOBAL') :
            try :
                segmentReg, instrObj = regAccess_setRegBus(slotName,segName)
            except:
                printError('Wrong input string for GLOBAL')
                return False        
        else :
            try :
                segmentReg, instrObj = regAccess_setResource(slotName,segName, resName)
            except:
                printError('Wrong resource name')
                return False        
        
        ### end of w/r commands
    else :
        comLine = line
        segmentReg = None
        regName = ''
    
    
    argLst = comLine.split(' ')
        
    # check commands
    str = 'check' + cmd + '(argLst)'
    # check commands transform argLst to retLst.
    # register name is moved to the list end.
    retVal, retLst = eval(str)
    if not retVal:
        #for err in errorLst:
        #    print (err)
        return False
    
    # run commands. The commands can work with different segments and registers.
    # For this purpose enetered register name and assigneRes() returned segmentReg  
    # are passed to the calling command
    
    retLst = retLst + [segmentReg] + [regName]
    str = 'cmd' + cmd + '(retLst, False, line)'
    
    try:
        retVal = eval(str)
    except:
        printError('Wrong input string')
        return False
    
    return retVal


def regAccess_setRegBus(slotName,segName) :
    """
        regAccess_setRegBus - set necessary resources for r/w commands
                     
        Input      - slotName, segName
        
        Return     - TesterBus.Register() set
        
    """
    
    resObj     = TesterBus.Resource(slotName)
    instrObj   = resObj.getInstrument()
    busReg     = instrObj.getRegisterBus(segName)
    segmentReg = TesterBus.Register()
    segmentReg.setRegisterBus(busReg)   

    # GEO
    #print ('regAccess_setRegBus', slotName,segName, segmentReg)
        
    return segmentReg, instrObj
    


def regAccess_setResource(slotName,segName, resName) :
    
    # GEO
    #print ('regAccess_setResource',slotName,segName, resName)
    
    resObj     = TesterBus.Resource(slotName)
    instrObj   = resObj.getInstrument()

    registerBus = instrObj.getRegisterBus(segName)
    
    rsrcSel     = TesterBus.Resource(resName)
    
    rsrcSel.logicAnd(registerBus.getBusResourceGroup())
    segmentReg = TesterBus.Register()
    segmentReg.setResource(rsrcSel)
    
    globals()["setResource_segmentReg"] = segmentReg
        
        
    return segmentReg, instrObj



def setpin_gui():

    
    global pin_lst        
    pin  = pin_gui.pinvalue()
    
    i = 0
    pin_lst=[]
    
    k = 0
    for k, j in enumerate(pin): 
        if (pin[i]==1):
            pin_lst.append(i)            
        i=i+1    
        
    selectRsrcGroup()    
        
    return True
   
   
global groupName
groupName =' '
def group_name():

    if (group_name == ' '):
        grp_name= ' '
    else:
        grp_name=groupName

    return     grp_name
   
      
def selectRsrcGroup():

    i = 0            
    
    #print ('selectRsrcGroup', instrument_name)
    #curSlot      = TesterBus.Resource(instrument_name) # get slot
    curSlot      = TesterBus.Resource(slot_name)
    slt          = curSlot.getInstrument()             # get instrument
    segBus       = slt.getRegisterBus(seg_name)        # get segment
    segBusRsrcs  = segBus.getBusResourceGroup()        # get resources for that bus/segment
    segIdRsrc    = segBusRsrcs.listIntersectingRsrcs()
    
    rsrc_namearry = []  #arry for list resource that needs to be assign
    allRsrc       = []
    allRsrc       = segBusRsrcs.listResourceItems()

    j = 0
    evenRsrc = []
    oddRsrc  = []
    while (j < len(allRsrc)): 
        if(j%2 == 0):
            evenRsrc.append(allRsrc[j])
        else:
            oddRsrc.append(allRsrc[j])
        j = j+1    
    
    allch = pin_gui.pinMode()
            
    segIdRscrSize = len(segIdRsrc)
    
    if (allch == 1):
        rsrc_namearry = allRsrc    
    elif(allch == 2):
        rsrc_namearry = evenRsrc
    elif(allch == 3):
        rsrc_namearry = oddRsrc 
    else:
        for i, m  in enumerate(pin_lst):   
            j = pin_lst[i] - 3
            if (j < segIdRscrSize):
                rsrc_namearry.append(segIdRsrc[j])

    groupName = pin_gui.groupname()
    
    rsrc = TesterBus.Resource("NullResourceGroup") 
    rsrc.createResourceGroup(groupName, rsrc_namearry)  #creating resource group
    rsrc = TesterBus.Resource(groupName)
    segBusRsrcs.logicAnd(groupName)
        
    return True

#======================================================================================================
             

def checkWRITE(argLst):
    """
        checkWRITE - checks WRITE command arguments
                     
        Input      - command and its arguments
        
        Return     - True/False, argument list for run WRITE command
        
    """
    retVal = True
    retLst = []
    
    if len(argLst) < 3 :
        printError('Write command has not argument')
        return False, []
        
    str = argLst[2]
    oX = str[:2].upper()
    isHex = False
    if oX == '0X' :
        isHex = True
        str = str[2:]
        
    if isHexDecStr(str) == False :
        printError('Write command argument is not hexadecimal')
        return False, []
    
    if isHex == True :
        try :
            val = int(str,16)
        except:
            printError('Write value is not hex/decimal value')
            return False, []
            
        if val > 0xffffffff :
            printError('Write command argument is > 0xFFFFFFFF')
            return False, []
    else :
        try:
            val = int(str)
        except:
            try :
                val = int(str,16)
            except:
                printError('Write value is not hex/decimal value')
                return False, []
    
    retLst.append('WRITE')
    retLst.append(val)
    retLst.append(argLst[0])
    
    return retVal, retLst


def checkREAD(argLst):
    """
        checkREAD  - transform argument list
                     
        Input      - command and its arguments
        
        Return     - True/False, argument list for run READ command
        
    """

    retVal = True
    retLst = []
    
    retLst.append('READ')
    retLst.append(argLst[0])
    
    return retVal, retLst


def checkLOOP(argLst):
    """
        checkLOOP  - checks argument list and expand multiple assignment 
                     Example,
                        loop 3 4 11-19 x2 will be expand to
                        loop 3 4 11 12 13 14 15 16 17 18 19 x2
                     
        Input      - command and its arguments
        
        Return     - True/False, expanded argument list for run LOOP command
        
    """

    cmdArg = argLst[1:]

    retVal = True
    retLst = []
    
    cmdLst = argLst[1:]
    val = cmdLst[-1].upper()
    
    comCount = 0
    # 'XX' means - infinit cycle
    # comCount value will be used in run LOOP
    if val == 'XX' :
        comCount = -1
    else :
        if val[0] == 'X' :
            val = val[1:]
            try :
                comCount = int(val)
                if comCount == 0 :
                    printError('Loop count should be > 0')
                    return False, []
            except:
                printError('Loop count is wrong ')
                return False, []
        else :
            try :
                int(val)
            except:
                printError('Loop count should start from "X" ')
                return False, []
    
    if comCount != 0 :
        cmdLst = cmdLst[:-1]       
    else :    
        comCount = 1
        
    for cmd in cmdLst :
        cmd.replace(' ','')
        if cmd != '' :
            retLst.append(cmd)
               
    retVal,retLst = expandLOOP(retLst)
 
    for cmd in retLst :
        if cmd not in commandStack :
            printError('Check Command %s is not in the stack' %cmd)
            return False, retLst

    if retVal == False :
        return retVal, []
        
    retLst.append(comCount)
     
    return retVal, retLst 


        
def cmdWRITE(argLst, isLoop = False, cmdstr = None):
    """
        cmdWRITE   - run WRITE command 
                     
        Input      - command and its arguments and isLoop variable.
                     isLoop shows that command called from LOOP command or no.
        
        Return     - True
        
    """

    retVal = True
    pos = len(commandStack)
    if isLoop == False :
        commandStack[pos] = argLst
        if cmdstr is not None:
            commandLines[pos] = cmdstr
        regBits = argLst[1]
    else :
        regBits = argLst[0]
        
    segmentReg = argLst[-2]
    regName = argLst[-1]
    
    segmentReg.write(regName, regBits)

    if tkApp is not None:        
        tkApp.OutputCommandLineA('WRITE', argLst,  pos, isLoop, regBits)
    else :
        print("WRITE in", regName, 'value %#x %#s' %(regBits, regBits))
    
    return retVal


def cmdREAD(argLst, isLoop = False, cmdstr = None):
    """
        cmdREAD    - run READ command 
                     
        Input      - command and its arguments and isLoop variable.
                     isLoop shows that command called from LOOP command or no.
        
        Return     - True
        
    """
    retVal = True
    pos = len(commandStack)
    
    if isLoop == False :
        commandStack[pos] = argLst
        if cmdstr is not None:
            commandLines[pos] = cmdstr
        
    segmentReg = argLst[-2]
    regName = argLst[-1]

    readVal = segmentReg.read(regName)
    
    if readVal < 0 :
        readVal = 0xffffffff + readVal + 1
    
    if comLineItrfc == True :
        print(regName, '= %#x %#s' %(readVal, readVal))
        
    if tkApp is not None:     
        tkApp.OutputCommandLineA('READ', argLst,  pos, isLoop, readVal)
    else:
        print("READ", regName, 'value %#x %#s' %(readVal, readVal))
        
    return retVal

def cmdLOOP(argLst, isLoop = False, cmdstr = None):
    """
        cmdLOOP    - run LOOP command 
                     
        Input      - command and its arguments and isLoop variable.
                     isLoop shows that command called from LOOP command or no.
        
        Return     - True/False
                     False: if stack is empty
                            if command number is not in histoty stack
                            if command return False
                     True:  if not False
        
    """

    retVal = True
    
    isRun = globals()["loopRun"]
    
    if isRun == False :
        isRun = True
    
    size = len(commandStack)
    if size == 0 :
        printError('No command executed before')
        return False
    
    argLst = argLst[:-2]
    # loop command list
    stackLst = argLst[:-1]
    # loop execution count
    loopCnt = argLst[-1]    
        
    if loopCnt == -1 :
        i = -2
    else :
        i = 0

    if tkApp is not None:        
        tkApp.LoopMode(True)
        time.sleep(loopDelay)

    while i < loopCnt:        
        
        # interrupt loop cycle
        isStop  = globals()["loopStop"]
        if isStop == True :
            if tkApp is not None:        
                tkApp.LoopMode(False)        
            return True
            
        if loopCnt != -1 :
            i += 1
        for cmd in stackLst :
            lineFromStack = commandStack[cmd]
            stackLen = len(lineFromStack)
            #print ('LOOP', type(lineFromStack), stackLen, lineFromStack)
            
            isAddr = False
            addrLine = ''
            if (type(lineFromStack) == type(' ') ):
                isAddr = True
            
            if (isAddr == False) :
                command = lineFromStack[0]
                cmdArgLst = lineFromStack[1:] 
                str = 'cmd' + command + '(cmdArgLst,True)'
                retVal = eval(str)
                if retVal == False :
                    printError('Command %s error' %cmd)
                    if tkApp is not None:        
                        tkApp.LoopMode(False)
                    return False
            ##### regular read/write
            else :
                lineLst = lineFromStack.split(' ')
                addrLine = []
                for l in lineLst :
                    if (l != ''):
                        addrLine.append(l)
                 
                 #print ('addr addrLine', addrLine)
                lenAddrLine = len(addrLine)
                if (lenAddrLine == 2) :
                    argLine = addrLine[0] + ' ' + addrLine[1]              
                else :
                    argLine = addrLine[0] + ' ' + addrLine[1]+ ' ' +addrLine[2]
                    
                #print (argLine)
                retVal = getAddrGUI(argLine, True)
            ##### direct address
            
            if tkApp is not None:
                time.sleep(loopDelay)
        
    if isLoop == False :
        retLst = argLst + [None] + ['']
        commandStack[size] = ['LOOP'] + retLst
        
        if cmdstr is not None:
            commandLines[size] = cmdstr
    
    if isRun == True :
        globals()["loopRun"] = False
        
    if tkApp is not None:        
        tkApp.LoopMode(False)    
    
    return retVal            
       


def expandLOOP(argLst) :
    """
        expandLOOP  - checks argument list and expand multiple assignment 
                      Example,
                        loop 3 4 11-19 x2 will be expand to
                        loop 3 4 11 12 13 14 15 16 17 18 19 x2
                      Command number should be a decimal
                     
        Input       - command and its arguments
        
        Return      - True/False, expanded argument list for run LOOP command
        
    """

    retVal = True
    retLst = []
    
    str = '.'.join(argLst)
    str = str.replace('.-.','-')
    str = str.replace('.-','-')
    str = str.replace('-.','-')
    
    slotLst = str.split('.')
    for slot in slotLst :
        triple = slot.split('-')
        size = len(triple)
        if size == 1 :
            try :
                val0 = int(triple[0])
            except :
                printError('Command number should be decimal')
                return False, []
            retLst.append(val0)
        elif size == 2 :
            try :
                val0 = int(triple[0])
            except :
                printError('Command number should be decimal')
                return False, []
            try :
                val1 = int(triple[1])
            except :
                printError('Command number should be decimal')
                return False, []
            
            for i in range(val1 - val0 + 1) :
                retLst.append(val0 + i)    
        else :
            # it is for 1-3-7-9 assign
            # simply add every element ot the list
            for i in range(size) :
                try :
                    vali = int(triple[i])
                except :
                    printError('Command number should be decimal')
                    return False, []
                retLst.append(vali)
    
    return retVal, retLst




def isHexDecStr(str):    
    
    """
        isHexDecStr   - check string
        
        Input         - string
        
        Return        - True/False:
                            hexadecimal digits
                            not hexadecimal digits
    """
    
    if str == "" :
        return False
        
    for c in str :
        if c not in string.hexdigits :
            return False
    return True
    
def handleOptions(argv):
    """Handle command line options.

    Keyword arguments:
        argv -- Array of command line options.
    """

    # Get command line options using 'getopt' object.
    try:
        opts, args = getopt.getopt(
            argv, "hs:g:",
            ["help", "slot=", "segment="])
    except getopt.GetoptError:
        outHelp();
        sys.exit(2);

    # If no command line options specified, print (help message.)
    inputSlot = ""
    inputSegment = ""
    if not opts:
        return inputSlot, inputSegment

    # Process command line options.
    
    for opt, arg in opts:
        if opt in ("-h", "--help"):
            outHelp()
            sys.exit(0)
        elif opt in ("-s", "--slot"):
            inputSlot = arg
        elif opt in ("-g", "--segment"):
            inputSegment = arg

    return inputSlot, inputSegment
    

    
####################

if __name__ == "__main__":
    
    """
        Main entry.
    """
    
    inputSlot, inputSegment = handleOptions(sys.argv[1:])
    if (inputSlot != ''):            
        try:
            slot = int(inputSlot)
        except:
            print('Slot should be integer')
    
    collectSlots()

    
    #if processTHCTL :            
    getCommand()
    
    

