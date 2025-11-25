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
 *  A Resource iterator by Instrument Item (Instance#)
 *   In many cases this is the same as the slotIter but possibly in a different order.
 *   It is up to the instrument itself (driver-code) on which iter is the primay iter.
 *    IE. SlotRsrcIter or InstrItemRsrcIter.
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

		class InstrItemRsrcIter : public ResourceIter {
		public:
			InstrItemRsrcIter(const Resource&); // Resource lifetime must be longer than self.
			InstrItemRsrcIter(const InstrItemRsrcIter &rhs);
			virtual ~InstrItemRsrcIter();

			// Copy assignment operator.
			InstrItemRsrcIter &operator=(const InstrItemRsrcIter &rhs);

			// The RsrcId for the current iteration.
			const ResourceId &getRsrcId() const;

			// Get full set of RsrcId's that are selected by resource.
			void getIterRsrcIds(RsrcIdTbl&) const;

			InstrItemRsrcIter operator+(int x) const { 
				InstrItemRsrcIter tmp(*this); tmp+=x; return tmp; }
			bool atEnd() const { 
				return _current == _iTbl.end(); }

			unsigned int numItems() const; // Return num items.
			InstrItemRsrcIter &find(int iUid);

			// Fast access methods.
			const InstrumentTypeInfo *currInstrTypeInfo() const;
			const InstrumentInfo *currInstrInfo() const;
			InstrumentBase *currInstrumentBase() const;
			int getInstrTypeId() const;
			int getInstrItemId() const;
			int getSlotId() const;

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			const Resource              &_getResource();

			const ResourceManager::InstrItemGroups          &_iTbl;
			ResourceManager::InstrItemGroups::const_iterator _current;

		private: // Disallow auto converted ResourceId's.
			InstrItemRsrcIter(const ResourceId&);
		};
	}
}
