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

import math
#sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

segIdRsrc = []
#import pin_gui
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

__processPHX_MP1_EVAL = True

if __processPHX_MP1_EVAL:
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
pin_lst=[]
pindir_lst=[]
regAddrNameMap= {}
global vec_addr
vec_addr=0
global scan_addr
scan_addr=0
global acq_addr
acq_addr=0
global halt_value
halt_value=0
#----BST Stuff--------
global Btree
PinGroup=[]
global index
index=0
global instrument_name
global seg_name
pindict={}
global root
global tree
tree=0
global set_vmem
set_vmem=1
global vec_start_adr
global vec_start_off
global acq_adr_set 
acq_adr_set=0
__selectedHwSlot = 30
__userSelectedSlot = 20
__selectedSegment = 1
__selectedCpid = 0
__selectedCpix = 0
__selectedCpin = 0

#Instrument Resource and Object Definition
Mpt_Reg    = None
Cpin_Segment = PHX_MP1.SEG1.PAT
instrThctl   = None
#MPAT = MPT.SEG1.PAT
MPAT = PHX_MP1.SEG1.PAT



if __processPHX_MP1_EVAL:

    reg0 = TesterBus.Register()
    reg     = TesterBus.Register()


    s0 = PHX_MP1.SEG1.PAT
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
#===================================================================================
def sbus_ctl():
    
    Mpt_Reg.write(PHX_MP1.SEG1.CPIN.SBUS_CTL, 0x80000000)
    time.sleep(0.000001)    #1us delay
    fpga_rev= Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)

    print("clear sbus")
    print("FPGA REV: ", hex(fpga_rev))
    
    return True

def pe_clk_div_full():
    
    #PE clocks and dividers
    #setup for full rate:
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.RATE_CLKDIV, 0x00010102) #set tx clks left (PE0,PE1&PE4) to full rate (533-1067MHz) and enable
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.RATE_CLKDIV, 0x00010101) #set tx clks right (PE2,PE3,PE5&PE6) to full rate (533-1067MHz) and enable
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.RATE_CLKDIV, 0x00010100) #set rx clks (PE0-PE6) to full rate (533-1067MHz) and enable

    print("CLK at Full rate set")
    return True

def pe_clk_div_half():
    
    #PE clocks and dividers

    #setup for half rate:
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.RATE_CLKDIV, 0x00030102) #set tx clks left (PE0,PE1&PE4) to half rate (267-533MHz) and enable
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.RATE_CLKDIV, 0x00030101) #set tx clks right (PE2,PE3,PE5&PE6) to half rate (267-533MHz) and enable
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.RATE_CLKDIV, 0x00030100) #set rx clks (PE0-PE6) to half rate (267-533MHz) and enable

    print("CLK at Half rate set")

    return True

def setcfr2(val):
    
    data=val[0]    
    print("val: ", val)

    if (data==5):


        Mpt_Reg.write (PHX_MP1.SEG1.PAT.DDS_INST, 0x81)                   #reading from CFR2
        time.sleep(0.000001)    #1us delay
        cfr2_lower = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_L)) & 0xFFFFFFFF    #reading lower 32bit

        
        data=val[1]
        
        data =data << 5
        cfr2_lower = (cfr2_lower) & ~0x20
        cfr2_lower = (data & 0x20) | cfr2_lower 
        
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_DATA_L, cfr2_lower) # lower 32 bits of CFR2
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_DATA_U,  0x0)      # upper 16 bits of CFR2
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_INST,    0x1)        # write to address 1:CFR2
        time.sleep(0.000001)    #1 us delay        
 


    else:
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_DATA_L,  data) # lower 32 bits of CFR2
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_DATA_U,  0x0)      # upper 16 bits of CFR2
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_INST,    0x1)        # write to address 1:CFR2
        time.sleep(0.000001)    #1 us delay    



    Mpt_Reg.write (PHX_MP1.SEG1.PAT.DDS_INST, 0x81)                   #reading from CFR2
    time.sleep(0.000001)    #1us delay
    cfr2_lower = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_L)) & 0xFFFFFFFF    #reading lower 32bit
    cfr2_upper = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_U))  & 0xFFFFFFFF   #reading upper 32bit
    cfr2_off = 32
    cfr2 = ((int(cfr2_upper) << cfr2_off) | int(cfr2_lower))
    cfr2 = int(cfr2)

    print("CFR2 set to: ", hex(cfr2))    


    return True
 
def setftw(val):
    
    data=val[0]
    #data=int(data, 16)
    data_l = data & 0xFFFFFFFF
    data_u = (data & 0xFFFFFFFF00000000) >> 32
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_DATA_L,  data_l) # lower 32 bits of FTW
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_DATA_U,  data_u)      # upper 32 bits of FTW
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_INST,    0x6)        # write to address 6:PCR0
    time.sleep(0.000001)    #1 us delay    


    Mpt_Reg.write (PHX_MP1.SEG1.PAT.DDS_INST, 0x86)                   #reading from PCR0
    time.sleep(0.000001)    #1us delay
    ftw_lower = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_L)) & 0xFFFFFFFF    #reading lower 32bit
    ftw_upper = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_U))  & 0xFFFFFFFF   #reading upper 32bit
    ftw_off = 32
    ftw = ((int(ftw_upper) << ftw_off) | int(ftw_lower))
    ftw = int(ftw)

    print("FTW set to: ", hex(ftw))    


    return True

def hdwSoft_reset():
    
    #Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)


    #setting up dds: 133.333MHz with phase at 56% for moon alignment later - aiming for ~50% phase once aligned
       #--------------
    seq_clk_tuning_lo  = 0x00000000 #7.5ns period at the FPGA, calculation for FTW is Sequencer Period / 2 / 12.5MHz period * 2^48, 7.5ns/2/80ns*2^48=0x0C0000000000
    seq_clk_tuning_hi  = 0x0C00     # "
    dds_settling       = 5000       #5us for now

    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x80000000) #since this is the first access to this device, a reset is supposed to be issued
    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x4800000e) #confirm goe is enabled, and clk select = 0 *required to get part working properly
    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x00030205) #DDS clock, 133-267MHz

    Mpt_Reg.write(MPAT.DDS_DATA_L, 0x00004010) # lower 32 bits of CFR1
    Mpt_Reg.write(MPAT.DDS_DATA_U, 0x00000000) # upper 16 bits of CFR1
    Mpt_Reg.write(MPAT.DDS_INST, 0 << MPAT.DDS_INST_INST_OFFSET ) # write to address 0:CFR1
    time.sleep(0.000001)    #1 us delay

    Mpt_Reg.write(MPAT.DDS_DATA_L, 0x00313007) # lower 32 bits of CFR2
    Mpt_Reg.write(MPAT.DDS_DATA_U, 0x00000000) # upper 16 bits of CFR2
    Mpt_Reg.write(MPAT.DDS_INST, 1 << MPAT.DDS_INST_INST_OFFSET ) # write to address 1:CFR2
    time.sleep(0.000001)    #1 us delay

    Mpt_Reg.write(MPAT.DDS_DATA_L, seq_clk_tuning_lo) # lower 32 bits of tuning word
    Mpt_Reg.write(MPAT.DDS_DATA_U, seq_clk_tuning_hi) # upper 16 bits of tuning word
    Mpt_Reg.write(MPAT.DDS_INST, 6 << MPAT.DDS_INST_INST_OFFSET ) # write to address 6:PCR0

          
    time.sleep(0.0000085) #forces wait until dds phase offset has occured, ~3us + 0.5us for read propagation + 5us for DDS phase setting


    #now that the DDS is setup correctly, FPGA clocks can be enabled
    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x00030406) #Moon alignment flip flop, 67-133MHz
    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x00030407) #FPGA clock, 67-133MHz
    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x00010100) #PE Tx left (PE0,PE1&PE4) full speed Clocks
    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x00010101) #PE Tx right (PE2,PE3,PE5&PE6) full speed Clocks
    Mpt_Reg.write(MPAT.RATE_CLKDIV, 0x00010102) #PE Rx full speed Clocks
    

    
    '''
       time.sleep(0.005)  #5000000ns
    
    
       Mpt_Reg.write(MPAT.SEQ_CLK_CSR, 0xffff)  #kick off measurement
       rdat = Mpt_Reg.read(MPAT.SEQ_CLK_CSR)

       clk_freq = ((rdat >> 15) & 0x7fff) * 100.0 / 8192
       print ("Sequencer Clock Frequency measurement is %0.2fMHz: ", clk_freq)
       if (clk_freq > 133.4):
              print ("Sequencer Clock Frequency is too high")
       elif (clk_freq < 133.2):
              print ("Sequencer Clock Frequency is too low")

    '''


    time.sleep(0.000001)    #1 us delaysequencer_log.py

    #--Reading to DDS-------------------------------------------------------------------
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_INST,    0x86)     # write to address 6:PCR0
    time.sleep(0.000001)    #1 us delay    
    ftw_l=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_L)   # lower 32 bits of tuning word
    ftw_u=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_U)   # upper 32 bits of tuning word
    ftw = (ftw_u << 32) | ftw_l

    

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_INST,    0x80)        # write to address 0:CFR1
    time.sleep(0.000001)    #1 us delay    
    cfr1_l= Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_L) # lower 32 bits of CFR1
    cfr1_u= Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_U) # upper 32 bits of CFR1
    cfr1= (cfr1_u << 32) | cfr1_l



    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DDS_INST,    0x81)        # write to address 1:CFR2
    time.sleep(0.000001)    #1 us delay    
    cfr2_l= Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_L) # lower 32 bits of CFR2
    cfr2_u= Mpt_Reg.read(PHX_MP1.SEG1.PAT.DDS_DATA_U) # upper 32 bits of CFR2
    cfr2= (cfr2_u << 32) | cfr2_l
        
        
    print("DDS set")
    print("FTW set to: ", hex(ftw))
    print("CFR1 set to: ", hex(cfr1))
    print("CFR2 set to: ", hex(cfr2))

    return True    


#====================================================================================

def assignRes(instrName, slotName, slotNum, segName, rsrcNum):
    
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
    # This code is to retrieve the PHX_MP1 Eval board resources for Segment 1
    curSlot           = TesterBus.Resource("Slot" +str(slotNum)) #TesterBus.Resource(instrName) #get slot        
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
    
        

    '''        
    print ("segIdRsrc: ", segIdRsrc)
    print ("rsrcName: ", rsrcName)
    print ("slotName: ", slotName)
    print ("segName: ", segName)
    print ("busReg: ", busReg)
    print ("segBus: ", segBus)
    print ("slt: ", slt)
    print ("curSlot: ", curSlot)
    print ("segBusRsrcs: ", segBusRsrcs)
    
    print ("segmentReg: ", segmentReg)
    '''    

    return segmentReg




#=====================================================================================

#################################################################
##### find PHX_MP1 slots


def findSlots() :
    
    retLst = []
    for lst in list(InstrSlot.slotIdName.values()) :
        if(lst[1]== 'PHX_MP1'):
            retLst.append(lst[0] + "." + lst[1])
        else:
            print("Searching For SOLT NAME 'PHX_MP1'")
    return retLst

isSlotSet = False
isSegSet  = False

global lastError
lastError = ''


errMsg = ''
#---Dictionaries for GUI---
# Don't show key in GUI

seg_order_read_mem_dict = dict()
parallel_vec_read_mem_dict = dict()
acq_read_mem_dict = dict()
scan_vec_read_mem_dict = dict()
aux_vec_read_mem_dict = dict()
ios_map_read_mem_dict = dict()
dut_pin_dir_read_mem_dict = dict()
seq_ctrl_stat_read_mem_dict = dict()
acq_inter_read_mem_dict = dict()
rpt_look_up_read_mem_dict= dict()
seq_pointers_read_mem_dict = dict()
fail_stat_read_mem_dict = dict()
match_stat_read_mem_dict = dict()
serdes_stat_read_mem_dict = dict()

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


def clearSegOrderTableReadDict():
    global seg_order_read_mem_dict
    seg_order_read_mem_dict.clear()

    
    seg_order_read_mem_dict[0] = ["   ", "PAR/SCAN"," "," "," "," "]
    seg_order_read_mem_dict[1] = ["   ", " "," "," "," "," "]
    seg_order_read_mem_dict[2] = ["   ", " "," "," "," "," "]


def clearParallelVecMemReadDict():
    global parallel_vec_read_mem_dict
    parallel_vec_read_mem_dict.clear()

    
    parallel_vec_read_mem_dict[0] = ["   ", " "," "," "," ","  "]
    parallel_vec_read_mem_dict[1] = ["   ", " "," "," "," ","  "]
    parallel_vec_read_mem_dict[2] = ["   ", " "," "," "," ","  "]

def clearAcqMemReadDict():
    global acq_read_mem_dict
    acq_read_mem_dict.clear()

    
    acq_read_mem_dict[0] = ["   ", "  "," "," ","  "]
    acq_read_mem_dict[1] = ["   ", "  "," "," ","  "]
    acq_read_mem_dict[2] = ["   ", "  "," "," ","  "]

def clearScanVecMemReadDict():
    global scan_vec_read_mem_dict
    scan_vec_read_mem_dict.clear()

    
    scan_vec_read_mem_dict[0] = ["   ", "  ","  "]
    scan_vec_read_mem_dict[1] = ["   ", "  ","  "]
    scan_vec_read_mem_dict[2] = ["   ", "  ","  "]

def clearAuxVecMemReadDict():
    global aux_vec_read_mem_dict
    aux_vec_read_mem_dict.clear()

    
    aux_vec_read_mem_dict[0] = ["   ", "  ","  "]
    aux_vec_read_mem_dict[1] = ["   ", "  ","  "]
    aux_vec_read_mem_dict[2] = ["   ", "  ","  "]

def clearIosMapReadDict():
    global ios_map_read_mem_dict
    ios_map_read_mem_dict.clear()

    
    ios_map_read_mem_dict[0] = ["   ", " ","  ","  "]
    ios_map_read_mem_dict[1] = ["   ", " ","  ","  "]
    ios_map_read_mem_dict[2] = ["   ", " ","  ","  "]


def clearDutPinDirReadDict():
    global dut_pin_dir_read_mem_dict
    dut_pin_dir_read_mem_dict.clear()

    
    dut_pin_dir_read_mem_dict[0] = ["   ", "  "]
    dut_pin_dir_read_mem_dict[1] = ["   ", "  "]
    dut_pin_dir_read_mem_dict[2] = ["   ", "  "]

def clearSeqCtrlStatReadDict():
    global seq_ctrl_stat_read_mem_dict
    seq_ctrl_stat_read_mem_dict.clear()

    
    seq_ctrl_stat_read_mem_dict[0] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[1] = ["   ", "  "," "]
    
    seq_ctrl_stat_read_mem_dict[2] = ["   ", "  "," "]

    seq_ctrl_stat_read_mem_dict[3] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[4] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[5] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[6] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[7] = ["   ", "  "," "]

    seq_ctrl_stat_read_mem_dict[8] = ["   ", "  "," "]

    seq_ctrl_stat_read_mem_dict[9] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[10] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[11] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[12] = ["   ", "  "," "]

    seq_ctrl_stat_read_mem_dict[13] = ["   ", "  "," "]

    seq_ctrl_stat_read_mem_dict[14] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[15] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[16] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[17] = ["   ", "  "," "]
    seq_ctrl_stat_read_mem_dict[18] = ["   ", "  "," "]
       

def clearAcqInterReadDict():
    global acq_inter_read_mem_dict
    acq_inter_read_mem_dict.clear()

    
    acq_inter_read_mem_dict[0] = ["   ", "  "," "]
    acq_inter_read_mem_dict[1] = ["   ", "  "," "]    
    acq_inter_read_mem_dict[2] = ["   ", "  "," "]
    acq_inter_read_mem_dict[3] = ["   ", "  "," "]
    acq_inter_read_mem_dict[4] = ["   ", "  "," "]
    acq_inter_read_mem_dict[5] = ["   ", "  "," "]

    acq_inter_read_mem_dict[6] = ["   ", "  "," "]

    acq_inter_read_mem_dict[7] = ["   ", "  "," "]
    acq_inter_read_mem_dict[8] = ["   ", "  "," "]

    acq_inter_read_mem_dict[9] = ["   ", "  "," "]

    acq_inter_read_mem_dict[10] = ["   ", "  "," "]
    acq_inter_read_mem_dict[11] = ["   ", "  "," "]

    acq_inter_read_mem_dict[12] = ["   ", "  "," "]

    acq_inter_read_mem_dict[13] = ["   ", "  "," "]
    acq_inter_read_mem_dict[14] = ["   ", "  "," "]
    acq_inter_read_mem_dict[15] = ["   ", "  "," "]
    acq_inter_read_mem_dict[16] = ["   ", "  "," "]

    acq_inter_read_mem_dict[17] = ["   ", "  "," "]

    acq_inter_read_mem_dict[18] = ["   ", "  "," "]
    acq_inter_read_mem_dict[19] = ["   ", "  "," "]
    acq_inter_read_mem_dict[20] = ["   ", "  "," "]

def clearRPTLookUPReadDict():
    global rpt_look_up_read_mem_dict
    rpt_look_up_read_mem_dict.clear()

    for i in range (0,1000):
        rpt_look_up_read_mem_dict[i] = ["   ", "  "]
    
       

def clearSeqPointersReadDict():
    global seq_pointers_read_mem_dict
    seq_pointers_read_mem_dict.clear()

    
    seq_pointers_read_mem_dict[0] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[1] = ["   ", "  "," "," "," "]

    seq_pointers_read_mem_dict[2] = ["   ", "  "," "," "," "]

    seq_pointers_read_mem_dict[3] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[4] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[5] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[6] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[7] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[8] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[9] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[10] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[11] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[12] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[13] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[14] = ["   ", "  "," "," "," "]
    seq_pointers_read_mem_dict[15] = ["   ", "  "," "," "," "]
    
    seq_pointers_read_mem_dict[16] = ["   ", "  "," "," "," "]
    

def clearFailStatReadDict():
    global fail_stat_read_mem_dict
    fail_stat_read_mem_dict.clear()

    
    fail_stat_read_mem_dict[0] = ["   ", "  "]
    fail_stat_read_mem_dict[1] = ["   ", "  "]

    fail_stat_read_mem_dict[2] = ["   ", "  "]

    fail_stat_read_mem_dict[3] = ["   ", "  "]
    fail_stat_read_mem_dict[4] = ["   ", "  "]

def clearMatchStatReadDict():
    global match_stat_read_mem_dict
    match_stat_read_mem_dict.clear()

    
    match_stat_read_mem_dict[0] = ["   ", "  "," "]
    match_stat_read_mem_dict[1] = ["   ", "  "," "]
    match_stat_read_mem_dict[2] = ["   ", "  "," "]
    match_stat_read_mem_dict[3] = ["   ", "  "," "]
    match_stat_read_mem_dict[4] = ["   ", "  "," "]


def clearSerdesStatReadDict():
    global serdes_stat_read_mem_dict
    serdes_stat_read_mem_dict.clear()

    
    serdes_stat_read_mem_dict[0] = ["   ", "  "]
    serdes_stat_read_mem_dict[1] = ["   ", "  "]

    serdes_stat_read_mem_dict[2] = ["   ", "  "]

    serdes_stat_read_mem_dict[3] = ["   ", "  "]
    serdes_stat_read_mem_dict[4] = ["   ", "  "]


def clearCalCoefficientsMemDict():
    global cal_coefficients_mem_dict
    cal_coefficients_mem_dict.clear()

    cal_coefficients_mem_dict[0]  = ["F1       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[1]  = ["F2       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[2]  = ["VT       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[3]  = ["CV       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[4]  = ["FV       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[5]  = ["FIR0       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[6]  = ["FIR1       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[7]  = ["FIR2       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[8]  = ["FIR3       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[9]  = ["FIR4       ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[10]  = ["VCLMP      ","- ","-","-","-","-"]
    cal_coefficients_mem_dict[11]  = ["ICLMP       ","- ","-","-","-","-"]

def clearAll():
    
    clearSegOrderTableReadDict()
    clearParallelVecMemReadDict()
    clearScanVecMemReadDict()
    clearAuxVecMemReadDict()
    clearIosMapReadDict()
    clearDutPinDirReadDict()
    clearSeqCtrlStatReadDict()
    clearAcqInterReadDict()
    clearRPTLookUPReadDict()
    clearSeqPointersReadDict()
    clearFailStatReadDict()
    clearMatchStatReadDict()
    clearSerdesStatReadDict()
    
#--- End of Dictionaries---


#------------------- Utilities -------------------

# This function refresh all dictionaries content
def refresh():
    
    getSegOrderTableReadData()

    getParallelVecMemReadData()
    #----crash------------------
    getScanVecMemReadData()
    #--------------------------

    getAcqMemReadData()
    getAuxVecMemReadData()

    #---crash-----------------
    getIosMapReadData()
    getDutPinDirReadData()
    getSeqCtrlStatReadData()
    getAcqInterReadData()
    getRPTLoopUpreadData()
    getSeqPointersReadData()
    getFailStatReadData()
    #-------------------------

    getMatchStatReadData()
    getSerdesStatReadData()


# This function prints all dictionaries, it is used in console version
def dumpValues():

    printDict(seg_order_read_mem_dict)
    printDict(parallel_vec_read_mem_dict)
    printDict(acq_read_mem_dict)
    printDict(scan_vec_read_mem_dict)
    printDict(aux_vec_read_mem_dict)
    printDict(ios_map_read_mem_dict)
    printDict(dut_pin_dir_read_mem_dict)
    printDict(seq_ctrl_stat_read_mem_dict)
    printDict(acq_inter_read_mem_dict)
    printDict(rpt_look_up_read_mem_dict)
    printDict(seq_pointers_read_mem_dict)
    printDict(fail_stat_read_mem_dict)
    printDict(match_stat_read_mem_dict)
    printDict(serdes_stat_read_mem_dict)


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
    var_str = re.sub("[lL]","",'0x%0.18x' % var) #hex(var))
    
    #var_str =0x'%.2x' % var
    return var_str

def evsSetRsrc(rsrcName="NullResourceGroup"):
    rsrc = TesterBus.Resource(rsrcName)
    Mpt_Reg.setResource(rsrc)
    return True


def evsCreateRsrcGroup(rsrcName, rsrcNameArr):
    rsrc = TesterBus.Resource("NullResourceGroup")
    rsrc.createResourceGroup(rsrcName, rsrcNameArr)
    return True


#----------------End Utilities s------------------

#-------------------------------------------------
#
#                Get Functions
#
#-------------------------------------------------
# Reading data for 'Tornado Sequencer'

def getSegOrderTableReadData():
    
    clearSegOrderTableReadDict()
    global seg_order_read_mem_dict
    global Mpt_Reg

    global set_vmem

    global vec_start_adr 
    global vec_start_off


    watchdog = 0
    watchdog_limit=60
    sot_entry = 0
    end =0x0
    i=0
    Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)

        #-----SOT------------------------------------------------------
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.TXR_DIR_ADR, 0x00000000)
    while (end != 0xE):
            
        if(watchdog < watchdog_limit):
            watchdog = watchdog + 1     
            rd_data = Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF
            #print ("rd_data1: ", hex(rd_data))
            vec_start_adr = (rd_data >> 0 ) & 0xFFFFFFFF
    
    

            rd_data = Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF
            #print ("rd_data2: ", hex(rd_data))
            vec_start_off = (rd_data >> 0 )   & 0xFF
            jto=(rd_data >> 8 )   & 0xFF

            attr = (rd_data >> 16)  & 0xFF
            type = (rd_data >> 24)  & 0xFF
        

            rd_data = Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF
            #print ("rd_data3: ", hex(rd_data))
            vec_end_adr = (rd_data >> 0 ) & 0xFFFFFFFF
            rd_data = Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF
            #print ("rd_data4: ", hex(rd_data))
            vec_end_off = (rd_data >> 0 )   & 0xFF
            rpt_arg = (rd_data >> 8 )   & 0xFFFF
            end = (rd_data >> 24 )   & 0xFF


            seg_order_read_mem_dict[i] = [hex(vec_start_adr), hex(vec_end_adr), hex(type),hex(vec_start_off),hex(vec_end_off),hex(jto),hex(attr),hex(rpt_arg),hex(end)]
            i =i+1

        
        else:
            print("Watchdog limit reached! I didn't find END = 0xE")    
            break    
        #----------------------------------------------------------------------------------
    set_vmem =1

    
    return seg_order_read_mem_dict


def getParallelVecMemReadData():
    
    clearParallelVecMemReadDict()
    global parallel_vec_read_mem_dict
    global set_vmem
    global addr
    buffer0 =[]    #for vector data
    buffer1 =[]    #for IOS
    buffer2 =[]    #for opc/operand/dc-fc

    opcode_dict={0:'INCR', 1:'RPTi', 2:'RPT', 3:'SCANi', 4:'SCAN', 5:'HALT', 6:'HALT_FAIL', 7:'SET_FLAG', 8:'CLR_FLAG', 9:'TRIGGER', 10:'GOTO', 11:'GOTO KA', 12:'L1HEAD', 13:'LOOPTO1', 14:'L2HEAD', 15:'LOOPTO2', 16:'SCMATCH'}

    #variables for parsing buffer data 
    index1=0x1
    i=0
    m=0
    n=0
    sft=0
    sft1=0 
    pindata=0
    j=0
    maskios = 0xFF
    sftios = 0
    ios_count =0 
    buffer1_cnt=0
    count=0    
    opcoderead=0

    print("vec_start_adr: ", hex(vec_start_adr))
    #print ("Vstart mem index(for debug): ",set_vmem)
    #print ("Dumping RAW data \n")
    if(set_vmem==1):
        addr =vec_start_adr + vec_start_off
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.TXR_DIR_ADR, vec_start_adr )   #setting par vec address
        #addr = vec_start_adr
    else:
        pass
    
    for i in range (0,72): 
        parvecread=Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF    #reading vector data
        #print ("Pvec data: ", hex(parvecread))
        buffer0.append(parvecread)
        #print ("buffer0:(huge data) ", buffer0)
    for k in range(0,8):
        parvecread=Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF    #reading IOS     
        #print ("IOS data: ", hex(parvecread))
        buffer1.append(parvecread)

    for j in range(0,4):
        parvecread=Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF    #reading opc/operand/dc-fc
        #print ("Instruction data: ", hex(parvecread))
        buffer2.append(parvecread)

    

    for k in range (0,32):                       #Getting first entries 
        pindata = 0
        i =0
        sft1 =0
        for i in range(0,72):                 #parsing pin data[71:0]
            ch=buffer0[i]   & 0xFFFFFFFF              
            ch=(ch & index1) >> sft
            pindata = ((ch << sft1) | pindata)   #concatnating each bits
            sft1 = sft1+1

        index1= index1 * 2
        sft = sft +1

        #addr = "V" + str(k)  #addr


        if(count == 8):                                                #parsing opc, operand, dc/fc
        
            if (n==4):                                             #check if it reaches end of buffer2      
                n=0                                  #set buffer2 index back to 0    
                opcoderead = (buffer2[n] & 0xFF000000) >> 24  
                opcode = (opcoderead & 0xFF)
                operand= (buffer2[n] & 0xFFFFF)
                dcfc= (operand & 0xF00000) >> 20
            else:
                n =n+1                     #inc buffer index  
                if (n==4):
                    n=0
     
                opcoderead = (buffer2[n] & 0xFF000000) >> 24
                opcode = (opcoderead & 0xFF)
                operand= (buffer2[n] & 0xFFFFF)
                dcfc= (operand & 0xF00000) >> 20
            
                
            count=1                        #sets vector count to zero
        else:
                                    
            opcoderead = (buffer2[n] & 0xFF0000000) >> 24
            opcode = (opcoderead & 0xFF)
            operand= (buffer2[n] & 0xFFFFF)
            dcfc= (operand & 0xF00000) >> 20
            count=count+1       #inc vector
            
        
        if(ios_count == 8):                    #parsing IOS data
            ios_count = 0                    #set ios_cnt to 0 if end of buffer1 reached
            maskios = 0xFF                    #8 bit mask
            m=0                        #buffer index
            sftios =0                     #right shift for ios
            ios=(buffer1[m] & maskios) >> sftios 
                    
        else:
            if(buffer1_cnt == 4):                #check if end of buffer1[i] reached
                ios_count = ios_count +1        
                m=m+1
                maskios = 0xFF
                sftios = 0
                buffer1_cnt=0
                if(m==8):
                    m=0

                ios=(buffer1[m] & maskios) >> sftios     
            else:
                
                ios=(buffer1[m] & maskios) >> sftios
                maskios= maskios * 256
                sftios = sftios + 8
                seq_addrbuffer1_cnt = buffer1_cnt + 1

        
        pindata = hex(pindata).rstrip("L")

        if(opcode < 0 or opcode > 16):
            opcode='-'
        else:
            opcode= opcode_dict[opcode]        
        parallel_vec_read_mem_dict[k] = [hex(addr), opcode,hex(operand),hex(ios),hex(dcfc),pindata ]
        addr = addr + 1
    
    return parallel_vec_read_mem_dict


def getAcqMemReadData():
    
    clearAcqMemReadDict()
    global acq_read_mem_dict
    global acq_adr_set    


    buffer0=[]
    #buffer1=[]getAcqMemReadData
    buffer2=[]    

    #print ("Acquire memory dump: \n")

    #acq_addr =0x0 #for debug

    #print ("acq_addr: ", acq_addr)
    

    if(acq_adr_set):
        acq_adr_set=1
        acq_addr=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CLC_PTR) & 0xFFFFFFFF
        pass
    else:
        acq_addr =0x0
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.CLC_PTR, acq_addr)   #setting acq address
        acq_adr_set=0
    #Mpt_Reg.write(PHX_MP1.SEG1.PAT.CLC_CSR, 0x100)        # Fetch Data


    for i in range (0,18): 
        acqread=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CLC_DAT_1) & 0xFFFFFFFF    #reading data
        #print ("acq data: ", hex(acqread))

        buffer0.append(acqread)
        
    cyc_cnt=(Mpt_Reg.read(PHX_MP1.SEG1.PAT.CLC_DAT_1) & 0xFFFFFFFF) + 0x1    #reading cyc cnt
    #print ("cyc_nt: ", hex(cyc_cnt))
    #buffer1.append(acqread)


    
    seq_addr=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CLC_DAT_1) & 0xFFFFFFFF    #reading seq addr/D-F    
    #print ("seq addr/D-F: ", hex(seq_addr))
    seq_vec_addr= seq_addr & 0x3FFFFFFF
    data_fail0=(seq_addr & 0x80000000) >> 31
    data_fail1=(seq_addr & 0x40000000) >> 29

    #print ("data_fail0: ", data_fail0)
    #print ("data_fail1: ", data_fail1)

    if(data_fail0 == 1):
        data_fail=data_fail0

    else:
        data_fail=data_fail1



    i=0
    k=0
    m=0
    data_mask=0x1
    data_mask_cnt = 0x1
    data=0
    sft_data=0
    sft_data_cnt = 0
    sft1_data=0

    for k in range (0,72):
        for i in range(0,18):                 #parsing pin data[71:0]
            for m in range(0,4):
                pin_data=buffer0[i]                 
                pin_data=(pin_data & data_mask) >> sft_data
                data = ((pin_data<< sft1_data) | data)   #concatnating each bits
                sft_data = sft_data + 8
                sft1_data = sft1_data + 1
                data_mask= data_mask * 256 
                #print ("pin_data: ", data)
                
            data_mask = data_mask_cnt

            sft_data=sft_data_cnt
        data_mask= data_mask * 2 
        #data =0
        sft1_data = 0    
        sft_data = sft_data + 1
        data_mask_cnt= data_mask_cnt * 2
        sft_data_cnt = sft_data_cnt +1 

        #addr = "V" + str(k)  #addr
        #addr=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CLC_PTR)
       
        data = hex(data).rstrip("L")
        acq_read_mem_dict[k] = [hex(acq_addr),hex(seq_vec_addr),cyc_cnt,hex(data_fail),data]
        acq_addr = acq_addr +1        


        data =0
        cyc_cnt = cyc_cnt+1
        seq_vec_addr= seq_vec_addr + 1
    
        
    return acq_read_mem_dict


def getScanVecMemReadData():
    
    clearScanVecMemReadDict()
    global scan_vec_read_mem_dict
    scan_len=0
    scan_buffer=[]
    pindata=0
    scan_bus=0
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN, PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH_WE | 0x100) #colect 100 entries

    scanread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN)
    scan_len=(scanread0 & PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH) >> PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH_OFFSET
    #scan_len=(scanread0 & 0xFC000) >> 14    

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.TXR_DIR_ADR, scan_addr)   #setting scan vector address
    bus= ['A','B','C','D','E','F']

    i = 0
    j=0
    k=0
    for i in range(0,scan_len):
        scanread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF    #reading scan vector data
        #scan_buffer.append(scanread1)
        pindata=scanread1
        scanread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_DAT) & 0xFFFFFFFF
        pindata=(scanread1 << 32 ) | pindata 
    
        #addr = "S" + str(i)  #addr
        addr=Mpt_Reg.read(PHX_MP1.SEG1.PAT.TXR_DIR_ADR) & 0xFFFFFFFF
        #scan_bus= 'Scan ' + bus[j]
        #scan_bus = scan_bus +1        
        scan_bus = bus[k]
        if(k==5):
            k=0;
        else:
            k=k+1        


        j = j+1    

        if(j==6):
            j=0

        pindata = hex(pindata).rstrip("L")
        scan_vec_read_mem_dict[i] = [hex(addr),scan_bus,pindata]
        
       
    return scan_vec_read_mem_dict

def getAuxVecMemReadData():
    
    clearAuxVecMemReadDict()
    global aux_vec_read_mem_dict
    
    #auxmemread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_P)
    #auxmemread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT0)
    #auxmemread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT1)
    #auxmemread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT2)
        
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.AUX_MEM_P, 0x0)    

    for i in range(0,10):
        auxmemread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_P)   & 0xFFFFFFFF
        auxmemread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT0) & 0xFFFFFFFF
        #auxmemread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT1)
        #auxmemread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT2)
        
        adr_val = (auxmemread0 & PHX_MP1.SEG1.PAT.AUX_MEM_P_PTR) >> PHX_MP1.SEG1.PAT.AUX_MEM_P_PTR_OFFSET
    
        drven_val= auxmemread1 &  0x3FFF
        pindata_val =  (auxmemread1 & 0xFFFF0000) >> 16
        auxmemread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT0)
        pindata_val = (auxmemread1 << 16) | pindata_val
        auxmemread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.AUX_MEM_DAT0)
        pindata_val = (auxmemread1 << 48) | pindata_val

         #pindata0_val = (auxmemread1 & PHX_MP1.SEG1.PAT.AUX_MEM_DAT0_VEC_DAT) >> PHX_MP1.SEG1.PAT.AUX_MEM_DAT0_VEC_DAT_OFFSET
        #pindata1_val = (auxmemread2 & PHX_MP1.SEG1.PAT.AUX_MEM_DAT1_VEC_DAT) >> PHX_MP1.SEG1.PAT.AUX_MEM_DAT1_VEC_DAT_OFFSET
        #pindata2_val = (auxmemread3 & PHX_MP1.SEG1.PAT.AUX_MEM_DAT2_VEC_DAT) >> PHX_MP1.SEG1.PAT.AUX_MEM_DAT2_VEC_DAT_OFFSET
    
        #pindata_val = ((pindata2_val << 48 ) | (pindata1_val << 16 ) | (pindata0_val))  #[71:0]

        aux_vec_read_mem_dict[i] = [hex(adr_val),hex(drven_val),hex(pindata_val)]


        

    
    #aux_vec_read_mem_dict[0] = ["  "," "," "]
        #aux_vec_read_mem_dict[0] = ["  "," "," "]
        #aux_vec_read_mem_dict[1] = ["  "," "," "]
    #aux_vec_read_mem_dict[2] = ["  "," "," "]

    return aux_vec_read_mem_dict

def getIosMapReadData():
    
    clearIosMapReadDict()
    global ios_map_read_mem_dict
    
    
        #iosmapread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_P)
    #iosmapread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT0)
    #iosmapread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT1)
    #iosmapread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT2)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.IOS_MAP_P, 0x1000)    

    for i in range (0,512):
        iosmapread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_P) & 0xFFFFFFFF
        iosmapread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT0) & 0xFFFFFFFF
        #iosmapread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT1)
        #iosmapread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT2)


        adr_val = (iosmapread0 & PHX_MP1.SEG1.PAT.IOS_MAP_P_PTR) >> PHX_MP1.SEG1.PAT.IOS_MAP_P_PTR_OFFSET

        if(i >=256):
            kap_val=1    
        else:
            kap_val=0

        drven_val= iosmapread1 &  0x3FFF
        mskdata =  (iosmapread1 & 0xFFFF0000) >> 16
        iosmapread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT0) & 0xFFFFFFFF
        mskdata = (iosmapread1 << 16) | mskdata
        iosmapread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.IOS_MAP_DAT0) & 0xFFFFFFFF
        mskdata = (iosmapread1 << 48) | mskdata

        #mskdata0_val = (iosmapread1 & PHX_MP1.SEG1.PAT.IOS_MAP_DAT0_CMSK) >> PHX_MP1.SEG1.PAT.IOS_MAP_DAT0_CMSK_OFFSET
        #mskdata1_val = (iosmapread1 & PHX_MP1.SEG1.PAT.IOS_MAP_DAT1_CMSK) >> PHX_MP1.SEG1.PAT.IOS_MAP_DAT1_CMSK_OFFSET
        #mskdata2_val = (iosmapread1 & PHX_MP1.SEG1.PAT.IOS_MAP_DAT2_CMSK) >> PHX_MP1.SEG1.PAT.IOS_MAP_DAT2_CMSK_OFFSET

        #mskdata = ((mskdata2_val << 48) | (mskdata1_val << 16) | ( mskdata0_val))  #[71:0] 

        mskdata = hex(mskdata).rstrip("L")
        ios_map_read_mem_dict[i] = [hex(adr_val),hex(kap_val),hex(drven_val),mskdata]

    
    
          
    return ios_map_read_mem_dict


def getDutPinDirReadData():
    
    clearDutPinDirReadDict()
    global dut_pin_dir_read_mem_dict
    
    res_arry =[9,11,21,23,33,35,45,47,57,59,71,83]
    k=0
    shft=0
    scan_dir = 0
    par_dir=0 
    j=0
    for i in range(0,72):
                
        for  j in range (0, 12):
            res_num = res_arry[j]
            if (res_num == k):
                k=k+1    
            else:
                k=k
        Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', k)
        dutpinread0= Mpt_Reg.read(PHX_MP1.SEG1.PAT.DUT_PIN_CFG)
        pindir0 = (dutpinread0 & PHX_MP1.SEG1.PAT.DUT_PIN_CFG_DIR) >> PHX_MP1.SEG1.PAT.DUT_PIN_CFG_DIR_OFFSET
        
        #need to modify the dut pin bits
        #if (pindir0 == 2):
        #    shft2=shft2+1
        par_dir = ((pindir0 << shft) | par_dir)


        dutpinread1= Mpt_Reg.read(PHX_MP1.SEG1.PAT.SCAN_CFG)
        pindir1 = (dutpinread1 & PHX_MP1.SEG1.PAT.SCAN_CFG_DIR) >> PHX_MP1.SEG1.PAT.SCAN_CFG_DIR_OFFSET
        scan_dir = ((pindir1 << shft) | scan_dir)

        shft=shft+1    
    
       

    par_dir  = toHex(par_dir)
    scan_dir = toHex(scan_dir)
    
    dut_pin_dir_read_mem_dict[0] = ["Par  ",par_dir]
    dut_pin_dir_read_mem_dict[1] = ["Scan ",scan_dir]
    

    return dut_pin_dir_read_mem_dict

def getSeqCtrlStatReadData():
    
    clearSeqCtrlStatReadDict()
    global seq_ctrl_stat_read_mem_dict
    
    #pelvlread1=Mpt_Reg.read(PHX_MP1.SEG1.MEVAL.DUT_PIN_CFG)
    seqstatread0 = Mpt_Reg.read(PHX_MP1.SEG1.PAT.REPDEC_RATE)
      #seqstatread1 = 
    seqstatread2 = Mpt_Reg.read(PHX_MP1.SEG1.PAT.VGEN_CSR)
    seqstatread3 = Mpt_Reg.read(PHX_MP1.SEG1.PAT.SEQ_IPTR)    # {m0_iptr[28:4], m0_iptr_offset[6:0]}
    seqstatread4 = Mpt_Reg.read(PHX_MP1.SEG1.PAT.VGEN_STAT)
    #seqstatread5 = Mpt_Reg.read(PHX_MP1.SEG1.PAT.CSC_PTR) #CSC_PTR reg does not exist
    '''
    #For Debug-------------------------------------------------
    print ("Seq Control & Status reg dump")
    print ("REPDEC_RATE: ", hex(seqstatread0))
    print ("VGEN_CSR   : ", hex(seqstatread2))
    print ("SEQ_IPTR   : ", hex(seqstatread3))
    print ("VGEN_STAT  : ", hex(seqstatread4))
    print ("CSC_PTR    : ", hex(seqstatread5))
    print ("\n")
    #---------------------------------------------------------
    '''

    reprate_value = (seqstatread0 & PHX_MP1.SEG1.PAT.REPDEC_RATE_SEL) >> PHX_MP1.SEG1.PAT.REPDEC_RATE_SEL_OFFSET

    initseq_value = (seqstatread2 & PHX_MP1.SEG1.PAT.VGEN_CSR_INIT_SEQ) >> PHX_MP1.SEG1.PAT.VGEN_CSR_INIT_SEQ_OFFSET
    runen_value   = (seqstatread2 & PHX_MP1.SEG1.PAT.VGEN_CSR_RUN_EN) >> PHX_MP1.SEG1.PAT.VGEN_CSR_RUN_EN_OFFSET
    busy_value    = (seqstatread2 & PHX_MP1.SEG1.PAT.VGEN_CSR_BUSY) >> PHX_MP1.SEG1.PAT.VGEN_CSR_BUSY_OFFSET
    kapexit_value = (seqstatread2 & PHX_MP1.SEG1.PAT.VGEN_CSR_KAP) >> PHX_MP1.SEG1.PAT.VGEN_CSR_KAP_OFFSET
    pdone_value   = (seqstatread2 & PHX_MP1.SEG1.PAT.VGEN_CSR_PDONE) >> PHX_MP1.SEG1.PAT.VGEN_CSR_PDONE_OFFSET
    #halt_value    = (seqstatread2 & PHX_MP1.SEG1.PAT.VGEN_CSR_CPU_HALT) >> PHX_MP1.SEG1.PAT.VGEN_CSR_CPU_HALT_OFFSET #write only

    kapen_value   = (seqstatread2 & PHX_MP1.SEG1.PAT.VGEN_CSR_EN_KAP) >> PHX_MP1.SEG1.PAT.VGEN_CSR_EN_KAP_OFFSET

    #seqptr_value    = (seqstatread3 & PHX_MP1.SEG1.PAT.SEQ_IPTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_IPTR_ADR_OFFSET
    page_adr      = (seqstatread3 & 0xFFFFFF80) >>3     
    iptr_offset   = (seqstatread3 & 0x7F)


    loopto1_value   = (seqstatread4 & PHX_MP1.SEG1.PAT.VGEN_STAT_LP1_TO) >> PHX_MP1.SEG1.PAT.VGEN_STAT_LP1_TO_OFFSET
    loopto2_value   = (seqstatread4 & PHX_MP1.SEG1.PAT.VGEN_STAT_LP2_TO) >> PHX_MP1.SEG1.PAT.VGEN_STAT_LP2_TO_OFFSET
    rptto_value     = (seqstatread4 & PHX_MP1.SEG1.PAT.VGEN_STAT_RPT_TO) >> PHX_MP1.SEG1.PAT.VGEN_STAT_RPT_TO_OFFSET
    matchto_value   = (seqstatread4 & PHX_MP1.SEG1.PAT.VGEN_STAT_MTCH_TO) >> PHX_MP1.SEG1.PAT.VGEN_STAT_MTCH_TO_OFFSET
    truefail_value  = (seqstatread4 & PHX_MP1.SEG1.PAT.VGEN_STAT_TRUE_FAIL) >> PHX_MP1.SEG1.PAT.VGEN_STAT_TRUE_FAIL_OFFSET
    
    #csc_ptrval = (seqstatread5 & PHX_MP1.SEG1.PAT.CSC_PTR_ADR) >> PHX_MP1.SEG1.PAT.CSC_PTR_ADR_OFFSET

    
    
    seq_ctrl_stat_read_mem_dict[0] =  ["Rep rate        ","[REP]   ",hex(reprate_value)]
    seq_ctrl_stat_read_mem_dict[1] =  ["Seq Period      ","[PER]   ","TBD" ]
    seq_ctrl_stat_read_mem_dict[2] =  ["                ","        "," "]
    seq_ctrl_stat_read_mem_dict[3] =  ["Init Seq        ","[INIT]  ",hex(initseq_value)]
    seq_ctrl_stat_read_mem_dict[4] =  ["Run En          ","        ",hex(runen_value)]
    seq_ctrl_stat_read_mem_dict[5] =  ["Busy            ","        ",hex(busy_value)]
    seq_ctrl_stat_read_mem_dict[6] =  ["Kap Exit        ","[KO]    ",hex(kapexit_value)]
    seq_ctrl_stat_read_mem_dict[7] =  ["Pdone           ","        ",hex(pdone_value)]
    seq_ctrl_stat_read_mem_dict[8] =  ["                ","        "," "]
    seq_ctrl_stat_read_mem_dict[9] =  ["Launch          ","[PSTART]"," "]
    seq_ctrl_stat_read_mem_dict[10] = ["Resume          ","[RES]   "," "]
    seq_ctrl_stat_read_mem_dict[11] = ["Halt            ","[HALT]  ",hex(halt_value)]
    seq_ctrl_stat_read_mem_dict[12] = ["KAP EN          ","[KAPEN] ",hex(kapen_value)]
    seq_ctrl_stat_read_mem_dict[13] = ["                "," "," "]
    seq_ctrl_stat_read_mem_dict[14] = ["Current Seq Ptr:"," "," "]
    seq_ctrl_stat_read_mem_dict[15] = ["                ","Page Addr:",hex(page_adr)]
    seq_ctrl_stat_read_mem_dict[16] = ["                ","Offset   :",hex(iptr_offset)]

    seq_ctrl_stat_read_mem_dict[17] = ["Loop TO        "," ",hex(loopto1_value)]# loopto2_value}]
    seq_ctrl_stat_read_mem_dict[18] = ["Rpt TO         "," ",hex(rptto_value)]
    seq_ctrl_stat_read_mem_dict[19] = ["Match TO       "," ",hex(matchto_value)]
    seq_ctrl_stat_read_mem_dict[20] = ["True Fail      "," ",hex(truefail_value)]


    return seq_ctrl_stat_read_mem_dict



def getAcqInterReadData():
    
    clearAcqInterReadDict()
    global acq_inter_read_mem_dict
    
    #pelvlread1=Mpt_Reg.read(PHX_MP1.SEG1.MEVAL.DUT_PIN_CFG)
    acqinterread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.FCC_CSR)
    acqinterread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.FCC_IFC) 
    acqinterread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.FCC_TRC)
    acqinterread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CSC_DATA)
    acqinterread4=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CSC_FAIL)
    #acqinterread5=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CSC_TOTAL)  #CSC_TOTAL reg does not exist
    acqinterread6=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CGEN_CYC_CNT)
    #acqinterread7=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CGEN_LEN)  #CGEN_LEN reg does not exist
    acqinterread8=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR)
    '''
        #For Debug--------------------------------------
    print ("Reg dump fro Acq Interfcae flag")
    print ("FCC_CSR:             ", hex(acqinterread0))
    print ("FCC_IFC:             ", hex(acqinterread1))
    print ("FCC_TRC:             ", hex(acqinterread2))
    print ("CSC_DATA:            ", hex(acqinterread3))
    print ("CSC_FAIL:            ", hex(acqinterread4))
    print ("CSC_TOTAL:           ", hex(acqinterread5))
    print ("CGEN_CYC_CNT:        ", hex(acqinterread6))
    print ("CGEN_LEN:            ", hex(acqinterread7))
    print ("CGEN_INPUT_FILT_CSR: ", hex(acqinterread8))
    print ("\n")
    #----------------------------------------------
    '''    

    stoponf_value = (acqinterread0 & PHX_MP1.SEG1.PAT.FCC_CSR_ST_FL) >> PHX_MP1.SEG1.PAT.FCC_CSR_ST_FL_OFFSET
    ignoref_value = (acqinterread0 & PHX_MP1.SEG1.PAT.FCC_CSR_IF_ON_CNT) >> PHX_MP1.SEG1.PAT.FCC_CSR_IF_ON_CNT_OFFSET
    
    ifc_value = (acqinterread1 & PHX_MP1.SEG1.PAT.FCC_IFC_CNT) >> PHX_MP1.SEG1.PAT.FCC_IFC_CNT_OFFSET
    trc_value = (acqinterread2 & PHX_MP1.SEG1.PAT.FCC_TRC_CNT) >> PHX_MP1.SEG1.PAT.FCC_TRC_CNT_OFFSET

    datacnt_value = (acqinterread3 & PHX_MP1.SEG1.PAT.CSC_DATA_VAL) >> PHX_MP1.SEG1.PAT.CSC_DATA_VAL_OFFSET
    failcnt_value = (acqinterread4 & PHX_MP1.SEG1.PAT.CSC_FAIL_VAL) >> PHX_MP1.SEG1.PAT.CSC_FAIL_VAL_OFFSET
    totalcnt_value = 0 #totalcnt_value = (acqinterread5 & PHX_MP1.SEG1.PAT.CSC_TOTAL_VAL) >> PHX_MP1.SEG1.PAT.CSC_TOTAL_VAL_OFFSET
    cgencnt_value = (acqinterread6 & PHX_MP1.SEG1.PAT.CGEN_CYC_CNT_VAL) >> PHX_MP1.SEG1.PAT.CGEN_CYC_CNT_VAL_OFFSET

    captlen_value = 0 #captlen_value = (acqinterread7 & PHX_MP1.SEG1.PAT.CGEN_LEN_VAL) >> PHX_MP1.SEG1.PAT.CGEN_LEN_VAL_OFFSET
    arm_value =   (acqinterread8 & PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_MD) >> PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET
    trig_value =  (acqinterread8 & PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG_MD) >> PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET
    dqual_value = (acqinterread8 & PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_DC_QUAL_MD) >> PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET

    fqual_value = (acqinterread8 & PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_FC_QUAL_MD) >> PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET
    
    
    armed_value =  (acqinterread8 & PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM) >> PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_OFFSET
    triggered_value =  (acqinterread8 & PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG) >> PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG_OFFSET
    lenreach_value = 0 #lenreach_value =  (acqinterread8 & PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_LEN_REACH) >> PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_LEN_REACH_OFFSET

            
    #drh_value = (pelvlread2 & PHX_MP1.SEG1.MEVAL.DRH_COR_VAL) >> PHX_MP1.SEG1.MEVAL.DRH_COR_VAL_OFFSET
    #drh_realized = (pelvlread2 & PHX_MP1.SEG1.MEVAL.DRH_COR_REALIZED) >> PHX_MP1.SEG1.MEVAL.DRH_COR_REALIZED_OFFSET
    #drh_realized = (pelvlread2 & 0x80000000) >> 31

    
    
    acq_inter_read_mem_dict[0] =  ["ARM            ","[REP]  ",hex(arm_value)]
    acq_inter_read_mem_dict[1] =  ["               ","       ",""]
    acq_inter_read_mem_dict[2] =  ["TRIG           ","[TRIG]  ",hex(trig_value)]
    acq_inter_read_mem_dict[3] =  ["Data Qual      ","[DC]   ",hex(dqual_value)]
    acq_inter_read_mem_dict[4] =  ["Fail Qual      ","[FC]   ",hex(fqual_value)]
    acq_inter_read_mem_dict[5] =  ["Capt. Len      ","[CLEN] ",hex(captlen_value)]
    acq_inter_read_mem_dict[6] =  ["Capt. DONE     ","       ",""]
    acq_inter_read_mem_dict[7] =  ["               ","       "," "]
    acq_inter_read_mem_dict[8] =  ["Stop on F      ","[SOFEN]",hex(stoponf_value)]
    acq_inter_read_mem_dict[9] =  ["Ignore F       ","[IFEN] ",hex(ignoref_value)]
    acq_inter_read_mem_dict[10] = ["               ","       "," "]
    acq_inter_read_mem_dict[11] = ["Trig Cyc Cnt   ","[TRC]  ",hex(trc_value)]
    acq_inter_read_mem_dict[12] = ["Ign Fail Cnt   ","[IFEN] ",hex(ifc_value)]
    acq_inter_read_mem_dict[13] = ["               ","       ","       "]
    acq_inter_read_mem_dict[14] = ["Data Store Cnt ","       ",hex(datacnt_value)]
    acq_inter_read_mem_dict[15] = ["Fail Store Cnt ","       ",hex(failcnt_value)]
    acq_inter_read_mem_dict[16] = ["Total Store Cnt","       ",hex(totalcnt_value)]
    acq_inter_read_mem_dict[17] = ["CGEN cycle Cnt ","       ",hex(cgencnt_value)]
    acq_inter_read_mem_dict[18] = ["               ","       "," "]
    acq_inter_read_mem_dict[19] = ["Armed          ","       ",hex(armed_value)]
    acq_inter_read_mem_dict[20] = ["Triggered      ","       ",hex(triggered_value)]
    acq_inter_read_mem_dict[21] = ["Length Reached ","       ",hex(lenreach_value)]
    
    

    return acq_inter_read_mem_dict


def getRPTLoopUpreadData():
    
    clearRPTLookUPReadDict()
    global rpt_look_up_read_mem_dict


    Mpt_Reg.write(PHX_MP1.SEG1.PAT.RPTI_MEM_P, 0x0)

    for i in range (0, 1000):
        read_adr= Mpt_Reg.read(PHX_MP1.SEG1.PAT.RPTI_MEM_P)
        read_val= Mpt_Reg.read(PHX_MP1.SEG1.PAT.RPTI_MEM)
        
        rpt_look_up_read_mem_dict[i] = [hex(read_adr),"       ",hex(read_val)]

    return     rpt_look_up_read_mem_dict


def getSeqPointersReadData():

    clearSeqPointersReadDict()
    global seq_pointers_read_mem_dict
    
    
    #seqptrread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT) #VGEN_CACHE_STAT reg does not exist
    #seqptrread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.KAP_CACHE_STAT) #KAP_CACHE_STAT reg does not exist
    seqptrread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.JTC_KAP_SEG_LEN)
    seqptrread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR)
    seqptrread4=Mpt_Reg.read(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P)
    seqptrread5=Mpt_Reg.read(PHX_MP1.SEG1.PAT.SEG_ORDER_LEN)
    seqptrread6=Mpt_Reg.read(PHX_MP1.SEG1.PAT.SEG_ORDER_PTR)
    seqptrread7=Mpt_Reg.read(PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_PTR)
    seqptrread8=Mpt_Reg.read(PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN)

    '''
    #For Debug--------------------------------------
    print ("Sequencer Pointers reg dump")
    print ("VGEN_CACHE_STAT    : ", hex(seqptrread0))
    print ("KAP_CACHE_STAT     : ", hex(seqptrread1))
    print ("JTC_KAP_SEG_LEN    : ", hex(seqptrread2))
    print ("SEQ_GOTO_PTR       : ", hex(seqptrread3))
    print ("SEQ_GOTO_PTR_P     : ", hex(seqptrread4))
    print ("SEG_ORDER_LEN      : ", hex(seqptrread5))
    print ("SEG_ORDER_PTR      : ", hex(seqptrread6))
    print ("SCAN_SEG_ORDER_PTR : ", hex(seqptrread7))
    print ("SCAN_SEG_ORDER_LEN : ", hex(seqptrread8))
    print ("\n")
    #------------------------------------------------
    '''

    j0_value = 0 #j0_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC4) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC4_OFFSET
    j1_value = 0 #j1_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC5) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC5_OFFSET
    j2_value = 0 #j2_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC6) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC6_OFFSET
    j3_value = 0 #j3_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC7) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC7_OFFSET
    j4_value = 0 #j4_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC8) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC8_OFFSET
    j5_value = 0 #j5_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC9) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC9_OFFSET
    j6_value = 0 #j6_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC10) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC10_OFFSET
    j7_value = 0 #j7_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC11) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC11_OFFSET
    j8_value = 0 #j8_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC12) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC12_OFFSET
    j9_value = 0 #j9_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC13) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC13_OFFSET
    j10_value = 0 #j10_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC14) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC14_OFFSET
    j11_value = 0 #j11_value = (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC15) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_JTC15_OFFSET

    kap_value = 0 #kap_value = (seqptrread1 & PHX_MP1.SEG1.PAT.KAP_CACHE_STAT_KAJTC_STAT) >> PHX_MP1.SEG1.PAT.KAP_CACHE_STAT_KAJTC_STAT_OFFSET
    kaplen_value = (seqptrread2 & PHX_MP1.SEG1.PAT.JTC_KAP_SEG_LEN_VAL) >> PHX_MP1.SEG1.PAT.JTC_KAP_SEG_LEN_VAL_OFFSET
    #jcnum_value = (seqptrread4 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P_CNUM) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P_CNUM_OFFSET

    paradr_value = (seqptrread6 & PHX_MP1.SEG1.PAT.SEG_ORDER_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEG_ORDER_PTR_ADR_OFFSET
    parlen_value = (seqptrread5 & PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_LGTH) >> PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_LGTH_OFFSET
    paren_value = (seqptrread5 & PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_EN) >> PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_EN_OFFSET

    scanadr_value = (seqptrread7 & PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_PTR_ADR) >> PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_PTR_ADR_OFFSET
    scanlen_value = (seqptrread8 & PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH) >> PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH_OFFSET
    scanen_value = (seqptrread8 & PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_EN) >> PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_EN_OFFSET
    
    
    
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0x4)
    jadr0_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen0_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0x5)    
    jadr1_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen1_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0x6)
    jadr2_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen2_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0x7)
    jadr3_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen3_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0x8)
    jadr4_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen4_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0x9)
    jadr5_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen5_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0xA)
    jadr6_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen6_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0xB)
    jadr7_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen7_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0xC)
    jadr8_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen8_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0xD)
    jadr9_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen9_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0xE)
    jadr10_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen10_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0xF)
    jadr11_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    jen11_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P, 0x10)
    kapadr_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET
    kapen_value = (seqptrread3 & PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN) >> PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET

    par_cache_stat= 0 #par_cache_stat= (seqptrread0 & PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_PC) >> PHX_MP1.SEG1.PAT.VGEN_CACHE_STAT_PC_OFFSET
    par_cache_stat = (par_cache_stat & 0x3)


    seq_pointers_read_mem_dict[0] =  ["Par SOT  ","[PSP] ",hex(paradr_value),hex(parlen_value),hex(paren_value),hex(par_cache_stat)]
    seq_pointers_read_mem_dict[1] =  ["Scan SOT ","[SSP] ",hex(scanadr_value),hex(scanlen_value),hex(scanen_value),hex(par_cache_stat)]
    seq_pointers_read_mem_dict[2] =  ["CLC PTR  ","[CPTR]",hex(acq_addr)," "," "," "]

    seq_pointers_read_mem_dict[3] =  ["         ","      "," "," "," "," "]
    seq_pointers_read_mem_dict[4] =  ["KAP      ","[KSP] ",hex(kapadr_value),hex(kaplen_value),hex(kapen_value),hex(kap_value)]
    seq_pointers_read_mem_dict[5] =  ["Jump0    ","[J0P] ",hex(jadr0_value),"NA",hex(jen0_value),hex(j0_value)]
    seq_pointers_read_mem_dict[6] =  ["Jump1    ","[J1P] ",hex(jadr1_value),"NA",hex(jen1_value),hex(j1_value)]
    seq_pointers_read_mem_dict[7] =  ["Jump2    ","[J2P] ",hex(jadr2_value),"NA",hex(jen2_value),hex(j2_value)]
    seq_pointers_read_mem_dict[8] =  ["Jump3    ","[J3P] ",hex(jadr3_value),"NA",hex(jen3_value),hex(j3_value)]
    seq_pointers_read_mem_dict[9] =  ["Jump4    ","[J4P] ",hex(jadr4_value),"NA",hex(jen4_value),hex(j4_value)]
    seq_pointers_read_mem_dict[10] = ["Jump5    ","[J5P] ",hex(jadr5_value),"NA",hex(jen5_value),hex(j5_value)]
    seq_pointers_read_mem_dict[11] = ["Jump6    ","[J6P] ",hex(jadr6_value),"NA",hex(jen6_value),hex(j6_value)]
    seq_pointers_read_mem_dict[12] = ["Jump7    ","[J7P] ",hex(jadr7_value),"NA",hex(jen7_value),hex(j7_value)]
    seq_pointers_read_mem_dict[13] = ["Jump8    ","[J8P] ",hex(jadr8_value),"NA",hex(jen8_value),hex(j8_value)]
    seq_pointers_read_mem_dict[14] = ["Jump9    ","[J9P] ",hex(jadr9_value),"NA",hex(jen9_value),hex(j9_value)]
    seq_pointers_read_mem_dict[15] = ["Jump10   ","[J10P]",hex(jadr10_value),"NA",hex(jen10_value),hex(j10_value)]
    seq_pointers_read_mem_dict[16] = ["Jump11   ","[J11P]",hex(jadr11_value),"NA",hex(jen11_value),hex(j11_value)]

    


    return seq_pointers_read_mem_dict



def getFailStatReadData():
    
    clearFailStatReadDict()
    global fail_stat_read_mem_dict
    
    failstatread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.FCC_TSTCA)
    failstatread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.FCC_TSTCB)
    failstatread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PFC_FAIL_CNT)
    failstatread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.GFC_FAIL_CNT)


    tstca_value = (failstatread0 & PHX_MP1.SEG1.PAT.FCC_TSTCA_CNT) >> PHX_MP1.SEG1.PAT.FCC_TSTCA_CNT_OFFSET
    tstcb_value = (failstatread1 & PHX_MP1.SEG1.PAT.FCC_TSTCB_CNT) >> PHX_MP1.SEG1.PAT.FCC_TSTCB_CNT_OFFSET

    pfc_value = (failstatread2 & PHX_MP1.SEG1.PAT.PFC_FAIL_CNT_VAL) >> PHX_MP1.SEG1.PAT.PFC_FAIL_CNT_VAL_OFFSET
    gfc_value = (failstatread3 & PHX_MP1.SEG1.PAT.GFC_FAIL_CNT_VAL) >> PHX_MP1.SEG1.PAT.GFC_FAIL_CNT_VAL_OFFSET


    
    
    fail_stat_read_mem_dict[0] = ["Tst Ctcle Cnt A ",hex(tstca_value)]
    fail_stat_read_mem_dict[1] = ["Tst Ctcle Cnt B ",hex(tstcb_value)]
    fail_stat_read_mem_dict[2] = ["                ","         "]
    fail_stat_read_mem_dict[3] = ["Pin Fail Cnt    ",hex(pfc_value)  ]
    fail_stat_read_mem_dict[4] = ["Global Fail Cnt ",hex(gfc_value)  ]

    return fail_stat_read_mem_dict


def getMatchStatReadData():
    
    clearMatchStatReadDict()
    global match_stat_read_mem_dict
    
    matchread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.MATCH_FND_P)
    matchread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.MATCH_FND_DAT)
        
    matchptr_value = (matchread0 & PHX_MP1.SEG1.PAT.MATCH_FND_P_INC) >> PHX_MP1.SEG1.PAT.MATCH_FND_P_INC_OFFSET
    matchstat_value = (matchread1 & PHX_MP1.SEG1.PAT.MATCH_FND_DAT_STAT) >> PHX_MP1.SEG1.PAT.MATCH_FND_DAT_STAT_OFFSET
    matchoffset_value = (matchread1 & PHX_MP1.SEG1.PAT.MATCH_FND_DAT_OS) >> PHX_MP1.SEG1.PAT.MATCH_FND_DAT_OS_OFFSET
        
    if(matchstat_value == 1):
        matchstat = "Pass"
    else:
        matchstat = "Fail"
    
    
    
    
    match_stat_read_mem_dict[0] = [hex(matchptr_value),matchstat,hex(matchoffset_value)]
    #match_stat_read_mem_dict[1] = [" "," "," "]
    #match_stat_read_mem_dict[2] = [" "," "," "]
    

    return match_stat_read_mem_dict


def getSerdesStatReadData():
    
    clearSerdesStatReadDict()
    global serdes_stat_read_mem_dict
    
    serdesread0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR)  #MPAT
    serdesread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR)  #XPAT

    #mpat
    laneup_value0 = (serdesread0 & PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_LANE_UP) >> PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_LANE_UP_OFFSET
    channelup_value0 = (serdesread0 & PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_CHANNEL_UP) >> PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_CHANNEL_UP_OFFSET
    
    softerr_value0 = (serdesread0 & PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_SOFT_ERR) >> PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_SOFT_ERR_OFFSET        
    harderr_value0 = (serdesread0 & PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_HARD_ERR) >> PHX_MP1.SEG1.PAT.MPAT_SERDES_CSR_HARD_ERR_OFFSET 
    

    #xpat
    laneup_value1 = (serdesread1 & PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_LANE_UP) >> PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_LANE_UP_OFFSET
    channelup_value1 = (serdesread1 & PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_CHANNEL_UP) >> PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_CHANNEL_UP_OFFSET
    
    softerr_value1 = (serdesread1 & PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_SOFT_ERR) >> PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_SOFT_ERR_OFFSET        
    harderr_value1 = (serdesread1 & PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_HARD_ERR) >> PHX_MP1.SEG1.PAT.XPAT_SERDES_CSR_HARD_ERR_OFFSET 
    



    serdes_stat_read_mem_dict[0] = ["Lane Up   ",hex(laneup_value0), " ",hex(laneup_value1)]
    serdes_stat_read_mem_dict[1] = ["Channel Up",hex(channelup_value0), " ",hex(channelup_value1)]
    serdes_stat_read_mem_dict[2] = ["          "," ", " "," "]
    serdes_stat_read_mem_dict[3] = ["Soft Error",hex(softerr_value0), " ",hex(softerr_value1)]
    serdes_stat_read_mem_dict[4] = ["Hard Error",hex(harderr_value0), " ",hex(harderr_value1)]


    

    return serdes_stat_read_mem_dict


    
#Writing to Register======================================================================
#===========================Sequencer Setup===============================================

def setrep(rep_val):
    
    rep_val=int(rep_val[0])
    
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.REPDEC_RATE, rep_val)

    
    getSeqCtrlStatReadData()
    return True

#PER ---TBD

def setinit(init_val):
    
    init_val=int(init_val[0])

    reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.VGEN_CSR) & ~0x8
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.VGEN_CSR, (((init_val << PHX_MP1.SEG1.PAT.VGEN_CSR_INIT_SEQ_OFFSET) & 0x8 ) | reg_rd) | PHX_MP1.SEG1.PAT.VGEN_CSR_MODE_WE )



    getSeqCtrlStatReadData()
    return True

def setk0(k0_val):
    
    reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.VGEN_CSR) & ~0x4
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.VGEN_CSR, (((k0_val << PHX_MP1.SEG1.PAT.VGEN_CSR_KAP_OFFSET) & 0x4 ) | reg_rd) | PHX_MP1.SEG1.PAT.VGEN_CSR_MODE_WE )

    getSeqCtrlStatReadData()
    return True
#--------??-----------------------------------------------
def setpstart():
    
    
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.VGEN_CSR, 0x400 )
    
    refresh()
    getSeqCtrlStatReadData()
    return True

#def RES
#---------------------------------------------------------
def sethalt(halt_val):
    
    halt_value=halt_val

    reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.VGEN_CSR) & ~0x200
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.VGEN_CSR, (((halt_val << PHX_MP1.SEG1.PAT.VGEN_CSR_CPU_HALT_OFFSET) & 0x200 ) | reg_rd))

    getSeqCtrlStatReadData()    
    return True

def setkapen(kapen_val):
    
    reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.VGEN_CSR) & ~0x40
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.VGEN_CSR, (((kapen_val << PHX_MP1.SEG1.PAT.VGEN_CSR_EN_KAP_OFFSET) & 0x40 ) | reg_rd)| PHX_MP1.SEG1.PAT.VGEN_CSR_EN_KAP_WE)

    getSeqCtrlStatReadData()    
    return True
#======================Sequencer Pointers Setup================================
def setvmem(vmem_val):
    
    global set_vmem
    global addr
    vmem_val =int(vmem_val[0])
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.TXR_DIR_ADR,vmem_val)
    addr =      vmem_val
    set_vmem =0 
    getParallelVecMemReadData()
    return True   

#=============================================================================
def setpsp(psp_val):
    
    global vec_addr

    psp_ad =int(psp_val[0])
    psp_len =int(psp_val[1])
    psp_en =int(psp_val[2])

    vec_addr=psp_ad    


    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEG_ORDER_PTR,psp_ad)
    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEG_ORDER_LEN) & ~0x7FF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEG_ORDER_LEN, (((psp_len << PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_LGTH_OFFSET) & 0x7FF ) | reg_rd0)| PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_LGTH_WE)

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEG_ORDER_LEN) & ~0x1000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEG_ORDER_LEN, (((psp_en << PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_EN_OFFSET) & 0x1000) | reg_rd1)| PHX_MP1.SEG1.PAT.SEG_ORDER_LEN_EN_WE)


    getSeqPointersReadData()    
    return True

def setcptr(cptr_val):
    
    global acq_addr

    global acq_adr_set
    acq_adr_set =1

    cptr=int(cptr_val[0])
    acq_addr=cptr 
    
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.CLC_PTR, cptr)

    
    getSeqPointersReadData()
    getAcqMemReadData()
    return True




def setssp(ssp_val):
    
    global     scan_addr

    ssp_ad =int(ssp_val[0])
    ssp_len =int(ssp_val[1])
    ssp_en =int(ssp_val[2])

    scan_addr=ssp_ad    


    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_PTR,ssp_ad)
    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN) & ~0x7FF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN, (((ssp_len << PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH_OFFSET) & 0x7FF ) | reg_rd0)| PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH_WE)

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN) & ~0x1000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN, (((ssp_en << PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_EN_OFFSET) & 0x1000) | reg_rd1)| PHX_MP1.SEG1.PAT.SCAN_SEG_ORDER_LEN_EN_WE)


    getSeqPointersReadData()    
    return True

def setksp(ksp_val):
    
    ksp_ad =int(ksp_val[0])
    ksp_len =int(ksp_val[1])
    ksp_en =int(ksp_val[2])

     #scan_adr=ssp_ad    


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0x10)   #setting pointer to KAP
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((ksp_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((ksp_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    Mpt_Reg.write(PHX_MP1.SEG1.PAT.JTC_KAP_SEG_LEN,ksp_len)


    getSeqPointersReadData()    
    return True

def setj0p(j0p_val):
    
    j0p_ad =int(j0p_val[0])
    j0p_en =int(j0p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0x4)   #setting pointer to j0
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j0p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j0p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True

def setj1p(j1p_val):
    
    j1p_ad =int(j1p_val[0])
    j1p_en =int(j1p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0x5)   #setting pointer to j1
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j1p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j1p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True


def setj2p(j2p_val):
    
    j2p_ad =int(j2p_val[0])
    j2p_en =int(j2p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0x6)   #setting pointer to j2
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j2p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j2p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True


def setj3p(j3p_val):
    
    j3p_ad =int(j3p_val[0])
    j3p_en =int(j3p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0x7)   #setting pointer to j3
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j3p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j3p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True

def setj4p(j4p_val):
    
    j4p_ad =int(j4p_val[0])
    j4p_en =int(j4p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0x8)   #setting pointer to j4
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j4p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j4p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True

def setj5p(j5p_val):
    
    j5p_ad =int(j5p_val[0])
    j5p_en =int(j5p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0x9)   #setting pointer to j5
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j5p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j5p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True


def setj6p(j6p_val):
    
    j6p_ad =int(j6p_val[0])
    j6p_en =int(j6p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0xA)   #setting pointer to j6
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j6p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j6p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True

def setj7p(j7p_val):
    
    j7p_ad =int(j7p_val[0])
    j7p_en =int(j7p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0xB)   #setting pointer to j7
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j7p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j7p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True


def setj8p(j8p_val):
    
    j8p_ad =int(j8p_val[0])
    j8p_en =int(j8p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0xC)   #setting pointer to j8
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j8p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j8p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True

def setj9p(j9p_val):
    
    j9p_ad =int(j9p_val[0])
    j9p_en =int(j9p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0xD)   #setting pointer to j9
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j9p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j9p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True


def setj10p(j10p_val):
    
    j10p_ad =int(j10p_val[0])
    j10p_en =int(j10p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0xE)   #setting pointer to j10
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j10p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j10p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    

    getSeqPointersReadData()    
    return True

def setj11p(j11p_val):
    
    j11p_ad =int(j11p_val[0])
    j11p_en =int(j11p_val[1])

     


           
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_P,0xF)   #setting pointer to j11
    

    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x3FFFFFFF
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j11p_ad << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_ADR_OFFSET) & 0x3FFFFFFF ) | reg_rd0))

    reg_rd1 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR) & ~0x80000000
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR, (((j11p_en << PHX_MP1.SEG1.PAT.SEQ_GOTO_PTR_EN_OFFSET) & 0x80000000 ) | reg_rd1))


    getSeqPointersReadData()    
    return True

#================Acquire Interface=====================================================================================

def setarm(arm_val):
    
    if (arm_val[0] == 'dis'):
        arm_mode = 0
    elif (arm_val[0] == 'en'):
        arm_mode = 1
    elif (arm_val[0] == 'va'):
        arm_mode = 2
    else:
        arm_mode=0

    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR) & ~0x7
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR, (((arm_mode << PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET) & 0x7 ) | reg_rd0) | PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_TRIG_WE )

    if(arm_val[0] == 'va'):
        arm_adr=int(arm_val[1])
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.CGEN_ARM_ADR, arm_adr)

        

        getAcqInterReadData()
        return True

def settrig(trig_val):
    
    if (trig_val[0] == 'dis'):
        trig_mode = 0
    elif (trig_val[0] == 'en'):
        trig_mode = 1
    elif (trig_val[0] == 'imm'):
        trig_mode = 2
    elif (trig_val[0] == 'dly'):
        trig_mode = 3
    elif (trig_val[0] == 'cyc'):
        trig_mode = 4
    else:
        trig_mode=0

    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR) & ~0x70
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR, (((trig_mode << PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET) & 0x70 ) | reg_rd0) | PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_TRIG_WE )

    if(trig_val[0] == 'dly'):
        trig_dly=int(trig_val[1])
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.CGEN_TRIG_CNT, trig_dly)
    
    if(trig_val[0] == 'cyc' ):
        trig_cyc=int(trig_val[1])
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.CGEN_CYC_CNT, trig_cyc)
    
    getAcqInterReadData()
    return True

def setdc(dc_val):
    
    if (dc_val[0] == 'dis'):
        dc_mode = 0
    elif (dc_val[0] == 'en'):
        dc_mode = 1
    elif (dc_val[0] == 'range'):
        dc_mode = 2
    else:
        dc_mode=0

    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR) & ~0x300
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR, (((dc_mode << PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET) & 0x300 ) | reg_rd0) | PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_QUAL_WE )

    
    getAcqInterReadData()
    return True

def setfc(fc_val):
    
    if (fc_val[0] == 'dis'):
        fc_mode = 0
    elif (fc_val[0] == 'en'):
        fc_mode = 1
    elif (fc_val[0] == 'range'):
        fc_mode = 2
    else:
        fc_mode=0

    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR) & ~0xC00
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR, (((fc_mode << PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET) & 0xC00 ) | reg_rd0) | PHX_MP1.SEG1.PAT.CGEN_INPUT_FILT_CSR_QUAL_WE )

    
    getAcqInterReadData()
    return True

def setclen(clen_val):
    
    clen_val=int(clen_val[0])
    
    #Mpt_Reg.write(PHX_MP1.SEG1.PAT.CGEN_LEN, clen_val) #CGEN_LEN reg does not exist
       
    
    getAcqInterReadData()
    return True

def setsofen(sofen_val):
    
    sofen_val=int(sofen_val[0])
    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.FCC_CSR) & ~0x4
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.FCC_CSR, (((sofen_val << PHX_MP1.SEG1.PAT.FCC_CSR_ST_FL_OFFSET) & 0x4 ) | reg_rd0) | PHX_MP1.SEG1.PAT.FCC_CSR_ST_WE )      
    
    getAcqInterReadData()
    return True

def setifen(ifen_val):
    
    ifen_val=int(ifen_val[0])
    
    reg_rd0 = Mpt_Reg.read (PHX_MP1.SEG1.PAT.FCC_CSR) & ~0x20
    Mpt_Reg.write (PHX_MP1.SEG1.PAT.FCC_CSR, (((ifen_val << PHX_MP1.SEG1.PAT.FCC_CSR_IF_ON_CNT_OFFSET) & 0x20) | reg_rd0) | PHX_MP1.SEG1.PAT.FCC_CSR_IF_WE )      
    
    getAcqInterReadData()
    return True

def settrc(trc_val):
    

    trc_val=int(trc_val[0])
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.FCC_TRC, trc_val)
           
    getAcqInterReadData()
    return True

def setifc(ifc_val):
    
    ifc_val=int(ifc_val[0])
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.FCC_IFC, ifc_val)
           
    getAcqInterReadData()
    return True


#==============================================================================================================================================                                                                                                                                                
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
