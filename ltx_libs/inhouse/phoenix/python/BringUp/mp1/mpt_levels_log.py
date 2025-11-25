#!/usr/bin/python3

'''user/tools/linux/bin/python
'''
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
import pin_gui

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
        #import PHX_MP1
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
global adc_ch
adc_ch=0
#-------int values-----------------
global f1_val_v,f0_val_v,vt_val_v,cv_val_v,fv_val_v,fi_v,vclmp_val_v,iclmp_v,fm,ir_val
f1_val_v=0
f0_val_v=0
vt_val_v=0
cv_val_v=0
fv_val_v=0
fi_v=0
vclmp_val_v=0
iclmp_v=0
ir_val=0
#---------------------------------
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
global adc_val
adc_val =0x0
global samp_num
samp_num = 0
global adc_mean, adc_min, adc_max, adc_stand_devi
adc_mean=0
adc_min=0
adc_max=0
adc_stand_devi=0
global lvl
lvl=0
global Mpt_Reg

#==============================PMU_CAL & LVL_CAL mem c0 addr=====================================================================================
c0_addr={}
c0_lvl_adr={}

c0_pmu_adr= {'fv': 0, 'fir0src': 4, 'fir0sink':8, 'fir1src': 12, 'fir1sink':16, 'fir2src': 20, 'fir2sink':24, 'fir3src': 28, 'fir3sink':32, 'fir4src': 36, 'fir4sink':40, 'vclamp':44, 'iclampir0':48, 'iclampir1':52, 'iclampir2':56, 'iclampir3':60, 'iclampir4':64}

c0_lvl_adr= {'f1': 0, 'f0':4, 'vt':8, 'cv':12} 
#================================================================================================================================================

__selectedHwSlot = 30
__userSelectedSlot = 20
__selectedSegment = 1
__selectedCpid = 0
__selectedCpix = 0
__selectedCpin = 0

#Instrument Resource and Object Definition
Mpt_Reg    = None
MPAT = PHX_MP1.SEG1.PAT
#Cpin_Segment = PHX_MP1.SEG1.PAT
instrThctl   = None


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

def PE_reg():
    
    print("\n")
    
    print("PE Register Dump:")
    print("-----------------------------------------------------------------------------------------------")
    #Mpt_Reg  = None

             

    #-----------For resource 0-----------------------------------------------------
    Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)    
    cen1=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_CHIP_ID)
    #cen2=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_INT_EXT_ALM)
    #cen3=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_TERM_CTL)
    cen3=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL)
    cen4=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL)
    cen5=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1)
    cen6=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_FN_DLY_DAC_CTL)
    cen7=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL0)
    cen8=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL1)
    cen9=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL2)
    cen10=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_BGTC_ADJ)
    cen11=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_RES)
    cen12=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_PLL_CTL)

    cen13=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_EXT_ALARM)
    cen14=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_INT_ALARM)


    
    print("Central Registers")
    print("PE_CEN_CHIP_ID, PE_CEN_RES, PE_CEN_PWR_CTL, PE_CEN_MON_CTL, PE_CEN_PWR_DN1, PE_CEN_FN_DLY_DAC_CTL") 
    print("PE_CEN_LPF_CTL0, PE_CEN_LPF_CTL1, PE_CEN_LPF_CTL2, PE_CEN_BGTC_ADJ, PE_CEN_PLL_CTL, PE_CEN_EXT_ALARM, PE_CEN_INT_ALARM")
    print("Resource 0") 
    print(hex4(cen1),hex4(cen11),hex4(cen3),hex4(cen4),hex4(cen5),hex4(cen6))
    print(hex4(cen7),hex4(cen8),hex4(cen9),hex4(cen10),hex4(cen12), hex4(cen13), hex4(cen14))

    '''
    print (hex4(cen1),hex4(cen3),hex4(cen4),hex4(cen5),hex4(cen6),hex4(cen7))
    print (hex4(cen8),hex4(cen9),hex4(cen10),hex4(cen11),hex4(cen12))
    '''

    #-----------For resource 12-----------------------------------------------------
    Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', 12)    
    cen1=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_CHIP_ID)
    #cen2=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_INT_EXT_ALM)
    #cen3=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_TERM_CTL)
    cen3=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL)
    cen4=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL)
    cen5=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1)
    cen6=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_FN_DLY_DAC_CTL)
    cen7=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL0)
    cen8=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL1)
    cen9=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL2)
    cen10=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_BGTC_ADJ)
    cen11=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_RES)
    cen12=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_PLL_CTL)
    
    cen13=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_EXT_ALARM)
    cen14=Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CEN_INT_ALARM)


    
    print("Resource 12") 

    print(hex4(cen1),hex4(cen11),hex4(cen3),hex4(cen4),hex4(cen5),hex4(cen6))
    print(hex4(cen7),hex4(cen8),hex4(cen9),hex4(cen10),hex4(cen12), hex4(cen13), hex4(cen14))

    '''
    print (hex4(cen1),hex4(cen3),hex4(cen4),hex4(cen5),hex4(cen6),hex4(cen7))
    print (hex4(cen8),hex4(cen9),hex4(cen10),hex4(cen11),hex4(cen12))
    '''

       
    print("\n")
    print("Channel register")
    print("PE_CH_FLG_STAT,PE_CH_ANALOG_CTL,PE_CH_PMU_CTL,PE_CH_LVL_SEL_PMU_CTL,PE_CH_EN_PATH_CTL,PE_CH_DA_PATH_CTL ,PE_CH_CMP_A_PATH_CTL")
    print("PE_CH_CMP_B_PATH_CTL,PE_CH_EN_DLY_COR,PE_CH_DA_DLY_COR,PE_CH_CMP_A_DLY_COR,PE_CH_CMP_B_DLY_ADJ,PE_CH_RAF_CTL, PE_CH_RNG_OSC")
    print("PE_CH_F0_LVL, PE_CH_F1_LVL, PE_CH_F2_LVL, PE_CH_ICLAMP_DPC_CTL, PE_CH_PWR_DN1, PE_CH_PWR_DN2, PE_CH_PWR_DN3")
    print("PE_CH_ILOAD_COMP, PE_CH_MON_CTL, PE_CH_DIAG")
    
    for rsrcs in range(0, 84):
        Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', rsrcs)
        ch1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_FLG_STAT)
    ch2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_ANALOG_CTL)

    #ch2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_IRANGE_SEL)
    ch3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL)
    ch4=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL)
    ch5=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_EN_PATH_CTL)
    ch6=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_DA_PATH_CTL)
    ch7=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_CMP_A_PATH_CTL)
    ch8=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_CMP_B_PATH_CTL)
    ch9=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_EN_DLY_COR)
    ch10=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_DA_DLY_COR)
    ch11=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_CMP_A_DLY_COR)
    ch12=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_CMP_B_DLY_ADJ)
    ch13=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_RAF_CTL)
    ch14=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_RNG_OSC)
    ch15=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_F0_LVL)
    ch16=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_F1_LVL)
    ch17=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_F2_LVL)
    ch18=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_ICLAMP_DPC_CTL)
    ch19=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1)
    ch20=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2)
    ch21=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3)
    ch22=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_ILOAD_COMP)
    ch23=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_MON_CTL)
    ch24=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_DIAG)

    print("Channel " + str(rsrcs))
    print(hex4(ch1),hex4(ch2),hex4(ch3),hex4(ch4),hex4(ch5),hex4(ch6),hex4(ch7))
    print(hex4(ch8),hex4(ch9),hex4(ch10),hex4(ch11),hex4(ch12),hex4(ch13),hex4(ch14))
    print(hex4(ch15),hex4(ch16),hex4(ch17),hex4(ch18),hex4(ch19),hex4(ch20),hex4(ch21))
    print(hex4(ch22),hex4(ch23),hex4(ch24))

            


    Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)

    
    return True

def setres(res_read):

    print("res_read[0]: ", res_read[0])  
    data = int(res_read[0])

    Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', data)

    print(" Resource set at: ",  data)

    return True


def setpe(pe_read):
    reg_name= pe_read[0]

    print("pe_read[1]: ", pe_read[1])

    data =      int(pe_read[1], 16)




    #if (reg_name == 'rsc'):
        #Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', data)
    

    #-------Central Chan---------------------------------------------------------------------------
    if (reg_name == 'cen_pwr_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL, data)    
    
    if (reg_name == 'cen_mon_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL, data)

    if (reg_name == 'cen_pwr_dn1'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1, data)

    if (reg_name == 'cen_fn_dly_dac_clt'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_FN_DLY_DAC_CTL, data)
    
    if (reg_name == 'cen_lpf_ctl0'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL0, data)

    if (reg_name == 'cen_lpf_ctl1'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL1, data)\

    if (reg_name == 'cen_lpf_ctl2'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_LPF_CTL2, data)

    if (reg_name == 'cen_bgtc_adj'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_BGTC_ADJ, data)

    if (reg_name == 'cen_pll_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CEN_PLL_CTL, data)

    #------------------------------------------------------------------------------------------

    if (reg_name == 'ch_irange_sel'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_IRANGE_SEL, data)

    if (reg_name == 'ch_pmu_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL, data)

    if (reg_name == 'ch_lvl_sel_pmu_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL, data)

    if (reg_name == 'ch_en_path_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_EN_PATH_CTL, data)

    if (reg_name == 'ch_da_path_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_DA_PATH_CTL, data)

    if (reg_name == 'ch_cmp_a_path_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_CMP_A_PATH_CTL, data)

    if (reg_name == 'ch_cmp_b_path_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_CMP_B_PATH_CTL, data)

    if (reg_name == 'en_dly_cor'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_EN_DLY_COR, data)

    if (reg_name == 'ch_da_dly_cor'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_DA_DLY_COR, data)

    if (reg_name == 'ch_cmp_a_dly_cor'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_CMP_A_DLY_COR, data)

    if (reg_name == 'ch_cmp_b_dly_adj'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_CMP_B_DLY_ADJ, data)

    if (reg_name == 'ch_raf_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_RAF_CTL, data)

    if (reg_name == 'ch_rng_osc'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_RNG_OSC, data)

    if (reg_name == 'ch_f0_lvl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_F0_LVL, data)

    if (reg_name == 'ch_f1_lvl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_F1_LVL, data)

    if (reg_name == 'ch_f2_lvl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_F2_LVL, data)

    if (reg_name == 'ch_iclamp_dpc_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_ICLAMP_DPC_CTL, data)

    if (reg_name == 'ch_pwr_dn1'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1, data)

    if (reg_name == 'ch_pwr_dn2'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2, data)

    if (reg_name == 'ch_pwr_dn3'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3, data)

    if (reg_name == 'ch_iload_comp'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_ILOAD_COMP, data)

    if (reg_name == 'ch_mon_ctl'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_MON_CTL, data)

    if (reg_name == 'ch_daig'):
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_DIAG, data)

    PE_reg()
    return True
#==================================================================================
#--Power up all sub circuits in PE
def PE_pwrup():

    for i in range (0,84):
        Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', i)

        # power up all sub circuits in PE
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL,
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_T_CK_TERM_WE     | PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_T_CK_TERM     |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE | PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_ALT_T_CK_TERM |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_R_CK_TERM_WE     | PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_R_CK_TERM     |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE  | PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_PLL_T_MAX_ON  |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE  | PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_PLL_T_MIN_ON  |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_IO_ON_WE         | PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_IO_ON |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_CEN_BIAS_ON_WE   | PHX_MP1.SEG1.PAT.PE_CEN_PWR_CTL_CEN_BIAS_ON )

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL,
                   PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_AUX_MON_ON_WE | PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_AUX_MON_ON)

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1,
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1_CEN_TJ_ON_WE | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1_CEN_TJ_ON |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1_V_REF_ON_WE  | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN1_V_REF_ON)

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CEN_FN_DLY_DAC_CTL,
                   PHX_MP1.SEG1.PAT.PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON_WE | PHX_MP1.SEG1.PAT.PE_CEN_FN_DLY_DAC_CTL_DLY_DAC_ON)

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2,
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_T_REF_ON_WE      | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_T_REF_ON      | 
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_T_CK_ON_WE       | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_T_CK_ON       |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_R_CK_ON_WE       | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_R_CK_ON       |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_SYNC_EN_ON_WE    | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_SYNC_EN_ON    |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_ASYNC_EN_ON_WE   | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_ASYNC_EN_ON   |
                   PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_ALT_T_CK_ON_WE   | PHX_MP1.SEG1.PAT.PE_CEN_PWR_DN2_ALT_T_CK_ON)
           

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1,
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_TJ_ON_WE        | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_TJ_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_MI_ILC_ON_WE    | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_MI_ILC_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_ILC_ON_WE       | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_ILC_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_S_GND_ON_WE     | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_S_GND_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_F_GND_ON_WE     | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_F_GND_ON |
                   #PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_CV_LVL_ON_WE    | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_CV_LVL_ON |     #Reg does not exist
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_CLMP_LVL_ON_WE  | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_CLMP_LVL_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_VTT_LVL_ON_WE   | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_VTT_LVL_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_F1_LVL_ON_WE    | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_F1_LVL_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_F0_LVL_ON_WE    | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_F0_LVL_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_MI_FI_ICI_ON_WE | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_MI_FI_ICI_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_ICL_ON_WE       | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_ICL_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_PMU_ON_WE       | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_PMU_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_DRV_ON_WE       | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_DRV_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_CH_BIAS_ON_WE   | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_CH_BIAS_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_DAC_CEN_ON_WE   | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_DAC_CEN_ON)

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2,
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_BASE_ON_WE     | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_BASE_ON     |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON_WE  | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_SYNC_MD_ON  |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON_WE | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_ASYNC_MD_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON_WE    | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_DA_FO_MD_ON    |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_EN_BASE_ON_WE     | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_EN_BASE_ON     |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON_WE  | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_EN_SYNC_MD_ON  |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON_WE | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_RTIO_EN_ASYNC_MD_ON |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_DA_FD_FEA_ON_WE        | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_DA_FD_FEA_ON        | 
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_EN_FD_FEA_ON_WE        | PHX_MP1.SEG1.PAT.PE_CH_PWR_DN2_EN_FD_FEA_ON)

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3,
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_COMP_A_ON_WE           |PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_COMP_A_ON           |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_DIFF_COMP_ON_WE        |PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_DIFF_COMP_ON        |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_RTIO_COMP_BASE_ON_WE   |PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_RTIO_COMP_BASE_ON   |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON_WE   |PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_RTIO_COMP_PH_2_ON   |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_CA_FD_FEA_ON_WE        |PHX_MP1.SEG1.PAT.PE_CH_PWR_DN3_CA_FD_FEA_ON)

        # power down ILC compensation
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1,
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_MI_ILC_ON_WE    | (0x0 << PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_MI_ILC_ON_OFFSET) |
                   PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_ILC_ON_WE       | (0x0 << PHX_MP1.SEG1.PAT.PE_CH_PWR_DN1_ILC_ON_OFFSET))

    #Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)
    Select_diag()
    #selectRsrcGroup()
    print("PE Power up")
    return True

def Select_diag():

    #====VCC daig selected

    for i, k in enumerate(pin_lst):
        Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', k)

        # setup An-Diag to measure the source selected.    
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CH_DIAG,
                   PHX_MP1.SEG1.PAT.PE_CH_DIAG_SEL_AD_WE | (30 << PHX_MP1.SEG1.PAT.PE_CH_DIAG_SEL_AD_OFFSET))

        # select aux_mon bypass path, turn off aux-mon-oe(bypass is selected).
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL,
                   PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_AUX_MON_OE_WE | (0x0 << PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_AUX_MON_OE_OFFSET) |
                   PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_AUX_MON_BP_WE | (0x1 << PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_AUX_MON_BP_OFFSET))
             
        # select Channel # to connect to Aux mon.
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL,
                   PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_SEL_AUX_MON_WE | (((k%12) & 0xf) << PHX_MP1.SEG1.PAT.PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET))

        # select An-Diag and Ref-Gnd for An-Diag measure.
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PE_CH_MON_CTL,
                   PHX_MP1.SEG1.PAT.PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x7 << PHX_MP1.SEG1.PAT.PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                   PHX_MP1.SEG1.PAT.PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x7 << PHX_MP1.SEG1.PAT.PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET))


        # Connect the PE Monitor output to ADC
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.CAL_SWITCH_CTL,
                   PHX_MP1.SEG1.PAT.CAL_SWITCH_CTL_CCAL_WE | (0x0 <<PHX_MP1.SEG1. PAT.CAL_SWITCH_CTL_CCAL_OFFSET))


    #Mpt_Reg=assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)
    selectRsrcGroup()
    print("Daig Selected")
    return True

#=================================================================================
def createBST():
    global Btree    
    Btree=BST()             #Creat 
    print("Btree object created")    
    
    return True


class Node:
    lef=None
    right=None
    data=None
    
     #initialize left, right and parent node
    def __init__(self, data=None, l=None, r=None):
        self.left=l
        self.right=r
        self.data=data

class BST:
    
    global root 

    def _init_(self):
        self.root=None   #initialize root node
    

    def addNode(self, data):
        return Node(data)   #Create new node

    def insert(self,root,data):             #Insert new data
        if root==None:                   #if no data found, then add it
            return self.addNode(data)        
        else:                                   #Traverse tree to find empty place to store data
            if data <= root.data:         
                root.left = self.insert(root.left, data)
            else:
                root.right = self.insert(root.right, data)
            return root

    def search(self,root,search_data):                                    #Serach data in B tree
        if root==None:
            return 0                                                #If B tree empty returns 0    
        else:
            if len(pindict[search_data]) == len(pindict[root.data]): # compare length of data in B tree and search data
                #hi = len(pindict[root.data])                      # if length is equal it will perfrom Binary search to see
                #lo = 0                                            #if elments of both the data is same
                
                temp1= pindict[root.data]                                
                temp2=pindict[search_data]
            
                flag=(temp1 == temp2)                     #Don't need binary serach. There is build in function for list    
                
                '''
                #Performing Binary search and comparision
                flag =0
                for v, it in enumerate(temp2):
                    if(flag==2):                    # if length is equal it will perfrom Binary search to see
                        break
                    flag =0     
                    hi = len(pindict[root.data])                     
                                    lo = 0
                    val=temp2[v]
                    while lo<hi:        
                        mid=(lo+hi)//2
                        midval = temp1[mid]
                        if midval < val:
                             lo = mid+1
                            flag =2
                        elif midval > val:
                            hi =mid
                            flag=2
                        elif midval == val:
                            flag=1
                            lo=hi
                '''            
                if(flag==0):                                
                    flag=-1
                    return 1
            
                
            else:                                         #Move on to next node
                temp1=search_data
                temp1=temp1.lstrip("PIN_GROUP")
                temp1=int(temp1)

                temp2=root.data
                temp2=temp2.lstrip("PIN_GROUP")
                temp2=int(temp2)

                if  temp1 < temp2:
                    return self.search(root.left,search_data)
                else:
                    return self.search(root.right,search_data) 
    #--Prints B tree.  For Debug-------
    def printTree(self,root):
        if root==None:
            pass        #If root is null, Do nothing 
        else:
            print("root:          ", root.data)
            self.printTree(root.left)              #Traverse left node
            print("root.data:          ", root.data)         #print (data)
            print("pindict[root.data]: ", pindict[root.data])    
            print("\n")
            self.printTree(root.right)            #traverse right node





#=====================================================================================
def selectRsrcGroup():

    global index
    global root
    global tree
    i=0            

    curSlot           = TesterBus.Resource("Slot" +str(slotNum)) # TesterBus.Resource(instrument_name) # get slot
    slt               = curSlot.getInstrument()          # get instrument
    segBus            = slt.getRegisterBus(seg_name)      # get segment
    segBusRsrcs       = segBus.getBusResourceGroup()    # get resources for that bus/segment
    segIdRsrc         = segBusRsrcs.listResourceItems() # list them into the dictionary

    rsrc_namearry=[]  #arry for list resource that needs to be assign

    for i, m  in enumerate(pin_lst):   
        j=pin_lst[i]                            
        rsrc_namearry.append(segIdRsrc[j])
    
    groupName= "PIN_GROUP" + str(index)    #creating group name dynamically

    PinGroup.append(groupName)         #Group name list
    
    pindict[PinGroup[index]]=pin_lst       #Dictionary key = group name and value =pin list : {groupName : pin_lst, ....}
    keys=list(pindict.keys())           # creats list of  keys

    

    while tree ==0:                             
        root=Btree.addNode(PinGroup[index])    #Adding root node (which is first pin list)
        tree =1                            


    if  Btree.search(root,PinGroup[index]):               #Seraching Binary Tree for that group
        if tree == 1:                                 #avoindg searching topmost root
            index =index+1
            tree=2
        else:                                        #Item is in the BTree

            rsrc = TesterBus.Resource("NullResourceGroup")
            rsrc.createResourceGroup(groupName, rsrc_namearry)  #creating resource group
            rsrc = TesterBus.Resource(groupName)
            Mpt_Reg.setResource(rsrc)   

            del pindict[PinGroup[index]]         #removing group name and pin list from dicitonary
            PinGroup.remove(PinGroup[-1])        #removing group name from group name list
            #index=index-1                        #Decrement index to resue group name
    else:                                                #Group name not found in B Tree
        Btree.insert(root,PinGroup[index])           # insert group name in B tree
        rsrc = TesterBus.Resource("NullResourceGroup") 
        rsrc.createResourceGroup(groupName, rsrc_namearry)  #creating resource group

        rsrc = TesterBus.Resource(groupName)              
        Mpt_Reg.setResource(rsrc)                    # Setting resource to group
        
        index=index+1                                    
    

    #Btree.printTree(root)                                     #B Tree Print for debug
    return True

        
#===================================================================================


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
    

    
    

    time.sleep(0.000001)    #1 us delay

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


        
    #print("DDS set")
    #return True

def sbus_clear():
    Mpt_Reg.write(PHX_MP1.SEG1.CPIN.SBUS_CTL,    0x80000000)
    time.sleep(0.000001)    #1 us delay
    print("Sbus clear")
    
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

    #print ("instrName: ",instrName)
    #print ("segIdRsrc: ", segIdRsrc)
    #print ("rsrcNum: ", rsrcNum)
    #print ("slotName: ", slotName)
    #print ("segName: ", segName)
    #print ("slotNum: ", slotNum)
    #print ("busReg: ", busReg)
    #print ("segBus: ", segBus)
    #print ("slt: ", slt)
    #print ("curSlot: ", curSlot)
    #print ("segBusRsrcs: ", segBusRsrcs)

    #print ("segmentReg: ", segmentReg)
    # *******************************************************************
    # This code is to retrieve the PHX_MP1 Eval board resources for Segment 1
    curSlot           = TesterBus.Resource("Slot" +str(slotNum)) # TesterBus.Resource(instrName) # get slot
    #print ("curSlot :", curSlot)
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
    
        

    
    #print ("segIdRsrc: ", segIdRsrc)
    #print ("rsrcName: ", rsrcName)
    #print ("slotName: ", slotName)
    #print ("segName: ", segName)
    #print ("busReg: ", busReg)
    #print ("segBus: ", segBus)
    #print ("slt: ", slt)
    #print ("curSlot: ", curSlot)
    #print ("segBusRsrcs: ", segBusRsrcs)
    
    #print ("segmentReg: ", segmentReg)
    

    return segmentReg




#=====================================================================================
'''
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
    curSlot           = TesterBus.Resource("Slot" +str(slotNum)) #  TesterBus.Resource(instrName) # get slot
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
            slItr.next()
        else:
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

    rsrcName = segIdRsrc[rsrcNum]
    #segmentReg.setResource(rsrcName)
    
    #print ("segIdRsrc: ", segIdRsrc)
    #print ("rsrcName: ", rsrcName)
    #print ("slotName: ", slotName)
    #print ("segName: ", segName)
    #print ("busReg: ", busReg)
    
    
    return segmentReg
'''

#################################################################
##### find PHX_MP1 slots


def findSlots() :

    retLst = []
    for lst in list(InstrSlot.slotIdName.values()) :
        if(lst[1]== 'PHX_MP1'):
        #print ("lst[1]: ",lst[1])
            retLst.append(lst[0] + "." + lst[1])
        #else:
            #retLst.append("")        

    return retLst

isSlotSet = False
isSegSet  = False

global lastError
lastError = ''


errMsg = ''
#---Dictionaries for GUI---
# Don't show key in GUI
pe_level_read_mem_dict    = dict()
pe_ref_setup_mem_dict = dict()
adc_measure_mem_dict = dict()
select_signals_mem_dict = dict()
level_status_mem_dict = dict()
cal_coefficients_mem_dict =dict()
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


def clearPeLevelReadDict():
    global pe_level_read_mem_dict
    pe_level_read_mem_dict.clear()

    
    pe_level_read_mem_dict[0] = ["              ", " ","","","","","","","","","","","","","","","",""]
    pe_level_read_mem_dict[1] = ["              ", " ","","","","","","","","","","","","","","","",""]
    pe_level_read_mem_dict[2] = ["              ", " ","","","","","","","","","","","","","","","",""]
       
    

def clearPeRefSetupMemDict():
    global pe_ref_setup_mem_dict
    pe_ref_setup_mem_dict.clear()

    #print ("pindir_lst in clear pre ref", pindir_lst)
    for i, k  in enumerate(pindir_lst):    
        pe_ref_setup_mem_dict[i] = ["              ", " "," "," "," "," "," "," "," "," "," "," "]

    #pe_ref_setup_mem_dict[1] = ["              ", " "," "," "," "," "," "," "," "," "," "," "]
    #pe_ref_setup_mem_dict[2] = ["              ", " "," "," "," "," "," "," "," "," "," "," "]

def clearAdcMeasureMemDict():
    global adc_measure_mem_dict
    adc_measure_mem_dict.clear()
        
    #adc_measure_mem_dict[0]  = ["      "," ","-"]    
    adc_measure_mem_dict[0]  = ["      "," ","          "," ", " ", " ", " ", " "]
    adc_measure_mem_dict[1]  = ["      "," ","          "," ", " ", " ", " ", " "]
    adc_measure_mem_dict[2]  = ["      "," ","          "," ", " ", " ", " ", " "]

def clearSelectSignalsMemDict():
    global select_signals_mem_dict
    select_signals_mem_dict.clear()

    select_signals_mem_dict[0]  = ["Pin Channel "," ","-"]


def clearLevelStatusMemDict():
    global level_status_mem_dict
    level_status_mem_dict.clear()

    level_status_mem_dict[0]  = ["FPGA Rev ID       "," ","-"]
    level_status_mem_dict[1]  = ["PE Serial IF Busy "," ","-"]
    level_status_mem_dict[2]  = ["ADC Measure Busy  "," ","-"]
    level_status_mem_dict[3]  = ["DAC Update Busy   "," ","-"]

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
    clearPeLevelReadDict()
    clearPeRefSetupMemDict()
    clearAdcMeasureMemDict()
    clearSelectSignalsMemDict()
    clearLevelStatusMemDict()
    clearCalCoefficientsMemDict()

#--- End of Dictionaries---


#------------------- Utilities -------------------

# This function refresh all dictionaries content
def refresh():
    getPElevelReadData()
    getPErefSetupData()
    #getAdcMeasureData()
    getSelectSignalsData()
    getLevelStatusData()
    getCalCoefficientsData()

# This function prints all dictionaries, it is used in console version
def dumpValues():
    printDict(pe_level_read_mem_dict)
    printDict(pe_ref_setup_mem_dict)
    printDict(adc_measure_mem_dict)
    printDict(select_signals_mem_dict)
    printDict(level_status_mem_dict)
    printDict(cal_coefficients_mem_dict)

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

def hex4(var):
    var_str = re.sub("[lL]","",'0x%0.4X' % var) #hex(var))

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


#----------------End Utilities -------------------

#-------------------------------------------------
#
#                Get Functions
#
#-------------------------------------------------
# Reading data for 'CPIN Event Log' table
def getPElevelReadData():

    #fpga_rev =Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)# (level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating COR")
    #print ("fpga_rev: ", hex(fpga_rev))


    time.sleep(0.000001)  #1us delay
    #level_status2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS)
    #time.sleep(1)
    #adc_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY_OFFSET
    #dac_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET
    #time.sleep(1)
    
    #print ("Updating COR")

    dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1

    watchdog=0
    watchdog_limit=10
    while (dac_busy_rd == 0x1 and watchdog < watchdog_limit):
        print("DAC is busy")
        dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1
        time.sleep(0.000001)   #1 us delay
        watchdog = watchdog + 1     

    #print ("DAC is idle")
        
    clearPeLevelReadDict()
    global pe_level_read_mem_dict
    
    #pelvlread1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DUT_PIN_CFG)
    pelvlread2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DRH_COR)
    pelvlread3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DRL_COR)
    pelvlread4=Mpt_Reg.read(PHX_MP1.SEG1.PAT.VTERM_COR)
    pelvlread5=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CMP_TH_COR)

    #Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG, 0x4)
    pelvlread6=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_FV_COR)

    #Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG, 0xC)
    pelvlread7=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_FI_COR)

    pelvlread8=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_VC_COR)
    pelvlread9=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_IC_COR)

    #pdir = (pelvlread1 & PHX_MP1.SEG1.PAT.PAT.DUT_PIN_CFG_DIR) >> PHX_MP1.SEG1.PAT.DUT_PIN_CFG_DIR_OFFSET
        
    drh_value = (pelvlread2 & PHX_MP1.SEG1.PAT.DRH_COR_VAL) >> PHX_MP1.SEG1.PAT.DRH_COR_VAL_OFFSET
    #drh_raw= float(drh_value)/0.0001831
    #print ("drh_raw: ", drh_raw)

    #drh_realized = (pelvlread2 & PHX_MP1.SEG1.PAT.DRH_COR_REALIZED) >> PHX_MP1.SEG1.PAT.DRH_COR_REALIZED_OFFSET
    drh_realized = (pelvlread2 & 0x80000000) >> 31

    drl_value = (pelvlread3 & PHX_MP1.SEG1.PAT.DRL_COR_VAL) >> PHX_MP1.SEG1.PAT.DRL_COR_VAL_OFFSET
    #drl_realized = (pelvlread3 & PHX_MP1.SEG1.PAT.DRL_COR_REALIZED) >> PHX_MP1.SEG1.PAT.DRL_COR_REALIZED_OFFSET    
    drl_realized = (pelvlread3 & 0x80000000) >> 31

    vterm_value = (pelvlread4 & PHX_MP1.SEG1.PAT.VTERM_COR_VAL) >> PHX_MP1.SEG1.PAT.VTERM_REF_VAL_OFFSET
    #vterm_realized = (pelvlread4 & PHX_MP1.SEG1.PAT.VTERM_COR_REALIZED) >> PHX_MP1.SEG1.PAT.VTERM_COR_REALIZED_OFFSET
    vterm_realized =(pelvlread4 & 0x80000000) >> 31
  
    cmp_value = (pelvlread5 & PHX_MP1.SEG1.PAT.CMP_TH_COR_VAL) >> PHX_MP1.SEG1.PAT.CMP_TH_COR_VAL_OFFSET
    #cmp_realized = (pelvlread5 & PHX_MP1.SEG1.PAT.CMP_TH_COR_REALIZED) >> PHX_MP1.SEG1.PAT.CMP_TH_COR_REALIZED_OFFSET
    cmp_realized = (pelvlread5 & 0x80000000) >> 31

    pmu_fv_value = (pelvlread6 & PHX_MP1.SEG1.PAT.PMU_FV_COR_VAL) >> PHX_MP1.SEG1.PAT.PMU_FV_COR_VAL_OFFSET
    #pmu_fv_realized = (pelvlread6 & PHX_MP1.SEG1.PAT.PMU_FV_COR_REALIZED) >> PHX_MP1.SEG1.PAT.PMU_FV_COR_REALIZED_OFFSET
    pmu_fv_realized = (pelvlread6 & 0x80000000) >> 31

    pmu_fi_value = (pelvlread7 & PHX_MP1.SEG1.PAT.PMU_FI_COR_VAL) >> PHX_MP1.SEG1.PAT.PMU_FI_COR_VAL_OFFSET
    #pmu_fi_realized = (pelvlread7 & PHX_MP1.SEG1.PAT.PMU_FI_COR_REALIZED) >> PHX_MP1.SEG1.PAT.PMU_FI_COR_REALIZED_OFFSET
    pmu_fi_realized = (pelvlread7 & 0x80000000) >> 31

    v_clamp_value = (pelvlread8 & PHX_MP1.SEG1.PAT.PMU_VC_COR_VAL) >> PHX_MP1.SEG1.PAT.PMU_VC_COR_VAL_OFFSET
    #v_clamp_realized = (pelvlread8 & PHX_MP1.SEG1.PAT.PMU_VC_COR_REALIZED) >> PHX_MP1.SEG1.PAT.PMU_VC_COR_REALIZED_OFFSET
    v_clamp_realized = (pelvlread8 & 0x80000000) >> 31

    i_clamp_value = (pelvlread9 & PHX_MP1.SEG1.PAT.PMU_IC_COR_VAL) >> PHX_MP1.SEG1.PAT.PMU_IC_COR_VAL_OFFSET
    #i_clamp_realized = (pelvlread9 & PHX_MP1.SEG1.PAT.PMU_IC_COR_REALIZED) >> PHX_MP1.SEG1.PAT.PMU_IC_COR_REALIZED_OFFSET
    i_clamp_realized = (pelvlread9 & 0x80000000) >> 31    
    
    i=0
    k=0
    j=0    
    for i, k  in enumerate(pindir_lst):
        if (pindir_lst[i]==0):
            pdir="IN "
            pe_level_read_mem_dict[j] = ["              ", "|",pdir,"|",hex(drh_value),drh_realized,hex(drl_value),drl_realized,hex(vterm_value),vterm_realized,hex(cmp_value),cmp_realized,hex(pmu_fv_value),pmu_fv_realized,hex(pmu_fi_value),pmu_fi_realized,hex(v_clamp_value),v_clamp_realized,hex(i_clamp_value),i_clamp_realized]
        if (pindir_lst[i]==1):
            pdir="OUT"
            pe_level_read_mem_dict[j] = ["              ", "|",pdir,"|",hex(drh_value),drh_realized,hex(drl_value),drl_realized,hex(vterm_value),vterm_realized,hex(cmp_value),cmp_realized,hex(pmu_fv_value),pmu_fv_realized,hex(pmu_fi_value),pmu_fi_realized,hex(v_clamp_value),v_clamp_realized,hex(i_clamp_value),i_clamp_realized]
        if (pindir_lst[i]==2):
            pdir="BI "
            pe_level_read_mem_dict[j] = ["              ", "|",pdir,"|",hex(drh_value),drh_realized,hex(drl_value),drl_realized,hex(vterm_value),vterm_realized,hex(cmp_value),cmp_realized,hex(pmu_fv_value),pmu_fv_realized,hex(pmu_fi_value),pmu_fi_realized,hex(v_clamp_value),v_clamp_realized,hex(i_clamp_value),i_clamp_realized]
            

        if (pindir_lst[i]==4):
            pdir="FV "
            pe_level_read_mem_dict[j] = ["              ", "|",pdir,"|",hex(drh_value),drh_realized,hex(drl_value),drl_realized,hex(vterm_value),vterm_realized,hex(cmp_value),cmp_realized,hex(pmu_fv_value),pmu_fv_realized,hex(pmu_fi_value),pmu_fi_realized,hex(v_clamp_value),v_clamp_realized,hex(i_clamp_value),i_clamp_realized]
        if (pindir_lst[i]==5):
            pdir="FI "
            pe_level_read_mem_dict[j] = ["              ", "|",pdir,"|",hex(drh_value),drh_realized,hex(drl_value),drl_realized,hex(vterm_value),vterm_realized,hex(cmp_value),cmp_realized,hex(pmu_fv_value),pmu_fv_realized,hex(pmu_fi_value),pmu_fi_realized,hex(v_clamp_value),v_clamp_realized,hex(i_clamp_value),i_clamp_realized]
    

        j=j+1
    j=0    

    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating COR Done")
    #print ("fpga_rev: ", hex(fpga_rev))


    return pe_level_read_mem_dict


# Reading data for 'CPIN Trigger Source' table
def getPErefSetupData():

    clearPeRefSetupMemDict()
    global pe_ref_setup_mem_dict
    
    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating REF")
    #print ("fpga_rev: ", hex(fpga_rev))


    time.sleep(0.000001)    
    #level_status2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS)
    #adc_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY_OFFSET
    #dac_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET
    '''
    i=1
    while (i==1):
        level_status2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS)
        dac_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET
        if (dac_busy==1):
            i=1
        else:
            i=0
    '''
    #print ("Updating REF")
    
    dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1

    watchdog=0
    watchdog_limit=10
    while (dac_busy_rd == 0x1 and watchdog < watchdog_limit):
        print("DAC is busy")
        dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1
        time.sleep(0.000001)   #1 sec delay
        watchdog = watchdog + 1     

        #print ("DAC is idle")
    



    #print ("DAC Value in PE")
    F1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_F1_LVL)
    #print ("PE_CH_F1_LVL: ", hex(F1))
    F2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_F2_LVL)
    #print ("PE_CH_F2_LVL: ", hex(F2))

    

      
    #pelvlsetup1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DUT_PIN_CFG)
    pelvlsetup2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DRH_REF)
    pelvlsetup3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DRL_REF)    
    pelvlsetup4=Mpt_Reg.read(PHX_MP1.SEG1.PAT.VTERM_REF)
    pelvlsetup5=Mpt_Reg.read(PHX_MP1.SEG1.PAT.CMP_TH_REF)
    pelvlsetup6=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_FV_REF)
    pelvlsetup7=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_FI_REF)
    pelvlsetup8=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_VC_REF)
    pelvlsetup9=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_IC_REF)
    pelvlsetup10=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL)
    pelvlsetup11=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL)    


    #pdir = (pelvlsetup1 & PHX_MP1.SEG1.PAT.DUT_PIN_CFG_DIR) >> PHX_MP1.SEG1.PAT.DUT_PIN_CFG_DIR_OFFSET
    f1 = (pelvlsetup2 & PHX_MP1.SEG1.PAT.DRH_REF_VAL) >> PHX_MP1.SEG1.PAT.DRH_REF_VAL_OFFSET
    f0 = (pelvlsetup3 & PHX_MP1.SEG1.PAT.DRL_REF_VAL) >> PHX_MP1.SEG1.PAT.DRL_REF_VAL_OFFSET
    vt = (pelvlsetup4 & PHX_MP1.SEG1.PAT.VTERM_REF_VAL) >> PHX_MP1.SEG1.PAT.VTERM_REF_VAL_OFFSET
    cv = (pelvlsetup5 & PHX_MP1.SEG1.PAT.CMP_TH_REF_VAL) >> PHX_MP1.SEG1.PAT.CMP_TH_REF_VAL_OFFSET
    fv = (pelvlsetup6 & PHX_MP1.SEG1.PAT.PMU_FV_REF_VAL) >> PHX_MP1.SEG1.PAT.PMU_FV_REF_VAL_OFFSET
    fi = (pelvlsetup7 & PHX_MP1.SEG1.PAT.PMU_FI_REF_VAL) >> PHX_MP1.SEG1.PAT.PMU_FI_REF_VAL_OFFSET    
    vclmp = (pelvlsetup8 & PHX_MP1.SEG1.PAT.PMU_VC_REF_VAL) >> PHX_MP1.SEG1.PAT.PMU_VC_REF_VAL_OFFSET
    iclmp = (pelvlsetup9 & PHX_MP1.SEG1.PAT.PMU_IC_REF_VAL) >> PHX_MP1.SEG1.PAT.PMU_IC_REF_VAL_OFFSET
    fm = (pelvlsetup10 & PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL_SEL_PMU_FV) >> PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET
    if(fm==3):
        fm='FV'
    if(fm==6):
        fm='FI'
    
    ir = (pelvlsetup11 & PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL_IM) >> PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET
    
    i=0
    k=0
    j=0
    p=0
    #print ("pin list: ",pin_lst)
    #print ("pin dir: ",pindir_lst)


    for i, k  in enumerate(pindir_lst):
        if (pindir_lst[i]==0):
            pdir="IN "
            pe_ref_setup_mem_dict[j] = ["              ", "|  ",pdir,"|",hex(f1),hex(f0),hex(vt),hex(cv),hex(fv),hex(fi),hex(vclmp),hex(iclmp),fm,hex(ir)]
            j=j+1
        
            pe_ref_setup_mem_dict[j] = ["              ", "   ","   "," ",f1_val_v,f0_val_v,vt_val_v,cv_val_v,fv_val_v,fi_v,vclmp_val_v,iclmp_v,fm,ir_val]

        if (pindir_lst[i]==1):
            pdir="OUT"
            pe_ref_setup_mem_dict[j] = ["              ", "|  ",pdir,"|",hex(f1),hex(f0),hex(vt),hex(cv),hex(fv),hex(fi),hex(vclmp),hex(iclmp),fm,hex(ir)]
            j=j+1

            pe_ref_setup_mem_dict[j] = ["              ", "|  ","    "," ",f1_val_v,f0_val_v,vt_val_v,cv_val_v,fv_val_v,fi_v,vclmp_val_v,iclmp_v,fm,ir_val]


        if (pindir_lst[i]==2):
            pdir="BI "
            pe_ref_setup_mem_dict[j] = ["              ", "|  ",pdir,"|",hex(f1),hex(f0),hex(vt),hex(cv),hex(fv),hex(fi),hex(vclmp),hex(iclmp),fm,hex(ir)]
            j=j+1

            pe_ref_setup_mem_dict[j] = ["              ", "|  ","    "," ",f1_val_v,f0_val_v,vt_val_v,cv_val_v,fv_val_v,fi_v,vclmp_val_v,iclmp_v,fm,ir_val]


        if (pindir_lst[i]==4):
            pdir="FV "
            pe_ref_setup_mem_dict[j] = ["              ", "|  ",pdir,"|",hex(f1),hex(f0),hex(vt),hex(cv),hex(fv),hex(fi),hex(vclmp),hex(iclmp),fm,hex(ir)]
            j=j+1

            pe_ref_setup_mem_dict[j] = ["              ", "|  ","    "," ",f1_val_v,f0_val_v,vt_val_v,cv_val_v,fv_val_v,fi_v,vclmp_val_v,iclmp_v,fm,ir_val]


        if (pindir_lst[i]==5):
            pdir="FI "
            pe_ref_setup_mem_dict[j] = ["              ", "|  ",pdir,"|",hex(f1),hex(f0),hex(vt),hex(cv),hex(fv),hex(fi),hex(vclmp),hex(iclmp),fm,hex(ir)]
            j=j+1
            pe_ref_setup_mem_dict[j] = ["              ", "|  ","    "," ",f1_val_v,f0_val_v,vt_val_v,cv_val_v,fv_val_v,fi_v,vclmp_val_v,iclmp_v,fm,ir_val]

            

        j=j+1
    j=0    
    #pe_ref_setup_mem_dict[0] = ["              ", "|  ",pdir,"|",f1,f0,vt,cv,fv,fi,vclmp,iclmp,fm,ir]
    #pe_ref_setup_mem_dict[1] = ["              ", "|  ",pdir,"|","-","-","-","-","-","-","-","-","-","-"]
    #pe_ref_setup_mem_dict[2] = ["              ", "|  " pdir,"|","-","-","-","-","-","-","-","-","-","-"]
    #pe_ref_setup_mem_dict[3] = ["              ", "|  ",pdir,"|","-","-","-","-","-","-","-","-","-","-"]
    #pe_ref_setup_mem_dict[4] = ["              ", "|  ",p.LVL_STATUSdir,"|","-","-","-","-","-","-","-","-","-","-"]
    #pe_ref_setup_mem_dict[5] = ["              ", "|  ",pdir,"|","-","-","-","-","-","-","-","-","-","-"]
    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating REF Done")
    #print ("fpga_rev: ", hex(fpga_rev))



    return pe_ref_setup_mem_dict

def hexTovolt(val, lsb):
    msb = val >> 15
    if(msb == 1):
        val=flip_bits(val, (0,16))
        val = val +1
        val = val * lsb
        val = -val
    else:    
        val = val * lsb
        
    return val
    

# Reading data for 'CPIN Trigger Mask/Match' table
def getAdcMeasureData():

    clearAdcMeasureMemDict()
    global adc_measure_mem_dict

    global adc_ch

    print("adc-ch: ",adc_ch)
    
    adc_measure_mem_dict[0]  = [samp_num," ",hex(adc_val)," ", " "," For CH: 0 "," ", " "]
    adc_measure_mem_dict[1]  = ["      "," ","Lvl (V)   "," ", "Mean", "MIN", "MAX", "SD"] 
    #adc_measure_mem_dict[adc_ch+2]  = ["      "," ",lvl         ," ", adc_mean, adc_min, adc_max, adc_stand_devi]
    #adc_measure_mem_dict[2]  = ["      "," ",lvl         ," ", adc_mean, adc_min, adc_max, adc_stand_devi]
    #adc_ch = adc_ch + 1

    return adc_measure_mem_dict

def getSelectSignalsData():

    clearSelectSignalsMemDict()
    global select_signals_mem_dict

    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating Pin Select")
    #print ("fpga_rev: ", hex(fpga_rev))

    
    #pin=((Mpt_Reg.read(PHX_MP1.SEG1.PAT.DCM_MAP)) & PHX_MP1.SEG1.PAT.DCM_MAP_SEL ) >> PHX_MP1.SEG1.PAT.DCM_MAP_SEL_OFFSET
    
    select_signals_mem_dict[0]  = ["Pin Channel "," ",pin_lst]

    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating Pin select Done")
    #print ("fpga_rev: ", hex(fpga_rev))


    return select_signals_mem_dict

def getLevelStatusData():

    clearLevelStatusMemDict()
    global level_status_mem_dict

    
    fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)

    #print ("Updating Status")
    #print ("fpga_rev: ", hex(fpga_rev))

    level_status1=Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)
    level_status2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS)

    fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)
    #print ("Fpga_rev after reading LVL_STATUS: ", hex(fpga_rev))

    #fpga_rev = (level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET

    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)
    #print ("Fpga_rev: ", hex(fpga_rev))

    pe_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_PE_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_PE_BUSY_OFFSET

    #print ("pe_busy: ", hex(pe_busy))
    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)
    #print ("fpga_rev: ", hex(fpga_rev))

    adc_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY_OFFSET

    #print ("adc_busy: ", hex(adc_busy))
    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)
    #print ("fpga_rev: ", hex(fpga_rev))

    dac_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET

    #print ("dac_busy: ", hex(dac_busy))
    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)
    #print ("fpga_rev: ", hex(fpga_rev))


    level_status_mem_dict[0]  = ["FPGA Rev ID       "," ",hex(fpga_rev)]
    level_status_mem_dict[1]  = ["PE Serial IF Busy "," ",pe_busy]
    level_status_mem_dict[2]  = ["ADC Measure Busy  "," ",adc_busy]
    level_status_mem_dict[3]  = ["DAC Update Busy   "," ",dac_busy]

    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating Status Done")
    #print ("fpga_rev: ", hex(fpga_rev))


    return level_status_mem_dict


def getCalCoefficientsData():

    clearCalCoefficientsMemDict()
    global cal_coefficients_mem_dict 
    
    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating CAL")
    #print ("fpga_rev: ", hex(fpga_rev))

    time.sleep(0.0000015) #15us delay
    #level_status2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS)
    #adc_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY_OFFSET
    #dac_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET
    '''
    i=1
    while (i==1):
        level_status2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS)
        dac_busy = (level_status2 &  PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET
        if (dac_busy==1):
            i=1
        else:
            i=0
    
    '''    
    #print ("Updating CAL")

    dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1
    
    watchdog=0
    watchdog_limit=10
    while (dac_busy_rd == 0x1 and watchdog < watchdog_limit):
        print("DAC is busy")
        dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1
        time.sleep(0.000001)   #1 usec delay
        watchdog = watchdog + 1     

    #print ("DAC is idle")
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1'])   #Setting the Pointer
    f1_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRH
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1']+1)   #Setting the Pointer
    f1_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRH
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1']+2)   #Setting the Pointer
    f1_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRH
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1']+3)   #Setting the Pointer
    f1_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRH

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0'])   #Setting the Pointer
    f0_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRL
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0']+1)   #Setting the Pointer
    f0_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRL
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0']+2)   #Setting the Pointer
    f0_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRL
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0']+3)   #Setting the Pointer
    f0_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-DRL

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt'])   #Setting the Pointer
    vt_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-Vterm
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt']+1)   #Setting the Pointer
    vt_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-Vterm
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt']+2)   #Setting the Pointer
    vt_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-Vterm
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt']+3)   #Setting the Pointer
    vt_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-Vterm

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv'])   #Setting the Pointer
    cv_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-CMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv']+1)   #Setting the Pointer
    cv_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-CMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv']+2)   #Setting the Pointer
    cv_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-CMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv']+3)   #Setting the Pointer
    cv_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_CAL)    #Reading from the memory-CMP

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv'])   #Setting the Pointer
    fv_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-PMU Force Voltage
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv']+1)   #Setting the Pointer
    fv_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-PMU Force Voltage
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv']+2)   #Setting the Pointer
    fv_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-PMU Force Voltage
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv']+3)   #Setting the Pointer
    fv_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-PMU Force Voltage

    #======FI IR0 Src & Sink===================================================================
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src'])   #Setting the Pointer
    fir0src_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src']+1)   #Setting the Pointer
    fir0src_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src']+2)   #Setting the Pointer
    fir0src_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src']+3)   #Setting the Pointer
    fir0src_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink'])   #Setting the Pointer
    fir0sink_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink']+1)   #Setting the Pointer
    fir0sink_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink']+2)   #Setting the Pointer
    fir0sink_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink']+3)   #Setting the Pointer
    fir0sink_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    #======FI IR1 Src & Sink===================================================================
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src'])   #Setting the Pointer
    fir1src_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src']+1)   #Setting the Pointer
    fir1src_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src']+2)   #Setting the Pointer
    fir1src_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src']+3)   #Setting the Pointer
    fir1src_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink'])   #Setting the Pointer
    fir1sink_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink']+1)   #Setting the Pointer
    fir1sink_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink']+2)   #Setting the Pointer
    fir1sink_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink']+3)   #Setting the Pointer
    fir1sink_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1


    #======FI IR2 Src & Sink===================================================================
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src'])   #Setting the Pointer
    fir2src_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src']+1)   #Setting the Pointer
    fir2src_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src']+2)   #Setting the Pointer
    fir2src_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src']+3)   #Setting the Pointer
    fir2src_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink'])   #Setting the Pointer
    fir2sink_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink']+1)   #Setting the Pointer
    fir2sink_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink']+2)   #Setting the Pointer
    fir2sink_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink']+3)   #Setting the Pointer
    fir2sink_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    #======FI IR3 Src & Sink===================================================================
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src'])   #Setting the Pointer
    fir3src_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src']+1)   #Setting the Pointer
    fir3src_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src']+2)   #Setting the Pointer
    fir3src_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src']+3)   #Setting the Pointer
    fir3src_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink'])   #Setting the Pointer
    fir3sink_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink']+1)   #Setting the Pointer
    fir3sink_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink']+2)   #Setting the Pointer
    fir3sink_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink']+3)   #Setting the Pointer
    fir3sink_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    #======FI IR4 Src & Sink===================================================================
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src'])   #Setting the Pointer
    fir4src_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src']+1)   #Setting the Pointer
    fir4src_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src']+2)   #Setting the Pointer
    fir4src_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src']+3)   #Setting the Pointer
    fir4src_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink'])   #Setting the Pointer
    fir4sink_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink']+1)   #Setting the Pointer
    fir4sink_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink']+2)   #Setting the Pointer
    fir4sink_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink']+3)   #Setting the Pointer
    fir4sink_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-FI IR1


    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp'])   #Setting the Pointer
    vclmp_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-VCLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp']+1)   #Setting the Pointer
    vclmp_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-VCLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp']+2)   #Setting the Pointer
    vclmp_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-VCLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp']+3)   #Setting the Pointer
    vclmp_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-VCLMP
    
    #======ICLMAP=============================================================================
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0'])   #Setting the Pointer
    iclmp0_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0']+1)   #Setting the Pointer
    iclmp0_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0']+2)   #Setting the Pointer
    iclmp0_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0']+3)   #Setting the Pointer
    iclmp0_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1'])   #Setting the Pointer
    iclmp1_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1']+1)   #Setting the Pointer
    iclmp1_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1']+2)   #Setting the Pointer
    iclmp1_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1']+3)   #Setting the Pointer
    iclmp1_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2'])   #Setting the Pointer
    iclmp2_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2']+1)   #Setting the Pointer
    iclmp2_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2']+2)   #Setting the Pointer
    iclmp2_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2']+3)   #Setting the Pointer
    iclmp2_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP    

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3'])   #Setting the Pointer
    iclmp3_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3']+1)   #Setting the Pointer
    iclmp3_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3']+2)   #Setting the Pointer
    iclmp3_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3']+3)   #Setting the Pointer
    iclmp3_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP    

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4'])   #Setting the Pointer
    iclmp4_c0=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4']+1)   #Setting the Pointer
    iclmp4_c1=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4']+2)   #Setting the Pointer
    iclmp4_c2=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4']+3)   #Setting the Pointer
    iclmp4_c3=Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_CAL)    #Reading from the memory-ICLMP
    


    
    cal_coefficients_mem_dict[0]  = ["CF1      |",hex(f1_c3),hex(f1_c2),hex(f1_c1),hex(f1_c0)]
    cal_coefficients_mem_dict[1]  = ["CF0      |",hex(f0_c3),hex(f0_c2),hex(f0_c1),hex(f0_c0)]
    cal_coefficients_mem_dict[2]  = ["CVT      |",hex(vt_c3),hex(vt_c2),hex(vt_c1),hex(vt_c0)]
    cal_coefficients_mem_dict[3]  = ["CCV      |",hex(cv_c3),hex(cv_c2),hex(cv_c1),hex(cv_c0)]
    cal_coefficients_mem_dict[4]  = ["CFV      |",hex(fv_c3),hex(fv_c2),hex(fv_c1),hex(fv_c0)]

    cal_coefficients_mem_dict[5]  = ["CFIR0src |",hex(fir0src_c3),hex(fir0src_c2),hex(fir0src_c1),hex(fir0src_c0)]
    cal_coefficients_mem_dict[6]  = ["CFIR0sink|",hex(fir0sink_c3),hex(fir0sink_c2),hex(fir0sink_c1),hex(fir0sink_c0)]
    cal_coefficients_mem_dict[7]  = ["CFIR1src |",hex(fir1src_c3),hex(fir1src_c2),hex(fir1src_c1),hex(fir1src_c0)]
    cal_coefficients_mem_dict[8]  = ["CFIR1sink|",hex(fir1sink_c3),hex(fir1sink_c2),hex(fir1sink_c1),hex(fir1sink_c0)]
    cal_coefficients_mem_dict[9]  = ["CFIR2src |",hex(fir2src_c3),hex(fir2src_c2),hex(fir2src_c1),hex(fir2src_c0)]
    cal_coefficients_mem_dict[10] = ["CFIR2sink|",hex(fir2sink_c3),hex(fir2sink_c2),hex(fir2sink_c1),hex(fir2sink_c0)]
    cal_coefficients_mem_dict[11] = ["CFIR3src |",hex(fir3src_c3),hex(fir3src_c2),hex(fir3src_c1),hex(fir3src_c0)]
    cal_coefficients_mem_dict[12] = ["CFIR3sink|",hex(fir3sink_c3),hex(fir3sink_c2),hex(fir3sink_c1),hex(fir3sink_c0)]
    cal_coefficients_mem_dict[13] = ["CFIR4src |",hex(fir4src_c3),hex(fir4src_c2),hex(fir4src_c1),hex(fir4src_c0)]
    cal_coefficients_mem_dict[14] = ["CFIR4sink|",hex(fir4sink_c3),hex(fir4sink_c2),hex(fir4sink_c1),hex(fir4sink_c0)]

    cal_coefficients_mem_dict[15] = ["CVCLMP   |",hex(vclmp_c3),hex(vclmp_c2),hex(vclmp_c1),hex(vclmp_c0)]
    cal_coefficients_mem_dict[16] = ["CICLMP0  |",hex(iclmp0_c3),hex(iclmp0_c2),hex(iclmp0_c1),hex(iclmp0_c0)]
    cal_coefficients_mem_dict[17] = ["CICLMP1  |",hex(iclmp1_c3),hex(iclmp1_c2),hex(iclmp1_c1),hex(iclmp1_c0)]
    cal_coefficients_mem_dict[18] = ["CICLMP2  |",hex(iclmp2_c3),hex(iclmp2_c2),hex(iclmp2_c1),hex(iclmp2_c0)]
    cal_coefficients_mem_dict[19] = ["CICLMP3  |",hex(iclmp3_c3),hex(iclmp3_c2),hex(iclmp3_c1),hex(iclmp3_c0)]
    cal_coefficients_mem_dict[20] = ["CICLMP4  |",hex(iclmp4_c3),hex(iclmp4_c2),hex(iclmp4_c1),hex(iclmp4_c0)]
    
    fpga_rev =Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)# (level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating CAL Done")
    #print ("fpga_rev: ", hex(fpga_rev))



    return cal_coefficients_mem_dict

'''
def floatTobin(arg):

    

    #print ("agr: ",arg)
    if (arg  < 0):
        sign=str(bin(1))
        arg=abs(arg)
        print ("sign: ", sign)
    
    else:
        sign=str(bin(0))
        #print ("sign: ", sign)
    
    if arg>=1:
        k= int(math.log(arg ,2))
    else:
        k=-1
    h=k+1
    i=math.pow(2,k)
    st=""
    while arg>0 or i >=1:
        if arg <1:
            if len(st[h:])>=10:
                break
        if arg >=i:
            st +="1"
            arg -=i
        else:
            st+="0"
        i /=2
    #st=st[:h] + "."+st[h:]

    #-------------------------

    m=0
    for j in st:
        if (st[m] == '1'):
            #print ("st[m]: ",st[m])
            m=m+1
            st=st[:m] + "." + st[m:]
            break

        else:
            #print ("else")
            m = m+1

    #normalize = st * (2** j)
    #print (st)
    var = st.split('.')
    mantissa = var[1]
    exponent = str(bin(m+127)[2:])
    #print ("m: ", m)
    
    st = sign + exponent + str(mantissa)


    #print ("float to bin: ", st)
    
    return st

def floatTobin(arg):

    arg=str(arg)
    
    if (arg[0] == '-'):
        sign=1
    else:
        sign=0

    arg=arg.remove('-')
    arg = arg.split('.')
    
    integral = bin(arg[0])
    
    fraction = arg[1]
    
    fraction = '0.' + fraction
    fraction = int(fraction)

    fractionbin= []
    
    temp=fraction
    temp =temp.split('.')    

    while temp !=0:
        fraction = fraction *2
        fraction =fraction.split('.')
        fractionbin.append(fraction[0])
        fraction = '0.' + int(fraction)
        fraction = int(fraction)
        temp=fraction
        temp =int(temp)

    fraction =fraction.split('.')
    arg = integral +  fraction[1]
    
    normalize = arg * (2** 0)
    
    i=0
    for i in arg:
        if arg[1] == '1'
            arg.append('.')
            break

        else
            i++

    normalize = arg * (2** i)

    mantissa = arg.split('.')
    mantissa = mantissa[1]
    exponent = bin(i + 127)
    
    result = sign + exponent + mantissa    

    return result
'''
#this function flips all the bits between given range
def flip_bits(i, range):
    
    bits_len =range[1] - range[0]

    return i ^ ((2**bits_len-1) << (range[0]))

#converting DC volt to hex, so that it matches the expected DAC value PE.
def DCvolt_to_hex(val,lsb):
    
    if (lsb==0):        
        val=val/0.0001831   # val/Lsb
        val=int(round(val))
    else:
    
        #print ("In DC to Hex func")
        val=val/lsb   # val/Lsb
        #print"val/lsb: ", val
        #val=int(round(val))
        val=int(val)
        #print ("int(val): ", val)
  
    
    if(val < 0):                 #checking for negative number
        val=abs(val)           #removing negative sign
        val=flip_bits(val, (0,16))   #fliping bits --> 1's compliment
        val=val+1                    #adding 1 to fliped bits-->2's compliment
    else:
        val=abs(val)              #if positive then do nothing
        #print ("abs(val): ", val)

    return val
        
        


#Writing to Register======================================================================
#===========================Select Signals===============================================

def setpin(pin_val):
    #if(not checkSlot()):
    #return False

    global pin_lst
    global pindir_lst
    k=0
    pin_lst=[]
    pindir_lst =[]

    
    print("pin_val: ", pin_val)    

    
    for k, j in enumerate(pin_val):                      
        #for rsrcs in range(0, len(segIdRsrc)):
        #    Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', rsrcs)
        #    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DCM_MAP_P, pin_val[k] | PHX_MP1.SEG1.PAT.DCM_MAP_P_BITN_WE,)        
        #    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DCM_MAP_EN,1)
        pin_lst.append(pin_val[k])
        Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', pin_val[k])
        dutpin_dir=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DUT_PIN_CFG) & 0x3
        pindir_lst.append(dutpin_dir)

    #print ("pin_lst", pin_lst)

    #assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)
    
    selectRsrcGroup()
    clearAll()
    refresh()
    #getSelectSignalsData()
    return True

def setpin_gui():    
    pin  = pin_gui.pinvalue()
    pindir = pin_gui.pindirvalue()

    global pin_lst        
    global pindir_lst    
    i=0
    pin_lst=[]
    pindir_lst=[]    
    k=0

    #print ("pin: ", pin)
    #print ("pdir: ", pindir)
    for k, j in enumerate(pin): 
        if (pin[i]==1):
            pin_lst.append(i)
            if(pindir[i]==1):
                pindir_lst.append(0)   #in
            if(pindir[i]==2):
                pindir_lst.append(1)   #out 
            if(pindir[i]==3):
                pindir_lst.append(2)   #bdir
            if(pindir[i]==4):
                pindir_lst.append(4)   #FV
            if(pindir[i]==5): 
                pindir_lst.append(5)   #FI
            #else:
                #dutpin_dir=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DUT_PIN_CFG) & 0x3
                #pindir_lst.append(dutpin_dir)
            
            #for rsrcs in range(0, len(segIdRsrc)):
            Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', i)
            #Mpt_Reg.write(PHX_MP1.SEG1.PAT.DCM_MAP_P,i | PHX_MP1.SEG1.PAT.DCM_MAP_P_BITN_WE,)        
            #Mpt_Reg.write(PHX_MP1.SEG1.PAT.DCM_MAP_EN,1)    
            if(pindir[i]==1):
                Mpt_Reg.write(PHX_MP1.SEG1.PAT.DUT_PIN_CFG,0x0)
            elif(pindir[i]==2):
                            Mpt_Reg.write(PHX_MP1.SEG1.PAT.DUT_PIN_CFG,0x1)
            elif(pindir[i]==3):
                            Mpt_Reg.write(PHX_MP1.SEG1.PAT.DUT_PIN_CFG,0x2)
            elif(pindir[i]==4):
                            Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG,0x2)
            elif(pindir[i]==5):
                            Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG,0x3)
            else:
                dutpin_dir=Mpt_Reg.read(PHX_MP1.SEG1.PAT.DUT_PIN_CFG) & 0x3
                pindir_lst.append(dutpin_dir)


                                
        i=i+1    

        
    #assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)
    selectRsrcGroup()
    clearAll()
    refresh()
    #getSelectSignalsData()
    #getPErefSetupData()
    return True





#===============================PE Ref Levels Setup==========================================
def setpdir(pdir_val):
    
    
    i =0
    for k, j in enumerate(pin_lst): 
        Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', i)
        if(pdir_val[i]=='in'):
            Mpt_Reg.write(PHX_MP1.SEG1.PAT.DUT_PIN_CFG,0x0)
        if(pdir_val[i]=='out'):
            Mpt_Reg.write(PHX_MP1.SEG1.PAT.DUT_PIN_CFG,0x1)
        if(pdir_val[i]=='bidir'):
            Mpt_Reg.write(PHX_MP1.SEG1.PAT.DUT_PIN_CFG,0x2)
        if(pdir_val[i]=='fv'):
            Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG,0x2)
        if(pdir_val[i]=='fi'):
            Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG,0x3)    
        i=i+1    



    '''    
    global pindir_lst
    
    pindir_lst =[]
    for k, j in enumerate(pdir_val):
        if (pdir_val[k]=="in"):
            pdir =0
            pindir_lst.append(1)
        if (pdir_val[k]=="out"):
            pdir = 1
            pindir_lst.append(2)
        if (pdir_val[k]=="bidir"):
            pdir = 2 
            pindir_lst.append(3)

        for rsrcs in range(0, len(segIdRsrc)):
            Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', rsrcs)
            Mpt_Reg.write(PHX_MP1.SEG1.PAT.DUT_PIN_CFG, pdir)
        
    assignRes(instrument_name, slot_name, slot_num, 'Seg1', 0)
    
    clearAll()
    refresh()
    #getPErefSetupData()
    '''
    return True

def setf1(f1_val):

    global f1_val_v
    f1_val_v = f1_val

    f1_val = DCvolt_to_hex(f1_val,0)
    
        
    #f1_val=int(f1_val,0)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DRH_REF, f1_val)

    
    getPErefSetupData()
    return True

def setf0(f0_val):

    global f0_val_v
    f0_val_v =f0_val     

    f0_val = DCvolt_to_hex(f0_val,0)

    #f0_val=int(f0_val,0)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.DRL_REF, f0_val)


    getPErefSetupData()
    return True

def setvt(vt_val):
    
    global vt_val_v
    vt_val_v=vt_val


    vt_val = DCvolt_to_hex(vt_val,0)

    #vt_val=int(vt_val,0)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.VTERM_REF, vt_val)

    getPErefSetupData()
    return True

def setcv(cv_val):

    global cv_val_v
    cv_val_v = cv_val
    
    cv_val = DCvolt_to_hex(cv_val,0)

    #cv_val=int(cv_val,0)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.CMP_TH_REF, cv_val)


    getPErefSetupData()
    return True

def setfv(fv_val):

    global fv_val_v
    fv_val_v=fv_val

    fv_val = DCvolt_to_hex(fv_val,0)

    #fv_val=int(fv_val,0)
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG, 0xE)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_FV_REF, fv_val)


    getPErefSetupData()
    return True

def setfi(val, rawval):

    global fi_v
    fi_v = val


    lsb1= 0.000000000125
    lsb2= 0.00000000125
    lsb3=0.0000000125
    lsb4=0.000000125
    lsb5=0.00000125

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG, 0xB)

    unit=rawval[1]

    if(unit == 'ua'):
        if(val >=-4.096 and val <= 4.096):
            val= val * (1.00/1000000)     #value in amps
            val=DCvolt_to_hex(val,lsb1)

        if(val >=-40.96 and val <= 40.96):
            val= val * (1.00/1000000)     #value in amps
            val=DCvolt_to_hex(val,lsb2)

        if(val >=-409.6 and val <= 409.6):
            val= val * (1.00/1000000)     #value in amps
            val=DCvolt_to_hex(val,lsb3)
    elif(unit=='ma'):        
        if(val >=-4.096 and val <= 4.096):
            val= val * 0.001     #value in amps
            val=DCvolt_to_hex(val,lsb4)

        if(val >=-40.96 and val <= 40.96):
            val= val * 0.001     #value in amps
            val=DCvolt_to_hex(val,lsb5)
    else:
        val =int(val)
        print("Incorrect value. Look for Help option in panel")


    
    #val=int(val)    

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_FI_REF, val)


    getPErefSetupData()
    return True

def setvclmp(vclmp_val):

    global vclmp_val_v
    vclmp_val_v = vclmp_val
    
    lsb=10e-3
    vclmp_val = DCvolt_to_hex(vclmp_val,lsb)

    #vclmp_val=int(vclmp_val,0)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG, 0xB)

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_VC_REF, vclmp_val)


    getPErefSetupData()
    return True

def seticlmp(val, rawval):

    global iclmp_v 
    iclmp_v = val


    lsb1=0.000000016
    lsb2=0.00000016
    lsb3=0.0000016
    lsb4=0.000016
    lsb5=0.00016
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CFG, 0xE)

    unit =rawval[1]
    #val= int(iclmp_val[0])
    
    if(unit == 'ua'):
        if(val <= 4.096):
            val= val * (1.00/1000000)     #value in amps
            val=DCvolt_to_hex(val,lsb1)

        if(val > 4.096 and val <=40.96):
            val= val * (1.00/1000000)     #value in amps
            val=DCvolt_to_hex(val,lsb2)

        if(val > 40.96 and val <= 409.6):
            val= val * (1.00/1000000)     #value in amps
            val=DCvolt_to_hex(val,lsb3)

    if(unit== 'ma'):        
        if(val <= 4.096):
            val= val * 0.001     #value in amps
            val=DCvolt_to_hex(val,lsb4)

        if(val > 4.096 and val <= 40.96):
            val= val * 0.001     #value in amps
            val=DCvolt_to_hex(val,lsb5)
    
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_IC_REF, val)


    getPErefSetupData()
    return True

def setfm(fm_val):
    
    if(fm_val == "pfi"):
        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL) & ~0x3
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL, (((6 << PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET) & 0x3 ) | reg_rd))

        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL) & ~0x8
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL, (((1 << PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL_CON_PMU_FS_OFFSET) & 0x8 ) | reg_rd))


    if(fm_val == "pfv"):
        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL) & ~0x3
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL, (((3 << PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET) & 0x3 ) | reg_rd))

        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL) & ~0x8
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL, (((1 << PHX_MP1.SEG1.PAT.PE_CH_PMU_CTL_CON_PMU_FS_OFFSET) & 0x8 ) | reg_rd))    


    getPErefSetupData()
    return True

def setir(ir_val):

    if(ir_val == "ir0"):
        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL) & ~0xF800
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL, (((0x1 << PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET) & 0xF800 ) | reg_rd))


    if(ir_val == "ir1"):
        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL) & ~0xF800
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL, (((0x2 << PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET) & 0xF800 ) | reg_rd))


    if(ir_val == "ir2"):
        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL) & ~0xF800
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL, (((0x4 << PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET) & 0xF800 ) | reg_rd))


    if(ir_val == "ir3"):
        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL) & ~0xF800
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL, (((0x8 << PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET) & 0xF800 ) | reg_rd))



    if(ir_val == "ir4"):
        reg_rd = Mpt_Reg.read (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL) & ~0xF800
        Mpt_Reg.write (PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL, (((0x16 << PHX_MP1.SEG1.PAT.PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET) & 0xF800 ) | reg_rd))



    getPErefSetupData()
    return True


#==========ADC Measure====================================================================
def setadc(samp_val): #modified to pring adc_cal in place of ADC meas read (DCV people wanted it)
    global samp_num
    global adc_val
    samp_num = samp_val
    clearAdcMeasureMemDict()
    global adc_ch
    adc_ch=0
    global adc_measure_mem_dict

    adc_measure_mem_dict[0]  = [samp_num," ","  "," ", " ","             "," ", " "]
    adc_measure_mem_dict[1]  = ["CH:     "," ","CAL P"," ", "CAL Read", " ", " ", " "]        


    while(adc_ch < 84):
        Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', adc_ch)
        selectRsrcGroup()
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.ADC_CAL_P, adc_ch)
        cal_p_read=Mpt_Reg.read(PHX_MP1.SEG1.PAT.ADC_CAL_P) 
        cal_read=Mpt_Reg.read(PHX_MP1.SEG1.PAT.ADC_CAL)


        adc_measure_mem_dict[adc_ch+2]  = [adc_ch   ," ",cal_p_read ," ", cal_read, "", "", ""]
        adc_ch = adc_ch+1
        
    return adc_measure_mem_dict

        

'''
def setadc(samp_val):

    global samp_num
    global adc_val
    samp_num = samp_val
    clearAdcMeasureMemDict()
    global adc_ch
    adc_ch=0
    global adc_measure_mem_dict

    adc_measure_mem_dict[0]  = [samp_num," ","  "," ", " ","             "," ", " "]
    adc_measure_mem_dict[1]  = ["CH:     "," ","Lvl (V)   "," ", "Mean", "MIN", "MAX", "SD"]

    #global samp_num
    #print ("samp_val: ", samp_val)
    #samp_num = samp_val
    #setpin_gui()    
    global lvl
    #global samp_val
    global adc_mean, adc_min, adc_max, adc_stand_devi
    #selectRsrcGroup()
    #Connect PE Monitor output to ADC

    Mpt_Reg.write(ADC_CAL_P, 0x0)
    while(adc_ch < 84):
        Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', adc_ch)
        selectRsrcGroup()
        
        




        Mpt_Reg.write(PHX_MP1.SEG1.PAT.CAL_SWITCH_CTL, PHX_MP1.SEG1.PAT.CAL_SWITCH_CTL_CCAL_WE | (0x0 << PHX_MP1.SEG1.PAT.CAL_SWITCH_CTL_CCAL_OFFSET))
    
        # set measure samples = samp_val
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_ADC_CSR, PHX_MP1.SEG1.PAT.PMU_ADC_CSR_SMPL_WE | (samp_val << PHX_MP1.SEG1.PAT.PMU_ADC_CSR_SMPL_OFFSET))
    
        # reset the measure register
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_ADC, PHX_MP1.SEG1.PAT.PMU_ADC_TRIGGERED | PHX_MP1.SEG1.PAT.PMU_ADC_ADC_READ_WE)


        # Start the measurement.
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_ADC_CSR, PHX_MP1.SEG1.PAT.PMU_ADC_CSR_GO)

        # wait for the busy to clear and read the averaged result.
        watchdog_limit=40
        watchdog = 0 

        adc_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY_OFFSET) & 0x1
        while (adc_busy_rd == 0x1 and watchdog < watchdog_limit):
            adc_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_ADC_BUSY_OFFSET) &  0x1
            time.sleep(1)   #1 sec delay
            watchdog = watchdog +1
            if(watchdog == watchdog_limit):
                print ("Watchdog Limit reached!")

        adc_val  = Mpt_Reg.read(PHX_MP1.SEG1.PAT.PMU_ADC) & 0xFFFF
    
        lvl = genLvl(adc_val)
        #lvl = adc_val & 0xFFFF
        #FS=6.0
        #Vmid =1.5
        #Vmin=Vmid - (FS/2)
        #lvl = adc_val*FS/6335 + Vmin  #in Volt
        

        Mpt_Reg.write(PHX_MP1.SEG1.PAT.ADC_MEAS_P, 0x0)
        count = 0
        adc_arr=[]



        #-For adc_ch--------------------------------------------------<
        Mpt_Reg = assignRes(instrument_name, slot_name, slot_num, 'Seg1', adc_ch)
        #print"Channel: %d, Daig source: %s: "pin_lts, an_diag_src_dict[an_diag_src]
        while (count < samp_val):
            adc_rd = Mpt_Reg.read(PHX_MP1.SEG1.PAT.ADC_MEAS)  
            adc_arr.append(adc_rd)
            #print"PMU_ADC readback(RAW): 0x%x, Lvl (V): %f", adc_rd, genLvl(adc_rd))          
            count = count + 1

        adc_mean = sum(adc_arr) * 1.0 / len(adc_arr)      #mean
        adc_varience = map(lambda x: (x - adc_mean)**2, adc_arr) #varience
        adc_varience_mean= sum(adc_varience) * 1.0 / len(adc_varience)  #average of varience
        adc_stand_devi= math.sqrt(adc_varience_mean)               #standard devication
        adc_min = min(adc_arr)
        adc_max = max(adc_arr)


        adc_measure_mem_dict[adc_ch+2]  = [adc_ch   ," ",lvl         ," ", adc_mean, adc_min, adc_max, adc_stand_devi]
        adc_ch = adc_ch+1

    return adc_measure_mem_dict
    #getAdcMeasureData()

    #selectRsrcGroup()
    #getAdcMeasureData()
    #return True
'''
def genLvl(lvl): 
    lvl = lvl & 0xFFFF
    FS = 6.0
    Vmid = 1.5
    Vmin = Vmid - (FS/2)
    lvl = lvl*FS/65535 + Vmin

    return lvl



#=========Cal Coefficients====================================================================
'''
def default_c1():

    #fpga_rev =Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)# (level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating CAL C1 ")
    #print ("fpga_rev: ", hex(fpga_rev))



    #Mpt_Reg.write(PHX_MP1.SEG1.CPIN.SBUS_CTL,    0x80000000)
    
    print ("Default C1 values")
    #i = 0
    #while(i < 5):
        #lvl_rd = Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS)
        #i = i + 1
        #print ("lvl_rd: ", hex(lvl_rd))

    dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1
    #print ("dac_busy_rd", dac_busy_rd)
    watchdog=0
    watchdog_limit=10
    while (dac_busy_rd == 0x1 and watchdog < watchdog_limit):
        print ("DAC is busy")
        dac_busy_rd = (Mpt_Reg.read(PHX_MP1.SEG1.PAT.LVL_STATUS) >> PHX_MP1.SEG1.PAT.LVL_STATUS_DAC_BUSY_OFFSET) & 0x1
        time.sleep(0.000001)   #1 usec delay
        watchdog = watchdog + 1 
        #print ("dac_busy_rd", dac_busy_rd)
    
    
    #Mpt_Reg.write(PHX_MP1.SEG1.CPIN.SBUS_CTL,    0x80000000)
    #time.sleep(0.001)
    #sbus= Mpt_Reg.read(PHX_MP1.SEG1.CPIN.SBUS_CTL)
    #print ("SBUS_CTL: ",sbus)
    #print ("DAC is idle")
    

    c1_Val=0x8000 #0x1
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, 0x1)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_Val)  #Writing to the memory-DRH
          
       
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, 0x5)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_Val)  #Writing to the memory-DRL
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, 0x9)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_Val)  #Writing to the memory-Vterm    

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, 0xD)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_Val)  #Writing to the memory-CMP    
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x1)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-PMU Force Voltage
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x5)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR1
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x9)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR2
            
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0xD)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR3
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x11)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR4
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x15)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR5
        
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x19)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-V Clamp

    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x1D)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR1
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x25)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR2
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x25)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR3
    
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x29)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR4
            
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, 0x2D)      #Setting the Pointer
    Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR5
    
    #fpga_rev = Mpt_Reg.read(PHX_MP1.SEG1.CPIN.FPGA_REV)#(level_status1 &  PHX_MP1.SEG1.CPIN.FPGA_REV_REV) >> PHX_MP1.SEG1.CPIN.FPGA_REV_REV_OFFSET
    #print ("Updating CAL C1 Done ")
    #print ("fpga_rev: ", hex(fpga_rev))

    getCalCoefficientsData()
    return True
'''


def setc0(c0_val):

    c0_Val=c0_val[1]
    #print ("c0_Val: ", c0_Val)
    c0_Val=int(c0_Val)
    #print ("c0_Val(int): ", c0_Val)

    #lsb = 0.0001831    #lsb in Volt
    #c0_Val=DCvolt_to_hex(c0_Val,lsb)
    

    #global c0_addr{}
    #global c0_lvl_adr{}

    #c0_pmu_adr= {'fv': 0, 'fir0src': 4, 'fir0sink':8, 'fir1src': 12, 'fir1sink':16, 'fir2src': 20, 'fir2sink':24, 'fir3src': 28, 'fir3sink':32, 'fir4src': 36, 'fir4sink':40, 'vclamp':44, 'iclampir0':48, 'iclampir1':52, 'iclampir2':56, 'iclampir3':60, 'iclampir4':64}

    #c0_lvl_adr= {'f1': 0, 'f0':4, 'vt':8, 'cv':12} 

    
    if(c0_val[0]=='cf1'):
        #lsb = 0.0001831    #lsb in Volt
        #c0_Val=DCvolt_to_hex(c0_Val,lsb)
        #print ("c0_Val: ", c0_Val)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c0_Val)  #Writing to the memory-DRH        
    if(c0_val[0]=='cf0'):
        #lsb = 0.0001831    #lsb in Volt
        #c0_Val=DCvolt_to_hex(c0_Val,lsb)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c0_Val)  #Writing to the memory-DRL        
    if(c0_val[0]=='cvt'):
        #lsb = 0.0001831    #lsb in Volt
        #c0_Val=DCvolt_to_hex(c0_Val,lsb)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c0_Val)  #Writing to the memory-Vterm    
    if(c0_val[0]=='ccv'):
        #lsb = 0.0001831    #lsb in Volt
        #c0_Val=DCvolt_to_hex(c0_Val,lsb)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c0_Val)  #Writing to the memory-CMP
    
    if(c0_val[0]=='cfv'):
        #lsb = 0.0001831    #lsb in Volt
        #c0_Val=DCvolt_to_hex(c0_Val,lsb)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-PMU Force Voltage
    
    lsb0= 0.000000000125
    lsb1= 0.00000000125
    lsb2=0.0000000125
    lsb3=0.000000125
    lsb4=0.00000125


    if(c0_val[0]=='cfir0src'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb0)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR1
    if(c0_val[0]=='cfir0sink'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb0)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR1

    if(c0_val[0]=='cfir1src'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb1)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR2
    if(c0_val[0]=='cfir1sink'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb1)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR2

    if(c0_val[0]=='cfir2src'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb2)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR3
    if(c0_val[0]=='cfir2sink'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb2)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR3

    if(c0_val[0]=='cfir3src'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb3)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR4
    if(c0_val[0]=='cfir3sink'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb3)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR4

    if(c0_val[0]=='cfir4src'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb4)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR5
    if(c0_val[0]=='cfir4sink'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb4)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory-FI IR5

    if(c0_val[0]=='cvclmp'):
        #lsb=10e-3
        c0_Val=DCvolt_to_hex(c0_Val,lsb)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory- VCLMP

    lsb0=0.000000016
    lsb1=0.00000016
    lsb2=0.0000016
    lsb3=0.000016
    lsb4=0.00016

    if(c0_val[0]=='ciclmp0'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb0)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory- ICLMP IR1
    if(c0_val[0]=='ciclmp1'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb1)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory- ICLMP IR2
    if(c0_val[0]=='ciclmp2'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb2)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory- ICLMP IR3
    if(c0_val[0]=='ciclmp3'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb3)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory- ICLMP IR4
    if(c0_val[0]=='ciclmp4'):
        #c0_Val=DCvolt_to_hex(c0_Val,lsb4)
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4'])      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c0_Val)  #Writing to the memory- ICLMP IR5

        getCalCoefficientsData()
        return True

def setc1(c1_val):

    c1_Val=c1_val[1]
    c1_Val=int(c1_Val)

    #lsb = 1/(2**15)  #lsb 
    #c1_Val=DCvolt_to_hex(c1_Val,lsb)

    if(c1_val[0]=='cf1'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1'] + 1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_Val)  #Writing to the memory-DRH    
    if(c1_val[0]=='cf0'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0'] + 1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_Val)  #Writing to the memory-DRL    
    if(c1_val[0]=='cvt'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt'] + 1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_Val)  #Writing to the memory-Vterm    
    if(c1_val[0]=='ccv'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv'] + 1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c1_VAl)  #Writing to the memory-CMP

    
    if(c1_val[0]=='cfv'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv'] + 1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-PMU Force Voltage
    
    if(c1_val[0]=='cfir0src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR1
    if(c1_val[0]=='cfir0sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR1

    if(c1_val[0]=='cfir1src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR2
    if(c1_val[0]=='cfir1sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR2

    if(c1_val[0]=='cfir2src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR3
    if(c1_val[0]=='cfir2sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR3

    if(c1_val[0]=='cfir3src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR4
    if(c1_val[0]=='cfir3sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR4

    if(c1_val[0]=='cfir4src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR5
    if(c1_val[0]=='cfir4sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-FI IR5

    if(c1_val[0]=='cvclmp'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory-V Clamp

    if(c1_val[0]=='ciclmp0'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR1
    if(c1_val[0]=='ciclmp1'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR2
    if(c1_val[0]=='ciclmp2'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR3
    if(c1_val[0]=='ciclmp3'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR4
    if(c1_val[0]=='ciclmp4'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4'] +1)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c1_Val)  #Writing to the memory- ICLMP IR5



    getCalCoefficientsData()
    return True

def setc2(c2_val):

    c2_Val=c2_val[1]
    c2_Val=int(c2_Val)

    #lsb = 1/(2**32)  #lsb 
    #c2_Val=DCvolt_to_hex(c2_Val,lsb)

    if(c2_val[0]=='cf1'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1'] + 2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c2_Val)  #Writing to the memory-DRH    
    if(c2_val[0]=='cf0'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0'] + 2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c2_Val)  #Writing to the memory-DRL    
    if(c2_val[0]=='cvt'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt'] + 2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c2_Val)  #Writing to the memory-Vterm    
    if(c2_val[0]=='ccv'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv'] + 2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c2_VAl)  #Writing to the memory-CMP

    
    if(c2_val[0]=='cfv'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv'] + 2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-PMU Force Voltage
    
    if(c2_val[0]=='cfir0src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR1
    if(c2_val[0]=='cfir0sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR1

    if(c2_val[0]=='cfir1src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR2
    if(c2_val[0]=='cfir1sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR2

    if(c2_val[0]=='cfir2src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR3
    if(c2_val[0]=='cfir2sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR3

    if(c2_val[0]=='cfir3src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR4
    if(c2_val[0]=='cfir3sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR4

    if(c2_val[0]=='cfir4src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR5
    if(c2_val[0]=='cfir4sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-FI IR5

    if(c2_val[0]=='cvclmp'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory-V Clamp

    if(c2_val[0]=='ciclmp0'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory- ICLMP IR1
    if(c2_val[0]=='ciclmp1'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory- ICLMP IR2
    if(c2_val[0]=='ciclmp2'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory- ICLMP IR3
    if(c2_val[0]=='ciclmp3'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory- ICLMP IR4
    if(c2_val[0]=='ciclmp4'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4'] +2)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c2_Val)  #Writing to the memory- ICLMP IR5



    getCalCoefficientsData()
    return True

def setc3(c3_val):

    #print ("c3_val: ",c3_val)
    
    c3_Val=c3_val[1]
    c3_Val=int(c3_Val)
    
    #lsb = 1/(2**48)  #lsb 
    #c3_Val=DCvolt_to_hex(c3_Val,lsb)


    if(c3_val[0]=='cf1'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f1'] + 3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c3_Val)  #Writing to the memory-DRH    
    if(c3_val[0]=='cf0'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['f0'] + 3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c3_Val)  #Writing to the memory-DRL    
    if(c3_val[0]=='cvt'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['vt'] + 3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c3_Val)  #Writing to the memory-Vterm    
    if(c3_val[0]=='ccv'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL_P, c0_lvl_adr['cv'] + 3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.LVL_CAL, c3_VAl)  #Writing to the memory-CMP

    
    if(c3_val[0]=='cfv'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fv'] + 3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-PMU Force Voltage
    
    if(c3_val[0]=='cfir0src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0src'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR1
    if(c3_val[0]=='cfir0sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir0sink'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR1

    if(c3_val[0]=='cfir1src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1src'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR2
    if(c3_val[0]=='cfir1sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir1sink'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR2

    if(c3_val[0]=='cfir2src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2src'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR3
    if(c3_val[0]=='cfir2sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir2sink'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR3

    if(c3_val[0]=='cfir3src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3src'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR4
    if(c3_val[0]=='cfir3sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir3sink'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR4

    if(c3_val[0]=='cfir4src'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4src'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR5
    if(c3_val[0]=='cfir4sink'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['fir4sink'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-FI IR5

    if(c3_val[0]=='cvclmp'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['vclamp'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory-V Clamp

    if(c3_val[0]=='ciclmp0'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir0'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory- ICLMP IR1
    if(c3_val[0]=='ciclmp1'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir1'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory- ICLMP IR2
    if(c3_val[0]=='ciclmp2'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir2'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory- ICLMP IR3
    if(c3_val[0]=='ciclmp3'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir3'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory- ICLMP IR4
    if(c3_val[0]=='ciclmp4'):
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL_P, c0_pmu_adr['iclampir4'] +3)      #Setting the Pointer
        Mpt_Reg.write(PHX_MP1.SEG1.PAT.PMU_CAL, c3_Val)  #Writing to the memory- ICLMP IR5


    getCalCoefficientsData()
    return True

#===============================================================================================================================================                                                                                                                                     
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
