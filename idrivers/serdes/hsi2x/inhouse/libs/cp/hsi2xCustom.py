#!/usr/bin/python3
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import ltoa, feng, scale, mem32, dump, rdict
from  .params import Params
from  .regfile import regfile
from  .tbus import HSI2x, isSim
from  .pins import Pins
from  .parser import dispatch

################################################################################
#
class ADC_MEAS:

    @staticmethod
    def description():
        return ['%6s%13s' % ('DAT', 'FloatVal'),'%6s%13s' % ('-----', '------------')]

    @staticmethod
    def decode(ADC_MEAS):

        FIELD_DAT = (ADC_MEAS & HSI2x.ADC_MEAS_DAT) >> HSI2x.ADC_MEAS_DAT_OFFSET
        floatVal = scale(FIELD_DAT, a0 = 0, a1 = HSI2x.ADC_MEAS_DAT_LSB_arr[0], q = 18)
        MVMI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_MVMI) >> HSI2x.PMU_CFG_MVMI_OFFSET
        if MVMI != 0:
            MIRANGE =  (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_SEL_MI_0_4) >> HSI2x.PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET
            floatVal = scale(FIELD_DAT, a0 = 0, a1 = HSI2x.ADC_MEAS_DAT_LSB_arr[MIRANGE+1], q = 18)

        return ['%6s%13s' % (ltoa(FIELD_DAT)[-5:], feng(floatVal, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['ADC_MEAS']      = ADC_MEAS.description, ADC_MEAS.decode

################################################################################
#
class CM_DAC_COR:

    @staticmethod
    def description():
        return ['%8s%5s%13s' % ('UNF_OVF', 'VAL', 'FloatVal'),'%8s%5s%13s' % ('-------', '----', '------------')]

    @staticmethod
    def decode(CM_DAC_COR):

        FIELD_UNF_OVF = (CM_DAC_COR & HSI2x.CM_DAC_COR_UNF_OVF) >> HSI2x.CM_DAC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (CM_DAC_COR & HSI2x.CM_DAC_COR_VAL) >> HSI2x.CM_DAC_COR_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.CM_DAC_COR_VAL_LSB, q = HSI2x.CM_DAC_COR_VAL_SIGN)

        return ['%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:], feng(floatVal, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['CM_DAC_COR']      = CM_DAC_COR.description, CM_DAC_COR.decode

################################################################################
#
class CM_DAC_REF:

    @staticmethod
    def description():
        return ['%5s%13s' % ('VAL', 'Voltage'),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(CM_DAC_REF):

        FIELD_VAL = (CM_DAC_REF & HSI2x.CM_DAC_REF_VAL) >> HSI2x.CM_DAC_REF_VAL_OFFSET
        voltage = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.CM_DAC_REF_VAL_LSB, q = HSI2x.CM_DAC_REF_VAL_SIGN)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(voltage, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['CM_DAC_REF']      = CM_DAC_REF.description, CM_DAC_REF.decode

################################################################################
#
class CM_DAC_STIME:

    @staticmethod
    def description():
        return ['%5s%13s' % ('VAL', 'Time'),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(CM_DAC_STIME):

        FIELD_VAL = (CM_DAC_STIME & HSI2x.CM_DAC_STIME_VAL) >> HSI2x.CM_DAC_STIME_VAL_OFFSET
        stime = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.CM_DAC_STIME_VAL_LSB, q = 10, signed=False)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(stime, '{0:8.4f}', 'S'))]

registry['decoders']['custom']['CM_DAC_STIME']           = CM_DAC_STIME.description, CM_DAC_STIME.decode

################################################################################
#
class PMU_IC_COR:

    @staticmethod
    def description():
        return ['%8s%4s%13s' % ('UNF_OVF', 'VAL', 'FloatVal'),'%8s%4s%13s' % ('-------', '---', '------------')]

    @staticmethod
    def decodex(PMU_IC_COR, reg):

        FIELD_UNF_OVF = (PMU_IC_COR & HSI2x.PMU_IC_COR_UNF_OVF) >> HSI2x.PMU_IC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_IC_COR & HSI2x.PMU_IC_COR_VAL) >> HSI2x.PMU_IC_COR_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_IC_COR_VAL_LSB, q = 8, signed=False)
        FVFI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_FVFI) >> HSI2x.PMU_CFG_FVFI_OFFSET
        if FVFI != 0:
            FIRANGE =  (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_IM) >> HSI2x.PE_CH_ANALOG_CTL_IM_OFFSET
            floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_IC_COR_VAL_LSB_arr[FIRANGE], q = 8, signed=False)
 
        return ['%8s%4s%13s' % (ltoa(FIELD_UNF_OVF)[-1:], ltoa(FIELD_VAL)[-2:], feng(floatVal, '{0:8.4f}', 'A'))]

registry['decoders']['complex']['PMU_IC_COR']      = PMU_IC_COR.description, PMU_IC_COR.decodex

################################################################################
#
class PMU_IC_REF:

    @staticmethod
    def description():
        return ['%4s%13s' % ('VAL', 'FloatVal'),'%4s%13s' % ('---', '------------')]

    @staticmethod
    def decodex(PMU_IC_REF, reg):

        FIELD_VAL = (PMU_IC_REF & HSI2x.PMU_IC_REF_VAL) >> HSI2x.PMU_IC_REF_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_IC_REF_VAL_LSB, q = 8, signed=False)
        FVFI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_FVFI) >> HSI2x.PMU_CFG_FVFI_OFFSET
        if FVFI != 0:
            FIRANGE =  (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_IM) >> HSI2x.PE_CH_ANALOG_CTL_IM_OFFSET
            floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_IC_REF_VAL_LSB_arr[FIRANGE], q = 8, signed=False)
 
        return ['%4s%13s' % (ltoa(FIELD_VAL)[-2:], feng(floatVal, '{0:8.4f}', 'A'))]

registry['decoders']['complex']['PMU_IC_REF']      = PMU_IC_REF.description, PMU_IC_REF.decodex

################################################################################
#
class PMU_FI_COR:

    @staticmethod
    def description():
        return ['%8s%5s%13s' % ('UNF_OVF', 'VAL', 'FloatVal'),'%8s%5s%13s' % ('-------', '----', '------------')]

    @staticmethod
    def decodex(PMU_FI_COR, reg):

        FIELD_UNF_OVF = (PMU_FI_COR & HSI2x.PMU_FI_COR_UNF_OVF) >> HSI2x.PMU_FI_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_FI_COR & HSI2x.PMU_FI_COR_VAL) >> HSI2x.PMU_FI_COR_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FI_COR_VAL_LSB, q = 16, signed=False)
        FVFI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_FVFI) >> HSI2x.PMU_CFG_FVFI_OFFSET
        if FVFI != 0:
            FIRANGE =  (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_IM) >> HSI2x.PE_CH_ANALOG_CTL_IM_OFFSET
            offset = 26128 * HSI2x.PMU_FI_COR_VAL_LSB_arr[FIRANGE]  # 0x6610 * LSB
            floatVal = offset + scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FI_COR_VAL_LSB_arr[FIRANGE], q = 16, signed=False)

        return ['%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:], feng(floatVal, '{0:8.4f}', 'A'))]

registry['decoders']['complex']['PMU_FI_COR']      = PMU_FI_COR.description, PMU_FI_COR.decodex

################################################################################
#
class PMU_FI_REF:

    @staticmethod
    def description():
        return ['%5s%13s' % ('VAL', 'FloatVal'),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decodex(PMU_FI_REF, reg):

        FIELD_VAL = (PMU_FI_REF & HSI2x.PMU_FI_REF_VAL) >> HSI2x.PMU_FI_REF_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FI_REF_VAL_LSB, q = 16)
        FVFI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_FVFI) >> HSI2x.PMU_CFG_FVFI_OFFSET
        if FVFI != 0:
            FIRANGE =  (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_IM) >> HSI2x.PE_CH_ANALOG_CTL_IM_OFFSET
            floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FI_REF_VAL_LSB_arr[FIRANGE], q = 16)
        
        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(floatVal, '{0:8.4f}', 'A'))]

registry['decoders']['complex']['PMU_FI_REF']      = PMU_FI_REF.description, PMU_FI_REF.decodex

################################################################################
#
class PMU_FV_COR:

    @staticmethod
    def description():
        return ['%8s%5s%13s' % ('UNF_OVF', 'VAL', 'FloatVal'),'%8s%5s%13s' % ('-------', '----', '------------')]

    @staticmethod
    def decode(PMU_FV_COR):

        FIELD_UNF_OVF = (PMU_FV_COR & HSI2x.PMU_FV_COR_UNF_OVF) >> HSI2x.PMU_FV_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_FV_COR & HSI2x.PMU_FV_COR_VAL) >> HSI2x.PMU_FV_COR_VAL_OFFSET
        floatVal = -2.91925 + scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FV_COR_VAL_LSB, q = 16, signed=False)

        return ['%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:],ltoa(FIELD_VAL)[-4:], feng(floatVal, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['PMU_FV_COR']      = PMU_FV_COR.description, PMU_FV_COR.decode

################################################################################
#
class PMU_FV_REF:

    @staticmethod
    def description():
        return ['%5s%13s' % ('VAL', 'FloatVal'),'%5s%13s' % ('----', '------------')]

    @staticmethod
    def decode(PMU_FV_REF):

        FIELD_VAL = (PMU_FV_REF & HSI2x.PMU_FV_REF_VAL) >> HSI2x.PMU_FV_REF_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FV_REF_VAL_LSB, q = 16)

        return ['%5s%13s' % (ltoa(FIELD_VAL)[-4:], feng(floatVal, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['PMU_FV_REF']      = PMU_FV_REF.description, PMU_FV_REF.decode

################################################################################
#
class PMU_VC_COR:

    @staticmethod
    def description():
        return ['%8s%5s%13s' % ('UNF_OVF', 'VAL', 'FloatVal'),'%8s%5s%13s' % ('-------', '----', '------------')]

    @staticmethod
    def decode(PMU_VC_COR):

        FIELD_UNF_OVF = (PMU_VC_COR & HSI2x.PMU_VC_COR_UNF_OVF) >> HSI2x.PMU_VC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_VC_COR & HSI2x.PMU_VC_COR_VAL) >> HSI2x.PMU_VC_COR_VAL_OFFSET
        floatVal = -2.912925 + scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_VC_COR_VAL_LSB, q = 16, signed=False )

        return ['%8s%5s%13s' % (ltoa(FIELD_UNF_OVF)[-1:], ltoa(FIELD_VAL)[-4:], feng(floatVal, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['PMU_VC_COR']      = PMU_VC_COR.description, PMU_VC_COR.decode

################################################################################
#
class PMU_VC_REF:

    @staticmethod
    def description():
        return ['%4s%13s%4s%13s' % ('VCH', 'FloatVch', 'VCL', 'FloatVcl'),'%4s%13s%4s%13s' % ('---', '------------', '---', '------------')]

    @staticmethod
    def decode(PMU_VC_REF):

        FIELD_VCH = (PMU_VC_REF & HSI2x.PMU_VC_REF_VCH) >> HSI2x.PMU_VC_REF_VCH_OFFSET
        floatVch = scale(FIELD_VCH, a0 = 0, a1 = HSI2x.PMU_VC_REF_VCH_LSB, q = 9)
        FIELD_VCL = (PMU_VC_REF & HSI2x.PMU_VC_REF_VCL) >> HSI2x.PMU_VC_REF_VCL_OFFSET
        floatVcl = scale(FIELD_VCL, a0 = 0, a1 = HSI2x.PMU_VC_REF_VCL_LSB, q = 9)

        return ['%4s%13s%4s%13s' % (ltoa(FIELD_VCH)[-3:], feng(floatVch, '{0:8.4f}', 'V'), ltoa(FIELD_VCL)[-3:], feng(floatVcl, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['PMU_VC_REF']      = PMU_VC_REF.description, PMU_VC_REF.decode

################################################################################
#
class CM_VCAL_OFFSET:

    @staticmethod
    def description():
        return ['%4s%13s' % ('VAL', 'FloatVal'),'%4s%13s' % ('---', '------------')]

    @staticmethod
    def decode(CM_VCAL_OFFSET):

        FIELD_VAL = (CM_VCAL_OFFSET & HSI2x.CM_VCAL_OFFSET_VAL) >> HSI2x.CM_VAL_OFFSET_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.CM_VCAL_OFFSET_VAL_LSB, q = CM_VCAL_OFFSET_VAL_SIGN)

        return ['%4s%13s' % (ltoa(FIELD_VAL)[-2:], feng(floatVal, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['CM_VCAL_OFFSET']      = CM_VCAL_OFFSET.description, CM_VCAL_OFFSET.decode

################################################################################
#
class CM_VCAL_GAIN:

    @staticmethod
    def description():
        return ['%4s%13s' % ('VAL', 'FloatVal'),'%4s%13s' % ('---', '------------')]

    @staticmethod
    def decode(CM_VCAL_GAIN):

        FIELD_VAL = (CM_VCAL_GAIN & HSI2x.CM_VCAL_GAIN_VAL) >> HSI2x.CM_VAL_GAIN_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.CM_VCAL_GAIN_VAL_LSB, q = 16, signed=False)

        return ['%4s%13s' % (ltoa(FIELD_VAL)[-2:], feng(floatVal, '{0:8.4f}', 'V'))]

registry['decoders']['custom']['CM_VCAL_GAIN']      = CM_VCAL_GAIN.description, CM_VCAL_GAIN.decode



################################################################################
#

class ADC_CAL(mem32):

    def __init__(self, pin):
        super(ADC_CAL, self).__init__(size = 29)
        self.pin=pin

    def read(self, addr = 0, num = 29):
        """ """
        reg = regfile(self.pin)
        reg.poke(HSI2x.ADC_CAL_P, addr)
        return reg.read(HSI2x.ADC_CAL, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(HSI2x.ADC_CAL_P, addr)
        reg.write(HSI2x.ADC_CAL, data)

################################################################################
#

class PMU_CAL(mem32):

    def __init__(self, pin):
        super(PMU_CAL, self).__init__(size = 68)
        self.pin=pin

    def read(self, addr = 0, num = 68):
        """ """
        reg = regfile(self.pin)
        reg.poke(HSI2x.PMU_CAL_P, addr)
        return reg.read(HSI2x.PMU_CAL, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(HSI2x.PMU_CAL_P, addr)
        reg.write(HSI2x.PMU_CAL, data)

################################################################################
#
def adcaccum(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    tab = " "*4
    # ADC_ACCUM ADC_CSR PMU_CFG

    format = "%s%13s%6s%6s%8s%8s%8s%10s%9s%13s"
    print((format % (tab, "Pin", "Site", "Slot", "Segment", "Channel", "UNF_OVF", "TRIGGERED", "ADC_READ", "FloatVal")))
    print((format % (tab, "---", "----", "----", "-------", "-------", "-------", "---------", "--------", "--------")))

    for pin in pins:
        reg = regfile(pin)
        defaults = Params()
        
        samples = (reg.peek(HSI2x.ADC_CSR) & HSI2x.ADC_CSR_SMPL) + 1  # atleast one sample
        ADC_ACCUM = reg.peek(HSI2x.ADC_ACCUM)
        FIELD_UNF_OVF = (ADC_ACCUM & HSI2x.ADC_ACCUM_UNF_OVF) >> HSI2x.ADC_ACCUM_UNF_OVF_OFFSET
        FIELD_TRIGGERED = (ADC_ACCUM & HSI2x.ADC_ACCUM_TRIGGERED) >> HSI2x.ADC_ACCUM_TRIGGERED_OFFSET
        FIELD_ADC_READ = (ADC_ACCUM & HSI2x.ADC_ACCUM_ADC_READ) >> HSI2x.ADC_ACCUM_ADC_READ_OFFSET
        floatVal = scale(FIELD_ADC_READ, a0 = 0, a1 = HSI2x.ADC_ACCUM_ADC_READ_LSB, q = 29) / samples

        MVMI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_MVMI) >> HSI2x.PMU_CFG_MVMI_OFFSET
        if MVMI == 0:
            print((format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, FIELD_UNF_OVF, FIELD_TRIGGERED, "%08X" % FIELD_ADC_READ, feng(floatVal, '{0:8.4f}', 'V'))))
        else:
            MIRANGE =  (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_SEL_MI_0_4) >> HSI2x.PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET
            floatVal = scale(FIELD_ADC_READ, a0 = 0, a1 = HSI2x.ADC_ACCUM_ADC_READ_LSB_arr[MIRANGE+1], q = 29) / samples
            print((format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, FIELD_UNF_OVF, FIELD_TRIGGERED, "%08X" % FIELD_ADC_READ, feng(floatVal, '{0:8.4f}', 'A'))))
        pass

    print()


################################################################################
#
def pmufv(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    if len(params['args']) == 2:
        pins = params.pins
        if '--force' in params['options'] or '--all' in params['options']:
            pass
        else:
            pins = pins.filter(names = params.pins[0].name)
            pins.dump()

        voltage = float(params['args'][1])

        dacValue = scale(voltage, a0 = 0, a1 = 1.0 / HSI2x.PMU_FV_REF_VAL_LSB, q = 16)
        pins = defaults.pins;
        for pin in pins:
            reg = regfile(pin)
            defaults.update(params)
            reg.poke(HSI2x.PMU_FV_REF, (dacValue << HSI2x.PMU_FV_REF_VAL_OFFSET) & HSI2x.PMU_FV_REF_VAL)

    pins = defaults.pins;
    tab = " "*4
    # PMU_FV_REF PMU_FV_COR

    format2 = "%s%13s%6s%6s%8s%8s%28s%48s"
    print((format2 % (tab, "Pin", "Site", "Slot", "Segment", "Channel", "PMU_FV_REF", "PMU_FV_COR")))
    print((format2 % (tab, "---", "----", "----", "-------", "-------", "------------------------", "--------------------------------------------")))

    format = "%s%13s%6s%6s%8s%8s%12s%16s%12s%12s%12s%12s"
    print((format % (tab, "", "", "", "", "", "RAW", "Voltage", "RAW", "UNF_OVF", "VAL", "FloatVal")))
    print((format % (tab, "", "", "", "", "", "--------", "------------", "--------", "--------", "--------", "---------")))

    for pin in pins:
        reg = regfile(pin)
        defaults = Params()       
        dacValue = (reg.peek(HSI2x.PMU_FV_REF) & HSI2x.PMU_FV_REF_VAL) >> HSI2x.PMU_FV_REF_VAL_OFFSET
        voltage = scale(dacValue, a0 = 0, a1 = HSI2x.PMU_FV_REF_VAL_LSB, q = 16)

        PMU_FV_COR = reg.peek(HSI2x.PMU_FV_COR)
        FIELD_UNF_OVF = (PMU_FV_COR & HSI2x.PMU_FV_COR_UNF_OVF) >> HSI2x.PMU_FV_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_FV_COR & HSI2x.PMU_FV_COR_VAL) >> HSI2x.PMU_FV_COR_VAL_OFFSET
        floatVal = -2.91925 + scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FV_COR_VAL_LSB, q = 16, signed=False)

        print((format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, "%08X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "%08X" % PMU_FV_COR, FIELD_UNF_OVF, "%08X" % FIELD_VAL, feng(floatVal, '{0:11.6f}', 'V') )))
    print()

################################################################################
#
def pmufi(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    if len(params['args']) == 2:
        pins = params.pins
        if '--force' in params['options'] or '--all' in params['options']:
            pass
        else:
            pins = pins.filter(names = params.pins[0].name)
            pins.dump()

        current = float(params['args'][1])

        dacValue = scale(current, a0 = 0, a1 = 1.0 / HSI2x.PMU_FI_REF_VAL_LSB, q = 16)
        pins = defaults.pins;
        for pin in pins:
            reg = regfile(pin)
            defaults.update(params)
            reg.poke(HSI2x.PMU_FI_REF, (dacValue << HSI2x.PMU_FI_REF_VAL_OFFSET) & HSI2x.PMU_FI_REF_VAL)

    pins = defaults.pins;
    tab = " "*4
    # PMU_FI_REF PMU_FI_COR

    format2 = "%s%13s%6s%6s%8s%8s%28s%48s"
    print((format2 % (tab, "Pin", "Site", "Slot", "Segment", "Channel",  "PMU_FI_REF", "PMU_FI_COR")))
    print((format2 % (tab, "---", "----", "----", "-------", "-------",  "------------------------",  "--------------------------------------------")))

    format = "%s%13s%6s%6s%8s%8s%12s%16s%12s%12s%12s%12s"
    print((format % (tab, "", "", "", "", "", "RAW", "Current", "RAW", "UNF_OVF", "VAL", "FloatVal")))
    print((format % (tab, "", "", "", "", "", "--------", "------------", "--------", "--------", "--------", "---------")))

    for pin in pins:
        reg = regfile(pin)
        default = Params()
        dacValue = (reg.peek(HSI2x.PMU_FI_REF) & HSI2x.PMU_FI_REF_VAL) >> HSI2x.PMU_FI_REF_VAL_OFFSET
        current = scale(dacValue, a0 = 0, a1 = HSI2x.PMU_FI_REF_VAL_LSB, q = 16)

        PMU_FI_COR = reg.peek(HSI2x.PMU_FI_COR)
        FIELD_UNF_OVF = (PMU_FI_COR & HSI2x.PMU_FI_COR_UNF_OVF) >> HSI2x.PMU_FI_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_FI_COR & HSI2x.PMU_FI_COR_VAL) >> HSI2x.PMU_FI_COR_VAL_OFFSET
        FVFI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_FVFI) >> HSI2x.PMU_CFG_FVFI_OFFSET
        floatVal = 0
        if FVFI != 0:
            FIRANGE =  (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_IM) >> HSI2x.PE_CH_ANALOG_CTL_IM_OFFSET
            offset = 26128 * HSI2x.PMU_FI_COR_VAL_LSB_arr[FIRANGE]  # 0x6610 * LSB
            floatVal = offset + scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_FI_COR_VAL_LSB_arr[FIRANGE], q = 16, signed=False)
 
        print((format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, "%08X" % dacValue, feng(current, '{0:11.6f}', 'A'), "%08X" % PMU_FI_COR, FIELD_UNF_OVF, "%08X" % FIELD_VAL, feng(floatVal, '{0:11.6f}', 'A'))))
    print()

################################################################################
#
def pmuic(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    if len(params['args']) == 2:
        pins = params.pins
        if '--force' in params['options'] or '--all' in params['options']:
            pass
        else:
            pins = pins.filter(names = params.pins[0].name)
            pins.dump()

        iclamps = float(params['args'][1])

        dacValue = scale(iclamps, a0 = 0, a1 = 1.0 / HSI2x.PMU_IC_REF_VAL_LSB, q = 8, signed=False)
        pins = defaults.pins;
        for pin in pins:
            reg = regfile(pin)
            defaults.update(params)
            reg.poke(HSI2x.PMU_IC_REF, (dacValue << HSI2x.PMU_IC_REF_VAL_OFFSET) & HSI2x.PMU_IC_REF_VAL)

    pins = defaults.pins;
    tab = " "*4
    # PMU_IC_REF PMU_IC_COR

    format2 = "%s%13s%6s%6s%8s%8s%28s%48s"
    print((format2 % (tab, "Pin", "Site", "Slot", "Segment", "Channel",  "PMU_IC_REF", "PMU_IC_COR")))
    print((format2 % (tab, "---", "----", "----", "-------", "-------",  "------------------------",  "--------------------------------------------")))

    format = "%s%13s%6s%6s%8s%8s%12s%16s%12s%12s%12s%12s"
    print((format % (tab, "", "", "", "", "", "RAW", "Current", "RAW", "UNF_OVF", "VAL", "FloatVal")))
    print((format % (tab, "", "", "", "", "", "--------", "------------", "--------", "--------", "--------", "---------")))

    for pin in pins:
        reg = regfile(pin)
        defaults = Params()
        dacValue = (reg.peek(HSI2x.PMU_IC_REF) & HSI2x.PMU_IC_REF_VAL) >> HSI2x.PMU_IC_REF_VAL_OFFSET
        FVFI = (reg.peek(HSI2x.PMU_CFG) & HSI2x.PMU_CFG_FVFI) >> HSI2x.PMU_CFG_FVFI_OFFSET
        FIRANGE = 0
        if FVFI != 0:
            FIRANGE = (reg.peek(HSI2x.PE_CH_ANALOG_CTL) & HSI2x.PE_CH_ANALOG_CTL_IM) >> HSI2x.PE_CH_ANALOG_CTL_IM_OFFSET
 
        Iclamp = scale(dacValue, a0 = 0, a1 = HSI2x.PMU_IC_REF_VAL_LSB_arr[FIRANGE], q = 8, signed=False)

        PMU_IC_COR = reg.peek(HSI2x.PMU_IC_COR)
        FIELD_UNF_OVF = (PMU_IC_COR & HSI2x.PMU_IC_COR_UNF_OVF) >> HSI2x.PMU_IC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_IC_COR & HSI2x.PMU_IC_COR_VAL) >> HSI2x.PMU_IC_COR_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_IC_COR_VAL_LSB_arr[FIRANGE], q = 8, signed=False)
 
        print((format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel,  "%08X" % dacValue, feng(Iclamp, '{0:11.6f}', 'A'), "%08X" % PMU_IC_COR, FIELD_UNF_OVF, "%08X" % FIELD_VAL, feng(floatVal, '{0:11.6f}', 'A'))))
    print()

################################################################################
#
def pmuvc(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;
    if len(params['args']) == 3:
        pins = params.pins
        if '--force' in params['options'] or '--all' in params['options']:
            pass
        else:
            pins = pins.filter(names = params.pins[0].name)
            pins.dump()

        vch = float(params['args'][1])
        vcl = float(params['args'][2])
        dacVch = scale(vch, a0 = 0, a1 = 1.0 / HSI2x.PMU_VC_REF_VCH_LSB, q = 8)
        dacVcl = scale(vcl, a0 = 0, a1 = 1.0 / HSI2x.PMU_VC_REF_VCL_LSB, q = 8)
        pins = defaults.pins;
        for pin in pins:
            reg = regfile(pin)
            defaults.update(params)
            reg.poke(HSI2x.PMU_VC_REF, (HSI2x.PMU_VC_REF_VCH_WE | ((dacVch << HSI2x.PMU_VC_REF_VCH_OFFSET) & HSI2x.PMU_VC_REF_VCH)) | (HSI2x.PMU_VC_REF_VCL_WE | ((dacVcl << HSI2x.PMU_VC_REF_VCL_OFFSET) & HSI2x.PMU_VC_REF_VCL)))

    pins = defaults.pins;
    tab = " "*4
    # PMU_VC_REF PMU_VC_COR

    format2 = "%s%13s%6s%6s%8s%8s%50s%52s"
    print((format2 % (tab, "Pin", "Site", "Slot", "Segment", "Channel", "PMU_VC_REF", "PMU_VC_COR")))
    print((format2 % (tab, "---", "----", "----", "-------", "-------", "----------------------------------------------", "------------------------------------------------")))

    format = "%s%13s%6s%6s%8s%8s%12s%13s%12s%13s%12s%12s%12s%16s"
    print((format % (tab, "", "", "", "", "", "RAW", "VCH", "RAW", "VCL", "RAW", "UNF_OVF", "VAL", "FloatVal")))
    print((format % (tab, "", "", "", "", "", "--------", "---------", "--------", "---------", "--------", "--------", "--------", "----------")))



    for pin in pins:
        reg = regfile(pin)
        defaults = Params()
        vchValue = (reg.peek(HSI2x.PMU_VC_REF) & HSI2x.PMU_VC_REF_VCH) >> HSI2x.PMU_VC_REF_VCH_OFFSET
        vch = scale(vchValue, a0 = 0, a1 = HSI2x.PMU_VC_REF_VCH_LSB, q = 8)
        vclValue = (reg.peek(HSI2x.PMU_VC_REF) & HSI2x.PMU_VC_REF_VCL) >> HSI2x.PMU_VC_REF_VCL_OFFSET
        vcl = scale(vclValue, a0 = 0, a1 = HSI2x.PMU_VC_REF_VCL_LSB, q = 8)

        PMU_VC_COR = reg.peek(HSI2x.PMU_VC_COR)
        FIELD_UNF_OVF = (PMU_VC_COR & HSI2x.PMU_VC_COR_UNF_OVF) >> HSI2x.PMU_VC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (PMU_VC_COR & HSI2x.PMU_VC_COR_VAL) >> HSI2x.PMU_VC_COR_VAL_OFFSET
        floatVal = -2.912925 + scale(FIELD_VAL, a0 = 0, a1 = HSI2x.PMU_VC_COR_VAL_LSB, q = 16, signed=False )

        print((format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, "%08X" % vchValue, feng(vch, '{0:8.4f}', 'V'), "%08X" % vclValue, feng(vcl, '{0:8.4f}', 'V'), "%08X" % PMU_VC_COR, FIELD_UNF_OVF, "%08X" % FIELD_VAL, feng(floatVal, '{0:10.6f}', 'V'),)))
    print()

################################################################################
#
def cmdac(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    if len(params['args']) == 2:
        pins = params.pins
        if '--force' in params['options'] or '--all' in params['options']:
            pass
        else:
            pins = pins.filter(names = params.pins[0].name)
            pins.dump()

        voltage = float(params['args'][1])

        dacValue = scale(voltage, a0 = 0, a1 = 1.0 / HSI2x.CM_DAC_REF_VAL_LSB, q = HSI2x.CM_DAC_REF_VAL_SIGN)
        pins = defaults.pins;
        for pin in pins:
            reg = regfile(pin)
            defaults.update(params)
            reg.poke(HSI2x.CM_DAC_REF, (dacValue << HSI2x.CM_DAC_REF_VAL_OFFSET) & HSI2x.CM_DAC_REF_VAL)

    pins = defaults.pins;
    tab = " "*4
    # CM_DAC_REF CM_DAC_COR

    format2 = "%s%13s%6s%6s%8s%8s%28s%48s"
    print((format2 % (tab, "Pin", "Site", "Slot", "Segment", "Channel", "CM_DAC_REF", "CM_DAC_COR")))
    print((format2 % (tab, "---", "----", "----", "-------", "-------", "------------------------", "--------------------------------------------")))

    format = "%s%13s%6s%6s%8s%8s%12s%16s%12s%12s%12s%12s"
    print((format % (tab, "", "", "", "", "", "RAW", "Voltage", "RAW", "UNF_OVF", "VAL", "FloatVal")))
    print((format % (tab, "", "", "", "", "", "--------", "------------", "--------", "--------", "--------", "--------")))
    for pin in pins:
        reg = regfile(pin)
        defaults = Params()
        dacValue = (reg.peek(HSI2x.CM_DAC_REF) & HSI2x.CM_DAC_REF_VAL) >> HSI2x.CM_DAC_REF_VAL_OFFSET
        voltage = scale(dacValue, a0 = 0, a1 = HSI2x.CM_DAC_REF_VAL_LSB, q = HSI2x.CM_DAC_REF_VAL_SIGN)

        CM_DAC_COR = reg.peek(HSI2x.CM_DAC_COR)
        FIELD_UNF_OVF = (CM_DAC_COR & HSI2x.CM_DAC_COR_UNF_OVF) >> HSI2x.CM_DAC_COR_UNF_OVF_OFFSET
        FIELD_VAL = (CM_DAC_COR & HSI2x.CM_DAC_COR_VAL) >> HSI2x.CM_DAC_COR_VAL_OFFSET
        floatVal = scale(FIELD_VAL, a0 = 0, a1 = HSI2x.CM_DAC_COR_VAL_LSB, q = HSI2x.CM_DAC_COR_VAL_SIGN)

        print((format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, "%08X" % dacValue, feng(voltage, '{0:11.6f}', 'V'), "%08X" % CM_DAC_COR, FIELD_UNF_OVF, "%08X" % FIELD_VAL,  feng(floatVal, '{0:11.6f}', 'V') )))
    print()

################################################################################
#
def dumpAdcCal(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    tab = " "*4
    format = "%s%13s%6s%6s%8s%8s%6s%15s%15s%15s%15s"
    print((format % (tab, "Pin", "Site", "Slot", "Segment", "Channel", "Addr", "C0", "C1", "C2", "C3")))
    print((format % (tab, "---", "----", "----", "-------", "-------", "----", "--", "--", "--", "--")))

    for pin in pins:
        data = ADC_CAL(pin).read(0, 29)
        reg = regfile(pin)

        if  params['format'] == 'default' or params['format'] == 'hexadecimal' or params['format'] == 'raw':
            for ii in range(0, 29, 1):
                data[ii] = "0x%04x" % ((data[ii] &  HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET)
            pass

        if params['format'] == 'scientific' or params['format'] == 'general': 
            fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
            for aa in range(0, 29, 4):        ## 0, 4, 8, 12, 16, 20 contains C0 coeffient while 24 and 28 contains C1 coef
                LSB = HSI2x.ADC_CAL_CALDAT_LSB_arr[0] 
                straight = False
                if aa == 4:
                    LSB =  HSI2x.ADC_CAL_CALDAT_LSB_arr[1]
                elif aa == 8:
                    LSB =  HSI2x.ADC_CAL_CALDAT_LSB_arr[2]
                elif aa == 12:
                    LSB =  HSI2x.ADC_CAL_CALDAT_LSB_arr[3]
                elif aa == 16:
                    LSB =  HSI2x.ADC_CAL_CALDAT_LSB_arr[4]
                elif aa == 20:
                    LSB =  HSI2x.ADC_CAL_CALDAT_LSB_arr[5]
                elif aa == 24 or aa == 28:
                    LSB =  HSI2x.ADC_CAL_CALDAT_LSB_arr[6]
                    straight = True
                data[aa] = fmtstr % scale((data[aa] &  HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET, a0=0, a1=LSB, q=18, signed=straight)
                pass

            pass
 
            for bb in range(1, 29, 4):        ## 1, 5, 9, 13, 17, 21, 25 contains C1 coeffient
                data[bb] = fmtstr % scale((data[bb] &  HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.ADC_CAL_CALDAT_LSB_arr[6], q=18, signed=False) 
            pass

            for cc in range(2, 29, 4):        ## 2, 6, 10, 14, 18, 22 contains C2 coeffient while 26 contains C1 coef
                if cc == 26:
                    data[cc] = fmtstr % scale((data[cc] &  HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.ADC_CAL_CALDAT_LSB_arr[6], q=18, signed=False) 
                else:
                    data[cc] = fmtstr % scale((data[cc] &  HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.ADC_CAL_CALDAT_LSB_arr[7], q=18, signed=True)   
            pass

            for dd in range(3, 29, 4):        ## 3, 7, 11, 15, 19, 23 contains C3 coeffient while 27 contains C1 coef
                if dd == 27:
                    data[dd] = fmtstr % scale((data[dd] &  HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.ADC_CAL_CALDAT_LSB_arr[6], q=18, signed=False) 
                else:
                    data[dd] = fmtstr % scale((data[dd] &  HSI2x.ADC_CAL_CALDAT) >> HSI2x.ADC_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.ADC_CAL_CALDAT_LSB_arr[8], q=18, signed=True)           
            pass              
            
        print(format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, "0x0", data[ 0], data[ 1], data[ 2], data[ 3]))
        print(format % (tab, "", "", "", "", "", "0x4",  data[ 4], data[ 5], data[ 6], data[ 7]))
        print(format % (tab, "", "", "", "", "", "0x8",  data[ 8], data[ 9], data[10], data[11]))
        print(format % (tab, "", "", "", "", "", "0xC",  data[12], data[13], data[14], data[15]))
        print(format % (tab, "", "", "", "", "", "0x10", data[16], data[17], data[18], data[19]))
        print(format % (tab, "", "", "", "", "", "0x14", data[20], data[21], data[22], data[23]))
        print(format % (tab, "", "", "", "", "", "0x18", "",       data[24], "", ""))
        print(format % (tab, "", "", "", "", "", "0x19", "",       data[25], "", ""))
        print(format % (tab, "", "", "", "", "", "0x1A", "",       data[26], "", ""))
        print(format % (tab, "", "", "", "", "", "0x1B", "",       data[27], "", ""))
        print(format % (tab, "", "", "", "", "", "0x1C", "",       data[28], "", ""))
            
        pass

################################################################################
#
def dumpPmuCal(params):
    print()
    defaults = Params()
    defaults.update(params)
    pins = defaults.pins;

    tab = " "*4
    format = "%s%13s%6s%6s%8s%8s%6s%15s%15s%15s%15s"
    print((format % (tab, "Pin", "Site", "Slot", "Segment", "Channel", "Addr", "C0", "C1", "C2", "C3")))
    print((format % (tab, "---", "----", "----", "-------", "-------", "----", "--", "--", "--", "--")))

    for pin in pins:
        data = PMU_CAL(pin).read(0, 68)
        reg = regfile(pin)

        if  params['format'] == 'default' or params['format'] == 'hexadecimal' or params['format'] == 'raw':
            for ii in range(0, 68, 1):
                data[ii] = "0x%04x" % ((data[ii] &  HSI2x.PMU_CAL_CALDAT) >> HSI2x.PMU_CAL_CALDAT_OFFSET)
            pass

        if params['format'] == 'scientific' or params['format'] == 'general':
            fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
            for aa in range(0, 68, 4):        ## 0, 4, 8, 12, 16, 20, 24.. contains C0 coeffient
                LSB = HSI2x.PMU_CAL_CALDAT_LSB_arr[0] 
                if aa == 4 or aa == 24:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[1]
                elif aa == 8 or aa == 28:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[2]
                elif aa == 12 or aa == 32:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[3]
                elif aa == 16 or aa == 36:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[4]
                elif aa == 20 or aa == 40:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[5]
                elif aa == 44:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[6]
                elif aa == 48:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[7]
                elif aa == 52:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[8]
                elif aa == 56:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[9]
                elif aa == 60:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[10]
                elif aa == 64:
                    LSB =  HSI2x.PMU_CAL_CALDAT_LSB_arr[11]
                if "engineering" == params['format']:
                    data[aa] = feng( scale((data[aa] &  HSI2x.PMU_CAL_CALDAT) >> HSI2x.PMU_CAL_CALDAT_OFFSET, a0=0, a1=LSB, q=16, signed=True), format = '{0:%d.%df}' % (12, 5), unit = 'V')
                else:
                    data[aa] = fmtstr % scale((data[aa] &  HSI2x.PMU_CAL_CALDAT) >> HSI2x.PMU_CAL_CALDAT_OFFSET, a0=0, a1=LSB, q=16, signed=True)
                pass
           
            pass
 
            for bb in range(1, 68, 4):        ## 1, 5, 9, 13, 17, 21, 25.. contains C1 coeffient
                data[bb] = fmtstr % scale((data[bb] &  HSI2x.PMU_CAL_CALDAT) >> HSI2x.PMU_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.PMU_CAL_CALDAT_LSB_arr[12], q=16, signed=False) 
            pass

            for cc in range(2, 68, 4):        ## 2, 6, 10, 14, 18, 22, 26.. contains C2 coeffient
                data[cc] = fmtstr % scale((data[cc] &  HSI2x.PMU_CAL_CALDAT) >> HSI2x.PMU_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.PMU_CAL_CALDAT_LSB_arr[13], q=16, signed=True)   
            pass

            for dd in range(3, 68, 4):        ## 3, 7, 11, 15, 19, 23, 27.. contains C3 coeffient
                data[dd] = fmtstr % scale((data[dd] &  HSI2x.PMU_CAL_CALDAT) >> HSI2x.PMU_CAL_CALDAT_OFFSET, a0=0, a1=HSI2x.PMU_CAL_CALDAT_LSB_arr[14], q=16, signed=True)           
            pass              
            
        print(format % (tab, pin.name, pin.site, pin.slot, pin.seg, pin.channel, "0x0", data[ 0], data[ 1], data[ 2], data[ 3]))
        print(format % (tab, "", "", "", "", "", "0x4",  data[ 4], data[ 5], data[ 6], data[ 7]))
        print(format % (tab, "", "", "", "", "", "0x8",  data[ 8], data[ 9], data[10], data[11]))
        print(format % (tab, "", "", "", "", "", "0xC",  data[12], data[13], data[14], data[15]))
        print(format % (tab, "", "", "", "", "", "0x10", data[16], data[17], data[18], data[19]))
        print(format % (tab, "", "", "", "", "", "0x14", data[20], data[21], data[22], data[23]))
        print(format % (tab, "", "", "", "", "", "0x18", data[24], data[25], data[26], data[27]))
        print(format % (tab, "", "", "", "", "", "0x1C", data[28], data[29], data[30], data[31]))
        print(format % (tab, "", "", "", "", "", "0x20", data[32], data[33], data[34], data[35]))
        print(format % (tab, "", "", "", "", "", "0x24", data[36], data[37], data[38], data[39]))
        print(format % (tab, "", "", "", "", "", "0x28", data[40], data[41], data[42], data[43]))
        print(format % (tab, "", "", "", "", "", "0x2C", data[44], data[45], data[46], data[47]))
        print(format % (tab, "", "", "", "", "", "0x30", data[48], data[49], data[50], data[51]))
        print(format % (tab, "", "", "", "", "", "0x34", data[52], data[53], data[54], data[55]))
        print(format % (tab, "", "", "", "", "", "0x38", data[56], data[57], data[58], data[59]))
        print(format % (tab, "", "", "", "", "", "0x3C", data[60], data[61], data[62], data[63]))
        print(format % (tab, "", "", "", "", "", "0x40", data[64], data[65], data[66], data[67]))
        pass

################################################################################
#
################################################################################
#
################################################################################
#
registry['commands']['adcacc'] = adcaccum, "Displays ADC_ACCUM"
registry['help']['commands']['adc_accum'] = registry['help']['commands']['adcaccum'] = """

  adcacc [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Displays ADC_ACCUM value
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      adcacc --pins=:
      adcacc --pins=0,1 --sites=1      
"""

################################################################################
#
registry['commands']['pmufv'] = pmufv, "Force voltage / Displays force voltage and corrected voltage"
registry['help']['commands']['pmu_fv'] = registry['help']['commands']['pmufv'] = """

  pmufv [arg] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Force voltage / Displays force voltage and correction value
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      pmufv --pins=:
      pmufv --pins=0,1 --sites=1    
      pmufv 0.5 --pins=0:5  
"""

################################################################################
#
registry['commands']['pmufi'] = pmufi, "Force current / Displays force current and corrected current"
registry['help']['commands']['pmu_fi'] = registry['help']['commands']['pmufi'] = """

  pmufi [arg] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Force current / Displays force current and correction value
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      pmufi --pins=:
      pmufi --pins=0,1 --sites=1      
      pmufi 0.1 --pins=0:5
"""

################################################################################
#
registry['commands']['pmuic'] = pmuic, "Force iclamp / Displays iclamp reference and corrected iclamp"
registry['help']['commands']['pmu_ic'] = registry['help']['commands']['pmuic'] = """

  pmuic [arg] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Force iclamp / Displays iclamp reference and corrected iclamp value
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      pmuic --pins=:
      pmuic --pins=0,1 --sites=1
      pmuic 0.5 --pins=0:5
"""

################################################################################
#
registry['commands']['pmuvc'] = pmuvc, "Force VCH, VCL clamp / Displays VCH, VCL clamp reference and their corrected vclamp values"
registry['help']['commands']['pmu_vc'] = registry['help']['commands']['pmuvc'] = """

  pmuvc [arg] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Force VCH, VCL clamp / Displays VCH, VCL clamp reference and their corrected vclamp values
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      pmuvc --pins=:
      pmuvc --pins=0,1 --sites=1
      pmuic 1.0 0.5 --pins=0:5
      
"""

################################################################################
#
registry['commands']['cmdac'] = cmdac, "Force common voltage / Displays common reference voltage and corrected DAC value"
registry['help']['commands']['cm_dac'] = registry['help']['commands']['cmdac'] = """

  cmdac [arg] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Force common voltage / Displays common reference voltage and corrected DAC value
  
  Options:
      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
      cmdac --pins=:
      cmdac --pins=0,1 --sites=1
      cmdac 0.5 --pins=0:5
"""
################################################################################
#
registry['commands']['dumpadccal'] = dumpAdcCal, "Displays ADC CAL"
registry['help']['commands']['dump_adc_cal'] = registry['help']['commands']['dumpadccal'] = """

  dumpadccal [options] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Displays ADC_CAL values
  
  Options:
      --format = raw/hexadecimal/default, scientific, general, engineering
      --raw      same as --format = raw
      --sci      same as --format = scientific

      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
     dumpadccal --pins=:
     dumpadccal --raw --pins=0,1 --sites=1      
     dumpadccal --sci --pins=0,1 --sites=1      


"""

################################################################################
#
registry['commands']['dumppmucal'] = dumpPmuCal, "Displays PMU CAL"
registry['help']['commands']['dump_pmu_cal'] = registry['help']['commands']['dumppmucal'] = """

  dumppmucal [options] [--pins=<arg>] [--segs=<arg>] [--slots=<arg>] [--sites=<arg>] - Displays PMU_CAL values
  
  Options:
      --format = raw/hexadecimal/default, scientific, general, engineering
      --raw      same as --format = raw
      --sci      same as --format = scientific

      --pins=<arg>   - List of pins.      See help.
      --segs=<arg>   - List of segments.  See help.
      --slots=<arg>  - List of slots.     See help.
      --sites=<arg>  - List of sites.     See help.

  Examples:
     dumppmucal --pins=:
     dumppmucal --raw --pins=0,1 --sites=1      
     dumppmucal --sci --pins=0,1 --sites=1      


"""
################################################################################
#
################################################################################
#
class DutConnect:     
    @staticmethod
    def dump(params):
        tab = " "*4
        format = "%s%13s%16s%6s%6s%8s%8s%5s%8s%9s%10s%8s%8s"
        print((format % (tab, "Pin", " Resource", "Site", "Slot", "Segment", "Channel", 'BUSY', 'UPD_INV', 'DUT_SAFE', 'VCOM_MODE', 'PMU_CON', 'DRV_CON')))
        print((format % (tab, "---", " --------","----", "----", "-------", "-------", "----", "-------", "--------", "---------", "-------", "-------")))

        for pin in params.pins:
            reg = regfile(pin)
            defaults = Params()
            DUT_CONNECT = reg.peek(HSI2x.DUT_CONNECT)
    
            FIELD_BUSY = (DUT_CONNECT & HSI2x.DUT_CONNECT_BUSY) >> HSI2x.DUT_CONNECT_BUSY_OFFSET
            FIELD_UPD_INV = (DUT_CONNECT & HSI2x.DUT_CONNECT_UPD_INV) >> HSI2x.DUT_CONNECT_UPD_INV_OFFSET
            FIELD_DUT_SAFE = (DUT_CONNECT & HSI2x.DUT_CONNECT_DUT_SAFE) >> HSI2x.DUT_CONNECT_DUT_SAFE_OFFSET
            FIELD_VCOM_MODE = (DUT_CONNECT & HSI2x.DUT_CONNECT_VCOM_MODE) >> HSI2x.DUT_CONNECT_VCOM_MODE_OFFSET
            FIELD_PMU_CON = (DUT_CONNECT & HSI2x.DUT_CONNECT_PMU_CON) >> HSI2x.DUT_CONNECT_PMU_CON_OFFSET
            FIELD_DRV_CON = (DUT_CONNECT & HSI2x.DUT_CONNECT_DRV_CON) >> HSI2x.DUT_CONNECT_DRV_CON_OFFSET
    
            print((format % (tab, pin.name, pin.resourceName, pin.site, pin.slot, pin.seg, pin.channel, ltoa(FIELD_BUSY)[-1:],ltoa(FIELD_UPD_INV)[-1:],ltoa(FIELD_DUT_SAFE)[-1:],ltoa(FIELD_VCOM_MODE)[-1:],ltoa(FIELD_PMU_CON)[-1:],ltoa(FIELD_DRV_CON)[-1:])))

    @staticmethod        
    def connect(params):
        # print "I am here connect"
        regVal = 0     
        # print params['connect']
        flags = rdict()
        if '--connect' in params['options']:
            for arg in params["connect"].split(','):
                flags[arg.upper()] = 1;
        if '--disconnect' in params['options']:
            for arg in params['disconnect'].split(','):
                flags[arg.upper()] = 0;
      
        for key in flags:
            # print "key = %s" %key        
            if key not in ["DUT_SAFE" , "VCOM_MODE", "PMU_CON", "AC_CON", "DC_CON"]:
                print("Unsupported sub-system: '%s'." % key)
                return

        for key in flags:
            if key == "DUT_SAFE":      regVal |= HSI2x.DUT_CONNECT_DUT_SAFE_WE | (HSI2x.DUT_CONNECT_DUT_SAFE * flags[key])
            if key == "VCOM_MODE":     regVal |= HSI2x.DUT_CONNECT_VCOM_MODE_WE | (HSI2x.DUT_CONNECT_VCOM_MODE * flags[key])
            if key == "PMU_CON":       regVal |= HSI2x.DUT_CONNECT_PMU_CON_WE | (HSI2x.DUT_CONNECT_PMU_CON * flags[key])
            if key == "AC_CON":    
                if ((regVal & 0x3) and (flags[key])): 
                    print("Can not connect both AC and DC path at the same time")
                    return
                else: regVal |= HSI2x.DUT_CONNECT_DRV_CON_WE | (0x1 * flags[key])
            if key == "DC_CON":    
                if ((regVal & 0x3) and (flags[key])): 
                    print("Can not connect both AC and DC path at the same time")
                    return
                else: regVal |= HSI2x.DUT_CONNECT_DRV_CON_WE | (0x2 * flags[key])  
        # print "regVal = %x" %regVal
    
        for pin in params.pins:
            pin.dump()
            reg = regfile(pin)
            reg.poke(HSI2x.DUT_CONNECT, regVal)
        DutConnect.dump(params)

    @staticmethod
    def dispatch(params):
        print("I am here dispatch")
        if "--connect" in params['options'] or "--disconnect" in params['options']: 
            print("DutConnect.connect")
            DutConnect.connect(params);
        else:
            DutConnect.dump(params);
            
                

################################################################################
################################################################################

registry['commands']['dutcon'] = DutConnect.dispatch, "Dut Connect"
registry['help']['commands']['dutcon'] = """
   dutcon --dump               - Displays state of DUT_CONNECT registers
   dutcon --connect=<arg>      - Connect one or more of following sub-systems: DUT_SAFE, VCOM_MODE, PMU_CON, AC_CON, DC_CON
   dutcon --disconnect=<arg>   - Disconnect one or more of following sub-systems: DUT_SAFE, VCOM_MODE, PMU_CON, AC_CON, DC_CON
   
   Note: given in the same command options --dump, --con, --discon are executed in the following order:
        --con 
        --discon
        --dump
"""

                

################################################################################
#


