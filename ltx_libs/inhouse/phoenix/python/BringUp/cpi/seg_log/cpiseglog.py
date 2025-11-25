# Import modules.


import sys, getopt, traceback, os, string, time
import cpinseglogs1s2
import cpidseglogs1
import cpixseglogs1
from stat import *


sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

global instrRes
global instrObj
global reg
global __selectedSegment
global __selectedExtSegment
global __selectedCpin
global __selectedCpid
global __selectedCpix
global __selectedCpiq
global seg1
global seg2
global seg3
global seg4
global seg1E
global seg
global s0


__processInstr = True

__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"


GUImode = False

__selectedHwSlot = 30
__selectedExtSegment = 0

try :
    import InstrGeneric
except :
    __processInstr = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print ('CAP server is offline. \'Cpi Seg Log\' cannot work.')


if __processInstr :
    import CPIN_ONLY
    import CPIQ_ONLY
    import PHX_XADAPTER
    import PHX_DADAPTER
    from InstrGeneric import TesterBus # Make testerBus local for access.
    from TesterBus import CAP # Make Cap local for access.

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
        reg.write(reg_adr, new_val)
        reg.write(reg_adr,new_val & (~we)) # reset bit we

def readReg(reg_adr, mask, offset = 0):
    if __isSeg0Error:
        return 0
    read_val = reg.read(reg_adr) & 0xffffffff
    return ((read_val & mask) >> offset)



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

    if scrnId == 7:
        for i in segLogMemScrn:
            i.debprn()
    else:
        print (segLogScrn[scrnId][strN])
    # TODO call GUI function to refresh



segLogScrn = {
             1:[ ['Alias', 'Description', ['Value'] ],
                 ['', 'Slot',['-','-'] ],
                 ['[LOG]', 'Segment selected (CPIN:1 / 2, CPIQ: 1/2/3/4, CPID,CPIX:1)', ['-'] ],
                 ['[EXT]', 'External Segment (CPID ONLY) on(1) or off(0)', ['-'] ] ],
             2:[ ['1    Log Mode (ALL or head only)',['-'] ] ],
             3:[ ['10   Resource',['11','-','-'] ],
                 ['11   Function',['13','-','-'] ],
                 ['12   Data',['32','-','-'] ] ],
             4:[ ['Alias', 'Description',['Value'] ],
                 ['[HDR]', '# of headers to capture after trigger (0-255)',['-'] ],
                 ['[GLB]', 'Global Trig Src on(1) or off(0)',['-'] ],
                 ['[SRC]', 'Source of Trig 1(global) or 0(local)',['-'] ],
                 ['[ARM]', 'Arm on(1) or off(0)',['-'] ],
                 ['[PRE]', '# events pre-trig (0=trig on 1st event)',['-'] ],
                 ['[TRW]', 'Trigger on R/W/RW/ADR',['-'] ] ],
             5:[ ['[WADR]','Current log memory write address',['-'] ],
                 ['[RADR]','Current log memory read address',['-'] ] ],
             6:[ ['Trigger type occurred (Rd / Wr / Addr)',['-']],
                 ['Number of triggers that occurred',['-']],
                 ['Read Assembler max pending word count',['-']],
                 ['CPU input fifo max pending word count',['-']]],
             7:[ ['Command queue max pending word count',['-']],
                 ['Hold timer max value',['-']],
                 ['# of cmd queue entries executed (RW addr)',[' ']],
                 ['     CPU',['-']],
                 ['     Data Seq',['-']],
                 ['     Status Poller',['-']],
                 ['     DMA',['-']],
                 ['# of cmd queue entries executed (Wr Data)',[' ']],
                 ['     CPU',['-']],
                 ['     Data Seq',['-']],
                 ['     DMA',['-'] ] ]
            }

segLogMemScrn = []

logMemDispStartPos = 0

errMsg = ''

__slotTxt =    segLogScrn[1][1][2]
__memSegTxt =  segLogScrn[1][2][2]
__extSegTxt =  segLogScrn[1][3][2]

__logModeTxt     = segLogScrn[2][0][1]

__trigResTxt  = segLogScrn[3][0]
__trigFuncTxt = segLogScrn[3][1]
__trigDataTxt = segLogScrn[3][2]

__captureTxt         = segLogScrn[4][1][2]
__glbTrigSrcTxt      = segLogScrn[4][2][2]
__sourceTxt          = segLogScrn[4][3][2]
__armTxt             = segLogScrn[4][4][2]
__preEventsReqdTxt   = segLogScrn[4][5][2]
__trigOnReadWriteTxt = segLogScrn[4][6][2]

__currStorageLocTxt =  segLogScrn[5][0][2]
__currLogMemRdPtrTxt = segLogScrn[5][1][2]

__trigTypeOccurTxt      =  segLogScrn[6][0][1]
__numberOfTrigOccurTxt  =  segLogScrn[6][1][1]
__readAssembMaxCntTxt   =  segLogScrn[6][2][1]
__cpuInputFifoCntTxt    =  segLogScrn[6][3][1]
__commandQueueCntTxt    =  segLogScrn[7][0][1]
__holdTimerValTxt       =  segLogScrn[7][1][1]

__numOfCmdQueueExecCPU_RWaddrTxt          =  segLogScrn[7][3][1]
__numOfCmdQueueExecDataSeq_RWaddrTxt      =  segLogScrn[7][4][1]
__numOfCmdQueueExecStatusPoller_RWaddrTxt =  segLogScrn[7][5][1]
__numOfCmdQueueExecDMA_RWaddrTxt          =  segLogScrn[7][6][1]

__numOfCmdQueueExecCPU_WrDataTxt     =  segLogScrn[7][8][1]
__numOfCmdQueueExecDataSeq_WrDataTxt =  segLogScrn[7][9][1]
__numOfCmdQueueExecDMA_WrDataTxt     =  segLogScrn[7][10][1]


def refreshDataScreen():
    getSegMemory()
    getExtSeg()

    getLogMode()

    getTrigResourceValue()
    getTrigResourceEnable()
    getTrigFuctionValue()
    getTrigFuctionEnable()
    getTrigDataValue()
    getTrigDataEnable()

    getCaptureSize()
    getGlobalTrigSrc()
    getSource()
    getArm()
    getPreEventsReqdBeforeTrig()
    getTrigOnReadWrite()

    getSegmentLogStatusRegs()
    readLogMemory() # read all seg log memory


def setSlot(slotId):
    """
       Set Slot number
    """
    ret = False
    global __selectedHwSlot
    __selectedHwSlot = slotId

    global __isSeg0Error,errMsg
    global instrRes
    global instrObj
    global reg
    global __selectedSegment
    global __selectedCpin
    global __selectedCpid
    global __selectedCpix
    global __selectedCpiq
    global seg1
    global seg2
    global seg3
    global seg4
    global seg1E
    global seg
    global s0

#    listSlots()
    instrRes = TesterBus.Resource("AllSystemResources")
    slotLst = instrRes.listSlots()
    slotName = 'Slot' + str(int(__selectedHwSlot))

    if slotName in slotLst :
        instrRes = TesterBus.Resource(slotName)
        instrObj = instrRes.getInstrument()
        busLst =   instrObj.listRegisterBuss()
        reg    = TesterBus.Register()

        if 'Seg0' in busLst:
            __isSeg0Error = False
            reg.setRegisterBus(instrObj.getRegisterBus("Seg0"))
            __selectedSegment = 1
            __selectedCpid = 0
            __selectedCpix = 0
            __selectedCpin = 0
            __selectedCpiq = 0
            #print (instrObj.listModules())
            if ("VTMC" in instrObj.listModules()):
                print ("VTMC selected")
                __selectedCpin = 1 # 2 segments
                seg1 = cpinseglogs1s2.SegLogReg1() # make shortcut to register
                seg2 = cpinseglogs1s2.SegLogReg2() # make shortcut to register

            elif ("CPIn" in instrObj.listModules()):
                print ("CPIN selected")
                __selectedCpin = 1
                seg1 = cpinseglogs1s2.SegLogReg1() # make shortcut to register
                seg2 = cpinseglogs1s2.SegLogReg2() # make shortcut to register
            elif ("CPIq" in instrObj.listModules()):
                print ("CPIQ selected")
                __selectedCpiq = 1
                seg1 = cpinseglogs1s2.SegLogReg1() # make shortcut to register
                seg2 = cpinseglogs1s2.SegLogReg2() # make shortcut to register
                seg3 = cpinseglogs1s2.SegLogReg3() # make shortcut to register
                seg4 = cpinseglogs1s2.SegLogReg4() # make shortcut to register
            elif ("CPId" in instrObj.listModules()):
                __selectedCpid = 1
                seg1  = cpidseglogs1.SegLogReg1()    # make shortcut to register
                seg1E = cpidseglogs1.ExtSegLogReg1() # make shortcut to register
            elif("CPIx" in instrObj.listModules()):
                __selectedCpix = 1
                seg1 = cpixseglogs1.SegLogReg1() # make shortcut to register
            else:
                print ("Nothing selected")
                errMsg = 'No CPI detected in Instument' + str(int(__selectedHwSlot))
                ret = False
                
            seg = seg1
            ret = True
        else:
            __isSeg0Error = True
            errMsg = 'Seg0 is absent for the slot ' + str(int(__selectedHwSlot))
            ret = False
            
        __slotTxt[0] = int(__selectedHwSlot)
        __slotTxt[1] = instrObj.getName()

    else:
        errMsg = slotName + ' is empty'
        __isSeg0Error = True
        __slotTxt[0] = int(__selectedHwSlot)
        __slotTxt[1] = ''
        ret = False

    if ret:
        setSegMemory(__selectedSegment)

    return ret


def listSlots():
    instrRes = TesterBus.Resource("AllSystemResources")
    slotLst = instrRes.listSlots()
    for slotName in slotLst:
        instrRes = TesterBus.Resource(slotName)
        instrObj = instrRes.getInstrument()
        print (slotName, instrObj.getName(), instrObj.getSlotId())

def setSegMemory(value):
    """
      Set Memory  Seg1/Seg2/Seg3/Seg4
    """
    global seg, __selectedSegment
    __selectedSegment = value
    if ((value == 1) or (__selectedCpid == 1) or (__selectedCpix == 1)):
        seg = seg1
    elif (value == 2):
        seg = seg2
    elif (value == 3):
        seg = seg3
    elif (value == 4):
        seg = seg4
    refreshDataScreen()

def getSegMemory():
    if ((__selectedSegment == 1) or (__selectedCpid == 1) or (__selectedCpix == 1)):
      __memSegTxt[0] = '1'
    elif (__selectedSegment == 2):
      __memSegTxt[0] = '2'
    elif (__selectedSegment == 3):
      __memSegTxt[0] = '3'
    else:
      __memSegTxt[0] = '4'
    showScreen(1,1)

def setExtSeg(value):
    """
      Set External Segment Memory seg1/seg1E
    """
    global seg, __selectedExtSegment
    __selectedExtSegment = value
    if ((value == 1) and (__selectedCpid == 1)):
        seg = seg1E
    else:
        seg = seg1
    refreshDataScreen()

def getExtSeg():
    if ((__selectedCpid == 1) and (__selectedExtSegment == 1)):
      __extSegTxt[0] = 'on'
    else:
      __extSegTxt[0] = 'off'
    showScreen(1,2)


def setTrigValField(field,value):
    """
        Sets trigger value fields
        1    Log Mode:   ALL or Addr_headers only
        10   Resource
        11   Function
        12   Data
        field 1, value: 0 - ALL, 1 - Addr_headers only
        field 10, value: 11 bits
        field 11, value: 13 bits
        field 12, value: 32 bits
    """
    if field == 1:
        writeReg(value, seg.SLG_CSR, seg.SLG_CSR_HDRFLT, seg.SLG_CSR_HDRFLT_OFFSET,seg.SLG_CSR_HDRFLT_WE)
        getLogMode()
    elif field == 10:
        writeReg(value, seg.SLG_TADR, seg.SLG_TADR_RSRC, seg.SLG_TADR_RSRC_OFFSET)
        getTrigResourceValue()
    elif field == 11:
        writeReg(value, seg.SLG_TADR, seg.SLG_TADR_FUNC, seg.SLG_TADR_FUNC_OFFSET)
        getTrigFuctionValue()
    elif field == 12:
        writeReg(value, seg.SLG_DTRG, seg.SLG_DTRG_DATA, seg.SLG_DTRG_DATA_OFFSET)
        getTrigDataValue()

log_mode=["All", "Head"]
def getLogMode():
    """
        Log Mode:   ALL or Addr_headers only
    """
    val = readReg(seg.SLG_CSR, seg.SLG_CSR_HDRFLT, seg.SLG_CSR_HDRFLT_OFFSET)
    __logModeTxt[0] = log_mode[val]
    showScreen(2,0)

def getTrigResourceValue():
    val = readReg(seg.SLG_TADR, seg.SLG_TADR_RSRC, seg.SLG_TADR_RSRC_OFFSET)
    __trigResTxt[1][1] = hexL(val)
    showScreen(3,0)

def getTrigFuctionValue():
    val = readReg(seg.SLG_TADR, seg.SLG_TADR_FUNC, seg.SLG_TADR_FUNC_OFFSET)
    __trigFuncTxt[1][1] = hexL(val)
    showScreen(3,1)

def getTrigDataValue():
    val = readReg(seg.SLG_DTRG, seg.SLG_DTRG_DATA, seg.SLG_DTRG_DATA_OFFSET)
    __trigDataTxt[1][1] = hexFS(val)
    showScreen(3,2)

def setTrigEnaField(field,value):
    """
        Sets trigger ena fields
        10   Resource
        11   Function
        12   Data
        field 10, value: 11 bits
        field 11, value: 13 bits
        field 12, value: 32 bits
    """
    if field == 10:
        writeReg(value, seg.SLG_AMSK, seg.SLG_AMSK_RSRC, seg.SLG_AMSK_RSRC_OFFSET)
        getTrigResourceEnable()
    elif field == 11:
        writeReg(value, seg.SLG_AMSK, seg.SLG_AMSK_FUNC, seg.SLG_AMSK_FUNC_OFFSET)
        getTrigFuctionEnable()
    elif field == 12:
        writeReg(value, seg.SLG_DMSK, seg.SLG_DMSK_MASK, seg.SLG_DMSK_MASK_OFFSET)
        getTrigDataEnable()


def getTrigResourceEnable():
    val = readReg(seg.SLG_AMSK, seg.SLG_AMSK_RSRC, seg.SLG_AMSK_RSRC_OFFSET)
    __trigResTxt[1][2] = hexL(val)
    showScreen(3,0)

def getTrigFuctionEnable():
    val = readReg(seg.SLG_AMSK, seg.SLG_AMSK_FUNC, seg.SLG_AMSK_FUNC_OFFSET)
    __trigFuncTxt[1][2] = hexL(val)
    showScreen(3,1)

def getTrigDataEnable():
    val = readReg(seg.SLG_DMSK, seg.SLG_DMSK_MASK, seg.SLG_DMSK_MASK_OFFSET)
    __trigDataTxt[1][2] = hexFS(val)
    showScreen(3,2)

def setCaptureSize(value):
    """
        Set Capture size - # of headers
        value - 0..255
    """
    if value > 0:
        headers = (value << 1) + 1
    else:
        headers = 0
    writeReg(headers, seg.SLG_CSR, seg.SLG_CSR_CP_SZ, seg.SLG_CSR_CP_SZ_OFFSET,seg.SLG_CSR_CP_SZ_WE)
    getCaptureSize()

def getCaptureSize():
    val = readReg(seg.SLG_CSR, seg.SLG_CSR_CP_SZ, seg.SLG_CSR_CP_SZ_OFFSET)
    __captureTxt[0] = int(val >> 1)
    showScreen(4,1)


def setGlobalTrigSrc(glval):
    """
        Global Trig
    """
    writeReg(glval, seg.SLG_CSR, seg.SLG_CSR_GBL, seg.SLG_CSR_GBL_OFFSET,seg.SLG_CSR_TRIG_WE)
    getGlobalTrigSrc()


def getGlobalTrigSrc():
    val = readReg(seg.SLG_CSR, seg.SLG_CSR_GBL, seg.SLG_CSR_GBL_OFFSET)
    __glbTrigSrcTxt[0] = hexL(val)
    showScreen(4,2)

def setSource(value):
    """
        Source of Trig (Glb/Lcl)
    """
    writeReg(value, seg.SLG_CSR, seg.SLG_CSR_SEL, seg.SLG_CSR_SEL_OFFSET,seg.SLG_CSR_TRIG_WE)
    getSource()

def getSource():
    val = readReg(seg.SLG_CSR, seg.SLG_CSR_SEL, seg.SLG_CSR_SEL_OFFSET)
    if val == 1:
        __sourceTxt[0] = 'Global'
    else:
        __sourceTxt[0] = 'Local'
    showScreen(4,3)

def setArm(value):
    """
        Arm (Arm/off)
    """
    writeReg(value, seg.SLG_CSR, seg.SLG_CSR_EN, seg.SLG_CSR_EN_OFFSET,seg.SLG_CSR_EN_WE)
    getArm()

def getArm():
    val = readReg(seg.SLG_CSR, seg.SLG_CSR_EN, seg.SLG_CSR_EN_OFFSET)
    if val == 1:
        __armTxt[0] = 'On'
    else:
        __armTxt[0] = 'Off'
    showScreen(4,4)

def isArmed():
    val = readReg(seg.SLG_CSR, seg.SLG_CSR_EN, seg.SLG_CSR_EN_OFFSET)
    if val == 1:
        return True
    else:
        return False

def setPreEventsReqdBeforeTrig(value):
    '''
        Pre-events reqd before trig (0=trig on 1st event)
    '''
    writeReg(value, seg.SLG_HLDOFF, seg.SLG_HLDOFF_TVAL, seg.SLG_HLDOFF_TVAL_OFFSET)
    getPreEventsReqdBeforeTrig()
    return True

def getPreEventsReqdBeforeTrig():
    '''
        Pre-events reqd before trig (0=trig on 1st event)
    '''
    value = readReg(seg.SLG_HLDOFF, seg.SLG_HLDOFF_TVAL, seg.SLG_HLDOFF_TVAL_OFFSET)
    __preEventsReqdTxt[0] = int(value)
    showScreen(4,5)

trigger_on = ["adr", "w", "r", "rw"]

def setTrigOnReadWrite(valStr):
    '''
        set Trigger on Rd/Wr
    '''
    value = trigger_on.index(valStr)
    val_re = writeReg((value & 2) >> 1, seg.SLG_CSR, seg.SLG_CSR_RDT_EN, seg.SLG_CSR_RDT_EN_OFFSET, seg.SLG_CSR_TRG_EN_WE)
    val_we = writeReg(value & 1,        seg.SLG_CSR, seg.SLG_CSR_WRT_EN, seg.SLG_CSR_WRT_EN_OFFSET, seg.SLG_CSR_TRG_EN_WE)
    getTrigOnReadWrite()
    return True

def getTrigOnReadWrite():
    '''
        get Trigger on Rd/Wr
    '''
    val_re = readReg(seg.SLG_CSR, seg.SLG_CSR_RDT_EN, seg.SLG_CSR_RDT_EN_OFFSET)
    val_we = readReg(seg.SLG_CSR, seg.SLG_CSR_WRT_EN, seg.SLG_CSR_WRT_EN_OFFSET)
    __trigOnReadWriteTxt[0] = trigger_on[(val_re << 1) | val_we].upper()
    showScreen(4,6)


def setReset():
    '''
        clears all counters
    '''
    writeReg(1, seg.SST_MAXIO, seg.SST_MAXIO_RST, seg.SST_MAXIO_RST_OFFSET)
    getSegmentLogStatusRegs()

def setAddressField(value):
    '''
        implements Address command
    '''
    global errMsg
    if value & 0x8000:   # 'last'
        addr = getCurrentStorageLocation()
    elif value & 0x4000: #'incr'
        inc = value & 0x1FF
        if(inc==0):
            inc = 16
        addr = (getSegLogRdPtr() + inc)%512
    elif value & 0x2000: #'decr'
        inc = value & 0x1FF
        if(inc==0):
            inc = 16
        addr = (getSegLogRdPtr() - inc)%512 # read previous 16 item
    elif value & 0x1000: #'done'
        addr = scanMemory()
        if (addr == -1):
            errMsg = "Not found capture done in log memory"
            return False
    else:
        addr = value

    setSegLogRdPtr(addr)
    logMemDispStart(addr)
    return True

def scanMemory():
    bt = SLGMemBits()
    addr = getCurrentStorageLocation()

    if segLogMemScrn[addr].CP_DONE == '1':
        return addr

    # search backward in log memory CaptureDone location
    for i in range(0,512):
        addr = (addr - 1)%512
        if segLogMemScrn[addr].CP_DONE == '1':
            return addr

    # not found capture done, display from current storage location
    return -1

def setSegLogWrPtr(addr):
    '''
        set seg log memory write pointer
    '''
    val = writeReg(addr, seg.SLG_MEM_P, seg.SLG_MEM_P_WADR, seg.SLG_MEM_P_WADR_OFFSET, seg.SLG_MEM_P_WADR_WE)
    val = getSegLogWrPtr()
    return True

def getSegLogWrPtr():
    '''
        get seg log memory write pointer
    '''
    val = readReg(seg.SLG_MEM_P, seg.SLG_MEM_P_WADR, seg.SLG_MEM_P_WADR_OFFSET)
    __currStorageLocTxt[0] = val
    showScreen(5,0)
    return val

# Set the address read field SLG_MEM_P_RADR to 'addr << 1'
def setSegLogRdPtr(addr):
    '''
        set seg log memory write pointer
    '''
    writeReg(addr << 1, seg.SLG_MEM_P, seg.SLG_MEM_P_RADR, seg.SLG_MEM_P_RADR_OFFSET, seg.SLG_MEM_P_RADR_WE)
    getSegLogRdPtr()
    return True

# return field SLG_MEM_P_RADR with drop LSB in the word ( addr >> 1)
def getSegLogRdPtr():
    '''
        get seg log memory write pointer
    '''
    val = readReg(seg.SLG_MEM_P, seg.SLG_MEM_P_RADR, seg.SLG_MEM_P_RADR_OFFSET)
    val = val >> 1
    __currLogMemRdPtrTxt[0] = str(val)
    showScreen(5,1)
    return val


def getCurrentStorageLocation():
    '''
        Current storage location
    '''
    val = readReg(seg.SLG_MEM_P, seg.SLG_MEM_P_WADR, seg.SLG_MEM_P_WADR_OFFSET)
    val = (val-1)%512
    __currStorageLocTxt[0] = int(val)
    showScreen(5,0)
    return val

class SLGMemBits:
    TCM =     0x40000000
    CP_DONE = 0x80000000
    RTC23_8 = 0x00FFFF00
    RTC23_8_OFFS = 8
    RTC7_0  = 0x00000FF0
    RTC7_0_OFFS = 4
    SRTC =    0x0000000F
    P0_OFF =  0x00001000
    SB_OFF =  0x00002000
    RDE =     0x00004000
    ORG =     0x000C0000
    ORG_OFFS = 18
    CMD =     0x00030000
    CMD_OFFS = 16
    LENGTH =  0xFF000000
    LENGTH_OFFS =  24
    RSR_ADDR =  0x00FFFFFF
    RDV =     0x00008000
    ALL      = 0xFFFFFFFF

class SLGMemTxt:
    ADDR    = '-'
    TCM =     '-'
    CP_DONE = '-'
    RTC23_8 = '-'
    RTC7_0 =  '-'
    SRTC =    '-'
    P0_OFF =  '-'
    SB_OFF =  '-'
    RDE =     '-'
    ORG =     '-'
    CMD =     '-'
    LENGTH =    '-'
    RSR_ADDR =  '-'
    DATA = '-'
    def debprn(self):
        print ([self.ADDR, self.TCM, self.CP_DONE, self.RTC23_8, self.RTC7_0, self.SRTC, self.P0_OFF,
                self.SB_OFF, self.RDE, self.ORG, self.CMD, self.LENGTH, self.RSR_ADDR, self.DATA])
    def memlist(self):
        return [self.ADDR, self.TCM, self.CP_DONE, self.RTC23_8, self.RTC7_0, self.SRTC, self.P0_OFF,
                self.SB_OFF, self.RDE, self.ORG, self.CMD, self.LENGTH, self.RSR_ADDR, self.DATA]


def logMemDispStart(addr):

    global logMemDispStartPos
    logMemDispStartPos = addr
    showScreen(7,0)

def readLogMemory():
    '''
        reading SLG_MEM
    '''
    bt = SLGMemBits()
    del segLogMemScrn[:] # clear list
    setSegLogRdPtr(0)
    orgTxt = ['CPU','DSeg','STP','DMA']
    cmdTxt = ['-','RdReq','WrReq','WrData','RdData']
    yesno = ['Yes','No']
    for row in range(0,512):
        fldTxt = SLGMemTxt()
        fldTxt.ADDR = int(row)

        logLsw = readReg(seg.SLG_MEM, bt.ALL)  #read even addr
        logMsw = readReg(seg.SLG_MEM, bt.ALL)  #read odd addr

        if logMsw & bt.CP_DONE:  fldTxt.CP_DONE = '1'
        else:                    fldTxt.CP_DONE = '0'


        if logMsw & bt.CP_DONE:
            fldTxt.RTC23_8  = hexL((logLsw & bt.RTC23_8) >> bt.RTC23_8_OFFS)
            fldTxt.RTC7_0   = hexL((logLsw & bt.RTC7_0) >> bt.RTC7_0_OFFS)
            fldTxt.SRTC     = hexL(logLsw & bt.SRTC)
        else: # CP_DONE == 0
            if logMsw & bt.TCM: fldTxt.TCM = '1'
            else:               fldTxt.TCM = '0'

            if logMsw & bt.SB_OFF:  fldTxt.SB_OFF = '0ff'
            else:                    fldTxt.SB_OFF = 'On'


            cmd = (logMsw & bt.CMD) >> bt.CMD_OFFS

            if logMsw & bt.RDE: fldTxt.RDE = yesno[0]
            else:               fldTxt.RDE = yesno[1]

            if logMsw & bt.P0_OFF: fldTxt.P0_OFF = '0ff'
            else:                  fldTxt.P0_OFF = 'On'

            #fldTxt.RTC23_8  = hexL((logMsw & bt.RTC23_8) >> bt.RTC23_8_OFFS)
            fldTxt.RTC23_8 = '-'
            fldTxt.RTC7_0   = hexL((logMsw & bt.RTC7_0) >> bt.RTC7_0_OFFS)
            fldTxt.SRTC  =   hexL(logMsw & bt.SRTC)

            if logMsw & bt.RDV:
                fldTxt.CMD = cmdTxt[4]
                fldTxt.DATA = hexL(logLsw & bt.ALL)
            else:
                fldTxt.ORG = orgTxt[(logMsw & bt.ORG) >> bt.ORG_OFFS]
                fldTxt.CMD = cmdTxt[cmd]
                if cmd == 1 or cmd == 2:
                    fldTxt.LENGTH = hexL( (logLsw & bt.LENGTH) >> bt.LENGTH_OFFS)
                    fldTxt.RSR_ADDR = hexL(logLsw & bt.RSR_ADDR)
                elif cmd == 3:
                    fldTxt.DATA = hexL(logLsw & bt.ALL)


        segLogMemScrn.append(fldTxt)

    logMemDispStart(0)

def getSegmentLogStatusRegs():
    getSegLogWrPtr()
    getTrigTypeOccured()
    getNumberOfTrigOccur()
    getReadAssembMaxCnt()
    getCPUInputFifoCnt()
    getCommandQueueCnt()
    getHoldTimerVal()
    getNumOfCmdQueueExecCPU_RWaddr()
    getNumOfCmdQueueExecDataSeq_RWaddr()
    getNumOfCmdQueueExecStatusPoller_RWaddr()
    getNumOfCmdQueueExecDMA_RWaddr()
    getNumOfCmdQueueExecCPU_WrData()
    getNumOfCmdQueueExecDataSeq_WrData()
    getNumOfCmdQueueExecDMA_WrData()

def getTrigTypeOccured():
    '''
        Trigger type occurred (Rd / Wr / Addr)
    '''
    val_rd = readReg(seg.SLG_CSR, seg.SLG_CSR_TRGRD, seg.SLG_CSR_TRGRD_OFFSET)
    val_wr = readReg(seg.SLG_CSR, seg.SLG_CSR_TRGWR, seg.SLG_CSR_TRGWR_OFFSET)
    val_ad = readReg(seg.SLG_CSR, seg.SLG_CSR_TRGAD, seg.SLG_CSR_TRGAD_OFFSET)
    val = (val_rd << 2)  | (val_wr << 1) | val_ad
    __trigTypeOccurTxt[0] = hexL(val)
    showScreen(6,0)

def getNumberOfTrigOccur():
    '''
        Number of triggers that occurred
    '''
    val = readReg(seg.SLG_HLDOFF, seg.SLG_HLDOFF_TCNT, seg.SLG_HLDOFF_TCNT_OFFSET)
    __numberOfTrigOccurTxt[0] = int(val)
    showScreen(6,1)

def getReadAssembMaxCnt():
    '''
        Read Assembler max pending word count
    '''
    if (__selectedCpid == 1):
        __readAssembMaxCntTxt[0] = 'N/A'
    else:
        val = readReg(seg.SST_MAXIO, seg.SST_MAXIO_RDACNT, seg.SST_MAXIO_RDACNT_OFFSET)
        __readAssembMaxCntTxt[0] = int(val)
    showScreen(6,2)

def getCPUInputFifoCnt():
    '''
        CPU input fifo max pending word count
    '''
    val = readReg(seg.SST_MAXIO, seg.SST_MAXIO_INFCNT, seg.SST_MAXIO_INFCNT_OFFSET)
    __cpuInputFifoCntTxt[0] = int(val)
    showScreen(6,3)

def getCommandQueueCnt():
    '''
        Command queue max pending word count
    '''
    val = readReg(seg.SST_MAXQ, seg.SST_MAXQ_WCNT, seg.SST_MAXQ_WCNT_OFFSET)
    __commandQueueCntTxt[0] = int(val)
    showScreen(7,0)

def getHoldTimerVal():
    '''
        Hold timer max value
    '''
    val = readReg(seg.SST_MAXQ, seg.SST_MAXQ_HTIM, seg.SST_MAXQ_HTIM_OFFSET)
    __holdTimerValTxt[0] = int(val)
    showScreen(7,1)


def getNumOfCmdQueueExecCPU_RWaddr():
    '''
        Number of cmd queue entries executed (RW addr) - CPU
    '''
    # reading OVF bit and CTR field together
    val = readReg(seg.SST_QCPU, seg.SST_QCPU_CTR | seg.SST_QCPU_OVF, seg.SST_QCPU_CTR_OFFSET)
    ovf = ''
    if val & seg.SST_QCPU_OVF: # if OVF bit is set
        ovf = 'OVF  '
    __numOfCmdQueueExecCPU_RWaddrTxt[0] = ovf + str(val & ~seg.SST_QCPU_OVF)
    showScreen(7,3)

def getNumOfCmdQueueExecDataSeq_RWaddr():
    '''
        Number of cmd queue entries executed (RW addr) - Data Seq
    '''
    # reading OVF bit and CTR field together
    val = readReg(seg.SST_QDSQ, seg.SST_QDSQ_CTR | seg.SST_QDSQ_OVF, seg.SST_QDSQ_CTR_OFFSET)
    ovf = ''
    if val & seg.SST_QDSQ_OVF: # if OVF bit is set
        ovf = 'OVF  '
    __numOfCmdQueueExecDataSeq_RWaddrTxt[0] = ovf + str(val & ~seg.SST_QDSQ_OVF)
    showScreen(7,4)

def getNumOfCmdQueueExecStatusPoller_RWaddr():
    '''
        Number of cmd queue entries executed (RW addr) - Status Poller
    '''
    # reading OVF bit and CTR field together
    val = readReg(seg.SST_QSTP, seg.SST_QSTP_CTR | seg.SST_QSTP_OVF, seg.SST_QSTP_CTR_OFFSET)
    ovf = ''
    if val & seg.SST_QSTP_OVF: # if OVF bit is set
        ovf = 'OVF  '
    __numOfCmdQueueExecStatusPoller_RWaddrTxt[0] = ovf + str(val & ~seg.SST_QSTP_OVF)
    showScreen(7,5)

def getNumOfCmdQueueExecDMA_RWaddr():
    '''
        Number of cmd queue entries executed (RW addr) - DMA
    '''
    # reading OVF bit and CTR field together
    val = readReg(seg.SST_QDMA, seg.SST_QDMA_CTR | seg.SST_QDMA_OVF, seg.SST_QDMA_CTR_OFFSET)
    ovf = ''
    if val & seg.SST_QDMA_OVF: # if OVF bit is set
        ovf = 'OVF  '
    __numOfCmdQueueExecDMA_RWaddrTxt[0] = ovf + str(val & ~seg.SST_QDMA_OVF)
    showScreen(7,6)

def getNumOfCmdQueueExecCPU_WrData():
    '''
        Number of cmd queue entries executed (Wr Data) - CPU
    '''
    # reading OVF bit and CTR field together
    val = readReg(seg.SST_DCPU, seg.SST_DCPU_CTR | seg.SST_DCPU_OVF, seg.SST_DCPU_CTR_OFFSET)
    ovf = ''
    if val & seg.SST_DCPU_OVF: # if OVF bit is set
       ovf = 'OVF  '
    __numOfCmdQueueExecCPU_WrDataTxt[0] = ovf + str(val & ~seg.SST_DCPU_OVF)
    showScreen(7,8)

def getNumOfCmdQueueExecDataSeq_WrData():
    '''
        Number of cmd queue entries executed (Wr Data) - Data Seq
    '''
    # reading OVF bit and CTR field together
    val = readReg(seg.SST_DDSQ, seg.SST_DDSQ_CTR | seg.SST_DDSQ_OVF, seg.SST_DDSQ_CTR_OFFSET)
    ovf = ''
    if val & seg.SST_DDSQ_OVF: # if OVF bit is set
       ovf = 'OVF  '
    __numOfCmdQueueExecDataSeq_WrDataTxt[0] = ovf + str(val & ~seg.SST_DDSQ_OVF)
    showScreen(7,9)

def getNumOfCmdQueueExecDMA_WrData():
    '''
        Number of cmd queue entries executed (Wr Data) - DMA
    '''
    # reading OVF bit and CTR field together
    val = readReg(seg.SST_DDMA, seg.SST_DDMA_QCTR | seg.SST_DDMA_OVF, seg.SST_DDMA_QCTR_OFFSET)
    ovf = ''
    if val & seg.SST_DDMA_OVF: # if OVF bit is set
       ovf = 'OVF  '
    __numOfCmdQueueExecDMA_WrDataTxt[0] = ovf + str(val & ~seg.SST_DDMA_OVF)
    showScreen(7,10)


#refreshDataScreen()

