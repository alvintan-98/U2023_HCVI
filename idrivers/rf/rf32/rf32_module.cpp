//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// rf32_module.cpp
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// 2009-11-10 jfulco 
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// unison
#include "rf32_module.h" // First include to assure can compile standalone.
#include "rf32.h"
#include "rf32_brick.h"
#include "support_lib/rf_config/RFConfigManager.h"
#include <math.h>

using namespace LTXC;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// CONSTANTS
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// register address
static const unsigned short RF32_REG_MOD_REV_RESET   = 0x01;
static const unsigned short RF32_REG_MOD_FLASH       = 0x02;
static const unsigned short RF32_REG_MOD_FLASH_DATA  = 0x03;
static const unsigned short RF32_REG_MOD_FLASH_READ  = 0x04;
static const unsigned short RF32_REG_MOD_ATTENUATOR  = 0x05;
static const unsigned short RF32_REG_MOD_POWER       = 0x08;
static const unsigned short RF32_REG_MOD_ADC         = 0x09;
static const unsigned short RF32_REG_MOD_ADC_DATA    = 0x0A;

// # of DSAs
static const unsigned short RF32_MODULE_DSAS = 8;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// REFERENCES
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// delay manager object pointer
extern UTL_DELAY_MANAGER* RF32DM;

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MODULE
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MODULE::RF32_MODULE()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
RF32_MODULE::RF32_MODULE(Xseries::RF_BrickModule &cfgMod, RF_BRICK brick, RF_MODULE module) : 
    RFSystem::MsbModule(cfgMod, cfgMod.getModNum()+1), Brick(brick), Module(module), Revision(0)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MODULE[%d%d]::RF32_MODULE(brick=%d, module=%d, index=%d)",
                                  GetBrick(), getModuleId(), GetBrick(), GetModule(), getModuleId());
  // clear DSAs
  for (short index = 1 ; index <= RF32_MODULE_DSAS ; index++)
    DSA[index-1] = RF32_DSA_MAX_ATTENUATION;
}

void RF32_MODULE::Dump()
{
    dump(Core::HWContext::getCurrentThreadHWContext(), std::cout);
}

void RF32_MODULE::Reset(bool full)
{
    reset(Core::HWContext::getCurrentThreadHWContext(), full);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MODULE::Reset()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MODULE::reset(Core::HWContext&, bool full)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MODULE[%d%d]::Reset(full=%c)", Brick, getModuleId(), full ? 'T' : 'F');

	// save CPLD revision
	Revision = ReadReg16(RF32_REG_MOD_REV_RESET, 0) & 0x00FF;
	if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "  REVISION=%d\n", Revision);

    // Powerup handled in config driver.
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MODULE::SetDSA()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MODULE::SetDSA(const unsigned short bits, const double dsa, bool roundDSA)
{
  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_HARDWARE, "RF32_MODULE[%d%d]::SetDSA(bits=%04X, dsa=%f)", Brick, getModuleId(), bits, dsa);

	// check dsa value
	if (dsa < 0.0 || dsa > 31.75)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid DSA value", UTL_VOID, NO_SITES, "Brick", IntS(Brick), "Module", IntS(getModuleId()), "DSA", IntS(bits), "Value", FloatS(dsa), __FILE__, __LINE__);
		return;
	}

  // program DSA(s)
   if(roundDSA)
        WriteReg16(RF32_REG_MOD_ATTENUATOR, bits | (unsigned short)round(dsa * 4.0));
   else
  WriteReg16(RF32_REG_MOD_ATTENUATOR, bits | (unsigned short)(dsa * 4.0));


  // post delay
  RF32DM->QueueSystemDelay ( RF32_DELAY_NON_GENERATOR_EVENT );  // 1ms

  // save to local cache
  for (short index = 1 ; index <= RF32_MODULE_DSAS ; index++)
  {
    if (bits & RF32_BIT_DSA(index))
    {
        if(roundDSA)
            DSA[index-1] = (double)((unsigned short)round(dsa * 4.0)) / 4.0;
        else
      DSA[index-1] = (double)((unsigned short)(dsa * 4.0)) / 4.0;
}
  }
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MODULE::WriteReg16()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
void RF32_MODULE::WriteReg16(const unsigned short address, const unsigned short value)
{
  unsigned char type[] = {'M', 'P', 'T'};

  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());
  reg.setRegisterBus(getConfigMod().getRegisterBus());
  reg.setOffs(getConfigMod().getRegOffset());
  reg.write(address, value);

  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_REGISTERS, "B%d:%c%d W %04X=%04X\n", Brick, type[GetType()], Module, (int)address, (int)value);
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MODULE::ReadReg16()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
unsigned short RF32_MODULE::ReadReg16(const unsigned short address, const unsigned short sim_value)
{
  unsigned char type[] = {'M', 'P', 'T'};

  unsigned short value = sim_value;   // assume simulator value
  if (!using_sim) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      reg.setRegisterBus(getConfigMod().getRegisterBus());
      reg.setOffs(getConfigMod().getRegOffset());
      value = reg.read(address);
  }

  // debug
  if (RF32DebugActive) RF32_DEBUG(RF_DEBUG_REGISTERS, "B%d:%c%d R %04X=%04X\n", Brick, type[GetType()], Module, (int)address, (int)value);

  // return value
  return value;
}

//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// RF32_MODULE::ReadVersion()
//-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
std::string RF32_MODULE::ReadVersion()
{
    return getConfigMod().getId().variationId();
}

