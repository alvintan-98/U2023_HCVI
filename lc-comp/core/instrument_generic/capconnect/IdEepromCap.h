/*************************************************************************\    
* (c) Copyright 2010-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    

#pragma once

#include "cap/worker/driver/CapFactory.h"
#include <string>
#include "instrument_generic/generic/InstrumentModule.h"

namespace LTXC
{
	namespace Core {
		namespace InstrGeneric { namespace Cap {

			// The ID EEP driver handles CAP commands for the Id Updater facility
			class IdUpdaterCap : public Cosmos::CapDriver {
				InstrumentId _instId;  // Internal Id info, written/read.
				InstrumentId::Updater _updater;

				Instrument       *_instr;
				InstrumentModule *_mod;
				IdEeprom *_idEep; // Attached Eeprom-Id updater.

				void instrUpd(Cosmos::CapContext&); // Update instr to resource selection.

				IdUpdaterCap(IdEeprom*);
				~IdUpdaterCap(); // Only deletable by baseClass destroy method.

				//----------------------------------------------------------
				// Registered callbacks:
				void setSlot(const Cosmos::Token&, int, Cosmos::CapContext&, bool);
				void getSlot(const Cosmos::Token&, int&, Cosmos::CapContext&);
				void setMArea(const Cosmos::Token&, Cosmos::CapContext&, Cosmos::CapContext&);
				void setMName(const Cosmos::Token&, const std::string&, Cosmos::CapContext&, bool);
				void getMName(const Cosmos::Token&, std::string&, Cosmos::CapContext&);
				void getMods (const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);
				void setInfo(const Cosmos::Token&, const Cosmos::ConstArrayOfString&, int,int, Cosmos::CapContext&, bool);
				void getInfo(const Cosmos::Token&, Cosmos::ArrayOfString&, int,int, Cosmos::CapContext&);

			public:
				//----------------------------------------------------
				// All access is thru registered cap interface which is
				//  managed by our Factory which is only object with access.
				class Factory : public Cosmos::CapFactory {
				public:
					Factory(); // Only supported as singleton, exception otherwise.
					~Factory();

					const Cosmos::CapImpl::DriverDesc &getDescription() const;
					IdUpdaterCap *driverTokenHandler(Cosmos::CapContext&, Cosmos::CapImpl::CallBack*);
					static const Cosmos::CapRoute::Node *stuff(Cosmos::CapContext&, IdEeprom&);

					void doInit (Cosmos::CapContext&);
					void doReset(Cosmos::CapContext&);

				private: // Disallow any copies.
					Factory(const Factory&);
					Factory &operator=(const Factory&);
				};

			private: // Disallow copies of any kind.
				IdUpdaterCap(const IdUpdaterCap&);
				IdUpdaterCap &operator=(const IdUpdaterCap&);
			};
		}
		}
	}
}

