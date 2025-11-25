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
 *  class for Resource iteration by ResourceItem.
 *
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
// Resource pulls the iterator includes together in correct order, watch out if changed.

#include "ResourceIter.h"

namespace LTXC
{
	namespace Core {

		class RsrcItemIter : public ResourceIter {
		public:
			RsrcItemIter(const Resource&); // Resource lifetime must be longer than self.
			RsrcItemIter(const RsrcItemIter &rhs);
			virtual ~RsrcItemIter();

			// Direct access to the current iteration objects.
			const InstrumentTypeInfo *currInstrTypeInfo() const;
			const InstrumentInfo *currInstrInfo() const;
			InstrumentBase *currInstrumentBase() const;
			RegisterBus *currRegisterBus() const;

			int getSiteId() const;
			int getSlotId() const;
			int getInstrItemId() const;
			int getInstrTypeId() const;
			int getInstrRelativeId() const { return getResourceItem().getInstrRelativeId(); }

			const ResourceItem &getResourceItem() const { return getFirstResourceItem(); }

			// The RsrcId for the current iteration.
			const ResourceId &getRsrcId() const;

			// Get full set of RsrcId's that are selected by resource.
			void getIterRsrcIds(RsrcIdTbl&) const;

			RsrcItemIter &operator=(const RsrcItemIter &rhs);
			RsrcItemIter &find(int rsrcNum);

			bool atEnd() const        { return _current == _siteAdjMask.end(); }
			RsrcItemIter &setBegin()  { _setBegin(); return *this; }
			RsrcItemIter &setEnd()    { _setEnd();   return *this; }

			RsrcItemIter &operator+=(int delta)  { _next(delta); return *this; }
			RsrcItemIter &operator++()           { _next(1);     return *this; }
			RsrcItemIter  operator+(int delta) const { RsrcItemIter tmp(*this); return (tmp += delta); }

			unsigned int numItems() const; // Return num items.

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			const Resource &_getResource();

			Cosmos::BitMask::iterator _current;

		private: // Disallow auto converted ResourceId's.
			RsrcItemIter(const ResourceId&);
		};
	}
}
