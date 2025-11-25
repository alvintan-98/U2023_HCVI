#!/usr/bin/python3

from   ..generic.decorators import delegate
from   ..generic.registry import registry
from   ..generic.utils import ltoa

from   .params import Params
from . import  help
from . import  find

################################################################################
#
def decode(params):
    if len(params['args']) < 3:
        return

    radix = params['radix']
    format = params['format']

    decoders = []
    regName = params['args'][1]
    value = int(params['args'][2],16)

    regName = regName.upper()
    
    if '--info' in params['options'] or '-i' in params['options']:
        help.help([regName])    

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
       header, decoder = decoders.find(regName)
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
             --radix  =  2..16. Prints register raw value in specified radix. Default is 16.
Examples:
    pmvi decode FPGA_STATUS 0x22            - To decode what does 0x22   mean for FPGA_STATUS         register value
    pmvi decode AD5560_ALARM_STATUS 0xcff0  - To decode what does 0xcff0 mean for AD5560_ALARM_STATUS register value    """
    registry['commands']['decode'] = decode, 'Displays decoded register value'

__init__()

################################################################################
#
