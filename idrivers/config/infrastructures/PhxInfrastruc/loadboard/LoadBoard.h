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
 *  Base class for Phoenix LoadBoards
 *    (such as GenericLoadBoard, Mainstreet, and D2P_CONVERTER)
 *  
 *  LoadBoards (or classes derived from LoadBoard)
 *  may come and go during the life of a program.
 * 
 *  Includes the LoadBoard Factory Silo used to register 
 *   and create the identified loadboard on the system.
 *
*/
#include "config/infrastructures/InfrastrucSupport/loadboard/LoadBoard.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
#include "instrument_generic/generic/IdEeprom.h"
#include "instrument_generic/i2c/I2cEepromT1.h"

namespace LTXC {
namespace Phoenix {

class LoadBoard : public CommonSys::LoadBoard {
public:

	LoadBoard(const Core::InstrumentId&, HwInterface&, unsigned int stackPos, int eeSize);
	// LoadBoard(const Core::InstrumentId&, const std::string &hwIfName);

	virtual ~LoadBoard();

	Core::Eeprom &getUserData() { return _userData; }
	void initialize(Core::HWContext &hwc);

private:
	int                    _i2cEepAddr; // stackPos (0-7) 
	Core::I2C_EepromT1     _i2cEep;
	Core::IdEeprom         _idEep;
	CommonSys::LBEepUserSec _userData;
	Core::InstrumentId _lbrdId;

private: // Disallow copies of any kind.
	LoadBoard(const LoadBoard&);
	LoadBoard &operator=(const LoadBoard&);

}; // end class LoadBoard

} // end namespace Phoenix
} // end namespace LTXC 
