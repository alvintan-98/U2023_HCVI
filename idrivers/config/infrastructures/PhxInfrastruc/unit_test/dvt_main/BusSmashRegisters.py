#!/usr/bin/python3
#**************************************************************************    
# (c) Copyright 2005-2010 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    

# When running unit tests inside a nightly build,
# "$LATEST_BUILD" has been set.
# Import the modules from the VOB:
import sys
sys.path.append("/vobs/lc-comp/core/instrument_generic/capconnect")
sys.path.append("/vobs/lc-comp/core/testerbus/capconnect")
sys.path.append("/vobs/lc-comp/cosmos/cap/area")
sys.path.append("/vobs/idrivers/config/python_helpers")

import time, _thread

randSeed = 0
inLpCount = 1
loopCount = 1
numThreads = 1
testSlots = []
testTypes = []

abort  = 0
error  = 0
instrTypeTbl = []

#--------------------------------------------------------------------------------------
usage = """SystemRegTest:
	For each selected instrument runs a series of basic register tests.
		Each instrument provides the registers available for testing.
	Tests run are:
		Random fill & verify:  Establish a background pattern to detect cross-talk
		Pattern test:          Per register basic 1/0's tests
		*NotYet* Participate test:      Various participate test to assure register functionality

Test Parameters:
	-inlpcount=n  : internal loop count.
	-loopcount=n  : Number of times to loop test.
	-seed=n       : RandomSeed value.
    -threads=n    : Number of threads to use for test.  1= default
		0= use 1 thread per segment
       -1= use 1 thread per slot
        n= use n threads up to 1-per-segment
    -slots=x,y,z  : Test selected slots only
    -types=x,y,z  : Test selected instrument 'types' only
"""

def processMyArgs():
	global numThreads
	global testSlots
	global testTypes
	global inLpCount
	global loopCount
	global randSeed
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) != 2):
			err = 1
		elif (cmd == "-threads"):
			numThreads = int(asplit[1])
		elif (cmd == "-types"):
			testTypes = asplit[1].lower().split(",")
		elif (cmd == "-seed"):
			randSeed = int(asplit[1])
		elif (cmd == "-inlpcount"):
			inLpCount = int(asplit[1])
		elif (cmd == "-loopcount"):
			loopCount = int(asplit[1])
		elif (cmd == "-slots"):
			snlist = asplit[1].split(",")
			for sn in snlist:
				if (len(sn)>0):
					testSlots.append("slot"+repr(int(sn)))
		else:
			err = 1

	return err != 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#*****Process input arg before importing long setup items, such as runtime.
if (processMyArgs()): # help information
	print(usage)
	sys.exit()

import InstrGeneric
from InstrGeneric import TesterBus
from TesterBus    import CAP

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
# Return a new thread based cap interface (new Socket).
def threadCap(aname):
	return CAP.CapArea(aname,0,CAP.CapSocket(0,0))

#--------------------------------------------------------------------------------------
def runInThread(name,locks,cap):
	global abort
	global error
	locks[0].acquire()                  # Wait for go signal.
	locks[1].release()                  # Signal we are running.
	locks[2].release()                  # Signal we are ready to run.
	while(abort == 0):    # Run until signaled to shutDown.
		locks[0].acquire()              # Wait for go signal.
		locks[1].release()              # Signal we are running.
		try:		
			cap.invoke("Run")

		except Exception as msg:
			print(" Thread %s got exception, continuing." % (name))
			print(msg)
			error = 1

		locks[2].release()              # Signal test is done.

#--------------------------------------------------------------------------------------
def startThread(locks):
	locks[0].release()  # Set to go.

def waitForThread(locks):
	locks[2].acquire()  # Wait for done flag.
	locks[1].acquire()  # Wait for run flag, should be no-op

def waitStartupThread(locks):
	locks[2].acquire()  # Wait for done flag.

def createThread(name,cap):
	locks = (_thread.allocate_lock(),_thread.allocate_lock(),_thread.allocate_lock())
	locks[1].acquire() # Acquire running event
	locks[2].acquire() # Acquire done flag.
	# Set for thread to become owner of the capArea.
	tArgs = (name,locks,cap)
	tId = _thread.start_new_thread(runInThread,tArgs)
	# Returns:
	#   rtn[0] = ThreadName.
	#   arg[1] = Locks: (Go,Running,Done)
	#   arg[2] = threadId
	locks[1].acquire()  # Wait for run flag.
	return (name,locks,tId,cap)

#--------------------------------------------------------------------------------------
def findConfig(cap):
	global instrTypeTbl
	allPins = TesterBus.Resource("AllSystemResources")
	typeItr = allPins.getInstrTypeRsrcIter()
	while (typeItr.atEnd() == 0):
		tRsrc = typeItr.getResource()
		cap.setArea("Resource",tRsrc._cap)
		aMods = cap.getS("Select.Modules")
		if (len(aMods) > 0):
			slots = []
			slotItr = tRsrc.getSlotRsrcIter()
			while (slotItr.atEnd() == 0):
				slots.append(slotItr.getIterName())
				next(slotItr)
			targ = (typeItr.getIterName(),slots,aMods)
			instrTypeTbl.append(targ)
		next(typeItr)

def displayConfig(name):
	print(name+": numInstr="+repr(len(instrTypeTbl)))
	for entry in instrTypeTbl:
		print("%12s :: "%(entry[0])+repr(entry[1])+" ==> "+entry[2])
	print("")

def trimConfig():
	global instrTypeTbl
	trimed = 0
	if (len(testSlots) > 0):
		nTbl = []
		for entry in instrTypeTbl:
			nlist = []
			for slot in entry[1]:
				sval = slot.lower()
				if (sval in testSlots):
					nlist.append(slot)
				elif (sval[0] == '_'):
					if (sval[1:] in testSlots):
						nlist.append(slot)
			if (len(nlist) > 0):
				targ = (entry[0],nlist,entry[2])
				nTbl.append(targ)
		instrTypeTbl = nTbl
		trimed = 1

	if (len(testTypes) > 0):
		nTbl = []
		for entry in instrTypeTbl:
			lname = entry[0].lower()
			if (lname in testTypes):
				nTbl.append(entry)

			elif (lname[0] == '_'):
				if (lname[1:] in testTypes):
					nTbl.append(entry)

		instrTypeTbl = nTbl
		trimed = 1

	return trimed

#--------------------------------------------------------------------------------------
def regSetup(rsrcName):
	cap = threadCap("DiagSupport.RegisterTest")
	cap.setS("TestFlags","TestByPairs,CheckXTalk")
	cap.setI("LoopCount",inLpCount)
	cap.setS("OutputLog","-")
	cap.setS("Resource",rsrcName)
	cap.setS("Select.Modules","*")
	return createThread(rsrcName,cap)

def testSegmentByThread(cap):
	tList = []
	for entry in instrTypeTbl:
		for slot in entry[1]:
			tRsrc  = TesterBus.Resource(slot)
			segItr = tRsrc.getSegmentRsrcIter()
			while (segItr.atEnd() == 0):
				cap.setArea("Resource",segItr.getResource()._cap)
				rMods = cap.getS("Select.Modules")
				if (len(rMods)>0):
					tList.append(regSetup(segItr.getIterName()))
				next(segItr)
	return tList

def testSlotByThread(cap):
	tList = []
	for entry in instrTypeTbl:
		for slot in entry[1]:
			cap.setS("Resource",slot)
			rMods = cap.getS("Select.Modules")
			if (len(rMods)>0):
				tList.append(regSetup(slot))
	return tList

def testMultiThreads(numThreads, cap):
	# First determine Segments to test.
	segList = []
	for entry in instrTypeTbl:
		for slot in entry[1]:
			tRsrc  = TesterBus.Resource(slot)
			segItr = tRsrc.getSegmentRsrcIter()
			while (segItr.atEnd() == 0):
				cap.setArea("Resource",segItr.getResource()._cap)
				rMods = cap.getS("Select.Modules")
				if (len(rMods)>0):
					segList.append(segItr.getIterName())
				next(segItr)

	# Create threadSegTbl
	threadSegTbl = []
	for i in range(numThreads):
		iTbl = []
		threadSegTbl.append(iTbl)

	tIdx = 0
	for seg in segList:
		threadSegTbl[tIdx].append(seg)
		tIdx +=1
		if (tIdx >= numThreads): tIdx=0

	tList = []
	for tsegs in threadSegTbl:
		cap = threadCap("DiagSupport.RegisterTest")
		cap.setS("TestFlags","TestByPairs,CheckXTalk")
		cap.setI("LoopCount",inLpCount)
		cap.setS("OutputLog","-")
		for seg in tsegs:
			cap.setS("Resource",seg)
			cap.setS("Select.Modules","*")
		if (len(tsegs) > 0):
			tList.append(createThread(("Group"+repr((len(tList)+1))+"="+repr(tsegs)),cap))

	return tList

#--------------------------------------------------------------------------------------
def displayTimeTable(sList):
	tTable = []
	ftime = 1e25
	ltime = 0
	nlen  = 0
	for item in sList:
		name = item[0]
		if (len(name) > nlen):
			nlen = len(name)
		cap = item[3]
		sval = cap.getD("StartHour")
		if (sval < ftime):
			ftime = sval
		val = (name,sval,
			   cap.getD("EndTime"),
			   cap.getI("FailCount"))
		tTable.append(val)

	if(nlen > 32):
		nlen = 32

	# Convert start from hour mark back to a normalized seconds value.
	for item in tTable:
		etime = item[2] + ((item[1] - ftime) * 3600)
		if (etime > ltime):
			ltime = etime

	print(" Time/Thread overlap map: TotalTime = "+repr(ltime)+" seconds")
	tlsb = ltime / 80
	for item in tTable:
		stime = (item[1] - ftime) * 3600 # Normalize start time to seconds.
		eidx = (item[2] + stime) / tlsb
		sidx = stime / tlsb
		smsg = ""
		tchar = 'p'
		if (item[3] != 0):
			tchar = 'F'
		i = 0
		while (i < sidx):
			i    += 1
			smsg += ' '
		i    += 1
		smsg += tchar
		while (i < eidx):
			i    += 1
			smsg += tchar
		pname = item[0]
		if (len(pname) > nlen):
			tname = pname
			pname = ""
			for j in range(nlen-2):
				pname += tname[j]
			pname += ".."
		print(("   %32s = %s"%(pname,smsg)))

#--------------------------------------------------------------------------------------
def getAndDisplayResults(iList):
	name= iList[0]
	tId=  iList[2]
	cap= iList[3]
	fcount = cap.getI("FailCount")
	osId = cap.getLL("CapArea.OsThreadId")
	print("")
	print("########################################################################################")
	print(("+ RegTest results for thread: "+name
		   +", startHour= "+repr(cap.getD("StartHour"))
		   +", testTime= "+repr(cap.getD("EndTime"))
		   +", failCount= "+repr(fcount) 
		   +", Id#"+repr(tId)+", OsId= "+repr(osId) ))
	print("+-----------------------------------")
	print(cap.getS("OutputLog"))
	#print cap.getI("RunningTime"),
	#print cap.getS("DisplayTables")
	print("########################################################################################")
	return fcount

#--------------------------------------------------------------------------------------
def doTest():
	global error
	global randSeed
	# Force default socket to assure threads and main control are provide by same process.
	main = CAP.CapArea("DiagSupport.RegisterTest",0,CAP.CapSocket(0,0))
	if (randSeed == 0):
		randSeed = main.getI("CapArea.PerfCount")

	main.setI("RandomSeed",randSeed)

	findConfig(main)
	displayConfig(("SystemConfig: RandomSeed= "+repr(randSeed)))
	if (trimConfig()):
		displayConfig("TestConfig")

	startList = []
	if (numThreads < 0):
		startList = testSlotByThread(main)
	elif (numThreads == 0):
		startList = testSegmentByThread(main)
	else:
		startList = testMultiThreads(numThreads, main)

	# Assure all items are ready to run.
	for item in startList:
		waitStartupThread(item[1])

	# Capture any pre-test bus type errors.
	preErrs = main.getS("BusCheck")

	failCount = 0
	runCount  = 0
	while (runCount < loopCount):
		runCount = runCount +1
		# Kick off all threads at as close to same time as possible.
		for item in startList:
			startThread(item[1])

		# Wait for all threads to finish.
		for item in startList:
			waitForThread(item[1])

		# Wait for all threads to finish.
		for item in startList:
			failCount += getAndDisplayResults(item)

		print() 
		print(" RegTest ran on "+repr(len(startList))+" threads, with "+repr(failCount)+" fails")
		if (len(startList) > 1):
			displayTimeTable(startList)

	print() # Capture any post-test bus type errors.
	busErrs = main.getS("BusCheck")

	if (len(preErrs) > 0):
		print(" PreTest BusErrors: ")
		print(preErrs)

	if (len(busErrs) > 0):
		print(" PostTest BusErrors:  **** Test induced ****")
		print(busErrs)

	error = failCount

#--------------------------------------------------------------------------------------
def doIt(function,name):
	err = 1
	try:
		function()
		err = 0

	except Exception as exc:
		print('Exception occurred during '+name+': ', file=sys.stderr)
		print(exc, file=sys.stderr)

	return err

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
#**************** the test. **************************
emsg = ""
if (numThreads < 0):
	emsg += ", oneSlotPerThread mode"
elif (numThreads == 0):
	emsg += ", oneTypePerThread mode"    
else:
	emsg += ", numThreads="+repr(numThreads)

if (len(testSlots) > 0):
	emsg += ", TestSlots="+repr(testSlots)
if (len(testTypes) > 0):
	emsg += ", TestTypes="+repr(testTypes)

print("RegTest startup: ThreadId:"+repr(_thread.get_ident())+emsg)

doIt(doTest,"RegisterTest")
emsg = "     No errors detected"
if (error != 0):
	emsg = "  ** Error(s) detected"
print("RegTestDone: ThreadId:"+repr(_thread.get_ident())+emsg)
