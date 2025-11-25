#!/usr/bin/python3
from   libs.generic import help
from   libs.generic.params import Params
from   libs.generic.decorators import delegate
from   libs.generic.registry import registry
from   libs.generic.utils import ltoa
from   libs.generic import find

################################################################################
#
def decode(params):
    if len(params['args']) < 3:
        return

    radix = params['radix']
    format = params['format']

    decoders = []
    regName = params['args'][1]
    value = int(params['args'][2],radix)
    
    if regName not in list(registry['decoders']['custom'].keys()):
        regName, regNum, regSize = find.resources(regName)
        if not (regName and regNum and regSize): 
                return
        numRegs = 8 // regSize
        if '--info' in params['options'] or '-i' in params['options']:
            help.help([regName.upper()])    
    
        if numRegs == 1:
            print("Register '%s' 0x%04X" % (regName, regNum))
        else:
           print("Register '%s' 0x%04X - 0x%04X (%d)" % (regName, regNum, regNum + numRegs, numRegs))    
        print()
        
    
    if format == 'default':
        if regName in list(registry['decoders']['custom'].keys()):
            decoders = registry['decoders']['custom']
        elif regName in list(registry['decoders']['generic'].keys()):
            decoders = registry['decoders']['generic']
        else:
            format = 'raw'

    rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
    rawLen = len(rawStr) + 1 
    lines = ["", ""]

    if format == 'default':
       header, decoder = decoders[regName]
       lines = header()
       print(("%*s%s" % (rawLen, "RAW", lines[0])))
       print(("%*s%s" % (rawLen, rawStr, lines[1])))


    if format == 'default':
       lines = decoder(value)
    print(("%*s%s" % (rawLen, ltoa(value, radix = radix), lines[0])))

################################################################################
def __init__():
    registry['help']['commands']['decode'] = """
    decode [options] <REGISTER> <VALUE> [help]
        Prints decoded <VALUE> for defined in <REGISTER> bit fields. Optionally, prints help for the register.
        Options
             --format =  raw, default
                         default falls back to raw if decoder is not available
             --raw       same as --format =  raw
             --radix  =  2..16. SpecifiePrints register raw value in specified radix. Default is 16.
    """
    registry['commands']['decode'] = decode, 'Displays decoded register value'

__init__()

################################################################################
#
