#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_DPS1 import *
from InstrGeneric import TesterBus
#--------------------------------------------------------------------------------------

slot = 9
start_tch = 0
stop_tch = 7
start_addr = 0
size = 64
debug = 0

usage = """DumpMDat:

Optional Parameters:
    -slot=n     : Slot to display (0..63), default = 9
    -st_tch=n   : TCH start (0..15), default = 0
    -sp_tch=n   : TCH stop  (0..15), default = 7
    -st_loc=n   : Start point of the memory location of each selected channels, default = 0
    -size=n     : Number of word to be dumped per selected channels, default = 64
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global start_addr
    global size
    global debug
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
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-st_tch"):
            start_tch = int(asplit[1])    # st_tch is always decimal (Base10)
            if ((start_tch < 0) or (start_tch >= 15)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch >= 15)) :
                err = 1
        elif (cmd == "-st_loc"):
            start_addr = int(asplit[1])
            if (start_addr >= 4096):
                err = 1
        elif (cmd == "-size"):
            size = int(asplit[1])     # sp_tch is always decimal (Base10)
            if (size == 0) or (size >= 4096 - start_addr):
                err = 1
        elif cmd == "-debug":
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if debug < 0 or debug > 1:
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------
#
#def decode_HS_MODE (value) :
#    if value == 1:
#        return "HS"
#    else:
#        return "HV"
#
#--------------------------------------------------------------------------------------

def dumpMemVal (slot, start_tch, stop_tch, start_addr, size) :
    reg = TesterBus.Register()
    display_header = True
    reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(0)+"]"))

    reg.write(SEG1.HHOG.MDAT_P, (SEG1.HHOG.MDAT_P_SIZE_WE) | ((size & 0x01FFF) << SEG1.HHOG.MDAT_P_SIZE_OFFSET) | (SEG1.HHOG.MDAT_P_PTR_WE) | (start_addr & 0x0FFFF))

    counter = 0
    while counter <= 15:
        data_buffer_0  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_1  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_2  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_3  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_4  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_5  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_6  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_7  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_8  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_9  = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_10 = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_11 = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_12 = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_13 = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_14 = reg.dmaRead(SEG1.HHOG.MDAT, size)
        data_buffer_15 = reg.dmaRead(SEG1.HHOG.MDAT, size)
        counter = counter + 1

    counter = 0
    addr = start_addr
    while counter < size:
        if (addr == start_addr):
            print("Address", end=' ')
            if (start_tch == 0):
                print("    chan  0 ", end=' ')
            if (1 >= start_tch) & (stop_tch >= 1):
                print("    chan  1 ", end=' ')
            if (2 >= start_tch) & (stop_tch >= 2):
                print("    chan  2 ", end=' ')
            if (3 >= start_tch) & (stop_tch >= 3):
                print("    chan  3 ", end=' ')
            if (4 >= start_tch) & (stop_tch >= 4):
                print("    chan  4 ", end=' ')
            if (5 >= start_tch) & (stop_tch >= 5):
                print("    chan  5 ", end=' ')
            if (6 >= start_tch) & (stop_tch >= 6):
                print("    chan  6 ", end=' ')
            if (7 >= start_tch) & (stop_tch >= 7):
                print("    chan  7 ", end=' ')
            if (8 >= start_tch) & (stop_tch >= 8):
                print("    chan  8 ", end=' ')
            if (9 >= start_tch) & (stop_tch >= 9):
                print("    chan  9 ", end=' ')
            if (10 >= start_tch) & (stop_tch >= 10):
                print("    chan 10 ", end=' ')
            if (11 >= start_tch) & (stop_tch >= 11):
                print("    chan 11 ", end=' ')
            if (12 >= start_tch) & (stop_tch >= 12):
                print("    chan 12 ", end=' ')
            if (13 >= start_tch) & (stop_tch >= 13):
                print("    chan 13 ", end=' ')
            if (14 >= start_tch) & (stop_tch >= 14):
                print("    chan 14 ", end=' ')
            if (15 >= start_tch) & (stop_tch >= 15):
                print("    chan 15 ", end=' ')
            print()

        print("%4d     " %(addr), end=' ')
        if (start_tch == 0):
            print("0x%08X  " %(data_buffer_0[counter]), end=' ')
        if (1 >= start_tch) & (stop_tch >= 1):
            print("0x%08X  " %(data_buffer_1[counter]), end=' ')
        if (2 >= start_tch) & (stop_tch >= 2):
            print("0x%08X  " %(data_buffer_2[counter]), end=' ')
        if (3 >= start_tch) & (stop_tch >= 3):
            print("0x%08X  " %(data_buffer_3[counter]), end=' ')
        if (4 >= start_tch) & (stop_tch >= 4):
            print("0x%08X  " %(data_buffer_4[counter]), end=' ')
        if (5 >= start_tch) & (stop_tch >= 5):
            print("0x%08X  " %(data_buffer_5[counter]), end=' ')
        if (6 >= start_tch) & (stop_tch >= 6):
            print("0x%08X  " %(data_buffer_6[counter]), end=' ')
        if (7 >= start_tch) & (stop_tch >= 7):
            print("0x%08X  " %(data_buffer_7[counter]), end=' ')
        if (8 >= start_tch) & (stop_tch >= 8):
            print("0x%08X  " %(data_buffer_8[counter]), end=' ')
        if (9 >= start_tch) & (stop_tch >= 9):
            print("0x%08X  " %(data_buffer_9[counter]), end=' ')
        if (10 >= start_tch) & (stop_tch >= 10):
            print("0x%08X  " %(data_buffer_10[counter]), end=' ')
        if (11 >= start_tch) & (stop_tch >= 11):
            print("0x%08X  " %(data_buffer_11[counter]), end=' ')
        if (12 >= start_tch) & (stop_tch >= 12):
            print("0x%08X  " %(data_buffer_12[counter]), end=' ')
        if (13 >= start_tch) & (stop_tch >= 13):
            print("0x%08X  " %(data_buffer_13[counter]), end=' ')
        if (14 >= start_tch) & (stop_tch >= 14):
            print("0x%08X  " %(data_buffer_14[counter]), end=' ')
        if (15 >= start_tch) & (stop_tch >= 15):
            print("0x%08X  " %(data_buffer_15[counter]), end=' ')
        print()
        counter = counter + 1
        addr = addr + 1

#----------------------------------------------------------------------------------------

################################################
# MAIN:
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()): # help information
        print(usage)
        sys.exit()
    
    import CAP
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    #phex = TesterBus.CAP.phex
    simMode = TesterBus.isSimMode()
    
    if (debug == 1):
        # See who we are connected to.
        print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))
        print()
    
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    instr = rsrc.getInstrument()
    if (debug == 1):
        # Display instrument information
        print("=======================================================")
        print(instr.display())
        print("=======================================================")
        # Display available buses on the instrument
        print("RegBus's=",instr.listRegisterBuss())
        print("=======================================================")
        print()
    reg = TesterBus.Register()
    
    # --------------------------------------------------
    
    print()
    print("Command: DumpLevels -slot=%d -st_tch=%d -sp_tch=%d -st_loc=%d -size=%d" % (slot, start_tch, stop_tch, start_addr, size))
    print()

    ##offset_lsb = (6.4 + 1.4) / 0xFFFF
    ##dac_offset = -1.4
    ##for ii in range(64) :
    ##    value = ii * 0x2000
    ##    print "%d = %s" % (ii, decode_offset(value, offset_lsb, dac_offset))
    
    dumpMemVal (slot, start_tch, stop_tch, start_addr, size)
    
    sys.exit()
    
    #--------------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
    
