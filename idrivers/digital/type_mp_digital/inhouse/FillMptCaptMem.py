#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_MP1 import *

slot = 13
capt = 10

usage = """FillMptCaptMem:

Optional Parameters:
    -slot=n   : Slot to clear, default = 13
    -capt=n   : Number of capture records to fill, default = 10

"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global capt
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
        elif (cmd == "-capt"): capt = int(asplit[1])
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

print("Fill Fail Capture Records (numRecords = %d)" % capt)
cycleCnt = 0
vecAddr = 100
reg.write(SEG1.PAT.CLC_CSR, SEG1.PAT.CLC_CSR_CLC_RST)	# reset the CLC engine
reg.write(SEG1.PAT.CLC_PTR, 0)    # set fail start address to zero
for record in range(capt) :
    data0 = 0x08040201
    data1 = 0x80402010
    data2 = 0x10204080
    data3 = 0x01020408
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, cycleCnt)
    reg.write(SEG1.PAT.CLC_DAT_1, vecAddr)
    cycleCnt += 10
    vecAddr += 10
reg.write(SEG1.PAT.CLC_CSR, SEG1.PAT.CSC_CSR_FLUSH_NOW)	# flush buffer to SODIMM

print("Fill Data Capture Records (numRecords = %d)" % capt)
cycleCnt = 0
vecAddr = 100
reg.write(SEG1.PAT.CLC_CSR, SEG1.PAT.CLC_CSR_CLC_RST)	# reset the CLC engine
reg.write(SEG1.PAT.CLC_PTR, 0 | SEG1.PAT.CLC_PTR_DATA_MD)
for record in range(capt) :
    data0 = 0x08040201
    data1 = 0x80402010
    data2 = 0x10204080
    data3 = 0x01020408
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, data2)
    reg.write(SEG1.PAT.CLC_DAT_1, data3)
    reg.write(SEG1.PAT.CLC_DAT_1, data0)
    reg.write(SEG1.PAT.CLC_DAT_1, data1)
    reg.write(SEG1.PAT.CLC_DAT_1, cycleCnt)
    reg.write(SEG1.PAT.CLC_DAT_1, vecAddr)
    cycleCnt += 10
    vecAddr += 10
reg.write(SEG1.PAT.CLC_CSR, SEG1.PAT.CSC_CSR_FLUSH_NOW)	# flush buffer to SODIMM
