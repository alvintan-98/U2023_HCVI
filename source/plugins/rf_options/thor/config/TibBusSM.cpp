/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "TibBusSM.h" // Assure can compile standalone.
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include <iomanip>

using namespace LTXC;
using TIB::TibBusSM;
using Xseries::LBEepIdSec;
using Xseries::LBEepScratchSec;
using Xseries::LBEepUserSec;

//----------------------------------------------------------------------
TibBusSM::TibBusSM(const Core::InstrumentInfo &iInfo, CommonSys::LoadBoard::HwInterface &hwIf, const TibType tibType):
    InstrumentBusSM(iInfo, "TibBusSM"),
    _testheadIf(hwIf), _oviS2Bus(0), _oviS3Bus(0), _eLink(iInfo),
    _brdIdEep(iInfo, "TIBId", hwIf.idI2c(), 0, 2048, Core::I2C_Bus::S400k),
    _idTranslator(new LBEepIdSec(_brdIdEep, 0), iInfo.getId()),
    _scratchData(_brdIdEep, 0),
    _userData(_brdIdEep, 0),
    _encBus1 (hwIf, 0x01, "EncBus1"),
    _encBus2 (hwIf, 0x02, "EncBus2"),
    _encBus3 (hwIf, 0x04, "EncBus3"),
    _encBus4 (hwIf, 0x08, "EncBus4"),
    _encBus5 (hwIf, 0x10, "EncBus5"),
    _encBus6 (hwIf, 0x20, "EncBus6"),
    _encBus7 (hwIf, 0x40, "EncBus7"),
    _encBus8 (hwIf, 0x80, "EncBus8"),
    _encBCastBus(hwIf, 0xff, "EncBCastBus"),
    // Register buss's for proper handling with SIM_TRACE
    _thorBus1 (_encBus1.registerToBusManager()),
    _thorBus2 (_encBus2.registerToBusManager()),
    _thorBus3 (_encBus3.registerToBusManager()),
    _thorBus4 (_encBus4.registerToBusManager()),
    _thorBus5 (_encBus5.registerToBusManager()),
    _thorBus6 (_encBus6.registerToBusManager()),
    _thorBus7 (_encBus7.registerToBusManager()),
    _thorBus8 (_encBus8.registerToBusManager()),
    _thorBCast(_encBCastBus.registerToBusManager()),
    // I2cBuss's
    _thorI2c1 (hwIf, 0x20, "EncI2c1", _thorBCast),
    _thorI2c2 (hwIf, 0x21, "EncI2c2", _thorBCast),
    _thorI2c3 (hwIf, 0x22, "EncI2c3", _thorBCast),
    _thorI2c4 (hwIf, 0x23, "EncI2c4", _thorBCast),
    _thorI2c5 (hwIf, 0x24, "EncI2c5", _thorBCast),
    _thorI2c6 (hwIf, 0x25, "EncI2c6", _thorBCast),
    _thorI2c7 (hwIf, 0x26, "EncI2c7", _thorBCast),
    _thorI2c8 (hwIf, 0x27, "EncI2c8", _thorBCast),
    _tibType (tibType)
{
    // Register all the buss's for generic access (python, ...)
    registerRegBus(_thorBCast);
    registerRegBus(_thorBus1);
    registerRegBus(_thorBus2);
    registerRegBus(_thorBus3);
    registerRegBus(_thorBus4);
    if (_tibType == TIB2) {
        registerRegBus(_thorBus5);
        registerRegBus(_thorBus6);
        registerRegBus(_thorBus7);
        registerRegBus(_thorBus8);
    }
    registerRegBus(hwIf.regBus()); // Register primary input bus also.

    registerI2cBus(hwIf.idI2c()); // Register our Id I2C bus.
    registerI2cBus(_thorI2c1);
    registerI2cBus(_thorI2c2);
    registerI2cBus(_thorI2c3);
    registerI2cBus(_thorI2c4);
    if (_tibType == TIB2) {
        registerI2cBus(_thorI2c5);
        registerI2cBus(_thorI2c6);
        registerI2cBus(_thorI2c7);
        registerI2cBus(_thorI2c8);
    }
}

TibBusSM::~TibBusSM()
{
    // intentionally left blank
}

//----------------------------------------------------------------------
Core::RegisterBus &TibBusSM::getTibBus(int id)
{
    switch(id) {
    case EncBCastBus: return _thorBCast;
    case EncBus1: return _thorBus1;
    case EncBus2: return _thorBus2;
    case EncBus3: return _thorBus3;
    case EncBus4: return _thorBus4;
    case EncBus5: if (_tibType == TIB2) return _thorBus5;
    case EncBus6: if (_tibType == TIB2) return _thorBus6;
    case EncBus7: if (_tibType == TIB2) return _thorBus7;
    case EncBus8: if (_tibType == TIB2) return _thorBus8;
    default: return Core::RegisterBus::getNullBus();
    }
}

Core::I2C_Bus &TibBusSM::getTibI2c( int id)
{
    switch(id) {
    case EncBus1:  return _thorI2c1;
    case EncBus2:  return _thorI2c2;
    case EncBus3:  return _thorI2c3;
    case EncBus4:  return _thorI2c4;
    case EncBus5:  if (_tibType == TIB2) return _thorI2c5;
    case EncBus6:  if (_tibType == TIB2) return _thorI2c6;
    case EncBus7:  if (_tibType == TIB2) return _thorI2c7;
    case EncBus8:  if (_tibType == TIB2) return _thorI2c8;
    default: return Core::I2C_Bus::getNullBus();
    }
}

Core::Eeprom *TibBusSM::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_brdIdEep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0; 
}

bool TibBusSM::validId(Core::HWContext &hwc)
{ 
    if (hwc.isSimMode()) return true;
    if (_state == NonExistent) return false; // Nonexistent cannot be brought back to life.
    if (!isAlive(hwc)) {
        _state = ConfigError;
        return false;
    }
    _state = IsAlive;
    return _brdIdEep.isAvailable(hwc);
}

bool TibBusSM::isAlive(Core::HWContext &hwc, std::ostream *str) const // must provide
{
    if (hwc.isSimMode()) return true;
    if ((_state == ConfigError) && !_oviS2Bus) {
        if (str) *str << "Missing Slot2 OVI";
        return false;
    }
    if ((_state == ConfigError) && !_oviS3Bus && _tibType == TIB2) {
        if (str) *str << "Missing Slot3 OVI";
        return false;
    }
    if (str) *str << getStateString(true);
    return true; // If we have power we are alive.
}

void TibBusSM::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode)
{
    if (_state != Configured) return; // Do not redo if not existent first time.
    if (!_oviS2Bus) busInit();
    if ((_oviS2Bus != 0) && isAlive(hwc)) {
        _state = IsAlive;
        if (hwc.isSimMode() || _brdIdEep.isAvailable(hwc))
            return;
    }
    _state = ConfigError;
}

bool TibBusSM::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    // intentionally left blank
    return false;
}

void TibBusSM::busInit()
{
    getInstrInfo().getInstr().registerEeprom(_scratchData);
    getInstrInfo().getInstr().registerEeprom(_userData);
    if (!_oviS2Bus) {
        Core::Instrument *ovi(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(2));
        if (ovi)
            _oviS2Bus = ovi->getBus().findRegisterBus("BigBus");
        if (_tibType == TIB2) {
            ovi = Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(3);
            if (ovi) _oviS3Bus = ovi->getBus().findRegisterBus("BigBus");
        }
        if (_oviS2Bus) 
            TibDutBus::setOviBus(*_oviS2Bus, _oviS3Bus);
        _state = Configured;
    }
}

void TibBusSM::initBus(Cosmos::BitMask const &rMsk)
{
    // intentionally left blank
}

void TibBusSM::selfInit(Core::HWContext &hwc) 
{
    if (!isConfigured()) return;
}

Core::RegisterBus &TibBusSM::getAssignedRegBus(int)
{
    return Core::RegisterBus::getNullBus(); // we do not have resources YET.. so return null bus for now.
}

Core::InstrumentHistory &TibBusSM::instrHistory()
{
    return Core::InstrumentHistory::getNullHistory();
}

Core::Eeprom &TibBusSM::calDataStore()
{
    return Core::Eeprom::getNullEeprom();
}
