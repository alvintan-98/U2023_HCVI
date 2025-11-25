///////////////////////////////////////////////////////
// PPMU driver for MP1 on Pheonix
///////////////////////////////////////////////////////

#ifndef FLT_MAX
#  define FLT_MAX 	1.7e+38 	    /* max value */
#endif

#ifndef MAXDOUBLE
#  define MAXDOUBLE FLT_MAX
#endif

//#define HW_DEBUG

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "mp1_ppmu.h"
#include "config/phx_mp1/MP1Globals.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/RsrcItemIter.h"
#include <math.h>
#include "target_name.h"

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG0::CPIN;
using namespace LTXC::PHX_MP1::SEG1::CPIN;
using namespace LTXC::PHX_MP1::SEG1::PAT;
using LTXC::Cosmos::MicroSecDelay;

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();

  typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;

  char const IU_NAME[] = "mp1_ppmu";
  double const An_V_Ref = 1.0; //reference voltage used for voltage clamps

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
      else if (rng <= IRANGE_40p96mA)
        actualRange = IRANGE_40p96mA;
      else {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "This current range is not supported on the MP1PPMU.",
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
    else if (rng <= IRANGE_40p96mA)
      actualRange = IRANGE_40p96mA;
    else {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "This current range is not supported on the MP1PPMU.",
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
    } else if (rng <= IRANGE_40p96mA) {
      if (frc < IMIN_40p96mA) {
        if (force >= 0.0)
          actualForce = IMIN_40p96mA;
        else
          actualForce = -IMIN_40p96mA;
      }
    } else {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "This current range is not supported on the MP1PPMU.",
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
    if (iRange >= IRANGE_40p96mA) { // iRange of 40 mA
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

  double getILsbWeight(double lsbVal, double iRange)
  {
    double lsb = lsbVal;
    if (iRange <= IRANGE_4p096uA)
      lsb *= 1.0;
    else if (iRange <= IRANGE_40p96uA)
      lsb *= 10.0;
    else if (iRange <= IRANGE_409p6uA)
      lsb *= 100.0;
    else if (iRange <= IRANGE_4p096mA)
      lsb *= 1000.0;
    else if (iRange <= IRANGE_40p96mA)
      lsb *= 10000.0;

    return lsb;
  }

  unsigned int getIForceRangeSel(double iRange)
  {
    unsigned int iRangeSel(0);
    if (iRange <= IRANGE_4p096uA)
      iRangeSel = 0;
    else if (iRange <= IRANGE_40p96uA)
      iRangeSel = 1;
    else if (iRange <= IRANGE_409p6uA)
      iRangeSel = 2;
    else if (iRange <= IRANGE_4p096mA)
      iRangeSel = 3;
    else if (iRange <= IRANGE_40p96mA)
      iRangeSel = 4;
    return iRangeSel;
  }

#ifdef HW_DEBUG
  double getIForceRange(unsigned int iRangeSel)
  {
    double iRange(IRANGE_4p096uA);
    if (iRangeSel == 0)
      iRange = IRANGE_4p096uA;
    else if (iRangeSel == 1)
      iRange = IRANGE_40p96uA;
    else if (iRangeSel == 2)
      iRange = IRANGE_409p6uA;
    else if (iRangeSel == 3)
      iRange = IRANGE_4p096mA;
    else if (iRangeSel == 4)
      iRange = IRANGE_40p96mA;
    return iRange;
  }
#endif

  unsigned int getIMeasRangeSel(double iRange)
  {
    unsigned int iRangeSel(0);
    if (iRange <= IRANGE_4p096uA)
      iRangeSel = 1;
    else if (iRange <= IRANGE_40p96uA)
      iRangeSel = 2;
    else if (iRange <= IRANGE_409p6uA)
      iRangeSel = 4;
    else if (iRange <= IRANGE_4p096mA)
      iRangeSel = 8;
    else if (iRange <= IRANGE_40p96mA)
      iRangeSel = 16; 
    return iRangeSel;
  }

  double getIClampFromIRange(double iRange)
  {
    double iClamp(0.0);
    if (iRange <= IRANGE_4p096uA)
      iClamp = ICLAMP_4uA;
    else if (iRange <= IRANGE_40p96uA)
      iClamp = ICLAMP_40uA;
    else if (iRange <= IRANGE_409p6uA)
      iClamp = ICLAMP_400uA;
    else if (iRange <= IRANGE_4p096mA)
      iClamp = ICLAMP_4mA;
    else if (iRange <= IRANGE_40p96mA)
      iClamp = ICLAMP_40mA; 
    return iClamp;
  }

#ifdef HW_DEBUG
  double getIMeasRange(unsigned int iRangeSel)
  {
    double iRange(IRANGE_4p096uA);
    if (iRangeSel == 1)
      iRange = IRANGE_4p096uA;
    else if (iRangeSel == 2)
      iRange = IRANGE_40p96uA;
    else if (iRangeSel == 4)
      iRange = IRANGE_409p6uA;
    else if (iRangeSel == 8)
      iRange = IRANGE_4p096mA;
    else if (iRangeSel == 16)
      iRange = IRANGE_40p96mA;
    return iRange;
  }
#endif

  unsigned int convertFromVF(double val, double lsb, unsigned int usedBits)
  {
    unsigned int hwVal(0);
    if (val >= 0) {
      hwVal = (static_cast<unsigned int>(static_cast<int>(val/lsb + 0.5))) & usedBits;
    } else {
      hwVal = (static_cast<unsigned int>(static_cast<int>(fabs(val)/lsb + 0.5))) & usedBits;
      hwVal = ~hwVal + 1;
    }
    return hwVal;
  }

  unsigned int convertFromVC(double val)
  {
    //DAC_LSB = 15.65e-3;
    unsigned int hwVal(0);
    const double DAC_LSB(15.65e-3);
   
    hwVal = static_cast<unsigned int>(static_cast<int>(fabs(val)/DAC_LSB + 0.5));
    
    if (val < 0){
       hwVal = (unsigned int) (~hwVal + 1);
    }
    return hwVal & 0x1FF;
  }

  int convertFromIF(double val, double lsb, int usedBits)
  {
    int hwVal((int)(val * 65536 / (lsb * usedBits)) & usedBits);
    //std::cout << "convertFromIF: val = " << val << std::hex << ", hwVal = 0x" << hwVal << std::dec << std::endl;
    return hwVal;
  }

#if 0
  unsigned int convertFromVF(double val, double lsb, unsigned int usedBits, double vMin)
  {
    unsigned int hwVal(0);
    if (val >= 0) {
      hwVal = ((unsigned int) ((val+vMin)/lsb + 0.5)) & usedBits;
    } else {
      hwVal = ((unsigned int) ((fabs(val)+vMin)/lsb + 0.5)) & usedBits;
      hwVal = ~hwVal + 1;
    }
    return hwVal;
  }
#endif

#ifdef HW_DEBUG
  double convertToIF(int hwVal, double lsb, int usedBits)
  {
    double lvl(0.0);
    if (hwVal > 0x8000) {
      lvl = -(0x10000 - hwVal) * (lsb * usedBits) / 65536; 
    } else {
      hwVal &= usedBits;
      lvl = hwVal * (lsb * usedBits) / 65536;
    }

    return lvl;
  }
#endif

  double convertToIM(int hwVal, double lsb, unsigned int usedBits)
  {
    hwVal &= usedBits;
    hwVal -= MIN_CURRENT_HEX;
    double lvl = hwVal * lsb;

    return lvl;
  }

#ifdef HW_DEBUG
  double convertToVF(int hwVal, double lsb, unsigned int usedBits, unsigned int signedBit)
  {
    bool neg(false);
    if (hwVal & signedBit) {
      hwVal = ~hwVal + 1;
      neg = true;
    }
    double fVal((hwVal & usedBits) * lsb);
    if (neg)
      fVal = -fVal;
    return fVal;
  }
#endif

#if 0
  double convertToVM(int hwVal, double lsb)
  {
    return ((hwVal & 0xFFFF) * FULL_SCALE_VOLT / 65535 + MIN_VOLT);
  }
#endif

  double convertToVM(int hwVal)
  {
    return ((hwVal & 0xFFFF) * FULL_SCALE_VOLT / 65535 + MIN_VOLT);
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
      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
      reg.read(PMU_ADC_CSR);
      if (!hwc.isSimMode())
        MicroSecDelay::wait(10e3); // 10 msec
    } else {
      if (!(reg.read(PMU_ADC) & PMU_ADC_TRIGGERED)) {
        if (!hwc.isSimMode())
          timeoutStatus = true;
        reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
        reg.read(PMU_ADC_CSR);
        if (!hwc.isSimMode())
          MicroSecDelay::wait(10e3); // 10 msec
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
          adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), (int)(timeout * 1000000));
      reg.waitForTag(adcTag);
      if (adcBusy->isSet()) {
        if (!hwc.isSimMode())
          timeoutStatus = true;
        reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
        reg.read(PMU_ADC_CSR);
        MicroSecDelay::wait(10e3); // 10 msec
      } else {
        if (!(reg.read(PMU_ADC) & PMU_ADC_TRIGGERED)) {
          if (!hwc.isSimMode())
            timeoutStatus = true;
          reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
          reg.read(PMU_ADC_CSR);
          MicroSecDelay::wait(10e3); // 10 msec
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

  // function name must be get_<unique_driver_directory_name>_driver_instance
  extern "C" UTL_DRIVER *get_mp1_ppmu_driver_instance()
  {
    if (!driverInstance) {
      // driver name is the unique driver directory name
      driverInstance = new MP1PPMU_DRIVER();
    }
    return driverInstance;
  }

  //**********************************
  // Property Class Declarations
  //**********************************

  //////////////////////////////
  // Config/Connect Section
  //////////////////////////////

  class MP1PPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };

  class MP1PPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MAX_IRANGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class MP1PPMU_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
  {
  public:
    MP1PPMU_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId , usageFlags , maxChannels, VI_CONFIG_CONTINUOUS) 
    {
      AddConstraint(VI_CONFIG_PULSED); // no-opp: not supported but not fault
      AddConstraint(VI_CONFIG_CONTINUOUS);
    }
  };

  class MP1PPMU_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MP1PPMU_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class MP1PPMU_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
  {
  public:
    MP1PPMU_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxChannels, VI_DISCONNECTED) 
    {
      AddConstraint(VI_TO_DUT);
      AddConstraint(VI_DISCONNECTED);
    }

  };

  class MP1PPMU_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    MP1PPMU_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL) 
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE); // no-op - not supported but no fault
      AddConstraint(VI_MODE_VM);
    }
  };

  class MP1PPMU_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    MP1PPMU_PR_LS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL) 
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE); // no-op: not supported but no fault
    }
  };

  class MP1PPMU_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
  {
  public:
    MP1PPMU_PR_SWITCH_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId, usageFlags, maxChannels, VI_SWITCH_HOT) 
    {
      AddConstraint(VI_SWITCH_AUTO); // no-op: not supported but no fault
      AddConstraint(VI_SWITCH_HOT);
    }
    // no-op
    void Write (const utl_IPinML& pins, const VISwitchModeM1D& value) {}
  };

  class MP1PPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>{
  public:
    MP1PPMU_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , maxChannels, VI_GATE_ON) 
    {
      AddConstraint(VI_GATE_ON);      // no-op: not support but no fault
      AddConstraint(VI_GATE_OFF_LOZ); // no-op: not support but no fault
    } 
    // no-op
    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) {}
  };

  class MP1PPMU_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MP1PPMU_PR_CONNECT_SETUP(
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

  class MP1PPMU_PR_CONNECT_SETUP_DIAG : public MP1PPMU_PR_CONNECT_SETUP
  {
  public:
    MP1PPMU_PR_CONNECT_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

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

  class MP1PPMU_PR_VCLAMP_SINGLE: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    MP1PPMU_PR_VCLAMP_SINGLE ( int propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_BOOL_PM1D (propertyId, usageFlags, maxChannels, true ) {}
  };

  class MP1PPMU_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, -DEFAULT_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_ICLAMP;
      max = -DEFAULT_CURRENT;
    }
    virtual void Get(const utl_IPinML& pins, FloatM1D& value);
  };

  class MP1PPMU_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = DEFAULT_CURRENT;
      max = MAX_ICLAMP;
    }
    virtual void Get(const utl_IPinML& pins, FloatM1D& value);
  };

  class MP1PPMU_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MIN_VCLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VCLAMP;
      max = 0.0;
    }
  };

  class MP1PPMU_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MAX_VCLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = 0.0;
      max = MAX_VCLAMP;
    }
  };

  class MP1PPMU_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_VFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VFORCE_RANGE; // limit the minimum voltage force to the minimum range
      max = MAX_VFORCE_RANGE; // limit the maximum voltage force to the maximum range
    }
  };

  class MP1PPMU_PR_IFORCE_ORG_USER : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_IFORCE_ORG_USER(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_CURRENT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class MP1PPMU_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_IFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_CURRENT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class MP1PPMU_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_VFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VFORCE_RANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VCLAMP; // use the larger limit on minimum vrange to avoid validation error
      max = MAX_VCLAMP; // use the larger limit on maximum vrange to avoid validation error
    }
  };

  class MP1PPMU_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_IFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxChannels,  DEFAULT_IRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class MP1PPMU_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
  {
  public:
    MP1PPMU_PR_FORCE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId, usageFlags, maxChannels, VI_FORCE_V) 
    {
      AddConstraint(VI_FORCE_V);
      AddConstraint(VI_FORCE_I);
    }
  };

  class MP1PPMU_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force voltage setup
  {
  public:    
    MP1PPMU_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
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

    virtual void setForceVWithRange(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);
    virtual void setForceVWithIClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);
    virtual void setVoltage(
      Core::Register& reg,
      double vForce);
    virtual void setVoltage(
      Core::Register& reg,
      double vForce,
      double iMeasRange);

    // Criteria IDs
    enum CRITERIA_ID
    {
      CRITERIA_ID_FORCE_TYPE,   // V or I
      CRITERIA_ID_FORCE_VALUE,
      CRITERIA_ID_FORCE_VRANGE,
      CRITERIA_ID_CONNECT_MODE, // Local, remote, VM, etc.
      CRITERIA_ID_MEASURE_IRANGE,
    };
    UTL_SERIALIZE_CRITERIA criteria;

  };//class MP1PPMU_PR_FORCEV_SETUP;

  class MP1PPMU_PR_FORCEV_SETUP_DIAG : public MP1PPMU_PR_FORCEV_SETUP
  {
  public:
    MP1PPMU_PR_FORCEV_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

  private:
    virtual void setVoltage(
      Core::Register& reg,
      double vForce);
    virtual void setVoltage(
      Core::Register& reg,
      double vForce,
      double iMeasRange);
  };

  class MP1PPMU_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force current setup
  {
  public:
    MP1PPMU_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, bool userForceRangeFlag = true);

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
      double vClamp,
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
  };//class MP1PPMU_PR_FORCEI_SETUP;

  class MP1PPMU_PR_FORCEI_SETUP_DIAG : public MP1PPMU_PR_FORCEI_SETUP
  {
  public:
    MP1PPMU_PR_FORCEI_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

  private:
    virtual bool setCurrent(
      Core::HWContext & hwc,
      double iForce,
      double iRange,
      double vClamp,
      VI_MEASURE_TYPE measType);
  };

  //////////////////////////////
  // Measure Section
  //////////////////////////////

  class MP1PPMU_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
  {
  public:   
    MP1PPMU_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags); 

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

  class MP1PPMU_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:   
    MP1PPMU_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write (const utl_IPinML& pins, const int& value);
  };

  class MP1PPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_INVALID_MEASURE_VALUE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = -DBL_MAX;
      max = DBL_MAX;
    }
  };

  class MP1PPMU_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
  {
  public:
    MP1PPMU_PR_MEASURE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId, usageFlags, maxChannels, VI_MEASURE_I) 
    {
      AddConstraint(VI_MEASURE_I);
      AddConstraint(VI_MEASURE_V);
    }   
  };

  class MP1PPMU_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, MAX_VMEAS_RANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VMEAS_RANGE;
      max = MAX_VMEAS_RANGE;
    }
  };

  class MP1PPMU_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_IRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class MP1PPMU_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
  {
  public:
    MP1PPMU_PR_MEASURE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId, usageFlags, maxChannels, VI_MEASURE_AVERAGE)
    {
      AddConstraint(VI_MEASURE_AVERAGE);
      //AddConstraint(VI_MEASURE_SAMPLES);
    }   
  };

  class MP1PPMU_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
  {
  public:
    MP1PPMU_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId, usageFlags, maxChannels, VI_FILTER_BYPASS)  
    {
      AddConstraint(VI_FILTER_BYPASS);
      AddConstraint(VI_FILTER_LOW_PASS); // not supported but no fault
    }   
  };

  class MP1PPMU_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , maxChannels, DEFAULT_FILTER_FREQUENCY)  {}
  };

  class MP1PPMU_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
  {
  public:
    MP1PPMU_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId, usageFlags, MEASURE_PARALLEL)
    {
      AddConstraint(MEASURE_PARALLEL);
      AddConstraint(MEASURE_SERIAL);
    }   
  };

  class MP1PPMU_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, MEASURE_DELAY) {}
    // TBD: need to figure out the min/max delay for MP1PPMU
    void GetConstraints(double& min, double& max) const
    { 
      min = MEASURE_DELAY;
      max = MEASURE_DELAY;
    }
  };

  class MP1PPMU_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    MP1PPMU_PR_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MEASURE_SAMPLES) {}
    void GetConstraints(unsigned int & min, unsigned int& max) const 
    {
      min = MIN_MEASURE_SAMPLES;
      max = MAX_MEASURE_SAMPLES;
    }
  };

  class MP1PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    MP1PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT) {}
    void GetConstraints(unsigned int & min, unsigned int& max) const
    {
      min = MIN_MEASURE_SAMPLES_AVERAGE_COUNT;
      max = MAX_MEASURE_SAMPLES_AVERAGE_COUNT;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_MEASURE_SAMPLES_AVERAGE_COUNT;
      max = MAX_MEASURE_SAMPLES_AVERAGE_COUNT;
    }
  };

  class MP1PPMU_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0)  {} 

    void Read (const utl_IPinML& pins, FloatM1D& results);
  };

  class MP1PPMU_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    MP1PPMU_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, 0)  {} 

    void Read(const utl_IPinML& pins, UnsignedM1D& results);
  };

  typedef std::vector<double> MeasuredSamples; // per-pin measured smaples
  // map <pin index, MeasuredSamples>
  typedef std::map<int, MeasuredSamples> MeassuredSampleMap;
  MeassuredSampleMap measuredSampleMap;

  class MP1PPMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MP1PPMU_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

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

  class MP1PPMU_PR_MEASURE_SETUP_DIAG : public MP1PPMU_PR_MEASURE_SETUP
  {
  public:
    MP1PPMU_PR_MEASURE_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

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

  class MP1PPMU_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
  {
  public:   
    MP1PPMU_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    // no-op: not supported but no fault
    void Write(const utl_IPinML& pins, const int& value) {}
  };

  //////////////////////////////
  // Misc Section 
  //////////////////////////////

  class MP1PPMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    MP1PPMU_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, DEFAULT_TIMEOUT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_TIMEOUT;
      max = MAX_TIMEOUT;
    }
  };

  class MP1PPMU_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
  {
  public:   
    MP1PPMU_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value); 
  };

  class MP1PPMU_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:   
    MP1PPMU_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value); 
  };

  class MP1PPMU_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
  {
  public:
    MP1PPMU_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
 
    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  };

  class MP1PPMU_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MP1PPMU_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_DUTY_CYCLE_CREDIT) {}
 
    void Read(const utl_IPinML& pins, FloatM1D& value); 
  };

  class MP1PPMU_PR_VRAIL_MAX : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    MP1PPMU_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };
   
  class MP1PPMU_PR_VRAIL_MIN : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    MP1PPMU_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MIN_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };

  class MP1PPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:   
    MP1PPMU_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const; 
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class MP1PPMU_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
  {
  public:
    MP1PPMU_PR_ACCURACY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) 
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (propertyId, usageFlags, maxChannels, VI_ACCURACY_HIGH) 
    {
      AddConstraint(VI_ACCURACY_HIGH);
      //AddConstraint(VI_ACCURACY_LOW); // not support but no fault
    }
    void Write (const utl_IPinML& pins, const VIAccuracyM1D& value) {}
  };

  class MP1PPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:   
    MP1PPMU_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) 
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    void Write (const utl_IPinML& pins, const int& value); 

  private:
    void setInit(const utl_IPinML& pins);
  };

  class MP1PPMU_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
      MP1PPMU_PR_TRIGGER_CONNECT():
          UTL_PROPERTY_STRUCT_PINML(VI_PR_TRIGGER_CONNECT, UTL_PROPERTY_CACHE_ONLY) {}
  
      bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
      {
          const UTL_VI_TRIGGER_CONNECT_STRUCT &st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
          
          switch (st.Task) 
          {
              case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
              case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
                  return true;
  
              default:
                  UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                      "Triggers are not supported by MP1 PPMU.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
                  return false;
          }
      }
  };
    //**********************************
  // Caching Variable Declarations
  //**********************************

  // Config/Connect
  static MP1PPMU_PR_CONFIG_V*              PrConfigV                   = NULL;
  static MP1PPMU_PR_CONFIG_I*              PrConfigI                   = NULL;
  static MP1PPMU_PR_CONFIG_MODE*           PrConfigMode                = NULL;
  static MP1PPMU_PR_CONNECT_PATH*          PrConnectPath               = NULL;
  static MP1PPMU_PR_HS_CONNECT_MODE*       PrHsConnectMode             = NULL;
  static MP1PPMU_PR_LS_CONNECT_MODE*       PrLsConnectMode             = NULL;
  static MP1PPMU_PR_SWITCH_MODE*           PrSwitchMode                = NULL;
  static MP1PPMU_PR_GATE_STATE*            PrGateState                 = NULL;

  // Clamp/Force
  static MP1PPMU_PR_ICLAMP_MIN*            PrIClampMin                 = NULL;
  static MP1PPMU_PR_ICLAMP_MAX*            PrIClampMax                 = NULL;
  static MP1PPMU_PR_VCLAMP_MIN*            PrVClampMin                 = NULL;
  static MP1PPMU_PR_VCLAMP_MAX*            PrVClampMax                 = NULL;
  static MP1PPMU_PR_VFORCE*                PrVForce                    = NULL;
  static MP1PPMU_PR_VFORCE_RANGE*          PrVForceRange               = NULL;
  static MP1PPMU_PR_IFORCE_ORG_USER*       PrIForceOrgUser             = NULL;
  static MP1PPMU_PR_IFORCE*                PrIForce                    = NULL;
  static MP1PPMU_PR_IFORCE_RANGE*          PrIForceRange               = NULL;
  static MP1PPMU_PR_FORCE_TYPE*            PrForceType                 = NULL;

  // Measure
  static MP1PPMU_PR_INVALID_MEASURE_VALUE* PrMeasureInvalid            = NULL; 
  static MP1PPMU_PR_MEASURE_TYPE*          PrMeasureType               = NULL;  
  static MP1PPMU_PR_MEASURE_VRANGE*        PrMeasureVRange             = NULL; 
  static MP1PPMU_PR_MEASURE_IRANGE*        PrMeasureIRange             = NULL;
  static MP1PPMU_PR_MEASURE_MODE*          PrMeasureMode               = NULL; 
  static MP1PPMU_PR_MEASURE_SAMPLES*       PrMeasureSamples            = NULL;
  static MP1PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT* PrMeasureSamplesAverageCount = NULL;
  static MP1PPMU_PR_MEASURE_DELAY*         PrMeasureDelay              = NULL;  
  static MP1PPMU_PR_MEASURE_METHOD*        PrMeasureMethod             = NULL;
  static MP1PPMU_PR_MEASURE_FILTER_TYPE*   PrMeasureFilterType         = NULL;
  static MP1PPMU_PR_MEASURE_FILTER_FREQUENCY* PrMeasureFilterFrequency = NULL;
  static MP1PPMU_PR_MEASURE_SETUP*         PrMeasureSetup              = NULL;

  // Misc
  static MP1PPMU_PR_TIMEOUT*               PrTimeout                   = NULL;
  static MP1PPMU_PR_VRAIL_MAX*             PrRailMax                   = NULL;  
  static MP1PPMU_PR_VRAIL_MIN*             PrRailMin                   = NULL; 
  static MP1PPMU_PR_ACCURACY*              PrAccuracy                  = NULL;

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
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
    reg.waitForTag(adcTag);
    //std::cout << "LVL_STATUS = " << reg.read(LVL_STATUS) << std::endl;

    unsigned pmuCfg(reg.read(PMU_CFG));
    unsigned chPmuCtl(reg.read(PE_CH_PMU_CTL));

    // Connect
    if (dbgFields & DBG_CONNECT) {
      std::cout << "  Connect: ";
      if (chPmuCtl & PE_CH_PMU_CTL_CON_FS_S) {
        std::cout << "PMU Isolation = Connect";
        if (chPmuCtl & PE_CH_PMU_CTL_CON_PMU_FS)
          std::cout << ", LOCAL = Connect";
        else
          std::cout << ", VM = Connect";
      } else {
        std::cout << "PMU Isolation = Disconnect";
      }
      std::cout << std::endl;
    }
    // Clamp
    if (dbgFields & DBG_CLAMP) {
      std::cout << "  Clamp: ";
      if (pmuCfg & PMU_CFG_FVFI) { // force current, vclamp
	double vClampM((reg.read(PMU_VC_REF) & PMU_VC_REF_VAL) * PMU_VC_REF_VAL_LSB);
	unsigned int fvMuxSelect((PE_CH_PMU_CTL_SEL_PMU_FV & reg.read(PE_CH_PMU_CTL)) >> PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET);
	double vClamp = 0.0;
	if(fvMuxSelect == 0x5) //clamp-N
	   vClamp = An_V_Ref - vClampM;
	else
	   vClamp = vClampM - An_V_Ref;
	std::cout << vClamp << " V";
      } else { // force voltage, iclamp
        double iClamp((reg.read(PMU_IC_REF) & PMU_IC_REF_VAL) *
          getILsbWeight(PMU_IC_REF_VAL_LSB, getIClampFromIRange(PrMeasureIRange->GetCache(pin.GetInstance()))));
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
        double iRange(getIForceRange(reg.read(PE_CH_ANALOG_CTL)));
        double iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
        //double iForce(convertToFloatVal(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL, SIGNED_BIT_16));
        double iForce(convertToIF(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL));
        std::cout << iForce << " A";
      } else { // force voltage
        double vForce(convertToVF(reg.read(PMU_FV_REF), PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL, SIGNED_BIT_16));
        std::cout << vForce << " V";
      }
      std::cout << std::endl;
    }

    // Measure 
    if (dbgFields & DBG_MEASURE) {
      std::cout << "  Measure: ";
      if (pmuCfg & PMU_CFG_MVMI) {
        unsigned int iRangeSel((reg.read(PE_CH_LVL_SEL_PMU_CTL) & PE_CH_LVL_SEL_PMU_CTL_IM) >> PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET);
        std::cout << "IRange=" << getIMeasRange(iRangeSel);
      } else {
        std::cout << "VRange=" << DEFAULT_VMEAS_RANGE;
      }
      std::cout << ", ";
      unsigned int measSamples(((reg.read(PMU_ADC_CSR) & PMU_ADC_CSR_SMPL) >> PMU_ADC_CSR_SMPL_OFFSET) + DEFAULT_MEASURE_SAMPLES);
      std::cout << "MeasSamples=" << measSamples;
      std::cout << ", ";
      unsigned int cenMonCtl(reg.read(PE_CEN_MON_CTL));
      if (cenMonCtl & PE_CEN_MON_CTL_AUX_MON_ON)
        std::cout << "AuxMonOn=PowerUp";
      else
        std::cout << "AuxMonOn=PowerDown";
      std::cout << ", ";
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

#ifdef HW_DEBUG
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
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
    reg.waitForTag(adcTag);
    //std::cout << "LVL_STATUS = " << reg.read(LVL_STATUS) << std::endl;

    std::cout
      << std::hex 
      << ", PE_CH_F2_LVL = 0x" << (reg.read(PE_CH_F2_LVL) & 0xFFFF) 
      << ", PMU_FI_REF = 0x" << reg.read(PMU_FI_REF)
      << ", PMU_VC_REF = 0x" << reg.read(PMU_VC_REF)
      << ", PMU_VC_COR = 0x" << reg.read(PMU_VC_COR)
      << "\n"
      << ", PE_CH_PMU_CTL = 0x" << reg.read(PE_CH_PMU_CTL)
      << ", PE_CH_ANALOG_CTL = 0x" << reg.read(PE_CH_ANALOG_CTL)
      << ", PE_CH_DIAG = 0x" << reg.read(PE_CH_DIAG)
      << ", PE_CH_F2_LVL = 0x" << reg.read(PE_CH_F2_LVL)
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
      << ", PE_CEN_PWR_DN2 = 0x" << reg.read(PE_CEN_PWR_DN2)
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

#ifdef HW_DEBUG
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

UTL_DRIVER *get_mp1_ppmu_driver_instance();
int MP1PPMU_DRIVER::hwType = 0;

// MP1PPMU_DRIVER class
MP1PPMU_DRIVER::MP1PPMU_DRIVER() :
  UTL_DRIVER("mp1_ppmu", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  // Register same HWtype as in idrivers/digital/global_phx_digital and idrivers/digital/type_mp_digital
  if(const char* env_p = std::getenv("UPDATE_TEST"))
  {
      std::cout << "MP1 UPDATED" << std::endl;
  }
  hwType= RegisterHardwareType(UTL_PHX_HWTYPE_MP1, UTL_PHX_DIGITAL_TYPE_MP1);
  propMgr = GetPropertyManager();
}

////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class MP1PPMU_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

  MP1PPMU_GDT_Instrument(int hw_type) : UTL_VI_GDT_Instrument(hw_type) { }

  ~MP1PPMU_GDT_Instrument() { }

  virtual void InitializeSpecific(void);
};

void MP1PPMU_GDT_Instrument::InitializeSpecific( void )
{
  const	char *xmlFile = "MP1PPMU.xml" ;

  //    printf( "\n *****     Initialize Specific MP1PPMU_GDT_Instrument\n" );

  //
  //    register the GDT panel for the hardware type
  //
  RegisterPanel(
    IU_NAME,
    VI_GDT_PANEL_MAIN,
    new UTL_GDT_PANEL("GDT_MP1PPMU_Link", xmlFile, "MP1PPMU", GetHardwareType())); 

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

void MP1PPMU_DRIVER::Initialize(UTL_DRIVER_MODE mode )
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  const std::string &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int maxChannels(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_MP1);

  // resources already registered in idrivers/digital/global_phx_digital and idrivers/digital/type_mp_digital
  // Register properties here.

  //--------Config/Connect

  // individual properties
  RegisterProperty (PrConfigV = new MP1PPMU_PR_CONFIG_V(
    VI_PR_CONFIG_V, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels)); 
  RegisterProperty (PrConfigI = new MP1PPMU_PR_CONFIG_I(
    VI_PR_CONFIG_I, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty (PrConfigMode = new MP1PPMU_PR_CONFIG_MODE(
    VI_PR_CONFIG_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  // individual properties
  RegisterProperty(PrConnectPath = new MP1PPMU_PR_CONNECT_PATH(
    VI_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrHsConnectMode = new MP1PPMU_PR_HS_CONNECT_MODE(
    VI_PR_HS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrLsConnectMode = new MP1PPMU_PR_LS_CONNECT_MODE(
    VI_PR_LS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrSwitchMode = new MP1PPMU_PR_SWITCH_MODE(
    VI_PR_SWITCH_MODE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxChannels));
  RegisterProperty(PrGateState = new MP1PPMU_PR_GATE_STATE(
    VI_PR_GATE_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxChannels));

  //--------Clamp/Force

  // individual properties for Clamp
  RegisterProperty(PrIClampMin = new MP1PPMU_PR_ICLAMP_MIN(
    VI_PR_ICLAMP_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrIClampMax = new MP1PPMU_PR_ICLAMP_MAX(
    VI_PR_ICLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(new MP1PPMU_PR_VCLAMP_SINGLE(
    VI_PR_VCLAMP_SINGLE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrVClampMin = new MP1PPMU_PR_VCLAMP_MIN(
    VI_PR_VCLAMP_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrVClampMax = new MP1PPMU_PR_VCLAMP_MAX(
    VI_PR_VCLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  // individual properties for Force
  RegisterProperty(PrVForce = new MP1PPMU_PR_VFORCE(
    VI_PR_VFORCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  PrIForceOrgUser = new MP1PPMU_PR_IFORCE_ORG_USER(
    VI_PR_IFORCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels);
  RegisterProperty(PrIForce = new MP1PPMU_PR_IFORCE(
    VI_PR_IFORCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels)); 
  RegisterProperty(PrVForceRange = new MP1PPMU_PR_VFORCE_RANGE(
    VI_PR_VFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrIForceRange = new MP1PPMU_PR_IFORCE_RANGE(
    VI_PR_IFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrForceType = new MP1PPMU_PR_FORCE_TYPE(
    VI_PR_FORCE_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  //--------Measure

  // individual properties
  RegisterProperty(PrMeasureInvalid = new MP1PPMU_PR_INVALID_MEASURE_VALUE(
    VI_PR_INVALID_MEASURE_VALUE,
    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
  RegisterProperty(PrMeasureType = new MP1PPMU_PR_MEASURE_TYPE(
    VI_PR_MEASURE_TYPE,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureVRange = new MP1PPMU_PR_MEASURE_VRANGE(
    VI_PR_MEASURE_VRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureIRange = new MP1PPMU_PR_MEASURE_IRANGE(
    VI_PR_MEASURE_IRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  RegisterProperty(PrMeasureMode = new MP1PPMU_PR_MEASURE_MODE(
    VI_PR_MEASURE_MODE,	(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureSamples = new MP1PPMU_PR_MEASURE_SAMPLES(
    VI_PR_MEASURE_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureSamplesAverageCount = new MP1PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT(
    VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureDelay = new MP1PPMU_PR_MEASURE_DELAY(
    VI_PR_MEASURE_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureMethod = new MP1PPMU_PR_MEASURE_METHOD(
    VI_PR_MEASURE_METHOD, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY))); 
  RegisterProperty(PrMeasureFilterType = new MP1PPMU_PR_MEASURE_FILTER_TYPE(
    VI_PR_MEASURE_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureFilterFrequency = new MP1PPMU_PR_MEASURE_FILTER_FREQUENCY(
    VI_PR_MEASURE_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  //--------Compensation

  RegisterProperty(new MP1PPMU_PR_DEFAULT_BANDWIDTH(
    VI_PR_DEFAULT_BANDWIDTH, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));

  //--------Misc

  RegisterProperty(PrTimeout = new MP1PPMU_PR_TIMEOUT(
    VI_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));

  RegisterProperty(PrRailMax = new MP1PPMU_PR_VRAIL_MAX(
    VI_PR_VRAIL_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrRailMin = new MP1PPMU_PR_VRAIL_MIN(
    VI_PR_VRAIL_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrAccuracy = new MP1PPMU_PR_ACCURACY(
    VI_PR_ACCURACY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxChannels));

  // ------------------------------------------

  // config structure properties
  RegisterProperty (new MP1PPMU_PR_CONFIG_SETUP(
    VI_PR_CONFIG_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  // connect structure properties
  RegisterProperty(new MP1PPMU_PR_CONNECT_SETUP(
    VI_PR_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  // force/clamps structure properties
  RegisterProperty( new MP1PPMU_PR_FORCEV_SETUP(
    VI_PR_FORCEV_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty( new MP1PPMU_PR_FORCEI_SETUP(
    VI_PR_FORCEI_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  // measure structured properties 
  RegisterProperty( new MP1PPMU_PR_MEASURE_INITIALIZE(
    VI_PR_MEASURE_INITIALIZE,
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty( new MP1PPMU_PR_MEASURE_CLEAR(
    VI_PR_MEASURE_CLEAR,
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(PrMeasureSetup = new MP1PPMU_PR_MEASURE_SETUP(
    VI_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty(new MP1PPMU_PR_READ_MEASURE_AVERAGE(
    VI_PR_READ_MEASURE_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels));
  RegisterProperty(new MP1PPMU_PR_READ_MEASURE_COUNT(
    VI_PR_READ_MEASURE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels));

  // misc structure properties
  RegisterProperty (new MP1PPMU_PR_WAIT(
    VI_PR_WAIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty (new MP1PPMU_PR_WAIT_FOR_CHARGE(
    VI_PR_WAIT_FOR_CHARGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty(new MP1PPMU_PR_ALARM_STATUS(
    VI_PR_ALARM_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty(new MP1PPMU_PR_DUTY_CYCLE_CREDIT(
    VI_PR_DUTY_CYCLE_CREDIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));

  RegisterProperty(new MP1PPMU_PR_RAILSV_SETUP(
    VI_PR_RAILSV_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty (new MP1PPMU_PR_INITIALIZE(
    VI_PR_INITIALIZE,
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty(new MP1PPMU_PR_TRIGGER_CONNECT());
  
  // Levels object and pin type support 
  RegisterProperty (new VI_LEVELS_INTERPRETER 	(this, hwType));
  RegisterProperty (new VI_PIN_TYPE_INTERPRETER	(this, hwType));
  RegisterProperty (new VI_MCL_EXECUTIVE  	(this, hwType));

  // DCV properties. Register at the end since it may depend on apps properties
  if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
    RegisterProperty(new MP1PPMU_PR_CONNECT_SETUP_DIAG(VI_PR_CONNECT_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new MP1PPMU_PR_FORCEV_SETUP_DIAG(VI_PR_FORCEV_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new MP1PPMU_PR_FORCEI_SETUP_DIAG(VI_PR_FORCEI_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
    RegisterProperty(new MP1PPMU_PR_MEASURE_SETUP_DIAG(VI_PR_MEASURE_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
  }

  //	register the GDT instrument for the hardware type
  //
  RegisterGDTInstrument(new MP1PPMU_GDT_Instrument(hwType));
}

void MP1PPMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_MP1);
}

void MP1PPMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  // Get MP1 PPMU Instrument for all pins (or pin independent)

  switch (driver_event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
	break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // To match with hardware setting in mp1_digital.cpp (disconnect PMU and DCL, set DUT_SAFE)
    GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
    timeoutStatusMap.clear();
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

bool MP1PPMU_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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

void MP1PPMU_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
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

MP1PPMU_PR_CONNECT_SETUP::MP1PPMU_PR_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  criteria.AddInt (CRITERIA_ID_NEW_CONNECT_PATH, UTL_CRITERION_SCALAR, PrConnectPath);
  criteria.AddInt (CRITERIA_ID_NEW_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
}

bool MP1PPMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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


void MP1PPMU_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
{
  utl_IPinMLIter pinItr;
  UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK: {
    // no scalar or redundancy check since there are no parameter

    // program the connection on MP1PPMU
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

      // program the connection on MP1PPMU
      setConnectHs(iter.GetRegister(), path, hsMode);
    }

    for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
    {
      VI_CONNECT_PATH path      = static_cast<VI_CONNECT_PATH>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_PATH));
      VI_CONNECT_MODE hsMode    = static_cast<VI_CONNECT_MODE>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_MODE));
      if (hsMode == VI_MODE_REMOTE)
       hsMode = VI_MODE_LOCAL;

      // program the connection on MP1PPMU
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
}//end Write

void MP1PPMU_PR_CONNECT_SETUP::setConnectHs(
  const utl_IPinML& pins,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
#ifdef HW_DEBUG
  //readHwStatus(DBG_CONNECT, "MP1PPMU_PR_CONNECT_SETUP::setConnectHs(): Begin", pins);
#endif

  Core::HWContext hwc;
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    if (path == VI_TO_DUT) {
      // need the connect bit for both VM or LOCAL
      unsigned int regVal(PE_DRV_CTL_VI_CON_WE | PE_DRV_CTL_VI_CON);
      if (hsMode == VI_MODE_VM) {
        // enable the VM (or meter mode) bit
        regVal |= PE_DRV_CTL_MTR_MD_WE | PE_DRV_CTL_MTR_MD;
      } else {
        // disable the VM (or meter mode) bit
        regVal |= PE_DRV_CTL_MTR_MD_WE;
      }
      reg.write(PE_DRV_CTL, regVal);
    } else if (path == VI_DISCONNECTED) {
       // disconnect
       reg.write(PE_DRV_CTL, PE_DRV_CTL_VI_CON_WE);
    }
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CONNECT, "MP1PPMU_PR_CONNECT_SETUP::setConnectHs(): End", pins);
#endif
}

void MP1PPMU_PR_CONNECT_SETUP::setConnectHs(
  Core::Register & reg,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
  if (path == VI_TO_DUT) {
    // need the connect bit for both VM or LOCAL
    unsigned int regVal(PE_DRV_CTL_VI_CON_WE | PE_DRV_CTL_VI_CON);
    if (hsMode == VI_MODE_VM) {
      // enable the VM (or meter mode) bit
      regVal |= PE_DRV_CTL_MTR_MD_WE | PE_DRV_CTL_MTR_MD;
    } else {
      // disable the VM (or meter mode) bit
      regVal |= PE_DRV_CTL_MTR_MD_WE;
    }
    reg.write(PE_DRV_CTL, regVal);
  } else if (path == VI_DISCONNECTED) {
     // disconnect
     reg.write(PE_DRV_CTL, PE_DRV_CTL_VI_CON_WE);
  }
}

/////////////////////////////////////////
// class MP1PPMU_PR_CONNECT_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
MP1PPMU_PR_CONNECT_SETUP_DIAG::MP1PPMU_PR_CONNECT_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  MP1PPMU_PR_CONNECT_SETUP(propertyId, usageFlags)
{
}

void MP1PPMU_PR_CONNECT_SETUP_DIAG::setConnectHs(
  const utl_IPinML& pins,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
#ifdef HW_DEBUG
  //readHwStatus(DBG_CONNECT, "MP1PPMU_PR_CONNECT_SETUP_DIAG::setConnectHs(): Begin", pins);
#endif

  Core::HWContext hwc;
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr);

    if (path == VI_TO_DUT) {
      unsigned int regVal(PE_CH_PMU_CTL_CON_FS_S_WE | PE_CH_PMU_CTL_CON_FS_S);
      if (hsMode == VI_MODE_VM) {
        regVal |= PE_CH_PMU_CTL_CON_PMU_FS_WE |
                  PE_CH_PMU_CTL_SEL_PMU_FB_WE ;
        reg.write(PE_CH_PMU_CTL, regVal);
      } else {
	 reg.write(PE_DRV_CTL, PE_DRV_CTL_VI_CON_WE | PE_DRV_CTL_VI_CON);
	 regVal |= PE_CH_PMU_CTL_CON_PMU_FS_WE | PE_CH_PMU_CTL_CON_PMU_FS;
	 reg.write(PE_CH_PMU_CTL, regVal);
	 reg.write(PE_CH_PMU_CTL,
		   PE_CH_PMU_CTL_SEL_PMU_FB_WE | (0x2 << PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET));
      }

      // PMU_FB path = sense line.
      //reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE| (0x2 << PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET));
    } else if (path == VI_DISCONNECTED) {
       reg.write(PE_DRV_CTL, PE_DRV_CTL_VI_CON_WE);
      reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE|0);
      reg.write(PE_CH_PMU_CTL, 
        PE_CH_PMU_CTL_CON_PMU_FS_WE|0 |
        PE_CH_PMU_CTL_CON_FS_S_WE|0);
    }
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CONNECT, "MP1PPMU_PR_CONNECT_SETUP_DIAG::setConnectHs(): End", pins);
#endif
}

void MP1PPMU_PR_CONNECT_SETUP_DIAG::setConnectHs(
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
      reg.write(PE_DRV_CTL, PE_DRV_CTL_VI_CON_WE | PE_DRV_CTL_VI_CON);
      regVal |= PE_CH_PMU_CTL_CON_PMU_FS_WE | PE_CH_PMU_CTL_CON_PMU_FS;
      reg.write(PE_CH_PMU_CTL, regVal);
      reg.write(PE_CH_PMU_CTL,
      PE_CH_PMU_CTL_SEL_PMU_FB_WE | (0x2 << PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET));
    }

    // PMU_FB path = sense line.
    //reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE| (0x2 << PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET));
  } else if (path == VI_DISCONNECTED) {
    reg.write(PE_DRV_CTL, PE_DRV_CTL_VI_CON_WE);
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE|0);
    reg.write(PE_CH_PMU_CTL, 
    PE_CH_PMU_CTL_CON_PMU_FS_WE|0 |
    PE_CH_PMU_CTL_CON_FS_S_WE|0);
  }
}

/////////////////////////////////////////
// class MP1PPMU_PR_FORCEV_SETUP
///////////////////////////////////////// 

void MP1PPMU_PR_ICLAMP_MIN::Get(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter valueItr(value, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    *valueItr = -(getIClampFromIRange(PrMeasureIRange->GetCache((*pinItr).GetInstance())));
  }
}

void MP1PPMU_PR_ICLAMP_MAX::Get(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter valueItr(value, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    *valueItr = (getIClampFromIRange(PrMeasureIRange->GetCache((*pinItr).GetInstance())));
  }
}

// constructor, setup the cirteria for pin serialisation
MP1PPMU_PR_FORCEV_SETUP::MP1PPMU_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  // criteria for forceV with Range
  criteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_CONSTANT,  PrForceType, VI_FORCE_V);
  criteria.AddDouble (CRITERIA_ID_FORCE_VALUE, UTL_CRITERION_SCALAR, PrVForce);
  criteria.AddDouble (CRITERIA_ID_FORCE_VRANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  criteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
  criteria.AddDouble (CRITERIA_ID_MEASURE_IRANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
}

// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool MP1PPMU_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it
  // can save the values into the property cache in the  event of data entry
  // when the Write method will not be called.
  switch (st.Task)
  {
  case UTL_VI_FORCEV_TASK:
    
    //tmankuly
    //if (!propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce))
    //  return false;
      
    if (!PrVForce->Validate(pins, st.Vforce))
      return false;
      
    break;
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    
    //tmankuly
    //bool isPass(propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce));
    //isPass &= propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, st.Vrange);
    
    bool isPass(PrVForce->Validate(pins, st.Vforce));

    isPass &= PrVForceRange->Validate(pins, st.Vrange);
    
    if (!isPass) return false;
    
    // inter-dependent validation
    if (!validateVForceAgainstVRange(pins, st))
      return false;
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK:
    break;
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (MP1_PPMU/FORCEV_SETUP)",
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
void MP1PPMU_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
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
    break;
  }
  default:
    break; // should never reach here thanks to Validate

  }//switch;

  // Queue a settling delay:
  if (settlingTime != 0)
    delayMgr->QueueSystemDelay (settlingTime);
}

void MP1PPMU_PR_FORCEV_SETUP::setForceVWithRange(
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
    double vRange = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VRANGE);
    int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);

    if((connectMode == VI_MODE_VM) && (vForce != 0.0))
    {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero voltage if connect mode is in measured voltage (MP1_PPMU/FORCEV_SETUP)",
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
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceVWithRange(): End", pins);
#endif
}

void MP1PPMU_PR_FORCEV_SETUP::setForceVWithIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st,
  double & settlingTime)
{
  // Convert the user range to an actual one, because that's what's in the cache:
  // Need to ensure the result is a scalar SV when the values are the same.
  // Calculate the settling delay in the same loop.
  FloatM1D instrRange(pins.GetNumPins());
  utl_IPinMLIter pIter;
  utl_IRFloatM1DIter userRangeIter(st.Vrange, pIter);
  utl_IRWFloatM1DIter instrRangeIter(instrRange, pIter);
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
  serializer.SetDouble(CRITERIA_ID_FORCE_VALUE,	st.Vforce);
  serializer.SetDouble(CRITERIA_ID_FORCE_VRANGE, instrRange);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter) {
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    double vForce = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
    double vRange = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VRANGE);
    int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
    double iMeasRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE);

    if((connectMode == VI_MODE_VM) && (vForce != 0.0)) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero voltage if connect mode is in measured voltage (MP1_PPMU/FORCEV_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VIConnectModeS((VI_CONNECT_MODE)connectMode),
        __FILE__,
        __LINE__);
      return;
    }

    setVoltage(iter.GetRegister(), vForce, iMeasRange);
  }
#ifdef HW_DEBUG
    readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceVWithIClamps(): End", pins);
#endif
}

bool MP1PPMU_PR_FORCEV_SETUP::validateVForceAgainstVRange(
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

void MP1PPMU_PR_FORCEV_SETUP::setVoltage(
  Core::Register& reg,
  double vForce)
{
  // convert vForce to hex value
  unsigned int vForceHwVal(convertFromVF(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  //std::cout << "vForce=" << vForce << std::hex << ", vForceHwVal=" << vForceHwVal << std::dec;
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)
}

void MP1PPMU_PR_FORCEV_SETUP::setVoltage(
  Core::Register& reg,
  double vForce,
  double iMeasRange)
{
  // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
  reg.write(PMU_IC_REF, PMU_IC_REF_VAL); 

  // convert vForce to hex value
  unsigned int vForceHwVal(convertFromVF(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)

  // Connect the CAL output to ADC
  reg.write(CAL_SWITCH_CTL,
            CAL_SWITCH_CTL_CCAL_WE | (0x0 << CAL_SWITCH_CTL_CCAL_OFFSET));
}

/////////////////////////////////////////
// class MP1PPMU_PR_FORCEV_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
MP1PPMU_PR_FORCEV_SETUP_DIAG::MP1PPMU_PR_FORCEV_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  MP1PPMU_PR_FORCEV_SETUP(propertyId, usageFlags)
{
}

void MP1PPMU_PR_FORCEV_SETUP_DIAG::setVoltage(
  Core::Register& reg,
  double vForce)
{
  reg.write(PE_CH_PMU_CTL, 
            PE_CH_PMU_CTL_SEL_PMU_FV_WE | (0x3 << PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET));

  // convert vForce to hex value
  unsigned int vForceHwVal(convertFromVF(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)
}

void MP1PPMU_PR_FORCEV_SETUP_DIAG::setVoltage(
  Core::Register& reg,
  double vForce,
  double iMeasRange)
{
  // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
  reg.write(PMU_IC_REF, PMU_IC_REF_VAL); 

  // convert vForce to hex value
  unsigned int vForceHwVal(convertFromVF(vForce, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
  reg.write(PMU_FV_REF, vForceHwVal);

  reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)
  reg.write(PE_CH_PMU_CTL, 
            PE_CH_PMU_CTL_SEL_PMU_FV_WE | (0x3 << PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET));

  // Connect the CAL output to ADC
  reg.write(CAL_SWITCH_CTL,
            CAL_SWITCH_CTL_CCAL_WE | (0x0 << CAL_SWITCH_CTL_CCAL_OFFSET));
}

/////////////////////////////////////////
// class MP1PPMU_PR_FORCEI_SETUP
///////////////////////////////////////// 

// constructor, setup the cirteria for pin serialisation
MP1PPMU_PR_FORCEI_SETUP::MP1PPMU_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, bool userForceRangeFlag): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), userForceRangeFlag(userForceRangeFlag)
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

bool MP1PPMU_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties. Note that this should be done
  // through the Property Manager so that it can save the values into the property 
  // cache in the  event of data entry when the Write method will not be called.      
  switch (st.Task)
  {
  case UTL_VI_FORCEI_TASK:
    //tmankuly
    //if (!propMgr->ValidateProperty(VI_PR_IFORCE, pins, st.Iforce))
    //  return false;
      
    if (!PrIForce->Validate(pins, st.Iforce))
      return false;
    
    if (!PrIForceRange->Validate(pins, st.Irange))
      return false;

      
    break;
  case UTL_VI_FORCEI_WITH_RANGE_TASK: {
    // atomic validation
    // call all validates even if one fails

    //tmankuly    
    //bool isPass(propMgr->ValidateProperty(VI_PR_IFORCE, pins, st.Iforce));
    //isPass &= propMgr->ValidateProperty(VI_PR_IFORCE_RANGE, pins, st.Irange);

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
    
    //tmankuly
    //bool isPass(propMgr->ValidateProperty(VI_PR_IFORCE, pins, st.Iforce));
    //isPass &= propMgr->ValidateProperty(VI_PR_IFORCE_RANGE, pins, st.Irange);
    //if (st.Vclampmin != UTL_VOID)
    //  isPass &= propMgr->ValidateProperty(VI_PR_VCLAMP_MIN, pins, st.Vclampmin);
    //if (st.Vclampmax != UTL_VOID)
    //  isPass &= propMgr->ValidateProperty(VI_PR_VCLAMP_MAX, pins, st.Vclampmax);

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
    
    //tmankuly
    bool isPass(true);

    //if (st.Vclampmin != UTL_VOID)
    //  isPass &= propMgr->ValidateProperty(VI_PR_VCLAMP_MIN, pins, st.Vclampmin);
    //if (st.Vclampmax != UTL_VOID)
    //  isPass &= propMgr->ValidateProperty(VI_PR_VCLAMP_MAX, pins, st.Vclampmax);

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
      "Unsupported API (MP1PPMU/FORCEI_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task) 

  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

void MP1PPMU_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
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

bool MP1PPMU_PR_FORCEI_SETUP::validateIForceAgainstIRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  bool status(true);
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

void MP1PPMU_PR_FORCEI_SETUP::setForceIWithRange(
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
    double vClamp(0.0);
    if (iForce >= 0.0)
      vClamp = vClampMax;
    else
      vClamp = vClampMin; 

    if ((connectMode == VI_MODE_VM) && (iForceOrgUser != 0.0)) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero current if connect mode is in measured voltage (MP1_PPMU/FORCEI_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VIConnectModeS(connectMode),
        __FILE__,
        __LINE__);
      return;
    }

    // Program the current force, range, and clamps
    setCurrent(hwc, iForce, iRange, vClamp, measType);
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceIWithRange(): End", pins);
#endif
}

void MP1PPMU_PR_FORCEI_SETUP::setForceIWithClamps(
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
    double vClamp(0.0);
    if (iForce >= 0.0)
      vClamp = vClampMax;
    else
      vClamp = vClampMin;

    if ((connectMode == VI_MODE_VM) && (iForceOrgUser != 0.0)) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Cannot force non-zero current if connect mode is in measured voltage (MP1_PPMU/FORCEI_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VIConnectModeS(connectMode),
        __FILE__,
        __LINE__);
        return;
    }
    // Program the current force, range, and clamps
    setCurrent(hwc, iForce, iRange, vClamp, measType);
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setForceIWithClamps(): End", pins);
#endif
}

void MP1PPMU_PR_FORCEI_SETUP::setVClamps(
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
    double vClamp(0.0);
    if (iForce >= 0.0)
      vClamp = vClampMax;
    else
      vClamp = vClampMin;

    if (VI_FORCE_I != forceType) {
      // nothing to do, just update the cache
      // only apply if we are actually in ForceI mode
      continue;
    }

    // Program the current force, range, and type for MP1_PPMU 
    setCurrent(hwc, iForce, iRange, vClamp, measType);
  }
#ifdef HW_DEBUG
  readCaches_v2(DBG_CLAMP|DBG_FORCE, "setVClamps(): End", pins);
#endif
}

bool MP1PPMU_PR_FORCEI_SETUP::setCurrent(
  Core::HWContext & hwc,
  double iForce,
  double iRange,
  double vClamp,
  VI_MEASURE_TYPE measType)
{
  double const iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
#ifdef HW_DEBUG
  std::cout << "setCurrent: iForce = " << iForce 
    << ", PMU_FI_REF_VAL_LSB=" << PMU_FI_REF_VAL_LSB
    << ", iRange = " << iRange 
    << ", vClamp = " << vClamp
    << std::endl;
#endif

  Core::Resource rsrcRev6AndOlder(hwc.getResource());
  Core::Resource rsrcRev7AndNewer(hwc.getResource());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      if (portRevIdx == portRev6AndOlderIdx) {
        // set measure range
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the context for access.
          Core::HWContext::ResourcePusher pushit(hwc, *rItr);
          Core::Register &reg(hwc.getRegister());
          reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
        
          // IMeasure range follows IForce range when forcing current
          reg.write(PE_CH_LVL_SEL_PMU_CTL,
                    PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                      (getIMeasRangeSel(iRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
          reg.write(PE_CH_ANALOG_CTL,
                    PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                      (getIForceRangeSel(iRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                    PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
        }
      } else { // port rev7 and newer
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr);

        // IMeasure range follows IForce range when forcing current
        reg.write(PE_CH_ANALOG_CTL_REV7,
                  PE_CH_ANALOG_CTL_REV7_IM_WE |
                    (getIMeasRangeSel(iRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                    (getIForceRangeSel(iRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET));
      }

      Core::RegisterBus &regBus((*segItr).getRegisterBus());
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
      reg.write(PMU_IC_REF, PMU_IC_REF_VAL); 
 
      // convert vclamp to a hex value
      unsigned int vClampHwVal(convertFromVC(vClamp));
      reg.write(PMU_VC_REF, vClampHwVal); 

      // convert iForce to a hex value
      int iForceHwVal(convertFromIF(iForce, iRangeLsb, PMU_FI_REF_VAL));
      reg.write(PMU_FI_REF, iForceHwVal); 

      reg.write(PMU_CFG, PMU_CFG_FVFI_WE | PMU_CFG_FVFI); // PMU_CFG_FVFI (1 for current)

      {
        Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

#if 0
    std::cout << std::hex 
      << "setCurrent: PE_CH_F2_LVL = 0x" << (reg.read(PE_CH_F2_LVL) & 0xFFFF) 
      << ", iForceHwVal = 0x" << iForceHwVal
      << ", PMU_FI_REF = 0x" << reg.read(PMU_FI_REF) 
      << ", PE_CH_PMU_CTL = 0x" << reg.read(PE_CH_PMU_CTL) 
      << ", PMU_VC_REF = 0x" << reg.read(PMU_VC_REF)
      << ", PE_CH_ICLAMP_DPC_CTL = 0x" << reg.read(PE_CH_ICLAMP_DPC_CTL)
      << ", PMU_VC_COR = 0x" << reg.read(PMU_VC_COR)
      << std::dec
      << ", force = " << iForce 
      << ", hwForce = " << convertToIF(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL) << std::endl;
#endif
    }
  }
  return true;
}

/////////////////////////////////////////
// class MP1PPMU_PR_FORCEI_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
MP1PPMU_PR_FORCEI_SETUP_DIAG::MP1PPMU_PR_FORCEI_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  MP1PPMU_PR_FORCEI_SETUP(propertyId, usageFlags, false)
{
}

bool MP1PPMU_PR_FORCEI_SETUP_DIAG::setCurrent(
  Core::HWContext & hwc,
  double iForce,
  double iRange,
  double vClamp,
  VI_MEASURE_TYPE measType)
{
  double const iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, iRange));
#ifdef HW_DEBUG
  std::cout << "setCurrent: iForce = " << iForce 
    << ", PMU_FI_REF_VAL_LSB=" << PMU_FI_REF_VAL_LSB
    << ", iRange = " << iRange 
    << ", vClamp = " << vClamp
    << std::endl;
#endif

  Core::Resource rsrcRev6AndOlder(hwc.getResource());
  Core::Resource rsrcRev7AndNewer(hwc.getResource());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      if (portRevIdx == portRev6AndOlderIdx) {
        // set measure range
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the context for access.
          Core::HWContext::ResourcePusher pushit(hwc, *rItr);
          Core::Register &reg(hwc.getRegister());
          reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
        
          // IMeasure range follows IForce range when forcing current
          reg.write(PE_CH_LVL_SEL_PMU_CTL,
                    PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                      (getIMeasRangeSel(iRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
          reg.write(PE_CH_ANALOG_CTL,
                    PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                      (getIForceRangeSel(iRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                    PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
        }
      } else { // port rev7 and newer
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr);

        // IMeasure range follows IForce range when forcing current
        reg.write(PE_CH_ANALOG_CTL_REV7,
                  PE_CH_ANALOG_CTL_REV7_IM_WE |
                    (getIMeasRangeSel(iRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                    (getIForceRangeSel(iRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET));
      }

      Core::RegisterBus &regBus((*segItr).getRegisterBus());
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
      reg.write(PMU_IC_REF, PMU_IC_REF_VAL); 
 
      // convert vclamp to a hex value
      unsigned int vClampHwVal(convertFromVC(vClamp));
      reg.write(PMU_VC_REF, vClampHwVal); 

      // convert iForce to a hex value
      int iForceHwVal(convertFromIF(iForce, iRangeLsb, PMU_FI_REF_VAL));
      reg.write(PMU_FI_REF, iForceHwVal);

      reg.write(PMU_CFG, PMU_CFG_FVFI_WE | PMU_CFG_FVFI); // PMU_CFG_FVFI (1 for current)

      {
        Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

#if 0
    std::cout << std::hex 
      << "setCurrent: PE_CH_F2_LVL = 0x" << (reg.read(PE_CH_F2_LVL) & 0xFFFF) 
      << ", iForceHwVal = 0x" << iForceHwVal
      << ", PMU_FI_REF = 0x" << reg.read(PMU_FI_REF) 
      << ", PE_CH_PMU_CTL = 0x" << reg.read(PE_CH_PMU_CTL) 
      << ", PMU_VC_REF = 0x" << reg.read(PMU_VC_REF)
      << ", PE_CH_ICLAMP_DPC_CTL = 0x" << reg.read(PE_CH_ICLAMP_DPC_CTL)
      << ", PMU_VC_COR = 0x" << reg.read(PMU_VC_COR)
      << std::dec
      << ", force = " << iForce 
      << ", hwForce = " << convertToIF(reg.read(PMU_FI_REF), iRangeLsb, PMU_FI_REF_VAL) << std::endl;
#endif
    }
  }

  return true;
}

/*******************************************************
*****               Measure Section                 ****
*******************************************************/

/////////////////////////////////////////
// class MP1PPMU_PR_MEASURE_INITIALIZE
///////////////////////////////////////// 

MP1PPMU_PR_MEASURE_INITIALIZE::MP1PPMU_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags):
  UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
{
  criteria.AddInt   (CRITERIA_ID_MEASURE_TYPE,	 UTL_CRITERION_SCALAR, PrMeasureType);
  criteria.AddInt   (CRITERIA_ID_FORCE_TYPE,	 UTL_CRITERION_SCALAR, PrForceType);
  criteria.AddDouble(CRITERIA_ID_MEASURE_VRANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  criteria.AddDouble(CRITERIA_ID_MEASURE_VRANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureIRange);
}

void MP1PPMU_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value) 
{
  /*
  "	Number of samples - 1
  "	Inter-sample delay - 0s
  "	Measure filter type - FILTER_BYPASS
  "	Measure range - maximum open
  "	Invalid measure value - UTL_FAIL_VALUE
  */
  int val(value);
  utl_IPinMLIter pinItr;

#if 0

  // arrays to feed the serializer
  FloatM1D instrMvRange(pins.GetNumPins());
  FloatM1D instrMiRange(pins.GetNumPins());
  // pin and range iterators
  utl_IRWFloatM1DIter instrMvRangeIter (instrMvRange, pinItr);
  utl_IRWFloatM1DIter instrMiRangeIter (instrMiRange, pinItr);

  // build 2 sets of measure ranges to feed into the serializer
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
  {
    int const inst = (*pinItr).GetInstance();
    double mvRange = PrMeasureVRange->GetCache(inst);
    double miRange = PrMeasureIRange->GetCache(inst);
    VI_MEASURE_TYPE measType = (VI_MEASURE_TYPE)PrMeasureType->GetCache(inst);

    // no need to match the force range, use the default range
    if (measType == VI_MEASURE_V)
    {
      *instrMvRangeIter	= DEFAULT_VMEAS_RANGE; // default VRange
      *instrMiRangeIter	= miRange; // dont change it
    }
    else if(measType == VI_MEASURE_I)
    {
      *instrMvRangeIter	= mvRange; // dont change it
      *instrMiRangeIter	= DEFAULT_IRANGE; // default IRange
    }
  }

  // Create the serializer object by giving it a reference to the criteria
  // and hand it the user M1D values:
  UTL_SERIALIZER serializer (pins, criteria, false);
  // set the ranges
  serializer.SetDouble(CRITERIA_ID_MEASURE_VRANGE, instrMvRange);
  serializer.SetDouble(CRITERIA_ID_MEASURE_IRANGE, instrMiRange);

  UTL_SERIALIZER_PHX_ITER iter(serializer);
  for (iter.Begin(); !iter.End(); ++iter)
  {
    // Get values from the serializer iterator. The New values are the input
    // parameters and the Old values are the previouis settings from the
    // property cache.
    double vMeasRangeNew = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_VRANGE);
    double iMeasRangeNew = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_IRANGE);
    double vMeasRangeOld = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_VRANGE_CACHE);
    double iMeasRangeOld = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE_CACHE);
    VI_MEASURE_TYPE measType = (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);

    // determine if measure range is changed.
    double const oldMeasRange((measType == VI_MEASURE_V) ? vMeasRangeOld : iMeasRangeOld);
    double const actualMeasRange((measType == VI_MEASURE_V) ? vMeasRangeNew : iMeasRangeNew);
    bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);

    setMeasInit(
      iter.GetIPinML(),
      measType,
      forceType,
      actualMeasRange,
      isMeasRangeChanged);
  }

#endif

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

void MP1PPMU_PR_MEASURE_INITIALIZE::setMeasInit(
  const utl_IPinML& pins,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  double actualMeasRange,
  bool isMeasRangeChanged)
{
#ifdef HW_DEBUG
  //readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_INITIALIZE::setMeasInit(): Begin", pins);
#endif

  Core::HWContext hwc;
  Core::Resource rsrcRev6AndOlder(pins.GetFilteredTesterBusResource());
  Core::Resource rsrcRev7AndNewer(pins.GetFilteredTesterBusResource());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      // set measure range
      if (isMeasRangeChanged && measType == VI_MEASURE_I && forceType == VI_FORCE_V) {
        if (portRevIdx == portRev6AndOlderIdx) {
          for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
            // Push resource into the context for access.
            Core::HWContext::ResourcePusher pushit(hwc, *rItr);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
        
            // IForce range follows IMeasure range when forcing voltage
            reg.write(PE_CH_LVL_SEL_PMU_CTL,
                      PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
            reg.write(PE_CH_ANALOG_CTL,
                      PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
          }
        } else { // port rev7 and newer
          Core::Register &reg(hwc.getRegister());
          reg.setResource(*segItr);

          // IForce range follows IMeasure range when forcing voltage
          reg.write(PE_CH_ANALOG_CTL_REV7,
                  PE_CH_ANALOG_CTL_REV7_IM_WE |
                    (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                    (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
        }
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged

      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));
      // set measure range
      // select current range if a current measurement; otherwise, only one voltage measure range
      if (isMeasRangeChanged && measType == VI_MEASURE_I && forceType == VI_FORCE_V) {
        // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
        reg.write(PMU_IC_REF, PMU_IC_REF_VAL); 
      }
      // reset the measure register
      reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));
    }
  }

#ifdef HW_DEBUG
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasInit(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_INITIALIZE::setMeasInit(): End", pins);
#endif
}

void MP1PPMU_PR_MEASURE_INITIALIZE::setMeasInit(
  const utl_PinSRec& pin,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  double actualMeasRange,
  bool isMeasRangeChanged)
{
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_INITIALIZE::setMeasInit(): Begin", pin);
#endif

  Core::HWContext hwc;
  Core::Resource rsrcRev6AndOlder(pin.GetTesterBusResourceItem());
  Core::Resource rsrcRev7AndNewer(pin.GetTesterBusResourceItem());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));
      // set measure range
      // select current range if a current measurement; otherwise, only one voltage measure range
      if (isMeasRangeChanged && measType == VI_MEASURE_I && forceType == VI_FORCE_V) {
        // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
        reg.write(PMU_IC_REF, PMU_IC_REF_VAL); 

        // select a current measure range
        if (portRevIdx == portRev6AndOlderIdx) {
          reg.write(PE_CH_LVL_SEL_PMU_CTL,
                    PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                      (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
          // select a current force range
          reg.write(PE_CH_ANALOG_CTL,
                    PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                      (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                    PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
        } else { // port rev7 and newer
          // IForce range follows IMeas range
          reg.write(PE_CH_ANALOG_CTL_REV7,
                    PE_CH_ANALOG_CTL_REV7_IM_WE |
                      (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                    PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                      (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                    PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
        }
      }
      // reset the measure register
      reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));
    }
  }

#ifdef HW_DEBUG
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasInit(): End", pin);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_INITIALIZE::setMeasInit(): End", pin);
#endif
}

/////////////////////////////////////////
// class MP1PPMU_PR_MEASURE_CLEAR
/////////////////////////////////////////

void MP1PPMU_PR_MEASURE_CLEAR::Write(const utl_IPinML& pins, const int& value)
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
// class MP1PPMU_PR_READ_MEASURE_AVERAGE
/////////////////////////////////////////

void MP1PPMU_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& results)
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
    double const invalid(*invalidItr); // TBD: need to figure out how to use invalid value?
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
    Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());  // Assure HWC references our instrument.
    //measuredValue = reg.read(PMU_ADC) & PMU_ADC_ADC_READ;
    if (measType == VI_MEASURE_V) {
      measuredValue = convertToVM(reg.read(PMU_ADC));
#ifdef HW_DEBUG
      std::cout << "Read voltage: inst = " << inst << std::hex << ", PMU_ADC = 0x" << (reg.read(PMU_ADC) & 0xFFFF) << std::dec << ", measuredValue = " << measuredValue << std::endl;
#endif
    } else {
      measuredValue = convertToIM(
        reg.read(PMU_ADC),
        getILsbWeight(PMU_ADC_ADC_READ_I_LSB, measIRange),
        PMU_ADC_ADC_READ);
#ifdef HW_DEBUG
      std::cout << "Read current: inst = " << inst << std::hex << ", PMU_ADC = 0x" << (reg.read(PMU_ADC) & 0xFFFF) << std::dec << ", measuredValue = " << measuredValue << std::endl;
#endif
    }

#if 0
    unsigned int samples(PrMeasureSamples->GetCache(inst));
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
// class MP1PPMU_PR_READ_MEASURE_COUNT
/////////////////////////////////////////

void MP1PPMU_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results) 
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
// class MP1PPMU_PR_MEASURE_SETUP
/////////////////////////////////////////

MP1PPMU_PR_MEASURE_SETUP::MP1PPMU_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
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

bool MP1PPMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
      "Unsupported API (MP1PPMU_PR_MEASURE_SETUP)", 
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false; 
  }
  return true;
}

void MP1PPMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) 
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
  }//switch

}//write

void MP1PPMU_PR_MEASURE_SETUP::startMeasure(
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

void MP1PPMU_PR_MEASURE_SETUP::startAtomicMeasure(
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

void MP1PPMU_PR_MEASURE_SETUP::setMeasureRange(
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

    bool isMeasTypeChanged(false);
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

void MP1PPMU_PR_MEASURE_SETUP::setMeasureSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;
  VIMeasureModeM1D measModes;
  bool const isSameMeasMode(PrMeasureMode->GetScalar(pins, measModes));
  if (isSameMeasMode && st.Samples.GetDataConfig() == SV_SCALAR_S) {
    unsigned int const measSamples(st.Samples.GetScalarValue());
    VI_MEASURE_MODE const measMode(measModes.GetScalarValue()); 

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
      VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)*measModeItr);
        
      if (PrMeasureSamples->IsRedundant(inst, measSamples))
        continue;

      PrMeasureSamples->SetCache(inst, measSamples);
    }
  }
}

void MP1PPMU_PR_MEASURE_SETUP::measureAvgSamples(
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

void MP1PPMU_PR_MEASURE_SETUP::setMeasRange(
  const utl_IPinML& pins,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  bool isVRange,
  double actualMeasRange)
{
  Core::HWContext hwc;
  Core::Resource rsrcRev6AndOlder(pins.GetFilteredTesterBusResource());
  Core::Resource rsrcRev7AndNewer(pins.GetFilteredTesterBusResource());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      // set measure range
      if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
          if (portRevIdx == portRev6AndOlderIdx) {
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
              // Push resource into the context for access.
              Core::HWContext::ResourcePusher pushit(hwc, *rItr);
              Core::Register &reg(hwc.getRegister());
              reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
        
              // IForce range follows IMeas range
              reg.write(PE_CH_LVL_SEL_PMU_CTL,
                        PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                          (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
              reg.write(PE_CH_ANALOG_CTL,
                        PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                          (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                        PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
            }
          } else { // port rev7 and newer
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr);

            // IForce range follows IMeas range
            reg.write(PE_CH_ANALOG_CTL_REV7,
                      PE_CH_ANALOG_CTL_REV7_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
          }
        }
        // otherwise, ignore the new IMeas range, the old IMeas range should be the same as IForce range
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged

      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      // set measure range
      if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
          // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
          reg.write(PMU_IC_REF, PMU_IC_REF_VAL);
        }
        // otherwise, ignore the new IMeas range, the old IMeas range should be the same as IForce range
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged
    }
  }

#ifdef HW_DEBUG
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasRange(): End", pins);
#endif

}

void MP1PPMU_PR_MEASURE_SETUP::setMeasRange(
  const utl_PinSRec& pin,
  VI_MEASURE_TYPE measType,
  VI_FORCE_TYPE forceType,
  bool isVRange,
  double actualMeasRange)
{
  Core::HWContext hwc;
  Core::Resource rsrcRev6AndOlder(pin.GetTesterBusResourceItem());
  Core::Resource rsrcRev7AndNewer(pin.GetTesterBusResourceItem());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      // set measure range
      if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
          if (portRevIdx == portRev6AndOlderIdx) {
            // IForce range follows IMeas range
            reg.write(PE_CH_LVL_SEL_PMU_CTL,
                      PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
            reg.write(PE_CH_ANALOG_CTL,
                      PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
          } else { // port rev7 and newer
            // IForce range follows IMeas range
            reg.write(PE_CH_ANALOG_CTL_REV7,
                      PE_CH_ANALOG_CTL_REV7_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
          }
          // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
          reg.write(PMU_IC_REF, PMU_IC_REF_VAL);
        }
        // otherwise, ignore the new IMeas range, the old IMeas range should be the same as IForce range
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged
    }
  }

#ifdef HW_DEBUG
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasRange(): End", pin);
#endif
}


void MP1PPMU_PR_MEASURE_SETUP::checkCache(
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

void MP1PPMU_PR_MEASURE_SETUP::checkCache(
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

void MP1PPMU_PR_MEASURE_SETUP::setMeasure(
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
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP::setMeasure(): Begin", pins);
#endif

  Core::HWContext hwc;
  Core::Resource rsrcRev6AndOlder(pins.GetFilteredTesterBusResource());
  Core::Resource rsrcRev7AndNewer(pins.GetFilteredTesterBusResource());
  double const timeout(PrTimeout->GetCache());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      // set measure range
      if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
          if (portRevIdx == portRev6AndOlderIdx) { 
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
              // Push resource into the context for access.
              Core::HWContext::ResourcePusher pushit(hwc, *rItr);
              Core::Register &reg(hwc.getRegister());
              reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
        
              reg.write(PE_CH_LVL_SEL_PMU_CTL,
                        PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                          (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
              reg.write(PE_CH_ANALOG_CTL,
                        PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                          (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                        PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
            }
          } else { // port rev7 and newer
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.

            reg.write(PE_CH_ANALOG_CTL_REV7,
                      PE_CH_ANALOG_CTL_REV7_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE | 
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
          }
        }
        // otherwise, ignore the new IMeas range, the old IMeas range should be the same as IForce range
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged

      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.
      Core::RegisterBus &regBus((*segItr).getRegisterBus());

#if 0
      // TBD (tryout code): testing single channel at a time (from una file)
      Core::RsrcItemIter rsrcItr(*segItr);
      unsigned int chanInAdc(rsrcItr.getInstrRelativeId() % MAX_ADC_PINS);
#endif

      reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

      // set iclamp based on irange
      if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
          // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
          reg.write(PMU_IC_REF, PMU_IC_REF_VAL); 
        }
        // otherwise, ignore the new IMeas range, the old IMeas range should be the same as IForce range
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged

      // set measure samples
      reg.write(PMU_ADC_CSR,
                (PMU_ADC_CSR_SMPL_WE | ((measSamples - 1) << PMU_ADC_CSR_SMPL_OFFSET)));
      // reset the measure register
      reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));

      // Select the P/N Aux monitor based on measure type
      if (measType == VI_MEASURE_V) {
        // select Sense and DG for Voltage measure.
        reg.write(PE_CH_MON_CTL,
                  PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                  PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x0 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      } else {
        // select raw_P/N for current measure.
        reg.write(PE_CH_MON_CTL,
                  PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                  PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x1 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      }

      // check for busy status
      {
        Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

      unsigned int stimeRegVal(0x3A98); // 150 us for range A & B
      if (measType == VI_MEASURE_I) {
        if (actualMeasRange <= IRANGE_4p096uA)
          stimeRegVal = 0x249f0; // 1.5 ms for range E
        else if (actualMeasRange <= IRANGE_40p96uA)
          stimeRegVal = 0xC350; // 500 us for range D
        else if (actualMeasRange <= IRANGE_409p6uA)
          stimeRegVal = 0x61A8; // 250 us for range C
      }
      reg.write(ADC_MEAS_STIME, stimeRegVal);

      // trigger this channel adc to do measure.
      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO); 
    }
  }
  waitForMeasure(pins, iter, timeout);

#ifdef HW_DEBUG
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP::setMeasure(): End", pins);
#endif
}

void MP1PPMU_PR_MEASURE_SETUP::setMeasure(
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
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP::setMeasure(): Begin", pin);
#endif

  Core::Resource rsrcRev6AndOlder(pin.GetTesterBusResourceItem());
  Core::Resource rsrcRev7AndNewer(pin.GetTesterBusResourceItem());
  Core::HWContext hwc;

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
      Core::RegisterBus &regBus((*rItr).getRegisterBus());

#if 0
      // TBD (tryout code): select channel
      unsigned int chanInAdc(rItr.getInstrRelativeId() % MAX_ADC_PINS);
#endif

      reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

      // set measure range
      if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
          if (portRevIdx == portRev6AndOlderIdx) {
            // IForce range follows IMeas range
            reg.write(PE_CH_LVL_SEL_PMU_CTL,
                      PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
            reg.write(PE_CH_ANALOG_CTL,
                      PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
          } else { // port rev7 and newer
            // IForce range follows IMeas range
            reg.write(PE_CH_ANALOG_CTL_REV7,
                      PE_CH_ANALOG_CTL_REV7_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
          }

          // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
          reg.write(PMU_IC_REF, PMU_IC_REF_VAL);
        }
        // otherwise, ignore the new IMeas range, the old IMeas range should be the same as IForce range
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged
 
      // set measure samples
      reg.write(PMU_ADC_CSR,
                (PMU_ADC_CSR_SMPL_WE | ((measSamples - 1) << PMU_ADC_CSR_SMPL_OFFSET)));

      // reset the measure register
      reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));

      // Select the P/N Aux monitor based on measure type
      if (measType == VI_MEASURE_V) {
        // select Sense and DG for Voltage measure.
        reg.write(PE_CH_MON_CTL,
                   PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                   PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x0 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      } else {
        // select MI 0-4 raw P/N.
        reg.write(PE_CH_MON_CTL,
                   PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                   PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x1 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      }

      {
        Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

      unsigned int stimeRegVal(0x3A98); // 150 us for range A & B
      if (measType == VI_MEASURE_I) {
        if (actualMeasRange <= IRANGE_4p096uA)
          stimeRegVal = 0x249f0; // 1.5 ms for range E
        else if (actualMeasRange <= IRANGE_40p96uA)
          stimeRegVal = 0xC350; // 500 us for range D
        else if (actualMeasRange <= IRANGE_409p6uA)
          stimeRegVal = 0x61A8; // 250 us for range C
      }
      reg.write(ADC_MEAS_STIME, stimeRegVal);

      // trigger this channel adc to do measure.
      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO); 
    }
  }
  waitForMeasure(pin, inst, timeoutPerPin);

#ifdef HW_DEBUG 
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pin);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP::setMeasure(): End", pin);
#endif
}

void MP1PPMU_PR_MEASURE_SETUP::updateCache(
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

void MP1PPMU_PR_MEASURE_SETUP::updateCache(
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
// class MP1PPMU_PR_MEASURE_SETUP_DIAG
/////////////////////////////////////////
//DCV driver
MP1PPMU_PR_MEASURE_SETUP_DIAG::MP1PPMU_PR_MEASURE_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  MP1PPMU_PR_MEASURE_SETUP(propertyId, usageFlags)
{
}

void 
MP1PPMU_PR_MEASURE_SETUP_DIAG::setMeasure(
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
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): Begin", pins);
#endif

  Core::HWContext hwc;
  Core::Resource rsrcRev6AndOlder(pins.GetFilteredTesterBusResource());
  Core::Resource rsrcRev7AndNewer(pins.GetFilteredTesterBusResource());

  double const timeout(PrTimeout->GetCache() / pins.GetNumPins());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      // set measure range
      if (measType == VI_MEASURE_I) {
        if (forceType == VI_FORCE_V) {
          if (portRevIdx == portRev6AndOlderIdx) {
            for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
              // Push resource into the context for access.
              Core::HWContext::ResourcePusher pushit(hwc, *rItr);
              Core::Register &reg(hwc.getRegister());
              reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
        
              reg.write(PE_CH_LVL_SEL_PMU_CTL,
                        PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                          (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
              reg.write(PE_CH_ANALOG_CTL,
                        PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                          (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                        PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
            }
          } else { // port rev7 and newer
            Core::Register &reg(hwc.getRegister());
            reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.

            reg.write(PE_CH_ANALOG_CTL_REV7,
                      PE_CH_ANALOG_CTL_REV7_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
          }
        }
        // otherwise, ignore the new IMeas range, the old IMeas range should be the same as IForce range
      }
      // otherwise, do nothing here, the old IForce and IMeas ranges are unchanged

      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.
      Core::RegisterBus &regBus((*segItr).getRegisterBus());

#if 0
      // TBD (tryout code): testing single channel at a time (from una file)
      Core::RsrcItemIter rsrcItr(*segItr);
      unsigned int chanInAdc(rsrcItr.getInstrRelativeId() % MAX_ADC_PINS);
#endif

      reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

      // set measure range
      // select current range if a current measurement; otherwise, only one voltage measure range
      if (measType == VI_MEASURE_V) {
        reg.write(PE_CH_LVL_SEL_PMU_CTL,PE_CH_LVL_SEL_PMU_CTL_IM_WE);
      } else{
        if (forceType == VI_FORCE_V) {
          // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
          reg.write(PMU_IC_REF, PMU_IC_REF_VAL);
        }
      }

      // set measure samples
      reg.write(PMU_ADC_CSR,
                (PMU_ADC_CSR_SMPL_WE | ((measSamples - 1) << PMU_ADC_CSR_SMPL_OFFSET)));
      // reset the measure register
      reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));

      // Select the P/N Aux monitor based on measure type
      if (measType == VI_MEASURE_V) {
        // select Sense and DG for Voltage measure.
        reg.write(PE_CH_MON_CTL,
                  PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                  PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x0 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      } else {
        // select raw_P/N for current measure.
        reg.write(PE_CH_MON_CTL,
                  PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                  PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x1 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      }

      // check for busy status
      {
        Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

      unsigned int stimeRegVal(0x3A98); // 150 us for range A & B
      if (measType == VI_MEASURE_I) {
        if (actualMeasRange <= IRANGE_4p096uA)
          stimeRegVal = 0x249f0; // 1.5 ms for range E
        else if (actualMeasRange <= IRANGE_40p96uA)
          stimeRegVal = 0xC350; // 500 us for range D
        else if (actualMeasRange <= IRANGE_409p6uA)
          stimeRegVal = 0x61A8; // 250 us for range C
      }
      reg.write(ADC_MEAS_STIME, stimeRegVal);

      // trigger this channel adc to do measure.
      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO); 
    }
  }
  waitForMeasure(pins, iter, timeout);

#ifdef HW_DEBUG 
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): End", pins);
#endif
}

void 
MP1PPMU_PR_MEASURE_SETUP_DIAG::setMeasure(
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
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): Begin", pin);
#endif

  Core::Resource rsrcRev6AndOlder(pin.GetTesterBusResourceItem());
  Core::Resource rsrcRev7AndNewer(pin.GetTesterBusResourceItem());
  Core::HWContext hwc;

  double const timeout(PrTimeout->GetCache());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
      Core::RegisterBus &regBus((*rItr).getRegisterBus());

#if 0
      // TBD (tryout code): select channel
      unsigned int chanInAdc(rItr.getInstrRelativeId() % MAX_ADC_PINS);
#endif

      reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | (measType == VI_MEASURE_V ? 0 : PMU_CFG_MVMI)));

      // set measure range
      if (measType == VI_MEASURE_V) {
         reg.write(PE_CH_LVL_SEL_PMU_CTL,PE_CH_LVL_SEL_PMU_CTL_IM_WE);
      } else{
        if (forceType == VI_FORCE_V) {
          if (portRevIdx == portRev6AndOlderIdx) {
            reg.write(PE_CH_LVL_SEL_PMU_CTL,
                      PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
            reg.write(PE_CH_ANALOG_CTL,
                      PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
          } else { //port rev7 and newer
            reg.write(PE_CH_ANALOG_CTL_REV7,
                      PE_CH_ANALOG_CTL_REV7_IM_WE |
                        (getIMeasRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                        (getIForceRangeSel(actualMeasRange) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                      PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
          }

          // need to write 0xFF for iClamp even it is constant since FPGA needs to reprogram base on cal value
          reg.write(PMU_IC_REF, PMU_IC_REF_VAL);
        }
      }
 
      // set measure samples
      reg.write(PMU_ADC_CSR,
                (PMU_ADC_CSR_SMPL_WE | ((measSamples - 1) << PMU_ADC_CSR_SMPL_OFFSET)));

      // reset the measure register
      reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));

      // Select the P/N Aux monitor based on measure type
      if (measType == VI_MEASURE_V) {
        // select Sense and DG for Voltage measure.
        reg.write(PE_CH_MON_CTL,
                  PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                  PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x0 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x0 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      } else {
        // select MI 0-4 raw P/N.
        reg.write(PE_CH_MON_CTL,
                  PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
                  PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x3 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET));
        reg.write(CAL_SWITCH_CTL,
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET) |
                  CAL_SWITCH_CTL_PE_G4_WE         | (0x1 << CAL_SWITCH_CTL_PE_G4_OFFSET) |
                  CAL_SWITCH_CTL_PE_VREF_DIV_2_WE | (0x1 << CAL_SWITCH_CTL_PE_VREF_DIV_2_OFFSET));
      }

      {
        Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

      unsigned int stimeRegVal(0x3A98); // 150 us for range A & B
      if (measType == VI_MEASURE_I) {
        if (actualMeasRange <= IRANGE_4p096uA)
          stimeRegVal = 0x249f0; // 1.5 ms for range E
        else if (actualMeasRange <= IRANGE_40p96uA)
          stimeRegVal = 0xC350; // 500 us for range D
        else if (actualMeasRange <= IRANGE_409p6uA)
          stimeRegVal = 0x61A8; // 250 us for range C
      }
      reg.write(ADC_MEAS_STIME, stimeRegVal);

      // trigger this channel adc to do measure.
      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO); 

      {
        Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
            adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), /*timeout * */ 1000000);
        reg.waitForTag(adcTag);
      }
    }
  }
  waitForMeasure(pin, inst, timeoutPerPin);

#ifdef HW_DEBUG
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setMeasure(): End", pin);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_MEASURE_SETUP_DIAG::setMeasure(): End", pin);
#endif
}

/*******************************************************
*****               Misc Section                    ****
*******************************************************/

void MP1PPMU_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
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

void MP1PPMU_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*valueItr) = false;
}

void MP1PPMU_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
  utl_IPinMLIter pinItr;
  utl_IRWIntM1DIter alarmItr (st.Alarms, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*alarmItr) = VI_ALARM_NONE;
}

void MP1PPMU_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter creditItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*creditItr) = DEFAULT_DUTY_CYCLE_CREDIT;
}

void MP1PPMU_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value) 
{
  int val(value);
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

void MP1PPMU_PR_INITIALIZE::setInit(const utl_IPinML& pins)
{
#ifdef HW_DEBUG
  //readHwStatus(DBG_ALL, "MP1PPMU_PR_INITIALIZE::setInit(): Begin", pin);
#endif

  Core::HWContext hwc;
  Core::Resource rsrcRev6AndOlder(pins.GetFilteredTesterBusResource());
  Core::Resource rsrcRev7AndNewer(pins.GetFilteredTesterBusResource());

  // All pins that participate in port rev7 and newer (defined by idriver/config objects).
  Core::Resource portRev7AndNewerRsrcs("UTL_MP1_PORT_REV7_AND_NEWER"); 

  // Scope the port rev6 and older resources to input ppmu resources
  rsrcRev6AndOlder -= portRev7AndNewerRsrcs;
  // Scope the port rev7 and newer resources to input ppmu resources
  rsrcRev7AndNewer &= portRev7AndNewerRsrcs;
  for (int portRevIdx = portRev6AndOlderIdx; portRevIdx < numOfPortRevIdx; ++portRevIdx) {
    Core::Resource &rsrc(portRevIdx == portRev6AndOlderIdx ? rsrcRev6AndOlder : rsrcRev7AndNewer);
    if (!rsrc.any())
      continue;

    for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
      // Push resource into the context for access.
      Core::HWContext::ResourcePusher pushit(hwc, *segItr);

      if (portRevIdx == portRev6AndOlderIdx) {
        // set measure range
        for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
          // Push resource into the context for access.
          Core::HWContext::ResourcePusher pushit(hwc, *rItr);
          Core::Register &reg(hwc.getRegister());
          reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
        
          // IForce range follows IMeas range
          reg.write(PE_CH_LVL_SEL_PMU_CTL,
                    PE_CH_LVL_SEL_PMU_CTL_IM_WE |
                      (getIMeasRangeSel(DEFAULT_IRANGE) << PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET));
          reg.write(PE_CH_ANALOG_CTL,
                    PE_CH_ANALOG_CTL_SEL_MI_0_4_WE |
                      (getIForceRangeSel(DEFAULT_IRANGE) << PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET) |
                    PE_CH_ANALOG_CTL_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_SEL_S_GND_OFFSET)); 
        }
      } else { // port rev7 and newer
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*segItr);
 
        // IForce range follows IMeas range
        reg.write(PE_CH_ANALOG_CTL_REV7,
                  PE_CH_ANALOG_CTL_REV7_IM_WE |
                    (getIMeasRangeSel(DEFAULT_IRANGE) << PE_CH_ANALOG_CTL_REV7_IM_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_WE |
                    (getIForceRangeSel(DEFAULT_IRANGE) << PE_CH_ANALOG_CTL_REV7_SEL_MI_0_4_OFFSET) |
                  PE_CH_ANALOG_CTL_REV7_SEL_S_GND_WE  | (0x1 << PE_CH_ANALOG_CTL_REV7_SEL_S_GND_OFFSET)); 
      }

      Core::Register &reg(hwc.getRegister());
      reg.setResource(*segItr);

      // Config/Connect Section

      // Clamp/Force Section

      // force 0A and max vclamp
      double const iRangeLsb(getILsbWeight(PMU_FI_REF_VAL_LSB, DEFAULT_IRANGE));
      reg.write(PMU_CFG, PMU_CFG_FVFI_WE | PMU_CFG_FVFI); // PMU_CFG_FVFI (1 for current)
      unsigned int vClampHwVal(convertFromVC(DEFAULT_MAX_VCLAMP));
      reg.write(PMU_VC_REF, vClampHwVal); 

      // convert iForce to a hex value
      unsigned int iForceHwVal(convertFromIF(DEFAULT_CURRENT, iRangeLsb, PMU_FI_REF_VAL));
      reg.write(PMU_FI_REF, iForceHwVal);

      // force 0V and max iclamp
      reg.write(PMU_CFG, PMU_CFG_FVFI_WE | 0); // PMU_CFG_FVFI (0 for voltage)
      // convert iClamp to a hex value
      reg.write(PMU_IC_REF, PMU_IC_REF_VAL); // full scale
      // convert vForce to a hex value
      unsigned int vForceHwVal(convertFromVF(DEFAULT_VOLTAGE, PMU_FV_REF_VAL_LSB, PMU_FV_REF_VAL));
      reg.write(PMU_FV_REF, vForceHwVal); 

      // Measure Section

      // default to measure voltage, only one voltage measure range
      reg.write(PMU_CFG, PMU_CFG_MVMI_WE | 0);
      // set measure samples
      reg.write(PMU_ADC_CSR,
                (PMU_ADC_CSR_SMPL_WE | ((DEFAULT_MEASURE_SAMPLES - 1) << PMU_ADC_CSR_SMPL_OFFSET)));
      // reset the measure register
      reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));
    }
  }

#ifdef HW_DEBUG
  readHwStatus_v2(DBG_CLAMP|DBG_FORCE, "setInit(): End", pins);
#endif

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MP1PPMU_PR_INITIALIZE::setInit(): End", pins);
#endif
}

bool MP1PPMU_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for MP1PPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

bool MP1PPMU_PR_RAILSV_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for MP1PPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

void MP1PPMU_PR_RAILSV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for MP1PPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return;
  }
}


