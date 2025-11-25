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
    import PHX_FPVI
    from PHX_FPVI import *

except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import PHX_FPVI
        from PHX_FPVI import *
    except ImportError:
        print ("Can't import PHX_FPVI. Program exits."),
        sys.exit()

from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

# These are the default pin/group definitions that are used when no adapterboard is defined
pinDefs={}

pinDefs["FPVI"] = [
#   groupName(s)  pinName     resource        seg  ch
    (['p1', 'p'], "v1ahf",    "VI_1_A_HF",    1,   0),
    (['p1', 'p'], "v1bhf",    "VI_1_B_HF",    1,   0),
    (['p1', 'p'], "v1chf",    "VI_1_C_HF",    1,   0),
    (['p1', 'p'], "v1dhf",    "VI_1_D_HF",    1,   0),
    (['p1', 'p'], "v1altahf", "VI_1_AltA_HF", 1,   0),
    (['p1', 'p'], "v1altbhf", "VI_1_AltB_HF", 1,   0),
    (['p1', 'p'], "v1alf",    "VI_1_A_LF",    1,   0),
    (['p1', 'p'], "v1blf",    "VI_1_B_LF",    1,   0),
    (['p1', 'p'], "v1clf",    "VI_1_C_LF",    1,   0),
    (['p1', 'p'], "v1dlf",    "VI_1_D_LF",    1,   0),
    (['p1', 'p'], "v1altalf", "VI_1_AltA_LF", 1,   0),
    (['p1', 'p'], "v1altblf", "VI_1_AltB_LF", 1,   0),

    (['p2', 'p'], "v2ahf",    "VI_2_A_HF",    1,   1),
    (['p2', 'p'], "v2bhf",    "VI_2_B_HF",    1,   1),
    (['p2', 'p'], "v2chf",    "VI_2_C_HF",    1,   1),
    (['p2', 'p'], "v2dhf",    "VI_2_D_HF",    1,   1),
    (['p2', 'p'], "v2altahf", "VI_2_AltA_HF", 1,   1),
    (['p2', 'p'], "v2altbhf", "VI_2_AltB_HF", 1,   1),
    (['p2', 'p'], "v2alf",    "VI_2_A_LF",    1,   1),
    (['p2', 'p'], "v2blf",    "VI_2_B_LF",    1,   1),
    (['p2', 'p'], "v2clf",    "VI_2_C_LF",    1,   1),
    (['p2', 'p'], "v2dlf",    "VI_2_D_LF",    1,   1),
    (['p2', 'p'], "v2altalf", "VI_2_AltA_LF", 1,   1),
    (['p2', 'p'], "v2altblf", "VI_2_AltB_LF", 1,   1),

    (['p3', 'p'], "v3ahf",    "VI_3_A_HF",    1,   2),
    (['p3', 'p'], "v3bhf",    "VI_3_B_HF",    1,   2),
    (['p3', 'p'], "v3chf",    "VI_3_C_HF",    1,   2),
    (['p3', 'p'], "v3dhf",    "VI_3_D_HF",    1,   2),
    (['p3', 'p'], "v3altahf", "VI_3_AltA_HF", 1,   2),
    (['p3', 'p'], "v3altbhf", "VI_3_AltB_HF", 1,   2),
    (['p3', 'p'], "v3alf",    "VI_3_A_LF",    1,   2),
    (['p3', 'p'], "v3blf",    "VI_3_B_LF",    1,   2),
    (['p3', 'p'], "v3clf",    "VI_3_C_LF",    1,   2),
    (['p3', 'p'], "v3dlf",    "VI_3_D_LF",    1,   2),
    (['p3', 'p'], "v3altalf", "VI_3_AltA_LF", 1,   2),
    (['p3', 'p'], "v3altblf", "VI_3_AltB_LF", 1,   2),

    (['p4', 'p'], "v4ahf",    "VI_4_A_HF",    1,   3),
    (['p4', 'p'], "v4bhf",    "VI_4_B_HF",    1,   3),
    (['p4', 'p'], "v4chf",    "VI_4_C_HF",    1,   3),
    (['p4', 'p'], "v4dhf",    "VI_4_D_HF",    1,   3),
    (['p4', 'p'], "v4altahf", "VI_4_AltA_HF", 1,   3),
    (['p4', 'p'], "v4altbhf", "VI_4_AltB_HF", 1,   3),
    (['p4', 'p'], "v4alf",    "VI_4_A_LF",    1,   3),
    (['p4', 'p'], "v4blf",    "VI_4_B_LF",    1,   3),
    (['p4', 'p'], "v4clf",    "VI_4_C_LF",    1,   3),
    (['p4', 'p'], "v4dlf",    "VI_4_D_LF",    1,   3),
    (['p4', 'p'], "v4altalf", "VI_4_AltA_LF", 1,   3),
    (['p4', 'p'], "v4altblf", "VI_4_AltB_LF", 1,   3),

    (['p5', 'p'], "v5ahf",    "VI_5_A_HF",    1,   4),
    (['p5', 'p'], "v5bhf",    "VI_5_B_HF",    1,   4),
    (['p5', 'p'], "v5chf",    "VI_5_C_HF",    1,   4),
    (['p5', 'p'], "v5dhf",    "VI_5_D_HF",    1,   4),
    (['p5', 'p'], "v5altahf", "VI_5_AltA_HF", 1,   4),
    (['p5', 'p'], "v5altbhf", "VI_5_AltB_HF", 1,   4),
    (['p5', 'p'], "v5alf",    "VI_5_A_LF",    1,   4),
    (['p5', 'p'], "v5blf",    "VI_5_B_LF",    1,   4),
    (['p5', 'p'], "v5clf",    "VI_5_C_LF",    1,   4),
    (['p5', 'p'], "v5dlf",    "VI_5_D_LF",    1,   4),
    (['p5', 'p'], "v5altalf", "VI_5_AltA_LF", 1,   4),
    (['p5', 'p'], "v5altblf", "VI_5_AltB_LF", 1,   4),

    (['p6', 'p'], "v6ahf",    "VI_6_A_HF",    1,   5),
    (['p6', 'p'], "v6bhf",    "VI_6_B_HF",    1,   5),
    (['p6', 'p'], "v6chf",    "VI_6_C_HF",    1,   5),
    (['p6', 'p'], "v6dhf",    "VI_6_D_HF",    1,   5),
    (['p6', 'p'], "v6altahf", "VI_6_AltA_HF", 1,   5),
    (['p6', 'p'], "v6altbhf", "VI_6_AltB_HF", 1,   5),
    (['p6', 'p'], "v6alf",    "VI_6_A_LF",    1,   5),
    (['p6', 'p'], "v6blf",    "VI_6_B_LF",    1,   5),
    (['p6', 'p'], "v6clf",    "VI_6_C_LF",    1,   5),
    (['p6', 'p'], "v6dlf",    "VI_6_D_LF",    1,   5),
    (['p6', 'p'], "v6altalf", "VI_6_AltA_LF", 1,   5),
    (['p6', 'p'], "v6altblf", "VI_6_AltB_LF", 1,   5),

    (['p7', 'p'], "v7ahf",    "VI_7_A_HF",    1,   6),
    (['p7', 'p'], "v7bhf",    "VI_7_B_HF",    1,   6),
    (['p7', 'p'], "v7chf",    "VI_7_C_HF",    1,   6),
    (['p7', 'p'], "v7dhf",    "VI_7_D_HF",    1,   6),
    (['p7', 'p'], "v7altahf", "VI_7_AltA_HF", 1,   6),
    (['p7', 'p'], "v7altbhf", "VI_7_AltB_HF", 1,   6),
    (['p7', 'p'], "v7alf",    "VI_7_A_LF",    1,   6),
    (['p7', 'p'], "v7blf",    "VI_7_B_LF",    1,   6),
    (['p7', 'p'], "v7clf",    "VI_7_C_LF",    1,   6),
    (['p7', 'p'], "v7dlf",    "VI_7_D_LF",    1,   6),
    (['p7', 'p'], "v7altalf", "VI_7_AltA_LF", 1,   6),
    (['p7', 'p'], "v7altblf", "VI_7_AltB_LF", 1,   6),

    (['p8', 'p'], "v8ahf",    "VI_8_A_HF",    1,   7),
    (['p8', 'p'], "v8bhf",    "VI_8_B_HF",    1,   7),
    (['p8', 'p'], "v8chf",    "VI_8_C_HF",    1,   7),
    (['p8', 'p'], "v8dhf",    "VI_8_D_HF",    1,   7),
    (['p8', 'p'], "v8altahf", "VI_8_AltA_HF", 1,   7),
    (['p8', 'p'], "v8altbhf", "VI_8_AltB_HF", 1,   7),
    (['p8', 'p'], "v8alf",    "VI_8_A_LF",    1,   7),
    (['p8', 'p'], "v8blf",    "VI_8_B_LF",    1,   7),
    (['p8', 'p'], "v8clf",    "VI_8_C_LF",    1,   7),
    (['p8', 'p'], "v8dlf",    "VI_8_D_LF",    1,   7),
    (['p8', 'p'], "v8altalf", "VI_8_AltA_LF", 1,   7),
    (['p8', 'p'], "v8altblf", "VI_8_AltB_LF", 1,   7),

    #special pin $ for CPIN and pins for segment global access
   ([''],       "$", "Seg0", 0,  0),
   (['seg'], "seg1", "Seg1", 1,  0),
]

def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins() # pins that are imported in this routine

    supportedInstruments = ["FPVI"]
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
        for line in resourceSetup:
            # print ("%s" %(line))
            matchVI = re.search('(Slot\d+\.VI_\d+_[A|B|C|D|AltA|AltB]+_[LF|HF])\s+.*', line)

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
