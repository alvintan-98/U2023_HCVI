#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2023 Cohu Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of Cohu, Inc.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of Cohu, Inc.  All Rights Reserved.                                *
#**************************************************************************    
# This Python module loads JTag SVF files to programmable JTag devices.
# It is intended for updating instrument CPLD images which are not part of 
# the instrument configration FPGA SW load process.  This is primarily due
# to the CPLD limited programming lifetime and the need for the CPLD to be
# power-cycled for the image update to take effect.
usage = """LoadSvf.py:
Load SVF image to JTag accessable device.

Load Parameters:
	-slot=n        : Slot to look at. Must be given.
	-port=jtagPort : Port to talk to. Must be given.
	-dev=device    : Device to talk to.  Must be given.
	-svf=filePath  : Svf file to load. Must be given.
"""

import os, sys

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

slot  = -1
jport = "Port0"
jdev  = "MyDev"
lfile = "tmp.svf"

#--------------------------------------------------------------------------------------
def processMyArgs():
	global slot
	global jport
	global jdev
	global lfile
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): slot = int(asplit[1])
		elif (cmd == "-port"): jport = asplit[1]
		elif (cmd == "-dev"): jdev = asplit[1]
		elif (cmd == "-svf"): lfile = asplit[1]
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

import time
import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()


################################################
# MAIN:

if (slot >= 0):
	instr = TesterBus.Resource("Slot"+str(slot)).getInstrument()
	TesterBus.tbus._socket.readtimeout = -1
	try:
		port = instr.getJTagPort(jport)
		port._cap.setS("Device",jdev)
		port._cap.setS("LoadSvf",lfile)
		print(" Passed Load of SvfFile:", lfile, "on", jdev, "port", jport)
		
	except Exception as msg:
		print("Error getting port:", jport, ", device:", jdev)
		print(list(msg))
		print()
		for p in instr.listJTagPorts():
			port = instr.getJTagPort(p)
			print(" Port:",p," == ",port._cap.getSarray("Device",0,0))
	
else:
	print(" Slot not defined, must be given")
