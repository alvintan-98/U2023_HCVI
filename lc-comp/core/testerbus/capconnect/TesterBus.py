#**************************************************************************    
# (c) Copyright 2010-2010 LTX-Credence Inc, unpublished work.             *
#   This computer program includes Confidential, Proprietary Information  *    
#   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *    
#   reproduction is prohibited unless authorized in writing by an officer *    
#   of LTX-Credence.  All Rights Reserved.                                *
#**************************************************************************    
import CAP

#-------------------------------------------------
# Main run routine.
tbus = CAP.CapArea("TesterBus") # Point to the TesterBus area.

def resync(force=0):
	"""resyncs capPort and tbus object"""
	global tbus
	synced = CAP.resync(force)
	if synced: tbus = CAP.CapArea("TesterBus")
	return synced

def isSimMode():
	"""Returns True if system is in Simulation mode"""
	return tbus.getB("IsSimMode")

def systemType():
	"""Returns SystemType name."""
	return tbus.getS("SystemType")

#-------------------------------------------------
#-------------------------------------------------
class MakeIBase:
	"""Simple registrated object to create an InstrumentBase object."""
	def makeInstr(self, cap):
		"""Create an InstrBase object"""
		return InstrumentBase(cap)

#global Instrument creator allows over-ride by InstrumentGeneric creator mechansim.
instrCreator = MakeIBase()

#-------------------------------------------------
#-------------------------------------------------
class InstrConfig:
	"""Container base-class object of Instrument Configuration information"""

	def display(self, flags=0):
		"""Display configuration information"""
		if (flags != 0):
			if isinstance(flags, str): self._cap.setS("Select",flags)
			else:                      self._cap.setI("Select",flags)
		return self._cap.getS("Display")

	def getName(self):
		"""Returns Name of self"""
		return self._cap.getS("Name")

	def getVRev(self):
		"""Returns full Variation/Revision of self"""
		return self._cap.getS("VRev")

	def getUniqueId(self):
		"""Returns UniqueId of self"""
		return self._cap.getS("UniqueId")

	def getFullName(self):
		"""Returns FullName of self"""
		return self._cap.getS("FullName")

	def getIndexName(self):
		"""Returns IndexName of self"""
		return self._cap.getS("IndexName")

	def getSlotId(self):
		"""Returns SlotId of self"""
		return self._cap.getI("SlotId")

	def getItemId(self):
		"""Returns <int> Instrument ItemId of self"""
		return self._cap.getI("ItemId")

	def getTypeId(self):
		"""Returns Instrument TypeId of self"""
		return self._cap.getI("TypeId")

	def getBaseRsrcNum(self):
		"""Returns base resource number of self"""
		return self._cap.getI("BaseRsrcNum")

	def getInstrType(self):
		"""return TesterBus.Instrument.Type of self"""
		return InstrumentType(self._cap.getArea("InstrType"))

	def getInstrInfo(self):
		"""return TesterBus.Instrument.Info of self"""
		return InstrumentInfo(self._cap.getArea("InstrInfo"))

	def getInstrId(self):
		"""return TesterBus.Instrument.Id of self"""
		return InstrumentId(self._cap.getArea("InstrId"))

	def getResource(self):
		"""return TesterBus.Resource of self"""
		return Resource(self._cap.getArea("Resource"))


#-------------------------------------------------
class InstrumentBase(InstrConfig):
	"""Container class InstrumentBase information"""
	def __init__(self, cap):
		"""InstrumentBase created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,CAP.CapArea):
			raise RuntimeError("InstrumentBase not given cap interface")
		self._cap = cap


#-------------------------------------------------
#-------------------------------------------------
class InstrumentId:
	"""Container class InstrumentId information"""

	def __init__(self, cap):
		"""InstrumentId created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,CAP.CapArea):
			raise RuntimeError("InstrumentId not given cap interface")
		self._cap = cap

	def getName(self):
		"""Returns Name"""
		return self._cap.getS("Name")

	def getVariation(self):
		"""Returns Variation"""
		return self._cap.getS("VariationId")

	def getRevision(self):
		"""Returns Revision"""
		return self._cap.getS("RevisionId")

	def getComment(self):
		"""Returns Comment field"""
		return self._cap.getS("Comment")

	def getFullName(self):
		"""Returns FullName (vendor)_(part)"""
		return self._cap.getS("FullName")

	def getFullVRev(self):
		"""Returns Full Variation.Revision"""
		return self._cap.getS("VRev")

	def getVendorName(self):
		"""Returns VendorName"""
		return self._cap.getS("VendorName")

	def getPartName(self):
		"""Returns PartName"""
		return self._cap.getS("PartName")

	def getPartNum(self):
		"""Returns PartNumber"""
		return self._cap.getS("PartNum")

	def getSerialNum(self):
		"""Returns SerialNumber"""
		return self._cap.getS("SerialNum")


#-------------------------------------------------
#-------------------------------------------------
class InstrumentInfo:
	"""Container class of InstrumentInfo information"""

	def __init__(self, cap):
		"""InstrumentInfo created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,CAP.CapArea):
			raise RuntimeError("InstrumentInfo not given cap interface")
		self._cap = cap

	def getName(self):
		"""Returns Name of self"""
		return self._cap.getS("Name")

	def getVRev(self):
		"""Returns full Variation/Revision of self"""
		return self._cap.getS("VRev")

	def getUniqueId(self):
		"""Returns UniqueId of self"""
		return self._cap.getS("UniqueId")

	def getIndexName(self):
		"""Returns IndexName of self"""
		return self._cap.getS("IndexName")

	def getSlotId(self):
		"""Returns SlotId of self"""
		return self._cap.getI("SlotId")

	def getItemId(self):
		"""Returns <int> Instrument ItemId of self"""
		return self._cap.getI("ItemId")

	def getTypeId(self):
		"""Returns Instrument TypeId of self"""
		return self._cap.getI("TypeId")

	def getBaseRsrcNum(self):
		"""Returns base resource number of self"""
		return self._cap.getI("BaseRsrcNum")

	def getInstrType(self):
		"""return TesterBus.Instrument.Type of self"""
		return InstrumentType(self._cap.getArea("InstrType"))

	def getInstrId(self):
		"""return TesterBus.Instrument.Id of self"""
		return InstrumentId(self._cap.getArea("InstrId"))

	def getInstrument(self):
		"""return <Instrument> of self"""
		return instrCreator.makeInstr(self._cap.getArea("Instrument"))

	def getResource(self):
		"""return TesterBus.Resource of self"""
		return Resource(self._cap.getArea("Resource"))


#-------------------------------------------------
#-------------------------------------------------
class InstrumentType:
	"""Container class of InstrumentType information"""

	def __init__(self, cap):
		"""InstrumentType created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,CAP.CapArea):
			raise RuntimeError("InstrumentType not given cap interface")
		self._cap = cap

	def display(self):
		"""Display information for InstrumentType"""
		return self._cap.getS("Display")

	def getClassName(self):
		"""Returns ClassName of this instrument"""
		return self._cap.getS("ClassName")

	def getTypeName(self):
		"""Returns TypeName of this instrument"""
		return self._cap.getS("TypeName")

	def getFactoryName(self):
		"""Returns FactoryName of this instrument type."""
		return self._cap.getS("FactoryName")

	def getInstallDir(self):
		"""Returns InstallDir of this instrument type."""
		return self._cap.getS("InstallDir")

	def getTypeId(self):
		"""Returns system assigned TypeId"""
		return self._cap.getI("TypeId")

	def getResource(self):
		"""return TesterBus.Resource of this instrument type"""
		return Resource(self._cap.getArea("Resource"))


#-------------------------------------------------
#-------------------------------------------------
class Resource:
	"""
Resource provides object selection and iteration into the TesterBus.
A resource represent a set of instrument dut connections (ResourceItems).
It is directly accessable from the TesterBus by name"""

	def __init__(self, capOrName=0):
		"""Resource created by name or CAP object reference."""
		cap = capOrName
		if not isinstance(cap,CAP.CapArea):
			cap = tbus.getArea("Resource")
			if isinstance(capOrName,str):
				if (len(capOrName) > 0):
					cap.setS("Name", capOrName)
		self._cap = cap

	def display(self):
		"""Display information for Resource"""
		return self._cap.getS("Display")

	def getName(self):
		"""Name of Resource"""
		return self._cap.getS("Name")

	def isEmpty(self):
		"""Test if Resource is empty"""
		return self._cap.getB("Empty")

	def getSiteId(self):
		"""Returns Resource SiteId, -1 if empty or multi-sites selected"""
		return self._cap.getI("SiteId")

	def getSlotId(self):
		"""Returns Resource SlotId, -1 if empty or multi-slots selected"""
		return self._cap.getI("SlotId")

	def logicAnd(self, rhs):
		"""And self (&=) with another ResourceObject or ResourceName"""
		if isinstance(rhs,str): self._cap.setS("AND", rhs)
		else:                   self._cap.setArea("AND", rhs._cap)		

	def logicOr(self, rhs):
		"""Or self (|=) with another ResourceObject or ResourceName"""
		if isinstance(rhs,str): self._cap.setS("OR", rhs)
		else:                   self._cap.setArea("OR", rhs._cap)		

	def logicSub(self, rhs):
		"""Subract given ResourceObject or ResourceName from self (-=)"""
		if isinstance(rhs,str): self._cap.setS("Subtract", rhs)
		else:                   self._cap.setArea("Subtract", rhs._cap)		

	def makeName(self, name):
		"""create a named resource from current contents"""
		self._cap.setS("MakeName",name)

	def getFirstRsrcItem(self):
		"""return first selected TesterBus.ResourceItem"""
		return ResourceItem(self._cap.getArea("FirstRsrcItem"))

	def getInstrType(self):
		"""return selected TesterBus.Instrument.Type, exception if null or multi"""
		return InstrumentType(self._cap.getArea("InstrType"))

	def getInstrInfo(self):
		"""return selected TesterBus.Instrument.Info, exception if null or multi"""
		return InstrumentInfo(self._cap.getArea("InstrInfo"))

	def getInstrument(self):
		"""return selected <Instrument>, exception if null or multi"""
		return instrCreator.makeInstr(self._cap.getArea("Instrument"))

	def getRegisterBus(self):
		"""return selected TesterBus.RegisterBus, exception if null or multi"""
		return RegisterBus(self._cap.getArea("RegisterBus"))

	def getInstrTypeRsrcIter(self):
		"""return TesterBus.ResourceIter(InstrumentTypeIterator) of self"""
		return ResourceIter("InstrumentType", self._cap.getArea("InstrTypeRsrcIter"))

	def getInstrItemRsrcIter(self):
		"""return TesterBus.ResourceIter(InstrumentItemIterator) of self"""
		return ResourceIter("InstrumentItem", self._cap.getArea("InstrItemRsrcIter"))

	def getResourceItemIter(self):
		"""return TesterBus.ResourceIter(ResourceItemIterator) of self"""
		return ResourceIter("ResourceItem", self._cap.getArea("ResourceItemIter"))

	def getSegmentRsrcIter(self):
		"""return TesterBus.ResourceIter(SegmentBusIterator) of self"""
		return ResourceIter("Segment", self._cap.getArea("SegmentRsrcIter"))

	def getSiteRsrcIter(self):
		"""return TesterBus.ResourceIter(SiteIterator) of self"""
		return ResourceIter("Site", self._cap.getArea("SiteRsrcIter"))

	def getSlotRsrcIter(self):
		"""return TesterBus.ResourceIter(SlotIterator) of self"""
		return ResourceIter("Slot", self._cap.getArea("SlotRsrcIter"))

	def getNumInstrumentTypes(self):
		"""number of InstrumentTypes referenced"""
		return self._cap.getI("NumTypes")

	def getNumInstrumentItems(self):
		"""number of InstrumentItems referenced"""
		return self._cap.getI("NumItems")

	def getNumSlots(self):
		"""number of Slots referenced"""
		return self._cap.getI("NumSlots")

	def getNumSites(self):
		"""number of Sites referenced"""
		return self._cap.getI("NumSites")

	def getNumSegments(self):
		"""number of Segments referenced"""
		return self._cap.getI("NumSegments")

	def getNumResourceItems(self):
		"""number of ResourceItems referenced"""
		return self._cap.getI("NumRsrcItems")

	def listInstrumentTypes(self):
		"""list of InstrumentType names referenced"""
		return self._cap.getSarray("ListTypes",0,0)

	def listInstrumentItems(self):
		"""list of InstrumentItem names referenced"""
		return self._cap.getSarray("ListItems",0,0)

	def listSlots(self):
		"""list of Slots referenced"""
		return self._cap.getSarray("ListSlots",0,0)

	def listSites(self):
		"""list of Sites referenced"""
		return self._cap.getSarray("ListSites",0,0)

	def listSlotIds(self):
		"""list of Slots referenced"""
		return self._cap.getIarray("ListSlots",0,0)

	def listSiteIds(self):
		"""list of Sites referenced"""
		return self._cap.getIarray("ListSites",0,0)

	def listSegments(self):
		"""list of Segments referenced"""
		return self._cap.getSarray("ListSegments",0,0)

	def listResourceItems(self):
		"""list of ResourceItems referenced"""
		return self._cap.getSarray("ListRsrcItems",0,0)

	def listIntersectingRsrcs(self):
		"""list of Intersectiong Resources"""
		return self._cap.getSarray("ListIntersecting",0,0)

	def listRsrcItemNums(self):
		"""list of ResourceItem numbers referenced"""
		return self._cap.getIarray("ListRsrcItems",0,0)

	def createResourceItemGroup(self,name,ritmArr):
		"""manually create a named ResourceGroup given an array of RsrcItems"""
		self._cap.cacheIarray("Create.SelectItems",0,ritmArr)
		self._cap.setS("Create.CreateGroup",name)

	def createResourceGroup(self,name,nameArr):
		"""manually create a named ResourceGroup given an array of RsrcNames"""
		self._cap.cacheSarray("Create.SelectItems",0,nameArr)
		self._cap.setS("Create.CreateGroup",name)

	def createRelativeGroupSelect(self,name,bitMaskSequence,atOffset):
		"""manually create a named Relative item list, as in '0,10..50' with an offset of 256"""
		self._cap.cacheS("Create.SelectMask",bitMaskSeqeunce)
		self._cap.cacheI("Create.ShiftMask",atOffset)
		self._cap.setS("Create.CreateGroup",name)


#-------------------------------------------------
#-------------------------------------------------
class ResourceIter:
	"""ResourceIter provides 'closed' iteration over a resource. 'Closed == iterates to a Resource'
 ResourceIter can only be obtained from a Resource."""

	def __init__(self, name, cap):
		"""ResourceIter created with the associated cap (rsrcIter-object) and type(name)."""
		if not isinstance(cap,CAP.CapArea):
			raise NameError("ResourceIter "+name+" not given cap interface")
		self._type = name
		self._cap  = cap

	def __iter__(self):			# Required to be a python iterator
		return self

	def __next__(self):			# Required to be a python iterator
		if not self._cap.getB("IncNext"):
			return 0 #raise StopIteration	# signals the end
		return 1

	def getIterType(self):
		"""Returns the resourceIter type: InstrType, InstrItem, Slot, Site, Segment, ResourceItem."""
		return self._type

	def getNumItems(self):
		"""Returns the number of iterable items."""
		return self._cap.getI("NumItems")

	def listItems(self):
		"""Returns the ResourceId name of the iterable items."""
		return self._cap.getSarray("IterIdNames")

	def next(self):
		"""Moves to the next item, return false if atEnd."""
		return self._cap.getB("IncNext")

	def atEnd(self):
		"""Tests the iteration to see if at the end."""
		return self._cap.getB("AtEnd")

	def getIterIndex(self):
		"""Returns index of item within current iteration 'numItems'."""
		return self._cap.getI("IterIndex")

	def getSiteId(self):
		"""Returns siteId of current iteration, -1 if multiple sites are selected."""
		return self._cap.getI("SiteId")

	def getSlotId(self):
		"""Returns slotId of current iteration, -1 if multiple slots are selected."""
		return self._cap.getI("SlotId")

	def getResource(self):
		"""Returns TesterBus.Resource of current iteration, null resource if 'atEnd'."""
		return Resource(self._cap.getArea("Resource"))

	def getFirstRsrcItem(self):
		"""Returns first TesterBus.ResourceItem of current iteration, null resourceItem if 'atEnd'."""
		return ResourceItem(self._cap.getArea("FirstRsrcItem"))

	def getInstrType(self):
		"""Returns TesterBus.Instrument.Type of current iteration, exception if null or multi selected."""
		return InstrumentType(self._cap.getArea("InstrType"))

	def getInstrInfo(self):
		"""Returns TesterBus.Instrument.Info of current iteration, exception if null or multi selected."""
		return InstrumentInfo(self._cap.getArea("InstrInfo"))

	def getInstrument(self):
		"""return selected <Instrument>, exception if null or multi"""
		return instrCreator.makeInstr(self._cap.getArea("Instrument"))

	def getRegisterBus(self):
		"""Returns TesterBus.RegisterBus of current iteration, exception if null or multi selected."""
		return RegisterBus(self._cap.getArea("RegisterBus"))

	def getIterId(self):
		"""Returns current IterationObject Id, -1 if 'atEnd'."""
		return self._cap.getI("IterId")

	def getIterName(self):
		"""Returns current IterationObject Name, <nullRsrcName> if 'atEnd'."""
		return self._cap.getS("IterId")

	def getIterResource(self):
		"""Returns current IterationObject TesterBus.Resource, <nullRsrc> if 'atEnd'."""
		return Resource(self._cap.getArea("IterId"))

	def forInIter(self):
		return RsrcForInIter(self)

#-------------------------------------------------
class RsrcForInIter:
	"""ResourceIter extension class to provide native python iteration support in 'for x in y:' statements"""

	def __init__(self, rsrcIter):
		self._par = rsrcIter
		self._first = 1

	def __iter__(self):
		return self

	def next(self):
		fflg = self._first
		self._first = 0
		if not self._par.atEnd():
			if (fflg): # return current iteration resource
				return self._par.getResource()
			if (self._par.next()):
				return self._par.getResource()
		raise StopIteration # done with iteration.

#-------------------------------------------------
#-------------------------------------------------
class ResourceItem:
	"""
ResourceItem represents an individually addressable HW item.
It is directly accessable from the TesterBus by assigned ResourceNumber Id"""

	def __init__(self, capOrRsrcNum):
		"""ResourceItem created by RsrcNum or CAP object reference."""
		cap = capOrRsrcNum
		if not isinstance(cap,CAP.CapArea):
			cap = tbus.getArea("ResourceItem")
			if isinstance(capOrRsrcNum,int):
				cap.setI("RsrcItemNum", capOrRsrcNum)
		self._cap = cap

	def getName(self):
		"""Current assigned Name(from user pintable)."""
		return self._cap.getS("Name")

	def getPogoName(self):
		"""System name (silk-screen) of loadboard pogo reference pin. Empty string if an internal only resource."""
		return self._cap.getS("PogoName")

	def getRsrcItemNum(self):
		"""System assigned ResourceItemNumber"""
		return self._cap.getI("RsrcItemNum")

	def getRelativeIndex(self):
		"""Returns resourceIndex relative to parent instrument."""
		return self._cap.getI("RelativeIndex")

	def getInstrItemId(self):
		"""Returns parent Instrument ItemId"""
		return self._cap.getI("InstrItemId")

	def getInstrTypeId(self):
		"""Returns parent Instrument TypeId"""
		return self._cap.getI("InstrTypeId")

	def getSiteId(self):
		"""Returns assigned siteId"""
		return self._cap.getI("SiteId")

	def getSlotId(self):
		"""Returns slotId of parent instrument"""
		return self._cap.getI("SlotId")

	def getResource(self):
		"""Returns TesterBus.Resource containing self"""
		return Resource(self._cap.getArea("Resource"))

	def getInstrType(self):
		"""Returns TesterBus.Instrument.Type of self"""
		return InstrumentType(self._cap.getArea("InstrType"))

	def getInstrInfo(self):
		"""Returns TesterBus.Instrument.Info of self"""
		return InstrumentInfo(self._cap.getArea("InstrInfo"))

	def getInstrument(self):
		"""return <Instrument> of self"""
		return instrCreator.makeInstr(self._cap.getArea("Instrument"))

	def getRegisterBus(self):
		"""Returns TesterBus.RegisterBus of self"""
		return RegisterBus(self._cap.getArea("RegisterBus"))


#-------------------------------------------------
#-------------------------------------------------
class RegisterBus:
	"""
RegisterBus is the portal to the PCI bar-space segment.
It must be obtained from an instrument / resource / resourceItem.
It is given to a register interface object for actual hw access.
It may contain a list of HwStatusItems with optimized status access."""

	def __init__(self, cap):
		"""RegisterBus created by parent with reference to appropriate Cap object."""
		if not isinstance(cap,CAP.CapArea):
			raise RuntimeError("RegisterBus not given cap interface")
		self._cap = cap

	def getName(self):
		"""Return our bus name."""
		return self._cap.getS("Name")

	def getId(self):
		"""Return our BusId <unique among all buss's>."""
		return self._cap.getI("Id")

	def getHwStatusItem(self, name):
		"""return the requested HwStatusItem"""
		self._cap.cacheS("HwStatusItem",name)
		return HwStatusItem(self._cap.getArea("HwStatusItem"))

	def getAvailableHwStatusItems(self):
		"""return the list of registered HwStatusItems"""
		return self._cap.getSarray("HwStatusItem",0,0)

	def getBusResourceGroup(self):
		"""return the ResourceGroup the bus owns"""
		return Resource(self._cap.getArea("RsrcGroup"))

	def getBaseResourceItem(self):
		"""return the base ResourceItem for the bus (RsrcGroup[0])"""
		return ResourceItem(self._cap.getArea("BaseRsrc"))


#-------------------------------------------------
#-------------------------------------------------
class HwStatusItem:
	"""
HwStatusItem represents a system defined object with optimized access to the underlying HwStatus.
HwStatusItems can be waitedFor in the context thru a Register object as part of a tagDelay."""

	def __init__(self, cap):
		"""HwStatusItem is obtained from the parent RegisterBus."""
		if not isinstance(cap,CAP.CapArea):
			raise RuntimeError("HwStatusItem not given cap interface")
		self._cap = cap

	def getName(self):
		"""The HwStatusItem name."""
		return self._cap.getS("Name")

	def getType(self):
		"""The HwStatusItem Type: Busy,Error,Info."""
		return self._cap.getS("Type")

	def getState(self):
		"""Return current state (true=1/false=0)."""
		return self._cap.getB("State")


#-------------------------------------------------
#-------------------------------------------------
class Register:
	"""Register provides access to the register bus."""

	def __init__(self):
		"""Register is obtained directly from the testerBus"""
		self._cap = tbus.getArea("Register")

	def setRegisterBus(self, bus):
		"""Sets non-Resource based RegisterBus to access"""
		self._cap.setArea("RegisterBus",bus._cap)

	def setResource(self, rsrc):
		"""Sets the given resource(name or TesterBus.Resource) to access, RegisterBus extracted from Resource"""
		if isinstance(rsrc,str):
			self._cap.setS("Resource",rsrc)
		else:
			self._cap.setArea("Resource",rsrc._cap)

	def listFuncAddr(self):
		"""List the available functions (by address) on the assigned registerBus"""
		return self._cap.getIarray("Function",0,0)

	def listFuncNames(self):
		"""List the available functions (by name) on the assigned registerBus"""
		return self._cap.getSarray("Function",0,0)

	def _cacheFunc(self, val):
		"""Internal method to handle functions by name or number."""
		if isinstance(val,str):
			self._cap.cacheS("Function",val)
		else:
			self._cap.cacheI("Function",val)

	def getFuncAddr(self, name):
		"""Return the function (address) for the given function(name)"""
		self._cap.cacheS("Function",name)
		return self._cap.getI("Function")

	def getFuncName(self, func):
		"""Return the function (name) for the given function(address)"""
		self._cap.cacheI("Function",func)
		return self._cap.getS("Function")

	def getBusName(self):
		"""Return the name for the currently selected bus."""
		return self._cap.getS("Name")

	def write(self, func, val):
		"""Writes 32bit value to given register"""
		self._cacheFunc(func)
		self._cap.setI("HW",val)

	def read(self, func):
		"""Reads 32bit value from given register"""
		self._cacheFunc(func)
		return self._cap.getI("HW")

	def write64(self, func, val):
		"""Writes 64bit value to given register"""
		self._cacheFunc(func)
		self._cap.setLL("HW",val)

	def read64(self, func):
		"""Reads 64bit value from given register"""
		self._cacheFunc(func)
		return self._cap.getLL("HW")

	def dmaWrite(self, func, arr):
		"""DmaWrites 32bit-array of values to given hydrant-register"""
		self._cacheFunc(func)
		self._cap.setIarray("HW",0,arr)

	def dmaRead(self, func, len):
		"""DmaReads 32bit-array of values from given hydrant-register"""
		self._cacheFunc(func)
		return self._cap.getIarray("HW",0,len)

	def appendWaitEvent(self, hwStatusItem, cond, timeout):
		"""Append HwStatusItem to waitList, for in next tagDelay."""
		self._cap.cacheB("Wait.Condition",cond)
		self._cap.cacheD("Wait.TimeOut",timeout)
		if isinstance(hwStatusItem,str):
			self._cap.setS("Wait.HwStatusItem",hwStatusItem)
		else:
			self._cap.setArea("Wait.HwStatusItem",hwStatusItem._cap)

	def tagDelay(self, delay):
		"""Attach a dataFlow TagDelay to the context, with the HwStatus waitList.
Clearing WaitList for next tag.  Wait on: 'CapArea.Delay.Wait' for delay to complete"""
		return self._cap.setD("TagDelay",delay)

	def getAccessBuffer(self):
		return AccessBuffer(self._cap)

    #-------------------------------------------------
	# Special interactive methods which display to register value.
	def RS(self, reg):
		"""Read Single 32bit value and display to stdout."""
		if isinstance(reg,str):
			try:
				addr = self.getFuncAddr(reg)
			except:
				print("RegisterName: %s, not recongnized by %s" % (reg, self.getBusName()))
				return 0
		else:
			addr = reg
			if ((reg & 3) != 0):
				print("Illegal register address: 0x"+str(reg)+", must be mod4 based")
				return 0

		try:
			funcName = self.getFuncName(addr)
		except:
			funcName = "*-NoName-*"
			
		rval = self.read(addr)
		print(" Read  %s / %s  addr 0x%05x = %10s %10d" % (self.getBusName(), funcName, addr, CAP.phex(rval), rval))
		return rval

	def WS(self, reg, data):
		"""Write Single 32bit value and display to stdout."""
		if isinstance(reg,str):
			try:
				addr = self.getFuncAddr(reg)
			except:
				print("RegisterName: %s, not recongnized by %s" % (reg, self.getBusName()))
				return 0
		else:
			addr = reg
			if ((reg & 3) != 0):
				print("Illegal register address: 0x"+str(reg)+", must be mod4 based")
				return 0

		try:
			funcName = self.getFuncName(addr)
		except:
			funcName = "*-NoName-*"
			
		self.write(addr,data)
		print(" Wrote %s / %s  addr 0x%05x = %08s %10d" % (self.getBusName(), funcName, addr, CAP.phex(data), data))

#-------------------------------------------------
#-------------------------------------------------
class AccessBuffer:
	"""Register accessBuffer supporting a cache build up of writes and posted reads.
Only createable from a Register object."""

	def __init__(self, cap):
		"""AccessBuffer is obtained from a Register object"""
		self._cap = cap

	def setRegisterBus(self, bus):
		"""Sets non-Resource based RegisterBus to access, triggers transmission of any buffered data."""
		self._cap.setArea("RegisterBus",bus._cap)

	def setResource(self, rsrc):
		"""Sets the given resource(name or TesterBus.Resource) to access, RegisterBus extracted from Resource.
Triggers transmission of any buffered data."""
		if isinstance(rsrc,str):
			self._cap.setS("Resource",rsrc)
		else:
			self._cap.setArea("Resource",rsrc._cap)

	def _cacheFunc(self, val):
		"""Internal method to handle functions by name or number."""
		if isinstance(val,str):
			self._cap.cacheS("Function",val)
		else:
			self._cap.cacheI("Function",val)

	def write(self, func, val):
		"""Caches a 32bit value to write to given register"""
		self._cacheFunc(func)
		self._cap.cacheI("HW",val)

	def write64(self, func, val):
		"""Caches a 64bit value to write to given register"""
		self._cacheFunc(func)
		self._cap.cacheLL("HW",val)

	def dmaWrite(self, func, arr):
		"""Caches a 32bit-array of values to write to given hydrant-register"""
		self._cacheFunc(func)
		self._cap.cacheIarray("HW",0,arr)

	def postRead(self, func):
		"""Posts a read, returns the Id for the 32bit result"""
		self._cacheFunc(func)
		return self._cap.requestI("HW")

	def postRead64(self, func):
		"""Posts a read, returns the Id for the 64bit result"""
		self._cacheFunc(func)
		return self._cap.requestLL("HW")

	def postDmaRead(self, func, len):
		"""Posts a DmaRead, returns the Id for the 32bit-array result"""
		self._cacheFunc(func)
		return self._cap.requestIarray("HW",0,len)

	# direct request for processing (needed for cache/write only buffer).
	def processRequests(self):
		"""Manually request a buffer processing."""
		self._cap.getAreaName() # dummy request to trigger a buffer process.
	
	# Retrieval request triggers cache processing.
	def retrieveRead(self, id):
		"""Retrieves posted Read data, performs transaction if needed."""
		return self._cap.retrieveI(id)
	
	def retrieveRead64(self, id):
		"""Retrieves posted Read64 data, performs transaction if needed."""
		return self._cap.retrieveLL(id)
	
	def retrieveDmaRead(self, id):
		"""Retrieves posted DmaRead, performs transaction if needed."""
		return self._cap.retrieveIarray(id)
	

#-------------------------------------------------
#-------------------------------------------------
