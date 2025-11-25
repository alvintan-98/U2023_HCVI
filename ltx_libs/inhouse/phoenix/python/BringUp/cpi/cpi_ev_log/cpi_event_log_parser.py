#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import cpi_event_log, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI
rx_event_log_mem_dict    = cpi_event_log.rx_event_log_mem_dict
tx_event_log_mem_dict    = cpi_event_log.tx_event_log_mem_dict
trg_src_mem_dict = cpi_event_log.trg_src_mem_dict
trg_msk_mem_dict = cpi_event_log.trg_msk_mem_dict
rx_tx_ptr_mem_dict = cpi_event_log.rx_tx_ptr_mem_dict

# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias                = dict()

toInt = cpi_event_log.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = cpi_event_log.refresh

# Call this function to refresh data in rx_event_log_mem_dict
getRxEventLogMem = cpi_event_log.getRxEventLogMem

# Call this function to refresh data in tx_event_log_mem_dict
getTxEventLogMem = cpi_event_log.getTxEventLogMem

# Call this function to refresh data in trg_src_mem_dict
getTrgSrcData = cpi_event_log.getTrgSrcData

# Call this function to refresh data in trg_msk_mem_dict
getTrgMskData = cpi_event_log.getTrgMskData

# Call this function to refresh data in rx_tx_ptr_mem_dict
getRXTXlogPtr = cpi_event_log.getRXTXlogPtr


#global variables........................
cmd_raw=""


# This block contains definitions of command functions
# and validation functions

checkSlot = cpi_event_log.checkSlot
checkState = cpi_event_log.checkState

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return cpi_event_log.getLastError()

#-----------Trigger Source----------------------

def log_en(arg_raw):
    if (not log_trgsrc_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return cpi_event_log.setLogEn(values[0])

def log_cap_size(arg_raw):
    if (not log_cpsize_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return cpi_event_log.setLogCapSize(values[0])

def log_ten(arg_raw):
    if (not log_trgsrc_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setLogTEN(values[0])

def log_ren(arg_raw):
    if (not log_trgsrc_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setLogREN(values[0])

def log_nop(arg_raw):
    if (not log_trgsrc_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setLogNOP(values[0])

def log_crc(arg_raw):
    if (not log_trgsrc_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setLogCRC(values[0])

def log_gti(arg_raw):
    if (not log_trgsrc_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setLogGTI(values[0])

def log_gto(arg_raw):
    if (not log_trgsrc_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setLogGTO(values[0])

def log_thoff(arg_raw):
    if (not log_thoff_val(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setLogTHOFF(values[0])

def log_thoff_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0]) > 65535):
        cpi_event_log.printError("ERROR: Value out of range-Enter Value between 0 and 65536")
        return False
    return True

def log_cpsize_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0]) > 511):
        cpi_event_log.printError("ERROR: Value out of range-Enter Value between 0 and 511")
        return False
    return True

def log_trgsrc_val(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        cpi_event_log.printError("ERROR: Value out of range-only except '1' or '0'")
        return False
    return True
#==============Trigger Mask/Match==========================================================
#--------Checking argument--------------------------------------
#----------for 3bits(f1,f0)-----------------------------------------------
def log_f1f0(arg):

    values = getRawValues(arg)

    if(toInt(values[1]) < 0 or toInt(values[1]) > 7):
        cpi_event_log.printError("ERROR: Value out of range-only except 0-7")
        return False
    return True
#----------for 7bits(ev)-----------------------------------------------
def log_ev(arg):

    values = getRawValues(arg)

    if(toInt(values[1]) < 0 or toInt(values[1]) > 255):
        cpi_event_log.printError("ERROR: Value out of range-only except '0-255")
        return False
    return True
#----------for 2bits(opp)-----------------------------------------------

def log_opp(arg):

    values = getRawValues(arg)

    if(toInt(values[1]) < 0 or toInt(values[1]) > 2):
        cpi_event_log.printError("ERROR: Value out of range-only except '0-2")
        return False
    return True
#----------for 4bits(opc)-----------------------------------------------
def log_opc(arg):

    values = getRawValues(arg)

    if(toInt(values[1]) < 0 or toInt(values[1]) > 15):
        cpi_event_log.printError("ERROR: Value out of range-only except '0-15'")
        return False
    return True
#----------for 1bit(rer)-----------------------------------------------
def log_rer(arg):

    values = getRawValues(arg)

    if(toInt(values[1]) < 0 or toInt(values[1]) > 1):
        cpi_event_log.printError("ERROR: Value out of range-only except '0 or 1")
        return False
    return True
#================RX TX Log Ptr==================================================
#------------------Value checking-----------------------------------------------
def log_readptr(arg):

    values = getRawValues(arg)

    if(toInt(values[1]) < 0 or toInt(values[1]) > 1023):
        cpi_event_log.printError("ERROR: Value out of range-only except vales between '0-1023'")
        return False
    return True

def log_writeptr(arg):

    values = getRawValues(arg)

    if(toInt(values[1]) < 0 or toInt(values[1]) > 511):
        cpi_event_log.printError("ERROR: Value out of range-only except vales between '0-511'")
        return False
    return True

#-------------------------------RX/TXFuncation calls------------------------------
def log_rxtxptr(arg_raw):
    values=getRawValues(arg_raw)
    if(len(values) > 2):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False

    if(values[0] == "rx"):
        if (cmd_raw=="rptr"):
            return log_rxreadptr(arg_raw)
        elif(cmd_raw=="wptr"):
            return log_rxwriteptr(arg_raw)
    elif(values[0] == "tx"):
        if (cmd_raw=="rptr"):
            return log_txreadptr(arg_raw)
        elif(cmd_raw=="wptr"):
            return log_txwriteptr(arg_raw)
    else:
        cpi_event_log.printError("ERROR: Wrong field value-only except'rx' or 'tx'")
        return False

    return

def log_rxreadptr(arg_raw):
    if (not log_readptr(arg_raw)):
        return False

    values = getValues(arg_raw)
      
    return cpi_event_log.setRptrRxevent(values[1])

def log_rxwriteptr(arg_raw):
    if (not log_writeptr(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setWptrRxevent(values[1])

def log_txreadptr(arg_raw):
    if (not log_readptr(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setRptrTxevent(values[1])

def log_txwriteptr(arg_raw):
    if (not log_writeptr(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setWptrTxevent(values[1])

#----------------Trigger Mask/Match function calls-------------------------------
def log_trgMaskMatch(arg_raw):

    values=getRawValues(arg_raw)
    if(len(values) > 2):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False

    
    if(toInt(values[0]) == 100):
        if (cmd_raw=="f1"):
            return log_f1rxmsk(arg_raw)
        elif(cmd_raw=="f0"):
            return log_f0rxmsk(arg_raw)
        elif(cmd_raw=="ev"):
            return log_evrxmsk(arg_raw)
        elif(cmd_raw=="opp"):
            return log_opprxmsk(arg_raw)
        elif(cmd_raw=="opc"):
            return log_opcrxmsk(arg_raw)
        elif(cmd_raw=="rer"):
            return log_rerrxmsk(arg_raw)
    elif(toInt(values[0]) ==101):
        if(cmd_raw=="f1"):
            return log_f1rxmtc(arg_raw)
        elif(cmd_raw=="f0"):
            return log_f0rxmtc(arg_raw)
        elif(cmd_raw=="ev"):
            return log_evrxmtc(arg_raw)
        elif(cmd_raw=="opp"):
            return log_opprxmtc(arg_raw)
        elif(cmd_raw=="opc"):
            return log_opcrxmtc(arg_raw)
        elif(cmd_raw=="rer"):
            return log_rerrxmtc(arg_raw)
    elif(toInt(values[0]) == 102):
        if(cmd_raw=="f1"):
            return log_f1txmsk(arg_raw)
        elif(cmd_raw=="f0"):
            return log_f0txmsk(arg_raw)
        elif(cmd_raw=="ev"):
            return log_evtxmsk(arg_raw)
        elif(cmd_raw=="opp"):
            return log_opptxmsk(arg_raw)
        elif(cmd_raw=="opc"):
            return log_opctxmsk(arg_raw)
        elif(cmd_raw=="rer"):
            cpi_event_log.printError("ERROR: N/A for TX")
            return False
    elif(toInt(values[0]) == 103):
        if(cmd_raw=="f1"):
            return log_f1txmtc(arg_raw)
        elif(cmd_raw=="f0"):
            return log_f0txmtc(arg_raw)
        elif(cmd_raw=="ev"):
            return log_evtxmtc(arg_raw)
        elif(cmd_raw=="opp"):
            return log_opptxmtc(arg_raw)
        elif(cmd_raw=="opc"):
            return log_opctxmtc(arg_raw)
        elif(cmd_raw=="rer"):
            cpi_event_log.printError("ERROR: N/A TX")
            return False
    else:
        cpi_event_log.printError("ERROR: Invalid feild number.Only except: 100,101,102,103")
        return False

    return
#-------------Trigger RX Mask functions--------------------------------
def log_f1rxmsk(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)


    return cpi_event_log.setF1logMskRx(values[1])


def log_f0rxmsk(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF0logMskRx(values[1])

def log_evrxmsk(arg_raw):
    if (not log_ev(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setevlogMskRx(values[1])

def log_opprxmsk(arg_raw):
    if (not log_opp(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopplogMskRx(values[1])

def log_opcrxmsk(arg_raw):
    if (not log_opc(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopclogMskRx(values[1])

def log_rerrxmsk(arg_raw):
    if (not log_rer(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setrxerrlogMskRx(values[1])

#-------------Trigger Rx Match functions----------------------------------------------------------
def log_f1rxmtc(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF1logMtcRx(values[1])


def log_f0rxmtc(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF0logMtcRx(values[1])

def log_evrxmtc(arg_raw):
    if (not log_ev(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setevlogMtcRx(values[1])

def log_opprxmtc(arg_raw):
    if (not log_opp(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopplogMtcRx(values[1])

def log_opcrxmtc(arg_raw):
    if (not log_opc(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopclogMtcRx(values[1])

def log_rerrxmtc(arg_raw):
    if (not log_rer(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setrxerrlogMtcRx(values[1])

#-----------------Trigger TX Mask functions--------------------------------------------------------------------
def log_f1txmsk(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF1logMskTx(values[1])


def log_f0txmsk(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF0logMskTx(values[1])

def log_evtxmsk(arg_raw):
    if (not log_ev(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setevlogMskTx(values[1])

def log_opptxmsk(arg_raw):
    if (not log_opp(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopplogMskTx(values[1])

def log_opctxmsk(arg_raw):
    if (not log_opc(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopclogMskTx(values[1])
#--------------------Trigger TX Match functions----------------------------------------------------
def log_f1txmtc(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF1logMtcTx(values[1])


def log_f0txmtc(arg_raw):
    if (not log_f1f0(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF0logMtcTx(values[1])

def log_evtxmtc(arg_raw):
    if (not log_ev(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setevlogMtcTx(values[1])

def log_opptxmtc(arg_raw):
    if (not log_opp(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopplogMtcTx(values[1])

def log_opctxmtc(arg_raw):
    if (not log_opc(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopclogMtcTx(values[1])
#===========================RX Event Log=====================================================================
#------------------Checking for command---------------------------------------------------------

def log_f1f0log(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0]) > 7):
        cpi_event_log.printError("ERROR: Value out of range-only except 0-7")
        return False
    return True
#----------for 7bits(ev)-----------------------------------------------
def log_evlog(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False


    if(toInt(values[0]) < 0 or toInt(values[0]) > 255):
        cpi_event_log.printError("ERROR: Value out of range-only except '0-255")
        return False
    return True
#----------for 2bits(opp)-----------------------------------------------

def log_opplog(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False


    if(toInt(values[0]) < 0 or toInt(values[0]) > 2):
        cpi_event_log.printError("ERROR: Value out of range-only except '0-2")
        return False
    return True
#----------for 4bits(opc)-----------------------------------------------
def log_opclog(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0]) > 15):
        cpi_event_log.printError("ERROR: Value out of range-only except '0-15'")
        return False
    return True
#----------for 1bit(rer)-----------------------------------------------
def log_rerlog(arg):

    values = getRawValues(arg)

    if(len(values) > 1):
        cpi_event_log.printError("ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        cpi_event_log.printError("ERROR: Too few arguments")
        return False
        
    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        cpi_event_log.printError("ERROR: Value out of range-only except '0 or 1")
        return False
    return True
#----------------------------RX EVENT functions-------------------------------------
def log_f1rxlog(arg_raw):
    if (not log_f1f0log(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF1logRxevent(values[0])


def log_f0rxlog(arg_raw):
    if (not log_f1f0log(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF0logRxevent(values[0])

def log_evrxlog(arg_raw):
    if (not log_evlog(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setevlogRxevent(values[0])

def log_opprxlog(arg_raw):
    if (not log_opplog(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopplogRxevent(values[0])

def log_opcrxlog(arg_raw):
    if (not log_opclog(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopclogRxevent(values[0])

def log_rerrxlog(arg_raw):
    if (not log_rerlog(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.seterrlogRxevent(values[0])



#============================TX Event Log====================================================================

def log_f1txlog(arg_raw):
    if (not log_f1f0log(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF1logTxevent(values[0])


def log_f0txlog(arg_raw):
    if (not log_f1f0log(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setF0logTxevent(values[0])

def log_evtxlog(arg_raw):
    if (not log_evlog(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setevlogTxevent(values[0])

def log_opptxlog(arg_raw):
    if (not log_opplog(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopplogTxevent(values[0])

def log_opctxlog(arg_raw):
    if (not log_opclog(arg_raw)):
        return False

    values = getValues(arg_raw)

    return cpi_event_log.setopclogTxevent(values[0])

#=============================================================================================================

def refresh(arg):
    cpi_event_log.refresh()
    cpi_event_log.dumpValues()
    return True

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "f1"              : "log_trgMaskMatch",
    "f0"              : "log_trgMaskMatch",
    "ev"             : "log_trgMaskMatch",    
    "opp"          : "log_trgMaskMatch",
    "opc"             : "log_trgMaskMatch",    
    "rer"             : "log_trgMaskMatch",
    "logen"           : "log_en",
    "csize"           : "log_cap_size",
    "ten"             : "log_ten",
    "ren"             : "log_ren",
    "nop"             : "log_nop",
    "crc"          : "log_crc",
    "gti"          : "log_gti",
    "gto"          : "log_gto",
    "thoff"          : "log_thoff",
    "rf1"          : "log_f1rxlog",
    "rf0"          : "log_f0rxlog",
    "rev"          : "log_evrxlog",
    "ropp"          : "log_opprxlog",
    "ropc"          : "log_opcrxlog",
    "rerr"          : "log_rerrxlog",    
    "tf1"          : "log_f1txlog",
    "tf0"          : "log_f0txlog",
    "tev"          : "log_evtxlog",
    "topp"          : "log_opptxlog",
    "topc"          : "log_opctxlog",
    "rptr"          : "log_rxtxptr",
    "wptr"          : "log_rxtxptr"    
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
        cpi_event_log.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        cpi_event_log.printError("ERROR: Command chain must start with command")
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
        if(command == "exit"):

            return

        parse(command)

#################################################
    """
        Main entry.
    """
if __name__ == "__main__":
    startLoop()
