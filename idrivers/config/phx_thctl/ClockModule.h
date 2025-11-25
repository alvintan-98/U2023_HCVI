#pragma once
/*************************************************************************\    
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *  THCTL_Instrument Clock_Module
 *    The config object for the ClockModule on the THCTL.
 *     This SW-module contains the ID access.
 *     The Hw-Module is contains the system ClockRef50 and Clock1074 which
 *      are controlled via a set of dedicated registers on the THC_Fpga.
 *
*/
#include "core/instrument_generic/generic/InstrumentModule.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/i2c/I2cEepromT0.h"

namespace LTXC
{
	namespace Phoenix {

		class ThctlClockModule : public Core::InstrumentModule {
		public:
			ThctlClockModule(Core::InstrumentInfo&, Core::I2C_Bus&);
			~ThctlClockModule();

			const Core::InstrumentId &getId() const { return _modId; }
			Core::IdEeprom *findIdEeprom() { return &_idEp; }
			bool validId(Core::HWContext&) { return true; }

			Core::Eeprom *findEeprom(const std::string&, std::string*);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
 
		private:
			enum eeDefines { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
							 IdStart=ScratchSize, SpareStart=IdStart+IdSize };

			Core::I2C_EepromT0 _eep;
			Core::IdEeprom     _idEp;
			Core::InstrumentId _modId;

			// Disallow copies of any kind.
			ThctlClockModule(const ThctlClockModule&);
			ThctlClockModule &operator=(const ThctlClockModule&);
		};
	}
}

