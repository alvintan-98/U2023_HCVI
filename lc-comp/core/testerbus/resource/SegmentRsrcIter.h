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
 *  A Resource iterator by (PCI-Bar space) "Segment"ation 
 *   which is Resource Based.  IE. The bus is related to 
 *   the TestProgram control of Tester DUT pins.
 *   EG: CPI Seg1/2 are included, Seg0 is not.
 *       Seg0 is obtained from the instrument(item/instance) busControl module.
 *
*/
// Resource pulls the iterator includes together in correct order, watch out if changed.

#include "ResourceIter.h"
#include "ResourceManager.h"

namespace LTXC
{
	namespace Core {
		class RegisterBus;

		class SegmentRsrcIter : public ResourceIter {
		public:
			SegmentRsrcIter(const Resource&); // Resource lifetime must be longer than self.
			SegmentRsrcIter(const SegmentRsrcIter &rhs);
			~SegmentRsrcIter();

			// Copy assignment operator.
			SegmentRsrcIter &operator=(const SegmentRsrcIter &rhs);

			// The RsrcId for the current iteration.
			const ResourceId &getRsrcId() const;

			// Get full set of RsrcId's that are selected by resource.
			void getIterRsrcIds(RsrcIdTbl&) const;

			SegmentRsrcIter operator+(int x) const { 
				SegmentRsrcIter tmp(*this); tmp+=x; return tmp; }
			bool atEnd() const { 
				return _current == _iTbl.end(); }

			unsigned int numItems() const; // Return num items.
			SegmentRsrcIter &find (int segId);

			// Direct access to the current iteration ResourceBus.
			RegisterBus *currRegisterBus() const;

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			const Resource &_getResource();

			const ResourceManager::SegmentGroups          &_iTbl;
			ResourceManager::SegmentGroups::const_iterator _current;

		private: // Disallow auto converted ResourceId's.
			SegmentRsrcIter(const ResourceId&);
		};
	}
}
