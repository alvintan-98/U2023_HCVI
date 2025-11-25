#pragma once
/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/
/*! @file
 *
 *  Base class for Diamond LoadBoards
 *    (such as GenericDmdLbrd)
 *  
 *  Diamond loadboards use eeproms with 1-byte addresses
 *
 *  LoadBoards (or classes derived from LoadBoard)
 *  may come and go during the life of a program.
 * 
 *  Includes the LoadBoard Factory Silo used to register 
 *   and create the identified loadboard on the system.
 *
*/
#include "LBEepSec.h"

#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"
#include "cosmlib/silo/SiloFactoryInterface.h"
#include "instrument_generic/spi/SpiBus.h"
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "DmdLbrdIdTranslator.h"

namespace LTXC {
namespace Diamond {

class LoadBoard : public CommonSys::LoadBoard {
public:
	LoadBoard(const Core::InstrumentId&, HwInterface&, unsigned int stackPos, int eeSize);

	virtual ~LoadBoard();

private:
	int                    _i2cEepAddr;      // stackPos (0 only)
	Core::I2C_EepromT0     _i2cEep;          // 24C16 Eeprom with 1-byte address
	Diamond::LBEepIdSec    *_i2cEepIdSec;
	DmdLbrdIdTranslator    _idTrans;         // ID section of the above
private:
	Core::InstrumentId _lbrdId;

private: // Disallow copies of any kind.
	LoadBoard(const LoadBoard&);
	LoadBoard &operator=(const LoadBoard&);

}; // end class LoadBoard

} // end namespace Diamond
} // end namespace LTXC 
