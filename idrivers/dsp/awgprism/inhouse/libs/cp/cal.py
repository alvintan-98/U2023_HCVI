#!/usr/bin/python3
from .tbus import *
from ..generic.registry import registry
from ..generic.utils import mem32, ltoa, feng, scale
from .regfile import *
from . import find
from .poke import poke

################################################################################
################################################################################

class SRC_VOS_CAL(mem32):

    def __init__(self, pin):
        super(SRC_VOS_CAL, self).__init__(size = 6)
        self.pin=pin

    def read(self, addr = 0, num = 6):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_VOS_CAL_P, addr)
        return  reg.read(PRISM.SRC_VOS_CAL, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_VOS_CAL_P, addr)
        reg.write(PRISM.SRC_VOS_CAL, data)

################################################################################

class SRC_VCM_CAL(mem32):

    def __init__(self, pin):
        super(SRC_VCM_CAL, self).__init__(size = 6)
        self.pin=pin

    def read(self, addr = 0, num = 6):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_VCM_CAL_P, addr)
        return  reg.read(PRISM.SRC_VCM_CAL, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_VCM_CAL_P, addr)
        reg.write(PRISM.SRC_VCM_CAL, data)

################################################################################

class SRC_DDS_ASF_CAL(mem32):

    def __init__(self, pin):
        super(SRC_DDS_ASF_CAL, self).__init__(size = 6)
        self.pin=pin

    def read(self, addr = 0, num = 6):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_DDS_ASF_CAL_P, addr)
        return  reg.read(PRISM.SRC_DDS_ASF_CAL, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.SRC_DDS_ASF_CAL_P, addr)
        reg.write(PRISM.SRC_DDS_ASF_CAL, data)

################################################################################

class DIG_ADC_CAL(mem32):

    def __init__(self, pin):
        super(DIG_ADC_CAL, self).__init__(size = 48)
        self.pin=pin

    def read(self, addr = 0, num = 48):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.DIG_ADC_CAL_P, addr)
        return reg.read(PRISM.DIG_ADC_CAL, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.DIG_ADC_CAL_P, addr)
        reg.write(PRISM.DIG_ADC_CAL, data)

################################################################################

class DIG_VCM_CAL(mem32):

    def __init__(self, pin):
        super(DIG_VCM_CAL, self).__init__(size = 48)
        self.pin=pin

    def read(self, addr = 0, num = 48):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.DIG_VCM_CAL_P, addr)
        return reg.read(PRISM.DIG_VCM_CAL, num)

    def write(self, addr = 0, data = []):
        """ """
        reg = regfile(self.pin)
        reg.poke(PRISM.DIG_VCM_CAL_P, addr)
        reg.write(PRISM.DIG_VCM_CAL, data)

################################################################################
################################################################################

class CAL:
    ############################################################################
    @staticmethod
    def src(params):
        display_SRC_VOS_CAL = True
        display_SRC_VCM_CAL = True
        display_SRC_DDS_ASF_CAL = True
        srcRegList = ('SRC_VOS_CAL', 'SRC_VCM_CAL', 'SRC_DDS_ASF_CAL', 'REG4', 'REG5')
        if any (s in params.args for s in srcRegList):
            display_SRC_VOS_CAL     = 'SRC_VOS_CAL'     in params.args
            display_SRC_VCM_CAL     = 'SRC_VCM_CAL'     in params.args
            display_SRC_DDS_ASF_CAL = 'SRC_DDS_ASF_CAL' in params.args
            pass

##        num_bits = 4
##        SRC_VOS_CAL_DATA_GAIN_LSB = 2.0/2**num_bits
##        for val in range(0, 2**num_bits+1):
##            print "Sign = False: 0x%04x  %10g, Sign = True: 0x%04x  %10g" % (val, scale((val &  PRISM.SRC_VOS_CAL_DATA) >> PRISM.SRC_VOS_CAL_DATA_OFFSET, a0=0, a1=SRC_VOS_CAL_DATA_GAIN_LSB, q=num_bits, signed=False),
##                                                                             val, scale((val &  PRISM.SRC_VOS_CAL_DATA) >> PRISM.SRC_VOS_CAL_DATA_OFFSET, a0=0, a1=SRC_VOS_CAL_DATA_GAIN_LSB, q=num_bits, signed=True))

        if display_SRC_VOS_CAL:
            ##
            ## The calibration polynomial is as follows:
            ##     calibrated = SRC_VOS_CAL [RNG_SEL] + SRC_VOS_CAL [GAIN] * SRC_DAC_VOS_REF).
            ##
            ##     Address 5: 16-bit Gain   for Voffset DAC values.  Data format: unsigned Q1.15 (Range=Bypass)
            ##     Address 4: 16-bit Offset for Voffset DAC values.  Data format: signed         (Range=Bypass)
            ##     Address 3: 16-bit Gain   for Voffset DAC values.  Data format: unsigned Q1.15 (Range=6dB)
            ##     Address 2: 16-bit Offset for Voffset DAC values.  Data format: signed         (Range=6dB)
            ##     Address 1: 16-bit Gain   for Voffset DAC values.  Data format: unsigned Q1.15 (Range=20dB)
            ##     Address 0: 16-bit Offset for Voffset DAC values.  Data format: signed         (Range=20dB)
            ##
            ##     The SRC_VOS_CAL_P register is the address pointer for this hydrant.
            ##     Offset LSB : Fullscale of DAC is +/- 4.096V: LSB= 8.192 / (2^16-1) = 125e-6V
            ##     Gain   LSB : 2 / (2^16) = 30.517578125e-6
            ##
            resources, step, text = find.resources("SRC_VOS_CAL")
            pins = params.pins.filter(channels=resources, step=step)
            nameLen = -max((pins.nameLen[0]+ 1), 4)
            resLen = -(max (9, pins.nameLen[2] + 1))
            tab = " "*4
            format = "%s%*s%5s%5s%4s%4s %*s%4s%15s%15s%15s%15s%15s%15s"
            SRC_VOS_CAL_DATA_OFFSET_LSB = PRISM.SRC_VOS_CAL_DATA_LSB_arr[1] ## 8.192 / 2**16
            SRC_VOS_CAL_DATA_GAIN_LSB   = PRISM.SRC_VOS_CAL_DATA_LSB_arr[0] ## 2.0   / 2**16

            print()
            print("SRC_VOS_CAL:")
            print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource", "E/D", "Offset 20dB", "Gain 20dB", "Offset 6dB", "Gain 6dB", "Offset Bypass", "Gain Bypass"))
            print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------", "---", "-----------", "---------", "----------", "--------", "-------------", "-----------"))
            for pin in pins:
                data = SRC_VOS_CAL(pin).read(0,6)
                reg = regfile(pin)
                cal_csr_src_vos_cal_dis = (reg.peek(PRISM.CAL_CSR) & PRISM.CAL_CSR_SRC_VOS_CAL_DIS) >> PRISM.CAL_CSR_SRC_VOS_CAL_DIS_OFFSET
                cal_dis_str = ("Dis" if cal_csr_src_vos_cal_dis else "Ena")

                if  params['format'] == 'default' or params['format'] == 'hexadecimal' or params['format'] == 'raw':
                    for ii in range(0, 6, 1):
                        data[ii] = "0x%04x" % ((data[ii] &  PRISM.SRC_VOS_CAL_DATA) >> PRISM.SRC_VOS_CAL_DATA_OFFSET)
                    pass

                if params['format'] == 'scientific' or params['format'] == 'general':
                    fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
                    for ii_offset in range(0, 6, 2):         ## even locations contains Offset
                        data[ii_offset] = fmtstr % scale((data[ii_offset] &  PRISM.SRC_VOS_CAL_DATA) >> PRISM.SRC_VOS_CAL_DATA_OFFSET, a0=0, a1=SRC_VOS_CAL_DATA_OFFSET_LSB, q=16, signed=True)
                    for ii_gain   in range(1, 6, 2):         ## odd  locations contains Gain
                        data[ii_gain]   = fmtstr % scale((data[ii_gain]   &  PRISM.SRC_VOS_CAL_DATA) >> PRISM.SRC_VOS_CAL_DATA_OFFSET, a0=0, a1=SRC_VOS_CAL_DATA_GAIN_LSB,   q=16, signed=False)
                    pass

                print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen , pin.channelName, cal_dis_str, data[0], data[1], data[2], data[3], data[4], data[5]))
            pass

        if display_SRC_VCM_CAL:
            ##
            ## The calibration polynomial is as follows:
            ##     calibrated = SRC_VCM_CAL [RNG_SEL] + SRC_VCM_CAL [GAIN] * SRC_DAC_VCM_REF).
            ##
            ##     Address 5: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15 (Range=Bypass)
            ##     Address 4: 16-bit Offset for Vcm DAC values.  Data format: signed         (Range=Bypass)
            ##     Address 3: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15 (Range=6dB)
            ##     Address 2: 16-bit Offset for Vcm DAC values.  Data format: signed         (Range=6dB)
            ##     Address 1: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15 (Range=20dB)
            ##     Address 0: 16-bit Offset for Vcm DAC vauess.  Data format: signed         (Range=20dB)
            ##
            ##     The SRC_VCM_CAL_P register is the address pointer for this hydrant.
            ##     Offset LSB : Fullscale of DAC is +/- 4.096V: LSB= 8.192 / (2^16-1) = 125e-6V
            ##     Gain   LSB : 2 / (2^16) = 30.517578125e-6
            ##
            resources, step, text = find.resources("SRC_VCM_CAL")
            pins = params.pins.filter(channels=resources, step=step)
            nameLen = -max((pins.nameLen[0]+ 1), 4)
            resLen = -(max (9, pins.nameLen[2] + 1))
            tab = " "*4
            format = "%s%*s%5s%5s%4s%4s %*s%4s%15s%15s%15s%15s%15s%15s"
            SRC_VCM_CAL_DATA_OFFSET_LSB = PRISM.SRC_VCM_CAL_DATA_LSB_arr[1] ## 8.192 / 2**16
            SRC_VCM_CAL_DATA_GAIN_LSB   = PRISM.SRC_VCM_CAL_DATA_LSB_arr[0] ## 2.0   / 2**16

            print()
            print("SRC_VCM_CAL:")
            print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource", "E/D", "Offset 20dB", "Gain 20dB", "Offset 6dB", "Gain 6dB", "Offset Bypass", "Gain Bypass"))
            print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------", "---", "-----------", "---------", "----------", "--------", "-------------", "-----------"))
            for pin in pins:
                data = SRC_VCM_CAL(pin).read(0,6)
                reg = regfile(pin)
                cal_csr_src_vcm_cal_dis = (reg.peek(PRISM.CAL_CSR) & PRISM.CAL_CSR_SRC_VCM_CAL_DIS) >> PRISM.CAL_CSR_SRC_VCM_CAL_DIS_OFFSET
                cal_dis_str = ("Dis" if cal_csr_src_vcm_cal_dis else "Ena")

                if  params['format'] == 'default' or params['format'] == 'hexadecimal' or params['format'] == 'raw':
                    for ii in range(0, 6, 1):
                        data[ii] = "0x%04x" % ((data[ii] &  PRISM.SRC_VCM_CAL_DATA) >> PRISM.SRC_VCM_CAL_DATA_OFFSET)
                    pass

                if params['format'] == 'scientific' or params['format'] == 'general':
                    fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
                    for ii_offset in range(0, 6, 2):         ## even locations contains Offset
                        data[ii_offset] = fmtstr % scale((data[ii_offset] &  PRISM.SRC_VCM_CAL_DATA) >> PRISM.SRC_VCM_CAL_DATA_OFFSET, a0=0, a1=SRC_VCM_CAL_DATA_OFFSET_LSB, q=16, signed=True)
                    for ii_gain   in range(1, 6, 2):         ## odd  locations contains Gain
                        data[ii_gain]   = fmtstr % scale((data[ii_gain]   &  PRISM.SRC_VCM_CAL_DATA) >> PRISM.SRC_VCM_CAL_DATA_OFFSET, a0=0, a1=SRC_VCM_CAL_DATA_GAIN_LSB,   q=16, signed=False)
                    pass

                print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen , pin.channelName, cal_dis_str, data[0], data[1], data[2], data[3], data[4], data[5]))
            pass

        if display_SRC_DDS_ASF_CAL:
            ##
            ## The calibration polynomial is as follows:
            ##     calibrated = (SRC_DDS__ASF_CAL [RNG_SEL ]+ SRC_DDS_ASF_CAL [GAIN]* SRC_TONE_SEQ[ASF]).
            ##
            ##     The REL_AWG.RNG_SEL value specifies the Range index.
            ##     Address 5: 14-bit Gain   for DDS ASF  values.  Data format: unsigned Q1.13 (Range=Bypass)
            ##     Address 4: 14-bit Offset for DDS ASF  values.  Data format: signed         (Range=Bypass)
            ##     Address 3: 14-bit Gain   for DDS ASF  values.  Data format: unsigned Q1.13 (Range=6dB)
            ##     Address 2: 14-bit Offset for DDS ASF  values.  Data format: signed         (Range=6dB)
            ##     Address 1: 14-bit Gain   for DDS ASF  values.  Data format: unsigned Q1.13 (Range=20dB)
            ##     Address 0: 14-bit Offset for DDS ASF  values.  Data format: signed         (Range=20dB)
            ##     
            ##     The SRC_DDS_ASF_CAL_P register is the address pointer for this hydrant.
            ##     
            ##     LSB Offset =20mA/(2^14-1)= 1.2207776353537uA
            ##     LSB Gain = 2/2^14 = 1.220703125e-6
            ##     
            resources, step, text = find.resources("SRC_DDS_ASF_CAL")
            pins = params.pins.filter(channels=resources, step=step)
            nameLen = -max((pins.nameLen[0]+ 1), 4)
            resLen = -(max (9, pins.nameLen[2] + 1))
            tab = " "*4
            format = "%s%*s%5s%5s%4s%4s %*s%4s%15s%15s%15s%15s%15s%15s"
            SRC_DDS_ASF_CAL_DATA_OFFSET_LSB = PRISM.SRC_DDS_ASF_CAL_DATA_LSB_arr[1] ## 2.0 / (2**14 - 1)
            SRC_DDS_ASF_CAL_DATA_GAIN_LSB   = PRISM.SRC_DDS_ASF_CAL_DATA_LSB_arr[0] ## 2.0 / 2**14

            print()
            print("SRC_DDS_ASF_CAL:")
            print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource", "E/D", "Offset 20dB", "Gain 20dB", "Offset 6dB", "Gain 6dB", "Offset Bypass", "Gain Bypass"))
            print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------", "---", "-----------", "---------", "----------", "--------", "-------------", "-----------"))
            for pin in pins:
                data = SRC_DDS_ASF_CAL(pin).read(0,6)
                reg = regfile(pin)
                src_csr_dds_asf_cal_dis = (reg.peek(PRISM.SRC_CSR) & PRISM.SRC_CSR_DDS_ASF_CAL_DIS) >> PRISM.SRC_CSR_DDS_ASF_CAL_DIS_OFFSET
                cal_dis_str = ("Dis" if src_csr_dds_asf_cal_dis else "Ena")

                if  params['format'] == 'default' or params['format'] == 'hexadecimal' or params['format'] == 'raw':
                    for ii in range(0, 6, 1):
                        data[ii] = "0x%04x" % ((data[ii] &  PRISM.SRC_DDS_ASF_CAL_DATA) >> PRISM.SRC_DDS_ASF_CAL_DATA_OFFSET)
                    pass

                if params['format'] == 'scientific' or params['format'] == 'general':
                    fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
                    for ii_offset in range(0, 6, 2):         ## even locations contains Offset
                        data[ii_offset] = fmtstr % scale((data[ii_offset] &  PRISM.SRC_DDS_ASF_CAL_DATA) >> PRISM.SRC_DDS_ASF_CAL_DATA_OFFSET, a0=0, a1=PRISM.SRC_DDS_ASF_CAL_DATA_LSB, q=14, signed=True)
                    for ii_gain   in range(1, 6, 2):         ## odd  locations contains Gain
                        data[ii_gain]   = fmtstr % scale((data[ii_gain]   &  PRISM.SRC_DDS_ASF_CAL_DATA) >> PRISM.SRC_DDS_ASF_CAL_DATA_OFFSET, a0=0, a1=SRC_DDS_ASF_CAL_DATA_GAIN_LSB, q=14, signed=False)
                    pass

                print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen , pin.channelName, cal_dis_str, data[0], data[1], data[2], data[3], data[4], data[5]))
            pass


    ############################################################################
    @staticmethod
    def dig(params):
        display_DIG_ADC_CAL = True
        display_DIG_VCM_CAL = True
        digRegList = ('DIG_ADC_CAL', 'DIG_VCM_CAL', 'REG3', 'REG4', 'REG5')
        if any (s in params.args for s in digRegList):
            display_DIG_ADC_CAL     = 'DIG_ADC_CAL'     in params.args
            display_DIG_VCM_CAL     = 'DIG_VCM_CAL'     in params.args
            pass

        if display_DIG_ADC_CAL:
            ## The calibration polynomial is as follows:
            ## 
            ## Calibrated = DIG_ADC_CAL [OFFSET] + DIG_DAC_CAL [GAIN] * ADC_SAMPLE_RAW.
            ## The Cal table is index as {DIFF, SE_POL (always 0 if DIFF), TERM, GAIN}
            ## 
            ## SE-, HiZ:
            ## Address  0: 14-bit Offset.   Data format: signed             (1x)
            ## Address  1: 14-bit Gain.     Data format: unsigned Q1.13     (1x)
            ## Address  2: 14-bit Offset.   Data format: signed             (2x)
            ## Address  3: 14-bit Gain.     Data format: unsigned Q1.13     (2x)
            ## Address  4: 14-bit Offset.   Data format: signed             (5x)
            ## Address  5: 14-bit Gain.     Data format: unsigned Q1.13     (5x)
            ## Address  6: 14-bit Offset.   Data format: signed             (10x)
            ## Address  7: 14-bit Gain.     Data format: unsigned Q1.13     (10x)
            ## 
            ## SE-, TERM:
            ## Address  8: 14-bit Offset.   Data format: signed             (1x)
            ## Address  9: 14-bit Gain.     Data format: unsigned Q1.13     (1x)
            ## Address 10: 14-bit Offset.   Data format: signed             (2x)
            ## Address 11: 14-bit Gain.     Data format: unsigned Q1.13     (2x)
            ## Address 12: 14-bit Offset.   Data format: signed             (5x)
            ## Address 13: 14-bit Gain.     Data format: unsigned Q1.13     (5x)
            ## Address 14: 14-bit Offset.   Data format: signed             (10x)
            ## Address 15: 14-bit Gain.     Data format: unsigned Q1.13     (10x)
            ## 
            ## SE+, HiZ:
            ## Address 16: 14-bit Offset.   Data format: signed             (1x)
            ## Address 17: 14-bit Gain.     Data format: unsigned Q1.13     (1x)
            ## Address 18: 14-bit Offset.   Data format: signed             (2x)
            ## Address 19: 14-bit Gain.     Data format: unsigned Q1.13     (2x)
            ## Address 20: 14-bit Offset.   Data format: signed             (5x)
            ## Address 21: 14-bit Gain.     Data format: unsigned Q1.13     (5x)
            ## Address 22: 14-bit Offset.   Data format: signed             (10x)
            ## Address 23: 14-bit Gain.     Data format: unsigned Q1.13     (10x)
            ## 
            ## SE+, TERM:
            ## Address 24: 14-bit Offset.   Data format: signed             (1x)
            ## Address 25: 14-bit Gain.     Data format: unsigned Q1.13     (1x)
            ## Address 26: 14-bit Offset.   Data format: signed             (2x)
            ## Address 27: 14-bit Gain.     Data format: unsigned Q1.13     (2x)
            ## Address 28: 14-bit Offset.   Data format: signed             (5x)
            ## Address 29: 14-bit Gain.     Data format: unsigned Q1.13     (5x)
            ## Address 30: 14-bit Offset.   Data format: signed             (10x)
            ## Address 31: 14-bit Gain.     Data format: unsigned Q1.13     (10x)
            ## 
            ## DIFF, HiZ:
            ## Address 32: 14-bit Offset.   Data format: signed             (1x)
            ## Address 33: 14-bit Gain.     Data format: unsigned Q1.13     (1x)
            ## Address 34: 14-bit Offset.   Data format: signed             (2x)
            ## Address 35: 14-bit Gain.     Data format: unsigned Q1.13     (2x)
            ## Address 36: 14-bit Offset.   Data format: signed             (5x)
            ## Address 37: 14-bit Gain.     Data format: unsigned Q1.13     (5x)
            ## Address 38: 14-bit Offset.   Data format: signed             (10x)
            ## Address 39: 14-bit Gain.     Data format: unsigned Q1.13     (10x)
            ## 
            ## DIFF, TERM:
            ## Address 40: 14-bit Offset.   Data format: signed             (1x)
            ## Address 41: 14-bit Gain.     Data format: unsigned Q1.13     (1x)
            ## Address 42: 14-bit Offset.   Data format: signed             (2x)
            ## Address 43: 14-bit Gain.     Data format: unsigned Q1.13     (2x)
            ## Address 44: 14-bit Offset.   Data format: signed             (5x)
            ## Address 45: 14-bit Gain.     Data format: unsigned Q1.13     (5x)
            ## Address 46: 14-bit Offset.   Data format: signed             (10x)
            ## Address 47: 14-bit Gain.     Data format: unsigned Q1.13     (10x)
            ##
            
            resources, step, text = find.resources("DIG_ADC_CAL")
            pins = params.pins.filter(channels=resources, step=step)
            nameLen = -max((pins.nameLen[0]+ 1), 4)
            resLen = -(max (9, pins.nameLen[2] + 1))
            tab = " "*4
            format = "%s%*s%5s%5s%4s%4s %*s%16s%4s%15s%15s%15s%15s%15s%15s%15s%15s"
            DIG_ADC_CAL_DATA_GAIN_LSB = PRISM.DIG_ADC_CAL_DATA_LSB_arr[0] ## 2.0 / 2**14
            DIG_ADC_CAL_DATA_LSB      = PRISM.DIG_ADC_CAL_DATA_LSB_arr[1] ## 2.3 / 2**14

            print()
            print("DIG_ADC_CAL:")
            print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource", " Impedance/Mode", "E/D", "Offset (1x)", "Gain (1x)", "Offset (2x)", "Gain (2x)", "Offset (5x)", "Gain (5x)", "Offset (10x)", "Gain (10x)"))
            print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------", "---------------", "---", "-----------", "---------", "-----------", "---------", "-----------", "---------", "------------", "----------"))
            for pin in pins:
                data = DIG_ADC_CAL(pin).read(0, 48)
                reg = regfile(pin)
                cal_csr_dig_adc_cal_dis = (reg.peek(PRISM.CAL_CSR) & PRISM.CAL_CSR_DIG_ADC_CAL_DIS) >> PRISM.CAL_CSR_DIG_ADC_CAL_DIS_OFFSET
                cal_dis_str = ("Dis" if cal_csr_dig_adc_cal_dis else "Ena")

                if  params['format'] == 'default' or params['format'] == 'hexadecimal' or params['format'] == 'raw':
                    for ii in range(0, 48, 1):
                        data[ii] = "0x%04x" % ((data[ii] &  PRISM.DIG_ADC_CAL_DATA) >> PRISM.DIG_ADC_CAL_DATA_OFFSET)
                    pass

                if params['format'] == 'scientific' or params['format'] == 'general':
                    fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
                    for ii_offset in range(0, 48, 2):        ## even locations contains Offset
                        data[ii_offset] = fmtstr % scale((data[ii_offset] &  PRISM.DIG_ADC_CAL_DATA) >> PRISM.DIG_ADC_CAL_DATA_OFFSET, a0=0, a1=DIG_ADC_CAL_DATA_LSB,      q=14, signed=True)
                    for ii_gain   in range(1, 48, 2):        ## odd  locations contains Gain
                        data[ii_gain]   = fmtstr % scale((data[ii_gain]   &  PRISM.DIG_ADC_CAL_DATA) >> PRISM.DIG_ADC_CAL_DATA_OFFSET, a0=0, a1=DIG_ADC_CAL_DATA_GAIN_LSB, q=14, signed=False)
                    pass

                print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen , pin.channelName, " SE-, HiZ  [ 0]", cal_dis_str, data[ 0], data[ 1], data[ 2], data[ 3], data[ 4], data[ 5], data[ 6], data[ 7]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", " SE-, TERM [ 8]",          "", data[ 8], data[ 9], data[10], data[11], data[12], data[13], data[14], data[15]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", " SE+, HiZ  [16]",          "", data[16], data[17], data[18], data[19], data[20], data[21], data[22], data[23]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", " SE+, TERM [24]",          "", data[24], data[25], data[26], data[27], data[28], data[29], data[30], data[31]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", "DIFF, HiZ  [32]",          "", data[32], data[33], data[34], data[35], data[36], data[37], data[38], data[39]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", "DIFF, TERM [40]",          "", data[40], data[41], data[42], data[43], data[44], data[45], data[46], data[47]))
            pass

        if display_DIG_VCM_CAL:
            ##
            ## The calibration polynomial is as follows:
            ## 
            ## Calibrated = (DIG_VCM_CAL [OFFSET] + DIG_VCM_CAL[GAIN] * DAC_DIG_VCM_REF).
            ## The Cal table is index as {DIFF, SE_POL (always 0 if DIFF), TERM, GAIN}
            ## 
            ## SE-, HiZ:
            ## Address  0: 16-bit Offset for Vcm DAC values.  Data format: signed             (1x)
            ## Address  1: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
            ## Address  2: 16-bit Offset for Vcm DAC values.  Data format: signed             (2x)
            ## Address  3: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
            ## Address  4: 16-bit Offset for Vcm DAC values.  Data format: signed             (5x)
            ## Address  5: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
            ## Address  6: 16-bit Offset for Vcm DAC values.  Data format: signed             (10x)
            ## Address  7: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
            ## 
            ## SE-, TERM:
            ## Address  8: 16-bit Offset for Vcm DAC values.  Data format: signed             (1x)
            ## Address  9: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
            ## Address 10: 16-bit Offset for Vcm DAC values.  Data format: signed             (2x)
            ## Address 11: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
            ## Address 12: 16-bit Offset for Vcm DAC values.  Data format: signed             (5x)
            ## Address 13: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
            ## Address 14: 16-bit Offset for Vcm DAC values.  Data format: signed             (10x)
            ## Address 15: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
            ## 
            ## SE+, HiZ:
            ## Address 16: 16-bit Offset for Vcm DAC values.  Data format: signed             (1x)
            ## Address 17: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
            ## Address 18: 16-bit Offset for Vcm DAC values.  Data format: signed             (2x)
            ## Address 19: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
            ## Address 20: 16-bit Offset for Vcm DAC values.  Data format: signed             (5x)
            ## Address 21: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
            ## Address 22: 16-bit Offset for Vcm DAC values.  Data format: signed             (10x)
            ## Address 23: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
            ## 
            ## SE+, TERM:
            ## Address 24: 16-bit Offset for Vcm DAC values.  Data format: signed             (1x)
            ## Address 25: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
            ## Address 26: 16-bit Offset for Vcm DAC values.  Data format: signed             (2x)
            ## Address 27: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
            ## Address 28: 16-bit Offset for Vcm DAC values.  Data format: signed             (5x)
            ## Address 29: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
            ## Address 30: 16-bit Offset for Vcm DAC values.  Data format: signed             (10x)
            ## Address 31: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
            ## 
            ## DIFF, HiZ:
            ## Address 32: 16-bit Offset for Vcm DAC values.  Data format: signed             (1x)
            ## Address 33: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
            ## Address 34: 16-bit Offset for Vcm DAC values.  Data format: signed             (2x)
            ## Address 35: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
            ## Address 36: 16-bit Offset for Vcm DAC values.  Data format: signed             (5x)
            ## Address 37: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
            ## Address 38: 16-bit Offset for Vcm DAC values.  Data format: signed             (10x)
            ## Address 39: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
            ## 
            ## DIFF, TERM:
            ## Address 40: 16-bit Offset for Vcm DAC values.  Data format: signed             (1x)
            ## Address 41: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (1x)
            ## Address 42: 16-bit Offset for Vcm DAC values.  Data format: signed             (2x)
            ## Address 43: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (2x)
            ## Address 44: 16-bit Offset for Vcm DAC values.  Data format: signed             (5x)
            ## Address 45: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (5x)
            ## Address 46: 16-bit Offset for Vcm DAC values.  Data format: signed             (10x)
            ## Address 47: 16-bit Gain   for Vcm DAC values.  Data format: unsigned Q1.15     (10x)
            ##
            
            resources, step, text = find.resources("DIG_VCM_CAL")
            pins = params.pins.filter(channels=resources, step=step)
            nameLen = -max((pins.nameLen[0]+ 1), 4)
            resLen = -(max (9, pins.nameLen[2] + 1))
            tab = " "*4
            format = "%s%*s%5s%5s%4s%4s %*s%16s%4s%15s%15s%15s%15s%15s%15s%15s%15s"
            DIG_VCM_CAL_DATA_GAIN_LSB = PRISM.DIG_VCM_CAL_DATA_LSB_arr[0] ## = 30.5e-6 = 2.0 / 2**16
            DIG_VCM_CAL_DATA_LSB      = PRISM.DIG_VCM_CAL_DATA_LSB_arr[1] ## =  125e-6 = 8.192 / 2**16

            print()
            print("DIG_VCM_CAL:")
            print(format % (tab, nameLen, "Pin", "Site", "Slot", "Seg",  "Ch", resLen, "Resource", " Impedance/Mode", "E/D", "Offset (1x)", "Gain (1x)", "Offset (2x)", "Gain (2x)", "Offset (5x)", "Gain (5x)", "Offset (10x)", "Gain (10x)"))
            print(format % (tab, nameLen, "---", "----", "----", "---", "---", resLen, "--------", "---------------", "---", "-----------", "---------", "-----------", "---------", "-----------", "---------", "------------", "----------"))
            for pin in pins:
                data = DIG_VCM_CAL(pin).read(0, 48)
                reg = regfile(pin)
                cal_csr_dig_vcm_cal_dis = (reg.peek(PRISM.CAL_CSR) & PRISM.CAL_CSR_DIG_VCM_CAL_DIS) >> PRISM.CAL_CSR_DIG_VCM_CAL_DIS_OFFSET
                cal_dis_str = ("Dis" if cal_csr_dig_vcm_cal_dis else "Ena")

                if  params['format'] == 'default' or params['format'] == 'hexadecimal' or params['format'] == 'raw':
                    for ii in range(0, 48, 1):
                        data[ii] = "0x%04x" % ((data[ii] &  PRISM.DIG_VCM_CAL_DATA) >> PRISM.DIG_VCM_CAL_DATA_OFFSET)
                    pass

                if params['format'] == 'scientific' or params['format'] == 'general':
                    fmtstr = {'scientific':"%e",'general':"%g"} [ params['format'] ]
                    for ii_offset in range(0, 48, 2):        ## even locations contains Offset
                        data[ii_offset] = fmtstr % scale((data[ii_offset] &  PRISM.DIG_VCM_CAL_DATA) >> PRISM.DIG_VCM_CAL_DATA_OFFSET, a0=0, a1=DIG_VCM_CAL_DATA_LSB,      q=16, signed=True)
                    for ii_gain   in range(1, 48, 2):        ## odd  locations contains Gain
                        data[ii_gain]   = fmtstr % scale((data[ii_gain]   &  PRISM.DIG_VCM_CAL_DATA) >> PRISM.DIG_VCM_CAL_DATA_OFFSET, a0=0, a1=DIG_VCM_CAL_DATA_GAIN_LSB, q=16, signed=False)
                    pass

                print(format % (tab, nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, resLen , pin.channelName, " SE-, HiZ  [ 0]", cal_dis_str, data[ 0], data[ 1], data[ 2], data[ 3], data[ 4], data[ 5], data[ 6], data[ 7]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", " SE-, TERM [ 8]",          "", data[ 8], data[ 9], data[10], data[11], data[12], data[13], data[14], data[15]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", " SE+, HiZ  [16]",          "", data[16], data[17], data[18], data[19], data[20], data[21], data[22], data[23]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", " SE+, TERM [24]",          "", data[24], data[25], data[26], data[27], data[28], data[29], data[30], data[31]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", "DIFF, HiZ  [32]",          "", data[32], data[33], data[34], data[35], data[36], data[37], data[38], data[39]))
                print(format % (tab, nameLen,       "",       "",       "",      "",          "", resLen ,              "", "DIFF, TERM [40]",          "", data[40], data[41], data[42], data[43], data[44], data[45], data[46], data[47]))
            pass

    ############################################################################
    @staticmethod
    def enable(params):
        enable_SRC_VOS_CAL = True
        enable_SRC_VCM_CAL = True
        enable_SRC_DDS_ASF_CAL = True
        enable_DIG_ADC_CAL = True
        enable_DIG_VCM_CAL = True
        regList = ('SRC_VOS_CAL', 'SRC_VCM_CAL', 'SRC_DDS_ASF_CAL', 'DIG_ADC_CAL', 'DIG_VCM_CAL', 'REG6', 'REG7')
        if any (s in params.args for s in regList):
            enable_SRC_VOS_CAL     = 'SRC_VOS_CAL'     in params.args
            enable_SRC_VCM_CAL     = 'SRC_VCM_CAL'     in params.args
            enable_SRC_DDS_ASF_CAL = 'SRC_DDS_ASF_CAL' in params.args
            enable_DIG_ADC_CAL     = 'DIG_ADC_CAL'     in params.args
            enable_DIG_VCM_CAL     = 'DIG_VCM_CAL'     in params.args
            pass

        if enable_SRC_VOS_CAL:
            regValue = (PRISM.CAL_CSR_SRC_VOS_CAL_DIS_WE | (0 << PRISM.CAL_CSR_SRC_VOS_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if enable_SRC_VCM_CAL:
            regValue = (PRISM.CAL_CSR_SRC_VCM_CAL_DIS_WE | (0 << PRISM.CAL_CSR_SRC_VCM_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if enable_SRC_DDS_ASF_CAL:
            regValue = (PRISM.SRC_CSR_DDS_ASF_CAL_DIS_WE | (0 << PRISM.SRC_CSR_DDS_ASF_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "SRC_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if enable_DIG_ADC_CAL:
            regValue = (PRISM.CAL_CSR_DIG_ADC_CAL_DIS_WE | (0 << PRISM.CAL_CSR_DIG_ADC_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if enable_DIG_VCM_CAL:
            regValue = (PRISM.CAL_CSR_DIG_VCM_CAL_DIS_WE | (0 << PRISM.CAL_CSR_DIG_VCM_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

    ############################################################################
    @staticmethod
    def disable(params):
        disable_SRC_VOS_CAL = True
        disable_SRC_VCM_CAL = True
        disable_SRC_DDS_ASF_CAL = True
        disable_DIG_ADC_CAL = True
        disable_DIG_VCM_CAL = True
        regList = ('SRC_VOS_CAL', 'SRC_VCM_CAL', 'SRC_DDS_ASF_CAL', 'DIG_ADC_CAL', 'DIG_VCM_CAL', 'REG6', 'REG7')
        if any (s in params.args for s in regList):
            disable_SRC_VOS_CAL     = 'SRC_VOS_CAL'     in params.args
            disable_SRC_VCM_CAL     = 'SRC_VCM_CAL'     in params.args
            disable_SRC_DDS_ASF_CAL = 'SRC_DDS_ASF_CAL' in params.args
            disable_DIG_ADC_CAL     = 'DIG_ADC_CAL'     in params.args
            disable_DIG_VCM_CAL     = 'DIG_VCM_CAL'     in params.args
            pass

        if disable_SRC_VOS_CAL:
            regValue = (PRISM.CAL_CSR_SRC_VOS_CAL_DIS_WE | (1 << PRISM.CAL_CSR_SRC_VOS_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if disable_SRC_VCM_CAL:
            regValue = (PRISM.CAL_CSR_SRC_VCM_CAL_DIS_WE | (1 << PRISM.CAL_CSR_SRC_VCM_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if disable_SRC_DDS_ASF_CAL:
            regValue = (PRISM.SRC_CSR_DDS_ASF_CAL_DIS_WE | (1 << PRISM.SRC_CSR_DDS_ASF_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "SRC_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if disable_DIG_ADC_CAL:
            regValue = (PRISM.CAL_CSR_DIG_ADC_CAL_DIS_WE | (1 << PRISM.CAL_CSR_DIG_ADC_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

        if disable_DIG_VCM_CAL:
            regValue = (PRISM.CAL_CSR_DIG_VCM_CAL_DIS_WE | (1 << PRISM.CAL_CSR_DIG_VCM_CAL_DIS_OFFSET)) & 0xFFFFFFFF
            params.args = [ "poke", "CAL_CSR", "0x%08x" % regValue]
            params.update({'all': True})
            poke(params)
            pass

    ############################################################################
    @staticmethod
    def usage(params):
        print(registry['help']['commands']['cal'])

    ############################################################################
    @staticmethod
    def dispatch(params):
        if   "src"     in params['args']: CAL.src(params)
        elif "dig"     in params['args']: CAL.dig(params)
        elif "enable"  in params['args']: CAL.enable(params)
        elif "disable" in params['args']: CAL.disable(params)
        else: CAL.usage(params)
        pass


################################################################################
################################################################################

registry['commands']['cal'] = CAL.dispatch, "Calibration commands"
registry['help']['commands']['cal'] = """
    cal src [options] [<REG1> <REG2> ...] - Displays SRC calibration setup (SRC_VOS_CAL, SRC_VCM_CAL, SRC_DDS_ASF_CAL)
    cal dig [options] [<REG1> <REG2> ...] - Displays DIG calibration setup (DIG_ADC_CAL, DIG_VCM_CAL)
    cal enable  [<REG1> <REG2> ...]       - Enable  SRC/DIG calibration (SRC_VOS_CAL, SRC_VCM_CAL, SRC_DDS_ASF_CAL, DIG_ADC_CAL, DIG_VCM_CAL)
    cal disable [<REG1> <REG2> ...]       - Disable SRC/DIG calibration (SRC_VOS_CAL, SRC_VCM_CAL, SRC_DDS_ASF_CAL, DIG_ADC_CAL, DIG_VCM_CAL)

        Options:
            --format = raw/hexadecimal/default, scientific, general
            --raw      same as --format = raw
            --sci      same as --format = scientific

Examples:
    prism cal src --pins=<PinName>   - To display all SRC calibration setup for given <PinName>
    prism cal src SRC_VCM_CAL        - To display SRC calibration setup for SRC_VCM_CAL
    prism cal dig                    - To display all DIG calibration setup
    prism cal dig DIG_ADC_CAL        - To display DIG calibration setup for DIG_ADC_CAL
    prism cal disable                - To disable all SRC/DIG calibration
    prism cal enable SRC_VCM_CAL     - To enable calibration for SRC_VCM_CAL
"""

################################################################################
