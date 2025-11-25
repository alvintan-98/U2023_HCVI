#!/usr/bin/python3

# Import modules.


import sys, getopt, traceback, os, string, time
from stat import *


#sys.path.append('/vobs/idrivers/XDB/Phoenix/derived/python')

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
__processTHCTL = True

#__traceFile = "PythonStackCallLog.txt"
__traceFile = "/dev/null"
__logFile = "BringUpLog.txt"


# To control are we running from GUI
GUImode = True

try :
    import InstrGeneric
except :
    __processTHCTL = False
    traceback.print_exc(file=open(__traceFile,"w"))
    print('CAP server is offline. SPIn Status works in presentation mode.')

if __processTHCTL :
    #import InstrGeneric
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

__selectedHwSlot = 30

######################################################
# Interface for GUI

selectedInstrumentInfo = "       CPIn Slot Number, Board:"

# descriptions for GUI output
VIdesc = {
    #    Alias  Field name      Measurement unit
    1:  '       FPGA Rev (Seg 0 CPIn, Seg 1,2: downstream)', \
    2:  '[JTAG] JTag Speed (MHz)', \
    3:  '[SPI]  SPI Master I/F Speed (MHz)', \
    4:  '[I2C]  I2C I/F speed (kHz)', \
    5:  '       Segment Clock source', \
    6:  '       Segment Clock speed (MHz)', \
    7:  '       Segment Enable State', \
    8:  '       OPA Seg Length/Arb/Cmd', \
    9:  '       IPP PCIe: Byte Ena/Trans Type/Poison/Length/Frame/IF', \
    10: '       Seg DMA/Status Poller/Data Seq' }


# For GUI we need to know which from VIdesc belong to category of Error messages
VIerr = [8, 9, 10]



# command dictionary
# VIcommand value is a key in VIvalue
VIcommand = { 'FPGA':1, 'JTAG':2, 'SPI':3, 'I2C':4, 'CL_SOURCE':5,  \
              'CL_SPEED':6, 'ENABLE':7, 'ERR_OPA':8,'ERR_IPP':9, 'ERR_SERIAL':10 }

refresh_all = 0
refresh_jtag = 1
refresh_spi = 2
refresh_i2c = 3


# VIcommand response values
# VIvalue key is a value in VIcommand
VIvalue = {
           1: ['-', '-', '-'], \
           2: ['-', '-', '-'], \
           3: ['-', '-', '-'], \
           4: ['-', '-', '-'], \
           5: ['-', '-', '-'], \
           6: ['-', '-', '-'], \
           7: ['-', '-', '-'], \
           8: ['-', '-', '-'], \
           9: ['-', '-', '-'], \
           10:['-', '-', '-'] }

__newValue = {
           1: [None, None, None], \
           2: [None, None, None], \
           3: [None, None, None], \
           4: [None, None, None], \
           5: [None, None, None], \
           6: [None, None, None], \
           7: [None, None, None], \
           8: [None, None, None], \
           9: [None, None, None], \
           10:[None, None, None] }

######################################################
# Interface for parser

def setSlot( slot ):
    if not GUImode:
        print("Set Slot to %d" % (slot))

    global __selectedHwSlot
    __selectedHwSlot = slot

    refresh()
    return True


def setJtag( value, segment1, segment2 ):
    if not GUImode:
        print("Set JTAG to %d MHz in Segment1=%d, Segment2=%d" % ( value, segment1, segment2 ))

    rowID = VIcommand['JTAG']
    if segment1:
        __newValue[rowID][1] = value
    if segment2:
        __newValue[rowID][2] = value

    refresh(refresh_jtag)
    return True

def setSpi( value ):
    if not GUImode:
        print("Set SPI to %d MHz" % ( value ))

    rowID = VIcommand['SPI']
    __newValue[rowID][1] = value

    refresh(refresh_spi)
    return True

def setI2c( value ):

    if not GUImode:
        print("Set I2C to %d kHz" % (value))

    rowID = VIcommand['I2C']
    __newValue[rowID][1] = value

    refresh(refresh_i2c)
    return True

def refresh(type = refresh_all):
    if not GUImode:
        print("Refresh")

    refreshAllData(type)

    consolePrint()

    return True

######################################################
# Interface implementation

def resetDisplayValues():
    global selectedInstrumentInfo
    selectedInstrumentInfo = "       CPIn Slot Number, Board: Slot %d" % ( __selectedHwSlot )
    for i in VIvalue:
        VIvalue[i] = ['-', '-', '-']

# Console mode display
def consolePrint():
    if not GUImode:
        print()
        print(selectedInstrumentInfo)
        for i in VIdesc:
            print(VIdesc[i])
            print(VIvalue[i])

        print()

def refreshAllData(type):

    if not __processTHCTL:
        return False

    thctl = TesterBus.Resource("AllSystemResources")

    if(type == refresh_all):
        resetDisplayValues()

    slotLst = thctl.listSlots()
    for slotName in slotLst:
        refreshSlot(slotName, type)


def refreshSlot(slotName, type):
    instrRsrc = TesterBus.Resource(slotName)
    instrObj = instrRsrc.getInstrument()
    currentSlot = instrObj.getSlotId()

    if not GUImode:
        print()
        print(slotName, instrObj.getName())

    if __selectedHwSlot != currentSlot:
        return

    global selectedInstrumentInfo
    selectedInstrumentInfo = "       CPIn Slot Number, Board: Slot %d %s" % ( __selectedHwSlot, instrObj.getName() )

    reg = TesterBus.Register()
    aBuf = reg.getAccessBuffer()
    busLst = instrObj.listRegisterBuss()

    if "Seg0" in busLst:
        if not GUImode:
            print()
            print("Refresh Segment0")
        seg = THCTL.SEG0.CPIN
        aBuf.setRegisterBus(instrObj.getRegisterBus("Seg0"))
        readSlotSeg0(seg, aBuf)

    if "Seg1" in busLst:
        if not GUImode:
            print()
            print("Refresh Segment1")
        seg = THCTL.SEG1.CPIN
        aBuf.setRegisterBus(instrObj.getRegisterBus("Seg1"))
        writeSlotSeg1(seg, aBuf)
        readSlotSeg1(seg, aBuf, type)


    if "Seg2" in busLst:
        if not GUImode:
            print()
            print("Refresh Segment2")
        seg = THCTL.SEG2.CPIN
        aBuf.setRegisterBus(instrObj.getRegisterBus("Seg2"))
        writeSlotSeg2(seg, aBuf)
        readSlotSeg2(seg, aBuf, type)


def readSlotSeg0(seg, aBuf):

    val_FPGA_REV = readRegisterValue(aBuf, seg.FPGA_REV)
    updateRowFPGA(val_FPGA_REV, seg, 0)

    val_SEG0_STATL = readRegisterValue(aBuf, seg.SEG0_STATL)
    updateRowERR_OPA(val_SEG0_STATL, seg, 0)
    updateRowERR_IPP(val_SEG0_STATL, seg, 0)



def readSlotSeg1(seg, aBuf, type):

    if type == refresh_all:
        val_FPGA_REV = readRegisterValue(aBuf, seg.FPGA_REV)
        updateRowFPGA(val_FPGA_REV, seg, 1)

        val_SBUS_STAT = readRegisterValue(aBuf, seg.SBUS_STAT)
        updateRowCL_SOURCE(val_SBUS_STAT, seg, 1)
        updateRowCL_SPEED(val_SBUS_STAT, seg, 1)

        val_SEG_STATL = readRegisterValue(aBuf, seg.SEG_STATL)
        updateRowENABLE(val_SEG_STATL, seg, 1)
        updateRowERR_SERIAL(val_SEG_STATL, seg, 1)

    if type == refresh_all or type == refresh_jtag:
        val_JTAG_CSR = readRegisterValue(aBuf, seg.JTAG_CSR)
        updateRowJTAG(val_JTAG_CSR, seg, 1)

    if type == refresh_all or type == refresh_spi:
        val_SPI_CSR = readRegisterValue(aBuf, seg.SPI_CSR)
        updateRowSPI(val_SPI_CSR, seg, 1)

    if type == refresh_all or type == refresh_i2c:
        val_I2C_CSR = readRegisterValue(aBuf, seg.I2C_CSR)
        updateRowI2C(val_I2C_CSR, seg, 1)


def readSlotSeg2(seg, aBuf, type):

    if type == refresh_all:
        val_FPGA_REV = readRegisterValue(aBuf, seg.FPGA_REV)
        updateRowFPGA(val_FPGA_REV, seg, 2)

        val_SBUS_STAT = readRegisterValue(aBuf, seg.SBUS_STAT)
        updateRowCL_SOURCE(val_SBUS_STAT, seg, 2)
        updateRowCL_SPEED(val_SBUS_STAT, seg, 2)

        val_SEG_STATL = readRegisterValue(aBuf, seg.SEG_STATL)
        updateRowENABLE(val_SEG_STATL, seg, 2)
        updateRowERR_SERIAL(val_SEG_STATL, seg, 2)

    if type == refresh_all or type == refresh_jtag:
        val_JTAG_CSR = readRegisterValue(aBuf, seg.JTAG_CSR)
        updateRowJTAG(val_JTAG_CSR, seg, 2)


def writeSlotSeg1(seg, aBuf):

    setValJTAG(seg, aBuf, 1)
    setValSPI(seg, aBuf, 1)
    setValI2C(seg, aBuf, 1)

def writeSlotSeg2(seg, aBuf):

    setValJTAG(seg, aBuf, 2)

######################################################
# Work with registers

def readRegisterValue(aBuf, reg):

    id = aBuf.postRead(reg)
    word = aBuf.retrieveRead(id)

    if not GUImode:
        print("Read reg", CAP.phex(reg), "val =", CAP.phex(word))

    return word

def writeRegisterValue(val, aBuf, reg, mask, offset, mask_we, offset_we ):

    # read register old state
    word = readRegisterValue(aBuf, reg)

    # set write mask
    word = setMaskedValue(word, 1, mask_we, offset_we)
    aBuf.write( reg, word )

    # write new value
    word = setMaskedValue(word, val, mask, offset)
    aBuf.write( reg, word )

    # drop write mask
    word = setMaskedValue(word, 0, mask_we, offset_we)
    aBuf.write( reg, word )

    if not GUImode:
        print("Write reg", CAP.phex(reg), "val =", CAP.phex(word))


def getMaskedValue(word, mask, offset):
    newval = (word & mask) >> offset
    return newval

def setMaskedValue(word, val, mask, offset):
    newval = (word & (~mask)) | (val << offset)
    return newval

######################################################
# Display specific row updates

def updateRowFPGA(val, seg, colID):
    rowID = VIcommand['FPGA']
    major = getMaskedValue(val, seg.FPGA_REV_MAJOR, seg.FPGA_REV_MAJOR_OFFSET)
    minor = getMaskedValue(val, seg.FPGA_REV_MINOR, seg.FPGA_REV_MINOR_OFFSET)
    rev   = getMaskedValue(val, seg.FPGA_REV_REV, seg.FPGA_REV_REV_OFFSET)
    VIvalue[rowID][colID] = "%d.%d.%d" % (major, minor, rev)

def updateRowJTAG(val, seg, colID):
    rowID = VIcommand['JTAG']
    val = getMaskedValue(val, seg.JTAG_CSR_SPEED, seg.JTAG_CSR_SPEED_OFFSET)

    speed = '-'
    if(val == 0):
        speed = '1'
    elif(val == 1):
        speed = '10'
    elif(val == 2):
        speed = '20'
    elif(val == 3):
        speed = '30'

    VIvalue[rowID][colID] = speed

def updateRowSPI(val, seg, colID):
    rowID = VIcommand['SPI']
    val = getMaskedValue(val, seg.SPI_CSR_SPEED, seg.SPI_CSR_SPEED_OFFSET)

    speed = '-'
    if(val == 0):
        speed = '10.42'
    elif(val == 1):
        speed = '20.83'
    elif(val == 2):
        speed = '31.25'
    elif(val == 3):
        speed = '62.5'

    VIvalue[rowID][colID] = speed

def updateRowI2C(val, seg, colID):
    rowID = VIcommand['I2C']
    val = getMaskedValue(val, seg.I2C_CSR_SPEED, seg.I2C_CSR_SPEED_OFFSET)

    speed = '-'
    if(val == 0):
        speed = '400'
    elif(val == 1):
        speed = '100'
    elif(val == 2):
        speed = '1000'
    elif(val == 3):
        speed = '1000'

    VIvalue[rowID][colID] = speed

def updateRowCL_SOURCE(val, seg, colID):
    rowID = VIcommand['CL_SOURCE']
    val = getMaskedValue(val, seg.SBUS_STAT_REF, seg.SBUS_STAT_REF_OFFSET)

    clk = '-'
    if(val == 0):
        clk = 'Clk100ref'
    elif(val == 1):
        clk = 'Clk50ref'

    VIvalue[rowID][colID] = clk

def updateRowCL_SPEED(val, seg, colID):
    rowID = VIcommand['CL_SPEED']
    val = getMaskedValue(val, seg.SBUS_STAT_RATE, seg.SBUS_STAT_RATE_OFFSET)

    speed = '-'
    if(val == 0):
        speed = '50'
    elif(val == 1):
        speed = '100'

    VIvalue[rowID][colID] = speed

def updateRowENABLE(val, seg, colID):
    rowID = VIcommand['ENABLE']
    val = getMaskedValue(val, seg.SEG_STATL_SGB_OFF, seg.SEG_STATL_SGB_OFF_OFFSET)

    ena = '-'
    if(val == 0):
        ena = 'On'
    elif(val == 1):
        ena = 'Off'

    VIvalue[rowID][colID] = ena

def updateRowERR_OPA(val, seg, colID):
    rowID = VIcommand['ERR_OPA']
    val = getMaskedValue(val, seg.SEG0_STATL_OPA_STAUS, seg.SEG0_STATL_OPA_STAUS_OFFSET)

    length = getMaskedValue(val, 0x4, 2)
    arb    = getMaskedValue(val, 0x2, 1)
    cmd    = getMaskedValue(val, 0x1, 0)

    VIvalue[rowID][colID] = "%d%d%d" % (length, arb, cmd)

def updateRowERR_IPP(val, seg, colID):
    rowID = VIcommand['ERR_IPP']
    val = getMaskedValue(val, seg.SEG0_STATL_IPP_STATUS, seg.SEG0_STATL_IPP_STATUS_OFFSET)

    ena    = getMaskedValue(val, 0x20, 5)
    trans  = getMaskedValue(val, 0x10, 4)
    poison = getMaskedValue(val, 0x8, 3)
    length = getMaskedValue(val, 0x4, 2)
    frame  = getMaskedValue(val, 0x2, 1)
    ife    = getMaskedValue(val, 0x1, 0)

    VIvalue[rowID][colID] = "%d%d%d%d%d%d" % (ena, trans, poison, length, frame, ife)

def updateRowERR_SERIAL(val, seg, colID):
    rowID = VIcommand['ERR_SERIAL']

    dma = getMaskedValue(val, seg.SEG_STATL_DMA_ERR, seg.SEG_STATL_DMA_ERR_OFFSET)
    pol = getMaskedValue(val, seg.SEG_STATL_STP_ERR, seg.SEG_STATL_STP_ERR_OFFSET)
    seq = getMaskedValue(val, seg.SEG_STATL_DSQ_ERR, seg.SEG_STATL_DSQ_ERR_OFFSET)

    VIvalue[rowID][colID] = "%d%d%d" % (dma, pol, seq)

######################################################
# Register specific value set

def setValJTAG(seg, aBuf, colID):

    rowID = VIcommand['JTAG']
    newVal = __newValue[rowID][colID]

    if newVal == None:
        return

    setVal = 0
    if(newVal < 10):
        setVal = 0
    elif(newVal < 20):
        setVal = 1
    elif(newVal < 30):
        setVal = 2
    elif(newVal <= 100):
        setVal = 3

    writeRegisterValue( setVal, aBuf, seg.JTAG_CSR, seg.JTAG_CSR_SPEED, seg.JTAG_CSR_SPEED_OFFSET, seg.JTAG_CSR_SPEED_WE, seg.JTAG_CSR_SPEED_WE_OFFSET )

def setValI2C(seg, aBuf, colID):

    rowID = VIcommand['I2C']
    newVal = __newValue[rowID][colID]

    if newVal == None:
        return

    setVal = 0
    if(newVal < 200):
        setVal = 1
    elif(newVal < 500):
        setVal = 0
    elif(newVal < 1000):
        setVal = 2

    writeRegisterValue( setVal, aBuf, seg.I2C_CSR, seg.I2C_CSR_SPEED, seg.I2C_CSR_SPEED_OFFSET, seg.I2C_CSR_SPEED_WE, seg.I2C_CSR_SPEED_WE_OFFSET )

def setValSPI(seg, aBuf, colID):

    rowID = VIcommand['SPI']
    newVal = __newValue[rowID][colID]

    if newVal == None:
        return

    if(newVal < 20):
        setVal = 0
    elif(newVal < 30):
        setVal = 1
    elif(newVal < 60):
        setVal = 2
    elif(newVal >= 60):
        setVal = 3

    writeRegisterValue( setVal, aBuf, seg.SPI_CSR, seg.SPI_CSR_SPEED, seg.SPI_CSR_SPEED_OFFSET, seg.SPI_CSR_SPEED_WE, seg.SPI_CSR_SPEED_WE_OFFSET )

