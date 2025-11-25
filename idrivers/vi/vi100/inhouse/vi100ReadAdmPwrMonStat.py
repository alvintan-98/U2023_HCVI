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
numrecords = 7

#--------------------------------------------------------------------------------------
usage = """ReadPMon Status:

Reads the blackbox status of a ADM 1266 I2C-Power Monitor device.

Optional Parameters:
	-slot=n         : Slot to read, default = 0
	-bus=<busname>  : I2c bus name, default = 'CpiB2'
	-verbose=n      : n = 1 for verbose, default = 0
	-numrecords=n   : Number of blackbox records to display, default = 7, max = 32
"""

def processMyArgs():
	global clrLatch
	global slist
	global ibus
	global verbose
	global numrecords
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
		elif (cmd == "-numrecords"): numrecords = asplit[1]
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
	print

	space = " "
	rtcLsb = 1.0/(32768*2) # 1/(2^16)
	count = 0
	addr = []
	for i in devs:
		if i == (0x80+(2*count)): # Find all power monitor devices
			addr.extend([hex(0x80+(2*count))])
			count += 1

	state = []
	state.append("Unknown")
	state.append("ST_12V")
	state.append("ST_P55V_P110V")
	state.append("VS_EXTVCC")
	state.append("bank1")
	state.append("bank2")
	state.append("bank3")
	state.append("ST_PA164_BANK4_VS")
	state.append("ST_N15V5_P15V5")
	state.append("ST_N5V5_P5V5")
	state.append("ST_P15V_N15V")
	state.append("P5V")
	state.append("N5V")
	state.append("P0V9_P1V0")
	state.append("State 1")
	state.append("ST_DIGITAL")
	state.append("ST_P1V1_48V_I_SENSE")
	state.append("P55V_recovery")
	state.append("Power OK")
	state.append("Wait State")
	state.append("Power Failure_1")
	state.append("Power Failure_2")
	state.append("Power Failure_3")
	state.append("Power Failure_4")
	state.append("Power Failure_5")
	state.append("Power Failure_6")
	state.append("Power Failure_7")
                 #VH1,VH2,VH3,VH4
	vhNameSeq1 = ["      ","      ", " P12V_","P110V_"]
	vhNameSeq2 = ["      ","      ", " P55V_","      "]
	vhNameSeq3 = ["      ","      ", "      ","      "]

				 #VP1 - VP12
	vpNameSeq1 = ["P0V9_","P1V0_","P1V1_","P1V5_","P1V8_","P2V5_","P3V3_","     ","     ","     ","     ","     "]
	vpNameSeq2 = ["       P5V5_","       N5V5_","      P15V5_","      N15V5_","48V_I_SENSE_","        P5V_","        N5V_","       P15V_","       N15V_","            ","            ","            "]
	vpNameSeq3 = ["           ","           ","P15V5_MEZZ_","N15V5_MEZZ_","           ","  P5V_MEZZ_","  N5V_MEZZ_"," P15V_MEZZ_"," N15V_MEZZ_","           ","           ","           "]

	for i in range(0, len(addr)):
		addr[i] = int(addr[i],16)
		busI2c.writeRaw([int(addr[i]),0xe6],1,0) # Register 0xE6: BLACKBOX_INFORMATION
		busI2c.writeRaw([int(addr[i]+1)],1,0)
		blackboxInfoRead = phex(busI2c.readRaw(6,0,1))
		blackboxInfoData = blackboxInfoRead.split()

		busI2c.writeRaw([int(addr[i]),0xe3,0x03,0x80,0x00,0x00],1,0) # Register 0xE3: USER_DATA
		busI2c.writeRaw([int(addr[i]+1)],1,0) # Or in Rd for read switch-over
		time.sleep(0.1)
		fwRevRead = phex(busI2c.readRaw(50,0,1))
		fwRevReadData = fwRevRead.split()
		size = int(fwRevReadData[1], 16)
		if verbose > 0: print ("size: ", size)

		print ("=======================================================")
		print ("Blackbox @ %s" % (hex(addr[i] >> 1)))
		print ("Latest Blackbox ID: %d" % (int(blackboxInfoData[3],16) << 8 | int(blackboxInfoData[2],16)))
		print ("Blackbox Last Record Logic Index: %d" % (int(blackboxInfoData[4],16)))
		print ("Blackbox Number of Records: %d" % (int(blackboxInfoData[5],16)))
		print ("Addr:", hex(addr[i] >> 1), "FW Rev:",)
		actual_data = fwRevReadData[3:size]
		for data in actual_data:
			numeric_val = int(data,16)
			ascii_val = chr(numeric_val)
			print(ascii_val),
		print
		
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
			print
		
		vhNameSeq = {}
		vpNameSeq = {}
		if addr[i] >> 1 == 0x40:
			vhNameSeq = vhNameSeq1
			vpNameSeq = vpNameSeq1
		elif addr[i] >> 1 == 0x41:
			vhNameSeq = vhNameSeq2
			vpNameSeq = vpNameSeq2
		elif addr[i] >> 1 == 0x42:
			vhNameSeq = vhNameSeq3
			vpNameSeq = vpNameSeq3

		# Iterate through all records and store recordID
		records = []
		for record in range(32): #Iterate through all records available in the BlackBox and sort by latest PowerUp Counter
			busI2c.writeRaw([int(addr[i]),0xde,1,record],1,0) # Register 0xDE: READ_BLACKBOX
			busI2c.writeRaw([int(addr[i]+1)],1,0)
			blackboxRead = phex(busI2c.readRaw(65,0,1))
			blackboxData = blackboxRead.split()
			
			blackboxRecordID = int(blackboxData[2],16) << 8 | int(blackboxData[1],16)
			records.append((blackboxRecordID, record))

		 # Iterate through n sorted records available in the BlackBox (latest one first)
		sortedRecords = sorted(records, key=lambda x: x[0], reverse=True)
		recordsToPrint = int(numrecords)
		for n, item in enumerate(sortedRecords[:recordsToPrint]):
			recordNum = item[1]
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
			print ("Device Address: %s" % hex(addr[i] >> 1))
			print ("Blackbox Record ID: %d" % blackboxRecordID)
			print ("Blackbox Action Index: %d" % (int(blackboxData[4],16)))
			print ("Blackbox Rule Index: %d" % (int(blackboxData[5],16)))
			print ("Blackbox Current State: %d (%s)" % (blackboxCurrentState, state[blackboxCurrentState]))
			print ("Blackbox Last State: %d (%s)" % (blackboxLastState, state[blackboxLastState]))
			blackboxCounter = int(blackboxData[24],16) << 8 | int(blackboxData[23],16)
			blackboxTimeStamp = int(blackboxData[32],16) << 56 | int(blackboxData[31],16) << 48 | int(blackboxData[30],16) << 40 | int(blackboxData[29],16) << 32 | int(blackboxData[28],16) << 24 | int(blackboxData[27],16) << 16 | int(blackboxData[26],16) << 8 | int(blackboxData[25],16)
			blackboxUnixTime = (blackboxTimeStamp*rtcLsb)
			print ("Blackbox Powerup Counter: %d" % (blackboxCounter))
			from datetime import datetime
			print ("Blackbox Local Write Time: %s" % (datetime.fromtimestamp(blackboxUnixTime).strftime('%Y-%m-%d %H:%M:%S'))) # Convert saved blackbox time to readable time
			print
			print ( "%15s %20s %15s" % ("VHx_OV_STATUS", space*20, "VHx_UV_STATUS"))
			print ( "%10s %d %23s %10s %d" % (vhNameSeq[0]+"VH1_OV:", (int(blackboxData[6], 16) & 0x01) >> 0, space*20, vhNameSeq[0]+"VH1_UV:", (int(blackboxData[6], 16) & 0x10) >> 4))
			print ( "%10s %d %23s %10s %d" % (vhNameSeq[1]+"VH2_OV:", (int(blackboxData[6], 16) & 0x02) >> 1, space*20, vhNameSeq[1]+"VH2_UV:", (int(blackboxData[6], 16) & 0x20) >> 5))
			print ( "%10s %d %23s %10s %d" % (vhNameSeq[2]+"VH3_OV:", (int(blackboxData[6], 16) & 0x04) >> 2, space*20, vhNameSeq[2]+"VH3_UV:", (int(blackboxData[6], 16) & 0x40) >> 6))
			print ( "%10s %d %23s %10s %d" % (vhNameSeq[3]+"VH4_OV:", (int(blackboxData[6], 16) & 0x08) >> 3, space*20, vhNameSeq[3]+"VH4_UV:", (int(blackboxData[6], 16) & 0x80) >> 7))
			print
			print ( "%15s %20s %15s" % ("VP_OV_STATUS ", space*20, "VP_UV_STATUS "))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[0]+"VP1_OV :", (int(blackboxData[11], 16) & 0x01) >> 0, space*20, vpNameSeq[0]+"VP1_UV :", (int(blackboxData[13], 16) & 0x01) >> 0))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[1]+"VP2_OV :", (int(blackboxData[11], 16) & 0x02) >> 1, space*20, vpNameSeq[1]+"VP2_UV :", (int(blackboxData[13], 16) & 0x02) >> 1))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[2]+"VP3_OV :", (int(blackboxData[11], 16) & 0x04) >> 2, space*20, vpNameSeq[2]+"VP3_UV :", (int(blackboxData[13], 16) & 0x04) >> 2))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[3]+"VP4_OV :", (int(blackboxData[11], 16) & 0x08) >> 3, space*20, vpNameSeq[3]+"VP4_UV :", (int(blackboxData[13], 16) & 0x08) >> 3))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[4]+"VP5_OV :", (int(blackboxData[11], 16) & 0x10) >> 4, space*20, vpNameSeq[4]+"VP5_UV :", (int(blackboxData[13], 16) & 0x10) >> 4))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[5]+"VP6_OV :", (int(blackboxData[11], 16) & 0x20) >> 5, space*20, vpNameSeq[5]+"VP6_UV :", (int(blackboxData[13], 16) & 0x20) >> 5))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[6]+"VP7_OV :", (int(blackboxData[11], 16) & 0x40) >> 6, space*20, vpNameSeq[6]+"VP7_UV :", (int(blackboxData[13], 16) & 0x40) >> 6))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[7]+"VP8_OV :", (int(blackboxData[11], 16) & 0x80) >> 7, space*20, vpNameSeq[7]+"VP8_UV :", (int(blackboxData[13], 16) & 0x80) >> 7))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[8]+"VP9_OV :", (int(blackboxData[12], 16) & 0x01) >> 0, space*20, vpNameSeq[8]+"VP9_UV :", (int(blackboxData[14], 16) & 0x01) >> 0))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[9]+"VP10_OV:", (int(blackboxData[12], 16) & 0x02) >> 1, space*20, vpNameSeq[9]+"VP10_UV:", (int(blackboxData[14], 16) & 0x02) >> 1))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[10]+"VP11_OV:", (int(blackboxData[12], 16) & 0x04) >> 2, space*20, vpNameSeq[10]+"VP11_UV:", (int(blackboxData[14], 16) & 0x04) >> 2))
			print ( "%11s %d %23s %10s %d" % (vpNameSeq[11]+"VP12_OV:", (int(blackboxData[12], 16) & 0x08) >> 2, space*20, vpNameSeq[11]+"VP12_UV:", (int(blackboxData[14], 16) & 0x08) >> 2))
			print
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
			print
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
			print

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
	
