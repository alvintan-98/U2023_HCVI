#!/usr/bin/python3
import os, sys, time, math

crc_name = ['Main Mini Bootloader CRC', 'Main Bootloader CRC', 'Backup Mini Bootloader CRC', 'Backup Bootloader CRC', 'Main AB Config CRC', 'Main Project CRC', 
			'Main Firmware CRC', 'Main Password CRC', 'Backup AB Config CRC', 'Backup Project CRC', 'Backup Firmware CRC', 'Backup Password CRC']

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

slist = '0'
ibus = "CpiB2"
verbose = 0

#--------------------------------------------------------------------------------------
usage = """ReadPMon Status:

Reads the blackbox status of a ADM 1266 I2C-Power Monitor device.

Optional Parameters:
	-slot=n         : Slot to read, default = 0
	-bus=<busname>  : I2c bus name, default = 'CpiB2'
	-verbose=n      : n = 1 for verbose, default = 0
"""

def processMyArgs():
	global clrLatch
	global slist
	global ibus
	global verbose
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
		elif (cmd == "-verbose"): verbose = asplit[1]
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

def printPwrMon(instr):
	print ("=======================================================")
	print (instr.display())
	
	busI2c = instr.getI2cBus(ibus)  # Used to write commands.
	devs = busI2c.getDevices()
	print ("  Available devices on bus:", ibus, " == ", devs)
	print()

	space = " "
	rtcLsb = 1.0/(32768*2) # 1/(2^16)
	count = 0
	addr = []
	for i in devs:
		if i == (0x80+(2*count)): # Find all power monitor devices
			addr.extend([hex(0x80+(2*count))])
			count += 1

	for i in range(0, len(addr)):
		addr[i] = int(addr[i],16)
		busI2c.writeRaw([int(addr[i]),0xe6],1,0) # Register 0xE6: BLACKBOX_INFORMATION
		busI2c.writeRaw([int(addr[i]+1)],1,0)
		blackboxInfoRead = phex(busI2c.readRaw(6,0,1))
		blackboxInfoData = blackboxInfoRead.split()
		print ("=======================================================")
		print ("Blackbox @ %s" % (hex(addr[i] >> 1)))
		print ("Latest Blackbox ID: %d" % (int(blackboxInfoData[3],16) << 8 | int(blackboxInfoData[2],16)))
		print ("Blackbox Last Record Logic Index: %d" % (int(blackboxInfoData[4],16)))
		print ("Blackbox Number of Records: %d" % (int(blackboxInfoData[5],16)))
		print()
		busI2c.writeRaw([int(addr[i]),0xed],1,0) # Register 0xED: STATUS_MFR_SPECIFIC_2 - for CRC faults
		busI2c.writeRaw([int(addr[i]+1)],1,0)
		crcRead = phex(busI2c.readRaw(17,0,1))
		crcData = crcRead.split()
		crcStatus = (int(crcData[1],16) + (int(crcData[2],16) << 8)) >> 4
		if crcStatus > 0:
			print("CRC failures:")
			for y in range (0, 12):
				if (((int(crcStatus) & int(math.pow(2,y))) >> int(y)) == 1):
					print(crc_name[y])
		else:
			print("All CRC passed in device ")
		if crcStatus > 0:
			print()

		for recordNum in range(32): #Iterate through all records available in the BlackBox
			busI2c.writeRaw([int(addr[i]),0xde,1,recordNum],1,0) # Register 0xDE: READ_BLACKBOX
			busI2c.writeRaw([int(addr[i]+1)],1,0)
			blackboxRead = phex(busI2c.readRaw(65,0,1))
			blackboxData = blackboxRead.split()
			blackboxRecordID = int(blackboxData[2],16) << 8 | int(blackboxData[1],16)
			blackboxCurrentState = int(blackboxData[8],16) << 8 | int(blackboxData[7],16)
			blackboxLastState = int(blackboxData[10],16) << 8 | int(blackboxData[9],16)
			if (blackboxRecordID == 65535 and blackboxCurrentState == 65535 and blackboxLastState == 65535): #This fields are 0xFFFF when they are empty/invalid and should be skipped
				print ("Blackbox Record in this Index is Empty or Invalid. Skipping.")
				continue
			print ("Blackbox Record ID: %d" % blackboxRecordID)
			print ("Blackbox Action Index: %d" % (int(blackboxData[4],16)))
			print ("Blackbox Rule Index: %d" % (int(blackboxData[5],16)))
			print ("Blackbox Current State: %d" % blackboxCurrentState)
			print ("Blackbox Last State: %d" % blackboxLastState)
			blackboxCounter = int(blackboxData[24],16) << 8 | int(blackboxData[23],16)
			blackboxTimeStamp = int(blackboxData[32],16) << 56 | int(blackboxData[31],16) << 48 | int(blackboxData[30],16) << 40 | int(blackboxData[29],16) << 32 | int(blackboxData[28],16) << 24 | int(blackboxData[27],16) << 16 | int(blackboxData[26],16) << 8 | int(blackboxData[25],16)
			blackboxUnixTime = (blackboxTimeStamp*rtcLsb)
			print ("Blackbox Powerup Counter: %d" % (blackboxCounter))
			from datetime import datetime
			print ("Blackbox UTC Write Time: %s" % (datetime.utcfromtimestamp(blackboxUnixTime).strftime('%Y-%m-%d %H:%M:%S'))) # Convert saved blackbox time to readable time)
			print()
			print ( "%15s %20s %15s" % ("VHx_OV_STATUS", space*20, "VHx_UV_STATUS"))
			print ( "%10s %d %23s %10s %d" % ("VH1_OV:", (int(blackboxData[6], 16) & 0x01) >> 0, space*20, "VH1_UV:", (int(blackboxData[6], 16) & 0x10) >> 4))
			print ( "%10s %d %23s %10s %d" % ("VH2_OV:", (int(blackboxData[6], 16) & 0x02) >> 1, space*20, "VH2_UV:", (int(blackboxData[6], 16) & 0x20) >> 5))
			print ( "%10s %d %23s %10s %d" % ("VH3_OV:", (int(blackboxData[6], 16) & 0x04) >> 2, space*20, "VH3_UV:", (int(blackboxData[6], 16) & 0x40) >> 6))
			print ( "%10s %d %23s %10s %d" % ("VH4_OV:", (int(blackboxData[6], 16) & 0x08) >> 3, space*20, "VH4_UV:", (int(blackboxData[6], 16) & 0x80) >> 7))
			print()
			print ( "%15s %20s %15s" % ("VP_OV_STATUS ", space*20, "VP_UV_STATUS "))
			print ( "%11s %d %23s %10s %d" % ("VP1_OV :", (int(blackboxData[11], 16) & 0x01) >> 0, space*20, "VP1_UV :", (int(blackboxData[13], 16) & 0x01) >> 0))
			print ( "%11s %d %23s %10s %d" % ("VP2_OV :", (int(blackboxData[11], 16) & 0x02) >> 1, space*20, "VP2_UV :", (int(blackboxData[13], 16) & 0x02) >> 1))
			print ( "%11s %d %23s %10s %d" % ("VP3_OV :", (int(blackboxData[11], 16) & 0x04) >> 2, space*20, "VP3_UV :", (int(blackboxData[13], 16) & 0x04) >> 2))
			print ( "%11s %d %23s %10s %d" % ("VP4_OV :", (int(blackboxData[11], 16) & 0x08) >> 3, space*20, "VP4_UV :", (int(blackboxData[13], 16) & 0x08) >> 3))
			print ( "%11s %d %23s %10s %d" % ("VP5_OV :", (int(blackboxData[11], 16) & 0x10) >> 4, space*20, "VP5_UV :", (int(blackboxData[13], 16) & 0x10) >> 4))
			print ( "%11s %d %23s %10s %d" % ("VP6_OV :", (int(blackboxData[11], 16) & 0x20) >> 5, space*20, "VP6_UV :", (int(blackboxData[13], 16) & 0x20) >> 5))
			print ( "%11s %d %23s %10s %d" % ("VP7_OV :", (int(blackboxData[11], 16) & 0x40) >> 6, space*20, "VP7_UV :", (int(blackboxData[13], 16) & 0x40) >> 6))
			print ( "%11s %d %23s %10s %d" % ("VP8_OV :", (int(blackboxData[11], 16) & 0x80) >> 7, space*20, "VP8_UV :", (int(blackboxData[13], 16) & 0x80) >> 7))
			print ( "%11s %d %23s %10s %d" % ("VP9_OV :", (int(blackboxData[12], 16) & 0x01) >> 0, space*20, "VP9_UV :", (int(blackboxData[14], 16) & 0x01) >> 0))
			print ( "%11s %d %23s %10s %d" % ("VP10_OV:", (int(blackboxData[12], 16) & 0x02) >> 1, space*20, "VP10_UV:", (int(blackboxData[14], 16) & 0x02) >> 1))
			print ( "%11s %d %23s %10s %d" % ("VP11_OV:", (int(blackboxData[12], 16) & 0x04) >> 2, space*20, "VP11_UV:", (int(blackboxData[14], 16) & 0x04) >> 2))
			print ( "%11s %d %23s %10s %d" % ("VP12_OV:", (int(blackboxData[12], 16) & 0x08) >> 2, space*20, "VP12_UV:", (int(blackboxData[14], 16) & 0x08) >> 2))
			print()
			print ( "%16s %20s %16s" % ("PDIO_IN_STATUS", space*20, "PDIO_OUT_STATUS"))
			print ( "%13s %d %23s %10s %d" % ("PDIO1_IN :", (int(blackboxData[19], 16) & 0x01) >> 0, space*20, "PDIO1_OUT :", (int(blackboxData[21], 16) & 0x01) >> 0))
			print ( "%13s %d %23s %10s %d" % ("PDIO2_IN :", (int(blackboxData[19], 16) & 0x02) >> 1, space*20, "PDIO2_OUT :", (int(blackboxData[21], 16) & 0x02) >> 1))
			print ( "%13s %d %23s %10s %d" % ("PDIO3_IN :", (int(blackboxData[19], 16) & 0x04) >> 2, space*20, "PDIO3_OUT :", (int(blackboxData[21], 16) & 0x04) >> 2))
			print ( "%13s %d %23s %10s %d" % ("PDIO4_IN :", (int(blackboxData[19], 16) & 0x08) >> 3, space*20, "PDIO4_OUT :", (int(blackboxData[21], 16) & 0x08) >> 3))
			print ( "%13s %d %23s %10s %d" % ("PDIO5_IN :", (int(blackboxData[19], 16) & 0x10) >> 4, space*20, "PDIO5_OUT :", (int(blackboxData[21], 16) & 0x10) >> 4))
			print ( "%13s %d %23s %10s %d" % ("PDIO6_IN :", (int(blackboxData[19], 16) & 0x20) >> 5, space*20, "PDIO6_OUT :", (int(blackboxData[21], 16) & 0x20) >> 5))
			print ( "%13s %d %23s %10s %d" % ("PDIO7_IN :", (int(blackboxData[19], 16) & 0x40) >> 6, space*20, "PDIO7_OUT :", (int(blackboxData[21], 16) & 0x40) >> 6))
			print ( "%13s %d %23s %10s %d" % ("PDIO8_IN :", (int(blackboxData[19], 16) & 0x80) >> 7, space*20, "PDIO8_OUT :", (int(blackboxData[21], 16) & 0x80) >> 7))
			print ( "%13s %d %23s %10s %d" % ("PDIO9_IN :", (int(blackboxData[20], 16) & 0x01) >> 0, space*20, "PDIO9_OUT :", (int(blackboxData[22], 16) & 0x01) >> 0))
			print ( "%13s %d %23s %10s %d" % ("PDIO10_IN:", (int(blackboxData[20], 16) & 0x02) >> 1, space*20, "PDIO10_OUT:", (int(blackboxData[22], 16) & 0x02) >> 1))
			print ( "%13s %d %23s %10s %d" % ("PDIO11_IN:", (int(blackboxData[20], 16) & 0x04) >> 2, space*20, "PDIO11_OUT:", (int(blackboxData[22], 16) & 0x04) >> 2))
			print ( "%13s %d %23s %10s %d" % ("PDIO12_IN:", (int(blackboxData[20], 16) & 0x08) >> 3, space*20, "PDIO12_OUT:", (int(blackboxData[22], 16) & 0x08) >> 3))
			print ( "%13s %d %23s %10s %d" % ("PDIO13_IN:", (int(blackboxData[20], 16) & 0x10) >> 4, space*20, "PDIO13_OUT:", (int(blackboxData[22], 16) & 0x10) >> 4))
			print ( "%13s %d %23s %10s %d" % ("PDIO14_IN:", (int(blackboxData[20], 16) & 0x20) >> 5, space*20, "PDIO14_OUT:", (int(blackboxData[22], 16) & 0x20) >> 5))
			print ( "%13s %d %23s %10s %d" % ("PDIO15_IN:", (int(blackboxData[20], 16) & 0x40) >> 6, space*20, "PDIO15_OUT:", (int(blackboxData[22], 16) & 0x40) >> 6))
			print ( "%13s %d %23s %10s %d" % ("PDIO16_IN:", (int(blackboxData[20], 16) & 0x80) >> 7, space*20, "PDIO16_OUT:", (int(blackboxData[22], 16) & 0x80) >> 7))
			print()
			print ( "%16s %20s %16s" % ("GPIO_IN_STATUS", space*20, "GPIO_OUT_STATUS"))
			print ( "%13s %d %23s %10s %d" % ("GPIO1_IN :", (int(blackboxData[15], 16) & 0x01) >> 0, space *20, "GPIO1_OUT :", (int(blackboxData[17], 16) % 0x01) >> 0))
			print ( "%13s %d %23s %10s %d" % ("GPIO2_IN :", (int(blackboxData[15], 16) & 0x02) >> 1, space *20, "GPIO2_OUT :", (int(blackboxData[17], 16) % 0x02) >> 1))
			print ( "%13s %d %23s %10s %d" % ("GPIO3_IN :", (int(blackboxData[15], 16) & 0x04) >> 2, space *20, "GPIO3_OUT :", (int(blackboxData[17], 16) % 0x04) >> 2))
			print ( "%13s %d %23s %10s %d" % ("GPIO4_IN :", (int(blackboxData[16], 16) & 0x01) >> 0, space *20, "GPIO4_OUT :", (int(blackboxData[18], 16) % 0x01) >> 0))
			print ( "%13s %d %23s %10s %d" % ("GPIO5_IN :", (int(blackboxData[16], 16) & 0x02) >> 1, space *20, "GPIO5_OUT :", (int(blackboxData[18], 16) % 0x02) >> 1))
			print ( "%13s %d %23s %10s %d" % ("GPIO6_IN :", (int(blackboxData[16], 16) & 0x04) >> 2, space *20, "GPIO6_OUT :", (int(blackboxData[18], 16) % 0x04) >> 2))
			print ( "%13s %d %23s %10s %d" % ("GPIO7_IN :", (int(blackboxData[16], 16) & 0x08) >> 3, space *20, "GPIO7_OUT :", (int(blackboxData[18], 16) % 0x08) >> 3))
			print ( "%13s %d %23s %10s %d" % ("GPIO8_IN :", (int(blackboxData[15], 16) & 0x40) >> 6, space *20, "GPIO8_OUT :", (int(blackboxData[17], 16) % 0x40) >> 6))
			print ( "%13s %d %23s %10s %d" % ("GPIO9_IN :", (int(blackboxData[15], 16) & 0x80) >> 7, space *20, "GPIO9_OUT :", (int(blackboxData[17], 16) % 0x80) >> 7))
			print()

################################################
# MAIN:

for x in slist.split(','):
	if x.isdigit():
		rgrp = TesterBus.Resource("Slot"+x)
	else:
		rgrp = TesterBus.Resource(x)

	slotItr = rgrp.getSlotRsrcIter()
	while not slotItr.atEnd():
		printPwrMon(slotItr.getInstrument())
		slotItr.next()
	
