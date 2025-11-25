#!/usr/bin/python3
import os, sys, re
from array import *
from ..generic.registry import registry, Registry
from ..generic import common
from ..generic import regaddr
from  .tbus import *
from .peek import peek
from .poke import poke
from .regfile import *
from .constants import *
from .plotters import *
import InstrGeneric
from InstrGeneric import TesterBus
from TesterBus    import CAP

from .dumperutil import findpath, uniqueslots

from decimal import Decimal, ROUND_HALF_UP

import struct
import time
import timeit
import numpy as np
from matplotlib.ticker import EngFormatter

from . import dumpers

from .common import WdspCommon

class WdspUTP:
    _SLEEP_TIME_ = 0.0001 # 0.1ms
    _BUSY_SLEEP_ = 0.01 # 10ms
    _MAX_SAMPLES_ = 0x80000000 # 2 Gig (2,147,483,648)
    _MIN_AVERAGE_COUNT_ = 1
    _MAX_AVERAGE_COUNT_ = 65535
    _MIN_LOOP_COUNT_ = 1
    _MAX_LOOP_COUNT_ = 65535

    _DDC_ADRS_ = { 0 : (0x310, 0x311, 0x0327)
                  ,1 : (0x330, 0x331, 0x0347)
                  ,2 : (0x350, 0x351, 0x0367)
                  ,3 : (0x370, 0x371, 0x0387)
                 }
    _DDC_DECIMATION_WIDTH_ = 0x7
    _DDC_DECIMATION_CHECK_SECOND_REGISTER_ = _DDC_DECIMATION_WIDTH_
    _DDC_DECIMATION_WIDTH_SECOND_REGISTER_ = 0xf
    _DDC_DECIMATION_OFFSET_SECOND_REGISTER_ = 4
    _DDC_DECIMATION_COMPLEX_REAL_ENABLE_ = 0x8 #bit 4

    #        complex to real :                  enabled, disabled
    _DDC_DECIMATION_FIRST_REG_VALUES_ = { 0x0 : ( 2,  4)
                                         ,0x1 : ( 4,  8)
                                         ,0x2 : ( 8, 16)
                                         ,0x3 : ( 1,  2)
                                         ,0x4 : ( 3,  6)
                                         ,0x5 : ( 6, 12)
                                         ,0x6 : (12, 24)
                                        }
    #Only cover complex to real disabled. If enabled just multiply by 2
    _DDC_DECIMATION_FIRST_REG_RATIOS_ = {v[1]: k for k, v in list(_DDC_DECIMATION_FIRST_REG_VALUES_.items())}

    _DDC_DECIMATION_SECOND_REG_VALUES_ = { 0x0 : (24, 48)
                                          ,0x2 : ( 5, 10)
                                          ,0x3 : (10, 20)
                                          ,0x4 : (20, 40)
                                          ,0x7 : ( 3,  3)
                                          ,0x8 : (15, 15)
                                          ,0x9 : (30, 30)
                                         }
    #Only cover complex to real disabled. If enabled will require more work than first reg values
    _DDC_DECIMATION_SECOND_REG_RATIOS_ = {v[1]: k for k, v in list(_DDC_DECIMATION_SECOND_REG_VALUES_.items())}

    _MAX_FTW_ = 1 << 48
    _CLK1074_ = 1 << 30
    _DIG_DIVISOR_ = 16
    _DIG_FACTOR_ = _MAX_FTW_/float(_CLK1074_ * _DIG_DIVISOR_)

    _CHIP_DECIMATION_WIDTH_  = 0xf
    _CHIP_DECIMATION_RATIOS_ = { 0x00 : 1 #pg 103
                                ,0x01 : 2
                                ,0x08 : 3
                                ,0x02 : 4
                                ,0x05 : 5
                                ,0x09 : 6
                                ,0x03 : 8
                                ,0x06 : 10
                                ,0x0a : 12
                                ,0x07 : 15
                                ,0x04 : 16
                                ,0x0d : 20
                                ,0x0b : 24
                                ,0x0e : 30
                                ,0x0f : 40
                                ,0x0c : 48
                               }
    _CHIP_DECIMATION_RATIOS_TO_VALS_ = {v: k for k, v in list(_CHIP_DECIMATION_RATIOS_.items())}

#                   Addr     Exp   Read   Flag  Register
    _UTP_DICT_ = {  0x0100: [0x00000004, 0x0000, "", "SAIL_STATUS"]
                  , 0x02DC: [0x00000000, 0x0000, "", "DIG_UTP_CSR"]
                  , 0x02E0: [0x00000000, 0x0000, "", "DIG_UTP_START_ADR"]
                  , 0x02E8: [0x00011111, 0x0000, "", "DIG_UTP_DBG"]
                  , 0x02EC: [0x00000000, 0x0000, "", "DIG_UTP_MULT_FAC0"]
                  , 0x02F0: [0x00000000, 0x0000, "", "DIG_UTP_MULT_FAC1"]
                  , 0x02F4: [0x00000000, 0x0000, "", "DIG_UTP_RDREQ_CNT"]
                  , 0x02F8: [0x00000001, 0x0000, "", "DIG_UTP_DBG2"]
                 }
    _SORTED_UTP_DICT_ = sorted(list(_UTP_DICT_.items()), key=operator.itemgetter(0))

#                         Addr      Exp     Read   Flag  Register              Exp     Read   Flag  Register
    _UTP_LOCAL_DICT_ = {  0x0200: [[0x0000, 0x0000, "", "DIG_STATUS"],        [0x0000, 0x0000, "", "DIG_STATUS"]]
                        , 0x0204: [[0x1000, 0x0000, "", "DIG_CONTROL"],       [0x1008, 0x0000, "", "DIG_CONTROL"]]
                        , 0x0260: [[0x0000, 0x0000, "", "DIG_CAPTURE_SZ"],    [0x0000, 0x0000, "", "DIG_CAPTURE_SZ"]]
                        , 0x0264: [[0x0000, 0x0000, "", "DIG_CAPTURE_ADR"],   [0x0000, 0x0000, "", "DIG_CAPTURE_ADR"]]
                        , 0x0268: [[0x0000, 0x0000, "", "DIG_CAPTURE_CNT"],   [0x0000, 0x0000, "", "DIG_CAPTURE_CNT"]]
                        , 0x0274: [[0x0000, 0x0000, "", "DIG_DSP"],           [0x0000, 0x0000, "", "DIG_DSP"]]
                        , 0x0290: [[0x0000, 0x0000, "", "DIG_UTP_PERIOD"],    [0x0000, 0x0000, "", "DIG_UTP_PERIOD"]]
                        , 0x0294: [[0x0000, 0x0000, "", "DIG_NUM_AVG_REQ"],   [0x0000, 0x0000, "", "DIG_NUM_AVG_REQ"]]
                        , 0x0298: [[0x0000, 0x0000, "", "DIG_NUM_AVG_ACT"],   [0x0000, 0x0000, "", "DIG_NUM_AVG_ACT"]]
                        , 0x029C: [[0x0000, 0x0000, "", "DIG_NUM_LOOPS_REQ"], [0x0000, 0x0000, "", "DIG_NUM_LOOPS_REQ"]]
                        , 0x02A0: [[0x0000, 0x0000, "", "DIG_NUM_LOOPS_ACT"], [0x0000, 0x0000, "", "DIG_NUM_LOOPS_ACT"]]
                       }
    _SORTED_UTP_LOCAL_DICT_ = sorted(list(_UTP_LOCAL_DICT_.items()), key=operator.itemgetter(0))

    @staticmethod
    def _getDfaRsrcStrFromSlotChan(slot, chan):
        dfaRsrc = "Slot" + str(slot) + ".DIGDFA_" + str(chan);
        return dfaRsrc;


    @staticmethod
    def _dp_to_dec (reorder_utp_data):
        """
           This function takes in the double precision utp_data (64 bits) and reformats it into floats that are comparable with 
           the expected data
        """
        convert_list = []
        for ii in range(0,len(reorder_utp_data)) :
            sign = int(reorder_utp_data[ii]) >> 63  # assigns sign bit (should always be positive)
            exp  = (int(reorder_utp_data[ii]) >> 52) & 0x7ff  # assign exponent bits
            bias = 1023
            mantissa = int(reorder_utp_data[ii]) & 0x000fffffffffffff # assign mantisa
            pwr = float(exp - bias)
            
            exp_val = float(2 ** pwr)
            mant = bin(mantissa) # mantissa into binary
            sum = 0
            # convert the hex to decimal, accounting for the translations into binary
            for jj in range(1,len(mant)-1) :
                int_val = int(mant[2+jj-1])
                if int_val == 1:
                    mul = float(2**-((52- (len(mant)-2))+jj))
                    sum = float(sum) + float(mul)
            value = float(sum+1)*float(exp_val)
            if value < 1.11253692926e-308: # 1.11253692925e-308 is 0 value
                value = 0
            if sign:
                value = value*(-1)
            convert_list.append(float(value))
    
        return convert_list

    @staticmethod
    def _checkWait(reg):
        val = reg.read("KAYAK.KAYAK_STATUS_Kayak")
        if (val & (KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY << KAYAK.KAYAK_STATUS_Kayak_CLK_DDS_BUSY_OFFSET)) | (val & (KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY << KAYAK.KAYAK_STATUS_Kayak_DIG_CLK_BUSY_OFFSET)) == 1:
            sleep(0.01) # sleep approximately 10ms

    @staticmethod
    def _chanToDDC(val):
        if int(val) % 2 == 1: # chan = 1 or 3
            retVal = 0
        else: # chan = 2 or 4
            retVal = 1
        return retVal

    @staticmethod
    def _getConverterRate(slot):
        # get converterRate
        regKayak = WdspCommon._getKayak(slot)
        WdspUTP._checkWait(regKayak) # if busy, wait ~10ms
        regKayak.write("KAYAK.CLK_DDS_CSR_Kayak", ((3 << KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_OFFSET) | KAYAK.CLK_DDS_CSR_Kayak_DDS_SEL_WE)) # select dig dds
        WdspUTP._checkWait(regKayak) # if busy, wait ~10ms
        regKayak.write("KAYAK.CLK_DDS_INS_Kayak", ((0x14 << KAYAK.CLK_DDS_INS_Kayak_INST_OFFSET) | KAYAK.CLK_DDS_INS_Kayak_INST_WE | KAYAK.CLK_DDS_INS_Kayak_RW | KAYAK.CLK_DDS_INS_Kayak_RW_WE)) # select freq tuning word
        WdspUTP._checkWait(regKayak) # if busy, wait ~10ms
        data0 = int(regKayak.read("KAYAK.CLK_DDS_DATA0_Kayak") & KAYAK.CLK_DDS_DATA0_Kayak_DAT)
        data1 = int(regKayak.read("KAYAK.CLK_DDS_DATA1_Kayak") & KAYAK.CLK_DDS_DATA1_Kayak_DAT)
        data2 = int(regKayak.read("KAYAK.CLK_DDS_DATA2_Kayak") & KAYAK.CLK_DDS_DATA2_Kayak_DAT)
        data3 = int(regKayak.read("KAYAK.CLK_DDS_DATA3_Kayak") & KAYAK.CLK_DDS_DATA3_Kayak_DAT)
        digFTW = ((data3 << 48) | (data2 << 32) | (data1 << 16) | data0)
        digConverterClock = digFTW/WdspUTP._DIG_FACTOR_
        if digConverterClock == 0:
            print(("***Error***: got %s for the dig converter clock\nCheck if Kayak FW is loaded." % (digConverterClock)))
        return digConverterClock

    @staticmethod
    def _getFpgaClkDiv(regHmc, slice):
        retVal = 0
        if slice == 1:
            retVal =  regHmc.read(regaddr._CH6_DIV_RATIO_0_) & 0xff
        else:
            retVal =  regHmc.read(regaddr._CH4_DIV_RATIO_0_) & 0xff
        return retVal

    @staticmethod
    def _checkFirstDdcRegister(val, complex_to_real_enable):
        if complex_to_real_enable is True: # should never happen
            index = 0
        else:
            index = 1
        val = val & WdspUTP._DDC_DECIMATION_WIDTH_
        return WdspUTP._DDC_DECIMATION_FIRST_REG_VALUES_[val][index]

    @staticmethod
    def _checkSecondDdcRegister(reg, adr, complex_to_real_enable):
        if complex_to_real_enable is True: # should never happen
            index = 0
        else:
            index = 1
        val = reg.read(adr)
        val = val >> WdspUTP._DDC_DECIMATION_OFFSET_SECOND_REGISTER_
        val = val & WdspUTP._DDC_DECIMATION_WIDTH_SECOND_REGISTER_
        return WdspUTP._DDC_DECIMATION_SECOND_REG_VALUES_[val][index]

    @staticmethod
    def _getDecimation(reg, ddc):
        whichadrs = WdspUTP._DDC_ADRS_[ddc]
        val = reg.read(whichadrs[0])
        complex_to_real_enable = val & WdspUTP._DDC_DECIMATION_COMPLEX_REAL_ENABLE_ != 0
        if val & WdspUTP._DDC_DECIMATION_WIDTH_ is WdspUTP._DDC_DECIMATION_CHECK_SECOND_REGISTER_:
            return WdspUTP._checkSecondDdcRegister(reg, whichadrs[1], complex_to_real_enable)
        else:
            return WdspUTP._checkFirstDdcRegister(val, complex_to_real_enable)

    @staticmethod
    def _getNcoState(reg, slot, ddc):
        retVal = 0
        ctrlAdr = WdspUTP._DDC_ADRS_[ddc][0]
        ncoRead = reg.read(ctrlAdr)
        nco = (ncoRead & 0x30) >> 4
        if nco == 0x1:
            retVal = 0
        elif nco == 0x0:
            retVal = 1
        elif nco == 0x3:
            retVal = 1
        else:
            print ("***Error*** NCO is set to an unexpected value")
            return
        return retVal

    @staticmethod
    def _getMultFactor(reg):
        lsbVal = SAIL.DIG_UTP_DATA_VAL_LSB
        digNumAvgReq = reg.read(SAIL.DIG_NUM_AVG_REQ) & SAIL.DIG_NUM_AVG_REQ_VAL
        if digNumAvgReq == 0:
            print ("***Error***: DIG_NUM_AVG_REQ is set to 0. Make sure the register is set to a value greater than 0.")
            return
        multFactor = lsbVal/digNumAvgReq
        multFactorIEEE754Hex = struct.unpack("Q", struct.pack("d",multFactor))[0]
        return multFactorIEEE754Hex

    @staticmethod
    def _setMultFactor(reg, multFactorIEEE754Hex):
        upperMultFactor = (int(multFactorIEEE754Hex) >> 32) & 0xffffffff
        lowerMultFactor = int(multFactorIEEE754Hex) & 0xffffffff
        reg.write(SAIL.DIG_UTP_MULT_FAC1, (upperMultFactor & SAIL.DIG_UTP_MULT_FAC1_VAL))
        reg.write(SAIL.DIG_UTP_MULT_FAC0, (lowerMultFactor & SAIL.DIG_UTP_MULT_FAC0_VAL))
        return True

    @staticmethod
    def _setIsComplex(reg, isCmplx):
        if isCmplx:
            reg.write(SAIL.DIG_DSP, (SAIL.DIG_DSP_REAL_OR_CMPLX_WE |(1 << SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET)))
        else:
            reg.write(SAIL.DIG_DSP, (SAIL.DIG_DSP_REAL_OR_CMPLX_WE |(0 << SAIL.DIG_DSP_REAL_OR_CMPLX_OFFSET)))
        return True

    @staticmethod
    def _setupDigUtpCsr(reg, chan, utpReadPort):
        reg.write(SAIL.DIG_UTP_CSR, (SAIL.DIG_UTP_CSR_UTP_READ_PORT_WE | ((utpReadPort << SAIL.DIG_UTP_CSR_UTP_READ_PORT_OFFSET) & SAIL.DIG_UTP_CSR_UTP_READ_PORT) | SAIL.DIG_UTP_CSR_UTP_READ_CH_WE | (((int(chan)-1)%2 << SAIL.DIG_UTP_CSR_UTP_READ_CH_OFFSET) & SAIL.DIG_UTP_CSR_UTP_READ_CH)))
        return True

    @staticmethod
    def _setDigUtpStartAdr(reg, params, start, loop, digCaptureSz, digNumAvgReq, factor, mod2cap):
        addDigCaptureSz = 0
        if loop > 1:
            if mod2cap == 1:
                # get next mod16 value
                addDigCaptureSz = 16 - (digCaptureSz%16)
            memLocation = (loop - 1) * digNumAvgReq * ((digCaptureSz+addDigCaptureSz)*factor)
            memLocation = memLocation / 2 # two samples in each address location
            if params['loop'] != None:
                start = memLocation
            reg.write(SAIL.DIG_UTP_START_ADR, (SAIL.DIG_UTP_START_ADR_VAL_WE | ((memLocation << SAIL.DIG_UTP_START_ADR_VAL_OFFSET) & SAIL.DIG_UTP_START_ADR_VAL)))
        elif params['start'] is not None: # -start is specified, -loop -num is NOT specified
            mod16Start = start & 0xfffffff0
            reg.write(SAIL.DIG_UTP_START_ADR, (SAIL.DIG_UTP_START_ADR_VAL_WE | ((mod16Start << SAIL.DIG_UTP_START_ADR_VAL_OFFSET) & SAIL.DIG_UTP_START_ADR_VAL)))
        else: # loop = 1, start at adr = 0
            reg.write(SAIL.DIG_UTP_START_ADR, (SAIL.DIG_UTP_START_ADR_VAL_WE | ((0 << SAIL.DIG_UTP_START_ADR_VAL_OFFSET) & SAIL.DIG_UTP_START_ADR_VAL)))
        return start

    @staticmethod
    def _getFactor(isCmplx):
        if isCmplx:
            factor = 2
        else:
            factor = 1
        return factor

    @staticmethod
    def utp(params):
        '''Provides access to registers and controls for the UTP-averaging read-back of the wdsp_dig instrument.\n\nCan plot the UTP-averaged read-back data.\nCan dump the data from the UTP-averaged read-back (dump_mem).\nCan display a report of the UTP status.\n'''

    @staticmethod
    def _get_data_sim(reg, capture, utpOptions, overlay, start, samples, format, twos_complement, newData, data2, plot=False):
        ### Work in progress ###
        mod16Start = start & 0xfffffff0
        startOffset = start & 0xf
        reg.write(SAIL.DIG_MEMDAT_P, mod16Start)
        for n in range(startOffset):
            reg.read(SAIL.DIG_MEMDAT) & SAIL.DIG_MEMDAT_VAL
        newData = []
        data2 = []
        data = reg.dmaRead(SAIL.DIG_MEMDAT, ((samples/2) + 1))
        count = 0
        for raw_data in data:
            val1 = (raw_data & 0xffff)
            val2 = ((raw_data >> 16) & 0xffff)
            if twos_complement is True:
                val1 = common.untwos_complement(val1, 15)
                val2 = common.untwos_complement(val2, 15)
            if format == constants.GENERAL:
                val1 = Decimal(val1)
                val2 = Decimal(val2)
            if (count >= samples):
                break
            newData.append(val1)
            count += 1
            if (count >= samples):
                break
            if ((capture == 'ci') or (capture == 'cq') or (capture == 'complex' and plot==True)):
                data2.append(val2)
            else:
                newData.append(val2)
            count += 1
        return True, newData, data2

    @staticmethod
    def _get_data(reg, capture, digCaptureSz, isCmplx, start, samples, format, twos_complement, newData, newData2, mod2cap, plot=False):
        # samples is the numReads
        readNum = samples * 2 # two reads for each UTP sample
        startOffset = start & 0xf
        if (isSim() == False):
            ready = False
            count = 500
            while (ready is False) & (count > 0):
                time.sleep(WdspUTP._BUSY_SLEEP_)
                ready = ((reg.read(SAIL.DIG_UTP_CSR) & SAIL.DIG_UTP_CSR_UTP_READ_RDY) >> SAIL.DIG_UTP_CSR_UTP_READ_RDY_OFFSET) == 1
                count -= 1
            if count < 1:
                print ("Timeout: UTP averaging read back is not ready, aborted. Check DIG_UTP_CSR register.")
                return
        numRead = 4
        for n in range(startOffset):
            for i in range(numRead): # 4 reads to get through one memory location
                reg.read(SAIL.DIG_UTP_DATA) & SAIL.DIG_UTP_DATA_VAL
        newData = []
        newData2 = []
        data = []
        data = reg.dmaRead(SAIL.DIG_UTP_DATA, readNum)
        reg.write(SAIL.DIG_UTP_CSR, (SAIL.DIG_UTP_CSR_UTP_READ_STOP)) # Stop UTP Read after reading request amount of samples
        count = 0
        dataLen = len(data)
        for index, raw_data in enumerate(data):
            if index%2 == 1:
                continue
            val = ((raw_data) & SAIL.DIG_UTP_DATA_VAL)
            if index+1 < dataLen:
                val = val + (((data[index+1]) << 32) & 0xffffffff00000000)
            if (count >= samples):
                print ("Should never get here. Count >= samples)")
                break
            if index%4 != 0:
                if ((capture == 'ci') or (capture == 'cq') or (capture == 'complex' and plot==True)):
                #if isCmplx:
                    newData2.append(val)
                else:
                    newData.append(val)
            else:
                newData.append(val)
            count += 1
        return True, newData, newData2

    @staticmethod
    def dump_mem(params):
        '''dump_mem [-port=dfa|segbus] [-capture=real|complex|ci|cq] ([-loop=loopNum] [-num=numLoops])|([-start=memoryAddress] [-samples=numSamples]) [-columns=numColumns] [-format=(general|hex|sci)] [-filename=name|name.csv|name.awav]\n\nWrites the values from the specified UTP-averaging read-back to the console or filename specified.\n\n-port configures which port the UTP data is coming from. Valid ports are either 'dfa' or 'segbus'. If -port is not specified, the default port is dfa.\n\n-capture indicates how to treat the values in the capture memory.\nThe default is real - which means each memory address holds 2 samples.\nWhen complex, ci or cq is specified each memory address holds 1 complex sample - an I,Q pair;\n-samples is interpreted as the number of I,Q pairs to be processed and -columns is ignored.\nThe number of columns of captured values displayed or placed in the .csv file will be 2 for complex, 1 for ci or cq.\nWhen ci is specified, only the I component will be dumped. When cq is specified, only the Q component will be dumped.\nIf the -capture option is not specified, the default behavior is as if -capture=real was specified\nand -samples is interpreted as the number of real samples to be processed.\n\nThe dump will start at loop number or memory address and dump the number of loops or samples specified.\n-loop specifies the loop number that will be dumped. If -loop is not specified, the default loop number is 1.\n-num specifies the number of loops that will be dumped. If -num is not specified, the default number of loops is 1.\nIf both -loop and -num are specified, dump_mem will start at the given loop number (-loop) and continue until the number of loops (-num) is completed.\nIf -start is not specified, the default start memory address is 0.\nIf -samples is not specified, the default number of samples is the contents of DIG_CAPTURE_SZ.\nNOTE: Either -loop and/or -num can be specified OR -start and/or -samples can be specified.\n      The two parameter groups cannot be specified at the same time.\n\nIf -filename is not specified, the output will be to the console.\nIf -filename is specified and the file type is csv (as indicated by the extension on the passed-in filename)\nthe number of columns in the output file will be specified by the columns option.\n\nThis command also supports output to an awav file, but that format does not support the columns option.\n\nThe context of the command execution, based on filtering via the options -pins, -sites, -slots and -segs,\nyields a list of targets sorted first by slot, then within the slot by channel.\n\nIf -filename is specified and the name suffix is .csv or .awav, it will only dump the first entry\nin the list of targets.\n\nIf -filename is not specified or is specified and the name suffix is not .csv or .awav,\nit will dump all entries in the list of targets.\n\n-format=general dumps the contents interpreted as a voltage reading (floating point). The default format is general.\n-format=hex dumps the raw contents of the memory displayed in hexadecimal.\n-format=sci dumps the floating point values using scientific notation.\n\nIf -columns is not specified, the default is 8.\n'''
        #params.dump()
        port = params['port']
        capture = params['capture']
        loop = params['loop']
        num = params['num']
        start = params['start']
        samples = params['samples']
        columns = params['columns']        
        format = params['format']
        filename = params['filename']
        if ((loop is not None) or (num is not None)) and ((start is not None) or (samples is not None)):
            print ("****Error****: either ([-loop] [-num]) | ([-start] [-samples]) can be defined. ")
            return
        elif (loop is not None) or (num is not None):
            utpOptions = True
        if port is None:
            port = 'dfa' # default is dfa port
        elif port != 'segbus' and port != 'dfa':
            print ("****Error****: invalid port entered! Must be either 'dfa' or 'segbus'.")
        if not (format == constants.DEFAULT or format == 'hex' or format == 'general' or format == 'sci'):
            print ("****Error****: invalid -format option.  Valid format options are hex, sci, and general")
            return
            
        if capture is None:
            capture = 'real'
        if loop is None:
            loop = 1 # default loopNum is 1
        if num is None:
            num = 1 # default numLoops is 1
        elif not (capture == 'ci' or capture == 'cq' or capture == 'real' or capture == 'complex'):
            print ("****Error****: invalid -capture option.  Valid capture options are real, complex, ci and cq")
            return
        
        if columns is None:
            columns = 8
        elif columns > 8:
            columns = 8
        if capture == 'complex':
            columns = 2
        if columns < 1:
            print(("****Error****: number of columns %s is less than 1" % (columns)))
            return False
        if start is None:
            start = 0
        if start < 0:
            print(("****Error****: starting sample offset %s is less than 0" % (start)))
            return False
        if start >= WdspUTP._MAX_SAMPLES_:
            print(("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspUTP._MAX_SAMPLES_)))
            return False
        if format == constants.DEFAULT:
            format = constants.GENERAL
        
        return WdspUTP._dump_mem(params, port, capture, loop, num, start, samples, columns, format, filename)

    @staticmethod
    def _dump_mem(params, port, capture, loop, num, start, samples, columns, format, name):
        export = True
        saveFirstChanOnly = False        
        if name is None:
            export = False
        else:
            if len(name) >= 5 and (name[-5:] == ".awav" or name[-4:] == ".csv"):
                saveFirstChanOnly = True                  

        if format in (constants.DEC, constants.GENERAL):
            twos_complement = True
        else:
            twos_complement = False
        pins = params.pins
        prevSlot = -1
        mode = 'w'
        completedResource = []
        samplesPerAddr = 2
        isCmplx = False
        mod2cap = 0
        if not (capture == 'ci' or capture == 'cq' or capture == 'real' or capture == 'complex'):
            print ("****Error****: invalid -capture option.  Valid capture options are real, complex, ci or cq")
            return
        elif ((capture == 'ci') or (capture == 'cq') or (capture == 'complex')):
            isCmplx = True
        else:
            isCmplx = False
        if capture == 'ci' or capture == 'cq':
            samplesPerAddr = 1
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                if prevSlot != -1 and saveFirstChanOnly is True:
                    print(("Warning: only one chan was saved to file %s" % (name)))
                    return
                reg = getRegister()
                reg.setResource(getResource(pin))
                factor = WdspUTP._getFactor(isCmplx)
                digCaptureSz = reg.read(SAIL.DIG_CAPTURE_SZ) & SAIL.DIG_CAPTURE_SZ_VAL
                digNumAvgReq = reg.read(SAIL.DIG_NUM_AVG_REQ) & SAIL.DIG_NUM_AVG_REQ_VAL
                mod2cap = (reg.read(SAIL.SAIL_STATUS) & SAIL.SAIL_STATUS_MOD2_CAPTURE_EN) >> SAIL.SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET
                if params['samples'] is None:
                    samples = digCaptureSz * factor
                if samples > 80000000:
                    readTimeOut = 5 + (samples / 80000000)
                    TesterBus.tbus.socketReadTimeout(readTimeOut)
                if samples < 1:
                    print(("****Error****: number of samples %s is less than 1" % (samples)))
                    return
                if samples > WdspUTP._MAX_SAMPLES_:
                    print(("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspUTP._MAX_SAMPLES_)))
                    return
                if (start + samples) > WdspUTP._MAX_SAMPLES_:
                    print(("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspUTP._MAX_SAMPLES_)))
                    return
                if params['samples'] is not None:
                    newSamples = samples
                    if (samples & 0xf) > 0: # if there is an offset, set sample size to next boundary to capture requested amount of samples
                        if isCmplx:
                            newSamples = samples + 16
                        else:
                            newSamples = samples + 32
                    reg.write(SAIL.DIG_CAPTURE_SZ, newSamples)
                    if mod2cap == 1:
                        digCaptureSz = samples
                    else:
                        digCaptureSz = (samples & 0xfffffff0)
                multFactorIEEE754Hex = WdspUTP._getMultFactor(reg)
                if port == 'dfa':
                    utpReadPort = 0
                else:
                    utpReadPort = 1
                WdspUTP._setIsComplex(reg, isCmplx)
                dfaRsrc = TesterBus.Resource(WdspUTP._getDfaRsrcStrFromSlotChan(slot, chan))                
                if (utpReadPort == 0):
                    reg.setResource(dfaRsrc)
                WdspUTP._setMultFactor(reg, multFactorIEEE754Hex)
                WdspUTP._setupDigUtpCsr(reg, chan, utpReadPort)
                # Poll DIG_UTP_CSR UTP_READ_RDY to check if the read-back pipeline is ready
                data = []
                data2 = []
                startTime = timeit.default_timer()
                totalSamples = 0
                firstAddr = 0
                for i in range(num):
                    getData = []
                    getData2 = []
                    start = WdspUTP._setDigUtpStartAdr(reg, params, start, loop, digCaptureSz, digNumAvgReq, factor, mod2cap)
                    if i == 0:
                        firstAddr = start
                    if (start & 0xf) > 0: # if there is an offset, set sample size to next boundary to capture requested amount of samples
                        if isCmplx:
                            newDigCaptureSz = digCaptureSz + 16
                        else:
                            newDigCaptureSz = digCaptureSz + 32
                        if (utpReadPort == 0):                        
                            reg.setResource(getResource(pin))
                            reg.write(SAIL.DIG_CAPTURE_SZ, newDigCaptureSz)
                            reg.setResource(dfaRsrc) #switch back to dfarsrc
                        else:
                            reg.write(SAIL.DIG_CAPTURE_SZ, newDigCaptureSz)
                    reg.write(SAIL.DIG_UTP_CSR, (SAIL.DIG_UTP_CSR_UTP_READ_START))
                    digUtpSamplesRead = 0
                    try:
                      digUtpSamplesRead = reg.read(SAIL.DIG_UTP_SAMPLES)
                      # read and store value in DIG_UTP_SAMPLES
                      # if value is non-zero, then we temporarily set to 0 so that we do UTP read back using older method prior to Sailboat FW FuncSpec 0.124
                      if digUtpSamplesRead != 0:
                        reg.write(SAIL.DIG_UTP_SAMPLES, 0)
                      status, getData, getData2 = WdspUTP._get_data(reg, capture, digCaptureSz, isCmplx, start, samples, format, twos_complement, data, data2, mod2cap)
                      # restore original DIG_UTP_SAMPLES value if non-zero
                      if digUtpSamplesRead != 0:
                        reg.write(SAIL.DIG_UTP_SAMPLES, digUtpSamplesRead)
                    except:
                      # restore original DIG_UTP_SAMPLES value if non-zero even if WdspUTP._get_data hits exception
                      if digUtpSamplesRead != 0:
                        reg.write(SAIL.DIG_UTP_SAMPLES, digUtpSamplesRead)
                    if ((start & 0xf) > 0) or ((samples & 0xf) > 0): # Restore digCaptureSz
                        if (utpReadPort == 0):                        
                            reg.setResource(getResource(pin))
                            reg.write(SAIL.DIG_CAPTURE_SZ, digCaptureSz)                        
                            reg.setResource(dfaRsrc) #switch back to dfarsrc
                        else:
                            reg.write(SAIL.DIG_CAPTURE_SZ, digCaptureSz)
                    data.extend(getData)
                    data2.extend(getData2)
                    totalSamples = totalSamples + samples
                endTime = timeit.default_timer()
                print(("Read data (via DMA) total time is: %.3E seconds" % (Decimal(endTime - startTime))))
                if export is True:
                    units ='Volts'
                    if (capture == "cq"):
                        retVal, reason = dumpers.exportData(data2, name, units, columns, format, lsb=SAIL.DIG_MEMDAT_VAL_LSB)                       
                    else:
                        retVal, reason = dumpers.exportData(data, name, units, columns, format, lsb=SAIL.DIG_MEMDAT_VAL_LSB)                
                            
                if export is False or (retVal is False and reason == dumpers.UNKNOWN_FORMAT):
                    if (capture == "cq"):
                        retVal = dumpers.dumpDataUtp(data2, capture, format, columns, firstAddr, totalSamples, lsb=SAIL.DIG_MEMDAT_VAL_LSB, filename=name, samplesPerAddr=samplesPerAddr, slot=slot, seg=seg, mode=mode, chan=chan)
                    else:
                        retVal = dumpers.dumpDataUtp(data, capture, format, columns, firstAddr, totalSamples, lsb=SAIL.DIG_MEMDAT_VAL_LSB, filename=name, samplesPerAddr=samplesPerAddr, slot=slot, seg=seg, mode=mode, chan=chan)
                    if retVal is False:
                        return retVal
                    export = False
                    saveFirstChanOnly = False
                prevSlot = slot
                mode = 'a+'
                if (retVal) and (name is not None):
                    print(("Saved from slot %s seg %s chan %s to file: %s" % (slot, seg, chan, name)))
                elif params['verbose'] >= 1:
                    print(("Dumped memory from slot %s seg %s chan %s to console" % (slot, seg, chan)))
                completedResource.append(rsrcName)
        return retVal

    @staticmethod
    def plot(params):
        '''plot [-port=dfa|segbus] [-capture=real|complex|ci|cq] ([-loop=loopNum] [-num=numLoops] [-overlay])|([-start=memoryAddress] [-samples=numSamples])\n\nPlots the values from the specified UTP-averaging read-back.\n\n-port configures which port the UTP data is coming from. Valid ports are either 'dfa' or 'segbus'. If -port is not specified, the default port is dfa.\n\n-capture indicates how to treat the values in the capture memory.\nIf the -capture option is not specified, the default behavior is as if -capture=real was specified, which means each memory address holds 2 samples,\nand -samples is interpreted as the number of real samples to be processed.\nWhen -capture=complex, -capture=ci or -capture=cq is specified, each memory address holds 1 complex sample - an I,Q pair;\nand -samples is interpreted as the number of I,Q pairs to be processed.\nWhen ci is specified, the values in capture memory are treated as I,Q pairs but only the I component will be plotted.\nWhen cq is specified, the values in capture memory are treated as I,Q pairs but only the Q component will be plotted.\nWhen complex is specified, the plot will contain 2 waveforms: 1 for I component and 1 for Q component.\n\nPlots will start at loopNum or memory address and contain the number of loops or samples specified.\n-loop specifies the loop number that will be plotted. If -loop is not specified, the default loop number is 1.\n-num specifies the number of loops that will be plotted. If -num is not specified, the default number of loops is 1.\nIf both -loop and -num are specified, plot will start at the given loop number (-loop) and continue until the number of loops (-num) is completed.\nIf -overlay is specified, every numLoops will be overlayed on one plot for a channel.\nIf -overlay is not specified, each of the numLoops will be plotted on individual plots.\nIf -start is not specified, the default start memory offset is 0.\nIf -samples is not specified, the default number of samples is the contents of DIG_CAPTURE_SZ.\nNOTE: Either -loop and/or -num can be specified OR -start and/or -samples can be specified.\n      The two parameter groups cannot be specified at the same time.\n\nThe default format is general. No other format is supported.\n'''
        port = params['port']
        capture = params['capture']
        loop = params['loop']
        num = params['num']
        overlay = params['overlay']
        start = params['start']
        samples = params['samples']
        utpOptions = False
        if ((loop is not None) or (num is not None)) and ((start is not None) or (samples is not None)):
            print ("****Error****: either ([-loop] [-num]) | ([-start] [-samples]) can be defined. ")
            return
        elif (loop is not None) or (num is not None):
            utpOptions = True
        isCmplx = False
        utpReadPort = 0
        mod2cap = 0
        if port is None:
            port = 'dfa' # default is dfa port
        elif port != 'segbus' and port != 'dfa':
            print ("****Error****: invalid port entered! Must be either 'dfa' or 'segbus'.")
            return
        if capture is None:
            capture = 'real'
        if loop is None:
            loop = 1 # default loopNum is 1
        if num is None:
            num = 1 # default numLoops is 1
        if overlay is None:
            overlay = False
        if not (capture == 'ci' or capture == 'cq' or capture == 'real' or capture == 'complex'):
            print ("****Error****: invalid -capture option.  Valid capture options are real, complex, ci or cq")
            return
        elif ((capture == 'ci') or (capture == 'cq') or (capture == 'complex')):
            isCmplx = True
        else:
            isCmplx = False
        if start is None:
            start = 0
        if start < 0:
            print(("****Error****: starting sample offset %s is less than 0" % (start)))
            return False
        if start >= WdspUTP._MAX_SAMPLES_:
            print(("****Error****: starting sample offset %s must be less than the maximum memory size %s" % (start, WdspUTP._MAX_SAMPLES_)))
            return False
        defaults = Params()
        defaults.update(params)
        pins = defaults.pins;
        completedResource = []
        for slot, seg, chan, pin in  params.pins.pinContext:
            rsrcName = pin.resourceName[:-2]
            if rsrcName not in completedResource:
                reg = getRegister()
                reg.setResource(getResource(pin))
                factor = WdspUTP._getFactor(isCmplx)
                digCaptureSz = reg.read(SAIL.DIG_CAPTURE_SZ) & SAIL.DIG_CAPTURE_SZ_VAL
                digNumAvgReq = reg.read(SAIL.DIG_NUM_AVG_REQ) & SAIL.DIG_NUM_AVG_REQ_VAL
                mod2cap = (reg.read(SAIL.SAIL_STATUS) & SAIL.SAIL_STATUS_MOD2_CAPTURE_EN) >> SAIL.SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET
                if params['samples'] is None:
                    samples = digCaptureSz * factor
                if samples > 80000000:
                    readTimeOut = 5 + (samples / 80000000)
                    TesterBus.tbus.socketReadTimeout(readTimeOut)
                if samples < 2:
                    print(("****Error****: number of samples %s is less than 2" % (samples)))
                    return False
                if samples > WdspUTP._MAX_SAMPLES_:
                    print(("****Error****: number of samples %s is greater than the maximum memory size %s" % (samples, WdspUTP._MAX_SAMPLES_)))
                    return False
                if (start + samples) > WdspUTP._MAX_SAMPLES_:
                    print(("****Error****: starting sample offset %s + number of samples %s is larger than the maximum memory size %s" % (start, samples, WdspUTP._MAX_SAMPLES_)))
                    return False
                format = constants.GENERAL
                if params['samples'] is not None:
                    newSamples = samples
                    if (samples & 0xf) > 0: # if there is an offset, set sample size to next boundary to capture requested amount of samples
                        if isCmplx:
                            newSamples = samples + 16
                        else:
                            newSamples = samples + 32
                    reg.write(SAIL.DIG_CAPTURE_SZ, newSamples)
                    if mod2cap == 1:
                        digCaptureSz = samples
                    else:
                        digCaptureSz = (samples & 0xfffffff0)
                multFactorIEEE754Hex = WdspUTP._getMultFactor(reg)
                if port == 'dfa':
                    utpReadPort = 0
                else:
                    utpReadPort = 1
                WdspUTP._setIsComplex(reg, isCmplx)
                dfaRsrc = TesterBus.Resource(WdspUTP._getDfaRsrcStrFromSlotChan(slot, chan))
                if (utpReadPort == 0):
                    reg.setResource(dfaRsrc)
                WdspUTP._setMultFactor(reg, multFactorIEEE754Hex)
                WdspUTP._setupDigUtpCsr(reg, chan, utpReadPort)
                # Poll DIG_UTP_CSR UTP_READ_RDY to check if the read-back pipeline is ready
                if overlay: # overlay the loops in one graph
                    data2Num = []
                    dataNum = []
                    for i in range(num):
                        #if (isSim()):
                        #    #data2 = [-1.1*i,0,1.1*i,2.2*i] # TODO: Remove before delivery
                        #    #data = [-1*i,0,1*i,2*i] # TODO: Remove before delivery
                        #    data2 = []
                        #    data = []
                        #    memLocation = (i) * (digNumAvgAct) * (digCaptureSz*factor)
                        #    start = memLocation
                        #    status, data, data2 = WdspUTP._get_data_sim(reg, capture, utpOptions, overlay, start, samples, format, True, data, data2, plot=True)
                        #    #print "data: ", data # TODO: Remove before delivery
                        #    #print "data2: ", data2 # TODO: Remove before delivery
                        #else:
                        data2 = [] 
                        data = []
                        start = WdspUTP._setDigUtpStartAdr(reg, params, start, loop, digCaptureSz, digNumAvgReq, factor, mod2cap)
                        if (start & 0xf) > 0: # if there is an offset, set sample size to next boundary to capture requested amount of samples
                            if isCmplx:
                                newDigCaptureSz = digCaptureSz + 16
                            else:
                                newDigCaptureSz = digCaptureSz + 32
                            if (utpReadPort == 0):                        
                                reg.setResource(getResource(pin))
                                reg.write(SAIL.DIG_CAPTURE_SZ, newDigCaptureSz)
                                reg.setResource(dfaRsrc) #switch back to dfarsrc
                            else:
                                reg.write(SAIL.DIG_CAPTURE_SZ, newDigCaptureSz)
                        reg.write(SAIL.DIG_UTP_CSR, (SAIL.DIG_UTP_CSR_UTP_READ_START))
                        status, data, data2 = WdspUTP._get_data(reg, capture, digCaptureSz, isCmplx, start, samples, format, True, data, data2, mod2cap, plot=True)
                        digUtpSamplesRead = 0
                        try:
                          digUtpSamplesRead = reg.read(SAIL.DIG_UTP_SAMPLES)
                          # read and store value in DIG_UTP_SAMPLES
                          # if value is non-zero, then we temporarily set to 0 so that we do UTP read back using older method prior to Sailboat FW FuncSpec 0.124
                          if digUtpSamplesRead != 0:
                            reg.write(SAIL.DIG_UTP_SAMPLES, 0)
                          status, data, data2 = WdspUTP._get_data(reg, capture, digCaptureSz, isCmplx, start, samples, format, True, data, data2, mod2cap, plot=True)
                          # restore original DIG_UTP_SAMPLES value if non-zero
                          if digUtpSamplesRead != 0:
                            reg.write(SAIL.DIG_UTP_SAMPLES, digUtpSamplesRead)
                        except:
                          # restore original DIG_UTP_SAMPLES value if non-zero even if WdspUTP._get_data hits exception
                          if digUtpSamplesRead != 0:
                            reg.write(SAIL.DIG_UTP_SAMPLES, digUtpSamplesRead)
                        if ((start & 0xf) > 0) or ((samples & 0xf) > 0): # Restore digCaptureSz
                            if (utpReadPort == 0):                        
                                reg.setResource(getResource(pin))
                                reg.write(SAIL.DIG_CAPTURE_SZ, digCaptureSz)
                                reg.setResource(dfaRsrc) #switch back to dfarsrc
                            else:
                                reg.write(SAIL.DIG_CAPTURE_SZ, digCaptureSz)

                        data = WdspUTP._dp_to_dec(data) # convert double precision to floating point
                        data2 = WdspUTP._dp_to_dec(data2) # convert double precision to floating point
                        data2Num.append(data2)
                        dataNum.append(data)
                    plt = plotDataUtp(dataNum, data2Num, capture, overlay, format, slot, seg, chan, 0)
                else:
                    for i in range(num):
                        #if (isSim()):
                        #    data2 = []
                        #    data = []
                        #    status, data, data2 = WdspUTP._get_data_sim(reg, capture, utpOptions, overlay, start, samples, format, True, data, data2, plot=True)
                        #    #print "data: ", data # TODO: Remove before delivery
                        #    #print "data2: ", data2 # TODO: Remove before delivery
                        #else:
                        data2 = []
                        data = []
                        start = WdspUTP._setDigUtpStartAdr(reg, params, start, loop, digCaptureSz, digNumAvgReq, factor, mod2cap)
                        if (start & 0xf) > 0: # if there is an offset, set sample size to next boundary to capture requested amount of samples
                            if isCmplx:
                                newDigCaptureSz = digCaptureSz + 16
                            else:
                                newDigCaptureSz = digCaptureSz + 32
                            if (utpReadPort == 0):                        
                                reg.setResource(getResource(pin))
                                reg.write(SAIL.DIG_CAPTURE_SZ, newDigCaptureSz)
                                reg.setResource(dfaRsrc) #switch back to dfarsrc
                            else:
                                reg.write(SAIL.DIG_CAPTURE_SZ, newDigCaptureSz)
                        reg.write(SAIL.DIG_UTP_CSR, (SAIL.DIG_UTP_CSR_UTP_READ_START))
                        digUtpSamplesRead = 0
                        try:
                          digUtpSamplesRead = reg.read(SAIL.DIG_UTP_SAMPLES)
                          # read and store value in DIG_UTP_SAMPLES
                          # if value is non-zero, then we temporarily set to 0 so that we do UTP read back using older method prior to Sailboat FW FuncSpec 0.124
                          if digUtpSamplesRead != 0:
                            reg.write(SAIL.DIG_UTP_SAMPLES, 0)
                          status, data, data2 = WdspUTP._get_data(reg, capture, digCaptureSz, isCmplx, start, samples, format, True, data, data2, mod2cap, plot=True)
                          # restore original DIG_UTP_SAMPLES value if non-zero
                          if digUtpSamplesRead != 0:
                            reg.write(SAIL.DIG_UTP_SAMPLES, digUtpSamplesRead)
                        except:
                          # restore original DIG_UTP_SAMPLES value if non-zero even if WdspUTP._get_data hits exception
                          if digUtpSamplesRead != 0:
                            reg.write(SAIL.DIG_UTP_SAMPLES, digUtpSamplesRead)
                        if ((start & 0xf) > 0) or ((samples & 0xf) > 0): # Restore digCaptureSz
                            if (utpReadPort == 0):                        
                                reg.setResource(getResource(pin))
                                reg.write(SAIL.DIG_CAPTURE_SZ, digCaptureSz)
                                reg.setResource(dfaRsrc) #switch back to dfarsrc
                            else:
                                reg.write(SAIL.DIG_CAPTURE_SZ, digCaptureSz)
                        data = WdspUTP._dp_to_dec(data) # convert double precision to floating point
                        data2 = WdspUTP._dp_to_dec(data2) # convert double precision to floating point
                        plt = plotDataUtp(data, data2, capture, overlay, format, slot, seg, chan, i)
                completedResource.append(rsrcName)
        plt.show()
        return True

    @staticmethod
    def display(params):
        """display\n\nDisplay a report of the UTP status.\nUsing the -v option will cause the report to also contain info about Sailboat registers and the Loop Address table."""
        ### Declare items to be used to avoid crash due to undefined items ###
        overrangeStatusA = "?"
        overrangeStatusB = "?"
        overrangeStatus = 0
        adcSampleLsb = 0
        capSamplesA = 0
        capSamplesB = 0
        chan = 0
        chanA = 0
        chanB = 0
        decimationAdcA = 0
        decimationAdcB = 0
        decimationFpgaA = 0
        decimationFpgaB = 0
        decimationFpgaReadA = 0
        decimationFpgaReadB = 0
        decimationReadAdcA = 0
        decimationReadAdcB = 0
        decimationTotalA = 0
        decimationTotalB = 0
        dfaDmaBusyA = "?"
        dfaDmaBusyB = "?"
        dfaDmaBusyReadA = 0
        dfaDmaBusyReadB = 0
        digCaptureAdrReadA = 0
        digCaptureAdrReadB = 0
        digCaptureCntReadA = 0
        digCaptureCntReadB = 0
        digCaptureSzReadA = 0
        digCaptureSzReadB = 0
        digControlRead = 0
        digControlReadA = 0
        digControlReadB = 0
        digConverterClock = 0
        digDspRead = 0
        digDspReadA = 0
        digDspReadB = 0
        digNumAvgActReadA = 0
        digNumAvgActReadB = 0
        digNumAvgReqReadA = 0
        digNumAvgReqReadB = 0
        digNumLoopsActReadA = 0
        digNumLoopsActReadB = 0
        digNumLoopsReqReadA = 0
        digNumLoopsReqReadB = 0
        digStatusA = "?"
        digStatusB = "?"
        digStatusCaptureStateRead = 4
        digStatusRead = 0
        digStatusReadA = 0
        digStatusReadB = 0
        digUtpCsrRead = 0
        digUtpDbg2Read = 0
        digUtpDbgRead = 0
        digUtpMultFac0Read = 0
        digUtpMultFac1Read = 0
        digUtpPeriodReadA = 0
        digUtpPeriodReadB = 0
        digUtpRdreqCntRead = 0
        digUtpStartAdrRead = 0
        factorA = 0
        factorB = 0
        fpgaClkDivA = 0
        fpgaClkDivB = 0
        isCmplx = False
        loopAddressEndA = 0
        loopAddressEndB = 0
        loopAddressMax = 0
        loopAddressStartA = 0
        loopAddressStartB = 0
        loopAddrSizeA = 0
        loopAddrSizeB = 0
        modeA = "?"
        modeB = "?"
        ncoARead = 0
        ncoBRead = 0
        pinNameA = None
        pinNameB = None
        pinSiteA = 0
        pinSiteB = 0
        sailStatusRead = 0
        utpAvgFactorA = "N/A"
        utpAvgFactorB = "N/A"
        utpAvgFactorHexA = "N/A"
        utpAvgFactorHexB = "N/A"
        utpPeriodA = "N/A"
        utpPeriodB = "N/A"
        utpReadBusyA = "?"
        utpReadBusyB = "?"
        utpReadBusyReadA = 0
        utpReadBusyReadB = 0
        utpSyncA = 0
        utpSyncB = 0
        utpSyncReadA = 0
        utpSyncReadB = 0
        mod2cap = 0

        addrListUtpDict = []
        addrListUtpLocalDict = []
        completedResource = []
        completedItems = []

        for addr, value in WdspUTP._SORTED_UTP_DICT_:
            addrListUtpDict.append(addr)
        for addr, value in WdspUTP._SORTED_UTP_LOCAL_DICT_:
            addrListUtpLocalDict.append(addr)
        for slot, seg in  params.pins.units: 
            pinNameA = None
            pinNameB = None
            _item = "Slot" + str(slot) + ".AD9689Seg" + str(seg)
            if _item not in completedItems:           
                for slotInner, segInner, chan, pin in  params.pins.pinContext:
                    if (slotInner == slot) and (segInner == seg):
                        rsrcName = pin.resourceName[:-2]
                        if rsrcName not in completedResource:
                            reg = getRegister()
                            reg.setResource(getResource(pin))
                            regAdc = WdspCommon._getDigAdcChan(slot, chan)
                            regHmc = WdspCommon._getDigHmc(slot)                                        
                            regKayak = WdspCommon._getKayak(slot)
                            mod2cap = (reg.read(SAIL.SAIL_STATUS) & SAIL.SAIL_STATUS_MOD2_CAPTURE_EN) >> SAIL.SAIL_STATUS_MOD2_CAPTURE_EN_OFFSET
                            sailStatusRead = reg.read(SAIL.SAIL_STATUS) & 0x7fff
                            digUtpCsrRead = reg.read(SAIL.DIG_UTP_CSR) & 0x0fff
                            digUtpStartAdrRead = reg.read(SAIL.DIG_UTP_START_ADR) & SAIL.DIG_UTP_START_ADR_VAL
                            digUtpDbgRead = reg.read(SAIL.DIG_UTP_DBG) & 0x7fffffff
                            digUtpMultFac0Read = reg.read(SAIL.DIG_UTP_MULT_FAC0) & SAIL.DIG_UTP_MULT_FAC0_VAL
                            digUtpMultFac1Read = reg.read(SAIL.DIG_UTP_MULT_FAC1) & SAIL.DIG_UTP_MULT_FAC1_VAL
                            digUtpRdreqCntRead = reg.read(SAIL.DIG_UTP_RDREQ_CNT) & SAIL.DIG_UTP_RDREQ_CNT_VAL 
                            digUtpDbg2Read = reg.read(SAIL.DIG_UTP_DBG2) & 0xf
                            WdspUTP._UTP_DICT_[0x0100][1] = sailStatusRead
                            WdspUTP._UTP_DICT_[0x02DC][1] = digUtpCsrRead
                            WdspUTP._UTP_DICT_[0x02E0][1] = digUtpStartAdrRead
                            WdspUTP._UTP_DICT_[0x02E8][1] = digUtpDbgRead 
                            WdspUTP._UTP_DICT_[0x02EC][1] = digUtpMultFac0Read 
                            WdspUTP._UTP_DICT_[0x02F0][1] = digUtpMultFac1Read 
                            WdspUTP._UTP_DICT_[0x02F4][1] = digUtpRdreqCntRead 
                            WdspUTP._UTP_DICT_[0x02F8][1] = digUtpDbg2Read
                            for addr in addrListUtpDict:
                                if WdspUTP._UTP_DICT_[addr][1] != WdspUTP._UTP_DICT_[addr][0]:
                                    WdspUTP._UTP_DICT_[addr][2] = "<-->"
                                else:
                                    WdspUTP._UTP_DICT_[addr][2] = ""
                            index = (int(chan)-1)%2
                            digControlRead = reg.read(SAIL.DIG_CONTROL) & 0x3fffffff
                            digDspRead = reg.read(SAIL.DIG_DSP) & 0x000fffff
                            digStatusRead = reg.read(SAIL.DIG_STATUS) & 0x3f
                            overrangeStatus = (reg.read(SAIL.SAIL_STATUS) & SAIL.SAIL_STATUS_OVERRANGE_DETECTED) >> SAIL.SAIL_STATUS_OVERRANGE_DETECTED_OFFSET  
                            digStatusCaptureStateRead = (digStatusRead & SAIL.DIG_STATUS_CAPTURE_STATE) >> SAIL.DIG_STATUS_CAPTURE_STATE_OFFSET
                            digConverterClock = WdspUTP._getConverterRate(slot)
                            fastDetectEnableRead = regAdc.read(regaddr._FAST_DETECT_CONTROL_LOCAL_)
                        
                            adcSampleLsb = SAIL.DIG_UTP_DATA_VAL_LSB # 31.13e-6
                            utpAvgFactorRead = digUtpMultFac0Read
                            utpAvgFactorRead = utpAvgFactorRead + ((digUtpMultFac1Read & 0xfffff) << 32)
                                                        
                            if int(chan) % 2 == 1: # chan = 1 or 3
                                pinNameA = pin.name
                                pinSiteA = pin.site
                                chanA = chan
                                digControlReadA = digControlRead 
                                digDspReadA = digDspRead 
                                digStatusReadA = digStatusRead
                                digCaptureSzReadA = reg.read(SAIL.DIG_CAPTURE_SZ) & SAIL.DIG_CAPTURE_SZ_VAL
                                digCaptureAdrReadA = reg.read(SAIL.DIG_CAPTURE_ADR) & SAIL.DIG_CAPTURE_ADR_VAL
                                digCaptureCntReadA = reg.read(SAIL.DIG_CAPTURE_CNT) & SAIL.DIG_CAPTURE_CNT_VAL
                                digUtpPeriodReadA = reg.read(SAIL.DIG_UTP_PERIOD) & SAIL.DIG_UTP_PERIOD_VAL
                                digNumAvgReqReadA = reg.read(SAIL.DIG_NUM_AVG_REQ) & SAIL.DIG_NUM_AVG_REQ_VAL
                                digNumAvgActReadA = reg.read(SAIL.DIG_NUM_AVG_ACT) & SAIL.DIG_NUM_AVG_ACT_VAL
                                digNumLoopsReqReadA = reg.read(SAIL.DIG_NUM_LOOPS_REQ) & SAIL.DIG_NUM_LOOPS_REQ_VAL
                                digNumLoopsActReadA = reg.read(SAIL.DIG_NUM_LOOPS_ACT) & SAIL.DIG_NUM_LOOPS_ACT_VAL
                                WdspUTP._UTP_LOCAL_DICT_[0x0200][index][1] = digStatusReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0204][index][1] = digControlReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0260][index][1] = digCaptureSzReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0264][index][1] = digCaptureAdrReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0268][index][1] = digCaptureCntReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0274][index][1] = digDspReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0290][index][1] = digUtpPeriodReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0294][index][1] = digNumAvgReqReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x0298][index][1] = digNumAvgActReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x029C][index][1] = digNumLoopsReqReadA
                                WdspUTP._UTP_LOCAL_DICT_[0x02A0][index][1] = digNumLoopsActReadA
                                modeA = "I" if (digDspReadA & 0x20) == 0 else "I,Q"
                                if digStatusCaptureStateRead == 0x0:
                                    digStatusA = "Idle"
                                elif digStatusCaptureStateRead == 0x1:
                                    digStatusA = "Armed"
                                elif (digStatusCaptureStateRead == 0x2) or (digStatusCaptureStateRead == 0x3):
                                    digStatusA = "Busy"
                                else:
                                    digStatusA = "Undef"
                                capSamplesA = digCaptureSzReadA * digNumAvgReqReadA * digNumLoopsReqReadA
                                overrangeStatusA = "Yes" if overrangeStatus == 1 else "No"
                                
                                fpgaClkDivA = WdspUTP._getFpgaClkDiv(regHmc, seg)
                                utpSyncReadA = (digControlReadA & SAIL.DIG_CONTROL_UTP_EN) >> SAIL.DIG_CONTROL_UTP_EN_OFFSET
                                utpSyncA = "On" if utpSyncReadA == 1 else "Off"
                                utpReadBusyReadA = (digUtpCsrRead & SAIL.DIG_UTP_CSR_UTP_READ_BUSY) >> SAIL.DIG_UTP_CSR_UTP_READ_BUSY_OFFSET
                                utpReadBusyA = "Yes" if utpReadBusyReadA == 1 else "No"
                                dfaDmaBusyReadA = (sailStatusRead & SAIL.SAIL_STATUS_DFA_DMA_BUSY) >> SAIL.SAIL_STATUS_DFA_DMA_BUSY_OFFSET
                                dfaDmaBusyA = "Yes" if dfaDmaBusyReadA == 1 else "No"
                                if digNumAvgReqReadA == 0:
                                    utpAvgFactorA = "N/A"
                                    utpAvgFactorHexA = "N/A"
                                else:
                                    utpAvgFactorA = adcSampleLsb/digNumAvgReqReadA
                                    utpAvgFactorHexA = hex(struct.unpack("Q", struct.pack("d",utpAvgFactorA))[0])

                                for addr in addrListUtpLocalDict:
                                    if WdspUTP._UTP_LOCAL_DICT_[addr][index][1] != WdspUTP._UTP_LOCAL_DICT_[addr][index][0]:
                                        WdspUTP._UTP_LOCAL_DICT_[addr][index][2] = "<-->"
                                    else:
                                        WdspUTP._UTP_LOCAL_DICT_[addr][index][2] = ""

                                decimationReadAdcA = regAdc.read(regaddr._CHIP_DECIMATION_ADR_) & WdspUTP._CHIP_DECIMATION_WIDTH_
                                decimationAdcA = WdspUTP._CHIP_DECIMATION_RATIOS_[decimationReadAdcA]
                                if decimationAdcA != 1:
                                    decimationAdcA = WdspUTP._getDecimation(regAdc, 0) # DDC0
                                decimationFpgaReadA = (digDspReadA & SAIL.DIG_DSP_FPGA_DSP_DECIM) >> SAIL.DIG_DSP_FPGA_DSP_DECIM_OFFSET
                                decimationFpgaA = 2**decimationFpgaReadA
                                decimationTotalA = decimationAdcA * decimationFpgaA
                                if decimationTotalA == 1:
                                    isCmplx = False
                                else:
                                    ncoARead = WdspUTP._getNcoState(regAdc, slotInner, WdspUTP._chanToDDC(chan))
                                    if ncoARead == 0:
                                        isCmplx = False
                                    else:
                                        isCmplx = True
                                if isCmplx == False:
                                    factorA = 1
                                else:
                                    factorA = 2
                                loopAddrSizeA = digCaptureSzReadA * digNumAvgReqReadA * factorA
                                if mod2cap == 0:
                                    if (digConverterClock == 0) or (digUtpPeriodReadA == 0):
                                        utpPeriodA = "N/A"
                                else:
                                    if mod2cap == 1:
                                        utpPeriodA = float((decimationTotalA/digConverterClock)*digCaptureSzReadA)
                                    else:
                                        utpPeriodA = float(fpgaClkDivA/digConverterClock*digUtpPeriodReadA)

                            else: # chan = 2 or 4
                                pinNameB = pin.name
                                pinSiteB = pin.site
                                chanB = chan
                                digControlReadB = digControlRead 
                                digDspReadB = digDspRead 
                                digStatusReadB = digStatusRead
                                digCaptureSzReadB = reg.read(SAIL.DIG_CAPTURE_SZ) & SAIL.DIG_CAPTURE_SZ_VAL
                                digCaptureAdrReadB = reg.read(SAIL.DIG_CAPTURE_ADR) & SAIL.DIG_CAPTURE_ADR_VAL
                                digCaptureCntReadB = reg.read(SAIL.DIG_CAPTURE_CNT) & SAIL.DIG_CAPTURE_CNT_VAL
                                digUtpPeriodReadB = reg.read(SAIL.DIG_UTP_PERIOD) & SAIL.DIG_UTP_PERIOD_VAL
                                digNumAvgReqReadB = reg.read(SAIL.DIG_NUM_AVG_REQ) & SAIL.DIG_NUM_AVG_REQ_VAL
                                digNumAvgActReadB = reg.read(SAIL.DIG_NUM_AVG_ACT) & SAIL.DIG_NUM_AVG_ACT_VAL
                                digNumLoopsReqReadB = reg.read(SAIL.DIG_NUM_LOOPS_REQ) & SAIL.DIG_NUM_LOOPS_REQ_VAL
                                digNumLoopsActReadB = reg.read(SAIL.DIG_NUM_LOOPS_ACT) & SAIL.DIG_NUM_LOOPS_ACT_VAL
                                WdspUTP._UTP_LOCAL_DICT_[0x0200][index][1] = digStatusReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0204][index][1] = digControlReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0260][index][1] = digCaptureSzReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0264][index][1] = digCaptureAdrReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0268][index][1] = digCaptureCntReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0274][index][1] = digDspReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0290][index][1] = digUtpPeriodReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0294][index][1] = digNumAvgReqReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x0298][index][1] = digNumAvgActReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x029C][index][1] = digNumLoopsReqReadB
                                WdspUTP._UTP_LOCAL_DICT_[0x02A0][index][1] = digNumLoopsActReadB
                                modeB = "I" if (digDspReadB & 0x20) == 0 else "I,Q"
                                if digStatusCaptureStateRead == 0x0:
                                    digStatusB = "Idle"
                                elif digStatusCaptureStateRead == 0x1:
                                    digStatusB = "Armed"
                                elif (digStatusCaptureStateRead == 0x2) or (digStatusCaptureStateRead == 0x3):
                                    digStatusB = "Busy"
                                else:
                                    digStatusB = "Undef"
                                capSamplesB = digCaptureSzReadB * digNumAvgReqReadB * digNumLoopsReqReadB
                                overrangeStatusB = "Yes" if overrangeStatus == 1 else "No"
                                
                                fpgaClkDivB = WdspUTP._getFpgaClkDiv(regHmc, seg)
                                utpSyncReadB = (digControlReadB & SAIL.DIG_CONTROL_UTP_EN) >> SAIL.DIG_CONTROL_UTP_EN_OFFSET
                                utpSyncB = "On" if utpSyncReadB == 1 else "Off"
                                utpReadBusyReadB = (digUtpCsrRead & SAIL.DIG_UTP_CSR_UTP_READ_BUSY) >> SAIL.DIG_UTP_CSR_UTP_READ_BUSY_OFFSET
                                utpReadBusyB = "Yes" if utpReadBusyReadB == 1 else "No"
                                dfaDmaBusyReadB = (sailStatusRead & SAIL.SAIL_STATUS_DFA_DMA_BUSY) >> SAIL.SAIL_STATUS_DFA_DMA_BUSY_OFFSET
                                dfaDmaBusyB = "Yes" if dfaDmaBusyReadB == 1 else "No"
                                if digNumAvgReqReadB == 0:
                                    utpAvgFactorB = "N/A"
                                    utpAvgFactorHexB = "N/A"
                                else:
                                    utpAvgFactorB = adcSampleLsb/digNumAvgReqReadB
                                    utpAvgFactorHexB = hex(struct.unpack("Q", struct.pack("d",utpAvgFactorB))[0])

                                WdspUTP._UTP_LOCAL_DICT_[0x0204][index][0] = 0x1008

                                for addr in addrListUtpLocalDict:
                                    if WdspUTP._UTP_LOCAL_DICT_[addr][index][1] != WdspUTP._UTP_LOCAL_DICT_[addr][index][0]:
                                        WdspUTP._UTP_LOCAL_DICT_[addr][index][2] = "<-->"
                                    else:
                                        WdspUTP._UTP_LOCAL_DICT_[addr][index][2] = ""
                        
                                decimationReadAdcB = regAdc.read(regaddr._CHIP_DECIMATION_ADR_) & WdspUTP._CHIP_DECIMATION_WIDTH_
                                decimationAdcB = WdspUTP._CHIP_DECIMATION_RATIOS_[decimationReadAdcB]
                                if decimationAdcB != 1:
                                    decimationAdcB = WdspUTP._getDecimation(regAdc, 0) # DDC0
                                decimationFpgaReadB = (digDspReadB & SAIL.DIG_DSP_FPGA_DSP_DECIM) >> SAIL.DIG_DSP_FPGA_DSP_DECIM_OFFSET
                                decimationFpgaB = 2**decimationFpgaReadB
                                decimationTotalB = decimationAdcB * decimationFpgaB
                                if decimationTotalB == 1:
                                    isCmplx = False
                                else:
                                    ncoBRead = WdspUTP._getNcoState(regAdc, slotInner, WdspUTP._chanToDDC(chan))
                                    if ncoBRead == 0:
                                        isCmplx = False
                                    else:
                                        isCmplx = True
                                if isCmplx == False:
                                    factorB = 1
                                else:
                                    factorB = 2
                                loopAddrSizeB = digCaptureSzReadB * digNumAvgReqReadB * factorB
                                if mod2cap == 0:
                                    if (digConverterClock == 0) or (digUtpPeriodReadB == 0):
                                        utpPeriodB = "N/A"
                                else:
                                    if mod2cap == 1:
                                        utpPeriodB = float((decimationTotalA/digConverterClock)*digCaptureSzReadA)
                                    else:
                                        utpPeriodB = float(fpgaClkDivB/digConverterClock*digUtpPeriodReadB)

                            completedResource.append(rsrcName)

                if (pinNameB is None) or (pinNameA is None):
                    print ("***Error***: 'wdspd utp display' must be run in a segment context.")
                    return

                if digNumLoopsActReadA > digNumLoopsActReadB:
                    loopAddressMax = digNumLoopsActReadA
                else:
                    loopAddressMax = digNumLoopsActReadB
                loopAddressStartA = 0x0
                loopAddressStartB = 0x0
                loopAddressEndA = 0x0
                loopAddressEndB = 0x0

                print(("WDSP UTP Summary   Slot:%s  Seg:%s" % (slot, seg)))
                print()
                print(("%43s%-43s %2s %30s%-30s" % ("", "FPGA Info", "| ", "", "")))
                print(("%86s %2s %53s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % ("-"*86, "| ", "", "| ", "UTP", "| ", "DFA", "| ", "ADC", "UTP")))
                print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %2s %-16s %2s %-7s %-10s %-9s %-4s %2s %-4s %2s %-4s %2s %-9s %-9s" % ("PinName", "Site", "Chan", "Status", "Mode", "StartAddress", "Samples", "CaptureCnt", "OverRange", "| ", "   LoopCount", "| ", "UTP to", "UTP", "UTP", "UTP", "| ", "Read", "| ", "DMA", "| ", "Sample", "Avg")))
                print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %2s %-7s %-8s %2s %-7s %-10s %-9s %-4s %2s %-4s %2s %-4s %2s %-9s %-9s" % ("", "", "", "", "", "", "", "", "", "| ", "Current", "Required", "| ", "Average", "Samples", "Period(s)", "Sync", "| ", "Busy", "| ", "Busy", "| ", "LSB(V)", "Factor")))
                print(("%86s %2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % ("-"*86, "| ", "-"*7, "-"*8, "| ", "-"*7, "-"*10, "-"*9, "-"*4, "| ", "-"*4, "| ", "-"*4, "| ", "-"*9, "-"*9)))
                if pinNameA is not None:
                    if params['verbose'] >= 1:
                        if utpPeriodA == "N/A" and utpAvgFactorA == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-3s%1s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, utpPeriodA, utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorA, "(", utpAvgFactorHexA, ")")))
                        elif utpPeriodA == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-18s%1s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, utpPeriodA, utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorA), "(", utpAvgFactorHexA, ")")))
                        elif utpAvgFactorA == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-3s%1s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorA, "(", utpAvgFactorHexA, ")")))
                        else:
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-18s%1s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorA), "(", utpAvgFactorHexA, ")")))
                    else:
                        if utpPeriodA == "N/A" and utpAvgFactorA == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, utpPeriodA, utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorA)))
                        elif utpPeriodA == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, utpPeriodA, utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorA))))
                        elif utpAvgFactorA == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorA)))
                        else:
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameA, pinSiteA, chanA, digStatusA, modeA, "{:#010x}".format(digCaptureAdrReadA), "{:#010x}".format(capSamplesA), "{:#010x}".format(digCaptureCntReadA), overrangeStatusA, "| ", digNumLoopsActReadA, digNumLoopsReqReadA, "| ", digNumAvgReqReadA, digCaptureSzReadA, "{0:.2E}".format(utpPeriodA), utpSyncA, "|", utpReadBusyA, "| ", dfaDmaBusyA, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorA))))
                if pinNameB is not None:
                    if params['verbose'] >= 1:
                        if utpPeriodB == "N/A" and utpAvgFactorB == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-3s%1s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, utpPeriodB, utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorB, "(", utpAvgFactorHexB, ")")))
                        elif utpPeriodB == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-18s%1s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, utpPeriodB, utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorB), "(", utpAvgFactorHexB, ")")))
                        elif utpAvgFactorB == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-3s%1s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorB, "(", utpAvgFactorHexB, ")")))
                        else:
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s %1s%-18s%1s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorB), "(", utpAvgFactorHexB, ")")))
                    else:
                        if utpPeriodB == "N/A" and utpAvgFactorB == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, utpPeriodB, utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorB)))
                        elif utpPeriodB == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, utpPeriodB, utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorB))))
                        elif utpAvgFactorB == "N/A":
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), utpAvgFactorB)))
                        else:
                            print(("%-19s %-4s %-4s %-6s %-4s %-12s %-10s %-10s %-9s %-2s %-7s %-8s %-2s %-7s %-10s %-9s %-4s %-2s %-4s %-2s %-4s %-2s %-9s %-9s" % (pinNameB, pinSiteB, chanB, digStatusB, modeB, "{:#010x}".format(digCaptureAdrReadB), "{:#010x}".format(capSamplesB), "{:#010x}".format(digCaptureCntReadB), overrangeStatusB, "| ", digNumLoopsActReadB, digNumLoopsReqReadB, "| ", digNumAvgReqReadB, digCaptureSzReadB, "{0:.2E}".format(utpPeriodB), utpSyncB, "|", utpReadBusyB, "| ", dfaDmaBusyB, "| ", "{0:.3e}".format(adcSampleLsb), "{0:.3e}".format(utpAvgFactorB))))
                print()
                if params['verbose'] >= 1:
                    if "Seg1" in _item:
                        print(("%-24s %-2s %-22s" % ("Sailboat", "", "Slice 1")))
                    else:
                        print(("%-24s %-2s %-22s" % ("Sailboat", "", "Slice 2")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("Addr", "Register", "| ", "Flag", "Value", "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("-"*6, "-"*17, "| ", "-"*6, "-"*10, "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x0100", WdspUTP._UTP_DICT_[0x0100][3], "| ",  WdspUTP._UTP_DICT_[0x0100][2], "{:#010x}".format(sailStatusRead), "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x02DC", WdspUTP._UTP_DICT_[0x02DC][3], "| ",  WdspUTP._UTP_DICT_[0x02DC][2], "{:#010x}".format(digUtpCsrRead), "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x02E0", WdspUTP._UTP_DICT_[0x02E0][3], "| ",  WdspUTP._UTP_DICT_[0x02E0][2], "{:#010x}".format(digUtpStartAdrRead), "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x02E8", WdspUTP._UTP_DICT_[0x02E8][3], "| ",  WdspUTP._UTP_DICT_[0x02E8][2], "{:#010x}".format(digUtpDbgRead), "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x02EC", WdspUTP._UTP_DICT_[0x02EC][3], "| ",  WdspUTP._UTP_DICT_[0x02EC][2], "{:#010x}".format(digUtpMultFac0Read), "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x02F0", WdspUTP._UTP_DICT_[0x02F0][3], "| ",  WdspUTP._UTP_DICT_[0x02F0][2], "{:#010x}".format(digUtpMultFac1Read), "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x02F4", WdspUTP._UTP_DICT_[0x02F4][3], "| ",  WdspUTP._UTP_DICT_[0x02F4][2], "{:#010x}".format(digUtpRdreqCntRead), "", "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-17s %-2s" % ("0x02F8", WdspUTP._UTP_DICT_[0x02F8][3], "| ",  WdspUTP._UTP_DICT_[0x02F8][2], "{:#010x}".format(digUtpDbg2Read), "", "| ")))
                    print(("%-24s %-2s %-35s %-2s" % ("", "| ", "", "| ")))
                    if "Seg1" in _item:
                        print(("%-24s %-2s %-6s %-10s %-6s %-10s %-2s" % ("", "| ", "Flag", "Ch1 Value", "Flag", "Ch2 Value", "| ")))
                    else:
                        print(("%-24s %-2s %-6s %-10s %-6s %-10s %-2s" % ("", "| ", "Flag", "Ch3 Value", "Flag", "Ch4 Value", "| ")))
                    print(("%-24s %-2s %-6s %-10s %-6s %-10s %-2s" % ("", "| ", "-"*6, "-"*10, "-"*6, "-"*10, "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0200", WdspUTP._UTP_LOCAL_DICT_[0x0200][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0200][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0200][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0200][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0200][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0204", WdspUTP._UTP_LOCAL_DICT_[0x0204][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0204][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0204][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0204][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0204][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0260", WdspUTP._UTP_LOCAL_DICT_[0x0260][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0260][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0260][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0260][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0260][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0264", WdspUTP._UTP_LOCAL_DICT_[0x0264][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0264][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0264][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0264][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0264][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0268", WdspUTP._UTP_LOCAL_DICT_[0x0268][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0268][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0268][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0268][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0268][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0274", WdspUTP._UTP_LOCAL_DICT_[0x0274][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0274][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0274][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0274][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0274][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0290", WdspUTP._UTP_LOCAL_DICT_[0x0290][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0290][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0290][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0290][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0290][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0294", WdspUTP._UTP_LOCAL_DICT_[0x0294][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0294][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0294][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0294][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0294][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x0298", WdspUTP._UTP_LOCAL_DICT_[0x0298][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x0298][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0298][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x0298][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x0298][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x029C", WdspUTP._UTP_LOCAL_DICT_[0x029C][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x029C][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x029C][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x029C][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x029C][1][1]), "| ")))
                    print(("%-6s %-17s %-2s %-6s %-10s %-6s %-10s %-2s" % ("0x02A0", WdspUTP._UTP_LOCAL_DICT_[0x02A0][0][3], "| ",  WdspUTP._UTP_LOCAL_DICT_[0x02A0][0][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x02A0][0][1]), WdspUTP._UTP_LOCAL_DICT_[0x02A0][1][2], "{:#010x}".format(WdspUTP._UTP_LOCAL_DICT_[0x02A0][1][1]), "| ")))
                    print()
                    if loopAddressMax > 0:
                        print(("%-18s" % ("Loop Address Table")))
                        print(("%-18s" % ("-"*18)))
                        print()
                        if "Seg1" in _item:
                            print(("%-5s %-2s %-10s %-10s %-2s %-10s %-10s %-2s" % ("", "| ", "Ch1", "Ch1", "| ", "Ch2", "Ch2", "| ")))
                        else: # Seg2
                            print(("%-5s %-2s %-10s %-10s %-2s %-10s %-10s %-2s" % ("", "| ", "Ch3", "Ch3", "| ", "Ch4", "Ch4", "| ")))
                        print(("%-5s %-2s %-10s %-10s %-2s %-10s %-10s %-2s" % ("Loop#", "| ", "StartAddr", "EndAddr", "| ", "StartAddr", "EndAddr", "| ")))
                        print(("%-5s %-2s %-10s %-10s %-2s %-10s %-10s %-2s" % ("-"*5, "| ", "-"*10, "-"*10, "| ", "-"*10, "-"*10, "| ")))
                        for i in range(loopAddressMax):
                            loopAddressEndA = loopAddressStartA + (loopAddrSizeA-1)
                            loopAddressEndB = loopAddressStartB + (loopAddrSizeB-1)
                            if (digNumLoopsActReadA > i) and (digNumLoopsActReadB > i):
                                print(("%5s %-2s %-10s %-10s %-2s %-10s %-10s %-2s" % (i+1, "| ", "{:#010x}".format(loopAddressStartA), "{:#010x}".format(loopAddressEndA), "| ", "{:#010x}".format(loopAddressStartB), "{:#010x}".format(loopAddressEndB), "| ")))
                            elif (digNumLoopsActReadA > i):
                                print(("%5s %-2s %-10s %-10s %-2s %-10s %-10s %-2s" % (i+1, "| ", "{:#010x}".format(loopAddressStartA), "{:#010x}".format(loopAddressEndA), "| ", "", "", "| ")))
                            elif (digNumLoopsActReadB > i):
                                print(("%5s %-2s %-10s %-10s %-2s %-10s %-10s %-2s" % (i+1, "| ", "", "", "| ", "{:#010x}".format(loopAddressStartB), "{:#010x}".format(loopAddressEndB), "| ")))
                            loopAddressStartA = loopAddressEndA+1
                            loopAddressStartB = loopAddressEndB+1
                        print()
                    if (digNumLoopsActReadA == 0) and (digNumLoopsActReadB == 0):
                        print ("*** Loop address table is not available because no loops have been captured. ***")
                        print()
                completedItems.append(_item)
                pinNameA = None
                pinNameB = None


    _EXCLUDED_FUNCTIONS_ = ('utp', 'help', 'dispatch')
    _MAPPED_FUNCS_ = {
                     }
    @staticmethod
    def _listCommands(verbose = 0):
        for func in WdspUTP.__dict__:
            seperator = ':  '
            if func[0] == '_' or func in WdspUTP._EXCLUDED_FUNCTIONS_:
                continue
            mappedname = WdspUTP._MAPPED_FUNCS_.get(func)
            if mappedname is None:
                mappedname = func
            outstr = mappedname
            if verbose > 0:
                docStr = WdspUTP.__dict__[func].__func__.__doc__
                if docStr is not None:
                    if verbose > 2:
                        docStrs = docStr.split('\n')
                        spacer = ' ' * (len(mappedname) + len(seperator))
                        outstr += seperator + docStrs[0] + '\n'
                        for i in range(1,len(docStrs)):
                            outstr += spacer + docStrs[i] + '\n'
                    elif verbose > 1:
                        outstr += seperator + docStr.split('\n')[0]
                else:
                    outstr += seperator + 'document'
            print(("%s" % (outstr)))

    @staticmethod
    def help(params):
        print(("%s" %(WdspUTP.utp.__doc__)))
        verbose = params['verbose']
        if verbose is None:
            verbose = 0
        if verbose > 0:
            WdspUTP._listCommands(verbose)
        return True

    @staticmethod
    def dispatch(params):
        params['args'].remove("utp")
        for opt in params['options']:
            params['args'].append(opt)
            if '--display' in opt:
                params['args'].append("display")
        printHelp = True
        for funcName in params['args']:
            if funcName[0] == '_' or funcName[0] == '-':
                continue
            if 'help' in params['args'] and 'help' != funcName:
                if funcName in WdspUTP.__dict__:
                    print(("%s" %(WdspUTP.__dict__[funcName].__func__.__doc__)))
                    return False
            try:
                intval = int(funcName, 0)
                continue
            except:
                pass
            if funcName in WdspUTP.__dict__:
                result = WdspUTP.__dict__[funcName].__func__(params)
                if result is False:
                    printHelp = True
                    print(("%s" %(WdspUTP.__dict__[funcName].__func__.__doc__)))
                    break
                else:
                    printHelp = False
                if funcName in {"help"}:
                    return
            else:
                print(("skipping unknown utp command: %s" % (funcName)))
        if printHelp is True:
            WdspUTP.help(params)

################################################################################
#
registry['commands']['utp'] = WdspUTP.dispatch, "Controls for UTP average"
registry['help']['commands']['utp'] = WdspUTP.utp.__doc__

