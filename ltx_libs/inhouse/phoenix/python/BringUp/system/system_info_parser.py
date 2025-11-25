#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import system_info, re

# Gui Mode indicator
GUImode = False

toInt = system_info.toInt

# This block contains definitions of command functions
# and validation functions

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return system_info.getLastError()

# getLastError()


#-------------DCSYNC functions---------------

def dcsync_freq(arg_raw):
    if(not dcsync_freq_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return system_info.setDCSYNC("frequency", values[0], values[1])

def dcsync_freq_val(arg):

    values = getRawValues(arg)

    THCTL_id  = "30"
    THCTL_str = "thctl"
    THCTL_val = "20"
    
    slot_arg1 = re.sub(THCTL_str,THCTL_val,values[0])
    slot_arg  = re.sub(THCTL_id, THCTL_val,slot_arg1)


    if(len(values) > 2):
        system_info.printError("DCSYNC ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        system_info.printError("DCSYNC ERROR: Too few arguments")
        return False

    if(int(slot_arg) < 0 or int(slot_arg) > 20):
        system_info.printError("DCSYNC SLOT ERROR: Value out of range")
        return False
    
    try:
        int(values[1],10)
        return True
    except:
        system_info.printError('DCSYNC FREQ ERROR:  value should be a decimal')
        return False

def dcsync_per(arg_raw):
    if(not dcsync_per_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return system_info.setDCSYNC("period", values[0], values[1])

def dcsync_per_val(arg):

    values = getRawValues(arg)

    THCTL_id  = "30"
    THCTL_str = "thctl"
    THCTL_val = "20"
    
    slot_arg1 = re.sub(THCTL_str,THCTL_val,values[0])
    slot_arg  = re.sub(THCTL_id, THCTL_val,slot_arg1)


    if(len(values) > 2):
        system_info.printError("DCSYNC ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        system_info.printError("DCSYNC ERROR: Too few arguments")
        return False

    if(int(slot_arg) < 0 or int(slot_arg) > 20):
        system_info.printError("DCSYNC SLOT ERROR: Value out of range")
        return False
    
    per_arg = toInt(values[1])
    if(per_arg < 0 or per_arg > 655350):
        system_info.printError("DCSYNC Period ERROR: Value should be in 0 - 655350 range")
        return False
    
    return True

#-------------End-----------------------------


#-----------Standard Functions----------------


def refresh(arg):
    system_info.readAllSlots()
    return True

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "dcf"             : "dcsync_freq",
    "dcp"             : "dcsync_per",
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
        system_info.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        system_info.printError("ERROR: Command chain must start with command")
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
