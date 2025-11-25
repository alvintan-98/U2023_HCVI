#!/usr/bin/python3

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

dispcap  = 0
dispnav  = 0
disprsrc = 0
dumphist = 1
#--------------------------------------------------------------------------------------
usage = """EventDisplay:
Display system event setup.

Optional Parameters:
	-dispCap  : Display instrument capabilities.
	-dispRsrc : Display defined resources
	-dispNav  : Display cap navigation information
	-noHist   : Do no display debug recorded event history (destructive).

Note: Event logging is enabled all (0x1FF) by default.
      Event logging can be enabled, by setting environment variable "UTL_EVENT_CAPTURE_ENABLE",
      with value representing the type of event to be logged, before starting Unison session.

      // For an example, to enable all events for logging set the variable to 511 (0x1FF)
      $ setenv UTL_EVENT_CAPTURE_ENABLE 511

      // Following bit-field represents various event types (From /vobs/idrivers/config/phx_thctl/EvsEventHandler.cpp)
        enum {
            EVF_OPC_SYNCDBS  = 0x001,
            EVF_OPC_STARTPAT = 0x002,
            EVF_OPC_RESUME   = 0x004,
            EVF_OPC_STOP     = 0x008,
            EVF_OPC_DONE     = 0x010,
            EVF_OPC_FRAME    = 0x020,
            EVF_OPC_RES7     = 0x040,
            EVF_OPC_RES8     = 0x080, // reflection tag bit
            EVF_OPC_MASK     = 0x0FF,
            EVF_BP_EVENTS    = 0x100
        };
"""

def processMyArgs():
	global dispcap
	global dispnav
	global disprsrc
	global dumphist
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if   (cmd == "-dispcap"):  dispcap  = 1
			elif (cmd == "-dispnav"):  dispnav  = 1
			elif (cmd == "-disprsrc"): disprsrc = 1
			elif (cmd == "-nohist"):   dumphist = 0
			else: err = 1
		elif (len(asplit) != 2): err = 1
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

#--------------------------------------------------------------
def dispInstr(instr, sId):
	print("=======================================================")
	print(instr.getIndexName(), instr.getName())
	print(instr._cap.getS("CAP.TesterBus.Event.Capability.Display"))
	
##########################################################
# MAIN:

if (dispnav):
	print("Local Navigator:")
	print(TesterBus.CAP.getCapNavigator().getS("Display"))
	print("TesterBus Navigator:")
	print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))

if (disprsrc):
	print()
	print(TesterBus.tbus.getS("DisplayResourceSetup"))

rsrc = TesterBus.Resource("AllSystemResources")
if (dispcap):
	print(TesterBus.tbus.getS("Event.Capability.Display"))
	iitr = rsrc.getSlotRsrcIter()
	while not iitr.atEnd():
		dispInstr(iitr.getInstrument(), iitr.getSlotId())
		next(iitr)

print("*******************************************************")
estat = TesterBus.tbus.getS("ErrorStatus")
if (estat):	print(estat)
else: print("No SystemStatus errors detected")
print() 
print(TesterBus.tbus.getS("DisplayEventSetup"))
if (dumphist):
	print() 
	print(TesterBus.tbus.getS("DisplayEventHistory"))

