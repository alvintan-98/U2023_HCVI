//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// raven_module.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#include "raven_module.h" // First include to assure can compile standalone.
#include "raven_debug.h"
#include "raven.h"

#include "registers/RAVENBrick.h"

using namespace UTL;
using namespace LTXC;
using namespace RAVEN;

namespace {
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RAVEN_MODULE::RAVEN_MODULE(Xseries::RF_BrickModule &cfgMod, RF_BRICK brick, RF_MODULE module) : 
    RFSystem::MsbModule(cfgMod, cfgMod.getModNum()+1), Brick(brick), Module(module), Revision(0)
{
    // debug
    if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_MODULE[%d%d]::RAVEN_MODULE(brick=%d, module=%d, index=%d)",
                                      GetBrick(), getModuleId(), GetBrick(), GetModule(), getModuleId());

    memset(DSA, 0, sizeof(DSA)); // Zero out the DSA memory.
}

void RAVEN_MODULE::Dump()
{
    dump(Core::HWContext::getCurrentThreadHWContext(), std::cout);
}

void RAVEN_MODULE::Reset(bool full)
{
    reset(Core::HWContext::getCurrentThreadHWContext(), full);
}

void RAVEN_MODULE::reset(Core::HWContext&, bool full)
{
    // debug
    if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_MODULE[%d%d]::Reset(full=%c)", Brick, getModuleId(), full ? 'T' : 'F');

	// save CPLD revision
    using namespace LTXC::RAVEN_BRICK::MOD_ONLY::RF;
	Revision = ReadReg16(REV_RESET, 0) & 0x00FF;
	if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_HARDWARE, "  REVISION=%d\n", Revision);

    // Powerup handled in config driver.
}

//-------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MODULE::SetDigitalPotentiometer(unsigned potentiometer, unsigned channel, unsigned char value)
{
	// debug
    if (RAVENDebugActive) 
        RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_MODULE[%d%d]::SetDigitalPotentiometer(potentiometer=%d, channel=%d, value=%d)\n",
                    GetBrick(), getModuleId(), potentiometer, channel, value);

    using namespace LTXC::RAVEN_BRICK::MOD_ANY::RF;
	// program digital potentiometer
	WriteReg16(potentiometer == 1 ? DIGIPOT0 : DIGIPOT1, (channel == 1 ? 0 : DIGIPOT0_DP0_RDACBIT) | value);

	// post delay
    RAVENDM->QueueSystemDelay ( RAVEN_DELAY_NON_GENERATOR_EVENT );  // 1ms
}

//-------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MODULE::SetDSA(unsigned short bits, double dsa)
{
    // debug
    if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_HARDWARE, "RAVEN_MODULE[%d%d]::SetDSA(bits=%04X, dsa=%f)", Brick, getModuleId(), bits, dsa);

	// check dsa value
	if (dsa < 0.0 || dsa > 31.75) {
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA value", UTL_VOID, NO_SITES, "Brick", IntS(Brick), "Module", IntS(getModuleId()), "DSA", IntS(bits), "Value", FloatS(dsa), __FILE__, __LINE__);
		return;
	}

    // program DSA(s)
    using namespace LTXC::RAVEN_BRICK::MOD_ONLY;
    WriteReg16(RF::ATTEN, bits | (unsigned short)(dsa * 4.0));

    // post delay
    RAVENDM->QueueSystemDelay ( RAVEN_DELAY_NON_GENERATOR_EVENT );  // 1ms
    for(int i(0); i < 8; i++)
        if (bits & (RF::ATTEN_ATEN1_LE<<i))
            DSA[i] = (double)((unsigned short)(dsa * 4.0)) / 4.0;
}

double RAVEN_MODULE::GetDSA(unsigned short index) const
{
    return (index > 0 && index <= 8) ? DSA[index-1] : 0;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RAVEN_MODULE::WriteReg16(const unsigned short address, const unsigned short value)
{
    unsigned char type[] = {'M', 'L', 'P', 'T'};

    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    reg.setRegisterBus(getConfigMod().getRegisterBus());
    reg.setOffs(getConfigMod().getRegOffset());
    reg.write(address, value);

    // debug
    if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_REGISTERS, "B%d:%c%d W %04X=%04X\n", Brick, type[GetType()], Module, (int)address, (int)value);
}

unsigned short RAVEN_MODULE::ReadReg16(const unsigned short address, const unsigned short sim_value)
{
    unsigned char type[] = {'M', 'L', 'P', 'T'};

    unsigned short value = sim_value;   // assume simulator value
    if (!using_sim) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        reg.setRegisterBus(getConfigMod().getRegisterBus());
        reg.setOffs(getConfigMod().getRegOffset());
        value = reg.read(address);
    }

    // debug
    if (RAVENDebugActive) RAVEN_DEBUG(RF_DEBUG_REGISTERS, "B%d:%c%d R %04X=%04X\n", Brick, type[GetType()], Module, (int)address, (int)value);

    // return value
    return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
