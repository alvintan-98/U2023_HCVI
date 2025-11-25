#!/usr/bin/python3
#*************************************************************************\
# (c) Copyright 2020-2024, Cohu Inc.                                      *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
#   by Cohu, you have no license to use or exploit this program, and all  *
#   use, disclosure, and/or reproduction is prohibited unless authorized  *
#   in writing by an officer of Cohu.                                     *
#   All Rights Reserved.                                                  *
#*************************************************************************/
#
# Scrubs boot configuration information loaded in eeprom.
#  Information is used during power-on reset / cpu reboot (pci-reset)
#  and typically cannot be changed once the system is up and running.
#
#  Runs on any system type (Xseries, DMDx, Diamond)
#  If changes are performed, CPU reboot is needed to take effect.
#  
#  Basic execution checks to determine if factory recommended changes are needed.
#   -fix== Set to factory recommended settings, where needed.
#   -CPU5G == DMDx system only, set CPU PCIe lin
#
from __future__ import print_function
import os, sys, struct, numpy as np

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")
if (latest_build is None):
	latest_build = "/ltx/unison/.."

AtlasFile=""
with open('/ltx/unison/ltx/include/BaselineVersion.h') as f:
	pluginVersion=""
	for line in f.readlines():
		kws = line.rstrip().split()
		if kws[1] == "BASELINE_VERSION": pluginVersion = kws[2].strip('"')

	if (os.path.exists(latest_build + "/plugins/config/optional/PHX/thctl/"+pluginVersion+"/Cohu_PEX88096.bin")):
		AtlasFile = latest_build + "/plugins/config/optional/PHX/thctl/"+pluginVersion+"/Cohu_PEX88096.bin"

slot  = -1
fixit = 0
rawTop= 0
gen2  = 0
gen3  = 0
wdspgen3  = 0
dlog  = 0
addAnalyzer = 0
subAnalyzer = 0
sbr=0
tuxNoUsb = 0
tuxAdUsb = 0

ScrubRev = "ScrubBootConfig( Version= 05.30.2024 )"  # Rev is edit date.

#--------------------------------------------------------------------------------------
usage = ScrubRev + """:

Optional Parameters:
	-fix      : Perform fix operation on selected boards
	-cpug2    : Sets CPU-Link to PCIe-Gen2 (5G) speed for DMDx.
	-cpug3    : Sets CPU-Link to PCIe-Gen3 (8G) speed for DxV.
	-raw      : Sets IMA topology to raw mode ** May not boot some configs **
	-detail   : Show detailed info.
	-slot=n   : Slot to check/fix, default = -1 (check/fix all slots)
	+analyzer : Configure for PCIe 8 lane analyzer slot card (mutually exclusive with -analyzer)
	-analyzer : Normal mode, no analyzer slot card (mutually exclusive with +analyzer)
	-BcomG4Cfg: Provide a path to an alternate Broadcom Atlas Gen 4 (88096) SBR (Serial Boot Record) binary image file
	-sbr      : Specify alternate SBR image. Default is 0. Valid values are 0-4
	-wdspg3   : Set WDSP on DMDx to train at GEN3.
	-tuxUsb   : Disables Tuxedo board USB (some OS versions donot handle USB device after TH power-cycle and no CPU reboot)
	+tuxUsb   : Enables Tuxedo board USB device access
"""

def processMyArgs():
	global slot
	global fixit
	global gen2
	global gen3
	global wdspgen3
	global dlog
	global rawTop
	global addAnalyzer
	global subAnalyzer
	global AtlasFile
	global sbr
	global tuxNoUsb
	global tuxAdUsb

	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if   (cmd == "-fix"): fixit = 1
			elif (cmd == "-cpug2"): gen2 = 1
			elif (cmd == "-cpug3"): gen3 = 1
			elif (cmd == "-tuxusb"): tuxNoUsb = 1
			elif (cmd == "+tuxusb"): tuxAdUsb = 1            
			elif (cmd == "-detail"): dlog = 1
			elif (cmd == "-raw"): rawTop = 1
			elif (cmd == "+analyzer"): addAnalyzer = 1
			elif (cmd == "-analyzer"): subAnalyzer = 1
			elif (cmd == "-wdspg3"): wdspgen3 = 1
			else: err = 1
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): slot = int(asplit[1])
		elif (cmd == "-capport"): pass # CAP picks this up.
		elif (cmd == "-bcomg4cfg"): AtlasFile = asplit[1]
		elif (cmd == "-sbr"): sbr = int(asplit[1])
		else: err = 1
		if (addAnalyzer and subAnalyzer): err = 1 # Sorry, can't have it both ways
		if (gen2 and gen3): err = 1 # Sorry, can't have it both ways
		if sbr < 0 or sbr > 4: err = 1 # Valid SBR indices are 0-4
	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print (usage)
	sys.exit()

import time
import InstrGeneric
import CAP
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

archType = TesterBus.tbus.getS("CAP.InstrGeneric.Configurator.Name")
dmdSys  = 0
phxSys  = 0
xserSys = 0
if   (archType == "DMD"): dmdSys = 1
elif (archType == "PHX"): phxSys = 1
elif (archType == "Xseries"): xserSys = 1 # not sure this will catch all xtypes, expand as needed
print ("System Configurator type:",archType)

NeedsUpdate = 1
DidUpdate   = 2
PwrUpdate   = 4

############################################################################
# Add / Subtract register tables for each eeprom type handled.

sTHC8112cfg = [] # nothing to subtract
aTHC8112cfg = [
	[0x0010,  0x0], # BAR0= 32Bit non-fetchable space
	[0x1000, 0x33]  # DEVINIT:  PCLKO=62.5MHz, PCIe/PCI enabled.
	]

sDMD8112cfg = [] # nothing to subtract
aDMD8112cfg = [
	[0x0010,  0x0], # BAR0= 32Bit non-fetchable space
	[0x1000, 0x33]  # DEVINIT:  PCLKO=62.5MHz, PCIe/PCI enabled.
	]

s8664up = [] # nothing to subtract
a8664up = [
	[0x364, 0x00000010], # VS1 upstream port16
	[0x380, 0x001c0000], # VS0 ports 18,19,20
	[0x384, 0x000300ff], # VS1 port 0-7,16,17
	[0x358, 0x00000003]  # Enable VS0 & VS1
	]

s8664ima = [] # nothing to subtract
a8664ima = [
	[0x364, 0x00000010], # VS1 upstream port16
	[0x380, 0x00100013], # VS0 ports 0,1,4,20. Port 1 required if setting station 0 to 8 lane mode for analyzer
	[0x384, 0x00010000], # VS1 port 16
	[0x358, 0x00000003]  # Enable VS0 & VS1
	]

imaGen1 = [
	[0x74,  0x55015d01], #Port 0 Link Capability, force supported link speeds to 2.5GT/s.
	[0x98,  0x1] #Link/Control 2 register force 2.5GT/s.
	]

imaGen2 = [
	[0x98,  0x2] #Link/Control 2 register force 5.0GT/s.
	]

icpiGen1 = [
	[0x74,  0x00015c21], #Post 0 Link Capability, force supported link speeds to 2.5GT/s.
	[0x98,  0x1] #Link/Control 2 register force 2.5GT/s.
	]

a8604first = [
    [0x1dc, 0x10200000]
    ] # first reg for 8604 eeprom if anything is needed.

s8604up = [] # nothing to subtract
a8604up = [ # For instruments other than Tuxedo.
	[0x4074, 0x00390c01], #Port 4 Link capability, force supported link speeds to 2.5GT/s
	[0x4098, 0x1], #Link/Control 2 register force 2.5GT/s.
	[0x5074, 0x00390c01], #Port 5 Link capability, force supported link speeds to 2.5GT/s
	[0x5098, 0x1] #Link/Control 2 register force 2.5GT/s.
]

tuxNP5 = [
    [0x234, 0x00000404]  #TuxedoBoard Disable port5 and place in quiet mode == TI USB device
#    [0x5078, 0x00000010]  #TuxedoBoard Disable port5 training. Triggers startup crash
] 

aanalyzer = [ # Override port strappings for PCIe analyzer x8 slot card
	[0x300,  0x00000506], #Port 0/1 8 lanes each, all others x16
	[0x360,  0x00000001]  #Port 1 upstream port
	]

swdspcfg = [] # nothing to subtract
awdspcfg = [ # Program long cable receiver parameters
        [0x204,  0x00FFFFFF], # Electrical Idle detect mask
        [0xBE8,  0x00000800], # Phy Port Chicken Bits 1
        [0x8BE8, 0x00000800], # Phy Port Chicken Bits 1
        [0xBD8,  0xCE3F0000], # Equalization control
        [0x8BD8, 0xCE3F0000], # Equalization control
        [0xBFC,  0x008AEE60], # AHB Access Control
        [0xBFC,  0x00AAEE60], # AHB Access Control
        [0xBFC,  0x00CAEE60], # AHB Access Control
        [0xBFC,  0x00EAEE60], # AHB Access Control
        [0x8BFC, 0x00CAEE60], # AHB Access Control
        [0x8BFC, 0x00EAEE60], # AHB Access Control
        [0xBFC,  0x008AED60], # AHB Access Control
        [0xBFC,  0x00AAED60], # AHB Access Control
        [0xBFC,  0x00CAED60], # AHB Access Control
        [0xBFC,  0x00EAED60], # AHB Access Control
        [0x8BFC, 0x00CAED60], # AHB Access Control
        [0x8BFC, 0x00EAED60], # AHB Access Control
        [0xBFC,  0x008AA340], # AHB Access Control
        [0xBFC,  0x00AAA340], # AHB Access Control
        [0x1118, 0x04050405], # Lane 0, 16, or 32 and 1, 17, or 33 Equalization Control
        [0x111C, 0x04050405], # Lane 2, 18, or 34 and 3, 19, or 35 Equalization Control
        [0x2118, 0x04050405], # Lane 0, 16, or 32 and 1, 17, or 33 Equalization Control
        [0x211C, 0x04050405], # Lane 2, 18, or 34 and 3, 19, or 35 Equalization Control
        [0x9118, 0x04050405], # Lane 0, 16, or 32 and 1, 17, or 33 Equalization Control
        [0x911C, 0x04050405], # Lane 2, 18, or 34 and 3, 19, or 35 Equalization Control
        [0xA118, 0x04050405], # Lane 0, 16, or 32 and 1, 17, or 33 Equalization Control
        [0xA11C, 0x04050405]  # Lane 2, 18, or 34 and 3, 19, or 35 Equalization Control
        ]

swdspxcfg = [] # nothing to subtract
awdspxcfg = [ # Program long cable receiver parameters
        [0x204,  0x00FFFFFF], # Electrical Idle detect mask
        [0xBE8,  0x00000800], # Phy Port Chicken Bits 1
        [0x8BE8, 0x00000800], # Phy Port Chicken Bits 1
        [0xBD8,  0xCE3F0000], # Equalization control
        [0x8BD8, 0xCE3F0000], # Equalization control
        [0xBFC,  0x008AEE60], # AHB Access Control
        [0xBFC,  0x00AAEE60], # AHB Access Control
        [0xBFC,  0x00CAEE60], # AHB Access Control
        [0xBFC,  0x00EAEE60], # AHB Access Control
        [0x8BFC, 0x00CAEE60], # AHB Access Control
        [0x8BFC, 0x00EAEE60], # AHB Access Control
        [0xBFC,  0x008AED60], # AHB Access Control
        [0xBFC,  0x00AAED60], # AHB Access Control
        [0xBFC,  0x00CAED60], # AHB Access Control
        [0xBFC,  0x00EAED60], # AHB Access Control
        [0x8BFC, 0x00CAED60], # AHB Access Control
        [0x8BFC, 0x00EAED60], # AHB Access Control
        [0xBFC,  0x008AA340], # AHB Access Control
        [0xBFC,  0x00AAA340], # AHB Access Control
        [0xA118, 0x04050405], # Lane 0, 16, or 32 and 1, 17, or 33 Equalization Control
        [0xA11C, 0x04050405], # Lane 2, 18, or 34 and 3, 19, or 35 Equalization Control
        [0xB118, 0x04050405], # Lane 0, 16, or 32 and 1, 17, or 33 Equalization Control
        [0xB11C, 0x04050405], # Lane 2, 18, or 34 and 3, 19, or 35 Equalization Control
        [0x1FBC, 0x00FF9030], # Port 1  Sailboat 0, mask uncorrectable errors, SPR184867
        [0xAFBC, 0x00FF9030], # Port 10 Sailboat 1, mask uncorrectable errors, SPR184867
        ]

############################################################################
# Config eeprom scrubbers by part type.
def scrub9656(instr, raw):
	""" Plx9656 config eeprom scrubber.
	Disable IO space setup, Disable LocalSpace1 (BAR3) mapping. """
	
	print ("   Dmd9656 eep update: ")
	plxReg = TesterBus.Register()
	plxReg.setRegisterBus(instr.getRegisterBus("Plx9656"))
	dmod = instr.getModule("DMDbus")
	did = dmod.rawEeprom("Id")
	odata = did.read(0,32)
	elock = plxReg.read(0xc)
	print ("    Orig  :", phex(odata, 8, 8, "            "))
	needed  = (odata[8] & 0x100) != 0
	needed |= odata[18] != 0
	needed |= odata[19] != 0

	bar2exp = odata[5]
	if((odata[5] & 0xFFFFFFF0) == 0xff000000): # for 16M bar2 space (DD1096 / HDVI)
		if raw or dmdSys: bar2exp = 0xff000000 # Raw / D10 mode restore to native 32bit non-prefetchable
		else:   bar2exp = 0xff000008 # Set to 32bit prefetchable for separate mapping

	b2dif = (odata[5] ^ bar2exp) & 0xffffffff
	needed |= (b2dif != 0)

	pmdif = (odata[23] & 0xffff0000)
	needed |= (pmdif != 0x7e020000)
	needed |= (odata[24] != 0)

	status = 0

	if not fixit:
		if needed:
			print ("    ** Update skipped but needed **")
			status = NeedsUpdate

	elif needed:
		if (elock & 0xff0000) != 0: # Enable access to all memory
			plxReg.write(0xc, elock & 0xff00ffff)

		if (b2dif != 0):
			did.write( 5,[bar2exp]) # Set BAR2 to expected mapping mode
		if (pmdif != 0x7e020000):
			did.write(23,[0x7e020000]) # SPR 149496. Set PM capabilities reg version to a valid value
		if (odata[24] != 0):
			did.write(24,[0]) # Set PMCDATA and SELECT to 0

		did.write( 8,[0x300400])  # Disable bar1 IO space mapping
		did.write(18,[0,0])		  # Disable bar3 IO space mapping

		if (elock & 0xff0000) != 0:
			plxReg.write(0xc, elock)

		ndata = did.read(0,32)
		print ("    Update:", phex(ndata, 8, 8, "            "))
		status = DidUpdate
	
	else: print ("    ++9656 cfg ok, no update needed ")
	print()
	return status
	
################################################
def printRegTbl(name, rtbl):
	if not dlog: return
	str = ""
	for x in rtbl:
		str += " "+phex(x[0])+"="+phex(x[1])
	print (name + str)


################################################
def readPlxCfg(cfgEep, code, transAddr):
	regTbl = []
	arr = cfgEep.read(0,1)  # read first 32bit word value.
	if ((arr[0] & 0xffff) == code):
		bytes = (arr[0] >> 16) & 0xffff
		if (bytes % 6) == 0:	# Must be multiple of 6 bytes to be valid.
			words = int((bytes + 3) / 4)
			arr.extend(cfgEep.read(1,words)) # read register values

	print ("    Orig  :", phex(arr, 2, 16, "            "))

	regTbl = []
	dmod=0  # DataMode: 0= LoWord/Addr:NextAddr/UpWord
	idx =1   #           1= Addr/PrevDa:RegData
	while idx+1 < len(arr):
		if (dmod == 0):
			addr  = arr[idx] & 0xffff
			data  = (arr[idx] >> 16) & 0xffff
			data |= (arr[idx+1] & 0xffff) << 16
		else:
			addr  = (arr[idx] >> 16) & 0xffff
			data  =  arr[idx+1]
			idx += 1
		dmod ^= 1
		idx += 1
		regTbl.append([transAddr(addr),data&0xFFFFFFFF]) # AND with 0xFFFFFFFF to avoid sign extension

	if len(regTbl): (printRegTbl("      Regs:", regTbl))
	return regTbl

def writePlxCfg(regTbl, code, cfgEep, flen, transAddr):
	arr  = [ -1 ]
	dmod = 0
	idx  = 1
	for reg in regTbl:
		addr = transAddr(reg[0]) & 0xffff
		if (dmod == 0):
			arr.append(addr | ((reg[1] & 0xffff) << 16))
			arr.append((reg[1] >> 16) & 0xffff)
		else:
			arr[idx] |= (addr << 16)
			arr.append(reg[1])
			idx += 1
		dmod ^= 1
		idx  += 1

	while len(arr) < flen:
		arr.append(-1)

	if len(regTbl): arr[0] = ((len(regTbl)*6)<<16) | code

	cfgEep.write(0,arr)
	print ("    Update:", phex(arr, 2, 16))


def subRegs(regTbl, subReg):
	rm = []
	for i in range(len(regTbl)):
		for j in range(len(subReg)):
			if (regTbl[i][0] == subReg[j][0]):
				rm.append(i)
				break
	rm.reverse()
	for i in rm: regTbl.pop(i)
	return regTbl

def addRegs(regTbl, addReg):
	mIdx = []
	for i in range(len(regTbl)):
		for j in range(len(addReg)):
			if ((regTbl[i][0] == addReg[j][0]) and 
				(regTbl[i][1] == addReg[j][1])):
				mIdx.append([i,j])
				break

	if (len(mIdx) == len(addReg)):
		return regTbl					# No change, registers match

	regTbl = subRegs(regTbl, addReg)	# Subtract registers incase order/data changes.
	regTbl.extend(addReg)				# Add new registers in.
	return regTbl

def diffRegs(regTbl, origTbl):
	if (len(regTbl) != len(origTbl)):
		return 1  # Update needed, diff sizes.

	for i in range(len(regTbl)):
                if ((regTbl[i][0] != origTbl[i][0])
                    or (regTbl[i][1] != origTbl[i][1])):
                        return 1 # Table diff, update Needed

	return 0


################################################
def trans8112EepToReg(addr):
	return addr

def trans8112RegToEep(addr):
	return addr

def scrub8112(cfgEep, addReg, subReg):
	""" Plx8112 config Eeprom updater: 
	Sub regTable contents from cfgEeprom contents.
	Add regTable contents (and order) to cfgEeprom contents.
	"""

	print ("   "+cfgEep.getName()+" update: ")
	regTbl = readPlxCfg(cfgEep, 0x015a, trans8112EepToReg)
	updTbl = []  # Make update copy.
	updTbl.extend(regTbl)

	if (len(subReg)): updTbl = subRegs(updTbl, subReg)
	if (len(addReg)): updTbl = addRegs(updTbl, addReg)

	needed = diffRegs(updTbl, regTbl)
	status = 0
	if not fixit:
		if needed:
			print ("    ** Update skipped but needed **")
			status = NeedsUpdate

	elif needed:

		writePlxCfg(updTbl, 0x015a, cfgEep, (len(regTbl)*6+7)/4, trans8112RegToEep)
		status = DidUpdate
	
	else: print ("    ++8112 cfg ok, no update needed ")
	if needed: printRegTbl("      Need:", updTbl)
	print()
	return status


################################################
def trans8664EepToReg(addr):
	return ((addr & 0xfff) << 2) | ((addr & 0xe000) << 1)

def trans8664RegToEep(addr):
	return ((addr & 0x3ffc) >> 2) | ((addr & 0x1c000) >> 1)

def trans8724EepToReg(addr):
	return ((addr & 0x3ff) << 2) | ((addr & 0x3c00) << 2)

def trans8724RegToEep(addr):
	return ((addr & 0xffc) >> 2) | ((addr & 0xf000) >> 2)

def scrub8664(cfgEep, addReg, subReg):
	""" Plx8664/Plx8734 config Eeprom updater: 
	Sub regTable contents (and order) from cfgEeprom contents.
	Add regTable contents (and order) to   cfgEeprom contents.
	"""

	print ("   "+cfgEep.getName()+" eep update: ")
	regTbl = readPlxCfg(cfgEep, 0x005a, trans8664EepToReg)
	updTbl = []  # Make update copy.
	updTbl.extend(regTbl)

	if (len(subReg)): updTbl = subRegs(updTbl, subReg)
	if (len(addReg)): updTbl = addRegs(updTbl, addReg)

	needed = diffRegs(updTbl, regTbl)
	status = 0
	if not fixit:
		if needed:
			print ("    ** Update skipped but needed **")
			status = NeedsUpdate

	elif needed:

		writePlxCfg(updTbl, 0x005a, cfgEep, (len(regTbl)*6+7)/4, trans8664RegToEep)
		status = DidUpdate
	
	else: print ("    ++8664 cfg ok, no update needed ")
	if needed: printRegTbl("      Need:", updTbl)
	print()
	return status

##################################################
def trans8604EepToReg(addr):
	return ((addr & 0x1fff) << 2)

def trans8604RegToEep(addr):
	return ((addr & 0x7ffc) >> 2)

def scrub8604(cfgEep, addReg, subReg):
	""" Plx8604 config Eeprom updater: 
	Sub regTable contents (and order) from cfgEeprom contents.
	Add regTable contents (and order) to   cfgEeprom contents.
	"""

	print ("   "+cfgEep.getName()+" eep update: ")
	regTbl = readPlxCfg(cfgEep, 0x005a, trans8604EepToReg)
	updTbl = []  # Make update copy.
	updTbl.extend(regTbl)
    
	if (len(subReg)): updTbl = subRegs(updTbl, subReg)
	if (len(addReg)): updTbl = addRegs(updTbl, addReg)

	if (len(updTbl) and updTbl[0][0] != a8604first[0][0]):
		tmpTbl = updTbl
		updTbl = []
		updTbl.extend(a8604first) # Assure first items are always first.
		updTbl.extend(tmpTbl)
	elif (len(updTbl) == len(a8604first)): # only entry is the DebugControl.  Remove it.
		updTbl = []

	needed = diffRegs(updTbl, regTbl)
	status = 0
	if not fixit:
		if needed:
			print ("    ** Update skipped but needed **")
			status = NeedsUpdate

	elif needed:

		writePlxCfg(updTbl, 0x005a, cfgEep, (len(regTbl)*6+7)/4, trans8604RegToEep)
		status = DidUpdate
	
	else: print ("    ++8604 cfg ok, no update needed ")
	if needed: printRegTbl("      Need:", updTbl)
	print()
	return status

##################################################
def scrubwdsp(cfgEep, addReg, subReg):
	""" Plx8724 config Eeprom updater: 
	Sub regTable contents (and order) from cfgEeprom contents.
	Add regTable contents (and order) to   cfgEeprom contents.
	"""

	print ("   "+cfgEep.getName()+" eep update: ")
	regTbl = readPlxCfg(cfgEep, 0x005a, trans8724EepToReg)
	updTbl = []  # Make update copy.
	updTbl.extend(regTbl)

	if (len(subReg)): updTbl = subRegs(updTbl, subReg)
	if (len(addReg)): updTbl = addRegs(updTbl, addReg)
	needed = diffRegs(updTbl, regTbl)
	status = 0
	if not fixit:
		if needed:
			print ("    ** Update skipped but needed **")
			status = NeedsUpdate

	elif needed:

		writePlxCfg(updTbl, 0x005a, cfgEep, (len(regTbl)*6+7)/4, trans8724RegToEep)
		status = DidUpdate
	
	else: print ("    ++8724 cfg ok, no update needed ")
	if needed:
		printRegTbl("      Need:", updTbl)
	print()
	return status

################################################
def scrubAtlas4(cfgEep, binFile):
        print ("Found Atlas 4 configuration file", binFile)
        mm = np.memmap(binFile, np.uint8, 'r') #, shape=(1000, 64))
        elist = mm.tolist()
        hwSig = [0xc4, 0x3d, 0x10, 0xc0]
        if elist[:4] != hwSig:
                print ("Atlas 4 configuration file has incorrect hardware signature. Expected ", hwSig, ", found ",elist[:4])
                return 0

        chkSum = (mm.sum(None,np.uint8)+0xa5)%256
        if chkSum != 0:
                print ("Atlas 4 configuration file has incorrect checksum. Expected 0, got", chkSum)
                return 0
        clist = cfgEep.readBytes((sbr*0x40000)+0x400, len(mm))
        if clist[:4] != hwSig:
                print ("Config EEPROM has incorrect HW signature.")
        if clist == elist:
                status = 0 # file and contents match, no update needed
        elif fixit:
                wlist = [0xff for x in range(1024)] # Must fill in the first 0x400 bytes since SBR starts at offset 0x400, but we only support erase at 64K sector boundary
                wlist.extend(elist)
                cfgEep.writeBytes((sbr*0x40000),wlist) # Each alternate SBR starts at offset 0x40000. Up to 4 alternate SBR's may be loaded
                status = PwrUpdate
        else:
                print ("Config EEPROM contents do not match Atlas 4 configuration file.")
                print ("    ** Update skipped but needed **")
                status = NeedsUpdate
        return status

################################################
def checkSlot(rsrc):
	instr = rsrc.getInstrument()

	modList = instr.listModules()
	busList = instr.listRegisterBuss()

	print (" Instrument check ", instr.getIndexName(), instr.getName())
	state = 0
	if "DMDbus" in modList:
		state |= scrub9656(instr, rawTop)

	if "CPId" in modList:
		state |= scrub8112(instr.getModule("CPId").rawEeprom("Cfg8112"),aDMD8112cfg,sDMD8112cfg)

	if "PlxIma" in busList and instr.getName() == "PHX_THCTL3":
		if AtlasFile == "" or  not os.path.exists(AtlasFile):
			print ("Cannot find Atlas SBR image file, "+AtlasFile+", skipping.")
		else:
			cfgEep = instr.getEeprom("PlxImaConfig")
			state |= scrubAtlas4(cfgEep, AtlasFile)

	if "PlxIma" in busList and "VTMC" in modList: # This is a DxV
		print (" Setting VTMC - PCIe fabric for Gen 2/3.")
		imaAdd = []
		imaSub = []
		if (gen3): imaSub.extend(imaGen2) # Subtract Gen2 setting, default/train to Gen3
		else:      imaAdd.extend(imaGen2) # Add Gen2 setting, default/train to Gen2
		state |= scrub8664(instr.getEeprom("PlxImaConfig"),imaAdd,imaSub)

	if "PlxSpi" in busList:
		state |= scrub8112(instr.getEeprom("PlxSpiConfig"),aTHC8112cfg,sTHC8112cfg)

	if "Plx8604" in busList:
		icpiAdd = []
		icpiSub = []
		if (gen2): icpiSub.extend(icpiGen1) # Note this will conflict with U4.X version, requires manual merge. Use this version
		else:      icpiAdd.extend(icpiGen1)
		if "Tuxedo" in modList:
			icpiSub.extend(a8604up) # Tuxedo remove prior setup stuffs meant for ICPI instruments.
			if   (tuxNoUsb): icpiAdd.extend(tuxNP5)
			elif (tuxAdUsb): icpiSub.extend(tuxNP5)
		else: # For ICPI instruments set default 8604 state.  Port4 / 5 gen1 speed.
			icpiAdd.extend(a8604up)
			icpiSub.extend(s8604up)
		state |= scrub8604(instr.getEeprom("PlxConfig"),icpiAdd,icpiSub)

	if "PlxUp" in busList: # Must be original THCTL with 3 8664 switches.
		cpiFpgaRev= instr.getModule("CPIn").getFpga("CPIn").getDesignRev()
		fabricMod = instr.getModule("PciFabric")
		instrId   = instr.getInstrId()
		partNum   = instrId.getPartNum()

		if 'getRev' in dir(fabricMod): kernelRev = fabricMod.getRev() # U3.0 support
		else: kernelRev = fabricMod.getVRev() #U3.1 and later support

		if 'getFullRev' in dir(instrId): fullRev = instrId.getFullRev() # U3.0 support
		else: fullRev = instrId.getFullVRev() #U3.1 and later support

		noFpga  = (cpiFpgaRev & 0xff0000) < 0x010000;
		if ((cpiFpgaRev & 0xff0000) == 0x010000): # If Major Rev1, check other sections.
			noFpga |= (cpiFpgaRev & 0x00ff00) < 0x000200;
			if ((cpiFpgaRev & 0x00ff00) == 0x000200): # If Minor Rev2, check rev also.
				noFpga |= (cpiFpgaRev & 0x0000ff) < 0x00000c;

		kerRTbl = kernelRev.split('.')
		if len(kerRTbl) != 3: noKern  = 1
		else:
			noKern  = int(kerRTbl[0]) < 1
			if ((kerRTbl[0]) == 1):
				noKern |= int(kerRTbl[1]) < 2
				if ((kerRTbl[1]) == 2):
					noKern |= int(kerRTbl[2]) < 2

		partId = partNum.split('-')
		if (len(partId) < 2):
			partId = ("XXX","XXXX")

		brdRev = fullRev.split('.')
		if (len(brdRev) != 2):
			brdRev = ("00","AA")

		minRev = 0
		if (partId[0] == "979"):
			minRev = ("01","GA") # rev ranges for top-level 979 id
			maxRev = "09" # Non-big system mode for Centos 7 for rev >= 10
		if (partId[0] == "974"):
			minRev = ("01","IA") # rev ranges for brd-level 974 id
			maxRev = "09" # Non-big system mode for Centos 7 for rev >= 10
		
		if not minRev: noBrd = 0
		else: noBrd = ((brdRev[0] < minRev[0]) or (brdRev[0] > maxRev) or \
				       (((brdRev[0] == minRev[0]) and (brdRev[1] < minRev[1]))) or \
				       (((brdRev[0] > maxRev))))

		noHide  = noFpga | noKern | noBrd
		noHide |= rawTop
		revStr  = "Kernel="+kernelRev
		if (noKern): revStr += "<1.2.2**"
		revStr += "  CPIn="+phex(cpiFpgaRev)
		if (noFpga): revStr += "<01020c**"
		revStr += "  ThctlBrd="+partNum+"-"+fullRev
		if not minRev: revStr += " ** Bad PartNum **"
		elif (noBrd):     revStr += " not within "+minRev[0]+"."+minRev[1]+","+maxRev+".??**"
		
		if gen3: print (" Ignoring -cpug3 for DMDx THCTL - not supported.")

		if noHide:
			print (" Setting THCTL - PCIe fabric for BIOS enumeration,", revStr)
			imaAdd = []
			imaSub = []
			imaAdd.extend(s8664ima)
			imaSub.extend(a8664ima)
			if (gen2): imaSub.extend(imaGen1) # Subtract Gen1 setting, default/train to Gen2
			else:      imaAdd.extend(imaGen1)
			if (addAnalyzer): imaAdd.extend(aanalyzer)
			if (subAnalyzer): imaSub.extend(aanalyzer)
			state |= scrub8664(instr.getEeprom("PlxUpConfig"),s8664up,a8664up)
			state |= scrub8664(instr.getEeprom("PlxImaConfig"),imaAdd,imaSub)

		else:
			print (" Setting THCTL - PCIe fabric for Kernel enumeration,", revStr)
			imaAdd = []
			imaSub = []
			imaAdd.extend(a8664ima)
			imaSub.extend(s8664ima)
			if (gen2): imaSub.extend(imaGen1) # Subtract Gen1 setting, default/train to Gen2
			else:      imaAdd.extend(imaGen1)
			if (addAnalyzer): imaAdd.extend(aanalyzer)
			if (subAnalyzer): imaSub.extend(aanalyzer)
			state |= scrub8664(instr.getEeprom("PlxUpConfig"),a8664up,s8664up)
			state |= scrub8664(instr.getEeprom("PlxImaConfig"),imaAdd,imaSub)

	if instr.getName()[:8] == "WDSP":
		state |= scrubwdsp(instr.getEeprom("PlxConfig"), awdspcfg, swdspcfg)

	if instr.getName()[:8] == "PHX_WDSP":
		cfgAdd = []
		cfgSub = []
		cfgAdd.extend(awdspxcfg)
		cfgSub.extend(swdspxcfg)
		if wdspgen3 == 1: cfgSub.extend(imaGen2) # SPR191161.
		else:             cfgAdd.extend(imaGen2) # SPR191161.
		state |= scrubwdsp(instr.getEeprom("PlxConfig"), cfgAdd, cfgSub)

	return state


################################################
# MAIN:

scanState = 0
if (slot >= 0):
	scanState |= checkSlot(TesterBus.Resource("Slot"+str(slot)))
else:
	allSlots = TesterBus.Resource("AllSystemResources")
	slotItr = allSlots.getSlotRsrcIter()
	while not slotItr.atEnd():
		scanState |= checkSlot(slotItr.getResource())
		next(slotItr)

print()
print ("=== "+ScrubRev + " ===")
print()

if scanState & NeedsUpdate:
	print ("**********************")
	print ("  Config update needed")
	print ("**********************")

if scanState & DidUpdate:
	print ("***********************************************************")
	print ("  Boot Config updated.  CPU Reboot required to take effect.")
	print ("***********************************************************")

if scanState & PwrUpdate:
	print ("***********************************************************")
	print ("  Boot Config updated.  Testhead power cycle and CPU Reboot required to take effect.")
	print ("***********************************************************")

if not scanState:
	print ("++ no updates required")

print()
################################################
## TestHarness::
class StubEep:
	"""Stub Eeprom for testing"""

	def __init__(self, name, size, itbl=[]):
		"""Init with name, size, initial values"""
		self._nam = name
		self._siz = size
		self._arr = itbl

	def getName(self):
		return self._nam

	def getPath(self):
		return ""

	def getSize(self):
		return self._siz

	def write(self, addr, arr):
		need = addr + len(arr)
		if (need > self._siz): return
		if (need > len(self._arr)):
			while len(self._arr) < need: self._arr.append(0)
		for x in arr:
			self._arr[addr] = x
			addr += 1

	def read(self, addr, num):
		need = addr + num
		if (need > self._siz): return
		arr = []
		for i in range(num):
			if addr >= len(self._arr): arr.append(-1)
			else: arr.append(self._arr[addr])
			addr += 1
		return arr

def testHarness():
	t8112 = StubEep("CPId-8112",    512, [0x6005a,0x1000,0x33])
	i8664 = StubEep("PlxImaConfig", 512, [0x1e005a,0x1000d9,0xe00000,0x100010,0x0000e1,0xd60001,0x3,0x10026,0x0])
	u8664 = StubEep("PlxUpConfig",  512, [0x18005a,0x1000d9,0xe00000,0x1c0000,0xff00e1,0xd60003,0x3])

	state = 0
	state |= scrub8112(t8112,a8112cfg,s8112cfg)
	state |= scrub8664(u8664,a8664up,s8664up)
	state |= scrub8664(i8664,a8664ima,s8664ima)

#testHarness()
