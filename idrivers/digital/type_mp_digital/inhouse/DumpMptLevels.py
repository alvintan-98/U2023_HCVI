#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_MP1 import *

slot = 13
loadAddr = 0
startVec = 0
stopVec = 31

usage = """DumpMptPatLevels:

Optional Parameters:
    -slot=n   : Slot to display, default = 13

"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global loadAddr
    global startVec
    global stopVec
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): err = 1
        elif (cmd == "-slot"): slot = int(asplit[1])
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

def userToVolts(bits):
    volts = (bits & 0x7fff) * 183.1e-6
    if (bits & 0x8000): volts = volts - 6.0
    return volts

def calToVolts(bits):
    volts = -2.91925 + (bits * 150e-6)
    return volts

def toTime(bits):
    edgeTime = bits * 1.220703125e-12
    return edgeTime

#--------------------------------------------------------------------------------------

################################################
# MAIN:

#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
#phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()
reg = TesterBus.Register()
reg.setRegisterBus(instr.getRegisterBus("Seg1"))

# --------------------------------------------------

print("--------------------------------------------------------------------------------------------")
print("                                   Levels                                                   ")
print("--------------------------------------------------------------------------------------------")
print("    |                User Values                |             Calibrated Values             |")
print("Ch     VDrLo      VDrHi      VComp      VTerm       VDrLo      VDrHi      Vcomp      VTerm  ")
print("--------------------------------------------------------------------------------------------")

chan = 0;
chanIter = rsrc.getResourceItemIter()
while chanIter.atEnd() == False :
    reg.setResource(chanIter.getResource())
    vDrl = reg.read(SEG1.PAT.DRL_REF) & SEG1.PAT.DRL_REF_VAL
    vDrh = reg.read(SEG1.PAT.DRH_REF) & SEG1.PAT.DRH_REF_VAL
    vCmp = reg.read(SEG1.PAT.CMP_TH_REF) & SEG1.PAT.CMP_TH_REF_VAL
    vTerm = reg.read(SEG1.PAT.VTERM_REF) & SEG1.PAT.VTERM_REF_VAL
    vF0 = reg.read(SEG1.PAT.PE_CH_F0_LVL) & SEG1.PAT.PE_CH_F0_LVL_F0
    vF1 = reg.read(SEG1.PAT.PE_CH_F1_LVL) & SEG1.PAT.PE_CH_F1_LVL_F1
    vF2 = reg.read(SEG1.PAT.PE_CH_F2_LVL) & SEG1.PAT.PE_CH_F2_LVL_F2

    print("%2d:  %f   %f   %f   %f" % (chan, userToVolts(vDrl), userToVolts(vDrh), userToVolts(vCmp), userToVolts(vTerm)), end=' ')
    print("   %f   %f   %f" % (calToVolts(vF0), calToVolts(vF1), calToVolts(vF2)))

    chan += 1
    next(chanIter)
