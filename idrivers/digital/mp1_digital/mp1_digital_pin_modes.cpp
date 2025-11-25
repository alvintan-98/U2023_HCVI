// *****************************************************************************
// mp1_digital_pin_modes.cpp
// This is the physical driver for the pin modes syntax of the MP1 digital.
// *****************************************************************************

#include "mp1_digital.h"
#include "mp1_digital_hwaccess.h"
#include <dev/UTLDigitalSupport.h>
#include "registers/PHX_MP1.h"
#include "mp_digital/waveform_compiler_support/MP_WFCompiler.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <string>
#include "dev/UTL_ModelSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using namespace std;

static UTL_PROPERTY_MANAGER* propMgr = NULL;

namespace {
  typedef utl_IRWDataM1DIter<UTL::SV_STRING> utl_IRWStringM1DIter;
  typedef utl_IRDataM1DIter<UTL::SV_STRING> utl_IRStringM1DIter;
}

// *****************************************************************************
// MP1_DRIVEMODE Property
// *****************************************************************************
class MP1_DRIVEMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>
{
public:
  MP1_DRIVEMODE (int maxChannels, DIGITAL_DRV_MODE drvMode = DIGITAL_DRV_MODE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE>(DIGITAL_PR_DRVMODE,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
    maxChannels,
    drvMode)
  {
  }

  void Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalDrvModeM1D& value);
};

void MP1_DRIVEMODE::Write(const utl_IPinML& pins, const DigitalDrvModeM1D& value)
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
      MP_DigitalHwAccess().setDriveMode(reg, drvMode);
      if (UTL_DRIVER_MANAGER::isSimulator()) {
        if (drvMode != DIGITAL_DRV_MODE_PATTERN) {
          DIGITAL_DRV_STATE drvState(
            drvMode == DIGITAL_DRV_MODE_HIGH ? 
              DIGITAL_DRV_STATE_HIGH :
              (drvMode == DIGITAL_DRV_MODE_LOW ?
                DIGITAL_DRV_STATE_LOW :
                DIGITAL_DRV_STATE_OFF));
          MP_DigitalHwAccess().setDriveState(reg, drvState);
        }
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
      DIGITAL_DRV_MODE drvMode((DIGITAL_DRV_MODE)*valueIter);
      MP_DigitalHwAccess().setDriveMode(reg, drvMode);
      if (UTL_DRIVER_MANAGER::isSimulator()) {
        if (drvMode != DIGITAL_DRV_MODE_PATTERN) {
          DIGITAL_DRV_STATE drvState(
            drvMode == DIGITAL_DRV_MODE_HIGH ? 
              DIGITAL_DRV_STATE_HIGH :
              (drvMode == DIGITAL_DRV_MODE_LOW ?
                DIGITAL_DRV_STATE_LOW :
                DIGITAL_DRV_STATE_OFF));
          MP_DigitalHwAccess().setDriveState(reg, drvState);
        }
      }
    }
  }
}

void MP1_DRIVEMODE::Read(const utl_IPinML& pins, DigitalDrvModeM1D& value)
{
  std::map <int, unsigned> readDrvModeEnPath;
  std::map <int, unsigned> readDrvModeDaPath;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
  {
      for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
      {
          dmabuff.setResource(*rsrciter);
          dmabuff.postRead(PE_CH_EN_PATH_CTL, readDrvModeEnPath[rsrciter.getIterId()]);
          dmabuff.postRead(PE_CH_DA_PATH_CTL, readDrvModeDaPath[rsrciter.getIterId()]);
      }
      dmabuff.doDma();
      dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regEnPath = readDrvModeEnPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    unsigned int regDaPath = readDrvModeDaPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];

    MP_DigitalHwAccess().getDriveMode(regEnPath, regDaPath, (DIGITAL_DRV_MODE&)*valueIter);
  }
}

// *****************************************************************************
// MP1_CMPMODE Property
// *****************************************************************************
class MP1_CMPMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>
{
public:
  MP1_CMPMODE (int maxChannels, DIGITAL_CMP_MODE cmpMode = DIGITAL_CMP_MODE_PATTERN)
    : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_MODE>(DIGITAL_PR_CMPMODE,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      cmpMode)
  {
    AddConstraint(DIGITAL_CMP_MODE_PATTERN);
    AddConstraint(DIGITAL_CMP_MODE_MASK);
  }

  void Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalCmpModeM1D& value);
};

void MP1_CMPMODE::Write(const utl_IPinML& pins, const DigitalCmpModeM1D& value)
{
  LTXC::MP::WFCompilerManager *wfcman = LTXC::MP::WFCompilerManager::Instance();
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
          reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE | PIN_STATE_CMP_EN);
          wfcman -> UpdateSetCompareMode(*segItr, true);
          break;
        }
        case DIGITAL_CMP_MODE_MASK: {
          reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);
          wfcman -> UpdateSetCompareMode(*segItr, false);
          break;
        }
        default:
          break;
      }
    }
  }
  else {
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
      const Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);// register selected correctly even if this line is committed
      Core::Register &reg(hwc.getRegister());
      reg.setResource(rsrc);
      switch (*valueIter) {
        case DIGITAL_CMP_MODE_PATTERN: {
          reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE | PIN_STATE_CMP_EN);
          wfcman -> UpdateSetCompareMode(rsrc, true);
          break;
        }
        case DIGITAL_CMP_MODE_MASK: {
          reg.write(PIN_STATE, PIN_STATE_CMP_EN_WE);
          wfcman -> UpdateSetCompareMode(rsrc, false);
          break;
        }
        default:
          break;
      }
    }
  }
}

void MP1_CMPMODE::Read(const utl_IPinML& pins, DigitalCmpModeM1D& value)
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
      dmabuff.postRead(PHX_MP1::SEG1::PAT::PIN_STATE, readCmpModeData[rsrciter.getIterId()]);
    }
    dmabuff.doDma();
    dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);
  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regData = readCmpModeData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    if (regData & PHX_MP1::SEG1::PAT::PIN_STATE_CMP_EN)
      *valueIter = DIGITAL_CMP_MODE_PATTERN;
    else 
      *valueIter = DIGITAL_CMP_MODE_MASK;
  }
}

// *****************************************************************************
// MP1_LOADMODE Property
// *****************************************************************************
class MP1_LOADMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>
{
public:
  MP1_LOADMODE (int maxChannels, DIGITAL_LOAD_MODE loadMode = DIGITAL_LD_MODE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_LOAD_MODE>(DIGITAL_PR_LOADMODE,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      loadMode)
  {
    AddConstraint(DIGITAL_LD_MODE_OFF);
    AddConstraint(DIGITAL_LD_MODE_VTT);
  }

  void Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalLoadModeM1D& value);
};

void MP1_LOADMODE::Write(const utl_IPinML& pins, const DigitalLoadModeM1D& value)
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
      MP_DigitalHwAccess().setLoadMode(reg, loadMode);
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
      MP_DigitalHwAccess().setLoadMode(reg, (DIGITAL_LOAD_MODE)*valueIter);
    }
  }
}

void MP1_LOADMODE::Read(const utl_IPinML& pins, DigitalLoadModeM1D& value)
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
          dmabuff.postRead(PE_CH_DA_PATH_CTL, readLoadModeData[rsrciter.getIterId()]);
      }
      dmabuff.doDma();
      dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regData = readLoadModeData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    MP_DigitalHwAccess().getLoadMode(regData, (DIGITAL_LOAD_MODE&)*valueIter);
  }
}

// *****************************************************************************
// MP1_DIFFMODE Property
// *****************************************************************************
class MP1_DIFFMODE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DIFF_MODE>
{
public:
  MP1_DIFFMODE (int maxChannels, DIGITAL_DIFF_MODE diffMode = DIGITAL_DIFF_NONE) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DIFF_MODE>(DIGITAL_PR_DIFFMODE,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      diffMode)
  {
  }

  void Write(const utl_IPinML& pins, const DigitalDiffModeM1D& value);
  void Read(const utl_IPinML& pins, DigitalDiffModeM1D& value);
};

void MP1_DIFFMODE::Write(const utl_IPinML& pins, const DigitalDiffModeM1D& value)
{
  utl_IPinMLIter pinIter;
  utl_IREnumM1DIter valueIter(value, pinIter);
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  int chan;
  int chan_ck;

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    chan = (*pinIter).GetBoardChannel();

    if ((*valueIter) == DIGITAL_DIFF_BIDIRECT)
    {
      chan_ck = (int)(chan/12) * 12; //to determine clock channels
      if ((chan != chan_ck + 10) && (chan != chan_ck + 11))
      {
        char ErrorBuff[100];
        snprintf(ErrorBuff, sizeof(ErrorBuff), "For bidirectional mode the channel %d must be clock.", chan);

        UTL_ReportError(UTL_ERR_INVALID_PARAMETER , ErrorBuff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }
    }
  }
  
  if (value.GetDataConfig() == SV_SCALAR_S)
  {
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    const DIGITAL_DIFF_MODE diffMode(value.GetScalarValue());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);
      MP_DigitalHwAccess().setDiffMode(reg, diffMode);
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
      MP_DigitalHwAccess().setDiffMode(reg, (DIGITAL_DIFF_MODE)*valueIter);
    }
  }
}

void MP1_DIFFMODE::Read(const utl_IPinML& pins, DigitalDiffModeM1D& value)
{
  std::map <int, unsigned> readDiffModeDaPath;
  std::map <int, unsigned> readDiffModePwrDn3;
  std::map <int, unsigned> readDiffModeCmpPath;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
  {
      for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
      {
          dmabuff.setResource(*rsrciter);
          dmabuff.postRead(PE_CH_DA_PATH_CTL, readDiffModeDaPath[rsrciter.getIterId()]);
          dmabuff.postRead(PE_CH_PWR_DN3, readDiffModePwrDn3[rsrciter.getIterId()]);
          dmabuff.postRead(PE_CH_CMP_PATH_CTL, readDiffModeCmpPath[rsrciter.getIterId()]);
      }
      dmabuff.doDma();
      dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regDaPath  = readDiffModeDaPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    unsigned int regPwrDn3  = readDiffModePwrDn3[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    unsigned int regCmpPath = readDiffModeCmpPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];

    MP_DigitalHwAccess().getDiffMode(regDaPath, regPwrDn3, regCmpPath, (DIGITAL_DIFF_MODE&)*valueIter);
  }
}

class MP1_INSTR_MODE : public UTL_PROPERTY_STRUCT_PINML
{
public:

  MP1_INSTR_MODE() :
    UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_INSTR_MODE, UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE
        | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS))
  {
  }
  void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
private:
  void InitSetup();

  static vector<string> xorModeVal;
  static int xorModeFieldId;
};
vector<string> MP1_INSTR_MODE::xorModeVal;
int MP1_INSTR_MODE::xorModeFieldId = -1;

void MP1_INSTR_MODE::InitSetup()
{
  if (xorModeVal.empty()) {
    xorModeFieldId = MP::WFCompilerManager::GetXORModeFieldId();
    xorModeVal.clear();
    xorModeVal.push_back((const char *)UTLInstrumentModes::BuildString(MP1_DRIVER::GetHWTypeMP1(), xorModeFieldId, MP::XOR_DISABLED));
    xorModeVal.push_back((const char *)UTLInstrumentModes::BuildString(MP1_DRIVER::GetHWTypeMP1(), xorModeFieldId, MP::XOR_EN_MAP_A));
    xorModeVal.push_back((const char *)UTLInstrumentModes::BuildString(MP1_DRIVER::GetHWTypeMP1(), xorModeFieldId, MP::XOR_EN_MAP_B));    
  }
}

void MP1_INSTR_MODE::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_DigitalPwrModeStruct* pValue((UTL_DigitalPwrModeStruct*) &value);
  InitSetup();
  int imode = -1, field;
  std::set<int> hw_types;
  UTLInstrumentModes::ParseString(pValue->Mode, hw_types, field, imode);
  if (hw_types.find(MP1_DRIVER::GetHWTypeMP1()) != hw_types.end()) {
    utl_IPinMLIter piter;
    utl_IRWStringM1DIter valueIter(pValue->RValue, piter);
    if (field == xorModeFieldId) {
      std::map <int, unsigned> readXorModeData;
      Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
      const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
      for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
      {
        for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
        {
          dmabuff.setResource(*rsrciter);
          dmabuff.postRead(PHX_MP1::SEG1::PAT::PIN_STATE, readXorModeData[rsrciter.getIterId()]);
        }
        dmabuff.doDma();
        dmabuff.clear();
      }
      for (piter = pins.Begin(); !piter.End(); ++piter)
      {
        unsigned int regData = readXorModeData[(*piter).GetTesterBusResourceItem().getRsrcNum()];
	if (regData & PHX_MP1::SEG1::PAT::PIN_STATE_XOR_EN) {
          if ((regData & PHX_MP1::SEG1::PAT::PIN_STATE_XOR_EN)>>6 == 0x1) 
            *valueIter = xorModeVal[MP::XOR_EN_MAP_A].c_str();
          else if ((regData & PHX_MP1::SEG1::PAT::PIN_STATE_XOR_EN)>>7 == 0x1)
            *valueIter = xorModeVal[MP::XOR_EN_MAP_B].c_str();
	}
	else
	  *valueIter = xorModeVal[MP::XOR_DISABLED].c_str();
      }
      
    }
    else {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "Unknown MP1 XOR Instrument Mode. Please pass in a valid XOR Instrument mode.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }
  }
  else {
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER , "Unknown MP1 XOR Instrument Mode. Please pass in a valid XOR Instrument mode.", NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return;
  }   
}

void MP1_INSTR_MODE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  UTL_DigitalPwrModeStruct* pValue((UTL_DigitalPwrModeStruct*) &value);
  utl_IPinMLIter piter;
  utl_IRStringM1DIter valueIter(pValue->Value, piter);

  std::map<std::string, Core::Resource> user_info;
  for (piter = pins.Begin(); !piter.End(); piter++)
      user_info[(const char *)(*valueIter)] += (*piter).GetTesterBusResourceItem();
  
  // for each setting  report error
  std::map<std::string, Core::Resource>::iterator it1;
  char buff[1024];  
  for (it1 = user_info.begin(); it1 != user_info.end(); ++it1) {
    sprintf(buff, "Unable to set \"%s\" InstrumentMode. The SetInstrumentMode API is not supported to set XOR InstrumentMode.\
 Please use PatternSetup PinModes panel to set the InstrumentMode.", it1 -> first.c_str());
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER, buff, NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
  
  return;
}

void MP1_DRIVER::InitializePinModes()
{
  propMgr = GetPropertyManager();

  RegisterProperty (new MP1_DRIVEMODE (maxChannels));
  RegisterProperty (new MP1_CMPMODE (maxChannels));
  RegisterProperty (new MP1_LOADMODE (maxChannels));
  RegisterProperty (new MP1_DIFFMODE (maxChannels));
  RegisterProperty (new MP1_INSTR_MODE());
  
}
