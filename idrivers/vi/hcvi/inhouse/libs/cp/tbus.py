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
        print ("Can't import InstrGeneric,TesterBus. Program exits."),
        sys.exit()

try:
    sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    import PHX_HCVI as HCVI
except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import PHX_HCVI as HCVI
    except ImportError:
        print ("Can't import PHX_HCVI. Program exits."),
        sys.exit()

try:
    from PHX_HCVI import SEG0
except ImportError:
    print ("Can't import PHX_HCVI.SEG0. Program exits."),
    sys.exit()

try:
    from PHX_HCVI import SEG1
except ImportError:
    print ("Can't import PHX_HCVI.SEG1. Program exits."),
    sys.exit()

try:
    from PHX_HCVI import SEG2
except ImportError:
    print ("Can't import PHX_HCVI.SEG2. Program exits."),
    sys.exit()

#CPIN=SEG1.CPIN
HCVIVIC=SEG1.HCVI
HCVIVIC2=SEG2.HCVI
from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

# These are the default pin/group definitions that are used when no adapterboard is defined
pinDefs={}

pinDefs["HCVI"] = [
##        groupName(s) pinName    resource    seg  ch(relRsrc)
    (['vi', 'v', 'p'], "v1a",    "VI_1_A",    1,   0),
    (['vi', 'v', 'p'], "v1b",    "VI_1_B",    1,   1),
    (['vi', 'v', 'p'], "v2a",    "VI_2_A",    1,   2),
    (['vi', 'v', 'p'], "v2b",    "VI_2_B",    1,   3),
    (['vi', 'v', 'p'], "v3a",    "VI_3_A",    2,   0),
    (['vi', 'v', 'p'], "v3b",    "VI_3_B",    2,   1),
    (['vi', 'v', 'p'], "v4a",    "VI_4_A",    2,   2),
    (['vi', 'v', 'p'], "v4b",    "VI_4_B",    2,   3),

    (['vis1', 's1'],   "v1a",    "VI_1_A",    1,   0),
    (['vis1', 's1'],   "v1b",    "VI_1_B",    1,   1),
    (['vis1', 's1'],   "v2a",    "VI_2_A",    1,   2),
    (['vis1', 's1'],   "v2b",    "VI_2_B",    1,   3),
    (['vis1', 's1'],   "v3a",    "VI_3_A",    2,   0),
    (['vis1', 's1'],   "v3b",    "VI_3_B",    2,   1),
    (['vis1', 's1'],   "v4a",    "VI_4_A",    2,   2),
    (['vis1', 's1'],   "v4b",    "VI_4_B",    2,   3),

    (['vi1a'],         "v1a",    "VI_1_A",    1,   0),
    (['vi1b'],         "v1b",    "VI_1_B",    1,   1),
    (['vi2a'],         "v2a",    "VI_2_A",    1,   2),
    (['vi2b'],         "v2b",    "VI_2_B",    1,   3),
    (['vi3a'],         "v3a",    "VI_3_A",    2,   0),
    (['vi3b'],         "v3b",    "VI_3_B",    2,   1),
    (['vi4a'],         "v4a",    "VI_4_A",    2,   2),
    (['vi4b'],         "v4b",    "VI_4_B",    2,   3),

    (['vis1a', 's1a'],  "v1a",    "VI_1_A",    1,   0),
    (['vis1a', 's1a'],  "v2a",    "VI_2_A",    1,   2),
    (['vis2a', 's1a'],  "v3a",    "VI_3_A",    2,   0),
    (['vis2a', 's1a'],  "v4a",    "VI_4_A",    2,   2),

    (['via', 'alla', 'perchan'],  "v1a",    "VI_1_A",    1,   0),
    (['via', 'alla', 'perchan'],  "v2a",    "VI_2_A",    1,   2),
    (['via', 'alla', 'perchan'],  "v3a",    "VI_3_A",    2,   0),
    (['via', 'alla', 'perchan'],  "v4a",    "VI_4_A",    2,   2),
]

def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins() # pins that are imported in this routine

    supportedInstruments = ["HCVI"]
    physicalPins = {}
    for instrument in supportedInstruments:
        for groupNames, pinName, resourceName, segNo, chanNo in pinDefs[instrument]:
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
        resourceSetup = resourceSetup.split("\n")

        # for line in resourceSetup:
        #     # print ("%s" %(line))
        #     matchVI = re.search("Slot(\d+)\.VI_(\d+)(_A|_B) .* (\w+)\.site(\d+)", line)

        #     if matchVI:
        #         # print ("%s" %(line))
        #         slot = int(matchVI.group(1))
        #         if slot in slots:
        #             resourceName = "Slot%s" % (matchVI.group(1)) + ".VI_" + matchVI.group(2) + "_" + matchVI.group(3)
        #             pinName = matchVI.group(4)
        #             site = int(matchVI.group(5))

        #             portType = matchVI.group(3)
        #             seg = (int(matchVI.group(2)) + 15) / 16
        #             chan = (seg - 1) * 32 + {'_A':0, '_B':1}[portType] + (int(matchVI.group(2)) - 1) % 16 * 2

        #             pin = Pin((pinName, resourceName), site, slot, seg, chan)
        #             # print('%s %s %s %s ' %(pin.pinName, pin.resourceName, pin.channelName, pin.site))
        #             userPins.append(pin)
        #             allPins.append(pin)
        for line in resourceSetup:
            # print ("%s" %(line))
            matchVI = re.search('(Slot\d+\.VI_\d+_[A|B])\s+.*', line)

            if matchVI:
                resourceName = matchVI.group(1)
                pinsMatchedInAllPins = [pin for pin in allPins if pin.resourceName == resourceName]
                if (len(pinsMatchedInAllPins)):
                    userPins.append(pinsMatchedInAllPins[0])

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
        print ("PinGroup '%s' : Valid = %s, Type = %s, Pgid = %s, " % (name, upgid.getB("Valid"), upgid.getS("Type"), upgid.getI("Pgid"))),
        print ("Elements = %s" % (upgid.getSarray("Elements", 0, 0)))

    pins = upgid.getSarray("Elements", 0, 0)
    pinGroups.add(name, pinGroups[pins])

registry['importPins'] = importPins
registry['importGroups'] = importGroups
