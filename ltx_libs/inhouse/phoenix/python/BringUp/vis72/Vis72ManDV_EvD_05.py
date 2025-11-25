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
        'MV'    :'FVMV',        \
        'MVE'   :'FVMVE',       \
        'MI'    :'FVMI',        \
        'MIX'   :'FVMIXX',      \
        'MIS'   :'FVMISM',      \
        'MI0'   :'FVMI0',       \
        'MI20'  :'FVMI20',      \
        'IC'    :'ICLAMPS',     \
        'VC'    :'VCOMP',       \
        'DG'    :'DPSGANG',     \
        'CG'    :'GPIB',        \
        'SI'    :'SIMI',        \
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
        'M5nN'  :'MI5NRNL',     \
        'VP'    :'VPOINTS',     \
        'LP'    :'LOOPS'        \
        }

genCommands = alias.values()


errorLst = []
warningLst = []

def showHelp():
    print
    print
    print ("Available commands:")
    print ("FVMV <list>    Do DPS FV/MV verification")
    print ("FVMVE <list>   Do DPS FV/MV verification with external DVM")
    print ("FVMI <list>    Do DPS FV/MI verification")
    print ("FVMIXX <list>  Do DPS FV/MI verification Leakage external")
    print ("FVMISM <list>  Do DPS FV/MI verification Leakage with external SourceMeter")
    print ("FVMI0 <list>   Do DPS FV/MI verification with other channels set to 0 Volt")
    print ("FVMI20 <list>  Do DPS FV/MI verification with other channels set to 20 Volt")
    print ("ICLAMPS <list> Do DPS Current clamps verification")
    print ("VCOMP <list>   Do DPS Voltage Compare verification")
    print ("DPSGANG        Do DPS Gang verification (only on chan 40)")
    print ("SIMI <list>    Do PCL SI/MI verification")
    print ("MI0PRNL <list> Do DPS MI0 Positive Range change test with no load")
    print ("MI1PRNL <list> Do DPS MI1 Positive Range change test with no load")
    print ("MI2PRNL <list> Do DPS MI2 Positive Range change test with no load")
    print ("MI3PRNL <list> Do DPS MI3 Positive Range change test with no load")
    print ("MI4PRNL <list> Do DPS MI4 Positive Range change test with no load")
    print ("MI5PRNL <list> Do DPS MI5 Positive Range change test with no load")
    print ("MI0NRNL <list> Do DPS MI0 Negative Range change test with no load")
    print ("MI1NRNL <list> Do DPS MI1 Negative Range change test with no load")
    print ("MI2NRNL <list> Do DPS MI2 Negative Range change test with no load")
    print ("MI3NRNL <list> Do DPS MI3 Negative Range change test with no load")
    print ("MI4NRNL <list> Do DPS MI4 Negative Range change test with no load")
    print ("MI5NRNL <list> Do DPS MI5 Negative Range change test with no load")
    print ("VPOINTS <val>  Voltage points for FVMV, FVMI, ICLAMP, VCOMP, DPSGANG (Def = 10)")
    print ("LOOPS <val>    Repeat count for following test runs (Default = 1)")
    print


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
    for channel in xrange(24, 48) :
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
    print (usage)
    sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
import InstrSlot

phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

#--------------------------------------------------------------
def dispInstr(instr):
    print ("=======================================================")
    print (instr.display())
    print ("  RegBus's=",instr.listRegisterBuss())
    print ("  Eeprom's=",instr.listEeproms())
    i2cList = instr.listI2cBuss()
    print ("  I2cBus's=",i2cList)

    if (not scani2c): return
    if (not len(i2cList)): return
    if (i2cList[0] == "0"): return
    for i2cName in i2cList:
        i2c = instr.getI2cBus(i2cName)
        devs = i2c.getDevices()
        cols = i2c.getCollisions()
        print ("  I2c:"+i2cName+" Devices= "+str(devs))
        if (cols): print ("     Collisions= "+str(cols))

    print
    time.sleep(0.2) # Allow time to get new samples, approx 100ms between according to LM75 spec
    print ("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    time.sleep(0.2)
    print ("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    time.sleep(0.2)
    print ("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
    print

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

print ("*******************************************************")
print (examRsrc.display())

if (dispinst):
    dispInstr(inst)

if (disprsrc):  # Display resources.  Any of these can be used for access to HW.
    print ("*******************************************************")
    print (TesterBus.tbus.getS("DisplayResourceSetup"))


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
        rsrcItr.next()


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

    print ("Rsrc:", rsrc.display())
    print ("Values=", phex(arr, 8, 8, "        "))
    
    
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
        line = raw_input('Input command:').lstrip(' ').rstrip(' ')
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
                for cmd, val in alias.items() :
                    if arg == cmd :
                        newLst.append(val)
                        isFound = True
                        break
                if isFound == False :
                    newLst.append(arg)

            retVal = cmdGeneral(newLst, line)
            if not retVal:
                for err in errorLst:
                    print (err)
                globals()["errorLst"] = []

            for warning in warningLst:
                    print (warning)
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
            print ("Loops set to: %d" %loops)
            return retVal

        # Interpret direct commands
        if cmd == "VPOINTS" :
            if len(argLst) >0 :
                Vpoints = int (argLst[0])
            else:
                Vpoints = 10
            print ("Voltage points set to: %d" %Vpoints)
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
    for loop in xrange(1, loops+1):
        print ("Running loop: %d of %d" %(loop, loops))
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

    checkCommands = alias.values()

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


def checkFVMV(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def checkFVMVE(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFVMV(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       PVM will measure over sense lines (no sense connection to cal bus)

    retVal = True
    
    pvmRng = 1  # 6V range
    
    vstep = 0.0
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM')    # normal preset
    gpib_A3458.write('OFORMAT ASCII')    # results in ascii format
    gpib_A3458.write('END ALWAYS')    # always end on result readback
    gpib_A3458.write('FIXEDZ ON')  # always use 10M input resistance
    #gpib_A3458.write('TRIG HOLD')        # hold trigger until a trigger is issued

    print ("DPS Force Voltage / Measure Voltage check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM to cal force lines (directly on output)
    ThctlConnectDmmForce_O()
    
    # connect DMM through THCTL
    #ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    doSpiWrite(spiCap, [0x2D, 0x00]) # DO NOT Connect force to sense line, we want to keep PVM separated from force lines
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                   # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0140)                    # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)                    # Enable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        #dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0600)                 # Set ADC to 64 averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # connect the sense lines
        if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
            doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
        if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
            doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
        if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
            doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on
                
        for rng in xrange(1, 2):
        
            if rng == 0 :   # -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
            
                gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier, MEASOUT gain = 1.0
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB140)            # Enable DPS, Select 1A range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 1  # 6V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF00FF)         # Set PVM to +/-6V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
            if rng == 1 :   # -2.5V to +6.0V range + 5% over range;
        
                gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier, MEASOUT gain = 1.0
                time.sleep(0.05)

                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA940)            # Enable DPS, Select 0.5A range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 1  # 6V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF00FF)         # Set PVM to +/-6V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (6.300 - vmin) / Vpoints
                
            if rng == 2 :   # -2.5V to +20.0V range + 5% over range; -2.625V -> 0x0E59, +21.0V -> 0xFA67
        
                gpib_A3458.write('FUNC DCV, 100')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)            # Power up Force Amplifier, MEASOUT gain = 0.2
                time.sleep(0.05)

                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)            # Enable DPS, Select 5uA range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 0  # 25V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF01FF)         # Set PVM to +/-25V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (21.0 - vmin) / Vpoints

            strFile = "FVMV_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')
            
            # MV(DPS) is the Measure Voltage of the AD5560
            # MV(PVMA) is the PVM measurement through the AD5560
            # MV(PVMS) is the PVM measurement using the AD5560 bypass switch

            print ("Loop Ch Point    FV      DMM        MV(DPS)    PVM(0)     MV(PVMA)   MV(PVMS)")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point, FV, DMM, MV(DPS), PVM(0), MV(PVMA), MV(PVMS)\n")
                
            hVal = DpsFVtoHex(0.0)                                              # Force ~0V

            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
            time.sleep(1.5)                                                     # long settling time, because 500k / 10k feedback loop
            
            dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0009)                 # Close Force photomos, connect DGS to GND
            time.sleep(0.05)

            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(vmin + (hloop * vstep))

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                if rng == 2 :
                    MVDPS = DpsHextoMV(rval, 1)
                else :
                    MVDPS = DpsHextoMV(rval, 0)
                    
                dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF2700)         # Set ADC to 128 averaging, close NULL switch
                MVDMM = float(gpib_A3458.query('TRIG SGL'))                     # measure with DMM

                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data
    
                MVPVMN = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0700)         # Set ADC to 128 averaging, open NULL switch
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data
    
                MVPVMA = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0180)            # Enable 10k force/sense resistor, disconnect SYS_xxx Guard to Hi-Z
                time.sleep(0.05)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020002)             # Close PVM bypass switch
                time.sleep(0.5)
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data

                MVPVMS = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020000)             # Open PVM bypass switch
                time.sleep(0.5)
                
                dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)            # Enable 10k force/sense resistor, connect SYS_xxx Guard to Hi-Z
                time.sleep(0.05)

                print ("%4d %2d %5d %8.3f %10.6f %10.6f %10.6f %10.6f %10.6f" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM, MVDPS, MVPVMN, MVPVMA, MVPVMS))
                f.write( "%d, %d, %d, %g, %g, %g, %g, %g, %g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM, MVDPS, MVPVMN, MVPVMA, MVPVMS))
                
            hVal = DpsFVtoHex(0.0)                                              # Force ~0V

            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
            time.sleep(1.5)                                                     # long settling time, because 500k / 10k feedback loop
                
            f.close()
            
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        headerDone = 1  # header must have been done now
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM from cal force lines
    ThctlDisconnectDmmForce()
    time.sleep(0.2)

    # disconnect DMM through THCTL
    #ThctlDisconnectDmmForceFromSense()

    return retVal # cmdFVMV


def getControlChannel(strChan):
    if strChan == "VIS72[24]": return "VIS72[40]"
    if strChan == "VIS72[25]": return "VIS72[41]"
    if strChan == "VIS72[26]": return "VIS72[42]"
    if strChan == "VIS72[27]": return "VIS72[43]"
    if strChan == "VIS72[28]": return "VIS72[44]"
    if strChan == "VIS72[29]": return "VIS72[45]"
    if strChan == "VIS72[30]": return "VIS72[46]"
    if strChan == "VIS72[31]": return "VIS72[47]"

    if strChan == "VIS72[32]": return "VIS72[24]"
    if strChan == "VIS72[33]": return "VIS72[25]"
    if strChan == "VIS72[34]": return "VIS72[26]"
    if strChan == "VIS72[35]": return "VIS72[27]"
    if strChan == "VIS72[36]": return "VIS72[28]"
    if strChan == "VIS72[37]": return "VIS72[29]"
    if strChan == "VIS72[38]": return "VIS72[30]"
    if strChan == "VIS72[39]": return "VIS72[31]"

    if strChan == "VIS72[40]": return "VIS72[32]"
    if strChan == "VIS72[41]": return "VIS72[33]"
    if strChan == "VIS72[42]": return "VIS72[34]"
    if strChan == "VIS72[43]": return "VIS72[35]"
    if strChan == "VIS72[44]": return "VIS72[36]"
    if strChan == "VIS72[45]": return "VIS72[37]"
    if strChan == "VIS72[46]": return "VIS72[38]"
    if strChan == "VIS72[47]": return "VIS72[39]"

def cmdFVMVE(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       PVM will measure over sense lines (no sense connection to cal bus)

    retVal = True
    
    pvmRng = 1  # 6V range
    
    vstep = 0.0
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM')    # normal preset
    gpib_A3458.write('OFORMAT ASCII')    # results in ascii format
    gpib_A3458.write('END ALWAYS')    # always end on result readback
    gpib_A3458.write('FIXEDZ ON')  # always use 10M input resistance
    #gpib_A3458.write('TRIG HOLD')        # hold trigger until a trigger is issued

    print ("DPS Force Voltage / Measure Voltage external check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM to cal force lines (directly on output)
    ThctlConnectDmmForce_O()
    
    # connect DMM through THCTL
    #ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    doSpiWrite(spiCap, [0x2D, 0x00]) # DO NOT Connect force to sense line, we want to keep PVM separated from force lines
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        strCChan = getControlChannel(strChan)
        print ("Testing: ", strChan, "Control channel: ", strCChan)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                   # Reset AD5560
        time.sleep(0.5) # reset takes a while
        dispWriteReg(strCChan, "FPGA_RESET_AD5560", 0xFFFF0001)                   # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        dispWriteReg(strCChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0140)                    # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE
        time.sleep(0.05)
        dispWriteReg(strCChan, "AD5560_DPS_REG1", 0xFFFFA940)                    # Enable DPS, Select 500mA range, Enable Meas_out, Meas_out to VSENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)                    # Enable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)
        dispWriteReg(strCChan, "AD5560_DPS_REG2", 0xFFFF0180)                    # Enable 10k force/sense resistor, SYS_xxx open, Guard open
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
        dispWriteReg(strCChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)

        hVal = DpsFVtoHex(5.0)
        dispWriteReg(strCChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value 5V to close the relay
        time.sleep(0.05)

         
        #dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0000)                 # Set ADC to no averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # connect the sense lines
        if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
            doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
        if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
            doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
        if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
            doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on
                
        for rng in xrange(0, 3):
        
            if rng == 0 :   # -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
            
                gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier, MEASOUT gain = 1.0
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB140)            # Enable DPS, Select 1A range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 1  # 6V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF00FF)         # Set PVM to +/-6V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
            if rng == 1 :   # -2.5V to +6.0V range + 5% over range;
        
                gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier, MEASOUT gain = 1.0
                time.sleep(0.05)

                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA940)            # Enable DPS, Select 0.5A range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 1  # 6V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF00FF)         # Set PVM to +/-6V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (6.300 - vmin) / Vpoints
                
            if rng == 2 :   # -2.5V to +20.0V range + 5% over range; -2.625V -> 0x0E59, +21.0V -> 0xFA67
        
                gpib_A3458.write('FUNC DCV, 100')                                # Set correct voltage range
        
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)            # Power up Force Amplifier, MEASOUT gain = 0.2
                time.sleep(0.05)

                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)            # Enable DPS, Select 5uA range
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
                time.sleep(0.05)
                
                pvmRng = 0  # 25V range
                dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x01FF01FF)         # Set PVM to +/-25V range, 1ms settling delay
                time.sleep(0.05)
                
                vmin  = -2.625
                vstep = (21.0 - vmin) / Vpoints

            strFile = "FVMVE_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')
            
            # MV(DPS) is the Measure Voltage of the AD5560
            # MV(PVMA) is the PVM measurement through the AD5560
            # MV(PVMS) is the PVM measurement using the AD5560 bypass switch

            print ("Loop Ch Point    FV      DMM        MV(DPS)    PVM(0)     MV(PVMA)   MV(PVMS)")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point, FV, DMM, MV(DPS), PVM(0), MV(PVMA), MV(PVMS)\n")
                
            hVal = DpsFVtoHex(0.0)                                              # Force ~0V

            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
            time.sleep(1.5)                                                     # long settling time, because 500k / 10k feedback loop
            
            dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0009)                 # Close Force photomos, connect DGS to GND
            time.sleep(0.05)

            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(vmin + (hloop * vstep))

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                if rng == 2 :
                    MVDPS = DpsHextoMV(rval, 1)
                else :
                    MVDPS = DpsHextoMV(rval, 0)
                    
                dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF2700)         # Set ADC to 128 averaging, close NULL switch
                MVDMM = float(gpib_A3458.query('TRIG SGL'))                     # measure with DMM

                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data
    
                MVPVMN = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0700)         # Set ADC to 128 averaging, open NULL switch
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data
    
                MVPVMA = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0180)            # Enable 10k force/sense resistor, disconnect SYS_xxx Guard to Hi-Z
                time.sleep(0.05)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020002)             # Close PVM bypass switch
                time.sleep(0.5)
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)          # Start PVM measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "PVM_LOOP_DATA")                    # read PVM raw data

                MVPVMS = PvmHextoMV(rval, pvmRng)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020000)             # Open PVM bypass switch
                time.sleep(0.5)
                
                dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)            # Enable 10k force/sense resistor, connect SYS_xxx Guard to Hi-Z
                time.sleep(0.05)

                print ("%4d %2d %5d %8.3f %10.6f %10.6f %10.6f %10.6f %10.6f" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM, MVDPS, MVPVMN, MVPVMA, MVPVMS))
                f.write( "%d, %d, %d, %g, %g, %g, %g, %g, %g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM, MVDPS, MVPVMN, MVPVMA, MVPVMS))
                
            hVal = DpsFVtoHex(0.0)                                              # Force ~0V

            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
            time.sleep(1.5)                                                     # long settling time, because 500k / 10k feedback loop
                
            f.close()
            
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
        time.sleep(0.1)                                                     # settling time
        dispWriteReg(strCChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x000D0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        headerDone = 1  # header must have been done now
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)
        dispWriteReg(strCChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        dispWriteReg(strCChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        dispWriteReg(strCChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM from cal force lines
    ThctlDisconnectDmmForce()
    time.sleep(0.2)

    # disconnect DMM through THCTL
    #ThctlDisconnectDmmForceFromSense()

    return retVal # cmdFVMV extern


def checkFVMI(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def checkFVMI0(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def checkFVMI20(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst

def checkFVMIXX(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFVMI(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       DPS will sense on cal bus

    retVal = True
    
    vstep = 0.0
    
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM') # normal preset
    gpib_A3458.write('OFORMAT ASCII')   # results in ascii format
    gpib_A3458.write('END ALWAYS')  # always end on result readback
    gpib_A3458.write('TRIG HOLD')       # hold trigger until a trigger is issued
    
    gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range

    print ("DPS Force Voltage / Measure Current check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM force lines to cal sense lines through THCTL
    ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    calRes = 1
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)             # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

#        for rng in xrange(0, 7):
        for rng in xrange(0, 1): # Only range 5uA for leakage test
        
            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)            # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            if rng == 0 :   #  5uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2B, 0x01])                            # 499k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0102)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 499e3  # theoretically
                
            if rng == 1 :   #  25uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2A, 0x01])                         # 100k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 100e3  # theoretically
                
            if rng == 2 :   #  250uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x29, 0x01])                         # 10k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 10e3  # theoretically

            if rng == 3 :   #  2.5mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x28, 0x01])                         # 1k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 1e3  # theoretically

            if rng == 4 :   #  25mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x27, 0x01])                         # 100E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 100  # theoretically

            if rng == 5 :   #  0.5A range -0.1V to +0.5V range + 5% over range; -0.105V, +0.525
        
                doSpiWrite(spiCap, [0x26, 0x01])                         # 1E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.105
                vstep = (0.525 - vmin) / Vpoints

                calRes = 1  # theoretically
                
            if rng == 6 :   #  1A range -0.05V to +0.5V range + 5% over range; -0.0525V, +0.525
        
                doSpiWrite(spiCap, [0x25, 0x01])                            # 0.5E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)        # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.0525
                vstep = (0.525 - vmin) / Vpoints

                calRes = 0.5  # theoretically
                
            # connect the sense lines
            if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
                doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
            if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
            if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
                doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

            strFile = "FVMI_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')

            # FV = forced voltage
            # DMM_K = Measure voltage of 3458A using relay in cal circuit -> current with ideal resistor
            # MI_K = Measure current AD5560 using relay in cal circuit
            # DMM_P = Measure voltage of 3458A using photomos in cal circuit
            # MI_P = Measure current AD5560 using photomos in cal circuit -> current with ideal resistor

            print ("Loop Chan  Pt  FV       DMM_K        MI_K         DMM_P        MI_P")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point,  FV,         DMM_K,        MI_K,    DMM_P,     MI_P\n")
                
                
            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)               # Close Force relay
                time.sleep(0.05)

                hVal = DpsFVtoHex(vmin + (hloop * vstep))

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_K = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                MVDMM_K /= calRes

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_K = DpsHextoMV(rval, 1)
                MIDPS_K = DpsHextoMI(rval, 20, rng)
                
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0008)             # Open Force relay, close photomos
                time.sleep(0.05)

                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_P = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                MVDMM_P /= calRes

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MIDPS_P = DpsHextoMI(rval, 20, rng)
                
                print ("%4d  %2d  %2d   %6.3f%13.6g%13.6g%13.6g%13.6g" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                
                #raw_input("Press Enter to continue...")

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time

            # always switch off all resistors
            doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
            doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
            doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
            doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
            doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
            doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
            doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
            f.close()
            
        headerDone = 1  # header must have been done now
        
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))               # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                # Power down Force Amplifier
        time.sleep(0.05)
        
        # disconnect the sense lines
        doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
        doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
        doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForceFromSense()    
    
    return retVal #cmdFVMI


def cmdFVMIXX(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       DPS will sense on cal bus

    retVal = True
    
    vstep = 0.0
    
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM')    # normal preset
    gpib_A3458.write('OFORMAT ASCII')    # results in ascii format
    gpib_A3458.write('END ALWAYS')    # always end on result readback
    gpib_A3458.write('TRIG HOLD')        # hold trigger until a trigger is issued
    
    gpib_A3458.write('FUNC DCV, 100')                                # Set correct voltage range

    print ("DPS Force Voltage / Measure Current check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM force lines to cal sense lines through THCTL
    ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    calRes = 1
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        #strChan will be the leakage measure channel with external 10MOhm load
        #strChan1 will be the disruptor channel with internal 499k load
        strChan = "VIS72[%d]" % int(argNum)
        strChan1 = "VIS72[%d]" % (int(argNum)+1)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
        dispWriteReg(strChan1, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        dispWriteReg(strChan1, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0180)                # Enable 10k force/sense resistor, SYS_xxx open, Guard open
        time.sleep(0.05)
        dispWriteReg(strChan1, "AD5560_DPS_REG2", 0xFFFF8080)                # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
        dispWriteReg(strChan1, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)             # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)
        dispWriteReg(strChan1, "DPS_MEASURE_CONFIG", 0xFFFF0700)             # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

#        for rng in xrange(0, 7):
        for rng in xrange(0, 1): # Only range 5uA for leakage test
        
            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)            # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            if rng == 0 :   #  5uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2B, 0x01])                            # 499k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
                dispWriteReg(strChan1, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)
#                dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF8120)        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
#                dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF8920)        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
                dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF9120)        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0102)      # Set ADC to +/-10V range
                time.sleep(0.05)
                dispWriteReg(strChan1, "DPS_SETTLING_DELAY", 0xFFFF0102)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.5
##                vstep = (2.625 - vmin) / Vpoints
                vstep = (20 - vmin) / Vpoints
                
                calRes = 499e3  # theoretically
                
            if rng == 1 :   #  25uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2A, 0x01])                         # 100k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 100e3  # theoretically
                
            if rng == 2 :   #  250uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x29, 0x01])                         # 10k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 10e3  # theoretically

            if rng == 3 :   #  2.5mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x28, 0x01])                         # 1k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 1e3  # theoretically

            if rng == 4 :   #  25mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x27, 0x01])                         # 100E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 100  # theoretically

            if rng == 5 :   #  0.5A range -0.1V to +0.5V range + 5% over range; -0.105V, +0.525
        
                doSpiWrite(spiCap, [0x26, 0x01])                         # 1E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.105
                vstep = (0.525 - vmin) / Vpoints

                calRes = 1  # theoretically
                
            if rng == 6 :   #  1A range -0.05V to +0.5V range + 5% over range; -0.0525V, +0.525
        
                doSpiWrite(spiCap, [0x25, 0x01])                            # 0.5E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)        # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.0525
                vstep = (0.525 - vmin) / Vpoints

                calRes = 0.5  # theoretically
                
            # connect the sense lines
            if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
                doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
            if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
            if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
                doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

            strFile = "FVMIXX_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')

            # FV = forced voltage
            # DMM_K = Measure voltage of 3458A using relay in cal circuit -> current with ideal resistor
            # MI_K = Measure current AD5560 using relay in cal circuit
            # DMM_P = Measure voltage of 3458A using photomos in cal circuit
            # MI_P = Measure current AD5560 using photomos in cal circuit -> current with ideal resistor

            print ("Loop Chan  Pt  FV       DMM_0        MI_min         MI_r        MI_max")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point,  FV,         DMM_0,        MI_min,    MI_r,     MI_max\n")
                
                
            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay, disconnect DGS from GND
                time.sleep(0.05)
                dispWriteReg(strChan1, "SWITCH_CONTROL", 0xFFFF0008)            # Close Force photomos
                time.sleep(0.05)

                # measure on ramp Disrupt on -2.5V
                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                hVal = DpsFVtoHex(-2.5)
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                #raw_input("-2.5V test Press Enter to continue...")
                
                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_K = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                MVDMM_K /= calRes

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_K = DpsHextoMV(rval, 1)
                MIDPS_K = DpsHextoMI(rval, 20, rng)
                

                # force both channels with the same value
                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                #raw_input("== test Press Enter to continue...")

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MVDMM_P = DpsHextoMI(rval, 20, rng) #misuse MVDMM_P for second measurement



                # measure on ramp Disrupt on 20V
                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                hVal = DpsFVtoHex(20.0)
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                #raw_input("20V test Press Enter to continue...")

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MIDPS_P = DpsHextoMI(rval, 20, rng)
                
                print ("%4d  %2d  %2d   %6.3f%13.6g%13.6g%13.6g%13.6g" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                
                #raw_input("Press Enter to continue...")

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time









            for eenloop in xrange(0, 100):
                # measure on ramp Disrupt on 20V
                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                hVal = DpsFVtoHex(20.0)
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                #raw_input("20V test Press Enter to continue...")

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MIDPS_P = DpsHextoMI(rval, 20, rng)
                
                print ("%4d  %2d  %2d   %6.3f%13.6g%13.6g%13.6g%13.6g" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                
                #raw_input("Press Enter to continue...")

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                time.sleep(10) #settling time







            # always switch off all resistors
            doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
            doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
            doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
            doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
            doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
            doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
            doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
            f.close()
            
        headerDone = 1  # header must have been done now
        
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))               # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                # Power down Force Amplifier
        time.sleep(0.05)
        
        # disconnect the sense lines
        doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
        doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
        doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForceFromSense()    
    
    return retVal


def checkFVMISM(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFVMISM(argLst):
    global spiPortSetup

    # note: SourceMeter will force a voltage on the cal bus.
    #       DPS will sense on cal bus

    retVal = True
    
    vstep = 0.0
    
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1


    print ("Cal PhotoMos leakage check")
    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
    #raw_input("Press Enter to continue...")
    
    # open the GPIB port to the Keithley 2400
    gpib_K2400.open(0, 11, 0, gpib_K2400.T10s, 1, gpib_K2400.REOS | gpib_K2400.XEOS)

    # throw a reset and give it time to reset
    gpib_K2400.write(':SYST:PRES')
    time.sleep(0.6)

    # some known working setup values
    gpib_K2400.write(':FORM:DATA ASC')                              # results in ascii format
    gpib_K2400.write(':FORM:ELEM CURR')                             # we are only interested in current readings. Not voltage, date, etc.
    gpib_K2400.write(':SOUR:VOLT:MODE FIX')                         # No Autorange 
    gpib_K2400.write(':SOUR:VOLT:RANG 20')                          # 20V Range
    gpib_K2400.write(':SENS:CURR:DC:PROT:LEV MAX')                  # max I clamps
    gpib_K2400.write(':SYST:RSEN ON')                               # 4-Wire sensing of voltage

    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM and K2400 through THCTL
    ThctlConnectDmmForce_R()       # for current connect K2400 through relays
    ThctlConnectDmmSense()          # for K2400 4-wire sense
    
    # connect cal bus to dmm
    ConnectSystemCalbus()

    doSpiWrite(spiCap, [0x24, 0x01]) # Connect SouceMeter to cal bus force lines
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    doSpiWrite(spiCap, [0x2D, 0x01]) # Connect force to sense line without load resistor
    time.sleep(0.5) # relay takes a while


#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    calRes = 1
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        gpib_K2400.write(':OUTP ON')
        time.sleep(5) # Keithley takes a while
        print ("Keithley on")
      
        #strChan will be the leakage measure channel with external 10MOhm load
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0180)                # Enable 10k force/sense resistor, SYS_xxx open, Guard open
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)             # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

#        for rng in xrange(0, 7):
        for rng in xrange(0, 1): # Only range 5uA for leakage test
        
            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)            # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            if rng == 0 :   #  5uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2B, 0x01])                            # 499k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0102)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.5
##                vstep = (2.625 - vmin) / Vpoints
                vstep = (20 - vmin) / Vpoints
                
                calRes = 499e3  # theoretically
                
            if rng == 1 :   #  25uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2A, 0x01])                         # 100k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 100e3  # theoretically
                
            if rng == 2 :   #  250uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x29, 0x01])                         # 10k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 10e3  # theoretically

            if rng == 3 :   #  2.5mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x28, 0x01])                         # 1k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 1e3  # theoretically

            if rng == 4 :   #  25mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x27, 0x01])                         # 100E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 100  # theoretically

            if rng == 5 :   #  0.5A range -0.1V to +0.5V range + 5% over range; -0.105V, +0.525
        
                doSpiWrite(spiCap, [0x26, 0x01])                         # 1E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.105
                vstep = (0.525 - vmin) / Vpoints

                calRes = 1  # theoretically
                
            if rng == 6 :   #  1A range -0.05V to +0.5V range + 5% over range; -0.0525V, +0.525
        
                doSpiWrite(spiCap, [0x25, 0x01])                            # 0.5E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)        # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.0525
                vstep = (0.525 - vmin) / Vpoints

                calRes = 0.5  # theoretically
                
            # connect the sense lines
            if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
                doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
            if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
            if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
                doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

            strFile = "FVMISM_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')

            # FV = forced voltage
            # DMM_K = Measure voltage of 3458A using relay in cal circuit -> current with ideal resistor
            # MI_K = Measure current AD5560 using relay in cal circuit
            # DMM_P = Measure voltage of 3458A using photomos in cal circuit
            # MI_P = Measure current AD5560 using photomos in cal circuit -> current with ideal resistor

            print ("Loop Chan  Pt  FV       DMM_0        MI_min         MI_r        MI_max")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point,  FV,         DMM_0,        MI_min,    MI_r,     MI_max\n")
                
                
            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0001)             # Open Force photomos, connect DGS to ground
                time.sleep(0.05)

                # measure on ramp Disrupt on -2.5V
                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                
                # force -2.5V on SourceMeter
                gpib_K2400.write(':SOUR:VOLT:LEV:IMM:AMPL -2.5')                # set output voltage
                time.sleep(0.1)                                                 # settling time
                
                #raw_input("-2.5V test Press Enter to continue...")
                
                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_K = DpsHextoMV(rval, 1)
                MIDPS_K = DpsHextoMI(rval, 20, rng)
                
                # force both channels with the same value
                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                
                # force FV on SourceMeter
                gpib_K2400.write(':SOUR:VOLT:LEV:IMM:AMPL ' + str(vmin + (hloop * vstep)))   # set output voltage

                time.sleep(0.1)                                                 # settling time
                #raw_input("== test Press Enter to continue...")

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MVDMM_P = DpsHextoMI(rval, 20, rng) #misuse MVDMM_P for second measurement

                MVDMM_K = float(gpib_K2400.query(':MEAS:CURR:DC?'))              # measure zero error with Keithley 2400

                # measure on ramp Disrupt on 20V
                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value

                # force +20V on SourceMeter
                gpib_K2400.write(':SOUR:VOLT:LEV:IMM:AMPL 20.0')                # set output voltage
                time.sleep(0.1)                                                 # settling time
                #raw_input("20V test Press Enter to continue...")

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MIDPS_P = DpsHextoMI(rval, 20, rng)
                
                print ("%4d  %2d  %2d   %6.3f%13.6g%13.6g%13.6g%13.6g" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                
                #raw_input("Press Enter to continue...")

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                

            # always switch off all resistors
            doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
            doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
            doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
            doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
            doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
            doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
            doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
            f.close()
            
        gpib_K2400.write(':OUTP OFF')
        time.sleep(5) # Keithley takes a while
        print ("Keithley off")
                
        headerDone = 1  # header must have been done now
        
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))               # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                # Power down Force Amplifier
        time.sleep(0.05)
        
        # disconnect the sense lines
        doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
        doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
        doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForceFromSense()    
    
    return retVal


def cmdFVMI0(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       DPS will sense on cal bus

    retVal = True
    
    vstep = 0.0
    
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM')    # normal preset
    gpib_A3458.write('OFORMAT ASCII')    # results in ascii format
    gpib_A3458.write('END ALWAYS')    # always end on result readback
    gpib_A3458.write('TRIG HOLD')        # hold trigger until a trigger is issued
    
    gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range

    print ("DPS Force Voltage / Measure Current with others 0.0V check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM force lines to cal sense lines through THCTL
    ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    calRes = 1
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
# leakage addition: Other channels to 0.0V
        for cloop in xrange(24, 48):
            strChan1 = "VIS72[%d]" % cloop
            if strChan <> strChan1 :
                print (strChan, strChan1)

                dispWriteReg(strChan1, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
                time.sleep(0.5) # reset takes a while
                
                dispWriteReg(strChan1, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
                time.sleep(0.05)
                
                dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)
           
                dispWriteReg(strChan1, "AD5560_DPS_REG2", 0xFFFF0180)                # Enable 10k force/sense resistor, SYS_xxx open, Guard open
                time.sleep(0.05)
        
                dispWriteReg(strChan1, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
                time.sleep(0.05)
                
                hVal = DpsFVtoHex(0.0)
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.05)
# End leakage addition: Other channels to 0.0V

        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)             # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

# leakage addition: Other channels to 0.0V
        for cloop in xrange(24, 48):
            strChan1 = "VIS72[%d]" % cloop
            if strChan <> strChan1 :
                print (strChan, strChan1)
                
                dispWriteReg(strChan1, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
                time.sleep(0.05)
                
                dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)
           
                dispWriteReg(strChan1, "AD5560_DPS_REG2", 0xFFFF0180)                # Enable 10k force/sense resistor, SYS_xxx open, Guard open
                time.sleep(0.05)
        
                dispWriteReg(strChan1, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
                time.sleep(0.05)
                
                hVal = DpsFVtoHex(0.0)
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.05)
# End leakage addition: Other channels to 0.0V

#        for rng in xrange(0, 7):
        for rng in xrange(0, 1): # Only range 5uA for leakage test
        
            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)            # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            if rng == 0 :   #  5uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2B, 0x01])                            # 499k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0102)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 499e3  # theoretically
                
            if rng == 1 :   #  25uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2A, 0x01])                         # 100k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 100e3  # theoretically
                
            if rng == 2 :   #  250uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x29, 0x01])                         # 10k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 10e3  # theoretically

            if rng == 3 :   #  2.5mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x28, 0x01])                         # 1k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 1e3  # theoretically

            if rng == 4 :   #  25mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x27, 0x01])                         # 100E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 100  # theoretically

            if rng == 5 :   #  0.5A range -0.1V to +0.5V range + 5% over range; -0.105V, +0.525
        
                doSpiWrite(spiCap, [0x26, 0x01])                         # 1E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.105
                vstep = (0.525 - vmin) / Vpoints

                calRes = 1  # theoretically
                
            if rng == 6 :   #  1A range -0.05V to +0.5V range + 5% over range; -0.0525V, +0.525
        
                doSpiWrite(spiCap, [0x25, 0x01])                            # 0.5E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)        # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.0525
                vstep = (0.525 - vmin) / Vpoints

                calRes = 0.5  # theoretically
                
            # connect the sense lines
            if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
                doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
            if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
            if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
                doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

            strFile = "FVMI0_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')

            # FV = forced voltage
            # DMM_K = Measure voltage of 3458A using relay in cal circuit -> current with ideal resistor
            # MI_K = Measure current AD5560 using relay in cal circuit
            # DMM_P = Measure voltage of 3458A using photomos in cal circuit
            # MI_P = Measure current AD5560 using photomos in cal circuit -> current with ideal resistor

            print ("Loop Chan  Pt  FV       DMM_K        MI_K         DMM_P        MI_P")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point,  FV,         DMM_K,        MI_K,    DMM_P,     MI_P\n")
                
                
            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)               # Close Force relay
                time.sleep(0.05)

                hVal = DpsFVtoHex(vmin + (hloop * vstep))

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_K = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                MVDMM_K /= calRes

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_K = DpsHextoMV(rval, 1)
                MIDPS_K = DpsHextoMI(rval, 20, rng)
                
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0008)             # Open Force relay, close photomos
                time.sleep(0.05)

                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_P = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                MVDMM_P /= calRes

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MIDPS_P = DpsHextoMI(rval, 20, rng)
                
                print ("%4d  %2d  %2d   %6.3f%13.6g%13.6g%13.6g%13.6g" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                
                #raw_input("Press Enter to continue...")

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time

            # always switch off all resistors
            doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
            doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
            doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
            doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
            doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
            doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
            doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
            f.close()
            
        headerDone = 1  # header must have been done now
        
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))               # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                # Power down Force Amplifier
        time.sleep(0.05)
        
        # disconnect the sense lines
        doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
        doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
        doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForceFromSense()    
    
    return retVal


def cmdFVMI20(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       DPS will sense on cal bus

    retVal = True
    
    vstep = 0.0
    
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM')    # normal preset
    gpib_A3458.write('OFORMAT ASCII')    # results in ascii format
    gpib_A3458.write('END ALWAYS')    # always end on result readback
    gpib_A3458.write('TRIG HOLD')        # hold trigger until a trigger is issued
    
    gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range

    print ("DPS Force Voltage / Measure Current with others 20V check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM force lines to cal sense lines through THCTL
    ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    calRes = 1
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
# leakage addition Other channels to 20.0V
        for cloop in xrange(24, 48):
            strChan1 = "VIS72[%d]" % cloop
            if strChan <> strChan1 :
                print (strChan, strChan1)

                dispWriteReg(strChan1, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
                time.sleep(0.5) # reset takes a while
                
                dispWriteReg(strChan1, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
                time.sleep(0.05)
                
                dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)
           
                dispWriteReg(strChan1, "AD5560_DPS_REG2", 0xFFFF0180)                # Enable 10k force/sense resistor, SYS_xxx open, Guard open
                time.sleep(0.05)
        
                dispWriteReg(strChan1, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
                time.sleep(0.05)
                
                hVal = DpsFVtoHex(20.0)
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.05)
# End leakage addition: Other channels to 20.0V

        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)             # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

# leakage addition: Other channels to 20.0V
        for cloop in xrange(24, 48):
            strChan1 = "VIS72[%d]" % cloop
            if strChan <> strChan1 :
                print (strChan, strChan1)
                
                dispWriteReg(strChan1, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
                time.sleep(0.05)
                
                dispWriteReg(strChan1, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)
           
                dispWriteReg(strChan1, "AD5560_DPS_REG2", 0xFFFF0180)                # Enable 10k force/sense resistor, SYS_xxx open, Guard open
                time.sleep(0.05)
        
                dispWriteReg(strChan1, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
                time.sleep(0.05)
                
                hVal = DpsFVtoHex(20.0)
                dispWriteReg(strChan1, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.05)
# End leakage addition: Other channels to 20.0V


#        for rng in xrange(0, 7):
        for rng in xrange(0, 1): # Only range 5uA for leakage test
        
            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)            # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            if rng == 0 :   #  5uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2B, 0x01])                            # 499k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0102)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 499e3  # theoretically
                
            if rng == 1 :   #  25uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2A, 0x01])                         # 100k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints
                
                calRes = 100e3  # theoretically
                
            if rng == 2 :   #  250uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x29, 0x01])                         # 10k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 10e3  # theoretically

            if rng == 3 :   #  2.5mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x28, 0x01])                         # 1k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 1e3  # theoretically

            if rng == 4 :   #  25mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x27, 0x01])                         # 100E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -2.625
                vstep = (2.625 - vmin) / Vpoints

                calRes = 100  # theoretically

            if rng == 5 :   #  0.5A range -0.1V to +0.5V range + 5% over range; -0.105V, +0.525
        
                doSpiWrite(spiCap, [0x26, 0x01])                         # 1E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.105
                vstep = (0.525 - vmin) / Vpoints

                calRes = 1  # theoretically
                
            if rng == 6 :   #  1A range -0.05V to +0.5V range + 5% over range; -0.0525V, +0.525
        
                doSpiWrite(spiCap, [0x25, 0x01])                            # 0.5E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)        # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                vmin  = -0.0525
                vstep = (0.525 - vmin) / Vpoints

                calRes = 0.5  # theoretically
                
            # connect the sense lines
            if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
                doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
            if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
            if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
                doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

            strFile = "FVMI20_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')

            # FV = forced voltage
            # DMM_K = Measure voltage of 3458A using relay in cal circuit -> current with ideal resistor
            # MI_K = Measure current AD5560 using relay in cal circuit
            # DMM_P = Measure voltage of 3458A using photomos in cal circuit
            # MI_P = Measure current AD5560 using photomos in cal circuit -> current with ideal resistor

            print ("Loop Chan  Pt  FV       DMM_K        MI_K         DMM_P        MI_P")
            
            if headerDone == 0:
                f.write ("Loop, Chan, Point,  FV,         DMM_K,        MI_K,    DMM_P,     MI_P\n")
                
                
            for hloop in xrange(0, (Vpoints + 1)):
            
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)               # Close Force relay
                time.sleep(0.05)

                hVal = DpsFVtoHex(vmin + (hloop * vstep))

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_K = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                MVDMM_K /= calRes

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_K = DpsHextoMV(rval, 1)
                MIDPS_K = DpsHextoMI(rval, 20, rng)
                
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0008)             # Open Force relay, close photomos
                time.sleep(0.05)

                hVal = DpsFVtoHex(vmin + (hloop * vstep))
                
                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time

                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_P = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                MVDMM_P /= calRes

                dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
                time.sleep(0.2)                                                 # wait for measurement

                rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
    
                #MIDPS_P = DpsHextoMV(rval,0)
                MIDPS_P = DpsHextoMI(rval, 20, rng)
                
                print ("%4d  %2d  %2d   %6.3f%13.6g%13.6g%13.6g%13.6g" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                
                #raw_input("Press Enter to continue...")

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
                time.sleep(0.1) #settling time

            # always switch off all resistors
            doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
            doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
            doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
            doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
            doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
            doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
            doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
            f.close()
            
        headerDone = 1  # header must have been done now
        
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))               # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                # Power down Force Amplifier
        time.sleep(0.05)
        
        # disconnect the sense lines
        doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
        doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
        doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForceFromSense()    
    
    return retVal


def checkICLAMPS(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdICLAMPS(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       DPS will sense on cal bus

    retVal = True
    
    vstep = 0.0
    
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM') # normal preset
    gpib_A3458.write('OFORMAT ASCII')   # results in ascii format
    gpib_A3458.write('END ALWAYS')  # always end on result readback
    gpib_A3458.write('TRIG HOLD')       # hold trigger until a trigger is issued
    
    gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range

    print ("DPS Current clamps check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # switch off all cal resistors
    doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
    doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
    doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
    doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
    doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
    doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
    doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
    # connect DMM force lines to cal sense lines through THCTL
    ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    calRes = 1
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                # Power up Force Amplifier, MEASOUT gain = 1.0, MI gain to 20
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
   
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                # Enable 10k force/sense resistor, SYS_xxx closed, Guard to DGS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        for rng in xrange(0, 7):
        
            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)            # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            if rng == 0 :   #  5uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2B, 0x01])                            # 499k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)        # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0102)      # Set ADC to +/-10V range
                time.sleep(0.05)

                calRes = 499e3  # theoretically
                
                # voltages over the cal resistor at max current + 5%
                vNeg  = calRes * (-5e-6) * 1.05;
                vPos  = calRes * (5e-6) * 1.05;
                
                iNegMax  = -5e-6 * 1.10    # 10% over range
                iNegStep = (0 - iNegMax) / Vpoints
                
                iPosMax  = 5e-6 * 1.10    # 10% over range
                iPosStep = (iPosMax - 0) / Vpoints
                
            if rng == 1 :   #  25uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x2A, 0x01])                         # 100k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)        # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                calRes = 100e3  # theoretically
                
                # voltages over the cal resistor at max current + 5%
                vNeg  = calRes * (-25e-6) * 1.05;
                vPos  = calRes * (25e-6) * 1.05;
                
                iNegMax  = -25e-6 * 1.10    # 10% over range
                iNegStep = (0 - iNegMax) / Vpoints
                
                iPosMax  = 25e-6 * 1.10    # 10% over range
                iPosStep = (iPosMax - 0) / Vpoints
                
            if rng == 2 :   #  250uA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x29, 0x01])                         # 10k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)        # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                calRes = 10e3  # theoretically
                
                # voltages over the cal resistor at max current + 5%
                vNeg  = calRes * (-250e-6) * 1.05;
                vPos  = calRes * (250e-6) * 1.05;
                
                iNegMax  = -250e-6 * 1.10    # 10% over range
                iNegStep = (0 - iNegMax) / Vpoints
                
                iPosMax  = 250e-6 * 1.10    # 10% over range
                iPosStep = (iPosMax - 0) / Vpoints

            if rng == 3 :   #  2.5mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x28, 0x01])                         # 1k on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)        # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                calRes = 1e3  # theoretically
                
                # voltages over the cal resistor at max current + 5%
                vNeg  = calRes * (-2.5e-3) * 1.05;
                vPos  = calRes * (2.5e-3) * 1.05;
                
                iNegMax  = -2.5e-3 * 1.10    # 10% over range
                iNegStep = (0 - iNegMax) / Vpoints
                
                iPosMax  = 2.5e-3 * 1.10    # 10% over range
                iPosStep = (iPosMax - 0) / Vpoints

            if rng == 4 :   #  25mA range -2.5V to +2.5V range + 5% over range; -2.625V -> 0x0E59, +2.625V -> 0x42CF
        
                doSpiWrite(spiCap, [0x27, 0x01])                         # 100E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)        # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                calRes = 100.0  # theoretically

                # voltages over the cal resistor at max current + 5%
                vNeg  = calRes * (-25e-3) * 1.05;
                vPos  = calRes * (25e-3) * 1.05;
                
                iNegMax  = -25e-3 * 1.10    # 10% over range
                iNegStep = (0 - iNegMax) / Vpoints
                
                iPosMax  = 25e-3 * 1.10    # 10% over range
                iPosStep = (iPosMax - 0) / Vpoints

            if rng == 5 :   #  0.5A range -0.1V to +0.5V range + 5% over range; -0.105V, +0.525
        
                doSpiWrite(spiCap, [0x26, 0x01])                         # 1E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)        # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                calRes = 1.0  # theoretically
                
                # voltages over the cal resistor at max current + 5%
                vNeg  = calRes * (-100e-3) * 1.05;
                vPos  = calRes * (500e-3) * 1.05;
                
                iNegMax  = -100e-3 * 1.10    # 10% over range
                iNegStep = (0 - iNegMax) / Vpoints
                
                iPosMax  = 500e-3 * 1.10    # 10% over range
                iPosStep = (iPosMax - 0) / Vpoints

            if rng == 6 :   #  1A range -0.05V to +0.5V range + 5% over range; -0.0525V, +0.525
        
                doSpiWrite(spiCap, [0x25, 0x01])                            # 0.5E on
                time.sleep(0.5)                                             # relay takes a while
                
                dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
                time.sleep(0.05)
        
                dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)        # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
                time.sleep(0.05)

                dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
                time.sleep(0.05)

                calRes = 0.5  # theoretically
                
                # voltages over the cal resistor at max current + 5%
                vNeg  = calRes * (-100e-3) * 1.05;
                vPos  = calRes * (1000e-3) * 1.05;
                
                iNegMax  = -100e-3 * 1.10    # 10% over range
                iNegStep = (0 - iNegMax) / Vpoints
                
                iPosMax  = 1000e-3 * 1.10    # 10% over range
                iPosStep = (iPosMax - 0) / Vpoints
                
            # connect the sense lines
            if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
                doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
            if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
            if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
                doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

            strFile = "ICL_R%d_%s.csv" % (rng, strTod)
            f = open(strFile, 'a')

            # Clamp = Clamp current
            # DMM_VB = Measure voltage of 3458A Before clamps are on
            # DMM_VA = Measure voltage of 3458A After clamps are on
            # ICLAMP = Clamped current (if cal resistor has no error
            # CB Clamp state before clamping
            # CA Clamp state after clamping

            print ("Loop Chan  Pt  Clamp      DMM_VB       DMM_VA       ICLAMP       CB CA")
            
            if headerDone == 0:
                f.write ("Loop,Chan, Pt, Clamp,     DMM_VB,      DMM_VA,       ICLAMP,       CA, CB\n")
                
            # negative clamps 
            for hloop in xrange(0, (Vpoints + 1)):
              
                clBefore = 0
                clAfter = 0
            
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "AD5560_CLL_DAC_X1", 0x0000)              # Max Clamp value, because cannot disable clamps
                time.sleep(0.05)
                dispWriteReg(strChan, "AD5560_CLH_DAC_X1", 0xFFFF)              # Max Clamp value, because cannot disable clamps
                time.sleep(0.05)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00040004)             # Close Force relay
                time.sleep(0.05)

                hVal = DpsFVtoHex(vNeg)                                         # Set voltage for max current

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                
                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_B = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                
                dispWriteReg(strChan, "READ_HW_REGISTER", 0x07FF0510)              # Directly ready from AD5560
                time.sleep(0.05)

                rval = dispReadReg(strChan, "AD5560_ALARM_STATUS_CLEAR")        # read and clear alarms
                if ((rval & 0x0100) == 0x0000) : clBefore = 1
                #print ("%#0.8x" % rval)

                hVal = DpsICLtoHex(iNegMax + (hloop * iNegStep), 20, rng)      # calculate hex code for pos IClamp
                
                dispWriteReg(strChan, "AD5560_CLL_DAC_X1", int(hVal))           # Write clamp value
                time.sleep(0.1)                                                 # settling time
                
                MVDMM_A = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM

                dispWriteReg(strChan, "READ_HW_REGISTER", 0x07FF0510)              # Directly ready from AD5560
                time.sleep(0.05)

                rval = dispReadReg(strChan, "AD5560_ALARM_STATUS_CLEAR")        # read and clear alarms
                if ((rval & 0x0100) == 0x0000) : clAfter = 1
                #print ("%#0.8x" % rval)

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V to cool resistor

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                print ("%4d  %2d  %2d   %9.3g%13.6g%13.6g%13.6g %2d %2d" % (loop, int(argNum), hloop, (iNegMax + (hloop * iNegStep)), MVDMM_B, MVDMM_A, MVDMM_A / calRes, clBefore, clAfter))
                f.write( "%4d,  %2d,   %2d,     %13.6g,%13.6g,%13.6g,%13.6g,%2d,%2d\n" % (loop, int(argNum), hloop, (iNegMax - (hloop * iNegStep)), MVDMM_B, MVDMM_A, MVDMM_A / calRes, clBefore, clAfter))
                
            # positive clamps 
            for hloop in xrange(0, (Vpoints + 1)):
            
                clBefore = 0
                clAfter = 0
            
                hVal = DpsFVtoHex(0.0)                                          # Force ~0V

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                dispWriteReg(strChan, "AD5560_CLL_DAC_X1", 0x0000)              # Max Clamp value, because cannot disable clamps
                time.sleep(0.05)
                dispWriteReg(strChan, "AD5560_CLH_DAC_X1", 0xFFFF)              # Max Clamp value, because cannot disable clamps
                time.sleep(0.05)
                
                dispWriteReg(strChan, "SWITCH_CONTROL", 0x00040004)             # Close Force relay
                time.sleep(0.05)

                hVal = DpsFVtoHex(vPos)                                         # Set voltage for max current

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1)                                                 # settling time
                
                if rng == 0 :                                                   # 5uA range needs long delay
                    time.sleep(1.1)                                             # settling time
                
                MVDMM_B = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                
                dispWriteReg(strChan, "READ_HW_REGISTER", 0x07FF0510)              # Directly ready from AD5560
                time.sleep(0.05)

                rval = dispReadReg(strChan, "AD5560_ALARM_STATUS_CLEAR")        # read and clear alarms
                if ((rval & 0x0100) == 0x0000) : clBefore = 1
                #print ("%#0.8x" % rval)

                
                hVal = DpsICLtoHex(iPosMax - (hloop * iPosStep), 20, rng)      # calculate hex code for pos IClamp
                
                dispWriteReg(strChan, "AD5560_CLH_DAC_X1", int(hVal))           # Write clamp value
                time.sleep(0.1)                                                 # settling time
                
                MVDMM_A = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM

                dispWriteReg(strChan, "READ_HW_REGISTER", 0x07FF0510)              # Directly ready from AD5560
                time.sleep(0.05)

                rval = dispReadReg(strChan, "AD5560_ALARM_STATUS_CLEAR")        # read and clear alarms
                if ((rval & 0x0100) == 0x0000) : clAfter = 1
                #print ("%#0.8x" % rval)

                hVal = DpsFVtoHex(0.0)                                          # Force ~0V to cool resistor

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
                time.sleep(0.1) #settling time
                
                
                print ("%4d  %2d  %2d   %9.3g%13.6g%13.6g%13.6g %2d %2d" % (loop, int(argNum), hloop, (iPosMax - (hloop * iPosStep)), MVDMM_B, MVDMM_A, MVDMM_A / calRes, clBefore, clAfter))
                f.write( "%4d,  %2d,   %2d,     %13.6g,%13.6g,%13.6g,%13.6g,%2d,%2d\n" % (loop, int(argNum), hloop, (iPosMax - (hloop * iPosStep)), MVDMM_B, MVDMM_A, MVDMM_A / calRes, clBefore, clAfter))
                
                
            # always switch off all resistors
            doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
            doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
            doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
            doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
            doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
            doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
            doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
            f.close()
            
        headerDone = 1  # header must have been done now
        
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))               # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                # Power down Force Amplifier
        time.sleep(0.05)
        
        # disconnect the sense lines
        doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
        doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
        doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForceFromSense()    
    
    return retVal


def checkVCOMP(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdVCOMP(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       PVM will measure over sense lines (no sense connection to cal bus)

    retVal = True
    
    vstep = 0.0
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM') # normal preset
    gpib_A3458.write('OFORMAT ASCII')   # results in ascii format
    gpib_A3458.write('END ALWAYS')  # always end on result readback
    #gpib_A3458.write('TRIG HOLD')      # hold trigger until a trigger is issued

    print ("DPS comparator check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM through THCTL
    ThctlConnectDmmForce_O()
    ThctlConnectDmmSense()
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)                   # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0140)                    # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)                    # Enable 10k force/sense resistor, SYS_xxx open, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)
         
        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
        time.sleep(0.05)

        # only check comparators in 20V range
        gpib_A3458.write('FUNC DCV, 100')                                # Set correct voltage range
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)            # Power up Force Amplifier, MEASOUT gain = 0.2
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8740)            # Enable DPS, Select 5uA range, compare voltages
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)         # Set ADC to +/-10V range
        time.sleep(0.05)
                
        pvmRng = 0  # 25V range
        dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0xFFFF0000)         # Set PVM to +/-25V range
        time.sleep(0.05)
                
        vmin  = -2.625
        vstep = (21.0 - vmin) / Vpoints

        strFile = "COMP_%s.csv" % (strTod)
        f = open(strFile, 'a')
            
        # CV is the programmed comparator voltage
        # DMM(CPOL) is the voltage when the CPOL comparator trips
        # DMM(CPOH) is the voltage when the CPOH comparator trips

        print ("Loop Chan  Pt      CV      DMM(CPOL)       DMM(CPOH)")
            
        if headerDone == 0:
            f.write ("Loop, Chan, Point,    CV,       DMM(CPOL),    DMM(CPOH)\n")
                
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0005)                 # Close Force relay, connect DGS to GND
        time.sleep(0.05)

        for hloop in xrange(0, (Vpoints + 1)):
          
            vset = vmin + (hloop * vstep)
          
            DMM_OL = -10.0  # initially nothing measured
            DMM_OH = -10.0
            
            hVal = DpsFVtoHex(vset)

            dispWriteReg(strChan, "AD5560_CPL_DAC_X1", int(hVal))                # Write force value to comparators
            time.sleep(0.1) #settling time
            dispWriteReg(strChan, "AD5560_CPH_DAC_X1", int(hVal))                # Write force value to comparators
            time.sleep(0.1) #settling time
            
            for cloop in xrange (-5, 5) :
                hVal = DpsFVtoHex(vset + cloop * 10e-3)

                dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
                time.sleep(0.1)                                                     # settling time

                #dispWriteReg(strChan, "READ_HW_REGISTER", 0x07FF0510)              # Directly ready from AD5560
                #time.sleep(0.05)

                #rval = dispReadReg(strChan, "AD5560_ALARM_STATUS_CLEAR")        # read and clear alarms
                
                rval = dispReadReg(strChan, "TSU_LB_MODE")        # read and clear alarms
                
                #if ((rval & 0x0010) == 0x0000) :    # CPOH tripped
                if ((rval & 0x0800) == 0x0000) :    # CPOH tripped
                    if (DMM_OH < -5.0) :              # not yet measured
                        DMM_OH = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
                        
                #if ((rval & 0x0020) == 0x0020) :    # CPOL tripped
                if ((rval & 0x0400) == 0x0400) :    # CPOL tripped
                    if (DMM_OL < -5.0) :              # not yet measured
                        DMM_OL = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM

            if (DMM_OH < -5.0) : DMM_OH = +25.0             # falied to trip
            if (DMM_OL < -5.0) : DMM_OL = +25.0             # falied to trip

            print ("%4d  %2d  %2d   %9.3f%13.6g%13.6g" % (loop, int(argNum), hloop, vset, DMM_OL, DMM_OH))
            f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vset, DMM_OL, DMM_OH))
                
        f.close()
            
        hVal = DpsFVtoHex(0.0)                                              # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                    # Write force value
        time.sleep(0.1)                                                     # settling time
            
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00050000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        headerDone = 1  # header must have been done now
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()

    return retVal


def checkDPSGANG(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdDPSGANG(argLst):
    global spiPortSetup

    # note: DMM will measure over cal busforce lines (output of DPS)
    #       DPS will sense on cal bus

    retVal = True
    
    vstep = 0.0
    
#    Vpoints is made global
#    Vpoints = 50    # Number of test points - 1

    # open the GPIB port to the 3458A
    gpib_A3458.open(0, 22, 0, gpib_A3458.T10s, 1, gpib_A3458.REOS | gpib_A3458.XEOS)

    # throw a reset and give it time to reset
    gpib_A3458.write('RESET')
    time.sleep(0.6)

    # some known working setup values
    gpib_A3458.write('PRESET NORM') # normal preset
    gpib_A3458.write('OFORMAT ASCII')   # results in ascii format
    gpib_A3458.write('END ALWAYS')  # always end on result readback
    gpib_A3458.write('TRIG HOLD')       # hold trigger until a trigger is issued
    
    gpib_A3458.write('FUNC DCV, 10')                                # Set correct voltage range

    print ("DPS Gang check")
    
    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM through THCTL
    #ThctlConnectDmmForce_O()
    #ThctlConnectDmmSense()
    
    # connect DMM through THCTL
    ThctlConnectDmmForceToSense()    
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    calRes = 1
    
    headerDone = 0  # no header in file yet

    #for argNum in argLst :
        #strChan = "VIS72[%d]" % int(argNum)
    for dummy in xrange(0, 1):  # dummy loop to keep indent correct
        strChan = "VIS72[40]"
        
        # reset and configure all channels
        for channel in xrange(40, 48) :
            strChan = "VIS72[%d]" % int(channel)

            dispWriteReg(strChan, "FPGA_RESET_AD5560", 0xFFFF0001)              # Reset AD5560
            time.sleep(0.5) # reset takes a while
        
            dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)                 # open Force relay
            time.sleep(0.05)

        #setup all channels
        for channel in xrange(40, 48) :
            strChan = "VIS72[%d]" % int(channel)

            dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)                    # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
            time.sleep(0.05)

            dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x2893)                    # Set offset; span is from -4.06V to 21.56V
            time.sleep(0.05)
            
            dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8680)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS, Slave FI mode
            time.sleep(0.05)

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF2120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF010F)                 # Set ADC to +/-10V range
            time.sleep(0.05)

            dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC to 128 averaging, no oversampling
            time.sleep(0.05)

        # gang in 25mA range with 1E load
        #doSpiWrite(spiCap, [0x2D, 0x01]) # Connect no resistor
        doSpiWrite(spiCap, [0x26, 0x01])                                        # 1E on
        time.sleep(0.5)                                                         # relay takes a while
        
        calRes = 1  # theoretically
        
        # connect the sense lines
        #if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
        #    doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
        #if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
        #    doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
        #if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
        doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

        strFile = "Gang_25m_%s.csv" % (strTod)
        f = open(strFile, 'a')

        # FV = forced voltage
        # DMM_K = Measure voltage of 3458A using relay in cal circuit -> current with ideal resistor
        # MI_K = Measure current AD5560 using relay in cal circuit
        # DMM_P = Measure voltage of 3458A using photomos in cal circuit
        # MI_P = Measure current AD5560 using photomos in cal circuit -> current with ideal resistor

        print ("Loop Chan  Pt  FV       DMM_K        MI_K         DMM_P        MI_P")
        
        if headerDone == 0:
            f.write ("Loop, Chan, Point,  FV,         DMM_K,        MI_K,    DMM_P,     MI_P\n")
            
            #for hloop in xrange(0, (Vpoints + 1)):
            
        strChan = "VIS72[40]"
        
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8280)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to DGS, Master MI out mode
        time.sleep(0.05)
            
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
            
        hVal = DpsFVtoHex(0.0)                                              # Force ~0.0V on master

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
        time.sleep(0.1) #settling time
        
        # Enable all slaves
        for channel in xrange(41, 48) :
            strChan = "VIS72[%d]" % int(channel)

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
        strChan = "VIS72[40]"
        
        hVal = DpsFVtoHex(0.1)                                              # Force ~0.0V on master

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
        time.sleep(0.1) #settling time
        
        
        raw_input("Press Enter to continue...")
                
        MVDMM_K = float(gpib_A3458.query('TRIG SGL'))                   # measure with DMM
        MVDMM_K /= calRes

        for channel in xrange(40, 48) :
            strChan = "VIS72[%d]" % int(channel)

            dispWriteReg(strChan, "START_MEASUREMENT", 0x00010001)          # Start DPS measurement
            time.sleep(0.2)                                                 # wait for measurement

            rval = dispReadReg(strChan, "DPS_MEASURE_RAW_VALUE")
            
            MIDPS_P = DpsHextoMI(rval, 20, 4)
            
            print (channel, " = ", MIDPS_P)
                
        strChan = "VIS72[40]"
        hVal = DpsFVtoHex(0.0)                                          # Force ~0V on master

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
        time.sleep(0.1) #settling time
        
        # disable slave channels
        for channel in xrange(41, 48) :
            strChan = "VIS72[%d]" % int(channel)

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF2120)                # Disable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
        # Disable master channel
        strChan = "VIS72[40]"

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF2120)                # Disable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        # Disconnect and power down all channels
        for channel in xrange(40, 48) :
            strChan = "VIS72[%d]" % int(channel)

            dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # open Force relay
            time.sleep(0.05)

            dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                # Power down Force Amplifier
            time.sleep(0.05)

#                print ("%4d  %2d  %2d   %6.3f%13.6g%13.6g%13.6g%13.6g" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
#                f.write( "%4d,  %2d,   %2d,     %13.6f,%13.6g,%13.6g,%13.6g,%13.6g\n" % (loop, int(argNum), hloop, vmin + (hloop * vstep), MVDMM_K, MIDPS_K, MVDMM_P, MIDPS_P))
                
                #raw_input("Press Enter to continue...")

    # always switch off all resistors
    doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
    doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
    doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
    doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
    doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
    doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
    doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
    doSpiWrite(spiCap, [0x2D, 0x00])                         # Disconnect no resistor
                    
    f.close()
            
    headerDone = 1  # header must have been done now
    
    # disconnect the sense lines
    doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
    doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
    doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
        
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    #ThctlDisconnectDmmForce()
    #ThctlDisconnectDmmSense()
    
    # disconnect DMM through THCTL
    ThctlDisconnectDmmForceFromSense()    
    
    return retVal


def checkSIMI(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdSIMI(argLst):
    global spiPortSetup

    # note: K2400 will do force and measure
    #       K2400 should be connected to cal bus

    retVal = True
    
    Istep = 0.0
    Ipoints = 20    # Number of test points - 1

    print ("PCL Sink Current / Measure Current check")
    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
#    raw_input("Press Enter to continue...")
    
    # open the GPIB port to the Keithley 2400
    gpib_K2400.open(0, 11, 0, gpib_K2400.T10s, 1, gpib_K2400.REOS | gpib_K2400.XEOS)

    # throw a reset and give it time to reset
    gpib_K2400.write(':SYST:PRES')
    time.sleep(0.6)

    # some known working setup values
    gpib_K2400.write(':FORM:DATA ASC')                              # results in ascii format
    gpib_K2400.write(':FORM:ELEM CURR')                             # we are only interested in current readings. Not voltage, date, etc.
    gpib_K2400.write(':SOUR:VOLT:MODE FIX')                         # No Autorange 
    gpib_K2400.write(':SENS:CURR:DC:PROT:LEV MAX')                  # max I clamps
    gpib_K2400.write(':SOUR:VOLT:RANG 10')                          # 10V Range
    gpib_K2400.write(':SYST:RSEN ON')                               # 4-Wire sensing of voltage

    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1") # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10) # Select 10MHz speed.
    spiCap.setI("Mode",  0)  # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp) # write (addr,data) bytes.
    
    # connect DMM and K2400 through THCTL
    ThctlConnectDmmForce_R()       # for current connect K2400 through relays
    ThctlConnectDmmSense()          # for K2400 4-wire sense
    
    # connect cal bus to dmm
    ConnectSystemCalbus()

    doSpiWrite(spiCap, [0x24, 0x01]) # Connect SouceMeter to cal bus force lines
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    doSpiWrite(spiCap, [0x2D, 0x01]) # Connect force to sense line without load resistor
    time.sleep(0.5) # relay takes a while

#    loop is made global
#    loop = 1    # so far only 1 loop, done for compatibility
    
    Vcutoff = 0.0
    
    headerDone = 0  # no header in file yet

    for argNum in argLst :
      
        # K2400 ouput on
#        gpib_K2400.write(':OUTP:STAT ON')
        gpib_K2400.write(':OUTP ON')
        time.sleep(5) # Keithley takes a while
        print ("Keithley on")
        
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
        
        # connect the sense lines
        if (int(argNum) > 23) and (int(argNum) < 32) :                          # first group of 8
            doSpiWrite(spiCap, [0x2E, 0x01])                                    # Group 1 sense on
        if (int(argNum) > 31) and (int(argNum) < 40)  :                         # second group of 8
            doSpiWrite(spiCap, [0x2F, 0x01])                                    # Group 2 sense on
        if (int(argNum) > 39) and (int(argNum) < 48)  :                         # third group of 8
            doSpiWrite(spiCap, [0x30, 0x01])                                    # Group 3 sense on

        # Set defaults for PCL
        #dispWriteReg(strChan, "PCL_VPROT_POS_GAIN", 0x79DA)                     # Set VProt positive gain to 0.952 -> WHY?!?!
        dispWriteReg(strChan, "PCL_VPROT_POS_GAIN", 0x8FFF)                     # Set VProt positive gain to 1.2
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_POS_OFFSET", 0x8000)                   # Set VProt positive offset to 0
        time.sleep(0.05)

        #dispWriteReg(strChan, "PCL_VPROT_NEG_GAIN", 0x79DA)                     # Set VProt negative gain to 0.952 -> WHY?!?!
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

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00040004)                     # Close Force relay
        time.sleep(0.05)

        for rng in xrange(0, 3):
        
            if rng == 0 :   # Q2 Imax = 200mA, Vmax = -2.5V

                Vstep = -0.5
                SVpoints = 6    # -2.5V in 0.5V steps
                
                Imin = 0.010
                Imax = 0.210

                dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)             # Set nothing
                time.sleep(0.05)
                
                dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                     # Clear alarm, if present
                time.sleep(0.05)
        
                dispWriteReg(strChan, "PCL_CONNECT", 0x00030001)                    # Select Q2 low
                time.sleep(0.05)
                
                strFile = "SIMI_Q2_%s.csv" % (strTod)
                
                mulFact = -1.0                                                      # to get correct sign in result file

            if rng == 1 :   # Q4 Low Imax = -200mA, Vmax = +8.0V

                Vstep = 0.5
                SVpoints = 17    # 8.0V in 0.5V steps
                
                Imin = 0.010
                Imax = 0.210

                dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)             # Set nothing
                time.sleep(0.05)
                
                dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                     # Clear alarm, if present
                time.sleep(0.05)
        
                dispWriteReg(strChan, "PCL_CONNECT", 0x00030002)                    # Select Q4 low
                time.sleep(0.05)

                strFile = "SIMI_Q4L_%s.csv" % (strTod)

                mulFact = 1.0                                                      # to get correct sign in result file

            if rng == 2 :   # Q4 High Imax = -800mA, Vmax = +2.5V

                Vstep = 0.5
                SVpoints = 6    # 2.5V in 0.5V steps
                
                Imin = 0.010
                Imax = 1.03

                dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)             # Set nothing
                time.sleep(0.05)
                
                dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                     # Clear alarm, if present
                time.sleep(0.05)
        
                dispWriteReg(strChan, "PCL_CONNECT", 0x00030003)                    # Select Q4 Hi
                time.sleep(0.05)

                strFile = "SIMI_Q4H_%s.csv" % (strTod)
                
                mulFact = 1.0                                                      # to get correct sign in result file
                
            Istep = (Imax - Imin) / Ipoints
                
            dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                # gate LT1970A
            time.sleep(0.05)
    
            dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                # Connect PCL Q4 HI/LO 
            time.sleep(0.05)

            f = open(strFile, 'a')

            print ("Loop Chan    Vdut    Point    FI(PCL)    MI(SM)     MI(PCL)")
            
            #if headerDone == 0:
            # for PCL we want header for each channel
            f.write ("Loop, Chan, Vdut, Point, FI(PCL) ,MI(SM), MI(PCL)\n")
                
            # set K2400 in 4-wire mode
            # write clamp current (= Imax * 1.05) to K2400    
            
            dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
            time.sleep(0.1)                                                         # settling time
            
            for vloop in xrange(0, SVpoints):
            
                # write cut-off voltage to K2400 (vloop * Vstep)
                gpib_K2400.write(':SOUR:VOLT:LEV:IMM:AMPL ' + str(vloop * Vstep))   # set output voltage

                for iloop in xrange(0, (Ipoints + 1)):
            
                    hVal = PclSItoHex(Imin + iloop * Istep)
                    
                    if hVal > 65535 : hVal = 65535

                    dispWriteReg(strChan, "PCL_SET_CURRENT", int(hVal))                  # Write current
                    time.sleep(0.5)                                                 # settling time
                
                    MI_SM = float(gpib_K2400.query(':MEAS:CURR:DC?'))              # measure with Keithlet 2400
                    
                    dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0002)          # Start PCL measurement
                    time.sleep(0.2)                                                 # wait for measurement
                    
                    rval = dispReadReg(strChan, "PCL_MEASURE_RAW_VALUE")
                    
                    MI_PCL = PclHextoMI(rval)
                    if rng == 2 : MI_PCL *= 2.0     # double for Q4 hi
                    

                    print ("%4d  %2d  %8.3f  %2d      %10.6f %10.6f %10.6f" % (loop, int(argNum), (vloop * Vstep), iloop, mulFact * (Imin + iloop * Istep), MI_SM, MI_PCL))
                    f.write( "%4d, %2d, %10.6f, %2d, %10.6f, %10.6f, %10.6f\n" % (loop, int(argNum), (vloop * Vstep), iloop, mulFact * (Imin + iloop * Istep), MI_SM, MI_PCL))
                
            dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
            time.sleep(0.1)                                                         # settling time
            
            dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
            time.sleep(0.05)
            
            dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                # Disconnect PCL
            time.sleep(0.05)
            
            dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                # Select disconnect
            time.sleep(0.05)

        f.close()
          
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
        time.sleep(0.5)
    
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
        headerDone = 1  # header must have been done now
        
        # disconnect the sense lines
        doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
        doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
        doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off
        
    # K2400 ouput off
    gpib_K2400.write(':OUTP:STAT OFF')                          
    print ("Keithley off")

    #doSpiWrite(spiCap, [0x2D, 0x00]) # Disconnect no resistor
    #doSpiWrite(spiCap, [0x24, 0x00]) # Disconnect DVM from cal bus force lines
    #doSpiWrite(spiCap, [0x31, 0x00]) # Disconnect DVM from cal bus sense lines
    time.sleep(0.5) # relay takes a while

    #doSpiWrite(spiCap, [0x31, 0x00]) # Disconnect DVM from cal bus sense lines
    time.sleep(0.5) # relay takes a while

    # reset THCTL relays
    ThctlOpenAll()
    time.sleep(0.5) # relay takes a while

    return retVal


def checkGPIB(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdGPIB(argLst):
    global spiPortSetup

    # note: K2400 will do force and measure
    #       K2400 should be connected to cal bus

    retVal = True
    
    print ("PCL Sink Current / Measure Current check")
    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
    raw_input("Press Enter to continue...")
    
    # open the GPIB port to the Keithley 2400
    gpib_K2400.open(0, 11, 0, gpib_K2400.T10s, 1, gpib_K2400.REOS | gpib_K2400.XEOS)

    # throw a reset and give it time to reset
    gpib_K2400.write(':SYST:PRES')
    time.sleep(0.6)

    # some known working setup values
    gpib_K2400.write(':FORM:DATA ASC')                              # results in ascii format
    gpib_K2400.write(':FORM:ELEM CURR')                             # we are only interested in current readings. Not voltage, date, etc.
    gpib_K2400.write(':SOUR:VOLT:MODE FIX')                         # No Autorange 
    gpib_K2400.write(':SENS:CURR:DC:PROT:LEV MAX')                  # max I clamps
    gpib_K2400.write(':SOUR:VOLT:RANG 10')                          # 10V Range
    gpib_K2400.write(':SYST:RSEN ON')                               # 4-Wire sensing of voltage

    # get time here, because we want to keep the string for time/date the same for every loop
    localtime = time.localtime(time.time())
    strTod = "%0.4d%0.2d%0.2d_%0.2d%0.2d%0.2d" % (localtime[0], localtime[1], localtime[2], localtime[3], localtime[4], localtime[5])
    
    # K2400 ouput on
    gpib_K2400.write(':OUTP:STAT ON')                          
    

    raw_input("Press Enter to continue...")
    #gpib_K2400.write(':CONF:CURR:DC')
    Vl = 2.5
    gpib_K2400.write(':SOUR:VOLT:LEV:IMM:AMPL ' + str(Vl))                          
    DMM_OH = float(gpib_K2400.query(':MEAS:CURR:DC?'))                   # measure with DMM
    print (DMM_OH)
    DMM_OH = gpib_K2400.query(':MEAS:CURR:DC?')                   # measure with DMM
    print (DMM_OH)
    DMM_OH = gpib_K2400.query(':MEAS:CURR:DC?')                   # measure with DMM
    print (DMM_OH)

    #raw_input("Press Enter to continue...")
   # DMM_OH = gpib_K2400.query(':MEAS:CURR:DC?')                   # measure with DMM
    #print (DMM_OH)

    raw_input("Press Enter to continue...")
    #DMM_OH = gpib_K2400.query(':MEAS:CURR:DC?')                   # measure with DMM
    #print (DMM_OH)


    gpib_K2400.write(':OUTP:STAT OFF')                          

    return retVal


def checkMI0PRNL(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdMI0PRNL(argLst):
    global spiPortSetup

    retVal = True
    
    print ("DPS Positive voltage MI0 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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

        # MI0 -> MI1 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M1NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M0NL_P.PCX")


        # MI0 -> MI2 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M2NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M0NL_P.PCX")


        # MI0 -> MI3 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M3NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M0NL_P.PCX")


        # MI0 -> MI4 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M4NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M0NL_P.PCX")
        
        
        # MI0 -> MI5 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M5NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M0NL_P.PCX")
        
        
        # MI0 -> MI6 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M6NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M0NL_P.PCX")
        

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
    
    print ("DPS Positive voltage MI1 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI1 -> MI2 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M2NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M1NL_P.PCX")


        # MI1 -> MI3 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M3NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M1NL_P.PCX")


        # MI1 -> MI4 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M4NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M1NL_P.PCX")
        
        
        # MI1 -> MI5 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M5NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M1NL_P.PCX")
        
        
        # MI1 -> MI6 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M6NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M1NL_P.PCX")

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
    
    print ("DPS Positive voltage MI2 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI2 -> MI3 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M3NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M2NL_P.PCX")


        # MI2 -> MI4 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M4NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M2NL_P.PCX")
        
        
        # MI2 -> MI5 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M5NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M2NL_P.PCX")
        
        
        # MI2 -> MI6 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M6NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M2NL_P.PCX")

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
    
    print ("DPS Positive voltage MI3 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI3 -> MI4 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(8.0)                                                  # Force ~8V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M4NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M3NL_P.PCX")
        
        
        # MI3 -> MI5 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M5NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M3NL_P.PCX")
        
        
        # MI3 -> MI6 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M6NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M3NL_P.PCX")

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
    
    print ("DPS Positive voltage MI4 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI4 -> MI5 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(2.5)                                                  # Force ~2.5V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M5NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M4NL_P.PCX")
        
        
        # MI4 -> MI6 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M6NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M4NL_P.PCX")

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
    
    print ("DPS Positive voltage MI5 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI5 -> MI6 -> MI5 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                    # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(1.2)                                                  # Force ~1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M6NL_P.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M5NL_P.PCX")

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
    
    print ("DPS Negative voltage MI0 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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

        # MI0 -> MI1 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M1NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M0NL_N.PCX")


        # MI0 -> MI2 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M2NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M0NL_N.PCX")


        # MI0 -> MI3 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M3NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M0NL_N.PCX")


        # MI0 -> MI4 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M4NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M0NL_N.PCX")
        
        
        # MI0 -> MI5 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                  # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M5NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M0NL_N.PCX")
        
        
        # MI0 -> MI6 -> MI0 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI0 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M0M6NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI0 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8120)                # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M0NL_N.PCX")
        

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
    
    print ("DPS Negative voltage MI1 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI1 -> MI2 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M2NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M1NL_N.PCX")


        # MI1 -> MI3 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M3NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M1NL_N.PCX")


        # MI1 -> MI4 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M4NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M1NL_N.PCX")
        
        
        # MI1 -> MI5 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M5NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M1NL_N.PCX")
        
        
        # MI1 -> MI6 -> MI1 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                    # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI1 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M1M6NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI1 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8920)                # Enable DPS, Select 25uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M1NL_N.PCX")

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
    
    print ("DPS Negative voltage MI2 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI2 -> MI3 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M3NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M2NL_N.PCX")


        # MI2 -> MI4 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M4NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M2NL_N.PCX")
        
        
        # MI2 -> MI5 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M5NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M2NL_N.PCX")
        
        
        # MI2 -> MI6 -> MI2 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                    # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI2 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M2M6NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI2 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9120)                # Enable DPS, Select 250uA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M2NL_N.PCX")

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
    
    print ("DPS Negative voltage MI3 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI3 -> MI4 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M4NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M3NL_N.PCX")
        
        
        # MI3 -> MI5 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M5NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M3NL_N.PCX")
        
        
        # MI3 -> MI6 -> MI3 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                    # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI3 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M3M6NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI3 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF9920)                # Enable DPS, Select 2.5mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M3NL_N.PCX")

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
    
    print ("DPS Negative voltage MI4 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI4 -> MI5 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M5NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M4NL_N.PCX")
        
        
        # MI4 -> MI6 -> MI4 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                    # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI4 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M4M6NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI4 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA120)                # Enable DPS, Select 25mA range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M4NL_N.PCX")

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
    
    print ("DPS Negative voltage MI5 Range change transient check (no load)")
    print ("Please connect LF/LS and HF/HS externally and connect an oscilloscope")
    print ("connect ch1 to the output and ch2 to the sync line of the AD5560")
    raw_input("Press Enter to continue...")
    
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


        # MI5 -> MI6 -> MI5 check

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                    # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)
        
        hVal = DpsFVtoHex(-1.2)                                                 # Force ~-1.2V
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                   # Write force value
        time.sleep(0.1) # settling time
        
        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI5 -> MI6 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M5M6NL_N.PCX")

        while True
            line = ''

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)                # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)
        
            raw_input("MI6 -> MI5 check (trig scope) ...")

            dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA920)                # Enable DPS, Select EXT2 range, Enable Meas_out, Meas_out to ISENSE
            time.sleep(0.05)

            line = raw_input('Enter to continue (r to repeat):').lstrip(' ').rstrip(' ')
            if line != 'r' :
                break

        print ("Save file as M6M5NL_N.PCX")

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



################################################
# MAIN:

if __name__ == "__main__":
    """
        Main entry.
    """

    print ("*******************************************************")

    # get handle to THCTL and update global
    InstrSlot.setSlots('PHX_THCTL', 'Seg2')
    assignReg, assignInstr = InstrSlot.setInstrument('_Slot30.PHX_THCTL', 'PHX_THCTL', 'Seg2') 
    globals()["Thctl_Reg"]  = assignReg
    globals()["instrThctl"] = assignInstr

    ResetAll()

    showHelp()
    getCommand()

