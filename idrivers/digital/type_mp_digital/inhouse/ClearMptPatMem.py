#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_MP1 import *

slot = 13
loadAddr = 0
startVec = 0
stopVec = 31

usage = """ClearMptPatMem:

Optional Parameters:
    -slot=n   : Slot to clear, default = 13
    -load=n   : Pattern load address, default = 0
    -start=n  : Clear start vector, default = 0
    -stop=n   : Clear stop vector, default = 31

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
        elif (cmd == "-load"): loadAddr = int(asplit[1])
        elif (cmd == "-start"): startVec = int(asplit[1])
        elif (cmd == "-stop"): stopVec = int(asplit[1])
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------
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
simMode = TesterBus.isSimMode()

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()
## print "======================================================="
## print instr.display()
## print "  RegBus's=",instr.listRegisterBuss()
## print

reg = TesterBus.Register()
reg.setRegisterBus(instr.getRegisterBus("Seg1"))

# --------------------------------------------------

print("Clear Pattern Memory, load address = 0x%x (%d), startVec = %d, stopVec = %d" % (loadAddr, loadAddr, startVec, stopVec))

chnkWrdSize = 84
chansPerChunk = 72
vecsPerChunk = 32
instrPerChunk = 4

startSeqInstr = int(startVec / 8)
stopSeqInstr = int(stopVec / 8)
numSeqInstr = (stopSeqInstr - startSeqInstr) + 1
numChunks = int((numSeqInstr + (instrPerChunk - 1)) / instrPerChunk)
startChunk = int(startSeqInstr / 4)

loadAddr += startChunk * chnkWrdSize
reg.write(SEG1.PAT.TXR_DIR_ADR, loadAddr)

for chnk in range(numChunks) :

    # clear 84 word chunk of pattern memory
    for i in range(chnkWrdSize) :
	reg.write(SEG1.PAT.TXR_DIR_DAT, 0)
