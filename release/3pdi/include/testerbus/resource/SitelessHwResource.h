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



#include "Resource.h"

namespace LTXC
{
	namespace Core {

		class SitelessHwResource : public Resource {
			const char *baseName() const { return "SitelessHwRsrc"; }
		public:
			virtual ~SitelessHwResource() {}

			SitelessHwResource() {
			}
			SitelessHwResource(const ResourceId &rid): Resource(rid) {
			}
			SitelessHwResource(const Resource &rhs): Resource(rhs) {
			}
			SitelessHwResource(const SitelessHwResource &rhs): Resource(rhs) {
			}

			// SiteRsrcs is our mask.
			virtual const Cosmos::BitMask &getSiteRsrcs() const {
				return _rsrcMask; 
			}

			// Bitmask access ignores siteMask for siteless Hw access support.
			virtual Cosmos::BitMask constructMask(bool) const { 
				return _rsrcMask;
			}
			virtual void constructMask(Cosmos::BitMask &msk, bool) const { 
				msk  = _rsrcMask;
			}
			virtual void andToMask(Cosmos::BitMask &msk, bool) const { 
				msk &= _rsrcMask; // Anding down assures no (size) grow over given mask.
			}
		};
	}
}
