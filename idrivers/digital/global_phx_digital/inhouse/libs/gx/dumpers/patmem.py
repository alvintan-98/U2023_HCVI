#!/usr/bin/python3
import time
import pprint
from libs.generic.decorators import  memoized
from libs.generic.utils import *
from libs.generic.pins import *
from libs.generic.params import Params
from libs.generic.registry import registry

from libs.gx.common.regfile import regfile
from libs.gx.common.tbus import *
from libs.gx.common.mem import PatMem, PatSelectMem, PatCacheMem, TgFmtMem

################################################################################
#
def operandDecoder (reg, opcode, operand, cond) :
    if opcode == 1:  # RPTI
        index = operand & 0x3FF
        reg.poke(STG.RPTI_MEM_P, index)
        rpti_data = reg.peek(STG.RPTI_MEM) & 0xffffffff
        if rpti_data == 0xFFFFFFFF:
            return "%s RPTI_MEM[%d] = RPT INFINITE (0x%08x)" % (instName(opcode), index, rpti_data)
        return "%s RPTI_MEM[%d] = %d (0x%08x)" % (instName(opcode), index, rpti_data, rpti_data)

    elif opcode == 2:  # RPT
        return "%s %d (0x%05x)" % (instName(opcode), operand + 2, operand + 2)

    elif opcode == 7:  # SET_FLAG
        return "%s %d (%s)" % (instName(opcode), operand, vgenStatFlagNames(operand))

    elif opcode == 8:  # CLR_FLAG
        return "%s %d (%s)" % (instName(opcode), operand, vgenStatFlagNames(operand))

    elif opcode == 9:  # TRIGGER
        return "%s 0x%02x" % (instName(opcode), operand)

    elif opcode == 10:  # JMP
        jump_target = (operand >> 8) & 0x3f
        offset = operand & 0x7
        reg.poke(STG.SEQ_GOTO_PTR_P, jump_target)
        jump_target_addr = (reg.peek(STG.SEQ_GOTO_PTR) & STG.SEQ_GOTO_PTR_ADR) + offset
        return "%s JT=%d, Offset=%d, Addr=%d (0x%08x)" % (instName(opcode), jump_target, offset, jump_target_addr, jump_target_addr)

    elif opcode == 12:  # LOOPHEAD
        return "%s LSB(20-bit) %d (0x%05x)" % (instName(opcode), operand, operand)

    elif opcode == 13:  # LOOPEND
        return "%s MSB(12-bit) %d (0x%03x) * 0x%06x = %d" % (instName(opcode), operand, operand, 0x100000, (operand * 0x100000))

    elif opcode == 17:  # JSR
        short = (operand >> 15) & 0x1
        jump_target = (operand >> 8) & 0x3f
        offset = 0
        if short:
            offset = operand & 0x7F
        else:
            offset = operand & 0x7
        reg.poke(STG.SEQ_GOTO_PTR_P, jump_target)
        jump_target_addr = (reg.peek(STG.SEQ_GOTO_PTR) & STG.SEQ_GOTO_PTR_ADR) + offset
        return "%s %s JT=%d, Offset=%d, Addr=%d (0x%08x)" % (instName(opcode), "SHORT" if short else " LONG", jump_target, offset, jump_target_addr, jump_target_addr)

    elif opcode == 18:  # JSRI
        seq_jsri_value = reg.peek(STG.SEQ_JSRI)
        short = (seq_jsri_value >> 15) & 0x1
        jump_target = (seq_jsri_value >> 8) & 0x3f
        offset = 0
        if short:
            offset = seq_jsri_value & 0x7F
        else:
            offset = seq_jsri_value & 0x7
        reg.poke(STG.SEQ_GOTO_PTR_P, jump_target)
        jump_target_addr = (reg.peek(STG.SEQ_GOTO_PTR) & STG.SEQ_GOTO_PTR_ADR) + offset
        return "%s SEQ_JSRI=0x%08x, %s JT=%d, Offset=%d, Addr=%d (0x%08x)" % (instName(opcode), seq_jsri_value, "SHORT" if short else " LONG", jump_target, offset, jump_target_addr, jump_target_addr)

    elif opcode == 19:  # JSRM
        return "%s 0x%03x" % (instName(opcode), operand)

    elif opcode == 21:  # LXSPP
        return "%s 0x%03x" % (instName(opcode), operand)

    elif opcode == 22:  # EVAL
        return "%s %d (%s)" % (instName(opcode), operand, vgenStatFlagName(operand))

    return instName(opcode)

################################################################################
#

#-------------------------------------------------------------------------------
def boolName (code) :
    try :
        return ["False", "True"][code]
    except :
        return ("Invalid")

#-------------------------------------------------------------------------------
def instName (inst) :
    name = {
    0  : "",  # "INC",
    1  : "RPTI",
    2  : "RPT",
    5  : "HALT",
    6  : "HALT_FAIL",
    7  : "SET_FLAG",
    8  : "CLR_FLAG",
    9  : "TRIGGER",
    10 : "GOTO",
    11 : "GOTO_KA",
    12 : "LOOPHEAD",
    13 : "LOOPEND",
    14 : "FRMHEAD",
    15 : "USEQ",
    17 : "JSR",
    18 : "JSRI",
    19 : "JSRM",
    20 : "RET",
    21 : "LSXPP",
    22 : "EVAL"
    }

    try :
        return name[inst]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def dcName (code) :
    names = {
    0  : "",
    1  : "CAP",
    2  : "CAP ON",
    3  : "CAP OFF",
    }
    try :
        return names[code]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def hcName (code) :
    names = {
    0  : "",
    1  : "LOG",
    2  : "LOG ON",
    3  : "LOG OFF",
    }
    try :
        return names[code]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def fcName (code) :
    names = {
    0  : "",
    1  : "RESET",
    2  : "CNT OFF",
    3  : "CNT ON",
    }
    try :
        return names[code]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def dspgName (code) :
    names = {
    0  : "",
    1  : "NEXT",
    2  : "LOOP EX",
    }

    try :
        return names[code]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def rspgName (code) :

    names = {
    0  : "",
    1  : "NEXT",
    2  : "LOOP EX",
    }

    try :
        return names[code]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def condName (code) :
    names = {
    0  : "",
    1  : "CPU",
    2  : "GlobalSF",
    3  : "UsrFlag1",
    4  : "UsrFlag2",
    5  : "UsrFlag3",
    6  : "MSPGBSY",
    7  : "EVALFlag",
    }
    try :
        return names[code]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def vgenStatFlagName (bit) :
    names = {
    0x001 : "MATCH",
    0x002 : "Reserved",
    0x004 : "TCI",
    0x008 : "IFAIL",
    0x010 : "CPU",
    0x020 : "F1",
    0x040 : "F2",
    0x080 : "F3",
    0x100 : "SEQF",
    0x200 : "FRM",
    0x400 : "MBUSY",
    0x800 : "DDUT",
    }
    try :
        return names[0x1 << bit]
    except :
        return "Invalid"

#-------------------------------------------------------------------------------
def vgenStatFlagNames (code) :
    returnFlagName = ""
    for bit in range(12) :
        if (code & (0x1 << bit)) :
            if returnFlagName and not returnFlagName.isspace() :
                returnFlagName += ", "
            returnFlagName += vgenStatFlagName(bit)
    return returnFlagName

################################################################################
#
@delegate('__getitem__', '_vectors')
class PatternVectors(object):

    def __init__(self, pins):
        self._pins = pins
        self._vectors = {}
        self._sites = []
        self._numVectors = 0
        self._raw = {}

        for site in self._pins.sites:
            pins = self._pins.filter(sites = site)
            vecs = {}
            for pin in pins:
                vecs.update({pin:[]})
            self._vectors.update({site : {'pins':pins, 'vecs':vecs, 'opcode':[], 'opc':[] } })
        pass

        for site in self._pins.sites:
            pins = self._vectors[site]['pins']
            for pin in pins:
                self._vectors[site]['vecs'].update({pin:[]})

            for slot, seg in pins.units:
                self._raw.update({(slot, seg): {'data':None}})

        for slot, seg in self._pins.units:
            self._raw[(slot, seg)].update({'pins': self._pins.filter(slots = slot, segs = seg)})

    @property
    def raw(self):
        return self._raw

    def append(self, site, pin, vector):
#        print "%d,%s,%s, %s" %( site,pin.name, pin, vector)
        self._vectors[site]['vecs'][pin].append(vector)
        self._numVectors = max(self._numVectors, len(self._vectors[site]['vecs'][pin]))
#        print (pin.name,pin.site, site,vector,self._numVectors)
        pass

    def dump(self, sites = None):
       if sites == None:  sites = self._pins.sites
       for site in sites:
           pins = self._vectors[site]['pins']
           print('SITE_%d, %s' % (site, pins.units))
           # print '   ',pins.names
           print(self._numVectors)
           for key in sorted(self._vectors[site]['vecs'].keys()):
               print('%8s,%s = %s' % (key.name, key, self._vectors[site]['vecs'][key]))
           print('%10s = ' % 'opcode', '%s' % ', '.join(map(ltoa64, self._vectors[site]['opcode'])))



#-------------------------------------------------------------------------------
def dumpPatCacheRaw(offset, data):
    numVecs = len(data) // 8

    print()
    print("---------------------------------------------------------------------------------------------")
    print("Addr  VDA[31:00] VDA[63:32] VDB[31:00] VDB[63:32] VDC[31:00] VDC[63:32] OPC[31:00] OPC[63:32]")
    print("----  ---------- ---------- ---------- ---------- ---------- ---------- ---------- ----------")

    for vec in range(numVecs):
        separator = '+' if ((vec + offset) % 8 == 0) else ':'
        print("%4d%c" % (vec + offset, separator), end=' ')
        for i in range(8):
            print("0x%08x" % (data[vec * 8 + i] & 0xFFFFFFFF), end=' ')
        print()
    print("---------------------------------------------------------------------------------------------")

#-------------------------------------------------------------------------------
def dumpPatMemRaw(offset, data):
    numVecs = len(data)
    numChunks = numVecs // 64

    print("----------------------------------------------------------------------------------------------------------------------")
    print(" Addr    [       Hex]           +0          +1          +2          +3          +4          +5          +6          +7")
    print("-------- ------------    ---------  ----------  ----------  ----------  ----------  ----------  ----------  ----------")

    for chunk in range(numChunks) :
        separator = '+'
        for vec in range(8):
            addr = (chunk * 8 + vec + offset) * 8
            print("%8d [0x%08x]%c " % (addr, addr, separator), end=' ')
            for i in range(8):
                print("0x%08x " % (data[chunk * 64 + vec * 8 + i] & 0xffffffff), end=' ')
            separator = ':'
            print()
        print()

def dumpPatMemRaw2(offset, data):
    numVecs = len(data)
    numChunks = numVecs // 64

    print("----------------------------------------------------------------------------------------------------------------------")
    print(" VecAddr [       Hex]           +0          +1          +2          +3          +4          +5          +6          +7")
    print("-------- ------------    ---------  ----------  ----------  ----------  ----------  ----------  ----------  ----------")

    addr = offset
    for chunk in range(numChunks) :
        separator = '+'
        for vec in range(8):
            print("%8d [0x%08X]%c " % (addr, addr & 0xffffffff, "+:" [ (addr % 64) != 0]), end=' ')
            for i in range(8):
                print("0x%08X " % (data[chunk * 64 + vec * 8 + i] & 0xffffffff), end=' ')
            print()
            addr += 8
        print()


#-------------------------------------------------------------------------------
class PatSelect:
    @memoized
    def __call__(self, slot, seg, channel, ps) :
        return (PatSelectMem(slot, seg, channel).peek(ps // 8) >> ((ps % 8) * 4)) & 0xF
    def toChar(self, slot, seg, channel, ps) :
        return '.DRS????????????'[self(slot, seg, channel, ps)]

#-------------------------------------------------------------------------------
class TgFormat:
    @memoized
    def __call__(self, pin, no) :
        return TgFmtMem(pin.slot, pin.seg, pin.channel).peek(no) & 0x7F

#-------------------------------------------------------------------------------
class AliasMap(dict):
    def __init__(self):
        self[(0, 0x21)] = '0'
        self[(0, 0x2B)] = '1'
        self[(0, 0x14)] = 'M'
        self[(0, 0x16)] = 'V'
        self[(0, 0x10)] = 'L'
        self[(0, 0x12)] = 'H'
        self[(0, 0x11)] = 'X'
        self[(0, 0x53)] = 'X'

        self[(1, 0x20)] = 'S'
        self[(1, 0x21)] = 'S'
        self[(1, 0x10)] = 'K'

        self[(2, 0x20)] = 'W'
        self[(2, 0x21)] = 'W'
        self[(2, 0x10)] = 'R'

        self[(0, 0x22)] = 'P'
        self[(0, 0x28)] = 'Q'


    def __missing__(self, key):
        value = self[key] = '*'
        return value

    def __call__(self, patSel, tgFormat):
        if 'alias' in registry['debug']:
            print(patSel, hex(tgFormat), end=' ')
        return self[(patSel, tgFormat)]

#-------------------------------------------------------------------------------
def dumpPatMem(params):

    defaults = Params()
    defaults.update('num', 16)
    defaults.update('vecs', [0])
    defaults.update('rows', [])
    defaults.update('cols', range(8, 1024, 8))
    defaults.update('offset', 0)
    defaults.update('display', [])
    defaults.update('opts', [])

    defaults.update(params)

    num = defaults('num')
    offset = defaults('offset')
    vec = defaults('vecs')[0]
    display = defaults('display')
    opts   = defaults('opts')
    format = defaults('format')
 #   pins = defaults('pins')
    abc = defaults('abc')
    columns = defaults('cols')
    rows = defaults('rows')

    sites = defaults.pins.sites

    vecNo = FLOORM(vec, 8)
    numVecs = CEILM(vec + num, 8) - vecNo
    numChunks = numVecs // 8
    chunkSize = 64

    vectors = PatternVectors(defaults.pins)

    vecRange = list(range(numVecs))
    vecs = list(range(vecNo, vecNo + numVecs))

    #---------------------------------------------------------------------------
    # read pattern memory
    for slot, seg in defaults.pins.units:
        if vectors.raw[(slot, seg)]['data'] == None:

            if 'mspg' in  opts:
                reg = regfile(slot, seg)
                baseVec = reg.peek(STG.MSPVEC_PTR) & STG.MSPVEC_PTR_ADR
                maxVecs = reg.peek(STG.MSPVEC_LEN) & STG.MSPVEC_LEN_LGTH
                num = min(num, min(vec + num, maxVecs) - vec)

                vecNo = FLOORM(baseVec, 8)
                numVecs = CEILM(baseVec + vec + num, 8) - vecNo
                numChunks = numVecs // 8

                #---------------------------------------------------------------
                # change numbering from 0
                if 'strict' in opts: vecRange = list(range(vec, vec + num))
                else:                vecRange = list(range(numVecs))
                vecs = list(range(numVecs))

                vectors.raw[(slot, seg)]['data'] = PatCacheMem(slot, seg).read(vecNo * 8, numVecs)
            if 'pvpc' in  opts:
                vectors.raw[(slot, seg)]['data'] = PatCacheMem(slot, seg).read(vecNo * 8, numVecs * 8)
            else:
                vectors.raw[(slot, seg)]['data'] = PatMem(slot, seg).read(vecNo * 8, numVecs * 8)



    #---------------------------------------------------------------------------
    # raw dumpers
    if format == 'raw':
        for site in sites:
            for slot, seg in vectors[site]['pins'].units:
                print()
                print('SITE_%d, %s' % (site, (slot, seg)))
                if 'pvpc' in opts:
                    dumpPatCacheRaw(vec, vectors.raw[(slot, seg)]['data'][(vec - vecNo) * 8 : (vec - vecNo + num) * 8])
                else:
                    dumpPatMemRaw(vecNo, vectors.raw[(slot, seg)]['data'])
        return


    #-----------------------------------------------------------------------
    # format vectors
    for slot, seg in defaults.pins.units:
        pins = vectors.raw[(slot, seg)]['pins']
        buffer = vectors.raw[(slot, seg)]['data']

        if 'pvpc' in opts:  # per vector
            for vec in range (numVecs):
                offset = vec * 8
                for pin in pins:
                    channel = pin.channel
                    A = (buffer[offset + channel // 32 + 0 ] >> (channel % 32)) & 1
                    B = (buffer[offset + channel // 32 + 2 ] >> (channel % 32)) & 1
                    C = (buffer[offset + channel // 32 + 4 ] >> (channel % 32)) & 1
                    vectors.append(pin.site, pin, A * 1 + B * 2 + C * 4)

        else:  # per chunk of 8 vectors
            for chunkNo in range(numChunks) :
                offset = chunkNo * chunkSize
                for pin in pins:
                    channel = pin.channel
                    for vec in range (8):
                        shift = [0, 8, 16, 24][channel % 4] + vec
                        A = (buffer[offset + channel // 4 + 0] >> shift) & 1
                        B = (buffer[offset + channel // 4 + 16] >> shift) & 1
                        C = (buffer[offset + channel // 4 + 32] >> shift) & 1
                        vectors.append(pin.site, pin, A * 1 + B * 2 + C * 4)

    for site in sites:
        #-----------------------------------------------------------------------
        # format opcodes
        pin = vectors[site]['pins'][0]  # first pin
        buffer = vectors.raw[(pin.slot, pin.seg)]['data']

        if 'pvpc' in opts:  # per vector
            for vec in range (numVecs):
                offset = vec * 8
                opcode = ((buffer[offset + 6] & 0x1FFFFFFF) << 0) + ((buffer[offset + 7] & 0xFFFFFFFF) << 32)
                vectors[site]['opcode'].append(opcode)

        else:  # per chunk of 8 vectors
            for chunkNo in range(numChunks) :
                offset = chunkNo * chunkSize
                for vec in range (8):
                    opcode = ((buffer[offset + vec * 2 + 48] & 0x1FFFFFFF) << 0) + ((buffer[offset + vec * 2 + 49] & 0xFFFFFFFF) << 32)
                    vectors[site]['opcode'].append(opcode)


    #---------------------------------------------------------------------------
    # printing

    if len(vecRange) == 0:  # no vectors - nothing to print
        return

    for site in sites:
        pins = vectors[site]['pins']

        #-----------------------------------------------------------------------
        # printing header
        if len(sites) > 1: print()
        print('SITE_%d, %s' % (site, pins.units))
        print()

        
        header = pins.header(columns = columns, display=display)

        for line in range(len(header) - 2):
            header[line] = "          " + header[line]

        header[-2] = "   Vector " + header[-2] + "     Opcode Operand ( in Hex) Condition   PS   TS"
        header[-1] = "--------- " + header[-1] + "    ------- ----------------- ---------   --   --"

        if 'long' in display:
            header[-2] = header[-2] + "    RSPG     DSPG FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap"
            header[-1] = header[-1] + "    ----  ------- -------- -------- -----   ---------  -------  -------"

        header[-2] = header[-2] + " Description/Comment"
        header[-1] = header[-1] + " -------------------"

        for line in header:
            print('%s' % (line))

        #-----------------------------------------------------------------------
        # printing vectors and opcodes
        patSelect = PatSelect()
        aliasMap = AliasMap()
        tgFormat = TgFormat()

        row = 0
        for vec in vecRange:
            opcode = vectors[site]['opcode'][vec]

            ts = (opcode >> 0) & 0xff  # # All, Short
            ps = (opcode >> 8) & 0xff  # # All, Short
            dspg = (opcode >> 16) & 0x3  # # All
            rspg = (opcode >> 18) & 0x3  # # All
            fca = (opcode >> 22) & 0x3  # # All
            fcb = (opcode >> 24) & 0x3  # # All
            st = (opcode >> 26) & 0x1  # # All
            tsua = (opcode >> 27) & 0x1  # # All
            fmt = (opcode >> 28) & 0x1  # # All
            operand = (opcode >> 32) & 0xfffff  # # All, Short
            instr = (opcode >> 52) & 0x1f  # # All, Short
            cond = (opcode >> 57) & 0x7  # # All, Short
            dc = (opcode >> 60) & 0x3  # # All
            hc = (opcode >> 62) & 0x3  # # All

            line = ''
            column = 0

            for pin in pins:
                if column in columns:
                    line = line + ' '

                if 'patsel' in display:
                    line = line + patSelect.toChar(pin.slot, pin.seg, pin.channel, ps)
                elif 'alias' in display:
                    patSel = patSelect(pin.slot, pin.seg, pin.channel, ps);
                    tgFmt = tgFormat(pin, vectors[site]['vecs'][pin][vec])
                    alias = aliasMap(patSel, tgFmt)
                    line = line + alias
                else:
                    line = line + ltoa(vectors[site]['vecs'][pin][vec], radix = 8, abc = abc)[-1]

                column = column + 1

            line = line + "%11s %7d (0x%05x) %9s %4d %4d" % (instName(instr), operand, operand, condName(cond), ps, ts)
            if 'long' in display:
                line = line + "%8s %8s %8s %8s %5s %5s %5s %8s %8s" % (rspgName(rspg), dspgName(dspg), fcName(fca), fcName(fcb), boolName(st), boolName(tsua), boolName(fmt), dcName(dc), hcName(hc))

            line = line + " %s" % (operandDecoder(regfile(pin.slot, pin.seg), instr, operand, cond))

            if vecs[vec] % 8 == 0:
                print('%8d+ %s' % (vecs[vec], line))
            else:
                print('%8d: %s' % (vecs[vec], line))

            row = row + 1
            if row in rows: print()


################################################################################
#

class rdict(dict):
    """recursive dictionary"""
    def __missing__(self, key):
        value = self[key] = type(self)()
        return value

    def dump(self):
        pprint.pprint(self)

def clamp(items, min, max):
    return [item for item in items if item < max and item >= min]


################################################################################
#
def retrieveSegmentOrderTable(units):
    buffer = rdict()

    #---------------------------------------------------------------------------
    for slot, seg in units:
        reg = regfile(slot = slot, seg = seg)
        mem = PatMem(slot = slot, seg = seg)

        pointer = reg.peek(STG.PVSOT_PTR) & STG.PVSOT_PTR_ADR
        length = (reg.peek(STG.PVSOT_LEN) >> STG.PVSOT_LEN_LGTH_OFFSET) & STG.PVSOT_LEN_LGTH
        enable = reg.peek(STG.PVSOT_LEN) >> STG.PVSOT_LEN_EN_OFFSET

        info = buffer[(slot , seg)]
        info['pointer'] = pointer
        info['length'] = length
        info['enable'] = enable

        sot = mem.read(pointer * 8, length * 4)

        patterns = list(range(length))

        for pattern in patterns:
            info = buffer[(slot , seg)]['patterns'][pattern]
            value = sot[pattern * 4:(pattern + 1) * 4]
            value = [ value[0] & 0xFFFFFFFF, value[1] & 0xFFFFFFFF, value[2] & 0xFFFFFFFF, value[ 3] & 0xFFFFFFFF]

            info['raw'] = value
            info['start vector'] = (value[0] >> 0) & 0xFFFFFFFF
            info['repeat'] = (value[1] >> 0) & 0xFFFF
            info['attr'] = (value[1] >> 16) & 0xFF
            info['type'] = (value[1] >> 24) & 0xFF
            info['stop vector'] = (value[2] >> 0) & 0xFFFFFFFF
            info['number of vectors'] = info['stop vector'] - info['start vector'] + 1
            info['last'] = ((value[3] >> 24) & 0xFF) == 0xe

    return buffer

def displaySegmentOrderTable(buffer, patterns = list(range(1024))):

    for slot, seg in  sorted(buffer.keys()):
            info = buffer[(slot , seg)];
            pointer = info['pointer']
            length = info['length']
            enable = info['enable']

            print()
            print("Pattern Segment Order Table (PVSOT). Slot = %d, Segment = %d" % (slot, seg))
            print()
            print("    -------------------+------------------------------------+--------------------------")
            print("    Parameter          | Value       Hex          Unit      | Comment")
            print("    -------------------+------------------------------------+--------------------------")
            print("    Enabled            | %10s                         | PVSOT_LEN.EN   = %08X" % (enable == 1, enable))
            print("    Pointer            | %10d  0x%08X   vectors   | PVSOT_PTR      = %08X" % (pointer, pointer, pointer))
            print("                       | %10d  0x%08X   words     |" % (pointer * 8, pointer * 8))
            print("    Number of patterns | %10d                         | PVSOT_LEN.LGTH = %08X" % (length, length))
            print("    -------------------+------------------------------------+--------------------------")
            print()

            entries = sorted(buffer[(slot , seg)]['patterns'].keys())

            if set(patterns) & set(entries):
                print()
                print("  %12s %4s %10s %10s %10s %8s %10s %3s %-8s" % ("Pattern No", "Type", "Start", "Stop", "Num", "Repeat", "Attr /2", " | ", "RAW (4 words)"))
                print("  %12s %4s %10s %10s %10s %8s %10s %3s %8s %8s %8s %8s" % ("----------", "----", "---------", "---------", "---------", "-------", "--------", " | ", "--------", "--------", "--------", "--------",))

                for pattern in entries:
                    if pattern in patterns:
                        info = buffer[(slot , seg)]['patterns'][pattern]
                    #    print "   %10d  %4s %8d   %08X %11d %10d %08X %3s %08X %08X %08X %08X" % (item, info['type'], info['start vector'], info['stop vector'], info['repeat'], info['attr'], " | ", info['raw'][0], info['raw'][1], info['raw'][2], info['raw'][3])
                        print("  %12d %4s %10d %10d %10d %8d %10s %3s %08X %08X %08X %08X" % (pattern, info['type'], info['start vector'], info['stop vector'], info['number of vectors'], info['repeat'], ltoa(info['attr'], radix = 2)[0:8], " | ", info['raw'][0], info['raw'][1], info['raw'][2], info['raw'][3]))
                print()


#-------------------------------------------------------------------------------
def dumpInfo(params):

    defaults = Params()
    defaults.update('no', list(range(1024)))
    defaults.update(params)
    patterns = defaults('no')
    pins = defaults.pins

    #---------------------------------------------------------------------------
    units = []
    for pin in pins:
        unit = (pin.slot, pin.seg)
        if unit not in units:
            units.append(unit)

    #---------------------------------------------------------------------------
    displaySegmentOrderTable(retrieveSegmentOrderTable(units), patterns)


################################################################################
#
def displayVecs(buffer, pins = [], vecs = [], columns = [], rows = [], display = ['pins','top'] , abc = "012345678"):

    pins = buffer['pins']
    vecs = buffer['vecs']
    offset = buffer['offset']
    text = []

    if len(vecs) == 0:  # no vectors - nothing to print
        return

    header = pins.header(columns = columns, display = display)

    for line in range(len(header) - 2):
        header[line] = "          " + header[line]

    header[-2] = "   Vector " + header[-2] + "     Opcode Operand ( in Hex) Condition   PS   TS"
    header[-1] = "--------- " + header[-1] + "    ------- ----------------- ---------   --   --"

    if 'long' in display:
        header[-2] = header[-2] + "    RSPG     DSPG FailCntA FailCntB Scope   TSU FreqT  DataCap  HistCap"
        header[-1] = header[-1] + "    ----  ------- -------- -------- -----   ---------  -------  -------"

    header[-2] = header[-2] + " Description/Comment"
    header[-1] = header[-1] + " -------------------"

    for line in header:
        print(('%s' % (line)))

    #-----------------------------------------------------------------------
    # printing vectors and opcodes
    patSelect = PatSelect()
    aliasMap = AliasMap()
    tgFormat = TgFormat()

    row = 0

    for vec in vecs:

        vecNo = vec + offset
        opcode = buffer['opcodes'][(pins[0].slot, pins[0].seg)][vecNo]

        ts = (opcode >> 0) & 0xff  # # All, Short
        ps = (opcode >> 8) & 0xff  # # All, Short
        dspg = (opcode >> 16) & 0x3  # # All
        rspg = (opcode >> 18) & 0x3  # # All
        fca = (opcode >> 22) & 0x3  # # All
        fcb = (opcode >> 24) & 0x3  # # All
        st = (opcode >> 26) & 0x1  # # All
        tsua = (opcode >> 27) & 0x1  # # All
        fmt = (opcode >> 28) & 0x1  # # All
        operand = (opcode >> 32) & 0xfffff  # # All, Short
        instr = (opcode >> 52) & 0x1f  # # All, Short
        cond = (opcode >> 57) & 0x7  # # All, Short
        dc = (opcode >> 60) & 0x3  # # All
        hc = (opcode >> 62) & 0x3  # # All

        line = ''
        column = 0

        for pin in pins:
            if column in columns:
                line = line + ' '

            if 'patsel' in display:
                line = line + patSelect.toChar(pin.slot, pin.seg, pin.channel, ps)

            elif 'alias' in display:
                patSel = patSelect(pin.slot, pin.seg, pin.channel, ps);
                tgFmt = tgFormat(pin, buffer['data'][pin][vecNo])
                alias = aliasMap(patSel, tgFmt)
                line = line + alias
            else:
                line = line + ltoa(buffer['data'][pin][vecNo], radix = 8, abc = abc)[-1]

            column = column + 1

        line = line + "%11s %7d (0x%05x) %9s %4d %4d" % (instName(instr), operand, operand, condName(cond), ps, ts)
        if 'long' in display:
            line = line + "%8s %8s %8s %8s %5s %5s %5s %8s %8s" % (rspgName(rspg), dspgName(dspg), fcName(fca), fcName(fcb), boolName(st), boolName(tsua), boolName(fmt), dcName(dc), hcName(hc))

        line = line + " %s" % (operandDecoder(regfile(pin.slot, pin.seg), instr, operand, cond))

        if vec % 8 == 0:
            text.append('%8d+ %s' % (vec, line))
        else:
            text.append('%8d: %s' % (vec, line))

        row = row + 1
        if row in rows: text.append('')

        if (row % 64) == 0:
            for line in text:
                print(line)
            text = []

    for line in text:
        print(line)


#-------------------------------------------------------------------------------
def dumpPatMem2(params):

    defaults = Params()
    defaults.update('num', 16)
    defaults.update('vecs', list(range(16)))
    defaults.update('rows', [])
    defaults.update('cols', range(8, 1024, 8))
    defaults.update('no', [0])
    defaults.update('offset', 0)
    defaults.update('display', [])
    defaults.update('opts', [])

    defaults.update(params)

    num = defaults('num')
    offset = defaults('offset')
    vecs = defaults('vecs')
    display = defaults('display')
    opts  = defaults('opts')
    format = defaults('format')
    patterns = defaults('no')
    pins = defaults('pins')
    abc = defaults('abc')
    columns = defaults('cols')
    rows = defaults('rows')

    if '--sites' in params('options'):
        sites = pins.sites
    else:
        sites = [pins.sites[0]]
        pins = pins.filter(sites = sites)

    if len(vecs) == 1 and '--num' in params('options'):
        vecs = list(range(vecs[0], vecs[0] + num))

    num = max(vecs) - min(vecs) + 1

    buffer = rdict()

    addressing = 'absolute' 
    if '--no' in params('options'):
        addressing = 'relative'

    #---------------------------------------------------------------------------
    for site in sites:
        buffer['pins per site'][site] = pins.filter(sites = site)

    #---------------------------------------------------------------------------
    units = []
    for pin in pins:
        unit = (pin.slot, pin.seg)
        if unit not in units:
            units.append(unit)

    #---------------------------------------------------------------------------
    for slot, seg  in units:
        buffer['pins per unit'][(slot, seg)] = pins.filter(slots = slot, segs = seg)


    #---------------------------------------------------------------------------
    buffer['segment order table'] = retrieveSegmentOrderTable(units)

    if '--info' in params('options'):
        displaySegmentOrderTable(buffer['segment order table'], patterns)
        if '--vecs' not in params('options') and '--no' not in params('options') and '--pattern' not in params('options'):
            return

    #---------------------------------------------------------------------------
    # read pattern memory
    patInfo = rdict()

    if 'mspg' in  opts:
        patInfo['type'] = 'mspg'
        patInfo[unit]['number of patterns'] = 1

        for unit in units:
            slot, seg = unit

            reg = regfile(slot, seg)

            startVector = reg.peek(STG.MSPVEC_PTR) & STG.MSPVEC_PTR_ADR
            numVectors = reg.peek(STG.MSPVEC_LEN) & STG.MSPVEC_LEN_LGTH
            stopVector = startVector + numVectors - 1

            firstBlock = FLOORM(min(vecs), 8) // 8
            lastBlock = FLOORM(min(vecs) + numVectors - 1, 8) // 8

            if '--force' in params('options'):
                lastBlock = FLOORM(max(vecs), 8) // 8

            numBlocks = lastBlock - firstBlock + 1
            address = (startVector + firstBlock * 8) * 8

            patInfo[unit][0]['vecs'] = clamp(vecs, firstBlock * 8, (lastBlock + 1) * 8)
            patInfo[unit][0]['vector offset'] = -(firstBlock * 8)
            patInfo[unit][0]['address'] = address
            patInfo[unit][0]['data'] = PatCacheMem(slot, seg).read(addr = address, num = numBlocks * 64)

    #---------------------------------------------------------------------------
    #
    elif 'pvpc' in  opts:

        patInfo['type'] = 'pvpc'
        patInfo[unit]['number of patterns'] = 1

        for unit in units:
            slot, seg = unit

            startVector = 0
            numVectors = num
            stopVector = startVector + numVectors - 1

            firstBlock = FLOORM(min(vecs), 8) // 8
            lastBlock = FLOORM(min(vecs) + numVectors - 1, 8) // 8

            if '--force' in params('options'):
                lastBlock = FLOORM(max(vecs), 8) // 8

            numBlocks = lastBlock - firstBlock + 1
            address = (startVector + firstBlock * 8) * 8

            patInfo[unit][0]['vecs'] = clamp(vecs, firstBlock * 8, (lastBlock + 1) * 8)
            patInfo[unit][0]['vector offset'] = -(firstBlock * 8)
            patInfo[unit][0]['address'] = address
            patInfo[unit][0]['data'] = PatCacheMem(slot, seg). read(addr = address, num = numBlocks * 64)

    else:

        patInfo['type'] = 'pvpg'

        for unit in units:
            slot, seg = unit
            numPatterns = buffer['segment order table'][unit]['length']

            for pattern in range(numPatterns):

                 if pattern in patterns:
                     startVector = buffer['segment order table'][unit]['patterns'][pattern]['start vector']
                     stopVector = buffer['segment order table'][unit]['patterns'][pattern]['stop vector']
                     numVectors = buffer['segment order table'][unit]['patterns'][pattern]['number of vectors']

                     
                     if addressing == 'absolute': 
                         startVector = 0

                     firstBlock = FLOORM(min(vecs), 8) // 8
                     lastBlock = FLOORM(min(vecs) + numVectors - 1, 8) // 8

                     if '--force' in params('options'):
                         lastBlock = FLOORM(max(vecs), 8) // 8

                     numBlocks = lastBlock - firstBlock + 1
                     address = (startVector + firstBlock * 8) * 8

                     patInfo[unit][pattern]['vecs'] = clamp(vecs, firstBlock * 8, (lastBlock + 1) * 8)
                     patInfo[unit][pattern]['vector offset'] = -(firstBlock * 8)
                     patInfo[unit][pattern]['address'] = address
                     patInfo[unit][pattern]['data'] = PatMem(slot, seg).read(addr = address, num = numBlocks * 64)


    #---------------------------------------------------------------------------
    # raw dump
    if format == 'raw':
        for pattern in patterns:
            for site in sites:
                for unit in buffer['pins per site'][site].units:
                    vecs = patInfo[unit][pattern]['vecs']
                    data = patInfo[unit][pattern]['data']
                    address = patInfo[unit][pattern]['address']

                    if data:

                        print('PATTERN %d, SITE_%d, SLOTS, SEGMENTS: %s' % (pattern, site, unit))

                        if patInfo['type'] == 'pvpg' or patInfo['type'] == 'mspg' :
                            dumpPatMemRaw2(address, data)

                        if patInfo['type'] == 'pvpc':
                            dumpPatCacheRaw(vecs[0], data)
        return


    #-----------------------------------------------------------------------
    # extract vectors
    for pattern in patterns:

        for unit in units:
            slot, seg = unit
            pins = buffer['pins per unit'][unit]
            data = patInfo[unit][pattern]['data']

            numVecs = len(data) // 8

            for pin in pins:
                buffer['vecs'][pattern][pin] = []
                channel = pin.channel

                if patInfo['type'] == 'pvpg' or patInfo['type'] == 'mspg' :

                    for chunkNo in range(numVecs // 8) :
                        offset = chunkNo * 64
                        for vec in range (8):
                            shift = [0, 8, 16, 24][channel % 4] + vec
                            A = (data[offset + channel // 4 + 0] >> shift) & 1
                            B = (data[offset + channel // 4 + 16] >> shift) & 1
                            C = (data[offset + channel // 4 + 32] >> shift) & 1
                            buffer['vecs'][pattern][pin].append(A * 1 + B * 2 + C * 4)

                elif patInfo['type'] == 'pvpc':  # per vector

                        for vec in range (numVecs):
                            offset = vec * 8
                            A = (data[offset + channel // 32 + 0 ] >> (channel % 32)) & 1
                            B = (data[offset + channel // 32 + 2 ] >> (channel % 32)) & 1
                            C = (data[offset + channel // 32 + 4 ] >> (channel % 32)) & 1
                            buffer['vecs'][pattern][pin].append(A * 1 + B * 2 + C * 4)


    #---------------------------------------------------------------------------
    # extract opcodes
    for pattern in patterns:

        for unit in units:
            slot, seg = unit
            data = data = patInfo[unit][pattern]['data']

            numVecs = len(data) // 8

            buffer['opcodes'][pattern][unit] = []

            if patInfo['type'] == 'pvpg' or patInfo['type'] == 'mspg' :

                for chunkNo in range(numVecs // 8) :
                    offset = chunkNo * 64
                    for vec in range (8):
                        opcode = ((data[offset + vec * 2 + 48] & 0x1FFFFFFF) << 0) + ((data[offset + vec * 2 + 49] & 0xFFFFFFFF) << 32)
                        buffer['opcodes'][pattern][unit].append(opcode)

            elif patInfo['type'] == 'pvpc':  # per vector
                for vec in range (numVecs):
                    offset = vec * 8
                    opcode = ((data[offset + 6] & 0x1FFFFFFF) << 0) + ((data[offset + 7] & 0xFFFFFFFF) << 32)
                    buffer['opcodes'][pattern][unit].append(opcode)

    #---------------------------------------------------------------------------
    # print
    if len(vecs) == 0:  # no vectors - nothing to print
        return
    
    numVecs = rdict()
    for pattern in patterns:
        numVecs[pattern] = set()

    for pattern in patterns:
        for unit  in units:
            numVecs[pattern].add(patInfo[unit][pattern]['number of vectors'] or 0)

    for pattern in patterns:
        mtd = False

        if '--force' not in params('options'):
            mtd = (len(numVecs[pattern]) != 1)  or (buffer['segment order table'][(units[0])]['pointer'] > 0x06000000)  # # qqq review

        if not mtd:
            for site in sites:
                temp = rdict()
                pins = buffer['pins per site'][site]
                unit = (pins[0].slot, pins[0].seg)

                if pattern < patInfo[unit]['number of patterns']:

                    temp['pins'] = pins
                    temp['offset'] = patInfo[unit][pattern]['vector offset']
                    temp['vecs'] = patInfo[unit][pattern]['vecs']
                    temp['opcodes'] = buffer['opcodes'][pattern]
                    temp['data'] = buffer['vecs'][pattern]

                    #-----------------------------------------------------------
                    if len(sites) > 1: print()
                    print('PATTERN %d, SITE_%d, SLOTS/SEGMENTS list : %s' % (pattern, site, pins.units))
                    print()

                    displayVecs(temp, columns = columns, rows = rows, display = display, abc = abc)
        else:
            for unit  in units:
                slot, seg = unit
                temp = rdict()
                pins = buffer['pins per unit'][unit]

                if pattern < patInfo[unit]['number of patterns']:
                    temp['pins'] = pins
                    temp['offset'] = patInfo[unit][pattern]['vector offset']
                    temp['vecs'] = patInfo[unit][pattern]['vecs']
                    temp['opcodes'] = buffer['opcodes'][pattern]
                    temp['data'] = buffer['vecs'][pattern]

                    #-----------------------------------------------------------
                    if len(units) > 1: print()
                    print('PATTERN %d,  SLOT %d, SEGMENT %d, SITES %s' % (pattern, slot, seg, pins.sites))
                    print()

                    displayVecs(temp, columns = columns, rows = rows, display = display, abc = abc)


################################################################################
#
def __init__():
    registry['dumpers']['patmem'] = dumpPatMem, 'Displays pattern memory'
    registry['dumpers']['pvsot'] = dumpInfo, 'Displays parallel (pattern, pvpg) segment order table'
    registry['dumpers']['pat'] = dumpPatMem2, 'Displays pattern memory. Same as patmem.'
    registry['help']['dumpers']['patmem'] = """
        Options:
             --vec    = starting vector number
             --num    = number of vectors
             --format = default, raw
             --raw      same is --format=raw
             --abc    = "ABCDEFGH" - prints A for  zeros, B for ones, etc..

             --display   = resource   - instead of pin name displays resource name in header
             --display   = channels   - instead of pin name displays cannel number in header 
             --display   = patsel     - displays per vector pattern select information
             --display   = pvpc       - displays pattern memory cache
             --display   = mspg       - displays MSPG pattern
             --display   = long       - displays all OPC fields (0,1) including raw vector memory data.
             --display   = alias      - experimental, will guess and display alias characters.
        Notes:
             --dispaly argumants are stackable: --dispaly=patsel,resources 
             --display=xxx ignored if format is raw

        Examples:
             --display=pvpc          - displays per vector pattern from cache
             --display=patsel,mspg   - displays per vector pattern select information for MSPG pattern
    """


__init__()

################################################################################
#

################################################
# MAIN:
def main():
    pass
#--------------------------------------------------------------------------------------

if __name__ == '__main__':
    main()
