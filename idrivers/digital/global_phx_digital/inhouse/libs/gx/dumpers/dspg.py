#!/usr/bin/python3
import pprint 
from   functools import partial

from libs.generic.decorators import  memoized
from libs.generic.utils import *
from libs.generic.pins import *
from libs.generic.params import Params
from libs.generic.registry import registry

from libs.gx.common.regfile import RegFile
from libs.gx.common.mem import *


################################################################################
#

class rdict(dict):
    """recursive dictionary"""
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value

    def dump(self):
        pprint.pprint(self)

################################################################################
#
class dspg:
    
    def __init__(self):
        pass
    
    @classmethod 
    def getNumModules(self, numPins):
        table = [
                0, 1, 2, 3, 4, 5, 6, 7, 8, 5,
                5, 6, 6, 7, 7, 8, 8, 5, 5, 5,
                5, 6, 6, 6, 6, 7, 7, 7, 7, 8,
                8, 8, 8, 5, 5, 5, 5, 5, 5, 5,
                5, 6, 6, 6, 6, 6, 6, 6, 6, 7,
                7, 7, 7, 7, 7, 7, 7, 8, 8, 8,
                8, 8, 8, 8, 8]
    
        return table[numPins]

    @classmethod 
    def getModeNo(self, numPins):
        table = [
                0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
                1, 1, 1, 1, 1, 1, 1, 2, 2, 2,
                2, 2, 2, 2, 2, 2, 2, 2, 2, 2,
                2, 2, 2, 3, 3, 3, 3, 3, 3, 3,
                3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
                3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
                3, 3, 3, 3, 3]
    
        return table[numPins]

    
    @classmethod
    def infoDump(self, params):
        """Dumps Segment Order Table"""

        #-----------------------------------------------------
        pins = params['pins']
        
        for slot in pins.slots:
            for seg  in pins.segs:
                mem = PatMem(slot = slot, seg = seg)

                reg = regfile(slot, seg)

                DSPSOT_PTR = reg.peek(STG.DSPSOT_PTR) & STG.DSPSOT_PTR_ADR
                DSPSOT_LEN = (reg.peek(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_LGTH_OFFSET) & STG.DSPSOT_LEN_LGTH
                DSPSOT_EN = reg.peek(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_EN_OFFSET

                SOT = mem.read(DSPSOT_PTR * 8, DSPSOT_LEN * 4)
                
                print("Slot    : %8d" % (slot))
                print("Seg     : %8d" % (seg))
                print("Prime   : %8s                   (DSPSOT_LEN_EN  = %08X)" % (DSPSOT_EN == 1, DSPSOT_EN))
                print("Pointer : %8d  (0x%08X)     (DSPSOT_PTR = %08X)" % (DSPSOT_PTR * 8, DSPSOT_PTR * 8, DSPSOT_PTR))
                print("Length  : %8d  (0x%08X)     (DSPSOT_LEN = %08X)" % (DSPSOT_LEN * 4, DSPSOT_LEN * 4, DSPSOT_LEN))

                print()
                print("%2s  %4s %8s %10s %11s %10s %10s %3s %-8s" % ("No", "Type", "Vector", "Address", "Channels", "Vectors", "Loops *", " | ", "Raw"))
                print("%2s  %4s %8s %10s %11s %10s %10s %3s %8s %8s %8s %8s" % ("--", "----", "------", "-------", "--------", "-------", "-------", " | ", "--------", "--------", "--------", "--------",))

                for i in range(len(SOT) // 4):

                    entry = SOT[i * 4:(i + 1) * 4]

                    start_address = (entry[0] >> 0) & 0xFFFFFFFF
                    num_channels = (entry[1] >> 0) & 0x7F
                    type = (entry[1] >> 24) & 0x3F

                    if type == 2:
                        mode_no = (entry[1] >> 0) & 0x3
                        num_modules = (entry[1] >> 3) & 0xF
                        num_channels = num_modules * (1 << mode_no)

                    loop_count = (entry[2] >> 0) & 0xFFFFFFFF
                    loop_length = (entry[3] >> 0) & 0x00FFFFFF
                    is_last = ((entry[3] >> 24) & 0xFF) == 0xe

                    print("%2d  %4s %8d   %08X %11d %10d %10d %3s %08X %08X %08X %08X" % (i, 'dsp' if type == 2 else 'scan', start_address, start_address * 8, num_channels, loop_length, loop_count, " | ", entry[0], entry[1], entry[2], entry[3]))


                print()

    @classmethod
    def vecDump(self, params):
        """Dump of DSP/SCAN vectors"""
        #----------------------------------------------------------------------------
        defaults = Params()
        defaults.update('columns', 10)
        defaults.update('addr', None)
        defaults.update('no', None)

        defaults.update(params)

        pins = defaults.pins
        addr = defaults('no')
        num = defaults('num')
        offset = defaults('offset')
        radix = defaults('radix')
        abc = defaults('abc')
        format = defaults('format')
        columns = defaults('columns')
        clen = defaults('clen')

        #-----------------------------------------------------------------------
        slot = pins.slots[0]
        seg = pins.segs[0]
        pins = pins.filter(slots = slot, segs = seg)

        mem = PatMem(slot = slot, seg = seg)
        reg = regfile(slot = slot, seg = seg)
#
#            reg = TesterBus.Register()
#            reg.setRegisterBus(TesterBus.Resource("Slot" + str(slot)).getInstrument().getRegisterBus("Seg" + str(seg)))

        DSPSOT_PTR = reg.peek(STG.DSPSOT_PTR) & STG.DSPSOT_PTR_ADR
        DSPSOT_LEN = (reg.peek(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_LGTH_OFFSET) & STG.DSPSOT_LEN_LGTH
        DSPSOT_EN = reg.peek(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_EN_OFFSET

        SOT = mem.read(DSPSOT_PTR * 8, DSPSOT_LEN * 4)

        if addr == None:   addr = list(range(len(SOT) // 4))
        elif addr < len(SOT) // 4: addr = [addr]
        else: addr = list(range(len(SOT) // 4))
        
         
        for i in addr:
            entry = SOT[i * 4:(i + 1) * 4]

            start_address = (entry[0] >> 0) & 0xFFFFFFFF
            num_channels = (entry[1] >> 0) & 0x7F
            type = (entry[1] >> 24) & 0x3F

            if type == 2:
                mode_no = (entry[1] >> 0) & 0x3
                num_modules = (entry[1] >> 3) & 0xF
                num_channels = num_modules * (1 << mode_no)

            loop_count = (entry[2] >> 0) & 0xFFFFFFFF
            loop_length = (entry[3] >> 0) & 0x00FFFFFF
            is_last = ((entry[3] >> 24) & 0xFF) == 0xe

            print("%2s  %4s %8s %10s %11s %10s" % ("No", "Type", "Vector", "Address", "Channels", "Vectors"))
            print("%2s  %4s %8s %10s %11s %10s" % ("--", "----", "------", "-------", "--------", "-------"))
            print("%2d  %4s %8d   %08X %11d %10d" % (i, 'dsp' if type == 2 else 'scan', start_address, start_address * 8, num_channels, loop_length))
            print()

            patternLength = CEIL2N(loop_length, 64) // 64 * 2;
            mode_no = 0
            num_modules = 0

            if type == 2:
                mode_no = (entry[1] >> 0) & 0x3
                num_modules = (entry[1] >> 3) & 0xF
            if type == 5:
                mode_no = dspg.getModeNo(num_channels)
                num_modules = dspg.getNumModules(num_channels)

            if type == 2: type = 'dsp'
            elif type == 5: type = 'scan'
            else: continue

            
            start = offset
            addr = start_address * 8
            
            
            num = loop_length - start if num == None else min(num, loop_length - start)

            num_bits = 1
            jointer = ""

            if type in ['scan']:
                num_bits = 2
                jointer = " "

            num_words = CEILM(start + num, 64) // 64 * 2 * num_bits  # num of 64bit? words to be occupied by num vectors
            num_channels = 1 << mode_no
            block_size = num_modules * 16  # 16 words == 512 bit
            print('----', num_channels)
            chunk_size = 16 // num_channels  # 16 words == 512 bit
            num_chunks_per_channel = CEILM(num_words, chunk_size) // chunk_size
            num_blocks = num_chunks_per_channel
            if (clen == None): clen = 0xFFFFFFFF;
            data = mem.read(addr = addr, num = num_blocks * block_size)


            if 'raw' in format:
                dump(data, addr = addr, radix = radix, abc = abc)
                print()

            else:
                per_channel_data = []
                for module in range (num_modules):
                    for channel in range (num_channels):
                        channel_no = module * num_channels + channel
                        per_channel_data.append([])
                for module in range (num_modules):
                    for channel in range (num_channels):
                        channel_no = module * num_channels + channel
                        chunk_base_offset = channel_no * chunk_size
                        x = []
                        for chunk_no in range(num_chunks_per_channel):
                            chunk_start = chunk_base_offset + block_size * chunk_no
                            chunk_end = chunk_start + chunk_size
                            x += data[chunk_start:chunk_end]
                        per_channel_data[channel_no] = x
                for module in range (num_modules):
                    for channel in range (num_channels):
                        channel_no = module * num_channels + channel
                        if num_bits == 1:
                            per_channel_data[channel_no] = "".join([ltoa(data, radix = 2, abc = abc)[-1::-1]  for data in per_channel_data[channel_no]])
                        if num_bits == 2:
                            per_channel_data[channel_no] = "".join([ltoa(data, radix = 4, abc = abc)[-1::-1]  for data in per_channel_data[channel_no]])
                per_vector_dump = []
                for no in range(start, start + num):
                    per_vector_dump.append("".join([chan[no] for chan in per_channel_data]))
                tab = "%8s"
                hdr_line1 = (" "*(num_channels - 1)).join("%d" % module for module in range(num_modules)) + " "*(num_channels - 1)
                hdr_line2 = "".join("%1d" % (channel * (8 // 2 ** mode_no)) for module in range(num_modules) for channel in range(num_channels))
                hdr_line3 = "-"*len(hdr_line2)

                if 'dspg' in format:

                    print(tab % " DSPG no  ", jointer.join(hdr_line1[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
                    print(tab % " DSPG ch  ", jointer.join(hdr_line2[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
                    print(tab % " ---------", jointer.join(hdr_line3[a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))

                    for vector in range(len(per_vector_dump)):

                        if type in ['scan']:
                            print(tab % ("%4d.%-5d" % ((vector + start) // clen, (vector + start) % clen)), end=' ')
                        else:
                            print(tab % ("%10d" % (vector + start)), end=' ')
                        print(jointer.join(per_vector_dump[vector][a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules)))
                        if ((vector + start) % clen) == clen - 1: print()

                    print()

                if 'default' in format:
                    npins = len(pins)
                    line1 = ""
                    line2 = ""

                    for pin in pins:
                        line1 += ltoa(pin.channel, 10)[-2]
                        line2 += ltoa(pin.channel, 10)[-1]

                    if 'right' == format:
                        line1 = line1[-1::-1]
                        line2 = line2[-1::-1]

                    column1name = '         '
                    raw1name = ' pins    '

                    column1len = len(column1name)
                    column2len = npins

                    moduleNo = [0] * 64
                    channelNo = [0] * 64

                    tab1 = 2;
#
#                        mem=dsp.mux.mem(slot,seg)
#                        mem.write(addr=0,data=range(0x80,0x80+16))
#                        dsp.mux.dump()

                    for pin in pins:
                        regval = regfile(slot = pin.slot, seg = pin.seg, pin = pin.channel).peek(STG.DAT_SEL_CFG)
                        moduleNo[pin.channel] = (regval & STG.DAT_SEL_CFG_DSPG) >> STG.DAT_SEL_CFG_DSPG_OFFSET
                        channelNo[pin.channel] = (regval & STG.DAT_SEL_CFG_DSPC) >> STG.DAT_SEL_CFG_DSPC_OFFSET
                        # print pin.name, pin.channel, moduleNo[pin.channel], channelNo[pin.channel]

                    if 0:
                        ids = ""
                        for pin in pins:
                            ids = ids + "%d" % moduleNo[pin.channel]
                        print(tab % " DSPG no  ", ids)

                        ids = ""
                        for pin in pins:
                            ids = ids + "%d" % channelNo[pin.channel]
                        print(tab % " DSPG ch  ", ids)
                        print(("%s%s%s" % ("-"*column1len, " "*tab1, "-"*column2len)))

                    if 0:
                        print(("%s%s%s" % (" "*column1len, " "*tab1, "".join(line1))))
                        print(("%s%s%s" % (raw1name, " "*tab1, "".join(line1))))
                        print(("%s%s%s" % (column1name, " "*tab1, "".join(line2))))
                        print(("%s%s%s" % ("-"*column1len, " "*tab1, "-"*column2len)))

                    if 1:
                        for line in Pins(pins).header(): print("           %s" % line)

                    for vector in range(len(per_vector_dump)):
                        vecline = jointer.join(per_vector_dump[vector][a * (1 << mode_no):(a + 1) * (1 << mode_no)] for a in range(num_modules))
#                        print vecline
                        vecdata = ""

                        for pin in pins:
#                            pin.dump()

                            channelStep = [8, 4, 2, 1][mode_no]
                            numChannels = [1, 2, 4, 8][mode_no]


                            if moduleNo[pin.channel] <= num_modules and channelNo[pin.channel] // channelStep <= numChannels:

                                index = moduleNo[pin.channel] * numChannels + channelNo[pin.channel] // channelStep
#                                print "- ", pin.name, mode_no, numChannels, moduleNo[pin.channel], channelNo[pin.channel],channelNo[pin.channel]/channelStep, index
                                vecdata += vecline[index]
                            else:
                                vecdata += "?"

                        if type in ['scan']:
                            print(tab % ("%4d.%-5d" % ((vector + start) // clen, (vector + start) % clen)), end=' ')
                            
                        else:
                            print(tab % ("%9d " % (vector + start)), end=' ')
                        print("".join(vecdata))
                        if ((vector + start) % clen) == clen - 1: print()

                    print()
                    

    @classmethod
    def vecDump1(self, params):
        """Dump of DSP/SCAN vectors"""
        #----------------------------------------------------------------------------
        defaults = Params()
        defaults.update('cols', [])
        defaults.update('addr', None)
        defaults.update('no', list(range(128)))
        defaults.update('clen', None)
        defaults.update('cols', [])
        defaults.update('rows', [])
        defaults.update('vecs', list(range(8)))
        defaults.update('num', 32)
        defaults.update('display', [])

        defaults.update(params)

        pins = defaults.pins
        selects  = defaults('no')
        vecs = defaults('vecs')
        num = defaults('num')
        offset = defaults('offset')
        radix = defaults('radix')
        abc = defaults('abc')
        format = defaults('format')
        columns = defaults('cols')
        rows = defaults('rows')
        display = defaults('display')
        clen  = defaults('clen')
        
        if len(vecs) == 1 and '--num' in params('options'):
            vecs = list(range(vecs[0], vecs[0] + num))
   
        num = max(vecs) - min(vecs) + 1 
                
        buffer = rdict()
        #-----------------------------------------------------------------------
        for site in pins.sites:
            buffer['pins'][site] = pins.filter(sites = site)
        
        #-----------------------------------------------------------------------
        units = []
        for pin in pins:
            unit = (pin.slot, pin.seg)
            if unit not in units:
                units.append(unit)
            
        #-----------------------------------------------------------------------    
        for slot, seg in units:
            
            reg = regfile(slot = slot, seg = seg)
            mem = PatMem(slot = slot, seg = seg)
            pointer = reg.peek(STG.DSPSOT_PTR) & STG.DSPSOT_PTR_ADR
            length  = (reg.peek(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_LGTH_OFFSET) & STG.DSPSOT_LEN_LGTH
            enable = reg.peek(STG.DSPSOT_LEN) >> STG.DSPSOT_LEN_EN_OFFSET
            
            info = buffer['sot'][slot][seg]
            info['pointer'] = pointer
            info['length']  = length
            info['enable']  = enable
            
            selects = [select for select in selects if select < length]
            
            sot = mem.read(pointer * 8, length * 4)
    
            for item in range(length):
                info = buffer['sot'][slot][seg]['items'][item]

                value = sot[item * 4:(item + 1) * 4]                
                info['raw'] = value
                info['start vector'] = (value[0] >> 0) & 0xFFFFFFFF
                info['number of vectors'] = (value[3] >> 0) & 0x00FFFFFF
                info['last'] = ((value[3] >> 24) & 0xFF) == 0xe
    
                type = (value[1] >> 24) & 0x3F
                
                if  type == 2:
                    info['type'] = 'dsp'
                    info['mode'] = (value[1] >> 0) & 0x3
                    info['number of bits'] = 1
                    info['number of dspg'] = (value[1] >> 3) & 0xF
                    info['number of dspc'] = 1 << info['mode']
                    info['number of channels'] = info['number of dspg'] * info['number of dspc']
    
                elif type == 5:
                    info['type'] = 'scan'
                    info['number of channels'] = (value[1] >> 0) & 0x7F
                    info['mode'] = info['number of channels']
                    info['number of bits'] = 2
                    info['number of dspg'] = dspg.getNumModules(info['number of channels'])
                    info['number of dspc'] = 1 << info['mode']
                else:    
                    print("invalid segment order table")
                    return
 
        if '--info' in params('options'):   
            for slot, seg in units:
    
                info = buffer['sot'][slot][seg];
                
                pointer = info['pointer']
                length  = info['length']
                enable  = info['enable']
    
                print()
                print("DSPG Segment Order Table. Slot = %d, Segment = %d" % (slot, seg))
                print()
                print("    Parameter         | Value     Hex          Unit        | Comment")
                print("    ------------------+------------------------------------+--------------------------")
                print("    Enabled           | %10s                           | DSPSOT_LEN.EN  = %08X" % (enable == 1, enable))
                print("    Pointer           | %10d  0x%08X  *1 (vectors) | DSPSOT_PTR     = %08X" % (pointer, pointer, pointer))
                print("                      | %10d  0x%08X  *8 (words)   |" % (pointer * 8, pointer * 8))
                print("    Number of records | %10d                           | DSPSOT_LEN     = %08X" % (length, length))
                print("    ------------------+------------------------------------+--------------------------")
                
                print()
                print()
                print("   %10s  %4s %8s %10s %11s %10s %10s %3s %-8s" % ("No", "Type", "Vector", "Address", "Channels", "Vectors", "Loops *", " | ", "RAW data (4 words)"))
                print("   %10s  %4s %8s %10s %11s %10s %10s %3s %8s %8s %8s %8s" % ("--", "----", "------", "-------", "--------", "-------", "-------", " | ", "--------", "--------", "--------", "--------",))
    
                items = sorted(buffer['sot'][slot][seg]['items'].keys())
    
                for item in items:
                    info = buffer['sot'][slot][seg]['items'][item]
                    print("   %10d  %4s %8d   %08X %11d %10d %10d %3s %08X %08X %08X %08X" % (item, info['type'], info['start vector'], info['start vector'] * 8, info['number of channels'], info['number of vectors'], 0, " | ", info['raw'][0], info['raw'][1], info['raw'][2], info['raw'][3]))
                print()
                
                if '--vecs' not in params('options') and '--no' not in params('options') and '--select' not in params('options'):
                    return
                
        if '--mux' in params('options'):  
            self.muxDump(params)    
            return
        
        #no vectors to print    
        if num == 0: 
            return    
        #-----------------------------------------------------------------------
        for slot, seg in units:
            mem = PatMem(slot = slot, seg = seg)
            items = sorted (buffer['sot'][slot][seg]['items'].keys())
            
            for item in items:
                info = buffer['sot'][slot][seg]['items'][item]
                if item not in selects:   info['display'] = False
                else:
                    info['display'] = True

                    type       = info['type']
                    numVectors = info['number of vectors']
                    startVector = info['start vector']
                    numBits = info['number of bits']
                    numChannels = info['number of dspc']
                    numModules = info['number of dspg']

                    firstBlock = vecs[0] // ([0, 512, 256, 256, 128, 128, 128, 128, 64][numChannels] // numBits)
                    lastBlock = (vecs[0] + num - 1) // ([0, 512, 256, 256, 128, 128, 128, 128, 64][numChannels] // numBits)
                    numBlocks = lastBlock - firstBlock + 1
                    blockSize = numModules * 16  # 16 words == 512 bit
                    chunkSize = 16 // numChannels  # 16 words == 512 bit
                    address = startVector * 8 + firstBlock * blockSize
                    vecOffset = -firstBlock * ([0, 512, 256, 256, 128, 128, 128, 128, 64][numChannels]/numBits)

                    info['first block'] = firstBlock
                    info['number of blocks'] = numBlocks
                    info['block size'] = blockSize
                    info['chunk size'] = chunkSize
                    info['address'] = address
                    info['vector offset'] = vecOffset

                    data = mem.read(addr = address , num = numBlocks * blockSize)
                    info['data'] = data

                    for module in range (numModules):
                        for channel in range (numChannels):
                            
                            channelNo = module * numChannels + channel
                            memChannelNo = channel * [8, 4, 2, 1][info['mode']]
                            chunkOffset = channelNo * chunkSize

                            info['vecs'][ (module, memChannelNo)] = []
                            
                            for blockNo in range(numBlocks):
                                chunkStart = chunkOffset + blockSize * blockNo
                                chunkEnd = chunkStart + chunkSize
                                chunkVecs = data[chunkStart:chunkEnd]
                                if type == 'dsp':
                                    for vec in chunkVecs:
                                        for bit in range(32):
                                            info['vecs'][ (module, memChannelNo)].append((vec >> bit) & 1)
                                elif type == 'scan': 
                                    for vec in chunkVecs:
                                        for bit in range(0,32,2):
                                            info['vecs'][ (module, memChannelNo)].append((vec >> bit) & 3)             
            
        #-----------------------------------------------------------------------
        #  mapping 
        for site in defaults.pins.sites:
            pins = buffer['pins'][site]

            for pin in pins:
                slot = pin.slot 
                seg = pin.seg 
                channel = pin.channel
                
                regval = regfile(slot = slot, seg = seg, pin = channel).peek(STG.DAT_SEL_CFG)
#                print hex(regval)
                moduleNo = (regval & STG.DAT_SEL_CFG_DSPG) >> STG.DAT_SEL_CFG_DSPG_OFFSET
                channelNo = (regval & STG.DAT_SEL_CFG_DSPC) >> STG.DAT_SEL_CFG_DSPC_OFFSET
                buffer['mux'][site][pin] = (moduleNo, channelNo)
                

        #-------------------------------------------------------------------
        # extracting relevant bits from memory
        for select in selects:
            for site in defaults.pins.sites:
                pins = buffer['pins'][site]
    
                for pin in pins:
                    buffer['vecs'][site][pin] = []
                    module, channel =  buffer['mux'][site][pin]
                    for vec in vecs:
                        info = buffer['sot'][pin.slot][pin.seg]['items'][select]
                        vecOffset = info['vector offset']
                        value = info['vecs'][ (module, channel)][vec + vecOffset]
                        if value != {}:
                            buffer['vecs'][site][pin].append(abc[value])
                        else:
                            buffer['vecs'][site][pin].append('*')
              #      print pin.name, buffer['vecs'][site][pin]         
        
        #-----------------------------------------------------------------------
        #  printing
        #-----------------------------------------------------------------------
        if 'raw' in format:
            if len(columns): cols = columns[0]
            else: cols = 8
            for slot, seg in units:
                items = sorted (buffer['sot'][slot][seg]['items'].keys())
                for item in items:
                    info = buffer['sot'][slot][seg]['items'][item]
                    if info['display'] == True:
                        print("slot = %d, segment = %d, select = %d" % (slot, seg, item))
                        print()
                        dump(info['data'][0:num], info['address'], columns = cols, abc = abc, radix = radix)
                        print()
            

        if 'default' in format:

            for select in selects:
                if not 'force' in params:
                    vecs = [vec for vec in vecs if vec < buffer['sot'][pins[0].slot][pins[0].seg]['items'][select]['number of vectors']]

                for site in defaults.pins.sites:
                    pins = buffer['pins'][site]

                    header = pins.header(columns = columns, display=display)
                    
                    for line in range(len(header) - 2):
                        header[line] = "           " + header[line]

                    header[-2] = "    Vector " + header[-2]
                    header[-1] = "   ------- " + header[-1]

                    print('SITE_%d, SELECT %d' % (site , select))
                    print()
                    
                    for line in header:
                        print('%s' % (line))

                    row = 0
                    for vec in vecs:
                        if row in rows:
                            print()
                        cols = []
                        col = 0
                        for pin in pins:
                            if col  in columns:
                                cols.append(' ')
                            cols.append("%s" % buffer['vecs'][site][pin][row])
                            col = col + 1

                        if clen:
                            print("%4d.%-5d %s" % (vec // clen, vec % clen, ''.join(cols)))
                            if (vec % clen) == clen - 1: print()
                        else:
                            print('%10s %s' % (vec, ''.join(cols)))
                             

                        row = row + 1
                    print()
            
    #----------------------------------------------------------------------------
    @classmethod
    def muxDump(cls, params):
        """ Prints DSPG low-speed mux configuration"""

        #-------------------------------------------------------------------
        defaults = Params()
        defaults.update('columns', 10)

        defaults.update(params)

        pins = defaults['pins']
        radix = defaults['radix']
        abc = defaults['abc']
        format = defaults['format']
        columns = defaults['columns']
        allPins = defaults['pins']

        for slot in allPins.slots:
            for seg in allPins.segs:
                pins = allPins.filter(slots = slot, segs = seg)

                #-------------------------------------------------------------------
                mem = MuxMem(slot = slot, seg = seg)

                reg = regfile(slot, seg)
                regval = reg.peek(STG.DSP_CEN_CFG);
                DSPG = (regval & STG.DSP_CEN_CFG_DSPG) >> STG.DSP_CEN_CFG_DSPG_OFFSET  # QQQ??
                DSPC = (regval & STG.DSP_CEN_CFG_DSPC) >> STG.DSP_CEN_CFG_DSPC_OFFSET  # QQQ??

                data = mem.read(addr = 0, num = 64)

                nameLen = max(pins.nameLen[0],5)

                if format in ["raw"]:
                    dump(data, radix = radix, abc = abc)

                elif format in ["1", "default"]:
                    print("%*s%5s%5s%5s%5s%5s%8s%5s" % (nameLen, "Name", "Site", "Slot", "Seg", "Chan", "RAW", "DSPG", "DSPC",))
                    print("%*s%5s%5s%5s%5s%5s%8s%5s" % (nameLen, "----", "----", "----", "---", "----", "----", "----", "----"))
                    pins.sort()
                    for pin in pins:
                        value = data[pin.channel]
                        DSPG = (value & STG.DAT_SEL_CFG_DSPG) >> STG.DAT_SEL_CFG_DSPG_OFFSET
                        DSPC = (value & STG.DAT_SEL_CFG_DSPC) >> STG.DAT_SEL_CFG_DSPC_OFFSET
                        print("%*s%5s%5s%5s%5s%5s%8s%5s" % (nameLen, pin.name, pin.site, pin.slot, pin.seg, pin.channel, "0x%02X" % (value), DSPG, DSPC))
                    print()

                # another way
                elif format in ["2"]:
                    print("Slot = %d, Seg = %d" % (slot, seg))
                    print(("+------" + "+--------"*columns + '+'))
                    print("|      |", end=' ')
                    for channel in range (columns):
                        print("  +%-2d  |" % (channel), end=' ')
                    print()

                    print(("|      " + "|--------"*columns + '+'))
                    print(("|      " + "|  M  C  "*columns + '|'))
                    print(("+------" + "+--------"*columns + '+'))

                    for channel in range (FLOORM(pins.channels[0], columns), CEILM(pins.channels[-1], columns), 1):
                        if (channel) % columns == 0:
                            print("|%4d" % (channel), end=' ')
                        if channel in pins.channels:
                            value = data[channel]
                            print(" |  %1d  %1d" % ((value & STG.DAT_SEL_CFG_DSPG) >> STG.DAT_SEL_CFG_DSPG_OFFSET , (value & STG.DAT_SEL_CFG_DSPC) >> STG.DAT_SEL_CFG_DSPC_OFFSET), end=' ')
                        else:
                            print(" |      ", end=' ')
                        if (channel + columns + 1) % columns == 0: print(' |')


                    print(("+------" + "+--------"*columns + '+'))
                    print()

                # yet another way
                elif format in ["3"]:
                    print("Slot = %d, Seg = %d" % (slot, seg))
                    
                    nameLen = max(pins.nameLen[0], 6)
                    while pins:
                        subset = pins[:columns]
                        pins = pins[columns:]

                        for pin  in subset:
                            name = pin.name
                            print("%*s" % (nameLen, name), end=' ')
                        print()

                        for pin  in subset:
                            print("%*s" % (nameLen, "-" * nameLen), end=' ')
                        print()

                        for pin  in subset:
                            value = data[pin.channel]
                            print("%*s%1d.%1d" % (nameLen - 3, "", (value & STG.DAT_SEL_CFG_DSPG) >> STG.DAT_SEL_CFG_DSPG_OFFSET , (value & STG.DAT_SEL_CFG_DSPC) >> STG.DAT_SEL_CFG_DSPC_OFFSET), end=' ')
                        print()
                        print()

                print()


################################################################################
#
def __init__():
    registry['dumpers']['scan.mux'] = registry['dumpers']['dspg.mux'] = dspg().muxDump, 'Displays DSPG low-speed mux configuration'
    registry['dumpers']['scan.info'] = registry['dumpers']['dspg.info'] = dspg().infoDump, 'Displays registers, and DSP segment order table'
    registry['dumpers']['scan'] = registry['dumpers']['dspg']  = dspg().vecDump1, 'Same as dspg.vec. Displays DSPG segment order table entries and DSPG(dsp/scan) vectors'
    registry['dumpers']['scan.vec'] = registry['dumpers']['dspg.vec'] = dspg().vecDump1, 'Displays DSPG segment order table and DSPG(dsp/scan) vectors'

    registry['help']['dumpers']['scan.mux'] = registry['help']['dumpers']['dspg.mux'] = """
        Name          |  Function
        --------------+-------------------------------------
        DAT_SEL_CFG   | Data Source Selection

        Options:
            --format = <1,2,3,raw,default>,  default=1
        """

    registry['help']['dumpers']['scan.info'] =  registry['help']['dumpers']['dspg.info'] = """
        Name          |  Function
        --------------+-------------------------------------
        DSPSOT_PTR    | SDRAM DSP Segment order table start address
        DSPSOT_LEN    | SDRAM DSP Segment order table length
        
        Options:
            --radix  = 2..16. Displays raw data using specified radix.
        """

    registry['help']['dumpers']['scan.vec'] = registry['help']['dumpers']['dspg.vec'] = """
        Options:
            --select,    
            --no     = Segment Order Table entry (0,1,2,...).
                       By default, prints send/scan vectors for all SOT entries.
            --vec    = Starting vector number
            --num    = Number of vectors
            --len    = Scan chain length. Valid for scan vectors.
        """


__init__()
################################################################################
#
if __name__ == '__main__':
    main()
    pass
    
