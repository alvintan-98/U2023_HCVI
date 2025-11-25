/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "InstrTypeRsrcIter.h" // Assure can build standalone.

using namespace LTXC;
using Core::InstrTypeRsrcIter;
//-----------------------------------------------------------------------------
InstrTypeRsrcIter::InstrTypeRsrcIter(const Core::Resource &pRsrc):
	ResourceIter(pRsrc,"InstrItr"), 
	_iTbl(ResourceManager::Reference().getInstrTypeGroups())
{ 
	_setBegin(); 
}

//-----------------------------------------------------------------------------
InstrTypeRsrcIter::InstrTypeRsrcIter(const InstrTypeRsrcIter &rhs):
	ResourceIter(rhs,"InstrItr"), 
	_iTbl(rhs._iTbl), 
	_current(rhs._current) 
{
}

//-----------------------------------------------------------------------------
InstrTypeRsrcIter::~InstrTypeRsrcIter() 
{
}

//-----------------------------------------------------------------------------
const Core::Resource &InstrTypeRsrcIter::_getResource()
{
	if (_currIndex >= 0) {
		_myRsrc = *_parRsrc;
		_andMask(_current->second.second->getMask());
	}
	else						// Return NullRsrc group.
		_myRsrc = ResourceManager::Reference().getNullResourceItem();

	_setIndex(_currIndex);
	return _myRsrc;
}

//-----------------------------------------------------------------------------
const Core::Resource &InstrTypeRsrcIter::updateToFirstResource()
{
	_myRsrc = ResourceManager::Reference().getResourceItem(_firstRsrc);
	_setIndex(_currIndex);
	return _myRsrc;
}

//-----------------------------------------------------------------------------
InstrTypeRsrcIter &InstrTypeRsrcIter::operator=(const InstrTypeRsrcIter &rhs)
{
	if (this != &rhs) {
		ResourceIter::operator=(rhs);
		_current = rhs._current;
	}
	return *this;
}

//-----------------------------------------------------------------------------
unsigned int InstrTypeRsrcIter::numItems() const
{
	unsigned int num = 0;
	for (ResourceManager::InstrTypeGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask())) ++num;

	return num;
}

//-----------------------------------------------------------------------------
const Core::InstrumentTypeInfo *InstrTypeRsrcIter::currInstrTypeInfo() const
{
	if (_currIndex < 0) return 0;
	return _current->second.first;
}

//-----------------------------------------------------------------------------
int InstrTypeRsrcIter::getInstrTypeId() const
{
	if (_currIndex < 0) return -1;
	return _current->second.first->getTypeId();
}

//-----------------------------------------------------------------------------
void InstrTypeRsrcIter::_setBegin()
{ 
	_current   = _iTbl.begin();
	_firstRsrc = -1; 
	const ResourceManager::InstrTypeGroups::const_iterator eitr(_iTbl.end());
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
void InstrTypeRsrcIter::_setEnd() 
{ 
	_current   = _iTbl.end(); 
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//-----------------------------------------------------------------------------
void InstrTypeRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		int priorRsrc = _firstRsrc;
		if (priorRsrc < 0) priorRsrc = _siteAdjMask.first();
		else if (_siteAdjMask.isSingle()) {
			_setEnd();
			return;
		}
		const ResourceManager::InstrTypeGroups::const_iterator eitr(_iTbl.end());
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
Core::ResourceId const &InstrTypeRsrcIter::getRsrcId() const
{ 
	if (_currIndex >= 0) return *_current->second.second;
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------
void InstrTypeRsrcIter::getIterRsrcIds(InstrTypeRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	for (ResourceManager::InstrTypeGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask())) 
			tbl.push_back(itr->second.second);
}

//-----------------------------------------------------------------------------
InstrTypeRsrcIter &InstrTypeRsrcIter::find(int typeId)
{
	if (typeId < 0) _setEnd();
	else {
		_setBegin();
		while ((typeId != getInstrTypeId()) && (!atEnd())) 
			_next(1);	
	}
	return *this;
}

//--------------------------------------------------------------------------
