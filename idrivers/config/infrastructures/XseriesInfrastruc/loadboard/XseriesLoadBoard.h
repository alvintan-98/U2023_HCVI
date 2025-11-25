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
 *  Generic Xseries LoadBoard driver
 *
*/
#include "instrument_generic/i2c/I2cEepromT0.h"
#include "LBEepSec.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "config/infrastructures/XseriesInfrastruc/databus/XseriesIdTranslator.h"

namespace LTXC {
namespace Xseries {

class LoadBoard : public CommonSys::LoadBoard {
public:
	LoadBoard(const Core::InstrumentId&, CommonSys::LoadBoard::HwInterface&, Core::I2C_Bus &i2c, int eeSize);
	~LoadBoard();

	Core::IdEeprom *findIdEeprom() { return &_idTrans; }

	const std::string &getFactoryName() const;
	Core::Eeprom &getUserData() { return _userData; }

	void initialize(LTXC::Core::HWContext&);
	void hwProbe(Core::HWContext&);

	void fullReset(LTXC::Core::HWContext&);
	void fastReset(LTXC::Core::HWContext&);

private:
	Core::I2C_Bus          &_i2c;         // Could be either main or aux
	unsigned int            _i2cEepAddr;  // always 0
	Core::I2C_EepromT0      _i2cEep;      // 24LC08 or 24LC16
	XseriesIdTranslator     _idTrans;
	Core::InstrumentId      _lbrdId;

	Xseries::LBEepUserSec   _userData;

	// Disallow copies of any kind.
	LoadBoard(const LoadBoard&);
	LoadBoard &operator=(const LoadBoard&);

}; // end class LoadBoard

} // end namespace Xseries
} // end namespace LTXC
