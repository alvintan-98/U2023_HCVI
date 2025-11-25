/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrItemRsrcIter.h" // Assure can build standalone.
#include "testerbus/instrument/InstrumentBase.h"

using namespace LTXC;
using Core::InstrItemRsrcIter;
//-----------------------------------------------------------------------------
InstrItemRsrcIter::InstrItemRsrcIter(const Core::Resource &pRsrc):
	ResourceIter(pRsrc,"InstrItemItr"), 
	_iTbl(ResourceManager::Reference().getInstrItemGroups())
{ 
	_setBegin(); 
}

//--------------------------------------------------------------------------
InstrItemRsrcIter::InstrItemRsrcIter(const InstrItemRsrcIter &rhs):
	ResourceIter(rhs,"InstrItemItr"), 
	_iTbl(rhs._iTbl), 
	_current(rhs._current) 
{
}

//--------------------------------------------------------------------------
InstrItemRsrcIter::~InstrItemRsrcIter() 
{ 
}

//-----------------------------------------------------------------------------
const Core::Resource &InstrItemRsrcIter::_getResource()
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
InstrItemRsrcIter &InstrItemRsrcIter::operator=(const InstrItemRsrcIter &rhs)
{
	if (this != &rhs) {
		ResourceIter::operator=(rhs);
		_current = rhs._current;
	}
	return *this;
}

//-----------------------------------------------------------------------------
unsigned int InstrItemRsrcIter::numItems() const
{
	unsigned int num = 0;
	for (ResourceManager::InstrItemGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask())) ++num;

	return num;
}

//-----------------------------------------------------------------------------
const Core::InstrumentTypeInfo *InstrItemRsrcIter::currInstrTypeInfo() const
{
	if (_currIndex < 0) return 0;
	return &_current->second.first->getInstrTypeInfo();
}

//-----------------------------------------------------------------------------
const Core::InstrumentInfo *InstrItemRsrcIter::currInstrInfo() const
{
	if (_currIndex < 0) return 0;
	return &_current->second.first->getInstrInfo();
}

//-----------------------------------------------------------------------------
Core::InstrumentBase *InstrItemRsrcIter::currInstrumentBase() const
{
	if (_currIndex < 0) return 0;
	return _current->second.first;
}

//-----------------------------------------------------------------------------
int InstrItemRsrcIter::getInstrTypeId() const
{
	if (_currIndex < 0) return -1;
	return _current->second.first->getInstrTypeId();
}


//--------------------------------------------------------------------------
int InstrItemRsrcIter::getInstrItemId() const
{ 
	if (_currIndex < 0) return -1;
	return _current->second.first->getInstrItemId();
}

int InstrItemRsrcIter::getSlotId() const
{ 
	if (_currIndex < 0) return -1;
	return _current->second.first->getSlotId();
}

//-----------------------------------------------------------------------------
void InstrItemRsrcIter::_setBegin()
{ 
	_current   = _iTbl.begin();
	_firstRsrc = -1; 
	const ResourceManager::InstrItemGroups::const_iterator eitr(_iTbl.end());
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
void InstrItemRsrcIter::_setEnd() 
{ 
	_current   = _iTbl.end(); 
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//-----------------------------------------------------------------------------
void InstrItemRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		int priorRsrc = _firstRsrc;
		if (priorRsrc < 0) priorRsrc = _siteAdjMask.first();
		else if (_siteAdjMask.isSingle()) {
			_setEnd();
			return;
		}
		const ResourceManager::InstrItemGroups::const_iterator eitr(_iTbl.end());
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
Core::ResourceId const &InstrItemRsrcIter::getRsrcId() const
{ 
	if (_currIndex >= 0) return *_current->second.second;
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------
void InstrItemRsrcIter::getIterRsrcIds(InstrItemRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	for (ResourceManager::InstrItemGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask())) 
			tbl.push_back(itr->second.second);
}

//-----------------------------------------------------------------------------
InstrItemRsrcIter &InstrItemRsrcIter::find(int itemId)
{
	_setBegin();
	while ((itemId != getInstrItemId()) && (!atEnd()))
		_next(1);	

	return *this;
}

//-----------------------------------------------------------------------------
