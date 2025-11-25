/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SlotRsrcIter.h" // Assure can build standalone.
#include "testerbus/instrument/InstrumentBase.h"

using namespace LTXC;
using Core::SlotRsrcIter;
//-----------------------------------------------------------------------------
SlotRsrcIter::SlotRsrcIter(const Core::Resource &pRsrc):
	ResourceIter(pRsrc,"SlotItr"), 
	_iTbl(ResourceManager::Reference().getSlotGroups())
{ 
	_setBegin(); 
}

//--------------------------------------------------------------------------
SlotRsrcIter::SlotRsrcIter(const SlotRsrcIter &rhs):
	ResourceIter(rhs,"SlotItr"), 
	_iTbl(rhs._iTbl), 
	_current(rhs._current) 
{
}

//--------------------------------------------------------------------------
SlotRsrcIter::~SlotRsrcIter() 
{ 
}

//-----------------------------------------------------------------------------
const Core::Resource &SlotRsrcIter::_getResource()
{
	if (_currIndex >= 0) {
		_myRsrc  = *_parRsrc;
		_myRsrc &= *_current->second.second;
	}
	else						// Return NullRsrc group.
		_myRsrc = ResourceManager::Reference().getNullResourceItem();

	_setIndex(_currIndex);
	return _myRsrc;
}

//-----------------------------------------------------------------------------
SlotRsrcIter &SlotRsrcIter::operator=(const SlotRsrcIter &rhs)
{
	if (this != &rhs) {
		ResourceIter::operator=(rhs);
		_current = rhs._current;
	}
	return *this;
}

//-----------------------------------------------------------------------------
unsigned int SlotRsrcIter::numItems() const
{
	unsigned int num = 0;
	for (ResourceManager::SlotGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask())) ++num;

	return num;
}

//-----------------------------------------------------------------------------
const Core::InstrumentTypeInfo *SlotRsrcIter::currInstrTypeInfo() const
{
	if (_currIndex < 0) return 0;
	return &_current->second.first->getInstrTypeInfo();
}

//-----------------------------------------------------------------------------
const Core::InstrumentInfo *SlotRsrcIter::currInstrInfo() const
{
	if (_currIndex < 0) return 0;
	return &_current->second.first->getInstrInfo();
}

//-----------------------------------------------------------------------------
Core::InstrumentBase *SlotRsrcIter::currInstrumentBase() const
{
	if (_currIndex < 0) return 0;
	return _current->second.first;
}

//-----------------------------------------------------------------------------
int SlotRsrcIter::getInstrTypeId() const
{
	if (_currIndex < 0) return -1;
	return _current->second.first->getInstrTypeId();
}

int SlotRsrcIter::getInstrItemId() const
{ 
	if (_currIndex < 0) return -1;
	return _current->second.first->getInstrItemId();
}

int SlotRsrcIter::getSlotId() const
{ 
	if (_currIndex < 0) return -1;
	return _current->second.first->getSlotId();
}

//-----------------------------------------------------------------------------
void SlotRsrcIter::_setBegin()
{ 
	_current   = _iTbl.begin();
	_firstRsrc = -1; 
	const ResourceManager::SlotGroups::const_iterator eitr(_iTbl.end());
	if (_siteAdjMask.isSingle()) {
		int last(_siteAdjMask.last());
		for(; _current != eitr; ++_current)
			if (_current->second.second->getMask()[last]) {
				_firstRsrc = last;
				_currIndex = _getIndex();
				return;
			}	
	}
	else 
		for(; _current != eitr; ++_current) {
			_firstRsrc = _siteAdjMask.firstIntersect(_current->second.second->getMask());
			if (_firstRsrc >= 0) {
				_currIndex = _getIndex() + _siteAdjMask.deltaBits(_siteAdjMask.first(), _firstRsrc);
				return;
			}
		}
	_currIndex = -1;
}

//-----------------------------------------------------------------------------
void SlotRsrcIter::_setEnd() 
{ 
	_current   = _iTbl.end(); 
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//-----------------------------------------------------------------------------
void SlotRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		int priorRsrc = _firstRsrc;
		if (priorRsrc < 0) priorRsrc = _siteAdjMask.first();
		else if (_siteAdjMask.isSingle()) {
			_setEnd();
			return;
		}
		const ResourceManager::SlotGroups::const_iterator eitr(_iTbl.end());
		while (++_current != eitr) {
			_firstRsrc = _siteAdjMask.firstIntersect(_current->second.second->getMask());
			if (_firstRsrc >= 0) {
				_currIndex += _siteAdjMask.deltaBits(priorRsrc,_firstRsrc);
				if (--delta <= 0) return;
				priorRsrc = _firstRsrc;
			}
		}
		_currIndex = -1;
	}
}

//--------------------------------------------------------------------------
Core::ResourceId const &SlotRsrcIter::getRsrcId() const
{ 
	if (_currIndex >= 0) return *_current->second.second;
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------
void SlotRsrcIter::getIterRsrcIds(SlotRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	for (ResourceManager::SlotGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask()))
			tbl.push_back(itr->second.second);
}

//-----------------------------------------------------------------------------
SlotRsrcIter &SlotRsrcIter::find(int itemId)
{
	_setBegin();
	while ((itemId != getSlotId()) && (!atEnd()))
		_next(1);	

	return *this;
}

//-----------------------------------------------------------------------------
