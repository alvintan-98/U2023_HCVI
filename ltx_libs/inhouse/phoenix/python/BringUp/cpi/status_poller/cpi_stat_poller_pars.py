#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import cpi_stat_poller, sys

GUImode = False

# This block contains global variables

titles = {
             1:'CPI Status Poller',
             2:'Status Poller Control',
             3:'Status Poller Programming (only if ENA and BSY =0)',
             4:'OpCode Commands & operands',
             5:'Status Poller Error/Status'
         }


segLogScrn    = cpi_stat_poller.segLogScrn
segLogMemScrn = cpi_stat_poller.segLogMemScrn

errorMsg = []
global opcode 

# Since here the error message list is not reset by each new error,
# I have to get always the last one from the list
def getLastError():
        '''
        '''

        if len(errorMsg) > 0:
                return errorMsg[-1]
        else:
                return ''

# getLastError()

def printErrorMsg(str):
        '''
        '''
        errorMsg.append(str)
        if GUImode == False:
                print (str)

# This block contains definitions of command functions
# and validation functions

#-------------Slot functions------------------

def slot(arg_raw):
    if(not slot_val(arg_raw)):
        return False;

    THCTL_str = "thctl"
    THCTL_val = "20"
    arg = re.sub(THCTL_str,THCTL_val,arg_raw)

    values = getValues(arg)

    slot_value = values[0]

    if (not cpi_stat_poller.setSlot(slot_value)):
        printErrorMsg(cpi_stat_poller.errMsg)
        return False
    else:
        return True

def slot_val(values_string):
    THCTL_str = "thctl"
    THCTL_val = "20"

    arg = re.sub(THCTL_str,THCTL_val,values_string)

    values = getValues(arg)

    if(len(values) < 1):
        printErrorMsg("SLOT ERROR: Too few arguments")
        return False
    elif(len(values) > 1):
        printErrorMsg("SLOT ERROR: Too many arguments")
        return False

    arg = values[0]
    if ( (arg >= 0 and arg <= 19) or
         (arg == 20) or (arg == 30) or
         (arg == 52) or (arg == 62) or
         (arg >= 32 and arg <= 51)):
        return True
    else :
        printErrorMsg("SLOT ERROR: Value out of range")
        return False
    
    return True

#-------------End-----------------------------

#-------------Memory functions----------------
def memory(arg_raw):
    if(not memory_val(arg_raw)):
        return False

    seg1_str = "seg1"
    seg1_val = "1"

    seg2_str = "seg2"
    seg2_val = "2"

    arg = re.sub(seg2_str,seg2_val,arg_raw)
    arg_raw = re.sub(seg1_str,seg1_val,arg)

    values = getValues(arg_raw)

    cpi_stat_poller.setSegMemory(values[0])
    return True

def memory_val(arg):
    seg1_str = "seg1"
    seg1_val = "1"

    seg2_str = "seg2"
    seg2_val = "2"

    arg_raw = re.sub(seg1_str,seg1_val,arg)
    arg = re.sub(seg2_str,seg2_val,arg_raw)

    values = getValues(arg)
    if(len(values) > 1):
        printErrorMsg("SEG ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("SEG ERROR: Too few arguments")
        return False

    if ((cpi_stat_poller.__selectedCpix == 1) or (cpi_stat_poller.__selectedCpid == 1)): 
        if(values[0] > 1 or values[0] < 1):
            printErrorMsg("SEG2 DOESNT EXIST FOR THIS INSTRUMENT: Value out of range")
            return False
    else:
        if(values[0] > 2 or values[0] < 1):
            printErrorMsg("SEG ERROR: Value out of range")
            return False

    return True

#-------------End-----------------------------

#-------------Enable Status Poller Functions-----------
ena_on_off = ["0","off","1","on"]

def enable(arg_raw):
    if(not enable_val(arg_raw)):
        return False
    ena = -1 #0 - Off, 1 - On
    values = getRawValues(arg_raw)
    
    ena = ena_on_off.index(values[0])
    enaval = 0

    if (ena > 1):
        enaval = 1
   
    cpi_stat_poller.setenastatpoller(enaval)
    return True

        
def enable_val(arg):    

    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("ENABLE STATUS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("ENABLE STATUS ERROR: Too few arguments")
        return False

    if(not (values[0] in ena_on_off)):
        printErrorMsg("ENABLE STATUS ERROR: Wrong value")
        return False

    return True

#-------------------End----------------------------------

#------------------Table Size Functions------------------

def tablesze(arg_raw):
    if(not tablesze_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    cpi_stat_poller.settablesze(values[0])
    return True

def tablesze_val(arg):
    values = getValues(arg)
    if(len(values) > 1):
        printErrorMsg("TABLE SIZE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("TABLE SIZE ERROR: Too few arguments")
        return False

    if(values[0] > 160 or values[0] < 4):
        printErrorMsg("TABLE SIZE ERROR: Value out of range")
        return False

    return True

#----------------------End----------------------------------

#-------------Reset functions-------------------------------
def reset(arg_raw):
    cpi_stat_poller.setrst()
    return True

#------------------End--------------------------------------

#----------------Address Functions---------------------------
def addr(arg_raw):
    if(not addr_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    value_int = ""

    if (values[0][0] == "+"):
        value_int = toInt(str( int(cpi_stat_poller.logMemDispAddr) + toInt(values[0][1:]) ))
    elif (values[0][0] == "-"):
        value_int = toInt(str( int(cpi_stat_poller.logMemDispAddr) - toInt(values[0][1:]) ))
    else:
        value_int = toInt(values[0])

    cpi_stat_poller.setaddr(value_int)
    return True

def addr_val(arg):
    values = getRawValues(arg)
    if(len(values) > 1):
        printErrorMsg("ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("ADDRESS ERROR: Too few arguments")
        return False

    address_val = values[0]
    address_int = 0

    if address_val[0] == "+" or address_val[0] == "-" :
        address_int = toInt(values[0][1:])
        if address_int < 1 or address_int > (cpi_stat_poller.MEM_SIZE/2.0 - 1) :
            printErrorMsg("ADDRESS ERROR: Wrong +/- parameter")
            return False
        return True

    address_int = toInt(values[0])
    if(not (address_int < cpi_stat_poller.MEM_SIZE/2.0 and address_int >= 0)):
        printErrorMsg("ADDRESS ERROR: Value out of range")
        return False


    return True
    
#----------------------End-------------------------------------

#---------------------Opcode Functions-------------------------
def read(arg_raw):
    if(not read_val(arg_raw)):
         return False
    values = getRawValues(arg_raw)
    cpi_stat_poller.setread(values)
    return True

def read_val(arg):
    values = getRawValues(arg)
    if(len(values) > 2):
        printErrorMsg("TAG and REGISTER ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("TAG and REGISTER ADDRESS ERROR: Too few arguments")
        return False

    tagval = toInt(values[0])
    if(tagval > 15 or tagval < 0):
        printErrorMsg("TAG ERROR: Value out of range")
        return False

    addrval = toInt(values[1])
    if(addrval > 0xffffff or addrval < 0):
        printErrorMsg("REGISTER ADDRESS ERROR: Value out of range")
        return False
    
    return True


def xor(arg_raw):
    if(not xor_val(arg_raw)):
         return False
    values = getRawValues(arg_raw)
    cpi_stat_poller.setxor(values)
    return True

def xor_val(arg):
    values= getRawValues(arg)
    
    if(len(values) > 1):
        printErrorMsg("XOR ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("XOR ERROR: Too few arguments")
        return False

    xorval = toInt(values[0])
    if(xorval > 0xffffffff or xorval < 0):
        printErrorMsg("XOR ERROR: Value out of range")
    return True    

def and1(arg_raw):
    if(not and1_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
            
    cpi_stat_poller.setand(values)
    return True

def and1_val(arg):
    values = getRawValues(arg)
        
    if(len(values) > 1):
        printErrorMsg("AND ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("AND ERROR: Too few arguments")
        return False

    andval = toInt(values[0])
    if(andval > 0xffffffff or andval < 0):
        printErrorMsg("AND ERROR: Value out of range")
    return True

def setbit(arg_raw):
    if(not setbit_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    
    
    cpi_stat_poller.setsetbit(values)
    return True

def setbit_val(arg):
    values = getRawValues(arg)
    
    if(len(values) > 2):
        printErrorMsg("SETBIT ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("SETBIT ERROR: Too few arguments")
        return False

    nzval = toInt(values[0])
    if(nzval > 1 or nzval < 0):
        printErrorMsg("NZ ERROR: Value out of range")
        return False
    
    bitval = toInt(values[1])
    if(bitval > 39 or bitval < 0):
        printErrorMsg("BIT NUMBER ERROR: Value out of range")
        return False
    return True
        


#----------------------End-------------------------------------


#-----------Standard Functions----------------

def help(arg):
    print ("Slot <value>        Sets the slot to view the CPIn. Legal <value> are")
    print ("                0-19    Normal system slots")
    print ("                20        THCTL")
    print ("                THCTL    Set to slot 20")
    print ("            Set this to slot 20 as the default when the tool comes up")
    print ("")

    return True


def refresh(arg):
    return True
    #return cpin_status.refresh()

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
               "slot"           :     "slot",
                   "seg"            :     "memory",
                   "enable"         :     "enable",
                   "ena"            :     "enable",
           "tablesze"       :     "tablesze",
           "tsz"            :     "tablesze",
           "addr"           :     "addr",
           "read"           :     "read",
           "xor"            :     "xor",
           "and1"           :     "and1",
           "setbit"         :     "setbit",
           "reset"          :     "reset",
                   "rst"            :     "reset",
                   # Standard functions
           "block"          :     "block",
            }

#------------------------------Parser Block----------------------------------------
import re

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
            val_range = range(min_val,max_val+1)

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

    # If line is empty it's mean enter pressed on empty cmd line
    if(len(line) < 1):
        print ("line = %s" %(line))
        return False

    cmd_line_raw = " "+line.lower()+" ";
    cmd_line_raw = re.sub("[ ]+e[ ]+"," enable ",cmd_line_raw)
    cmd_line_raw = re.sub("[ ]+ena[ ]+"," enable ",cmd_line_raw)

    p = re.compile("enable[ ]+[0-9]+[ ]+enable|enable[ ]+0x[0-9a-f]+[ ]+enable|enable[ ]+b[01]+[ ]+enable")
    ena_replacement = p.findall(cmd_line_raw)
    for repl in ena_replacement:
        ena_arr = repl.split()
        ena_arr[len(ena_arr) - 1] = "on"
        cmd_line_raw = p.sub(" ".join(ena_arr),cmd_line_raw,1)

    cmd_line_raw = re.sub("source[ ]+global", "source globalb",cmd_line_raw,1)
    cmd_line = cmd_line_raw

    cmd_arr = cmd_line.split()

    # Finding all commands in parse line
    index_arr = []
    for ind, cmd in enumerate(cmd_arr):
        if(cmd in command):
            index_arr.append(ind)

    if(len(index_arr) < 1 ):
        printErrorMsg("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        printErrorMsg("ERROR: Command chain must start with command")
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
            if len(errorMsg) == 0:
                printErrorMsg("ERROR: Some commands are not executed")
            return False

    return True


#Sample call of parser function

def startLoop():
    prompt = "Enter command : "
    command = ""

    if (len(sys.argv) == 2):
        f = open(sys.argv[1])
        flines = f.readlines()
        for l in flines:
            if not l[0] == '#' :
                parse(l)
        print ('end parsing file')
    else:
        while(True):
            command = raw_input(prompt)
            if    command == "exit":
                return

            parse(command)
            del errorMsg[:]


#################################################
    """
        Main entry.
    """
if __name__ == "__main__":
    startLoop()

