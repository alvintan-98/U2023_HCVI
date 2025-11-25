#!/usr/bin/python3
import os, sys, re

from ..generic.registry import registry, Registry
from  .tbus import TesterBus
from .peek import peek
from .poke import poke
from .regfile import regfile, getRegisterBus

class WdspUTILITY:
    @staticmethod
    def utility(params):
        '''Provides miscellaneous configuration utilities for the WDSP dumper.\nRun with the -v option, i.e. utility help -v, to see additional info about the the available utility commands'''
        WdspUTILITY.help()

    _HIDDEN_COMMANDS_ = ['help', 'utility', 'dispatch']
    @staticmethod
    def _listCommands(verbosity):
        if verbosity is None:
            return
        for func in WdspUTILITY.__dict__:
            if func[0] in ('-', '_'):
                continue
            if func not in WdspUTILITY._HIDDEN_COMMANDS_:
                print (("%s" % (func)), end=' ')
                if verbosity == 1:
                    print ((": %s" % (WdspUTILITY.__dict__[func].__func__.__doc__.split('\n')[0])), end=' ')
                elif verbosity > 1:
                    print ((": %s" % (WdspUTILITY.__dict__[func].__func__.__doc__.replace('\n\n', '\n'))), end=' ')
                print ()
        return


    @staticmethod
    def help(params = None):
        if params is None:
            verbose = None
        else:
            verbose = params['verbose']
        print ("%s" %(WdspUTILITY.utility.__doc__))
        WdspUTILITY._listCommands(verbose)
        return True

    @staticmethod
    def bustrace(params):
        '''bustrace [--enable|--disable] enables or disables bustrace\n
           Note cmiService had to be started after a sim trace file name was specified for any logging to be output'''
        print ("in bustrace")
        enable = params['enable']
        if enable in (True, False):
            reg = TesterBus.Register()
            pin = params['pins'][0]
            segBus = getRegisterBus(pin.slot, pin.seg)
            reg.setRegisterBus(segBus)
        if enable is True:
            reg._cap.setB("CAP.TesterBus.TracingEnable", 1)
            print ("enabled trace logging")
            return True
        elif enable is False:
            reg._cap.setB("CAP.TesterBus.TracingEnable", 0)
            print ("disabled trace logging")
            return True
        else:
            print ("error: either --enable or --disable must be specified")
            return False

    @staticmethod
    def tracebits(params):
        '''tracebits -bits=#\n\
           sets  the bits for the levels of trace log to be output to the logfile\n
           see http://ca-wiki.ltx.com/twiki/bin/view/Software/SimTrace for more info\n'''
        bits = int(params['bits'], 0)
        reg = TesterBus.Register()
        pin = params['pins'][0]
        segBus = getRegisterBus(pin.slot, pin.seg)
        reg.setRegisterBus(segBus)
        reg._cap.setI("CAP.TesterBus.TracingEnable", bits)
        return

    @staticmethod
    def tracefile(params):
        '''tracefile -filename=logfile\n\
           sets filename for trace log to logfile\n\
           Note cmiService had to be started after a sim trace file name was specified for any logging to be output'''
        fileToUse = params['filename']
        reg = TesterBus.Register()
        pin = params['pins'][0]
        segBus = getRegisterBus(pin.slot, pin.seg)
        reg.setRegisterBus(segBus)

        reg._cap.setS("Debug.Trace.File", fileToUse)
        pass

    @staticmethod
    def env(params):
        '''see environment information\n\
           run with -v to see all environment variables'''
        if params['verbose'] > 0:
            print ("***all environment variables:***")
            print ("environ type is %s" % (type(os.environ)))
            for k, v in os.environ.iteritems():
                print ("%s %s" % (k, v))
            print ()
            print ("***end environment variables***")

        reg = TesterBus.Register()
        pin = params['pins'][0]
        segBus = getRegisterBus(pin.slot, pin.seg)
        reg.setRegisterBus(segBus)

        filename = reg._cap.getS("Debug.Trace.File")
        loggingEnabled = reg._cap.getB("CAP.TesterBus.TracingEnable")
        envFileName = os.environ.get('SIM_TRACE_FILE')
        envTraceEnable = os.environ.get('SIM_TRACE_ENABLE')
        print (("CAP area filename is:"), end=' ')
        if filename is not None:
            print (("\"%s\"" % (filename)), end=' ')
            if len(filename) == 0:
                print (("(not set)"), end=' ')
            print ()
        else:
            print ("**not set**")
        print (("CAP area current logging status is:"), end=' ')

        if loggingEnabled is True:
            print ("enabled")
        else:
            print ("disabled")
        print (("SIM_TRACE_FILE env variable is:"), end=' ')
        if envFileName is not None:
            print ("\"%s\"" % (envFileName))
        else:
            print ("**not set**")
        print (("SIM_TRACE_ENABLE env variable is:"), end=' ')
        if envTraceEnable == 1:
            print ("enabled")
        elif envTraceEnable == 0:
            print ("disabled")
        elif envTraceEnable is None:
            print ("**not set**")
        else:
            print ("**not known**")

        pass

    @staticmethod
    def dispatch(params):
        params['args'].remove("utility")
        for funcName in params['args']:
            if funcName[0] == '_':
                break
            elif funcName in WdspUTILITY.__dict__:
                params['args'].remove(funcName)
                WdspUTILITY.__dict__[funcName].__func__(params)
                return
        WdspUTILITY.help()

registry['commands']['utility'] = WdspUTILITY.dispatch, "various wdsp utilities"
registry['help']['commands']['utility'] = WdspUTILITY.utility.__doc__
