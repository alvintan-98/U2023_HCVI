#!/usr/bin/python3

import sys, os

latest_build = os.getenv("LATEST_BUILD")
if (latest_build is not None):
	if (os.path.exists(latest_build + "/python")):
		sys.path.append(latest_build + "/python")

# Only use the first CAP server (cmiService or utlmon) since utlrt doesn't have all the FPGA information
os.environ["COSMOS_CAPPORT"] = "6620"

single = 0
speedchk = 0
scani2c = 0
disprsrc = 0
dispevnt = 0
dispnav  = 0

#--------------------------------------------------------------------------------------
usage = """ConfigDisplay:
Display system config.

Optional Parameters:
	-s        : single line display per instrument
	-speedchk : do python speed check on each slot
	-scani2c  : enable i2c scan on each instrument (with multi-temp read)
	-dispRsrc : Display resource setup
	-dispEvent: Display event capability & setup
	-dispNav  : Display cap navigation information
"""

def processMyArgs():
	global single
	global scani2c
	global speedchk
	global disprsrc
	global dispevnt
	global dispnav
	err = 0
	argc = 0
	for arg in sys.argv:
		argc = argc + 1
		if (argc <= 1):
			continue
		asplit = arg.split("=")
		cmd = asplit[0].lower()
		if (len(asplit) == 1):
			if   (cmd == "-s"):        single   = 1
			elif (cmd == "-single"):   single   = 1
			elif (cmd == "-scani2c"):  scani2c  = 1
			elif (cmd == "-speedchk"): speedchk = 1
			elif (cmd == "-dispnav"):  dispnav  = 1
			elif (cmd == "-disprsrc"): disprsrc = 1
			elif (cmd == "-dispevent"): dispevnt = 1
			else: err = 1
		elif (len(asplit) != 2): err = 1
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
def speedCheckSegX(rbus):
	reg = TesterBus.Register()
	reg.setRegisterBus(rbus)
	tcap = reg._cap.getArea("CAP.Config.Area")
	regW = LoopTimer("  RegWrite", tcap);
	regR = LoopTimer("   RegRead", tcap);
	regWR= LoopTimer("  RegWr/Rd", tcap);
	cacWR= LoopTimer("CacheWr/Rd", tcap);

	#tcap.setI("MicroSecDelay",20000) # wait 20ms
	iterations=100

	while (regW.loop(iterations)): reg.write(0xf8, 0x19293)

	while (regR.loop(iterations)): reg.read(0xfC)

	while (regWR.loop(iterations)):
		reg.write(0xf8, 0x19293)
		reg.read(0xfc)

	while (cacWR.loop(iterations)):
		reg._cap.cacheI("Function",0xf8)
		reg._cap.cacheI("Hw",0x19293)
		reg._cap.cacheI("Function",0xfc)
		reg._cap.getI("Hw")

	print()
	print(" Python Register timing:", rbus.getName())
	print(regW)
	print(regR)
	print(regWR)
	print(cacWR)

def speedCheckBigBus(rbus):
	reg = TesterBus.Register()
	reg.setRegisterBus(rbus)
	tcap = reg._cap.getArea("CAP.Config.Area")
	regW = LoopTimer("  RegWrite", tcap);
	regR = LoopTimer("   RegRead", tcap);
	regWR= LoopTimer("  RegWr/Rd", tcap);
	cacWR= LoopTimer("CacheWr/Rd", tcap);

	#tcap.setI("MicroSecDelay",20000) # wait 20ms
	iterations=100

	while (regW.loop(iterations)): reg.write(0, 0x19293)

	while (regR.loop(iterations)): reg.read(1)

	while (regWR.loop(iterations)):
		reg.write(0, 0x19293)
		reg.read(0)

	while (cacWR.loop(iterations)):
		reg._cap.cacheI("Function",0xf8)
		reg._cap.cacheI("Hw",0x19293)
		reg._cap.cacheI("Function",0xfc)
		reg._cap.getI("Hw")

	print()
	print(" Python Register timing:", rbus.getName())
	print(regW)
	print(regR)
	print(regWR)
	print(cacWR)

def dispInstr(instr, sId):
	if single:
		print(instr.display("Name")[:-1])
		return

	print("=======================================================")
	print(instr.display())
	regList = instr.listRegisterBuss()
	print("  RegBus's=",regList)
	print("  Eeprom's=",instr.listEeproms())
	i2cList = instr.listI2cBuss()
	print("  I2cBus's=",i2cList)

	try: # USB support starts in U5.1.B4
		usbPorts = instr.listUsbPorts()
		if (len(usbPorts)): print("  USB Ports=",usbPorts)
	except Exception as msg:
		pass

	if (speedchk and "Seg1" in rbusList):
		
		if "Seg1" in regList:
			speedCheckSegX(instr.getRegisterBus("Seg1"))
		elif "BigBus" in regList:
			speedCheckBigBus(instr.getRegisterBus("BigBus"))

	print()

	if (not scani2c): return
	if (not len(i2cList)): return
	if (i2cList[0] == "0"): return
	for i2cName in i2cList:
		i2c = instr.getI2cBus(i2cName)
		devs = i2c.getDevices()
		cols = i2c.getCollisions()
		print("  I2c:"+i2cName+" Devices= "+str(devs))
		if (cols): print("     Collisions= "+str(cols))

	print()
	time.sleep(0.2) # Allow time to get new samples, approx 100ms between according to LM75 spec
	print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
	time.sleep(0.2)
	print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
	time.sleep(0.2)
	print("  Temp:", instr.getBoardTemperature(0), instr.getBoardTemperature(1))
	print()

################################################
# MAIN:

print(TesterBus.tbus.getS("ErrorStatus"))

if (dispnav):
	lclMode = (TesterBus.CAP.getCapNavigator().getI("Server.ProcessId") ==
			   TesterBus.tbus.getI("CAP.RootNavigator.Server.ProcessId"))
	if not lclMode: print("Local Navigator:")
	print(TesterBus.CAP.getCapNavigator().getS("Display"))
	if not lclMode:
		print("TesterBus Navigator:")
		print(TesterBus.tbus.getS("CAP.RootNavigator.Display"))

rsrc = TesterBus.Resource("AllSystemResources")
iitr = rsrc.getSlotRsrcIter()

rsrc._cap.setS("CAP.InstrGeneric.Configurator.Name","*")
ucfgMods = rsrc._cap.getSarray("CAP.InstrGeneric.Configurator.Errors",0,0)
icfgErrs = rsrc._cap.getSarray("CAP.TesterBus.Instrument.ConfigErrors",0,0)
errStr=""
if (len(icfgErrs) > 0): errStr += (str(len(icfgErrs)) + " instrument config errors exist. ")
if (len(ucfgMods) > 0): errStr += (str(len(ucfgMods)) + " unconfigured modules detected.")

if single:
	print(TesterBus.tbus.getS("DisplaySlotTable"))
	if (errStr): print("**** ", errStr, " ****")
	print()
else:
	print(TesterBus.tbus.getS("DisplayConfig"))

	while not iitr.atEnd():
		dispInstr(iitr.getInstrument(), iitr.getSlotId())
		next(iitr)

	if (errStr): print("**** ", errStr, " ****")
	for umod in ucfgMods: print("  Unconfigured module:", umod)
	print()

	if (dispevnt):
		print("*******************************************************")
		print(TesterBus.tbus.getS("DisplayEventSetup"))
		print()
		rsrc = TesterBus.Resource("AllSystemResources")
		print(TesterBus.tbus.getS("Event.Capability.Display"))

	if (disprsrc):
		print("*******************************************************")
		print(TesterBus.tbus.getS("DisplayResourceSetup"))
