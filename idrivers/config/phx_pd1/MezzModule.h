#pragma once
/*************************************************************************\    
* (c) Copyright 2016-2017 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  PD2x_Instrument Mezz_Module
 *    The config object for the MezzModule on the PD2x.
 *     This SW-module contains the ID access.
 *     The Hw-Module contains the ADC. 
 *
*/
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC
{
	namespace Phoenix {

		class Pd2xMezzModule : public Core::InstrumentModule {
		public:
			Pd2xMezzModule(Core::InstrumentInfo&, Core::I2C_Bus&);
			~Pd2xMezzModule();

			const Core::InstrumentId &getId() const { return _modId; }
			Core::IdEeprom *findIdEeprom() { return &_idEp; }
			bool validId(Core::HWContext&) { return true; }

			Core::Eeprom *findEeprom(const std::string&, std::string*);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
 
		private:
			enum eeDefines { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
					 IdStart=ScratchSize, SpareStart=IdStart+IdSize };

			Core::I2C_EepromT1 _eep;
			Core::IdEeprom     _idEp;
			Core::InstrumentId _modId;

			// Disallow copies of any kind.
			Pd2xMezzModule(const Pd2xMezzModule&);
			Pd2xMezzModule &operator=(const Pd2xMezzModule&);
		};
	}
}

