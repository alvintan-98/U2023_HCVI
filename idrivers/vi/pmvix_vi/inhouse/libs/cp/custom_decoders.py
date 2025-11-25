#!/usr/bin/python3
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa, feng, scale

##################################################################################
###
##class DIG_DAC_STIME:

##    @staticmethod
##    def description():
##        feng_lsb = 'Lsb={}'.format(feng(PRISM.DIG_DAC_STIME_VAL_LSB, '{0:8.4f}', 'S'))
##        return ['%4s%13s%16s' % ('VAL', 'Time', feng_lsb),'%5s%13s' % ('---', '------------')]

##    @staticmethod
##    def decode(DIG_DAC_STIME):

##        FIELD_VAL = (DIG_DAC_STIME & PRISM.DIG_DAC_STIME_VAL) >> PRISM.DIG_DAC_STIME_VAL_OFFSET
##        stime = scale(FIELD_VAL, a0 = 0, a1 = PRISM.DIG_DAC_STIME_VAL_LSB, q = 13)

##        return ['%4s%13s' % (ltoa(FIELD_VAL)[-3:], feng(stime, '{0:8.4f}', 'S'))]

##registry['decoders']['custom']['DIG_DAC_STIME']         = DIG_DAC_STIME.description, DIG_DAC_STIME.decode

################################################################################
#
