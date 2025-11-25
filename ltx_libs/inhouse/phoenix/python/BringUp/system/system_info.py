#!/usr/bin/python3
# -*- coding: iso-8859-1 -*-


# Import modules.
import sys, getopt, traceback, os, string, time
import re
from stat import *

PROGPATH = os.path.dirname(os.path.abspath(sys.argv[0]))
UTIL_PATH = os.path.abspath(PROGPATH + "/../utils")
sys.path.append(UTIL_PATH)
sys.path.append("~/BR/")
#import InstrSlot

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

# This trigger is intended for debugging script in offline mode.
# If it is False no connection with CAPserver is needed and
# in this case command input displays on the panel and there is
# no register access.
# If it is True the connection with CAPserver is established and
# instrument register read/write operation works through CAPserver


#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"

__processTHCTL = True

if __processTHCTL :
    try :
        import InstrGeneric
        import THCTL
        import PHX_DADAPTER
        import PHX_XADAPTER
        import SDU
    except :
        traceback.print_exc(file=open(__traceFile,"w"))
        print('CAP server is offline. Program terminated.')
        sys.exit(1)


from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.

# Private names.
__version = "1.0b"
__date = "$Date:$"
__line = 0

__isError = False
__isWarning = False

#--------------------Variables Block---------------
# Gui Mode Indicator
GUImode = False

global __selectedCpin
global __selectedCpid
global __selectedCpix
global errMsg
global thcs2, sdus1, ds1, xs1

allInfo = []
sysInfoScrn = []

if __processTHCTL :
    thcs2 = THCTL.SEG2.THC
    sdus1 = SDU.SEG1.SDU
    ds1   = PHX_DADAPTER.SEG1.CPID
    xs1   = PHX_XADAPTER.SEG1.CPIX



#################################################################
##### find all slots

# lists slot number and slot name for all slots,
# also lists fpga names and reads current board temperature

def listAllInfo() :

    global __selectedCpin
    global __selectedCpid
    global __selectedCpix
    global errMsg
    global thcs2, sdus1, ds1, xs1

    errMsg =''
    global allInfo

    global fpga_designrev


    allInfo = []
    instrInfo = []

    instrRsrc = TesterBus.Resource("AllSystemResources")
    __selectedCpin = 0
    __selectedCpid = 0
    __selectedCpix = 0
    slotLst = instrRsrc.listSlots()
    for slotName in slotLst:
        instrRsrc = TesterBus.Resource(slotName)
        instrObj = instrRsrc.getInstrument()
        busLst = instrObj.listRegisterBuss()
        reg = TesterBus.Register()
        fpga_designrev = [['-',0],['-',0],['-',0],['-',0],['-',0],['-',0],['-',0],['-',0],\
                    ['-',0],['-',0],['-',0]] ####,['-',0]]
        dcVal = 0
        frVal = 0

        if ("CPIn" in instrObj.listModules()):
            if (instrObj.getName() == "PHX_SDU"):
                CLK_DCSYNC = sdus1.CLK_DCSYNC
                if ("Seg1" in busLst):
                    reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
            else:
                if ("Seg2" in busLst):
                    reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
                CLK_DCSYNC = thcs2.TH_CLKDCSYNC
            __selectedCpin = 1

        elif ("CPId" in instrObj.listModules()):
            if ("Seg1" in busLst):
                reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
            CLK_DCSYNC = ds1.CLK_DCSYNC
            __selectedCpid = 1

        elif ("CPIx" in instrObj.listModules()):
            if ("Seg1" in busLst):
                reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
            CLK_DCSYNC = xs1.XCLKDCSYNC
            __selectedCpix = 1

        else :
            errMsg = 'CPI not found in Instrument'
            ret = False

        if (__selectedCpin ==1 or __selectedCpid ==1 or __selectedCpix ==1):

            modLst = instrObj.listModules()
            fpgaLst = []
            fpga_cnt = 0
            for modName in modLst:
                instrFPGA = instrObj.getModule(modName)
                fpgaLst = instrFPGA.listFpgas()
                if len(fpgaLst) != 0:
                    for fpga in fpgaLst :
                        modFPGA = instrFPGA.getFpga(fpga)
                        fpgaName = modFPGA.getName()
                        designrev = modFPGA.getDesignRev()
                        fpga_designrev[fpga_cnt] = [fpgaName,designrev]
                        fpga_cnt = fpga_cnt + 1

            dcVal = reg32Dat(reg.read(CLK_DCSYNC))
            if dcVal != 0 :
                frVal = 100000.0 / float(dcVal)
            else :
                frVal = 0

        for entry in instrObj.display().split("\n"):


            if(re.search("Slot\[",entry) and re.search("SN#",entry)):
                SN_list = entry.split(",")
                SN_split    = SN_list[2].split()

                try:
                    if (re.search("\?", SN_split[1])):
                        SN = '-'
                    else:
                        SN = SN_split[1]

                except:
                    SN = '-'


        allInfo.append([instrObj.getSlotId(), instrObj.getName(), SN, instrObj.getBoardTemperature(), instrObj.getBoardTemperature(1), dcVal, frVal, fpga_designrev])


        __selectedCpin = 0
        __selectedCpid = 0
        __selectedCpix = 0

#################################################################

#################################################################

# This is the definition of how the bits are displayed on the screen for the systemInfo memory

class TSTxt:
    SLTNUM          = '-'
    SLTNAME         = '-'
    SERIAL_No       = '-'
    HT              = '-'
    CT              = '-'
    DCSYNC_per      = '-'
    DCSYNC_freq     = '-'
    DEV_0           = '-'
    DEV_ID_0        = '-'
    DEV_1           = '-'
    DEV_ID_1        = '-'
    DEV_2           = '-'
    DEV_ID_2        = '-'
    DEV_3           = '-'
    DEV_ID_3        = '-'
    DEV_4           = '-'
    DEV_ID_4        = '-'
    DEV_5           = '-'
    DEV_ID_5        = '-'
    DEV_6           = '-'
    DEV_ID_6        = '-'
    DEV_7           = '-'
    DEV_ID_7        = '-'
    # SPR 155382
    DEV_8           = '-'
    DEV_ID_8        = '-'
    DEV_9           = '-'
    DEV_ID_9        = '-'
    DEV_10           = '-'
    DEV_ID_10        = '-'

    def debprn(self):
        print([self.SLTNUM, self.SLTNAME, self.SERIAL_No, self.HT, self.CT, self.DCSYNC_per, self.DCSYNC_freq, self.DEV_0, self.DEV_ID_0, self.DEV_1, self.DEV_ID_1, self.DEV_2, self.DEV_ID_2, self.DEV_3, self.DEV_ID_3, self.DEV_4, self.DEV_ID_4, self.DEV_5, self.DEV_ID_5, self.DEV_6, self.DEV_ID_6, self.DEV_7, self.DEV_ID_7, \
        # SPR 155382
        self.DEV_8, self.DEV_ID_8, self.DEV_9, self.DEV_ID_9, self.DEV_10, self.DEV_ID_10])

    def memlist(self):
        return  [self.SLTNUM, self.SLTNAME, self.SERIAL_No, self.HT, self.CT, self.DCSYNC_per, self.DCSYNC_freq, self.DEV_0, self.DEV_ID_0, self.DEV_1, self.DEV_ID_1, self.DEV_2, self.DEV_ID_2, self.DEV_3, self.DEV_ID_3, self.DEV_4, self.DEV_ID_4, self.DEV_5, self.DEV_ID_5, self.DEV_6, self.DEV_ID_6, self.DEV_7, self.DEV_ID_7, \
        # SPR 155382
        self.DEV_8, self.DEV_ID_8, self.DEV_9, self.DEV_ID_9, self.DEV_10, self.DEV_ID_10]


def readAllSlots():

    # reading all slots for information

    del sysInfoScrn[:] # clear list

    listAllInfo()

    for item in allInfo:
        fldTxt = TSTxt()

        fldTxt.SLTNUM  = item[0]
        fldTxt.SLTNAME = item[1]
        fldTxt.SERIAL_No = item[2]

        fldTxt.HT = item[3]
        fldTxt.CT = item[4]
        fldTxt.DCSYNC_per  = '%#d' %(item[5]*10)
        fldTxt.DCSYNC_freq = '%#f' %item[6]

        fldTxt.DEV_0 = item[7][0][0]
        fldTxt.DEV_ID_0 = '%#x' %(item[7][0][1])
        fldTxt.DEV_1 = item[7][1][0]
        fldTxt.DEV_ID_1 = '%#x' %(item[7][1][1])
        fldTxt.DEV_2 = item[7][2][0]
        fldTxt.DEV_ID_2 = '%#x' %(item[7][2][1])
        fldTxt.DEV_3 = item[7][3][0]
        fldTxt.DEV_ID_3 = '%#x' %(item[7][3][1])
        fldTxt.DEV_4 = item[7][4][0]
        fldTxt.DEV_ID_4 = '%#x' %(item[7][4][1])
        fldTxt.DEV_5 = item[7][5][0]
        fldTxt.DEV_ID_5 = '%#x' %(item[7][5][1])
        fldTxt.DEV_6 = item[7][6][0]
        fldTxt.DEV_ID_6 = '%#x' %(item[7][6][1])
        fldTxt.DEV_7 = item[7][7][0]
        fldTxt.DEV_ID_7 = '%#x' %(item[7][7][1])
        # SPR 155382
        fldTxt.DEV_8 = item[7][8][0]
        fldTxt.DEV_ID_8 = '%#x' %(item[7][8][1])
        fldTxt.DEV_9 = item[7][9][0]
        fldTxt.DEV_ID_9 = '%#x' %(item[7][9][1])
        fldTxt.DEV_10 = item[7][10][0]
        fldTxt.DEV_ID_10 = '%#x' %(item[7][10][1])


        sysInfoScrn.append(fldTxt)
        #for i in sysInfoScrn:
        #    i.debprn()


#-------------------------------------------------
#
#                Set Functions
#
#-------------------------------------------------

def setDCSYNC(valueType, slotId, value):

    retVal =  True

    if( slotId == 20 ):
        __selectedHwSlot = 30

    elif( slotId == 52 ):
        __selectedHwSlot = 62

    else:
        __selectedHwSlot = slotId

    slotName = "Slot"+str(__selectedHwSlot)

    try:
        if(not slotName in TesterBus.Resource("AllSystemResources").listSlots()):
            printError("ERROR: Slot does not exist!")
            return False
    except:
        printError("Error getting slot list")
        return False

    instrRsrc = TesterBus.Resource(slotName)
    instrObj = instrRsrc.getInstrument()
    busLst = instrObj.listRegisterBuss()
    reg = TesterBus.Register()

    if ("CPIn" in instrObj.listModules()):
        if (instrObj.getName() == "PHX_SDU"):
            CLK_DCSYNC = sdus1.CLK_DCSYNC
            if ("Seg1" in busLst):
                reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        # else it must be THCTL
        else:
            if ("Seg2" in busLst):
                reg.setRegisterBus(instrObj.getRegisterBus("Seg2"))
            CLK_DCSYNC = thcs2.TH_CLKDCSYNC

    elif ("CPId" in instrObj.listModules()):
        if ("Seg1" in busLst):
            reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        CLK_DCSYNC = ds1.CLK_DCSYNC

    elif ("CPIx" in instrObj.listModules()):
        if ("Seg1" in busLst):
            reg.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        CLK_DCSYNC = xs1.XCLKDCSYNC

    else :
        errMsg = 'CPI not found in Instrument'
        retVal = False

    if (valueType == "period"):
        regBits = value // 10
        reg.write(CLK_DCSYNC, regBits)
    else:
        regBits = 100000 // value
        reg.write(CLK_DCSYNC, regBits)

    # Update the sysInfoScrn DCSYNC values for the changed slot
    for i in sysInfoScrn:
        if (i.SLTNUM == __selectedHwSlot):
            val = reg32Dat(reg.read(CLK_DCSYNC)) & 0xffff

            i.DCSYNC_per = '%#d'%(val*10)
            if val != 0:
                val = 100000.0 / float(val)
            else:
                val = 0
            i.DCSYNC_freq = '%#f' %val


    return retVal
#-------------------------------------------------
#
#                End Set Functions
#
#-------------------------------------------------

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

def printError(errStr):
    globals()["lastError"] = errStr
    if not GUImode:
        print(errStr)

def getLastError():
    return globals()["lastError"]

def reg32Dat(dat) :

    retDat = dat

    if retDat < 0 :
        retDat = 0xffffffff + retDat + 1

    return retDat
