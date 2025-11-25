#! /usr/bin/python2.6

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import sequencer_log, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI
seg_order_read_mem_dict = sequencer_log.seg_order_read_mem_dict
parallel_vec_read_mem_dict = sequencer_log.parallel_vec_read_mem_dict
acq_read_mem_dict = sequencer_log.acq_read_mem_dict
scan_vec_read_mem_dict = sequencer_log.scan_vec_read_mem_dict
aux_vec_read_mem_dict = sequencer_log.aux_vec_read_mem_dict
ios_map_read_mem_dict = sequencer_log.ios_map_read_mem_dict
dut_pin_dir_read_mem_dict = sequencer_log.dut_pin_dir_read_mem_dict
seq_ctrl_stat_read_mem_dict = sequencer_log.seq_ctrl_stat_read_mem_dict
acq_inter_read_mem_dict = sequencer_log.acq_inter_read_mem_dict
rpt_look_up_read_mem_dict = sequencer_log.rpt_look_up_read_mem_dict
seq_pointers_read_mem_dict = sequencer_log.seq_pointers_read_mem_dict
fail_stat_read_mem_dict = sequencer_log.fail_stat_read_mem_dict
match_stat_read_mem_dict = sequencer_log.match_stat_read_mem_dict
serdes_stat_read_mem_dict = sequencer_log.serdes_stat_read_mem_dict

# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias = dict()

toInt = sequencer_log.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = sequencer_log.refresh

# Call this function to refresh data in Segment Order Table Dict
getSegOrderTableReadData= sequencer_log.getSegOrderTableReadData

# Call this function to refresh data in Parallel Vector Memory Dict
getParallelVecMemReadData = sequencer_log.getParallelVecMemReadData

# Call this function to refresh data in Scan Vector Memory Dict
getScanVecMemReadData =sequencer_log.getScanVecMemReadData

# Call this function to refresh data in Auxiliary Vector Memory Dict
getAuxVecMemReadData = sequencer_log.getAuxVecMemReadData

# Call this function to refresh data in IOS MAP Dict
getIosMapReadData = sequencer_log.getIosMapReadData

# Call this function to refresh data in DUT Pin Direction Dict
getDutPinDirReadData = sequencer_log.getDutPinDirReadData

# Call this function to refresh data in Sequencer Control & Status Dict
getSeqCtrlStatReadData = sequencer_log.getSeqCtrlStatReadData

# Call this function to refresh data in Acquire Interface Dict
getAcqInterReadData = sequencer_log.getAcqInterReadData

# Call this function to refresh data in RPT LOOP UP TABEL Dict
getRPTLoopUpreadData = sequencer_log.getRPTLoopUpreadData

# Call this function to refresh data in Sequencer Pointers Dict
getSeqPointersReadData = sequencer_log.getSeqPointersReadData

# Call this function to refresh data in Fail Status Dict
getFailStatReadData = sequencer_log.getFailStatReadData

# Call this function to refresh data in Match Status Dict
getMatchStatReadData = sequencer_log.getMatchStatReadData

# Call this function to refresh data in SERDES Status Dict
getSerdesStatReadData = sequencer_log.getSerdesStatReadData


#global variables........................
cmd_raw=""
cmd_arr2=[]

# This block contains definitions of command functions
# and validation functions

checkSlot = sequencer_log.checkSlot
checkState = sequencer_log.checkState

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return sequencer_log.getLastError()
#=======================Seqencer Setup=============================================================
def cfr2(arg_raw):
    #if (not rep_val(arg_raw)):
        #return False

    values = getValues(arg_raw)
    
    return sequencer_log.setcfr2(values)


def ftw(arg_raw):
    #if (not rep_val(arg_raw)):
        #return False

    values = getValues(arg_raw)
    
    return sequencer_log.setftw(values)

#=======================CFR2 Setup=============================================================
def rep(arg_raw):
    if (not rep_val(arg_raw)):
        return False

    values = getValues(arg_raw)
    
    return sequencer_log.setrep(values)

def rep_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False       

    if (toInt(values[0]) < 0 or toInt(values[0]) > 128):
        sequencer_log.printError("ERROR: Value out of range->Enter 1 to 128 (only power of 2)")

        return False
    return True

def init(arg_raw):
    if (not init_val(arg_raw)):
        return False

    values = getValues(arg_raw)
    
    return sequencer_log.setinit(values)

def init_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < 0 or toInt(values[0]) > 1):
        sequencer_log.printError("ERROR: Value out of range")

        return False
    return True

def k0(arg_raw):
    if (not k0_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return sequencer_log.setk0(values[0])

def k0_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < -1 or toInt(values[0]) > 1):
        sequencer_log.printError("ERROR: Value out of range->valid values are 0 or 1")

        return False
    return True
#-----------?????--------------------------------------------
def pstart(arg_raw):
    #if (not pstart_val(arg_raw)):
    #return False

    #values = getValues(arg_raw)

    return sequencer_log.setpstart()
'''
def pstart_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    #if (toInt(values[0]) < -1 or toInt(values[0]) > 3.3):
        #sequencer_log.printError("ERROR: Value out of range->valid range is -1 to 3.3 V")

        #return False
    return True
'''
def res(arg_raw):
    if (not res_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return sequencer_log.setres(values[0])

def res_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < -1 or toInt(values[0]) > 3.3):
        sequencer_log.printError("ERROR: Value out of range->valid range is -1 to 3.3 V")

        return False
    return True
#------------------------------------------------------------------------------------------------------

def halt(arg_raw):
    if (not halt_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return sequencer_log.sethalt(values[0])

def halt_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < 0 or toInt(values[0]) > 1):
        sequencer_log.printError("ERROR: Value out of range->valid values are 0 or 1")

    return False
    return True

def kapen(arg_raw):
    if (not kapen_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return sequencer_log.setkapen(values[0])

def kapen_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < 0 or toInt(values[0]) > 1):
        sequencer_log.printError("ERROR: Value out of range->valid value is 0 or 1")

        return False
    return True

#-------------sequencer Pointers Setup---------------------------------------------------------------
def vmem(arg_raw):
    #if (not psp_val(arg_raw)):
        #return False

    values = getValues(arg_raw)

    return sequencer_log.setvmem(values)



def psp(arg_raw):
    if (not psp_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    return sequencer_log.setpsp(values)

def psp_val(arg):

    values = getRawValues(arg)

    if(len(values) > 3):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 3):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    return True

def ssp(arg_raw):
    if (not ssp_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    return sequencer_log.setssp(values)


def ssp_val(arg):

    values = getRawValues(arg)

    if(len(values) > 3):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 3):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    
    #if (values[0] < 0 or values[0] > 2.56):
    #    sequencer_log.printError("ERROR: Value out of range: Valid values are 0 to 2.55 V")
    #    return False

    

    return True

def cptr(arg_raw):
    if (not cptr_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    return sequencer_log.setcptr(values)


def cptr_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    
    #if (values[0] < 0 or values[0] > 2.56):
    #    sequencer_log.printError("ERROR: Value out of range: Valid values are 0 to 2.55 V")
    #    return False

    

    return True




def ksp(arg_raw):
    if (not ksp_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    return sequencer_log.setksp(values)


def ksp_val(arg):

    values = getRawValues(arg)
    
    if(len(values) > 3):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 3):
        sequencer_log.printError("ERROR: Too few arguments")
        return False
    

      
    return True

def j0p(arg_raw):
    if (not j0p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj0p(values)


def j0p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j1p(arg_raw):
    if (not j1p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj1p(values)


def j1p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True
def j2p(arg_raw):
    if (not j2p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj2p(values)


def j2p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True
def j3p(arg_raw):
    if (not j3p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj3p(values)


def j3p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j4p(arg_raw):
    if (not j4p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj4p(values)


def j4p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j5p(arg_raw):
    if (not j5p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj5p(values)


def j5p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j6p(arg_raw):
    if (not j6p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj6p(values)


def j6p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j7p(arg_raw):
    if (not j7p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj7p(values)


def j7p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j8p(arg_raw):
    if (not j8p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj8p(values)


def j8p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j9p(arg_raw):
    if (not j9p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj9p(values)


def j9p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j10p(arg_raw):
    if (not j10p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj10p(values)


def j10p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

def j11p(arg_raw):
    if (not j11p_val(arg_raw)):
        return False
    

    values = getRawValues(arg_raw)
    
    
    return sequencer_log.setj11p(values)


def j11p_val(arg):
    
    values=getRawValues(arg)
    
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False    
    
    return True

#====================Acquire Interface===============================================
def arm(arg_raw):
    if (not arm_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)


    return sequencer_log.setarm(values)


def arm_val(arg):

    values = getRawValues(arg)
    print ("arm_val: ", values)

    #if(len(values) > 2):
    #    sequencer_log.printError("ERROR: Too many arguments")
    #    return False
    #elif(len(values) < 2):
    #    sequencer_log.printError("ERROR: Too few arguments")
    #    return False


    return True


def trig(arg_raw):
    if (not trig_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return sequencer_log.settrig(values)
def trig_val(arg):

    values = getRawValues(arg)
    '''
    if(len(values) > 2):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        sequencer_log.printError("ERROR: Too few arguments")
        return False
    '''

    return True

def dc(arg_raw):
    if (not dc_val(arg_raw)):
        return False
    
    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return sequencer_log.setdc(values[0])

def dc_val(arg):

    values = getRawValues(arg)
    '''
    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False
    '''
    return True

def fc(arg_raw):
    if (not fc_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return sequencer_log.setfc(values)

def fc_val(arg):

    values = getRawValues(arg)
    '''
    
    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    '''
        
    return True


def clen(arg_raw):
    if (not clen_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return sequencer_log.setclen(values)
def clen_val(arg):

    #values = getValues(arg)
    values = getRawValues(arg)
    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[0]) < 0 or toInt(values[0]) >0x3fffffff):
        sequencer_log.printError("ERROR:Value out of range")
        return False
    
    return True

def sofen(arg_raw):
    if (not sofen_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return sequencer_log.setsofen(values)
def sofen_val(arg):

    values = getRawValues(arg)
    
    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[0]) < 0 or toInt(values[0]) >1):
        sequencer_log.printError("ERROR:Value out of range")
        return False
    
    return True

def ifen(arg_raw):
    if (not ifen_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return sequencer_log.setifen(values)
def ifen_val(arg):

    values = getRawValues(arg)
    
    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[0]) < 0 or toInt(values[0]) >1):
        sequencer_log.printError("ERROR:Value out of range")
        return False
    
    return True

def trc(arg_raw):
    if (not trc_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return sequencer_log.settrc(values)
def trc_val(arg):

    values = getRawValues(arg)
    
    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[0]) < 0 or toInt(values[0]) >0xFFFFFFFF):
        sequencer_log.printError("ERROR:Value out of range")
        return False
    
    return True

def ifc(arg_raw):
    if (not ifc_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return sequencer_log.setifc(values)
def ifc_val(arg):

    values = getRawValues(arg)
    
    if(len(values) > 1):
        sequencer_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        sequencer_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < 0 or toInt(values[0]) >0xFFFFFFFF):
        sequencer_log.printError("ERROR:Value out of range")
        return False
    
    return True


#=========================================================================================================================================
def refresh(arg):
    sequencer_log.refresh()

    sequencer_log.dumpValues()
    return True

def block(arg):
    return True


#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "rep"    : "rep",
    "per"    : "per",
    "init"    : "init",
    "k0"    : "k0",
    "pstart": "pstart",
    "res"    : "res",
    "halt"    : "halt",
    "kapen"    : "kapen",
    "arm"    : "arm",
    "trig"    : "trig",
    "dc"    : "dc",
    "fc"    : "fc",
    "clen"    : "clen",
    "sofen"    : "sofen",
    "ifen"    : "ifen",
    "trc"    : "trc",
    "ifc"    : "ifc",
    "psp"    : "psp",
    "vmem"  : "vmem",
    "ssp"    : "ssp",
    "cptr"  : "cptr",
    "ksp"    : "ksp",
    "j0p"    : "j0p",
    "j1p"    : "j1p",
    "j2p"    : "j2p",
    "j3p"    : "j3p",
    "j4p"    : "j4p",
    "j5p"    : "j5p",
    "j6p"    : "j6p",
    "j7p"    : "j7p",
    "j8p"    : "j8p",
    "j9p"    : "j9p",
    "j10p"    : "j10p",
    "j11p"    : "j11p",
    "cfr2"  : "cfr2",
    "ftw"   : "ftw"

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
    global cmd_arr2    
    cmd_arr2=cmd_arr

    cmd_raw=cmd_arr[0]

    # Finding all commands in parse line
    index_arr = []
    for ind, cmd in enumerate(cmd_arr):
        if(cmd in command):
            index_arr.append(ind)

    if(len(index_arr) < 1):
        sequencer_log.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        sequencer_log.printError("ERROR: Command chain must start with command")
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

        cmd_temp[cmd_arr[val]] = "".join([" %s" % cm for cm in cmd_arr[start_interval:end_interval]])

        exec_cmd.append(command[cmd_arr[val]])
        exec_arg.append(cmd_temp[cmd_arr[val]])
    
        
        #(command[cmd_arr[val]])(cmd_temp[cmd_arr[val]])

    for index,curr_cmd in enumerate(exec_cmd):
    
        #if (exec_cmd[index]=="fm"):
            #validator = exec_cmd[index]
        #else:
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
        if(command == "exit"):

            return

        parse(command)

#################################################
    """
    Main entry.
    """
if __name__ == "__main__":
    startLoop()
