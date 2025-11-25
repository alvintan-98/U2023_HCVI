#!/usr/bin/python3
import sys, os
from  ..generic.utils import mem32
from  .regfile import regfile
from  .tbus import CHEZ

################################################################################
#  mem

#-------------------------------------------------------------------------------
# 
################################################################################
# 

class CMEM(mem32):

    def __init__(self, slot, seg):
        super(CMEM, self).__init__(size = 4096 * 3)

        self.slot = slot
        self.seg = seg

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(CHEZ.BD_CMD_MEM_P, addr)
        data = reg.read(CHEZ.BD_CMD_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg)
        reg.poke(CHEZ.BD_CMD_MEM_P, addr)
        reg.write(CHEZ.BD_CMD_MEM, data)

################################################################################
# 
class ICAL(mem32):

    def __init__(self, slot, seg, pin):
        super(ICAL, self).__init__(size = 8)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 8):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_ICAL_P, addr)
        data = reg.read(CHEZ.BD_ICAL, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_ICAL_P, addr)
        reg.write(CHEZ.BD_ICAL, data)

class DCAL(mem32):

    def __init__(self, slot, seg, pin):
        super(DCAL, self).__init__(size = 8)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 8):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_DCAL_P, addr)
        data = reg.read(CHEZ.BD_DCAL, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_DCAL_P, addr)
        reg.write(CHEZ.BD_DCAL, data)


class SMEM(mem32):

    def __init__(self, slot, seg, pin ):
        super(SMEM, self).__init__(size=1024*3)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_SAMP_MEM_P, addr)
        data = reg.read(CHEZ.BD_SAMP_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_SAMP_MEM_P, addr)
        reg.write(CHEZ.BD_SAMP_MEM, data)

class HMEM(mem32):

    def __init__(self, slot, seg, pin ):
        super(HMEM, self).__init__(size=1024*4)

        self.slot = slot
        self.seg = seg
        self.pin = pin

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_HIST_MEM_P, addr)
        data = reg.read(CHEZ.BD_HIST_MEM, num)
        return data

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(slot = self.slot, seg = self.seg, pin=self.pin)
        reg.poke(CHEZ.BD_HIST_MEM_P, addr)
        reg.write(CHEZ.BD_HIST_MEM, data)
