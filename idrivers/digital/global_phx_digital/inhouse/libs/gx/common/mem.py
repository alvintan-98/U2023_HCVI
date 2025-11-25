#!/usr/bin/python3
import sys, os
from  libs.generic.utils import mem32
from  libs.gx.common.regfile import regfile
from  libs.gx.common.tbus import STG

################################################################################
#  mem

#-------------------------------------------------------------------------------
# pattern (sodimm) memory
class PatMem(mem32):

    def __init__(self, slot, seg):
        super(PatMem, self).__init__()

        self.slot = slot
        self.seg = seg


    def read(self, addr = 0, num = 256):
        """ Reads data from SO-DIMM (pattern) memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.VMEM_DAT_P, addr)
        data = reg.read(STG.VMEM_DAT, num)
        return data

    def write(self, addr = 0, data = []):
        """ Writes Data into SO-DIMM (pattern) memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.VMEM_DAT_P, addr)
        reg.write(STG.VMEM_DAT, data)
        reg.poke(STG.VLC_CSR, STG.VLC_CSR_FLUSH)

################################################################################
#
class PatCacheMem(mem32):

    def __init__(self, slot, seg):
        super(PatCacheMem, self).__init__()

        self.slot = slot
        self.seg = seg

    def read(self, addr = 0, num = 256):
        """ Reads data from PatCache (PVPC) memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.PVPC_MEM_P, addr & STG.PVPC_MEM_P_ADR)
        data = reg.read(STG.PVPC_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        """ Writes Data PatCache (PVPC) memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.PVPC_MEM_P, addr & STG.PVPC_MEM_P_ADR)
        reg.write(STG.PVPC_MEM, data)

PvpcMem = PatCacheMem

################################################################################
#
class KapMem(mem32):

    def __init__(self, slot, seg):
        super(KapMem, self).__init__()

        self.slot = slot
        self.seg = seg

    def read(self, addr = 0, num = 256):
        """ Reads data from KAP memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.KAP_MEM_P, addr & STG.KAP_MEM_P_ADR)
        data = reg.read(STG.KAP_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        """ Writes Data KAP memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.KAP_MEM_P, addr & STG.KAP_MEM_P_ADR)
        reg.write(STG.KAP_MEM, data)


################################################################################
#
class PatSelectMem(mem32):

    def __init__(self, slot, seg, pin):
        super(PatSelectMem, self).__init__()

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        """ Reads data from PatCache (PVPC) memory"""
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(STG.PAT_SEL_P, addr & STG.PAT_SEL_P_ADR)
        data = reg.read(STG.PAT_SEL, num)
        return data

    def write(self, addr = 0, data = []):
        """ Writes Data PatCache (PVPC) memory"""
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(STG.PAT_SEL_P, addr & STG.PAT_SEL_P_ADR)
        reg.write(STG.PAT_SEL, data)

################################################################################
#
class MspgMem(mem32):

    def __init__(self, slot, seg):
        super(MspgMem, self).__init__()

        self.slot = slot
        self.seg = seg

    def read(self, addr = 0, num = 256):
        """ Reads data from MspgCache (MSPC) memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.MSP_MEM_P, addr & STG.MSP_MEM_P_ADR)
        data = reg.read(STG.MSP_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        """ Writes Data MspgCache (MSPC) memory"""
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.MSP_MEM_P, addr & STG.MSP_MEM_P_ADR)
        reg.write(STG.MSP_MEM, data)

################################################################################
#
class CaptMem(mem32):

    def __init__(self, slot, seg):
        super(CaptMem, self).__init__()

        self.slot = slot
        self.seg = seg

    def read(self, addr = 0, num = 256):
        "Read Capture Mode 0 (RAW)"
        self.flush()
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.CLC_CSR, STG.CLC_CSR_MODE_WE | (0 << STG.CLC_CSR_MODE_OFFSET));
        reg.poke(STG.CLC_DAT_P, addr)
        data = reg.read(STG.CLC_DAT, num)
        return data

    def write(self, addr = 0, data = []):
        "Write data into Capture Memory"
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.CLC_DAT_P, addr)
        reg.write(STG.CLC_DAT, data)
        reg.poke(STG.CLC_CSR, STG.CLC_CSR_FLUSH_NOW)  # flush buffer to SODIMM

    def flush(self):
        "Flush of Capture Memory"
        reg = regfile(slot = self.slot, seg = self.seg)
        maxCycles = reg.peek(STG.CGEN_LEN) // 2;
        capturedCycles = ((reg.peek(STG.CSC_PTR) & STG.CSC_PTR_ADR) + 1) // 2;

        if maxCycles > capturedCycles and (capturedCycles & 0x1FF) != 0:
            print("Flushing capture memory  ... ")
            reg.poke(STG.CSC_CSR, STG.CSC_CSR_FLUSH_NOW)

################################################################################
#
class ClcMap(mem32):
    def __init__(self, slot, seg):
        super(ClcMap, self).__init__(size = 64)

        self.slot = slot
        self.seg = seg

    def read(self, addr = 0, num = 256):
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.CLC_MAP_P, STG.CLC_MAP_P_BITN_WE | addr)
        data = reg.read(STG.CLC_MAP, min(128 - addr, num))
        return data

    def write(self, addr = 0, data = [x for x in range(64)]):
        for i in range(len(data)):
            data[i] |= 0x80
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.CLC_MAP_P, STG.CLC_MAP_P_BITN_WE | addr)
        reg.write(STG.CLC_MAP, data)


################################################################################
#
class RspMem(mem32):

    def __init__(self, slot, seg, unit):
        super(RspMem, self).__init__(size = 256 * 8)

        self.slot = slot
        self.seg = seg
        self.unit = unit

    def read(self, addr = 0, num = 256):
        reg = regfile(self.slot, self.seg, self.unit * 8)
        reg.poke(STG.RSP_MEM_P, addr)
        return reg.read(STG.RSP_MEM, num)

    def write(self, unit = 0, addr = 0, data = []):
        reg = regfile(self.slot, self.seg, self.unit * 8)
        reg.poke(STG.RSP_MEM_P, addr)
        reg.write(STG.RSP_MEM, data)

################################################################################
#
class MuxMem(mem32):
    def __init__(self, slot, seg):
        super(MuxMem, self).__init__(size = 64)

        self.slot = slot
        self.seg = seg

    def write(self, addr = 0, data = []):
        for pin in range (len(data)):
            regfile(slot = self.slot, seg = self.seg, pin = addr + pin).poke(STG.DAT_SEL_CFG, data[pin])

    def peek(self, pin = 0):
        return regfile(slot = self.slot, seg = self.seg, pin = pin).peek(STG.DAT_SEL_CFG)

    def read(self, addr = 0, num = 64):
        data = [0] * 64
        for pin in range (64):
            val = regfile(slot = self.slot, seg = self.seg, pin = pin).peek(STG.DAT_SEL_CFG)
            moduleNo = (val & STG.DAT_SEL_CFG_DSPG) >> STG.DAT_SEL_CFG_DSPG_OFFSET
            channelNo = (val & STG.DAT_SEL_CFG_DSPC) >> STG.DAT_SEL_CFG_DSPC_OFFSET
            data[pin] = val;
        return data[addr:addr + num]

################################################################################
#
class TgFmtMem(mem32):

    def __init__(self, slot, seg, pin):
        super(TgFmtMem, self).__init__()

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(STG.TG_FMT_P, addr & STG.TG_FMT_P_ADR)
        data = reg.read(STG.TG_FMT, num)
        return data

    def write(self, addr = 0, data = []):
        reg = regfile(slot = self.slot, seg = self.seg, pin = self.pin)
        reg.poke(STG.TG_FMT_P, addr & STG.TG_FMT_P_ADR)
        reg.write(STG.TG_FMT, data)


################################################################################
#
class HistPatDat(mem32):

    def __init__(self, slot, seg):
        super(HistPatDat, self).__init__()

        self.slot = slot
        self.seg = seg

    def read(self, addr = 0, num = 256):
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.HIST_PATDAT_P, addr & STG.HIST_PATDAT_P_ADR)
        data = reg.read(STG.TG_FMT, num)
        return data

    def write(self, addr = 0, data = []):
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(STG.HIST_PATDAT_P, addr & STG.HIST_PATDAT_P_ADR)
        reg.write(STG.HIST_PATDAT, data)


