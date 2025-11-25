#include "UnisonDriver.h"
#include "dev/UTLDigitalSupport.h"

#include "gx1_digital_hwaccess.h"
#include "registers/PHX_GX1.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;

namespace
{
  static const unsigned int TG_PEFMT_FIOE_PAT =     0x00000000;
  static const unsigned int TG_PEFMT_FIOE_OFF =     0x00004000;
  static const unsigned int TG_PEFMT_FIOE_ON =      0x00006000;
  static const unsigned int TG_PEFMT_FDAT_PAT =     0x00000000;
  static const unsigned int TG_PEFMT_FDAT_LO =      0x00000800;
  static const unsigned int TG_PEFMT_FDAT_HI =      0x00000C00;
  static const int RESISTOR_LOAD_COUNT = 4;

  struct RlvRes
  {
      double rlv;
      unsigned int res_bits;
  };

  const double V_RES(DRH_REF_VAL_LSB);
  const double voltageOffsetForZero = -1.4; // from description of reg DRH_REF (STGPAT_FS doc)
  const RlvRes RLV_RES[RESISTOR_LOAD_COUNT] = {
      {680.0,    0x0009},
      {820.0,    0x000A},
      {1000.0,   0x000B},
      {4200.0,   0x000C}
  };
}

void GX_DigitalHwAccess::getDriveState(unsigned int regData,DIGITAL_DRV_STATE & drvState)
{
  if ((regData & TGFMT_I) == TGFMT_I){          // Driver On
    if ((regData & TGFMT_D) == TGFMT_D)
      drvState = DIGITAL_DRV_STATE_HIGH;
    else
      drvState = DIGITAL_DRV_STATE_LOW;
  }    
  else                                          // Driver off
    drvState = DIGITAL_DRV_STATE_OFF;
}

void GX_DigitalHwAccess::setDriveMode(Core::Register &reg,DIGITAL_DRV_MODE drvMode) const
{
  unsigned int TG_PEFMT_val = TG_PEFMT_FIOE_WE | TG_PEFMT_FDAT_WE ;
  switch (drvMode) {
  case DIGITAL_DRV_MODE_PATTERN:
    TG_PEFMT_val |= TG_PEFMT_FIOE_PAT | TG_PEFMT_FDAT_PAT;
    break;
  case DIGITAL_DRV_MODE_LOW:
    TG_PEFMT_val |= TG_PEFMT_FIOE_ON | TG_PEFMT_FDAT_LO;
    break;
  case DIGITAL_DRV_MODE_HIGH:
    TG_PEFMT_val |= TG_PEFMT_FIOE_ON | TG_PEFMT_FDAT_HI;
    break;
  case DIGITAL_DRV_MODE_ON:
    TG_PEFMT_val |= TG_PEFMT_FIOE_WE | TG_PEFMT_FIOE_ON ; // Force Driver On
    break;
  case DIGITAL_DRV_MODE_OFF:
    TG_PEFMT_val |= TG_PEFMT_FIOE_WE | TG_PEFMT_FIOE_OFF;  // Force Driver Off
    break;
  default:
    break;
  }
  reg.write(TG_PEFMT, TG_PEFMT_val);
}

void GX_DigitalHwAccess::getDriveMode(unsigned int regData,DIGITAL_DRV_MODE & drvMode)
{
  if ((regData & TG_PEFMT_FIOE) == TG_PEFMT_FIOE_ON)
  {
    if ( (regData & TG_PEFMT_FDAT) == TG_PEFMT_FDAT_HI)
      drvMode = DIGITAL_DRV_MODE_HIGH;
    else if ((regData & TG_PEFMT_FDAT) == TG_PEFMT_FDAT_LO)
      drvMode = DIGITAL_DRV_MODE_LOW;
    else
      drvMode = DIGITAL_DRV_MODE_ON;
  }
  else if ((regData & TG_PEFMT_FIOE) == TG_PEFMT_FIOE_OFF)
    drvMode = DIGITAL_DRV_MODE_OFF;
  else
    drvMode = DIGITAL_DRV_MODE_PATTERN;
}

void GX_DigitalHwAccess::setLoadMode(Core::Register &reg,DIGITAL_LOAD_MODE loadMode) const
{
  unsigned int TG_MODE_DRV_val = TG_MODE_DRV_TERM_RLOAD_WE | TG_MODE_DRV_TERM_VTT_WE;

  switch (loadMode) {
  case DIGITAL_LD_MODE_VTT:
    reg.write(TG_MODE_DRV, TG_MODE_DRV_val | TG_MODE_DRV_TERM_VTT);
    break;
  case DIGITAL_LD_MODE_OFF:
    reg.write(TG_MODE_DRV, TG_MODE_DRV_val);
    break;
  case DIGITAL_LD_MODE_RLOAD:
    reg.write(TG_MODE_DRV, TG_MODE_DRV_val | TG_MODE_DRV_TERM_RLOAD);
    break;
  default:
    break;
  }
}

void GX_DigitalHwAccess::getLoadMode(unsigned int regData,DIGITAL_LOAD_MODE & loadMode)
{
  if (regData & TG_MODE_DRV_TERM_VTT)
    loadMode = DIGITAL_LD_MODE_VTT;
  else if (regData & TG_MODE_DRV_TERM_RLOAD)
      loadMode = DIGITAL_LD_MODE_RLOAD;
  else
    loadMode = DIGITAL_LD_MODE_OFF;
}


void GX_DigitalHwAccess::setDCLConnect(Core::Register &reg,CONNECT_STATE connectState) const
{
  if (connectState == CONNECT_ON)
    reg.write(DUT_CONNECT, DUT_CONNECT_DCL_CON_WE | DUT_CONNECT_DCL_CON); // DCL Connect
  else
    reg.write(DUT_CONNECT, DUT_CONNECT_DCL_CON_WE); //DCL Disconnect
}

unsigned short GX_DigitalHwAccess::convertVoltToHex(double voltage)
{
  return (((voltage - voltageOffsetForZero)/V_RES) + 0.5);
}

double GX_DigitalHwAccess::convertHexToVolt(unsigned short hex)
{
  return (hex * V_RES) + voltageOffsetForZero;
}

double GX_DigitalHwAccess::getRlvRange(const double rlv) const
{
    for (int i = 0 ; i < RESISTOR_LOAD_COUNT; ++i) {
        if (rlv <=  RLV_RES[i].rlv + std::numeric_limits<double>::epsilon()) {
            return  RLV_RES[i].rlv;
        }
    }
    return RLV_RES[RESISTOR_LOAD_COUNT-1].rlv;
}

unsigned int GX_DigitalHwAccess::convertRlvToBit(const double rlvRange) const
{
    for (int i = 0 ; i < RESISTOR_LOAD_COUNT; ++i)  {
        if (rlvRange == RLV_RES[i].rlv) {
            return  RLV_RES[i].res_bits;
        }
    }
    return 0;
}

unsigned short GX_DigitalHwAccess::convertRlvToHex(const double rlv) const
{
    for (int i = 0 ; i < RESISTOR_LOAD_COUNT; ++i) {
        if (rlv <=  RLV_RES[i].rlv + std::numeric_limits<double>::epsilon()) {
            return  RLV_RES[i].res_bits;
        }
    }
    return RLV_RES[RESISTOR_LOAD_COUNT-1].res_bits;
}
