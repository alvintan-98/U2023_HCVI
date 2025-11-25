#!/usr/bin/python3
import os, sys, re

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

areaName = ""
rsrcDump = 0
capPort = 0

#--------------------------------------------------------------------------------------
usage = """Utl IDriver area dumper:
   UTL_DRIVER_MANAGER is iterogated for
    NumHWTypes, NumDrivers, NumPropManagers,
     List of Drivers
     List of Properties

*** Please look at the code in this dumper and extend to fit your needs.
*** It is not expect that the default dumper will display everything needed.
***   If required, please update: /vobs/idrivers/common/CapIntrospector.cpp to add whatever
***     items needed for your informational display.  This will be usefull to all.

Optional Parameters:
    -area=<name>   : Name = genericDriver name of area to do a property dump on.
    -rsrcdump      : Dump the Resource Manager/Descriptor info.
"""

def processMyArgs():
    global areaName
    global rsrcDump
    global capPort
    err = 0
    argc = 0
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1):
            continue
        asplit = arg.split("=")
        cmd = asplit[0].lower()
        if (len(asplit) == 1): 
            if (cmd == "-rsrcdump"): rsrcDump = 1
            else: err = 1
        elif (len(asplit) != 2): err = 1
        elif (cmd == "-area"): 
            areaName = asplit[1]
        elif (cmd == "-caphost"): pass # CAP picks this up.
        elif (cmd == "-capport"): capPort = 1 # CAP picks this up.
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
from TesterBus import CAP

#--------------------------------------------------------------------------------------
def checkRsrcs(name, fRsrc, nRsrc, rlist):
	ok = len(rlist) == nRsrc
	if ok:
		for n in rlist:
			if n != fRsrc:
				ok = 0
				break
			fRsrc += 1
	if not ok:
		print ("  ", name+"=", rlist)

#--------------------------------------------------------------------------------------

if capPort: topCap = CAP.CapArea("")
else: topCap = CAP.CapArea("utlrt")

print(topCap.getS("RootNavigator.Display"))
print() 
print(topCap.getS("TesterBus.DisplaySlotTable"))
print("\n")

idCap = topCap.getArea("IDriver")

numHwTypes = idCap.getI("HwTypes")
numPMgrs   = idCap.getI("PropMgrs")
numDrvrs   = idCap.getI("IDrivers")

areaPM = 0

print("HWTypes:", idCap.getSarray("HwTypes",0,0))
print("Num: IDrivers=", numDrvrs, ", PropMgrs=", numPMgrs, ", HwTypes=", numHwTypes)
print("IDrivers:")
for i in range(numDrvrs):
    idCap.setI("Driver", i)
    pmCap = idCap.getArea("PropMgr")
    nDrvs = pmCap.getI("IDrivers")
    dname = idCap.getS("Name")
    gname = idCap.getS("Generic")
    dtype = idCap.getS("DriverType")
    dnames = ""
    if (dname == areaName): areaPM = pmCap
    if ((dname == gname) and (nDrvs > 0)): dnames = pmCap.getSarray("IDrivers",0,0)
    print("IDriver["+str(i)+"]:", dname, gname, dtype, idCap.getLL("Id"), idCap.getI("Id"), \
        idCap.getS("DriverMode"), idCap.getS("Version"), \
        "Properties=", idCap.getI("Property"), "RsrcDescr=", idCap.getI("RsrcDescr"), \
        "PMgr=", pmCap.getS("Name"), pmCap.getLL("ID"), pmCap.getI("Id"), \
        "NumIDrivers=", nDrvs, dnames)
        
if (not areaPM):
    print("  No area selected for Property analysis.  use param: -area=<driverName> to see property analysis.")
else:
    print()
    pname = areaPM.getS("Name")
    if (pname != areaName):
        print("Listing Properties for PropManager: ", pname, " which is parent for area :", areaName)
        areaName = pname

    areaData = []
    for k in range(areaPM.getI("IDrivers")):
        areaPM.setI("IDrivers",k)
        areaDrv = areaPM.getArea("IDrivers");
        areaData.append((areaDrv.getS("Name"), set(areaDrv.getIarray("Property",0,0))))

    areaPKeys = set()
    for n in areaData:
        areaPKeys = areaPKeys.union(n[1])

    if areaPKeys:
        print("**"+areaName+" Properties: numKeys:", len(areaPKeys), min(areaPKeys), max(areaPKeys))
        print()
    else:
        print("**"+areaName+" No Properties found.  Check system config for expected instruments with this driver.")
        
    for x in areaPKeys:
        drvs = ""
        for y in areaData:
            if (x in y[1]):
                drvs += " "+y[0]
            else: 
                for z in range(len(y[0])+1):
                    drvs += " "

        areaPM.setI("Property",x)
        pInfo = "\t"
        csType = areaPM.getI("PropCsType")
        if (csType >= 0): pInfo += ", Constraint="+str(csType)
        pvtype = areaPM.getS("PropValType")
        if (pvtype): pInfo += ", PropType="+pvtype
        pUnits = areaPM.getS("PropUnits")
        if (pUnits): pInfo += ", Units="+pUnits
        print("Propxx:", x, drvs, " == ", areaPM.getI("PropType"), areaPM.getS("Property"), pInfo)

    if areaPKeys:
        print("\n**"+areaName+" Properties: numKeys:", len(areaPKeys), min(areaPKeys), max(areaPKeys))
    for n in areaData:
        print(n[0], len(n[1]))

if (rsrcDump):
    rmCap = idCap.getArea("RsrcManager")
    print()
    rmDump = rmCap.getS("Display")
    print(rmDump)
    htypes = rmCap.getSarray("HwTypes",0,0)
    print("HwTypes["+str(len(htypes))+"]=", htypes)
    print()
    for k in range(rmCap.getI("RsrcTypes")):
        rmCap.setI("RsrcType",k)
        rdCap  = rmCap.getArea("RsrcType")
        rdDump = rdCap.getS("Display")
        print(rdDump.rstrip())
        fRsrc = rdCap.getI("FirstResource")
        nRsrc = rdCap.getI("NumResource")
        checkRsrcs("MasterResources", fRsrc, nRsrc, rdCap.getIarray("MasterResource",0,0))
        checkRsrcs("SlaveResources", fRsrc, nRsrc, rdCap.getIarray("SlaveResource",0,0))
        try:
            numRsrc = rdCap.getI("NumResource")
            iNames = []
            iSChan = []
            iSAChn = []
            for i in range(numRsrc):
                rdCap.setI("Select",i+fRsrc)
                iNames.append(rdCap.getS("Resource"))
                iSChan.append(rdCap.getIarray("SlotChannel",0,0))
                iSAChn.append(rdCap.getIarray("SlotAdapterChannel",0,0))
            print("  Instances["+str(len(iNames))+"]=", iNames)
            print("  SlotChan[]=", iSChan)
            print("  SlotAdpChan[]=", iSAChn)
        except:
            pass        
        print()
