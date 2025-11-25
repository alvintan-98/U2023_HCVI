#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_MP1 import *

slot = 13
loadAddr = 0
startVec = 0
stopVec = 31
displayRaw = 0
displayScan = 0

usage = """DumpMptPatMem:

Optional Parameters:
    -slot=n   : Slot to display, default = 13
    -load=n   : Pattern load address, default = 0
    -start=n  : Display start vector, default = 0
    -stop=n   : Display stop vector, default = 31
    -disp_raw   : Display raw memory data (useful for dumping DSP, Scan pattern), default = 0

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
    global displayRaw
    global displayScan
  
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if (cmd == "-disp_raw"): displayRaw = 1
            elif (cmd == "-scan"): displayScan = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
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
#phex = TesterBus.CAP.phex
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

print("Pattern Memory, load address = 0x%x (%d)" % (loadAddr, loadAddr))

mode = reg.read(SEG1.PAT.MPAT_CSR)
if mode & 1:
    print("Running in 1066 Mbit (4 port) mode")
else :
    print("Running in 800 Mbit (7 port) mode")

chnkWrdSize = 84
rawChnkWrdSize = 64
chansPerChunk = 84
vecsPerChunk = 32
instrPerChunk = 4
ios_offset = 72
uinst_offset = 80
if mode & 1:
    chnkWrdSize = 52
    chansPerChunk = 48
    ios_offset = 40
    uinst_offset = 48

nonDataChans = [9, 11, 21, 23, 33, 35, 45, 47, 57, 59, 71, 83]

instName = ["INC","RPTI","RPT","SCANI","SCAN","HALT","HALT_FAIL","SET_FLAG","CLR_FLAG","TRIGGER","GOTO","GOTO_KA","L1HEAD","LOOPTO1","L2HEAD","LOOPTO2","SCMATCH","FRML1HEAD","FRML2HEAD","FRMHEADMTD","unassigned","unassigned","","ALIGN"]

startSeqInstr = int(startVec / 8)
stopSeqInstr = int(stopVec / 8)
numSeqInstr = (stopSeqInstr - startSeqInstr) + 1
numChunks = int((numSeqInstr + (instrPerChunk - 1)) / instrPerChunk)
startChunk = int(startSeqInstr / 4)

loadAddr += startChunk * chnkWrdSize
reg.write(SEG1.PAT.TXR_DIR_ADR, loadAddr)

vecNum = 0

if displayRaw == 1:
    for chnk in range(numChunks) :
        # Step 1: read rawChunkWordSize (64) word chunk of pattern memory
        # read 64 word chunk of pattern memory
        buffer = []
        for i in range(rawChnkWrdSize) :
            data = reg.read(SEG1.PAT.TXR_DIR_DAT)
            buffer.append(data)

        
        # Display raw data for the 8 vectors

        print()
        print("----------------------------------------------------------------------------------------------------------------------")
        print("  Vector [   Address]           +0          +1          +2          +3          +4          +5          +6          +7")
        print("-------- ------------    ---------  ----------  ----------  ----------  ----------  ----------  ----------  ----------")
        
        for i in range(8):
            print("%8d [0x%08x]: " % (loadAddr, loadAddr), end=' ')
            for j in range(8):
                print("0x%08x " % (buffer[i*8 + j] & 0xffffffff), end=' ')
            loadAddr += 8
            print()
        print()
    print()
elif displayScan == 1:
    for chnk in range(numChunks) :
        # Step 1: read rawChunkWordSize (64) word chunk of pattern memory
        # read 64 word chunk of pattern memory
        buffer = []
        for i in range(rawChnkWrdSize) :
            data = reg.read(SEG1.PAT.TXR_DIR_DAT)
            buffer.append(data)

        
        # Display scan data for the 8 vectors

        print()
        print("----------------------------------------------")
        print("  Vector [   Address]           +0          +1")
        print("-------- ------------    ---------  ----------") 
        
        for i in range(32):
            print("%8d [0x%08x]: " % (loadAddr, loadAddr), end=' ')
            for j in range(2):
                print("0x%08x " % (buffer[i*2 + j] & 0xffffffff), end=' ')
            loadAddr += 2
            print()
        print()
    print()
else:
    for chnk in range(numChunks) :
        
        # read 84/52 word chunk of pattern memory
        buffer = []
        for i in range(chnkWrdSize) :
            data = reg.read(SEG1.PAT.TXR_DIR_DAT)
            buffer.append(data)
            
        print("")
        if mode & 1:
            print("      ", " |--port 0--| |--port 1--| |--port 2--| |--port 3--|")
            print("      ", "           11 111111112222 222222333333 333344444444")
            print("      ", " 012345678901 234567890123 456789012345 678901234567   IOS   Opcode    Cond      DC_FC    Operand")
            print("      ", " ------------------------------------------------------------------------------------------------")
        else :
            print("      ", " |--port 0--| |--port 1--| |--port 2--| |--port 3--| |--port 4--| |--port 5--| |--port 6--|")
            print("      ", "           11 111111112222 222222333333 333344444444 445555555555 666666666677 777777778888")
            print("      ", " 012345678901 234567890123 456789012345 678901234567 890123456789 012345678901 234567890123   IOS   Opcode    Cond      DC_FC    Operand")
            print("      ", " ---------------------------------------------------------------------------------------------------------------------------------------")
    
        startIdx = 0
        stopIdx = 31
        if chnk == 0 :
            startIdx = (startSeqInstr % 4) * 8
            vecNum = startIdx
        elif chnk == (numChunks - 1) :
            stopIdx = ((stopSeqInstr % 4) * 8) + 7
                
        vecIdx = startIdx
        while vecIdx <= stopIdx :
                    
            # extract vector data
            vecStr = ""
            bufIdx = 0
            for chan in range(chansPerChunk) :
                if (chan % 12) == 0 :
                    vecStr = vecStr + " "
                if chan in nonDataChans :
                    vecStr = vecStr + "."
                    continue
                vecData = buffer[bufIdx]
                bufIdx += 1
                vecBit = vecData & (1 << vecIdx)
                if vecBit != 0 :
                    vecStr = vecStr + "1"
                else :
                    vecStr = vecStr + "0"
                                    
            # extract IOS data
            iosIdx = int(vecIdx / 4) + ios_offset
            shft = (vecIdx % 4) * 8
            ios = (buffer[iosIdx] >> shft) & 0xff
        
            # extract instruction/opcod
            instIdx = int(vecIdx / 8) + uinst_offset
            operand = buffer[instIdx] & 0xfffff
            opcode = (buffer[instIdx] >> 24) & 0x1f
            dc_fc  = (buffer[instIdx] >> 20) & 0xf
            condition = (buffer[instIdx]) >> 29 & 0x7
            instStr = "Unknown"
            if opcode < len(instName) :
                instStr = instName[opcode]
            
            # print line of output
            if (vecIdx % 8) == 0 :
                print("%5d: %s   %3d   %-8s   %2d      %2d      %2d (0x%x)" % (vecNum, vecStr, ios, instStr, condition, dc_fc, operand, operand))
            else :
                print("%5d: %s   %3d" % (vecNum, vecStr, ios))
                
            vecIdx = vecIdx + 1
            vecNum = vecNum + 1





















































