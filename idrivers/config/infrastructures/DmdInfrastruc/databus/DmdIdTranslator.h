#pragma once
/*************************************************************************\    
* (c) Copyright 2002-2010 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *    
*   and is a trade secret of Credence.  All use, disclosure, and/or       *    
*   reproduction is prohibited unless authorized in writing by an officer *    
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/    
/*! @file
 *  Diamond Id to TesterBus IdEeprom translator.
 *   Reads   Diamond ConfigEeprom and updates InstrumentId.
 *   Updates Diamond ConfigEeprom from an InstrumentId.
 *
*/
#include "instrument_generic/generic/IdEeprom.h"
#include "DmdPciDevice.h"

namespace LTXC
{
	namespace Diamond {

		class DmdIdTranslator : public Core::IdEeprom {

			Core::PciDevice &_par; // Parent pciDev we are associated with.

			std::string  _extractString(Core::HWContext&, int add, int len);
			unsigned int _extractUInt  (Core::HWContext&, int add, int len);
			void _progString(Core::HWContext&, const std::string&, int add, int len);

		public:
			DmdIdTranslator(Core::PciDevice&, Core::Eeprom*); // Own's eeprom, frees on exit.
			~DmdIdTranslator();

			bool updateInstrId(Core::HWContext&);
			void updateEepromInfo(Core::HWContext&, const Core::InstrumentId&);

			static DmdPciDevice::PciInfo convertToDmdPci(const Core::InstrumentId&, int slot);
			static bool validPciId(unsigned int pciVenId, unsigned int pciDevId);
			static const std::string &dmdTypeName(unsigned int pciVenId, unsigned int pciDevId, std::string partNum = "unknown", int rev = 32);

		private: // Disallow copies of any kind.
			DmdIdTranslator(const DmdIdTranslator&);
			DmdIdTranslator &operator=(const DmdIdTranslator&);
		};
	}
}
