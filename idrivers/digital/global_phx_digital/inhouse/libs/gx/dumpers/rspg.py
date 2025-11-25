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
clamp = lambda n, minn, maxn: max(min(maxn, n), minn)

################################################################################
#
class rspg:

    def __init__(self):
        pass

    @staticmethod
    def infoDump(params):
        """Dumps rspg setup"""

        #-----------------------------------------------------
        pins = params['pins']
        units = []

        for pin in pins:
            unit = (pin.slot, pin.seg, pin.channel // 8)
            if unit not in units:
                units.append(unit)

        print("%8s%8s%5s%10s%10s%10s%8s%8s%8s" % ("Slot", "Segment", "RSPG", "RSP_IPTR", "RSP_STPC", "RSP_SOC", "Enable", "Address", "Length"))
        print("%8s%8s%5s%10s%10s%10s%8s%8s%8s" % ("----", "-------", "----", "--------", "--------", "-------", "------", "-------", "-------"))

        for slot, seg, unit in units:
           reg = regfile(slot = slot, seg = seg, pin = unit * 8)
           val = reg.peek(STG.RSP_SOC);

           enable = (val >> 30) & 1
           addr = (val >> 0) & 0x3FF
           num = ((val >> 16) & 0x3FF) + 1

           print("%8s%8d%5d%10s%10s%10s%8s%8d%8d" % (slot, seg, unit, ltoa(reg.peek(STG.RSP_IPTR)), ltoa(reg.peek(STG.RSP_STPC)), ltoa(val), ['No', 'Yes'][enable], addr, num))
        print()


    @staticmethod
    def vecDump(params):
        """Dump of RSP vectors"""
        #----------------------------------------------------------------------------
        defaults = Params()
        defaults.update('cols', [])
        defaults.update('rows', [])
        defaults.update('addr', 0)
        defaults.update('vecs', list(range(8)))
        defaults.update('num', None)
        defaults.update('display', ['pins', 'top'])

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

        buffer = rdict()
        sites = pins.sites

        #-----------------------------------------------------------------------
        units = []
        for pin in pins:
            unit = (pin.slot, pin.seg, pin.channel // 8)
            if unit not in units:
                units.append(unit)

        #-----------------------------------------------------------------------
        for slot, seg, unit in units:
            mem = RspMem(slot = slot, seg = seg, unit = unit)
            data = mem.read(addr = 0, num = 8 * 1024 // 32)
            buffer['mem'][(slot, seg, unit)] = data

        #-----------------------------------------------------------------------
        if format in ['raw']:

            for unit in units:
                print("Slot %d, Segment %d, Unit %d" % (unit))
                if columns == [] : columns = [8]
                dump(data = buffer['mem'][unit][addr:addr + num], addr = addr, radix = radix, abc = abc, columns = columns[0])
                print()

        #-----------------------------------------------------------------------
        elif format in ['default']:

            reg = regfile (pins[0].slot, pins[0].seg, pins[0].channel)
            RSP_SOC = reg.peek(STG.RSP_SOC);

            #-------------------------------------------------------------------
            # correct all arguments to make them sane

            if 'force' in params or 'all' in params:
                enable = 1
                offset = 0
                num = 1024
            else:
                enable = (RSP_SOC >> 30) & 1
                offset = -((RSP_SOC >> 0) & 0x3FF)
                num = ((RSP_SOC >> 16) & 0x3FF) + 1

            vecs = [vec for vec in vecs if vec < num]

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
                    unit = (pin.slot, pin.seg, pin.channel // 8)

                    for vec in vecs:
                         buffer['vec'][site][pin].append((buffer['mem'][unit][(vec + offset) // 32 * 8 + pin.channel % 8] >> ((vec + offset) % 32)) & 1)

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
    def muxDump(params):
        """ Prints RSPG low-speed mux configuration"""
        print("""
        The association of tester channels and RSPG memory channels is fixed:
          Channel <=  RSPG_NUMBER : Channel / 8, RSPG_CHANNEL : Channel % 8
        """)
        pass


################################################################################
#
def __init__():
    registry['dumpers']['rspg.mux'] = rspg.muxDump, 'Displays RSPG DAT_SEL_CFG register'
    registry['dumpers']['rspg.info'] = rspg.infoDump, 'Displays RSPG registers'
    registry['dumpers']['rspg.vec'] = rspg.vecDump, 'Displays RSPG (reg send) vectors '


    registry['help']['dumpers']['rspg.mux'] = """
        Name          |  Function
        --------------+-------------------------------------
        DAT_SEL_CFG   | Data Source Selection

        Options:
            --format = <1,2,3,raw,default> default = 1
        """

    registry['help']['dumpers']['rspg.info'] = """
        Name          | Function
        --------------+-------------------------------------
        RSP_IPTR      | RSP current vector address
        RSP_STPC      | RSP Test Counter
        RSP_SOC       | RSP Segment order cache
        RSP_MEM_P     | RSP vector memory pointer
        RSP_MEM       | RSP vector memory

        Options:
            --radix  = 2..16. Displays raw data using specified radix.
        """

    registry['help']['dumpers']['rspg.vec'] = """
        Options:
            --format  = default,raw
            --vec     = Starting vector number
            --num     = Number of vectors
        """


__init__()
################################################################################
#
if __name__ == '__main__':
    main()
    pass

