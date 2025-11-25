/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "HPRF_DI_BusSM.h" // Assure can compile standalone.
#include "config/infrastructures/XseriesInfrastruc/loadboard/LBEepSec.h"
#include "instrument_generic/generic/InstrumentHistory.h"
#include "testerbus/manager/InstrumentTable.h"
#include <iomanip>

using namespace LTXC;
using HPRF_DI::HPRF_DI_BusSM;

//----------------------------------------------------------------------
HPRF_DI_BusSM::HPRF_DI_BusSM(const Core::InstrumentInfo &iInfo):
    InstrumentBusSM(iInfo, "HPRF_DI_BusSM"),
    _testheadIf(0), _oviS2Bus(0), _eLink(iInfo), _cfgHelper(0),
    _shadowIdI2c("ShadowIdI2c"),
    _brdIdEep(iInfo, "InstrId", _shadowIdI2c, 0, 2048, Core::I2C_Bus::S400k),
    _idTranslator(new Xseries::LBEepIdSec(_brdIdEep, 0), iInfo.getId()),
    _mainCpld(iInfo, "MainCpld"),
    _lbrdBus(0x000, "LbrdBus"),  // bit8,9=cbit control :0 = User Space Thor Dock Load Board
    _mainBus(0x100, "MainBus"),  // bits 8,9 = cbit control :1 = CPLD Space  Registers inside the CPLD
    _cbitBus(0x300, "CbitBus"),  // bits8,9=cbit control :3 = Pogo ECBIT Space  HPRF ECBITS Module on Thor Dock Pogo Board
    _encBus1 (0x201, "EncBus1"), // bits 8,9 = cbit control :2 = Thor space. bits0..7 = thor enc slot
    _encBus2 (0x202, "EncBus2"),
    _encBus3 (0x204, "EncBus3"),
    _encBus4 (0x208, "EncBus4"),
    _encBus5 (0x210, "EncBus5"),
    _encBus6 (0x220, "EncBus6"),
    _encBus7 (0x240, "EncBus7"),
    _encBus8 (0x280, "EncBus8"),
    _encBCastBus(0x2ff, "EncBCastBus"),
    // Register buss's for proper handling with SIM_TRACE
    _regLbrdBus (_lbrdBus.registerToBusManager()),
    _regCbitBus (_cbitBus.registerToBusManager()),
    _regMainBus (_mainBus.registerToBusManager()),
    _regEncBus1 (_encBus1.registerToBusManager()),
    _regEncBus2 (_encBus2.registerToBusManager()),
    _regEncBus3 (_encBus3.registerToBusManager()),
    _regEncBus4 (_encBus4.registerToBusManager()),
    _regEncBus5 (_encBus5.registerToBusManager()),
    _regEncBus6 (_encBus6.registerToBusManager()),
    _regEncBus7 (_encBus7.registerToBusManager()),
    _regEncBus8 (_encBus8.registerToBusManager()),
    _regEncBCastBus(_encBCastBus.registerToBusManager()),
    // I2cBuss's
    _lbrdIdI2c(0x18, "IdI2c",  _regMainBus),
    _lbrdI2c  (0x00, "UserI2c", _regMainBus),
    _pogoBrdId(0x08, "PogoBrdId", _regMainBus),
    _pogoI2cBus1(0x10, "PogoI2c1", _regMainBus),
    _pogoI2cBus2(0x11, "PogoI2c2", _regMainBus),
    _pogoI2cBus3(0x12, "PogoI2c3", _regMainBus),
    _pogoI2cBus4(0x13, "PogoI2c4", _regMainBus),
    _pogoI2cBus5(0x14, "PogoI2c5", _regMainBus),
    _pogoI2cBus6(0x15, "PogoI2c6", _regMainBus),
    _pogoI2cBus7(0x16, "PogoI2c7", _regMainBus),
    _pogoI2cBus8(0x17, "PogoI2c8", _regMainBus),
    _encI2cBus1 (0x20, "EncI2c1", _regMainBus),
    _encI2cBus2 (0x21, "EncI2c2", _regMainBus),
    _encI2cBus3 (0x22, "EncI2c3", _regMainBus),
    _encI2cBus4 (0x23, "EncI2c4", _regMainBus),
    _encI2cBus5 (0x24, "EncI2c5", _regMainBus),
    _encI2cBus6 (0x25, "EncI2c6", _regMainBus),
    _encI2cBus7 (0x26, "EncI2c7", _regMainBus),
    _encI2cBus8 (0x27, "EncI2c8", _regMainBus)
{
    _cfgHelper = new ConfigHelper(*this);

    registerFpga(_mainCpld); // Register our Fpga to our module.

    // Register all the buss's for generic access (python, ...)
    registerRegBus(_regLbrdBus);
    registerRegBus(_regCbitBus);
    registerRegBus(_regMainBus);
    registerRegBus(_regEncBus1);
    registerRegBus(_regEncBus2);
    registerRegBus(_regEncBus3);
    registerRegBus(_regEncBus4);
    registerRegBus(_regEncBus5);
    registerRegBus(_regEncBus6);
    registerRegBus(_regEncBus7);
    registerRegBus(_regEncBus8);
    registerRegBus(_regEncBCastBus);

    registerI2cBus(_lbrdIdI2c);
    registerI2cBus(_lbrdI2c);
    registerI2cBus(_pogoBrdId);
    registerI2cBus(_pogoI2cBus1);
    registerI2cBus(_pogoI2cBus2);
    registerI2cBus(_pogoI2cBus3);
    registerI2cBus(_pogoI2cBus4);
    registerI2cBus(_pogoI2cBus5);
    registerI2cBus(_pogoI2cBus6);
    registerI2cBus(_pogoI2cBus7);
    registerI2cBus(_pogoI2cBus8);
    registerI2cBus(_encI2cBus1);
    registerI2cBus(_encI2cBus2);
    registerI2cBus(_encI2cBus3);
    registerI2cBus(_encI2cBus4);
    registerI2cBus(_encI2cBus5);
    registerI2cBus(_encI2cBus6);
    registerI2cBus(_encI2cBus7);
    registerI2cBus(_encI2cBus8);
}

HPRF_DI_BusSM::~HPRF_DI_BusSM()
{
}

void HPRF_DI_BusSM::setTestheadIf(CommonSys::LoadBoard::HwInterface &hwIf)
{
    if (!_testheadIf) { // Assure only setup once.
        registerRegBus(hwIf.regBus());
        registerI2cBus(hwIf.idI2c());
        registerI2cBus(hwIf.i2cBus());
        _testheadIf = &hwIf;
        _shadowIdI2c.establishBus(hwIf.idI2c()); // Register idI2c
        I2cBus::establishBus(hwIf.i2cBus()); // Register i2cBus

        Core::Instrument *ovi(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(2));
        if (ovi) _oviS2Bus = ovi->getBus().findRegisterBus("BigBus");
        if (_oviS2Bus)
            DutBus::establishBus(hwIf, *_oviS2Bus, _regMainBus);
    }
}

CommonSys::LoadBoard::HwInterface &HPRF_DI_BusSM::getTestheadIf() const
{
    if (_testheadIf) return *_testheadIf;
    COSMOS_THROW(Cosmos::RuntimeError, "HPRF_DI_Instrument:BusSM:getTestheadIf uninitialized", "");
}

RFDirectDock::PogoBoard::ConfigHelper &HPRF_DI_BusSM::getConfigHelper() const
{
    return *_cfgHelper;
}

//----------------------------------------------------------------------
Core::RegisterBus &HPRF_DI_BusSM::getHPRF_DI_Bus(int id)
{
    switch(id) {
    case EncBus1: return _regEncBus1;
    case EncBus2: return _regEncBus2;
    case EncBus3: return _regEncBus3;
    case EncBus4: return _regEncBus4;
    case EncBus5: return _regEncBus5;
    case EncBus6: return _regEncBus6;
    case EncBus7: return _regEncBus7;
    case EncBus8: return _regEncBus8;
    case EncBCastBus: return _regEncBCastBus;
    case PogoBus: return _regCbitBus;
    case MainBus: return _regMainBus;
    case UserBus: return _regLbrdBus;
    default: return Core::RegisterBus::getNullBus();
    }
}

Core::I2C_Bus &HPRF_DI_BusSM::getHPRF_DI_I2c( int id)
{
    switch(id) {
    case EncBus1:  return _encI2cBus1;
    case EncBus2:  return _encI2cBus2;
    case EncBus3:  return _encI2cBus3;
    case EncBus4:  return _encI2cBus4;
    case EncBus5:  return _encI2cBus5;
    case EncBus6:  return _encI2cBus6;
    case EncBus7:  return _encI2cBus7;
    case EncBus8:  return _encI2cBus8;
    case PogoI2c1: return _pogoI2cBus1;
    case PogoI2c2: return _pogoI2cBus2;
    case PogoI2c3: return _pogoI2cBus3;
    case PogoI2c4: return _pogoI2cBus4;
    case PogoI2c5: return _pogoI2cBus5;
    case PogoI2c6: return _pogoI2cBus6;
    case PogoI2c7: return _pogoI2cBus7;
    case PogoI2c8: return _pogoI2cBus8;
    case UserBus:  return _lbrdI2c;
    case UserId:   return _lbrdIdI2c;
    case PogoBus:  return _pogoBrdId;
    default: return Core::I2C_Bus::getNullBus();
    }
}

Core::Eeprom *HPRF_DI_BusSM::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_brdIdEep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0;
}

bool HPRF_DI_BusSM::validId(Core::HWContext &hwc)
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

bool HPRF_DI_BusSM::isAlive(Core::HWContext &hwc, std::ostream *str) const // must provide
{
    if (hwc.isSimMode()) return true;
    if ((_state == ConfigError) && !_oviS2Bus) {
        if (str) *str << "Missing Slot2 OVI";
        return false;
    }
    if (str) *str << getStateString(true);
    return true; // If we have power we are alive.
}

void HPRF_DI_BusSM::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode)
{
    if (_state != Configured) return; // Do not redo if not existent first time.
    if ((_oviS2Bus != 0) && isAlive(hwc)) {
        _state = IsAlive;
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_regMainBus);
        int designRev(reg.read(0));
        setFpgaDesignRev(_mainCpld, designRev, designRev);
        if (hwc.isSimMode() || _brdIdEep.isAvailable(hwc))
            return;
    }
    _state = ConfigError;
}

bool HPRF_DI_BusSM::checkAndClearStatus(Core::TesterBus::ErrorStatus &estat)
{
    return false;
}

void HPRF_DI_BusSM::busInit()
{
}

void HPRF_DI_BusSM::initBus(Cosmos::BitMask const &rMsk)
{
}

void HPRF_DI_BusSM::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured()) return;

}

//----------------------------------------------------------------------
Core::RegisterBus &HPRF_DI_BusSM::getAssignedRegBus(int rNum)
{
    if (rNum < 256) { // Resource numbers 0-255 indicate instrument slots
        if (_testheadIf) {
            return _testheadIf->regBus();
        }
    }
    // return CBIT bit
    return _regCbitBus;
}

Core::InstrumentHistory &HPRF_DI_BusSM::instrHistory()
{
    return Core::InstrumentHistory::getNullHistory();
}

Core::Eeprom &HPRF_DI_BusSM::calDataStore()
{
    return Core::Eeprom::getNullEeprom();
}

//----------------------------------------------------------------------

HPRF_DI_BusSM::ShadowI2cBus::ShadowI2cBus(const std::string &name):
    I2C_Bus(name), _i2c(&Core::I2C_Bus::getNullBus())
{
}

HPRF_DI_BusSM::ShadowI2cBus::~ShadowI2cBus()
{
}

void HPRF_DI_BusSM::ShadowI2cBus::establishBus(Core::I2C_Bus &ib)
{
    _i2c = &ib;
}

void HPRF_DI_BusSM::ShadowI2cBus::init (Core::HWContext &hwc, Speed s)
{
    _i2c->init(hwc, s);
}

void HPRF_DI_BusSM::ShadowI2cBus::disable(Core::HWContext &hwc)
{
    _i2c->disable(hwc);
}

bool HPRF_DI_BusSM::ShadowI2cBus::hasError(Core::HWContext &hwc, std::string *s)
{
    return _i2c->hasError(hwc, s);
}

bool HPRF_DI_BusSM::ShadowI2cBus::hasCollision(Core::HWContext &hwc)
{
    return _i2c->hasCollision(hwc);
}

bool HPRF_DI_BusSM::ShadowI2cBus::write(Core::HWContext &hwc, const unsigned char dat[], int sz, bool isb, bool isa)
{
    return _i2c->write(hwc, dat, sz, isa, isb);
}

bool HPRF_DI_BusSM::ShadowI2cBus::read (Core::HWContext &hwc, unsigned char dat[], int sz, bool isb, bool isa)
{
    return _i2c->read(hwc, dat, sz, isa, isb);
}

bool HPRF_DI_BusSM::ShadowI2cBus::blockWrite(Core::HWContext &hwc, const unsigned char wcmd[], int wSize, const unsigned char data[], int dSize)
{
    return _i2c->blockWrite(hwc, wcmd, wSize, data, dSize);
}

bool HPRF_DI_BusSM::ShadowI2cBus::blockRead(Core::HWContext &hwc, const unsigned char wcmd[], int wSize, const unsigned char rcmd[], int rSize, unsigned char data[], int dSize) {
    return _i2c->blockRead(hwc, wcmd, wSize, rcmd, rSize, data, dSize);
}

//----------------------------------------------------------------------
HPRF_DI_BusSM::ConfigHelper::ConfigHelper(HPRF_DI_BusSM &p):
    _parent(p) 
{
}

HPRF_DI_BusSM::ConfigHelper::~ConfigHelper()
{
}

bool HPRF_DI_BusSM::ConfigHelper::isDutBusLockedOut()
{
    return DutBus::isBusLockedOut();
}

bool HPRF_DI_BusSM::ConfigHelper::dutBusPowerEnable(Core::HWContext &hwc)
{
    return HPRF_DI::DutBus::powerEnable(hwc);
}

const Core::InstrumentInfo &HPRF_DI_BusSM::ConfigHelper::getInstrInfo()
{
    return _parent.getInstrInfo();
}

CommonSys::LoadBoard::HwInterface &HPRF_DI_BusSM::ConfigHelper::getTestheadIf()
{
    return _parent.getTestheadIf();
}

Core::I2C_Bus &HPRF_DI_BusSM::ConfigHelper::pogoBrdI2c()
{
    return _parent._pogoBrdId;
}

Core::I2C_Bus &HPRF_DI_BusSM::ConfigHelper::lbrdIdI2c()
{
    return _parent._lbrdIdI2c;
}

Core::I2C_Bus &HPRF_DI_BusSM::ConfigHelper::lbrdUserI2c()
{
    return _parent._lbrdI2c;
}

Core::I2C_Bus &HPRF_DI_BusSM::ConfigHelper::lbrdInterceptorI2c(int id)
{
    switch (id & 7) {
    case 0: return _parent._pogoI2cBus1;
    case 1: return _parent._pogoI2cBus2;
    case 2: return _parent._pogoI2cBus3;
    case 3: return _parent._pogoI2cBus4;
    case 4: return _parent._pogoI2cBus5;
    case 5: return _parent._pogoI2cBus6;
    case 6: return _parent._pogoI2cBus7;
    default: return _parent._pogoI2cBus8;
    }
}
                
Core::RegisterBus &HPRF_DI_BusSM::ConfigHelper::lbrdDutBus()
{
    return _parent._regLbrdBus;
}

Core::RegisterBus &HPRF_DI_BusSM::ConfigHelper::pogoBrdBus()
{
    return _parent._regCbitBus;
}

//----------------------------------------------------------------------
