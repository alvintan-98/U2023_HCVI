#! /usr/bin/python
import sys, getopt, traceback, os, string, time, re
from stat import *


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

__processTHCTL = True

if __processTHCTL :
    try:
        import InstrGeneric
        import THCTL
        import PHX_DADAPTER
        import PHX_XADAPTER
        from InstrGeneric import TesterBus
        from TesterBus import CAP

    except:
        print ("Can't find import files")
        sys.exit(1)


#--------------------Variables Block---------------
# Gui Mode Indicator
GUImode = False


#Instrument Resource and Object Definition

global ML
global aBuf
global instrRes
global instrObj
global s
global __selectedCpin
global __selectedCpid
global __selectedCpix

__userSelectedSlot = 20
__selectedHwSlot = 30
__selectedCpin = 0
__selectedCpid = 0
__selectedCpix = 0

ML = ""

isSlotSet = False
isMemSet  = False

MEM_SIZE = 256

global lastError
lastError = ''

logMemDispStartPos = 0

#---Dictionaries for GUI---
# Don't show key in GUI
slot_mem_dict       = dict()
store_cycle_dict    = dict()
capture_trig_dict   = dict()
trigger_ctrl_dict   = dict()
mem_location_dict   = dict()
wr_64_32_pckts_dict = dict()
cpld_cpl_pckts_dict = dict()
# Row Format
rf_mem_log_dict  = dict()
# Formatted Display
fd_mem_log_dict  = dict()

# Utility functions
def toInt(arg):
    if(re.match("^0x[0-9a-f]+$",arg) != None):
        return int(arg,16)
    elif(re.match("^[0]+b[0-1]+$",arg) != None):
        bin_arg = arg.replace("0b","")
        bin_arg = bin_arg.replace("b","")
        return int(bin_arg,2)
    elif(re.match("^[0-9]+$",arg)):
        return int(arg,10)
    elif(re.match("^[a-zA-Z]{1,1}$",arg)):
        return ord(arg)
    else:
        return -1

# Clear functions for dictionaries

def clearSlotMemDict():
    global slot_mem_dict

    slot_mem_dict.clear()
    slot_mem_dict[0] = ["Alias", "Description", "Value", ""]
    slot_mem_dict[1] = [ "",  "Slot","-","-"]
    slot_mem_dict[2] = [ "[LOG]", "Memory (IPP/OPA)","-",""]


def clearStoreCycleDict():
    global store_cycle_dict

    store_cycle_dict.clear()
    store_cycle_dict[0] = ["1","Bar: Seg 2/1/0","3","-"]
    store_cycle_dict[1] = ["2","Transaction: CPLD CPL","2","-"]
    store_cycle_dict[2] = ["3","Transaction: w64 w32 r64 r32","4","-"]
    store_cycle_dict[4] = ["4","Store Filter Enable 1/0, on/off","1","-"]

def clearCaptureTrigDict():
    global capture_trig_dict
    capture_trig_dict.clear()


    capture_trig_dict[0] = ["10","Bar: Seg 2/1/0 (IPP ignores on CPL CPLD)",3,"-","-"]
    capture_trig_dict[1] = ["11","Format (bit[1] = w/data, bit[0] = 64)",2,"-","-"]
    capture_trig_dict[2] = ["12","Type (b00000 = MRx, b01010 = CPL)",5,"-","-"]
    capture_trig_dict[3] = ["13","TC (should be b000)",3,"-","-"]
    capture_trig_dict[4] = ["14","TD (should be b0)",1,"-","-"]
    capture_trig_dict[5] = ["15","EP (Poisoned data)",1,"-","-"]
    capture_trig_dict[6] = ["16","Attribute (should be b00)",2,"-","-"]
    capture_trig_dict[7] = ["17","Length (in 32-bit words)",10,"-","-"]
    if (not __selectedCpid):
        capture_trig_dict[8] = ["18","DW0 {Fmt,type,tc,td,ep,attb,len}", "-","-","-"]

def clearTriggerCtrlDict():
    global trigger_ctrl_dict
    trigger_ctrl_dict.clear()

    trigger_ctrl_dict[0] = ["Alias", "Description", "Value", ""]
    trigger_ctrl_dict[1] = ["[HDR]", "#of headers to capture after a trigger(0-255)", '255']
    trigger_ctrl_dict[2] = ["[GLB]", "Global Trig", '0x0']
    trigger_ctrl_dict[3] = ["[SRC]", "Source of Trig (Glb/Lcl)", 'Local' ]
    trigger_ctrl_dict[4] = ["[ARM]", "Set Arm on(1) or off(0)", '1' ]

def clearMemLocationDict():
    global mem_location_dict

    mem_location_dict.clear()

    #mem_location_dict["0"] = ["","Current storage location","-"]
    mem_location_dict["0"] = ["[WADR]", "Current log memory write address","-"]
    mem_location_dict["1"] = ["[RADR]", "Current log memory read address","-"]

def clearW6432PcktsDict():
    global wr_64_32_pckts_dict
    wr_64_32_pckts_dict.clear()

    wr_64_32_pckts_dict[0] = ["20","Requester ID",str(16),"-","-"]
    wr_64_32_pckts_dict[1] = ["21","Tag",str(8),"-","-"]
    wr_64_32_pckts_dict[2] = ["22","Last double word byte enas",str(4),"-","-"]
    wr_64_32_pckts_dict[3] = ["23","First double word byte enas",str(4),"-","-"]
    wr_64_32_pckts_dict[4] = ["24","Address [31:0], 2 LSBs always zero",str(32),"-","-"]
    wr_64_32_pckts_dict[5] = ["25","Address [63:32]",str(32),"-","-"]
    if (not __selectedCpid):
        wr_64_32_pckts_dict[6] = ["26","DW1 MRx {ReqID, Tag, LastBE, FirstBE}","-","-","-"]

def clearCplPcktsDict():
    global cpld_cpl_pckts_dict
    cpld_cpl_pckts_dict.clear()

    cpld_cpl_pckts_dict[0] = ["30","Completer ID",str(16),"-","-"]
    cpld_cpl_pckts_dict[1] = ["31","Completion status",str(3),"-","-"]
    cpld_cpl_pckts_dict[2] = ["32","BCM",str(1),"-","-"]
    cpld_cpl_pckts_dict[3] = ["33","Byte count",str(12),"-","-"]
    cpld_cpl_pckts_dict[4] = ["34","Requester ID",str(16),"-","-"]
    cpld_cpl_pckts_dict[5] = ["35","Tag",str(8),"-","-"]
    cpld_cpl_pckts_dict[6] = ["36","Address (2 LSBs always zero)",str(7),"-","-"]
    if (not __selectedCpid):
        cpld_cpl_pckts_dict[7] = ["37","DW1 CPL {CpltrID, CPLStat,BCM,Byt_Cnt}","-","-","-"]
        cpld_cpl_pckts_dict[8] = ["38","DW2 CPL {ReqID,Tag,Adr}","-","-","-"]

def clearMemLogDict():
    global rf_mem_log_dict
    global fd_mem_log_dict

    rf_mem_log_dict.clear()
    fd_mem_log_dict.clear()

    for row in range(0, MEM_SIZE):
        if (__selectedCpid):
            rf_mem_log_dict[row] = [str(row),"-","-","-","-","-","-","-","-","-"]
            fd_mem_log_dict[row] = [str(row),"-","-","-","-","-","-","-","-","-"]
        else:
            rf_mem_log_dict[row] = [str(row),"-","-","-","-","-","-","-","-","-","-","-"]
            fd_mem_log_dict[row] = [str(row),"-","-","-","-","-","-","-","-","-","-","-","-","-"]

def clearAll():
    clearSlotMemDict()
    clearStoreCycleDict()
    clearCaptureTrigDict()
    clearTriggerCtrlDict()
    clearMemLocationDict()
    clearW6432PcktsDict()
    clearCplPcktsDict()
    clearMemLogDict()

#--- End of Dictionaries---

# This field contains field numbers,field lenght, registers(cmp,mask) address, mask, offset and WE
# It's consist of three blocks, each block needs diferent handling
field_dict = dict()
# This function initializes field_dict for IPP and OPA modes
def initFieldsDict():
    field_dict.clear()

    # WRARNING: I commented only one element in each block,
    # you can apply them to other elements from same block

    #-------------------Block 1------------------
    # There is no ena coulumn for these fields
    field_dict[1] = [
            3,#Field Size
            getRegName("_LOG_FILT"),#Value coulumn register - Use it in writeFld
            getRegName("_LOG_FILT_BAR"),#Value coulumn mask - Use it in writeFld
            getRegName("_LOG_FILT_BAR_OFFSET"),#Value coulumn offset - Use it in writeFld
            getRegName("_LOG_FILT_BAR_WE")]#Value coulumn write enable mask - Use it in writeFld

    if (not (__selectedCpid)):
        field_dict[2] = [
                    2,
                getRegName("_LOG_FILT"),
                getRegName("_LOG_FILT_CPLD_EN") | getRegName("_LOG_FILT_CPL_EN"),
                getRegName("_LOG_FILT_CPL_EN_OFFSET"),
                getRegName("_LOG_FILT_TYPE_EN_WE")]

    if (__selectedCpid):
        field_dict[3] = [
                    2,
                getRegName("_LOG_FILT"),
                getRegName("_LOG_FILT_MW32_EN") | getRegName("_LOG_FILT_MR32_EN"),
                getRegName("_LOG_FILT_MR32_EN_OFFSET"),
                getRegName("_LOG_FILT_TYPE_EN_WE")]
    else:
        field_dict[3] = [
                    4,
                getRegName("_LOG_FILT"),
                getRegName("_LOG_FILT_MW64_EN") | getRegName("_LOG_FILT_MW32_EN") | getRegName("_LOG_FILT_MR64_EN") | getRegName("_LOG_FILT_MR32_EN"),
                getRegName("_LOG_FILT_MR32_EN_OFFSET"),
                getRegName("_LOG_FILT_TYPE_EN_WE")]
        

    filt_en     = "_LOG_FILT_EN"
    filt_en_off = "_LOG_FILT_EN_OFFSET"
    filt_en_we  = "_LOG_FILT_EN_WE"

    if(ML == "OPA" or ML == "POA"):
        filt_en     = "_LOG_FILT_CAP_EN"
        filt_en_off = "_LOG_FILT_CAP_EN_OFFSET"
        filt_en_we  = "_LOG_FILT_CAP_EN_WE"

    field_dict[4] = [
            1,
            getRegName("_LOG_FILT"),
            getRegName(filt_en),
            getRegName(filt_en_off),
            getRegName(filt_en_we)]

    #-------------------block 2------------------

    bar_msk = "_LOG_CSR_BAR_MSK"
    bar_off = "_LOG_CSR_BAR_MSK_OFFSET"
    bar_we  = "_LOG_CSR_BAR_MSK_WE"

    if(ML == "OPA" or ML == "POA"):
        bar_msk = "_LOG_CSR_BAR_MASK"
        bar_off = "_LOG_CSR_BAR_MASK_OFFSET"
        bar_we  = "_LOG_CSR_BAR_MSK_WE"

    field_dict[10] = [
            3, #Field Size
            getRegName("_LOG_CSR"),#Value coulumn register - Use it in writeFld
            getRegName("_LOG_CSR_BAR_CMP"),#Value coulumn mask - Use it in writeFld
            getRegName("_LOG_CSR_BAR_CMP_OFFSET"),#Value coulumn offset - Use it in writeFld
            getRegName("_LOG_CSR_BAR_CMP_WE"),#Value coulumn write enable mask - Use it in writeFld
            getRegName(bar_msk),#Ena coulumn mask - Use it in writeEn
            getRegName(bar_off),#Ena coulumn offset - Use it in writeEn
            getRegName(bar_we)]#Ena coulumn write enable mask - Use it in writeEn

    #-------------------Block 3------------------

    if (__selectedCpid):
        if (ML == "POA"):
            field_dict[17] = [
                    8,                       # Field Size
                    getRegName("_LOG_CMP0"), # Value coulumn register - Use it in writeFld
                    getRegName("_LOG_MSK0"), # Ena coulumn register - Use it in writeEn
                    0x000000ff,              # Mask
                    0,                       # Offset
                    0]                       # Write Enable Mask
            field_dict[21] = [
                    4,
                    getRegName("_LOG_CMP0"),
                    getRegName("_LOG_MSK0"),
                    0x00003c00,
                    10,
                    0]
            field_dict[24] = [
                    32,
                    getRegName("_LOG_CMP2"),
                    getRegName("_LOG_MSK2"),
                    0xfffffffc,
                    0,
                    0]
        else:
            field_dict[17] = [
                    8,
                    getRegName("_LOG_CMP0"),
                    getRegName("_LOG_MSK0"),
                    0xff000000,
                    24,
                    0]
            field_dict[24] = [
                    32,
                    getRegName("_LOG_CMP0"),
                    getRegName("_LOG_MSK0"),
                    0x00fffffc,
                    0,
                    0]
        
    else:
        field_dict[11] = [
                2, #Field Size
                getRegName("_LOG_CMP0"), #Value coulumn register - Use it in writeFld
                getRegName("_LOG_MSK0"), #Ena coulumn register - Use it in writeEn
                0x60000000, # Mask
                29, # Offset
                0] # Write Enable Mask
        field_dict[12] = [
                5,
                getRegName("_LOG_CMP0"),
                getRegName("_LOG_MSK0"),
                0x1F000000,
                24,
                0]
        field_dict[13] = [
                3,
                getRegName("_LOG_CMP0"),
                getRegName("_LOG_MSK0"),
                0x00700000,
                20,
                0]
        field_dict[14] = [
                1,
                getRegName("_LOG_CMP0"),
                getRegName("_LOG_MSK0"),
                0x00008000,
                15,
                0]
        field_dict[15] = [
                1,
                getRegName("_LOG_CMP0"),
                getRegName("_LOG_MSK0"),
                0x00004000,
                14,
                0]
        field_dict[16] = [
                2,
                getRegName("_LOG_CMP0"),
                getRegName("_LOG_MSK0"),
                0x00003000,
                12,
                0]

        field_dict[17] = [
                10,
                getRegName("_LOG_CMP0"),
                getRegName("_LOG_MSK0"),
                0x000003ff,
                0,
                0]

        #field_dict[17] = [
        #        9,
        #        getRegName("_LOG_CMP0"),
        #        getRegName("_LOG_MSK0"),
        #        0x7fc00000,
        #        22,
        #        0]

        field_dict[20] = [
                16,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0xffff0000,
                16,
                0]

        field_dict[21] = [
                8,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0x0000ff00,
                8,
                0]

        field_dict[22] = [
                4,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0x000000f0,
                4,
                0]

        field_dict[23] = [
                4,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0x0000000f,
                0,
                0]

        field_dict[24] = [
                32,
                getRegName("_LOG_CMP2"),
                getRegName("_LOG_MSK2"),
                0xfffffffc,
                0,
                0]

        field_dict[25] = [
                32,
                getRegName("_LOG_CMP3"),
                getRegName("_LOG_MSK3"),
                0xffffffff,
                0,
                0]


        field_dict[30] = [
                16,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0xffff0000,
                16,
                0]

        field_dict[31] = [
                3,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0x0000e000,
                13,
                0]

        field_dict[32] = [
                1,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0x00001000,
                12,
                0]

        field_dict[33] = [
                12,
                getRegName("_LOG_CMP1"),
                getRegName("_LOG_MSK1"),
                0x00000fff,
                0,
                0]

        field_dict[34] = [
                16,
                getRegName("_LOG_CMP2"),
                getRegName("_LOG_MSK2"),
                0xffff0000,
                16,
                0]

        field_dict[35] = [
                8,
                getRegName("_LOG_CMP2"),
                getRegName("_LOG_MSK2"),
                0x0000ff00,
                8,
                0]

        field_dict[36] = [
                7,
                getRegName("_LOG_CMP2"),
                getRegName("_LOG_MSK2"),
                0x0000007f,
                0,
                0]

        #field_dict[37] = [
        #        7,
        #        getRegName("_LOG_CMP2"),
        #        getRegName("_LOG_MSK2"),
        #        0xfe000000,
        #        25,
        #        0]

        #field_dict[38] = [
        #        32,
        #        getRegName("_LOG_CMP3"),
        #        getRegName("_LOG_MSK3"),
        #        0xffffffff,
        #        0,
        #        0]

# Seting slot recource and initializing Register Access Buffer
def init():
    global aBuf
    global instrRes
    global instrObj
    global s
    global isSlotSet
    global isMemSet
    global __selectedHwSlot
    global __selectedCpin
    global __selectedCpid
    global __selectedCpix
    global ML

    clearAll()

    if(not checkSlot()):
        return False

    s = THCTL.SEG0.CPIN
    __selectedCpin = 0
    __selectedCpid = 0
    __selectedCpix = 0
    try:
        instrRes = TesterBus.Resource("Slot"+str(__selectedHwSlot))
        instrObj = instrRes.getInstrument()

        if("Seg0" not in instrObj.listRegisterBuss()):
            printError("There is no Seg0 in Slot" + str(__selectedHwSlot))
            return False

        if ("CPIn" in instrObj.listModules() or "CPIq" in instrObj.listModules() or "VTMC" in instrObj.listModules()):
            __selectedCpin = 1
            s = THCTL.SEG0.CPIN    
        elif ("CPId" in instrObj.listModules()):
            __selectedCpid = 1
            s = PHX_DADAPTER.SEG0.CPID
        elif ("CPIx" in instrObj.listModules()):
            __selectedCpix = 1
            s = PHX_XADAPTER.SEG0.CPIX
        else:
            printError("No CPI detected in Slot")
            return False
        

        reg = TesterBus.Register()
        aBuf = reg.getAccessBuffer()
        aBuf.setRegisterBus(instrObj.getRegisterBus("Seg0"))
    except:
        #traceback.print_exc()
        printError("Error while initializing instrument")
        return False

    return True

#----------------End Variables Block--------------
#------------------- Utilities -------------------

# This function refresh all dictionaries content
def refresh():
    getCPiLogMem()
    if(not (isSlotSet and isMemSet)):
        return
    getStoreCycleFilter()
    getTriggerControl()
    getMemLocation()
    getCaptureTrgFld()
    getPckts()
    readMemRange()


# This function prints all dictionaries, it is used in console version
def dumpValues():
    printDict(slot_mem_dict)
    printDict(store_cycle_dict)
    printDict(trigger_ctrl_dict)
    printDict(mem_location_dict)
    printDict(capture_trig_dict)
    printDict(wr_64_32_pckts_dict)
    printDict(cpld_cpl_pckts_dict)
    printDict(rf_mem_log_dict)
    printDict(fd_mem_log_dict)

# This utility prints dictionary, it is used in console version
def printDict(dct):
    keys = dct.keys()
    keys.sort()
    for key in keys:
        print (dct[key])

def printError(errStr):
    globals()["lastError"] = errStr
    if not GUImode:
        print (errStr)

def getLastError():
    return globals()["lastError"]

def checkSlot():
    global isSlotSet
    if(not isSlotSet):
        printError("ERROR: Set the slot first")
        return False

    return True

def checkMem():
    global isMemSet
    if(not isMemSet):
        printError("ERROR: Set the memory location first")
        return False

    return True

def checkState():
    if(checkSlot() and checkMem()):
        return True

    return False

def pBHex(buf,id):
    var = CAP.phex(buf.retrieveRead(id))
    return var

def toHex(var):
    var_str = re.sub("[lL]","",hex(var))
    return var_str

def getRegName(nm):
    rname = ""
    try:
        rname = vars(s)[ML+nm]
    except:
        printError("No "+ML+nm+" field")

    return rname


# This utility return registers content
def readRegister(reg):
    global aBuf
    try:
        regVal = int(pBHex(aBuf,aBuf.postRead(reg)),16)
    except:
        printError(str(reg) + " :register not found")
        sys.exit(1)

    return regVal

# This utility return value from register using mask and offset
def readRegField(reg,mask,offset = 0):
    return (readRegister(reg) & mask) >> offset

# This utility calculates field from value using mask and offset
def calculateValue(value,mask,offset):
    return (value & mask) >> offset

# This utility writes value to register(reg) using mask, offset and write enable mask
# If there is no write enable mask, just pass zero instead
def writeRegWE(value,reg,fld_mask,offset,we_mask):
    global aBuf
    reg_data = readRegister(reg) & (~fld_mask)
    reg_data |= (value << offset) & fld_mask
    try:
        aBuf.write(reg,(reg_data | we_mask))
        aBuf.write(reg,(reg_data & (~we_mask)))
    except:
        printError('ERROR: ' + str(reg)+" :register not found")
        sys.exit(1)

#----------------End Utilities -------------------

#-------------------------------------------------
#
#                Get Functions
#
#-------------------------------------------------
def getCPiLogMem():

    clearSlotMemDict()
    global slot_mem_dict

    if(isSlotSet):
        SLOT_NAME = instrObj.getName()
        slot_mem_dict[1] = [
                "",
                "Slot",
                str(__selectedHwSlot),
                SLOT_NAME]
    if(isMemSet):
        if (__selectedCpid):
            slot_mem_dict[2] = [
                            "[LOG]",
                        "Memory (PTP/POA)",
                        ML,
                        ""]
        else:
            slot_mem_dict[2] = [
                            "[LOG]",
                        "Memory (IPP/OPA)",
                        ML,
                        ""]

    return slot_mem_dict



# Reading data for 'Stor Cycle Filter' table
def getStoreCycleFilter():

    clearStoreCycleDict()

    global store_cycle_dict

    if(checkState()):
        # Conatins BAR bits from LOG_FILT
        bar = 0
        # Contains CPLD and CPL bits from LOG_FILT
        tr0 = 0
        # Contains w64 w32 r62 r32 bits from LOG_FILT
        tr1 = 0

        stFilEn = 0

    if (__selectedCpid):
        # Creating mask for w32 r32
        tr1_mask = getRegName("_LOG_FILT_MW32_EN") | getRegName("_LOG_FILT_MR32_EN")

        tr1_off = getRegName("_LOG_FILT_MR32_EN_OFFSET")

        lf = readRegister(getRegName("_LOG_FILT"))

        tr1 = calculateValue(lf,tr1_mask,tr1_off)
        bar = calculateValue(lf,getRegName("_LOG_FILT_BAR"),getRegName("_LOG_FILT_BAR_OFFSET"))

        if(ML == "POA"):
            stFilEn = calculateValue(lf,getRegName("_LOG_FILT_CAP_EN"),getRegName("_LOG_FILT_CAP_EN_OFFSET"))
        elif(ML == "PTP"):
            stFilEn = calculateValue(lf,getRegName("_LOG_FILT_EN"),getRegName("_LOG_FILT_EN_OFFSET"))

        store_cycle_dict[0] = ["1","Bar: Seg 2/1/0","3",toHex(bar)]
        store_cycle_dict[1] = ["2","Transaction: CPLD CPL (N/A)","-", "-"]
        store_cycle_dict[2] = ["3","Transaction: w32 r32","2",toHex(tr1)]
        store_cycle_dict[4] = ["4","Store Filter Enable 1/0, on/off","1",toHex(stFilEn)]

    else:
        # Creating mask  for CPL and CPLD
        tr0_mask = getRegName("_LOG_FILT_CPLD_EN") | getRegName("_LOG_FILT_CPL_EN")
        # Creating mask for w64 w32 r64 r32
        tr1_mask = getRegName("_LOG_FILT_MW64_EN") | getRegName("_LOG_FILT_MW32_EN") | getRegName("_LOG_FILT_MR64_EN") | getRegName("_LOG_FILT_MR32_EN")

        tr0_off = getRegName("_LOG_FILT_CPL_EN_OFFSET")
        tr1_off = getRegName("_LOG_FILT_MR32_EN_OFFSET")

        lf = readRegister(getRegName("_LOG_FILT"))

        tr0 = calculateValue(lf,tr0_mask,tr0_off)
        tr1 = calculateValue(lf,tr1_mask,tr1_off)
        bar = calculateValue(lf,getRegName("_LOG_FILT_BAR"),getRegName("_LOG_FILT_BAR_OFFSET"))

        if(ML == "OPA"):
            stFilEn = calculateValue(lf,getRegName("_LOG_FILT_CAP_EN"),getRegName("_LOG_FILT_CAP_EN_OFFSET"))
        elif(ML == "IPP"):
            stFilEn = calculateValue(lf,getRegName("_LOG_FILT_EN"),getRegName("_LOG_FILT_EN_OFFSET"))

        store_cycle_dict[0] = ["1","Bar: Seg 2/1/0","3",toHex(bar)]
        store_cycle_dict[1] = ["2","Transaction: CPLD CPL","2",toHex(tr0)]
        store_cycle_dict[2] = ["3","Transaction: w64 w32 r64 r32","4",toHex(tr1)]
        store_cycle_dict[4] = ["4","Store Filter Enable 1/0, on/off","1",toHex(stFilEn)]

    return store_cycle_dict

# Reading data for 'Trigger Control' table
def getTriggerControl():

    clearTriggerCtrlDict()

    global trigger_ctrl_dict
    if(checkState()):
        # Capture size - number of headers (0-255)
        header = 0
        # Global Trigger Source for IPP OPA SEG1 SEG2
        # bit 1 - local, bit 0 - global
        glb_trg_src = 0
        # Source of Trig (Glb/Loc)
        # bit 0 - local trigger, bit 1 - global trigger
        trg_src = 0
        # Armed bit
        # bit 1 - On, bit 0 Off
        arm = 0

        # Contains header trg_src arm and glb_trg_src-IPP bits
        #trgCtrl0 = readRegister(s.IPP_LOG_CSR)
        # Contains glb_trg_src-OPA bit
        #trgCtrl1 = readRegister(s.OPA_LOG_CSR)
        # Contains glb_trg_src-SEG1
        #trgCtrl2 = readRegister(s.SLG_CSR_S1)
        # Contains glb_trg_src-SEG2
        #trgCtrl3 = readRegister(s.SLG_CSR_S2)

        glb_trg_src = readRegField(getRegName("_LOG_CSR"), getRegName("_LOG_CSR_GBL"), getRegName("_LOG_CSR_GBL_OFFSET"))

        trgCtrl0 = readRegister(getRegName("_LOG_CSR"))
        header  = calculateValue(trgCtrl0, getRegName("_LOG_CSR_SIZE"), getRegName("_LOG_CSR_SIZE_OFFSET"))
        trg_src = calculateValue(trgCtrl0, getRegName("_LOG_CSR_SEL"),  getRegName("_LOG_CSR_SEL_OFFSET"))
        arm     = calculateValue(trgCtrl0, getRegName("_LOG_CSR_EN"),   getRegName("_LOG_CSR_EN_OFFSET"))


        trigger_ctrl_dict[1][2] = str(header)
        #trigger_ctrl_dict[1] = [
        #        "[HDR]",
        #        "#of headers to capture after a trigger(0-255)",
        #        str(header)]
        trigger_ctrl_dict[2][2] = toHex(glb_trg_src)
        #trigger_ctrl_dict[2] = [
        #        "[GLB]",
        #        "Global Trig on(1) or off(0)",
        #        toHex(glb_trg_src)]
        if(trg_src == 0):
            trigger_ctrl_dict[3][2] = "Local"
            #trigger_ctrl_dict[3] = [
            #        "[SRC]",
            #        "Source of Trig (Glb/Lcl)",
            #        "Local"]
        elif(trg_src == 1):
            trigger_ctrl_dict[3][2] = "Global"
            #trigger_ctrl_dict[3] = [
            #        "[SRC]",
            #        "Source of Trig (Glb/Lcl)",
            #        "Global"]
        if(arm == 0):
            trigger_ctrl_dict[4][2] = "0"
            #trigger_ctrl_dict[4] = [
                    #"[ARM]",
                    #"Set Arm on(1) or off(0)",
                    #"off"]
        elif(arm == 1):
            trigger_ctrl_dict[4][2] = "1"
            #trigger_ctrl_dict[4] = [
            #        "[ARM]",
            #        "Set Arm on(1) or off(0)",
            #        "Arm"]

    return trigger_ctrl_dict

def isArmed():
    ret = False
    if(checkState()):
        trgCtrl0 = readRegister(getRegName("_LOG_CSR"))
        arm = calculateValue(trgCtrl0, getRegName("_LOG_CSR_EN"),   getRegName("_LOG_CSR_EN_OFFSET"))
        if(arm == 1):
            ret = True

    return ret

# ------------------------
def readWADR():
    return readRegField(getRegName("_LOG_PTR"),
                        getRegName("_LOG_PTR_WADR"),
                        getRegName("_LOG_PTR_WADR_OFFSET")) >> 1
# ------------------------
# Reading data for 'Log mem locations' table
def getMemLocation():

    clearMemLocationDict()

    global mem_location_dict
    global logMemDispStartPos

    if(checkState()):
        # Contains Write Address from LOG_PTR
        # Write Address lenght - 9 bits, but we use only 8
        # thats why we drop LSB

        memLoc = readWADR()
        mem_location_dict["0"] = ["[WADR]", "Current log memory write address",str(memLoc)]
        mem_location_dict["1"] = ["[RADR]", "Current log memory read address",str(logMemDispStartPos)]

    return mem_location_dict

def setLogMemWrAddr(addr):
    '''
        set log memory write address
    '''
    global mem_location_dict

    val = writeRegWE( addr << 1, getRegName("_LOG_PTR"),
                      getRegName("_LOG_PTR_WADR"),
                      getRegName("_LOG_PTR_WADR_OFFSET"),
                      getRegName("_LOG_PTR_WADR_WE") )
    if(checkState()):
        memLoc = readWADR()
        mem_location_dict["0"] = ["[WADR]", "Current log memory write address",str(memLoc)]
    return True

# Reading data for 'Capture Trigger field (all packets)' table
def getCaptureTrgFld():

    clearCaptureTrigDict()
    global capture_trig_dict
    
    if(not checkState()):
        return capture_trig_dict

    lg   = readRegister(getRegName("_LOG_CSR"))
    cmp0 = readRegister(getRegName("_LOG_CMP0"))
    # LOG_DW0 registry doesn't exist, I thinks it's misprint
    # dw0 = int(pBHex(aBuf,aBuf.postRead(LOG_DW0)),16)
    # I used LOG_MSK0 instead
    mask0 = readRegister(getRegName("_LOG_MSK0"))

    # Bar's 'Trig Val' is BAR_CMP field and 'Trig Ena' is BAR_MSK field from
    # LOG_CSR register, 3 bits
    bar_val = calculateValue(lg, getRegName("_LOG_CSR_BAR_CMP"), getRegName("_LOG_CSR_BAR_CMP_OFFSET"))

    # There is mismatch in THCTL.py and xml files
    # Using MASK instead of MSK
    # TODO : Remove if else statement when problem solves
    bar_msk = "_LOG_CSR_BAR_MSK"
    bar_off = "_LOG_CSR_BAR_MSK_OFFSET"

    if(ML == "OPA" or ML == "POA"):
        bar_msk = "_LOG_CSR_BAR_MASK"
        bar_off = "_LOG_CSR_BAR_MASK_OFFSET"

    bar_ena = calculateValue(lg, getRegName(bar_msk), getRegName(bar_off))


    
    if (__selectedCpid):

        if (ML == "POA"):
            # Length field (look in LOG_CMP0), 8 bits
            len_mask = 0x000000ff
            len_off  = 0
            len_val = calculateValue(cmp0,  len_mask, len_off)
            len_ena = calculateValue(mask0, len_mask, len_off)
        else:
            # Length field (look in LOG_CMP0), 8 bits
            len_mask = 0xff000000
            len_off  = 24
            len_val = calculateValue(cmp0,  len_mask, len_off)
            len_ena = calculateValue(mask0, len_mask, len_off)

        capture_trig_dict[0] = [
                "10",
                "Bar: Seg 2/1/0",
                3,
                toHex(bar_val),
                toHex(bar_ena)]
        capture_trig_dict[1] = [
                "11",
                "Format (bit[1] = N/A, bit[0] = N/A)",
                "-",
                "-",
                "-"]
        capture_trig_dict[2] = [
                "12",
                "Type (N/A)",
                "-",
                "-",
                "-"]
        capture_trig_dict[3] = [
                "13",
                "TC (N/A)",
                "-",
                "-",
                "-"]
        capture_trig_dict[4] = [
                "14",
                "TD (N/A)",
                "-",
                "-",
                "-"]
        capture_trig_dict[5] = [
                "15",
                "EP (N/A)",
                "-",
                "-",
                "-"]
        capture_trig_dict[6] = [
                "16",
                "Attribute (N/A)",
                "-",
                "-",
                "-"]
        capture_trig_dict[7] = [
                "17",
                "Length (in 32-bit words, PTP: always 1)",
                8,
                toHex(len_val),
                toHex(len_ena)]
    else:   # For CPIx and CPIn
        # Format field (look in LOG_CMP0), 2 bits
        frm_mask = 0x60000000
        frm_off  = 29
        frm_val  = calculateValue(cmp0,  frm_mask, frm_off)
        frm_ena  = calculateValue(mask0, frm_mask, frm_off)

        # Type field (look in LOG_CMP0), 5 bits
        type_mask = 0x1F000000
        type_off  = 24
        type_val  = calculateValue(cmp0,  type_mask, type_off)
        type_ena  = calculateValue(mask0, type_mask, type_off)

        # TC field (look in LOG_CMP0), 3 bits
        TC_mask = 0x00700000
        TC_off  = 20
        TC_val = calculateValue(cmp0,  TC_mask, TC_off)
        TC_ena = calculateValue(mask0, TC_mask, TC_off)

        # TD field (look in LOG_CMP0), 1 bit
        TD_mask = 0x00008000
        TD_off  = 15
        TD_val = calculateValue(cmp0,  TD_mask, TD_off)
        TD_ena = calculateValue(mask0, TD_mask, TD_off)

        # EP field (look in LOG_CMP0), 1 bit
        EP_mask = 0x00004000
        EP_off  = 14
        EP_val = calculateValue(cmp0,  EP_mask, EP_off)
        EP_ena = calculateValue(mask0, EP_mask, EP_off)

        # Attribute field (look in LOG_CMP0), 2 bits
        Attr_mask = 0x00003000
        Attr_off  = 12
        Attr_val = calculateValue(cmp0,  Attr_mask, Attr_off)
        Attr_ena = calculateValue(mask0, Attr_mask, Attr_off)

        ## Length field (look in LOG_CMP0), 9 bits
        #len_mask = 0x7fc00000
        #len_off  = 22
        #len_val = calculateValue(cmp0,  len_mask, len_off)
        #len_ena = calculateValue(mask0, len_mask, len_off)

        # Length field (look in LOG_CMP0), 10 bits
        len_mask = 0x000003ff
        len_off  = 0
        len_val = calculateValue(cmp0,  len_mask, len_off)
        len_ena = calculateValue(mask0, len_mask, len_off)

        capture_trig_dict[0] = [
                "10",
                "Bar: Seg 2/1/0 (IPP ignores on CPL CPLD)",
                3,
                toHex(bar_val),
                toHex(bar_ena)]
        capture_trig_dict[1] = [
                "11",
                "Format (bit[1] = w/data, bit[0] = 64)",
                2,
                toHex(frm_val),
                toHex(frm_ena)]
        capture_trig_dict[2] = [
                "12",
                "Type (b00000 = MRx, b01010 = CPL)",
                5,
                toHex(type_val),
                toHex(type_ena)]
        capture_trig_dict[3] = [
                "13",
                "TC (should be b000)",
                3,
                toHex(TC_val),
                toHex(TC_ena)]
        capture_trig_dict[4] = [
                "14",
                "TD (should be b0)",
                1,
                toHex(TD_val),
                toHex(TD_ena)]
        capture_trig_dict[5] = [
                "15",
                "EP (Poisoned data)",
                1,
                toHex(EP_val),
                toHex(EP_ena)]
        capture_trig_dict[6] = [
                "16",
                "Attribute (should be b00)",
                2,
                toHex(Attr_val),
                toHex(Attr_ena)]
        capture_trig_dict[7] = [
                "17",
                "Length (in 32-bit words)",
                10,
                toHex(len_val),
                toHex(len_ena)]
        
    return capture_trig_dict

# Reading data for 'For W64,W32,R64,R32 pckt Share with fields 20-28' and
# for 'CPLD/CPL pckt share with fields 10 - 15' tables
def getPckts():
    getW6432Pckts()
    getCPLDPckts()

def getW6432Pckts():

    global wr_64_32_pckts_dict
    clearW6432PcktsDict()

    if(not checkState()):
        return wr_64_32_pckts_dict

    cmp0 = readRegister(getRegName("_LOG_CMP0"))
    cmp1 = readRegister(getRegName("_LOG_CMP1"))
    cmp2 = readRegister(getRegName("_LOG_CMP2"))
    cmp3 = readRegister(getRegName("_LOG_CMP3"))

    mask0 = readRegister(getRegName("_LOG_MSK0"))
    mask1 = readRegister(getRegName("_LOG_MSK1"))
    mask2 = readRegister(getRegName("_LOG_MSK2"))
    mask3 = readRegister(getRegName("_LOG_MSK3"))

    if (__selectedCpid):

        if (ML == "POA"):
            # -------------------FOR W32,R32--------------------
            # Tag
            Tag_mask = 0x00003c00
            Tag_off  = 10
            Tag_val  = calculateValue(cmp0,  Tag_mask, Tag_off)
            Tag_ena  = calculateValue(mask0, Tag_mask, Tag_off)

            # Address [31:0], 2 LSB's always zero (switching them to zero via Addr_l_mask)
            Addr_l_mask = 0xfffffffc
            Addr_l_val  = calculateValue(cmp2,  Addr_l_mask, 0)
            Addr_l_ena  = calculateValue(mask2, Addr_l_mask, 0)
        else:
            # -------------------FOR W32,R32--------------------
            # Tag
            Tag_val  = 0
            Tag_ena  = 0

            # Address [31:0], 2 LSB's always zero (switching them to zero via Addr_l_mask)
            Addr_l_mask = 0x00fffffc
            Addr_l_val  = calculateValue(cmp0,  Addr_l_mask, 0)
            Addr_l_ena  = calculateValue(mask0, Addr_l_mask, 0)
            

        wr_64_32_pckts_dict[0] = [
                "20",
                "Requester ID (N/A)",
                "-",
                "-",
                "-"]

        if (ML == "POA"):
            wr_64_32_pckts_dict[1] = [
                    "21",
                    "Tag (POA MRr only)",
                    str(4),
                    toHex(Tag_val),
                    toHex(Tag_ena)]
        else:
            wr_64_32_pckts_dict[1] = [
                    "21",
                    "Tag (POA MRr only)",
                    "-",
                    "-",
                    "-"]
            

        wr_64_32_pckts_dict[2] = [
                "22",
                "Last double word byte enas (N/A)",
                "-",
                "-",
                "-"]

        wr_64_32_pckts_dict[3] = [
                "23",
                "First double word byte enas (N/A)",
                "-",
                "-",
                "-"]

        wr_64_32_pckts_dict[4] = [
                "24",
                "Address [31:0], 2 LSBs always zero",
                str(32),
                toHex(Addr_l_val),
                toHex(Addr_l_ena)]

        wr_64_32_pckts_dict[5] = [
                "25",
                "Address [63:32] (N/A)",
                "-",
                "-",
                "-"]
    else:   # For CPIx and CPIn
        # -------------------FOR W64,W32,R64,R32--------------------
        # Requester ID
        ReqId_mask = 0xffff0000
        ReqId_off  = 16
        ReqId_val  = calculateValue(cmp1,  ReqId_mask, ReqId_off)
        ReqId_ena  = calculateValue(mask1, ReqId_mask, ReqId_off)

        # Tag
        Tag_mask = 0x0000ff00
        Tag_off  = 8
        Tag_val  = calculateValue(cmp1,  Tag_mask, Tag_off)
        Tag_ena  = calculateValue(mask1, Tag_mask, Tag_off)

        # Last double word byte enas
        LDW_mask = 0x000000f0
        LDW_off  = 4
        LDW_val  = calculateValue(cmp1,  LDW_mask, LDW_off)
        LDW_ena  = calculateValue(mask1, LDW_mask, LDW_off)

        # First double word byte enas
        FDW_mask = 0x0000000f
        FDW_off  = 0
        FDW_val  = calculateValue(cmp1,  FDW_mask, FDW_off)
        FDW_ena  = calculateValue(mask1, FDW_mask, FDW_off)

        # Address [31:0], 2 LSB's always zero (switching them to zero via Addr_l_mask)
        Addr_l_mask = 0xfffffffc
        Addr_l_val  = calculateValue(cmp2,  Addr_l_mask, 0)
        Addr_l_ena  = calculateValue(mask2, Addr_l_mask, 0)

        # Address [63:32]
        Addr_h_val = cmp3
        Addr_h_ena = mask3

        wr_64_32_pckts_dict[0] = [
                "20",
                "Requester ID",
                str(16),
                toHex(ReqId_val),
                toHex(ReqId_ena)]

        wr_64_32_pckts_dict[1] = [
                "21",
                "Tag",
                str(8),
                toHex(Tag_val),
                toHex(Tag_ena)]

        wr_64_32_pckts_dict[2] = [
                "22",
                "Last double word byte enas",
                str(4),
                toHex(LDW_val),
                toHex(LDW_ena)]

        wr_64_32_pckts_dict[3] = [
                "23",
                "First double word byte enas",
                str(4),
                toHex(FDW_val),
                toHex(FDW_ena)]

        wr_64_32_pckts_dict[4] = [
                "24",
                "Address [31:0], 2 LSBs always zero",
                str(32),
                toHex(Addr_l_val),
                toHex(Addr_l_ena)]

        wr_64_32_pckts_dict[5] = [
                "25",
                "Address [63:32]",
                str(32),
                toHex(Addr_h_val),
                toHex(Addr_h_ena)]

    return wr_64_32_pckts_dict



def getCPLDPckts():

    global cpld_cpl_pckts_dict
    clearCplPcktsDict()

    if(not checkState()):
        return cpld_cpl_pckts_dict

    cmp1 = readRegister(getRegName("_LOG_CMP1"))
    cmp2 = readRegister(getRegName("_LOG_CMP2"))
    cmp3 = readRegister(getRegName("_LOG_CMP3"))

    mask1 = readRegister(getRegName("_LOG_MSK1"))
    mask2 = readRegister(getRegName("_LOG_MSK2"))
    mask3 = readRegister(getRegName("_LOG_MSK3"))

    if (__selectedCpid):
        
        # -------------------FOR CPLD/CPL --------------------------
        # Data
        Data_CPL_val = cmp3
        Data_CPL_ena = mask3

        cpld_cpl_pckts_dict[0] = [
                "30",
                "Completer ID (N/A)",
                "-",
                "-",
                "-"]

        cpld_cpl_pckts_dict[1] = [
                "31",
                "Completion status (N/A)",
                "-",
                "-",
                "-"]

        cpld_cpl_pckts_dict[2] = [
                "32",
                "BCM (N/A)",
                "-",
                "-",
                "-"]

        cpld_cpl_pckts_dict[3] = [
                "33",
                "Byte count (N/A)",
                "-",
                "-",
                "-"]

        cpld_cpl_pckts_dict[4] = [
                "34",
                "Requester ID (N/A)",
                "-",
                "-",
                "-"]

        cpld_cpl_pckts_dict[5] = [
                "35",
                "Tag (N/A)",
                "-",
                "-",
                "-"]

        #Address
        cpld_cpl_pckts_dict[6] = [
                "36",
                "Address (N/A)",
                "-",
                "-",
                "-"]
        
    else:
        # -------------------FOR CPLD/CPL --------------------------
        # Completer ID
        ComplID_mask = 0xffff0000
        ComplID_off  = 16
        ComplID_val  = calculateValue(cmp1,  ComplID_mask, ComplID_off)
        ComplID_ena  = calculateValue(mask1, ComplID_mask, ComplID_off)
        # Completeion Status
        ComplSt_mask = 0x0000e000
        ComplSt_off  = 13
        ComplSt_val  = calculateValue(cmp1,  ComplSt_mask, ComplSt_off)
        ComplSt_ena  = calculateValue(mask1, ComplSt_mask, ComplSt_off)
        # BCM
        BCM_mask = 0x00001000
        BCM_off  = 12
        BCM_val  = calculateValue(cmp1,  BCM_mask, BCM_off)
        BCM_ena  = calculateValue(mask1, BCM_mask, BCM_off)
        # Byte count
        ByteC_mask = 0x00000fff
        ByteC_off  = 0
        ByteC_val  = calculateValue(cmp1,  ByteC_mask, ByteC_off)
        ByteC_ena  = calculateValue(mask1, ByteC_mask, ByteC_off)
        # Requester ID
        ReqID_CPL_mask = 0xffff0000
        ReqID_CPL_off  = 16
        ReqID_CPL_val  = calculateValue(cmp2,  ReqID_CPL_mask, ReqID_CPL_off)
        ReqID_CPL_ena  = calculateValue(mask2,ReqID_CPL_mask , ReqID_CPL_off)
        # Tag
        Tag_CPL_mask = 0x0000ff00
        Tag_CPL_off  = 8
        Tag_CPL_val  = calculateValue(cmp2,  Tag_CPL_mask, Tag_CPL_off)
        Tag_CPL_ena  = calculateValue(mask2, Tag_CPL_mask, Tag_CPL_off)
        # Address
        Addr_CPL_mask = 0x0000007f
        Addr_CPL_off  = 0
        Addr_CPL_val  = calculateValue(cmp2,  Addr_CPL_mask, Addr_CPL_off)
        Addr_CPL_ena  = calculateValue(mask2, Addr_CPL_mask, Addr_CPL_off)
        # Data
        Data_CPL_val = cmp3
        Data_CPL_ena = mask3

        cpld_cpl_pckts_dict[0] = [
                "30",
                "Completer ID",
                str(16),
                toHex(ComplID_val),
                toHex(ComplID_ena)]

        cpld_cpl_pckts_dict[1] = [
                "31",
                "Completion status",
                str(3),
                toHex(ComplSt_val),
                toHex(ComplSt_ena)]

        cpld_cpl_pckts_dict[2] = [
                "32",
                "BCM",
                str(1),
                toHex(BCM_val),
                toHex(BCM_ena)]

        cpld_cpl_pckts_dict[3] = [
                "33",
                "Byte count",
                str(12),
                toHex(ByteC_val),
                toHex(ByteC_ena)]

        cpld_cpl_pckts_dict[4] = [
                "34",
                "Requester ID",
                str(16),
                toHex(ReqID_CPL_val),
                toHex(ReqID_CPL_ena)]

        cpld_cpl_pckts_dict[5] = [
                "35",
                "Tag",
                str(8),
                toHex(Tag_CPL_val),
                toHex(Tag_CPL_ena)]

        #cpld_cpl_pckts_dict[6] = [
        #        "36",
        #        "Not used - Disable when trig on CPLD/CPL",
        #        str(1),
        #        toHex(0),
        #        toHex(0)]

        #Address
        cpld_cpl_pckts_dict[6][3] = toHex(Addr_CPL_val)
        cpld_cpl_pckts_dict[6][4] = toHex(Addr_CPL_ena)

        #cpld_cpl_pckts_dict[7] = [
        #        "37",
        #        "Address",
        #        str(7),
        #        toHex(Addr_CPL_val),
        #        toHex(Addr_CPL_ena)]

        #cpld_cpl_pckts_dict[8] = [
        #        "38",
        #        "Data",
        #        str(32),
        #        toHex(Data_CPL_val),
        #        toHex(Data_CPL_ena)]

    return cpld_cpl_pckts_dict

def setLogMemDispStartPos(addr):
    global logMemDispStartPos

    logMemDispStartPos = addr
    mem_location_dict["1"][2] = str(logMemDispStartPos)

def readMemRange():

    clearMemLogDict()

    setLogMemDispStartPos(0)

    global rf_mem_log_dict
    global fd_mem_log_dict

    if(not checkState()):
        return False

    # Initializing RADR to start_addr
    writeRegWE(
            0,
            getRegName("_LOG_PTR"),
            getRegName("_LOG_PTR_RADR"),
            0,
            getRegName("_LOG_PTR_RADR_WE"))

    for row in range(0, MEM_SIZE):
        single_row = []
        if (__selectedCpid):
            for col in range(0,4): # Each PCI transaction stores 2 64-bit words into log ram.
                single_row.append(readRegister(getRegName("_LOG_RDAT")))
            parseCpidRow(single_row, row)
        else:
            for col in range(0,8): # Each PCI transaction stores 2 128-bit words into log ram.
                single_row.append(readRegister(getRegName("_LOG_RDAT")))

            parseRow(single_row, row)

                #rf_mem_log_dict[row] = parseRow(single_row, row)

    return True

# Parsing array of 4x32bit register values
#
# Note: cmpln = completion stamp indicator
#
# For a MWr/MRd transaction, the first dual DW entry contains:
#     [31:0]   - {TPD data[31:0]}
#     [63:32]  - {cmpln, rtc[19:0], TPD status[4:0], BAR[1:0], TPD data[35:32]}
#    
# The Second dual DW entry contains;
#     [31:0]   - {TPD data[31:0]}
#     [63:32]  - {cmpln, rtc[19:0], TPD status[4:0], BAR[1:0], TPD data[35:32]}
#

# For a PTP MWr transaction, the first  log entry's TPD data[35:0] is {4'h7, 8'h1, CPU memory address[23:2], 2'h0}
# For a PTP MWr transaction, the second log entry's TPD data[35:0] is {4'hB, write data [31:0]}
# For a PTP MRd transaction, the first  log entry's TPD data[35:0] is {4'h6, 8'h1, CPU memory address[23:2], 2'h0}
# For a PTP MRd transaction, the second log entry's TPD data[35:0] is {4'h0, 32'h0}
#
# For a POA MWr transaction, the first  log entry's TPD data[35:0] is {4'h7, 1'b0, Rsvd[22:0], Length[7:0]}
# For a POA MWr transaction, the second log entry's TPD data[35:0] is {4'h1, CPU memory address[31:0]}
# For a POA MRd transaction, the first  log entry's TPD data[35:0] is {4'h6, 1'b0, Rsvd[16:0], Tag[3:0], Rsvd[1:0], Length[7:0]}
# For a POA MRd transaction, the second log entry's TPD data[35:0] is {4'h9, CPU memory address[31:0]}
#
# TPD status = {ptp_log_trig_stat, ptp_log_enabled, 2'h0, sg0_err_stat[3:0]}
#
# On a completion stamp (the final log entry), the following 2 dual DW entries are logged.
#
# The first completion stamp dual DW entry contains:
#     [31:0]   - {24'h0, TPD status[7:0]}
#     [63:32]  - {cmpln, rtc[19:0], TPD status[4:0], 2'h0, 4'h0}
#
# The Second completion stamp dual DW entry contains;
#     [31:0]   - {32'h0}
#     [63:32]  - {32'h0}

def parseCpidRow(single_row, curr_addr):
    # Checking for competeion stamp
    cmpl_bit_mask = 0x80000000
    cmpl_bit_off  = 31
    cmpl_bit      = (single_row[1] & cmpl_bit_mask) >> cmpl_bit_off

    bar_mask = 0x30
    bar_off  = 4
    bar      = str(bin((single_row[1] & bar_mask) >> bar_off))

    RTC_mask = 0x7ffff800
    RTC_off  = 11
    RTC      = toHex((single_row[1] & RTC_mask) >> RTC_off)

    err_stat_mask = 0x7c0
    err_stat_off  = 6
    err_stat_rf   = err_stat_fd = toHex((single_row[1] & err_stat_mask) >> err_stat_off)

    if (ML == "PTP"):
        Addr     = toHex(single_row[0] & 0x00fffffc)
        Data     = toHex(single_row[2] & 0xffffffff)
        TAG      = "-"
        
        length_mask = 0xff000000
        length_off = 24
        Length = toHex((single_row[0] & length_mask) >> length_off)
    else:
        Addr     = toHex(single_row[1] & 0xffffffff)
        Data     = "-"

        TAG_mask = 0x00003c00
        TAG_off  = 10
        TAG      = toHex((single_row[1] & TAG_mask) >> TAG_off)
        
        length_mask = 0x000000ff
        length_off = 0
        Length = toHex((single_row[0] & length_mask) >> length_off)
    
    CMPLN = "-"
    DW0 = "-"
    DW1 = "-"
    DW2 = "-"
    DW3 = "-"
    trigd = "-"
    #log_en_stat = "-"


    # Completeion stamp occured
    # TODO: There is no information about complition stamp bit value
    # so I think that 1 is cmpl and 0 is tlp
    if(cmpl_bit == 1):
        CMPLN = "cmpl"

        trigd_mask = 0x80
        trigd_off  = 7
        trigd      = str((single_row[0] & trigd_mask) >> trigd_off)

        #log_en_stat_mask = 0x40
        #log_en_stat_off  = 6
        #log_en_stat      = str((single_row[0] & log_en_stat_mask) >> log_en_stat_off)

    # TLP occured
    else:
        DW0 = toHex(single_row[0])
        DW1 = toHex(single_row[1])
        DW2 = toHex(single_row[2])
        DW3 = toHex(single_row[3])


        length_bit_mask = 0x3ff
        #length_bit_off = 0
        Length = toHex(single_row[0] & length_bit_mask)

        tpd_cmd_mask = 0xf
        tpd_cmd_off  = 0

        #from DW1 bits [3:0]
        tpd_cmd1      = (single_row[1] & tpd_cmd_mask) >> tpd_cmd_off
        #from DW3 bits [3:0]
        tpd_cmd2      = (single_row[3] & tpd_cmd_mask) >> tpd_cmd_off

        CMPLN = "unknwn"

        if (ML == "PTP"):
            if tpd_cmd1 == 0x7:
                CMPLN = "MRw32"
            elif tpd_cmd1 == 0x7 and tpd_cmd2 == 0xB:
                CMPLN = "MRwD"
            elif tpd_cmd1 == 0x6:
                CMPLN = "MRr32"
            elif tpd_cmd1 == 0x6 and tpd_cmd2 == 0:
                CMPLN = "Null"
        else:
            if tpd_cmd1 == 0x7:
                CMPLN = "MRw32"
            elif tpd_cmd1 == 0x7 and tpd_cmd2 == 0x1:
                CMPLN = "MRwA"
            elif tpd_cmd1 == 0x6:
                CMPLN = "MRr32"
            elif tpd_cmd1 == 0x6 and tpd_cmd2 == 0x9:
                CMPLN = "MRrA"


    rf_mem_log_dict[curr_addr] = [str(curr_addr),CMPLN,bar,RTC,DW0,DW1,DW2,DW3,trigd,err_stat_rf]
    fd_mem_log_dict[curr_addr] = [str(curr_addr),CMPLN,bar,RTC,TAG,Addr,Data,Length,trigd,err_stat_fd]

# Parsing array of 8x32bit register values
#
# Note: cmpln = completion stamp indicator
#
# The first quad DW word contains:
#     [31:0]   - DW0
#     [63:32]  - DW1
#     [95:64]  - {0x000000, cmpln, RTC[10:8], BAR[2:0], Err}
#     [127:96] - 0x00000000
#
# The Second quad DW word contains;
#     [31:0]   - DW2
#     [63:32]  - DW3 or Null
#     [95:64]  - RTC[7:0]
#     [127:96] - 0x00000000
#
# On a completion stamp (the final log entry), the following 2 quad DW words are logged.
#
# The first completion stamp quad DW word contains:
#     [31:0]   - RTC[19:0] (full timer count)
#     [63:32]  - 0x0000000
#     [95:64]  - {0x000000, cmpln, RTC[10:8], BAR[2:0], Err}
#     [127:96] - 0x00000000
#
# The Second completion stamp quad DW word contains;
#     [31:0]   - {0x000000, triggered, log_enable_status, Err_status[5:0]}
#     [63:32]  - {status} - not defined
#     [95:64]  - RTC[7:0]
#     [127:96] - 0x00000000
#
def parseRow(single_row, curr_addr):
    # Checking for competeion stamp
    cmpl_bit_mask = 0x80
    cmpl_bit_off  = 7
    cmpl_bit      = (single_row[2] & cmpl_bit_mask) >> cmpl_bit_off

    bar_mask = 0xe
    bar_off  = 1
    bar      = str(bin((single_row[2] & bar_mask) >> bar_off))

    err_mask = 0x1
    err_off  = 0
    err      = (single_row[2] & err_mask) >> err_off

    CMPLN = "-"
    SRTC = "-"
    RTC = "-"
    DW0 = "-"
    DW1 = "-"
    DW2 = "-"
    DW3 = "-"
    trigd = "-"
    #log_en_stat = "-"
    err_stat_rf = "-"
    err_stat_fd = "-"

    UpperAddr = '-'
    Addr = "-"
    EP = '-'
    ByteEn = '-'
    TAG = '-'
    Length = '-'

    # Completeion stamp occured
    # TODO: There is no information about complition stamp bit value
    # so I think that 1 is cmpl and 0 is tlp
    if(cmpl_bit == 1):
        CMPLN = "cmpl"
        # rtc [19:11]
        srtc_mask = 0xff800
        srtc_off  = 11
        srtc      = toHex((single_row[0] & srtc_mask) >> srtc_off)

        RTC_mask = 0x7ff
        RTC_off  = 0
        RTC      = toHex((single_row[0] & RTC_mask) >> RTC_off)

        trigd_mask = 0x80
        trigd_off  = 7
        trigd      = str((single_row[4] & trigd_mask) >> trigd_off)

        #log_en_stat_mask = 0x40
        #log_en_stat_off  = 6
        #log_en_stat      = str((single_row[4] & log_en_stat_mask) >> log_en_stat_off)

        err_stat_mask = 0x3f
        err_stat_off  = 0
        err_stat_rf = err_stat_fd = toHex((single_row[4] & err_stat_mask) >> err_stat_off)
    # TLP occured
    else:
        DW0 = toHex(single_row[0])
        DW1 = toHex(single_row[1])
        DW2 = toHex(single_row[4])
        DW3 = toHex(single_row[5])

        ep_bit_mask = 0x4000
        ep_bit_off = 14
        ep_bit = (single_row[0] & ep_bit_mask) >> ep_bit_off
        EP = str(ep_bit)

        length_bit_mask = 0x3ff
        #length_bit_off = 0
        Length = toHex(single_row[0] & length_bit_mask)

        #from DW0 bits [30:24]
        tlp_bits_mask = 0x7f000000
        tlp_bits_off  = 24
        tlp_bits      = (single_row[0] & tlp_bits_mask) >> tlp_bits_off

        # FMT[1:0], TYPE[4:0]
        tlp_fmt_bits = (tlp_bits & 0x60) >> 5
        tlp_type_bits = tlp_bits & 0x1f

        CMPLN = "unknwn"

        if tlp_fmt_bits == 0x0:
            if tlp_type_bits == 0x0:
                CMPLN = "MRd32"
            elif tlp_type_bits == 0xa:
                CMPLN = "CPL"
        elif tlp_fmt_bits == 0x1 and tlp_type_bits == 0x0:
            CMPLN = "MRd64"
        elif tlp_fmt_bits == 0x2:
            if tlp_type_bits == 0x0:
                CMPLN = "MWr32"
            elif tlp_type_bits == 0xa:
                CMPLN = "CPLd"
        elif tlp_fmt_bits == 0x3:
            if tlp_type_bits == 0x0:
                CMPLN = "MWr64"
            elif tlp_type_bits >= 0x10 and tlp_type_bits <= 0x17:
                CMPLN = "MSGd"

        #CMPLN = "TLP"
        SRTC = "-"
        # Mask for RTC's bits [10;8]
        RTC_mask1 = 0x70
        RTC_off1  = 4
        RTC_back1 = 8
        RTC1 = (single_row[2] & RTC_mask1) >> RTC_off1
        # Mask for RTC's bits [7;0]
        RTC_mask2 = 0xff
        RTC_off2  = 0
        RTC_back2 = 0
        RTC2 = (single_row[7] & RTC_mask2) >> RTC_off2

        RTC = toHex((RTC1 << RTC_back1)|(RTC2 << RTC_back2))

        if(CMPLN == "MRd64" or CMPLN == "MWr64" or CMPLN == "MSGd"):
            UpperAddr = DW2

        if(CMPLN == "MRd32" or CMPLN == "MWr32"):
            Addr = toHex(single_row[4] & 0xffffffff)
        elif (CMPLN == "MRd64" or CMPLN == "MWr64" or CMPLN == "MSGd"):
            Addr = toHex(single_row[5] & 0xffffffff)
        elif (CMPLN == "CPL" or CMPLN == "CPLd"):
            Addr = toHex(single_row[4] & 0x7f)

        if(CMPLN == "MRd32" or CMPLN == "MWr32" or CMPLN == "MRd64" or CMPLN == "MWr64" or CMPLN == "MSGd"):
            ByteEn = toHex(single_row[1] & 0xff)
        elif (CMPLN == "CPL" or CMPLN == "CPLd"):
            ByteEn = toHex(single_row[1] & 0xfff)

        if (CMPLN == "CPL"):
            err_stat_fd = toHex((single_row[1] & 0xe000) >> 13)
        elif (CMPLN == "MSGd"):
            err_stat_fd = toHex((single_row[1] & 0x7000000) >> 24)

        TAG = toHex((single_row[1] & 0xff00) >> 8)

    rf_mem_log_dict[curr_addr] = [str(curr_addr),CMPLN,bar,err,SRTC,RTC,DW0,DW1,DW2,DW3,trigd,err_stat_rf]
    fd_mem_log_dict[curr_addr] = [str(curr_addr),CMPLN,bar,err,SRTC,RTC,TAG,
                                  EP,UpperAddr,Addr,Length,ByteEn,trigd,err_stat_fd]

# Backward scanning log memory to find "cmpl" row, this function
# called by setAddress when value = "cmpl"

# This function set read adress to current storage location and
# scans backward while "cmpl" occurs or while encicled
def scanBackward():
    global rf_mem_log_dict

    for row in range(0,MEM_SIZE):
        if (rf_mem_log_dict[row][1] == "cmpl"):
            setLogMemDispStartPos(row)
            return True

    printError("Not found capture done in log memory")

    return False

#-------------------------------------------------
#
#                End Get Functions
#
#-------------------------------------------------

#-------------------------------------------------
#
#                Set Functions
#
#-------------------------------------------------

# Set SLOT global variable to slot_num but first check is it
# exist, after that setSlot calls init() function
def setSlot(slot_num):
    global isSlotSet
    sn = "Slot"+str(slot_num)

    try:
        #print (TesterBus.Resource("AllSystemResources").listSlots())
        if(not sn in TesterBus.Resource("AllSystemResources").listSlots()):
            printError("ERROR: Slot does not exist!")
            return False
    except:
        printError("Error getting slot list")
        return False

    global __selectedHwSlot
    __selectedHwSlot = slot_num

    isSlotSet = True
    init()
    if (__selectedCpid):
        return setMem("PTP")
    else:
        return setMem("IPP")

# Set ML global variable to mem_arrr(IPP or OPA), after that
# calls initFieldsDict() and refresh() functions

def setMem(mem_addr):
    if(not checkSlot()):
        return False

    global ML
    global isMemSet
    ML = mem_addr
    isMemSet = True
    initFieldsDict()
    refresh()
    return True

# Set number of headers to capture
def setCaptureSize(headers_num):
    if(not checkState()):
        return False

    writeRegWE(int(headers_num),getRegName("_LOG_CSR"),getRegName("_LOG_CSR_SIZE"),getRegName("_LOG_CSR_SIZE_OFFSET"),getRegName("_LOG_CSR_SIZE_WE"))
    getCaptureSize()
    return True

def getCaptureSize():
    if(not checkState()):
        return False

    value = readRegField(getRegName("_LOG_CSR"), getRegName("_LOG_CSR_SIZE"), getRegName("_LOG_CSR_SIZE_OFFSET"))

    trigger_ctrl_dict[1][2]=value
    print (trigger_ctrl_dict[1])
    return value


# Set the source of global triger, it accepts 4 bit number in
# dec, hex or binary format or alpha format
# Actualy this function accept 4bit number, alpha format handled
# in parser block
def setGlb(glval):
    if(not checkState()):
        return False

    writeRegWE(glval, getRegName("_LOG_CSR"), getRegName("_LOG_CSR_GBL"), getRegName("_LOG_CSR_GBL_OFFSET"),getRegName("_LOG_CSR_TRIG_WE"))
    getTriggerControl()

    return True

# Determines whether to take the log memory trigger from it's own
# circuit, or whether to take it from the global trigger circuit
def setSource(src):
    if(not checkState()):
        return False

    writeRegWE(src,getRegName("_LOG_CSR"),getRegName("_LOG_CSR_SEL"),getRegName("_LOG_CSR_SEL_OFFSET"),getRegName("_LOG_CSR_TRIG_WE"))
    getTriggerControl()
    return True

# Armes the trigger circuit
def setArm(state):
    if(not checkState()):
        return False

    writeRegWE(state,getRegName("_LOG_CSR"),getRegName("_LOG_CSR_EN"),getRegName("_LOG_CSR_EN_OFFSET"),getRegName("_LOG_CSR_EN_WE"))
    getTriggerControl()
    return True

# Set field value using it's index
def setField(fld_num,fld_val):
    if(not checkState()):
        return False

    if (__selectedCpid):
        fields = [1,3,4,10,17,21,24]
        NA_fields = [2,11,12,13,14,15,16,20,22,23,25,30,31,32,33,34,35,36]
    else:
        fields = [1,2,3,4,10,11,12,13,14,15,16,17,20,21,22,23,24,25,30,31,32,33,34,35,36]
        NA_fields = []
        
    if(fld_num not in fields):
        if (__selectedCpid and (fld_num in NA_fields)):
            printError("field Not Applicable in CPID")
        else:
            printError("Wrong field")
        return False

    if(not writeFld(fld_num,fld_val)):
        return False

    #if ( fld_num in range(1,4) ):
    #    getStoreCycleFilter()
    #elif ( fld_num in range(10,18) ):
    #    getCaptureTrgFld()
    #elif ( fld_num in range(20,26) or fld_num in range(30,37) ):
    #    getPckts()

    return True

# This function used by setField to handle different field types
def writeFld(fld_num,fld_val):

    try:
        global field_dict

        if(fld_val > pow(2,(field_dict[fld_num])[0])):
                printError("ERROR: Value out of range")
                return False

        if( (fld_num in range(1,5)) or fld_num == 10):
            writeRegWE(
                    fld_val,
                    field_dict[fld_num][1],
                    field_dict[fld_num][2],
                    field_dict[fld_num][3],
                    field_dict[fld_num][4])
            return True
        else:
            writeRegWE(
                    fld_val,
                    field_dict[fld_num][1],
                    field_dict[fld_num][3],
                    field_dict[fld_num][4],
                    field_dict[fld_num][5])
            return True
        #if(fld_num in range(1,4)):
        #    writeRegWE(
        #            fld_val,
        #            field_dict[fld_num][1],
        #            field_dict[fld_num][2],
        #            field_dict[fld_num][3],
        #            field_dict[fld_num][4])
        #    return True
        #elif(fld_num == 10):
        #    writeRegWE(
        #            fld_val,
        #            field_dict[fld_num][1],
        #            field_dict[fld_num][2],
        #            field_dict[fld_num][3],
        #            field_dict[fld_num][4])
        #    return True
        #else:
        #    writeRegWE(
        #            fld_val,
        #            field_dict[fld_num][1],
        #            field_dict[fld_num][3],
        #            field_dict[fld_num][4],
        #            field_dict[fld_num][5])
        #    return True
    except:
        printError("Error while writing field value")

    return False

# Set field ena using it's index
def setEnable(fld_num,ena_val):

    if(not checkState()):
        return False

    global field_dict

    if (__selectedCpid):
        if (ML == "POA"):
            fields = [10,17,21,24]
        else:
            fields = [10,17,24]
    else:
        fields = [10,11,12,13,14,15,16,17,20,21,22,23,24,25,30,31,32,33,34,35,36]
    try:
        if(fld_num == "all"):
            if (__selectedCpid):
                if (ML == "POA"):
                    fields = [10,17,21,24]
                else:
                    fields = [10,17,24]
            else:
                fields = [10,11,12,13,14,15,16,17,20,21,22,23,24,25,34]
            if(ena_val == "on"):
                for f in fields:
                    if(not writeEn(f,pow(2,field_dict[f][0])-1)):
                        return False
                return True
            elif(ena_val == "off"):
                for f in fields:
                    if(not writeEn(f,0)):
                        return False
                return True
        elif(int(fld_num) in fields):
            if(ena_val == "on"):
                return writeEn(int(fld_num),pow(2,field_dict[int(fld_num)][0])-1)
            elif(ena_val == "off"):
                return writeEn(int(fld_num),0)
            else:
                return writeEn(int(fld_num), toInt(ena_val))
    except:
        printError("Error in setEnable function")
        pass

    return False

# This function used by setEnable to handle different field types
def writeEn(fld_num,fld_val):
    global field_dict

    try:
        if(fld_val >= pow(2,(field_dict[fld_num])[0])):
                printError("ERROR: Value out of range")
                return False

        if(fld_num == 10):
            writeRegWE(
                    fld_val,
                    field_dict[fld_num][1],
                    field_dict[fld_num][5],
                    field_dict[fld_num][6],
                    field_dict[fld_num][7])
            return True
        else:
            writeRegWE(
                    fld_val,
                    field_dict[fld_num][2],
                    field_dict[fld_num][3],
                    field_dict[fld_num][4],
                    field_dict[fld_num][5])
            return True
    except:
        printError("Error while writing enable value")

    #if ( fld_num in range(10,18) ):
    #    getCaptureTrgFld()
    #elif ( fld_num in range(20,26) or fld_num in range(30,37) ):
    #    getPckts()

    return False

# Set the address of log memory
# Accepts "last", "incr", "decr","cmpl" and integers in [0;255]
# Other values handled in parser block(["cur" = "current" = "last"],["cmp" = "cmpl"])
def setAddress(addr):

    if(not checkState()):
        return False

    global logMemDispStartPos

    if(addr == "last"):
        addr = (readWADR() - 1) % MEM_SIZE
    elif(addr == "incr"):
        addr = logMemDispStartPos + 16
    elif(addr == "decr"):
        addr = logMemDispStartPos - 16
    elif(addr == "cmpl"):
        return scanBackward()
    else:
        addr = int(addr)

    addr = addr % MEM_SIZE

    setLogMemDispStartPos(addr)

    return True
#-------------------------------------------------
#
#                End Set Functions
#
#-------------------------------------------------

# This function calls getStoreCycleFilter, getTriggerControl,
# getMemLocation, getCaptureTrgFld, getPckts and getMemContent
# function
# Use this function to refresh all data fields

#setSlot(20)
#init()
clearAll()
