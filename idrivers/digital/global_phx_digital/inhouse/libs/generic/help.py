#!/usr/bin/python3

from libs.generic.params import Params
from libs.generic.decorators import delegate
from libs.generic.registry import registry

################################################################################
#
def help(params, root = registry['help']):
    
    if type(params) is type(None):
        keys = sorted(root.keys())
        print("Use help 'section'. Available sections:")
        for key in keys:
            print("    %s" % key)    

    elif type(params) is list:
        
        for key in [params[0]]:
            item = root.find(key)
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

################################################################################
#
def __init__():
    registry['help']['commands']['help'] = """
        Commands
            help [topic1]  - Displays help on topic
        Options
            -h,--help same as command help
    """

    registry['help']['usage'] = """
        Syntax:
            [options] command [arguments]
        
        For list of options type help options
        For list of options specific for a 'command' options type  help 'command'
        For list of options specific for a 'dumper'  options type  help 'dumper'
        
        For list of commands type help commands
        For list of dumpers  type help dump
    """

    registry['help']['options'] = """
        There are common and command specific options.
        For specific for 'command' options type 'help command'.

        Options that common for all commands

             -h,--help         - Displays help

             -v,-vv,-vvv,-vvvv - Verbose.

                 Number of v's specifies verbose level
                 verbose level 1 - prints back command line
                 verbose level 2 - prints back command line and date/time
                 verbose level 3 - prints structure of parsed command line.
                 verbose level 4 - prints pins that passed to the command

             --pin(s)  =  list of pins
             --site(s) =  list of sites      - filters specific sites from list of pins
             --slot(s) =  list of slots      - filters specific slots from list of pins
             --seg(s)  =  list of segments   - filters specific segments from list of pins
             
            if list of pins/slots/segments is not specified, it will be automatically created
               on basis of all pins of active adapter board, sorted alphabetically.

            The syntax for lists of sites, slots and segments is similar:

                 --sites=first:step:last[,first:step:last]*
                 --slots=first:step:last[,first:step:last]*
                 --segs=first:step:last[,first:step:last]*

                 The fields first,step,last can be omitted.
                     
                     Omitted 'first' means from the beginning
                     Omitted 'step'  means 1
                     Omitted 'last'  means to the end. 

                     Examples:
                     --segs=:            all segments - default
                     --segs=1            segment 1
                     --sites=1,3,7       sites 1,3,7
                     --sites=3:6         sites 3,4,5,6
                     --sites=5:          sites 5,6,7 ... to the last site
                     --sites=:3          sites 1,2,3
                     --sites=1:3:14      sites 1, 4, 7, 10, 13
                     --sites=1:14,28     sites 1..14 and 28
                     --sites=1:-1:4      sites 4,3,2,1


            The syntax for list of pins:

                To specify physical channels:

                    --pins=first:step:last[,first:step:last]*   - similar to list of sites
                    Similarly, the fields first,step,last can be omitted.

                To specify user defined pins:

                    --pins=pingroup:first:step:last[,pingroup:first:step:last]*

                    Similarly, the fields first,step,last can be omitted.

                    Examples:
                     --pins=MyPins         - PinGroup "MyPins"
                     --pins=P0,P1,P2       - Pins/PinGroups P0,P1,P2
                     --pins=AllPins:0:2:10 - Even pins 0,2,4,6,8 in the list of pins of PinGroup "AllPins"
                     --pins=AllPins::2:    - All even in the list of pins of PinGroup "AllPins"
                     --pins=AllPins:1:2:   - All odd  in the list of pins of PinGroup "AllPins"

        Note: parser does not check validity of sites, slots, segments, and pins.
    """
    registry['commands']['help'] = help, "Displays help"

__init__()

#

