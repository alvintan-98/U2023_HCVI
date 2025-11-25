/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SiteRsrcIter.h" // Assure can build standalone.
#include "testerbus/manager/TesterBusIf.h"

using namespace LTXC;
using Core::SiteRsrcIter;
//-----------------------------------------------------------------------------
SiteRsrcIter::SiteRsrcIter(const Core::Resource &pRsrc):
	ResourceIter(pRsrc, "SiteItr"), 
	_multiSiteOn(Core::TesterBusIf().isThreadEnabled()),
	_initialSites(Core::TesterBusIf().getSites()),
	_iTbl(ResourceManager::Reference().getSiteGroups())
{ 
	_setBegin();
}

//--------------------------------------------------------------------------
SiteRsrcIter::SiteRsrcIter(const SiteRsrcIter &rhs):
	ResourceIter(rhs, "SiteItr"), 
	_multiSiteOn(rhs._multiSiteOn),
	_initialSites(rhs._initialSites),
	_iTbl(rhs._iTbl),
	_current(rhs._current) 
{
}

//--------------------------------------------------------------------------
SiteRsrcIter::~SiteRsrcIter() 
{ 
	if (_multiSiteOn)
		ResourceManager::Reference().setCurrThreadSiteMask(_initialSites); 
}

//--------------------------------------------------------------------------
SiteRsrcIter &SiteRsrcIter::operator=(const SiteRsrcIter &rhs)
{
	if (this != &rhs) {
		ResourceIter::operator=(rhs);
		_multiSiteOn  = rhs._multiSiteOn;
		_initialSites = rhs._initialSites;
		_current      = rhs._current;
	}
	return *this;
}

//--------------------------------------------------------------------------
int SiteRsrcIter::getSiteId() const
{ 
	if (_multiSiteOn) return (!atEnd() ? _current->first : -1);
	if (_iTbl.size() == 1) return _iTbl.begin()->first;
	if (_iTbl.size() <= 0) return 0;
	return -1;
}

//--------------------------------------------------------------------------
SiteRsrcIter &SiteRsrcIter::find (int siteId)
{
	_setBegin();
	while (!atEnd() && (siteId != _current->first)) _next(1);	
	return *this;
}

//--------------------------------------------------------------------------
unsigned int SiteRsrcIter::numItems() const
{
	unsigned int num = 0;
	if (_multiSiteOn) {
		for (ResourceManager::SiteGroups::const_iterator itr(_iTbl.begin()),
				 eitr(_iTbl.end()); itr != eitr; ++itr)
			if (_siteAdjMask.hasIntersect(itr->second->getMask())) ++num;
	}
	else if (_parRsrc->any()) num = 1;

	return num;
}

//--------------------------------------------------------------------------
void SiteRsrcIter::_setBegin()
{ 
	if (_multiSiteOn) {
		_current   = _iTbl.begin();
		_firstRsrc = -1; 
		const ResourceManager::SiteGroups::const_iterator eitr(_iTbl.end());
		if (_siteAdjMask.isSingle()) {
			int last(_siteAdjMask.last());
			for(; _current != eitr; ++_current) {
				if (_current->second->getMask()[last]) {
					_firstRsrc = last;
					_currIndex = _getIndex();
					return;
				}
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
	else if (_parRsrc->empty()) _setEnd();
	else {						// Non-multi site, site iteration is disabled.
		_current   = _iTbl.begin();	// Only 1 iteration is allowed the begin point.
		_firstRsrc = _siteAdjMask.first();
		_currIndex = _getIndex();
	}
}

//--------------------------------------------------------------------------
void SiteRsrcIter::_setEnd() 
{ 
	_current   = _iTbl.end(); 
	_currIndex = -1; 
	_firstRsrc = -1; 
}

//--------------------------------------------------------------------------
void SiteRsrcIter::_next(int delta) 
{ 
	if (delta > 0) {
		if (_multiSiteOn) {
			int priorRsrc = _firstRsrc;
			if (priorRsrc < 0) priorRsrc = _siteAdjMask.first();
			else if (_siteAdjMask.isSingle()) {
				_setEnd();
				return;
			}
			const ResourceManager::SiteGroups::const_iterator eitr(_iTbl.end());
			while (++_current != eitr) {
				_firstRsrc = _siteAdjMask.firstIntersect(_current->second->getMask());
				if (_firstRsrc >= 0) {
					_currIndex += _siteAdjMask.deltaBits(priorRsrc,_firstRsrc);
					if (--delta <= 0) return;
					priorRsrc = _firstRsrc;
				}
			}
		}
		else { // Only provide 1 iteration, if any, when multiSite is off.
			_current   = _iTbl.end(); 
			_firstRsrc = -1; 
		}
		_currIndex = -1;
	}
}

//--------------------------------------------------------------------------
Core::ResourceId const &SiteRsrcIter::getRsrcId() const
{ 
	if (_currIndex >= 0) return *_current->second;
	return ResourceManager::Reference().getNullResourceItem();
}

//--------------------------------------------------------------------------
void SiteRsrcIter::getIterRsrcIds(SiteRsrcIter::RsrcIdTbl &tbl) const
{
	tbl.clear();
	if (_multiSiteOn) {
		for(ResourceManager::SiteGroups::const_iterator itr(_iTbl.begin()),
				 eitr(_iTbl.end()); itr != eitr; ++itr)
			if (_siteAdjMask.hasIntersect(itr->second->getMask()))
				tbl.push_back(itr->second);
	}
	else if (_parRsrc->any()) 
		tbl.push_back(&ResourceManager::Reference().getAllSystemResourceGroup());
}

//--------------------------------------------------------------------------
const Core::Resource &SiteRsrcIter::_getResource()
{
	if (_currIndex >= 0) {
		if (_multiSiteOn) {		// Only mask rsrcs if multiSite mode was on
			_currSite.clear();	//  at time iterator was created.
			_currSite += _current->first;
			ResourceManager::Reference().setCurrThreadSiteMask(_currSite);
		}
		// Resource assignment automatically picks up SiteMasking.
		_myRsrc = *_parRsrc;
	}
	else						// Return NullRsrc group.
		_myRsrc = ResourceManager::Reference().getNullResourceItem();

	_setIndex(_currIndex);
	return _myRsrc;
}

//--------------------------------------------------------------------------
