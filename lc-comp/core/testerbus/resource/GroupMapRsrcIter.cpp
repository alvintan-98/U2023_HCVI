/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "GroupMapRsrcIter.h" // Assure can build standalone
#include "cosmlib/exception/Exceptions.h"

using namespace LTXC;
using Core::GroupMapRsrcIter;
//-----------------------------------------------------------------------------
GroupMapRsrcIter::GroupMapRsrcIter(const Core::Resource &pRsrc, 
								   const Core::ResourceManager::RsrcGroupMap &iTbl):
	ResourceIter(pRsrc, "GroupItr"), 
	_iTbl(iTbl)
{ 
	_setBegin(); 
}

//--------------------------------------------------------------------------
GroupMapRsrcIter::GroupMapRsrcIter(const GroupMapRsrcIter &rhs):
	ResourceIter(rhs, "GroupItr"),
	_iTbl(rhs._iTbl), 
	_current(rhs._current) 
{
}

//--------------------------------------------------------------------------
GroupMapRsrcIter::~GroupMapRsrcIter() 
{ 
}

//--------------------------------------------------------------------------
const Core::Resource &GroupMapRsrcIter::_getResource()
{
	if (_currIndex >= 0) {
		_myRsrc  = *_parRsrc;
		_myRsrc &= *_current->second;
	}
	else						// Return NullRsrc group.
		_myRsrc = ResourceManager::Reference().getNullResourceItem();

	_setIndex(_currIndex);
	return _myRsrc;
}

//--------------------------------------------------------------------------
GroupMapRsrcIter &GroupMapRsrcIter::operator=(const GroupMapRsrcIter &rhs)
{ 
	if (&_iTbl != &rhs._iTbl)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "GroupMapRsrcIter:: mismatch in groupTables", "");

	*((ResourceIter *) this) = rhs;
	_current = rhs._current;
	return *this;
}

//--------------------------------------------------------------------------
unsigned int GroupMapRsrcIter::numItems() const
{
	unsigned int num = 0;
	for(ResourceManager::RsrcGroupMap::const_iterator itr(_iTbl.begin()),
			eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second->getMask())) ++num;

	return num;
}

//-----------------------------------------------------------------------------
GroupMapRsrcIter &GroupMapRsrcIter::find(int iterId)
{
	_setBegin();
	while ((iterId != getIterId()) && (!atEnd()))
		_next(1);

	return *this;
}

//--------------------------------------------------------------------------
void GroupMapRsrcIter::_setBegin()
{ 
	_current   = _iTbl.begin();
	_firstRsrc = -1; 
	const ResourceManager::RsrcGroupMap::const_iterator eitr(_iTbl.end());
	if (_siteAdjMask.isSingle()) {
		int last(_siteAdjMask.last());
		for(; _current != eitr; ++_current)
			if (_current->second->getMask()[last]) {
				_firstRsrc = last;
				_currIndex = _getIndex();
				return;
			}
	}
	else 
		for(; _current != eitr; ++_current) {
			_firstRsrc = _siteAdjMask.firstIntersect(_current->second->getMask());
			if (_firstRsrc >= 0) {
				_currIndex = _getIndex() + _siteAdjMask.deltaBits(_siteAdjMask.first(), _firstRsrc);
				return;
			}
		}
	_currIndex = -1;
}

//--------------------------------------------------------------------------
void GroupMapRsrcIter::_setEnd() 
{ 
	_current   = _iTbl.end(); 
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//--------------------------------------------------------------------------
void GroupMapRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		int priorRsrc = _firstRsrc;
		if (priorRsrc < 0) priorRsrc = _siteAdjMask.first();
		else if (_siteAdjMask.isSingle()) {
			_setEnd();
			return;
		}
		const ResourceManager::RsrcGroupMap::const_iterator eitr(_iTbl.end());
		while (++_current != eitr) {
			_firstRsrc = _siteAdjMask.firstIntersect(_current->second->getMask());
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
Core::ResourceId const &GroupMapRsrcIter::getRsrcId() const
{ 
	if (_currIndex >= 0) return *_current->second;
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------
void GroupMapRsrcIter::getIterRsrcIds(GroupMapRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	for(ResourceManager::RsrcGroupMap::const_iterator itr(_iTbl.begin()),
			eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second->getMask())) 
			tbl.push_back(itr->second);
}

//--------------------------------------------------------------------------
