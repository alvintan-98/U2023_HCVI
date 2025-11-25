#!/usr/bin/python3


# Import modules.
import sys, os, getopt, traceback, os, string, time
import re
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../../utils")
sys.path.append(UTIL_PATH)
sys.path.append("~/BR/")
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
        print("Can't find import files")
        sys.exit(1)


#--------------------Variables Block---------------
# Gui Mode Indicator
GUImode = False

global __selectedHwSlot, __userSelectedSlot, __selectedSegment
global __selectedCpin, __selectedCpid, __selectedCpix, __selectedVtmc
global __selectedCmdq
global s0, s1, s2, ds0, ds1, xs0, xs1
global slotLst
global slotNameId
global instIdName
global regAddrNameMap

regAddrNameMap= {}

__selectedHwSlot = 30
__userSelectedSlot = 20
__selectedSegment = 1
__selectedCpid = 0
__selectedCpix = 0
__selectedCpin = 0
__selectedCmdq = 0
__selectedVtmc = 0

#Instrument Resource and Object Definition
Instr_Reg    = None
instrThctl   = None


CPINS0 = THCTL.SEG0.CPIN
CPINS1 = THCTL.SEG1.CPIN
CPINS2 = THCTL.SEG2.CPIN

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

#######################################################################
########## find THCTL slots

def findSlots() :

    retLst = []
    for lst in list(InstrSlot.slotIdName.values()) :
        if  (("SDU3" not in lst[1]) & ("VTREF" not in lst[1])) :# Skip SDU3 and VTREF they are covered under VBP in DMDxV
            retLst.append(lst[0] + "." + lst[1])

    return retLst

isSlotSet  = False
isSegSet   = False

global lastError
lastError = ''

#--------------------Variables Block---------------
# Gui Mode Indicator
GUImode = False


def showScreen(scrnId, strN):

    if GUImode:
        return
    print(segfifoScrn[scrnId][strN])

segfifoScrn = {
               1: [ ['Alias','Description',['Value']],
                    ['[SLOT]', 'Slot',['-','-']],
                    ['[SEG]', '(Seg1/Seg2) 1/2', ['-']],
                    ['[cmdq]','(CPId:int/ext)',['-']]] }

__slotTxt = segfifoScrn[1][1][2]     # Slot value
__memSegTxt = segfifoScrn[1][2][2]   # Segment value
__cmdTxt = segfifoScrn[1][3][2]      # Command queue select for CPId

errMsg = ''


#--------Dictionaries for GUI--------------------------------------------
# Don't show key in GUI

seginfifo_inf_dict   = dict()
segcmdq_dict = dict()
segrda_dict = dict()
segdma_desc_dict = dict()
dmacdc_instr_fifo_dict = dict()
dmasdc_instr_fifo_dict = dict()
dmadcpl_data_fifo_dict = dict()
dmamrx_data_fifo_dict  = dict()


cmq_={ 0 : " NOP",
       1 : " RDA",
       2 : " WRA",
       3 : " WRD"}


cms_={ 0 : " CPU",
       1 : " DSQ",
       2 : " STP",
       3 : " DMA"}

cdc_={ 0 : "NOP        ",
       1 : "SEGADR_WR  ",        
       2 : "POKEDATA_WR",     
       3 : "CPLDATA_WR ",       
       4 : "SEGHYDR_RD ",      
       5 : "MFIFO_RD   ",        
       6 : "SEGREG_RD  ",      
       7 : "NA  7      "}       

cpl_= {0 : "TPD_NULL",
       1 : "TPD ADDR",
       2 : "NA 2    ",
       3 : "TPD_DATA",
       4 : "TPD_CPL ",
       5 : "cpl= 5  ",
       6 : "TPD_MRR ",
       7 : "TPD_MRW ",
       8 : "Abort   "}

# DMA commands
dta_ = {
   0X01 : "Seg_adr        ",
   0x02 : "Cpu_adrl       ", 
   0x03 : "Cpu_adru       ", 
   0x04 : "Xfr_cpu_scat   ", 
   0x05 : "Xfr_cpu_seg    ", 
   0x06 : "Xfr_seg_cpu    ", 
   0x07 : "Xfr_mfifo_cpu  ", 
   0x08 : "Xfr_reg_cpu    ", 
   0x09 : "Read_reg       ",  
   0x0a : "Poke_adr       ", 
   0x0b : "Poke_data      ", 
   0x0c : "Tbl_end        ", 
   0x0d : "Loop_to        ",
   0x0e : " Na 0xe        ", 
   0x0f : " Na 0xf        "}

# SDC FIFO Commands
sdc_ = {0 : "CpuMrd " ,
    1 : "CpuMwr " ,
    2 : "CpuAdrL" ,
    3 : "CpuAdrH" }

MRx_ = {0 : "TPD_NULL",
    1 : "AddrL",
    2 : "AddrU",
    3 : "TPD_DATA",
    6 : "TPD_MRR",
    7 : "TPD_MRW"}
    
    

#----------------- Clear functions for dictionaries------------------------

def clearseginfifo_inf_dict():
    global seginfifo_inf_dict
    seginfifo_inf_dict.clear()

    for i in range(16):
        seginfifo_inf_dict[i] = [str(i),"-","-","-","-","-","-","-"]

def clearsegcmdq_dict():
    global segcmdq_dict
    segcmdq_dict.clear()

    for i in range(16):
        segcmdq_dict[i] = [str(i),"-","-","-","-","-","-"]


def clearsegrda_dict():
    global segrda_dict
    segrda_dict.clear()

    for i in range(16):
        segrda_dict[i] = [str(i),"-","-","-","-","-","-","-"]

def clearsegdma_desc_dict():
    global segdma_desc_dict
    segdma_desc_dict.clear()
    for i in range(16):
        segdma_desc_dict[i] = [str(i),"-","-","-","-","-","-"]
    
def cleardmacdc_instr_fifo_dict():
    global dmacdc_instr_fifo_dict
    dmacdc_instr_fifo_dict.clear()
    for i in range(16):
        dmacdc_instr_fifo_dict[i] = [str(i),"-","-","-","-","-","-","-","-"]

def cleardmasdc_instr_fifo_dict():
    global dma_sdc_instr_fifo_dict
    dmasdc_instr_fifo_dict.clear()
    for i in range(16):
        dmasdc_instr_fifo_dict[i] = [str(i),"-","-","-","-","-","-","-","-"]
    
def cleardmadcpl_data_fifo_dict():
    global dmadcpl_data_fifo_dict
    dmadcpl_data_fifo_dict.clear()
    for i in range(16):
        dmadcpl_data_fifo_dict[i] = [str(i),"-","-","-","-","-","-"]

def cleardmamrx_data_fifo_dict():
    global dmamrx_data_fifo_dict
    
    dmamrx_data_fifo_dict.clear()
    for i in range(16):
        dmamrx_data_fifo_dict[i] = [str(i),"-","-","-","-","-","-"]


#------------------- Utilities -------------------


# Utility Functions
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



# This function refresh all dictionaries content
def refresh():

    getSeg()
    getCmdq()
    if (__selectedCpid == 1):
        getdump_inf_cpid()
        getdump_dcpl_cpid()
    else:
        getdump_inf()
        getdump_dcpl()
    getdump_cmq()
    getdump_rda()
    getdump_dta()
    getdump_icdc()
    getdump_isdc()
    getdump_dmrx()
    


# This utility prints dictionary, it is used in console version
def printDict(dct):
    keys = list(dct.keys())
    keys.sort()
    for key in keys:
        print(dct[key])

def printError(errStr):
    globals()["lastError"] = errStr
    if not GUImode:
        print(errStr)

def getLastError():
    return globals()["lastError"]

def checkSlot():
    global isSlotSet
    if(not isSlotSet):
        printError("ERROR: Set the slot first")
        return False

    return True

def checkSeg():
    global isSegSet
    if(not isSegSet):
        printError("ERROR: Set the segment first")
        return False

    return True

def checkState():
    if(checkSeg()):
        return True

    return False

def pBHex(buf,id):
    var = CAP.phex(buf.retrieveRead(id))
    return var

def toHex(var):
    var_str = re.sub("[lL]","",hex(var))
    return var_str




#----------------End Utilities -------------------



def phex (val) :
    if (val >= 0) : return hex(val)
    nval = -int(val)
    nval ^= 0xffffffff
    nval += 1
    return hex(nval)


#-------------------------------------------------
#
#                Get Functions
#
#-------------------------------------------------


# Reading data for SEG INFIFO from DBG_INF_S1/S2 and DBG_INF_P_S1/S2 registers

#----------SEG INFIFO------------------------------
def getdump_inf (size=512) :

    global __selectedSegment

    global seginfifo_inf_dict
    clearseginfifo_inf_dict

    
    if (__selectedSegment == 1):
        Instr_Reg.write(CPINS0.DBG_INF_P_S1,0)
    elif (__selectedSegment == 2):
        Instr_Reg.write(CPINS0.DBG_INF_P_S2,0)

    for ii in range (size) :
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(CPINS0.DBG_INF_S1)
            cdat= Instr_Reg.read(CPINS0.DBG_INF_S1)
        elif (__selectedSegment == 2):
            rdat= Instr_Reg.read(CPINS0.DBG_INF_S2)
            cdat= Instr_Reg.read(CPINS0.DBG_INF_S2)
        
        loc = phex(ii*2 & 0x3FF)

        #print ("RDAT = 0x%x"%rdat)
        #print ("CDAT = 0x%x"%cdat)
    
        #            loc,cmd,len,adr,dat,req,tag
        dat_split = ["-","-","-","-","-","-","-"]
        if (cdat&0xF == 1):
            dat_split[0] = loc
            dat_split[1] = "Req"
            dat_split[5] = toHex((rdat >> 16)& 0xffff)
            dat_split[6] = toHex((rdat >> 8)& 0xff)
        elif (cdat&0xF == 2):
            dat_split[0] = loc
            dat_split[1] = "Read"
            dat_split[2] = toHex((rdat >> 24)& 0xff)
            dat_split[3] = toHex(rdat & 0xffffff)
        elif (cdat&0xF == 3):
            dat_split[0] = loc
            dat_split[1] = "Data"
            dat_split[4] = toHex(rdat & 0xffffffff)
        elif(cdat&0xF == 7):
            dat_split[0] = loc
            dat_split[1] = "Write"
            dat_split[2] = toHex((rdat >> 24) & 0xff)
            dat_split[3] = toHex(rdat & 0xffffff)
        else:
            dat_split[0] = loc
    
        seginfifo_inf_dict[ii] = dat_split

    return seginfifo_inf_dict

#--------------------End Seg INFIFO------------------------

#-------------------SEG COMMAND QUEUE----------------------
def getdump_cmq (size=512) :

    global segcmdq_dict

    clearsegcmdq_dict


    if (__selectedCpid == 1 and __selectedSegment == 1):
        # If CPId, select between internal and external cmd queue.
        if (__selectedCmdq == 1):
            Instr_Reg.write(ds0.DBG_EXT_P_S1,0 )
        else:
            Instr_Reg.write(ds0.DBG_INT_P_S1,0 )
    else:        
        # If CPIn/CPIx, select cmd queue.
        if (__selectedSegment == 1):
            Instr_Reg.write(CPINS0.DBG_CMQ_P_S1,0 )
        elif (__selectedSegment == 2):
            Instr_Reg.write(CPINS0.DBG_CMQ_P_S2,0 )
            
    for ii in range (size) :

        if (__selectedCpid == 1 and __selectedSegment == 1):
            # If CPId, select between internal and external cmd queue.
            if (__selectedCmdq == 1):
                rdat= Instr_Reg.read(ds0.DBG_EXT_S1 )
                cdat= Instr_Reg.read(ds0.DBG_EXT_S1 )
            else:
                rdat= Instr_Reg.read(ds0.DBG_INT_S1 )
                cdat= Instr_Reg.read(ds0.DBG_INT_S1 )
        else:
            if (__selectedSegment == 1):
                rdat= Instr_Reg.read(CPINS0.DBG_CMQ_S1 )
                cdat= Instr_Reg.read(CPINS0.DBG_CMQ_S1 )
            elif(__selectedSegment == 2) :
                rdat= Instr_Reg.read(CPINS0.DBG_CMQ_S2 )
                cdat= Instr_Reg.read(CPINS0.DBG_CMQ_S2 )
        loc = phex(ii*2 & 0x3FF)

        
        #           loc,cmd,len,Res/Func,Data,Org
        dat_split = ["-","-","-","-","-","-"]
        if (cdat&0x3 == 0):
            dat_split[0] = loc
            dat_split[1] = "NOP"
            dat_split[2] = toHex(rdat & 0xffffffff)
        elif (cdat&0x3 == 1):
            dat_split[0] = loc
            dat_split[1] = "RdFunc"
            dat_split[2] = toHex((rdat >> 24)& 0xff)
            dat_split[3] = toHex(rdat & 0x00ffffff)
        elif (cdat&0x3 == 2):
            dat_split[0] = loc
            dat_split[1] = "WrFunc"
            dat_split[2] = toHex((rdat >> 24)& 0xff)
            dat_split[3] =  toHex(rdat & 0x00ffffff)
        elif (cdat&0x3 == 3):
            dat_split[0] = loc
            dat_split[1] = "WrData"
            dat_split[4] = toHex(rdat & 0xffffffff)     
        else:
            dat_split[0] = loc
    
        if (__selectedCpid == 1 and __selectedSegment == 1 and __selectedCmdq == 1):        
            if ((cdat >> 2) & 0x3 == 0):
                dat_split[5] = "RDA"
            elif ((cdat >> 2) & 0x3 == 1):
                dat_split[5] = "DSEQ"
            elif ((cdat >> 2) & 0x3 == 2):
                dat_split[5] = "STP"
            elif ((cdat >> 2) & 0x3 == 3):
                dat_split[5] = "DMA"
        else:
            if ((cdat >> 2) & 0x3 == 0):
                dat_split[5] = "CPU"
            elif ((cdat >> 2) & 0x3 == 1):
                dat_split[5] = "DSEQ"
            elif ((cdat >> 2) & 0x3 == 2):
                dat_split[5] = "STP"
            elif ((cdat >> 2) & 0x3 == 3):
                dat_split[5] = "DMA"
        
                
            
        segcmdq_dict[ii] = dat_split
    return segcmdq_dict

#----------------End of COMMAND QUEUE---------------------------

#----------------SEG ASSEMBLER(CPIn/CPIx Only)------------------
def getdump_rda (size =512):

    global segrda_dict
    clearsegrda_dict
    

    if (__selectedSegment == 1):
        Instr_Reg.write(CPINS0.DBG_RDA_P_S1,0)
    elif (__selectedSegment == 2):
        Instr_Reg.write(CPINS0.DBG_RDA_P_S2,0)
    for ii in range (size) :

        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(CPINS0.DBG_RDA_S1)
            cdat= Instr_Reg.read(CPINS0.DBG_RDA_S1)
        elif (__selectedSegment == 2):
            rdat= Instr_Reg.read(CPINS0.DBG_RDA_S2)
            cdat= Instr_Reg.read(CPINS0.DBG_RDA_S2)

        loc = phex(ii*2 & 0x3FF)
        
        #            loc,cmd,len,Data,ReqID,Tag,Err
        dat_split = ["-","-","-","-","-","-","-"]

        if (cdat&0xf == 5):
            if(((rdat >> 7)& 0x1) == 0):
                if((rdat & 0x3f) >= 0 ):
                    dat_split[0] = loc
                    dat_split[1] = "Cpl"
                    dat_split[2] = toHex(rdat & 0x3f)
                    dat_split[4] = toHex((rdat >> 16)& 0xffff)
                    dat_split[5] = toHex((rdat >> 8) & 0xff)
            elif(((rdat >> 8)& 0x1) == 1):
                    dat_split[0] = loc
                    dat_split[1] = "Abort"
                    dat_split[2] = toHex(rdat & 0x3f)
                    dat_split[4] = toHex((rdat >> 16)& 0xffff)
                    dat_split[5] = toHex((rdat >> 8) & 0xff)
        elif (cdat&0xf == 4 ):
            dat_split[0] = loc
            dat_split[1] = "Data"
            #if(dat_split[2] > 0): #python2 string > int always evaluate to true in this location
            dat_split[3] = toHex(rdat & 0xffffffff)
        else:
            dat_split[0] = loc

        segrda_dict[ii] = dat_split
    return segrda_dict

#-------------------End of SEG ASSEMBLER (CPIn/CPIx Only)--------

#------------------- DMA DESCRIPTOR TABLE------------------------
def getdump_dta (size = 512) :

    global segdma_desc_dict

    clearsegdma_desc_dict

    if (__selectedSegment == 1):
        Instr_Reg.write(CPINS0.DBG_DTA_P_S1,0)
    elif (__selectedSegment == 2):
        Instr_Reg.write(CPINS0.DBG_DTA_P_S2,0)
    for ii in range (size) :
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(CPINS0.DBG_DTA_S1)
            cdat= Instr_Reg.read(CPINS0.DBG_DTA_S1)
        elif (__selectedSegment == 2):
            rdat= Instr_Reg.read(CPINS0.DBG_DTA_S2)
            cdat= Instr_Reg.read(CPINS0.DBG_DTA_S2)

        loc = phex(ii*2 & 0x3FF)
    
        #            loc,cmd,SegAddr,Cpu Addr,Data,WordCnt,Idx
        dat_split = ["-","-","-","-","-","-","-"]

        if (cdat&0xf == 0):
            dat_split[0] = loc
            dat_split[1] = "UnUsed-0"
            dat_split[4] = "NA"
        elif (cdat&0xf == 1):
            dat_split[0]= loc
            dat_split[1]= "SegAdr"
            dat_split[2]= toHex(rdat  & 0xffffff)
        elif (cdat&0xf == 2):
            dat_split[0]= loc
            dat_split[1]= "CpuAdrL"
            dat_split[3]= toHex(rdat & 0xffffffff)
        elif(cdat&0xf == 3) :
            dat_split[0]= loc
            dat_split[1]= "CpuAdrH"
            dat_split[3]= toHex((rdat >> 32)& 0xffffffff)
        elif(cdat&0xf == 4) :
            dat_split[0]= loc
            dat_split[1]= "XfrCpuScat"
            dat_split[5]= toHex(rdat  & 0x7ff)
        elif(cdat&0xf == 5) :
            dat_split[0]= loc
            dat_split[1]= "XfrCpuSeg"
            dat_split[5]= toHex(rdat & 0x7ff)
        elif(cdat&0xf == 6) :
            dat_split[0]= loc
            dat_split[1]= "XfrSegCpu"
            dat_split[5]= toHex(rdat & 0x7ff)
        elif(cdat&0xf == 7) :
            dat_split[0]= loc
            dat_split[1]= "XfrMFCpu"
            dat_split[5]= toHex(rdat & 0x7ff)
        elif(cdat&0xf == 8) :
            dat_split[0]= loc
            dat_split[1]= "XfrRegCpu"
            dat_split[5]= toHex(rdat & 0x1ff)
        elif(cdat&0xf == 9) :
            dat_split[0]= loc
            dat_split[1]= "ReadReg"
            dat_split[2]= toHex(rdat & 0x3fffff)
        elif(cdat&0xf ==0xa) :
            dat_split[0]= loc
            dat_split[1]= "PokeAdr"
            dat_split[2]= toHex(rdat  & 0x3fffff)
        elif(cdat&0xf ==0xb) :
            dat_split[0]= loc
            dat_split[1]= "PokeData"
            dat_split[4]= toHex(rdat & 0xffffffff)
        elif(cdat&0xf == 0xc):
            dat_split[0]= loc
            dat_split[1]= "TblEnd"
            dat_split[4] = "NA"    
        elif(cdat&0xf ==0xd) :
            dat_split[0]= loc
            dat_split[1]= "LoopTo"
            dat_split[6]= toHex(rdat & 0x1ff )
        elif(cdat&0xf == 0xe):
            dat_split[0]= loc
            dat_split[1]= "UnUsed-14"
            dat_split[4]= "NA"
        elif(cdat&0xf == 0xf):
            dat_split[0]= loc
            dat_split[1]= "UnUsed-15"
            dat_split[4]= "NA"
        
        else:
            dat_split[0] = loc

        segdma_desc_dict[ii] = dat_split
    return segdma_desc_dict
#------------------------End DMA DESCRIPTOR TABLE---------------------

#-----------------------DMA CDC INSTRUCTION FIFO----------------------
def getdump_icdc (size=256) :

    global dmacdc_instr_fifo_dict

    cleardmacdc_instr_fifo_dict
    if (__selectedSegment == 1):
        Instr_Reg.write(CPINS0.DBG_ICDC_P_S1,0)
    elif (__selectedSegment == 2):
        Instr_Reg.write(CPINS0.DBG_ICDC_P_S2,0)
    for ii in range (size) :
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(CPINS0.DBG_ICDC_S1)
            cdat= Instr_Reg.read(CPINS0.DBG_ICDC_S1)
        elif (__selectedSegment == 2):
            rdat= Instr_Reg.read(CPINS0.DBG_ICDC_S2)
            cdat= Instr_Reg.read(CPINS0.DBG_ICDC_S2)
        loc = phex(ii*2 & 0x1FF)
        
        #            loc,cmd,MxLen,XferCnt,Seg Addr,Data,Dst,Tag
        dat_split = ["-","-","-","-","-","-","-","-"]
        if (cdat& 0xf == 1):
            dat_split[0]= loc
            dat_split[1]= "SegAdrWr"
            dat_split[4]= toHex(rdat  & 0x3fffff)
            dat_split[6]= toHex((rdat >> 24) & 0xf)
            dat_split[7]= toHex((rdat >> 28) & 0xf)

        elif (cdat& 0xf ==2):
            dat_split[0]= loc
            dat_split[1]= "PokeDataWr"
            dat_split[5]= toHex(rdat & 0xffffffff)
        elif (cdat& 0xf == 3):
            dat_split[0]= loc
            dat_split[1]= "CplDataWr"
            dat_split[2]= toHex((rdat >> 8)& 0xff)
            dat_split[3]= toHex(rdat & 0xff)
            dat_split[6]= toHex((rdat >> 24)& 0xf)
            dat_split[7]= toHex((rdat >> 28)& 0xf)
        elif (cdat& 0xf == 4):
            dat_split[0]= loc
            dat_split[1]= "SegHydrRd"
            dat_split[3]= toHex(rdat & 0xff)
            dat_split[7]= toHex((rdat >> 28)& 0xf)
        elif (cdat& 0xf == 5):
            dat_split[0]= loc
            dat_split[1]= "MFifoRd"
            dat_split[3]= toHex(rdat & 0xff)
            dat_split[7]= toHex((rdat >> 28)& 0xf)
        elif (cdat& 0xf == 6):
            dat_split[0]= loc
            dat_split[1]= "SegRegRd"
            dat_split[4]= toHex(rdat  & 0x3fffff)
            dat_split[7]= toHex((rdat >> 28) & 0xf)
        
        else:
            dat_split[0] = loc


        dmacdc_instr_fifo_dict[ii] = dat_split
    return dmacdc_instr_fifo_dict

#-----------------------End CDC INSTRUCTION FIFO------------------------

#----------------------DMA SDC Instruction FIFO-------------------------
def getdump_isdc (size=256) :

    global dmasdc_instr_fifo_dict

    cleardmasdc_instr_fifo_dict
    
    if (__selectedSegment == 1):
        Instr_Reg.write(CPINS0.DBG_ISDC_P_S1,0)
    elif(__selectedSegment == 2):
        Instr_Reg.write(CPINS0.DBG_ISDC_P_S2,0)
    for ii in range (size) :
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(CPINS0.DBG_ISDC_S1)
            cdat= Instr_Reg.read(CPINS0.DBG_ISDC_S1)
        elif(__selectedSegment == 2):
            rdat= Instr_Reg.read(CPINS0.DBG_ISDC_S2)
            cdat= Instr_Reg.read(CPINS0.DBG_ISDC_S2)
        
        loc = phex(ii*2 & 0x1FF)
        
        #            loc,cmd,MxLen,XferCnt,Seg Addr,Src,Tag,A
        dat_split = ["-","-","-","-","-","-","-","-"]
        if ( cdat&0xf == 1) :
            dat_split[0]= loc
            dat_split[1]= "CpuAdrL"
            dat_split[4]= toHex(rdat & 0xffffffff)
        
        elif ( cdat&0xf == 2) :
            dat_split[0]= loc
            dat_split[1]= "CpuAdrH"
            dat_split[4]= toHex((rdat>>32) & 0xffffffff)
        
        elif(cdat&0xf == 6):
            dat_split[0]= loc
            dat_split[1]= "CpuMrd"
            dat_split[2]= toHex((rdat>> 16)& 0xff)
            dat_split[6]= toHex((rdat >> 10)& 0xf)
            dat_split[7]= toHex((rdat >> 31)& 0x1)
            dat_split[3]=  toHex(rdat & 0xff)
        elif(cdat&0xf == 7):
            dat_split[0]= loc
            dat_split[1]= "CpuMwr"
            dat_split[2]= toHex((rdat>> 16)& 0xff)
            dat_split[6]= toHex((rdat >> 10)& 0xf)
            dat_split[7]= toHex((rdat >> 31)& 0x1)
            dat_split[3]=  toHex(rdat & 0xff)
        else:
            dat_split[0] = loc

        dmasdc_instr_fifo_dict[ii] = dat_split

    return dmasdc_instr_fifo_dict


#------------------End SDC Instruction FIFO--------------------------------

#------------------DMA CPL Data FIFO---------------------------------------
def getdump_dcpl (size=512) :

    global dmadcpl_data_fifo_dict

    cleardmadcpl_data_fifo_dict
    if (__selectedSegment == 1):    
        Instr_Reg.write(CPINS0.DBG_DCPL_P_S1,0)
    elif(__selectedSegment == 2):
        Instr_Reg.write(CPINS0.DBG_DCPL_P_S2,0)
    for ii in range (0,size,2) :
        
        addr2_null = 0
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(CPINS0.DBG_DCPL_S1)
        
            cdat= Instr_Reg.read(CPINS0.DBG_DCPL_S1)
        
            rdat1= Instr_Reg.read(CPINS0.DBG_DCPL_S1)
        
            cdat1= Instr_Reg.read(CPINS0.DBG_DCPL_S1)
            
        elif(__selectedSegment == 2):
            rdat= Instr_Reg.read(CPINS0.DBG_DCPL_S2)
            
            cdat= Instr_Reg.read(CPINS0.DBG_DCPL_S2)
        
            rdat1= Instr_Reg.read(CPINS0.DBG_DCPL_S2)
        
            cdat1= Instr_Reg.read(CPINS0.DBG_DCPL_S2)
        
            
        loc = phex(ii*2 & 0x7FF)
        loc_int = (ii*2 & 0x7FF)
        
    
        #            loc,cmd,len,LwrAdr,Data,Tag
        dat_split = ["-","-","-","-","-","-"]
        if ( cdat&0xf == 4):
        
            dat_split[0]= loc
            dat_split[1]= "Cpl"
            dat_split[2]= toHex(rdat & 0xff)
            dat_split[3]= toHex((rdat >> 16)& 0x7f)
            dat_split[5]= toHex((rdat >> 10)& 0xf)
            if ((((rdat >> 16)& 0x7f) >> 2) & 0x1 == 0):
                addr2_null = 1
        elif (cdat&0xf == 0):
        
            dat_split[0]= loc
            dat_split[1]= "Null"
            dat_split[4]= "Null"

        elif (cdat&0xf == 3) :
        
            dat_split[0]= loc
            dat_split[1]= "Data"
            dat_split[4]= toHex(rdat & 0xffffffff)    
                    
        elif(cdat&0xf == 8 ):
            
            dat_split[0]= loc
            dat_split[1]= "Abort"
            dat_split[2]= toHex(rdat & 0xff)
            dat_split[3]= toHex((rdat >> 16)& 0x7f)                
            dat_split[5]= toHex((rdat >> 10)& 0xf)
        else:
            dat_split[0] = loc

        #            loc,cmd,len,LwrAdr,Data,Tag
        dat_split1 = ["-","-","-","-","-","-"]
        if (cdat1&0xf == 0):
        
            dat_split1[0]= phex(loc_int + 2)
            dat_split1[1]= "Null"
            dat_split1[4]= "Null"

        
        elif (cdat1&0xf == 3) :    

            dat_split1[0]= phex(loc_int + 2)
            dat_split1[1]= "DATA"
            if (addr2_null == 1) :
                dat_split1[4]= "Null"
            else :
                dat_split1[4]= toHex(rdat1 & 0xffffffff)
            
            addr2_null = 0

        else:
            dat_split1[0] = phex(loc_int + 2)

        dmadcpl_data_fifo_dict[ii]     = dat_split # cdat, rdat
        dmadcpl_data_fifo_dict[ii + 1] = dat_split1 # cdat1, rdat1
    
    return dmadcpl_data_fifo_dict

#----------------------End DMA CPL Data FIFO-----------------------------------

#----------------------DMA MRx DATA FIFO---------------------------------------
def getdump_dmrx (size=256) :

    global dmamrx_data_fifo_dict
    cleardmamrx_data_fifo_dict
    
    if (__selectedSegment == 1):
        Instr_Reg.write(CPINS0.DBG_DMRX_P_S1,0)
    elif(__selectedSegment == 2):
        Instr_Reg.write(CPINS0.DBG_DMRX_P_S2,0)
    for ii in range (0,size,2) :
        
        addr2_null = 0
    
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(CPINS0.DBG_DMRX_S1)
        
            cdat= Instr_Reg.read(CPINS0.DBG_DMRX_S1)
        
            rdat1= Instr_Reg.read(CPINS0.DBG_DMRX_S1)
        
            cdat1= Instr_Reg.read(CPINS0.DBG_DMRX_S1)
        
        elif(__selectedSegment == 2):
            rdat= Instr_Reg.read(CPINS0.DBG_DMRX_S2)
        
            cdat= Instr_Reg.read(CPINS0.DBG_DMRX_S2)
        
            rdat1= Instr_Reg.read(CPINS0.DBG_DMRX_S2)
        
            cdat1= Instr_Reg.read(CPINS0.DBG_DMRX_S2)
        
            
        loc = phex(ii*2 & 0x3ff)
        loc_int = (ii*2 & 0x3ff)
    
        #           loc,Cmd,Len,CpuAddr,Data,Tag
        dat_split = ["-","-","-","-","-","-"]
        if (cdat&0xf == 7) :
            dat_split[0]= loc
            dat_split[1] = "MRW"
            dat_split[2] = toHex(rdat & 0xff)

        elif (cdat&0xf == 0):
            dat_split[0] = loc
            dat_split[1] = "Null"
            dat_split[4] = "Null"

        elif (cdat&0xf == 3) :
            dat_split[0]= loc
            dat_split[1] = "Data"
            dat_split[4] = toHex(rdat & 0xffffffff)

        elif (cdat&0xf == 2) :
            dat_split[0]= loc
            dat_split[1] = "AddrH"
            dat_split[2] = toHex((rdat >> 32) & 0xffffffff)
        
        elif (cdat&0xf == 6) :
            dat_split[0]= loc
            dat_split[1] = "MRR"
            dat_split[5] = toHex((rdat >> 10) & 0xf)
            dat_split[2] = toHex(rdat & 0xff)
        else:
            dat_split[0] = loc

        #           loc,Cmd,Len,CpuAddr,Data,Tag

        dat_split1 = ["-","-","-","-","-","-"]
        if (cdat1&0xf == 1) :
            dat_split1[0]= phex(loc_int + 2)
            dat_split1[1] = "AddrL"
            dat_split1[3] = toHex(rdat1 & 0xffffffff)
            if ((((rdat1 & 0xffffffff) >> 2) & 0x1) == 0):
                addr2_null = 1

        elif (cdat1&0xf == 0):
            dat_split1[0] = phex(loc_int + 2)
            dat_split1[1] = "Null"
            dat_split1[4] = "Null"
        
        elif (cdat1&0xf == 3) :
            dat_split1[0]= phex(loc_int + 2)
            dat_split1[1] = "Data"

            if (addr2_null == 1) :
                dat_split1[4] = "Null"
            else :            
                dat_split1[4] = toHex(rdat1 & 0xffffffff)
            addr2_null = 0

        else:
            dat_split1[0] = phex(loc_int + 2)
    
        dmamrx_data_fifo_dict[ii] = dat_split      # cdat,rdat
        dmamrx_data_fifo_dict[ii+1] = dat_split1    # cdat1,rdat1
    return dmamrx_data_fifo_dict

#-----------------End DMA MRx DATA FIFO-----------------------------------------        

#----------SEG INFIFO  for CPId------------------------------
def getdump_inf_cpid (size=512) :

    global __selectedSegment

    global seginfifo_inf_dict
    clearseginfifo_inf_dict

    
    if (__selectedSegment == 1):
        Instr_Reg.write(ds0.DBG_INF_P_S1,0)

    for ii in range (size) :
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(ds0.DBG_INF_S1)
            cdat= Instr_Reg.read(ds0.DBG_INF_S1)
        
        loc = phex(ii*2 & 0x3FF)

    
        #            loc,cmd,len,adr,dat,req,tag
        dat_split = ["-","-","-","-","-","-","-"]
        if (cdat&0xF == 0):
            dat_split[0] = loc
            dat_split[1] = "Null"
            dat_split[4] = "Null"

        elif (cdat&0xF == 0xb):
            dat_split[0] = loc
            dat_split[1] = "Data"
            dat_split[4] = toHex(rdat & 0xffffffff)
        elif (cdat&0xF == 6):
            dat_split[0] = loc
            dat_split[1] = "Read"
            dat_split[2] = toHex((rdat >> 24)& 0xff)
            dat_split[3] = toHex(rdat & 0xffffff)

        elif(cdat&0xF == 7):
            dat_split[0] = loc
            dat_split[1] = "Write"
            dat_split[2] = toHex((rdat >> 24)& 0xff)
            dat_split[3] = toHex(rdat & 0xffffff)
        else:
            dat_split[0] = loc
    
        seginfifo_inf_dict[ii] = dat_split

    return seginfifo_inf_dict

#--------------------End Seg INFIFO for CPId ------------------------


#------------------DMA CPL Data FIFO for CPId---------------------------------------
def getdump_dcpl_cpid (size=1024) :

    global dmadcpl_data_fifo_dict

    cleardmadcpl_data_fifo_dict
    if (__selectedSegment == 1):    
        Instr_Reg.write(ds0.DBG_DCPL_P_S1,0)
    for ii in range (size) :
        if (__selectedSegment == 1):
            rdat= Instr_Reg.read(ds0.DBG_DCPL_S1)    
            cdat= Instr_Reg.read(ds0.DBG_DCPL_S1)
        
        loc = phex(ii*2 & 0x7FF)

            #            loc,cmd,len,LwrAdr,Data,Tag
        dat_split = ["-","-","-","-","-","-"]
        if ( cdat&0xf == 4):
        
            dat_split[0]= loc
            dat_split[1]= "Cpl"
            dat_split[3]= toHex((rdat >> 16)& 0x7f)
            dat_split[5]= toHex((rdat >> 10)& 0xf)
        
        elif (cdat&0xf == 3 or cdat&0xf == 0xb) :
        
            dat_split[0]= loc
            dat_split[1]= "Data"
            dat_split[4]= toHex(rdat & 0xffffffff)    
                    
        elif(cdat&0xf == 8 ):
            
            dat_split[0]= loc
            dat_split[1]= "Abort"
            dat_split[3]= toHex((rdat >> 16)& 0x7f)                
            dat_split[5]= toHex((rdat >> 10)& 0xf)
        else:
            dat_split[0] = loc

        dmadcpl_data_fifo_dict[ii]     = dat_split # cdat, rdat
    
    return dmadcpl_data_fifo_dict

#-------------End DMA CPL Data FIFO for CPId-----------------------------------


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
    global __selectedCmdq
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
        busLst = instrObj.listRegisterBuss()
        reg0 = TesterBus.Register()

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
                seg = s1
            elif ("CPId" in instrObj.listModules()):
                __selectedCpid = 1
                __selectedCmdq = 0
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
        __slotTxt[0] = int(__userSelectedSlot)
        __slotTxt[1] = ''

        ret = False

    if ret:
        setSeg(__selectedSegment)

    return ret

def getSeg():
    #if ((__selectedSegment == 1) or (__selectedCpid == 1) or (__selectedCpix == 1)):
    if __selectedSegment == 1:
        __memSegTxt[0] = '1'
    else :
        __memSegTxt[0] = '2'
    showScreen(1,2)


def getCmdq():
    
    if (__selectedCpid == 1):
        if __selectedCmdq == 1 :
            __cmdTxt[0] = 'ext'
        else:
            __cmdTxt[0] = 'int'
    showScreen(1,3)

#-------------------------------------------------
#
#            Set Functions
#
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
        __selectedSegment = 1


    isSegSet = True

    refresh()

    return True

def setCmdq (value):
    global __selectedCmdq
    __selectedCmdq = value
    
    refresh()
    return True


#-------------------------------------------------
#
#                End Set Functions
#
#-------------------------------------------------


#################################################################
