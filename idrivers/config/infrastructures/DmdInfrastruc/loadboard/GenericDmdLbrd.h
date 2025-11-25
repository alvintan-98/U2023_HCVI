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
 *  Generic Diamond LoadBoard driver
 *
*/
#include "instrument_generic/i2c/I2cEepromAuto.h"
#include "LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
#include "core/instrument_generic/generic/InstrumentBusSM.h"
#include "core/instrument_generic/generic/IdEeprom.h"
#include "core/instrument_generic/spi/SpiBus.h"
#include "core/instrument_generic/eeprom/Eeprom.h"
#include "core/instrument_generic/generic/Instrument.h"
#include "cosmos/cosmlib/silo/SiloFactoryInterface.h"
#include "core/instrument_generic/testsupport/TestHydrant.h"

namespace LTXC {
namespace Diamond {

class GenericDmdLbrd : public CommonSys::LoadBoard {
public:
	GenericDmdLbrd(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&);
	~GenericDmdLbrd();

	const std::string &getFactoryName() const;
	Core::Eeprom &getUserData() { return _userData; }

	void hwProbe(Core::HWContext &);
	void initialize(LTXC::Core::HWContext&);
	void fullReset(LTXC::Core::HWContext&);
	void fastReset(LTXC::Core::HWContext&);

private:
	Core::I2C_EepromAuto    _brdEep;
	DmdLbrdIdTranslator     _idTrans;
	Core::InstrumentId      _lbrdId;
	Diamond::LBEepUserSec   _userData;
	Diamond::LBEepCalSec    _calData;
	Diamond::LBEepHistSec   _histData;

	// Disallow copies of any kind.
	GenericDmdLbrd(const GenericDmdLbrd&);
	GenericDmdLbrd &operator=(const GenericDmdLbrd&);
};

} // end namespace Diamond
} // end namespace LTXC
