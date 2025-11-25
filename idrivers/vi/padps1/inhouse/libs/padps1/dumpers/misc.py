#!/usr/bin/python3
import shlex
import math
from time import sleep

from   functools import partial

from libs.generic import parser
from libs.generic.decorators import  memoized
from libs.generic.utils import ltoa
from libs.generic.pins import Pin, Pins
from libs.generic.params import Params
from libs.generic.registry import registry


from libs.padps1.common.tbus import *
# from libs.padps1.common.mem  import mem32
from libs.padps1.common.registers import *
from libs.padps1.common.regfile import regfile

def bis(data = 0, mask = 0):
    return  data | mask

#-------------------------------------------------------------------------------
def bic(data = 0, mask = 0):
    return data & (~mask)

#-------------------------------------------------------------------------------
def bit(data = 0, mask = 0xFFFFFFFF):
    return data & mask

################################################################################
def  cfn(vforce):
    i1  =  float(vforce) / 1190.0
    actualVforce =  806.0 * i1 + vforce
    i1 += actualVforce / 806.0;
    i2 = actualVforce / 571;
    iexpect  = i1 + i2;
    return iexpect;


################################################################################
#
# Voltage 16V 1 Vmeas=(40.8*CODE/65536-20.4)
# Voltage  8V 2 Vmeas=(20.4*CODE/65536-10.2)
# Voltage  4V 4 Vmeas=(10.2*CODE/65536-5.1)


# FV 16V Vout = CODE * 32.64 / 65536 - 16.32
# FV  8V Vout = CODE * 16.32 / 65536 - 8.16
# FV  4V Vout = CODE * 8.16 / 65536 - 4.08


def VoltageToDac(voltage):
    if math.fabs(voltage) < 4.08:     rangeId, dacValue = 0, int((voltage + 4.08) * 65536 / 8.16) & 0xFFFF
    elif math.fabs(voltage) < 8.16:   rangeId, dacValue = 1, int((voltage + 8.16) * 65536 / 16.32) & 0xFFFF
    else:                              rangeId, dacValue = 3, int((voltage + 16.32) * 65536 / 32.64) & 0xFFFF

    return rangeId, dacValue

################################################################################
#
def DacToVoltage(rangeId, dacValue):
    dacValue = (dacValue - 0x8000) + 0x8000

    if rangeId == 0:     voltage = float(dacValue * 8.16 / 65536 - 4.08)
    elif rangeId == 1:   voltage = float(dacValue * 16.32 / 65536 - 8.16)
    elif rangeId == 3:   voltage = float(dacValue * 32.64 / 65536 - 16.32)
    else: voltage = 0

    return voltage


################################################################################
#
def ForceV(slot, channel, voltage):
    rangeId, dacValue = VoltageToDac(voltage)

    reg = regfile(slot)
    val = bic(reg.peek(CSR + channel), 0xC);
    val = bis(val, rangeNo << 2)
    reg.poke(CSR + channel, rangeId)
    reg.poke(FORCEDAC + channel, dacValue)

    return rangeId, dacValue

################################################################################
#
def GetForceV(slot, channel):

    reg = regfile(slot)
    rangeId = bit(reg.peek(CSR + channel), 0xC) >> 2;
    value = bit(reg.peek(FORCEDAC + channel), 0xFFFF);

    return DacToVoltage(rangeId, value)


def VoltageConverterTest(voltage):
    rangeId, dacValue = VoltageToDac(voltage)
    voltage1 = DacToVoltage(rangeId, dacValue)
    print("%8g %8g %8x %8x" % (voltage, voltage1, rangeId, dacValue))



################################################################################
#
# Current   1   A 4 Imeas=0.1136*(20.4*CODE/65536-10.2)
# Current  50  mA 2 Imeas=0.005*(20.4*CODE/65536-10.2)
# Current   5  mA 2 Imeas=0.0005*(20.4*CODE/65536-10.2)
# Current 500  uA 2 Imeas=0.00005*(20.4*CODE/65536-10.2)
# Current  50  uA 2 Imeas=0.000005*(20.4*CODE/65536-10.2)
# Current   5  uA 2 Imeas=0.0000005*(20.4*CODE/65536-10.2)

# FI 1A       Iout = CODE * 2.272 / 65536 - 1.136
# FI 50mA     Iout = CODE * 0.102 / 65536 - 0.051
# FI 5mA      Iout = CODE * 0.0102 / 65536 - 0.0051
# FI 500uA    Iout = CODE * 0.00102 / 65536 - 0.00051
# FI 50uA     Iout = CODE * 0.000102 / 65536 - 0.000051
# FI 5uA      Iout = CODE * 0.0000102 / 65536 - 0.0000051


def CurrentToDac(current):

    if math.fabs(current) < 0.0000051:   rangeId, dacValue = 0, int((current + 0.0000051) * 65536 / 0.0000102) & 0xFFFF
    elif math.fabs(current) < 0.000051:    rangeId, dacValue = 1, int((current + 0.000051) * 65536 / 0.000102) & 0xFFFF
    elif math.fabs(current) < 0.00051:     rangeId, dacValue = 2, int((current + 0.00051) * 65536 / 0.00102) & 0xFFFF
    elif math.fabs(current) < 0.0051:      rangeId, dacValue = 3, int((current + 0.0051) * 65536 / 0.0102) & 0xFFFF
    elif math.fabs(current) < 0.051:       rangeId, dacValue = 4, int((current + 0.051) * 65536 / 0.102) & 0xFFFF
    else:                                   rangeId, dacValue = 5, int((current + 1.136) * 65536 / 2.272) & 0xFFFF
    
 #   if math.fabs(current)   <  0.0000026:   rangeId, dacValue = 5, int((current + 0.0000026) * 65536 / 0.0000052) & 0xFFFF

    return rangeId, dacValue

################################################################################
#
def DacToCurrent(rangeId, dacValue):
    dacValue = (dacValue - 0x8000) + 0x8000

    if rangeId == 0:     current = float(dacValue * 0.0000102 / 65536 - 0.0000051)
    elif rangeId == 1:   current = float(dacValue * 0.000102 / 65536 - 0.000051)
    elif rangeId == 2:   current = float(dacValue * 0.00102 / 65536 - 0.00051)
    elif rangeId == 3:   current = float(dacValue * 0.0102 / 65536 - 0.0051)
    elif rangeId == 4:   current = float(dacValue * 0.102 / 65536 - 0.051)
#    elif rangeId == 5:   current = float(dacValue * 0.0000026 / 65536 - 0.0000052)
    elif rangeId == 5:   current = float(dacValue * 2.272 / 65536 - 1.136)
    else: current = 0

    return current


################################################################################
#
def ForceI(slot, channel, current):
    rangeId, dacValue = CurrentToDac(voltage)

    reg = regfile(slot)
    val = bic(reg.peek(CSR + channel), 0x70)
    val = bis(val, rangeNo << 4)
    reg.poke(CSR + channel, rangeId)
    reg.poke(FORCEDAC + channel, dacValue)

    return rangeId, dacValue

################################################################################
#
def GetForceI(slot, channel):

    reg = regfile(slot)
    rangeId = bit(reg.peek(CSR + channel) , 0x70) >> 4
    value = bit(reg.peek(FORCEDAC + channel), 0xFFFF)
    return DacToCurrent(rangeId, value)


def CurrentConverterTest(current):
    rangeId, dacValue = CurrentToDac(current)
    current1 = DacToCurrent(rangeId, dacValue)
    print("%8g %8g %8x %8x" % (current, current1, rangeId, dacValue))


################################################################################
# Clamps

################################################################################
# page  12

def VoltageClampToDac(voltage):
    voltage = math.fabs(voltage)
    if (voltage >= 17.9): dacValue = 0x3FF
    else: dacValue = int(voltage / 17.9 * 1024) & 0x3FF
    dacValue<<=2
    return  dacValue

#-------------------------------------------------------------------------------
#
def DacToVoltageClamp(dacValue):
    dacValue>>=2
    dacValue = (dacValue - 0x8000) + 0x8000
    voltage = float(dacValue * 17.9 / 1024)
    return voltage

#-------------------------------------------------------------------------------
def VoltageClampConverterTest(voltage):
    dacValue = VoltageClampToDac(voltage)
    voltage1 = DacToVoltageClamp(dacValue)
    print("%8g %8g %8x" % (voltage, voltage1, dacValue))


################################################################################
#
def CurrentClampToDac(current):
    current = math.fabs(current)
    if (current >= 1.146): dacValue = 0x3FF
    else: dacValue = int(current / 1.146 * 1024) & 0x3FF
    dacValue<<=2
    return  dacValue

#-------------------------------------------------------------------------------
#
def DacToCurrentClamp(dacValue):
    dacValue>>=2
    dacValue = (dacValue - 0x8000) + 0x8000
    current = float(dacValue * 1.146 / 1024)
    return current

#-------------------------------------------------------------------------------
#
def CurrentClampConverterTest(current):
    dacValue = CurrentClampToDac(current)
    current1 = DacToCurrentClamp(dacValue)
    print("%8g %8g %8x" % (current, current1, dacValue))


################################################################################
#
################################################################################
#
class CLAMPDAC:

    @staticmethod
    def description():
        return ['%8s%5s%12s%12s%12s' % ('REG_SEL', 'DATA', 'CHANNEL','VOLTAGE', 'CURRENT'), '%8s%5s%12s%12s%12s' % ('-------', '----', '-----------', '-----------', '-----------')]

    @staticmethod
    def decode(CLAMPDAC_1_4):

        REG_SEL = (CLAMPDAC_1_4 & 0xf000) >> 12
        DATA = (CLAMPDAC_1_4 & 0xfff) >> 0
        channel = REG_SEL 
        voltage = DacToVoltageClamp(DATA)
        if REG_SEL & 1 == 0:
            voltage = -voltage
        current = DacToCurrentClamp(DATA)
        
        if REG_SEL & 1 == 0:
            current = -current    

        return ['%8s%5s%12s%12g%12g' % (ltoa(REG_SEL)[-1:], ltoa(DATA)[-3:], "%d (%s)"%(channel/2, ["MIN","MAX"][channel %2]), voltage,current)]

registry['decoders']['custom']['CLAMPDAC'] = CLAMPDAC.description, CLAMPDAC.decode

################################################################################
# Relays

################################################################################
#
def ForceRelayOn(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(FO_RELAY)
    regValue = bis(regValue, 1 << channel)
    reg.poke(FO_RELAY, regValue)

def ForceRelayOff(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(FO_RELAY)
    regValue = bic(regValue, 1 << channel)
    reg.poke(FO_RELAY, regValue)

################################################################################
#
def ForceRelayState(slot, channel):
    reg = regfile(slot)
    return ["off", "on"][bit(reg.peek(FO_RELAY) >> channel, 1)]

################################################################################
#
def SenceRelayOn(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(SE_RELAY)
    regValue = bis(regValue, 1 << channel)
    reg.poke(SE_RELAY, regValue)

def SenceRelayOff(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(SE_RELAY)
    regValue = bic(regValue, 1 << channel)
    reg.poke(SE_RELAY, regValue)

################################################################################
#
def SenceRelayState(slot, channel):
    reg = regfile(slot)
    return ["off", "on"] [bit(reg.peek(SE_RELAY) >> channel, 1)]

################################################################################
#
def AnalogBusRelayOn(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(AB_RELAY)
    regValue = bis(regValue, 1 << (channel / 2))
    reg.poke(AB_RELAY, regValue)

################################################################################
#
def AnalogBusRelayOn(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(AB_RELAY)
    regValue = bic(regValue, 1 << (channel / 2))
    reg.poke(AB_RELAY, regValue)


################################################################################
#
def AnalogBusRelayState(slot, channel):
    reg = regfile(slot)
    return ["off", "on"] [bit(reg.peek(AB_RELAY) >> (channel / 2), 1)]

################################################################################
#
def DiffModeRelayOn(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(DIFF_RELAY)
    regValue = bis(regValue, 1 << channel)
    reg.poke(DIFF_RELAY, regValue)

def DiffModeRelayOff(slot, channel):
    reg = regfile(slot)

    regValue = reg.peek(DIFF_RELAY)
    regValue = bic(regValue, 1 << channel)
    reg.poke(DIFF_RELAY, regValue)

################################################################################
#
def DiffModeRelayState(slot, channel):
    reg = regfile(slot)
    return ["off", "on"] [bit(reg.peek(DIFF_RELAY) >> channel, 1)]

################################################################################
#
def SetRailsV(slot, channel, voltage):
    reg = regfile(slot)
    regValue = reg.peek(P20V_POS_RAIL_EN)
    if voltage <= 12:
        regValue = bic(regValue, 1 << channel)
    else:
        regValue = bis(regValue, 1 << channel)

    reg.poke(P20V_POS_RAIL_EN, regValue)

#-------------------------------------------------------------------------------
#
def GetRailsV(slot, channel):
    return [12, 20][ bit(regfile(slot).peek(P20V_POS_RAIL_EN) >> channel, 1)]

#-------------------------------------------------------------------------------
#
def SetRailsVAPI(params):
    voltage = float(params['args'][1])
    for pin in params.pins:
        SetRailsV(pin.slot, pin.channel, voltage)

################################################################################
#
def GateOn(slot, channel):
    reg = regfile(slot)
    regValue = reg.peek(GATEON)
    regValue = bis(regValue, 1 << channel)
    regfile(slot).poke(GATEON, regValue)

#-------------------------------------------------------------------------------
#
def GateOff(slot, channel):
    reg = regfile(slot)
    regValue = reg.peek(GATEOFF)
    regValue = bic(regValue, 1 << channel)
    regfile(slot).poke(GATEOFF, regValue)

#-------------------------------------------------------------------------------
#
def GateDelay():
    return 12e-3

#-------------------------------------------------------------------------------
#
def Gate(pins, state):
    for pin in pins:
        if state == 'on':  GateOn(pin.slot, pin.channel)
        elif state == 'off': GateOff(pin.slot, pin.channel)
        else:
            print("Error: '%s' ?" % state)
            return

#-------------------------------------------------------------------------------
#
def GateAPI(params):
    Gate(params.pins, params['args'][1].lower())

#-------------------------------------------------------------------------------
#
def GateState(slot, channel):
    return ["off", "on"] [(regfile(slot).peek(GATEON) >> channel) & 1]

################################################################################
#
def InfoAPI(params):

    pins = params.pins
    radix = params.radix
    columnLen = 12
    tabLen = -16


    print()

    print("%*s" % (tabLen, ' '), end=' ')
    for pin in pins:
        print("%*s" % (columnLen, pin.name), end=' ')
    print()
    print("%*s" % (tabLen, ' '), end=' ')
    for pin in pins:
        print("%*s" % (columnLen, pin.resourceName), end=' ')
    print()

    print("%*s" % (tabLen, ' '), end=' ')
    for pin in pins:
        print("%*s" % (columnLen, '-' * abs(columnLen)), end=' ')
    print()

    if 1:
        print("%*s" % (tabLen, 'Force Relay'), end=' ')
        for pin in pins:
            val = ForceRelayState(pin.slot, pin.channel)
            print("%*s" % (columnLen, val), end=' ')
        print()

    if 1:
        print("%*s" % (tabLen, 'Sence Relay'), end=' ')
        for pin in pins:
            val = SenceRelayState(pin.slot, pin.channel)
            print("%*s" % (columnLen, val), end=' ')
        print()

    if 1:
        print("%*s" % (tabLen, 'Analog Bus Relay'), end=' ')
        for pin in pins:
            val = AnalogBusRelayState(pin.slot, pin.channel)
            print("%*s" % (columnLen, val), end=' ')
        print()

    if 1:
        print("%*s" % (tabLen, 'Rail'), end=' ')
        for pin in pins:
            val = "%dV" % GetRailsV(pin.slot, pin.channel)
            print("%*s" % (columnLen, val), end=' ')
        print()

    if 1:
        print("%*s" % (tabLen, 'Gate'), end=' ')
        for pin in pins:
            val = GateState(pin.slot, pin.channel)
            print("%*s" % (columnLen, val), end=' ')
        print()

    if 1:
        print("%*s" % (tabLen, 'ForceV'), end=' ')
        for pin in pins:
            val = "%10g" % GetForceV(pin.slot, pin.channel)
            print("%*s" % (columnLen, val), end=' ')
        print()
    
    if 1:
        print("%*s" % (tabLen, 'ForceI'), end=' ')
        for pin in pins:
            val = "%10g" % GetForceI(pin.slot, pin.channel)
            print("%*s" % (columnLen, val), end=' ')
        print()




################################################################################
#
def force(params):

    pins = params.pins
    radix = params.radix

    if '--info' in params['options'] or '-i' in params['options']:
        tab = " "*4

        nameLen = -(pins.nameLen[0] + 2)
        resLen = -(max (9, pins.nameLen[1] + 1))

        print(("%s%*s%*s %*s" % (tab, nameLen, "Pin", resLen, "Resource", -9, "Voltage")))
        print(("%s%*s%*s %*s" % (tab, nameLen, "-"*(abs(nameLen) - 1), resLen, "-"*(abs(resLen) - 1), -9, "----------")))

        for pin in pins:
            value = GetForceV(pin.slot, pin.channel)
            print(("%s%*s%*s %-9.4g" % (tab, nameLen, pin.name, resLen , pin.resourceName, value)))
    else:
        voltage = float(params['args'][1].split('=')[1])
        for pin in pins:
            ForceV(pin.slot, pin.channel, voltage)


################################################################################
#
def __init__():
    if 1:
        registry['commands']['gate'] = GateAPI, 'Controls Gate.'
        registry['help']['commands']['gate'] = """
            Syntax:
                gate on/off
        """
#        registry['commands']['railsv'] = SetRailsVAPI, 'Sets Rails volatage.'


        registry['commands']['info'] = InfoAPI, 'Displays Info.'
        registry['help']['commands']['info'] = """
            Syntax:
                info
        """
        registry['commands']['force'] = force, 'Forces, displays voltage/current.'
        registry['help']['commands']['fv'] = """
            Options:
                --format = default, raw
                -v
                -c
                --raw      same is --format=raw
                --radix  = 2..16. Displays raw data using specified radix.
                           The options is ignored if format isn't raw.
                --abc    = "XY" - displays X for  zeros, Y for ones
    
                --display   = channels.     Displays board channels in signal header.
                --display   = pins.         Displays pins in signal header.
                --display   = resources.     Displays pins in signal header.
     """

__init__()
