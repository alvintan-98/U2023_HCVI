#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import mpt_eval_log, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI
pe_inter_train_setup_mem_dict    = mpt_eval_log.pe_inter_train_setup_mem_dict
clock_setup_mem_dict = mpt_eval_log.clock_setup_mem_dict
status_mem_dict = mpt_eval_log.status_mem_dict

# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias                = dict()

toInt = mpt_eval_log.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = mpt_eval_log.refresh

# Call this function to refresh data in pe_inter_train_setup_mem_dict
getPEtrainningSetupData = mpt_eval_log.getPEtrainningSetupData


# Call this function to refresh data in clock_setup_mem_dict
getClock_SetupData = mpt_eval_log.getClock_SetupData

# Call this function to refresh data in status_mem_dict
getStatusData = mpt_eval_log.getStatusData



#global variables........................
cmd_raw=""


# This block contains definitions of command functions
# and validation functions

checkSlot = mpt_eval_log.checkSlot
checkState = mpt_eval_log.checkState

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return mpt_eval_log.getLastError()


#===========clock Setup=============================================================================
def mtyp(arg_raw):
    if (not mtyp_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_eval_log.setmtyp(values[0])
def mtyp_val(arg):
        
    values = getRawValues(arg)
    

    if(len(values) > 1):
        mpt_eval_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_eval_log.printError("ERROR: Too few arguments")
        return False
    
    #if (toInt(values[0]) < 0 or toInt(values[0]) > 1) or (values[0] != "minor" or values[0] != "major"):
        #if(values[0] != "minor" or values[0] != "major"):
        #mpt_eval_log.printError("ERROR: Value out of range->Enter minor or 0 OR major or 1")
                #return False
    return True

def rcnt(arg_raw):
    if (not rcnt_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_eval_log.setrcnt(values[0])

def rcnt_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_eval_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_eval_log.printError("ERROR: Too few arguments")
        return False
        
    if (toInt(values[0]) < 0 or toInt(values[0]) > 8191):
        mpt_eval_log.printError("ERROR: Value out of range->Enter 0-13-bit value")
        return False

    return True


def dcnt(arg_raw):
        if (not dcnt_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdcnt(values[0])

def dcnt_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 32767):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0-15-bit value")

                return False
        return True

def fmsk(arg_raw):
        if (not fmsk_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setfmsk(values[0])

def fmsk_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return True

def lpen(arg_raw):
        if (not lpen_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setlpen(values[0])

def lpen_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return True

def preq(arg_raw):
        if (not preq_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setpreq(values[0])

def preq_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return True

def sper(arg_raw):
        if (not sper_val(arg_raw)):
                return False

        values = getValues(arg_raw)
    

        return mpt_eval_log.setsper(float(values[0]))

def sper_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (float(values[0]) < 7.5 or float(values[0]) > 15):
                mpt_eval_log.printError("ERROR: Value out of range->Enter Value bwteen 7.5 - 15 ns")

                return False
        return True

def sfrq(arg_raw):
        if (not sfrq_val(arg_raw)):
                return False

        values = getValues(arg_raw)
        return mpt_eval_log.setsfrq(values[0])

def sfrq_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (float(values[0]) < 66.67 or float(values[0]) > 133.0):
                mpt_eval_log.printError("ERROR: Value out of range->Enter value between 66.67 - 133 MHz")

                return False
        return True

def dpow(arg_raw):
        if (not dpow_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdpow(values[0])

def dpow_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 16384):
                mpt_eval_log.printError("ERROR: Value out of range->Enter value between 0 -16384")

                return False
        return True

def drpa(arg_raw):
        if (not drpa_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdrpa(values[0])

def drpa_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 127):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 127 value")

                return False
        return True

def drpd(arg_raw):
        if (not drpd_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdrpd(values[0], values[1])

def drpd_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 65535):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 65535 (0xFFFF) value")
        return False
    elif (toInt(values[1]) < 0 or toInt(values[1]) > 65535):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 65535 (0xFFFF) value")
                return False
        return True

def cmp0(arg_raw):
        if (not cmp0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcmp0(values[0])

def cmp0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 255):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 255 (0xFF) value")

                return False
        return True

def cmp1(arg_raw):
        if (not cmp1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcmp1(values[0])

def cmp1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 255):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 255 (0xFF) value")

                return False
        return True

def frst(arg_raw):
        if (not frst_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setfrst(values[0])

def frst_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return True

def cfr1(arg_raw):
        if (not cfr1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcfr1(values[0])

def cfr1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 4294967295):
                mpt_eval_log.printError("ERROR: Value out of range->Value must be 32 bits")

                return False
        return True

def cfr2(arg_raw):
        if (not cfr2_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcfr2(values[0])

def cfr2_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 1099511627775):
                mpt_eval_log.printError("ERROR: Value out of range->Value must be 40 bits")

                return False
        return True


def pcr0(arg_raw):
        if (not pcr0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setpcr0(values[0])

def pcr0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 1):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 1):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[0]) < 0 or toInt(values[0]) > 0xffffffffffffffff):
                mpt_eval_log.printError("ERROR: Value out of range->Value must be 40 bits")

                return False
        return True




#===============================PE Interface Training Setup================================================

def pe_interface(arg_raw):

    values=getRawValues(arg_raw)
    if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if(values[0] == "txl0"):
        if (cmd_raw=="csl"):
            return csl_txl0(arg_raw)
        elif(cmd_raw=="cph"):
                        return cph_txl0(arg_raw)
        elif(cmd_raw=="txd"):
                        return txd_txl0(arg_raw)
        elif(cmd_raw=="dph"):
                        return dph_txl0(arg_raw)
        elif(cmd_raw=="trs"):
                        return trs_txl0(arg_raw)
    elif(values[0] =="txu0"):
                if(cmd_raw=="txd"):
                        return txd_txu0(arg_raw)
                elif(cmd_raw=="dph"):
                        return dph_txu0(arg_raw)
                elif(cmd_raw=="trs"):
                        return trs_txu0(arg_raw)
        elif(values[0] == "txl1"):
        if (cmd_raw=="csl"):
                        return csl_txl1(arg_raw)
                elif(cmd_raw=="cph"):
                        return cph_txl1(arg_raw)
                elif(cmd_raw=="txd"):
                        return txd_txl1(arg_raw)
                elif(cmd_raw=="dph"):
                        return dph_txl1(arg_raw)
                elif(cmd_raw=="trs"):
                        return trs_txl1(arg_raw)
        elif(values[0] == "txu1"):
                if(cmd_raw=="txd"):
                        return txd_txu1(arg_raw)
                elif(cmd_raw=="dph"):
                        return dph_txu1(arg_raw)
                elif(cmd_raw=="trs"):
                        return trs_txu1(arg_raw)

    if(values[0] == "rxl0"):
                if (cmd_raw=="csl"):
                        return csl_rxl0(arg_raw)
                elif(cmd_raw=="cph"):
                        return cph_rxl0(arg_raw)
                elif(cmd_raw=="dph"):
                        return dph_rxl0(arg_raw)
                elif(cmd_raw=="trs"):
                        return trs_rxl0(arg_raw)
        elif(values[0] =="rxu0"):
                if(cmd_raw=="dph"):
                        return dph_rxu0(arg_raw)
                elif(cmd_raw=="trs"):
                        return trs_rxu0(arg_raw)
        elif(values[0] == "rxl1"):
                if (cmd_raw=="csl"):
                        return csl_rxl1(arg_raw)
                elif(cmd_raw=="cph"):
                        return cph_rxl1(arg_raw)
                elif(cmd_raw=="dph"):
                        return dph_rxl1(arg_raw)
                elif(cmd_raw=="trs"):
                        return trs_rxl1(arg_raw)
        elif(values[0] == "rxu1"):
                if(cmd_raw=="dph"):
                        return dph_rxu1(arg_raw)
                elif(cmd_raw=="trs"):
                        return trs_rxu1(arg_raw)
    else:
        mpt_eval_log.printError("ERROR: Invalid feild number.Only except: txl0,txu0,txl1,txu1,rxl0,rxu0,rxl1,rxu1")
                return False

    return


def csl_txl0(arg_raw):
        if (not csl_txl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcsl_txl0(values[1])

def csl_txl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True

def cph_txl0(arg_raw):
        if (not cph_txl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcph_txl0(values[1])

def cph_txl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 5):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 5")

                return False
        return True

def txd_txl0(arg_raw):
        if (not txd_txl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settxd_txl0(values[1])

def txd_txl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True

def txd_txu0(arg_raw):
        if (not txd_txu0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settxd_txu0(values[1])

def txd_txu0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True





def dph_txl0(arg_raw):
        if (not dph_txl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_txl0(values[1])

def dph_txl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
        return True

def dph_txu0(arg_raw):
        if (not dph_txu0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_txu0(values[1])

def dph_txu0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
        return True




def trs_txl0(arg_raw):
        if (not trs_txl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_txl0(values[1])

def trs_txl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return True


def trs_txu0(arg_raw):
        if (not trs_txu0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_txu0(values[1])

def trs_txu0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return True

#---
def csl_txl1(arg_raw):
        if (not csl_txl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcsl_txl1(values[1])

def csl_txl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True




def cph_txl1(arg_raw):
        if (not cph_txl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcph_txl1(values[1])

def cph_txl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 5):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 5")

                return False
        return True

def txd_txl1(arg_raw):
        if (not txd_txl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settxd_txl1(values[1])

def txd_txl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True

def txd_txu1(arg_raw):
        if (not txd_txu1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settxd_txu1(values[1])

def txd_txu1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True



def dph_txl1(arg_raw):
        if (not dph_txl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_txl1(values[1])

def dph_txl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
    return True

def dph_txu1(arg_raw):
        if (not dph_txu1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_txu1(values[1])

def dph_txu1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
        return True
def trs_txl1(arg_raw):
        if (not trs_txl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_txl1(values[1])

def trs_txl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return 

def trs_txu1(arg_raw):
        if (not trs_txu1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_txu1(values[1])

def trs_txu1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
        return True
#-----------RX----------------------------------------------------------
def csl_rxl0(arg_raw):
        if (not csl_rxl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcsl_rxl0(values[1])

def csl_rxl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True

def cph_rxl0(arg_raw):
        if (not cph_rxl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcph_rxl0(values[1])

def cph_rxl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 5):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 5")

                return False
        return True

def dph_rxl0(arg_raw):
        if (not dph_rxl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_rxl0(values[1])

def dph_rxl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
        return True


def trs_rxl0(arg_raw):
        if (not trs_rxl0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_rxl0(values[1])

def trs_rxl0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
    return True

def csl_rxl1(arg_raw):
        if (not csl_rxl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcsl_rxl1(values[1])

def csl_rxl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 3):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 3")

                return False
        return True

def cph_rxl1(arg_raw):
        if (not cph_rxl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setcph_rxl1(values[1])

def cph_rxl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 5):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 5")

                return False
        return True


def dph_rxu0(arg_raw):
        if (not dph_rxu0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_rxu0(values[1])

def dph_rxu0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
        return True


def trs_rxu0(arg_raw):
        if (not trs_rxu0_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_rxu0(values[1])

def trs_rxu0_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False
    return True

def dph_rxl1(arg_raw):
        if (not dph_rxl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_rxl1(values[1])

def dph_rxl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
        return True


def trs_rxl1(arg_raw):
        if (not trs_rxl1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_rxl1(values[1])

def trs_rxl1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False

def dph_rxu1(arg_raw):
        if (not dph_rxu1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.setdph_rxu1(values[1])

def dph_rxu1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 63):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 - 63")

                return False
        return True


def trs_rxu1(arg_raw):
        if (not trs_rxu1_val(arg_raw)):
                return False

        values = getValues(arg_raw)

        return mpt_eval_log.settrs_rxu1(values[1])

def trs_rxu1_val(arg):

        values = getRawValues(arg)

        if(len(values) > 2):
                mpt_eval_log.printError("ERROR: Too many arguments")
                return False
        elif(len(values) < 2):
                mpt_eval_log.printError("ERROR: Too few arguments")
                return False

        if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                mpt_eval_log.printError("ERROR: Value out of range->Enter 0 or 1")

                return False

def refresh(arg):
    mpt_eval_log.refresh()
    mpt_eval_log.dumpValues()
    return True

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "mtyp"    : "mtyp",
    "rcnt"  : "rcnt",
    "dcnt"  : "dcnt",
    "fmsk"  : "fmsk",
    "lpen"  : "lpen",
    "preq"  : "preq",
    "sper"  : "sper",
    "sfrq"  : "sfrq",
    "dpow"  : "dpow",
    "drpa"  : "drpa",
    "drpd"  : "drpd",
    "cmp0"  : "cmp0",
    "cmp1"  : "cmp1",
    "frst"  : "frst",
    "cfr1"  : "cfr1",
    "cfr2"  : "cfr2",
    "ftw"  : "pcr0",
    "csl"   : "pe_interface",
    "cph"   : "pe_interface",
    "txd"   : "pe_interface",
    "dph"  : "pe_interface",
    "trs"   : "pe_interface"
    
    }

alias = command
#------------------------------Parser Block----------------------------------------
def getValues(values):
    dash_w_space = " *-{1,} *"
    dash_wo_space = "-"

    values_1 = re.sub(dash_w_space,dash_wo_space,values)
    
    to_w_space = " *to *"
    to_wo_space = "-"

    values_2 = re.sub(to_w_space,to_wo_space,values_1)
    
    comma_w_space = " *\.\. *"
    comma_wo_space = "-"

    values_0 = re.sub(comma_w_space, comma_wo_space, values_2).split()
    # TODO : Find and replace names with values

    values_arr = []

    for val in values_0:
        # No slashes detected
        if(val.find("-") == -1 or val.startswith("-")):
            values_arr.append(toInt(val))
        # Working with range
        else:
            val_arr = val.split("-")
            val_int_arr = []
            [val_int_arr.append(toInt(x)) for x in val_arr]

            max_val = max(val_int_arr)
            min_val = min(val_int_arr)
            val_range = range(min_val,max_val+1)

            values_arr.extend(val_range)
    #unique_list = list(set(values_arr))
    #return unique_list
    
    # event panel requires multiple arguments with same values, don't uniquify the list
    return values_arr

def getRawValues(values):
    dash_w_space = " *-{1,} *"
    dash_wo_space = "-"

    values_arr = re.sub(dash_w_space,dash_wo_space,values).split()

    return values_arr

# This block contains definition of parser function
# which looks for command name in command[] array
# and calls function bounded to it
def parse(line):

    # If line is empty it's mean enter pressed on empty cmd line
    if(len(line) < 1):
        return False

    line = line.replace(",", " ")

    cmd_line_raw = " "+line.lower()+" ";

    cmd_line = cmd_line_raw
    
    cmd_arr = cmd_line.split()
    global cmd_raw
    cmd_raw=cmd_arr[0]
    # Finding all commands in parse line
    index_arr = []
    for ind, cmd in enumerate(cmd_arr):
        if(cmd in command):
            index_arr.append(ind)

    if(len(index_arr) < 1):
        mpt_eval_log.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        mpt_eval_log.printError("ERROR: Command chain must start with command")
        return False

    # Preparing command and value dictionary
    cmd_temp = dict()
    start_interval = 0
    end_interval = 0

    exec_cmd = []
    exec_arg = []

    for index,val in enumerate(index_arr):
        start_interval = index_arr[index] + 1

        if(index != len(index_arr)-1):
            end_interval = index_arr[index+1]
        else:
            end_interval = len(cmd_arr)

        cmd_temp[cmd_arr[val]] = "".join([" %s" % cm
            for cm in cmd_arr[start_interval:end_interval]])

        exec_cmd.append(command[cmd_arr[val]])
               exec_arg.append(cmd_temp[cmd_arr[val]])
    
            
        #(command[cmd_arr[val]])(cmd_temp[cmd_arr[val]])

    for index,curr_cmd in enumerate(exec_cmd):
        validator = exec_cmd[index]+"_val"
        if(validator in globals()):
            if(not (globals()[validator])(exec_arg[index])):
                return False

    for index,curr_cmd in enumerate(exec_cmd):
        if(not (globals()[exec_cmd[index]])(exec_arg[index])):
            return False

    return True


#Sample call of parser function

def startLoop():
    prompt = "Enter command : "
    command = ""

    while(True):
        command = raw_input(prompt)
        if(
                command == "exit"
                ):

            return

        parse(command)

#################################################
    """
        Main entry.
    """
if __name__ == "__main__":
    startLoop()
