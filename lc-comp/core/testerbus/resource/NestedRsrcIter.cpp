/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "NestedRsrcIter.h" // Assure can build standalone
#include "core/testerbus/resource/ResourceManager.h"
#include "cosmlib/exception/Exceptions.h"

using namespace LTXC;
using Core::NestedRsrcIter;

//-----------------------------------------------------------------------------
NestedRsrcIter::NestedRsrcIter(const Core::Resource &pRsrc, 
							   const NestedRsrcIter::RsrcIdNest &nest):
	ResourceIter(pRsrc, "NestedItr"), 
	_idNest(nest), _iterNest(nest.size())
{ 
	_setBegin(); 
}

NestedRsrcIter::NestedRsrcIter(const NestedRsrcIter &rhs):
	ResourceIter(rhs, "NestedItr"),
	_idNest(rhs._idNest), 
	_iterNest(rhs._iterNest), 
	_remainItems(rhs._remainItems)
{
}

NestedRsrcIter::~NestedRsrcIter()
{ 
}

//--------------------------------------------------------------------------
bool NestedRsrcIter::RsrcIdComp::operator()(const Core::ResourceId *lhs, const Core::ResourceId *rhs) const
{								// LT boolean operator.
	if (lhs == rhs) return false; // equal is NOT LT
	if (lhs == 0) return true;    // lhs is null, must be LT
	if (rhs == 0) return false;   // rhs is null, is NOT LT
	return lhs->getMask() < rhs->getMask(); // Valid pointers, return mask check result.
}

//--------------------------------------------------------------------------
NestedRsrcIter &NestedRsrcIter::operator=(const NestedRsrcIter &rhs)
{ 
	if (&_idNest != &rhs._idNest)
		COSMOS_THROW(Cosmos::RuntimeError, 
					 "NestedRsrcIter:: mismatch in RsrcIdNest's", "");

	*((ResourceIter *) this) = rhs;
	_iterNest    = rhs._iterNest;
	_remainItems = rhs._remainItems;
	return *this;
}

//--------------------------------------------------------------------------
bool NestedRsrcIter::atEnd() const
{
	return _firstRsrc < 0;
}

//-----------------------------------------------------------------------------
NestedRsrcIter &NestedRsrcIter::find(int iterId)
{
	for (_setBegin(); !atEnd(); _next(1)) {
		if (_firstRsrc == iterId) break;
		for(int i(0); i<_iterNest.size(); ++i)
			if ((*_iterNest[i])->getMask().first() == iterId)
				break; // We have detected a match.
	}
	return *this;
}

//--------------------------------------------------------------------------
const Core::Resource &NestedRsrcIter::_getResource()
{
	if (_currIndex >= 0) {
		_myRsrc  = *_parRsrc;
		for(int i(0); i<_iterNest.size(); ++i)
			_myRsrc &= *(*_iterNest[i]);
	}
	else						// Return NullRsrc group.
		_myRsrc = ResourceManager::Reference().getNullResourceItem();

	_setIndex(_currIndex);
	return _myRsrc;
}

//--------------------------------------------------------------------------
bool NestedRsrcIter::_nestDetect(int idx) const
{
	if (_tmpMask.empty()) return false;
	if (idx >= _idNest.size()) return true;
	Cosmos::BitMask nMsk(_tmpMask);
	for(RsrcIdSet::const_iterator itr(_idNest[idx].begin()), 
			etr(_idNest[idx].end()); itr != etr; ++itr) {
		if (_tmpMask.empty()) _tmpMask = nMsk;
		_tmpMask &= (*itr)->getMask();
		if (_nestDetect(idx+1))
			return true;
	}
	return false;
}

unsigned int NestedRsrcIter::numItems() const {
	int num(0);
	Cosmos::BitMask wrkMask(_siteAdjMask);
	while(wrkMask.any()) {
		_tmpMask = wrkMask;
		if (_nestDetect(0)) {
			++num;
			wrkMask -= _tmpMask; // WrkMask represents un-processed items.
		}
		else break; // Nothing left to match on.
	}
	return num;
}

//--------------------------------------------------------------------------
void NestedRsrcIter::_setBegin()
{ 
	for(int i(0); i<_iterNest.size(); ++i)
		_iterNest[i] = _idNest[i].begin();

	_remainItems = _siteAdjMask; // All items are enabled for iteration.
	_firstRsrc   = -1; 
	_next(1);
}

void NestedRsrcIter::_setEnd() 
{ 
	_remainItems = 0;
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//--------------------------------------------------------------------------
bool NestedRsrcIter::_nestIterate(int idx)
{
	if (_tmpMask.empty()) return false;
	if (idx >= _idNest.size()) return true;
	Cosmos::BitMask nMsk(_tmpMask);
	RsrcIdSet::const_iterator &itr(_iterNest[idx]);
	const RsrcIdSet::const_iterator btr(_idNest[idx].begin());
	const RsrcIdSet::const_iterator etr(_idNest[idx].end());
	const RsrcIdSet::const_iterator str(itr);
	for( ; itr != etr; ++itr) { // Scan current to end.
		if (itr != str) _tmpMask = nMsk;
		_tmpMask &= (*itr)->getMask();
		if (_nestIterate(idx+1)) return true;
	}
	for(itr = btr; itr != str; ++itr) { // Scan begin to start.
		_tmpMask = nMsk;
		_tmpMask &= (*itr)->getMask();
		if (_nestIterate(idx+1)) return true;
	}
	return false;
}

void NestedRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		int priorRsrc = _firstRsrc;
		if (priorRsrc < 0) {
			_currIndex = _getIndex(); 
			priorRsrc  = _siteAdjMask.first();
		}

		while (_remainItems.any()) {
			_tmpMask = _remainItems;
			if (_nestIterate(0)) {
				_firstRsrc    = _tmpMask.first();
				_remainItems -= _tmpMask; // Update remaining items.
				_currIndex   += _siteAdjMask.deltaBits(priorRsrc,_firstRsrc);
				if (--delta <= 0) return;
				priorRsrc = _firstRsrc;
			}
			else break; // Nothing remaining matches.
		}
		_setEnd();
	}
}

//--------------------------------------------------------------------------
void NestedRsrcIter::getIterRsrcIds(NestedRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	for(int i(0); i < _idNest.size(); ++i)
		for(RsrcIdSet::const_iterator itr(_idNest[i].begin()),
				eitr(_idNest[i].end()); itr != eitr; ++itr)
			if (_siteAdjMask.hasIntersect((*itr)->getMask()))
				tbl.push_back(*itr);
}

//--------------------------------------------------------------------------

