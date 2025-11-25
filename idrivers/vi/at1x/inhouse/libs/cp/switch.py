#!/usr/bin/python3
import sys, os, time

from time import sleep
from  ..generic.utils import mem32, clamp, dump, nohup, feng, ltoa, scale, rdict
from ..generic.registry import registry
from  .regfile import regfile
from  .tbus import CHEZ, isSim
from  .pins import Pins
from  .params import Params
from  .mem import *
from  .parser import dispatch
import numpy as np
import matplotlib.pyplot as plt
import warnings
import numpy as np
import random
import math
import shlex


################################################################################
#
class SETTLE_TIME(mem32):
    def __init__(self, slot, seg, pin):
        super(SETTLE_TIME, self).__init__(size = 30)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(CHEZ.SW_SETTLE_TIME_P, addr)
        data = reg.read(CHEZ.SW_SETTLE_TIME, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(CHEZ.SW_SETTLE_TIME_P, addr)
        reg.write(CHEZ.SW_SETTLE_TIME, data)

class RCLOAD:
    """
   rcload                      - Displays LIN/CAN rcload values
"""

    @staticmethod
    def dispatch(params):
        if len(params['args']) >1: RCLOAD.rcload(params)
        RCLOAD.dump(params)
    
    @staticmethod
    def rcload(params):
        for arg in params['args'][1:]:
            value = int(arg)
            for pin in params.pins:
                reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                if value == 0:  reg.poke(CHEZ.SW_CAN_RCLOAD, CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_WE | (0<<CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_OFFSET));
                if value == 0:  reg.poke(CHEZ.SW_CAN_RCLOAD, CHEZ.SW_CAN_RCLOAD_CAN_CLOAD_WE | (0<<CHEZ.SW_CAN_RCLOAD_CAN_CLOAD_OFFSET));
                
                if value == 45: reg.poke(CHEZ.SW_CAN_RCLOAD, CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_WE | (1<<CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_OFFSET));
                if value == 60: reg.poke(CHEZ.SW_CAN_RCLOAD, CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_WE | (2<<CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_OFFSET));
                if value == 100: reg.poke(CHEZ.SW_CAN_RCLOAD, CHEZ.SW_CAN_RCLOAD_CAN_CLOAD_WE | (1<<CHEZ.SW_CAN_RCLOAD_CAN_CLOAD_OFFSET));
                
                if value == 1: reg.poke(CHEZ.SW_LIN_RCLOAD, CHEZ.SW_LIN_RCLOAD_LIN_CLOAD_WE | (0<<CHEZ.SW_LIN_RCLOAD_LIN_CLOAD_OFFSET));
                if value == 10: reg.poke(CHEZ.SW_LIN_RCLOAD, CHEZ.SW_LIN_RCLOAD_LIN_CLOAD_WE | (1<<CHEZ.SW_LIN_RCLOAD_LIN_CLOAD_OFFSET));
                if value == 500: reg.poke(CHEZ.SW_LIN_RCLOAD, CHEZ.SW_LIN_RCLOAD_LIN_RLOAD_WE | (0<<CHEZ.SW_LIN_RCLOAD_LIN_RLOAD_OFFSET));
                if value == 1000: reg.poke(CHEZ.SW_LIN_RCLOAD, CHEZ.SW_LIN_RCLOAD_LIN_RLOAD_WE | (1<<CHEZ.SW_LIN_RCLOAD_LIN_RLOAD_OFFSET));
    
    @staticmethod
    def dump(params):

        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[1] + 1))
        tab = " "*4
        
        format = '%s%*s%4s %*s'+'%10s%10s%10s%10s'
        print()
        print(format % (tab, nameLen, "Pin", "Site", resLen, "Resource",'CAN_CLOAD', 'CAN_RLOAD','LIN_CLOAD', 'LIN_RLOAD'))
        print(format % (tab, nameLen, "-"*(abs(nameLen) - 1), "----", resLen, "-"*(abs(resLen) - 1),'---------', '---------','---------', '---------'))
        
        for pin in params.pins:
            reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
            SW_CAN_RCLOAD = reg.peek(CHEZ.SW_CAN_RCLOAD)
            FIELD_CAN_CLOAD = (SW_CAN_RCLOAD & CHEZ.SW_CAN_RCLOAD_CAN_CLOAD) >> CHEZ.SW_CAN_RCLOAD_CAN_CLOAD_OFFSET
            FIELD_CAN_RLOAD = (SW_CAN_RCLOAD & CHEZ.SW_CAN_RCLOAD_CAN_RLOAD) >> CHEZ.SW_CAN_RCLOAD_CAN_RLOAD_OFFSET
            
            SW_LIN_RCLOAD = reg.peek(CHEZ.SW_LIN_RCLOAD)
            FIELD_LIN_CLOAD = (SW_LIN_RCLOAD & CHEZ.SW_LIN_RCLOAD_LIN_CLOAD) >> CHEZ.SW_LIN_RCLOAD_LIN_CLOAD_OFFSET
            FIELD_LIN_RLOAD = (SW_LIN_RCLOAD & CHEZ.SW_LIN_RCLOAD_LIN_RLOAD) >> CHEZ.SW_LIN_RCLOAD_LIN_RLOAD_OFFSET
            
            print(format % (tab, nameLen, pin.name, "%d" % pin.site, resLen , pin.resourceName, ["-", "100 pF","-","-"][FIELD_CAN_CLOAD],["-", "45 ohm","60 ohm","-"][FIELD_CAN_RLOAD], ["1 nF","10 nF","-","-"][FIELD_LIN_CLOAD], ["500 ohm","1000 ohm","-","-"][FIELD_LIN_RLOAD]))



################################################################################
#
class SwitchControl:
    """
   switch --dump               - Displays state of SW_DUT_CONNECT DBG_CHSW_STATE registers
   switch --connect=<arg>      - Connects one or more of following sub-systems: DUT_SAFE, MATRIX_DC, MATRIX_DIGITAL, DIGITAL_CAN, DIGITAL_LIN,TMU_WFMS, VI_DISCHARGE, VI_TRANSIENT, VI_BDMS
   switch --disconnect=<arg>   - Disconnects one or more of following sub-systems: DUT_SAFE, MATRIX_DC, MATRIX_DIGITAL, DIGITAL_CAN, DIGITAL_LIN,TMU_WFMS, VI_DISCHARGE, VI_TRANSIENT, VI_BDMS
   switch --open=<arg>         - Opens one or more of following relays: LDR,DIG, VI, K_AC, K_DC, WFMS,HV_TERM, HV_TERM_500, HV_TERM_10NF, BDMS_LV,BDMS, TRANSIENT, 180R_DIFF, 60R_DIFF, 100C_DIFF
   switch --close=<arg>        - Closes one or more of following relays: LDR,DIG, VI, K_AC, K_DC, WFMS,HV_TERM, HV_TERM_500, HV_TERM_10NF, BDMS_LV,BDMS, TRANSIENT, 180R_DIFF, 60R_DIFF, 100C_DIFF   
   switch --opts=settle-time   - Displays switches open/close time   
   
   Note: given in the same command options --dump, --connect, --disconnect, --open, and --close are executed in the following order:
        --connect 
        --disconnect
        --close
        --open
        --dump
"""
    
    
    @staticmethod
    def dispatch(params):
        if params['opts'] and "settle-time" in params['opts']:
            SwitchControl.settleTime(params)
        else:       
            if "--connect" in params["options"] or "--disconnect" in params["options"] or "--open" in params["options"] or "--close" in params["options"]: 
                SwitchControl.connect(params);
            if "--test" in params["options"]:       
                try: 
                    TEST.run(params)
                except:
                    pass    
            if registry['model']:
                if params["format"] == '1': SwitchControl.dump1(params);
                elif params["format"] == '3': SwitchControl.dump3(params);
                else: SwitchControl.dump2(params);     
            else:
                if params["format"] == '2': SwitchControl.dump2(params);
                elif params["format"] == '3': SwitchControl.dump3(params);
                else: SwitchControl.dump1(params);   
     
#            SwitchControl.dump2(params);

    @staticmethod        
    def settleTime(params):
        channels = []
        uniqPins = Pins()
        for pin in params.pins:
            channel = (pin.slot, pin.seg, pin.channel / 16)
            if channel not in channels:
                channels.append(channel)
                uniqPins.append(pin)

        pins = uniqPins
        
        tab = " "*4       
        switchName = ['100C_DIFF', '180R_DIFF', '60R_DIFF', 'BDMS', 'BDMS_LV', 'DIG', 'HV_TERM', 'HV_TERM_10NF', 'HV_TERM_500', 'K_AC', 'K_DC', 'LDR', 'TRANSIENT', 'VI', 'WFMS']
        for pin in pins:
            print("Slot = %d, Seg = %d" % (pin.slot, pin.seg)) 
            mem = SETTLE_TIME(pin.slot, pin.seg, pin.channel).read(0, 30)
            format =  "%s%14s%15s%15s"
            print(format  % (tab, "Switch", 'Close Time', 'Open Time'))
            print(format  % (tab, "------", '----------', '---------'))
            for switchNo  in range(15):
                if 'raw' == params['format']:
                    print(format % (tab , switchName[switchNo], "0x%08x" % mem[2*switchNo+0],"0x%08x" % mem[2*switchNo+1],))
                else:     
                    print(format % (tab , switchName[switchNo], feng(mem[2*switchNo+0]*10e-6,format = '{0:%d.%df}' % (12, 3), unit = 's'), feng(mem[2*switchNo+1]*10e-6,format = '{0:%d.%df}' % (12, 3), unit = 's'))) 
            print() 
     
    @staticmethod        
    def BDMS(pins, state = "on"):
        if state == 'on':
            for pin in pins:
                reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_BDMS_LV_WE | CHEZ.DBG_CHSW_STATE_BDMS_LV)
                time.sleep(0.002)   
            for pin in pins:
                reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_BDMS_WE | CHEZ.DBG_CHSW_STATE_BDMS)
        else:
            for pin in pins:
                reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_BDMS_WE)   
            
    
    @staticmethod
    def BDMS_LV(pins, state = "on"):
        if state == 'on':
            for pin in pins:
                reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_BDMS_LV_WE | CHEZ.DBG_CHSW_STATE_BDMS_LV)
        else:   
            for pin in pins:
                reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_BDMS_WE)
           
            time.sleep(0.002)   
            for pin in pins:
                reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_BDMS_LV_WE)

    @staticmethod                     
    def K_AC(pins, state = "on"):
        WE = CHEZ.DBG_CHSW_STATE_CAL_WE| CHEZ.DBG_CHSW_STATE_DIG_WE | CHEZ.DBG_CHSW_STATE_VI_WE | CHEZ.DBG_CHSW_STATE_WFMS_WE | CHEZ.DBG_CHSW_STATE_HV_TERM_WE | CHEZ.DBG_CHSW_STATE_TRANSIENT_WE | CHEZ.DBG_CHSW_STATE_180R_DIFF_WE | CHEZ.DBG_CHSW_STATE_60R_DIFF_WE | CHEZ.DBG_CHSW_STATE_100C_DIFF_WE
       
        for pin in pins:
            reg  = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
            temp = reg.peek(CHEZ.DBG_CHSW_STATE)
            reg.poke(CHEZ.DBG_CHSW_STATE, WE)
            
            if temp & CHEZ.DBG_CHSW_STATE_BDMS: SwitchControl.BDMS([pin], 'off')
            if temp & CHEZ.DBG_CHSW_STATE_BDMS_LV: SwitchControl.BDMS_LV([pin], 'off')
            time.sleep(0.002)
            
            if state == 'on': 
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_K_AC_WE |CHEZ.DBG_CHSW_STATE_K_AC)
                time.sleep(0.002)
                if temp & CHEZ.DBG_CHSW_STATE_BDMS: SwitchControl.BDMS([pin], 'on')
                if temp & CHEZ.DBG_CHSW_STATE_BDMS_LV: SwitchControl.BDMS_LV([pin], 'on')
            else:    
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_K_AC_WE)
                time.sleep(0.002)
                if temp & CHEZ.DBG_CHSW_STATE_BDMS: SwitchControl.BDMS([pin], 'on')
                if temp & CHEZ.DBG_CHSW_STATE_BDMS_LV: SwitchControl.BDMS_LV([pin], 'on')

            reg.poke(CHEZ.DBG_CHSW_STATE, WE | temp)    
            
    @staticmethod                     
    def K_DC(pins, state = "on"):
        WE =  CHEZ.DBG_CHSW_STATE_VI_WE | CHEZ.DBG_CHSW_STATE_CAL_WE 
       
        for pin in pins:
            reg  = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
            temp = reg.peek(CHEZ.DBG_CHSW_STATE)
            reg.poke(CHEZ.DBG_CHSW_STATE, WE)
            time.sleep(0.002)
            
            if state == 'on': 
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_K_DC_WE |CHEZ.DBG_CHSW_STATE_K_DC)
                time.sleep(0.002)
                
            else:    
                reg.poke(CHEZ.DBG_CHSW_STATE, CHEZ.DBG_CHSW_STATE_K_DC_WE)
                time.sleep(0.002)

            reg.poke(CHEZ.DBG_CHSW_STATE, WE | temp)            
                

    @staticmethod        
    def connect(params):
        regVal = 0       
       
        flags = rdict()
        
        if "--connect" in params["options"]:
            for arg in params["connect"].split(','):
                flags[arg.upper()] = 1;
        if "--disconnect" in params["options"]:
            for arg in params["disconnect"].split(','):
                flags[arg.upper()] = 0;
      
        for key in flags:        
            if key not in ["DUT_SAFE" , "MATRIX_DC", "MATRIX_DIGITAL", "DIGITAL_CAN", "DIGITAL_LIN", "TMU_WFMS", "VI_DISCHARGE", "VI_TRANSIENT", "VI_BDMS"]:
                print("Unsupported sub-system: '%s'." % key)
                return

        for key in flags:
            if key == "DUT_SAFE":       regVal |= CHEZ.SW_DUT_CONNECT_DUT_SAFE_WE | (CHEZ.SW_DUT_CONNECT_DUT_SAFE * flags[key])
            if key == "MATRIX_DC":      regVal |= CHEZ.SW_DUT_CONNECT_MATRIX_DC_WE | (CHEZ.SW_DUT_CONNECT_MATRIX_DC * flags[key])
            if key == "MATRIX_DIGITAL": regVal |= CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL_WE | (CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL * flags[key])
            if key == "DIGITAL_CAN":    regVal |= CHEZ.SW_DUT_CONNECT_DIGITAL_CAN_WE | (CHEZ.SW_DUT_CONNECT_DIGITAL_CAN * flags[key])
            if key == "DIGITAL_LIN":    regVal |= CHEZ.SW_DUT_CONNECT_DIGITAL_LIN_WE | (CHEZ.SW_DUT_CONNECT_DIGITAL_LIN * flags[key])  
            if key == "TMU_WFMS":       regVal |= CHEZ.SW_DUT_CONNECT_TMU_WFMS_WE | (CHEZ.SW_DUT_CONNECT_TMU_WFMS * flags[key])
            if key == "VI_DISCHARGE":   regVal |= CHEZ.SW_DUT_CONNECT_VI_DISCHARGE_WE | (CHEZ.SW_DUT_CONNECT_VI_DISCHARGE * flags[key])
            if key == "VI_TRANSIENT":   regVal |= CHEZ.SW_DUT_CONNECT_VI_TRANSIENT_WE | (CHEZ.SW_DUT_CONNECT_VI_TRANSIENT * flags[key])
            if key == "VI_BDMS":        regVal |= CHEZ.SW_DUT_CONNECT_VI_BDMS_WE | (CHEZ.SW_DUT_CONNECT_VI_BDMS * flags[key])
        for pin in params.pins:
            reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
            reg.poke(CHEZ.SW_DUT_CONNECT, regVal)
        
        
        regVal = 0   
        flags = rdict()
        if "--close" in params["options"]:
            for arg in params["close"].split(','):
                flags[arg.upper()] = 1;
        if "--open" in params["options"]:
            for arg in params["open"].split(','):
                flags[arg.upper()] = 0;
      
        for key in flags:        
            if key not in ["LDR", "DIG", "VI", "K_AC", "K_DC", "WFMS", "HV_TERM", "HV_TERM_500", "HV_TERM_10NF", "BDMS_LV", "BDMS", "TRANSIENT","CAL", "180R_DIFF", "60R_DIFF", "100C_DIFF"]:
                print("Unlnown switch '%s'." % key)
                return
            
        if "--open" in params["options"] or "--close" in params["options"]:     

            for key in flags:
                if key == "LDR"          : regVal |= CHEZ.DBG_CHSW_STATE_LDR_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_LDR)
                if key == "DIG"          : regVal |= CHEZ.DBG_CHSW_STATE_DIG_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_DIG)
                if key == "VI"           : regVal |= CHEZ.DBG_CHSW_STATE_VI_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_VI)
                if key == "WFMS"         : regVal |= CHEZ.DBG_CHSW_STATE_WFMS_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_WFMS)
                if key == "HV_TERM"      : regVal |= CHEZ.DBG_CHSW_STATE_HV_TERM_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_HV_TERM)
                if key == "HV_TERM_500"  : regVal |= CHEZ.DBG_CHSW_STATE_HV_TERM_500_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_HV_TERM_500)
                if key == "HV_TERM_10NF" : regVal |= CHEZ.DBG_CHSW_STATE_HV_TERM_10NF_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_HV_TERM_10NF)
                if key == "TRANSIENT"    : regVal |= CHEZ.DBG_CHSW_STATE_TRANSIENT_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_TRANSIENT)
                if key == "CAL"          : regVal |= CHEZ.DBG_CHSW_STATE_CAL_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_CAL)
                if key == "180R_DIFF"    : regVal |= CHEZ.DBG_CHSW_STATE_180R_DIFF_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_180R_DIFF)
                if key == "60R_DIFF"     : regVal |= CHEZ.DBG_CHSW_STATE_60R_DIFF_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_60R_DIFF)
                if key == "100C_DIFF"    : regVal |= CHEZ.DBG_CHSW_STATE_100C_DIFF_WE | (flags[key] * CHEZ.DBG_CHSW_STATE_100C_DIFF)
            
                for pin in params.pins:
                    reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
                    reg.poke(CHEZ.DBG_CHSW_STATE, regVal)
        
        if "--open" in params["options"] or "--close" in params["options"]:     
            for key in flags:            
                onoff = ["off", "on"][flags[key]]
                if key == "K_AC": SwitchControl.K_AC(params.pins, onoff)
                if key == "K_DC": SwitchControl.K_DC(params.pins, onoff)
                if key == "BDMS": SwitchControl.BDMS(params.pins, onoff)
                if key == "BDMS_LV" : SwitchControl.BDMS_LV(params.pins, onoff)
                            
    @staticmethod
    def dump1(params):

        format = '%s%*s%4s %*s' + '%3s%5s%3s%8s%4s%4s%4s%10s%10s%3s' + '%3s' + '%4s%4s%4s%5s%5s%5s%5s%7s%5s%4s%5s%10s%4s%7s%6s%6s';

        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[1] + 1))
        tab = " "*4
      
        print("""
  Abbreviations
    *       - INVALID,         LIN       - DIGITAL_LIN   | LDR  - LDR,   WFMS   - WFMS,          BDMS      - BDMS,       100pF     - 100C_DIFF        
    SAFE    - DUT_SAFE,        TMU       - TMU_WFMS      | DIG  - DIG,   TERM   - HV_TERM,       TRANSIENT - TRANSIENT
    DC      - MATRIX_DC,       DISCHARGE - VI_DISCHARGE  | VI   - VI,    500ohm - HV_TERM_500,   CAL       - CAL
    DIGITAL - MATRIX_DIGITAL,  TRANSIENT - VI_TRANSIENT  | K_AC - K_AC,  10nF   - HV_TERM_10NF,  180ohm    - 180R_DIFF
    CAN     - DIGITAL_CAN,     VI        - VI_BDMS       | K_DC - K_DC,  LV     - BDMS_LV,       60ohm     - 60R_DIFF 
         """)                                                            
                     
        print(format % (tab, nameLen, "Pin", "Site", resLen, "Resource", '  ', 'SAFE', 'DC', 'DIGITAL', 'CAN', 'LIN', 'TMU', 'DISCHARGE', 'TRANSIENT', 'VI', '|', 'LDR', 'DIG', 'VI', 'K_AC', 'K_DC', 'WFMS', 'TERM', '500ohm', '10nF', 'LV', 'BDMS', 'TRANSIENT','CAL', '180ohm', '60ohm', '100pF')) 
        print(format % (tab, nameLen, "-"*(abs(nameLen) - 1), "----", resLen, "-"*(abs(resLen) - 1), '', '----', '--', '-------', '---', '---', '---', '---------', '---------', '--', '+', '---', '---', '--', '----', '----', '----', '----', '------', '----', '--', '----', '---------','---' ,'------', '-----', '-----'))

        for pin in params.pins:
            reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
            DBG_CHSW_STATE = reg.peek(CHEZ.DBG_CHSW_STATE)
            SW_DUT_CONNECT = reg.peek(CHEZ.SW_DUT_CONNECT)
            
            FIELD_LDR = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_LDR) >> CHEZ.DBG_CHSW_STATE_LDR_OFFSET
            FIELD_DIG = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_DIG) >> CHEZ.DBG_CHSW_STATE_DIG_OFFSET
            FIELD_VI = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_VI) >> CHEZ.DBG_CHSW_STATE_VI_OFFSET
            FIELD_K_AC = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_AC) >> CHEZ.DBG_CHSW_STATE_K_AC_OFFSET
            FIELD_K_DC = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_DC) >> CHEZ.DBG_CHSW_STATE_K_DC_OFFSET
            FIELD_WFMS = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_WFMS) >> CHEZ.DBG_CHSW_STATE_WFMS_OFFSET
            FIELD_HV_TERM = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM) >> CHEZ.DBG_CHSW_STATE_HV_TERM_OFFSET
            FIELD_HV_TERM_500 = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_500) >> CHEZ.DBG_CHSW_STATE_HV_TERM_500_OFFSET
            FIELD_HV_TERM_10NF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_10NF) >> CHEZ.DBG_CHSW_STATE_HV_TERM_10NF_OFFSET
            FIELD_BDMS_LV = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS_LV) >> CHEZ.DBG_CHSW_STATE_BDMS_LV_OFFSET
            FIELD_BDMS = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS) >> CHEZ.DBG_CHSW_STATE_BDMS_OFFSET
            FIELD_TRANSIENT = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_TRANSIENT) >> CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET
            FIELD_CAL = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_CAL) >> CHEZ.DBG_CHSW_STATE_CAL_OFFSET
            FIELD_180R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_180R_DIFF) >> CHEZ.DBG_CHSW_STATE_180R_DIFF_OFFSET
            FIELD_60R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_60R_DIFF) >> CHEZ.DBG_CHSW_STATE_60R_DIFF_OFFSET
            FIELD_100C_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_100C_DIFF) >> CHEZ.DBG_CHSW_STATE_100C_DIFF_OFFSET
            
            FIELD_BUSY = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_BUSY) >> CHEZ.SW_DUT_CONNECT_BUSY_OFFSET
            FIELD_INVALID = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_INVALID) >> CHEZ.SW_DUT_CONNECT_INVALID_OFFSET
            FIELD_DUT_SAFE = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DUT_SAFE) >> CHEZ.SW_DUT_CONNECT_DUT_SAFE_OFFSET
            FIELD_MATRIX_DC = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DC) >> CHEZ.SW_DUT_CONNECT_MATRIX_DC_OFFSET
            FIELD_MATRIX_DIGITAL = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL) >> CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL_OFFSET
            FIELD_DIGITAL_CAN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_CAN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_CAN_OFFSET
            FIELD_DIGITAL_LIN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_LIN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_LIN_OFFSET
            FIELD_TMU_WFMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_TMU_WFMS) >> CHEZ.SW_DUT_CONNECT_TMU_WFMS_OFFSET
            FIELD_VI_DISCHARGE = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_DISCHARGE) >> CHEZ.SW_DUT_CONNECT_VI_DISCHARGE_OFFSET
            FIELD_VI_TRANSIENT = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_TRANSIENT) >> CHEZ.SW_DUT_CONNECT_VI_TRANSIENT_OFFSET
            FIELD_VI_BDMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_BDMS) >> CHEZ.SW_DUT_CONNECT_VI_BDMS_OFFSET
    
    
            print(format % (tab, nameLen, pin.name, "%d" % pin.site, resLen , pin.resourceName,
                            ['', '*'][FIELD_INVALID], ltoa(FIELD_DUT_SAFE)[-1:], ltoa(FIELD_MATRIX_DC)[-1:], ltoa(FIELD_MATRIX_DIGITAL)[-1:], ltoa(FIELD_DIGITAL_CAN)[-1:], ltoa(FIELD_DIGITAL_LIN)[-1:], ltoa(FIELD_TMU_WFMS)[-1:], ltoa(FIELD_VI_DISCHARGE)[-1:], ltoa(FIELD_VI_TRANSIENT)[-1:], ltoa(FIELD_VI_BDMS)[-1:],
                            '|',
                            ltoa(FIELD_LDR)[-1:], ltoa(FIELD_DIG)[-1:], ltoa(FIELD_VI)[-1:], ltoa(FIELD_K_AC)[-1:], ltoa(FIELD_K_DC)[-1:], ltoa(FIELD_WFMS)[-1:], ltoa(FIELD_HV_TERM)[-1:], ltoa(FIELD_HV_TERM_500)[-1:], ltoa(FIELD_HV_TERM_10NF)[-1:], ltoa(FIELD_BDMS_LV)[-1:], ltoa(FIELD_BDMS)[-1:], ltoa(FIELD_TRANSIENT)[-1:], ltoa(FIELD_CAL)[-1:], ltoa(FIELD_180R_DIFF)[-1:], ltoa(FIELD_60R_DIFF)[-1:], ltoa(FIELD_100C_DIFF)[-1:]
                            ))
    
    @staticmethod        
    def dump2(params):
        a = rdict()
        for pin in params.pins:
            a[pin]['SW_DUT_CONNECT']=[];
            a[pin]['DBG_CHSW_STATE']=[];
            
            reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
            DBG_CHSW_STATE = reg.peek(CHEZ.DBG_CHSW_STATE)
            SW_DUT_CONNECT = reg.peek(CHEZ.SW_DUT_CONNECT)
            
            FIELD_LDR          = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_LDR) >> CHEZ.DBG_CHSW_STATE_LDR_OFFSET
            FIELD_DIG          = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_DIG) >> CHEZ.DBG_CHSW_STATE_DIG_OFFSET
            FIELD_VI           = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_VI) >> CHEZ.DBG_CHSW_STATE_VI_OFFSET
            FIELD_K_AC         = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_AC) >> CHEZ.DBG_CHSW_STATE_K_AC_OFFSET
            FIELD_K_DC         = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_DC) >> CHEZ.DBG_CHSW_STATE_K_DC_OFFSET
            FIELD_WFMS         = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_WFMS) >> CHEZ.DBG_CHSW_STATE_WFMS_OFFSET
            FIELD_HV_TERM      = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM) >> CHEZ.DBG_CHSW_STATE_HV_TERM_OFFSET
            FIELD_HV_TERM_500 = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_500) >> CHEZ.DBG_CHSW_STATE_HV_TERM_500_OFFSET
            FIELD_HV_TERM_10NF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_10NF) >> CHEZ.DBG_CHSW_STATE_HV_TERM_10NF_OFFSET
            FIELD_BDMS_LV = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS_LV) >> CHEZ.DBG_CHSW_STATE_BDMS_LV_OFFSET
            FIELD_BDMS = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS) >> CHEZ.DBG_CHSW_STATE_BDMS_OFFSET
            FIELD_TRANSIENT = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_TRANSIENT) >> CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET
            FIELD_CAL = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_CAL) >> CHEZ.DBG_CHSW_STATE_CAL_OFFSET
            FIELD_180R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_180R_DIFF) >> CHEZ.DBG_CHSW_STATE_180R_DIFF_OFFSET
            FIELD_60R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_60R_DIFF) >> CHEZ.DBG_CHSW_STATE_60R_DIFF_OFFSET
            FIELD_100C_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_100C_DIFF) >> CHEZ.DBG_CHSW_STATE_100C_DIFF_OFFSET

            if (FIELD_LDR): a[pin]['DBG_CHSW_STATE'].append('LDR');
            if (FIELD_DIG): a[pin]['DBG_CHSW_STATE'].append('DIG');
            if (FIELD_VI): a[pin]['DBG_CHSW_STATE'].append('VI');
            if (FIELD_K_AC): a[pin]['DBG_CHSW_STATE'].append('K_AC');
            if (FIELD_K_DC): a[pin]['DBG_CHSW_STATE'].append('K_DC');
            if (FIELD_WFMS): a[pin]['DBG_CHSW_STATE'].append('WFMS');
            if (FIELD_HV_TERM): a[pin]['DBG_CHSW_STATE'].append('HV_TERM');
            if (FIELD_HV_TERM_500): a[pin]['DBG_CHSW_STATE'].append('HV_TERM_500');
            if (FIELD_HV_TERM_10NF): a[pin]['DBG_CHSW_STATE'].append('HV_TERM_10NF');
            if (FIELD_BDMS_LV): a[pin]['DBG_CHSW_STATE'].append('BDMS_LV');
            if (FIELD_BDMS): a[pin]['DBG_CHSW_STATE'].append('BDMS');
            if (FIELD_TRANSIENT): a[pin]['DBG_CHSW_STATE'].append('TRANSIENT');
            if (FIELD_CAL): a[pin]['DBG_CHSW_STATE'].append('CAL');
            if (FIELD_180R_DIFF): a[pin]['DBG_CHSW_STATE'].append('180R_DIFF');
            if (FIELD_60R_DIFF): a[pin]['DBG_CHSW_STATE'].append('60R_DIFF');
            if (FIELD_100C_DIFF): a[pin]['DBG_CHSW_STATE'].append('100C_DIFF');
            
            
            FIELD_BUSY           = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_BUSY) >> CHEZ.SW_DUT_CONNECT_BUSY_OFFSET
            FIELD_INVALID        = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_INVALID) >> CHEZ.SW_DUT_CONNECT_INVALID_OFFSET
            FIELD_DUT_SAFE       = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DUT_SAFE) >> CHEZ.SW_DUT_CONNECT_DUT_SAFE_OFFSET
            FIELD_MATRIX_DC      = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DC) >> CHEZ.SW_DUT_CONNECT_MATRIX_DC_OFFSET
            FIELD_MATRIX_DIGITAL = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL) >> CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL_OFFSET
            FIELD_DIGITAL_CAN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_CAN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_CAN_OFFSET
            FIELD_DIGITAL_LIN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_LIN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_LIN_OFFSET
            FIELD_TMU_WFMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_TMU_WFMS) >> CHEZ.SW_DUT_CONNECT_TMU_WFMS_OFFSET
            FIELD_VI_DISCHARGE = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_DISCHARGE) >> CHEZ.SW_DUT_CONNECT_VI_DISCHARGE_OFFSET
            FIELD_VI_TRANSIENT = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_TRANSIENT) >> CHEZ.SW_DUT_CONNECT_VI_TRANSIENT_OFFSET
            FIELD_VI_BDMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_BDMS) >> CHEZ.SW_DUT_CONNECT_VI_BDMS_OFFSET
              
            
            if (FIELD_BUSY           ): a[pin]['SW_DUT_CONNECT'].append('BUSY')         
            if (FIELD_INVALID        ): a[pin]['SW_DUT_CONNECT'].append('INVALID')       
            if (FIELD_DUT_SAFE       ): a[pin]['SW_DUT_CONNECT'].append('DUT_SAFE')      
            if (FIELD_MATRIX_DC      ): a[pin]['SW_DUT_CONNECT'].append('MATRIX_DC')     
            if (FIELD_MATRIX_DIGITAL ): a[pin]['SW_DUT_CONNECT'].append('MATRIX_DIGITAL')
            if (FIELD_DIGITAL_CAN    ): a[pin]['SW_DUT_CONNECT'].append('DIGITAL_CAN')   
            if (FIELD_DIGITAL_LIN    ): a[pin]['SW_DUT_CONNECT'].append('DIGITAL_LIN')   
            if (FIELD_TMU_WFMS       ): a[pin]['SW_DUT_CONNECT'].append('TMU_WFMS')      
            if (FIELD_VI_DISCHARGE   ): a[pin]['SW_DUT_CONNECT'].append('VI_DISCHARGE')  
            if (FIELD_VI_TRANSIENT   ): a[pin]['SW_DUT_CONNECT'].append('VI_TRANSIENT')  
            if (FIELD_VI_BDMS        ): a[pin]['SW_DUT_CONNECT'].append('VI_BDMS')           
            
        if 1:
            title1 = 'Connected subsytems'
            title2 = 'Closed relays'
        else:
            title1 = 'SW_DUT_CONNECT'
            title2 = 'DBG_CHSW_STATE'
                
        len1 = 0;
        len2 = 0;    
        for pin in params.pins:
            a[pin]['SW_DUT_CONNECT'] = ", ".join(a[pin]['SW_DUT_CONNECT']);
            len1 = max(len1, len(a[pin]['SW_DUT_CONNECT']))
            a[pin]['DBG_CHSW_STATE'] = ", ".join(a[pin]['DBG_CHSW_STATE']);
            len2 = max(len2, len(a[pin]['DBG_CHSW_STATE']))

        len1 = max (len1, len(title1))
        len2 = max (len2, len(title2))
            
        format = '%s%*s%4s %*s' + ' %s %-*s %s %-*s'
        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[1] + 1))
        tab = " "*4
        print()
        print(format % (tab, nameLen, "Pin", "Site", resLen, "Resource", '|', len1, title1, '|' , len2, title2))
        print(format % (tab, nameLen, "---", "----", resLen, "-"*-resLen, '+', len1, "-"*len1, '+', len2, "-"*len2)) 
        for pin in params.pins:
            print(format % (tab, nameLen, pin.name, "%d" % pin.site, resLen , pin.resourceName, '|',-len1, a[pin]['SW_DUT_CONNECT'],'|',-len2, a[pin]['DBG_CHSW_STATE']))

    @staticmethod        
    def dump3(params):
        a = rdict()

        ord1 = ['INVALID', 'TMU_WFMS', 'DIGITAL_LIN', 'DIGITAL_CAN', 'MATRIX_DIGITAL', 'VI_BDMS', 'VI_TRANSIENT', 'VI_DISCHARGE','MATRIX_DC','DUT_SAFE']
        ord2 = ['WFMS', 'BDMS', 'BDMS_LV', 'K_AC', 'LDR', 'HV_TERM', 'HV_TERM_500', 'HV_TERM_10NF', 'TRANSIENT', 'CAL' , 'DIG', '180R_DIFF', '60R_DIFF', '100C_DIFF', 'VI', 'K_DC']
            
        for pin in params.pins:
            a[pin]['SW_DUT_CONNECT']=[];
            a[pin]['DBG_CHSW_STATE']=[];
            
            reg = regfile(slot=pin.slot, seg=pin.seg, pin=pin.channel)
            DBG_CHSW_STATE = reg.peek(CHEZ.DBG_CHSW_STATE)
            SW_DUT_CONNECT = reg.peek(CHEZ.SW_DUT_CONNECT)
            
            FIELD_LDR          = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_LDR) >> CHEZ.DBG_CHSW_STATE_LDR_OFFSET
            FIELD_DIG          = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_DIG) >> CHEZ.DBG_CHSW_STATE_DIG_OFFSET
            FIELD_VI           = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_VI) >> CHEZ.DBG_CHSW_STATE_VI_OFFSET
            FIELD_K_AC         = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_AC) >> CHEZ.DBG_CHSW_STATE_K_AC_OFFSET
            FIELD_K_DC         = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_K_DC) >> CHEZ.DBG_CHSW_STATE_K_DC_OFFSET
            FIELD_WFMS         = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_WFMS) >> CHEZ.DBG_CHSW_STATE_WFMS_OFFSET
            FIELD_HV_TERM      = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM) >> CHEZ.DBG_CHSW_STATE_HV_TERM_OFFSET
            FIELD_HV_TERM_500 = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_500) >> CHEZ.DBG_CHSW_STATE_HV_TERM_500_OFFSET
            FIELD_HV_TERM_10NF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_HV_TERM_10NF) >> CHEZ.DBG_CHSW_STATE_HV_TERM_10NF_OFFSET
            FIELD_BDMS_LV = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS_LV) >> CHEZ.DBG_CHSW_STATE_BDMS_LV_OFFSET
            FIELD_BDMS = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_BDMS) >> CHEZ.DBG_CHSW_STATE_BDMS_OFFSET
            FIELD_TRANSIENT = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_TRANSIENT) >> CHEZ.DBG_CHSW_STATE_TRANSIENT_OFFSET
            FIELD_CAL = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_CAL) >> CHEZ.DBG_CHSW_STATE_CAL_OFFSET
            FIELD_180R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_180R_DIFF) >> CHEZ.DBG_CHSW_STATE_180R_DIFF_OFFSET
            FIELD_60R_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_60R_DIFF) >> CHEZ.DBG_CHSW_STATE_60R_DIFF_OFFSET
            FIELD_100C_DIFF = (DBG_CHSW_STATE & CHEZ.DBG_CHSW_STATE_100C_DIFF) >> CHEZ.DBG_CHSW_STATE_100C_DIFF_OFFSET

            if (FIELD_LDR): a[pin]['DBG_CHSW_STATE'].append('LDR');
            if (FIELD_DIG): a[pin]['DBG_CHSW_STATE'].append('DIG');
            if (FIELD_VI): a[pin]['DBG_CHSW_STATE'].append('VI');
            if (FIELD_K_AC): a[pin]['DBG_CHSW_STATE'].append('K_AC');
            if (FIELD_K_DC): a[pin]['DBG_CHSW_STATE'].append('K_DC');
            if (FIELD_WFMS): a[pin]['DBG_CHSW_STATE'].append('WFMS');
            if (FIELD_HV_TERM): a[pin]['DBG_CHSW_STATE'].append('HV_TERM');
            if (FIELD_HV_TERM_500): a[pin]['DBG_CHSW_STATE'].append('HV_TERM_500');
            if (FIELD_HV_TERM_10NF): a[pin]['DBG_CHSW_STATE'].append('HV_TERM_10NF');
            if (FIELD_BDMS_LV): a[pin]['DBG_CHSW_STATE'].append('BDMS_LV');
            if (FIELD_BDMS): a[pin]['DBG_CHSW_STATE'].append('BDMS');
            if (FIELD_TRANSIENT): a[pin]['DBG_CHSW_STATE'].append('TRANSIENT');
            if (FIELD_CAL): a[pin]['DBG_CHSW_STATE'].append('CAL');
            if (FIELD_180R_DIFF): a[pin]['DBG_CHSW_STATE'].append('180R_DIFF');
            if (FIELD_60R_DIFF): a[pin]['DBG_CHSW_STATE'].append('60R_DIFF');
            if (FIELD_100C_DIFF): a[pin]['DBG_CHSW_STATE'].append('100C_DIFF');
            
            
            FIELD_BUSY           = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_BUSY) >> CHEZ.SW_DUT_CONNECT_BUSY_OFFSET
            FIELD_INVALID        = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_INVALID) >> CHEZ.SW_DUT_CONNECT_INVALID_OFFSET
            FIELD_DUT_SAFE       = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DUT_SAFE) >> CHEZ.SW_DUT_CONNECT_DUT_SAFE_OFFSET
            FIELD_MATRIX_DC      = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DC) >> CHEZ.SW_DUT_CONNECT_MATRIX_DC_OFFSET
            FIELD_MATRIX_DIGITAL = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL) >> CHEZ.SW_DUT_CONNECT_MATRIX_DIGITAL_OFFSET
            FIELD_DIGITAL_CAN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_CAN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_CAN_OFFSET
            FIELD_DIGITAL_LIN = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_DIGITAL_LIN) >> CHEZ.SW_DUT_CONNECT_DIGITAL_LIN_OFFSET
            FIELD_TMU_WFMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_TMU_WFMS) >> CHEZ.SW_DUT_CONNECT_TMU_WFMS_OFFSET
            FIELD_VI_DISCHARGE = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_DISCHARGE) >> CHEZ.SW_DUT_CONNECT_VI_DISCHARGE_OFFSET
            FIELD_VI_TRANSIENT = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_TRANSIENT) >> CHEZ.SW_DUT_CONNECT_VI_TRANSIENT_OFFSET
            FIELD_VI_BDMS = (SW_DUT_CONNECT & CHEZ.SW_DUT_CONNECT_VI_BDMS) >> CHEZ.SW_DUT_CONNECT_VI_BDMS_OFFSET
              
            
            if (FIELD_BUSY           ): a[pin]['SW_DUT_CONNECT'].append('BUSY')         
            if (FIELD_INVALID        ): a[pin]['SW_DUT_CONNECT'].append('INVALID')       
            if (FIELD_DUT_SAFE       ): a[pin]['SW_DUT_CONNECT'].append('DUT_SAFE')      
            if (FIELD_MATRIX_DC      ): a[pin]['SW_DUT_CONNECT'].append('MATRIX_DC')     
            if (FIELD_MATRIX_DIGITAL ): a[pin]['SW_DUT_CONNECT'].append('MATRIX_DIGITAL')
            if (FIELD_DIGITAL_CAN    ): a[pin]['SW_DUT_CONNECT'].append('DIGITAL_CAN')   
            if (FIELD_DIGITAL_LIN    ): a[pin]['SW_DUT_CONNECT'].append('DIGITAL_LIN')   
            if (FIELD_TMU_WFMS       ): a[pin]['SW_DUT_CONNECT'].append('TMU_WFMS')      
            if (FIELD_VI_DISCHARGE   ): a[pin]['SW_DUT_CONNECT'].append('VI_DISCHARGE')  
            if (FIELD_VI_TRANSIENT   ): a[pin]['SW_DUT_CONNECT'].append('VI_TRANSIENT')  
            if (FIELD_VI_BDMS        ): a[pin]['SW_DUT_CONNECT'].append('VI_BDMS')           
        
        format  = '%s%*s%5s %*s%2s '
        title = format
        #format = "" 
        
        names1 = set()
        names2 = set()
        
        if 1:
            title1 = 'Connected subsytems'
            title2 = 'Closed relays'
        else:
            title1 = 'SW_DUT_CONNECT'
            title2 = 'DBG_CHSW_STATE'
        
        title1 = '  '+ title1;
        title2 = ' '+ title2; 
        
        for pin in params.pins:
            for name in a[pin]['SW_DUT_CONNECT']:
                names1.add(name)
            for name in a[pin]['DBG_CHSW_STATE']:
                names2.add(name)    

        len1   = 0
        len2   = 0
        
        names1 = sorted(names1)
        names2 = sorted(names2)  
        
        for name in ord1:      
            if name in names1:
                format += "%%%ds" % (len(name)+2)
                len1+=len(name)+2
       
        if len(names1):    
            if len1 < len(title1):
                format += " "*  (len(title1) -len1)
            format += "%2s"   
        else:
            len1 = len(title1)
            format += "%%%ds" % (len1 + 2)
        
        len1 = max(len1, len(title1))
        title += "%%-%ds%%2s" % (len1)    
         
        for name in ord2:      
            if name in names2:
                format += "%%%ds" % (len(name) + 2)
                len2 += len(name) + 2     

        len2 = max(len2, len(title2)+1)        
        
        title += " %%-%ds" % (len2)   


        ########################################################################        
        dashes1 = []
        dashes2 = []
        for name in ord1:
            if name in names1: dashes1.append('-'*len(name))
        for name in ord2:
            if name in names2: dashes2.append('-'*len(name))

        ########################################################################
        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[1] + 1))
        tab = " "*4

        print()
        print(title % (tuple([tab, nameLen, "Pin", "Site", resLen, "Resource"] + ['|'] + [title1] + ['|'] + [title2])))
        print(title % (tuple([tab, nameLen, "-"* -nameLen, "----", resLen, "-"* -resLen] + ['+'] + ['-' * (len1)] + ['+'] +  ['-' * (len2-1)])))
                          
        for pin in params.pins:
            b = []        
            for name in ord1:
                if name in names1:
                    if  name not in a[pin]['SW_DUT_CONNECT']: b.append(' ' * len(name))                
                    else : b.append(name)
            b.append('|')    
            for name in ord2:
                if name in names2:
                    if name not in a[pin]['DBG_CHSW_STATE']: b.append(' ' * len(name))                
                    else: b.append(name)    

            print(format % (tuple([tab, nameLen, pin.name, "%d" % pin.site, resLen , pin.resourceName] + ['|'] + b)))  
    
            

registry['commands']['switch'] = SwitchControl.dispatch, "Switch control"
registry['help']['commands']['switch'] =  SwitchControl.__doc__

registry['commands']['rcload'] = RCLOAD.dispatch ,"Displays LIN/CAN rcload values"
registry['help']['commands']['rcload'] = RCLOAD.__doc__

