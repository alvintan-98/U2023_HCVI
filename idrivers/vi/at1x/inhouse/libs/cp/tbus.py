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
    import PHX_AT1x
    from PHX_AT1x import *

except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import PHX_AT1x
        from PHX_AT1x import *

    except ImportError:
        print("Can't import PHX_AT1x. Program exits.", end=' ')
        sys.exit()

CHEZ = PHX_AT1x.SEG1.CHEZ
CPIN = PHX_AT1x.SEG1.CPIN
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
    physPins = Pins()
    cpinPins = Pins()

    if 0:
        physPinPrefix = 'AT1x_'
        physPinGroup = 'AT1x'
    else:
        physPinPrefix = 'p'
        physPinGroup = 'p'

    for instrument in instruments:
#        print instrument,TesterBus.Resource(instrument).listSlots()
        try:
            for slotName in TesterBus.Resource(instrument).listSlots():
                slot = int(slotName[4:])
                slots.append(slot)
                if instrument == 'PROTO_AT1x':
                    for seg in range(1, 2):
                        for chan in range(8):
                            pin = Pin(physPinPrefix + "%s" % ((seg - 1) * 16 + chan + 1), 1, slot, seg, chan + 1)
                            physPins.append(pin)
                            pins.append(pin)

                elif instrument == 'AT1x':
                    for seg in range(1, 5):
                        for chan in range(16):
                            pin = Pin(physPinPrefix + "%s" % ((seg - 1) * 16 + chan + 1), 1, slot, seg, chan + 1)
                            physPins.append(pin)
                            pins.append(pin)
                            
                pin = Pin(("$%s" % slot, "Slot%s.Seg0" % slot), 1, slot, 0, 0)            
                cpinPins.append(pin)
                cpinPins.dump()  
                pins.append(pin)          

        except:
            pass

#    physPins.dump()

    if len(slots) == 0:
        print("====== There are no AT1x instruments in this system. Demo Mode. =======")
        slots = [1]
        for slot in slots:
           for seg in range(1, 4):
               for chan in range(2):
                   pin = Pin(physPinPrefix + "%s" % ((seg - 1) * 16 + chan + 1), 1, slot, seg, chan + 1)
                   physPins.append(pin)
                   pins.append(pin)
    else:
        if 0:
            try:
                capArea =  TesterBus.CAP.CapArea("AT1x.MATRIX")
                lines = capArea.getS("adapterBoard")
                lines = lines.split('\n')
                for line in lines:
                    match = re.search("AT1x, (.*), (.*), (.*), (.*), (.*)", line)
                    if match:
    #                    print line
                        name = match.group(1)
                        rsrc = match.group(2)
                        site = int(match.group(3))
                        slot = int(match.group(4))
                        tchan = int(match.group(5))
                        seg = tchan / 16 + 1
                        chan = tchan % 16 + 1
                        
                        name = (name, rsrc)
                        pin = Pin(name, site, slot, seg, chan)
                        userPins.append(pin)
                        pins.append(pin)
                pass
            except:
                pass            
            
        else:
            #---------------------------------------------------------------------------
            resourceSetup = TesterBus.tbus.getS("DisplayResourceSetup")
            resourceSetup = resourceSetup.split("\n")
    
            for line in resourceSetup:
                match = re.search("Slot(\d+)\.AT_(\d+) .* (\w+)\.site(\d+)", line)
                if match:
                    slot = int(match.group(1))
                    if slot in slots:
                        name = match.group(3)
                        site = int(match.group(4))
                        tchan = int(match.group(2)) - 1
                        seg = tchan / 16 + 1
                        chan = tchan % 16 + 1
        # QQQ
                        name = (name, "Slot%s.AT_%s" % (match.group(1), match.group(2)))
                        pin = Pin(name, site, slot, seg, chan)
                        userPins.append(pin)
                        pins.append(pin)
                    
        userPins.sort()

    pinGroups.pins = pins
    pinGroups.add(pins)
    pinGroups.add(physPinGroup, physPins);
    pinGroups.add("$",cpinPins);

    if len(userPins): pinGroups.add(".", userPins);
    else: pinGroups.add(".", physPins);

    pinGroups.slots = pins.slots
    pinGroups.sites = pins.sites
    pinGroups.segs = pins.segs
#    pinGroups.add(".", userPins);
#    pinGroups.add(".", physPins);
#    pinGroups.dump()
    # print pins.slots

#    pinGroups.site = 1
#    pinGroups.slot = pins.slots[0]
#    pinGroups.seg = pins.segs[0]
#    pinGroups.chan = 0

def __(params):
    lines = TesterBus.CAP.CapArea("AT1x.MATRIX").getS("adapterBoard")
    lines = lines.split('\n')
    
    
    ab = rdict()
    
    len0 = 14
    len1 = 14
    len2 = 14
   
    for i in range(len(lines)):
        t     = lines[i].split(",")
        if t[0]:
            ab[i] =  t;
            len0 = max (len0 , len(ab[i][0])+2)
            len1 = max (len1 , len(ab[i][1])+2)
            len1 = max (len2 , len(ab[i][2])+2)

    format  = "%*s%*s%*s%*s" 
    print(format % (len0 ,"Instrument",len1 , "Pin",5, "Site",len2, "Resource"))
    print(format % (len0 ,"----------",len1 , "---",5, "----",len2, "--------"))
    for item in ab:
            print(format % (len0 ,ab[item][0], len1 ,ab[item][1],5, ab[item][3], len2, ab[item][2]))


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
registry['commands']['__'] = __

