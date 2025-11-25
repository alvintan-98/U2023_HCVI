/*************************************************************************\
* (c) Copyright 2019-2019, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu. Unless otherwise agreed to in writing  *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "reddragon_module.h" // First include to assure can compile standalone
#include "reddragon.h"
#include "testerbus/manager/TesterBusIf.h"
#include "XDB/Xseries/derived/registers/REDDRAGON_BRICK.h"

using REDDRAGON::REDDRAGON_MODULE;
using namespace LTXC;

namespace {
    const double PA_GAIN_CONTROL_DELAY(500e-6);

}

double REDDRAGON::REDDRAGON_MODULE::SWITCH_DELAY  = 50e-6;
double REDDRAGON::REDDRAGON_MODULE::DSA_DELAY     = 50e-6;
const double REDDRAGON::REDDRAGON_MODULE::DSA_ATTEN_MAX = 31.75;
const double REDDRAGON::REDDRAGON_MODULE::RF_DSA_IGNORE = (double)FloatS(UTL_VOID);

REDDRAGON_MODULE::REDDRAGON_MODULE(Xseries::RF_BrickModule &cfg, RF_MODULE id):
    RFSystem::MsbModule(cfg, cfg.getModNum()+1), _modId(id)
{
    SWITCH_DELAY = REDDRAGON_DRIVER::GetRDDriver()->GetOldDelaysFlag() ? 1e-3 : 50e-6;
    DSA_DELAY = REDDRAGON_DRIVER::GetRDDriver()->GetOldDelaysFlag() ? 1e-3 : 50e-6;
}

REDDRAGON_MODULE::~REDDRAGON_MODULE()
{
}

RF_BRICK REDDRAGON_MODULE::GetBrick() const
{
    RFSystem::HwConfigTable::InstrHelper *iHlpr(RFSystem::HwConfigTable::get().getHelper(getConfigMod().getInstrInfo().getRsrcId()));
    if (iHlpr)
        return (RF_BRICK) iHlpr->getConfigTypeId();

    return RF_BRICK_NONE;
}

RF_MODULE REDDRAGON_MODULE::GetModule() const
{
    return _modId;
}

void REDDRAGON_MODULE::setDigitalPotentiometer(Core::Register &reg, unsigned pot, unsigned chan, unsigned val)
{
    if (REDDRAGONDebugActive) 
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MODULE[%d,%d]::SetDigitalPotentiometer(potentiometer=%d, channel=%d, value=%d)\n", 
                        GetBrick(), getModuleId(), pot, chan, val);
                                  
	// program digital potentiometer
    using namespace REDDRAGON_BRICK::PORT_ONLY::RF; // Using module independent addressing.
    Core::HWContext localHwc; // Use local HWContext so register object is not affected.
    RFSystem::BrickClockContext activateSBC(localHwc, *REDDRAGONHW, 200); // This register needs 200us clock holdoff.
	reg.write(pot == 1 ? DIGIPOT0 : DIGIPOT1, (chan == 1 ? 0 : DIGIPOT0_DP0_RDACBIT) | val);
}

void REDDRAGON_MODULE::doTag(LTXC::Core::HWContext & hwc, int usDelay1, int usDelay2)
{
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());

    reg.read(0);
    hwc.usDelay() |= (usDelay1 > usDelay2? usDelay1 : usDelay2);
}

void REDDRAGON_MODULE::setSingleDSA(Core::Register &reg, unsigned dsaIndex, double dsa)
{
    if (REDDRAGONDebugActive) 
        REDDRAGON_DEBUG(RF_DEBUG_MODULE, "REDDRAGON_MODULE[%d,%d]::SetSingleDSA(DSA_%d, dsa=%f)\n", 
                        GetBrick(), getModuleId(), dsaIndex, dsa);
                             
    //if an ignore value was passed, do not set DSA. This can be a converted FloatS(UTL_VOID) or the use of the constant itself
    if (dsa == RF_DSA_IGNORE)
        return;

    if (dsaIndex < 1 || dsaIndex >= RD_DSA_END) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA index", UTL_VOID, NO_SITES, "Module", IntS(getModuleId()), "DSA", UnsignedS(dsaIndex), "Value", FloatS(dsa), __FILE__, __LINE__);
        return;
    }
    // check dsa value
    if (dsa < 0.0 || dsa > DSA_ATTEN_MAX) {
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA value", UTL_VOID, NO_SITES, "Module", IntS(getModuleId()), "DSA", UnsignedS(dsaIndex), "Value", FloatS(dsa), __FILE__, __LINE__);
        return;
    }

    using namespace REDDRAGON_BRICK::MOD_ONLY::RF; // Using module independent addressing.
    // dsa register lsb = 0.25dB.  regVal = dsa*4.0;
    reg.write(ATTEN, ((ATTEN_ATEN_LE) | 
                      (ATTEN_ATEN_SEL_WE | ((dsaIndex << ATTEN_ATEN_SEL_OFFSET) & ATTEN_ATEN_SEL)) |
                      (ATTEN_ATEN_DAT_WE | ((((int)(dsa * 4.0)) << ATTEN_ATEN_DAT_OFFSET) & ATTEN_ATEN_DAT))));

    _dsaCache[dsaIndex] = ((int)(dsa * 4.0)) / 4.0;
}

double REDDRAGON_MODULE::GetDSA(int id) const
{
    auto itr(_dsaCache.find(id));
    return (itr != _dsaCache.end()) ? itr->second : RF_DSA_IGNORE;
}
