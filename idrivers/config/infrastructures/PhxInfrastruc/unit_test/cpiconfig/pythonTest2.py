#! /usr/bin/python

# When running unit tests inside a nightly build,
# "$LATEST_BUILD" has been set.
# Import the modules from the VOB:
import sys
sys.path.append("/vobs/lc-comp/core/instrument_generic/capconnect")
sys.path.append("/vobs/lc-comp/core/testerbus/capconnect")
sys.path.append("/vobs/lc-comp/cosmos/cap/area")
sys.path.append("/vobs/idrivers/config/python_helpers")

import InstrGeneric
from InstrGeneric import TesterBus # Make testerBus local for access.
from TesterBus import CAP # Make Cap local for access.

dgSup = CAP.CapArea("DiagSupport")
hydar = dgSup.getArea("HydrantTest")
regar = dgSup.getArea("RegisterTest")

# thctl points to a TesterBus::Resource containing all system configured instruments.
aThctl = TesterBus.Resource("PHX_THCTL")
print
print "extraction: "
print aThctl.display()
hydar.setArea("Resource",aThctl._cap)
regar.setArea("Resource",aThctl._cap)
print " Hydrants:  ", hydar.getS("Select.Hydrant")
print " Registers: ", regar.getS("Select.Registers")
print " RegModules:", regar.getS("Select.Modules")	
print
aTItr  = aThctl.getSegmentRsrcIter()
allThcSegs=[]
while (aTItr.atEnd() == False):
	segRsrc = aTItr.getResource()
	aTItr.next()
	allThcSegs.append(segRsrc)
	hydar.setArea("Resource",segRsrc._cap)
	regar.setArea("Resource",segRsrc._cap)
	print segRsrc, segRsrc._cap._workerId, segRsrc.display()
	print " Hydrants:  ", hydar.getS("Select.Hydrant")
	print " Registers: ", regar.getS("Select.Registers")
	print " RegModules:", regar.getS("Select.Modules")	

print
print "list values: "
for val in allThcSegs:
	print val, val._cap._workerId, val.display()
