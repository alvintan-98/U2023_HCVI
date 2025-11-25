#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")
sys.path.append(os.getenv("LATEST_BUILD")+"/../inhouse/python/PHX")
# from PHX_GX1_SPEARLESS import *
# from PHX_GX1_SPEARLET import *
from PHX_GX1 import *
from InstrGeneric import TesterBus
# --------------------------------------------------

slot = 9
segment = 1
startVec = 0
numVec = 32
debug = 0
seed = 0
dma = 0

usage = """ClearPatMem:

Optional Parameters:
    -slot=n   : Slot to display, default = 9
    -seg=n    : Segment (1,2,3 or -1 for all), default = 1
    -start=n  : Display start vector, default = 0
    -num=n    : Display num vector, default = 32
    -seed     : Use the address as seed data to load, default is to clear with 0
    -dma      : Use DMA write to clear blocks of memory (num identifies in kilo vectors)
    -debug    : To print additional debug information
"""
#--------------------------------------------------------------------------------------

# ---------------------------------------------
# Parse command line arguments
# ---------------------------------------------
def processMyArgs():
    global slot
    global segment
    global startVec
    global numVec
    global debug
    global seed
    global dma
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1):
            if   cmd == "-debug": debug = 1
            elif cmd == "-seed": seed = 1
            elif cmd == "-dma":
                dma = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-slot"):
            slot = int(asplit[1])         # slot is always decimal (Base10)
            if ((slot < 0) or (slot >= 64)) :
                err = 1
        elif (cmd == "-seg"):
            segment = int(asplit[1])      # seg is always decimal (Base10)
            if (((segment < 1) or (segment > 3)) and (segment != -1)) :
                err = 1
        elif (cmd == "-start"):
            startVec = int(asplit[1], 0)  # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (startVec < 0) :
                err = 1
        elif (cmd == "-num"):
            numVec = int(asplit[1], 0)    # ,0 lets parsed string define base: dec 10=10, hex 0xa=10, octal 012=10
            if (numVec < 0) :
                err = 1
        elif (cmd == "-seed"):
            seed = int(asplit[1])         # seed is always decimal (Base10)
            if ((seed < 0) or (seed > 1)) :
                err = 1
        elif (cmd == "-dma"):
            dma = int(asplit[1])          # dma is always decimal (Base10)
            if ((dma < 0) or (dma > 1)) :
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
def clearPatMemBlock(slot=9, segment=1, startVec=0, num1KBlocks=32, seed=0):
    rsrc = TesterBus.Resource("Slot" + str(slot))
    instr = rsrc.getInstrument()
    reg = TesterBus.Register()
    
    chanPerSeg = 64
    vecsPerChunk = 8
    
    if (segment == -1) :
        print()
        print("Memory clean-up done for all segments (Not supported at present)")
        print()
    
    else :
        segment_resource = 0
        if (segment == 1) :
            segment_resource = chanPerSeg * 0
        elif (segment == 2) :
            segment_resource = chanPerSeg * 1
        elif (segment == 3) :
            segment_resource = chanPerSeg * 2
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(segment_resource)+"]"))
        print("Resource : %d (%s)" % (segment_resource, "Slot"+str(slot)+"["+str(segment_resource)+"]"))
        # Step 1: compute the pointer to start loadAddr = startVec*vecsPerChunk
        loadAddr = startVec*vecsPerChunk
        # Step 2: write 1k vector block data using DMA
        data = [seed]*1024*vecsPerChunk
        for block in range(num1KBlocks) :
            reg.write(SEG1.STG.VMEM_DAT_P, loadAddr)
            reg.dmaWrite(SEG1.STG.VMEM_DAT, data)
            reg.write(SEG1.STG.VLC_CSR, SEG1.STG.VLC_CSR_FLUSH)
            loadAddr = loadAddr + len(data)
        print()
        print("Memory clean-up done for segment:", segment)
        print()

#--------------------------------------------------------------------------------------
def clearPatMem(slot=9, segment=1, startVec=0, numVec=32, seed=0):
    rsrc = TesterBus.Resource("Slot" + str(slot))
    instr = rsrc.getInstrument()
    reg = TesterBus.Register()
    
    chanPerSeg = 64
    chunkWordSize = 64
    chanPerWrd = 4
    vecsPerChunk = 8
    
    # Start/end on chunk boundries
    numChunks = int((numVec + vecsPerChunk - 1) // vecsPerChunk)
    startChunkVector = int(startVec/vecsPerChunk) * vecsPerChunk
    if (startVec != startChunkVector) :    # Since not starting at modulo vecsPerChunk, need to add another chunk
        numChunks = numChunks + 1
    loadAddr = (startChunkVector // vecsPerChunk) * chunkWordSize
    # print "numChunks=%d, startChunkVector=%d, loadAddr=%d" % (numChunks, startChunkVector, loadAddr)
    
    if (segment == -1) :
        segItr = rsrc.getSegmentRsrcIter()
        while (segItr.atEnd() == False) :
            reg.setResource(segItr.getResource())
            # Step 1: write the pointer to start loadAddr
            reg.write(SEG1.STG.VMEM_DAT_P, loadAddr)
            seedData = 0
            if (seed == 1) :
                seedData = loadAddr
            for chunk in range(numChunks) :
                # Step 2: write / clear chunkWordSize (64) word chunk of pattern memory
                for i in range(chunkWordSize) :
                    reg.write(SEG1.STG.VMEM_DAT, seedData)
                    if (seed == 1) :
                        seedData = seedData + 1
    
            reg.write(SEG1.STG.VLC_CSR, SEG1.STG.VLC_CSR_FLUSH)
            next(segItr)
        print()
        print("Memory clean-up done for all segments")
        print()
    
    else :
        segment_resource = 0
        if (segment == 1) :
            segment_resource = chanPerSeg * 0
        elif (segment == 2) :
            segment_resource = chanPerSeg * 1
        elif (segment == 3) :
            segment_resource = chanPerSeg * 2
        reg.setResource(TesterBus.Resource("Slot"+str(slot)+"["+str(segment_resource)+"]"))
        print("Resource : %d (%s)" % (segment_resource, "Slot"+str(slot)+"["+str(segment_resource)+"]"))
        # Step 1: write the pointer to start loadAddr
        reg.write(SEG1.STG.VMEM_DAT_P, loadAddr)
        seedData = 0
        if (seed == 1) :
            seedData = loadAddr
        for chunk in range(numChunks) :
            # Step 2: write / clear chunkWordSize (64) word chunk of pattern memory
            for i in range(chunkWordSize) :
                reg.write(SEG1.STG.VMEM_DAT, seedData)
                if (seed == 1) :
                    seedData = seedData + 1
        reg.write(SEG1.STG.VLC_CSR, SEG1.STG.VLC_CSR_FLUSH)
        print()
        print("Memory clean-up done for segment:", segment)
        print()


################################################
# MAIN:
def main():
    global slot
    global segment
    global startVec
    global numVec
    global debug
    global seed
    global dma

    #*****Process input arg before importing long setup items, such as runtime.
    if (processMyArgs()):  # help information
        print(usage)
        sys.exit()

    print()
    print("Command: ClearPatMem -slot=%d -seg=%d -start=%d -numVec=%d -dma=%d" % (slot, segment, startVec, numVec, dma))
    print()

    import CAP
    import time
    import InstrGeneric
    from InstrGeneric import TesterBus
    # phex = TesterBus.CAP.phex
    simMode = TesterBus.isSimMode()
    
    if (debug == 1):
        # See who we are connected to.
        print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))
        print()
    
    rsrc = TesterBus.Resource("Slot" + str(slot))
    instr = rsrc.getInstrument()
    if (debug == 1):
        # Display instrument information
        print("=======================================================")
        print(instr.display())
        print("=======================================================")
        # Display available buses on the instrument
        print("RegBus's=", instr.listRegisterBuss())
        print("=======================================================")
        print()
    reg = TesterBus.Register()
    
    if (dma == 1):
        clearPatMemBlock(slot=slot, segment=segment, startVec=startVec, num1KBlocks=numVec, seed=seed);
    else:
        clearPatMem(slot=slot, segment=segment, startVec=startVec, numVec=numVec, seed=seed);
    # --------------------------------------------------

if __name__ == '__main__':
    main()
