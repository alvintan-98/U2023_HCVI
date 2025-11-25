/*************************************************************************\
 * (c) Copyright 2019-2020, Cohu Inc.                                      *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
 *   by Cohu, you have no license to use or exploit this program, and all  *
 *   use, disclosure, and/or reproduction is prohibited unless authorized  *
 *   in writing by an officer of Cohu.                                     *
 *   All Rights Reserved.                                                  *
\*************************************************************************/

#include "HPRF_DI_RfEnc.h" // Assure can compile standalone.
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/InstrumentTable.h"
#include "HPRF_DI_BusSM.h"
#include "support_lib/hprf/config/ThorCalData.h"
#include <iomanip> 

using namespace LTXC;
using HPRF_DI::HPRF_DI_Enc;

//------------------------------------------------------------------------------
namespace {
    Core::InstrumentId dfltId("LTX","THOR_ENC","00","979-1787");
};

//--------------------------------------------------------------------------
HPRF_DI_Enc::HPRF_DI_Enc(Core::InstrumentInfo &iInfo, const std::string &name, Core::I2C_Bus &idI2c, Core::RegisterBus& regBus):
    InstrumentModule(iInfo, name),
    _eep(iInfo, name, idI2c, 0, 2048, Core::I2C_Bus::S400k),
    _idEp(new Core::EepromSection(_eep, "EncId", 0, 256), dfltId), // Addr/Size must match XseriesLbrdId info.  This is accessed by SYS.xxDUTBoardInfo using the Xseries interface.
    _encI2c(idI2c),
    _regBus(regBus),
    _encCpld(iInfo, std::string("EncCpld")+name.back())
{
    _idEp.registerId(_modId);
    registerFpga(_encCpld);
}

HPRF_DI_Enc::~HPRF_DI_Enc()
{
}

bool HPRF_DI_Enc::isAlive(Core::HWContext &hwc, std::ostream *str) const
{
    bool alive(hwc.isSimMode() || _eep.isAvailable(hwc));
    if (str) *str << getStateString(alive);
    return alive;
}

Core::Eeprom *HPRF_DI_Enc::findEeprom(const std::string &name, std::string *nameList)
{
    Cosmos::Token tok(name.c_str());
    if (tok == "Id") return &_eep;
    if (nameList && name.empty()) *nameList = "Id";
    return 0; 
}

void HPRF_DI_Enc::configFinalize(Core::HWContext &hwc, Core::InstrumentConfig::ConfigMode cmode)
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

void HPRF_DI_Enc::hwProbe(Core::HWContext &hwc)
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
        if (_state < Configured) 
            _state = Configured; // Set our state to configured, we detected an eeprom.
    } 
    else _state = NonExistent; // Our enclosure does not exist so do not show in config.
}

void HPRF_DI_Enc::selfInit(Core::HWContext &hwc)
{
    if (!isConfigured())
        return;

    if (DutBus::isBusLockedOut()) return;

    if (_state >= Configured) {
        // Make sure the cal data object gets constructed before cal expired
        // checking occurs.           
        try { // catch the exception in case of bad calData reference and output the error message
            if (isAlive(hwc)) {
                std::string hprfSerial(getInstrInfo().getId().serialNum());  // hprf serial num
                std::string encSerial(findIdEeprom()->getId().serialNum());  // enc serial num
                std::string modName = getName();
                std::string encNum(""); // enc num
                std::size_t thorEncPos = modName.find("HPRFEnc");
                if (thorEncPos != std::string::npos) {
                    encNum = modName.substr(modName.length()-1, modName.length());
                }
                std::string calFileName("ThorCalibration/" + hprfSerial + "_" + encSerial + "_SITE_" + encNum);
                ThorCalData &caldata(ThorCalData::reference(getInstrInfo(), hprfSerial, encSerial, std::stoi(encNum), Core::InstrCal::READONLY_CAL));
                (void)caldata; // to avoid unused variable warning/error
            }
        }
        catch (Cosmos::BaseException &exc) {
            std::cout<<std::endl
                <<"**** Warning: Failed to reference calData."<<std::endl
                <<" Instrument="<<getInstrInfo().getName()
                <<" Slot="<<getInstrInfo().getSlotId()
                <<", error:"<<exc.getErrorData().getDetail()
                <<std::endl;
        }
        Cosmos::BaseException::clearException();
    }

    return;
}
