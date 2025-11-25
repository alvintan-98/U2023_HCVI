#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_PD3x import *
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_GX1 import *
from InstrGeneric import TesterBus

# --------------------------------------------------

slots = ""
slotlist = []
abort = 0
logfails = 0
logall = 0
logwrap = 0
logstart = 0
ifc = 0
soc = 0
prime = 0
event = 0
debug = 0
folder_index = -1
setflag = 0
resetflag = 0

usage = """BurstDebug:

Optional Parameters:
    -slot=n       : To select a single slot
    -slots=n,m    : To select the slot/segments (Example: 9,19,3-5,4,6..10,12.1,12.2)
    -abort        : To abort current burst
    -logfails=0   : To setup history log to log fail cycles. Overwritten by -logall   option. Note: When both -logall and -logfails are supplied, -logall wins.
    -logall=0     : To setup history log to log  all cycles. Overwritten by -logfails option. Note: When both -logall and -logfails are supplied, -logall wins.
    -logwrap=0    : To setup history log to wrap at max address
    -logstart=0   : To setup history log to start logging at given count
    -ifc=0        : To setup ignore fail count (Enabled when ifc > 0. Disabled when ifc == -1. No change when ifc == 0)
    -soc=0        : To setup stop on couont (Enabled when soc > 0. Disabled when soc == -1. No change when soc == 0)
    -prime        : To prime last burst
    -start        : To issue TestStart pattern burst event (same as -event=1)
    -resume       : To issue TestResume pattern burst event (same as -event=2)
    -event=1,2    : To generate 1=TestStart, 2=TestResume event (slots clause is ignored)
    -folder=-1    : To identify the folder index to use for generating event (defaults to first folder, if only single event folder is active)
    -setflag=0    : To   set the FLAG bits (BIT0,1 = Reserved, BIT2 = TCI, BIT3 = IFAIL, BIT4 = CPU, BIT5 = F1, BIT6 = F2, BIT7 = F3)
    -resetflag=0  : To reset the FLAG bits (BIT0,1 = Reserved, BIT2 = TCI, BIT3 = IFAIL, BIT4 = CPU, BIT5 = F1, BIT6 = F2, BIT7 = F3)
    -debug        : To print additional debug information

Example:
// To abort the current burst on all segments of slot 9
BurstDebug -slots=9 -abort
// To prime all the segment of slot 9 for next execution
BurstDebug -slots=9 -prime
// To prime only second segment of slot 9 for next execution
BurstDebug -slots=9.2 -prime
// To generate TestStart event for starting burst
BurstDebug -start
// To primt all segments of slot 9, followed by TestStart event for starting burst
BurstDebug -slots=9 -abort -prime -start

"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slots
    global abort
    global logfails
    global logall
    global logwrap
    global logstart
    global ifc
    global soc
    global prime
    global event
    global debug
    global folder_index
    global setflag
    global resetflag
    err = 0
    argc = 0
    slot = -1
    for arg in sys.argv:
        argc = argc + 1
        if argc <= 1:
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if   cmd == "-abort": abort = 1
            elif cmd == "-logfails": logfails = 1
            elif cmd == "-logall": logall = 1
            elif cmd == "-logwrap": logwrap = 1
            elif cmd == "-prime": prime = 1
            elif cmd == "-start": event = 1
            elif cmd == "-resume": event = 2
            elif cmd == "-debug": debug = 1
            else: err = 1
        elif len(asplit) != 2: err = 1
        elif cmd == "-slot":
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if slot < 0 or slot > 63:
                err = 1
            slots = asplit[1]
        elif cmd == "-slots":
            slots = asplit[1]
        elif cmd == "-abort":
            abort = int(asplit[1])        # abort is always decimal (Base10)
            if abort < 0 or abort > 1:
                err = 1
        elif cmd == "-logfails":
            logfails = int(asplit[1])     # logfails is always decimal (Base10)
            if logfails < 0 or logfails > 1:
                err = 1
        elif cmd == "-logall":
            logall = int(asplit[1])       # logall is always decimal (Base10)
            if logall < 0 or logall > 1:
                err = 1
        elif cmd == "-logwrap":
            logwrap = int(asplit[1])      # logwrap is always decimal (Base10)
            if logwrap < 0 or logwrap > 1:
                err = 1
        elif cmd == "-logstart":
            logstart = int(asplit[1])     # logstart is always decimal (Base10)
            if logstart < 0:
                err = 1
        elif cmd == "-ifc":
            ifc = int(asplit[1])          # ifc is always decimal (Base10)
            if ifc < -1:
                err = 1
        elif cmd == "-soc":
            soc = int(asplit[1])          # soc is always decimal (Base10)
            if soc < -1:
                err = 1
        elif cmd == "-prime":
            prime = int(asplit[1])        # prime is always decimal (Base10)
            if prime < 0 or prime > 1:
                err = 1
        elif cmd == "-event":
            event = int(asplit[1])        # event is always decimal (Base10)
            if event < 0 or event > 10:
                err = 1
        elif cmd == "-folder":
            folder_index = int(asplit[1])        # event is always decimal (Base10)
            if folder_index < -1:
                err = 1
        elif cmd == "-setflag":
            setflag = int(asplit[1], 0)        # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
        elif cmd == "-resetflag":
            resetflag = int(asplit[1], 0)     # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
        elif cmd == "-debug":
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif cmd == "-caphost": pass # CAP picks this up.
        elif cmd == "-capport": pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

def decode_FCC_CSR(fcc_csr_value):
    buffer = ""
    if (fcc_csr_value & SEG1.STG.FCC_CSR_ST_ON_CNT):
        buffer += ",ST_ON_CNT"
    if (fcc_csr_value & SEG1.STG.FCC_CSR_ST_FL):
        buffer += ",ST_FL"
    if (fcc_csr_value & SEG1.STG.FCC_CSR_IF_ON_CNT):
        buffer += ",IF_ON_CNT"
    if (fcc_csr_value & SEG1.STG.FCC_CSR_TRIG_ON_CNT):
        buffer += ",TRIG_ON_CNT"
    if (fcc_csr_value & SEG1.STG.FCC_CSR_ST_HALT):
        buffer += ",ST_HALT"
    if (fcc_csr_value & SEG1.STG.FCC_CSR_ST_HALT_FL):
        buffer += ",ST_HALT_FL"
    return buffer

#--------------------------------------------------------------------------------------

def decode_HIST_CSR(hist_csr_value):
    buffer = ""
    buffer += "Log: "
    if hist_csr_value & SEG1.STG.HIST_CSR_ALL:
        buffer += "ALL"
    else:
        buffer += "FAIL"
    buffer += ", Wrap: "
    if hist_csr_value & SEG1.STG.HIST_CSR_WRAP:
        buffer += "ON"
    else:
        buffer += "OFF"
    buffer += ", Arm: "
    if hist_csr_value & SEG1.STG.HIST_CSR_ARM == 0x00:
        buffer += "IMMEDIATE"
    elif hist_csr_value & SEG1.STG.HIST_CSR_ARM == 0x10:
        buffer += "CountA"
    elif hist_csr_value & SEG1.STG.HIST_CSR_ARM == 0x20:
        buffer += "CountB"
    else:
        buffer += "Invalid"
    buffer += ", Trig: "
    if hist_csr_value & SEG1.STG.HIST_CSR_TRIG == 0x000:
        buffer += "OFF"
    elif hist_csr_value & SEG1.STG.HIST_CSR_TRIG == 0x080:
        buffer += "ON FAIL"
    else:
        buffer += "Invalid"
    return buffer

#--------------------------------------------------------------------------------------

dict_vgen_csr_stat = {
    0 : "IDLE",
    1 : "PRIMED",
    3 : "RUN",
    5 : "KAP_EXIT",
    8 : "PRIME",
    12: "KAP_PRIME",
    16: "KAP_STOP",
    17: "DONE",
    20: "KAP"
    }
def vgen_csr_stat_name(vgen_csr_stat):
    try:
        return (dict_vgen_csr_stat[vgen_csr_stat])
    except:
        return ("Invalid")

#--------------------------------------------------------------------------------------

def decode_VGEN_CSR(vgen_csr_value):
    buffer = "State: " + vgen_csr_stat_name(vgen_csr_value & 0x1F)
    buffer += ", KAPC: " + str((vgen_csr_value & (0x1 << SEG1.STG.VGEN_CSR_KAPC_OFFSET)) != 0)
    buffer += ", EN_KAP: " + str((vgen_csr_value & (0x1 << SEG1.STG.VGEN_CSR_EN_KAP_OFFSET)) != 0)
    if (vgen_csr_value & (SEG1.STG.VGEN_CSR_LPT_ERR | SEG1.STG.VGEN_CSR_LPH_ERR | SEG1.STG.VGEN_CSR_RET_ERR | SEG1.STG.VGEN_CSR_JSR_ERR | SEG1.STG.VGEN_CSR_FRM_ERR | SEG1.STG.VGEN_CSR_CACHE_ERR | SEG1.STG.VGEN_CSR_ADR_ERR)):
        buffer += "Error["
        if vgen_csr_value & SEG1.STG.VGEN_CSR_LPT_ERR:
            buffer += ",LPT"
        if vgen_csr_value & SEG1.STG.VGEN_CSR_LPH_ERR:
            buffer += ",LPH"
        if vgen_csr_value & SEG1.STG.VGEN_CSR_RET_ERR:
            buffer += ",RET"
        if vgen_csr_value & SEG1.STG.VGEN_CSR_JSR_ERR:
            buffer += ",JSR"
        if vgen_csr_value & SEG1.STG.VGEN_CSR_FRM_ERR:
            buffer += ",FRM"
        if vgen_csr_value & SEG1.STG.VGEN_CSR_CACHE_ERR:
            buffer += ",CACHE"
        if vgen_csr_value & SEG1.STG.VGEN_CSR_ADR_ERR:
            buffer += ",ADR"
        buffer += "]"
    return buffer

# ---------------------------------------------------------------------------

def waitForSegPrime(reg):
    global debug
    vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
    if debug == 1:
        print ("waitForSegPrime(reg) -0- : VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
    vgen_primed = vgen_csr_value & 0xF
        
    while vgen_primed != 1 and vgen_primed != 5:
        vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
        if debug == 1:
            print ("waitForSegPrime(reg) -1- : VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
        vgen_primed = vgen_csr_value & 0xF

# ---------------------------------------------------------------------------

def waitForSegDone(reg):
    global debug
    vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
    if debug == 1:
        print ("waitForSegDone(reg) -0- : VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
    vgen_primed = vgen_csr_value & 0xF
        
    while vgen_primed != 0:
        vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
        if debug == 1:
            print ("waitForSegDone(reg) -1- : VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
        vgen_primed = vgen_csr_value & 0xF

# ---------------------------------------------------------------------------

def abortSegBurst(reg):
    global debug
    if debug == 1:
        print ("abortSegBurst(reg): reg.getBusName() =", reg.getBusName())
        vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
        print ("abortSegBurst(reg) before: VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
    reg.write(SEG1.STG.VGEN_CSR, SEG1.STG.VGEN_CSR_CPU_HALT)
    waitForSegDone(reg)
    if debug == 1:
        vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
        print ("abortSegBurst(reg) after: VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
    
# ---------------------------------------------------------------------------

def abortSlotBurst(slotlist):
    global debug
    reg = TesterBus.Register()

    for slot in slotlist:
        if debug == 1:
            print ("abortSlotBurst(slotlist): slot =", slot)
        slotSegIter = TesterBus.Resource(slot).getSegmentRsrcIter()
        while (slotSegIter.atEnd() == False):
            reg.setResource(slotSegIter.getResource())
            abortSegBurst(reg)
            slotSegIter.next()
    
# ---------------------------------------------------------------------------

def primeSegBurst(reg):
    global debug
    if debug == 1:
        print ("primeSegBurst(reg): reg.getBusName() =", reg.getBusName())
    pvsot_ptr_value = reg.read(SEG1.STG.PVSOT_PTR)
    pvsot_len_value = reg.read(SEG1.STG.PVSOT_LEN)
    num_sot_entries = (pvsot_len_value & SEG1.STG.PVSOT_LEN_LGTH) << SEG1.STG.PVSOT_LEN_LGTH_OFFSET
    if debug == 1:
        print ("primeSegBurst(reg): PVSOT Addr  : %10d (0x%08x)" % (pvsot_ptr_value, pvsot_ptr_value & 0xFFFFFFFF))
        print ("primeSegBurst(reg): PVSOT Length: %10d (0x%08x)" % (num_sot_entries, num_sot_entries & 0xFFFFFFFF))

    if num_sot_entries > 0:
        if logfails == 1 or logall == 1 or logwrap == 1 or logstart > 0:
            hist_csr_value = 0
            if logall == 1:
                hist_csr_value |= SEG1.STG.HIST_CSR_ALL_WE | SEG1.STG.HIST_CSR_ALL
            elif logfails == 1:
                hist_csr_value |= SEG1.STG.HIST_CSR_ALL_WE
            if logwrap == 1:
                hist_csr_value |= SEG1.STG.HIST_CSR_WRAP_WE | SEG1.STG.HIST_CSR_WRAP
            else:
                hist_csr_value |= SEG1.STG.HIST_CSR_WRAP_WE
            if logstart > 0:
                hist_csr_value |= SEG1.STG.HIST_CSR_ARM_WE | (0x1 << SEG1.STG.HIST_CSR_ARM_OFFSET)
                reg.write(SEG1.STG.HIST_ARM_CTR, logstart)
                if debug == 1:
                    print ("primeSegBurst(reg): HIST_ARM_CTR: %d (0x%08x)" % (logstart, logstart))
            if debug == 1:
                print ("primeSegBurst(reg): HIST_CSR    : 0x%08x (%s)" % (hist_csr_value & 0xFFFFFFFF, decode_HIST_CSR(hist_csr_value)))
            reg.write(SEG1.STG.HIST_CSR, hist_csr_value)
        if ifc != 0 or soc != 0:
            fcc_csr_value = 0
            fcc_soc_value = 0
            fcc_ifc_value = 0
            if soc < 0:
                fcc_csr_value |= SEG1.STG.FCC_CSR_ST_WE
            elif soc > 0:
                fcc_csr_value |= (SEG1.STG.FCC_CSR_ST_WE | SEG1.STG.FCC_CSR_ST_ON_CNT)
                fcc_soc_value = soc
            if ifc < 0:
                fcc_csr_value |= SEG1.STG.FCC_CSR_IF_WE
            elif ifc > 0:
                fcc_csr_value |= (SEG1.STG.FCC_CSR_IF_WE | SEG1.STG.FCC_CSR_IF_ON_CNT)
                fcc_ifc_value = ifc
            if fcc_csr_value > 0:
                reg.write(SEG1.STG.FCC_CSR, fcc_csr_value)
                if debug == 1:
                    print ("primeSegBurst(reg): FCC_CSR    : 0x%08x (%s)" % (fcc_csr_value & 0xFFFFFFFF, decode_FCC_CSR(fcc_csr_value)))
            if fcc_soc_value > 0:
                reg.write(SEG1.STG.FCC_SOC, fcc_soc_value)
                if debug == 1:
                    print ("primeSegBurst(reg): FCC_SOC    : 0x%08x (%d)" % (fcc_soc_value & 0xFFFFFFFF, fcc_soc_value))
            if fcc_ifc_value > 0:
                reg.write(SEG1.STG.FCC_IFC, fcc_ifc_value)
                if debug == 1:
                    print ("primeSegBurst(reg): FCC_IFC    : 0x%08x (%d)" % (fcc_ifc_value & 0xFFFFFFFF, fcc_ifc_value))
        vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
        if debug == 1:
            print ("primeSegBurst(reg): VGEN_CSR    : 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
        reg.write(SEG1.STG.VGEN_CSR, SEG1.STG.VGEN_CSR_INIT_SEQ | SEG1.STG.VGEN_CSR_MODE_WE | (vgen_csr_value & SEG1.STG.VGEN_CSR_KAP))
        waitForSegPrime(reg);
    else:
        if debug == 1:
            print ("primeSegBurst(reg): FAIL, num_sot_entries = %d" % (num_sot_entries))

# ---------------------------------------------------------------------------

def primeSlotBurst(slotlist):
    reg = TesterBus.Register()
    global debug
    for slot in slotlist:
        if debug == 1:
            print ("primeSlotBurst(slotlist): slot =", slot)
        slotSegIter = TesterBus.Resource(slot).getSegmentRsrcIter()
        while (slotSegIter.atEnd() == False):
            reg.setResource(slotSegIter.getResource())
            primeSegBurst(reg)
            slotSegIter.next()

# ---------------------------------------------------------------------------

def setSeqFlag(reg, setflag):
    global debug
    if debug == 1:
        print ("setFlag(reg): reg.getBusName() =", reg.getBusName())
    vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
    seq_stat_flg_value = reg.read(SEG1.STG.SEQ_STAT_FLG)
    if debug == 1:
        print ("setFlag(reg): VGEN_CSR     : 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
        print ("setFlag(reg): SEQ_STAT_FLG : %10d (0x%08x)" % (seq_stat_flg_value, seq_stat_flg_value & 0xFFFFFFFF))
    reg.write(SEG1.STG.SEQ_STAT_FLG_SET, setflag & SEG1.STG.SEQ_STAT_FLG_SET_VAL)

# ---------------------------------------------------------------------------

def setFlag(slotList, setflag):
    global debug
    for slot in slotlist:
        if debug == 1:
            print ("setFlag(slotlist): slot =", slot)
        slotSegIter = TesterBus.Resource(slot).getSegmentRsrcIter()
        while (slotSegIter.atEnd() == False):
            reg.setResource(slotSegIter.getResource())
            setSeqFlag(reg, setflag)
            slotSegIter.next()
    
# ---------------------------------------------------------------------------

def resetSegFlag(reg, resetflag):
    global debug
    if debug == 1:
        print ("resetFlag(reg): reg.getBusName() =", reg.getBusName())
    vgen_csr_value = reg.read(SEG1.STG.VGEN_CSR)
    seq_stat_flg_value = reg.read(SEG1.STG.SEQ_STAT_FLG)
    if debug == 1:
        print ("resetFlag(reg): VGEN_CSR     : 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))
        print ("resetFlag(reg): SEQ_STAT_FLG : %10d (0x%08x)" % (seq_stat_flg_value, seq_stat_flg_value & 0xFFFFFFFF))
    reg.write(SEG1.STG.SEQ_STAT_FLG_CLR, resetflag & SEG1.STG.SEQ_STAT_FLG_CLR_VAL)

# ---------------------------------------------------------------------------

def resetFlag(slotList, resetflag):
    global debug
    for slot in slotlist:
        if debug == 1:
            print ("resetFlag(slotlist): slot =", slot)
        slotSegIter = TesterBus.Resource(slot).getSegmentRsrcIter()
        while (slotSegIter.atEnd() == False):
            reg.setResource(slotSegIter.getResource())
            resetSegFlag(reg, resetflag)
            slotSegIter.next()
    
# ---------------------------------------------------------------------------

def resolveSegBusyLoop(reg):
    global debug
    vgen_busy = reg.read(SEG1.STG.VGEN_CSR) & VGEN_CSR_BUSY
    if debug == 1:
        print ("resolveSegBusyLoop(reg) -0- : VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))

    while vgen_busy == VGEN_CSR_BUSY:
        vgen_busy = reg.read(SEG1.STG.VGEN_CSR) & VGEN_CSR_BUSY
        if debug == 1:
            print ("resolveSegBusyLoop(reg) -1- : VGEN_CSR: 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(vgen_csr_value)))

#--------------------------------------------------------------------------------------

def generateEvent(event, folder_index):
    global debug
    ## event: 1="TestStart", 2="TestResume"
    rtCap=TesterBus.CAP.CapArea("utlrt")
   
    evCap=rtCap.getArea("Hw.THCTL.EventDebug")
    
    folders = evCap.getSarray("Folder", 0, 0)
    
    if len(folders) == 0:
        print ("No Active folders found!!!")
        print ("Need to be in context of PatternSetup!!!")
        sys.exit()
    if folder_index == -1:
        if len(folders) > 1:
            print ("Multiple folders detected, select the one which you want to use (0 based index. i.e., to select 1st folder add \"-folder=0\" option).")
            print ("Active folders are: %s " % folders)
            sys.exit()
        folder = folders[0]
    else:
        if folder_index >= len(folders):
            print ("Invalid folder index %d given. Only %d folders are active." % (folder_index, len(folders)))
            print ("Active folders are: %s " % folders)
            sys.exit()
        folder = folders[folder_index]

    evCap.setS("Folder", folder)
    fCap=evCap.getArea("Folder")
    if debug == 1:
        print ("Before the Start event:")
        print (fCap.getS("Display"))

    ##print "event = ", event
    ## Generate Start/Resume event
    if event == 1:
        fCap.setS("Generate", "TestStart")
    elif event == 2:
        fCap.setS("Generate", "TestResume")

    if debug == 1:
        print ("After the Start event:")
        print (fCap.getS("Display"))

    sys.exit()

#--------------------------------------------------------------------------------------

def FillSlotList(slots):
    ## starting with empty slotlist
    slotlist = []
    if len(slots) == 0:
        ## Fill the slotlist with all installed instuments of type GX
        for instrument in ["GX1", "GX1_SPEARLET", "GX1_SPEALESS"]:
            try:
                if debug == 1:
                    print ("FillSlotList(slots, slotlist): filling slots for instrument type =", instrument)
                instrument_res = TesterBus.Resource(instrument)
                slotlist += instrument_res.listSlots()
            except:
                pass
    else:
        ## Fill the slotlist with user given slot list (Example: 1,3..7,10-13,15.1,16.2)
        slot_splits = slots.split(",")
        last_slot = -1
        for token in slot_splits:
            if debug == 1:
                print ("FillSlotList(slots, slotlist): filling slots for slot =", token)
            if "-" in token: ## Format n-m
                start_slot = int(token[:token.find("-")])
                end_slot   = int(token[token.find("-")+1:])
                if debug == 1:
                    print ("FillSlotList(slots, slotlist): DASH, start_slot = %d, end_slot=%d" % (start_slot, end_slot))
                for slot in xrange(start_slot, end_slot+1):
                    slotlist.append("Slot"+str(slot))
                    last_slot = slot
            elif ".." in token: ## Format n..m
                start_slot = int(token[:token.find("..")])
                end_slot = int(token[token.find("..")+2:])
                slot_incr = start_slot - last_slot
                if debug == 1:
                    print ("FillSlotList(slots, slotlist): ELLPISE, start_slot = %d, end_slot=%d, slot_incr=%d" % (start_slot, end_slot, slot_incr))
                for slot in xrange(start_slot, end_slot+1, slot_incr):
                    slotlist.append("Slot"+str(slot))
                    last_slot = slot
            elif "." in token: ## Format n.m (where n is slow number and m is segment number)
                slot = int(token[:token.find(".")])
                seg  = int(token[token.find(".")+1:])
                if debug == 1:
                    print ("FillSlotList(slots, slotlist): DOT, slot = %d, seg = %d" % (slot, seg))
                slotlist.append("Slot"+str(slot)+"_STGSeg"+str(seg))
            else:
                slot = int(token)
                if debug == 1:
                    print ("FillSlotList(slots, slotlist): slot = %d" % (slot))
                slotlist.append("Slot"+str(slot))
                last_slot = slot
            if debug == 1:
                print ("FillSlotList(slots, slotlist): last_slot=%d" % (last_slot))
    if debug == 1:
        print ("FillSlotList(slots, slotlist): slotlist =", slotlist)
    return slotlist

#--------------------------------------------------------------------------------------

################################################
# MAIN:
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    print("This Script is not valid as its not been updated for PD3X instrument at this time. Exiting Now.")
    sys.exit() # Script does not support for PD3X
    if processMyArgs(): # help information
        print (usage)
        sys.exit()
    
    import CAP
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    #phex = TesterBus.CAP.phex
    simMode = TesterBus.isSimMode()
    reg = TesterBus.Register()
    if debug == 1:
        # See who we are connected to.
        print (TesterBus.tbus.getS("CAP.RootNavigator.Display"))
        print()
    
    # ---------------------------------------------------------------------------
    
    print()
    print ("Command: BurstDebug -slots=%s -abort=%d -prime=%d -event=%d -folder=%d -setflag=%d -resetflag=%d -logall=%d -soc=%d -ifc=%d" % (slots, abort, prime, event, folder_index, setflag, resetflag, logall, soc, ifc))
    print()
    
    slotlist = FillSlotList(slots)
    
    if abort == 1:
        abortSlotBurst(slotlist)
    
    if prime == 1:
        primeSlotBurst(slotlist)
    
    if setflag > 0:
        setFlag(slotlist, setflag)
    
    if resetflag > 0:
        resetFlag(slotlist, resetflag)
    
    if event > 0:
        generateEvent(event, folder_index) ## event 1="TestStart", 2="TestResume"
    
    sys.exit()
    
    # ---------------------------------------------------------------------------
    

if __name__ == '__main__':
    main()
    
