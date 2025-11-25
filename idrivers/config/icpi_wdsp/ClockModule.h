#pragma once
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// ClockModule.h
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
/*************************************************************************\
* (c) Copyright 2019      Cohu Inc,         unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.      All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Cohu.          All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *	WDSP_DIG Instrument Clock Module
 *    The config object for the ClockModule on the WDSP_DIG.
 *     This SW-module contains the ID access.
 *     The Hw-Module is contains the system Clock1074 which
 *      is controlled via a set of dedicated registers on the Kayak Fpga.
 *
 */
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// core
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC
{
	namespace WDSP_DIG {

		class WdspClockModule : public Core::InstrumentModule {
		public:
			WdspClockModule(Core::InstrumentInfo&, Core::I2C_Bus&);
			~WdspClockModule();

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
			WdspClockModule(const WdspClockModule&);
			WdspClockModule &operator=(const WdspClockModule&);
		};
	}
}

