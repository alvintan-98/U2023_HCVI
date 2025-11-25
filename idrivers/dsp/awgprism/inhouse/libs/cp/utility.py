#!/usr/bin/python3
import os, sys, re

from ..generic.registry import registry, Registry
from  .tbus import TesterBus

## ---------------------------------------------------------------------------

################################################################################
# class provides access to support utility functions
################################################################################
#
class UtilityControl:

    ############################################################################
    @staticmethod
    def enableTrace(params):
        TesterBus.tbus.setB("TracingEnable", 1)
        pass

    ############################################################################
    @staticmethod
    def disableTrace(params):
        TesterBus.tbus.setB("TracingEnable", 0)
        pass

    ############################################################################
    @staticmethod
    def dispatch(params):
        """
    utility enable_trace              - Enable  register trace
    utility disable_trace             - Disable register trace

Examples:
    prism utility enable_trace          // To enable  tester bus register dump trace 
    prism utility disable_trace         // To disable tester bus register dump trace

    Note: For regsiter tracer log, define the following variables before starting the session.
        setenv SIM_TRACE_FILE   /u/nrangwal/work/PRISM/data/SimplePRISM/Program/SimTrace/TraceFileName
        setenv SIM_TRACE_ENABLE \"0,Process=utlrt\"
"""
        if   "enable_trace"  in params['args']: UtilityControl.enableTrace(params)
        elif "disable_trace" in params['args']: UtilityControl.disableTrace(params)
        else: print(UtilityControl.dispatch.__doc__)
        pass

################################################################################
#
registry['commands']['utility'] = UtilityControl.dispatch, "Utility commands"
registry['help']['commands']['utility'] = UtilityControl.dispatch.__doc__
