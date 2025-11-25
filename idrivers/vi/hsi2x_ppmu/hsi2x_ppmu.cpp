/*************************************************************************\
* (c) Copyright 2018-2018 Ltx-Credence Inc, unpublished work.             *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  All use, disclosure, and/or   *
*   reproduction is prohibited unless authorized in writing by an officer *
*   of Ltx-Credence.  All Rights Reserved.                                *
\*************************************************************************/

///////////////////////////////////////////////////////
// PPMU driver for HSI2x on Pheonix
///////////////////////////////////////////////////////

#ifndef FLT_MAX
#  define FLT_MAX 	1.7e+38 	    /* max value */
#endif

#ifndef MAXDOUBLE
#  define MAXDOUBLE FLT_MAX
#endif

//#define HW_DEBUG
//#define HW_DEBUG_2
//#define IC_DEBUG

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "UTLDriverSupport.h"
#include "hsi2x_ppmu.h"
#include "config/phx_hsi1x/HeliosGlobals.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SiteHelper.h"
#include "../apps/VI.h"
#include "target_name.h"

using namespace LTXC;
using namespace LTXC::PHX_HSI2x::SEG0::CPIN;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

  typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;

  char const IU_NAME[] = "hsi2x_ppmu";

  typedef enum {
    MEAS_TYPE_BIT      = 0x0001,
    MEAS_MODE_BIT      = 0x0002,
    MEAS_RANGE_BIT     = 0x0004,
    MEAS_SAMPLES_BIT   = 0x0008,
    ALL_MEAS_BITS      = MEAS_TYPE_BIT |
                         MEAS_MODE_BIT |
                         MEAS_RANGE_BIT |
                         MEAS_SAMPLES_BIT
  } MEAS_FIELD_MODIFIED;

  typedef enum {
    DBG_CONFIG         = 0x0001,
    DBG_CONNECT        = 0x0002,
    DBG_CLAMP          = 0x0004,
    DBG_FORCE          = 0x0008,
    DBG_MEASURE        = 0x0010,
    DBG_WAVEFORM       = 0x0020,
    DBG_COMPENSATION   = 0x0040,
    DBG_MISC           = 0x0080,
    DBG_ALL            = DBG_CONFIG       |
                         DBG_CONNECT      |
                         DBG_CLAMP        |
                         DBG_FORCE        |
                         DBG_MEASURE      |
                         DBG_WAVEFORM     |
                         DBG_COMPENSATION |
                         DBG_MISC
  } DBG_FIELDS;

  // promote current force or measure range
  bool promoteIRange(
    double range,
    double & actualRange,
    bool userForceRangeFlag)
  {
    double const rng(fabs(range));
    if (userForceRangeFlag) {
      if (rng <= IRANGE_4p096mA)
        actualRange = IRANGE_4p096mA;
      else if (rng <= IRANGE_25mA)
        actualRange = IRANGE_25mA;
      else {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "This current range is not supported on the HSI2xPPMU.",
          NO_SITES,
          FloatS(range),
          __FILE__,
          __LINE__);
        return false;
      }
    } else {
      if (     rng <= IRANGE_4p096uA)
        actualRange = IRANGE_4p096uA;
      else if (rng <= IRANGE_40p96uA)
        actualRange = IRANGE_40p96uA;
      else if (rng <= IRANGE_409p6uA)
        actualRange = IRANGE_409p6uA;
      else if (rng <= IRANGE_4p096mA)
        actualRange = IRANGE_4p096mA;
      else if (rng <= IRANGE_25mA)
        actualRange = IRANGE_25mA;
      else {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "This current range is not supported on the HSI2xPPMU.",
          NO_SITES,
          FloatS(range),
          __FILE__,
          __LINE__);
        return false;
      }
    }
    return true;
  }

  bool promoteVForceRange(
    double range,
    double & actualRange)
  {
    if (range <= MAX_VFORCE_RANGE && range >= MIN_VFORCE_RANGE)
      actualRange = MAX_VFORCE_RANGE;
    else {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "This force voltage range is not supported on the MWPPMU.",
        NO_SITES,
        FloatS(range),
        __FILE__,
        __LINE__);
      return false;
    }
    return true;
  }

  bool promoteVMeasRange(
    double range,
    double & actualRange)
  {
    if (range <= MAX_VMEAS_RANGE && range >= MIN_VMEAS_RANGE)
      actualRange = MAX_VMEAS_RANGE;
    else {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "This measure voltage range is not supported on the MWPPMU.",
        NO_SITES,
        FloatS(range),
        __FILE__,
        __LINE__);
      return false;
    }
    return true;
  }

  // promote current force
  bool promoteIForce(
    double force,
    double range,
    double & actualForce)
  {
    actualForce = force;
    double const rng(fabs(range));
    double const frc(fabs(force));
    if (     rng <= IRANGE_4p096uA) {
      if (frc < IMIN_4p096uA) {
        if (force >= 0.0)
          actualForce = IMIN_4p096uA;
        else
          actualForce = -IMIN_4p096uA;
      }
    } else if (rng <= IRANGE_40p96uA) {
      if (frc < IMIN_40p96uA) {
        if (force >= 0.0)
          actualForce = IMIN_40p96uA;
        else
          actualForce = -IMIN_40p96uA;
      }
    } else if (rng <= IRANGE_409p6uA) {
      if (frc < IMIN_409p6uA) {
        if (force >= 0.0)
          actualForce = IMIN_409p6uA;
        else
          actualForce = -IMIN_409p6uA;
      }
    } else if (rng <= IRANGE_4p096mA) {
      if (frc < IMIN_4p096mA) {
        if (force >= 0.0)
          actualForce = IMIN_4p096mA;
        else
          actualForce = -IMIN_4p096mA;
      }
    } else if (rng <= IRANGE_25mA) {
      if (frc < IMIN_25mA) {
        if (force >= 0.0)
          actualForce = IMIN_25mA;
        else
          actualForce = -IMIN_25mA;
      }
    } else {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "This current range is not supported on the HSI2xPPMU.",
        NO_SITES,
        FloatS(range),
        __FILE__,
        __LINE__);
      return false;
    }
    return true;
  }

  // settling delay in second when forcing voltage
  void getFvSettlingTime(
    double iRange,
    double & accumTime)
  {
    double settlingTime(0);
    if (iRange >= IRANGE_25mA) { // iRange of 40 mA
      settlingTime = 10e-6;
    } else if (iRange >= IRANGE_4p096mA) { // iRange of 4 mA
      settlingTime = 10e-6;
    } else if (iRange >= IRANGE_409p6uA) { // iRange of 400 uA
      settlingTime = 50e-6;
    } else if (iRange >= IRANGE_40p96uA) { // iRnage of 40 uA
      settlingTime = 500e-6;
    } else { // iRange of 4 uA
      settlingTime = 5e-3;
    }
    if (settlingTime > accumTime)
      accumTime = settlingTime;
  }

  class Timer
  {
  private:
    timeval m_startTime;

  public:

    void startTimer()
    { 
      gettimeofday(&m_startTime, NULL);       
    }

    double elapseTime() const
    { 
      timeval stopTime;
      gettimeofday(&stopTime, NULL);
      double elapsedTime;
      elapsedTime = (double)( stopTime.tv_sec - m_startTime.tv_sec ) +
        ( (double)( stopTime.tv_usec - m_startTime.tv_usec ) * 1e-6 ); // us to sec
      return elapsedTime;
    }
  };

  typedef std::map<int, bool> TimeoutStatusMap;
  TimeoutStatusMap timeoutStatusMap;

  bool waitForMeasure(
    const utl_PinSRec& pin,
    int inst,
    double timeoutPerPin)
  {
    bool timeoutStatus(false);
    Core::HWContext hwc;
    Core::Resource rsrc(pin.GetTesterBusResourceItem());

    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());
    Core::RegisterBus &regBus(rsrc.getRegisterBus());

    Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 1 sec timeout.
    if (!hwc.isSimMode())
      adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), (int)(timeoutPerPin * 1000000));
    reg.waitForTag(adcTag);

    if (adcBusy->isSet()) {
      if (!hwc.isSimMode())
        timeoutStatus = true;
      reg.write(ADC_CSR, ADC_CSR_ABORT);
      reg.read(ADC_CSR);
      if (!hwc.isSimMode())
        hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
    } else {
      if (!(reg.read(ADC_ACCUM) & ADC_ACCUM_TRIGGERED)) {
        if (!hwc.isSimMode())
          timeoutStatus = true;
        reg.write(ADC_CSR, ADC_CSR_ABORT);
        reg.read(ADC_CSR);
        if (!hwc.isSimMode())
          hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
      }
    }
    timeoutStatusMap[inst] = timeoutStatus;

    return timeoutStatus;
  }

  bool waitForMeasure(
    utl_IPinML const & pins,
    UTL_SERIALIZER_PHX_ITER & iter,
    double timeout)
  {
    bool timeoutStatus(false);
    utl_IPinMLIter pinItr;
    Core::HWContext hwc;
    const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd() && !timeoutStatus; ++segItr) {
      hwc.getRegister().setResource(*segItr);  // Assure HWC references our instrument.
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());

      reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.
      Core::RegisterBus &regBus((*segItr).getRegisterBus());

      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 1 sec timeout.
      if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), (int) (timeout * 1000000));
      reg.waitForTag(adcTag);

      if (adcBusy->isSet()) {
        if (!hwc.isSimMode())
          timeoutStatus = true;
        reg.write(ADC_CSR, ADC_CSR_ABORT);
        reg.read(ADC_CSR);
        hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
      } else {
        if (!(reg.read(ADC_ACCUM) & ADC_ACCUM_TRIGGERED)) {
          if (!hwc.isSimMode())
            timeoutStatus = true;
          reg.write(ADC_CSR, ADC_CSR_ABORT);
          reg.read(ADC_CSR);
          hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
        }
      }
    }
    utl_IPinML ipins(iter.GetIPinML());
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      timeoutStatusMap[inst] = timeoutStatus;
    }

    return timeoutStatus;
  }

  // HSI1xPPMU is a plugin idriver. It is loaded by our instrument ConfigDriver.
  // This eliminates the "extern C get_<>_driver_instance() method.
  class HSI1xPPMUFactory : public UTL_DRIVER_MANAGER::PluginFactory<HSI2xPPMU_DRIVER> {
  public:
    HSI1xPPMUFactory() : UTL_DRIVER_MANAGER::UTL_DRIVER_MANAGER::PluginFactory<HSI2xPPMU_DRIVER>("hsi2x_ppmu") {
    }
    ~HSI1xPPMUFactory() {}
  };
  HSI1xPPMUFactory myFac;  // Out load-time instantiator. Replaces the extern C get_driver interface.

  //**********************************
  // Property Class Declarations
  //**********************************

  //////////////////////////////
  // Config/Connect Section
  //////////////////////////////

  class HSI2xPPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };

  class HSI2xPPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MAX_IRANGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class HSI2xPPMU_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
  {
  public:
    HSI2xPPMU_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId , usageFlags , maxChannels, VI_CONFIG_CONTINUOUS) 
    {
      AddConstraint(VI_CONFIG_PULSED); // no-opp: not supported but not fault
      AddConstraint(VI_CONFIG_CONTINUOUS);
    }
  };

  class HSI2xPPMU_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HSI2xPPMU_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class HSI2xPPMU_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
  {
  public:
    HSI2xPPMU_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxChannels, VI_DISCONNECTED) 
    {
      AddConstraint(VI_TO_DUT);
      AddConstraint(VI_DISCONNECTED);
    }

  };

  class HSI2xPPMU_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    HSI2xPPMU_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL) 
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE); // no-op - not supported but no fault
      AddConstraint(VI_MODE_VM);
    }
  };

  class HSI2xPPMU_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    HSI2xPPMU_PR_LS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL) 
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE); // no-op: not supported but no fault
    }
  };

  class HSI2xPPMU_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
  {
  public:
    HSI2xPPMU_PR_SWITCH_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId, usageFlags, maxChannels, VI_SWITCH_HOT) 
    {
      AddConstraint(VI_SWITCH_AUTO); // no-op: not supported but no fault
      AddConstraint(VI_SWITCH_HOT);
    }
    // no-op
    void Write (const utl_IPinML& pins, const VISwitchModeM1D& value) {}
  };

  class HSI2xPPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>{
  public:
    HSI2xPPMU_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , maxChannels, VI_GATE_ON) 
    {
      AddConstraint(VI_GATE_ON);      // no-op: not support but no fault
      AddConstraint(VI_GATE_OFF_LOZ); // no-op: not support but no fault
    } 
    // no-op
    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) {}
  };

  class HSI2xPPMU_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HSI2xPPMU_PR_CONNECT_SETUP(
      VI_PR propertyId,
      UTL_PROPERTY_DESCRIPTION usageFlags);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  protected:
    virtual void setConnectHs(
      const utl_IPinML& pins,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode);
    virtual void setConnectHs(
      Core::Register& reg,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode);
 
    // Criteria IDs
    enum CRITERIA_ID
    {
      CRITERIA_ID_NEW_CONNECT_PATH,
      CRITERIA_ID_NEW_CONNECT_MODE,
    };
    UTL_SERIALIZE_CRITERIA criteria;
  };

  class HSI2xPPMU_PR_CONNECT_SETUP_DIAG : public HSI2xPPMU_PR_CONNECT_SETUP
  {
  public:
    HSI2xPPMU_PR_CONNECT_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

  private:
    virtual void setConnectHs(
      const utl_IPinML& pins,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode);
    virtual void setConnectHs(
      Core::Register& reg,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode);
  };

  //////////////////////////////
  // Clamp/Force Section
  //////////////////////////////

  class HSI2xPPMU_PR_VCLAMP_SINGLE: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    HSI2xPPMU_PR_VCLAMP_SINGLE ( int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_BOOL_PM1D (propertyId, usageFlags, maxChannels, true ) {}
  };

  class HSI2xPPMU_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, -DEFAULT_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_ICLAMP;
      max = -DEFAULT_CURRENT;
    }
  };

  class HSI2xPPMU_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = DEFAULT_CURRENT;
      max = MAX_ICLAMP;
    }
  };

  class HSI2xPPMU_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MIN_VCLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VCLAMP;
      max = 0.0;
    }
  };

  class HSI2xPPMU_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MAX_VCLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = 0.0;
      max = MAX_VCLAMP;
    }
  };

  class HSI2xPPMU_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_VFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VFORCE_RANGE; // limit the minimum voltage force to the minimum range
      max = MAX_VFORCE_RANGE; // limit the maximum voltage force to the maximum range
    }
  };

  class HSI2xPPMU_PR_IFORCE_ORG_USER : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_IFORCE_ORG_USER(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_CURRENT) {}
  };

  class HSI2xPPMU_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_IFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_CURRENT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class HSI2xPPMU_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_VFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VFORCE_RANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VCLAMP; // use the larger limit on minimum vrange to avoid validation error
      max = MAX_VCLAMP; // use the larger limit on maximum vrange to avoid validation error
    }
  };

  class HSI2xPPMU_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_IFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxChannels,  DEFAULT_IRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class HSI2xPPMU_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
  {
  public:
    HSI2xPPMU_PR_FORCE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId, usageFlags, maxChannels, VI_FORCE_V) 
    {
      AddConstraint(VI_FORCE_V);
      AddConstraint(VI_FORCE_I);
    }
  };

  class HSI2xPPMU_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force voltage setup
  {
  public:    
    HSI2xPPMU_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    // The structure-based properties have no cache unless the developer implements one.
    // The description needs also UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system
    // features a bus sequencer (X-series) and for  some reason this particular instrument does 
    // not support it (X-series digital) or this  property does read-modify-write.

    // Validation against pins. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // This is the Do-It! method. This function may end up very long so please implement the separate 
    // tasks (if too many or too long) in separate functions.
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  protected:
    virtual bool validateVForceAgainstVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    virtual bool validateVForceVRangeIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    virtual bool validateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;

    virtual void setForceVWithRange(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);
    virtual void setForceVWithIClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);
    virtual void setIClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);
    virtual void setVoltage(
      Core::Register& reg,
      double vForce);
    virtual void setVoltage(
      Core::Register& reg,
      double vForce,
      double iClamp);

    // Criteria IDs
    enum CRITERIA_ID
    {
      CRITERIA_ID_FORCE_TYPE,   // V or I
      CRITERIA_ID_FORCE_VALUE,
      CRITERIA_ID_FORCE_VRANGE,
      CRITERIA_ID_ICLAMP_MIN,
      CRITERIA_ID_ICLAMP_MAX,
      CRITERIA_ID_CONNECT_MODE, // Local, remote, VM, etc.
    };
    UTL_SERIALIZE_CRITERIA criteria;

  };//class HSI2xPPMU_PR_FORCEV_SETUP;

  class HSI2xPPMU_PR_FORCEV_SETUP_DIAG : public HSI2xPPMU_PR_FORCEV_SETUP
  {
  public:
    HSI2xPPMU_PR_FORCEV_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

  private:
    virtual void setVoltage(
      Core::Register& reg,
      double vForce);
    virtual void setVoltage(
      Core::Register& reg,
      double vForce,
      double iClamp);
  };

  class HSI2xPPMU_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force current setup
  {
  public:
    HSI2xPPMU_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, bool userForceRangeFlag = true);

    virtual bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value); 

  protected:
    virtual bool validateIForceAgainstIRange(
      const utl_IPinML& pins,
      const UTL_VI_FORCEI_SETUP_STRUCT& st) const;

    virtual void setForceIWithRange(
      const utl_IPinML& pins,
      const UTL_VI_FORCEI_SETUP_STRUCT& st);
    virtual void setForceIWithClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEI_SETUP_STRUCT& st);
    virtual void setVClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEI_SETUP_STRUCT& st);
    virtual bool setCurrent(
      Core::HWContext & hwc,
      double iForce,
      double iRange,
      double vClampMax,
      double vClampMin,
      VI_MEASURE_TYPE measType);

    // Criteria IDs
    enum CRITERIA_ID
    {
      CRITERIA_ID_FORCE_TYPE,   // V or I
      CRITERIA_ID_MEASURE_TYPE,
      CRITERIA_ID_FORCE_VALUE,
      CRITERIA_ID_FORCE_IRANGE,
      CRITERIA_ID_MEASURE_IRANGE,
      CRITERIA_ID_VCLAMP_MIN,
      CRITERIA_ID_VCLAMP_MIN_CACHE,
      CRITERIA_ID_VCLAMP_MAX,
      CRITERIA_ID_VCLAMP_MAX_CACHE,
      CRITERIA_ID_CONNECT_MODE, // Local, remote, VM, etc.
      CRITERIA_ID_FORCE_ORG_USER_VALUE,
    };
    UTL_SERIALIZE_CRITERIA criteria;

  private:
    bool userForceRangeFlag;
  };//class HSI2xPPMU_PR_FORCEI_SETUP;

  class HSI2xPPMU_PR_FORCEI_SETUP_DIAG : public HSI2xPPMU_PR_FORCEI_SETUP
  {
  public:
    HSI2xPPMU_PR_FORCEI_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

  private:
    virtual bool setCurrent(
      Core::HWContext & hwc,
      double iForce,
      double iRange,
      double vClampMax,
      double vClampMin,
      VI_MEASURE_TYPE measType);
  };

  //////////////////////////////
  // Measure Section
  //////////////////////////////

  class HSI2xPPMU_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
  {
  public:   
    HSI2xPPMU_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags); 

    void Write(const utl_IPinML& pins, const int& value); 

  private:
    void setMeasInit(
      const utl_IPinML& pins,
      VI_MEASURE_TYPE measType,
      VI_FORCE_TYPE forceType,
      double actualMeasRange,
      bool isMeasRangeChanged);
    void setMeasInit(
      const utl_PinSRec& pin,
      VI_MEASURE_TYPE measType,
      VI_FORCE_TYPE forceType,
      double actualMeasRange,
      bool isMeasRangeChanged);

    // Criteria IDs
    enum CRITERIA_ID
    {
      CRITERIA_ID_MEASURE_TYPE, // V or I
      CRITERIA_ID_FORCE_TYPE, // V or I
      CRITERIA_ID_MEASURE_VRANGE,
      CRITERIA_ID_MEASURE_VRANGE_CACHE,
      CRITERIA_ID_MEASURE_IRANGE,
      CRITERIA_ID_MEASURE_IRANGE_CACHE,
    };
    UTL_SERIALIZE_CRITERIA criteria;
  };

  class HSI2xPPMU_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:   
    HSI2xPPMU_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write (const utl_IPinML& pins, const int& value);
  };

  class HSI2xPPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_INVALID_MEASURE_VALUE) {}
  };

  class HSI2xPPMU_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
  {
  public:
    HSI2xPPMU_PR_MEASURE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId, usageFlags, maxChannels, VI_MEASURE_I) 
    {
      AddConstraint(VI_MEASURE_I);
      AddConstraint(VI_MEASURE_V);
    }   
  };

  class HSI2xPPMU_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, MAX_VMEAS_RANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VMEAS_RANGE;
      max = MAX_VMEAS_RANGE;
    }
  };

  class HSI2xPPMU_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_IRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class HSI2xPPMU_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
  {
  public:
    HSI2xPPMU_PR_MEASURE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId, usageFlags, maxChannels, VI_MEASURE_AVERAGE)
    {
      AddConstraint(VI_MEASURE_AVERAGE);
      //AddConstraint(VI_MEASURE_SAMPLES);
    }   
  };

  class HSI2xPPMU_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
  {
  public:
    HSI2xPPMU_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId, usageFlags, maxChannels, VI_FILTER_BYPASS)  
    {
      AddConstraint(VI_FILTER_BYPASS);
      AddConstraint(VI_FILTER_LOW_PASS); // not supported but no fault
    }   
  };

  class HSI2xPPMU_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , maxChannels, DEFAULT_FILTER_FREQUENCY)  {}
  };

  class HSI2xPPMU_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
  {
  public:
    HSI2xPPMU_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId, usageFlags, MEASURE_PARALLEL)
    {
      AddConstraint(MEASURE_PARALLEL);
      AddConstraint(MEASURE_SERIAL);
    }   
  };

  class HSI2xPPMU_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, MEASURE_DELAY) {}
    // TBD: need to figure out the min/max delay for HSI2xPPMU
    void GetConstraints(double& min, double& max) const
    { 
      min = MEASURE_DELAY;
      max = MEASURE_DELAY;
    }
  };

  class HSI2xPPMU_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    HSI2xPPMU_PR_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MEASURE_SAMPLES) {}
    void GetConstraints(unsigned int & min, unsigned int& max) const 
    {
      min = MIN_MEASURE_SAMPLES;
      max = MAX_MEASURE_SAMPLES;
    }
  };

  class HSI2xPPMU_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0)  {} 

    void Read (const utl_IPinML& pins, FloatM1D& results);
  };

  class HSI2xPPMU_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    HSI2xPPMU_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, 0)  {} 

    void Read(const utl_IPinML& pins, UnsignedM1D& results);
  };

  typedef std::vector<double> MeasuredSamples; // per-pin measured smaples
  // map <pin index, MeasuredSamples>
  typedef std::map<int, MeasuredSamples> MeassuredSampleMap;
  MeassuredSampleMap measuredSampleMap;

  class HSI2xPPMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HSI2xPPMU_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    virtual bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    virtual void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  protected:
    virtual void startMeasure(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void startAtomicMeasure(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void setMeasureRange(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void setMeasureSamples(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void measureAvgSamples(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    virtual void setMeasRange(
      const utl_IPinML& pins,
      VI_MEASURE_TYPE measType,
      VI_FORCE_TYPE forceType,
      bool isVRange,
      double actualMeasRange);
    virtual void setMeasRange(
      const utl_PinSRec& pin,
      VI_MEASURE_TYPE measType,
      VI_FORCE_TYPE forceType,
      bool isVRange,
      double actualMeasRange);
    virtual void checkCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      unsigned int & measFieldModified);
    void checkCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int & measFieldModified);
    virtual void setMeasure(
      utl_IPinML const & pins,
      UTL_SERIALIZER_PHX_ITER & iter,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
    virtual void setMeasure(
      const utl_PinSRec & pin,
      int inst,
      double timeoutPerPin,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
    virtual void updateCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
    virtual void updateCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      unsigned int measFieldModified);

  private:
     // Criteria IDs for startMeasure, startAtomicMeasure, and measureAvgSamples
    enum CRITERIA_ID
    {
      CRITERIA_ID_MEASURE_TYPE,
      CRITERIA_ID_MEASURE_MODE,
      CRITERIA_ID_MEASURE_RANGE,
      CRITERIA_ID_MEASURE_SAMPLES,
      CRITERIA_ID_FORCE_TYPE,
      CRITERIA_ID_IFORCE_RANGE,
    };

    // Criteria ID for setMeasureRange
    enum CRITERIA_ID_MR 
    {
      CRITERIA_ID_MEASURE_RANGE_MR,
      CRITERIA_ID_FORCE_TYPE_MR,
      CRITERIA_ID_IFORCE_RANGE_MR,
    };

    UTL_SERIALIZE_CRITERIA StartMeasureVCriteria;
    UTL_SERIALIZE_CRITERIA StartMeasureICriteria;
    UTL_SERIALIZE_CRITERIA MeasureVAverageCriteria;
    UTL_SERIALIZE_CRITERIA MeasureIAverageCriteria;
    UTL_SERIALIZE_CRITERIA MeasureVSamplesCriteria;
    UTL_SERIALIZE_CRITERIA MeasureISamplesCriteria;
    UTL_SERIALIZE_CRITERIA SetVRangeCriteria;
    UTL_SERIALIZE_CRITERIA SetIRangeCriteria; 
  };

  class HSI2xPPMU_PR_MEASURE_SETUP_DIAG : public HSI2xPPMU_PR_MEASURE_SETUP
  {
  public:
    HSI2xPPMU_PR_MEASURE_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

  private:
    virtual void setMeasure(
      utl_IPinML const & pins,
      UTL_SERIALIZER_PHX_ITER & iter,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
    virtual void setMeasure(
      const utl_PinSRec & pin,
      int inst,
      double timeoutPerPin,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
  };

  //////////////////////////////
  // Compensation Section
  //////////////////////////////

  class HSI2xPPMU_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
  {
  public:   
    HSI2xPPMU_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    // no-op: not supported but no fault
    void Write(const utl_IPinML& pins, const int& value) {}
  };

  //////////////////////////////
  // Misc Section 
  //////////////////////////////

  class HSI2xPPMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    HSI2xPPMU_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, DEFAULT_TIMEOUT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_TIMEOUT;
      max = MAX_TIMEOUT;
    }
  };

  class HSI2xPPMU_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
  {
  public:   
    HSI2xPPMU_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value); 
  };

  class HSI2xPPMU_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:   
    HSI2xPPMU_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value); 
  };

  class HSI2xPPMU_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
  {
  public:
    HSI2xPPMU_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
 
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  };

  class HSI2xPPMU_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HSI2xPPMU_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_DUTY_CYCLE_CREDIT) {}
 
    void Read(const utl_IPinML& pins, FloatM1D& value); 
  };

  class HSI2xPPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:   
    HSI2xPPMU_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const; 
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class HSI2xPPMU_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
  {
  public:
    HSI2xPPMU_PR_ACCURACY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (propertyId, usageFlags, maxChannels, VI_ACCURACY_HIGH) 
    {
      AddConstraint(VI_ACCURACY_HIGH);
      //AddConstraint(VI_ACCURACY_LOW); // not support but no fault
    }
    void Write (const utl_IPinML& pins, const VIAccuracyM1D& value) {}
  };

  class HSI2xPPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:   
    HSI2xPPMU_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    void Write (const utl_IPinML& pins, const int& value); 

  private:
    void setInit(const utl_IPinML& pins);
  };

  //**********************************
  // Caching Variable Declarations
  //**********************************

  // Config/Connect
  static HSI2xPPMU_PR_CONFIG_V*              PrConfigV                   = NULL;
  static HSI2xPPMU_PR_CONFIG_I*              PrConfigI                   = NULL;
  static HSI2xPPMU_PR_CONFIG_MODE*           PrConfigMode                = NULL;
  static HSI2xPPMU_PR_CONNECT_PATH*          PrConnectPath               = NULL;
  static HSI2xPPMU_PR_HS_CONNECT_MODE*       PrHsConnectMode             = NULL;
  static HSI2xPPMU_PR_LS_CONNECT_MODE*       PrLsConnectMode             = NULL;
  static HSI2xPPMU_PR_SWITCH_MODE*           PrSwitchMode                = NULL;
  static HSI2xPPMU_PR_GATE_STATE*            PrGateState                 = NULL;

  // Clamp/Force
  static HSI2xPPMU_PR_ICLAMP_MIN*            PrIClampMin                 = NULL;
  static HSI2xPPMU_PR_ICLAMP_MAX*            PrIClampMax                 = NULL;
  static HSI2xPPMU_PR_VCLAMP_MIN*            PrVClampMin                 = NULL;
  static HSI2xPPMU_PR_VCLAMP_MAX*            PrVClampMax                 = NULL;
  static HSI2xPPMU_PR_VFORCE*                PrVForce                    = NULL;
  static HSI2xPPMU_PR_VFORCE_RANGE*          PrVForceRange               = NULL;
  static HSI2xPPMU_PR_IFORCE_ORG_USER*       PrIForceOrgUser             = NULL;
  static HSI2xPPMU_PR_IFORCE*                PrIForce                    = NULL;
  static HSI2xPPMU_PR_IFORCE_RANGE*          PrIForceRange               = NULL;
  static HSI2xPPMU_PR_FORCE_TYPE*            PrForceType                 = NULL;

  // Measure
  static HSI2xPPMU_PR_INVALID_MEASURE_VALUE* PrMeasureInvalid            = NULL; 
  static HSI2xPPMU_PR_MEASURE_TYPE*          PrMeasureType               = NULL;  
  static HSI2xPPMU_PR_MEASURE_VRANGE*        PrMeasureVRange             = NULL; 
  static HSI2xPPMU_PR_MEASURE_IRANGE*        PrMeasureIRange             = NULL;
  static HSI2xPPMU_PR_MEASURE_MODE*          PrMeasureMode               = NULL; 
  static HSI2xPPMU_PR_MEASURE_SAMPLES*       PrMeasureSamples            = NULL;
  static HSI2xPPMU_PR_MEASURE_DELAY*         PrMeasureDelay              = NULL;  
  static HSI2xPPMU_PR_MEASURE_METHOD*        PrMeasureMethod             = NULL;
  static HSI2xPPMU_PR_MEASURE_FILTER_TYPE*   PrMeasureFilterType         = NULL;
  static HSI2xPPMU_PR_MEASURE_FILTER_FREQUENCY* PrMeasureFilterFrequency = NULL;
  static HSI2xPPMU_PR_MEASURE_SETUP*         PrMeasureSetup              = NULL;

  // Misc
  static HSI2xPPMU_PR_TIMEOUT*               PrTimeout                   = NULL;
  static HSI2xPPMU_PR_ACCURACY*              PrAccuracy                  = NULL;

#ifdef IC_DEBUG

  void readIclampHwDbg(
    const std::string & msg,
    const utl_IPinML& pins,
    VI_MEASURE_TYPE measType,
    VI_FORCE_TYPE forceType,
    double actualMeasRange)
  {
    Core::HWContext hwc;
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, rsrc);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource().getFirstResourceItem());

      unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
      double const iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
      bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
      bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
      std::cout << msg
        << " pin=" << (*pinItr).GetResourceName()
        << " measType=" << (measType == VI_MEASURE_I ? "I" : "V")
        << " forceType=" << (forceType == VI_FORCE_I ? "I" : "V")
        << " mrange=" << actualMeasRange
        << " iClamp=" << iClamp
        << " iSinkEnable=" << iSinkEnable
        << " iSrcEnable=" << iSrcEnable
        << std::endl;
    }
  }

  void readIclampHwDbg(
    const std::string & msg,
    const utl_PinSRec& pin,
    VI_MEASURE_TYPE measType,
    VI_FORCE_TYPE forceType,
    double actualMeasRange)
  {
    Core::HWContext hwc;
    Core::Resource rsrc(pin.GetTesterBusResourceItem());
    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
      double const iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
      bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
      bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
      std::cout << msg
        << " pin=" << pin.GetResourceName()
        << " measType=" << (measType == VI_MEASURE_I ? "I" : "V")
        << " forceType=" << (forceType == VI_FORCE_I ? "I" : "V")
        << " mrange=" << actualMeasRange
        << " iClamp=" << iClamp
        << " iSinkEnable=" << iSinkEnable
        << " iSrcEnable=" << iSrcEnable
        << std::endl;
    }
  }

#endif

#ifdef HW_DEBUG

  void readHwStatus(
    unsigned int dbgFields,
    std::string const & func,
    const utl_PinSRec& pin)
  {
    unsigned int const inst(pin.GetInstance());
    std::cout << func << ", inst = " << inst << std::endl;

    Core::HWContext hwc;
    Core::Resource rsrc(pin.GetTesterBusResourceItem());

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());
    Core::RegisterBus &regBus(rsrc.getRegisterBus());

    Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
    if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1e6);
    reg.waitForTag(adcTag);
    //std::cout << "LVL_STATUS = " << reg.read(LVL_STATUS) << std::endl;

    unsigned pmuCfg(reg.read(PMU_CFG));
    unsigned chPmuCtl(reg.read(PE_CH_PMU_CTL));
    unsigned dutConnect((reg.read(DUT_CONNECT) & DUT_CONNECT_PMU_CON) >> DUT_CONNECT_PMU_CON_OFFSET);

    // Connect
    if (dbgFields & DBG_CONNECT) {
      std::cout << "  Connect: ";
      if (dutConnect == 0)
        std::cout << "Disconnect";
      else if (dutConnect == 1) 
        std::cout << "VM";
      else if (dutConnect == 2)
        std::cout << "LOCAL";
      else if (dutConnect == 3) 
        std::cout << "REMOTE";
      else
        std::cout << "Disconnect";
      std::cout << std::endl;
    }
    // Clamp
    if (dbgFields & DBG_CLAMP) {
      if (pmuCfg & PMU_CFG_FVFI) { // force current, vclamp
        int const hwVal(reg.read(PMU_VC_REF));
        double const vClampVch(convertSignInt2Double(
          (hwVal & PMU_VC_REF_VCH) >> PMU_VC_REF_VCH_OFFSET,
          PMU_VC_REF_VCH_LSB,
          PMU_VC_REF_VCH >> PMU_VC_REF_VCH_OFFSET));
        double const vClampVcl(convertSignInt2Double(
          (hwVal & PMU_VC_REF_VCL) >> PMU_VC_REF_VCL_OFFSET,
          PMU_VC_REF_VCL_LSB,
          PMU_VC_REF_VCL >> PMU_VC_REF_VCL_OFFSET));
        std::cout << "  ClampHi: ";
	std::cout << vClampVch << " V";
        std::cout << "  ClampLo: ";
	std::cout << vClampVcl << " V";
      } else { // force voltage, iclamp
        double const imRange(getIMeasRange((reg.read(PE_CH_ANALOG_CTL) & PE_CH_ANALOG_CTL_IM) >> PE_CH_ANALOG_CTL_IM_OFFSET));
        double iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
        std::cout << "  Clamp: ";
        std::cout << iClamp << " A";
      }
      std::cout << ", ";
      unsigned int pmuFv((chPmuCtl & PE_CH_PMU_CTL_SEL_PMU_FV) >> PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET);
      if (pmuFv == 0)
        std::cout << "PMU FV: F-Gnd";
      else if (pmuFv == 1)
        std::cout << "PMU FV: F0";
      else if (pmuFv == 2)
        std::cout << "PMU FV: F1";
      else if (pmuFv == 3)
        std::cout << "PMU FV: F2";
      else if (pmuFv == 4)
        std::cout << "PMU FV: Sense";
      else if (pmuFv == 5)
        std::cout << "PMU FV: Clamp-N";
      else if (pmuFv == 6)
        std::cout << "PMU FV: Clamp-P";
      else if (pmuFv == 7)
        std::cout << "PMU FV: AN_IN";
      std::cout << ", ";
      unsigned int iclSink((chPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) >> PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET);
      if (iclSink == 0)
        std::cout << "ICL SINK: Clamp-N";
      else if (iclSink == 1)
        std::cout << "ICL SINK: F2";
      else if (iclSink == 2)
        std::cout << "ICL SINK: FI-Zero";
      else if (iclSink == 3) 
        std::cout << "ICL SINK: VEE";
      std::cout << ", ";
      unsigned int iclSource((chPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) >> PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET);
      if (iclSource == 0)
        std::cout << "ICL SOURCE: Clamp-P";
      else if (iclSource == 1)
        std::cout << "ICL SOURCE: F2";
      else if (iclSource == 2)
        std::cout << "ICL SOURCE: FI-Zero";
      else if (iclSource == 3) 
        std::cout << "ICL SOURCE: VCC";
      std::cout << std::endl;
    }
    // Force 
    if (dbgFields & DBG_FORCE) {
      std::cout << "  Force: ";
      if (pmuCfg & PMU_CFG_FVFI) { // force current
        double iRange(getIForceRange(reg.read(PE_CH_ANALOG_CTL) & PE_CH_ANALOG_CTL_SEL_MI_0_4));
        double iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
        double iForce(convertSignInt2Double(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL));
        std::cout << iForce << " A";
      } else { // force voltage
        double vForce(convertSignInt2Double(reg.read(PMU_FV_REF), PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
        std::cout << vForce << " V";
      }
      std::cout << std::endl;
    }

    // Measure 
    if (dbgFields & DBG_MEASURE) {
      std::cout << "  Measure: ";
      if (pmuCfg & PMU_CFG_MVMI) {
        unsigned int iRangeSel((reg.read(PE_CH_ANALOG_CTL) & PE_CH_ANALOG_CTL_IM) >> PE_CH_ANALOG_CTL_IM_OFFSET);
        std::cout << "IRange=" << getIMeasRange(iRangeSel);
      } else {
        std::cout << "VRange=" << DEFAULT_VMEAS_RANGE;
      }
      std::cout << ", ";
      unsigned int measSamples(((reg.read(ADC_CSR) & ADC_CSR_SMPL) >> ADC_CSR_SMPL_OFFSET) + DEFAULT_MEASURE_SAMPLES);
      std::cout << "MeasSamples=" << measSamples;
      std::cout << ", ";
      unsigned int const cenMonCtl(reg.read(PE_CEN_MON_CTL));
      if (cenMonCtl & PE_CEN_MON_CTL_AUX_MON_OE)
        std::cout << "AuxMonOe=Active";
      else
        std::cout << "AuxMonOe=HiZ";
      std::cout << ", ";
      unsigned int chMonCtl(reg.read(PE_CH_MON_CTL));
      unsigned int chMonCtlN((chMonCtl & PE_CH_MON_CTL_SEL_AUX_MON_N) >> PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET);
      unsigned int chMonCtlP((chMonCtl & PE_CH_MON_CTL_SEL_AUX_MON_P) >> PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET);
      if (chMonCtlN == 0)
        std::cout << "AuxMonN=DG";
      else if (chMonCtlN == 1)
        std::cout << "AuxMonN=An-V-Ref";
      else if (chMonCtlN == 2)
        std::cout << "AuxMonN=An-V-Ref";
      else if (chMonCtlN == 3)
        std::cout << "AuxMonN=MI-0-04-Raw-N";
      else if (chMonCtlN == 4)
        std::cout << "AuxMonN=S-Gnd";
      else if (chMonCtlN == 5)
        std::cout << "AuxMonN=F-Gnd";
      else if (chMonCtlN == 6)
        std::cout << "AuxMonN=Int-ES";
      else if (chMonCtlN == 7)
        std::cout << "AuxMonN=Ref-Gnd";

      std::cout << ", ";
      if (chMonCtlP == 0)
        std::cout << "AuxMonP=Sense";
      else if (chMonCtlP == 1)
        std::cout << "AuxMonP=MI4";
      else if (chMonCtlP == 2)
        std::cout << "AuxMonP=MI-0-4";
      else if (chMonCtlP == 3)
        std::cout << "AuxMonP=MI-0-4-Raw-P";
      else if (chMonCtlP == 4)
        std::cout << "AuxMonP=N/A";
      else if (chMonCtlP == 5)
        std::cout << "AuxMonP=N/A";
      else if (chMonCtlP == 6)
        std::cout << "AuxMonP=Int-EF";
      else if (chMonCtlP == 7)
        std::cout << "AuxMonP=An-Diag";
      std::cout << std::endl;
    }
  }
#endif

#ifdef HW_DEBUG_2
  void readHwStatus_v2(
    unsigned int dbgFields,
    std::string const & func,
    const utl_PinSRec& pin)
  {
    unsigned int const inst(pin.GetInstance());
    std::cout << func << ", inst = " << inst << std::endl;
    

    Core::HWContext hwc;
    Core::Resource rsrc(pin.GetTesterBusResourceItem());

    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());
    Core::RegisterBus &regBus(rsrc.getRegisterBus());

    Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
    if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1e6);
    reg.waitForTag(adcTag);
    //std::cout << "LVL_STATUS = " << reg.read(LVL_STATUS) << std::endl;

    std::cout
      << std::hex 
#if 0
      //<< ", PE_CH_F2_LVL = 0x" << (reg.read(PE_CH_F2_LVL) & 0xFFFF) 
      << ", PMU_FI_REF = 0x" << reg.read(PMU_FI_REF)
      << ", PMU_VC_REF = 0x" << reg.read(PMU_VC_REF)
      << ", PMU_VC_COR = 0x" << reg.read(PMU_VC_COR)
      << "\n"
#endif
      << ", PE_CH_PMU_CTL = 0x" << reg.read(PE_CH_PMU_CTL)
      << ", PE_CH_ANALOG_CTL = 0x" << reg.read(PE_CH_ANALOG_CTL)
      << ", PE_CH_DIAG = 0x" << reg.read(PE_CH_DIAG)
      << "\n"
      << ", PE_CH_ICLAMP_DPC_CTL = 0x" << reg.read(PE_CH_ICLAMP_DPC_CTL)
      << ", PE_CH_LVL_SEL_PMU_CTL = 0x" << reg.read(PE_CH_LVL_SEL_PMU_CTL)
      << ", PE_CH_PWR_DN1 = 0x" << reg.read(PE_CH_PWR_DN1)
      << "\n"
      << ", PE_CH_PWR_DN2 = 0x" << reg.read(PE_CH_PWR_DN2)
      << ", PE_CH_PWR_DN3 = 0x" << reg.read(PE_CH_PWR_DN3)
      << ", PE_CEN_CHIP_ID = 0x" << reg.read(PE_CEN_CHIP_ID)
      << ", PE_CEN_MON_CTL = 0x" << reg.read(PE_CEN_MON_CTL)
      << "\n"
      << ", PE_CEN_PWR_CTL = 0x" << reg.read(PE_CEN_PWR_CTL)
      << ", PE_CEN_PWR_DN1 = 0x" << reg.read(PE_CEN_PWR_DN1)
      << ", PE_CH_FLG_STAT = 0x" << reg.read(PE_CH_FLG_STAT)
      << std::dec
      << std::endl;
#if 0
      reg.write(ADC_CAL_P, 20);
      std::cout << std::hex << "ADC_CAL = 0x" << reg.read(ADC_CAL) << std::dec << std::endl;
      std::cout << std::hex << "ADC_CAL = 0x" << reg.read(ADC_CAL) << std::dec << std::endl;
      std::cout << std::hex << "ADC_CAL = 0x" << reg.read(ADC_CAL) << std::dec << std::endl;
      std::cout << std::hex << "ADC_CAL = 0x" << reg.read(ADC_CAL) << std::dec << std::endl;
#endif
  }
#endif

#ifdef HW_DEBUG
  void readCaches_v2(
    unsigned int dbgFields,
    std::string const & func,
    const utl_PinSRec& pin)
  {
    unsigned int const inst(pin.GetInstance());
    std::cout << func << ", inst = " << inst << std::endl;
    
    VI_FORCE_TYPE forceType(PrForceType->GetCache(inst));
    VI_MEASURE_TYPE measType(PrMeasureType->GetCache(inst));
    double const iFRange(PrIForceRange->GetCache(inst));
    double const iMRange(PrMeasureIRange->GetCache(inst));

    std::cout
      << ", ForceType = " << (forceType == VI_FORCE_V ? "V" : "I")
      << ", measType = " << (measType == VI_MEASURE_V ? "V" : "I")
      << ", iFRange = " << iFRange
      << ", iMRange = " << iMRange
      << std::endl;
  }
#endif

#ifdef HW_DEBUG
  void readHwStatus(
    unsigned int dbgFields,
    std::string const & func,
    const utl_IPinML& pins)
  {
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); pinItr++)
      readHwStatus(dbgFields, func, *pinItr);
  }
#endif

#ifdef HW_DEBUG_2
  void readHwStatus_v2(
    unsigned int dbgFields,
    std::string const & func,
    const utl_IPinML& pins)
  {
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); pinItr++)
      readHwStatus_v2(dbgFields, func, *pinItr);
  }
#endif

#ifdef HW_DEBUG
  void readCaches_v2(
    unsigned int dbgFields,
    std::string const & func,
    const utl_IPinML& pins)
  {
    for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); pinItr++)
      readCaches_v2(dbgFields, func, *pinItr);
  }
#endif

} // end of namespace

UTL_DRIVER *get_hsi2x_ppmu_driver_instance();
int HSI2xPPMU_DRIVER::_txHWType = 0;
int HSI2xPPMU_DRIVER::_rxHWType = 0;

// HSI2xPPMU_DRIVER class
HSI2xPPMU_DRIVER::HSI2xPPMU_DRIVER() :
  UTL_DRIVER("hsi2x_ppmu", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  // Register same HWtype
  Core::Resource hsi2xAllTxRsrc(Helios::UTL_HWTYPE_HSI2x_TX);
  if (hsi2xAllTxRsrc.any()) { // complete board with all modules
    _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_TX);
  } else {
    Core::Resource hsi2xPgenTxRsrc(Helios::UTL_HWTYPE_HSI2x_PGEN_TX);
    if (hsi2xPgenTxRsrc.any()) { // board with SV3D module only
      _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PGEN_TX);
    } else {
      Core::Resource hsi2xPmuTxRsrc(Helios::UTL_HWTYPE_HSI2x_PMU_TX);
      if (hsi2xPmuTxRsrc.any()) { // board with PMU module only
        _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PMU_TX);
      } else { // board without SV3D and PMU modules
        _txHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_MBD_TX);
      }
    }
  }
  Core::Resource hsi2xAllRxRsrc(Helios::UTL_HWTYPE_HSI2x_RX);
  if (hsi2xAllRxRsrc.any()) { // complete board with all modules
    _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_RX);
  } else {
    Core::Resource hsi2xPgenRxRsrc(Helios::UTL_HWTYPE_HSI2x_PGEN_RX);
    if (hsi2xPgenRxRsrc.any()) { // board with SV3D module only
      _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PGEN_RX);
    } else {
      Core::Resource hsi2xPmuRxRsrc(Helios::UTL_HWTYPE_HSI2x_PMU_RX);
      if (hsi2xPmuRxRsrc.any()) { // board with PMU module only
        _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_PMU_RX);
      } else { // board without SV3D and PMU modules
        _rxHWType = RegisterHardwareType(Helios::UTL_HWTYPE_HSI2x_MBD_RX);
      }
    }
  }
  propMgr = GetPropertyManager();
}

////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class HSI2xPPMU_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

  HSI2xPPMU_GDT_Instrument(int hw_type) : UTL_VI_GDT_Instrument(hw_type) { }

  ~HSI2xPPMU_GDT_Instrument() { }

  virtual void InitializeSpecific(void);
};

void HSI2xPPMU_GDT_Instrument::InitializeSpecific( void )
{
  const	char *xmlFile = "HSI2xPPMU.xml" ;

  //    printf( "\n *****     Initialize Specific HSI2xPPMU_GDT_Instrument\n" );

  //
  //    register the GDT panel for the hardware type
  //
  RegisterPanel(
    IU_NAME,
    VI_GDT_PANEL_MAIN,
    new UTL_GDT_PANEL("GDT_HSI2xPPMU_Link", xmlFile, "HSI2xPPMU", GetHardwareType())); 

  //
  //    register the all possible enum values for this physical GDT instrument
  //

  //    force types
  //
  StringS1D forceTypes(2) ;
  forceTypes[ 0 ] = "VI_FORCE_V";
  forceTypes[ 1 ] = "VI_FORCE_I";
  LoadEnums(VI_GDT_PR_FORCE_TYPE, forceTypes);

  //    connect paths enums
  //
  LoadEnum(VI_GDT_PR_CONNECT_PATH,  0, "VI_TO_DUT",       VI_TO_DUT);       // DUT
  LoadEnum(VI_GDT_PR_CONNECT_PATH,  1, "VI_DISCONNECTED", VI_DISCONNECTED); // DISCONNECTED

  //    connect HS mode enums
  //
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",   VI_MODE_LOCAL);  // LOCAL
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE",  VI_MODE_REMOTE); // REMOTE
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 2, "VI_MODE_VM",      VI_MODE_VM);     // VM

  //    connect LS mode enums
  //
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL",  VI_MODE_LOCAL);  // LOCAL
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE); // REMOTE

  //    measure method enums
  //
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL); //	PARALLEL
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);   //	SERIAL

  //    switch mode
  //
  LoadEnum(VI_GDT_PR_SWITCH_MODE, 0, "VI_SWITCH_HOT", VI_SWITCH_HOT);  //  HOT only

  //    gate state enums
  //
  LoadEnum(VI_GDT_PR_GATE_STATE, 0, "VI_GATE_ON",      VI_GATE_ON);      // ON 
  LoadEnum(VI_GDT_PR_GATE_STATE, 1, "VI_GATE_OFF_LOZ", VI_GATE_OFF_LOZ); // OFF_LOZ

  //    filter type enums
  //
  LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS",   VI_FILTER_BYPASS );   // BYPASS
  LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 1, "VI_FILTER_LOW_PASS", VI_FILTER_LOW_PASS ); // LOW PASS

  //    accuracy enums
  //
  LoadEnum(VI_GDT_PR_ACCURACY,  0, "VI_ACCURACY_HIGH", VI_ACCURACY_HIGH); // ACCURACY HIGH

  //	measure types
  //
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_I", VI_MEASURE_I); // MEASURE I
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V", VI_MEASURE_V); // MEASURE V
}

void HSI2xPPMU_DRIVER::Initialize(UTL_DRIVER_MODE mode )
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  const std::string &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int maxChannels(translator.getMaxPhysicalSlotsPerCage() * Helios::MAX_DUTCHANNELS_PER_BOARD);

  // Register properties here.

  //--------Config/Connect

  // individual properties
  RegisterProperty (PrConfigV = new HSI2xPPMU_PR_CONFIG_V(
    VI_PR_CONFIG_V, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels)); 
  RegisterProperty (PrConfigI = new HSI2xPPMU_PR_CONFIG_I(
    VI_PR_CONFIG_I, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty (PrConfigMode = new HSI2xPPMU_PR_CONFIG_MODE(
    VI_PR_CONFIG_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

  // individual properties
  RegisterProperty(PrConnectPath = new HSI2xPPMU_PR_CONNECT_PATH(
    VI_PR_CONNECT_PATH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrHsConnectMode = new HSI2xPPMU_PR_HS_CONNECT_MODE(
    VI_PR_HS_CONNECT_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrLsConnectMode = new HSI2xPPMU_PR_LS_CONNECT_MODE(
    VI_PR_LS_CONNECT_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrSwitchMode = new HSI2xPPMU_PR_SWITCH_MODE(
    VI_PR_SWITCH_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY), maxChannels));
  RegisterProperty(PrGateState = new HSI2xPPMU_PR_GATE_STATE(
    VI_PR_GATE_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY), maxChannels));

  //--------Clamp/Force

  // individual properties for Clamp
  RegisterProperty(PrIClampMin = new HSI2xPPMU_PR_ICLAMP_MIN(
    VI_PR_ICLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrIClampMax = new HSI2xPPMU_PR_ICLAMP_MAX(
    VI_PR_ICLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(new HSI2xPPMU_PR_VCLAMP_SINGLE(
    VI_PR_VCLAMP_SINGLE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrVClampMin = new HSI2xPPMU_PR_VCLAMP_MIN(
    VI_PR_VCLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrVClampMax = new HSI2xPPMU_PR_VCLAMP_MAX(
    VI_PR_VCLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

  // individual properties for Force
  RegisterProperty(PrVForce = new HSI2xPPMU_PR_VFORCE(
    VI_PR_VFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  PrIForceOrgUser = new HSI2xPPMU_PR_IFORCE_ORG_USER(
    VI_PR_IFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels);
  RegisterProperty(PrIForce = new HSI2xPPMU_PR_IFORCE(
    VI_PR_IFORCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels)); 
  RegisterProperty(PrVForceRange = new HSI2xPPMU_PR_VFORCE_RANGE(
    VI_PR_VFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrIForceRange = new HSI2xPPMU_PR_IFORCE_RANGE(
    VI_PR_IFORCE_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrForceType = new HSI2xPPMU_PR_FORCE_TYPE(
    VI_PR_FORCE_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

  //--------Measure

  // individual properties
  RegisterProperty(PrMeasureInvalid = new HSI2xPPMU_PR_INVALID_MEASURE_VALUE(
    VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
  RegisterProperty(PrMeasureType = new HSI2xPPMU_PR_MEASURE_TYPE(
    VI_PR_MEASURE_TYPE,	static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureVRange = new HSI2xPPMU_PR_MEASURE_VRANGE(
    VI_PR_MEASURE_VRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureIRange = new HSI2xPPMU_PR_MEASURE_IRANGE(
    VI_PR_MEASURE_IRANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

  RegisterProperty(PrMeasureMode = new HSI2xPPMU_PR_MEASURE_MODE(
    VI_PR_MEASURE_MODE,	static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureSamples = new HSI2xPPMU_PR_MEASURE_SAMPLES(
    VI_PR_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(
      UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(new UTL_PROPERTY_UNSIGNED_PM1D(
    VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT));
  RegisterProperty(PrMeasureDelay = new HSI2xPPMU_PR_MEASURE_DELAY(
    VI_PR_MEASURE_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureMethod = new HSI2xPPMU_PR_MEASURE_METHOD(
    VI_PR_MEASURE_METHOD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY))); 
  RegisterProperty(PrMeasureFilterType = new HSI2xPPMU_PR_MEASURE_FILTER_TYPE(
    VI_PR_MEASURE_FILTER_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureFilterFrequency = new HSI2xPPMU_PR_MEASURE_FILTER_FREQUENCY(
    VI_PR_MEASURE_FILTER_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels));

  //--------Compensation

  RegisterProperty(new HSI2xPPMU_PR_DEFAULT_BANDWIDTH(
    VI_PR_DEFAULT_BANDWIDTH, static_cast<UTL_PROPERTY_DESCRIPTION>(
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));

  //--------Misc

  RegisterProperty(PrTimeout = new HSI2xPPMU_PR_TIMEOUT(
    VI_PR_TIMEOUT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(
    VI_PR_VRAIL_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, MAX_VOLTAGE));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(
    VI_PR_VRAIL_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, MIN_VOLTAGE));

  RegisterProperty(PrAccuracy = new HSI2xPPMU_PR_ACCURACY(
    VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY), maxChannels));

  // ------------------------------------------

  // config structure properties
  RegisterProperty (new HSI2xPPMU_PR_CONFIG_SETUP(
    VI_PR_CONFIG_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));

  // connect structure properties
  RegisterProperty(new HSI2xPPMU_PR_CONNECT_SETUP(
    VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));

  // force/clamps structure properties
  RegisterProperty( new HSI2xPPMU_PR_FORCEV_SETUP(
    VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty( new HSI2xPPMU_PR_FORCEI_SETUP(
    VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));

  // measure structured properties 
  RegisterProperty( new HSI2xPPMU_PR_MEASURE_INITIALIZE(
    VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty( new HSI2xPPMU_PR_MEASURE_CLEAR(
    VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(PrMeasureSetup = new HSI2xPPMU_PR_MEASURE_SETUP(
    VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty(new HSI2xPPMU_PR_READ_MEASURE_AVERAGE(
    VI_PR_READ_MEASURE_AVERAGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY), maxChannels));
  RegisterProperty(new HSI2xPPMU_PR_READ_MEASURE_COUNT(
    VI_PR_READ_MEASURE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY), maxChannels));

  // misc structure properties
  RegisterProperty (new HSI2xPPMU_PR_WAIT(
    VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty (new HSI2xPPMU_PR_WAIT_FOR_CHARGE(
    VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty(new HSI2xPPMU_PR_ALARM_STATUS(
    VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty(new HSI2xPPMU_PR_DUTY_CYCLE_CREDIT(
    VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));

  RegisterProperty(new HSI2xPPMU_PR_RAILSV_SETUP(
    VI_PR_RAILSV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty (new HSI2xPPMU_PR_INITIALIZE(
    VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

  // Levels object and pin type support 
  RegisterProperty (new VI_LEVELS_INTERPRETER 	(this, _txHWType)); // Submit either Tx or Rx hardware type
  RegisterProperty (new VI_PIN_TYPE_INTERPRETER	(this, _txHWType)); // Submit either Tx or Rx hardware type
  RegisterProperty (new VI_MCL_EXECUTIVE  	(this, _txHWType)); // Submit either Tx or Rx hardware type

  // DCV properties. Register at the end since it may depend on apps properties
  if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
    RegisterProperty(new HSI2xPPMU_PR_CONNECT_SETUP_DIAG(VI_PR_CONNECT_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new HSI2xPPMU_PR_FORCEV_SETUP_DIAG(VI_PR_FORCEV_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new HSI2xPPMU_PR_FORCEI_SETUP_DIAG(VI_PR_FORCEI_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new HSI2xPPMU_PR_MEASURE_SETUP_DIAG(VI_PR_MEASURE_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
  }

  //	register the GDT instrument for the hardware type
  //
  RegisterGDTInstrument(new HSI2xPPMU_GDT_Instrument(_txHWType));
  RegisterGDTInstrument(new HSI2xPPMU_GDT_Instrument(_rxHWType));
}

void HSI2xPPMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, Helios::UTL_PHX_BOARD_NAME_HSI2x);
}

void HSI2xPPMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  // Get HSI2x PPMU Instrument for all pins (or pin independent)

  switch (driver_event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
	break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    {
    timeoutStatusMap.clear();
      UTL::Adapterboard ab = UTL::TestProg.GetActiveAdapterboard();
      const UTL::PinML &allPins = ab.GetPinList();
      if (allPins.Valid()) {
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML iPins = UTL_GetInternalPinML(allPins);
        iPins.SetFilter(GetHardwareType());
        if (iPins.GetFilteredTesterBusResource().any()) { 
          // Since PropertyManager not in context 
          // Need to stuff the PropertyManager in context before using it.
          UTL_PROPERTY_MANAGER::StuffContext stuffer(propMgr, this, &allPins);
          propMgr->WriteProperty(VI_PR_INITIALIZE, iPins, 1);
        }
      }
    }
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    timeoutStatusMap.clear();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    timeoutStatusMap.clear();
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    timeoutStatusMap.clear();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    // hardReset() is called to write reset register on board
    // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();

  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

/*******************************************************
*****            Config/Connect Section             ****
*******************************************************/

bool HSI2xPPMU_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
  switch(st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    break;
  case UTL_VI_SET_CONFIG_NO_MODE_TASK: {
    FloatM1D maxV(pins.GetNumPins(), st.MaxV);
    FloatM1D maxI(pins.GetNumPins(), st.MaxI);

    if (!propMgr->ValidateProperty(VI_PR_CONFIG_V, pins, maxV) ||
        !propMgr->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
      return false;
    break;
  }
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
    FloatM1D maxV(pins.GetNumPins(), st.MaxV);
    FloatM1D maxI(pins.GetNumPins(), st.MaxI);
    VIConfigModeM1D config(pins.GetNumPins(), st.Config);

    if (!propMgr->ValidateProperty(VI_PR_CONFIG_MODE, pins, config) ||
        !propMgr->ValidateProperty(VI_PR_CONFIG_V, pins, maxV)      ||
        !propMgr->ValidateProperty(VI_PR_CONFIG_I, pins, maxI))
      return false;
    break;
  }
  default:
    return false;
  }
  return true;
}

void HSI2xPPMU_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;

  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
    // no-op: not supported but no fault - change ganging on the fly is not supported.
    break;
  default:
    break;
  }
}//write

HSI2xPPMU_PR_CONNECT_SETUP::HSI2xPPMU_PR_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  criteria.AddInt (CRITERIA_ID_NEW_CONNECT_PATH, UTL_CRITERION_SCALAR, PrConnectPath);
  criteria.AddInt (CRITERIA_ID_NEW_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
}

bool HSI2xPPMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;

  switch (st.Task) {
  case UTL_VI_DISCONNECT_TASK:
    // nothing is passed in so there is nothing to validate?
    break;
  case UTL_VI_CONNECT_TASK:
    if (!propMgr->ValidateProperty(VI_PR_CONNECT_PATH, pins, (st.Path)) ||
        !propMgr->ValidateProperty(VI_PR_HS_CONNECT_MODE, pins, st.HSMode))
      return false;
    break;
  case UTL_VI_CONNECT_DZ_TASK:
    if (!propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
      return false;
    break;
  default:
    return false;
  }
  return true;
}


void HSI2xPPMU_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  utl_IPinMLIter pinItr;
  UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK: {
    // no scalar or redundancy check since there are no parameter

    // program the connection on HSI2xPPMU
    setConnectHs(pins, VI_DISCONNECTED, VI_MODE_LOCAL);

    // Need to update the cache AFTER a successful write to the hw
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst = (*pinItr).GetInstance();
      PrConnectPath->SetCache(inst, VI_DISCONNECTED);
      PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
    }
    break;
  }
  case UTL_VI_CONNECT_TASK: {
    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    UTL_SERIALIZER serializer (pins, criteria, false);
    serializer.SetInt (CRITERIA_ID_NEW_CONNECT_PATH, val.Path);
    serializer.SetInt (CRITERIA_ID_NEW_CONNECT_MODE, val.HSMode);

    UTL_SERIALIZER_PHX_ITER iter(serializer);
    for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
    {
      // Get values from the serializer iterator. The New values are the input
      // parameters and the Old values are the previouis settings from the
      // property cache
      VI_CONNECT_PATH path      = static_cast<VI_CONNECT_PATH>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_PATH));
      VI_CONNECT_MODE hsMode    = static_cast<VI_CONNECT_MODE>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_MODE));
      if (hsMode == VI_MODE_REMOTE)
       hsMode = VI_MODE_LOCAL;

      // program the connection on HSI2xPPMU
      setConnectHs(iter.GetRegister(), path, hsMode);
    }

    for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
    {
      VI_CONNECT_PATH path      = static_cast<VI_CONNECT_PATH>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_PATH));
      VI_CONNECT_MODE hsMode    = static_cast<VI_CONNECT_MODE>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_MODE));
      if (hsMode == VI_MODE_REMOTE)
        hsMode = VI_MODE_LOCAL;

      // program the connection on HSI2xPPMU
      setConnectHs(iter.GetRegister(), path, hsMode);
    }
    // TBD: Need to update the cache here since we cannot update the cache in the serializer
    // loop due to a bug in the serializer GetPinML.
    // This function can be improved to update cache automatically by the serializer but
    // need more time.
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter pathItr(val.Path, pinItr);
    utl_IREnumM1DIter hsModeItr(val.HSMode, pinItr);
    for (pinItr = pins.Begin(); ! pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      VI_CONNECT_MODE hsMode(static_cast<VI_CONNECT_MODE>(*hsModeItr));
      if (hsMode == VI_MODE_REMOTE)
        hsMode = VI_MODE_LOCAL;
      PrConnectPath->SetCache (inst, *pathItr);
      PrHsConnectMode->SetCache(inst, hsMode);
    }
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK:
    {
      utl_IREnumM1DIter lsConnectModeItr(val.LSMode, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        VI_CONNECT_MODE lsMode (static_cast<VI_CONNECT_MODE>(*lsConnectModeItr));
        if (lsMode == VI_MODE_REMOTE)
          lsMode = VI_MODE_LOCAL;
        PrLsConnectMode->SetCache(inst, lsMode);
      }
    }
    break;
  default:
    break; // should never reach here thanks to Validate
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CONNECT, "HSI2xPPMU_PR_CONNECT_SETUP::Write(): End", pins);
#endif
}//end Write

void HSI2xPPMU_PR_CONNECT_SETUP::setConnectHs(
  const utl_IPinML& pins,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
  Core::HWContext hwc;
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    setConnectHs(reg, path, hsMode);
  }
}

void HSI2xPPMU_PR_CONNECT_SETUP::setConnectHs(
  Core::Register & reg,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
  unsigned int regVal(0);
  if (path == VI_TO_DUT) {
    if (hsMode == VI_MODE_VM)
      regVal = 1; // volt meter mode
    else if (hsMode == VI_MODE_LOCAL)
      regVal = 2; // local connection
  } else if (path == VI_DISCONNECTED) {
    regVal = 0; // disconnection
  }
  reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE | (regVal << DUT_CONNECT_PMU_CON_OFFSET));
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_CONNECT_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
HSI2xPPMU_PR_CONNECT_SETUP_DIAG::HSI2xPPMU_PR_CONNECT_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  HSI2xPPMU_PR_CONNECT_SETUP(propertyId, usageFlags)
{
}

void HSI2xPPMU_PR_CONNECT_SETUP_DIAG::setConnectHs(
  const utl_IPinML& pins,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
  Core::HWContext hwc;
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);
    setConnectHs(reg, path, hsMode);
  }
}

void HSI2xPPMU_PR_CONNECT_SETUP_DIAG::setConnectHs(
  Core::Register& reg,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
  if (path == VI_TO_DUT) {
    unsigned int regVal(PE_CH_PMU_CTL_CON_FS_S_WE | PE_CH_PMU_CTL_CON_FS_S);
    if (hsMode == VI_MODE_VM) {
      regVal |= PE_CH_PMU_CTL_CON_PMU_FS_WE |
                PE_CH_PMU_CTL_SEL_PMU_FB_WE ;
      reg.write(PE_CH_PMU_CTL, regVal);
    } else {
       regVal |= PE_CH_PMU_CTL_CON_PMU_FS_WE | PE_CH_PMU_CTL_CON_PMU_FS;
       reg.write(PE_CH_PMU_CTL, regVal);
       reg.write(PE_CH_PMU_CTL,
                 PE_CH_PMU_CTL_SEL_PMU_FB_WE | (0x2 << PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET));
    }
  } else if (path == VI_DISCONNECTED) {
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE|0);
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_CON_PMU_FS_WE);
  }
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_FORCEV_SETUP
///////////////////////////////////////// 

// constructor, setup the cirteria for pin serialisation
HSI2xPPMU_PR_FORCEV_SETUP::HSI2xPPMU_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  // criteria for forceV with Range
  criteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_CONSTANT,  PrForceType, VI_FORCE_V);
  criteria.AddDouble (CRITERIA_ID_FORCE_VALUE, UTL_CRITERION_SCALAR, PrVForce);
  criteria.AddDouble (CRITERIA_ID_FORCE_VRANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  criteria.AddDouble (CRITERIA_ID_ICLAMP_MIN, UTL_CRITERION_SCALAR, PrIClampMin);
  criteria.AddDouble (CRITERIA_ID_ICLAMP_MAX, UTL_CRITERION_SCALAR, PrIClampMax);
  criteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
}

// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool HSI2xPPMU_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it
  // can save the values into the property cache in the  event of data entry
  // when the Write method will not be called.
  switch (st.Task)
  {
  case UTL_VI_FORCEV_TASK:
    if (!PrVForce->Validate(pins, st.Vforce))
      return false;
    break;
  case UTL_VI_FORCEV_WITH_RANGE_TASK: {
    // atomic validation
    // call all validates even if one fails
    
    bool isPass(PrVForce->Validate(pins, st.Vforce));
    isPass &= PrVForceRange->Validate(pins, st.Vrange);
    if (!isPass) return false;
    
    // inter-dependent validation
    if (!validateVForceAgainstVRange(pins, st))
      return false;
    break;
  }
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    bool isPass(PrVForce->Validate(pins, st.Vforce));
    isPass &= PrVForceRange->Validate(pins, st.Vrange);
    if (!isPass) return false;
    
    // set clamps uses forceV setup so this needs to be done
    // inside the switch since set clamps doesn't have a range or voltage
    if (!validateVForceVRangeIClamps(pins, st))
      return false;
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK:
    if (!validateIClamps(pins, st))
      return false;
    break;
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HSI2x_PPMU/FORCEV_SETUP)",
      *propMgr->GetCurrentPins(),
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
}//switch (st.Task)  
            
  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

// This is the Do-It! method.
void HSI2xPPMU_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
  double settlingTime(0.0);

  switch (st.Task) {          
  case UTL_VI_FORCEV_TASK:
  case UTL_VI_FORCEV_WITH_RANGE_TASK: {
    setForceVWithRange(pins, st, settlingTime);
    break;
  }
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    setForceVWithIClamps(pins, st, settlingTime);
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK: {
    setIClamps(pins, st, settlingTime);
    break;
  }
  default:
    break; // should never reach here thanks to Validate

  }//switch;

  // Queue a settling delay:
  if (settlingTime != 0)
    delayMgr->QueueSystemDelay (settlingTime);
}

void HSI2xPPMU_PR_FORCEV_SETUP::setForceVWithRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st,
  double & settlingTime)
{
  // Convert the user range to an actual one, because that's what's in the cache:
  // Need to ensure the result is a scalar SV when the values are the same.
  // Calculate the settling delay in the same loop.
  FloatM1D instrRange(pins.GetNumPins());
  utl_IPinMLIter pIter;
  utl_IRFloatM1DIter  vforceIter (st.Vforce, pIter);
  utl_IRFloatM1DIter  userRangeIter (st.Vrange, pIter);
  utl_IRWFloatM1DIter instrRangeIter (instrRange, pIter);
  double firstRange = MAXDOUBLE;
  bool isRangeScalar = true;

  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
    int inst = (*pIter).GetInstance();
    if (!promoteVForceRange(*userRangeIter, *instrRangeIter)) {
      return;
    }

    // Save the first range value or check for scalar;
    if (firstRange == MAXDOUBLE) {
      firstRange = *instrRangeIter;
    }
    else if (firstRange != *instrRangeIter) {
      isRangeScalar = false;
    }
    double measIRange(PrMeasureIRange->GetCache(inst));
    getFvSettlingTime(measIRange, settlingTime);
  }
  if (isRangeScalar) {
    instrRange = firstRange;
  }

  // Create the serializer object by giving it a reference to the criteria
  // and hand it the user M1D values:
  UTL_SERIALIZER serializer (pins, criteria, false);
  serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Vforce);
  serializer.SetDouble(CRITERIA_ID_FORCE_VRANGE, instrRange);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter)
  {
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    double vForce = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
    int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);

    if((connectMode == VI_MODE_VM) && (vForce != 0.0))
    {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero voltage if connect mode is in measured voltage (HSI2x_PPMU/FORCEV_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VIConnectModeS((VI_CONNECT_MODE)connectMode),
        __FILE__,
        __LINE__);
        return;
    }
    setVoltage(iter.GetRegister(), vForce);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "setForceVWithRange(): End", pins);
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceVWithRange(): End", pins);
#endif
}

void HSI2xPPMU_PR_FORCEV_SETUP::setForceVWithIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st,
  double & settlingTime)
{
  // Convert the user range to an actual one, because that's what's in the cache:
  // Need to ensure the result is a scalar SV when the values are the same.
  // Calculate the settling delay in the same loop.
  FloatM1D instrRange(pins.GetNumPins());
  FloatM1D instrIClampMin(pins.GetNumPins());
  FloatM1D instrIClampMax(pins.GetNumPins());
  utl_IPinMLIter pIter;
  utl_IRFloatM1DIter userRangeIter(st.Vrange, pIter);
  utl_IRWFloatM1DIter instrRangeIter(instrRange, pIter);
  double firstRange = MAXDOUBLE;
  bool isRangeScalar = true;
  utl_IRFloatM1DIter userIClampMinIter(st.Iclampmin, pIter);
  utl_IRWFloatM1DIter instrIClampMinIter(instrIClampMin, pIter);
  double firstIClampMin = MAXDOUBLE;
  bool isIClampMinScalar = true;
  utl_IRFloatM1DIter userIClampMaxIter(st.Iclampmax, pIter);
  utl_IRWFloatM1DIter instrIClampMaxIter(instrIClampMax, pIter);
  double firstIClampMax = MAXDOUBLE;
  bool isIClampMaxScalar = true;

  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
    int inst = (*pIter).GetInstance();
    if (!promoteVForceRange(*userRangeIter, *instrRangeIter)) {
      return;
    }
    // Save the first range value or check for scalar;
    if (firstRange == MAXDOUBLE) {
      firstRange = *instrRangeIter;
    }
    else if (firstRange != *instrRangeIter) {
      isRangeScalar = false;
    }

    double const iClampMinAbs(fabs(*userIClampMinIter));
    double const iClampMaxAbs(fabs(*userIClampMaxIter));
    double const iClamp(iClampMinAbs <= iClampMaxAbs ? iClampMaxAbs : iClampMinAbs);
    *instrIClampMinIter = -iClamp;
    *instrIClampMaxIter = iClamp;

    // Save the first IClampMin value or check for scalar;
    if (firstIClampMin == MAXDOUBLE) {
      firstIClampMin = *instrIClampMinIter;
    }
    else if (firstIClampMin != *instrIClampMinIter) {
      isIClampMinScalar = false;
    }

    // Save the first IClampMax value or check for scalar;
    if (firstIClampMax == MAXDOUBLE) {
      firstIClampMax = *instrIClampMaxIter;
    }
    else if (firstIClampMax != *instrIClampMaxIter) {
      isIClampMaxScalar = false;
    }

    double measIRange(PrMeasureIRange->GetCache(inst));
    getFvSettlingTime(measIRange, settlingTime);
  }

  if (isRangeScalar) {
    instrRange = firstRange;
  }
  if (isIClampMinScalar) {
    instrIClampMin = firstIClampMin;
  }
  if (isIClampMaxScalar) {
    instrIClampMax = firstIClampMax;
  }

  // Create the serializer object by giving it a reference to the criteria
  // and hand it the user M1D values:
  UTL_SERIALIZER serializer (pins, criteria, false);
  serializer.SetDouble(CRITERIA_ID_FORCE_VALUE,	st.Vforce);
  serializer.SetDouble(CRITERIA_ID_FORCE_VRANGE, instrRange);
  serializer.SetDouble(CRITERIA_ID_ICLAMP_MIN, instrIClampMin);
  serializer.SetDouble(CRITERIA_ID_ICLAMP_MAX, instrIClampMax);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter) {
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    double vForce = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
    double iClamp = iter.GetNewDoubleValue(CRITERIA_ID_ICLAMP_MAX); // use max since abs min and abs max are the same
    int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);

    if((connectMode == VI_MODE_VM) && (vForce != 0.0)) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero voltage if connect mode is in measured voltage (HSI2x_PPMU/FORCEV_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VIConnectModeS((VI_CONNECT_MODE)connectMode),
        __FILE__,
        __LINE__);
      return;
    }

    setVoltage(iter.GetRegister(), vForce, iClamp);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "setForceVWithIClamps(): End", pins);
    readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceVWithIClamps(): End", pins);
#endif
}

void HSI2xPPMU_PR_FORCEV_SETUP::setIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st,
  double & settlingTime)
{
  // Convert the user range to an actual one, because that's what's in the cache:
  // Need to ensure the result is a scalar SV when the values are the same.
  // Calculate the settling delay in the same loop.
  FloatM1D instrIClampMin(pins.GetNumPins());
  FloatM1D instrIClampMax(pins.GetNumPins());
  utl_IPinMLIter pIter;
  utl_IRFloatM1DIter userIClampMinIter(st.Iclampmin, pIter);
  utl_IRWFloatM1DIter instrIClampMinIter(instrIClampMin, pIter);
  double firstIClampMin = MAXDOUBLE;
  bool isIClampMinScalar = true;
  utl_IRFloatM1DIter userIClampMaxIter(st.Iclampmax, pIter);
  utl_IRWFloatM1DIter instrIClampMaxIter(instrIClampMax, pIter);
  double firstIClampMax = MAXDOUBLE;
  bool isIClampMaxScalar = true;

  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
    int inst = (*pIter).GetInstance();
    double const iClampMinAbs(fabs(*userIClampMinIter));
    double const iClampMaxAbs(fabs(*userIClampMaxIter));
    double const iClamp(iClampMinAbs <= iClampMaxAbs ? iClampMaxAbs : iClampMinAbs);
    *instrIClampMinIter = -iClamp;
    *instrIClampMaxIter = iClamp;

    // Save the first IClampMin value or check for scalar;
    if (firstIClampMin == MAXDOUBLE) {
      firstIClampMin = *instrIClampMinIter;
    }
    else if (firstIClampMin != *instrIClampMinIter) {
      isIClampMinScalar = false;
    }

    // Save the first IClampMax value or check for scalar;
    if (firstIClampMax == MAXDOUBLE) {
      firstIClampMax = *instrIClampMaxIter;
    }
    else if (firstIClampMax != *instrIClampMaxIter) {
      isIClampMaxScalar = false;
    }
    double measIRange(PrMeasureIRange->GetCache(inst));
    getFvSettlingTime(measIRange, settlingTime);
  }

  if (isIClampMinScalar) {
    instrIClampMin = firstIClampMin;
  }
  if (isIClampMaxScalar) {
    instrIClampMax = firstIClampMax;
  }

  UTL_SERIALIZER serializer (pins, criteria, false);
  serializer.SetDouble(CRITERIA_ID_ICLAMP_MIN, instrIClampMin);
  serializer.SetDouble(CRITERIA_ID_ICLAMP_MAX, instrIClampMax);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter) {
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    double vForce = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE);
    double iClamp = iter.GetNewDoubleValue(CRITERIA_ID_ICLAMP_MAX); // use max since abs min and abs max are the same
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    if (VI_FORCE_V != forceType) {
      // nothing to do, just update the cache
      // only apply if we are actually in ForceV mode
      continue;
    }

    setVoltage(iter.GetRegister(), vForce, iClamp);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "setIClamps(): End", pins);
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setIClamps(): End", pins);
#endif
}

bool HSI2xPPMU_PR_FORCEV_SETUP::validateVForceAgainstVRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  if (st.Vrange.GetDataConfig() == SV_SCALAR_S &&
      st.Vforce.GetDataConfig() == SV_SCALAR_S) {
    double const force(fabs(st.Vforce.GetScalarValue()));
    double range(st.Vrange.GetScalarValue());
    // range constraint was widened to accomodate clamp pin constraint
    // validate range against tighter force range
    if (range < MIN_VFORCE_RANGE || range > MAX_VFORCE_RANGE) {
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      "Property", propMgr->GetPropertyName(VI_PR_VFORCE_RANGE),
                      "Value", st.Vrange,
                      "Min", FloatS(MIN_VFORCE_RANGE),
                      "Max", FloatS(MAX_VFORCE_RANGE),
                      __FILE__, __LINE__);
      return false;
    }
    double actualRange;
    if (!promoteVForceRange(range, actualRange))
      return false;
    if (force > actualRange) { // the range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                      "Min constraint", FloatS(-actualRange),
                      "Max constraint", FloatS(actualRange),
                      __FILE__, __LINE__);
      return false;
    }
    // validate force against user constrained range
    range = fabs(range);
    if (force - range > PMU_FV_REF_VAL_LSB) { // the range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                      "Min constraint", FloatS(-range),
                      "Max constraint", FloatS(range),
                      __FILE__, __LINE__);
      return false;
    }
  }
  else {
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter forceItr(st.Vforce, pinItr);
    utl_IRFloatM1DIter rangeItr(st.Vrange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      double const force(fabs(*forceItr));
      double range(*rangeItr);
      // range constraint was widened to accomodate clamp pin constraint
      // validate range against tighter force range
      if (range < MIN_VFORCE_RANGE || range > MAX_VFORCE_RANGE) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Value out of range",
                        *pinItr, // pin/site info
                        "Property", propMgr->GetPropertyName(VI_PR_VFORCE_RANGE),
                        "Value", FloatS(*rangeItr),
                        "Min", FloatS(MIN_VFORCE_RANGE),
                        "Max", FloatS(MAX_VFORCE_RANGE),
                        __FILE__, __LINE__);
      return false;
    }
      double actualRange;
      if (!promoteVForceRange(range, actualRange))
        return false;
      if (force > actualRange) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(*forceItr),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*rangeItr),
                        "Min constraint", FloatS(-actualRange),
                        "Max constraint", FloatS(actualRange),
                        __FILE__, __LINE__);
        return false;
      }
      // validate force against user constrained range
      range = fabs(range);
      if (force - range > PMU_FV_REF_VAL_LSB) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(*forceItr),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*rangeItr),
                        "Min constraint", FloatS(-range),
                        "Max constraint", FloatS(range),
                        __FILE__, __LINE__);
        return false;
      }
    }
  }
  return true;
}

bool HSI2xPPMU_PR_FORCEV_SETUP::validateVForceVRangeIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  if (st.Vrange.GetDataConfig()    == SV_SCALAR_S &&
      st.Vforce.GetDataConfig()    == SV_SCALAR_S &&
      st.Iclampmin.GetDataConfig() == SV_SCALAR_S &&
      st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
  {
    double const vRange(st.Vrange.GetScalarValue());
    double const vForce(st.Vforce.GetScalarValue());
    double const iClampMax(st.Iclampmax.GetScalarValue());
    double const iClampMin(st.Iclampmin.GetScalarValue());

    if (vForce < MIN_VFORCE_RANGE || vForce > MAX_VFORCE_RANGE) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,								
        "Force voltage value out of range.", 
        UTL_VOID, // no pin
        NO_SITES, // no sites
        "Value",
        FloatS(vForce),
        "Min constraint",
        FloatS(MIN_VFORCE_RANGE),
        "Max constraint",
        FloatS(MAX_VFORCE_RANGE),
        __FILE__,
        __LINE__);
      return false;
    }
    if (vRange < MIN_VFORCE_RANGE || vRange > MAX_VFORCE_RANGE) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,								
        "Force voltage range out of limits.", 
        UTL_VOID, // no pin
        NO_SITES, // no sites
        "Value",
        FloatS(vRange),
        "Min constraint",
        FloatS(MIN_VFORCE_RANGE),
        "Max constraint",
        FloatS(MAX_VFORCE_RANGE),
        __FILE__,
        __LINE__);
      return false;
    }
    double actualForceRange;
    if (!promoteVForceRange(vRange, actualForceRange))
      return false;
    if (fabs(vForce) > actualForceRange) { // range is symmetrical
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,								
        "Force current value out of range.", 
        UTL_VOID, // no pin
        NO_SITES, // no sites
        "Value",
        FloatS(vForce),
        "Min constraint",
        FloatS(-actualForceRange),
        "Max constraint",
        FloatS(actualForceRange),
        __FILE__,
        __LINE__);
      return false;
    }
    if ((iClampMax - iClampMin) < MIN_INIT)
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.", 
        UTL_VOID,                       // no pin
        NO_SITES,                       // no sites
        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
        st.Iclampmin,
        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
        st.Iclampmax,
        "Min constraint",
        FloatS(MIN_INIT),
        __FILE__,
        __LINE__);
      return false;                   
    }
    if (fabs(iClampMax) != fabs(iClampMin))
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value.", 
        UTL_VOID,                       // no pin
        NO_SITES,                       // no sites
        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
        st.Iclampmin,
        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
        st.Iclampmax,
        "Min constraint",
        FloatS(MIN_INIT),
        __FILE__,
        __LINE__);
      return false;                   
    }
    // check the iClamp max only since iClamp max and min are the same
    if (fabs(iClampMax) < MIN_ICLAMP || fabs(iClampMax) > MAX_ICLAMP) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,								
        "Current clamp value out of limits.", 
        UTL_VOID, // no pin
        NO_SITES, // no sites
        "Value",
        FloatS(iClampMax),
        "Min constraint",
        FloatS(MIN_ICLAMP),
        "Max constraint",
        FloatS(MAX_ICLAMP),
        __FILE__,
        __LINE__);
      return false;
    }
  }
  else
  {
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter vForceItr(st.Vforce, pinItr);
    utl_IRFloatM1DIter vRangeItr(st.Vrange, pinItr);
    utl_IRFloatM1DIter iClampMaxItr(st.Iclampmax, pinItr);
    utl_IRFloatM1DIter iClampMinItr(st.Iclampmin, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
      double const vForce(*vForceItr);
      double const vRange(*vRangeItr);
      double const iClampMax(*iClampMaxItr);
      double const iClampMin(*iClampMinItr);
      if (vForce < MIN_VFORCE_RANGE || vForce > MAX_VFORCE_RANGE) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage force value is out of range",
          *pinItr,
          "Value",
          FloatS(vForce),
          "Min constraint",
          FloatS(MIN_VFORCE_RANGE),
          "Max constraint",
          FloatS(MAX_VFORCE_RANGE),
          __FILE__,
          __LINE__);
        return false;
      }
      if (vRange < MIN_VFORCE_RANGE || vRange > MAX_VFORCE_RANGE) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Force voltage range value out of limits.", 
          *pinItr, // pin/site info
          "Value",
          FloatS(vRange),
          "Min constraint",
          FloatS(MIN_VFORCE_RANGE),
          "Max constraint",
          FloatS(MAX_VFORCE_RANGE),
          __FILE__,
          __LINE__);
        return false;
      }

      // validate force voltage against voltage range
      double actualRange(vRange);
      if (!promoteVForceRange(vRange, actualRange))
        return false;
      if (fabs(vForce) > actualRange) { // range is symmetrical
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Force voltage value out of range.",
          *pinItr, // pin/site info
          "Value",
          FloatS(vForce),
          "Min constraint",
          FloatS(-actualRange),
          "Max constraint",
          FloatS(actualRange),
          __FILE__,
          __LINE__);
        return false;
      }

      // validate iclamps
      if ((iClampMax - iClampMin) < MIN_INIT)
      {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
          *pinItr, // pin/site info
          propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
          st.Iclampmin,
          propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
          st.Iclampmax,
          "Min constraint",
          FloatS(MIN_INIT),
          __FILE__,
          __LINE__);
        return false;
      }//if ((*iClampMaxItr - *iClampMinItr) < MIN_INIT

      if (fabs(iClampMax) != fabs(iClampMin))
      {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value.", 
          UTL_VOID,                       // no pin
          NO_SITES,                       // no sites
          propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
          st.Iclampmin,
          propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
          st.Iclampmax,
          "Min constraint",
          FloatS(MIN_INIT),
          __FILE__,
          __LINE__);
        return false;                   
      }

      // check the iClamp max only since iClamp max and min are the same
      if (fabs(iClampMax) < MIN_ICLAMP || fabs(iClampMax) > MAX_ICLAMP) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,								
          "Current clamp value out of limits.", 
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Value",
          FloatS(iClampMax),
          "Min constraint",
          FloatS(MIN_ICLAMP),
          "Max constraint",
          FloatS(MAX_ICLAMP),
          __FILE__,
          __LINE__);
        return false;
      }
    }
  }
  return true;
}

bool HSI2xPPMU_PR_FORCEV_SETUP::validateIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S &&
      st.Iclampmax.GetDataConfig() == SV_SCALAR_S)
  {
    double const iClampMax(st.Iclampmax.GetScalarValue());
    double const iClampMin(st.Iclampmin.GetScalarValue());
    if ((iClampMax - iClampMin) < MIN_INIT)
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.", 
        UTL_VOID,                       // no pin
        NO_SITES,                       // no sites
        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
        st.Iclampmin,
        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
        st.Iclampmax,
        "Min constraint",
        FloatS(MIN_INIT),
        __FILE__,
        __LINE__);
      return false;                   
    }
    if (fabs(iClampMax) != fabs(iClampMin))
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value.", 
        UTL_VOID,                       // no pin
        NO_SITES,                       // no sites
        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
        st.Iclampmin,
        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
        st.Iclampmax,
        "Min constraint",
        FloatS(MIN_INIT),
        __FILE__,
        __LINE__);
      return false;                   
    }
    // check the iClamp max only since iClamp max and min are the same
    if (fabs(iClampMax) < MIN_ICLAMP || fabs(iClampMax) > MAX_ICLAMP) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,								
        "Current clamp value out of limits.", 
        UTL_VOID, // no pin
        NO_SITES, // no sites
        "Value",
        FloatS(iClampMax),
        "Min constraint",
        FloatS(MIN_ICLAMP),
        "Max constraint",
        FloatS(MAX_ICLAMP),
        __FILE__,
        __LINE__);
      return false;
    }
  } else {
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter maxiter(st.Iclampmax, pinItr), miniter (st.Iclampmin, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
      if ((*maxiter - *miniter) < MIN_INIT)
      {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
          *pinItr, // pin/site info
          propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
          st.Iclampmin,
          propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
          st.Iclampmax,
          "Min constraint",
          FloatS(MIN_INIT),
          __FILE__,
          __LINE__);
        return false;
      }//if (*maxiter - *miniter < MIN_INIT
      if (fabs(*maxiter) != fabs(*miniter))
      {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "VI_ICLAMP_MAX and VI_ICLAMP_MIN must have the same absolute value.", 
          UTL_VOID,                       // no pin
          NO_SITES,                       // no sites
          propMgr->GetPropertyName(VI_PR_ICLAMP_MIN),
          st.Iclampmin,
          propMgr->GetPropertyName(VI_PR_ICLAMP_MAX),
          st.Iclampmax,
          "Min constraint",
          FloatS(MIN_INIT),
          __FILE__,
          __LINE__);
        return false;                   
      }
      // check the iClamp max only since iClamp max and min are the same
      if (fabs(*maxiter) < MIN_ICLAMP || fabs(*maxiter) > MAX_ICLAMP) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,								
          "Current clamp value out of limits.", 
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Value",
          FloatS(*maxiter),
          "Min constraint",
          FloatS(MIN_ICLAMP),
          "Max constraint",
          FloatS(MAX_ICLAMP),
          __FILE__,
          __LINE__);
        return false;
      }
    }//for (pinItr
  }
  return true;
}//validateIClamps(const utl_IPinML& pins, ...

void HSI2xPPMU_PR_FORCEV_SETUP::setVoltage(
  Core::Register& reg,
  double vForce)
{
  // convert vForce to hex value
  unsigned int vForceHwVal(convertDouble2Int(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)

#ifdef IC_DEBUG
  {
    unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
    double const iClampHw((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
    bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
    bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
    std::cout << "setVoltage:"
      << " vForce=" << vForce
      << ", iClampHw=" << iClampHw
      << ", iSinkEnable=" << iSinkEnable
      << ", iSrcEnable=" << iSrcEnable
      << std::endl;
  }
#endif
}

void HSI2xPPMU_PR_FORCEV_SETUP::setVoltage(
  Core::Register& reg,
  double vForce,
  double iClamp)
{
  // convert iClamp to a hex value
  // Since we only support iclamp in the max current range, we use LSB of the max current range (25mA)
  // The dac will always be programmed with the high current range but the iclamp will be 
  // disable on the other lower ranges.
  unsigned int iClampHwVal(convertFromIC(iClamp, ICLAMP_LSB, PMU_IC_REF_VAL));
  reg.write(PMU_IC_REF, iClampHwVal);

  // convert vForce to hex value
  unsigned int vForceHwVal(convertDouble2Int(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)

#ifdef IC_DEBUG
  {
    unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
    double const iClampHw((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
    bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
    bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
    std::cout << "setVoltage:"
      << " vForce=" << vForce
      << ", iClampHw=" << iClampHw
      << ", iSinkEnable=" << iSinkEnable
      << ", iSrcEnable=" << iSrcEnable
      << std::endl;
  }
#endif
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_FORCEV_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
HSI2xPPMU_PR_FORCEV_SETUP_DIAG::HSI2xPPMU_PR_FORCEV_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  HSI2xPPMU_PR_FORCEV_SETUP(propertyId, usageFlags)
{
}

void HSI2xPPMU_PR_FORCEV_SETUP_DIAG::setVoltage(
  Core::Register& reg,
  double vForce)
{
  // convert vForce to hex value
  unsigned int vForceHwVal(convertDouble2Int(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)

#ifdef IC_DEBUG
  {
    unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
    double const iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
    bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
    bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
    std::cout << "setVoltage: iClamp=" << iClamp
      << ", iSinkEnable=" << iSinkEnable
      << ", iSrcEnable=" << iSrcEnable
      << std::endl;
  }
#endif
}

void HSI2xPPMU_PR_FORCEV_SETUP_DIAG::setVoltage(
  Core::Register& reg,
  double vForce,
  double iClamp)
{
  // convert iClamp to a hex value
  // Since we only support iclamp in the max current range, we use LSB of the max current range (25mA)
  // The dac will always be programmed with the high current range but the iclamp will be 
  // disable on the other lower ranges.
  unsigned int iClampHwVal(convertFromIC(iClamp, ICLAMP_LSB, PMU_IC_REF_VAL));
  reg.write(PMU_IC_REF, iClampHwVal);

  // convert vForce to hex value
  unsigned int vForceHwVal(convertDouble2Int(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)

#ifdef IC_DEBUG
  {
    unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
    double const iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
    bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
    bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
    std::cout << "setVoltage: iClamp=" << iClamp
      << ", iSinkEnable=" << iSinkEnable
      << ", iSrcEnable=" << iSrcEnable
      << std::endl;
  }
#endif
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_FORCEI_SETUP
///////////////////////////////////////// 

// constructor, setup the cirteria for pin serialisation
HSI2xPPMU_PR_FORCEI_SETUP::HSI2xPPMU_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, bool userForceRangeFlag): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), userForceRangeFlag(userForceRangeFlag)
{
  criteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_CONSTANT,  PrForceType, VI_FORCE_I);
  criteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR, PrMeasureType);
  criteria.AddDouble (CRITERIA_ID_FORCE_ORG_USER_VALUE, UTL_CRITERION_SCALAR, PrIForceOrgUser);
  criteria.AddDouble (CRITERIA_ID_FORCE_VALUE, UTL_CRITERION_SCALAR, PrIForce);
  criteria.AddDouble (CRITERIA_ID_FORCE_IRANGE, UTL_CRITERION_SCALAR, PrIForceRange);
  criteria.AddDouble (CRITERIA_ID_MEASURE_IRANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  criteria.AddDouble (CRITERIA_ID_VCLAMP_MIN, UTL_CRITERION_SCALAR, PrVClampMin);
  criteria.AddDouble (CRITERIA_ID_VCLAMP_MIN_CACHE, UTL_CRITERION_SCALAR, PrVClampMin);
  criteria.AddDouble (CRITERIA_ID_VCLAMP_MAX, UTL_CRITERION_SCALAR, PrVClampMax);
  criteria.AddDouble (CRITERIA_ID_VCLAMP_MAX_CACHE, UTL_CRITERION_SCALAR, PrVClampMax);
  criteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
}

bool HSI2xPPMU_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties. Note that this should be done
  // through the Property Manager so that it can save the values into the property 
  // cache in the  event of data entry when the Write method will not be called.      
  switch (st.Task)
  {
  case UTL_VI_FORCEI_TASK:
    if (!PrIForce->Validate(pins, st.Iforce))
      return false;
    
    if (!PrIForceRange->Validate(pins, st.Irange))
      return false;
      
    break;
  case UTL_VI_FORCEI_WITH_RANGE_TASK: {
    // atomic validation
    // call all validates even if one fails

    bool isPass(PrIForce->Validate(pins, st.Iforce));
    isPass &= PrIForceRange->Validate(pins, st.Irange);
    
    if (!isPass) return false;

    // inter-dependent validation
    if (!validateIForceAgainstIRange(pins, st))
      return false;
    break;
  }
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    
    bool isPass(PrIForce->Validate(pins, st.Iforce));
    isPass &= PrIForceRange->Validate(pins, st.Irange);
    
    if (st.Vclampmin != UTL_VOID)
      isPass &= PrVClampMin->Validate(pins, st.Vclampmin);
    
    if (st.Vclampmax != UTL_VOID)
      isPass &= PrVClampMax->Validate(pins, st.Vclampmax);
      
    if (!isPass) return false;
    // inter-dependent validation
    isPass &= validateIForceAgainstIRange(pins, st);

    if (!isPass) return false;
    
    break;
  }
  case UTL_VI_SET_VCLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    
    bool isPass(true);
    if (st.Vclampmin != UTL_VOID)
      isPass &= PrVClampMin->Validate(pins, st.Vclampmin);
      
    if (st.Vclampmax != UTL_VOID)
      isPass &= PrVClampMax->Validate(pins, st.Vclampmax);

    if (!isPass) return false;
    // inter-dependent validation
    break;
  }
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HSI2xPPMU/FORCEI_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task) 

  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

void HSI2xPPMU_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

  switch (st.Task) {          
  case UTL_VI_FORCEI_TASK:
  case UTL_VI_FORCEI_WITH_RANGE_TASK: {
    setForceIWithRange(pins, st);
    break;
  }
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
    setForceIWithClamps(pins, st);
    break;
  }
  case UTL_VI_SET_VCLAMPS_TASK: {
    setVClamps(pins, st);
    break;
  }
  default:
    break; // should never reach here thanks to Validate

  }//switch;
}

bool HSI2xPPMU_PR_FORCEI_SETUP::validateIForceAgainstIRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  if (st.Irange.GetDataConfig() == SV_SCALAR_S &&
      st.Iforce.GetDataConfig() == SV_SCALAR_S) {
    double const force(fabs(st.Iforce.GetScalarValue()));
    double range(st.Irange.GetScalarValue());
    double actualRange;
    if (!promoteIRange(range, actualRange, userForceRangeFlag))
      return false;
    if (force > actualRange) { // the range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
                      propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
                      "Min constraint", FloatS(-actualRange),
                      "Max constraint", FloatS(actualRange),
                      __FILE__, __LINE__);
      return false;
    }
    // validate force against user constrained range
    range = fabs(range);
    if (force - range > getILsbWeight(PMU_FI_REF_VAL_LSB, range)) { // the range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of constrained range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
                      propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
                      "Min constraint", FloatS(-range),
                      "Max constraint", FloatS(range),
                      __FILE__, __LINE__);
      return false;
    }
  }
  else {
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter forceItr(st.Iforce, pinItr);
    utl_IRFloatM1DIter rangeItr(st.Irange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      double const force(fabs(*forceItr));
      double range(*rangeItr);
      double actualRange;
      if (!promoteIRange(range, actualRange, userForceRangeFlag))
        return false;
      if (force > actualRange) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(*forceItr),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*rangeItr),
                        "Min constraint", FloatS(-actualRange),
                        "Max constraint", FloatS(actualRange),
                        __FILE__, __LINE__);
        return false;
      }
      // validate force against user constrained range
      range = fabs(range);
      if (force - range > getILsbWeight(PMU_FI_REF_VAL_LSB, range)) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of constrained range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(*forceItr),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*rangeItr),
                        "Min constraint", FloatS(-range),
                        "Max constraint", FloatS(range),
                        __FILE__, __LINE__);
        return false;
      }
    }
  }		
  return true;
}//validateIForceAgainstIRange(const utl_IPinML& pins, ...

void HSI2xPPMU_PR_FORCEI_SETUP::setForceIWithRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
  // Convert the user range to an actual one, because that's what's in the cache:
  // Need to ensure the result is a scalar SV when the values are the same.
  // Calculate the settling delay in the same loop.
  FloatM1D instrRange(pins.GetNumPins());
  FloatM1D instrForce(pins.GetNumPins());
  utl_IPinMLIter pIter;
  utl_IRFloatM1DIter  userRangeIter (st.Irange, pIter);
  utl_IRFloatM1DIter  userForceIter (st.Iforce, pIter);
  utl_IRWFloatM1DIter instrRangeIter (instrRange, pIter);
  utl_IRWFloatM1DIter instrForceIter (instrForce, pIter);
  double firstRange = MAXDOUBLE;
  double firstForce = MAXDOUBLE;
  bool isRangeScalar = true;
  bool isForceScalar = true;

  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
    if (!promoteIRange(*userRangeIter, *instrRangeIter, userForceRangeFlag)) {
      return;
    }
    if (!promoteIForce(*userForceIter, *instrRangeIter, *instrForceIter)) {
      return;
    }
    
    // Save the first range value or check for scalar
    if (firstRange == MAXDOUBLE) {
      firstRange = *instrRangeIter;
    } else if (firstRange != *instrRangeIter) {
      isRangeScalar = false;
    }
    // Save the first force value or check for scalar
    if (firstForce == MAXDOUBLE) {
      firstForce = *instrForceIter;
    } else if (firstForce != *instrForceIter) {
      isForceScalar = false;
    }
  }
  if (isRangeScalar) {
    instrRange = firstRange;
  }
  if (isForceScalar) {
    instrForce = firstForce;
  }

  // Create the serializer object by giving it a reference to the criteria
  // and hand it the user M1D values:
  UTL_SERIALIZER serializer (pins, criteria, false);
  serializer.SetDouble (CRITERIA_ID_FORCE_ORG_USER_VALUE, st.Iforce);
  serializer.SetDouble (CRITERIA_ID_FORCE_VALUE, instrForce);
  serializer.SetDouble (CRITERIA_ID_FORCE_IRANGE, instrRange);
  serializer.SetDouble (CRITERIA_ID_MEASURE_IRANGE, instrRange); // FI mode, MI follows FI

  Core::HWContext hwc;
  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter) {
    Core::HWContext::ResourcePusher pushit(hwc, iter.GetResource());
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    VI_MEASURE_TYPE const measType(static_cast<VI_MEASURE_TYPE> (iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE)));
    double const iForceOrgUser(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_ORG_USER_VALUE));
    double const iForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));
    double const iRange(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_IRANGE));
    double const vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN));
    double const vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX));
    int	const connectMode(iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE));

    if ((connectMode == VI_MODE_VM) && (iForceOrgUser != 0.0)) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero current if connect mode is in measured voltage (HSI2x_PPMU/FORCEI_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VIConnectModeS(connectMode),
        __FILE__,
        __LINE__);
      return;
    }

    // Program the current force, range, and clamps
    setCurrent(hwc, iForce, iRange, vClampMax, vClampMin, measType);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "setForceIWithRange(): End", pins);
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceIWithRange(): End", pins);
#endif
}

void HSI2xPPMU_PR_FORCEI_SETUP::setForceIWithClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
  // Convert the user range to an actual one, because that's what's in the cache:
  // Need to ensure the result is a scalar SV when the values are the same.
  // Calculate the settling delay in the same loop.
  FloatM1D instrRange(pins.GetNumPins());
  FloatM1D instrForce(pins.GetNumPins());
  utl_IPinMLIter pIter;
  utl_IRFloatM1DIter userRangeIter (st.Irange, pIter);
  utl_IRFloatM1DIter  userForceIter (st.Iforce, pIter);
  utl_IRWFloatM1DIter instrRangeIter (instrRange, pIter);
  utl_IRWFloatM1DIter instrForceIter (instrForce, pIter);
  double firstRange = MAXDOUBLE;
  double firstForce = MAXDOUBLE;
  bool isRangeScalar = true;
  bool isForceScalar = true;
  bool const isValidVclampmin(st.Vclampmin != UTL_VOID);
  bool const isValidVclampmax(st.Vclampmax != UTL_VOID);

  for (pIter = pins.Begin(); !pIter.End(); pIter++) {
    if (!promoteIRange(*userRangeIter, *instrRangeIter, userForceRangeFlag)) {
      return;
    }
    if (!promoteIForce(*userForceIter, *instrRangeIter, *instrForceIter)) {
      return;
    }
    // Save the first range value or check for scalar;
    if (firstRange == MAXDOUBLE) {
      firstRange = *instrRangeIter;
    } else if (firstRange != *instrRangeIter) {
      isRangeScalar = false;
    }
    // Save the first force value or check for scalar;
    if (firstForce == MAXDOUBLE) {
      firstForce = *instrForceIter;
    } else if (firstForce != *instrForceIter) {
      isForceScalar = false;
    }
  }
  if (isRangeScalar) {
    instrRange = firstRange;
  }
  if (isForceScalar) {
    instrForce = firstForce;
  }

  // Create the serializer object by giving it a reference to the criteria
  // and hand it the user M1D values:
  UTL_SERIALIZER serializer (pins, criteria, false);
  serializer.SetDouble (CRITERIA_ID_FORCE_ORG_USER_VALUE, st.Iforce);
  serializer.SetDouble (CRITERIA_ID_FORCE_VALUE, instrForce);
  serializer.SetDouble (CRITERIA_ID_FORCE_IRANGE, instrRange);
  serializer.SetDouble (CRITERIA_ID_MEASURE_IRANGE, instrRange); // FI mode, MI follows FI
  if (isValidVclampmin)
    serializer.SetDouble (CRITERIA_ID_VCLAMP_MIN, st.Vclampmin);
  if (isValidVclampmax)
    serializer.SetDouble (CRITERIA_ID_VCLAMP_MAX, st.Vclampmax);

  Core::HWContext hwc;
  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter) {
    Core::HWContext::ResourcePusher pushit(hwc, iter.GetResource());
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    VI_MEASURE_TYPE const measType(static_cast<VI_MEASURE_TYPE> (iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE)));
    double const iForceOrgUser(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_ORG_USER_VALUE));
    double const iForce(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE));
    double const iRange(iter.GetNewDoubleValue(CRITERIA_ID_FORCE_IRANGE));
    double vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN_CACHE));
    if (isValidVclampmin)
      vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
    double vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX_CACHE));
    if (isValidVclampmax)
      vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
    int	const connectMode(iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE));

    if ((connectMode == VI_MODE_VM) && (iForceOrgUser != 0.0)) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero current if connect mode is in measured voltage (HSI2x_PPMU/FORCEI_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VIConnectModeS(connectMode),
        __FILE__,
        __LINE__);
        return;
    }
    // Program the current force, range, and clamps
    setCurrent(hwc, iForce, iRange, vClampMax, vClampMin, measType);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "setForceIWithClamps(): End", pins);
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceIWithClamps(): End", pins);
#endif
}

void HSI2xPPMU_PR_FORCEI_SETUP::setVClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
  bool const isValidVclampmin(st.Vclampmin != UTL_VOID);
  bool const isValidVclampmax(st.Vclampmax != UTL_VOID);

  UTL_SERIALIZER serializer (pins, criteria, false);
  if (isValidVclampmin)
    serializer.SetDouble (CRITERIA_ID_VCLAMP_MIN, st.Vclampmin);
  if (isValidVclampmax)
    serializer.SetDouble (CRITERIA_ID_VCLAMP_MAX, st.Vclampmax);

  Core::HWContext hwc;
  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter) {
    Core::HWContext::ResourcePusher pushit(hwc, iter.GetResource());
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    double vClampMin(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN_CACHE));
    if (isValidVclampmin)
      vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
    double vClampMax(iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX_CACHE));
    if (isValidVclampmax)
      vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
    double const iForce(iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE));
    double const iRange(iter.GetOldDoubleValue(CRITERIA_ID_FORCE_IRANGE));
    VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));
    VI_MEASURE_TYPE const measType(static_cast<VI_MEASURE_TYPE> (iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE)));

    if (VI_FORCE_I != forceType) {
      // nothing to do, just update the cache
      // only apply if we are actually in ForceI mode
      continue;
    }

    // Program the current force, range, and type for HSI2x_PPMU 
    setCurrent(hwc, iForce, iRange, vClampMax, vClampMin, measType);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "setVClamps(): End", pins);
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setVClamps(): End", pins);
#endif
}

bool HSI2xPPMU_PR_FORCEI_SETUP::setCurrent(
  Core::HWContext & hwc,
  double iForce,
  double iRange,
  double vClampMax,
  double vClampMin,
  VI_MEASURE_TYPE measType)
{
  double const iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
#ifdef HW_DEBUG
  std::cout << "setCurrent: iForce = " << iForce  << " A"
    << ", PMU_FI_REF_VAL_LSB=" << PMU_FI_REF_VAL_LSB
    << ", iRange = " << iRange 
    << ", vClampMax = " << vClampMax
    << ", vClampMin = " << vClampMin
    << std::endl;
#endif

  Core::Resource rsrc(hwc.getResource());

  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::Register &reg(hwc.getRegister());
    Core::RegisterBus &regBus((*segItr).getRegisterBus());
    reg.setResource(*segItr);

    // IMeasure range follows IForce range when forcing current
    reg.write(PE_CH_ANALOG_CTL,
              PE_CH_ANALOG_CTL_IM_WE |
                (getIMeasRangeSel(iRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
              PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                (getIForceRangeSel(iRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));

    // convert vclamps to hex values
    unsigned int vClampMaxHwVal(convertDouble2Int(vClampMax, PMU_VC_REF_VCL_LSB, PMU_VC_REF_VCL));
    unsigned int vClampMinHwVal(convertDouble2Int(vClampMin, PMU_VC_REF_VCL_LSB, PMU_VC_REF_VCL));
    reg.write(PMU_VC_REF, 
      PMU_VC_REF_VCH_WE | (vClampMaxHwVal << PMU_VC_REF_VCH_OFFSET) |
      PMU_VC_REF_VCL_WE | (vClampMinHwVal << PMU_VC_REF_VCL_OFFSET));

    // convert iForce to a hex value
    int iForceHwVal(convertDouble2Int(iForce, iRangeLsb, PMU_FI_REF_VAL));
    reg.write(PMU_FI_REF, iForceHwVal); 

    reg.write(PMU_CFG, PMU_CFG_FVFI_WE | PMU_CFG_FVFI); // PMU_CFG_FVFI (1 for current)

    {
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

#ifdef IC_DEBUG
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());
      unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
      double const iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
      bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
      bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
      std::cout << "setCurrent:"
        << " iForce=" << iForce
        << ", iRange=" << iRange
        << ", iClamp=" << iClamp
        << ", iSinkEnable=" << iSinkEnable
        << ", iSrcEnable=" << iSrcEnable
        << std::endl;
    }
#endif
  }
  return true;
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_FORCEI_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
HSI2xPPMU_PR_FORCEI_SETUP_DIAG::HSI2xPPMU_PR_FORCEI_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  HSI2xPPMU_PR_FORCEI_SETUP(propertyId, usageFlags, false)
{
}

bool HSI2xPPMU_PR_FORCEI_SETUP_DIAG::setCurrent(
  Core::HWContext & hwc,
  double iForce,
  double iRange,
  double vClampMax,
  double vClampMin,
  VI_MEASURE_TYPE measType)
{
  double const iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
#ifdef HW_DEBUG
  std::cout << "setCurrent: iForce = " << iForce 
    << ", PMU_FI_REF_VAL_LSB=" << PMU_FI_REF_VAL_LSB
    << ", iRange = " << iRange 
    << ", vClampMax = " << vClampMax
    << ", vClampMin = " << vClampMin
    << std::endl;
#endif

  Core::Resource rsrc(hwc.getResource());

  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::RegisterBus &regBus((*segItr).getRegisterBus());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    // IMeasure range follows IForce range when forcing current
    reg.write(PE_CH_ANALOG_CTL,
              PE_CH_ANALOG_CTL_IM_WE |
                (getIMeasRangeSel(iRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
              PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                (getIForceRangeSel(iRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
 
    // convert vclamps to hex values
    unsigned int vClampMaxHwVal(convertDouble2Int(vClampMax, PMU_VC_REF_VCL_LSB, PMU_VC_REF_VCL));
    unsigned int vClampMinHwVal(convertDouble2Int(vClampMin, PMU_VC_REF_VCL_LSB, PMU_VC_REF_VCL));
    reg.write(PMU_VC_REF, 
      PMU_VC_REF_VCH_WE | (vClampMaxHwVal << PMU_VC_REF_VCH_OFFSET) |
      PMU_VC_REF_VCL_WE | (vClampMinHwVal << PMU_VC_REF_VCL_OFFSET)); 
    
#if 0
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());
      int vcRef(reg.read(PMU_VC_REF));
      std::cout << "vClampMax=" << vClampMax
        << ", vClampMin=" << vClampMin
        << std::hex
        << ", vClampMaxHwVal=0x=" << vClampMaxHwVal
        << ", vClampMinHwVal=0x=" << vClampMinHwVal
        << ", PMU_VC_REF=0x" << vcRef 
        << std::dec
        << ", vClampMaxRead=" << convertSignInt2Double(vcRef, PMU_VC_REF_VCH_LSB, PMU_VC_REF_VCH)
        << ", vClampMinRead=" << convertSignInt2Double(vcRef, PMU_VC_REF_VCL_LSB, PMU_VC_REF_VCL)
        << std::endl;
    }
    reg.setResource(*segItr);
#endif

    // convert iForce to a hex value
    int iForceHwVal(convertDouble2Int(iForce, iRangeLsb, PMU_FI_REF_VAL));
    reg.write(PMU_FI_REF, iForceHwVal);

    reg.write(PMU_CFG, PMU_CFG_FVFI_WE | PMU_CFG_FVFI); // PMU_CFG_FVFI (1 for current)

    {
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

#ifdef IC_DEBUG
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());
      unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
      double const iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
      bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
      bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
      std::cout << "setCurrent:"
        << " iForce=" << iForce
        << ", iRange=" << iRange
        << ", iClamp=" << iClamp
        << ", iSinkEnable=" << iSinkEnable
        << ", iSrcEnable=" << iSrcEnable
        << std::endl;
    }
#endif
  }

  return true;
}

/*******************************************************
*****               Measure Section                 ****
*******************************************************/

/////////////////////////////////////////
// class HSI2xPPMU_PR_MEASURE_INITIALIZE
///////////////////////////////////////// 

HSI2xPPMU_PR_MEASURE_INITIALIZE::HSI2xPPMU_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags):
  UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
{
  criteria.AddInt   (CRITERIA_ID_MEASURE_TYPE,	 UTL_CRITERION_SCALAR, PrMeasureType);
  criteria.AddInt   (CRITERIA_ID_FORCE_TYPE,	 UTL_CRITERION_SCALAR, PrForceType);
  criteria.AddDouble(CRITERIA_ID_MEASURE_VRANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  criteria.AddDouble(CRITERIA_ID_MEASURE_VRANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureIRange);
}

void HSI2xPPMU_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value) 
{
  /*
  "	Number of samples - 1
  "	Inter-sample delay - 0s
  "	Measure filter type - FILTER_BYPASS
  "	Measure range - maximum open
  "	Invalid measure value - UTL_FAIL_VALUE
  */
 // int val(value);
  utl_IPinMLIter pinItr;

#if 1

  VIMeasureTypeM1D measTypes;
  bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
  VIForceTypeM1D forceTypes;
  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
  FloatM1D vRanges;
  bool const isSameVRange(PrMeasureVRange->GetScalar(pins, vRanges));
  FloatM1D iRanges;
  bool const isSameIRange(PrMeasureIRange->GetScalar(pins, iRanges));

  if (isSameMeasType         &&
      isSameForceType        &&
      isSameVRange           &&
      isSameIRange)
  {
    VI_MEASURE_TYPE     measType(measTypes.GetScalarValue()); 
    VI_FORCE_TYPE       forceType(forceTypes.GetScalarValue());

    double const oldMeasRange((measType == VI_MEASURE_V) ? vRanges.GetScalarValue() : iRanges.GetScalarValue());
    double actualMeasRange((measType == VI_MEASURE_V) ? DEFAULT_VMEAS_RANGE : DEFAULT_IRANGE);

    bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);
 
    setMeasInit(
      pins,
      measType,
      forceType,
      actualMeasRange,
      isMeasRangeChanged);

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      if (measType == VI_MEASURE_V) {
        PrMeasureVRange->SetCache (inst, actualMeasRange);
      } else {
        if (forceType == VI_FORCE_V) {
          PrMeasureIRange->SetCache (inst, actualMeasRange);
          PrIForceRange->SetCache(inst, actualMeasRange);
        }
      }
      PrMeasureSamples->SetCache (inst, DEFAULT_MEASURE_SAMPLES);
      PrMeasureDelay->SetCache (inst, MEASURE_DELAY);
      PrMeasureInvalid->SetCache (inst, DEFAULT_INVALID_MEASURE_VALUE);
    }
  } else {
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);
    utl_IREnumM1DIter  forceTypeItr(forceTypes, pinItr);
    utl_IRFloatM1DIter measVRangeItr(vRanges, pinItr);
    utl_IRFloatM1DIter measIRangeItr(iRanges, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      VI_MEASURE_TYPE     measType((VI_MEASURE_TYPE) (*measTypeItr));
      VI_FORCE_TYPE       forceType((VI_FORCE_TYPE) (*forceTypeItr));
      double const oldMeasRange((measType == VI_MEASURE_V) ? *measVRangeItr : *measIRangeItr);
      double actualMeasRange((measType == VI_MEASURE_I) ? DEFAULT_IRANGE : DEFAULT_VMEAS_RANGE);

      bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);

      setMeasInit(
        *pinItr,
        measType,
        forceType,
        actualMeasRange,
        isMeasRangeChanged);

      if (measType == VI_MEASURE_V) {
        PrMeasureVRange->SetCache (inst, actualMeasRange);
      } else {
        if (forceType == VI_FORCE_V) {
          PrMeasureIRange->SetCache (inst, actualMeasRange);
          PrIForceRange->SetCache(inst, actualMeasRange);
        }
      }
      PrMeasureSamples->SetCache (inst, DEFAULT_MEASURE_SAMPLES);
      PrMeasureDelay->SetCache (inst, MEASURE_DELAY);
      PrMeasureInvalid->SetCache (inst, DEFAULT_INVALID_MEASURE_VALUE);
    }
  }
#endif

#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "MEASURE_INITIALIZE::Write(): End", pins);
#endif
}

void HSI2xPPMU_PR_MEASURE_INITIALIZE::setMeasInit(
  const utl_IPinML& pins,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  double actualMeasRange,
  bool isMeasRangeChanged)
{
#ifdef HW_DEBUG
  //readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_INITIALIZE::setMeasInit(): Begin", pins);
#endif

  Core::HWContext hwc;
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    if (forceType == VI_FORCE_V) {
      // set measure range
      // select current range if a current measurement; otherwise, only one voltage measure range
      if (isMeasRangeChanged && measType == VI_MEASURE_I) {
        // IForce range follows IMeasure range when forcing voltage
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
      }
    }
    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));
  }

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasInit:",
    pins,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasInit(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_INITIALIZE::setMeasInit(): End", pins);
#endif
}

void HSI2xPPMU_PR_MEASURE_INITIALIZE::setMeasInit(
  const utl_PinSRec& pin,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  double actualMeasRange,
  bool isMeasRangeChanged)
{
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_INITIALIZE::setMeasInit(): Begin", pin);
#endif

  Core::HWContext hwc;
  Core::Resource rsrc(pin.GetTesterBusResourceItem());
  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    if (forceType == VI_FORCE_V) {
      // set measure range
      // select current range if a current measurement; otherwise, only one voltage measure range
      if (isMeasRangeChanged && measType == VI_MEASURE_I) {
        // IForce range follows IMeasure range when forcing voltage
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
      }
    }
    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));
  }

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasInit:",
    pin,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasInit(): End", pin);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_INITIALIZE::setMeasInit(): End", pin);
#endif
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_MEASURE_CLEAR
/////////////////////////////////////////

void HSI2xPPMU_PR_MEASURE_CLEAR::Write(const utl_IPinML& pins, const int& value)
{
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    MeasuredSamples & measuredSamples(measuredSampleMap[inst]);
    measuredSamples.clear();
    timeoutStatusMap.erase(inst);
  }
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_READ_MEASURE_AVERAGE
/////////////////////////////////////////

void HSI2xPPMU_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& results)
{
  int const numPins(pins.GetNumPins());
  VIMeasureTypeM1D measTypeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_TYPE, pins, measTypeM1D);
  FloatM1D measIRangeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_IRANGE, pins, measIRangeM1D);
  FloatM1D invalidM1D(numPins);
  propMgr->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);

  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter   resultItr(results, pinItr);
  utl_IREnumM1DIter     measTypeItr(measTypeM1D, pinItr);
  utl_IRFloatM1DIter    measIRangeItr(measIRangeM1D, pinItr);
  utl_IRFloatM1DIter    invalidItr(invalidM1D, pinItr);
  double const timeout(PrTimeout->GetCache());

  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    int const inst((*pinItr).GetInstance());

    VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE)*measTypeItr);
    double const measIRange(*measIRangeItr);
    VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)PrMeasureMode->GetCache(inst));

    bool timeoutStatus(false);
    TimeoutStatusMap::iterator timeoutStatusItr(timeoutStatusMap.find(inst));
    if (timeoutStatusItr != timeoutStatusMap.end()) {
      timeoutStatus = timeoutStatusItr->second;
    } else {
      timeoutStatus = waitForMeasure(*pinItr, inst, timeout / numPins);
    }

    if (timeoutStatus) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Timeout when calling VI.ReadMeasureAverage.",
        *pinItr,
        VIMeasureModeS(measMode),
        __FILE__,
        __LINE__);
      return;
    } 

    Core::HWContext hwc;
    double measuredValue(0.0);
    unsigned int samples(PrMeasureSamples->GetCache(inst));
    Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());  // Assure HWC references our instrument.
    measuredValue = convertSignInt2Double(
      reg.read(ADC_ACCUM),
      (measType == VI_MEASURE_V) ? ADC_ACCUM_ADC_READ_LSB : getILsbWeight(ADC_ACCUM_ADC_READ_I_LSB, measIRange),
      ADC_ACCUM_ADC_READ);
    measuredValue /= samples;
#ifdef HW_DEBUG
    std::cout << "Read measure: inst = " << inst << std::hex << ", ADC_ACCUM = 0x" << (reg.read(ADC_ACCUM) & ADC_ACCUM_ADC_READ) << std::dec << ", measuredValue = " << measuredValue << ", samples=" << samples << std::endl;
#endif

#if 0
    reg.write(ADC_MEAS_P, 0x0);
    std::cout << "ADC_MEAS: ";
    for (int i = 0; i < samples; ++i) {
      if (i)
        std::cout << ",";
      std::cout << std::hex << "0x" << reg.read(ADC_MEAS) << std::dec;
    }
    std::cout << std::endl << std::endl;
#endif

    if (!hwc.isSimMode()) {
      *resultItr = measuredValue; 
      //std::cout << "meas = " << measuredValue << std::endl;
    } else {
      // since this function return measure average, the measure value is 0
      // for both measure modes
      *resultItr = 0.0;
    }
  }//pinItr
}//read 

/////////////////////////////////////////
// class HSI2xPPMU_PR_READ_MEASURE_COUNT
/////////////////////////////////////////

void HSI2xPPMU_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results) 
{
  int const numPins(pins.GetNumPins());
  double const timeout(PrTimeout->GetCache());
  utl_IPinMLIter pinItr;
  utl_IRWUnsignedM1DIter resultItr(results, pinItr);

  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    int const inst((*pinItr).GetInstance());

    VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)PrMeasureMode->GetCache(inst));

    bool timeoutStatus(false);
    TimeoutStatusMap::iterator timeoutStatusItr(timeoutStatusMap.find(inst));
    if (timeoutStatusItr != timeoutStatusMap.end()) {
      timeoutStatus = timeoutStatusItr->second;
    } else {
      timeoutStatus = waitForMeasure(*pinItr, inst, timeout / numPins);
    }

    if (timeoutStatus) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Timeout when calling VI.ReadMeasureCount.",
        *pinItr,
        VIMeasureModeS(measMode),
        __FILE__,
        __LINE__);
      return;
    } 

    //*resultItr = PrMeasureSamples->GetCache((*pinItr).GetInstance());
    *resultItr = DEFAULT_MEASURE_SAMPLES;
  }//pinItr
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_MEASURE_SETUP
/////////////////////////////////////////

HSI2xPPMU_PR_MEASURE_SETUP::HSI2xPPMU_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
  StartMeasureVCriteria(false),
  StartMeasureICriteria(false),
  MeasureVAverageCriteria(false),
  MeasureIAverageCriteria(false),
  MeasureVSamplesCriteria(false),
  MeasureISamplesCriteria(false),
  SetVRangeCriteria(false),
  SetIRangeCriteria(false)
{
  // Initialize Criteria IDs for startMeasure, and startAtomicMeasure
  StartMeasureVCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_V);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, PrMeasureMode);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  StartMeasureVCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);

  StartMeasureICriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_I);
  StartMeasureICriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, PrMeasureMode);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  StartMeasureICriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  StartMeasureICriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);

  // Intialize Criteria ID for measureAvgSamples
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_V);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_AVERAGE);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  MeasureVAverageCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);

  MeasureIAverageCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_I);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_AVERAGE);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  MeasureIAverageCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);

  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_V);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_SAMPLES);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  MeasureVSamplesCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);

  MeasureISamplesCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_I);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_SAMPLES);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  MeasureISamplesCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);

  // Intialize Criteria ID for setMeasureRange
  SetVRangeCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE_MR, UTL_CRITERION_SCALAR, PrMeasureVRange);
  SetVRangeCriteria.AddInt (CRITERIA_ID_FORCE_TYPE_MR, UTL_CRITERION_SCALAR, PrForceType);
  SetVRangeCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE_MR, UTL_CRITERION_SCALAR, PrIForceRange);

  SetIRangeCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE_MR, UTL_CRITERION_SCALAR, PrMeasureIRange);
  SetIRangeCriteria.AddInt (CRITERIA_ID_FORCE_TYPE_MR, UTL_CRITERION_SCALAR, PrForceType);
  SetIRangeCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE_MR, UTL_CRITERION_SCALAR, PrIForceRange);
}

bool HSI2xPPMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  switch (st.Task) {
  case UTL_VI_MEASURE_START_TASK: {
    // here we need to check the pin and make sure they are from the same board.
    VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
      return false;
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
      return false;
    if (st.MeasType == VI_MEASURE_I) { 
      if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range))
        return false;
    } else {
      if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range))
        return false;
    }
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
      return false; 	

    break;
  }
  case UTL_VI_ATOMIC_MEASURE_START_TASK: {
    VIMeasureTypeM1D measType(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_TYPE, pins, measType))
      return false;
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_MODE, pins, st.MeasMode))
      return false;
    break;
  }
  case UTL_VI_MEASURE_VRANGE_TASK:
    //just the v range is passed in isnt this validated by the add constraints?
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_VRANGE, pins, st.Range))
      return false;
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_IRANGE, pins, st.Range))
      return false;
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES, pins, st.Samples))
      return false;
    break;
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
  case UTL_VI_MEASURE_DELAY_TASK:
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
  case UTL_VI_MEASURE_FILTER_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK:
    break; // no supported but no fault
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HSI2xPPMU_PR_MEASURE_SETUP)", 
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false; 
  }
  return true;
}

void HSI2xPPMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  utl_IPinMLIter pinItr;

  switch (st.Task) {
  case UTL_VI_MEASURE_START_TASK:
    startMeasure(pins, st);
    break;
  case UTL_VI_ATOMIC_MEASURE_START_TASK:
    startAtomicMeasure(pins, st);
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
  case UTL_VI_MEASURE_IRANGE_TASK:
    setMeasureRange(pins, st);
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    setMeasureSamples(pins, st);
    break;
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    measureAvgSamples(pins, st);
    break;
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
  case UTL_VI_MEASURE_FILTER_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK:
  case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
  case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
  case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
    break; // no supported but no fault
  default:
   break;
  }//switch

}//write

void HSI2xPPMU_PR_MEASURE_SETUP::startMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  VI_MEASURE_TYPE const  measType(st.MeasType.GetScalarValue()); // always scalar for measure type
  double const timeoutPerPin(PrTimeout->GetCache() / pins.GetNumPins());

  UTL_SERIALIZER serializer (pins, measType == VI_MEASURE_V ? StartMeasureVCriteria : StartMeasureICriteria, false);
  serializer.SetInt (CRITERIA_ID_MEASURE_MODE, st.MeasMode);
  serializer.SetDouble (CRITERIA_ID_MEASURE_RANGE, st.Range);
  serializer.SetUnsigned (CRITERIA_ID_MEASURE_SAMPLES, st.Samples);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
  {
    VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
    double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
    double const iForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
    unsigned int const measSamples = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    double actualMeasRange(measRange);
    if (measType == VI_MEASURE_V) {
      if (!promoteVMeasRange(measRange, actualMeasRange))
        return;
    } else {
      if (forceType == VI_FORCE_V) {
        if (!promoteIRange(measRange, actualMeasRange, false))
          return;
      } else {
        actualMeasRange = iForceRange;
      }
    }

    unsigned int measFieldModified(0);
    utl_IPinML ipins(iter.GetIPinML());
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      timeoutStatusMap.erase(inst);
      checkCache(
        inst,
        measType,
        measMode,
        actualMeasRange,
        measSamples,
        measFieldModified); 
    }

    if (measMethod == MEASURE_PARALLEL) {
      setMeasure(
        ipins,
        iter,
        forceType,
        measType,
        measMode,
        actualMeasRange,
        measSamples,
        measFieldModified);
    } else if (measMethod == MEASURE_SERIAL) {
      for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        setMeasure(
          *pinItr,
          (*pinItr).GetInstance(),
          timeoutPerPin,
          forceType,
          measType,
          measMode,
          actualMeasRange,
          measSamples,
          measFieldModified);
      }
    }

    if (measFieldModified) {
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        updateCache(
          inst,
          measType,
          measMode,
          actualMeasRange,
          measSamples,
          measFieldModified);
      }
    }
  }

  for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
  {
    VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
    double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
    double const iForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
    unsigned int const measSamples = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    double actualMeasRange(measRange);
    if (measType == VI_MEASURE_V) {
      if (!promoteVMeasRange(measRange, actualMeasRange))
        return;
    } else {
      if (forceType == VI_FORCE_V) {
        if (!promoteIRange(measRange, actualMeasRange, false))
          return;
      } else {
        actualMeasRange = iForceRange;
      }
    }

    unsigned int measFieldModified(0);
    int const inst((iter.GetPinSRec()).GetInstance());
    timeoutStatusMap.erase(inst);
    if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
      checkCache(
        inst,
        measType,
        measMode,
        actualMeasRange,
        measSamples,
        measFieldModified); 

    setMeasure(
      iter.GetPinSRec(),
      inst,
      timeoutPerPin,
      forceType,
      measType,
      measMode,
      actualMeasRange,
      measSamples,
      measFieldModified);

    if (measFieldModified)
      updateCache(
        inst,
        measType,
        measMode,
        actualMeasRange,
        measSamples,
        measFieldModified);
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "startMeasure(): End", pins);
#endif
}

void HSI2xPPMU_PR_MEASURE_SETUP::startAtomicMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  VI_MEASURE_TYPE const  measType(st.MeasType.GetScalarValue()); // always scalar for measure type
  double const timeoutPerPin(PrTimeout->GetCache() / pins.GetNumPins());

  UTL_SERIALIZER serializer (pins, measType == VI_MEASURE_V ? StartMeasureVCriteria : StartMeasureICriteria, false);
  serializer.SetInt (CRITERIA_ID_MEASURE_MODE, st.MeasMode);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
  {
    VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
    double const measRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
    unsigned int const measSamples = iter.GetOldIntValue(CRITERIA_ID_MEASURE_SAMPLES);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    unsigned int measFieldModified(0);
    utl_IPinML ipins(iter.GetIPinML());
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      timeoutStatusMap.erase(inst);
      checkCache(
        inst,
        measType,
        measMode,
        measFieldModified); 
    }

    if (measMethod == MEASURE_PARALLEL) {
      setMeasure(
        ipins,
        iter,
        forceType,
        measType,
        measMode,
        measRange,
        measSamples,
        measFieldModified);
    } else if (measMethod == MEASURE_SERIAL) {
      for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        setMeasure(
          *pinItr,
          (*pinItr).GetInstance(),
          timeoutPerPin,
          forceType,
          measType,
          measMode,
          measRange,
          measSamples,
          measFieldModified);
      }
    }

    if (measFieldModified) {
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        updateCache(
          inst,
          measType,
          measMode,
          measFieldModified);
      }
    }
  }

  for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
  {
    VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
    double const measRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
    unsigned int const measSamples = iter.GetOldIntValue(CRITERIA_ID_MEASURE_SAMPLES);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    unsigned int measFieldModified(0);
    int const inst((iter.GetPinSRec()).GetInstance());
    timeoutStatusMap.erase(inst);
    if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
      checkCache(
        inst,
        measType,
        measMode,
        measFieldModified);

    setMeasure(
      iter.GetPinSRec(),
      inst,
      timeoutPerPin,
      forceType,
      measType,
      measMode,
      measRange,
      measSamples,
      measFieldModified);

    if (measFieldModified)
      updateCache(
        inst,
        measType,
        measMode,
        measFieldModified);
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "startAtomicMeasure(): End", pins);
#endif
}

void HSI2xPPMU_PR_MEASURE_SETUP::setMeasureRange(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;
  bool const isVRange(st.Task == UTL_VI_MEASURE_VRANGE_TASK ? true : false);

  UTL_SERIALIZER serializer (pins, isVRange ? SetVRangeCriteria : SetIRangeCriteria, false);
  serializer.SetDouble (CRITERIA_ID_MEASURE_RANGE_MR, st.Range);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
  {
    double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE_MR);
    double const iForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE_MR);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE_MR);

    // switch measure type to match with vrange or irange temporarily
    VI_MEASURE_TYPE measType(isVRange ? VI_MEASURE_V : VI_MEASURE_I);
    double actualMeasRange(measRange);
    if (isVRange) {
      if (!promoteVMeasRange(measRange, actualMeasRange))
        return;
    } else {
      if (forceType == VI_FORCE_V) {
        if (!promoteIRange(measRange, actualMeasRange, false))
          return;
      } else {
        actualMeasRange = iForceRange;
      }
    }

    bool isMeasRangeModified(false);
    utl_IPinML ipins(iter.GetIPinML());
    for (pinItr = ipins.Begin(); !pinItr.End() && !isMeasRangeModified; ++pinItr) {
      int const inst((*pinItr).GetInstance());
      if (isVRange) {
        if (!PrMeasureVRange->IsRedundant (inst, actualMeasRange))
          isMeasRangeModified = true;
      } else {
        if (!PrMeasureIRange->IsRedundant (inst, actualMeasRange))
          isMeasRangeModified = true;
      }
    }
    if (!isMeasRangeModified)
      continue;

    setMeasRange(
      pins,
      measType,
      forceType,
      isVRange,
      actualMeasRange);

    // Need to update the cache AFTER a successful write to the hw
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      if (measType == VI_MEASURE_I) {
        PrMeasureIRange->SetCache(inst, actualMeasRange);
      } else {
        PrMeasureVRange->SetCache(inst, actualMeasRange);
      }
    }
  }

  for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
  {
    double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE_MR);
    double const iForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE_MR);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE_MR);

    // switch measure type to match with vrange or irange temporarily
    VI_MEASURE_TYPE measType(isVRange ? VI_MEASURE_V : VI_MEASURE_I);
    double actualMeasRange(measRange);
    if (isVRange) {
      if (!promoteVMeasRange(measRange, actualMeasRange))
        return;
    } else {
      if (forceType == VI_FORCE_V) {
        if (!promoteIRange(measRange, actualMeasRange, false))
          return;
      } else {
        actualMeasRange = iForceRange;
      }
    }

    int const inst((iter.GetPinSRec()).GetInstance());
    if (isVRange) {
      if (PrMeasureVRange->IsRedundant(inst, actualMeasRange))
        continue;
    } else {
      if (PrMeasureIRange->IsRedundant(inst, actualMeasRange))
        continue;
    }

    setMeasRange(
      iter.GetPinSRec(),
      measType,
      forceType,
      isVRange,
      actualMeasRange);
 
    if (measType == VI_MEASURE_I) {
      PrMeasureIRange->SetCache(inst, actualMeasRange);
    } else {
      PrMeasureVRange->SetCache(inst, actualMeasRange);
    } 
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setMeasureRange(): End", pins);
#endif
}

void HSI2xPPMU_PR_MEASURE_SETUP::setMeasureSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;
  VIMeasureModeM1D measModes;
  bool const isSameMeasMode(PrMeasureMode->GetScalar(pins, measModes));
  if (isSameMeasMode && st.Samples.GetDataConfig() == SV_SCALAR_S) {
    unsigned int const measSamples(st.Samples.GetScalarValue());

    bool isSampleModified(false);
    for (pinItr = pins.Begin(); !pinItr.End() && !isSampleModified; ++pinItr) {
      int const inst((*pinItr).GetInstance());
      if (!PrMeasureSamples->IsRedundant(inst, measSamples))
        isSampleModified = true;
    }
    if (!isSampleModified)
      return;

    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      PrMeasureSamples->SetCache(inst, measSamples);
    }
  } else {
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IRUnsignedM1DIter measSamplesItr(st.Samples, pinItr);
    utl_IREnumM1DIter     measModeItr(measModes, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      unsigned int const measSamples(*measSamplesItr);
     // VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)*measModeItr);
        
      if (PrMeasureSamples->IsRedundant(inst, measSamples))
        continue;

      PrMeasureSamples->SetCache(inst, measSamples);
    }
  }
}

void HSI2xPPMU_PR_MEASURE_SETUP::measureAvgSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  bool const isMeasAvg(
    (st.Task == UTL_VI_MEASURE_VAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_VDIFF_AVERAGE_TASK) ? true : false);
  VI_MEASURE_MODE const measMode (isMeasAvg ? VI_MEASURE_AVERAGE : VI_MEASURE_SAMPLES);
  bool const isCurrent(
    (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? true : false);
  VI_MEASURE_TYPE const measType (isCurrent ? VI_MEASURE_I : VI_MEASURE_V);
  double const timeoutPerPin(PrTimeout->GetCache() / pins.GetNumPins());

  UTL_SERIALIZER serializer (
    pins,
    measType == VI_MEASURE_V ?
      (measMode == VI_MEASURE_AVERAGE ? MeasureVAverageCriteria : MeasureVSamplesCriteria) :
      (measMode == VI_MEASURE_AVERAGE ? MeasureIAverageCriteria : MeasureISamplesCriteria),
    false);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
  {
    unsigned int const measSamples = iter.GetOldUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
    double actualMeasRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    unsigned int measFieldModified(0);
    utl_IPinML ipins(iter.GetIPinML());
    for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      timeoutStatusMap.erase(inst);
      checkCache(
        inst,
        measType,
        measMode,
        measFieldModified); 
    }

    if (measMethod == MEASURE_PARALLEL) {
      setMeasure(
        ipins,
        iter,
        forceType,
        measType,
        measMode,
        actualMeasRange,
        measSamples,
        measFieldModified);
    } else if (measMethod == MEASURE_SERIAL) {
      for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        setMeasure(
          *pinItr,
          (*pinItr).GetInstance(),
          timeoutPerPin,
          forceType,
          measType,
          measMode,
          actualMeasRange,
          measSamples,
          measFieldModified);
      }
    }

    if (measFieldModified) {
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        updateCache(
          inst,
          measType,
          measMode,
          measFieldModified);
      }
    }
  }

  for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
  {
    unsigned int const measSamples = iter.GetOldUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
    double actualMeasRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    unsigned int measFieldModified(0);
    int const inst((iter.GetPinSRec()).GetInstance());
    timeoutStatusMap.erase(inst);
    if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
      checkCache(
        inst,
        measType,
        measMode,
        measFieldModified); 

    setMeasure(
      iter.GetPinSRec(),
      inst,
      timeoutPerPin,
      forceType,
      measType,
      measMode,
      actualMeasRange,
      measSamples,
      measFieldModified);

    if (measFieldModified)
      updateCache(
        inst,
        measType,
        measMode,
        measFieldModified);
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "measureAvgSamples(): End", pins);
#endif
}

void HSI2xPPMU_PR_MEASURE_SETUP::setMeasRange(
  const utl_IPinML& pins,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  bool isVRange,
  double actualMeasRange)
{
  Core::HWContext hwc;
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    // set measure range
    if (forceType == VI_FORCE_V) {
      if (measType == VI_MEASURE_I) {
        // IForce range follows IMeas range
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
        reg.write(PMU_CFG,
          PMU_CFG_FVFI_WE | 0 |            // 0 for force voltage)
          PMU_CFG_MVMI_WE | PMU_CFG_MVMI); // 1 for measure current
      }
    }
  }

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasRange:",
    pins,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasRange(): End", pins);
#endif

}

void HSI2xPPMU_PR_MEASURE_SETUP::setMeasRange(
  const utl_PinSRec& pin,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  bool isVRange,
  double actualMeasRange)
{
  Core::HWContext hwc;
  Core::Resource rsrc(pin.GetTesterBusResourceItem());
  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    // set measure range
    if (measType == VI_MEASURE_I) {
      if (forceType == VI_FORCE_V) {
        // IForce range follows IMeas range
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
        reg.write(PMU_CFG,
          PMU_CFG_FVFI_WE | 0 |            // 0 for force voltage)
          PMU_CFG_MVMI_WE | PMU_CFG_MVMI); // 1 for measure current
      }
    }
  }

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasRange:",
    pin,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasRange(): End", pin);
#endif
}


void HSI2xPPMU_PR_MEASURE_SETUP::checkCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  unsigned int & measFieldModified)
{
  if (!(measFieldModified & MEAS_TYPE_BIT) && !PrMeasureType->IsRedundant(inst, measType))
    measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
  if (!(measFieldModified & MEAS_MODE_BIT) && !PrMeasureMode->IsRedundant(inst, measMode))
    measFieldModified |= MEAS_MODE_BIT;
}

void HSI2xPPMU_PR_MEASURE_SETUP::checkCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int & measFieldModified)
{
  if (!(measFieldModified & MEAS_TYPE_BIT) && !PrMeasureType->IsRedundant(inst, measType))
    measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
  if (!(measFieldModified & MEAS_RANGE_BIT)) {
    if (measType == VI_MEASURE_I) {
      if (!PrMeasureIRange->IsRedundant(inst, actualMeasRange))
        measFieldModified |= MEAS_RANGE_BIT;
    } else {
      if (!PrMeasureVRange->IsRedundant(inst, actualMeasRange))
        measFieldModified |= MEAS_RANGE_BIT;
    }
  }
  if (!(measFieldModified & MEAS_MODE_BIT) && !PrMeasureMode->IsRedundant(inst, measMode))
    measFieldModified |= MEAS_MODE_BIT;
  if (!(measFieldModified & MEAS_SAMPLES_BIT) && !PrMeasureSamples->IsRedundant(inst, measSamples))
    measFieldModified |= MEAS_SAMPLES_BIT;
}

void HSI2xPPMU_PR_MEASURE_SETUP::setMeasure(
  utl_IPinML const & pins,
  UTL_SERIALIZER_PHX_ITER & iter,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP::setMeasure(): Begin", pins);
#endif

  Core::HWContext hwc;
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  double const timeout(PrTimeout->GetCache());
  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.
    Core::RegisterBus &regBus((*segItr).getRegisterBus());

    // set measure range
    if (forceType == VI_FORCE_V) {
      if (measType == VI_MEASURE_I) {
        // IForce range follows IMeas range
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
      }
    }

    int const cfg(PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI));
    reg.write(PMU_CFG, cfg);

    // set measure samples
    reg.write(ADC_CSR, (ADC_CSR_SMPL_WE | ((measSamples - 1) << ADC_CSR_SMPL_OFFSET)));
    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));

    // Select the P/N Aux monitor based on measure type
    if (measType == VI_MEASURE_V) {
      // select Sense and DG for Voltage measure.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    } else {
      // select raw_P/N for current measure.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    }

    // check for busy status
    {
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

    // trigger this channel adc to do measure.
    reg.write(ADC_CSR, ADC_CSR_GO); 
  }
  waitForMeasure(pins, iter, timeout);

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasure:",
    pins,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP::setMeasure(): End", pins);
#endif
}

void HSI2xPPMU_PR_MEASURE_SETUP::setMeasure(
  const utl_PinSRec& pin,
  int inst,
  double timeoutPerPin,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP::setMeasure(): Begin", pin);
#endif

  Core::Resource rsrc(pin.GetTesterBusResourceItem());
  Core::HWContext hwc;

  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
    Core::RegisterBus &regBus((*rItr).getRegisterBus());

    // set measure range
    if (forceType == VI_FORCE_V) {
      if (measType == VI_MEASURE_I) {
        // IForce range follows IMeas range
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
      }
    }

    int const cfg(PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI));
    reg.write(PMU_CFG, cfg);

    // set measure samples
    reg.write(ADC_CSR, (ADC_CSR_SMPL_WE | ((measSamples - 1) << ADC_CSR_SMPL_OFFSET)));

    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));

    // Select the P/N Aux monitor based on measure type
    if (measType == VI_MEASURE_V) {
      // select Sense and DG for Voltage measure.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    } else {
      // select MI 0-4 raw P/N.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    }

    {
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

    // trigger this channel adc to do measure.
    reg.write(ADC_CSR, ADC_CSR_GO); 
  }
  waitForMeasure(pin, inst, timeoutPerPin);

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasure:",
    pin,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2 
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pin);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP::setMeasure(): End", pin);
#endif
}

void HSI2xPPMU_PR_MEASURE_SETUP::updateCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  unsigned int measFieldModified)
{
  if (measFieldModified & MEAS_TYPE_BIT)
    PrMeasureType->SetCache(inst, measType);
  if (measFieldModified & MEAS_MODE_BIT)
    PrMeasureMode->SetCache(inst, measMode);
}

void HSI2xPPMU_PR_MEASURE_SETUP::updateCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
  if (measFieldModified & MEAS_TYPE_BIT)
    PrMeasureType->SetCache(inst, measType);
  if (measFieldModified & MEAS_RANGE_BIT) {
    if (measType == VI_MEASURE_I) {
      PrMeasureIRange->SetCache(inst, actualMeasRange);
    } else {
      PrMeasureVRange->SetCache(inst, actualMeasRange);
    } 
  }
  if (measFieldModified & MEAS_MODE_BIT)
    PrMeasureMode->SetCache(inst, measMode);
  if (measFieldModified & MEAS_SAMPLES_BIT)
    PrMeasureSamples->SetCache(inst, measSamples);
}

/////////////////////////////////////////
// class HSI2xPPMU_PR_MEASURE_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
HSI2xPPMU_PR_MEASURE_SETUP_DIAG::HSI2xPPMU_PR_MEASURE_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  HSI2xPPMU_PR_MEASURE_SETUP(propertyId, usageFlags)
{
}

void 
HSI2xPPMU_PR_MEASURE_SETUP_DIAG::setMeasure(
  utl_IPinML const & pins,
  UTL_SERIALIZER_PHX_ITER & iter,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): Begin", pins);
#endif

  Core::HWContext hwc;
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  double const timeout(PrTimeout->GetCache() / pins.GetNumPins());

  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.
    Core::RegisterBus &regBus((*segItr).getRegisterBus());

    // set measure range
    if (forceType == VI_FORCE_V) {
      if (measType == VI_MEASURE_I) {
        // IForce range follows IMeas range
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
      }
    }

    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

    // set measure samples
    reg.write(ADC_CSR, (ADC_CSR_SMPL_WE | ((measSamples - 1) << ADC_CSR_SMPL_OFFSET)));
    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));

    // Select the P/N Aux monitor based on measure type
    if (measType == VI_MEASURE_V) {
      // select Sense and DG for Voltage measure.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    } else {
      // select raw_P/N for current measure.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    }

    // check for busy status
    {
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

    // trigger this channel adc to do measure.
    reg.write(ADC_CSR, ADC_CSR_GO); 
  }
  waitForMeasure(pins, iter, timeout);

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasure:",
    pins,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2 
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): End", pins);
#endif
}

void 
HSI2xPPMU_PR_MEASURE_SETUP_DIAG::setMeasure(
  const utl_PinSRec & pin,
  int inst,
  double timeoutPerPin,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): Begin", pin);
#endif

  Core::Resource rsrc(pin.GetTesterBusResourceItem());
  Core::HWContext hwc;

  for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *rItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
    Core::RegisterBus &regBus((*rItr).getRegisterBus());

    // set measure range
    if (forceType == VI_FORCE_V) {
      if (measType == VI_MEASURE_I) {
        // IForce range follows IMeas range
        reg.write(PE_CH_ANALOG_CTL,
                  PE_CH_ANALOG_CTL_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));
      }
    }

    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

    // set measure samples
    reg.write(ADC_CSR, (ADC_CSR_SMPL_WE | ((measSamples - 1) << ADC_CSR_SMPL_OFFSET)));

    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));

    // Select the P/N Aux monitor based on measure type
    if (measType == VI_MEASURE_V) {
      // select Sense and DG for Voltage measure.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    } else {
      // select MI 0-4 raw P/N.
      reg.write(PE_CH_MON_CTL,
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
    }

    {
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

    // trigger this channel adc to do measure.
    reg.write(ADC_CSR, ADC_CSR_GO); 
  }
  waitForMeasure(pin, inst, timeoutPerPin);

#ifdef IC_DEBUG
  readIclampHwDbg(
    "setMeasure:",
    pin,
    measType,
    forceType,
    actualMeasRange);
#endif

#ifdef HW_DEBUG_2
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pin);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): End", pin);
#endif
}

/*******************************************************
*****               Misc Section                    ****
*******************************************************/

void HSI2xPPMU_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  double const timeout(PrTimeout->GetCache());
  unsigned int numPins(pins.GetNumPins());

  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    int const inst((*pinItr).GetInstance());
    TimeoutStatusMap::iterator timeoutStatusItr(timeoutStatusMap.find(inst));
    if (timeoutStatusItr != timeoutStatusMap.end()) {
      *valueItr = timeoutStatusItr->second;
    } else {
      *valueItr = waitForMeasure(*pinItr, inst, timeout / numPins);
    }
  }
}

void HSI2xPPMU_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*valueItr) = false;
}

void HSI2xPPMU_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
  utl_IPinMLIter pinItr;
  utl_IRWIntM1DIter alarmItr (st.Alarms, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*alarmItr) = VI_ALARM_NONE;
}

void HSI2xPPMU_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter creditItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*creditItr) = DEFAULT_DUTY_CYCLE_CREDIT;
}

void HSI2xPPMU_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value) 
{
  utl_IPinMLIter pinItr;

  setInit(pins);

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst = (*pinItr).GetInstance();
    timeoutStatusMap.erase(inst);

    // Config/Connect
    PrConnectPath->SetCache (inst, UTL::VI_DISCONNECTED);
    PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
    PrLsConnectMode->SetCache(inst, VI_MODE_LOCAL);
    PrSwitchMode->SetCache (inst, VI_SWITCH_HOT);

    // Clamp/Force
    PrIClampMin->SetCache (inst, -DEFAULT_ICLAMP);
    PrIClampMax->SetCache (inst, DEFAULT_ICLAMP);
    PrVClampMin->SetCache (inst, DEFAULT_MIN_VCLAMP);
    PrVClampMax->SetCache (inst, DEFAULT_MAX_VCLAMP);
    PrVForce->SetCache (inst, DEFAULT_VOLTAGE);
    PrVForceRange->SetCache (inst, DEFAULT_VFORCE_RANGE);
    PrIForce->SetCache (inst, DEFAULT_CURRENT);
    PrIForceRange->SetCache (inst, DEFAULT_IRANGE);
    PrForceType->SetCache(inst, VI_FORCE_V);

    // Measure
    PrMeasureInvalid->SetCache(inst, DEFAULT_INVALID_MEASURE_VALUE);
    PrMeasureType->SetCache(inst, VI_MEASURE_I);
    PrMeasureIRange->SetCache(inst, DEFAULT_IRANGE);
    PrMeasureVRange->SetCache(inst, DEFAULT_VMEAS_RANGE);
    PrMeasureMode->SetCache(inst, VI_MEASURE_AVERAGE);
    PrMeasureSamples->SetCache(inst, DEFAULT_MEASURE_SAMPLES);
    PrMeasureDelay->SetCache(inst, MEASURE_DELAY);
    PrMeasureFilterType->SetCache(inst, VI_FILTER_BYPASS);
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "INITIALIZE::Write(): End", pins);
#endif
}

void HSI2xPPMU_PR_INITIALIZE::setInit(const utl_IPinML& pins)
{
#ifdef HW_DEBUG
  //readHwStatus(DBG_ALL, "HSI2xPPMU_PR_INITIALIZE::setInit(): Begin", pin);
#endif

  Core::HWContext hwc;
  Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);
 
    // IForce range follows IMeas range
    reg.write(PE_CH_ANALOG_CTL,
              PE_CH_ANALOG_CTL_IM_WE |
                (getIMeasRangeSel(DEFAULT_IRANGE) << PE_CH_ANALOG_CTL_IM_OFFSET) |
              PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                (getIForceRangeSel(DEFAULT_IRANGE) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET));

    // Config/Connect Section
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE | 0);
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_CON_PMU_FS_WE | 0); 
    reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE | (0 << DUT_CONNECT_PMU_CON_OFFSET));

    // Clamp/Force Section

    // force 0A and max vclamp
    double const iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, DEFAULT_IRANGE));
    reg.write(PMU_CFG, PMU_CFG_FVFI_WE | PMU_CFG_FVFI); // PMU_CFG_FVFI (1 for current)

    unsigned int vClampMaxHwVal(convertDouble2Int(DEFAULT_MAX_VCLAMP, PMU_VC_REF_VCL_LSB, PMU_VC_REF_VCL));
    unsigned int vClampMinHwVal(convertDouble2Int(DEFAULT_MIN_VCLAMP, PMU_VC_REF_VCL_LSB, PMU_VC_REF_VCL));
    reg.write(PMU_VC_REF, 
      PMU_VC_REF_VCH_WE | (vClampMaxHwVal << PMU_VC_REF_VCH_OFFSET) |
      PMU_VC_REF_VCL_WE | (vClampMinHwVal << PMU_VC_REF_VCL_OFFSET));

    // convert iForce to a hex value
    unsigned int iForceHwVal(convertDouble2Int(DEFAULT_CURRENT, iRangeLsb, PMU_FI_REF_VAL));
    reg.write(PMU_FI_REF, iForceHwVal);

    // force 0V and max iclamp
    reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)

    // convert iClamp to a hex value
    // Since we only support iclamp in the max current range, we use LSB of the max current range (25mA)
    // The dac will always be programmed with the high current range but the iclamp will be 
    // disable on the other lower ranges.
    unsigned int iClampHwVal(convertFromIC(DEFAULT_ICLAMP, ICLAMP_LSB, PMU_IC_REF_VAL));
    reg.write(PMU_IC_REF, iClampHwVal);

    // convert vForce to a hex value
    unsigned int vForceHwVal(convertDouble2Int(DEFAULT_VOLTAGE, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
    reg.write(PMU_FV_REF, vForceHwVal); 

    // Measure Section

    // default to force voltage and measure current
    reg.write(PMU_CFG, PMU_CFG_MVMI_WE | PMU_CFG_MVMI);

#ifdef IC_DEBUG
    {
      unsigned int const peChPmuCtl(reg.read(PE_CH_PMU_CTL));
      double const iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) * ICLAMP_LSB);
      bool const iSinkEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SINK) == PE_CH_PMU_CTL_SEL_ICL_SINK));
      bool const iSrcEnable(!((peChPmuCtl & PE_CH_PMU_CTL_SEL_ICL_SRC) == PE_CH_PMU_CTL_SEL_ICL_SRC));
      std::cout << "setInit: iClamp=" << iClamp
        << ", iSinkEnable=" << iSinkEnable
        << ", iSrcEnable=" << iSrcEnable
        << std::endl;
    }
#endif

    // set measure samples
    reg.write(ADC_CSR, (ADC_CSR_SMPL_WE | ((DEFAULT_MEASURE_SAMPLES - 1) << ADC_CSR_SMPL_OFFSET)));
    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));
  }

#ifdef HW_DEBUG_2
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setInit(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HSI2xPPMU_PR_INITIALIZE::setInit(): End", pins);
#endif
}

bool HSI2xPPMU_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for HSI2xPPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

void HSI2xPPMU_PR_RAILSV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for HSI2xPPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return;
  }
}


