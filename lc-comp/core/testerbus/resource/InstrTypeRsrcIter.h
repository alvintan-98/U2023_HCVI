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
 *  A Resource iterator by InstrumentType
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

		class InstrTypeRsrcIter : public ResourceIter {
		public:
			InstrTypeRsrcIter(const Resource&); // Resource lifetime must be longer than self.
			InstrTypeRsrcIter(const InstrTypeRsrcIter &rhs);
			~InstrTypeRsrcIter();

			// Copy assignment operator.
			InstrTypeRsrcIter &operator=(const InstrTypeRsrcIter &rhs);

			// The RsrcId for the current iteration.
			const ResourceId &getRsrcId() const;

			// Get full set of RsrcId's that are selected by resource.
			void getIterRsrcIds(RsrcIdTbl&) const;

			InstrTypeRsrcIter operator+(int x) const { 
				InstrTypeRsrcIter tmp(*this); tmp+=x; return tmp; }
			bool atEnd() const { 
				return _current == _iTbl.end(); }

			unsigned int numItems() const; // Return num items.
			InstrTypeRsrcIter &find (int typeId);

			// For Ita getX optimization. 
			//  NOTE:: Resource returned by this affects the de-referenced resource, if saved.
			const Resource &updateToFirstResource();

			// Fast access methods.
			const InstrumentTypeInfo *currInstrTypeInfo() const;
			int getInstrTypeId() const;

		protected:
			void _setBegin();
			void _setEnd();
			void _next(int delta);
			const Resource &_getResource();

			const ResourceManager::InstrTypeGroups          &_iTbl;
			ResourceManager::InstrTypeGroups::const_iterator _current;

		private: // Disallow auto converted ResourceId's.
			InstrTypeRsrcIter(const ResourceId&);
		};
	}
}
