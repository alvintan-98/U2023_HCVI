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
startLoc = 0
numLoc = 32
debug = 0

usage = """DumpRptI:

Example:
DumpRptI.py -slot=9 -seg=1 -start=0 -num=32

Optional Parameters:
    -slot=n   : Slot to display, default = 9
    -seg=n    : Segment (1,2,3 or -1 for all), default = 1
    -start=n  : Display start vector, default = 0
    -num=n    : Display num vector, default = 32
    -debu(g    : To print additional debug information)
"""
#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global segment
    global startLoc
    global numLoc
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
        elif (cmd == "-seg"):
            segment = int(asplit[1])      # seg is always decimal (Base10)
            if (((segment < 1) or (segment > 4)) and (segment != -1)) :
                err = 1
        elif (cmd == "-start"):
            startLoc = int(asplit[1], 0)  # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (startLoc < 0) :
                err = 1
        elif (cmd == "-num"):
            numLoc = int(asplit[1], 0)    # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (numLoc < 0) :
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

def dumpRptI():
    reg = TesterBus.Register()
    rsrc = TesterBus.Resource("Slot"+str(slot))
    
    chanPerSeg = 64
    
    if (segment == -1) :
        segItr = rsrc.getSegmentRsrcIter()
        while (segItr.atEnd() == False) :
            reg.setResource(segItr.getResource())
            # Step 1: write the pointer to start location
            reg.write(SEG1.PD3.RPTI_MEM_P, startLoc)
            # Step 2: read the RPTI memory
            for i in range(numLoc) :
                rpti_data = reg.read(SEG1.PD3.RPTI_MEM)
                print( "    [%3d] = 0x%08x (%d)" % (startLoc+i, rpti_data & 0xffffffff, rpti_data))
            segItr.next()
            print
    
    else :
        segment_resource = 0
        if (segment == 1) :
            segment_resource = chanPerSeg * 0
        elif (segment == 2) :
            segment_resource = chanPerSeg * 1
        elif (segment == 3) :
            segment_resource = chanPerSeg * 2
        elif (segment == 4) :
            segment_resource = chanPerSeg * 3
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(segment_resource)+"]"))
        print( "Resource : %d (%s)" % (segment_resource, "Slot"+str(slot)+"["+str(segment_resource)+"]"))
        # Step 1: write the pointer to start location
        reg.write(SEG1.PD3.RPTI_MEM_P, startLoc)
        # Step 2: read the RPTI memory
        for i in range(numLoc) :
            rpti_data = reg.read(SEG1.PD3.RPTI_MEM)
            print( "    [%3d] = 0x%08x (%d)" % (startLoc+i, rpti_data & 0xffffffff, rpti_data))
        print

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
        print
    
    rsrc = TesterBus.Resource("Slot"+str(slot))
    instr = rsrc.getInstrument()
    if (debug == 1):
        # Display instrument information
        print( "=======================================================")
        print( instr.display())
        print( "=======================================================")
        # Display available buses on the instrument
        print( "RegBus's=",instr.listRegisterBuss())
        print( "=======================================================")
        print
    reg = TesterBus.Register()
    
    # --------------------------------------------------
    
    print
    print( "Command: DumpRptI -slot=%d -seg=%d -start=%d -num=%d" % (slot, segment, startLoc, numLoc))
    print

    dumpRptI()    
    # --------------------------------------------------

if __name__ == '__main__':
    main()
