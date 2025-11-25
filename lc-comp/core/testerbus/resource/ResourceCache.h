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
 *  Resource for cache usage.  Extends the <site-less> Resource object
 *   to capture the siteMask at the point of creation.  This is 
 *   useful in cache handling both for data insertion and extraction.
 *  For an usage example look at the ResourceMemory object.
 *
*/

#include "Resource.h"
#include "ResourceManager.h"

namespace LTXC
{
	namespace Core {

		class ResourceCache : public Resource {
			const char *baseName() const { return "RsrcCache"; }
		public:
			virtual ~ResourceCache() {}

			ResourceCache() {
			}
			ResourceCache(const ResourceId &rid):
				Resource(rid) {
				_rsrcMask &= getSiteRsrcs();
			}
			ResourceCache(const Resource &rhs):
				Resource(rhs) {
				_rsrcMask &= rhs.getSiteRsrcs(); // Allow siteless resource to carry through to cache.
			}
			ResourceCache(const ResourceCache &rhs):
				Resource(rhs) { // Resource cache carries rsrcMask directly across.
			}

			ResourceCache &operator =(const ResourceId &rid) {
				*((Resource*)this) = rid;
				_rsrcMask &= getSiteRsrcs();
				return *this;
			}
			ResourceCache &operator =(const Resource &rhs) {
				*((Resource*)this) = rhs;
				_rsrcMask &= rhs.getSiteRsrcs(); // Allow siteless resource to carry through to cache.
				return *this;
			}
			ResourceCache &operator=(const ResourceCache &rhs) {
				*((Resource*)this) = rhs; // Resource cache carries rsrcMask directly across.
				return *this;
			}

			// Logic operations which grow the mask also need masking.
			ResourceCache &operator|=(const ResourceId &rid) {
				*((Resource*)this) |= rid;
				_rsrcMask &= getSiteRsrcs();
				return *this;
			}
			ResourceCache &operator|=(const Resource &rhs) {
				*((Resource*)this) |= rhs;
				_rsrcMask &= getSiteRsrcs();
				return *this;
			}
			ResourceCache &operator|=(const ResourceCache &rhs) {
				*((Resource*)this) |= rhs;
				return *this;
			}
			virtual void applySiteMask(const Cosmos::BitMask &msk=TesterItf::getSiteRsrcs()) {
				_rsrcMask &= msk;
			}
		};
	}
}
