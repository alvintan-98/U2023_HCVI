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
