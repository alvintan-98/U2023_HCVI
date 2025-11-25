/*************************************************************************\    
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  ITA Config area driver:
 *
*/

#pragma once

#include "testerbus/hwaccess/HWContext.h"
#include "cap/worker/driver/CapFactory.h"

namespace LTXC
{
	namespace Core {
		namespace ITA { namespace Cap {
			//-----------------------------------------------------------------------
			// Instrument Cap driver
			class ITA_ConfigCap : public Cosmos::CapDriver {

				HWContext &_hwc; // The HWContext (from the CapContext) associated with us.

				~ITA_ConfigCap(); // Only deletable by baseclass destroy method.
				ITA_ConfigCap(HWContext&);

				//------------------------------------------------
				// Our registered callbacks.

				void instrInit (const Cosmos::Token&, Cosmos::CapContext&);
				void instrReset(const Cosmos::Token&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					ITA_ConfigCap *driverTokenHandler (Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

					void doInit(Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				ITA_ConfigCap(const ITA_ConfigCap&);
				ITA_ConfigCap &operator=(const ITA_ConfigCap&);
			};

		}}
	}
}
