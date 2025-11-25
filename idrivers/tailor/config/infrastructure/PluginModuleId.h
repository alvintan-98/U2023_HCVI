#pragma once
/*************************************************************************\    
* (c) Copyright 2015-2015 XCerra Inc, unpublished work.                   *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of XCerra.  All use, disclosure, and/or         *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of XCerra.  All Rights Reserved.                                      *
\*************************************************************************/    
/*! @file
 *
 *  TailorInstrument Simple ID module when TailorInstrModule are not found.
 *   Only used to allow standalone Tuxedo to program the BowTie and TopHat ID.
 *     This SW-module contains the ID access.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC
{
	namespace Tailor {

		class PluginId : public Core::InstrumentModule {
		public:
            PluginId(Core::InstrumentInfo&, Core::I2C_Bus&, const std::string &name);
			~PluginId();

			const Core::InstrumentId &getId() const { return _modId; }
			Core::IdEeprom *findIdEeprom() { return &_idEp; }
			bool validId(Core::HWContext&);
            void setSimId(const Core::InstrumentId&);

			Core::Eeprom *findEeprom(const std::string&, std::string*);
			void hwProbe(Core::HWContext&);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
 
		private:
			Core::I2C_EepromT1 _eep;
			Core::IdEeprom     _idEp;
			Core::InstrumentId _modId;

			// Disallow copies of any kind.
			PluginId(const PluginId&);
			PluginId &operator=(const PluginId&);
		};
	}
}

