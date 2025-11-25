#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_PD3x import *
from PHX_PD3x import *
from InstrGeneric import TesterBus
# --------------------------------------------------

slot = 9
start_tch = 0
stop_tch = 7
start_loc = 0
stop_loc = 9
debug = 0

usage = """DumpGwidTable:

Example:
DumpGwidTable.py -slot=9 -st_tch=0 -sp_tch=7 -st_loc=0 -sp_loc=9

Optional Parameters:
    -slot=n     : Slot to display, default = 9
    -st_tch=n   : TCH start (0..319), default = 0
    -sp_tch=n   : TCH stop  (0..319), default = 7
    -st_loc=n   : Gwid start location, default = 0
    -sp_loc=n   : Gwid stop location, default = 9
    -debug      : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global start_loc
    global stop_loc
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
            if ((slot < 0) or (slot > 63)) :
                err = 1
        elif (cmd == "-st_tch"):
            start_tch = int(asplit[1])    # st_tch is always decimal (Base10)
            if ((start_tch < 0) or (start_tch >= 319)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch >= 319)) :
                err = 1
        elif (cmd == "-st_loc"):
            start_loc = int(asplit[1])    # st_loc is always decimal (Base10)
            if ((start_loc < 0) or (start_loc >= 256)) :
                err = 1
        elif (cmd == "-sp_loc"):
            stop_loc = int(asplit[1])     # sp_loc is always decimal (Base10)
            if ((stop_loc < 0) or (stop_loc >= 256)) :
                err = 1
        elif (cmd == "-debug"):
            debug = int(asplit[1])        # debug is always decimal (Base10)
            if ((debug < 0) or (debug > 1)) :
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------

def dumpGwidTable (slot, start_tch, stop_tch, start_loc, stop_loc) :
    reg = TesterBus.Register()
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        print( "Resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]"))
        for gwid_loc in range(start_loc, stop_loc+1) :
            reg.write(SEG1.PD3.GWID_P, (gwid_loc & SEG1.PD3.GWID_P_PTR))
            gwid_data = reg.read(SEG1.PD3.GWID_DAT)
            print( "   Gwid_Loc Gwid_Data  Bits 29,28     25,24     21,20     17,16     13,12      9,8       5,4       1,0")
            print("     [%3d] = 0x%08x (0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x, 0x%01x)" % ( gwid_loc, (gwid_data & 0xffffffff),
                (gwid_data & 0xc0000000) >> 30, (gwid_data & 0x30000000) >> 28, (gwid_data & 0x0c000000) >> 26, (gwid_data & 0x03000000) >> 24,
                (gwid_data & 0x00c00000) >> 22, (gwid_data & 0x00300000) >> 20, (gwid_data & 0x000c0000) >> 18, (gwid_data & 0x00030000) >> 16,
                (gwid_data & 0x0000c000) >> 14, (gwid_data & 0x00003000) >> 12, (gwid_data & 0x00000c00) >> 10, (gwid_data & 0x00000300) >> 8,
                (gwid_data & 0x000000c0) >> 6,  (gwid_data & 0x00000030) >> 4,  (gwid_data & 0x0000000c) >> 2,  (gwid_data & 0x00000003)))
            print()
        resource = resource + 1
    
#--------------------------------------------------------------------------------------

################################################
# MAIN:
def main():
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()): # help information
        print( usage)
        sys.exit()
    
    import CAP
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
    
    # ---------------------------------------------------------------------------
    
    print()
    print( "Command: DumpGwidTable -slot=%d -st_tch=%d -sp_tch=%d -st_loc=%d -sp_loc=%d" % (slot, start_tch, stop_tch, start_loc, stop_loc))
    print()
    
    dumpGwidTable(slot, start_tch, stop_tch, start_loc, stop_loc)
    sys.exit()
    #--------------------------------------------------------------------------------------    

if __name__ == '__main__':
    main()

