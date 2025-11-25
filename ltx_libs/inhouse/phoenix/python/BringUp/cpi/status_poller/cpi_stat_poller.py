
# Import modules.

import sys, getopt, traceback, os, string, time
#import cpi_stat_pollers1s2
#import cpi_stat_poller_seg0_stpreg
import cpi_stat_poller_pars
from stat import *

sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

__processInstr = True

__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"

global s0
global reg0
global reg
global dmdReg
global seg
global __selectedSegment
global __selectedCpin
global __selectedCpid
global __selectedCpix
global __selectedVtmc

GUImode = False

__userSelectedSlot = 20
__selectedHwSlot = 30
__selectedSegment = 1

try :
    import InstrGeneric
except :
    __processInstr = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print ('CAP server is offline. \'CPI Status Poller\' cannot work.')

if __processInstr :
    import CPIN_ONLY
    import THCTL
    import PHX_XADAPTER
    import PHX_DADAPTER
    from InstrGeneric import TesterBus # Make testerBus local for access.
    from TesterBus import CAP # Make Cap local for access.

# setup Instr
if __processInstr :

    instrRes  = TesterBus.Resource("Slot"+str(__selectedHwSlot))
    instrObj = instrRes.getInstrument()
    reg0    = TesterBus.Register()
    reg     = TesterBus.Register()
    dmdReg  = TesterBus.Register()
    
    s0 = CPIN_ONLY.SEG0.CPIN  # make shortcut to register
    s1 = CPIN_ONLY.SEG1.CPIN  # make shortcut to register
    s2 = CPIN_ONLY.SEG2.CPIN  # make shortcut to register
    ds0 = PHX_DADAPTER.SEG0.CPID
    ds1 = PHX_DADAPTER.SEG1.CPID
    xs0 = PHX_XADAPTER.SEG0.CPIX
    xs1 = PHX_XADAPTER.SEG1.CPIX
   # seg = s1

# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0


__isError = False
__isWarning = False
__isSeg0Error = False


# ----------------------------
#        utility functions
# ----------------------------

def writeReg(val,reg_adr, mask, offset, we = 0):
    if __isSeg0Error:
        return
    read_val = reg.read(reg_adr) & 0xffffffff

    if we == 0:
        new_val = (read_val  &  (~mask)) | (val << offset)
        reg.write(reg_adr,new_val)
      
    else:
        # reset bits of field 'mask' and set bit 'we'
        # set bits in the field 'mask' to new 'val'
        new_val = (read_val  &  (~mask)) | we | (val << offset)
        # new_val =  (we & 0xffffffff) | (val << offset) & 0xffffffff
  
        reg.write(reg_adr, new_val)
        
        reg.write(reg_adr,new_val & (~we)) # reset bit we
      
        read_val = reg.read(reg_adr) & 0xffffffff
      

def readReg(reg_adr, mask, offset = 0):
    if __isSeg0Error:
        return 0
    read_val = reg.read(reg_adr) & 0xffffffff
  
    return ((read_val & mask) >> offset)

#------------------------------------------
# Read functions for Segment 0
#------------------------------------------

def readReg0(reg_adr, mask, offset = 0):

    if __isSeg0Error:
        return 0
    read_val = reg0.read(reg_adr) & 0xffffffff
  
    return ((read_val & mask) >> offset)

#----------------------------------------------------

def hexFS(val):
    '''
        return 'val' as formated hex string  '0xnnnn nnnn'
    '''
    str = format(val,'#010x')
    return str[0:6]+ ' ' + str[6:]

def hexL(val):
    '''
        return 'val' as hex string with removed trailing L indicator
    '''
    str = hex(val)
    #if isinstance(val,long):
    #   str = str[:-1]  # trim trailing L indicator
    return str

def showScreen(scrnId, strN):

    if GUImode:
        return

    if scrnId == 6:
        for i in segLogMemScrn:
            i.debprn()
    else:
        print (segLogScrn[scrnId][strN])
    # TODO call GUI function to refresh

segLogScrn = {
             1:[ ['Alias','Description',['Value'] ],
                 ['[SLOT]', 'Slot',['-','-'] ],
                 ['[SEG]', '(Seg1/Seg 2) 1/2', ['-'] ] ], #Display1 Ends here
             2:[ ['Alias','Description',['Value'] ],
                 ['[ENA]','Enable Status Poller On(1) or Off(0)', ['-'] ],
                 ['[TSZ]','Table Size',['-'] ],
                 ['[RST]','Reset Errors',[''] ] ],
             3:[ ['Alias','Description',['Value'] ],
                 ['[ADDR]','(Auto increment with opcode cmds)',['-'] ] ],
             4:[ ['Alias','Description',[''] ],
                 ['[READ]','tag#(4-bits) register (24-bits)',['','']],
                 ['[XOR]','mask (32-bits)',['']],
                 ['[AND1]','mask (32-bits)',['']],
                 ['[SETBIT]','nz (1-bit) Bit# (6-bits)',['','']] ],
             5:[ ['Description',['Value'] ],
                 ['Error (RD, PO, SEQ)', ['-'] ],
                 ['Current Ptr (0-255)', ['-'] ],
                 ['Busy (1/0)', ['-'] ],
                 ['SEGSTATU TAG',['-'] ],
                 ['SEGSTAT PBITS (0-39)', ['-']] ]

             }

segLogMemScrn = []

logMemDispAddr = 0
logMemDispStartPos = 0
logMemTblSize = 0
MEM_SIZE = 512

errMsg = ''

__slotTxt = segLogScrn[1][1][2]
__memSegTxt = segLogScrn[1][2][2]

__enastatpollerTxt = segLogScrn[2][1][2]
__tableszeTxt = segLogScrn[2][2][2]
__rsterrTxt = segLogScrn[2][3][2]

__addrTxt = segLogScrn[3][1][2]

__errTxt = segLogScrn[5][1][1]
__currentptrTxt = segLogScrn[5][2][1]
__busyTxt = segLogScrn[5][3][1]
__segstatuTxt = segLogScrn[5][4][1]
__segstatpbitsTxt = segLogScrn[5][5][1]

global regAddrNameMap

regAddrNameMap= {}

def refreshDataScreen():
    getSegMemory()
    getenastatpoller()
    gettablesze()      
    getaddr()
    geterr()
    getcurrentptr()
    getbusy()
    getsegstat()
    readLogMemory()
   

def setSlot(slotId):
    """
       Set Slot number
    """
    global __userSelectedSlot, __selectedHwSlot
    __userSelectedSlot = slotId
    if( slotId == 20 ):
        __selectedHwSlot = 30

    elif( slotId == 52 ):
          __selectedHwSlot = 62
          
    else:
        __selectedHwSlot = slotId

    return getSlot()

def getSlot():
    
    # pass over all available segs and store register Addr/Name 
    #               for each segment:
    #                   registers
    #segIdName     = {segId:segName,...}
    #                { segment index : segment name,...}
    #segIdFuncName = {segId:segFuncList,...}
    #                {segment index : segment function list,...}
    #segIdFuncAddr = {segId:segAddrList,...}
    #                {segment index : segment address list,...}
    #
    #segNameId     = {slotName+segName:segId,...}
    #
    ret = True
    global __isSeg0Error,errMsg, regAddrNameMap, __selectedHwSlot
    global reg0, reg
    global __selectedSegment
    global instrRes
    global instrObj
    global __selectedCpin
    global __selectedCpid
    global __selectedCpix
    global __selectedVtmc
    global s1
    global s2
    global xs1
    global ds1
    global seg
    
    instrRsrc = TesterBus.Resource("AllSystemResources")
    slotLst = instrRsrc.listSlots()
    slotName = 'Slot' + str(int(__selectedHwSlot))
    segIdName = {}
    segIdFuncName = {}
    segIdFuncAddr = {}
    segNameId = {}
    slotIdSeg = {}
    if slotName in slotLst :
        instrRsrc = TesterBus.Resource(slotName)
        instrObj = instrRsrc.getInstrument()
        busLst =   instrObj.listRegisterBuss()
        reg0    = TesterBus.Register()
        
        __selectedCpid = 0
        __selectedCpix = 0
        __selectedCpin = 0
        __selectedVtmc = 0
        if 'Seg0' in busLst:
            __isSeg0Error = False
            reg0.setRegisterBus(instrObj.getRegisterBus("Seg0"))
            __selectedSegment = 1

            if ("CPIn" in instrObj.listModules()):
                __selectedCpin = 1
                seg  = s1
            elif ("CPId" in instrObj.listModules()):
                __selectedCpid = 1
                seg = ds1
            elif ("CPIx" in instrObj.listModules()):
                __selectedCpix = 1
                seg = xs1
            elif ("VTMC" in instrObj.listModules()):
                __selectedVtmc = 1
                seg = s1
            else:
                errMsg = 'CPI not found in Instrument'
                ret = False
                
            ret = True
       
        else:
            __isSeg0Error = True
            errMsg = 'Seg0 is absent for the slot ' + str(int(__selectedHwSlot))
            ret = False
        __slotTxt[0] = int(__userSelectedSlot)
        __slotTxt[1] = instrObj.getName()


        if len(busLst) > 0 and busLst[0] != '<NULL>' and busLst[0] != '0':
            segIdLst = []
            for bus in busLst :
                regBus = instrObj.getRegisterBus(bus)
                rBusId = regBus.getId()
                segIdLst.append(rBusId)
                rBusName = regBus.getName()
                segIdName[rBusId] = bus
                segNameId[slotName+bus] = rBusId
                segmentReg = TesterBus.Register()
                busReg    = instrObj.getRegisterBus(bus)
                segmentReg.setRegisterBus(busReg)   
                segIdFuncName[rBusId] = segmentReg.listFuncNames()
                segIdFuncAddr[rBusId] = segmentReg.listFuncAddr()

            slotId = int(__selectedHwSlot)
            slotIdSeg[slotId] = segIdLst

        instr_slot = int(__selectedHwSlot)
        segLst = slotIdSeg[instr_slot]

        for i in  range(len(segLst)) :
            id = segLst[i]
            name = segIdName[id]
            #print ("Segment number:" , i, "Id:", id, "Name:", name)

        for i in range(3):
            segNum = i
            segId = segLst[segNum]
            regNameLst = segIdFuncName[segId]
            regAddrLst = segIdFuncAddr[segId]
            regAddrNameMap[segNum] = {}
            for i in range(len(regAddrLst)):
                regAddrNameMap[segNum][regAddrLst[i]] = regNameLst[i]
        
    else:
        errMsg = slotName + ' is empty'
        __isSeg0Error = True
        __slotTxt[0] = int(__userSelectedSlot)
        __slotTxt[1] = ''
        ret = False

    if ret:
        setSegMemory(__selectedSegment)

    refreshDataScreen()
    return ret

def listSlots():
    instrRsrc = TesterBus.Resource("AllSystemResources")
    slotLst = instrRsrc.listSlots()
    for slotName in slotLst:
        instrRsrc = TesterBus.Resource(slotName)
        instrObj = instrRsrc.getInstrument()
        print (slotName, instrObj.getName(), instrObj.getSlotId())

def setSegMemory(value):
    """
      Set Memory  Seg1/Seg2
    """
    global seg, __selectedSegment, reg,s1,s2,ds1,xs1, dmdReg
    __selectedSegment = value

    if ((value == 1) and (__selectedCpid == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        dmdReg.setRegisterBus(instrObj.getRegisterBus("DmdBus"))
        seg = ds1
        __selectedSegment == 1

    elif ((value == 1) and (__selectedCpix == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = xs1
        __selectedSegment == 1

    elif ((value == 1) and (__selectedCpin == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment == 1

    elif ((value == 2) and (__selectedCpin == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
        seg = s2
        __selectedSegment == 2

    elif ((value == 1) and (__selectedVtmc == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment == 1

    elif ((value == 2) and (__selectedVtmc == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
        seg = s2
        __selectedSegment == 2

    else:
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment == 1

    refreshDataScreen()

def getSegMemory():
    if __selectedSegment == 1:
        __memSegTxt[0] = '1'

    else :
        __memSegTxt[0] = '2'
    
    showScreen(1,1)

def setenastatpoller(value):
    """
       Enable Status Poller (on/off)
    """
    writeReg(value, seg.STP_CSR, seg.STP_CSR_EN,seg.STP_CSR_EN_OFFSET, seg.STP_CSR_EN_WE)

    getenastatpoller()

def getenastatpoller():
    val = readReg(seg.STP_CSR,seg.STP_CSR_EN,seg.STP_CSR_EN_OFFSET)
    if val ==1:
        __enastatpollerTxt[0] = 'On'
    else:
        __enastatpollerTxt[0] = 'Off'
    showScreen(2,1)

def settablesze(value):
    """
      Set table size
    """
    writeReg(value,seg.STP_CSR, seg.STP_CSR_TSZ,seg.STP_CSR_TSZ_OFFSET, seg.STP_CSR_TSZ_WE)
    gettablesze()

def gettablesze():
    global logMemTblSize
    
    val = readReg(seg.STP_CSR, seg.STP_CSR_TSZ,seg.STP_CSR_TSZ_OFFSET)
    logMemTblSize = val
    __tableszeTxt[0] = val
    showScreen(2,2)


def setrst():
    """
      Resets all error bits in STP_CSR
    """
    writeReg(1,seg.STP_CSR, seg.STP_CSR_RD_ERR,seg.STP_CSR_RD_ERR_OFFSET)
    writeReg(1,seg.STP_CSR,seg.STP_CSR_P0_ERR,seg.STP_CSR_P0_ERR_OFFSET)
    writeReg(1,seg.STP_CSR,seg.STP_CSR_SQ_ERR, seg.STP_CSR_SQ_ERR_OFFSET)
    geterr()


def setaddr(value):
    """
      Sets the Status poller Address (Each instruction takes up 2 locations)
    """
    value = int(value*2.0)
    writeReg(value,seg.STP_INSTR_P, seg.STP_INSTR_P_ADR, seg.STP_INSTR_P_ADR_OFFSET)
    getaddr()

    # Hardware will auto increment address based on opcode commands

def getaddr():
    """
      Reads the Status Poller Address and increments it according to opcode command
    """
    val = readReg(seg.STP_INSTR_P,seg.STP_INSTR_P_ADR, seg.STP_INSTR_P_ADR_OFFSET)

    logMemDispStart(val/2.0)
    __addrTxt[0] = int (val/2.0)
    showScreen(3,1)
    
def geterr():
    """
      Reads the error bit fields
    """
    val = readReg(seg.STP_CSR, seg.STP_CSR_RD_ERR,seg.STP_CSR_RD_ERR_OFFSET)
    val1= readReg(seg.STP_CSR, seg.STP_CSR_P0_ERR,seg.STP_CSR_P0_ERR_OFFSET)
    val2= readReg(seg.STP_CSR,seg.STP_CSR_SQ_ERR, seg.STP_CSR_SQ_ERR_OFFSET)

    if(val == 0 & val1==0 & val2==0):
        __errTxt[0] =   0
    elif(val == 0 & val1==0 & val2==1):
        __errTxt[0] =   1
    elif(val == 0 & val1==1 & val2==0):
        __errTxt[0] =  10
    elif(val == 0 & val1==1 & val2==1):
        __errTxt[0] =  11
    elif(val == 1 & val1==0 & val2==0):
        __errTxt[0] = 100
    elif(val == 1 & val1==0 & val2==1):
        __errTxt[0] = 101
    elif(val == 1 & val1==1 & val2==0):
        __errTxt[0] = 110
    elif(val == 1 & val1==1 & val2==1):
        __errTxt[0] = 111
    
    showScreen(5,1)

def getcurrentptr():
    """
      Reads STP_INSTR_P for current pointer location
    """
    val = readReg(seg.STP_INSTR_P, seg.STP_INSTR_P_ADR, seg.STP_INSTR_P_ADR_OFFSET)
    __currentptrTxt[0] = int(val/2.0)
    showScreen(5,2)

def getbusy():
    """
      Reads BUSY bit of STP_CSR
    """
    val = readReg(seg.STP_CSR, seg.STP_CSR_BSY, seg.STP_CSR_BSY_OFFSET)
    __busyTxt[0] = int (val)
    showScreen(5,3)

def getsegstat():
    """
      Reads SEG_STATU and SEG_STATL Register
    """
    val = readReg(seg.SEG_STATU,seg.SEG_STATU_TAG, seg.SEG_STATU_TAG_OFFSET)

    __segstatuTxt[0]= hex(val)
    showScreen(5,4)

    pbitsMsb = readReg(seg.SEG_STATU, seg.SEG_STATU_PBITS, seg.SEG_STATU_PBITS_OFFSET)
    pbitsLsb = readReg(seg.SEG_STATL, seg.SEG_STATL_PBITS, seg.SEG_STATL_PBITS_OFFSET)
    pbits = ((pbitsMsb << 16) | pbitsLsb ) & 0xffffffff

    __segstatpbitsTxt[0] = hex(pbits)
    
    showScreen(5,5)
    
def writeReg_simple_twovalues(value1,value2,reg_adr,offset1,offset2):
    new_val = ((value1<<offset1) | (value2 << offset2)) & 0xFFFFFFFF
    reg.write(reg_adr,new_val)

def writeReg_simple_onevalue(value,reg_adr,offset):
    new_val = (value << offset) & 0xFFFFFFFF
    reg.write(reg_adr,new_val)


def setread(value):
   
      val0 = cpi_stat_poller_pars.toInt(value[0])
      val1 = cpi_stat_poller_pars.toInt(value[1])
      writeReg_simple_twovalues(val0,val1,seg.STP_INSTR,24,0)
      writeReg_simple_onevalue(1,seg.STP_INSTR,0)
      readLogMemory()

def setxor(value):

      val = cpi_stat_poller_pars.toInt(value[0])
      writeReg_simple_onevalue(val, seg.STP_INSTR,0)
      writeReg_simple_onevalue(2,seg.STP_INSTR,0)
      readLogMemory()
      

def setand(value):
      val = cpi_stat_poller_pars.toInt(value[0])
      writeReg_simple_onevalue(val, seg.STP_INSTR,0)
      writeReg_simple_onevalue(3,seg.STP_INSTR,0)
      readLogMemory()
      

   
def setsetbit(value):
      val0 = cpi_stat_poller_pars.toInt(value[0])
      val1 = cpi_stat_poller_pars.toInt(value[1])
      writeReg_simple_twovalues(val0,val1, seg.STP_INSTR,8,0)
      writeReg_simple_onevalue(4,seg.STP_INSTR,0)
      readLogMemory()
        


# For Memory Display
#--------------------------------------------------------------------------------------------------------

class DBG_STPBits:
    ADDR         = 0x1ff
    OpCode        = 0xf
    NZ            = 0x1
    NZ_OFFS       = 8
    BIT           = 0x3f
    MASK          = 0xffffffff
    TAG           =  0xf
    TAG_OFFS      = 24
    REG_ADDR      = 0x3fffff
    REG_ADDR_OFFS = 0

   #ADDR_MACRO    =
    ALL            = 0xffffffff
    all            = 0x0000000f
    
class DBG_STPTxt:
    ADDR           = '-'
    OpCode         = '-'
    BIT            = '-'
    MASK           = '-'
    TAG            = '-'
    REG_ADDR       = '-'
    ADDR_MACRO     = '-'
    NZ             = '-'
    def debprn(self):
        print ([self.ADDR, self.OpCode, self.NZ, self.BIT, self.MASK , self.TAG, self.REG_ADDR, self.ADDR_MACRO])
    def memlist(self):
        return [self.ADDR, self.OpCode, self.NZ, self.BIT, self.MASK , self.TAG, self.REG_ADDR, self.ADDR_MACRO]
    
def logMemDispStart(addr):

    global logMemDispStartPos
    global logMemDispAddr
    global MEM_SIZE

    logMemDispAddr = addr
    # To support wrap and centering in the display, Adjust the addr.
    #
    #     Note: The entire memory contents is displayed 3 times in sequence and centered around the middle sequence.
    #           This will allow to show the Wrap from 511 to 0 in the GUI window.
    logMemDispStartPos = logMemDispAddr + MEM_SIZE/2 - 10
    if (logMemDispStartPos > MEM_SIZE) :
        logMemDispStartPos = logMemDispStartPos - MEM_SIZE/2 
    showScreen(6,0)

       

def readLogMemory():
    
    '''
        reading Status poller Memory from DBG_STP register
    '''
    global __selectedSegment, regAddrNameMap, s0

    bt = DBG_STPBits()
    del segLogMemScrn[:] # clear list

    reg0.write(s0.DBG_STP_P_S1,0)
    reg0.write(s0.DBG_STP_P_S2,0)
    # read the memory 3 times to allow the GUI to display the 255 to 0 wrap.
    # Also each intruction takes up 2 memory location.
    # The table size counts in terms of instruction (DW)
    for row in range(0,768):
      

        fldTxt = DBG_STPTxt()
        
        if (row > 255 and row < 512):
            adr = row - 256
        elif(row > 511):
            adr = row - 512
        else:
            adr = row
            
        fldTxt.ADDR = int(adr)

        if (__selectedSegment ==1):    

            if (adr == 0):
                reg0.write(s0.DBG_STP_P_S1,0)
            logLsw = readReg0(s0.DBG_STP_S1,bt.ALL )  #read even addr
            logMsw = readReg0(s0.DBG_STP_S1,bt.all )  #read odd addr

               
            
        elif (__selectedSegment == 2):
            
            if (adr == 0):
                reg0.write(s0.DBG_STP_P_S2,0)
            logLsw = readReg0(s0.DBG_STP_S2,bt.ALL )  #read even addr
            logMsw = readReg0(s0.DBG_STP_S2,bt.all )  #read odd addr

                 
                            
           
        if (logMsw == 1):
            fldTxt.OpCode = 'READ'
        elif(logMsw == 2):
            fldTxt.OpCode = 'XOR'
        elif(logMsw == 3):
            fldTxt.OpCode = 'AND'
        elif(logMsw == 4):
            fldTxt.OpCode = 'SETBIT'
              
       
        if(fldTxt.OpCode =='READ'):

            value = (logLsw >> bt.TAG_OFFS ) & bt.TAG
            fldTxt.TAG = hex(value)
            value = (logLsw >> bt.REG_ADDR_OFFS) & bt.REG_ADDR
            fldTxt.REG_ADDR = hex(value)
            dmd_reg_access = value & 0x000001

            # If the lower 2 bits of the reg address is set to 01, it is accessing DMD register space.
            # Decode this and use the appropriate reg name map to get the ADDR_MACRO.
            if (dmd_reg_access == 0x1):
                value = value & 0x3ffffc
                if value in dmdReg.listFuncAddr():
                    fldTxt.ADDR_MACRO = dmdReg.getFuncName(value)
            else:
                if value in reg.listFuncAddr():
                    fldTxt.ADDR_MACRO = reg.getFuncName(value)

        elif(fldTxt.OpCode =='XOR' or fldTxt.OpCode == 'AND'):
            value =  logLsw & bt.MASK
            fldTxt.MASK = hex(value)

        elif(fldTxt.OpCode == 'SETBIT'):

            value = logLsw & bt.BIT
            fldTxt.BIT = hex(value)

            value = (logLsw >> bt.NZ_OFFS) & bt.NZ
            fldTxt.NZ = hex(value)
            

        segLogMemScrn.append(fldTxt)
        
   # logMemDispStart(0)

    getaddr() 
