/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/
#include "RFDI_Interceptor.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "instrument_generic/generic/Instrument.h"
#include "instrument_generic/i2c/I2cEepromAuto.h"
#include "config/infrastructures/InfrastrucSupport/loadboard/LBEepSec.h"
//#include "RFDockLoadBoard.h"
#include <iomanip> 

using namespace LTXC;
using RFDirectDock::RfInterceptor;

//------------------------------------------------------------------------------
namespace {
};

//--------------------------------------------------------------------------
RfInterceptor::RfInterceptor(Core::InstrumentInfo &iInfo, const std::string &name, Core::I2C_Bus &idI2c):
    InstrumentModule(iInfo, name),
    _eep(iInfo, name, idI2c, 0, 8192), // Expect 24C64.
    _idEp(new CommonSys::LBEepIdSec(_eep, -1)), // This is on the Loadboard but not part of stackup, it is for a specific Interposer.
    _actualEeSize(_eep.getSize()),
    _pogoI2c(idI2c)
{
    _idEp.registerId(_modId);
}

RfInterceptor::~RfInterceptor()
{
}

bool RfInterceptor::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(hwc.isSimMode() || _eep.isAvailable(hwc));
    if (_state == ConfigError && str) {
        if (_actualEeSize < CommonSys::LBEepSec::minCapacity())
            *str << "Invalid Eeprom,size="<<_actualEeSize<<", expect 24C64 or similar, ";
    }
    if (str) *str << getStateString(alive);
    return alive;
}

Core::Eeprom *RfInterceptor::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_eep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0; 
}

void RfInterceptor::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do not redo if not existent first time.
    if (isAlive(hwc)) {
        _state = IsAlive;
        Core::I2C_EepromAuto myEp(getInstrInfo(), getName(), _pogoI2c, /*devId*/0);
        myEp.detect(hwc);
        _actualEeSize = hwc.isSimMode() ? 8192 : myEp.getSize(); // CommonSys::LBEepSec::determineSize(hwc, _eep, true);
        bool goodId(hwc.isSimMode() || _idEp.updateInstrId(hwc)); // Force ID update even if wrong size.
        if (_actualEeSize >= CommonSys::LBEepSec::minCapacity()) {
            // DCV uses this to verify InterceptorI2c access is working to these Pogo's on Loadboard.
            getInstrInfo().getInstr().registerEeprom(*new CommonSys::LBEepScratchSec(_eep, -1));
            // User can use this to store whatever info will fit in this device.
            getInstrInfo().getInstr().registerEeprom(*new CommonSys::LBEepUserSec(_eep, -1, true, _actualEeSize));
            if (goodId) return; // Only keep isAlive state if goodId and goodSize.
        }
    }
    _state = ConfigError; // Bad eeprom or bad ID info.
}

void RfInterceptor::hwProbe(Core::HWContext &hwc)
{
    if (!doesExist()) return;
    bool doEnable(true);
    if (hwc.isSimMode()) {
        int myId(getName().back()-'1');
        int simMask(atoi(getInstrInfo().getId().variationId().c_str()));
        if (simMask != 0) doEnable = simMask & (1<<(myId));
    }
    else doEnable = _eep.isAvailable(hwc); 
    if (isConfigured() || doEnable) {
        if (_state < Configured) _state = Configured; // Set our state to configured, we detected an eeprom or sim required.
        if (getInstrInfo().getInstr().findModule(getName()) == NULL) {
            getInstrInfo().getInstr().registerModule(*this); // And register ourself (if not already done so)
        }
    } 
    else _state = NonExistent; // Let Optional modules become non-existent so they do not show in config.
}
