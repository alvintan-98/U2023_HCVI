#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("CUSTOMER_DIR")+"/python")
sys.path.append(os.getenv("CUSTOMER_DIR")+"/../inhouse/python/PHX")

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

from PHX_PD3x import *
from InstrGeneric import TesterBus
#--------------------------------------------------------------------------------------


slot = 5
start_tch = 0
stop_tch = 7
start_ts = 0
stop_ts = 9
debug = 0

usage = """ClearTSets:

Optional Parameters:
    -slot=n   : Slot to display (0..63), default = 5
    -st_tch=n : TCH start (0..319), default = 0
    -sp_tch=n : TCH stop  (0..319), default = 7
    -st_ts=n  : TimeSet start (0..63), default = 0
    -sp_ts=n  : TimeSet stop  (0..63), default = 9
    -debug    : To print additional debug information
"""

#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global start_tch
    global stop_tch
    global start_ts
    global stop_ts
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
            if ((start_tch < 0) or (start_tch >= 320)) :
                err = 1
        elif (cmd == "-sp_tch"):
            stop_tch = int(asplit[1])     # sp_tch is always decimal (Base10)
            if ((stop_tch < 0) or (stop_tch >= 320)) :
                err = 1
        elif (cmd == "-st_ts"):
            start_ts = int(asplit[1])     # st_ts is always decimal (Base10)
            if ((start_ts < 0) or (start_ts >= 64)) :
                err = 1
        elif (cmd == "-sp_ts"):
            stop_ts = int(asplit[1])      # sp_ts is always decimal (Base10)
            if ((stop_ts < 0) or (stop_ts >= 64)) :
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

def clearTimeset (slot, start_tch, stop_tch, start_ts, stop_ts) :
    reg = TesterBus.Register()
    
    resource = start_tch
    while resource <= stop_tch :
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(resource)+"]"))
        print( "Clearing Timeset for resource : %d (%s)" % (resource, "Slot"+str(slot)+"["+str(resource)+"]"))
        for tg_timeset_p in range(start_ts, stop_ts+1) :
            reg.write(SEG1.PD3.TG_TIMESET_P, SEG1.PD3.TG_TIMESET_P_ADR_WE | (tg_timeset_p & SEG1.PD3.TG_TIMESET_P_ADR))
            reg.write(SEG1.PD3.TG_STB, 0)

            reg.write(SEG1.PD3.TG_CSTB_P, (tg_timeset_p & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB0, 0)
            
            reg.write(SEG1.PD3.TG_CSTB_P, (tg_timeset_p & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB1, 0)

            reg.write(SEG1.PD3.TG_CSTB_P, (tg_timeset_p & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB2, 0)

            reg.write(SEG1.PD3.TG_CSTB_P, (tg_timeset_p & SEG1.PD3.TG_CSTB_P_ADR))
            reg.write(SEG1.PD3.TG_CSTB3, 0)

            reg.write(SEG1.PD3.TG_PERIOD_P, tg_timeset_p)
            reg.write(SEG1.PD3.TG_PERIOD, 0)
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
    
    # --------------------------------------------------
    
    print()
    print( "Command: ClearTSets -slot=%d -st_tch=%d -sp_tch=%d -st_ts=%d -sp_ts=%d" % (slot, start_tch, stop_tch, start_ts, stop_ts))
    print()
    
    clearTimeset(slot, start_tch, stop_tch, start_ts, stop_ts)
    sys.exit()

#--------------------------------------------------------------------------------------
if __name__ == '__main__':
    main()
