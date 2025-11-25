#!/usr/bin/python3
from ..generic.utils import mem32
from .regfile import regfile
from .tbus import PRISM

################################################################################
# mem
################################################################################

################################################################################

class MEMDAT(mem32):

    def __init__(self, pin):
        super(MEMDAT, self).__init__(size = 1024)
        self.pin=pin

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.MEMDAT_P, addr)
        return  reg.read(PRISM.MEMDAT, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.MEMDAT_P, addr)
        reg.write(PRISM.MEMDAT, data)

################################################################################

class DSPDAT(mem32):

    def __init__(self, pin):
        super(DSPDAT, self).__init__(size = 1024)
        self.pin=pin

    def read(self, addr = 0, num = 256):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.DSPDAT_P, addr)
        return  reg.read(PRISM.DSPDAT, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.DSPDAT_P, addr)
        reg.write(PRISM.DSPDAT, data)

################################################################################

class SRC_TONE_SEQ(mem32):

    def __init__(self, pin):
        super(SRC_TONE_SEQ, self).__init__(size = 512)
        self.pin=pin

    def read(self, addr = 0, num = 128):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_TONE_SEQ_P, addr)
        return  reg.read(PRISM.SRC_TONE_SEQ, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_TONE_SEQ_P, addr)
        reg.write(PRISM.SRC_TONE_SEQ, data)

################################################################################
