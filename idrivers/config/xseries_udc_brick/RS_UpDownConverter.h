#pragma once
/*******************************************************************\
* (c) Copyright 2019-2019, Cohu Corporation                               *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                All Rights Reserved. *
\*******************************************************************/
/*! @file
 *
 *   Rhode&Schwarz UpDown converter module controled via USB.
 *    This module provides up/down conversion between the connected RF_Port and UDC_Port module.
 *    RS module identification is defined in the unison_config [RfConnectionMap]
 *     and is parsed / registered when the UDC_Instrument is initialized.
 *    The id is readonly and contains the RS information extracted from the module.
 *
 *    This module is registered to the instrument for each RS UDC usb module detected.
 *     This module then registers the associated usb communication link to the instrument.
 *     This is currently handled as a I2cBus interface utilizing the blockWrite/Read interface
 *      with a token/value style interface (cmd = token, data = value).
 *      The write/read interfaces are not operational and will issue exceptions if used.
 * 
 */
#include "instrument_generic/generic/InstrumentModule.h"
#include "instrument_generic/i2c/I2cBus.h"

namespace LTXC
{
    namespace Xseries {
        class RS_UpDownConverter : public Core::InstrumentModule {

			Core::I2C_Bus     &_usbCommLink; // Our usb link.
			Core::InstrumentId _modId;

			virtual void hwProbe(Core::HWContext&);
			virtual void configFinalize(Core::HWContext&, Core::InstrumentConfig::ConfigMode);

		public:
			static std::string getModName(int modId);

			RS_UpDownConverter(const Core::InstrumentInfo&, Core::I2C_Bus&, const std::string&, int);
			~RS_UpDownConverter();

			virtual bool isAlive(Core::HWContext&, std::ostream *str=NULL) const;

			virtual const Core::InstrumentId &getId() const { return _modId; }
			virtual bool validId(Core::HWContext&);

			virtual Core::Eeprom *findEeprom(const std::string&, std::string*);

			RS_UpDownConverter(const RS_UpDownConverter&) = delete; // No copies.
			RS_UpDownConverter &operator=(const RS_UpDownConverter&) = delete; // No assignment.
        };
    }
}
