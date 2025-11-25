#!/usr/bin/python3
import os, sys, subprocess
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from MultiWave import *

# --------------------------------------------------
debug = 0
filename = ""
regPrefix = ""
lastResource = ""
loopMax = 1
indentation = ""

usage = """PlayCommands:
Usage: PlayCommands.py -file=cmd.play [-loop=n]
    
This script takes in commands from file and executes them as play list.
The output of the script may be saved as a play list file.
In the case of infinite looping, use CRTL^C to terminate the script and its child processes if any.

required Parameters:
  -file=cmd.play : command play list filename

Optional Parameters:
  -loop=n        : loop n times the play list commands, default = 1
  -debug         : To print additional debug information

Play list file command syntax (commands are case incensitive):
- r    address [pin]
  read address [pin]
    read register address for pin
    pin may be ommited if 'resource pin' was priorly called

- w     address [pin] data
  write address [pin] data
    write data to register address for pin
    pin may be ommited if 'resource pin' was priorly called

- ra         AD5522address [pin]
  readAD5522 AD5522address [pin]
    read AD5522 register AD5522address for pin
    pin may be ommited if 'resource pin' was priorly called

- resource pin
    set resource pin for all subsequent commands

- reg_prefix prefix
    append 'prefix.' to all subsequent register addresses

- e    command
  exec command
    execute command

Example of play list file:
r MultiWave.DMD.MW_IC.IC_DAC_PMU_VFORCE Slot9.AWG_1_P
resource Slot9.DIG_2_P
r MultiWave.DMD.MW_IC.IC_ADC_PMU_VFORCE    # inline comment here
w MultiWave.DMD.MW_IC.IC_DAC_PMU_VFORCE Slot9.AWG_1_P 0x0000
e PlayCommands.py -file=cmd1.play
e PlayCommands.py -file=cmd2.play -loop=3
e DumpPpmu.py

reg_prefix MultiWave.DMD.MW_IC
R IC_DAC_PMU_VFORCE Slot9.AWG_1_P
read IC_DAC_PMU_VFORCE Slot9.AWG_3_N
W IC_DAC_PMU_VFORCE Slot9.AWG_4_P 0x0000
write IC_DAC_PMU_VFORCE Slot9.DIG_1_P 0x0000
r 0xC84 Slot9.DIG_2_P
w 0xC88 Slot9.AWG_1_P 0x0
# Write DAC AD5522 registers
w IC_PMU_DBG_WRREQ 0x11C80000

# Read DAC AD5522 registers
ra 0x11C80000 Slot9.AWG_1_P


file cmd1.play:
w MultiWave.DMD.MW_IC.IC_DAC_PMU_VFORCE Slot9.AWG_1_P 0x0000
r MultiWave.DMD.MW_IC.IC_DAC_PMU_VFORCE Slot9.AWG_1_P
e PlayCommands.py -file=cmd2.play -loop=4
r MultiWave.DMD.MW_IC.IC_DAC_PMU_VFORCE Slot9.AWG_1_P


file cmd2.play:
r MultiWave.DMD.MW_IC.IC_DAC_PMU_VFORCE Slot9.AWG_1_P
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global debug
    global filename
    global loopMax
    global indentation
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if argc <= 1:
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if cmd == "-debug": debug = 1
            else: err = 1
        elif len(asplit) != 2: err = 1
        elif cmd == "-debug":
            debug = int(asplit[1])   # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif cmd == "-file":
            filename = asplit[1]
        elif cmd == "-loop":
            loopMax = int(asplit[1]) # loop is always decimal (Base10)
            if loopMax < 0:
                err = 1
        elif cmd == "-indent":
            indentation = asplit[1]
        elif cmd == "-caphost": pass # CAP picks this up.
        elif cmd == "-capport": pass # CAP picks this up.
        else: err = 1

    return err != 0

#------------------------------------------------------------------------------
# channel         0           1           2           3 = mask
addrOffset = 0x00040000, 0x00048000, 0x00050000, 0x00058000
def decodeAddr(channel, address):
    #addrOffset[channel] takes precedence over existing selection in address
    return address & ~addrOffset[3] | addrOffset[channel]

def decodeRegName(channel, regName):
    global indentation
    pos = regName.rfind('_')
#    print "decodeRegName c=", channel, "pos=",pos, "r=",regName, "l=",len(regName)-2

    if pos == -1: # string regName always has '_'
        return decodeAddr(channel, int(regName,0))

    if (channel == 0):
        return regName[:pos] if (pos == len(regName)-2) else regName
    return "%s_%d" % (regName[:pos] if (pos == len(regName)-2) else regName, channel)

#--------------------------------------------------------------------------------------
def SeparateRegAndSlot(command):
    global regPrefix
    global lastResource
    
    slotPosition = command.find(" Slot")
    if slotPosition != -1:
        regName = command[:slotPosition]
        resName = command[slotPosition+1:]
    else:
        regName = command
        resName = lastResource

    if regName.find('.') == -1 and regName.find('_') != -1 and regPrefix != "":  ## Missing register prefix (e.g., HIST_CSR), Need to prepend regPrefix
        regName = regPrefix + "." + regName

    channel = TesterBus.Resource(resName).getFirstRsrcItem().getRelativeIndex() >> 2
    return (decodeRegName(channel, regName), resName)

#--------------------------------------------------------------------------------------
def SeparateRegAndSlotAndValue(command):
    global regPrefix
    global lastResource
    global indentation

    slotPosition = command.find(" Slot")
    spacePosition = command.find(" ", slotPosition + 1)

    if slotPosition != -1 and spacePosition != -1:  ## "w REGNAME Slot Value"
        regName = command[:slotPosition]
        resName = command[slotPosition+1:spacePosition]
        value   = command[spacePosition+1:]
    elif slotPosition == -1 and spacePosition != -1: ## "w REGNAME Value"
        regName = command[:spacePosition]
        resName = lastResource
        value   = command[spacePosition+1:]
    else:
        print(indentation+"Invalid command: ", command)
        print(indentation+"Valid command format: w REGNAME Slot# Value")

    if regName.find('.') == -1 and regName.find('_') != -1 and regPrefix != "":  ## Missing register prefix (e.g., HIST_CSR), Need to prepend regPrefix
        regName = regPrefix + "." + regName

    channel = TesterBus.Resource(resName).getFirstRsrcItem().getRelativeIndex() >> 2
    return (decodeRegName(channel, regName), resName, value)

#--------------------------------------------------------------------------------------
def executeReadCommand(line):
    global indentation
    #print "r >>>%s<<" % (line)

    commentPosition = line.find("#")
    if commentPosition != -1:
        line = line[:commentPosition]

    (regName, resName) = SeparateRegAndSlot(line.strip())
    reg.setResource(resName)
    value = reg.read(regName) & 0xFFFFFFFF
    if type(regName) != type(""):
        print(indentation+"r 0x%x %s\t# --> 0x%08x (%d)" % (regName, resName, value, value))
    else:
        print(indentation+"r %s %s\t# --> 0x%08x (%d)" % (regName, resName, value, value))

#--------------------------------------------------------------------------------------
def executeWriteCommand(line):
    global indentation
    # print "w >>>%s<<" % (line)

    commentPosition = line.find("#")
    if commentPosition != -1:
        line = line[:commentPosition]

    (regName, resName, value) = SeparateRegAndSlotAndValue(line.strip())
    value = int(value, 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
    reg.setResource(resName)
    reg.write(regName, value)
    if type(regName) != type(""):
        print(indentation+"w 0x%x %s 0x%08x" % (regName, resName, value))
    else:
        print(indentation+"w %s %s 0x%08x" % (regName, resName, value))

#--------------------------------------------------------------------------------------
def executeReadAD5522Command(line):
    global lastResource
    global indentation
    # print "ra >>>%s<<" % (line)

    commentPosition = line.find("#")
    if commentPosition != -1:
        line = line[:commentPosition]

    line = line.strip()
    slotPosition = line.find(" Slot")

    if slotPosition != -1:
        address = line[:slotPosition]
        resName = line[slotPosition+1:]
    else:
        address = line
        resName = lastResource

    address = int(address, 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
    reg.setResource(resName)
    channel = TesterBus.Resource(resName).getFirstRsrcItem().getRelativeIndex() >> 1
    reg.write(decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_RD), address)
    time.sleep(20e-6)
    dbgDatAddr = decodeAddr(channel, DMD.MW_IC.IC_PMU_DBG_DAT)
    value = reg.read(dbgDatAddr) & 0xFFFFFFFF
    if TesterBus.isSimMode() :
        value = DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV
    # poll max 10 times for valid data
    maxLoop = 10
    while (maxLoop > 0 and
           (value & (DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_ACTIVE | DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV)) != DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAV) :
        time.sleep(2e-6)
        value = reg.read(dbgDatAddr) & 0xFFFFFFFF
        maxLoop -= 1

    val = (value & DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT) >> DMD.MW_IC.IC_PMU_DBG_DAT_IC_PMU_DBG_DAT_RDAT_OFFSET
    print(indentation+"ra 0x%08x %s\t# --> 0x%08x (%d)" % (address, resName, value, val))

#--------------------------------------------------------------------------------------
def executeExecCommand(line):
    global indentation
    print(indentation+"e", line)

    commentPosition = line.find("#")
    if commentPosition != -1:
        line = line[:commentPosition]

    line = line.strip()
    if line.find("PlayCommands") != -1:
        line += ' -indent="'+indentation+' "'

    # subprocess.run not available prior to python 3.5
    try:
        subprocess.check_call(line, shell=True)
    except subprocess.CalledProcessError as e:
        print("Error: " + str(e.returncode))

#--------------------------------------------------------------------------------------
def playCommands(filename):
    global regPrefix
    global lastResource
    global loopMax
    global indentation

    ## Read the whole file in commands list
    f = open(filename)
    commands = f.read().splitlines()
    f.close

    for loop in range(loopMax):
        if loopMax > 1:
            print(indentation + "# loop", (loop+1), "of", str(loopMax))
            indentation += ' '
        for line in commands:
            #print "Line: ", line
            line = line.strip()
            lineu = line.upper()
            if line:
                #print "Non-Empty Line: ", line
                if lineu.startswith("R "):
                    executeReadCommand(line[2:])
                elif lineu.startswith("READ "):
                    executeReadCommand(line[5:])
                elif lineu.startswith("W "):
                    executeWriteCommand(line[2:])
                elif lineu.startswith("WRITE "):
                    executeWriteCommand(line[6:])
                elif lineu.startswith("RA "):
                    executeReadAD5522Command(line[3:])
                elif lineu.startswith("READAD5522 "):
                    executeReadAD5522Command(line[11:])
                elif lineu.startswith("REG_PREFIX "):
                    # print "REG_PREFIX: >>>%s<<<" % (line[11:])
                    regPrefix = line[11:]
                    #print indentation+line
                elif lineu.startswith("RESOURCE "):
                    # print "RESOURCE: >>>%s<<<" % (line[9:])
                    lastResource = line[9:]
                    # print indentation+line
                elif lineu.startswith("E "):
                    executeExecCommand(line[2:])
                elif lineu.startswith("EXEC "):
                    executeExecCommand(line[5:])
                elif line.startswith("#") or line.startswith("//"):
                    print(indentation + line)
                else:
                    print(indentation+"# INVALID command :", line, ", Ignored!!!")
            else:
                print(line)
        if loopMax > 1:
            indentation = indentation[:-1]
#--------------------------------------------------------------------------------------

################################################
# MAIN:

#*****Process input arg before importing long setup items, such as runtime.
if processMyArgs(): # help information
    print(usage)
    sys.exit()

import CAP
import time
import InstrGeneric
from InstrGeneric import TesterBus
simMode = TesterBus.isSimMode()

if debug == 1:
    # See who we are connected to.
    print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))

reg = TesterBus.Register()

if filename != "":
    playCommands(filename)
    sys.exit()

sys.exit()
# ---------------------------------------------------------------------------
