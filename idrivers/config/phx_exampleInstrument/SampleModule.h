#ifndef _PHOENIX_SAMPLE_INSTR_PLUGON_MODULE_H_
#define _PHOENIX_SAMPLE_INSTR_PLUGON_MODULE_H_
/*************************************************************************\    
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *
 *   Sample instrument plug on module with an IdEeprom.
 *    This module presence is determined by the validId method,
 *    which used the I2c device detect method.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC
{
	namespace Phoenix {
		namespace SampleInstr {

			class PlugOnModule : public Core::InstrumentModule {
			public:
				PlugOnModule(Core::InstrumentInfo&, Core::I2C_Bus&, int idDevNum=0);
				~PlugOnModule();

				const Core::InstrumentId &getId() const { return _modId; }
				Core::IdEeprom *findIdEeprom() { return &_idEp; }
				bool validId(Core::HWContext&);
				void hwProbe(Core::HWContext&);

				Core::Eeprom *findEeprom(const std::string&, std::string*);
				void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);
 
			private:
				Core::I2C_EepromT1 _eep; // Recommend Type1 eeprom (24c32 or larger, 2byte address).
				Core::IdEeprom     _idEp;
				Core::InstrumentId _modId;
				
				// Disallow copies of any kind.
				PlugOnModule(const PlugOnModule&);
				PlugOnModule &operator=(const PlugOnModule&);
			};
		}
	}
}

#endif //_PHOENIX_SAMPLE_INSTR_PLUGON_MODULE_H_
