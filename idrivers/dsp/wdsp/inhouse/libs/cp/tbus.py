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
        print (("Can't import InstrGeneric,TesterBus. Program exits."), end=' ')
        sys.exit()

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import WDSP_DIG
    from WDSP_DIG import SEG1
    from WDSP_DIG import SPIBUS
    import DFA_ONLY
    from DFA_ONLY import DFABUS

except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import WDSP_DIG
        from WDSP_DIG import SEG1
        from WDSP_DIG import SPIBUS
        from WDSP_DIG import DFABUS

    except ImportError:
        print (("Can't import WDSP_DIG. Program exits."), end=' ')
        sys.exit()

CPIN=SEG1.CPIN
SAIL=SEG1.SAIL
KAYAK=SPIBUS.KAYAK
DFA=DFABUS.DFA
from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

# These are the default pin/group definitions that are used when no adapterboard is defined
pinDefs={"WDSP":[
#        groupName(s) pinName resource  seg ch
   (['dig', 'd', 'p'], "d1a", "DIG_1_A", 1,  0), 
   (['dig', 'd', 'p'], "d1b", "DIG_1_B", 1,  1), 
   (['dig', 'd', 'p'], "d2a", "DIG_2_A", 1,  2), 
   (['dig', 'd', 'p'], "d2b", "DIG_2_B", 1,  3), 
   (['dig', 'd', 'p'], "d3a", "DIG_3_A", 2,  0), 
   (['dig', 'd', 'p'], "d3b", "DIG_3_B", 2,  1), 
   (['dig', 'd', 'p'], "d4a", "DIG_4_A", 2,  2), 
   (['dig', 'd', 'p'], "d4b", "DIG_4_B", 2,  3), 

   (['digs1', 'ds1'],  "d1a", "DIG_1_A", 1,  0),
   (['digs1', 'ds1'],  "d1b", "DIG_1_B", 1,  1),
   (['digs1', 'ds1'],  "d2a", "DIG_2_A", 1,  2),
   (['digs1', 'ds1'],  "d2b", "DIG_2_B", 1,  3),

   (['digs2', 'ds2'],  "d3a", "DIG_3_A", 2,  0),
   (['digs2', 'ds2'],  "d3b", "DIG_3_B", 2,  1),
   (['digs2', 'ds2'],  "d4a", "DIG_4_A", 2,  2),
   (['digs2', 'ds2'],  "d4b", "DIG_4_B", 2,  3),

   (['dig1a'],         "d1a", "DIG_1_A", 1,  0),
   (['dig1b'],         "d1b", "DIG_1_B", 1,  1),
   (['dig2a'],         "d2a", "DIG_2_A", 1,  2),
   (['dig2b'],         "d2b", "DIG_2_B", 1,  3),
   (['dig3a'],         "d3a", "DIG_3_A", 2,  0),
   (['dig3b'],         "d3b", "DIG_3_B", 2,  1),
   (['dig4a'],         "d4a", "DIG_4_A", 2,  2),
   (['dig4b'],         "d4b", "DIG_4_B", 2,  3),

    #special pin $ for CPIN and pins for segment global access
   ([''],       "$", "Seg0", 0,  None),  # qqq not sure it works correctly
   (['seg'], "seg1", "Seg1", 1,  None),  # qqq not sure it works correctly
   (['seg'], "seg2", "Seg2", 2,  None),  # qqq not sure it works correctly

    ]
}

def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins() # pins that are imported in this routine

    physicalPins = {}
    for groupNames, pinName, resourceName, segNo, chanNo in pinDefs["WDSP"]:
        for groupName in groupNames:
            physicalPins[groupName] = Pins()

    #---------------------------------------------------------------------------
    siteNo = 1

    for instrument in instruments:
        # print ("%s, %s" %(instrument, TesterBus.Resource(instrument).listSlots()))
        try:
            for slotName in TesterBus.Resource(instrument).listSlots():
                slotNo = int(slotName[4:])
                slots.append(slotNo)

                for groupNames, pinName, resourceName, segNo, chanNo in pinDefs[instrument]:
                    pin = Pin((pinName.lower(), "Slot%s.%s" % (slotNo, resourceName)), siteNo, slotNo, segNo, chanNo)
                    # print('%s %s %s %s ' %(pin.pinName, pin.resourceName, pin.channelName, pin.site))
                    for groupName in groupNames:
                      physicalPins[groupName].append(pin)
                    allPins.append(pin)
                siteNo = siteNo + 1
        except:
            pass

    #---------------------------------------------------------------------------
    userPins = Pins()

    if len(slots):

        resourceSetup = TesterBus.tbus.getS("DisplayResourceSetup")
        # print ("%s" %(resourceSetup))
        resourceSetup = resourceSetup.split("\n")

        for line in resourceSetup:

            matchDIG = re.search("Slot(\d+)\.DIG_(\d)(_A|_B) .* (\w+)\.site(\d+)", line)

            if matchDIG:
                # print ("%s" %(line))
                slot = int(matchDIG.group(1))
                if slot in slots:
                    resourceName = "Slot%s" % (matchDIG.group(1)) + ".DIG_" + matchDIG.group(2) + matchDIG.group(3)
                    pinName = matchDIG.group(4)
                    site = int(matchDIG.group(5))

                    chan = (int(matchDIG.group(2)) - 1) % 2 * 2 + {'_A':0, '_B':1}[matchDIG.group(3)]
                    seg =  (int(matchDIG.group(2)) - 1) / 2 + 1

                    pin = Pin((pinName, resourceName), site, slot, seg, chan)
                    userPins.append(pin)
                    allPins.append(pin)

    userPins.sort()

    pinGroups.pins.extend(allPins)
    pinGroups.add(allPins)

    for groupName in physicalPins:
        physicalPins[groupName].sort()
        pinGroups.add(groupName, physicalPins[groupName])

    if len(userPins): pinGroups.add(".", userPins)
    else: pinGroups.add(".", pinGroups['p'])

    pinGroups.slots.extend(allPins.slots)
    pinGroups.sites.extend(allPins.sites)
    pinGroups.segs.extend(allPins.segs)
    pinGroups.slots = sorted(set(pinGroups.slots))
    pinGroups.sites = sorted(set(pinGroups.sites))
    pinGroups.segs  = sorted(set(pinGroups.segs))

################################################################################
#
def importGroups(pinGroups, name):
    upgid = TesterBus.CAP.CapArea("UTL.Pgid")
    upgid.setS("Name", name)
    if 'pins' in registry['debug']:
        print (("PinGroup '%s' : Valid = %s, Type = %s, Pgid = %s, " % (name, upgid.getB("Valid"), upgid.getS("Type"), upgid.getI("Pgid"))), end=' ')
        print ("Elements = %s" % (upgid.getSarray("Elements", 0, 0)))

    pins = upgid.getSarray("Elements", 0, 0)
    pinGroups.add(name, pinGroups[pins])

registry['importPins'] = importPins
registry['importGroups'] = importGroups
