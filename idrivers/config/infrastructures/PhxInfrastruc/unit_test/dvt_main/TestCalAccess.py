#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2010-2023 Cohu, Inc., unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of Cohu, Inc.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of Cohu, Inc.  All Rights Reserved.                                *
#**************************************************************************    

# When running unit tests inside a nightly build,
# "$LATEST_BUILD" has been set.
# Import the modules from the VOB:
import sys
sys.path.append("/vobs/lc-comp/core/instrument_generic/capconnect")
sys.path.append("/vobs/lc-comp/core/testerbus/capconnect")
sys.path.append("/vobs/lc-comp/cosmos/cap/area")
sys.path.append("/vobs/idrivers/config/python_helpers")

import InstrGeneric
from InstrGeneric import TesterBus
phex = TesterBus.CAP.phex
simMode = TesterBus.isSimMode()

def dispBuf(buf):
	sbuf = ""
	loc = 0
	i   = 0
	for x in buf:
		sbuf += phex(x)+" "
		i += 1
		if (i > 7):
			print(" Loc[%4x]: %s" % (loc, sbuf))
			loc += i
			i = 0
			sbuf = ""
	
	if (i > 0):
		print(" Loc[%4x]: %s" % (loc, sbuf))
		
def makePat(patId,eep):
	bsz = eep.getSize()
	dsz = int(bsz / 4)
	buf = []
	ameg = (16 * 1024)
	if (dsz > ameg): dsz = ameg
	wval = patId << 24
	for i in range(dsz):
		buf.append(wval +i)
	return buf
		
def verifyBuf(buf1,buf2):
	wlen = len(buf1)
	if (wlen != len(buf2)):
		print("   Buffer len misMatch", wlen, "!=", len(buf2))
		if (wlen > len(buf2)):
			wlen = len(buf2)

	numErrs = 0
	first = -1
	for i in range(wlen):
		if (buf1[i] != buf2[i]):
			numErrs += 1
			if (first < 0):
				first = i

	if (numErrs > 0):
		estr = "****"
		if (simMode): estr = "*SimMode*"
		print(estr+" NumErrs", numErrs, ", First", first, " ", phex(buf1[first]), "!=", phex(buf2[first]), " ****")
	return numErrs

def writeEep(patId, eep, wbuf):
	start = eep._cap.getD("CapArea.PerfTime")
	eep.write(0,wbuf)
	delta = eep._cap.getD("CapArea.PerfTime") - start
	print(" Wrote Eep:", eep.getName(), " Pattern ", patId, ", ", len(wbuf), "words, Time= ", delta)

def verifyEep(patId, eep, ebuf):
	start = eep._cap.getD("CapArea.PerfTime")
	rbuf = eep.read(0,len(ebuf))
	delta = eep._cap.getD("CapArea.PerfTime") - start
	print(" Read  Eep:", eep.getName(), " Pattern ", patId, ", ", len(rbuf), "words, Time= ", delta)
	return verifyBuf(rbuf, ebuf)

rsrc = TesterBus.Resource("PHX_SDU")
ritem = rsrc.getFirstRsrcItem()
instr = ritem.getInstrument()

print(instr.display())
print() 
cal = instr.getCalStorage()

segbus1 = instr.getRegisterBus("seg1")
origState = segbus1._cap.getS("CAP.CPI.RegBus.OverRide")
segbus1._cap.setS("CAP.CPI.RegBus.OverRide","RDMA,WDMA,SDMA,ADMA")

patId = 1 # valid Id's are 1,2,3
print("== Pattern 1 load/verify with DMA disabled, origState: ", origState)
buf1 = makePat(patId,cal)
writeEep(patId,cal,buf1)
verifyEep(patId,cal,buf1)

segbus1._cap.setS("CAP.CPI.RegBus.Enable","RDMA,WDMA,SDMA,ADMA")
print("== Pattern 1 verify with DMA enabled: ", segbus1._cap.getS("CAP.CPI.RegBus.Enable"))
verifyEep(patId,cal,buf1)

patId = 2 # valid Id's are 1,2,3
print("== Pattern 2 load / verify with DMA enabled:")
buf2 = makePat(patId,cal)
writeEep(patId,cal,buf2)
verifyEep(patId,cal,buf2)
