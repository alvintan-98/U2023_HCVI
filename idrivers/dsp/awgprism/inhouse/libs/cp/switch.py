#!/usr/bin/python3
import os, sys, re
import datetime
import shlex
from time import sleep
import time
import random
import math

from ..generic import *
from ..generic.utils import int32_t
from ..generic.registry import registry, Registry
from ..generic.decorators import memoized, delegate
from  .pins import Pin, Pins, PinGroup
from  .params import Params
from  .regfile import regfile, RegFile
from  .pins import Pin, Pins, PinGroup
from  .tbus import TesterBus, PRISM, isSim
from  .parser import dispatch, parseRange
from  .dumpers  import *
from  .plotters import *
import warnings
from . import find
from .peek import peek
from .poke import poke

## ---------------------------------------------------------------------------

def filter_poke(params, regName, regValue):
    step = 1
    resources=[]

    if not regName[0].isdigit():
        regName = regName.replace("-","_")
        regName = regName.replace(".","_")
        regName = regName.upper()

        resources, step, text = find.resources(regName)
##        print "Register '%s'.  Resources : %s, %s" % (regName, text, resources)
##        print
    else:
        regName = int(regName, 16)
        resources, text = (list(range(16)), "?")
##        print "Register '%s'.  Resources : %s, %s" % (regName, text, resources) 
##        print

    pins = params.pins

    channels = []
    uniqPins = Pins()
    for pin in pins:
        if resources:
            if pin.channel >= min(resources)  and pin.channel < max(resources)+step:
                channel = (pin.slot, pin.seg, pin.channel / step)
                if channel not in channels:
                    channels.append(channel)
                    uniqPins.append(pin)
        else:
            if pin.channel: channel = (pin.slot, pin.seg, pin.channel / step)
            else:           channel = (pin.slot, pin.seg, pin.channel)
            if channel not in channels:
                channels.append(channel)
                uniqPins.append(pin)        

    ## uniqPins.dump(debug="pins")

    for pin in uniqPins:
        reg = regfile(pin)
        reg.poke(regName, regValue)
        if params['verbose'] > 2: print("    poke(pin=%s, site=%2s, slot=%2s, seg=%s, chan=%2s, regname=%s, regValue=0x%08x (%10d))" % (pin.name, pin.site, pin.slot, pin.seg, pin.channel, regName, regValue, regValue))

    ## Wait for some time
    time.sleep(0.002)
    pass

## ---------------------------------------------------------------------------

dict_SRC_REL__RNG_SEL_Name = {
    0 : "  20dB",
    1 : "   6dB",
    2 : "Bypass",
    3 : "  Open",
}

dict_SRC_REL__RNG_SEL_Name_wo_20db = {
    1 : "   6dB",
    2 : "Bypass",
    3 : "  Open",
}

def decode_SRC_REL__RNG_SEL(FIELD_RNG_SEL, params):
    if params["format"] == '1':
        try :
            return ("RNG_SEL: " + dict_SRC_REL__RNG_SEL_Name[FIELD_RNG_SEL])
        except :
            return ("RNG_SEL: Invalid")
    else:
        try :
            return ("RNG_SEL: " + dict_SRC_REL__RNG_SEL_Name_wo_20db[FIELD_RNG_SEL])
        except :
            return ("")

def decode_SRC_REL(SRC_REL, params):
    FIELD_RNG_SEL_BUSY = (SRC_REL & PRISM.SRC_REL_RNG_SEL_BUSY) >> PRISM.SRC_REL_RNG_SEL_BUSY_OFFSET
    FIELD_RNG_SEL = (SRC_REL & PRISM.SRC_REL_RNG_SEL) >> PRISM.SRC_REL_RNG_SEL_OFFSET
    buffer = "[ "
    if params["format"] == '1':
        buffer += "RNG_SEL_BUSY: 1, " if FIELD_RNG_SEL_BUSY else "RNG_SEL_BUSY: 0, "
        buffer += decode_SRC_REL__RNG_SEL(FIELD_RNG_SEL, params)
    else:
        buffer += "RNG_SEL_BUSY: 1, " if FIELD_RNG_SEL_BUSY else ""
        buffer += decode_SRC_REL__RNG_SEL(FIELD_RNG_SEL, params)
    buffer += " ]"
    return buffer

## ---------------------------------------------------------------------------

dict_DIG_REL__GAIN_CTL_Name = {
    0 : " 1x",
    1 : " 2x",
    2 : " 5x",
    3 : "10x",
}

dict_DIG_REL__GAIN_CTL_Name_wo_1x = {
    1 : " 2x",
    2 : " 5x",
    3 : "10x",
}

def decode_DIG_REL__GAIN_CTL(FIELD_GAIN_CTL, params):
    if params["format"] == '1':
        try :
            return ("GAIN_CTL: " + dict_DIG_REL__GAIN_CTL_Name[FIELD_GAIN_CTL])
        except :
            return ("GAIN_CTL: Invalid")
    else:
        try :
            return ("GAIN_CTL: " + dict_DIG_REL__GAIN_CTL_Name_wo_1x[FIELD_GAIN_CTL])
        except :
            return ("")

def decode_DIG_REL(DIG_REL, params):
    FIELD_BUSY = (DIG_REL & PRISM.DIG_REL_BUSY) >> PRISM.DIG_REL_BUSY_OFFSET
    FIELD_UPD_INV = (DIG_REL & PRISM.DIG_REL_UPD_INV) >> PRISM.DIG_REL_UPD_INV_OFFSET
    FIELD_VCM_BAL = (DIG_REL & PRISM.DIG_REL_VCM_BAL) >> PRISM.DIG_REL_VCM_BAL_OFFSET
    FIELD_TERM = (DIG_REL & PRISM.DIG_REL_TERM) >> PRISM.DIG_REL_TERM_OFFSET
    FIELD_GAIN_CTL = (DIG_REL & PRISM.DIG_REL_GAIN_CTL) >> PRISM.DIG_REL_GAIN_CTL_OFFSET

    buffer = "[ "
    if params["format"] == '1':
        buffer += "BUSY: 1, " if FIELD_BUSY else "BUSY: 0, "
        buffer += "UPD_INV: 1, " if FIELD_UPD_INV else "UPD_INV: 0, "
        buffer += "VCM_BAL: 1 - Balanced,     " if FIELD_VCM_BAL else "VCM_BAL: 0 - Not Balanced, "
        buffer += "TERM: 1 - Closed (terminated), " if FIELD_TERM else "TERM: 0 - Open (HighZ),        "
        buffer += decode_DIG_REL__GAIN_CTL(FIELD_GAIN_CTL, params)
    else:
        buffer += "BUSY: 1, " if FIELD_BUSY else ""
        buffer += "UPD_INV: 1, " if FIELD_UPD_INV else ""
        buffer += "VCM_BAL: 1 - Balanced, " if FIELD_VCM_BAL else ""
        buffer += "TERM: 1 - Closed (terminated), " if FIELD_TERM else ""
        buffer += decode_DIG_REL__GAIN_CTL(FIELD_GAIN_CTL, params)
    buffer += " ]"
    return buffer

## ---------------------------------------------------------------------------

dict_DUT_CONNECT__DUT_CON_Name = {
    0 : "Disconnect",
    1 : "Disconnect DSP to DUT",
    2 : "Disconnect ALT to DUT",
    3 : "Disconnect LOOPBACK",
    4 : "Disconnect",
    5 : "Disconnect DSP to DUT",
    6 : "Disconnect ALT to DUT",
    7 : "Disconnect LOOPBACK",
    8 : "NOP",
    9 : "Connect DUT to DSP SE",
    10: "Connect DUT to ALT SE",
    11: "Connect LOOPBACK SE",
    12: "NOP",
    13: "Connect DUT to DSP DIFF",
    14: "Connect DUT to ALT DIFF",
    15: "Connect LOOPBACK DIFF",
    }

dict_DUT_CONNECT__DUT_CON_Name_wo_Disconnect = {
    9 : "Connect DUT to DSP SE",
    10: "Connect DUT to ALT SE",
    11: "Connect LOOPBACK SE",
    13: "Connect DUT to DSP DIFF",
    14: "Connect DUT to ALT DIFF",
    15: "Connect LOOPBACK DIFF",
    }

def decode_DUT_CONNECT__DUT_CON(FIELD_DUT_CON, params):
    if params["format"] == '1':
        try :
            return ("DUT_CON: " + dict_DUT_CONNECT__DUT_CON_Name[FIELD_DUT_CON])
        except :
            return ("DUT_CON: Invalid")
    else:
        try :
            return ("DUT_CON: " + dict_DUT_CONNECT__DUT_CON_Name_wo_Disconnect[FIELD_DUT_CON])
        except :
            return ("")

def decode_DUT_CONNECT(DUT_CONNECT, params):
    FIELD_BUSY = (DUT_CONNECT & PRISM.DUT_CONNECT_BUSY) >> PRISM.DUT_CONNECT_BUSY_OFFSET
    FIELD_UPD_INV = (DUT_CONNECT & PRISM.DUT_CONNECT_UPD_INV) >> PRISM.DUT_CONNECT_UPD_INV_OFFSET
    FIELD_DUT_CON = (DUT_CONNECT & PRISM.DUT_CONNECT_DUT_CON) >> PRISM.DUT_CONNECT_DUT_CON_OFFSET

    buffer = "[ "
    if params["format"] == '1':
        buffer += "BUSY: 1, " if FIELD_BUSY else "BUSY: 0, "
        buffer += "UPD_INV: 1, " if FIELD_UPD_INV else "UPD_INV: 0, "
        buffer += decode_DUT_CONNECT__DUT_CON(FIELD_DUT_CON, params)
    else:
        buffer += "BUSY: 1, " if FIELD_BUSY else ""
        buffer += "UPD_INV: 1, " if FIELD_UPD_INV else ""
        buffer += decode_DUT_CONNECT__DUT_CON(FIELD_DUT_CON, params)
    buffer += " ]"
    return buffer

## ---------------------------------------------------------------------------

dict_VCM_CONNECT__VCM_CON_Name = {
    0 : "GND to VCM",
    1 : "Internal DAC to VCM",
    2 : "External DUT_VCM to VCM",
    3 : "External DUT_VCM to VCM",
    }

dict_VCM_CONNECT__VCM_CON_Name_wo_GND = {
    1 : "Internal DAC to VCM",
    2 : "External DUT_VCM to VCM",
    3 : "External DUT_VCM to VCM",
    }

def decode_VCM_CONNECT__VCM_CON(FIELD_VCM_CON, params):
    if params["format"] == '1':
        try :
            return ("VCM_CON: " + dict_VCM_CONNECT__VCM_CON_Name[FIELD_VCM_CON])
        except :
            return ("VCM_CON: Invalid")
    else:
        try :
            return ("VCM_CON: " + dict_VCM_CONNECT__VCM_CON_Name_wo_GND[FIELD_VCM_CON])
        except :
            return ("")

def decode_VCM_CONNECT(VCM_CONNECT, params):
    FIELD_BUSY = (VCM_CONNECT & PRISM.VCM_CONNECT_BUSY) >> PRISM.VCM_CONNECT_BUSY_OFFSET
    FIELD_UPD_INV = (VCM_CONNECT & PRISM.VCM_CONNECT_UPD_INV) >> PRISM.VCM_CONNECT_UPD_INV_OFFSET
    FIELD_VCM_MUX = (VCM_CONNECT & PRISM.VCM_CONNECT_VCM_MUX) >> PRISM.VCM_CONNECT_VCM_MUX_OFFSET
    FIELD_VCM_ALT = (VCM_CONNECT & PRISM.VCM_CONNECT_VCM_ALT) >> PRISM.VCM_CONNECT_VCM_ALT_OFFSET
    FIELD_VCM_CON = (VCM_CONNECT & PRISM.VCM_CONNECT_VCM_CON) >> PRISM.VCM_CONNECT_VCM_CON_OFFSET

    buffer = "[ "
    if params["format"] == '1':
        buffer += "BUSY: 1, " if FIELD_BUSY else "BUSY: 0, "
        buffer += "UPD_INV: 1, " if FIELD_UPD_INV else "UPD_INV: 0, "
        buffer += "VCM_MUX: 1 - VCM2, " if FIELD_VCM_MUX else "VCM_MUX: 0 - VCM1, "
        buffer += "VCM_ALT: 1 - connect DUT_VCM to ALT,    " if FIELD_VCM_ALT else "VCM_ALT: 0 - disconnect DUT_VCM to ALT, "
        buffer += decode_VCM_CONNECT__VCM_CON(FIELD_VCM_CON, params)
    else:
        buffer += "BUSY: 1, " if FIELD_BUSY else ""
        buffer += "UPD_INV: 1, " if FIELD_UPD_INV else ""
        buffer += "VCM_MUX: 1 - VCM2, " if FIELD_VCM_MUX else ""
        buffer += "VCM_ALT: 1 - connect DUT_VCM to ALT,    " if FIELD_VCM_ALT else ""
        buffer += decode_VCM_CONNECT__VCM_CON(FIELD_VCM_CON, params)
    buffer += " ]"
    return buffer

## ---------------------------------------------------------------------------

def decode_DBG_DUT_CONNECT_1(DBG_DUT_CONNECT_1, params):
    FIELD_DUT_VCM_ALT = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_VCM_ALT) >> PRISM.DBG_DUT_CONNECT_1_DUT_VCM_ALT_OFFSET
    FIELD_MB_VCM = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_MB_VCM) >> PRISM.DBG_DUT_CONNECT_1_MB_VCM_OFFSET
    FIELD_VCM_DAC = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_VCM_DAC) >> PRISM.DBG_DUT_CONNECT_1_VCM_DAC_OFFSET
    FIELD_DUT_VCM_2 = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_VCM_2) >> PRISM.DBG_DUT_CONNECT_1_DUT_VCM_2_OFFSET
    FIELD_DUT_VCM_1 = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_VCM_1) >> PRISM.DBG_DUT_CONNECT_1_DUT_VCM_1_OFFSET
    FIELD_DUT_ALT_N = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_ALT_N) >> PRISM.DBG_DUT_CONNECT_1_DUT_ALT_N_OFFSET
    FIELD_LOOP_N = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_LOOP_N) >> PRISM.DBG_DUT_CONNECT_1_LOOP_N_OFFSET
    FIELD_MB_N = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_MB_N) >> PRISM.DBG_DUT_CONNECT_1_MB_N_OFFSET
    FIELD_DUT_BN = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_BN) >> PRISM.DBG_DUT_CONNECT_1_DUT_BN_OFFSET
    FIELD_DUT_AN = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_AN) >> PRISM.DBG_DUT_CONNECT_1_DUT_AN_OFFSET
    FIELD_DUT_ALT_P = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_ALT_P) >> PRISM.DBG_DUT_CONNECT_1_DUT_ALT_P_OFFSET
    FIELD_LOOP_P = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_LOOP_P) >> PRISM.DBG_DUT_CONNECT_1_LOOP_P_OFFSET
    FIELD_MB_P = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_MB_P) >> PRISM.DBG_DUT_CONNECT_1_MB_P_OFFSET
    FIELD_DUT_BP = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_BP) >> PRISM.DBG_DUT_CONNECT_1_DUT_BP_OFFSET
    FIELD_DUT_AP = (DBG_DUT_CONNECT_1 & PRISM.DBG_DUT_CONNECT_1_DUT_AP) >> PRISM.DBG_DUT_CONNECT_1_DUT_AP_OFFSET

    buffer = "[ "
    if params["format"] == '1':
        buffer += "DUT_VCM_ALT: 1, " if FIELD_DUT_VCM_ALT else "DUT_VCM_ALT: 0, "
        buffer += "MB_VCM: 1, "      if FIELD_MB_VCM      else "MB_VCM: 0, "
        buffer += "VCM_DAC: 1, "     if FIELD_VCM_DAC     else "VCM_DAC: 0, "
        buffer += "DUT_VCM_2: 1, "   if FIELD_DUT_VCM_2   else "DUT_VCM_2: 0, "
        buffer += "DUT_VCM_1: 1, "   if FIELD_DUT_VCM_1   else "DUT_VCM_1: 0, "
        buffer += "DUT_ALT_N: 1, "   if FIELD_DUT_ALT_N   else "DUT_ALT_N: 0, "
        buffer += "LOOP_N: 1, "      if FIELD_LOOP_N      else "LOOP_N: 0, "
        buffer += "MB_N: 1, "        if FIELD_MB_N        else "MB_N: 0, "
        buffer += "DUT_BN: 1, "      if FIELD_DUT_BN      else "DUT_BN: 0, "
        buffer += "DUT_AN: 1, "      if FIELD_DUT_AN      else "DUT_AN: 0, "
        buffer += "DUT_ALT_P: 1, "   if FIELD_DUT_ALT_P   else "DUT_ALT_P: 0, "
        buffer += "MB_P: 1, "        if FIELD_MB_P        else "MB_P: 0, "
        buffer += "DUT_BP: 1, "      if FIELD_DUT_BP      else "DUT_BP: 0, "
        buffer += "DUT_AP: 1, "      if FIELD_DUT_AP      else "DUT_AP: 0, "
    else:
        buffer += "DUT_VCM_ALT: 1, " if FIELD_DUT_VCM_ALT else ""
        buffer += "MB_VCM: 1, "      if FIELD_MB_VCM      else ""
        buffer += "VCM_DAC: 1, "     if FIELD_VCM_DAC     else ""
        buffer += "DUT_VCM_2: 1, "   if FIELD_DUT_VCM_2   else ""
        buffer += "DUT_VCM_1: 1, "   if FIELD_DUT_VCM_1   else ""
        buffer += "DUT_ALT_N: 1, "   if FIELD_DUT_ALT_N   else ""
        buffer += "LOOP_N: 1, "      if FIELD_LOOP_N      else ""
        buffer += "MB_N: 1, "        if FIELD_MB_N        else ""
        buffer += "DUT_BN: 1, "      if FIELD_DUT_BN      else ""
        buffer += "DUT_AN: 1, "      if FIELD_DUT_AN      else ""
        buffer += "DUT_ALT_P: 1, "   if FIELD_DUT_ALT_P   else ""
        buffer += "MB_P: 1, "        if FIELD_MB_P        else ""
        buffer += "DUT_BP: 1, "      if FIELD_DUT_BP      else ""
        buffer += "DUT_AP: 1, "      if FIELD_DUT_AP      else ""
    buffer += " ]"
    return buffer

## ---------------------------------------------------------------------------

def decode_DBG_DIG_CONNECT(DBG_DIG_CONNECT, params):
    FIELD_DIG_TERM_BAL = (DBG_DIG_CONNECT & PRISM.DBG_DIG_CONNECT_DIG_TERM_BAL) >> PRISM.DBG_DIG_CONNECT_DIG_TERM_BAL_OFFSET
    FIELD_DIG_TERM_N = (DBG_DIG_CONNECT & PRISM.DBG_DIG_CONNECT_DIG_TERM_N) >> PRISM.DBG_DIG_CONNECT_DIG_TERM_N_OFFSET
    FIELD_DIG_TERM_P = (DBG_DIG_CONNECT & PRISM.DBG_DIG_CONNECT_DIG_TERM_P) >> PRISM.DBG_DIG_CONNECT_DIG_TERM_P_OFFSET

    buffer = "[ "
    if params["format"] == '1':
        buffer += "DIG_TERM_BAL: 1, " if FIELD_DIG_TERM_BAL else "DIG_TERM_BAL: 0, "
        buffer += "DIG_TERM_N: 1, "   if FIELD_DIG_TERM_N   else "DIG_TERM_N: 0, "
        buffer += "DIG_TERM_P: 1, "   if FIELD_DIG_TERM_P   else "DIG_TERM_P: 0, "
    else:
        buffer += "DIG_TERM_BAL: 1, " if FIELD_DIG_TERM_BAL else ""
        buffer += "DIG_TERM_N: 1, "   if FIELD_DIG_TERM_N   else ""
        buffer += "DIG_TERM_P: 1, "   if FIELD_DIG_TERM_P   else ""
    buffer += " ]"
    return buffer

## ---------------------------------------------------------------------------

def decode_CAL_REL(CAL_REL, params):
    FIELD_BUSY = (CAL_REL & PRISM.CAL_REL_BUSY) >> PRISM.CAL_REL_BUSY_OFFSET
    FIELD_CAL_LO = (CAL_REL & PRISM.CAL_REL_CAL_LO) >> PRISM.CAL_REL_CAL_LO_OFFSET
    FIELD_CAL_HI = (CAL_REL & PRISM.CAL_REL_CAL_HI) >> PRISM.CAL_REL_CAL_HI_OFFSET

    buffer = "[ "
    if params["format"] == '1':
        buffer += "BUSY: 1, "   if FIELD_BUSY   else "BUSY: 0, "
        buffer += "CAL_LO: 1, " if FIELD_CAL_LO else "CAL_LO: 0, "
        buffer += "CAL_HI: 1, " if FIELD_CAL_HI else "CAL_HI: 0, "
    else:
        buffer += "BUSY: 1, "   if FIELD_BUSY   else ""
        buffer += "CAL_LO: 1, " if FIELD_CAL_LO else ""
        buffer += "CAL_HI: 1, " if FIELD_CAL_HI else ""
    buffer += " ]"
    return buffer

## ---------------------------------------------------------------------------

################################################################################
# class provides access to SWITCH (Relay control) elements
################################################################################
#
class SwitchControl:

    ############################################################################
    @staticmethod
    def connect(params):

        ## Step 1 : Parse the --connect --disconnect, --open, and --close options
        flags_c = rdict()
        if "--connect" in params["options"]:
            for arg in params["connect"].split(','):
                flags_c[arg.upper()] = 1;

            for key in flags_c:
                list_c = ["DSP_SE", "ALT_SE", "LB_SE", "DSP_DIFF", "ALT_DIFF", "LB_DIFF", ## DUT_CONNECT
                          "VCM_MUX_VCM1", "VCM_MUX_VCM2", "VCM_ALT_DUT", "VCM_CON_MODE_GND", "VCM_CON_MODE_DAC", "VCM_CON_MODE_DUT", ## Register: VCM_CONNECT
                          "VCM_BAL", "TERM", "DIG_GAIN_1X", "DIG_GAIN_2X", "DIG_GAIN_5X", "DIG_GAIN_10X", ## Register: DIG_REL
                          "SRC_RNG_20DB", "SRC_RNG_6DB", "SRC_RNG_BYPASS"] ## Register: SRC_REL
                if key not in list_c:
                    print("Unsupported --connect switch '%s' detected." % key)
                    print("      Valid --connect switch options are: ", list_c)
                    return

        flags_d = rdict()
        if "--disconnect" in params["options"]:
            for arg in params["disconnect"].split(','):
                flags_d[arg.upper()] = 1;

            for key in flags_d:
                list_d = ["CURRENT", "DSP_SE", "DSP_DIFF", "ALT_SE", "ALT_DIFF", "LB_SE", "LB_DIFF", ## DUT_CONNECT
                          "VCM_ALT_DUT", ## Register: VCM_CONNECT
                          "VCM_BAL", "TERM", ## Register: DIG_REL
                          "SRC_RNG"] ## Register: SRC_REL
                if key not in list_d:
                    print("Unsupported --disconnect switch '%s' detected." % key)
                    print("      Valid --disconnect switch options are: ", list_d)
                    return

        flags_oc = rdict()
        if "--open" in params["options"] or "--close" in params["options"]:
            if "--open" in params["options"]:
                for arg in params["open"].split(','):
                    flags_oc[arg.upper()] = 0;
            if "--close" in params["options"]:
                for arg in params["close"].split(','):
                    flags_oc[arg.upper()] = 1;

            for key in flags_oc:
                list_oc = ["DUT_VCM_ALT", "MB_VCM", "VCM_DAC", "DUT_VCM_2", "DUT_VCM_1", "DUT_ALT_N", "LOOP_N", "MB_N", "DUT_BN", "DUT_AN", "DUT_ALT_P", "LOOP_P", "MB_P", "DUT_BP", "DUT_AP", ## DBG_DUT_CONNECT_1
                           "DIG_TERM_BAL", "DIG_TERM_N", "DIG_TERM_P", ## Register: DBG_DIG_CONNECT
                           "DIG_REL_VCM_BAL", "DIG_REL_TERM", ## Register: DIG_REL
                           "CAL_LO", "CAL_HI"] ## Register: CAL_REF
                if key not in list_oc:
                    print("Unsupported --open/--close switch '%s' detected." % key)
                    print("      Valid --open/--close switch options are: ", list_oc)
                    return

        ## Step 2 : Perform the --disconnect
        regVal_DC_d = 0
        regVal_VC_d = 0
        regVal_DR_d = 0
        regVal_SR_d = 0
        for key in flags_d:
            ## DUT_CONNECT
            if   key == "CURRENT":  regVal_DC_d |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x00 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "DSP_SE":   regVal_DC_d |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x01 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "DSP_DIFF": regVal_DC_d |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x01 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "ALT_SE":   regVal_DC_d |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x02 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "ALT_DIFF": regVal_DC_d |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x02 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "LB_SE":    regVal_DC_d |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x03 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "LB_DIFF":  regVal_DC_d |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x03 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            ## VCM_CONNECT
            if   key == "VCM_ALT_DUT": regVal_VC_d |= PRISM.VCM_CONNECT_VCM_ALT_WE | (0x00 << PRISM.VCM_CONNECT_VCM_ALT_OFFSET)
            ## DIG_REL
            if   key == "VCM_BAL": regVal_DR_d |= PRISM.DIG_REL_VCM_BAL_WE | (0x00 << PRISM.DIG_REL_VCM_BAL_OFFSET)
            if   key == "TERM"   : regVal_DR_d |= PRISM.DIG_REL_TERM_WE    | (0x00 << PRISM.DIG_REL_TERM_OFFSET)
            ## SRC_REL
            if   key == "SRC_RNG": regVal_SR_d |= PRISM.SRC_REL_RNG_SEL_WE | (0x03 << PRISM.SRC_REL_RNG_SEL_OFFSET)

        if regVal_DC_d > 0:
            filter_poke(params=params, regName="DUT_CONNECT", regValue=regVal_DC_d)

        if regVal_VC_d > 0:
            filter_poke(params=params, regName="VCM_CONNECT", regValue=regVal_VC_d)

        if regVal_DR_d > 0:
            filter_poke(params=params, regName="DIG_REL", regValue=regVal_DR_d)

        if regVal_SR_d > 0:
            filter_poke(params=params, regName="SRC_REL", regValue=regVal_SR_d)

        ## Step 3 : Perform the --connect
        regVal_DC_c = 0
        regVal_VC_c = 0
        regVal_DR_c = 0
        regVal_SR_c = 0
        for key in flags_c:
            ## DUT_CONNECT
            if   key == "DSP_SE":   regVal_DC_c |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x09 << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "ALT_SE":   regVal_DC_c |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x0A << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "LB_SE":    regVal_DC_c |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x0B << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "DSP_DIFF": regVal_DC_c |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x0D << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "ALT_DIFF": regVal_DC_c |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x0E << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            elif key == "LB_DIFF":  regVal_DC_c |= PRISM.DUT_CONNECT_DUT_CON_WE | (0x0F << PRISM.DUT_CONNECT_DUT_CON_OFFSET)
            ## VCM_CONNECT
            if   key == "VCM_MUX_VCM1":     regVal_VC_c |= PRISM.VCM_CONNECT_VCM_MUX_WE | (0x00 << PRISM.VCM_CONNECT_VCM_MUX_OFFSET)
            elif key == "VCM_MUX_VCM2":     regVal_VC_c |= PRISM.VCM_CONNECT_VCM_MUX_WE | (0x01 << PRISM.VCM_CONNECT_VCM_MUX_OFFSET)
            if   key == "VCM_ALT_DUT":      regVal_VC_c |= PRISM.VCM_CONNECT_VCM_ALT_WE | (0x01 << PRISM.VCM_CONNECT_VCM_ALT_OFFSET)
            if   key == "VCM_CON_MODE_GND": regVal_VC_c |= PRISM.VCM_CONNECT_VCM_CON_WE | (0x00 << PRISM.VCM_CONNECT_VCM_CON_OFFSET)
            elif key == "VCM_CON_MODE_DAC": regVal_VC_c |= PRISM.VCM_CONNECT_VCM_CON_WE | (0x01 << PRISM.VCM_CONNECT_VCM_CON_OFFSET)
            elif key == "VCM_CON_MODE_DUT": regVal_VC_c |= PRISM.VCM_CONNECT_VCM_CON_WE | (0x02 << PRISM.VCM_CONNECT_VCM_CON_OFFSET)
            ## DIG_REL
            if   key == "VCM_BAL":      regVal_DR_c |= PRISM.DIG_REL_VCM_BAL_WE  | (0x01 << PRISM.DIG_REL_VCM_BAL_OFFSET)
            if   key == "TERM":         regVal_DR_c |= PRISM.DIG_REL_TERM_WE     | (0x01 << PRISM.DIG_REL_TERM_OFFSET)
            if   key == "DIG_GAIN_1X":  regVal_DR_c |= PRISM.DIG_REL_GAIN_CTL_WE | (0x00 << PRISM.DIG_REL_GAIN_CTL_OFFSET)
            elif key == "DIG_GAIN_2X":  regVal_DR_c |= PRISM.DIG_REL_GAIN_CTL_WE | (0x01 << PRISM.DIG_REL_GAIN_CTL_OFFSET)
            elif key == "DIG_GAIN_5X":  regVal_DR_c |= PRISM.DIG_REL_GAIN_CTL_WE | (0x02 << PRISM.DIG_REL_GAIN_CTL_OFFSET)
            elif key == "DIG_GAIN_10X": regVal_DR_c |= PRISM.DIG_REL_GAIN_CTL_WE | (0x03 << PRISM.DIG_REL_GAIN_CTL_OFFSET)
            ## SRC_REL
            if   key == "SRC_RNG_20DB":   regVal_SR_c |= PRISM.SRC_REL_RNG_SEL_WE | (0x00 << PRISM.SRC_REL_RNG_SEL_OFFSET)
            elif key == "SRC_RNG_6DB":    regVal_SR_c |= PRISM.SRC_REL_RNG_SEL_WE | (0x01 << PRISM.SRC_REL_RNG_SEL_OFFSET)
            elif key == "SRC_RNG_BYPASS": regVal_SR_c |= PRISM.SRC_REL_RNG_SEL_WE | (0x02 << PRISM.SRC_REL_RNG_SEL_OFFSET)

        if regVal_DC_c > 0:
            filter_poke(params=params, regName="DUT_CONNECT", regValue=regVal_DC_c)

        if regVal_VC_c > 0:
            filter_poke(params=params, regName="VCM_CONNECT", regValue=regVal_VC_c)

        if regVal_DR_c > 0:
            filter_poke(params=params, regName="DIG_REL", regValue=regVal_DR_c)

        if regVal_SR_c > 0:
            filter_poke(params=params, regName="SRC_REL", regValue=regVal_SR_c)

        ## Step 4 : Perform the --open and --close
        regVal_DDC1_oc = 0
        regVal_DDC_oc = 0
        regVal_CR_oc = 0
        regVal_DR_oc = 0
        for key in flags_oc:
            ## DBG_DUT_CONNECT_1
            if key == "DUT_VCM_ALT": regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_VCM_ALT_WE | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_VCM_ALT)
            if key == "MB_VCM":      regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_MB_VCM_WE      | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_MB_VCM     )
            if key == "VCM_DAC":     regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_VCM_DAC_WE     | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_VCM_DAC    )
            if key == "DUT_VCM_2":   regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_VCM_2_WE   | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_VCM_2  )
            if key == "DUT_VCM_1":   regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_VCM_1_WE   | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_VCM_1  )
            if key == "DUT_ALT_N":   regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_ALT_N_WE   | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_ALT_N  )
            if key == "LOOP_N":      regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_LOOP_N_WE      | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_LOOP_N     )
            if key == "MB_N":        regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_MB_N_WE        | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_MB_N       )
            if key == "DUT_BN":      regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_BN_WE      | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_BN     )
            if key == "DUT_AN":      regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_AN_WE      | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_AN     )
            if key == "DUT_ALT_P":   regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_ALT_P_WE   | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_ALT_P  )
            if key == "LOOP_P":      regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_LOOP_P_WE      | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_LOOP_P     )
            if key == "MB_P":        regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_MB_P_WE        | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_MB_P       )
            if key == "DUT_BP":      regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_BP_WE      | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_BP     )
            if key == "DUT_AP":      regVal_DDC1_oc |= PRISM.DBG_DUT_CONNECT_1_DUT_AP_WE      | (flags_oc[key] * PRISM.DBG_DUT_CONNECT_1_DUT_AP     )
            ## DBG_DIG_CONNECT
            if key == "DIG_TERM_BAL": regVal_DDC_oc |= PRISM.DBG_DIG_CONNECT_DIG_TERM_BAL_WE | (flags_oc[key] * PRISM.DBG_DIG_CONNECT_DIG_TERM_BAL)
            if key == "DIG_TERM_N":   regVal_DDC_oc |= PRISM.DBG_DIG_CONNECT_DIG_TERM_N_WE   | (flags_oc[key] * PRISM.DBG_DIG_CONNECT_DIG_TERM_N  )
            if key == "DIG_TERM_P":   regVal_DDC_oc |= PRISM.DBG_DIG_CONNECT_DIG_TERM_P_WE   | (flags_oc[key] * PRISM.DBG_DIG_CONNECT_DIG_TERM_P  )
            ## CAL_REL
            if key == "CAL_LO": regVal_CR_oc |= PRISM.CAL_REL_CAL_LO_WE | (flags_oc[key] * PRISM.CAL_REL_CAL_LO)
            if key == "CAL_HI": regVal_CR_oc |= PRISM.CAL_REL_CAL_HI_WE | (flags_oc[key] * PRISM.CAL_REL_CAL_HI)
            ## DIG_REL
            if key == "DIG_REL_VCM_BAL": regVal_DR_oc |= PRISM.DIG_REL_VCM_BAL_WE | ((0 if flags_oc[key] else 1) * PRISM.DIG_REL_VCM_BAL)
            if key == "DIG_REL_TERM":    regVal_DR_oc |= PRISM.DIG_REL_TERM_WE    | (flags_oc[key] * PRISM.DIG_REL_TERM)

        if regVal_DDC1_oc > 0:
            filter_poke(params=params, regName="DBG_DUT_CONNECT_1", regValue=regVal_DDC1_oc)

        if regVal_DDC_oc > 0:
            filter_poke(params=params, regName="DBG_DIG_CONNECT", regValue=regVal_DDC_oc)

        if regVal_CR_oc > 0:
            filter_poke(params=params, regName="CAL_REL", regValue=regVal_CR_oc)

        if regVal_DR_oc > 0:
            filter_poke(params=params, regName="DIG_REL", regValue=regVal_DR_oc)

    ############################################################################
    @staticmethod
    def dump(params):

        if params["format"] == 'default':
            params.args = [ "peek", "CAL_REL", "DBG_DIG_CONNECT", "DBG_DUT_CONNECT_1", "DIG_REL", "DUT_CONNECT", "SRC_REL", "VCM_CONNECT" ]
            peek(params)
            return

        pin_format = '%s%*s%5s%5s%4s%4s %*s' ## (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName)
        nameLen = -max((params.pins.nameLen[0] + 1), 4)
        resLen = -(max (12, params.pins.nameLen[2] + 1))
        tab = " "*4

        print((pin_format % (tab, nameLen, "Pin", "Site", "Slot", "Seg", "Ch", resLen, "Resource")))
        print((pin_format % (tab, nameLen, "----","----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1))))

        ## Fill in the switch register dictionary for given pins
        switch_reg_dict = rdict()
        for pin in params.pins:
            reg = regfile(pin)
            z = Pins()
            z.append(pin)
            for reg_name, reg_addr in [("SRC_REL", PRISM.SRC_REL),
                                       ("DIG_REL", PRISM.DIG_REL),
                                       ("DUT_CONNECT", PRISM.DUT_CONNECT),
                                       ("VCM_CONNECT", PRISM.VCM_CONNECT),
                                       ("DBG_DUT_CONNECT_1", PRISM.DBG_DUT_CONNECT_1),
                                       ("DBG_DIG_CONNECT", PRISM.DBG_DIG_CONNECT),
                                       ("CAL_REL", PRISM.CAL_REL)]:
                resources, step, text = find.resources(reg_name)
                if z.filter(channels=resources, step=step):
                    ## print "%s is valid for pin" % (reg_name)
                    switch_reg_dict[pin][reg_name] = reg.peek(reg_addr)

        ## Display the switch register dictionary
        ## switch_reg_dict.dump()
        decoders = None
        for pin in params.pins:
            key_1 = pin
            print(pin_format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen, pin.channelName))
            print(pin_format % (tab, nameLen, "----","----", "----", "---", "---", resLen, "-"*(abs(resLen) - 1)))
            for key_2 in sorted(list(switch_reg_dict[key_1])):
                regName = key_2
                regValue = switch_reg_dict[key_1][key_2]

                if regName == "SRC_REL":           print("%s%s %-20s 0x%08x %s" % (tab, tab, regName, regValue, decode_SRC_REL(regValue, params)))
                if regName == "DIG_REL":           print("%s%s %-20s 0x%08x %s" % (tab, tab, regName, regValue, decode_DIG_REL(regValue, params)))
                if regName == "DUT_CONNECT":       print("%s%s %-20s 0x%08x %s" % (tab, tab, regName, regValue, decode_DUT_CONNECT(regValue, params)))
                if regName == "VCM_CONNECT":       print("%s%s %-20s 0x%08x %s" % (tab, tab, regName, regValue, decode_VCM_CONNECT(regValue, params)))
                if regName == "DBG_DUT_CONNECT_1": print("%s%s %-20s 0x%08x %s" % (tab, tab, regName, regValue, decode_DBG_DUT_CONNECT_1(regValue, params)))
                if regName == "DBG_DIG_CONNECT":   print("%s%s %-20s 0x%08x %s" % (tab, tab, regName, regValue, decode_DBG_DIG_CONNECT(regValue, params)))
                if regName == "CAL_REL":           print("%s%s %-20s 0x%08x %s" % (tab, tab, regName, regValue, decode_CAL_REL(regValue, params)))
            print()


    ############################################################################
    @staticmethod
    def dispatch(params):
        """
    switch dump                 - Displays state of DUT_CONNECT, DBG_DUT_CONNECT_1, DBG_DIG_CONNECT registers
    switch --connect=<arg>      - Connects one or more of following sub-systems:
        DSP_SE, DSP_DIFF, ALT_SE, ALT_DIFF, LB_SE, LB_DIFF                 (of Register: DUT_CONNECT)
        VCM_MUX_VCM1, VCM_MUX_VCM2, VCM_ALT_DUT, VCM_CON_MODE_GND, VCM_CON_MODE_DAC, VCM_CON_MODE_DUT (of Register: VCM_CONNECT)
        VCM_BAL, TERM, DIG_GAIN_1X, DIG_GAIN_2X, DIG_GAIN_5X, DIG_GAIN_10X (of Register: DIG_REL)
        SRC_RNG_20DB, SRC_RNG_6DB, SRC_RNG_BYPASS                          (of Register: SRC_REL)
    switch --disconnect=<arg>   - Disconnects one or more of following sub-systems:
        CURRENT, DSP_SE, DSP_DIFF, ALT_SE, ALT_DIFF, LB_SE, LB_DIFF (of Register: DUT_CONNECT)
        VCM_ALT_DUT                                                 (of Register: VCM_CONNECT)
        VCM_BAL, TERM                                               (of Register: DIG_REL)
        SRC_RNG                                                     (of Register: SRC_REL)
    switch --open=<arg>         - Opens one or more of following relays:
        DUT_VCM_ALT, MB_VCM, VCM_DAC, DUT_VCM_2, DUT_VCM_1, DUT_ALT_N, LOOP_N, MB_N, DUT_BN, DUT_AN, DUT_ALT_P, LOOP_P, MB_P, DUT_BP, DUT_AP (of Register: DBG_DUT_CONNECT_1)
        DIG_TERM_BAL, DIG_TERM_N, DIG_TERM_P (of Register: DBG_DIG_CONNECT)
        DIG_REL_VCM_BAL, DIG_REL_TERM        (of Register: DIG_REL)
        CAL_LO, CAL_HI                       (of Register: CAL_REL)
    switch --close=<arg>        - Closes one or more of following relays:
        DUT_VCM_ALT, MB_VCM, VCM_DAC, DUT_VCM_2, DUT_VCM_1, DUT_ALT_N, LOOP_N, MB_N, DUT_BN, DUT_AN, DUT_ALT_P, LOOP_P, MB_P, DUT_BP, DUT_AP (of Register: DBG_DUT_CONNECT_1)
        DIG_TERM_BAL, DIG_TERM_N, DIG_TERM_P (of Register: DBG_DIG_CONNECT)
        DIG_REL_VCM_BAL, DIG_REL_TERM        (of Register: DIG_REL)
        CAL_LO, CAL_HI                       (of Register: CAL_REL)

    Note: given in the same command options dump, --connect, --disconnect, --open, and --close are executed in the following order:
        --disconnect
        --connect
        --open
        --close
        dump

Examples:
    prism switch dump                           --pins=a1,d1  // Display connection state for AWG1 and DIG1 pins
    prism switch --connect=DSP_DIFF             --pins=a1,d1  // Connect pins a1, d1 in DSP_DIFF mode
    prism switch --connect=VCM_CON_MODE_GND     --pins=a1,d1  // Set VcmMode to GND for a1,d1 pins
    prism switch --connect=VCM_BAL,DIG_GAIN_10X --pins=d1,d2  // Set DIG_REL gain to 10X and balanced mode for d1,d2 pins
    prism switch --disconnect=TERM              --pins=d1,d2  // Disconnect TERM relay for d1,d2 pins
    prism switch --open=CAL_HI --close=CAL_LO   --pins=d1,d2  // Open CAL_HI and close CAL_LO relay for d1,d2 pins
"""
        valid_option = False
        if "--connect" in params['options'] or "--disconnect" in params["options"] or "--open" in params["options"] or "--close" in params["options"]:
            valid_option = True
            SwitchControl.connect(params)
        if "dump" in params['args'] or "--dump" in params['options']:
            valid_option = True
            SwitchControl.dump(params)
        if valid_option == False:
            print(SwitchControl.dispatch.__doc__)


################################################################################
#
registry['commands']['switch'] = SwitchControl.dispatch, "Switch (Relay control) command"
registry['help']['commands']['switch'] = SwitchControl.dispatch.__doc__
