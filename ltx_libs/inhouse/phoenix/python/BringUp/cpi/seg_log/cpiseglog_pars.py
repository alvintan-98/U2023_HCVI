#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import cpiseglog,sys


GUImode = False


# This block contains global variables


titles = {
              1:'Cpi Segment Log Memory',
              2:'Store Cycle Filter',
              3:('Capture Trigger Field','# of bits','Trig Val','Trig Ena'),
              4:'Trigger Control',
              5:'Log mem locations',
              6:'Segment Log Status regs.  Reset clears counters.',
              7:('Addr',
                 'Capt Done',
                 'Seg Bus Off',
                 'Cmd Origin',
                 'Cmd Queue Cmd',
                 'Rd data val',
                 'Rd data err',
                 'Trig conf met',
                 'Pg_0 off',
                 'RTC [23:8]',
                 'RTC [7:0] 512nS lsb',
                 'Sub RTC [3:0] 32nS lsb',
                 'Read_Data',
                 'Lngth',
                 'Resc Addr',
                 'Write Data')
              }


segLogScrn    = cpiseglog.segLogScrn
segLogMemScrn = cpiseglog.segLogMemScrn

errorMsg = []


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
    # print ("printErrorMsg %s" %(str))
    errorMsg.append(str)
    if GUImode == False:
        print (str)


# This block contains definitions of command functions
# and validation functions

#-------------Memory functions----------------
def memory(arg_in):
    if(not memory_val(arg_in)):
        return False

    seg1_str = "seg1"
    seg1_val = "1"

    seg2_str = "seg2"
    seg2_val = "2"

    seg3_str = "seg3"
    seg3_val = "3"

    seg4_str = "seg4"
    seg4_val = "4"

    # print ("memory arg_in     = %s" %(arg_in))
    arg_sub = re.sub(seg1_str,seg1_val,arg_in)
    # print ("arg_sub           = %s" %(arg_sub))
    arg_sub = re.sub(seg2_str,seg2_val,arg_sub)
    # print ("arg_sub           = %s" %(arg_sub))
    arg_sub = re.sub(seg3_str,seg3_val,arg_sub)
    # print ("arg_sub           = %s" %(arg_sub))
    arg_sub = re.sub(seg4_str,seg4_val,arg_sub)
    # print ("arg_sub           = %s" %(arg_sub))

    values = getValues(arg_sub)

    cpiseglog.setSegMemory(values[0])
    return True

def memory_val(arg_in):
    seg1_str = "seg1"
    seg1_val = "1"

    seg2_str = "seg2"
    seg2_val = "2"

    seg3_str = "seg3"
    seg3_val = "3"

    seg4_str = "seg4"
    seg4_val = "4"

    # print ("memory_val arg_in = %s" %(arg_in))
    arg_sub = re.sub(seg1_str,seg1_val,arg_in)
    # print ("arg_sub           = %s" %(arg_sub))
    arg_sub = re.sub(seg2_str,seg2_val,arg_sub)
    # print ("arg_sub           = %s" %(arg_sub))
    arg_sub = re.sub(seg3_str,seg3_val,arg_sub)
    # print ("arg_sub           = %s" %(arg_sub))
    arg_sub = re.sub(seg4_str,seg4_val,arg_sub)
    # print ("arg_sub           = %s" %(arg_sub))

    values = getValues(arg_sub)
    if(len(values) > 1):
        printErrorMsg("LOG ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("LOG ERROR: Too few arguments")
        return False
    if ((cpiseglog.__selectedCpix == 1) or (cpiseglog.__selectedCpid == 1)): 
        if(values[0] > 1 or values[0] < 1):
            printErrorMsg("LOG ERROR: Value out of range")
            return False
    elif(cpiseglog.__selectedCpin == 1):
        if(values[0] > 2 or values[0] < 1):
            printErrorMsg("LOG ERROR: Value out of range")
            return False
    elif(cpiseglog.__selectedCpiq == 1):
        if(values[0] > 4 or values[0] < 1):
            printErrorMsg("LOG ERROR: Value out of range")
            return False
    else:
        printErrorMsg("LOG ERROR: Unrecognized CPI type")
        return False

    return True

def extSeg(arg_raw):
    if(not extSeg_val(arg_raw)):
        return False

    On_str = "on"
    On_val = "1"

    Off_str = "off"
    Off_val = "0"

    arg = re.sub(On_str,On_val,arg_raw)
    arg_raw = re.sub(Off_str,Off_val,arg)

    values = getValues(arg_raw)

    cpiseglog.setExtSeg(values[0])
    return True

def extSeg_val(arg):
    On_str = "on"
    On_val = "1"

    Off_str = "off"
    Off_val = "0"

    arg_raw = re.sub(On_str,On_val,arg)
    arg = re.sub(Off_str,Off_val,arg_raw)

    values = getValues(arg)

    if(len(values) > 1):
        printErrorMsg("EXTERNAL SEG ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("EXTERNAL SEG ERROR: Too few arguments")
        return False

    value = values[0]

    if((value == 1) and (not (cpiseglog.__selectedCpid == 1))):
        printErrorMsg("EXT ERROR: Not Supported in selected instrument")
        return False
    
    if(value > 1 or value < 0):
        printErrorMsg("EXT ERROR: Wrong value")
        return False

    return True
#-------------End-----------------------------

#-------------Capture functions---------------
def capture(arg_raw):
    if(not capture_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    cpiseglog.setCaptureSize(values[0])
    return True

def capture_val(arg):
    values = getValues(arg)
    if(len(values) > 1):
        printErrorMsg("CAPTURE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("CAPTURE ERROR: Too few arguments")
        return False

    if(values[0] > 255 or values[0] < 0):
        printErrorMsg("CAPTURE ERROR: Value out of range")
        return False

    return True

#-------------End-----------------------------

#-------------Global functions----------------
def glb(arg_raw):
    if(not arm_val(arg_raw)):
        return False

    On_str = "on"
    On_val = "1"

    Off_str = "off"
    Off_val = "0"

    arg = re.sub(On_str,On_val,arg_raw)
    arg_raw = re.sub(Off_str,Off_val,arg)

    values = getValues(arg_raw)

    cpiseglog.setGlobalTrigSrc(values[0])
    return True

def glb_val(arg):
    On_str = "on"
    On_val = "1"

    Off_str = "off"
    Off_val = "0"

    arg_raw = re.sub(On_str,On_val,arg)
    arg = re.sub(Off_str,Off_val,arg_raw)

    values = getValues(arg)

    if(len(values) > 1):
        printErrorMsg("GLOBAL ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("GLOBAL ERROR: Too few arguments")
        return False

    value = values[0]

    if(value > 1 or value < 0):
        printErrorMsg("GLOBAL ERROR: Wrong value")
        return False

    return True

#-------------End-----------------------------

#-------------Source functions----------------
def source(arg_raw):
    if(not source_val(arg_raw)):
        return False

    src = -1 #0 - local, 1 - global

    values = getRawValues(arg_raw)
    src = int(values[0])
    cpiseglog.setSource(src)

    return True

def source_val(arg):
    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("SOURCE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("SOURCE ERROR: Too few arguments")
        return False

    value = values[0]
    if(value != "0" and value != "1"):
        printErrorMsg("SOURCE ERROR: Wrong value")
        return False

    return True

#-------------End-----------------------------

#-------------Arm functions-------------------
def arm(arg_raw):


    if(not arm_val(arg_raw)):
        return False

    On_str = "on"
    On_val = "1"

    Off_str = "off"
    Off_val = "0"

    arg = re.sub(On_str,On_val,arg_raw)
    arg_raw = re.sub(Off_str,Off_val,arg)

    values = getValues(arg_raw)

    cpiseglog.setArm(values[0])

    return True

def arm_val(arg):
    On_str = "on"
    On_val = "1"

    Off_str = "off"
    Off_val = "0"

    arg_raw = re.sub(On_str,On_val,arg)
    arg = re.sub(Off_str,Off_val,arg_raw)

    values = getValues(arg)

    if(len(values) > 1):
        printErrorMsg("ARM ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("ARM ERROR: Too few arguments")
        return False

    value = values[0]

    if(value > 1 or value < 0):
        printErrorMsg("ARM ERROR: Wrong value")
        return False

    return True

#-------------End-----------------------------

#-------------pre_trigger functions---------------
def pre_trigger(arg_raw):
    if(not pre_trigger_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    value =  values[0]
    param = toInt(value)

    if (not cpiseglog.setPreEventsReqdBeforeTrig(param)):
        printErrorMsg(cpiseglog.errMsg)
        return False
    else:
        return True

def pre_trigger_val(arg):
    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("PRE-TRIGGER ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("PRE-TRIGGER ERROR: Too few arguments")
        return False

    value = toInt(values[0])
    if(value <0 or value > 65535):
        printErrorMsg("PRE-TRIGGER ERROR: Wrong parameter")
        return False

    return True

#-------------End-----------------------------

#-------------pre_trigger functions---------------
def trigger_on(arg_raw):
    if(not trigger_on_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    if (not cpiseglog.setTrigOnReadWrite(values[0])):
        printErrorMsg(cpiseglog.errMsg)
        return False
    else:
        return True

def trigger_on_val(arg):
    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("TRIGGER ON ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("RIGGER ON ERROR: Too few arguments")
        return False

    if(not values[0] in cpiseglog.trigger_on):
        printErrorMsg("TRIGGER ON ERROR: Wrong parameter")
        return False

    return True

#-------------End-----------------------------


#
#-------------Field functions-----------------
def tval(arg_raw):
    if(not tval_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    field = toInt(values[0][1:])

    if(field == 1):
        if(values[1] == cpiseglog.log_mode[0].lower()):
            value = 0
        elif(values[1] == cpiseglog.log_mode[1].lower()):
            value = 1
    else:
        value = toInt(values[1])

    cpiseglog.setTrigValField(field,value)

    return True

def tval_val(arg):
    values = getRawValues(arg)
    fields = [1,10,11,12]

    if(len(values) > 2):
        printErrorMsg("FIELD ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        printErrorMsg("FIELD ERROR: Too few arguments")
        return False

    if(values[0][0] != 'f'):
        printErrorMsg("FIELD ERROR: Wrong argument")
        return False

    field = toInt(values[0][1:])

    if(not field in fields):
        printErrorMsg("FIELD ERROR: Wrong field number")
        return False

    value = values[1]

    if(field == 1):
        if(not (value == cpiseglog.log_mode[0].lower() or value == cpiseglog.log_mode[1].lower())):
            printErrorMsg("FIELD ERROR: Log mode field wrong value")
            return False
    else:
        int_val = toInt(value)
        if field == 10:
            if(not (int_val >= 0 and int_val <= 0x7ff)): # not more 11 bits length
                printErrorMsg("FIELD ERROR: Resoure field wrong value")
                return False
        if field == 11:
            if(not (int_val >= 0 and int_val <= 0x1fff)): #not more 13 bits length
                printErrorMsg("FIELD ERROR: Function field wrong value")
                return False
        if field == 12:
            if(not (int_val >= 0 and int_val <= 0xffffffff)): #not more 32 bits length
                printErrorMsg("FIELD ERROR: Data field wrong value")
                return False
    return True

#-------------End-----------------------------

#-------------Enable functions----------------
def tena(arg_raw):
    if(not tena_val(arg_raw)):
        return False
    On = ["on","enable","ena"]
    Off = ["off","disable","dis"]

    values = getRawValues(arg_raw)


    field = toInt(values[0][1:])

    if(values[1] in Off):
        value = 0
    elif(values[1] in On): # set to all high
        if field == 10:
           value = 0x7ff
        elif field == 11:
           value = 0x1fff
        else:
           value = 0xffffffff
    else:
        value = toInt(values[1])

    cpiseglog.setTrigEnaField(field,value)

    return True


def tena_val(arg):
    fields = [10,11,12]
    On = ["on","enable","ena"]
    Off = ["off","disable","dis"]

    values = getRawValues(arg)

    if(len(values) > 2):
        printErrorMsg("ENABLE ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        printErrorMsg("ENABLE ERROR: Too few arguments")
        return False

    if(values[0][0] != 'f'):
        printErrorMsg("ENABLE ERROR: Wrong argument")
        return False

    field = toInt(values[0][1:])
    if(not field in fields):
        printErrorMsg("ENABLE ERROR: Wrong field number")
        return False

    value = values[1]

    if (value in On or value in Off):
        return True

    int_val = toInt(value)
    if field == 10:
        if(not (int_val >= 0 and int_val <= 0x7ff)): # not more 11 bits length
            printErrorMsg("ENABLE ERROR: Resoure field wrong value")
            return False
    if field == 11:
        if(not (int_val >= 0 and int_val <= 0x1fff)): #not more 13 bits length
            printErrorMsg("ENABLE ERROR: Function field wrong value")
            return False
    if field == 12:
        if(not (int_val >= 0 and int_val <= 0xffffffff)): #not more 32 bits length
            printErrorMsg("ENABLE ERROR: Data field wrong value")
            return False

    return True

#-------------End-----------------------------

#-------------Address functions---------------
def rd_address(arg_raw):
    if(not rd_address_val(arg_raw)):
           return False

    addr1 = ["last","cur","current"]
    addr2 = ["incr","decr","done"]
    values = getRawValues(arg_raw)

    value =  values[0]
    if (value in addr1):
        param = 0x8000
    elif value in addr2:
        if value == 'incr':
            param = 0x4000
        elif value == 'decr':
            param = 0x2000
        else:    # 'done'
            param = 0x1000
    elif value[0] == '+':
        param = 0x4000 + toInt(value[1:])
    elif value[0] == '-':
        param = 0x2000 + toInt(value[1:])
    else:
        param = toInt(value)

    if (not cpiseglog.setAddressField(param)):
        printErrorMsg(cpiseglog.errMsg)
        return False
    else:
        return True

def rd_address_val(arg):
    addr = ["last","cur","current","incr","decr","done"]
    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("ADDRESS ERROR: Too few arguments")
        return False

    if(values[0][0]=="+" or values[0][0]=="-"):
        address_int = toInt(values[0][1:])
        if(address_int < 1 or address_int > 511):
            printErrorMsg("ADDRESS ERROR: Wrong +/- parameter")
            return False
        return True

    address_val = values[0]
    address_int = toInt(values[0])
    if(not (address_val in addr or (address_int <= 511 and address_int >= 0))):
        printErrorMsg("ADDRESS ERROR: Wrong parameter")
        return False

    return True

#-------------End-----------------------------

#-------------WAddr functions---------------
def wr_address(arg_raw):
    if(not wr_address_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    value =  values[0]
    param = toInt(value)

    if (not cpiseglog.setSegLogWrPtr(param)):
        printErrorMsg(cpiseglog.errMsg)
        return False
    else:
        return True

def wr_address_val(arg):
    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("WRITE ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("WRITE ADDRESS ERROR: Too few arguments")
        return False

    address_int = toInt(values[0])
    if(address_int <0 or address_int > 511):
        printErrorMsg("WRITE ADDRESS ERROR: Wrong parameter")
        return False

    return True

#-------------End-----------------------------

#-------------Reset functions-----------------
def reset(arg_raw):
    cpiseglog.setReset()
    return True

#-------------End-----------------------------

#-----------Standard Functions----------------

def refresh(arg):
    return True
    #return cpi_status.refresh()

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
        "log"             : "memory",
        "ext"             : "extSeg",
        "headers"         : "capture",
        "hdr"             : "capture",
        "global"          : "glb",
        "glb"             : "glb",
        "source"          : "source",
        "src"             : "source",
        "arm"             : "arm",
        "pre-trigger"     : "pre_trigger",
        "pre"             : "pre_trigger",
        "trigger on"      : "trigger_on",
        "trw"             : "trigger_on",
        "trigegr value"   : "tval",
        "tval"            : "tval",
        "trigger enable"  : "tena",
        "tena"            : "tena",
        "wadr"            : "wr_address",
        "read addr"       : "rd_address",
        "radr"            : "rd_address",
        "reset"           : "reset",
        "rst"             : "reset",
        # Standard functions
        "block" : "block",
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

    if(len(index_arr) < 1):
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
