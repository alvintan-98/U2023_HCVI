#!/usr/bin/python3
import sys, os, time

import gpib as gpib_A3458    # for the Agilent 3458A
import gpib as gpib_K2400    # for the Keithley 2400

# 3458A settings
# 
# device: 0
# pad: 22 (for 3458A)
# sad: 0
# tmo: 10s
# eot: 1
# eos: REOS | XEOS

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

scani2c = 0
disprsrc = 0
dispinst = 0

Thctl_Reg    = None
instrThctl = None

Vpoints = 10
loops = 1
loop = 1

# command aliases
# {'alias':'command',...}
alias = {
        'F2LC'  :'FI2PCLC',     \
        'F1LC'  :'FI1PCLC',     \
        'FMLC'  :'FI0MPCLC',    \
        'F0LC'  :'FI0HPCLC',    \
        'PVLN'  :'PVLCNL',      \
        'PVL1'  :'PVLCNL1',      \
        'PVLA'  :'PVLC1N',      \
        'PVA0'  :'PVLC1N0',      \
        'PVA3'  :'PVLC1N3',      \
        'PVLB'  :'PVLC10N',     \
        'PVLC'  :'PVLCK1N',     \
        'PVC0'  :'PVLCK1N0',     \
        'PVLD'  :'PVLC1U',      \
        'PVLE'  :'PVLC10U',     \
        'PVLF'  :'PVLCM1U',     \
        'M0PN'  :'MI0PRNL',     \
        'M1PN'  :'MI1PRNL',     \
        'M2PN'  :'MI2PRNL',     \
        'M3PN'  :'MI3PRNL',     \
        'M4PN'  :'MI4PRNL',     \
        'M5PN'  :'MI5PRNL',     \
        'M0NN'  :'MI0NRNL',     \
        'M1NN'  :'MI1NRNL',     \
        'M2NN'  :'MI2NRNL',     \
        'M3NN'  :'MI3NRNL',     \
        'M4NN'  :'MI4NRNL',     \
        'M5NN'  :'MI5NRNL',      \
        'LCCN'  :'FVLCCN',      \
        'CLPP'  :'CLAMPP',        \
        'DPSC'  :'DPSCON'        \
        }

genCommands = list(alias.values())


errorLst = []
warningLst = []

def showHelp():
    print()
    print()
    print("Available commands:")
    print("FI2PCLC <list>  Do PCL FI2 Programmed current level change test")
    print("FI1PCLC <list>  Do PCL FI1 Programmed current level change test")
    print("FI0MPCLC <list> Do PCL FI0 medium Programmed current level change test")
    print("FI0HPCLC <list> Do PCL FI0 high Programmed current level change test")
    print("MI0PRNL <list>  Do DPS MI0 Positive Range change test with no load")
    print("MI1PRNL <list>  Do DPS MI1 Positive Range change test with no load")
    print("MI2PRNL <list>  Do DPS MI2 Positive Range change test with no load")
    print("MI3PRNL <list>  Do DPS MI3 Positive Range change test with no load")
    print("MI4PRNL <list>  Do DPS MI4 Positive Range change test with no load")
    print("MI5PRNL <list>  Do DPS MI5 Positive Range change test with no load")
    print("MI0NRNL <list>  Do DPS MI0 Negative Range change test with no load")
    print("MI1NRNL <list>  Do DPS MI1 Negative Range change test with no load")
    print("MI2NRNL <list>  Do DPS MI2 Negative Range change test with no load")
    print("MI3NRNL <list>  Do DPS MI3 Negative Range change test with no load")
    print("MI4NRNL <list>  Do DPS MI4 Negative Range change test with no load")
    print("MI5NRNL <list>  Do DPS MI5 Negative Range change test with no load")
    print("PVLCNL  <list>  Do DPS Programmed voltage change test with no load")
    print("PVLCNL1 <list>  Do DPS Programmed voltage change test no load (comp)")
    print("PVLC1N  <list>  Do DPS Programmed voltage change test with 1nF load")
    print("PVLC1N0 <list>  Do DPS Programmed voltage change test with 1nF load (comp)")
    print("PVLC1N3 <list>  Do DPS Programmed voltage change test with 1nF load (comp)")
    print("PVLC10N <list>  Do DPS Programmed voltage change test with 10nF load")
    print("PVLCK1N <list>  Do DPS Programmed voltage change test with 100nF load")
    print("PVLCK1N0 <list> Do DPS Programmed voltage change test with 100nF load (comp)")
    print("PVLC1U  <list>  Do DPS Programmed voltage change test with 1uF load")
    print("PVLC10U <list>  Do DPS Programmed voltage change test with 10uF load")
    print("PVLCM1U <list>  Do DPS Programmed voltage change test with 160uF load")
    print("FVLCCN <list>   Do DPS ForceV load change test (no capacitor)")
    print("CLAMPP<list>    Do DPS positive Clamp recovery test (note measure V and I)")
    print("DPSCON <list    Do DPS Connect/disconnect test")
    print()


#--------------------------------------------------------------------------------------
usage = """ExampleIsAlive:
Simple register Write/Read exampe to the example DualSegment Instrument.
 Example runs in real or simulation mode.
 Shows how the resource mechanism work group programming.
 Simulation support requires the Instrument Registers to be properly
 defined in the Instrument ConfigDriver mergeSegRegTbl method.
 
Optional Parameters:
    -disp     : Display InstrInfo
    -scani2c  : enable i2c scan all registered I2c links
    -disprsrc : Display resource setup
"""

def processMyArgs():
    global scani2c
    global disprsrc
    global dispinst
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if   (cmd == "-disp"): dispinst = 1
            elif (cmd == "-scani2c"):  scani2c  = dispinst = 1
            elif (cmd == "-disprsrc"): disprsrc = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-xyz"): valx = asplit[1]
        else: err = 1

    return err != 0

def PvmHextoMV(hexVal, rg6):
    hexVal >>= 2
    hexVal &= 0x3ffff   # remove undocumented bits
    if hexVal >= 131072 :    # negative 
        if rg6 == 1 :   # 6V range
            return (-6.6666667 * ((262143.0 - hexVal) / 131071.0))
        else :
            return (-25.0 * ((262143.0 - hexVal) / 131071.0))
            
    if rg6 == 1 :   # 6V range
        return (6.6666667 * (hexVal / 131071.0))
        
    # 25V range
    return (25.0 * (hexVal / 131071.0))


def DpsHextoMV(hexVal, rg20):
    hexVal >>= 2
    hexVal &= 0x3ffff   # remove undocumented bits
    if hexVal >= 131072 :    # negative 
        mvVal = (-10.0 * ((262143.0 - hexVal) / 131072.0))
    else :
        mvVal = (10.0 * (hexVal / 131072.0))
        
    if rg20 == 1 :  # correct for 0.2x
        return (5.0 * mvVal) - 4.061
    
    return mvVal
        
def DpsHextoMI(hexVal, mig, rng):
    hexVal >>= 2
    hexVal &= 0x3ffff   # remove undocumented bits
    if hexVal >= 131072 :    # negative 
        mvVal = (-10.0 * ((262143.0 - hexVal) / 131072.0))
    else :
        mvVal = (10.0 * (hexVal / 131072.0))
        
    mvVal -= 2.56   # make it bipolar
    
    if mig == 10 :
        miFac = mvVal / 1.28
    else :
        miFac = mvVal / 2.56

    # note the extra (0.64 0.50) is to correct the overrange of the AD5560
    if rng == 0 :   #  5uA range
        return miFac * 5.0e-6 * (0.64 / 0.50)
    if rng == 1 :   #  25uA range 
        return miFac * 25.0e-6 * (0.64 / 0.50)
    if rng == 2 :   #  250uA range 
        return miFac * 250.0e-6 * (0.64 / 0.50)
    if rng == 3 :   #  2.5mA range 
        return miFac * 2.5e-3 * (0.64 / 0.50)
    if rng == 4 :   #  25mA range 
        return miFac * 25e-3 * (0.64 / 0.50)
    if rng == 5 :   #  0.5A range 
        return miFac * 0.5 * (0.64 / 0.50)
 
    return miFac * 1.0 * (0.64 / 0.50)     #  1A range 

        
def HextoMI(hexVal):
    if hexVal >= 32768 :    # negative 
        mi = (-10.0 * ((65535.0 - hexVal) / 32768.0))
    else:
           mi = (10.0 * (hexVal / 32768.0))
    return (mi / 20.0)
    
def DpsFVtoHex(fvVal):
    hexVal = ((fvVal - (-4.061)) / 25.62) * 65535
    return (hexVal)


# convert  float IClamp value to hex value.
def DpsICLtoHex(iCl, mig, rng) :
    # determine Sense resistor
    Rs = 0.5     # assume highest current
    if rng == 0 :   #  5uA range
        Rs = 100e3
    if rng == 1 :   #  25uA range 
        Rs = 20e3
    if rng == 2 :   #  250uA range 
        Rs = 2e3
    if rng == 3 :   #  2.5mA range 
        Rs = 200
    if rng == 4 :   #  25mA range 
        Rs = 20
    if rng == 5 :   #  0.5A range 
        Rs = 1.0
  
    if (iCl != 0.0) :
        hexVal = 65536 * ((Rs * mig * iCl) / (25.62))
    else :
        hexVal = 0
    return (int(32768 + hexVal))
    

def PclHextoMI(hexVal):
    hexVal >>= 4
    hexVal &= 0xffff
    if hexVal >= 32768 :    # negative 
        mi = (-10.0 * ((65535.0 - hexVal) / 32768.0))
    else:
           mi = (10.0 * (hexVal / 32768.0))
   
    return (mi / 10.0)
        
    
def PclSItoHex(siVal):
    hexVal = ((siVal - 10e-3) / 16e-6) + 0x280
    return (hexVal)

    

def ResetAll():
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # reset and disconnect all dps channels
    for channel in range(24, 48) :
        strChan = "VIS72[%d]" % int(channel)

        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # open Force relay
        time.sleep(0.05)

    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # Disconnect all SPI
    doSpiWrite(spiCap, [0x24, 0x00])
    doSpiWrite(spiCap, [0x25, 0x00])
    doSpiWrite(spiCap, [0x26, 0x00])
    doSpiWrite(spiCap, [0x27, 0x00])
    doSpiWrite(spiCap, [0x28, 0x00])
    doSpiWrite(spiCap, [0x29, 0x00])
    doSpiWrite(spiCap, [0x2A, 0x00])
    doSpiWrite(spiCap, [0x2B, 0x00])
    doSpiWrite(spiCap, [0x2C, 0x00])
    doSpiWrite(spiCap, [0x2D, 0x00])
    doSpiWrite(spiCap, [0x2E, 0x00])
    doSpiWrite(spiCap, [0x2F, 0x00])
    doSpiWrite(spiCap, [0x30, 0x00])
    doSpiWrite(spiCap, [0x31, 0x00])
    
    ThctlOpenAll()
    


#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
import InstrSlot

phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

#--------------------------------------------------------------
def dispInstr(instr):
    print("=======================================================")
    print(instr.display())
    print("  RegBus's=",instr.listRegisterBuss())
    print("  Eeprom's=",instr.listEeproms())
    i2cList = instr.listI2cBuss()
    print("  I2cBus's=",i2cList)

    if (not scani2c): return
    if (not len(i2cList)): return
    if (i2cList[0] == "0"): return
    for i2cName in i2cList:
        i2c = instr.getI2cBus(i2cName)
        devs = i2c.getDevices()
        cols = i2c.getCollisions()
        print("  I2c:"+i2cName+" Devices= "+str(devs))
        if (cols): print("     Collisions= "+str(cols))

    print()
    time.sleep(0.2) # Allow time to get new samples, approx 100ms between according to LM75 spec
    print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    time.sleep(0.2)
    print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    time.sleep(0.2)
    print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    print()

reg = TesterBus.Register() # Get a vanilla register object

examRsrc = TesterBus.Resource("PHX_VIS72")

#inst = examRsrc.getFirstRsrcItem().getInstrument()

reg.setResource("PHX_VIS72[0]")


# ******* SPI functions ***********************

#                addr  data
spiPortSetup =[ [0x04, 0x01 ],  # Power up device 
                [0x09, 0x55 ],  # Port  P7,  P6,  P5,  P4 GPIO Output
                [0x0A, 0x55 ],  # Port P11, P10,  P9,  P8 GPIO Output
                [0x0B, 0x55 ],  # Port P15, P14, P13, P12 GPIO Output
                [0x0C, 0x55 ],  # Port P19, P18, P17, P16 GPIO Output
                [0x0D, 0xaa ],  # Port P23, P22, P21, P20 GPIO input no pullup
                [0x0E, 0xaa ],  # Port P27, P26, P25, P24 GPIO input no pullup
                [0x0F, 0xaa ] ] # Port P31, P30, P29, P28 GPIO input no pullup

def doSpiWrite(spiCap, addrData):
    spiCap.setOarray("Data", 0, addrData) # write (addr,data) bytes.


# ******* Cal bus functions ***********************
# Bits:  0= HF,  2= LF, 4= HS, 6= LS, 8= GS.  Odd bits are associated WriteEnables.
# A read of the register will return the current relay status.  Write-enables are always read as 0.

def ConnectSystemCalbus():
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg0"))
    reg.write(0x20, 0x3ff)   #  Close CALBUS connection to this instrument.  GS/HS/HF/LS/LF  = 1

def DisconnectSystemCalbus():
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg0"))
    reg.write(0x20, 0x2aa)   #  Close CALBUS connection to this instrument.  GS/HS/HF/LS/LF  = 1

# ******* THCTL functions ***********************
# R_BHG_DHG   (0x040C)    close = 0x0000C000  open = 0x00008000
# O_BHS_DHS   (0x040C)    close = 0x00000003  open = 0x00000002
# O_BHS_DHF   (0x040C)    close = 0x00030000  open = 0x00020000
# R_BHF_DHI   (0x040C)    close = 0x00003000  open = 0x00002000
# R_BHF_DHF   (0x040C)    close = 0x00000030  open = 0x00000020
# O_BHF_DHF   (0x040C)    close = 0x00000300  open = 0x00000200
# O_BLF_DLF   (0x040C)    close = 0x00000C00  open = 0x00000800
# O_BLS_DLF   (0x040C)    close = 0x000C0000  open = 0x00080000
# R_BLF_DLF   (0x040C)    close = 0x000000C0  open = 0x00000080
# O_BLS_DLS   (0x040C)    close = 0x0000000C  open = 0x00000008
# 
# R_BHS_BHF   (0x0410)    close = 0x00000C00  open = 0x00000800
# R_BLS_BLF   (0x0410)    close = 0x00003000  open = 0x00002000
# R_BHF_20K   (0x0410)    close = 0x0000C000  open = 0x00008000
# R_BHF_200K  (0x0410)    close = 0x00030000  open = 0x00020000
# R_BHF_BLF   (0x0410)    close = 0x000000C0  open = 0x00000080
# O_BHF_BLF   (0x0410)    close = 0x00000300  open = 0x00000200
#
# THCTL open all does:
# 0x040C, 0x000AAAAA
# 0x0410, 0x0002AAAA
# 0x0414, 0x000AAAAA
# 0x0418, 0x00002888
# 0x041C, 0x00000008
# 0x0420, 0x000082AA
# 0x0424, 0x000002AA


def ThctlOpenAll():
    Thctl_Reg.write(0x040C, 0x000AAAAA)
    Thctl_Reg.write(0x0410, 0x0002AAAA)
    Thctl_Reg.write(0x0414, 0x000AAAAA)
    Thctl_Reg.write(0x0418, 0x00002888)
    Thctl_Reg.write(0x041C, 0x00000008)
    Thctl_Reg.write(0x0420, 0x000082AA)
    Thctl_Reg.write(0x0424, 0x000002AA)
    time.sleep(0.1)


def ThctlConnectDmmForce_O():
    # close O_BHF_DHF
    # close O_BLF_DLF
    Thctl_Reg.write(0x040C, 0x00000F00)
    time.sleep(0.1)
    
def ThctlConnectDmmForce_R():
    # close R_BHF_DHF
    # close R_BLF_DLF
    Thctl_Reg.write(0x040C, 0x000000F0)
    time.sleep(0.1)
    
def ThctlDisconnectDmmForce():
    # open O_BHF_DHF
    # open O_BLF_DLF
    Thctl_Reg.write(0x040C, 0x00000A00)
    # open R_BHF_DHF
    # open R_BLF_DLF
    Thctl_Reg.write(0x040C, 0x000000A0)
    time.sleep(0.1)
    
def ThctlConnectDmmSense():
    # close O_BHS_DHS
    # close O_BLS_DLS
    Thctl_Reg.write(0x040C, 0x0000000F)
    time.sleep(0.1)
    
def ThctlDisconnectDmmSense():
    # open O_BHS_DHS
    # open O_BLS_DLS
    Thctl_Reg.write(0x040C, 0x0000000A)
    time.sleep(0.1)
    
# O_BHS_DHF   (0x040C)    close = 0x00030000  open = 0x00020000
# O_BLS_DLF   (0x040C)    close = 0x000C0000  open = 0x00080000

def ThctlConnectDmmForceToSense():
    # close O_BHS_DHF
    # close O_BLS_DLF
    Thctl_Reg.write(0x040C, 0x000F0000)
    time.sleep(0.1)
    
def ThctlDisconnectDmmForceFromSense():
    # open O_BHS_DHF
    # open O_BLS_DLF
    Thctl_Reg.write(0x040C, 0x000A0000)
    time.sleep(0.1)
    
def ThctlCconnectDmmHiCurrent():
    # close R_BHF_DHI
    # close R_BLF_DLF
    Thctl_Reg.write(0x040C, 0x000030c0)
    time.sleep(0.1)
    
def ThctlDiscconnectDmmHiCurrent():
    # open R_BHF_DHI
    # open R_BLF_DLF
    Thctl_Reg.write(0x040C, 0x00002080)
    time.sleep(0.1)

print("*******************************************************")
print(examRsrc.display())

if (dispinst):
    dispInstr(inst)

if (disprsrc):  # Display resources.  Any of these can be used for access to HW.
    print("*******************************************************")
    print(TesterBus.tbus.getS("DisplayResourceSetup"))


def dispReadReg(rsrc, register):
    Rsrc = TesterBus.Resource(rsrc)
    reg.setResource(Rsrc)
    rval = reg.read(register)
#    print ("Read:", Rsrc.display(), " == ", phex(rval))
    return rval
    
def dispWriteReg(rsrc, register, val):
#    print ("Write: ", rsrc, "(", register, ") = ", phex(val))
    Rsrc = TesterBus.Resource(rsrc)
    reg.setResource(Rsrc)
    reg.write(register, val)
#    print ("Wrote:", Rsrc.display(), " == ", phex(val))
    

def dispRsrcReg(rsrc, register):
    rsrcItr = rsrc.getResourceItemIter()
    while not rsrcItr.atEnd(): ## iteration style similar to C++ implementation
        iRsrc = rsrcItr.getResource()
        reg.setResource(iRsrc)
        rval = reg.read(register)
#        print (iRsrc.display(), " == ", phex(rval))
        next(rsrcItr)


#def dispRsrcRegTable(rsrc):
#    arr = []
#    for iRsrc in rsrc.getResourceItemIter().forInIter():  # python native iter style
#        reg.setResource(iRsrc)
#        arr.append(reg.read("AD5560_NOP"))

#    print ("Rsrc:", rsrc.display())
#    print ("Values=", phex(arr, 8, 8, "        "))

def dispRsrcRegTable(rsrc, register):
    arr = []
    for iRsrc in rsrc.getResourceItemIter().forInIter():  # python native iter style
        reg.setResource(iRsrc)
        arr.append(reg.read(register))

    print("Rsrc:", rsrc.display())
    print("Values=", phex(arr, 8, 8, "        "))
    
    
def printError(reason):
    """
        printError - output error message

        Input      - string meassge

        Return     - none

    """

    errorLst.append('ERROR: ' + reason)


def printWarning(reason):
    """
        printError - output error message

        Input      - string meassge

        Return     - none

    """

    warningLst.append('WARNING: ' + reason)


def getCommand():
    """
        getCommand    - it is a command line interface.
                        Read input line and pass control to standard
                        command processor if input command is in a standard
                        command list. Otherwise pass control to the general
                        command processor.

        Input         - none

        Return        - none

        Called from   - main

        Call function - cmdStandard, cmdGeneral

        Standard command list - '?', 'help', 'ref', 'block'
    """

    line = ''
    while line != 'end' and line != 'e' :
        line = input('Input command:').lstrip(' ').rstrip(' ')
        if line == 'end' or line == 'e' :
            continue
            
        if line == '?' or line == 'h' or line == 'help':
            showHelp()
            continue

        # replace comma by space. both comma and space can delimit the commands
        line = line.replace(',', ' ')

        # create a list of the strings
        line = line.upper()
        lineLst = line.split(' ')
        lineCmd = lineLst[0]
        isGeneral = True

        # input command is not standard
        # pass it general command processor
        if isGeneral :
            # replace command argument delimiters by ":"
            retLst = checkSpaceLst(lineLst)
            newLst = []
            for arg in retLst :
                isFound = False
                for cmd, val in list(alias.items()) :
                    if arg == cmd :
                        newLst.append(val)
                        isFound = True
                        break
                if isFound == False :
                    newLst.append(arg)

            retVal = cmdGeneral(newLst, line)
            if not retVal:
                for err in errorLst:
                    print(err)
                globals()["errorLst"] = []

            for warning in warningLst:
                    print(warning)
            globals()["warningLst"] = []


def cmdGeneral(lineLst, line):
    """
        cmdGeneral   - General command processor. It analyzes command list.
                       1.For every command in the list check command arguments.
                         If check command finds the inconsistency in the arguments
                         break processing, output error message and return to the calling
                         function.
                        2. For every command in the list run command processor.

        General
        command list - genCommands list

        Input        - 'line' is the input line and is used wor error message only
                       'lineLst' is a list of words extracted from 'line'

        Return       - True: if input line contains no syntax error in command definition
                       and command's arguments are correct
                       False: otherwise

       Called from   - getCommand

       Call function - all general

    """

    # scan lineLst and find command
    cmdLst = []   # command list
    numCmd = 0    # command position
    global Vpoints
    global loops
    global loop
    
    for strCmd in lineLst :
        strCmd = strCmd.upper()
        for cmd in genCommands :
            if cmd == strCmd :
                cmdLst.append(numCmd)
        numCmd += 1

    if len(cmdLst) == 0 :
        printError('Wrong command line: %s' %line)
        #printError('Command line is ignored.')
        return False

    """
                       start step 1:
                   check command arguments
    """
    retVal = True
    size = len(cmdLst)
    runCmdLst = []     # recognize command list, will be used by step 2
    runCmdArgLst = []  # command arguments, will be used by step 2
    for i in range(size) :
        cmdId = cmdLst[i]
        num = int(cmdId)
        cmd = lineLst[num].upper()
        if i < size - 1 :
            next = int(cmdLst[i + 1])
            argLst = lineLst[num + 1:next]
        else:
            argLst = lineLst[num + 1:]

        runCmdLst.append(cmd)

        # Interpret direct commands
        if cmd == "LOOPS" :
            if len(argLst) >0 :
                loops = int (argLst[0])
            else:
                loops = 1
            print(("Loops set to: %d" %loops))
            return retVal

        # Interpret direct commands
        if cmd == "VPOINTS" :
            if len(argLst) >0 :
                Vpoints = int (argLst[0])
            else:
                Vpoints = 10
            print(("Voltage points set to: %d" %Vpoints))
            return retVal

        # run check argument commands
        str = 'check' + cmd
        str += '(argLst)'
        
        retVal, argLst = eval(str)
        if retVal == False :
            printError('Wrong command line: %s' %line)
            #printError('Command line is ignored.')
            return retVal
        runCmdArgLst.append(argLst)


    """
                       step 2
                   run command processors
    """
    for loop in range(1, loops+1):
        print(("Running loop: %d of %d" %(loop, loops)))
        for cmd, argLst in zip(runCmdLst, runCmdArgLst) :
            str = 'cmd' + cmd + '(argLst)'
            retVal = eval(str)
            if retVal == False :
                printError('ERROR. "%s" command execution error.' %cmd)
                return retVal


    return retVal


def checkSpaceLst(lineLst) :

    """
        checkSpaceLst - prepare input line for next processing.

        Functionality - 1.remove empty elements of input list
                        2.replace command argument delimiters by a colon (":")
                            '-' is replaced for 'OPEN" and 'CLOSE' commands only.
                            For other command '-' is not a delimiter. It can be a sign
                            of integer.
                        3.add a list string to intermidiate list:
                            a. list string does not contain a colon
                            b. a colon is a string first character:
                                i. if string contains only colon:
                                    add to previous string a colon and join with next
                                    and replace previous and next by empty string
                                    example, list is ['n', ':', 'm']
                                    result is ['', 'n:m', '']
                                ii. if string contains some characters:
                                    join string with previous string of the list
                                    and replace current by empty string
                                    example, list is ['n', ':m']
                                    result is ['n:m', '']
                            b. a colon is a string last character:
                                join string with next string of the list
                                and replace next by empty string
                                example, list is ['n:', 'm']
                                result is ['n:m','']
                            c. a colon is not first or last character
                        4.remove empty elements of intermediate list and return it
                          to calling function

        Input         - string list

        Return        - string list

        Called from   - getCommand

        Call function - none
    """

    #print ("lineLst = ", lineLst)

    # Funcionality step 1
    # remove empty elements of input list
    tmpLst = []
    size = len(lineLst)
    for str in lineLst :
        if str != '' :
            tmpLst.append(str)

    #print ("tmpLst = ", tmpLst)

    # Funcionality step 2
    # replace command argument delimiters by a colon (":")
    colonLst = []
    delimiters = ( '..', 'TO')
    colon = ':'
    dash = '-'

    checkCommands = list(alias.values())

    replaceDash = False
    for val in tmpLst :
        for dlm in delimiters :
            val = val.replace(dlm,colon)

        # dash replacement
        strOC = val.upper()
        replaceDash = True

        if replaceDash :
            val = val.replace(dash,colon)

        colonLst.append(val)

    #print ("colonLst = ", colonLst)

    # Funcionality step 3
    # find colon in list strings
    size = len(colonLst)
    for i in  range(size) :
        str = colonLst[i]
        strLen = len(str)
        pos = str.find(colon)
        if strLen == 0 :
            # str = '' and no action is needed
            # also we avoid situation of str = ''
            # in this case pos = -1, strLen = 0
            # and pos = strLen - 1 :
            continue

        if pos == 0 :
            # colon is a first character
            if strLen > 1 :
                tmp = colonLst[i - 1] + str
                colonLst[i - 1] = tmp
                colonLst[i] = ''
            else :
                # it is a case of ['n',':','m']
                tmp = colonLst[i - 1] + colon + colonLst[i + 1]
                colonLst[i ] = tmp
                colonLst[i - 1] = ''
                colonLst[i + 1] = ''
        elif pos == strLen - 1 :
            # colon is a last character
            tmp = str + colonLst[i + 1]
            colonLst[i] = tmp
            colonLst[i + 1] = ''

    #print ("colonLst = ", colonLst)

    # Funcionality step 4
    # remove empty elements and return
    retLst = []
    size = len(colonLst)
    for str in colonLst :
        if str != '' :
            retLst.append(str)

    #print ("retLst = ", retLst)
    
    return retLst


def checkChanNum(argLst, minChan = 24, maxChan = 48):

    """
        checkChanNum - check channel range and replace it by a numbers

        Functionality - 1. check low/high value:
                            in pair 'n:m' n should be <= m
                        2. replace 'n:m' by n, n+1, n+2, ..., m-1, m


        Input         - argumnet list

        Return        - True/False:
                            all replacements are done
                            colon sequence error (example, "n::m"),low/high error
                        replaced list. It is empty list in case retVal = False

        Call function - none
    """
    
    # checkSwitch returns boolen value retVal
    # and a list of the switches
    retVal = True
    retLst = []

    # check argument list and replace an interval by its numbers
    # one or two values can be between ':' delimiter
    # low-high pair is assumed
    switchLst = []
    for val in argLst :

        pairs = val.split(':')
        if len(pairs) > 2 :
            printError('Switch sequence is wrong.')
            retVal = False
            break
        else :
            # if high-low pair is needed instead of low-high
            # change low -> high and high -> low in assignement:
            # high = int(pairs[0])
            # switchLst.append(high)
            # low = int(pairs[1])
            #low = int(pairs[0])
            low = int(pairs[0][0:])
            #switchLst.append(low)
            switchLst.append(pairs[0])
            if len(pairs) == 2 :
                high = int(pairs[1][0:])
                if low > high :
                    printError('Switches wrong range "%s:%s". Low is greater than high' %(low,high))
                    retVal = False
                else:
                    for i in range(high - low):
                        num = low + i + 1
                        # some values in value range can be wrong
                        # check switches's dictionary for all range values
                        if num < 10 :
                            kValue = "0%s"%num
                        else:
                            kValue = "%s"%num
                        switchLst.append(kValue)
    # end of check and replacement

    # remove repeating switches
    # switch list is sorted and then only first element of
    # recurring elements is copied

    if retVal:
        switchLst.sort()
        size = len(switchLst)
        if size == 0:
            printError('At least one channel needed')
            retVal = False
            return retVal, retLst
        i = 0
        while i < size :
            retLst.append(switchLst[i])
            chVal = int(switchLst[i])
            if chVal < minChan or chVal > maxChan:
                printError('Channel out of range. Must be between %d and %d' % (minChan, maxChan))
                retVal = False
                return retVal, retLst
            count =  switchLst.count(switchLst[i])
            if count > 1 :
                i += count
            else:
                i += 1
    # end of remove

    return retVal, retLst


def argListSizeNeN(argLst, size = 1) :

    if len(argLst) != size :
        return True
    else:
        return False


def checkFI2PCLC(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFI2PCLC(argLst):
    global spiPortSetup

    # use a resistor in series with a power supply to do the PCL supply

    retVal = True
    
    print("PCL FI2 programmed current level change response")
    print("Please connect a 8E (15//15) resistor in series with a -1.5V power supply to the channel")
    input("Press Enter to continue...")
    
    for argNum in argLst :

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # Set defaults for PCL
        dispWriteReg(strChan, "PCL_VPROT_POS_GAIN", 0x8FFF)                     # Set VProt positive gain to 1.2
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_POS_OFFSET", 0x8000)                   # Set VProt positive offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_GAIN", 0x8000)                     # Set VProt negative gain to 1.0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_OFFSET", 0x8000)                   # Set VProt negative offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_GAIN", 0x8000)                            # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_OFFSET", 0x0000)                          # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set Q4 low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set Q4 low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_GAIN", 0x8000)                         # Set Q4 high current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_OFFSET", 0x0000)                       # Set Q4 high current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000F0000)                     # Open all realys
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)             # Set nothing
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                     # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030001)                    # Select Q2
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                    # gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                    # Connect PCL Q4 HI/LO 
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                    # Set current level to minimum
        time.sleep(0.1)                                                     # settling time
            
        while True :
            line = ''
        
            hVal = PclSItoHex(0.020)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to 20mA. Please Arm oscilloscope for 20mA -> 150mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.150)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F2PLLHx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        while True :
            line = ''
        
            hVal = PclSItoHex(0.150)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to 150mA. Please Arm oscilloscope for 150mA -> 20mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.020)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F2PLHLx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.1)                                                         # settling time
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                # Disconnect PCL
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                # Select disconnect
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
        time.sleep(0.5)
    
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal


def checkFI1PCLC(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFI1PCLC(argLst):
    global spiPortSetup

    # use a resistor in series with a power supply to do the PCL supply

    retVal = True
    
    print("PCL FI1 programmed current level change response")
    print("Please connect a 20E (10+10) resistor in series with a 5V power supply to the channel")
    input("Press Enter to continue...")
    
    for argNum in argLst :

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # Set defaults for PCL
        dispWriteReg(strChan, "PCL_VPROT_POS_GAIN", 0x8FFF)                     # Set VProt positive gain to 1.2
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_POS_OFFSET", 0x8000)                   # Set VProt positive offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_GAIN", 0x8000)                     # Set VProt negative gain to 1.0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_OFFSET", 0x8000)                   # Set VProt negative offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_GAIN", 0x8000)                            # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_OFFSET", 0x0000)                          # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set Q4 low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set Q4 low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_GAIN", 0x8000)                         # Set Q4 high current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_OFFSET", 0x0000)                       # Set Q4 high current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000F0000)                     # Open all realys
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)             # Set nothing
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                     # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030002)                    # Select Q4 low
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                    # gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                    # Connect PCL Q4 HI/LO 
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                    # Set current level to minimum
        time.sleep(0.1)                                                     # settling time
            
        while True :
            line = ''
        
            hVal = PclSItoHex(0.020)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to -20mA. Please Arm oscilloscope for -20mA -> -150mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.150)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F1PLLHx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        while True :
            line = ''
        
            hVal = PclSItoHex(0.150)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to -150mA. Please Arm oscilloscope for -150mA -> -20mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.020)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F1PLHLx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.1)                                                         # settling time
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                # Disconnect PCL
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                # Select disconnect
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
        time.sleep(0.5)
    
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal


def checkFI0MPCLC(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFI0MPCLC(argLst):
    global spiPortSetup

    # use a resistor in series with a power supply to do the PCL supply

    retVal = True
    
    print("PCL FI1 programmed current level change response")
    print("Please connect a 2E (2.5//10) resistor in series with a 2V power supply to the channel")
    input("Press Enter to continue...")
    
    for argNum in argLst :

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # Set defaults for PCL
        dispWriteReg(strChan, "PCL_VPROT_POS_GAIN", 0x8FFF)                     # Set VProt positive gain to 1.2
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_POS_OFFSET", 0x8000)                   # Set VProt positive offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_GAIN", 0x8000)                     # Set VProt negative gain to 1.0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_OFFSET", 0x8000)                   # Set VProt negative offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_GAIN", 0x8000)                            # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_OFFSET", 0x0000)                          # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set Q4 low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set Q4 low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_GAIN", 0x8000)                         # Set Q4 high current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_OFFSET", 0x0000)                       # Set Q4 high current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000F0000)                     # Open all realys
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)             # Set nothing
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                     # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030002)                    # Select Q4 low
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                    # gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                    # Connect PCL Q4 HI/LO 
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                    # Set current level to minimum
        time.sleep(0.1)                                                     # settling time
            
        while True :
            line = ''
        
            hVal = PclSItoHex(0.050)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to -50mA. Please Arm oscilloscope for -50mA -> -400mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.400)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F0PLLMx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        while True :
            line = ''
        
            hVal = PclSItoHex(0.400)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to -400mA. Please Arm oscilloscope for -400mA -> -50mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.050)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F0PLMLx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.1)                                                         # settling time
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                # Disconnect PCL
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                # Select disconnect
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
        time.sleep(0.5)
    
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal


def checkFI0HPCLC(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFI0HPCLC(argLst):
    global spiPortSetup

    # use a resistor in series with a power supply to do the PCL supply

    retVal = True
    
    print("PCL FI1 programmed current level change response")
    print("Please connect a 2E resistor in series with a 2V power supply to the channel")
    input("Press Enter to continue...")
    
    for argNum in argLst :

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # Set defaults for PCL
        dispWriteReg(strChan, "PCL_VPROT_POS_GAIN", 0x8FFF)                     # Set VProt positive gain to 1.2
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_POS_OFFSET", 0x8000)                   # Set VProt positive offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_GAIN", 0x8000)                     # Set VProt negative gain to 1.0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_OFFSET", 0x8000)                   # Set VProt negative offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_GAIN", 0x8000)                            # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_OFFSET", 0x0000)                          # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set Q4 low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set Q4 low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_GAIN", 0x8000)                         # Set Q4 high current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_OFFSET", 0x0000)                       # Set Q4 high current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000F0000)                     # Open all realys
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)             # Set nothing
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                     # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030003)                    # Select Q4 high
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                    # gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                    # Connect PCL Q4 HI/LO 
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                    # Set current level to minimum
        time.sleep(0.1)                                                     # settling time
            
        while True :
            line = ''
        
            hVal = PclSItoHex(0.100)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to -100mA. Please Arm oscilloscope for -100mA -> -700mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.700)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F0PLLHx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        while True :
            line = ''
        
            hVal = PclSItoHex(0.700)
            if hVal > 65535 : hVal = 65535

            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            print("Current set to -700mA. Please Arm oscilloscope for -700mA -> -100mA step")
            input("Press Enter to continue...")
                
            hVal = PclSItoHex(0.100)
            if hVal > 65535 : hVal = 65535
    
            dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
            time.sleep(0.5)                                                       # settling time
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as F0PLHLx.PCX (x=S for SourceMeter, P for PSU)")
        input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.1)                                                         # settling time
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                # Disconnect PCL
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                # Select disconnect
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
        time.sleep(0.5)
    
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal



def checkPVLCNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLCNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VNLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VNLC0N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VNLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VNLC0N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VNLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VNLC0N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VNLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VNLC0N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VNLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VNLC0N.PCX")
        input("Press Enter to continue...")

        
        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VNLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VNLC0N.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VNLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VNLC0N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLCNL1(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLCNL1(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (no load, different compensation)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0080)                   # Set fastest compensation
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VNLC1P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VNLC1N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VNLC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VNLC1N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VNLC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VNLC1N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VNLC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VNLC1N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VNLC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VNLC1N.PCX")
        input("Press Enter to continue...")

        
        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VNLC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VNLC1N.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VNLC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VNLC1N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLC1N(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLC1N(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (1nF)")
    print("Please connect LF/LS and HF/HS externally with a 1nF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VALC0P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VALC0N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VALC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VALC0N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VALC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VALC0N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VALC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VALC0N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VALC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VALC0N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLC1N0(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLC1N0(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (1nF, different compensation)")
    print("Please connect LF/LS and HF/HS externally with a 1nF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0080)                   # Set fastest compensation
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VALC1P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VALC1N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VALC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VALC1N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VALC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VALC1N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VALC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VALC1N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VALC1P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VALC1N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLC1N3(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLC1N3(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (1nF, different compensation)")
    print("Please connect LF/LS and HF/HS externally with a 1nF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFFA080)                   # Set fastest compensation
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VALC3P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VALC3N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VALC3P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VALC3N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VALC3P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VALC3N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VALC3P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VALC3N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VALC3P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VALC3N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLC10N(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLC10N(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (10nF)")
    print("Please connect LF/LS and HF/HS externally with a 10nF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VBLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VBLCSN.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VBLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VBLCSN.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VBLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VBLCSN.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VBLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VBLCSN.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VBLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VBLCSN.PCX")
        input("Press Enter to continue...")

        
        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VBLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VBLCSN.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VBLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VBLCSN.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLCK1N(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLCK1N(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (100nF)")
    print("Please connect LF/LS and HF/HS externally with a 100nF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VCLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VCLCSN.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VCLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VCLCSN.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VCLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VCLCSN.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VCLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VCLCSN.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VCLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VCLCSN.PCX")
        input("Press Enter to continue...")

        
        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VCLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VCLCSN.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VCLCSP.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VCLCSN.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLCK1N0(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLCK1N0(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (100nF - compensation)")
    print("Please connect LF/LS and HF/HS externally with a 100nF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        # NOTE: changing the ESR setting does not affect the overshoot
        # NOTE: selecting a lower than 100N CDUT does not affect the overshoot; selecting a significantly higher CDUT causes oscillations
        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF9080)                   # Set fastest compensation
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VCLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VCLC0N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VCLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VCLC0N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VCLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VCLC0N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VCLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VCLC0N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VCLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VCLC0N.PCX")
        input("Press Enter to continue...")

        
        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VCLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VCLC0N.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VCLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VCLC0N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLC1U(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLC1U(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (1uF)")
    print("Please connect LF/LS and HF/HS externally with a 1uF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VDLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VDLC0N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VDLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VDLC0N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VDLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VDLC0N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VDLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VDLC0N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VDLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VDLC0N.PCX")
        input("Press Enter to continue...")

        
        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VDLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VDLC0N.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VDLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VDLC0N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLC10U(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLC10U(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (10uF)")
    print("Please connect LF/LS and HF/HS externally with a 10uF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFFB080)                   # Set fastest compensation
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI0 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VELC0P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI0 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0VELC0N.PCX")
        input("Press Enter to continue...")

        # MI1 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI1 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VELC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI1 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1VELC0N.PCX")
        input("Press Enter to continue...")


        # MI2 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI2 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VELC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI2 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2VELC0N.PCX")
        input("Press Enter to continue...")


        # MI3 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI3 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VELC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI3 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3VELC0N.PCX")
        input("Press Enter to continue...")
        
        
        # MI4 0V -> 8V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI4 0V -> 8V check (trig scope) ...")

            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VELC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI4 8V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4VELC0N.PCX")
        input("Press Enter to continue...")

        
        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VELC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VELC0N.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VELC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VELC0N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkPVLCM1U(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVLCM1U(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS transient test during programmed voltage level change (160uF)")
    print("Please connect LF/LS and HF/HS externally with a 160uF capacitor and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI5 0V -> 2.5V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI5 0V -> 2.5V check (trig scope) ...")

            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VFLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI5 2.5V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5VFLC0N.PCX")
        input("Press Enter to continue...")

        # MI6 0V -> 1.2V -> 0V check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        while True :
            line = ''

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time
        
            input("MI6 0V -> 1.2V check (trig scope) ...")

            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VFLC0P.PCX")
        input("Press Enter to continue...")

        while True :
            hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

        
            input("MI6 1.2V -> 0V check (trig scope) ...")

            hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
            time.sleep(0.1) # settling time

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6VFLC0N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkMI0PRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI0PRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Positive voltage MI0 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 -> MI1 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M1NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M0NL_P.PCX")
        input("Press Enter to continue...")

        # MI0 -> MI2 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M2NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M0NL_P.PCX")
        input("Press Enter to continue...")


        # MI0 -> MI3 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M3NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M0NL_P.PCX")
        input("Press Enter to continue...")


        # MI0 -> MI4 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M4NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M0NL_P.PCX")
        input("Press Enter to continue...")
        
        
        # MI0 -> MI5 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M5NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M0NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI0 -> MI6 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M6NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M0NL_P.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI1PRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI1PRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Positive voltage MI1 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI1 -> MI2 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M2NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M1NL_P.PCX")
        input("Press Enter to continue...")


        # MI1 -> MI3 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M3NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M1NL_P.PCX")
        input("Press Enter to continue...")


        # MI1 -> MI4 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M4NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M1NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI1 -> MI5 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M5NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M1NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI1 -> MI6 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M6NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M1NL_P.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI2PRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI2PRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Positive voltage MI2 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI2 -> MI3 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M3NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M2NL_P.PCX")
        input("Press Enter to continue...")


        # MI2 -> MI4 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M4NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M2NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI2 -> MI5 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M5NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M2NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI2 -> MI6 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M6NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M2NL_P.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI3PRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI3PRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Positive voltage MI3 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI3 -> MI4 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M4NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M3NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI3 -> MI5 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M5NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M3NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI3 -> MI6 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M6NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M3NL_P.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI4PRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI4PRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Positive voltage MI4 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI4 -> MI5 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M5NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M4NL_P.PCX")
        input("Press Enter to continue...")

        
        # MI4 -> MI6 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M6NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M4NL_P.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI5PRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI5PRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Positive voltage MI5 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI5 -> MI6 -> MI5 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                    # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M6NL_P.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M5NL_P.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI0NRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI0NRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Negative voltage MI0 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 -> MI1 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M1NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M0NL_N.PCX")
        input("Press Enter to continue...")


        # MI0 -> MI2 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M2NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M0NL_N.PCX")
        input("Press Enter to continue...")


        # MI0 -> MI3 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M3NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M0NL_N.PCX")
        input("Press Enter to continue...")


        # MI0 -> MI4 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M4NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M0NL_N.PCX")
        input("Press Enter to continue...")

        
        # MI0 -> MI5 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M5NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M0NL_N.PCX")
        input("Press Enter to continue...")

        
        # MI0 -> MI6 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI0 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M0M6NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M0NL_N.PCX")
        input("Press Enter to continue...")


        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI1NRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI1NRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Negative voltage MI1 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI1 -> MI2 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M2NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M1NL_N.PCX")
        input("Press Enter to continue...")


        # MI1 -> MI3 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M3NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M1NL_N.PCX")
        input("Press Enter to continue...")


        # MI1 -> MI4 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M4NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M1NL_N.PCX")
        input("Press Enter to continue...")
        
        # MI1 -> MI5 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M5NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M1NL_N.PCX")
        input("Press Enter to continue...")

        
        # MI1 -> MI6 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI1 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M1M6NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M1NL_N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI2NRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI2NRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Negative voltage MI2 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI2 -> MI3 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M3NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M2NL_N.PCX")
        input("Press Enter to continue...")


        # MI2 -> MI4 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M4NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M2NL_N.PCX")
        input("Press Enter to continue...")
        
        # MI2 -> MI5 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M5NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M2NL_N.PCX")
        input("Press Enter to continue...")

        
        # MI2 -> MI6 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI2 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M2M6NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M2NL_N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI3NRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI3NRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Negative voltage MI3 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI3 -> MI4 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M4NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M3NL_N.PCX")
        input("Press Enter to continue...")

        
        # MI3 -> MI5 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M5NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M3NL_N.PCX")
        input("Press Enter to continue...")

        
        # MI3 -> MI6 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI3 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M3M6NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M3NL_N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI4NRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI4NRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Negative voltage MI4 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI4 -> MI5 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M5NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M4NL_N.PCX")
        input("Press Enter to continue...")

        
        # MI4 -> MI6 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI4 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4M6NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M4NL_N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkMI5NRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI5NRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print("DPS Negative voltage MI5 Range change transient check (no load)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("connect ch1 to the output and ch2 to the sync line of the AD5560")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0001)                     # Connect DGS to GND
        time.sleep(0.05)
         
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time


        # MI5 -> MI6 -> MI5 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                    # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI5 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5M6NL_N.PCX")
        input("Press Enter to continue...")

        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            input("MI6 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6M5NL_N.PCX")
        input("Press Enter to continue...")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal #cmdFVMI


def checkFVLCCN(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFVLCCN(argLst):
    global spiPortSetup
    
    # NOTE
    # The same tests have also been done with capacitors. In these cases the filename is P0LCFCxP, where x is the
    # capacitor number: 1 = 0.1uF, 2 = 1uF, 3 = 10uF, 4 = 100uf//47uF//10uF (160uF)

    retVal = True
    
    print("DPS transient test during load change (no capacitor)")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("Also connect the external FET switch and the indicated load")
    print("connect ch1 to the load and ch2 to the gate of the switch")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, SYS_xxx open
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 0A -> 5uA - 0A -> 0.5uA

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(10.0)                                                 # Force ~10V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        print("MI0 0A -> 5uA check. Attach 2M resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 0)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        
        input("Save file as P0LCFC0P.PCX and P0LCFC0N.PCX")
        
        print("MI0 0A -> 0.5uA check. Attach 20M resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 0)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input( "Save file as P0LCTC0P.PCX and P0LCTC0N.PCX")

        input("Press Enter to continue...")


        # MI1 0A -> 25uA - 0A -> 2.5uA

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(10.0)                                                 # Force ~10V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        print("MI1 0A -> 25uA check. Attach 400k resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 1)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P1LCFC0P.PCX and P1LCFC0N.PCX")

        print("MI1 0A -> 2.5uA check. Attach 4M resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 1)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P1LCTC0P.PCX and P1LCTC0N.PCX")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI2 0A -> 250uA - 0A -> 25uA

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(10.0)                                                 # Force ~10V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        print("MI2 0A -> 250uA check. Attach 40k resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 2)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P2LCFC0P.PCX and P2LCFC0N.PCX")
        
        print("MI2 0A -> 25uA check. Attach 400k resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 2)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P2LCTC0P.PCX and P2LCTC0N.PCX")
        
        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI3 0A -> 2.5mA - 0A -> 250uA

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(10.0)                                                 # Force ~10V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        print("MI3 0A -> 2.5mA check. Attach 4k resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 3)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P3LCFC0P.PCX and P3LCFC0N.PCX")

        print("MI3 0A -> 25uA check. Attach 40k resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 3)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input( "Save file as P3LCTC0P.PCX and P3LCTC0N.PCX")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI4 0A -> 25mA - 0A -> 2.5mA

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(10.0)                                                 # Force ~10V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        print("MI4 0A -> 25mA check. Attach 400E resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 4)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input( "Save file as P4LCFC0P.PCX and P4LCFC0N.PCX")

        print("MI4 0A -> 2.5mA check. Attach 4k resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 4)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P4LCTC0P.PCX and P4LCTC0N.PCX")

#        hVal = DpsFVtoHex(-1.25)                                                 # Force ~-1.25V
#        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
#        time.sleep(0.1) # settling time
        
#        print ("MI4 0A -> -25mA check. Attach 50E resistor and switch ...")
#        while True :
#            line = ''

#            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
#            time.sleep(0.2)                                                 # wait for measurement
#            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
#            MIDPS = DpsHextoMI(rval, 20, 4)
#            print ("MI = ", MIDPS)
            
#            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
#            if line != 'r' :
#                break
#        raw_input("Save file as N4LCFC0P.PCX and N4LCFC0N.PCX")

#        print ("MI4 0A -> -2.5mA check. Attach 500E resistor and switch ...")
#        while True :
#            line = ''

#            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
#            time.sleep(0.2)                                                 # wait for measurement
#            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
#            MIDPS = DpsHextoMI(rval, 20, 4)
#            print ("MI = ", MIDPS)
            
#            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
#            if line != 'r' :
#                break
#        raw_input("Save file as N4LCTC0P.PCX and N4LCTC0N.PCX")


        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI5 0A -> 500mA - 0A -> 50mA

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(3.0)                                                 # Force ~3V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
#        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFFB980)                   # Try compensation
#        time.sleep(0.05)
        
        print("MI5 0A -> 500mA check. Attach 6E resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 5)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P5LCFC0P.PCX and P5LCFC0N.PCX")

        print("MI5 0A -> 50mA check. Attach 60E resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 5)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P5LCTC0P.PCX and P5LCTC0N.PCX")

#        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
#        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
#        time.sleep(0.1) # settling time
        
#        print ("MI5 0A -> -100mA check. Attach 12E resistor and switch ...")
#        while True :
#            line = ''

#            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
#            time.sleep(0.2)                                                 # wait for measurement
#            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
#            MIDPS = DpsHextoMI(rval, 20, 5)
#            print ("MI = ", MIDPS)
            
#            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
#            if line != 'r' :
#                break
#        raw_input("Save file as N5LCFC0P.PCX and N5LCFC0N.PCX")

#        print ("MI5 0A -> -10mA check. Attach 120E resistor and switch ...")
#        while True :
#            line = ''

#            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
#            time.sleep(0.2)                                                 # wait for measurement
#            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
#            MIDPS = DpsHextoMI(rval, 20, 5)
#            print ("MI = ", MIDPS)
            
#            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
#            if line != 'r' :
#                break
#        raw_input("Save file as N5LCTC0P.PCX and N5LCTC0N.PCX")


        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI6 0A -> 1A - 0A -> 100mA

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB140)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to VSENSE
        time.sleep(0.05)

        hVal = DpsFVtoHex(1.5)                                                 # Force ~1.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        print("MI6 0A -> 1000mA check. Attach 1.5E resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 6)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P6LCFC0P.PCX and P6LCFC0N.PCX")

        print("MI6 0A -> 100mA check. Attach 60E resistor and switch ...")
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 6)
            print("MI = ", MIDPS) 
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        input("Save file as P6LCTC0P.PCX and P6LCTC0N.PCX")

 #       hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
 #       dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
 #       time.sleep(0.1) # settling time
        
#        print ("MI6 0A -> -100mA check. Attach 12E resistor and switch ...")
#        while True :
#            line = ''

#            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
#            time.sleep(0.2)                                                 # wait for measurement
#            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
#            MIDPS = DpsHextoMI(rval, 20, 6)
#            print ("MI = ", MIDPS)
            
#            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
#            if line != 'r' :
#                break
#        raw_input("Save file as N6LCFC0P.PCX and N6LCFC0N.PCX")

#        print ("MI6 0A -> -10mA check. Attach 120E resistor and switch ...")
#        while True :
#            line = ''

#            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
#            time.sleep(0.2)                                                 # wait for measurement
#            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
#            MIDPS = DpsHextoMI(rval, 20, 6)
#            print ("MI = ", MIDPS)
            
#            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
#            if line != 'r' :
#                break
#        raw_input("Save file as N6LCTC0P.PCX and N6LCTC0N.PCX")

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkCLAMPP(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdCLAMPP(argLst):
    global spiPortSetup
    
    # NOTE
    # The same tests have also been done with capacitors. In these cases the filename is P0LCFCxP, where x is the
    # capacitor number: 1 = 0.1uF, 2 = 1uF, 3 = 10uF, 4 = 100uf//47uF//10uF (160uF)

    retVal = True
    
    print("DPS clamp recovery test")
    print("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print("Also connect the external FET switch and the indicated load")
    print("connect ch1 to the load and ch2 to the gate of the switch")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, SYS_xxx open
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI0 4uA, 5uA clamp with 320mA fail current
        

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        hVal = DpsICLtoHex(5e-6, 20, 0)                                         # calculate hex code for pos IClamp
        dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))                   # Write clamp value
        time.sleep(0.1)                                                         # settling time
        
        print("MI0 5uA clamp check. Attach 2M resistor and 25E switch")
        input("Save file as C0C0P.PCX and U0C0P.PCX")

        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''
    
            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)              # Start DPS measurement
            time.sleep(0.2)                                                     # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 0)
            print("MI = ", MIDPS, "rval = ", phex(rval))
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        
        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI1 20uA, 25uA clamp with 320mA fail current

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        hVal = DpsICLtoHex(25e-6, 20, 1)                                        # calculate hex code for pos IClamp
        dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))                   # Write clamp value
        time.sleep(0.1)                                                         # settling time
        
        print("MI1 25uA clamp check. Attach 400k resistor and 25E switch")
        input("Save file as C1C0P.PCX and U1C0P.PCX")

        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)              # Start DPS measurement
            time.sleep(0.2)                                                     # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 1)
            print("MI = ", MIDPS, "rval = ", phex(rval))
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI2 200uA, 250uA clamp with 320mA fail current

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        hVal = DpsICLtoHex(250e-6, 20, 2)                                        # calculate hex code for pos IClamp
        dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))                   # Write clamp value
        time.sleep(0.1)                                                         # settling time
        
        print("MI2 250uA clamp check. Attach 40k resistor and 25E switch")
        input("Save file as C2C0P.PCX and U2C0P.PCX")

        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)              # Start DPS measurement
            time.sleep(0.2)                                                     # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 2)
            print("MI = ", MIDPS, "rval = ", phex(rval))
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break
        
        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI3 2mA, 2.5mA clamp with 320mA fail current

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        hVal = DpsICLtoHex(2.5e-3, 20, 3)                                       # calculate hex code for pos IClamp
        dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))                   # Write clamp value
        time.sleep(0.1)                                                         # settling time
        
        print("MI3 2.5mA clamp check. Attach 4k resistor and 25E switch")
        input("Save file as C3C0P.PCX and U3C0P.PCX")

        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)              # Start DPS measurement
            time.sleep(0.2)                                                     # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 3)
            print("MI = ", MIDPS, "rval = ", phex(rval))
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI4 20mA, 25mA clamp with 320mA fail current

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsICLtoHex(25e-3, 20, 4)                                        # calculate hex code for pos IClamp
        dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))                   # Write clamp value
        time.sleep(0.1)                                                         # settling time

        print("MI4 25mA clamp check. Attach 400E resistor and 25E switch")
        input("Save file as C4C0P.PCX and U4C0P.PCX")
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)              # Start DPS measurement
            time.sleep(0.2)                                                     # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 4)
            print("MI = ", MIDPS, "rval = ", phex(rval))
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI5 400mA, 500mA clamp with 3.072A fail current

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                    # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsICLtoHex(0.500, 20, 5)                                        # calculate hex code for pos IClamp
        dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))                   # Write clamp value
        time.sleep(0.1)                                                         # settling time
        
        print("MI5 500mA clamp check. Attach 6E resistor and 0.8E switch")
        input("Save file as C5C0P.PCX and U5C0P.PCX")

        hVal = DpsFVtoHex(2.4)                                                  # Force ~2.4V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)              # Start DPS measurement
            time.sleep(0.2)                                                     # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 5)
            print("MI = ", MIDPS, "rval = ", phex(rval))
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")


        # MI6 800mA, 1000mA clamp with 3A fail current

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                    # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsICLtoHex(1.00, 20, 6)                                         # calculate hex code for pos IClamp
        dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))                   # Write clamp value
        time.sleep(0.1)                                                         # settling time
        
        print("MI6 1A clamp check. Attach 1.5E resistor and 0.47E switch")
        input("Save file as C6C0P.PCX and U6C0P.PCX")

        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True :
            line = ''

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)              # Start DPS measurement
            time.sleep(0.2)                                                     # wait for measurement
            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            MIDPS = DpsHextoMI(rval, 20, 6)
            print("MI = ", MIDPS, "rval = ", phex(rval))
            
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal


def checkDPSCON(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdDPSCON(argLst):
    global spiPortSetup
    
    retVal = True
    
    print("DPS Connect/disconnect test")
    print("Please connect LF/LS and HF/HS externally with a 100k load and connect an oscilloscope")
    input("Press Enter to continue...")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # No cal bus connection needed    
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, SYS_xxx open
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)                 # Set ADC to +/-10V range
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time

        # MI4 connect test
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF2120)                # Disable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            input("MI4 connect check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4CON.PCX")
        input("Press Enter to continue...")

        # MI4 disconnect test
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            input("MI4 disconnect check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF2120)                # Disable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M4DIS.PCX")
        input("Press Enter to continue...")

        
        # MI5 connect test
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF2920)                # Disable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            input("MI5 connect check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5CON.PCX")
        input("Press Enter to continue...")

        # MI5 disconnect test
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            input("MI5 disconnect check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF2920)                # Disable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M5DIS.PCX")
        input("Press Enter to continue...")

        
        # MI6 connect test
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF3120)                # Disable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            input("MI6 connect check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6CON.PCX")
        input("Press Enter to continue...")

        # MI6 disconnect test
        
        while True :
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            input("MI6 disconnect check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF3120)                # Disable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            line = input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print("Save file as M6DIS.PCX")
        input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_COMP_REG1", 0xFFFF0000)                   # Restore safe compensation
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.0)                                                  # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1)                                                         # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    
    return retVal



################################################
# MAIN:

if __name__ == "__main__":
    """
        Main entry.
    """

    print("*******************************************************")

    # get handle to THCTL and update global
    InstrSlot.setSlots('PHX_THCTL', 'Seg2')
    assignReg, assignInstr = InstrSlot.setInstrument('_Slot30.PHX_THCTL', 'PHX_THCTL', 'Seg2') 
    globals()["Thctl_Reg"]  = assignReg
    globals()["instrThctl"] = assignInstr

    ResetAll()

    showHelp()
    getCommand()

