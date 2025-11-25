#!/usr/bin/python3
import os,sys

################################################################################
from   libs.generic.params import Params
from   libs.generic.decorators import delegate
from   libs.generic.registry import registry
from   libs.generic.help import help as Help

################################################################################
#
def dump(params):
    if len(params['args']) >= 2:
        name = params['args'][1]

        fn = None
        if name in list(registry['dumpers'].keys()):
            if len(registry['dumpers'][name]) == 1:    fn = registry['dumpers'][name]
            elif len(registry['dumpers'][name]) == 2:  fn, decription = registry['dumpers'][name]

        if callable(fn):
            fn(params)
        else:
           print("There is no such object '%s'." % name)
    else:
        help(opts='short')

def help(params=[''], opts='long'):
    if len(params)>1:
        keys = params[1:]
    else:
        keys = sorted(registry['dumpers'])
    
    for key in keys:
        item = registry['dumpers'][key]
        
        description = ''    
        if type(item) is tuple:
            dumper, description = item
            objHelp = registry['help']['dumpers'].find(key)
            print("%4s%s" % ("","dump [options] %-24s - %s" % ( ( key + ' [argument(s)]') , description)))
            if 'long' == opts:
                if (objHelp):
                     text  = objHelp.split('\n')
                     numLimes = len(text)
                     text1 = [""] * numLimes
                     tabs = [0]*numLimes
                     tabs1 = [0,12,16,27,31,35]
                     tab   = 0
                     prev  = 0 
                     
                     for line in range(numLimes):
                         text1[line] = text[line].lstrip()
                         if len(text1[line]): 
                             offset = len(text[line]) - len(text1[line])
                             if offset > prev:
                                 prev = offset
                                 tab = tab + 1;
                             if offset < prev:
                                 prev = offset
                                 tab = tab - 1;
                         tabs[line] = tab;    
                     for line in range(numLimes):
                        print(("%*s%s" %( tabs1[tabs[line]],'', text[line].lstrip())))
    
    if len(params) < 2:
        print("""
    Also:
        help dump 
        help dump 'object'
         """)
        
#        Help.help(dumper, root = registry['help']['dumpers'])    
            
#        print "            %-12s - %s" % (key, description)
    
################################################################################
def __init__():
    #registry['help']['commands']['dump'] = help
    registry['commands']['dump'] = dump, "Executes 'dumper'"

__init__()
        
################################################################################
#
