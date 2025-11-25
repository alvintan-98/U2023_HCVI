#!/usr/bin/python3
import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

scani2c = 0
disprsrc = 0
dispinst = 0

Thctl_Reg    = None
instrThctl = None

# command aliases
# {'alias':'command',...}
alias = {
        'AF'    : 'AUXOFF',      \
        'AN'    : 'AUXON',       \
        'CC'    : 'CALRCHK',     \
        'CD'    : 'CALDPS',      \
        'CF'    : 'CBOFF',       \
        'CM'    : 'COMPCHK',     \
        'CR'    : 'CALRCHK',     \
        'CN'    : 'CBON',        \
        'DA'    : 'DDRCAP',      \
        'DC'    : 'DPSCOM',      \
        'DD'    : 'DPSDPS',      \
        'DL'    : 'DPSLOOP',     \
        'DMS'   : 'DPSMISTAB',   \
        'DPL'   : 'DPSLOS',      \
        'DPH'   : 'DPSHIS',      \
        'DR'    : 'DPSRESET',    \
        'DS'    : 'DDRSRC',      \
        'FM'    : 'FVMVCHK',     \
        'FV'    : 'FVCHECK',     \
        'PD'    : 'PCLDUTV',     \
        'PN'    : 'PCLNOVP',     \
        'PP'    : 'PCLPOVP',     \
        'PQ2'   : 'PCLQ2',       \
        'PQ4G'  : 'PCLQ4GANG',   \
        'PQ4L'  : 'PCLQ4LO',     \
        'PQ4H'  : 'PCLQ4HI',     \
        'PV'    : 'PVMCHECK',    \
        'Q4LM'  : 'PCLQ4LOMOD',  \
        'R0'    : 'READSEG0',    \
        'R1'    : 'READSEG1',    \
        'R2'    : 'READSEG2',    \
        'RD'    : 'READCHAN',    \
        'RP'    : 'REPREAD',     \
        'RS'    : 'READREGS',    \
        'RT'    : 'RESET',       \
        'SB'    : 'SEGBUS',      \
        'TC'    : 'TEMPCHK',     \
        'W0'    : 'WRITESEG0',   \
        'W1'    : 'WRITESEG1',   \
        'W2'    : 'WRITESEG2',   \
        'WP'    : 'REPWRITE',    \
        'WR'    : 'WRITECHAN',   \
        'XT'    : 'XTALK'        \
        }

genCommands = alias.values()


errorLst = []
warningLst = []

lastRSeg = 0
lastWSeg = 0
lastRAddr = 0
lastWAddr = 0


def showHelp():
    print
    print
    print ("Available commands:")
    print ("SEGBUS [1|2]     Bit check on selected segbus")
    print ("READREGS [1|2]   Read Regs on segbus 1 or 2")
    print ("REPREAD          Repeat last Read")
    print ("READSEG0         Read Regs on segbus 0")
    print ("READSEG1         Read Regs on segbus 1")
    print ("READSEG2         Read Regs on segbus 2")
    print ("READCHAN         Read Regs from channel")
    print ("REPWRITE         Repeat last Write with new data")
    print ("WRITESEG0        Write Regs on segbus 0")
    print ("WRITESEG1        Write Regs on segbus 1")
    print ("WRITESEG2        Write Regs on segbus 2")
    print ("WRITECHAN        Write Regs from channel")
    print ("RESET            Reset local bus")
    print ("XTALK            Bit Cross-Talk check between segbus 1 and segbus 2")
    print ("DPSDPS           Check comm between DPS FPGAs")
    print ("DDRSRC <list>    Check DDR2 source memory")
    print ("DDRCAP <list>    Check DDR2 source memory")
    print ("DPSCOM <list>    Check communication between AD5560 and FPGA")
    print ("DPSRESET <list>  Check AD5560 reset behaviour")
    print ("FVCHECK <list>   Check AD5560 Force Voltage functionality")
    print ("FVMVCHK <list>   Check DPS Force Voltage / Measure Voltage functionality")
    print ("CALRCHK          Check calibration resistors")
    print ("CALDPS <list>    Check DPS <-> calibration connection")
    print ("COMPCHK <list>   Check AD5560 comparators")
    print ("PCLQ4LO <pin>    Check PCL Q4 low current SI / MI")
    print ("PCLQ4HI <pin>    Check PCL Q4 high current SI / MI")
    print ("PCLQ2 <pin>      Check PCL Q2 current SI / MI")
    print ("PCLQ4GANG        Check PCL Q4 high gang (25/32/33/42) ")
    print ("PCLQ4LOMOD       Check modified PCL Q4 low current (only ch40)")
    print ("PCLPOVP <pin>    Check PCL positive overvoltage protection")
    print ("PCLNOVP <pin>    Check PCL negative overvoltage protection")
    print ("PCLDUTV <pin>    Check PCL programmable DUT voltage")
    print ("PVMCHECK <list>  Check PVM measure voltage")
    print ("AUXON <list>     Auxiliary relay ON")
    print ("AUXOFF <list>    Auxiliary relay OFF")
    print ("CBON <list>      CBIT ON")
    print ("CBOFF <list>     CBIT OFF")
    print ("TEMPCHK <pin>    Check Temperatures")
    print ("DPSLOS <pin>     Check DPS Low sense")
    print ("DPSHIS <pin>     Check DPS High sense")
    print ("DPSMISTAB <pin>  Check Measure current stability")
    print ("END              Quit program")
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

def HextoMV(hexVal):
    hexVal &= 0x00FFFFFF # remove undocumented bits
    if hexVal >= 8388608 :    # negative 
        return (-10.0 - (10.0 * ((8388607.0 - hexVal) / 8388608.0)))
    return (10.0 * (hexVal / 8388608.0))
        
def PclHextoMI(hexVal):
    hexVal &= 0x00FFFFFF # remove undocumented bits
    if hexVal >= 8388608 :    # negative 
      mi = (-10.0 - (10.0 * ((8388607.0 - hexVal) / 8388608.0)))
    else:
      mi =  (10.0 * (hexVal / 8388608.0))
   
    return (mi / 10.0)
        
def DpsFVtoHex(fvVal):
    hexVal = ((fvVal - (-4.061)) / 25.62) * 65535
    return (hexVal)
       
def DpsHextoMI(hexVal, mig, rng):
    hexVal &= 0x00FFFFFF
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

def PvmHextoMV(hexVal, rg6):
    hexVal &= 0x00FFFFFF # remove undocumented bits
    if hexVal >= 8388608 :    # negative 
        if rg6 == 1 :   # 6V range
      return (-6.6666667 - (6.6666667 * ((8388607.0 - hexVal) / 8388608.0)))
        else :
      return (-25.0 - (25.0 * ((8388607.0 - hexVal) / 8388608.0)))
            
    if rg6 == 1 :   # 6V range
    return (6.6666667 * (hexVal / 8388608.0))
        
    # 25V range
    return (25.0 * (hexVal / 8388608.0))



def OldPvmHextoMV(hexVal, rg6):
    hexVal &= 0xfffff   # remove undocumented bits
    if hexVal >= 524288 :    # negative 
        if rg6 == 1 :   # 6V range
            return (-6.6666667 * ((1048575.0 - hexVal) / 524287.0))
        else :
            return (-25.0 * ((1048575.0 - hexVal) / 524287.0))
            
    if rg6 == 1 :   # 6V range
        return (6.6666667 * (hexVal / 524287.0))
        
    # 25V range
    return (25.0 * (hexVal / 524287.0))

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

inst = examRsrc.getFirstRsrcItem().getInstrument()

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
    
def ResetAll():
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # reset and disconnect all dps channels
    for channel in xrange(0, 71) :
        strChan = "VIS72[%d]" % int(channel)

        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)              # Reset AD5560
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
    print ("Read:", Rsrc.display(), " == ", phex(rval))
    return rval
    
def dispWriteReg(rsrc, register, val):
    print ("Write: ", rsrc, "(", register, ") = ", phex(val))
    Rsrc = TesterBus.Resource(rsrc)
    reg.setResource(Rsrc)
    reg.write(register, val)
    print ("Wrote:", Rsrc.display(), " == ", phex(val))
    

def dispRsrcReg(rsrc, register):
    rsrcItr = rsrc.getResourceItemIter()
    while not rsrcItr.atEnd(): ## iteration style similar to C++ implementation
        iRsrc = rsrcItr.getResource()
        reg.setResource(iRsrc)
        rval = reg.read(register)
        print (iRsrc.display(), " == ", phex(rval))
        rsrcItr.next()


#def dispRsrcRegTable(rsrc):
    arr = []
    for iRsrc in rsrc.getResourceItemIter().forInIter():  # python native iter style
        reg.setResource(iRsrc)
        arr.append(reg.read("AD5560_NOP"))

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


def checkChanNum(argLst, minChan = 0, maxChan = 71):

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


def checkSEGBUS(argLst):

    if argListSizeNeN(argLst) :
        return False, argLst

    try:
        val = int(argLst[0],10)
        if val < 1 or val > 2 :
            return False, arglst
        retLst = [val]
    except:
        return False, argLst

    return True, retLst


def cmdSEGBUS(argLst):

    retVal = True

    argVal = argLst[0]

    print ("SegBus %d check" % argVal)
    
    if argVal == 1:     # lower channels
        strChan = "VIS72[0]"
    else:
        strChan = "VIS72[40]"
        
    wval = 0x5555
    print ("pattern %#0.4x" % wval)
    for argNum in argLst :
        dispWriteReg(strChan, "FPGA_DIAG", wval)
        time.sleep(0.05)
        rval = 0x5555
        rval = dispReadReg(strChan, "FPGA_DIAG")
        if rval != wval :
            print ("Error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False

        # check if incremented
        time.sleep(0.05)
        wval = 0x5556
        rval = 0x5555
        rval = dispReadReg(strChan, "FPGA_DIAG")
        if rval != wval :
            print ("Error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False
        
    wval = 0xAAAA
    print ("pattern %#0.4x" % wval)
    for argNum in argLst :
        dispWriteReg(strChan, "FPGA_DIAG", wval)
        time.sleep(0.05)
        rval = 0x5555
        rval = dispReadReg(strChan, "FPGA_DIAG")
        if rval != wval :
            print ("Error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False

        # check if incremented
        time.sleep(0.05)
        wval = 0xAAAB
        rval = 0x5555
        rval = dispReadReg(strChan, "FPGA_DIAG")
        if rval != wval :
            print ("Error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False

    return retVal


def checkREADREGS(argLst):

    if argListSizeNeN(argLst) :
        return False, argLst

    try:
        val = int(argLst[0],10)
        if val < 1 or val > 2 :
            return False, arglst
        retLst = [val]
    except:
        return False, argLst

    return True, retLst


def cmdREADREGS(argLst):

    retVal = True

    argVal = argLst[0]

    print ("SegBus %d check" % argVal)
    
    if argVal == 1:     # lower channels
        strChan = "VIS72[24]"
    else:
        strChan = "VIS72[40]"
        
    rval = dispReadReg(strChan, "FPGA_STATUS")
    print ("FPGA_STATUS = %#0.4x" % (rval))

    rval = dispReadReg(strChan, "DDR_STATUS")
    print ("DDR_STATUS = %#0.4x" % (rval))

    rval = dispReadReg(strChan, "FPGA_BUILD_DATE")
    print ("FPGA_BUILD_DATE = %#0.4x" % (rval))

    rval = dispReadReg(strChan, 0x140)
    print ("0x140 = %#0.4x" % (rval))

    rval = dispReadReg(strChan, 0x144)
    print ("0x144 = %#0.4x" % (rval))

    rval = dispReadReg(strChan, 0x148)
    print ("0x148 = %#0.4x" % (rval))

    return retVal



def checkXTALK(argLst):

    return True, 0


def cmdXTALK(argLst):

    retVal = True
    
    noErr = True

    print ("SegBus cross-talk test")
    
    strChan1 = "VIS72[32]"
    strChan2 = "VIS72[40]"
        
    print ("write pattern 0x1111 to segbus 1")
    dispWriteReg(strChan1, "FPGA_DIAG", 0x1111)
    time.sleep(0.05)
    
    print ("write pattern 0x2222 to segbus 2")
    dispWriteReg(strChan2, "FPGA_DIAG", 0x2222)
    time.sleep(0.05)
 
    rval = dispReadReg(strChan1, "FPGA_DIAG")
    
    if rval != 0x1111 :
        print ("Error reading segbus 1 EXP = 0x1111, ACT = %#0.4x" % (rval))
        noErr = False
    
    rval = dispReadReg(strChan2, "FPGA_DIAG")
    
    if rval != 0x2222 :
        print ("Error reading segbus 1 EXP = 0x2222, ACT = %#0.4x" % (rval))
        noErr = False
        
    rval = dispReadReg(strChan1, "FPGA_DIAG")
    
    if rval != 0x1112 :
        print ("Error reading segbus 1 EXP = 0x1112, ACT = %#0.4x" % (rval))
        noErr = False
    
    rval = dispReadReg(strChan2, "FPGA_DIAG")
    
    if rval != 0x2223 :
        print ("Error reading segbus 1 EXP = 0x2223, ACT = %#0.4x" % (rval))
        noErr = False
        
    return retVal


def checkRESET(argLst):

    return True, 0


def cmdRESET(argLst):

    retVal = True
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg0"))
    reg.write(0x18, 0x02)   #  Do local reset
    
    return retVal


def checkREADSEG0(argLst):

    return True, 0


def cmdREADSEG0(argLst):
    global lastRSeg
    global lastRAddr

    retVal = True
    
    hexnum = raw_input("Wich Register to read on Segbus 0 -> 0x")
    addr = int(hexnum, 16)

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg0"))
    rVal = reg.read(addr)
    
    lastRSeg = 0
    lastRAddr = addr
        
    print ("Seg0.[%#0.4x] = %#0.4x" % (addr, rVal))
    
    return retVal


def checkREADSEG1(argLst):

    return True, 0


def cmdREADSEG1(argLst):
    global lastRSeg
    global lastRAddr

    retVal = True
    
    hexnum = raw_input("Wich Register to read on Segbus 1 -> 0x")
    addr = int(hexnum, 16)

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg1"))
    rVal = reg.read(addr)
    
    lastRSeg = 1
    lastRAddr = addr
    
    print ("Seg1.[%#0.4x] = %#0.4x" % (addr, rVal))
    
    return retVal


def checkREADSEG2(argLst):

    return True, 0


def cmdREADSEG2(argLst):
    global lastRSeg
    global lastRAddr

    retVal = True
    
    hexnum = raw_input("Wich Register to read on Segbus 2 -> 0x")
    addr = int(hexnum, 16)

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg2"))
    rVal = reg.read(addr)
    
    lastRSeg = 2
    lastRAddr = addr
    
    print ("Seg2.[%#0.4x] = %#0.4x" % (addr, rVal))
    
    return retVal


def checkREPREAD(argLst):

    return True, 0


def cmdREPREAD(argLst):
    global lastRSeg
    global lastRAddr

    retVal = True
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()

    if lastRSeg == 0 :
        reg.setRegisterBus(instr.getRegisterBus("Seg0"))
        
    if lastRSeg == 1 :
        reg.setRegisterBus(instr.getRegisterBus("Seg1"))
        
    if lastRSeg == 2 :
        reg.setRegisterBus(instr.getRegisterBus("Seg2"))
    
    rVal = reg.read(lastRAddr)
    
    print ("Seg%d.[%#0.4x] = %#0.4x" % (lastRSeg, lastRAddr, rVal))
    
    return retVal


def checkREADCHAN(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdREADCHAN(argLst):
    retVal = True

    hexnum = raw_input("Wich Register to read  -> 0x")
    addr = int(hexnum, 16)

    argVal = argLst[0]

    strChan = "VIS72[%d]" % int(argVal)

    rval = dispReadReg(strChan, addr)

    print ("Ch%d.[%#0.4x] = %#0.4x" % (int(argVal), addr, rval))
    
    return retVal


def checkWRITESEG0(argLst):

    return True, 0


def cmdWRITESEG0(argLst):
    global lastWSeg
    global lastWAddr

    retVal = True
    
    hexnum = raw_input("Wich Register to write on Segbus 0 -> 0x")
    addr = int(hexnum, 16)

    hexnum = raw_input("Enter value to write -> 0x")
    wval = int(hexnum, 16)

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg0"))
    reg.write(addr, wval)
    
    lastWSeg = 0
    lastWAddr = addr
    
    print ("Seg0.[%#0.4x] = %#0.4x" % (addr, wval))
    
    return retVal


def checkWRITESEG1(argLst):

    return True, 0


def cmdWRITESEG1(argLst):
    global lastWSeg
    global lastWAddr

    retVal = True
    
    hexnum = raw_input("Wich Register to write on Segbus 1 -> 0x")
    addr = int(hexnum, 16)

    hexnum = raw_input("Enter value to write -> 0x")
    wval = int(hexnum, 16)

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg1"))
    reg.write(addr, wval)
    
    lastWSeg = 1
    lastWAddr = addr
    
    print ("Seg1.[%#0.4x] = %#0.4x" % (addr, wval))
    
    return retVal


def checkWRITESEG2(argLst):

    return True, 0


def cmdWRITESEG2(argLst):
    global lastWSeg
    global lastWAddr

    retVal = True
    
    hexnum = raw_input("Wich Register to write on Segbus 2 -> 0x")
    addr = int(hexnum, 16)

    hexnum = raw_input("Enter value to write -> 0x")
    wval = int(hexnum, 16)

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    reg.setRegisterBus(instr.getRegisterBus("Seg2"))
    reg.write(addr, wval)
    
    lastWSeg = 2
    lastWAddr = addr
    
    print ("Seg2.[%#0.4x] = %#0.4x" % (addr, wval))
    
    return retVal


def checkREPWRITE(argLst):

    return True, 0


def cmdREPWRITE(argLst):
    global lastWSeg
    global lastWAddr

    retVal = True
    
    print ("Seg%d.[%#0.4x]" % (lastWSeg, lastWAddr))

    hexnum = raw_input("Enter new value to write -> 0x")
    wval = int(hexnum, 16)

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getFirstRsrcItem().getInstrument()
    
    if lastWSeg == 0 :
        reg.setRegisterBus(instr.getRegisterBus("Seg0"))
        
    if lastWSeg == 1 :
        reg.setRegisterBus(instr.getRegisterBus("Seg1"))
        
    if lastWSeg == 2 :
        reg.setRegisterBus(instr.getRegisterBus("Seg2"))
    
    reg.write(lastWAddr, wval)

    print ("Seg%d.[%#0.4x] = %#0.4x" % (lastWSeg, lastWAddr, wval))
    
    return retVal


def checkWRITECHAN(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdWRITECHAN(argLst):
    retVal = True

    hexnum = raw_input("Wich Register to write  -> 0x")
    addr = int(hexnum, 16)

    hexnum = raw_input("Enter value to write -> 0x")
    wval = int(hexnum, 16)

    argVal = argLst[0]

    strChan = "VIS72[%d]" % int(argVal)

    dispWriteReg(strChan, addr, wval)
    time.sleep(0.05)

    print ("Ch%d.[%#0.4x] = %#0.4x" % (int(argVal), addr, wval))
    
    return retVal


def checkDPSDPS(argLst):
    return True, 0


def cmdDPSDPS(argLst):

    retVal = True

    print ("Checking FPGA communication")
    
    strChan = "VIS72[24]"                                                       # one channel is enough, as there is only one set of lines
        
    Error = False
    
    wval = 0x5555
    dispWriteReg(strChan, 0x190, long(wval % 0xFFFF))                           # write to loop back register
    time.sleep(0.05)
    rval = dispReadReg(strChan, 0x194)                                          # read echoed data
    
    if rval != wval :
        print ("Error in looping 5555")
        Error = true
    
    wval = 0xAAAA
    dispWriteReg(strChan, 0x190, long(wval % 0xFFFF))
    time.sleep(0.05)
    rval = dispReadReg(strChan, 0x194)
    
    if rval != wval :
        print ("Error in looping AAAA")
        Error = true
        
    if Error == False :
        print ("Communication OK")
    
    return retVal


def checkDDRSRC(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdDDRSRC(argLst):

    retVal = True
    noErr = True
    
    print ("DDR Source Memory check")

    for argNum in argLst :
        print ("Channel %d" % int(argNum))
        strChan = "VIS72[%d]" % int(argNum)

        LoopErr = False;        
        
        print ("Walking 1")
        
        for i in range(31):
            wval = (1 << i)
            dispWriteReg(strChan, "DDR_SOURCE_POINTER", long(wval % 0xFFFF))
            time.sleep(0.05)
            dispWriteReg(strChan, "SOURCE_MEMORY_DATA", long(wval))
            time.sleep(0.05)
            
            rval = 0x5555
            dispWriteReg(strChan, "DDR_SOURCE_POINTER", long(wval % 0xFFFF))
            time.sleep(0.05)
            rval = dispReadReg(strChan, "SOURCE_MEMORY_DATA")
            if rval != wval :
                print ("Error Loc = ", phex(wval % 0xFFFF), ", EXP = ", phex(wval),", ACT = ", phex(rval))
                noErr = False
                LoopErr = True
                
        LoopErr = False;        
        
        print ("Walking 0")
        
        for i in range(31):
            wval = ~(1 << i)
            dispWriteReg(strChan, "DDR_SOURCE_POINTER", long(wval % 0xFFFF))
            time.sleep(0.05)
            dispWriteReg(strChan, "SOURCE_MEMORY_DATA", long(wval))
            time.sleep(0.05)
            
            rval = 0x5555
            dispWriteReg(strChan, "DDR_SOURCE_POINTER", long(wval % 0xFFFF))
            time.sleep(0.05)
            rval = dispReadReg(strChan, "SOURCE_MEMORY_DATA")
            if rval != wval :
                print ("Error Loc = ", phex(wval % 0xFFFF), ", EXP = ", phex(wval),", ACT = ", phex(rval))
                noErr = False
                LoopErr = True
        
    if noErr:
        print ("All OK")
        
    return retVal


def checkDDRCAP(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdDDRCAP(argLst):

    retVal = True
    noErr = True

    print ("DDR Capture Memory check")

    for argNum in argLst :
        print ("Channel %d" % int(argNum))
        strChan = "VIS72[%d]" % int(argNum)

        LoopErr = False;        
        
        print ("Walking 1")
        
        for i in range(31):
            wval = (1 << i)
            dispWriteReg(strChan, "DDR_CAPTURE_POINTER", wval % 0xFFFF)
            time.sleep(0.05)
            dispWriteReg(strChan, "CAPTURE_MEMORY_DATA", wval)
            time.sleep(0.05)
            
            rval = 0x5555
            dispWriteReg(strChan, "DDR_CAPTURE_POINTER", wval % 0xFFFF)
            time.sleep(0.05)
            rval = dispReadReg(strChan, "CAPTURE_MEMORY_DATA")
            if rval != wval :
                print ("Error Loc = ", phex(wval % 0xFFFF), ", EXP = ", phex(wval),", ACT = ", phex(rval))
                noErr = False
                LoopErr = True
                
        LoopErr = False;        
        
        print ("Walking 0")
        
        for i in range(31):
            wval = ~(1 << i)
            dispWriteReg(strChan, "DDR_CAPTURE_POINTER", wval % 0xFFFF)
            time.sleep(0.05)
            dispWriteReg(strChan, "CAPTURE_MEMORY_DATA", wval)
            time.sleep(0.05)
            
            rval = 0x5555
            dispWriteReg(strChan, "DDR_CAPTURE_POINTER", wval % 0xFFFF)
            time.sleep(0.05)
            rval = dispReadReg(strChan, "CAPTURE_MEMORY_DATA")
            if rval != wval :
                print ("Error Loc = ", phex(wval % 0xFFFF), ", EXP = ", phex(wval),", ACT = ", phex(rval))
                noErr = False
                LoopErr = True
        
    if noErr:
        print ("All OK")
        
    return retVal



def checkDPSCOM(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdDPSCOM(argLst):

    retVal = True
    noErr = True

    print ("FPGA <-> AD5560 communication check")

    wval = 0x5555
    print ("pattern %#0.4x" % wval)
    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        dispWriteReg(strChan, "AD5560_FIN_DAC_C", wval)
        time.sleep(0.05)
        rval = ReadAD5560Register(strChan, "AD5560_FIN_DAC_C")
        
        if rval != wval :
            print ("Error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False
        
    if noErr:
        print ("OK")
        
    wval = 0xAAAA
    print ("pattern %#0.4x" % wval)
    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        dispWriteReg(strChan, "AD5560_FIN_DAC_C", wval)
        time.sleep(0.05)
        rval = ReadAD5560Register(strChan, "AD5560_FIN_DAC_C")
        if rval != wval :
            print ("Error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False
        
    if noErr:
        print ("OK")
        
    
    return retVal


def checkDPSRESET(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdDPSRESET(argLst):

    retVal = True
    noErr = True

    print ("AD5560 reset check")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        wval = 0xFFFF0180
        dispWriteReg(strChan, "AD5560_COMP_REG2", wval)
        time.sleep(0.05)
        wval &= 0xFFFF      # remove mask
        rval = ReadAD5560Register(strChan, "AD5560_COMP_REG2")
        if rval != wval :
            print ("Before RESET error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False
        
        dispWriteReg(strChan, "RESET_AD5560", 0x00010001)
        time.sleep(0.5) # reset takes a while
        
        
        wval = 0x0110   # this is expected
        rval = 0x0001
        rval = ReadAD5560Register(strChan, "AD5560_COMP_REG2")
        if rval != wval :
            print ("After RESET error on %s EXP = %#0.4x, ACT = %#0.4x" % (strChan, wval, rval))
            noErr = False

    if noErr:
        print ("OK")
        
    return retVal


def checkFVCHECK(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFVCHECK(argLst):

    retVal = True

    print ("AD5560 Force Voltage check")
    print ("Use an external volt meter to check the output of each channel directly at the current sense resistor")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5)                                                         # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8000)                    # Enable DPS, Select 5uA range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x81800180)                    # Enable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000800)                    # Close DGS switch on AD5560
#        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010001)                     # Close DGS switch (old type)
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0xFFFF2893)                # Set AD5560 offset dac
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_M", 0xFFFFFFFF)                   # Overwrite cal values
        time.sleep(0.05)
        dispWriteReg(strChan, "AD5560_FIN_DAC_C", 0xFFFF8000)                    # Overwrite cal values
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x1500)                      # Write force value -2V
        time.sleep(0.05)
        
        print ("Measure channel %d output. Should be about -2V" % int(argNum))
        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA800)                    # Enable DPS, Select 0.5A range
        time.sleep(0.05)

        print ("Measure channel %d output. Should be about -2V" % int(argNum))
        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB000)                    # Enable DPS, Select 1A range
        time.sleep(0.05)

        print ("Measure channel %d output. Should be about -2V" % int(argNum))
        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8000)                    # Enable DPS, Select 5uA range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x3D10)                      # Write force value +2V
        time.sleep(0.05)

        print ("Measure channel %d output. Should be about +2V" % int(argNum))
        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x81800080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000000)                    # open DGS switch on AD5560
#        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)                     # Open DGS switch (old type)
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal


def checkCOMPCHK(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdCOMPCHK(argLst):

    retVal = True

    print ("AD5560 Force Voltage check")
    print ("Use an external volt meter to check the output of each channel directly at the current sense resistor")

    Error = False
    
    for argNum in argLst :
        
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5)                                                         # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA740)                    # Enable DPS, Select 25mA range, compare voltages
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x81800180)                    # Enable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)

#        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000800)                    # Close DGS switch on AD5560
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010001)                     # Close DGS switch (old type)
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0xFFFF2893)                # Set AD5560 offset dac
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_M", 0xFFFFFFFF)                   # Overwrite cal values
        time.sleep(0.05)
        dispWriteReg(strChan, "AD5560_FIN_DAC_C", 0xFFFF8000)                    # Overwrite cal values
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_CPL_DAC_X1", 0x2000)                      # comparator low
        time.sleep(0.1)                                                         # settling time

        dispWriteReg(strChan, "AD5560_CPH_DAC_X1", 0x3000)                      # comparator high
        time.sleep(0.1)                                                         # settling time

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x1800)                      # Write force low
        time.sleep(0.05)

        rval = dispReadReg(strChan, "TSU_LB_MODE")                              # read and clear alarms
        
        if ((rval & 0x0400) == 0x0400) :                                        # CPOL tripped
            print ("Error: CPOL tripped on low level")
            raw_input("Press Enter to continue...")
            Error = True

        if ((rval & 0x0800) == 0x0000) :                                        # CPOH tripped
            print ("Error: CPOH tripped on low level")
            raw_input("Press Enter to continue...")
            Error = True
                
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x2D00)                      # Write force value mid
        time.sleep(0.05)

        rval = dispReadReg(strChan, "TSU_LB_MODE")                              # read and clear alarms
        
        if ((rval & 0x0400) != 0x0400) :                                        # CPOL did not trip
            print ("Error: CPOL did not trip on mid level")
            raw_input("Press Enter to continue...")
            Error = True

        if ((rval & 0x0800) == 0x0000) :                                        # CPOH tripped
            print ("Error: CPOH tripped on mid level")
            raw_input("Press Enter to continue...")
            Error = True

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x4000)                      # Write force value high
        time.sleep(0.05)

        rval = dispReadReg(strChan, "TSU_LB_MODE")                              # read and clear alarms
        
        if ((rval & 0x0400) != 0x0400) :                                        # CPOL did not trip
            print ("Error: CPOL did not trip on high level")
            raw_input("Press Enter to continue...")
            Error = True

        if ((rval & 0x0800) == 0x0800) :                                        # CPOH did not trip
            print ("Error: CPOH did not trip on high level")
            raw_input("Press Enter to continue...")
            Error = True

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x81800080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
#        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000000)                    # open DGS switch on AD5560
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)                     # Open DGS switch (old type)
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    if Error == False :
        print ("ALL OK")
        
    return retVal


def checkFVMVCHK(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdFVMVCHK(argLst):

    retVal = True

    print ("DPS Force Voltage / Measure Voltage check")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)                       # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x81800180)                    # Enable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000800)                    # Close DGS switch on AD5560
#        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010001)                     # Close DGS switch (old type)
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0004)                 # Set ADC 16x averaging, no oversampling
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)                 # Set ADC to +/-10V range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0xFFFF2893)                # Set AD5560 offset dac
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_M", 0xFFFFFFFF)                   # Overwrite cal values
        time.sleep(0.05)
        dispWriteReg(strChan, "AD5560_FIN_DAC_C", 0xFFFF8000)                    # Overwrite cal values
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x1500)                      # Write force value -2V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = HextoMV(rval)
        print ("Raw measured value (expected -2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA800)                    # Enable DPS, Select 0.5A range
        time.sleep(0.05)

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = HextoMV(rval)
        print ("Raw measured value (expected -2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB000)                    # Enable DPS, Select 1A range
        time.sleep(0.05)

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = HextoMV(rval)
        print ("Raw measured value (expected -2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8000)                    # Enable DPS, Select 5uA range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x3D10)                      # Write force value +2V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.1)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV2 = HextoMV(rval)
        print ("Raw measured value (expected +2V) =  (%#0.8x)  %6.3f" % (rval, MV2))
        
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000000)                    # open DGS switch on AD5560
#        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)                     # Open DGS switch (old type)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal


def checkPVMCHECK(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdPVMCHECK(argLst):

    retVal = True

    print ("PVM Measure Voltage check")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)                       # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)                    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x81800180)                    # Enable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000800)                    # Close DGS switch on AD5560
#        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010001)                     # Close DGS switch (old type)
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0000)                 # Set ADC no averaging, no oversampling
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)                 # Set ADC to +/-10V range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0xFFFF2893)                # Set AD5560 offset dac
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_M", 0xFFFFFFFF)                   # Overwrite cal values
        time.sleep(0.05)
        dispWriteReg(strChan, "AD5560_FIN_DAC_C", 0xFFFF8000)                    # Overwrite cal values
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x1500)                      # Write force value -2V
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020002)                     # Close PVM bypass switch
        time.sleep(0.1)
        
        dispWriteReg(strChan, "PVM_MEASURE_CONFIG", 0xFFFF0C00)                 # Set PVM to 128 averaging, open NULL switch, sample period=11uS/Sample

        dispWriteReg(strChan, "PVM_SETTLING_DELAY", 0x03FF03FF)                 # Set PVM to +/-25V range, 1ms settling delay, no auto switch
        time.sleep(0.05)
        
        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)                  # Start PVM measurement
        time.sleep(0.5)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = PvmHextoMV(rval, 0)
        print ("Raw measured value (expected -2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x3D10)                      # Write force value +2V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0004)                  # Start PVM measurement
        time.sleep(0.5)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = PvmHextoMV(rval, 0)
        print ("Raw measured value (expected +2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00020000)                     # Open PVM bypass switch
        time.sleep(0.1)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000000)                    # open DGS switch on AD5560
#        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)                     # Open DGS switch (old type)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal


def checkCALRCHK(argLst):

    if argListSizeNeN(argLst, 0) :
        return False, argLst

    return True, argLst


def cmdCALRCHK(argLst):
    global spiPortSetup

    retVal = True

    print ("Check calibration resistors")
    print
    print ("Connect DMM to calibration bus. Make sure it is in 4-wire Resistance mode")
    
    raw_input("Press Enter to continue...")
    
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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to dmm
    ConnectSystemCalbus()


    print ("Checking cal segment 0")

    doSpiWrite(spiCap, [0x30, 0x01])                                            # Connect force line group 0 to cal bus
    doSpiWrite(spiCap, [0x29, 0x01])                                            # Connect sense line group 0 to cal bus
    time.sleep(0.5) # relay takes a while

    doSpiWrite(spiCap, [0x3C, 0x01])                                            # 0.5E (1A) on
    raw_input("Resistance should be 0.5E...")
    doSpiWrite(spiCap, [0x3C, 0x00])                                            # 0.5E (1A) off
    
    doSpiWrite(spiCap, [0x27, 0x01])                                            # 1.0E (500mA) on
    raw_input("Resistance should be 1.0E...")
    doSpiWrite(spiCap, [0x27, 0x00])                                            # 1.0E (500mA) off
    
    doSpiWrite(spiCap, [0x3D, 0x01])                                            # 100E (25mA) on
    raw_input("Resistance should be 100E...")
    doSpiWrite(spiCap, [0x3D, 0x00])                                            # 100E (25mA) off

    doSpiWrite(spiCap, [0x26, 0x01])                                            # 1k (2.5mA) on
    raw_input("Resistance should be 1k...")
    doSpiWrite(spiCap, [0x26, 0x00])                                            # 1k (2.5mA) off

    doSpiWrite(spiCap, [0x3E, 0x01])                                            # 10k (250uA) on
    raw_input("Resistance should be 10k...")
    doSpiWrite(spiCap, [0x3E, 0x00])                                            # 10k (250uA) off

    doSpiWrite(spiCap, [0x3F, 0x01])                                            # 100k (25uA) on
    raw_input("Resistance should be 100k...")
    doSpiWrite(spiCap, [0x3F, 0x00])                                            # 100k (25uA) off

    doSpiWrite(spiCap, [0x25, 0x01])                                            # 499k (5uA) on
    raw_input("Resistance should be 499k...")
    doSpiWrite(spiCap, [0x25, 0x00])                                            # 499k (5uA) off

    doSpiWrite(spiCap, [0x28, 0x01])                                            # connect INF (0A) low
    doSpiWrite(spiCap, [0x34, 0x01])                                            # connect INF (0A) high
    raw_input("Resistance should be INF...")
    doSpiWrite(spiCap, [0x28, 0x00])                                            # disconnect INF (0A) low
    doSpiWrite(spiCap, [0x34, 0x00])                                            # dis connect INF (0A) high


    doSpiWrite(spiCap, [0x30, 0x00])                                            # Disconnect force line group 0 from cal bus
    doSpiWrite(spiCap, [0x29, 0x00])                                            # Disconnect sense line group 0 from cal bus
    time.sleep(0.5) # relay takes a while


    print ("Checking cal segment 1")

    doSpiWrite(spiCap, [0x2E, 0x01])                                            # Connect force line group 1 to cal bus
    doSpiWrite(spiCap, [0x32, 0x01])                                            # Connect sense line group 1 to cal bus
    time.sleep(0.5) # relay takes a while

    doSpiWrite(spiCap, [0x3C, 0x01])                                            # 0.5E (1A) on
    raw_input("Resistance should be 0.5E...")
    doSpiWrite(spiCap, [0x3C, 0x00])                                            # 0.5E (1A) off
    
    doSpiWrite(spiCap, [0x27, 0x01])                                            # 1.0E (500mA) on
    raw_input("Resistance should be 1.0E...")
    doSpiWrite(spiCap, [0x27, 0x00])                                            # 1.0E (500mA) off
    
    doSpiWrite(spiCap, [0x3D, 0x01])                                            # 100E (25mA) on
    raw_input("Resistance should be 100E...")
    doSpiWrite(spiCap, [0x3D, 0x00])                                            # 100E (25mA) off

    doSpiWrite(spiCap, [0x26, 0x01])                                            # 1k (2.5mA) on
    raw_input("Resistance should be 1k...")
    doSpiWrite(spiCap, [0x26, 0x00])                                            # 1k (2.5mA) off

    doSpiWrite(spiCap, [0x3E, 0x01])                                            # 10k (250uA) on
    raw_input("Resistance should be 10k...")
    doSpiWrite(spiCap, [0x3E, 0x00])                                            # 10k (250uA) off

    doSpiWrite(spiCap, [0x3F, 0x01])                                            # 100k (25uA) on
    raw_input("Resistance should be 100k...")
    doSpiWrite(spiCap, [0x3F, 0x00])                                            # 100k (25uA) off

    doSpiWrite(spiCap, [0x25, 0x01])                                            # 499k (5uA) on
    raw_input("Resistance should be 499k...")
    doSpiWrite(spiCap, [0x25, 0x00])                                            # 499k (5uA) off

    doSpiWrite(spiCap, [0x28, 0x01])                                            # connect INF (0A) low
    doSpiWrite(spiCap, [0x34, 0x01])                                            # connect INF (0A) high
    raw_input("Resistance should be INF...")
    doSpiWrite(spiCap, [0x28, 0x00])                                            # disconnect INF (0A) low
    doSpiWrite(spiCap, [0x34, 0x00])                                            # dis connect INF (0A) high

    doSpiWrite(spiCap, [0x2E, 0x00])                                            # Disconnect force line group 1 from cal bus
    doSpiWrite(spiCap, [0x32, 0x00])                                            # Disconnect sense line group 1 from cal bus
    time.sleep(0.5) # relay takes a while


    print ("Checking cal segment 2")

    doSpiWrite(spiCap, [0x36, 0x01])                                            # Connect force line group 2 to cal bus
    doSpiWrite(spiCap, [0x37, 0x01])                                            # Connect sense line group 2 to cal bus
    time.sleep(0.5) # relay takes a while

    doSpiWrite(spiCap, [0x3C, 0x01])                                            # 0.5E (1A) on
    raw_input("Resistance should be 0.5E...")
    doSpiWrite(spiCap, [0x3C, 0x00])                                            # 0.5E (1A) off
    
    doSpiWrite(spiCap, [0x27, 0x01])                                            # 1.0E (500mA) on
    raw_input("Resistance should be 1.0E...")
    doSpiWrite(spiCap, [0x27, 0x00])                                            # 1.0E (500mA) off
    
    doSpiWrite(spiCap, [0x3D, 0x01])                                            # 100E (25mA) on
    raw_input("Resistance should be 100E...")
    doSpiWrite(spiCap, [0x3D, 0x00])                                            # 100E (25mA) off

    doSpiWrite(spiCap, [0x26, 0x01])                                            # 1k (2.5mA) on
    raw_input("Resistance should be 1k...")
    doSpiWrite(spiCap, [0x26, 0x00])                                            # 1k (2.5mA) off

    doSpiWrite(spiCap, [0x3E, 0x01])                                            # 10k (250uA) on
    raw_input("Resistance should be 10k...")
    doSpiWrite(spiCap, [0x3E, 0x00])                                            # 10k (250uA) off

    doSpiWrite(spiCap, [0x3F, 0x01])                                            # 100k (25uA) on
    raw_input("Resistance should be 100k...")
    doSpiWrite(spiCap, [0x3F, 0x00])                                            # 100k (25uA) off

    doSpiWrite(spiCap, [0x25, 0x01])                                            # 499k (5uA) on
    raw_input("Resistance should be 499k...")
    doSpiWrite(spiCap, [0x25, 0x00])                                            # 499k (5uA) off

    doSpiWrite(spiCap, [0x28, 0x01])                                            # connect INF (0A) low
    doSpiWrite(spiCap, [0x34, 0x01])                                            # connect INF (0A) high
    raw_input("Resistance should be INF...")
    doSpiWrite(spiCap, [0x28, 0x00])                                            # disconnect INF (0A) low
    doSpiWrite(spiCap, [0x34, 0x00])                                            # dis connect INF (0A) high

    doSpiWrite(spiCap, [0x36, 0x00])                                            # Disconnect force line group 2 from cal bus
    doSpiWrite(spiCap, [0x37, 0x00])                                            # Disconnect sense line group 2 from cal bus
    time.sleep(0.5) # relay takes a while


    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()
    
    return retVal


def checkCALDPS(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdCALDPS(argLst):
    global spiPortSetup

    retVal = True

    print ("DPS <-> calibration connection and MV check")
    print
    print ("Connect DMM to calibration bus. Make sure it is in Measure Voltage mode")
    
    raw_input("Press Enter to continue...")
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    # Spi access is only available at the Cap level.
    instr._cap.setS("Select", "Spi1")                                           # Select the bus needed.
    spiCap = instr._cap.getArea("SpiDebug")    
    
    spiCap.setI("Speed", 10)                                                    # Select 10MHz speed.
    spiCap.setI("Mode",  0)                                                     # Select SPI mode0 for protocol.
    
    for dgrp in spiPortSetup:
        spiCap.setOarray("Data", 0, dgrp)                                       # write (addr,data) bytes.


    # connect DMM through THCTL
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    for argNum in argLst :
    
        # connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x01])                                    # connect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x01])                                    # connect B0 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x01])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x01])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x01])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x01])                                    # connect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x01])                                    # connect B1 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x01])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x01])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x01])                                    # connect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x01])                                    # connect B2 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x01])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x01])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x01])                                # B2 G2 sense on

        # connect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x01])                                        # Connect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x01])                                        # Connect cal bus LoF - LoS

        time.sleep(0.5)                                                         # relays takes a while

        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5)                                                         # reset and relays take a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)                    # Enable DPS, Select 5uA range, Meas_out to VSENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x81800180)                    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)                     # Close Force photomos
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0000)                 # Set ADC no averaging, no oversampling
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)                 # Set ADC to +/-10V range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0xFFFF2893)                # Set AD5560 offset dac
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_M", 0xFFFFFFFF)                   # Overwrite cal values
        time.sleep(0.05)
        dispWriteReg(strChan, "AD5560_FIN_DAC_C", 0xFFFF8000)                    # Overwrite cal values
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x1500)                      # Write force value -2V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = HextoMV(rval)
        print ("Raw measured value (expected -2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        print ("Measure DMM voltage. Should be about -2V")
        print ("If not, check AD5560 power and connection and cal circuit")
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFA940)                    # Enable DPS, Select 0.5A range
        time.sleep(0.05)

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = HextoMV(rval)
        print ("Raw measured value (expected -2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        print ("Measure DMM voltage. Should be about -2V")
        print ("If not, check R009_Cx_Gx_Bx")
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB140)                    # Enable DPS, Select 1A range
        time.sleep(0.05)

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV1 = HextoMV(rval)
        print ("Raw measured value (expected -2V) =  (%#0.8x)  %6.3f" % (rval, MV1))
        
        print ("Measure DMM voltage. Should be about -2V")
        print ("If not, check R008_Cx_Gx_Bx")
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)                    # Enable DPS, Select 5uA range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000800)                    # Close DGS switch on AD5560
        time.sleep(0.05)
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS
        
        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x3D10)                      # Write force value +2V
        time.sleep(0.05)
        
        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.1)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MV2 = HextoMV(rval)
        print ("Raw measured value (expected +2V) =  (%#0.8x)  %6.3f" % (rval, MV2))
        
        print ("Measure DMM voltage. Should be about +2V")
        print ("If not, check DGS switch")
        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0x08000000)                    # Open DGS switch on AD5560
        time.sleep(0.05)
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force photomos 
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)                    # Power down Force Amplifier
        time.sleep(0.05)

        # disconnect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x00])                                        # disconnect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS

        # disconnect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x00])                                    # disconnect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x00])                                    # disconnect B0 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x00])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x00])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x00])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x00])                                    # disconnect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x00])                                    # disconnect B1 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x00])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x00])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x00])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x00])                                    # disconnect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x00])                                    # disconnect B2 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x00])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x00])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x00])                                # B2 G2 sense on

        time.sleep(0.5)                                                         # relays takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()

    return retVal


def checkDPSLOOP(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdDPSLOOP(argLst):
    global spiPortSetup

    retVal = True

    print ("DPS <-> calibration connection check")
    print
    print ("Connect DMM to calibration bus. Make sure it is in Measure Voltage mode")
    
    raw_input("Press Enter to continue...")
    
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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB140)    # Enable DPS, Select 5uA range
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8180)    # Enable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0005)     # Close Force relay, connect DGS to GND
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OFFSET_DAC_X", 0x8000)                    # Set offset; span is from -4.06V to 21.56V
        time.sleep(0.05)

        for hloop in xrange(0, 10):
            
            hVal = DpsFVtoHex(0.0 + 2.0 * hloop)                                          # Force ~0V

            dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))                # Write force value
            time.sleep(0.1) #settling time
                

            print ("Measure DMM voltage")
            raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)     # Open  Force photomos disconnect DGS from GND
        time.sleep(0.05)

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


def checkPCLQ4LO(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdPCLQ4LO(argLst):

    retVal = True

    print ("PCL Q4 low current check")

    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
    print ("Set Keithley to +1V and 100mA current clamp")
    
    raw_input("Press Enter to continue...")
    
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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to dmm
    ConnectSystemCalbus()
    
    for argNum in argLst :
        # connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x01])                                    # connect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x01])                                    # connect B0 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x01])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x01])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x01])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x01])                                    # connect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x01])                                    # connect B1 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x01])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x01])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x01])                                    # connect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x01])                                    # connect B2 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x01])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x01])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x01])                                # B2 G2 sense on

        # connect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x01])                                        # Connect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x01])                                        # Connect cal bus LoF - LoS

        time.sleep(0.5)                                                         # relays take a while

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)                     # Close Force photomos
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_SET_LEVEL", 0xFFFF262B)                      # program DUT voltage to 0V (DUT_VOLTAGE = -2.93 + 3.93 * DAC_VOLTAGE)
        time.sleep(0.05)                                                        # DAC_VOLTAGE is from 0V to +5V

        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0000)                 # PCL ADC no averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)                 # PCL ADC shortest delay
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                         # Set current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                         # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030002)                        # Select Q4 low
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                        # Gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                        # Connect PCL Q4 low
        time.sleep(0.05)

        time.sleep(0.25)                                                        # wait to stabilize

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0002)                  # Start PCL measurement
        time.sleep(0.1)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MI = PclHextoMI(rval)
        print (" Measured value (expected 0.006A) =  (%#0.8x)  %6.3f" % (rval, MI))

        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0FFF)                        # Set low current level to 10% FSR
        time.sleep(0.05)

        time.sleep(0.25)                                                        # wait to stabilize

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0002)                  # Start PCL measurement
        time.sleep(0.2)                                                         # wait for measurement
        
        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MI = PclHextoMI(rval)
        print (" Measured value (expected 0.066A) =  (%#0.8x)  %6.3f" % (rval, MI))

        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set low current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force photomos
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                        # UnGate LT1970A
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                        # Disconnect PCL Q4 low
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                        # Select disconnect
        time.sleep(0.05)

        # disconnect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x00])                                        # disconnect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS

        # disconnect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x00])                                    # disconnect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x00])                                    # disconnect B0 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x00])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x00])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x00])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x00])                                    # disconnect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x00])                                    # disconnect B1 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x00])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x00])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x00])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x00])                                    # disconnect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x00])                                    # disconnect B2 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x00])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x00])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x00])                                # B2 G2 sense on

        time.sleep(0.5)                                                         # relays takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()
    
    return retVal


def checkPCLQ4HI(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdPCLQ4HI(argLst):

    retVal = True

    print ("PCL Q4 high current check")

    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
    print ("Set Keithley to +1V and 100mA current clamp")
    
    raw_input("Press Enter to continue...")
    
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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to dmm
    ConnectSystemCalbus()
    
    for argNum in argLst :
        # connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x01])                                    # connect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x01])                                    # connect B0 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x01])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x01])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x01])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x01])                                    # connect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x01])                                    # connect B1 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x01])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x01])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x01])                                    # connect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x01])                                    # connect B2 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x01])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x01])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x01])                                # B2 G2 sense on

        # connect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x01])                                        # Connect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x01])                                        # Connect cal bus LoF - LoS

        time.sleep(0.5)                                                         # relays take a while

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF8080)                    # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00040004)                     # Close Force photomos
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_LEVEL", 0xFFFF262B)                      # program DUT voltage to 0V (DUT_VOLTAGE = -2.93 + 3.93 * DAC_VOLTAGE)
        time.sleep(0.05)                                                        # DAC_VOLTAGE is from 0V to +5V
        
        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_GAIN", 0x8000)                         # Set high current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_HI_OFFSET", 0x0000)                       # Set high current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0000)                 # PCL ADC no averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)                 # PCL ADC shortest delay
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                         # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030003)                        # Select Q4 high
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                        # gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                        # Connect PCL Q4 HI/LO 
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set low current level to 10% FSR
        time.sleep(0.05)
        
        time.sleep(0.25)                                                        # wait to stabilize

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0002)                  # Start PCL measurement
        time.sleep(0.1)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MI = 2.0 * PclHextoMI(rval)
        print (" Measured value (expected 0.006A) =  (%#0.8x)  %6.3f" % (rval, MI))

        raw_input("Press Enter to continue (Set current) ...")

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0FFF)                        # Set low current level to 10% FSR
        time.sleep(0.05)

        time.sleep(0.25)                                                        # wait to stabilize

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0002)                  # Start PCL measurement
        time.sleep(0.1)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MI = 2.0 * PclHextoMI(rval)
        print (" Measured value (expected 0.066A) =  (%#0.8x)  %6.3f" % (rval, MI))

        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set low current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force relay
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                        # UnGate LT1970A
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                        # Disconnect PCL Q4 low
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                        # Select disconnect
        time.sleep(0.05)

        # disconnect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x00])                                        # disconnect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS

        # disconnect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x00])                                    # disconnect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x00])                                    # disconnect B0 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x00])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x00])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x00])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x00])                                    # disconnect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x00])                                    # disconnect B1 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x00])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x00])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x00])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x00])                                    # disconnect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x00])                                    # disconnect B2 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x00])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x00])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x00])                                # B2 G2 sense on

        time.sleep(0.5)                                                         # relays takes a while

    # remove cal bus
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()
    
    return retVal


def checkPCLQ2(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdPCLQ2(argLst):

    retVal = True

    print ("PCL Q2 current check")
    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
    print ("Set Keithley to -1V and 100mA current clamp")
    
    raw_input("Press Enter to continue...")
    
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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to dmm
    ConnectSystemCalbus()
    
    for argNum in argLst :
        # connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x01])                                    # connect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x01])                                    # connect B0 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x01])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x01])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x01])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x01])                                    # connect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x01])                                    # connect B1 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x01])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x01])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x01])                                    # connect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x01])                                    # connect B2 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x01])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x01])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x01])                                # B2 G2 sense on

        # connect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x01])                                        # Connect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x01])                                        # Connect cal bus LoF - LoS

        time.sleep(0.5)                                                         # relays take a while

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)                     # Close Force photomos
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_LEVEL", 0xFFFF262B)                      # program DUT voltage to 0V (DUT_VOLTAGE = -2.93 + 3.93 * DAC_VOLTAGE)
        time.sleep(0.05)                                                        # DAC_VOLTAGE is from 0V to +5V

        dispWriteReg(strChan, "PCL_Q2_GAIN", 0x8000)                            # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_OFFSET", 0x0000)                          # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0000)                 # PCL ADC no averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)                 # PCL ADC shortest delay
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                         # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030001)                        # Select Q2
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                        # gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                        # Connect PCL Q2 
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.05)

        time.sleep(0.25)                                                        # wait to stabilize

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0002)                  # Start PCL measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")

        MI = PclHextoMI(rval)
        print (" Measured value (expected 0.006A) =  (%#0.8x)  %6.3f" % (rval, MI))

        raw_input("Press Enter to continue...")
        
        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0FFF)                        # Set low current level to 10% FSR
        time.sleep(0.05)

        time.sleep(0.25)                                                        # wait to stabilize
    
        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0002)                  # Start PCL measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")
        
        MI = PclHextoMI(rval)
        print (" Measured value (expected 0.066A) =  (%#0.8x)  %6.3f" % (rval, MI))

        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set low current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0xFFFF0000)                        # Disconnect and disable PCL
        time.sleep(0.05)

        # disconnect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x00])                                        # disconnect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS

        # disconnect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x00])                                    # disconnect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x00])                                    # disconnect B0 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x00])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x00])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x00])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x00])                                    # disconnect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x00])                                    # disconnect B1 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x00])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x00])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x00])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x00])                                    # disconnect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x00])                                    # disconnect B2 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x00])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x00])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x00])                                # B2 G2 sense on

        time.sleep(0.5)                                                         # relays takes a while


    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()
    
    return retVal


def checkPCLDUTV(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdPCLDUTV(argLst):

    retVal = True

    print ("PCL Programmable DUT voltage check")

    print ("Connect Agilent 3458A to cal bus")
    
    raw_input("Press Enter to continue...")
    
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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to dmm
    ConnectSystemCalbus()
    
    for argNum in argLst :
        # connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x01])                                    # connect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x01])                                    # connect B0 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x01])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x01])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x01])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x01])                                    # connect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x01])                                    # connect B1 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x01])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x01])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x01])                                    # connect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x01])                                    # connect B2 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x01])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x01])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x01])                                # B2 G2 sense on

        # connect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x01])                                        # Connect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x01])                                        # Connect cal bus LoF - LoS

        time.sleep(0.5)                                                         # relays take a while

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)                     # Close Force photomos
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_SET_LEVEL", 0xFFFF262B)                      # program DUT voltage to 0V (DUT_VOLTAGE = -2.93 + 3.93 * DAC_VOLTAGE)
        time.sleep(0.05)                                                        # DAC_VOLTAGE is from 0V to +5V

        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_MEASURE_CONFIG", 0xFFFF0000)                 # PCL ADC no averaging, no oversampling
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SETTLING_DELAY", 0xFFFF0000)                 # PCL ADC shortest delay
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                         # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00030002)                        # Select Q4 low
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080008)                        # Gate LT1970A
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00040004)                        # Connect PCL Q4 low
        time.sleep(0.05)

        print (" Check DMM voltage, should be about 0V")

        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_LEVEL", 0xFFFF5686)                      # program DUT voltage to -2.5V (DUT_VOLTAGE = -2.93 + 3.93 * DAC_VOLTAGE)
        time.sleep(0.05)                                                        # DAC_VOLTAGE is from 0V to +5V
        
        print (" Check DMM voltage, should be about -2.5V")

        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_LEVEL", 0xFFFF8E65)                      # program DUT voltage to +8V (DUT_VOLTAGE = -2.93 + 3.93 * DAC_VOLTAGE)
        time.sleep(0.05)                                                        # DAC_VOLTAGE is from 0V to +5V
        
        print (" Check DMM voltage, should be about +8V")

        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "PCL_SET_LEVEL", 0xFFFF262B)                      # program DUT voltage to 0V (DUT_VOLTAGE = -2.93 + 3.93 * DAC_VOLTAGE)
        time.sleep(0.05)                                                        # DAC_VOLTAGE is from 0V to +5V
        
        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set low current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                     # Open Force photomos
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0x00080000)                        # UnGate LT1970A
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00040000)                        # Disconnect PCL Q4 low
        time.sleep(0.05)
        
        dispWriteReg(strChan, "PCL_CONNECT", 0x00030000)                        # Select disconnect
        time.sleep(0.05)

        # disconnect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x00])                                        # disconnect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS

        # disconnect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x00])                                    # disconnect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x00])                                    # disconnect B0 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x00])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x00])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x00])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x00])                                    # disconnect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x00])                                    # disconnect B1 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x00])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x00])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x00])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x00])                                    # disconnect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x00])                                    # disconnect B2 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x00])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x00])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x00])                                # B2 G2 sense on

        time.sleep(0.5)                                                         # relays takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()
    
    return retVal


def checkPCLQ4HI(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def checkPCLQ4GANG(argLst):

    if argListSizeNeN(argLst, 0) :
        return False, argLst

    return True, argLst


def cmdPCLQ4GANG(argLst):

    retVal = True

    print ("PCL Q4 high gang current check")

    print ("Please connect High current PSU to the load board")
    
    raw_input("Press Enter to continue...")
    
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()

    # don't use cal circuit for this

    strChan24 = "VIS72[42]"     # !! NOTE CHANNEL 24 is blown up !!
    strChan25 = "VIS72[25]"
    strChan32 = "VIS72[32]"
    strChan33 = "VIS72[33]"

    dispWriteReg(strChan24, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier
    dispWriteReg(strChan25, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier
    dispWriteReg(strChan32, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier
    dispWriteReg(strChan33, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier
    time.sleep(0.05)

    dispWriteReg(strChan24, "AD5560_DPS_REG1", 0xFFFF0000)            # Disable DPS, Select 5uA range, Disable Meas_out
    dispWriteReg(strChan25, "AD5560_DPS_REG1", 0xFFFF0000)            # Disable DPS, Select 5uA range, Disable Meas_out
    dispWriteReg(strChan32, "AD5560_DPS_REG1", 0xFFFF0000)            # Disable DPS, Select 5uA range, Disable Meas_out
    dispWriteReg(strChan33, "AD5560_DPS_REG1", 0xFFFF0000)            # Disable DPS, Select 5uA range, Disable Meas_out
    time.sleep(0.05)

    dispWriteReg(strChan24, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
    dispWriteReg(strChan25, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
    dispWriteReg(strChan32, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
    dispWriteReg(strChan33, "AD5560_DPS_REG2", 0xFFFF8080)           # Disable 10k force/sense resistor, SYS_xxx closed, Guard to Hi-Z
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_VPROT_POS_GAIN", 0x8000)             # Set VProt positive gain to 1
    dispWriteReg(strChan25, "PCL_VPROT_POS_GAIN", 0x8000)             # Set VProt positive gain to 1
    dispWriteReg(strChan32, "PCL_VPROT_POS_GAIN", 0x8000)             # Set VProt positive gain to 1
    dispWriteReg(strChan33, "PCL_VPROT_POS_GAIN", 0x8000)             # Set VProt positive gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_VPROT_POS_OFFSET", 0x8000)           # Set VProt positive offset to 0
    dispWriteReg(strChan25, "PCL_VPROT_POS_OFFSET", 0x8000)           # Set VProt positive offset to 0
    dispWriteReg(strChan32, "PCL_VPROT_POS_OFFSET", 0x8000)           # Set VProt positive offset to 0
    dispWriteReg(strChan33, "PCL_VPROT_POS_OFFSET", 0x8000)           # Set VProt positive offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_VPROT_NEG_GAIN", 0x8000)             # Set VProt negative gain to 1
    dispWriteReg(strChan25, "PCL_VPROT_NEG_GAIN", 0x8000)             # Set VProt negative gain to 1
    dispWriteReg(strChan32, "PCL_VPROT_NEG_GAIN", 0x8000)             # Set VProt negative gain to 1
    dispWriteReg(strChan33, "PCL_VPROT_NEG_GAIN", 0x8000)             # Set VProt negative gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_VPROT_NEG_OFFSET", 0x8000)           # Set VProt negative offset to 0
    dispWriteReg(strChan25, "PCL_VPROT_NEG_OFFSET", 0x8000)           # Set VProt negative offset to 0
    dispWriteReg(strChan32, "PCL_VPROT_NEG_OFFSET", 0x8000)           # Set VProt negative offset to 0
    dispWriteReg(strChan33, "PCL_VPROT_NEG_OFFSET", 0x8000)           # Set VProt negative offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_Q4_LO_GAIN", 0x8000)                 # Set low current gain to 1
    dispWriteReg(strChan25, "PCL_Q4_LO_GAIN", 0x8000)                 # Set low current gain to 1
    dispWriteReg(strChan32, "PCL_Q4_LO_GAIN", 0x8000)                 # Set low current gain to 1
    dispWriteReg(strChan33, "PCL_Q4_LO_GAIN", 0x8000)                 # Set low current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_Q4_LO_OFFSET", 0x0000)               # Set low current offset to 0
    dispWriteReg(strChan25, "PCL_Q4_LO_OFFSET", 0x0000)               # Set low current offset to 0
    dispWriteReg(strChan32, "PCL_Q4_LO_OFFSET", 0x0000)               # Set low current offset to 0
    dispWriteReg(strChan33, "PCL_Q4_LO_OFFSET", 0x0000)               # Set low current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_Q4_HI_GAIN", 0x8000)                 # Set high current gain to 1
    dispWriteReg(strChan25, "PCL_Q4_HI_GAIN", 0x8000)                 # Set high current gain to 1
    dispWriteReg(strChan32, "PCL_Q4_HI_GAIN", 0x8000)                 # Set high current gain to 1
    dispWriteReg(strChan33, "PCL_Q4_HI_GAIN", 0x8000)                 # Set high current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_Q4_HI_OFFSET", 0x0000)               # Set high current offset to 0
    dispWriteReg(strChan25, "PCL_Q4_HI_OFFSET", 0x0000)               # Set high current offset to 0
    dispWriteReg(strChan32, "PCL_Q4_HI_OFFSET", 0x0000)               # Set high current offset to 0
    dispWriteReg(strChan33, "PCL_Q4_HI_OFFSET", 0x0000)               # Set high current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_MEASURE_CONFIG", 0xFFFF0000)         # PCL ADC no averaging, no oversampling
    dispWriteReg(strChan25, "PCL_MEASURE_CONFIG", 0xFFFF0000)         # PCL ADC no averaging, no oversampling
    dispWriteReg(strChan32, "PCL_MEASURE_CONFIG", 0xFFFF0000)         # PCL ADC no averaging, no oversampling
    dispWriteReg(strChan33, "PCL_MEASURE_CONFIG", 0xFFFF0000)         # PCL ADC no averaging, no oversampling
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_SETTLING_DELAY", 0xFFFF0000)         # PCL ADC shortest delay
    dispWriteReg(strChan25, "PCL_SETTLING_DELAY", 0xFFFF0000)         # PCL ADC shortest delay
    dispWriteReg(strChan32, "PCL_SETTLING_DELAY", 0xFFFF0000)         # PCL ADC shortest delay
    dispWriteReg(strChan33, "PCL_SETTLING_DELAY", 0xFFFF0000)         # PCL ADC shortest delay
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_SET_CURRENT", 0x0000)                # Set current level to minimum
    dispWriteReg(strChan25, "PCL_SET_CURRENT", 0x0000)                # Set current level to minimum
    dispWriteReg(strChan32, "PCL_SET_CURRENT", 0x0000)                # Set current level to minimum
    dispWriteReg(strChan33, "PCL_SET_CURRENT", 0x0000)                # Set current level to minimum
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_STATUS", 0x00010001)                 # Clear alarm, if present
    dispWriteReg(strChan25, "PCL_STATUS", 0x00010001)                 # Clear alarm, if present
    dispWriteReg(strChan32, "PCL_STATUS", 0x00010001)                 # Clear alarm, if present
    dispWriteReg(strChan33, "PCL_STATUS", 0x00010001)                 # Clear alarm, if present
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_CONNECT", 0x00030003)                # Select Q4 high
    dispWriteReg(strChan25, "PCL_CONNECT", 0x00030003)                # Select Q4 high
    dispWriteReg(strChan32, "PCL_CONNECT", 0x00030003)                # Select Q4 high
    dispWriteReg(strChan33, "PCL_CONNECT", 0x00030003)                # Select Q4 high
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_CONNECT", 0x00040004)                # gate LT1970A
    dispWriteReg(strChan25, "PCL_CONNECT", 0x00040004)                # gate LT1970A
    dispWriteReg(strChan32, "PCL_CONNECT", 0x00040004)                # gate LT1970A
    dispWriteReg(strChan33, "PCL_CONNECT", 0x00040004)                # gate LT1970A
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_CONNECT", 0x00080008)                # Connect PCL Q4 HI/LO 
    dispWriteReg(strChan25, "PCL_CONNECT", 0x00080008)                # Connect PCL Q4 HI/LO 
    dispWriteReg(strChan32, "PCL_CONNECT", 0x00080008)                # Connect PCL Q4 HI/LO 
    dispWriteReg(strChan33, "PCL_CONNECT", 0x00080008)                # Connect PCL Q4 HI/LO 
    time.sleep(0.05)

    raw_input("Press Enter to continue (Set current) ...")

#    dispWriteReg(strChan24, "PCL_SET_CURRENT", 0x3DA9)                # Set low current level to 0.25A
#    dispWriteReg(strChan25, "PCL_SET_CURRENT", 0x3DA9)                # Set low current level to 0.25A
#    dispWriteReg(strChan32, "PCL_SET_CURRENT", 0x3DA9)                # Set low current level to 0.25A
#    dispWriteReg(strChan33, "PCL_SET_CURRENT", 0x3DA9)                # Set low current level to 0.25A
#    dispWriteReg(strChan24, "PCL_SET_CURRENT", 0x7B52)                # Set low current level to 0.5A
#    dispWriteReg(strChan25, "PCL_SET_CURRENT", 0x7B52)                # Set low current level to 0.5A
#    dispWriteReg(strChan32, "PCL_SET_CURRENT", 0x7B52)                # Set low current level to 0.5A
#    dispWriteReg(strChan33, "PCL_SET_CURRENT", 0x7B52)                # Set low current level to 0.5A
    dispWriteReg(strChan24, "PCL_SET_CURRENT", 0xF6A4)                # Set low current level to 1.0A
    dispWriteReg(strChan25, "PCL_SET_CURRENT", 0xF6A4)                # Set low current level to 1.0A
    dispWriteReg(strChan32, "PCL_SET_CURRENT", 0xF6A4)                # Set low current level to 1.0A
    dispWriteReg(strChan33, "PCL_SET_CURRENT", 0xF6A4)                # Set low current level to 1.0A
    time.sleep(0.05)

    dispWriteReg(strChan24, "START_MEASUREMENT", 0xFFFF0002)          # Start PCL measurement
    time.sleep(0.1)                                                 # wait for measurement

    rval = dispReadReg(strChan24, "MEASURED_VALUE")

    MI = 2.0 * PclHextoMI(rval)
    print (" Measured value (expected 1A) =  (%#0.8x)  %6.3f" % (rval, MI))

    raw_input("Press Enter to continue...")

    dispWriteReg(strChan24, "PCL_SET_CURRENT", 0x0000)                # Set low current level to minimum
    dispWriteReg(strChan25, "PCL_SET_CURRENT", 0x0000)                # Set low current level to minimum
    dispWriteReg(strChan32, "PCL_SET_CURRENT", 0x0000)                # Set low current level to minimum
    dispWriteReg(strChan33, "PCL_SET_CURRENT", 0x0000)                # Set low current level to minimum
    time.sleep(0.05)

    dispWriteReg(strChan24, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
    dispWriteReg(strChan25, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
    dispWriteReg(strChan32, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
    dispWriteReg(strChan33, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
    dispWriteReg(strChan25, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
    dispWriteReg(strChan32, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
    dispWriteReg(strChan33, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_CONNECT", 0x00040000)                # Disconnect PCL Q4 low
    dispWriteReg(strChan25, "PCL_CONNECT", 0x00040000)                # Disconnect PCL Q4 low
    dispWriteReg(strChan32, "PCL_CONNECT", 0x00040000)                # Disconnect PCL Q4 low
    dispWriteReg(strChan33, "PCL_CONNECT", 0x00040000)                # Disconnect PCL Q4 low
    time.sleep(0.05)

    dispWriteReg(strChan24, "PCL_CONNECT", 0x00030000)                # Select disconnect
    dispWriteReg(strChan25, "PCL_CONNECT", 0x00030000)                # Select disconnect
    dispWriteReg(strChan32, "PCL_CONNECT", 0x00030000)                # Select disconnect
    dispWriteReg(strChan33, "PCL_CONNECT", 0x00030000)                # Select disconnect
    time.sleep(0.05)

    return retVal


def checkPCLQ4LOMOD(argLst):

    if argListSizeNeN(argLst, 0) :
        return False, argLst

    return True, argLst


def cmdPCLQ4LOMOD(argLst):
    retVal = True

    print ("PCL Q4 low modifications check")

    raw_input("Press Enter to continue...")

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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to dmm
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    doSpiWrite(spiCap, [0x2D, 0x01]) # Connect force to sense line without load resistor
    time.sleep(0.5) # relay takes a while

    # only channel 40
    
    # connect the sense lines
    doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

    strChan40 = "VIS72[40]"
    strChan41 = "VIS72[41]"
    
    # setup channel 41; it's the control channel
    dispWriteReg(strChan41, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier
    time.sleep(0.05)

    dispWriteReg(strChan41, "AD5560_DPS_REG1", 0xFFFF0000)            # Disable DPS, Select 5uA range, Disable Meas_out
    time.sleep(0.05)

    dispWriteReg(strChan41, "AD5560_DPS_REG2", 0xFFFF0080)           # Disable 10k force/sense resistor, SYS_xxx open, Guard to Hi-Z
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_Q4_LO_GAIN", 0x8000)                 # Set low current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_Q4_LO_OFFSET", 0x0000)               # Set low current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_Q4_HI_GAIN", 0x8000)                 # Set high current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_Q4_HI_OFFSET", 0x0000)               # Set high current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_Q2_GAIN", 0x8000)                 # Set high current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_Q2_OFFSET", 0x0000)               # Set high current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_SET_CURRENT", 0x0000)                # Set current level to minimum
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_STATUS", 0x00010001)                 # Clear alarm, if present
    time.sleep(0.05)

    dispWriteReg(strChan41, "PCL_CONNECT", 0x00030003)                # Select Q4 for channel 41, because we need both DACs
    
    dispWriteReg(strChan41, "PCL_Q4_LO_OFFSET", 0x1000)               # +2.18 DUT voltage
    dispWriteReg(strChan41, "PCL_Q4_HI_OFFSET", 0x7000)               # some protect voltage
    
    dispWriteReg(strChan41, "PCL_SET_CURRENT", 0x0000)                # Set value to 0; we will use the offset register


    # continue with channel 40

    dispWriteReg(strChan40, "AD5560_SYS_CTRL", 0xFFFF0200)            # Power up Force Amplifier
    time.sleep(0.05)
    
    dispWriteReg(strChan40, "AD5560_DPS_REG1", 0xFFFF0000)            # Disable DPS, Select 5uA range, Disable Meas_out
    time.sleep(0.05)

    dispWriteReg(strChan40, "SWITCH_CONTROL", 0xFFFF0004)             # Close Force relay
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_VPROT_POS_GAIN", 0x79DA)             # Set VProt positive gain to 0.952
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_VPROT_POS_OFFSET", 0x8000)           # Set VProt positive offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_VPROT_NEG_GAIN", 0x79DA)             # Set VProt negative gain to 0.952
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_VPROT_NEG_OFFSET", 0x8000)           # Set VProt negative offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_Q4_LO_GAIN", 0x8000)                 # Set low current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_Q4_LO_OFFSET", 0x0000)               # Set low current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_Q4_HI_GAIN", 0x8000)                 # Set high current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_Q4_HI_OFFSET", 0x0000)               # Set high current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_Q2_GAIN", 0x8000)                 # Set high current gain to 1
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_Q2_OFFSET", 0x0000)               # Set high current offset to 0
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_MEASURE_CONFIG", 0xFFFF0000)         # PCL ADC no averaging, no oversampling
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_SETTLING_DELAY", 0xFFFF0000)         # PCL ADC shortest delay
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_SET_CURRENT", 0x0000)                # Set current level to minimum
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_STATUS", 0x00010001)                 # Clear alarm, if present
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_CONNECT", 0x00030003)                # Select Q4 low
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_CONNECT", 0x00080008)                # Gate LT1970A
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_CONNECT", 0x00040004)                # Connect PCL Q4 low
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_SET_CURRENT", 0x0000)                # Set low current level to 10% FSR
    
    time.sleep(0.25)                                                # wait to stabilize

    dispWriteReg(strChan40, "START_MEASUREMENT", 0xFFFF0002)          # Start PCL measurement
    time.sleep(0.1)                                                 # wait for measurement

    rval = dispReadReg(strChan40, "MEASURED_VALUE")
    
    MI = PclHextoMI(rval)
    print (" Measured value (expected 0.006A) =  (%#0.8x)  %6.3f" % (rval, MI))

    raw_input("Press Enter to continue...")
    
    dispWriteReg(strChan40, "PCL_SET_CURRENT", 0xF6A4)                # Set low current level to 10% FSR
#        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x24ED)                # Set low current level to 10% FSR
    time.sleep(0.05)

    time.sleep(0.25)                                                # wait to stabilize

    dispWriteReg(strChan40, "START_MEASUREMENT", 0xFFFF0002)          # Start PCL measurement
    time.sleep(0.2)                                                 # wait for measurement
        
    rval = dispReadReg(strChan40, "MEASURED_VALUE")
    
    MI = PclHextoMI(rval)
    print (" Measured value (expected 0.050A) =  (%#0.8x)  %6.3f" % (rval, MI))

    raw_input("Press Enter to continue...")
    
    dispWriteReg(strChan40, "PCL_SET_CURRENT", 0x0000)                # Set low current level to minimum
    time.sleep(0.05)

    dispWriteReg(strChan40, "PCL_CONNECT", 0x00080000)                # UnGate LT1970A
    time.sleep(0.05)
    
    dispWriteReg(strChan40, "PCL_CONNECT", 0x00040000)                # Disconnect PCL Q4 low
    time.sleep(0.05)
    
    dispWriteReg(strChan40, "PCL_CONNECT", 0x00030000)                # Select disconnect
    time.sleep(0.05)

    raw_input("Press Enter to continue...")

    dispWriteReg(strChan40, "SWITCH_CONTROL", 0xFFFF0000)             # Open Force relay
    time.sleep(0.05)

    # disconnect the sense lines
    doSpiWrite(spiCap, [0x2E, 0x00])                         # Group 1 sense off
    doSpiWrite(spiCap, [0x2F, 0x00])                         # Group 2 sense off
    doSpiWrite(spiCap, [0x30, 0x00])                         # Group 3 sense off

    doSpiWrite(spiCap, [0x2D, 0x00]) # disconnect force and sense line
    doSpiWrite(spiCap, [0x24, 0x00]) # disconnect force line
    doSpiWrite(spiCap, [0x31, 0x00]) # disconnect sense line
    time.sleep(0.5) # relay takes a while

    # remove cal bus from dmm
    DisconnectSystemCalbus()

    # disconnect DMM through THCTL
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()
    
    return retVal


def checkPCLPOVP(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst

def cmdPCLPOVP(argLst):

    retVal = True
    
    print ("PCL positive over voltage protection check")
    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
    print ("Set Keithley to +0.5V and 20mA current clamp")
    
    raw_input("Press Enter to continue...")
    
    for argNum in argLst :
        # connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x01])                                    # connect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x01])                                    # connect B0 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x01])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x01])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x01])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x01])                                    # connect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x01])                                    # connect B1 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x01])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x01])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x01])                                    # connect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x01])                                    # connect B2 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x01])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x01])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x01])                                # B2 G2 sense on

        # connect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x01])                                        # Connect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x01])                                        # Connect cal bus LoF - LoS

        time.sleep(0.5)                                                         # relays take a while

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_GAIN", 0x8000)                         # Set Q4 low current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q4_LO_OFFSET", 0x0000)                       # Set Q4 low current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                         # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0xFFFF0002)                        # Select Q4 low
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0xFFFF000E)                        # Connect PCL Q4 and gate LT1970A
        time.sleep(0.05)

        rval = dispReadReg(strChan, "PCL_STATUS")
        
        print ("Alarm status = %#0.8x" % (rval))

        print ("turn up the voltage to about 9V and check for disconnect and alarm")

        line = ''
        while line != 'e' :
            line = raw_input('Input command (e to end loop):').lstrip(' ').rstrip(' ')
            if line == 'e' :
                continue

            rval = dispReadReg(strChan, "PCL_STATUS")
            
            print ("Alarm status = %#0.8x" % (rval))

        
        dispWriteReg(strChan, "PCL_CONNECT", 0xFFFF0000)                        # Disconnect and disable PCL
        time.sleep(0.05)

        # disconnect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x00])                                        # disconnect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS

        # disconnect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x00])                                    # disconnect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x00])                                    # disconnect B0 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x00])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x00])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x00])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x00])                                    # disconnect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x00])                                    # disconnect B1 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x00])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x00])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x00])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x00])                                    # disconnect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x00])                                    # disconnect B2 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x00])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x00])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x00])                                # B2 G2 sense on

        time.sleep(0.5)                                                         # relays takes a while

    return retVal


def checkPCLNOVP(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdPCLNOVP(argLst):

    retVal = True

    print ("PCL negative over voltage protection check")
    print ("Please connect Keithley 2400 SourceMeter instead of Agilent 3458A")
    print ("Set Keithley to -0.5V and 20mA current clamp")

    raw_input("Press Enter to continue...")
    
    for argNum in argLst :
        # connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x01])                                    # connect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x01])                                    # connect B0 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x01])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x01])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x01])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x01])                                    # connect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x01])                                    # connect B1 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x01])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x01])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x01])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x01])                                    # connect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x01])                                    # connect B2 sense line to cal bus
    
            # connect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x01])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x01])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x01])                                # B2 G2 sense on

        # connect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x01])                                        # Connect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x01])                                        # Connect cal bus LoF - LoS

        time.sleep(0.5)                                                         # relays take a while

        strChan = "VIS72[%d]" % int(argNum)

        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)                    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)                    # Disable DPS, Select 5uA range, Disable Meas_out
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_POS_GAIN", 0x8000)                     # Set VProt positive gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_POS_OFFSET", 0x0000)                   # Set VProt positive offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_GAIN", 0x8000)                     # Set VProt negative gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_VPROT_NEG_OFFSET", 0x0000)                   # Set VProt negative offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_GAIN", 0x8000)                            # Set Q2 current gain to 1
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_Q2_OFFSET", 0x0000)                          # Set Q2 current offset to 0
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_SET_CURRENT", 0x0000)                        # Set current level to minimum
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_STATUS", 0x00010001)                         # Clear alarm, if present
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0xFFFF0001)                        # Select Q2 low
        time.sleep(0.05)

        dispWriteReg(strChan, "PCL_CONNECT", 0xFFFF000D)                        # Connect PCL Q2 and gate LT1970A
        time.sleep(0.05)

        rval = dispReadReg(strChan, "PCL_STATUS")
        
        print ("Alarm status = %#0.8x" % (rval))

        print ("turn up (down) the voltage to about - 3V and check for disconnect and alarm")

        line = ''
        while line != 'e' :
            line = raw_input('Input command (e to end loop):').lstrip(' ').rstrip(' ')
            if line == 'e' :
                continue

            rval = dispReadReg(strChan, "PCL_STATUS")
            
            print ("Alarm status = %#0.8x" % (rval))

        
        dispWriteReg(strChan, "PCL_CONNECT", 0xFFFF0000)                        # Disconnect and disable PCL
        time.sleep(0.05)

        # disconnect force - sense without a load resistor
        doSpiWrite(spiCap, [0x28, 0x00])                                        # disconnect cal bus HiF - HiS
        doSpiWrite(spiCap, [0x34, 0x00])                                        # disconnect cal bus LoF - LoS

        # dis connect correct force and sense lines
        if (int(argNum) >=  0) and (int(argNum) <= 23) :                        # first block
            doSpiWrite(spiCap, [0x30, 0x00])                                    # disconnect B0 force line to cal bus
            doSpiWrite(spiCap, [0x29, 0x00])                                    # disconnect B0 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >=  0) and (int(argNum) <=  7) :                    # first group of 8
                doSpiWrite(spiCap, [0x2A, 0x00])                                # B0 G0 sense on
            if (int(argNum) >=  8) and (int(argNum) <= 15)  :                   # second group of 8
                doSpiWrite(spiCap, [0x2D, 0x00])                                # B0 G1 sense on
            if (int(argNum) >= 16) and (int(argNum) <= 23)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2B, 0x00])                                # B0 G2 sense on
                
        if (int(argNum) >= 24) and (int(argNum) <= 47) :                        # second block
            doSpiWrite(spiCap, [0x3E, 0x00])                                    # disconnect B1 force line to cal bus
            doSpiWrite(spiCap, [0x32, 0x00])                                    # disconnect B1 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 24) and (int(argNum) <= 31) :                    # first group of 8
                doSpiWrite(spiCap, [0x31, 0x00])                                # B1 G0 sense on
            if (int(argNum) >= 32) and (int(argNum) <= 39)  :                   # second group of 8
                doSpiWrite(spiCap, [0x33, 0x00])                                # B1 G1 sense on
            if (int(argNum) >= 40) and (int(argNum) <= 47)  :                   # third group of 8
                doSpiWrite(spiCap, [0x2F, 0x00])                                # B1 G2 sense on
                
        if (int(argNum) >= 48) and (int(argNum) <= 71) :                        # third block
            doSpiWrite(spiCap, [0x36, 0x00])                                    # disconnect B2 force line to cal bus
            doSpiWrite(spiCap, [0x37, 0x00])                                    # disconnect B2 sense line to cal bus
    
            # disconnect the correct local sense line
            if (int(argNum) >= 48) and (int(argNum) <= 55) :                    # first group of 8
                doSpiWrite(spiCap, [0x3B, 0x00])                                # B2 G0 sense on
            if (int(argNum) >= 56) and (int(argNum) <= 63)  :                   # second group of 8
                doSpiWrite(spiCap, [0x3A, 0x00])                                # B2 G1 sense on
            if (int(argNum) >= 64) and (int(argNum) <= 71)  :                   # third group of 8
                doSpiWrite(spiCap, [0x38, 0x00])                                # B2 G2 sense on

        time.sleep(0.5)                                                         # relays takes a while

    return retVal


def checkAUXON(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdAUXON(argLst):

    retVal = True

    print ("Auxiliary relay ON")

    for argNum in argLst:
        strChan = "VIS72[%d]" % int(argNum)
        dispWriteReg(strChan, "BYPASS_DRIVE", 0x00010001)
        time.sleep(0.05)

    return retVal


def checkAUXOFF(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdAUXOFF(argLst):

    retVal = True

    print ("Auxiliary relay OFF")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        dispWriteReg(strChan, "BYPASS_DRIVE", 0x00010000)
        time.sleep(0.05)

    return retVal


def checkCBON(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdCBON(argLst):

    retVal = True

    print ("CBIT ON")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        dispWriteReg(strChan, "CBIT_DRIVE", 0x00010001)
        time.sleep(0.05)

    return retVal


def checkCBOFF(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdCBOFF(argLst):

    retVal = True

    print ("CBIT OFF")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        dispWriteReg(strChan, "CBIT_DRIVE", 0x00010000)
        time.sleep(0.05)

    return retVal


def checkTEMPCHK(argLst):

    retVal, switchLst = checkChanNum(argLst)

    return retVal, switchLst


def cmdTEMPCHK(argLst):

    retVal = True

    print ("Temperature check")
    
    TOI2c = instr.getI2cBus('CpiId')                                            # Get handle to board inlet/outlet sensors
    TOI2c.writeRaw([0x90,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x91],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("Outlet sensor = ", phex(bit16Value), bit16Value/255.0)

    TOI2c.writeRaw([0x92,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x93],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("Inlet sensor = ", phex(bit16Value), bit16Value/255.0)

    TOI2c = instr.getI2cBus('CpiB1')                                            # Get handle to PVM I2C busses
    TOI2c.writeRaw([0x94,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x95],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("PVM0 sensor 0 = ", phex(bit16Value), bit16Value/255.0)

    TOI2c.writeRaw([0x96,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x97],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("PVM0 sensor 1 = ", phex(bit16Value), bit16Value/255.0)

    TOI2c.writeRaw([0x98,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x99],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("PVM1 sensor 0 = ", phex(bit16Value), bit16Value/255.0)

    TOI2c.writeRaw([0x9A,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x9B],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("PVM1 sensor 1 = ", phex(bit16Value), bit16Value/255.0)
   
    TOI2c.writeRaw([0x9C,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x9D],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("PVM2 sensor 0 = ", phex(bit16Value), bit16Value/255.0)

    TOI2c.writeRaw([0x9E,0],1,0)                                                # Set pointer to 0 to assure temp is read.
    TOI2c.writeRaw([0x9F],1,0)                                                  # Trigger read of temp.
    byteArrayResults = TOI2c.readRaw(2,0,1)                                     # Reads and closes transaction with Stop
    bit16Value = byteArrayResults[1] + byteArrayResults[0] * 0x100
    print ("PVM2 sensor 1 = ", phex(bit16Value), bit16Value/255.0)

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)                  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0180)                    # Select 5uA range, Enable Meas_out, Meas_out to TSENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0700)                 # Set ADC 128x averaging, no oversampling
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)                 # Set ADC to +/-10V range
        time.sleep(0.05)

        dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)                  # Start DPS measurement
        time.sleep(0.2)                                                         # wait for measurement

        rval = dispReadReg(strChan, "MEASURED_VALUE")                           # Read measured voltage
        
        MV = HextoMV(rval)
        
        Temp = ((MV - 1.54) / 0.0047) + 25                                      # Convert to C

        print ("Chan%d measured temperature = %f C" % (int(argNum), Temp))
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)

    return retVal


def checkDPSLOS(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdDPSLOS(argLst):

    retVal = True

    print ("DPS Low sense check")
    print ("Connect HiS and HiF and place PSU between GND and LoS")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)     # Open DGS switch
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x89FD)      # Write force value +1V
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DGS_DAC", 12000)      # Write force value +1V
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0000)      # Set ADC no averaging, no oversampling
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
        time.sleep(0.05)

        print ("Measure channel %d output. Should be about +1V" % int(argNum))
        print ("Then turn up the voltage to about if DGS Error bits (b10) change")

        line = ''
        while line != 'e' :
            dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)       # Start DPS measurement
            time.sleep(0.2)                                              # wait for measurement
    
            rval = dispReadReg(strChan, "MEASURED_VALUE")
            
            MV1 = HextoMV(rval)
            print ("Raw measured value =  (%#0.8x)  %6.3f" % (rval, MV1))
            
            dispWriteReg(strChan, "READ_HW_REGISTER", 0x0FFF050C)
            time.sleep(0.05)
            
            rval = dispReadReg(strChan, 0x050C)

            print ("alarm status = %#0.8x" % (rval))


            line = raw_input('Input command (e to end loop):').lstrip(' ').rstrip(' ')
            if line == 'e' :
                continue

        print ("Now closing DGS switch")
        raw_input("Press Enter to continue...")

        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010001)     # Close DGS switch
        time.sleep(0.05)
        
        raw_input("Check voltage and press Enter to continue...")

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)     # Open DGS switch
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal

def checkDPSHIS(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdDPSHIS(argLst):

    retVal = True

    print ("DPS Low sense check")
    print ("Connect GND and LOS and place PSU between HiF and HiS")

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)  # Reset AD5560
        time.sleep(0.5) # reset takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0200)    # Power up Force Amplifier
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)     # Open DGS switch
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF8140)    # Enable DPS, Select 5uA range, Enable Meas_out, Meas_out to VSENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", 0x89FD)      # Write force value +1V
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_OSD_DAC_X", 12000)      # Write force value +1V
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_MEASURE_CONFIG", 0xFFFF0000)      # Set ADC no averaging, no oversampling
        time.sleep(0.05)
        
        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
        time.sleep(0.05)

        print ("Measure channel %d output. Should be about +1V" % int(argNum))
        print ("Then turn up the voltage to about if OSD Error bits (b13) change")

        line = ''
        while line != 'e' :
            dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)       # Start DPS measurement
            time.sleep(0.2)                                              # wait for measurement
    
            rval = dispReadReg(strChan, "MEASURED_VALUE")
            
            MV1 = HextoMV(rval)
            print ("Raw measured value =  (%#0.8x)  %6.3f" % (rval, MV1))
            
            dispWriteReg(strChan, "READ_HW_REGISTER", 0x0FFF050C)
            time.sleep(0.05)
            
            rval = dispReadReg(strChan, 0x050C)

            print ("alarm status = %#0.8x" % (rval))


            line = raw_input('Input command (e to end loop):').lstrip(' ').rstrip(' ')
            if line == 'e' :
                continue

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0000)    # Disable DPS
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_DPS_REG2", 0xFFFF0080)    # Disable 10k force/sense resistor, Guard to Hi-Z
        time.sleep(0.05)
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0x00010000)     # Open DGS switch
        time.sleep(0.05)
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF0000)    # Power down Force Amplifier
        time.sleep(0.05)
        
    return retVal


def checkDPSMISTAB(argLst):

    retVal, switchLst = checkChanNum(argLst)

    size = len(switchLst)
    if size > 1:
        printError('Only one channel is allowed')
        retVal = False

    return retVal, switchLst


def cmdDPSMISTAB(argLst):

    retVal = True

    print ("DPS Measure current stability check")
    print ("Attach thermo couple to MI resistor and use Keithley 2400 as load (1A)")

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
    ThctlConnectDmmForce_R()
    ThctlConnectDmmSense()
    
    # connect cal bus to local cal bus
    ConnectSystemCalbus()
    
    doSpiWrite(spiCap, [0x24, 0x01]) # Connect force line to cal bus
    doSpiWrite(spiCap, [0x31, 0x01]) # Connect sense line to cal bus
    time.sleep(0.5) # relay takes a while

    for argNum in argLst :
        strChan = "VIS72[%d]" % int(argNum)
        
        dispWriteReg(strChan, "RESET_AD5560", 0xFFFF0001)              # Reset AD5560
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

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFF0120)            # Disable DPS, Select 5uA range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        doSpiWrite(spiCap, [0x2D, 0x01])                            # no resistor on 
        time.sleep(0.5)                                             # relay takes a while
        
        dispWriteReg(strChan, "AD5560_SYS_CTRL", 0xFFFF2200)        # Power up Force Amplifier, MEASOUT gain = 0.2, MI Gain = 20
        time.sleep(0.05)

        dispWriteReg(strChan, "AD5560_DPS_REG1", 0xFFFFB120)        # Enable DPS, Select EXT1 range, Enable Meas_out, Meas_out to ISENSE
        time.sleep(0.05)

        dispWriteReg(strChan, "DPS_SETTLING_DELAY", 0xFFFF0100)      # Set ADC to +/-10V range
        time.sleep(0.05)

        # connect the sense lines
        if (int(argNum) > 23) and (int(argNum) < 32) : # first group of 8
            doSpiWrite(spiCap, [0x2E, 0x01])                         # Group 1 sense on
        if (int(argNum) > 31) and (int(argNum) < 40)  : # second group of 8
            doSpiWrite(spiCap, [0x2F, 0x01])                         # Group 2 sense on
        if (int(argNum) > 39) and (int(argNum) < 48)  : # third group of 8
            doSpiWrite(spiCap, [0x30, 0x01])                         # Group 3 sense on

        hVal = DpsFVtoHex(0.0)                                          # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))             # Write force value
        time.sleep(0.1) #settling time
        
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0004)               # Close Force relay
        time.sleep(0.05)

        hVal = DpsFVtoHex(0.25)

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
        time.sleep(0.1)                                                 # settling time
                
        line = ''
        while line != 'e' :
            dispWriteReg(strChan, "START_MEASUREMENT", 0xFFFF0001)       # Start DPS measurement
            time.sleep(0.2)                                              # wait for measurement
    
            rval = dispReadReg(strChan, "MEASURED_VALUE")
            
            MI =  DpsHextoMI(rval, 20, 6)

            print ("Raw measured value =  (%#0.8x)  %11.7f" % (rval, MI))
            
            line = raw_input('Input command (e to end loop):').lstrip(' ').rstrip(' ')
            if line == 'e' :
                continue
                
        hVal = DpsFVtoHex(0.0)                                          # Force ~0V

        dispWriteReg(strChan, "AD5560_FIN_DAC_X1", int(hVal))           # Write force value
        time.sleep(0.1) #settling time
                
        dispWriteReg(strChan, "SWITCH_CONTROL", 0xFFFF0000)                 # Open Force relay, disconnect DGS from GND
        time.sleep(0.05)

        # always switch off all resistors
        doSpiWrite(spiCap, [0x2D, 0x00])                         # no resistor off 
        doSpiWrite(spiCap, [0x2B, 0x00])                         # 499k off
        doSpiWrite(spiCap, [0x2A, 0x00])                         # 100k off
        doSpiWrite(spiCap, [0x29, 0x00])                         # 10k off
        doSpiWrite(spiCap, [0x28, 0x00])                         # 1k off
        doSpiWrite(spiCap, [0x27, 0x00])                         # 100E off
        doSpiWrite(spiCap, [0x26, 0x00])                         # 1E off
        doSpiWrite(spiCap, [0x25, 0x00])                         # 0.5E off
                    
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
    ThctlDisconnectDmmForce()
    ThctlDisconnectDmmSense()
    
    return retVal


def ReadAD5560Register(strChan, regStr):
    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    
    hwReg = reg.getFuncAddr(regStr)
    
    dispWriteReg(strChan, "READ_HW_REGISTER", 0x3FF0080 | hwReg)                # Tell firmware to get this register from the AD5560                   
    
    regVal = dispReadReg(strChan, hwReg)                                        # read register contents
    
    return regVal



################################################
# MAIN:

if __name__ == "__main__":
    """
        Main entry.
    """

    rsrc = TesterBus.Resource("PHX_VIS72")
    instr = rsrc.getInstrument()
    dispInstr(instr)
    
    print ("*******************************************************")

    partNum = instr.getInstrId().getPartNum()
   
    if '1534' in partNum :
        
        # get handle to THCTL and update global
        InstrSlot.setSlots('PHX_THCTL', 'Seg2')
        assignReg, assignInstr = InstrSlot.setInstrument('_Slot30.PHX_THCTL', 'PHX_THCTL', 'Seg2') 
        globals()["Thctl_Reg"]  = assignReg
        globals()["instrThctl"] = assignInstr
    
        # disconnect all THCTL relays for safety
        #ThctlOpenAll()
        #ResetAll()
    
        showHelp()
        getCommand()
        
    else :
        print
        print
        print ("ERROR")
        print
        print ("This bring-up script is meant for the 72-Channel Hawk, with part number 974-1534")
        print ("The board currently in the system has part number ", partNum)
    
