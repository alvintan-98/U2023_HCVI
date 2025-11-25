#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_MP1 import *

marker_lsb = 1.220703125
slot = 13
paddr = -1
saddr = -1
rpti = 10
ios = 10
capt = 10
spm = 0

usage = """DumpMptPatExec:

Optional Parameters:
    -slot=n   : Slot to display, default = 13
    -paddr=n  : Parallel Segment Order Table start address, default read from SEG_ORDER_PTR register
    -saddr=n  : Scan Segment Order Table start address, default read from SCAN_SEG_ORDER_PTR register
    -rpti=n   : Number of RPTI entries to display, default = 10
    -ios=n    : Number of IOS table entries to display, default = 10
    -capt=n   : Maximum number of capture records to display, default = 10
    -spm=n    : Number of SPMATCH results to display, default = 0

"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global paddr
    global saddr
    global rpti
    global ios
    global capt
    global spm
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):  slot  = int(asplit[1])
        elif (cmd == "-paddr"): paddr = int(asplit[1])
        elif (cmd == "-saddr"): saddr = int(asplit[1])
        elif (cmd == "-rpti"):  rpti  = int(asplit[1])
        elif (cmd == "-ios"):   ios   = int(asplit[1])
        elif (cmd == "-capt"):  capt  = int(asplit[1])
        elif (cmd == "-spm"):   spm   = int(asplit[1])
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

dict_SPMatch_Offset = {
    0 : 0,
    1 : 7,
    2 : 6,
    3 : 5,
    4 : 4,
    5 : 3,
    6 : 2,
    7 : 1
}

def getSPMatchOffset (code) :
    return (dict_SPMatch_Offset[code])

#--------------------------------------------------------------------------------------

def processIosTable():
	print("IOS main table:")
	hdr1 = "      |---PORT--|---PORT---|---PORT---|--PORT---|--PORT---|----PORT--|---PORT--|     Drive      \n"
	hdr2 = "      666666666665555555555544 44444444333333333322222222221111 1111110000000000                \n"
	hdr3 = "      CDDDDDDDDDDCDDDDDDDDDDCD DDDDDDDDCDDDDDDDDDCDDDDDDDDDCDDD DDDDDDCDDDDDDDDD P P P P P P P  \n"
	hdr4 = "      P9876543210P9876543210P8 76543210P876543210P876543210P876 543210P876543210 E E E E E E E  \n"
	hdr5 = "      MMMMMMMMMMMMMMMMMMMMMMMM|MMMMMMMMMMMMMMMMMMMMMMMMMMMMMMMM|MMMMMMMMMMMMMMMM 66554433221100 \n"
	hdr6 = "      776666666666555555555544|44444444333333333322222222221111|111111           C0C0C0C0C0C0C0 \n"
	hdr7 = " Row  109876543210987654321098|76543210987654321098765432109876|5432109876543210 K9K9K9K9K9K9K9 \n"
	print(hdr1, hdr2, hdr3, hdr4, hdr5, hdr6, hdr7)
	for address in range ( 0,ios ) :
	 	reg.write( SEG1.PAT.IOS_MAP_P, ( SEG1.PAT.IOS_MAP_P_PTR_WE | address) )
		data0 = reg.read( SEG1.PAT.IOS_MAP_DAT0 )
		data1 = reg.read( SEG1.PAT.IOS_MAP_DAT0 )
		data2 = reg.read( SEG1.PAT.IOS_MAP_DAT0 )
		bits = data2 << 8
		dataline =  "0x%3x " % ( address )
		for bit in range( 48, 72 ) :
		 	if (bits & 0x80000000) : dataline = dataline + "X" 
			else : dataline = dataline + "."
			bits <<= 1
		bits = data1
		dataline = dataline = dataline + "|" 
		for bit in range( 16, 48 ) :
		 	if (bits & 0x80000000) : dataline = dataline + "X" 
			else : dataline = dataline + "."
			bits <<= 1
		bits = data0
		dataline = dataline = dataline + "|" 
		for bit in range( 0, 16 ) :
		 	if (bits & 0x80000000) : dataline = dataline + "X" 
			else : dataline = dataline + "."
			bits <<= 1
		bits <<= 2
		dataline = dataline = dataline + "|" 
		for bit in range( 14 ) :
		 	if ( bits & 0x80000000 ) : dataline = dataline + "E" 
			else : dataline = dataline + "."
			bits <<= 1
		print(dataline)

	print("IOS KA table:")
	print(hdr1, hdr2, hdr3, hdr4, hdr5, hdr6, hdr7)
	for address in range ( 256,256+ios ) :
	 	reg.write( SEG1.PAT.IOS_MAP_P, ( SEG1.PAT.IOS_MAP_P_PTR_WE | address) )
		data0 = reg.read( SEG1.PAT.IOS_MAP_DAT0 )
		data1 = reg.read( SEG1.PAT.IOS_MAP_DAT0 )
		data2 = reg.read( SEG1.PAT.IOS_MAP_DAT0 )
		bits = data2 << 8
		dataline =  "0x%3x " % ( address )
		for bit in range( 48, 72 ) :
		 	if (bits & 0x80000000) : dataline = dataline + "X" 
			else : dataline = dataline + "."
			bits <<= 1
		bits = data1
		dataline = dataline + "|"
		for bit in range( 16, 48 ) :
		 	if (bits & 0x80000000) : dataline = dataline + "X" 
			else : dataline = dataline + "."
			bits <<= 1
		bits = data0
		dataline = dataline + "|"
		for bit in range( 0, 16 ) :
		 	if (bits & 0x80000000) : dataline = dataline + "X" 
			else : dataline = dataline + "."
			bits <<= 1
		bits <<= 2
		dataline = dataline = dataline + "|" 
		for bit in range( 14 ) :
		 	if ( bits & 0x80000000 ) : dataline = dataline + "E" 
			else : dataline = dataline + "."
			bits <<= 1
		print(dataline)

	print("\n")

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

nonDataChans = [9, 11, 21, 23, 33, 35, 45, 47, 57, 59, 71, 83]

# ---------------------------------------------
# Display burst setup values
# ---------------------------------------------
print("Burst Setup:")
fccCsr = reg.read(SEG1.PAT.FCC_CSR)
print("    FCC_CSR: 0x%x" % fccCsr)
stopOnCount = reg.read(SEG1.PAT.FCC_SOC) & SEG1.PAT.FCC_SOC_CNT
print("    StopOn Count:", stopOnCount, end=' ')
print(", Enabled:", (fccCsr & SEG1.PAT.FCC_CSR_ST_ON_CNT) != 0)
ignoreCount = reg.read(SEG1.PAT.FCC_IFC) & SEG1.PAT.FCC_IFC_CNT
print("    Ignore Count:", ignoreCount, end=' ')
print(", Enabled:", (fccCsr & SEG1.PAT.FCC_CSR_IF_ON_CNT) != 0)
trigCount = reg.read(SEG1.PAT.FCC_TRC) & SEG1.PAT.FCC_TRC_CNT
print("    Trigger Count:", trigCount, end=' ')
print(", Enabled:", (fccCsr & SEG1.PAT.FCC_CSR_TRIG_ON_CNT) != 0)
stopOnFail = (fccCsr & SEG1.PAT.FCC_CSR_ST_FL) != 0
print("    Stop On Fail:", stopOnFail)
repdecRate = reg.read(SEG1.PAT.REPDEC_RATE) & SEG1.PAT.REPDEC_RATE_SEL
print("    RepDec Rate:", repdecRate)
kapSegLen = reg.read(SEG1.PAT.JTC_KAP_SEG_LEN) & SEG1.PAT.JTC_KAP_SEG_LEN_VAL
kapEnable = (reg.read(SEG1.PAT.VGEN_CSR) & SEG1.PAT.VGEN_CSR_EN_KAP) != 0
print("    Keep-Alive Segment Length:", kapSegLen, ", Keep-Alive Enabled:", kapEnable)
trigEnables = reg.read(SEG1.PAT.TRIG_FLG_EN) & SEG1.PAT.TRIG_FLG_EN_VAL
print("    Trigger Flag Enables: 0x%x" % trigEnables)
print("")

# ---------------------------------------------
# Display Period Clock Setup Values
# ---------------------------------------------
print("Period Clock Setup Values:")
moonRef50 = reg.read(SEG1.PAT.TGEN_MOON_REF50_CNT)
print("    TGEN_MOON_REF50_CNT Register:", moonRef50)
moonDDS = reg.read(SEG1.PAT.TGEN_MOON_DDS_CNT)
print("    TGEN_MOON_DDS_CNT Register:", moonDDS)
moonCal = reg.read(SEG1.PAT.TGEN_MOON_CAL_CNT)
print("    TGEN_MOON_CAL_CNT Register:", moonCal)
moonFailCnt = reg.read(SEG1.PAT.TGEN_MOON_FAIL_CNT)
print("    TGEN_MOON_FAIL_CNT Register:", moonFailCnt)
startPM = reg.read(SEG1.PAT.PAT_START_PM)
print("    PAT_START_PM Register:", startPM)

moonCnt = reg.read(SEG1.PAT.PAT_START_MOON_CNT) & SEG1.PAT.PAT_START_MOON_CNT_VAL
for i in range(5) :
    moonCnt1 = reg.read(SEG1.PAT.PAT_START_MOON_CNT) & SEG1.PAT.PAT_START_MOON_CNT_VAL
if (moonCnt1 == moonCnt) and (moonCnt != 0) :
    print("    Trigger received ,  Moon Count: %d" % moonCnt)
else :
    print("    Trigger not received ,  Moon Count: (%d .. %d)" % (moonCnt, moonCnt1))
print("")

# ---------------------------------------------
# Display the Parallel Segment Order Table
# ---------------------------------------------
print("Parallel Segment Order Table:")
sotEnable = True;
if paddr != -1 :
    print("    Segment Table Address:", paddr)
else :
    paddr = reg.read(SEG1.PAT.SEG_ORDER_PTR) & SEG1.PAT.SEG_ORDER_PTR_ADR
    len = reg.read(SEG1.PAT.SEG_ORDER_LEN) & SEG1.PAT.SEG_ORDER_LEN_LGTH
    sotEnable = ((reg.read(SEG1.PAT.SEG_ORDER_LEN) & SEG1.PAT.SEG_ORDER_LEN_EN) != 0)
    print("    Segment Table Address:", paddr, " Segment Table Length:", len, end=' ')
    print(" Enabled:", sotEnable)

if sotEnable :

    reg.write(SEG1.PAT.TXR_DIR_ADR, paddr)

    while True :
	data0 = reg.read(SEG1.PAT.TXR_DIR_DAT)
	data1 = reg.read(SEG1.PAT.TXR_DIR_DAT)
	data2 = reg.read(SEG1.PAT.TXR_DIR_DAT)
	data3 = reg.read(SEG1.PAT.TXR_DIR_DAT)

	startPageAddr = data0 & 0x3fffffff
	startOffset = data1 & 0x7f
	jto = (data1 >> 8) & 0x3f
	fcBits = (data1 >> 16) & 0x3
	dcBits = (data1 >> 18) & 0x3
	ifBits = (data1 >> 20) & 0x3
	srBits = (data1 >> 22) & 0x3
	type = (data1 >> 24) & 0xff
	
	stopPageAddr  = data2 & 0x3fffffff
	stopOffset = data3 & 0x7f
	rptCnt = (data3 >> 8) & 0xffff
	endFlag = ((data3 >> 24) & 0xff) == 0xe

	print("        StartPageAddr: 0x%x (%d)" % (startPageAddr, startPageAddr), end=' ')
	print(", StartOffset: 0x%x (%d)" % (startOffset, startOffset), end=' ')
	print(", JTO: 0x%x" % jto, end=' ')
	print(", fc:", fcBits, end=' ')
	print(", dc:", dcBits, end=' ')
	print(", if:", ifBits, end=' ')
	print(", sr:", srBits, end=' ')
	print(", type:", type)

	print("        StopPageAddr: 0x%x (%d)" % (stopPageAddr, stopPageAddr), end=' ')
	print(", StopOffset: 0x%x (%d)" % (stopOffset, stopOffset), end=' ')
	print(", RptCnt:", rptCnt, end=' ')
	print(", EndFlag:", endFlag)

	if endFlag :
	    break
	else :
	    print("")
print("")

# ---------------------------------------------
# Display the Scan Segment Order Table
# ---------------------------------------------
print("Scan Segment Order Table:")
sotEnable = True;
if saddr != -1 :
    print("    Segment Table Address:", saddr)
else :
    saddr = reg.read(SEG1.PAT.SCAN_SEG_ORDER_PTR) & SEG1.PAT.SCAN_SEG_ORDER_PTR_ADR
    len = reg.read(SEG1.PAT.SCAN_SEG_ORDER_LEN) & SEG1.PAT.SCAN_SEG_ORDER_LEN_LGTH
    sotEnable = ((reg.read(SEG1.PAT.SCAN_SEG_ORDER_LEN) & SEG1.PAT.SCAN_SEG_ORDER_LEN_EN) != 0)
    print("    Segment Table Address:", saddr, " Segment Table Length:", len, end=' ')
    print(" Enabled:", sotEnable)

if sotEnable :

    reg.write(SEG1.PAT.TXR_DIR_ADR, saddr)

    while True :
	data0 = reg.read(SEG1.PAT.TXR_DIR_DAT)
	data1 = reg.read(SEG1.PAT.TXR_DIR_DAT)
	data2 = reg.read(SEG1.PAT.TXR_DIR_DAT)
	data3 = reg.read(SEG1.PAT.TXR_DIR_DAT)

	startPageAddr = data0 & 0x3fffffff
	startOffset = data1 & 0x7f
	type = (data1 >> 24) & 0xff
	
	stopPageAddr  = data2 & 0x3fffffff
	stopOffset = data3 & 0x7f
	endFlag = ((data3 >> 24) & 0xff) == 0xe

	print("        StartPageAddr: 0x%x (%d)" % (startPageAddr, startPageAddr), end=' ')
	print(", StartOffset: 0x%x (%d)" % (startOffset, startOffset), end=' ')
	print(" type:", type)

	print("        StopPageAddr: 0x%x (%d)" % (stopPageAddr, stopPageAddr), end=' ')
	print(", StopOffset: 0x%x (%d)" % (stopOffset, stopOffset), end=' ')
	print(", EndFlag:", endFlag)

	if endFlag :
	    break
	else :
	    print("")
print("")

# ---------------------------------------------
# Display Jump Cache Addresses
# ---------------------------------------------
print("Jump Cache Addresses:")
for cache in range(4, 17) :
    reg.write(SEG1.PAT.SEQ_GOTO_PTR_P, cache)
    data = reg.read(SEG1.PAT.SEQ_GOTO_PTR)
    addr = data & SEG1.PAT.SEQ_GOTO_PTR_ADR
    enable = (data & SEG1.PAT.SEQ_GOTO_PTR_EN) != 0
    print("    Cache %2d:  0x%-9x" % (cache, addr), ", Enabled:", enable)
print("")

# ---------------------------------------------
# Display RPTI Memory
# ---------------------------------------------
print("RPTI Memory:")
reg.write(SEG1.PAT.RPTI_MEM_P, 0)	# start from address 0
if rpti > 1024 : rpti = 1024
for i in range(rpti) :
    data = reg.read(SEG1.PAT.RPTI_MEM)
    print("    %4d: %d" % (i, data))
print("")

processIosTable()

# ---------------------------------------------
# Display DCM Map Memory
# ---------------------------------------------
print("DCM Map Memory ( capture bit (0-71) to channel (0-83) ):")
bitToPin = []
chanIter = rsrc.getResourceItemIter()
for bit in range(72) :
    reg.write(SEG1.PAT.DCM_MAP_P, (bit & SEG1.PAT.DCM_MAP_P_BITN) | SEG1.PAT.DCM_MAP_P_BITN_WE)
    bitToPin.append(reg.read(SEG1.PAT.DCM_MAP) & SEG1.PAT.PFC_FAIL_CNT_VAL)

# format display
for i in range(18) :
    print("   ", end=' ')
    for j in range(4) :
	bit = (j * 18) + i
	enable = (bitToPin[bit] & SEG1.PAT.DCM_MAP_EN) != 0
	chan = bitToPin[bit] & SEG1.PAT.DCM_MAP_SEL
	if enable :
	    print("  %2d: %2d,Enabled " % (bit, chan), end=' ')
	else :
	    print("  %2d: %2d,Disabled" % (bit, chan), end=' ')
    print("")
print("")

# ---------------------------------------------
# Display burst post-execution values
# ---------------------------------------------
print("Post-Execution:")
vgenCsr = reg.read(SEG1.PAT.VGEN_CSR)
print("    VGEN_CSR Register: 0x%x" % vgenCsr, end=' ')
runState = vgenCsr & 0x1f
if runState == 0 : print(",   Run-state: IDLE", end=' ')
elif runState == 8 : print(",   Run-state: PRIME", end=' ')
elif runState == 1 : print(",   Run-state: PRIMED", end=' ')
elif runState == 3 : print(",   Run-state: RUN", end=' ')
elif runState == 17 : print(",   Run-state: DONE", end=' ')
elif runState == 20 : print(",   Run-state: KAP", end=' ')
elif runState == 12 : print(",   Run-state: KAP_PRIME", end=' ')
elif runState == 5 : print(",   Run-state: KAP_EXIT", end=' ')
elif runState == 16 : print(",   Run-state: KAP_STOP", end=' ')
else : print(",   Run-state: ** Unknown **", end=' ')
if (vgenCsr & SEG1.PAT.VGEN_CSR_EN_KAP) != 0 : print(", KAP Enabled", end=' ')
if (vgenCsr & SEG1.PAT.VGEN_CSR_FRM_ERR) != 0 : print(", FRM_ERR", end=' ')
if (vgenCsr & SEG1.PAT.VGEN_CSR_CACHE_ERR) != 0 : print(", CACHE_ERR", end=' ')
print("")

vgenStat = reg.read(SEG1.PAT.VGEN_STAT)
print("    VGEN_STAT Register: 0x%x" % vgenStat, end=' ')
print(", FuncFail:", ((vgenStat & SEG1.PAT.VGEN_STAT_TRUE_FAIL) != 0), end=' ')
if (vgenStat & SEG1.PAT.VGEN_STAT_MTCH_TO) != 0 : print(", Match Timeout", end=' ')
if (vgenStat & SEG1.PAT.VGEN_STAT_RPT_TO) != 0 : print(", Repeat Timeout", end=' ')
if (vgenStat & SEG1.PAT.VGEN_STAT_LP1_TO) != 0 : print(", Loop1 Timeout", end=' ')
if (vgenStat & SEG1.PAT.VGEN_STAT_LP2_TO) != 0 : print(", Loop2 Timeout", end=' ')
print("")

reg.write(SEG1.PAT.VGEN_CACHE_STAT_P, 0)
vgenCacheStatus = reg.read(SEG1.PAT.VGEN_CACHE_STAT)
print("    VGEN_CACHE_STAT Register: 0x%x" % vgenCacheStatus)
fccCsr = reg.read(SEG1.PAT.FCC_CSR)
print("    FCC_CSR Register: 0x%x" % fccCsr)
seq_iptr = reg.read(SEG1.PAT.SEQ_IPTR)
seq_iptr_addr = (seq_iptr & 0xFFFFFF80) >> 3
seq_iptr_off = seq_iptr & 0x7f
print("    SEQ_IPTR Register: 0x%x (%d) Addr: 0x%x (%d) Offset: 0x%x (%d)" % (seq_iptr, seq_iptr, seq_iptr_addr, seq_iptr_addr, seq_iptr_off, seq_iptr_off))
last_iptr = reg.read(SEG1.PAT.LAST_IPTR)
last_iptr_addr_off = last_iptr & SEG1.PAT.LAST_IPTR_ADR
print("    LAST_IPTR Register: 0x%x (%d) Addr/offset: 0x%x (%d)" % (last_iptr, last_iptr, last_iptr_addr_off, last_iptr_addr_off))
iseg = reg.read(SEG1.PAT.SEQ_ISEG)
print("    SEQ_ISEG Register: %d" % iseg)

# iptr = reg.read(SEG1.PAT.SCAN_IPTR)
# page = (iptr & ~0x7f) >> 3
# offset = iptr & 0x7f
# print "    SCAN_IPTR Register: Page: 0x%x (%d), Offset: %d" % (page, page, offset)
# iseg = reg.read(SEG1.PAT.SCAN_ISEG)
# print "    SCAN_ISEG Register: %d" % iseg

print("")
cycleCountA = reg.read(SEG1.PAT.FCC_TSTCA) & SEG1.PAT.FCC_TSTCA_CNT
print("    Executed Instruction Count A: %d,  User Cycle Count: %d" % (cycleCountA, cycleCountA * 8))
cycleCountB = reg.read(SEG1.PAT.FCC_TSTCB) & SEG1.PAT.FCC_TSTCB_CNT
print("    Executed Instruction Count B: %d,  User Cycle Count: %d" % (cycleCountB, cycleCountB * 8))
seqFlags = reg.read(SEG1.PAT.SEQ_STAT_FLG) & SEG1.PAT.SEQ_STAT_FLG_VAL
print("    Sequencer Flags: 0x%x" % seqFlags)
print("        CPU:", (seqFlags & 0x10) != 0, end=' ')
print(", F1:", (seqFlags & 0x20) != 0, end=' ')
print(", F2:", (seqFlags & 0x40) != 0, end=' ')
print(", F3:", (seqFlags & 0x80) != 0)
print("")

# ---------------------------------------------
# Display post-execution fail counts
# ---------------------------------------------
globalFailCnt = reg.read(SEG1.PAT.GFC_FAIL_CNT) & SEG1.PAT.GFC_FAIL_CNT_VAL
print("Global Fail Count:", globalFailCnt)
print("")

print("Pin Fail Counts:")

# read fail counts from hardware
failCnt = []
failFlg = []
chanIter = rsrc.getResourceItemIter()
while chanIter.atEnd() == False :
    reg.setResource(chanIter.getResource())
    failCnt.append(reg.read(SEG1.PAT.PFC_FAIL_CNT) & SEG1.PAT.PFC_FAIL_CNT_VAL)
    failFlg.append(reg.read(SEG1.PAT.PFC_FAIL))
    next(chanIter)

# format display
for i in range(12) :
    print("   ", end=' ')
    for j in range(7) :
	chan = (j * 12) + i
	if chan in nonDataChans :
	    print("%2d: %-12s" % (chan, "N/A"), end=' ')
	else :
	    print("%2d: %-12d" % (chan, failCnt[chan]), end=' ')
    print("")
print("")

print("Pin Fail Flag (32 channels per word):")
chan = 0
print("    %2d: 0x%08x" % (chan, failFlg[chan] & 0xffffffff), end=' ')
chan = 32
print("                   %2d: 0x%08x" % (chan, failFlg[chan] & 0xffffffff), end=' ')
chan = 64
print("                                    %2d: 0x%08x\n" % (chan, failFlg[chan] & 0xffffffff))

# ---------------------------------------------
# Display capture setup values
# ---------------------------------------------
print("Capture Setup:")
maxFailCaptCount = reg.read(SEG1.PAT.CGEN_FAIL_LEN) & SEG1.PAT.CGEN_FAIL_LEN_VAL
print("    Max Fail Records to Capture:", maxFailCaptCount)
maxDataCaptCount = reg.read(SEG1.PAT.CGEN_DATA_LEN) & SEG1.PAT.CGEN_DATA_LEN_VAL
print("    Max Data Records to Capture:", maxDataCaptCount)
startCaptOnCycle = reg.read(SEG1.PAT.CGEN_TRIG_CNT) & SEG1.PAT.CGEN_TRIG_CNT_VAL
print("    Start Capture on Cycle:", startCaptOnCycle, end=' ')
filtCsr = reg.read(SEG1.PAT.CGEN_INPUT_FILT_CSR)
print(", Enabled:", (filtCsr & SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG_MD) == 0x40)
captArmAddr = reg.read(SEG1.PAT.CGEN_ARM_ADR) & SEG1.PAT.CGEN_ARM_ADR_ADR
print("    Capture Arm Address: 0x%x (%d)" % (captArmAddr, captArmAddr), end=' ')
print(", Enabled:", (filtCsr & SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_MD) == 0x2)
print("")

# ---------------------------------------------
# Display post-execution capture status values
# ---------------------------------------------
print("Capture Values:")
captFailCount = reg.read(SEG1.PAT.CSC_FAIL) & SEG1.PAT.CSC_FAIL_VAL
print("    Actual Captured Fail Record Count:", captFailCount)
captDataCount = reg.read(SEG1.PAT.CSC_DATA) & SEG1.PAT.CSC_DATA_VAL
print("    Actual Captured Data Record Count:", captDataCount)

captFailAddr = reg.read(SEG1.PAT.CSC_FAIL_PTR) & SEG1.PAT.CSC_FAIL_PTR_ADR
print("    Incremented Capture Fail Store Address Before Flush:", captFailAddr)
reg.write(SEG1.PAT.CSC_CSR, SEG1.PAT.CSC_CSR_FLUSH_NOW)		# insure cache is flushed to DRAM
captFailAddr = reg.read(SEG1.PAT.CSC_FAIL_PTR) & SEG1.PAT.CSC_FAIL_PTR_ADR
print("    Incremented Capture Fail Store Address After Flush:", captFailAddr)
captDataAddr = reg.read(SEG1.PAT.CSC_DATA_PTR) & SEG1.PAT.CSC_DATA_PTR_ADR
print("    Incremented Capture Data Store Address Before Flush:", captDataAddr)
reg.write(SEG1.PAT.CSC_CSR, SEG1.PAT.CSC_CSR_FLUSH_NOW)		# insure cache is flushed to DRAM
captDataAddr = reg.read(SEG1.PAT.CSC_DATA_PTR) & SEG1.PAT.CSC_DATA_PTR_ADR
print("    Incremented Capture Data Store Address After Flush:", captDataAddr)
print("")

cgenCsr = reg.read(SEG1.PAT.CGEN_CSR)
print("    CGEN_CSR Register: 0x%x" % cgenCsr, end=' ')
tciEnable = ((cgenCsr & SEG1.PAT.CGEN_CSR_TCI_MD) != 0)
print(", Test Count Inhibit Enabled:", tciEnable, end=' ')
if (cgenCsr & SEG1.PAT.CGEN_CSR_FIFO_OF) != 0 : print(", FIFO Overflow", end=' ')
if (cgenCsr & SEG1.PAT.CGEN_CSR_FIFO_UF) != 0 : print(", FIFO Underflow", end=' ')
print("")

cgenFilt = reg.read(SEG1.PAT.CGEN_INPUT_FILT_CSR)
print("    CGEN_INPUT_FILT_CSR Register: 0x%x" % cgenFilt, end=' ')
armMode = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_MD) >> SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM_MD_OFFSET
trigMode = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG_MD) >> SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG_MD_OFFSET
dcMode = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_DC_QUAL_MD) >> SEG1.PAT.CGEN_INPUT_FILT_CSR_DC_QUAL_MD_OFFSET
fcMode = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_FC_QUAL_MD) >> SEG1.PAT.CGEN_INPUT_FILT_CSR_FC_QUAL_MD_OFFSET
armEvnt = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_ARM) != 0
trigEvnt = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_TRIG) != 0
maxFailCapt = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_FC_LEN_REACH) != 0
maxDataCapt = (cgenFilt & SEG1.PAT.CGEN_INPUT_FILT_CSR_DC_LEN_REACH) != 0
print(" , Arm Mode: %d, TrigMode: %d, DC Mode: %d, FC Mode: %d," % (armMode, trigMode, dcMode, fcMode), end=' ')
print("ArmEvnt:", armEvnt, ", TrigEvnt:", trigEvnt, ", Max FC Reached:", maxFailCapt, ", Max DC Reached:", maxDataCapt)

cscCsr = reg.read(SEG1.PAT.CSC_CSR)
print("    CSC_CSR Register: 0x%x" % cscCsr, end=' ')
captFailOver = (cscCsr & SEG1.PAT.CSC_CSR_FAIL_CAPT_OVF) != 0
print(", CaptFailOverflow:", captFailOver, end=' ')
captDataOver = (cscCsr & SEG1.PAT.CSC_CSR_DATA_CAPT_OVF) != 0
print(", CaptDataOverflow:", captDataOver, end=' ')
captBusy = (cscCsr & SEG1.PAT.CSC_CSR_BUSY) != 0
print(", CaptBusy:", captBusy)
print("")

# ---------------------------------------------
# Display post-execution fail capture data
# ---------------------------------------------
captFailAddr = reg.read(SEG1.PAT.CSC_FAIL_PTR) & SEG1.PAT.CSC_FAIL_PTR_ADR
captFailCount = reg.read(SEG1.PAT.CSC_FAIL) & SEG1.PAT.CSC_FAIL_VAL
dcmMap = reg.read(SEG1.PAT.DCM_MAP_P)
wrdsPerRecord = ((dcmMap & SEG1.PAT.DCM_MAP_P_WORDN) >> SEG1.PAT.DCM_MAP_P_WORDN_OFFSET) + 1
if simMode :
    captFailCount = capt
    wrdsPerRecord = 3

print("")
print("Fail Capture Records (final captFailAddr = 0x%x (%d), numRecords = %d, wordsPerRecord = %d):" % (captFailAddr, captFailAddr, captFailCount, wrdsPerRecord))
print("")
print("                                                 ", " |--port 0--| |--port 1--| |--port 2--| |--port 3--| |--port 4--| |--port 5--| |--port 6--|")
print("                                                 ", "           11 111111112222 222222333333 333344444444 445555555555 666666666677 777777778888")
print("                                                 ", " 012345678901 234567890123 456789012345 678901234567 890123456789 012345678901 234567890123")
print("                                                 ", " ------------------------------------------------------------------------------------------")

if captFailCount > capt : captFailCount = capt
captFailAddr = 0

reg.write(SEG1.PAT.DCM_MAP_P, 0 | SEG1.PAT.DCM_MAP_P_VEC_DATA_MD_WE);
reg.write(SEG1.PAT.CLC_PTR, captFailAddr & SEG1.PAT.CLC_PTR_ADR)    # set fail start address
for record in range(captFailCount) :
    # read record from hardware
    vecAddr = reg.read(SEG1.PAT.CLC_DAT_0)
    ## print "-0-- 0x%08x ---" % (vecAddr)
    fc = (vecAddr & 0x40000000) != 0
    dc = (vecAddr & 0x80000000) != 0
    vecAddr &= 0x3fffffff
    cycleCnt = reg.read(SEG1.PAT.CLC_DAT_0)
    ## print "-1-- 0x%08x ---" % (cycleCnt)
    data = []
    for i in range(wrdsPerRecord) :
        ldata = reg.read(SEG1.PAT.CLC_DAT_0)
	data.append(ldata)
        ## print "-%d-- 0x%08x ---" % (2+i, ldata)

    # format and display
    vecStr = ""
    wrdIdx = 0
    bitPos = 0
    for chan in range(84) :
	if wrdIdx >= wrdsPerRecord :
	    break;
	if (chan % 12) == 0 :
	    vecStr = vecStr + " "
	if chan in nonDataChans :
	    vecStr = vecStr + "."
	    continue;
	if ((data[wrdIdx] & (1 << bitPos)) != 0) :
	    vecStr = vecStr + "1"
	else :
	    vecStr = vecStr + "0"
	bitPos += 1
	if bitPos > 31 :
	    bitPos = 0
	    wrdIdx += 1

    type = "  "
    if dc : type = "DC"
    if fc : type = "FC"

    adrStr = "Cyc: %d, Addr: 0x%x (%d)" % (cycleCnt, vecAddr, vecAddr)
    print("    %s %-41s  %s" % (type, adrStr, vecStr))

reg.write(SEG1.PAT.CLC_PTR, captFailAddr & SEG1.PAT.CLC_PTR_ADR)    # set fail start address to zero
print("")


# ---------------------------------------------
# Display post-execution data capture data
# ---------------------------------------------
captDataAddr = reg.read(SEG1.PAT.CSC_DATA_PTR) & SEG1.PAT.CSC_DATA_PTR_ADR
captDataCount = reg.read(SEG1.PAT.CSC_DATA) & SEG1.PAT.CSC_DATA_VAL
dcmMap = reg.read(SEG1.PAT.DCM_MAP_P)
wrdsPerRecord = ((dcmMap & SEG1.PAT.DCM_MAP_P_WORDN) >> SEG1.PAT.DCM_MAP_P_WORDN_OFFSET) + 1
if simMode :
    captDataCount = capt
    wrdsPerRecord = 3

print("")
print("Data Capture Records (final captDataAddr = 0x%x (%d), numRecords = %d, wordsPerRecord = %d):" % (captDataAddr, captDataAddr, captDataCount, wrdsPerRecord))
print("")
print("                                                 ", " |--port 0--| |--port 1--| |--port 2--| |--port 3--| |--port 4--| |--port 5--| |--port 6--|")
print("                                                 ", "           11 111111112222 222222333333 333344444444 445555555555 666666666677 777777778888")
print("                                                 ", " 012345678901 234567890123 456789012345 678901234567 890123456789 012345678901 234567890123")
print("                                                 ", " ------------------------------------------------------------------------------------------")

if captDataCount > capt : captDataCount = capt
captDataAddr = 0

reg.write(SEG1.PAT.DCM_MAP_P, SEG1.PAT.DCM_MAP_P_VEC_DATA_MD_WE);
reg.write(SEG1.PAT.CLC_PTR, (captDataAddr & SEG1.PAT.CLC_PTR_ADR) | SEG1.PAT.CLC_PTR_DATA_MD)
for record in range(captDataCount) :
    # read record from hardware
    vecAddr = reg.read(SEG1.PAT.CLC_DAT_0)
    fc = (vecAddr & 0x40000000) != 0
    dc = (vecAddr & 0x80000000) != 0
    vecAddr &= 0x3fffffff
    cycleCnt = reg.read(SEG1.PAT.CLC_DAT_0)
    data = []
    for i in range(wrdsPerRecord) :
	data.append(reg.read(SEG1.PAT.CLC_DAT_0))

    # format and display
    vecStr = ""
    wrdIdx = 0
    bitPos = 0
    for chan in range(84) :
	if wrdIdx >= wrdsPerRecord :
	    break;
	if (chan % 12) == 0 :
	    vecStr = vecStr + " "
	if chan in nonDataChans :
	    vecStr = vecStr + "."
	    continue;
	if ((data[wrdIdx] & (1 << bitPos)) != 0) :
	    vecStr = vecStr + "1"
	else :
	    vecStr = vecStr + "0"
	bitPos += 1
	if bitPos > 31 :
	    bitPos = 0
	    wrdIdx += 1

    type = "  "
    if dc : type = "DC"
    if fc : type = "FC"

    adrStr = "Cyc: %d, Addr: 0x%x (%d)" % (cycleCnt, vecAddr, vecAddr)
    print("    %s %-41s  %s" % (type, adrStr, vecStr))

reg.write(SEG1.PAT.CLC_PTR, (captDataAddr & SEG1.PAT.CLC_PTR_ADR) | SEG1.PAT.CLC_PTR_DATA_MD)    # set data start address to zero
print("")

# ---------------------------------------------
# Display SPMATCH Result Memory
# ---------------------------------------------
if spm > 64 : spm = 64

if spm == -1 :
    reg.write (SEG1.PAT.MATCH_FND_CSR, (SEG1.PAT.MATCH_FND_CSR_TX_COR_BYPASS_WE | SEG1.PAT.MATCH_FND_CSR_TX_COR_BYPASS))
    match_fnd_csr_value = reg.read(SEG1.PAT.MATCH_FND_CSR)
    if (match_fnd_csr_value & SEG1.PAT.MATCH_FND_CSR_TX_COR_BYPASS) :
        print("SPMATCH is setup for RX (compare) compensation only (MATCH_FND_CSR: 0x%x)" % (match_fnd_csr_value))
    else :
        print("SPMATCH is setup for RX (compare) and TX (drive) compensation (MATCH_FND_CSR: 0x%x)" % (match_fnd_csr_value))

if spm == -2 :
    reg.write (SEG1.PAT.MATCH_FND_CSR, (SEG1.PAT.MATCH_FND_CSR_TX_COR_BYPASS_WE))
    match_fnd_csr_value = reg.read(SEG1.PAT.MATCH_FND_CSR)
    if (match_fnd_csr_value & SEG1.PAT.MATCH_FND_CSR_TX_COR_BYPASS) :
        print("SPMATCH is setup for RX (compare) compensation only (MATCH_FND_CSR: 0x%x)" % (match_fnd_csr_value))
    else :
        print("SPMATCH is setup for RX (compare) and TX (drive) compensation (MATCH_FND_CSR: 0x%x)" % (match_fnd_csr_value))

if spm > 0 :
    # Dump SPMATCH Info

    match_fnd_csr_value = reg.read(SEG1.PAT.MATCH_FND_CSR)
    if (match_fnd_csr_value & SEG1.PAT.MATCH_FND_CSR_TX_COR_BYPASS) :
        print("SPMATCH is setup for RX (compare) compensation only (MATCH_FND_CSR: 0x%x)" % (match_fnd_csr_value))
    else :
        print("SPMATCH is setup for RX (compare) and TX (drive) compensation (MATCH_FND_CSR: 0x%x)" % (match_fnd_csr_value))
        
    match_fnd_p_value = reg.read(SEG1.PAT.MATCH_FND_P)
    match_fnd_p_adr_value = match_fnd_p_value & SEG1.PAT.MATCH_FND_P_ADR
    print("SPMATCH Results Memory Pointer MATCH_FND_P_ADR: %d (MATCH_FND_P: 0x%08x)" % (match_fnd_p_adr_value, match_fnd_p_value))
    reg.write(SEG1.PAT.MATCH_FND_P, SEG1.PAT.MATCH_FND_P_ADR_WE)	# start from address 0
    print("     #  MATCH  USER_OFFSET  MATCH_FND_DAT")
    print("    --  -----  -----------  -------------")
    for i in range(spm) :
        match_fnd_dat_value = reg.read(SEG1.PAT.MATCH_FND_DAT)
        matched = (match_fnd_dat_value & SEG1.PAT.MATCH_FND_DAT_STAT)
        hw_offset = (match_fnd_dat_value & SEG1.PAT.MATCH_FND_DAT_OS) >> SEG1.PAT.MATCH_FND_DAT_OS_OFFSET
        print("    %2d  %5d  %11d     0x%08x" % (i, matched, getSPMatchOffset(hw_offset), match_fnd_dat_value))
    print("")

    # Dump ALIGN Info

    mpat_status_value = reg.read(SEG1.PAT.MPAT_STATUS)
    print("MPAT_STATUS: 0x%x" % (mpat_status_value))
    port = 0
    chanIter = rsrc.getResourceItemIter()
    print("    PORT  ENABLE  MASTER   SLAVE   UI_OS    IDLE  ESTEP   ESETUP   EBUSY       DLY               PE_ALIGN_CSR")
    print("  ------  ------  ------  ------  ------  ------  ------  ------  ------   -------------------- -------------")
    while chanIter.atEnd() == False :
        for ii in range(12) :
            if ii == 0 :
                reg.setResource(chanIter.getResource())
                pe_align_csr_value = reg.read(SEG1.PAT.PE_ALIGN_CSR)
                p_en =        (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_EN)        >> SEG1.PAT.PE_ALIGN_CSR_EN_OFFSET
                p_mstr =      (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_CTL)       >> SEG1.PAT.PE_ALIGN_CSR_CTL_OFFSET
                p_slave =     (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_SLV_SEL)   >> SEG1.PAT.PE_ALIGN_CSR_SLV_SEL_OFFSET
                p_ui_os =     (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_UI_OS)     >> SEG1.PAT.PE_ALIGN_CSR_UI_OS_OFFSET
                p_idle =      (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_IDLE)      >> SEG1.PAT.PE_ALIGN_CSR_IDLE_OFFSET
                p_err_step =  (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_ERR_STEP)  >> SEG1.PAT.PE_ALIGN_CSR_ERR_STEP_OFFSET
                p_err_setup = (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_ERR_SETUP) >> SEG1.PAT.PE_ALIGN_CSR_ERR_SETUP_OFFSET
                p_err_busy =  (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_ERR_BUSY)  >> SEG1.PAT.PE_ALIGN_CSR_ERR_BUSY_OFFSET
                p_dly_rb =    (pe_align_csr_value & SEG1.PAT.PE_ALIGN_CSR_DLY_RB)    >> SEG1.PAT.PE_ALIGN_CSR_DLY_RB_OFFSET
                f_dly_rb =  p_dly_rb * marker_lsb;
                print("  %6d  %6d  %6d  %6d  %6d  %6d  %6d  %6d  %6d   %fps (%4d)    0x%08x" % (port, p_en, p_mstr, p_slave, p_ui_os, p_idle, p_err_step, p_err_setup, p_err_busy, f_dly_rb, p_dly_rb, pe_align_csr_value))
                port = port + 1
            next(chanIter)

    print("")

    chanIter = rsrc.getResourceItemIter()
    port = 0
    print("    PORT     BIG     MED      SM       PE_ALIGN_STEPS     BIG     MED      SM   PE_ALIGN_STEP_CNTS")
    print("  ------  ------  ------  ------  -------------------  ------  ------  ------  -------------------")
    while chanIter.atEnd() == False :
        for ii in range(12) :
            if ii == 0 :
                reg.setResource(chanIter.getResource())
                pe_align_steps_value = reg.read(SEG1.PAT.PE_ALIGN_STEPS)
                step_big_value = (pe_align_steps_value & SEG1.PAT.PE_ALIGN_STEPS_BIG) >> SEG1.PAT.PE_ALIGN_STEPS_BIG_OFFSET
                step_med_value = (pe_align_steps_value & SEG1.PAT.PE_ALIGN_STEPS_MED) >> SEG1.PAT.PE_ALIGN_STEPS_MED_OFFSET
                step_sm_value =  (pe_align_steps_value & SEG1.PAT.PE_ALIGN_STEPS_SM)  >> SEG1.PAT.PE_ALIGN_STEPS_SM_OFFSET
                pe_align_step_cnt_value = reg.read(SEG1.PAT.PE_ALIGN_STEP_CNTS)
                cnt_big_value = (pe_align_step_cnt_value & SEG1.PAT.PE_ALIGN_STEP_CNTS_BIG) >> SEG1.PAT.PE_ALIGN_STEP_CNTS_BIG_OFFSET
                cnt_med_value = (pe_align_step_cnt_value & SEG1.PAT.PE_ALIGN_STEP_CNTS_MED) >> SEG1.PAT.PE_ALIGN_STEP_CNTS_MED_OFFSET
                cnt_sm_value =  (pe_align_step_cnt_value & SEG1.PAT.PE_ALIGN_STEP_CNTS_SM)  >> SEG1.PAT.PE_ALIGN_STEP_CNTS_SM_OFFSET
                print("  %6d  %6d  %6d  %6d           0x%08x  %6d  %6d  %6d           0x%08x" % (port, step_big_value, step_med_value, step_sm_value, pe_align_steps_value, cnt_big_value, cnt_med_value, cnt_sm_value, pe_align_step_cnt_value))
                port = port + 1
            next(chanIter)
    print("")
