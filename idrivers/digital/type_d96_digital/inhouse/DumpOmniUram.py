#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0

#--------------------------------------------------------------------------------------
usage = """DumpOmniUram:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
"""

def processMyArgs():
    global slot
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): err = 1
        elif (cmd == "-slot"): slot = int(asplit[1])
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------
def phex (d) :
    if d < 0 :
        nval = -int(d)
        nval ^= 0xffffffff
        nval += 1
        mstr = "0x%08x" % nval
        return (mstr)
    else :
        mstr = "0x%08x" % d
        return (mstr)        
        
#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
simMode = TesterBus.isSimMode()

################################################
# MAIN:

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()
##print "======================================================="
##print instr.display()
##print "  RegBus's=",instr.listRegisterBuss()
##print

dmdReg = TesterBus.Register()
dmdReg.setRegisterBus(instr.getRegisterBus("DmdBus"))

active_page = dmdReg.read(0x10) # save the active page
##print "============ Read BI_PAGE ==========="
##print phex(dmdReg.read(0x10))
##print "============ Write BI_PAGE to OMNI-0 ==========="
##dmdReg.write(0x10, 0x0)
##print "============ Write BI_PAGE to OMNI-1 ==========="
##dmdReg.write(0x10, 0x1)

dmdReg.write(0x10, 1) # Page: Onmi1

for ptr in range(20) :
    rdat = list(range(14))
    for ii in range (14) :
        rdat[ii] = dmdReg.read(0x840000 | (0x4000 * ii) | (ptr << 2)) # OMNI_PG_URAM0
    print("   URAM[" + "%2d" % ptr + "]:", end=' ')
    for ii in range(14) :
        print("[%d]%s" % (13-ii, phex(rdat[13 - ii])), end=' ')
    print()
##    if ptr == 0:
##        dmdReg.write(0x840000 | (0x4000 * 9) | (ptr << 2), 0x80000000) # OMNI_PG_URAM0

##for ptr in xrange(20) :
##    rdat = range(14)
##    for ii in xrange (14) :
##        rdat[ii] = dmdReg.read(0x840000 | (0x4000 * ii) | (ptr << 2)) # OMNI_PG_URAM0
##    print "   URAM[" + "%2d" % ptr + "]:",
##    for ii in xrange(14) :
##        print "[%d]0x%08x" % (13-ii, abs(rdat[13 - ii])),
##    print

dmdReg.write(0x10, active_page) # restore the active page
#Location: 0
# PHX DPIN96 [11] = 0x60000000 , Tim Alton [11] : 0xA0000000
# PHX DPIN96 [ 9] = 0x80000000 , Tim Alton [11] : 0x00000000   MV vs VMC
# PHX DPIN96 [ 8] = 0x10000100 , Tim Alton [11] : 0x50000100   B_EN missing

#Location: 1
# PHX DPIN96 [11] = 0x60000000 , Tim Alton [11] : 0xA0000000
# PHX DPIN96 [10] = 0x00000000 , Tim Alton [11] : 0x00000001   Do not know?
# PHX DPIN96 [ 9] = 0x00000000 , Tim Alton [11] : 0x00000013   Do not know?


