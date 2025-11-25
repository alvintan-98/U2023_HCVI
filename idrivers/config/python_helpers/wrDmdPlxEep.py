#!/usr/bin/python3
import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

wrImage = 0
slot = -1
ucfn = ""

clrImg = [ -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1,
		   -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1, 
		   -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1, -1,-1,-1,-1 ]

dpnImg = [0x54501830, 0x120000ba, 0x100,      0,          0,          0xff000000, 1,          0x120000c,
		  0x300400,   0,          0,          0xfb030043, 0xff000000, 0x50000000, 0x40000000, 3,
		  0,          0x54501830, 0,          0,          0x143,      0x4c06,     0,          0x7e020000,
		  0,          -1,         -1,         -1,         -1,         -1,         -1,         -1,
          0x2d303030, 0x30303030, 0x6130302d, 0x31302d61, 0x30303030, 0x30303030, 0x3030,      0,
		  5,          1,          0,          -1,         -1,         -1,         -1,         -1]

d16Img = [0x54541830, 0x120000ba, 0x100,      0,          0,          0xffe00000, 1,          0x120000c,
		  0x300400,   0,          0,          0xfb030043, 0xff000000, 0x50000000, 0x40000000, 3,
		  0,          0x54541830, 0,          0,          0x143,      0x4c06,     0,          0x7e020000,
		  0,          -1,         -1,         -1,         -1,         -1,         -1,         -1,
          0x2d303030, 0x30303030, 0x6130302d, 0x31302d61, 0x30303030, 0x30303030, 0x3030,      0,
          2,          1,          0,          -1,         -1,         -1,         -1,         -1]

v16Img = [0x71091830, 0x120000ad, 0x100,      0,          0,          0xffc00000, 1,          0x120000c,
		  0x300400,   0,          0,          0xfb030043, 0xff000000, 0x50000000, 0x40000000, 3,
		  0,          0x71091830, 0,          0,          0x143,      0x4c06,     0,          0x7e020000,
		  0,          -1,         -1,         -1,         -1,         -1,         -1,         -1,
          0x2d303030, 0x30303030, 0x6130302d, 0x31302d61, 0x30303030, 0x30303030, 0x3030,      0,
          0xa,        1,          0,          -1,         -1,         -1,         -1,         -1]

hdvImg = [0x76421830, 0x120000ba, 0x100,      0,          0,          0xff000000, 1,          0x120000c,
		  0x300400,   0,          0,          0xfb030043, 0xff000000, 0x50000000, 0x40000000, 3,
		  0,          0x76421830, 0,          0,          0x143,      0x4c06,     0,          0x7e020000,
		  0,          -1,         -1,         -1,         -1,         -1,         -1,         -1,
          0x2d303030, 0x30303030, 0x6130302d, 0x31302d61, 0x30303030, 0x30303030, 0x3030,      0,
          14,         1,          5,          -1,         -1,         -1,         -1,         -1]

mltImg = [0x71191830, 0x120000ad, 0x100,      0,          0,          0xffc00000, 1,          0x120000c,
		  0x300400,   0,          0,          0xfb030043, 0xff000000, 0x50000000, 0x40000000, 3,
		  0,          0x71191830, 0,          0,          0x143,      0x4c06,     0,          0x7e020000,
		  0,          -1,         -1,         -1,         -1,         -1,         -1,         -1,
          0x2d303030, 0x30303030, 0x6130302d, 0x31302d61, 0x30303030, 0x30303030, 0x3030,      0,
          13,         1,          0,          -1,         -1,         -1,         -1,         -1]

dbuImg = [0x70451830, 0x120000ba, 0x100,      0,          0,          0xffe00000, 1,          0x120000c,
		  0x300400,   0,          0,          0xfb0300c3, 0xff000000, 0x50000000, 0x40000000, 3,
		  0,          0x70451830, -1,         0x20000001, 0x143,      0x4c06,     0,          0x7e020000,
		  -1          -1,         -1,         -1,         -1,         -1,         -1,         -1,
          0x2d303030, 0x30303030, 0x6130302d, 0x31302d61, 0x30303030, 0x30303030, 0x3030,      0,
          5,          1,          0,          -1,         -1,         -1,         -1,         -1]

#--------------------------------------------------------------------------------------
usage = """wrDmdPlxEep:  Writes Diamond PLX 9565 Configuration eeprom.

Optional Parameters:
	-slot=n  : Slot to update, default = -1 (do / scan all slots)
	-ucfg=n  : Name of unconfiged module to update.
	-dowr=x  : image to write (only valid if slot or ucfg given), x= clear, dibu, dpin, dps16, hdvi, mult, vis16
"""

def processMyArgs():
	global slot
	global ucfn
	global wrImage
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): 
			slot = int(asplit[1])
			ucfn = "" # clear ucfn name
			dowr = -1 # Slot select clears update mark
		elif (cmd == "-ucfg"): 
			ucfn = asplit[1]
			slot = -1
			dowr = -1 # Ucfg select clears update mark
		elif (cmd == "-dowr"): 
			if (slot >= 0) or (len(ucfn) != 0):
				if   (asplit[1] == "clear"): wrImage = clrImg
				elif (asplit[1] == "dibu"):  wrImage = dbuImg
				elif (asplit[1] == "dpin"):  wrImage = dpnImg
				elif (asplit[1] == "dps16"): wrImage = d16Img
				elif (asplit[1] == "hdvi"):  wrImage = hdvImg
				elif (asplit[1] == "mult"):  wrImage = mltImg
				elif (asplit[1] == "vis16"): wrImage = v16Img
				else: err = 1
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
reg = TesterBus.Register()

def checkSlot(rsrc):
	instr = rsrc.getInstrument()
	if "DMDbus" in instr.listModules():
		dmod   = instr.getModule("DMDbus")
		cfgEep = dmod.rawEeprom('Id')
		reg.setRegisterBus(instr.getRegisterBus("Plx9656"))

		print("Slot["+str(instr.getSlotId())+"]:", instr.getName(), "SN:", instr.getInstrId().getSerialNum(), "Prot=", phex(reg.read(0xc)))
		print(phex(cfgEep.read(0,48),8,16))
		print()

		if (wrImage):
			reg.write(0xc,0x500)
			print(phex(reg.read(0xc)))
			cfgEep.write(0, wrImage)
			print(phex(reg.read(0xc)))
			reg.write(0xc,0x300500)
			print(phex(reg.read(0xc)))

def ucfg(dmod, mname):
	if "Id" in dmod.listEeproms():
		cfgEep = dmod.rawEeprom('Id')

		print("Unconfig:", dmod.getName(), " NameID:", mname)
		print(phex(cfgEep.read(0,48),8,16))
		print()
		if (wrImage):
			cfgEep.write(0, wrImage)

################################################
# MAIN:

if (slot >= 0): rsrc = TesterBus.Resource("Slot"+str(slot))
else:           rsrc = TesterBus.Resource("AllSystemResources")

sitr = rsrc.getSlotRsrcIter()

print()
if (not wrImage) or (len(ucfn) == 0):
	while not sitr.atEnd():
		checkSlot(sitr.getResource())
		next(sitr)

if (not wrImage) or (len(ucfn) > 0):
	cfgCap=TesterBus.CAP.CapArea("InstrGeneric.Configurator")	
	for cfg in cfgCap.getSarray("Name",0,0):
		cfgCap.setS("Name",cfg)
		for i in range(cfgCap.getI("UnConfiged")):
			uname = cfg + str(i)
			cfgCap.setI("UnConfiged",i)
			umod = InstrGeneric.InstrumentModule(cfgCap.getArea("Module"))
			if (len(ucfn) == 0) or (ucfn == uname):
				ucfg(umod, uname)
