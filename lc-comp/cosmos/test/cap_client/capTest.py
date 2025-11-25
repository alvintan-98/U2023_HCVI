#! /usr/bin/python

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

import CAP
print "Simple Python Cap test"

#--------------------------------------------------------------
#--------------------------------------------------------------
class SecondsValue:
	def __init__(self,v):
		self._val = v

	def __str__(self):
		tval = self._val
		pval = self._val
		echar = ''

		numdigs = 7 # See how many digits to print.
		if (tval < 0.0): tval = -tval;  # handle negative value

		if (tval <= 1e-15):
			return " %*.*gs " % (numdigs+2, numdigs, 0)

		if (tval >= 1.0): # do a binary search to quickly figure out the range
			if (tval >= 1e+6):
				if (tval >= 1e+9):
					if (tval >= 1e+12):
						pval *= 1e-12
						echar = 'T'
					else:
						pval *= 1e-9
						echar = 'G'
				else:
					pval *= 1e-6
					echar = 'M'
			elif (tval >= 1e+3):
				pval *= 1e-3
				echar = 'k'
		elif (tval >= 1e-6):
			if (tval >= 1e-3):
				pval *= 1e+3
				echar = 'm'
			else:
				pval *= 1e+6
				echar = 'u'
		elif (tval >= 1e-9):
			pval *= 1e+9
			echar = 'n'
		elif (tval >= 1e-12):
			pval *= 1e+12
			echar = 'p'
		else:
			pval *= 1e+15
			echar = 'a'

		str = "%*.*g" % (numdigs+2, numdigs, pval)
		str += echar
		str += 's'
		if (len(echar)==0): str += ' '
		return str

#--------------------------------------------------------------
#--------------------------------------------------------------
class LoopTimer:
	def __init__(self, nm, cp):
		self._name = nm+" : "
		self._cap  = cp
		self._duration = 0.0
		self._loops = 0
		self._count = 0

	def __str__(self):
		if (self._loops <= 0): return self._name+"Empty loopTimer"
		durTime = SecondsValue(self._duration)
		avgTime = SecondsValue(self._duration/self._loops)
		if (self._loops == 1): return self._name+str(durTime)
		return self._name+str(durTime)+" / "+str(self._loops)+" = "+str(avgTime)

	def loop(self,init):
		if (self._count > 0): self._count -= 1
		else:
			self._count = init
			self._loops = init
			self._duration = self._cap.getD("PerfTime")

		if (self._count > 0):
			return 1

		self._duration = self._cap.getD("PerfTime") - self._duration
		return 0

#--------------------------------------------------------------
#--------------------------------------------------------------
def speedCheck(cap, tcap):
	facsT = LoopTimer("  Factory setI", tcap);
	facsI = LoopTimer("  Factory setI", tcap);
	facsD = LoopTimer("  Factory setD", tcap);
	facsS = LoopTimer("  Factory setS", tcap);
	facgI = LoopTimer("  Factory getI", tcap);
	facgD = LoopTimer("  Factory getD", tcap);
	facgS = LoopTimer("  Factory getS", tcap);
	
	dvrsI = LoopTimer("  Driver  setI", tcap);
	dvrsD = LoopTimer("  Driver  setD", tcap);
	dvrsS = LoopTimer("  Driver  setS", tcap);
	dvrgI = LoopTimer("  Driver  getI", tcap);
	dvrgD = LoopTimer("  Driver  getD", tcap);
	dvrgS = LoopTimer("  Driver  getS", tcap);

	ltCache = LoopTimer("  cache-Set   ", tcap);
	ltRetrv = LoopTimer("  retrieve-Get", tcap);

	cap.setD("HWContext.Delay.Wait",0.02) # wait 20ms

	iterations=1000

	ival=1234820
	dval=-1239.120813
	sval="wouroutworutwou"

	while (facsT.loop(iterations)): cap.setI("Fac.TestI", ival)
	while (facsI.loop(iterations)): cap.setI("Fac.TestI", ival)
	while (facsD.loop(iterations)): cap.setD("Fac.TestD", dval)
	while (facsS.loop(iterations)): cap.setS("Fac.TestS", sval)
	while (dvrsI.loop(iterations)): cap.setI("Dvr.TestI", ival)
	while (dvrsD.loop(iterations)): cap.setD("Dvr.TestD", dval)
	while (dvrsS.loop(iterations)): cap.setS("Dvr.TestS", sval)

	while (facgI.loop(iterations)): cap.getI("Fac.TestI")
	while (facgD.loop(iterations)): cap.getD("Fac.TestD")
	while (facgS.loop(iterations)): cap.getS("Fac.TestS")
	while (dvrgI.loop(iterations)): cap.getI("Dvr.TestI")
	while (dvrgD.loop(iterations)): cap.getD("Dvr.TestD")
	while (dvrgS.loop(iterations)): cap.getS("Dvr.TestS")

	while (ltCache.loop(iterations)):
		cap.cacheI("Fac.TestI", ival)
		cap.cacheD("Fac.TestD", dval)
		cap.cacheS("Fac.TestS", sval)
		cap.cacheI("Dvr.TestI", ival)
		cap.cacheD("Dvr.TestD", dval)
		cap.setS("Dvr.TestS", sval)

	id=[0,0,0,0,0,0]
	while (ltRetrv.loop(iterations)):
		id[0] = cap.requestI("Fac.TestI")
		id[1] = cap.requestD("Fac.TestD")
		id[2] = cap.requestS("Fac.TestS")
		id[3] = cap.requestI("Dvr.TestI")
		id[4] = cap.requestD("Dvr.TestD")
		id[5] = cap.requestS("Dvr.TestS")
		cap.retrieveI(id[0])
		cap.retrieveD(id[1])
		cap.retrieveS(id[2])
		cap.retrieveI(id[3])
		cap.retrieveD(id[4])
		cap.retrieveS(id[5])

	print " Transaction timing:"
	print facsT
	print facsI
	print facsD
	print facsS
	print dvrsI
	print dvrsD
	print dvrsS
	print facgI
	print facgD
	print facgS
	print dvrgI
	print dvrgD
	print dvrgS
	print ltCache
	print ltRetrv

def dataCheck(cap):
	valI = cap.getI("Dvr.TestI")
	valD = cap.getD("Dvr.TestD")
	valO = cap.getO("Dvr.TestI")
	valS = cap.getS("Dvr.TestS")
	print "  ValI = ",valI,", ValD = ",valD,", ValO = ",valO,", ValS = ",valS
	cap.setI("Dvr.TestI", 1203)
	cap.setD("Dvr.TestD", 10.281209910519391e-9)
	cap.setS("Dvr.TestS", "HodyDody")
	valI = cap.getI("Dvr.TestI")
	valD = cap.getD("Dvr.TestD")
	valO = cap.getO("Dvr.TestI")
	valS = cap.getS("Dvr.TestS")
	print "  ValI = ",valI,", ValD = ",valD,", ValO = ",valO,", ValS = ",valS
	cap.setI("Dvr.TestI", 238028);
	cap.setD("Dvr.TestD", -51.01234567890123456789e-7);
	cap.setD("Dvr.TestD", -51.012345678901e-7);
	cap.setD("Dvr.TestD", -51.01234e-7);
	cap.setD("Dvr.TestD", -51.012e-7);
	cap.setS("Dvr.TestS", "leylaone;a;nelpDody");
	valI = cap.getI("Dvr.TestI")
	valD = cap.getD("Dvr.TestD")
	valO = cap.getO("Dvr.TestI")
	valS = cap.getS("Dvr.TestS")
	print "  ValI = ",valI,", ValD = ",valD,", ValO = ",valO,", ValS = ",valS
	cap.setI("Dvr.TestI", -20228);
	cap.setD("Dvr.TestD", -31.02e12);
	cap.setS("Dvr.TestS", "joifgouwoufkjns;vna;nelpDody");
	valI = cap.getI("Dvr.TestI")
	valD = cap.getD("Dvr.TestD")
	valO = cap.getO("Dvr.TestI")
	valS = cap.getS("Dvr.TestS")
	print "  ValI = ",valI,", ValD = ",valD,", ValO = ",valO,", ValS = ",valS
	print "  AreaId= ",cap.getI("AreaId"),", ThreadId=",CAP.phex(cap.getLL("OsThreadId")),", ReadMode= ",cap.getS("ReadMode")

def arrayCheck(cap):
	dfltIArr= ( 0x2030,0x4010,0x6020,0x5886, 0x7132,0x8a3f,0x9f45,0xa913,
			   0xb132,0xba3f,0xc345,0xc913, 0xd132,0xda3f,0xdf45,0xe913, 0xf012 )
	dfltDArr= ( 0.128, 1.121, 2.4139, 3.1234, 4.541, 5.538, 6.124, 7.974, 8.104, 9.999,
			   10.12, 11.12, 12.413, 13.123, 14.54, 15.53, 16.12, 17.97, 18.11, 19.99,
			   20.18, 21.11, 22.419, 23.124, 24.51, 25.58, 26.14, 27.94, 28.14, 29.99, 30.81 )

	psize = cap.getI("Dvr.Index")
	cap.setIarray("Dvr.TestI", 0, dfltIArr)
	nsize = cap.getI("Dvr.Index")
	cap.setI("Dvr.Index", 0)
	ival0 = cap.getI("Dvr.TestI")
	cap.setI("Dvr.Index", nsize-1)
	ival1 = cap.getI("Dvr.TestI")
	print "  preSize=",psize,", newSize=",nsize,", expSize=",len(dfltIArr),", Arr[0]=",ival0,", Exp[0]=",dfltIArr[0],", Arr[x]=",ival1,", Exp[x]=",dfltIArr[len(dfltIArr)-1]

	cap.setDarray("Dvr.TestD", 0, dfltDArr)
	nsize = cap.getI("Dvr.Index")
	cap.setI("Dvr.Index", 0)
	dval0 = cap.getD("Dvr.TestD")
	cap.setI("Dvr.Index", nsize-1)
	dval1 = cap.getD("Dvr.TestD")
	print "  preSize=",psize,", newSize=",nsize,", expSize=",len(dfltDArr),", Arr[0]=",dval0,", Exp[0]=",dfltDArr[0],", Arr[x]=",dval1,", Exp[x]=",dfltDArr[len(dfltDArr)-1]

#----------------------------------------------------------------------
# Main run routine.
server = "" # Default to local host
port   = 0
if len(sys.argv)>1: server = sys.argv[1]      # First arg is the servername.
if len(sys.argv)>2: port   = int(sys.argv[2]) # Second arg is the port#

cap = CAP.CapArea("",0,CAP.CapSocket(server,port))

if (len(server)==0): server="self"
print " Cap      created: area=", cap.getAreaName(), ", CapServer=", server+"["+str(port)+"]"

print " Help out:", cap.help("*")

tcap = cap.getArea("Config.Area")
cap.setAreaName("CapArea")
print " Cap: Position changed: area=", cap.getAreaName(), " timerCap=", tcap.getAreaName()

startT = tcap.getD("PerfTime")
print "   StartTime:", startT
speedCheck(cap, tcap)
dataCheck(cap)
arrayCheck(cap)
currT = tcap.getD("PerfTime")
print "   CurrTime:", currT, ", delta:", currT-startT

try:
	cap.setSarray('abd',0,['asouda','asouhdaohf','-108108083747975'])
	cap.setIarray('abd',0,['asouda','asouhdaohf','-108108083747975'])
	cap.setSarray('abd',0,['asouda','asouhdaohf','-108108083747975'])
	cap.setIarray('abd',0,['asouda','asouhdaohf','-108108083747975'])
except Exception, msg:
	print ""
	print "*********************"
	print "** Exception occured:", msg
	print ""
dataCheck(cap)
arrayCheck(cap)

currT = tcap.getD("PerfTime")
print "   EndTime:", currT, ", delta:", currT-startT
