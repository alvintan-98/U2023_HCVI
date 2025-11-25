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
 *  A Resource iterator by a nested list of ResourceId sets.
 *   This supports a concept of iteration to the intersection points of:
 *    GroupSet1 = All slots.  (one group for each slot).
 *    GroupSet2 = All odd/even channels (two groups, even / odd channels all slots.
 *
 *    Iteration1 = first slot (odd channels)  assuming odd channel is first.
 *    Iteration2 = first slot (even channels)
 *
 *    This would typically take a two rsrc iterators with
 *     a special iterator for the odd/even channel.
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "ResourceIter.h" 

namespace LTXC
{
	namespace Core {

		class NestedRsrcIter : public ResourceIter {
		public:
			struct RsrcIdComp : public std::binary_function<ResourceId, ResourceId, void> {
			public: //! Less than operator for comparing ResourceId's.
				bool operator()(const ResourceId *lhs, const ResourceId *rhs) const;
			};
			typedef std::set<const ResourceId*, RsrcIdComp> RsrcIdSet;
			typedef std::vector<RsrcIdSet> RsrcIdNest;

			// Resource lifetime must be longer than self.
			NestedRsrcIter(const Resource &pRsrc, const RsrcIdNest&);
			NestedRsrcIter(const NestedRsrcIter &rhs);
			virtual ~NestedRsrcIter();

			// Copy assignment operator.
			NestedRsrcIter &operator=(const NestedRsrcIter &rhs);

			// The RsrcId is the first ResourceItem selected.
			const ResourceId &getRsrcId() const { return getFirstResourceItem(); }

			// Get full set of RsrcId's that are selected by resource.
			void getIterRsrcIds(RsrcIdTbl&) const;

			NestedRsrcIter operator+(int x) const { 
				NestedRsrcIter tmp(*this); tmp+=x; return tmp; }
			bool atEnd() const;

			unsigned int numItems() const; // Return num items.
			NestedRsrcIter &find(int iterId);

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			virtual const Resource &_getResource();

			const RsrcIdNest &_idNest;
			Cosmos::BitMask _remainItems; // BitMask of items left to iterate on.
			std::vector<RsrcIdSet::const_iterator> _iterNest;

			bool _nestDetect(int) const;
			bool _nestIterate(int);

		private: // Disallow auto converted ResourceId's.
			NestedRsrcIter(const ResourceId&, const RsrcIdNest&);
		};
	}
}
