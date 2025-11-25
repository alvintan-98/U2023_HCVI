#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import mpt_levels_log, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI
pe_level_read_mem_dict    = mpt_levels_log.pe_level_read_mem_dict
pe_ref_setup_mem_dict = mpt_levels_log.pe_ref_setup_mem_dict
adc_measure_mem_dict = mpt_levels_log.adc_measure_mem_dict
select_signals_mem_dict = mpt_levels_log.select_signals_mem_dict
level_status_mem_dict = mpt_levels_log.level_status_mem_dict
cal_coefficients_mem_dict = mpt_levels_log.cal_coefficients_mem_dict


# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias                = dict()

toInt = mpt_levels_log.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = mpt_levels_log.refresh

# Call this function to refresh data in pe_level_read_mem_dict
getPElevelReadData = mpt_levels_log.getPElevelReadData


# Call this function to refresh data in pe_ref_setup_mem_dict
getPErefSetupData = mpt_levels_log.getPErefSetupData

# Call this function to refresh data in adc_measure_mem_dict
getAdcMeasureData = mpt_levels_log.getAdcMeasureData

# Call this function to refresh data in select_signals_mem_dict
getSelectSignalsData = mpt_levels_log.getSelectSignalsData

# Call this function to refresh data in level_adc_measure_mem_dict
getLevelStatusData = mpt_levels_log.getLevelStatusData

# Call this function to refresh data in cal_coefficients_mem_dict
getCalCoefficientsData = mpt_levels_log.getCalCoefficientsData


#global variables........................
cmd_raw=""
cmd_arr2=[]

# This block contains definitions of command functions
# and validation functions

checkSlot = mpt_levels_log.checkSlot
checkState = mpt_levels_log.checkState

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return mpt_levels_log.getLastError()
#======================PE write===================================================================
def pewrite(arg_raw):
    #if (not pewrite_val(arg_raw)):
            #return False

    values = getRawValues(arg_raw)

       
    return mpt_levels_log.setpe(values)

#def pin_val(arg):

    #values = getRawValues(arg)

    #return True


def res(arg_raw):
    #if (not pin_val(arg_raw)):
            #return False

    values = getValues(arg_raw)
    #print ("values (parser):  ",values)
    
    return mpt_levels_log.setres(values)


#=======================Select Signals=============================================================

def pin(arg_raw):
    if (not pin_val(arg_raw)):
        return False

    values = getValues(arg_raw)
    print ("values (parser):  ",values)
    
    return mpt_levels_log.setpin(values)

def pin_val(arg):

    values = getRawValues(arg)

    if(len(values) > 32):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False
        
    #if (toInt(values[0]) < 0 or toInt(values[0]) > 8191):
        #   mpt_levels_log.printError("ERROR: Value out of range->Enter 0-13-bit value")

            #return False
    return True
#======================PE Ref Levels Setup===========================================================
def pdir(arg_raw):
    if (not pdir_val(arg_raw)):
        return False

    values = getValues(arg_raw)
    print ("values (parser):  ",arg_raw)

    return mpt_levels_log.setpdir(arg_raw)

def pdir_val(arg):

    values = getRawValues(arg)

    #if(len(values) > 3):
    #        mpt_levels_log.printError("ERROR: Too many arguments")
    #        return False
    #elif(len(values) < 1):
    #        mpt_levels_log.printError("ERROR: Too few arguments")
    #        return False

    #if (toInt(values[0]) < 0 or toInt(values[0]) > 8191):
    #        mpt_levels_log.printError("ERROR: Value out of range->Enter 0-13-bit value")

    #        return False
    return True

def f1(arg_raw):
    if (not f1_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_levels_log.setf1(values[0])

def f1_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < -6 or toInt(values[0]) > 6):
            mpt_levels_log.printError("ERROR: Value out of range->valid range is -6 to 6 V")
            return False

    return True

def f0(arg_raw):
    if (not f0_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_levels_log.setf0(values[0])

def f0_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < -6 or toInt(values[0]) > 6):
        mpt_levels_log.printError("ERROR: Value out of range->valid range is -6 to 6 V")
        return False

    return True

def vt(arg_raw):
    if (not vt_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_levels_log.setvt(values[0])

def vt_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < -6 or toInt(values[0]) > 6):
        mpt_levels_log.printError("ERROR: Value out of range->valid range is -6 to 6 V")
        return False

    return True


def cv(arg_raw):
    if (not cv_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_levels_log.setcv(values[0])

def cv_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < -6 or toInt(values[0]) > 6):
        mpt_levels_log.printError("ERROR: Value out of range->valid range is -6 to 6 V")
        return False

    return True

def fv(arg_raw):
    if (not fv_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_levels_log.setfv(values[0])

def fv_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < -6 or toInt(values[0]) > 6):
        mpt_levels_log.printError("ERROR: Value out of range->valid range is -6 to 6 V")
        return False

    return True


def fi(arg_raw):
    if (not fi_val(arg_raw)):
        return False

    rawvalues = getRawValues(arg_raw)
    values = getValues(arg_raw)

    return mpt_levels_log.setfi(values[0], rawvalues )

def fi_val(arg):

    values = getRawValues(arg)

    if(len(values) > 2):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False

    '''
    if (values[0] == -4.096 or values[0]== 4.096):
        pass    
    if (values[0] == -40.96 or values[0]== 40.96):
        pass        
    if (values[0] == -409.6 or values[0]== 409.6):
        if (values[1] ==  'ua'):
            pass
        else:
            mpt_levels_log.printError("ERROR: Unit should be uA")
            return False         
    else:    
        mpt_levels_log.printError("ERROR: Value out of range->valid range are: IR0: +/- 4.096 uA, IR1: +/- 40.96 uA, IR2: +/-409.6 uA, IR3: +/- 4.096 mA, IR4: +/- 40.96 mA")
        return False
    '''


    return True

def vclmp(arg_raw):
    if (not vclmp_val(arg_raw)):
        return False

    values = getValues(arg_raw)


    return mpt_levels_log.setvclmp(values[0])


def vclmp_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False

    if (toInt(values[0]) < 0  or toInt(values[0]) > 2.56):
        mpt_levels_log.printError("ERROR: Value out of range: Valid values are 0 to 2.56 V")
        return False



    return True


def iclmp(arg_raw):
    if (not iclmp_val(arg_raw)):
        return False

    rawvalues = getRawValues(arg_raw)
    values = getValues(arg_raw)
    
    

    return mpt_levels_log.seticlmp(values[0], rawvalues)


def iclmp_val(arg):

    values = getRawValues(arg)
    '''
    if(len(values) > 2):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False
    '''

    #if (values[0] <-1 ):
#    mpt_levels_log.printError("ERROR: Value out of range: Valid values are 0 to +/- IR range value")
    #           return False
    
    return True

def fm(arg_raw):
    if (not fm_val(arg_raw)):
         return False
    

    #values=[]
        #values=cmd_arr2
    values = getRawValues(arg_raw)
    #print ("values: ". values)
    #values = getValues(arg_raw)
    print ("values: ", values)

    
    return mpt_levels_log.setfm(values[0])


def fm_val(arg):
    
    #arg = cmd_arr2
    values=getRawValues(arg)
    #values=cmd_arr2
            
    print ("str(values[0]): ", values)
    if (values[0] == "pfv" or values[0] == "pfi"):
        pass
    else:
        mpt_levels_log.printError("ERROR: Ivalid value: Valid values are PFV, PFI")
        return False

    return True

def ir(arg_raw):
    if (not ir_val(arg_raw)):
        return False

    values = getRawValues(arg_raw)


    return mpt_levels_log.setir(values[0])


def ir_val(arg):

    values = getRawValues(arg)
    
    print ("IR <value>: " , values[0])

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False


    if (values[0] == "ir0" or values[0] == "ir1"):
        pass
    elif (values[0] == "ir2" or values[0] == "ir3"):
        pass
    elif (values[0] == "ir4"):
        pass
    else:
        mpt_levels_log.printError("ERROR: Ivalid value: Valid values are: IR0, IR1, IR2, IR3, IR4")
        return False

    return True

#===========ADC Measure=====================================================================================================================

def adc(arg_raw):
    if (not adc_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return mpt_levels_log.setadc(values[0])
def adc_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[0]) < 0 or toInt(values[0]) >0x1FFFF):
        mpt_levels_log.printError("ERROR:Value out of range: Valid range is 16-bit value")
        return False

    return True
#====================Cal Coefficients========================================================================================================
def c3(arg_raw):
    if (not c3_val(arg_raw)):
        return False
    
        #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return mpt_levels_log.setc3(values)

def c3_val(arg):

    values = getRawValues(arg)

    return True

def c2(arg_raw):
    if (not c2_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return mpt_levels_log.setc2(values)
def c2_val(arg):

    values = getRawValues(arg)
    '''
    if(len(values) > 2):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[1]) < 0 or toInt(values[1]) >0x1FFFF):
        mpt_levels_log.printError("ERROR:Value out of range: Valid range is 16-bit value")
        return False
    '''
    return True


def c1(arg_raw):
    if (not c1_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return mpt_levels_log.setc1(values)
def c1_val(arg):

    values = getRawValues(arg)
    '''
    if(len(values) > 2):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[1]) < 0 or toInt(values[1]) >0x1FFFF):
        mpt_levels_log.printError("ERROR:Value out of range: Valid range is 16-bit value")
        return False
    '''
    return True

def c0(arg_raw):
    if (not c0_val(arg_raw)):
        return False

    #values = getValues(arg_raw)
    values = getRawValues(arg_raw)

    return mpt_levels_log.setc0(values)
def c0_val(arg):

    values = getRawValues(arg)
    '''
    if(len(values) > 2):
        mpt_levels_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        mpt_levels_log.printError("ERROR: Too few arguments")
        return False


    if (toInt(values[1]) < 0 or toInt(values[1]) >0x1FFFF):
        mpt_levels_log.printError("ERROR:Value out of range: Valid range is 16-bit value")
        return False
    '''
    return True





#=============================================================================================================================================
def refresh(arg):
    mpt_levels_log.refresh()

    mpt_levels_log.dumpValues()
    return True

def block(arg):
    return True


#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "pin"   : "pin",
    "pdir"  : "pdir",
    "f1"    : "f1",
    "f0"    : "f0",    
    "vt"    : "vt",
    "cv"    : "cv",
    "fv"    : "fv",
    "fi"    : "fi",
    "vclmp"    : "vclmp",
    "iclmp"    : "iclmp",
    "fm"    : "fm",
    "ir"    : "ir",
    "adc"    : "adc",
    "c3"    : "c3",
    "c2"    : "c2",
    "c1"    : "c1",
    "c0"    : "c0",
    "pewrite" :"pewrite",
    "res"   : "res"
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
        mpt_levels_log.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        mpt_levels_log.printError("ERROR: Command chain must start with command")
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
