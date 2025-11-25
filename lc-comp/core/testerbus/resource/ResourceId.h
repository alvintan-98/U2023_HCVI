/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#ifndef _RESOURCE_ID_H_
#define _RESOURCE_ID_H_

#pragma once

/*! @file
 *
 *  ResourceId is a basis-class object for the TesterBus area.
 *   It represents ResourceItems or ResourceGroups.
 *
*/
/*
Acknowledgments: Copied from XTOS system SW.
*/

#include "cosmlib/bitmask/BitMask.h"

namespace LTXC
{
	namespace Core {

		// System defined global resourceId names.
		//   AllSystemResources represents Hardware Hardwired all Rsrcs.
		//   NullResourceGroup is a valid ResourceGroup with NO items selected.
		//   NullResourceItem  is a valid ResourceItem  with NO items selected.
		//  Reg writes to  Null ResourceId's go to the bit-bucket. Ie. no-where.
		//  Reg reads from Null ResourceId's will return 0's.
		const static char * const AllSystemResources = "AllSystemResources";
		const static char * const NullResourceGroup  = "NullResourceGroup";
		const static char * const NullResourceItem   = "NullResourceItem";
		const static char * const unNamedRsrc        = "unNamedRsrc";

		class ResourceId {
			friend std::ostream &operator<<(std::ostream &str, ResourceId const &rhs);
		public:			
			virtual const std::string &getName() const = 0;
			const Cosmos::BitMask     &getMask() const { return _mask; }

			// Update count used to support change management where needed.
			virtual unsigned int   getUpdCount() const { return 1; }

		protected: 
			ResourceId() {} // Only instantiable by subclassing items.
			virtual ~ResourceId() {}

			virtual void print(std::ostream &str) const = 0;

			Cosmos::BitMask _mask;

		private: // Disallow copying of any type.
			ResourceId(const ResourceId&);
			ResourceId &operator=(const ResourceId&);
		};
	}
}

#endif
