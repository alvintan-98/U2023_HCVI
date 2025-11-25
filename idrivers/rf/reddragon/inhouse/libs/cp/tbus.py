#!/usr/bin/python3
################################################################################
#
import os, sys, re
from  ..generic.utils import rdict
from ..generic.registry import registry
from .pins import Pin, Pins, PinGroup

sys.path.append(os.getenv("LATEST_BUILD") + "/python")
sys.path.append(os.getenv("LATEST_BUILD") + "/../inhouse/python/Xseries")

import CAP
from InstrGeneric import TesterBus
import REDDRAGON_BRICK

RF  = REDDRAGON_BRICK.MOD_ANY.RF
MSB = REDDRAGON_BRICK.BIG.MSB


################################################################################
#
def isSim():
    return TesterBus.isSimMode()

################################################################################

msb  = 0
muxB = 1 
pm1  = 2
pm2  = 3
lo   = 4
pm3  = 5
pm4  = 6
muxA = 7

pinDefs = { 
 0:[

#  group name(s) name  resource    mod ch
   (['$', 'p', ], "p1", "RF_1", pm1, 1),
   (['$', 'p', ], "p3", "RF_3", pm2, 1),
   (['$', 'p', ], "p5", "RF_5", pm3, 1),
   (['$', 'p', ], "p7", "RF_7", pm4, 1),
   (['$', 'p', ], "p9", "RF_9", pm1, 2),
   (['$', 'p', ], "p11", "RF_11", pm2, 2),
   (['$', 'p', ], "p13", "RF_13", pm3, 2),
   (['$', 'p', ], "p15", "RF_15", pm4, 2),
   (['$', 'p', ], "p17", "RF_17", pm1, 3),
   (['$', 'p', ], "p19", "RF_19", pm2, 3),
   (['$', 'p', ], "p21", "RF_21", pm3, 3),
   (['$', 'p', ], "p23", "RF_23", pm4, 3),
   (['$', 'p', ], "p25", "RF_25", pm1, 4),
   (['$', 'p', ], "p27", "RF_27", pm2, 4),
   (['$', 'p', ], "p29", "RF_29", pm3, 4),
   (['$', 'p', ], "p31", "RF_31", pm4, 4),

   (['$', 'mod', 'mux', "ma",], "muxa", "MUX_A", muxA, 0),
   (['$', 'mod', 'm', ], "m1", "RF_1", pm1, 1),
   (['$', 'mod', 'm',  ], "m2", "RF_3", pm2, 1),
   (['$', 'mod', 'lo', ], "lo", "LO", lo, 0),
   (['$', 'mod', 'm',  ], "m3", "RF_5", pm3, 1),
   (['$', 'mod', 'm',  ], "m4", "RF_7", pm4, 1),
   (['$', 'mod', 'mux', "mb",], "muxb" , "MUX_B", muxB, 0),
   (['$', 'msb',       ], "msb" , "MSB", msb, 0),
    ],
 1:[
#  group name(s) name  resource    mod  ch
   (['$', 'p', ], "p2", "RF_2", pm1, 1),
   (['$', 'p', ], "p4", "RF_4", pm2, 1),
   (['$', 'p', ], "p6", "RF_5", pm3, 1),
   (['$', 'p', ], "p8", "RF_6", pm4, 1),
   (['$', 'p', ], "p10", "RF_10", pm1, 2),
   (['$', 'p', ], "p12", "RF_12", pm2, 2),
   (['$', 'p', ], "p14", "RF_14", pm3, 2),
   (['$', 'p', ], "p16", "RF_16", pm4, 2),
   (['$', 'p', ], "p18", "RF_18", pm1, 3),
   (['$', 'p', ], "p20", "RF_20", pm2, 3),
   (['$', 'p', ], "p22", "RF_22", pm3, 3),
   (['$', 'p', ], "p24", "RF_24", pm4, 3),
   (['$', 'p', ], "p26", "RF_26", pm1, 4),
   (['$', 'p', ], "p28", "RF_28", pm2, 4),
   (['$', 'p', ], "p30", "RF_29", pm3, 4),
   (['$', 'p', ], "p32", "RF_32", pm4, 4),

   (['$', 'mod', 'mux',  "ma"], "muxa", "MUX_A", muxA, 0),
   (['$', 'mod', 'm'  ], "m1", "RF_2", pm1, 1),
   (['$', 'mod', 'm'  ], "m2", "RF_4", pm2, 1),
   (['$', 'mod', 'lo' ], "lo", "LO", lo, 0),
   (['$', 'mod', 'm'  ], "m3", "RF_6", pm3, 1),
   (['$', 'mod', 'm'  ], "m4", "RF_8", pm4, 1),
   (['$', 'mod', 'mux', "mb"], "muxb", "MUX_B", muxB, 0),
   (['$', 'msb'       ], "msb" , "MSB", msb, 0),
   ]
}


def importPins(pinGroups, instruments):
    slots = []
    allPins = Pins()

    physicalPins = {}
    for key in pinDefs:
        for groupNames, pinName, resourceName, segNo, chanNo in pinDefs[key]:
            for groupName in groupNames:
                physicalPins[groupName] = Pins()

    #---------------------------------------------------------------------------
    siteNo = 1

    for instrument in instruments:
        # print instrument, TesterBus.Resource(instrument).listSlots()
        try:
            #print instrument, TesterBus.Resource(instrument).listSlots()
            for slotName in TesterBus.Resource(instrument).listSlots():
                slotNo = int(slotName[4:])
                slots.append(slotNo)

                for groupNames, pinName, resourceName, segNo, chanNo in pinDefs[slotNo % 2]:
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

            match = re.search("Slot(\d+)\.RF_(\d+).*(\w+)\.site(\d+)", line)

            if match:
                # print line
                slot = int(match.group(1))
                if slot in slots:
                    resourceName = "Slot%s" % (match.group(1)) + "." + match.group(2) + match.group(3) + match.group(4)
                    pinName = match.group(3)
                    site = int(match.group(4))
                    chan = (int(match.group(3)) - 1) % 2
                    seg = (int(match.group(3)) - 1) / 2

                    pin = Pin((pinName, resourceName), site, slot, seg, chan)
                    userPins.append(pin)
                    allPins.append(pin)

    userPins.sort()

    pinGroups.pins = allPins
    pinGroups.add(allPins)

    for groupName in physicalPins:
        physicalPins[groupName].sort()
        pinGroups.add(groupName, physicalPins[groupName]);

    if len(userPins): pinGroups.add("u", userPins);
    pinGroups.add(".", pinGroups['$']);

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
