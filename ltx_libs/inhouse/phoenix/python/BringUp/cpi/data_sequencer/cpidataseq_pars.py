#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

import cpidataseq, sys

GUImode = False

# This block contains global variables

titles = {
             1:'CPI Data Sequencer',
             2:'Memory location',
             3:'Status',
             4:'Control'
         }

pcondval_dict = {'EventFlag0': 0, 'Flag0': 0, 'EvFlag0': 0,
                 'EventFlag1': 1, 'Flag1': 1, 'EvFlag1': 1,
                 'EventFlag2': 2, 'Flag2': 2, 'EvFlag2': 2,
                 'EventFlag3': 3, 'Flag3': 3, 'EvFlag3': 3,
                 'Timer1':  4, 'Time1': 4,
                 'Timer2':  5, 'Time2': 5,
                 'Status0': 6, 'Stat0': 6,
                 'Status1': 7, 'Stat1': 7}
ldval_dict = {"Timer1": 1, '1': 1, "Timer2": 2, "2": 2, "Timeout": 3, "3": 3}
leval_dict = {'Never': 0, 'None':  0, 'never': 0, 'none': 0, 
              'f': 1, 'F': 1, 'False': 1, 
              't': 2, 'T': 2, 'True': 2, 'true': 2, 
                  'All': 3, 'Both': 3, 'Always': 3, 'all': 3, 'both': 3, 'always': 3}
ccondval_dict = {'EventFlag0': 0, 'Flag0': 0, 'EvFlag0': 0, 'eventflag0': 0, 'flag0': 0, 'evflag0': 0,
                 'EventFlag1': 1, 'Flag1': 1, 'EvFlag1': 1, 'eventflag1': 0, 'flag1': 0, 'evflag1': 0,
                 'EventFlag2': 2, 'Flag2': 2, 'EvFlag2': 2, 'eventflag2': 0, 'flag2': 0, 'evflag2': 0,
                 'EventFlag3': 3, 'Flag3': 3, 'EvFlag3': 3, 'eventflag3': 0, 'flag3': 0, 'evflag3': 0,
                 'Timer1':  4, 'Time1': 4, 'timer1': 4, 'time1': 4,
                 'Timer2':  5, 'Time2': 5, 'timer2': 5, 'time2': 5, 
                 'Status0': 6, 'Stat0': 6, 'status0': 6, 'stat0': 6,
                 'Status1': 7, 'Stat1': 7, 'status1': 7, 'stat1': 7,
                 'Always': 15, 'A': 15, 'always': 15, 'a': 15}

dataSeqScrn    = cpidataseq.dataSeqScrn
dataSeqMemScrn = cpidataseq.dataSeqMemScrn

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

    if (not cpidataseq.setSlot(slot_value)):
        printErrorMsg(cpidataseq.errMsg)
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
    if(arg < 0 or arg > 20 ):
        printErrorMsg("SLOT ERROR: Value out of range")
        return False

    return True
#-------------End-----------------------------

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

    arg_sub = re.sub(seg1_str,seg1_val,arg_in)
    arg_sub = re.sub(seg2_str,seg2_val,arg_sub)
    arg_sub = re.sub(seg3_str,seg3_val,arg_sub)
    arg_sub = re.sub(seg4_str,seg4_val,arg_sub)

    values = getValues(arg_sub)

    cpidataseq.setSegMemory(values[0])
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

    arg_sub = re.sub(seg1_str,seg1_val,arg_in)
    arg_sub = re.sub(seg2_str,seg2_val,arg_sub)
    arg_sub = re.sub(seg3_str,seg3_val,arg_sub)
    arg_sub = re.sub(seg4_str,seg4_val,arg_sub)

    values = getValues(arg_sub)

    if(len(values) > 1):
        printErrorMsg("SEG ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("SEG ERROR: Too few arguments")
        return False
    if((cpidataseq.__selectedCpix == 1) or (cpidataseq.__selectedCpid == 1)):
        if(values[0] > 1 or values[0] < 1):
            printErrorMsg("SEG ERROR: Value out of range")
            return False
    elif(cpidataseq.__selectedCpin == 1):
        if(values[0] > 2 or values[0] < 1):
            printErrorMsg("SEG ERROR: Value out of range")
            return False
    elif(cpidataseq.__selectedCpiq == 1):
        if(values[0] > 4 or values[0] < 1):
            printErrorMsg("SEG ERROR: Value out of range")
            return False
    elif(cpidataseq.__selectedVtmc == 1):
        if(values[0] > 2 or values[0] < 1):
            printErrorMsg("SEG ERROR: Value out of range")
            return False
    else:
        printErrorMsg("LOG ERROR: Unrecognized CPI type")
        return False

    return True

#-------------End-----------------------------

#-------------Enable Data Sequencer Functions-----------

ena_on_off = ["0","off","dis","1","on","enable"]  # note:  need "enable" instead of "ena" because of expansion that happens in parse()

def dma_en(arg_raw):
    if(not dma_en_val(arg_raw)):
        return False
    ena_ind = -1 #0 - Off, 1 - On
    values = getRawValues(arg_raw)
    
    ena_ind = ena_on_off.index(values[0])
    enaval = 0

    if (ena_ind > 2):
        enaval = 1
   
    cpidataseq.setDmaEn(enaval)
    return True

        
def dma_en_val(arg):    

    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("DMA ENABLE STATUS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("DMA ENABLE STATUS ERROR: Too few arguments")
        return False

    if(not (values[0] in ena_on_off)):
        printErrorMsg("DMA ENABLE STATUS ERROR: Wrong value")
        return False

    return True


def dsq_en(arg_raw):
    if(not dsq_en_val(arg_raw)):
        return False
    ena_ind = -1 #0 - Off, 1 - On
    values = getRawValues(arg_raw)
    
    ena_ind = ena_on_off.index(values[0])
    enaval = 0

    if (ena_ind > 2):
        enaval = 1
   
    cpidataseq.setDsqEn(enaval)
    return True

        
def dsq_en_val(arg):    

    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("DSQ ENABLE STATUS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("DSQ ENABLE STATUS ERROR: Too few arguments")
        return False

    if(not (values[0] in ena_on_off)):
        printErrorMsg("DSQ ENABLE STATUS ERROR: Wrong value")
        return False

    return True

bank_range = ["0","1","2","3","4","5","6","7"]

def bank(arg_raw):
    if(not bank_val(arg_raw)):
        return False
    bnk = 0 #default
    values = getRawValues(arg_raw)
    
    bnk = bank_range.index(values[0])

    cpidataseq.setBank(bnk)
    return True

        
def bank_val(arg):    

    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("BANK SELECT ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("BANK SELECT ERROR: Too few arguments")
        return False

    if(not (values[0] in bank_range)):
        printErrorMsg("BANK SELECT ERROR: Wrong value")
        return False

    return True

def disp(arg_raw):
    if(not disp_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    
    value_int = toInt(values[0])
    cpidataseq.setDisp(value_int)
    value_int = toInt(values[1])
    cpidataseq.setBlkSize(value_int)
    return True

        
def disp_val(arg):    

    values = getRawValues(arg)

    if(len(values) > 2):
        printErrorMsg("MEM DISPLAY SETTINGS ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        printErrorMsg("MEM DISPLAY SETTINGS ERROR: Too few arguments")
        return False

    value_int = toInt(values[1])

    if(not (value_int <= cpidataseq.BLK_SIZE_MAX and value_int >= 0)):
        printErrorMsg("BLK SIZE ERROR: Value out of range")
        return False

    return True


def base(arg_raw):
    if(not base_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)

    value_int = toInt(values[0])

    cpidataseq.setBase(value_int)
    return True

def base_val(arg):
    values = getRawValues(arg)
    if(len(values) > 1):
        printErrorMsg("BASE ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("BASE ADDRESS ERROR: Too few arguments")
        return False

    return True
    

def start(arg_raw):
    if(not start_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)

    value_int = toInt(values[0])

    cpidataseq.setStart(value_int)
    return True

def start_val(arg):
    values = getRawValues(arg)
    if(len(values) > 1):
        printErrorMsg("START ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("START ADDRESS ERROR: Too few arguments")
        return False

    return True
    
def flush(arg_raw):
    cpidataseq.setFlushMfifo()
    return True

def mfifocnt(arg_raw):
    if(not mfifocnt_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    
    value_int = toInt(values[0])

    cpidataseq.setMFifoCnt(value_int)
    return True

        
def mfifocnt_val(arg):    

    values = getRawValues(arg)

    if(len(values) > 1):
        printErrorMsg("MFIFO CNT ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("MFIFO CNT ERROR: Too few arguments")
        return False

    value_int = toInt(values[0])

    if(not (value_int <= 0xffffff and value_int >= 0)):
        printErrorMsg("MFIFO CNT ERROR: Value out of range")
        return False

    return True

    
#-------------------End----------------------------------

#----------------------End----------------------------------

#-------------Reset functions-------------------------------
def reset(arg_raw):
    cpidataseq.setRst()
    return True

def clearmfifo(arg_raw):
    cpidataseq.clearMfifo()
    return True

#------------------End--------------------------------------

#----------------Address Functions---------------------------
def imem_addr(arg_raw):
    if(not imem_addr_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    value_int = ""

    if (values[0] == "incr"):
        value_int = toInt(str( int(cpidataseq.dsMemDispAddr) + 16 ))
    elif (values[0] == "decr"):
        value_int = toInt(str( int(cpidataseq.dsMemDispAddr) - 16 ))
    else:
        value_int = toInt(values[0])

    cpidataseq.setAddr(value_int)
    return True

def imem_addr_val(arg):
    values = getRawValues(arg)
    if(len(values) > 1):
        printErrorMsg("IMEM ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("IMEM ADDRESS ERROR: Too few arguments")
        return False

    address_val = values[0]
    #address_int = 0

    if (address_val == "incr"):
        address_int = int(cpidataseq.dsMemDispAddr) + 16
    elif (address_val  == "decr"):   
        address_int = int(cpidataseq.dsMemDispAddr) - 16
    else:
        address_int = toInt(values[0])

    if(not (address_int < cpidataseq.MEM_SIZE and address_int >= 0)):
        printErrorMsg("IMEM ADDRESS ERROR: Value out of range")
        return False


    return True
    
def mfifo_addr(arg_raw):
    if(not mfifo_addr_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    value_int = ""

    if (values[0] == "incr"):
        value_int = toInt(str( int(cpidataseq.mfifoDispAddr) + 16 ))
    elif (values[0] == "decr"):
        value_int = toInt(str( int(cpidataseq.mfifoDispAddr) - 16 ))
    else:
        value_int = toInt(values[0])

    cpidataseq.setMaddr(value_int)
    return True

def mfifo_addr_val(arg):
    values = getRawValues(arg)
    if(len(values) > 1):
        printErrorMsg("MFIFO ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("MFIFO ADDRESS ERROR: Too few arguments")
        return False

    address_val = values[0]
    address_int = 0

    if (address_val == "incr"):
        address_int = int(cpidataseq.mfifoDispAddr) + 16
    elif (address_val  == "decr"):   
        address_int = int(cpidataseq.mfifoDispAddr) - 16
    else: 
        address_int = toInt(values[0])

    if(not (address_int < cpidataseq.MFIFO_SIZE/2.0 and address_int >= 0)):
        printErrorMsg("MFIFO ADDRESS ERROR: Value out of range")
        return False


    return True
    
#----------------------End-------------------------------------

#---------------------Opcode Functions-------------------------
def nop(arg_raw):
    cpidataseq.setNop()
    return True

def read(arg_raw):
    if(not read_val(arg_raw)):
         return False
    values = getRawValues(arg_raw)
    cpidataseq.setRead(values)
    return True

def read_val(arg):
    values = getRawValues(arg)
    if(len(values) > 1):
        printErrorMsg("READ32 ADDRESS ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("READ32 ADDRESS ERROR: Too few arguments")
        return False

    addrval = toInt(values[0])
    if(addrval > 0xffffff or addrval < 0):
        printErrorMsg("READ32 ADDRESS ERROR: Value out of range")
        return False
    
    return True

def write(arg_raw):
    if(not write_val(arg_raw)):
         return False
    values = getRawValues(arg_raw)
    cpidataseq.setWrite(values)
    return True

def write_val(arg):
    values = getRawValues(arg)
    if(len(values) > 2):
        printErrorMsg("WRITE ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        printErrorMsg("WRITE ERROR: Too few arguments")
        return False

    addrval = toInt(values[0])
    if(addrval > 0xffffff or addrval < 0):
        printErrorMsg("WRITE ADDRESS ERROR: Value out of range")
        return False
    
    return True


def rdstat(arg_raw):
    if(not rdstat_val(arg_raw)):
         return False
    values = getRawValues(arg_raw)
    cpidataseq.setRdStat(values)
    return True

def rdstat_val(arg):
    values= getRawValues(arg)
    
    if(len(values) > 3):
        printErrorMsg("READ_STAT ERROR: Too many arguments")
        return False
    elif(len(values) < 3):
        printErrorMsg("READ_STAT ERROR: Too few arguments")
        return False

    addrval = toInt(values[0])
    if(addrval > 0xffffff or addrval < 0):
        printErrorMsg("READ_STAT ADDRESS ERROR: Value out of range")
    return True    

def timer(arg_raw):
    if(not timer_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
            
    cpidataseq.setInitTimer(values)
    return True

def timer_val(arg):
    values = getRawValues(arg)
        
    if(len(values) > 2):
        printErrorMsg("TIMER ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        printErrorMsg("TIMER ERROR: Too few arguments")
        return False

    ldval = values[0]
    if(ldval not in ldval_dict):
        printErrorMsg("TIMER LD ERROR: Value out of range")
        return False

    delayval = toInt(values[1])
    if(delayval > 0xfffff or delayval < 0):
        printErrorMsg("TIMER DELAY ERROR: Value out of range")
        return False

    return True

def cjump(arg_raw):
    if(not cjump_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    
    cpidataseq.setCjump(values)
    return True

def cjump_val(arg):
    values = getRawValues(arg)
    
    if(len(values) > 3):
        printErrorMsg("CJUMP ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("CJUMP ERROR: Too few arguments")
        return False

    addrval = toInt(values[0])
    if(addrval > 0x3fffff or addrval < 0):
        printErrorMsg("CJUMP ADDRESS ERROR: Value out of range")
        return False

    leval = values[1]
    if(leval not in leval_dict):
        printErrorMsg("CJUMP LE ERROR: Value out of range")
        return False
    
    ccondval = values[2]
    if(ccondval not in ccondval_dict):
        printErrorMsg("CJUMP CONDITION ERROR: Value out of range")
        return False

    return True
        
def pause(arg_raw):
    if(not pause_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    
    cpidataseq.setPause(values)
    return True

def pause_val(arg):
    values = getRawValues(arg)
    
    if(len(values) > 1):
        printErrorMsg("PAUSE ERROR: Too many arguments")
        return False
    elif(len(values) < 1):
        printErrorMsg("PAUSE ERROR: Too few arguments")
        return False

    pcondval = values[0]
    if(pcondval not in pcondval_dict):
        printErrorMsg("CJUMP CONDITION ERROR: Value out of range")
        return False

    return True
        
def halt(arg_raw):
    cpidataseq.setHalt()
    return True

def debug(arg_raw):
    if(not debug_val(arg_raw)):
        return False
    values = getRawValues(arg_raw)
    
    cpidataseq.setDebug(values)
    return True

def debug_val(arg):
    values = getRawValues(arg)
    
    if(len(values) > 2):
        printErrorMsg("DEBUG ERROR: Too many arguments")
        return False
    elif(len(values) < 2):
        printErrorMsg("DEBUG ERROR: Too few arguments")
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
                   "dma_en"         :     "dma_en",
                   "dma"            :     "dma_en",
                   "dsq_en"         :     "dsq_en",
                   "dsq"            :     "dsq_en",
                   "bank"           :     "bank",
           "base"           :     "base",
           "base_offset"    :     "base",
           "start"          :     "start",
           "start_offset"   :     "start",
           "addr"           :     "imem_addr",
           "imem"           :     "imem_addr",
           "maddr"          :     "mfifo_addr",
           "mfifo"          :     "mfifo_addr",
                   "reset"          :     "reset",
                   "rst"            :     "reset",
                   "flush"          :     "flush",
                   "nop"            :     "nop",
           "read32"         :     "read",
           "rd32"           :     "read",
           "write32"        :     "write",
           "read_stat"      :     "rdstat",
           "rdstatus"       :     "rdstat",
           "inittimer"      :     "timer",
           "timer"          :     "timer",
           "cjump"          :     "cjump",
           "jump"           :     "cjump",
           "pause"          :     "pause",
           "halt"           :     "halt",
                   "debug"          :     "debug",
                   "dbg"            :     "debug",
                   "mcnt"           :     "mfifocnt",
                   "disp"           :     "disp",
                   "clearmfifo"     :     "clearmfifo",
                   "clr"            :     "clearmfifo",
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

