#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import fifo_panel, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI

seginfifo_inf_dict  = fifo_panel.seginfifo_inf_dict

# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias                            = dict()

toInt = fifo_panel.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = fifo_panel.refresh

# Call this function to refresh data in slx_mem_dict
getdump_inf = fifo_panel.getdump_inf

# This block contains definitions of command functions
# and validation functions

checkSlot = fifo_panel.checkSlot
checkState = fifo_panel.checkState

bRefresh = True

#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return fifo_panel.getLastError()

# getLastError()

#-------------Slot functions----------------

def slot(arg_raw):
    if(not slot_val(arg_raw)):
        return False;

    THCTL_id  = "30"
    THCTL_str = "thctl"
    THCTL_val = "20"
    arg1 = re.sub(THCTL_str,THCTL_val,arg_raw)
    arg  = re.sub(THCTL_id, THCTL_val,arg1)
    
    values = getValues(arg)

    slot_value = values[0]

    if (not fifo_panel.setSlot(slot_value)):
        fifo_panel.printError(fifo_panel.errMsg)
        return False
    else:
        return True

def slot_val(values_string):
    
    THCTL_id  = "30"
    THCTL_str = "thctl"
    THCTL_val = "20"
    
    arg1 = re.sub(THCTL_str,THCTL_val,values_string)
    arg  = re.sub(THCTL_id, THCTL_val,arg1)

    values = getValues(arg)

    if(len(values) < 1):
        fifo_panel.printError("SLOT ERROR: Too few arguments")
        return False
    elif(len(values) > 1):
        fifo_panel.printError("SLOT ERROR: Too many arguments")
        return False

    arg = values[0]
    if(arg < 0 or arg > 20):
        fifo_panel.printError("SLOT ERROR: Value out of range")
        return False
    
    return True

#----------------- Seg Select Functions -------------------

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
    
    return fifo_panel.setSeg(values[0])

def seg_select_val(arg):
    seg1_str = "seg1"
    seg1_val = "1"

    seg2_str = "seg2"
    seg2_val = "2"

    arg_raw = re.sub(seg1_str,seg1_val,arg)
    arg = re.sub(seg2_str,seg2_val,arg_raw)

    values = getValues(arg)

    if(len(values) > 1):
        fifo_panel.printError("SEG ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        fifo_panel.printError("SEG ERROR: Too few arguments")
        return False

    if ((fifo_panel.__selectedCpix == 1) or (fifo_panel.__selectedCpid == 1)):
        if(values[0] > 1 or values[0] < 1):
            fifo_panel.printError("SEG ERROR: Value out of range")
            return False
    else:
        if(values[0] > 2 or values[0] < 1):
            fifo_panel.printError("SEG ERROR: Value out of range")
            return False
    
    return True

def cmdq_select(arg_raw):
    if(not cmdq_select_val(arg_raw)):
        return False

    cmdq_int_str = "int"
    cmdq_int_val = "0"

    cmdq_ext_str = "ext"
    cmdq_ext_val = "1"

    arg = re.sub(cmdq_ext_str,cmdq_ext_val,arg_raw)
    arg_raw = re.sub(cmdq_int_str,cmdq_int_val,arg)

    values = getValues(arg_raw)

    return fifo_panel.setCmdq(values[0])

def cmdq_select_val(arg):
    cmdq_list = [0, 1]
    cmdq_int_str = "int"
    cmdq_int_val = "0"

    cmdq_ext_str = "ext"
    cmdq_ext_val = "1"

    arg_raw = re.sub(cmdq_int_str,cmdq_int_val,arg)
    arg = re.sub(cmdq_ext_str,cmdq_ext_val,arg_raw)

    values = getValues(arg)

    if(len(values) > 1):
        fifo_panel.printError("CMDQ ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        fifo_panel.printError("CMDQ ERROR: Too few arguments")
        return False

    if ((fifo_panel.__selectedCpin == 1) or (fifo_panel.__selectedCpix == 1)):
        fifo_panel.printError("CMDQ Selection is Not Supported in CPIn/CPIx variations of CPI")
        return False
    else:
        if(not values[0] in cmdq_list):
            fifo_panel.printError("CMDQ ERROR: Value out of range")
            return False
    
    return True

#-----------Standard Functions----------------


def refresh(arg):
    return True

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    
    "slot"            : "slot",
    "seg"             : "seg_select",
    "cmdq"            : "cmdq_select",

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
        fifo_panel.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        fifo_panel.printError("ERROR: Command chain must start with command")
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
