#!/usr/bin/python3
import sys, os, getopt, traceback, string, time, re
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")
sys.path.append(UTIL_PATH)
import InstrSlot
import time
import threading
import tkinter
from tkinter import *
from decimal import Decimal
sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

segIdRsrc = []

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

__processMPT_EVAL = True

if __processMPT_EVAL:
    try:
        import InstrGeneric
        import PHX_MP1 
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
global __selectedCpin, __selectedCpid, __selectedCpix
global s0, s1, s2, ds0, ds1, xs0, xs1
global slotLst
global slotNameId
global instIdName
global regAddrNameMap
global Cpin_Segment
global slotNum
slotNum=0;
global ftw_val
ftw_val=0;
global pow_val
pow_val=0
global dpow1
dpow1=0
global time_p
time_p=0
global cfr2
cfr2=0


regAddrNameMap= {}

__selectedHwSlot = 30
__userSelectedSlot = 20
__selectedSegment = 1
__selectedCpid = 0
__selectedCpix = 0
__selectedCpin = 0

#Instrument Resource and Object Definition
Mpt_Eval_Reg    = None
Cpin_Segment = PHX_MP1.SEG1.MEVAL
instrThctl   = None



if __processMPT_EVAL:

    reg0 = TesterBus.Register()
    reg     = TesterBus.Register()


    s0 = PHX_MP1.SEG1.MEVAL
    s1 = PHX_MP1.SEG1.CPIN  # make shortcut to register
    s2 = PHX_MP1.SEG2.CPIN  # make shortcut to register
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

instrument_name = None
slot_name = None
slot_num = None
seg_name = None

def assignRes(instrName, slotName, slotNum, segName, rsrcNum) :
    """
        assignRes - set necessary resources for r/w commands

        Input      - instrName, slotName, slotNum (integer), segName, rsrcNum

        Return     - TesterBus.Register() set

    """
    global segIdRsrc    
    global instrument_name
    global slot_name
    global slot_num
    global seg_name

    instrument_name = instrName
    slot_name = slotName
    slot_num = slotNum
    seg_name = segName


    # *******************************************************************
    # This code is to retrieve the MPT Eval board resources for Segment 1
    curSlot           = TesterBus.Resource(instrName) # get slot
    slt               = curSlot.getInstrument()         # get instrument
    segBus            = slt.getRegisterBus(segName)      # get segment
    segBusRsrcs       = segBus.getBusResourceGroup()    # get resources for that bus/segment
    segIdRsrc         = segBusRsrcs.listResourceItems() # list them into the dictionary
    # *******************************************************************


    res = TesterBus.Resource("AllSystemResources")
    slotLst =  res.listSlots()
    slItr  = res.getSlotRsrcIter()

    while (slItr.atEnd() == False):
        slotId = slItr.getSlotId()
        if slotId != slotNum :
            next(slItr)
        else:
            break


    instr = slItr.getInstrument()
    name = instr.getName()
    if  name != instrName :
        print("Script error")

    resSl = TesterBus.Resource(slotName)

    regBus = instr.getRegisterBus(segName)
    rBusId = regBus.getId()
    rBusName = regBus.getName()

    segmentReg = TesterBus.Register()
    busReg    = instr.getRegisterBus(segName)
    segmentReg.setRegisterBus(busReg)

    rsrcName = segIdRsrc[rsrcNum]
    segmentReg.setResource(rsrcName)

    return segmentReg



#################################################################
##### find MPT slots


def findSlots() :

    retLst = []
    for lst in list(InstrSlot.slotIdName.values()) :
        retLst.append(lst[0] + "." + lst[1])

    return retLst

isSlotSet = False
isSegSet  = False

global lastError
lastError = ''


errMsg = ''
#---Dictionaries for GUI---
# Don't show key in GUI
pe_inter_train_setup_mem_dict    = dict()
clock_setup_mem_dict = dict()
status_mem_dict = dict()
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
    elif(re.match("[-+]?[0-9]*\.?[0-9]+([eE][-+]?[0-9]+)?",arg)):
                return float(arg)
    else:
        return -1
global n
n=1
def hdwSoft_reset():
    #global n
    global ftw_val
    
    #DDS RESET
    #print ("DDS reset: " , n   #for debug)
    #n=n+1 

    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.RST, 0x2)

    time.sleep(0.000001)    #1us delay

    #Write ref DDS reg 00 (CFR1) to 0x4010,   sets up proper serial communication

        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_L, 0x4010)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_U, 0x0)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x0)
    
    time.sleep(0.000001)    #1us delay

    #write ref DDS reg 01(CFR2) to 0x680007, sets up additional control parameters

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, 0x480007)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, 0x0)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x1)


        time.sleep(0.000001)    #1us delay
    
    #write ref DDS reg 06 (FTW) to 0x80000000000, sets reference loop to 133MHz

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, 0x00000000)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, 0x800)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x6)

    time.sleep(0.000001)    #1us delay
        
    '''
    #---For Debug----------------------------------------------
    print"-----------------For Debug------------------------------------"

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x80)
    time.sleep(0.000001)    #1us delay
    read_L = Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)
    read_U = Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U)
    print ("CFR1: DDS_DATA_L: ", hex(read_L))
    print ("CFR1: DDS_DATA_U: ", hex(read_U))
    
    print ("--------------------------------------------------------------")

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x81)
        time.sleep(0.000001)    #1us delay
        read_L = Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)
        read_U = Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U)
        print ("CFR2: DDS_DATA_L: ", hex(read_L))
        print ("CFR2: DDS_DATA_U: ", hex(read_U))

    #----------------------------------------------------------
    '''
    
    return True    

def PE_central_reg():

    #-----------For resource 0-----------------------------------------------------
        Mpt_Eval_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_TERM_CTL, 0xE481)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_MON_CTL, 0x4E4E)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_PWR_DN, 0x022)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_FN_DLY_DAC_CTL, 0x831C)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_LPF_CTL1, 0xDC1F)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_LPF_CTL2, 0x0001)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_LPF_CTL3, 0x0000)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_BGTC_ADJ, 0x0000)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_RES, 0x0000)
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_PLL_CTL, 0xC30F)
    
    #-----------For resource 8-----------------------------------------------------
    Mpt_Eval_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', 8)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_TERM_CTL, 0xE481)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_MON_CTL, 0x4E4E)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_PWR_DN, 0x022)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_FN_DLY_DAC_CTL, 0x831C)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_LPF_CTL1, 0xDC1F)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_LPF_CTL2, 0x0001)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_LPF_CTL3, 0x0000)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_BGTC_ADJ, 0x0000)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_RES, 0x0000)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CEN_PLL_CTL, 0xC30F)

    
        for rsrcs in range(0, len(segIdRsrc)):
                Mpt_Eval_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', rsrcs)
                Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_FLG_STAT,0x2000)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_ANG_CTL,0x0A80)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_PMU_CTL,0x0000)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_LVL_SEL_PMU_CTL,0x0000)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_EN_PATH_CTL,0xF005)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_DA_PATH_CTL,0x0014)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_CMP_A_PATH_CTL,0x0200)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_CMP_B_PATH_CTL,0x0000)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_EN_DLY_ADJ,0x3C00)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_DA_DLY_ADJ,0x3C00)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_CMP_A_DLY_ADJ,0x3C00)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_CMP_B_DLY_ADJ,0x3C00)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_RAF_CTL,0x0000)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_RNG_OSC,0x0000)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_F0,0x417D)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_F1,0x7D05)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_F2,0x5794)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_ICLAMP_DPC_CTL,0x007F)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_PWR_DN1,0x9FC7)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_PWR_DN2,0xB077)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_PWR_DN3,0x101D)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_ILOAD_COMP,0x0000)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_MON_CTL,0x7777)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_DIAG,0x0000)


    assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)
    
    return True


    


def clearPEtrainningMemDict():
    global pe_inter_train_setup_mem_dict
    pe_inter_train_setup_mem_dict.clear()
    
    pe_inter_train_setup_mem_dict[0] = ["TX Channel 0 L", "  | TXL0 |","-","-","-","NA","-","-","-","-","-","-","-","-"]
        pe_inter_train_setup_mem_dict[1] = ["TX Channel 0 U", "  | TXU0 |","NA","NA","-","NA","-","-","-","-","-","-","-","-"]
        pe_inter_train_setup_mem_dict[2] = ["TX Channel 1 L", "  | TXL1 |","-","-","-","NA","-","-","-","-","-","-","-","-"]
        pe_inter_train_setup_mem_dict[3] = ["TX Channel 1 U", "  | TXU1 |","NA","NA","-","NA","-","-","-","-","-","-","-","-"]
        pe_inter_train_setup_mem_dict[4] = ["              ", "  |      | ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  "]
        pe_inter_train_setup_mem_dict[5] = ["              ", "  |      | ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  "]
        pe_inter_train_setup_mem_dict[6] = ["RX Channel 0 L", "  | RXL0 |","-","-","NA","-","-","-","-","-","-","-","-","-"]
        pe_inter_train_setup_mem_dict[7] = ["RX Channel 0 U", "  | RXU0 |","NA","NA","NA","-","-","-","-","-","-","-","-","-"]
        pe_inter_train_setup_mem_dict[8] = ["RX Channel 1 L", "  | RXL1 |","-","-","NA","-","-","-","-","-","-","-","-","-"]
        pe_inter_train_setup_mem_dict[9] = ["RX Channel 1 U", "  | RXU1 |","NA","NA","NA","-","-","-","-","-","-","-","-","-"]


def clearClockSetupMemDict():
    global clock_setup_mem_dict
    clock_setup_mem_dict.clear()

    clock_setup_mem_dict[0]  = ["Slot                ",  " ","12 "," "," ", "MPT EVAL"]
        clock_setup_mem_dict[1]  = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[2]  = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[3]  = ["Moon Type           ",  "[MTYP]","-"," "," ", " "]
        clock_setup_mem_dict[4]  = ["Ref50 Moon Cntr     ",  "[RCNT]","-"," "," ", " "]
        clock_setup_mem_dict[5]  = ["DDS Moon Cntr       ",  "[DCNT]","-"," "," ", " "]
        clock_setup_mem_dict[6]  = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[7]  = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[8]  = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[9]  = ["Force Clk Mask      ",  "[FMSK]","1"," "," ", " "]
        clock_setup_mem_dict[10] = ["Ph Adj loop en      ",  "[LPEN]","- "," "," ", " "]
        clock_setup_mem_dict[11] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[12] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[13] = ["Moon Phase ADC Req  ",  "[PREQ]","-"," "," ", " "]
        clock_setup_mem_dict[14] = ["Seq Period          ",  "[SPER]","-"," "," ", " "]
        clock_setup_mem_dict[15] = ["Seq Freq            ",  "[SFRQ","-"," "," ", " "]
    clock_setup_mem_dict[16] = ["Frequency Tuning Word",  "","-"," "," ", " "]
        clock_setup_mem_dict[17] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[18] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[19] = ["Seq DIVN Clk        ",  "-","- "," "," ", " "]
        clock_setup_mem_dict[20] = ["DDS Phase Offset    ",  "[DPOW]","-"," "," ", " "]
    clock_setup_mem_dict[21] = ["Phase Offset Word    ",  "","-"," "," ", " "]
        clock_setup_mem_dict[22] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[23] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[24] = ["Seq PLL DRP Addr    ",  "[DRPA]","-"," "," ", " "]
        clock_setup_mem_dict[25] = ["Set PLL DRP Data    ",  "[DRPD]","-"," "," ", " "]
        clock_setup_mem_dict[26] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[27] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[28] = ["PE0 training cmp En ",  "[CMP0]","-"," "," ", " "]
        clock_setup_mem_dict[29] = ["PE1 training cmp En ",  "[CMP1]","-"," "," ", " "]
        clock_setup_mem_dict[30] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[31] = ["                    ",  " "," "," "," ", " "]
        clock_setup_mem_dict[32] = ["FPGA Reset          ",  "[FRST]","-"," "," ", " "]
    clock_setup_mem_dict[33] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[34] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[35] = ["CFR1 Register       ",  "[CFR1]", "-", "","",   " "]
        clock_setup_mem_dict[36] = ["CFR2 Register       ",  "[CFR2]", "-", "","",   " "]
    clock_setup_mem_dict[37] = ["PCR0 Register       ",  "[FTW]", "-", "","",   " "]
    

def clearStatusMemDict():
    global status_mem_dict
    status_mem_dict.clear()
        
        status_mem_dict[0]  = ["FPGA REV                ","major:minor:rev"]
    status_mem_dict[1]  = ["                        "," "]
    status_mem_dict[2]  = ["                        "," "]
    status_mem_dict[3]  = ["REF50_Lock              ","-"]
    status_mem_dict[4]  = ["CLK100_Lock             ","-"]
    status_mem_dict[5]  = ["SEGCLK_Lock             ","-"]
    status_mem_dict[6]  = ["SEQCLK_Lock             ","-"]
    status_mem_dict[7]  = ["MGTCLK_Lock             ","-"]
    status_mem_dict[8]  = ["                        "," "]
    status_mem_dict[9]  = ["                        "," "]
    status_mem_dict[10] = ["Phase Adjustment Status ","-"]
    status_mem_dict[11] = ["Phase Adjustment Error  ","-"]
    status_mem_dict[12] = ["ADC Status              ","-"]
        

def clearAll():
    clearPEtrainningMemDict()
    clearClockSetupMemDict()
    clearStatusMemDict()

#--- End of Dictionaries---


#------------------- Utilities -------------------

# This function refresh all dictionaries content
def refresh():
    getPEtrainningSetupData()
    getClock_SetupData()
    getStatusData()


# This function prints all dictionaries, it is used in console version
def dumpValues():
    printDict(pe_inter_train_setup_mem_dict)
    printDict(clock_setup_mem_dict)
    printDict(status_mem_dict)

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
    Mpt_Eval_Reg.setResource(rsrc)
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
def getPEtrainningSetupData():

    
    clearPEtrainningMemDict()
    global pe_inter_train_setup_mem_dict
    global Mpt_Eval_Reg
    #global rx_index_value
    
    
    training_setup1=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_CLK_CTL)
    training_setup2=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TX_FRC)
    training_setup3=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TX_PHASE)
    training_setup4=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0)
    training_setup5=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1)
    training_setup6=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR)
    training_setup7=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR)
    training_setup8=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_RX_RB)

    '''
    data = 0
    print ("I am here")
    print ("segIdRsrc list is ", segIdRsrc)
    for rsrcs in range(0, len(segIdRsrc)):
        print ("Writing to PE_CH_DIAG")
        Mpt_Eval_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', rsrcs)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_CH_DIAG, data)
        data += 1
    '''
    rx_lst=[]
    for rsrcs in range(0, len(segIdRsrc)):
        Mpt_Eval_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', rsrcs)
        rd = Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_RX_RB)        
        rx_lst.append(rd)    

    assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)
    
    
    csl_tx0 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_SEL) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_SEL_OFFSET 
    csl_tx1 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_SEL) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_SEL_OFFSET 
    csl_rx0 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_SEL) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_SEL_OFFSET
    csl_rx1 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_SEL) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_SEL_OFFSET
    
    cph_tx0 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_PHASE) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_PHASE_OFFSET
        cph_tx1 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_PHASE) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_PHASE_OFFSET
        cph_rx0 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_PHASE) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_PHASE_OFFSET
        cph_rx1 = (training_setup1 & PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_PHASE) >> PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_PHASE_OFFSET
    
    txd_tx0 = toHex((training_setup2 & PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT0) >> PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT0_OFFSET)
    txd_tx1 = toHex((training_setup2 & PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT1) >> PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT1_OFFSET)
    txd_tx2 = toHex((training_setup2 & PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT2) >> PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT2_OFFSET)
    txd_tx3 = toHex((training_setup2 & PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT3) >> PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT3_OFFSET)
    

    dph_tx0 = (training_setup3 & PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE0) >> PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE0_OFFSET 
    dph_tx1 = (training_setup3 & PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE1) >> PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE1_OFFSET
    dph_tx2 = (training_setup3 & PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE2) >> PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE2_OFFSET
    dph_tx3 = (training_setup3 & PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE3) >> PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE3_OFFSET

    dph_rx0 = (training_setup4 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0_OFFSET
        dph_rx1 = (training_setup4 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE1) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1_OFFSET
        dph_rx2 = (training_setup5 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE0) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0_OFFSET
        dph_rx3 = (training_setup5 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1_OFFSET
    
    #trs_tx0 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX0) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX0_OFFSET
    #trs_tx1 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX1) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX1_OFFSET
    #trs_tx2 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX2) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX2_OFFSET
    #trs_tx3 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX3) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX3_OFFSET
    
    #trs_rx0 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX0) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX0_OFFSET
        #trs_rx1 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX1) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX1_OFFSET
        #trs_rx2 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX2) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX2_OFFSET
        #trs_rx3 = (training_setup6 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX3) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX3_OFFSET

    training_busy = (training_setup7 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_BUSY) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_BUSY_OFFSET
    
    #Forcing training_busy value to 8 bits binary value----------------------------------
    training_busy_ary=['']
    for k in range(8):
        training_busy_ary=[i+j for i in ['0','1'] for j in training_busy_ary]    
    
    training_busy = training_busy_ary[training_busy]
    #------------------------------------------------------------------------------------
    
    #rx_data0 = toHex((training_setup8 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0_OFFSET & 0xFFFFFFFF)
    #rx_data1 = toHex((training_setup8 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1_OFFSET & 0xFFFFFFFF)
    #rx_data2 = toHex((training_setup9 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0_OFFSET & 0xFFFFFFFF  )
        #rx_data3 = toHex((training_setup9 & PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1) >> PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1_OFFSET & 0xFFFFFFFF )


    rx_data0 = toHex((training_setup8 & 0x3F))
        rx_data1 = toHex((training_setup8 & 0xc0) >> 6)
        rx_data2 = toHex((training_setup8 & 0x3F)) 
        rx_data3 = toHex((training_setup8 & 0xc0) >> 6)


    
    sweep_data=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_ADR) & ~0x3f    
    Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.PE_TRAIN_ADR,(0x0 & 0x3f) | sweep_data)
    #---------
    #sweep_data1=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_ADR) & 0x3f
    #print"sweep data counter:", sweep_data1
    #--------    
    sweep_data_tx0=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) &  0xFFFFFFFF   )
    
    #---------
    #sweep_data1=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_ADR) & 0x3f
    #print"sweep data counter:", sweep_data1
    #---------
    sweep_data_tx1=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
    
    #------
    #sweep_data1=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_ADR) & 0x3f
    #print"sweep data counter:", sweep_data1
    #-------

    sweep_data_tx2=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
    sweep_data_tx3=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
    
    sweep_data_rx0=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
        sweep_data_rx1=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
        sweep_data_rx2=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
        sweep_data_rx3=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )

    sweep_value_tx0=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF  )
    sweep_value_tx1=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
    sweep_value_tx2=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
    sweep_value_tx3=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
    
    sweep_value_rx0=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
        sweep_value_rx1=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
        sweep_value_rx2=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )
        sweep_value_rx3=hex(Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT) & 0xFFFFFFFF )

    phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
    phase_select_tx0=hex((phSel_mh_ml & 0xff) )
    margin_low_tx0=hex((phSel_mh_ml & 0xff00) >> 8)
    margin_high_tx0=hex((phSel_mh_ml & 0xff0000) >> 16)
     
    phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
    phase_select_tx1=hex((phSel_mh_ml & 0xff))
        margin_low_tx1=hex((phSel_mh_ml & 0xff00) >> 8)
        margin_high_tx1=hex((phSel_mh_ml & 0xff0000) >> 16)

    phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
        phase_select_tx2=hex((phSel_mh_ml & 0xff))
        margin_low_tx2=hex((phSel_mh_ml & 0xff00) >> 8)
        margin_high_tx2=hex((phSel_mh_ml & 0xff0000) >> 16)
    
    phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
        phase_select_tx3=hex((phSel_mh_ml & 0xff))
        margin_low_tx3=hex((phSel_mh_ml & 0xff00) >> 8)
        margin_high_tx3=hex((phSel_mh_ml & 0xff0000) >> 16)

    
    phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
        phase_select_rx0=hex((phSel_mh_ml & 0xff))
        margin_low_rx0=hex((phSel_mh_ml & 0xff00) >> 8)
        margin_high_rx0=hex((phSel_mh_ml & 0xff0000) >> 16)

        phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
        phase_select_rx1=hex((phSel_mh_ml & 0xff))
        margin_low_rx1=hex((phSel_mh_ml & 0xff00) >> 8)
        margin_high_rx1=hex((phSel_mh_ml & 0xff0000) >> 16)

        phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
        phase_select_rx2=hex((phSel_mh_ml & 0xff))
        margin_low_rx2=hex((phSel_mh_ml & 0xff00) >> 8)
        margin_high_rx2=hex((phSel_mh_ml & 0xff0000) >> 16)

        phSel_mh_ml=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_DAT)
        phase_select_rx3=hex((phSel_mh_ml & 0xff))
        margin_low_rx3=hex((phSel_mh_ml & 0xff00) >> 8)
        margin_high_rx3=hex((phSel_mh_ml & 0xff0000) >> 16)


    pe_inter_train_setup_mem_dict[0] = ["TX Channel 0 L", "  | TXL0 |",csl_tx0,cph_tx0,txd_tx0,"NA"," "," "," "," "," ",dph_tx0,"-",training_busy[0],sweep_data_tx0,sweep_value_tx0,phase_select_tx0,margin_high_tx0,margin_low_tx0]
    
        pe_inter_train_setup_mem_dict[1] = ["TX Channel 0 U", "  | TXU0 |","NA","NA",txd_tx1,"NA"," "," "," "," "," ",dph_tx1,"-",training_busy[1],sweep_data_tx1,sweep_value_tx1,phase_select_tx1,margin_high_tx1,margin_low_tx1]
        pe_inter_train_setup_mem_dict[2] = ["TX Channel 1 L", "  | TXL1 |",csl_tx1,cph_tx1,txd_tx2,"NA"," "," "," "," "," ",dph_tx2,"-",training_busy[2],sweep_data_tx2,sweep_value_tx2,phase_select_tx2,margin_high_tx2,margin_low_tx2]
        pe_inter_train_setup_mem_dict[3] = ["TX Channel 1 U", "  | TXU1 |","NA","NA",txd_tx3,"NA"," "," "," "," "," ",dph_tx3,"-",training_busy[3],sweep_data_tx3,sweep_value_tx3,phase_select_tx3,margin_high_tx3,margin_low_tx3]
        pe_inter_train_setup_mem_dict[4] = ["              ", "  |      | ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  "]
        pe_inter_train_setup_mem_dict[5] = ["              ", "  |      | ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  ","  "]
    pe_inter_train_setup_mem_dict[6] = ["RX Channel 0 L", "  | RXL0 |",csl_rx0,cph_rx0,"NA",toHex(rx_lst[0]),toHex(rx_lst[1]),toHex(rx_lst[2]),toHex(rx_lst[3]),toHex(rx_lst[4]),toHex(rx_lst[5]),dph_rx0,"-",training_busy[4],sweep_data_rx0,sweep_value_rx0,phase_select_rx0,margin_high_rx0,margin_low_rx0]
        pe_inter_train_setup_mem_dict[7] = ["RX Channel 0 U", "  | RXU0 |","NA","NA","NA",toHex(rx_lst[6]),toHex(rx_lst[7])," "," "," "," ",dph_rx1,"-",training_busy[5],sweep_data_rx1,sweep_value_rx1,phase_select_rx1,margin_high_rx1,margin_low_rx1]
        pe_inter_train_setup_mem_dict[8] = ["RX Channel 1 L", "  | RXL1 |",csl_rx1,cph_rx1,"NA",toHex(rx_lst[8]),toHex(rx_lst[9]),toHex(rx_lst[10]),toHex(rx_lst[11]),toHex(rx_lst[12]),toHex(rx_lst[13]),dph_rx2,"-",training_busy[6],sweep_data_rx2,sweep_value_rx2,phase_select_rx2,margin_high_rx2,margin_low_rx2]
        pe_inter_train_setup_mem_dict[9] = ["RX Channel 1 U", "  | RXU1 |","NA","NA","NA",toHex(rx_lst[14]),toHex(rx_lst[15])," "," "," "," ",dph_rx3,"-",training_busy[7],sweep_data_rx3,sweep_value_rx3,phase_select_rx3,margin_high_rx3,margin_low_rx3]

    
    return pe_inter_train_setup_mem_dict


# Reading data for 'CPIN Trigger Source' table
def getClock_SetupData():

    clearClockSetupMemDict()
    global clock_setup_mem_dict
    global cfr2    

    
    clock_setup1=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT)
    clock_setup2=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.TGEN_CTL)    
    clock_setup3=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.TGEN_MOON_DDS_CNT)
    clock_setup4=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.SEQ_DIVN_CLK)
    clock_setup5=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.SEQ_DRP_ADR)    
    clock_setup6=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT)
    clock_setup7=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN)
    clock_setup8=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.RST)
    


    mtyp = (clock_setup1 & PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_MOON_TYP) >> PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_MOON_TYP_OFFSET
    rcnt = (clock_setup1 & PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_CVAL) >> PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_CVAL_OFFSET    
    dcnt = (clock_setup3 & PHX_MP1.SEG1.MEVAL.TGEN_MOON_DDS_CNT_CVAL) >> PHX_MP1.SEG1.MEVAL.TGEN_MOON_DDS_CNT_CVAL_OFFSET

    fmsk = (clock_setup2 & PHX_MP1.SEG1.MEVAL.TGEN_CTL_SEQ_REF_CLK_IN_MSK) >> PHX_MP1.SEG1.MEVAL.TGEN_CTL_SEQ_REF_CLK_IN_MSK_OFFSET
    lpen = (clock_setup2 & PHX_MP1.SEG1.MEVAL.TGEN_CTL_PH_ADJ_LOOP_EN) >> PHX_MP1.SEG1.MEVAL.TGEN_CTL_PH_ADJ_LOOP_EN_OFFSET
    preq = (clock_setup2 & PHX_MP1.SEG1.MEVAL.TGEN_CTL_MOON_PH_ADC_MEAS_VAL) >> PHX_MP1.SEG1.MEVAL.TGEN_CTL_MOON_PH_ADC_MEAS_VAL_OFFSET
    #preq = (clock_setup2 & PHX_MP1.SEG1.MEVAL.TGEN_CTL_RQ_MOON_PH_ADC_RD) >> PHX_MP1.SEG1.MEVAL.TGEN_CTL_RQ_MOON_PH_ADC_RD_OFFSET
    sdiv = (clock_setup4 & PHX_MP1.SEG1.MEVAL.SEQ_DIVN_CLK_VAL) >> PHX_MP1.SEG1.MEVAL.SEQ_DIVN_CLK_VAL_OFFSET
        sdiv = sdiv + 1
#-----------------------FTW---------------------------------------------------------------------------------------------------------------------------

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, (0x86))  #readng FTW

    time.sleep(0.000001)    #1us delay
    
    ftw_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF   #reading lower 32bits
    ftw_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))    & 0xFFFFFFFF  #reading upper 32bits
    
    ftw_lower = '{0:032b}'.format(ftw_lower)   #formating it to 32 bits
    ftw_upper = '{0:032b}'.format(ftw_upper)   #formating it to 32 bits

            

    ftw = str(ftw_upper) + str(ftw_lower)      #geting 64 bit value  
    bin_str ='0b'           #adding binary prefix      
    ftw = bin_str + ftw     #adding binary prefix to binary value
    
    ftw = int(ftw, 0)       #Converting from string to int
    ftw =float(ftw)         #

        
    sper = (ftw * 3 * 80)/(2**48)           #calculating time period in ns
        
    sfrq = 1000/sper              #Calculating frequency in MHz

    
#------------------------------------------------------------------------------------------------------------------------------------------------------    
    dpow = dpow1

    drpa = (clock_setup5 & PHX_MP1.SEG1.MEVAL.SEQ_DRP_ADR_ADR) >> PHX_MP1.SEG1.MEVAL.SEQ_DRP_ADR_ADR_OFFSET

    drpd_data = (clock_setup6 & PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT_DAT) >> PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT_DAT_OFFSET
    drpd_mask = (clock_setup6 & PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT_MSK) >> PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT_MSK_OFFSET
    
    
    cmp0 = (clock_setup7 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN0) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN0_OFFSET
    cmp1 = (clock_setup7 & PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN1) >> PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN1_OFFSET

    #frst = (clock_setup8 & PHX_MP1.SEG1.MEVAL.RST_FPGA_RST) >> PHX_MP1.SEG1.MEVAL.RST_FPGA_RST_OFFSET
    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x80)                         #reading from CFR1
        time.sleep(0.000001)    #1us delay 
    cfr1_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF   #reading lower 32bit 
        cfr1_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0xFFFFFFFF  #reading upper 32bit
    

    cfr1_lower = '{0:032b}'.format(cfr1_lower)   #formating it to 32 bits
        cfr1_upper = '{0:032b}'.format(cfr1_upper)   #formating it to 32 bits
        cfr1 = str(cfr1_upper) + str(cfr1_lower)
        bin_str ='0b'           #adding binary prefix
        cfr1 = bin_str + cfr1   #adding binary prefix to binary value
        cfr1 = int(cfr1, 0)       #from string to int



    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x81)                          #reading from CFR2
        time.sleep(0.000001)    #1us delay
    cfr2_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF    #reading lower 32bit
        cfr2_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0xFFFFFFFF   #reading upper 32bit

        cfr2_lower = '{0:032b}'.format(cfr2_lower)   #formating it to 32 bits
        cfr2_upper = '{0:032b}'.format(cfr2_upper)   #formating it to 32 bits
        cfr2 = str(cfr2_upper) + str(cfr2_lower)
        bin_str ='0b'           #adding binary prefix
        cfr2 = bin_str + cfr2   #adding binary prefix to binary value
        cfr2 = int(cfr2, 0)       #from string to int
    

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x86)                         #reading FTW
        time.sleep(0.000001)    #1us delay
    pcr0_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF   #reading lower 32bit
        pcr0_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0xFFFFFFFF  #reading upper 32bit

        pcr0_lower = '{0:032b}'.format(pcr0_lower)   #formating it to 32 bits
        pcr0_upper = '{0:032b}'.format(pcr0_upper)   #formating it to 32 bits
        pcr0 = str(pcr0_upper) + str(pcr0_lower)
        bin_str ='0b'           #adding binary prefix
        pcr0 = bin_str + pcr0   #adding binary prefix to binary value
        pcr0 = int(pcr0, 0)       #from string to int

    
    
    clock_setup_mem_dict[0]  = ["Slot                ",  " ",      slotNum, "","",    "MPT EVAL"]
        clock_setup_mem_dict[1]  = ["                    ",  " ",      " ", "","",    " "]
        clock_setup_mem_dict[2]  = ["                    ",  " ",      " ", "","",    " "]
        clock_setup_mem_dict[3]  = ["Moon Type           ",  "[MTYP]", mtyp, "","",   " "]
        clock_setup_mem_dict[4]  = ["Ref50 Moon Cntr     ",  "[RCNT]", rcnt, "","",   " "]
        clock_setup_mem_dict[5]  = ["DDS Moon Cntr       ",  "[DCNT]", dcnt, "","",   " "]
        clock_setup_mem_dict[6]  = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[7]  = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[8]  = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[9]  = ["Force Clk Mask      ",  "[FMSK]", "-", "","",   " "]
        clock_setup_mem_dict[10] = ["Ph Adj loop en      ",  "[LPEN]", lpen, "","",   " "]
        clock_setup_mem_dict[11] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[12] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[13] = ["Moon Phase ADC Req  ",  "[PREQ]", preq, "","",   " "]
        clock_setup_mem_dict[14] = ["Seq Period          ",  "[SPER]", sper, "ns","",   ""]
        clock_setup_mem_dict[15] = ["Seq Freq            ",  "[SFRQ]", sfrq, "MHz","",   ""]
    clock_setup_mem_dict[16] = ["Frequency Tuning Word",  "", hex(int(ftw)), "","",   ""]
        clock_setup_mem_dict[17] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[18] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[19] = ["Seq DIVN Clk        ",  "-", sdiv, "","",   " "]
    clock_setup_mem_dict[20] = ["DDS Phase Offset    ",  "[DPOW]", dpow, "ps","",   ""]
    clock_setup_mem_dict[21] = ["Phase Offset Word   ",  "",pow_val, "","",   ""]
        clock_setup_mem_dict[22] = ["                    ",  " ",      " ",   "","",  " "]
        clock_setup_mem_dict[23] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[24] = ["Seq PLL DRP Addr    ",  "[DRPA]", drpa, "","",   " "]
        clock_setup_mem_dict[25] = ["Set PLL DRP Data    ",  "[DRPD]", hex(drpd_mask), ",",hex(drpd_data),   " "]
        clock_setup_mem_dict[26] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[27] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[28] = ["PE0 training cmp En ",  "[CMP0]", cmp0, "","",   " "]
        clock_setup_mem_dict[29] = ["PE1 training cmp En ",  "[CMP1]", cmp1,  "","",  " "]
        clock_setup_mem_dict[30] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[31] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[32] = ["FPGA Reset          ",  "[FRST]", "-", "","",   " "]
    clock_setup_mem_dict[33] = ["                    ",  " ",      " ",  "","",   " "]
        clock_setup_mem_dict[34] = ["                    ",  " ",      " ",  "","",   " "]
    clock_setup_mem_dict[35] = ["CFR1 Register       ",  "[CFR1]", hex(cfr1), "","",   " "]
    clock_setup_mem_dict[36] = ["CFR2 Register       ",  "[CFR2]", hex(cfr2), "","",   " "]
        clock_setup_mem_dict[37] = ["PCR0 Register       ",  "[FTW]", hex(pcr0), "","",   " "]
    
    return clock_setup_mem_dict


# Reading data for 'CPIN Trigger Mask/Match' table
def getStatusData():

    clearStatusMemDict()
    global status_mem_dict
    
    status0=Mpt_Eval_Reg.read(PHX_MP1.SEG0.CPIN.FPGA_REV)
    status1=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.STATUS)
    status2=Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.TGEN_CTL)
    

    chip_id = Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.PE_CEN_CHIP_ID)
    fpga_rev_rev = (status0 & PHX_MP1.SEG0.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG0.CPIN.FPGA_REV_REV_OFFSET
    fpga_rev_minor = (status0 & PHX_MP1.SEG0.CPIN.FPGA_REV_MINOR) >> PHX_MP1.SEG0.CPIN.FPGA_REV_MINOR_OFFSET
    fpga_rev_major = (status0 & PHX_MP1.SEG0.CPIN.FPGA_REV_MAJOR) >> PHX_MP1.SEG0.CPIN.FPGA_REV_MAJOR_OFFSET
    
        ref50_lock = (status1 & PHX_MP1.SEG1.MEVAL.STATUS_REF50_LOCK) >> PHX_MP1.SEG1.MEVAL.STATUS_REF50_LOCK_OFFSET
    clk100_lock = (status1 & PHX_MP1.SEG1.MEVAL.STATUS_CLK100_LOCK) >> PHX_MP1.SEG1.MEVAL.STATUS_CLK100_LOCK_OFFSET    
    segclk_lock = (status1 & PHX_MP1.SEG1.MEVAL.STATUS_SEGCLK_LOCK) >> PHX_MP1.SEG1.MEVAL.STATUS_SEGCLK_LOCK_OFFSET
    seqclk_lock = (status1 & PHX_MP1.SEG1.MEVAL.STATUS_SEQCLK_LOCK) >> PHX_MP1.SEG1.MEVAL.STATUS_SEQCLK_LOCK_OFFSET    
    mgtclk_lock = (status1 & PHX_MP1.SEG1.MEVAL.STATUS_MGTCLK_LOCK) >> PHX_MP1.SEG1.MEVAL.STATUS_MGTCLK_LOCK_OFFSET

    phs_status = (status2 & PHX_MP1.SEG1.MEVAL.TGEN_CTL_PH_ADJ_LOOP_STAT) >> PHX_MP1.SEG1.MEVAL.TGEN_CTL_PH_ADJ_LOOP_STAT_OFFSET
    if(phs_status==1):
        phs_stat="Busy"
    elif(phs_status==0):
        phs_stat="Idle"

    phs_error = (status2 & PHX_MP1.SEG1.MEVAL.TGEN_CTL_PH_ADJ_LOOP_ERR) >> PHX_MP1.SEG1.MEVAL.TGEN_CTL_PH_ADJ_LOOP_ERR_OFFSET
    adc_status = (status2 & PHX_MP1.SEG1.MEVAL.TGEN_CTL_MOON_PH_ADC) >> PHX_MP1.SEG1.MEVAL.TGEN_CTL_MOON_PH_ADC_OFFSET
    if(adc_status==1):
                adc_stat="Busy"
        elif(adc_status==0):
                adc_stat="Idle"


    status_mem_dict[0]  = ["FPGA REV                "," ",fpga_rev_major,":",fpga_rev_minor,":",fpga_rev_rev]
    status_mem_dict[1]  = ["CHIP ID                 "," ",hex(chip_id)]
        status_mem_dict[2]  = ["                        "," "," "]
        status_mem_dict[3]  = ["                        "," "," "]
        status_mem_dict[4]  = ["REF50_Lock              "," ",ref50_lock]
        status_mem_dict[5]  = ["CLK100_Lock             "," ",clk100_lock]
        status_mem_dict[6]  = ["SEGCLK_Lock             "," ",segclk_lock]
        status_mem_dict[7]  = ["SEQCLK_Lock             "," ",seqclk_lock]
        status_mem_dict[8]  = ["MGTCLK_Lock             "," ",mgtclk_lock]
        status_mem_dict[9]  = ["                        "," "," "]
        status_mem_dict[10]  = ["                        "," "," "]
        status_mem_dict[11] = ["Phase Adjustment Status "," ",phs_stat]
        status_mem_dict[12] = ["Phase Adjustment Error  "," ",phs_error]
        status_mem_dict[13] = ["ADC Status              "," ",adc_stat]

    return status_mem_dict
#Writing to Register======================================================================
#==========Clock Setup====================================================================
def setmtyp(mtyp_val):
        if(not checkSlot()):
                return False

    
    if(mtyp_val=="minor"):
        mtyp_val=0

    if(mtyp_val=="major"):
        mtyp_val=1
    
    #reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT) & ~0x4000 
          #Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT, (((mtyp_val << PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_TYP_OFFSET) & PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_TYP) | reg_rd) | PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_TYP_WE)


    Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT, (mtyp_val << PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_MOON_TYP_OFFSET  ) | PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_MOON_TYP_WE)

        getClock_SetupData()
        return True

def setrcnt(rcnt_val):
        if(not checkSlot()):
                return False

    #reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT) & ~0x1fff
        #Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT, (((rcnt_val << PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_REF50_OFFSET)& PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_REF50) | reg_rd) | PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_REF50_WE)

    Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT, (rcnt_val << PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_CVAL_OFFSET) | PHX_MP1.SEG1.MEVAL.TGEN_MOON_REF50_CNT_CVAL_WE)

        getClock_SetupData()
        return True

def setdcnt(dcnt_val):
        if(not checkSlot()):
                return False

    #reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT) & ~0x7fff0000
        #Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT, (((dcnt_val << PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_DDS_OFFSET)& PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_DDS) | reg_rd) | PHX_MP1.SEG1.MEVAL.TGEN_MOON_CNT_MOON_DDS_WE)


    Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.TGEN_MOON_DDS_CNT, (dcnt_val))    


        getClock_SetupData()
        return True

def setfmsk(fmsk_val):
        if(not checkSlot()):
                return False

    reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.TGEN_CTL) & ~0x8
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.TGEN_CTL, (((fmsk_val << PHX_MP1.SEG1.MEVAL.TGEN_CTL_SEQ_REF_CLK_IN_MSK_OFFSET) & 0x8 ) | reg_rd))

        getClock_SetupData()
        return True

def setlpen(lpen_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.TGEN_CTL) & ~0x1
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.TGEN_CTL, (((lpen_val << PHX_MP1.SEG1.MEVAL.TGEN_CTL_PH_ADJ_LOOP_EN_OFFSET) & 0x1 ) | reg_rd))

        getClock_SetupData()
        return True

def setpreq(preq_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.TGEN_CTL) & ~0x10000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.TGEN_CTL, (((preq_val << PHX_MP1.SEG1.MEVAL.TGEN_CTL_RQ_MOON_PH_ADC_RD_OFFSET) & 0x10000 ) | reg_rd))

        getClock_SetupData()
        return True



def setsper(sper_val):
        if(not checkSlot()):
                return False
    
    global ftw_val
    
    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x81)                            #reading from CFR2
        time.sleep(0.000001)                                                              #1us delay
        cfr2_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF      #reading lower bits
        cfr2_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0x0     #reading upper bits


    cfr2_lower = hex(cfr2_lower).rstrip("L")                               #stripping of L
    cfr2_lower = int(cfr2_lower,0)                           #converting back to int        
    cfr2_upper = hex(cfr2_upper).rstrip("L")
        cfr2_upper = int(cfr2_upper, 0)


    
        cfr2_lower = '{0:032b}'.format(cfr2_lower)   #formating it to 32 bits
        cfr2_upper = '{0:032b}'.format(cfr2_upper)   #formating it to 32 bits
        cfr2 = str(cfr2_upper) + str(cfr2_lower)     #combining lower and upper to get 64 bits value
        bin_str ='0b'                                #adding binary prefix
        cfr2 = bin_str + cfr2                        #adding binary prefix to binary value
        cfr2 = int(cfr2, 2)                          #Converting it to int

    cfr2_new = cfr2                              


    cfr2 = (cfr2 & 0x600000) >> 21              # CFR2<22:21>


    #-----------------------------------------------------------------------------------
    #  CFR2<22:21> = 11 RF Divider R = 8
    #  CFR2<22:21> = 10 RF Divider R = 4
    #  CFR2<22:21> = 01 RF Divider R = 2
    #  CFR2<22:21> = 00 RF Divider R = 1                            
    #------------------------------------------------------------------------------------

    if(sper_val >= 12.01 and sper_val <= 15.0):
                if(hex(cfr2).rstrip("L") == '0x2'):
            #cfr2 = hex(cfr2_new).rstrip("L")
                        #cfr2 = int(cfr2,16)
            cfr2=(cfr2_new & ~0x600000) | 0x600000           #RF Divider = 8

             
            lower_32bit = cfr2 & 0xffffffff                  #lower 32 bits
                upper_32bit = (cfr2 & 0xffffffff00000000) >> 32  #upper 32 bits
            

                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, lower_32bit)  #writing lower 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, upper_32bit)  #writing upper 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x1)            #writing to CFR2
                        time.sleep(0.000001)                                            #1us delay
        else:
            print("RF divider doesn't need to be changed")

        if(sper_val >= 7.5 and sper_val <= 12.0):
                if(hex(cfr2).rstrip("L") == '0x3'):
            #cfr2 = hex(cfr2_new).rstrip("L")
            #cfr2 = int(cfr2,16)
            cfr2=(cfr2_new & ~0x600000) | 0x400000             #RF Divider = 4

                        lower_32bit = cfr2 & 0xffffffff                     #lower 32 bits
                        upper_32bit = (cfr2 & 0xffffffff00000000) >> 32     #upper 32 bits
            

                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, lower_32bit)  #writing lower 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, upper_32bit)  #writing upper 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x1)            #writing to CFR2
                        time.sleep(0.000001)                                             #1us delay
        else:
            print("RF divider doesn't need to be changed")

    
        Seq_DIVN = 3
    
    inst_val = 0x06    
    Seq_period_ns = float(sper_val)
    FTW = ((2** 48) * Seq_period_ns )/(Seq_DIVN * 80)
    
    ftw_val=FTW
    FTW = int(FTW)
        
    lower_32bit = FTW & 0xffffffff
    upper_32bit = (FTW & 0xffffffff00000000) >> 32


        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, (lower_32bit))
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, (upper_32bit))    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, (inst_val))
    
    time.sleep(0.000001)    #1us delay


        getClock_SetupData()
        return True


#-------------------For Debug----------------------------------------------
'''
def setsfrq(sfrq_val):
        if(not checkSlot()):
                return False
    
    global ftw_val

    inst_val = 0x06
    
    

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x81)
        time.sleep(0.000001)    #1us delay
        cfr2_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF
        cfr2_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0xFFFFFFFF

    #while (cfr2_upper == 0x7f00):
        #    cfr2_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0xFFFFFFFF
    #    print ("upperBits immediately after reading: ",hex(cfr2_upper))


    cfr2_lower = hex(cfr2_lower).rstrip("L")
    cfr2_lower = int(cfr2_lower,0)
    cfr2_upper = hex(cfr2_upper).rstrip("L")
        cfr2_upper = int(cfr2_upper,0)

    print ("#-------Reading lower and upper bits--------------------")
    print ("lowerBits: after stripping off ",hex(cfr2_lower))
        print ("upperBits: after stripping off ",hex(cfr2_upper))

    
        cfr2_lower = '{0:032b}'.format(cfr2_lower)   #formating it to 32 bits
        cfr2_upper = '{0:032b}'.format(cfr2_upper)   #formating it to 32 bits
        cfr2 = str(cfr2_upper) + str(cfr2_lower)
        bin_str ='0b'           #adding binary prefix
        cfr2 = bin_str + cfr2   #adding binary prefix to binary value
        cfr2 = int(cfr2, 0)       #Converting it to int

    print ("#---------Printing CFR2 value--------------------")
    print ("upper bits + lower bits: ",hex(cfr2))
    #-----------------------------------------------------------------------------------
    #  CFR2<22:21> = 11 RF Divider R = 8
    #  CFR2<22:21> = 10 RF Divider R = 4
    #  CFR2<22:21> = 01 RF Divider R = 2
    #  CFR2<22:21> = 00 RF Divider R = 1                            
    #------------------------------------------------------------------------------------
    if(sfrq_val >= 66.6 and sfrq_val <= 83.2):
                if(hex(cfr2) == '0x480007'):
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, 0x680007)
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, 0x0)
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x1)
                        time.sleep(0.000001)    #1us delay
        else:
            print ("RF divider doesn't need to be changed")

        if(sfrq_val >= 83.3 and sfrq_val <= 133):
                if(hex(cfr2) == '0x680007'):
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, 0x480007)
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, 0x0)
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x1)
                        time.sleep(0.000001)    #1us delay
        else:
            print ("RF divider doesn't need to be changed")
    print ("#==========================================================================================")
    
    
        Seq_DIVN = 3

    Seq_period_ns=(1.0/sfrq_val) * 1000    

    FTW = 2** 48 * (Seq_period_ns)/(Seq_DIVN * 80)
    ftw_val=FTW    
    FTW = int(FTW)
    
    lower_32bit = FTW & 0xffffffff
        upper_32bit = (FTW & 0xffffffff00000000) >> 32
    
    print"~~~lower_32bit",hex(lower_32bit)
    print"~~~upper_32bit",hex(upper_32bit)     

    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, (lower_32bit))
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, (upper_32bit))        
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, (inst_val))


    time.sleep(0.000001)    #1us delay
    
    print ("++++++++++++++++++++++Reading back the registers before calling Refresh++++++++++++++++++++++++")
    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x81)
        time.sleep(0.000001)    #1us delay
        cfr2_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF
        cfr2_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0xFFFFFFFF

        cfr2_lower = hex(cfr2_lower).rstrip("L")
        cfr2_lower = int(cfr2_lower,16)
        cfr2_upper = hex(cfr2_upper).rstrip("L")
        cfr2_upper = int(cfr2_upper,16)

        print ("#-------Reading lower and upper bits--------------------")
        print ("lowerBits: after stripping off ",hex(cfr2_lower))
        print ("upperBits: after stripping off ",hex(cfr2_upper))

    print ("+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++")


        getClock_SetupData()
        return True
'''
#----------------------------------------------------------------------------------------------------------

def setsfrq(sfrq_val):
        if(not checkSlot()):
                return False
    
    global ftw_val           

    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x81)                            #reading from CFR2
        time.sleep(0.000001)                                                              #1us delay
        cfr2_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF      #reading lower bits
        cfr2_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0x0     #reading upper bits


    cfr2_lower = hex(cfr2_lower).rstrip("L")                               #stripping of L
    cfr2_lower = int(cfr2_lower,0)                           #converting back to int        
    cfr2_upper = hex(cfr2_upper).rstrip("L")
        cfr2_upper = int(cfr2_upper, 0)


    
        cfr2_lower = '{0:032b}'.format(cfr2_lower)   #formating it to 32 bits
        cfr2_upper = '{0:032b}'.format(cfr2_upper)   #formating it to 32 bits
        cfr2 = str(cfr2_upper) + str(cfr2_lower)     #combining lower and upper to get 64 bits value
        bin_str ='0b'                                #adding binary prefix
        cfr2 = bin_str + cfr2                        #adding binary prefix to binary value
        cfr2 = int(cfr2, 2)                          #Converting it to int

    cfr2_new = cfr2                              


    cfr2 = (cfr2 & 0x600000) >> 21              # CFR2<22:21>


    #-----------------------------------------------------------------------------------
    #  CFR2<22:21> = 11 RF Divider R = 8
    #  CFR2<22:21> = 10 RF Divider R = 4
    #  CFR2<22:21> = 01 RF Divider R = 2
    #  CFR2<22:21> = 00 RF Divider R = 1                            
    #------------------------------------------------------------------------------------

    if(sfrq_val >= 66.6 and sfrq_val <= 83.2):
                if(hex(cfr2).rstrip("L") == '0x2'):
            #cfr2 = hex(cfr2_new).rstrip("L")
                        #cfr2 = int(cfr2,16)
            cfr2=(cfr2_new & ~0x600000) | 0x600000           #RF Divider = 8

             
            lower_32bit = cfr2 & 0xffffffff                  #lower 32 bits
                upper_32bit = (cfr2 & 0xffffffff00000000) >> 32  #upper 32 bits
            

                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, lower_32bit)  #writing lower 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, upper_32bit)  #writing upper 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x1)            #writing to CFR2
                        time.sleep(0.000001)                                            #1us delay
        else:
            print("RF divider doesn't need to be changed")

        if(sfrq_val >= 83.3 and sfrq_val <= 133):
                if(hex(cfr2).rstrip("L") == '0x3'):
            #cfr2 = hex(cfr2_new).rstrip("L")
            #cfr2 = int(cfr2,16)
            cfr2=(cfr2_new & ~0x600000) | 0x400000             #RF Divider = 4

                        lower_32bit = cfr2 & 0xffffffff                     #lower 32 bits
                        upper_32bit = (cfr2 & 0xffffffff00000000) >> 32     #upper 32 bits
            

                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, lower_32bit)  #writing lower 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, upper_32bit)  #writing upper 32bit
                        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x1)            #writing to CFR2
                        time.sleep(0.000001)                                             #1us delay
        else:
            print("RF divider doesn't need to be changed")


    
        Seq_DIVN = 3

    Seq_period_ns=(1.0/sfrq_val) * 1000             #calculating time period in ns 

    FTW = ((2** 48) * Seq_period_ns)/(Seq_DIVN * 80)   #calcualting FTW
    ftw_val=FTW    
    FTW = int(FTW)                                   #FTW-->float to int
    
    lower_32bit = FTW & 0xffffffff                   #lower 32 bits
        upper_32bit = (FTW & 0xffffffff00000000) >> 32   #upper 32 bits
    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, (lower_32bit))   #writing lower 32bit
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, (upper_32bit))   #writing upper 32bit        
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x6)               #writing to PCR0

    time.sleep(0.000001)                                                #1us delay
    
    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x81)                        #reading from CFR2 
        time.sleep(0.000001)    #1us delay
        cfr2_lower = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_L)) & 0xFFFFFFFF   #reading lower 32bit
        cfr2_upper = (Mpt_Eval_Reg.read(PHX_MP1.SEG1.MEVAL.DDS_DATA_U))  & 0xFFFFFFFF  #reading upper 32bit

        cfr2_lower = hex(cfr2_lower).rstrip("L")
        cfr2_lower = int(cfr2_lower,0)
        cfr2_upper = hex(cfr2_upper).rstrip("L")
        cfr2_upper = int(cfr2_upper,0)



        getClock_SetupData()
        return True


def setdpow(dpow_val):
        if(not checkSlot()):
                return False
    global pow_val
    global dpow1
    global ftw_val    

    
    dpow1 = dpow_val
    

    inst_val = 0x06
        #write_val =0
        #read_val =1

    desired_ps_delay = dpow_val
    
    POW = float(desired_ps_delay)/(80000/(2** 14))
    pow_val=POW

    ftw_val=int(ftw_val)

        lower_32bit = ftw_val & 0xffffffff
        upper_bit = (ftw_val & 0xffffffff00000000) >> 32
    
    POW = int(POW)    
    POW = str(POW) + str(upper_bit) 
    POW = int(POW)
    #pow_val=POW

        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_L, (lower_32bit))
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_DATA_U, (POW)) 
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, (inst_val))


        getClock_SetupData()
        return True


def setdrpa(drpa_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.SEQ_DRP_ADR) & ~0x7f
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.SEQ_DRP_ADR, (((drpa_val << PHX_MP1.SEG1.MEVAL.SEQ_DRP_ADR_ADR_OFFSET) & 0x7f ) | reg_rd))

        getClock_SetupData()
        return True

def setdrpd(drpd_val0, drpd_val1):
        if(not checkSlot()):
                return False
        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT) & ~0xffff0000
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT, (((drpd_val0 << PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT_MSK_OFFSET) & 0xffff0000 ) | reg_rd))
    
    reg_rd= Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT) & ~0xffff
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT, (((drpd_val1 << PHX_MP1.SEG1.MEVAL.SEQ_DRP_DAT_DAT_OFFSET) & 0xffff ) | reg_rd))

        getClock_SetupData()
        return True


def setcmp0(cmp0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN) & ~0xff
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN, (((cmp0_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN0_OFFSET) & 0xff ) | reg_rd) | PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN0_WE)

        getClock_SetupData()
        return True



def setcmp1(cmp1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN) & ~0xff0000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN, (((cmp1_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN1_OFFSET) & 0xff0000 ) | reg_rd) |PHX_MP1.SEG1.MEVAL.PE_TRAIN_EN_EN1_WE)

        getClock_SetupData()
        return True

def setfrst(frst_val):
        if(not checkSlot()):
                return False
    
        #reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.RST) & ~0x1
        #Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.RST, (((frst_val << PHX_MP1.SEG1.MEVAL.RST_FPGA_RST_OFFSET) & 0x1 ) | reg_rd))
    
    Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.RST, ((frst_val << PHX_MP1.SEG1.MEVAL.RST_FPGA_RST_OFFSET) & 0x1 ) )

    
    if(frst_val==1):        
        root = tkinter.Tk()
        tkinter.Frame(root, width=250, height=100).pack()
        tkinter.Label(root, text='FPGA has been RESET!').place(x=10, y=10)
        threading.Timer(3.0, root.destroy).start()
        #root.mainloop()
        
    getClock_SetupData()
        return True

def setcfr1(cfr1_val):
        if(not checkSlot()):
                return False

    lower_32bit = cfr1_val & 0xffffffff
        upper_32bit = (cfr1_val & 0xffffffff00000000) >> 32

    
    #Write ref DDS reg 00 (CFR1) to 0x4010,   sets up proper serial communication

        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_L, lower_32bit)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_U, upper_32bit)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x00)

        time.sleep(0.000001)    #1us delay

        getClock_SetupData()
        return True

def setcfr2(cfr2_val):
        if(not checkSlot()):
                return False

        lower_32bit = cfr2_val & 0xffffffff
        upper_32bit = (cfr2_val & 0xffffffff00000000) >> 32

        #Write ref DDS reg 00 (CFR1) to 0x4010,   sets up proper serial communication

        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_L, lower_32bit)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_U, upper_32bit)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x01)

        time.sleep(0.000001)    #1us delay

        getClock_SetupData()
        return True

def setpcr0(pcr0_val):
        if(not checkSlot()):
                return False

        lower_32bit = pcr0_val & 0xffffffff
        upper_32bit = (pcr0_val & 0xffffffff00000000) >> 32

        #Write ref DDS reg 00 (CFR1) to 0x4010,   sets up proper serial communication

        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_L, lower_32bit)
        Mpt_Eval_Reg.write(PHX_MP1.SEG1.MEVAL.DDS_DATA_U, upper_32bit)
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.DDS_INST, 0x06)

        time.sleep(0.000001)    #1us delay

        getClock_SetupData()
        return True


#=============PE Interface Training Setup========================================================================================

def setcsl_txl0(csl_txl0_val):
        if(not checkSlot()):
                return False
    
        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0x3
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((csl_txl0_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_SEL_OFFSET) & 0x3 ) | reg_rd) | PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_SEL_WE)

        getClock_SetupData()
        return True


def setcsl_txl1(csl_txl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0x18
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((csl_txl1_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_SEL_OFFSET) & 0x18 ) | reg_rd) | PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_SEL_WE)

        getClock_SetupData()
        return True


def setcph_txl0(cph_txl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0x7000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((cph_txl0_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_PHASE_OFFSET) & 0x7000 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX0_PHASE_WE)

        getClock_SetupData()
        return True

def setcph_txl1(cph_txl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0x70000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((cph_txl1_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_PHASE_OFFSET) & 0x70000 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_TX1_PHASE_WE)

        getClock_SetupData()
        return True

#----txd--------------

def settxd_txl0(txd_txl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_FRC) & ~0x3
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_FRC, (((txd_txl0_val << PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT0_OFFSET) & 0x3 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT0_WE)

        getClock_SetupData()
        return True

def settxd_txu0(txd_txu0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_FRC) & ~0x30
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_FRC, (((txd_txu0_val << PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT1_OFFSET) & 0x30 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT1_WE)

        getClock_SetupData()
        return True

def settxd_txl1(txd_txl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_FRC) & ~0x300
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_FRC, (((txd_txl1_val << PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT2_OFFSET) & 0x300 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT2_WE)

        getClock_SetupData()
        return True

def settxd_txu1(txd_txu1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_FRC) & ~0x3000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_FRC, (((txd_txu1_val << PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT3_OFFSET) & 0x3000 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_FRC_DAT3_WE)

        getClock_SetupData()
        return True

#----DPH---
def setdph_txl0(dph_txl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE) & ~0x3f
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE, (((dph_txl0_val << PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE0_OFFSET) & 0x3f ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE0_WE)

        getClock_SetupData()
        return True

def setdph_txu0(dph_txu0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE) & ~0x3f00
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE, (((dph_txu0_val << PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE1_OFFSET) & 0x3f00 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE1_WE)

        getClock_SetupData()
        return True

def setdph_txl1(dph_txl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE) & ~0x3f0000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE, (((dph_txl1_val << PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE2_OFFSET) & 0x3f0000 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE2_WE)

        getClock_SetupData()
        return True

def setdph_txu1(dph_txu1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE) & ~0x3f000000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TX_PHASE, (((dph_txu1_val << PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE3_OFFSET) & 0x3f000000 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_TX_PHASE_TX_PHSE3_WE)

        getClock_SetupData()
        return True
#----TRS--

def settrs_txl0(trs_txl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x1
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_txl0_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX0_OFFSET) & 0x1 ) | reg_rd))

        getClock_SetupData()
        return True

def settrs_txu0(trs_txu0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x2
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_txu0_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX1_OFFSET) & 0x2 ) | reg_rd))

        getClock_SetupData()
        return True

def settrs_txl1(trs_txl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x4
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_txl1_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX2_OFFSET) & 0x4 ) | reg_rd))

        getClock_SetupData()
        return True

def settrs_txu1(trs_txu1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x8
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_txu1_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_TX3_OFFSET) & 0x8 ) | reg_rd))

        getClock_SetupData()
        return True


#----------RX--------------------------------



#==============================PE training interface Training Setup========================================================================================

def setcsl_rxl0(csl_rxl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0xc0
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((csl_rxl0_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_SEL_OFFSET) & 0xc0 ) | reg_rd) | PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_SEL_WE)

        getClock_SetupData()
        return True


def setcsl_rxl1(csl_rxl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0x600
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((csl_rxl1_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_SEL_OFFSET) & 0x600 ) | reg_rd) | PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_SEL_WE)

        getClock_SetupData()
        return True


def setcph_rxl0(cph_rxl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0xf00000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((cph_rxl0_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_PHASE_OFFSET) & 0xf00000 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX0_PHASE_WE)

        getClock_SetupData()
        return True

def setcph_rxl1(cph_rxl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL) & ~0x1e000000
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_CLK_CTL, (((cph_rxl1_val << PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_PHASE_OFFSET) & 0x1e000000 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_CLK_CTL_RX1_PHASE_WE)

        getClock_SetupData()
        return True

#----DPH---
def setdph_rxl0(dph_rxl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0) & ~0x3f
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0, (((dph_rxl0_val << PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0_OFFSET) & 0x3f ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE0_WE)

        getClock_SetupData()
        return True

def setdph_rxu0(dph_rxu0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0) & ~0x3f00
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0, (((dph_rxu0_val << PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE1_OFFSET) & 0x3f00 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_RX_PHASE0_RX_PHSE1_WE)

        getClock_SetupData()
        return True

def setdph_rxl1(dph_rxl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1) & ~0x3f
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1, (((dph_rxl1_val << PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE0_OFFSET) & 0x3f ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE0_WE)

        getClock_SetupData()
        return True

def setdph_rxu1(dph_rxu1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1) & ~0x3f00
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1, (((dph_rxu1_val << PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1_OFFSET) & 0x3f00 ) | reg_rd)| PHX_MP1.SEG1.MEVAL.PE_RX_PHASE1_RX_PHSE1_WE)

        getClock_SetupData()
        return True

#----TRS--

def settrs_rxl0(trs_rxl0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x10
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_rxl0_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX0_OFFSET) & 0x10 ) | reg_rd))

        getClock_SetupData()
        return True

def settrs_rxu0(trs_rxu0_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x20
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_rxu0_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX1_OFFSET) & 0x20 ) | reg_rd))

        getClock_SetupData()
        return True

def settrs_rxl1(trs_rxl1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x40
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_rxl1_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX2_OFFSET) & 0x40 ) | reg_rd))

        getClock_SetupData()
        return True

def settrs_rxu1(trs_rxu1_val):
        if(not checkSlot()):
                return False

        reg_rd = Mpt_Eval_Reg.read (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR) & ~0x80
        Mpt_Eval_Reg.write (PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR, (((trs_rxu1_val << PHX_MP1.SEG1.MEVAL.PE_TRAIN_CSR_RX3_OFFSET) & 0x80 ) | reg_rd))

        getClock_SetupData()
        return True


#====================================================================================================================================================                                                                                                                                       792,9         68%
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
#==========================================================================================================

#-------------------------------------------------
        
def setSlot(slotId):
    """
       Set Slot number
    """
    global slotNum
    slotNum = slotId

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
