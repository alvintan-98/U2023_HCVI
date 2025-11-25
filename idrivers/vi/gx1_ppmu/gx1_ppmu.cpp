///////////////////////////////////////////////////////
// PPMU driver for GX1 on Phoenix
///////////////////////////////////////////////////////

#ifndef FLT_MAX
#define FLT_MAX 1.7e+38             /* max value */
#endif

#ifndef MAXDOUBLE
#  define MAXDOUBLE FLT_MAX
#endif


// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <UnisonDriver.h> // include this instead of UTLDriver.h for simplicity
#include "UTLConnectionManager.h"
#include "gx1_ppmu.h"
#include "gx1_ppmu_hwaccess.h"
#include "gx1_compensation.h"
#include <UTLDigitalSupport.h>
#include "support_lib/gx_digital/gx_support/GXDigitalSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "target_name.h"
#include "registers/PHX_GX1.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "UTLDriverSupport.h"

#include "support_lib/gx_config_support/cal_support/GX1BoardCalData.h"             // GX1 Cal File Handler, aka Instrument CalData Facility

#include "resource/SitelessHwResource.h"

using namespace LTXC;
using namespace LTXC::PHX_GX1;
using namespace LTXC::PHX_GX1::SEG1;
using namespace LTXC::PHX_GX1::SEG1::STG;
using LTXC::Cosmos::MicroSecDelay;

namespace {

  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_DELAY_MANAGER* DelayManager = UTL_DELAY_MANAGER::GetDelayManager();
  Core::SitelessHwResource remoteSenseOddRsrcForDutSafeAtEOT;

  char const DRIVER_NAME[] = "gx1_ppmu";

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // setenv GX1_PPMU_THREAD_ENABLE <dec>
  typedef enum {
    CONNECT_SETUP        = 0x0001, // dec = 1
    FORCEV_SETUP         = 0x0002, // dec = 2
    FORCEI_SETUP         = 0x0004, // dec = 4
    MEASURE_INITIALIZE   = 0x0008, // dec = 8
    MEASURE_SETUP        = 0x0010, // dec = 16
    READ_MEASURE         = 0x0020, // dec = 32
    THREAD_ENA_ALL       = CONNECT_SETUP      | // dec = 63
                           FORCEV_SETUP       |
                           FORCEI_SETUP       |
                           MEASURE_INITIALIZE |
                           MEASURE_SETUP      |
                           READ_MEASURE
  } THREAD_ENA_FIELDS;

  int getThreadEnaBits() {
    static char * threadEnaStr(::getenv("GX1_PPMU_THREAD_ENABLE"));
    static int threadEna(threadEnaStr == NULL ? 0 : atoi(threadEnaStr));
    return threadEna;
  }

  typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;

  StringS const emptyStr("");

  const double IRANGE_2uA(2.0e-6);           //  2 uA
  const double IRANGE_20uA(20.0e-6);         // 20 uA
  const double IRANGE_200uA(200.0e-6);        // 200 uA
  const double IRANGE_2mA(2.0e-3);           //  2 mA
  const double IRANGE_50mA(50.0e-3);         //  50 mA

  const double ICLAMP_2uA (30e-6);
  const double ICLAMP_20uA (300e-6);
  const double ICLAMP_200uA (3e-3);
  const double ICLAMP_2mA (15e-3);
  const double ICLAMP_50mA (75e-3);

  const double MAX_VOLTAGE(5.7); //New spec
  const double MIN_VOLTAGE(-1.0); //New spec
  const double MAX_VFORCE(5.7); //New spec
  const double MIN_VFORCE(-1.0); //New spec
  const double MAX_VFORCE_RANGE(5.8); //New spec Has restriction of VClampmax
  const double MIN_VFORCE_RANGE(-1.4); //New spec Has restriction of VClampmin
  const double MAX_VMEAS_RANGE(5.7); //New spec
  const double MIN_VMEAS_RANGE(-1.5); //New spec
  const double MAX_MI_RANGE(IRANGE_50mA);            // +50 mA
  const double MIN_MI_RANGE(-IRANGE_50mA);            // -50 mA
  const double MAX_FI_RANGE(IRANGE_50mA);            // +50 mA
  const double MIN_FI_RANGE(-IRANGE_50mA);            // -50 mA
  const double MAX_VCLAMP_POS(5.8); // New spec
  const double MIN_VCLAMP_POS(0.0);
  const double MAX_VCLAMP_NEG(4.0);
  const double MIN_VCLAMP_NEG(-1.6); //new spec
  const double MAX_ICLAMP(ICLAMP_50mA);           // +/-75 mA
  const double MAX_ICLAMP_RLOAD(15e-3);           // +/- 15 mA current clamp in term mode
  const double DEFAULT_VCLAMP_POS(MAX_VCLAMP_POS);
  const double DEFAULT_VCLAMP_NEG(MIN_VCLAMP_NEG);
  const double DEFAULT_ICLAMP(MAX_ICLAMP);         // +75 mA
  const double DEFAULT_VOLTAGE(0.0);               // 0 V
  const double DEFAULT_CURRENT(0.0);               // 0 mA
  const double DEFAULT_VFORCE_RANGE(MAX_VFORCE_RANGE);
  const double DEFAULT_VMEAS_RANGE(MAX_VMEAS_RANGE);
  const double MAX_INIT(0.0);
  const double MIN_INIT(0.0);

  const unsigned int MAX_MEASURE_SAMPLES(1024);
  const unsigned int MIN_MEASURE_SAMPLES(1);  // min average sample count
  const unsigned int DEFAULT_MEASURE_SAMPLES(1);
  const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
  const double DEFAULT_FILTER_FREQUENCY(0.0); //not supported
  const double MEASURE_DELAY(0.015); // delay between raw samples, not supported
  const double MEASURE_DELAY_MIN(0.0); // not supported

  const int    INVALID_SYNCREF_LINE(-1);

  const double MIN_TIMEOUT(0.0);
  const double MAX_TIMEOUT(120.0);
  const double DEFAULT_TIMEOUT(1.0);
  const unsigned int MAX_ADC_PINS(8); // max of 8 channels per ADC

  const double DEFAULT_DUTY_CYCLE_CREDIT(1.0);
  const useconds_t   MIN_STEP_DELAY(5);    // 5 micro sec
  const useconds_t   MAX_STEP_DELAY(5000); // 5 mili sec

  const double Data_Tolerence = 1.0e-9;           // tolerence when compare float point value

//#define DEBUG_PPMU_RW_REG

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

  // promote measure range
  void promoteMIRange(
    double const & range,
    double & actualRange)
  {
    double const rng(fabs(range) - Data_Tolerence);
    if (     rng <= IRANGE_2uA)
      actualRange = IRANGE_2uA;
    else if (rng <= IRANGE_20uA)
      actualRange = IRANGE_20uA;
    else if (rng <= IRANGE_200uA)
      actualRange = IRANGE_200uA;
    else if (rng <= IRANGE_2mA)
      actualRange = IRANGE_2mA;
    else if (rng <= IRANGE_50mA)
      actualRange = IRANGE_50mA;
    else
      actualRange = IRANGE_50mA;
  }


  // promote current force range
  // 3 FI ranges are supported
  void promoteFIRange(
    double const & range,
    double & actualRange)
  {
    double const rng(fabs(range) - Data_Tolerence);
    if (rng <= IRANGE_200uA)
      actualRange = IRANGE_200uA;
    else if (rng <= IRANGE_2mA)
      actualRange = IRANGE_2mA;
    else if (rng <= IRANGE_50mA)
      actualRange = IRANGE_50mA;
    else
      actualRange = IRANGE_50mA;
  }


  void promoteVMeasRange(
    double const & range,
    double & actualRange)
  {
    if (range <= MAX_VMEAS_RANGE && range >= MIN_VMEAS_RANGE)
      actualRange = MAX_VMEAS_RANGE;
    else
      actualRange = MAX_VMEAS_RANGE;
  }

/***
  double getLsbWeight(const char* lsbVal)
  {
    double lsb(0.0);
    // lsbVal comes from the PHX_GX1.h header file.  The
    // string is in the format:   "V-LSB: 244.14e-6"
    sscanf(lsbVal, "%*s %lg", &lsb);
    // A value of zero means the string conversion failed.  Report this as an
    // error.
    if (lsb == 0.0) {
      std::ostringstream buff;
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "String to double conversion failed.  Possible malformed data in "
        "PHX_GX1.h register definitions.",
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    return lsb;
  }

**/
  double getILsbWeightFrArr(const double & iRange)
  {
    double lsb;
    if (iRange <= IRANGE_2uA)
      lsb = PMU_ADC_ADC_LSB_arr[1];
    else if (iRange <= IRANGE_20uA)
        lsb = PMU_ADC_ADC_LSB_arr[2];
    else if (iRange <= IRANGE_200uA)
        lsb = PMU_ADC_ADC_LSB_arr[3];
    else if (iRange <= IRANGE_2mA)
        lsb = PMU_ADC_ADC_LSB_arr[4];
    else
         lsb = PMU_ADC_ADC_LSB_arr[5];
    return lsb;
  }


  double getFILsbWeightFrArr(const double & range)
  {
    double lsb;
    if (range <= IRANGE_200uA)
      lsb = PMU_FI_REF_VAL_LSB_arr[0];  // 6.25 e-9
    else if (range <= IRANGE_2mA)
      lsb = PMU_FI_REF_VAL_LSB_arr[1]; // 62.5 e-9
    else //  (range <= IRANGE_50mA)
      lsb = PMU_FI_REF_VAL_LSB_arr[2]; // 1.563e-6
    return lsb;
  }

  enum  {BitIRANGE_2uA = 1,BitIRANGE_20uA = 2,BitIRANGE_200uA = 4,
    BitIRANGE_2mA = 8, BitIRANGE_50mA = 16 };

  unsigned int getFIMIRangeSelBit(const double & iRange)
  {
    unsigned int iRangeSel(BitIRANGE_50mA);
    if (iRange <= IRANGE_2uA)
      iRangeSel = BitIRANGE_2uA;
    else if (iRange <= IRANGE_20uA)
      iRangeSel = BitIRANGE_20uA;
    else if (iRange <= IRANGE_200uA)
      iRangeSel = BitIRANGE_200uA;
    else if (iRange <= IRANGE_2mA)
      iRangeSel = BitIRANGE_2mA;
    else if (iRange <= IRANGE_50mA)
      iRangeSel = BitIRANGE_50mA;
    return iRangeSel;
  }

  double getIClampFromIRange(double iRange)
  {
    double iClamp(0.0);
    if (iRange <= IRANGE_2uA)
      iClamp = ICLAMP_2uA;
    else if (iRange <= IRANGE_20uA)
      iClamp = ICLAMP_20uA;
    else if (iRange <= IRANGE_200uA)
      iClamp = ICLAMP_200uA;
    else if (iRange <= IRANGE_2mA)
      iClamp = ICLAMP_2mA;
    else if (iRange <= IRANGE_50mA)
      iClamp = ICLAMP_50mA; 
    return iClamp;
  }

  unsigned int getCompensation(VI_COMPENSATION_TYPE compType, VI_FORCE_TYPE forceType, VI_CONNECT_PATH connectPath, double vStep,
              unsigned int iRangeBit, double & settlingTime )
  {
    GX1_CompSetting compSetting;
    GX1_Compensation *pComp = GX1_Compensation::getInstance();
    if (forceType == VI_FORCE_V)
      pComp->getFVSettlingTime(compType, vStep, iRangeBit, compSetting);
    else // VI_FORCE_I
      pComp->getFISettlingTime(compType, iRangeBit, compSetting);
    if (connectPath == VI_TO_DUT) {
      if (settlingTime < compSetting.second)
        settlingTime = compSetting.second;
    }
    return compSetting.first;  // CLoad value,for reg PMU_IRNG field COMPC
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

  bool waitForMeasure2(
    Core::HWContext &hwc,
    const utl_PinSRec& pin,
    double const & timeoutPerPin)
  {
    bool timeoutStatus(false);
    Core::Resource rsrc(pin.GetTesterBusResourceItem());

    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource().getFirstResourceItem());

    Core::HwStatus::ItemPtr adcBusy(reg.getStatusItem("ADC_BUSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 1 sec timeout.
    if (!hwc.isSimMode())
      adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear),(int)(timeoutPerPin * 1e6));
    reg.waitForTag(adcTag);
    if (adcBusy->isSet()) {
      if (!hwc.isSimMode())
        timeoutStatus = true;
      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
    } else {
      if (!(reg.read(PMU_ADC) & PMU_ADC_TRIGGERED)) {
        if (!hwc.isSimMode())
          timeoutStatus = true;
        reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
      }
    }

    return timeoutStatus;
  }

  bool waitForADCMeasure(Core::HWContext & hwc, Core::Register & reg, unsigned int timeout_us)
  {
    bool timeoutStatus(false);
    Core::HwStatus::ItemPtr adcBusy(reg.getStatusItem("ADC_BUSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
    if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), timeout_us);
    reg.waitForTag(adcTag);
    if (adcBusy->isSet()) {
       if (!hwc.isSimMode()){
         timeoutStatus = true;
         reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
         unsigned int rdData = reg.read(STATUS);
#ifdef DEBUG_PPMU_RW_REG
         std::cout << "--- TimeOut  adcTag waitForADCMeasure " << hex << rdData << dec << std::endl;
#endif
       }
    }
    return timeoutStatus;
  }

    //  gx1_ppmu is a plugin idriver.  It is loaded by our instrument ConfigDriver.
    //  This eliminates the "extern C get_<>_driver_instance() method.
    class Factory: public UTL_DRIVER_MANAGER::PluginFactory<GX1_PPMU_DRIVER>
    {
    public:
        Factory():
            UTL_DRIVER_MANAGER::PluginFactory<GX1_PPMU_DRIVER>(DRIVER_NAME) {
            propMgr = getPropertyManager();
        }
        ~Factory() {
        }
    };
    Factory myFac;  // Our load-time instantiator.  Replaces the extern C get_driver interface.

  //**********************************
  // Property Class Declarations
  //**********************************

  //////////////////////////////
  // Config/Connect Section
  //////////////////////////////

  class GX1_PPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };

  class GX1_PPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, IRANGE_50mA) {}
    void GetConstraints (double& min, double& max) const
    {
      min = -IRANGE_50mA;
      max = IRANGE_50mA;
    }
  };

  class GX1_PPMU_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
  {
  public:
    GX1_PPMU_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId , usageFlags , maxChannels, VI_CONFIG_CONTINUOUS)
    {
      AddConstraint(VI_CONFIG_PULSED); // no-opp: not supported but not fault
      AddConstraint(VI_CONFIG_CONTINUOUS);
    }
  };

  class GX1_PPMU_PR_SAVED_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
  {
  public:
      GX1_PPMU_PR_SAVED_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels):
        UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxChannels, VI_TO_DUT)
    {
    }
  };
  
  class GX1_PPMU_PR_SURETEST_SUPPORT: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
      GX1_PPMU_PR_SURETEST_SUPPORT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) { }
      bool Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const;
      void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);
  };

  class GX1_PPMU_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    GX1_PPMU_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class GX1_PPMU_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
  {
  public:
    GX1_PPMU_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxChannels, VI_DISCONNECTED)
    {
      AddConstraint(VI_TO_DUT);
      AddConstraint(VI_DISCONNECTED);
    }

  };

  class GX1_PPMU_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    GX1_PPMU_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL)
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE);
      AddConstraint(VI_MODE_VM);
    }
  };

  class GX1_PPMU_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    GX1_PPMU_PR_LS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxChannels, VI_MODE_LOCAL)
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE);
    }
  };

  class GX1_PPMU_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
  {
  public:
    GX1_PPMU_PR_SWITCH_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId, usageFlags, maxChannels, VI_SWITCH_HOT)
    {
      AddConstraint(VI_SWITCH_AUTO); // no-op: not supported but no fault
      AddConstraint(VI_SWITCH_HOT);
    }
    // no-op
    void Write (const utl_IPinML& pins, const VISwitchModeM1D& value) {}
  };

  class GX1_PPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>{
  public:
    GX1_PPMU_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , maxChannels, VI_GATE_ON)
    {
      AddConstraint(VI_GATE_ON);      // no-op: not support but no fault
      AddConstraint(VI_GATE_OFF_LOZ); // no-op: not support but no fault
    }
    // no-op
    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) {}
  };


  //////////////////////////////
  // Clamp/Force Section
  //////////////////////////////

  class GX1_PPMU_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, -DEFAULT_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = -MAX_ICLAMP;
      max = DEFAULT_CURRENT;
    }
    virtual void Get(const utl_IPinML& pins, FloatM1D& value);
  };

  class GX1_PPMU_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = DEFAULT_CURRENT;
      max = MAX_ICLAMP;
    }
    virtual void Get(const utl_IPinML& pins, FloatM1D& value);
  };

  class GX1_PPMU_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VCLAMP_NEG) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
    {
      utl_IPinMLIter pinItr;
      utl_IRWFloatM1DIter minItr(mini, pinItr);
      utl_IRWFloatM1DIter maxItr(maxi, pinItr);
      for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
        *minItr = MIN_VCLAMP_NEG;
        *maxItr = MAX_VCLAMP_NEG;
      }
    }
  };

  class GX1_PPMU_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VCLAMP_POS) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
    {
      utl_IPinMLIter pinItr;
      utl_IRWFloatM1DIter minItr(mini, pinItr);
      utl_IRWFloatM1DIter maxItr(maxi, pinItr);
      for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
        *minItr = MIN_VCLAMP_POS;
        *maxItr = MAX_VCLAMP_POS;
      }
    }
  };

  class GX1_PPMU_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_VFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VFORCE;
      max = MAX_VFORCE;
    }
  };

  class GX1_PPMU_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_IFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_CURRENT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = -MAX_FI_RANGE;
      max = MAX_FI_RANGE;
    }
  };

  class GX1_PPMU_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_VFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_VFORCE_RANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VFORCE_RANGE;
      max = MAX_VFORCE_RANGE;
    }
  };

  class GX1_PPMU_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_IFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxChannels,  MAX_FI_RANGE) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D &mini, FloatM1D &maxi) const
    {
      utl_IPinMLIter pinItr;
      utl_IRWFloatM1DIter minItr(mini, pinItr);
      utl_IRWFloatM1DIter maxItr(maxi, pinItr);
      for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
        *maxItr = MAX_FI_RANGE;// +Data_Tolerence;
        *minItr = MIN_FI_RANGE;// - Data_Tolerence;
      }
    }
  };

  class GX1_PPMU_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
  {
    public:
      GX1_PPMU_PR_FORCE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId, usageFlags, maxChannels, VI_FORCE_V)
      {
        AddConstraint(VI_FORCE_V);
        AddConstraint(VI_FORCE_I);
      }
  };

  //////////////////////////////
  // Measure Section
  //////////////////////////////

  class GX1_PPMU_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:
    GX1_PPMU_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write (const utl_IPinML& pins, const int& value) {}
  };

  class GX1_PPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_INVALID_MEASURE_VALUE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = -DBL_MAX;
      max = DBL_MAX;
    }
  };

  class GX1_PPMU_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
  {
  public:
    GX1_PPMU_PR_MEASURE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId, usageFlags, maxChannels, VI_MEASURE_I)
    {
      AddConstraint(VI_MEASURE_I);
      AddConstraint(VI_MEASURE_V);
    }
  };

  class GX1_PPMU_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, MAX_VMEAS_RANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VMEAS_RANGE;
      max = MAX_VMEAS_RANGE;
    }
  };

  class GX1_PPMU_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, MAX_MI_RANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_MI_RANGE;
      max = MAX_MI_RANGE;
    }
  };

  class GX1_PPMU_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
  {
  public:
    GX1_PPMU_PR_MEASURE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId, usageFlags, maxChannels, VI_MEASURE_AVERAGE)
    {
      AddConstraint(VI_MEASURE_AVERAGE);
      //AddConstraint(VI_MEASURE_SAMPLES);
    }
  };

  class GX1_PPMU_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
  {
  public:
    GX1_PPMU_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId, usageFlags, maxChannels, VI_FILTER_BYPASS)
    {
      AddConstraint(VI_FILTER_BYPASS);
      AddConstraint(VI_FILTER_LOW_PASS); // not supported but no fault
    }
  };

  class GX1_PPMU_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , maxChannels, DEFAULT_FILTER_FREQUENCY)  {}
  };

  class GX1_PPMU_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
  {
  public:
    GX1_PPMU_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId, usageFlags, MEASURE_PARALLEL)
    {
      AddConstraint(MEASURE_PARALLEL);
      AddConstraint(MEASURE_SERIAL);
    }
  };

  class GX1_PPMU_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, MEASURE_DELAY_MIN) {}
    // Measure Delay for multi-sample measurement is not supported for GX1_PPMU
    // shoud be returned 0 value
    void GetConstraints(double& min, double& max) const
    {
      min = MEASURE_DELAY_MIN;
      max = MEASURE_DELAY;
    }
  };

  class GX1_PPMU_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    GX1_PPMU_PR_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MEASURE_SAMPLES) {}
    void GetConstraints(unsigned int & min, unsigned int& max) const
    {
      min = MIN_MEASURE_SAMPLES;
      max = MAX_MEASURE_SAMPLES;
    }
  };

  class GX1_PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    GX1_PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_MEASURE_SAMPLES) {}
    void GetConstraints(unsigned int & min, unsigned int& max) const
    {
      min = MIN_MEASURE_SAMPLES;
      max = MAX_MEASURE_SAMPLES;
    }
  };


  class GX1_PPMU_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, 0.0)  {}

    void Read (const utl_IPinML& pins, FloatM1D& results);
  };

  class GX1_PPMU_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    GX1_PPMU_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxChannels, 0)  {}

    void Read(const utl_IPinML& pins, UnsignedM1D& results);
  };

  //////////////////////////////
  // Compensation Section
  //////////////////////////////

  class GX1_PPMU_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
  {
  public:
    GX1_PPMU_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    // no-op: not supported but no fault
    void Write(const utl_IPinML& pins, const int& value) {}
  };

  class GX1_PPMU_COMPENSATIONV_TYPE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
  {
  public:
    GX1_PPMU_COMPENSATIONV_TYPE(VI_PR propertyID, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels) :
    UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE> (propertyID, usageFlags, maxChannels, VI_COMP_MIN_SETTLING_TIME)
    {
      AddConstraint(VI_COMP_MIN_SETTLING_TIME);
      AddConstraint(VI_COMP_MIN_OVERSHOOT);
    }
  };

  class GX1_PPMU_COMPENSATIONV_CLOAD: public UTL_PROPERTY_FLOAT_PM1D
  // This property is a noop but caching the user value.
  {
  public:
    GX1_PPMU_COMPENSATIONV_CLOAD ( VI_PR propertyID, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels ):
          UTL_PROPERTY_FLOAT_PM1D (propertyID, usageFlags, maxChannels, 0) {}
      void GetConstraints (double& min, double& max) const
      {min = 0; max = DBL_MAX; }
  };



  //////////////////////////////
  // Misc Section
  //////////////////////////////

  class GX1_PPMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    GX1_PPMU_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, DEFAULT_TIMEOUT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_TIMEOUT;
      max = MAX_TIMEOUT;
    }
  };

  class GX1_PPMU_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    GX1_PPMU_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value);

  };

  class GX1_PPMU_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    GX1_PPMU_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxChannels, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value);
  };

  // ReadAlarms extended with an AlarmToClear mask and as a result
  // *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
  // SPR_150609 - Osprey: Transient Detection
  class GX1_PPMU_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    GX1_PPMU_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags ) {}

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  };

  class GX1_PPMU_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    GX1_PPMU_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxChannels, DEFAULT_DUTY_CYCLE_CREDIT) {}

    void Read(const utl_IPinML& pins, FloatM1D& value);
  };

  class GX1_PPMU_PR_VRAIL_MAX : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    GX1_PPMU_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MAX_VFORCE_RANGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VFORCE_RANGE;
      max = MAX_VFORCE_RANGE;
    }
  };

  class GX1_PPMU_PR_VRAIL_MIN : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    GX1_PPMU_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxChannels, MIN_VFORCE_RANGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VFORCE_RANGE;
      max = MAX_VFORCE_RANGE;
    }
  };

  class GX1_PPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    GX1_PPMU_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class GX1_PPMU_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
  {
  public:
    GX1_PPMU_PR_ACCURACY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (propertyId, usageFlags, maxChannels, VI_ACCURACY_HIGH)
    {
      AddConstraint(VI_ACCURACY_HIGH);
      AddConstraint(VI_ACCURACY_LOW); // not support but no fault
    }
    void Write (const utl_IPinML& pins, const VIAccuracyM1D& value) {}
  };

  class GX1_PPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    GX1_PPMU_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    void Write (const utl_IPinML& pins, const int& value);

  private:
    void setInit(const utl_PinSRec& pin);
  };


  //-------------------------------------------------------------------------------
  // GX1_PR_CONNECT_STATE_ABUS
  //-------------------------------------------------------------------------------
  class GX1_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
  {
    public:

      // constructor
      GX1_PR_CONNECT_STATE_ABUS(VI_PR property_id, UTL_PROPERTY_DESCRIPTION description, int maxResources) :
        UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, description, maxResources, CONNECT_OFF)
      {
        // add valid connection paths: ABUS,
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
      }
  };




  //**********************************
  // Caching Variable Declarations
  //**********************************

  // Config/Connect
  static GX1_PPMU_PR_CONFIG_V*              PrConfigV                   = NULL;
  static GX1_PPMU_PR_CONFIG_I*              PrConfigI                   = NULL;
  static GX1_PPMU_PR_CONFIG_MODE*           PrConfigMode                = NULL;
  static GX1_PPMU_PR_CONNECT_PATH*          PrConnectPath               = NULL;
  static GX1_PPMU_PR_HS_CONNECT_MODE*       PrHsConnectMode             = NULL;
  static GX1_PPMU_PR_SAVED_CONNECT_PATH*    PrSavedConnectPath          = NULL;
  static GX1_PPMU_PR_LS_CONNECT_MODE*       PrLsConnectMode             = NULL;
  static GX1_PPMU_PR_SWITCH_MODE*           PrSwitchMode                = NULL;
  static GX1_PPMU_PR_GATE_STATE*            PrGateState                 = NULL;

  // Clamp/Force
  static GX1_PPMU_PR_ICLAMP_MIN*            PrIClampMin                 = NULL;
  static GX1_PPMU_PR_ICLAMP_MAX*            PrIClampMax                 = NULL;
  static GX1_PPMU_PR_VCLAMP_MIN*            PrVClampMin                 = NULL;
  static GX1_PPMU_PR_VCLAMP_MAX*            PrVClampMax                 = NULL;
  static GX1_PPMU_PR_VFORCE*                PrVForce                    = NULL;
  static GX1_PPMU_PR_VFORCE_RANGE*          PrVForceRange               = NULL;
  static GX1_PPMU_PR_IFORCE*                PrIForce                    = NULL;
  static GX1_PPMU_PR_IFORCE_RANGE*          PrIForceRange               = NULL;
  static GX1_PPMU_PR_FORCE_TYPE*            PrForceType                 = NULL;
  // Measure
  static GX1_PPMU_PR_INVALID_MEASURE_VALUE* PrMeasureInvalid            = NULL;
  static GX1_PPMU_PR_MEASURE_TYPE*          PrMeasureType               = NULL;
  static GX1_PPMU_PR_MEASURE_VRANGE*        PrMeasureVRange             = NULL;
  static GX1_PPMU_PR_MEASURE_IRANGE*        PrMeasureIRange             = NULL;
  static GX1_PPMU_PR_MEASURE_MODE*          PrMeasureMode               = NULL;
  static GX1_PPMU_PR_MEASURE_SAMPLES*       PrMeasureSamples            = NULL;
  static GX1_PPMU_PR_MEASURE_DELAY*         PrMeasureDelay              = NULL;
  static GX1_PPMU_PR_MEASURE_METHOD*        PrMeasureMethod             = NULL;
  static GX1_PPMU_PR_MEASURE_FILTER_TYPE*   PrMeasureFilterType         = NULL;
  static GX1_PPMU_PR_MEASURE_FILTER_FREQUENCY* PrMeasureFilterFreq      = NULL;
  static GX1_PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT* PRMeasureSamplesAverageCount = NULL;

  //Compensation
  static GX1_PPMU_COMPENSATIONV_TYPE*       PrCompVType                 = NULL;
  static GX1_PPMU_COMPENSATIONV_CLOAD*      PrCompVCLoad                = NULL;

  // Misc
  static GX1_PPMU_PR_TIMEOUT*               PrTimeout                   = NULL;
  static GX1_PPMU_PR_VRAIL_MAX*             PrRailMax                   = NULL;
  static GX1_PPMU_PR_VRAIL_MIN*             PrRailMin                   = NULL;
  static GX1_PPMU_PR_ACCURACY*              PrAccuracy                  = NULL;

  static GX1_PR_CONNECT_STATE_ABUS* PrConnectStateABUS = NULL;


  static double convertToFloatVal18(unsigned int hex, double lsb)
  {
      if (hex & 0x20000) // negative value
        hex |= (~PMU_ADC_ADC);
      else
        hex &= PMU_ADC_ADC;
      return (signed int) hex * lsb;
  }
/*
  double getVClampHi(Core::Register &reg)
  {
    double clampV;
    unsigned int clamp = (reg.read(PMU_VCH_REF) & PMU_VCH_REF_VAL);
    clampV = clamp * PMU_VCH_REF_VAL_LSB;
    return clampV;
  }

  double getVClampLo(Core::Register &reg)
  {
    double clampV;
    unsigned int clamp = (reg.read(PMU_VCL_REF) & PMU_VCL_REF_VAL);
    clampV = clamp * PMU_VCL_REF_VAL_LSB;
    return clampV;
  }
*/

  void setVClampHi(Core::Register &reg, double clampV)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setVClampHi\n";
#endif
    double half_offset = (clampV < 0) ? -0.5 : 0.5;
    unsigned int clamp = (static_cast<unsigned int>(static_cast<int>(clampV/PMU_VCH_REF_VAL_LSB + half_offset))) & PMU_VCH_REF_VAL;
    reg.write(PMU_VCH_REF, clamp);
  }

  void setVClampLo(Core::Register &reg, double clampV)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setVClampLo\n";
#endif
    double half_offset = (clampV < 0) ? -0.5 : 0.5;
    unsigned int clamp = (static_cast<unsigned int>(static_cast<int>(clampV/PMU_VCL_REF_VAL_LSB + half_offset))) & PMU_VCL_REF_VAL;
    reg.write(PMU_VCL_REF, clamp);
  }

  // set measure samples
  void setADCMeasureSamples(Core::Register &reg, unsigned int measSamples)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setADCMeasureSamples\n";
#endif

    reg.write(PMU_ADC_CSR,
             (PMU_ADC_CSR_SMPL_WE | ((measSamples - DEFAULT_MEASURE_SAMPLES) << PMU_ADC_CSR_SMPL_OFFSET)));
  }


  void setCLoad(Core::Register &reg,unsigned int compCload)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setCLoad\n";
#endif
    reg.write(TG_PMU_IRNG, TG_PMU_IRNG_COMP_WE | compCload);
  }


  void setFIFVMode(Core::Register &reg,VI_FORCE_TYPE forceType)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setFIFVMode\n";
#endif

    if (forceType == VI_FORCE_I) {
      reg.write(TG_PMU_CFG, TG_PMU_CFG_FI_FV_WE | TG_PMU_CFG_FI_FV); // FI(1))
    }
    else {
      reg.write(TG_PMU_CFG, TG_PMU_CFG_FI_FV_WE);// FV(0)
    }
  }

  void setMIMVMode(Core::Register &reg,VI_MEASURE_TYPE measType)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setMIMVMode\n";
#endif

    if (measType == VI_MEASURE_I) {
      reg.write(PMU_CFGN, PMU_CFGN_MI_MV_WE | PMU_CFGN_MI_MV) ; // MI(1)
    }
    else { //measure Voltage
      reg.write(PMU_CFGN, PMU_CFGN_MI_MV_WE) ; // MV(0)
    }
  }

  // For MV, CHAN_BUS needs to be set to 0x0101 (by writing 0x8181)  (for MI, set to 0x 0303)
  void setADCMuxConnection(Core::Register &reg,VI_MEASURE_TYPE measType)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setADCMuxConnection\n";
#endif
    if (measType == VI_MEASURE_I) {
      // Select PMU(0) ,ADD_MH connect to MI Output, ADD_ML connect to 2.5V referenc
      reg.write(PE::CHAN_BUS, 0x8383);
    }
    else if (measType == VI_MEASURE_V) {
      // Select PMU(0) ,ADD_MH connect to DUT(1), ADD_ML connect to DGS(1)
      reg.write(PE::CHAN_BUS, 0x8181);
    }
    else { //Disconnect ADC Mux from PMU
      reg.write(PE::CHAN_BUS, 0x8080);
    }
  }

  // set bits for force/measure current range
  void setFIMIRange(Core::Register &reg, const double & actualMeasRange, bool preTag = true, bool postTag = true)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setFIMIRange\n";
#endif
    // Get the level's busy status item for the current register/resource
    Core::HwStatus::ItemPtr iLvlBusy(reg.getStatusItem("LEVEL_BUSY"));
    if (preTag == true) {
      // Clear the queue before changing the currernt range
      Core::HwStatus::TagPtr tagPreRangeChange = reg.getTag(0);
      tagPreRangeChange->append(Core::HwStatus::Event(iLvlBusy, Core::HwStatus::IsClear), 8000); // 8 msec timeout
      reg.waitForTag(tagPreRangeChange);
    }
    // Change the currrent range
    reg.write(TG_PMU_IRNG, TG_PMU_IRNG_RNG_WE | getFIMIRangeSelBit(actualMeasRange));
    if (postTag == true) {
      // Clear the queue after changing the currernt range
      Core::HwStatus::TagPtr tagPostRangeChange = reg.getTag(0);
      tagPostRangeChange->append(Core::HwStatus::Event(iLvlBusy, Core::HwStatus::IsClear), 8000); // 8 msec timeout
      reg.waitForTag(tagPostRangeChange);
    }
  }

  const double voltageOffsetForZero = -1.4;

  void forceVoltage( Core::Register& reg,  const double & vForce)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "forceVoltage\n";
#endif

    reg.write(PMU_FV_REF, (static_cast<unsigned int>(static_cast<int>((vForce - voltageOffsetForZero)/PMU_FV_REF_VAL_LSB + 0.5))) & PMU_FV_REF_VAL);
  }

  void forceCurrent( Core::Register& reg, const double & force,const double & range)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "forceCurrent\n";
#endif
    double const & rangeLsb(getFILsbWeightFrArr(range));
    reg.write(PMU_FI_REF, (static_cast<unsigned int>(static_cast<int>(force/rangeLsb + 0.5))) & PMU_FI_REF_VAL);
  }

  void pmuDisconnect(Core::Register &reg)
  {
    reg.write(TG_PMU_CFG,
      TG_PMU_CFG_CONNECT_WE |
      TG_PMU_CFG_FB_WE |
      TG_PMU_CFG_LOOP_WE |
      TG_PMU_CFG_REMOTE_WE);
    setFIFVMode(reg, VI_FORCE_V);
    reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE); //PMU Disconnect
  }

  void pmuConnect(
    Core::Register &reg,
    bool isSpearRevABorC,
    VI_FORCE_TYPE forceType,
    double iRange,
    bool remMode)
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "pmuConnect\n";
#endif

    // Get the level's busy status item for the current register and re-use it
    Core::HwStatus::ItemPtr iLvlBusy(reg.getStatusItem("LEVEL_BUSY"));

    // 1. Enable PMU and disconnect from the DUT before sequencing
    reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE);

    if (forceType == VI_FORCE_V) { // force voltage case

      // 2A. Set tight loop feedback
      reg.write(TG_PMU_CFG,
        TG_PMU_CFG_CONNECT_WE |
        TG_PMU_CFG_FB_WE |
        TG_PMU_CFG_LOOP_WE |
        TG_PMU_CFG_REMOTE_WE);

      if (isSpearRevABorC) {
        // 2A-2. Beta/Gamma: If irange <= 200uA, disable the both high and low voltage clamps;
        //       otherwise, enable both high and low voltage clamps.
        unsigned int iRangeBit = getFIMIRangeSelBit(iRange);
        if (iRangeBit <= BitIRANGE_200uA) {
          reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE | PE::PMU_FI_VCL_CLL_DIS);
          reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE | PE::PMU_FI_VCH_CLH_DIS);
        } else {
          reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE);
          reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE);
        }
      }

      // 3A. connect PMU to DUT to start sequencing the connection
      reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE | DUT_CONNECT_PMU_CON);

      Core::HwStatus::TagPtr tag = reg.getTag(0);
      tag->append(Core::HwStatus::Event(iLvlBusy, Core::HwStatus::IsClear), 8000); // 8 msec timeout
      reg.waitForTag(tag);

      // 4A. Connect the output stage fet
      reg.write(TG_PMU_CFG, TG_PMU_CFG_CONNECT_WE | TG_PMU_CFG_CONNECT);

      // 5A. Clear tight loop and restore remote sense
      reg.waitForTag(reg.getTag(0));
      reg.write(TG_PMU_CFG, TG_PMU_CFG_LOOP_WE | TG_PMU_CFG_LOOP);
      reg.waitForTag(reg.getTag(0));
      reg.write(TG_PMU_CFG, TG_PMU_CFG_REMOTE_WE  | (remMode ? TG_PMU_CFG_REMOTE : 0));

      // 6A.  FB main contributor to glitch on connect.  Effect reduced with some delay after closing connect FET switch.
      reg.waitForTag(reg.getTag(0));
      reg.write(TG_PMU_CFG, TG_PMU_CFG_FB_WE  | TG_PMU_CFG_FB);

    } else { // force current case

      // 2B. limiting the current by setting small current measure range (2uA)
      if (iRange >= IRANGE_2uA)
        setFIMIRange(reg, IRANGE_2uA);

      // 3B. force 0V and go the force V mode
      forceVoltage(reg, 0.0);
      setFIFVMode(reg, VI_FORCE_V);

      // 4B. Set tight loop feedback
      reg.write(TG_PMU_CFG,
        TG_PMU_CFG_CONNECT_WE |
        TG_PMU_CFG_FB_WE |
        TG_PMU_CFG_LOOP_WE |
        TG_PMU_CFG_REMOTE_WE);

      if (isSpearRevABorC) {
        // 4B-2. Beta/Gamma: Disable both high and low voltage clamps
        reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE | PE::PMU_FI_VCL_CLL_DIS);
        reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE | PE::PMU_FI_VCH_CLH_DIS);
      }

      // 5B. connect PMU to DUT
      reg.write(DUT_CONNECT, DUT_CONNECT_PMU_CON_WE | DUT_CONNECT_PMU_CON);

      Core::HwStatus::TagPtr tag = reg.getTag(0);
      tag->append(Core::HwStatus::Event(iLvlBusy, Core::HwStatus::IsClear), 8000); // 8 msec timeout
      reg.waitForTag(tag);

      // 6B. Connect the output stage fet
      reg.write(TG_PMU_CFG, TG_PMU_CFG_CONNECT_WE | TG_PMU_CFG_CONNECT);
      // 7B. Clear tight loop and restore remote sense
      reg.waitForTag(reg.getTag(0));
      reg.write(TG_PMU_CFG, TG_PMU_CFG_LOOP_WE | TG_PMU_CFG_LOOP);
      reg.waitForTag(reg.getTag(0));
      reg.write(TG_PMU_CFG, TG_PMU_CFG_REMOTE_WE  | (remMode ? TG_PMU_CFG_REMOTE : 0));

      // 8B.  FB main contributor to glitch on connect.  Effect reduced with some delay after closing connect FET switch.
      reg.waitForTag(reg.getTag(0));
      reg.write(TG_PMU_CFG, TG_PMU_CFG_FB_WE  | TG_PMU_CFG_FB);

      // 9B. Set force mode to I and restore the iForce
      setFIFVMode(reg, VI_FORCE_I);
      // 10B. Restore iForce value in steps
      if (iRange >= IRANGE_20uA) {
        setFIMIRange(reg, IRANGE_20uA);
        reg.waitForTag(reg.getTag(0));
      }
      if (iRange >= IRANGE_200uA) {
        setFIMIRange(reg, IRANGE_200uA);
        reg.waitForTag(reg.getTag(0));
      }

      if (isSpearRevABorC) {
        // 10B-2. Beta/Gamma: Enable only high voltage clamp. Leave low voltage clamp disabled
        reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE);
      }

      if (iRange > IRANGE_2mA) {
        setFIMIRange(reg, IRANGE_2mA);
        reg.waitForTag(reg.getTag(0));
      }
      setFIMIRange(reg, iRange); // retore the iforce range
    }
  }

  void setDUTSafeModeForRemoteSenseOddRsrc()
  {
#ifdef DEBUG_PPMU_RW_REG
    cout << "setDUTSafeModeForRemoteSenseOddRsrc\n";
#endif
    if (!remoteSenseOddRsrcForDutSafeAtEOT.empty()) {
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::Register &reg(hwc.getRegister());
      for (LTXC::Core::SegmentRsrcIter segItr(remoteSenseOddRsrcForDutSafeAtEOT); !segItr.atEnd(); ++segItr) {
        reg.setResource(*segItr);
        reg.write(DUT_CONNECT, DUT_CONNECT_SAFE_EN_WE | DUT_CONNECT_SAFE_EN); // Enable DUT Safe for odd / sense resources
      }
      remoteSenseOddRsrcForDutSafeAtEOT.clear();  // Clear the resource mask
    }
  }

  template<class T>
  T makeValueWithUnit(const T& value, StringS unitS)
  {    
    T retValue(value);
    retValue.SetUnitsIfUndefined(unitS);
    return retValue;
  }
  
  FloatS makeValueWithUnit(double value, StringS unitS)
  {
    FloatS valueS(value);
     valueS.SetUnitsIfUndefined(unitS);
    return valueS;
  }
} // end of namespace


//-------------------------------------------------------------------------------
//  GX1_PR_ABUS_CONNECT_QUERY
//-------------------------------------------------------------------------------

class GX1_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_PR_ABUS_CONNECT_QUERY ():
        UTL_PROPERTY_STRUCT_PINML(VI_PR_ABUS_CONNECT_QUERY,UTL_PROPERTY_READ_ONLY)
        {}

    void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
};


void GX1_PR_ABUS_CONNECT_QUERY::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
    utl_IPinMLIter   piter;

    UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        int instance           = (*piter).GetInstance();
        unsigned int channel   = (*piter).GetBoardChannel();
        unsigned int slot      = (*piter).GetBoardSlot();
        SITE site              = (*piter).GetSite();
        unsigned int pin_index = (*piter).GetPinIndex();

        if (SYS_PATH_INSTRUMENT == query.Path)
        {
            if ( SYS_VI_MODE_LOCAL == query.Mode )
            {
                query.ConnectionNum[site][pin_index] = 1;
                query.ConnectionPoints[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
            }
            else
            {
                UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid CALBUS Connect Mode Specified",
                                NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return;
            }
        }
        else
        {
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid CALBUS Connect Path Specified",
                            NO_SITES, UTL_VOID, __FILE__, __LINE__);
            return;
        }
    }

    return;
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP
//  Connect/Disconnect PPMU to board internal CALBUS and to tester calbus
////////////////////////////////////////////////////////////////////////////////

class GX1_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_PR_ABUS_CONNECT_SETUP () :
            UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_SETUP,UTL_PROPERTY_WRITE_ONLY)
        {}
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
};

bool GX1_PR_ABUS_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

    if ( SYS_VI_MODE_LOCAL == setup.Mode)
    {
      // valid mode for GX1
      return true;
    }

    return false;
}


void GX1_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
    int              num_pins = pins.GetNumPins();
    utl_IPinMLIter   piter;

    SITE             site;
    int              instance  = 0;
    int              pin_index = 0;
    unsigned int     channel   = 0;
    unsigned int     slot      = 0;
    unsigned int     points    = 0;


#ifdef TRACE_GX1
    const char *     ctype;    // used for debug messages
#endif

    UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;

#ifdef TRACE_GX1
    printf( "TRACE[GX1] => _PR_ABUS_CONNECT_SETUP::Write");
    printf ("  %s %d pins  ", (setup.Task == UTL_ABUS_CONNECT_TASK) ? "Connect" : "Disconnect", num_pins);
    printf (" Path: 0x%x, Mode: 0x%x\n", (int)setup.Path, (int)setup.Mode);

    for (piter = pins.Begin(); !piter.End(); piter++)
    {
        instance = (*piter).GetInstance();
        channel = (*piter).GetBoardChannel();
        slot = (*piter).GetBoardSlot();
        pin_index = (*piter).GetPinIndex();
        site = (*piter).GetSite();
        printf ("TRACE[GX1] => ConnectionID[Site %d][%d] = %d  instance = %d, channel = %d, slot = %d\n",site, pin_index,
                setup.ConnectionID[site][pin_index], instance, channel, slot);
    }
#endif

    if ( SYS_PATH_INSTRUMENT == setup.Path )
    {
        if (setup.Task == UTL_ABUS_CONNECT_TASK)
        {
            GX_PpmuHwAccess().connectCalBusToBackplane(pins,true);
            GX_PpmuHwAccess().connectPpmuToPeCalBusFH(pins,true);
            GX_PpmuHwAccess().connectCalBusHfToCalResistor(pins,true);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance  = (*piter).GetInstance();
                PrConnectStateABUS->SetCache(instance, CONNECT_ON);
            }
        }
        else  //UTL_ABUS_DISCONNECT_TASK
        {
            GX_PpmuHwAccess().connectCalBusToBackplane(pins,false);
            GX_PpmuHwAccess().connectPpmuToPeCalBusFH(pins,false);
            GX_PpmuHwAccess().connectCalBusHfToCalResistor(pins,false);
            for (piter = pins.Begin(); !piter.End(); piter++)
            {
                instance  = (*piter).GetInstance();
                PrConnectStateABUS->SetCache(instance, CONNECT_OFF);
            }
        }
    }
}

//
//
//  Classes with Criteria
//
//

/*******************************************************
*****            Config/Connect Section             ****
*******************************************************/


class GX1_PPMU_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:
    GX1_PPMU_PR_CONNECT_SETUP(
      VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
      UTL_PROPERTY *prConnectPath, UTL_PROPERTY *prHsConnectMode,
      UTL_PROPERTY *prForceType, UTL_PROPERTY *prCompVType,
      UTL_PROPERTY *prMeasureIRange, UTL_PROPERTY *prIForceRange);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    enum CRITERIA_ID
    {
      CRITERIA_ID_CONNECT_PATH,
      CRITERIA_ID_CONNECT_MODE,
      CRITERIA_ID_FORCE_TYPE,
      CRITERIA_ID_COMPENSATION_TYPE,
      CRITERIA_ID_MEASURE_IRANGE,
      CRITERIA_ID_FORCE_IRANGE,
    };
    UTL_SERIALIZE_CRITERIA m_Criteria;
};


bool GX1_PPMU_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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


void GX1_PPMU_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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


static GX1_PPMU_PR_CONNECT_SETUP*         PrConnectSetup              = NULL;

bool GX1_PPMU_PR_SURETEST_SUPPORT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
            //case UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK :
        break;
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
            //     case UTL_VI_RESTORE_SAVED_STATE_TASK :

        break;
        default:
        {
            std::ostringstream s;
            s << "GX1" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return false;
    }
    return true;
}

void GX1_PPMU_PR_SURETEST_SUPPORT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
        //case UTL_VI_CONNECT_VM_IF_DISCONNECTED_N_SAVE_STATE_TASK:
        { 
            const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT&) value);
            
            Core::Resource disconnectedRsrcs;
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                int instance = pinIter->GetInstance();
                if (PrConnectPath->GetCache(instance) == VI_DISCONNECTED)
                {
                    PrSavedConnectPath->SetCache(instance, VI_DISCONNECTED);
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
                }
                else
                    PrSavedConnectPath->SetCache(instance, VI_TO_DUT);
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                PrConnectSetup->Write(disconnectedPins, UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK, EnumM1D<VI_CONNECT_PATH>(numPins, VI_TO_DUT), EnumM1D<VI_CONNECT_MODE>(numPins, VI_MODE_VM), UTL_VOID));
            }
        }
        break;
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
 //       case UTL_VI_RESTORE_SAVED_STATE_TASK:
        {
            Core::Resource disconnectedRsrcs;
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                if (PrSavedConnectPath->GetCache(pinIter->GetInstance()) == VI_DISCONNECTED)
                    disconnectedRsrcs += pinIter->GetTesterBusResourceItem();
            }
            if (disconnectedRsrcs.any())
            {
                utl_IPinML disconnectedPins = pins;
                disconnectedPins.FilterToTesterBusRsrc(disconnectedRsrcs);
                int numPins = disconnectedPins.GetNumPins();
                PrConnectSetup->Write(disconnectedPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, EnumM1D<VI_CONNECT_PATH>(numPins, VI_DISCONNECTED), EnumM1D<VI_CONNECT_MODE>(numPins, VI_MODE_LOCAL), UTL_VOID, false));
            }
        }
        break;
        default: break;    
    }
}



GX1_PPMU_PR_CONNECT_SETUP::GX1_PPMU_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                                     UTL_PROPERTY *prConnectPath, UTL_PROPERTY *prHsConnectMode,
                                                     UTL_PROPERTY *prForceType, UTL_PROPERTY *prCompVType,
                                                     UTL_PROPERTY *prMeasureIRange, UTL_PROPERTY *prIForceRange) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  m_Criteria.AddInt   (CRITERIA_ID_CONNECT_PATH,      UTL_CRITERION_SCALAR, prConnectPath);
  m_Criteria.AddInt   (CRITERIA_ID_CONNECT_MODE,      UTL_CRITERION_SCALAR, prHsConnectMode);
  m_Criteria.AddInt   (CRITERIA_ID_FORCE_TYPE,        UTL_CRITERION_SCALAR, prForceType);
  m_Criteria.AddInt   (CRITERIA_ID_COMPENSATION_TYPE, UTL_CRITERION_SCALAR, prCompVType);
  m_Criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE,    UTL_CRITERION_SCALAR, prMeasureIRange);
  m_Criteria.AddDouble(CRITERIA_ID_FORCE_IRANGE,      UTL_CRITERION_SCALAR, prIForceRange);
}

bool GX1_PPMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
    // check if connect is VI_MODE_REMOTE, allow only even pins to set to this mode
    if (st.HSMode.GetDataConfig() == SV_SCALAR_S) {
      VI_CONNECT_MODE hsMode = static_cast<VI_CONNECT_MODE>(st.HSMode.GetScalarValue());
      if (hsMode == VI_MODE_REMOTE) {
        for (utl_IPinMLIter pinIter (pins.Begin()); !pinIter.End(); ++pinIter) {
          const Core::ResourceItem &rItem(pinIter->GetTesterBusResourceItem());
          int chNum =rItem.getInstrRelativeId();
          if ( (chNum & 0x1) ) {// is Odd pin
            UTL_ReportError(
               UTL_ERR_INVALID_PARAMETER,
              "Odd pin is not allowed to set to VI_MODE_REMOTE mode",
              *pinIter,                      // pin/site info
              propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE),
              __FILE__,
              __LINE__);
            return false;
          }
        }
      }
    }
    else {
      utl_IPinMLIter pinIter;
      utl_IREnumM1DIter   viConnectModeIter (st.HSMode, pinIter);
      for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        const Core::ResourceItem &rItem(pinIter->GetTesterBusResourceItem());
        int chNum =rItem.getInstrRelativeId();
        if ( (chNum & 0x1) && ((VI_CONNECT_MODE)*viConnectModeIter == VI_MODE_REMOTE) ) {
          UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Odd pin is not allowed to set to VI_MODE_REMOTE mode",
              *pinIter,                      // pin/site info
              propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE),
              __FILE__,
              __LINE__);
           return false;
        }
      }
    }
    break;
  case UTL_VI_CONNECT_DZ_TASK:
    if (!propMgr->ValidateProperty(VI_PR_LS_CONNECT_MODE, pins, st.LSMode))
      return false;
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Unsupported Task (VI.Connect, VI.Disconnect or VI.ConnectDZ) for GX1",
        *propMgr->GetCurrentPins(), NO_SITES, "Property", GetName(), "Task", IntS(st.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void GX1_PPMU_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  utl_IPinMLIter pinItr;
#ifdef TRACER_ON
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);  
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark(" GX1_PPMU_PR_CONNECT_SETUP::Write() begin");
#endif
  UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
  double settlingTime = 0.0;
  switch (val.Task) {
   
    case UTL_VI_DISCONNECT_TASK:
    {
      const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
#ifdef TRACER_ON       
      rbus.tracerMark(" GX1_PPMU_PR_CONNECT_SETUP::Write() DISCONNECT task begin");
#endif      
      for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        Core::HWContext::ResourcePusher pushit(hwc, *sItr);
        Core::Register &reg(hwc.getRegister());
        reg.setResource(*sItr);
        pmuDisconnect(reg);
      }
      // Need to update the cache AFTER a successful write to the hw
      PrConnectPath->SetCache( pins, EnumM1D<VI_CONNECT_PATH>( pins.GetNumPins(), VI_DISCONNECTED ) );
      PrHsConnectMode->SetCache( pins, EnumM1D<VI_CONNECT_MODE>( pins.GetNumPins(), VI_MODE_LOCAL ) );
      break;
    }
    case UTL_VI_CONNECT_TASK:
    {
      UTL_SERIALIZER serializer (pins, m_Criteria);
      serializer.SetInt (CRITERIA_ID_CONNECT_PATH, val.Path);
      serializer.SetInt (CRITERIA_ID_CONNECT_MODE, val.HSMode);
#ifdef TRACER_ON
      rbus.tracerMark(" GX1_PPMU_PR_CONNECT_SETUP::Write() CONNECT task begin");
#endif      

      UTL_SERIALIZER_PHX_ITER iter(serializer, true); // true = sync with the HW for each segment
      for (iter.Begin(UTL_SERIALIZER_ITER::MODE::ALL_GROUPS, false); !iter.End(); ++iter) {
        VI_CONNECT_PATH path = static_cast<VI_CONNECT_PATH> (iter.GetNewIntValue(CRITERIA_ID_CONNECT_PATH));
        VI_CONNECT_MODE hsMode = static_cast<VI_CONNECT_MODE> (iter.GetNewIntValue(CRITERIA_ID_CONNECT_MODE));
        VI_FORCE_TYPE forceType  = static_cast<VI_FORCE_TYPE> (iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE));
        VI_COMPENSATION_TYPE compType  = static_cast<VI_COMPENSATION_TYPE> (iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_TYPE));
        int const slot(iter.GetResource().getSlotId());
        // guarantee to have either GammaAndOld or OmegaAndNewer (but not both) on each segment
        bool const isSpearRevABorC(GX::GXDigitalSupport::IsSpearRevABorC(slot));
        double iRange;
        if (forceType == VI_FORCE_V)
          iRange= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE);
        else
          iRange = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_IRANGE);

        // Push resource into the context for access.
        Core::Register& reg = iter.GetRegister();

        // Per HW engr (Howard M.), place the odd sense resource in disconnect state, before placing even force resource in remote sense mode
        if (hsMode == VI_MODE_REMOTE) {
          // Need to program the odd sense resource 
          const Core::Resource remoteSenseRsrc(iter.GetResource());
          Cosmos::BitMask remoteSenseBitMask;
          remoteSenseRsrc.constructMask(remoteSenseBitMask);
          remoteSenseBitMask.shift(1); // Generate +1 bit mask
          unsigned int uid = remoteSenseRsrc.getRegisterBus().getUid();
          std::ostringstream dynResGrpName;
          dynResGrpName << "_dynRsrcUid_" << uid;
          const Core::ResourceId &remoteSenseOddRsrcId(Core::ResourceManager::Reference().createResourceGroup(dynResGrpName.str(), remoteSenseBitMask));
          Core::SitelessHwResource remoteSenseOddRsrc(remoteSenseOddRsrcId);
          remoteSenseOddRsrcForDutSafeAtEOT += remoteSenseOddRsrc;
          // Switch the resource to point to odd remote sense resources
          reg.setResource(remoteSenseOddRsrc);
          // Based on inputs from HW engineering following is done to Odd/Sense resource:input
          // - Disconnect the odd resource (Driver, PPMU, DutSafe mode)
          // - Set the odd resource to MV mode (for correct read back when user does MeasureVoltage)
          reg.write(DUT_CONNECT, DUT_CONNECT_DCL_CON_WE | DUT_CONNECT_SAFE_EN_WE); // DCL Disconnect, Disable the DUT Safe mode to HiZ mode
          setMIMVMode(reg, VI_MEASURE_V);
          setADCMuxConnection(reg, VI_MEASURE_V);
          pmuDisconnect(reg); // VI_MODE_VM is the same as disconnect
          // Update the property cache for odd/sense resources to reflect the disconnection
          utl_IPinMLIter pinIter;
          utl_IPinML ipins(iter.GetIPinML());
          for (pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
            int const inst((*pinIter).GetInstance());
            PrConnectPath->SetCache(inst+1, VI_DISCONNECTED);
            PrHsConnectMode->SetCache(inst+1, VI_MODE_VM);
            PrMeasureType->SetCache(inst+1, VI_MEASURE_V);
          }
          // Restore back the resource to point to remote sense resources
          reg.setResource(remoteSenseRsrc);
        }

        if (hsMode != VI_MODE_VM) {
          unsigned int iRangeBit = getFIMIRangeSelBit(iRange);
          unsigned int cloadComp = getCompensation(compType, forceType, path, 1.0 /*set vStep for full range*/, iRangeBit, settlingTime);
          setCLoad(reg,cloadComp);
        }
        if (path == VI_TO_DUT && (hsMode == VI_MODE_LOCAL || hsMode == VI_MODE_REMOTE))
          pmuConnect(reg, isSpearRevABorC, forceType, iRange, hsMode == VI_MODE_REMOTE);
        else if (hsMode == VI_MODE_VM || path == VI_DISCONNECTED)
          pmuDisconnect(reg); // VI_MODE_VM is the same as disconnect
      }
      utl_IPinMLIter pinIter;
      utl_IREnumM1DIter viConnectPathIter (val.Path, pinIter);
      utl_IREnumM1DIter viConnectModeIter (val.HSMode, pinIter);
      for (pinIter = pins.Begin(); !pinIter.End(); ++pinIter) {
        int const inst((*pinIter).GetInstance());
        PrConnectPath->SetCache(inst, *viConnectPathIter);
        PrHsConnectMode->SetCache(inst, *viConnectModeIter);
      }
      break;
    }
    case UTL_VI_CONNECT_DZ_TASK:
    {
      utl_IREnumM1DIter lsConnectModeItr(val.LSMode, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PrLsConnectMode->SetCache(inst, *lsConnectModeItr);
      }
      break;
    }
    default:
      break; // should never reach here thanks to Validate
  }
#ifdef TRACER_ON   
  rbus.tracerMark(" GX1_PPMU_PR_CONNECT_SETUP::Write() end");
#endif  
  // Queue a settling delay:
  if (settlingTime > 1e-9)
    DelayManager->QueueSystemDelay(settlingTime);

}

void GX1_PPMU_PR_ICLAMP_MIN::Get(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter valueItr(value, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    *valueItr = -(getIClampFromIRange(PrMeasureIRange->GetCache((*pinItr).GetInstance())));
  }
}

void GX1_PPMU_PR_ICLAMP_MAX::Get(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter valueItr(value, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    *valueItr = (getIClampFromIRange(PrMeasureIRange->GetCache((*pinItr).GetInstance())));
  }
}

// This property implements the force voltage setup
class GX1_PPMU_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:
  GX1_PPMU_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                           UTL_PROPERTY *prForceType, UTL_PROPERTY *prVForce,
                           UTL_PROPERTY *prMeasureIRange,
                           UTL_PROPERTY *prConnectPath, UTL_PROPERTY *prCompVType);

    // Validation against pins. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // This is the Do-It! method. This function may end up very long so please implement the separate
    // tasks (if too many or too long) in separate functions.
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  private:
    // Criteria IDs
    enum CRITERIA_ID
    {
      CRITERIA_ID_FORCE_TYPE,   // V or I
      CRITERIA_ID_FORCE_VALUE,
      CRITERIA_ID_FORCE_VALUE_CACHE, // old force value
      CRITERIA_ID_MEASURE_IRANGE,
      CRITERIA_ID_CONNECT_PATH, // DUT , DISCONNECTED
      CRITERIA_ID_COMPENSATION_TYPE,
    };
    UTL_SERIALIZE_CRITERIA m_Criteria;
};//class GX1_PPMU_PR_FORCEV_SETUP;


/////////////////////////////////////////
// class GX1_PPMU_PR_FORCEV_SETUP
/////////////////////////////////////////

GX1_PPMU_PR_FORCEV_SETUP::GX1_PPMU_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                                   UTL_PROPERTY *prForceType, UTL_PROPERTY *prVForce,
                                                   UTL_PROPERTY *prMeasureIRange,
                                                   UTL_PROPERTY *prConnectPath, UTL_PROPERTY *prCompVType) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  // criteria for forceV with Range
  m_Criteria.AddInt   (CRITERIA_ID_FORCE_TYPE,        UTL_CRITERION_CONSTANT, prForceType, VI_FORCE_V);
  m_Criteria.AddDouble(CRITERIA_ID_FORCE_VALUE,       UTL_CRITERION_SCALAR,   prVForce);
  m_Criteria.AddDouble(CRITERIA_ID_FORCE_VALUE_CACHE, UTL_CRITERION_SCALAR,   prVForce);
  m_Criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE,    UTL_CRITERION_SCALAR,   prMeasureIRange);
  m_Criteria.AddInt   (CRITERIA_ID_CONNECT_PATH,      UTL_CRITERION_SCALAR,   prConnectPath);
  m_Criteria.AddInt   (CRITERIA_ID_COMPENSATION_TYPE, UTL_CRITERION_SCALAR,   prCompVType);
}

// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool GX1_PPMU_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&) value;
  switch (st.Task)
  {
  case UTL_VI_FORCEV_TASK:
  	//tmankuly
    //if (!propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce))
    //  return false;
      
	// Call this to check against the pin type constraints:
    if (!PrVForce->Validate(pins, st.Vforce))
      return false;

    break;
    
  case UTL_VI_FORCEV_WITH_RANGE_TASK: {
    // atomic validation
    // call all validates even if one fails
    //tmankuly
    //bool isPass(propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce));
    //isPass &= propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, st.Vrange);
    //if (!isPass)
    //  return false;

    bool isPass(PrVForce->Validate(pins, st.Vforce));
    isPass &= PrVForceRange->Validate(pins, st.Vrange);
    if (!isPass) return false;     
      
    // inter-dependent validation
    // validate force against user constrained range
    if (st.Vforce.GetDataConfig() == SV_SCALAR_S &&
        st.Vrange.GetDataConfig() == SV_SCALAR_S) {
      double const range(fabs(st.Vrange.GetScalarValue()));
      if (fabs(st.Vforce.GetScalarValue()) - range > PMU_FV_REF_VAL_LSB) {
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
        double const range(fabs(*rangeItr));
        if (fabs(*forceItr) - range > PMU_FV_REF_VAL_LSB) {
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                          *pinItr,
                          propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(*forceItr),
                          propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*rangeItr),
                          "Min constraint", FloatS(-range),
                          "Max constraint", FloatS(range),
                          __FILE__, __LINE__);
          return false;
        }
      }
    }
    break;
  }
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    //tmankuly
    //bool isPass(propMgr->ValidateProperty(VI_PR_VFORCE, pins, st.Vforce));
    //isPass &= propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, st.Vrange);
    //if (!isPass)
    //  return false;
      
    bool isPass(PrVForce->Validate(pins, st.Vforce));
    isPass &= PrVForceRange->Validate(pins, st.Vrange);
    if (!isPass) return false;     
      
    // inter-dependent validation
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK:
    break;
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (GX1_PPMU/FORCEV_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task)

  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const


// This is the Do-It! method.
void GX1_PPMU_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
#ifdef TRACER_ON  
  utl_IPinMLIter pinItr(pins.Begin());  
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_FORCEV_SETUP::Write() begin");
#endif
  //nothing to do for clamp settings
  //clamps have fixed levels
  if (st.Task == UTL_VI_SET_ICLAMPS_TASK)
  {
    return;
  }

  double settlingTime = 0.0;
  UTL_SERIALIZER serializer(pins, m_Criteria);
  serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Vforce);
  UTL_SERIALIZER_PHX_ITER iter(serializer, true); // true = sync with HW for each segment
  DIGITAL_LOAD_MODE loadMode;

  for (iter.Begin(); !iter.End(); ++iter) {
    double vForce = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
    double prevForce = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE_CACHE);
    double iRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE);

    VI_CONNECT_PATH connectPath  = static_cast<VI_CONNECT_PATH> (iter.GetOldIntValue(CRITERIA_ID_CONNECT_PATH));
    VI_COMPENSATION_TYPE compType  = static_cast<VI_COMPENSATION_TYPE> (iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_TYPE));
    int const slot(iter.GetResource().getSlotId());
    // guarantee to have either GammaAndOld or OmegaAndNewer (but not both) on each segment
    bool const isSpearRevABorC(GX::GXDigitalSupport::IsSpearRevABorC(slot));

    Core::Register& reg = iter.GetRegister();

    unsigned int iRangeBit = getFIMIRangeSelBit(iRange);
    if (isSpearRevABorC) {
      // Beta/Gamma: if irange is 2mA or 50mA, enable both high and low voltage clamps
      if (iRangeBit >= BitIRANGE_2mA) {
        reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE);
        reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE);
      }
    }

    setFIFVMode(reg,VI_FORCE_V);
    forceVoltage(reg, vForce);

    if (isSpearRevABorC) {
      // Beta/Gamma: if irange is 2mA or 50mA, disable both high and low voltage clamps
      if (iRangeBit <= BitIRANGE_200uA) {
          reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE | PE::PMU_FI_VCL_CLL_DIS);
          reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE | PE::PMU_FI_VCH_CLH_DIS);
      }
    }

    getCompensation(compType,VI_FORCE_V,connectPath,vForce - prevForce,iRangeBit,settlingTime);

  }
#ifdef TRACER_ON 
  rbus.tracerMark("GX1_PPMU_PR_FORCEV_SETUP::Write() end");
#endif  
  // Queue a settling delay:
  if (settlingTime > 1e-9)
    DelayManager->QueueSystemDelay(settlingTime);
}




/////////////////////////////////////////
// class GX1_PPMU_PR_FORCEI_SETUP
/////////////////////////////////////////

class GX1_PPMU_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
  public:
  GX1_PPMU_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                           UTL_PROPERTY *prForceType, UTL_PROPERTY *prIForce,
                           UTL_PROPERTY *prIForceRange, UTL_PROPERTY *prMeasureIRange,
                           UTL_PROPERTY *prVClampMin, UTL_PROPERTY *prVClampMax,
                           UTL_PROPERTY *prConnectPath, UTL_PROPERTY *prCompVType);

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    bool validateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool validateIForceAgainstIRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;

    // Criteria IDs
    enum CRITERIA_ID
    {
      CRITERIA_ID_FORCE_TYPE,   // V or I
      CRITERIA_ID_FORCE_VALUE,
      CRITERIA_ID_FORCE_IRANGE,
      CRITERIA_ID_MEASURE_IRANGE,
      CRITERIA_ID_VCLAMP_MIN,
      CRITERIA_ID_VCLAMP_MAX,
      CRITERIA_ID_CONNECT_PATH, // DUT , DISCONNECTED
      CRITERIA_ID_COMPENSATION_TYPE
    };
    UTL_SERIALIZE_CRITERIA m_Criteria;
};//class GX1_PPMU_PR_FORCEI_SETUP;

GX1_PPMU_PR_FORCEI_SETUP::GX1_PPMU_PR_FORCEI_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                                   UTL_PROPERTY *prForceType, UTL_PROPERTY *prIForce,
                                                   UTL_PROPERTY *prIForceRange, UTL_PROPERTY *prMeasureIRange,
                                                   UTL_PROPERTY *prVClampMin, UTL_PROPERTY *prVClampMax,
                                                   UTL_PROPERTY *prConnectPath, UTL_PROPERTY *prCompVType) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  // criteria for forceI with Range
  m_Criteria.AddInt   (CRITERIA_ID_FORCE_TYPE,        UTL_CRITERION_CONSTANT, prForceType, VI_FORCE_I);
  m_Criteria.AddDouble(CRITERIA_ID_FORCE_VALUE,       UTL_CRITERION_SCALAR,   prIForce);
  m_Criteria.AddDouble(CRITERIA_ID_FORCE_IRANGE,      UTL_CRITERION_SCALAR,   prIForceRange);
  m_Criteria.AddDouble(CRITERIA_ID_MEASURE_IRANGE,    UTL_CRITERION_SCALAR,   prMeasureIRange);
  m_Criteria.AddDouble(CRITERIA_ID_VCLAMP_MIN,        UTL_CRITERION_SCALAR,   prVClampMin);
  m_Criteria.AddDouble(CRITERIA_ID_VCLAMP_MAX,        UTL_CRITERION_SCALAR,   prVClampMax);
  m_Criteria.AddInt   (CRITERIA_ID_CONNECT_PATH,      UTL_CRITERION_SCALAR,   prConnectPath);
  m_Criteria.AddInt   (CRITERIA_ID_COMPENSATION_TYPE, UTL_CRITERION_SCALAR,   prCompVType);
}

bool GX1_PPMU_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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

    // Call this to check against the pin type constraints:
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
    //if (!isPass)
    //  return false;
      
    bool isPass(PrIForce->Validate(pins, st.Iforce));
    isPass &= PrIForceRange->Validate(pins, st.Irange);
    if (!isPass) return false;
      
    // inter-dependent validation
    if (!validateIForceAgainstIRange(pins, st))
      return false;
    break;
  }
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
    // set clamps uses forceV setup so this
    // needs to be done inside the switch since set clamps doesnt have a range or voltage
    // atomic validation
    // call all validates even if one fails
    //tmankuly
    //bool isPass(propMgr->ValidateProperty(VI_PR_IFORCE, pins, st.Iforce));
    //isPass &= propMgr->ValidateProperty(VI_PR_IFORCE_RANGE, pins, st.Irange);
    //isPass &= propMgr->ValidateProperty(VI_PR_VCLAMP_MIN, pins, st.Vclampmin);
    //isPass &= propMgr->ValidateProperty(VI_PR_VCLAMP_MAX, pins, st.Vclampmax);
    //if (!isPass)
    //  return false;

    bool isPass(PrIForce->Validate(pins, st.Iforce));
    isPass &= PrIForceRange->Validate(pins, st.Irange);
    if (!isPass) return false;

    // move the validation of VClampMin/VClampMax in validateVClamps() since we cannot call
    // PrVClampMin->Validate() or PrVClampMax->Validate() due the minimum vforce range (-1.4V)
    // is not the same as the minimum negative vclamp (-1.6V). The property manager uses the 
    // vforce range constraints to validate the vclamps. 
 
    // individual and inter-dependent validation
    isPass &= validateIForceAgainstIRange(pins, st);
    isPass &= validateVClamps(pins, st);
    if (!isPass)
      return false;
    break;
  }
  case UTL_VI_SET_VCLAMPS_TASK: {
    // atomic validation
    // call all validates even if one fails
    //tmankuly
    //bool isPass(propMgr->ValidateProperty(VI_PR_VCLAMP_MIN, pins, st.Vclampmin));
    //isPass &= propMgr->ValidateProperty(VI_PR_VCLAMP_MAX, pins, st.Vclampmax);
    //if (!isPass)
    //  return false;

    // move the validation of VClampMin/VClampMax in validateVClamps() since we cannot call
    // PrVClampMin->Validate() or PrVClampMax->Validate() due the minimum vforce range (-1.4V)
    // is not the same as the minimum negative vclamp (-1.6V). The property manager uses the 
    // vforce range constraints to validate the vclamps. 
 
    // individual and inter-dependent validation
    if (!validateVClamps(pins, st))
      return false;
    break;
  }
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (GX1_PPMU/FORCEI_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task)

  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const


void GX1_PPMU_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

  FloatM1D actualIRange(pins.GetNumPins());
  utl_IPinMLIter piter;
  utl_IRFloatM1DIter    iForceIter         (st.Iforce, piter);
  utl_IRFloatM1DIter    userRangeIter     (st.Irange, piter);
  utl_IRWFloatM1DIter   actualIRangeIter   (actualIRange, piter);
  double firstRange = MAXDOUBLE;
  double settlingTime = 0.0;
#ifdef TRACER_ON  
  piter = pins.Begin();
  Core::ResourceItem const &rsrcItem(piter->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_FORCEI_SETUP::Write() begin");
#endif
  bool  isRangeScalar = true;
  if (st.Task != UTL_VI_SET_VCLAMPS_TASK)
  {
    for (piter = pins.Begin(); !piter.End(); piter++) {
      promoteFIRange(*userRangeIter, *actualIRangeIter);

      // Save the first range value or check for scalar;
      if (firstRange == MAXDOUBLE) {
        firstRange = *actualIRangeIter;
      } else if (firstRange != *actualIRangeIter) {
        isRangeScalar = false;
      }

    }
    if (isRangeScalar) {
      actualIRange = firstRange;
    }
  }

  UTL_SERIALIZER serializer(pins, m_Criteria);
  switch (st.Task)
  {
    case UTL_VI_FORCEI_TASK:    
    case UTL_VI_FORCEI_WITH_RANGE_TASK:
    {
#ifdef TRACER_ON    
      if (st.Task == UTL_VI_FORCEI_TASK)
         rbus.tracerMark("GX1_PPMU_PR_FORCEI_SETUP::Write() task=UTL_VI_SET_VCLAMPS_TASK");
      else
         rbus.tracerMark("GX1_PPMU_PR_FORCEI_SETUP::Write() task=UTL_VI_FORCEI_WITH_RANGE_TASK");
#endif      
      serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Iforce);
      serializer.SetDouble(CRITERIA_ID_FORCE_IRANGE, actualIRange);
      serializer.SetDouble(CRITERIA_ID_MEASURE_IRANGE, actualIRange); // FI mode, MI follows FI
      UTL_SERIALIZER_PHX_ITER iter(serializer, true); // true = sync with HW for each segment
      for (iter.Begin(); !iter.End(); ++iter) {
        double iForce = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
        double iRange = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_IRANGE);
        double vClampMin = iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN);
        double vClampMax = iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX);
        VI_CONNECT_PATH connectPath  = static_cast<VI_CONNECT_PATH> (iter.GetOldIntValue(CRITERIA_ID_CONNECT_PATH));
        VI_COMPENSATION_TYPE compType  = static_cast<VI_COMPENSATION_TYPE> (iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_TYPE));
        int const slot(iter.GetResource().getSlotId());
        // guarantee to have either GammaAndOld or OmegaAndNewer (but not both) on each segment
        bool const isSpearRevABorC(GX::GXDigitalSupport::IsSpearRevABorC(slot));
          
        Core::Register& reg = iter.GetRegister();

        unsigned int iRangeBit = getFIMIRangeSelBit(iRange);
        getCompensation (compType,VI_FORCE_I,connectPath,0.0,iRangeBit,settlingTime);

        if (isSpearRevABorC) {
          // Beta/Gamma:
          // Enable high current clamp
          reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE);
        }
        setFIFVMode(reg,VI_FORCE_I);
        setFIMIRange(reg,iRange);
        forceCurrent(reg,iForce,iRange);

        if (isSpearRevABorC) {
          // Beta/Gamma:
          // Disable low current clamp
          reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE | PE::PMU_FI_VCL_CLL_DIS);
        }
      }
      break;
    }
    case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
    {
#ifdef TRACER_ON    
      rbus.tracerMark("GX1_PPMU_PR_FORCEI_SETUP::Write() task=UTL_VI_FORCEI_WITH_CLAMPS_TASK");
#endif    
      serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Iforce);
      serializer.SetDouble(CRITERIA_ID_FORCE_IRANGE, actualIRange);
      serializer.SetDouble (CRITERIA_ID_MEASURE_IRANGE, actualIRange); // FI mode, MI follows FI
      serializer.SetDouble(CRITERIA_ID_VCLAMP_MAX, st.Vclampmax);
      serializer.SetDouble(CRITERIA_ID_VCLAMP_MIN, st.Vclampmin);
      UTL_SERIALIZER_PHX_ITER iter(serializer, true); // true = sync with HW for each segment

      for (iter.Begin(); !iter.End(); ++iter) {
        double iForce = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
        double iRange = iter.GetNewDoubleValue(CRITERIA_ID_FORCE_IRANGE);
        double vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
        double vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
        VI_CONNECT_PATH connectPath  = static_cast<VI_CONNECT_PATH> (iter.GetOldIntValue(CRITERIA_ID_CONNECT_PATH));
        VI_COMPENSATION_TYPE compType  = static_cast<VI_COMPENSATION_TYPE> (iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_TYPE));
        int const slot(iter.GetResource().getSlotId());
        // guarantee to have either GammaAndOld or OmegaAndNewer (but not both) on each segment
        bool const isSpearRevABorC(GX::GXDigitalSupport::IsSpearRevABorC(slot));

        Core::Register& reg = iter.GetRegister();

        unsigned int iRangeBit = getFIMIRangeSelBit(iRange);
        getCompensation(compType,VI_FORCE_I,connectPath,0.0,iRangeBit,settlingTime);

        if (isSpearRevABorC) {
          // Beta/Gamma:
          // Enable high current clamp
          reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE);
        }
        setFIFVMode(reg,VI_FORCE_I);
        setVClampHi(reg,vClampMax);
        setVClampLo(reg,vClampMin);
        setFIMIRange(reg,iRange);
        forceCurrent(reg,iForce,iRange);

        if (isSpearRevABorC) {
          // Beta/Gamma:
          // Disable low current clamp
          reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE | PE::PMU_FI_VCL_CLL_DIS);
        }
      }
      break;
    }
    case UTL_VI_SET_VCLAMPS_TASK:
    {
#ifdef TRACER_ON    
      rbus.tracerMark("GX1_PPMU_PR_FORCEI_SETUP::Write() task=UTL_VI_SET_VCLAMPS_TASK");
#endif
      //PrForceType->SetCache(inst, VI_FORCE_I);
      serializer.SetDouble(CRITERIA_ID_VCLAMP_MIN, st.Vclampmin);
      serializer.SetDouble(CRITERIA_ID_VCLAMP_MAX, st.Vclampmax);
      UTL_SERIALIZER_PHX_ITER iter(serializer, true); // true = sync with HW for each segment
      for (iter.Begin(); !iter.End(); ++iter) {
        double vClampMin = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MIN);
        double vClampMax = iter.GetNewDoubleValue(CRITERIA_ID_VCLAMP_MAX);
        double iForce = iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE);
        VI_CONNECT_PATH connectPath  = static_cast<VI_CONNECT_PATH> (iter.GetOldIntValue(CRITERIA_ID_CONNECT_PATH));
        VI_COMPENSATION_TYPE compType  = static_cast<VI_COMPENSATION_TYPE> (iter.GetOldIntValue(CRITERIA_ID_COMPENSATION_TYPE));
        Core::Register& reg = iter.GetRegister();
        double actualIRange;

        setVClampHi(reg,vClampMax);
        setVClampLo(reg,vClampMin);
//        CoutResStatus("UTL_VI_SET_VCLAMPS_TASK", iter );
      }
      break;
    }
    default:
      break; // should never reach here thanks to Validate
  }//switch;
  // Queue a settling delay:
  if (settlingTime > 1e-9)
    DelayManager->QueueSystemDelay(settlingTime);
#ifdef TRACER_ON    
  rbus.tracerMark("GX1_PPMU_PR_FORCEI_SETUP::Write() end");
#endif    
}//write

bool GX1_PPMU_PR_FORCEI_SETUP::validateVClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  // Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
  if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
      st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
  {
    double const & vClampMax(st.Vclampmax.GetScalarValue());
    double const & vClampMin(st.Vclampmin.GetScalarValue());

    if (vClampMax < MIN_VCLAMP_POS || vClampMax > MAX_VCLAMP_POS) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Voltage clamp max out of the positive clamp limits.",
        *propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
        "Min constraint", makeValueWithUnit(MIN_VCLAMP_POS, "V"),
        "Max constraint", makeValueWithUnit(MAX_VCLAMP_POS, "V"),
        __FILE__,
        __LINE__);
      return false;
    }

    if (vClampMin < MIN_VCLAMP_NEG || vClampMin > MAX_VCLAMP_NEG) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Voltage clamp min out of the negative clamp limits.",
        *propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
        "Min constraint", makeValueWithUnit(MIN_VCLAMP_NEG, "V"),
        "Max constraint", makeValueWithUnit(MAX_VCLAMP_NEG, "V"),
        __FILE__,
        __LINE__);
      return false;
    }

    // The reason why the code below has been commented are current stack issues, which don't allow creation
    // of new variables, it simply corrupts them(happens only in release version). This has been found working on SPR 152306.
    // Entering sequentially in GDT tool for VmaxClamp and VminClamp the following values: (2;2), (3;3), (4;4), (3) we saw,
    // that GDT allows the last values for VmaxClamp and VminClamp (3;4), which is obviously mistake and happens in this part
    // of code as a result of memory corruption. Replacing the commented code with: if(vClampMax < vClampMin) we managed to
    // have robustness in a current part, but sure the issue (global?) still isn't gone.

    //if ((vClampMax - vClampMin) < MIN_INIT)
    if(vClampMax < vClampMin)
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
        *propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
        "Min constraint", makeValueWithUnit(MIN_INIT, "V"),
        __FILE__,
        __LINE__);
      return false;
    }//if (st->Vclampmax.GetScalarVal
  }//if (st->Vclampmin.GetDataConfig()
  else
  {
    // The clamps are not single valued, we have to iterate:
    utl_IPinMLIter      pinItr;
    utl_IRFloatM1DIter  maxiter(st.Vclampmax, pinItr), miniter(st.Vclampmin, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
      double const & vClampMax(*maxiter);
      double const & vClampMin(*miniter);

      if (vClampMax < MIN_VCLAMP_POS || vClampMax > MAX_VCLAMP_POS) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage clamp max out of the positive clamp limits.",
          *pinItr,                      // pin/site info
          propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
          "Min constraint", makeValueWithUnit(MIN_VCLAMP_POS, "V"),
          "Max constraint", makeValueWithUnit(MAX_VCLAMP_POS, "V"),
          __FILE__,
          __LINE__);
        return false;
      }

      if (vClampMin < MIN_VCLAMP_NEG || vClampMin > MAX_VCLAMP_NEG) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage clamp min out of the negative clamp limits.",
          *pinItr,                      // pin/site info
          propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
          "Min constraint", makeValueWithUnit(MIN_VCLAMP_NEG, "V"),
          "Max constraint", makeValueWithUnit(MAX_VCLAMP_NEG, "V"),
          __FILE__,
          __LINE__);
        return false;
      }

      if (vClampMax - vClampMin < MIN_INIT)
      {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
          *pinItr,                      // pin/site info
          propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), makeValueWithUnit(vClampMin, "V"),
          propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), makeValueWithUnit(vClampMax, "V"),
          "Min constraint", makeValueWithUnit(MIN_INIT, "V"),
          __FILE__,
          __LINE__);
        return false;
      }//if *maxiter - *miniter
    }// for (pinItr = pins.Begin()
  }//else

  return true;
}//validateVClamps(const utl_IPinML& pins, ...


bool GX1_PPMU_PR_FORCEI_SETUP::validateIForceAgainstIRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  if (st.Iforce.GetDataConfig() == SV_SCALAR_S &&
      st.Irange.GetDataConfig() == SV_SCALAR_S) {
    double const force(st.Iforce.GetScalarValue());
    double range(st.Irange.GetScalarValue());
    double actualForceRange;
    promoteFIRange(range, actualForceRange);
    if (fabs(force) > actualForceRange) { // the range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
                      propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
                      "Min constraint", FloatS(-actualForceRange),
                      "Max constraint", FloatS(actualForceRange),
                      __FILE__, __LINE__);
      return false;
    }
    // validate force against user constrained range
    range = fabs(range);
    if (fabs(force) - range > getFILsbWeightFrArr(range)) {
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
      double const force(*forceItr);
      double range(*rangeItr);
      double actualForceRange;
      promoteFIRange(range, actualForceRange);
      if (fabs(force) > actualForceRange) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(force),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*rangeItr),
                        "Min constraint", FloatS(-actualForceRange),
                        "Max constraint", FloatS(actualForceRange),
                        __FILE__, __LINE__);
        return false;
      }
      // validate force against user constrained range
      range = fabs(range);
      if (fabs(force) - range > getFILsbWeightFrArr(range)) {
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(force),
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



/*******************************************************
*****               Measure Section                 ****
*******************************************************/


class GX1_PPMU_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
{
public:
  GX1_PPMU_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                                 UTL_PROPERTY *prMeasureType, UTL_PROPERTY *prMeasureIRange, UTL_PROPERTY *prMeasureSamples)
    : UTL_PROPERTY_INT_PINML(propertyId, usageFlags )
  {
    m_Criteria.AddInt     (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT, prMeasureType, VI_MEASURE_V);
    m_Criteria.AddDouble  (CRITERIA_ID_MEASIRANGE,  UTL_CRITERION_CONSTANT, prMeasureIRange, MAX_MI_RANGE);
    m_Criteria.AddUnsigned(CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_CONSTANT, prMeasureSamples, MIN_MEASURE_SAMPLES);
  }

  void Write(const utl_IPinML& pins, const int& value);

private:
  enum CRITERIA_ID
   {
      CRITERIA_ID_MEASTYPE,         // Value for measType
      CRITERIA_ID_MEASIRANGE,       // new value for actIRange value
      CRITERIA_ID_MEASSAMPLES,      // new value for measSample value
   };
   UTL_SERIALIZE_CRITERIA m_Criteria;
};


void GX1_PPMU_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
  /*
  "     Number of samples - 1
  "     Measure filter type - FILTER_BYPASS
  "     Measure range - maximum open
  "     Invalid measure value - UTL_FAIL_VALUE
  */
  utl_IPinMLIter   pinItr;
  // This block ensures that the serializer is destructed and everything gets cleaned up
  UTL_SERIALIZER serializer (pins, m_Criteria);
  UTL_SERIALIZER_PHX_ITER iter(serializer, true);
#ifdef TRACER_ON
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_INITIALIZE::Write() begin");
#endif
  for (iter.Begin(); !iter.End(); ++iter)
  {
    VI_MEASURE_TYPE measType = (VI_MEASURE_TYPE)iter.GetNewIntValue(CRITERIA_ID_MEASTYPE);
    double measIRange         = iter.GetNewDoubleValue(CRITERIA_ID_MEASIRANGE);
    unsigned int measSamples  = iter.GetNewUnsignedValue(CRITERIA_ID_MEASSAMPLES);

    Core::Register& reg = iter.GetRegister();
    setMIMVMode(reg,measType);
    setFIMIRange(reg, measIRange);
    setADCMeasureSamples(reg, measSamples);
  }
  for (utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
  {
    int const inst((*pinItr).GetInstance());
    PrMeasureType->SetCache(inst,VI_MEASURE_V);
    PrMeasureIRange->SetCache(inst,MAX_MI_RANGE);
    PrMeasureSamples->SetCache (inst,MIN_MEASURE_SAMPLES);
    PrMeasureFilterType->SetCache( inst, VI_FILTER_BYPASS);
    PrMeasureDelay->SetCache (inst, MEASURE_DELAY_MIN );
    PrMeasureInvalid->SetCache (inst, DEFAULT_INVALID_MEASURE_VALUE);
  }
#ifdef TRACER_ON  
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_INITIALIZE::Write() end");
#endif
}

/////////////////////////////////////////
// class GX1_PPMU_PR_READ_MEASURE_AVERAGE
/////////////////////////////////////////
//tmankuly -  SPR 165803
//original start

//void GX1_PPMU_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& results)
//{
//  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
//  int const numPins(pins.GetNumPins());
//  VIMeasureTypeM1D measTypeM1D(numPins);
//  propMgr->GetProperty(VI_PR_MEASURE_TYPE, pins, measTypeM1D);
//  FloatM1D measIRangeM1D(numPins);
//  propMgr->GetProperty(VI_PR_MEASURE_IRANGE, pins, measIRangeM1D);
//  FloatM1D invalidM1D(numPins);
//  propMgr->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);
//
//  utl_IPinMLIter pinItr;
//  utl_IRWFloatM1DIter   resultItr(results, pinItr);
//  utl_IREnumM1DIter     measTypeItr(measTypeM1D, pinItr);
//  utl_IRFloatM1DIter    measIRangeItr(measIRangeM1D, pinItr);
//  utl_IRFloatM1DIter    invalidItr(invalidM1D, pinItr);
//  double const timeout(PrTimeout->GetCache());

//  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
//  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
//  // Push resource into the context for access.
//    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
//    Core::Register &reg(hwc.getRegister());
//    Core::RegisterBus &regBus(sItr.getRegisterBus());
//    reg.setResource(*sItr);
//    unsigned int timeout_us = timeout * 1e6;
//    bool timeoutStatus = waitForADCMeasure(hwc, reg, timeout_us);
//    if (timeoutStatus) {
//      UTL_ReportError(
//        UTL_ERR_PARAMETER_OUT_OF_RANGE,
//        "ADC measure timeout: GX1_PPMU_PR_READ_MEASURE_AVERAGE::Read.",
//        NO_SITES,
//        UTL_VOID,
//        __FILE__,
//        __LINE__);
//      return;
//    }
//  }

//  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
//    int const inst((*pinItr).GetInstance());

//    VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE)*measTypeItr);
//    double const measIRange(*measIRangeItr);
//    double const & invalid(*invalidItr); // TBD: need to figure out how to use invalid value?
//    VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)PrMeasureMode->GetCache(inst));


//    const Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
//    Core::HWContext::ResourcePusher pushit(hwc, rsrc);// register selected correctly even if this line is committed
//    Core::Register &reg(hwc.getRegister());
//    reg.setResource(rsrc);

//    double measuredValue(0.0);

//    unsigned int adc_value = reg.read(PMU_ADC);
//    if (!hwc.isSimMode() && !(adc_value & PMU_ADC_TRIGGERED))
//    {
//      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
//      if (!hwc.isSimMode())
//      UTL_ReportError(
//        UTL_ERR_PARAMETER_OUT_OF_RANGE,
//        "Requested measurement was not collected (not triggered).",
//        *pinItr,
//        propMgr->GetPropertyName(VI_PR_READ_MEASURE_AVERAGE),
//        __FILE__,
//        __LINE__);
//      return;
//    }
//    if (measType == VI_MEASURE_V) {
//        measuredValue = convertToFloatVal18(
//            adc_value,PMU_ADC_ADC_LSB);
//    } else {
//        measuredValue = convertToFloatVal18(
//            adc_value, getILsbWeightFrArr(measIRange));
//    }
//    if (!isSim()) {
//      *resultItr = measuredValue;
//    } else {
//        // since this function return measure average, the measure value is 0
//        // for both measure modes
//        *resultItr = 0.0;
//    }
//  }//pinItr
//}//read

//original end

void GX1_PPMU_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& results)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  int const numPins(pins.GetNumPins());
  VIMeasureTypeM1D measTypeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_TYPE, pins, measTypeM1D);
  
  	//FloatM1D measIRangeM1D(numPins);- deleted
  	//propMgr->GetProperty(VI_PR_MEASURE_IRANGE, pins, measIRangeM1D);- deleted
  
  FloatM1D invalidM1D(numPins);
  propMgr->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);

  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter   resultItr(results, pinItr);
  utl_IREnumM1DIter     measTypeItr(measTypeM1D, pinItr);
  
  	//utl_IRFloatM1DIter    measIRangeItr(measIRangeM1D, pinItr);- deleted
  
  utl_IRFloatM1DIter    invalidItr(invalidM1D, pinItr);
  double const timeout(PrTimeout->GetCache());

  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
  // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    Core::RegisterBus &regBus(sItr.getRegisterBus());
    reg.setResource(*sItr);
    unsigned int timeout_us = timeout * 1e6;
    bool timeoutStatus = waitForADCMeasure(hwc, reg, timeout_us);
    if (timeoutStatus) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "ADC measure timeout: GX1_PPMU_PR_READ_MEASURE_AVERAGE::Read.",
        NO_SITES,
        UTL_VOID,
        __FILE__,
        __LINE__);
      return;
    }
  }

  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    int const inst((*pinItr).GetInstance());

    VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE)*measTypeItr);
    			//double const measIRange(*measIRangeItr); - deleted
			double measIRange = PrMeasureIRange->GetCache(inst); //- added
    double const & invalid(*invalidItr); // TBD: need to figure out how to use invalid value?
    VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)PrMeasureMode->GetCache(inst));


    const Core::Resource rsrc(pinItr->GetTesterBusResourceItem());
    Core::HWContext::ResourcePusher pushit(hwc, rsrc);// register selected correctly even if this line is committed
    Core::Register &reg(hwc.getRegister());
    reg.setResource(rsrc);

    double measuredValue(0.0);

    unsigned int adc_value = reg.read(PMU_ADC);
    if (!hwc.isSimMode() && !(adc_value & PMU_ADC_TRIGGERED))
    {
      reg.write(PMU_ADC_CSR, PMU_ADC_CSR_ABORT);
      if (!hwc.isSimMode())
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Requested measurement was not collected (not triggered).",
        *pinItr,
        propMgr->GetPropertyName(VI_PR_READ_MEASURE_AVERAGE),
        __FILE__,
        __LINE__);
      return;
    }
    if (measType == VI_MEASURE_V) {
        measuredValue = convertToFloatVal18(
            adc_value,PMU_ADC_ADC_LSB);
    } else {
        measuredValue = convertToFloatVal18(
            adc_value, getILsbWeightFrArr(measIRange));
    }
    if (!isSim()) {
      *resultItr = measuredValue;
    } else {
        // since this function return measure average, the measure value is 0
        // for both measure modes
        *resultItr = 0.0;
    }
  }//pinItr
}//read


/////////////////////////////////////////
// class GX1_PPMU_PR_READ_MEASURE_COUNT
/////////////////////////////////////////

void GX1_PPMU_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
  results.Resize(pins.GetNumPins(),SV_CONTENT_LOSE);
  propMgr->GetProperty(VI_PR_MEASURE_SAMPLES, pins, results);
}

/////////////////////////////////////////
// class GX1_PPMU_PR_MEASURE_SETUP
/////////////////////////////////////////

class GX1_PPMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
{
public:

  enum MeasureSetupCriteria
    {
      CRITERIA_ID_MEASTYPE,         // new value for measeType value
      CRITERIA_ID_MEASMODE,         // new value for measMode  value
      CRITERIA_ID_MEASRANGE,        // new value for actV/IRange value
      CRITERIA_ID_MEASSAMPLES,      // new value for measSample value
      CRITERIA_ID_MEASDELAY,        // new value for measDelay value
    };

  enum MeasureRangeCriteria
    {
      CRITERIA_ID_RFORCETYPE,       // new value for forceType value
      CRITERIA_ID_RMEASRANGE,       // new value for actVRange value
    };

  enum MeasureSampleModeCriteria
    {
      CRITERIA_ID_MEASSAMPLE,       // new value for measSample value
      CRITERIA_ID_MEASDELAYS,       // new value for measDelay value
    };

  UTL_SERIALIZE_CRITERIA StartMeasureVCriteria,     StartMeasureICriteria,
                         MeasureVAverageCriteria,   MeasureVSamplesCriteria,
                         MeasureIAverageCriteria,   MeasureISamplesCriteria,
                         SetVRangeCriteria,         SetIRangeCriteria,
                         SetSampleModeCriteria/*,     SetFilterCriteria*/;


  GX1_PPMU_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags,
                            UTL_PROPERTY *prMeasureType, UTL_PROPERTY *prMeasureMode,
                            UTL_PROPERTY *prMeasureVRange, UTL_PROPERTY *prMeasureIRange,
                            UTL_PROPERTY *prMeasureSamples, UTL_PROPERTY *prMeasureDelay,
                            UTL_PROPERTY *prForceType/*,
                            UTL_PROPERTY *prMeasureFilterFreq, UTL_PROPERTY *prMeasureFilterType*/)
    : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
    StartMeasureVCriteria(false), StartMeasureICriteria(false),
    MeasureVAverageCriteria(false), MeasureVSamplesCriteria (false),
    MeasureIAverageCriteria(false), MeasureISamplesCriteria (false)
   {
    // Configure the serialization criteria for StartMeasureV
    StartMeasureVCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT, prMeasureType, VI_MEASURE_V);
    StartMeasureVCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_SCALAR,   prMeasureMode);
    StartMeasureVCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,   prMeasureVRange);
    StartMeasureVCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,   prMeasureSamples);
    StartMeasureVCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,   prMeasureDelay);

    // Configure the serialization criteria for StartMeasureI
    StartMeasureICriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT, prMeasureType, VI_MEASURE_I);
    StartMeasureICriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_SCALAR,   prMeasureMode);
    StartMeasureICriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,   prMeasureIRange);
    StartMeasureICriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,   prMeasureSamples);
    StartMeasureICriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,   prMeasureDelay);

    // Configure the serialization criteria for MeasureVAverage
    MeasureVAverageCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_V);
    MeasureVAverageCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_AVERAGE);
    MeasureVAverageCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,     prMeasureVRange);
    MeasureVAverageCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,     prMeasureSamples);
    MeasureVAverageCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,     prMeasureDelay);

    // Configure the serialization criteria for MeasureVSamples
    MeasureVSamplesCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_V);
    MeasureVSamplesCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_SAMPLES);
    MeasureVSamplesCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,     prMeasureVRange);
    MeasureVSamplesCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,     prMeasureSamples);
    MeasureVSamplesCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,     prMeasureDelay);

    // Configure the serialization criteria for MeasureIAverage
    MeasureIAverageCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_I);
    MeasureIAverageCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_AVERAGE);
    MeasureIAverageCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,     prMeasureIRange);
    MeasureIAverageCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,     prMeasureSamples);
    MeasureIAverageCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,     prMeasureDelay);

    // Configure the serialization criteria for MeasureISamples
    MeasureISamplesCriteria.AddInt      (CRITERIA_ID_MEASTYPE,    UTL_CRITERION_CONSTANT,   prMeasureType, VI_MEASURE_I);
    MeasureISamplesCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT,   prMeasureMode, VI_MEASURE_SAMPLES);
    MeasureISamplesCriteria.AddDouble   (CRITERIA_ID_MEASRANGE,   UTL_CRITERION_SCALAR,     prMeasureIRange);
    MeasureISamplesCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLES, UTL_CRITERION_SCALAR,     prMeasureSamples);
    MeasureISamplesCriteria.AddDouble   (CRITERIA_ID_MEASDELAY,   UTL_CRITERION_SCALAR,     prMeasureDelay);


    // Configure the serialization criteria for SetMeasureVRange
    SetVRangeCriteria.AddDouble (CRITERIA_ID_RMEASRANGE, UTL_CRITERION_SCALAR,   prMeasureVRange);

    // Configure the serialization criteria for SetMeasureIRange
    SetIRangeCriteria.AddInt    (CRITERIA_ID_RFORCETYPE, UTL_CRITERION_SCALAR,   prForceType);
    SetIRangeCriteria.AddDouble (CRITERIA_ID_RMEASRANGE, UTL_CRITERION_SCALAR,   prMeasureIRange);

    // Configure the serialization criteria for MeasureSetSampleModeCriteria
    SetSampleModeCriteria.AddUnsigned (CRITERIA_ID_MEASSAMPLE, UTL_CRITERION_SCALAR, prMeasureSamples);
    SetSampleModeCriteria.AddInt      (CRITERIA_ID_MEASMODE,    UTL_CRITERION_CONSTANT, prMeasureMode);
/*
    // Configure the serialization criteria for MeasureSetFilterCriteria
    SetFilterCriteria.AddDouble   (CRITERIA_ID_MEASFILTERFREQ, UTL_CRITERION_SCALAR, prMeasureFilterFreq);
    SetFilterCriteria.AddInt      (CRITERIA_ID_MEASFILTERTYPE, UTL_CRITERION_SCALAR, prMeasureFilterType);
*/
   }

  bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

private:
  void startMeasure(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st);
  void startAtomicMeasure(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st);
  void setMeasureVRange(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st);
  void setMeasureIRange(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st);
  void setMeasureSamples(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st);
  void measureAvgSamples(
    const utl_IPinML& pins,
    const UTL_VI_MEASURE_SETUP_STRUCT& st);
  void setMeasIRange(
    Core::Register& reg,
    VI_FORCE_TYPE forceType,
    double const & actualMeasRange,
    bool isSpearRevABorC);
  void checkCache(
    int inst,
    VI_MEASURE_TYPE measType,
    VI_MEASURE_MODE measMode,
    unsigned int & measFieldModified);
  void checkCache(
    int inst,
    VI_MEASURE_TYPE measType,
    VI_MEASURE_MODE measMode,
    double const & actualMeasRange,
    unsigned int measSamples,
    unsigned int & measFieldModified);
  void setMeasure(
    Core::HWContext &hwc,
    UTL_SERIALIZER_PHX_ITER & iter,
    VI_MEASURE_TYPE measType,
    VI_MEASURE_MODE measMode,
    double const & actualMeasRange,
    unsigned int measSamples,
    unsigned int measFieldModified);
  void setMeasure(
    Core::HWContext &hwc,
    const utl_PinSRec & pin,
    double timeoutPerPin,
    VI_MEASURE_TYPE measType,
    VI_MEASURE_MODE measMode,
    double const & actualMeasRange,
    unsigned int measSamples,
    unsigned int measFieldModified);
};


bool GX1_PPMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
      // TBD: need to support ganged mode for current range?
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
  case UTL_VI_MEASURE_DELAY_TASK:
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_DELAY, pins, st.Delay))
      return false;
    break;
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
  case UTL_VI_MEASURE_FILTER_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK:
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    break; // no supported but no fault
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (GX1_PPMU_PR_MEASURE_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}


void GX1_PPMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  utl_IPinMLIter pinItr;
#ifdef TRACER_ON  
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::Write() begin");
#endif
  switch (st.Task) {
  case UTL_VI_MEASURE_START_TASK:
    startMeasure(pins, st);
    break;
  case UTL_VI_ATOMIC_MEASURE_START_TASK:
    startAtomicMeasure(pins, st);
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
    setMeasureVRange(pins, st);
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    setMeasureIRange(pins, st);
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    setMeasureSamples(pins, st);
    break;
  case UTL_VI_MEASURE_DELAY_TASK:
  {
    utl_IRFloatM1DIter  param(st.Delay, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
      PrMeasureDelay->SetCache ( (*pinItr).GetInstance(), *param );
    break;
  }
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    measureAvgSamples(pins, st);
    break;
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
  {
    utl_IRUnsignedM1DIter  param(st.SamplesAverageCount, pinItr);
    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
      PRMeasureSamplesAverageCount->SetCache ( (*pinItr).GetInstance(), *param );
    break;
  }
  case UTL_VI_MEASURE_FILTER_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK:
  case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK:
  case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
  case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
    break; // no supported but no fault
  }//switch
#ifdef TRACER_ON  
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::Write() end");
#endif
}//write

void GX1_PPMU_PR_MEASURE_SETUP::startMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  utl_IPinMLIter       pinItr;
  
  MEASURE_METHOD       measMethod(PrMeasureMethod->GetCache());
  VI_MEASURE_TYPE      measType = st.MeasType;
  double const timeoutPerPin(PrTimeout->GetCache() / pins.GetNumPins());


  // Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
  double               firstRange = MAXDOUBLE;
  bool                 isRangeScalar = true;
  double               actMeasRange;
  FloatM1D             actMeasRangeM1D(pins.GetNumPins());
  utl_IRWFloatM1DIter  actMeasRangeItr(actMeasRangeM1D, pinItr);
  utl_IRFloatM1DIter   measRangeItr(st.Range, pinItr);
#ifdef TRACER_ON  
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::StartMeasure() begin");  
#endif  
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
  {
    if (measType == VI_MEASURE_V) {
      promoteVMeasRange(*measRangeItr, actMeasRange);
    } else {
      int const inst((*pinItr).GetInstance());
      VI_FORCE_TYPE const forceType(PrForceType->GetCache(inst));
      double const iForceRange(PrIForceRange->GetCache(inst));
      if (forceType == VI_FORCE_V) {
        promoteMIRange(*measRangeItr, actMeasRange);
      } else {
        actMeasRange = iForceRange;
      }
    }
    (*actMeasRangeItr)  = actMeasRange;
    if (firstRange == MAXDOUBLE) {
      firstRange = actMeasRange;
    } else if (firstRange != actMeasRange)
      isRangeScalar = false;
  }
  if (isRangeScalar) {
    actMeasRangeM1D = firstRange;
  }

  // Setup the serializer:
  UTL_SERIALIZER serializer (pins,
      (measType == VI_MEASURE_V) ? StartMeasureVCriteria: StartMeasureICriteria);
  serializer.SetInt       (CRITERIA_ID_MEASMODE, st.MeasMode);
  serializer.SetDouble    (CRITERIA_ID_MEASRANGE, actMeasRangeM1D);
  serializer.SetUnsigned  (CRITERIA_ID_MEASSAMPLES,  st.Samples);
  UTL_SERIALIZER_PHX_ITER iter(serializer, true);
  for (iter.Begin(); !iter.End(); ++iter)
  {
    actMeasRange              = iter.GetNewDoubleValue(CRITERIA_ID_MEASRANGE);
    VI_MEASURE_MODE measMode  = (VI_MEASURE_MODE)(iter.GetNewIntValue(CRITERIA_ID_MEASMODE));
    unsigned measSamples      = iter.GetNewUnsignedValue(CRITERIA_ID_MEASSAMPLES);
    double measDelay          = iter.GetNewDoubleValue(CRITERIA_ID_MEASDELAY);

    unsigned measFieldModified(0);
    if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
    {
      utl_IPinML ipins = iter.GetIPinML();
      for (pinItr = ipins.Begin(); !pinItr.End() &&
        (~(measFieldModified & ALL_MEAS_BITS)); ++pinItr)
      {
        int const inst((*pinItr).GetInstance());
        checkCache(inst,
          measType,
          measMode,
          actMeasRange,
          measSamples,
          measFieldModified);
      }

      if (measMethod == MEASURE_PARALLEL){
        setMeasure(
          hwc,
          iter,
          measType,
          measMode,
          actMeasRange,
          measSamples,
          measFieldModified);
      }
      else if (measMethod == MEASURE_SERIAL) {
        utl_IPinML ipins(iter.GetIPinML());
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
          setMeasure(
                hwc,
                *pinItr,
                timeoutPerPin,
                measType,
                measMode,
                actMeasRange,
                measSamples,
                measFieldModified);
        }
      }
    }
    else // i.e. when the serializer iterator is iterating pins and sites:
    {
        int  instance = iter.GetPinSRec().GetInstance();
        checkCache(
            instance,
            measType,
            measMode,
            actMeasRange,
            measSamples,
            measFieldModified);

        setMeasure(
            hwc,
            iter.GetPinSRec(),
            timeoutPerPin,
            measType,
            measMode,
            actMeasRange,
            measSamples,
            measFieldModified);
    }
  }
#ifdef TRACER_ON  
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::StartMeasure() end");
#endif  
}

void GX1_PPMU_PR_MEASURE_SETUP::startAtomicMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  utl_IPinMLIter       pinItr;
  MEASURE_METHOD       measMethod(PrMeasureMethod->GetCache());
  VI_MEASURE_TYPE      measType = st.MeasType;
  double const timeoutPerPin(PrTimeout->GetCache() / pins.GetNumPins());

   // Setup the serializer:
   UTL_SERIALIZER serializer (pins,
       (measType == VI_MEASURE_V) ? StartMeasureVCriteria: StartMeasureICriteria);
   serializer.SetInt(CRITERIA_ID_MEASMODE, st.MeasMode);
   UTL_SERIALIZER_PHX_ITER iter(serializer, true);
#ifdef TRACER_ON   
   pinItr = pins.Begin();
   Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
   Core::Resource rsrc(rsrcItem);
   Core::RegisterBus &rbus(rsrc.getRegisterBus());
   rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::startAtomicMeasure() begin");   
#endif   
   for (iter.Begin(); !iter.End(); ++iter)
   {
     VI_MEASURE_MODE measMode  = (VI_MEASURE_MODE)(iter.GetNewIntValue(CRITERIA_ID_MEASMODE));
     double actMeasRange       = iter.GetOldDoubleValue(CRITERIA_ID_MEASRANGE);
     unsigned measSamples      = iter.GetOldUnsignedValue(CRITERIA_ID_MEASSAMPLES);

     unsigned measFieldModified(0);
     if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
     {
       utl_IPinML ipins = iter.GetIPinML();
       for (pinItr = ipins.Begin(); !pinItr.End() &&
           (~(measFieldModified & ALL_MEAS_BITS)); ++pinItr)
           checkCache(
               (*pinItr).GetInstance(),
               measType,
               measMode,
               measFieldModified);
       setMeasure(
           hwc,
           iter,
           measType,
           measMode,
           actMeasRange,
           measSamples,
           measFieldModified);
     }
     else // i.e. when the serializer iterator is iterating pins and sites:
     {
       int  instance = iter.GetPinSRec().GetInstance();
       checkCache(
           instance,
           measType,
           measMode,
           measFieldModified);

       setMeasure(
           hwc,
           iter.GetPinSRec(),
           timeoutPerPin,
           measType,
           measMode,
           actMeasRange,
           measSamples,
           measFieldModified);
     }
  }
#ifdef TRACER_ON  
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::startAtomicMeasure() end");   
#endif  
}


void GX1_PPMU_PR_MEASURE_SETUP::setMeasureVRange(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter        pinItr;

  // Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
  FloatM1D actMeasRangeM1D(pins.GetNumPins());
  double   actMeasRange;
  if (st.Range.GetDataConfig() == SV_SCALAR_S)
  {
      promoteVMeasRange (st.Range.GetScalarValue(),actMeasRange);
      actMeasRangeM1D = actMeasRange;
  }
  else
  {
      utl_IRWFloatM1DIter  actMeasRangeItr(actMeasRangeM1D, pinItr);
      utl_IRFloatM1DIter   measRangeItr(st.Range, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
          promoteVMeasRange (*measRangeItr,*actMeasRangeItr);
  }

  // Setup the serializer:
  UTL_SERIALIZER serializer (pins, SetVRangeCriteria);
  serializer.SetDouble (CRITERIA_ID_RMEASRANGE, actMeasRangeM1D);
}


void GX1_PPMU_PR_MEASURE_SETUP::setMeasureIRange(utl_IPinML const &pins, UTL_VI_MEASURE_SETUP_STRUCT const &st)
{
  utl_IPinMLIter      pinItr;
  // Convert the measure range. Need to ensure the scalar nature is reflected in the SV.
  double               firstRange = MAXDOUBLE;
  bool                 isRangeScalar = true;
  double               actMeasRange;
  FloatM1D             actMeasRangeM1D(pins.GetNumPins());
  utl_IRWFloatM1DIter  actMeasRangeItr(actMeasRangeM1D, pinItr);
  utl_IRFloatM1DIter   measRangeItr(st.Range, pinItr);
#ifdef TRACER_ON
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasureIRange() begin");   
#endif  
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
  {
    int const inst((*pinItr).GetInstance());
    VI_FORCE_TYPE const forceType(PrForceType->GetCache(inst));
    double const iForceRange(PrIForceRange->GetCache(inst));
    if (forceType == VI_FORCE_V) {
      promoteMIRange(*measRangeItr, actMeasRange);
    } else {
      actMeasRange = iForceRange;
    }
    (*actMeasRangeItr)  = actMeasRange;

    if (firstRange == MAXDOUBLE) {
      firstRange = actMeasRange;
    } else if (firstRange != actMeasRange) {
      isRangeScalar = false;
    }
  }
  if (isRangeScalar) {
    actMeasRangeM1D = firstRange;
  }

  // Setup the serializer:
  UTL_SERIALIZER serializer (pins, SetIRangeCriteria);
  serializer.SetDouble (CRITERIA_ID_RMEASRANGE, actMeasRangeM1D);

  UTL_SERIALIZER_PHX_ITER iter(serializer, true);
  for (iter.Begin(); !iter.End(); ++iter)
  {
    VI_FORCE_TYPE forceType = (VI_FORCE_TYPE)(iter.GetOldIntValue(CRITERIA_ID_RFORCETYPE));
    actMeasRange                = iter.GetNewDoubleValue(CRITERIA_ID_RMEASRANGE);
    int const slot(iter.GetResource().getSlotId());
    // guarantee to have either GammaAndOld or OmegaAndNewer (but not both) on each segment
    bool const isSpearRevABorC(GX::GXDigitalSupport::IsSpearRevABorC(slot));

    Core::Register& reg = iter.GetRegister();

    setMeasIRange(
      reg,
      forceType,
      actMeasRange,
      isSpearRevABorC);
  }
#ifdef TRACER_ON
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasureIRange() end");   
#endif  
}


void GX1_PPMU_PR_MEASURE_SETUP::setMeasureSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;

  // TURNING SetSampleDelayCriteria for SetMeasureSamples
  // This block ensures that the serializer is destructed and everything gets cleaned up
  UTL_SERIALIZER serializer (pins, SetSampleModeCriteria);
  serializer.SetUnsigned (CRITERIA_ID_MEASSAMPLE,  st.Samples);
  UTL_SERIALIZER_PHX_ITER iter(serializer,true);
#ifdef TRACER_ON
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasureSamples() begin");   
#endif  
  for (iter.Begin(); !iter.End(); ++iter)
  {
    unsigned int measSamples = iter.GetNewUnsignedValue(CRITERIA_ID_MEASSAMPLE);
//    VI_MEASURE_MODE measMode  = (VI_MEASURE_MODE)(iter.GetOldIntValue(CRITERIA_ID_MEASMODE));
    Core::Register& reg = iter.GetRegister();
    setADCMeasureSamples(reg, measSamples);
  }
#ifdef TRACER_ON
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasureSamples() end");  
#endif  
}

void GX1_PPMU_PR_MEASURE_SETUP::measureAvgSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  utl_IPinMLIter       pinItr;
#ifdef TRACER_ON
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc1(rsrcItem);
  Core::RegisterBus &rbus(rsrc1.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::measureAvgSamples() begin");   
#endif  
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  double const timeoutPerPin(PrTimeout->GetCache() / pins.GetNumPins());

  VI_MEASURE_TYPE      measType =
      (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
       st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? VI_MEASURE_I: VI_MEASURE_V;
  VI_MEASURE_MODE     measMode =
      (st.Task == UTL_VI_MEASURE_VAVERAGE_TASK ||
       st.Task == UTL_VI_MEASURE_IAVERAGE_TASK) ? VI_MEASURE_AVERAGE: VI_MEASURE_SAMPLES;

  // Setup the serializer:
  UTL_SERIALIZER serializer (pins,
      (measType == VI_MEASURE_V) ?
          ((measMode == VI_MEASURE_AVERAGE) ?
              MeasureVAverageCriteria: MeasureVSamplesCriteria):
          ((measMode == VI_MEASURE_AVERAGE) ?
              MeasureIAverageCriteria: MeasureISamplesCriteria));
  UTL_SERIALIZER_PHX_ITER iter(serializer, true);
  for (iter.Begin(); !iter.End(); ++iter)
  {
    double actMeasRange       = iter.GetOldDoubleValue(CRITERIA_ID_MEASRANGE);
    unsigned measSamples      = iter.GetOldUnsignedValue(CRITERIA_ID_MEASSAMPLES);

    unsigned measFieldModified(0);
    if (iter.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
    {
      utl_IPinML ipins = iter.GetIPinML();
      for (pinItr = ipins.Begin(); !pinItr.End() &&
          (~(measFieldModified & ALL_MEAS_BITS)); ++pinItr)
          checkCache((*pinItr).GetInstance(),
              measType,
              measMode,
              measFieldModified);
      setMeasure(
          hwc,
          iter,
          measType,
          measMode,
          actMeasRange,
          measSamples,
          measFieldModified);
    }
    else // i.e. when the serializer iterator is iterating pins:
    {
      int  instance = iter.GetPinSRec().GetInstance();
      checkCache(
          instance,
          measType,
          measMode,
          measFieldModified);

      setMeasure(
          hwc,
          iter.GetPinSRec(),
          timeoutPerPin,
          measType,
          measMode,
          actMeasRange,
          measSamples,
          measFieldModified);
    }
  }
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
  // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    Core::RegisterBus &regBus(sItr.getRegisterBus());
    reg.setResource(*sItr);

    unsigned int timeout_us = 100e6;
    bool timeoutStatus = waitForADCMeasure(hwc, reg, timeout_us);
    if (timeoutStatus) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "ADC measure timeout: GX1_PPMU_PR_MEASURE_SETUP::measureAvgSamples.",
        NO_SITES,
        UTL_VOID,
        __FILE__,
        __LINE__);
      return;
    }
  }
#ifdef TRACER_ON
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::measureAvgSamples() end");   
#endif  
}


void GX1_PPMU_PR_MEASURE_SETUP::setMeasIRange(
  Core::Register& reg,
  VI_FORCE_TYPE forceType,
  double const & actualMeasRange,
  bool isSpearRevABorC)
{
  if (isSpearRevABorC) {
    // Beta/Gamma:
    // set measure range
    if (forceType == VI_FORCE_V) {
      // if forcing voltage and irange is 2mA or 50mA, enable both high and low voltage clamps
      unsigned int iRangeBit = getFIMIRangeSelBit(actualMeasRange);
      if (iRangeBit >= BitIRANGE_2mA) {
        reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE);
        reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE);
      }
    } else {
      // if forcing current, enable high voltage clamp only
      reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE);
    }
  }

  setFIMIRange(reg, actualMeasRange);

  if (isSpearRevABorC) {
    // Beta/Gamma:
    if (forceType == VI_FORCE_V) {
      // If forcing voltage and irange is 2uA, 20uA, or 200uA, Disable high and low voltage clamps
      unsigned int iRangeBit = getFIMIRangeSelBit(actualMeasRange);
      if (iRangeBit <= BitIRANGE_200uA) {
        reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE | PE::PMU_FI_VCL_CLL_DIS);
        reg.write(PE::PMU_FI_VCH, PE::PMU_FI_VCH_CLH_DIS_WE | PE::PMU_FI_VCH_CLH_DIS);
      }
    } else {
      // if forcing current, disable low voltage clamp only
      reg.write(PE::PMU_FI_VCL, PE::PMU_FI_VCL_CLL_DIS_WE | PE::PMU_FI_VCL_CLL_DIS);
    }
  }
}

void GX1_PPMU_PR_MEASURE_SETUP::checkCache(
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

void GX1_PPMU_PR_MEASURE_SETUP::checkCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double const & actualMeasRange,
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



void GX1_PPMU_PR_MEASURE_SETUP::setMeasure(
  Core::HWContext & hwc,
  UTL_SERIALIZER_PHX_ITER & iter,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double const & actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
  const Core::Resource rsrc(iter.GetResource());
#ifdef TRACER_ON  
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasure() begin");   
#endif  
  //CoutResStatus("GX1_PPMU_PR_MEASURE_SETUP start", iter );

  // utl_IPinML pins = iter.GetIPinML();
  // const Core::Resource rsrc_all(pins.GetFilteredTesterBusResource());

  double const timeout(PrTimeout->GetCache());
  //cout << "GX1_PPMU_PR_MEASURE_SETUP getNumResourceItems " << rsrc.getNumResourceItems() << endl;
  //cout << "GX1_PPMU_PR_MEASURE_SETUP timeout  " <<  timeout << ", Samples "  << measSamples << endl;

  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    //CoutRes(segItr);

    hwc.getRegister().setResource(*segItr);  // Assure HWC references our instrument.
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::RegisterBus &regBus(segItr.getRegisterBus());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.

    unsigned int timeout_us = static_cast<unsigned int>(static_cast<int>(timeout * 1e6));

    bool timeoutStatus = waitForADCMeasure(hwc, reg, timeout_us);
    if (timeoutStatus) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "ADC measure timeout: GX1_PPMU_PR_MEASURE_SETUP::setMeasure.",
        NO_SITES,
        UTL_VOID,
        __FILE__,
        __LINE__);
      return;
    }

    // set measure mode
    setMIMVMode(reg,measType);

    setADCMuxConnection(reg,measType);

    // set measure range
    // select current range if a current measurement; otherwise, only one voltage measure range
   if (measFieldModified & MEAS_RANGE_BIT && measType == VI_MEASURE_I)
       setFIMIRange(reg, actualMeasRange);

    // set measure samples
    setADCMeasureSamples(reg, measSamples);
  }

  DelayManager->WaitForSystem(); // waiting of end of compensation settlingTime

  for(Core::SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    hwc.getRegister().setResource(*segItr);  // Assure HWC references our instrument.
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    Core::RegisterBus &regBus(segItr.getRegisterBus());
    Core::Register &reg(hwc.getRegister());
    reg.setResource(*segItr); // Select all active pins/adcs and set mode / sample size.

    // reset the measure register
    reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));

    // trigger this channel adc to do measure.
    reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO);
  }
#ifdef TRACER_ON
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasure() end");   
#endif  
//  CoutResStatus("GX1_PPMU_PR_MEASURE_SETUP end", iter );
}


void GX1_PPMU_PR_MEASURE_SETUP::setMeasure(
  Core::HWContext & hwc,
  const utl_PinSRec& pin,
  double             timeoutPerPin,
  VI_MEASURE_TYPE    measType,
  VI_MEASURE_MODE    measMode,
  double const &     actualMeasRange,
  unsigned int       measSamples,
  unsigned int       measFieldModified)
{
  timeoutPerPin = 100e-6 + 22e-6*measSamples;// 100uS is for one adc reading
 // cout << " --  utl_PinSRec GX1_PPMU_PR_MEASURE_SETUP::setMeasure\n";
  const Core::Resource rsrc(pin.GetTesterBusResourceItem());
  Core::HWContext::ResourcePusher pushit(hwc, rsrc);
#ifdef TRACER_ON  
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasure() begin");   
#endif
  // Push resource into the context for access.
    
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource()); // Assure HWC references our instrument.
 //     cout << (*rItr).getRegisterBus().getName() << " rItr:" << *rItr << endl;
    unsigned int timeout_us = static_cast<unsigned int>(static_cast<int>(timeoutPerPin *1e6));

  Core::HwStatus::ItemPtr adcBusy(reg.getStatusItem("ADC_BUSY").get());
  Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
  if (!hwc.isSimMode())
    adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear),timeout_us);
  reg.waitForTag(adcTag);

  setMIMVMode(reg,measType);

  setADCMuxConnection(reg,measType);

  // set measure range
  // select current range if a current measurement; otherwise, only one voltage measure range
  if (measFieldModified & MEAS_RANGE_BIT && measType == VI_MEASURE_I)
    setFIMIRange(reg, actualMeasRange);

  // set measure samples
  setADCMeasureSamples(reg, measSamples);

  DelayManager->WaitForSystem(); // waiting of end of compensation settlingTime

  // reset the measure register
  reg.write(PMU_ADC, (PMU_ADC_TRIGGERED | PMU_ADC_ADC_READ_WE));

  reg.write(PMU_ADC_CSR, PMU_ADC_CSR_GO);
#ifdef TRACER_ON  
  rbus.tracerMark("GX1_PPMU_PR_MEASURE_SETUP::setMeasure() end");   
#endif  
}

/*******************************************************
*****               Compensation Section                    ****
*******************************************************/
class GX1_PPMU_PR_BANDWIDTHV_SETUP: public UTL_PROPERTY_STRUCT_PINML
{
      enum BandwidthSetupCriteria
      {
        CRITERIA_ID_COMP_TYPE,  // new value for Compensation Type
        CRITERIA_ID_LOAD       // new value for Load
      };

      UTL_SERIALIZE_CRITERIA m_Criteria;

public:
  GX1_PPMU_PR_BANDWIDTHV_SETUP(VI_PR propertyID, UTL_PROPERTY_DESCRIPTION usageFlags,
                               UTL_PROPERTY *prCompVType, UTL_PROPERTY *prCompVCLoad)
      : UTL_PROPERTY_STRUCT_PINML( propertyID, usageFlags)
  {
   // Configure the serialization criteria for BandwidthV Setup
    m_Criteria.AddInt(CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, prCompVType);
    m_Criteria.AddDouble(CRITERIA_ID_LOAD, UTL_CRITERION_SCALAR, prCompVCLoad);
  }

  bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
  void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
private:
};

bool GX1_PPMU_PR_BANDWIDTHV_SETUP::Validate (const utl_IPinML & pins,
                                     const UTL_GENERIC_STRUCT & value) const
{
  const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;

  if(st.Task == UTL_VI_BANDWIDTHV_TASK)
  {
      if (!propMgr->ValidateProperty (VI_PR_COMPENSATIONV_TYPE,pins, st.CompensationType))
          return false;
      return true;
  }
  else
  {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "Unsupported compensation API",
          NO_SITES, UTL_VOID, __FILE__, __LINE__);
  }
  return false;
}

void GX1_PPMU_PR_BANDWIDTHV_SETUP::Write (const utl_IPinML & pins,const UTL_GENERIC_STRUCT & value)
{
  const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
  utl_IPinMLIter   pinItr;
  switch (st.Task)
  {
    case  UTL_VI_BANDWIDTHV_TASK:
    {
      UTL_SERIALIZER serializer(pins, m_Criteria);
      serializer.SetInt(CRITERIA_ID_COMP_TYPE, st.CompensationType);
      serializer.SetDouble(CRITERIA_ID_LOAD, st.Load);
      UTL_SERIALIZER_ITER iter(serializer, true);
      for (iter.Begin(); !iter.End(); ++iter) {
        const VI_COMPENSATION_TYPE compType = (UTL::VI_COMPENSATION_TYPE) iter.GetNewIntValue(CRITERIA_ID_COMP_TYPE);
        const double cLoad = iter.GetNewDoubleValue(CRITERIA_ID_LOAD);
      }
    }
  }
}


/*******************************************************
*****               Misc Section                    ****
*******************************************************/

void GX1_PPMU_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  double const timeout(PrTimeout->GetCache());
 /* Core::HWContext hwc;
  const Core::Resource rsrc(pins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
  // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    Core::RegisterBus &regBus(sItr.getRegisterBus());
    reg.setResource(*sItr);

    unsigned int timeout_us = timeout*1e6;
    bool timeoutStatus = waitForADCMeasure(hwc, reg, timeout_us);
    if (timeoutStatus) {
      // add status info to value parameter
    }
  }*/

  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    int const inst((*pinItr).GetInstance());
    unsigned int samples(MIN_MEASURE_SAMPLES);
    VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
    *valueItr = waitForMeasure2(hwc, *pinItr, timeout);
  }
}


void GX1_PPMU_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*valueItr) = false;
}

void GX1_PPMU_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
  utl_IPinMLIter pinItr;
  utl_IRWIntM1DIter alarmItr (st.Alarms, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*alarmItr) = VI_ALARM_NONE;
}

void GX1_PPMU_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter creditItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*creditItr) = DEFAULT_DUTY_CYCLE_CREDIT;
}

void GX1_PPMU_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
  int val(value);
  utl_IPinMLIter pinItr;
#ifdef TRACER_ON  
  pinItr = pins.Begin();
  Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
  Core::Resource rsrc(rsrcItem);
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_INITIALIZE::Write() begin");
#endif
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst = (*pinItr).GetInstance();
    setInit(*pinItr);

    // Config/Connect
    PrConnectPath->SetCache (inst, UTL::VI_DISCONNECTED);
    PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
    PrLsConnectMode->SetCache(inst, VI_MODE_LOCAL);
    PrSwitchMode->SetCache (inst, VI_SWITCH_HOT);

    // Clamp/Force
    PrVClampMin->SetCache (inst, DEFAULT_VCLAMP_NEG);
    PrVClampMax->SetCache (inst, DEFAULT_VCLAMP_POS);
    PrVForce->SetCache (inst, DEFAULT_VOLTAGE);
    PrVForceRange->SetCache (inst, DEFAULT_VFORCE_RANGE);
    PrIForce->SetCache (inst, DEFAULT_CURRENT);
    PrIForceRange->SetCache (inst, MAX_FI_RANGE);

    PrCompVType->SetCache (inst, VI_COMP_MIN_SETTLING_TIME);
    PrCompVCLoad->SetCache (inst, 0);

    // Measure
    PrMeasureInvalid->SetCache(inst, DEFAULT_INVALID_MEASURE_VALUE);
    PrMeasureType->SetCache(inst, VI_MEASURE_I);
    PrMeasureIRange->SetCache(inst, MAX_MI_RANGE);
    PrMeasureVRange->SetCache(inst, DEFAULT_VMEAS_RANGE);
    PrMeasureMode->SetCache(inst, VI_MEASURE_AVERAGE);
    PrMeasureSamples->SetCache(inst, DEFAULT_MEASURE_SAMPLES);
    PrMeasureDelay->SetCache(inst, MEASURE_DELAY_MIN);
    PrMeasureFilterType->SetCache(inst, VI_FILTER_BYPASS);
  }
#ifdef TRACER_ON
  rbus.tracerMark("GX1_PPMU_PR_INITIALIZE::Write() end");
#endif  
}

void GX1_PPMU_PR_INITIALIZE::setInit(const utl_PinSRec& pin)
{
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  const Core::Resource rsrc(pin.GetTesterBusResourceItem());
#ifdef TRACER_ON  
  Core::RegisterBus &rbus(rsrc.getRegisterBus());
  rbus.tracerMark("GX1_PPMU_PR_INITIALIZE::setInit() begin");
#endif  
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the context for access.
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);

    Core::Register &reg(hwc.getRegister());
    reg.setResource(*sItr);

    // Config/Connect Section
    pmuDisconnect(reg);
    setFIFVMode(reg,VI_FORCE_V);
    setMIMVMode(reg,VI_MEASURE_V);
    setADCMuxConnection(reg,VI_MEASURE_UNDEFINED);
    // Clamp/Force Section

    // force max vclamp
    setVClampHi(reg,DEFAULT_VCLAMP_POS);
    setVClampLo(reg,DEFAULT_VCLAMP_NEG);

    // select a current force range
    setFIMIRange(reg, MAX_FI_RANGE);

    // force 0A current
    forceCurrent(reg,DEFAULT_CURRENT,MAX_FI_RANGE);

    // voltage
    forceVoltage(reg,DEFAULT_VOLTAGE);

    // Measure Section
    setADCMeasureSamples(reg, DEFAULT_MEASURE_SAMPLES);
    // reset the measure register
    //reg.write(PMU_ADC, (PMU_ADC_ADC_READ_WE | PMU_ADC_ADC_READ_RESET));
  }
#ifdef TRACER_ON
  rbus.tracerMark("GX1_PPMU_PR_INITIALIZE::setInit() end");
#endif
}

bool GX1_PPMU_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  //* - Not supported, but no fault will be set.
  return true;
}


void GX1_PPMU_PR_RAILSV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  //* - Not supported, but no fault will be set.
}

class GX1_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
{
public:
    GX1_PR_TRIGGER_CONNECT():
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
                    "Triggers are not supported by GX1 PPMU.",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
                return false;
        }
    }
};

//-----------------------------------------------------------------
//-----------------------           Read output resistance
//-----------------------------------------------------------------
class GX1_PPMU_PR_READ_OUTPUT_RESISTANCE: public UTL_PROPERTY_FLOAT_PM1D {
public:
    GX1_PPMU_PR_READ_OUTPUT_RESISTANCE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxChannels)
        : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxChannels, 0.0 )  {}
    void Read (const utl_IPinML& pins,   FloatM1D& invalue  )
    {
        utl_IPinMLIter piter;
        utl_IRWFloatM1DIter viter (invalue, piter);
        for (piter = pins.Begin(); !piter.End(); piter++)
        {
            unsigned int chNum     = (*piter).GetBoardChannel();
            const Core::Resource rsrc(piter->GetTesterBusResourceItem());
            PHX_GX1::GX1BoardCalData &caldata(PHX_GX1::GX1BoardCalData::reference(rsrc.getInstrInfo(),
              Core::InstrCal::PREVIOUS_CALMODE));
            *viter = caldata.pathRes.getElement()[chNum].getD();
        }
    }
};



int GX1_PPMU_DRIVER::hwTypeGX1 = 0;
int GX1_PPMU_DRIVER::hwTypeGX1_256 = 0;
int GX1_PPMU_DRIVER::hwTypeGX1_SPEARLET = 0;


// GX1_PPMU_DRIVER class
GX1_PPMU_DRIVER::GX1_PPMU_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  // Register same HWtype as in idrivers//multiwave and idrivers/dig/multiwave
  hwTypeGX1= RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1, UTL_PHX_DIGITAL_TYPE_GX1);
  hwTypeGX1_256= RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_256, UTL_PHX_DIGITAL_TYPE_GX1);
  hwTypeGX1_SPEARLET = RegisterHardwareType(LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET, UTL_PHX_DIGITAL_TYPE_GX1);

  propMgr = GetPropertyManager();
}




////////////////////////////////////////////////////////////////////////
//
//      GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class GX1_PPMU_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

  GX1_PPMU_GDT_Instrument(int hw_type) : UTL_VI_GDT_Instrument(hw_type) { }

  ~GX1_PPMU_GDT_Instrument() { }

  virtual void InitializeSpecific(void);

};

void GX1_PPMU_GDT_Instrument::InitializeSpecific( void )
{
  const char *xmlFile = "GX1_PPMU.xml" ;

  //  register the GDT panel for the hardware types
  //
  int hwType = GetHardwareType();
  if( hwType == GX1_PPMU_DRIVER::GetHWTypeGX1() )
      RegisterPanel( DRIVER_NAME, VI_GDT_PANEL_MAIN,
                     new UTL_GDT_PANEL( "GDT_GX1_PPMU_Link", xmlFile, LTXC::UTL_PHX_HWTYPE_GX1, hwType ) );
  else if( hwType == GX1_PPMU_DRIVER::GetHWTypeGX1_256() )
      RegisterPanel( DRIVER_NAME, VI_GDT_PANEL_MAIN,
                     new UTL_GDT_PANEL( "GDT_GX1_PPMU_Link", xmlFile, LTXC::UTL_PHX_HWTYPE_GX1_256, hwType ) );
  else if ( hwType == GX1_PPMU_DRIVER::GetHWTypeGX1_SPEARLET() )
      RegisterPanel( DRIVER_NAME, VI_GDT_PANEL_MAIN,
                     new UTL_GDT_PANEL( "GDT_GX1_PPMU_Link", xmlFile, LTXC::UTL_PHX_HWTYPE_GX1_SPEARLET, hwType ) );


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

/*
  //    connect LS mode enums
  //
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL",  VI_MODE_LOCAL);  // LOCAL
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE); // REMOTE
*/
  //    measure method enums
  //
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL); //   PARALLEL
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);   //   SERIAL

  //    measure types
  //
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_I", VI_MEASURE_I); // MEASURE I
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V", VI_MEASURE_V); // MEASURE V

}

void GX1_PPMU_DRIVER::Initialize(UTL_DRIVER_MODE mode )
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  const std::string &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int maxChannels(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD);

  // resources already registered in idrivers/awg/multiwave and idrivers/dig/multiwave
  // Register properties here.

  //--------Config/Connect

  // individual properties
  RegisterProperty (PrConfigV = new GX1_PPMU_PR_CONFIG_V(
    VI_PR_CONFIG_V, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty (PrConfigI = new GX1_PPMU_PR_CONFIG_I(
    VI_PR_CONFIG_I, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty (PrConfigMode = new GX1_PPMU_PR_CONFIG_MODE(
    VI_PR_CONFIG_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  // structure properties
  RegisterProperty (new GX1_PPMU_PR_CONFIG_SETUP(
    VI_PR_CONFIG_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  RegisterProperty(PrCompVType = new GX1_PPMU_COMPENSATIONV_TYPE(
      VI_PR_COMPENSATIONV_TYPE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrForceType = new GX1_PPMU_PR_FORCE_TYPE(
    VI_PR_FORCE_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));


  // individual properties
  RegisterProperty(PrConnectPath = new GX1_PPMU_PR_CONNECT_PATH(
    VI_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  PrSavedConnectPath = new GX1_PPMU_PR_SAVED_CONNECT_PATH((VI_PR) 0, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxChannels);   
  RegisterProperty(PrHsConnectMode = new GX1_PPMU_PR_HS_CONNECT_MODE(
    VI_PR_HS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrLsConnectMode = new GX1_PPMU_PR_LS_CONNECT_MODE(
    VI_PR_LS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrSwitchMode = new GX1_PPMU_PR_SWITCH_MODE(
    VI_PR_SWITCH_MODE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxChannels));
  RegisterProperty(PrGateState = new GX1_PPMU_PR_GATE_STATE(
    VI_PR_GATE_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxChannels));

  //--------Clamp/Force

  // individual properties for Clamp
  RegisterProperty(PrIClampMin = new GX1_PPMU_PR_ICLAMP_MIN(
    VI_PR_ICLAMP_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrIClampMax = new GX1_PPMU_PR_ICLAMP_MAX(
    VI_PR_ICLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrVClampMin = new GX1_PPMU_PR_VCLAMP_MIN(
    VI_PR_VCLAMP_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));
  RegisterProperty(PrVClampMax = new GX1_PPMU_PR_VCLAMP_MAX(
    VI_PR_VCLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));

  // individual properties for Force
  RegisterProperty(PrVForce = new GX1_PPMU_PR_VFORCE(
    VI_PR_VFORCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrIForce = new GX1_PPMU_PR_IFORCE(
    VI_PR_IFORCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrVForceRange = new GX1_PPMU_PR_VFORCE_RANGE(
    VI_PR_VFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrIForceRange = new GX1_PPMU_PR_IFORCE_RANGE(
    VI_PR_IFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxChannels));

  //--------Measure

  RegisterProperty( new GX1_PPMU_PR_MEASURE_CLEAR(
    VI_PR_MEASURE_CLEAR,
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));

  // individual properties
  RegisterProperty(PrMeasureInvalid = new GX1_PPMU_PR_INVALID_MEASURE_VALUE(
    VI_PR_INVALID_MEASURE_VALUE,
    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));
  RegisterProperty(PrMeasureType = new GX1_PPMU_PR_MEASURE_TYPE(
    VI_PR_MEASURE_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureVRange = new GX1_PPMU_PR_MEASURE_VRANGE(
    VI_PR_MEASURE_VRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureIRange = new GX1_PPMU_PR_MEASURE_IRANGE(
    VI_PR_MEASURE_IRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureMode = new GX1_PPMU_PR_MEASURE_MODE(
    VI_PR_MEASURE_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureSamples = new GX1_PPMU_PR_MEASURE_SAMPLES(
    VI_PR_MEASURE_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY ), maxChannels));
  RegisterProperty(PrMeasureDelay = new GX1_PPMU_PR_MEASURE_DELAY(
    VI_PR_MEASURE_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureMethod = new GX1_PPMU_PR_MEASURE_METHOD(
    VI_PR_MEASURE_METHOD, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty(PrMeasureFilterType = new GX1_PPMU_PR_MEASURE_FILTER_TYPE(
    VI_PR_MEASURE_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrMeasureFilterFreq = new GX1_PPMU_PR_MEASURE_FILTER_FREQUENCY(
    VI_PR_MEASURE_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));

  RegisterProperty(PRMeasureSamplesAverageCount = new GX1_PPMU_PR_MEASURE_SAMPLES_AVERAGE_COUNT(
    VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxChannels));

  // structured properties
  // VI_PR_MEASURE_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  RegisterProperty(new GX1_PPMU_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & MEASURE_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
                                                 PrMeasureType, PrMeasureMode, PrMeasureVRange, PrMeasureIRange, PrMeasureSamples, PrMeasureDelay, PrForceType/*, PrMeasureFilterFreq, PrMeasureFilterType*/));
  RegisterProperty(new GX1_PPMU_PR_READ_MEASURE_AVERAGE(
    VI_PR_READ_MEASURE_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | ((getThreadEnaBits() & READ_MEASURE) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)), maxChannels));
  RegisterProperty(new GX1_PPMU_PR_READ_MEASURE_COUNT(
    VI_PR_READ_MEASURE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxChannels));

  // initialize/clear/invalid
  // VI_PR_MEASURE_INITIALIZE registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  RegisterProperty(new GX1_PPMU_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE | ((getThreadEnaBits() & MEASURE_INITIALIZE) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
                                                      PrMeasureType, PrMeasureIRange, PrMeasureSamples));

  // VI_PR_CONNECT_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  RegisterProperty(PrConnectSetup = new GX1_PPMU_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & CONNECT_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
                                                 PrConnectPath, PrHsConnectMode, PrForceType, PrCompVType, PrMeasureIRange, PrIForceRange));
  RegisterProperty (new GX1_PPMU_PR_SURETEST_SUPPORT(VI_PR_SURETEST_SUPPORT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE|UTL_PROPERTY_WITHOUT_GLOBAL_SS| (getThreadEnaBits() & CONNECT_SETUP ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL))));
  
  // VI_PR_FORCEV_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  RegisterProperty(new GX1_PPMU_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & FORCEV_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
                                                PrForceType, PrVForce, PrMeasureIRange, PrConnectPath, PrCompVType));
  // VI_PR_FORCEI_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  RegisterProperty(new GX1_PPMU_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | ((getThreadEnaBits() & FORCEI_SETUP) ? UTL_PROPERTY_THREAD_SAFE : UTL_PROPERTY_NORMAL)),
                                                PrForceType, PrIForce, PrIForceRange, PrMeasureIRange, PrVClampMin, PrVClampMax, PrConnectPath, PrCompVType));


  //--------Compensation
  RegisterProperty(new GX1_PPMU_PR_DEFAULT_BANDWIDTH(
    VI_PR_DEFAULT_BANDWIDTH, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty(PrCompVCLoad = new GX1_PPMU_COMPENSATIONV_CLOAD(
      VI_PR_COMPENSATIONV_CLOAD,(UTL_PROPERTY_DESCRIPTION) UTL_PROPERTY_CACHE_ONLY, maxChannels));

  // VI_PR_BANDWIDTHV_SETUP registered after all other dependent properties that it uses (since it contains criteria requiring valid properties)
  RegisterProperty(new GX1_PPMU_PR_BANDWIDTHV_SETUP(VI_PR_BANDWIDTHV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY /*| UTL_PROPERTY_THREAD_SAFE*/),
                                                    PrCompVType, PrCompVCLoad));


  //--------Misc

  RegisterProperty(PrTimeout = new GX1_PPMU_PR_TIMEOUT(
    VI_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty (new GX1_PPMU_PR_WAIT(
    VI_PR_WAIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty (new GX1_PPMU_PR_WAIT_FOR_CHARGE(
    VI_PR_WAIT_FOR_CHARGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty(new GX1_PPMU_PR_ALARM_STATUS(
    VI_PR_ALARM_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new GX1_PPMU_PR_DUTY_CYCLE_CREDIT(
    VI_PR_DUTY_CYCLE_CREDIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxChannels));
  RegisterProperty(PrRailMax = new GX1_PPMU_PR_VRAIL_MAX(
    VI_PR_VRAIL_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty(PrRailMin = new GX1_PPMU_PR_VRAIL_MIN(
    VI_PR_VRAIL_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxChannels));
  RegisterProperty ( new GX1_PPMU_PR_READ_OUTPUT_RESISTANCE (
    VI_PR_READ_OUTPUT_RESISTANCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS), maxChannels));
  RegisterProperty(PrAccuracy = new GX1_PPMU_PR_ACCURACY(
    VI_PR_ACCURACY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxChannels));

  RegisterProperty(new GX1_PPMU_PR_RAILSV_SETUP(
    VI_PR_RAILSV_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty (new GX1_PPMU_PR_INITIALIZE(
    VI_PR_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE /*| UTL_PROPERTY_THREAD_SAFE*/)));

  RegisterProperty (PrConnectStateABUS = new GX1_PR_CONNECT_STATE_ABUS(
    VI_PR_CONNECT_STATE_ABUS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxChannels));


  RegisterProperty (new GX1_PR_ABUS_CONNECT_QUERY());
  RegisterProperty (new GX1_PR_ABUS_CONNECT_SETUP());
 
  RegisterProperty(new GX1_PR_TRIGGER_CONNECT());

  // Levels object and pin type support
  RegisterProperty (new VI_LEVELS_INTERPRETER   (this, hwTypeGX1));
//   RegisterProperty (new VI_LEVELS_INTERPRETER   (this, hwTypeGX1_256));  TODO, HELP, Is this needed for all supported hardware types?
  RegisterProperty (new VI_PIN_TYPE_INTERPRETER (this, hwTypeGX1));
//   RegisterProperty (new VI_PIN_TYPE_INTERPRETER (this, hwTypeGX1_256));  TODO, HELP, Is this needed for all supported hardware types?
  RegisterProperty (new VI_MCL_EXECUTIVE    (this, hwTypeGX1));
//   RegisterProperty (new VI_MCL_EXECUTIVE    (this, hwTypeGX1_256));  TODO, HELP, Is this needed for all supported hardware types?

  InitializeDeviceSetup();
  //    register the GDT instrument for the hardware type
  //
  RegisterGDTInstrument(new GX1_PPMU_GDT_Instrument(hwTypeGX1));
  RegisterGDTInstrument(new GX1_PPMU_GDT_Instrument(hwTypeGX1_256));
  RegisterGDTInstrument(new GX1_PPMU_GDT_Instrument(hwTypeGX1_SPEARLET));
}

void GX1_PPMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1_256);
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, LTXC::UTL_PHX_BOARD_NAME_GX1_SPEARLET);
}

void GX1_PPMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  switch (driver_event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;){
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    }
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    // should not initialize caches here since no hardware initialize
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    // should not initialize caches here since no hardware initialize
    setDUTSafeModeForRemoteSenseOddRsrc();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    // hardReset() is called to write reset register on board
    // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}


