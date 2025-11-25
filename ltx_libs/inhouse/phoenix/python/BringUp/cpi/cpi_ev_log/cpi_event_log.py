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

#import  cpi_event_log_gui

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
global Cpin_Segment

regAddrNameMap= {}

__selectedHwSlot = 30
__userSelectedSlot = 20
__selectedSegment = 1
__selectedCpid = 0
__selectedCpix = 0
__selectedCpin = 0

#Instrument Resource and Object Definition
Thctl_Reg    = None
Cpin_Segment = THCTL.SEG0.CPIN
instrThctl   = None



if __processTHCTL :

    reg0 = TesterBus.Register()
    reg     = TesterBus.Register()


    s0 = THCTL.SEG0.CPIN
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
        if  (("SDU3" not in lst[1]) & ("VTREF" not in lst[1])) :
            retLst.append(lst[0] + "." + lst[1])

    return retLst

isSlotSet = False
isSegSet  = False

global lastError
lastError = ''


errMsg = ''
#---Dictionaries for GUI---
# Don't show key in GUI
rx_event_log_mem_dict    = dict()
tx_event_log_mem_dict    = dict()
trg_src_mem_dict = dict()
trg_msk_mem_dict = dict()
rx_tx_ptr_mem_dict = dict()
rx_index_value = dict()
tx_index_value = dict()
#=======================================================================================
def log_init ( size=10, trg_rx=0, trg_tx=0,  tmsk=0, tval=0, fltr=0x3fff, nop=0, clr=1, glblo=0):
    
    #set log off
    Thctl_Reg.write( Cpin_Segment.ELOGTRG, Cpin_Segment.ELOGTRG_EN_WE )
    #set log filter
    Thctl_Reg.write( Cpin_Segment.ERXLOGFTR , fltr ) ## write log events only on non zero ec opc
    Thctl_Reg.write( Cpin_Segment.ETXLOGFTR , fltr ) ## write log events only on non zero ec opc
    #set log trigger
    Thctl_Reg.write( Cpin_Segment.ERXLTRG , tval ) ## trigger on log event 1 only
    Thctl_Reg.write( Cpin_Segment.ERXLTMSK , tmsk ) ## trigger on log events only
    Thctl_Reg.write( Cpin_Segment.ETXLTRG , tval ) ## trigger on log event 1 only
    Thctl_Reg.write( Cpin_Segment.ETXLTMSK , tmsk ) ## trigger on log events only
    #set log start address to 0
    Thctl_Reg.write( Cpin_Segment.ERXLOG_P, Cpin_Segment.ERXLOG_P_WADR_WE)
    Thctl_Reg.write( Cpin_Segment.ETXLOG_P, Cpin_Segment.ETXLOG_P_WADR_WE)
    #set log start
    if trg_rx : trg_rx = Cpin_Segment.ELOGTRG_TRGR_EN
    if trg_tx : trg_tx = Cpin_Segment.ELOGTRG_TRGT_EN
    if glblo : glblo  = Cpin_Segment.ELOGTRG_GBL
    if nop : nop = nop << Cpin_Segment.ELOGTRG_CRC_OFFSET
    Thctl_Reg.write( Cpin_Segment.ELOGTRG,  \
            Cpin_Segment.ELOGTRG_SEL_WE | glblo  | \
            Cpin_Segment.ELOGTRG_TRGT_WE | trg_rx | trg_tx  | \
            Cpin_Segment.ELOGTRG_NOP_WE | nop | \
            Cpin_Segment.ELOGTRG_EN_WE | Cpin_Segment.ELOGTRG_EN | \
            Cpin_Segment.ELOGTRG_CP_SZ_WE | (20 << Cpin_Segment.ELOGTRG_CP_SZ_OFFSET))
    '''
        #read to ensure completion
        rd_cmp(seg0, Cpin_Segment.ELOGTRG, \
                 Cpin_Segment.ELOGTRG_EN | \
                 (20 << Cpin_Segment.ELOGTRG_CP_SZ_OFFSET), \
                 Cpin_Segment.ELOGTRG_CP_SZ | Cpin_Segment.ELOGTRG_EN) # mask
    '''
    #print (" init done with cpin.elogtrg")
        

    return True


#=======================================================================================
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

def clearRXlogMemDict():
    global rx_event_log_mem_dict
    rx_event_log_mem_dict.clear()

    # The first element is the Filter Entry.
    rx_event_log_mem_dict[0] = ["FTR", "-","-","-","-","-","-","N/A","N/A"]
    for i in range(512):        
        rx_event_log_mem_dict[i+1] = [str(i), "-","-","-","-","-","-","-","-"]

def clearTXlogMemDict():
    global tx_event_log_mem_dict
    tx_event_log_mem_dict.clear()

    # The first element is the Filter Entry.
    tx_event_log_mem_dict[0] = ["FTR", "-","-","-","-","-","N/A","N/A"]
    for i in range(512):        
        tx_event_log_mem_dict[i+1] = [str(i), "-","-","-","-","-","-","-"]

def clearRXTXlogPtrDict():
    global rx_tx_ptr_mem_dict
    rx_tx_ptr_mem_dict.clear()

    rx_tx_ptr_mem_dict[0] = ["RX","-"," "," ","-"]
    rx_tx_ptr_mem_dict[1] = ["TX","-"," "," ","-"]


def clearTrgSrcMemDict():
    global trg_src_mem_dict
    trg_src_mem_dict.clear()
        
    trg_src_mem_dict[0] = ["Value",  "-","-","-","-","-","-"," ","-","-","N/A","-"]
    trg_src_mem_dict[1] = ["Status", "-","-","-","-","-","-"," ","-","-","-","-"]


def clearTrgMskMemDict():
    global trg_msk_mem_dict
    trg_msk_mem_dict.clear()
        
    trg_msk_mem_dict[0] = ["RX MASK","100",  "-","-","-","-","-","-"]
    trg_msk_mem_dict[1] = ["RX MATCH","101", "-","-","-","-","-","-"]
    trg_msk_mem_dict[2] = ["TX MASK","102",  "-","-","-","-","-","N/A"]
    trg_msk_mem_dict[3] = ["TX MATCH","103", "-","-","-","-","-","N/A"]

def clearAll():
    clearRXlogMemDict()
    clearTXlogMemDict()
    clearTrgSrcMemDict()
    clearTrgMskMemDict()
    clearRXTXlogPtrDict()

#--- End of Dictionaries---


#------------------- Utilities -------------------

# This function refresh all dictionaries content
def refresh():
    getRxEventLogMem()
    getRXlogFTR()
    getTxEventLogMem()
    getTXlogFTR()
    getTrgSrcData()
    getTrgMskData()
    getRXTXlogPtr()


# This function prints all dictionaries, it is used in console version
def dumpValues():
    printDict(rx_event_log_mem_dict)
    printDict(tx_event_log_mem_dict)
    printDict(trg_src_mem_dict)
    printDict(trg_msk_mem_dict)
    printDict(rx_tx_ptr_mem_dict)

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
    var_str = re.sub("[lL]","",'0x%0.2x' % var) #hex(var))
    
    #var_str =0x'%.2x' % var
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
# Reading data for 'CPIN Event Log' table
def getRxEventLogMem():

    clearRXlogMemDict()
    global rx_event_log_mem_dict
    global rx_index_value
    
    
        
    rx_ptr = Thctl_Reg.read(THCTL.SEG0.CPIN.ERXLOG_P)
    
    read_ptr_rx = (rx_ptr & THCTL.SEG0.CPIN.ERXLOG_P_ADR) >> THCTL.SEG0.CPIN.ERXLOG_P_ADR_OFFSET #ADR[9:0]
    
    j = read_ptr_rx >> 1

    for i in range(512):
        erxlog_rx=Thctl_Reg.read (THCTL.SEG0.CPIN.ERXLOG)  

        fail1_rxlog = (erxlog_rx & 0xe0000) >> 17  #DAT[17:19]
        fail0_rxlog = (erxlog_rx & 0x1c000) >> 14  #DAT[16:14]
        ev_rxlog = (erxlog_rx & 0xff)                   #DAT[7:0]
        opp_rxlog = (erxlog_rx & 0x3000) >> 12            #DAT[13:12]
        opc_rxlog = (erxlog_rx & 0xf00) >> 8          #DAT[11:8]
        err_rxlog = (erxlog_rx & 0x100000) >> 20  #DAT[20]

        erxlog_rx=Thctl_Reg.read (THCTL.SEG0.CPIN.ERXLOG)
          
        
        end_rxlog = (erxlog_rx & 0x80000000) >> 30      #DAT[31]
        rtc_rxlog = (erxlog_rx & 0x3ffffff) *10                 #DAT[25:0]
        
        rx_event_log_mem_dict[j+1] = [str(j),toHex(fail1_rxlog),toHex(fail0_rxlog),toHex(ev_rxlog),toHex(opp_rxlog),toHex(opc_rxlog),err_rxlog,end_rxlog,rtc_rxlog]
        
        if(end_rxlog>0):
            rx_index_value[i]=j
        else:
            rx_index_value[i]=0
    
            
        if j == 511:
            j = 0
        else:
            j += 1
        
        
    return rx_event_log_mem_dict

def getRXlogFTR():
    #clearRXlogMemDict()
    global rx_event_log_mem_dict
    
    erxlogftr_rx=Thctl_Reg.read (THCTL.SEG0.CPIN.ERXLOGFTR)

    fail1_rxlogftr = (erxlogftr_rx & 0xe0000) >> 17  #DAT[17:19]
    fail0_rxlogftr = (erxlogftr_rx & 0x1c000) >> 14  #DAT[16:14]
    ev_rxlogftr = (erxlogftr_rx & 0xff)                   #DAT[7:0]
    opp_rxlogftr = (erxlogftr_rx & 0x3000) >> 12            #DAT[13:12]
    opc_rxlogftr = (erxlogftr_rx & 0xf00) >> 8          #DAT{11:8]
    err_rxlogftr = (erxlogftr_rx & 0x100000) >> 20  #DAT[20]
    # end_rxlogftr = (erxllogftr_rx & 0x80000000) >> 30      #DAT[31]
    # rtc_rxlogftr = (erxllogftr_rx & 0x3ffffff)                  #DAT[25:0]

    rx_event_log_mem_dict[0] = ["FTR",toHex(fail1_rxlogftr),toHex(fail0_rxlogftr),toHex(ev_rxlogftr),toHex(opp_rxlogftr),toHex(opc_rxlogftr),err_rxlogftr,"N/A","N/A"]

    return rx_event_log_mem_dict
    
    
# Reading data for 'EVSW Master Event Log' table
def getTxEventLogMem():

    clearTXlogMemDict()
    global tx_event_log_mem_dict
    global tx_index_value
    
    tx_ptr = Thctl_Reg.read(THCTL.SEG0.CPIN.ETXLOG_P)

    read_ptr_tx = (tx_ptr & THCTL.SEG0.CPIN.ETXLOG_P_ADR) >> THCTL.SEG0.CPIN.ETXLOG_P_ADR_OFFSET #ADR[9:0]

    j = read_ptr_tx >> 1

    #Thctl_Reg.write (Cpin_Segment.ETXLOG_P, ((0x0 & Cpin_Segment.ETXLOG_P_ADR)<< Cpin_Segment.ETXLOG_P_ADR_OFFSET) |Cpin_Segment.ETXLOG_P_ADR_WE)   #Setting read pointer to zero

    for i in range(512):
        etxlog_tx=Thctl_Reg.read (THCTL.SEG0.CPIN.ETXLOG)

        fail1_txlog = (etxlog_tx & 0xe0000) >> 17  #DAT[17:19]
        fail0_txlog = (etxlog_tx & 0x1c000) >> 14  #DAT[16:14]
        ev_txlog = (etxlog_tx & 0xff)                   #DAT[7:0]
        opp_txlog = (etxlog_tx & 0x3000) >> 12            #DAT[13:12]
        opc_txlog = (etxlog_tx & 0xf00) >> 8          #DAT[11:8]

        etxlog_tx=Thctl_Reg.read (THCTL.SEG0.CPIN.ETXLOG)

        end_txlog = (etxlog_tx & 0x80000000) >> 30      #DAT[31]
        rtc_txlog = (etxlog_tx & 0x3ffffff) *10         #DAT[25:0]

        tx_event_log_mem_dict[j+1] = [str(j),toHex(fail1_txlog),toHex(fail0_txlog),toHex(ev_txlog),toHex(opp_txlog),toHex(opc_txlog),end_txlog,rtc_txlog]
        
        if(end_txlog>0):
            tx_index_value[i]=j
        else:
            tx_index_value[i]=0

        if j == 511:
            j = 0
        else:
            j += 1

    
    return tx_event_log_mem_dict

def getTXlogFTR():
    #clearTXlogMemDict()
    global tx_event_log_mem_dict
    
    
    etxlogftr_tx=Thctl_Reg.read (THCTL.SEG0.CPIN.ETXLOGFTR)

    fail1_txlogftr = (etxlogftr_tx & 0xe0000) >> 17  #DAT[17:19]
    fail0_txlogftr = (etxlogftr_tx & 0x1c000) >> 14  #DAT[16:14]
    ev_txlogftr = (etxlogftr_tx & 0xff)                   #DAT[7:0]
    opp_txlogftr = (etxlogftr_tx & 0x3000) >> 12            #DAT[13:12]
    opc_txlogftr = (etxlogftr_tx & 0xf00) >> 8         #DAT[11:8]
    #end_txlogftr = (etxllogftr_tx & 0x80000000) >> 30      #DAT[31]
    # rtc_txlogftr = (etxllogftr_tx & 0x3ffffff)                  #DAT[25:0]

    tx_event_log_mem_dict[0] = ["FTR",toHex(fail1_txlogftr),toHex(fail0_txlogftr),toHex(ev_txlogftr),toHex(opp_txlogftr),toHex(opc_txlogftr),"N/A","N/A"]

    return tx_event_log_mem_dict
# Reading data for 'CPIN Trigger Source' table
def getTrgSrcData():

    clearTrgSrcMemDict()
    global trg_src_mem_dict
    
    #Reading register content (Value)----------------------------------------------------------------------------------------------------------
    elogtrg   = Thctl_Reg.read(Cpin_Segment.ELOGTRG)
    elogtrg_ho  = Thctl_Reg.read(THCTL.SEG0.CPIN.ELTRG_HO) #Value in this feild indicate to wait this number of trigger before creating log
        
    


    #Writing register content (Value)--------------------------------------------------------------------------------------------------------
         
    
    #Extracting bits from register--(Status)-------------------------------------------------------------------
    log_en = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_EN) >> Cpin_Segment.ELOGTRG_EN_OFFSET
    cap_size = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_CP_SZ) >> Cpin_Segment.ELOGTRG_CP_SZ_OFFSET
    nop= (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_NOP) >> Cpin_Segment.ELOGTRG_NOP_OFFSET
    crc = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_CRC) >> Cpin_Segment.ELOGTRG_CRC_OFFSET
    gti = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_SEL) >> Cpin_Segment.ELOGTRG_SEL_OFFSET
    gto = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_GBL) >> Cpin_Segment.ELOGTRG_GBL_OFFSET
    thoff = (elogtrg_ho & THCTL.SEG0.CPIN.ELTRG_HO_TVAL) >> Cpin_Segment.ELTRG_HO_TVAL_OFFSET
    ten = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_TRGT_EN) >> Cpin_Segment.ELOGTRG_TRGT_EN_OFFSET
    ren = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_TRGR_EN) >> Cpin_Segment.ELOGTRG_TRGR_EN_OFFSET
    trig_rcvd = (elogtrg & THCTL.SEG0.CPIN.ELOGTRG_TRG) >> Cpin_Segment.ELOGTRG_TRG_OFFSET

    trg_src_mem_dict[0] = ["Value", log_en,cap_size,ten,ren,nop,crc," ",gti,gto,"N/A",thoff]
    trg_src_mem_dict[1] = ["Status", "-","-","-","-","-","-"," ","-","-",trig_rcvd,"-"]
    
    return trg_src_mem_dict


# Reading data for 'CPIN Trigger Mask/Match' table
def getTrgMskData():

    clearTrgMskMemDict()
    global trg_msk_mem_dict
    
    #Rerading data from register (RX MASK/MATCH and TX MASK/MATCH)---------------------------------------------------------------------------
    erxltmsk_rx_mask= Thctl_Reg.read(THCTL.SEG0.CPIN.ERXLTMSK)  #RX MASK 
    erxltrg_rx_match= Thctl_Reg.read(THCTL.SEG0.CPIN.ERXLTRG)  #RX MATCH

    etxltmsk_tx_mask=Thctl_Reg.read(THCTL.SEG0.CPIN.ETXLTMSK) #TX MASK
    etxltrg_tx_match=Thctl_Reg.read(THCTL.SEG0.CPIN.ETXLTRG)  #TX MATCH
  
    #Extracting bits from register (RX MASK/MATCH)------------------------------------------------------------------------------
    fail1_rx = (erxltmsk_rx_mask & 0xe0000) >> 17  #DAT[17:19]
    fail0_rx = (erxltmsk_rx_mask & 0x1c000) >> 14  #DAT[16:14]
    ev_rx = (erxltmsk_rx_mask & 0xff)                 #DAT[7:0]
    opp_rx = (erxltmsk_rx_mask & 0x3000) >> 12        #DAT[13:12]
    opc_rx = (erxltmsk_rx_mask & 0xf00) >> 8        #DAT[11:8]
    rxerr_rx = (erxltmsk_rx_mask & 0x100000) >> 20 #DAT[20]
    
    fail1_match_rx = (erxltrg_rx_match & 0xe0000) >> 17  #DAT[17:19]
    fail0_match_rx = (erxltrg_rx_match & 0x1c000) >> 14  #DAT[16:14]
    ev_match_rx = (erxltrg_rx_match & 0xff)              #DAT[7:0]
    opp_match_rx = (erxltrg_rx_match & 0x3000) >> 12       #DAT[13:12]
    opc_match_rx = (erxltrg_rx_match & 0xf00) >> 8     #DAT[11:8]
    rxerr_match_rx = (erxltrg_rx_match & 0x100000) >> 20  #DAT[20]

    #Extracting bits from register (TX MASK/MATCH)--------------------------------------------------------
    fail1_tx = (etxltmsk_tx_mask & 0xe0000) >> 17  #DAT[17:19]
    fail0_tx = (etxltmsk_tx_mask & 0x1c000) >> 14  #DAT[16:14]
    ev_tx = (etxltmsk_tx_mask & 0xff)              #DAT[7:0]
    opp_tx = (etxltmsk_tx_mask & 0x3000) >> 12       #DAT[13:12]
    opc_tx = (etxltmsk_tx_mask & 0xf00) >> 8     #DAT[11:8]
    # rxerr_tx = (etxltmsk_tx_mask & 0x10000) >> 19  #DAT[20]

    fail1_match_tx = (etxltrg_tx_match & 0xe0000) >> 17  #DAT[17:19]
    fail0_match_tx = (etxltrg_tx_match & 0x1c000) >> 14  #DAT[16:14]
    ev_match_tx = (etxltrg_tx_match & 0xff)              #DAT[7:0]
    opp_match_tx = (etxltrg_tx_match & 0x3000) >> 12       #DAT[13:12]
    opc_match_tx = (etxltrg_tx_match & 0xf00) >> 8     #DAT[11:8]
    # rxerr_match_tx = (etxltrg_tx_match & 0x10000) >> 19  #DAT[20]

    
    trg_msk_mem_dict[0] = ["RX MASK",100, fail1_rx, fail0_rx,toHex(ev_rx),toHex(opp_rx),toHex(opc_rx),toHex(rxerr_rx)]
    trg_msk_mem_dict[1] = ["RX MATCH",101, fail1_match_rx, fail0_match_rx,toHex(ev_match_rx),toHex(opp_match_rx),toHex(opc_match_rx),toHex(rxerr_match_rx)]
        
    trg_msk_mem_dict[2] = ["TX MASK",102, fail1_tx, fail0_tx,toHex(ev_tx),toHex(opp_tx),toHex(opc_tx),"N/A"]
    trg_msk_mem_dict[3] = ["TX MATCH",103, fail1_match_tx, fail0_match_tx,toHex(ev_match_tx),toHex(opp_match_tx),toHex(opc_match_tx),"N/A"]
    return trg_msk_mem_dict


# Reading data for 'RX/TX read write pointer' 

#==========================================================================================
def getRXTXlogPtr():
    clearRXTXlogPtrDict()
    global rx_tx_ptr_mem_dict    
    
    rx_ptr = Thctl_Reg.read(THCTL.SEG0.CPIN.ERXLOG_P)
    
    read_ptr_rx = (rx_ptr & THCTL.SEG0.CPIN.ERXLOG_P_ADR) >> THCTL.SEG0.CPIN.ERXLOG_P_ADR_OFFSET #ADR[9:0]
    write_ptr_rx = (rx_ptr & THCTL.SEG0.CPIN.ERXLOG_P_WADR) >> THCTL.SEG0.CPIN.ERXLOG_P_WADR_OFFSET #WADR[24:16]
    
    tx_ptr = Thctl_Reg.read(THCTL.SEG0.CPIN.ETXLOG_P)
    
    read_ptr_tx = (tx_ptr & THCTL.SEG0.CPIN.ETXLOG_P_ADR) >> THCTL.SEG0.CPIN.ETXLOG_P_ADR_OFFSET #ADR[9:0]
    write_ptr_tx = (tx_ptr & THCTL.SEG0.CPIN.ETXLOG_P_WADR) >> THCTL.SEG0.CPIN.ETXLOG_P_WADR_OFFSET  #WADR[24:16]
    
    rx_tx_ptr_mem_dict[0]=["RX",toHex(read_ptr_rx),toHex(write_ptr_rx)]
    rx_tx_ptr_mem_dict[1]=["TX",toHex(read_ptr_tx),toHex(write_ptr_tx)]
    
    return rx_tx_ptr_mem_dict


#==========================================================================================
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
#=======================================Trigger Source================================================================
def setLogEn(en):
    if(not checkSlot()):
        return False  
    
    
    Thctl_Reg.write (Cpin_Segment.ELOGTRG, (en) | Cpin_Segment.ELOGTRG_EN_WE)

    getTrgSrcData()
    return True

def setLogCapSize(size):
    if(not checkSlot()):
        return False  
    
    
    Thctl_Reg.write(Cpin_Segment.ELOGTRG, ((size << Cpin_Segment.ELOGTRG_CP_SZ_OFFSET) & Cpin_Segment.ELOGTRG_CP_SZ) | Cpin_Segment.ELOGTRG_CP_SZ_WE)     
    
    getTrgSrcData()
    return True

def setLogTEN(ten_val):
    if(not checkSlot()):
        return False
    
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ELOGTRG) & ~0x200000
    Thctl_Reg.write (Cpin_Segment.ELOGTRG, (((ten_val << Cpin_Segment.ELOGTRG_TRGT_EN_OFFSET) & 0x200000 ) | tmp_reg_rd) | Cpin_Segment.ELOGTRG_TRGT_WE)

    #Thctl_Reg.write(Cpin_Segment.ELOGTRG, ((tx_val << Cpin_Segment.ELOGTRG_TRGT_EN_OFFSET) & Cpin_Segment.ELOGTRG_TRGT_EN) | Cpin_Segment.ELOGTRG_TRGT_WE)


    getTrgSrcData()
    return True


def setLogREN(ren_val):
    if(not checkSlot()):
        return False
    
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ELOGTRG) & ~0x100000
    Thctl_Reg.write (Cpin_Segment.ELOGTRG, (((ren_val << Cpin_Segment.ELOGTRG_TRGR_EN_OFFSET) & 0x100000 ) | tmp_reg_rd) | Cpin_Segment.ELOGTRG_TRGT_WE)

    #Thctl_Reg.write(Cpin_Segment.ELOGTRG, ((rx_val << Cpin_Segment.ELOGTRG_TRGR_EN_OFFSET) & Cpin_Segment.ELOGTRG_TRGR_EN) | Cpin_Segment.ELOGTRG_TRGT_WE)


    getTrgSrcData()
    return True


def setLogNOP(nop_val):
    if(not checkSlot()):
        return False

    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ELOGTRG) & ~0x40000       
    Thctl_Reg.write (Cpin_Segment.ELOGTRG, (((nop_val << Cpin_Segment.ELOGTRG_NOP_OFFSET) & 0x40000 ) | tmp_reg_rd) | Cpin_Segment.ELOGTRG_NOP_WE)

    # Thctl_Reg.write(Cpin_Segment.ELOGTRG, ((nop_val << Cpin_Segment.ELOGTRG_NOP_OFFSET) & Cpin_Segment.ELOGTRG_NOP) | Cpin_Segment.ELOGTRG_NOP_WE)


    getTrgSrcData()
    return True

        
def setLogCRC(crc_val):
    if(not checkSlot()):
        return False

    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ELOGTRG) & ~0x20000
    Thctl_Reg.write (Cpin_Segment.ELOGTRG, (((crc_val << Cpin_Segment.ELOGTRG_CRC_OFFSET) & 0x20000 ) | tmp_reg_rd) | Cpin_Segment.ELOGTRG_NOP_WE)

    # Thctl_Reg.write(Cpin_Segment.ELOGTRG, ((crc_val << Cpin_Segment.ELOGTRG_CRC_OFFSET) & Cpin_Segment.ELOGTRG_CRC) | Cpin_Segment.ELOGTRG_NOP_WE  )


    getTrgSrcData()
    return True
def setLogGTI(gti_val):
    if(not checkSlot()):
        return False

    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ELOGTRG) & ~0x4
    Thctl_Reg.write (Cpin_Segment.ELOGTRG, (((gti_val << Cpin_Segment.ELOGTRG_SEL_OFFSET) & 0x4) | tmp_reg_rd) | Cpin_Segment.ELOGTRG_SEL_WE)

   # Thctl_Reg.write(Cpin_Segment.ELOGTRG, ((gti_val << Cpin_Segment.ELOGTRG_SEL_OFFSET) & Cpin_Segment.ELOGTRG_SEL) | Cpin_Segment.ELOGTRG_SEL_WE)


    getTrgSrcData()
    return True


def setLogGTO(gto_val):
    if(not checkSlot()):
        return False

    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ELOGTRG) & ~0x8
    Thctl_Reg.write (Cpin_Segment.ELOGTRG, (((gto_val << Cpin_Segment.ELOGTRG_GBL_OFFSET) & 0x8) | tmp_reg_rd) | Cpin_Segment.ELOGTRG_SEL_WE)

    # Thctl_Reg.write(Cpin_Segment.ELOGTRG, ((gto_val << Cpin_Segment.ELOGTRG_GBL_OFFSET) & Cpin_Segment.ELOGTRG_GBL) | Cpin_Segment.ELOGTRG_SEL_WE)


    getTrgSrcData()
    return True

#NO WRITE FUNCTION FOR TRIG RCVD---ITS READ ONLY


def setLogTHOFF(holdoff_val):
    if(not checkSlot()):
        return False

    Thctl_Reg.write(Cpin_Segment.ELTRG_HO, ((holdoff_val << Cpin_Segment.ELTRG_HO_TVAL_OFFSET) & Cpin_Segment.ELTRG_HO_TVAL))


    getTrgSrcData()
    return True




#====================================Triger Mask/Match=========================================

#--------------------Trigger RX Mask------------
def setF1logMskRx(f1_rx_msk):
    if(not checkSlot()):
        return False

    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTMSK) & ~0xe0000
    Thctl_Reg.write (Cpin_Segment.ERXLTMSK, ((f1_rx_msk << 17) & 0xe0000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setF0logMskRx(f0_rx_msk):
    if(not checkSlot()):
        return False

    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTMSK) & ~0x1c000
    Thctl_Reg.write (Cpin_Segment.ERXLTMSK, ((f0_rx_msk << 14) & 0x1c000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setevlogMskRx(ev_rx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTMSK) & ~0xff
    Thctl_Reg.write (Cpin_Segment.ERXLTMSK, ((ev_rx_msk & 0xff)) | tmp_reg_rd)

    getTrgMskData()
    return True

def setopplogMskRx(opp_rx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTMSK) & ~0x3000
    Thctl_Reg.write (Cpin_Segment.ERXLTMSK, ((opp_rx_msk << 12) & 0x3000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setopclogMskRx(opc_rx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTMSK) & ~0xf00
    Thctl_Reg.write (Cpin_Segment.ERXLTMSK, ((opc_rx_msk << 8) & 0xf00) | tmp_reg_rd)

    getTrgMskData()
    return True

def setrxerrlogMskRx(rxerr_rx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTMSK) & ~0x100000
    Thctl_Reg.write (Cpin_Segment.ERXLTMSK, ((rxerr_rx_msk << 20) & 0x100000) | tmp_reg_rd)

    getTrgMskData()
    return True

#----Trigger RX Match------------------------
def setF1logMtcRx(f1_rx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTRG) & ~0xe0000
    Thctl_Reg.write (Cpin_Segment.ERXLTRG, ((f1_rx_mtc << 17) & 0xe0000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setF0logMtcRx(f0_rx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTRG) & ~0x1c000
    Thctl_Reg.write (Cpin_Segment.ERXLTRG, ((f0_rx_mtc << 14) & 0x1c000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setevlogMtcRx(ev_rx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTRG) & ~0xff
    Thctl_Reg.write (Cpin_Segment.ERXLTRG, ((ev_rx_mtc & 0xff)) | tmp_reg_rd)

    getTrgMskData()
    return True

def setopplogMtcRx(opp_rx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTRG) & ~0x3000
    Thctl_Reg.write (Cpin_Segment.ERXLTRG, ((opp_rx_mtc << 12) & 0x3000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setopclogMtcRx(opc_rx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTRG) & ~0xf00
    Thctl_Reg.write (Cpin_Segment.ERXLTRG, ((opc_rx_mtc << 8) & 0xf00) | tmp_reg_rd)

    getTrgMskData()
    return True

def setrxerrlogMtcRx(rxerr_rx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ERXLTRG) & ~0x100000
    Thctl_Reg.write (Cpin_Segment.ERXLTRG, ((rxerr_rx_mtc << 20) & 0x100000) | tmp_reg_rd)

    getTrgMskData()
    return True

#-----Trigger TX MASK----------------------
def setF1logMskTx(f1_tx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ETXLTMSK) & ~0xe0000
    Thctl_Reg.write (Cpin_Segment.ETXLTMSK, ((f1_tx_msk << 17) & 0xe0000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setF0logMskTx(f0_tx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ETXLTMSK) & ~0x1c000
    Thctl_Reg.write (Cpin_Segment.ETXLTMSK, ((f0_tx_msk << 14) & 0x1c000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setevlogMskTx(ev_tx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ETXLTMSK) & ~0xff
    Thctl_Reg.write (Cpin_Segment.ETXLTMSK, ((ev_tx_msk & 0xff)) | tmp_reg_rd)

    getTrgMskData()
    return True

def setopplogMskTx(opp_tx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_opptx = Thctl_Reg.read (Cpin_Segment.ETXLTMSK) & ~0x3000
    Thctl_Reg.write (Cpin_Segment.ETXLTMSK, ((opp_tx_msk << 12) & 0x3000) | tmp_reg_opptx)

    getTrgMskData()
    return True

def setopclogMskTx(opc_tx_msk):
    if(not checkSlot()):
        return False
    tmp_reg_opctx = Thctl_Reg.read (Cpin_Segment.ETXLTMSK) & ~0xf00
    Thctl_Reg.write (Cpin_Segment.ETXLTMSK, ((opc_tx_msk << 8) & 0xf00)| tmp_reg_opctx)

    getTrgMskData()
    return True

#-----Trigger TX MATCH---------------------------------------
def setF1logMtcTx(f1_tx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_f1tx = Thctl_Reg.read (Cpin_Segment.ETXLTRG) & ~0xe0000
    Thctl_Reg.write (Cpin_Segment.ETXLTRG, ((f1_tx_mtc << 17) & 0xe0000) | tmp_reg_f1tx)

    getTrgMskData()
    return True

def setF0logMtcTx(f0_tx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_f0tx = Thctl_Reg.read (Cpin_Segment.ETXLTRG) & ~0x1c000
    Thctl_Reg.write (Cpin_Segment.ETXLTRG, ((f0_tx_mtc << 14) & 0x1c000)| tmp_reg_f0tx)

    getTrgMskData()
    return True

def setevlogMtcTx(ev_tx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_evtx = Thctl_Reg.read (Cpin_Segment.ETXLTRG) & ~0xff
    Thctl_Reg.write (Cpin_Segment.ETXLTRG, ((ev_tx_mtc & 0xff))| tmp_reg_evtx)

    getTrgMskData()
    return True

def setopplogMtcTx(opp_tx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ETXLTRG) & ~0x3000
    Thctl_Reg.write (Cpin_Segment.ETXLTRG, ((opp_tx_mtc << 12) & 0x3000) | tmp_reg_rd)

    getTrgMskData()
    return True

def setopclogMtcTx(opc_tx_mtc):
    if(not checkSlot()):
        return False
    tmp_reg_rd = Thctl_Reg.read (Cpin_Segment.ETXLTRG) & ~0xf00
    Thctl_Reg.write (Cpin_Segment.ETXLTRG, ((opc_tx_mtc << 8) & 0xf00) | tmp_reg_rd)

    getTrgMskData()
    return True
#=========================RX Event Log==============================================================================
def setF1logRxevent(f1_rx_event):
    if(not checkSlot()):
        return False
    tmp_reg_f1rx = Thctl_Reg.read (Cpin_Segment.ERXLOGFTR) & ~0xe0000
    Thctl_Reg.write (Cpin_Segment.ERXLOGFTR, ((f1_rx_event << 17) & 0xe0000)|tmp_reg_f1rx)

    getRXlogFTR()
    return True

def setF0logRxevent(f0_rx_event):
    if(not checkSlot()):
        return False
    tmp_reg_f0rx = Thctl_Reg.read (Cpin_Segment.ERXLOGFTR) & ~0x1c000
    Thctl_Reg.write (Cpin_Segment.ERXLOGFTR, ((f0_rx_event << 14) & 0x1c000)|tmp_reg_f0rx)

    getRXlogFTR()
    return True

def setevlogRxevent(ev_rx_event):
    if(not checkSlot()):
        return False
    tmp_reg_evrx = Thctl_Reg.read (Cpin_Segment.ERXLOGFTR) & ~0xff
    Thctl_Reg.write (Cpin_Segment.ERXLOGFTR, ((ev_rx_event & 0xff))|tmp_reg_evrx)

    getRXlogFTR()
    return True

def setopplogRxevent(opp_rx_event):
    if(not checkSlot()):
        return False
    tmp_reg_opprx = Thctl_Reg.read (Cpin_Segment.ERXLOGFTR) & ~0x3000
    Thctl_Reg.write (Cpin_Segment.ERXLOGFTR, ((opp_rx_event << 12) & 0x3000)| tmp_reg_opprx)

    getRXlogFTR()
    return True

def setopclogRxevent(opc_rx_event):
    if(not checkSlot()):
        return False
    tmp_reg_opcrx = Thctl_Reg.read (Cpin_Segment.ERXLOGFTR) & ~0xf00
    Thctl_Reg.write (Cpin_Segment.ERXLOGFTR, ((opc_rx_event << 8) & 0xf00)| tmp_reg_opcrx)

    getRXlogFTR()
    return True

def seterrlogRxevent(err_rx_event):
    if(not checkSlot()):
        return False
    tmp_reg_err = Thctl_Reg.read (Cpin_Segment.ERXLOGFTR) & ~0x100000
    Thctl_Reg.write (Cpin_Segment.ERXLOGFTR, ((err_rx_event << 20) & 0x100000)| tmp_reg_err)
    getRXlogFTR()
    return True



#=========================TX Event Log==============================================================================
def setF1logTxevent(f1_tx_event):
    if(not checkSlot()):
        return False

    tmp_reg_f1 = Thctl_Reg.read (Cpin_Segment.ETXLOGFTR) & ~0x000e0000
    Thctl_Reg.write (Cpin_Segment.ETXLOGFTR, ((f1_tx_event << 17) & 0xe0000) | tmp_reg_f1)

    getTXlogFTR()
    return True

def setF0logTxevent(f0_tx_event):
    if(not checkSlot()):
        return False
    tmp_reg_f0=Thctl_Reg.read(Cpin_Segment.ETXLOGFTR) & ~0x1c000
    Thctl_Reg.write (Cpin_Segment.ETXLOGFTR, ((f0_tx_event << 14) & 0x1c000) | tmp_reg_f0)

    getTXlogFTR()
    return True

def setevlogTxevent(ev_tx_event):
    if(not checkSlot()):
        return False
    tmp_reg_ev = Thctl_Reg.read (Cpin_Segment.ETXLOGFTR) & ~0xff
    Thctl_Reg.write (Cpin_Segment.ETXLOGFTR, (ev_tx_event & 0xff)| tmp_reg_ev )

    getTXlogFTR()
    return True

def setopplogTxevent(opp_tx_event):
    if(not checkSlot()):
        return False
    tmp_reg_opp = Thctl_Reg.read (Cpin_Segment.ETXLOGFTR) & ~0x3000
    Thctl_Reg.write (Cpin_Segment.ETXLOGFTR, ((opp_tx_event << 12) & 0x3000) |tmp_reg_opp )

    getTXlogFTR()
    return True

def setopclogTxevent(opc_tx_event):
    if(not checkSlot()):
        return False
    tmp_reg_opc = Thctl_Reg.read (Cpin_Segment.ETXLOGFTR) & ~0xf00
    Thctl_Reg.write (Cpin_Segment.ETXLOGFTR, ((opc_tx_event << 8) & 0xf00)| tmp_reg_opc)

    getTXlogFTR()
    return True



#=========================RX/TX Event Log Ptr=================================================================
#-------------------------TX Event Log Ptr-----------------------------------------------------------------
def setWptrTxevent(wptr_tx_event):
    if(not checkSlot()):
        return False

    Thctl_Reg.write (Cpin_Segment.ETXLOG_P, (wptr_tx_event <<Cpin_Segment.ETXLOG_P_WADR_OFFSET) | Cpin_Segment.ETXLOG_P_WADR_WE )

    getRXTXlogPtr()

    return True

def setRptrTxevent(rptr_tx_event):
    if(not checkSlot()):
        return False

    Thctl_Reg.write (Cpin_Segment.ETXLOG_P, ((rptr_tx_event & Cpin_Segment.ETXLOG_P_ADR) << Cpin_Segment.ETXLOG_P_ADR_OFFSET) | Cpin_Segment.ETXLOG_P_ADR_WE)

    getRXTXlogPtr()
    return True
#------------------------RX Event Log Ptr--------------------------------------------------------------------
def setWptrRxevent(wptr_rx_event):
    if(not checkSlot()):
        return False

    Thctl_Reg.write (Cpin_Segment.ERXLOG_P, (wptr_rx_event <<Cpin_Segment.ERXLOG_P_WADR_OFFSET) |Cpin_Segment.ERXLOG_P_WADR_WE)

    getRXTXlogPtr()
    return True

def setRptrRxevent(rptr_rx_event):
    if(not checkSlot()):
        return False

    Thctl_Reg.write (Cpin_Segment.ERXLOG_P, (rptr_rx_event <<Cpin_Segment.ERXLOG_P_ADR_OFFSET) |Cpin_Segment.ERXLOG_P_ADR_WE)

    getRXTXlogPtr()
    return True


#==========================================================================================================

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
