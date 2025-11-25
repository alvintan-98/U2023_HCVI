#ifndef _PHOENIX_RF32_INTERCONNECT_H_
#define _PHOENIX_RF32_INTERCONNECT_H_
/*************************************************************************\
* (c) Copyright 2011-2011 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Credence.  All use, disclosure, and/or       *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/
/*! @file
 *
 *  Phoenix RF32 interconnect module, an imbedded module in the system.
 *  This module is physically mounted in the system to provide a hardwired
 *  interconnect point between the RF32_Adapter instrument and the odd/even RF32 bricks.
 *
 *  The Interconnect module is only visible via the RF32 Adapter instrument.
 *  It contains a 2k-byte Id eeprom used for module Id / revision information.
 *
 */
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC
{
	namespace Phoenix {

		class RF32_Interconnect : public Core::InstrumentModule {

			enum eeDefines { IdSize=256, ScratchStart=0, ScratchSize=IdSize,
							 IdStart=ScratchSize, SpareStart=IdStart+IdSize };

			Core::I2C_EepromT1 _eep;
			Core::IdEeprom     _idEp;
			Core::InstrumentId _modId;

		public:
			RF32_Interconnect(Core::InstrumentInfo&, Core::I2C_Bus&);
			~RF32_Interconnect();

			const Core::InstrumentId &getId() const { return _modId; }
			Core::IdEeprom *findIdEeprom() { return &_idEp; }
			bool validId(Core::HWContext&);

			Core::Eeprom *findEeprom(const std::string&, std::string*);
			void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
 
		private: // Disallow copies of any kind.
			RF32_Interconnect(const RF32_Interconnect&);
			RF32_Interconnect &operator=(const RF32_Interconnect&);
		};
	}
}
#endif //_PHOENIX_RF32_INTERCONNECT_H_
