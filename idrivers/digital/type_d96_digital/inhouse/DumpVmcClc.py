#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0
more_args = []

#--------------------------------------------------------------------------------------
usage = """DumpDPinReg:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
"""

def processMyArgs():
    global slot
    global more_args
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): more_args.append(arg)
        elif (cmd == "-slot"): slot = int(asplit[1])
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: more_args.append(arg)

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
# phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

#--------------------------------------------------------------------------------------
def dump_clc_00(rdat, ptr) :
    stil_offs = (rdat[2] >> 2) & 0xfffffff
    df = rdat[2] & 3
    stil_tag = (rdat[1] >> 16) & 0xffff
    print(" CLC[%3d]   OFS:0x%08x, DF:%d, TAG:0x%04x, D: 0x%04x 0x%04x 0x%04x" % (ptr, stil_offs, df, stil_tag, rdat[1] & 0xffff, ((rdat[0] >> 16 ) & 0xffff),  rdat[0] &0xffff))

#--------------------------------------------------------------------------------------
def dump_clc_01(rdat, ptr) :
    vaddr = (rdat[2] >> 2) & 0xfffffff
    df = rdat[2] & 3
    ts = (rdat[1] >> 24) & 0xff
    fs = (rdat[1] >> 16) & 0xff
    print(" CLC[%3d] VADDR:0x%08x, DF:%d, TS:0x%02x, FS:0x%02x, D: 0x%04x 0x%04x 0x%04x" % (ptr, vaddr, df, ts, fs, rdat[1] &0xffff, ((rdat[0] >> 16 ) & 0xffff), rdat[0] & 0xffff))

#--------------------------------------------------------------------------------------
def dump_clc_1000(rdat, ptr) :
    df = (rdat[2] >> 26) & 3
    c_cnt = ((rdat[2] & 0xffff) << 16) | (rdat[1] >> 16) & 0xffff
    print(" CLC[%3d] DF:%d, CNT:%6d, D: 0x%04x 0x%04x 0x%04x" % (ptr, df, c_cnt, rdat[1] &0xffff, ((rdat[0] >> 16 ) & 0xffff), rdat[0] & 0xffff))

#--------------------------------------------------------------------------------------
def dump_clc_1001(rdat, ptr) :
    df = (rdat[2] >> 26) & 3
    o_addr = ((rdat[2] & 0xffff) << 16) | (rdat[1] >> 16) & 0xffff
    print(" CLC[%3d] DF:%d, OADDR:%6d, D: 0x%04x 0x%04x 0x%04x" % (ptr, df, o_addr, rdat[1] &0xffff, ((rdat[0] >> 16 ) & 0xffff), rdat[0] & 0xffff))

#--------------------------------------------------------------------------------------
def dump_clc_1111(rdat, ptr) :
    sequence_nr = (rdat[2] >> 16) & 0xff
    cxt_mode    = (rdat[2] >> 13) & 0x7
    epn         = (rdat[2] >>  9) & 0x7
    deser_site  = (rdat[2] >>  4) & 0x1F
    deser_id    = (rdat[2] >>  0) & 0xF
    print(" CLC[%3d] SEQ:%d, CXT: %d, EPN: %d, DESER_SITE: %d, DESER_ID: %d, CXT: %d, DESER DATA: 0x%04x 0x%04x" % (ptr, sequence_nr, cxt_mode, epn, deser_site, deser_id , rdat[1], ((rdat[0] >> 16 ) & 0xffff), rdat[0] & 0xffff))

#--------------------------------------------------------------------------------------
def dump_clc_1010(rdat, ptr) :
    failTag = (rdat[1] >> 30) & 0x1
    pins = ((rdat[1] & 0xFFFF) << 32) | (rdat[0] & 0xFFFFFFFF)
    cycle = (rdat[1] >> 16) & 0x3FFF
    vecAddr = rdat[2] & 0xFFFFFFF
    print(" CLC[%3d] Need inputs from Tim Alton for for break-up of fields" % (ptr))
    print(" CLC[%3d] fail: %d, pins: 0x%012x, cycle: %d, vecAddr: %d" % (ptr, failTag, pins, cycle, vecAddr))
        
#--------------------------------------------------------------------------------------
def dump_clc_1011(rdat, ptr) :
    print(" CLC[%3d] Need inputs from Tim Alton for for break-up of fields" % (ptr))
        
#--------------------------------------------------------------------------------------
def dump_clc_generic(rdat, ptr) :
    print(" CLC[%3d]   D2H:0x%04x, D2L:0x%04x, D1H:0x%04x, D1L: 0x%04x, D0H: 0x%04x, D0L: 0x%04x" % (ptr, (rdat[2] >> 16) & 0xffff,  rdat[2] & 0xffff, (rdat[1] >> 16) & 0xffff, rdat[1] & 0xffff, (rdat[0] >> 16) & 0xffff, rdat[0] & 0xffff))

#--------------------------------------------------------------------------------------
def dump_sigmap() :
    print("\nVMC_SIGNAL_ID: > 4096 means enable not set")
    rdat=[]
    dmdReg.write(0x10, 8) # Page: vmc0
    for ii in range(48) :
        rdat.append (dmdReg.read(0x801000 | (0x4 * ii)) ^ 0x1000) # VMC_SIGNAL_ID
    print(" VMC_SIGNAL_ID 0-47: ", rdat)

    rdat=[]
    dmdReg.write(0x10, 9) # Page: vmc1
    for ii in range(48) :
        rdat.append (dmdReg.read(0x801000 | (0x4 * ii))^ 0x1000) # VMC_SIGNAL_ID
    print(" VMC_SIGNAL_ID 48-95: ", rdat)

    print("\nVMC_SITE_ID: > 256  means enable not set")
    rdat=[]
    dmdReg.write(0x10, 8) # Page: vmc0
    for ii in range(48) :
        rdat.append (dmdReg.read(0x801100 | (0x4 * ii))^ 0x100) # VMC_SITE_ID
    print(" VMC_SITE_ID 0-47: ", rdat)

    rdat=[]
    dmdReg.write(0x10, 9) # Page: vmc1
    for ii in range(48) :
        rdat.append (dmdReg.read(0x801100 | (0x4 * ii))^ 0x100) # VMC_SITE_ID
    print(" VMC_SITE_ID 48-95: ", rdat)

#--------------------------------------------------------------------------------------
def dump_vld() :
    for vmc in range(2) :
        dmdReg.write(0x10, 8|vmc) # Page: vmc1
        print(" VMC[%d] VMC_VLD_CSR               0x%08x" % (vmc, abs(dmdReg.read(0x804014))))
        print(" VMC[%d] VMC_VLD_PTR               0x%08x" % (vmc, abs(dmdReg.read(0x804010))))
        print(" VMC[%d] VMC_VLD_COUNT_ACTUAL      0x%08x" % (vmc, abs(dmdReg.read(0x80401c))))
        print(" VMC[%d] VMC_VLD_COUNT_EXPECT      0x%08x" % (vmc, abs(dmdReg.read(0x804018))))
        print(" VMC[%d] VMC_VLD_BAD_HDR_COUNT     0x%08x" % (vmc, abs(dmdReg.read(0x804020))))
        print(" VMC[%d] VMC_VLD_BAD_HDR_1ST_ERR   0x%08x" % (vmc, abs(dmdReg.read(0x804028))))
        print(" VMC[%d] VMC_VLD_BAD_CRC16_COUNT   0x%08x" % (vmc, abs(dmdReg.read(0x804024))))
        print(" VMC[%d] VMC_VLD_BAD_CRC16_1ST_ERR 0x%08x" % (vmc, abs(dmdReg.read(0x80402c))))
        print(" VMC[%d] VMC_VLD_FINAL_CRC16       0x%08x" % (vmc, abs(dmdReg.read(0x804030))))
        print(" VMC[%d] VMC_VLD_FINAL_CRC32       0x%08x" % (vmc, abs(dmdReg.read(0x804034))))
        print(" ")

#--------------------------------------------------------------------------------------
def dump_stop_vec() :
    for vmc in range(2) :
        dmdReg.write(0x10, 8|vmc) # Page: vmc1
        print(" [%d] VMC_VLC_STOP_VECTOR_0 " % vmc, end=' ')
        for ii in range(7) :
            print(" [%d] 0x%08x" % (vmc, abs(dmdReg.read(0x804060 | (ii<<2)))))

#--------------------------------------------------------------------------------------
def dump_vgen() :
    for vmc in range(2):
        dmdReg.write(0x10, 8|vmc) # Page: vmc1
        print(" [%d] VMC_FW_REV                  0x%08x" % (vmc, abs(dmdReg.read(0x800004))))
        print(" [%d] VMC_PVC_RUN_PTR (Start)     0x%08x" % (vmc, abs(dmdReg.read(0x802010))))
        print(" [%d] VMC_PVC_RUN_BASE            0x%08x" % (vmc, abs(dmdReg.read(0x802014))))
        print(" [%d] VMC_VGEN_CSR                0x%08x" % (vmc, abs(dmdReg.read(0x802000))))
        print(" [%d] VMC_VGEN_STAT               0x%08x" % (vmc, abs(dmdReg.read(0x80200C))))
        print(" [%d] VMC_STAT_FLAG               0x%08x" % (vmc, abs(dmdReg.read(0x805400))))
        print(" [%d] VMC_VGEN_CACHE_STATS        0x%08x" % (vmc, abs(dmdReg.read(0x802004))))
        print(" [%d] VMC_SEQ_CURR_IPTR (Current) 0x%08x" % (vmc, abs(dmdReg.read(0x80201c))))
        print(" [%d] VMC_SEQ_GOTO_PTR_4          0x%08x" % (vmc, abs(dmdReg.read(0x802050))))
        print(" [%d] VMC_SEQ_GOTO_PTR_5          0x%08x" % (vmc, abs(dmdReg.read(0x802054))))
        print(" [%d] VMC_SEQ_GOTO_PTR_6          0x%08x" % (vmc, abs(dmdReg.read(0x802058))))
        print(" [%d] VMC_SEQ_GOTO_PTR_7          0x%08x" % (vmc, abs(dmdReg.read(0x80205c))))
        print(" [%d] VMC_FCC_TSTCA (Count A)     0x%08x" % (vmc, abs(dmdReg.read(0x802110))))
        print(" [%d] VMC_FCC_TSTCB (Count B)     0x%08x" % (vmc, abs(dmdReg.read(0x802114))))
        print(" [%d] VMC_FCC_CSR                 0x%08x" % (vmc, abs(dmdReg.read(0x802104))))
        print(" [%d] VMC_FUNC_CSR                0x%08x" % (vmc, abs(dmdReg.read(0x802100))))
        print(" [%d] VMC_FCC_IFC                 0x%08x" % (vmc, abs(dmdReg.read(0x802108))))
        print(" [%d] VMC_CGEN_CSR                0x%08x" % (vmc, abs(dmdReg.read(0x805200))))
        print(" [%d] VMC_CSC_PTR                 0x%08x" % (vmc, abs(dmdReg.read(0x805100))))
        print(" [%d] VMC_CGEN_ARM_ADDR           0x%08x" % (vmc, abs(dmdReg.read(0x805234))))
        print(" [%d] VMC_CAPTURE_COUNT           0x%08x" % (vmc, abs(dmdReg.read(0x805204))))
        print(" [%d] VMC_CAPTURE_COUNT_FC        0x%08x" % (vmc, abs(dmdReg.read(0x80520C))))
        print(" [%d] VMC_CGEN_INPUT_FILTER_CSR   0x%08x" % (vmc, abs(dmdReg.read(0x805230))))
        print(" [%d] Current - Start           = %d"     % (vmc, abs(dmdReg.read(0x80201c)) - abs(dmdReg.read(0x802010)) + 1))



################################################
# MAIN:

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()
## print "======================================================="
## print instr.display()
## print "  RegBus's=",instr.listRegisterBuss()
print()

dmdReg = TesterBus.Register()
dmdReg.setRegisterBus(instr.getRegisterBus("DmdBus"))

active_page = dmdReg.read(0x10) # save the active page

if "-sig" in more_args :
    dump_sigmap()
elif "-vld" in more_args :
    dump_vld()  
elif "-vgen" in more_args :
    dump_vgen()         
else :

##     print "============ Read BI_PAGE ==========="
##     print phex(dmdReg.read(0x10))
##     print "============ Write BI_PAGE to OMNI-0 ==========="
##     dmdReg.write(0x10, 0x0)
##     print "============ Write BI_PAGE to OMNI-1 ==========="
##     dmdReg.write(0x10, 0x1)

    for vmc in range(2):
        print()
        print("============ VMC[%d] ============" % vmc)
        dmdReg.write(0x10, 8|vmc) # Page: vmc1

##              rd = dmdReg.read(0x8050200) # VMC_CLC_CSR
##              if rd & 0x3000000 :
##                      print "  CLC State Machine Busy",
##                      ii = 20
##                      while ii :
##                              rd = dmdReg.read(0x8050200) # VMC_CLC_CSR
##                              if rd & 0x3000000 :
##                                      print " ", ii,
##                                      ii -= 1
##                              else :
##                                      break
##                      if ii == 0 :
##                              print "    Timeout\n\n"
##                              #exit()
##                      dmdReg.write(0x805020, 0x8000) # VMC_CLC_CSR reset

        dmdReg.write(0x805020, 0x83) # VMC_CLC_CSR auto fetch , flush on
        ptr_csc = dmdReg.read(0x805100) # Read the VMC_CSC_PTR
        print("After capture ptr_csc = ", ptr_csc)    # 2306
        cap_count = dmdReg.read(0x805204) # Read the VMC_CAPTURE_COUNT
        print("      cap_count       = ", cap_count)
        start_cap_addr = ptr_csc - cap_count
        dmdReg.write(0x805000, start_cap_addr) # VMC_CLC_PTR to 0

        for ptr in range(cap_count) :
            rdat = list(range(3))
            for ii in range (3) :
                rdat[ii] = dmdReg.read(0x805040 | (0x4 * ii)) # VMC_CLC_DIRECT_ACCESS

##             print ">>>>> rdat[2] = %s, rdat[1] = %s, rdat[0] = %s <<<<" % (phex(rdat[2]), phex(rdat[1]), phex(rdat[0]))
            if (rdat[2] >> 30) & 0x3 == 0 :
                dump_clc_00(rdat, ptr + start_cap_addr)
            elif (rdat[2] >> 30) & 0x3 == 1 :
                dump_clc_01(rdat, ptr + start_cap_addr)
            elif (rdat[2] >> 28) & 0xF == 0x8 :
                dump_clc_1000(rdat, ptr + start_cap_addr)
            elif (rdat[2] >> 28) & 0xF == 0x9 :
                dump_clc_1001(rdat, ptr + start_cap_addr)
            elif (rdat[2] >> 28) & 0xF == 0xF :
                dump_clc_1111(rdat, ptr + start_cap_addr)
            elif (rdat[2] >> 28) & 0xF == 0xA :
                dump_clc_1010(rdat, ptr + start_cap_addr)
            elif (rdat[2] >> 28) & 0xF == 0xB :
                dump_clc_1011(rdat, ptr + start_cap_addr)
            else :
                dump_clc_generic(rdat, ptr + start_cap_addr)

            dmdReg.write(0x805020, 0x400) # VMC_CLC_CSR inc ptr


dmdReg.write(0x10, active_page) # restore the active page
