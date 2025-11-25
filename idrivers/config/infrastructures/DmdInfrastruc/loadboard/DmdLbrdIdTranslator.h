#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

/*! @file
 *  Diamond Loadboard Id to TesterBus IdEeprom translator.
 *   Reads   Diamond Loadboard IdEeprom and updates InstrumentId.
 *   Updates Diamond Loadboard IdEeprom from an InstrumentId.
 *
*/
#include "instrument_generic/generic/IdEeprom.h"

namespace LTXC {
namespace Diamond { 

// BigBus register addresss on the TesterBus
const unsigned int BOARD_ID_REG = 0; /*register 0 = board ID register      */
const unsigned int EEPROM_REG   = 1; /*register 1 = eeprom and temperature */

// DmdLbrdIdTranslator reads and writes to the ID eeprom,
// converting the hardware content to and from the standard format
// The hardware format is specific to DMD loadboards
//
// See InstrumentIdEeprom.cpp for the actual hardware content

class DmdLbrdIdTranslator : public Core::IdEeprom {

public:
	// constructor:
	DmdLbrdIdTranslator(Core::Eeprom *eeprom);
	~DmdLbrdIdTranslator();

	// Read the hweeprom into the InstrumentId
	bool updateInstrId(Core::HWContext&);

	// Write the InstrumentId into the hweeprom
	void updateEepromInfo(Core::HWContext&, const Core::InstrumentId&);

private: // Disallow copies of any kind.
	DmdLbrdIdTranslator(const DmdLbrdIdTranslator&);
	DmdLbrdIdTranslator &operator=(const DmdLbrdIdTranslator&);
}; // end class DmdLbrdIdTranslator

} // end namespace Diamond
} // end namespace LTXC
