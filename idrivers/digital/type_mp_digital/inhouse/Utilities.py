#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_MP1 import *

#--------------------------------------------------------------------------------------

slot = 13
trace_enable = 0
debug = 0

usage = """Utilities script contains various helper scripts for use with MP1 instruments:

Optional Parameters:
    -slot=n            : Slot to display (0..63), default = 9
    -trace_enable=0    : To enable / disable the tester bus register trace, default = 0 (no change), 1 = enable trace, 2 = disable trace
    -debug=1           : To print additional debug information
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
    global trace_enable
    global debug
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = intOrHexConvert(asplit[1])
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-trace_enable"):
            trace_enable = intOrHexConvert(asplit[1])
            if ((trace_enable < 0) or (trace_enable >= 3)) :
                err = 1
        elif (cmd == "-debug"):
            debug = intOrHexConvert(asplit[1])
            if ((debug < 0) or (debug > 1)) :
                err = 1

    return err != 0

#--------------------------------------------------------------------------------------

def updateTracer(trace_enable) :
    print("Before TracingEnable: %d" % (TesterBus.tbus.getB("TracingEnable")))
    if trace_enable == 1:
        TesterBus.tbus.setB("TracingEnable", 1)
    elif trace_enable == 2:
        TesterBus.tbus.setB("TracingEnable", 0)
    print("After  TracingEnable: %d" % (TesterBus.tbus.getB("TracingEnable")))

#--------------------------------------------------------------------------------------

if (processMyArgs()):
    print(usage)
    sys.exit()



import CAP
import time
import InstrGeneric
from InstrGeneric import TesterBus

if (debug == 1):
    # See who we are connected to.
    print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))
    print()
    serverName = TesterBus.tbus.getS("CAP.RootNavigator.Server.Name")
    print("ServerName = ", serverName)
    print()

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()


if (debug == 1):
    # Display instrument information
    print("=======================================================")
    print(instr.display())
    # Display available buses on the instrument
    print("  RegBus's=",instr.listRegisterBuss())
    print()
reg = TesterBus.Register()

# --------------------------------------------------

print()
print("Command: Utilies.pl -slot=%d -trace_enable=%d" % (slot, trace_enable))
print()

if trace_enable != 0:
    updateTracer(trace_enable)

sys.exit()

#--------------------------------------------------------------------------------------
