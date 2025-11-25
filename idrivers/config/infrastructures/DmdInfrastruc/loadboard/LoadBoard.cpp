/*************************************************************************\
* (c) Copyright 2010-2012 LTX-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of LTX-Credence.  All Rights Reserved.
\*************************************************************************/
#include "LoadBoard.h" // Assure can build standalone
#include "instrument_generic/generic/InstrumentHistory.h"


using namespace LTXC;
using Diamond::LoadBoard;
using Diamond::LBEepSec;
using Diamond::LBEepIdSec;

//-----------------------------------------------------------------------------
LoadBoard::LoadBoard(const Core::InstrumentId &brdId, HwInterface &hwIf, unsigned int i2cEepAddr, int eeSize):
	CommonSys::LoadBoard(brdId, hwIf),
	_i2cEepAddr(i2cEepAddr),
	_i2cEep(_instrInfo, "lbrdEep", hwIf.idI2c(), _i2cEepAddr, eeSize, Core::I2C_Bus::S100k),
	_i2cEepIdSec(new LBEepIdSec(_i2cEep)),
	_idTrans(_i2cEepIdSec)
{
	_idTrans.registerId(_lbrdId);
	_instrInfo.getInstr().registerEeprom(*_i2cEepIdSec);

	registerCore(_myBus, _idTrans, Core::InstrumentHistory::getNullHistory(), Core::Eeprom::getNullEeprom());

} // end LoadBoard::LoadBoard()

LoadBoard::~LoadBoard() 
{
}

//-----------------------------------------------------------------------------
