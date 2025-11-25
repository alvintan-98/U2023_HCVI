#!/usr/bin/python3
#*************************************************************************\
# (c) Copyright 2005-2023,      Cohu Inc.                                 *
#   This computer program includes Confidential, Proprietary Information  *
#   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
#   by Cohu, you have no license to use or exploit this program, and all  *
#   use, disclosure, and/or reproduction is prohibited unless authorized  *
#   in writing by an officer of Cohu.                                     *
#   All Rights Reserved.                                                  *
#*************************************************************************/
import os, sys, time, _thread

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
    if (os.path.exists(latest_build + "/python")):
       sys.path.append(latest_build + "/python")

randSeed = 0
swDebug= 0
pcieWarn= 1
useMode= 1
dmaMode= 1
r64Mode= 1
runTime = 10
logLimit = 50
loopCount = 1
controlTable = []
	
abort  = 0
error  = 0

#--------------------------------------------------------------------------------------
usage = """BusSmash [parameters] controlFile
  Runs a control file which defines the number of threads to run simutaniously.
  One line per thread, where each line defines:
	 BusSmashType, Slot#, BusName, SelectName, controlFlags...
	 BusSmashType = Reg / Hyd
	 Slot# = Slot0 / Slot1 .. SlotXX
	 BusName = Seg0 / Seg1 / Seg2
	 SelectName = Type specific:
	     Reg: Select registers to test for Slot-Segment. * = select all.
		 Hyd: Select hydrant to use for test. EG. SEG_MFIFO, SEG_LFSR, ...
	 controlFlags... = a list of Name1=V1,V2,V3; Name2=X1,X2,X3; ...
	 The ';' is stripped from the value and each grouping: Name=X,Y,Z is
	 processed independently for the associated area.

 Since main setup is from control file, the input parameters are
  primarily used to control datalogging and test duration:
	-runtime=n    : number of seconds to run each iteration, default = 10sec
	-loglimit=n   : Number of fails to log (per thread / iteration) default = 50, 0=no limit
	-loopcount=n  : Number of times to loop test.
	-seed=n       : RandomSeed value, make executions similar (threading keeps non-exact)
	-dmamode=x    : DMA mode: 0=Off, 1=On. (default=ON)
	-r64mode=x    : Hydrant emulated DMA Pio mode: 0= Use R32, 1= Use R64. (default = R64=1)
	-sysdefault   : Use system default for DMA/R64 (IE. ignore dmaMode/r64Mode setting) 
	-swdebug      : Disable Cap connection handshake timeout, to allow debugger usage.
        -nopciewarn   : Do not set the env variable CORE_PCIE_SOFTERR_WARNING
"""

def processControl(arg):
	global controlTable
	estr = ""
	err = 0
	try:
		f = open(arg,"r")
		for line in f:
			params = line.split()
			if (len(params) > 0):
				if (params[0][0] != '#'):
					controlTable.append(params)

	except Exception as msg:
		estr = str(msg)
		err = 1

	if (len(controlTable) < 1):
		print("*** Empty ControlFile("+arg+") given ***")
		err = 1

	if (len(estr) > 0):
		print("***", estr)

	return err


def processMyArgs():
	global randSeed
	global runTime
	global logLimit
	global loopCount
	global dmaMode
	global r64Mode
	global swDebug
	global pcieWarn
	err = 0
	argc = 0
	numargs = len(sys.argv)
	if (numargs < 2): err = 1
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1): continue

		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if   (cmd == "-sysdefault"):
                                sysMode = 0
			elif (cmd == "-swdebug"):
                                swDebug = 1
			elif (cmd == "-nopciewarn"):
                                pcieWarn = 0
			else: err = processControl(arg)
		elif (len(asplit) != 2): err = 1			
		elif (cmd == "-seed"):      randSeed  = int(asplit[1])
		elif (cmd == "-runtime"):   runTime   = int(asplit[1])
		elif (cmd == "-loglimit"):  logLimit  = int(asplit[1])
		elif (cmd == "-loopcount"): loopCount = int(asplit[1])
		elif (cmd == "-dmamode"):   dmaMode   = int(asplit[1])!= 0
		elif (cmd == "-r64mode"):   r64Mode   = int(asplit[1])!= 0
		else: err = 1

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
if swDebug:
	TesterBus.tbus.socketReadTimeout(-1) # For SW debug disable timeout.
	print("Cap Timeout disabled.")
	
TesterBus.tbus.setS("ContextName","BusSmash")

def isDfa(registerBus):
	name = registerBus.getName()
	if name[-4: -1] == "DFA":
		return True
	return False

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
def lfsrThrottle(rsrcName,val):
	rsrc = TesterBus.Resource(rsrcName)
	reg = TesterBus.Register()
	regBus = rsrc.getRegisterBus()
	reg.setRegisterBus(regBus)
	if isDfa(regBus):
		print("  Programming DFA throttle to ", val)
		reg.write(0x1e00, 0x200 | (val << 4))
	else:
		print("  Programming LSFR throttle to ", val)
		reg.write(0xF4, (0x200000 + ((val&3) * 0x80000)))
	#val <<= THCTL.SEG1.CPIN.RSRC_MSK_P_SBUS_LFSR_SPD_OFFSET
	#val &=  THCTL.SEG1.CPIN.RSRC_MSK_P_SBUS_LFSR_SPD
	#reg.write(THCTL.SEG1.CPIN.RSRC_MSK_P,
	#(THCTL.SEG1.CPIN.RSRC_MSK_P_SBUS_LFSR_SPD_WE | val))

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
def staticRunIt(obj,dmy):
	obj.run()
	
class SmasherThread:
	"""Simple thread mechanism for BusSmash harness."""

	def __init__(self):
		self._allOk = 0

	def isOK(self):
		return self._allOk
	
	def _createCap(self, aname):
		"""Create a new thread based Cap interface (new Socket)."""
		self._cap = CAP.CapArea(aname,0,CAP.CapSocket(0,0))
		if swDebug: self._cap.socketReadTimeout(-1)
		else: self._cap.socketReadTimeout(runTime*2+5)

	def startTest(self):
		self._strLock.release()  # Set to go.

	def waitForTest(self):
		self._donLock.acquire()  # Wait for done flag.
		self._runLock.acquire()  # Wait for run flag, should be no-op
		
	def startupWait(self):
		self._donLock.acquire()  # Wait for done flag.
		
	def createThread(self):
		self._strLock = _thread.allocate_lock() # Locks start as released
		self._runLock = _thread.allocate_lock()
		self._donLock = _thread.allocate_lock()
		self._runLock.acquire() # Acquire running event
		self._donLock.acquire() # Acquire done flag.
		# Set for thread to access this object via the execution method.
		self._tId = _thread.start_new_thread(staticRunIt,(self,0))
		self._runLock.acquire()  # Wait for run flag.
		
#--------------------------------------
class DiagEngineThread(SmasherThread):
	"""DiagEngine(Reg/Hyd) control item for the BusSmash mechanism."""

	def __init__(self):
		SmasherThread.__init__(self)
		
	def run(self):
		"""Cap area represents RegTest/HydTest to run."""
		global error
		self._strLock.acquire()                  # Wait for go signal.
		self._allOk = 1
		self._runLock.release()                  # Signal we are running.
		self._donLock.release()                  # Signal we are ready to run.
		while(abort == 0):    # Run until signaled to shutDown.
			self._strLock.acquire()              # Wait for go signal.
			self._runLock.release()              # Signal we are running.
			try:		
				self._cap.invoke("Run")

			except Exception as msg:
				print("DiagEngineThread.run: Thread %s got exception, continuing." % (self.testName))
				print(msg)
				self._allOk = 0
				error = 1

			self._donLock.release()              # Signal test is done.

	def startHour(self):
		return self._cap.getD("StartHour")

	def endTime(self):
		return self._cap.getD("EndTime")

	def failTime(self):
		if (self._cap.getI("FailCount") == 0): return 0
		return self._cap.getD("StartHour")
	
	def cpuUsage(self):
		return self._cap.getD("CpuUsage")

	def writeBytes(self):
		return self._cap.getD("WrBytes")

	def readBytes(self):
		return self._cap.getD("RdBytes")

	def getAndDisplayResults(self):
		fcount = self._cap.getI("FailCount")
		osId = self._cap.getLL("CapArea.OsThreadId")
		print("########################################################################################")
		print(("+ RegTest results for thread: "+self.testName
			   +", startHour= "+repr(self.startHour())
			   +", testTime= "+repr(self.endTime())
			   +", failCount= "+repr(fcount) 
			   +", cpuUsed= "+repr(self.cpuUsage())
			   +", Id#"+repr(self._tId)+", OsId= "+repr(osId) ))
		print("+-----------------------------------")
		print(self._cap.getS("OutputLog"))
	    #print cap.getI("RunningTime"),
		#print cap.getS("DisplayTables")
		return fcount

#---------------------------------
#---------------------------------
class RegSmash(DiagEngineThread):
	"""RegTest control item for the BusSmash mechanism."""

	def __init__(self, tstName, rsrcName, busName, params):
		DiagEngineThread.__init__(self)
		self.testName = tstName
		busSel = ""
		if (busName):
			self.testName += '.'+busName
			busSel = ", Bus: "+busName
		print("PIO-Reg ThreadSetup: ", self.testName, params, ", Rsrc:", rsrcName, busSel)
		self.testName += ".Reg"
		self._rsrcName = rsrcName
		self._busName = busName	
		self._createCap("DiagSupport.RegisterTest")
		self._cap.setS("TestFlags","TestByPairs,CheckXTalk")
		self._cap.setI("RunningTime",runTime)
		self._cap.setI("LogLimit",logLimit)
		self._cap.setS("OutputLog","-")
		self._cap.setS("Resource",rsrcName)
		if (busName): self._cap.setS("Select.BusName",busName)
		self._cap.setS("Select.Modules",params[0])
		for val in params[1:]:
			tval = val.split('=')
			if (len(tval) != 2):
				print("** Invalid token=value in param list, parm=", val)
				return # skip createThread so _allOk stays 0
			try:
				self._cap.setS(tval[0],tval[1])
			except:
				print("** CapError handling token=value in param list, parm=", val)
				return # skip createThread so _allOk stays 0

		self.createThread()

#---------------------------------
class HydSmash(DiagEngineThread):
	"""HydTest control item for the BusSmash mechanism."""
	
	def __init__(self, tstName, rsrcName, busName, params):
		DiagEngineThread.__init__(self)
		self.testName = tstName
		busSel = ""
		if (busName):
			self.testName += '.'+busName
			busSel = ", Bus: "+busName
		print("Hydrant ThreadSetup: ", self.testName, params, ", Rsrc:", rsrcName, busSel)
		self.testName += "."+params[0]
		self._rsrcName = rsrcName
		self._busName = busName
		self._createCap("DiagSupport.HydrantTest")
		self._cap.setI("RunningTime",runTime)
		self._cap.setS("OutputLog","-")
		self._cap.setI("LogLimit",logLimit)
		self._cap.setS("Resource",rsrcName)
		if (busName): self._cap.setS("Select.BusName",busName)
		self._cap.setI("Select.TestSize",int(params[1]))
		self._cap.setS("Select.Hydrant",params[0])
		for val in params[2:]:
			tval = val.split('=')
			if (len(tval) != 2):
				print("** Invalid token=value in param list, parm=", val)
				return # skip createThread so _allOk stays 0
			try:
				if (tval[0]=="Throttle"):
					lfsrThrottle(rsrcName,int(tval[1]))
				else:
					self._cap.setS(tval[0],tval[1])

			except:
				print("** CapError handling token=value in param list, parm=", val)
				return # skip createThread so _allOk stays 0
					
		self.createThread()

#---------------------------
class TagSmash(SmasherThread):
	"""Tagger item for the BusSmash mechanism."""
	
	def __init__(self, tstName, rsrcName, params):
		SmasherThread.__init__(self)
		self.testName = tstName+".Tagger"
		self._rsrcName = rsrcName
		self._createCap("TesterBus")
		self._cap.setS("Resource.Name",rsrcName)
		self._tagList = []
		self._startTime =0
		self._endTime =0
		self._cpuUsage =0
		self._loopCount =0
		self._minDly =0
		self._maxDly =0
		self._tagDly = 0.0001  # default to 100us.
		rItr = self._cap.getArea("Resource.SegmentRsrcIter")
		more = rItr.getB("AtEnd") == 0
		while more:
			bus = rItr.getArea("RegisterBus")
			reg = self._cap.getArea("Register")
			reg.setArea("RegisterBus",bus)
			if bus.getB("CAP.CPI.RegBus.IsValid"):
				self._tagList.append((reg,bus))
			more = rItr.getB("IncNext")

		for val in params:
			tval = val.split('=')
			if (len(tval) == 2 and tval[0] == "Delay"):
				self._tagDly = float(tval[1])
			else:
				print("** Invalid token=value in param list, parm=", val)
				return # skip createThread so _allOk stays 0

		print("MirrorTagger ThreadSetup: ", tstName, params, ", Rsrc:", rsrcName, ", numSegs:", len(self._tagList))
		self.createThread()

	def run(self):
		"""tagList represents segment list to run TagsOn."""
		global error
		self._strLock.acquire()         # Wait for go signal.
		self._runLock.release()         # Signal we are running.
		self._donLock.release()         # Signal we are ready to run.
		self._allOk = 1					# Running in thread, allOk to go.
		while(abort == 0):              # Run until signaled to shutDown.
			self._strLock.acquire()              # Wait for go signal.
			self._runLock.release()              # Signal we are running.
			self._loopCount =0
			self._minDly =0
			self._maxDly =0
			ttime = self._cap.getD("CapArea.PerfTime")
			self._startTime = ttime
			while(abort == 0):
				try:		
					self._loopCount += 1
					for tag in self._tagList:
						tag[0].setD("TagDelay",self._tagDly)
					for tag in self._tagList:
						tag[0].invoke("HWContext.Delay.Wait")

				except Exception as msg:
					print("TagSmash.run: Thread %s got exception, continuing." % (self.testName))
					print(msg)
					self._allOk = 0
					error = 1

				etime = self._cap.getD("CapArea.PerfTime")
				itime = etime - ttime
				if (self._minDly == 0):
					self._minDly = itime
					self._maxDly = itime
				if (self._maxDly < itime): self._maxDly = itime
				if (self._minDly > itime): self._minDly = itime

				self._endTime = etime
				ttime = etime

				# check runTime after each pass to assure atleast 1 run is made.
				if (runTime < self._endTime - self._startTime):
					break

			self._donLock.release()              # Signal test is done.

	def startHour(self):
		return self._startTime/3600

	def endTime(self):
		return self._endTime - self._startTime

	def failTime(self):
		return 0
	
	def cpuUsage(self):
		return 0

	def writeBytes(self):
		return 0

	def readBytes(self):
		return 0

	def getAndDisplayResults(self):
		osId = self._cap.getLL("CapArea.OsThreadId")
		print("########################################################################################")
		print(("+ RegTest results for thread: "+self.testName
			   +", startHour= "+repr(self.startHour())
			   +", testTime= "+repr(self.endTime())
			   +", Id#"+repr(self._tId)+", OsId= "+repr(osId) ))
		print("+-- LoopCount=", self._loopCount, ", MinDly=", self._minDly, ", Max=", self._maxDly, ", Programmed=", self._tagDly, "-------")
		for tag in self._tagList:
			estr = ""
			try:
				nkey = tag[1].requestS ("Name")
				dkey = tag[1].requestLL("CAP.CPI.RegBus.MirrorData")
				tkey = tag[1].requestI ("CAP.CPI.RegBus.CurrentTag")
				print("    Segment %s, Tag= %d, Mirror= %s" % (tag[1].retrieveS(nkey),
									       tag[1].retrieveI(tkey),
									       TesterBus.CAP.phex(tag[1].retrieveLL(dkey))))
			except Exception as msg:
				estr = str(msg)
				print("Could not get mirror data for ", nkey, " exception = ", estr)
		print()
		return 0

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
def	setOverrides():
	allPins = TesterBus.Resource("AllSystemResources")
	typeItr = allPins.getInstrTypeRsrcIter()
	cpiSet=0
	dmdSet=0
	while not typeItr.atEnd():
		ritem = typeItr.getFirstRsrcItem()
		instr = ritem.getInstrument()
		buslist = instr.listRegisterBuss()

		if "seg1" in buslist: # See if Phoenix based instrument (native / adapted)
			if not cpiSet:
				cpiSet = 1
				segbus1 = instr.getRegisterBus("seg1")
				if (useMode):
					if (dmaMode):
						segbus1._cap.setS("CAP.CPI.RegBus.Enable","RDMA,WDMA,SDMA,ADMA")
					else:
						segbus1._cap.setS("CAP.CPI.RegBus.OverRide","RDMA,WDMA,SDMA,ADMA")
						if (r64Mode):
							segbus1._cap.setS("CAP.CPI.RegBus.Enable","R64")
						else:
							segbus1._cap.setS("CAP.CPI.RegBus.OverRide","R64")
				print("CPI.RegBus overridden: ", segbus1._cap.getS("CAP.CPI.RegBus.OverRide"))
				print("CPI.RegBus enabled: ", segbus1._cap.getS("CAP.CPI.RegBus.Enable"))

		elif "DmdBus" in buslist: # See if Dmd system type
			if not dmdSet:
				dmdSet = 1
				dmdbus = instr.getRegisterBus("DmdBus")
				if (useMode):
					if (dmaMode):
						dmdbus._cap.setS("CAP.DMD.RegBus.Enable","RDMA,WDMA")
					else:
						dmdbus._cap.setS("CAP.DMD.RegBus.OverRide","RDMA,WDMA")
				print("DMD.RegBus overridden: ", dmdbus._cap.getS("CAP.DMD.RegBus.OverRide"))
				print("DMD.RegBus enabled: ", dmdbus._cap.getS("CAP.DMD.RegBus.Enable"))

		next(typeItr)

def displayConfig(cap, name):
	instrTbl = []
	allPins = TesterBus.Resource("AllSystemResources")
	typeItr = allPins.getInstrTypeRsrcIter()
	while (typeItr.atEnd() == 0):
		tRsrc = typeItr.getResource()

		cap.setArea("RegisterTest.Resource",tRsrc._cap)
		cap.setS("RegisterTest.Select.BusName","*")
		cap.setS("HydrantTest.Select.BusName","*")
		aBuss = cap.getS("RegisterTest.Select.BusName")
		aMods = cap.getS("RegisterTest.Select.Modules")
		cap.setArea("HydrantTest.Resource",tRsrc._cap)		
		aHyds = cap.getS("HydrantTest.Select.Hydrant")
		if (len(aMods)+len(aHyds) > 0):
			slots = []
			slotItr = tRsrc.getSlotRsrcIter()
			slotRsrc = slotItr.getResource()
			while (slotItr.atEnd() == 0):
				slots.append(slotItr.getIterName())
				next(slotItr)

			segs = []
			segItr = slotRsrc.getSegmentRsrcIter()
			while (segItr.atEnd() == 0):
				sbus = segItr.getRegisterBus()
				segs.append(sbus.getName().split('.')[-1])
				next(segItr)
			
			if aBuss:
				for bus in aBuss.split(','):
					if not bus in segs:
						segs.append(bus)
				
			targ = (typeItr.getIterName(),slots,segs,aMods,aHyds)
			instrTbl.append(targ)
		next(typeItr)

	print(name+": numInstr="+repr(len(instrTbl)))
	for entry in instrTbl:
		print("%12s :: "%(entry[0])+repr(entry[1])+' '+repr(entry[2])+" ==> "+entry[3]+" \ "+entry[4])
	print("")

def createTestThreads():
	tList = []
	errs = 0
	nextLine=1
	for entry in controlTable:
		lineNum = nextLine
		nextLine += 1
		if (len(entry) < 4):
			print("** Invalid param count, controlFile line", lineNum, " == ", entry)
			errs = 1
			continue # look at all whole file before giving up
		
		tstRsrc  = TesterBus.Resource(entry[1])
		tstName  = entry[1]
		rsrcName = entry[1]
		busName  = entry[2]
		if (entry[2] == '-'): busName = 0
		elif (len(entry[2]) > 0):
			segItr = tstRsrc.getSegmentRsrcIter()
			while (segItr.atEnd() == 0):
				segName = segItr.getRegisterBus().getName()
				if (entry[2] == segName.split('.')[-1]):
					tstName  = segName
					rsrcName = segItr.getIterName()
					tstRsrc  = segItr.getResource()
					busName  = ""
					break
				next(segItr)

		if (tstRsrc.isEmpty()):
			print("** Invalid resource, controlFile line", lineNum, " == ", entry)
			errs = 1
			continue # look at all whole file before giving up

		tinfo = 0
		if   (entry[0] == "Reg"): tinfo = RegSmash(tstName,rsrcName,busName,entry[3:])
		elif (entry[0] == "Hyd"): tinfo = HydSmash(tstName,rsrcName,busName,entry[3:])
		elif (entry[0] == "Tag"): tinfo = TagSmash(tstName,rsrcName,entry[3:])
		else:
			print("** Invalid testType, controlFile line", lineNum, " == ", entry)
			errs = 1
			continue # look at all whole file before giving up
		
		if (tinfo and tinfo.isOK()):
			tList.append(tinfo)
		else:
			print("** Invalid setup, controlFile line", lineNum, " == ", entry)			
			errs = 1
			continue # look at all whole file before giving up

	if (errs): return 0
	return tList		

#--------------------------------------------------------------------------------------
def engVal(val,nsp=1):
	sflg = " "
	if (val < 0): 
		sflg = "-"
		val = -val

	if   (val >= 1000000000000.0):
		suf= "T"
		val /= 1000000000000.0
	elif (val >= 1000000000.0):
		suf= "G"
		val /= 1000000000.0
	elif (val >= 1000000.0):
		suf= "M"
		val /= 1000000.0
	elif (val >= 1000.0):
		suf= "k"
		val /= 1000.0
	elif (val >= 1.0):
		if nsp: suf= " "
		else:   suf= ""
	elif (val >= 0.001):
		suf= "m"
		val *= 1000.0
	elif (val >= 0.000001):
		suf= "u"
		val *= 1000000.0
	elif (val >= 0.000000001):
		suf= "n"
		val *= 1000000000.0
	elif (val >= 0.000000000001):
		suf= "p"
		val *= 1000000000000.0
	elif (val >= 0.000000000000001):
		suf= "f"
		val *= 1000000000000000.0
	elif (val >= 0.000000000000000001):
		suf= "a"
		val *= 1000000000000000000.0
	else:
		if nsp: suf= " "
		else:   suf= ""
		val = 0.0

	if   (val >= 100.0): sval = ("%3.2f" % val)
	elif (val >=  10.0): sval = ("%2.3f" % val)
	elif (val >    0.0): sval = ("%1.4f" % val)
	else:                sval = ("   %1.1f" % val)
	return sflg+sval+suf
		
def displayTimeTable(sList):
	tTable = []
	ftime = 1e25
	ltime = 0
	nlen  = 0
	for item in sList:
		name = item.testName
		if (len(name) > nlen):
			nlen = len(name)
		sval = item.startHour()
		if (sval < ftime):
			ftime = sval
		val = (name,sval,
			   item.endTime(),
			   item.failTime(),
			   item.cpuUsage(),
			   item.writeBytes(),
			   item.readBytes())
		tTable.append(val)

	if(nlen > 48):
		nlen = 48

	# Convert start from hour mark back to a normalized seconds value.
	for item in tTable:
		etime = item[2] + ((item[1] - ftime) * 3600)
		if (etime > ltime):
			ltime = etime

	ttlWr  = 0
	ttlRd  = 0
	ttlCpu = 0
	tt2Wr  = 0
	tt2Rd  = 0
	tt2Cpu = 0
	print(" Time/Thread overlap map: TotalTime = "+repr(ltime)+" seconds")
	if ltime == 0: ltime = 10000000000000000.0
	tlsb = ltime / 80
	for item in tTable:
		execTime = item[2] # execution (wall) time for item
		if execTime == 0: execTime = 10000000000000000.0
		pctCpu = (item[4] / execTime) * 100.0 # Percent CPU time.
		bsWr  = item[5] / execTime # write MBSec
		bsRd  = item[6] / execTime #  read MBSec
		ttlCpu += pctCpu
		tt2Cpu += item[4] # Cpu time used.
		ttlWr  += item[5] # bytes written
		ttlRd  += item[6] # bytes read
		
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
		print(("   %48s = %s%% %sBs %sBs : %s"%(pname,engVal(pctCpu,0),engVal(bsWr),engVal(bsRd),smsg)))

	print((" Totals: Elapsed=%7.3f, Cpu=%7.2f%%, Wr/Rd= %sBs / %sBs, Effective Rate= %sBs" %
		   (ltime, ttlCpu, engVal(ttlWr/ltime), engVal(ttlRd/ltime), engVal((ttlWr+ttlRd)/ltime))))

#--------------------------------------------------------------------------------------
def displayTimeTablePre(sList):
	tTable = []
	ftime = 1e25
	ltime = 0
	nlen  = 0
	for item in sList:
		name = item.testName
		if (len(name) > nlen):
			nlen = len(name)
		sval = item.startHour()
		if (sval < ftime):
			ftime = sval
		val = (name,sval,
			   item.endTime(),
			   item.failTime(),
			   item.cpuUsage(),
			   item.writeBytes(),
			   item.readBytes())
		tTable.append(val)

	if(nlen > 48):
		nlen = 48

	# Convert start from hour mark back to a normalized seconds value.
	for item in tTable:
		etime = item[2] + ((item[1] - ftime) * 3600)
		if (etime > ltime):
			ltime = etime

	ttlWr  = 0
	ttlRd  = 0
	ttlCpu = 0
	print(" Time/Thread overlap map: TotalTime = "+repr(ltime)+" seconds")
	if ltime == 0: ltime = 10000000000000000.0
	tlsb = ltime / 80
	for item in tTable:
		ttlCpu += item[4] # Cpu time used.
		ttlWr  += item[5] # bytes written
		ttlRd  += item[6] # bytes read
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
		print(("   %48s = %ss %ss %sB %7sB : %s"%(pname,engVal(item[2],0),engVal(item[4],0),engVal(item[5]),engVal(item[6]),smsg)))

	mbSec = ((ttlWr + ttlRd) / ltime) / 1000000.0
	print((" Totals: Elapsed= %7.3f, Cpu= %7.3f, Wr/Rd Bytes= %s / %s, Effective Rate= %7fMB/Sec" %
		   (ltime, ttlCpu, engVal(ttlWr), engVal(ttlRd), mbSec)))

#--------------------------------------------------------------------------------------
#--------------------------------------------------------------------------------------
def doTest():
	global error
	global randSeed
	# Get main area using default CapSocket obtained for TesterBus area.
	main = CAP.CapArea("DiagSupport")
	if (randSeed == 0):
		randSeed = main.getI("CapArea.PerfCount")
	main.setI("RegisterTest.RandomSeed",randSeed)

	setOverrides()
	displayConfig(main, "SystemConfig: RandomSeed= "+repr(randSeed))

	startList = createTestThreads()
	if not startList:
		print("Bad setup, aborting test.")
		return

	# Assure all items are ready to run.
	for item in startList:
		item.startupWait()

	# Set Soft (Correctable) errors to be warnings.
	if (pcieWarn):
                TesterBus.tbus.setS("Debug.Env.Name", "CORE_PCIE_SOFTERR_WARNING")
	serrVal = TesterBus.tbus.getS("Debug.Env.Value")
	if (not serrVal or (int(serrVal) == 0)):
		TesterBus.tbus.setS("Debug.Env.Value","1")

	# Capture any pre-test bus type errors.
	preErrs = TesterBus.tbus.getS("ErrorStatus")
	if (len(preErrs) > 0):
		print()
		print("PreTest", preErrs)

	failCount = 0
	runCount  = 0
	priorFail = 0
	while (runCount < loopCount):
		runCount = runCount +1
		iterFails = 0
		# Kick off all threads at as close to same time as possible.
		for item in startList:
			item.startTest()

		# Wait for all threads to finish.
		for item in startList:
			item.waitForTest()

		# Wait for all threads to finish.
		for item in startList:
			iterFails += item.getAndDisplayResults()

		busErrs = TesterBus.tbus.getS("ErrorStatus")
		if (len(busErrs) > 0):
			print("****************************************************************************************")
			# Capture any post-test bus type errors.
			print("****TestInduced", busErrs)
			iterFails += 1

		msg = ""
		if (iterFails):
			msg += ", with fails"
			failCount +=1
		if (priorFail): msg += ", prior failing Run#"+repr(priorFail)+", "+repr(failCount)+" failing Runs"
		if (iterFails):
			print("@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@@")
		else:
			print("========================================================================================")
		print(" BusSmash Run#"+repr(runCount)+" ran on", len(startList), "threads"+msg)
		if (len(startList) > 1):
			displayTimeTable(startList)
			#displayTimeTablePre(startList)
		print()
		if (iterFails):
			priorFail = runCount

	error = failCount

	# Restore Soft (Correctable) error setting if needed.
	if (not serrVal or (int(serrVal) == 0)):
		TesterBus.tbus.setS("Debug.Env.Name", "CORE_PCIE_SOFTERR_WARNING")
		TesterBus.tbus.setS("Debug.Env.Value",serrVal)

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
emsg = ", numThreads="+repr(len(controlTable))

print("BusSmash startup: ThreadId:"+repr(_thread.get_ident())+emsg)

doIt(doTest,"BusSmash")
emsg = "     No errors detected"
if (error != 0):
	emsg = "  ** Error(s) detected"
print("BusSmash-TestDone: ThreadId:"+repr(_thread.get_ident())+emsg)
