#* Requires python2.6 (or later)
#**************************************************************************    
# (c) Copyright 2010-2010 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    
import TesterBus

#-------------------------------------------------
#-------------------------------------------------
class MakeInstrument:
	"""Simple registrated object to create an Instrument object."""
	def makeInstr(self, cap):
		"""Create an Instrument object"""
		return Instrument(cap)

#register the Instrument creator to the TesterBus area.
TesterBus.instrCreator = MakeInstrument()

#-------------------------------------------------
#-------------------------------------------------
class Instrument(TesterBus.InstrConfig):
	"""Instrument information / access, obtainable from Resource or TesterBus table"""

	def __init__(self, cap):
		"""Instrument created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("Instrument not given cap interface")
		self._cap = cap

	def getBoardTemperature(self, cold=0):
		"""Returns board temperature (hot side by default)"""
		self._cap.cacheI("Select",cold)
		return self._cap.getD("Temperature")

	def getHistory(self):
		"""return InstrumentHistory object"""
		return InstrumentHistory(self._cap.getArea("History"))

	def getCalStorage(self):
		"""return CalStorage(Eeprom) object"""
		return CalStorage(self._cap.getArea("CalStorage"))

	def listEeproms(self):
		"""return list of available Eeproms (by name)"""
		return self._cap.getSarray("Eeprom",0,0)

	def listI2cBuss(self):
		"""return list of available I2c Bus's (by name)"""
		return self._cap.getSarray("I2cBus",0,0)

	def listJTagPorts(self):
		"""return list of available JTagPorts (by name)"""
		return self._cap.getSarray("JTagPort",0,0)

	def listUsbPorts(self):
		"""return list of available UsbPorts (by name)"""
		return self._cap.getSarray("UsbPort",0,0)

	def listModules(self):
		"""return list of available Modules (by name)"""
		return self._cap.getSarray("Module",0,0)

	def listRegisterBuss(self):
		"""return list of available RegisterBus's (by name)"""
		return self._cap.getSarray("RegisterBus",0,0)

	def listResourceItems(self):
		"""return list of available ResourceItems (by name)"""
		return self._cap.getSarray("ResourceItem",0,0)

	def getEeprom(self, name):
		"""return named Eeprom"""
		self._cap.cacheS("Select",name)
		return Eeprom(self._cap.getArea("Eeprom"))

	def getI2cBus(self, name):
		"""return named I2cBus"""
		self._cap.cacheS("Select",name)
		return I2cBus(self._cap.getArea("I2cBus"))

	def getJTagPort(self, name):
		"""return named JTagPort"""
		self._cap.cacheS("Select",name)
		return JTagPort(self._cap.getArea("JTagPort"))

	def getUsbPort(self, name):
		"""return named UsbPort"""
		self._cap.cacheS("Select",name)
		return UsbPort(self._cap.getArea("UsbPort"))

	def getModule(self, name):
		"""return named InstrumentModule"""
		self._cap.cacheS("Select",name)
		return InstrumentModule(self._cap.getArea("Module"))

	def getRegisterBus(self, name):
		"""return named TesterBus.RegisterBus"""
		self._cap.cacheS("Select",name)
		return TesterBus.RegisterBus(self._cap.getArea("RegisterBus"))

	def getResourceItem(self, nameOrIndex):
		"""return TesterBus.ResourceItem by name (or relative Index)"""
		if isinstance(nameOrIndex,int): self._cap.cacheI("Select",nameOrIndex)
		else:                           self._cap.cacheS("Select",nameOrIndex)
		return TesterBus.ResourceItem(self._cap.getArea("ResourceItem"))


#-------------------------------------------------
#-------------------------------------------------
class InstrumentModule(TesterBus.InstrConfig):
	"""InstrumentModule information / access, only obtainable from an Instrument"""
	
	def __init__(self, cap):
		"""InstrumentModule created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("InstrumentModule not given cap interface")
		self._cap = cap

	def listFpgas(self):
		"""return list of available Fpgas (by name)"""
		return self._cap.getSarray("Fpga",0,0)

	def getFpga(self, name):
		"""return named Fpga"""
		self._cap.cacheS("Select",name)
		return Fpga(self._cap.getArea("Fpga"))

	def listEeproms(self):
		"""return name list of raw access eeproms"""
		return self._cap.getS("Eeprom")

	def rawEeprom(self, name):
		"""return named Eeprom"""
		self._cap.cacheS("Select",name)
		return Eeprom(self._cap.getArea("Eeprom"))

	def getTemp(self, cold=0):
		"""return module temperature (hot side by default)"""
		self._cap.cacheI("Select",cold)
		return self._cap.getD("Temperature")

#-------------------------------------------------
#-------------------------------------------------
class Fpga:
	"""Fpga information / access, only obtainable from an InstrumentModule"""

	def __init__(self, cap):
		"""Fpga created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("Fpga not given cap interface")
		self._cap = cap

	def getName(self):
		"""Returns Name"""
		return self._cap.getS("Name")

	def getPath(self):
		"""Returns our pathname (parent Resource name)"""
		return self._cap.getS("Path")

	def isProgrammed(self):
		"""Returns FPGA programmed state"""
		return self._cap.getB("IsProgrammed")

	def getImagePath(self):
		"""Returns the path to the Image File (if available)"""
		return self._cap.getS("ImagePath")

	def getImageName(self):
		"""Returns fileName piece of the Image File (if available)"""
		return self._cap.getS("ImageName")

	def getImageFeatures(self):
		"""Returns feature list of the FPGA (if available)"""
		return self._cap.getS("ImageFeatures")

	def getBuildId(self):
		"""Returns the BuildId of the FPGA Image (if available)"""
		return self._cap.getS("BuildId")

	def getImageRev(self):
		"""Returns the Revision of the Image file (if available)"""
		return self._cap.getI("ImageRev")

	def getDesignRev(self):
		"""Returns the DesignRev of the FPGA(image) which may contain status bits"""
		return self._cap.getI("DesignRev")

	def getPureDesignRev(self):
		"""Returns the PureDesignRev piece of the FPGA DesignRev"""
		return self._cap.getI("PureRev")


#-------------------------------------------------
#-------------------------------------------------
class JTagPort:
	"""JTagPort access, only obtainable from an Instrument"""

	def __init__(self, cap):
		"""JTagPort created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("JTagPort not given cap interface")
		self._cap = cap

	def getName(self):
		"""Returns Name"""
		return self._cap.getS("Name")

	def getPath(self):
		"""Returns our pathname (parent Resource name)"""
		return self._cap.getS("Path")

	def listDevices(self):
		"""Returns the JTagDevices on the port"""
		return self._cap.getSarray("Device",0,0)

	def getIStatus(self,nameOrIndex):
		"""Select device (name or Index) on port"""
		if isinstance(nameOrIndex,int): self._cap.cacheI("Device",nameOrIndex)
		else:                           self._cap.cacheS("Device",nameOrIndex)
		return self._cap.getI("IStatus")

#-------------------------------------------------
#-------------------------------------------------
class UsbPort:
	"""UsbPort access, only obtainable from an Instrument with an USB port"""

	def __init__(self, cap):
		"""UsbPort created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("UsbPort not given cap interface")
		self._cap = cap

	def getName(self):
		"""Returns Name"""
		return self._cap.getS("Name")

	def getPath(self):
		"""Returns our pathname (parent Instrument index name)"""
		return self._cap.getS("Path")

	def listDevices(self):
		"""Returns the UsbId's for the Devices on the port"""
		return self._cap.getIarray("Device",0,0)

	def selectDevice(self, id):
		"""Selected given device id"""
		return self._cap.setI("Device",id)

	def getDevName(self):
		"""Get name for selected device"""
		return self._cap.getS("Device")

	def getUsbId(self):
		"""Get usbId for selected device"""
		return self._cap.getI("Device")

	def getProcInfo(self):
		"""Get ProcInfo for selected device"""
		return self._cap.getS("ProcInfo")

	def getUsbBusN(self):
		"""Get USB BusNumber for selected device"""
		return self._cap.getI("BusNum")

	def getUsbDevN(self):
		"""Get USB:Bus-DeviceNumber for selected device"""
		return self._cap.getI("DevNum")

#-------------------------------------------------
#-------------------------------------------------
class Eeprom:
	"""Eeprom access, only obtainable from an Instrument"""

	def __init__(self, cap):
		"""Eeprom created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("Eeprom not given cap interface")
		self._cap = cap

	def getName(self):
		"""Returns Name"""
		return self._cap.getS("Name")

	def getPath(self):
		"""Returns our pathname (parent Resource name)"""
		return self._cap.getS("Path")

	def getSize(self):
		"""Returns eeprom size (in bytes)"""
		return self._cap.getI("Size")

	def clearBytes(self, addr):
		"""Clear flash memory section. Returns address of next section"""
		self._cap.cacheI("Clear",addr)
		return self._cap.getI("Clear")

	def writeBytes(self, addr, oArr):
		"""Writes array of bytes to eeprom starting at addr, addr is byte offset"""
		self._cap.setOarray("Data",addr,oArr)

	def readBytes(self, addr, sizeN):
		"""Reads array of bytes from eeprom starting at addr, addr is byte offset."""
		return self._cap.getOarray("Data",addr,sizeN)

	def write(self, addr, arr):
		"""Writes array of 32bit words to eeprom starting at addr, addr is 32bit offset."""
		self._cap.setIarray("Data",addr,arr)

	def read(self, addr, sizeN):
		"""Reads array of 32bit words from eeprom starting at addr, addr is 32bit offset."""
		return self._cap.getIarray("Data",addr,sizeN)

	def writeString(self, addr, str):
		"""Writes string data to eeprom starting at addr, addr is byte offset"""
		self._cap.cacheI("Addr",addr)
		self._cap.setS("Data",str)

	def readString(self, addr, sizeN):
		"""Reads string data from eeprom starting at addr, addr is byte offset.\
Clears / sets EOF based on valid data detection for end-of-string."""
		self._cap.cacheI("Addr",addr)
		self._cap.cacheI("Len",sizeN)
		return self._cap.getS("Data")

	def atEof(self):
		"""Returns EOF state based on result of last getS(Data) request. Default = false"""
		return self._cap.getB("AtEOF")

class CalStorage(Eeprom):
	"""CalStorage is a pre-defined eeprom mechanism defined for all instruments, check size to see if exists"""
	pass

#-------------------------------------------------
#-------------------------------------------------
class I2cBus:
	"""I2cBus object information / access, only obtainable from an Instrument"""

	def __init__(self, cap):
		"""Eeprom created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("I2cBus not given cap interface")
		self._cap = cap

	def getName(self):
		"""Returns Name"""
		return self._cap.getS("Name")

	def getPath(self):
		"""Returns our pathname (parent Resource name)"""
		return self._cap.getS("Path")

	def getAckOk(self):
		"""Returns ackOk status of last transaction"""
		return self._cap.getB("AckOk")

	def getCollision(self):
		"""Returns I2c collision status of last transaction"""
		return self._cap.getB("Collision")

	def setSpeed(self,kHz):
		"""Sets bus speed (in kHz)"""
		self._cap.cacheI("Speed",kHz)

	def getDevices(self):
		"""Returns list of device Ids that exist on Bus"""
		return self._cap.getIarray("Device",0,0)		

	def getCollisions(self):
		"""Returns list of I2C devices which produce a collision during a device scan."""
		return self._cap.getIarray("Collision",0,0) 

	def doesExist(self,devId):
		"""Tests to see if deviceId exists (1 = yes, 0 = no)"""
		self._cap.cacheI("Device",devId)
		return self._cap.getB("Exists")		

	def writeRaw(self, oArr, issueStartBefore, issueStopAfter):
		"""Writes raw data array(of bytes) to I2c bus"""
		flgs = ""
		if (issueStartBefore): flgs += "ISB"
		if (issueStopAfter):
			if (issueStartBefore): flgs += ","
			flgs += "ISA"
		self._cap.cacheS("RawFlags",flgs)
		self._cap.setOarray("Data",0,oArr)

	def readRaw(self, len, issueStartBefore, issueStopAfter):
		"""Read raw data array from I2c bus"""
		flgs = ""
		if (issueStartBefore): flgs += "ISB"
		if (issueStopAfter):
			if (issueStartBefore): flgs += ","
			flgs += "ISA"
		self._cap.cacheS("RawFlags",flgs)
		return self._cap.getOarray("Data",0,len)
	
	def selectEeprom(self, devId, t2Addr=1):
		"""Select eeprom device with a 1Byte(0) / 2Byte(1) address mode, returns true if exists."""
		if (t2Addr != 0): self._cap.cacheS("Type","2ByteEeprom")
		else:             self._cap.cacheS("Type","1ByteEeprom")
		self._cap.cacheI("Device",devId)
		return self._cap.getB("Exists")
			
	def writeEeprom(self, addr, oArr):
		"""Writes array(of bytes) to I2c eeprom at addr"""
		self._cap.setOarray("Data",addr,oArr)

	def readEeprom(self, addr, len):
		"""Reads array(of bytes) from I2c eeprom at addr"""
		return self._cap.getOarray("Data",addr,len)

	def selectGpio(self, devId):
		"""Select gpio device, returns true if exists."""
		self._cap.cacheS("Type","GpioPort")
		self._cap.cacheI("Device",devId)
		return self._cap.getB("Exists")
			
	def writeGpio(self, data):
		"""Writes single-byte/array of bytes to I2c gpioPort"""
		if isinstance(data,int): self._cap.setO("Data",data)
		elif (len(data) <= 1): self._cap.setO("Data",data[0])
		else: self._cap.setOarray("Data",0,data)

	def readGpio(self, len=1):
		"""Read single-byte/array of bytes from I2c gpioPort"""
		if (len <= 1): return self._cap.getO("Data")
		return self._cap.getOarray("Data",0,len)


#-------------------------------------------------
#-------------------------------------------------
class InstrumentHistory:
	"""InstrumentHistory access, only obtainable from an Instrument"""

	def __init__(self, cap):
		"""History created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("History not given cap interface")
		self._cap = cap

	def getPath(self):
		"""Returns our pathname (parent Resource name)"""
		return self._cap.getS("Path")

	def getStorageSpace(self):
		"""Returns storage capacity (in bytes) for history."""
		return self._cap.getI("Capacity")

	def getRemainingSpace(self):
		"""Returns remaining space (in bytes) for history."""
		return self._cap.getI("Space")

	def getRecordedTypes(self):
		"""Returns list of recorded types"""
		return self._cap.getSarray("Type",0,0)

	def getNumRecords(self,type=""):
		"""Returns num Records of given type, "" == all"""
		self._cap.cacheS("Type",type)
		return self._cap.getI("NumRecords")

	def getRecordIds(self,type=""):
		"""Returns array of Record Ids for given type, "" == all"""
		self._cap.cacheS("Type",type)
		return self._cap.getIarray("Id",0,0)		

	def getFirstId(self,type=""):
		"""Returns first Record Id for given type, "" == all"""
		self._cap.cacheS("Type",type)
		return self._cap.getI("FirstId")		

	def getLastId(self,type=""):
		"""Returns last Record Id for given type, "" == all"""
		self._cap.cacheS("Type",type)
		return self._cap.getI("LastId") 

	def getLastRecord(self,type=""):
		"""Returns last Record for given type, "" == all"""
		self._cap.cacheS("Type",type)
		return HistoryRecord(self._cap.getArea("LastRecord"))

	def getRecord(self,id):
		"""Returns Record [id]"""
		self._cap.cacheI("Id",id)
		return HistoryRecord(self._cap.getArea("Record"))

	def getRawRecord(self,id):
		"""Returns Raw Record text for [id]"""
		self._cap.cacheI("Id",id)
		return self._cap.getS("RawRec")

	def getRawRecords(self,type):
		"""Returns Raw Record text for given type, "" == all"""
		self._cap.cacheS("Type",type)
		return self._cap.getSarray("RawRec",0,0)

	def addRecord(self,type,msg):
		"""Adds a message to the instrument"""
		self._cap.cacheS("Type",type)
		return self._cap.setS("AddRecord",msg)

	def eraseIds(self,idArr):
		"""Erases specific Id's from InstrumentHistory saved on the instrument"""
		return self._cap.setIarray("EraseIds",0,idArr)


#-------------------------------------------------
#-------------------------------------------------
class HistoryRecord:
	"""HistoryRecord access, only obtainable from InstrumentHistory"""

	def __init__(self, cap):
		"""HistoryRecord created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,TesterBus.CAP.CapArea):
			raise("HistoryRecord not given cap interface")
		self._cap = cap

	def getId(self):
		"""Returns Record-Id"""
		return self._cap.getI("Id")

	def getDate(self):
		"""Returns date string of Record"""
		return self._cap.getS("Date")

	def getType(self):
		"""Returns type of Record"""
		return self._cap.getS("Type")

	def getMessage(self):
		"""Returns message string of Record"""
		return self._cap.getS("Date")

	def getRaw(self):
		"""Returns raw Record string"""
		return self._cap.getS("RawRec")


#-------------------------------------------------
#-------------------------------------------------
