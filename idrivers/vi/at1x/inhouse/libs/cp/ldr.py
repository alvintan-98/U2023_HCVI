#!/usr/bin/python3
import sys, os, itertools, datetime
from  .parser import parse, dispatch
from  ..generic.utils import mem32, clamp, dump, nohup, feng, ltoa, rdict, scale
from ..generic.registry import registry
from  .regfile import regfile
from  .tbus import CHEZ, isSim
from  .pins import Pins
from  .params import Params
from  .mem import *
import time as date


class CALMEM(mem32):

    def __init__(self, slot, seg, pin):
        super(CALMEM, self).__init__(size = 4)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 4):
        """ """
        regfile(slot = self.slot, seg = self.seg).poke(CHEZ.LDR_DCAL_P, addr)
        data = regfile(slot = self.slot, seg = self.seg, pin=self.pin).read(CHEZ.LDR_DCAL, num)
        return data

    def write(self, addr = 0, data = []):
        regfile(slot = self.slot, seg = self.seg).poke(CHEZ.LDR_DCAL_P, addr)
        regfile(slot = self.slot, seg = self.seg, pin=self.pin).write(CHEZ.LDR_DCAL, data)


################################################################################
#
class LDR_DRIVE_CSR:

    @staticmethod
    def description():
        return ['%16s%11s' % ('PULSE_WIDTH_ERR', 'DRIVE_MODE'), '%16s%11s' % ('---------------', '----------')]

    @staticmethod
    def decode(LDR_DRIVE_CSR):

        FIELD_PULSE_WIDTH_ERR = (LDR_DRIVE_CSR & CHEZ.LDR_DRIVE_CSR_PULSE_WIDTH_ERR) >> CHEZ.LDR_DRIVE_CSR_PULSE_WIDTH_ERR_OFFSET
        FIELD_DRIVE_MODE = (LDR_DRIVE_CSR & CHEZ.LDR_DRIVE_CSR_DRIVE_MODE) >> CHEZ.LDR_DRIVE_CSR_DRIVE_MODE_OFFSET

        return ['%16s%11s' % (ltoa(FIELD_PULSE_WIDTH_ERR)[-1:], ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_DRIVE_MODE])]

################################################################################
#
class LDR_DAC_DRIVE_LVL_HI:

    @staticmethod
    def description():
        return ['%5s%12s' % ('VAL', 'REAL'), '%5s%12s' % ('----', '-----------',)]

    @staticmethod
    def decode(LDR_DAC_DRIVE_LVL_HI):

        FIELD_VAL = (LDR_DAC_DRIVE_LVL_HI & CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL) >> CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET
        return ['%5s%12s' % (ltoa(FIELD_VAL)[-4:], "%12.8g" % scale(FIELD_VAL, 0, 458e-6, 17))]

################################################################################
#
class LDR_DAC_DRIVE_LVL_LO:

    @staticmethod
    def description():
        return ['%5s%12s' % ('VAL', 'REAL'), '%5s%12s' % ('----', '-----------',)]

    @staticmethod
    def decode(LDR_DAC_DRIVE_LVL_LO):

        FIELD_VAL = (LDR_DAC_DRIVE_LVL_LO & CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL) >> CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET
        return ['%5s%12s' % (ltoa(FIELD_VAL)[-4:], "%12.8g" % scale(FIELD_VAL, 0, 458e-6, 17))]

################################################################################
#
class LDR_RECEIVE_CSR:

    @staticmethod
    def description():
        return ['%21s%21s%13s' % ('HI_THRESHOLD_UNF_OVF', 'LO_THRESHOLD_UNF_OVF', 'RECEIVE_MODE'), '%21s%21s%13s' % ('--------------------', '--------------------', '------------')]

    @staticmethod
    def decode(LDR_RECEIVE_CSR):

        FIELD_HI_THRESHOLD_UNF_OVF = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_HI_THRESHOLD_UNF_OVF) >> CHEZ.LDR_RECEIVE_CSR_HI_THRESHOLD_UNF_OVF_OFFSET
        FIELD_LO_THRESHOLD_UNF_OVF = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_LO_THRESHOLD_UNF_OVF) >> CHEZ.LDR_RECEIVE_CSR_LO_THRESHOLD_UNF_OVF_OFFSET
        FIELD_RECEIVE_MODE = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_RECEIVE_MODE) >> CHEZ.LDR_RECEIVE_CSR_RECEIVE_MODE_OFFSET

        return ['%21s%21s%13s' % (ltoa(FIELD_HI_THRESHOLD_UNF_OVF)[-1:], ltoa(FIELD_LO_THRESHOLD_UNF_OVF)[-1:], ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_RECEIVE_MODE])]

################################################################################
#
class LDR_RX_VBUS_CENTER:

    @staticmethod
    def description():
        return ['%5s%12s' % ('VAL','REAL'),'%5s%12s' % ('----','-----------')]

    @staticmethod
    def decode(LDR_RX_VBUS_CENTER):

        FIELD_VAL = (LDR_RX_VBUS_CENTER & CHEZ.LDR_RX_VBUS_CENTER_VAL) >> CHEZ.LDR_RX_VBUS_CENTER_VAL_OFFSET

        return ['%5s%12s' % (ltoa(FIELD_VAL)[-4:], "%12.8g" % scale(FIELD_VAL, 0, 1.77e-3, 15))]

################################################################################
#
class LDR_RX_VHYS:

    @staticmethod
    def description():
        return ['%5s%12s' % ('VAL','REAL'),'%5s%12s' % ('----','-----------')]

    @staticmethod
    def decode(LDR_RX_VHYS):

        FIELD_VAL = (LDR_RX_VHYS & CHEZ.LDR_RX_VHYS_VAL) >> CHEZ.LDR_RX_VHYS_VAL_OFFSET

        return ['%5s%12s' % (ltoa(FIELD_VAL)[-4:], "%12.8g" % scale(FIELD_VAL, 0, 1.77e-3, 15))]

################################################################################
#
registry['decoders']['custom']['LDR_DRIVE_CSR'] = LDR_DRIVE_CSR.description, LDR_DRIVE_CSR.decode
registry['decoders']['custom']['LDR_DAC_DRIVE_LVL_HI'] = LDR_DAC_DRIVE_LVL_HI.description, LDR_DAC_DRIVE_LVL_HI.decode
registry['decoders']['custom']['LDR_DAC_DRIVE_LVL_LO'] = LDR_DAC_DRIVE_LVL_HI.description, LDR_DAC_DRIVE_LVL_HI.decode
registry['decoders']['custom']['LDR_RECEIVE_CSR'] = LDR_RECEIVE_CSR.description, LDR_RECEIVE_CSR.decode
registry['decoders']['custom']['LDR_RX_VBUS_CENTER']        = LDR_RX_VBUS_CENTER.description, LDR_RX_VBUS_CENTER.decode
registry['decoders']['custom']['LDR_RX_VHYS']               = LDR_RX_VHYS.description, LDR_RX_VHYS.decode



def drive(params):
    pins = [params.pins[0]]
    if '--all' in  params['options']:
        pins = params.pins
    
    for pin in pins:    
        reg = regfile(pin.slot, pin.seg, pin.channel)
        if '--vih' in params['options']:
            vih = params['vih']
            reg.poke(CHEZ.LDR_DAC_DRIVE_LVL_HI, CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL_WE | (scale(vih, 0, 1./458e-6, q=16, signed = False) & CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL))
        if '--vil' in params['options']:
            vil = params['vil']
            reg.poke(CHEZ.LDR_DAC_DRIVE_LVL_LO, CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL_WE | (scale(vil, 0, 1./458e-6, q=16, signed = False) & CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL))
        if '--mode' in params['options']:
            mode = 0
            if '0' == params['mode'] or 'off' in params['mode']:  mode = 0
            if '1' ==  params['mode'] or 'pat' in params['mode'] or 'on' in params['mode']:  mode = 1
            if '2' ==  params['mode'] or 'hi'  in params['mode']:  mode = 2
            if '3' ==  params['mode'] or 'lo'  in params['mode']:  mode = 3 
            
            reg.poke(CHEZ.LDR_DRIVE_CSR, CHEZ.LDR_DRIVE_CSR_DRIVE_MODE_WE | mode)    
                
    pins = params.pins
    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))
    tab = " "*4

    print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, "Pin", resLen, "Resource", "PULSE_WIDTH_ERR", "MODE", "STATE", "Vih", "Vil")))
    print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "----------------", "---------", "-----", "-------------", "-------------")))

    for pin in pins:    
        reg = regfile(pin.slot, pin.seg, pin.channel)
        LDR_DRIVE_CSR = reg.peek(CHEZ.LDR_DRIVE_CSR)
        FIELD_PULSE_WIDTH_ERR = (LDR_DRIVE_CSR & CHEZ.LDR_DRIVE_CSR_PULSE_WIDTH_ERR) >> CHEZ.LDR_DRIVE_CSR_PULSE_WIDTH_ERR_OFFSET
        FIELD_DRIVE_MODE = (LDR_DRIVE_CSR & CHEZ.LDR_DRIVE_CSR_DRIVE_MODE) >> CHEZ.LDR_DRIVE_CSR_DRIVE_MODE_OFFSET
        regVih = (reg.peek(CHEZ.LDR_DAC_DRIVE_LVL_HI) & CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL) >> CHEZ.LDR_DAC_DRIVE_LVL_HI_VAL_OFFSET; 
        regVil = (reg.peek(CHEZ.LDR_DAC_DRIVE_LVL_LO) & CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL) >> CHEZ.LDR_DAC_DRIVE_LVL_LO_VAL_OFFSET;
        state  = (reg.peek(CHEZ.DBG_LDR_CURRENT_DRIVE_LVL) >> ((pin.channel-1) % 16)) & 1
        vih = scale(regVih, 0, 458e-6, 17)
        vil = scale(regVil, 0, 458e-6, 17)
        if "scientific"  == params['format']:   print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, FIELD_PULSE_WIDTH_ERR, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_DRIVE_MODE], state,  '%16.7e' %  vih, '%16.7e' % vil)))
        if "general"     == params['format']:   print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, FIELD_PULSE_WIDTH_ERR, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_DRIVE_MODE], state, '%16.7g' %  vih, '%16.7g' % vil)))
        if "default"     == params['format']:   print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, FIELD_PULSE_WIDTH_ERR, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_DRIVE_MODE], state, feng(vih, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vil, format = '{0:%d.%df}' % (12, 5), unit = 'V'))))
        if "engineering" == params['format']:   print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, FIELD_PULSE_WIDTH_ERR, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_DRIVE_MODE], state, feng(vih, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vil, format = '{0:%d.%df}' % (12, 5), unit = 'V'))))
        if "hexadecimal" == params['format']:   print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, FIELD_PULSE_WIDTH_ERR, FIELD_DRIVE_MODE, state, '0x%08X' % regVih, '0x%08X' % regVil)))
        if "decimal" == params['format']:   print(("%s%*s%*s%16s%10s%7s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, FIELD_PULSE_WIDTH_ERR, FIELD_DRIVE_MODE, state, '%d' % regVih, '%d' % regVil)))


    print() 
            

def receive(params):
    pins = [params.pins[0]]
    if '--all' in  params['options']:
        pins = params.pins
    
    for pin in pins:    
        reg = regfile(pin.slot, pin.seg, pin.channel)
        if '--vbus' in params['options']:
            vbus = params['vbus']
            reg.poke(CHEZ.LDR_RX_VBUS_CENTER, CHEZ.LDR_RX_VBUS_CENTER_VAL_WE | (scale(vbus, 0, 1./1.77e-3, q=14, signed = False) & CHEZ.LDR_RX_VBUS_CENTER_VAL))
        if '--vhys' in params['options']:
            vhys = params['vhys']
            reg.poke(CHEZ.LDR_RX_VHYS, CHEZ.LDR_RX_VHYS_VAL_WE | (scale(vhys, 0, 1./1.77e-3, q=14, signed = False) & CHEZ.LDR_RX_VHYS_VAL))
        if '--mode' in params['options']:
            mode = 0
            if '0' == params['mode'] or 'off' in params['mode']:  mode = 0
            if '1' ==  params['mode'] or 'pat' in params['mode'] or 'on' in params['mode']:  mode = 1
            if '2' ==  params['mode'] or 'hi'  in params['mode']:  mode = 2
            if '3' ==  params['mode'] or 'lo'  in params['mode']:  mode = 3 
            
            reg.poke(CHEZ.LDR_RECEIVE_CSR, CHEZ.LDR_RECEIVE_CSR_RECEIVE_MODE_WE | mode)    
                
    pins = params.pins
    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))
    tab = " "*4

    print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, "Pin", resLen, "Resource", "HI_THRESHOLD_UNF_OVF", "LO_THRESHOLD_UNF_OVF", "MODE", 'STATE', "Vbus", "Vhys", "Vbus - Vhys/2", "Vbus + Vhys/2")))
    print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "---------------------","---------------------", "---------", "------", "-------------", "-------------", "-------------", "-------------")))

    for pin in pins:    
        reg = regfile(pin.slot, pin.seg, pin.channel)
        LDR_RECEIVE_CSR = reg.peek(CHEZ.LDR_RECEIVE_CSR)
        HI_THRESHOLD_UNF_OVF = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_HI_THRESHOLD_UNF_OVF) >> CHEZ.LDR_RECEIVE_CSR_HI_THRESHOLD_UNF_OVF_OFFSET
        LO_THRESHOLD_UNF_OVF = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_LO_THRESHOLD_UNF_OVF) >> CHEZ.LDR_RECEIVE_CSR_LO_THRESHOLD_UNF_OVF_OFFSET
        FIELD_RECEIVE_MODE = (LDR_RECEIVE_CSR & CHEZ.LDR_RECEIVE_CSR_RECEIVE_MODE) >> CHEZ.LDR_RECEIVE_CSR_RECEIVE_MODE_OFFSET
        
        regVbus = (reg.peek(CHEZ.LDR_RX_VBUS_CENTER) & CHEZ.LDR_RX_VBUS_CENTER_VAL) >> CHEZ.LDR_RX_VBUS_CENTER_VAL_OFFSET;
        regVhys = (reg.peek(CHEZ.LDR_RX_VHYS) & CHEZ.LDR_RX_VHYS_VAL) >> CHEZ.LDR_RX_VHYS_VAL_OFFSET;

        state  = (reg.peek(CHEZ.DBG_LDR_CURRENT_RX_LVL) >> ((pin.channel-1) % 16)) & 1

        vbus = scale(regVbus, 0, 1.77e-3, 15)
        vhys = scale(regVhys, 0, 1.77e-3, 15)
        
        vlow = vbus - vhys/2
        vhigh = vbus + vhys/2  
        
        if "scientific" == params['format']:    print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, HI_THRESHOLD_UNF_OVF, LO_THRESHOLD_UNF_OVF, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_RECEIVE_MODE],state, '%16.7e' % vbus, '%16.7e' % vhys, '%16.7e' % vlow, '%16.7e' % vhigh)))
        if "general" == params['format']:       print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, HI_THRESHOLD_UNF_OVF, LO_THRESHOLD_UNF_OVF, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_RECEIVE_MODE],state, '%16.7g' % vbus, '%16.7g' % vhys, '%16.7g' % vlow, '%16.7g' % vhigh)))
        if "default" == params['format']:       print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, HI_THRESHOLD_UNF_OVF, LO_THRESHOLD_UNF_OVF, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_RECEIVE_MODE],state, feng(vbus, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vhys, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vlow, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vhigh, format = '{0:%d.%df}' % (12, 5), unit = 'V'))))
        if "engineering" == params['format']:   print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, HI_THRESHOLD_UNF_OVF, LO_THRESHOLD_UNF_OVF, ["OFF", "PATTERN", "HIGH", "LOW"][FIELD_RECEIVE_MODE],state, feng(vbus, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vhys, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vlow, format = '{0:%d.%df}' % (12, 5), unit = 'V'), feng(vhigh, format = '{0:%d.%df}' % (12, 5), unit = 'V'))))
        if "hexadecimal" == params['format']:   print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, HI_THRESHOLD_UNF_OVF, LO_THRESHOLD_UNF_OVF, FIELD_RECEIVE_MODE, state, '0x%08X' % regVbus, '0x%08x' % regVhys, '0x%08X' % ((regVbus - regVhys/2) & 0xFFFFFFFF),'0x%08X' % (regVbus + regVhys/2))))
        if "decimal" == params['format']:   print(("%s%*s%*s%21s%21s%10s%7s%16s%16s%16s%16s" % (tab, nameLen, pin.name, resLen , pin.resourceName, HI_THRESHOLD_UNF_OVF, LO_THRESHOLD_UNF_OVF, FIELD_RECEIVE_MODE, state, '%d' % regVbus, '%d' % regVhys, '%d' % ((regVbus - regVhys/2) & 0xFFFFFFFF),'%d' % (regVbus + regVhys/2))))

    print()

def cal(params):

    pins = params.pins

    for pin in pins:
        reg = regfile(pin.slot, pin.seg)
        if '--enable' in params['options']:
            reg.poke(CHEZ.LDR_CSR , CHEZ.LDR_CSR_DCAL_DIS_WE | 0)
        if '--disable' in params['options']:
            reg.poke(CHEZ.LDR_CSR , CHEZ.LDR_CSR_DCAL_DIS_WE | CHEZ.LDR_CSR_DCAL_DIS)

    nameLen = -max((pins.nameLen[0] + 1), 4)
    resLen = -(max (9, pins.nameLen[1] + 1))
    tab = " "*4

    format = "%s%*s%*s%20s%21s%10s%41s"
    print((format % (tab, nameLen, "Pin", resLen, "Resource", "DBG_LDR_DAC_HI_COR", "DBG_LDR_DAC_LO_COR", "", "LDR_DCAL -  CALIBRATION TABLE")))
    print((format % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), "-"*19, "-"*19, "", "-"*39)))

    format = "%s%*s%*s%8s%12s%9s%12s%11s%10s%10s%10s%10s"
    print((format % (tab, nameLen, "", resLen, "", "UNF_OVF", "VAL", "UNF_OVF", "VAL", "Status", "a0", "a1", "a2", "a3")))
    print((format % (tab, nameLen, "", resLen, "", "-------", "-------", "-------", "-------", "-------", "-"*8, "-"*8, "-"*8, "-"*8)))

    for pin in pins:
        reg = regfile(pin.slot, pin.seg, pin.channel)
        mem = CALMEM(slot = pin.slot, seg = pin.seg, pin = pin.channel).read(0, 4);
        dcal = not ((reg.peek(CHEZ.LDR_CSR) & CHEZ.LDR_CSR_DCAL_DIS) >> CHEZ.LDR_CSR_DCAL_DIS_OFFSET)

        DBG_LDR_DAC_HI_COR = reg.peek(CHEZ.DBG_LDR_DAC_HI_COR);
        DBG_LDR_DAC_LO_COR = reg.peek(CHEZ.DBG_LDR_DAC_LO_COR);

        HI_FIELD_UNF_OVF = (DBG_LDR_DAC_HI_COR & CHEZ.DBG_LDR_DAC_HI_COR_UNF_OVF) >> CHEZ.DBG_LDR_DAC_HI_COR_UNF_OVF_OFFSET
        HI_FIELD_VAL = (DBG_LDR_DAC_HI_COR & CHEZ.DBG_LDR_DAC_HI_COR_VAL) >> CHEZ.DBG_LDR_DAC_HI_COR_VAL_OFFSET

        LO_FIELD_UNF_OVF = (DBG_LDR_DAC_LO_COR & CHEZ.DBG_LDR_DAC_LO_COR_UNF_OVF) >> CHEZ.DBG_LDR_DAC_LO_COR_UNF_OVF_OFFSET
        LO_FIELD_VAL = (DBG_LDR_DAC_LO_COR & CHEZ.DBG_LDR_DAC_LO_COR_VAL) >> CHEZ.DBG_LDR_DAC_LO_COR_VAL_OFFSET

        print((format % (tab, nameLen, pin.name, resLen , pin.resourceName, "%d" % HI_FIELD_UNF_OVF , "%08X" % HI_FIELD_VAL, "%d" % LO_FIELD_UNF_OVF, "%08X" % LO_FIELD_VAL, ["Disabled", "Enabled"][dcal], "%08X" % (mem[0] & 0xFFFFFFFF), "%08X" % (mem[1] & 0xFFFFFFFF), "%08X" % (mem[2] & 0xFFFFFFFF), "%08X" % (mem[3] & 0xFFFFFFFF))))
     
    print()   


################################################################################
#
def ldrDispatch(params):
    if '--drv' in params['options']:
        drive(params)
    if '--rcv' in params['options']:
        receive(params)
    if '--cal' in params['options']:
        cal(params)
    pass

registry['commands']['lin'] = ldrDispatch, "Lin Driver/Receiver commands"  
registry['help']['commands']['lin'] = """
  
  lin --drv                                                                         - Displays Lin Driver state
  lin --drv [--vih=<arg] [ [--vil=<arg] [--mode=<pattern,off,low,high] [--all]      - Updates  LDR_DAC_DRIVE_LVL_HI, LDR_DAC_DRIVE_LVL_LO and/or MODE of LDR_DRIVE_CSR
  lin --cal                                                                         - Displays Lin Driver calibration table
  lin --cal [<--enable>|<--disable>]                                                - Enables/Disables calibration   
  lin --rcv                                                                         - Displays Lin Receiver state  
  lin --rcv [--vbus=<arg] [ [--vhys=<arg] [--mode=<pattern,off,low,high] [--all]    - Updates  LDR_RX_VBUS_CENTER,LDR_RX_VHYST  and/or MODE of LDR_RECEIVE_CSR
  
  Formatting options:
    --format=<arg>                   - Arguments are: engineering, general, hexadecimal, decimal, or scientific. 
                                       This options are not applicable when displaying calibration table (--cal). 
                                       The calibration table always displayed hexadecimal numbers.    
  
  Pin select options:
    --pins=<arg>                     - Selects pins
    --slots=<arg>                    - Selects slots   
    --segs=<arg>                     - Selects segs
    --sites=<arg>                    - Selects sites
  
  Examples:
      lin --drv --pins=p1
      lin --drv --vih=12.0 --mode=pattern
      lin --drv --mode=pattern
      lin --drv --vih=10.0 --mode=high
      lin --rcv --vbus=10.0  
      lin --cal
      lin --cal --disable

"""

