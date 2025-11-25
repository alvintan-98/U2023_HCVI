#!/usr/bin/python3
import os

from  ..generic.utils import nohup
from ..generic.decorators import delegate
from ..generic.registry import registry

from .params import Params

################################################################################
#
def help(params, root = registry['help']):
    
    if type(params) is type(None):
#        keys = sorted(root.keys())
#        print "Use help 'section'. Available sections:"
#        for key in keys:
#            print "    %s" % key
            
        print(registry['help']['usage'])    
        
        print("List of commands:")
        print()
        for key in sorted(registry['commands'].keys()):
            item = registry['commands'][key]
            if isinstance(item, tuple):
                command, comment = registry['commands'][key]
                print("    %-12s - %s" % (key,comment))
        print()    
        print("For help on specific  'command'  type  'help 'command''")
        print("For list of commands type help 'commands'")   
                 

    elif type(params) is list:
        
        for key in [params[0]]:
            item = root.find(key)
            if not item: item = root.find(key.upper())
            if not item: item = root.find(key.lower())
            
            if isinstance(item, dict):
                help(None, root = item)
            elif type(item) is str:
                print(item)
            elif callable(item):
                item(params)
            else:
                print("No help for '%s' available" % key)

    elif type(params) is Params:
        if 'commands' in params.args:
            print("Use help 'command'. Available commands:")
            print()
            for key in sorted(registry['commands'].keys()):
                item = registry['commands'][key]
                comment = ''
                if isinstance(item, tuple):
                    command, comment = registry['commands'][key]
                print("    %-12s - %s" % (key,comment))
                    
            return    
        if params['help']:
            if (len(params.args)) > 0: help(params.args)
            else:                      help(None)
        elif (len(params.args)) > 1:   help(params.args[1:])
        else:                      help(None)


def readme(params):
    os.system("less README.txt")

################################################################################
#
def __init__():

    registry['commands']['readme'] = readme, "Displays README.txt"
    
    registry['help']['usage'] = """
        Usage:
            [[--]help] command [options] [--pin[s]=<arg>] [--site[s]=<arg>] [--seg[s]=<arg>] [--slot[s]=<arg>] [arguments]
        
        For list of options specific for a 'command' options type  help 'command'
        For list of commands type help commands
        
        Options, common for all commands
        
             -h,--help, help   - Displays help
             -v,-vv,-vvv,-vvv - Verbose.
        
                 Number of v's specifies verbose level
                 verbose level 1 - prints back command line
                 verbose level 2 - prints back command line and date/time
                 verbose level 3 - for script debugging purposes prints structure of parsed command line.
    """
    registry['commands']['help'] = help, "Displays help"

__init__()

#

