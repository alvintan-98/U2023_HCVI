/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

/*! @file
 *
 * class for Resource iteration by Site.
 *
 *  Site Iteration is controlled by the state of the 
 *    ResourceManager site setup and TesterBus multiSiteEnable state.
 *
 *   If multiSite is NOT setup in the ResourceManager, there is only 1 site, 
 *     TesterBus multiSiteEnable is always OFF and cannot be enabled.
 *     This SiteRsrcIter will always iterate for one (1) site.
 *     The iterated site# will be the single site setup in the 
 *      ResourceManager or 0 if none was defined.
 *
 *   If multiSite is setup in the Resource area.
 *     If TesterBus multiSiteEnable is ON,
 *       This SiteRsrcIter will iterate for the number of sites selected
 *        in the current thread at the point this iterator is created.
 *       Destruction of this iterator restores the TesterBus siteMask for
 *        the current thread back to it's value at creation time.
 *       IMPORTANT:: The siteMask for the current thread is only updated
 *         when the Resource object is obtained from this iterator.
 *         This is provided as an optimization to not be switching the
 *         TesterBus siteMask unless actually needed.  This is because
 *         many areas need to know the number of sites in context for 
 *         the current thread, but not actually write to the hardware.
 *
 *     If TesterBus multiSiteEnable is OFF,
 *       This SiteRsrcIter will iterate once ONLY, as there is no site
 *        control, and requests to this iterator for numItems (sites) 
 *        will return one (1) always and a siteId of 0.
 *       NOTE:: The TesterBus will indicate that all sites are selected
 *        via TesterBusIf().getSites(), however the site mask cannot be
 *        changed.  Also, TesterBusIf().getSiteRsrcs() will return all
 *        SYSTEM defined resources, matching how the hardware operates.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

// Resource pulls the iterator includes together in correct order, watch out if changed.
#include "ResourceIter.h"
#include "ResourceManager.h"

namespace LTXC
{
	namespace Core {

		class SiteRsrcIter : public ResourceIter {
		public:
			SiteRsrcIter(const Resource&); // Resource lifetime must be longer than self.
			SiteRsrcIter(const SiteRsrcIter &rhs);
			~SiteRsrcIter();

			// Copy assignment operator.
			SiteRsrcIter &operator=(const SiteRsrcIter &rhs);

			// The RsrcId for the current iteration.
			const ResourceId &getRsrcId() const;

			// Get full set of RsrcId's that are selected by resource.
			void getIterRsrcIds(RsrcIdTbl&) const;

			SiteRsrcIter operator+(int x) const { 
				SiteRsrcIter tmp(*this); tmp+=x; return tmp; }
			bool atEnd() const {
				return _current == _iTbl.end(); }

			int getSiteId() const;
			SiteRsrcIter &find (int siteId);
			unsigned int numItems() const; // Return num items.

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			const Resource &_getResource();

			bool _multiSiteOn;
			Cosmos::BitMask _initialSites;
			Cosmos::BitMask _currSite; // Only used as temp space, so no need for runtime creation.

			const ResourceManager::SiteGroups          &_iTbl;
			ResourceManager::SiteGroups::const_iterator _current;

		private: // Disallow auto converted ResourceId's.
			SiteRsrcIter(const ResourceId&);
		};
	}
}
