#!/user/tools/Linux/bin/python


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
processTHCTL = True
#__traceFile = "PythonStackCallLog.txt"
__traceFile = "null"

try :
    import InstrGeneric
except :
    processTHCTL = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print ('CAP server is offline. ')

if processTHCTL :
    import THCTL  # import the THCTL registers, ** assure path is in PYTHONPATH
    import SDU
    import CPIN_ONLY
    from InstrGeneric import TesterBus # Make testerBus local for access.
    from TesterBus import CAP # Make Cap local for access.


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
segNameId = {}


# if this variable is set "True"
# Read command will output register name and its content 
#to the console
comLineItrfc = False

# Used to control loop from GUI part
# Indicates that we have a loop running in a separate thread
loopRun  = False
# Stop flag (checked by GUI to stop the thread when True)
loopStop = False

### start to store all slot information
if processTHCTL :
    res = TesterBus.Resource("AllSystemResources")
    slotLst =  res.listSlots()
    
    slItr  = res.getSlotRsrcIter()

    while (slItr.atEnd() == False):
        slotId = slItr.getSlotId()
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
                segNameId[slotName+bus] = rBusId
                
                segmentReg = TesterBus.Register()
                busReg    = instr.getRegisterBus(bus)
                segmentReg.setRegisterBus(busReg)   
                segIdFuncName[rBusId] = segmentReg.listFuncNames()
                #segIdFuncAddr[rBusId] = segmentReg.listFuncAddr()
            
            slotIdSeg[slotId] = segIdLst

        slItr.next()
    
### information about all slots and their segments and registers is stored



# error list        
errorLst = []

# READ command value
readVal = ''

# command stack - contains r/w commands with their arguments, 
#               segmentReg.setRegisterBus value, and register name.
# READ/WRITE commands use setRegisterBus value  and register name 
#               when they are called from LOOP command.
# commandStack = {number : [argLst} - {command number: its run arguments,...}
commandStack = {}
commandLines = {}


def printError(reason):
    """
        printError - output error message
                     
        Input      - string meassge
        
        Return     - none
        
    """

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
    
    globals()["comLineItrfc"] = True
    line = ''
    while line != 'end' and line != 'e' :
        
        print ("Command Stack:")
        for key, val in commandStack.items() :
            if val[0] != 'READ' :
                print ('\t', key, val[:3])
            else :
                print ('\t', key, val[:2])
        
        line = raw_input('Input loop command or any symbol for r/w:').lstrip(' ').rstrip(' ')
        if line == 'end' or line =='e' :
            continue
            
        line = line.replace(',',' ')
        line = line.replace(':','-')
        line = line.replace('to','-')
        line = line.upper()
                
        segName = ''
        regName = ''
        
        if line.find('HELP') != -1 :
            print ('loop command format:')
            print ('\tloop command_list xN, where xN is a repeat count')
            print ('Example, loop 1-3 12 7-11 x7')
            print ('\tcommand sequence 1 2 3  12 7 8 9 11 is executed seven times.')
            print ('Example, loop 1-3 12 7-11 xx')
            print ('\tcommand sequence 1 2 3  12 7 8 9 11 is executed infinitely.')
            print ('write command format:')
            print ('\tw value, where value is decimal or hexadecimal numder:')
            print ('Example, w 255')
            print ('Example, w 0xff')
            print ('read command format:')
            print ('\tr')
            print ('Example, r')
            continue
        
        if line.find('LOOP') == -1 :
            ### start input for w/r/ commands
            for key, val in  slotIdName.items() :
                print ("Slot ID:" , key, "SlotName:", val[0], "InstrName:", val[1])
            slotN = raw_input('Input slot ID:').lstrip(' ').rstrip(' ')
            try :
                slotNum = int(slotN)
            except :
                print ('Slot wrong number')
                continue
            
            if slotNum not in slotIdSeg :
                print ('Slot has not a segment')
                continue
            
            slotName = slotIdName[slotNum][0] 
            instrName = slotIdName[slotNum][1]
            comLine =  slotName + "." + instrName
            print ("Slot.Instrument:",comLine)
            
            segLst = slotIdSeg[slotNum]
            
            for i in  range(len(segLst)) :
                id = segLst[i]
                name = segIdName[id]
                print ("Segment number:" , i, "Id:", id, "Name:", name)
            
            
            segN = raw_input('Input segment number:').lstrip(' ').rstrip(' ')
            try :
                segNum = int(segN)
                segId = segLst[segNum]
            except :
                print ('Segment wrong number')
                continue
            
            segName = segIdName[segId]
            comLine += "." + segName
            print ("Slot.Instrument.Segment:", comLine)
            
            regNameLst = segIdFuncName[segId]
            if len(regNameLst) == 0 :
                print ('Segment has not a register')
                continue
            
            size = len(regNameLst)
            tab = 5
            flr = size // tab
            rem = size % tab
            if flr != 0 :
                for flrIx in range(flr) :
                    str = flrIx*tab
                    end = str + tab
                    print ('%s-%s' %(str,end - 1),regNameLst[str:end])
            
            if rem != 0 :
                str = flr*tab
                end = str + rem
                print ('%s-%s' %(str, end -1),regNameLst[str:])
            
            regN = raw_input('Input register number:').lstrip(' ').rstrip(' ')
            try :
                regNum = int(regN)
                regName = regNameLst[regNum]
            except :
                print ('Register wrong number')
                continue
            
            comLine += "." + regName
            print ("Slot.Instrument.Segment.FPGA.Register:", comLine)
            
            line = raw_input('Input command(w/r):').lstrip(' ').rstrip(' ')
            line = line.upper()
            comLine += ' ' + line
            
            segmentReg = assignRes(instrName, slotName, slotNum, segName)
            ### end input for w/r/ commands
        else :
            comLine = line
            segmentReg = None
            regName = ''
        
        # input line should contain at least two words
        argLst = comLine.split(' ')
        if len(argLst) < 2 :
            print ('Wrong command')
            continue
        else :
            if argLst[1] == "W" :
                cmd = "WRITE"
            elif argLst[1] == "R" :
                cmd = "READ"
            elif argLst[0] == "LOOP" :
                cmd = "LOOP"
            else :
                print ('Unknown command')
                continue
            
        # check commands
        str = 'check' + cmd + '(argLst)'
        # check commands transform argLst to retLst.
        # register name is moved to the list end.
        retVal, retLst = eval(str)
        if not retVal:
            for err in errorLst:
                print (err)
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
                print (err)
            globals()["errorLst"] = []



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
    line = line.replace(':','-')
    line = line.replace('to','-')
    #line = line.upper()
        
    lineLst = line.split(' ')
    lineLst = re.split('\s+', line)
    first = lineLst[0]
    firstLst = first.split('.')
    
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
                printError('Write command has not the argument')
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
        
        # instrument name = firstLst[1]
        # segment name = firstLst[2]
        # register name = firstLst[3] + '.' + firstLst[4]
        
        if slotName not in slotNameId :
            printError('Wrong slot name')
            return False
            
        slotNum = slotNameId[slotName]
        instrName = slotIdName[slotNum][1]
        if instrName != firstLst[1] :
            printError('Wrong instrument name')
            return False
        
        if slotNum not in slotIdSeg :
            printError('Slot has not a segment')
            return False
        
        comLine =  slotName + "." + instrName
        
        segLst = slotIdSeg[slotNum]        
        segName = firstLst[2]
        slotPlusSeg = slotName+segName
        if slotPlusSeg not in segNameId :
            printError('Wrong segment name')
            return False
            
        segId = segNameId[slotPlusSeg]
        comLine += "." + segName
        
        regNameLst = segIdFuncName[segId]
        if len(regNameLst) == 0 :
            printError('Segment has not a register')
            return False
                    
        regName = firstLst[3] + '.' + firstLst[4]
        if regNameLst.count(regName)== 0 :
            printError('Wrong register name')
            return False
       
        comLine += "." + regName        
        comLine += ' ' + comArg
        
        segmentReg = assignRes(instrName, slotName, slotNum, segName)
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
    retVal = eval(str)
    
    return retVal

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
        val = int(str,16)
        if val > 0xffffffff :
            printError('Write command argument is > 0xFFFFFFFF')
            return False, []
    else :
        val = int(str)
    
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
    #print ('cmdWRITE:\n\t', argLst)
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

    
    return retVal


def cmdREAD(argLst, isLoop = False, cmdstr = None):
    """
        cmdREAD    - run READ command 
                     
        Input      - command and its arguments and isLoop variable.
                     isLoop shows that command called from LOOP command or no.
        
        Return     - True
        
    """
    retVal = True
    print ('cmdREAD:\n\t', argLst)
    pos = len(commandStack)
    
    if isLoop == False :
        commandStack[pos] = argLst
        if cmdstr is not None:
            commandLines[pos] = cmdstr
        
    segmentReg = argLst[-2]
    regName = argLst[-1]

    readVal = segmentReg.read(regName)
    
    if readVal < 0 :
        readVal = 0xffffffffL + readVal + 1
    
#    if comLineItrfc == True :
    print (regName, '= %#x %#s' %(readVal, readVal))
    
    if tkApp is not None:        
        tkApp.OutputCommandLineA('READ', argLst,  pos, isLoop, readVal)
        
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
    #print ("cmdLOOP:\t", argLst)
    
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
            command = lineFromStack[0]

            cmdArgLst = lineFromStack[1:] 
            str = 'cmd' + command + '(cmdArgLst,True)'
            retVal = eval(str)
            if retVal == False :
                printError('Command %s error' %cmd)
                if tkApp is not None:        
                    tkApp.LoopMode(False)
                return False
            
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
    


    
####################

if __name__ == "__main__":
    
    """
        Main entry.
    """
    
    #if processTHCTL :            
    getCommand()
    
    

