#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
import PHX_GX1

# --------------------------------------------------

debug = 0
filename = ""
regPrefix = ""
lastResource = ""

usage = """PlayCommands:

Usage: PlayCommands.py -file=commands1.play
    
This script takes in commands from file and executes them as play list.

Optional Parameters:
    -debug        : To print additional debug information

Example of play list file:
r PHX_GX1.SEG1.STG.HIST_CSR Slot9_STGSeg1
# Place the history-ram in log all cycles mode (Note: Lines beginning with # or // are ignored)
w PHX_GX1.SEG1.STG.HIST_CSR Slot9_STGSeg1 0x3
r PHX_GX1.SEG1.STG.HIST_CSR Slot9_STGSeg1

reg_prefix PHX_GX1.SEG1.STG
r PVSOT_PTR Slot9_STGSeg1
r PVSOT_PTR Slot9_STGSeg2
r PVSOT_PTR Slot11_STGSeg1
r PVSOT_PTR Slot11_STGSeg2
r PVSOT_PTR Slot11_STGSeg3
r PVSOT_PTR Slot19_STGSeg1
r PVSOT_PTR Slot19_STGSeg2

# Read low-speed setup for DP_10 of Slot9
# Example 1: Give absolute register name and resoruce qualification
r PHX_GX1.SEG1.PE.TGFMT       Slot9.DP_10
r PHX_GX1.SEG1.PE.TG_MODE_DRV Slot9.DP_10
r PHX_GX1.SEG1.PE.TG_MODE_STB Slot9.DP_10
# Example 2: Give absolute register name and but use default resource qualification (used when resource is not given)
resource Slot9.DP_10
r PHX_GX1.SEG1.PE.TGFMT
r PHX_GX1.SEG1.STG.TG_MODE_DRV
r PHX_GX1.SEG1.STG.TG_MODE_STB
# Example 3: Give relative register name (using reg_prefix clause) and but use default resource qualification (used when resource is not given)
resource Slot9.DP_10
reg_prefix PHX_GX1.SEG1.STG
r PHX_GX1.SEG1.PE.TGFMT
r TG_MODE_DRV
r TG_MODE_STB
w HIST_CSR 0x3

"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global debug
    global filename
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
            debug = int(asplit[1])         # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif cmd == "-file":
            filename = asplit[1]
        elif cmd == "-caphost": pass # CAP picks this up.
        elif cmd == "-capport": pass # CAP picks this up.
        else: err = 1

    return err != 0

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

    if regName.find(".") == -1 and regPrefix != "":  ## Missing register prefix (e.g., HIST_CSR), Need to prepend regPrefix
        regName = regPrefix + "." + regName

    return (regName, resName)

#--------------------------------------------------------------------------------------

def SeparateRegAndSlotAndValue(command):
    global regPrefix
    global lastResource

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
        print("Invalid command: ", command)
        print("Valid command format: w REGNAME.Slot# Value")

    if regName.find(".") == -1 and regPrefix != "":  ## Missing register prefix (e.g., HIST_CSR), Need to prepend regPrefix
        regName = regPrefix + "." + regName

    return (regName, resName, value)

#--------------------------------------------------------------------------------------

def executeReadCommand(regName, resName):
    reg.setResource(resName)
    value = reg.read(regName)
    return value

#--------------------------------------------------------------------------------------

def executeWriteCommand(regName, resName, value):
    reg.setResource(resName)
    reg.write(regName, value)
    return value

#--------------------------------------------------------------------------------------

def playCommands(filename):
    global regPrefix
    global lastResource
    
    ## Read the whole file in commands list
    f = open(filename)
    commands = f.read().splitlines()
    f.close

    for line in commands:
        ## print "Line: ", line
        line = line.strip()
        if line:
            ## print "Non-Empty Line: ", line
            if line.startswith("r ") or line.startswith("R "):
                # print "r >>>%s<<" % (line[2:])
                (regName, resName) = SeparateRegAndSlot(line[2:])
                value = executeReadCommand(regName, resName)
                print("r %s %s\n# 0x%08x (%d)" % (regName, resName, value, value))
            elif line.startswith("read ") or line.startswith("READ "):
                # print "read >>>%s<<" % (line[5:])
                (regName, resName) = SeparateRegAndSlot(line[5:])
                value = executeReadCommand(regName, resName)
                print("r %s %s\n# 0x%08x (%d)" % (regName, resName, value, value))
            elif line.startswith("w ") or line.startswith("W "):
                # print "w >>>%s<<" % (line[2:])
                (regName, resName, value) = SeparateRegAndSlotAndValue(line[2:])
                value = int(value, 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
                executeWriteCommand(regName, resName, value)
                print("w %s %s 0x%08x" % (regName, resName, value))
            elif line.startswith("write ") or line.startswith("WRITE "):
                # print "write >>>%s<<" % (line[6:])
                (regName, resName, value) = SeparateRegAndSlotAndValue(line[6:])
                value = int(value, 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
                executeWriteCommand(regName, resName, value)
                print("w %s %s 0x%08x" % (regName, resName, value))
            elif line.startswith("reg_prefix ") or line.startswith("REG_PREFIX "):
                # print "REG_PREFIX: >>>%s<<<" % (line[11:])
                regPrefix = line[11:]
                print(line)
            elif line.startswith("resource ") or line.startswith("RESOURCE "):
                # print "RESOURCE: >>>%s<<<" % (line[9:])
                lastResource = line[9:]
                print(line)
            elif line.startswith("#") or line.startswith("//"):
                print(line)
            else:
                print("# INVALID command :", line, ", Ignored!!!")
            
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
#phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

if debug == 1:
    # See who we are connected to.
    print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))
    print()

reg = TesterBus.Register()

if filename != "":
    playCommands(filename)
    sys.exit()

sys.exit()

# ---------------------------------------------------------------------------


