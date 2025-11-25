#!/usr/bin/python
import sys
import pprint
import socket
import re
import thread
import os
import itertools
import time
from ctypes import *
from os.path import expanduser

try:
    import lxml.etree as etree
except ImportError:
    pass


def calc_dwords(bits):
    dwords = (bits) / 32
    if ((bits) % 32 > 0): dwords = dwords + 1
    return dwords 


class pilpxi_base:

    def __init__(self):
        self.handle = windll.LoadLibrary("pilpxi")
        self.bus = (c_uint32 * 40)()
        self.slot = (c_uint32 * 40)()
        
    def Version(self):
        ver = self.handle.PIL_Version()
        return ver

    def CountFreeCards(self):
        count = c_uint(0)
        err = self.handle.PIL_CountFreeCards(byref(count))
        return err, count.value

    def FindFreeCards(self, count):
        err = self.handle.PIL_FindFreeCards(count, byref(self.bus), byref(self.slot))
        return err, self.bus, self.slot


class pilpxi_card:
    
# Constructor
    
    def __init__(self, bus, slot):
        self.handle = windll.LoadLibrary("pilpxi")
        self.card = c_uint(0)
        self.string = create_string_buffer(100)
        self.data = (c_uint32 * 40)()
        self.handle.PIL_OpenSpecifiedCard(bus, slot, byref(self.card))

# Non-card specific functions
        
    def Version(self):
        ver = self.handle.PIL_Version()
        return ver

# Card specific functions

# Open/Close

    def OpenSpecifiedCard(self, bus, slot):
        err = self.handle.PIL_OpenSpecifiedCard(bus, slot, byref(self.card))
        return err
    
    def CloseSpecifiedCard(self):
        err = self.handle.PIL_CloseSpecifiedCard(self.card)
        return err    

# Card identity

    def CardId(self):
        err = self.handle.PIL_CardId(self.card, byref(self.string))
        return err, self.string.value

    def CardLoc(self):
        bus = c_uint(0)
        slot = c_uint(0)
        err = self.handle.PIL_CardLoc(self.card, byref(bus), byref(slot))
        return err, bus.value, slot.value
  
    def ClearCard(self):
        err = self.handle.PIL_ClearCard(self.card)
        return err
        
    def ClearSub(self, sub):
        err = self.handle.PIL_ClearSub(self.card, sub)
        return err
        
    def ClosureLimit(self, sub):
        limit = c_uint(0)
        err = self.handle.PIL_ClosureLimit(self.card, sub, byref(limit))
        return err, limit.value

    def Diagnostic(self):
        strng = create_string_buffer(100)
        err = self.handle.PIL_Diagnostic(self.card, byref(strng))
        return err, strng.value
    
    def EnumerateSubs(self):
        ins = c_uint(0)
        outs = c_uint(0)
        err = self.handle.PIL_EnumerateSubs(self.card, byref(ins), byref(outs))
        return err, ins.value, outs.value
    
    def ErrorMessage(self, code):
        err = self.handle.PIL_ErrorMessage(code, byref(self.string))
        return err, self.string.value
    
    def MaskBit(self, sub, bit, action):
        err = self.handle.PIL_MaskBit(self.card, sub, bit, action)
        return err
   
    def MaskCrosspoint(self, sub, row, column, action):
        err = self.handle.PIL_MaskCrosspoint(self.card, sub, row, column, action)
        return err
        
    def OpBit(self, sub, bit, action):
        err = self.handle.PIL_OpBit(self.card, sub, bit, action)
        return err
        
    def OpCrosspoint(self, sub, row, column, action):
        err = self.handle.PIL_OpCrosspoint(self.card, sub, row, column, action)
        return err
        
    def OpSwitch(self, sub, func, seg, sw, act):
        state = c_uint(0)
        err = self.handle.PIL_OpSwitch(self.card, sub, func, seg, sw, act, byref(state))
        return err, state.value
    
    def ReadBit(self, sub, bit):
        state = c_uint(0)
        err = self.handle.PIL_ReadBit(self.card, sub, bit, byref(state))
        return err, state.value
    
    def ReaCal(self, sub, bit):
        data = c_uint(0)
        err = self.handle.PIL_ReadCal(self.card, sub, bit, byref(data))
        return err, data.value

    def ReadSub(self, sub):
        # get size of subunit and create an array to hold the data
        e, t, rows, cols = self.SubInfo(self.card, sub, 0)
        dwords = calc_dwords(rows * cols)
        err = self.handle.PIL_ReadMask(self.card, sub, byref(self.data))
        return err, dwords, self.data
    
    def SetMode(self, mode):
        oldmode = self.handle.PIL_SetMode(mode)
        return oldmode
    
    def SettleTime(self, sub):
        time = c_uint(0)
        err = self.handle.PIL_SettleTime(self.card, sub, byref(time))
        return err, time.value
    
    def Status(self):
        status = self.handle.PIL_Status(self.card)
        return status
    
    def SubAttribute(self, sub, out_not_in, code):
        attr = c_uint(0)
        err = self.handle.PIL_SubAttribute(self.card, sub, out_not_in, code, byref(attr))
        return err, attr.value
    
    def SubInfo(self, sub, out_not_in):
        stype = c_uint(0)
        rows = c_uint(0)
        cols = c_uint(0)
        err = self.handle.PIL_SubInfo(self.card, sub, out_not_in, byref(stype), byref(rows), byref(cols))
        return err, stype.value, rows.value, cols.value
    
    def SubSize(self, sub, out_not_in):
        e, t, r, c = self.SubInfo(sub, out_not_in)
        bits = r * c
        dwords = calc_dwords(bits)
        return dwords, bits       
    
    def SubStatus(self, sub):
        status = c_uint(0)
        err = self.handle.PIL_SubStatus(self.card, sub, byref(status))
        return err, status.value
    
    def SubType(self, sub, out_not_in):
        err = self.handle.PIL_SubType(self.card, sub, out_not_in, byref(self.string))
        return err, self.string.value
    
    def ViewBit(self, sub, bit):
        state = c_uint(0)
        err = self.handle.PIL_ViewBit(self.card, sub, bit, byref(state))
        return err, state.value
        
    def ViewCrosspoint(self, sub, row, column):
        state = c_uint(0)
        err = self.handle.PIL_ViewCrosspoint(self.card, sub, row, column, byref(state))
        return err, state.value

    def ViewMask(self, sub):
        # get size of subunit and create an array to hold the data
        e, t, rows, cols = self.SubInfo(self.card, sub, 1)
        dwords = calc_dwords(rows * cols)
        err = self.handle.PIL_ViewMask(self.card, sub, byref(self.data))
        return err, dwords, self.data

    def ViewMaskBit(self, sub, bit):
        state = c_uint(0)
        err = self.handle.PIL_ViewMaskBit(self.card, sub, bit, byref(state))
        return err, state.value
    
    def ViewMaskCrosspoint(self, sub, row, column):
        state = c_uint(0)
        err = self.handle.PIL_ViewMaskCrosspoint(self.card, sub, row, column, byref(state))
        return err, state.value
    
    def ViewSub(self, sub):
        # get size of subunit and create an array to hold the data
        e, t, rows, cols = self.SubInfo(sub, 1)
        dwords = calc_dwords(rows * cols)
        err = self.handle.PIL_ViewSub(self.card, sub, byref(self.data))
        return err, dwords, self.data
    
    def WriteCal(self, sub, index, data):
        err = self.handle.PIL_WriteCal(self.card, sub, index, data)
        return err
    
    def WriteMask(self, sub, data):
        err = self.handle.PIL_WriteMask(self.card, sub, data)
        return err

    def WriteSub(self, sub, data):
        err = self.handle.PIL_WriteSub(self.card, sub, data)
        return err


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
class getopt:
    """Parser for command line options. Modified C style getopt."""
    autocorrect = True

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
    def getopt(args, shortopts, longopts=[]):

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
            def lev(s1, s2):
                if len(s1) < len(s2):
                    return lev(s2, s1)

                if len(s2) == 0:
                    return len(s1)
            
                previous_row = range(len(s2) + 1)
                for i, c1 in enumerate(s1):
                    current_row = [i + 1]
                    for j, c2 in enumerate(s2):
                        insertions = previous_row[j + 1] + 1  # j+1 instead of j since previous_row and current_row are one character longer
                        deletions = current_row[j] + 1  # than s2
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
                if r[1][0] - r[0][0] > 0.099 and r[0][0] < 0.9:
                    print ("%10s  guessed: '--%s'." % ("'%s'?:" % opt, r[0][1]))
                    return hasArg(r[0][1], longopts)
                else:
                    pass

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
#
def parse(sys_argv, usage=None, params=rdict()):
   
    shortopts = 'v'
    longopts = ['help', 'profile', 'host=', 'start', 'stop', 'info', 'route=', 'test', 'doc', 'ks']

    args = []
    argv = []

    for arg in sys_argv:
        if arg[0] == '-' and not arg[1].isdigit(): argv.append(arg)
        else: args.append(arg)

    params['args'] = args

    try:
        opts, args = getopt.getopt(argv, shortopts=shortopts, longopts=longopts)

    except getopt.GetoptError as err:
        print (str(err))  
        if usage: usage()
        sys.exit(1)

    params['options'] = dict(opts).keys()
    params['verbose'] = 0
#    params['host']
 
    ############################################################################
    # Parse other options
    for o, a in opts:
        if o in ("-v", ""):                 params['verbose'] = params['verbose'] + 1
        elif o in ("--host"):      
            match = re.search("(.*):(.*)", a)
            if match:       
                if match.group(1):
                    params['host'] = match.group(1)
                if match.group(2):     
                    params['port'] = int(match.group(2))
            else:
                params['host'] = a
#       
        elif o in ("", "--route"):        params['route'] = a
        elif o in ("", "--reset"):          params['reset'] = a
        else:  pass

    ############################################################################
    # echo command line
    if params['verbose'] >= 2:
        params.dump()

    elif params['verbose'] >= 1:
        for line in sys_argv: print(line),
        print("")
    
    return params
           


###############################################################################
# Pickering driver assigns card IDs in backward order in comparison to its position in PXIe box
# cardIdToSlot and slotToCardId methods provide conversion between Card IDs and PXIe slot numbers.
# Note: pickering multiplexer cannot be installed in slots which numbers are higher than 9.     
def cardIdToSlot(slotNo):
    return 17-slotNo
    
def slotToCardId(slotNo):
    return 17-slotNo
    

###############################################################################
#
class scpi(object):
     
    numBees = 0 
    start = False
    cards = {}
    
    ###############################################################################
    def isSimulation(self):
        try: 
            pilpxi_base()
            return False
        except NameError:
            return True   
    
    ###############################################################################
    def fnInit(self):
        base = pilpxi_base()
        err, numCards = base.CountFreeCards()
        err, bus, slot = base.FindFreeCards(numCards)
        for cardNo in xrange(numCards):
        
            card = pilpxi_card(bus[cardNo], slot[cardNo])
            err, cardID = card.CardId()
            
            if  '40-872-104' == cardID.split(',')[0]:
                self.cards.update({slot[cardNo]:card})
    
    ###############################################################################
    def fnInfo(self):
        reply = []
        reply.append("Number of clients: %d" % self.numBees)
        if self.cards:
            no = 0 
            for cardNo  in self.cards:
                no += 1
                card = self.cards[cardNo]
                err, cardID = card.CardId()
                if err: print ("error: " + card.ErrorMessage(err)[1])
                else:    
                    if  '40-872-104' == cardID.split(',')[0]:
                        connections = []
                        for unitNo, bitNo in itertools.product(xrange(4), xrange(4)):
                            err, value = card.ViewBit(unitNo + 1, bitNo + 1)
                            if err: print ("error: " + card.ErrorMessage(err)[1])
                            elif value:
                                connections.append((unitNo, bitNo))
                        
                        err, bus, slot = card.CardLoc()
                        reply.append("'Quad 4 to 1 RF Multiplexer 3GHz 50 Ohm MCX' cards found in the system:") 
                        reply.append("    %2s. Bus = %s, Slot = %s, Card ID = '%s', Status = '%s'" % (no , bus, cardIdToSlot(slot) , cardID, card.ErrorMessage(err)[1]))
                        if not err:
                            for unitNo, bitNo  in  connections:
                                reply.append("        C%s is routed to output channel %2s" % (unitNo + 1, bitNo + 1))
                    else:
                        reply.append("There are no 'quad-4-to-1-rf-mux-mcx-50-ohm' cards in the system")
        else:   
            reply.append("There are no 'quad-4-to-1-rf-mux-mcx-50-ohm' cards in the system")         

        return reply
    
    
    ###############################################################################
    def fnDiagnosticQuery(self, slotNo):
        reply = []
        
        if slotNo in self.cards:
            card = self.cards[slotNo]
            err, value = card.Diagnostic()
            if err: reply.append(card.ErrorMessage(err)[1])
            else: reply.append('%s' % value)
        else:
            reply.append("ERR")    
                
        if reply : reply = [', '.join(reply)]   
        return reply
    
    ###############################################################################
    def fnOpenQuery(self, request):
        reply = []
        for slotNo, muxNo, channelNo in request:
            if slotNo in self.cards:
                card = self.cards[slotNo]
                err, value = card.ViewBit(muxNo, channelNo)
                if err: reply.append(card.ErrorMessage(err)[1])
                else: reply.append('%s' % (value ^ 1))
            else:
                reply.append("ERR")    
                
        if reply : reply = [', '.join(reply)]   
        return reply
    
    ###############################################################################
    def fnCloseQuery(self, request):
        reply = []
        for slotNo, muxNo, channelNo in request:
            if slotNo in self.cards:
                card = self.cards[slotNo]
                err, value = card.ViewBit(muxNo, channelNo)
                if err: reply.append(card.ErrorMessage(err)[1])
                else: reply.append('%s' % value)
            else:
                reply.append("ERR")    
                
        if reply : reply = [', '.join(reply)]   
        return reply
    
    ###############################################################################
    def fnCloseRequest(self, request):
        reply = []
        for slotNo, muxNo, channelNo in request:
            
            if slotNo in self.cards:
                card = self.cards[slotNo]
                err = card.OpBit(muxNo, channelNo, 1)
                if err:
                    reply.append(card.ErrorMessage(err)[1]) 
                else:
                    reply.append("OK")
                    pass   
            else:
                reply.append("ERR")
                pass
            
        if reply : reply = [', '.join(reply)]   
        return reply    
    
    ###############################################################################
    def fnBackDoorRequest(self, params, request):

        reply = []

        match = re.search("--start", request)
        if match:
            self.start = True
            reply.append("Starting server...")
            thread.interrupt_main()
            return match, reply
    
        match = re.search("--stop", request)
        if match:
            self.start = False
            reply.append("Stopping server...")
            thread.interrupt_main()
            return match, reply
        
        match = re.search("--info", request)
        if match:
            reply = self.fnInfo()
            return match, reply
                
        channels = []
        slotNo = None
        
        match = re.search("--route=(.*)$", request)
        if match:
            args = match.group(1).split(',')
            
            for arg in args:
                match = re.search("(\d{1,2}:)?[cC](\d)=(\d)", arg)
                if match:
                    if match.group(1): 
                        slotNo = slotToCardId(int(match.group(1)[0:-1]))
                    if slotNo:
                        muxNo = int(match.group(2))
                        channelNo = int(match.group(3))
                        channels.append((slotNo, muxNo, channelNo))
                    else: 
                        return 0, []
                            
            reply = self.fnCloseRequest(channels)
            reply.append('')
            reply.extend(self.fnInfo())
            # reply = self.fnInfo()
            return match, reply
        
        return match, reply    
    
    ###############################################################################
    def fnScpiRequest(self, params, request):

        # request = request.upper()
        reply = [] 
        channels = []
        
        ###############################################################################################
        match = re.search("^\s*ROUTE?\s*:\s*CLOSE?\s*(\?)?\s*\(?@?([\d|\s\,]+)\)?\s*$", request, flags=re.IGNORECASE)
        if match:
            isQuery = match.group(1)
            args = match.group(2).split(',')
            try:
                for arg in args:
                    if len(arg) == 4:  match = re.search("^(\d{1})(\d{1})(\d{2})$", arg.strip())
                    elif len(arg) == 5:  match = re.search("^(\d{2})(\d{1})(\d{2})$", arg.strip())
                    else: return 0, []
                    channels.append(slotToCardId(int(match.group(1)), int(match.group(2)), int(match.group(3))))
                
                reply = self.fnCloseQuery(channels) if isQuery else self.fnCloseRequest(channels)    
                       
            except AttributeError:       
                return 0, []

            return match, reply 
                
        ###############################################################################################                
        match = re.search("^\s*ROUTE?\s*:\s*OPEN\s*\?\s*\(?@?([\d|\s\,]+)\)?\s*$", request, flags=re.IGNORECASE)
        if match:
            args = match.group(1).split(',')
            try:
                for arg in args:
                    if len(arg) == 4:  match = re.search("^(\d{1})(\d{1})(\d{2})$", arg.strip())
                    elif len(arg) == 5:  match = re.search("^(\d{2})(\d{1})(\d{2})$", arg.strip())
                    else: return 0, []
                    channels.append(slotToCardId(int(match.group(1)), int(match.group(2)), int(match.group(3))))
                    reply = self.fnOpenQuery(channels)   
            except AttributeError:       
                return 0, []
        
            return match, reply
        
        
        ###############################################################################################                
        match = re.search("^\s*SELFTEST\?\s*(\d+).*$", request, flags=re.IGNORECASE)
        if match:
            slot = slotToCardId(int(match.group(1)))
            reply = self.fnDiagnosticQuery(slot)   
            return match, reply
        
        match = re.search(".*INFO\?.*$", request, flags=re.IGNORECASE)
        if match:
            reply = ["X40872,PXI0::CHASSIS1::SLOT30::FUNC0::INSTR;"]
            reply = "";
            for card in self.cards:
                reply =  reply +  "X40872,PXI0::CHASSIS1::SLOT%d::FUNC0::INSTR;" % cardIdToSlot(card)
            reply = [reply +"\n"]   
            return match, reply
        
        return match, reply
    
    ###############################################################################
    def bee(self, params, client):

        self.numBees +=1
        f = client.makefile(mode='r+')
        request = f.readline().rstrip()
        t0 = time.time()
        while request != 'logout':
            match, reply = None, []
            if request != '':
                match, reply = self.fnScpiRequest(params, request)
                if not match:
                    match, reply = self.fnBackDoorRequest(params, request)
                if not match:
                    reply.append("'%s' is not a valid request." % request)
            try:
                t1 = time.time()

                for line in reply:
                    client.sendall(line + '\n')
                t2 = time.time()    
                if '--profile' in params['options']:
                    client.sendall("\nTimes: request process time:%g ms, reply send time: %g ms\n" % ((t1 - t0) * 1000, (t2 - t0) * 1000))
                request = f.readline()
                if request!='':
                    request = request.rstrip()
                else: 
                    break    
                t0 = time.time()
            except socket.error:
                break        
        client.close()  
        self.numBees -=1;  
    
    def server(self, params):
        try: 
            self.fnInit()
            for request in params['route']:
                self.fnScpiRequest(params, request)
        except NameError:
            pass                

        host = (params['host'], params['port'])
        #host = ("0.0.0.0", params['port'])
        
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        sock.bind(host)
        sock.listen(1)
    
        while 1:
            try:
                client, address = sock.accept()
                thread.start_new_thread(self.bee, (params, client))
            except KeyboardInterrupt:
#                sock.shutdown(1);
                sock.close()
                try:
                    if self.start: 
                        os.execl(sys.executable, sys.executable, *sys.argv)
                    sys.exit(0)
                except SystemExit:
                    os._exit(0)    
                  
    def client(self, params):
        args = params['args']
                
        if isinstance(args, list): args = [' '.join(args)]
        elif isinstance(args, str): args = [args]
          
        if args:
            server = (params['host'], params['port'])
            sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            f = sock.makefile(mode='r+', bufsize=20)
            sock.settimeout(4)
            sock.connect(server)
            sock.settimeout(0.2)
                        
            for arg in args:
                sock.sendall(arg + '\n')
                try: 
                    while 1:
                        print ('%s' % f.readline().rstrip())
                except socket.timeout:
                    sock.settimeout(10)
                    pass        

                if '--stop' in params['options'] or '--start' in params['options']: 
                    socket.socket(socket.AF_INET, socket.SOCK_STREAM).connect(server)
            
            sock.shutdown(1)       
            sock.close()
    
    def defaults(self):
        params = rdict()
        
        params['host'] = "0.0.0.0" # socket.gethostname() 
        params['port'] = 5026
        
        try:
            pathList = [os.path.realpath(os.getcwd()), os.path.realpath(expanduser("~")), os.path.realpath(os.path.dirname(sys.argv[0]))]    
            for fileName in [path + '/' + os.path.basename(sys.argv[0]).split('.')[0] + '.xml' for path in pathList]:
                if os.path.isfile(fileName):
                    with open(fileName) as f:
                        text = f.read()
                        root = etree.fromstring(text)
        
                        node = root.find('server/host')
                        if node != None  and node.text:
                            host = node.text.strip()
                            if host: params['host'] = host  
                        
                        node = root.find('server/port')
                        if node != None and node.text:
                            port = node.text.strip()
                            if port: params['port'] = int(port)
                        
                        node = root.find('route')
                        if node != None and node.text:
                                params['route'] = []
                                lines = node.text.strip().replace('\n', ';').split(';')
                                for line in lines:
                                    params['route'].append(line.strip())
        except NameError:
            pass
                                    
        return params;    
    
    def run(self):
        params = parse(sys.argv[1:], usage=scpi.usage, params=self.defaults())
        
        if '--help' in params['options']:
            self.usage()
        elif '--stop' in params['options']: 
            params['args'] = '--stop'
            self.client(params)
        elif '--start' in params['options']:
            try:
                params['args'] = '--start'
                self.client(params)
            except socket.error:
                self.server(params)
        elif '--info' in params['options']:
                params['args'] = '--info'
                self.client(params)
        elif '--route' in params['options']:
                params['args'] = '--route=' + params['route']
                self.client(params)
        elif '--doc' in params['options']: 
            if os.name == 'nt':  
                os.system('explorer "https://www.pickeringtest.com/en-us/product/quad-4-to-1-rf-mux-mcx-50-ohm"')
            else:
                os.system('firefox https://www.pickeringtest.com/en-us/product/quad-4-to-1-rf-mux-mcx-50-ohm > /dev/null 2>&1 &')    
            # os.system('firefox https://www.keysight.com/upload/cmc_upload/All/34980-90001_Ed3.pdf > /dev/null 2>&1 &')
        elif not  params['args']:
            self.usage()                
        else:
            self.client(params)
            
    ################################################################################
    @staticmethod
    def usage():
        name = os.path.basename(sys.argv[0])
        print ("""  
        %s - SCPI server/client for  PXI Quad 4 to 1 RF Multiplexer 3GHz 50 Ohm MCX 40-872-104
            see https://www.pickeringtest.com/en-us/product/quad-4-to-1-rf-mux-mcx-50-ohm
            The SCPI syntax and channel addressing is compatible with Keysight quad 4 to 1 multiplexers:
                ROUTe:CLOSe  (@7104) , where 7 is slot, 1 is mux and 04 is channel. 
    
        Requirements and installation:
            Windows:
                1. Direct IO and VISA (32 & 64-Bit) 
                    http://downloads.pickeringtest.info/downloads/drivers/PXI_Drivers/
                2. Python 2.7
                    https://www.python.org/downloads/release/python-2715/
            Linux:
                1. Python 2.7
                
            The %s Python script does not require  installation. 
            It can be renamed and can run from any folder.

        Usage:
            
          as a SCPI server (Windows):
              pythonw %s --start                         # starts listening service on default interface,  default port (5025)
              pythonw %s --host=:5026 --start            # starts listening service on default interface,  port 5025
              pythonw %s --host=10.10.10.1      --start  # starts listening service on 10.1.1.1 interface, port 5026
              pythonw %s --host=10.10.10.1:5026 --start  # starts listening service on 10.1.1.1 interface, port 5026
              pythonw %s --host=0.0.0.0:5026    --start  # starts listening service on all interfaces, port 5026
             
             Note: Only single instance of server can run properly. 
                   Do not attempt starting another server on another interface or port before stoping currenly running server.
               
           as a SCPI client (Windows/Linux):
              # This would connect the first channel of each of the 4 muxes to the 1 output chanel slot 9
               %s --host=name[:port] 'ROUTe:CLOSe   (@8101, 8201, 8301, 8401)' #8101 - Slot 8, Mux 1, Channel 1
              
              # This would query state of selected channels in slot 9  
               %s --host=name[:port] 'ROUTe:CLOSe ? (@8101, 8201, 8301, 9401)'     
               %s --host=name[:port] 'ROUTe:OPEN ?  (@8101, 8201, 8301, 9401)'   
         
           Extra client options (Windows/Linux):

               %s --start                                # remotely restarts listening service on default interface, default port (5025)
               %s --host=:5026 --start                   # remotely restarts listening service on default interface, port 5025
               %s --host=10.10.10.1      --start         # remotely restarts listening service on 10.1.1.1 interface, port 5026
               %s --host=10.10.10.1:5026 --start         # remotely restarts listening service on 10.1.1.1 interface, port 5026
               %s --host=0.0.0.0:5026    --start         # remotely restarts listening service on all interfaces, port 5026
               
               %s --stop                                 # remotely stops listening service on default interface, default port (5025)
               %s --host=10.10.10.1      --stop          # remotely stops listening service on 10.1.1.1 interface, port 5025
               %s --host=10.10.10.1:5026 --stop          # remotely stops listening service on 10.1.1.1 interface, port 5026
               %s --host=0.0.0.0:5026    --stop          # remotely stops listening service on all interfaces, port 5026 
             
               %s --host=10.10.10.1 --route=9:C1=1,C2=2  # remotely connects mux 1 to output channels 1 and mux 2 to output channel 2 on card 9 
               %s --help                                 # displays help
               %s --doc                                  # opens in browser "https://www.pickeringtest.com/en-us/product/quad-4-to-1-rf-mux-mcx-50-ohm"

        Note: If '.py' extension is not associated with Python interpreter (depends on Windows settings) 
              use 'python %s ..' instead of '%s ...'.    
          """ % (tuple([name] * 24)))
        
        name = os.path.basename(sys.argv[0]).split('.')[0] + '.xml'
        print ("""
        Configuration file support (requires python lxml module 'pip --install lxml'):

            On start, server searches for an optional %s configuration file in current, home, and then script folders. 
            If the server finds the %s file it uses defaults from it. These defaults can be overridden in command line. 
            For example, usage of option --host=localhost:6011 will override host and port specified in the file. 
             
            Example of %s  file:
                <?xml version="1.0" encoding="UTF-8" ?>
                <defaults>
                  <server>    
                      <host></host>           <!-- IP or host name, 0.0.0.0 for all interfaces, empty for default -->
                      <port>5026</port>       <!-- empty for default (5026) -->
                      <verbose>0</verbose>    <!-- verbose level -->
                  </server>
                  <route>
                      ROUTE:CLOSE (@8104,8204,8301,8401) <!-- server will execute this request line(s) on startup -->
                  </route>
                </defaults>
             """ % (tuple([name] * 3)))


if __name__ == "__main__":
    scpi().run()
