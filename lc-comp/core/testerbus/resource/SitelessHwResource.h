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

/*!
 * @file
 * @brief Contains the TesterBus dynamic resource object for site-less HW access.
 * @ingroup TesterBus
 *
 * @class LTXC::Core::SitelessHwResource
 * @brief SitelessHwResource is a runtime object.  It is intended for local context usage only.
 *
 *
 *  Resource for accessing HW resourceItems without appling siteMask.
 *
 *   Used for registers which have an independent resource definition from
 *   the adapter-board / pogo-pin resource definition exposed to the system.
 *
 *   This HW resource is intended for local usaged in a driver.  
 *   It overloads the bitmask control to never apply the current site-mask
 *   so all contained resources are processed by the register interface.
 *
 *   *** THIS object should not be iterated on by the ResourceIters which 
 *   *** apply the current sitemask.  Doing so will result in unexpected results.
 *
 * @par
 * <B>Example usage:</B>
 * @verbatim
 * Core::ResourceManager &rmgr(Core::ResourceManager::Reference());
 * Core::SitelessHwResource hwRsrc;
 * hwRsrc |= rmgr.getResourceId(myInstr.getBaseRsrc()+ 0); // HW rsrcItem 0 for instrument.
 * hwRsrc |= rmgr.getResourceId(myInstr.getBaseRsrc()+ 5); // HW rsrcItem 5 for instrument.
 * hwRsrc |= rmgr.getResourceId(myInstr.getBaseRsrc()+ 8); // HW rsrcItem 8 for instrument.
 *
 * Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
 * reg.setResource(hwRsrc);  // Select rsrcs 0+5+8 for instrument.
 * reg.write(Func#, data); // Write data to function#, rsrcs 0+5+8.
 * @endverbatim
 *
 * @{
 * @ingroup TesterBus
 *
*/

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
