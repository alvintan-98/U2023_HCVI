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
    import PHX_PRISM
    from PHX_PRISM import SEG1

except:
    sys.path.remove(os.getenv("LATEST_BUILD") + "/../inhouse/python/PHX")
    syspath = os.path.dirname(os.path.realpath(__file__))
    sys.path.append(syspath + "/stubs")
    try:
        import PHX_PRISM
        from PHX_PRISM import SEG1

    except ImportError:
        print("Can't import PRISM. Program exits.", end=' ')
        sys.exit()

CPIN=SEG1.CPIN
PRISM=SEG1.PRISM
from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

pinDefs=[

#  group name(s) name  resource   seg ch
   (['a', 'p',], "a1", "AWG_1_AP", 1,  0),    (['d', 'p',], "d1", "DIG_1_AP", 1,  8),
   (['a', 'p',], "a2", "AWG_2_AP", 1,  4),    (['d', 'p',], "d2", "DIG_2_AP", 1, 12),
   (['a', 'p',], "a3", "AWG_3_AP", 2,  0),    (['d', 'p',], "d3", "DIG_3_AP", 2,  8),
   (['a', 'p',], "a4", "AWG_4_AP", 2,  4),    (['d', 'p',], "d4", "DIG_4_AP", 2, 12),
   (['a', 'p',], "a5", "AWG_5_AP", 3,  0),    (['d', 'p',], "d5", "DIG_5_AP", 3,  8),
   (['a', 'p',], "a6", "AWG_6_AP", 3,  4),    (['d', 'p',], "d6", "DIG_6_AP", 3, 12),
   (['a', 'p',], "a7", "AWG_7_AP", 4,  0),    (['d', 'p',], "d7", "DIG_7_AP", 4,  8),
   (['a', 'p',], "a8", "AWG_8_AP", 4,  4),    (['d', 'p',], "d8", "DIG_8_AP", 4, 12),

   (['awg', 'c1', 'ac1', 'ac1a', 'ac1p'], "a1ap", "AWG_1_AP", 1,  0),  (['awg', 'c3', 'ac3', 'ac3a', 'ac3p'], "a3ap", "AWG_3_AP", 2,  0),  (['awg', 'c5', 'ac5', 'ac5a', 'ac5p'], "a5ap", "AWG_5_AP", 3,  0),  (['awg', 'c7', 'ac7', 'ac7a', 'ac7p'], "a7ap", "AWG_7_AP", 4,  0),
   (['awg', 'c1', 'ac1', 'ac1a', 'ac1n'], "a1an", "AWG_1_AN", 1,  1),  (['awg', 'c3', 'ac3', 'ac3a', 'ac3n'], "a3an", "AWG_3_AN", 2,  1),  (['awg', 'c5', 'ac5', 'ac5a', 'ac5n'], "a5an", "AWG_5_AN", 3,  1),  (['awg', 'c7', 'ac7', 'ac7a', 'ac7n'], "a7an", "AWG_7_AN", 4,  1),
   (['awg', 'c1', 'ac1', 'ac1b', 'ac1p'], "a1bp", "AWG_1_BP", 1,  2),  (['awg', 'c3', 'ac3', 'ac3b', 'ac3p'], "a3bp", "AWG_3_BP", 2,  2),  (['awg', 'c5', 'ac5', 'ac5b', 'ac5p'], "a5bp", "AWG_5_BP", 3,  2),  (['awg', 'c7', 'ac7', 'ac7b', 'ac7p'], "a7bp", "AWG_7_BP", 4,  2),
   (['awg', 'c1', 'ac1', 'ac1b', 'ac1n'], "a1bn", "AWG_1_BN", 1,  3),  (['awg', 'c3', 'ac3', 'ac3b', 'ac3n'], "a3bn", "AWG_3_BN", 2,  3),  (['awg', 'c5', 'ac5', 'ac5b', 'ac5n'], "a5bn", "AWG_5_BN", 3,  3),  (['awg', 'c7', 'ac7', 'ac7b', 'ac7n'], "a7bn", "AWG_7_BN", 4,  3),
   (['awg', 'c2', 'ac2', 'ac2a', 'ac2p'], "a2ap", "AWG_2_AP", 1,  4),  (['awg', 'c4', 'ac4', 'ac4a', 'ac4p'], "a4ap", "AWG_4_AP", 2,  4),  (['awg', 'c6', 'ac6', 'ac6a', 'ac6p'], "a6ap", "AWG_6_AP", 3,  4),  (['awg', 'c8', 'ac8', 'ac8a', 'ac8p'], "a8ap", "AWG_8_AP", 4,  4),
   (['awg', 'c2', 'ac2', 'ac2a', 'ac2n'], "a2an", "AWG_2_AN", 1,  5),  (['awg', 'c4', 'ac4', 'ac4a', 'ac4n'], "a4an", "AWG_4_AN", 2,  5),  (['awg', 'c6', 'ac6', 'ac6a', 'ac6n'], "a6an", "AWG_6_AN", 3,  5),  (['awg', 'c8', 'ac8', 'ac8a', 'ac8n'], "a8an", "AWG_8_AN", 4,  5),
   (['awg', 'c2', 'ac2', 'ac2b', 'ac2p'], "a2bp", "AWG_2_BP", 1,  6),  (['awg', 'c4', 'ac4', 'ac4b', 'ac4p'], "a4bp", "AWG_4_BP", 2,  6),  (['awg', 'c6', 'ac6', 'ac6b', 'ac6p'], "a6bp", "AWG_6_BP", 3,  6),  (['awg', 'c8', 'ac8', 'ac8b', 'ac8p'], "a8bp", "AWG_8_BP", 4,  6),
   (['awg', 'c2', 'ac2', 'ac2b', 'ac2n'], "a2bn", "AWG_2_BN", 1,  7),  (['awg', 'c4', 'ac4', 'ac4b', 'ac4n'], "a4bn", "AWG_4_BN", 2,  7),  (['awg', 'c6', 'ac6', 'ac6b', 'ac6n'], "a6bn", "AWG_6_BN", 3,  7),  (['awg', 'c8', 'ac8', 'ac8b', 'ac8n'], "a8bn", "AWG_8_BN", 4,  7),

   (['dig', 'c1', 'dc1', 'dc1a', 'dc1p'], "d1ap", "DIG_1_AP", 1,  8),  (['dig', 'c3', 'dc3', 'dc3a', 'dc3p'], "d3ap", "DIG_3_AP", 2,  8),  (['dig', 'c5', 'dc5', 'dc5a', 'dc5p'], "d5ap", "DIG_5_AP", 3,  8),  (['dig', 'c7', 'dc7', 'dc7a', 'dc7p'], "d7ap", "DIG_7_AP", 4,  8),
   (['dig', 'c1', 'dc1', 'dc1a', 'dc1n'], "d1an", "DIG_1_AN", 1,  9),  (['dig', 'c3', 'dc3', 'dc3a', 'dc3n'], "d3an", "DIG_3_AN", 2,  9),  (['dig', 'c5', 'dc5', 'dc5a', 'dc5n'], "d5an", "DIG_5_AN", 3,  9),  (['dig', 'c7', 'dc7', 'dc7a', 'dc7n'], "d7an", "DIG_7_AN", 4,  9),
   (['dig', 'c1', 'dc1', 'dc1b', 'dc1p'], "d1bp", "DIG_1_BP", 1, 10),  (['dig', 'c3', 'dc3', 'dc3b', 'dc3p'], "d3bp", "DIG_3_BP", 2, 10),  (['dig', 'c5', 'dc5', 'dc5b', 'dc5p'], "d5bp", "DIG_5_BP", 3, 10),  (['dig', 'c7', 'dc7', 'dc7b', 'dc7p'], "d7bp", "DIG_7_BP", 4, 10),
   (['dig', 'c1', 'dc1', 'dc1b', 'dc1n'], "d1bn", "DIG_1_BN", 1, 11),  (['dig', 'c3', 'dc3', 'dc3b', 'dc3n'], "d3bn", "DIG_3_BN", 2, 11),  (['dig', 'c5', 'dc5', 'dc5b', 'dc5n'], "d5bn", "DIG_5_BN", 3, 11),  (['dig', 'c7', 'dc7', 'dc7b', 'dc7n'], "d7bn", "DIG_7_BN", 4, 11),
   (['dig', 'c2', 'dc2', 'dc2a', 'dc2p'], "d2ap", "DIG_2_AP", 1, 12),  (['dig', 'c4', 'dc4', 'dc4a', 'dc4p'], "d4ap", "DIG_4_AP", 2, 12),  (['dig', 'c6', 'dc6', 'dc6a', 'dc6p'], "d6ap", "DIG_6_AP", 3, 12),  (['dig', 'c8', 'dc8', 'dc8a', 'dc8p'], "d8ap", "DIG_8_AP", 4, 12),
   (['dig', 'c2', 'dc2', 'dc2a', 'dc2n'], "d2an", "DIG_2_AN", 1, 13),  (['dig', 'c4', 'dc4', 'dc4a', 'dc4n'], "d4an", "DIG_4_AN", 2, 13),  (['dig', 'c6', 'dc6', 'dc6a', 'dc6n'], "d6an", "DIG_6_AN", 3, 13),  (['dig', 'c8', 'dc8', 'dc8a', 'dc8n'], "d8an", "DIG_8_AN", 4, 13),
   (['dig', 'c2', 'dc2', 'dc2b', 'dc2p'], "d2bp", "DIG_2_BP", 1, 14),  (['dig', 'c4', 'dc4', 'dc4b', 'dc4p'], "d4bp", "DIG_4_BP", 2, 14),  (['dig', 'c6', 'dc6', 'dc6b', 'dc6p'], "d6bp", "DIG_6_BP", 3, 14),  (['dig', 'c8', 'dc8', 'dc8b', 'dc8p'], "d8bp", "DIG_8_BP", 4, 14),
   (['dig', 'c2', 'dc2', 'dc2b', 'dc2n'], "d2bn", "DIG_2_BN", 1, 15),  (['dig', 'c4', 'dc4', 'dc4b', 'dc4n'], "d4bn", "DIG_4_BN", 2, 15),  (['dig', 'c6', 'dc6', 'dc6b', 'dc6n'], "d6bn", "DIG_6_BN", 3, 15),  (['dig', 'c8', 'dc8', 'dc8b', 'dc8n'], "d8bn", "DIG_8_BN", 4, 15),

#special pin $ for CPIN and pins for segment global access
   ([''],       "$", "Seg0", 0,  None),  # qqq not sure it works correctly
   (['seg'], "seg1", "Seg1", 1,  None),  # qqq not sure it works correctly
   (['seg'], "seg2", "Seg2", 2,  None),  # qqq not sure it works correctly
   (['seg'], "seg3", "Seg3", 3,  None),  # qqq not sure it works correctly
   (['seg'], "seg4", "Seg4", 4,  None),  # qqq not sure it works correctly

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
                slotInstIdVar = int(TesterBus.Resource(slotName).getInstrument().getInstrId().getVariation())
                isVar00 = (True if slotInstIdVar == 0 else False)
                slotNo = int(slotName[4:])
                slots.append(slotNo)

                for groupNames, pinName, resourceName, segNo, chanNo in pinDefs:
                    if isVar00 and segNo > 1:
                        continue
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

            match = re.search("Slot(\d+)\.(AWG_|DIG_)(\d+)(_AN|_AP|_BN|_BP) .* (\w+)\.site(\d+)", line)

            if match:
                # print line
                slot = int(match.group(1))
                if slot in slots:
                    resourceName = "Slot%s" % (match.group(1)) + "." + match.group(2) + match.group(3) + match.group(4)
                    pinName = match.group(5)
                    site = int(match.group(6))

                    if match.group(2) == "AWG_":
                        chan = (int(match.group(3)) - 1) % 2 * 4 + {'_AP':0, '_AN':1, '_BP':2, '_BN':3}[match.group(4)]
                        seg =  (int(match.group(3)) - 1) / 2 + 1
                    if match.group(2) == "DIG_":
                        chan = (int(match.group(3)) - 1) % 2 * 4 + {'_AP':8, '_AN':9, '_BP':10, '_BN':11}[match.group(4)]
                        seg =  (int(match.group(3)) - 1) / 2 + 1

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
