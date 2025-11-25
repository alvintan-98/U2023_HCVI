/*************************************************************************\    
* (c) Copyright 2002-2009 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "testerbus/itacap/ItaFactory.h"
#include "cosmlib/file/FileUtil.h"
#include <vector>
#include <string>
#include "cosmlib/string_util/OStreamFlags.h"
#include "cosmlib/thread_support/Mutex.h"
#include "InstrumentBase.h"
#include <algorithm>

using namespace LTXC;
using Core::InstrumentTypeInfo;
using Core::InstrumentInfo;

namespace {
	std::string DbgName("DebugTestCase::LocalCopyOfInstrumentInfo");
	std::string nullStr;
	std::string nullInstrStr("NullInstrument");
	std::set<std::string> const emptySet;

	Cosmos::Mutex _myMutex;
	int _knownITypes(0);
	int _knownIItems(0);

	int getNextTypeId() {
		Cosmos::Mutex::Lock lock(_myMutex);
		return _knownITypes++;
	}

	int getNextItemId() {
		Cosmos::Mutex::Lock lock(_myMutex);
		return _knownIItems++;
	}

	const char *shortenTName(const std::string &tname, const std::string &fname) {
		if ((tname != fname) && !tname.empty()) return tname.c_str(); // No change.
		if ((fname.find("LTXC_") == 0) && (fname.size() > 5))
			return &tname.c_str()[5];
		return fname.c_str();
	}
	InstrumentTypeInfo _nullTInfo("NullType", "NullClass", "LTXC:Core", "");  // IType Id[0]
	InstrumentInfo     _nullIInfo(&_nullTInfo);              // IInfo Item[0]
}

//-----------------------------------------------------------------------------
const InstrumentTypeInfo &InstrumentTypeInfo::getNullInfo()
{
	return _nullTInfo;
}

const InstrumentInfo &InstrumentInfo::getNullInfo()
{
	return _nullIInfo;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrumentTypeInfo::InstrumentTypeInfo(const std::string &t, const std::string &c, 
									   const std::string &f, const std::string &d):
	_typeId(getNextTypeId()), _typeName(shortenTName(t,f)), 
	_className(c), _factoryName(f), _installDir(d),
	_rsrcId(0)
{
}

InstrumentTypeInfo::~InstrumentTypeInfo()
{
}

//-----------------------------------------------------------------------------
const Core::ResourceId &InstrumentTypeInfo::getInstrRsrcId() const
{
	if (_rsrcId) return *_rsrcId;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentTypeInfo::getInstrRsrcId not valid", ("Instr: "+_typeName));
}

//-----------------------------------------------------------------------------
int InstrumentTypeInfo::addInstr(int slotId, Core::Instrument *instr)
{
	if (this == &_nullTInfo) {
		std::stringstream detail;
		detail<<"Slot:"<<slotId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NullInstrTypeInfo::addInstr not valid", detail.str());
	}

	_slotList += slotId;
	_instrList.push_back(instr);
	return _instrList.size()-1;
}

void InstrumentTypeInfo::setRsrcId(const Core::ResourceId &typeId)
{
	if (this == &_nullTInfo) {
		std::stringstream detail;
		detail<<"RsrcId:"<<typeId;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NullInstrTypeInfo::setRsrcId not valid", detail.str());
	}
	_rsrcId = &typeId;
}

//-----------------------------------------------------------------------------
bool InstrumentTypeInfo::factoriesInstantiated() const
{
	Cosmos::Mutex::Lock lock(_myMutex);	// If no drivers, they are not instanciated yet.
	return !_factoryTree.empty();
}

Core::ItaFactory *InstrumentTypeInfo::findFactory(const Cosmos::Token &name) const
{
	Cosmos::Mutex::Lock lock(_myMutex);
	return _factoryTree.find(name);
}

Core::ItaFactory &InstrumentTypeInfo::getFactory(const Cosmos::Token &name) const
{
	Core::ItaFactory *fac(findFactory(name));
	if (fac) return *fac;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentTypeInfo::getFactory() Factory not found",
				 ("Instr: "+_factoryName+", property: "+name.c_str()));
}

void InstrumentTypeInfo::getFactoryList(std::vector<std::string> &list) const
{
	Cosmos::Mutex::Lock lock(_myMutex);
	_factoryTree.list(list);
}

//-----------------------------------------------------------------------------
void InstrumentTypeInfo::addFactory(Core::ItaFactory &fac)
{
	if (this == &_nullTInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NullInstrTypeInfo::addFactory not valid", 
					 ("FactoryName:"+fac.getName()));

	Cosmos::Mutex::Lock lock(_myMutex);
	ItaFactory *cur(_factoryTree.find(fac.getNameToken()));
	if (!cur) _factoryTree.insert(fac.getNameToken(), &fac);
	else if ((cur != &fac) && (_className != DbgName))
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentTypeInfo::addFactory() Factory already exits",
					 ("Instr: "+_typeName+", property: "+fac.getAreaName()));
}

//-----------------------------------------------------------------------------
void InstrumentTypeInfo::displayConfig(std::ostream &ostr) const
{
	bool doXml(Cosmos::OStreamFlags::isXml(ostr));
	if (doXml) {
		ostr <<"<InstrumentType>"<<std::endl
			 <<"<FactoryName>"<<_factoryName<<"</FactoryName>"
			 <<"<TypeId>"<<_typeId<<"</TypeId>"
			 <<"<TypeName>"<<_typeName<<"</TypeName>"
			 <<"<ClassName>"<<_className<<"</ClassName>"
			 <<"<SlotList>"<<_slotList<<"</SlotList>"
			 <<"<Instantiated>"<<(factoriesInstantiated()?"true":"false")<<"</Instantiated>"
			 <<std::endl;
		if (!_installDir.empty() &&
			(_installDir != Cosmos::FileUtil::getArchPath()))
			ostr <<"<InstallDir>"<<_installDir<<"</InstallDir>"<<std::endl;
	}
	else {
		ostr << _factoryName << ":: FactoryId= "<<_typeId
			 << ", SlotList= "<<_slotList
			 << "  Type: "<<_typeName
			 << ", Class: "<<_className <<std::endl;
		if (!_installDir.empty() &&
			(_installDir != Cosmos::FileUtil::getArchPath()))
			ostr <<"  InstallDir>"<<_installDir<<std::endl;
		ostr << "  Factories ";
		if (factoriesInstantiated()) ostr << "instantiated, ";
		else ostr << " NOT instantiated, ";
		ostr << _factoryTree.size() << " factories"<<std::endl;
	}
	if (!_factoryTree.empty()) {
		std::vector<std::string> list;
		getFactoryList(list);
		std::sort (list.begin(), list.end()); // sort in alphabetical order
		if (doXml) {
			ostr <<"<Factories>"<<std::endl;
			for (int i = 0, size = list.size(); i<size; )
				ostr <<"<Factory>"<<list[i]<<"</Factory>";
			ostr <<"</Factories>"<<std::endl;
		}
		else {
			ostr << "  Factories: ";
			int slen = 0;
			for (int i = 0, size = list.size(); i<size; ) {
				ostr << list[i];
				if (++i < size) {
					ostr << ", ";
					slen += list[i].size() + 2;
					if (slen > 60) {
						ostr << std::endl << "           ";
						slen = 0;
					}
				}
			}
			ostr <<std::endl;
		}
	}
	if (doXml)
		ostr <<"</InstrumentType>"<<std::endl;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
InstrumentInfo::InstrumentInfo(InstrumentTypeInfo *tinfo):
	_itemId(getNextItemId()), _parent(0), _pogoMap(0),
	_typeInfo(tinfo), _rsrcId(0), _managedId(0), _baseRsrc(-1), _instanceIndex(0), _slotId(-1)
{
}

InstrumentInfo::~InstrumentInfo()
{
	if (_name == DbgName) delete _typeInfo;
}

//-----------------------------------------------------------------------------
void InstrumentInfo::setTypeInfo(InstrumentTypeInfo *tInfo)
{
	if (this == &_nullIInfo) {
		std::stringstream detail;
		if (tInfo) detail<<"TypeInfo:"<<tInfo->getFactoryName();
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NullInstrInfo::setTypeInfo not valid", detail.str());
	}
	_typeInfo = tInfo;
}

void InstrumentInfo::setSlotId(int sNum)
{
	if (this == &_nullIInfo) {
		std::stringstream detail;
		detail<<"Slot:"<<sNum;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NullInstrInfo::setSlotId not valid", detail.str());
	}
	_slotId   = sNum;
}

void InstrumentInfo::setBaseRsrc(int rNum)
{
	if (this == &_nullIInfo) {
		std::stringstream detail;
		detail<<"BaseRsrc:"<<rNum;
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NullInstrInfo::setBaseRsrc not valid", detail.str());
	}
	_baseRsrc = rNum;
}

void InstrumentInfo::setInstanceIndex(int idx)
{
	if (this == &_nullIInfo)
		COSMOS_THROW(Cosmos::RuntimeError, "NullInstrInfo::setInstanceIndex not valid", "");

	_instanceIndex = idx;
}

void InstrumentInfo::setRsrcId(const Core::ResourceId &id, const Core::ResourceId &mg)
{
	if (this == &_nullIInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NullInstrInfo::setRsrcId not valid", ("RsrcId:"+id.getName()));
	_rsrcId    = &id;
	_managedId = &mg;
}

void InstrumentInfo::addAttributes(const Core::AttributeMap &map)
{
	if (this == &_nullIInfo)
		COSMOS_THROW(Cosmos::RuntimeError, "NullInstrInfo::addAttributes not valid", "");

    _atMap.insert(map.begin(), map.end());
}

//-----------------------------------------------------------------------------
const Cosmos::BitMask &InstrumentInfo::getRsrcList() const
{
	if (!_name.empty())  // Assure access is after we are initialized.
		return _rsrcList;
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getRsrcList Instrument not configured", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getRsrcList Instrument not configured", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

const std::string &InstrumentInfo::getName() const
{ 
	if (!_name.empty())
	  return _name;
	return nullInstrStr;
}

const std::string &InstrumentInfo::getUniqueId() const
{ 
	if (!_name.empty())  // Assure access is after we are initialized.
		return _uniqueId; // Return what we have which could be empty.
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getUniqueId Instrument not configured", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getUniqueId Instrument not configured", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

const std::string &InstrumentInfo::getIndexName() const
{ 
	if (!_indexName.empty()) return _indexName;
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getIndexName Instrument not configured", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getIndexName Instrument not configured", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

const InstrumentTypeInfo &InstrumentInfo::getTypeInfo() const
{
	if (_typeInfo != 0) return *_typeInfo;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getTypeInfo, Info not set == Illegal", ("Instr: "+_name));
}

InstrumentTypeInfo &InstrumentInfo::accessTypeInfo()
{
	if (_typeInfo != 0) return *_typeInfo;
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::accessTypeInfo, Info not set == Illegal", ("Instr: "+_name));
}

Core::InstrumentBase &InstrumentInfo::getInstrBase() const
{
	if (_parent != 0) return *_parent;
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getInstrBase, Parent not set == Illegal", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getInstrBase, Parent not set == Illegal", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

Core::Instrument &InstrumentInfo::getInstr() const
{
	return getInstrBase().getInstrument();
}

const Core::InstrumentId &InstrumentInfo::getId() const
{
	return _instrId;
}

const std::string &InstrumentInfo::getVRev() const
{
	return _instrId.getFullVRev();
}

const Core::InstrumentPogoMap &InstrumentInfo::getPogoMap() const
{
	if (_pogoMap != 0) return *_pogoMap;
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getPogoMap PogoMap not set == Illegal", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getPogoMap PogoMap not set == Illegal", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

int InstrumentInfo::getInstanceIndex() const
{
	return _instanceIndex;
}

int InstrumentInfo::getInstrTypeId() const 
{
	return getTypeInfo().getTypeId();
}

int InstrumentInfo::getInstrItemId() const 
{
	return _itemId;
}

int InstrumentInfo::getSlotId() const 
{
	return _slotId;
	//	if (_slotId >= 0) return _slotId;
	//	COSMOS_THROW(Cosmos::RuntimeError, 
	//				 "InstrumentInfo::getSlotId Instrument not configured", ("Instr: "+_name));
}

int InstrumentInfo::getBaseRsrc() const 
{
	if (_baseRsrc >= 0) return _baseRsrc;
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getBaseRsrc Instrument not configured", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getBaseRsrc Instrument not configured", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

const Core::ResourceId &InstrumentInfo::getRsrcId() const
{
	if (_rsrcId) return *_rsrcId;
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getRsrcId Id not set", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getRsrcId Id not set", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

const Core::ResourceId &InstrumentInfo::getManagedResources() const
{
	if (_managedId) return *_managedId;
	if (!_typeInfo)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "InstrumentInfo::getManagedResources not set", ("Instr: "+_name+", Type: <null>"));
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "InstrumentInfo::getManagedResources not set", ("Instr: "+_name+", Type: "+_typeInfo->getFactoryName()));
}

std::string InstrumentInfo::getPathName() const
{
        if (_parent == 0)
	        return nullInstrStr; // Prevent getInstrBase() from throwing an exception if we have no parent. SPR146881
	std::string path(getInstrBase().getName());
	path += ':';
	if (!_indexName.empty()) path += _indexName;
	else {
		std::stringstream sstr;
		sstr<<"Slot"<<getSlotId();
		path+= sstr.str();
	}
	return path;
}

const std::set<std::string> &InstrumentInfo::getAttribute(const std::string &token) const
{
	AttributeMap::const_iterator itr = _atMap.find(token);
	if (itr != _atMap.end()) return itr->second;
	return emptySet;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// Special instanciation:: Intended for test-case usage only.
InstrumentInfo::InstrumentInfo(int slot, int baseRsrc, InstrumentTypeInfo *tinfo):
	_itemId(getNextItemId()), _name(DbgName), _parent(0), _pogoMap(0),
	_typeInfo(tinfo), _rsrcId(0),	_baseRsrc(baseRsrc), _slotId(slot)
{
	if (!tinfo) 
		_typeInfo = new InstrumentTypeInfo("DebugTestCase", DbgName, "TestCase_Factory", 
										   Cosmos::FileUtil::getArchPath());
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core { 
	std::ostream &operator<<(std::ostream &str, const InstrumentInfo &rhs) 
	{
		if(Cosmos::OStreamFlags::isXml(str)) {
			if (!rhs._indexName.empty())
				str << "<Index>"<<rhs._indexName<<"</Index>";
			str << "<Slot>"<<(int)rhs._slotId<<"</Slot>"
				<<rhs.getId();
		}
		else {
			if (!rhs._indexName.empty())
				str <<rhs._indexName<<" ";
			str << "Slot["<<rhs._slotId<<"]:"<<rhs._name;
		}
		return str;
	}
}}
//-----------------------------------------------------------------------------
