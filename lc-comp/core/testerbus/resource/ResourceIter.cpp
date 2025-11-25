/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "ResourceIter.h"
#include "ResourceManager.h"
#include "testerbus/hwaccess/RegisterBus.h"
#include "testerbus/instrument/InstrumentBase.h"

#include <typeinfo>


using namespace LTXC;
using Core::ResourceIter;
//-----------------------------------------------------------------------------
ResourceIter::ResourceIter(const Core::Resource &pRsrc, const char *itrTypeName):
	_siteAdjMask(pRsrc._rsrcMask),
	_firstRsrc(-1), 
	_currIndex(-1), 
	_parRsrc(&pRsrc) 
{
	_siteAdjMask &= pRsrc.getSiteRsrcs();
}

//-----------------------------------------------------------------------------
ResourceIter::ResourceIter(const Core::ResourceIter &rhs, const char *itrTypeName):
	_siteAdjMask(rhs._siteAdjMask),
	_firstRsrc(rhs._firstRsrc),
	_currIndex(rhs._currIndex), 
	_parRsrc(rhs._parRsrc) 
{
}

//-----------------------------------------------------------------------------
ResourceIter::~ResourceIter()
{
}

//--------------------------------------------------------------------------
const Core::InstrumentTypeInfo *ResourceIter::currInstrTypeInfo() const
{ 
	if (_currIndex < 0) return 0;
	InstrumentBase *instr(ResourceManager::Reference().getResourceItem(_firstRsrc).currInstrumentBase());
	if (!instr) return 0;
	_tmpMask  = _siteAdjMask;
	_tmpMask &= getCurrIterMask();
	if (instr->getInstrTypeInfo().getInstrRsrcId().getMask().isInclusive(_tmpMask))
		return &instr->getInstrTypeInfo();
	return 0;
}

//-----------------------------------------------------------------------------
const Core::InstrumentInfo *ResourceIter::currInstrInfo() const
{ 
	if (_currIndex < 0) return 0;
	InstrumentBase *instr(ResourceManager::Reference().getResourceItem(_firstRsrc).currInstrumentBase());
	if (!instr) return 0;
	_tmpMask  = _siteAdjMask;
	_tmpMask &= getCurrIterMask();
	if (instr->getInstrInfo().getRsrcId().getMask().isInclusive(_tmpMask))
		return &instr->getInstrInfo();
	return 0;
}

//-----------------------------------------------------------------------------
Core::InstrumentBase *ResourceIter::currInstrumentBase() const
{ 
	if (_currIndex < 0) return 0;
	Core::InstrumentBase *instr(ResourceManager::Reference().getResourceItem(_firstRsrc).currInstrumentBase());
	if (!instr) return 0;
	_tmpMask  = _siteAdjMask;
	_tmpMask &= getCurrIterMask();
	if (instr->getInstrTypeInfo().getInstrRsrcId().getMask().isInclusive(_tmpMask))
		return instr;
	return 0;
}

//-----------------------------------------------------------------------------
Core::RegisterBus *ResourceIter::currRegisterBus() const
{ 
	if (_currIndex < 0) return 0;
	ResourceManager &rMgr = ResourceManager::Reference();
	RegisterBus &rBus(rMgr.getResourceItem(_firstRsrc).getRegisterBus());
	_tmpMask  = _siteAdjMask;
	_tmpMask &= getCurrIterMask();
	if (rMgr.getSegmentGroup(rBus.getUid()).getMask().isInclusive(_tmpMask))
		return &rBus;
	return 0;
}

//-----------------------------------------------------------------------------
const Core::ResourceItem &ResourceIter::getFirstResourceItem() const
{
	if (_firstRsrc >= 0)
		return ResourceManager::Reference().getResourceItem(_firstRsrc);

	COSMOS_THROW(Cosmos::RuntimeError, 
				 "TesterBus::ResourceIter::getFirstResourceItem iterator not valid",
				 "request occurred on empty iterator");
}

const Core::InstrumentTypeInfo &ResourceIter::getInstrTypeInfo() const
{ 
	const Core::InstrumentTypeInfo *tInfo(currInstrTypeInfo());
	if (tInfo) return *tInfo;

	COSMOS_THROW(Cosmos::RuntimeError,
				 "TesterBus::ResourceIter::getInstrTypeInfo not valid",
				 (atEnd()?"request occurred on empty iterator":
				  "mix instrumentType currently selected"));
}

const Core::InstrumentInfo &ResourceIter::getInstrInfo() const
{ 
	const Core::InstrumentInfo *iInfo(currInstrInfo());
	if (iInfo) return *iInfo;

	COSMOS_THROW(Cosmos::RuntimeError,
				 "TesterBus::ResourceIter::getInstrInfo not valid",
				 (atEnd()?"request occurred on empty iterator":
				  "multiple instrumentItems currently selected"));
}

Core::Instrument &ResourceIter::getInstrument() const
{ 
	Core::InstrumentBase *instr(currInstrumentBase());
	if (instr) return instr->getInstrument();

	COSMOS_THROW(Cosmos::RuntimeError,
				 "TesterBus::ResourceIter::getInstrument not valid",
				 (atEnd()?"request occurred on empty iterator":
				  "multiple instruments currently selected"));
}

Core::RegisterBus &ResourceIter::getRegisterBus() const
{ 
	RegisterBus *rBus(currRegisterBus());
	if (rBus) return *rBus;

	COSMOS_THROW(Cosmos::RuntimeError,
				 "TesterBus::ResourceIter::getRegisterBus not valid",
				 (atEnd()?"request occurred on empty iterator":
				  "multiple segments currently selected"));
}

//--------------------------------------------------------------------------
int ResourceIter::getSiteId() const
{ 
	if (_currIndex < 0) return -1;
	ResourceManager &rMgr = ResourceManager::Reference();
	int siteId = rMgr.getResourceItem(_firstRsrc).getSiteId();
	_tmpMask  = _siteAdjMask;
	_tmpMask &= getCurrIterMask();
	return ((rMgr.getSiteGroup(siteId).getMask().isInclusive(_tmpMask)) ? siteId : -1);
}

//-----------------------------------------------------------------------------
int ResourceIter::getSlotId() const
{ 
	const InstrumentInfo *iInfo(currInstrInfo());
	if (iInfo) return iInfo->getSlotId();
	return -1;
}

//-----------------------------------------------------------------------------
int ResourceIter::getInstrItemId() const
{ 
	const InstrumentInfo *iInfo(currInstrInfo());
	if (iInfo) return iInfo->getInstrItemId();
	return -1;
}

//-----------------------------------------------------------------------------
int ResourceIter::getInstrTypeId() const
{ 
	const InstrumentTypeInfo *tInfo(currInstrTypeInfo());
	if (tInfo) return tInfo->getTypeId();
	return -1;
}

//-----------------------------------------------------------------------------
Core::Resource::ArrayIndexIter ResourceIter::getArrayIndexIter() const
{
	return _parRsrc->_getIndexIter(_currIndex);
}

//-----------------------------------------------------------------------------
Cosmos::BitMask const &ResourceIter::getCurrIterMask() const
{
	return getRsrcId().getMask();
}

int ResourceIter::getIterId() const 
{
	return getCurrIterMask().first();
}

//-----------------------------------------------------------------------------
ResourceIter &ResourceIter::operator=(const ResourceIter &rhs)
{ 
	if (this != &rhs) {
		_siteAdjMask = rhs._siteAdjMask; 
		_firstRsrc   = rhs._firstRsrc;
		_currIndex   = rhs._currIndex;
		_parRsrc     = rhs._parRsrc;
	}
	return *this;	
}

//--------------------------------------------------------------------------
int ResourceIter::operator-(const ResourceIter &rhs) const
{ 
	// Can only do delta if same Exact iterator type and Parent objects.
	if ((typeid(*this) != typeid(rhs)) || (rhs._parRsrc != _parRsrc) || 
		(_currIndex < 0) || (rhs._currIndex < 0)) return 0;
	return _currIndex - rhs._currIndex;
}

//-----------------------------------------------------------------------------
bool ResourceIter::operator==(const ResourceIter &rhs) const
{
	return ((typeid(*this) == typeid(rhs)) &&
			(_parRsrc   == rhs._parRsrc)    && 
			(_currIndex == rhs._currIndex)); 
}

//-----------------------------------------------------------------------------
bool ResourceIter::operator!=(const ResourceIter &rhs) const
{ 
	return ((typeid(*this) == typeid(rhs)) &&
			(_parRsrc   == rhs._parRsrc)    && 
			(_currIndex != rhs._currIndex)); 
}

//-----------------------------------------------------------------------------
bool ResourceIter::operator<(const ResourceIter &rhs) const
{
	return ((typeid(*this) == typeid(rhs)) &&
			(_parRsrc   == rhs._parRsrc)    && 
			(_currIndex >= 0)              &&
			(_currIndex  < rhs._currIndex)); 
}

//-----------------------------------------------------------------------------
bool ResourceIter::operator>(const ResourceIter &rhs) const
{
	return ((typeid(*this) == typeid(rhs)) &&
			(_parRsrc   == rhs._parRsrc)    && 
			(rhs._currIndex >= 0)          &&
			(_currIndex  > rhs._currIndex)); 
}

//-----------------------------------------------------------------------------
bool ResourceIter::operator<=(const ResourceIter &rhs) const
{
	return ((typeid(*this) == typeid(rhs)) &&
			(_parRsrc   == rhs._parRsrc)    && 
			(_currIndex >= 0)              &&
			(_currIndex <= rhs._currIndex)); 
}

//-----------------------------------------------------------------------------
bool ResourceIter::operator>=(const ResourceIter &rhs) const
{
	return ((typeid(*this) == typeid(rhs)) &&
			(_parRsrc   == rhs._parRsrc)    && 
			(rhs._currIndex >= 0)          &&
			(_currIndex >= rhs._currIndex)); 
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void ResourceIter::_andMask(Cosmos::BitMask const &mask)
{ 
	_myRsrc._rsrcMask &= mask; 
}

//-----------------------------------------------------------------------------
void ResourceIter::_setIndex(int index)
{ 
	_myRsrc.setIndexInfo(*_parRsrc);
	_myRsrc._baseIndex = index; // Set index to current position.
	_myRsrc._atMap     = _parRsrc->_atMap;
}

//-----------------------------------------------------------------------------
int ResourceIter::_getIndex() const
{ 
	return _parRsrc->_baseIndex;
}

//-----------------------------------------------------------------------------
