#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2011 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    
#
#  CapConfigUpdater:
#    Python front-end providing update capability to Instrument Ids.
#    It uses a running CapServer to do the actual work.
#
usage = """CapConfigUpdater.py:

Warning: CapConfigurator is an low-level interface to program ID eeproms; there is no error checking.

For better results, use the interactive high-level interface dutwrite (for loadboards) or ewrite (for instruments).

usage: dutwrite
     : ewrite
     : CapConfigUpdater -<instrument type name> -s=<slot> <ID parameters> : Program ID parameters to instrument in slot
     : CapConfigUpdater -s=<slot> [-m=<module>] : List current ID contents for slot.
	 : CapConfigUpdater -unconfig -m=<unconfigModuleId> <ID parameters> : Program ID parameters to unconfigured ModuleId.
Parameters:
    -v=<parent>           : Instrument parent. Manufacturer name for top level (eg LTXC), instrument name for sub modules
    -n=<part name>        : Instrument name
    -m=<module>           : Name of module. "Instr" for top level (default if not specified). "*" lists ID for all sub-modules. Not valid for programming
    -a=<variation>        : Instrument variation
    -e=<revision>         : Instrument revision
    -p=<part num>         : Instrument part number
    -i=<serial num>       : Instrument serial number
    -d=<swdriver name>    : Sw Driver name (when different than <parent>_<partName>
    -c=<comment>          : General purpose comments
    -force                : Force ID update when changing instrument type
"""

import time
import sys
import os
import string

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
        sys.path.append(latest_build + "/python")

forceLoad = 0
doUnconfig = 0
slotNum = -1
modName = "Instr"
updateList = []
instrName = ""
def processMyArgs():
    global forceLoad
    global doUnconfig
    global slotNum
    global modName
    global updateList
    global instrName
    err = 0
    argc = 0
    numargs = len(sys.argv)
    for arg in sys.argv:
        argc = argc + 1
        if (argc <= 1): continue
        if (argc <= numargs):
            asplit = arg.split("=")
            cmd = asplit[0].lower()
            if (len(asplit) == 1):
                if (cmd == "-force"):  forceLoad = 1
                if (cmd == "-unconfig"):  doUnconfig = 1
                elif (cmd == "-help"):  return 1
                else:
                    asplit = arg.split("-")
                    instrName = asplit[1]
            elif (len(asplit) != 2): err = 1
            elif (cmd == "-s"):
                slotNum = int(asplit[1])
            elif (cmd == "-m"):
                modName = asplit[1]
            elif (cmd == "-v"):
                updateList.append("Parent="+asplit[1])
            elif (cmd == "-n"):
                updateList.append("Partname="+asplit[1])
            elif (cmd == "-a"):
                updateList.append("Variation="+asplit[1])
            elif (cmd == "-r"):
                print(" Depreciated option -r detected, auto converted to -a (variation)")
                updateList.append("Variation="+asplit[1])
            elif (cmd == "-e"):
                updateList.append("Revision="+asplit[1])
            elif (cmd == "-u"):
                print(" Depreciated option -u detected, auto converted to -e (revision)")
                updateList.append("Revision="+asplit[1])
            elif (cmd == "-p"):
                updateList.append("Partnum="+asplit[1])
            elif (cmd == "-i"):
                updateList.append("Serialnum="+asplit[1])
            elif (cmd == "-d"):
                updateList.append("SwDriver="+asplit[1])
            elif (cmd == "-c"):
                updateList.append("Info="+asplit[1])
    if (slotNum < 0) and not doUnconfig:
        print("Must specify a slot number, or unconfig moduleUpdate")
        err = 1
    if (modName == "*" and len(updateList) != 0):
        print("Cannot use -m='*' while programming ID")
        err = 1
    return err != 0

def getInstrField(instrInfo, name):
    for i in range(len(instrInfo)):
        isplit = instrInfo[i].split("=")
        if (isplit[0] == name):
            return isplit[1]
    return ""

def displayInfo(idCap):
	instrInfo = idCap.getSarray("info", 0, 0)
	for j in instrInfo:
		print(j)
	
def printSlotId(thisMod):
    idCap.setI("slot",slotNum)
    instrModList = []
    if (thisMod == "*"):
        instrModList = idCap.getSarray("module", 0, 0)
        instrModList.insert(0,"Instr")
    else:
        instrModList.append(thisMod)

    for i in range(len(instrModList)):
        print("ID info for slot", slotNum, "module", '"'+instrModList[i]+'"')
        idCap.setS("module", instrModList[i])
        displayInfo(idCap)
        modList = []
        if (instrModList[i] == "Instr"):
            try:
                modList = idCap.getSarray("module", 0, 0)
            except:
                print("No full instrument found at slot ", slotNum)
        if (len(modList)):
            print("Modules on this instrument with an ID EEPROM")
            for j in range(len(modList)):
                print(modList[j])
            

if (processMyArgs()): # help information
    print(usage)
    sys.exit()

import CAP
idCap=CAP.CapArea("InstrGeneric.IdUpdater")

if doUnconfig:
	ulist = [ ]
	cfgCap=CAP.CapArea("InstrGeneric.Configurator")	
	for cfg in cfgCap.getSarray("Name",0,0):
		cfgCap.setS("Name",cfg)
		for i in range(cfgCap.getI("UnConfiged")):
			uname = cfg + str(i)
			cfgCap.setI("UnConfiged",i)
			umod = cfgCap.getArea("Module")
			if (modName == uname):
				idCap.setArea("module",umod)
				idCap.setSarray("info", 0, updateList);
				displayInfo(idCap)
				sys.exit()

			ulist.append([uname,umod])

	for ud in ulist:
		print("UnconfigModule:", ud[0])
		idCap.setArea("module",ud[1])
		displayInfo(idCap)

	sys.exit()		

instrInfo=[]
if(slotNum >= 0 and len(updateList) > 0):
    if (modName == "Instr"):
        if (forceLoad == 0):
            idCap.setI("slot",slotNum)
            idCap.setS("module", modName)
            instrInfo = idCap.getSarray("info", 0, 0)
            instrParent = getInstrField(instrInfo, "Parent")
            instrPartName = getInstrField(instrInfo, "Partname")
            updParent = getInstrField(updateList, "Parent")
            updPartName = getInstrField(updateList, "Partname")
            instrListName = instrParent + "_" + instrPartName
            if (instrParent != "" and instrPartName != "" and (instrListName != instrName or instrParent != updParent or instrPartName != updPartName)):
                print("New instrument type does not match existing instrument ID, use -force to override.")
                print("Existing ID = ", instrListName)
                sys.exit();

    idCap.setI("slot",slotNum)
    idCap.setS("module", modName)
    idCap.setSarray("info", 0, updateList);

printSlotId(modName)
