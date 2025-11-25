#! /usr/bin/python
import sys, os, getopt, traceback, string, time, re
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")
sys.path.append(UTIL_PATH)
import InstrSlot

sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

__processTHCTL = True

if __processTHCTL :
    try:
        import InstrGeneric
        import THCTL
        import PHX_DADAPTER
        import PHX_XADAPTER
        from InstrGeneric import TesterBus
        from TesterBus import CAP

    except:
        print ("Can't find import files")
        sys.exit(1)


#--------------------Variables Block---------------
# Gui Mode Indicator
GUImode = False

global __selectedHwSlot, __userSelectedSlot, __selectedSegment
global __selectedCpin, __selectedCpid, __selectedCpix
global s0, s1, s2, ds0, ds1, xs0, xs1
global slotLst
global slotNameId
global instIdName
global regAddrNameMap
global Evsw_Segment

regAddrNameMap= {}

__selectedHwSlot = 30
__userSelectedSlot = 20
__selectedSegment = 1
__selectedCpid = 0
__selectedCpix = 0
__selectedCpin = 0

#Instrument Resource and Object Definition
Thctl_Reg    = None
Evsw_Segment = THCTL.SEG1.EVS
instrThctl   = None



if __processTHCTL :

    reg0 = TesterBus.Register()
    reg     = TesterBus.Register()


    s0 = THCTL.SEG0.CPIN  # make shortcut to register
    s1 = THCTL.SEG1.CPIN  # make shortcut to register
    s2 = THCTL.SEG2.CPIN  # make shortcut to register
    ds0 = PHX_DADAPTER.SEG0.CPID
    ds1 = PHX_DADAPTER.SEG1.CPID
    xs0 = PHX_XADAPTER.SEG0.CPIX
    xs1 = PHX_XADAPTER.SEG1.CPIX
    
    instrRsrc = TesterBus.Resource("AllSystemResources")
    slotLst = instrRsrc.listSlots()
    slotNameId = {}
    instIdName = {}
    for slotName in slotLst:
        instrRsrc = TesterBus.Resource(slotName)
        instrObj = instrRsrc.getInstrument()
        slotId = instrObj.getSlotId()
        instrName = instrObj.getName()
        slotNameId[slotName] = slotId 
        instIdName[slotId] = instrName

#################################################################
##### find THCTL slots


def findSlots() :

    retLst = []
    for lst in InstrSlot.slotIdName.values() :
        retLst.append(lst[0] + "." + lst[1])

    return retLst

isSlotSet = False
isSegSet  = False

global lastError
lastError = ''


errMsg = ''
#---Dictionaries for GUI---
# Don't show key in GUI
flog_mem_dict    = dict()
slog_mem_dict    = dict()
mlog_mem_dict    = dict()
dlog_mem_dict    = dict()
trg_src_mem_dict = dict()
trg_msk_mem_dict = dict()


# Utility functions
def toInt(arg):
    if(re.match("^0x[0-9a-f]+$",arg) != None):
        return int(arg,16)
    elif(re.match("^[0]+b[0-1]+$",arg) != None):
        bin_arg = arg.replace("0b","")
        bin_arg = bin_arg.replace("b","")
        return int(bin_arg,2)
    elif(re.match("^[0-9]+$",arg)):
        return int(arg,10)
    elif(re.match("^[a-zA-Z]{1,1}$",arg)):
        return ord(arg)
    else:
        return -1

# Clear functions for dictionaries
def clearFlogMemDict():
    global flog_mem_dict
    flog_mem_dict.clear()

    # The first element is the Filter Entry.
    flog_mem_dict[0] = ["FTR", "-","-","N/A","N/A"]
    for i in range(512):        
        flog_mem_dict[i+1] = [str(i), "-","-","-","-"]

def clearSlogMemDict():
    global slog_mem_dict
    slog_mem_dict.clear()

    # The first element is the Filter Entry.
    slog_mem_dict[0] = ["FTR", "-","-","N/A","N/A"]
    for i in range(512):        
        slog_mem_dict[i+1] = [str(i), "-","-","-","-"]

def clearMlogMemDict():
    global mlog_mem_dict
    mlog_mem_dict.clear()

    # The first element is the Filter Entry.
    mlog_mem_dict[0] = ["FTR", "-","-","N/A","N/A"]
    for i in range(512):        
        mlog_mem_dict[i+1] = [str(i), "-","-","-","-"]

def clearDlogMemDict():
    global dlog_mem_dict
    dlog_mem_dict.clear()

    for i in range(256):        
        dlog_mem_dict[i] = [str(i), "-","-","-"]

def clearTrgSrcMemDict():
    global trg_src_mem_dict
    trg_src_mem_dict.clear()
        
    trg_src_mem_dict[0] = ["Value",  "-","-","-","-","-","-","-","-","-","N/A","N/A","-"]
    trg_src_mem_dict[1] = ["Status", "-","-","-","-","-","-","-","-","-","-","-","-"]

def clearTrgMskMemDict():
    global trg_msk_mem_dict
    trg_msk_mem_dict.clear()
        
    trg_msk_mem_dict[0] = ["Mask",  "-","-","-","-","-","-","-"]
    trg_msk_mem_dict[1] = ["Match", "N/A","N/A","N/A","-","-","-","N/A"]

def clearAll():
    clearFlogMemDict()
    clearSlogMemDict()
    clearMlogMemDict()
    clearDlogMemDict()
    clearTrgSrcMemDict()
    clearTrgMskMemDict()


#--- End of Dictionaries---


#------------------- Utilities -------------------

# This function refresh all dictionaries content
def refresh():
    getFlogMem()
    getFlogFtr()
    getSlogMem()
    getSlogFtr()
    getMlogMem()
    getMlogFtr()
    getDlogMem()
    getTrgSrcData()
    getTrgMskData()


# This function prints all dictionaries, it is used in console version
def dumpValues():
    printDict(flog_mem_dict)
    printDict(slog_mem_dict)
    printDict(mlog_mem_dict)
    printDict(dlog_mem_dict)
    printDict(trg_src_mem_dict)
    printDict(trg_msk_mem_dict)


# This utility prints dictionary, it is used in console version
def printDict(dct):
    keys = dct.keys()
    keys.sort()
    for key in keys:
        print (dct[key])

def printError(errStr):
    globals()["lastError"] = errStr
    if not GUImode:
        print (errStr)

def getLastError():
    return globals()["lastError"]

def checkSlot():
    global isSlotSet
    if(not isSlotSet):
        printError("ERROR: Set the slot first")
        return False

    return True

def checkState():
    if(checkSlot()):
        return True

    return False

def pBHex(buf,id):
    var = CAP.phex(buf.retrieveRead(id))
    return var

def toHex(var):
    var_str = re.sub("[lL]","",hex(var))
    return var_str

def evsSetRsrc(rsrcName="NullResourceGroup"):
    rsrc = TesterBus.Resource(rsrcName)
    Thctl_Reg.setResource(rsrc)
    return True


def evsCreateRsrcGroup(rsrcName, rsrcNameArr):
    rsrc = TesterBus.Resource("NullResourceGroup")
    rsrc.createResourceGroup(rsrcName, rsrcNameArr)
    return True


#----------------End Utilities -------------------

#-------------------------------------------------
#
#                Get Functions
#
#-------------------------------------------------
# Reading data for 'EVSW Fail Log' table
def getFlogMem():

    clearFlogMemDict()
    global flog_mem_dict
    
    Thctl_Reg.write (Evsw_Segment.FLOG_P, 0 | Evsw_Segment.FLOG_P_ADR_WE)
    for i in range(512):
        flog_rd0 = Thctl_Reg.read  (Evsw_Segment.FLOG) & 0xFFFFFFFF
        flog_rd1 = Thctl_Reg.read  (Evsw_Segment.FLOG) & 0x800000FF
        flog_rd2 = Thctl_Reg.read  (Evsw_Segment.FLOG) & 0x3FFFFFF
        flog_rd3 = Thctl_Reg.read  (Evsw_Segment.FLOG) & 0x0
        
        f1      = (flog_rd1 & 0xFF) << 12 | (flog_rd0 & 0xFFF00000) >> 20 
        f0      = (flog_rd0 & 0xFFFFF)
        end_bit = (flog_rd1 & 0x80000000) >> 31
        rtc     = flog_rd2
        flog_mem_dict[i+1] = [str(i),toHex(f1),toHex(f0),end_bit,toHex(rtc)]
    
    return flog_mem_dict

def getFlogFtr():
    global flog_mem_dict
    
    Thctl_Reg.write (Evsw_Segment.FLOGFTR_P, 0)
    flogftr_rd0 = Thctl_Reg.read  (Evsw_Segment.FLOGFTR) & Evsw_Segment.FLOGFTR_DAT
    flogftr_rd1 = Thctl_Reg.read  (Evsw_Segment.FLOGFTR) & Evsw_Segment.FLOGFTR_DAT
    
    f1 = (flogftr_rd1 & 0xFF) << 12 | (flogftr_rd0 & 0xFFF00000) >> 20 
    f0 = (flogftr_rd0 & 0xFFFFF)
    
    flog_mem_dict[0] = ["FTR",toHex(f1),toHex(f0),"N/A","N/A"]
    
    return flog_mem_dict
    
# Reading data for 'EVSW Slave Event Log' table
def getSlogMem():

    clearSlogMemDict()
    global slog_mem_dict
    
    Thctl_Reg.write (Evsw_Segment.SLOG_P, 0 | Evsw_Segment.SLOG_P_ADR_WE)
    for i in range(512):
        slog_rd0 = Thctl_Reg.read  (Evsw_Segment.SLOG) & Evsw_Segment.SLOG_DAT
        slog_rd1 = Thctl_Reg.read  (Evsw_Segment.SLOG) & Evsw_Segment.SLOG_DAT
        slog_rd2 = Thctl_Reg.read  (Evsw_Segment.SLOG) & 0x8000000F
        slog_rd3 = Thctl_Reg.read  (Evsw_Segment.SLOG) & 0x03FFFFFF
        
        slv_ev  = slog_rd1 << 32 | slog_rd0
        slv_opc = slog_rd2 & 0xF
        end_bit = (slog_rd2 & 0x80000000) >> 31
        rtc     = slog_rd3
        
        slog_mem_dict[i+1] = [str(i),toHex(slv_ev),toHex(slv_opc),end_bit,toHex(rtc)]
        
    return slog_mem_dict

def getSlogFtr():
    global slog_mem_dict
    
    Thctl_Reg.write (Evsw_Segment.SLOGFTR_P, 0)
    slogftr_rd0 = Thctl_Reg.read  (Evsw_Segment.SLOGFTR) & Evsw_Segment.SLOGFTR_DAT
    slogftr_rd1 = Thctl_Reg.read  (Evsw_Segment.SLOGFTR) & Evsw_Segment.SLOGFTR_DAT
    slogftr_rd2 = Thctl_Reg.read  (Evsw_Segment.SLOGFTR) & 0xF
    slv_ev_ftr = slogftr_rd1 << 32 | slogftr_rd0
    
    slog_mem_dict[0] = ["FTR",toHex(slv_ev_ftr),toHex(slogftr_rd2),"N/A","N/A"]
    
    return slog_mem_dict
    
    
# Reading data for 'EVSW Master Event Log' table
def getMlogMem():

    clearMlogMemDict()
    global mlog_mem_dict

    Thctl_Reg.write (Evsw_Segment.MLOG_P, 0 | Evsw_Segment.MLOG_P_ADR_WE)
    for i in range(512):
        mlog_rd0 = Thctl_Reg.read  (Evsw_Segment.MLOG) & Evsw_Segment.MLOG_DAT
        mlog_rd1 = Thctl_Reg.read  (Evsw_Segment.MLOG) & Evsw_Segment.MLOG_DAT
        mlog_rd2 = Thctl_Reg.read  (Evsw_Segment.MLOG) & 0x8000003F
        mlog_rd3 = Thctl_Reg.read  (Evsw_Segment.MLOG) & 0x03FFFFFF
        
        mstr_ev  = mlog_rd1 << 32 | mlog_rd0
        mstr_opc = mlog_rd2 & 0x3F
        end_bit  = (mlog_rd2 & 0x80000000) >> 31
        rtc      = mlog_rd3
        
        mlog_mem_dict[i+1] = [str(i),toHex(mstr_ev),toHex(mstr_opc),end_bit,toHex(rtc)]
    
    return mlog_mem_dict

def getMlogFtr():
    global mlog_mem_dict
    
    Thctl_Reg.write (Evsw_Segment.MLOGFTR_P, 0)
    mlogftr_rd0 = Thctl_Reg.read  (Evsw_Segment.MLOGFTR) & Evsw_Segment.MLOGFTR_DAT
    mlogftr_rd1 = Thctl_Reg.read  (Evsw_Segment.MLOGFTR) & Evsw_Segment.MLOGFTR_DAT
    mlogftr_rd2 = Thctl_Reg.read  (Evsw_Segment.MLOGFTR) & 0x3F
    mstr_ev = mlogftr_rd1 << 32 | mlogftr_rd0
    
    mlog_mem_dict[0] = ["FTR",toHex(mstr_ev),toHex(mlogftr_rd2),"N/A","N/A"]
    
    return mlog_mem_dict

# Reading data for 'EVSW DONE Flag Log' table
def getDlogMem():

    clearDlogMemDict()
    global dlog_mem_dict
    
    Thctl_Reg.write (Evsw_Segment.DONE_FLAG_P, 0)
    Thctl_Reg.write (Evsw_Segment.DONE_CSR, 0 | Evsw_Segment.DONE_CSR_ADR_WE)
    for i in range(256):
        done_flg_rd = Thctl_Reg.read (Evsw_Segment.DONE_FLAG) & Evsw_Segment.DONE_FLAG_DAT
        done_msk_rd = Thctl_Reg.read (Evsw_Segment.DONE_MSK) & (Evsw_Segment.DONE_MSK_TYPE | Evsw_Segment.DONE_MSK_EN)
        
        done_msk = done_msk_rd & Evsw_Segment.DONE_MSK_EN
        done_typ = (done_msk_rd & Evsw_Segment.DONE_MSK_TYPE) >> Evsw_Segment.DONE_MSK_TYPE_OFFSET
        
        dlog_mem_dict[i] = [str(i), toHex(done_flg_rd),toHex(done_msk),done_typ]
        
    return dlog_mem_dict

# Reading data for 'EVSW Trigger Source' table
def getTrgSrcData():

    clearTrgSrcMemDict()
    global trg_src_mem_dict
    
    ltrg_csr_rd    = Thctl_Reg.read (Evsw_Segment.LTRG_CSR)
    ltrg_ho_rd     = Thctl_Reg.read (Evsw_Segment.LTRG_HO)
    ltrg_fmsk_rd   = Thctl_Reg.read (Evsw_Segment.LTRG_FMSK)
    
    log_en = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_LOG_EN) >> Evsw_Segment.LTRG_CSR_LOG_EN_OFFSET
    cap_size = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_CAP_SIZE) >> Evsw_Segment.LTRG_CSR_CAP_SIZE_OFFSET
    trg_fen = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRG_FEN) >> Evsw_Segment.LTRG_CSR_TRG_FEN_OFFSET
    trg_een = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRG_EEN) >> Evsw_Segment.LTRG_CSR_TRG_EEN_OFFSET
    trg_cen = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRG_CEN) >> Evsw_Segment.LTRG_CSR_TRG_CEN_OFFSET
    trg_men = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRG_MEN) >> Evsw_Segment.LTRG_CSR_TRG_MEN_OFFSET
    trg_mcen = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRG_MCEN) >> Evsw_Segment.LTRG_CSR_TRG_MCEN_OFFSET
    trg_aen = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRG_AEN) >> Evsw_Segment.LTRG_CSR_TRG_AEN_OFFSET
    
    trigF = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRIGF) >> Evsw_Segment.LTRG_CSR_TRIGF_OFFSET
    trigE = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRIGE) >> Evsw_Segment.LTRG_CSR_TRIGE_OFFSET
    trigC = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRIGC) >> Evsw_Segment.LTRG_CSR_TRIGC_OFFSET
    trigM = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRIGM) >> Evsw_Segment.LTRG_CSR_TRIGM_OFFSET
    trigMC = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRIGMC) >> Evsw_Segment.LTRG_CSR_TRIGMC_OFFSET
    trigA = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRIGA) >> Evsw_Segment.LTRG_CSR_TRIGA_OFFSET
    
    triggered = (ltrg_csr_rd & Evsw_Segment.LTRG_CSR_TRIGGERED) >> Evsw_Segment.LTRG_CSR_TRIGGERED_OFFSET
    
    trg_cnt = (ltrg_ho_rd & Evsw_Segment.LTRG_HO_TRG_COUNT) >> Evsw_Segment.LTRG_HO_TRG_COUNT_OFFSET
    trg_hold_off = (ltrg_ho_rd & Evsw_Segment.LTRG_HO_TRG_HOLD_OFF) >> Evsw_Segment.LTRG_HO_TRG_HOLD_OFF_OFFSET
    
    trg_en = (ltrg_fmsk_rd & Evsw_Segment.LTRG_FMSK_EN) >> Evsw_Segment.LTRG_FMSK_EN_OFFSET
    
    trg_src_mem_dict[0] = ["Value",  log_en,cap_size,trg_fen,trg_een,trg_cen,trg_men,trg_mcen,trg_aen,trg_en,"N/A","N/A",trg_hold_off]
    trg_src_mem_dict[1] = ["Status", "-","-",trigF,trigE,trigC,trigM,trigMC,trigA,"-",triggered,trg_cnt,"-"]
    
    return trg_src_mem_dict

# Reading data for 'EVSW Trigger Mask/Match' table
def getTrgMskData():

    clearTrgMskMemDict()
    global trg_msk_mem_dict
    
    ltrg_fmsk_rd  = Thctl_Reg.read (Evsw_Segment.LTRG_FMSK)
    ltrg_emsk_rd  = Thctl_Reg.read (Evsw_Segment.LTRG_EMSK)
    ltrg_cmsk_rd  = Thctl_Reg.read (Evsw_Segment.LTRG_CMSK)
    
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK_P, 0)
    ltrg_mmsk_rd0 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK)
    ltrg_mmsk_rd1 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK)
    ltrg_mmsk_rd2 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK)
    ltrg_mmsk_rd3 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK)
    
    ltrg_mcmsk_rd = Thctl_Reg.read (Evsw_Segment.LTRG_MCMSK)
    
    ltrg_smsk_rd  = Thctl_Reg.read (Evsw_Segment.LTRG_SMSK)
    
    f1_msk = (ltrg_fmsk_rd & 0x2) >> 1
    f0_msk = (ltrg_fmsk_rd & 0x1)
    slt_ev_msk = (ltrg_emsk_rd & Evsw_Segment.LTRG_EMSK_MSK) >> Evsw_Segment.LTRG_EMSK_MSK_OFFSET
    slt_opc_msk = (ltrg_cmsk_rd & Evsw_Segment.LTRG_CMSK_MSK) >> Evsw_Segment.LTRG_CMSK_MSK_OFFSET
    slt_opc_match = (ltrg_cmsk_rd & Evsw_Segment.LTRG_CMSK_VAL) >> Evsw_Segment.LTRG_CMSK_VAL_OFFSET
    
    mstr_ev_msk0 = (ltrg_mmsk_rd0 & Evsw_Segment.LTRG_MMSK_MSK) >> Evsw_Segment.LTRG_MMSK_MSK_OFFSET
    mstr_ev_msk1 = (ltrg_mmsk_rd1 & Evsw_Segment.LTRG_MMSK_MSK) >> Evsw_Segment.LTRG_MMSK_MSK_OFFSET
    mstr_ev_msk2 = (ltrg_mmsk_rd2 & Evsw_Segment.LTRG_MMSK_MSK) >> Evsw_Segment.LTRG_MMSK_MSK_OFFSET
    mstr_ev_msk3 = (ltrg_mmsk_rd3 & Evsw_Segment.LTRG_MMSK_MSK) >> Evsw_Segment.LTRG_MMSK_MSK_OFFSET
    mstr_ev_msk  = (mstr_ev_msk3 << 48) | (mstr_ev_msk2 << 32) | (mstr_ev_msk1 << 16) | mstr_ev_msk0
    
    mstr_ev_match0 = (ltrg_mmsk_rd0 & Evsw_Segment.LTRG_MMSK_VAL) >> Evsw_Segment.LTRG_MMSK_VAL_OFFSET
    mstr_ev_match1 = (ltrg_mmsk_rd1 & Evsw_Segment.LTRG_MMSK_VAL) >> Evsw_Segment.LTRG_MMSK_VAL_OFFSET
    mstr_ev_match2 = (ltrg_mmsk_rd2 & Evsw_Segment.LTRG_MMSK_VAL) >> Evsw_Segment.LTRG_MMSK_VAL_OFFSET
    mstr_ev_match3 = (ltrg_mmsk_rd3 & Evsw_Segment.LTRG_MMSK_VAL) >> Evsw_Segment.LTRG_MMSK_VAL_OFFSET
    mstr_ev_match  = (mstr_ev_match3 << 48) | (mstr_ev_match2 << 32) | (mstr_ev_match1 << 16) | mstr_ev_match0
    
    mstr_opc_msk = (ltrg_mcmsk_rd & Evsw_Segment.LTRG_MCMSK_MSK) >> Evsw_Segment.LTRG_MCMSK_MSK_OFFSET
    mstr_opc_match = (ltrg_mcmsk_rd & Evsw_Segment.LTRG_MCMSK_VAL) >> Evsw_Segment.LTRG_MCMSK_VAL_OFFSET
    
    estat_msk = ltrg_smsk_rd
    
    trg_msk_mem_dict[0] = ["Mask",  f1_msk,f0_msk,toHex(slt_ev_msk),toHex(slt_opc_msk),toHex(mstr_ev_msk),toHex(mstr_opc_msk),CAP.phex(estat_msk)]
    trg_msk_mem_dict[1] = ["Match", "N/A","N/A","N/A",toHex(slt_opc_match),toHex(mstr_ev_match),toHex(mstr_opc_match),"N/A"]

    return trg_msk_mem_dict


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
        busLst = instrObj.listRegisterBuss()
        reg0 = TesterBus.Register()

        __selectedCpid = 0
        __selectedCpix = 0
        __selectedCpin = 0
        if 'Seg0' in busLst:
            __isSeg0Error = False
            reg0.setRegisterBus(instrObj.getRegisterBus("Seg0"))
            __selectedSegment = 1

            if ("CPIn" in instrObj.listModules()):
                __selectedCpin = 1
                seg = s1
            elif ("CPId" in instrObj.listModules()):
                __selectedCpid = 1
                seg = ds1
            elif ("CPIx" in instrObj.listModules()):
                __selectedCpix = 1
                seg = xs1
            else:
                errMsg = 'CPI not found in Instrument'
                ret = False

            ret = True

        else:
            __isSeg0Error = True
            errMsg = 'Seg0 is absent for the slot ' + str(int(__selectedHwSlot))
            ret = False
            
        if len(busLst) > 0 and busLst[0] != '<NULL>' and busLst[0] != '0':
            segIdLst = []
            for bus in busLst :
                regBus = instrObj.getRegisterBus(bus)
                rBusId = regBus.getId()
                segIdLst.append(rBusId)
                rBusName = regBus.getName()
                segIdName[rBusId] = bus
                segNameId[slotName + bus] = rBusId
                segmentReg = TesterBus.Register()
                busReg = instrObj.getRegisterBus(bus)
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

        ret = False

    if ret:
        setSeg(__selectedSegment)

    return ret

#-------------------------------------------------
#
#                End Get Functions
#
#-------------------------------------------------

#-------------------------------------------------
#
#                Set Functions
#
#-------------------------------------------------

#-----------------Fail Log Functions--------------
# set the fail log filter value
def setF1logFtr(f1_ftr):
    if(not checkSlot()):
        return False
    
    Thctl_Reg.write (Evsw_Segment.FLOGFTR_P, 0 | Evsw_Segment.FLOG_P_ADR_WE)
    f0_ftr = Thctl_Reg.read (Evsw_Segment.FLOGFTR) & 0x000FFFFF

    Thctl_Reg.write (Evsw_Segment.FLOGFTR_P, 0 | Evsw_Segment.FLOG_P_ADR_WE)
    Thctl_Reg.write (Evsw_Segment.FLOGFTR, (f1_ftr & 0xFFF) << 20 | f0_ftr)
    Thctl_Reg.write (Evsw_Segment.FLOGFTR, (f1_ftr & 0xFF000) >> 12)
    
    getFlogFtr()
    return True

def setF0logFtr(f0_ftr):
    if(not checkSlot()):
        return False
    
    Thctl_Reg.write (Evsw_Segment.FLOGFTR_P, 0 | Evsw_Segment.FLOG_P_ADR_WE)
    f1_ftr = Thctl_Reg.read (Evsw_Segment.FLOGFTR) & 0xFFF00000

    Thctl_Reg.write (Evsw_Segment.FLOGFTR_P, 0 | Evsw_Segment.FLOG_P_ADR_WE)
    Thctl_Reg.write (Evsw_Segment.FLOGFTR, (f0_ftr & 0xFFFFF) | f1_ftr)
    
    getFlogFtr()
    return True

def setFlogClr():
    if(not checkSlot()):
        return False
    
    Thctl_Reg.write (Evsw_Segment.FLOG_P, 0)
    for i in range(2048):
        Thctl_Reg.write (Evsw_Segment.FLOG, 0)
    
    getFlogMem()
    return True
    
def setF1logMsk(f1_msk):
    if(not checkSlot()):
        return False
    
    fmsk = Thctl_Reg.read  (Evsw_Segment.LTRG_FMSK) & 0xFFD    
    Thctl_Reg.write (Evsw_Segment.LTRG_FMSK, (f1_msk & 0x1) << 1 | fmsk) 
    
    getTrgMskData()
    return True
    
def setF0logMsk(f0_msk):
    if(not checkSlot()):
        return False
    
    fmsk = Thctl_Reg.read  (Evsw_Segment.LTRG_FMSK) & 0xFFE    
    Thctl_Reg.write (Evsw_Segment.LTRG_FMSK, (f0_msk & 0x1) | fmsk) 
    
    getTrgMskData()
    return True

#-------------------------------------------------

#---------Slave Event Log Functions---------------

def setSlogFtr(ev_ftr):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.SLOGFTR_P, 0)
    Thctl_Reg.write (Evsw_Segment.SLOGFTR, ev_ftr & 0xFFFFFFFF)
    Thctl_Reg.write (Evsw_Segment.SLOGFTR, (ev_ftr >> 32) & 0xFFFFFFFF)

    getSlogFtr()
    return True

def setSlogClr():
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.SLOG_P, 0 | Evsw_Segment.SLOG_P_ADR_WE)
    for i in range(2048):
        Thctl_Reg.write (Evsw_Segment.SLOG, 0)
    
    getSlogMem()
    return True

def setSlotEvMsk(slt_msk):
    if(not checkSlot()):
        return False  

    Thctl_Reg.write (Evsw_Segment.LTRG_EMSK, slt_msk & Evsw_Segment.LTRG_EMSK_MSK)
    
    getTrgMskData()
    return True

def setSopcFtr(opc_ftr):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.SLOGFTR_P, 2)
    Thctl_Reg.write (Evsw_Segment.SLOGFTR, opc_ftr & 0xF)
    
    getSlogFtr()
    return True

def setSopcMsk(opc_msk):
    if(not checkSlot()):
        return False  
    
    cmsk_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CMSK) & 0xFFF
    Thctl_Reg.write (Evsw_Segment.LTRG_CMSK, (opc_msk & 0xFFF) << 16 | cmsk_rd)

    getTrgMskData()
    return True

def setSopcMatch(opc_match):
    if(not checkSlot()):
        return False  
    
    cmsk_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CMSK) & 0xFFF0000
    Thctl_Reg.write (Evsw_Segment.LTRG_CMSK, (opc_match & 0xFFF) | cmsk_rd)

    getTrgMskData()
    return True

#-------------------------------------------------

#---------Master Event Log Functions--------------

def setMlogFtr(ev_ftr):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.MLOGFTR_P, 0)
    Thctl_Reg.write (Evsw_Segment.MLOGFTR, ev_ftr & 0xFFFFFFFF)
    Thctl_Reg.write (Evsw_Segment.MLOGFTR, (ev_ftr >> 32) & 0xFFFFFFFF)

    getMlogFtr()
    return True

def setMlogClr():
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.MLOG_P, 0 | Evsw_Segment.MLOG_P_ADR_WE)
    for i in range(2048):
        Thctl_Reg.write (Evsw_Segment.MLOG, 0)
    
    getMlogMem()
    return True

def setMlogMsk(mmsk):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK_P, 0)
    mmsk_rd0 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF
    mmsk_rd1 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF
    mmsk_rd2 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF
    mmsk_rd3 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF

    mmsk0 = (mmsk >> 0 ) & 0xFF
    mmsk1 = (mmsk >> 16) & 0xFF
    mmsk2 = (mmsk >> 32) & 0xFF
    mmsk3 = (mmsk >> 48) & 0xFF
    
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK_P, 0)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, (mmsk0 << 16) | mmsk_rd0)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, (mmsk1 << 16) | mmsk_rd1)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, (mmsk2 << 16) | mmsk_rd2)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, (mmsk3 << 16) | mmsk_rd3)

    getTrgMskData()
    return True

def setMlogMatch(mmatch):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK_P, 0)
    mmsk_rd0 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF00
    mmsk_rd1 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF00
    mmsk_rd2 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF00
    mmsk_rd3 = Thctl_Reg.read (Evsw_Segment.LTRG_MMSK) & 0xFF00

    mmatch0 = (mmatch >> 0 ) & 0xFF
    mmatch1 = (mmatch >> 16) & 0xFF
    mmatch2 = (mmatch >> 32) & 0xFF
    mmatch3 = (mmatch >> 48) & 0xFF
    
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK_P, 0)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, mmatch0 | mmsk_rd0)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, mmatch1 | mmsk_rd1)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, mmatch2 | mmsk_rd2)
    Thctl_Reg.write (Evsw_Segment.LTRG_MMSK, mmatch3 | mmsk_rd3)
    
    getTrgMskData()
    return True

def setMopcFtr(mopc_ftr):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.MLOGFTR_P, 2)
    Thctl_Reg.write (Evsw_Segment.MLOGFTR, mopc_ftr & 0x3F)
    
    getMlogFtr()
    return True

def setMopcMsk(mopc_msk):
    if(not checkSlot()):
        return False  
    
    mcmsk_rd = Thctl_Reg.read (Evsw_Segment.LTRG_MCMSK) & 0xFFF
    Thctl_Reg.write (Evsw_Segment.LTRG_MCMSK, (mopc_msk & 0xFFF) << 16 | mcmsk_rd)

    getTrgMskData()
    return True

def setMopcMatch(mopc_match):
    if(not checkSlot()):
        return False  
    
    mcmsk_rd = Thctl_Reg.read (Evsw_Segment.LTRG_MCMSK) & 0xFFF0000
    Thctl_Reg.write (Evsw_Segment.LTRG_MCMSK, (mopc_match & 0xFFF) | mcmsk_rd)

    getTrgMskData()
    return True


#-------------------------------------------------

#---------EV STATUS mask functions----------------
def setEStatMsk(estat_msk):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.LTRG_SMSK, estat_msk)
    
    getTrgMskData()
    return True

#-------------------------------------------------

#--------------------Log functions----------------
def setLogEn(en):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, (en & 0x1) | Evsw_Segment.LTRG_CSR_LOG_EN_WE)
    
    getTrgSrcData()
    return True

def setLogCapSize(size):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, \
                     ((size << Evsw_Segment.LTRG_CSR_CAP_SIZE_OFFSET) & Evsw_Segment.LTRG_CSR_CAP_SIZE) | \
                     Evsw_Segment.LTRG_CSR_CAP_SIZE_WE)
    
    getTrgSrcData()
    return True
#-------------------------------------------------

#--------------------Trigger functions------------
def setTrgSltFail(value):
    if(not checkSlot()):
        return False  
    
    ltrg_csr_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CSR) & 0x7C0000
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, \
                     (value & 0x1) << Evsw_Segment.LTRG_CSR_TRG_FEN_OFFSET | ltrg_csr_rd | \
                     Evsw_Segment.LTRG_CSR_TRG_TYP_WE)
    
    getTrgSrcData()
    return True

def setTrgSltEv(value):
    if(not checkSlot()):
        return False  
    
    ltrg_csr_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CSR) & 0x7A0000
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, \
                     (value & 0x1) << Evsw_Segment.LTRG_CSR_TRG_EEN_OFFSET | ltrg_csr_rd | \
                     Evsw_Segment.LTRG_CSR_TRG_TYP_WE)
    
    getTrgSrcData()
    return True

def setTrgSltCpuOpc(value):
    if(not checkSlot()):
        return False  
    
    ltrg_csr_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CSR) & 0x760000
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, \
                     (value & 0x1) << Evsw_Segment.LTRG_CSR_TRG_CEN_OFFSET | ltrg_csr_rd | \
                     Evsw_Segment.LTRG_CSR_TRG_TYP_WE)
    
    getTrgSrcData()
    return True

def setTrgMstrEv(value):
    if(not checkSlot()):
        return False  
    
    ltrg_csr_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CSR) & 0x6E0000
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, \
                     (value & 0x1) << Evsw_Segment.LTRG_CSR_TRG_MEN_OFFSET | ltrg_csr_rd | \
                     Evsw_Segment.LTRG_CSR_TRG_TYP_WE)
    
    getTrgSrcData()
    return True

def setTrgMstrCpuOpc(value):
    if(not checkSlot()):
        return False  
    
    ltrg_csr_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CSR) & 0x5E0000
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, \
                     (value & 0x1) << Evsw_Segment.LTRG_CSR_TRG_MCEN_OFFSET | ltrg_csr_rd | \
                     Evsw_Segment.LTRG_CSR_TRG_TYP_WE)
    
    getTrgSrcData()
    return True

def setTrgAuxSgl(value):
    if(not checkSlot()):
        return False  
    
    ltrg_csr_rd = Thctl_Reg.read (Evsw_Segment.LTRG_CSR) & 0x3E0000
    
    Thctl_Reg.write (Evsw_Segment.LTRG_CSR, \
                     (value & 0x1) << Evsw_Segment.LTRG_CSR_TRG_AEN_OFFSET | ltrg_csr_rd | \
                     Evsw_Segment.LTRG_CSR_TRG_TYP_WE)
    
    getTrgSrcData()
    return True

def setSltTrgEn(slot):
    if(not checkSlot()):
        return False  

    fmsk_rd = Thctl_Reg.read (Evsw_Segment.LTRG_FMSK) & Evsw_Segment.LTRG_FMSK_MSK
    Thctl_Reg.write (Evsw_Segment.LTRG_FMSK, \
                     slot << Evsw_Segment.LTRG_FMSK_EN_OFFSET | fmsk_rd)
    
    getTrgSrcData()
    return True

def setTrgHldOff(value):
    if(not checkSlot()):
        return False  

    Thctl_Reg.write (Evsw_Segment.LTRG_HO, value & Evsw_Segment.LTRG_HO_TRG_HOLD_OFF)
    
    getTrgSrcData()
    return True

#-------------------------------------------------

#---------------DONE Flag Log functions-----------

def setDoneMskEn(flagId, value):
    if(not checkSlot()):
        return False  

    Thctl_Reg.write (Evsw_Segment.DONE_CSR, \
                     flagId & Evsw_Segment.DONE_CSR_ADR | Evsw_Segment.DONE_CSR_ADR_WE)
    done_msk_rd = Thctl_Reg.read (Evsw_Segment.DONE_MSK) & Evsw_Segment.DONE_MSK_TYPE
  
    # set: DONE_OPC first, then DONE_MSK
    Thctl_Reg.write (Evsw_Segment.DONE_CSR, \
                     flagId & Evsw_Segment.DONE_CSR_ADR | Evsw_Segment.DONE_CSR_ADR_WE)
    Thctl_Reg.write (Evsw_Segment.DONE_OPC,  Evsw_Segment.DONE_OPC_OPC_WE |
                   (5 << Evsw_Segment.DONE_OPC_OPC_OFFSET) & Evsw_Segment.DONE_OPC_OPC | \
                   Evsw_Segment.DONE_OPC_ID_WE | value & Evsw_Segment.DONE_OPC_ID)
    Thctl_Reg.write (Evsw_Segment.DONE_CSR, \
                     flagId & Evsw_Segment.DONE_CSR_ADR | Evsw_Segment.DONE_CSR_ADR_WE)
    Thctl_Reg.write (Evsw_Segment.DONE_MSK,  value & Evsw_Segment.DONE_MSK_EN | done_msk_rd)
    
    getDlogMem()
    return True

def setDoneMskClr(flagId):
    if(not checkSlot()):
        return False  

    if (flagId == 'ALL'):
        Thctl_Reg.write (Evsw_Segment.DONE_CSR, Evsw_Segment.DONE_CSR_CLR)
        time.sleep(0.0000026)
    else:
        Thctl_Reg.write (Evsw_Segment.DONE_CSR, \
                         flagId &  Evsw_Segment.DONE_CSR_ADR | \
                         Evsw_Segment.DONE_CSR_ADR_WE)
        Thctl_Reg.write (Evsw_Segment.DONE_CSR, Evsw_Segment.DONE_CSR_CLR1)
    
    getDlogMem()
    return True

def setDoneTyp(flagId, value):
    if(not checkSlot()):
        return False  
    
    Thctl_Reg.write (Evsw_Segment.DONE_CSR, \
                     flagId & Evsw_Segment.DONE_CSR_ADR | Evsw_Segment.DONE_CSR_ADR_WE)
    done_msk_rd = Thctl_Reg.read (Evsw_Segment.DONE_MSK) & Evsw_Segment.DONE_MSK_EN
    
    Thctl_Reg.write (Evsw_Segment.DONE_CSR, \
                     flagId & Evsw_Segment.DONE_CSR_ADR | Evsw_Segment.DONE_CSR_ADR_WE)
    Thctl_Reg.write (Evsw_Segment.DONE_MSK,  \
                     (value << Evsw_Segment.DONE_MSK_TYPE_OFFSET) & Evsw_Segment.DONE_MSK_TYPE | \
                     done_msk_rd)
    getDlogMem()
    return True

#-------------------------------------------------

        
def setSlot(slotId):
    """
       Set Slot number
    """
    global isSlotSet

    global __userSelectedSlot, __selectedHwSlot
    if( slotId == 20 ):
        __selectedHwSlot = 30

    elif( slotId == 52 ):
        __selectedHwSlot = 62

    else:
        __selectedHwSlot = slotId

    __userSelectedSlot = __selectedHwSlot
    sn = "Slot"+str(__selectedHwSlot)

    try:
        if(not sn in TesterBus.Resource("AllSystemResources").listSlots()):
            printError("ERROR: Slot does not exist!")
            return False
    except:
        printError("Error getting slot list")
        return False

    
    isSlotSet = True
    
    return getSlot()

# Set Seg global variable to seg_num but first check if the slot is set,
# after that setSeg calls initFieldDict() and refresh() function
def setSeg(value):
    """
      Set Seg1/Seg2
    """
    global seg, __selectedSegment, reg,s1,s2,ds1,xs1
    global isSegSet
    __selectedSegment = value

    if ((value == 1) and (__selectedCpid == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = ds1
        __selectedSegment = 1

    elif ((value == 1) and (__selectedCpix == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = xs1
        __selectedSegment = 1

    elif ((value == 1) and (__selectedCpin == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment = 1

    elif ((value == 2) and (__selectedCpin == 1)):
        reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
        seg = s2
        __selectedSegment = 2

    else:
        reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        seg = s1
        __selectedSegment = 1


    isSegSet = True

    #refresh()
    return True

#-------------------------------------------------
#
#                End Set Functions
#
#-------------------------------------------------

# Use this function to refresh all data fields

#setSlot(20)
#init()
clearAll()
