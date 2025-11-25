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
 *  Base class object for resource iteration.
 *
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/
// ResourceIter is dependent on the Resource.h to pull together the iters in the correct order.

#include "Resource.h"


namespace LTXC
{
	namespace Core {

		class ResourceIter {
		public:
			ResourceIter(const Resource    &pObj, const char *itrTypeName);
			ResourceIter(const ResourceIter &rhs, const char *itrTypeName);
			virtual ~ResourceIter();

			const Resource&  operator*() { return  _getResource();  }
			const Resource* operator->() { return &_getResource(); }

			// Current iteration interface, returns null if non-unique value selected.
			virtual const InstrumentTypeInfo *currInstrTypeInfo() const;
			virtual const InstrumentInfo         *currInstrInfo() const;
			virtual InstrumentBase          *currInstrumentBase() const;
			virtual RegisterBus                *currRegisterBus() const;

			// Get routines throw exception if not selecting a unique value.
			const ResourceItem   &getFirstResourceItem() const;
			const InstrumentTypeInfo &getInstrTypeInfo() const;
			const InstrumentInfo         &getInstrInfo() const;
			Instrument                  &getInstrument() const;
			RegisterBus                &getRegisterBus() const;

			virtual int getSiteId() const;
			virtual int getSlotId() const;
			virtual int getInstrItemId() const;
			virtual int getInstrTypeId() const;

			// Direct access to the resourceId for the current iteration, 
			//  with fastAccess to the rsrcMask without site / current resource masking.
			virtual const ResourceId &getRsrcId() const = 0;
			const Cosmos::BitMask &getCurrIterMask() const;
			int getIterId() const;

			// Get full set of RsrcId's that are selected by resource.
			typedef std::vector<const ResourceId*> RsrcIdTbl;
			virtual void getIterRsrcIds(RsrcIdTbl&) const =0;

			virtual Resource::ArrayIndexIter getArrayIndexIter() const;

			int currIndex() const { return _currIndex; }
			const Cosmos::BitMask &getOrigSiteAdjMask() const {
				return _siteAdjMask; } // Return the site adj mask of the parent resource.

			ResourceIter& operator=(const ResourceIter& rhs);

			virtual bool atEnd() const = 0;
			virtual ResourceIter &setBegin() { _setBegin(); return *this; }
			virtual ResourceIter &setEnd()   { _setEnd();   return *this; }

			ResourceIter &operator+=(int delta) { _next(delta); return *this; }
			ResourceIter &operator++()          { _next(1); return *this; }

			int operator-(const ResourceIter &rhs) const; // Delta between 2 iters.
			virtual unsigned int numItems() const = 0; // Return num items.

			bool operator==(const ResourceIter &rhs) const;
			bool operator!=(const ResourceIter &rhs) const;
			bool operator< (const ResourceIter &rhs) const;
			bool operator> (const ResourceIter &rhs) const;
			bool operator<=(const ResourceIter &rhs) const;
			bool operator>=(const ResourceIter &rhs) const;

		protected:
			virtual void _setBegin() = 0;
			virtual void _setEnd() = 0;
			virtual void _next(int delta) = 0;
			virtual const Resource &_getResource() = 0;

			void _andMask(const Cosmos::BitMask &mask);
			void _setIndex(int index);
			int  _getIndex() const;

			Cosmos::BitMask _siteAdjMask;
			int _firstRsrc;
			int _currIndex;
			const Resource *_parRsrc;
			Resource _myRsrc;

			// Temp mask for use in getXXX routines. 
			//  Allocated here once at instanciation time to minimize 
			//  runtime impact.  Extra space allocation (32bytes) at 
			//  create time in the iter has no performance impact.
			mutable Cosmos::BitMask _tmpMask;

		private:
			ResourceIter(const ResourceIter& );
		};
	}
}
