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
    import HBDIG
   
except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import  HBDIG

    except ImportError:
        print("Can't import DIGHB. Program exits.", end=' ')
        sys.exit()

CPIN=HBDIG.SEG0.CPIN
SEG =HBDIG.SEG1.HBDIG
CPLD =HBDIG.CPLD.HBDCPLD

from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

pinDefs=[
    
#  group name(s) name   resource  seg ch   bus
   (['', 'p',],  "p1" , "DIG_1",   1,  0 , None), 
   (['', 'p',],  "p2" , "DIG_2",   1,  1 , None),
   (['', 'p',],  "p3" , "DIG_3",   2,  0 , None),
   (['', 'p',],  "p4" , "DIG_4",   2,  1 , None),

   #special pin $ for CPIN and pins for segment global access
#   group name(s)            name   resource   seg      ch     bus
   (['$',       'seg0'],    "s0",   "Seg0",    0,     None, "Seg0"),  # qqq not sure it works correctly - check peek fpga_rev -pins=$ on tester
   (['s','seg', 'seg1'],    "s1",   "Seg1",    1,     None, "Seg1"),
   (['s','seg', 'seg2'],    "s2",   "Seg2",    2,     None, "Seg2"),
   (['c'              ],    "cpld", "CPLD",    None,  None, "CPLD"),
    ]


def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins()
    
    physicalPins ={}
    for groupNames, pinName, resourceName, segNo, chanNo, bus in pinDefs:   
        for groupName in groupNames:
            physicalPins[groupName] = Pins() 
    
    #---------------------------------------------------------------------------
    siteNo = 1
   
    for instrument in instruments:
        #print instrument, TesterBus.Resource(instrument).listSlots()
        try:
            for slotName in TesterBus.Resource(instrument).listSlots():
                slotNo = int(slotName[4:])    
                slots.append(slotNo)
   
                for groupNames, pinName, resourceName, segNo, chanNo, bus in pinDefs:
                    pin = Pin((pinName.lower(), "Slot%s.%s" % (slotNo, resourceName)), siteNo, slotNo, segNo, chanNo, bus)
                    for groupName in groupNames:
                      physicalPins[groupName].append(pin)
                    allPins.append(pin)
                siteNo = siteNo + 1
        except:
            pass
    
    pinGroups.pins = allPins
    pinGroups.add(allPins)
  
    for groupName in physicalPins:
        physicalPins[groupName].sort()
        pinGroups.add(groupName, physicalPins[groupName]);
 
    pinGroups.add(".", pinGroups['p']);

    pinGroups.slots = allPins.slots
    pinGroups.sites = allPins.sites
    pinGroups.segs = allPins.segs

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
