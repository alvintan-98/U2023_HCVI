#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2014 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    
# This Python module displays the SmartMatrix setup of an instrument.
usage = """SmuxDisplay:

Optional Parameters:
    -group=n  : Group to display, default = (All instruments)
    -slot=n   : Slot to display.
"""

import os, sys, re
latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

rsrcName = "AllSystemResources"

#--------------------------------------------------------------------------------------
def processMyArgs():
    global rsrcName
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):  rsrcName = "Slot"+asplit[1]
        elif (cmd == "-group"): rsrcName = asplit[1]
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

reg = TesterBus.Register()

validMtx = re.compile(r"Slot\d+\.MtxHw_C*")

def dumpMatrixSetup(mBus):
    reg.setRegisterBus(mBus)
    print(mBus.getName(), ":")
    mGrp = mBus.getBusResourceGroup()
    rlist = mGrp.listIntersectingRsrcs()
    mlist = []
    mlen = 0
    for name in rlist:
        if validMtx.match(name):
            mlist.append(name)
            slen = len(name)
            if slen > mlen: mlen = slen

    for name in mlist:
        reg.setResource(name)
        alen = mlen - len(name)
        for x in range(alen): name += " "
        print(" ", name, " = ", phex(reg.read("RLY")))

##MAIN: ##################

found = 0
notFound = []

rgrp = TesterBus.Resource(rsrcName)
sitr = rgrp.getSlotRsrcIter()

print() 
while not sitr.atEnd():
    instr = sitr.getInstrument()
    if "MatrixBus" in instr.listRegisterBuss():
        dumpMatrixSetup(instr.getRegisterBus("MatrixBus"))
        found = 1
    else: notFound.append(sitr.getSlotId())
    next(sitr)

if not found:
    print("No Matrix found. Scaned slots:", notFound)
print() 

