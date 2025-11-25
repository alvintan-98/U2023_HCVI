#!/usr/bin/python3
################################################################################
#
import os, sys, re
from  ..generic.utils import rdict

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/python")
 
    import CAP
    from InstrGeneric import TesterBus
except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/python")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        from InstrGeneric import TesterBus
    except ImportError:
        print("Can't import InstrGeneric,TesterBus. Program exits.", end=' ')
        sys.exit()

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import DPIN96
    from DPIN96 import *

except:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import DPIN96
        from DPIN96 import *

    except ImportError:
        print("Can't import DPIN96. Program exits.", end=' ')
        sys.exit()

IC = DMD.DPIN96_IC
VMS = DMD.DPIN96_VMC
OMNI=  DMD.DPIN96_OMNI

IC_32MEG = DMD.DPIN96_IC_32MEG
VMC_32MEG = DMD.DPIN96_VMC_32MEG


from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################
#
def importPins(pinGroups, instruments):
    slots = []
    pins = Pins()
    userPins = Pins()
    physPins = Pins();
    cpiPins= Pins();
    

    physPinPrefix = 'p'
    physPinGroup = 'p'

    for instrument in instruments:
        try:
            #print instrument,TesterBus.Resource(instrument).listSlots()
            for slotName in TesterBus.Resource(instrument).listSlots():
                slot = int(slotName[4:])
                slots.append(slot)
                for seg in range(1):
                    for chan in range(0,96):
                        pin = Pin((physPinPrefix + "%s" % (chan), "Slot%s.DP_%s" % (slot, chan )), 1, slot, seg, chan)
                        physPins.append(pin)
                        pins.append(pin)
                            
                pin = Pin(("$%s" % slot, "Slot%s.Seg0" % slot), 1, slot, 0, 0)            
                cpiPins.append(pin)
                cpiPins.dump()  
                pins.append(pin)          

        except:
            pass
        
    if len(slots):
        #---------------------------------------------------------------------------
        resourceSetup = TesterBus.tbus.getS("DisplayResourceSetup")
        resourceSetup = resourceSetup.split("\n")

        for line in resourceSetup:
#            print line
#             Slot15.DP_30     == Group(Slot15.DP_30) == Rsrc[1022] P30.site2
            match = re.search("Slot(\d+)\.DP_(\w+) .* (\w+)\.site(\d+)", line)

            if match:
                slot = int(match.group(1))
                if slot in slots:
                    chan = int(match.group(2))
                    name = match.group(3)
                    site = int(match.group(4))
                    
                    seg = 1
    # QQQ
                    name = (name, "Slot%s.DP_%s" % (match.group(1), match.group(2)))
                    pin = Pin(name, site, slot, seg, chan)
                    userPins.append(pin)
                    pins.append(pin)
                
    userPins.sort()

    pinGroups.pins = pins
    pinGroups.add(pins)
    pinGroups.add("p", physPins);
    pinGroups.add("$", cpiPins);
    

    if len(userPins): pinGroups.add(".", userPins);
    else: pinGroups.add(".", physPins);

    pinGroups.slots = pins.slots
    pinGroups.sites = pins.sites
    pinGroups.segs = pins.segs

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
