#!/usr/bin/python3
################################################################################
#
import os,sys,re

sys.path.append(os.getenv("LATEST_BUILD") + "/python")
sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/Xseries")

try:
    from InstrGeneric import TesterBus
    import PADPS1
    from PADPS1 import *
except ImportError:
    print("Can't import InstrGeneric,TesterBus, PHX_GX1. Program exits.")
    sys.exit()
except Exception as e:
    print('===== ', e)
    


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
        print("====   There are no %s instruments in this system" % instruments)
        slots=[4]
        #sys.exit(1)

    pins = Pins()    
    site = 1
    for slot in slots:
        for channel in range(8):
            name = 'c%s' % (channel), "Slot%d_%s%s" % (slot, channel/2+1, "AB"[channel%2] )
            pins.append(Pin(name, site = site, slot = slot, channel = channel))
        site +=1   
            
    pins.sort()
    pinGroups.pins = pins
    pinGroups.add(pins)
    pinGroups.add("all", pins);
   
    pinGroups.site = 1
    pinGroups.slot = pins.slots[0]
    pinGroups.chan = 0
            
    return    
    #---------------------------------------------------------------------------

    resourceSetup = TesterBus.tbus.getS("DisplayResourceSetup")
    resourceSetup = resourceSetup.split("\n")
    

    for line in resourceSetup:
        match = re.search("Slot(\d+)\.DP_(\d+).* (\w+)\.site(\d+)", line)
        if match:
            slot = int(match.group(1))
            if slot in slots:
                # print line
                name = match.group(3)
                site = int(match.group(4))
                seg = int(match.group(2)) / 64 + 1
                chan = int(match.group(2)) % 64
# QQQ
                name = (name, "Slot%s.DP_%s" % (match.group(1), match.group(2)))
                pins.append(Pin(name, site, slot, seg, chan))


    pins.sort()
    pinGroups.pins = pins
    pinGroups.add(pins)
    pinGroups.add("all", pins);
   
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
    type  = upgid.getS("Type")
    if type == 'Pin':
        site = 1
        newPins = Pins() 
        for pin in pins:
            match = re.search(r'PADPS1_(\d*)', pin)
            if match:
                channel = (int(match.group(1)) - 1) % 4 * 2
                slot    = TesterBus.Resource(pin).getSlotId()
                print(TesterBus.Resource(pin).getSiteId())
                newPins.append(Pin((name, "Slot%d_%s%s" % (slot, channel/2+1, "AB"[channel%2] )), site = site, slot = slot, channel = channel))
                newPins.append(Pin((name, "Slot%d_%s%s" % (slot, channel/2+1, "AB"[channel%2+1] )), site = site, slot = slot, channel = channel+1))
            site = site + 1
        pinGroups.add(newPins)
        registry['groups']['all'].append(newPins)
    elif type == 'PinGroup':
        for pin in pins:
            if pin not in list(registry['groups'].keys()):     
                importGroups(pinGroups, pin)
        pinGroups.add(name, pinGroups[pins])
        

registry['importPins'] = importPins
registry['importGroups'] = importGroups
