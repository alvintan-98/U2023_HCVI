///////////////////////////////////////////////////////
// PPMU driver for MULTIWAVE on Diamond
///////////////////////////////////////////////////////

#ifndef FLT_MAX
#  define FLT_MAX   1.7e+38         /* max value */
#endif

#ifndef MAXDOUBLE
#  define MAXDOUBLE FLT_MAX
#endif

//#define HW_DEBUG

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "multiwave_ppmu.h"
#include "dev/UTLLevelsDriverSupport.h"


#include "CSCMultiWaveType.h"
#include "CSCMultiWaveTypeMux.h"
#include "CSCMultiWaveTypePmu.h"
#include <cmath>
#include "target_name.h"

#include "testerbus/manager/TesterBusIf.h"
#include "Profiler/Region_Timer.hxx"

namespace {
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;

  StringS const emptyStr("");
  char const TYPE_NAME[] = "MULTIWAVE";
  csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_MULTI_WAVE);

  const double MAX_VOLTAGE(15.0);                  // +15.0 V
  const double MIN_VOLTAGE(-5.0);                  // -5.0 V
  const double MAX_CURRENT(0.025);                 // +25 mA
  const double MIN_CURRENT(-0.025);                // -25 mA
  const double MAX_VRANGE(14.4);                   // +14.4 V
  const double MIN_VRANGE(-4.4);                   // -4.4 V
  const double MAX_IRANGE(MAX_CURRENT);            // +25 mA
  const double MIN_IRANGE(MIN_CURRENT);            // -25 mA
  const double MAX_VCLAMP_POS(MAX_VOLTAGE);        // +15.0 V
  const double MIN_VCLAMP_POS(0.0);                // 0 V
  const double MAX_VCLAMP_NEG(0.0);                // 0 V
  const double MIN_VCLAMP_NEG(MIN_VOLTAGE);        // -5.0 V
  const double MAX_ICLAMP(MAX_CURRENT);            // +25 mA
  const double MIN_ICLAMP(MIN_CURRENT);            // -25 mA
  const double DEFAULT_VCLAMP_POS(MAX_VCLAMP_POS); // +15.0 V
  const double DEFAULT_VCLAMP_NEG(MIN_VCLAMP_NEG); // -5.0 V
  const double DEFAULT_VOLTAGE(0.0);               // 0 V
  const double DEFAULT_CURRENT(0.0);               // 0 mA
  const double DEFAULT_VRANGE(MAX_VRANGE);         // +14.4 V
  const double DEFAULT_IRANGE(MAX_IRANGE);         // +25 mA
  const double MAX_INIT(0.0);
  const double MIN_INIT(0.0);
  double const MW_FORCEV_LSB(20.0 / 65535.0);

  const double VRANGE_7p5V(7.5);                   // 7.5 V
  const double VRANGE_7p5V_MAX(7.5);               // 7.5 V
  const double VRANGE_7p5V_MIN(-2.5);              // -2.5 V
  const double VRANGE_15V(MAX_VRANGE);             // 14.4 V
  const double VRANGE_15V_MAX(MAX_VRANGE);         // 14.4 V
  const double VRANGE_15V_MIN(MIN_VRANGE);         // -4.4 V

  const double IRANGE_2uA(0.000002);     // 2 uA
  const double IRANGE_20uA(0.000020);    // 20 uA
  const double IRANGE_200uA(0.000200);   // 200 uA
  const double IRANGE_2mA(0.002000);     // 2 mA
  const double IRANGE_25mA(0.025000);    // 25 mA

  const unsigned int MAX_MEASURE_SAMPLES(65535);
  const unsigned int MIN_MEASURE_SAMPLES(1);  // min average sample count
  const unsigned int DEFAULT_MEASURE_SAMPLES(1);
  const double DEFAULT_INVALID_MEASURE_VALUE(UTL_FAIL_VALUE);
  const double DEFAULT_FILTER_FREQUENCY(0.0); // TBD: need to figure out the value
  const double MEASURE_DELAY(5e-6); // TBD: delay between raw samples

  const int    INVALID_SYNCREF_LINE(-1);

  const double MIN_TIMEOUT(0.0);
  const double MAX_TIMEOUT(120.0);
  const double DEFAULT_TIMEOUT(1.0);
  const double DEFAULT_DUTY_CYCLE_CREDIT(1.0);
  const useconds_t   MIN_STEP_DELAY(5);    // 5 micro sec
  const useconds_t   MAX_STEP_DELAY(5000); // 5 mili sec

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

  double const getForceILsb(double const &actualRange) {
    static double const lsbFactor(20.2 / 18.0 / 32767.0);
    return actualRange * lsbFactor;
  }

  CSC::DMD::CSCForceMode getForceMeasMode(VI_FORCE_TYPE forceType, VI_MEASURE_TYPE measType)
  {
    CSC::DMD::CSCForceMode mode;
    if (forceType == VI_FORCE_V) {
      if (measType == VI_MEASURE_I)
        mode = CSC::DMD::VFIM;
      else
        mode = CSC::DMD::VFVM;
    } else {
      if (measType == VI_MEASURE_I)
        mode = CSC::DMD::IFIM;
      else
        mode = CSC::DMD::IFVM;
    }
    return mode;
  }

  bool promoteForceRange(
    VI_FORCE_TYPE forceType,
    double const & range,
    double & actualRange)
  {
    if (forceType == VI_FORCE_I) {
      double const rng(fabs(range));
      if (     rng <= IRANGE_2uA)
        actualRange = IRANGE_2uA;
      else if (rng <= IRANGE_20uA)
        actualRange = IRANGE_20uA;
      else if (rng <= IRANGE_200uA)
        actualRange = IRANGE_200uA;
      else if (rng <= IRANGE_2mA)
        actualRange = IRANGE_2mA;
      else if (rng <= IRANGE_25mA)
        actualRange = IRANGE_25mA;
      else {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "This force current range is supported on the MWPPMU.",
          NO_SITES,
          FloatS(range),
          __FILE__,
          __LINE__);
        return false;
      }
    } else {
      //if (range <= VRANGE_7p5V_MAX && range >= VRANGE_7p5V_MIN)
      //  actualRange = VRANGE_7p5V;
      //else
      if (range <= VRANGE_15V_MAX && range >= VRANGE_15V_MIN)
        actualRange = VRANGE_15V;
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
    }
    return true;
  }

  bool promoteMeasRange(
    VI_MEASURE_TYPE measType,
    double const & range,
    double & actualRange)
  {
    if (measType == VI_MEASURE_I) {
      double const rng(fabs(range));
      if (     rng <= IRANGE_2uA)
        actualRange = IRANGE_2uA;
      else if (rng <= IRANGE_20uA)
        actualRange = IRANGE_20uA;
      else if (rng <= IRANGE_200uA)
        actualRange = IRANGE_200uA;
      else if (rng <= IRANGE_2mA)
        actualRange = IRANGE_2mA;
      else if (rng <= IRANGE_25mA)
        actualRange = IRANGE_25mA;
      else {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "This measure current range is supported on the MWPPMU.",
          NO_SITES,
          FloatS(range),
          __FILE__,
          __LINE__);
        return false;
      }
    } else {
      //if (range <= VRANGE_7p5V_MAX && range >= VRANGE_7p5V_MIN)
      //  actualRange = VRANGE_7p5V;
      //else
      if (range <= VRANGE_15V_MAX && range >= VRANGE_15V_MIN)
        actualRange = VRANGE_15V;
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
    }
    return true;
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

  //**********************************
  // Property Class Declarations
  //**********************************

  //////////////////////////////
  // Config/Connect Section
  //////////////////////////////

  class MWPPMU_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags, maxResourcesPerBucket, MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };

  class MWPPMU_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, MAX_CURRENT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_CURRENT;
      max = MAX_CURRENT;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_CURRENT;
      max = MAX_CURRENT;
    }
  };

  class MWPPMU_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
  {
  public:
    MWPPMU_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId , usageFlags , maxResourcesPerBucket, VI_CONFIG_CONTINUOUS)
    {
      AddConstraint(VI_CONFIG_PULSED); // no-opp: not supported but not fault
      AddConstraint(VI_CONFIG_CONTINUOUS);
    }
  };

  class MWPPMU_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MWPPMU_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class MWPPMU_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
  {
  public:
    MWPPMU_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxResourcesPerBucket, VI_DISCONNECTED)
    {
      AddConstraint(VI_TO_DUT);
      AddConstraint(VI_LOOPBACK);
      AddConstraint(VI_DISCONNECTED);
    }

  };

  class MWPPMU_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    MWPPMU_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MODE_LOCAL)
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE);
    }
  };

  class MWPPMU_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    MWPPMU_PR_LS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MODE_LOCAL)
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE);
    }
  };

  class MWPPMU_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
  {
  public:
    MWPPMU_PR_SWITCH_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_SWITCH_HOT)
    {
      AddConstraint(VI_SWITCH_AUTO); // no-op: not supported but no fault
      AddConstraint(VI_SWITCH_HOT);
    }
    // no-op
    void Write (const utl_IPinML& pins, const VISwitchModeM1D& value) {}
  };

  class MWPPMU_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>{
  public:
    MWPPMU_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , maxResourcesPerBucket, VI_GATE_ON)
    {
      AddConstraint(VI_GATE_ON);      // no-op: not support but no fault
      AddConstraint(VI_GATE_OFF_LOZ); // no-op: not support but no fault
    }
    // no-op
    void Write (const utl_IPinML& pins, const VIGateStateM1D& value) {}
  };

  class MWPPMU_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MWPPMU_PR_CONNECT_SETUP(
      VI_PR propertyId,
      UTL_PROPERTY_DESCRIPTION usageFlags,
      char const *rsrcTypeName)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags), resourceTypeName(rsrcTypeName)
    {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    void setConnectHs(
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      bool isNSide,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode);
    void setConnectLs(
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      VI_CONNECT_MODE lsMode);

    char const *resourceTypeName;
  };

  //////////////////////////////
  // Clamp/Force Section
  //////////////////////////////

  class MWPPMU_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MIN_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_ICLAMP;
      max = DEFAULT_CURRENT;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_ICLAMP;
      max = DEFAULT_CURRENT;
    }
  };

  class MWPPMU_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MAX_ICLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = DEFAULT_CURRENT;
      max = MAX_ICLAMP;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = DEFAULT_CURRENT;
      max = MAX_ICLAMP;
    }
  };

  class MWPPMU_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VCLAMP_NEG) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VCLAMP_NEG;
      max = MAX_VCLAMP_NEG;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VCLAMP_NEG;
      max = MAX_VCLAMP_NEG;
    }
  };

  class MWPPMU_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VCLAMP_POS) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VCLAMP_POS;
      max = MAX_VCLAMP_POS;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VCLAMP_POS;
      max = MAX_VCLAMP_POS;
    }
  };

  class MWPPMU_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_VFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VRANGE; // limit the minimum voltage force to the minimum range
      max = MAX_VRANGE; // limit the maximum voltage force to the maximum range
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VRANGE; // limit the minimum voltage force to the minimum range
      max = MAX_VRANGE; // limit the maximum voltage force to the maximum range
    }
  };

  class MWPPMU_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_IFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_CURRENT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_CURRENT;
      max = MAX_CURRENT;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_CURRENT;
      max = MAX_CURRENT;
    }
  };

  class MWPPMU_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_VFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VOLTAGE; // use the larger limit on minimum vrange to avoid validation error
      max = MAX_VOLTAGE; // use the larger limit on maximum vrange to avoid validation error
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VOLTAGE; // use the larger limit on minimum vrange to avoid validation error
      max = MAX_VOLTAGE; // use the larger limit on maximum vrange to avoid validation error
    }
  };

  class MWPPMU_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_IFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,  DEFAULT_IRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class MWPPMU_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
  {
  public:
    MWPPMU_PR_FORCE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, VI_FORCE_V)
    {
      AddConstraint(VI_FORCE_V);
      AddConstraint(VI_FORCE_I);
    }
  };

  class MWPPMU_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force voltage setup
  {
  public:
    MWPPMU_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    // The structure-based properties have no cache unless the developer implements one.
    // The description needs also UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system
    // features a bus sequencer (X-series) and for  some reason this particular instrument does
    // not support it (X-series digital) or this  property does read-modify-write.

    // Validation against pins. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    // Validation against hardware types. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;

    // This is the Do-It! method. This function may end up very long so please implement the separate
    // tasks (if too many or too long) in separate functions.
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  private:
    bool validateVForce(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool validateVForceAndVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool validateVForceAgainstVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool validateVForceAgainstVRange(int hwType, int pinIndex, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    void setVoltage(
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      double const & vForce,
      double const & vRange,
      VI_MEASURE_TYPE measType);

  };//class MWPPMU_PR_FORCEV_SETUP;

  class MWPPMU_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force current setup
  {
  public:
    MWPPMU_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    bool validateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool validateVClamps(int hwType, int pinIndex, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool validateIForceAgainstIRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool validateIForceAgainstIRange(int hwType, int pinIndex, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool setCurrent(
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      double const & iForce,
      double const & iRange,
      double const & vClampMin,
      double const & vClampMax,
      VI_MEASURE_TYPE measType);

  };//class MWPPMU_PR_FORCEI_SETUP;

  //////////////////////////////
  // Measure Section
  //////////////////////////////

  class MWPPMU_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
  {
  public:
    MWPPMU_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write(const utl_IPinML& pins, const int& value);

  private:
    void setMeasInit(
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      VI_MEASURE_TYPE measType,
      double const & actualMeasRange,
      bool isMeasRangeChanged);
  };

  class MWPPMU_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:
    MWPPMU_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write (const utl_IPinML& pins, const int& value);
  };

  class MWPPMU_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_INVALID_MEASURE_VALUE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = -DBL_MAX;
      max = DBL_MAX;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = -DBL_MAX;
      max = DBL_MAX;
    }
  };

  class MWPPMU_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
  {
  public:
    MWPPMU_PR_MEASURE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MEASURE_I)
    {
      AddConstraint(VI_MEASURE_I);
      AddConstraint(VI_MEASURE_V);
    }
  };

  class MWPPMU_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MAX_VRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VRANGE;
      max = MAX_VRANGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VRANGE;
      max = MAX_VRANGE;
    }
  };

  class MWPPMU_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MAX_IRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_IRANGE;
      max = MAX_IRANGE;
    }
  };

  class MWPPMU_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
  {
  public:
    MWPPMU_PR_MEASURE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MEASURE_AVERAGE)
    {
      AddConstraint(VI_MEASURE_AVERAGE);
      AddConstraint(VI_MEASURE_SAMPLES);
    }
  };

  class MWPPMU_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
  {
  public:
    MWPPMU_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, VI_FILTER_BYPASS)
    {
      AddConstraint(VI_FILTER_BYPASS);
      AddConstraint(VI_FILTER_LOW_PASS); // not supported but no fault
    }
  };

  class MWPPMU_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , maxResourcesPerBucket, DEFAULT_FILTER_FREQUENCY)  {}
  };
  class MWPPMU_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
  {
  public:
    MWPPMU_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId, usageFlags, MEASURE_PARALLEL)
    {
      AddConstraint(MEASURE_PARALLEL);
      AddConstraint(MEASURE_SERIAL);
    }
  };

  class MWPPMU_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MEASURE_DELAY) {}
    // TBD: need to figure out the min/max delay for MWPPMU
    void GetConstraints(double& min, double& max) const
    {
      min = MEASURE_DELAY;
      max = MEASURE_DELAY;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MEASURE_DELAY;
      max = MEASURE_DELAY;
    }
    //void Read (const utl_IPinML& pins, FloatM1D& delays);
  };

  class MWPPMU_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    MWPPMU_PR_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_MEASURE_SAMPLES) {}
    void GetConstraints(unsigned int & min, unsigned int& max) const
    {
      min = MIN_MEASURE_SAMPLES;
      max = MAX_MEASURE_SAMPLES;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_MEASURE_SAMPLES;
      max = MAX_MEASURE_SAMPLES;
    }
  };

  class MWPPMU_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0)  {}

    void Read (const utl_IPinML& pins, FloatM1D& results);
  };

  class MWPPMU_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    MWPPMU_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags) {}

    void Read(const utl_IPinML& pins, FloatM2D& results);
  };

  class MWPPMU_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    MWPPMU_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0)  {}

    void Read(const utl_IPinML& pins, UnsignedM1D& results);
  };

  typedef std::vector<double> MeasuredSamples; // per-pin measured smaples
  // map <pin index, MeasuredSamples>
  typedef std::map<int, MeasuredSamples> MeassuredSampleMap;
  MeassuredSampleMap measuredSampleMap;

  class MWPPMU_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MWPPMU_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    void startMeasure(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void startAtomicMeasure(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void setMeasureRange(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void setMeasureSamples(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void measureAvgSamples(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void setMeasRange(
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      VI_FORCE_TYPE   forceType,
      VI_MEASURE_TYPE measType,
      bool isMeasTypeChanged,
      bool isVRange,
      double const & actualMeasRange);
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
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      utl_IPinML const & pins,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      MEASURE_METHOD measMethod,
      double const & actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
    void setMeasure(
      CSCMultiWaveType *instrument,
      csc::SignalID const & sigrefID,
      int inst,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double const & actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
    void updateCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double const & actualMeasRange,
      unsigned int measSamples,
      unsigned int measFieldModified);
    void updateCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      unsigned int measFieldModified);
  };

  //////////////////////////////
  // Compensation Section
  //////////////////////////////

  class MWPPMU_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
  {
  public:
    MWPPMU_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    // no-op: not supported but no fault
    void Write(const utl_IPinML& pins, const int& value) {}
  };

  //////////////////////////////
  // Misc Section
  //////////////////////////////

  class MWPPMU_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    MWPPMU_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_FLOAT_S (propertyId, usageFlags, DEFAULT_TIMEOUT) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_TIMEOUT;
      max = MAX_TIMEOUT;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_TIMEOUT;
      max = MAX_TIMEOUT;
    }
  };

  class MWPPMU_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    MWPPMU_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value);

  private:
    bool waitForMeasure(
      CSCMultiWaveType *instrument,
      csc::SignalID sigrefID,
      unsigned int samples,
      double const & timeout,
      Timer const & timer);
  };

  class MWPPMU_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    MWPPMU_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value);
  };

  class MWPPMU_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MWPPMU_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags ) {}

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  };

  class MWPPMU_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    MWPPMU_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_DUTY_CYCLE_CREDIT) {}

    void Read(const utl_IPinML& pins, FloatM1D& value);
  };

  class MWPPMU_PR_VRAIL_MAX : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    MWPPMU_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, MAX_VRANGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VRANGE;
      max = MAX_VRANGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VRANGE;
      max = MAX_VRANGE;
    }
  };

  class MWPPMU_PR_VRAIL_MIN : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    MWPPMU_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, MIN_VRANGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VRANGE;
      max = MAX_VRANGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VRANGE;
      max = MAX_VRANGE;
    }
  };

  class MWPPMU_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    MWPPMU_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    bool Validate (int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class MWPPMU_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
  {
  public:
    MWPPMU_PR_ACCURACY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_ACCURACY_HIGH)
    {
      AddConstraint(VI_ACCURACY_HIGH);
      AddConstraint(VI_ACCURACY_LOW); // not support but no fault
    }
    void Write (const utl_IPinML& pins, const VIAccuracyM1D& value) {}
  };

  class MWPPMU_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    MWPPMU_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    void Write (const utl_IPinML& pins, const int& value);

  private:
    void setInit(CSCMultiWaveType *instrument, csc::SignalID const & sigrefID);
  };

  class MWPPMU_PR_CLEAR_INSTRUMENT_PTR: public UTL_PROPERTY_INT_PINML
  {
  public:
    MWPPMU_PR_CLEAR_INSTRUMENT_PTR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    void Write (const utl_IPinML& pins, const int& value)
    {
      MWPPMU_DRIVER::ClearInstrumentPtr();
    }
  };

  class MWPPMU_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
      MWPPMU_PR_TRIGGER_CONNECT():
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
                      "Triggers are not supported by Multiwave PPMU.",
                      NO_SITES, UTL_VOID, __FILE__, __LINE__);
                  return false;
          }
      }
  };
  
  //**********************************
  // Caching Variable Declarations
  //**********************************

  // Config/Connect
  MWPPMU_PR_CONFIG_V*              PrConfigV                   = NULL;
  MWPPMU_PR_CONFIG_I*              PrConfigI                   = NULL;
  MWPPMU_PR_CONFIG_MODE*           PrConfigMode                = NULL;
  MWPPMU_PR_CONNECT_PATH*          PrConnectPath               = NULL;
  MWPPMU_PR_HS_CONNECT_MODE*       PrHsConnectMode             = NULL;
  MWPPMU_PR_LS_CONNECT_MODE*       PrLsConnectMode             = NULL;
  MWPPMU_PR_SWITCH_MODE*           PrSwitchMode                = NULL;
  MWPPMU_PR_GATE_STATE*            PrGateState                 = NULL;

  // Clamp/Force
  MWPPMU_PR_VCLAMP_MIN*            PrVClampMin                 = NULL;
  MWPPMU_PR_VCLAMP_MAX*            PrVClampMax                 = NULL;
  MWPPMU_PR_VFORCE*                PrVForce                    = NULL;
  MWPPMU_PR_VFORCE_RANGE*          PrVForceRange               = NULL;
  MWPPMU_PR_IFORCE*                PrIForce                    = NULL;
  MWPPMU_PR_IFORCE_RANGE*          PrIForceRange               = NULL;
  MWPPMU_PR_FORCE_TYPE*            PrForceType                 = NULL;

  // Measure
  MWPPMU_PR_INVALID_MEASURE_VALUE* PrMeasureInvalid            = NULL;
  MWPPMU_PR_MEASURE_TYPE*          PrMeasureType               = NULL;
  MWPPMU_PR_MEASURE_VRANGE*        PrMeasureVRange             = NULL;
  MWPPMU_PR_MEASURE_IRANGE*        PrMeasureIRange             = NULL;
  MWPPMU_PR_MEASURE_MODE*          PrMeasureMode               = NULL;
  MWPPMU_PR_MEASURE_SAMPLES*       PrMeasureSamples            = NULL;
  MWPPMU_PR_MEASURE_DELAY*         PrMeasureDelay              = NULL;
  MWPPMU_PR_MEASURE_METHOD*        PrMeasureMethod             = NULL;
  MWPPMU_PR_MEASURE_FILTER_TYPE*   PrMeasureFilterType         = NULL;
  MWPPMU_PR_MEASURE_FILTER_FREQUENCY* PrMeasureFilterFrequency = NULL;

  // Misc
  MWPPMU_PR_TIMEOUT*               PrTimeout                   = NULL;
  MWPPMU_PR_VRAIL_MAX*             PrRailMax                   = NULL;
  MWPPMU_PR_VRAIL_MIN*             PrRailMin                   = NULL;
  MWPPMU_PR_ACCURACY*              PrAccuracy                  = NULL;

} // end of namespace

UTL_DRIVER *get_awgmw_ppmu_driver_instance();
int MWPPMU_DRIVER::hwType = 0;
CSCMultiWaveType * MWPPMU_DRIVER::dmdInstrument = 0;

// MWPPMU_DRIVER class
MWPPMU_DRIVER::MWPPMU_DRIVER(char const *driverName, char const *typeName, char const *rsrcTypeName) :
  UTL_DRIVER(driverName, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL),
  resourceTypeName(rsrcTypeName),
  mwPpmuDriverName(driverName)
{
  // Register all supported hardware types:
  // Register same HWtype as in idrivers/awg/multiwave and idrivers/dig/multiwave
  hwType= RegisterHardwareType(typeName);
  propMgr = GetPropertyManager();
}

////////////////////////////////////////////////////////////////////////
//
//      GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class MWPPMU_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

  MWPPMU_GDT_Instrument(int hw_type, char const *driverName) :
    UTL_VI_GDT_Instrument(hw_type),
    mwPpmuDriverName(driverName)
  { }

  ~MWPPMU_GDT_Instrument()
  { }

  virtual void InitializeSpecific(void);

private:
  char const * mwPpmuDriverName;
};

void MWPPMU_GDT_Instrument::InitializeSpecific( void )
{
  const char *xmlFile = "MWPPMU.xml" ;

  //    printf( "\n *****     Initialize Specific MWPPMU_GDT_Instrument\n" );

  //
  //    register the GDT panel for the hardware type
  //
  RegisterPanel(
    mwPpmuDriverName,
    VI_GDT_PANEL_MAIN,
    new UTL_GDT_PANEL("GDT_MWPPMU_Link", xmlFile, "MWPPMU", GetHardwareType()));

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
  LoadEnum(VI_GDT_PR_CONNECT_PATH,  1, "VI_LOOPBACK",     VI_LOOPBACK);     // LOOPBACK
  LoadEnum(VI_GDT_PR_CONNECT_PATH,  2, "VI_DISCONNECTED", VI_DISCONNECTED); // DISCONNECTED

  //    connect HS mode enums
  //
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",   VI_MODE_LOCAL);  // LOCAL
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE",  VI_MODE_REMOTE); // REMOTE

  //    connect LS mode enums
  //
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL",  VI_MODE_LOCAL);  // LOCAL
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE); // REMOTE

  //    measure method enums
  //
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL); //   PARALLEL
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);   //   SERIAL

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
  LoadEnum(VI_GDT_PR_ACCURACY,  1, "VI_ACCURACY_LOW",  VI_ACCURACY_LOW);  // ACCURACY LOW

  //    measure types
  //
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_I", VI_MEASURE_I); // MEASURE I
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V", VI_MEASURE_V); // MEASURE V
}


void MWPPMU_DRIVER::Initialize(UTL_DRIVER_MODE mode )
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("DMD") && testerType.compare("PHX")))
    return; // no tester type found (when no user_config)

  // resources already registered in idrivers/awg/multiwave and idrivers/dig/multiwave

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_AWGMW);

  // Register properties here.

  //--------Config/Connect
  // individual properties
  RegisterProperty(PrConfigV = new MWPPMU_PR_CONFIG_V(VI_PR_CONFIG_V, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrConfigI = new MWPPMU_PR_CONFIG_I(VI_PR_CONFIG_I, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrConfigMode = new MWPPMU_PR_CONFIG_MODE(VI_PR_CONFIG_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));

  // structure properties
  RegisterProperty(new MWPPMU_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, UTL_PROPERTY_WRITE_ONLY));

  // individual properties
  RegisterProperty(PrConnectPath = new MWPPMU_PR_CONNECT_PATH(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrHsConnectMode = new MWPPMU_PR_HS_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrLsConnectMode = new MWPPMU_PR_LS_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrSwitchMode = new MWPPMU_PR_SWITCH_MODE(VI_PR_SWITCH_MODE,UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrGateState = new MWPPMU_PR_GATE_STATE(VI_PR_GATE_STATE, UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));

  // structure properties
  RegisterProperty(new MWPPMU_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, UTL_PROPERTY_WRITE_ONLY, resourceTypeName));

  //--------Clamp/Force
  // individual properties for Clamp
  RegisterProperty(new MWPPMU_PR_ICLAMP_MIN(VI_PR_ICLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(new MWPPMU_PR_ICLAMP_MAX(VI_PR_ICLAMP_MAX, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrVClampMin = new MWPPMU_PR_VCLAMP_MIN(VI_PR_VCLAMP_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrVClampMax = new MWPPMU_PR_VCLAMP_MAX(VI_PR_VCLAMP_MAX, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));

  // individual properties for Force
  RegisterProperty(PrVForce = new MWPPMU_PR_VFORCE(VI_PR_VFORCE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrIForce = new MWPPMU_PR_IFORCE(VI_PR_IFORCE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrVForceRange = new MWPPMU_PR_VFORCE_RANGE(VI_PR_VFORCE_RANGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrIForceRange = new MWPPMU_PR_IFORCE_RANGE(VI_PR_IFORCE_RANGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrForceType = new MWPPMU_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));

  // structure properties
  RegisterProperty( new MWPPMU_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty( new MWPPMU_PR_FORCEI_SETUP(VI_PR_FORCEI_SETUP, UTL_PROPERTY_WRITE_ONLY));

  //--------Measure
  // initialize/clear/invalid
  RegisterProperty( new MWPPMU_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty( new MWPPMU_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));

  // individual properties
  RegisterProperty(PrMeasureInvalid = new MWPPMU_PR_INVALID_MEASURE_VALUE(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty(PrMeasureType = new MWPPMU_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE,   UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrMeasureVRange = new MWPPMU_PR_MEASURE_VRANGE(VI_PR_MEASURE_VRANGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrMeasureIRange = new MWPPMU_PR_MEASURE_IRANGE(VI_PR_MEASURE_IRANGE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrMeasureMode = new MWPPMU_PR_MEASURE_MODE(VI_PR_MEASURE_MODE,   UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrMeasureSamples = new MWPPMU_PR_MEASURE_SAMPLES(VI_PR_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty(PrMeasureDelay = new MWPPMU_PR_MEASURE_DELAY(VI_PR_MEASURE_DELAY, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrMeasureMethod = new MWPPMU_PR_MEASURE_METHOD(VI_PR_MEASURE_METHOD, UTL_PROPERTY_CACHE_ONLY));
  RegisterProperty(PrMeasureFilterType = new MWPPMU_PR_MEASURE_FILTER_TYPE(VI_PR_MEASURE_FILTER_TYPE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrMeasureFilterFrequency = new MWPPMU_PR_MEASURE_FILTER_FREQUENCY(VI_PR_MEASURE_FILTER_FREQUENCY, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));

  // structured properties
  RegisterProperty(new MWPPMU_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(new MWPPMU_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, UTL_PROPERTY_READ_ONLY, maxResourcesPerBucket));
  RegisterProperty(new MWPPMU_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new MWPPMU_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, UTL_PROPERTY_READ_ONLY, maxResourcesPerBucket));

  //--------Compensation
  RegisterProperty(new MWPPMU_PR_DEFAULT_BANDWIDTH(VI_PR_DEFAULT_BANDWIDTH, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

  //--------Misc
  RegisterProperty(PrTimeout = new MWPPMU_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY));
  RegisterProperty(new MWPPMU_PR_WAIT(VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(new MWPPMU_PR_WAIT_FOR_CHARGE(VI_PR_WAIT_FOR_CHARGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(new MWPPMU_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new MWPPMU_PR_DUTY_CYCLE_CREDIT(VI_PR_DUTY_CYCLE_CREDIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(PrRailMax = new MWPPMU_PR_VRAIL_MAX(VI_PR_VRAIL_MAX, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrRailMin = new MWPPMU_PR_VRAIL_MIN(VI_PR_VRAIL_MIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket));
  RegisterProperty(PrAccuracy = new MWPPMU_PR_ACCURACY(VI_PR_ACCURACY, UTL_PROPERTY_WRITE_ONLY, maxResourcesPerBucket));

  RegisterProperty(new MWPPMU_PR_RAILSV_SETUP(VI_PR_RAILSV_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(new MWPPMU_PR_INITIALIZE(VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(new MWPPMU_PR_CLEAR_INSTRUMENT_PTR(VI_PR_CLEAR_INSTRUMENT_PTR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

  RegisterProperty(new MWPPMU_PR_TRIGGER_CONNECT());

  // Levels object and pin type support
  RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwType));
  RegisterProperty(new VI_PIN_TYPE_INTERPRETER(this, hwType));
  RegisterProperty(new VI_MCL_EXECUTIVE(this, hwType));

  //    register the GDT instrument for the hardware type
  //
  RegisterGDTInstrument(new MWPPMU_GDT_Instrument(hwType, mwPpmuDriverName));
}

void MWPPMU_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if ( boardName.empty() || ( (boardName.compare( "DMD" ) != 0) && (boardName.compare( "PHX" ) != 0) ) )
  {
      return; // no tester type found (when no user_config)
  }
  boardName += '_';
  boardName += TYPE_NAME;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
}

CSCMultiWaveType *MWPPMU_DRIVER::GetInstrumentPtr()
{
  if (!dmdInstrument)
    dmdInstrument = static_cast<CSCMultiWaveType *>(UTL_DMDGetInstrumentType(DMD_TYPE));
  return dmdInstrument;
}

void MWPPMU_DRIVER::ProcessEvent(UTL_DRIVER_EVENT driver_event)
{
  // Get DMD PPMUWW Instrument for all pins (or pin independent)
  CSCMultiWaveType *instrument = static_cast<CSCMultiWaveType *>(UTL_DMDGetInstrumentType(DMD_TYPE));

  if (!instrument)
    return; // resources not used (not created): nothing to do

  switch (driver_event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    dmdInstrument = NULL;
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT

    // initialize property cache to match the hardware
    // Connect
    GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
    GetProperty(VI_PR_HS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_LS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_SWITCH_MODE)->InitializeCache();
    GetProperty(VI_PR_GATE_STATE)->InitializeCache();
    // Force/Clamp
    GetProperty(VI_PR_FORCE_TYPE)->InitializeCache();
    GetProperty(VI_PR_VFORCE)->InitializeCache();
    GetProperty(VI_PR_IFORCE)->InitializeCache();
    GetProperty(VI_PR_VFORCE_RANGE)->InitializeCache();
    GetProperty(VI_PR_IFORCE_RANGE)->InitializeCache();
    GetProperty(VI_PR_VCLAMP_MIN)->InitializeCache();
    GetProperty(VI_PR_VCLAMP_MAX)->InitializeCache();
    GetProperty(VI_PR_ICLAMP_MIN)->InitializeCache();
    GetProperty(VI_PR_ICLAMP_MAX)->InitializeCache();
    // Measure
    GetProperty(VI_PR_MEASURE_TYPE)->InitializeCache();
    GetProperty(VI_PR_MEASURE_VRANGE)->InitializeCache();
    GetProperty(VI_PR_MEASURE_IRANGE)->InitializeCache();
    GetProperty(VI_PR_MEASURE_SAMPLES)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT

    // initialize property cache to match the hardware
    // Connect
    GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
    GetProperty(VI_PR_HS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_LS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_SWITCH_MODE)->InitializeCache();
    GetProperty(VI_PR_GATE_STATE)->InitializeCache();
    // Force/Clamp
    GetProperty(VI_PR_FORCE_TYPE)->InitializeCache();
    GetProperty(VI_PR_VFORCE)->InitializeCache();
    GetProperty(VI_PR_IFORCE)->InitializeCache();
    GetProperty(VI_PR_VFORCE_RANGE)->InitializeCache();
    GetProperty(VI_PR_IFORCE_RANGE)->InitializeCache();
    GetProperty(VI_PR_VCLAMP_MIN)->InitializeCache();
    GetProperty(VI_PR_VCLAMP_MAX)->InitializeCache();
    GetProperty(VI_PR_ICLAMP_MIN)->InitializeCache();
    GetProperty(VI_PR_ICLAMP_MAX)->InitializeCache();
    // Measure
    GetProperty(VI_PR_MEASURE_TYPE)->InitializeCache();
    GetProperty(VI_PR_MEASURE_VRANGE)->InitializeCache();
    GetProperty(VI_PR_MEASURE_IRANGE)->InitializeCache();
    GetProperty(VI_PR_MEASURE_SAMPLES)->InitializeCache();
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

/*******************************************************
*****            Config/Connect Section             ****
*******************************************************/

bool MWPPMU_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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

bool MWPPMU_PR_CONFIG_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
  switch(st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    // TBD: need to implement this
    break;
  case UTL_VI_SET_CONFIG_NO_MODE_TASK:
    // TBD: need to implement this
    break;
  case UTL_VI_SET_CONFIG_WITH_MODE_TASK:
    // TBD: need to implement this
    break;
  }
  return true;
}

void MWPPMU_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;

  bool redundant = true;
  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    // TBD
    break;
  case  UTL_VI_SET_CONFIG_NO_MODE_TASK: {
    // TBD
    break;
  }
  case  UTL_VI_SET_CONFIG_WITH_MODE_TASK: {
    // TBD
    break;
  }
  default:
    break;
  }
}//write

bool MWPPMU_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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

bool MWPPMU_PR_CONNECT_SETUP::Validate(int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_CONNECT_STRUCT& st = (const UTL_VI_CONNECT_STRUCT&)value;
  switch (st.Task) {
  case UTL_VI_DISCONNECT_TASK:
    //nothing is passed in so there is nothing to validate
    break;
  case UTL_VI_CONNECT_TASK:
    if (!PrConnectPath->Validate(hwType, st.Path[pinIndex]) ||
        !PrHsConnectMode->Validate(hwType, st.HSMode[pinIndex]))
      return false;
    break;
  case UTL_VI_CONNECT_DZ_TASK:
    if (!PrLsConnectMode->Validate(hwType, st.LSMode[pinIndex]))
      return false;
    break;
  default:
    return false;
  }
  return true;
}

void MWPPMU_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK: {
    // no scalar or redundancy check since there are no parameter
    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
    try {
      if (instrument != NULL) {
          // turn off the gate
          instrument->pmu()->turnOff(sigrefID);
          // open both sense and force loop
          instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_DISCONNECT);
      }
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PrConnectPath->SetCache(inst, VI_DISCONNECTED);
        PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)

    break;
  }
  case UTL_VI_CONNECT_TASK: {

    UTL_RESOURCE_MANAGER const *const rsrcMgr(UTL_RESOURCE_MANAGER::instance());
    UTL_RESOURCE_DSP_DESCRIPTOR const * const resourceDescriptor = static_cast<UTL_RESOURCE_DSP_DESCRIPTOR *>(
      rsrcMgr->GetDescriptorByResourceType(rsrcMgr->GetResourceType(resourceTypeName)));

    // NOTE: since we need to know if a pin is a P or an N based on the instance number,
    // we always need to iterate through each pin

    utl_IREnumM1DIter pathItr(val.Path, pinItr);
    utl_IREnumM1DIter hsModeItr(val.HSMode, pinItr);
    UTL_DMDSites sites(instrument);
    // get signal per pin
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        bool const isNSide(resourceDescriptor->isSecondSide(inst));

        VI_CONNECT_PATH const path((VI_CONNECT_PATH) *pathItr);
        VI_CONNECT_MODE const hsMode((VI_CONNECT_MODE) *hsModeItr);

        // detect if any value is modified for a site
        if (PrConnectPath->IsRedundant(inst, path) &&
            PrHsConnectMode->IsRedundant(inst, hsMode))
          continue; // nothing has changed, nothing to do for this pin

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              // program the connection on MWPPMU
              setConnectHs(
                           instrument,
                           sigrefID,
                           isNSide,
                           path,
                           hsMode);

          // Need to update the cache AFTER a successful write to the hw
          PrConnectPath->SetCache(inst, path);
          PrHsConnectMode->SetCache(inst, hsMode);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_CONNECT_PATH), VIConnectPathS(path),
          propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(hsMode))
      }
    }
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK: {

    // NOTE: since we need to know if a pin is a P or an N based on the instance number,
    // we always need to iterate through each pin

    utl_IREnumM1DIter lsModeItr(val.LSMode, pinItr);
    UTL_DMDSites sites(instrument);
    // get signal per pin
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        VI_CONNECT_MODE const lsMode((VI_CONNECT_MODE) *lsModeItr);

        // detect if any value is modified for a site
        if (PrLsConnectMode->IsRedundant(inst, lsMode))
          continue; // nothing has changed, nothing to do for this pin

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              // program the connection on MWPPMU
              setConnectLs(
                           instrument,
                           sigrefID,
                           lsMode);

          // Need to update the cache AFTER a successful write to the hw
          PrLsConnectMode->SetCache(inst, lsMode);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_LS_CONNECT_MODE), VIConnectModeS(lsMode))
      }
    }
    break;
  }
  default:
    break; // should never reach here thanks to Validate
  }
}//end Write

void MWPPMU_PR_CONNECT_SETUP::setConnectHs(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  bool isNSide,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnectHs for an undefined instrument type" << std::endl;
      return;
  }
  if (path == VI_TO_DUT || path == VI_LOOPBACK) {
    // turn off the gate before changing the switches or relays
    instrument->pmu()->turnOff(sigrefID);
    if (!isNSide) { // P-Side
      if (VI_MODE_LOCAL == hsMode) {
        if (path == VI_LOOPBACK)
          instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_LOOP_BACK_P);
        else
          instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_SINGLE_P);
        instrument->pmu()->linkFS(sigrefID, true);
      } else if (VI_MODE_REMOTE == hsMode) {
        instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_KELVIN_P);
        instrument->pmu()->linkFS(sigrefID, false);
      }
    } else { // N-Side
      if (VI_MODE_LOCAL == hsMode) {
        if (path == VI_LOOPBACK)
          instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_LOOP_BACK_N);
        else
          instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_SINGLE_N);
        instrument->pmu()->linkFS(sigrefID, true);
      } else if (VI_MODE_REMOTE == hsMode) {
        instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_KELVIN_N);
        instrument->pmu()->linkFS(sigrefID, false);
      }
    }
    // turn on the gate
    instrument->pmu()->turnOn(sigrefID);
  } else if (path == VI_DISCONNECTED) {
    // turn off the gate
    instrument->pmu()->turnOff(sigrefID);
    // open both sense and force loop
    instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_DISCONNECT);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CONNECT, "MWPPMU_PR_CONNECT_SETUP::setConnectHs():", instrument, sigrefID);
#endif
}

void MWPPMU_PR_CONNECT_SETUP::setConnectLs(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  VI_CONNECT_MODE lsMode)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnectLs for an undefined instrument type" << std::endl;
      return;
  }
  // connect the low sense
  if (VI_MODE_LOCAL == lsMode)
    instrument->mux()->connect(sigrefID, CSC::DMD::GND_SENSE, CSC::DMD::MUX_INTERN);
  else if (VI_MODE_REMOTE == lsMode)
    instrument->mux()->connect(sigrefID, CSC::DMD::GND_SENSE, CSC::DMD::MUX_EXTERN);
#ifdef HW_DEBUG
  readHwStatus(DBG_CONNECT, "MWPPMU_PR_CONNECT_SETUP::setConnectLs():", instrument, sigrefID);
#endif
}

/////////////////////////////////////////
// class MWPPMU_PR_FORCEV_SETUP
/////////////////////////////////////////

// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool MWPPMU_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it
  // can save the values into the property cache in the  event of data entry
  // when the Write method will not be called.
  switch (st.Task)
  {
  case UTL_VI_FORCEV_TASK:
    if (!validateVForce(pins, st))
      return false;
    break;
    
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
    if (!validateVForceAndVRange(pins, st))
      return false;
    if (!validateVForceAgainstVRange(pins, st))
      return false;
    break;
    
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
    // set clamps uses forceV setup so this needs to be done
    // inside the switch since set clamps doesn't have a range or voltage
    if (!validateVForceAndVRange(pins, st))
      return false;
    if (!validateVForceAgainstVRange(pins, st))
      return false;
    // Intentionally not validating st.Iclampmin and st.Iclampmax, as they are ignored
    break;

  case UTL_VI_SET_ICLAMPS_TASK:
    // Intentionally not validating st.Iclampmin and st.Iclampmax, as they are ignored
    break;

  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (MWPPMU/FORCEV_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task)

  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

// Validation against hardware types. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool MWPPMU_PR_FORCEV_SETUP::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;

  switch (st.Task)
  {
  case UTL_VI_FORCEV_TASK:
    if (!PrVForce->Validate(hwType, st.Vforce[pinIndex]))
      return false;
    break;
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
    if (!PrVForce->Validate(hwType, st.Vforce[pinIndex]))
      return false;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      double const vRange(st.Vrange[*siter][pinIndex]);
      if (vRange < MIN_VRANGE || vRange > MAX_VRANGE) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Force voltage range value out of limit.",
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Value",
          FloatS(vRange),
          "Min constraint",
          FloatS(MIN_VRANGE),
          "Max constraint",
          FloatS(MAX_VRANGE),
          __FILE__,
          __LINE__);
        return false;
      }
    }
    if (!validateVForceAgainstVRange(hwType, pinIndex, st))
      return false;
    break;
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK:
    if (!PrVForce->Validate(hwType, st.Vforce[pinIndex]))
      return false;
    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter) {
      double const vRange(st.Vrange[*siter][pinIndex]);
      if (vRange < MIN_VRANGE || vRange > MAX_VRANGE) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Force voltage range value out of limit.",
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Value",
          FloatS(vRange),
          "Min constraint",
          FloatS(MIN_VRANGE),
          "Max constraint",
          FloatS(MAX_VRANGE),
          __FILE__,
          __LINE__);
        return false;
      }
    }
    if (!validateVForceAgainstVRange(hwType, pinIndex, st))
      return false;
    break;
  case UTL_VI_SET_ICLAMPS_TASK:
    // no-op: not supported but no fault
    break;
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (MWPPMU/FORCEV_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task)

  return true;
}//bool Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const

// This is the Do-It! method.
void MWPPMU_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&)value;
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  bool redundant(true);
  utl_IPinMLIter pinItr;

  switch (st.Task) {
  case UTL_VI_FORCEV_TASK:
  case UTL_VI_FORCEV_WITH_RANGE_TASK:
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    VIMeasureTypeM1D measTypes;
    bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));

    if (isSameMeasType &&
        st.Vforce.GetDataConfig() == SV_SCALAR_S &&
        st.Vrange.GetDataConfig() == SV_SCALAR_S)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      bool isAnyValueModified(false);
      double const & vForce(st.Vforce.GetScalarValue());
      double const & vRange(st.Vrange.GetScalarValue());
      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
      double actualVRange;
      if (!promoteForceRange(VI_FORCE_V, vRange, actualVRange))
        return;

      for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        isAnyValueModified = !PrForceType->IsRedundant(inst, VI_FORCE_V) ||
                             !PrVForce->IsRedundant(inst, vForce)        ||
                             !PrVForceRange->IsRedundant(inst, actualVRange);
      }
      if (!isAnyValueModified)
        return; // nothing has changed, nothing to do

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
      try {
        if (instrument != NULL)
            // Program the voltage force, range, and type for MWPPMU
            setVoltage(
                       instrument,
                       sigrefID,
                       vForce,
                       actualVRange,
                       measType);

        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          PrVForce->SetCache(inst, vForce);
          PrVForceRange->SetCache(inst, actualVRange);
          PrForceType->SetCache(inst, VI_FORCE_V);
          PrVClampMin->SetCacheDirty(inst); // Although cache is not updated and will retain last user defined value, the clamps in hardware are made wide-open and hence marking the cache dirty
          PrVClampMax->SetCacheDirty(inst); // Although cache is not updated and will retain last user defined value, the clamps in hardware are made wide-open and hence marking the cache dirty
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange)
      redundant = false;
    } else {
      Region_Timer rt ("MWPPMU_PR_FORCEV_SETUP::Write site loop", __FILE__, __LINE__, 0);
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IRFloatM1DIter vForceItr (st.Vforce, pinItr);
      utl_IRFloatM1DIter vRangeItr (st.Vrange, pinItr);
      utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          double const & vForce(*vForceItr);
          double const & vRange(*vRangeItr);
          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);
          double actualVRange;
          if (!promoteForceRange(VI_FORCE_V, vRange, actualVRange))
            return;

          // detect if any value is modified for a site
          if (PrForceType->IsRedundant(inst, VI_FORCE_V) &&
              PrVForce->IsRedundant(inst, vForce)        &&
              PrVForceRange->IsRedundant(inst, actualVRange))
            continue; // nothing has changed, nothing to do for this pin

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
              if (instrument != NULL)
                  // Program the voltage force, range, and type for MWPPMU
                  setVoltage(
                             instrument,
                             sigrefID,
                             vForce,
                             actualVRange,
                             measType);

            PrVForce->SetCache (inst, vForce);
            PrVForceRange->SetCache (inst, actualVRange);
            PrForceType->SetCache(inst, VI_FORCE_V);
            PrVClampMin->SetCacheDirty(inst); // Although cache is not updated and will retain last user defined value, the clamps in hardware are made wide-open and hence marking the cache dirty
            PrVClampMax->SetCacheDirty(inst); // Although cache is not updated and will retain last user defined value, the clamps in hardware are made wide-open and hence marking the cache dirty
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
            propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(vRange))
          redundant = false;
        }
      }
    }
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK: {
    // no-op: not support but no fault
    break;
  }
  default:
    break; // should never reach here thanks to Validate

  }//switch;

  // Queue a settling delay. Note that this might depend on the  setup (e.g. range, etc.).
  // The Delay Manager can be obtained from the driver base class and stored globally.
  //if (!redundant)
  //  DelayManager->QueueSystemDelay(10e-5); // TBD: need to figure out the delay for MWPPMU
}//Write

bool MWPPMU_PR_FORCEV_SETUP::validateVForce(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  if (!PrVForce->Validate(pins, st.Vforce))
    return false;

  return true;
}

bool MWPPMU_PR_FORCEV_SETUP::validateVForceAndVRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  utl_IPinMLIter pinItr;
  if (!PrVForce->Validate(pins, st.Vforce))
    return false;


  if (st.Vrange.GetDataConfig() == SV_SCALAR_S) {
    double const & vRange(st.Vrange.GetScalarValue());
    if (vRange < MIN_VRANGE || vRange > MAX_VRANGE) {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Force voltage range value out of limit.",
        UTL_VOID, // no pin
        NO_SITES, // no sites
        "Value",
        FloatS(vRange),
        "Min constraint",
        FloatS(MIN_VRANGE),
        "Max constraint",
        FloatS(MAX_VRANGE),
        __FILE__,
        __LINE__);
      return false;
    }
  } else {
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter vRangeItr(st.Vrange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      double const & vRange(*vRangeItr);
      if (vRange < MIN_VRANGE || vRange > MAX_VRANGE) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Force voltage range value out of limit.",
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Value",
          FloatS(vRange),
          "Min constraint",
          FloatS(MIN_VRANGE),
          "Max constraint",
          FloatS(MAX_VRANGE),
          __FILE__,
          __LINE__);
        return false;
      }
    }
  }

  return true;
}

bool MWPPMU_PR_FORCEV_SETUP::validateVForceAgainstVRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  if (st.Vrange.GetDataConfig() == SV_SCALAR_S &&
      st.Vforce.GetDataConfig() == SV_SCALAR_S)
  {
    double vRange(st.Vrange.GetScalarValue());
    double const & vForce(st.Vforce.GetScalarValue());
    double actualForceRange;
    if (!promoteForceRange(VI_FORCE_V, vRange, actualForceRange))
      return false;
    // this is not symmetrical
    if ((actualForceRange == VRANGE_15V && (vForce > MAX_VRANGE || vForce < MIN_VRANGE)) ||
        (actualForceRange == VRANGE_7p5V && (vForce > VRANGE_7p5V_MAX || vForce < VRANGE_7p5V_MIN)))
    {
      double const vRangeMin(actualForceRange == VRANGE_15V ? MIN_VRANGE : VRANGE_7p5V_MIN);
      double const vRangeMax(actualForceRange == VRANGE_15V ? MAX_VRANGE : VRANGE_7p5V_MAX);
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force voltage value out of range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                      "Min constraint", FloatS(vRangeMin),
                      "Max constraint", FloatS(vRangeMax),
                      __FILE__, __LINE__);
      return false;
    }
    // validate Vforce against user constrained Vrange
    vRange = fabs(vRange);
    if (fabs(vForce) - vRange > MW_FORCEV_LSB) { // validate against user constraints
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force voltage value out of constrained range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange,
                      "Min constraint", FloatS(-vRange),
                      "Max constraint", FloatS(vRange),
                      __FILE__, __LINE__);
      return false;
    }
  }
  else
  {
    // The range/force values are not single valued, we have to iterate:
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter vfiter(st.Vforce, pinItr), vriter(st.Vrange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
      double vRange(*vriter);
      double const & vForce(*vfiter);
      double actualForceRange;
      if (!promoteForceRange(VI_FORCE_V, vRange, actualForceRange))
        return false;
      if ((actualForceRange == VRANGE_15V && (vForce > MAX_VRANGE || vForce < MIN_VRANGE)) ||
          (actualForceRange == VRANGE_7p5V && (vForce > VRANGE_7p5V_MAX || vForce < VRANGE_7p5V_MIN)))
      {
        double const vRangeMin(actualForceRange == VRANGE_15V ? MIN_VRANGE : VRANGE_7p5V_MIN);
        double const vRangeMax(actualForceRange == VRANGE_15V ? MAX_VRANGE : VRANGE_7p5V_MAX);
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage value out of range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(vRange),
                        "Min constraint", FloatS(vRangeMin),
                        "Max constraint", FloatS(vRangeMax),
                        __FILE__, __LINE__);
        return false;
      }
      // validate Vforce against user constrained Vrange
      vRange = fabs(vRange);
      if (fabs(vForce) - vRange > MW_FORCEV_LSB) { // validate against user constraints
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force voltage value out of constrained range",
                        *pinItr,
                        propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*vriter),
                        "Min constraint", FloatS(-vRange),
                        "Max constraint", FloatS(vRange),
                        __FILE__, __LINE__);
        return false;
      }
    }
  }

  return true;
}//validateVForceAgainstVRange(const utl_IPinML& pins, ...

bool MWPPMU_PR_FORCEV_SETUP::validateVForceAgainstVRange(
  int hwType,
  int pinIndex,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    double vRange(st.Vrange[*siter][pinIndex]);
    double const & vForce(st.Vforce[*siter][pinIndex]);
    double actualForceRange;
    if (!promoteForceRange(VI_FORCE_V, vRange, actualForceRange))
      return false;
    // this is not symmetrical
    if ((actualForceRange == VRANGE_15V && (vForce > MAX_VRANGE || vForce < MIN_VRANGE)) ||
        (actualForceRange == VRANGE_7p5V && (vForce > VRANGE_7p5V_MAX || vForce < VRANGE_7p5V_MIN)))
    {
      double const vRangeMin(actualForceRange == VRANGE_15V ? MIN_VRANGE : VRANGE_7p5V_MIN);
      double const vRangeMax(actualForceRange == VRANGE_15V ? MAX_VRANGE : VRANGE_7p5V_MAX);
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force voltage value out of range.",
                      hwType,
                      propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(vRange),
                      "Min constraint", FloatS(vRangeMin),
                      "Max constraint", FloatS(vRangeMax),
                      __FILE__, __LINE__);
      return false;
    }
    // validate Vforce against user constrained Vrange
    vRange = fabs(vRange);
    if (fabs(vForce) - vRange > MW_FORCEV_LSB) { // validate against user constraints
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force voltage value out of constrained range",
                      hwType,
                      propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(vForce),
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(st.Vrange[*siter][pinIndex]),
                      "Min constraint", FloatS(-vRange),
                      "Max constraint", FloatS(vRange),
                      __FILE__, __LINE__);
      return false;
    }
  }
  return true;
}//validateVForceAgainstVRange(int hwType, int pinIndex, ...

void MWPPMU_PR_FORCEV_SETUP::setVoltage(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  double const & vForce,
  double const & vRange,
  VI_MEASURE_TYPE measType)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setVoltage for an undefined instrument type" << std::endl;
      return;
  }

  CSC::DMD::CSCForceMode const mode(getForceMeasMode(VI_FORCE_V, measType));
  instrument->pmu()->setForceMode(sigrefID, mode);
  instrument->pmu()->setVClampPositive(sigrefID, DEFAULT_VCLAMP_POS);   // Make the voltage clamps in hardware wide-open for ForceV
  instrument->pmu()->setVClampNegative(sigrefID, DEFAULT_VCLAMP_NEG);   // Make the voltage clamps in hardware wide-open for ForceV
  instrument->pmu()->setVForce(sigrefID, vForce, vRange);

#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "MWPPMU_PR_FORCEV_SETUP::setVoltage(): ", instrument, sigrefID);
#endif
}

/////////////////////////////////////////
// class MWPPMU_PR_FORCEI_SETUP
/////////////////////////////////////////

bool MWPPMU_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties. Note that this should be done
  // through the Property Manager so that it can save the values into the property
  // cache in the  event of data entry when the Write method will not be called.
  switch (st.Task)
  {
  case UTL_VI_FORCEI_TASK:
    // Call this to check against the pin type constraints:
    if (!PrIForce->Validate(pins, st.Iforce))
      return false;
        
    if (!PrIForceRange->Validate(pins, st.Irange))
      return false;
      
    break;
    
  case UTL_VI_FORCEI_WITH_RANGE_TASK:
    // Call this to check against the pin type constraints:
    if ( (!PrIForceRange->Validate(pins, st.Irange)) || (!PrIForce->Validate(pins, st.Iforce)) )
      return false;
      
    if (!validateIForceAgainstIRange(pins, st))
      return false;
    break;
    
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
    // set clamps uses forceV setup so this
    // needs to be done inside the switch since set clamps doesnt have a range or voltage

    // Call this to check against the pin type constraints:
    if ( (!PrIForceRange->Validate(pins, st.Irange)) || (!PrIForce->Validate(pins, st.Iforce)) )
      return false;
      
    if (!validateIForceAgainstIRange(pins, st))
      return false;
      
    if ( (!PrVClampMin->Validate(pins, st.Vclampmin)) || (!PrVClampMax->Validate(pins, st.Vclampmax)) )
      return false;
    
    if (!validateVClamps(pins, st))
      return false;
    break;
    
    
  case UTL_VI_SET_VCLAMPS_TASK:
    if ( (!PrVClampMin->Validate(pins, st.Vclampmin)) || (!PrVClampMax->Validate(pins, st.Vclampmax)) )
      return false;
      
    if (!validateVClamps(pins, st))
      return false;
    break;
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (MWPPMU/FORCEI_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task)

  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

bool MWPPMU_PR_FORCEI_SETUP::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;

  // Call the validate methods of the atomic properties, for which
  // there have to be global references:

  switch (st.Task)
  {
  case UTL_VI_FORCEI_TASK:
    if (!PrIForce->Validate(hwType, st.Iforce[pinIndex]))
      return false;
    break;
  case UTL_VI_FORCEI_WITH_RANGE_TASK:
    if (!PrIForce->Validate(hwType, st.Iforce[pinIndex]) ||
        !PrIForceRange->Validate(hwType, st.Irange[pinIndex]))
      return false;
    if (!validateIForceAgainstIRange(hwType, pinIndex, st))
      return false;
    break;
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK:
    if (!PrIForce->Validate(hwType, st.Iforce[pinIndex]) ||
        !PrIForceRange->Validate(hwType, st.Irange[pinIndex]))
      return false;
    if (!validateIForceAgainstIRange(hwType, pinIndex, st))
      return false;
    if (!PrVClampMin->Validate(hwType, st.Vclampmin[pinIndex]) ||
        !PrVClampMax->Validate(hwType, st.Vclampmax[pinIndex]))
      return false;

    // Let's say we have interdependent clamps. Don't bother to do the single-valued
    // approach since the HW type validation is not mission-critical.
    if (!validateVClamps(hwType, pinIndex, st))
      return false;
    break;
  case UTL_VI_SET_VCLAMPS_TASK:
    if (!PrVClampMin->Validate(hwType, st.Vclampmin[pinIndex]) ||
        !PrVClampMax->Validate(hwType, st.Vclampmax[pinIndex]))
      return false;

    // Let's say we have interdependent clamps. Don't bother to do the single-valued
    // approach since the HW type validation is not mission-critical.
    if (!validateVClamps(hwType, pinIndex, st))
      return false;
    break;
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (MWPPMU/FORCEI_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch(st.Task)

  return true;
}//bool Validate (int hwType, int pinIndex, ...

void MWPPMU_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  const UTL_VI_FORCEI_SETUP_STRUCT& st = (const UTL_VI_FORCEI_SETUP_STRUCT&)value;
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  bool redundant(true);
  utl_IPinMLIter pinItr;
  VIMeasureTypeM1D measTypes;
  bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));

  switch (st.Task) {
  case UTL_VI_FORCEI_TASK:
  case UTL_VI_FORCEI_WITH_RANGE_TASK: {
    FloatM1D vClampMins;
    bool const isSameVClampMin(PrVClampMin->GetScalar(pins, vClampMins));
    FloatM1D vClampMaxs;
    bool const isSameVClampMax(PrVClampMax->GetScalar(pins, vClampMaxs));

    if (isSameMeasType &&
        isSameVClampMin &&
        isSameVClampMax &&
        st.Iforce.GetDataConfig() == SV_SCALAR_S &&
        st.Irange.GetDataConfig() == SV_SCALAR_S)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      bool isAnyValueModified(false);
      double const & iForce(st.Iforce.GetScalarValue());
      double const & iRange(st.Irange.GetScalarValue());
      double const & vClampMin(vClampMins.GetScalarValue());
      double const & vClampMax(vClampMaxs.GetScalarValue());
      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
      double actualIRange;
      if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
        return;

      // Note: Check of PrForceType->IsRedundant() will protect against change between ForceV (making clamps dirty) to ForceI
      for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        isAnyValueModified = !PrForceType->IsRedundant(inst, VI_FORCE_I) ||
                             !PrIForce->IsRedundant(inst, iForce) ||
                             !PrIForceRange->IsRedundant(inst, actualIRange);
      }
      if (!isAnyValueModified)
        return; // nothing has changed, nothing to do

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
      try {
        if (instrument != NULL) {
            // Program the current force, range, and type for MWPPMU
            if (!setCurrent(
                            instrument,
                            sigrefID,
                            iForce,
                            actualIRange,
                            vClampMin,
                            vClampMax,
                            measType))
                return;
        }
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          PrIForce->SetCache(inst, iForce);
          PrIForceRange->SetCache(inst, actualIRange);
          PrForceType->SetCache(inst, VI_FORCE_I);
          PrVClampMin->SetCache(inst, vClampMin); // Even though its same value as cache, this is to clear the dirty flag in cache
          PrVClampMax->SetCache(inst, vClampMax); // Even though its same value as cache, this is to clear the dirty flag in cache
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange)
      redundant = false;
    } else {
      Region_Timer rt ("MWPPMU_PR_FORCEI_SETUP::Write site loop", __FILE__, __LINE__, 0);
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IRFloatM1DIter iForceItr (st.Iforce, pinItr);
      utl_IRFloatM1DIter iRangeItr (st.Irange, pinItr);
      utl_IRFloatM1DIter vClampMinItr (vClampMins, pinItr);
      utl_IRFloatM1DIter vClampMaxItr (vClampMaxs, pinItr);
      utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          double const & iForce(*iForceItr);
          double const & iRange(*iRangeItr);
          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);
          double actualIRange;
          if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
            return;

          // detect if any value is modified for a site
          // Note: Check of PrForceType->IsRedundant() will protect against change between ForceV (making clamps dirty) to ForceI
          if (PrForceType->IsRedundant(inst, VI_FORCE_I) &&
              PrIForce->IsRedundant(inst, iForce) &&
              PrIForceRange->IsRedundant(inst, actualIRange))
            continue; // nothing has changed, nothing to do for this pin

          double const & vClampMin(*vClampMinItr);
          double const & vClampMax(*vClampMaxItr);

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (instrument != NULL) {
                // Program the current force, range, and type for MWPPMU
                if (!setCurrent(
                                instrument,
                                sigrefID,
                                iForce,
                                actualIRange,
                                vClampMin,
                                vClampMax,
                                measType))
                    return;
            }
            PrIForce->SetCache (inst, iForce);
            PrIForceRange->SetCache (inst, actualIRange);
            PrForceType->SetCache(inst, VI_FORCE_I);
            PrVClampMin->SetCache(inst, vClampMin); // Even though its same value as cache, this is to clear the dirty flag in cache
            PrVClampMax->SetCache(inst, vClampMax); // Even though its same value as cache, this is to clear the dirty flag in cache
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(iRange))
          redundant = false;
        }
      }
    }
    break;
  }
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
    if (isSameMeasType &&
        st.Iforce.GetDataConfig()    == SV_SCALAR_S &&
        st.Irange.GetDataConfig()    == SV_SCALAR_S &&
        st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
        st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      bool isAnyValueModified(false);
      double const & iForce(st.Iforce.GetScalarValue());
      double const & iRange(st.Irange.GetScalarValue());
      double const & vClampMin(st.Vclampmin.GetScalarValue());
      double const & vClampMax(st.Vclampmax.GetScalarValue());
      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
      double actualIRange;
      if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
        return;

      for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        isAnyValueModified = !PrForceType->IsRedundant(inst, VI_FORCE_I) ||
                             !PrIForce->IsRedundant(inst, iForce) ||
                             !PrIForceRange->IsRedundant(inst, actualIRange) ||
                             !PrVClampMin->IsRedundant(inst, vClampMin) ||
                             !PrVClampMax->IsRedundant(inst, vClampMax);
      }
      if (!isAnyValueModified)
        return; // nothing has changed, nothing to do

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
      try {
        if (instrument != NULL) {
            // Program the current force, range, and type for MWPPMU
            if (!setCurrent(
                            instrument,
                            sigrefID,
                            iForce,
                            actualIRange,
                            vClampMin,
                            vClampMax,
                            measType))
                return;
        }
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          PrIForce->SetCache(inst, iForce);
          PrIForceRange->SetCache(inst, actualIRange);
          PrVClampMin->SetCache(inst, vClampMin);
          PrVClampMax->SetCache(inst, vClampMax);
          PrForceType->SetCache(inst, VI_FORCE_I);
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange)
      redundant = false;
    } else {
      Region_Timer rt ("MWPPMU_PR_FORCEI_SETUP::Write site loop2", __FILE__, __LINE__, 0);
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IRFloatM1DIter iForceItr (st.Iforce, pinItr);
      utl_IRFloatM1DIter iRangeItr (st.Irange, pinItr);
      utl_IRFloatM1DIter vClampMinItr (st.Vclampmin, pinItr);
      utl_IRFloatM1DIter vClampMaxItr (st.Vclampmax, pinItr);
      utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          double const & iForce(*iForceItr);
          double const & iRange(*iRangeItr);
          double const & vClampMin(*vClampMinItr);
          double const & vClampMax(*vClampMaxItr);
          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);

          // detect if any value is modified for a site
          if (PrForceType->IsRedundant(inst, VI_FORCE_I) &&
              PrIForce->IsRedundant(inst, iForce) &&
              PrIForceRange->IsRedundant(inst, iRange) &&
              PrVClampMin->IsRedundant(inst, vClampMin) &&
              PrVClampMax->IsRedundant(inst, vClampMax))
            continue; // nothing has changed, nothing to do for this pin

          double actualIRange;
          if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
            return;

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (instrument != NULL) {
                // Program the current force, range, and type for MWPPMU
                if (!setCurrent(
                                instrument,
                                sigrefID,
                                iForce,
                                actualIRange,
                                vClampMin,
                                vClampMax,
                                measType))
                    return;
            }
            PrIForce->SetCache(inst, iForce);
            PrIForceRange->SetCache(inst, actualIRange);
            PrVClampMin->SetCache(inst, vClampMin);
            PrVClampMax->SetCache(inst, vClampMax);
            PrForceType->SetCache(inst, VI_FORCE_I);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
            propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(iRange))
          redundant = false;
        }
      }
    }
    break;
  }
  case UTL_VI_SET_VCLAMPS_TASK: {
    FloatM1D iForces;
    bool const isSameIForce(PrIForce->GetScalar(pins, iForces));
    FloatM1D iRanges;
    bool const isSameIRange(PrIForceRange->GetScalar(pins, iRanges));

    if (isSameMeasType &&
        isSameIForce &&
        isSameIRange &&
        st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
        st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      bool isAnyValueModified(false);
      double const & iForce(iForces.GetScalarValue());
      double const & iRange(iRanges.GetScalarValue());
      double const & vClampMin(st.Vclampmin.GetScalarValue());
      double const & vClampMax(st.Vclampmax.GetScalarValue());
      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());

      for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        isAnyValueModified = !PrForceType->IsRedundant(inst, VI_FORCE_I) ||
                             !PrVClampMin->IsRedundant(inst, vClampMin) ||
                             !PrVClampMax->IsRedundant(inst, vClampMax);
      }
      if (!isAnyValueModified)
        return; // nothing has changed, nothing to do

      double actualIRange;
      if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
        return;

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
      try {
        if (instrument != NULL) {
            // Program the current force, range, and type for MWPPMU
            if (!setCurrent(
                            instrument,
                            sigrefID,
                            iForce,
                            actualIRange,
                            vClampMin,
                            vClampMax,
                            measType))
             return;
        }
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          PrVClampMin->SetCache(inst, vClampMin);
          PrVClampMax->SetCache(inst, vClampMax);
          PrForceType->SetCache(inst, VI_FORCE_I);
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax)
      redundant = false;
    } else {
      Region_Timer rt ("MWPPMU_PR_FORCEI_SETUP::Write site loop3", __FILE__, __LINE__, 0);
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IRFloatM1DIter iForceItr (iForces, pinItr);
      utl_IRFloatM1DIter iRangeItr (iRanges, pinItr);
      utl_IRFloatM1DIter vClampMinItr (st.Vclampmin, pinItr);
      utl_IRFloatM1DIter vClampMaxItr (st.Vclampmax, pinItr);
      utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          double const & iForce(*iForceItr);
          double const & iRange(*iRangeItr);
          double const & vClampMin(*vClampMinItr);
          double const & vClampMax(*vClampMaxItr);
          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) *measTypeItr);

          // detect if any value is modified for a site
          if (PrForceType->IsRedundant(inst, VI_FORCE_I) &&
              PrVClampMin->IsRedundant(inst, vClampMin) &&
              PrVClampMax->IsRedundant(inst, vClampMax))
            continue; // nothing has changed, nothing to do for this pin

          double actualIRange;
          if (!promoteForceRange(VI_FORCE_I, iRange, actualIRange))
            return;

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (instrument != NULL) {
                // Program the current force, range, and type for MWPPMU
                if (!setCurrent(
                                instrument,
                                sigrefID,
                                iForce,
                                actualIRange,
                                vClampMin,
                                vClampMax,
                                measType))
                    return;
            }
            PrVClampMin->SetCache(inst, vClampMin);
            PrVClampMax->SetCache(inst, vClampMax);
            PrForceType->SetCache(inst, VI_FORCE_I);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), FloatS(vClampMin),
            propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), FloatS(vClampMax))
          redundant = false;
        }
      }
    }
    break;
  }
  default:
    break; // should never reach here thanks to Validate

  }//switch;

  // Queue a settling delay. Note that this might depend on the  setup (e.g. range, etc.).
  // The Delay Manager can be obtained from the driver base class and stored globally.
  //if (!redundant)
  //  DelayManager->QueueSystemDelay(10e-5); // TBD: need to figure out the delay for MWPPMU
}//write

bool MWPPMU_PR_FORCEI_SETUP::validateVClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  // Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
  if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
      st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
  {
    double const & vClampMax(st.Vclampmax.GetScalarValue());
    double const & vClampMin(st.Vclampmin.GetScalarValue());
    if ((vClampMax - vClampMin) < MIN_INIT)
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
        UTL_VOID,                       // no pin
        NO_SITES,                       // no sites
        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN),
        st.Vclampmin,
        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX),
        st.Vclampmax,
        "Min constraint",
        FloatS(MIN_INIT),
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
       if (*maxiter - *miniter < MIN_INIT)
       {
         UTL_ReportError(
           UTL_ERR_PARAMETER_OUT_OF_RANGE,
           "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
           *pinItr,                      // pin/site info
           propMgr->GetPropertyName(VI_PR_VCLAMP_MIN),
           st.Vclampmin,
           propMgr->GetPropertyName(VI_PR_VCLAMP_MAX),
           st.Vclampmax,
           "Min constraint",
           FloatS(MIN_INIT),
           __FILE__,
           __LINE__);
         return false;
       }//if *maxiter - *miniter
     }// for (pinItr = pins.Begin()
   }//else

   return true;
}//validateVClamps(const utl_IPinML& pins, ...

bool MWPPMU_PR_FORCEI_SETUP::validateVClamps(
  int hwType,
  int pinIndex,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    double const & vClampMax(st.Vclampmax[*siter][pinIndex]);
    double const & vClampMin(st.Vclampmin[*siter][pinIndex]);
    if ((vClampMax - vClampMin) < MIN_INIT)
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
        hwType, // harddware type
        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN),
        FloatS(vClampMin),
        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX),
        FloatS(vClampMax),
        "Min constraint",
        FloatS(MIN_INIT),
        __FILE__,
        __LINE__);
      return false;
    }
  }

  return true;
}//validateVClamps(int hwType, int pinIndex, ...

bool MWPPMU_PR_FORCEI_SETUP::validateIForceAgainstIRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  if (st.Irange.GetDataConfig() == SV_SCALAR_S &&
      st.Iforce.GetDataConfig() == SV_SCALAR_S)
  {
    double iRange(st.Irange.GetScalarValue());
    double const & iForce(st.Iforce.GetScalarValue());
    double actualForceRange;
    if (!promoteForceRange(VI_FORCE_I, iRange, actualForceRange))
      return false;
    if (fabs(iForce) > actualForceRange) { // range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force current value out of range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
                      propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
                      "Min constraint", FloatS(-iRange),
                      "Max constraint", FloatS(iRange),
                      __FILE__, __LINE__);
      return false;
    }
    // validate force against user constrained range
    iRange = fabs(iRange);
    if (fabs(iForce) - iRange > getForceILsb(actualForceRange)) { // validate against user constraints
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force current value out of constrained range",
                      *propMgr->GetCurrentPins(), NO_SITES,
                      propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
                      propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange,
                      "Min constraint", FloatS(-iRange),
                      "Max constraint", FloatS(iRange),
                      __FILE__, __LINE__);
      return false;
    }
  }
  else
  {
    // The range/force values are not single valued, we have to iterate:
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter iForceItr (st.Iforce, pinItr), iRangeItr (st.Irange, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      double iRange(*iRangeItr);
      double const & iForce(*iForceItr);
      double actualForceRange;
      if (!promoteForceRange(VI_FORCE_I, iRange, actualForceRange))
        return false;
      if (fabs(iForce) > actualForceRange) { // range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force current value out of range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(iRange),
                        "Min constraint", FloatS(-iRange),
                        "Max constraint", FloatS(iRange),
                        __FILE__, __LINE__);
        return false;
      }
      // validate force against user constrained range
      iRange = fabs(iRange);
      if (fabs(iForce) - iRange > getForceILsb(actualForceRange)) { // validate against user constraints
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                        "Force current value out of constrained range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_IFORCE), FloatS(iForce),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), FloatS(*iRangeItr),
                        "Min constraint", FloatS(-iRange),
                        "Max constraint", FloatS(iRange),
                        __FILE__, __LINE__);
        return false;
      }
    }
  }
  return true;
}//validateIForceAgainstIRange(const utl_IPinML& pins, ...

bool MWPPMU_PR_FORCEI_SETUP::validateIForceAgainstIRange(
  int hwType,
  int pinIndex,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
  {
    double const & iRange(st.Irange[*siter][pinIndex]);
    double const & iForce(st.Iforce[*siter][pinIndex]);
    if (fabs(iForce) > fabs(iRange)) { // range is symmetrical
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Force current value out of range.",
        hwType, // harddware type
        "Value",
        FloatS(iForce),
        "Min constraint",
        FloatS(-iRange),
        "Max constraint",
        FloatS(iRange),
        __FILE__,
        __LINE__);
      return false;
    }
  }
  return true;
}//validateIForceAgainstIRange(int pinIndex, ...

bool MWPPMU_PR_FORCEI_SETUP::setCurrent(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  double const & iForce,
  double const & iRange,
  double const & vClampMin,
  double const & vClampMax,
  VI_MEASURE_TYPE measType)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setCurrent for an undefined instrument type" << std::endl;
      return false;
  }
  CSC::DMD::CSCForceMode mode((measType == VI_MEASURE_I) ? CSC::DMD::IFIM : CSC::DMD::IFVM);
  instrument->pmu()->setForceMode(sigrefID, mode);
  instrument->pmu()->setVClampPositive(sigrefID, vClampMax);
  instrument->pmu()->setVClampNegative(sigrefID, vClampMin);
  instrument->pmu()->setIForce(sigrefID, iForce, iRange);
#ifdef HW_DEBUG
  readHwStatus(DBG_CLAMP|DBG_FORCE, "MWPPMU_PR_FORCEI_SETUP::setCurrent(): ", instrument, sigrefID);
#endif

  return true;
}

/*******************************************************
*****               Measure Section                 ****
*******************************************************/

/////////////////////////////////////////
// class MWPPMU_PR_MEASURE_INITIALIZE
/////////////////////////////////////////

void MWPPMU_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
  /*
  " Number of samples - 1
  " Inter-sample delay - 0s
  " Measure filter type - FILTER_BYPASS
  " Measure range - maximum open
  " Invalid measure value - UTL_FAIL_VALUE
  */
  int val(value);
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter pinItr;

  VIForceTypeM1D forceTypes;
  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
  VIMeasureTypeM1D measTypes;
  bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
  FloatM1D vRanges;
  bool const isSameVRange(PrMeasureVRange->GetScalar(pins, vRanges));
  FloatM1D iRanges;
  bool const isSameIRange(PrMeasureIRange->GetScalar(pins, iRanges));
  FloatM1D vForceRanges;
  bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
  FloatM1D iForceRanges;
  bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));

  if (isSameForceType        &&
      isSameMeasType         &&
      isSameVRange           &&
      isSameIRange           &&
      isSameVForceRange      &&
      isSameIForceRange)
  {
    VI_FORCE_TYPE const forceType(forceTypes.GetScalarValue());
    VI_MEASURE_TYPE     measType(measTypes.GetScalarValue());

    double const &vForceRange(vForceRanges.GetScalarValue());
    double const &iForceRange(iForceRanges.GetScalarValue());
    double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
    double const &oldMeasRange((measType == VI_MEASURE_V) ? vRanges.GetScalarValue() : iRanges.GetScalarValue());
    double actualMeasRange((measType == VI_MEASURE_V) ? DEFAULT_VRANGE : DEFAULT_IRANGE);

    bool const isSameForceMeasType(
      (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
      (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
    if (isSameForceMeasType) {
      // promote the measure range to force range
      actualMeasRange = actualForceRange;
    }
    bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);

    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
    try {
      if (instrument != NULL)
          setMeasInit(
                      instrument,
                      sigrefID,
                      measType,
                      actualMeasRange,
                      isMeasRangeChanged);

      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (measType == VI_MEASURE_V)
          PrMeasureVRange->SetCache (inst, actualMeasRange);
        else
          PrMeasureIRange->SetCache (inst, actualMeasRange);
        PrMeasureSamples->SetCache (inst, DEFAULT_MEASURE_SAMPLES);
        PrMeasureDelay->SetCache (inst, 0);
        PrMeasureInvalid->SetCache (inst, UTL_FAIL_VALUE);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_MEASURE_INITIALIZE), IntS(val))
  } else {
      Region_Timer rt ("MWPPMU_PR_MEASURE_INITIALIZE::Write site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IREnumM1DIter  forceTypeItr(forceTypes, pinItr);
    utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);
    utl_IRFloatM1DIter measVRangeItr(vRanges, pinItr);
    utl_IRFloatM1DIter measIRangeItr(iRanges, pinItr);
    utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
    utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)  (*forceTypeItr));
        VI_MEASURE_TYPE     measType((VI_MEASURE_TYPE) (*measTypeItr));
        double const &vForceRange(*vForceRangeItr);
        double const &iForceRange(*iForceRangeItr);
        double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
        double const &oldMeasRange((measType == VI_MEASURE_V) ? *measVRangeItr : *measIRangeItr);
        double actualMeasRange((measType == VI_MEASURE_I) ? DEFAULT_IRANGE : DEFAULT_VRANGE);

        bool const isSameForceMeasType(
          (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
          (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
        if (isSameForceMeasType) {
          actualMeasRange = actualForceRange;
        }
        bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              setMeasInit(
                          instrument,
                          sigrefID,
                          measType,
                          actualMeasRange,
                          isMeasRangeChanged);

          if (measType == VI_MEASURE_V)
            PrMeasureVRange->SetCache (inst, actualMeasRange);
          else
            PrMeasureIRange->SetCache (inst, actualMeasRange);
          PrMeasureSamples->SetCache (inst, DEFAULT_MEASURE_SAMPLES);
          PrMeasureDelay->SetCache (inst, 0);
          PrMeasureInvalid->SetCache (inst, UTL_FAIL_VALUE);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_INITIALIZE), IntS(val))
      }
    }
  }
}

void MWPPMU_PR_MEASURE_INITIALIZE::setMeasInit(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  VI_MEASURE_TYPE measType,
  double const & actualMeasRange,
  bool isMeasRangeChanged)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasInit for an undefined instrument type" << std::endl;
      return;
  }
 // TBD
  instrument->pmu()->setMultiple(sigrefID, DEFAULT_MEASURE_SAMPLES);
  if (isMeasRangeChanged) {
    if (measType == VI_MEASURE_V)
      instrument->pmu()->setVMeasRange(sigrefID, actualMeasRange);
    else
      instrument->pmu()->setIMeasRange(sigrefID, actualMeasRange);
  }
}

/////////////////////////////////////////
// class MWPPMU_PR_MEASURE_CLEAR
/////////////////////////////////////////

void MWPPMU_PR_MEASURE_CLEAR::Write(const utl_IPinML& pins, const int& value)
{
  utl_IPinMLIter pinItr;
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    MeasuredSamples & measuredSamples(measuredSampleMap[inst]);
    measuredSamples.clear();
  }
}

/////////////////////////////////////////
// class MWPPMU_PR_READ_MEASURE_AVERAGE
/////////////////////////////////////////

void MWPPMU_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& results)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  int const numPins(pins.GetNumPins());
  VIMeasureModeM1D measModeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_MODE, pins, measModeM1D);
  VIMeasureTypeM1D measTypeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_TYPE, pins, measTypeM1D);
  UnsignedM1D sampleM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_SAMPLES, pins, sampleM1D);
  FloatM1D invalidM1D(numPins);
  propMgr->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);

  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter   resultItr(results, pinItr);
  utl_IREnumM1DIter     measModeItr(measModeM1D, pinItr);
  utl_IREnumM1DIter     measTypeItr(measTypeM1D, pinItr);
  utl_IRUnsignedM1DIter sampleItr(sampleM1D, pinItr);
  utl_IRFloatM1DIter    invalidItr(invalidM1D, pinItr);

#ifdef HW_DEBUG
  {
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      int const dmdSite = UTL_DMDSites::getDMDSite(site);
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        readHwStatus(DBG_ALL, "MWPPMU_PR_READ_MEASURE_AVERAGE::Read(): before calling acquire()", instrument, sigrefID);
      }
    }
  }
#endif

  // get signal per pingroup (for this instrument only)
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));

  csc::UINT32 measuredCount;
  try {
    if (instrument != NULL)
        instrument->pmu()->getMultiple(sigrefID, measuredCount);
  }
  // TBD: need to re-work on the errors
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), sampleM1D)

  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
      VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)*measModeItr);
      VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE)*measTypeItr);
      unsigned int const sample(*sampleItr);
      unsigned int const measSamples(measMode == VI_MEASURE_AVERAGE ? MIN_MEASURE_SAMPLES : sample);
      double const & invalid(*invalidItr); // TBD: need to figure out how to use invalid value?

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        double measuredValue;
        if (measMode == VI_MEASURE_AVERAGE) {
          if (measSamples > measuredCount) {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Incorrect captured count (MWPPMU/READ_MEASURE_AVERAGE)",
              site,
              UnsignedS(measuredCount),
              __FILE__,
              __LINE__);
            return;
          }
          if (instrument != NULL) {
              if (measType == VI_MEASURE_V)
                  instrument->pmu()->getMeasValueV(sigrefID, measuredValue);
              else
                  instrument->pmu()->getMeasValueI(sigrefID, measuredValue);
          }
        }

        if (!isSim()) {
          if (measMode == VI_MEASURE_AVERAGE) {
            *resultItr = measuredValue;
          } else {
            int const inst((*pinItr).GetInstance());
            MeassuredSampleMap::const_iterator measSampleItr(measuredSampleMap.find(inst));
            if (measSampleItr != measuredSampleMap.end()) {
              MeasuredSamples const &measuredSamples(measSampleItr->second);
              double sum(0.0);
              MeasuredSamples::const_iterator itr(measuredSamples.begin());
              MeasuredSamples::const_iterator end(measuredSamples.end());
              for ( ; itr != end; ++itr)
                sum += *itr;
              *resultItr = sum / measuredSamples.size();
            }
          }
        } else {
          // since this function return measure average, the measure value is 0
          // for both measure modes
          *resultItr = 0.0;
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(sample),
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
    }//pinItr
  }//site
}//read

/////////////////////////////////////////
// class MWPPMU_PR_READ_MEASURE_SAMPLES
/////////////////////////////////////////

void MWPPMU_PR_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& results)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  int const numPins(pins.GetNumPins());
  VIMeasureModeM1D measModeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_MODE, pins, measModeM1D);
  VIMeasureTypeM1D measTypeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_TYPE, pins, measTypeM1D);
  UnsignedM1D sampleM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_SAMPLES, pins, sampleM1D);
  FloatM1D invalidM1D(numPins);
  propMgr->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);

  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter     measModeItr(measModeM1D, pinItr);
  utl_IREnumM1DIter     measTypeItr(measTypeM1D, pinItr);
  utl_IRUnsignedM1DIter sampleItr(sampleM1D, pinItr);
  utl_IRFloatM1DIter    invalidItr(invalidM1D, pinItr);

  // get signal per pingroup (for this instrument only)
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
  csc::UINT32 measuredCount;
  try {
    if (instrument != NULL)
        instrument->pmu()->getMultiple(sigrefID, measuredCount);
  }
  // TBD: need to re-work on the errors
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), sampleM1D)

  int const totalDataSize(results.GetSize(1));

  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);

    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      int const pinIdx((*pinItr).GetPinIndex());

      VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)*measModeItr);
      VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE)*measTypeItr);
      unsigned int const sample(*sampleItr);
      unsigned int const measSamples(measMode == VI_MEASURE_AVERAGE ? MIN_MEASURE_SAMPLES : sample);
      double const & invalid(*invalidItr);

      if (measSamples > totalDataSize) {
        std::stringstream msg;
        msg << "The array data size (" << totalDataSize
            << ") allocated for FloatM2D is smaller than the actual measure samples ("
            << measSamples << ").";

        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          msg.str().c_str(),
          site,
          UTL_VOID,
          __FILE__,
          __LINE__);
        return;
      }

      double *resultPtr, *resultEnd;
      FloatS2DRef tmpRef = results[site];
      tmpRef.GetPointers(resultPtr, resultEnd);
      resultPtr += (pinIdx * measSamples);

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        double measuredValue;
        if (measMode == VI_MEASURE_AVERAGE) {
          if (measSamples > measuredCount) {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Incorrect captured count (MWPPMU/READ_MEASURE_SAMPLES)",
              site,
              UnsignedS(measuredCount),
              __FILE__,
              __LINE__);
            return;
          }
          if (instrument != NULL) {
              if (measType == VI_MEASURE_V)
                  instrument->pmu()->getMeasValueV(sigrefID, measuredValue);
              else
                  instrument->pmu()->getMeasValueI(sigrefID, measuredValue);
          }
        }

        int idx(0);
        if (!isSim()) {
          if (measMode == VI_MEASURE_AVERAGE) {
            // measSamples is always 1 for the measure mode = measure average
            for ( ; idx < measSamples; ++idx)
              resultPtr[idx] = measuredValue;
          } else {
            int const inst((*pinItr).GetInstance());
            MeassuredSampleMap::const_iterator measSampleItr(measuredSampleMap.find(inst));
            if (measSampleItr != measuredSampleMap.end()) {
              MeasuredSamples const &measuredSamples(measSampleItr->second);
              MeasuredSamples::const_iterator valueItr(measuredSamples.begin());
              MeasuredSamples::const_iterator valueEnd(measuredSamples.end());
              for ( ; valueItr != valueEnd && idx < measSamples; ++idx, ++valueItr)
                resultPtr[idx] = *valueItr;
            }
          }
        } else {
          for ( ; idx < measSamples; ++idx)
            resultPtr[idx] = 0.0;
        }
        for ( ; idx < totalDataSize; ++idx) // padded with invalid measured value
          resultPtr[idx] = invalid;
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(sample),
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
    }//pinItr
  }//site
}

/////////////////////////////////////////
// class MWPPMU_PR_READ_MEASURE_COUNT
/////////////////////////////////////////

void MWPPMU_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  int const numPins(pins.GetNumPins());
  VIMeasureModeM1D measModeM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_MODE, pins, measModeM1D);
  UnsignedM1D sampleM1D(numPins);
  propMgr->GetProperty(VI_PR_MEASURE_SAMPLES, pins, sampleM1D);
  FloatM1D invalidM1D(numPins);
  propMgr->GetProperty(VI_PR_INVALID_MEASURE_VALUE, pins, invalidM1D);

  utl_IPinMLIter pinItr;
  utl_IRWUnsignedM1DIter resultItr(results, pinItr);
  utl_IREnumM1DIter      measModeItr(measModeM1D, pinItr);
  utl_IRUnsignedM1DIter  sampleItr(sampleM1D, pinItr);
  utl_IRFloatM1DIter     invalidItr(invalidM1D, pinItr);

  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
      VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)*measModeItr);
      unsigned int const sample(*sampleItr);

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        csc::UINT32 measuredCount;
        if (instrument != NULL)
            instrument->pmu()->getMultiple(sigrefID, measuredCount);
        if (!isSim()) {
          if (measMode == VI_MEASURE_AVERAGE) {
            if (sample != measuredCount) {
              UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                "Incorrect captured count (MWPPMU/READ_MEASURE_COUNT)",
                site,
                UnsignedS(measuredCount),
                __FILE__,
                __LINE__);
              return;
            }
          }
        }
        *resultItr = (measMode == VI_MEASURE_AVERAGE) ? MIN_MEASURE_SAMPLES : sample;
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(sample),
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
    }//pinItr
  }//site
}

/////////////////////////////////////////
// class MWPPMU_PR_MEASURE_SETUP
/////////////////////////////////////////

bool MWPPMU_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
    // TBD: need to make sure if we can support measure samples or not?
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
      "Unsupported API (MWPPMU_PR_MEASURE_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

bool MWPPMU_PR_MEASURE_SETUP::Validate (int hwType, int pinIndex, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  switch (st.Task)
  {
  case UTL_VI_MEASURE_START_TASK:
    if (!PrMeasureType->Validate(hwType, VIMeasureTypeM(st.MeasType)))
      return false;
    if (!PrMeasureMode->Validate(hwType, st.MeasMode[pinIndex]))
      return false;
    if (st.MeasType == VI_MEASURE_I) {
      if (!PrMeasureIRange->Validate(hwType, st.Range[pinIndex]))
        return false;
    } else {
      if (!PrMeasureVRange->Validate(hwType, st.Range[pinIndex]))
        return false;
    }
    // TBD: need to make sure if we can support measure samples or not?
    if (!PrMeasureSamples->Validate(hwType, st.Samples[pinIndex]))
      return false;
    break;
  case UTL_VI_ATOMIC_MEASURE_START_TASK:
    if (!PrMeasureType->Validate(hwType, VIMeasureTypeM(st.MeasType)))
      return false;
    if (!PrMeasureMode->Validate(hwType, st.MeasMode[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
    if (!PrMeasureVRange->Validate(hwType, st.Range[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_IRANGE_TASK:
    if (!PrMeasureIRange->Validate(hwType, st.Range[pinIndex]))
      return false;
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    if (!PrMeasureSamples->Validate(hwType, st.Samples[pinIndex]))
      return false;
    break;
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
      "Unsupported API (OVI_PR_MEASURE_SETUP)",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch
  return true;
}

void MWPPMU_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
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
  case UTL_VI_MEASURE_FILTER_TASK:
    break; // no supported but no fault
  }//switch
}//write

void MWPPMU_PR_MEASURE_SETUP::startMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter pinItr;
  VIForceTypeM1D forceTypes;
  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  FloatM1D vForceRanges;
  bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
  FloatM1D iForceRanges;
  bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));

  if (isSameForceType       &&
      isSameVForceRange     &&
      isSameIForceRange     &&
      st.MeasType.GetDataConfig() == SV_SCALAR_S &&
      st.MeasMode.GetDataConfig() == SV_SCALAR_S &&
      st.Range.GetDataConfig()    == SV_SCALAR_S &&
      st.Samples.GetDataConfig()  == SV_SCALAR_S)
  {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    VI_FORCE_TYPE const    forceType(forceTypes.GetScalarValue());
    VI_MEASURE_TYPE const  measType(st.MeasType.GetScalarValue());
    VI_MEASURE_MODE const  measMode(st.MeasMode.GetScalarValue());
    double const &      measRange(st.Range.GetScalarValue());
    unsigned int const  measSamples(st.Samples.GetScalarValue());
    double actualMeasRange;
    if (!promoteMeasRange(measType, measRange, actualMeasRange))
      return;

    double const &vForceRange(vForceRanges.GetScalarValue());
    double const &iForceRange(iForceRanges.GetScalarValue());
    double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

    bool const isSameForceMeasType(
      (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
      (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
    if (isSameForceMeasType) {
      if (actualMeasRange > actualForceRange) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Measure range is out of force range.",
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Measure Range",
          FloatS(actualMeasRange),
          "Min value of force range",
          FloatS(-actualForceRange),
          "Max value of force range",
          FloatS(actualForceRange),
          __FILE__,
          __LINE__);
        return;
      } else {
        // promote the measure range to force range
        actualMeasRange = actualForceRange;
      }
    }

    unsigned int measFieldModified(0);
    for (pinItr = pins.Begin(); !pinItr.End() && (~(measFieldModified & ALL_MEAS_BITS)); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      checkCache(
        inst,
        measType,
        measMode,
        actualMeasRange,
        measSamples,
        measFieldModified);
    }

    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
    try {
      if (instrument != NULL)
          setMeasure(
                     instrument,
                     sigrefID,
                     pins,
                     forceType,
                     measType,
                     measMode,
                     measMethod,
                     actualMeasRange,
                     measSamples,
                     measFieldModified);

      if (measFieldModified) {
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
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
    // TBD: need to re-work on the errors
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
      propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), st.Range)
  } else {
    Region_Timer rt ("MWPPMU_PR_MEASURE_SETUP::startMeasure site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IREnumM1DIter     forceTypeItr(forceTypes, pinItr);
    VIMeasureTypeM1D      measTypes(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
    utl_IREnumM1DIter     measTypeItr(measTypes, pinItr);
    utl_IREnumM1DIter     measModeItr(st.MeasMode, pinItr);
    utl_IRFloatM1DIter    measRangeItr(st.Range, pinItr);
    utl_IRUnsignedM1DIter measSamplesItr(st.Samples, pinItr);

    utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
    utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        VI_FORCE_TYPE const    forceType((VI_FORCE_TYPE)(*forceTypeItr));
        VI_MEASURE_TYPE const  measType((VI_MEASURE_TYPE)(*measTypeItr));
        VI_MEASURE_MODE const  measMode((VI_MEASURE_MODE)(*measModeItr));
        double const &      measRange(*measRangeItr);
        unsigned int const  measSamples(*measSamplesItr);
        double actualMeasRange;
        if (!promoteMeasRange(measType, measRange, actualMeasRange))
          return;

        double const &vForceRange(*vForceRangeItr);
        double const &iForceRange(*iForceRangeItr);
        double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

        bool const isSameForceMeasType(
          (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
          (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
        if (isSameForceMeasType) {
          if (actualMeasRange > actualForceRange) {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.",
              UTL_VOID, // no pin
              NO_SITES, // no sites
              "Measure Range",
              FloatS(actualMeasRange),
              "Min value of force range",
              FloatS(-actualForceRange),
              "Max value of force range",
              FloatS(actualForceRange),
              __FILE__,
              __LINE__);
            return;
          } else {
            // promote the measure range to force range
            actualMeasRange = actualForceRange;
          }
        }

        unsigned int measFieldModified(0);
        checkCache(
          inst,
          measType,
          measMode,
          actualMeasRange,
          measSamples,
          measFieldModified);

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              setMeasure(
                         instrument,
                         sigrefID,
                         inst,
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
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
          propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), FloatS(measRange))
      }
    }
  }
}

void MWPPMU_PR_MEASURE_SETUP::startAtomicMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter pinItr;
  VIForceTypeM1D forceTypes;
  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  FloatM1D vRanges;
  bool const isSameVRange(PrMeasureVRange->GetScalar(pins, vRanges));
  FloatM1D iRanges;
  bool const isSameIRange(PrMeasureIRange->GetScalar(pins, iRanges));
  UnsignedM1D samples;
  bool const isSameSample(PrMeasureSamples->GetScalar(pins, samples));
  FloatM1D vForceRanges;
  bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
  FloatM1D iForceRanges;
  bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));

  if (isSameForceType       &&
      isSameVRange          &&
      isSameIRange          &&
      isSameSample          &&
      isSameVForceRange     &&
      isSameIForceRange     &&
      st.MeasType.GetDataConfig() == SV_SCALAR_S &&
      st.MeasMode.GetDataConfig() == SV_SCALAR_S)
  {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    VI_FORCE_TYPE const    forceType(forceTypes.GetScalarValue());
    VI_MEASURE_TYPE const  measType(st.MeasType.GetScalarValue());
    VI_MEASURE_MODE const  measMode(st.MeasMode.GetScalarValue());
    double actualMeasRange((measType == VI_MEASURE_I) ? iRanges.GetScalarValue() : vRanges.GetScalarValue());
    unsigned int const  measSamples(samples.GetScalarValue());

    double const &vForceRange(vForceRanges.GetScalarValue());
    double const &iForceRange(iForceRanges.GetScalarValue());
    double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

    bool const isSameForceMeasType(
      (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
      (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
    if (isSameForceMeasType) {
      if (actualMeasRange > actualForceRange) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Measure range is out of force range.",
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Measure Range",
          FloatS(actualMeasRange),
          "Min value of force range",
          FloatS(-actualForceRange),
          "Max value of force range",
          FloatS(actualForceRange),
          __FILE__,
          __LINE__);
        return;
      } else {
        // promote the measure range to force range
        actualMeasRange = actualForceRange;
      }
    }

    unsigned int measFieldModified(0);
    for (pinItr = pins.Begin(); !pinItr.End() && (~(measFieldModified & ALL_MEAS_BITS)); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      checkCache(
        inst,
        measType,
        measMode,
        measFieldModified);
    }
    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
    try {
      if (instrument != NULL)
          setMeasure(
                     instrument,
                     sigrefID,
                     pins,
                     forceType,
                     measType,
                     measMode,
                     measMethod,
                     actualMeasRange,
                     measSamples,
                     measFieldModified);

      if (measFieldModified) {
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          updateCache(
            inst,
            measType,
            measMode,
            measFieldModified);
        }
      }
    }
    // TBD: need to re-work on the errors
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
      propMgr->GetPropertyName(VI_PR_MEASURE_MODE), st.MeasMode)
  } else {
    Region_Timer rt ("MWPPMU_PR_MEASURE_SETUP::startAtomicMeasure site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IREnumM1DIter     forceTypeItr(forceTypes, pinItr);
    VIMeasureTypeM1D      measTypes(pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
    utl_IREnumM1DIter     measTypeItr(measTypes, pinItr);
    utl_IREnumM1DIter     measModeItr(st.MeasMode, pinItr);
    utl_IRFloatM1DIter    measVRangeItr(vRanges, pinItr);
    utl_IRFloatM1DIter    measIRangeItr(iRanges, pinItr);
    utl_IRUnsignedM1DIter measSamplesItr(samples, pinItr);

    utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
    utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        VI_FORCE_TYPE const   forceType((VI_FORCE_TYPE)  (*forceTypeItr));
        VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE) (*measTypeItr));
        VI_MEASURE_MODE const measMode((VI_MEASURE_MODE) (*measModeItr));
        double actualMeasRange((measType == VI_MEASURE_I) ? *measIRangeItr : *measVRangeItr);
        unsigned int const  measSamples(*measSamplesItr);

        double const &vForceRange(*vForceRangeItr);
        double const &iForceRange(*iForceRangeItr);
        double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

        bool const isSameForceMeasType(
          (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
          (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
        if (isSameForceMeasType) {
          if (actualMeasRange > actualForceRange) {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.",
              UTL_VOID, // no pin
              NO_SITES, // no sites
              "Measure Range",
              FloatS(actualMeasRange),
              "Min value of force range",
              FloatS(-actualForceRange),
              "Max value of force range",
              FloatS(actualForceRange),
              __FILE__,
              __LINE__);
            return;
          } else {
            // promote the measure range to force range
            actualMeasRange = actualForceRange;
          }
        }

        unsigned int measFieldModified(0);
        checkCache(
          inst,
          measType,
          measMode,
          measFieldModified);

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              setMeasure(
                         instrument,
                         sigrefID,
                         inst,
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
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
          propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
      }
    }
  }
}

void MWPPMU_PR_MEASURE_SETUP::setMeasureRange(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter pinItr;
  bool const isVRange(st.Task == UTL_VI_MEASURE_VRANGE_TASK ? true : false);
  VI_PR const measRangePr(isVRange ? VI_PR_MEASURE_VRANGE : VI_PR_MEASURE_IRANGE);
  VIForceTypeM1D forceTypes;
  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
  VIMeasureTypeM1D measTypes;
  bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
  FloatM1D vForceRanges;
  bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
  FloatM1D iForceRanges;
  bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));

  if (isSameForceType   &&
      isSameMeasType    &&
      isSameVForceRange &&
      isSameIForceRange &&
      st.Range.GetDataConfig() == SV_SCALAR_S)
  {
    VI_FORCE_TYPE const forceType(forceTypes.GetScalarValue());
    VI_MEASURE_TYPE measType(measTypes.GetScalarValue());
    double const &measRange(st.Range.GetScalarValue());
    double const &vForceRange(vForceRanges.GetScalarValue());
    double const &iForceRange(iForceRanges.GetScalarValue());
    double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

    bool isMeasTypeChanged(false);
    if (isVRange) {
      // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
      if (measType != VI_MEASURE_V) {
        measType = VI_MEASURE_V; // switch measure type to match with vrange
        isMeasTypeChanged = true;
      }
    } else {
      // If measure type is not current, we need set the force/measure mode to have a current measure type
      if (measType != VI_MEASURE_I) {
        measType = VI_MEASURE_I; // switch measure type to match with irange
        isMeasTypeChanged = true;
      }
    }
    double actualMeasRange;
    if (!promoteMeasRange(measType, measRange, actualMeasRange))
      return;
    if (!isMeasTypeChanged) {
      bool isMeasRangeModified(false);
      for (pinItr = pins.Begin(); !pinItr.End() && !isMeasRangeModified; ++pinItr) {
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
        return;
    }
    bool const isSameForceMeasType(
      (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
      (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
    if (isSameForceMeasType) {
      if (actualMeasRange > actualForceRange) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Measure range is out of force range.",
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Measure Range",
          FloatS(actualMeasRange),
          "Min value of force range",
          FloatS(-actualForceRange),
          "Max value of force range",
          FloatS(actualForceRange),
          __FILE__,
          __LINE__);
        return;
      } else {
        // promote the measure range to force range
        actualMeasRange = actualForceRange;
      }
    }

    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
    try {
      if (instrument != NULL)
         setMeasRange(
                      instrument,
                      sigrefID,
                      forceType,
                      measType,
                      isMeasTypeChanged,
                      isVRange,
                      actualMeasRange);

      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (isVRange)
          PrMeasureVRange->SetCache(inst, actualMeasRange);
        else
          PrMeasureIRange->SetCache(inst, actualMeasRange);
        if (isMeasTypeChanged)
          PrMeasureType->SetCache(inst, measType);
      }
    }
    // TBD: need to re-work on the errors
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
      propMgr->GetPropertyName(measRangePr), st.Range)
  } else {
    Region_Timer rt ("MWPPMU_PR_MEASURE_SETUP::setMeasureRange site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IREnumM1DIter  forceTypeItr(forceTypes, pinItr);
    utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);
    utl_IRFloatM1DIter measRangeItr(st.Range, pinItr);
    utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
    utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)(*forceTypeItr));
        VI_MEASURE_TYPE measType((VI_MEASURE_TYPE)(*measTypeItr));
        double const & measRange(*measRangeItr);
        double const &vForceRange(*vForceRangeItr);
        double const &iForceRange(*iForceRangeItr);
        double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
        bool isMeasTypeChanged(false);
        if (isVRange) {
          // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
          if (measType == VI_MEASURE_I) {
            measType = VI_MEASURE_V; // switch measure type to match with vrange
            isMeasTypeChanged = true;
          }
        } else {
          // If measure type is not current, we need set the force/measure mode to have a current measure type
          if (measType != VI_MEASURE_I) {
            measType = VI_MEASURE_I; // switch measure type to match with irange
            isMeasTypeChanged = true;
          }
        }
        double actualMeasRange;
        if (!promoteMeasRange(measType, measRange, actualMeasRange))
          return;

        if (!isMeasTypeChanged) {
          if (isVRange) {
            if (!PrMeasureVRange->IsRedundant(inst, actualMeasRange))
              continue;
          } else {
            if (!PrMeasureIRange->IsRedundant(inst, actualMeasRange))
              continue;
          }
        }

        bool const isSameForceMeasType(
          (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
          (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
        if (isSameForceMeasType) {
          if (actualMeasRange > actualForceRange) {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.",
              UTL_VOID, // no pin
              NO_SITES, // no sites
              "Measure Range",
              FloatS(actualMeasRange),
              "Min value of force range",
              FloatS(-actualForceRange),
              "Max value of force range",
              FloatS(actualForceRange),
              __FILE__,
              __LINE__);
            return;
          } else {
            // promote the measure range to force range
            actualMeasRange = actualForceRange;
          }
        }

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              setMeasRange(
                           instrument,
                           sigrefID,
                           forceType,
                           measType,
                           isMeasTypeChanged,
                           isVRange,
                           actualMeasRange);

          if (isVRange)
            PrMeasureVRange->SetCache(inst, actualMeasRange);
          else
            PrMeasureIRange->SetCache(inst, actualMeasRange);
          if (isMeasTypeChanged)
            PrMeasureType->SetCache(inst, measType);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
          propMgr->GetPropertyName(measRangePr), FloatS(measRange))
      }
    }
  }
}

void MWPPMU_PR_MEASURE_SETUP::setMeasureSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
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
    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
    try {
      if (instrument != NULL)
          instrument->pmu()->setMultiple(sigrefID,
                          ((measMode == VI_MEASURE_AVERAGE) ? measSamples : MIN_MEASURE_SAMPLES));

      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        PrMeasureSamples->SetCache(inst, measSamples);
      }
    }
    // TBD: need to re-work on the errors
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), st.Samples,
      propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
  } else {
    Region_Timer rt ("MWPPMU_PR_MEASURE_SETUP::setMeasureSamples site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IRUnsignedM1DIter measSamplesItr(st.Samples, pinItr);
    utl_IREnumM1DIter     measModeItr(measModes, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        unsigned int const measSamples(*measSamplesItr);
        VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)*measModeItr);

        if (PrMeasureSamples->IsRedundant(inst, measSamples))
          continue;

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              instrument->pmu()->setMultiple(sigrefID,
                              ((measMode == VI_MEASURE_AVERAGE) ? measSamples : MIN_MEASURE_SAMPLES));

          PrMeasureSamples->SetCache(inst, measSamples);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(measSamples),
          propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
      }
    }
  }
}

void MWPPMU_PR_MEASURE_SETUP::measureAvgSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  utl_IPinMLIter pinItr, refPinItr;
  bool const isMeasAvg(
    (st.Task == UTL_VI_MEASURE_VAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_VDIFF_AVERAGE_TASK) ? true : false);
  bool const isCurrent(
    (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? true : false);
  VIForceTypeM1D forceTypes;
  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
  VIMeasureTypeM1D measTypes;
  bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
  VIMeasureModeM1D measModes;
  bool const isSameMeasMode(PrMeasureMode->GetScalar(pins, measModes));
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  FloatM1D vRanges;
  bool const isSameVRange(PrMeasureVRange->GetScalar(pins, vRanges));
  FloatM1D iRanges;
  bool const isSameIRange(PrMeasureIRange->GetScalar(pins, iRanges));
  UnsignedM1D samples;
  bool const isSameSample(PrMeasureSamples->GetScalar(pins, samples));
  FloatM1D vForceRanges;
  bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
  FloatM1D iForceRanges;
  bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));

  if (isSameForceType        &&
      isSameMeasType         &&
      isSameMeasMode         &&
      isSameVRange           &&
      isSameIRange           &&
      isSameSample           &&
      isSameVForceRange      &&
      isSameIForceRange)
  {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    VI_FORCE_TYPE const forceType(forceTypes.GetScalarValue());
    VI_MEASURE_TYPE     measType(measTypes.GetScalarValue());
    VI_MEASURE_MODE     measMode(measModes.GetScalarValue());
    unsigned int const  measSamples(samples.GetScalarValue());

    double const &vForceRange(vForceRanges.GetScalarValue());
    double const &iForceRange(iForceRanges.GetScalarValue());
    double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

    unsigned int measFieldModified(0);
    if (!isCurrent) {
      // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
      if (measType != VI_MEASURE_V) {
        measType = VI_MEASURE_V; // switch measure type to match with vrange
        measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
      }
    } else {
      // If measure type is not current, we need set the force/measure mode to have current measure type
      if (measType != VI_MEASURE_I) {
        measType = VI_MEASURE_I; // switch measure type to match with irange
        measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
      }
    }
    double actualMeasRange((measType == VI_MEASURE_I) ? iRanges.GetScalarValue() : vRanges.GetScalarValue());
    bool const isSameForceMeasType(
      (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
      (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
    if (isSameForceMeasType) {
      if (actualMeasRange > actualForceRange) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Measure range is out of force range.",
          UTL_VOID, // no pin
          NO_SITES, // no sites
          "Measure Range",
          FloatS(actualMeasRange),
          "Min value of force range",
          FloatS(-actualForceRange),
          "Max value of force range",
          FloatS(actualForceRange),
          __FILE__,
          __LINE__);
        return;
      } else {
        // promote the measure range to force range
        actualMeasRange = actualForceRange;
      }
    }

    // Make sure measMode matches with task
    if (isMeasAvg) {
      if (measMode != VI_MEASURE_AVERAGE) {
        measMode = VI_MEASURE_AVERAGE;
        measFieldModified |= MEAS_MODE_BIT;
      }
    } else {
      if (measMode != VI_MEASURE_SAMPLES) {
        measMode = VI_MEASURE_SAMPLES;
        measFieldModified |= MEAS_MODE_BIT;
      }
    }

    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, MWPPMU_DRIVER::GetHardwareType()));
    try {
      if (instrument != NULL)
          setMeasure(
                     instrument,
                     sigrefID,
                     pins,
                     forceType,
                     measType,
                     measMode,
                     measMethod,
                     actualMeasRange,
                     measSamples,
                     measFieldModified);

      if (measFieldModified) {
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          updateCache(
            inst,
            measType,
            measMode,
            measFieldModified);
        }
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
      propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
      propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
  } else {
      Region_Timer rt ("MWPPMU_PR_MEASURE_SETUP::measureAvgSamples site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IREnumM1DIter     forceTypeItr(forceTypes, pinItr);
    utl_IREnumM1DIter     measTypeItr(measTypes, pinItr);
    utl_IREnumM1DIter     measModeItr(measModes, pinItr);
    utl_IRFloatM1DIter    measVRangeItr(vRanges, pinItr);
    utl_IRFloatM1DIter    measIRangeItr(iRanges, pinItr);
    utl_IRUnsignedM1DIter measSamplesItr(samples, pinItr);

    utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
    utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)  (*forceTypeItr));
        VI_MEASURE_TYPE     measType((VI_MEASURE_TYPE) (*measTypeItr));
        VI_MEASURE_MODE     measMode((VI_MEASURE_MODE) (*measModeItr));
        unsigned int const  measSamples(*measSamplesItr);

        double const &vForceRange(*vForceRangeItr);
        double const &iForceRange(*iForceRangeItr);
        double const &actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

        unsigned int measFieldModified(0);
        if (!isCurrent) {
          // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
          if (measType != VI_MEASURE_V) {
            measType = VI_MEASURE_V; // switch measure type to match with vrange
            measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
          }
        } else {
          // If measure type is not current, we need set the force/measure mode to have current measure type
          if (measType != VI_MEASURE_I) {
            measType = VI_MEASURE_I; // switch measure type to match with irange
            measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
          }
        }
        double actualMeasRange((measType == VI_MEASURE_I) ? *measIRangeItr : *measVRangeItr);
        bool const isSameForceMeasType(
          (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
          (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
        if (isSameForceMeasType) {
          if (actualMeasRange > actualForceRange) {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.",
              UTL_VOID, // no pin
              NO_SITES, // no sites
              "Measure Range",
              FloatS(actualMeasRange),
              "Min value of force range",
              FloatS(-actualForceRange),
              "Max value of force range",
              FloatS(actualForceRange),
              __FILE__,
              __LINE__);
            return;
          } else {
            // promote the measure range to force range
            actualMeasRange = actualForceRange;
          }
        }
        // Make sure the measMode matches with the task
        if (isMeasAvg) {
          if (measMode != VI_MEASURE_AVERAGE) {
            measMode = VI_MEASURE_AVERAGE;
            measFieldModified |= MEAS_MODE_BIT;
          }
        } else {
          if (measMode != VI_MEASURE_SAMPLES) {
            measMode = VI_MEASURE_SAMPLES;
            measFieldModified |= MEAS_MODE_BIT;
          }
        }

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (instrument != NULL)
              setMeasure(
                         instrument,
                         sigrefID,
                         inst,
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
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
          propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
      }
    }
  }
}

void MWPPMU_PR_MEASURE_SETUP::setMeasRange(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  VI_FORCE_TYPE   forceType,
  VI_MEASURE_TYPE measType,
  bool isMeasTypeChanged,
  bool isVRange,
  double const & actualMeasRange)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasRange for an undefined instrument type" << std::endl;
      return;
  }
  if (isMeasTypeChanged) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->pmu()->setForceMode(sigrefID, mode);
  }

  // set measure range
  if (isVRange)
    instrument->pmu()->setVMeasRange(sigrefID, actualMeasRange);
  else
    instrument->pmu()->setIMeasRange(sigrefID, actualMeasRange);
}

void MWPPMU_PR_MEASURE_SETUP::checkCache(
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

void MWPPMU_PR_MEASURE_SETUP::checkCache(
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

void MWPPMU_PR_MEASURE_SETUP::setMeasure(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  utl_IPinML const & pins,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  MEASURE_METHOD measMethod,
  double const & actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): Begin", instrument, sigrefID);
#endif

  if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->pmu()->setForceMode(sigrefID, mode);
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): After set force mode", instrument, sigrefID);
#endif
  }

  if (measFieldModified & MEAS_RANGE_BIT) {
    // set measure range
    if (measType == VI_MEASURE_V)
      instrument->pmu()->setVMeasRange(sigrefID, actualMeasRange);
    else
      instrument->pmu()->setIMeasRange(sigrefID, actualMeasRange);
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): After set measure range", instrument, sigrefID);
#endif

  instrument->pmu()->setMultiple(sigrefID,
    ((measMode == VI_MEASURE_AVERAGE) ? measSamples : MIN_MEASURE_SAMPLES));

  utl_IPinMLIter pinItr;
  if (measMode == VI_MEASURE_SAMPLES) {
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      MeasuredSamples & measuredSamples(measuredSampleMap[inst]);
      measuredSamples.clear();
    }
  }

  // If CPU trigger, we always need to trigger to generate measurement(s)
  unsigned int numOfCpuTrigs((measMode == VI_MEASURE_AVERAGE) ? MIN_MEASURE_SAMPLES : measSamples);
  for (int i = 0; i < numOfCpuTrigs; ++i) {
    if (measMethod == MEASURE_PARALLEL)
      instrument->pmu()->trigger(sigrefID); // trigger all sites and pins to together
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        csc::SignalID const sigrefID(UTL_DMDGetSignalID(*pinItr));
        if (measMethod == MEASURE_SERIAL)
          instrument->pmu()->trigger(sigrefID); // trigger individually per site per pin
        if (measMode == VI_MEASURE_SAMPLES) {
          MeasuredSamples & measuredSamples(measuredSampleMap[inst]);
          double measuredValue;
          if (measType == VI_MEASURE_V)
            instrument->pmu()->getMeasValueV(sigrefID, measuredValue);
          else
            instrument->pmu()->getMeasValueI(sigrefID, measuredValue);
          measuredSamples.push_back(measuredValue);
        }
      }
    }
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): End", instrument, sigrefID);
#endif

}

void MWPPMU_PR_MEASURE_SETUP::setMeasure(
  CSCMultiWaveType *instrument,
  csc::SignalID const & sigrefID,
  int inst,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double const & actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): Begin", instrument, sigrefID);
#endif

  if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->pmu()->setForceMode(sigrefID, mode);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): After set force mode", instrument, sigrefID);
#endif
  if (measFieldModified & MEAS_RANGE_BIT) {
    // set measure range
    if (measType == VI_MEASURE_V)
      instrument->pmu()->setVMeasRange(sigrefID, actualMeasRange);
    else
      instrument->pmu()->setIMeasRange(sigrefID, actualMeasRange);
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): After set limit", instrument, sigrefID);
#endif

  instrument->pmu()->setMultiple(sigrefID,
    ((measMode == VI_MEASURE_AVERAGE) ? measSamples : MIN_MEASURE_SAMPLES));

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): After set sample average count", instrument, sigrefID);
#endif

  MeasuredSamples & measuredSamples(measuredSampleMap[inst]);
  measuredSamples.clear();

  // If CPU trigger, we always need to trigger to generate measurement(s)
  unsigned int numOfCpuTrigs((measMode == VI_MEASURE_AVERAGE) ? MIN_MEASURE_SAMPLES : measSamples);
  for (int i = 0; i < numOfCpuTrigs; ++i) {
    instrument->pmu()->trigger(sigrefID);
    if (measMode == VI_MEASURE_SAMPLES) {
      double measuredValue;
      if (measType == VI_MEASURE_V)
        instrument->pmu()->getMeasValueV(sigrefID, measuredValue);
      else
        instrument->pmu()->getMeasValueI(sigrefID, measuredValue);
      measuredSamples.push_back(measuredValue);
    }
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "MWPPMU_PR_MEASURE_SETUP::setMeasure(): End", instrument, sigrefID);
#endif

}

void MWPPMU_PR_MEASURE_SETUP::updateCache(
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

void MWPPMU_PR_MEASURE_SETUP::updateCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double const & actualMeasRange,
  unsigned int measSamples,
  unsigned int measFieldModified)
{
  if (measFieldModified & MEAS_TYPE_BIT)
    PrMeasureType->SetCache(inst, measType);
  if (measFieldModified & MEAS_RANGE_BIT) {
    if (measType == VI_MEASURE_I)
      PrMeasureIRange->SetCache(inst, actualMeasRange);
    else
      PrMeasureVRange->SetCache(inst, actualMeasRange);
  }
  if (measFieldModified & MEAS_MODE_BIT)
    PrMeasureMode->SetCache(inst, measMode);
  if (measFieldModified & MEAS_SAMPLES_BIT)
    PrMeasureSamples->SetCache(inst, measSamples);
}

/*******************************************************
*****               Misc Section                    ****
*******************************************************/

void MWPPMU_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  double const timeout(PrTimeout->GetCache());

  Timer timer;
  timer.startTimer(); // reset to current time

  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      unsigned int samples(MIN_MEASURE_SAMPLES);
      VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        if (instrument != NULL)
            *valueItr = waitForMeasure(instrument, sigrefID, samples, timeout, timer);
      }
      //TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_WAIT), UTL_VOID)
    }
  }
}

bool MWPPMU_PR_WAIT::waitForMeasure(
  CSCMultiWaveType *instrument,
  csc::SignalID sigrefID,
  unsigned int samples,
  double const & timeout,
  Timer const & timer)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a waitForMeasure for an undefined instrument type" << std::endl;
      return false;
  }
  // timeout is in seconds but stepDelay is in micro seconds
  useconds_t stepDelay((useconds_t)(timeout * 1e6 / 100)); // divide timeout into small steps
  if (stepDelay < MIN_STEP_DELAY)
    stepDelay = MIN_STEP_DELAY;
  if (stepDelay > MAX_STEP_DELAY)
    stepDelay = MAX_STEP_DELAY;
  bool done(false);
  bool busyStatus(false);
  bool timeoutStatus(false);
  while (!done) {
      instrument->pmu()->isBusy(sigrefID, busyStatus);
    if (busyStatus) {
      double const elapsedTime(timer.elapseTime()); // returns (curTime - StartTimer time)
      // true if elapsed time is longer than timeout
      done = timeoutStatus = (elapsedTime > timeout);
      if (!done)
        usleep(MIN_STEP_DELAY);
    } else {
      csc::UINT32 measuredCount;
      instrument->pmu()->getMultiple(sigrefID, measuredCount);
      if (measuredCount >= samples) {
        //double const elapsedTime(timer.elapseTime());
        // true if elapsed time is longer than timeout
        //timeoutStatus = (elapsedTime > timeout);
        timeoutStatus = false;
        done = true;
      } else {
        if (!isSim()) {
          double const elapsedTime(timer.elapseTime());
          // true if elapsed time is longer than timeout
          done = timeoutStatus = (elapsedTime > timeout);
          if (!done) {
            if (measuredCount > 0)
              usleep(MIN_STEP_DELAY);
            else
              usleep(stepDelay);
          }
        } else {
          timeoutStatus = false;
          done = true;
        }
      }
    }
  }
  return timeoutStatus;
}

void MWPPMU_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*valueItr) = false;
}

void MWPPMU_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;
  utl_IPinMLIter pinItr;
  utl_IRWIntM1DIter alarmItr (st.Alarms, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*alarmItr) = VI_ALARM_NONE;
}

void MWPPMU_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter creditItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*creditItr) = DEFAULT_DUTY_CYCLE_CREDIT;
}

void MWPPMU_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
  CSCMultiWaveType *instrument(MWPPMU_DRIVER::GetInstrumentPtr());
  int val(value);
  utl_IPinMLIter pinItr;
  UTL_DMDSites sites(instrument);
  // get signal per pin
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      int inst = (*pinItr).GetInstance();
      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        if (instrument != NULL)
            setInit(instrument, sigrefID);

        // Config/Connect
        PrConnectPath->SetCache (inst, UTL::VI_DISCONNECTED);
        PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
        PrLsConnectMode->SetCache(inst, VI_MODE_LOCAL);
        PrSwitchMode->SetCache (inst, VI_SWITCH_HOT);

        // Clamp/Force
        PrVClampMin->SetCache (inst, DEFAULT_VCLAMP_NEG);
        PrVClampMax->SetCache (inst, DEFAULT_VCLAMP_POS);
        PrVForce->SetCache (inst, DEFAULT_VOLTAGE);
        PrVForceRange->SetCache (inst, DEFAULT_VRANGE);
        PrIForce->SetCache (inst, DEFAULT_CURRENT);
        PrIForceRange->SetCache (inst, DEFAULT_IRANGE);

        // Measure
        PrMeasureInvalid->SetCache(inst, DEFAULT_INVALID_MEASURE_VALUE);
        PrMeasureType->SetCache(inst, VI_MEASURE_I);
        PrMeasureIRange->SetCache(inst, DEFAULT_IRANGE);
        PrMeasureVRange->SetCache(inst, DEFAULT_VRANGE);
        PrMeasureMode->SetCache(inst, VI_MEASURE_AVERAGE);
        PrMeasureSamples->SetCache(inst, DEFAULT_MEASURE_SAMPLES);
        PrMeasureDelay->SetCache(inst, MEASURE_DELAY);
        PrMeasureFilterType->SetCache(inst, VI_FILTER_BYPASS);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_INITIALIZE), IntS(val))
    }
  }
}

void MWPPMU_PR_INITIALIZE::setInit(CSCMultiWaveType *instrument, csc::SignalID const & sigrefID)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setInit for an undefined instrument type" << std::endl;
      return;
  }
  // Config/Connect Section
  instrument->pmu()->turnOff(sigrefID);
  instrument->mux()->connect(sigrefID, CSC::DMD::PMU_PATH, CSC::DMD::MUX_DISCONNECT);

  // Clamp/Force/Measure Section
  instrument->pmu()->setForceMode(sigrefID, CSC::DMD::IFVM);
  instrument->pmu()->setVClampPositive(sigrefID, DEFAULT_VCLAMP_POS);
  instrument->pmu()->setVClampNegative(sigrefID, DEFAULT_VCLAMP_NEG);
  instrument->pmu()->setIForce(sigrefID, DEFAULT_CURRENT, DEFAULT_IRANGE);
  instrument->pmu()->setVMeasRange(sigrefID, DEFAULT_VRANGE);

  instrument->pmu()->setForceMode(sigrefID, CSC::DMD::VFIM);
  instrument->pmu()->setVForce(sigrefID, DEFAULT_VOLTAGE, DEFAULT_VRANGE);
  instrument->pmu()->setIMeasRange(sigrefID, DEFAULT_IRANGE);
  instrument->pmu()->setMultiple(sigrefID, DEFAULT_MEASURE_SAMPLES);
}

bool MWPPMU_PR_RAILSV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for MWPPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

bool MWPPMU_PR_RAILSV_SETUP::Validate(int hw_type, int pin_index, const UTL_GENERIC_STRUCT& value) const
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for MWPPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

void MWPPMU_PR_RAILSV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for MWPPMU.",
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return;
  }
}
