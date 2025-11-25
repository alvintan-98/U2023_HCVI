#!/usr/bin/python3

from   ..generic.decorators import delegate
from   ..generic.registry import registry
from   ..generic.utils import ltoa
from   .regfile import regfile 

from   .params import Params
from . import  help
from . import  find
from .tbus import RF, MSB, muxA, muxB,lo


class switch:
    
    @staticmethod
    def get(pin, no):
    
        regNo  = 0
        if pin.seg in  [muxA, muxB, lo]:
            regNo, bitMask = {
        111:    (RF.D_IN_MODE,   RF.D_IN_MODE_SW111),
        112:    (RF.D_IN_MODE,   RF.D_IN_MODE_SW112),
        116:    (RF.D_IN_MODE,   RF.D_IN_MODE_SW116),
        125:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW125),
        126:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW126),
        128:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW128),
        129:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW129),
        130:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW130),
        131:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW131),
        133:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW133),
        134:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW134),
        135:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW135),
        136:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW136),
        138:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW138),
        139:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW139),
        140:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW140),
        141:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW141),
        143:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW143),
        144:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW144),
        }[no]
        
        if regNo: 
            return (regfile(pin).peek(regNo) & bitMask)
        else: 
            return None
    
    @staticmethod    
    def set(pin, no, val):
    
        regNo  = 0
        if pin.seg in  [muxA, muxB, lo]:
            regNo, bitMask, we = {
        111:    (RF.D_IN_MODE,   RF.D_IN_MODE_SW111  , RF.D_IN_MODE_SW111_WE),
        112:    (RF.D_IN_MODE,   RF.D_IN_MODE_SW112  , RF.D_IN_MODE_SW112_WE),
        116:    (RF.D_IN_MODE,   RF.D_IN_MODE_SW116  , RF.D_IN_MODE_SW116_WE),
        125:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW125, RF.D_OUT_MODE1_SW125_WE),
        126:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW126, RF.D_OUT_MODE1_SW126_WE),
        128:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW128, RF.D_OUT_MODE1_SW128_WE),
        129:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW129, RF.D_OUT_MODE1_SW129_WE),
        130:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW130, RF.D_OUT_MODE1_SW130_WE),
        131:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW131, RF.D_OUT_MODE1_SW131_WE),
        133:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW133, RF.D_OUT_MODE1_SW133_WE),
        134:    (RF.D_OUT_MODE1, RF.D_OUT_MODE1_SW134, RF.D_OUT_MODE1_SW134_WE),
        135:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW135, RF.D_OUT_MODE2_SW135_WE),
        136:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW136, RF.D_OUT_MODE2_SW136_WE),
        138:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW138, RF.D_OUT_MODE2_SW138_WE),
        139:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW139, RF.D_OUT_MODE2_SW139_WE),
        140:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW140, RF.D_OUT_MODE2_SW140_WE),
        141:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW141, RF.D_OUT_MODE2_SW141_WE),
        143:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW143, RF.D_OUT_MODE2_SW143_WE),
        144:    (RF.D_OUT_MODE2, RF.D_OUT_MODE2_SW144, RF.D_OUT_MODE2_SW144_WE),
        }[no]
        
            regfile(pin).poke(regNo, bitMask | we)
                 

    @staticmethod
    def dispatch(params):
        if (len(params.args) == 2):
            switchNo = int(params.args[1])    
            for pin in params.pins:
                print(pin.name, switch.get(pin, switchNo))
                
        elif (len(params.args) == 3):
            switchNo = int(params.args[1])
            val  = int(params.args[2])    
            for pin in params.pins:
                print(pin.name, switch.set(pin, switchNo, val))         
            
        else: pass        


################################################################################
def __init__():
    registry['help']['commands']['sw'] = """
    """
    registry['commands']['sw'] = switch.dispatch, 'switch' 

__init__()

################################################################################
#
