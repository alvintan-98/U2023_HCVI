/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrumentTable.h" // Assure can build standalone
#include "testerbus/hwaccess/Register.h"
#include "testerbus/instrument/InstrumentBase.h"
#include "BusManager.h"
#include "InstanceTable.h"
#include <sstream>

#include <typeinfo>

using namespace LTXC;
using Core::TesterBus::InstrumentTable;

//-----------------------------------------------------------------------------
namespace {
	std::string itos(int i) {
		std::stringstream str;
		str<<i;
		return str.str();
	}
}

//-----------------------------------------------------------------------------

InstrumentTable &InstrumentTable::getInstrumentTable()
{
	static InstrumentTable *instrumentTable = new InstrumentTable();

	return *instrumentTable;
}


//-----------------------------------------------------------------------------
InstrumentTable::InstrumentTable():
	_instrTbl({}), _lockedForUpdate(false), _printCfgMsg(true)
{
}

InstrumentTable::~InstrumentTable()
{
	/* No need to delete anything!!!
	The instrument table is instantiated by the Initializer class in TesterItf.cpp. When that
	class goes out of scope (when the process is exiting), then this destructor gets called.
	But why do we need to do anything in this method when the process is exiting? Besides,
	deleting the instruments is causing a whole load of purify PAR errors when the underlying
	code (called from the instrument destructors) tries to use CsLocks which have already
	gone away.
	Although I'm not sure about the code in TesterItf.cpp itself. Perhaps the instrTbl variable
	should be a pointer which is newed and then it wouldn't be automatically deleted when the
	Initializer class goes out of scope.

	for (InstrTbl::iterator itr(_instrTbl.begin()), itrEnd(_instrTbl.end()); itr != itrEnd; ++itr)
		delete itr->second;
	delete _instrLoadBrd;
	*/
}

//-----------------------------------------------------------------------------
Cosmos::BitMask InstrumentTable::getSlots(const Core::InstrumentBase *instrObj) const
{
	Cosmos::BitMask slotList;
	if (!instrObj) return slotList;

	for(size_t it = 0; it < _instrTbl.size(); ++it) {
		auto * ptr = _instrTbl[it];
		if (ptr && ptr->getInstrTypeId() == instrObj->getInstrTypeId())
			slotList += it;
	}

	return slotList;
}

Core::InstrumentList InstrumentTable::getInstruments(const Cosmos::BitMask &rsrcList) const
{
	Core::InstrumentList iList;

	for(InstrTbl::const_iterator itr(_instrTbl.begin()), itrEnd(_instrTbl.end()); itr != itrEnd; ++itr) {
		auto * ptr = *itr;
		if (ptr && ptr->getRsrcList().hasIntersect(rsrcList))
			iList.push_back(&ptr->getInstrument());
	}

	return iList;
}

Core::Instrument *InstrumentTable::getInstrument(int slotId) const
{
	Core::InstrumentBase *iBase(getInstrBase(slotId));
	if (iBase) return &iBase->getInstrument();
	return 0;
}

Core::InstrumentBase *InstrumentTable::getInstrBase(int slotId) const
{
	if (slotId >= 0 && slotId < _instrTbl.size())
		return _instrTbl[slotId];
	return 0;
}

//-----------------------------------------------------------------------------
void InstrumentTable::_removeFromLists(Core::InstrumentBase *instr)
{
	_slotMask  -= instr->getInstrInfo().getSlotId();
	for(InstrBaseList::iterator iItr(_instrList.begin()), 
			 endItr(_instrList.end()); iItr != endItr; ++iItr)
		if ((*iItr) == instr) {
			_instrList.erase(iItr);
			break;
		}
}

Core::InstrumentTypeInfo &InstrumentTable::_setTypeInfo(Core::InstrumentBase *instr)
{
	std::string tName(typeid(*instr).name());
	if (tName.empty()) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 "InstrumentTable.Add:: Illegal instrument", 
					 ("typeid.name() not available: "+instr->getName()));

    tName += instr->getTypeName(); // Assure uniqueness includes instrument described TypeName.

	ITypeTbl::iterator tItr = _iTypeTbl.find(tName);
	if (tItr == _iTypeTbl.end()) {
		tItr = _iTypeTbl.insert(ITypeTbl::value_type(tName, static_cast<InstrumentTypeInfo*>(NULL))).first;
		tItr->second = new InstrumentTypeInfo(instr->getTypeName(), tItr->first, 
											  instr->getFactoryName(), instr->getInstallDir());
	}
	instr->accessInstrInfo().setTypeInfo(tItr->second);
	return *tItr->second;
}

void InstrumentTable::_addToLists(Core::InstrumentBase *instr)
{
	InstrumentTypeInfo &tInfo(_setTypeInfo(instr));

	unsigned int slotId = instr->getInstrInfo().getSlotId();
	instr->accessInstrInfo().setInstanceIndex(tInfo.addInstr(slotId, &instr->getInstrument()));

	_slotMask += slotId;
	_instrList.push_back(instr);
	InstrBaseList::iterator iItr(_instrTypes.begin());
	for(; iItr != _instrTypes.end(); ++iItr)
		if ((*iItr)->getInstrTypeId() == tInfo.getTypeId()) break;
	if (iItr == _instrTypes.end()) _instrTypes.push_back(instr);
}

//-----------------------------------------------------------------------------
//void InstrumentTable::init()
//{ // Trigger our manager to get the busInstrument if not already available.
//	if (!_instrTesterIf)
//		getManager().getBusInstr();
//}
//-----------------------------------------------------------------------------
void InstrumentTable::clear()
{
	_lockedForUpdate = false;
	_instrList.clear();				// First clear out current lists.
	_instrTypes.clear();
	_slotMask.clear();
	for(InstrTbl::iterator itr(_instrTbl.begin()), iEnd(_instrTbl.end()); itr != iEnd; ++itr)
		delete *itr;
	for(ITypeTbl::iterator itr(_iTypeTbl.begin()), iEnd(_iTypeTbl.end()); itr != iEnd; ++itr) {
		itr->second->_instrList.clear();
		itr->second->_slotList.clear();
	}
	_instrTbl.fill(nullptr);


	BusManager::getInstance().busDetect();
}

//-----------------------------------------------------------------------------
void InstrumentTable::add(int slotId, Core::InstrumentBase *instrObj)
{
	if (_lockedForUpdate) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 "TesterBus::InstrumentTable:Add System locked for update", 
					 ("Instrument: "+instrObj->getName()+" not added"));

	instrObj->accessInstrInfo().setSlotId(slotId); // Set SlotId before adding to table.

	if (slotId >= 0 && slotId < _instrTbl.size())
	{
		if (_instrTbl[slotId])
		{
			COSMOS_THROW(Cosmos::RuntimeError,
						 "InstrumentTable: Slot already allocated with different instrument.",
						 ("Slot "+itos(slotId)));
		}
		else
			_instrTbl[slotId] = instrObj;
	}
	else
		COSMOS_THROW(Cosmos::RuntimeError,
					 "InstrumentTable: Slot id out of range.",
					 ("Slot "+itos(slotId)));

	_addToLists(instrObj);
}

//-----------------------------------------------------------------------------
void InstrumentTable::assignResources()
{
	if (_lockedForUpdate) 
		COSMOS_THROW(Cosmos::RuntimeError,
					 "TesterBus::InstrumentTable AssignResources already processed.", "");

	// Rebuild InstrType/List to assure resource allocation occurs in 
	//  defined order of: instrType then by slot order, slot 0-n.
	_instrTypes.clear();
	_instrList.clear();
	for(ITypeTbl::iterator itr(_iTypeTbl.begin()), iEnd(_iTypeTbl.end()); itr != iEnd; ++itr)
		itr->second->_instrList.clear();
	for (InstrTbl::iterator itr(_instrTbl.begin()), itrEnd(_instrTbl.end()); itr != itrEnd; ++itr) {
		auto * ptr = *itr;
		if (ptr)
			_addToLists(ptr);
	}

	unsigned int baseRsrc = 0x100; // Rsrcs 0-255 represent slots.

	// All types must be setup, since they may have Resources allocated in the resource table.  
	for(InstrBaseList::iterator tItr(_instrTypes.begin()); tItr != _instrTypes.end(); ++tItr) {
		InstrumentBase *iType = *tItr;
		int numRsrcs = iType->getResourceSpaceSize();
		if (numRsrcs > 0) {
			if (numRsrcs > 8) {
				numRsrcs +=  15;
				numRsrcs &= ~15; // Maintain mod16 alignment within the type.
			}
			else numRsrcs = 8; // 1 to 8 resourcee aligned to mod8 boundary within the type.
		}
		
		for(InstrTbl::iterator sItr(_instrTbl.begin()); sItr != _instrTbl.end(); ++sItr) {
			auto * instr = *sItr;
            if (instr && instr->getInstrTypeId() == iType->getInstrTypeId()) {

				if (!numRsrcs) instr->accessInstrInfo().setBaseRsrc(0);
				else {
					instr->accessInstrInfo().setBaseRsrc(baseRsrc);
					baseRsrc += numRsrcs;
				}
			}
		}

		baseRsrc +=  31; // Assure types are aligned on a mod32 boundary.
		baseRsrc &= ~31;
	}
	_lockedForUpdate = true;
}

//-----------------------------------------------------------------------------
// Helper methods for ResourceManager to set the Instrument ResourceIds.
//  These fields are only externally updatable by the InstrumentTable object.
void InstrumentTable::setInstrTypeRsrcId(Core::InstrumentBase *instr, const Core::ResourceId &typeId) const
{ 
	instr->accessInstrInfo().accessTypeInfo().setRsrcId(typeId); 
}

void InstrumentTable::setInstrItemRsrcId(Core::InstrumentBase *instr, 
										 const Core::ResourceId &slotId,
										 const Core::ResourceId &managedId) const
{
	instr->accessInstrInfo().setRsrcId(slotId, managedId); 
}

//-----------------------------------------------------------------------------
void InstrumentTable::setShadowInstrInfo(const InstrumentInfo &iInfo, InstrumentBase *shadow)
{
	_setTypeInfo(shadow);
	shadow->accessInstrInfo()._indexName = iInfo.getIndexName();
	shadow->accessInstrInfo().setSlotId   (iInfo.getSlotId());
	shadow->accessInstrInfo().setInstanceIndex(iInfo.getInstanceIndex());
    if (iInfo._managedId != 0) { // Keep early shadow setup from crashing. 
        shadow->accessInstrInfo().setBaseRsrc (iInfo.getBaseRsrc());
        shadow->accessInstrInfo().accessTypeInfo().setRsrcId(iInfo.getTypeInfo().getInstrRsrcId()); 
        shadow->accessInstrInfo().setRsrcId   (iInfo.getRsrcId(), iInfo.getManagedResources());
    }
}

//-----------------------------------------------------------------------------
void InstrumentTable::registerDrivers()
{
	// Go thru each instrument type and register there drivers.
	for(InstrBaseList::iterator itr(_instrTypes.begin()); itr != _instrTypes.end(); ++itr)
		(*itr)->registerDrivers();

	BusManager::getInstance().setTBusState(IDrvReg);
}

//-----------------------------------------------------------------------------
void InstrumentTable::displayConfig(std::ostream &str, Core::ConfigDisplay::Flags flags,
									const std::string &offsIn) const
{
    InstanceTable &instanceTbl(InstanceTable::Reference());
    if (instanceTbl.isActive()) {
        str<<offsIn; // Print instancing info first. It will trim the InstrTable from what an lspci would show.
        instanceTbl.displayConfig(str);
    }
	str << offsIn << "Instrument SlotTable: NumInstruments=" << getNumInstruments()
	    << ", NumTypes=" << getNumInstrTypes()
	    << ", NumLabelTypes=" << _labelMap.size()
		<< std::endl;
	if (!_labelMap.empty()) {
		Cosmos::BitMask uLblSlots(_slotMask);
		str << offsIn << "  Labels:";
		for(LabelMap::const_iterator itr(_labelMap.begin()); itr != _labelMap.end(); ++itr)
			if (itr->second.any()) {
				uLblSlots -= itr->second;
				str<<" "<<itr->first<<"("<<itr->second<<")";
			}
		if (uLblSlots.any()) 
			str<<" <UnLabeled>("<<uLblSlots<<")";
		str<<std::endl;
	}
	std::string offs(offsIn+"    ");
	for(Cosmos::BitMask::iterator slot(_slotMask.begin()); !slot.atEnd(); ++slot) 
		str << offs << *getInstrBase(*slot) << std::endl;
}

// add label to associated slots
void InstrumentTable::setLabel(std::string const &label, Cosmos::BitMask const &slotMask)
{
//	std::cout << "InstrumentTable::setLabel " << label << slotMask;
	if (!label.empty()) {
		_labelMap[label] += slotMask;
//		std::cout << "-> " << _labelMap[label];
	}
//	std::cout << std::endl;
}

// get list of labeled slots (single label)
Cosmos::BitMask InstrumentTable::getLabeledSlots(std::string const &label) const
{
	LabelMap::const_iterator ltr(_labelMap.find(label));
//	std::cout << "InstrumentTable::getLabeledSlots " << label << ((ltr == _labelMap.end()) ? Cosmos::BitMask::emptyMask() : ltr->second) << std::endl;
	return (ltr == _labelMap.end()) ? Cosmos::BitMask::emptyMask() : ltr->second;
}

// get full list of space separated label names
std::string InstrumentTable::getLabelNames(int slot) const
{
	std::string names("");
	for(LabelMap::const_iterator ltr(_labelMap.begin()), etr(_labelMap.end()); ltr != etr; ++ltr) 
		if ((slot < 0) || ltr->second[slot]) {
			if (!names.empty()) names+=' ';
			names+=ltr->first;
		}
//	std::cout << "InstrumentTable::getLabelNames " << names << std::endl;
	return names;
}
