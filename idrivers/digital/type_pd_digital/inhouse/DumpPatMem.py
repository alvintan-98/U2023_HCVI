#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_PD3x import *
from PHX_PD3x import *
from InstrGeneric import TesterBus
# --------------------------------------------------

slot = 9
segment = 1
startVec = 0
stopVec = 0
numVec = 0
displayAll = 0
displayRaw = 0
pvpc = 0
debug = 0
chanPerSeg = 80
pdPatLoadOffset=16777216
dma = 1

usage = """DumpPatMem:

Example:
DumpPatMem.py -slot=9  -seg=1 -start=0 -num=32 -disp=0 -raw=0 -dma=1

Optional Parameters:
    -slot=n     : Slot to display, default = 9
    -seg=n      : Segment (1-3) default 1
    -start=n    : Display start vector, default = 0
    -stop=n     : Display stop vector, default = 31
    -num=n      : Display num vector, default = 32
    -disp       : Display all OPC fields (0,1) including raw vector memory data, default = 0
    -raw        : Display raw memory data (useful for dumping DSP, Scan pattern), default = 0
    -pvpc       : Dump the PVPC_MEM cache pattern memory (limited to 1k size)
    -debug      : To print additional debug information
    -dma        : Use dmaRead, default = 1 (non dma read only occurs if dma=0 and raw=1)
"""
#--------------------------------------------------------------------------------------

def intOrHexConvert (param) :
    if param.startswith("0x") or param.startswith("0X"):
        return int(param, 16)
    else :
        return int(param)

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global segment
    global startVec
    global stopVec
    global numVec
    global displayAll
    global displayRaw
    global pvpc
    global debug
    global dma
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if cmd == "-debug": debug = 1
            elif (cmd == "-disp"): displayAll = 1
            elif (cmd == "-raw"): displayRaw = 1
            elif (cmd == "-disp_raw"): displayRaw = 1
            elif (cmd == "-pvpc"): pvpc = 1
            elif cmd == "-dma": dma = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if (slot < 0) | (slot >= 64) :
                err = 1
        elif (cmd == "-seg"):
            segment = int(asplit[1])      # seg is always decimal (Base10)
            if (segment < 1) | (segment > 4) :
                err = 1
        elif (cmd == "-start"):
            startVec = int(asplit[1], 0)  # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (startVec < 0) :
                err = 1
        elif (cmd == "-stop"):
            stopVec = int(asplit[1], 0)   # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (stopVec < 0) :
                err = 1
        elif (cmd == "-num"):
            numVec = int(asplit[1], 0)    # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (numVec < 0) :
                err = 1
        elif (cmd == "-disp"):
            displayAll = int(asplit[1])   # disp is always decimal (Base10)
            if ((displayAll < 0) or (displayAll > 1)) :
                err = 1
        elif (cmd == "-disp_raw"):
            displayRaw = int(asplit[1])   # disp_raw is always decimal (Base10)
            if ((displayRaw < 0) or (displayRaw > 1)) :
                err = 1
        elif (cmd == "-dma"):
            dma = int(asplit[1])          # dma is always decimal (Base10)
            if ((dma < 0) or (dma > 1)) :
                err = 1
        elif (cmd == "-raw"):
            displayRaw = int(asplit[1])   # raw is always decimal (Base10)
            if ((displayRaw < 0) or (displayRaw > 1)) :
                err = 1
        elif (cmd == "-pvpc"):
            pvpc = int(asplit[1])         # pvpc is always decimal (Base10)
            if ((pvpc < 0) or (pvpc > 1)) :
                err = 1
        elif (cmd == "-debug"):
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if ((debug < 0) or (debug > 1)) :
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    if stopVec > 0 and numVec == 0 and stopVec > startVec:
        numVec = stopVec - startVec + 1
    elif numVec == 0:
        numVec = 32
    if pvpc and (startVec >= 1024 or numVec > 1024 or startVec+numVec > 1024):
        err = 1
    return err != 0

#--------------------------------------------------------------------------------------

dict_instName = {
    0  : "", # "INC",
    1  : "RPTI",
    2  : "RPT",
    5  : "HALT",
    6  : "HALT_FAIL",
    7  : "SET_FLAG",
    8  : "CLR_FLAG",
    9  : "TRIGGER",
    10 : "GOTO",
    11 : "GOTO_KA",
    12 : "LOOPHEAD",
    13 : "LOOPEND",
    17 : "JSR",
    18 : "JSRI",
    20 : "RET",
    22 : "EVAL"
    }

def instName (inst) :
    try :
        return (dict_instName[inst])
    except :
        return ("Invalid")

#--------------------------------------------------------------------------------------

def operandDecoder (reg, opcode, operand, cond) :
    if opcode == 1: # RPTI
        index = operand & 0x3FF
        reg.write(SEG1.PD3.RPTI_MEM_P, index)
        rpti_data = reg.read(SEG1.PD3.RPTI_MEM) & 0xffffffff
        if rpti_data == 0xFFFFFFFF:
            return "%s RPTI_MEM[%d] = RPT INFINITE (0x%08x)" % (instName(opcode), index, rpti_data)
        return "%s RPTI_MEM[%d] = %d (0x%08x)" % (instName(opcode), index, rpti_data, rpti_data)
    elif opcode == 2: # RPT
        return "%s %d (0x%05x)" % (instName(opcode), operand+2, operand+2)
    elif opcode == 7: # SET_FLAG
        return "%s %d (%s)" % (instName(opcode), operand, vgenStatFlagNames(operand))
    elif opcode == 8: # CLR_FLAG
        return "%s %d (%s)" % (instName(opcode), operand, vgenStatFlagNames(operand))
    elif opcode == 9: # TRIGGER
        return "%s 0x%02x" % (instName(opcode), operand)
    elif opcode == 10: # JMP
        jump_target = (operand >> 8) & 0x3f
        offset = operand & 0x7
#
#    Help where is the jump location stored for pd3x ?
#
        reg.write(SEG1.PD3.SEQ_GOTO_PTR_P, jump_target)
        jump_target_addr = (reg.read(SEG1.PD3.SEQ_GOTO_PTR) & SEG1.PD3.SEQ_GOTO_PTR_ADR) + offset
        return "%s JT=%d, Offset=%d, Addr=%d (0x%08x)" % (instName(opcode), jump_target, offset, jump_target_addr, jump_target_addr)
    elif opcode == 12: # LOOPHEAD
        return "%s LSB(20-bit) %d (0x%05x)" % (instName(opcode), operand, operand)
    elif opcode == 13: # LOOPEND
        return "%s MSB(12-bit) %d (0x%03x) * 0x%06x = %d" % (instName(opcode), operand, operand, 0x100000, (operand * 0x100000))
    elif opcode == 17: # JSR
        short = (operand >> 15) & 0x1
        jump_target = (operand >> 8) & 0x3f
        offset = 0
        if short:
            offset = operand & 0x7F
        else:
            offset = operand & 0x7

#
#    Help where is the jump location stored for pd3x ?
#
#        reg.write(SEG1.PD3.SEQ_GOTO_PTR_P, jump_target)
#        jump_target_addr = (reg.read(SEG1.PD3.SEQ_GOTO_PTR) & SEG1.PD3.SEQ_GOTO_PTR_ADR) + offset


        return "%s %s JT=%d, Offset=%d, Addr=%d (0x%08x)" % (instName(opcode), "SHORT" if short else " LONG", jump_target, offset, jump_target_addr, jump_target_addr)
    elif opcode == 18: # JSRI
        seq_jsri_value = reg.read(SEG1.PD3.SEQ_JSRI)
        short = (seq_jsri_value >> 15) & 0x1
        jump_target = (seq_jsri_value >> 8) & 0x3f
        offset = 0
        if short:
            offset = seq_jsri_value & 0x7F
        else:
            offset = seq_jsri_value & 0x7

#
#    Help where is the jump location stored for pd3x ?
#
#        reg.write(SEG1.PD3.SEQ_GOTO_PTR_P, jump_target)
#        jump_target_addr = (reg.read(SEG1.PD3.SEQ_GOTO_PTR) & SEG1.PD3.SEQ_GOTO_PTR_ADR) + offset

        return "%s SEQ_JSRI=0x%08x, %s JT=%d, Offset=%d, Addr=%d (0x%08x)" % (instName(opcode), seq_jsri_value, "SHORT" if short else " LONG", jump_target, offset, jump_target_addr, jump_target_addr)
    elif opcode == 19: # JSRM
        return "%s 0x%03x" % (instName(opcode), operand)
    elif opcode == 21: # LXSPP
        return "%s 0x%03x" % (instName(opcode), operand)
    elif opcode == 22: # EVAL
        return "%s %d (%s)" % (instName(opcode), operand, vgenStatFlagName(operand))
    return instName(opcode)

#--------------------------------------------------------------------------------------

dict_dcName = {
    0  : "",
    1  : "CAP",
    2  : "CAP ON",
    3  : "CAP OFF",
    }

def dcName (code) :
    try :
        return (dict_dcName[code])
    except :
        return ("Invalid")

#--------------------------------------------------------------------------------------

dict_hcName = {
    0  : "",
    1  : "LOG",
    2  : "LOG ON",
    3  : "LOG OFF",
    }

def hcName (code) :
    try :
        return (dict_hcName[code])
    except :
        return ("Invalid")

#--------------------------------------------------------------------------------------

dict_fcName = {
    0  : "",
    1  : "RESET",
    2  : "CNT OFF",
    3  : "CNT ON",
    }

def fcName (code) :
    try :
        return (dict_fcName[code])
    except :
        return ("Invalid")

#--------------------------------------------------------------------------------------


dict_condName = {
    0  : "",
    1  : "CPU",
    2  : "GlobalSF",
    3  : "UsrFlag1",
    4  : "UsrFlag2",
    5  : "UsrFlag3",
#    
#  HELP - fix flag instruction dump
#    
#    6  : "MSPGBSY",
    7  : "EVALFlag",
    }

def condName (code) :
    try :
        return (dict_condName[code])
    except :
        return ("Invalid")

#--------------------------------------------------------------------------------------

dict_vgenStatFlagName = {
    0x001 : "MATCH",
    0x002 : "Reserved",
    0x004 : "TCI",
    0x008 : "IFAIL",
    0x010 : "CPU",
    0x020 : "F1",
    0x040 : "F2",
    0x080 : "F3",
    0x100 : "SEQF",
    0x200 : "FRM",
    0x400 : "MBUSY",
    0x800 : "DDUT",
    }

def vgenStatFlagName (bit) :
    try :
        return (dict_vgenStatFlagName[0x1 << bit])
    except :
        return ("Invalid")

def vgenStatFlagNames (code) :
    returnFlagName = ""
    for bit in range(12) :
        if (code & (0x1 << bit)) :
            if returnFlagName and not returnFlagName.isspace() :
                returnFlagName += ", "
            returnFlagName += vgenStatFlagName(bit)
    return returnFlagName

#--------------------------------------------------------------------------------------

dict_boolName = {
    False : "False",
    True  : "True",
    }

def boolName (code) :
    try :
        return (dict_boolName[code])
    except :
        return ("Invalid")

#--------------------------------------------------------------------------------------


#--------------------------------------------------------------------------------------


#--------------------------------------------------------------------------------------


#--------------------------------------------------------------------------------------

#--------------------------------------------------------------------------------------

def dumpPVPCMemory(slot, segment, startVec, numVec, displayAll, displayRaw):
    reg = TesterBus.Register()
    segment_resource = 0
    if (segment == 1) :
        segment_resource = chanPerSeg * 0
    elif (segment == 2) :
        segment_resource = chanPerSeg * 1
    elif (segment == 3) :
        segment_resource = chanPerSeg * 2
    elif (segment == 4) :
        segment_resource = chanPerSeg * 3
    # Select the resource setting
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(segment_resource)+"]"))
    # Read the PVPC_MEM
    reg.write(SEG1.PD3.PVPC_MEM_P, (startVec * 8) & SEG1.PD3.PVPC_MEM_P_ADR)
    pvpc_pattern_buffer = reg.dmaRead(SEG1.PD3.PVPC_MEM, numVec * 8)

    if displayRaw == 1:
        print()
        print( "---------------------------------------------------------------------------------------------")
        print( "Addr  VDA[31:00] VDA[63:32] VDB[31:00] VDB[63:32] VDC[31:00] VDC[63:32] OPC[31:00] OPC[63:32]")
        print( "----  ---------- ---------- ---------- ---------- ---------- ---------- ---------- ----------")

        # Now display the log information
        for loc in range(numVec):
            pvpc_loc_pattern_buffer = pvpc_pattern_buffer[loc*8:(loc + 1)*8]
            separator = '+' if ((startVec + loc) % 8 == 0) else ':'
            print( "%4d%c" % (startVec + loc, separator),)
            for jj in range(8):
                print( "0x%08x" % (pvpc_loc_pattern_buffer[jj] & 0xFFFFFFFF),)
            print()
        print( "---------------------------------------------------------------------------------------------")
    else:
        # Now display the log information
        if (displayAll == 0) :
            print()
            print( "                  111111 11112222 22222233 33333333 44444444 44555555 55556666 66666677 77777777")
            print( "Addr   01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123 45678901 23456789   Opcode Operand ( in Hex) Condition   PS   TS")
            print( "------------------------------------------------------------------------------------------------------------------------------")
        else :
            print()
            print( "                  111111 11112222 22222233 33333333 44444444 44555555 55556666 66666677 77777777")
            print( "Addr   01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123 45678901 23456789   Opcode Operand ( in Hex) Condition   PS   TS FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap")
            print( "------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")

        for loc in range(numVec):
            pvpc_loc_pattern_buffer = pvpc_pattern_buffer[loc*8:(loc + 1)*8]
            # Step 2.1: Extract the pattern data
            vecStr_00_31 = ""
            vecStr_32_63 = ""
            vecStr_64_79 = ""
            VecDataA_00 = pvpc_loc_pattern_buffer[0]
            VecDataA_32 = pvpc_loc_pattern_buffer[1]
            VecDataA_64 = pvpc_loc_pattern_buffer[2]
            VecDataB_00 = pvpc_loc_pattern_buffer[3]
            VecDataB_32 = pvpc_loc_pattern_buffer[4]
            VecDataB_64 = pvpc_loc_pattern_buffer[5]
            # print "loc: %d, A: %08x %08x, B: %08x %08x, C: %08x %08x" % (startVec + loc, VecDataA_00, VecDataA_32, VecDataB_00, VecDataB_32, VecDataC_00, VecDataC_32)
            for chan in range(32) :    # Loops though chan = 0 to 31
                if ((chan % 8) == 0) :
                    vecStr_00_31 = vecStr_00_31 + str(" ")
                    vecStr_32_63 = vecStr_32_63 + str(" ")
                    if (chan < 16):
                        vecStr_64_79 = vecStr_64_79 + str(" ")
                vecBit_00 = ((VecDataA_00 & (1 << chan)) + (2 * (VecDataB_00 & (1 << chan)))) >> chan
                vecStr_00_31 = vecStr_00_31 + str(vecBit_00)
                vecBit_32 = ((VecDataA_32 & (1 << chan)) + (2 * (VecDataB_32 & (1 << chan)))) >> chan
                vecStr_32_63 = vecStr_32_63 + str(vecBit_32)
                
                if (chan < 16):
                    vecBit_64 = ((VecDataA_64 & (1 << chan)) + (2 * (VecDataB_64 & (1 << chan)))) >> chan
                    vecStr_64_79 = vecStr_64_79 + str(vecBit_64)

            vecStr = vecStr_00_31 + vecStr_32_63 + vecStr_64_79

            # Step 2.2: Extract instruction/opcode
            opc_0_31 = pvpc_loc_pattern_buffer[6] & 0x1fffffff
            opc_32_63 = pvpc_loc_pattern_buffer[7] & 0xffffffff
            # print "OPC[0] = 0x%08x, OPC[1] = 0x%08x" % (opc_0_31, opc_32_63)
            ts   = (opc_0_31 >>  0) & 0xff             ## All, Short
            ps   = (opc_0_31 >>  8) & 0xff             ## All, Short
            fca  = (opc_0_31 >> 22) & 0x3              ## All
            fcb  = (opc_0_31 >> 24) & 0x3              ## All
            st   = (opc_0_31 >> 26) & 0x1              ## All
            tsua = (opc_0_31 >> 27) & 0x1              ## All
            fmt  = (opc_0_31 >> 28) & 0x1              ## All
            operand = (opc_32_63 >>  0) & 0xfffff      ## All, Short
            opcode  = (opc_32_63 >> 20) & 0x1f         ## All, Short
            cond    = (opc_32_63 >> 25) & 0x7          ## All, Short
            dc      = (opc_32_63 >> 28) & 0x3          ## All
            hc      = (opc_32_63 >> 30) & 0x3          ## All
            instStr = instName(opcode)
            opcOperandDecoded = operandDecoder(reg, opcode, operand, cond)
            separator = '+' if ((startVec + loc) % 8 == 0) else ':'

            # print line of output
            if (displayAll == 0) :
                print( "%4d%c %s %8s %7d (0x%05x) %9s %4d %4d    %s" % (startVec + loc, separator, vecStr, instStr, operand, operand, condName(cond), ps, ts, opcOperandDecoded))
            else :
                print( "%4d%c %s %8s %7d (0x%05x) %9s %4d %4d %8s %8s %5s %5s %5s %8s %8s    %s" % (startVec + loc, separator, vecStr, instStr, operand, operand, condName(cond), ps, ts, fcName(fca), fcName(fcb), boolName(st), boolName(tsua), boolName(fmt), dcName(dc), hcName(hc), opcOperandDecoded))

        if (displayAll == 0) :
            print( "------------------------------------------------------------------------------------------------------------------------------")
        else :
            print( "------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")

#--------------------------------------------------------------------------------------
def dumpPatMem():
    print()
    print( "Command: DumpPatMem -slot=%d -seg=%d -start=%d -num=%d -disp=%d -raw=%d -dma=%d" % (slot, segment, startVec, numVec, displayAll, displayRaw, dma))
    print()
    
    reg = TesterBus.Register()
    rsrc = TesterBus.Resource("Slot" + str(slot))
    reg.setRegisterBus(rsrc.getInstrument().getRegisterBus("Seg" + str(segment)))
    
    chunkWordSize = 56
    chanPerWrd = 4
    vecsPerChunk = 8
    
    if pvpc:
        dumpPVPCMemory(slot, segment, startVec, numVec, displayAll, displayRaw)
        sys.exit()

    
    # Start/end on chunk boundries
    reg.write(SEG1.PD3.RDSIZE_ALT, 0xA0000000)

    
    numChunks = int((numVec + vecsPerChunk - 1) / vecsPerChunk)
    startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk
    if (startVec != startChunkVector) :    # Since not starting at modulo vecsPerChunk, need to add another chunk
        numChunks = numChunks + 1
    loadAddr = int((startChunkVector / vecsPerChunk) * chunkWordSize)
    print( "loadAddr = %d" % (loadAddr))
    reg.write(SEG1.PD3.DDRDAT_P, loadAddr+pdPatLoadOffset)
    # print "loadAddr = %6d (0x%08x)" % (loadAddr, loadAddr)
    vecNum = loadAddr / 7    # User VectorLoadAddress=UserVectorNumber*7, hence UserVectorNumber=VectorLoadAddress/7
    # print "numChunks=%d, startChunkVector=%d, loadAddr=%d" % (numChunks, startChunkVector, loadAddr)
    
    if dma == 1 or displayRaw == 0:
        pat_buffer = reg.dmaRead(SEG1.PD3.DDRDAT, numChunks * chunkWordSize)
    
    if displayRaw == 1:
        print()
        print( "----------------------------------------------------------------------------------------------------------------------")
        print( " Offset  [       Hex]           +0          +1          +2          +3          +4          +5          +6          +7")
        print( "-------- ------------    ---------  ----------  ----------  ----------  ----------  ----------  ----------  ----------")
    else:
        if (displayAll == 0) :
            print()
            print( "                     111111 11112222 22222233 33333333 44444444 44555555 55556666 66666677 77777777")
            print( "  Vector  01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123 45678901 23456789   Opcode Operand ( in Hex) Condition   PS   TS")
            print( "---------------------------------------------------------------------------------------------------------------------------------")
        else :
            print()
            print( "                     111111 11112222 22222233 33333333 44444444 44555555 55556666 66666677 77777777")
            print( "  Vector  01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123 45678901 23456789    Opcode Operand ( in Hex) Condition   PS   TS FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap")
            print( "---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------")
    
    for chunk in range(numChunks) :
        # Step 1: read chunkWordSize (56) word chunk of pattern memory
        if dma == 1 or displayRaw == 0:
            buffer = pat_buffer[chunk*chunkWordSize:(chunk+1)*chunkWordSize]
        # Display raw data for the 8 vectors
        if displayRaw == 1:
            separator = '+'
            if dma == 1 or displayRaw == 0:
                for i in range(7):
                    print( "%8d [0x%08x]%c " % (loadAddr, loadAddr, separator),)
                    for j in range(8):
                        print( "0x%08x " % (buffer[i*8 + j] & 0xffffffff),)
                    loadAddr += 8
                    separator = ':'
                    print()
                # print
            else:
                buffer = ''
                for i in range(chunkWordSize) :
                    if i%8 == 0:
                        if i == 0:
                            separator = '+'
                        else:
                            separator = ':'
                        buffer = buffer + "\n%8d [0x%08x]%c  " % (loadAddr, loadAddr, separator)
                        loadAddr += 8
                    buffer = buffer + "0x%08x  " % (reg.read(SEG1.PD3.DDRDAT) & 0xffffffff)
                print( buffer)
        else:
            stopIdx  = vecsPerChunk
    
            # Step 2: Create/Dump 8 vectors for current chunk of pattern memory
            vecIdx = 0
            separator = '+'
            while vecIdx < stopIdx :    # Loops though vecIdx = 0 to 7
                # Step 2.1: Extract vector data
                vecStr = ""
                bufIdx = 0
                chan = 0
                while chan < chanPerSeg :    # Loops though chan = 0 to 79
                    VecDataA = buffer[bufIdx]
                    VecDataB = buffer[bufIdx+20]
                    # print "chan: %d, A: 0x%08x, B: 0x%08x " % (chan, VecDataA, VecDataB)
                    for chan1 in range(chanPerWrd) :    # Loops though chan1 = 0 to 3
                        vecBit = ((VecDataA & (1 << vecIdx)) + (2 * (VecDataB & (1 << vecIdx)))) >> vecIdx
                        vecStr = vecStr + str(vecBit)
                        VecDataA = VecDataA >> vecsPerChunk
                        VecDataB = VecDataB >> vecsPerChunk
                    bufIdx += 1
                    chan += chanPerWrd
                    if ((chan % 8) == 0) :
                        vecStr = vecStr + str(" ")
    
                # Step 2.2: Extract instruction/opcode
                instIdx = int(vecIdx*2 + 40)
                opc_0_31 = buffer[instIdx] & 0x1fffffff
                opc_32_63 = buffer[instIdx + 1] & 0xffffffff
                # print "OPC[0] = 0x%08x, OPC[1] = 0x%08x" % (opc_0_31, opc_32_63)
                ts   = (opc_0_31 >>  0) & 0xff             ## All, Short
                ps   = (opc_0_31 >>  8) & 0xff             ## All, Short
                fca  = (opc_0_31 >> 22) & 0x3              ## All
                fcb  = (opc_0_31 >> 24) & 0x3              ## All
                st   = (opc_0_31 >> 26) & 0x1              ## All
                tsua = (opc_0_31 >> 27) & 0x1              ## All
                fmt  = (opc_0_31 >> 28) & 0x1              ## All
                operand = (opc_32_63 >>  0) & 0xfffff      ## All, Short
                opcode  = (opc_32_63 >> 20) & 0x1f         ## All, Short
                cond    = (opc_32_63 >> 25) & 0x7          ## All, Short
                dc      = (opc_32_63 >> 28) & 0x3          ## All
                hc      = (opc_32_63 >> 30) & 0x3          ## All
                instStr = instName(opcode)
                opcOperandDecoded = operandDecoder(reg, opcode, operand, cond)
    
                # print line of output
                if (displayAll == 0) :
                    print( "%8d%c %s %8s %7d (0x%05x) %9s %4d %4d    %s" % (vecNum, separator, vecStr, instStr, operand, operand, condName(cond), ps, ts, opcOperandDecoded))
                else :
                    print( "%8d%c %s %8s %7d (0x%05x) %9s %4d %4d %8s %8s %5s %5s %5s %8s %8s    %s" % (vecNum, separator, vecStr, instStr, operand, operand, condName(cond), ps, ts, fcName(fca), fcName(fcb), boolName(st), boolName(tsua), boolName(fmt), dcName(dc), hcName(hc), opcOperandDecoded))

                separator = ':'
                vecIdx = vecIdx + 1
                vecNum = vecNum + 1
            # print
    print()

################################################
# MAIN:
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()): # help information
        print( usage)
        sys.exit()
    
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    #phex = TesterBus.CAP.phex
    simMode = TesterBus.isSimMode()
    
    if (debug == 1):
        # See who we are connected to.
        print( TesterBus.tbus.getS("CAP.RootNavigator.Display"))
        print()
    
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    instr = rsrc.getInstrument()
    if (debug == 1):
        # Display instrument information
        print( "=======================================================")
        print( instr.display())
        print( "=======================================================")
        # Display available buses on the instrument
        print( "RegBus's=",instr.listRegisterBuss())
        print( "=======================================================")
        print()
    reg = TesterBus.Register()
    reg.setRegisterBus(instr.getRegisterBus("Seg"+str(segment)))
        
    # --------------------------------------------------
    dumpPatMem()

#--------------------------------------------------------------------------------------

if __name__ == '__main__':
    main()
