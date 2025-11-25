// *****************************************************************************
// gx1_digital_pin_modes.cpp
// This is the physical driver for the pin modes syntax of the gx1 digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "gx1_digital.h"
#include "cal_support/GXModesCache.h"
#include "gx1_digital_hwaccess.h"
#include "registers/PHX_GX1.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <string>

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;
using namespace std;

static UTL_PROPERTY_MANAGER* propMgr = NULL;
static GXModesCache *modeCache = NULL;

namespace {
  typedef utl_IRWDataM1DIter<UTL::SV_STRING> utl_IRWStringM1DIter;
  typedef utl_IRDataM1DIter<UTL::SV_STRING> utl_IRStringM1DIter;
}


// *****************************************************************************
//      GX1_DRIVEMODE Property.
//      Description:
//              Set/Get drive mode for the specified digital pins.
//      Supported modes:
//              DIGITAL_DRV_MODE_PATTERN
//              DIGITAL_DRV_MODE_LOW
//              DIGITAL_DRV_MODE_HIGH
//              DIGITAL_DRV_MODE_OFF
// *****************************************************************************
class GX1_DRIVEMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
public:

  GX1_DRIVEMODE(int maxChannels, DIGITAL_DRV_MODE drvMode = DIGITAL_DRV_MODE_PATTERN) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> (DIGITAL_PR_DRVMODE, UTL_PROPERTY_DESCRIPTION(
        UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE ), maxChannels, drvMode)
  {
  }

  void Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalDrvModeM1D& value);
};


void GX1_DRIVEMODE::Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value)
{
  utl_IPinMLIter pinIter;
  utl_IREnumM1DIter valueIter(value, pinIter);
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  
  if (value.GetDataConfig() == SV_SCALAR_S)
  {
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    const DIGITAL_DRV_MODE drvMode(value.GetScalarValue());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);
      GX_DigitalHwAccess().setDriveMode(reg, drvMode);
    }
  }
  else
  {  
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) 
    {
      const Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);// register selected correctly even if this line is committed
      Core::Register &reg(hwc.getRegister());
      reg.setResource(rsrc);
      GX_DigitalHwAccess().setDriveMode(reg, (DIGITAL_DRV_MODE)*valueIter);
    }
  }
}



void GX1_DRIVEMODE::Read(const utl_IPinML& pins, DigitalDrvModeM1D& value)
{
  std::map <int, unsigned> readDrvModeData;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
  {
    for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
    {
      dmabuff.setResource(*rsrciter);
      dmabuff.postRead(TG_PEFMT, readDrvModeData[rsrciter.getIterId()]);
    }
    dmabuff.doDma();
    dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regData = readDrvModeData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    GX_DigitalHwAccess().getDriveMode(regData,(DIGITAL_DRV_MODE&)*valueIter);
  }
}

// *****************************************************************************
//      GX1_CMPMODE Property.
//      Description:
//              Set/Get compare mode for the specified digital pins.
//      Supported modes:
//              DIGITAL_CMP_MODE_PATTERN
//              DIGITAL_CMP_MODE_MASK
// *****************************************************************************
class GX1_CMPMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>
{
public:

  GX1_CMPMODE(int maxChannels, DIGITAL_CMP_MODE cmpMode = DIGITAL_CMP_MODE_PATTERN) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE> (DIGITAL_PR_CMPMODE,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, cmpMode)
  {
    AddConstraint( DIGITAL_CMP_MODE_PATTERN);
    AddConstraint( DIGITAL_CMP_MODE_MASK);
  }
  void Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalCmpModeM1D& value);
};

void GX1_CMPMODE::Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value)
{
  utl_IPinMLIter pinIter;
  utl_IREnumM1DIter valueIter(value, pinIter);
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  
  if (value.GetDataConfig() == SV_SCALAR_S)
  {
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    const DIGITAL_CMP_MODE cmpMode(value.GetScalarValue());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);
      switch (cmpMode) {
       case DIGITAL_CMP_MODE_PATTERN: {
         reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE);
         GX::WFCompilerManager::instance()->UpdateSetCompareMode(*segItr, true);
         break;
       }
       case DIGITAL_CMP_MODE_MASK: {
         reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
         GX::WFCompilerManager::instance()->UpdateSetCompareMode(*segItr, false);
         break;
       }
       default:
         break;
      }
    }
  }
  else
  {  
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) 
    {
      const Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);// register selected correctly even if this line is committed
      Core::Register &reg(hwc.getRegister());
      reg.setResource(rsrc);
      switch (*valueIter) {
      case DIGITAL_CMP_MODE_PATTERN: {
        reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE);
        GX::WFCompilerManager::instance()->UpdateSetCompareMode(rsrc, true);
        break;
      }
      case DIGITAL_CMP_MODE_MASK: {
        reg.write(PSR_MODE_STB, PSR_MODE_STB_MASK_WE | PSR_MODE_STB_MASK);
        GX::WFCompilerManager::instance()->UpdateSetCompareMode(rsrc, false);
        break;
      }
      default:
        break;
      }
    }
  }
}


void GX1_CMPMODE::Read(const utl_IPinML& pins, DigitalCmpModeM1D& value)
{
  std::map <int, unsigned> readCmpModeData;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
  {
    for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
    {
      dmabuff.setResource(*rsrciter);
      dmabuff.postRead(PSR_MODE_STB, readCmpModeData[rsrciter.getIterId()]);
    }
    dmabuff.doDma();
    dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regData = readCmpModeData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    if (regData & PSR_MODE_STB_MASK)
      *valueIter = DIGITAL_CMP_MODE_MASK;
    else //if ((regData & PSR_MODE_STB_MASK) == 0 )
      *valueIter = DIGITAL_CMP_MODE_PATTERN;
  }
}

// *****************************************************************************
//      GX1_LOADMODE Property.
//      Description:
//              Set/Get load mode for the specified digital pins.
//      Supported modes:
//              DIGITAL_LD_MODE_VTT
//              DIGITAL_LD_MODE_OFF
//              DIGITAL_LD_MODE_RLOAD
// *****************************************************************************
class GX1_LOADMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
  GX1_LOADMODE(int maxChannels, DIGITAL_LOAD_MODE loadMode = DIGITAL_LD_MODE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE> (DIGITAL_PR_LOADMODE,
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS), maxChannels, loadMode)
  {
    AddConstraint( DIGITAL_LD_MODE_OFF);
    AddConstraint( DIGITAL_LD_MODE_VTT);
    AddConstraint( DIGITAL_LD_MODE_RLOAD);
  }
  void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalLoadModeM1D& value);
};


void GX1_LOADMODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
{
  utl_IPinMLIter pinIter;
  utl_IREnumM1DIter valueIter(value, pinIter);
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  
  if (value.GetDataConfig() == SV_SCALAR_S)
  {
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    const DIGITAL_LOAD_MODE loadMode(value.GetScalarValue());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);
      GX_DigitalHwAccess().setLoadMode(reg, loadMode);
    }
  }
  else
  {  
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) 
    {
      const Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(rsrc);
      GX_DigitalHwAccess().setLoadMode(reg, (DIGITAL_LOAD_MODE)*valueIter);
    }
  }
}



void GX1_LOADMODE::Read(const utl_IPinML& pins, DigitalLoadModeM1D& value)
{
  std::map <int, unsigned> readLoadModeData;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
  {
    for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
    {
      dmabuff.setResource(*rsrciter);
      dmabuff.postRead(TG_MODE_DRV, readLoadModeData[rsrciter.getIterId()]);
    }
    dmabuff.doDma();
    dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regData = readLoadModeData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    GX_DigitalHwAccess().getLoadMode(regData,(DIGITAL_LOAD_MODE&)*valueIter);
  }
}


class GX1_INSTR_MODE : public UTL_PROPERTY_STRUCT_PINML
{
public:

  enum WriteRes { NOP, ValidHS, ValidHV, ValidMax, ValidMin, InvalidPM, InvalidSR, InvalidSRH, InvalidIM, ValidFE };
  GX1_INSTR_MODE() :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INSTR_MODE, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE
        | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
  {
  }
  void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
private:
  int parseAndValidate(const std::string &str, const Core::Resource &res);
  void doWrite(int result, const Core::Resource &res);
  void InitSetup();

  static vector<string> pwrModeVal;
  static int pwrModeFieldId;
  static vector<string> slewRateVal;
  static int slewRateFieldId;
};

vector<string> GX1_INSTR_MODE::pwrModeVal;
int GX1_INSTR_MODE::pwrModeFieldId = -1;
vector<string> GX1_INSTR_MODE::slewRateVal;
int GX1_INSTR_MODE::slewRateFieldId = -1;

void GX1_INSTR_MODE::doWrite(int result, const Core::Resource &res)
{
  unsigned reg_data = 0;
  switch(result) {
    case ValidHS:
      reg_data = (DRVR_MODE_SLEW_WE | (1 << DRVR_MODE_SLEW_OFFSET) | DRVR_MODE_LEV_WE | (1 << DRVR_MODE_LEV_OFFSET));
      break;
    case ValidHV:
      reg_data = (DRVR_MODE_LEV_WE | (0 << DRVR_MODE_LEV_OFFSET));
      break;
    case ValidMax:
      reg_data = (DRVR_MODE_SLEW_WE | (1 << DRVR_MODE_SLEW_OFFSET));
      break;
    case ValidMin:
      reg_data = (DRVR_MODE_SLEW_WE | (0 << DRVR_MODE_SLEW_OFFSET));
      break;
    case ValidFE:
      reg_data = (DRVR_MODE_SLEW_WE | (1 << DRVR_MODE_SLEW_OFFSET) | DRVR_MODE_LEV_WE | (3 << DRVR_MODE_LEV_OFFSET));
      break;
    default:
      break;
  }
  if (reg_data != 0) {
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    for (Core::SegmentRsrcIter segItr(res); !segItr.atEnd(); ++segItr) {
      reg.setResource(*segItr);
      reg.write(DRVR_MODE, reg_data);
     }
  }
}

void GX1_INSTR_MODE::InitSetup()
{
  if (modeCache == NULL)
    modeCache = GXModesCache::instance();
  if (pwrModeVal.empty() || slewRateVal.empty()) {
    pwrModeFieldId = GX::WFCompilerManager::GetPowerModeFieldId();
    pwrModeVal.clear();
    pwrModeVal.push_back((const char *)UTLInstrumentModes::BuildString(GX1_DRIVER::GetHWTypeGX1(), pwrModeFieldId, GX::HighSpeed));
    pwrModeVal.push_back((const char *)UTLInstrumentModes::BuildString(GX1_DRIVER::GetHWTypeGX1(), pwrModeFieldId, GX::HighVoltage));
    pwrModeVal.push_back((const char *)UTLInstrumentModes::BuildString(GX1_DRIVER::GetHWTypeGX1(), pwrModeFieldId, GX::FastEdge));
    slewRateFieldId = GX::WFCompilerManager::GetSlewRateFieldId();
    slewRateVal.clear();
    slewRateVal.push_back((const char *)UTLInstrumentModes::BuildString(GX1_DRIVER::GetHWTypeGX1(), slewRateFieldId, GX::HighSpeed));
    slewRateVal.push_back((const char *)UTLInstrumentModes::BuildString(GX1_DRIVER::GetHWTypeGX1(), slewRateFieldId, GX::HighVoltage));
  }
}

int GX1_INSTR_MODE::parseAndValidate(const std::string &str, const Core::Resource &res)
{
  if (res.any() == false)
     return NOP;
  int imode(-1), field;
  std::set<int> hw_types;
  UTLInstrumentModes::ParseString(str.c_str(), hw_types, field, imode);
  int gx_hw_type = GX1_DRIVER::GetHWTypeGX1();
  if (hw_types.find(gx_hw_type) != hw_types.end()) {
    if (field == pwrModeFieldId) {
      if ((imode >= GX::HighSpeed) && (imode < GX::NumPowerModes)) {
          modeCache -> setPowerMode(res, (GX::GX_PowerModes)imode);
          return (imode == GX::HighSpeed) ? ValidHS : (imode == GX::HighVoltage) ? ValidHV : ValidFE;
      }
      else	// bad power mode setting
        return InvalidPM;
    }
    else if (field == slewRateFieldId) {
      if ((imode >= 0) && (imode <= GX::NumSlewRates)) {
        if (imode == GX::SlewRateMin) {		// have to check if all the resources are already in HighVoltage mode
          if (modeCache -> checkModeSetToAll(res, GX::HighVoltage) == false) 	// not all resources are in HV mode
              return InvalidSRH;
        }
        return (imode == GX::SlewRateMin) ? ValidMin : ValidMax;
      }
      else	// bad slew rate setting
        return InvalidSR;
    }
    else 
      return InvalidIM;
  }
  return NOP;
}

static bool gx_ValidIMResult(int result)
{
  switch(result) {
    case GX1_INSTR_MODE::NOP:
    case GX1_INSTR_MODE::ValidHS:
    case GX1_INSTR_MODE::ValidHV:
    case GX1_INSTR_MODE::ValidMax:
    case GX1_INSTR_MODE::ValidMin:
    case GX1_INSTR_MODE::ValidFE:
        return true;
    case GX1_INSTR_MODE::InvalidPM:
    case GX1_INSTR_MODE::InvalidSR:
    case GX1_INSTR_MODE::InvalidSRH:
    case GX1_INSTR_MODE::InvalidIM:
        break;
  }
  return false;
}

void GX1_INSTR_MODE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  InitSetup();
  UTL_DigitalPwrModeStruct* pValue((UTL_DigitalPwrModeStruct*) &value);
  utl_IPinMLIter piter;
  utl_IRStringM1DIter valueIter(pValue->Value, piter);
	// build up unique usage
  std::map<std::string, Core::Resource> user_info;
  for (piter = pins.Begin(); !piter.End(); piter++)
      user_info[(const char *)(*valueIter)] += (*piter).GetTesterBusResourceItem();

  bool power_mode_change = false;
  Cosmos::BitMask PowerModeMaskMSB, PowerModeMaskLSB, LevelsMaskMSB, LevelsMaskLSB;
  GXModesCache::BitMaskPair PowerModeMask (PowerModeMaskMSB, PowerModeMaskLSB);
  GXModesCache::BitMaskPair LevelsMask (LevelsMaskMSB, LevelsMaskLSB);
  modeCache->getSetMasks(PowerModeMask, LevelsMask, false);
  std::vector<int> results;
	// for each setting parse and write, process any errors
  std::map<std::string, Core::Resource>::iterator it1;
  for (it1 = user_info.begin(); it1 != user_info.end(); ++it1) {
    int result = parseAndValidate(it1 -> first, it1 -> second);
    results.push_back(result);
    if ((result == ValidHS) || (result == ValidHV) || (result == ValidFE))
      power_mode_change = true;
    if (gx_ValidIMResult(result) == false) {
      if (power_mode_change)
        modeCache->getSetMasks(PowerModeMask, LevelsMask, true);	// restore cache to previous state
      char buff[1024];
      if (result == InvalidPM) {
        sprintf(buff, "%s: Unsupported Power Mode %s specified. Must be %s, %s or %s", (const char *)propMgr->GetPropertyName(DIGITAL_PR_INSTR_MODE), it1 -> first.c_str(), 
          pwrModeVal[GX::HighSpeed].c_str(), pwrModeVal[GX::HighVoltage].c_str(), pwrModeVal[GX::FastEdge].c_str());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
      }
      else if (result == InvalidSR) {
        sprintf(buff, "%s: Unsupported Slew Rate %s specified. Must be %s or %s", (const char *)propMgr->GetPropertyName(DIGITAL_PR_INSTR_MODE), it1 -> first.c_str(), 
          slewRateVal[GX::SlewRateMax].c_str(), slewRateVal[GX::SlewRateMin].c_str());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
      }
      else if (result == InvalidIM) {
        sprintf(buff, "%s: Unsupported GX1 Instruction Mode %s specified.", (const char *)propMgr->GetPropertyName(DIGITAL_PR_INSTR_MODE), it1 -> first.c_str());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
      }
      else if (result == InvalidSRH) {
        sprintf(buff, "%s: %s specified for pins not in the High Voltage Power Mode.", (const char *)propMgr->GetPropertyName(DIGITAL_PR_INSTR_MODE), it1 -> first.c_str());
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff);
      }
      return;
    }
  }

  int cnt = 0;
  for (it1 = user_info.begin(); it1 != user_info.end(); ++it1, cnt++)
    doWrite(results[cnt], it1 -> second);
}

void GX1_INSTR_MODE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_DigitalPwrModeStruct* pValue((UTL_DigitalPwrModeStruct*) &value);
  InitSetup();
  int imode = -1, field;
  std::set<int> hw_types;
  UTLInstrumentModes::ParseString(pValue->Mode, hw_types, field, imode);
  if (hw_types.find(GX1_DRIVER::GetHWTypeGX1()) != hw_types.end()) {
    utl_IPinMLIter piter;
    utl_IRWStringM1DIter valueIter(pValue->RValue, piter);
    if (field == pwrModeFieldId) {
        Cosmos::BitMask PowerModeMaskMSB, PowerModeMaskLSB, LevelsMaskMSB, LevelsMaskLSB;
        GXModesCache::BitMaskPair PowerModeMask (PowerModeMaskMSB, PowerModeMaskLSB);
        GXModesCache::BitMaskPair LevelsMask (LevelsMaskMSB, LevelsMaskLSB);
        modeCache->getSetMasks(PowerModeMask, LevelsMask);
        for (piter = pins.Begin(); !piter.End(); piter++) {
            Cosmos::BitMask resMask = (*piter).GetTesterBusResourceItem().getMask();
            *valueIter = PowerModeMask.first.hasIntersect(resMask) ? pwrModeVal[GX::FastEdge].c_str() : (PowerModeMask.second.hasIntersect(resMask) ? pwrModeVal[GX::HighVoltage].c_str() : pwrModeVal[GX::HighSpeed].c_str());
        }
    }
    else if (field == slewRateFieldId) {
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      for (piter = pins.Begin(); !piter.End(); piter++) {
        const Core::Resource rsrc(piter->GetTesterBusResourceItem());
        reg.setResource(rsrc);
        unsigned int regval = reg.read(DRVR_MODE);
        *valueIter = (regval & DRVR_MODE_SLEW) ? slewRateVal[GX::SlewRateMax].c_str() : slewRateVal[GX::SlewRateMin].c_str();
      }
    }
    else {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Unknown GX1 Instrument Mode",
        *(pins.Begin()),
        propMgr->GetPropertyName(DIGITAL_PR_INSTR_MODE),
        pValue->Mode,
        __FILE__, __LINE__);
      return;
    }
  }
}


class GX1_LJC_MODE : public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_LJC_MODE() :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_LJC_MODE, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE
        | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS)) { }
  void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};

namespace
{
  static const unsigned int TG_MODE_DRV_DRIVER_MODE_LGC_ON = 0x00000040;
  static int getLJCDivValue(unsigned int tgmode)
  {
    tgmode = (tgmode & TG_MODE_DRV_LJCDIV) >> TG_MODE_DRV_LJCDIV_OFFSET;
    switch(tgmode) {
      case 6:    return 64;
      case 5:    return 32;
      case 4:    return 16;
      case 3:     return 8;
      case 2:     return 4;
      case 1:     return 2;
      default:
          return 1;
    }
  }
}


void GX1_LJC_MODE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_DigitalLJCModeStruct* pValue((UTL_DigitalLJCModeStruct*) &value);
  utl_IPinMLIter piter;
  utl_IRWFloatM1DIter LJCDDSIter(pValue->RValueDDS, piter);
  utl_IRWUnsignedM1DIter LJCDivter(pValue->RValueDiv, piter);
  utl_IRWBoolM1DIter    LJCConnectIter(pValue->RValueConnect, piter);

  typedef std::map <int, double>  SlotFreq; // slot, freq in Hz
  SlotFreq slotFreq;
  SlotFreq::iterator slotIter;
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr) {
    int slot   = slotItr.getSlotId();
//1
//    const Core::Instrument &instr(slotItr.getInstrument());
//    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(1));  // <===instr; 0,1,2,3 - we want <==1 for SEG1; regBus==>
//    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());  // hwc==>
//    Core::Register &reg(hwc.getRegister());
//    reg.setRegisterBus(regBus); // <== reg, regBus==>
//2
    Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::HWContext::ResourcePusher slotPush(hwc, *slotItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*slotItr);

    reg.write(DDSINST,  DDSINST_INST_WE | (0x14 << DDSINST_INST_OFFSET) | (1 << DDSINST_RW_OFFSET));
    unsigned int ddsL = reg.read(DDSDAT0);
    unsigned int ddsH = reg.read(DDSDAT1);
    unsigned long long int ivalue = ( ( (unsigned long long int)(ddsH & 0xFFFF)  << 32 )  +
                                  ( (unsigned long long int)(ddsL) & 0xFFFFFFFF ) ) / 262144ULL;
    double freq = ivalue;  // Hz
    slotFreq[slot] = freq;  // storing DDS freq in the map for each slot(key);
    //fprintf(stdout, "Slot %d, Freg %f, LJC Overall period %X%LX\n", slot, freq, ddsH, ddsL);
  }

  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::Register &reg(hwc.getRegister());

  for (piter = pins.Begin(); !piter.End(); piter++) {
    const Core::Resource rsrc(piter->GetTesterBusResourceItem());
//    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    reg.setResource(rsrc);
    int slot      = (*piter).GetBoardSlot();

    slotIter = slotFreq.find(slot);
    if(slotIter != slotFreq.end())
    {
      *LJCDDSIter = slotIter->second;
    }
    else // error slot not found
    {
      std::string slotStr ("Slot: " + std::to_string(static_cast<long long int>(slot)));
      *LJCDDSIter = 555e6;
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Slot number is not found in SlotFreq map",
        *piter,
        StringS(slotStr.c_str()),
        __FILE__,
        __LINE__);
    }
//    unsigned int tgmode = reg.read(TG_MODE_DRV); // ? TG_MODE_DRV returns always  0 for LJC divider field
    unsigned int tgmode = reg.read(PE::TGMODE_DRV);
    *LJCDivter = getLJCDivValue(tgmode);;
    *LJCConnectIter = (tgmode & TG_MODE_DRV_DRIVER_MODE_LGC_ON) ? true :false;
  }
}

class GX1_MSP_FRAME : public UTL_PROPERTY_UNSIGNED_PM1D
{
public:
  GX1_MSP_FRAME(int maxChannels) :
    UTL_PROPERTY_UNSIGNED_PM1D(DIGITAL_PR_MSP_FRAME_LGTH, 
        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),// | UTL_PROPERTY_WITHOUT_WRITE),
        maxChannels, 0) { }
  void Write(const utl_IPinML& pins, const UnsignedM1D& value);
  void Read(const utl_IPinML& pins, UnsignedM1D& value);
};

void GX1_MSP_FRAME::Write(const utl_IPinML& pins, const UnsignedM1D& value)
{
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  unsigned int length = value.GetScalarValue();
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*sItr);
    reg.write(MSP_FRAME,length & MSP_FRAME_LGTH);
  }
  
}
void GX1_MSP_FRAME::Read(const utl_IPinML& pins, UnsignedM1D& value)
{
  std::map <int, unsigned> storeData;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*sItr);
    unsigned int length = reg.read(MSP_FRAME) & MSP_FRAME_LGTH;
    for (Core::RsrcItemIter rsrciter(*sItr); !rsrciter.atEnd(); ++rsrciter)
      storeData[rsrciter.getIterId()] = length;
  }
  
  utl_IPinMLIter piter;
  utl_IRWUnsignedM1DIter valueIter(value, piter);

  for (piter = pins.Begin(); !piter.End(); piter++) {
    *valueIter = storeData[(*piter).GetTesterBusResourceItem().getRsrcNum()];
  }
}


void GX1_DRIVER::InitializePinModes()
{
  propMgr = GetPropertyManager();

  RegisterProperty(new GX1_DRIVEMODE(maxChannels));
  RegisterProperty(new GX1_CMPMODE(maxChannels));
  RegisterProperty(new GX1_LOADMODE(maxChannels));
  RegisterProperty(new GX1_INSTR_MODE());
  RegisterProperty(new GX1_LJC_MODE());
  RegisterProperty(new GX1_MSP_FRAME(maxChannels));
}

