/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrTypeRsrcIter.h"
#include "RsrcItemIter.h"
#include "SlotRsrcIter.h"
#include "SiteRsrcIter.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/instrument/InstrumentBase.h"

using namespace LTXC;
using Core::Resource;

//-----------------------------------------------------------------------------
// Function local static variables must be global to module so they are 
//  instanciated at library load time to be thread safe.
namespace {
	std::set<std::string> const emptySet;

	Cosmos::TokenCodeSet pinTypeCodes;	// CodeSet for MeasType, NOTE: Clears coarseCounterModeA/B to Mode 0.
	const Cosmos::TokenCode _inPType    ("In",     Resource::IN_PIN, pinTypeCodes);
	const Cosmos::TokenCode _outPType   ("Out",    Resource::OUT_PIN, pinTypeCodes);
	const Cosmos::TokenCode _inoutPType ("InOut",  Resource::INOUT_PIN, pinTypeCodes);
	const Cosmos::TokenCode _psuedoPType("Psuedo", Resource::PSEUDO_PIN, pinTypeCodes);
	const Cosmos::TokenCode _supplyPType("Supply", Resource::SUPPLY_PIN, pinTypeCodes);
}

//-----------------------------------------------------------------------------
namespace LTXC { namespace Core { // Helper function to print a Resource 
	std::ostream &operator<<(std::ostream &str, const Resource &rhs) {
		rhs.print(str); 
		return str; 
	}
}}

//-----------------------------------------------------------------------------
Resource::~Resource()
{
	clearIndexInfo(); // Clear all content.  SPR 148501 = Helps to assure no usage after destruction.
	_rsrcId = 0; 
	_atMap  = 0;
	_stackState = 0;
}

//-----------------------------------------------------------------------------
Resource::Resource():
	_updCount(0), _rsrcId(0), _baseIndex(0), _atMap(0), _stackState(SetOp), _nameCount(0)
{
}

//-----------------------------------------------------------------------------
Resource::Resource(const Resource &rhs):
	TesterItf(), _rsrcMask(rhs._rsrcMask), _updCount(1), _rsrcId(rhs._rsrcId), 
	_baseIndex(rhs._baseIndex), _atMap(rhs._atMap), 
	_stackState(rhs._stackState), _nameStack(rhs._nameStack),
	_currName(rhs.getName()), _nameCount(1)
{
}

//-----------------------------------------------------------------------------
Resource::Resource(const Core::ResourceId &rId):
	_rsrcMask(rId.getMask()), _updCount(1), _rsrcId(&rId), 
	_baseIndex(0), _atMap(0), _stackState(SetOp), _nameCount(0)
{
}

//-----------------------------------------------------------------------------
Resource::Resource(const std::string &rsrcName, bool *vFlg):
	_updCount(0), _rsrcId(0), _baseIndex(0), _atMap(0), _stackState(SetOp), _nameCount(0)
{
	bool valid = updateId(rsrcName.c_str());
	if (vFlg) *vFlg = valid;
}

//-----------------------------------------------------------------------------
Resource::Resource(const char *rsrcName, bool *vFlg):
	_updCount(0), _rsrcId(0), _baseIndex(0), _atMap(0), _stackState(SetOp), _nameCount(0)
{
	bool valid = updateId(rsrcName);
	if (vFlg) *vFlg = valid;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Resource &Resource::operator=(const Core::ResourceId &rId)
{
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.

	_updCount++;
	_rsrcMask = rId.getMask();
	_atMap    = 0;
	_stackClr(&rId);

	return *this;
}

void Resource::clear() {
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.
	_updCount++;
	_baseIndex = 0;
	_rsrcMask.clear();
	_atMap    = 0;
	_stackClr(0);
}

//-----------------------------------------------------------------------------
Resource &Resource::operator&=(const Core::ResourceId &rsrcId)
{
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.

	if (!_rsrcMask.isAndChanged(rsrcId.getMask())) 
		return *this; // No change to AND result.

	_updCount++;
	_rsrcMask &= rsrcId.getMask();
	if (_rsrcMask.empty()) // Anded to nothing, set to empty (Null) condition.
		_stackClr(0);
	else if (_rsrcMask.isSingle()) // Anded to single Rsrc, set to Single Rsrc selection.
		_stackClr(&ResourceManager::Reference().getResourceItem(_rsrcMask.first()));
	else if (_rsrcMask == rsrcId.getMask())	// And'ed down to rsrcId itself.
		_stackClr(&rsrcId);
	else 
		_stackAnd(rsrcId);

	return *this;
}

//-----------------------------------------------------------------------------
Resource &Resource::operator|=(const Core::ResourceId &rsrcId)
{
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.

	if (rsrcId.getMask().empty() || _rsrcMask.isInclusive(rsrcId.getMask()))
		return *this; // No change to result.

	_updCount++;
	_rsrcMask |= rsrcId.getMask();
	if (_rsrcMask.isSingle()) // Ored to single Rsrc, set to Single Rsrc selection.
		_stackClr(&ResourceManager::Reference().getResourceItem(_rsrcMask.first()));
	else if (_rsrcMask == rsrcId.getMask()) // Or'ed to rsrcId itself.
		_stackClr(&rsrcId);
	else
		_stackOr(rsrcId);

	return *this;
}

//-----------------------------------------------------------------------------
Resource &Resource::operator-=(const Core::ResourceId &rsrcId)
{
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.

	if (rsrcId.getMask().empty() || _rsrcMask.isAndEmpty(rsrcId.getMask())) 
		return *this; // No change to result.

	_updCount++;
	_rsrcMask -= rsrcId.getMask();
	if (_rsrcMask.empty()) // Sub'd to nothing, set to empty (Null) condition.
		_stackClr(0);
	else if (_rsrcMask.isSingle()) // Sub'd to single Rsrc, set to Single Rsrc selection.
		_stackClr(&ResourceManager::Reference().getResourceItem(_rsrcMask.first()));
	else 
		_stackSub(rsrcId);

	return *this;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Resource &Resource::operator=(const Resource &rhs)
{
	if (this != &rhs) {
		clearIndexInfo();		// Invalidate RsrcIndexTbl on any alterations,

		_updCount++;
		_rsrcMask = rhs._rsrcMask;
		_atMap    = rhs._atMap;
		_stackSet(rhs);
	}
	return *this;
}

//-----------------------------------------------------------------------------
Resource &Resource::operator&=(const Resource &rhs)
{
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.

	if (_rsrcMask.empty() || !_rsrcMask.isAndChanged(rhs._rsrcMask))
		return *this; // No change to AND result.

	_updCount++;
	_rsrcMask &= rhs._rsrcMask;
	if (_rsrcMask.empty()) // Anded to nothing, set to empty (Null) condition.
		_stackClr(0);
	else if (_rsrcMask.isSingle()) // Anded to single Rsrc, set to Single Rsrc selection.
		_stackClr(&ResourceManager::Reference().getResourceItem(_rsrcMask.first()));
	else if (_rsrcMask == rhs._rsrcMask) // And'ed down to rhs itself.
		_stackSet(rhs);
	else
		_stackAnd(rhs);

	return *this;
}

//-----------------------------------------------------------------------------
Resource &Resource::operator|=(const Resource &rhs)
{
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.

	if (rhs._rsrcMask.empty() || _rsrcMask.isInclusive(rhs._rsrcMask))
		return *this; // No change to OR result.

	_updCount++;
	_rsrcMask |= rhs._rsrcMask;
	if (_rsrcMask.isSingle()) // Ored to single Rsrc, set to Single Rsrc selection.
		_stackClr(&ResourceManager::Reference().getResourceItem(_rsrcMask.first()));
	else if (_rsrcMask == rhs._rsrcMask) // Or'ed to rhs itself.
		_stackSet(rhs);
	else
		_stackOr(rhs);

	return *this;
}

//-----------------------------------------------------------------------------
Resource &Resource::operator-=(const Resource &rhs)
{
	clearIndexInfo();			// Invalidate RsrcIndexTbl on any alterations.

	if (rhs._rsrcMask.empty() || _rsrcMask.isAndEmpty(rhs._rsrcMask))
		return *this; // Already exclusive, nothing to do.

	_updCount++;
	_rsrcMask -= rhs._rsrcMask;
	if (_rsrcMask.empty()) // Subed to nothing, set to empty (Null) condition.
		_stackClr(0);
	else if (_rsrcMask.isSingle()) // subed to single Rsrc, set to Single Rsrc selection.
		_stackClr(&ResourceManager::Reference().getResourceItem(_rsrcMask.first()));
	else
		_stackSub(rhs);

	return *this;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
bool Resource::updateId(const Cosmos::NameToken &token)
{
	const ResourceId *id = ResourceManager::Reference().findResourceId(token);
	if (!id) id = _findIndexId(token);
	if ((!id) && (token.hasDot())) {
		// Check for a main group, removing the rhs of the dot. as in:: "zzzz.namexxx"
		Cosmos::NameToken sToken(token.dotToken());
		id = ResourceManager::Reference().findResourceId(sToken);
		if (!id) _findIndexId(sToken);
	}
	if (!id) {
		*this = ResourceManager::Reference().getNullResourceItem();
		return false;
	}
	*this = *id;
	return true;
}

//-----------------------------------------------------------------------------
bool Resource::isEquivalent(const Core::ResourceId &rId) const
{
	return ((_atMap == 0) &&	// If Attribute map or indexTbl is set from signal, cannot match RsrcId.
			(!_indexInfo.valid()) &&
			(((_rsrcId == &rId) && _nameStack.empty()) || // Quick test for single rsrcId
			 (_rsrcMask  == rId.getMask()))); // else check the mask itself.
}

//-----------------------------------------------------------------------------
bool Resource::isEquivalent(const Resource &rhs) const
{
	return ((_atMap == rhs._atMap) &&
			(_indexInfo == rhs._indexInfo) &&
			(_rsrcMask  == rhs._rsrcMask));
}

//-----------------------------------------------------------------------------
bool Resource::hasIntersect (const Core::ResourceId &rsrcItem) const
{
	return _rsrcMask.hasIntersect(rsrcItem.getMask());
}

//-----------------------------------------------------------------------------
const std::string &Resource::getName() const
{
	if (_rsrcId) return _rsrcId->getName();
	if (_nameCount != _updCount) _buildName();
	return _currName;
}

//-----------------------------------------------------------------------------
void Resource::print(std::ostream &ostr) const
{
	ostr << getName() << "  Rsrcs:" << constructMask();
}

//-----------------------------------------------------------------------------
void Resource::displayInternals(std::ostream &ostr) const
{
	ostr<<*this<<std::endl
		<<"  UCnt["<<_updCount<<"], AtMap[0x"<<std::hex<<_atMap<<"]";
	if (_rsrcId) ostr<<", RsrcId: "<<*_rsrcId;
	ostr<<std::endl;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::ResourceId *Resource::_findIndexId(const Cosmos::NameToken &token)
{
	// Check for a indexed group as in:: "namexxx[y]"
	if (!token.hasIndex()) return 0;

	// Find base group, if exists.
	const ResourceId *id = ResourceManager::Reference().findResourceId(token.indexToken());
	if (!id) return 0;

	// Base group found, extra index.
	int x = token.index();
	Cosmos::BitMask::iterator itr(id->getMask().begin());
	itr += x;
	if (itr == id->getMask().end()) return 0;

	// Index is valid, return rsrcItem.
	return ResourceManager::Reference().findResourceItem(*itr);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
Resource::ArrayIndexIter Resource::_getIndexIter(int currIdx) const
{
	unsigned int idx = 0;		// The default index is 0.
	if (currIdx >= 0) {
		if (_indexInfo.valid() && _indexInfo->isValid()) {
			if (_indexInfo->hasDups()) {
				DuplicateRsrcIndexMap::const_iterator dupItr(_indexInfo->dupMap().find(currIdx));
				if (dupItr != _indexInfo->dupMap().end())
					return ArrayIndexIter(dupItr->second);
			}
			if (currIdx < (int)_indexInfo->indexTbl().size()) idx = _indexInfo->indexTbl()[currIdx];
		}
		else idx = currIdx;
	}
	return ArrayIndexIter(idx);
}

//-----------------------------------------------------------------------------
Resource::ArrayIndexIter Resource::getArrayIndexIter() const
{
	return _getIndexIter(_baseIndex);
}
//-----------------------------------------------------------------------------
int Resource::getArraySize() const
{
	int ret;
	if (_indexInfo.valid() && _indexInfo->isValid()) {
		ret = _indexInfo->getArraySize();
	}
	else {
		//Don't know how do create such an _indexInfo...
		ret = getNumResourceItems();
	}
	return ret;
}
//-----------------------------------------------------------------------------
void Resource::setIndexInfo(Resource::RsrcIndexInfo *indexInfo)
{
	_baseIndex = 0;
	_indexInfo = indexInfo;
}

//-----------------------------------------------------------------------------
void Resource::setIndexInfo(const Resource &rhs)
{
	_baseIndex = rhs._baseIndex;
	_indexInfo = rhs._indexInfo;
}

//-----------------------------------------------------------------------------
void Resource::clearIndexInfo()
{
	_indexInfo = 0;
}

//-----------------------------------------------------------------------------
const Resource::RsrcIndexTbl *Resource::currRsrcIndexTbl() const 
{
	if (_indexInfo.valid() && _indexInfo->isValid()) 
		return &_indexInfo->indexTbl();
	return 0;
}

//-----------------------------------------------------------------------------
void Resource::setAttributeMap(const Resource::AttributeMap &atMap)
{
	_atMap = &atMap;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
const Core::InstrumentTypeInfo *Resource::currInstrTypeInfo() const
{ 
	ResourceManager &rMgr = ResourceManager::Reference();
	Cosmos::BitMask tmpMask;
	constructMask(tmpMask, true);
	InstrumentBase *instr(rMgr.getResourceItem(tmpMask.first()).currInstrumentBase());
	if (!instr) return 0;
	if (instr->getInstrTypeInfo().getInstrRsrcId().getMask().isInclusive(tmpMask))
		return &instr->getInstrTypeInfo();
	return 0;
}

//-----------------------------------------------------------------------------
const Core::InstrumentInfo *Resource::currInstrInfo() const
{ 
	ResourceManager &rMgr = ResourceManager::Reference();
	Cosmos::BitMask tmpMask;
	constructMask(tmpMask, true);
	InstrumentBase *instr(rMgr.getResourceItem(tmpMask.first()).currInstrumentBase());
	if (!instr) return 0;
	if (instr->getInstrInfo().getRsrcId().getMask().isInclusive(tmpMask))
		return &instr->getInstrInfo();
	return 0;
}

//-----------------------------------------------------------------------------
Core::InstrumentBase *Resource::currInstrumentBase() const
{ 
	ResourceManager &rMgr = ResourceManager::Reference();
	Cosmos::BitMask tmpMask;
	constructMask(tmpMask, true);
	InstrumentBase *instr(rMgr.getResourceItem(tmpMask.first()).currInstrumentBase());
	if ((instr) && (instr->getInstrTypeInfo().getInstrRsrcId().getMask().isInclusive(tmpMask)))
		return instr;
	return 0;
}

//-----------------------------------------------------------------------------
Core::RegisterBus *Resource::currRegisterBus() const
{ 
	ResourceManager &rMgr = ResourceManager::Reference();
	Cosmos::BitMask tmpMask;
	constructMask(tmpMask, true);
	RegisterBus &rBus(rMgr.getResourceItem(tmpMask.first()).getRegisterBus());
	if (rMgr.getSegmentGroup(rBus.getUid()).getMask().isInclusive(tmpMask))
		return &rBus;
	return 0;
}

//-----------------------------------------------------------------------------
const Core::ResourceItem &Resource::getFirstResourceItem() const
{
        int first = _rsrcMask.isSingle() ? _rsrcMask.first() : _rsrcMask.firstIntersect(getSiteRsrcs());
	return ((first >= 0)  
			? ResourceManager::Reference().getResourceItem(first)
			: ResourceManager::Reference().getNullResourceItem());
}

const Core::InstrumentTypeInfo &Resource::getInstrTypeInfo() const
{ 
	const Core::InstrumentTypeInfo *tInfo(currInstrTypeInfo());
	if (tInfo) return *tInfo;
	return InstrumentTypeInfo::getNullInfo();
}

const Core::InstrumentInfo &Resource::getInstrInfo() const
{ 
	const Core::InstrumentInfo *iInfo(currInstrInfo());
	if (iInfo) return *iInfo;
	return InstrumentInfo::getNullInfo();
}

Core::RegisterBus &Resource::getRegisterBus() const
{ 
	RegisterBus *rBus(currRegisterBus());
	if (rBus) return *rBus;
	return RegisterBus::getNullBus();
}

Core::Instrument &Resource::getInstrument() const
{ 
	InstrumentBase *instr(currInstrumentBase());
	if (instr) return instr->getInstrument();
	COSMOS_THROW(Cosmos::RuntimeError, 
				 "TesterBus::Resource:getInstrument not valid", ("curr Rsrc="+getName()));
}

//-----------------------------------------------------------------------------
int Resource::getSiteId() const
{ 
	if (isThreadEnabled()) {
		ResourceManager &rMgr = ResourceManager::Reference();
		Cosmos::BitMask tmpMask;
		constructMask(tmpMask, true);
		int siteId = rMgr.getResourceItem(tmpMask.first()).getSiteId();
		if (siteId < 0) return -1;
		return (rMgr.getSiteGroup(siteId).getMask().isInclusive(tmpMask)) ? siteId : -1;
	}
	ResourceManager::SiteGroups const siteGrps(ResourceManager::Reference().getSiteGroups());
	if (siteGrps.size() == 1) return siteGrps.begin()->first;
	if (siteGrps.size() <= 0) return 0;
	return -1;
}

//-----------------------------------------------------------------------------
int Resource::getSlotId() const
{ 
	const InstrumentInfo *iInfo(currInstrInfo());
	if (iInfo) return iInfo->getSlotId();
	return -1;
}

//-----------------------------------------------------------------------------
int Resource::getInstrItemId() const
{ 
	const InstrumentInfo *iInfo(currInstrInfo());
	if (iInfo) return iInfo->getInstrItemId();
	return -1;
}

//-----------------------------------------------------------------------------
int Resource::getInstrTypeId() const
{ 
	const InstrumentTypeInfo *tInfo(currInstrTypeInfo());
	if (tInfo) return tInfo->getTypeId();
	return -1;
}

//-----------------------------------------------------------------------------
int Resource::getInstrRelativeId() const
{
	Cosmos::BitMask tmpMask;
	constructMask(tmpMask, true);
	if (!tmpMask.isSingle()) return -1;
	return ResourceManager::Reference().getResourceItem(tmpMask.first()).getInstrRelativeId();
}

//-----------------------------------------------------------------------------
std::string Resource::getPogoName() const
{
	Cosmos::BitMask tmpMask;
	constructMask(tmpMask, true);
	if (!tmpMask.isSingle()) return "Invalid Pogo";
	const ResourceItem& rsrcItem(ResourceManager::Reference().getResourceItem(tmpMask.first()));
	InstrumentBase* instr(rsrcItem.currInstrumentBase());
	if ( instr == NULL ) return "Invalid Pogo";
	return instr->getPogoId(rsrcItem);
}

//-----------------------------------------------------------------------------
int Resource::getNumInstrTypes() const
{
	return InstrTypeRsrcIter(*this).numItems();
}

//-----------------------------------------------------------------------------
int Resource::getNumSlots() const
{
	return SlotRsrcIter(*this).numItems();
}

//-----------------------------------------------------------------------------
int Resource::getNumSites() const
{
	return SiteRsrcIter(*this).numItems();
}

//-----------------------------------------------------------------------------
int Resource::getNumResourceItems() const
{
	return RsrcItemIter(*this).numItems();
}

//-----------------------------------------------------------------------------
const std::set<std::string> &Resource::getAttribute(const std::string &token,
													std::set<std::string> *accumSet, 
													AttributeGroupingMode grpMode) const
{
	if (_atMap) {				// Resource object attributes over-ride ResourceItem attributes.
		AttributeMap::const_iterator itr = _atMap->find(token);
		if (itr != _atMap->end()) 
			if (!accumSet) return itr->second;
			else {
				*accumSet = itr->second;
				return *accumSet;
			}
	}

	ResourceManager &rsrcMngr = ResourceManager::Reference();
	Cosmos::BitMask currMask;	// Get current mask for context.
	constructMask(currMask);
	if (currMask.isSingle()) {		// If not in parent and single resource, check resource itself.
		const std::set<std::string> &aSet = rsrcMngr.getResourceItem(currMask.first()).getAttribute(token);
		if (!accumSet) return aSet;
		else {
			*accumSet = aSet;
			return *accumSet;
		}
	}

	if (accumSet) {
		accumSet->clear();		// Clear set for start of build-up.
		if (grpMode == Or) {
			for (Cosmos::BitMask::iterator sItr(currMask.begin()); !sItr.atEnd(); ++sItr) {
				const std::set<std::string> &aSet = rsrcMngr.getResourceItem(*sItr).getAttribute(token);
				for (std::set<std::string>::const_iterator vItr = aSet.begin(); vItr != aSet.end(); ++vItr)
					accumSet->insert(*vItr);
			}
		}
		else if (grpMode == And) { // And attribute values, for the values shared by all.
			// First initialize accumSet to attribute of rsrc[0].
			Cosmos::BitMask::iterator sItr(currMask.begin());
			if (!sItr.atEnd())  // Copy values of first signal in group.
				*accumSet = rsrcMngr.getResourceItem(*sItr).getAttribute(token);

			for (++sItr; (!accumSet->empty() && !sItr.atEnd()); ++sItr) {
				const std::set<std::string> &aSet = rsrcMngr.getResourceItem(*sItr).getAttribute(token);
				if (aSet.empty()) accumSet->clear();
				else
					for(std::set<std::string>::iterator vItr(accumSet->begin()),
							prev(accumSet->end()); vItr != accumSet->end(); )
						if (aSet.count(*vItr)) {
							prev = vItr;
							++vItr; // Common attribute, keep it.
						}
						else {
							accumSet->erase(vItr); // Not common, delete it.
							vItr = (prev == accumSet->end()) ? accumSet->begin() : prev;
						}
			}
		}
		return *accumSet;
	}
	return emptySet;
}

//-----------------------------------------------------------------------------
bool Resource::testAttribute(const std::string &token, const std::string &value, 
							 AttributeGroupingMode grpMode) const
{
	const std::set<std::string> &baseSet = getAttribute(token);
	if (!baseSet.empty()) return (baseSet.count(value) != 0);
	if (!_rsrcMask.isMulti() || (grpMode == GroupNone)) return false;

	std::set<std::string> mySet; // GroupMode test selected and multi-pin and token not overriden by parent.
	return (getAttribute(token, &mySet, grpMode).count(value) != 0);
}

//-----------------------------------------------------------------------------
unsigned int Resource::getTypeInfo(AttributeGroupingMode grpMode) const
{
	const std::set<std::string> *baseSet = &getAttribute("Type");
	std::set<std::string> mySet;
	if (baseSet->empty()) {
		if (!_rsrcMask.isMulti() || (grpMode == GroupNone)) return 0;

		// GroupMode test selected and multi-pin and token not overriden by parent.
		baseSet = &getAttribute("Type", &mySet, grpMode);
	}

	// Special handling to get Type info. 
	unsigned int rType = 0;
	for (std::set<std::string>::const_iterator itr = baseSet->begin(); itr != baseSet->end(); ++itr) {
		const Cosmos::TokenCode *tcode(pinTypeCodes.find(itr->c_str()));
		if (tcode) rType |= tcode->code();
	}
	return rType;
}

const Cosmos::TokenCodeSet & Resource::getTypeTokenCodeSet()
{
	return pinTypeCodes;
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
namespace {
	const std::string mixName("Mixed");
	enum { MaxNames= 6 };
}

const char *Resource::baseName() const {
	return "Rsrc";
}

void Resource::_buildName() const
{
	_nameCount = _updCount;
	if (_nameStack.empty()) {
		_currName = "<Null>";
		return;
	}
	_currName = baseName();
	_currName += "(";
	_currName += _nameStack[0]._rId->getName();
	for(unsigned int i = 1; i < _nameStack.size(); i++) {
		const ResourceId *rid(_nameStack[i]._rId);
		const std::string &name((rid)?rid->getName():mixName);
		switch (_nameStack[i]._iType & TypeMask) {
		case AndOp : _currName += "&"+name; break;
		case OrOp  : _currName += "|"+name; break;
		case SubOp : _currName += "-"+name; break;
		default:     _currName += "*"+name; break;
		}
	}
	if (_nameStack.size() > MaxNames)
		_currName += "***"; 
	_currName += ")";
}

void Resource::_stackClr(const Core::ResourceId *rId)
{
	_rsrcId     = rId;
	_stackState = SetOp;
	_nameStack.clear();
}

void Resource::_stackSet(const Resource &rhs)
{
	_rsrcId     = rhs._rsrcId;
	_stackState = rhs._stackState;
	_nameStack  = rhs._nameStack;
}

void Resource::_stackAnd(const Resource &rhs) 
{
	if (_rsrcId != 0) {		 // We are single anding in a new element.
		const ResourceId *rid(_rsrcId);
		_rsrcId = 0;			// Clear our RsrcId.
		if (rhs._rsrcId) { 		// Anded element is single.
			_nameStack.push_back(StackItem(SetOp, rid));
			_nameStack.push_back(StackItem(AndOp, rhs._rsrcId));
			_stackState = AndOp;
		}
		else { // Other side is multi, we are single, reverse construction.
			_stackSet(rhs);
			_stackAnd(*rid);
		}
		return;
	}
	_stackState |= AndOp;
	if (rhs._rsrcId) {		  // Anded element is single, we are multi
		// see if any of our elements can be eliminated.
		if (_nameStack.size() < MaxNames)
			_nameStack.push_back(StackItem(AndOp, rhs._rsrcId));
		else if (_nameStack.size() <= MaxNames)
			_nameStack.push_back(StackItem(AndMix, 0));
		return;
	}
	// Multi/Multi see what we can do.
	if (_nameStack.size() <= MaxNames)
		_nameStack.push_back(StackItem(AndMix, 0));
}

void Resource::_stackOr(const Resource &rhs) 
{
	if (_rsrcId != 0) {		 // We are single oring in a new element.
		const ResourceId *rid(_rsrcId);
		_rsrcId = 0;			// Clear our RsrcId.
		if (rhs._rsrcId) { 		// Ored element is single.
			_nameStack.push_back(StackItem(SetOp, rid));
			_nameStack.push_back(StackItem(OrOp, rhs._rsrcId));
			_stackState = OrOp;
		}
		else { // Other side is multi, we are single, reverse construction.
			_stackSet(rhs);
			_stackOr(*rid);
		}
		return;
	}
	_stackState |= OrOp;
	if (rhs._rsrcId) {		  // Ored element is single, we are multi.
		// see if any of our elements can be eliminated.
		if (_nameStack.size() < MaxNames) {
			_nameStack.push_back(StackItem(OrOp, rhs._rsrcId));
			return;
		}
	}
	// Multi/Multi see what we can do.
	if (_nameStack.size() <= MaxNames)
		_nameStack.push_back(StackItem(OrMix, 0));
}

void Resource::_stackSub(const Resource &rhs) 
{
	if (_rsrcId) {
		_nameStack.push_back(StackItem(SetOp, _rsrcId));
		_rsrcId = 0;
		if (rhs._rsrcId) 		// Subtracted element is single.
			_nameStack.push_back(StackItem(SubOp, rhs._rsrcId));
		else {
			//see if any rhs elements can be eliminated.
			_nameStack.push_back(StackItem(SubMix, 0));
		}
		_stackState |= SubOp;
		return;
	}
	_stackState |= SubOp;
	if (rhs._rsrcId) {		// Subtracted element is single, we are multi.
		// see if any of our elements can be eliminated.
		if (_nameStack.size() < MaxNames)
			_nameStack.push_back(StackItem(SubOp, rhs._rsrcId));
		else if (_nameStack.size() <= MaxNames)
			_nameStack.push_back(StackItem(SubMix, 0));
		return;
	}
	// Multi/Multi 
	if (_nameStack.size() <= MaxNames)
		_nameStack.push_back(StackItem(SubMix, 0));
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
