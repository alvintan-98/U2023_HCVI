#!/usr/bin/python3
import os, sys, re
import datetime
import shlex
from time import sleep
import time
import random
import math

from ..generic import *
from ..generic.registry import registry, Registry
from  .params import Params
from  .regfile import regfile, RegFile
from  .pins import Pin, Pins, PinGroup
from  .tbus import TesterBus, CPIN, PRISM, isSim
from  .dumpers  import *

## ---------------------------------------------------------------------------

################################################################################
# class provides access to TRIGGER / EVENT (SyncRef) elements
################################################################################
#
class TriggerControl:

    ############################################################################
    @staticmethod
    def dump(params):
        pin_format = '%s%*s%5s%5s%4s%4s %*s %10s  %10s  %14s  %10s  %10s  %14s' ## (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName, Start enable/disable, Start event #, Start delay, Next enable/disable, Next event #, Next delay)
        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[2] + 1))
        tab = " "*4

        print((pin_format % (tab, nameLen,  "Pin", "Site", "Slot", "Seg",  "Ch", resLen,            "Resource",  "START E/D",  "START #",    "START Delay",   "NEXT E/D",   "NEXT #",     "NEXT Delay")))
        print((pin_format % (tab, nameLen, "----", "----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1), "----------", "--------", "--------------", "----------", "--------", "--------------")))
        for pin in params.pins:
            reg = regfile(pin)
            if pin.channel < 4:
                reg_SRC_CSR_value = reg.peek("SRC_CSR") & 0xFFFFFFFF
                reg_EVMAP_In_0_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((0 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 0
                reg.poke("EVMAP", reg_EVMAP_In_0_value)
                reg_EVMAP_value_0 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_EVMAP_In_1_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((1 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 1
                reg.poke("EVMAP", reg_EVMAP_In_1_value)
                reg_EVMAP_value_1 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_ITRG_CSR_P_0_value = (PRISM.ITRG_CSR_P_NUM_WE |
                                          ((0 << PRISM.ITRG_CSR_P_NUM_OFFSET) & PRISM.ITRG_CSR_P_NUM)) ## NUM = 0
                reg.poke("ITRG_CSR_P", reg_ITRG_CSR_P_0_value)
                reg_ITRG_CSR_value_0 = reg.peek("ITRG_CSR") & 0xFFFFFFFF
                reg_ITRG_CSR_value_1 = reg.peek("ITRG_CSR") & 0xFFFFFFFF  ## Due to auto incremented ITRG_CSR_P
                start_event = (reg_EVMAP_value_0 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                next_event  = (reg_EVMAP_value_1 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                start_delay = scale(reg_ITRG_CSR_value_0 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                next_delay  = scale(reg_ITRG_CSR_value_1 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                if 'hex' == params['format'] or 'hexadecimal' == params['format']:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        "0x%08x" % (reg_SRC_CSR_value), "0x%08x" % (reg_EVMAP_value_0), "0x%08x" % ((reg_ITRG_CSR_value_0 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET),
                                        "0x%08x" % (reg_SRC_CSR_value), "0x%08x" % (reg_EVMAP_value_1), "0x%08x" % ((reg_ITRG_CSR_value_1 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET)))
                else:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        ("Enable" if reg_SRC_CSR_value & PRISM.SRC_CSR_BP_START_EN else "Disable"), start_event, feng(start_delay, '{0:8.4f}', 'S'),
                                        ("Enable" if reg_SRC_CSR_value & PRISM.SRC_CSR_BP_NEXT_EN  else "Disable"),  next_event, feng( next_delay, '{0:8.4f}', 'S')))
            elif pin.channel < 8:
                reg_SRC_CSR_value = reg.peek("SRC_CSR") & 0xFFFFFFFF
                reg_EVMAP_In_2_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((2 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 2
                reg.poke("EVMAP", reg_EVMAP_In_2_value)
                reg_EVMAP_value_2 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_EVMAP_In_3_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((3 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 3
                reg.poke("EVMAP", reg_EVMAP_In_3_value)
                reg_EVMAP_value_3 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_ITRG_CSR_P_2_value = (PRISM.ITRG_CSR_P_NUM_WE |
                                          ((2 << PRISM.ITRG_CSR_P_NUM_OFFSET) & PRISM.ITRG_CSR_P_NUM)) ## NUM = 2
                reg.poke("ITRG_CSR_P", reg_ITRG_CSR_P_2_value)
                reg_ITRG_CSR_value_2 = reg.peek("ITRG_CSR") & 0xFFFFFFFF
                reg_ITRG_CSR_value_3 = reg.peek("ITRG_CSR") & 0xFFFFFFFF  ## Due to auto incremented ITRG_CSR_P
                start_event = (reg_EVMAP_value_2 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                next_event  = (reg_EVMAP_value_3 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                start_delay = scale(reg_ITRG_CSR_value_2 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                next_delay  = scale(reg_ITRG_CSR_value_3 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                if 'hex' == params['format'] or 'hexadecimal' == params['format']:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        "0x%08x" % (reg_SRC_CSR_value), "0x%08x" % (reg_EVMAP_value_2), "0x%08x" % ((reg_ITRG_CSR_value_2 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET),
                                        "0x%08x" % (reg_SRC_CSR_value), "0x%08x" % (reg_EVMAP_value_3), "0x%08x" % ((reg_ITRG_CSR_value_3 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET)))
                else:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        ("Enable" if reg_SRC_CSR_value & PRISM.SRC_CSR_BP_START_EN else "Disable"), start_event, feng(start_delay, '{0:8.4f}', 'S'),
                                        ("Enable" if reg_SRC_CSR_value & PRISM.SRC_CSR_BP_NEXT_EN  else "Disable"),  next_event, feng( next_delay, '{0:8.4f}', 'S')))
            elif pin.channel < 12:
                reg_EVENT_value = reg.peek("EVENT") & 0xFFFFFFFF
                reg_EVMAP_In_4_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((4 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 4
                reg.poke("EVMAP", reg_EVMAP_In_4_value)
                reg_EVMAP_value_4 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_EVMAP_In_5_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((5 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 5
                reg.poke("EVMAP", reg_EVMAP_In_5_value)
                reg_EVMAP_value_5 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_ITRG_CSR_P_4_value = (PRISM.ITRG_CSR_P_NUM_WE |
                                          ((4 << PRISM.ITRG_CSR_P_NUM_OFFSET) & PRISM.ITRG_CSR_P_NUM)) ## NUM = 4
                reg.poke("ITRG_CSR_P", reg_ITRG_CSR_P_4_value)
                reg_ITRG_CSR_value_4 = reg.peek("ITRG_CSR") & 0xFFFFFFFF
                reg_ITRG_CSR_value_5 = reg.peek("ITRG_CSR") & 0xFFFFFFFF  ## Due to auto incremented ITRG_CSR_P
                start_event = (reg_EVMAP_value_4 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                next_event  = (reg_EVMAP_value_5 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                start_delay = scale(reg_ITRG_CSR_value_4 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                next_delay  = scale(reg_ITRG_CSR_value_5 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                if 'hex' == params['format'] or 'hexadecimal' == params['format']:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        "0x%08x" % (reg_EVENT_value), "0x%08x" % (reg_EVMAP_value_4), "0x%08x" % ((reg_ITRG_CSR_value_4 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET),
                                        "0x%08x" % (reg_EVENT_value), "0x%08x" % (reg_EVMAP_value_5), "0x%08x" % ((reg_ITRG_CSR_value_5 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET)))
                else:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        ("Enable" if reg_EVENT_value & PRISM.EVENT_START_EN else "Disable"), start_event, feng(start_delay, '{0:8.4f}', 'S'),
                                        ("Enable" if reg_EVENT_value & PRISM.EVENT_NEXT_EN  else "Disable"),  next_event, feng( next_delay, '{0:8.4f}', 'S')))
            elif pin.channel < 16:
                reg_EVENT_value = reg.peek("EVENT") & 0xFFFFFFFF
                reg_EVMAP_In_6_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((6 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 6
                reg.poke("EVMAP", reg_EVMAP_In_6_value)
                reg_EVMAP_value_6 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_EVMAP_In_7_value = (CPIN.EVMAP_PTR_WE |
                                        ((0 << CPIN.EVMAP_OUT_OFFSET) & CPIN.EVMAP_OUT) |  ## Input event
                                        ((7 << CPIN.EVMAP_PTR_OFFSET) & CPIN.EVMAP_PTR))   ## PTR = 7
                reg.poke("EVMAP", reg_EVMAP_In_7_value)
                reg_EVMAP_value_7 = reg.peek("EVMAP") & 0xFFFFFFFF
                reg_ITRG_CSR_P_6_value = (PRISM.ITRG_CSR_P_NUM_WE |
                                          ((6 << PRISM.ITRG_CSR_P_NUM_OFFSET) & PRISM.ITRG_CSR_P_NUM)) ## NUM = 6
                reg.poke("ITRG_CSR_P", reg_ITRG_CSR_P_6_value)
                reg_ITRG_CSR_value_6 = reg.peek("ITRG_CSR") & 0xFFFFFFFF
                reg_ITRG_CSR_value_7 = reg.peek("ITRG_CSR") & 0xFFFFFFFF  ## Due to auto incremented ITRG_CSR_P
                start_event = (reg_EVMAP_value_6 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                next_event  = (reg_EVMAP_value_7 & CPIN.EVMAP_EV) >> CPIN.EVMAP_EV_OFFSET
                start_delay = scale(reg_ITRG_CSR_value_6 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                next_delay  = scale(reg_ITRG_CSR_value_7 & PRISM.ITRG_CSR_DLY, a0 = 0, a1 = 20e-9, q = 20)
                if 'hex' == params['format'] or 'hexadecimal' == params['format']:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        "0x%08x" % (reg_EVENT_value), "0x%08x" % (reg_EVMAP_value_6), "0x%08x" % ((reg_ITRG_CSR_value_6 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET),
                                        "0x%08x" % (reg_EVENT_value), "0x%08x" % (reg_EVMAP_value_7), "0x%08x" % ((reg_ITRG_CSR_value_7 & PRISM.ITRG_CSR_DLY) >> PRISM.ITRG_CSR_DLY_OFFSET)))
                else:
                    print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName,
                                        ("Enable" if reg_EVENT_value & PRISM.EVENT_START_EN else "Disable"), start_event, feng(start_delay, '{0:8.4f}', 'S'),
                                        ("Enable" if reg_EVENT_value & PRISM.EVENT_NEXT_EN  else "Disable"),  next_event, feng( next_delay, '{0:8.4f}', 'S')))
        pass

    ############################################################################
    @staticmethod
    def dispatch(params):
        """
    trigger dump              - Displays Trigger setup

Examples:
    prism trigger dump --pins=a1,a2          // Display trigger setup for pins a1, a2
"""
        if   "dump" in params['args']: TriggerControl.dump(params)
        else: print(TriggerControl.dispatch.__doc__)
        pass


################################################################################
#
registry['commands']['trigger'] = TriggerControl.dispatch, "Trigger/Event (SyncRef) command"
registry['help']['commands']['trigger'] = TriggerControl.dispatch.__doc__
