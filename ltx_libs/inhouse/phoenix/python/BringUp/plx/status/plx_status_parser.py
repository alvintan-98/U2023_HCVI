#!/usr/bin/python3

# Import modules.

import sys, getopt, traceback, os, string, time, re, string
from stat import *

# Gui Mode indicator
GUImode = False


sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

if (latest_build is not None):
    cust_inhouse_phx = os.path.realpath(latest_build + "/../inhouse/python/PHX")
    if (cust_inhouse_phx is not None):
        if (os.path.exists(cust_inhouse_phx)):
            sys.path.append(cust_inhouse_phx)

ltx_inhouse_phx = os.path.realpath("/ltx/../inhouse/python/PHX")
if (ltx_inhouse_phx is not None):
    if (os.path.exists(ltx_inhouse_phx)):
        sys.path.append(ltx_inhouse_phx)

import plx_status

processTHCTL = True
#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"

import plx_status

try :
    import InstrGeneric
except :
    processTHCTL = False
    traceback.print_exc(file=open(__traceFile,"w"))

if processTHCTL :
    import THCTL  # import the THCTL registers, ** assure path is in PYTHONPATH
    from InstrGeneric import TesterBus # Make testerBus local for access.
    from TesterBus import CAP # Make Cap local for access.


# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0


__traceFile = "PythonStackCallLog.txt"
#__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"


__isError = False
__isWarning = False

# This block contains connections between
# command promt functions and real functions
command = {
        "reset" : "reset",
        "res"   : "reset",
        "r"     : "reset",
        }

destination = (
   'all',
   #PlxIma
   'cpu',  'ima', 'sw1', 'sw2',
   #PlxLo
   'sw10', 's0','s1','s2','s3','s4','s5','s6','s7','s8','s9',
   #PlxUp
   'sw20', 's10','s11','s12','s13','s14','s15','s16','s17','s18','s19', 'cpi', 'spi' )

# Utility functions
def toInt(arg):
    if(re.match("^0x[0-9a-f]+$",arg) != None):
        return int(arg,16)
    elif(re.match("^b[0-1]+$",arg) != None):
        bin_arg = arg.replace("b","")
        return int(bin_arg,2)
    elif(re.match("^[\-0-9]+$",arg)):
        return int(arg,10)
    elif(re.match("^[a-zA-Z]{1,1}$",arg)):
        return ord(arg)
    else:
        return -1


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
            val_range = list(range(min_val,max_val+1))

            values_arr.extend(val_range)

    unique_list = list(set(values_arr))
    return unique_list



def getRawValues(values):
    dash_w_space = " *-{1,} *"
    dash_wo_space = "-"

    values_arr = re.sub(dash_w_space,dash_wo_space,values).split()

    return values_arr

# This block contains definition of parser function
# which looks for command name in command[] array
# and calls function bounded to it
def parse(line):

    # Resetting CurrentError stack
    globals()["ErrCurrent"] = None

    # If line is empty it's mean enter pressed on empty cmd line
    if(len(line) < 1):
        return False

    # replace comma by space. both comma and space can delimit the commands
    line = line.replace(',', ' ')

    # input is not case sensitive
    cmd_arr = line.lower().split(' ')


    # Finding all commands in parse line
    index_arr = []
    for ind, cmd in enumerate(cmd_arr):
        if(cmd in command):
            index_arr.append(ind)

    if(len(index_arr) < 1):
        globals()["ErrCurrent"] = "ERROR: No legal commands found"
        if not GUImode:
            print(ErrCurrent)
        return False

    if(not(0 in index_arr)):
        globals()["ErrCurrent"] =  "ERROR: Command chain must start with command"
        if not GUImode:
            print(ErrCurrent)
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


    for index,curr_cmd in enumerate(exec_cmd):
        validator = exec_cmd[index]+"_val"
        if(validator in globals()):
            if(not (globals()[validator])(exec_arg[index])):
                globals()["ErrCurrent"] = "ERROR: Wrong syntax"
                if not GUImode:
                    print(ErrCurrent)
                return False

    for index,curr_cmd in enumerate(exec_cmd):
        if(not (globals()[exec_cmd[index]])(exec_arg[index])):
            globals()["ErrCurrent"] = "ERROR: Some commands are not executed"
            if not GUImode:
                print(ErrCurrent)
            return False

    return True


def reset_val(values_string):
    #print ('reset_val():')

    values = values_string.split()

    for arg in values:
        if(arg in destination):
            continue

        if(arg[0]=="s"):
            slots=arg[1:].split('-')
            if(len(slots)!=2):
                slots=arg[1:].split('..')
            if(len(slots)==2 and slots[0].isdigit() and slots[1].isdigit()):
                slotFirst = int(slots[0])
                slotLast = int(slots[1])
                if(slotFirst >=0 and slotFirst <=19 and slotLast >=0 and slotLast <=19):
                    #print ("slot", slotFirst, slotLast)
                    continue

        globals()["ErrCurrent"] = "Reset ERROR: Invalid arguments"
        if not GUImode:
            print(ErrCurrent)
        return False


    return True

import plx_status

def reset(values_string):
    #print ('reset()')
    #print (values_string)

    if(not reset_val(values_string)):
        return False

    values = values_string.split()

    for arg in values:

        # all
        if(arg == destination[0]):
            return plx_status.reset_AllPerPortErrFlags()

        #PlxIma
        if(arg in destination[1:5]):
            if(not plx_status.reset_PerPortErrFlags("PlxIma", [arg])):
                return False
            continue

        #PlxLo
        if(arg in destination[5:16]):
            if(not plx_status.reset_PerPortErrFlags("PlxLo", [arg])):
                return False
            continue
        #PlxUp
        if(arg in destination[16:]):
            if( not plx_status.reset_PerPortErrFlags("PlxUp", [arg])):
                return False
            continue

        #slots range
        if(arg[0]=="s"):
            slots=arg[1:].split('-')
            if(len(slots)!=2):
                slots=arg[1:].split('..')
            if(len(slots)==2 and slots[0].isdigit() and slots[1].isdigit()):
                slotFirst = int(slots[0])
                slotLast = int(slots[1])

                if(slotLast <= 9):
                     if( not plx_status.reset_PerPortErrFlags("PlxLo", destination[slotFirst+6: slotLast+7])):
                         return False
                     continue

                if(slotFirst > 9):
                    if( not plx_status.reset_PerPortErrFlags("PlxUp", destination[slotFirst+7:slotLast+8])):
                        return False
                    continue

                if(not plx_status.reset_PerPortErrFlags("PlxLo", destination[slotFirst+6:16]) or
                    not plx_status.reset_PerPortErrFlags("PlxUp", destination[17:slotLast+8])):
                    return False

    return True


def main():

    prompt = "Enter command : "
    command = ""

    while(True):
        command = input(prompt)
        if(
                command == "e" or
                command == "E" or
                command == "exit"
                ):

            return

        parse(command)
#        print ('PLX_status')

####################

if __name__ == "__main__":

    """
        Main entry.
    """

    if processTHCTL :
        main()
    else :
        print('CAP is offline.')
