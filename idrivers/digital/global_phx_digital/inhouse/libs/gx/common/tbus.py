#!/usr/bin/python3
################################################################################
#
import os,sys,re

sys.path.append(os.getenv("LATEST_BUILD") + "/python")
sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")

try:
    from InstrGeneric import TesterBus
    import PHX_GX1
    from PHX_GX1 import *
    STG = PHX_GX1.SEG1.STG
    PE  = PHX_GX1.SEG1.PE
    SPEAR = PHX_GX1.SEG1.PE
    SEG1 = PHX_GX1.SEG1
except ImportError:
    print("Can't import InstrGeneric,TesterBus, PHX_GX1. Program exits.", end=' ')
    sys.exit()


from libs.generic.pins import Pin,Pins,PinGroup
from libs.generic.registry import registry

################################################################################
#
def importPins(pinGroups, instruments):
    slots = []
    for instument in instruments:
        try:
            for slot in TesterBus.Resource(instument).listSlots():
                slots.append(int(slot[4:]))
        except:
            pass        
    slots.sort()
    if len(slots) == 0:
        print("There are no GX instruments in this system")
        sys.exit(1)

    #---------------------------------------------------------------------------

    resourceSetup = TesterBus.tbus.getS("DisplayResourceSetup")
    resourceSetup = resourceSetup.split("\n")

    pins = Pins()

    for line in resourceSetup:
        match = re.search("Slot(\d+)\.DP_(\d+).* (\w+)\.site(\d+)", line)
        if match:
            slot = int(match.group(1))
            if slot in slots:
#                print (line)
                name = match.group(3)
                site = int(match.group(4))
                seg = int(match.group(2)) // 64 + 1
                chan = int(match.group(2)) % 64
# QQQ
                name = (name, "Slot%s.DP_%s" % (match.group(1), match.group(2)))
                pins.append(Pin(name, site, slot, seg, chan))


    pins.sort()
    pinGroups.pins = pins
    pinGroups.add(pins)
    pinGroups.add("all", pins);
    pinGroups.add(".", pins);
   
    pinGroups.site = 1
    pinGroups.slot = pins.slots[0]
    pinGroups.seg = pins.segs[0]
    pinGroups.chan = 0


################################################################################
#
def importGroups(pinGroups, name):
    upgid = TesterBus.CAP.CapArea("UTL.Pgid")
    upgid.setS("Name", name)
    if 'pins' in registry['debug']:
        print("PinGroup '%s' : Valid = %s, Type = %s, Pgid = %s, " % (name, upgid.getB("Valid"), upgid.getS("Type"), upgid.getI("Pgid")), end=' ')
        print("Elements = %s" % upgid.getSarray("Elements", 0, 0))

    pins = upgid.getSarray("Elements", 0, 0)
    pinGroups.add(name, pinGroups[pins])

registry['importPins'] = importPins
registry['importGroups'] = importGroups
