#!/usr/bin/python3
import os, sys, time, datetime, string

IEspPath  = "C:\Introspect\IntrospectESP_3.5.55\Python"
ImageName = "SV3C_32C12G"

sys.path.append(IEspPath)

############################################################################
############################################################################
def _trim(str, trimWidth, dolower):
	if str[-1] == 'L': str = str[:-1]
	else: dolower = 1
	if trimWidth != 0: str = str[2:]
	if dolower: str = string.lower(str)
	if trimWidth < 0:
		while len(str) < -trimWidth: str = '0' + str
	elif trimWidth > 0:
		while len(str) < trimWidth: str = ' ' + str		
	return str
	
def _phex(val, trimWidth):
	if (val >= 0): return _trim(hex(val), trimWidth, 0)
	nval = -int(val)
	dolower=0
	if (nval <= 0xffffffff):
		nval ^= 0xffffffff
		dolower=1
	else: nval ^= 0xffffffffffffffff
	nval += 1
	return _trim(hex(nval), trimWidth, dolower)

def phex(val, trimWidth=0, grp=8, offs=""):
	"""Simple method to print hex values (unsigned) without sign character."""

	if type(val) == type(0):   return _phex(val, trimWidth)
	if type(val) == type(0):  return _phex(val, trimWidth)
	if type(val) == type(1.0): return _phex(int(val), trimWidth)

	str = ""
	sep = ""
	i = 0
	j = 0
	for elem in val:
		str += sep
		str += _phex(int(elem), trimWidth)
		i += 1
		j += 1
		if j >= grp:
			sep = "\n"
			sep += offs
			j = 0
		else: sep = " "
	return str

#############################
#############################
class ChanMaskIter:
	"""Simple mask iterator"""
	
	def _findNext(self):
		if self._curId == 0: return  # We have completed, no more to do.
		while self._curId <= self._mask:
			if (self._curId & self._mask) != 0: return  # We have found our position
			self._curId <<= 1  # Shift to next bit
		self._curId = 0 # curId GT mask, we are done.
	
	def __init__(self, mask):
		self._mask = mask
		self._curId = 1 # init to starting position
		self._findNext()
	
	def __next__(self):
		self._curId <<= 1 # Shift to next bit
		self._findNext()
	
	def getResource(self):
		return ChannelMask(self._curId)
	
	def atEnd(self):
		return self._curId == 0

#############################
class ChannelMask:
	"""Simple channel mask object"""
	
	def __init__(self, chanMask):
		self.myGroup = chanMask
	
	def getResourceItemIter(self):
		return ChanMaskIter(self.myGroup)
	
############################################################################
############################################################################
class HwRegAccess:
	"""SV3D Register access object"""

	def _waitForReady(self):
		if self._lastWReg != 0:
			msdly = 0
			if   self._lastWReg == 0x880: msdly = 600  # Clock commit
			elif self._lastWReg == 0x510: msdly = 150  # VSwing
			elif self._lastWReg == 0x620: msdly = 200  # Bert Sync
			elif self._lastWReg == 0x640: msdly = 900  # Strobe Sync
				
			if msdly: 
				if msdly > 800: time.sleep(4)
				else: time.sleep(1)
			#if msdly: self.iesp.waitForCurrentCommandProcessor(msdly*100.0,1)
			#else: self.iesp.waitForCurrentCommandProcessor()
			self._lastWReg = 0
	
	def __init__(self, myId, iesp):
		"""Initialize access to busA (Channels 1-16) or busB (Channels 17-32)"""
		self.busId = myId
		self.iesp  = iesp
		self.subPart = iesp.getNamesOfConnectedSubParts()[myId]
		self.target = 0
		self._lastWReg = 0
			
	def getBusName(self):
		return "SV3-Bus"+chr(ord('A')+self.busId)

	def setResource(self, chanMask):
		"""Select the specified channels"""
		self.write(0x0232, chanMask.myGroup)
	
	def write(self, addr, data):
		"""Write 32bit data value to address"""
		self.iesp.setCurrentSubPart(self.subPart)
		self._waitForReady()
		if addr == 0x232: self.target = 0
		stat = self.iesp.writeSubPartRegister(addr, self.target, data)
		self._lastWReg = addr
		#print "  regWrite:", stat, self.subPart, phex([addr, self.target, data])
		if addr == 0x232: self.target = data
	
	def read(self, addr):
		"""Read 32bit data value from address"""
		self.iesp.setCurrentSubPart(self.subPart)
		self._waitForReady()
		rvals = self.iesp.readSubPartRegister(addr, self.target)
		uval = int(0)
		for x in rvals:
			uval <<= 8
			uval |= x
		#print "  regRead:", self.subPart, phex([addr, self.target]), phex(uval)
		return uval

	def dmaWrite(self, addr, uarr):
		"""DmaWrite block of data to address"""
		self.iesp.setCurrentSubPart(self.subPart)
		self._waitForReady()

		bswap = (addr >= 0x400) or (addr == 0x304)
		dstr = ""
		for x in uarr:
			if bswap: dstr += phex(x,-8)
			else:
				for y in range(4):
					dstr += phex(x&0xff,-2)
					x >>= 8

		self.iesp.writeSubPartDataBlock(addr, self.target, dstr)
		#print "  dmaWrite:", self.subPart, phex([addr, self.target]), phex(uarr), " == ", dstr

	def dmaRead(self, addr, nvals):
		"""Read 64bit data value from address"""
		self.iesp.setCurrentSubPart(self.subPart)
		self._waitForReady()
		rvals = self.iesp.readSubPartDataBlock(addr, self.target, nvals*4)

		uarr=[]
		bswap = (addr >= 0x400) or (addr == 0x304)
		i = 0
		data = 0
		for x in rvals:
			if bswap:
				data <<= 8
				data |= (x & 0xff)
			else:
				data |= (x & 0xff) << (i*8)
				
			i += 1
			if i == 4:
				uarr.append(data)
				i = 0
				data = 0

		#print "  dmaRead:", self.subPart, phex([addr, self.target]), nvals, phex(uarr)
		return uarr
	
	def write64(self, addr, data):
		"""Write 64bit data value to address"""
		self.iesp.setCurrentSubPart(self.subPart)
		self._waitForReady()		
		dstr = phex(data,-16)
		self.iesp.writeSubPartDataBlock(addr, self.target, dstr)
		#print "  write64:", self.subPart, phex([addr, self.target]), phex(data), dstr
	
	def read64(self, addr):
		"""Read 64bit data value from address"""
		self.iesp.setCurrentSubPart(self.subPart)
		self._waitForReady()
		rvals = self.iesp.readSubPartDataBlock(addr, self.target, 8)
		uval = int(0)
		for x in rvals:
			uval <<= 8
			uval |= x
		#print "  read64:", self.subPart, phex([addr, self.target]), phex(rvals), uval
		return uval


############################################################################
############################################################################
class Sv3Main:
	"""Sv3 Main interface object"""

	def __init__(self):
		"""Initialize access to SV3 module"""
		
		# Connect to IESP interface
		from dftm.svt import initFormFactor
		self.iesp = initFormFactor(ImageName)
		self.iesp.connectViaFtdi()
		
		self.rsrcA = ChannelMask(0xffff)
		self.rsrcB = ChannelMask(0xffff)
		self.sv3a = HwRegAccess(0, self.iesp)
		self.sv3b = HwRegAccess(1, self.iesp)
	
	def isAlive(self):
		"""Return boolean true if the SV3 is accessable"""
		return self.iesp != 0

	def busyWait(self, name, etimeout=1, log=""):
		"""Do whatever is needed to wait for the SV3D BusyFlag (PinJ3.xxx)"""
		print("[%s] Wait for Proc ready..." % name)
		self.iesp.waitForCommandProcessors(etimeout*10000.0, 1)
		#self.iesp.waitForCommandProcessors(1200, 1)

	def doReflash(self):
		"""Do whatever is needed to trigger FPGA to reload from flash"""
		# OPTIONAL  Trigger reflash of SV3 module
		time.sleep(10) # allow 10 seconds to reflash 
		
	def usWait(self, dly):
		"""Do whatever is needed to wait for a microSec delay"""
		# OPTIONAL  Do a microsecond sleep operation.  Not sure time has this interface
		time.usleep(dly) 

	def getTimeMark(self):
		# OPTIONAL return high-resolution time value that can be used in A-B print statement
		return datetime.timedelta()

