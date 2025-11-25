// *****************************************************************************
// GX1_digital_connect.cpp
// This is the physical driver connect syntax of the GX1 digital.
// *****************************************************************************

#include <UnisonDriver.h>
#include "gx1_digital.h"
#include "gx1_digital_hwaccess.h"
#include "registers/PHX_GX1.h"
#include "core/testerbus/resource/RsrcItemIter.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using namespace LTXC::PHX_GX1::SEG1::PE;


static UTL_PROPERTY_MANAGER* propMgr;

// *****************************************************************************
// Properties classes

class GX1_DCL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:

  GX1_DCL(int maxChannels) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
      DIGITAL_PR_DCL_PATH,
      UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
      maxChannels,
      CONNECT_OFF)
    {
    }
    void Write(const utl_IPinML& pins, const ConnectStateM1D& value);
    void Read(const utl_IPinML& pins, ConnectStateM1D& value);
};

void GX1_DCL::Write(const utl_IPinML& pins, const ConnectStateM1D& value)
{
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  if (value.GetDataConfig() == SV_SCALAR_S)
  {
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
    const CONNECT_STATE connectState(value.GetScalarValue());
    for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
    {
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);
      GX_DigitalHwAccess().setDCLConnect(reg, connectState);
    }
  }
  else
  {
    utl_IPinMLIter pinIter;
    utl_IREnumM1DIter valueIter(value, pinIter);
    for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
    {
      const Core::Resource rsrc(pinIter->GetTesterBusResourceItem());
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);// register selected correctly even if this line is committed
      Core::Register &reg(hwc.getRegister());
      reg.setResource(rsrc);
      GX_DigitalHwAccess().setDCLConnect(reg,(CONNECT_STATE)*valueIter);
    }
  }
}

void GX1_DCL::Read(const utl_IPinML& pins, ConnectStateM1D& value)
{
  std::map <int, unsigned> readConnectData;
  Core::HWContext& hwc(Core::HWContext::getCurrentThreadHWContext());
  Core::DmaAccessBuffer dmabuff(hwc.getRegister(), pins.GetNumSRecs());
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter segiter(rsrc); !segiter.atEnd(); ++segiter)
  {
      for (Core::RsrcItemIter rsrciter(*segiter); !rsrciter.atEnd(); ++rsrciter)
      {
          dmabuff.setResource(*rsrciter);
          dmabuff.postRead(DUT_CONNECT, readConnectData[rsrciter.getIterId()]);
      }
      dmabuff.doDma();
      dmabuff.clear();
  }

  utl_IPinMLIter pinIter;
  utl_IRWEnumM1DIter valueIter(value, pinIter);

  for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
  {
      unsigned int connectState = readConnectData[(*pinIter).GetTesterBusResourceItem().getRsrcNum()];
      if (connectState & DUT_CONNECT_DCL_CON )
        *valueIter = CONNECT_ON;
      else
        *valueIter = CONNECT_OFF;
  }
}

class GX1_ALL : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
{
public:
    GX1_ALL (int maxChannels, CONNECT_STATE state = CONNECT_OFF) : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>(
                        DIGITAL_PR_ALL_PATH,
                        UTL_PROPERTY_DESCRIPTION(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_GLOBAL_SS),
                        maxChannels,
                        state)
    {
      AddConstraint(CONNECT_OFF);
    }

    void Write(const utl_IPinML& pins, const ConnectStateM1D& value)
    {
      propMgr->WriteProperty(DIGITAL_PR_DCL_PATH, pins, value);
    }
};

class GX1_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML 
{
public:
    GX1_CONNECT_SETUP() :
        UTL_PROPERTY_STRUCT_PINML(DIGITAL_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY)
    {
        // Intentionally left blank
    }
    void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) 
    {
        // Intentionally left blank
    }
    bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
    {
        return true;
    }      
};

void GX1_DRIVER::InitializeConnect()
{
    propMgr = GetPropertyManager();

    RegisterProperty(new GX1_DCL(maxChannels));
    RegisterProperty(new GX1_ALL(maxChannels));
    RegisterProperty(new GX1_CONNECT_SETUP());
}


