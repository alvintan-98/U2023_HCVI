#!/usr/bin/python3
import pprint
from   functools import partial

from libs.generic.decorators import  memoized
from libs.generic.utils import *
from libs.generic.pins import *
from libs.generic.params import Params
from libs.generic.registry import registry

from libs.gx.common.regfile import RegFile
from libs.gx.common.mem import *


################################################################################
#

class rdict(dict):
    """recursive dictionary"""
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value

    def dump(self):
        pprint.pprint(self)
################################################################################
#
clamp = lambda n, minn, maxn: max(min(maxn, n), minn)

################################################################################
################################################################################
#  History RAM
def __decode_HIST_CSR(hist_csr_value):
    buffer = ""
    buffer += "Log: "
    if hist_csr_value & STG.HIST_CSR_ALL:
        buffer += "ALL"
    else:
        buffer += "FAIL"
    buffer += ", Wrap: "
    if hist_csr_value & STG.HIST_CSR_WRAP:
        buffer += "ON"
    else:
        buffer += "OFF"
    buffer += ", Arm: "
    if hist_csr_value & STG.HIST_CSR_ARM == 0x00:
        buffer += "IMMEDIATE"
    elif hist_csr_value & STG.HIST_CSR_ARM == 0x10:
        buffer += "CountA"
    elif hist_csr_value & STG.HIST_CSR_ARM == 0x20:
        buffer += "CountB"
    else:
        buffer += "Invalid"
    buffer += ", Trig: "
    if hist_csr_value & STG.HIST_CSR_TRIG == 0x000:
        buffer += "OFF"
    elif hist_csr_value & STG.HIST_CSR_TRIG == 0x080:
        buffer += "ON FAIL"
    else:
        buffer += "Invalid"
    return buffer

#--------------------------------------------------------------------------------------

def __compilePatternData(i, hist_patdat_buffer):
    rec_index = i * 8
    patdata_0_A_31_00 = hist_patdat_buffer[rec_index + 0]
    patdata_1_A_63_32 = hist_patdat_buffer[rec_index + 1]
    patdata_2_B_31_00 = hist_patdat_buffer[rec_index + 2]
    patdata_3_B_63_32 = hist_patdat_buffer[rec_index + 3]
    patdata_4_C_31_00 = hist_patdat_buffer[rec_index + 4]
    patdata_5_C_63_32 = hist_patdat_buffer[rec_index + 5]
    patdata = ""
    for chan in range(32):
        if (chan % 8) == 0:
            patdata += " "
        res_chan_data = ((patdata_0_A_31_00 & (0x1 << chan)) != 0) | (((patdata_2_B_31_00 & (0x1 << chan)) != 0) << 1) | (((patdata_4_C_31_00 & (0x1 << chan)) != 0) << 2)
        patdata += str(res_chan_data)
    for chan in range(32):
        if (chan % 8) == 0:
            patdata += " "
        res_chan_data = ((patdata_1_A_63_32 & (0x1 << chan)) != 0) | (((patdata_3_B_63_32 & (0x1 << chan)) != 0) << 1) | (((patdata_5_C_63_32 & (0x1 << chan)) != 0) << 2)
        patdata += str(res_chan_data)
    return patdata

#--------------------------------------------------------------------------------------

def __compileFailData(i, hist_faildat_buffer):
    rec_index = i * 2
    faildata_0_31_00 = hist_faildat_buffer[rec_index + 0]
    faildata_1_63_32 = hist_faildat_buffer[rec_index + 1]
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
    return faildata

#--------------------------------------------------------------------------------------
def __compileCmpData(i, hist_chi_clo_buffer):
    rec_index = i * 4
    hidata_0_31_00 = hist_chi_clo_buffer[rec_index + 0]
    hidata_1_63_32 = hist_chi_clo_buffer[rec_index + 1]
    lodata_0_31_00 = hist_chi_clo_buffer[rec_index + 2]
    lodata_1_63_32 = hist_chi_clo_buffer[rec_index + 3]

    data = ""

    for chan in range(32):
        if (chan % 8) == 0:
            data += " "

        res_chan_datahi = hidata_0_31_00 & (0x1 << chan)
        res_chan_datalo = lodata_0_31_00 & (0x1 << chan)

        if res_chan_datahi == 0 and res_chan_datalo == 0:
            data += "Z"
        if res_chan_datahi != 0 and res_chan_datalo == 0:
            data += "H"
        if res_chan_datahi == 0 and res_chan_datalo != 0:
            data += "L"
        if res_chan_datahi != 0 and res_chan_datalo != 0:
            data += "-"


    for chan in range(32):
        if (chan % 8) == 0:
            data += " "
        res_chan_datahi = hidata_1_63_32 & (0x1 << chan)
        res_chan_datalo = lodata_1_63_32 & (0x1 << chan)

        if res_chan_datahi == 0 and res_chan_datalo == 0:
            data += "Z"
        if res_chan_datahi != 0 and res_chan_datalo == 0:
            data += "H"
        if res_chan_datahi == 0 and res_chan_datalo != 0:
            data += "L"
        if res_chan_datahi != 0 and res_chan_datalo != 0:
            data += "-"

    return data


def __compileCmpHiData(i, hist_chi_clo_buffer):
    rec_index = i * 4
    hidata_0_31_00 = hist_chi_clo_buffer[rec_index + 0]
    hidata_1_63_32 = hist_chi_clo_buffer[rec_index + 1]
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
    return hidata

#--------------------------------------------------------------------------------------

def __compileCmpLoData(i, hist_chi_clo_buffer):
    rec_index = i * 4
    lodata_0_31_00 = hist_chi_clo_buffer[rec_index + 2]
    lodata_1_63_32 = hist_chi_clo_buffer[rec_index + 3]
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

    return lodata

#--------------------------------------------------------------------------------------

def __dumpHistoryRam(slot, seg, hist_start = 0, hist_num = 1024, show_faildata = False, show_chi_data = False, show_clo_data = False, show_cmp_data = False):

    reg = RegFile(slot = slot, seg = seg)

    print("Dumping of History Log:")
    hist_csr_value = reg.read(STG.HIST_CSR)
    hist_csr_instruction = __decode_HIST_CSR(hist_csr_value)
    print("    HIST_CSR        : 0x%08x (%s)" % (hist_csr_value & 0xFFFFFFFF, hist_csr_instruction))

    if "CountA" in hist_csr_instruction or "CountB" in hist_csr_instruction:
        hist_arm_ctr_value = reg.read(STG.HIST_ARM_CTR)
        print("    HIST_ARM_CTR    : 0x%08x (%d)" % (hist_arm_ctr_value & 0xFFFFFFFF, hist_arm_ctr_value))

    hist_wadr_value = reg.read(STG.HIST_WADR)
    history_wrapped = ((hist_wadr_value & STG.HIST_WADR_WRAP) != 0)
    history_written = ((hist_wadr_value & (STG.HIST_WADR_WRAP << 1)) != 0)
    hist_last_adr = hist_wadr_value & STG.HIST_WADR_ADR

    print("    HIST_WADR       : 0x%08x (Written = %d, Wrapped = %d, Adr = %d)" % (hist_wadr_value & 0xFFFFFFFF, history_written, history_wrapped, hist_last_adr))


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
        fcc_tstca_value = reg.read(STG.FCC_TSTCA)
        if fcc_tstca_value < num_hist_log_entries:
            num_hist_log_entries = fcc_tstca_value
#    if debug == 1:
    print("    start_log_location = %d, num_hist_log_entries = %d, " % (start_log_location, num_hist_log_entries))

    # Read in the pattern data information
    reg.write(STG.HIST_PATDAT_P, start_log_location * 8)
    hist_patdat_buffer = reg.dmaRead(STG.HIST_PATDAT, num_hist_log_entries * 8)
    # Read in the fail data information
    reg.write(STG.HIST_FAILDAT_P, start_log_location * 2)
    hist_faildat_buffer = reg.dmaRead(STG.HIST_FAILDAT, num_hist_log_entries * 2)
    # Read in the compare hi, low data information
    reg.write(STG.HIST_CHI_CLO_P, start_log_location * 4)
    hist_chi_clo_buffer = reg.dmaRead(STG.HIST_CHI_CLO, num_hist_log_entries * 4)
    # Read in the parallel vector address information
    reg.write(STG.HIST_PVPGADR_P, start_log_location * 1)
    hist_pvpgadr_buffer = reg.dmaRead(STG.HIST_PVPGADR, num_hist_log_entries * 1)
    # Read in the test count information
    reg.write(STG.HIST_TSTC_P, start_log_location * 1)
    hist_tstc_buffer = reg.dmaRead(STG.HIST_TSTC, num_hist_log_entries * 1)
    # Read in the DSPG/RSPG address information
    reg.write(STG.HIST_DSPG_RSPG_ADR_P, start_log_location)
    hist_dspg_buffer = reg.dmaRead(STG.HIST_DSPG_RSPG_ADR, num_hist_log_entries * 1)
    # Read in the DSPG count information
    reg.write(STG.HIST_DSPGCNT_P, start_log_location)
    hist_dspg_cnt_buffer = reg.dmaRead(STG.HIST_DSPGCNT, num_hist_log_entries * 1)

    # Now display the log information
    print()
    print("%6s  %21s  %6s  %s  %5s %5s %8s %8s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------", "-----", "-----", "--------", "--------"))
    print("%6s  %21s  %6s  %s  %5s %5s %8s %8s" % ("   Log", "                     ", " Cycle", "           111111 11112222 22222233 33333333 44444444 44555555 55556666", " RSPG", " DSPG", "    DSPG", "      DC"))
    print("%6s  %21s  %6s  %s  %5s %5s %8s %8s" % ("  Addr", "        PVPG Address ", " Count", "01234567 89012345 67890123 45678901 23456789 01234567 89012345 67890123", " ADDR", " ADDR", "     CNT", "        "))
    print("%6s  %21s  %6s  %s  %5s %5s %8s %8s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------", "-----", "-----", "--------", "--------"))

    previous_address = -1
    if num_hist_log_entries > 0:
        previous_address = hist_pvpgadr_buffer[0]
    else:
        print("%6s  %21s  %6s  %s" % ("", "", "", "History RAM is empty!!!"))
    for i in range(num_hist_log_entries):
        pvpgaddr_data = hist_pvpgadr_buffer[i] & STG.HIST_PVPGADR_PVPGADR
        capt_data = ["Off", "On"][(hist_pvpgadr_buffer[i] & STG.HIST_PVPGADR_DC_STATE) >> STG.HIST_PVPGADR_DC_STATE_OFFSET]
        tstc_data = hist_tstc_buffer[i]
        pattern_data = __compilePatternData(i, hist_patdat_buffer)
        addr_helper = " "

        if i > 0:
            if previous_address == pvpgaddr_data:
                addr_helper = "|"
            elif previous_address != (pvpgaddr_data - 1):
                addr_helper = "*"
        previous_address = pvpgaddr_data

        print("%6s  %7d (0x%08x)%s  %6d %s %5s %5s %8s %8s" % ((start_log_location + i) & 0x3FF, pvpgaddr_data, pvpgaddr_data, addr_helper, tstc_data, pattern_data, hist_dspg_buffer[i] & (0x3F), (hist_dspg_buffer[i] >> 7) & (0x3FF), hist_dspg_cnt_buffer[i] & (0x00FFFFFF), capt_data))


        if show_faildata:
            fail_data = __compileFailData(i, hist_faildat_buffer)
            print("%37s %s" % ("FAIL:", fail_data))

        if show_chi_data:
            chi_data = __compileCmpHiData(i, hist_chi_clo_buffer)
            print("%37s %s" % ("CHI:", chi_data))
        if show_clo_data:
            clo_data = __compileCmpLoData(i, hist_chi_clo_buffer)
            print("%37s %s" % ("CLO:", clo_data))

        if show_cmp_data:
            print("%37s %s" % ("CMP:", __compileCmpData(i, hist_chi_clo_buffer)))

        if show_faildata or show_chi_data or show_clo_data or show_cmp_data:
            print()


    print("%6s  %21s  %6s  %s  %5s %5s %8s %8s" % ("------", "---------------------", "------", "-----------------------------------------------------------------------", "-----", "-----", "--------", "--------"))
    print()


def Dump(params):
    defaults = Params()
    defaults.update('opts', [])
    defaults.update(params)

    hist_start = params('addr') or 0
    hist_num = params('num') or -1
    show_faildata = 'fails' in defaults("args") or False
    show_chi_data = 'chi' in defaults("args") or False
    show_clo_data = 'clo' in defaults("args") or False
    show_cmp_data = 'cmp' in defaults("args") or False

    pins = params.pins

    #-----------------------------------------------------------------------
    units = []
    for pin in pins:
        unit = (pin.slot, pin.seg)
        if unit not in units:
            units.append(unit)

    #-----------------------------------------------------------------------
    for slot, seg in units:
        __dumpHistoryRam(slot = slot, seg = seg, hist_start = hist_start, hist_num = hist_num, show_faildata = show_faildata, show_chi_data = show_chi_data, show_clo_data = show_clo_data, show_cmp_data = show_cmp_data)
    pass

################################################################################
#
def __init__():
    registry['dumpers']['hist'] = Dump, 'Displays history'
    registry['help']['dumpers']['hist'] = """
        Options:
            --format  = default,raw
            --addr    = Starting record
            --num     = Number of records
        
        Arguments:    
            clo       - Displays compare lo 
            chi       - Displays compare hi 
            fails     - Displays compare fails
            cmp       - Displays compare hi, compare lo
        """


__init__()
################################################################################
#
if __name__ == '__main__':
    main()
    pass

