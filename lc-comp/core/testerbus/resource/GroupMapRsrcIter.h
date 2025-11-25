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
 *  A Resource iterator by GenericGroupMap.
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

		class GroupMapRsrcIter : public ResourceIter {
		public:
			// Resource lifetime must be longer than self.
			GroupMapRsrcIter(const Resource &pRsrc, const ResourceManager::RsrcGroupMap &iTbl);
			GroupMapRsrcIter(const GroupMapRsrcIter &rhs);
			virtual ~GroupMapRsrcIter();

			// Copy assignment operator.
			GroupMapRsrcIter &operator=(const GroupMapRsrcIter &rhs);

			// The RsrcId for the current iteration.
			const ResourceId &getRsrcId() const;

			// Get full set of RsrcId's that are selected by resource.
			void getIterRsrcIds(RsrcIdTbl&) const;

			GroupMapRsrcIter operator+(int x) const { 
				GroupMapRsrcIter tmp(*this); tmp+=x; return tmp; }
			bool atEnd() const { 
				return _current == _iTbl.end(); }

			unsigned int numItems() const; // Return num items.
			GroupMapRsrcIter &find(int iterId);

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			virtual const Resource &_getResource();

			const ResourceManager::RsrcGroupMap          &_iTbl;
			ResourceManager::RsrcGroupMap::const_iterator _current;

		private: // Disallow auto converted ResourceId's.
			GroupMapRsrcIter(const ResourceId&, const ResourceManager::RsrcGroupMap &iTbl);
		};
	}
}
