/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "RsrcItemIter.h" // Assure can build standalone.
#include "ResourceManager.h" // Assure can build standalone.

using namespace LTXC;
using Core::RsrcItemIter;
//-----------------------------------------------------------------------------
RsrcItemIter::RsrcItemIter(const Core::Resource &pRsrc):
	ResourceIter(pRsrc, "RsrcItr")
{ 
	_setBegin(); 
}

//--------------------------------------------------------------------------
RsrcItemIter::RsrcItemIter(const RsrcItemIter &rhs):
	ResourceIter(rhs, "RsrcItr")
{
	if (rhs._current == rhs._siteAdjMask.end())
		_current = _siteAdjMask.end();
	else {
		_current  = _siteAdjMask.begin();
		_current += _currIndex;
	}
}

//--------------------------------------------------------------------------
RsrcItemIter::~RsrcItemIter() 
{ 
}

//--------------------------------------------------------------------------
const Core::InstrumentTypeInfo *RsrcItemIter::currInstrTypeInfo() const
{
	if (_current == _siteAdjMask.end()) return 0;
	return &ResourceManager::Reference().getResourceItem(*_current).getInstrTypeInfo();
}

const Core::InstrumentInfo *RsrcItemIter::currInstrInfo() const
{
	if (_current == _siteAdjMask.end()) return 0;
	return &ResourceManager::Reference().getResourceItem(*_current).getInstrInfo();
}

Core::InstrumentBase *RsrcItemIter::currInstrumentBase() const
{
	if (_current == _siteAdjMask.end()) return 0;
	return ResourceManager::Reference().getResourceItem(*_current).currInstrumentBase();
}

Core::RegisterBus *RsrcItemIter::currRegisterBus() const
{
	if (_current == _siteAdjMask.end()) return 0;
	return &ResourceManager::Reference().getResourceItem(*_current).getRegisterBus();
}

//--------------------------------------------------------------------------
int RsrcItemIter::getSiteId() const
{
	if (_current == _siteAdjMask.end()) return -1;
	return ResourceManager::Reference().getResourceItem(*_current).getSiteId();
}

int RsrcItemIter::getSlotId() const
{
	if (_current == _siteAdjMask.end()) return -1;
	return ResourceManager::Reference().getResourceItem(*_current).getSlotId();
}

int RsrcItemIter::getInstrItemId() const
{
	if (_current == _siteAdjMask.end()) return -1;
	return ResourceManager::Reference().getResourceItem(*_current).getInstrItemId();
}

//-----------------------------------------------------------------------------
int RsrcItemIter::getInstrTypeId() const
{ 
	if (_current == _siteAdjMask.end()) return 0;
	return ResourceManager::Reference().getResourceItem(*_current).getInstrTypeInfo().getTypeId();
}

//--------------------------------------------------------------------------
const Core::Resource &RsrcItemIter::_getResource()
{
	const ResourceItem &rItem = getResourceItem();
	_myRsrc = rItem;
	_setIndex(_currIndex);
	return _myRsrc;
}

//--------------------------------------------------------------------------
RsrcItemIter &RsrcItemIter::operator=(const RsrcItemIter &rhs)
{ 
	if (this != &rhs) {
		ResourceIter::operator=(rhs);
		if (rhs._current == rhs._siteAdjMask.end())
			_current = _siteAdjMask.end();
		else {
			_current  = _siteAdjMask.begin();
			_current += _currIndex;
		}
	}
	return *this;
}

//--------------------------------------------------------------------------
unsigned int RsrcItemIter::numItems() const
{
	return _siteAdjMask.numBits();
}

//--------------------------------------------------------------------------
void RsrcItemIter::_setBegin()
{ 
	_current   = _siteAdjMask.begin();
	_currIndex = (_current != _siteAdjMask.end()) ? _getIndex() : -1;
	_firstRsrc = *_current;
}

//--------------------------------------------------------------------------
void RsrcItemIter::_setEnd() 
{ 
	_current   = _siteAdjMask.end();
	_currIndex = -1; 
	_firstRsrc = -1;
}

//--------------------------------------------------------------------------
void RsrcItemIter::_next(int delta) 
{ 
	_current  += delta;
	_firstRsrc = *_current;
	if (_current != _siteAdjMask.end()) _currIndex += delta;
	else                                _currIndex = -1;
}

//--------------------------------------------------------------------------
Core::ResourceId const &RsrcItemIter::getRsrcId() const
{ 
	return getResourceItem();
}

//--------------------------------------------------------------------------
void RsrcItemIter::getIterRsrcIds(RsrcItemIter::RsrcIdTbl &tbl) const
{
	ResourceManager &rmgr(ResourceManager::Reference());
	tbl.clear();
	for(Cosmos::BitMask::iterator itr(_siteAdjMask.begin()); !itr.atEnd(); ++itr)
		tbl.push_back(&rmgr.getResourceItem(*itr));
}

//--------------------------------------------------------------------------
RsrcItemIter &RsrcItemIter::find(int rsrcId) 
{
	_setBegin();
	while (!atEnd() && (rsrcId != _firstRsrc)) 
		_next(1);	
	return *this;
}

//--------------------------------------------------------------------------
