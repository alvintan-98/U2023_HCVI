/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
#include "SiteHelper.h" // Assure can build standalone.
#include "SegmentRsrcIter.h"
//#include "../hwstate/HwStateIter.h"

using namespace LTXC;
using Core::SiteHelper;

//-----------------------------------------------------------------------------
SiteHelper::SiteHelper():
	_initialSites(getSites()), _changed(false)
{
}

SiteHelper::SiteHelper(const Cosmos::BitMask &newMask, bool doRestore):
	_initialSites(getSites()), _changed(false)
{
	if (_initialSites != newMask) {
		_changed = doRestore;
		ResourceManager::Reference().setCurrThreadSiteMask(newMask);
	}
}

//-----------------------------------------------------------------------------
SiteHelper::~SiteHelper()
{
	if (_changed)
		ResourceManager::Reference().setCurrThreadSiteMask(_initialSites);
}

//-----------------------------------------------------------------------------
void SiteHelper::restoreInitialSites()
{
	if (_changed) {
		ResourceManager::Reference().setCurrThreadSiteMask(_initialSites);
		_changed = false;
	}
}


//-----------------------------------------------------------------------------
void SiteHelper::changeSites(const Cosmos::BitMask &newMask)
{
	_changed = true;
	ResourceManager::Reference().setCurrThreadSiteMask(newMask);
}

//-----------------------------------------------------------------------------
void SiteHelper::enableAllSelectedHwStateSites(const Resource &rsrc)
{
	const ResourceManager::SiteGroups &siteGrps(ResourceManager::Reference().getSiteGroups());
	Cosmos::BitMask neededSites;

	// All instrument HW sections that are selected by the current context, 
	//  enable all the sites that are being used on the HW sections.
	//for(HwStateIter stateItr(rsrc); !stateItr.atEnd(); ++stateItr)
	for(SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
		for(ResourceManager::SiteGroups::const_iterator siteItr(siteGrps.begin()),
				siteEnd(siteGrps.end()); siteItr != siteEnd; ++siteItr)
			if (siteItr->second->getMask().hasIntersect(segItr.getCurrIterMask()))
				neededSites += siteItr->first;

	changeSites(neededSites);
}
//-----------------------------------------------------------------------------
void SiteHelper::enableAllLoadedSites()
{
	changeSites(ResourceManager::Reference().getLoadedSites());
}
//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
