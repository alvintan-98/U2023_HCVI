#pragma once
/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 *  Diamond implementation of the LoadBoardHandler Instrument.
 *
 *   The loadboardHandler sits in the TesterBus::InstrumentTable
 *   providing a static-const instantance that once created never changes
 *   (object address), obeying the rules of a standard instrument.
 *
 *   The handler manages the dynamic change-ability of the loadboard
 *   while allowing specialized loadboard drivers to dynamically change,
 *   such as those used for specialized DiagCal / User loadboards.
 *
 *   For the basic loadboard with an eeprom only, 
 *    the loadboard Handler provides all access needed by the system
 *    to the loadboard(Instrument) Id, History, and CalData contents.
 *
*/
#include "config/infrastructures/DmdInfrastruc/loadboard/LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/spi/SpiBus.h"
#include "core/instrument_generic/eeprom/Eeprom.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "cosmos/cosmlib/silo/SiloFactoryInterface.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoardHandler.h"
#include "instrument_generic/i2c/I2cEepromAuto.h"    // For eeproms with 1-byte and 2-byte addresses

namespace LTXC {
namespace Diamond {

class LoadBoardHandler : public CommonSys::LoadBoardHandler {
public:
	LoadBoardHandler(LoadBoard::HwInterface&);
	~LoadBoardHandler();

protected:
	//    - Serial operates individually on each instance.
	virtual void selfInit (Core::HWContext&);
	virtual void _setupLoadboard(Core::HWContext&);

private:
	// AT24C16B to AT24C4096 Two-wire Serial EEPROM's
	// with 100 kHz, 400kHz and 1MHz clock frequencies
	// 16 to 256 byte Page Write Mode (Partial Page Writes Allowed)
	//
	Core::I2C_EepromAuto _lbrdEep;   // Raw loadboard eeprom (address 0xa0)
	DmdLbrdIdTranslator  _lbrdIdEep; // ID section of the above

	// Disallow copies of any kind.
	LoadBoardHandler(const LoadBoardHandler&);
	LoadBoardHandler &operator=(const LoadBoardHandler&);

}; // end class LoadBoardHandler

} // end namespace Diamond
} // end namespace LTXC 
