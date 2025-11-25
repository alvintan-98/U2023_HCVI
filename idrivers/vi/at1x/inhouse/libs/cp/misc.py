##!/usr/bin/python3
#import sys, os
#from  ..generic.utils import mem32,clamp,dump
#from ..generic.registry import registry
#from  .regfile import regfile
#from  .tbus import CHEZ
#from  .params import Params
#from  .mem import *
#import matplotlib.pyplot as plt
#
#class rdict(dict):
#    """recursive dictionary"""
#    def __missing__(self, key):
#        value = self[key] = type(self)()
#        return value
#
#    def dump(self):
#        pprint.pprint(self)
#
#################################################################################
##
#def float2fixed(data, range=100, q = 16):
#    clamp(data, -range, range)
#    data = int(float(data) * (2 ** (q - 1) - 1) / range) & (2 ** q - 1)
#    return data
#    
#
#def fixed2float(data, q = 16, range=100):
#    if data & (2 ** (q - 1)): data = -(~data & (2 ** (q - 1) - 1))
#    data = float(data)*range/(2 ** (q - 1) - 1)
#    return data
#
#def dacToV(dacVal):
#    if dacVal & 0x8000: dacVal = -(~dacVal & 0x7FFF)
#    v = float(dacVal)*100/(2**15-1)
#    return v
#
#
#################################################################################
##
#def forceV(params):
#    defaults = Params()
#    pins = params.pins
#    voltage = float(params['args'][1])
#    
#    
#
#
#################################################################################
##
#def memAPI(params):
#
#    defaults = Params()
#
#    pin = params.pins[0]
#    arg = params['args'][1]
#    arg = arg.upper()
#
#    if arg == 'WFMS':
#        mem = WFMS(slot = pin.slot, seg = pin.seg, pin = pin.channel)
#    elif arg == 'BDMS':
#        mem = BDMS(slot = pin.slot, seg = pin.seg, pin = pin.channel)
#    else:
#        return
#    
#
#    defaults.update('addr', 0)
#    defaults.update('num', mem.size())
#    defaults.update(params)
#    
#
#    if arg == 'WFMS':
#        addr = min(mem.size(), defaults['addr']);
#        num = min(mem.size() - addr, defaults['num']);
#    elif arg == 'BDMS':
#        addr = min(mem.size() / 3, defaults['addr'] * 3);
#        num = min(mem.size() / 3 - addr, defaults['num'] * 3);
#
#    
#        if '--test' in params['options']:
#            mem.test(addr = addr, num = num)
#        if '--clear' in params['options']:
#            mem.clear(addr = addr, num = num)
#        
#
#    if defaults['format'] == 'raw':
#        if '--dump' in params['options']:
#            mem.dump(addr = addr, num = num)        
#    elif defaults['format'] == 'default' or defaults['format'] == 'float':
#        if arg == 'WFMS':
#            pass
#        elif arg == 'BDMS':
#            BdmsTest(params)
#            data = mem.read(addr = addr, num = num);
#  #          dump(data)
#            print "%8s%6s%6s%15s%17s%13s%16s%12s" % ("ADDRESS", "PD_EN", "OI_EN", "CURRENT LIMIT", "HOLD OFF PERIOD", "SAMPLE SIZE", "SAMPLE INERVAL", "VOLTAGE")
#            print "%8s%6s%6s%15s%17s%13s%16s%12s" % ("-------", "-----", "-----", "-------------", "---------------", "-----------", "--------------", "-------")
#            
#            for i in range(num / 3):
# #               print '---', i,  data[i * 3 + 0],data[i * 3 + 1],data[i * 3 + 2]
#                PD_EN = (data[i * 3 + 2] >> 18) & 1
#                OI_EN = (data[i * 3 + 2] >> 17) & 1
#                CURRENT_LIMIT = (data[i * 3 + 2] >> 0) & 0x1FFFF
#                HOLD_OFF_PERIOD = (data[i * 3 + 1] >> 0) & 0x1FFF
#                SAMPLES_SIZE = (data[i * 3 + 1] >> 13) & 0x3FF
#                SAMPLE_INTERVAL = (data[i * 3 + 0] >> 16) & 0xFFF
#                VOLTAGE = (data[i * 3 + 0] >> 0) & 0xFFFF
#
#                CURRENT_LIMIT = fixed2float(CURRENT_LIMIT, 17, 5e-3)
#                VOLTAGE = fixed2float(VOLTAGE, 16, 100)
#                print "%8s%6s%6s%15s%17s%13s%16s%12s" % (i + addr / 2, PD_EN, OI_EN, '{0:15.6f}'.format(CURRENT_LIMIT), HOLD_OFF_PERIOD, SAMPLES_SIZE, SAMPLE_INTERVAL, '{0:12.6f}'.format(VOLTAGE))
#            pass
#
#    elif defaults['format'] == 'hex':
#        if arg == 'WFMS':
#            pass
#        elif arg == 'BDMS':
#            BdmsTest(params)
#            data = mem.read(addr = addr, num = num);
#            print "%8s%6s%6s%15s%17s%13s%16s%12s" % ("ADDRESS", "PD_EN", "OI_EN", "CURRENT LIMIT", "HOLD OFF PERIOD", "SAMPLE SIZE", "SAMPLE INERVAL", "VOLTAGE")
#            print "%8s%6s%6s%15s%17s%13s%16s%12s" % ("-------", "-----", "-----", "-------------", "---------------", "-----------", "--------------", "-------")
#            for i in range(num / 3):
##                print '---', data[i * 3 + 0],data[i * 3 + 1],data[i * 3 + 2]
#                PD_EN = (data[i * 3 + 2] >> 18) & 1
#                OI_EN = (data[i * 3 + 2] >> 17) & 1
#                CURRENT_LIMIT = (data[i * 3 + 2] >> 0) & 0x1FFFF
#                HOLD_OFF_PERIOD = (data[i * 3 + 1] >> 0) & 0x1FFF
#                SAMPLES_SIZE = (data[i * 3 + 1] >> 13) & 0x3FF
#                SAMPLE_INTERVAL = (data[i * 3 + 0] >> 16) & 0xFFF
#                VOLTAGE = (data[i * 3 + 0] >> 0) & 0xFFFF
#                
#                print "%8s%6s%6s%15s%17s%13s%16s%12s" % (i + addr / 2, PD_EN, OI_EN, "0x%08X" % CURRENT_LIMIT, HOLD_OFF_PERIOD, SAMPLES_SIZE, SAMPLE_INTERVAL, "0x%08X" % VOLTAGE)
#            pass
#
#
#    elif defaults['format'] == 'plot':
#        data = mem.read(addr = addr, num = num);
#        voltage = [0.0] * (num / 2)
#        for i in range(num / 2):
#            VOLTAGE = (data[i * 2 + 0] >> 0) & 0xFFFF
#            voltage[i] = float(VOLTAGE) / 2 ** 16 * 100 * 2 - 100
#
#        plt.plot(voltage)
#        plt.show()
#        pass
#
#
#################################################################################
##
#class BD_FORCE:
#
#    @staticmethod
#    def description():
#        return ['%11s' % ('Voltage',),'%11s' % ('----------',)]
#
#    @staticmethod
#    def decode(BD_FORCE):
#
#        VAL = fixed2float((BD_FORCE & 0xffff) >> 0,q=16,range=100)
#        return ['{0:11.6f}'.format(VAL)]
#
#registry['decoders']['custom']['BD_FORCE']       = BD_FORCE.description, BD_FORCE.decode
#################################################################################
##
#def negArgs(params):
#
#    defaults = Params()
#
#class Wavelet(object):
#    def __init__(self, pd=1, oi=1, hold= 7, cl = 5e-3, samples=1, interval = 1, voltage=0.0):
#        self.pd = pd
#        self.oi = oi
#        self.cl = cl
#        self.hold = hold
#        self.samples = samples
#        self.interval = interval
#        self.voltage  = voltage  
#    
#
#def BdmsTest(params):
#    defaults = Params()
#    sequence = [];
#    sequence.append(Wavelet(pd=1,hold=4,voltage=10.0,cl=0.001))
#    sequence.append(Wavelet(pd=0,voltage=2.0,cl=0.0005))
#    sequence.append(Wavelet(pd=1,hold=15,voltage=-2.0))
#
#    pin = params.pins[0]
#    mem = BDMS(slot = pin.slot, seg = pin.seg, pin = pin.channel)
#    
#    data = [0]* (len(sequence)* 3)
#    
#    for i in range(len(sequence)):
#        wavelet = sequence[i]
#        #print wavelet.voltage, float2fixed(wavelet.voltage,100,16)
#        data[i * 3 + 0] = (float2fixed(wavelet.voltage, 100, 16) <<0)  | ((wavelet.interval & 0xFFF)<<16)  
#        data[i * 3 + 1] = ((wavelet.hold & 0x1FFF)<<0) | ((wavelet.samples & 0x3FF)<<13)
#        data[i * 3 + 2] = (float2fixed(wavelet.cl, 0.005, 17) << 0)  | ((wavelet.pd & 1 ) << 18)  | ((wavelet.oi & 1 ) << 17)
#    mem.write(addr=0, data =data)
#    
#################################################################################
##
#registry['commands']['mem'] = memAPI, "memory"
#registry['commands']['neg'] = negArgs, "top secret"
#registry['commands']['fv'] =  forceV, "force V"
