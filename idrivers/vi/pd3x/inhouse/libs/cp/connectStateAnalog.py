#!/usr/bin/python3

import os, sys, re, time, random, math
import operator
import datetime
import collections

#-------------------------------------------------------------------------------

from   ..generic.utils import ltoa,int32_t
from   ..generic.decorators import memoized, delegate
from   ..generic.registry import registry

from   .pins import Pins, PinGroup
from   .params import Params
from   .regfile import regfile
from   .tbus import *

from . import find
from . import help

# lookup table for 34 connect states
state = rdict()
state ["op"]["op"]["X"]  ["X"] ["X"]  ["X"] ["X"] ["X"]  = 1
state ["op"]["CL"]["X"]  ["X"] ["off"]["MI"]["X"] ["X"]  = 2
state ["op"]["CL"]["X"]  ["X"] ["off"]["MV"]["LP"]["X"]  = 3
state ["op"]["CL"]["X"]  ["X"] ["off"]["MV"]["HP"]["X"]  = 4
state ["op"]["CL"]["X"]  ["X"] ["ON"] ["MI"]["X"] ["FV"] = 5
state ["op"]["CL"]["X"]  ["X"] ["ON"] ["MI"]["X"] ["FI"] = 6
state ["op"]["CL"]["X"]  ["X"] ["ON"] ["MV"]["LP"]["FV"] = 7
state ["op"]["CL"]["X"]  ["X"] ["ON"] ["MV"]["LP"]["FI"] = 8
state ["op"]["CL"]["X"]  ["X"] ["ON"] ["MV"]["HP"]["FV"] = 9
state ["op"]["CL"]["X"]  ["X"] ["ON"] ["MV"]["HP"]["FI"] = 10
state ["CL"]["op"]["off"]["X"] ["X"]  ["X"] ["X"] ["X"]  = 11
state ["CL"]["op"]["ON"] ["AL"]["X"]  ["X"] ["X"] ["X"]  = 12
state ["CL"]["op"]["ON"] ["RL"]["X"]  ["X"] ["X"] ["X"]  = 13
state ["CL"]["CL"]["off"]["X"] ["off"]["MI"]["X"] ["X"]  = 14
state ["CL"]["CL"]["off"]["X"] ["off"]["MV"]["LP"]["X"]  = 15
state ["CL"]["CL"]["off"]["X"] ["off"]["MV"]["HP"]["X"]  = 16
state ["CL"]["CL"]["off"]["X"] ["ON"] ["MI"]["X"] ["FV"] = 17
state ["CL"]["CL"]["off"]["X"] ["ON"] ["MI"]["X"] ["FI"] = 18
state ["CL"]["CL"]["off"]["X"] ["ON"] ["MV"]["LP"]["FV"] = 19
state ["CL"]["CL"]["off"]["X"] ["ON"] ["MV"]["LP"]["FI"] = 20
state ["CL"]["CL"]["off"]["X"] ["ON"] ["MV"]["HP"]["FV"] = 21
state ["CL"]["CL"]["off"]["X"] ["ON"] ["MV"]["HP"]["FI"] = 22
state ["CL"]["CL"]["ON"] ["AL"]["off"]["MI"]["X"] ["X"]  = 23
state ["CL"]["CL"]["ON"] ["AL"]["off"]["MV"]["LP"]["X"]  = 24
state ["CL"]["CL"]["ON"] ["AL"]["off"]["MV"]["HP"]["X"]  = 25
state ["CL"]["CL"]["ON"] ["RL"]["off"]["MI"]["X"] ["X"]  = 26
state ["CL"]["CL"]["ON"] ["RL"]["off"]["MV"]["LP"]["X"]  = 27
state ["CL"]["CL"]["ON"] ["RL"]["off"]["MV"]["HP"]["X"]  = 28
state ["CL"]["CL"]["ON"] ["AL"]["ON"] ["MI"]["X"] ["FV"] = 29 # AL or RL for state# 29
state ["CL"]["CL"]["ON"] ["RL"]["ON"] ["MI"]["X"] ["FV"] = 29
state ["CL"]["CL"]["ON"] ["AL"]["ON"] ["MI"]["X"] ["FI"] = 30 # AL or RL for state# 30
state ["CL"]["CL"]["ON"] ["RL"]["ON"] ["MI"]["X"] ["FI"] = 30
state ["CL"]["CL"]["ON"] ["AL"]["ON"] ["MV"]["LP"]["FV"] = 31 # AL or RL for state# 31
state ["CL"]["CL"]["ON"] ["RL"]["ON"] ["MV"]["LP"]["FV"] = 31
state ["CL"]["CL"]["ON"] ["AL"]["ON"] ["MV"]["LP"]["FI"] = 32 # AL or RL for state# 32
state ["CL"]["CL"]["ON"] ["RL"]["ON"] ["MV"]["LP"]["FI"] = 32
state ["CL"]["CL"]["ON"] ["AL"]["ON"] ["MV"]["HP"]["FV"] = 33 # AL or RL for state# 33
state ["CL"]["CL"]["ON"] ["RL"]["ON"] ["MV"]["HP"]["FV"] = 33
state ["CL"]["CL"]["ON"] ["AL"]["ON"] ["MV"]["HP"]["FI"] = 34 # AL or RL for state# 34
state ["CL"]["CL"]["ON"] ["RL"]["ON"] ["MV"]["HP"]["FI"] = 34

def wait_for_bit(reg,regadr,bit,eval,timeout = 8,wtdly=0):
   rval = reg.peek(regadr)
   while (rval & bit != eval & bit) and (timeout > 0):
      rval = reg.peek(regadr)
      timeout -= 1
      reg.tagDelay(wtdly)
      reg._cap.invoke("HWContext.Delay.Wait")

   if timeout == 0:
      assert_err("wait_for_bit timeout at adr",hex(regadr),"exp",hex(eval),\
                 "act",hex(rval)," msk",hex(bit))
      return -1
   return rval

def pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):

    wr = 0 # 1 write, 1 read
    
    wait_for_bit(reg, SEG.STATUS, SEG.STATUS_PE_BUSY, 0x0, 20, 2000)
    wait_for_bit(reg, SEG.STATUS, SEG.STATUS_PMU_SPI_BUSY, 0x0, 20, 2000)

    reg.poke(SEG.PE_SPI_CMD, SEG.PE_SPI_CMD_RW_WE|(wr<<SEG.PE_SPI_CMD_RW_OFFSET) | \
             SEG.PE_SPI_CMD_PL_WE|  \
             SEG.PE_SPI_CMD_REG_WE|(reg_bit<<SEG.PE_SPI_CMD_REG_OFFSET) | \
             SEG.PE_SPI_CMD_CENT_WE|(cent_bit<<SEG.PE_SPI_CMD_CENT_OFFSET) | \
             SEG.PE_SPI_CMD_ADDR_WE|(chan_addr<<SEG.PE_SPI_CMD_ADDR_OFFSET) | \
             SEG.PE_SPI_CMD_DAC_WE|(dac_addr<<SEG.PE_SPI_CMD_DAC_OFFSET) | \
             SEG.PE_SPI_CMD_RA_WE|(resource_addr<<SEG.PE_SPI_CMD_RA_OFFSET) )

    wait_for_bit(reg, SEG.STATUS, SEG.STATUS_PMU_SPI_BUSY, 0x0, 20, 2000)

    rdat = reg.peek(SEG.PE_SPI_RDAT)
    dat = (rdat >> bit_rshift) & expmask
    return dat;
    
def printDumperHeader():
    # display table header
    print()
    print("                                 |   |    Unison Input Conditions                     | HW    | Instrument|HW |                         Triton or Mt. Events ASIC Internal                                                        Voltage Compare            |Compare|  TG   |External|")
    print("                                 | S |                                                | Relay | State     |Reg|               Measurement                  SEL|Output Stage |Ld |*  |   |   |   DAC's Values FV/FI   |  VAL  |   COR     |  VAL  |   COR     |Config | MODE  |        |")
    print("                                 | t |                                                | State |           |   |                                            -  |             |*3 |HIZ|BP |   |                        |       |I| | |     |       |I| | |     |   |   |  STB  | F   S  |")
    print("                                 | a |                                                |       |           |   |                                            D  |             |   |   |   |   |                        |       |N| | |     |       |N| | |     |   |   |   |   | o   e  |")
    print("                                 | t |Connect|DCL DCL       PMU   FV |   Range   |    |K   K  |DCL DCL    |GND|MON MON        MON        Sel      Sel      I  |Sel          |I  |CPU|CAP|LD |         IOH     IOL    |       | |V|O|     |       | |V|O|     |Sel|Sel|   |   | r   n  |")
    print("                                 | e |       |Ld  Ld  PMU   Meas  or |           |    |-   -  |Act Res    |-  |-   -          -          -        -        A  |-            |-  |-  |   |   |         -       -      |       |H|L|V|     |       |H|L|V|     |CMP|CMP|   |   | c   s  |")
    print("    Pin  Site Slot Seg Ch  Rsrc  | # |DCL PMU|En  Typ En  Typ Pre FI |MV    MI   |R-LD|PMU ADC|Ld  Ld  PMU|DGS|OE  SHIFT      SCALE      Vpos     Vneg     G  |FB       IRx |En |En |EN |BP | FV0     Isink   Isource| CVH   |W|D|F|VAL  | CVL   |W|D|F|VAL  |H  |L  |CHI|CLO| e   e  |")
    print("    ---- ---- ---- --- --- ------ --- --- --- --- --- --- --- --- --- ----- ----- ---- --- --- --- --- --- --- --- ---------- ---------- -------- -------- --- -------- ---- --- --- --- ---  ------- ------- -------  ------ - - - -----  ------ - - - ----- --- --- --- --- --- ---  ")

def printPer8Header():
    print("             |    Monitor Control    |   |      DAC Cal        |DAC LSB CAL    |")
    print("             |                       |   |                     |               |")
    print("             |        CPU SEL CPU SEL|   |                     |           |   |")
    print("             |CPU SEL -   -   -   -  | V |  Upper  |    Mid    |           |DAC|")
    print("             |MON MON SEL MON TJ  TJ | m |         |           |           |LSB|")
    print("             |-   -   -   -   -   -  | i |         |           |           |CAL|")
    print("    Pins     |OE  OE  MON SEL OE  OE | d |D15  D14 |D13 D12 D11|DAC-N DAC-P|EN |")
    print("    --------- --- --- --- --- --- --- --- ---- ---- --- --- --- ----- ----- --- ")

def connectStateAnalog(params):
    #params.dump()
    defaults = Params()
    defaults.update('num', 1)
    defaults.update(params)
    num = defaults('num')
    pins = defaults.pins
    per8 = False
    
    for i in range(len(sys.argv)):
        if sys.argv[i] == "per8":
            per8 = True
    
    printDumperHeader()
    
    sites = defaults['sites']
    slots = defaults['slots']
    segs = defaults['segs']
    pins = defaults['pins']
    radix = defaults['radix']
    format = defaults['format']
    
    pins.sort()
    
    # display the table content 
    for pin in pins:
        reg = regfile(pin)
        channel = pin.channel if pin.channel!=None else ''
        segment = pin.seg     if pin.seg    !=None else '' 
        pinName = pin.name
        rsrcName = pin.channelName
        
        # read all registers needed for this dumper
        dutConnReg = reg.peek(SEG.PE_DUT_CONNECT)
        pmuMeasReg = reg.peek(SEG.PE_PMU_MEASURE)
        controlReg = reg.peek(SEG.CONTROL)
        csrReg     = reg.peek(SEG.PE_CSR)
        adcRefSw   = reg.peek(SEG.ADCREF_SW)
        hwCfgReg   = reg.peek(SEG.PE_HW_CFG)
        debug1Reg  = reg.peek(SEG.PE_DEBUG1)
        rngReg     = reg.peek(SEG.PE_RNG)
        csrReg     = reg.peek(SEG.PE_CSR)
        rloadReg   = reg.peek(SEG.PE_RLOAD)
        preCHSWReg = reg.peek(SEG.CHSW_PREV)
        curCHSWReg = reg.peek(SEG.CHSW_STATE)
        cmpVOH     = reg.peek(SEG.PE_CMP_VOH_REF)
        cmpVOHCOR  = reg.peek(SEG.PE_CMP_VOH_COR)
        cmpVOL     = reg.peek(SEG.PE_CMP_VOL_REF)
        cmpVOLCOR  = reg.peek(SEG.PE_CMP_VOL_COR)
        tgMode     = reg.peek(SEG.TG_MODE_STB)
        cpm = (controlReg & SEG.CONTROL_MODE) >> SEG.CONTROL_MODE_OFFSET

        # get connect DCL
        dclConn = (dutConnReg & SEG.PE_DUT_CONNECT_DCL_CONNECT) >> SEG.PE_DUT_CONNECT_DCL_CONNECT_OFFSET
        dclConnStr = "op"
        if dclConn != 0:
            dclConnStr = "CL"

        # get connect PMU
        pmuConn = (dutConnReg & SEG.PE_DUT_CONNECT_PMU_CONNECT) >> SEG.PE_DUT_CONNECT_PMU_CONNECT_OFFSET
        pmuConnStr = "op"
        if pmuConn != 0:
            pmuConnStr = "CL"

        # get DCL Load En and DCL Load Type
        dclLdEn = (dutConnReg & SEG.PE_DUT_CONNECT_DCL_LOAD) >> SEG.PE_DUT_CONNECT_DCL_LOAD_OFFSET
        dclLdEnStr = "X"
        dclLdTypeStr = "X"
        if dclConn != 0:
            if dclLdEn == 0:
                dclLdEnStr = "off"
            else:
                dclLdEnStr = "ON"
                if dclLdEn == 1:
                    dclLdTypeStr = "AL"
                else:
                    dclLdTypeStr = "RL"

        # get PMU En, PMU Meas Type/Precision, Force Mode (FV or FI)
        pmuEn = (dutConnReg & SEG.PE_DUT_CONNECT_PMU_CONNECT) >> SEG.PE_DUT_CONNECT_PMU_CONNECT_OFFSET
        forceMode = (dutConnReg & SEG.PE_DUT_CONNECT_PMU_EN) >> SEG.PE_DUT_CONNECT_PMU_EN_OFFSET
        pmuMeasType = (dutConnReg & SEG.PE_DUT_CONNECT_MEASURE) >> SEG.PE_DUT_CONNECT_PMU_CONNECT_OFFSET
        mvHvRng  = (csrReg & SEG.PE_CSR_MV_HV_RNG) >> SEG.PE_CSR_MV_HV_RNG_OFFSET
        pmuEnStr = "X"
        pmuMeasTypeStr = "X"
        pmuMeasPrecStr = "X" 
        forceModeStr = "X" 
        if pmuConn != 0:
            if pmuMeasType == 0:
                pmuMeasTypeStr = "MI"
            else:
                pmuMeasTypeStr = "MV"
                if cpm == 0:
                    pmuMeasPrecStr = "HP"
                else:
                    if mvHvRng == 0:
                        pmuMeasPrecStr = "LP"
                    else:
                        pmuMeasPrecStr = "HP"
                
            if pmuEn == 1:
                pmuEnStr = "ON"
                if forceMode == 1:
                    forceModeStr = "FV"
                elif forceMode == 2:
                    forceModeStr = "FI"
            else:
                pmuEnStr = "off"

        # get volt range
        voltRangeStr = "X"
        if cpm == 0:
            voltRange = (rngReg & SEG.PE_RNG_MV_LV_RNG) >> SEG.PE_RNG_MV_LV_RNG_OFFSET
            if voltRange == 0:
                voltRangeStr = "12.5V"
            elif voltRange == 1:
                voltRangeStr = "6.25V"
        elif cpm == 1:
            voltRange = (csrReg & SEG.PE_CSR_MV_HV_RNG) >> SEG.PE_CSR_MV_HV_RNG_OFFSET
            if voltRange == 0:
                voltRangeStr = "-2V"
            elif voltRange == 1:
                voltRangeStr = "25V"
        
        # get curr range
        currRange = (rngReg & SEG.PE_RNG_MI) >> SEG.PE_RNG_MI_OFFSET
        currRangeStr = "X"
        if currRange == 0:
            currRangeStr = "4uA"
        elif currRange == 1:
            currRangeStr = "40uA"
        elif currRange == 2:
            currRangeStr = "400uA"
        elif currRange == 3:
            currRangeStr = "4mA"
            
        # get rload
        rload = (rloadReg & SEG.PE_RLOAD_VAL) >> SEG.PE_RLOAD_VAL_OFFSET
        rloadStr = "X"
        if rload == 0:
            rloadStr = "252K"
        elif rload == 1:
            rloadStr = "27K"
        elif rload == 2:
            rloadStr = "3K"
        elif rload == 3:
            rloadStr = "350"
        elif rload == 4:
            rloadStr = "50"

        # get relay state K_PMU (from Mt. Evans)
        rlyStateKPmu = (hwCfgReg & SEG.PE_HW_CFG_K_PMU) >> SEG.PE_HW_CFG_K_PMU_OFFSET
        rlyStateKPmuStr = "op"
        if rlyStateKPmu != 0:
            rlyStateKPmuStr = "CL"
            
        # get HW relay state Mt. Event
        kPmuHWPrev = (preCHSWReg & SEG.CHSW_PREV_K_PMU) >> SEG.CHSW_PREV_K_PMU_OFFSET
        kPmuHWCurr = (curCHSWReg & SEG.CHSW_STATE_K_PMU)  >> SEG.CHSW_STATE_K_PMU_OFFSET
        rlyStateKPmuHWStr = str(kPmuHWPrev) + str(kPmuHWCurr)
        pendCHSW = (reg.peek(SEG.CHSW_STATE) & SEG.CHSW_STATE_PENDING) >> SEG.CHSW_STATE_PENDING_OFFSET
        if pendCHSW == 1:
            rlyStateKPmuHWStr = rlyStateKPmuHWStr + "?"

        # get relay state ADC
        rlyStateKAdc = (hwCfgReg & SEG.PE_HW_CFG_K_ADC) >> SEG.PE_HW_CFG_K_ADC_OFFSET
        rlyStateKAdcStr = "op" 
        if rlyStateKAdc != 0:
            rlyStateKAdcStr = "CL"
            
        # get HW relay state ADC
        kAdcHWPrev = (preCHSWReg & SEG.CHSW_PREV_K_ADC) >> SEG.CHSW_PREV_K_ADC_OFFSET
        kAdcHWCurr = (curCHSWReg & SEG.CHSW_STATE_K_ADC) >> SEG.CHSW_STATE_K_ADC_OFFSET
        rlyStateKAdcHWStr = str(kAdcHWPrev) + str(kAdcHWCurr)
        if pendCHSW == 1:
            rlyStateKAdcHWStr = rlyStateKAdcHWStr + "?"

        # get instrument state DCL Active Load, DCL Resistive Load, and PMU (background or foreground)
        foreGround = (debug1Reg & SEG.PE_DEBUG1_FOREGROUND) >> SEG.PE_DEBUG1_FOREGROUND_OFFSET
        instStateDclActLdStr = "bg"
        instStateDclResLdStr = "bg"
        instStatePmuStr = "bg"
        if foreGround == 1:
            instStateDclResLdStr = "FG"
        elif foreGround == 2:
            instStateDclActLdStr = "FG"
        elif foreGround == 3:
            instStatePmuStr = "FG"
            
        instStateDclActLdHWStr = "--"
        instStateDclResLdHWStr = "--"
        instStatePmuHWStr = "--"

        # get HW register GND_DGS, K_PMU, and K_ADC
        gndDgs = (pmuMeasReg & SEG.PE_PMU_MEASURE_DGS_GND_DIRTY) >> SEG.PE_PMU_MEASURE_DGS_GND_DIRTY_OFFSET
        gndDgsStr = "   "
        if gndDgs == 1:
            gndDgsStr = "DIR"
        gndDgsHW = (adcRefSw & SEG.ADCREF_SW_GND_DGS) >> SEG.ADCREF_SW_GND_DGS_OFFSET
        #print ("ADCREF_SW = " + hex(adcRefSw))
        gndDgsHWStr = "DGS"
        if gndDgsHW == 1:
            gndDgsHWStr = "GND"

        # get MON-OE
        monOe = (hwCfgReg & SEG.PE_HW_CFG_MON_OE) >> SEG.PE_HW_CFG_MON_OE_OFFSET
        monOeStr = str(monOe)
        
        # get HW MON-OE
        #         pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        monOeHW = pmu_rd(reg,       1,        0, channel&7,             3,    0,          0,            9,            0x1)
        monOeHWStr = str(monOeHW)

        # get MON-SHIFT
        monShift = (hwCfgReg & SEG.PE_HW_CFG_MON_SHFT) >> SEG.PE_HW_CFG_MON_SHFT_OFFSET
        monShiftStr = "X"
        if monOe != 0:
            monShiftStr = hex(monShift) + '=' + str(2.5*monShift+2.5) + 'V'
                
        # get HW MON-SHIFT
        #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        monShiftHW = pmu_rd(reg,       1,        0, channel&7,             3,    0,          0,            4,            0xF)
        monShiftHWStr = hex(monShiftHW) + '=' + str(0.5*monShiftHW-2.5) + 'V'

        # get MON-SCALE
        monScale = (hwCfgReg & SEG.PE_HW_CFG_MON_SCALE) >> SEG.PE_HW_CFG_MON_SCALE_OFFSET
        monScaleStr = "X"
        if monOe != 0:
            monScaleStr = hex(monScale) + '=' + str(pow(8,monScale)*0.5)
                
        # get HW MON-SCALE
        #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        monScaleHW = pmu_rd(reg,       1,        0, channel&7,             3,    0,          0,            0,            0x7)
        monScaleHWStr = hex(monScaleHW) + '=' + str(pow(2,monScaleHW)*0.0625)

        # get SEL-Vpos
        selVpos = (hwCfgReg & SEG.PE_HW_CFG_SEL_VPOS) >> SEG.PE_HW_CFG_SEL_VPOS_OFFSET
        selVposStr = "X"
        if monOe != 0:
            if selVpos == 0:
                selVposStr = "GND"
            elif selVpos == 1:
                selVposStr = "001=DOUT"
            elif selVpos == 2:
                selVposStr = "Diag"
            elif selVpos == 3:
                selVposStr = "MI0"
            elif selVpos == 4:
                selVposStr = "MI1"
            elif selVpos == 5:
                selVposStr = "MI2"
            elif selVpos == 6:
                selVposStr = "MI3"
            elif selVpos == 7:
                selVposStr = "MI4"
                
        # get HW SEL-Vpos
        #           pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        selVposHW = pmu_rd(reg,       1,        0, channel&7,             4,    0,          0,            4,            0x7)
        selVposHWStr = "X"
        if selVposHW == 0:
            selVposHWStr = "GND"
        elif selVposHW == 1:
            selVposHWStr = "001=DOUT"
        elif selVposHW == 2:
            selVposHWStr = "Diag"
        elif selVposHW == 3:
            selVposHWStr = "MI0"
        elif selVposHW == 4:
            selVposHWStr = "MI1"
        elif selVposHW == 5:
            selVposHWStr = "MI2"
        elif selVposHW == 6:
            selVposHWStr = "MI3"
        elif selVposHW == 7:
            selVposHWStr = "MI4"

        # get SEL-Vneg
        selVneg = (hwCfgReg & SEG.PE_HW_CFG_SEL_VNEG) >> SEG.PE_HW_CFG_SEL_VNEG_OFFSET
        selVnegStr = "X"
        if monOe != 0:
            if selVneg == 1:
                selVnegStr = "01=DOUT"
            elif selVneg == 3:
                selVnegStr = "11=DG"
                
        # get HW SEL-Vneg
        #           pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        selVnegHW = pmu_rd(reg,       1,        0, channel&7,             4,    0,          0,            0,            0x3)
        selVnegHWStr = "X"
        if selVnegHW == 0:
            selVnegHWStr = "00=GND"
        elif selVnegHW == 1:
            selVnegHWStr = "01=DOUT"
        elif selVnegHW == 2:
            selVnegHWStr = "10=VLOAD"
        elif selVnegHW == 3:
            selVnegHWStr = "11=DG"

        # get SEL-Diag (dummy string)
        selDiagStr = "   "

        # get HW SEL-Diag
        #           pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        selDiagHW = pmu_rd(reg,       1,        0, channel&7,             4,    0,          0,            9,            0x7)
        selDiagHWStr = hex(selDiagHW) 

        # get Sel-FB
        selFb = (hwCfgReg & SEG.PE_HW_CFG_SEL_FB) >> SEG.PE_HW_CFG_SEL_FB_OFFSET
        selFbStr = "X"
        if selFb == 0:
            selFbStr = "0=FV"
        elif selFb == 1:
            selFbStr = "1=Load"
        elif selFb == 2:
            selFbStr = "2=DOUT"
                
        # get HW Sel-FB
        #         pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        selFbHW = pmu_rd(reg,       1,        0, channel&7,             0,    0,          0,            2,            0x3)
        selFbHWStr = "X"
        if selFbHW == 0:
            selFbHWStr = "0=FV"
        elif selFbHW == 1:
            selFbHWStr = "1=VLOAD"
        elif selFbHW == 2:
            selFbHWStr = "2=DOUT"
        elif selFbHW == 3:
            selFbHWStr = "3=EXSEN"

        # get IRx
        iRx = (hwCfgReg & SEG.PE_HW_CFG_IRX) >> SEG.PE_HW_CFG_IRX_OFFSET
        iRxStr = "X"
        if iRx == 0:
            iRxStr = "IR0"
        elif iRx == 1:
            iRxStr = "IR1"
        elif iRx == 2:
            iRxStr = "IR2"
        elif iRx == 3:
            iRxStr = "IR3"
        elif iRx == 4:
            iRxStr = "IR4"
                
        # get HW IRx
        #       pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        iRxHW = pmu_rd(reg,       1,        0, channel&7,             2,    0,          0,            0,           0x1F)
        iRxHWStr = hex(iRxHW)
        if iRxHW == 1:
            iRxHWStr = "IR0"
        if iRxHW == 2:
            iRxHWStr = "IR1"
        if iRxHW == 4:
            iRxHWStr = "IR2"
        if iRxHW == 8:
            iRxHWStr = "IR3"
        if iRxHW == 16:
            iRxHWStr = "IR4"

        # get I-En
        iEn = (hwCfgReg & SEG.PE_HW_CFG_I_EN) >> SEG.PE_HW_CFG_I_EN_OFFSET
        iEnStr = str(iEn)
        
        # get HW I-En
        #       pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        iEnHW = pmu_rd(reg,       1,        0, channel&7,             1,    0,          0,            7,            0x1)
        iEnHWStr = str(iEnHW)

        # get CPU-En
        cpuEn = (hwCfgReg & SEG.PE_HW_CFG_CPU_EN) >> SEG.PE_HW_CFG_CPU_EN_OFFSET
        cpuEnStr = str(cpuEn)
        
        # get HW CPU-En
        #         pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        cpuEnHW = pmu_rd(reg,       1,        0, channel&7,             0,    0,          0,            9,            0x1)
        cpuEnHWStr = str(cpuEnHW)

        # get Load-BP
        #        pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        LoadBP = pmu_rd(reg,       1,        0, channel&7,             0,    0,          0,            0,            0x1)
        LoadBPStr = hex(LoadBP)

        # get Sel Dg
        #        pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        SelDg  = pmu_rd(reg,       1,        0, channel&7,             0,    0,          0,           12,            0x1)
        SelDgStr = hex(SelDg)

        # get BP Cap En
        #         pmu_rd(reg,reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        BPCapEn = pmu_rd(reg,      1,        0, channel&7,             0,    0,          0,           14,            0x1)
        BPCapEnStr = hex(BPCapEn)

        # get Compare Config SEL_compH
        #        pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        cmph   = pmu_rd(reg,       1,        0, channel&7,             6,    0,          0,            0,            0x1)
        cmphStr = hex(cmph)

        # get Compare Config SEL_compL
        #        pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        cmpl   = pmu_rd(reg,      1,        0, channel&7,             6,    0,          0,            1,            0x1)
        cmplStr = hex(cmpl)

        # get FV0
        fV0 = (hwCfgReg & SEG.PE_HW_CFG_FV0) >> SEG.PE_HW_CFG_FV0_OFFSET
        fV0Str = "X"
        if fV0 == 1:
            fV0Str = "FV"
        elif fV0 == 2:
            fV0Str = "VCH"
        elif fV0 == 3:
            fV0Str = "VCL"
        elif fV0 == 4:
            fV0Str = "VREF"

        # get HW FV0
        #       pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        fv0HW = pmu_rd(reg,       0,        0, channel&7,             0,    0,          0,            0,         0xFFFF)
        fv0HWStr = hex(fv0HW)

        # get IOH Isink
        iohIsink = (hwCfgReg & SEG.PE_HW_CFG_ISINK) >> SEG.PE_HW_CFG_ISINK_OFFSET
        iohIsinkStr = "X"
        if iohIsink == 1:
            iohIsinkStr = "FI"
        elif iohIsink == 2:
            iohIsinkStr = "ICLAMPL"
        elif iohIsink == 3:
            iohIsinkStr = "ISINK"
        elif iohIsink == 4:
            iohIsinkStr = "RLOADI"
                
        # get HW IOH Isink
        #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        iohIsinkHW = pmu_rd(reg,       0,        0, channel&7,             3,    0,          0,            0,         0xFFFF)
        iohIsinkHWStr = hex(iohIsinkHW)

        # get IOL Isource
        iolIsource = (hwCfgReg & SEG.PE_HW_CFG_ISOURCE) >> SEG.PE_HW_CFG_ISOURCE_OFFSET
        iolIsourceStr = "X"
        if iohIsink == 1:
            iolIsourceStr = "FI"
        if iolIsource == 2:
            iolIsourceStr = "ICLAMPH"
        if iolIsource == 3:
            iolIsourceStr = "ISOURCE"
        if iolIsource == 4:
            iolIsourceStr = "RLOADI"
                
        # get HW IOL Isource
        #              pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        iolIsourceHW = pmu_rd(reg,       0,        0, channel&7,             2,    0,          0,            0,         0xFFFF)
        iolIsourceHWStr = hex(iolIsourceHW)

        # get Compare Voltage High
        CVH = (cmpVOH & SEG.PE_CMP_VOH_REF_VAL) >> SEG.PE_CMP_VOH_REF_VAL_OFFSET
        CVHStr = hex(CVH)
        
        # get HW Compare Voltage High
        #              pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        CVHHW        = pmu_rd(reg,       0,        0, channel&7,             4,    0,          0,            0,         0xFFFF)
        CVHHWStr = hex(CVHHW)

        # get Compare Voltage High Corrected 
        CVHcor = (cmpVOHCOR & SEG.PE_CMP_VOH_COR_VAL) >> SEG.PE_CMP_VOH_COR_VAL_OFFSET
        CVHcorStr = hex(CVHcor)

        # get Compare Voltage High Corrected Realized 
        CVHcorRealized = (cmpVOHCOR & SEG.PE_CMP_VOH_COR_REALIZED) >> SEG.PE_CMP_VOH_COR_REALIZED_OFFSET
        CVHcorRealizedStr = str(CVHcorRealized)

        # get Compare Voltage High Corrected VLD 
        CVHcorVLD = (cmpVOHCOR & SEG.PE_CMP_VOH_COR_VLD) >> SEG.PE_CMP_VOH_COR_VLD_OFFSET
        CVHcorVLDStr = str(CVHcorVLD)

        # get Compare Voltage High Corrected UNF OVF 
        CVHcorOVF = (cmpVOHCOR & SEG.PE_CMP_VOH_COR_UNF_OVF) >> SEG.PE_CMP_VOH_COR_UNF_OVF_OFFSET
        CVHcorOVFStr = str(CVHcorOVF)

        # get Compare Voltage Low
        CVL = (cmpVOL & SEG.PE_CMP_VOL_REF_VAL) >> SEG.PE_CMP_VOL_REF_VAL_OFFSET
        CVLStr = hex(CVL)
        
        # get HW Compare Voltage Low
        #              pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        CVLHW        = pmu_rd(reg,       0,        0, channel&7,             5,    0,          0,            0,         0xFFFF)
        CVLHWStr = hex(CVLHW)

        # get Compare Voltage Low Corrected 
        CVLcor = (cmpVOLCOR & SEG.PE_CMP_VOL_COR_VAL) >> SEG.PE_CMP_VOL_COR_VAL_OFFSET
        CVLcorStr = hex(CVLcor)

         # get Compare Voltage Low Corrected Realized 
        CVLcorRealized = (cmpVOLCOR & SEG.PE_CMP_VOL_COR_REALIZED) >> SEG.PE_CMP_VOL_COR_REALIZED_OFFSET
        CVLcorRealizedStr = str(CVLcorRealized)

        # get Compare Voltage Low Corrected VLD 
        CVLcorVLD = (cmpVOLCOR & SEG.PE_CMP_VOL_COR_VLD) >> SEG.PE_CMP_VOL_COR_VLD_OFFSET
        CVLcorVLDStr = str(CVLcorVLD)

        # get Compare Voltage Low Corrected UNF OVF 
        CVLcorOVF = (cmpVOLCOR & SEG.PE_CMP_VOL_COR_UNF_OVF) >> SEG.PE_CMP_VOL_COR_UNF_OVF_OFFSET
        CVLcorOVFStr = str(CVLcorOVF)

        # get Comparitor High State
        CHI = (tgMode & SEG.TG_MODE_STB_CHI) >> SEG.TG_MODE_STB_CHI_OFFSET
        CHIStr = hex(CHI)

        # get Comparitor Low State
        CLO = (tgMode & SEG.TG_MODE_STB_CLO) >> SEG.TG_MODE_STB_CLO_OFFSET
        CLOStr = hex(CLO)
        
        # get HW EF
        #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        extForceHW = pmu_rd(reg,       1,        0, channel&7,             5,    0,          0,            1,            0x1)
        extForceHWStr = str(extForceHW)
        
        # get HW ES
        #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
        extSenseHW = pmu_rd(reg,       1,        0, channel&7,             5,    0,          0,            0,            0x1)
        extSenseHWStr = str(extSenseHW)
        
        # get the connect state # based on the 8 setup inputs
        stateNum = state[dclConnStr][pmuConnStr][dclLdEnStr][dclLdTypeStr][pmuEnStr][pmuMeasTypeStr][pmuMeasPrecStr][forceModeStr]

        # convert these integers to strings so that it is easier to format the ouputs
        stateNumStr = str(stateNum)
        siteStr = str(pin.site)
        slotStr = str(pin.slot)
        segStr = str(segment)
        chanStr = str(channel)

        # format and output each pin values for each row
        print(("    %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s" % (
            pinName.ljust(4),
            siteStr.rjust(4),
            slotStr.rjust(4),
            segStr.rjust(3),
            chanStr.rjust(3),
            rsrcName.ljust(6),
            stateNumStr.rjust(3),
            dclConnStr.ljust(3),
            pmuConnStr.ljust(3),
            dclLdEnStr.ljust(3),
            dclLdTypeStr.ljust(3),
            pmuEnStr.ljust(3),
            pmuMeasTypeStr.ljust(3),
            pmuMeasPrecStr.ljust(3),
            forceModeStr.ljust(3),
            voltRangeStr.ljust(5),
            currRangeStr.ljust(5),
            rloadStr.ljust(4),
            rlyStateKPmuStr.ljust(3),
            rlyStateKAdcStr.ljust(3),
            instStateDclActLdStr.ljust(3),
            instStateDclResLdStr.ljust(3),
            instStatePmuStr.ljust(3),
            gndDgsStr.ljust(3),
            monOeStr.ljust(3),
            monShiftStr.ljust(10),
            monScaleStr.ljust(10),
            selVposStr.ljust(8),
            selVnegStr.ljust(8),
            selDiagStr.ljust(3),
            selFbStr.ljust(8),
            iRxStr.ljust(4),
            iEnStr.ljust(3),
            cpuEnStr.ljust(3),
            'X'.ljust(3),
            'X'.ljust(4),
            fV0Str.ljust(7),
            iohIsinkStr.ljust(7),
            iolIsourceStr.ljust(8),
            CVHStr.ljust(6),
            CVHcorRealizedStr.ljust(1),
            CVHcorVLDStr.ljust(1),
            CVHcorOVFStr.ljust(1),
            CVHcorStr.ljust(6),
            CVLStr.ljust(6),
            CVLcorRealizedStr.ljust(1),
            CVLcorVLDStr.ljust(1),
            CVLcorOVFStr.ljust(1),
            CVLcorStr.ljust(5),
            'X'.ljust(3),
            'X'.ljust(3),
            CHIStr.ljust(3),
            CLOStr.ljust(3))))
            
        # format and output each pin values for each row
        print(("                                                                                       %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s  %s %s" % (
            rlyStateKPmuHWStr.ljust(3),
            rlyStateKAdcHWStr.ljust(3),
            instStateDclActLdHWStr.ljust(3),
            instStateDclResLdHWStr.ljust(3),
            instStatePmuHWStr.ljust(3),
            gndDgsHWStr.ljust(3),
            monOeHWStr.ljust(3),
            monShiftHWStr.ljust(10),
            monScaleHWStr.ljust(10),
            selVposHWStr.ljust(8),
            selVnegHWStr.ljust(8),
            selDiagHWStr.ljust(3),
            selFbHWStr.ljust(8),
            iRxHWStr.ljust(4),
            iEnHWStr.ljust(3),
            cpuEnHWStr.ljust(3),
            BPCapEnStr.ljust(3),
            LoadBPStr.ljust(4),
            fv0HWStr.ljust(7),
            iohIsinkHWStr.ljust(7),
            iolIsourceHWStr.ljust(8),
            'X'.ljust(6),
            'X'.ljust(1),
            'X'.ljust(1),
            'X'.ljust(1),
            CVHHWStr.ljust(6),
            'X'.ljust(6),
            'X'.ljust(1),
            'X'.ljust(1),
            'X'.ljust(1),
            CVLHWStr.ljust(5),
            cmphStr.ljust(3),
            cmplStr.ljust(3),
            'X'.ljust(3),
            'X'.ljust(3),
            extForceHWStr.ljust(3),
            extSenseHWStr.ljust(3))))
            
        # per8 option
        if (per8): 
            cnt = 0
            past8 = False
            extendsBounds = False
            for tempPin in pins:
                if tempPin.name == pin.name and tempPin.site == pin.site and tempPin.slot == pin.slot:
                    matchingPin = cnt
                    break
                cnt = cnt + 1
            if matchingPin+1 > len(pins)-1:
                extendsBounds = True
            try: 
                if ((int(pins[matchingPin+1].name[1:])-1) // 8) > ((int(pin.name[1:])-1) // 8):
                    past8 = True
            except:
                pass
            if past8 or extendsBounds:
                print("    -----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
                printPer8Header()
                                
                # get Per8 Pin Range
                pinRange = "p" + str(((int(pin.name[1:])-1)//8)*8+1) + "-p" + str(((int(pin.name[1:])-1)//8)*8+8)
                
                # get CPU-Mon-OE
                #              pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                cpuMonOEPer8 = pmu_rd(reg,       1,        1,         0,             0,    0,          0,            0,            0x1)
                cpuMonOEPer8Str = hex(cpuMonOEPer8)
                
                # get Sel-Mon-OE
                #              pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                selMonOEPer8 = pmu_rd(reg,       1,        1,         0,             0,    0,          0,            1,            0x1)
                selMonOEPer8Str = hex(selMonOEPer8)
                
                # get CPU-Sel-Mon
                #               pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                cpuSelMonPer8 = pmu_rd(reg,       1,        1,         0,             0,    0,          0,            3,            0x7)
                cpuSelMonPer8Str = hex(cpuSelMonPer8)
                
                # get Sel-Mon-Sel
                #               pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                selMonSelPer8 = pmu_rd(reg,       1,        1,         0,             0,    0,          0,            7,            0x1)
                selMonSelPer8Str = hex(selMonSelPer8)
                
                # get CPU-TJ-OE
                #             pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                cpuTJOEPer8 = pmu_rd(reg,       1,        1,         0,             0,    0,          0,            9,            0x1)
                cpuTJOEPer8Str = hex(cpuTJOEPer8)
                
                # get Sel-TJ-OE 
                #             pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                selTJOEPer8 = pmu_rd(reg,       1,        1,         0,             0,    0,          0,            0,            0x1)
                selTJOEPer8Str = hex(selTJOEPer8)
                
                # get Vmid
                #          pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                vmidPer8 = pmu_rd(reg,       1,        1,         0,             2,    0,          0,            0,            0xF)
                vmidPer8Str = hex(vmidPer8)

                # get DAC-N
                #          pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                DACNPer8 = pmu_rd(reg,       1,        1,         0,             3,    0,          0,            8,            0x7F)
                DACNPer8Str = hex(DACNPer8)

                # get DAC-P
                #          pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                DACPPer8 = pmu_rd(reg,       1,        1,         0,             3,    0,          0,            0,            0x7F)
                DACPPer8Str = hex(DACPPer8)
                
                # get D15-Cal
                #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                d15CalPer8 = pmu_rd(reg,       1,        1,         0,             5,    0,          0,            0,           0x3F)
                d15CalPer8Str = hex(d15CalPer8)
                
                # get D14-Cal
                #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                d14CalPer8 = pmu_rd(reg,       1,        1,         0,             5,    0,          0,            7,           0x1F)
                d14CalPer8Str = hex(d14CalPer8)
                
                # get D13-Cal
                #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                d13CalPer8 = pmu_rd(reg,       1,        1,         0,             6,    0,          0,            0,            0xF)
                d13CalPer8Str = hex(d13CalPer8)
                
                # get D12-Cal
                #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                d12CalPer8 = pmu_rd(reg,       1,        1,         0,             6,    0,          0,            5,            0x7)
                d12CalPer8Str = hex(d12CalPer8)
                
                # get D11-Cal
                #            pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                d11CalPer8 = pmu_rd(reg,       1,        1,         0,             6,    0,          0,            9,            0x3)
                d11CalPer8Str = hex(d11CalPer8)

                # get DAC LSB CAL En
                #                 pmu_rd(reg, reg_bit, cent_bit, chan_addr, resource_addr, data, dac_addr=0, bit_rshift=0, expmask=0xFFFF):
                DacLSBCalEnPer8 = pmu_rd(reg,       1,        1,         0,             4,    0,          0,            0,            0x1)
                DacLSBCalEnPer8Str = hex(DacLSBCalEnPer8)

                # format and output each pin values for each row
                print(("    %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s %s" % (
                    pinRange.ljust(9),
                    cpuMonOEPer8Str.ljust(3),
                    selMonOEPer8Str.ljust(3),
                    cpuSelMonPer8Str.ljust(3),
                    selMonSelPer8Str.ljust(3),
                    cpuTJOEPer8Str.ljust(3),
                    selTJOEPer8Str.ljust(3),
                    vmidPer8Str.ljust(3),
                    d15CalPer8Str.ljust(4),
                    d14CalPer8Str.ljust(4),
                    d13CalPer8Str.ljust(3),
                    d12CalPer8Str.ljust(3),
                    d11CalPer8Str.ljust(3),
                    DACNPer8Str.ljust(5),
                    DACPPer8Str.ljust(5),
                    DacLSBCalEnPer8Str.ljust(3))))
        
            
            if past8:
                print("    ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
                printDumperHeader()
            if extendsBounds:
                print()
    pass
    
################################################################################
def __init__():
    registry['help']['commands']['connectStateAnalog'] = """
    connectStateAnalog [options]  -  Displays connect states of Unison input conditions and actual HW internal configurations.
        --pin(s)  =  List of pins       - filters or generates pins
        --site(s) =  List of sites      - filters or generates pins for specific sites using list of pins
            --sites=first:step:last[,first:step:last]*
        --slot(s) =  List of slots      - filters or generates pins for specific slots using list of pins
            --slots=first:step:last[,first:step:last]*
        --seg(s)  =  List of segments   - filters or generates pins for specific segs  using list of pins
            --segs=first:step:last[,first:step:last]*
        per8  - Displays the per8 information.

    """
    registry['commands']['connectStateAnalog'] = connectStateAnalog, 'Displays connect states of Unison input conditions and actual HW internal configurations'
    
__init__()
################################################################################
#
