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

maxSize = 16384
patStart = 0
slotName   = "Slot30"
printOnErr = 0
useDma     = 0
eepList    = []
patList    = [0,3,1,2]

#--------------------------------------------------------------------------------------
usage = """TestEepAccess:
Test eeprom access on selected slot.

Test Parameters:
	-slot=n      : slot/instrument to use. (THCTL Slot30 is default).
	-maxsize=n   : maxSize to test
	-patstart=n  : pattern start address
	-printfails  : Print buffers on fail (default in no)
    -usedma      : Use dma for test (default is PIO)
    -eeps=x,y,z  : Test selected eeproms
	-pats=x,y,z  : Use selected pattern seeds
"""

def processMyArgs():
	global maxSize
	global patStart
	global slotName
	global printOnErr
	global useDma
	global eepList
	global patList
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if   (cmd == "-usedma"):     useDma = 1
			elif (cmd == "-printfails"): printOnErr = 1
			else: err = 1
		elif (len(asplit) != 2): err = 1
		elif (cmd == "-slot"):    slotName = "Slot"+repr(int(asplit[1]))
		elif (cmd == "-maxsize"): maxSize  = int(asplit[1])
		elif (cmd == "-patstart"): patStart = int(asplit[1])
		elif (cmd == "-eeps"):    eepList  = asplit[1].lower().split(",")
		elif (cmd == "-pats"):
			patList = []
			plist = asplit[1].split(",")
			for p in plist:
				if (len(p)>0):
					patList.append(int(p))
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

#--------------------------------------------------------------------------------------
import InstrGeneric
from InstrGeneric import TesterBus
from TesterBus    import CAP
phex = CAP.phex
simMode = TesterBus.isSimMode()
TesterBus.tbus.socketReadTimeout(-1) # allow SW debugging.

def dispBuf(name,buf):
	print("**"+name+":")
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
		
def makeVal(patId,i):
	return ((patId & 0x7f) << 24) +i
	bval = (patId & 0x3) << 4
	bval += i & 0xf
	bval <<= 2
	bval &= 0xff
	wval = bval + 3
	wval <<= 8
	wval |= bval + 2
	wval <<= 8
	wval |= bval + 1
	wval <<= 8
	wval |= bval
	if (wval > 0x7fffffff):
		nval = wval ^ 0xffffffffffffffff
		nval += 1
		return int(-nval)
	return wval

def makePat(patId,dsz):
	buf = []
	if (dsz > maxSize): dsz = maxSize
	for i in range(dsz):
		buf.append(makeVal(patId,i))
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
		print("   NumErrs", numErrs, ", First", first, " ", phex(buf1[first]), "!=", phex(buf2[first]))
		if (printOnErr):
			dispBuf("Buf1",buf1)
			dispBuf("Buf2",buf2)
	return numErrs

def getEep(instr, eName):		
	if (eName == "CalStore"):
		return instr.getCalStorage()
	else:
		return instr.getEeprom(eName)

def doWrite(eep,buf):
	try:
		eep.write(patStart,buf)
		return 1
	except:
		return 0

def tryWrite(eep,buf):
	stat = doWrite(eep,buf)
	if (stat): return
	trys = 1
	stat = doWrite(eep,buf)
	if (stat == 0):
		trys += 1
		stat = doWrite(eep,buf)
	if (stat == 0):
		trys += 1
		stat = doWrite(eep,buf)
	if (stat == 0):
		trys += 1
		stat = doWrite(eep,buf)
	print("***Write worked after ", trys, ", Stat=", stat)

def doRead(eep,size):
	try:
		return eep.read(patStart,size)
	except:
		return 0

def tryRead(eep,size):
	rbuf = doRead(eep,size)
	if (rbuf): return rbuf
	trys = 1
	rbuf = doRead(eep,size)
	if (rbuf == 0):
		trys += 1
		rbuf = doRead(eep,size)
	if (rbuf == 0):
		trys += 1
		rbuf = doRead(eep,size)
	print("***Read worked after ", trys)
	return rbuf

def	checkLock(eep):
	rbuf = doRead(eep,1)
	if (rbuf): return
	trys = 1
	rbuf = doRead(eep,1)
	if (rbuf == 0):
		trys += 1
		rbuf = doRead(eep,1)
	if (rbuf == 0):
		trys += 1
		rbuf = doRead(eep,1)
	print("***Eep unlocked after ", trys)
	return

def writeEep(patId, eep):
	bsz = eep.getSize()
	dsz = int(bsz / 4)
	wbuf = makePat(patId,dsz)
	start = eep._cap.getD("CAP.Config.Area.PerfTime")
	tryWrite(eep,wbuf)
	checkLock(eep)
	delta = eep._cap.getD("CAP.Config.Area.PerfTime") - start
	print(" Wrote Eep:", eep.getName(), " Pattern ", patId, ", ", len(wbuf), "words, Time= ", delta)

def verifyEep(patId, eep):
	bsz = eep.getSize()
	dsz = int(bsz / 4)
	ebuf = makePat(patId,dsz)
	start = eep._cap.getD("CAP.Config.Area.PerfTime")
	rbuf = tryRead(eep,len(ebuf))
	delta = eep._cap.getD("CAP.Config.Area.PerfTime") - start
	checkLock(eep)
	print(" Read  Eep:", eep.getName(), " Pattern ", patId, ", ", len(rbuf), "words, Time= ", delta)
	if (simMode): return 0
	return verifyBuf(rbuf, ebuf)

def nextId(patId):
	patId += 1
	if (patId > 3): return 0
	return patId

rsrc = TesterBus.Resource(slotName)
ritem = rsrc.getFirstRsrcItem()
instr = ritem.getInstrument()
print(instr.display())
print() 

if ("seg1" in instr.listRegisterBuss()):
	segbus1 = instr.getRegisterBus("seg1")
	if (useDma):
		segbus1._cap.setS("CAP.CPI.RegBus.Enable","RDMA,WDMA,SDMA,ADMA,W64,R64")
	else:
		segbus1._cap.setS("CAP.CPI.RegBus.OverRide","RDMA,WDMA,SDMA,ADMA")
		print("RegBus overridden: ", segbus1._cap.getS("CAP.CPI.RegBus.OverRide"))
		print("RegBus enabled: ", segbus1._cap.getS("CAP.CPI.RegBus.Enable"))

availList = instr.listEeproms()
availList.append("CalStore")
print(instr.getName()+" Eeproms=",availList)

testList = []
if (len(eepList) == 0): eepList = [ "spare", "scratch" ]
for etype in eepList:
	for eep in availList:
		if (etype.lower() in eep.lower()):
			testList.append(eep)

#testList = [ "InstId-Scratch", "InstId-Spare", "CalStore", "Data-Scratch" , "ClkMod-Scratch", "ClkMod-Spare", "PlxSpi-Spare", "PlxIma-Spare", "PlxUp-Spare", "PlxLo-Spare" ]
#testList = [ "CalStore", "Data-Scratch" , "PlxSpi-Spare", "PlxIma-Spare", "PlxUp-Spare", "PlxLo-Spare" ]
#testList = [ "InstId-Spare", "InstId-Scratch" ]
#testList = [ "InstId-Scratch", "InstId-Spare", "CalStore", "Data-Scratch", "ClkMod-Scratch", "ClkMod-Spare", "PlxSpi-Spare" ]
#testList = [ "PlxIma-Spare" ]
testSet = set(testList)
print("    TestSet =", testSet)
print("    PatList =", patList)
print()

ppat = -1
for testId in patList:
	patId = testId
	if (ppat != patId):
		ppat = testId
		for eepName in testSet:
			patId = nextId(patId)
			writeEep(patId,getEep(instr,eepName))

	patId = testId
	for eepName in testSet:
		patId = nextId(patId)
		verifyEep(patId,getEep(instr,eepName))
