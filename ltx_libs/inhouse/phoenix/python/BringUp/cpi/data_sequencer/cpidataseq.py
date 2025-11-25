DBG = 0

# Import modules.

import sys, os, getopt, traceback, string, time
import cpidataseq_pars
from stat import *

sys.path.append("/vobs/idrivers/XDB/Phoenix/derived/python")

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

__processInstr = True

__traceFile = "/dev/null"
__logFile = "DataSequencerLog.txt"

global __selectedSegment
global __selectedCpin
global __selectedCpid
global __selectedCpiq
global __selectedCpix
global __selectedVtmc
global reg
global seg
global s0
global reg0
global dmdReg

GUImode = False

__selectedHwSlot = 30
#__selectedHwSlot = 0
__userSelectedSlot = 20
#__userSelectedSlot = 0
__selectedSegment = 1


try :
    import InstrGeneric
except :
    __processInstr = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print ('CAP server is offline. \'CPI Data Sequencer\' cannot work.')

if __processInstr :
    import CPIN_ONLY
    import CPIQ_ONLY
    import PHX_XADAPTER
    import PHX_DADAPTER
    from InstrGeneric import TesterBus # Make testerBus local for access.
#   from TesterBus import CAP # Make Cap local for access.

# setup Instr
if __processInstr :

    instrRes  = TesterBus.Resource("Slot"+str(__selectedHwSlot))
    instrObj = instrRes.getInstrument()
    reg0    = TesterBus.Register()
    reg     = TesterBus.Register()
    dmdReg  = TesterBus.Register()


    s0 = CPIQ_ONLY.SEG0.CPIN  # make shortcut to register
    s1 = CPIQ_ONLY.SEG1.CPIN  # make shortcut to register
    s2 = CPIQ_ONLY.SEG2.CPIN  # make shortcut to register
    s3 = CPIQ_ONLY.SEG3.CPIN  # make shortcut to register
    s4 = CPIQ_ONLY.SEG4.CPIN  # make shortcut to register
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

    #seg = s0
    if __isSeg0Error:
        return 0
    read_val = reg0.read(reg_adr) & 0xffffffff
  
    return ((read_val & mask) >> offset)

def writeReg0(val, reg_adr, mask, offset, we = 0):

    #seg = s0
    if __isSeg0Error:
        return 0
    read_val = reg0.read(reg_adr) & 0xffffffff

    if we == 0:
        new_val = (read_val  &  (~mask)) | (val << offset)
        reg0.write(reg_adr,new_val)
    else:
        # reset bits of field 'mask' and set bit 'we'
        # set bits in the field 'mask' to new 'val'
        new_val = (read_val  &  (~mask)) | we | (val << offset)
        reg0.write(reg_adr, new_val)
        reg0.write(reg_adr,new_val & (~we)) # reset bit we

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
        for i in dataSeqMemScrn:
            i.debprn()
        for i in mfifoMemScrn:
            i.debprn()
        for i in mfifoMemScrn_prev:
            i.debprn()
    else:
        print (dataSeqScrn[scrnId][strN])
    # TODO call GUI function to refresh

dataSeqScrn = {
             1:[ ['Alias','Description',['Value'] ],
                 ['[SLOT]', 'Slot',['-','-'] ],
                 ['[SEG]', '(Seg1/Seg2/Seg3/Seg4) 1/2/3/4', ['-'] ] ], #Display1 Ends here
             2:[ ['Alias','Description',['Value'] ],
                 ['[BANK]','Bank number, 0 to 7', ['-'] ],
                 ['[BASE_OFFSET] or [BASE]','ORed with the STRT_OFFSET',['-'] ],
                 ['[START_OFFSET] or [START]','Start offset from base',[''] ] ],
             3:[ ['Description',['Value'] ],
                 ['Errors: P0 Rd, P0 Wr, SQ', ['-'] ],
                 ['MFIFO Ovflow', ['-'] ],
                 ['MFIFO Count Ovflow', ['-'] ],
                 ['Timeout Counter Status', ['-'] ],
                 ['Timer2/1/0 Status', ['-'] ],
                 ['Halt Condition Cause', ['-'] ],
                 ['Busy', ['-'] ],
                 ['Event3/2/1/0 Flags', ['-'] ],
                 ['Latched Event3/2/1/0 Flags', ['-'] ],
                 ['Read Status', ['-'] ] ],
             4:[ ['Alias','Description',['Value'] ],
                 ['[FLUSH]', 'Flush MFIFO', ['-']],
                 ['[DMA_EN] or [DMA]', 'Ena DMA: on|1|ena or off|0|dis', ['-']],
                 ['[DSQ_EN] or [DSQ]', 'Ena data se: on|1|ena or off|0|dis', ['-']],
                 ['[RST]', 'Reset all latched error/status bits', ['-']],
                 ['[MFIFO] or [MADDR]', 'Measure FIFO', ['-']],
                 ['[IMEM] or [ADDR]', 'Data sequencer instruction memory', ['-'] ],
                 ['[MCNT]', 'MFIFO Count', ['-'] ] ,
                 ['[DISP]', 'DS Memory Display Start Addr, Size', ['',''] ],
                 ['[CLR] or [CLEARMFIFO]', 'Clears contents of MFIFO', ['-'] ] ],
             5:[ ['Alias','Description',[''] ],
                 ['[NOP]','Sequencer waits for next RTC_TICK to continue executing',['','']],
                 ['[READ32]','<RegAddr> (24-bits, Bits 1:0 are 00, or 01 for CPId)',['']],
                 ['[WRITE32]','<RegAddr> (24-bits) <Data> (32-bits)',['']],
                 ['[READ_STAT]','<RegAddr> (24-bits) <Xor mask> (32-bits) <And mask> (32-bits)',['','']],
                 ['[INITTIMER]','<LD> (1,2 or 3) <Delay> (20 bits)',['']], 
                 ['[CJUMP]','<LE> (None, F, T, All) <Addr> (22 bits) <Condition>',['']], 
                 ['[PAUSE]','<Condition>',['']], 
                 ['[HALT]','Logs current instruction offset',['']]] 
             }

dataSeqMemScrn = []
mfifoMemScrn = []
mfifoMemScrn_prev = []


dsMemDispAddr = 0
dsMemDispStartPos = 0
dsMemTblSize = 0
mfifoDispAddr = 0
mfifoDispStartPos = 0
mfifoTblSize = 0
imemaddr64 = 0
MEM_SIZE = 0x3fffff # Size of DSQ_MEM
BLK_SIZE = 256 # Amount of DSQ_MEM to display on screen (centered around IMEM addr)
BLK_SIZE_MAX = 1024 # Max Amount of DSQ_MEM to display on screen
MFIFO_SIZE = 256 # Size of MFIFO

errMsg = ''

__slotTxt = dataSeqScrn[1][1][2]     # Slot value
__memSegTxt = dataSeqScrn[1][2][2]   # Segment value

__bankTxt = dataSeqScrn[2][1][2]
__baseTxt = dataSeqScrn[2][2][2]
__strtTxt = dataSeqScrn[2][3][2]

__errTxt = dataSeqScrn[3][1][1]
__mfifoovfTxt = dataSeqScrn[3][2][1]
__mfifocntovfTxt = dataSeqScrn[3][3][1]
__tocntstatTxt = dataSeqScrn[3][4][1]
__tmrstatTxt = dataSeqScrn[3][5][1]
__hltcondTxt = dataSeqScrn[3][6][1]
__busyTxt = dataSeqScrn[3][7][1]
__efTxt = dataSeqScrn[3][8][1]
__lefTxt = dataSeqScrn[3][9][1]
__rdstatTxt = dataSeqScrn[3][10][1]

__flushmfifoTxt = dataSeqScrn[4][1][2]
__dmaenTxt = dataSeqScrn[4][2][2]
__dsqenTxt = dataSeqScrn[4][3][2]
__rstTxt = dataSeqScrn[4][4][2]
__mfifoTxt = dataSeqScrn[4][5][2]
__imemTxt = dataSeqScrn[4][6][2]
__mfifocntTxt = dataSeqScrn[4][7][2]
__blksizeTxt = dataSeqScrn[4][8][2]

global regAddrNameMap

regAddrNameMap= {}


def refreshDataScreen():
    getSegMemory()
    getBank()
    getBase()      
    getStart()
    getDmaEn()
    getDsqEn()
    getErr()
    getEF()
    getLEF()
    getRdStat()
    getAddr()
    getMaddr()
    getBlkSize()
    getMFifoCnt()
    getMFifoOvf()
    getMFifoCntOvf()
    getMFifo()
    getTOCntStat()
    getTimerStat()
    getHltCond()
    getBusy()
    readDSMemory()
    readMfifoMemory()
   

def setSlot(slotId):
    """
       Set Slot number
    """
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
    global reg0, reg, dmdReg
    global __selectedSegment
    global instrRes
    global instrObj
    global __selectedCpin
    global __selectedCpid
    global __selectedCpiq
    global __selectedCpix
    global __selectedVtmc
    global s1
    global s2
    global s3
    global s4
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
        __selectedCpiq = 0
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
            elif ("CPIq" in instrObj.listModules()):
                __selectedCpiq = 1
                seg = s1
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
        #print (segLst)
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
      Set Memory Seg1/Seg2/Seg3/Seg4
    """
    global seg, __selectedSegment, reg,s1,s2,s3,s4,ds1,xs1,dmdReg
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

    elif ((value == 1) and (__selectedCpiq == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment == 1

    elif ((value == 2) and (__selectedCpiq == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
        seg = s2
        __selectedSegment == 2

    elif ((value == 3) and (__selectedCpiq == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg3"))
        seg = s3
        __selectedSegment == 3
    elif ((value == 4) and (__selectedCpiq == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg4"))
        seg = s4
        __selectedSegment == 4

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
    elif (__selectedSegment == 2):
        __memSegTxt[0] = '2'
    elif (__selectedSegment == 3):
        __memSegTxt[0] = '3'
    elif (__selectedSegment == 4):
        __memSegTxt[0] = '4'
    showScreen(1,1)

def setDisp(value):
    """
      Select Bank Value (0-7)
    """
    global imemaddr64

    dsMemDispStart(value)
    imemaddr64 = value
    readDSMemory()

def setBlkSize(value):
    """
      Select Bank Value (0-7)
    """
    global BLK_SIZE
    BLK_SIZE = value
    getBlkSize()
    readDSMemory()

def getBlkSize():
    val = BLK_SIZE
    __blksizeTxt[0] = hexL(imemaddr64*2)
    __blksizeTxt[1] = hexL(val)
    showScreen(4,8)

def setBank(value):
    """
      Select Bank Value (0-7)
    """
    writeReg(value, seg.DSQ_BASE, seg.DSQ_BASE_BNK, seg.DSQ_BASE_BNK_OFFSET, seg.DSQ_BASE_BNK_WE)
    getBank()

def getBank():
    val = readReg(seg.DSQ_BASE, seg.DSQ_BASE_BNK, seg.DSQ_BASE_BNK_OFFSET)
    __bankTxt[0] = val
    showScreen(2,1)

def setDmaEn(value):
    """
      Set DMA enable
    """
    writeReg(value, seg.DSQ_CTL, seg.DSQ_CTL_DMAEN, seg.DSQ_CTL_DMAEN_OFFSET, seg.DSQ_CTL_DMAEN_WE)
    getDmaEn()

def getDmaEn():
    val = readReg(seg.DSQ_CTL, seg.DSQ_CTL_DMAEN, seg.DSQ_CTL_DMAEN_OFFSET)
    __dmaenTxt[0] = val
    showScreen(4,2)

def setDsqEn(value):
    """
      Set DSQ enable
    """
    writeReg(value, seg.DSQ_CTL, seg.DSQ_CTL_EN, seg.DSQ_CTL_EN_OFFSET, seg.DSQ_CTL_EN_WE)
    getDsqEn()

def getDsqEn():
    val = readReg(seg.DSQ_CTL, seg.DSQ_CTL_EN, seg.DSQ_CTL_EN_OFFSET)
    __dsqenTxt[0] = val
    showScreen(4,3)

def setBase(value):
    """
      Set base address for data sequencer memory
    """
    writeReg(value,seg.DSQ_BASE, seg.DSQ_BASE_OFST, seg.DSQ_BASE_OFST_OFFSET, seg.DSQ_BASE_OFST_WE)
    getBase()

def getBase():
    val = readReg(seg.DSQ_BASE, seg.DSQ_BASE_OFST, seg.DSQ_BASE_OFST_OFFSET)
    __baseTxt[0] = hexL(val)
    showScreen(2,2)

def setStart(value):
    """
      Set start address for data sequencer memory
    """
    writeReg(value,seg.DSQ_CTL, seg.DSQ_CTL_OFST, seg.DSQ_CTL_OFST_OFFSET, seg.DSQ_CTL_OFST_WE)
    getStart()

def getStart():
    val = readReg(seg.DSQ_CTL, seg.DSQ_CTL_OFST, seg.DSQ_CTL_OFST_OFFSET)
    __strtTxt[0] = hexL(val)
    showScreen(2,3)

def setFlushMfifo():
    """
      Flush Mfifo
    """
    writeReg(1,seg.DSQ_CTL, seg.DSQ_CTL_FL_MF, seg.DSQ_CTL_FL_MF_OFFSET)

def getMFifoOvf():
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_MF_OF, seg.DSQ_STAT_MF_OF_OFFSET)
    __mfifoovfTxt[0] = val
    showScreen(3,2)

def getMFifoCntOvf():
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_MFC_OF, seg.DSQ_STAT_MFC_OF_OFFSET)
    __mfifocntovfTxt[0] = val
    showScreen(3,3)

def getMFifo():
    #val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_MFC_OF, seg.DSQ_STAT_MFC_OF_OFFSET)
    #__mfifoTxt = val
    #showScreen(4,9)
    pass


def getTimerStat():
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_T2ST, seg.DSQ_STAT_T2ST_OFFSET)
    val1= readReg(seg.DSQ_STAT, seg.DSQ_STAT_T1ST, seg.DSQ_STAT_T1ST_OFFSET)
    val2= readReg(seg.DSQ_STAT, seg.DSQ_STAT_T1ST, seg.DSQ_STAT_T1ST_OFFSET)  # TODO change this to Timer0 when it's implemented
    timer_stat = {0: 'Idle', 1: 'Busy', 2: 'Done'}
    __tmrstatTxt[0] = timer_stat[val]+' '+timer_stat[val1]+' '+timer_stat[val2]
    
    showScreen(3,10)


def getHltCond():
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_HCND, seg.DSQ_STAT_HCND_OFFSET)
    hlt_val = {0: 'Normal', 1: 'CPU (forced)', 2: 'Timeout', 3: 'Illegal Instruction', 4: 'Segment read data invalid'}
    __hltcondTxt[0] = hlt_val[val]
    showScreen(2,13)


def getTOCntStat():
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_TOST, seg.DSQ_STAT_TOST_OFFSET)
    to_val = {0: 'Idle', 1: 'Counter running', 2: 'Counter expired'}
    __tocntstatTxt[0] = to_val[val]
    showScreen(3,5)

def setRst():
    """
      Resets all error and status bits in DSQ_STAT
    """
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_P0RD_ER, seg.DSQ_STAT_P0RD_ER_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_P0WR_ER, seg.DSQ_STAT_P0WR_ER_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_LEF3, seg.DSQ_STAT_LEF3_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_LEF2, seg.DSQ_STAT_LEF2_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_LEF1, seg.DSQ_STAT_LEF1_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_LEF0, seg.DSQ_STAT_LEF0_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_SQ_ERR, seg.DSQ_STAT_SQ_ERR_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_MF_OF, seg.DSQ_STAT_MF_OF_OFFSET)
    writeReg(1, seg.DSQ_STAT, seg.DSQ_STAT_MFC_OF, seg.DSQ_STAT_MFC_OF_OFFSET)
    getErr()

def clearMfifo():
    """
      Clear contents of Mfifo
    """
    writeReg(0, seg.DSQ_MFIFO_P, seg.DSQ_MFIFO_P_ADR, seg.DSQ_MFIFO_P_ADR_OFFSET)
    for i in range(256):
      writeReg(0, seg.DSQ_MFIFO, seg.DSQ_MFIFO_DAT, seg.DSQ_MFIFO_DAT_OFFSET)


def setAddr(value):
    """
      Sets the Data Sequencer Instruction Memory Address (Each instruction takes up 2 locations)
    """
    value = int(value*2)
    writeReg(value,seg.DSQ_MEM_P, seg.DSQ_MEM_P_ADR, seg.DSQ_MEM_P_ADR_OFFSET)
    getAddr()

    # Hardware will auto increment address based on opcode commands

def getAddr():
    """
      Reads the Data Sequencer Instruction Memory Address and increments it according to opcode command
    """

    val = readReg(seg.DSQ_MEM_P, seg.DSQ_MEM_P_ADR, seg.DSQ_MEM_P_ADR_OFFSET)
    #dsMemDispStart(val/2)
    __imemTxt[0] = hexL(int(val))
    showScreen(4,5)
    readDSMemory()
    
def setMaddr(value):
    """
      Sets the Data Sequencer MFIFO Address
    """
    value = int(value*2)
    if __selectedSegment == 1:
        writeReg0(value, s0.DBG_DSQ_P_S1, s0.DBG_DSQ_P_S1_ADR, s0.DBG_DSQ_P_S1_ADR_OFFSET)
    else:
        writeReg0(value, s0.DBG_DSQ_P_S2, s0.DBG_DSQ_P_S2_ADR, s0.DBG_DSQ_P_S2_ADR_OFFSET)
    getMaddr()

    # Hardware will auto increment address based on opcode commands

def getMaddr():
    """
      Reads the Data Sequencer MFIFO Address and increments it according to opcode command
    """
    if __selectedSegment == 1:
        val = readReg0(s0.DBG_DSQ_P_S1, s0.DBG_DSQ_P_S1_ADR, s0.DBG_DSQ_P_S1_ADR_OFFSET)
    else:
        val = readReg0(s0.DBG_DSQ_P_S2, s0.DBG_DSQ_P_S2_ADR, s0.DBG_DSQ_P_S2_ADR_OFFSET)

    mfifoDispStart(int(val/2))
    __mfifoTxt[0] = hexL(int(val/2))
    showScreen(4,6)
    
def getErr():
    """
      Reads the error bit fields
    """
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_P0RD_ER, seg.DSQ_STAT_P0RD_ER_OFFSET)
    val1= readReg(seg.DSQ_STAT, seg.DSQ_STAT_P0WR_ER, seg.DSQ_STAT_P0WR_ER_OFFSET)
    val2= readReg(seg.DSQ_STAT, seg.DSQ_STAT_SQ_ERR, seg.DSQ_STAT_SQ_ERR_OFFSET)
    err_val = {0: '0', 1: '1'}
    __errTxt[0] = err_val[val]+err_val[val1]+err_val[val2]

    showScreen(3,1)

def getcurrentptr():
    """
      Reads DSQ_MEM_P for current pointer location
    """
    val = readReg(seg.DSQ_MEM_P, seg.DSQ_MEM_P_ADR, seg.DSQ_MEM_P_ADR_OFFSET)
    return val
    #showScreen(5,2)

def getBusy():
    """
      Reads BUSY bit of DSQ_STAT
    """
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_BSY, seg.DSQ_STAT_BSY_OFFSET)
    __busyTxt[0] = int (val)
    #showScreen(3,8)

def getEF():
    """
      Reads Event Flags of DSQ_STAT
    """
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_EF3, seg.DSQ_STAT_EF3_OFFSET)
    val1= readReg(seg.DSQ_STAT, seg.DSQ_STAT_EF2, seg.DSQ_STAT_EF2_OFFSET)
    val2= readReg(seg.DSQ_STAT, seg.DSQ_STAT_EF1, seg.DSQ_STAT_EF1_OFFSET)
    val3= readReg(seg.DSQ_STAT, seg.DSQ_STAT_EF0, seg.DSQ_STAT_EF0_OFFSET)
    __efTxt[0] = str(val)+str(val1)+str(val2)+str(val3)
    showScreen(3,9)

def getLEF():
    """
      Reads Latched Event Flags of DSQ_STAT
    """
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_LEF3, seg.DSQ_STAT_LEF3_OFFSET)
    val1= readReg(seg.DSQ_STAT, seg.DSQ_STAT_LEF2, seg.DSQ_STAT_LEF2_OFFSET)
    val2= readReg(seg.DSQ_STAT, seg.DSQ_STAT_LEF1, seg.DSQ_STAT_LEF1_OFFSET)
    val3= readReg(seg.DSQ_STAT, seg.DSQ_STAT_LEF0, seg.DSQ_STAT_LEF0_OFFSET)
    __lefTxt[0] = str(val)+str(val1)+str(val2)+str(val3)
    showScreen(3,10)

def getRdStat():
    """
      Reads the Read Status bits of DSQ_STAT
    """
    val = readReg(seg.DSQ_STAT, seg.DSQ_STAT_CRST, seg.DSQ_STAT_CRST_OFFSET)
    rd_stat_val = {0: 'Idle', 1: 'Status != 0', 2: 'Status == 0', 3: 'Status read in progress'}
    __rdstatTxt[0] = rd_stat_val[val]
    showScreen(3,11)

def setMFifoCnt(value):
    """
      Sets the MFIFO count
    """
    value = int(value)
    writeReg(value,seg.DSQ_MCTR, seg.DSQ_MCTR_CNT, seg.DSQ_MCTR_CNT_OFFSET)
    getMFifoCnt()

def getMFifoCnt():
    val = readReg(seg.DSQ_MCTR, seg.DSQ_MCTR_CNT, seg.DSQ_MCTR_CNT_OFFSET)
    __mfifocntTxt[0] = hexL(val)
    showScreen(4,7)

def writeReg_simple_twovalues(value1,value2,reg_adr,offset1,offset2):
    new_val = ((value1<<offset1) | (value2 << offset2)) & 0xFFFFFFFF
    reg.write(reg_adr,new_val)

def writeReg_simple_onevalue(value,reg_adr,offset):
    new_val = (value << offset) & 0xFFFFFFFF
    reg.write(reg_adr,new_val)

def setNop():
    writeReg_simple_onevalue(0,seg.DSQ_MEM,0)
    writeReg_simple_onevalue(0,seg.DSQ_MEM,0)
    readDSMemory()
    getAddr()

def setRead(value):
    val0 = cpidataseq_pars.toInt(value[0])  # reg addr
    writeReg_simple_onevalue(0,seg.DSQ_MEM,0)
    writeReg_simple_twovalues(1,val0,seg.DSQ_MEM,24,0) # write opcode and reg addr
    readDSMemory()
    getAddr()

def setWrite(value):
    val0 = cpidataseq_pars.toInt(value[0])  # reg addr
    val1 = cpidataseq_pars.toInt(value[1])  # data
    writeReg_simple_onevalue(val1,seg.DSQ_MEM,0)    # write data
    writeReg_simple_twovalues(3,val0,seg.DSQ_MEM,24,0) # write opcode and reg addr
    readDSMemory()
    getAddr()

def setRdStat(value):
    val0 = cpidataseq_pars.toInt(value[0])  # reg addr
    val1 = cpidataseq_pars.toInt(value[1])  # xor mask
    val2 = cpidataseq_pars.toInt(value[2])  # and mask
    writeReg_simple_onevalue(val1,seg.DSQ_MEM,0) # write status xor mask
    writeReg_simple_twovalues(5,val0,seg.DSQ_MEM,24,0) # write opcode and reg addr
    writeReg_simple_onevalue(val2,seg.DSQ_MEM,0) # write status and mask
    writeReg_simple_onevalue(0x85,seg.DSQ_MEM,24)   # write opcode
    readDSMemory()
    getAddr()
      
def setInitTimer(value):
    val0 = cpidataseq_pars.ldval_dict[value[0]]  # LD: Timer1, Timer2, Timeout
    val1 = cpidataseq_pars.toInt(value[1])  # delay: 0 (disable), 1=0xfffff: timer value
    writeReg_simple_twovalues(val0,val1,seg.DSQ_MEM,30,0) # write LD and delay
    writeReg_simple_onevalue(6,seg.DSQ_MEM,24) # write opcode
    readDSMemory()
    getAddr()
      
def setCjump(value):
    val0 = cpidataseq_pars.toInt(value[0])  # Branch Addr
    val1 = cpidataseq_pars.leval_dict[value[1]]  # LE
    val2 = cpidataseq_pars.ccondval_dict[value[2]]  # Condition
    writeReg_simple_twovalues(val1,val2,seg.DSQ_MEM,30,24) # write LE and condition
    writeReg_simple_twovalues(0x08,val0,seg.DSQ_MEM,24,0)  # write opcode and branch address
    readDSMemory()
    getAddr()
        
def setPause(value):
    val0 = cpidataseq_pars.pcondval_dict[value[0]]  # Condition
    writeReg_simple_onevalue(val0,seg.DSQ_MEM,24) # Write condition
    writeReg_simple_onevalue(0x7,seg.DSQ_MEM,24)  # write opcode
    readDSMemory()
    getAddr()

def setDebug(value):
    val0 = cpidataseq_pars.toInt(value[0])  # MSW
    val1 = cpidataseq_pars.toInt(value[1])  # LSW
    writeReg_simple_onevalue(val1,seg.DSQ_MEM,0) # write LSW
    writeReg_simple_onevalue(val0,seg.DSQ_MEM,0) # write MSW
    readDSMemory()
    getAddr()
      
def setHalt():
    writeReg_simple_onevalue(0,seg.DSQ_MEM,0)      
    writeReg_simple_onevalue(0xFF,seg.DSQ_MEM,24)   # write opcode
    readDSMemory()
    getAddr()


# For Memory Display
#--------------------------------------------------------------------------------------------------------

# This is the definition of the instruction bits in DS memory (i.e. the instruction format)
class DBG_DSQBits:
    ADDR          = 0x1ff
    OpCode        = 0xff
    OpCode_OFFS   = 24
    REG_ADDR      = 0x3fffff
    REG_ADDR_OFFS = 0
    DATA          = 0xffffffff
    MASK          = 0xffffffff
    LD            = 0x3
    LE            = 0x3
    LD_OFFS       = 30
    COND          = 0xf
    COND_OFFS     = 24
    DELAY         = 0xfffff
    BRADDR        = 0xfffff

   #ADDRMAC    =
    ALL            = 0xffffffff
    all            = 0xffffffff
    
# This is the definition of how the bits are displayed on the screen for the DS memory
class DBG_DSQTxt:
    ADDR           = '-'
    CMDNM          = '-'
    CMDOPC         = '-'
    REGADDR        = '-'
    EXTADDR        = '-'
    FLDVAL         = '-'
    LDLE           = '-'
    COND           = '-'
    PCOND_VAL      = {0: 'EvFlg0', 1: 'EvFlg1', 2: 'EvFlg2', 3: 'EvFlg3', 4: 'Timer1 Done', 5: 'Timer2 Done'}
    CCOND_VAL      = {0: 'EvFlg0', 1: 'EvFlg1', 2: 'EvFlg2', 3: 'EvFlg3', 4: 'Timer1 Done', 5: 'Timer2 Done', 
                      6: 'StatRes0', 7: 'StatRes1', 15: 'Always'}
    ADDRMAC        = '-'
    LD_VAL         = {0: 'Unused', 1: 'Timer 1', 2: 'Timer 2', 3: 'TimeOut'}
    LE_VAL         = {0: 'None', 1: 'False', 2: 'True', 3: 'All'}
    def debprn(self):
        print ([self.ADDR, self.CMDNM, self.CMDOPC, self.REGADDR, self.EXTADDR, self.FLDVAL, self.LDLE, self.COND, self.ADDRMAC])
    def memlist(self):
        return [self.ADDR, self.CMDNM, self.CMDOPC, self.REGADDR, self.EXTADDR, self.FLDVAL, self.LDLE, self.COND, self.ADDRMAC]
    
def dsMemDispStart(addr):

    global dsMemDispStartPos
    global dsMemDispAddr

    dsMemDispStartPos = addr # 64-bit address
    showScreen(6,0)

# This is the definition of the instruction bits in MFIFO memory (i.e. the instruction format)
class DBG_MfifoBits:
    ADDR          = 0x1ff
    OpCode        = 0xff
    OpCode_OFFS   = 24
    REG_ADDR      = 0x3fffff
    REG_ADDR_OFFS = 0
    DATA          = 0xffffffff
    MASK          = 0xffffffff
    LD            = 0x3
    LE            = 0x3
    LD_OFFS       = 30
    COND          = 0xf
    COND_OFFS     = 24
    INSTOFFS      = 0xfffff
    BC            = 0x1
    BC_OFFS       = 28
    RTCCNT        = 0xfffff

   #ADDRMAC    =
    ALL            = 0xffffffff
    all            = 0xffffffff
    
# This is the definition of how the bits are displayed on the screen for the DS memory
class DBG_MfifoTxt:
    ADDR           = '-'
    CMDNM          = '-'
    CMDOPC         = '-'
    REGADDR        = '-'
    DATAOFFS       = '-'
    RTCCNT         = '-'
    LE             = '-'
    LE_VAL         = {0: 'None', 1: 'False', 2: 'True', 3: 'All'}
    COND           = '-'
    PCOND_VAL      = {0: 'EvFlg0', 1: 'EvFlg1', 2: 'EvFlg2', 3: 'EvFlg3', 4: 'Timer1 Done', 5: 'Timer2 Done'}
    CCOND_VAL      = {0: 'EvFlg0', 1: 'EvFlg1', 2: 'EvFlg2', 3: 'EvFlg3', 4: 'Timer1 Done', 5: 'Timer2 Done', 
                      6: 'StatRes0', 7: 'StatRes1', 15: 'Always'}
    ADDRMAC        = '-'
    HALT           = {0xF0: 'Halt-Nrml', 0xF1: 'Halt-Frcd', 0xF2: 'Halt-Tmout', 0xF3: 'Halt-Ill inst', 0xF4: 'Halt-Rddata inval'}
    HALT_RSVD      = [0xF5, 0xF6, 0xF7, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF]
    def debprn(self):
        print ([self.ADDR, self.CMDNM, self.CMDOPC, self.REGADDR, self.DATAOFFS, self.RTCCNT, self.LE, self.COND, self.ADDRMAC])
    def memlist(self):
        return [self.ADDR, self.CMDNM, self.CMDOPC, self.REGADDR, self.DATAOFFS, self.RTCCNT, self.LE, self.COND, self.ADDRMAC]
    
def mfifoDispStart(addr):

    global mfifoDispStartPos
    global mfifoDispAddr
    global MFIFO_SIZE

    mfifoDispAddr = addr
    # To support wrap and centering in the display, Adjust the addr.
    #
    #     Note: The entire memory contents is displayed 3 times in sequence and centered around the middle sequence.
    #           This will allow to show the Wrap from 127 to 0 in the GUI window.
    mfifoDispStartPos = mfifoDispAddr + MFIFO_SIZE/2 - 7
    if (mfifoDispStartPos > MFIFO_SIZE) :
        mfifoDispStartPos = mfifoDispStartPos - MFIFO_SIZE/2 
    showScreen(6,0)

       

def readDSMemory():
    
    '''
        reading Data Sequencer Memory from DBG_DSQ register
    '''
    global __selectedSegment

    bt = DBG_DSQBits()
    del dataSeqMemScrn[:] # clear list

    currptr = getcurrentptr()  # get value in DSQ_MEM_P  (32-bit address)

    reg.write(seg.DSQ_MEM_P, imemaddr64*2) # set current pointer to start of display
    for row in range(imemaddr64, imemaddr64+BLK_SIZE):
      
        fldTxt = DBG_DSQTxt()
        
        if (row == 0x1fffff):
            adr = 0
            reg.write(seg.DSQ_MEM_P,0)   # DSQ_MEM_P does not automatically rollover
        else:
            adr = row
            
        fldTxt.ADDR = hexL(adr)

        logLsw = readReg(seg.DSQ_MEM,bt.ALL )  #read even addr, increments DSQ_MEM_P
        logMsw = readReg(seg.DSQ_MEM,bt.all )  #read odd addr, increments DSQ_MEM_P

        opcode = (logMsw >> bt.OpCode_OFFS) & bt.OpCode
                            
        if (opcode == 0):
            fldTxt.CMDNM  = 'Nop'
            fldTxt.CMDOPC = '0x00'
        elif (opcode == 1):
            fldTxt.CMDNM  = 'Read32'
            fldTxt.CMDOPC = '0x01'
        elif(opcode == 2):
            fldTxt.CMDNM  = 'Reserved'
            fldTxt.CMDOPC = '0x02'
        elif(opcode == 3):
            fldTxt.CMDNM  = 'Write32'
            fldTxt.CMDOPC = '0x03'
        elif(opcode == 4):
            fldTxt.CMDNM  = 'Reserved'
            fldTxt.CMDOPC = '0x04'
        elif(opcode == 5):
            fldTxt.CMDNM  = 'RdStatus-Beg'
            fldTxt.CMDOPC = '0x05'
        elif(opcode == 6):
            fldTxt.CMDNM  = 'InitTimer'
            fldTxt.CMDOPC = '0x06'
        elif(opcode == 7):
            fldTxt.CMDNM  = 'PauseFor'
            fldTxt.CMDOPC = '0x07'
        elif(opcode == 8):
            fldTxt.CMDNM  = 'Cjump'
            fldTxt.CMDOPC = '0x08'
        elif(opcode == 0x84):
            fldTxt.CMDNM  = 'Reserved'
            fldTxt.CMDOPC = '0x84'
        elif(opcode == 0x85):
            fldTxt.CMDNM  = 'RdStatus-End'
            fldTxt.CMDOPC = '0x85'
        elif(opcode == 0xFF):
            fldTxt.CMDNM  = 'Halt'
            fldTxt.CMDOPC = '0xFF'
        else:
            fldTxt.CMDNM  = 'NotDef'
            fldTxt.CMDOPC = hexL(opcode)
              
       
        if(fldTxt.CMDNM == 'Read32' or fldTxt.CMDNM == 'Write32'):

            value = (logMsw >> bt.REG_ADDR_OFFS) & bt.REG_ADDR
            fldTxt.REGADDR = hexL(value)
            dmd_reg_access = value & 0x000001

            # If the lower 2 bits of the reg address is set to 01, it is accessing DMD register space.
            # Decode this and use the appropriate reg name map to get the ADDR_MACRO.
            if (dmd_reg_access == 0x1):
                value = value & 0x3ffffc
                if value in dmdReg.listFuncAddr():
                    fldTxt.ADDRMAC = dmdReg.getFuncName(value)
            else:
                if value in reg.listFuncAddr():
                    fldTxt.ADDRMAC = reg.getFuncName(value)

            if fldTxt.CMDNM == 'Write32':
               value = logLsw & bt.DATA
               fldTxt.FLDVAL = hexL(value)


        elif(fldTxt.CMDNM =='RdStatus-Beg' or fldTxt.CMDNM == 'RdStatus-End'):
            value =  logLsw & bt.MASK
            fldTxt.FLDVAL = hexL(value)


            if fldTxt.CMDNM == 'RdStatus-Beg':
                value = (logMsw >> bt.REG_ADDR_OFFS) & bt.REG_ADDR
                fldTxt.REGADDR = hexL(value)
                
                dmd_reg_access = value & 0x000001

                # If the lower 2 bits of the reg address is set to 01, it is accessing DMD register space.
                # Decode this and use the appropriate reg name map to get the ADDR_MACRO.
                if (dmd_reg_access == 0x1):
                    value = value & 0x3ffffc
                    if value in dmdReg.listFuncAddr():
                        fldTxt.ADDRMAC = dmdReg.getFuncName(value)
                else:
                    if value in reg.listFuncAddr():
                        fldTxt.ADDRMAC = reg.getFuncName(value)

        elif(fldTxt.CMDNM == 'InitTimer'):

            value = logLsw & bt.DELAY
            fldTxt.FLDVAL = hexL(value)

            value = (logLsw >> bt.LD_OFFS) & bt.LD
            fldTxt.LDLE = fldTxt.LD_VAL[value]
            
        elif(fldTxt.CMDNM == 'PauseFor'):

            value = (logLsw >> bt.COND_OFFS) & bt.COND
            if value in fldTxt.PCOND_VAL:
               fldTxt.COND = fldTxt.PCOND_VAL[value]
            else:
               fldTxt.COND = 'Reserved'

        elif(fldTxt.CMDNM == 'Cjump'):

            value = (logLsw >> bt.COND_OFFS) & bt.COND
            if value in fldTxt.CCOND_VAL:
               fldTxt.COND = fldTxt.CCOND_VAL[value]
            else:
               fldTxt.COND = 'Reserved'

            value = (logLsw >> bt.LD_OFFS) & bt.LE
            fldTxt.LDLE = fldTxt.LE_VAL[value]

            value = logMsw & bt.BRADDR
            fldTxt.FLDVAL = hexL(value)
            
        dataSeqMemScrn.append(fldTxt)
   
    # dsMemDispStart(0)

    reg.write(seg.DSQ_MEM_P, currptr)  # restore address value in DSQ_MEM_P

def readMfifoMemory():
    
    '''
        reading Data Sequencer Memory from DBG_DSQ register
    '''
   
    global __selectedSegment

    seg = s0
    
    bt = DBG_MfifoBits()

    del mfifoMemScrn_prev[:] # clear list

    for i in mfifoMemScrn:
      mfifoMemScrn_prev.append(i)

    del mfifoMemScrn[:] # clear list

    reg0.write(seg.DBG_DSQ_P_S1,0)
    # display the memory 3 times to allow the GUI to display the 127 to 0 wrap.
    # Also each intruction takes up 2 memory locations.
    for row in range(128):

        fldTxt = DBG_MfifoTxt() # needs to be inside the loop to create a new object each iteration
        
        fldTxt.ADDR  = hexL(row)

        if (__selectedSegment ==1):    

            if (row == 0):
                reg0.write(seg.DBG_DSQ_P_S1,0)
            logLsw = readReg0(seg.DBG_DSQ_S1,bt.ALL )  #read even addr
            logMsw = readReg0(seg.DBG_DSQ_S1,bt.all )  #read odd addr

        elif (__selectedSegment == 2):
            
            if (row == 0):
                reg0.write(seg.DBG_DSQ_P_S2,0)
            logLsw = readReg0(seg.DBG_DSQ_S2,bt.ALL )  #read even addr
            logMsw = readReg0(seg.DBG_DSQ_S2,bt.all )  #read odd addr

        elif (__selectedSegment == 3):
            
            if (row == 0):
                reg0.write(seg.DBG_DSQ_P_S3,0)
            logLsw = readReg0(seg.DBG_DSQ_S3,bt.ALL )  #read even addr
            logMsw = readReg0(seg.DBG_DSQ_S3,bt.all )  #read odd addr

        elif (__selectedSegment == 4):
            
            if (row == 0):
                reg0.write(seg.DBG_DSQ_P_S4,0)
            logLsw = readReg0(seg.DBG_DSQ_S4,bt.ALL )  #read even addr
            logMsw = readReg0(seg.DBG_DSQ_S4,bt.all )  #read odd addr
        
        opcode = (logMsw >> bt.OpCode_OFFS) & bt.OpCode
           
        if (opcode == 0):
            fldTxt.CMDNM  = 'Start'
            fldTxt.CMDOPC = '0x00'
        elif(opcode == 1):
            fldTxt.CMDNM  = 'Read32'
            fldTxt.CMDOPC = '0x01'
        elif(opcode == 2):
            fldTxt.CMDNM  = 'Reserved'
            fldTxt.CMDOPC = '0x02'
        elif(opcode == 7):
            fldTxt.CMDNM  = 'PauseFor'
            fldTxt.CMDOPC = '0x07'
        elif(opcode == 8):
            fldTxt.CMDNM  = 'Cjump'
            fldTxt.CMDOPC = '0x08'
        elif(opcode == 0x82):
            fldTxt.CMDNM  = 'Reserved'
            fldTxt.CMDOPC = '0x82'
        elif(opcode in fldTxt.HALT):
            fldTxt.CMDNM  = fldTxt.HALT[opcode]
            fldTxt.CMDOPC = hexL(opcode)
        elif(opcode in fldTxt.HALT_RSVD):
            fldTxt.CMDNM  = 'Reserved'
            fldTxt.CMDOPC = hexL(opcode)
        else:
            fldTxt.CMDNM = 'NotDef'
            fldTxt.CMDOPC = hexL(opcode)
              
        if(fldTxt.CMDNM == 'Start'):

            value = logLsw & bt.RTCCNT
            fldTxt.RTCCNT = hexL(value)

            value = logMsw & bt.INSTOFFS
            fldTxt.DATAOFFS = hexL(value)

        elif(fldTxt.CMDNM == 'Read32'):

            value = logLsw & bt.DATA
            fldTxt.DATAOFFS = hexL(value)

            value = (logMsw >> bt.REG_ADDR_OFFS) & bt.REG_ADDR
            fldTxt.REGADDR = hexL(value)

            dmd_reg_access = value & 0x000001

            # If the lower 2 bits of the reg address is set to 01, it is accessing DMD register space.
            # Decode this and use the appropriate reg name map to get the ADDR_MACRO.
            if (dmd_reg_access == 0x1):
                value = value & 0x3ffffc
                if value in dmdReg.listFuncAddr():
                    fldTxt.ADDRMAC = dmdReg.getFuncName(value)
            else:
                if value in reg.listFuncAddr():
                    fldTxt.ADDRMAC = reg.getFuncName(value)

        elif(fldTxt.CMDNM == 'PauseFor'):

            value = logLsw & bt.RTCCNT
            fldTxt.RTCCNT = hexL(value)

            value = logMsw & bt.INSTOFFS
            fldTxt.DATAOFFS = hexL(value)

            value = (logLsw >> bt.COND_OFFS) & bt.COND
            if value in fldTxt.PCOND_VAL:
               fldTxt.COND = fldTxt.PCOND_VAL[value]
            else:
               fldTxt.COND = 'Reserved'

        elif(fldTxt.CMDNM == 'Cjump'):

            value = logLsw & bt.RTCCNT
            fldTxt.RTCCNT = hexL(value)

            value = logMsw & bt.INSTOFFS
            fldTxt.DATAOFFS = hexL(value)
            
            value = (logLsw >> bt.COND_OFFS) & bt.COND
            if value in fldTxt.CCOND_VAL:
               fldTxt.COND = fldTxt.CCOND_VAL[value]
            else:
               fldTxt.COND = 'Reserved'

            value = (logLsw >> bt.LD_OFFS) & bt.LE
            fldTxt.LE = fldTxt.LE_VAL[value]

            # What about 'bc' bit?

        elif(fldTxt.CMDNM[0:4] == 'Halt'):

            value = logLsw & bt.RTCCNT
            fldTxt.RTCCNT = hexL(value)

            value = logMsw & bt.INSTOFFS
            fldTxt.DATAOFFS = hexL(value)
            
        #print ('fldTxt is ', vars(fldTxt))

        mfifoMemScrn.append(fldTxt)
        
   # mfifoDispStart(0)

    mfifoMemScrn[128:256] = mfifoMemScrn[0:128]
    mfifoMemScrn[256:384] = mfifoMemScrn[0:128]
   

    getMaddr() 
