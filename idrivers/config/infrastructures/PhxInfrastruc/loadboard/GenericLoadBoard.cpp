/*************************************************************************\
* (c) Copyright 2010-2012 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "GenericLoadBoard.h" // Assure can compile standalone.
#include "instrument_generic/i2c/I2cDeviceScanner.h"
#include "StackupAdapter.h"

#include <boost/lexical_cast.hpp>

using namespace LTXC;
using CommonSys::LBEepSec;
using Phoenix::GenericLoadBoard;

//-----------------------------------------------------------------------------
namespace {
    const Core::InstrumentId GenericLoadBoardId("LTXC","GenericLoadBoard","01.AA");

	int debug_enable(0);
	void enable_debug() {
		static char *env = getenv("LTXC_DEBUG_GENERICLOADBOARD");
		if (env) {
			debug_enable = atoi(env);
		}
	}
}


//-----------------------------------------------------------------------------
GenericLoadBoard::GenericLoadBoard(const Core::InstrumentId &brdId, LoadBoard::HwInterface &hwIf, int eeSize):
    LoadBoard(brdId, hwIf, /*i2cAddr*/0, eeSize)
{
	enable_debug();
	_myBus.finalizeConstruction(hwIf);
}

//-----------------------------------------------------------------------------
// Destructor
GenericLoadBoard::~GenericLoadBoard()
{
	const InstrModList &mods(getModules());
    for(unsigned int i(0); i < mods.size(); ++i)
		delete mods[i];
}

//-----------------------------------------------------------------------------
// getFactoryName()
const std::string &GenericLoadBoard::getFactoryName() const
{
    return GenericLoadBoardId.getSystemDriverName();
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
// fullReset(Core::HWContext &hwc) 
void GenericLoadBoard::fullReset(Core::HWContext &hwc) 
{
}

//-----------------------------------------------------------------------------
// fastReset(Core::HWContext &hwc) 
void GenericLoadBoard::fastReset(Core::HWContext &hwc) 
{
}

//-----------------------------------------------------------------------------
// hwProbe(Core::HWContext &hwc) 
void GenericLoadBoard::hwProbe(Core::HWContext &hwc) 
{
	// TODO - How does reDetect() work with this "do only once" code?

	if (!getModules().empty())
		return; 				// Only do once
    Cosmos::BitMask scanIds("0xa2, 0xa4, 0xa6, 0xa8, 0xaa, 0xac, 0xae");
    Cosmos::BitMask availIds;
	if (!hwc.isSimMode()) {
		Core::I2C_DeviceScanner(getHwInterface().idI2c()).scan(hwc, scanIds, availIds);
		if (availIds.any()) {
			if (debug_enable) std::cout
				<< "     GenericLoadBoard: found modules at I2C addresses: " << availIds << std::endl;
		} else {
			if (debug_enable) std::cout
				<< "     GenericLoadBoard: No modules found" << std::endl;
		}
	}
    for(Cosmos::BitMask::iterator itr(availIds.begin()); !itr.atEnd(); ++itr) {
		int eeId = ( *itr - 0xa0) / 2; // 1, 2, ... , 7
		std::string name("StackupAdapter");
		name += boost::lexical_cast<std::string>(eeId);
		Core::I2C_EepromT1 eep(_instrInfo, "I2cCap", getHwInterface().idI2c(), eeId, 65536, 32, Core::I2C_Bus::S400k);
		int eeSize(LBEepSec::determineSize(hwc,eep));
		if (debug_enable) std::cout
			<< "     GenericLoadBoard: Registering module: " << name << std::endl;
		registerModule(*new StackupAdapter(_instrInfo, getHwInterface(), name, eeId, eeSize));
    }
}

//-----------------------------------------------------------------------------
