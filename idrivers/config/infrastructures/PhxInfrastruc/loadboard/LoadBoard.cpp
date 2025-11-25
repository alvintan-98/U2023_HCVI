/*************************************************************************\
* (c) Copyright 2010-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

#include "LoadBoard.h" // Assure can build standalone
#include "instrument_generic/generic/InstrumentHistory.h"

using namespace LTXC;
using Phoenix::LoadBoard;
using CommonSys::LBEepSec;
using CommonSys::LBEepIdSec;
using CommonSys::LBEepScratchSec;
using CommonSys::LBEepUserSec;
using CommonSys::LBEepCalSec;
using CommonSys::LBEepHistSec;

namespace {
	std::string makeEepName(int i2cAddr) {
		std::stringstream name;
		name<<"LbrdIdEep"<<i2cAddr;
		return name.str();
	}
}

//-----------------------------------------------------------------------------
LoadBoard::LoadBoard(const Core::InstrumentId &brdId, HwInterface &hwIf, unsigned int i2cEepAddr, int eeSize): 
	CommonSys::LoadBoard(brdId, hwIf),
	_i2cEepAddr(i2cEepAddr),
	_i2cEep(_instrInfo, makeEepName(_i2cEepAddr), hwIf.idI2c(), _i2cEepAddr,
			eeSize, LBEepSec::calcPageSize(eeSize), Core::I2C_Bus::S100k),
	_idEep(new LBEepIdSec(_i2cEep, _i2cEepAddr)),
	_userData(_i2cEep, _i2cEepAddr)
{
	_myBus.registerEeprom(_i2cEep); // Register raw eeprom access to BusModule.
	_idEep.registerId(_lbrdId);
	Core::InstrumentHistory *history(&Core::InstrumentHistory::getNullHistory());
	Core::Eeprom            *calstore(&Core::Eeprom::getNullEeprom());

	LBEepSec *eepSec = new LBEepScratchSec(_i2cEep, _i2cEepAddr);
	if (eepSec->getSize() > 0) {
		_instrInfo.getInstr().registerEeprom(*eepSec);
	}
	else {
		delete eepSec;
	}

	if (_userData.getSize() > 0)
		_instrInfo.getInstr().registerEeprom(_userData);

	eepSec = new LBEepHistSec(_i2cEep, _i2cEepAddr);
	if (eepSec->getSize() > 0) {
		history = new Core::InstrumentHistory(eepSec);
	} else {
		delete eepSec;
	}

	eepSec = new LBEepCalSec(_i2cEep, _i2cEepAddr);
	if (eepSec->getSize() > 0) {
		calstore = eepSec;
	} else {
		delete eepSec;
	}

	registerCore(_myBus, _idEep, *history, *calstore);

} // end LoadBoard::LoadBoard()


/*
LoadBoard::LoadBoard(const Core::InstrumentId &brdId, const std::string &ifname):
	CommonSys::LoadBoard(brdId, ifname)
{
}
*/

LoadBoard::~LoadBoard() 
{
}

//-----------------------------------------------------------------------------
void LoadBoard::initialize (Core::HWContext &hwc) 
{
}

//-----------------------------------------------------------------------------
