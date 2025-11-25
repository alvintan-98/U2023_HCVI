#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import cpi_ipp_opa, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI
slot_mem_dict       = cpi_ipp_opa.slot_mem_dict
store_cycle_dict    = cpi_ipp_opa.store_cycle_dict
capture_trig_dict   = cpi_ipp_opa.capture_trig_dict
trigger_ctrl_dict   = cpi_ipp_opa.trigger_ctrl_dict
mem_location_dict   = cpi_ipp_opa.mem_location_dict
wr_64_32_pckts_dict = cpi_ipp_opa.wr_64_32_pckts_dict
cpld_cpl_pckts_dict = cpi_ipp_opa.cpld_cpl_pckts_dict
#mem_log_dict_local  = cpi_ipp_opa.mem_log_dict_local


# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias                = dict()

toInt = cpi_ipp_opa.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = cpi_ipp_opa.refresh

# Call this function to refresh data in slot_mem_dict
getCpiLogMem = cpi_ipp_opa.getCPiLogMem

# Call this function to refresh data in store_cycle_dict
getStoreCycleFilter = cpi_ipp_opa.getStoreCycleFilter

# Call this function to refresh data in trigger_ctrl_dict
getTriggerControl = cpi_ipp_opa.getTriggerControl

# Call this function to refresh data in mem_location_dict
getMemLocation = cpi_ipp_opa.getMemLocation

# Call this function to refresh data in capture_trig_dict
getCaptureTrgFld = cpi_ipp_opa.getCaptureTrgFld

# Call this function to refresh data in wr_64_32_pckts_dict
# and cpld_cpl_pckts_dict
getPckts = cpi_ipp_opa.getPckts

# Call this function to refresh data in mem_log_dict_local
#getMemRange = cpi_ipp_opa.getMemRange

#Call this function to get Arm state
isArmed = cpi_ipp_opa.isArmed

# This block contains definitions of command functions
# and validation functions

checkSlot = cpi_ipp_opa.checkSlot
checkMem  = cpi_ipp_opa.checkMem
checkState = cpi_ipp_opa.checkState

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''

    return cpi_ipp_opa.getLastError()

# getLastError()


#-------------Memory functions----------------
def memory(arg_raw):
    if(not checkSlot()):
        return False

    if(not memory_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    return cpi_ipp_opa.setMem(str(values[0].upper()))

def memory_val(arg):
    pcie_log_arr = ["ipp","opa"]
    pci_log_arr  = ["ptp","poa"]

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_ipp_opa.printError("MEM ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_ipp_opa.printError("MEM ERROR: Too few arguments")
        return False

    if(cpi_ipp_opa.__selectedCpid):
        if(not values[0] in pci_log_arr):
            cpi_ipp_opa.printError("MEM ERROR: Value out of range")
            return False
    else:
        if(not values[0] in pcie_log_arr):
            cpi_ipp_opa.printError("MEM ERROR: Value out of range")
            return False
        
    return True

#-------------End-----------------------------

#-------------Capture functions---------------
def capture(arg_raw):
    if(not capture_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_ipp_opa.setCaptureSize(values[0])


def capture_val(arg):
    if(not checkSlot()):
        return False
    if(not checkMem()):
        return False

    values = getValues(arg)
    if(len(values) > 1):
        cpi_ipp_opa.printError("CAPTURE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_ipp_opa.printError("CAPTURE ERROR: Too few arguments")
        return False

    if(values[0] > 255 or values[0] < 0):
        cpi_ipp_opa.printError("CAPTURE ERROR: Value out of range")
        return False

    return True

#-------------End-----------------------------

#-------------Global functions----------------

global_trig_on_off = ["0","off","1","on"]

def global_trig_src(arg_raw):
    if(not global_trig_src_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    trig = global_trig_on_off.index(values[0])
    glval = 0

    if(trig > 1) :
        glval = 1

    return cpi_ipp_opa.setGlb(glval)

def global_trig_src_val(arg):
    if(not checkSlot()):
        return False
    if(not checkMem()):
        return False

    values = getRawValues(arg)
    if(len(values) > 1):
        cpi_ipp_opa.printError("GLOBAL ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_ipp_opa.printError("GLOBAL ERROR: Too few arguments")
        return False

    if(not (values[0] in global_trig_on_off)):
        cpi_ipp_opa.printError("GLOBAL ERROR: Wrong value")
        return False

    return True

#-------------End-----------------------------

#-------------Source functions----------------
def source(arg_raw):
    if(not source_val(arg_raw)):
        return False

    src = -1 #0 - local, 1 - global

    values = getRawValues(arg_raw)
    value = values[0]

    if(value == "l" or value == "lcl" or value == "local"):
        src = 0
    elif(value == "g" or value == "glb" or value == "globalb"):
        src = 1

    return cpi_ipp_opa.setSource(src)

def source_val(arg):
    if(not checkSlot()):
        return False
    if(not checkMem()):
        return False

    local_arr = ["l","lcl","local"]
    global_arr = ["g","glb","globalb"]

    values = getRawValues(arg)
    if(len(values) > 1):
        cpi_ipp_opa.printError("SOURCE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_ipp_opa.printError("SOURCE ERROR: Too few arguments")
        return False

    if((not values[0] in local_arr) and (not values[0] in global_arr)):
        cpi_ipp_opa.printError("SOURCE ERROR: Wrong value")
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

    return cpi_ipp_opa.setArm(values[0])

def arm_val(arg):
    if(not checkSlot()):
        return False
    if(not checkMem()):
        return False

    On_str = "on"
    On_val = "1"

    Off_str = "off"
    Off_val = "0"

    arg_raw = re.sub(On_str,On_val,arg)
    arg = re.sub(Off_str,Off_val,arg_raw)

    values = getValues(arg)

    if(len(values) > 1):
        cpi_ipp_opa.printError("ARM ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_ipp_opa.printError("ARM ERROR: Too few arguments")
        return False

    value = values[0]

    if(value > 1 or value < 0):
        cpi_ipp_opa.printError("ARM ERROR: Wrong value")
        return False

    return True

#-------------End-----------------------------

#-------------TVAL functions------------------

def tval2(arg, lst):
    if(not tval2_val(arg, lst)):
        return False

    global bRefresh

    bRefresh = False
    #set values
    for i in range(0, len(lst)) :
        if (not tval('f' + lst[i] + ' ' + str(arg[i + 1]))):
            bRefresh = True
            return False

    bRefresh = True

    return True

def tval2_val(arg, lst):
    if(len(arg) > (len(lst) + 1)):
        cpi_ipp_opa.printError("FIELD ERROR: Too many arguments")
        return False
    elif(len(arg) < (len(lst) + 1)):
        cpi_ipp_opa.printError("FIELD ERROR: Too few arguments")
        return False

    #validation
    for i in range(0, len(lst)) :
        if (not tval_val('f' + lst[i] + ' ' + str(arg[i + 1]))):
            return False

    return True

# -------------

def tval(arg_raw):
    if(not tval_val(arg_raw)):
        return False

    global bRefresh

    bRet = True

    values = getRawValues(arg_raw)

    field = toInt(values[0][1:])
    value_str = values[1]

    if(field == 18): #   DW0 { Fmt, type,   tc,   td,   ep, attb, len }
        bRet = tval2(values, ["11", "12", "13", "14", "15", "16", "17"])
    elif(field == 26): # DW1 MRx {ReqID,  Tag, LastBE, FirstBE}
        bRet = tval2(values,     [ "20", "21",   "22", "23"])
    elif(field == 37): # DW1 CPL {CpltrID, CPLStat,  BCM, Byt_Cnt}
        bRet = tval2(values,     [   "30",    "31", "32", "33"])
    elif(field == 38): # DW2 CPL {ReqID,  Tag, Adr}
        bRet = tval2(values,     [ "34", "35", "36"])
    elif(field == 4 and (value_str in ["on","ena"] or value_str in ["off","dis"])):
        bRet = cpi_ipp_opa.setField(field,values[1] in ["on","ena"])
    else:
        value = toInt(values[1])
        bRet = cpi_ipp_opa.setField(field,value)

    if(bRefresh == True):
        if ( field in range(1,5) ):
            getStoreCycleFilter()
        elif ( field in range(10,19) ):
            getCaptureTrgFld()
        elif ( field in range(20,27) or field in range(30,39) ):
            getPckts()

    return bRet

def tval_val(arg):
    if(not checkSlot()):
        return False
    if(not checkMem()):
        return False

    values = getRawValues(arg)
    fields = [1,2,3,4,10,11,12,13,14,15,16,17,18,20,21,22,23,24,25,26,30,31,32,33,34,35,36,37,38]

    fld_val = dict()
    fld_val = {
            1:3, 2:2, 3:4, 4:1,
            10:3, 11:2, 12:5, 13:3, 14:1, 15:1, 16:2, 17:10, 18:0,
            20:16, 21:8, 22:4, 23:4, 24:32, 25:32, 26:0,
            30:16, 31:3, 32:1, 33:12, 34:16, 35:8, 36:7, 37:0, 38:0}

    if(len(values) < 2):
        cpi_ipp_opa.printError("FIELD ERROR: Too few arguments")
        return False

    if(values[0][0] != 'f'):
        cpi_ipp_opa.printError("FIELD ERROR: Wrong argument")
        return False

    field = toInt(values[0][1:])

    if(field == 18): #       DW0 { Fmt, type,   tc,   td,   ep, attb, len }
        return tval2_val(values, ["11", "12", "13", "14", "15", "16", "17"])
    elif(field == 26): # DW1 MRx {ReqID,  Tag, LastBE, FirstBE}
        return tval2_val(values, [ "20", "21",   "22", "23"])
    elif(field == 37): # DW1 CPL {CpltrID, CPLStat,  BCM, Byt_Cnt}
        return tval2_val(values, [   "30",    "31", "32", "33"])
    elif(field == 38): # DW2 CPL {ReqID,  Tag, Adr}
        return tval2_val(values, [ "34", "35", "36"])

    if(len(values) > 2):
        cpi_ipp_opa.printError("FIELD ERROR: Too many arguments")
        return False

    if(not field in fields):
        cpi_ipp_opa.printError( "FIELD ERROR: Wrong field number")
        return False

    value = values[1]

    if(field == 4):
        On = ["on","ena"]
        Off = ["off","dis"]
        if (value in On or value in Off):
            return True

    if(toInt(value) >= pow(2,fld_val[field]) or toInt(value) < 0):
        cpi_ipp_opa.printError("FIELD ERROR: Wrong value")
        return False

    return True
#-------------End-----------------------------

#-------------Enable functions----------------
def tena2(arg, lst):
    if(not tena2_val(arg, lst)):
        return False

    global bRefresh

    bRefresh = False

    #set values
    for i in range(0, len(lst)) :
        if (not tena('f' + lst[i] + ' ' + str(arg[i + 1]))):
            bRefresh = True
            return False

    bRefresh = True

    return True

def tena2_val(arg, lst):
    if(len(arg) > (len(lst) + 1)):
        cpi_ipp_opa.printError("FIELD ERROR: Too many arguments")
        return False
    elif(len(arg) < (len(lst) + 1)):
        cpi_ipp_opa.printError("FIELD ERROR: Too few arguments")
        return False

    #validation
    for i in range(0, len(lst)) :
        if (not tena_val('f' + lst[i] + ' ' + str(arg[i + 1]))):
            return False

    return True

def tena(arg_raw):
    if(not tena_val(arg_raw)):
        return False

    global bRefresh

    bRet = True

    values = getRawValues(arg_raw)

    On = ["on", "ena"]
    Off = ["off", "dis"]

    values = getRawValues(arg_raw)

    field = values[0]
    value = values[1]

    if(value in Off):
        value = "off"
    elif(value in On):
        value = "on"

    if(field == "all"):
        if(value == "0"):
            value = "off"
        elif(value == "1"):
            value = "on"
        bRet = cpi_ipp_opa.setEnable(field,value)
    else:
        field_int = toInt(field[1:])

        if(field_int == 18): #       DW0 { Fmt, type,   tc,   td,   ep, attb, len }
            bRet = tena2(values, ["11", "12", "13", "14", "15", "16", "17"])
        elif(field_int == 26): # DW1 MRx {ReqID,  Tag, LastBE, FirstBE}
            bRet = tena2(values, [ "20", "21",   "22", "23"])
        elif(field_int == 37): # DW1 CPL {CpltrID, CPLStat,  BCM, Byt_Cnt}
            bRet = tena2(values, [   "30",    "31", "32", "33"])
        elif(field_int == 38): # DW2 CPL {ReqID,  Tag, Adr}
            bRet = tena2(values, [ "34", "35", "36"])
        else:
            bRet = cpi_ipp_opa.setEnable(field[1:],value)

    if(bRefresh == True):
        if(field == "all"):
            getCaptureTrgFld()
            getPckts()
        else:
            field_num = toInt(field[1:])
            if ( field_num in range(10,19) ):
                getCaptureTrgFld()
            elif ( field_num in range(20,27) or field_num in range(30,39) ):
                getPckts()

    return bRet

def tena_val(arg):
    if(not checkSlot()):
        return False
    if(not checkMem()):
        return False

    fields = [10,11,12,13,14,15,16,17,18,20,21,22,23,24,25,26,30,31,32,33,34,35,36,37,38]
    fld_val = dict()
    fld_val = {
            10:3, 11:2, 12:5, 13:3, 14:1, 15:1, 16:2, 17:10, 18:0,
            20:16, 21:8, 22:4, 23:4, 24:32, 25:32, 26:0,
            30:16, 31:3, 32:1, 33:12, 34:16, 35:8, 36:7, 37:0, 38:0}

    On = ["on", "ena", "1"]
    Off = ["off", "dis", "0"]

    values = getRawValues(arg)

    if(len(values) < 2):
        cpi_ipp_opa.printError("FIELD ERROR: Too few arguments")
        return False

    if(values[0] == "all"):
        if(not (values[1] in On or values[1] in Off)):
            cpi_ipp_opa.printError("ENABLE ERROR: Wrong value for field All")
            return False
        elif(len(values) > 2):
            cpi_ipp_opa.printError("FIELD ERROR: Too many arguments for field All")
            return False
        else:
            return True

    if(values[0][0] != 'f'):
        cpi_ipp_opa.printError("FIELD ERROR: Wrong argument")
        return False

    field = toInt(values[0][1:])

    if(field == 18): #       DW0 { Fmt, type,   tc,   td,   ep, attb, len }
        return tena2_val(values, ["11", "12", "13", "14", "15", "16", "17"])
    elif(field == 26): # DW1 MRx {ReqID,  Tag, LastBE, FirstBE}
        return tena2_val(values, [ "20", "21",   "22", "23"])
    elif(field == 37): # DW1 CPL {CpltrID, CPLStat,  BCM, Byt_Cnt}
        return tena2_val(values, [   "30",    "31", "32", "33"])
    elif(field == 38): # DW2 CPL {ReqID,  Tag, Adr}
        return tena2_val(values, [ "34", "35", "36"])

    if(len(values) > 2):
        cpi_ipp_opa.printError("FIELD ERROR: Too many arguments")
        return False

    if(not (field in fields)):
        cpi_ipp_opa.printError("ENABLE ERROR: Wrong field number")
        return False

    On = ["on", "ena"]
    Off = ["off", "dis"]

    value = values[1]
    value_int = toInt(value)

    if(not (value in On or value in Off or not (value_int < 0 or value_int >= pow(2,fld_val[field])))):
        cpi_ipp_opa.printError("ENABLE ERROR: Wrong value")
        return False

    return True

#-------------End-----------------------------

#-------------Address functions---------------
def rd_address(arg_raw):
    if(not rd_address_val(arg_raw)):
        return False

    addr1 = ["last","cur","current"]
    addr2 = ["cmp","cmpl"]
    addr3 = ["incr","decr"]
    values = getRawValues(arg_raw)
    param = ""
    if (values[0] in addr1):
        param = "last"
    elif (values[0] in addr2):
        param = "cmpl"
    elif (values[0] in addr3):
        param = values[0]
    elif (values[0][0] == "+"):
        param = str( cpi_ipp_opa.logMemDispStartPos + toInt(values[0][1:]) )
    elif (values[0][0] == "-"):
        param = str( cpi_ipp_opa.logMemDispStartPos - toInt(values[0][1:]) )
    else:
        param = str(toInt(values[0]))

    return cpi_ipp_opa.setAddress(param)

def rd_address_val(arg):
    if(not checkSlot()):
        return False
    if(not checkMem()):
        return False

    addr = ["last","cur","current","incr","decr","cmp","cmpl"]
    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_ipp_opa.printError("ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_ipp_opa.printError("ADDRESS ERROR: Too few arguments")
        return False

    address_val = values[0]
    address_int = 0

    if address_val[0] == "+" or address_val[0] == "-" :
        address_int = toInt(values[0][1:])
        if address_int < 1 or address_int > (cpi_ipp_opa.MEM_SIZE - 1) :
            cpi_ipp_opa.printError("ADDRESS ERROR: Wrong +/- parameter")
            return False
        return True

    address_int = toInt(values[0])
    if(not (address_val in addr or (address_int < cpi_ipp_opa.MEM_SIZE and address_int >= 0))):
        cpi_ipp_opa.printError("ADDRESS ERROR: Wrong field number")
        return False

    return True

def wr_address(arg_raw):
    if(not wr_address_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)

    value =  values[0]
    param = toInt(value)

    if (not cpi_ipp_opa.setLogMemWrAddr(param)):
        cpi_ipp_opa.printError("ADDRESS ERROR: Wrong log memory write address")
        return False
    else:
        return True

def wr_address_val(arg):
    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_ipp_opa.printError("WRITE ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_ipp_opa.printError("WRITE ADDRESS ERROR: Too few arguments")
        return False

    address_int = toInt(values[0])
    if(address_int <0 or address_int > (cpi_ipp_opa.MEM_SIZE - 1)):
        cpi_ipp_opa.printError("WRITE ADDRESS ERROR: Wrong parameter")
        return False

    return True

#-------------End-----------------------------

#-------------Reset functions-----------------
def reset(arg_raw):
    print ("reseted")
    return True

#-------------End-----------------------------

#-----------Standard Functions----------------


def refresh(arg):
    cpi_ipp_opa.refresh()
    cpi_ipp_opa.dumpValues()
    return True

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "log"             : "memory",
        "headers"         : "capture",
        "hdr"             : "capture",
    "glb"          : "global_trig_src",
    "global"          : "global_trig_src",
    "src"          : "source",              #"src" is case insensitive
    "source"          : "source",
    "arm"             : "arm",                 #"arm" is case insensitive
    "Trigger Value"   : "tval",
    "tval"            : "tval",
    "enable"          : "tena",
    "tena"            : "tena",
        "radr"            : "rd_address",
    "wadr"            : "wr_address",
                                               # Standard functions
    "block"           : "block",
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

    line = line.replace(",", " ")

    cmd_line_raw = " "+line.lower()+" ";
    #cmd_line_raw = re.sub("[ ]+e[ ]+"," enable ",cmd_line_raw)
    #cmd_line_raw = re.sub("[ ]+ena[ ]+"," enable ",cmd_line_raw)

    #p = re.compile("enable[ ]+[0-9]+[ ]+enable|enable[ ]+0x[0-9a-f]+[ ]+enable|enable[ ]+b[01]+[ ]+enable")
    #ena_replacement = p.findall(cmd_line_raw)
    #for repl in ena_replacement:
    #    ena_arr = repl.split()
    #    ena_arr[len(ena_arr) - 1] = "on"
    #    cmd_line_raw = p.sub(" ".join(ena_arr),cmd_line_raw,1)

    cmd_line_raw = re.sub("[ ]+g[ ]+"," global ",cmd_line_raw)
    cmd_line_raw = re.sub("[ ]+glb[ ]+"," global ",cmd_line_raw)
    cmd_line_raw = re.sub("src[ ]+global|source[ ]+global", "source globalb",cmd_line_raw)
    cmd_line_raw = re.sub("trigger value[ ]"," tval ",cmd_line_raw)
    cmd_line_raw = re.sub("enable[ ]"," tena ",cmd_line_raw)
    cmd_line = cmd_line_raw

    cmd_arr = cmd_line.split()

    # Finding all commands in parse line
    index_arr = []
    for ind, cmd in enumerate(cmd_arr):
        if(cmd in command):
            index_arr.append(ind)

    if(len(index_arr) < 1):
        cpi_ipp_opa.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        cpi_ipp_opa.printError("ERROR: Command chain must start with command")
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
