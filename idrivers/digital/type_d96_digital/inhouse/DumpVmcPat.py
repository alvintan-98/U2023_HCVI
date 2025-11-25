#!/usr/bin/python3
import os, sys
sys.path.append(os.getenv("LATEST_BUILD")+"/python")

global1 = 0
global2 = 0
slot = 0
pat_st = 0
pat_sp = 21

#--------------------------------------------------------------------------------------
usage = """DumpDPinReg:

Optional Parameters:
    -slot=n  : Slot to display, default = 0
    -start=n : Pattern start address, default = 0
    -stop=n  : Pattern stop  address, default = 21
"""

def processMyArgs():
    global slot
    global pat_st
    global pat_sp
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
        elif (cmd == "-start"): pat_st = int(asplit[1])
        elif (cmd == "-stop"): pat_sp = int(asplit[1])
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
def phex_48 (d) :
    if d < 0 :
        nval = -int(d)
        nval ^= 0xffffffffffff
        nval += 1
        mstr = "0x%012x" % nval
        return (mstr)
    else :
        mstr = "0x%012x" % d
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
#phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

################################################
# MAIN:

rsrc  = TesterBus.Resource("Slot"+str(slot))
instr = rsrc.getInstrument()
## print "======================================================="
## print instr.display()
## print "  RegBus's=",instr.listRegisterBuss()
## print

dmdReg = TesterBus.Register()
dmdReg.setRegisterBus(instr.getRegisterBus("DmdBus"))

print("============ Read VMC_SCAN_RUN_PTR ===========")
print("Scan vector start addr =", dmdReg.read(0x83110))

active_page = dmdReg.read(0x10) # save the active page
## print "============ Read BI_PAGE ==========="
## print phex(dmdReg.read(0x10))

vmc = 0x800000
st_addr = pat_st
print("============ Write BI_PAGE to VMC-0,1 ===========")
dmdReg.write(0x10, 0xb) # vmc0, vmc1
print("============ Write VMC_VLD_PTR to %d ===========" % st_addr)
dmdReg.write(0x4010 |vmc, st_addr) # VMC_VLD_PTR

print("%92s%s" % ("", "----------------------------------------------------------  ----------------------------------------------------------"))
print("%92s%s" % ("", "            111111  11112222  22222233  33333333  44444444  44555555  55556666  66666677  77777777  88888888  88999999"))
print("%92s%s" % ("", "01234567  89012345  67890123  45678901  23456789  01234567  89012345  67890123  45678901  23456789  01234567  89012345"))
print("%92s%s" % ("", "--------  --------  --------  --------  --------  --------  --------  --------  --------  --------  --------  --------"))

cur_pat_addr = pat_st
while cur_pat_addr < pat_sp :
    rdat_0 = list(range(7))
    rdat_1 = list(range(7))

    dmdReg.write(0x10, 0x8) # vmc0
    for ii in range (7) :
        rdat_0[ii] = dmdReg.read(vmc| 0x4040 | (ii<<2)) # VMC_VLC_DIRECT_ACCESS

    dmdReg.write(0x10, 0x9) # vmc1
    for ii in range (7) :
        rdat_1[ii] = dmdReg.read(vmc| 0x4040 | (ii<<2)) # VMC_VLC_DIRECT_ACCESS

    fs = rdat_0[0] & 0xff                     # D7:0   - Format Set (8-bit)
    ts = (rdat_0[0] >> 8) & 0xff              # D15:8  - Time Set (8-bit)
    tag = (rdat_0[0] >> 16) & 0xffff          # D31:16 - Tag (16-bit)
    parm = rdat_0[1]                          # D63:32 - Parameter Field (32-bit)
    instr0 = rdat_0[2] & 0xff                 # D71-64 - Instruction (8-bit) [  Spare,  FC_End,  FC_Start,   DC_End,  DC_Start,   IFail,  Scope, StoreVec]
    opc = (rdat_0[2]>>8) & 0x1f               # D76-72 - OpCode (5-bit) (e.g, 1 = RPT, 8 = JMP, 0x18 = SetFlag, 0x19 = ClearFlag, 0x1F = Exit to OMNI)
    cond = (rdat_0[2]>>13) & 0x7              # D79:77 - Cond (3-bits) (0 = Uncond, 1 = resume, 2 = not KA, 3 = SF, 4 = PF, 5 = CGSF, 6 = TimeOut, 7 = Eval)

    fs_1 = rdat_1[0] & 0xff                     # D7:0   - Format Set (8-bit)
    ts_1 = (rdat_1[0] >> 8) & 0xff              # D15:8  - Time Set (8-bit)
    tag_1 = (rdat_1[0] >> 16) & 0xffff          # D31:16 - Tag (16-bit)
    parm_1 = rdat_1[1]                          # D63:32 - Parameter Field (32-bit)
    instr0_1 = rdat_1[2] & 0xff                 # D71-64 - Instruction (8-bit) [  Spare,  FC_End,  FC_Start,   DC_End,  DC_Start,   IFail,  Scope, StoreVec]
    opc_1 = (rdat_1[2]>>8) & 0x1f               # D76-72 - OpCode (5-bit) (e.g, 1 = RPT, 8 = JMP, 0x18 = SetFlag, 0x19 = ClearFlag, 0x1F = Exit to OMNI)
    cond_1 = (rdat_1[2]>>13) & 0x7              # D79:77 - Cond (3-bits) (0 = Uncond, 1 = resume, 2 = not KA, 3 = SF, 4 = PF, 5 = CGSF, 6 = TimeOut, 7 = Eval)

##     for ii in xrange (7) :
##         print "rdat_0[%d]: %s, " % (ii, phex(rdat_0[ii])),
##     print
##     for ii in xrange (7) :
##         print "rdat_1[%d]: %s, " % (ii, phex(rdat_1[ii])),
##     print

    va_0 = (((rdat_0[2]) >> 16) & 0x0000ffff) | ((rdat_0[3]) << 16)
    vb_0 = (((rdat_0[4]) >>  0) & 0xffffffff) | (((rdat_0[5]) & 0xffff) << 32)
    vc_0 = (((rdat_0[5]) >> 16) & 0x0000ffff) | ((rdat_0[6]) << 16)
##     print "va_0 = %s, vb_0 = %s, vc_0 = %s" % (phex_48(va_0), phex_48(vb_0), phex_48(vc_0))

    va_1 = (((rdat_1[2]) >> 16) & 0x0000ffff) | ((rdat_1[3]) << 16)
    vb_1 = (((rdat_1[4]) >>  0) & 0xffffffff) | (((rdat_1[5]) & 0xffff) << 32)
    vc_1 = (((rdat_1[5]) >> 16) & 0x0000ffff) | ((rdat_1[6]) << 16)
##     print "va_1 = %s, vb_1 = %s, vc_1 = %s" % (phex_48(va_1), phex_48(vb_1), phex_48(vc_1))

    vec = list(range(96))
    # fill in TCH 0 to 47 data
    for xx in range(48) :
        vec[xx +  0] = ((va_0 >> xx) & 0x1)  |  (((vb_0 >> xx) & 0x1) << 1) | (((vc_0 >> xx) & 0x1) << 2)
    # fill in TCH 48 to 95 data
    for xx in range(48) :
        vec[xx + 48] = ((va_1 >> xx) & 0x1)  |  (((vb_1 >> xx) & 0x1) << 1) | (((vc_1 >> xx) & 0x1) << 2)

    # Build pstr with all the pins (TCH-0 on LHS to TCH-95 on RHS), separated every 8 TCH
    pstr = "   VEC:"
    for xx in range(96) :
        if xx % 8 == 0 :
            pstr =pstr + "  "
        pstr = pstr + str(vec[xx])

    print("[%5d] cnd: 0x%01x opc: 0x%02x  i: 0x%02x   p: %s  t: 0x%04x  ts: 0x%02x  fs: 0x%02x" % (cur_pat_addr, cond, opc, instr0, phex(parm), tag, ts, fs), end=' ')
    print(pstr)

    # Check both VMC have same non-vector data (uInstr, TSet, FSet, ...)
    if ((fs_1 != fs) or (ts_1 != ts) or (tag_1 != tag) or (parm_1 != parm) or (instr0_1 != instr0) or (opc_1 != opc) or (cond_1 != cond)) :
        print(">>>>VMC-1 has different non-vector data as compared to VMC-0<<<<")
        print("[%5d] cnd: 0x%01x opc: 0x%02x  i: 0x%02x   p: %s  t: 0x%04x  ts: 0x%02x  fs: 0x%02x" % (cur_pat_addr, cond_1, opc_1, instr0_1, phex(parm_1), tag_1, ts_1, fs_1), end=' ')

    dmdReg.write(0x10, 0xB) # vmc0, vmc1
    dmdReg.write(vmc|0x4080, 0x400) # VMC_VLC_CSR inc ptr
    cur_pat_addr += 1


dmdReg.write(0x10, 0x8) # vmc0
print("============ After dump VMC_VLD_PTR [VMC0] = %d ===========" % dmdReg.read(0x4010 |vmc)) # VMC_VLD_PTR
dmdReg.write(0x10, 0x9) # vmc0
print("============ After dump VMC_VLD_PTR [VMC1] = %d ===========" % dmdReg.read(0x4010 |vmc)) # VMC_VLD_PTR
dmdReg.write(0x10, active_page) # restore the active page
