// *****************************************************************************
// mp1_digital_pin_states.cpp
// This is the physical driver for the pin states syntax of the MP1 digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "mp1_digital.h"
#include "mp1_digital_hwaccess.h"
#include <dev/UTLDigitalSupport.h>
#include "registers/PHX_MP1.h"
#include "core/testerbus/resource/RsrcItemIter.h"
#include "UTLDriverSupport.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1::PAT;

static UTL_PROPERTY_MANAGER* propMgr = NULL;

// *****************************************************************************
// MP1_DRIVESTATE Property
// *****************************************************************************
class MP1_DRIVESTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>
{
public:
  enum MP1_DrvStateCriteriaId
  {
    CRITERIA_ID_DRV_STATE,
    CRITERIA_ID_DRV_MODE
  };

  MP1_DRIVESTATE (int maxChannels, DIGITAL_DRV_STATE drvState = DIGITAL_DRV_STATE_OFF) :
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_STATE>(DIGITAL_PR_DRVSTATE,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      drvState),
      MP1_DrvStateCriteria()
  {
    UTL_PROPERTY_MANAGER *propMgr = UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager(DIGITAL_NAME);
    UTL_DRIVER *digDriver = propMgr->GetDriver(DIGITAL_PR_DRVMODE, MP1_DRIVER::GetHWTypeMP1());
    UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *prDrvMode = (UTL_PROPERTY_ENUM_PM1D<DIGITAL_DRV_MODE> *)digDriver->GetProperty(DIGITAL_PR_DRVMODE);

    MP1_DrvStateCriteria.AddInt(CRITERIA_ID_DRV_STATE, UTL_CRITERION_SCALAR, this);
    MP1_DrvStateCriteria.AddInt(CRITERIA_ID_DRV_MODE, UTL_CRITERION_SCALAR, prDrvMode);
  }

  void Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value);
  void Read(const utl_IPinML& pins, DigitalDrvStateM1D& value);

protected:
  UTL_SERIALIZE_CRITERIA MP1_DrvStateCriteria;
};

void MP1_DRIVESTATE::Write(const utl_IPinML& pins, const DigitalDrvStateM1D& value)
{
  // Read drive mode from hardware, will some optimize to use cache later
  DigitalDrvModeM1D drvModeM1D(pins.GetNumPins());
  if (UTL_DRIVER_MANAGER::isSimulator()) {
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
    utl_IRWEnumM1DIter valueIter(drvModeM1D, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
      unsigned int regEnPath = readDrvModeEnPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
      unsigned int regDaPath = readDrvModeDaPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];

      MP_DigitalHwAccess().getDriveMode(regEnPath, regDaPath, (DIGITAL_DRV_MODE&)*valueIter);
    }
  }

  utl_IPinMLIter pinIter;
  utl_IREnumM1DIter valueIter(value, pinIter);
  utl_IREnumM1DIter drvModeIter(drvModeM1D, pinIter);
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());

  if (value.GetDataConfig() == SV_SCALAR_S)
  {
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    const DIGITAL_DRV_STATE drvState(value.GetScalarValue());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);
      if (!UTL_DRIVER_MANAGER::isSimulator()) {
        MP_DigitalHwAccess().setDriveState(reg, drvState);
      } else {
        for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) 
        {
          DIGITAL_DRV_MODE drvMode((DIGITAL_DRV_MODE)*drvModeIter);
          if (drvMode == DIGITAL_DRV_MODE_PATTERN)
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
      DIGITAL_DRV_STATE drvState((DIGITAL_DRV_STATE)*valueIter);
      if (!UTL_DRIVER_MANAGER::isSimulator()) {
        MP_DigitalHwAccess().setDriveState(reg, drvState);
      } else {
        DIGITAL_DRV_MODE drvMode((DIGITAL_DRV_MODE)*drvModeIter);
        if (drvMode == DIGITAL_DRV_MODE_PATTERN)
          MP_DigitalHwAccess().setDriveState(reg, drvState);
      }
    }
  }
}

void MP1_DRIVESTATE::Read(const utl_IPinML& pins, DigitalDrvStateM1D& value)
{
  DigitalDrvModeM1D drvModeM1D(pins.GetNumPins());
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
    utl_IRWEnumM1DIter valueIter(drvModeM1D, pinIter);

    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
      unsigned int regEnPath = readDrvModeEnPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
      unsigned int regDaPath = readDrvModeDaPath[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];

      MP_DigitalHwAccess().getDriveMode(regEnPath, regDaPath, (DIGITAL_DRV_MODE&)*valueIter);
    }
  }

  std::map <int, unsigned> readDrvStateData;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
  {
    for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
    {
      dmabuff.setResource(*rsrciter);
      dmabuff.postRead(PIN_STATE, readDrvStateData[rsrciter.getIterId()]);
    }
    dmabuff.doDma();
    dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);
  utl_IREnumM1DIter drvModeIter(drvModeM1D, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    unsigned int regData = readDrvStateData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
    DIGITAL_DRV_MODE drvMode((DIGITAL_DRV_MODE)*drvModeIter);
    if (drvMode == DIGITAL_DRV_MODE_PATTERN) {
      MP_DigitalHwAccess().getDriveState(regData, (DIGITAL_DRV_STATE&)*valueIter);
    } else {
      DIGITAL_DRV_STATE drvState(
        drvMode == DIGITAL_DRV_MODE_HIGH ? 
          DIGITAL_DRV_STATE_HIGH :
          (drvMode == DIGITAL_DRV_MODE_LOW ?
            DIGITAL_DRV_STATE_LOW :
            DIGITAL_DRV_STATE_OFF));
      *valueIter = drvState;
    }
  }
}

// *****************************************************************************
// MP1_CMPSTATE Property
// *****************************************************************************
class MP1_CMPSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
public:
  MP1_CMPSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
    DIGITAL_PR_CMPSTATE,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_THREAD_SAFE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
    maxChannels,
    DIGITAL_CMP_STATE_UNKNOWN)
  {
    AddConstraint(DIGITAL_CMP_STATE_LOW);
    AddConstraint(DIGITAL_CMP_STATE_HIGH);
  }

  void Read(const utl_IPinML& pins, DigitalCmpStateM1D& value);
};

void MP1_CMPSTATE::Read(const utl_IPinML& pins, DigitalCmpStateM1D& value)
{
  std::map <int, unsigned> readData;
  std::map <int, unsigned> readCmpMode;

  if(propMgr->GetSimulation())
  {
    value = GetInitValue();
    return;
  }

  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  std::map <int, unsigned> resultmap;
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  for (Core::SegmentRsrcIter segiter(pins.GetFilteredTesterBusResource()); !segiter.atEnd(); ++segiter)
  {
    for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
    {
      dmabuff.setResource(*rsrciter);
      dmabuff.postRead(PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL, readCmpMode[rsrciter.getIterId()]);
      dmabuff.postRead(PHX_MP1::SEG1::PAT::PE_CH_FLG_STAT, readData[rsrciter.getIterId()]);
    }

    dmabuff.doDma();
    dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
    if ((readCmpMode[(*pinIter).GetTesterBusResourceItem().getRsrcNum()] & PHX_MP1::SEG1::PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC) == 0)
      resultmap[(*pinIter).GetTesterBusResourceItem().getRsrcNum()] =
        readData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()] & PHX_MP1::SEG1::PAT::PE_CH_FLG_STAT_RAW_CA;
    else
      resultmap[(*pinIter).GetTesterBusResourceItem().getRsrcNum()] = readData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()] & PHX_MP1::SEG1::PAT::PE_CH_FLG_STAT_RAW_DIFF_C;

    if (resultmap[(*pinIter).GetTesterBusResourceItem().getRsrcNum()] == 0)
      *valueIter = DIGITAL_CMP_STATE_LOW;
    else
      *valueIter = DIGITAL_CMP_STATE_HIGH;
  }
}

// *****************************************************************************
// MP1_TESTSTATE Property
// *****************************************************************************
class MP1_TESTSTATE : public UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>
{
public:
  MP1_TESTSTATE (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<DIGITAL_CMP_STATE>(
    DIGITAL_PR_TESTSTATE,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
    maxChannels,
    DIGITAL_CMP_STATE_UNKNOWN)
  {
    AddConstraint(DIGITAL_CMP_STATE_LOW);
    AddConstraint(DIGITAL_CMP_STATE_HIGH);
  }
};

class MP1_TESTPIN : public UTL_PROPERTY_ENUM_PM1D<TM_RESULT>
{
public:
  MP1_TESTPIN (int maxChannels) : UTL_PROPERTY_ENUM_PM1D<TM_RESULT>(
    DIGITAL_PR_TESTPIN,
    UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
    maxChannels,
    TM_PASS)
  {
  }

  void Read(const utl_IPinML &pins, TMResultM1D& value);
};

void MP1_TESTPIN::Read(const utl_IPinML &pins, TMResultM1D& value)
{
  DigitalCmpStateM1D controleStates(pins.GetNumPins());
  propMgr->GetProperty(DIGITAL_PR_TESTSTATE, pins, controleStates);

  DigitalCmpStateM1D hardwareStates(pins.GetNumPins());
  propMgr->GetProperty(DIGITAL_PR_CMPSTATE, pins, hardwareStates);

  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter hardwareStateItr(hardwareStates, pinItr);
  utl_IREnumM1DIter controlStateItr(controleStates, pinItr);
  utl_IRWEnumM1DIter resultItr(value, pinItr);

  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
  {
    *resultItr = (*controlStateItr == *hardwareStateItr) ? TM_PASS : TM_FAIL;
  }
}

void MP1_DRIVER::InitializePinStates()
{
  propMgr = GetPropertyManager();

  RegisterProperty (new MP1_DRIVESTATE (maxChannels));
  RegisterProperty (new MP1_CMPSTATE (maxChannels));
  RegisterProperty (new MP1_TESTSTATE (maxChannels));
  RegisterProperty (new MP1_TESTPIN (maxChannels));
}
