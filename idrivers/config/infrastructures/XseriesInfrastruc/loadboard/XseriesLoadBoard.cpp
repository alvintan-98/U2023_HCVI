/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "XseriesLoadBoard.h" // Assure can compile standalone.
#include "StackupAdapter.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using Xseries::LoadBoard;

using Xseries::LBEepSec;
using Xseries::LBEepIdSec;
using Xseries::LBEepScratchSec;
using Xseries::LBEepUserSec;
using Xseries::LBEepHistSec;
using Xseries::LBEepCalSec;

//-----------------------------------------------------------------------------
namespace {
    const Core::InstrumentId XseriesLbrdId("LTXC","XseriesLoadBoard","00.AA");

	int debug_enable(0);
	void enable_debug() {
		static char *env = getenv("LTXC_DEBUG_GENERICLOADBOARD");
		if (env) {
			debug_enable = atoi(env);
		}
	}
}

//-----------------------------------------------------------------------------
// If the eeprom is 2048 bytes, we know it is a 24LC16, and it is the only eeprom,
// because it responds to all external addresses (0xA0,0xA2..0xAE).
// If there is a gap in the external addresses (e.g. 0xA4 is missing),
// all addresses after the gap (e.g. 0xA6 and up) are I2C_EepromT1's (2-byte address).
// 
LoadBoard::LoadBoard(const Core::InstrumentId &brdId, CommonSys::LoadBoard::HwInterface &hwIf, Core::I2C_Bus &i2c, int eeSize)
    : CommonSys::LoadBoard(brdId, hwIf)
	, _i2c(i2c)
	, _i2cEepAddr(0)
    , _i2cEep(_instrInfo, "LbrdEep", _i2c, _i2cEepAddr, eeSize, Core::I2C_Bus::S100k)
    , _idTrans(new LBEepIdSec(_i2cEep, _i2cEepAddr), brdId)
    , _userData(_i2cEep, _i2cEepAddr)
{
	enable_debug();
    _idTrans.registerId(_lbrdId);

    registerCore(_myBus, _idTrans, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());
	if (eeSize > 0) {
		_myBus.registerEeprom(_i2cEep); // Register the raw eeprom.
		Core::Eeprom *d1(new LBEepScratchSec(_i2cEep, _i2cEepAddr));
		if (d1->getSize() > 0) registerEeprom(*d1);
		else delete d1;

		if (_userData.getSize() > 0) registerEeprom(_userData);
	}
	_myBus.finalizeConstruction(hwIf);
}

//-----------------------------------------------------------------------------
// Destructor
LoadBoard::~LoadBoard()
{
}

//-----------------------------------------------------------------------------
// getFactoryName()
const std::string &LoadBoard::getFactoryName() const
{
    return XseriesLbrdId.getSystemDriverName();
}

//-----------------------------------------------------------------------------
void LoadBoard::initialize (Core::HWContext &hwc) 
{
	Instrument::initSerial(hwc);
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// fullReset(Core::HWContext &hwc) 
void LoadBoard::fullReset(Core::HWContext &hwc) 
{
	Instrument::resetSerial(hwc);
}

//-----------------------------------------------------------------------------
// fastReset(Core::HWContext &hwc) 
void LoadBoard::fastReset(Core::HWContext &hwc) 
{
}

//-----------------------------------------------------------------------------
// hwProbe(Core::HWContext &hwc) 
void LoadBoard::hwProbe(Core::HWContext &hwc) 
{
	if (debug_enable) {
		std::cout << ". LoadBoard::hwProbe(" << _instrInfo.getId().getFullName() << ")" << std::endl;
	}

	if ( !_instrInfo.getId().getFullName().compare("InvalidOr_BlankEeprom")) {
		// Don't inventory the other eeprom if the first eeprom is blank.
		return;
	}
	
	if (!getModules().empty())
		return; 				// Only do once

	// Check the other i2c port for a generic StackupAdapter

	Core::I2C_Bus *other_i2c = &getHwInterface().idI2c(); // main
	if (other_i2c == &_i2c) {
		other_i2c = &getHwInterface().i2cBus(); // aux
	}

	other_i2c->init(hwc, Core::I2C_Bus::S100k);
	if (other_i2c->hasError(hwc, NULL)) {
		// An error message has already been printed by the LoadBoardHandler
		return;
	}

	int eepAddr = 0;
	std::string name("StackupAdapter");
	name += boost::lexical_cast<std::string>(eepAddr);
	int eeSize(LBEepSec::determineSize(hwc,*other_i2c));
	if (eeSize >= 256) {
		if (debug_enable) std::cout
			<< ".    LoadBoard: Registering module: " << name << std::endl;
		registerModule(*new StackupAdapter(_instrInfo, getHwInterface(), name, *other_i2c, eeSize));
	}

} // end LoadBoard::hwProbe()

//-----------------------------------------------------------------------------
