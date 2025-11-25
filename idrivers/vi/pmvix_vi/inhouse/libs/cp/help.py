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
             --pin(s)  =  List of pins       - filters or generates pins
             --site(s) =  List of sites      - filters or generates pins for specific sites using list of pins
             --slot(s) =  List of slots      - filters or generates pins for specific slots using list of pins
             --seg(s)  =  List of segments   - filters or generates pins for specific segs  using list of pins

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
                To specify physical channels use following syntax:
                    --pins=first:step:last[,first:step:last]*   - similar to the list of sites. The fields first,step,last can be omitted.
                    Fields first, step, and last should be integers (0-64)  and denote channel numbers

                    Examples:
                        --pins=0:10 --slot=6 --seg=1

                    Note: To support ease of use, following internal pin group resources created (subject to change)
                          e.g., a1   = AWG_1_AP, a2 = AWG_2_AP, ..., a8 = AWG_8_AP         ## 1st resource of AWG channel group
                                d1   = DIG_1_AP, d2 = DIG_2_AP, ..., d8 = DIG_8_AP         ## 1st resource of DIG channel group
                                a    = a1, a2, ..., a8                                     ## 1st resuorce of all AWG channel group
                                d    = d1, d2, ..., d8                                     ## 1st resuorce of all DIG channel group
                                p    = a1+a2+d1+d2++...+a7+a8+d7+d8                        ## 1st resoruce of all AWG+DIG channel group
                                ac1a = AWG_1_AP+AWG_1_AN, ac1b = AWG_1_BP+AWG_1_BN, ..., a8a = AWG_8_AP+AWG_8_AN, a8b = AWG_8_BP+AWG_8_BN
                                ac1p = AWG_1_AP+AWG_1_BP, ac1n = AWG_1_AN+AWG_1_BN, ..., a8p = AWG_8_AP+AWG_8_BP, a8n = AWG_8_AN+AWG_8_BN
                                ac1  = AWG_1_AP+AN+BP+AN, ac2 = AWG2_AP+AN+BP+BN, ... ac8 = AWG_8_AP+AN+BP+BN
                                dc1  = DIG_1_AP+AN+BP+AN, ac2 = DIG2_AP+AN+BP+BN, ... ac8 = DIG_8_AP+AN+BP+BN
                                c1   = ac1+dc1, c2 = ac2+dc2, ..., c8 = ac8+dc8
                                awg  = ac1+ac2+...+ac8
                                dig  = dc1+dc2+...+dc8
                    Examples:
                        --pins=a1,a2,d1,d2     --slot=6    ## To operate on AWG_1_AP, AWG_2_AP, DIG_1_AP, DIG_2_AP in Slot 6
                        --pins=ac1,ac2,dc1,dc2 --slot=6    ## To operate on AWG_1_AP+AN+BP+BN, AWG_2_AP+AN+BP+BN, DIG_1_AP+AN+BP+BN, DIG_2_AP+AN+BP+BN in Slot 6
                        --pins=c1              --slot=6    ## To operate on AWG_1_AP+AN+BP+BN, DIG_1_AP+AN+BP+BN in Slot 6
                        --pins=awg             --slot=6    ## To operate on AWG_[1..8]_AP+AN+BP+BN in Slot 6

                To fiter specified in adapter board pins :
                    --pins=pingroup:first:step:last[,pingroup:first:step:last]*

                    The field pingroup must be valid user pin or pingroup.
                    The fields first,step,last can be omitted.

                    Examples:
                     --pins=MyPins         - PinGroup "MyPins"
                     --pins=P0,P1,P2       - Pins/PinGroups P0,P1,P2
                     --pins=AllPins:0:2:10 - Even pins 0,2,4,6,8 in the list of pins of PinGroup "AllPins"
                     --pins=AllPins::2:    - All even in the list of pins of PinGroup "AllPins"
                     --pins=AllPins:1:2:   - All odd  in the list of pins of PinGroup "AllPins"

        Note: parser throws exeption if sites, slots, segments, or pins are invalid.
    """
    registry['commands']['help'] = help, "Displays help"

__init__()

#

