/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SegmentRsrcIter.h" // Assure can build standalone.

using namespace LTXC;
using Core::SegmentRsrcIter;
//-----------------------------------------------------------------------------
SegmentRsrcIter::SegmentRsrcIter(const Core::Resource &pRsrc):
	ResourceIter(pRsrc,"SegItr"), _iTbl(ResourceManager::Reference().getSegmentGroups())
{ 
	_setBegin(); 
}

//-----------------------------------------------------------------------------
SegmentRsrcIter::SegmentRsrcIter(const SegmentRsrcIter &rhs):
	ResourceIter(rhs,"SegItr"), _iTbl(rhs._iTbl), _current(rhs._current) 
{
}

//-----------------------------------------------------------------------------
SegmentRsrcIter::~SegmentRsrcIter() 
{
}

//-----------------------------------------------------------------------------
const Core::Resource &SegmentRsrcIter::_getResource()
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
SegmentRsrcIter &SegmentRsrcIter::operator=(const SegmentRsrcIter &rhs)
{
	if (this != &rhs) {
		ResourceIter::operator=(rhs);
		_current = rhs._current;
	}
	return *this;
}

//-----------------------------------------------------------------------------
unsigned int SegmentRsrcIter::numItems() const
{
	unsigned int num = 0;
	for (ResourceManager::SegmentGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask())) ++num;

	return num;
}

//-----------------------------------------------------------------------------
Core::RegisterBus *SegmentRsrcIter::currRegisterBus() const
{
	if (_currIndex < 0) return 0;
	return _current->second.first;
}

//-----------------------------------------------------------------------------
void SegmentRsrcIter::_setBegin()
{ 
	_current   = _iTbl.begin();
	_firstRsrc = -1; 
	const ResourceManager::SegmentGroups::const_iterator eitr(_iTbl.end());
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
void SegmentRsrcIter::_setEnd() 
{ 
	_current   = _iTbl.end(); 
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//-----------------------------------------------------------------------------
void SegmentRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		int priorRsrc = _firstRsrc;
		if (priorRsrc < 0) priorRsrc = _siteAdjMask.first();
		else if (_siteAdjMask.isSingle()) {
			_setEnd();
			return;
		}
		const ResourceManager::SegmentGroups::const_iterator eitr(_iTbl.end());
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
const Core::ResourceId &SegmentRsrcIter::getRsrcId() const
{ 
	if (_currIndex >= 0) return *_current->second.second;
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------
void SegmentRsrcIter::getIterRsrcIds(SegmentRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	for (ResourceManager::SegmentGroups::const_iterator itr(_iTbl.begin()),
			 eitr(_iTbl.end()); itr != eitr; ++itr)
		if (_siteAdjMask.hasIntersect(itr->second.second->getMask()))
			tbl.push_back(itr->second.second);
}

//-----------------------------------------------------------------------------
SegmentRsrcIter &SegmentRsrcIter::find(int segId)
{
	if (segId < 0) _setEnd();
	else {
		_setBegin();
		while (!atEnd() && (segId != _current->first))
			_next(1);	
	}
	return *this;
}

//--------------------------------------------------------------------------
