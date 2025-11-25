#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2023 Cohu, Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of Cohu, Inc.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of Cohu, Inc.  All Rights Reserved.                                *
#**************************************************************************    
# This Python module displays the CPI provided DcSync frequency.
#  This clock is intended for the instrument DC-DC power converters.
# Optionally it will program the frequency to the selected value.
# Each instrument type defines and implements its own capabilities. 
#  The standard alogrithm is to make the frequency be an exact 
#   harmonic of the requested frequency.
usage = """ScanPwrFreq:

Optional Parameters:
	-group=name : Group to scan / program, default = AllSystemResources
	-slot=#     : Slot to scan / program
	-freq=<dbl> : Frequency value to program.  Default is to display only.
	-showDetail=# : Show details if programming, 0=no detail, 1=detail
"""

import os, sys

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

freq = -1
rsrcName = "AllSystemResources"
showDetail =0

#--------------------------------------------------------------------------------------
def processMyArgs():
	global rsrcName
	global freq
	global showDetail
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) != 2): err = 1
		elif (cmd == "-slot"):  rsrcName = "Slot"+asplit[1]
		elif (cmd == "-group"): rsrcName = asplit[1]
		elif (cmd == "-freq"): freq = float(asplit[1])
		elif (cmd == "-showdetail"): showDetail = int(asplit[1])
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


pwrIta  = TesterBus.tbus.getArea("CAP.ITA.hw.Phoenix.Power") # Pwr ITA must be relative to TesterBus for Resource usage.

if freq >= 0:

    if showDetail:
        rsrcGrp = TesterBus.Resource(rsrcName)
        slotItr = rsrcGrp.getSlotRsrcIter()
        # rsrcPer is one Resource per instrument to support an array value read with 1 per instrument return.
        rsrcPer = TesterBus.Resource()
        while not slotItr.atEnd():
            if "Seg0" in slotItr.getInstrument().listRegisterBuss():
                rItr = slotItr.getResource().getResourceItemIter()
                next(rItr) # skip slot# resource, it is not is ITA index order for array reads.
                if not rItr.atEnd():
                    rsrcPer.logicOr(rItr.getResource())
            next(slotItr)

        pwrIta.setArea("HWContext.Resource", rsrcPer._cap)
        origSettings = pwrIta.getDarray("SwitcherFreq",0,0)

    pwrIta.setS("HWContext.Resource", rsrcName)
    pwrIta.setD("SwitcherFreq",freq)

    if showDetail:
        pwrIta.setArea("HWContext.Resource", rsrcPer._cap)
        newSettings = pwrIta.getDarray("SwitcherFreq",0,0)
        print(" PowerFreq: set to:", freq, "for group:", rsrcGrp.display())
        print(" orig Settings:", origSettings)
        print("  new Settings:", newSettings)
        print("    prog Group:", rsrcPer.display())

print()

allRsrcs = TesterBus.Resource("AllSystemResources")
slotItr = allRsrcs.getSlotRsrcIter()
while not slotItr.atEnd():
    if "Seg0" in slotItr.getInstrument().listRegisterBuss():
        rItr = slotItr.getResource().getResourceItemIter()
        next(rItr) # skip slot# resource, it is not is ITA index order for array reads.
        if not rItr.atEnd():
            pwrIta.setArea("HWContext.Resource", rItr.getResource()._cap)
            try:
                fmsg = "  Freq= " + str(pwrIta.getD("SwitcherFreq"))
            except:
                fmsg = "  SwitcherFreq Driver not registered"

            print("Slot", slotItr.getSlotId(), slotItr.getInstrument().getName(), fmsg)

    next(slotItr)
print()
