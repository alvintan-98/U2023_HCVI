#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import event, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI
slx_mem_dict       = event.slx_mem_dict
sox_mem_dict       = event.sox_mem_dict
sox_th_mem_dict    = event.sox_th_mem_dict
lnk_stat_mem_dict  = event.lnk_stat_mem_dict
seg_evmap_mem_dict = event.seg_evmap_mem_dict


# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias                = dict()

toInt = event.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = event.refresh

# Call this function to refresh data in slx_mem_dict
getSlxMem = event.getSlxMem

# Call this function to refresh data in sox_mem_dict
getSoxMem = event.getSoxMem

# Call this function to refresh data in sox_th_mem_dict
getSoxThData = event.getSoxThData

# Call this function to refresh data in lnk_stat_mem_dict
getLnkStatMem = event.getLnkStatMem

# Call this function to refresh data in seg_evmap_mem_dict
getSegEvmapMem = event.getSegEvmapMem


# This block contains definitions of command functions
# and validation functions

checkSlot = event.checkSlot
checkState = event.checkState

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return event.getLastError()

# getLastError()


#-------------Event Source functions----------------
def slx_event_src(arg_raw):
    if(not slx_event_src_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSlxEvntSrc(values[0], values[1], values[2])

def slx_event_src_val(arg):
    slx_lst = range(64)
    slot_lst = list(range(20))
    slot_lst.append(30)
    slot_lst.extend(range(32,52))
    slot_lst.append(62)
    event_lst = range(8)
    
    values = getRawValues(arg)
    
    if(len(values) > 3):
        event.printError("SLX ERROR: Too many arguments")
        return False
    elif(len(values) < 3):
        event.printError("SLX ERROR: Too few arguments")
        return False

    if(not int(values[0]) in slx_lst):
        event.printError("SLX SLOT Input ERROR: Value out of range")
        return False

    if(not int(values[1]) in slot_lst):
        event.printError("SLX SLOT ERROR: Value out of range")
        return False

    if(not int(values[2]) in event_lst):
        event.printError("SLX EVENT ERROR: Value out of range")
        return False
        
    return True

# Master Event Xpoint: Selection for local slave input or IMA slave event input.
def mstr_event_src(arg_raw):
    if(not mstr_event_src_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setMsxEvntSrc(values[0], values[1])

def mstr_event_src_val(arg):
    slx_lst = range(64)
    th_lst = range(2)
    
    values = getRawValues(arg)

    if(len(values) > 2):
        event.printError("SLX TH ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        event.printError("SLX TH ERROR: Too few arguments")
        return False

    if(not int(values[0]) in slx_lst):
        event.printError("SLX SLOT Input ERROR: Value out of range")
        return False

    if(not int(values[1]) in th_lst):
        event.printError("SLX TH ERROR: Value out of range")
        return False
    
    return True

# SLOT Event Xpoint: 2:1 mux to select IMA link input in slave mode or delay match fifo output
def sox_th_src(arg_raw):
    if(not sox_th_src_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSoxSlaveSel(values[0])

def sox_th_src_val(arg):
    sox_th_lst = range(2)
    
    values = getRawValues(arg)

    if(len(values) > 1):
        event.printError("SOX TH ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        event.printError("SOX TH ERROR: Too few arguments")
        return False

    if(not int(values[0]) in sox_th_lst):
        event.printError("SOX TH ERROR: Value out of range")
        return False

    return True

#-------------End-----------------------------


#-------------SLOT Event Xpoint functions---------------
# Select the slot and event that drives the slot event output
def sox_event_src(arg_raw):
    if(not sox_event_src_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSoxEvntSrc(values[0], values[1], values[2], values[3])

def sox_event_src_val(arg):

    slot_lst = list(range(20))
    slot_lst.append(30)
    slot_lst.extend(range(32,52))
    slot_lst.append(62)
    event_lst = range(8)
    slx_lst = range(64)
    slx_en_lst = range(2)
        
    values = getRawValues(arg)

    if(len(values) > 4):
        event.printError("SOX ERROR: Too many arguments")
        return False
    elif(len(values) < 4):
        event.printError("SOX ERROR: Too few arguments")
        return False

    if(not int(values[0]) in slot_lst):
        event.printError("SOX SLOT ERROR: Value out of range")
        return False

    if(not int(values[1]) in event_lst):
        event.printError("SOX EVENT ERROR: Value out of range")
        return False

    if(not int(values[2]) in slx_lst):
        event.printError("SOX SLOT Input ERROR: Value out of range")
        return False

    if(not int(values[3]) in slx_en_lst):
        event.printError("SOX Enable ERROR: Value out of range")
        return False
        
    return True

# Select the Fail AND/OR Tree
def sox_f0m0(arg_raw):
    if(not sox_fmsk_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSoxFailMsk("F0_MASK0", values[0], values[1])

def sox_f0m1(arg_raw):
    if(not sox_fmsk_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSoxFailMsk("F0_MASK1", values[0], values[1])

def sox_f1m0(arg_raw):
    if(not sox_fmsk_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSoxFailMsk("F1_MASK0", values[0], values[1])

def sox_f1m1(arg_raw):
    if(not sox_fmsk_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSoxFailMsk("F1_MASK1", values[0], values[1])

def sox_fmsk_val(arg):

    slot_lst = list(range(20))
    slot_lst.append(30)
    slot_lst.extend(range(32,52))
    slot_lst.append(62)
    msk_lst = range(0x100000)
        
    values = getRawValues(arg)

    if(len(values) > 2):
        event.printError("Fail Mask ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        event.printError("Fail Mask ERROR: Too few arguments")
        return False

    if(not int(values[0]) in slot_lst):
        event.printError("Fail Mask SLOT ERROR: Value out of range")
        return False

    if(not toInt(values[1]) in msk_lst):
        event.printError("Fail Mask ERROR: Value out of range")
        return False
        
    return True

# Slot link Enable
def slot_lnk_en(arg_raw):
    if(not slot_lnk_en_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSrxSlotLnkEn(values[0], values[1])

def slot_lnk_en_val(arg):
    slot_lst = list(range(20))
    slot_lst.append(30)
    slot_lst.extend(range(32,52))
    slot_lst.append(62)
    en_lst = range(2)
    
    values = getRawValues(arg)

    if(len(values) > 2):
        event.printError("LNKEN ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        event.printError("LNKEN ERROR: Too few arguments")
        return False

    if(not int(values[0]) in slot_lst):
        event.printError("LNKEN SLOT ERROR: Value out of range")
        return False

    if(not int(values[1]) in en_lst):
        event.printError("LNKEN EN ERROR: Value out of range")
        return False
    
    return True

#-------------End-----------------------------

#-------------Segment EVMAP functions---------------
# Set the SLOT and SEG to access the segment EVMAP
#-------------Slot functions------------------
def slot(arg_raw):
    if(not slot_val(arg_raw)):
        return False;

    THCTL_id   = "30"
    THCTL_str  = "thctl"
    THCTL_val  = "20"
    THCTL2_id  = "62"
    THCTL2_val = "52"

    arg2 = re.sub(THCTL_str, THCTL_val, arg_raw)
    arg1 = re.sub(THCTL_id,  THCTL_val, arg2)
    arg  = re.sub(THCTL2_id, THCTL2_val,arg1)
    
    values = getValues(arg)

    slot_value = values[0]

    if (not event.setSlot(slot_value)):
        event.printError(event.errMsg)
        return False
    else:
        return True

def slot_val(values_string):
    
    THCTL_id   = "30"
    THCTL_str  = "thctl"
    THCTL_val  = "20"
    THCTL2_id  = "62"
    THCTL2_val = "52"

    arg2 = re.sub(THCTL_str, THCTL_val, values_string)
    arg1 = re.sub(THCTL_id,  THCTL_val, arg2)
    arg  = re.sub(THCTL2_id, THCTL2_val,arg1)
    
    values = getValues(arg)
    
    slot_lst = list(range(20))
    slot_lst.append(20)
    slot_lst.extend(range(32,52))
    slot_lst.append(52)

    if(len(values) < 1):
        event.printError("SLOT ERROR: Too few arguments")
        return False
    elif(len(values) > 1):
        event.printError("SLOT ERROR: Too many arguments")
        return False

    if values[0] not in slot_lst:
        event.printError("SLOT ERROR: Value out of range")
        return False
    
    return True

def seg_select(arg_raw):
    if(not seg_select_val(arg_raw)):
        return False

    seg1_str = "seg1"
    seg1_val = "1"

    seg2_str = "seg2"
    seg2_val = "2"

    arg = re.sub(seg2_str,seg2_val,arg_raw)
    arg_raw = re.sub(seg1_str,seg1_val,arg)

    values = getValues(arg_raw)

    return event.setSeg(values[0])

def seg_select_val(arg):
    seg1_str = "seg1"
    seg1_val = "1"

    seg2_str = "seg2"
    seg2_val = "2"

    arg_raw = re.sub(seg1_str,seg1_val,arg)
    arg = re.sub(seg2_str,seg2_val,arg_raw)

    values = getValues(arg)

    if(len(values) > 1):
        event.printError("SEG ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        event.printError("SEG ERROR: Too few arguments")
        return False

    if ((event.__selectedCpix == 1) or (event.__selectedCpid == 1)):
        if(values[0] > 1 or values[0] < 1):
            event.printError("SEG ERROR: Value out of range")
            return False
    else:
        if(values[0] > 2 or values[0] < 1):
            event.printError("SEG ERROR: Value out of range")
            return False
    
    return True

#Segment EVMAP to connect slot link event to local segment event.
def seg_evmap_in(arg_raw):
    if(not seg_evmap_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSegEvmap(0, values[0], values[1])

def seg_evmap_out(arg_raw):
    if(not seg_evmap_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return event.setSegEvmap(1, values[0], values[1])

def seg_evmap_val(arg):
    ev_lst = range(8)
    
    values = getRawValues(arg)

    if(len(values) > 2):
        event.printError("SEG EVMAP ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        event.printError("SEG EVMAP ERROR: Too few arguments")
        return False

    if(not int(values[0]) in ev_lst):
        event.printError("EVMAP SEG EV ERROR: Value out of range")
        return False

    if(not int(values[1]) in ev_lst):
        event.printError("EVMAP SLOT EV ERROR: Value out of range")
        return False
    
    return True

#-------------End-----------------------------


#-----------Standard Functions----------------


def refresh(arg):
    event.refresh()
    event.dumpValues()
    return True

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "slx"             : "slx_event_src",
    "evnt"            : "event_src",
    "event"           : "event_src",    
    "th"              : "mstr_event_src",
    "sox_th"          : "sox_th_src",
    "sox"             : "sox_event_src",
    "f0m0"            : "sox_f0m0",
    "f0msk0"          : "sox_f0m0",    
    "f0m1"            : "sox_f0m1",
    "f0msk1"          : "sox_f0m1",
    "f1m0"            : "sox_f1m0",
    "f1msk0"          : "sox_f1m0",
    "f1m1"            : "sox_f1m1",
    "f1msk1"          : "sox_f1m1",
    "lnken"           : "slot_lnk_en",
    "slot"            : "slot",
    "seg"             : "seg_select",
    "in"              : "seg_evmap_in",
    "out"             : "seg_evmap_out"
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

    # Finding all commands in parse line
    index_arr = []
    for ind, cmd in enumerate(cmd_arr):
        if(cmd in command):
            index_arr.append(ind)

    if(len(index_arr) < 1):
        event.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        event.printError("ERROR: Command chain must start with command")
        return False

    # Preaparing command and value dictionary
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
