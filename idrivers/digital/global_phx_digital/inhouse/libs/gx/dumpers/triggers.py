#!/usr/bin/python3
import shlex
from   functools import partial

from libs.generic.decorators import  memoized
from libs.gx.common.regfile import regfile
from libs.generic.utils import *
from libs.generic.pins import *
from libs.generic.params import Params
from libs.generic.registry import registry
from libs.generic.peek import peek   
################################################################################
#  triggers
################################################################################

################################################################################
# Pin Triggers
class TG_COMP_TRIG:

    @staticmethod
    def enable( slot, seg, event = 0, comparator = 0, polarity = 0, channel = 0):
        reg = regfile(slot = slot, seg = seg)
        reg.poke(STG.TG_COMP_TRIG, (1 << 14) + (1 << 13) + (event << 10) + (1 << 9) + (comparator << 8) + (polarity << 7) + channel)

    @staticmethod
    def disable( slot, seg):
        reg = regfile(slot = slot, seg = seg)
        reg.poke(STG.TG_COMP_TRIG, (1 << 14) + (0 << 13) + (1 << 9))

    @staticmethod
    def reset( slot, seg):
        disable(slot = slot, seg = seg)

    @staticmethod
    def description():
        txt = []
        txt.append("%8s%8s%12s%10s%9s" % ("Enable", "Event", "Comparator", "Polarity", "Channel"))
        txt.append("%8s%8s%12s%10s%9s" % ("------", "-----", "----------", "--------", "-------"))
        return txt

    @staticmethod
    def decode( TG_COMP_TRIG):
        txt = []
        txt.append("%8s%8d%12s%10s%9d" % (['N', 'Y'][(TG_COMP_TRIG >> 13) & 1], (TG_COMP_TRIG >> 10) & 3, ["L", "H"][(TG_COMP_TRIG >> 8) & 1], ['\\', '/'] [(TG_COMP_TRIG >> 7) & 1], (TG_COMP_TRIG >> 0) & 0x3F))
        return txt

################################################################################
# Pattern Triggers
class TRIG_FLG_EN(object):

    @staticmethod
    def enable( slot, seg, triggers = []):
        mask = 0;
        for trigger in triggers:
            mask |= 1 << trigger
        reg = regfile(slot = slot, seg = seg)
        reg.poke(STG.TRIG_FLG_EN, reg.peek(STG.TRIG_FLG_EN) | mask);

    @staticmethod
    def disable( slot, seg, triggers = []):
        mask = 0;
        for trigger in triggers:
            mask |= 1 << trigger
        reg = regfile(slot = slot, seg = seg)
        reg.poke(STG.TRIG_FLG_EN, reg.peek(STG.TRIG_FLG_EN) & ~mask);

    @staticmethod
    def reset( slot, seg):
        disable(slot = slot, seg = seg, triggers = list(range(8)))

    @staticmethod
    def description():
        txt = []
        txt.append("%9s" % ("01234567"))
        txt.append("%9s" % ("--------"))
        return txt

    @staticmethod
    def decode(TRIG_FLG_EN):
        txt = []
        trig_flg_en = [""] * 8
        for i in range(8):
            trig_flg_en[i] = [" ", "v"][(TRIG_FLG_EN >> i) & 1]
        txt.append("%2s%s%s%s%s%s%s%s" % (trig_flg_en[0], trig_flg_en[1], trig_flg_en[2], trig_flg_en[3], trig_flg_en[4], trig_flg_en[5], trig_flg_en[6], trig_flg_en[7]))
        return txt

################################################################################
#
def reset(slot = None, seg = None, params = {}):
    defaults = {}
    defaults['slot'] = seg
    defaults['seg'] = slot

    params = dict(list(defaults.items()) + list(params.items()))
    slot = params['slot']
    seg = params['seg']

    TG_COMP_TRIG.reset(slot = slot, seg = seg)
    TRIG_FLG_EN.reset(slot = slot, seg = seg)

def dump(params):
       cmd = 'peek TG_COMP_TRIG TRIG_FLG_EN'
       if 'help' in params.args: 
           cmd = cmd + ' ' + 'help'
       params.args = shlex.split(cmd)
       peek(params)

################################################################################
#
def __init__():

    registry['help']['dumpers']['trigs'] = """
        Name          |  Function
        --------------+-------------------------------------
        TG_COMP_TRIG  | Pin triggers control
        TRIG_FLG_EN   | Pattern triggers control
        EVMAP         |
        
        Options:
            --radix  = 2..16. Displays raw data using specified radix.
    """
    
    registry['decoders']['custom']['TG_COMP_TRIG'] =  TG_COMP_TRIG.description, TG_COMP_TRIG.decode
    registry['decoders']['custom']['TRIG_FLG_EN'] =  TRIG_FLG_EN.description, TRIG_FLG_EN.decode
    registry['dumpers']['trigs'] =  dump,'Displays TG_COMP_TRIG and TRIG_FLG_EN registers'

__init__()

################################################################################
#    
