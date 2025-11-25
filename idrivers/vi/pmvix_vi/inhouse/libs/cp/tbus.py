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
    import PHX_VIS72
    from PHX_VIS72 import SEG1

except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import PHX_VIS72
        from PHX_VIS72 import SEG1

    except ImportError:
        print("Can't import PMVI. Program exits.", end=' ')
        sys.exit()

CPIN=SEG1.CPIN
HAWK=SEG1.HAWK
from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

pinDefs=[

#  Format: group name(s), name, resource, seg, ch
    (['vi', 'p',], "p1",  "VI_1",  1,   0), (['vi', 'p',], "p2",  "VI_2",  1,   1), (['vi', 'p',], "p3",  "VI_3",  1,   2), (['vi', 'p',], "p4",  "VI_4",  1,   3), (['vi', 'p',], "p5",  "VI_5",  1,   4), (['vi', 'p',], "p6",  "VI_6",  1,   5), (['vi', 'p',], "p7",  "VI_7",  1,   6), (['vi', 'p',], "p8",  "VI_8",  1,   7), (['vi', 'p',], "p9",  "VI_9",  1,   8), (['vi', 'p',], "p10", "VI_10", 1,   9),
    (['vi', 'p',], "p11", "VI_11", 1,  10), (['vi', 'p',], "p12", "VI_12", 1,  11), (['vi', 'p',], "p13", "VI_13", 1,  12), (['vi', 'p',], "p14", "VI_14", 1,  13), (['vi', 'p',], "p15", "VI_15", 1,  14), (['vi', 'p',], "p16", "VI_16", 1,  15), (['vi', 'p',], "p17", "VI_17", 1,  16), (['vi', 'p',], "p18", "VI_18", 1,  17), (['vi', 'p',], "p19", "VI_19", 1,  18), (['vi', 'p',], "p20", "VI_20", 1,  19),
    (['vi', 'p',], "p21", "VI_21", 1,  20), (['vi', 'p',], "p22", "VI_22", 1,  21), (['vi', 'p',], "p23", "VI_23", 1,  22), (['vi', 'p',], "p24", "VI_24", 1,  23), (['vi', 'p',], "p25", "VI_25", 1,  24), (['vi', 'p',], "p26", "VI_26", 1,  25), (['vi', 'p',], "p27", "VI_27", 1,  26), (['vi', 'p',], "p28", "VI_28", 1,  27), (['vi', 'p',], "p29", "VI_29", 1,  28), (['vi', 'p',], "p30", "VI_30", 1,  29),
    (['vi', 'p',], "p31", "VI_31", 1,  30), (['vi', 'p',], "p32", "VI_32", 1,  31), (['vi', 'p',], "p33", "VI_33", 1,  32), (['vi', 'p',], "p34", "VI_34", 1,  33), (['vi', 'p',], "p35", "VI_35", 1,  34), (['vi', 'p',], "p36", "VI_36", 1,  35), (['vi', 'p',], "p37", "VI_37", 1,  36), (['vi', 'p',], "p38", "VI_38", 1,  37), (['vi', 'p',], "p39", "VI_39", 1,  38), (['vi', 'p',], "p40", "VI_40", 1,  39),
    (['vi', 'p',], "p41", "VI_41", 2,   0), (['vi', 'p',], "p42", "VI_42", 2,   1), (['vi', 'p',], "p43", "VI_43", 2,   2), (['vi', 'p',], "p44", "VI_44", 2,   3), (['vi', 'p',], "p45", "VI_45", 2,   4), (['vi', 'p',], "p46", "VI_46", 2,   5), (['vi', 'p',], "p47", "VI_47", 2,   6), (['vi', 'p',], "p48", "VI_48", 2,   7), (['vi', 'p',], "p49", "VI_49", 2,   8), (['vi', 'p',], "p50", "VI_50", 2,   9),
    (['vi', 'p',], "p51", "VI_51", 2,  10), (['vi', 'p',], "p52", "VI_52", 2,  11), (['vi', 'p',], "p53", "VI_53", 2,  12), (['vi', 'p',], "p54", "VI_54", 2,  13), (['vi', 'p',], "p55", "VI_55", 2,  14), (['vi', 'p',], "p56", "VI_56", 2,  15), (['vi', 'p',], "p57", "VI_57", 2,  16), (['vi', 'p',], "p58", "VI_58", 2,  17), (['vi', 'p',], "p59", "VI_59", 2,  18), (['vi', 'p',], "p60", "VI_60", 2,  19),
    (['vi', 'p',], "p61", "VI_61", 2,  20), (['vi', 'p',], "p62", "VI_62", 2,  21), (['vi', 'p',], "p63", "VI_63", 2,  22), (['vi', 'p',], "p64", "VI_64", 2,  23), (['vi', 'p',], "p65", "VI_65", 2,  24), (['vi', 'p',], "p66", "VI_66", 2,  25), (['vi', 'p',], "p67", "VI_67", 2,  26), (['vi', 'p',], "p68", "VI_68", 2,  27), (['vi', 'p',], "p69", "VI_69", 2,  28), (['vi', 'p',], "p70", "VI_70", 2,  29),
    (['vi', 'p',], "p71", "VI_71", 2,  30), (['vi', 'p',], "p72", "VI_72", 2,  31),

#special pin $ for CPIN and pins for segment global access
##   ([''],       "$", "Seg0", 0,  None),  # qqq not sure it works correctly
##   (['seg'], "seg1", "Seg1", 1,  None),  # qqq not sure it works correctly
##   (['seg'], "seg2", "Seg2", 2,  None),  # qqq not sure it works correctly

    ]


def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins()
    physicalPins ={}

    for groupNames, pinName, resourceName, segNo, chanNo in pinDefs:
        for groupName in groupNames:
            physicalPins[groupName] = Pins()

    #---------------------------------------------------------------------------
    siteNo = 1

    for instrument in instruments:
        ## print instrument, TesterBus.Resource(instrument).listSlots()
        try:
            for slotName in TesterBus.Resource(instrument).listSlots():
                slotNo = int(slotName[4:])
                slots.append(slotNo)

                for groupNames, pinName, resourceName, segNo, chanNo in pinDefs:
                    pin = Pin((pinName.lower(), "Slot%s.%s" % (slotNo, resourceName)), siteNo, slotNo, segNo, chanNo)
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
        # print resourceSetup
        resourceSetup = resourceSetup.split("\n")

        for line in resourceSetup:

            match = re.search("Slot(\d+)\.(VI_)(\d+) .* (\w+)\.site(\d+)", line)

            if match:
##                print ">>>line:", line
##                print ">>>  match.group(1) (slot)   :", match.group(1)
##                print ">>>  match.group(2) (VI_)    :", match.group(2)
##                print ">>>  match.group(3) (channel):", match.group(3)
##                print ">>>  match.group(4) (PinName):", match.group(4)
##                print ">>>  match.group(5) (Site)   :", match.group(5)
                slot = int(match.group(1))
                if slot in slots:
                    pinName = match.group(4)
                    resourceName = "Slot%s" % (match.group(1)) + "." + match.group(2) + match.group(3)
##                    print "  resourceName=", resourceName
                    site = int(match.group(5))
                    chan = int(match.group(3)) - 1
                    if chan < 40:
                        seg = 1
                    else:
                        seg = 2
                        chan = chan - 40

                    pin = Pin((pinName, resourceName), site, slot, seg, chan)
                    userPins.append(pin)
                    allPins.append(pin)

    userPins.sort()


    pinGroups.pins = allPins
    pinGroups.add(allPins)

    for groupName in physicalPins:
        physicalPins[groupName].sort()
        pinGroups.add(groupName, physicalPins[groupName]);

    if len(userPins): pinGroups.add(".", userPins);
    else: pinGroups.add(".", pinGroups['p']);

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
