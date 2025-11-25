#!/usr/bin/python3
#**************************************************************************
# (c) Copyright 2025-2025, Cohu Inc.                                      *
#   This computer program includes Confidential, Proprietary Information  *
#   and is a trade secret of Cohu, Inc.  All use, disclosure, and/or      *
#   reproduction is prohibited unless authorized in writing by an officer *
#   of Cohu, Inc.  All Rights Reserved.                                   *
#**************************************************************************
# This Python module displays the CPI provided sensors.
# Each instrument type defines and implements its own capabilities.

usage = """ReadSensor:
Read sensors.

Optional Parameters:
    [-slots=<slotList>] : Read sensors on given slots

    where <slotList> is a slot or a comma separated list of slots, eg 0,1,3,4,6,10. If omitted, all installed slots are selected.
"""

import os, sys

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

slist = "AllSystemResources"

#--------------------------------------------------------------------------------------
def processMyArgs():
    global slist
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) != 2): err = 1
        elif (cmd == "-slots"):  slist = asplit[1]
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): pass # CAP picks this up.
        else: err = 1

    return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

################################################
# MAIN:

# TODO only works on server (cmiServer or local), not attached to CAP of Instance process
pwrIta = TesterBus.tbus.getArea("CAP.ITA.hw.Phoenix.Power") # Pwr ITA must be relative to TesterBus for Resource usage.

for x in slist.split(','):
    if x.isdigit():
        rgrp = TesterBus.Resource("Slot"+x)
    else:
        rgrp = TesterBus.Resource(x)

    slotItr = rgrp.getSlotRsrcIter()
    while not slotItr.atEnd():
        if "Seg0" in slotItr.getInstrument().listRegisterBuss():
            rItr = slotItr.getResource().getResourceItemIter()
            next(rItr) # skip slot# resource, it is not is ITA index order for array reads.
            if not rItr.atEnd():
                pwrIta.setArea("HWContext.Resource", rItr.getResource()._cap)
                print("S" + str(slotItr.getSlotId()) + ": " + slotItr.getInstrument().getName())
                try:
                    sensorTypesName = pwrIta.getSarray("SensorType", 0, 0)
                    if len(sensorTypesName) != 0:
                        print("  Sensor name         ", *sensorTypesName)
                    sensorTypes = pwrIta.getIarray("SensorType", 0, 0)

                    notation_map = {
                        0: " C   ",
                        1: " %"
                    }
                    sensorTypeArr = {}
                    for type in sensorTypes:
                        pwrIta.setI("SensorType", type)
                        sensornames = pwrIta.getSarray("Sensor", 0, 0)
                        sensorvalues = pwrIta.getDarray("Sensor", 0, 0)
                        for i in range(len(sensornames)):
                            if sensornames[i] in sensorTypeArr:
                                sensorTypeArr[sensornames[i]] += "{:>7.2f}".format(sensorvalues[i]) + notation_map[type]
                            else:
                                sensorTypeArr[sensornames[i]] = "{:>7.2f}".format(sensorvalues[i]) + notation_map[type]

                    for name in sensorTypeArr:
                        print(f"  {name:20} {sensorTypeArr[name]}")
                
                except:
                    pass

        next(slotItr)
print()
