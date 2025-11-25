/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "TibRfEnc.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "TibBusSM.h"
#include <iomanip> 

using namespace LTXC;
using TIB::TibRfEnc;

//------------------------------------------------------------------------------
namespace {
    Core::InstrumentId dfltId("LTX","THOR_ENC","00","979-1787");
};

//--------------------------------------------------------------------------
TibRfEnc::TibRfEnc(Core::InstrumentInfo &iInfo, const std::string &name, Core::I2C_Bus &idI2c, Core::RegisterBus& regBus):
    InstrumentModule(iInfo, name),
    _eep(iInfo, name, idI2c, 0, 2048, Core::I2C_Bus::S400k),
    _idEp(new Xseries::LBEepIdSec(_eep, 0), dfltId), 
    _encI2c(idI2c),
    _regBus(regBus),
    _encCpld(iInfo, std::string("EncCpld")+name.back())
{
    _idEp.registerId(_modId);
    registerFpga(_encCpld);
}

TibRfEnc::~TibRfEnc()
{
}

bool TibRfEnc::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(hwc.isSimMode() || _eep.isAvailable(hwc));
    if (str) *str << getStateString(alive);
    return alive;
}

Core::Eeprom *TibRfEnc::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_eep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0; 
}

void TibRfEnc::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
{
    if (_state != Configured) return; // Do not redo if not existent first time.
    if (isAlive(hwc)) {
        _state = IsAlive;
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(_regBus);
        //reset ecbits module so that CPLD design rev can be read back
        reg.write(3,0); //select ecbit module 0
        reg.write(1,1); //issue reset
        reg.waitForTag(reg.getTag(50)); //50 us
        int designRev(reg.read(0));
        setFpgaDesignRev(_encCpld, designRev, designRev);
        if (hwc.isSimMode() || _idEp.updateInstrId(hwc)) return;
    }
    _state = ConfigError;
}

void TibRfEnc::hwProbe(Core::HWContext &hwc)
{
    if (!doesExist()) return;
    bool doEnable(true);
    if (hwc.isSimMode()) {
        int myId(getName().back()-'1');
        int simMask(atoi(getInstrInfo().getId().variationId().c_str()));
        if (simMask != 0) doEnable = simMask & (1<<(myId));
    }
    else {
        doEnable = _eep.isAvailable(hwc); 
    }
    if (isConfigured() || doEnable) {
        if (_state < Configured) 
            _state = Configured; // Set our state to configured, we detected an eeprom.
    } 
    else _state = NonExistent; // Our enclosure does not exist so do not show in config.
}

void TibRfEnc::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured())
        return;

    return;
}
