#!/usr/bin/python3
import os, sys

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

slist = '0'
ibus = "CpiB2"
idev = 0

#--------------------------------------------------------------------------------------
usage = """ReadPMon Status:

Reads and clears the latched fault status of a Maxim 16048 I2C-Power Monitor device.

Optional Parameters:
	-slot=n         : Slot/list / InstrType to interigate, default = 0
	-bus=<busname>  : I2c bus name, default = 'CpiB2'
	-dev=<i2cdev>   : I2c device num, default is to scan for 0xA0,0xA4,0xA8,0xAC
"""

def processMyArgs():
	global clrLatch
	global slist
	global ibus
	global idev
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) != 2): err = 1
		elif (cmd == "-slot"): slist = asplit[1]
		elif (cmd == "-bus"): ibus = asplit[1]
		elif (cmd == "-dev"): idev = int(asplit[1],0)
		elif (cmd == "-caphost"): pass # CAP picks this up.
		elif (cmd == "-capport"): pass # CAP picks this up.
		else: err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print (usage)
	sys.exit()

import time
import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

def dispMon(id, mon, err, adc):
	estr=""
	if (mon[1] > mon[2]):
		if (err > mon[1]): estr = "**POV"
		if (err < mon[2]): estr = "**PUV"
	sid = "Mon"
	if id < 10: sid += " "
	sid += str(id)
	print (sid, phex(mon[0:3],4), phex(adc,4), phex(err,4), estr)

def readPwrMon(instr, bus, dev):
    ####  Power monitor look like an eeprom except address 
    ####   codes 0x94-0x9B act as command to change access mode
	cmdI2c = instr.getI2cBus(bus)  # Used to write commands.
	cmdI2c.selectGpio(dev)   # 
	
	eepI2c = instr.getI2cBus(bus)
	eepI2c.selectEeprom(dev,0) # 1 byte address eeprom at 0xa0
	
	cmdI2c.writeGpio(0x98) # Enable  Extended Access.
	cmdI2c.writeGpio(0x9B) # Disable Eeprom Access.
	
	cmdI2c.writeGpio(0x00) # Set Extended address 0, Adc 1-8
	adc_1 = eepI2c.readEeprom(0x95, 0x11) # Do block read of 16 bytes + count
	cmdI2c.writeGpio(0x10) # Set Extended address 0x10, Adc 9-12 + fail
	adc_9 = eepI2c.readEeprom(0x95, 0x0f) # Do block read of 14 bytes + count
	
	cmdI2c.writeGpio(0x99) # Disable Extended Access.
	cmdI2c.writeGpio(0x9A) # Enable  Eeprom Access.
	
	cmdI2c.writeGpio(0x00) # Set Eeprom address 0x00, errLatch data.
	errLatch = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count
	
	cmdI2c.writeGpio(0x0f) # Set Eeprom address 0x0f, Adc range settings.
	adcCfg   = eepI2c.readEeprom(0x95, 0x11) # Do block read of 16 bytes + count
	
	cmdI2c.writeGpio(0x23) # Set Eeprom address 0x23, Mon1-5 cfg
	mon1Cfg  = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count
	cmdI2c.writeGpio(0x32) # Set Eeprom address 0x23, Mon6-10 cfg
	mon6Cfg  = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count
	cmdI2c.writeGpio(0x41) # Set Eeprom address 0x23, Mon6-10 cfg
	mon11Cfg  = eepI2c.readEeprom(0x95, 0x10) # Do block read of 15 bytes + count
	
	fltSave = mon11Cfg[7:]
	
	cmdI2c.writeGpio(0x9B) # Disable Eeprom Access.
	
	usrId  = eepI2c.readEeprom(0x5c, 1)
	cfgLck = eepI2c.readEeprom(0x5d, 1)
	
	if (cfgLck[0] & 2):
		eepI2c.writeEeprom(0x5d, [2]) # clear the latched bit to enable capture on next fault.
	
	cfgLck1 = eepI2c.readEeprom(0x5d, 1)
	
	print ("PwrMon info: I2c["+bus+":"+str(dev)+"] Id=", phex(usrId[0]), " CfgFlgs=", phex(cfgLck[0]), phex(cfgLck1[0]))
	
	print (" Errlatch: ", phex(errLatch, 2, 16))
	print (" FaultSav: ", phex(fltSave, 2, 16))
	
	print (" ADC1:", phex(adc_1, 2, 17))
	print (" ADC9:", phex(adc_9, 2, 17))
	
	print (" ADCCfg:", phex(adcCfg, 2, 17))
	
	print (" Mon01Cfg:", phex(mon1Cfg, 2, 16))
	print (" Mon06Cfg:", phex(mon6Cfg, 2, 16))
	print (" Mon11Cfg:", phex(mon11Cfg, 2, 16))
	
    #cmdI2c.writeGpio(0x97) # Trigger eeprom fault save.
	
	mon8puv = 0xcd #original value for P2v5 lower voltage == 2.23V
    #mon8puv = 0xd4 # tight value == 2.35v
    #eepI2c.writeEeprom(0x3a, [mon8puv]) # Set p2v5 PUV value.
	
	print()
	print ("MonId       HLim LLim CurV ErrV")
	dispMon(1,  mon1Cfg[1:],  errLatch[4],  adc_1[1])
	dispMon(2,  mon1Cfg[4:],  errLatch[5],  adc_1[3])
	dispMon(3,  mon1Cfg[7:],  errLatch[6],  adc_1[5])
	dispMon(4,  mon1Cfg[10:], errLatch[7],  adc_1[7])
	dispMon(5,  mon1Cfg[13:], errLatch[8],  adc_1[9])
	dispMon(6,  mon6Cfg[1:],  errLatch[9],  adc_1[11])
	dispMon(7,  mon6Cfg[4:],  errLatch[10], adc_1[13])
	dispMon(8,  mon6Cfg[7:],  errLatch[11], adc_1[15])
	dispMon(9,  mon6Cfg[10:], errLatch[12], adc_9[1])
	dispMon(10, mon6Cfg[13:], errLatch[13], adc_9[3])
	dispMon(11, mon11Cfg[1:], errLatch[14], adc_9[5])
	dispMon(12, mon11Cfg[4:], errLatch[15], adc_9[7])
	print()

def scanPwrMon(instr):
	print ("=======================================================")
	print (instr.display())
	
	if idev:
		readPwrMon(instr, ibus, idev)

	else:
		busI2c = instr.getI2cBus(ibus)  # Used to write commands.
		devs = busI2c.getDevices()
		print ("  Available devices on bus:", ibus, " == ", devs)
		print()
		if (0xA0 in devs) and (0xA2 in devs): readPwrMon(instr, ibus, 0xA0)
		if (0xA4 in devs) and (0xA6 in devs): readPwrMon(instr, ibus, 0xA4)
		if (0xA8 in devs) and (0xAA in devs): readPwrMon(instr, ibus, 0xA8)
		if (0xAC in devs) and (0xAE in devs): readPwrMon(instr, ibus, 0xAC)

################################################
# MAIN:

for x in slist.split(','):
	if x.isdigit():
		rgrp = TesterBus.Resource("Slot"+x)
	else:
		rgrp = TesterBus.Resource(x)

	slotItr = rgrp.getSlotRsrcIter()
	while not slotItr.atEnd():
		scanPwrMon(slotItr.getInstrument())
		slotItr.next()
	
