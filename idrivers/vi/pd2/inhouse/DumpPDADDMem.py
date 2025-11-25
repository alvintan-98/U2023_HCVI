#!/usr/bin/python3
import os, sys
sys.path.append("./PHX")
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
from PHX_PD1 import *
from InstrGeneric import TesterBus

slot = 9
segment = 1
startVec = 0
stopVec = 0
numVecs = 32

usage = """DumpPDADDMem:

Optional Parameters:
    -slot=n     : Slot to display, default = 9
    -num=n      : Display num vector, default = 32
"""

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global startVec
    global stopVec
    global numVecs

    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if (slot < 0) | (slot >= 64) :
                err = 1
        elif (cmd == "-num"):
            numVecs = int(asplit[1], 0)    # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (numVecs < 0) :
                err = 1
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0


def dumpPDAddVecs(numVecs):

    reg = TesterBus.Register()
    rsrc = TesterBus.Resource("Slot" + str(slot))
    reg.setRegisterBus(rsrc.getInstrument().getRegisterBus("Seg" + str(segment)))


    reg.write(SEG1.PDIG.CMP_CSR, 0x2)

    cmp_csr = reg.read(SEG1.PDIG.CMP_CSR)
    print("cmpcsr = %08x" % (cmp_csr))

    reg.write(SEG1.PDIG.CMP_MEM_P, 0)
    for pinIndex in range(20):
        reg.write(SEG1.PDIG.CMP_MEM_P, 0xAAAAAAAA);

    for pinIndex in range(20):
        reg.write(SEG1.PDIG.CMP_MEM_P, 0xDDDDDDDD);

    reg.write(SEG1.PDIG.CMP_MEM_P, 0)
    for vec in range(numVecs):
        for pinIndex in range(20):
            memVal = reg.read(SEG1.PDIG.CMP_MEM)
            print("PDADD[%d][%d] = %08x" % (vec, pinIndex, memVal&0xffffffff))

def main():
    print("Dump PDADD mem")
    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()): # help information
        print(usage)
        sys.exit()
    
    import InstrGeneric
    from InstrGeneric import TesterBus
    simMode = TesterBus.isSimMode()
    
    rsrc  = TesterBus.Resource("Slot"+str(slot))
    instr = rsrc.getInstrument()
    reg = TesterBus.Register()
    reg.setRegisterBus(instr.getRegisterBus("Seg"+str(segment)))

    dumpPDAddVecs(numVecs)

if __name__ == '__main__':
    main()
