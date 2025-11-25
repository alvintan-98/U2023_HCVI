#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import ev_log, re

#---Dictionaries and functions for GUI---
# Don't show keys in GUI
flog_mem_dict    = ev_log.flog_mem_dict
slog_mem_dict    = ev_log.slog_mem_dict
mlog_mem_dict    = ev_log.mlog_mem_dict
dlog_mem_dict    = ev_log.dlog_mem_dict
trg_src_mem_dict = ev_log.trg_src_mem_dict
trg_msk_mem_dict = ev_log.trg_msk_mem_dict


# Gui Mode indicator
GUImode = False

# Key - alias, Value - command
alias                = dict()

toInt = ev_log.toInt
# Use this function to refresh information in GUI dictionaries

# Call refresh to get refresh data in ALL dictionaries
#refresh = ev_log.refresh

# Call this function to refresh data in flog_mem_dict
getFlogMem = ev_log.getFlogMem

# Call this function to refresh data in slog_mem_dict
getSlogMem = ev_log.getSlogMem

# Call this function to refresh data in mlog_mem_dict
getMlogMem = ev_log.getMlogMem

# Call this function to refresh data in dlog_mem_dict
getDlogMem = ev_log.getDlogMem

# Call this function to refresh data in trg_src_mem_dict
getTrgSrcData = ev_log.getTrgSrcData

# Call this function to refresh data in trg_msk_mem_dict
getTrgMskData = ev_log.getTrgMskData


# This block contains definitions of command functions
# and validation functions

checkSlot = ev_log.checkSlot
checkState = ev_log.checkState

bRefresh = True


#-------------Wrapper for Get Last Error function
# No need to abuse callable assignments
def getLastError():
    '''
    '''
    return ev_log.getLastError()

# getLastError()

#-----------Fail Log Functions-----------------
def fail1_log(arg_raw):
    if (not fail1_log_val(arg_raw)):
        return False
    
    values = getRawValues(arg_raw)
    
    if (values[0].upper() == 'FTR'):
        return ev_log.setF1logFtr(toInt(values[1]))
    elif(values[0].upper() == 'CLR'):
        return ev_log.setFlogClr()
    elif(values[0].upper() == 'MASK'):
        return ev_log.setF1logMsk(toInt(values[1]))
    
    
def fail1_log_val(arg):
    
    values = getRawValues(arg)
    cmd_list = ['CLR', 'FTR', 'MASK']    
    if (not values[0].upper() in cmd_list):
        ev_log.printError("FAIL1 LOG Illegal command")

    if (values[0].upper() == 'CLR'):
        if(len(values) > 1):
            ev_log.printError("FAIL1 LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 1):
            ev_log.printError("FAIL1 LOG ERROR: Too few arguments")
            return False
    else :
        if(len(values) > 2):
            ev_log.printError("FAIL1 LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 2):
            ev_log.printError("FAIL1 LOG ERROR: Too few arguments")
            return False

        if (values[0].upper() == 'FTR'):
            if(toInt(values[1]) < 0 or toInt(values[1]) > 1048575):
                ev_log.printError("Fail1 Log FTR Value Out of Range")
                return False
        elif (values[0].upper() == 'MASK'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                ev_log.printError("Fail1 Log MASK Value Out of Range")
                return False
                    
    
    return True

def fail0_log(arg_raw):
    if (not fail0_log_val(arg_raw)):
        return False
    
    values = getRawValues(arg_raw)

    if (values[0].upper() == 'CLR'):
        return ev_log.setFlogClr()
    elif(values[0].upper() == 'FTR'):
        return ev_log.setF0logFtr(toInt(values[1]))
    elif(values[0].upper() == 'MASK'):
        return ev_log.setF0logMsk(toInt(values[1]))


def fail0_log_val(arg):
    
    values = getRawValues(arg)
    cmd_list = ['CLR', 'FTR', 'MASK']    
    if (not values[0].upper() in cmd_list):
        ev_log.printError("FAIL0 LOG Illegal command")
    
    if (values[0].upper() == 'CLR'):
        if(len(values) > 1):
            ev_log.printError("FAIL0 LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 1):
            ev_log.printError("FAIL0 LOG ERROR: Too few arguments")
            return False
    else :
        if(len(values) > 2):
            ev_log.printError("FAIL0 LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 2):
            ev_log.printError("FAIL0 LOG ERROR: Too few arguments")
            return False

        if (values[0].upper() == 'FTR'):
            if(toInt(values[1]) < 0 or toInt(values[1]) > 1048575):
                ev_log.printError("FAIL0 LOG FTR Value Out of Range")
                return False
        elif (values[0].upper() == 'MASK'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
                ev_log.printError("FAIL0 LOG MASK Value Out of Range")
                return False
    
    return True

#-----------Slave Event Log Functions----------
def slv_ev_log(arg_raw):
    if (not slv_ev_log_val(arg_raw)):
        return False
    
    values = getRawValues(arg_raw)
    
    if (values[0].upper() == 'CLR'):
        return ev_log.setSlogClr()
    elif (values[0].upper() == 'FTR'):
        return ev_log.setSlogFtr(toInt(values[1]))

def slv_ev_log_val(arg):
    
    values = getRawValues(arg)

    cmd_list = ['CLR', 'FTR']    
    if (not values[0].upper() in cmd_list):
        ev_log.printError("SLAVE EVENT LOG Illegal command")

    if (values[0].upper() == 'CLR'):
        if(len(values) > 1):
            ev_log.printError("SLAVE EVENT LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 1):
            ev_log.printError("SLAVE EVENT LOG ERROR: Too few arguments")
            return False
    else :
        if(len(values) > 2):
            ev_log.printError("SLAVE EVENT LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 2):
            ev_log.printError("SLAVE EVENT LOG ERROR: Too few arguments")
            return False
        
        if (values[0].upper() == 'FTR'):
            if(toInt(values[1]) < 0 or toInt(values[1]) > 18446744073709551615):
                ev_log.printError("Slave Event Log FTR Value Out of Range")
                return False
    return True

def slt_ev_msk(arg_raw):
    if (not slt_ev_msk_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)

    return ev_log.setSlotEvMsk(values[0])

def slt_ev_msk_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("SLOT EVENT MASK ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("SLOT EVENT MASK ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0]) > 255):
        ev_log.printError("Slave Event Log MASK Value Out of Range")
        return False

    return True

def slv_ev_opc(arg_raw):
    if (not slv_ev_opc_val(arg_raw)):
        return False
    
    values = getRawValues(arg_raw)
    
    if (values[0].upper() == 'CLR'):
        return ev_log.setSlogClr()
    elif (values[0].upper() == 'FTR'):
        return ev_log.setSopcFtr(toInt(values[1]))
    elif (values[0].upper() == 'MASK'):
        return ev_log.setSopcMsk(toInt(values[1]))
    elif (values[0].upper() == 'MATCH'):
        return ev_log.setSopcMatch(toInt(values[1]))

def slv_ev_opc_val(arg):
    
    values = getRawValues(arg)

    cmd_list = ['CLR', 'FTR', 'MASK', 'MATCH']    
    if (not values[0].upper() in cmd_list):
        ev_log.printError("SLAVE EVENT OPCODE Illegal command")

    if (values[0].upper() == 'CLR'):
        if(len(values) > 1):
            ev_log.printError("SLAVE EVENT OPCODE ERROR: Too many arguments")
            return False
        elif(len(values) < 1):
            ev_log.printError("SLAVE EVENT OPCODE ERROR: Too few arguments")
            return False
    else :
        if(len(values) > 2):
            ev_log.printError("SLAVE EVENT OPCODE ERROR: Too many arguments")
            return False
        elif(len(values) < 2):
            ev_log.printError("SLAVE EVENT OPCODE ERROR: Too few arguments")
            return False
        if (values[0].upper() == 'FTR'):
            if(toInt(values[1]) < 0 or toInt(values[1]) > 15):
                ev_log.printError("SLAVE EVENT OPCODE Log FTR Value Out of Range")
                return False
        elif (values[0].upper() == 'MASK'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 4095):
                ev_log.printError("SLAVE EVENT OPCODE Log MASK Value Out of Range")
                return False
        elif (values[0].upper() == 'MATCH'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 4095):
                ev_log.printError("SLAVE EVENT OPCODE Log MATCH Value Out of Range")
                return False
    return True

#-----------Master Event Log Functions---------
def mstr_ev_log(arg_raw):
    if (not mstr_ev_log_val(arg_raw)):
        return False
    
    values = getRawValues(arg_raw)

    if (values[0].upper() == 'CLR'):
        return ev_log.setMlogClr()
    elif (values[0].upper() == 'FTR'):
        return ev_log.setMlogFtr(toInt(values[1]))
    elif (values[0].upper() == 'MASK'):
        return ev_log.setMlogMsk(toInt(values[1]))
    elif (values[0].upper() == 'MATCH'):
        return ev_log.setMlogMatch(toInt(values[1]))    

def mstr_ev_log_val(arg):
    
    values = getRawValues(arg)

    cmd_list = ['CLR', 'FTR', 'MASK', 'MATCH']    
    if (not values[0].upper() in cmd_list):
        ev_log.printError("MASTER EVENT LOG Illegal command")

    if (values[0].upper() == 'CLR'):
        if(len(values) > 1):
            ev_log.printError("MASTER EVENT LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 1):
            ev_log.printError("MASTER EVENT LOG ERROR: Too few arguments")
            return False
    else :
        if(len(values) > 2):
            ev_log.printError("MASTER EVENT LOG ERROR: Too many arguments")
            return False
        elif(len(values) < 2):
            ev_log.printError("MASTER EVENT LOG ERROR: Too few arguments")
            return False
        
        if (values[0].upper() == 'FTR'):
            if(toInt(values[1]) < 0 or toInt(values[1]) >18446744073709551616 ):
                ev_log.printError("MASTER EVENT LOG ERROR: FTR Value Out of Range")
                return False
        elif (values[0].upper() == 'MASK'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 18446744073709551616):
                ev_log.printError("MASTER EVENT LOG ERROR: Log MASK Value Out of Range")
                return False
        elif (values[0].upper() == 'MATCH'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 18446744073709551616):
                ev_log.printError("MASTER EVENT LOG ERROR: Log MATCH Value Out of Range")
                return False
    
    return True

def mstr_ev_opc(arg_raw):
    if (not mstr_ev_opc_val(arg_raw)):
        return False
    
    values = getRawValues(arg_raw)
    
    if (values[0].upper() == 'CLR'):
        return ev_log.setMlogClr()
    elif (values[0].upper() == 'FTR'):
        return ev_log.setMopcFtr(toInt(values[1]))
    elif (values[0].upper() == 'MASK'):
        return ev_log.setMopcMsk(toInt(values[1]))
    elif (values[0].upper() == 'MATCH'):
        return ev_log.setMopcMatch(toInt(values[1]))    


def mstr_ev_opc_val(arg):
    
    
    values = getRawValues(arg)

    cmd_list = ['CLR', 'FTR', 'MASK', 'MATCH']    
    if (not values[0].upper() in cmd_list):
        ev_log.printError("MASTER EVENT Illegal command")
        
    if (values[0].upper() == 'CLR'):
        if(len(values) > 1):
            ev_log.printError("MASTER EVENT OPCODE ERROR: Too many arguments")
            return False
        elif(len(values) < 1):
            ev_log.printError("MASTER EVENT OPCODE ERROR: Too few arguments")
            return False
    else :
        if(len(values) > 2):
            ev_log.printError("MASTER EVENT OPCODE ERROR: Too many arguments")
            return False
        elif(len(values) < 2):
            ev_log.printError("MASTER EVENT OPCODE ERROR: Too few arguments")
            return False
        if (values[0].upper() == 'FTR'):
            if(toInt(values[1]) < 0 or toInt(values[1]) > 63):
                ev_log.printError("MASTER EVENT OPCODE ERROR: FTR Value Out of Range")
                return False
        elif (values[0].upper() == 'MASK'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 4095):
                ev_log.printError("MASTER EVENT OPCODE ERROR :MASK Value Out of Range")
                return False
        elif (values[0].upper() == 'MATCH'):
            if (toInt(values[1]) < 0 or toInt(values[1]) > 4095):
                ev_log.printError("MASTER EVENT OPCODE ERROR : MATCH Value Out of Range")
                return False
    return True

#-----------Status signal trigger mask Functions
def stat_sgl_trg_msk(arg_raw):
    if (not stat_sgl_trg_msk_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setEStatMsk(values[0])

def stat_sgl_trg_msk_val(arg):
    
    values = getRawValues(arg)
    
    if(len(values) > 1):
        ev_log.printError("STATUS SIGNAL ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("STATUS SIGNAL ERROR: Too few arguments")
        return False
    if(toInt(values[0]) < 0 or toInt(values[0]) > 4294967295 ):
        ev_log.printError("STATUS SIGNAL ERROR: Value out of range")
        return False
    return True

#-----------Log Functions----------------------
def log_en(arg_raw):
    if (not log_en_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setLogEn(values[0])

def log_en_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("LOG ENABLE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("LOG ENABLE ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        ev_log.printError("LOG ENABLE ERROR: Value out of range")
        return False

    return True

def log_cap_size(arg_raw):
    if (not log_cap_size_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setLogCapSize(values[0])

def log_cap_size_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("LOG CAPTURE SIZE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("LOG CAPTURE SIZE ERROR: Too few arguments")
        return False
    
    if(toInt(values[0]) < 0 or toInt(values[0]) > 511):
        ev_log.printError("LOG ENABLE ERROR: Value out of range")
        return False
    return True

#-----------Trigger Functions------------------
def trg_slt_fail(arg_raw):
    if (not trg_slt_fail_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setTrgSltFail(values[0])

def trg_slt_fail_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("TRIGGER SLOT FAIL ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("TRIGGER SLOT FAIL ERROR: Too few arguments")
        return False
    
    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        ev_log.printError("TRIGGER SLOT FAIL ERROR: Value out of range")
        return False

    
    return True

def trg_slt_ev(arg_raw):
    if (not trg_slt_ev_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setTrgSltEv(values[0])

def trg_slt_ev_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("TRIGGER SLOT EVENT ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("TRIGGER SLOT EVENT ERROR: Too few arguments")
        return False
    
    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        ev_log.printError("TRIGGER SLOT EVENT ERROR: Value out of range")
        return False
    
    return True

def trg_slt_cpu_opc(arg_raw):
    if (not trg_slt_cpu_opc_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setTrgSltCpuOpc(values[0])

def trg_slt_cpu_opc_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("TRIGGER SLOT CPU OPCODE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("TRIGGER SLOT CPU OPCODE ERROR: Too few arguments")
        return False
    
    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        ev_log.printError("TRIGGER SLOT CPU OPCODE ERROR: Value out of range")
        return False
    
    return True

def trg_mstr_ev(arg_raw):
    if (not trg_mstr_ev_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setTrgMstrEv(values[0])

def trg_mstr_ev_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("TRIGGER MASTER EVENT ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("TRIGGER MASTER EVENT ERROR: Too few arguments")
        return False
    
    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        ev_log.printError("TRIGGER MASTER EVENT ERROR: Value out of range")
        return False
    return True

def trg_mstr_cpu_opc(arg_raw):
    if (not trg_mstr_cpu_opc_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setTrgMstrCpuOpc(values[0])

def trg_mstr_cpu_opc_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("TRIGGER MASTER CPU OPCODE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("TRIGGER MASTER CPU OPCODE ERROR: Too few arguments")
        return False
    
    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        ev_log.printError("TRIGGER MASTER CPU OPCODE ERROR: Value out of range")
        return False
    
    return True

def trg_aux_sgl(arg_raw):
    if (not trg_aux_sgl_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setTrgAuxSgl(values[0])

def trg_aux_sgl_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("TRIGGER AUXILLARY SIGNAL ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("TRIGGER AUXILLARY SIGNAL ERROR: Too few arguments")
        return False
    
    if(toInt(values[0]) < 0 or toInt(values[0]) > 1):
        ev_log.printError("TRIGGER AUXILLARY SIGNAL ERROR: Value out of range")
        return False
    
    return True

def slt_trg_en(arg_raw):
    if (not slt_trg_en_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setSltTrgEn(values[0])

def slt_trg_en_val(arg):
    
    slot_lst = list(range(20))
    slot_lst.append(29)
    slot_lst.append(30)
    slot_lst.append(31)
    

    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("SLOT TRIGGER ENABLE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("SLOT TRIGGER ENABLE ERROR: Too few arguments")
        return False

    if(not int(values[0]) in slot_lst):
        ev_log.printError("SLOT TRIGGER ENABLE ERROR: Value out of range")
        return False

    return True

def trg_hld_off(arg_raw):
    if (not trg_hld_off_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setTrgHldOff(values[0])

def trg_hld_off_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("TRIGGER HOLD OFF ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("TRIGGER HOLD OFF ERROR: Too few arguments")
        return False

    if(toInt(values[0]) < 0 or toInt(values[0])> 65535):
        ev_log.printError("TRIGGER HOLD OFF ERROR: Value out of range")
        return False
    
    
    return True

#-----------DONE Flag Log Functions------------
def done_msk_en(arg_raw):
    if (not done_msk_en_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setDoneMskEn(values[0], values[1])

def done_msk_en_val(arg):
    
    slot_lst = range (21)
    
    values = getRawValues(arg)
    
    if(len(values) > 2):
        ev_log.printError("DONE MASK ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        ev_log.printError("DONE MASK ERROR: Too few arguments")
        return False
    
    if (toInt(values[0]) <0 or toInt(values[0])>255):
        ev_log.printError("FLAG ID ERROR: Value Out of Range")
        return False

    if (not toInt(values[1]) in slot_lst):
        ev_log.printError("SLOT  ERROR : Value Out of Range")
        return False
    
    return True

def done_msk_clr(arg_raw):
    if (not done_msk_clr_val(arg_raw)):
        return False
    
    values = getRawValues(arg_raw)
    
    if (values[0].upper() == 'ALL'):
        return ev_log.setDoneMskClr('ALL')
    else:
        return ev_log.setDoneMskClr(toInt(values[0]))

def done_msk_clr_val(arg):
    
    values = getRawValues(arg)

    if(len(values) > 1):
        ev_log.printError("DONE MASK CLEAR ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        ev_log.printError("DONE MASK CLEAR ERROR: Too few arguments")
        return False
    
    if (toInt(values[0]) <0 or toInt(values[0])>255 or values[0].upper() != 'ALL'):
        ev_log.printError("FLAG ID ERROR: Value Out of Range or Illegal cmd")
        return False

    return True

def done_typ_set(arg_raw):
    if (not done_typ_set_val(arg_raw)):
        return False
    
    values = getValues(arg_raw)
    
    return ev_log.setDoneTyp(values[0], values[1])


def done_typ_set_val(arg):
    
    values = getRawValues(arg)
    
    if(len(values) > 2):
        ev_log.printError("DONE TYPE ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        ev_log.printError("DONE TYPE ERROR: Too few arguments")
        return False
    
    if (toInt(values[0]) <0 or toInt(values[0])>255):
        ev_log.printError("FLAG ID ERROR: Value Out of Range")
        return False

    if (toInt(values[1]) < 0 or toInt(values[1]) > 1):
        ev_log.printError("DONE TYPE Value ERROR : Value Out of Range")
        return False
    
    return True
#-----------Standard Functions----------------


def refresh(arg):
    ev_log.refresh()
    ev_log.dumpValues()
    return True

def block(arg):
    return True

#-------------End-----------------------------
# This block contains connections between
# command promt functions and real functions
command = {
    "f1"              : "fail1_log",
    "f0"              : "fail0_log",
    "se"              : "slv_ev_log",    
    "sle"              : "slt_ev_msk",
    "opc"             : "slv_ev_opc",
    "me"              : "mstr_ev_log",    
    "mopc"            : "mstr_ev_opc",
    "estat"           : "stat_sgl_trg_msk",
    "logen"           : "log_en",
    "csize"           : "log_cap_size",
    "fen"             : "trg_slt_fail",
    "een"             : "trg_slt_ev",
    "cen"             : "trg_slt_cpu_opc",
    "men"             : "trg_mstr_ev",
    "mcen"            : "trg_mstr_cpu_opc",
    "aen"             : "trg_aux_sgl",
    "ten"             : "slt_trg_en",
    "thoff"           : "trg_hld_off",
    "dmsk"            : "done_msk_en",
    "dclr"            : "done_msk_clr",
    "dtyp"            : "done_typ_set"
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
        ev_log.printError("ERROR: No legal commands found")
        return False

    if(not(0 in index_arr)):
        ev_log.printError("ERROR: Command chain must start with command")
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
