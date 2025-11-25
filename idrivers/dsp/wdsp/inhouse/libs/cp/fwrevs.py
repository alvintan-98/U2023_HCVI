#!/usr/bin/python3
import os, sys, re

from ..generic import *
from ..generic.registry import registry
from ..generic.utils import ltoa,int32_t
from  .params import Params
from  .regfile import regfile
from  .pins import Pin, Pins, PinGroup
from  .tbus import *
#from  .dumpers  import *

from . import find
## ---------------------------------------------------------------------------

################################################################################
# class provides display of FPGA Firmware Revs from each unique FPGA's FPGA_REV register.
# The python generated files decoders.py and reghelp.py do not have correct
# information for duplicate register names (same name on different FPGA's)
# when the registers have different addresses and/or layouts. The last of each
# duplicated register processed by the generators wins.
################################################################################
#
class FirmwareRevs:

    ############################################################################
    @staticmethod
    def dump(params):

# cpinRev = reg.read SEG0.CPIN.FPGA_REV
# display the raw and decoded values of cpinRev (custom_decoder)

# sailRev = reg.read SEG1.SAIL.FPGA_REV
# display the raw and decoded values of sailRev (custom_decoder)

# kayakRev = reg.read SPIBUS.KAYAK.FPGA_REV_Kayak
# display the raw and decoded values of kayakRev (generic decoder)

        defaults = Params()
        defaults.update('num', 1)
        defaults.update('format', 'hexadecimal')
        defaults.update('radix', 16)
        defaults.update(params)
        num = defaults('num')

        decoders = None
        header = None

        for regName in ['FPGA_REV_Kayak', 'FPGA_REV', 'CPIN_FPGA_REV']:
            print ()

            #default
            step = 16
            resources=[]

            if not regName[0].isdigit():
                resources, step, text = find.resources(regName)
                #print ("Register '%s'.  Resources : %s" % (regName, text))
                #print ()
            else:
                regName = int(regName, 16)
                resources, text = (list(range(16)), "?")
                #print ("Register '0x%04x'.  Resources : %s" % (regName, text))
                #print ()

            defaults = Params()
            defaults.update(params)

            sites = defaults['sites']
            slots = defaults['slots']
            segs = defaults['segs']
            pins = defaults['pins']
            radix = defaults['radix']
            format = defaults['format']

            if regName in list(registry['decoders']['custom'].keys()):
                decoders = registry['decoders']['custom']
            elif regName in list(registry['decoders']['generic'].keys()):
                decoders = registry['decoders']['generic']
            else:
                format = 'raw'
                pass

            rawStr = ltoa(0, radix = radix, abc = "--------------------------------")
            rawLen = len(rawStr)
            lines = ["", ""]

            if format != 'raw':
                description, decode = decoders.find(regName)
                lines = description()
                pass

            #print ("%s%s" % ("lines[0] = ", lines[0]))    # MAJOR MINOR REV
            #print ("%s%s" % ("lines[1] = ", lines[1]))    # ----- ----- ---

            slots = []
            channels = []
            uniqPins = Pins()
            for pin in pins:
                if resources:
                    #print ("%s Slot %s Seg %s Chan %s %s" % (pin.name, pin.slot, pin.seg, pin.channel, "has resources"))
                    if pin.channel >= min(resources) and pin.channel < max(resources)+step:
                        if 'all' in params or 'force' in params:
                            uniqPins.append(pin)
                        else:
                            channel = (pin.slot, pin.seg, pin.channel / step)
                            if channel not in channels:
                                channels.append(channel)
                                uniqPins.append(pin)
                else:
                    #print ("%s Slot %s Seg %s Chan %s %s" % (pin.name, pin.slot, pin.seg, pin.channel, "has no resources"))
                    if pin.channel: channel = (pin.slot, pin.seg, pin.channel / step)
                    else:           channel = (pin.slot, pin.seg, pin.channel)
                    if pin.slot not in slots and channel not in channels:
                        slots.append(pin.slot)
                        channels.append(channel)
                        uniqPins.append(pin)
                        #print ("Slot %s appended" % (pin.slot))

            pins = uniqPins

            tab = " "*4
            fpgaName = "?????"
            if regName == "FPGA_REV_Kayak":  fpgaName = "Kayak"
            elif regName == "FPGA_REV": fpgaName = "SAIL"
            elif regName == "CPIN_FPGA_REV": fpgaName = "CPIn"
            nameLen = -max(len(fpgaName)+1, 6)

            if header == None :
                print ("%s%*s%5s %-*s%s" % (tab, nameLen, "FPGA", "Slot", rawLen, "RAW%s" % radix, lines[0]))
                print ("%s%*s%5s %-*s%s" % (tab, nameLen, "-"*(abs(nameLen) -1), "----", rawLen, rawStr, lines[1]))
                header = True

            for pin in pins:
                reg = regfile(pin)
                for offset in range(num):
                    value = 0
                    try:
                        value = reg.peek(regName)
                        if format != 'raw':
                            lines = decode(value)
                        text = ltoa(value, radix = radix)
                    except:
                        text = '     N/A'

                    print (("%s%*s%5s %-*s%s" % (tab, nameLen, fpgaName, pin.slot, rawLen, text, lines[0])), end=' ')

                    if int32_t(value) & 0xFFFFFFFF == 0xDEADBAD1:
                        print ("   warning DEADBAD1")
                    else:
                        print ()

            pass

    ############################################################################
    @staticmethod
    def dispatch(params):
        """
    fwrevs  - Displays each FPGA's FPGA_REV info

    Examples:
        fwrevs --slot=13      // Display firmware revs for each FPGA in slot 13

"""
        if len(params['args']) < 2: FirmwareRevs.dump(params)
        else: print ("%s" %(FirmwareRevs.dispatch.__doc__))
        pass


################################################################################
#
registry['commands']['fwrevs'] = FirmwareRevs.dispatch, "Display each FPGA's revision info"
registry['help']['commands']['fwrevs'] = FirmwareRevs.dispatch.__doc__
