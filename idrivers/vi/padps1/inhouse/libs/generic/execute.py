#!/usr/bin/python3

import os, sys, re
import shlex
from  libs.generic.params import Params
from  libs.generic.parser import parse,dispatch
from  libs.generic.registry import registry
from  libs.generic.pins  import PinGroup
from time import sleep


################################################################################
#
def execLine(line):
    params = parse(shlex.split(line))
    dispatch(params)

def execLines(lines):
    for line in lines:
        execLine(line)

def execFile(params):
    if len(params['args']) < 2:
        return
    
    name = params.args[1]
    targetdir = os.path.dirname(os.path.realpath(name))
    targetname = os.path.basename(os.path.realpath(name))
    currdir = os.getcwd()
    os.chdir(targetdir)
    #############################################
    pins(params)
    with open(targetname) as f:
        for line in f:
            params = parse(shlex.split(line))
            if dispatch(params) == 'return':
                break
    
    #############################################
    os.chdir(currdir)        
            
            
def pins(params):
    registry['pins'] = params.pins            

def pg(params):
    if len(params.args) > 1:
        name = params.args[1]
        registry['groups'].add(name, params.pins)
    else:
        print("this command requires a pin group name argument")

def exit(params):
    return 'return'
    
def myprint(params):
    print(' '.join(params.args[1:]))
        
def delay(params):
    if len(params.args) > 1:
        value = float(params.args[1])
        sleep(value)
    else:
        print("this command requires a pin group name argument")        
        

################################################################################
def __init__():
    
    registry['help']['commands']['delay'] = """
    delay  <value>   - Executes delay, given in seconds.
        Example
            delay 0.2
    """
    
    registry['help']['commands']['exec'] = """
    exec  <file>   - Executes play commands file
        Example
            exec mycommands.txt --pins=all --site=1
    """

    registry['help']['commands']['return'] = """
    return         - 'Returns from play commands file'
    """

    registry['help']['commands']['print'] = """
    print          - Displays string
        Example
            print The text   - Displays 'The text' 
    """
             
    registry['help']['commands']['pins'] = """
    pins          - Sets default pins. Overrides pin list, passed from 'exec' command. 
                    Effective until next 'pins' commands. 
        Example
            pins --pins=all --site=1 
    """         
    registry['help']['commands']['pg'] = """
    pg          - Defines a new pin group. For use in command file 
        Example
            pg group1 --pins=all --site=1   - all pins on site1
            pg group2 --pins=group1::2:     - subset of even pins of group1      
    """                  

    registry['commands']['delay'] = delay, 'Executes delay, given in seconds'
    registry['commands']['exec'] = execFile, 'Plays command file'
    registry['commands']['return'] = exit, 'Returns from command file. For use in command file'
    registry['commands']['ret'] = exit, 'Same as return'
    registry['commands']['print'] = myprint, 'Displays string. For use in command file'
    registry['commands']['pins'] = pins, 'Sets default pins. For use in command file'
    registry['commands']['pg'] = pg, 'Defines a new pin group. For use in command file'

__init__()
################################################################################
        


