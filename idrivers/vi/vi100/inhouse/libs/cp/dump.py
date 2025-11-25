#!/usr/bin/python3
import os, sys, re, time

from ..generic.registry import registry, Registry
from ..generic import common
from  .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
#from .dumperutil import findpath, uniqueslots
from .constants import *
import timeit
from decimal import Decimal, ROUND_HALF_UP
from .dumpers import *

class Vi100DUMP:
    _MAX_SAMPLES_ = 0x1B8000 # 1.7M samples (1802240)

    @staticmethod
    def dump(params):
        '''
        vi100 dump [-type=mem] [-start=offset] [-samples=num] [-columns=numCol] [-format=hex] [-filename="file.csv"|"file.txt"]
        // type defaults to mem (this means process DDR without regard to future segmenting of the DDR into different purposes);
        // in the future we will consider adding other types (e.g. capture, source, frw, etc) and when we do other formats may also get defined.
        // start location defaults to 0; optional -start=offset overrides the start location. offset can be specified in decimal or hex.
        // sample count defaults to 128; optional -samples=num overrides the sample count; num can be specified in decimal or hex.
        // numCol defaults to 8; optional -columns=numCol overrides this value; -columns is used for display of data to the screen.
        // format defaults to hex; in future sprints we may add other formats.
        ex:
            vi100 dump mem -start=0 -samples=0x40 -columns=8 -format=hex -filename=test.csv -slot=7 -pin=vi2a

        '''
        Vi100DUMP.help()
        return True
    
    @staticmethod
    def help(params = None):
        print (Vi100DUMP.dump.__doc__)
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            Vi100DUMP._listCommands(verbose)
        return True

    @staticmethod
    def dispatch(params):
        params['args'].remove("dump")
        for opt in params['options']:
            params['args'].append(opt)
            if '--display' in opt:
                params['args'].append("display")
        printHelp = True
        for funcName in params['args']:
            if funcName[0] == '_' or funcName[0] == '-':
                continue
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in Vi100DUMP.__dict__:
                    print ("%s" %(Vi100DUMP.__dict__[funcName].__func__.__doc__))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in Vi100DUMP.__dict__:
                result = Vi100DUMP.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print ("%s" %(Vi100DUMP.__dict__[funcName].__func__.__doc__))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print ("skipping unknown dump command: %s" % (funcName))
        if printHelp is True:
            Vi100DUMP.help(params)
    
    @staticmethod
    def mem(params):
        start = params['start']
        samples = params['samples']
        columns = params['columns']
        format = params['format']
        filename = params['filename']
        completedPin = []
        completedSlot = []

        if not (format == DEFAULT or format == 'hex' or format == 'dec' or format == 'general' ):
            print ("****Error****: invalid -format option.  Valid format options are hex, dec, and general")
            return

        if start is None:
            start = 0
        if samples is None:
            samples = 128
        if columns is None:
            columns = 8
        if columns < 1:
            print ("****Error****: number of columns %s is less than 1" % (columns))
            return False
        if format == DEFAULT:
            format = HEX

        if samples < 1:
            print ("****Error****: number of samples %s is less than 1" % (samples))
            return False
        if samples > Vi100DUMP._MAX_SAMPLES_:
            print ("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, Vi100DUMP._MAX_SAMPLES_))
            return False
        if start < 0:
            print ("****Error****: starting sample offset %s is less than 0" % (start))
            return False
        if start >= Vi100DUMP._MAX_SAMPLES_:
            print ("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, Vi100DUMP._MAX_SAMPLES_))
            return False
        if (start + samples) > Vi100DUMP._MAX_SAMPLES_:
            print ("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, Vi100DUMP._MAX_SAMPLES_))
            return False
        
        return Vi100DUMP._dump_mem(params, start, samples, columns, format, filename)

    @staticmethod
    def _dump_mem(params, start, samples, columns, format, name):
        export = True
        saveFirstChanOnly = False
        if name is None:
            export = False
        else:
            if len(name) >= 5 and (name[-5:] == ".awav" or name[-4:] == ".csv"):
                saveFirstChanOnly = True

        if format in (DEC, GENERAL):
            twos_complement = True
        else:
            twos_complement = False

        pins = params.pins
        prevSlot = -1
        mode = 'w'
        completedResource = []
        samplesPerAddr = 1
        for slot, seg, chan, pin in  params.pins.pinContext:
            channel = str(int((seg - 1) * 16 + (pin.channel / 2) + 1))
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                if prevSlot != -1 and saveFirstChanOnly is True:
                    print ("Warning: only one chan was saved to file %s" % (name))
                    return
                reg = getRegister()
                reg.setResource(getResource(pin))
                #startTime = timeit.default_timer()
                data2 = []
                data = []
                status, data, data2, startAddress = Vi100DUMP._get_data(channel, reg, start, samples, format, twos_complement, data, data2)
                #print("data:%s data2:%s" % (data, data2))
                #endTime = timeit.default_timer()
                #print ("Read data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime)))
                if export is True:
                    units ='Volts'
                    retVal, reason = exportData(data, name, units, columns, format, lsb=0.001)

                if export is False or (retVal is False and reason == UNKNOWN_FORMAT):
                    retVal = dumpData(data, format, columns, startAddress, samples, lsb=0.001, filename=name, samplesPerAddr=samplesPerAddr, slot=slot, seg=seg, mode=mode, chan=pin, site=pin.site)
                    if retVal is False:
                        return retVal
                    export = False
                    saveFirstChanOnly = False
                prevSlot = slot
                mode = 'a+'
                if (retVal) and (name is not None):
                    print ("Saved from slot %s seg %s chan %s to file: %s" % (slot, seg, channel, name))
                elif params['verbose'] >= 1:
                    print ("Dumped memory from slot %s seg %s chan %s to console" % (slot, seg, channel))
                completedResource.append(rsrcName)
        return retVal

    @staticmethod
    def _get_data(pin, reg, start, samples, format, twos_complement, newData, data2, plot=False):
        ddrChOffset = reg.read(VIC.DDR_CH_OFFSET)
        if (int(pin, base=10) > 16):
            baseAddress = ((int(pin, base=10) - 1 - 16) * ddrChOffset) & 0xffffffff
        else:
            baseAddress = ((int(pin, base=10) - 1) * ddrChOffset) & 0xffffffff
        startAddress = baseAddress + start
        reg.write(VIC.DDRDAT_P, startAddress)
        newData = []
        data2 = []
        data = reg.dmaRead(VIC.DDRDAT, samples)
        count = 0
        for raw_data in data:
            if (count >= samples):
                break
            #raw_data = 0x00020001 * count * int(pin, base=10)
            raw_data &= 0xffffffff
            newData.append(raw_data)
            count += 1
        return True, newData, data2, startAddress



registry['commands']['dump'] = Vi100DUMP.dispatch, "Displays DDR information"
registry['help']['commands']['dump'] = Vi100DUMP.dump.__doc__
