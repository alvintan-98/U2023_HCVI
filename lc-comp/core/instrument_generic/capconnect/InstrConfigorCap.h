/*************************************************************************\    
* (c) Copyright 2012-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

#pragma once

#include "cap/worker/driver/CapFactory.h"
#include "testerbus/instrument/InstrConfigurator.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			// The handles CAP commands for the InstrConfigurator facility
			//  Done from the InstrGeneric area to access the InstrumentModule as an unconfigured module.
			class IConfigorCap : public Cosmos::CapDriver {
				TesterBus::InstrConfigurator *_cfgr;  // Selected configurator.
				int _idx; // Module index in unconfigured list.

				IConfigorCap();
				~IConfigorCap(); // Only deletable by baseClass destroy method.

				//----------------------------------------------------------
				// Registered callbacks:
				void selCfgr (const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getCName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getCfgrs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void getCErrs(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void isValid (const Cosmos::Token&, bool&, Cosmos::CapContext&);
				void numSlots(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void mngSlots(const Cosmos::Token&, Cosmos::ArrayOfInt&, int,int, Cosmos::CapContext&);
				void setIdx (const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void numMods(const Cosmos::Token&, int&, Cosmos::CapContext&);
				const Cosmos::CapRoute::Node *getMod(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					IConfigorCap *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);

					void doInit (Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				IConfigorCap(const IConfigorCap&);
				IConfigorCap &operator=(const IConfigorCap&);
			};
		}
		}
	}
}

