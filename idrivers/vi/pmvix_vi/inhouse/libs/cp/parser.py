#!/usr/bin/python3
import os, sys, re
import datetime
import shlex
import time
import textwrap
from functools import  partial

################################################################################
from ..generic.registry import registry
from ..generic.utils import clamp

from .pins     import Pins, PinGroup
from .params   import Params
from .help     import help as help


################################################################################
# import getopt

class getopt:
    autocorrect = True
    """Parser for command line options. Modified C style getopt."""
    ############################################################################
    class GetoptError(Exception):
        opt = ''
        msg = ''
        def __init__(self, *args):
            self.args = args
            if len(args) == 1:
                self.msg = args[0]
            elif len(args) == 2:
                self.msg = args[0]
                self.opt = args[1]

        def __str__(self):
            return self.msg

    class MissingArgument(GetoptError):
        pass

    class UnexpectedArgument(GetoptError):
        pass

    class AmbiguousPrefix(GetoptError):
        pass

    class UnknownOption(GetoptError):
        pass

    ############################################################################
    @staticmethod
    def getopt(args, shortopts, longopts = []):

        opts = []
        prog_args = []
        if isinstance(longopts, str):
            longopts = [longopts]
        else:
            longopts = list(longopts)

        while args:
            if args[0] == '--':
                prog_args += args[1:]
                break

            if args[0][:2] == '--':
                opts, args = getopt.doLongs(opts, args[0][2:], longopts, args[1:])

            elif args[0][:1] == '-' and args[0] != '-' and not args[0][1].isdigit():
                try:
                    opts, args = getopt.doShorts(opts, args[0][1:], shortopts, args[1:])
                except getopt.GetoptError as err:
                    try:
                        opts, args = getopt.doLongs(opts, args[0][1:], longopts, args[1:])
                    except getopt.GetoptError as err:
                        raise err
            else:
                prog_args.append(args[0])
                args = args[1:]

        return opts, prog_args

    ############################################################################
    @staticmethod
    def doLongs(opts, opt, longopts, args):

        def hasArg(opt, longopts):

            ####################################################################
            if  0:
                def lev(a, b):
                    if not a: return len(b)
                    if not b: return len(a)
                    return min(lev(a[1:], b[1:]) + (a[0] != b[0]), lev(a[1:], b) + 1, lev(a, b[1:]) + 1)
            else:
                def lev(s1, s2):
                    if len(s1) < len(s2):
                        return lev(s2, s1)

                    if len(s2) == 0:
                        return len(s1)

                    previous_row = list(range(len(s2) + 1))
                    for i, c1 in enumerate(s1):
                        current_row = [i + 1]
                        for j, c2 in enumerate(s2):
                            insertions = previous_row[j + 1] + 1 # j+1 instead of j since previous_row and current_row are one character longer
                            deletions = current_row[j] + 1       # than s2
                            substitutions = previous_row[j] + (c1 != c2)
                            current_row.append(min(insertions, deletions, substitutions))
                        previous_row = current_row

                    return previous_row[-1]

            ####################################################################
            optlen = len(opt)
            for i in range(len(longopts)):
                x, y = longopts[i][:optlen], longopts[i][optlen:]

                if opt != x:
                    continue

                if y != '' and y != '=' and i + 1 < len(longopts):
                    if opt == longopts[i + 1][:optlen]:
                        raise getopt.AmbiguousPrefix("option '%s' not a unique prefix" % opt, opt)
                if longopts[i][-1:] in ('=',):
                    return 1, longopts[i][:-1]

                return 0, longopts[i]

            if getopt.autocorrect:
                r = []
                for option in longopts:
                    temp = option.split('=')[0]
                    r.append((float(lev(opt, temp)) / len(opt), temp))
                r = sorted(r)[0:4]
#                print r
                if r[1][0] - r[0][0] > 0.099 and r[0][0] < 0.9:
                    print("%10s  guessed: '--%s'." % ("'%s'?:" % opt, r[0][1]))
                    return hasArg(r[0][1], longopts)
                else:
                    print("%10s ['--%s', '--%s']?" % ("'%s'?:" % opt, r[0][1], r[1][1]))

            raise getopt.UnknownOption("option '--%s' not recognized" % opt, opt)

        # ----------------------------------------------------------------------
        try:
            i = opt.index('=')
            opt, optarg = opt[:i], opt[i + 1:]
        except ValueError:
            optarg = None

        has_arg, opt = hasArg(opt, longopts)
        if has_arg:
            if optarg is None:
                if not args:
                    raise getopt.MissingArgument("option '--%s' requires argument" % opt, opt)
                optarg, args = args[0], args[1:]
        elif optarg:
            raise getopt.UnexpectedArgument("option '--%s' must not have an argument" % opt, opt)
        opts.append(('--' + opt, optarg or ''))
        return opts, args

    ############################################################################
    @staticmethod
    def doShorts(opts, optstring, shortopts, args):

        def hasArg(opt, shortopts):
            for i in range(len(shortopts)):
                if opt == shortopts[i] != ':':
                    return shortopts[i + 1:i + 2] == ':'
            raise getopt.UnknownOption("option '-%s' not recognized" % opt, opt)

        # ----------------------------------------------------------------------

        while optstring != '':
            opt, optstring = optstring[0], optstring[1:]
            if hasArg(opt, shortopts):
                if optstring == '':
                    if not args:
                        raise getopt.MissingArgument("option '-%s' requires argument" % opt, opt)
                    optstring, args = args[0], args[1:]
                optarg, optstring = optstring, ''
            else:
                optarg = ''
            opts.append(('-' + opt, optarg))
        return opts, args

################################################################################
def parseList1(list, first = 0, step = 1, last = 2048):
    # QQQ replace that with a better parser

    items = []
    for group in list.split(','):

        item = []
        val = group.split(':');

        if len(val) == 1 and val[0] != '':
            items.append(int(val[0]))

        # from:to (step is omitted)
        elif len(val) == 2:
            if val[0] == '': val[0] = first
            else:            val[0] = int(val[0])

            if val[1] == '': val[1] = val[0] + last
            else:            val[1] = int(val[1])

            if val[0] <= val[1]:
                item = list(range(val[0], val[1], step))
            else:
                val[0], val[1] = val[1], val[0]
                item = list(range(val[0], val[1], step))
                item.reverse()

        # from:step:to
        elif len(val) == 3:
            if val[0] == '': val[0] = first
            else:            val[0] = int(val[0])
            if val[1] == '': val[1] = step
            else:            val[1] = int(val[1])
            if val[2] == '': val[2] = val[0] + last
            else:            val[2] = int(val[2])

            if val[1] < 0:
                val[0], val[2] = val[2], val[0]

            if val[0] <= val[2]:  # ignore -sign
                item = list(range(val[0], val[2], abs(val[1])))
            else:
                val[0], val[2] = val[2], val[0]
                item = list(range(val[0], val[2], abs(val[1])))
                item.reverse()
        else: pass
        if len(item):
            items.extend(item)
    return items

parseSites = partial(parseList1, first = 1, step = 1, last = 1024)
parseSlots = partial(parseList1, first = 0, step = 1, last = 256)
parseSegs = partial(parseList1, first = 1, step = 1, last = 4)
parseNo = partial(parseList1, first = 0, step = 1, last = 4096)

################################################################################
#
def parseList2(list, first = 0, step = 1, last = 2048):
 # QQQ replace that with a better parser
    items = []
    stop = 0
    for group in list.split(','):

        item = []
        val = group.split(':');

        if len(val) == 1:
            stop = stop + int(val[0])
            items.append(stop)

        elif len(val) == 2:
            if val[0] == '': val[0] = first
            else:            val[0] = int(val[0])

            if val[1] == '': val[1] = last
            else:            val[1] = int(val[1])

            for pos in range(0, val[0] * val[1], val[0]):
                items.append(stop + pos + val[0])
            stop = items[-1]

    return items

parseRows = partial(parseList2, first = 1, step = 1, last = 1024)
parseCols = partial(parseList2, first = 1, step = 1, last = 64)
parseRange = parseList1

################################################################################
def parsePinList(list, pinGroups, sites, slots, segs, first = 0, step = 1, last = 2048):
 # QQQ replace that with a better parser
    pins = Pins()
    items = []

    pinGroupName = None

    for group in list.split(','):

        item = []
        val = group.split(':');

        if val[0] != '' and not val[0].isdigit():
            pinGroupName = val[0]
            if pinGroupName not in list(pinGroups.keys()):
                registry['importGroups'](registry['groups'], pinGroupName)
            val = val[1:]

        if len(val) == 1:
            if  val[0] == '': item = [first]
            else:            item = [int(val[0])]

        # from:to (step=1)
        elif len(val) == 2:
            if val[0] == '': val[0] = first
            else:            val[0] = int(val[0])

            if pinGroupName == None:
                if val[1] == '':  val[1] = val[0] + last
                else:             val[1] = int(val[1])
            else:
                if val[1] == '':  val[1] = len(pinGroups[pinGroupName])
                else:             val[1] = int(val[1])

            if val[0] <= val[1]:
                item = list(range(val[0], val[1]+1, step))
            else:
                val[0], val[1] = val[1], val[0]
                item = list(range(val[0], val[1]+1, step))
                item.reverse()

        # from:step:to
        elif len(val) == 3:

            if val[0] == '': val[0] = first
            else:            val[0] = int(val[0])
            if val[1] == '': val[1] = step
            else:            val[1] = int(val[1])
            if val[2] == '':
                if pinGroupName == None: val[2] = val[0] + last
                else: val[2] = len(pinGroups[pinGroupName])
            else:            val[2] = int(val[2])

            if val[1] < 0:
                val[0], val[2] = val[2], val[0]

            if val[0] <= val[2]:  # ignore -sign
                item = list(range(val[0], val[2]+1, abs(val[1])))
            else:
                val[0], val[2] = val[2], val[0]
                item = list(range(val[0], val[2]+1, abs(val[1])))
                item.reverse()
        else: pass

        if pinGroupName == None:
            pinGroup = pinGroups['p']
        else:
            pinGroup = pinGroups[pinGroupName]

        if item != []:
            names = []
            for i in item:
                if i < len(pinGroup.names):
                    names.append(pinGroup.names[i])
            for name in names:
                pins.append(pinGroup.filter(names = name))
        else:
            pins.append(pinGroup)

    return  pins.filter(sites = sites, slots = slots, segs = segs)


parsePins = partial(parsePinList, first = 0, step = 1, last = 64)
################################################################################
def usage():
     dispatch(parse(shlex.split('help usage')))


################################################################################
#
def parse(sys_argv):
    params = Params()
    pinGroup = registry['groups']
    params.pins = registry['pins']

#    params.sites = params.pins.sites
#    params.slots = params.pins.slots
#    params.segs = params.pins.segs

    params.sites = pinGroup.sites
    params.slots = pinGroup.slots
    params.segs = pinGroup.segs

    shortopts = "vhieg"
    longopts = ["pins=", "sites=", "slots=", "segs=",
                "addr=", "num=", "offset=",
                "absolute","relative",
                "radix=", "abc=",
                "raw",
                "format=", 'fmt=', "hexadecimal", "binary", "decimal", "fixed", "general", "engineering", "scientific",  # formats
                "short","long",
                "clen=", "length=",
                "vstops=",
                "hstops=",
                "columns=",
                "help",
                "debug=",
                "opts=",
                "exec=",
                "all", "force",
                'range=','no=', 'st=', 'sp=', 'start=', 'stop='
                'info', 'dump', 'setup', 'results', 'samples', 'peek=', 'poke=', 'pattern=', 'levels=',
                'differential',
                'caphost=', 'capport=',
                'clear',
                'enable',
                'disable',
                'connect=','disconnect=',
                'cal',
                'profile',
                'load=', 'save=', 'print', 'sim', 'poke',
                'plot',
                'registers',
                'reset',
                'init',
                'comma',
                'regs',
                'mode=',
                'open=',
                'close=',
                'fft',
                'list',
                'src',
                'dig',
                'dds=',
                'rate=',
                'average',
                'utp=',
                'loop=',
                'gain=',
                'ftw=',
                'asf=',
                'pow=',
                'pow_deg=',
                ]

    args = []
    argv = []

    for arg in sys_argv:
        if arg[0] == '-' and not arg[1].isdigit(): argv.append(arg)
        else: args.append(arg)

    params.update('args', args)

    try:
        opts, args = getopt.getopt(argv, shortopts = shortopts, longopts = longopts)

    except getopt.GetoptError as err:
        print(str(err))  # will print something like "option -a not recognized"
        usage()
        sys.exit(2)


    params.update('options', list(dict(opts).keys()))

    ############################################################################
    # Parse sites, slots, and segs before pins
    for o, a in opts:
        if o in ("", "--sites"):     params.update({'sites': parseSites(a)})
        elif o in ("", "--slots"):   params.update({'slots': parseSlots(a)})
        elif o in ("", "--segs"):    params.update({'segs':  parseSegs(a)})
        else: pass

    ############################################################################
    # Parse and filer pins
    for o, a in opts:
        if o in ("", "--pins"):
            params.pins = parsePins(a, pinGroup, params.sites, params.slots, params.segs)
        else: pass

    ############################################################################
    # reload after startup
#    params.sites = params.pins.sites
#    params.slots = params.pins.slots
#    params.segs  = params.pins.segs

    if not '--pins' in params('options'):
        params.pins = params.pins.filter(sites = params.sites, slots = params.slots, segs = params.segs)
#    params.pins = params.pins.filter(sites = params.sites, slots = params.slots, segs = params.segs)

    start = None
    stop  = None
    ############################################################################
    # Parse other options
    for o, a in opts:
        if o in ("-h", "--help"):             params.update({'help': True })
        elif o in ("-v", ""):                 params.update('verbose', params('verbose') + 1)
        elif o in ("", "--addr"):
            try:     params.update({'addr': int(a)})
            except:  params.update({'addr': int(a, 16)})
        elif o in ("", "--num"):              params.update({'num': int(a)})
        elif o in ("", "--offset"):           params.update({'offset': int(a)})
        elif o in ("", "--decode"):           params.update({'decode': True})
        elif o in ("", "--radix"):            params.update({'radix': clamp(int(a), 2, 36)})
        elif o in ("", "--abc"):              params.update({'abc': a})
        elif o in ("", "--clen", "--length"): params.update({'clen': int(a)})
        elif o in ("", "--columns"):          params.update({'columns': int(a)})
        elif o in ("", "--vstops"):           params.update({'vstops': parseCols(a)})
        elif o in ("", "--hstops"):           params.update({'hstops': parseRows(a)})

        ########################################################################
        # test option
        elif o in ("", "--test"):             params.update({'test': a})
        ########################################################################
        # format options
        elif o in ("--fmt", "--format"):      params.update({'format': a})
        elif o in ("", "--raw"):
            params.update({'format': 'raw'})
            params.update({'doneness': 'raw'})
        elif o in ("", "--rare"):             params.update({'doneness': 'rare'})
        elif o in ("", "--medium"):          params.update({'doneness': 'medium'})
        elif o in ("", "--well-done"):        params.update({'doneness': 'well-done'})
        elif o in ("", "--hexadecimal"):
            params.update({'format': 'hexadecimal'})
            params.update({'radix': 16})
        elif o in ("", "--binary"):
            params.update({'format': 'binary'})
            params.update({'radix': 2})
        elif o in ("", "--decimal"):
            params.update({'format': 'decimal'})
            params.update({'radix': 10})
        elif o in ("", "--engineering"):      params.update({'format': 'engineering'})
        elif o in ("-g", "--general"):        params.update({'format': 'general'})
        elif o in ("-f", "--fixed"):          params.update({'format': 'fixed'})
        elif o in ("-e", "--scientific"):
            params.update({'format': 'scientific'})

        ########################################################################
        elif o in ("", "--no"):               params.update({'no': parseNo(a)})
        elif o in ("", "--range"):            params.update({'range': a})
        elif o in ("", "--rate"):             params.update({'rate': float(a)})
        elif o in ("", "--st"):               params.update({'st': int(a)})
        elif o in ("", "--sp"):               params.update({'sp': int(a)})
        elif o in ("", "--absolute"):         params.update({'addressing':"absolute"})
        elif o in ("", "--relative"):         params.update({'addressing':"relative"})
        elif o in ("", "--debug"):
            params.update({'debug': a})
            registry['debug'] = params['debug']
        elif o in ("", "--display"):     params.update({'display': a.split(',')})
        elif o in ("", "--force"):       params.update({'force': True})
        elif o in ("", "--all"):         params.update({'all': True})
        elif o in ("", "--average"):     params.update({'average': True})
        elif o in ("", "--opts"):        params.update({'opts': a})
        elif o in ("", "--capture"):     params.update({'capture': a} )
        elif o in ("", "--poke"):        params.update({'poke': a} )
        elif o in ("", "--peek"):        params.update({'peek': a} )
        elif o in ("", "--pattern"):     params.update({'pattern': a} )
        elif o in ("", "--levels"):      params.update({'levels': a} )
        elif o in ("", "--vih"):         params.update({'vih': float(a)} )
        elif o in ("", "--vil"):         params.update({'vil': float(a)} )
        elif o in ("", "--voh"):         params.update({'voh': float(a)} )
        elif o in ("", "--vol"):         params.update({'vol': float(a)} )
        elif o in ("", "--vbus"):        params.update({'vbus': float(a)} )
        elif o in ("", "--vhys"):        params.update({'vhys': float(a)} )
        elif o in ("", "--mode"):        params.update({'mode': a} )
        elif o in ("", "--connect"):     params.update({'connect': a} )
        elif o in ("", "--disconnect"):  params.update({'disconnect': a} )
        elif o in ("", "--open"):        params.update({'open': a} )
        elif o in ("", "--close"):       params.update({'close': a} )

        ########################################################################
        elif o in ("", "--load"):        params.update({'ifile': a})
        elif o in ("", "--save"):        params.update({'ofile': a})
        elif o in ("", "--fill"):        params.update({'fill': int(a)})
        elif o in ("", "--dds"):         params.update({'dds': float(a)})
        elif o in ("", "--utp"):         params.update({'utp': int(a)})
        elif o in ("", "--loop"):        params.update({'loop': int(a)})
        elif o in ("", "--gain"):        params.update({'gain': int(a)})
        elif o in ("", "--ftw"):         params.update({'ftw': float(a)})
        elif o in ("", "--asf"):         params.update({'asf': float(a)})
        elif o in ("", "--pow"):         params.update({'pow': float(a)})
        elif o in ("", "--pow_deg"):     params.update({'pow_deg': float(a)})
        else:  pass

    if params['st'] != None and params['addressing'] == None: params.update({'addressing':'absolute'})
    if params['sp'] != None and params['addressing'] == None: params.update({'addressing':'absolute'})

    if params['sp'] == None and params['st']==None:
        if params['no'] == None and  params['num'] != None: params.update({'no': list(range(params['num']))})
        if params['no'] != None and len(params['no']) == 1 and  params['num'] != None: params.update({'no': list(range(params['no'][0], params['no'][0] + params['num']))})

    if params['st'] != None  and  params['sp'] != None:
        params.update({'no': list(range(params['st'], params['sp']))})
    if params['st'] != None  and  params['sp'] == None:
        if params['num'] != None:  params.update({'no': list(range(params['st'], params['st'] + params['num']))})
        else:              params.update({'no': [params['st']]})
    if params['st'] == None and  params['sp'] != None:
        params.update({'no': list(range(0, params['sp']))})

    ############################################################################
    # echo command line
    if params['verbose'] >= 2:
        for line in sys_argv: print(line, end=' ')
        print(';  ', time.strftime("%c"))

    elif params['verbose'] >= 1:
        for line in sys_argv: print(line, end=' ')
        print()

    registry['params'] = params;

    return params

################################################################################
#
def dispatch(params):

    if params['verbose'] >= 3:
       params.dump()

    if  len(params.pins) == 0:
        print("Error: No pins selected. Either all pins are filtered out, or pins/groups are not valid. Use --debug=pins")
        exit()

    commands = registry['commands']

    if 'help' in params:
        fn, description = commands['help']
        fn(params)
        return

    if (len(params['args'])):
        arg = params['args'][0]
        if "#" not in arg:
            if arg in list(commands.keys()):
                if isinstance(commands[arg], tuple):
                    fn, description = commands[arg]
                else:
                    fn = commands[arg]
                start = time.time()
                result = fn(params)
                done = time.time()
                elapsed = done - start
                if '--profile' in params('options'):
                     print(("\nExecution time: %.3g sec" % elapsed))
                return result
            else:
                print("There is no such command : '%s'. Use --help." % arg)
                #usage()
                pass
    else:
        usage()
        pass

