#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_PD3x import *
from PHX_PD3x import *
from InstrGeneric import TesterBus
#----------------------------------------------------

slot = 5
segment = 1
start_loc = -1
num_loc = -1
status = 1
hist_log = 0
fails = 0
hist_start = -1
hist_num = -1
fail_status = 0
kap_status = 1
cache_status = 0
moon_status = 0
crc_status = 0
debug = 0
pdPatLoadOffset=16777216

usage = """DumpBurstInfo:

Optional Parameters:
    -slot=n         : Slot to display, default = 9
    -seg=n          : Segment (1-4) default 1
    -start=n        : SOT starting vector location (default = -1 for last burst SOT)
    -num=n          : Number of SOT entries (default = -1 for reading till END entry is detected (max=20 entries are checked))
    -fails          : To dump the per-pin fail information
    -hist_log       : To dump the history log (pattern, fail) information
      -hist_start=n : History log starting location (default = -1 for last burst log)
      -hist_num=n   : Number of History log entries (default = -1 for last burst log)
    -fail_status    : To dump the burst FAIL FLAG status information
    -cache_status   : To dump the burst cache information
    -moon_status    : To dump the burst moon status information
    -crc_status     : To dump the burst crc status information
    -debug          : To print additional debug information

Example:
// To dump last burst information status information
DumpBurstInfo -slot=9 -seg=1
// To dump last burst information with history log information
DumpBurstInfo -slot=9 -seg=1 -hist_log
// To dump the \"NumEntries\" History log information from \"StartEntry\" log location 
DumpBurstInfo -slot=9 -seg=1 -hist_log -hist_start=<StartEntry> -hist_num=<NumEntries>
// To dump \"NumEntries\" PVSOT enties from \"StartAddr\" vector address
DumpBurstInfo -slot=9 -seg=1 -start=<StartAddr> -num=<NumEntries>

"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global segment
    global start_loc
    global num_loc
    global status
    global hist_log
    global fails
    global hist_start
    global hist_num
    global fail_status
    global kap_status
    global cache_status
    global moon_status
    global crc_status
    global debug
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if argc <= 1:
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if   cmd == "-status": status = 1
            elif cmd == "-hist_log": hist_log = 1
            elif cmd == "-fails": fails = 1
            elif cmd == "-fail_status": fail_status = 1
            elif cmd == "-kap_status": kap_status = 1
            elif cmd == "-cache_status": cache_status = 1
            elif cmd == "-moon_status": moon_status = 1
            elif cmd == "-crc_status": crc_status = 1
            elif cmd == "-debug": debug = 1
            else: err = 1
        elif len(asplit) != 2: err = 1
        elif cmd == "-slot":
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if slot < 0 or slot > 63:
                err = 1
        elif (cmd == "-seg"):
            segment = int(asplit[1])      # segment is always decimal (Base10)
            if (segment < 1) | (segment > 4) :
                err = 1
        elif cmd == "-start":
            start_loc = int(asplit[1], 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if start_loc < -1 or start_loc >= 16*1024*1024:
                err = 1
        elif cmd == "-num":
            num_loc = int(asplit[1], 0)   # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if num_loc < -1 or num_loc >= 1024:
                err = 1
        elif cmd == "-status":
            status = int(asplit[1])       # status is always decimal (Base10)
            if status < 0 or status > 1:
                err = 1
        elif cmd == "-hist_log":
            hist_log = int(asplit[1])     # hist_log is always decimal (Base10)
            if hist_log < 0 or hist_log > 1:
                err = 1
        elif cmd == "-fails":
            fails = int(asplit[1])     # fails is always decimal (Base10)
            if fails < 0 or fails > 1:
                err = 1
        elif cmd == "-hist_start":
            hist_start = int(asplit[1], 0) # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if hist_start < -1 or hist_start >= 1024:
                err = 1
        elif cmd == "-hist_num":
            hist_num = int(asplit[1], 0)  # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if hist_num < -1 or hist_num > 1024:
                err = 1
        elif cmd == "-fail_status":
            fail_status = int(asplit[1])  # fail_status is always decimal (Base10)
            if fail_status < 0 or fail_status > 1:
                err = 1
        elif cmd == "-kap_status":
            kap_status = int(asplit[1])   # kap_status is always decimal (Base10)
            if kap_status < 0 or kap_status > 1:
                err = 1
        elif cmd == "-cache_status":
            cache_status = int(asplit[1]) # cache_status is always decimal (Base10)
            if cache_status < 0 or cache_status > 1:
                err = 1
        elif cmd == "-moon_status":
            moon_status = int(asplit[1]) # moon_status is always decimal (Base10)
            if moon_status < 0 or moon_status > 1:
                err = 1
        elif cmd == "-crc_status":
            crc_status = int(asplit[1]) # crc_status is always decimal (Base10)
            if crc_status < 0 or crc_status > 1:
                err = 1
        elif cmd == "-debug":
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif cmd == "-caphost": pass # CAP picks this up.
        elif cmd == "-capport": pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

dict_sotTypeName = {
    0  : "",
    1  : "PAR",  # Parallel vector stream
    2  : "DSP",  # DSP Type (1-bit per channel)
    3  : "MDSP", # DSP Type (1-bit per channel, unique pattern per site)
    5  : "SCAN", # Serial SCAN stream (2-bit per channel)
    6  : "OPC",  # Opcode stream
    7  : "IOS",  # IO control set (Tornado)
    8  : "MSPG", # MSPG segment type
    9  : "MODI", # Modification Steam for op code/parameter field
    14 : "END"   # End of packet / segment
    }

def sot_type_name(sot_type):
    try:
        return (dict_sotTypeName[sot_type])
    except:
        return ("Invalid")

#--------------------------------------------------------------------------------------

def sot_rpt_count_name(rpt_count):
    if rpt_count == 0:
        return ""
    elif rpt_count >= 1 and rpt_count <= 0xFFFE:
        return "RPT " + str(rpt_count)
    elif rpt_count == 0xFFFF:
        return "RPT INFINITE"
    else:
        return "RPT INVALID"

#--------------------------------------------------------------------------------------

def sot_adr1_cntl_names(adr1):
    buffer = ""
    add_comma = False

    sot_rpt_count = adr1 & 0xFFFF
    rpt_count_name = sot_rpt_count_name(sot_rpt_count)
    if len(rpt_count_name) > 0:
        if add_comma == True:
            buffer += ", "
        buffer += rpt_count_name
        add_comma = True

    sot_cntl_flags_1 = (adr1 >> 16) & 0xFF
    if sot_cntl_flags_1 & 0x20:
        if add_comma == True:
            buffer += ", "
        if sot_cntl_flags_1 & 0x10:
            buffer += "IFC ON"
        else:
            buffer += "IFC OFF"
        add_comma = True
    if sot_cntl_flags_1 & 0x8:
        if add_comma == True:
            buffer += ", "
        if sot_cntl_flags_1 & 0x1:
            buffer += "DC ON"
        else:
            buffer += "DC OFF"
        add_comma = True
    if sot_cntl_flags_1 & 0x2:
        if add_comma == True:
            buffer += ", "
        if sot_cntl_flags_1 & 0x4:
            buffer += "HC ON"
        else:
            buffer += "HC OFF"
        add_comma = True
    return buffer

#--------------------------------------------------------------------------------------

def sot_adr3_cntl_names(adr3):
    sot_cntl_value = (adr3 >> 24) & 0xFF
    return sot_type_name(sot_cntl_value)

#--------------------------------------------------------------------------------------

def sot_instruction_name(buffer):
    ctrl_instruction = ""
    add_comma = False

    ctrl_names = sot_adr1_cntl_names(buffer[1])
    if len(ctrl_names) > 0:
        if add_comma == True:
            ctrl_instruction += ", "
        add_comma = True
        ctrl_instruction += ctrl_names

    end_name = sot_adr3_cntl_names(buffer[3])
    if len(end_name) > 0:
        if add_comma == True:
            ctrl_instruction += ", "
        add_comma = True
        ctrl_instruction += end_name
    return ctrl_instruction

#--------------------------------------------------------------------------------------

cacheStatLU = [ "NOP", "FTCH", "USED", "RDY"]

def dumpLastBurstPVSOT(num_loc):

    reg = TesterBus.Register()
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    reg.setRegisterBus(rsrc.getInstrument().getRegisterBus("Seg"+str(segment)))

    # Start/end on chunk boundries
    reg.write(SEG1.PD3.RDSIZE_ALT, 0xA0000000)
   
    
    global debug, cache_status

    print( "Dumping of Pattern Segment Order Table (PVSOT) based on last burst:")
    pvsot_ptr_value = reg.read(SEG1.PD3.PVSOT_PTR)
    if pvsot_ptr_value & 0xffffffff == 0xdeadbad1:
        print( "Read SEG1.PD3.PVSOT_PTR = DEADBAD1 code!!!!")
        sys.exit()
    pvsot_len_value = reg.read(SEG1.PD3.PVSOT_LEN)
    num_sot_entries = (pvsot_len_value & SEG1.PD3.PVSOT_LEN_LGTH) << SEG1.PD3.PVSOT_LEN_LGTH_OFFSET
    print( "    PVSOT Addr  : %10d (0x%08x)" % (pvsot_ptr_value, pvsot_ptr_value & 0xFFFFFFFF))
    print( "    PVSOT Length: %10d (0x%08x)" % (num_sot_entries, num_sot_entries & 0xFFFFFFFF))

    # CAUTION: DDRDAT is in terms of memory address. Hence multiply PVSOT_PTR by 7 to get the memory address.
    vmem_data_p_value = pvsot_ptr_value * 7
    reg.write(SEG1.PD3.DDRDAT_P, vmem_data_p_value+pdPatLoadOffset)
    if debug == 1:
        print( "    DDRDAT_P  : %10d (0x%08x)" % ((vmem_data_p_value+pdPatLoadOffset), (vmem_data_p_value+pdPatLoadOffset) & 0xFFFFFFFF))

    if num_sot_entries > 0:
        print()
        print( "%10s  %4s  %23s  %23s  %30s   %10s %10s %10s %10s" % ( "User Addr", "Type",     "StartVectorAddress",      "StopVectorAddress", "Control Instructions          ", "   Data[0]", "   Data[1]", "   Data[2]", "   Data[3]"))
        print( "%10s  %4s  %23s  %23s  %30s   %10s %10s %10s %10s" % ("----------", "----", "----------------------", "----------------------", "------------------------------", "----------", "----------", "----------", "----------"))
    pvsot_buffer = reg.dmaRead(SEG1.PD3.DDRDAT, num_sot_entries * 4)
    user_vector_addr = pvsot_ptr_value - 1
    for ii in range(num_sot_entries):
        if ii % 2 == 0:
            user_vector_addr += 1
        buffer = pvsot_buffer[ii*4:ii*4+4]
        sot_type = (buffer[1] >> 24) & 0xff
        if sot_type == 1 or sot_type == 0: # Type = 1 for PAR vectors
            start_vector_addr = buffer[0] & 0xFFFFFFFF
            stop_vector_addr  = buffer[2] & 0xFFFFFFFF
            sot_instructions  = sot_instruction_name(buffer)
            print( "%10d  %4s  %10d (0x%08x)  %10d (0x%08x)  %-30s  [0x%08x 0x%08x 0x%08x 0x%08x]" % (user_vector_addr, sot_type_name(sot_type), start_vector_addr, start_vector_addr, stop_vector_addr, stop_vector_addr, sot_instructions, buffer[0] & 0xFFFFFFFF, buffer[1] & 0xFFFFFFFF, buffer[2] & 0xFFFFFFFF, buffer[3] & 0xFFFFFFFF))
            if "END" in sot_instructions:
                break # Found end, hence no need to print any more SOT entries. Break out of for ii in range(num_sot_entries): loop
        else:
            print( "Unknown SOT type of %d detected, valid type = 1 (PAR)" % (sot_type))
    print()

    if cache_status == 1:
        print( "Dumping of Pattern Segment Order Table Cache (PV_SOC):")
        pv_soc_p_value = 0
        reg.write(SEG1.PD3.PV_SOC_P, pv_soc_p_value)
        if debug == 1:
            print( "    PV_SOC_P    : %10d (0x%08x)" % (pv_soc_p_value, pv_soc_p_value & 0xFFFFFFFF))

        end_detected = False
        if num_loc == -1:
            num_loc = 20
        if num_loc > 0:
            print()
            print( "%10s  %4s  %23s  %23s  %30s   %10s %10s %10s %10s" % ("Cache Addr", "Type",     "StartVectorAddress",      "StopVectorAddress", "Control Instructions          ", "   Data[0]", "   Data[1]", "   Data[2]", "   Data[3]"))
            print( "%10s  %4s  %23s  %23s  %30s   %10s %10s %10s %10s" % ("----------", "----", "----------------------", "----------------------", "------------------------------", "----------", "----------", "----------", "----------"))
        pvsoc_buffer = reg.dmaRead(SEG1.PD3.PV_SOC, num_loc * 4)
        cache_addr = -1
        for ii in range(num_loc):
            cache_addr += 1
            buffer = pvsoc_buffer[ii*4:ii*4+4]
            sot_type = (buffer[1] >> 24) & 0xff
            if sot_type == 1 or sot_type == 0: # Type = 1 for PAR vectors
                start_vector_addr = buffer[0] & 0xFFFFFFFF
                stop_vector_addr  = buffer[2] & 0xFFFFFFFF
                sot_instructions  = sot_instruction_name(buffer)
                print( "%10d  %4s  %10d (0x%08x)  %10d (0x%08x)  %-30s  [0x%08x 0x%08x 0x%08x 0x%08x]" % (cache_addr, sot_type_name(sot_type), start_vector_addr, start_vector_addr, stop_vector_addr, stop_vector_addr, sot_instructions, buffer[0] & 0xFFFFFFFF, buffer[1] & 0xFFFFFFFF, buffer[2] & 0xFFFFFFFF, buffer[3] & 0xFFFFFFFF))
                if "END" in sot_instructions:
                    end_detected = True
                    break # Found end, hence no need to print any more SOT entries. Break out of for ii in range(num_loc): loop
            else:
                print( "Unknown SOT type of %d detected, valid type = 1 (PAR)" % (sot_type))
        if num_loc > 0 and end_detected == False:
            print( "Aborting dump of PV_SOC after %d entries. No END entry detected." % (num_loc))
        print()

        print( "VGEN_CACHE_STAT : (Note: Only non-zero (Non-NOP) states displayed)")
        reg.write(SEG1.PD3.VGEN_CACHE_STAT_P, 0)
        cache_stat_buffer = reg.dmaRead(SEG1.PD3.VGEN_CACHE_STAT, 64)
        for ii in range(64):
            cache_stat_ii = cache_stat_buffer[ii]
            if ((cache_stat_ii > 0) & ((cache_stat_ii & 0x3) != 0)):
                print( "        [%2d]        : 0x%08x (State: %4s, VectorAddress: %6d)" % (ii, cache_stat_ii & 0xFFFFFFFF, cacheStatLU[cache_stat_ii & 0x3], (cache_stat_ii >> 2) * 4))
        print()


#--------------------------------------------------------------------------------------

def dumpPVSOT(start_loc, num_loc):
    reg = TesterBus.Register()
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    reg.setRegisterBus(rsrc.getInstrument().getRegisterBus("Seg"+str(segment)))

    reg.write(SEG1.PD3.RDSIZE_ALT, 0xA0000000)

    global debug
    print( "Dumping of Pattern Segment Order Table (PVSOT) at given location:")
    if num_loc == -1:
        num_loc = 20
    if debug == 1:
        print( "    start_loc = %10d (0x%08x), num_loc = %10d (0x%08x)" % (start_loc, start_loc & 0xFFFFFFFF, num_loc, num_loc & 0xFFFFFFFF))
    # CAUTION: DDRDAT_P is in terms of memory address. Hence multiply start_loc by 7 to get the DDRDAT_P address.
    vmem_data_p_value = start_loc * 7
    reg.write(SEG1.PD3.DDRDAT_P, vmem_data_p_value+pdPatLoadOffset)
    if debug == 1:
        print( "    DDRDAT_P  : %10d (0x%08x)" % ((vmem_data_p_value+pdPatLoadOffset), (vmem_data_p_value+pdPatLoadOffset) & 0xFFFFFFFF))

    end_detected = False
    pvsot_buffer = reg.dmaRead(SEG1.PD3.DDRDAT, num_loc * 4)
    user_vector_addr = start_loc - 1
    if num_loc > 0:
        print()
        print( "%10s  %4s  %23s  %23s  %30s   %10s %10s %10s %10s" % ( "User Addr", "Type",     "StartVectorAddress",      "StopVectorAddress", "Control Instructions          ", "   Data[0]", "   Data[1]", "   Data[2]", "   Data[3]"))
        print( "%10s  %4s  %23s  %23s  %30s   %10s %10s %10s %10s" % ("----------", "----", "----------------------", "----------------------", "------------------------------", "----------", "----------", "----------", "----------"))
        if pvsot_buffer[0] & 0xffffffff == 0xdeadbad1:
            print( "Read SEG1.PD3.VMEM_DAT = DEADBAD1 code!!!!")
            sys.exit()
    for ii in range(num_loc):
        if ii % 2 == 0:
            user_vector_addr += 1
        buffer = pvsot_buffer[ii*4:ii*4+4]
        sot_type = (buffer[1] >> 24) & 0xff
        if sot_type == 1 or sot_type == 0: # Type = 1 for PAR vectors
            start_vector_addr = buffer[0] & 0xFFFFFFFF
            stop_vector_addr  = buffer[2] & 0xFFFFFFFF
            sot_instructions  = sot_instruction_name(buffer)
            print( "%10d  %4s  %10d (0x%08x)  %10d (0x%08x)  %-30s  [0x%08x 0x%08x 0x%08x 0x%08x]" % (user_vector_addr, "PAR", start_vector_addr, start_vector_addr, stop_vector_addr, stop_vector_addr, sot_instructions, buffer[0] & 0xFFFFFFFF, buffer[1] & 0xFFFFFFFF, buffer[2] & 0xFFFFFFFF, buffer[3] & 0xFFFFFFFF))
            if "END" in sot_instructions:
                end_detected = True
        else:
            print( "Unknown SOT type of %d detected, valid type = 1 (PAR)" % (sot_type))
    if num_loc > 0 and end_detected == False:
        print( "Aborting dump of SOT after %d entries. No END entry detected." % (num_loc))
    print()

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

def decode_VMC_REF_CSR(vmc_ref_csr):
    buffer = ""
    max_cnt_reached = (vmc_ref_csr & SEG1.PD3.VMC_REF_CSR_MAX_CNT_REACHED) >> SEG1.PD3.VMC_REF_CSR_MAX_CNT_REACHED_OFFSET
    buffer += "MAX_CNT_REACHED: " + str(max_cnt_reached)
    ref_max_cnt = (vmc_ref_csr & SEG1.PD3.VMC_REF_CSR_REF_MAX_CNT) >> SEG1.PD3.VMC_REF_CSR_REF_MAX_CNT_OFFSET
    buffer += ", REF_MAX_CNT: " + str(ref_max_cnt)
    phase = (vmc_ref_csr & SEG1.PD3.VMC_REF_CSR_PHASE) >> SEG1.PD3.VMC_REF_CSR_PHASE_OFFSET
    buffer += ", PHASE: " + str(phase)
    timer = (vmc_ref_csr & SEG1.PD3.VMC_REF_CSR_TIMER) >> SEG1.PD3.VMC_REF_CSR_TIMER_OFFSET
    buffer += ", TIMER: " + str(timer)
    mode = (vmc_ref_csr & SEG1.PD3.VMC_REF_CSR_MODE) >> SEG1.PD3.VMC_REF_CSR_MODE_OFFSET
    buffer += ", MODE: " + str(mode)
    return buffer

#--------------------------------------------------------------------------------------

def decode_VGEN_CSR(reg, vgen_csr_value):
    buffer = "State: " + vgen_csr_stat_name(vgen_csr_value & 0x1F)
    buffer += ", KAPC: " + str((int)((vgen_csr_value & (0x1 << SEG1.PD3.VGEN_CSR_KAPC_OFFSET)) != 0))
    buffer += ", EN_KAP: " + str((vgen_csr_value & (0x1 << SEG1.PD3.VGEN_CSR_EN_KAP_OFFSET)) != 0)
    if (vgen_csr_value & (SEG1.PD3.VGEN_CSR_MTCH_ERR | SEG1.PD3.VGEN_CSR_SEQ_ERR | SEG1.PD3.VGEN_CSR_LPT_ERR | SEG1.PD3.VGEN_CSR_LPH_ERR | SEG1.PD3.VGEN_CSR_RET_ERR | SEG1.PD3.VGEN_CSR_JSR_ERR | SEG1.PD3.VGEN_CSR_FRM_ERR | SEG1.PD3.VGEN_CSR_CACHE_ERR | SEG1.PD3.VGEN_CSR_ADR_ERR)):
        buffer += ", Error["
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_MTCH_ERR:
            buffer += " MTCH"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_SEQ_ERR:
            buffer += " SEQ"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_LPT_ERR:
            buffer += " LPT"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_LPH_ERR:
            buffer += " LPH"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_RET_ERR:
            buffer += " RET"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_JSR_ERR:
            buffer += " JSR"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_FRM_ERR:
            buffer += " FRM"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_CACHE_ERR:
            buffer += " CACHE"
        if vgen_csr_value & SEG1.PD3.VGEN_CSR_ADR_ERR:
            buffer += " ADR"
        buffer += " ]"
    if vgen_csr_value & SEG1.PD3.VGEN_CSR_CACHE_ERR:
        vmc_ref_csr = reg.read(SEG1.PD3.VMC_REF_CSR)
        buffer += ", VMC_REF_CSR: ("
        buffer += decode_VMC_REF_CSR(vmc_ref_csr)
        buffer += ")"
    return buffer

#--------------------------------------------------------------------------------------

def decode_STATUS(status_value):
    buffer = ""
    if (status_value & SEG1.PD3.STATUS_TGERR):
        buffer += ",TGERR"
    if (status_value & SEG1.PD3.STATUS_PSERR):
        buffer += ",PSERR"
    if (status_value & SEG1.PD3.STATUS_CFLG):
        buffer += ",CFLG"
    if (status_value & SEG1.PD3.STATUS_F3):
        buffer += ",F3"
    if (status_value & SEG1.PD3.STATUS_F2):
        buffer += ",F2"
    if (status_value & SEG1.PD3.STATUS_F1):
        buffer += ",F1"
    if (status_value & SEG1.PD3.STATUS_PDONE):
        buffer += ",PDONE"
    if (status_value & SEG1.PD3.STATUS_INIT_SEQ):
        buffer += ",INIT_SEQ"
    if (status_value & SEG1.PD3.STATUS_KAP):
        buffer += ",KAP"
    if (status_value & SEG1.PD3.STATUS_BUSY):
        buffer += ",BUSY"
    if (status_value & SEG1.PD3.STATUS_RUN_EN):
        buffer += ",RUN_EN"
    if (status_value & SEG1.PD3.STATUS_PE_CAL_UNF_OVF):
        buffer += ",PE_CAL_UNF_OVF"
    if (status_value & SEG1.PD3.STATUS_ADC_CAL_UNF_OVF):
        buffer += ",ADC_CAL_UNF_OVF"
    if (status_value & SEG1.PD3.STATUS_PE_BUSY):
        buffer += ",PE_BUSY"
    if (status_value & SEG1.PD3.STATUS_SS_PEND):
        buffer += ",SS_PEND"
    if (status_value & SEG1.PD3.STATUS_ADC_PD_BUSY):
        buffer += ",ADC_PD_BUSY"
    if (status_value & SEG1.PD3.STATUS_ADC_PD):
        buffer += ",ADC_PD"
    if (status_value & SEG1.PD3.STATUS_TRIG_ERR):
        buffer += ",TRIG_ERR"
    if (status_value & SEG1.PD3.STATUS_DDR_INIT):
        buffer += ",DDR_INIT"
    if (status_value & SEG1.PD3.STATUS_BIST_ERR):
        buffer += ",BIST_ERR"
    if (status_value & SEG1.PD3.STATUS_DAC0_RFLAG):
        buffer += ",DAC0_RFLAG"
    if (status_value & SEG1.PD3.STATUS_DAC0_CLR):
        buffer += ",DAC0_CLR"
    if (status_value & SEG1.PD3.STATUS_CNV_ERR):
        buffer += ",CNV_ERR"
    if (status_value & SEG1.PD3.STATUS_CHSW_PENDING):
        buffer += ",CHSW_PENDING"
    if (status_value & SEG1.PD3.STATUS_CHSW_BUSY):
        buffer += ",CHSW_BUSY"
    if (status_value & SEG1.PD3.STATUS_CPSW_PENDING):
        buffer += ",CPSW_PENDING"
    if (status_value & SEG1.PD3.STATUS_CPSW_BUSY):
        buffer += ",CPSW_BUSY"
    if (status_value & SEG1.PD3.STATUS_DAC0_BUSY):
        buffer += ",DAC0_BUSY"
    if (status_value & SEG1.PD3.STATUS_PMU_SPI_BUSY):
        buffer += ",PMU_SPI_BUSY"
    if (status_value & SEG1.PD3.STATUS_MEASURE_BUSY):
        buffer += ",MEASURE_BUSY"
    if (status_value & SEG1.PD3.STATUS_PLL_ERR):
        buffer += ",PLL_ERR"
    return buffer

#--------------------------------------------------------------------------------------

def decode_VGEN_STAT(vgen_stat_value):
    buffer = ""
    if (vgen_stat_value & SEG1.PD3.VGEN_STAT_VGEN_SEQ_FLG):
        buffer += "FLG["
        if (vgen_stat_value & 0x80):
            buffer += ",F3"
        if (vgen_stat_value & 0x40):
            buffer += ",F2"
        if (vgen_stat_value & 0x20):
            buffer += ",F1"
        if (vgen_stat_value & 0x10):
            buffer += ",CPU"
        if (vgen_stat_value & 0x8):
            buffer += ",IFAIL"
        if (vgen_stat_value & 0x4):
            buffer += ",TCI"
        if (vgen_stat_value & 0x2):
            buffer += ",RESERVED2"
        if (vgen_stat_value & 0x1):
            buffer += ",MatchActive"
        buffer += "]"
    if (vgen_stat_value & SEG1.PD3.VGEN_STAT_SEQF):
        buffer += ",SEQF"
    if (vgen_stat_value & SEG1.PD3.VGEN_STAT_FRM):
        buffer += ",FRM"
    if (vgen_stat_value & SEG1.PD3.VGEN_STAT_MTCH_TO):
        buffer += ",MTCH_TO"
    if (vgen_stat_value & SEG1.PD3.VGEN_STAT_RPT_TO):
        buffer += ",RPT_TO"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 0)):
        buffer += ",LP0"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 1)):
        buffer += ",LP1"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 2)):
        buffer += ",LP2"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 3)):
        buffer += ",LP3"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 4)):
        buffer += ",LP4"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 5)):
        buffer += ",LP5"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 6)):
        buffer += ",LP6"
    if (vgen_stat_value & (0x1 << SEG1.PD3.VGEN_STAT_LP_TO_OFFSET + 7)):
        buffer += ",LP7"
    if (vgen_stat_value & SEG1.PD3.VGEN_STAT_TRUE_FAIL):
        buffer += ",TRUE_FAIL"
    return buffer
    
#--------------------------------------------------------------------------------------

def decode_SEQ_STAT_FLG(seq_stat_flg_value):
    buffer = "VAL["
    if (seq_stat_flg_value & 0x80):
        buffer += ",F3"
    if (seq_stat_flg_value & 0x40):
        buffer += ",F2"
    if (seq_stat_flg_value & 0x20):
        buffer += ",F1"
    if (seq_stat_flg_value & 0x10):
        buffer += ",CPU"
    if (seq_stat_flg_value & 0x8):
        buffer += ",IFAIL"
    if (seq_stat_flg_value & 0x4):
        buffer += ",TCI"
    if (seq_stat_flg_value & 0x2):
        buffer += ",RESERVED"
    if (seq_stat_flg_value & 0x1):
        buffer += ",MatchActive"
    buffer += "]"
    return buffer
    
#--------------------------------------------------------------------------------------

def decode_FCC_CSR(fcc_csr_value):
    buffer = ""
    if (fcc_csr_value & SEG1.PD3.FCC_CSR_ST_ON_CNT):
        buffer += ",ST_ON_CNT"
    if (fcc_csr_value & SEG1.PD3.FCC_CSR_ST_FL):
        buffer += ",ST_FL"
    if (fcc_csr_value & SEG1.PD3.FCC_CSR_IF_ON_CNT):
        buffer += ",IF_ON_CNT"
    if (fcc_csr_value & SEG1.PD3.FCC_CSR_TRIG_ON_CNT):
        buffer += ",TRIG_ON_CNT"
    if (fcc_csr_value & SEG1.PD3.FCC_CSR_ST_HALT):
        buffer += ",ST_HALT"
    if (fcc_csr_value & SEG1.PD3.FCC_CSR_ST_HALT_FL):
        buffer += ",ST_HALT_FL"
    return buffer

# ---------------------------------------------------------------------------

def decode_MOON_REF50_CNT(moon_ref50_cnt):
    buffer = ""
    buffer += "MSYNC_EN: " + str((int)((moon_ref50_cnt & SEG1.PD3.MOON_REF50_CNT_MSYNC_EN) != 0))
    moon_ref50_cnt_cval = (moon_ref50_cnt & SEG1.PD3.MOON_REF50_CNT_CVAL) >> SEG1.PD3.MOON_REF50_CNT_CVAL_OFFSET
    buffer += ", CVAL: " + str(moon_ref50_cnt_cval)
    return buffer

# ---------------------------------------------------------------------------

def decode_PAT_START_PM(pat_start_pm):
    buffer = ""
    pat_start_pm_dly = (pat_start_pm & SEG1.PD3.PAT_START_PM_DLY) >> SEG1.PD3.PAT_START_PM_DLY_OFFSET
    buffer += "DLY: " + str(pat_start_pm_dly)
    return buffer

# ---------------------------------------------------------------------------

def decode_PAT_START_MOON_CNT(pat_start_moon_cnt):
    buffer = ""
    buffer += "MSYNC_EN: " + str((int)((pat_start_moon_cnt & SEG1.PD3.PAT_START_MOON_CNT_MSYNC_EN) != 0))
    pat_start_moon_cnt_val = (pat_start_moon_cnt & SEG1.PD3.PAT_START_MOON_CNT_VAL) >> SEG1.PD3.PAT_START_MOON_CNT_VAL_OFFSET
    buffer += ", VAL: " + str(pat_start_moon_cnt_val)
    return buffer

# ---------------------------------------------------------------------------

def decode_PAT_START_CSR(pat_start_csr):
    buffer = ""
    # Using RESUME_CSR_RESCTR and RESUME_CSR_RESCTR_OFFSET, as XDB not updated for this field in PAT_START_CSR register
    pat_start_csr_cnt = (pat_start_csr & SEG1.PD3.RESUME_CSR_RESCTR) >> SEG1.PD3.RESUME_CSR_RESCTR_OFFSET
    buffer += "STCNT: " + str(pat_start_csr_cnt)
    pat_start_csr_moon = (pat_start_csr & SEG1.PD3.PAT_START_CSR_MOON) >> SEG1.PD3.PAT_START_CSR_MOON_OFFSET
    buffer += ", MOON: " + str(pat_start_csr_moon)
    return buffer

# ---------------------------------------------------------------------------

def decode_PAT_START_INST_T0(pat_start_inst_t0):
    buffer = ""
    pat_start_inst_t0_slt = (pat_start_inst_t0 & SEG1.PD3.PAT_START_INST_T0_SLT) >> SEG1.PD3.PAT_START_INST_T0_SLT_OFFSET
    buffer += "SLT: " + str(pat_start_inst_t0_slt * 5) + " nS"
    pat_start_inst_t0_dat = (pat_start_inst_t0 & SEG1.PD3.PAT_START_INST_T0_DAT) >> SEG1.PD3.PAT_START_INST_T0_DAT_OFFSET
    buffer += ", DAT: " + str(pat_start_inst_t0_dat * 5) + " nS"
    return buffer

# ---------------------------------------------------------------------------

def decode_MSYNC_DLY(msync_dly):
    buffer = ""
    msync_dly_dly = (msync_dly & SEG1.PD3.MSYNC_DLY_DLY) >> SEG1.PD3.MSYNC_DLY_DLY_OFFSET
    buffer += "DLY: " + str(msync_dly_dly) + " in clk_ref100 cycles"
    return buffer

# ---------------------------------------------------------------------------

def decode_PAT_START_CLK_CNT(pat_start_clk_cnt):
    buffer = ""
    pat_start_clk_cnt_val = (pat_start_clk_cnt & SEG1.PD3.PAT_START_CLK_CNT_VAL) >> SEG1.PD3.PAT_START_CLK_CNT_VAL_OFFSET
    buffer += "VAL: " + str(pat_start_clk_cnt_val) + " ref100 cycles expired when start trigger was received"
    return buffer

# ---------------------------------------------------------------------------

def decode_RESUME_CSR(resume_csr):
    buffer = ""
    resume_csr_resctr = (resume_csr & SEG1.PD3.RESUME_CSR_RESCTR) >> SEG1.PD3.RESUME_CSR_RESCTR_OFFSET
    buffer += "RESCTR: " + str(resume_csr_resctr)
    resume_csr_moon = (resume_csr & SEG1.PD3.RESUME_CSR_MOON) >> SEG1.PD3.RESUME_CSR_MOON_OFFSET
    buffer += ", MOON: " + str(resume_csr_moon)
    return buffer

# ---------------------------------------------------------------------------

def decode_RES_LATENCY_CNT(res_latency_cnt):
    buffer = ""
    res_latency_cnt_cyc = (res_latency_cnt & SEG1.PD3.RES_LATENCY_CNT_CYC) >> SEG1.PD3.RES_LATENCY_CNT_CYC_OFFSET
    buffer += "CYC: " + str(res_latency_cnt_cyc) + " in terms of user period"
    res_latency_cnt_dly = (res_latency_cnt & SEG1.PD3.RES_LATENCY_CNT_DLY) >> SEG1.PD3.RES_LATENCY_CNT_DLY_OFFSET
    buffer += ", DLY: " + str(res_latency_cnt_dly) + " in terms of clock domain"
    return buffer

# ---------------------------------------------------------------------------

def decode_RES_LATENCY_MEAS(res_latency_meas):
    buffer = ""
    res_latency_meas_cyc = (res_latency_meas & SEG1.PD3.RES_LATENCY_MEAS_CYC) >> SEG1.PD3.RES_LATENCY_MEAS_CYC_OFFSET
    buffer += "CYC: " + str(res_latency_meas_cyc) + " in terms of user period"
    res_latency_meas_dly = (res_latency_meas & SEG1.PD3.RES_LATENCY_MEAS_DLY) >> SEG1.PD3.RES_LATENCY_MEAS_DLY_OFFSET
    buffer += ", DLY: " + str(res_latency_meas_dly) + " in terms of clock domain"
    return buffer

# ---------------------------------------------------------------------------

def dumpBurstStatus():
    
    reg = TesterBus.Register()
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    reg.setRegisterBus(rsrc.getInstrument().getRegisterBus("Seg"+str(segment)))
    
    global kap_status, cache_status, moon_status, crc_status
    resource = 0
    if segment == 1: resource = 0
    elif segment == 2: resource = 80
    elif segment == 3: resource = 160
    elif segment == 4: resource = 240
    print( "Dumping of Burst Control registers:")
    pvsot_ptr_value = reg.read(SEG1.PD3.PVSOT_PTR)
    print( "    PVSOT_PTR       : 0x%08x (%d)" % (pvsot_ptr_value & SEG1.PD3.PVSOT_PTR_ADR, pvsot_ptr_value))
    pvsot_len_value = reg.read(SEG1.PD3.PVSOT_LEN)
    print( "    PVSOT_LEN       : 0x%08x (Enable: %d, Length: %d)" % (pvsot_len_value & 0xFFFFFFFF, (pvsot_len_value & SEG1.PD3.PVSOT_LEN_EN) != 0, pvsot_len_value & SEG1.PD3.PVSOT_LEN_LGTH))
    kapvec_len_value = reg.read(SEG1.PD3.KAPVEC_LEN)
    print( "    KAPVEC_LEN      : 0x%08x (Enable: %d, Length: %d)" % (kapvec_len_value & 0xFFFFFFFF, (kapvec_len_value & SEG1.PD3.KAPVEC_LEN_EN) != 0, kapvec_len_value & SEG1.PD3.KAPVEC_LEN_LGTH))
    if kapvec_len_value & SEG1.PD3.KAPVEC_LEN_EN or kap_status == 1:
        kap_status = 1
        kapvec_ptr_value = reg.read(SEG1.PD3.KAPVEC_PTR)
        print( "    KAPVEC_PTR      : 0x%08x (%d)" % (kapvec_ptr_value & SEG1.PD3.KAPVEC_PTR_ADR, kapvec_ptr_value))
    seq_jsri_value = reg.read(SEG1.PD3.SEQ_JSRI)
    print( "    SEQ_JSRI        : 0x%08x (Addr=%d (0x%08x))" % (seq_jsri_value, seq_jsri_value & 0xFFFFFFFF, seq_jsri_value & 0xFFFFFFFF))
    print()

    vgen_csr_value = reg.read(SEG1.PD3.VGEN_CSR)
    print( "    VGEN_CSR        : 0x%08x (%s)" % (vgen_csr_value & 0xFFFFFFFF, decode_VGEN_CSR(reg, vgen_csr_value)))
    vgen_stat_value = reg.read(SEG1.PD3.VGEN_STAT)
    print( "    VGEN_STAT       : 0x%08x (%s)" % (vgen_stat_value & 0xFFFFFFFF, decode_VGEN_STAT(vgen_stat_value)))
    seq_stat_flg_value = reg.read(SEG1.PD3.SEQ_STAT_FLG)
    print( "    SEQ_STAT_FLG    : 0x%08x (%s)" % (seq_stat_flg_value & 0xFFFFFFFF, decode_SEQ_STAT_FLG(seq_stat_flg_value)))
    status_value = reg.read(SEG1.PD3.STATUS)
    print( "    STATUS          : 0x%08x (%s)" % (status_value & 0xFFFFFFFF, decode_STATUS(status_value)))
    pvp_iptr_value = reg.read(SEG1.PD3.PVP_IPTR)
    print( "    PVP_IPTR        : 0x%08x (%d)" % (pvp_iptr_value & 0xFFFFFFFF, pvp_iptr_value))
    pvp_iseg_value = reg.read(SEG1.PD3.PVP_ISEG)
    print( "    PVP_ISEG        : 0x%08x (%d)" % (pvp_iseg_value & 0xFFFFFFFF, pvp_iseg_value))
    if kap_status == 1:
        kap_iptr_value = reg.read(SEG1.PD3.KAP_IPTR)
        print( "    KAP_IPTR        : 0x%08x (%d)" % (kap_iptr_value & 0xFFFFFFFF, kap_iptr_value))
    print()
    
    fcc_csr_value = reg.read(SEG1.PD3.FCC_CSR)
    print( "    FCC_CSR         : 0x%08x (%s)" % (fcc_csr_value & 0xFFFFFFFF, decode_FCC_CSR(fcc_csr_value)))
    fcc_soc_value = reg.read(SEG1.PD3.FCC_SOC)
    print( "    FCC_SOC         : 0x%08x (%d)" % (fcc_soc_value & SEG1.PD3.FCC_SOC_CNT, fcc_soc_value))
    fcc_ifc_value = reg.read(SEG1.PD3.FCC_IFC)
    print( "    FCC_IFC         : 0x%08x (%d)" % (fcc_ifc_value & SEG1.PD3.FCC_IFC_CNT, fcc_ifc_value))
    fcc_trc_value = reg.read(SEG1.PD3.FCC_TRC)
    print( "    FCC_TRC         : 0x%08x (%d)" % (fcc_trc_value & SEG1.PD3.FCC_TRC_CNT, fcc_trc_value))
    fcc_tstca_value = reg.read(SEG1.PD3.FCC_TSTCA)
    print( "    FCC_TSTCA       : 0x%08x (%d)" % (fcc_tstca_value & SEG1.PD3.FCC_TSTCA_CNT, fcc_tstca_value))
    fcc_tstcb_value = reg.read(SEG1.PD3.FCC_TSTCB)
    print( "    FCC_TSTCB       : 0x%08x (%d) (FCC_TSTCA - FCC_TSTCB = %d)" % (fcc_tstcb_value & SEG1.PD3.FCC_TSTCB_CNT, fcc_tstcb_value, fcc_tstca_value - fcc_tstcb_value))
    print()

    if fails == 1:
        print( "Dumping of Fail Counter registers:")
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource + 0)+"]"))
        pfc_fail_00_31 = reg.read(SEG1.PD3.PFC_FAIL) & 0xFFFFFFFF
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource + 32)+"]"))
        pfc_fail_32_63 = reg.read(SEG1.PD3.PFC_FAIL) & 0xFFFFFFFF
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource + 64)+"]"))
        pfc_fail_64_79 = reg.read(SEG1.PD3.PFC_FAIL) & 0xFFFFFFFF
        print( "    PFC_FAIL[32, 0] : 0x%08x 0x%08x 0x%08x" % (pfc_fail_64_79, pfc_fail_32_63, pfc_fail_00_31))
        print( "    PFC_FAIL_CNTA   : %12s %12s %12s %12s %12s %12s %12s %12s" % ("     +0     ", "     +1     ", "     +2     ", "     +3     ", "     +4     ", "     +5     ", "     +6     ", "     +7     "))
        print( "                      %12s %12s %12s %12s %12s %12s %12s %12s" % ("------------", "------------", "------------", "------------", "------------", "------------", "------------"," ------------"))
        for ii in range(10):
            print( "                 %3d:" % (resource + (ii*8)),)
            for jj in range(8):
                reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource + ii*8 + jj)+"]"))
                pfc_fail_cnta_value = reg.read(SEG1.PD3.PFC_FAIL_CNTA)
                print( "(%10d)" % pfc_fail_cnta_value,)
            print()
        print()
        # Restore the resource setting
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource + 0)+"]"))

    # Display additional moon setup registers
    if moon_status == 1:
        moon_ref50_cnt = reg.read(SEG1.PD3.MOON_REF50_CNT)
        print( "    MOON_REF50_CNT     : 0x%08x (%s)" % (moon_ref50_cnt & 0xFFFFFFFF, decode_MOON_REF50_CNT(moon_ref50_cnt)))
        pat_start_pm = reg.read(SEG1.PD3.PAT_START_PM)
        print( "    PAT_START_PM       : 0x%08x (%s)" % (pat_start_pm & 0xFFFFFFFF, decode_PAT_START_PM(pat_start_pm)))
        pat_start_moon_cnt = reg.read(SEG1.PD3.PAT_START_MOON_CNT)
        print( "    PAT_START_MOON_CNT : 0x%08x (%s)" % (pat_start_moon_cnt & 0xFFFFFFFF, decode_PAT_START_MOON_CNT(pat_start_moon_cnt)))
        pat_start_csr = reg.read(SEG1.PD3.PAT_START_CSR)
        print( "    PAT_START_CSR      : 0x%08x (%s)" % (pat_start_csr & 0xFFFFFFFF, decode_PAT_START_CSR(pat_start_csr)))
        pat_start_inst_t0 = reg.read(SEG1.PD3.PAT_START_INST_T0)
        print( "    PAT_START_INST_T0  : 0x%08x (%s)" % (pat_start_inst_t0 & 0xFFFFFFFF, decode_PAT_START_INST_T0(pat_start_inst_t0)))
        msync_dly = reg.read(SEG1.PD3.MSYNC_DLY)
        print( "    MSYNC_DLY          : 0x%08x (%s)" % (msync_dly & 0xFFFFFFFF, decode_MSYNC_DLY(msync_dly)))
        pat_start_clk_cnt = reg.read(SEG1.PD3.PAT_START_CLK_CNT)
        print( "    PAT_START_CLK_CNT  : 0x%08x (%s)" % (pat_start_clk_cnt & 0xFFFFFFFF, decode_PAT_START_CLK_CNT(pat_start_clk_cnt)))
        resume_csr = reg.read(SEG1.PD3.RESUME_CSR)
        print( "    RESUME_CSR         : 0x%08x (%s)" % (resume_csr & 0xFFFFFFFF, decode_RESUME_CSR(resume_csr)))
        res_latency_cnt = reg.read(SEG1.PD3.RES_LATENCY_CNT)
        print( "    RES_LATENCY_CNT    : 0x%08x (%s)" % (res_latency_cnt & 0xFFFFFFFF, decode_RES_LATENCY_CNT(res_latency_cnt)))
        res_latency_meas = reg.read(SEG1.PD3.RES_LATENCY_MEAS)
        print( "    RES_LATENCY_MEAS   : 0x%08x (%s)" % (res_latency_meas & 0xFFFFFFFF, decode_RES_LATENCY_MEAS(res_latency_meas)))
        print()

    # Display additional CRC registers
    if crc_status == 1:
        vmc_dbg_iptr_crc = reg.read(SEG1.PD3.VMC_DBG_IPTR_CRC)
        print( "    VMC_DBG_IPTR_CRC   : 0x%08x (%d)" % (vmc_dbg_iptr_crc & 0xFFFFFFFF, vmc_dbg_iptr_crc & 0xFFFFFFFF))
        reg.write(SEG1.PD3.VMC_DBG_VD_CRC_P, 0)
        vmc_dbg_vd_crc_buffer = reg.dmaRead(SEG1.PD3.VMC_DBG_VD_CRC, 8)
        print( "    VDA0               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[0] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[0] & 0xFFFFFFFF))
        print( "    VDA1               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[1] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[1] & 0xFFFFFFFF))
        print( "    VDB0               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[2] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[2] & 0xFFFFFFFF))
        print( "    VDB1               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[3] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[3] & 0xFFFFFFFF))
        print( "    VDC0               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[4] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[4] & 0xFFFFFFFF))
        print( "    VDC1               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[5] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[5] & 0xFFFFFFFF))
        print( "    TSA0               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[6] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[6] & 0xFFFFFFFF))
        print( "    TAA1               : 0x%08x (%d)" % (vmc_dbg_vd_crc_buffer[7] & 0xFFFFFFFF, vmc_dbg_vd_crc_buffer[7] & 0xFFFFFFFF))

#--------------------------------------------------------------------------------------

def decode_HIST_CSR(hist_csr_value):
    buffer = ""
    buffer += "Log: "
    if hist_csr_value & SEG1.PD3.HIST_CSR_ALL:
        buffer += "ALL"
    else:
        buffer += "FAIL"
    buffer += ", Wrap: "
    if hist_csr_value & SEG1.PD3.HIST_CSR_WRAP:
        buffer += "ON"
    else:
        buffer += "OFF"
    buffer += ", Arm: "
    if hist_csr_value & SEG1.PD3.HIST_CSR_ARM == 0x00:
        buffer += "IMMEDIATE"
    elif hist_csr_value & SEG1.PD3.HIST_CSR_ARM == 0x10:
        buffer += "CountA"
    elif hist_csr_value & SEG1.PD3.HIST_CSR_ARM == 0x20:
        buffer += "CountB"
    else:
        buffer += "Invalid"
    buffer += ", Trig: "
    if hist_csr_value & SEG1.PD3.HIST_CSR_TRIG == 0x000:
        buffer += "OFF"
    elif hist_csr_value & SEG1.PD3.HIST_CSR_TRIG == 0x080:
        buffer += "ON FAIL"
    else:
        buffer += "Invalid"
    buffer += ", KAP: "
    if hist_csr_value & SEG1.PD3.HIST_CSR_KAP:
        buffer += "ON"
    else:
        buffer += "OFF"
    buffer += ", MAX_FAIL: "
    if hist_csr_value & SEG1.PD3.HIST_CSR_MAX_FAIL:
        buffer += "ON"
    else:
        buffer += "OFF"
    return buffer

#--------------------------------------------------------------------------------------

def compilePatternData(i, hist_patdat_buffer):
    rec_index = i * 8
    patdata_0_A_31_00 = hist_patdat_buffer[rec_index + 0]
    patdata_1_A_63_32 = hist_patdat_buffer[rec_index + 1]
    patdata_2_A_79_64 = hist_patdat_buffer[rec_index + 2]
    patdata_0_B_31_00 = hist_patdat_buffer[rec_index + 3]
    patdata_1_B_63_32 = hist_patdat_buffer[rec_index + 4]
    patdata_2_B_79_64 = hist_patdat_buffer[rec_index + 5]
    patdata = ""
    for chan in range(32):
        if (chan % 8) == 0:
            patdata += " "
        res_chan_data = ((patdata_0_A_31_00 & (0x1 << chan)) != 0) | (((patdata_0_B_31_00 & (0x1 << chan)) != 0) << 1)
        patdata += str(res_chan_data)
    for chan in range(32):
        if (chan % 8) == 0:
            patdata += " "
        res_chan_data = ((patdata_1_A_63_32 & (0x1 << chan)) != 0) | (((patdata_1_B_63_32 & (0x1 << chan)) != 0) << 1)
        patdata += str(res_chan_data)
    for chan in range(16):
        if (chan % 8) == 0:
            patdata += " "
        res_chan_data = ((patdata_2_A_79_64 & (0x1 << chan)) != 0) | (((patdata_2_B_79_64 & (0x1 << chan)) != 0) << 1)
        patdata += str(res_chan_data)
    return patdata

#--------------------------------------------------------------------------------------

def compileFailData(i, hist_faildat_buffer):
    rec_index = i * 4
    faildata_0_31_00 = hist_faildat_buffer[rec_index + 0]
    faildata_1_63_32 = hist_faildat_buffer[rec_index + 1]
    faildata_2_79_64 = hist_faildat_buffer[rec_index + 2]
    faildata = ""
    for chan in range(32):
        if (chan % 8) == 0:
            faildata += " "
        res_chan_data = faildata_0_31_00 & (0x1 << chan)
        if res_chan_data == 0:
            faildata += " "
        else:
            faildata += "F"
    for chan in range(32):
        if (chan % 8) == 0:
            faildata += " "
        res_chan_data = faildata_1_63_32 & (0x1 << chan)
        if res_chan_data == 0:
            faildata += " "
        else:
            faildata += "F"
    for chan in range(16):
        if (chan % 8) == 0:
            faildata += " "
        res_chan_data = faildata_2_79_64 & (0x1 << chan)
        if res_chan_data == 0:
            faildata += " "
        else:
            faildata += "F"
    return faildata

#--------------------------------------------------------------------------------------

def compileCmpHiData(i, hist_chi_clo_buffer):
    rec_index = i * 8
    hidata_0_31_00 = hist_chi_clo_buffer[rec_index + 0]
    hidata_1_63_32 = hist_chi_clo_buffer[rec_index + 1]
    hidata_2_79_64 = hist_chi_clo_buffer[rec_index + 2]
    hidata = ""
    for chan in range(32):
        if (chan % 8) == 0:
            hidata += " "
        res_chan_data = hidata_0_31_00 & (0x1 << chan)
        if res_chan_data == 0:
            hidata += " "
        else:
            hidata += "H"
    for chan in range(32):
        if (chan % 8) == 0:
            hidata += " "
        res_chan_data = hidata_1_63_32 & (0x1 << chan)
        if res_chan_data == 0:
            hidata += " "
        else:
            hidata += "H"
    for chan in range(16):
        if (chan % 8) == 0:
            hidata += " "
        res_chan_data = hidata_2_79_64 & (0x1 << chan)
        if res_chan_data == 0:
            hidata += " "
        else:
            hidata += "H"
    return hidata

    
#--------------------------------------------------------------------------------------

def compileCmpLoData(i, hist_chi_clo_buffer):
    rec_index = i * 8
    lodata_0_31_00 = hist_chi_clo_buffer[rec_index + 3]
    lodata_1_63_32 = hist_chi_clo_buffer[rec_index + 4]
    lodata_2_79_64 = hist_chi_clo_buffer[rec_index + 5]
    lodata = ""
    for chan in range(32):
        if (chan % 8) == 0:
            lodata += " "
        res_chan_data = lodata_0_31_00 & (0x1 << chan)
        if res_chan_data == 0:
            lodata += " "
        else:
            lodata += "L"
    for chan in range(32):
        if (chan % 8) == 0:
            lodata += " "
        res_chan_data = lodata_1_63_32 & (0x1 << chan)
        if res_chan_data == 0:
            lodata += " "
        else:
            lodata += "L"
    for chan in range(16):
        if (chan % 8) == 0:
            lodata += " "
        res_chan_data = lodata_2_79_64 & (0x1 << chan)
        if res_chan_data == 0:
            lodata += " "
        else:
            lodata += "L"
    return lodata

#--------------------------------------------------------------------------------------

def dumpHistoryRam(hist_start, hist_num):
    
    reg = TesterBus.Register()
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    reg.setRegisterBus(rsrc.getInstrument().getRegisterBus("Seg"+str(segment)))
    
    global debug
    print( "Dumping of History Log:")
    hist_csr_value = reg.read(SEG1.PD3.HIST_CSR)
    hist_csr_instruction = decode_HIST_CSR(hist_csr_value)
    print( "    HIST_CSR        : 0x%08x (%s)" % (hist_csr_value & 0xFFFFFFFF, hist_csr_instruction))
    if "CountA" in hist_csr_instruction or "CountB" in hist_csr_instruction:
        hist_arm_ctr_value = reg.read(SEG1.PD3.HIST_ARM_CTR)
        print( "    HIST_ARM_CTR    : 0x%08x (%d)" % (hist_arm_ctr_value & 0xFFFFFFFF, hist_arm_ctr_value))
    hist_wadr_value = reg.read(SEG1.PD3.HIST_WADR)
    history_wrapped = ((hist_wadr_value & SEG1.PD3.HIST_WADR_WRAP) != 0)
    history_written = ((hist_wadr_value & (SEG1.PD3.HIST_WADR_WRAP << 1)) != 0)
    hist_last_adr = hist_wadr_value & SEG1.PD3.HIST_WADR_ADR
    print( "    HIST_WADR       : 0x%08x (Written = %d, Wrapped = %d, Adr = %d)" % (hist_wadr_value & 0xFFFFFFFF, history_written, history_wrapped, hist_last_adr))
    start_log_location = hist_start
    num_hist_log_entries = hist_num
    if history_wrapped == 1:
        if start_log_location == -1:
            start_log_location = (hist_last_adr + 1) & 0x3FF
        if num_hist_log_entries == -1:
            num_hist_log_entries = 1024
    else:
        if start_log_location == -1:
            start_log_location = 0
        if num_hist_log_entries == -1:
            num_hist_log_entries = 0
            if history_written == 1:
                num_hist_log_entries = hist_last_adr + 1
    if hist_num == -1:
        # limit the num_hist_log_entries by TSTCA
        fcc_tstca_value = reg.read(SEG1.PD3.FCC_TSTCA)
        if fcc_tstca_value < num_hist_log_entries:
            num_hist_log_entries = fcc_tstca_value
    if debug == 1:
        print( "    start_log_location = %d, num_hist_log_entries = %d, " % (start_log_location, num_hist_log_entries))

    # Read in the pattern data information
    reg.write(SEG1.PD3.HIST_PATDAT_P, start_log_location * 8)
    hist_patdat_buffer = reg.dmaRead(SEG1.PD3.HIST_PATDAT, num_hist_log_entries * 8)
    # Read in the fail data information
    reg.write(SEG1.PD3.HIST_FAILDAT_P, start_log_location * 4)
    hist_faildat_buffer = reg.dmaRead(SEG1.PD3.HIST_FAILDAT, num_hist_log_entries * 4)
    # Read in the compare hi, low data information
    reg.write(SEG1.PD3.HIST_CHI_CLO_P, start_log_location * 8)
    hist_chi_clo_buffer = reg.dmaRead(SEG1.PD3.HIST_CHI_CLO, num_hist_log_entries * 8)
    # Read in the parallel vector address information
    reg.write(SEG1.PD3.HIST_PVPGADR_P, start_log_location * 1)
    hist_pvpgadr_buffer = reg.dmaRead(SEG1.PD3.HIST_PVPGADR, num_hist_log_entries * 1)
    # Read in the test count information
    reg.write(SEG1.PD3.HIST_TSTC_P, start_log_location * 1)
    hist_tstc_buffer = reg.dmaRead(SEG1.PD3.HIST_TSTC, num_hist_log_entries * 1)
    # Read in the hist fails information
    reg.write(SEG1.PD3.HIST_FAILS_P, start_log_location * 1)
    hist_fails_buffer = reg.dmaRead(SEG1.PD3.HIST_FAILS, num_hist_log_entries * 1)


    resource = 0
    if segment == 1: resource = 0
    elif segment == 2: resource = 80
    elif segment == 3: resource = 160
    elif segment == 4: resource = 240
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))

    # Now display the log information
    if fail_status:
        print()
        print( "%6s  %21s  %6s  %s %24s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------------------------", "--------------------"))
        print( "%6s  %21s  %6s  %s %24s" % (   "Log",                      "",  "Cycle", "           111111 11112222 22222233 33333333 44444444 44555555 55556666 66666677 77777777", " FAIL FLAG STATE    "))
        print( "%6s  %21s  %6s  %s %24s" % (  "Addr",         "PVPG Address ",  "Count", "01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123 45678901 23456789", " (CNT_EN, IGF, GLB) "))
        print( "%6s  %21s  %6s  %s %24s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------------------------", "  ------ ----- -----"))
            
    else:
        print()
        print( "%6s  %21s  %6s  %s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------"))
        print( "%6s  %21s  %6s  %s" % (   "Log",                      "",  "Cycle", "           111111 11112222 22222233 33333333 44444444 44555555 55556666 66666677 77777777"))
        print( "%6s  %21s  %6s  %s" % (  "Addr",         "PVPG Address ",  "Count", "01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123 45678901 23456789"))
        print( "%6s  %21s  %6s  %s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------"))
    previous_address = -1
    if num_hist_log_entries > 0:
        previous_address = hist_pvpgadr_buffer[0] & SEG1.PD3.HIST_PVPGADR_PVPGADR
    else:
        print( "%6s  %21s  %6s  %s" % ("", "", "", "History RAM is empty!!!"))
    for i in range(num_hist_log_entries):
        pvpgaddr_data = hist_pvpgadr_buffer[i] & SEG1.PD3.HIST_PVPGADR_PVPGADR
        tstc_data = hist_tstc_buffer[i]
        pattern_data = compilePatternData(i, hist_patdat_buffer)
        addr_helper = " "
        if i > 0:
            if previous_address == pvpgaddr_data:
                addr_helper = "|"
            elif previous_address != (pvpgaddr_data - 1):
                addr_helper = "*"
        previous_address = pvpgaddr_data
        if fail_status:
            fail_flags = ""
            fail_flags += "{0:8}".format((hist_fails_buffer[i] >> 2) & (0x3))
            fail_flags += "{0:8}".format((hist_fails_buffer[i] >> 1) & (0x1))
            fail_flags += "{0:8}".format((hist_fails_buffer[i] >> 0) & (0x1))
            if fail_status:
               print( "%6s  %7d (0x%08x)%s  %6d %s %24s" % ((start_log_location + i) & 0x3FF, pvpgaddr_data, pvpgaddr_data, addr_helper, tstc_data, pattern_data, fail_flags))
        else:
            print( "%6s  %7d (0x%08x)%s  %6d %s" % ((start_log_location + i) & 0x3FF, pvpgaddr_data, pvpgaddr_data, addr_helper, tstc_data, pattern_data))
        if fails == 1:
            fail_data = compileFailData(i, hist_faildat_buffer)
            print( "%37s %s" % ("FAIL:", fail_data))
            chi_data = compileCmpHiData(i, hist_chi_clo_buffer)
            print( "%37s %s" % ("CHI:", chi_data))
            clo_data = compileCmpLoData(i, hist_chi_clo_buffer)
            print( "%37s %s" % ("CLO:", clo_data))
    if fail_status:
        print( "%6s  %21s  %6s  %s %48s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------", "------------------------------------------------"))
    else:
        print( "%6s  %21s  %6s  %s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------"))
    print()


#--------------------------------------------------------------------------------------
#
################################################
# MAIN:
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    if processMyArgs(): # help information
        print( usage)
        sys.exit()
    
    import CAP
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    #phex = TesterBus.CAP.phex
    simMode = TesterBus.isSimMode()
    
    if debug == 1:
        # See who we are connected to.
        print( TesterBus.tbus.getS("CAP.RootNavigator.Display"))
        print()
    
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    instr = rsrc.getInstrument()
    if debug == 1:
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
    
    # ---------------------------------------------------------------------------
    
    print
    print("Command: DumpBurstInfo -slot=%d -seg=%d -start=%d -num=%d -status=%d -hist_log=%d -hist_start=%d -hist_num=%d -fail_status=%d -kap_status=%d -cache_status=%d -moon_status=%d -crc_status=%d" % (slot, segment, start_loc, num_loc, status, hist_log, hist_start, hist_num, fail_status, kap_status, cache_status, moon_status, crc_status))
    print
    
    if start_loc == -1:
        dumpLastBurstPVSOT(num_loc)
    else:
        dumpPVSOT(start_loc, num_loc)
        sys.exit()
    
    if start_loc == -1 or status == 1:
        dumpBurstStatus()
    
    if hist_log == 1:
        dumpHistoryRam(hist_start, hist_num)
    
    sys.exit()
    
    # ---------------------------------------------------------------------------
    
#--------------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
    


