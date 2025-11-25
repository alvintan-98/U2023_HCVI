#!/usr/bin/python3
"""
Collection of DSP Send, Dsp Capture, Register Send  dumpers and something else.

Run python
# python -i DumpDsp 

to get help print from python 
import DumpDsp
help(DumpDsp)
"""

import os, sys
from  random import *
import operator
import datetime

sys.path.append(os.getenv("LATEST_BUILD") + "/python")
sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")

import PHX_GX1
import CPIN_ONLY
import DumpDsp
# import DspDebug

from  PHX_GX1 import *
STG = PHX_GX1.SEG1.STG;
from InstrGeneric import TesterBus


################################################################################
# instruments= ["GX1", "GX1_SPEARLET", "GX1_SPEARLESS"]

# TB3 --------------------------------------------------------------------------
# instruments= ["GX1", "GX1_SPEARLET", "GX1_SPEARLESS"]
# slot = 9  #GX
# instruments= ["GX1_SPEARLET","GX1", "GX1_SPEARLESS"]
# slot = 17 #SPRALET#GX



# Proto1  ----------------------------------------------------------------------
# instruments= ["GX1_SPEARLET","GX1", "GX1_SPEARLESS"]
# slot = 19 #SPEARLET

# TestRig ----------------------------------------------------------------------
instruments = ["GX1", "GX1_SPEARLET", "GX1_SPEARLESS"]
slot = 17  # GX
#-------------------------------------------------------------------------------
seg = 1
unit = 0
debug = 0

################################################################################
# miscellaneous helper functions
def reverse_bits(x):
    "Reverses bit in 32 bit word "
    x = ((x & 0x55555555) << 1) | ((x & 0xAAAAAAAA) >> 1)
    x = ((x & 0x33333333) << 2) | ((x & 0xCCCCCCCC) >> 2)
    x = ((x & 0x0F0F0F0F) << 4) | ((x & 0xF0F0F0F0) >> 4)
    x = ((x & 0x00FF00FF) << 8) | ((x & 0xFF00FF00) >> 8)
    x = ((x & 0x0000FFFF) << 16) | ((x & 0xFFFF0000) >> 16)
    return x

# ///////////////////////////////////////////////////////////////////////////////
def __CEILM(a, m):
    return (((a) - 1) + (m) - ((a) - 1) % (m))

def __CEIL2N(a, m):
    return (((a) + (m) - 1) & (-(m)))

#-------------------------------------------------------------------------------
def __flatten(l):
    '''converts (sort of) tuples to list '''
    return [item for sublist in l  for item in sublist]

#-------------------------------------------------------------------------------
def __swa2(data):
    '''swap odd-even elements in array'''
    return __flatten(list(zip(data[1::2], data[::2])))
#-------------------------------------------------------------------------------
def __swa3(data):
    '''swap 0 with 2 elements in array'''
    return __flatten(list(zip(data[2::3], data[1::3], data[::3])))

#-------------------------------------------------------------------------------
def __swa4(data):
    '''swap 0 with 3, 1 wit 2 elements in array'''
    return __flatten(list(zip(data[3::4], data[2::4], data[1::4], data[::4])))

#-------------------------------------------------------------------------------
def __int32(x):
  '''converts 64 to 32'''
  if x > 0xFFFFFFFF:
    raise OverflowError
  if x > 0x7FFFFFFF:
    x = int(0x100000000 - x)
    if x < 2147483648:
      return -x
    else:
      return -2147483648
  return x


# converts 32 integer to a binary string with leading zeros --------------------
tobin = lambda x, count = 32: "".join([str((x >> y) & 1) for y in range(count - 1, -1, -1)])
toradix2 = lambda x, count = 32: "".join(["01"[(x >> y) & 1] for y in range(count - 1, -1, -1)])
toradix4 = lambda x, count = 32: "".join(["0123"[(x >> y) & 3] for y in range(count - 2, -1, -2)])
toradix16 = lambda x, count = 32: "".join(["0123456789ABCDEF"[(x >> y) & 0xF] for y in range(count - 4, -1, -4)])

def ltoa(x, radix):
    x &= 0xFFFFFFFF;
    s = ""
    while x:
        s += "0123456789ABCDEFGHIKLMNOPRSTUVWXYZ"[x % radix]
        x /= radix;
    return s[-1::-1]
#-------------------------------------------------------------------------------
def hex_dump(data, addr=0, width=8):
    """32 bit Hexadecimal dump"""
    while data:
        line = data[:width]
        data = data[width:]
        print(" %08X:" % addr, end=' ')
        print("%s" % " ".join(format(c & 0xFFFFFFFF, '#010X')[2:] for c in line))
        addr += width


#-------------------------------------------------------------------------------
def bin_dump(data, addr=0, width=8):
    """32 bit  Binary dump"""
    while data:
        line = data[:width]
        data = data[width:]
        print(" %08X:" % addr, end=' ')
        print("%s" % " ".join(tobin(c) for c in line))
        addr += width

#-------------------------------------------------------------------------------
def diff(arr1, arr2):
    """Prints diff between 2 arrays"""
    for i in range(len(arr1)):
        if (arr1[i] != arr2[i]):
            print("0x%08x" % i, ":", tobin(arr1[i]), tobin(arr2[i]), tobin(arr1[i] ^ arr2[i]))

################################################################################
def print_slots():
    """Print slots with \"GX1\", \"GX1_SPEARLET\", and  \"GX1_SPEALESS\" instruments """
    print("GX instruments")
    print()
    for instrument in instruments:
        try:
            print("%-16s" % instrument, ":", TesterBus.Resource(instrument).listSlots())
        except:
            print()
            pass
    print()

################################################################################
def tron():
    '''Enables trace. All register activity in the process will now be logged.'''
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot" + str(slot)))
    TesterBus.tbus.setB("TracingEnable", 1)

#-------------------------------------------------------------------------------
def troff():
    '''Disables trace. all register activity in the process won't now be logged.'''
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot" + str(slot)))
    TesterBus.tbus.setB("TracingEnable", 0)

################################################################################
#
def set_loopback(slot, loopback="off") :
    '''Enables/Disables loppback. Works on Spearlet only'''
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot" + str(slot)))

    print("Resource : %s" % ("Slot" + str(slot)))

    if loopback == 'on':  # # set the RING_EN bit
        reg.write(SEG1.PE.CMP_CFG, SEG1.PE.CMP_CFG_RING_EN_WE | SEG1.PE.CMP_CFG_RING_EN)
    elif loopback == 'off':  # # reset the RING_EN bit
        reg.write(SEG1.PE.CMP_CFG, SEG1.PE.CMP_CFG_RING_EN_WE)

    for resource in range(0, 64, 8):
        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(resource) + "]"))
        print("Resource : %s" % ("Slot" + str(slot) + "[" + str(resource) + "]"))
        cmp_cfg_value = reg.read(SEG1.PE.CMP_CFG)
        print("    CMP_CFG : 0x%08x" % (cmp_cfg_value & 0xFFFFFFFF))

#-------------------------------------------------------------------------------
def lon() :
    """Enables loopback. Works on Spearlet only"""
    set_loopback(slot=slot, loopback="on")

#-------------------------------------------------------------------------------
def loff() :
    """Disables loopback. Works on Spearlet only"""
    set_loopback(slot=slot, loopback="off")

#-------------------------------------------------------------------------------
def logall():
    """History Ram :Enables Log of All Cycles. Set slot and seg  globals manually"""
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.HIST_CSR, 3)

#-------------------------------------------------------------------------------
def logfail():
    """History Ram :Enables Log of Fail Cycles. Set slot and seg  globals manually"""
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.HIST_CSR, 2)
#-------------------------------------------------------------------------------
def h():
    """Dumps History RAM"""

    cmd = "DumpBurstInfo.py -slot=" + str(slot) + " " + "-seg=" + str(seg) + " " + "-hist_log -rsp_status=1 -dsp_status=1"
    print(cmd)

    pipe = os.popen(cmd)
    output = pipe.readlines()
    pipe.close()

    for line in output:
        print(line.rstrip())

#-------------------------------------------------------------------------------
def ea(folder= -1):
    """Executes Burst,  logs all cycles, and prints BurstInfo. Set slot and seg  globals manually"""
    logall()
    cmd = "BurstDebug.py -slots=" + str(slot) + " -prime -event=1" + " -folder=" + str(folder)
    print(cmd)

    pipe = os.popen(cmd)
    output = pipe.readlines()
    pipe.close()

    for line in output:
        print(line.rstrip())

    h()

#-------------------------------------------------------------------------------
def ef(folder= -1):
    """Executes Burst, logs fail cycles, and prints BurstInfo. Set slot and seg  globals manually"""
    logfail()

    pipe = os.popen("BurstDebug.py -slots=" + str(slot) + " -prime -event=1" + " -folder=" + str(folder))
    output = pipe.readlines()
    pipe.close()

    for line in output:
        print(line.rstrip())

    h()

################################################################################
def rs(regno):
    "Reads and prints register value"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    print(hex(reg.read(regno) & 0xFFFFFFFF))

#-------------------------------------------------------------------------------
def rm(regno, num):
    "DMA read, returns array"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    data = reg.dmaRead(regno, num)
    hex_dump(data)
    return data

#-------------------------------------------------------------------------------
def ws(regno, val):
    "Writes and  prints back register value"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(regno, val)
    print(hex(reg.read(regno) & 0xFFFFFFFF))

#-------------------------------------------------------------------------------
def wm(regno, data):
    "DMA write"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.dmaWrite(regno, data)

################################################################################
def fpga_info():
    "WIP"
    for instrument in instruments:
        try:
            slots = TesterBus.Resource(instrument).listSlots();
            for slot in slots:
                reg = TesterBus.Register()
                reg.setRegisterBus(TesterBus.Resource(slot).getInstrument().getRegisterBus("Seg0"))
                fpga_rev = reg.read(PHX_GX1.SEG0.CPIN.FPGA_REV)
                print("%8s : %s FPGA_REV: 0x%x" % (slot, instrument, fpga_rev))

        except:
            pass


def get_slots(instruments):
    '''Returns slot with given instruments'''
    slots = []
    for instrument in instruments:
        try:
            instrument_res = TesterBus.Resource(instrument)
            slots += instrument_res.listSlots()
        except:
            pass
    return slots

################################################################################
# SO-DIMM memory
def __sodimm_read(slot=slot, seg=seg, addr=0, num=256):
    """ Reads data from SO-DIMM (pattern) memory"""
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.VMEM_DAT_P, addr)
    data = reg.dmaRead(STG.VMEM_DAT, num)
    return data

#------------------------------------------------------------------------------
def __sodimm_write(slot, seg, val=[], addr=0):
    """ Writes Data into SO-DIMM (pattern) memory"""
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.VMEM_DAT_P, addr)
    reg.dmaWrite(STG.VMEM_DAT, val)
    reg.write(STG.VLC_CSR, STG.VLC_CSR_FLUSH)

def sodimm_write(data=[], addr=0):
    __sodimm_write(slot=slot, seg=seg, val=data, addr=addr)


def sodimm_set(segs=list(range(1, 3)), val=0xFFFFFFFF, addr=0, num=4096):
    """ Fills SO-DIMM (pattern) memory with value 'val'"""
    for seg in segs:
        __sodimm_write(slot=slot, seg=seg, val=[val] * num, addr=0)

def sodimm_clear(segs=list(range(1, 3)), addr=0, num=4096):
    """ Fills SO-DIMM (pattern) memory with 0"""
    for seg in segs:
        __sodimm_write(slot=slot, seg=seg, val=[0] * num, addr=0)

#-------------------------------------------------------------------------------
def __sodimm_dump(slot, seg, addr=0, num=256):
    """ Raw Dump SO-DIMM (pattern) memory"""
    data = __sodimm_read(slot=slot, seg=seg, addr=addr, num=num)
    hex_dump(data, addr=addr, width=8)


def sodimm_dump(addr=0, num=256):
    """ Raw Dump SO-DIMM (pattern) memory"""
    __sodimm_dump(slot=slot, seg=seg, addr=addr, num=num)



################################################################################
#  Sync
################################################################################
def sync_regs_dump(slots=[{'slot':1, 'segs':[1, 2, 3]}]):
    """
+-----------+-----+-------+-----------------------------------------------+
| BIT FIELD | R/W | RESET |           DESCRIPTION                         |
+-----------+-----+-------+-----------------------------------------------+    
| [14]      |  WE |  -    |  EN_WE: write enable for [13:10]              |
+-----------+-----+-------+-----------------------------------------------+
| [13]      |  RW |  0    |  EN:  Enable event.                           |
+-----------+-----+-------+-----------------------------------------------+
| [12:10]   |  RW |  0    |  EV:  Event number to drive                   |
+-----------+-----+-------+-----------------------------------------------+
| [9]       |  WE |  -    |  CMP_WE: write enable for [8:0]               |
+-----------+-----+-------+-----------------------------------------------+
| [8]       |  RW |  0    |  CMP:  Comparator to select.                  |
|           |     |       |    0: Comparator Low Vol                      |
|           |     |       |    1: Comparator High Voh                     |
+-----------+-----+-------+-----------------------------------------------+
| [7]       |  RW |  0    |  POL:  Polarity                              |
|           |     |       |    0: Dut  falling edge generates event pulse |
|           |     |       |    1: Dut rising edge generates event pulse   |
+-----------+-----+-------+-----------------------------------------------+
| [5:0]     |  RW |  0    |  CH:  Channel to select as trigger source.    |
+-----------+-----+-------+-----------------------------------------------+    

"""
    reg = TesterBus.Register()

    print("Pin Triggers (TG_COMP_TRIG):")
    print("%8s%4s%8s%8s%12s%10s%9s%10s" % ("Slot", "Seg", "Enable", "Event", "Comparator", "Polarity", "Channel", "     Raw"))
    print("%8s%4s%8s%8s%12s%10s%9s%10s" % ("----", "---", "------", "-----", "----------", "--------", "-------", "--------"))

    for item in slots:
        slot = item['slot']
        segs = item['segs']

        for seg in segs:
            reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
            TG_COMP_TRIG = reg.read(STG.TG_COMP_TRIG)
        #    TG_COMP_TRIG = (1 << 13) | (3 << 10) | (1 << 8) | (1 << 7) | 33
            print("%8s%4d%8s%8d%12s%10s%9d  %08X" % (slot, seg, ['N', 'Y'][(TG_COMP_TRIG >> 13) & 1], (TG_COMP_TRIG >> 10) & 3, ["L", "H"][(TG_COMP_TRIG >> 8) & 1], ['\\', '/'] [(TG_COMP_TRIG >> 7) & 1], (TG_COMP_TRIG >> 0) & 0x3F, TG_COMP_TRIG))

    print()

    print("Pattern Triggers (TRIG_FLG_EN):")
    print("%8s%4s%10s%10s" % ("Slot", " Seg", "01234567", '     Raw'))
    print("%8s%4s%10s%10s" % ("----", "----", "--------", '--------'))

    for item in slots:
        slot = item['slot']
        segs = item['segs']

        for seg in segs:
            reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
            TRIG_FLG_EN = reg.read(STG.TRIG_FLG_EN);
            print("%8s%4d%3s%s%s%s%s%s%s%s  %08X" % (slot, seg, [" ", "*"][(TRIG_FLG_EN >> 0) & 1], [" ", "*"][(TRIG_FLG_EN >> 1) & 1], [" ", "*"][(TRIG_FLG_EN >> 2) & 1], [" ", "*"][(TRIG_FLG_EN >> 3) & 1], [" ", "*"][(TRIG_FLG_EN >> 4) & 1], [" ", "*"][(TRIG_FLG_EN >> 5) & 1], [" ", "*"][(TRIG_FLG_EN >> 6) & 1], [" ", "*"][(TRIG_FLG_EN >> 7) & 1], TRIG_FLG_EN))
    print()

def trig(seg, trigs):
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    for no in trigs:
        reg.write(STG.TRIG_FLG_GEN, 1 << no)
        reg.write(STG.TRIG_FLG_GEN, 0)

################################################################################
#  DSPG and RSPG (DSP & REG send)
################################################################################


#-------------------------------------------------------------------------------
def __getNumModules(numPins):
    TABLE = [
            0, 1, 2, 3, 4, 5, 6, 7, 8, 5,
            5, 6, 6, 7, 7, 8, 8, 5, 5, 5,
            5, 6, 6, 6, 6, 7, 7, 7, 7, 8,
            8, 8, 8, 5, 5, 5, 5, 5, 5, 5,
            5, 6, 6, 6, 6, 6, 6, 6, 6, 7,
            7, 7, 7, 7, 7, 7, 7, 8, 8, 8,
            8, 8, 8, 8, 8]

    return TABLE[numPins]

#-------------------------------------------------------------------------------
def __getModeNo(numPins):
    TABLE = [
            0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
            1, 1, 1, 1, 1, 1, 1, 2, 2, 2,
            2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
            2, 2, 2, 3, 3, 3, 3, 3, 3, 3,
            3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
            3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
            3, 3, 3, 3, 3]

    return TABLE[numPins]


################################################################################
#  DSPG
################################################################################

def __dspg_mux_dump(slot, seg):
    """ Prints DSPG low-speed mux configuration"""

    print("\n", "."*82)
    print(datetime.datetime.today(), "(DSPG low-speed mux configuration: slot %s, seg %d)\n" % (slot, seg))

    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    regval = reg.read(STG.DSP_CEN_CFG);
    DSPG = (regval & STG.DSP_CEN_CFG_DSPG) >> STG.DSP_CEN_CFG_DSPG_OFFSET
    DSPC = (regval & STG.DSP_CEN_CFG_DSPC) >> STG.DSP_CEN_CFG_DSPC_OFFSET

    print("pin  module  channel")

    for pinNo in range (64):  # (DSPG * (1 << DSPC)):
        reg = TesterBus.Register()
        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(pinNo + (seg-1)*64) + "]"))
        regval = reg.read(STG.DAT_SEL_CFG)
        moduleNo = (regval & STG.DAT_SEL_CFG_DSPG) >> STG.DAT_SEL_CFG_DSPG_OFFSET
        channelNo = (regval & STG.DAT_SEL_CFG_DSPC) >> STG.DAT_SEL_CFG_DSPC_OFFSET
        print(" %2s      %s       %s         (%s)" % (pinNo, moduleNo, channelNo, hex(regval)))

    print("."*82)

def dspg_mux_dump():
    """ Prints DSPG low-speed mux configuration"""
    __dspg_mux_dump(slot=slot, seg=seg)


################################################################################
def __dspg_vectors_dump(slot, seg, sot , format="m", scan_chain_length=0xFFFFFFFF):
    """Raw Dump of memory occupied by DSPG vectors"""


    for i in range(len(sot) // 4):

        entry = sot[i * 4:(i + 1) * 4]

        start_address = (entry[0] >> 0) & 0xFFFFFFFF
        num_channels = (entry[1] >> 0) & 0x7F
        type = (entry[1] >> 24) & 0x3F
        loop_count = (entry[2] >> 0) & 0xFFFFFFFF
        loop_length = (entry[3] >> 0) & 0x00FFFFFF
        is_last = ((entry[3] >> 24) & 0xFF) == 0xe

        patternLength = __CEIL2N(loop_length, 64) // 64 * 2;
        mode_no = 0
        num_modules = 0
        if type == 2:
            mode_no = (entry[1] >> 0) & 0x3
            num_modules = (entry[1] >> 3) & 0xF
        if type == 5:
            mode_no = __getModeNo(num_channels)
            num_modules = __getNumModules(num_channels)

        if type == 5:
            __scanv_dump(slot=slot, seg=seg, addr=start_address * 8, num=loop_length, num_modules=num_modules, mode_no=mode_no, format=format, scan_chain_length=scan_chain_length)
        if type == 2:
            __dspv_dump(slot=slot, seg=seg, addr=start_address * 8, num=loop_length, num_modules=num_modules, mode_no=mode_no, format=format, scan_chain_length=scan_chain_length)

#-------------------------------------------------------------------------------
def __dspg_sot_dump(sot):

    """Dump of DSPG Segment Order Table"""

    print("DSPG Segment Order Table:\n")
    print("%4s %19s %16s %16s %16s %8s %8s %-8s" % ("Type", "Vector Address", "Num Channels", "Loop Count", "Loop Length", "Last", "", "Raw"))
    print("%4s %19s %16s %16s %16s %8s %8s %8s %8s %8s %8s" % ("----", "--------------", "------------", "----------", "-----------", "----", "", "--------", "--------", "--------", "--------",))

    for i in range(len(sot) // 4):

        entry = sot[i * 4:(i + 1) * 4]

        start_address = (entry[0] >> 0) & 0xFFFFFFFF
        num_channels = (entry[1] >> 0) & 0x7F
        type = (entry[1] >> 24) & 0x3F

        if type == 2:
            mode_no = (entry[1] >> 0) & 0x3
            num_modules = (entry[1] >> 3) & 0xF
            num_channels = num_modules * (1 << mode_no)

        loop_count = (entry[2] >> 0) & 0xFFFFFFFF
        loop_length = (entry[3] >> 0) & 0x00FFFFFF
        is_last = ((entry[3] >> 24) & 0xFF) == 0xe

        print("%4s %6s (0x%08X) %16s %16s %16s %8s %8s %08X %08X %08X %08X" % (type, start_address, start_address * 8, num_channels, loop_count, loop_length, is_last, "", entry[0], entry[1], entry[2], entry[3]))


def __dspg_setup_dump(slot, seg, showmux=False , format="m", scan_chain_length=0xFFFFFFFF):
    """Dumps full DSPG setup, including dsp send vectors"""
    print("==================================================================================")
    print("\n", datetime.datetime.today(), "(Full DSPG setup: slot %s, seg %d)\n" % (slot, seg))

    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))

    DSPSOT_PTR = (reg.read(STG.DSPSOT_PTR) & STG.DSPSOT_PTR_ADR)
    DSPSOT_LEN = (reg.read(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_LGTH_OFFSET) & STG.DSPSOT_LEN_LGTH
    DSPSOT_EN = (reg.read(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_EN_OFFSET)

    print()
    print("Prime   : %8s                   (DSPSOT_EN  = %08X)" % (DSPSOT_EN == 1, DSPSOT_EN))
    print("Pointer : %8d  (0x%08X)     (DSPSOT_PTR = %08X)" % (DSPSOT_PTR * 8, DSPSOT_PTR * 8, DSPSOT_PTR))
    print("Length  : %8d  (0x%08X)     (DSPSOT_LEN = %08X)" % (DSPSOT_LEN * 4, DSPSOT_LEN * 4, DSPSOT_LEN))
    print()

    if showmux:
        __dspg_mux_dump(slot, seg)

    if DSPSOT_PTR:
        sot = __sodimm_read(slot, seg, DSPSOT_PTR * 8, DSPSOT_LEN * 4)
        __dspg_sot_dump(sot)
        __dspg_vectors_dump(slot, seg, sot, format=format, scan_chain_length=scan_chain_length)

def dspg_setup_dump(showmux=False, format="m", scan_chain_length=0xFFFFFFFF):
    """Dumps full DSPG setup, including dsp send vectors"""
    __dspg_setup_dump(slot=slot, seg=seg, showmux=showmux, format=format, scan_chain_length=scan_chain_length)

################################################################################
def __dspv_dump(slot, seg, addr=0, num=32, num_modules=8, mode_no=3, format="r", scan_chain_length=0xFFFFFFFF) :
    """Cooked Dump of memory occupied by DSPG vectors"""
    print("\n", "."*82)
    num_bits = 1
    print(datetime.datetime.today(), "(DSPG vectors: slot %s, seg %d)\n" % (slot, seg))
    num_words = __CEILM(num, 64) // 64 * 2 * num_bits  # num of 64bit words to be occupied by num vectors
    num_channels = 1 << mode_no
    block_size = num_modules * 16  # 16 words == 512 bit
    chunk_size = 16 // num_channels  # 16 words == 512 bit
    num_chunks_per_channel = __CEILM(num_words, chunk_size) // chunk_size
    num_blocks = num_chunks_per_channel
    if (scan_chain_length == 0): scan_chain_length = 0xFFFFFFFF;
    data = __sodimm_read(slot=slot, seg=seg, addr=addr, num=num_blocks * block_size)
    if 'r' in format:
        print("Raw dump")
        hex_dump(data, addr=addr, width=8)
        print()
    if 'l' in format or 'm' in format:
        per_channel_data = []
        for module in range (num_modules):
            for channel in range (num_channels):
                channel_no = module * num_channels + channel
                per_channel_data.append([])
        for module in range (num_modules):
            for channel in range (num_channels):
                channel_no = module * num_channels + channel
                chunk_base_offset = channel_no * chunk_size
                x = []
                for chunk_no in range(num_chunks_per_channel):
                    chunk_start = chunk_base_offset + block_size * chunk_no
                    chunk_end = chunk_start + chunk_size
                    x += data[chunk_start:chunk_end]
                per_channel_data[channel_no] = x
        for module in range (num_modules):
            for channel in range (num_channels):
                channel_no = module * num_channels + channel
                if num_bits == 1:
                    per_channel_data[channel_no] = "".join([toradix2(data)[-1::-1]  for data in per_channel_data[channel_no]])
                if num_bits == 2:
                    per_channel_data[channel_no] = "".join([toradix4(data)[-1::-1]  for data in per_channel_data[channel_no]])
        per_vector_dump = []
        for no in range(num):
            per_vector_dump.append("".join([chan[no] for chan in per_channel_data]))
        tab = "%8s"
        hdr_line1 = (" "*(num_channels - 1)).join("%d" % module for module in range(num_modules)) + " "*(num_channels - 1)
        hdr_line2 = "".join("%1d" % (channel * (8 // 2 ** mode_no)) for module in range(num_modules) for channel in range(num_channels))
        hdr_line3 = "-"*len(hdr_line2)
        if 'l' in format:
            print("Cooked dump LSB")
            print(tab % " Module ", hdr_line1)
            print(tab % " Channel", hdr_line2)
            print(tab % "        ", hdr_line3)
            for vector in range(len(per_vector_dump)):
                print(tab % str(vector % scan_chain_length), per_vector_dump[vector])
                if (vector % scan_chain_length) == scan_chain_length - 1:  print()
        if 'm' in format:
            print("Cooked dump MSB")
            print(tab % " Module ", hdr_line1[-1::-1])
            print(tab % " Channel", hdr_line2[-1::-1])
            print(tab % "        ", hdr_line3[-1::-1])
            for vector in range(len(per_vector_dump)):
                per_vector_dump[vector] = per_vector_dump[vector][-1::-1]
            for vector in range(len(per_vector_dump)):
                print(tab % str(vector % scan_chain_length), per_vector_dump[vector])
                if (vector % scan_chain_length) == scan_chain_length - 1: print()
        print()

def dspv_dump(addr=0, num=32, num_modules=8, mode_no=3, format='m', scan_chain_length=0xFFFFFFFF) :
    __dspv_dump(slot=slot, seg=seg, addr=addr, num=num, num_modules=num_modules, mode_no=mode_no, format=format, scan_chain_length=scan_chain_length)

################################################################################
def __scanv_dump(slot, seg, addr=0, start=0, num=32, num_modules=8, mode_no=3, format="r", scan_chain_length=0xFFFFFFFF) :
    """Cooked Dump of memory occupied by DSPG vectors"""
    print("\n", "."*82)
    print(datetime.datetime.today(), "(DSPG vectors: slot %s, seg %d)\n" % (slot, seg))

    num_bits = 2
    jointer = " "

    num_words = __CEILM(start + num, 64) // 64 * 2 * num_bits  # num of 64bit words to be occupied by num vectors
    num_channels = 1 << mode_no
    block_size = num_modules * 16  # 16 words == 512 bit
    chunk_size = 16 // num_channels  # 16 words == 512 bit
    num_chunks_per_channel = __CEILM(num_words, chunk_size) // chunk_size
    num_blocks = num_chunks_per_channel
    if (scan_chain_length == 0): scan_chain_length = 0xFFFFFFFF;
    data = __sodimm_read(slot=slot, seg=seg, addr=addr, num=num_blocks * block_size)
    if 'r' in format:
        print("Raw dump")
        hex_dump(data, addr=addr, width=8)
        print()

    if 'l' in format or 'm' in format:
        per_channel_data = []
        for module in range (num_modules):
            for channel in range (num_channels):
                channel_no = module * num_channels + channel
                per_channel_data.append([])
        for module in range (num_modules):
            for channel in range (num_channels):
                channel_no = module * num_channels + channel
                chunk_base_offset = channel_no * chunk_size
                x = []
                for chunk_no in range(num_chunks_per_channel):
                    chunk_start = chunk_base_offset + block_size * chunk_no
                    chunk_end = chunk_start + chunk_size
                    x += data[chunk_start:chunk_end]
                per_channel_data[channel_no] = x
        for module in range (num_modules):
            for channel in range (num_channels):
                channel_no = module * num_channels + channel
                if num_bits == 1:
                    per_channel_data[channel_no] = "".join([toradix2(data)[-1::-1]  for data in per_channel_data[channel_no]])
                if num_bits == 2:
                    per_channel_data[channel_no] = "".join([toradix4(data)[-1::-1]  for data in per_channel_data[channel_no]])
        per_vector_dump = []
        for no in range(start, start + num):
            per_vector_dump.append("".join([chan[no] for chan in per_channel_data]))
        tab = "%18s"
        hdr_line1 = (" "*(num_channels - 1)).join("%d" % module for module in range(num_modules)) + " "*(num_channels - 1)
        hdr_line2 = "".join("%1d" % (channel * (8 // 2 ** mode_no)) for module in range(num_modules) for channel in range(num_channels))
        hdr_line3 = "-"*len(hdr_line2)

        if 'l' in format:

            print(tab % " DSPG no  ", jointer.join(hdr_line1[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
            print(tab % " DSPG chan", jointer.join(hdr_line2[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
            print(tab % " ---------", jointer.join(hdr_line3[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))

            for vector in range(len(per_vector_dump)):
                print(tab % ("%4d.%-5d" % ((vector + start) // scan_chain_length, (vector + start) % scan_chain_length)), end=' ')
                print(jointer.join(per_vector_dump[vector][a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
                if ((vector + start) % scan_chain_length) == scan_chain_length - 1: print()

            print()

        if 'm' in format:

            hdr_line1 = hdr_line1[-1::-1]
            hdr_line2 = hdr_line2[-1::-1]
            hdr_line3 = hdr_line3[-1::-1]

            for vector in range(len(per_vector_dump)):
                per_vector_dump[vector] = per_vector_dump[vector][-1::-1]

            print(tab % " DSPG no  ", jointer.join(hdr_line1[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
            print(tab % " DSPG chan", jointer.join(hdr_line2[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
            print(tab % " ---------", jointer.join(hdr_line3[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))

            for vector in range(len(per_vector_dump)):
                print(tab % ("%4d.%-5d" % ((vector + start) // scan_chain_length, (vector + start) % scan_chain_length)), end=' ')
                print(jointer.join(per_vector_dump[vector][a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
                if ((vector + start) % scan_chain_length) == scan_chain_length - 1: print()
            print()

def scanv_dump(addr=0, start_vector=0, num_vectors=32, num_channels=1, format='m', scan_chain_length=0xFFFFFFFF) :
    __scanv_dump(slot=slot, seg=seg, addr=addr * 8, start=start_vector, num=num_vectors, num_modules=__getNumModules(num_channels), mode_no=__getModeNo(num_channels), format=format, scan_chain_length=scan_chain_length)

################################################################################

# RSP Cache memory access
#-------------------------------------------------------------------------------
def __rspc_read(slot, seg, unit=unit, addr=0, num=256):
    "Reads RSP cache memory"
    reg = TesterBus.Register()
    reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(unit * 8 + (seg-1) * 64) + "]"))

    reg.write(STG.RSP_MEM_P, addr)
    data = reg.dmaRead(STG.RSP_MEM, num)
    return data

def rspc_read(addr=0, num=256):
    "Reads RSP cache memory"
    return rspc_read(slot=slot, seg=seg, unit=unit, addr=0, num=256)
#-------------------------------------------------------------------------------
def __rspc_write(slot=slot, seg=seg, units=list(range(8)), addr=0, val=[]):
    "Writes to RSP cache memory"
    reg = TesterBus.Register()
    for unit in units:
        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(unit * 8) + "]"))
        reg.write(STG.RSP_MEM_P, addr)
        reg.dmaWrite(STG.RSP_MEM, val)

def rspc_write(units=list(range(8)), addr=0, val=[]):
    "Writes to RSP cache memory"
    __rspc_write(slot=slot, seg=seg, units=list(range(8)), addr=0, val=val)
#-------------------------------------------------------------------------------
def __rspc_set(slot, seg, units=list(range(8)), val=0, addr=0, num=256):
    """Set RSP Cache memory"""
    __rspc_write(slot=slot, seg=seg, units=list(range(8)), addr=0, val=[val] * 256)

def rspc_set(units=list(range(8)), val=0, addr=0, num=256):
    """Set RSP Cache memory"""
    __rspc_write(slot=slot, seg=seg, units=list(range(8)), addr=0, val=[val] * 256)

#-------------------------------------------------------------------------------
def __rspc_clear(slot, seg, units=list(range(8))):
    """Clears RSP Cache memory"""
    __rspc_write(slot=slot, seg=seg, units=list(range(8)), addr=0, val=[0] * 256)

def rspc_clear(units=list(range(8))):
    """Clears RSP Cache memory"""
    __rspc_write(slot=slot, seg=seg, units=list(range(8)), addr=0, val=[0] * 256)

#-------------------------------------------------------------------------------
def __rcpc_dump_print_hdr():
    tab = "%4s" % ""
    print(tab, "---------------- ----------------", "---------------- ----------------")
    print(tab, "6666555555555544 4444444433333333", "3322222222221111 1111110000000000")
    print(tab, "3210987654321098 7654321098765432", "1098765432109876 5432109876543210")
    print(tab, "---------------- ----------------", "---------------- ----------------")


def __rspc_dump(slot, seg, addr=0, num=256, pins=list(range(64))):
    """RSP Cache dump"""

    chars = []
    lines = []
    text = []
    arr = []
    data = []

    print("\n", datetime.datetime.today(), "(RSP Cache dump: slot %s, seg %d, vectors %d-%d)\n" % (slot, seg, addr, addr + num))

    for unit in range(8):
        data.append(__rspc_read(slot=slot, seg=seg, unit=unit, addr=0, num=256))

    for m in range(64):
        v = [0] * 32
        arr.append(v)

    for p in range(0, 64):
        for w in range(32):
            lm = p // 8
            lp = p % 8
            x = data[lm][w * 8 + lp]
            arr[p][w] = x

    for i in range(64):
        if i not in pins:
            l = ' ' * 1024
        else:
            l = ""
            for j in range(32):
                l += tobin(reverse_bits(arr[i][j]))
        lines.append(l)

    for i in range(1024):
        for j in range (64):
            chars.append(lines[j][i])

    for i in range(1024):
        text.append("".join(chars[64 * i: 64 * i + 64]))
#    print text
    for i in range(addr, addr + num):
        if i % 32 == 0:
            __rcpc_dump_print_hdr()
        print("%4d %8s %8s %8s %8s" % (i, text[i][-1:47:-1], text[i][47:31:-1], text[i][31:15:-1], text[i][15::-1]))

def rspc_dump(addr=0, num=256, pins=list(range(64))):
    """RSP Cache dump"""
    __rspc_dump(slot=slot, seg=seg, addr=addr, num=num, pins=pins)

#-------------------------------------------------------------------------------
def __rspc_dump_raw(slot, seg, units=list(range(8)), addr=0, num=256):
    """RSP Cache raw dump"""
    for unit in units:
        print("RSPM = ", unit)
        data = __rspc_read(slot=slot, seg=seg, unit=unit, addr=addr, num=num)
        hex_dump(data, addr=addr, width=8)


def rspc_dump_raw(units=list(range(8)), addr=0, num=256):
    """RSP Cache raw dump"""
    __rspc_dump_raw(slot=slot, seg=seg, units=units, addr=addr, num=num)

#-------------------------------------------------------------------------------
def __rspc_soc_dump(slot, seg, units=list(range(8))):
    """
+-----------+-----+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
| BIT FIELD | R/W | RESET | DESCRIPTION                                                                                                                                              |
+-----------+-----+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
| [31]      |  WE |       | EN_WE:                                                                                                                                                   |
+-----------+-----+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
| [30]      |  RW |   0   | EN: enable the RPSG.                                                                                                                                     |
|           |     |       |     Also writing this bit loads the RSP_IPTR with the STA field value and resets the RSP_STPC step counter in preparation for executing the RSPG pattern.|
|           |     |       |     The same function is performed by VGEN_CSR_INIT_SEQ and the opcode LXSPP (RSP) from the PVPG or associated MSPG                                      |
+-----------+-----+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
| [26]      |  WE |       | DAT_WE: write enable for bits [25:0]                                                                                                                     |
+-----------+-----+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
| [25:16]   |  RW |       | LGTH:  segment length-1                                                                                                                                  |
|           |     |       |    The LGTH field prevents RSP_IPTR from moving beyond STA+LGTH                                                                                          |
+-----------+-----+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
| [9:0]     |  RW |       | STA: pattern segment start address in RSP_MEM vector memory, in terms of 0 to 1023 vectors (not the same as RSP_MEM_P)                                   |
+-----------+-----+-------+----------------------------------------------------------------------------------------------------------------------------------------------------------+
    """
    """Prints RSP_SOC"""

    reg = TesterBus.Register()
    for unit in units:

        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(unit * 8) + "]"))
        RSP_SOC = reg.read(STG.RSP_SOC);

        print("RSPG = %d,  RSP_IPTR = %x,  RSP_STPC = %d\n" % (unit, reg.read(STG.RSP_IPTR), reg.read(STG.RSP_STPC)))

        enable = (RSP_SOC >> 30) & 1
        segment_length = ((RSP_SOC >> 16) & 0x3FF) + 1
        pattern_start_address = (RSP_SOC >> 0) & 0x3FF
        print("RSP_SOC:")
        print("  Enable", "length", "Address")
        print("--------", "------", "-------")
        print("%8s %6d %6d" % (['N', 'Y'][enable], segment_length, pattern_start_address))


def rspc_soc_dump(units=list(range(8))):
    """Prints RSPG SOT"""
    __rspc_soc_dump(slot=slot, seg=seg, units=units)


#-------------------------------------------------------------------------------
def __rspg_setup_dump(slot, seg, units=list(range(8))):
    """Dumps full RSPG setup, including register send vectors"""

    print("==================================================================================")
    print("\n", datetime.datetime.today(), "(Full RSPG setup: slot %s, seg %d)\n" % (slot, seg))


    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))

#    RSP_SOC = reg.read(STG.RSP_SOC)
#
#    RSPSOT_PTR = (reg.read(STG.RSPSOT_PTR) & STG.RSPSOT_PTR_ADR)
#    RSPSOT_LEN = (reg.read(STG.RSPSOT_LEN) >> STG.RSPSOT_LEN_LGTH_OFFSET) & STG.DSPSOT_LEN_LGTH
#    RSPSOT_EN = (reg.read(STG.RSPSOT_LEN) >> STG.RSPSOT_LEN_EN_OFFSET)
#
#    print "Prime   : %s" % (RSPSOT_EN == 1)
#    print "Pointer : 0x%08X  (0x%08X)" % (RSPSOT_PTR, RSPSOT_PTR * 8)
#    print "Length  : 0x%08X  (0x%08X)" % (RSPSOT_LEN, RSPSOT_LEN * 4)
#    print
#    print
#
#    if RSPSOT_PTR:
#        rspg_sot = __sodimm_read(slot, seg, RSPSOT_PTR * 8, RSPSOT_LEN * 4)
    ####
    # from cache
    __rspc_soc_dump(slot=slot, seg=seg, units=[0])

    # just first entry
    reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(0) + "]"))
    RSP_SOC = reg.read(STG.RSP_SOC);

    enable = (RSP_SOC >> 30) & 1
    segment_length = ((RSP_SOC >> 16) & 0x3FF) + 1
    pattern_start_address = (RSP_SOC >> 0) & 0x3FF

    pins = []
    for unit in units:
        pins += list(range(unit * 8, unit * 8 + 8))

    if type == 0 or type == 3:
        __rspc_dump(slot=slot, seg=seg, addr=pattern_start_address, num=segment_length, pins=pins)

def rspg_setup_dump(units=list(range(8))):
    """Dumps full RSPG setup, including register send vectors"""
    __rspg_setup_dump(slot=slot, seg=seg, units=units)

#-------------------------------------------------------------------------------
def __rspg_mux_dump(slot, seg):
    """ Prints RSPG low-speed mux configuration"""
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    regval = reg.read(STG.RSP_CEN_CFG);
    RSPG = (regval & STG.RSP_CEN_CFG_RSPM) >> STG.RSP_CEN_CFG_RSPM_OFFSET
    RSPC = (regval & STG.RSP_CEN_CFG_RSPC) >> STG.RSP_CEN_CFG_RSPC_OFFSET

    print("pin  module  channel")

    for pinNo in range (RSPG * (1 << RSPC)):
        reg = TesterBus.Register()
        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(pinNo + (seg-1)*64) + "]"))
        regval = reg.read(STG.DAT_SEL_CFG)
        moduleNo = (regval & STG.DAT_SEL_CFG_RSPG) >> STG.DAT_SEL_CFG_RSPG_OFFSET
        channelNo = (regval & STG.DAT_SEL_CFG_RSPC) >> STG.DAT_SEL_CFG_RSPC_OFFSET
        print(" %2s      %s       %s" % (pinNo, moduleNo, channelNo))

    print()

def rspg_mux_dump():
    """ Prints RSPG low-speed mux configuration"""
    __rspg_mux_dump(slot=slot, seg=seg)


################################################################################
# Dsp Capture
################################################################################

def capt_reg_dump():
    "Dumps a few Capture Related Registers"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))

    print("CSC_PTR   %s" % hex(reg.read(STG.CSC_PTR)))
    print("CGEN_LEN  %s" % hex(reg.read(STG.CGEN_LEN)))
    print()
    print("CGEN_CSR  %s" % hex(reg.read(STG.CGEN_CSR)))
    print("CLC_DAT_P %s" % hex(reg.read(STG.CLC_DAT_P)))

#-------------------------------------------------------------------------------
def __clcmap_read(slot=slot, seg=seg, addr=0, num=128):
    "Reads CLC map memory"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.CLC_MAP_P, STG.CLC_MAP_P_BITN_WE | (addr))

    data = reg.dmaRead(STG.CLC_MAP, min(128 - addr, num))
    return data

def clcmap_read(addr=0, num=128):
    "Reads CLC map memory"
    return __clcmap_read(slot=slot, seg=seg, addr=addr, num=num)

def __clcmap_clear(slot, seg):
    "Clears CLC map"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.CLC_MAP_P, STG.CLC_MAP_P_BITN_WE | (0))
    reg.dmaWrite(STG.CLC_MAP, [0] * 128)
def clcmap_clear():
    "Clears CLC map"
    __clcmap_clear(slot=slot, seg=seg)
#-------------------------------------------------------------------------------
def __clcmap_write(slot, seg, map=[0] * 0 + [x | 0x80 for x in range(64)], addr=0):
    "Writes CLC map memory"
    if map != []:
        __clcmap_clear(slot, seg);
        reg = TesterBus.Register()
        reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
        reg.write(STG.CLC_MAP_P, STG.CLC_MAP_P_BITN_WE | (addr))
        reg.dmaWrite(STG.CLC_MAP, map)

def clcmap_write(map=[0] * 0 + [x | 0x80 for x in range(64)], addr=0):
    "Writes CLC map memory"
    __clcmap_write(slot=slot, seg=seg, map=map, addr=addr)

#-------------------------------------------------------------------------------
def clcmap_reset():
    "Initializes CLC map memory 64 pins 1-1 mapping"
    __clcmap_write(slot=slot, seg=seg, map=[0] * 0 + [x | 0x80 for x in range(64)], addr=0)

#-------------------------------------------------------------------------------
def clcmap_dump():
    "Dumps CLC map memory"
    hex_dump(__clcmap_read(slot=slot, seg=seg, addr=0, num=128), addr=0, width=10);

#-------------------------------------------------------------------------------
def __capt_read(slot, seg, addr=0, num=256):
    "Read Capture Mode 0 (RAW)"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.CLC_CSR, STG.CLC_CSR_MODE_WE | (0 << STG.CLC_CSR_MODE_OFFSET));
    reg.write(STG.CLC_DAT_P, addr)

    if debug:
        print("Capt Read Mode 0: Before dmaRead")
        print("    CLC_CSR   = ", hex(reg.read(STG.CLC_CSR)))
        print("    CLC_DAT_P = ", hex(reg.read(STG.CLC_DAT_P)))
        print()

    data = reg.dmaRead(STG.CLC_DAT, num)

    if debug:
        print("Capt Read Mode 0: After dmaRead")
        print("    CLC_CSR   = ", hex(reg.read(STG.CLC_CSR)))
        print("    CLC_DAT_P = ", hex(reg.read(STG.CLC_DAT_P)))
        print()

    return data

def capt_read(addr=0, num=256):
    "Read Capture Mode 0 (RAW)"
    return __capt_read(slot=slot, seg=seg, addr=addr, num=num)

#-------------------------------------------------------------------------------
def __capt_read1(slot, seg, addr=0, num=256, word_size=2):
    "Read Capture Mode 1 (with CLC map)"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.CLC_CSR, STG.CLC_CSR_MODE_WE | (1 << STG.CLC_CSR_MODE_OFFSET));
    reg.write(STG.CLC_MAP_P, STG.CLC_MAP_P_WORDN_WE | ((word_size - 1) << STG.CLC_MAP_P_WORDN_OFFSET))
    reg.write(STG.CLC_DAT_P, addr)

    if debug:
        print("Capt Read Mode 1: Before dmaRead")
        print("    CLC_CSR   = ", hex(reg.read(STG.CLC_CSR)))
        print("    CLC_MAP_P = ", hex(reg.read(STG.CLC_MAP_P)))
        print("    CLC_DAT_P = ", hex(reg.read(STG.CLC_DAT_P)))
        print()
        print("CLC map:")
        __clcmap_dump();

    data = reg.dmaRead(STG.CLC_DAT, num)

    if debug:
        print()
        print("Capt Read Mode 0: After dmaRead")
        print("    CLC_CSR   = ", hex(reg.read(STG.CLC_CSR)))
        print("    CLC_MAP_P = ", hex(reg.read(STG.CLC_MAP_P)))
        print("    CLC_DAT_P = ", hex(reg.read(STG.CLC_DAT_P)))

    return data

def capt_read1(addr=0, num=256, word_size=2):
    "Read Capture Mode 1 (with CLC map)"
    return __capt_read1(slot=slot, seg=seg, addr=addr, num=num, word_size=word_size)

#-------------------------------------------------------------------------------
def __capt_read2(slot, seg, addr=0, num=256):
    "Read Capture Mode 2 (PSERIAL)"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.CLC_CSR, STG.CLC_CSR_MODE_WE | (2 << STG.CLC_CSR_MODE_OFFSET));
    reg.write(STG.CLC_DAT_P, addr)
    data = reg.dmaRead(STG.CLC_DAT, num)


    return data

def capt_read2(addr=0, num=256):
    "Read Capture Mode 2 (PSERIAL)"
    return __capt_read2(slot=slot, seg=seg, addr=addr, num=num)

#-------------------------------------------------------------------------------
def __capt_write(slot, seg, addr=0, data=[]):
    "Write data into Capture Memory"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.CLC_DAT_P, addr)
    reg.dmaWrite(STG.CLC_DAT, data)
    reg.write(STG.CLC_CSR, STG.CLC_CSR_FLUSH_NOW)  # flush buffer to SODIMM

def capt_write(addr=0, data=[]):
    "Write data into Capture Memory"
    __capt_write(slot=slot, seg=seg, addr=addr, data=data)

def __capt_clear(slot, seg, addr=0, num=1024):
    "Clears Capture Memory"
    __capt_write(slot, seg, addr=addr, data=[0] * num)

def capt_clear(addr=0, num=1024):
    "Clears Capture Memory"
    __capt_write(slot=slot, seg=seg, addr=addr, data=[0] * num)

def __capt_set(slot, seg, addr=0, val=0xFFFFFFFF, num=1024):
    "Set Capture Memory to value x"
    __capt_write(slot, seg, addr=addr, data=[val] * num)

def capt_set(addr=0, val=0xFFFFFFFF, num=1024):
    "Set Capture Memory to value x"
    __capt_set(slot=slot, seg=seg, addr=addr, val=val)

def __capt_dump(slot, seg, addr=0, num=32):
    "Binary Dump of Capture Memory"
    data = __capt_read(slot, seg, addr, num)

    tab = "%10s" % ""
    print(tab, "66665555555555444444444433333333", "33222222222211111111110000000000")
    print(tab, "32109876543210987654321098765432", "10987654321098765432109876543210")
    print(tab, "--------------------------------", "--------------------------------")

    bin_dump(__swa2(data), addr, width=2)

def capt_dump(addr=0, num=32):
    "Binary Dump of Capture Memory"
    __capt_dump(slot=slot, seg=seg, addr=addr, num=num)

#-------------------------------------------------------------------------------

def twobits(data):
    res = ""
    for i in range(16):
        two_bits = ((data & 0xFFFFFFFF) >> (i * 2)) & 0x3
        res += ["F", "L", "H", "!"][two_bits]
    return res

def twobit_dump(data, addr=0, width=4):
    """32 bit  2-bit dump"""
    while data:
        line = data[:width]
        data = data[width:]
        print(" %08X:" % addr, end=' ')
        print("%s" % " ".join(twobits(c) for c in line))
        addr += width

def __wfcapt_dump(slot, seg, addr=0, num=32):
    "Binary Dump of Capture Memory"
    data = __capt_read(slot, seg, addr, num * 4)

    tab = "%10s" % ""
    print(tab, "0000000000111111 1111222222222233 3333333344444444 4455555555556666")
    print(tab, "0123456789012345 6789012345678901 2345678901234567 8901234567890123")
    print(tab, "---------------- ---------------- ---------------- ----------------")

    twobit_dump(data, addr, width=4)

def wfcapt_dump(addr=0, num=32):
    "Binary Dump of Capture Memory"
    __wfcapt_dump(slot=slot, seg=seg, addr=addr, num=num)

#-------------------------------------------------------------------------------
def __capt_dump1(slot, seg, addr=0, num=256, word_size=2, map=[]):
    "Binary Dump (mode 1 with bit swizzling)of Capture Memory"
    if debug:
        print(datetime.datetime.today(), end=' ')
        print("__capt_dump1 (slot = %s, seg = %d,  addr = %x, num = %d, word_size = %d) " % (slot, seg, addr, num, word_size))
        print()

    __clcmap_write(slot=slot, seg=seg, addr=addr, map=map)
    data = __capt_read1(slot=slot, seg=seg, addr=addr, num=num, word_size=word_size)

    tab = "%10s" % ""

    print()

    if word_size == 1:
        print(tab, "33222222222211111111110000000000")
        print(tab, "10987654321098765432109876543210")
        print(tab, "--------------------------------")
        bin_dump(data, addr, width=word_size)

    if word_size == 2:
        print(tab, "66665555555555444444444433333333", "33222222222211111111110000000000")
        print(tab, "32109876543210987654321098765432", "10987654321098765432109876543210")
        print(tab, "--------------------------------", "--------------------------------")
        bin_dump(__swa2(data), addr, width=word_size)

    if word_size == 3:
        print(tab, "99999888888888877777777776666666", "66665555555555444444444433333333", "33222222222211111111110000000000")
        print(tab, "54321098765432109876543210987654", "32109876543210987654321098765432", "10987654321098765432109876543210")
        print(tab, "--------------------------------", "--------------------------------", "--------------------------------")
        bin_dump(__swa3(data), addr, width=word_size)

    if word_size == 4:
        print(tab, "1111111111111111111111111111    ")
        print(tab, "22222221111111111100000000009999", "99999888888888877777777776666666", "66665555555555444444444433333333", "33222222222211111111110000000000")
        print(tab, "76543210987654321098765432109876", "54321098765432109876543210987654", "32109876543210987654321098765432", "10987654321098765432109876543210")
        print(tab, "--------------------------------", "--------------------------------", "--------------------------------", "--------------------------------")
        bin_dump(__swa4(data), addr, width=word_size)


def capt_dump1(addr=0, num=32, word_size=2, map=[]):
    "Binary Dump (mode 1 with bit swizzling)of Capture Memory"
    __capt_dump1(slot=slot, seg=seg, addr=addr, num=num, word_size=word_size, map=map)


################################################################################
################################################################################
################################################################################
# A few tests
def __captmem_mode0_test(slot, seg, num_passes=1, num_writes=10, addr=0, num=512, the_seed=0):
    """Capture Memory Read/Write Mode 0 Test"""

    print(("="*82))
    print(datetime.datetime.today(), " Capture Mem Read/Write Mode 0 Test (slot = %s, seg = %d, addr = %x, num = %d, num_passes = %d) " % (slot, seg, addr, num, num_passes))
    print()

    data_ref = [0] * num;
    __capt_write(slot=slot, seg=seg, addr=addr, data=data_ref)
    if (the_seed):
        seed(the_seed)

    for pass_no in range(num_passes):
        print("Pass No:%4d" % (pass_no + 1))

        for i in range(num_writes):
            offset = __int32(randint(0, num - 1))
            num_words = __int32(randint(1, num - offset))
            print("    Write %4d words starting from address %d" % (num_words, offset))

            data_out = [__int32(randint(0, 0xFFFFFFFF)) for r in range(num_words)]
            data_ref[offset:offset + num_words] = data_out

    #        hex_dump(data_ref, 8)
            __capt_write(slot=slot, seg=seg, addr=addr + offset, data=data_out)

        data_in = [0] * num;
        data_in = __capt_read(slot=slot, seg=seg, addr=addr, num=num)

        if (data_ref == data_in):
            print()
            print("TEST pass")
        else:
            print("TEST fail")
            print()
            if (1):
                data_diff = list(map(operator.xor, data_in, data_ref))
                print(" ------------------------------  data expected  ----------------------------------")
                hex_dump(data_ref)
                print()
                print(" ------------------------------  data read      ----------------------------------")
                hex_dump(data_in)
                print()
                print(" ------------------------------  difference (^) ----------------------------------")
                hex_dump(data_diff)
                print()

            else:
                print("                  data expected                        data read                       diff  (xor)            ")
                print("             -------------------------------- -------------------------------- --------------------------------")
                for i in range(len(data_in)):
                     if (data_ref[i] != data_in[i]):
                         print("0x%08x" % i, ":", tobin(data_ref[i]), tobin(data_in[i]), tobin(data_ref[i] ^ data_in[i]))
                print()
            return

    print()

def captmem_mode0_test():
    __captmem_mode0_test(slot=slot, seg=seg, num_passes=1, num_writes=10, addr=0, num=512, the_seed=0)
#-------------------------------------------------------------------------------
def __captmem_mode1_test(slot, seg, num_passes=1, num_writes=10, addr=0, num=512, the_seed=0):
    """Capture Memory Mode 1 Read/Write Test"""

    print(("="*82))
    print(datetime.datetime.today(), " Capture Mem Mode 1 Read/Write Test (slot = %s, seg = %d, addr = %x, num = %d, num_passes = %d) " % (slot, seg, addr, num, num_passes))
    print()

    data_ref = [0] * num;
    __capt_write(slot=slot, seg=seg, addr=addr, data=data_ref)
    if (the_seed):
        seed(the_seed)

    for pass_no in range(num_passes):
        print("Pass No:%4d" % (pass_no + 1))

        for i in range(num_writes):
            offset = __int32(randint(0, num - 1))
            num_words = __int32(randint(1, num - offset))
            print("    Write %4d words starting from address %d" % (num_words, offset))

            data_out = [__int32(randint(0, 0xFFFFFFFF)) for r in range(num_words)]
            data_ref[offset:offset + num_words] = data_out

    #        hex_dump(data_ref, 8)
            __capt_write(slot=slot, seg=seg, addr=addr + offset, data=data_out)


        __clcmap_write(slot=slot, seg=seg, map=list(range(0x80, 0x80 + 64)), addr=0)
        data_in = [0] * num;
        data_in = __capt_read1(slot=slot, seg=seg, addr=addr, num=num, word_size=2)

        if (data_ref == data_in):
            print()
            print("TEST pass")
        else:
            print("TEST fail:")
            print()
            if (0):
                data_diff = list(map(operator.xor, data_in, data_ref))
                print(" ------------------------------  data expected  ----------------------------------")
                hex_dump(data_ref)
                print()
                print(" ------------------------------  data read      ----------------------------------")
                hex_dump(data_in)
                print()
                print(" ------------------------------  difference (^) ----------------------------------")
                hex_dump(data_diff)
                print()

            else:
                print("                  data expected                        data read                       diff  (xor)            ")
                print("             -------------------------------- -------------------------------- --------------------------------")
                for i in range(len(data_in)):
                     if (data_ref[i] != data_in[i]):
                         print("0x%08x" % i, ":", tobin(data_ref[i]), tobin(data_in[i]), tobin(data_ref[i] ^ data_in[i]))
                print()
            return

    print()

def captmem_mode1_test():
    __captmem_mode1_test(slot=slot, seg=seg, num_passes=1, num_writes=10, addr=0, num=512, the_seed=0)


#------------------------------------------------------------------------------

def __clcmem_test(slot, seg, num_passes=1, num_writes=10, addr=0, num=128, the_seed=0):
    """CLC Memory Read/Write Test"""
    addr = min(128, addr)
    num = min(num, 128 - addr)
    print(("="*82))
    print(datetime.datetime.today(), " CLC Memory Read/Write Test (slot = %s, seg = %d,  addr = %x, num = %d, num_passes = %d) " % (slot, seg, addr, num, num_passes))
    print()

    data_ref = [0] * num;
    __clcmap_write(slot=slot, seg=seg, addr=addr, map=data_ref)
    if (the_seed):
        seed(the_seed)

    for pass_no in range(num_passes):
        print("Pass No:%4d" % (pass_no + 1))

        for i in range(num_writes):
            offset = __int32(randint(0, num - 1))
            num_words = __int32(randint(1, num - offset))
            print("    Write %4d words starting from address %d" % (num_words, offset))

            data_out = [__int32(randint(0, 0xFFFFFFFF) & 0xBF) for r in range(num_words)]
            data_ref[offset:offset + num_words] = data_out

    #        hex_dump(data_ref, 8)
            __clcmap_write(slot=slot, seg=seg, addr=addr + offset, map=data_out)

        data_in = [0] * num;
        data_in = __clcmap_read(slot=slot, seg=seg, addr=addr, num=num)

        if (data_ref == data_in):
            print()
            print("TEST pass")
        else:
            print("TEST fail:")
            print()
            if (0):
                data_diff = list(map(operator.xor, data_in, data_ref))
                print(" ------------------------------  data expected  ----------------------------------")
                hex_dump(data_ref)
                print()
                print(" ------------------------------  data read      ----------------------------------")
                hex_dump(data_in)
                print()
                print(" ------------------------------  difference (^) ----------------------------------")
                hex_dump(data_diff)
                print()

            else:
                print("                  data expected                        data read                       diff  (xor)            ")
                print("             -------------------------------- -------------------------------- --------------------------------")
                for i in range(len(data_in)):
                     if (data_ref[i] != data_in[i]):
                         print("0x%08x" % i, ":", tobin(data_ref[i]), tobin(data_in[i]), tobin(data_ref[i] ^ data_in[i]))
                print()
            return

    print()

def clcmem_test(num_passes=1, num_writes=10, addr=0, num=128, the_seed=0):
    __clcmem_test(slot=slot, seg=seg, num_passes=num_passes, num_writes=num_writes, addr=addr, num=num, the_seed=the_seed)


################################################################################
################################################################################
################################################################################

#-------------------------------------------------------------------------------
def load_pcapt1():
    """Loads into capture memory data for parallel Capture Tests
          
           66665555555555444444444433333333 33222222222211111111110000000000
           32109876543210987654321098765432 10987654321098765432109876543210
           -------------------------------- --------------------------------
 00000000: 00000000000000000000000000000000 00000000000000000000000000000000
 00000002: 00000000000000100000000000000010 00000000000000100000000000000010
 00000004: 00000000000010000000000000001000 00000000000010000000000000001000
 00000006: 00000000000010100000000000001010 00000000000010100000000000001010
 00000008: 00000000001000000000000000100000 00000000001000000000000000100000
 0000000A: 00000000001000100000000000100010 00000000001000100000000000100010
 0000000C: 00000000001010000000000000101000 00000000001010000000000000101000
 0000000E: 00000000001010100000000000101010 00000000001010100000000000101010
                       ...                               ..."""

    num = 256
    l = []
    for i in range(num):
        m = 1
        j = 0
        while m <= i :

            if m & i:
                j |= m * m;

            m <<= 1;
        j = ((j << 16) + (j << 0)) * 2
        l.append(j)

    data = __flatten (list(zip([c for c in l], [c for c in l])))

    __capt_write(slot=slot, seg=seg, data=data)
    __capt_dump(slot=slot, seg=seg, num=len(data));

def diff_pcapt1():
    """Compares capture memory data with following data (use load_pcapt1() to load it) 
        
           66665555555555444444444433333333 33222222222211111111110000000000
           32109876543210987654321098765432 10987654321098765432109876543210
           -------------------------------- --------------------------------
 00000000: 00000000000000000000000000000000 00000000000000000000000000000000
 00000002: 00000000000000100000000000000010 00000000000000100000000000000010
 00000004: 00000000000010000000000000001000 00000000000010000000000000001000
 00000006: 00000000000010100000000000001010 00000000000010100000000000001010
 00000008: 00000000001000000000000000100000 00000000001000000000000000100000
 0000000A: 00000000001000100000000000100010 00000000001000100000000000100010
 0000000C: 00000000001010000000000000101000 00000000001010000000000000101000
 0000000E: 00000000001010100000000000101010 00000000001010100000000000101010
                       ...                               ..."""
    num = 256
    l = []
    for i in range(num):
        m = 1
        j = 0
        while m <= i :

            if m & i:
                j |= m * m;

            m <<= 1;
        j = ((j << 16) + (j << 0)) * 2
        l.append(j)


    data1 = __flatten (list(zip([c for c in l], [c for c in l])))
    data2 = __capt_read(slot=slot, seg=seg, num=len(data1))

    for i in range(len(data2)):
        data2[i] &= 0x0000AAAA
        data1[i] &= 0x0000AAAA

    data = diff(data1, data2)


#-------------------------------------------------------------------------------
def load_scapt1(addr=0, width=32):
     """Captured Data For Serial Capture Test 1"""

     l = []
     for i  in range(width * width * 2):
        if (i % (width + 1)) == 0:
            l.append(0xFFFFFFFFF)
#        elif (i % (width)) == 0:
#            l.append(0xFFFFFFFFF)
        else:
            l.append(0x000000000)

     data = __flatten (list(zip([c for c in l], [c for c in l])))

     __capt_write(slot=slot, seg=seg, addr=addr, data=data)
     __capt_dump(slot=slot, seg=seg, addr=addr, num=len(data));


#-------------------------------------------------------------------------------
def capt_serial_vtest(addr=0, first="msb", bits=32, pin=0, words=32):
    "Debug"
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.CLC_CSR, STG.CLC_CSR_MODE_WE | (2 << STG.CLC_CSR_MODE_OFFSET));
    reg.write(STG.CLC_DAT_P, addr)

    if first == "msb":
        reg.write(STG.CLC_PSERIAL, STG.CLC_PSERIAL_MSB_WE
                        | STG.CLC_PSERIAL_MSB
                        |
                        STG.CLC_PSERIAL_SZ_WE
                        | ((bits - 1) << STG.CLC_PSERIAL_SZ_OFFSET)
                        |
                        STG.CLC_PSERIAL_CHN_WE
                        | (pin << STG.CLC_PSERIAL_CHN_OFFSET));
    else:
        reg.write(STG.CLC_PSERIAL, STG.CLC_PSERIAL_MSB_WE
                        | 0
                        |
                        STG.CLC_PSERIAL_SZ_WE
                        | ((bits - 1) << STG.CLC_PSERIAL_SZ_OFFSET)
                        |
                        STG.CLC_PSERIAL_CHN_WE
                        | (pin << STG.CLC_PSERIAL_CHN_OFFSET));

    data = reg.dmaRead(STG.CLC_DAT, words)
    print()
    bin_dump(data=data, width=1)
#-------------------------------------------------------------------------------
def capt_mode1_vtest(map=[0] * 0 + [x | 0x80 for x in range(64)], word_size=2, num=32):
    "Debug"
    __capt_write(slot=slot, seg=seg, data=__flatten(list(zip(list(range(256)), [0] * 256))))
    if debug:
        print("dump mode 0")
        __capt_dump(slot=slot, seg=seg, num=num);
    print("dump  mode 1")
    __capt_dump1(slot=slot, seg=seg, map=map, num=num, word_size=word_size);


#-------------------------------------------------------------------------------
def prep():
    print("Clearing Pattern Memory 0-4096 segments 1,2,3")
    sodimm_clear(segs=[1, 2, 3], addr=0, num=4096)


#--------------------------------------------------------------------------------------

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

def __dumpHistoryRam(slot, seg, hist_start=0, hist_num=1024, show_faildata=False, show_chi_data=False, show_clo_data=False, show_cmp_data=False):

    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))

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


def dumpHistoryRam(hist_start=0, hist_num= -1, show_faildata=False, show_chi_data=False, show_clo_data=False, show_cmp_data=False) :
    __dumpHistoryRam(slot=slot, seg=seg, hist_start=hist_start, hist_num=hist_num, show_faildata=show_faildata, show_chi_data=show_chi_data, show_clo_data=show_clo_data, show_cmp_data=show_cmp_data)

def h1(show_cmp_data=True, show_faildata=False):
    dumpHistoryRam(hist_start=0, hist_num= -1, show_faildata=show_faildata, show_chi_data=False, show_clo_data=False, show_cmp_data=show_cmp_data)


def prime_burst():
    """Executes Burst,  logs all cycles, and prints BurstInfo. Set slot and seg  globals manually"""

    logall()

    cmd = "BurstDebug.py -slots=" + str(slot) + " -prime"
    print(cmd)

    pipe = os.popen(cmd)
    output = pipe.readlines()
    pipe.close()

    for line in output:
        print(line.rstrip())


def execute_burst():
    """Executes Burst,  logs all cycles, and prints BurstInfo. Set slot and seg  globals manually"""

    logall()

    cmd = "BurstDebug.py -slots=" + str(slot) + " -prime -event=1"
    print(cmd)

    pipe = os.popen(cmd)
    output = pipe.readlines()
    pipe.close()

    for line in output:
        print(line.rstrip())

    h()


def change_some_regs():
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    reg.write(STG.RSPSOT_PTR, 0)
    reg.write(STG.RSPSOT_LEN, 0x38001)
    reg.write(STG.RSPVEC_PTR, 0x20)
    reg.write(STG.RSPVEC_LEN, 0x38020)

#    prime_burst()

    for resource in range(0, 64, 8):
        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(resource) + "]"))
        reg.write(STG.RSP_SOC_P, 0x0)
        reg.write(STG.RSP_SOC, 0xc0120000)
        reg.write(STG.RSP_ISEG, 0x180)

    for resource in range(0, 64, 8):
        reg.setResource(TesterBus.Resource("Slot" + str(slot) + "[" + str(resource) + "]"))
        reg.write(STG.RSP_SOC_P, 0x0)
        print("RSP_SOC[%d]" % resource, hex(reg.read(STG.RSP_SOC) & 0xFFFFFFFF))
        print("RSP_ISEG[%d]" % resource, hex(reg.read(STG.RSP_ISEG) & 0xFFFFFFFF))

def r():
    sync_regs_dump(slots=[{'slot':slot, 'segs':[1, 2, 3]}])
    # change_some_regs()
    # execute_burst()

def a(val=1):
    ws(STG.TRIG_FLG_GEN, val);
    cmd = "$LATEST_BUILD/python/EventDisplay.py"
    print(cmd)

    pipe = os.popen(cmd)
    output = pipe.readlines()
    pipe.close()

    for line in output:
        print(line.rstrip())


def captregs():
    reg = TesterBus.Register()
    reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))
    print("CSC_PTR   = ", hex(reg.read(STG.CSC_PTR)))
    print("CGEN_LEN  = ", hex(reg.read(STG.CGEN_LEN)))
    print("CGEN_CSR  = ", hex(reg.read(STG.CGEN_CSR)))
    print("CLC_CSR   = ", hex(reg.read(STG.CLC_CSR)))
################################################################################
if __name__ == "__main__":
#-------------------------------------------------------------------------------
    print(("="*82))
    print(datetime.datetime.today(), " DumpDsp.py  ")
    print()

    print_slots()

    slots = get_slots(instruments)
    if slots != [] :
        slot = slots[0][4:]
    else:
        print("No %s available", instruments)
        exit()

    print()
    print("Globals: slot = %s, segment = %d, dspg/rspg module = %d" % (slot, seg, unit))
    print()
