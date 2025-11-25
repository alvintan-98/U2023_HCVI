#!/usr/bin/python3

import shlex
import pprint
from   functools import partial

from libs.generic import parser
from libs.generic.peek import peek
from libs.generic.dump import dump as dump
from libs.generic.decorators import  memoized
from libs.gx.common.regfile import regfile
from libs.generic.utils import *
from libs.generic.pins import *
from libs.generic.params import Params
from libs.gx.common.mem import *
from libs.generic.registry import registry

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
clamp = lambda n, minn, maxn: max(min(maxn, n), minn)

################################################################################
#
class Capture:

    @staticmethod
    def vecDump(params):
        "Dump of Capture Memory"

        #----------------------------------------------------------------------------
        defaults = Params()
        defaults.update('cols', [])
        defaults.update('rows', [])
        defaults.update('addr', 0)
        defaults.update('vecs', list(range(8)))
        defaults.update('num', 0)
        defaults.update('display', [])

        defaults.update(params)
        pins = defaults.pins
        addr = defaults('addr')

        vecs = defaults('vecs')
        num = defaults('num')
        offset = defaults('offset')
        radix = defaults('radix')
        abc = defaults('abc')
        format = defaults('format')
        columns = defaults('cols')
        rows = defaults('rows')
        display = defaults('display')

        if len(vecs) == 1 and '--num' in params('options'):
            vecs = list(range(vecs[0], vecs[0] + num))

        num = max(vecs) - min(vecs) + 1

        if 'force' not in params:
            CSC_PTR = regfile(pins[0].slot, pins[0].seg).peek(STG.CSC_PTR) & STG.CSC_PTR_ADR
            numCapturedVecs = CSC_PTR // 2
            if params.verbose > 1:
                print("Number of captured vectors = %d" % numCapturedVecs)
            vecs = [vec for vec in vecs if vec < numCapturedVecs]
            if vecs == []: return
            num = max(vecs) - min(vecs) + 1


        sites = sorted(pins.sites)

        buffer = rdict()
        sites = pins.sites

        #-----------------------------------------------------------------------
        units = []
        for pin in pins:
            unit = (pin.slot, pin.seg)
            if unit not in units:
                units.append(unit)

        #-----------------------------------------------------------------------
        for slot, seg in units:
            mem = CaptMem(slot = slot, seg = seg)
            data = mem.read(addr = min(vecs) * 2, num = num * 2)
            buffer['mem'][(slot, seg)] = data


        #-----------------------------------------------------------------------
        if format in ['raw']:

            for unit in units:
                print("Slot %d, Segment %d" % (unit))
                if columns == [] : columns = [8]
                dump(data = buffer['mem'][unit][0:num * 2], addr = vecs[0] * 2, radix = radix, abc = abc, columns = columns[0])
                print()

        elif format in ['default']:

            #-------------------------------------------------------------------
            # filtering pins per site
            for site in sites:
                buffer['pins'][site] = pins.filter(sites = site)

            #-------------------------------------------------------------------
            # extracting relevant bits from memory
            for site in sites:
                pins = buffer['pins'][site]

                for pin in pins:
                    buffer['vec'][site][pin] = []
                    unit = (pin.slot, pin.seg)

                    # print buffer['mem'][unit]
                    for vec in vecs:
                        # print ((vec - vecs[0]) * 2 + pin.channel // 32)
                        buffer['vec'][site][pin].append(abc[(buffer['mem'][unit][ (vec - vecs[0]) * 2 + pin.channel // 32] >> (pin.channel % 32)) & 1])

            #-------------------------------------------------------------------
            #  printing
            for site in sites:

                pins = buffer['pins'][site]

                header = pins.header(columns = columns, display = display)

                for line in range(len(header) - 2):
                    header[line] = "          " + header[line]

                header[-2] = "   Vector " + header[-2]
                header[-1] = "   ------ " + header[-1]

                print('SITE_%d' % site)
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
                        cols.append("%s" % buffer['vec'][site][pin][row])
                        col = col + 1

                    print('%9s %s' % (vec, ''.join(cols)))

                    row = row + 1
                print()


    @staticmethod
    def wfvecDump(params):
        "Dump of Capture Memory"

        #----------------------------------------------------------------------------
        defaults = Params()
        defaults.update('cols', [])
        defaults.update('rows', [])
        defaults.update('addr', 0)
        defaults.update('vecs', [0])
        defaults.update('num', 32)
        defaults.update('display', [])

        defaults.update(params)
        pins = defaults.pins
        addr = defaults('addr')

        vecs = defaults('vecs')
        num = defaults('num')
        offset = defaults('offset')
        radix = defaults('radix')
        abc = defaults('abc')
        format = defaults('format')
        columns = defaults('cols')
        rows = defaults('rows')

        display = defaults('display')

        align = 'bottom'
        if 'top' in display:
            align = 'top'

        if len(vecs) == 1:   vecs = list(range(vecs[0], vecs[0] + num, 1))
        else:                num = max(vecs) - min(vecs) + 1

        if 'force' not in params:
            CSC_PTR = regfile(pins[0].slot, pins[0].seg).peek(STG.CSC_PTR) & STG.CSC_PTR_ADR
            numCapturedVecs = CSC_PTR // 4
            if params.verbose > 1:
                print("Number of captured vectors = %d" % numCapturedVecs)
            vecs = [vec for vec in vecs if vec < numCapturedVecs]
            # vecs = filter(lambda vec: vec < numVecs, numCapturedVecs)
            if vecs == []:
                print("No vectors captured. Use --force.")
                return

            num = max(vecs) - min(vecs) + 1
            abc = "ZLH-"


        sites = sorted(pins.sites)

        buffer = rdict()
        sites = pins.sites

        #-----------------------------------------------------------------------
        units = []
        for pin in pins:
            unit = (pin.slot, pin.seg)
            if unit not in units:
                units.append(unit)

        #-----------------------------------------------------------------------
        for slot, seg in units:
            mem = CaptMem(slot = slot, seg = seg)
            data = mem.read(addr = min(vecs) * 4, num = num * 4)
            buffer['mem'][(slot, seg)] = data


        #-----------------------------------------------------------------------
        if format in ['raw']:

            for unit in units:
                print("Slot %d, Segment %d" % (unit))
                if columns == [] : columns = [8]
                dump(data = buffer['mem'][unit][0:num * 4], addr = vecs[0] * 4, radix = radix, abc = abc, columns = columns[0])
                print()

        elif format in ['default']:

            #-------------------------------------------------------------------
            # filtering pins per site
            for site in sites:
                buffer['pins'][site] = pins.filter(sites = site)

            #-------------------------------------------------------------------
            # extracting relevant bits from memory
            for site in sites:
                pins = buffer['pins'][site]

                for pin in pins:
                    buffer['vec'][site][pin] = []
                    unit = (pin.slot, pin.seg)

                    for vec in vecs:
                        buffer['vec'][site][pin].append(abc[(buffer['mem'][unit][ (vec - vecs[0]) * 4 + pin.channel // 16] >> (pin.channel % 16)) & 3])

            #-------------------------------------------------------------------
            #  printing
            for site in sites:

                pins = buffer['pins'][site]

                header = pins.header(columns = columns, display = display)
                
                for line in range(len(header) - 2):
                    header[line] = "          " + header[line]
                
                header[-2] = "   Vector " + header[-2]
                header[-1] = "   ------ " + header[-1]

                print('SITE_%d' % site)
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
                        cols.append("%s" % buffer['vec'][site][pin][row])
                        col = col + 1

                    print('%9s %s' % (vec, ''.join(cols)))

                    row = row + 1
                print()

    #----------------------------------------------------------------------------
    @staticmethod
    def infoDump(params):
        cmd = 'peek CLC_CSR CSC_CSR CSC_PTR CGEN_LEN CGEN_CSR CLC_DAT_P'
        if 'help' in params.args:
           cmd = cmd + ' ' + 'help'
        params.args = shlex.split(cmd)
        parser.dispatch(params)

################################################################################
#
def __init__():
    registry['dumpers']['capt'] = Capture.vecDump, 'Displays vectors. Same as capt.vec.'
    registry['dumpers']['wf.vec'] = Capture.wfvecDump, 'Displays vectors. Waveform capture: 2 bits per sample.'
    registry['dumpers']['capt.vec'] = Capture.vecDump, 'Displays vectors. Dsp capture: 1 bit per sample.'
    registry['dumpers']['capt.info'] = Capture.infoDump, 'Displays registers'
    registry['help']['dumpers']['wf.vec'] = registry['help']['dumpers']['capt.vec'] = """
        Options:
            --vec    = Starting vector number
            --num    = Number of vectors
            --format = default, raw
            --raw      same is --format=raw
            --radix  = 2..16. Displays raw data using specified radix.
                       The options is ignored if format isn't raw.
            --abc    = "XY" - displays X for  zeros, Y for ones

            --display   = channels.     Displays board channels in signal header.
            --display   = pins.         Displays pins in signal header.
            --display   = resources.     Displays pins in signal header.
"""

    registry['help']['dumpers']['capt.info'] = """
        Name          |  Function
        --------------+-------------------------------------
        CLC_CSR       | Capture Load Control/Status Register
        CSC_CSR       | Capture Store Control/Status Register
        CSC_PTR       | Capture Store Pointer
        CGEN_LEN      | Capture Length
        CGEN_CSR      | Capture Data Generation Control/Status
        CLC_DAT_P     | Capture Load Pointer
        CLC_DAT       | Capture Load Cache Data

        Options:
            --radix  = 2..16. Displays raw data using specified radix.
"""

__init__()
################################################################################
#

if __name__ == '__main__':
    main()
    pass
