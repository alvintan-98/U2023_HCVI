#!/usr/bin/python3

from time import sleep
import os, sys, re
import shlex

from  ..generic.registry import registry
from  .params import Params
from  .parser import parse,dispatch
from  .pins  import PinGroup

import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex

sys.path.append(os.getenv("CUSTOMER_DIR")+"/python")

reg = TesterBus.Register()
validMtx = re.compile(r"Slot\d+\.MtxHw_C*")

################################################################################
#

usage = """matrixRegDump:

Dumper for FPVI MATRIX registers. By default the dumper will display the RLY MatrixBux
registers for all LTXC_PHX_FPVI instruments in the system. Use --slots=... to see
the MatrixBus registers for a specific FPVI instrument. Add any of the MTX registers
to have it printed out.

Example usages:
- "fpvi matrixdump" (shows global and RLY MatrixBus registers all FPVIs)
- "fpvi matrixdump dsel_p dsel" (shows global, DSEL_P, and DSEL MatrixBus registers on all FPVIs)
- "fpvi matrixdump all --slots=3" (shows global and all MatrixBus registers for an FPVI in Slot3)

Optional Parameters:
    all: See all six MTX registers instead of just RLY (RLY, WAIT, DSEL_P, DSEL, DVAL_P, DVAL)
"""


def dumpMatrixSetup(mBus, params):
    reg.setRegisterBus(mBus)
#    print (mBus.getName(), ":")
    mGrp = mBus.getBusResourceGroup()
    rlist = mGrp.listIntersectingRsrcs()
    mlist = []
    for name in rlist:
        if validMtx.match(name):
            mlist.append(name)
    allRegs = ["RLY", "WAIT", "DSEL_P", "DSEL", "DVAL_P", "DVAL"]
    mRegs = []
    for arg in params['args']:
        if arg.upper() in allRegs:
            mRegs.append(arg.upper())

    if 'all' in params['args'] or '--all' in params['options']:
        mRegs = allRegs

    if len(mRegs) == 0:
        mRegs.append('RLY')

    for regr in mRegs:
        print ("  " + regr + ":")
        for name in mlist:
            reg.setResource(name)
            print ("    ", name, " = ", phex(reg.read(regr)))

def dumpMatrixRegisters(params, rsrcName):
    rgrp  = 0 
    instr = 0
    regBus= 0
    found = 0
    notFound = []
    busName = "MatrixBus"

    try:
            rgrp  = TesterBus.Resource(rsrcName)
            instr = rgrp.getFirstRsrcItem().getInstrument()
            regBus= instr.getRegisterBus(busName)

    except:
            print ("********************************************")
            if not instr:
                    print ("Instrument: ", rsrcName, " not available.")
                    print (" Available instruments:")
                    print (TesterBus.tbus.getS("DisplaySlotTable"))
            else:
                    print ("Instrument:", instr.getName(), instr.getIndexName(), " *** RegisterBus:", busName, "*** not available")
                    print (" Available bus's:", instr.listRegisterBuss())
            print ("********************************************")
            print ()
            sys.exit(-1)

    print ()
    print ("Dumping Instrument:", instr.getName(), instr.getIndexName(), " Bus:", busName)

    reg.setRegisterBus(regBus)
    regTable= reg.listFuncAddr()

    if len(regTable) == 0:
            print (" ** No registers documented for bus:", busName)

    print ()
    print ("  " + "Global Registers:")
    for funcN in regTable:
        rxdb = reg._cap.getArea("Function")
        name= rxdb.getS("Function")
        rsrcsN = rxdb.getSarray("Resource",0,0)

        if not rsrcsN:
            rval = reg.read(funcN)
            print ("     " + name, "=", phex(rval))

    sitr  = rgrp.getSlotRsrcIter()
    while not sitr.atEnd():
        instr = sitr.getInstrument()
        if "MatrixBus" in instr.listRegisterBuss():
            dumpMatrixSetup(instr.getRegisterBus("MatrixBus"), params)
            found = 1
        else: 
            notFound.append(sitr.getSlotId())
        sitr.next()

    if not found:
        print ("No Matrix found. Scaned slots:", notFound)
    print ()

def dumpMatrix(params):
    if 'help' in params['args']:
        print (usage)
        return

    for slot in params['slots']:
        dumpMatrixRegisters(params, "Slot"+str(slot))
            
################################################################################
def __init__():
    registry['commands']['matrixdump'] = dumpMatrix, 'Displays dump of Matrix registers'
    registry['help']['commands']['matrixdump'] = usage

__init__()
################################################################################
        

