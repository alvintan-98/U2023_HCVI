/*******************************************************************\
* (c) Copyright 2012-2012, LTX-Credence Corporation                *
*   This Example Driver Reference Code includes Confidential,      *
*   Proprietary Information and is a trade secret of LTX-Credence. *
*   LTX-Credence grants you a license to modify, copy, and use the *
*   code for your internal purposes only.  All other use,          *
*   exploitation, disclosure, and/or reproduction is prohibited    *
*   unless authorized in writing by an officer of LTX-Credence.    *
*   All Rights Reserved.                                           *
*   LTX-Credence Corporation provides no warranty and assumes no   *
*   liability for any defects that may be included in this code,   *
*   your use of the code, or the results of your use of this code, *
*   either direct or indirect.  In no event will LTX-Credence be   *
*   liable to you for any loss, claim, or damages arising out of   *
*   or relating in any way to your use of the code.                *
\*******************************************************************/
#pragma once
/*! @file
 *
 *   Sample plug on relay module with an IdEeprom.
 *    This module presence is determined by the validId method,
 *    which used the I2c device detect method.
 *
 *    Module contains multiple I2c devices hanging off of a I2c bus mux.
 *
*/
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"
#include "instrument_generic/i2c/I2cExpander.h"
#include "instrument_generic/i2c/I2cGpio.h"

namespace VENDORX
{
	namespace DMDX_INSTR_ABC {

		class RelayModule : public LTXC::Core::InstrumentModule {
		public:
			RelayModule(LTXC::Core::InstrumentInfo&, LTXC::Core::I2C_Bus&);
			~RelayModule();

			bool isAlive(LTXC::Core::HWContext&, std::ostream *str=0) const;

			const LTXC::Core::InstrumentId &getId() const { return _modId; }
			LTXC::Core::IdEeprom *findIdEeprom() { return &_idEp; }
			bool validId(LTXC::Core::HWContext&);
			void hwProbe(LTXC::Core::HWContext&);

			LTXC::Core::Eeprom *findEeprom(const std::string&, std::string*);
			void configFinalize(LTXC::Core::HWContext&, LTXC::Core::InstrumentConfig::ConfigMode);
 
		private:
			LTXC::Core::I2C_Bus     &_iBus; // Our parent Bus.

			LTXC::Core::I2C_EepromT1 _eep; // Our ID sitting directly on parent Bus, dev0.
			LTXC::Core::IdEeprom     _idEp; 
			LTXC::Core::InstrumentId _modId;

			LTXC::Core::I2C_Expander _pca9546a; // 4-port I2c bus multiplexer.

			LTXC::Core::I2C_Gpio     _gpioDevA;
			LTXC::Core::I2C_Gpio     _gpioDevB;
			LTXC::Core::I2C_Gpio     _gpioDevC;

			// Disallow copies of any kind.
			RelayModule(const RelayModule&);
			RelayModule &operator=(const RelayModule&);
		};
	}
}
