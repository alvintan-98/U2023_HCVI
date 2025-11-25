///////////////////////////////////////////////////////
// AWG physical driver for MULTIWAVE on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <mutex>
#include <set>
#include "UnisonDriver.h"
#include "DMD_Multiwave.h" // including UTLDMDHelpers.h
#include "awgmw.h"
#include "CSCMultiWaveType.h"
#include "system/include/API/CSCMultiWaveSin.h"
#include "CSCMultiWaveTypeClock.h"
#include "CSCMultiWaveTypeDDS.h"
#include "CSCMultiWaveTypeMemory.h"
#include "CSCMultiWaveTypeMux.h"
#include "DspWaveform.h"
#include "target_name.h"
#include "Profiler/Region_Timer.hxx"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SitelessHwResource.h"

//#define AWGMW_DEBUG
//#define SPR127439_FIXED
#ifdef SPR127439_FIXED
//#define USE_HF_RAMP_HACK
#endif
//#define ARBI_DEBUG
//#define BASELINE_DEBUG
//#define USE_SERIALIZER
//#define USE_SERIALIZER_RATE
//#define SER_PROMOTE

using namespace LTXC;

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DELAY_MANAGER *delayMgr = NULL;
  UTL_WAVEFORM_MANAGER *waveformMgr = NULL;
  UTL_RESOURCE_DSP_DESCRIPTOR *rsrc = NULL;

  char const TYPE_NAME[] = "MULTIWAVE";
  char const DRIVER_NAME[] = "awgmw";
  int const NUM_CHANNELS_PER_BOARD(4);
  int const NUM_RESOURCES_PER_CHANNEL(2);

  // properties
  // These are the properties to be used in the setup_structures.
  // If its a enumeration type then AddConstraint will be used instead of
  // getconstraints (UTL_PROPERTY_ENUM_MUX_PM1D).

  // If the property constraints are not a function of the setup (e.g. range)
  // the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in the property
  // description and the new type of GetConstraints method should be
  // implemented. In this scenario the base class Validate functions for
  // HW types and pins will pick up the constraints and don't need to be
  // implemented in this class.
  // UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints

  // Connect
  class AWGMW_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    AWGMW_PR_CONNECT_SETUP(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  typedef UTL_MW_PR_ENUM_MUX_PM1D<DSP_CONNECT_DZ_MODE> AWGMW_PR_CONNECT_DZ;
  typedef UTL_MW_PR_RESOLUTION AWGMW_PR_RESOLUTION;
  typedef UTL_MW_PR_FLOAT_MUX_PM1D AWGMW_PR_DUT_IMPEDANCE;

  UTL_MW_PR_CONNECT_STATE *PRconnectStateDut = 0;
  UTL_MW_PR_CONNECT_STATE *PRconnectStateLb = 0;
  UTL_MW_PR_CONNECT_MODE *PRconnectModeDut = 0;
  UTL_MW_PR_CONNECT_MODE *PRconnectModeLb = 0;
  AWGMW_PR_CONNECT_DZ *PRconnectDZ = 0;
  AWGMW_PR_RESOLUTION *PRresolution = 0;
  AWGMW_PR_DUT_IMPEDANCE *PRimpedance = 0;

  // Setting
  class AWGMW_PR_OFFSET_CMM : public UTL_MW_PR_FLOAT_PM1D_IF
  {
  public:
    AWGMW_PR_OFFSET_CMM(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, TFund min1, TFund max1, TFund min2, TFund max2, TFund init, unsigned muxMax, UTL_MW_PR_RESOLUTION *const PRresolution) :
      UTL_MW_PR_FLOAT_PM1D_IF(propertyId, usageFlags, maxResourcesPerBucket, min1, max1, min2, max2, init, muxMax, PRresolution)
    {}

    bool Validate(utl_IPinML const &pins, FloatM1D const &value) const;
    void Write(utl_IPinML const &pins, FloatM1D const &value);
  };
  typedef UTL_MW_PR_ENUM_MUX_PM1D<DSP_OFFSET_MODE> AWGMW_PR_OFFSET_MODE;
  AWGMW_PR_OFFSET_MODE *PRoffsetMode = 0;
  AWGMW_PR_OFFSET_CMM *PRoffsetCmm = 0;

  class AWGMW_PR_GAIN : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    AWGMW_PR_GAIN(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  UTL_MW_PR_FLOAT_MUX_PM1D *PRgainDigital = 0;

  // sample clock
  class AWGMW_PR_SAMPLE_CLOCK_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    AWGMW_PR_SAMPLE_CLOCK_SETUP(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  UTL_MW_PR_CLOCK_SOURCE *PRsampleClockSrc = 0;
  UTL_MW_PR_CLOCK_REF *PRsampleClockRef = 0;
  UTL_PROPERTY_FLOAT_MUX_PM1D *PRclockRefFreq = 0; // this is the sample clock reference frequency
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *PRdividerValue = 0;

  // Trigger
  class AWGMW_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    AWGMW_PR_TRIGGER_CONNECT(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  UTL_MW_PR_TRIGGER_STATE *PRtriggerStateStart = 0;
  UTL_MW_PR_TRIGGER_STATE *PRtriggerStateStep = 0;
  UTL_MW_PR_TRIGGER_EVENT *PRtriggerEventStart = 0;
  UTL_MW_PR_TRIGGER_EVENT *PRtriggerEventStep = 0;
  UTL_MW_PR_TRIGGER_SOURCE *PRtriggerSourceStart = 0;
  UTL_MW_PR_TRIGGER_SOURCE *PRtriggerSourceStep = 0;
  UTL_MW_PR_TRIGGER_SYNCREF *PRtriggerSyncRefStart = 0;
  UTL_MW_PR_TRIGGER_SYNCREF *PRtriggerSyncRefStep = 0;
  UTL_MW_PR_INT_MUX_PM1D *PRtriggerSyncLineStart = 0;
  UTL_MW_PR_INT_MUX_PM1D *PRtriggerSyncLineStep = 0;
  int const MW_SYNCLINE_INVALID = -1;
  int const MW_SYNCLINE_MIN = MW_SYNCLINE_INVALID;
  int const MW_SYNCLINE_MAX = 9;
  int const MW_SYNCLINE_DEF = MW_SYNCLINE_INVALID;

  // Miscellaneous
  class AWGMW_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    AWGMW_PR_INITIALIZE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {}

    void Write(utl_IPinML const &pins, int const &value);
  };

  class AWGMW_PR_CLEAR_INSTRUMENT_PTR: public UTL_PROPERTY_INT_PINML
  {
  public:
    AWGMW_PR_CLEAR_INSTRUMENT_PTR (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    void Write (const utl_IPinML& pins, const int& value)
    {
      AWGMW_DRIVER::ClearInstrumentPtr();
    }
  };


  UTL_MW_PR_TIMEOUT *PRtimeout = 0;
  double const MW_TIMEOUT_MIN = 0.0; // DMD cannot support 0 (INF), DMD auto set to 1ms
  double const MW_TIMEOUT_MAX = 120.0; // no max, comply with dighsb
  double const MW_TIMEOUT_DEF = 1.0; // default 1s in UTL


  class AWGMW_PR_OFFSET_DC : public UTL_MW_PR_FLOAT_PM1D_IF
  {
  public:
    AWGMW_PR_OFFSET_DC(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket, TFund min1, TFund max1, TFund min2, TFund max2, TFund init, unsigned muxMax, UTL_MW_PR_RESOLUTION *const PRresolution) :
      UTL_MW_PR_FLOAT_PM1D_IF(propertyId, usageFlags, maxResourcesPerBucket, min1, max1, min2, max2, init, muxMax, PRresolution)
    {}

    bool Validate(utl_IPinML const &pins, FloatM1D const &value) const;
    void Write(utl_IPinML const &pins, FloatM1D const &value) {
      Write(pins, value, true);
    }
    void Write(utl_IPinML const &pins, FloatM1D const &value, bool isForce0V);
    void force0VOnDac(utl_IPinML const &pins, DSPResolutionM1D const &resolutionM1D);
  };
  AWGMW_PR_OFFSET_DC *PRoffsetDc = 0;

  // Waveform
  class AWGMW_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    AWGMW_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
  };


  struct GainSetupInfo {
    CSC::DMD::CSCSignalPath path;
    double amplitude;
    bool isRamp;

    GainSetupInfo(CSC::DMD::CSCSignalPath p, double a, bool i) : path(p), amplitude(a), isRamp(i) {}
    GainSetupInfo(bool i) : isRamp(i) { path = CSC::DMD::LOW_FREQUENCY; amplitude = 0.0; }
    GainSetupInfo() { path = CSC::DMD::LOW_FREQUENCY; amplitude = 0.0; isRamp = true; }
  };
  // map< inst, DMD Waveform>
  typedef std::map<int, GainSetupInfo> PreparedGainSetupInfoMap;
  PreparedGainSetupInfoMap preparedGainSetupInfoMap;

  typedef std::set<int> InstanceSet;

  class LoadSetting {
    public:
    DSPResolutionM1D resolution;
    UnsignedM points;
    FloatM range;
    FloatM rangeData;
    UnsignedM loop;
    utl_IPinML pins;
    FloatM1D offsetDc;
    FloatM1D impedance;

    LoadSetting(DSPResolutionM1D const &resolution, UnsignedM const &points, FloatM const &range, FloatM const &rangeData, UnsignedM const &loop, FloatM1D const &impedance, utl_IPinML const &pins) : resolution(resolution), points(points), range(range), rangeData(rangeData), loop(loop), pins(pins), offsetDc(pins.GetNumPins(), 0.0), impedance(impedance) {}

    void addArbi(csc::SignalID sigrefID, InstanceSet const & instances, SITE site, CSCMultiWaveArbitraryWave *wave) {
#ifdef ARBI_DEBUG
      std::cout << "ARBI_DEBUG: addArbi  UTLSITE=" << site << ", sigrefID=0x" << std::hex << sigrefID << ", &arbi=0x" << wave << std::dec << " " << wave->getName() << std::endl;
#endif
      arbiWave.push_back(DmdArbi(sigrefID, instances, site, wave));
    }
    void applyArbi(StringS const &propName) {
      PRoffsetDc->Write(pins, offsetDc, false);

      CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
      for (ArbiWaveList::iterator atr(arbiWave.begin()), aEnd(arbiWave.end()); atr != aEnd; ++atr) {
        try {
          UTL_DMDSites *sites(0);
          bool isActiveSite(true);
          if (ACTIVE_SITES != atr->site) {
            sites = new UTL_DMDSites(); // store current active sites state
            if (!UTL_SiteInfo::ValidActiveSite(atr->site))
              isActiveSite = false;
            else
              sites->setSite(sites->getDMDSite(atr->site));
          }
          if (isActiveSite) {
            if (dmdInstrument)
              dmdInstrument->applyAwg(atr->sigrefID, atr->wave);

            GainSetupInfo const info(atr->wave->getPath(), atr->wave->getAmplitude(), false);
            for (InstanceSet::iterator itr(atr->instances.begin()), end(atr->instances.end()); itr != end; ++itr)
              preparedGainSetupInfoMap[*itr] = info;
          }
          if (ACTIVE_SITES != atr->site)
            delete sites; // restore original active sites state
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          "Property", propName,
          "Waveform Name", StringS(atr->wave->getName().c_str()),
          "Waveform Type", DSPWaveformTypeS(DSP_WAVEFORM_REAL))
      }
    }
    void clearArbi(StringS const &propName) {
      CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
      for (ArbiWaveList::iterator atr(arbiWave.begin()), aEnd(arbiWave.end()); atr != aEnd; ++atr) {
        try {
#ifdef ARBI_DEBUG
          std::cout << "ARBI_DEBUG: clearArbi  UTLSITE=" << atr->site << ", sigrefID=0x" << std::hex << atr->sigrefID << ", &arbi=0x" << atr->wave << std::dec << " " << atr->wave->getName() << std::endl;
#endif
          UTL_DMDSites *sites(0);
          bool isActiveSite(true);
          if (ACTIVE_SITES != atr->site) {
            sites = new UTL_DMDSites(); // store current active sites state
            if (!UTL_SiteInfo::ValidActiveSite(atr->site))
              isActiveSite = false;
            else
              sites->setSite(sites->getDMDSite(atr->site));
          }
          if (isActiveSite) {
            if (dmdInstrument)
              dmdInstrument->memory()->removeWaveform(atr->sigrefID, atr->wave);
            // do not delete atr->wave->getDspWaveform() or sigv, already deleted?
          }
          if (ACTIVE_SITES != atr->site)
            delete sites; // restore original active sites state
          delete atr->wave;
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          "Property", propName,
          "Waveform Name", StringS(atr->wave->getName().c_str()),
          "Waveform Type", DSPWaveformTypeS(DSP_WAVEFORM_REAL))
      }
      arbiWave.clear();
    }

  private:
    struct DmdArbi {
      csc::SignalID sigrefID;
      InstanceSet instances;
      SITE site;
      CSCMultiWaveArbitraryWave *wave;

      DmdArbi(csc::SignalID sigrefID, InstanceSet const & insts, SITE site, CSCMultiWaveArbitraryWave *wave) : sigrefID(sigrefID), instances(insts), site(site), wave(wave) {}
    };
    typedef std::list<DmdArbi> ArbiWaveList;
    ArbiWaveList arbiWave;
  };
  typedef std::map<string, LoadSetting *> LoadedWaveformMap;
  LoadedWaveformMap loadedWaveforms;

  class AWGMW_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    AWGMW_PR_WAVEFORM_LOAD(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);

  private:
    bool validatePoints(utl_IPinML const &pins, UTL_DSP_WAVEFORM const *const waveform, bool isArbi = false) const;

    void loadArbi(utl_IPinML const &pins, UTL_DSP_WAVEFORM const *const wave, FloatM1D const &dataM1D, bool isNormalized = false);
    void insertWaveform(UTL_DSP_WAVEFORM const *const wave, LoadSetting *const setting);
    bool isScalarPerSite(FloatM1D const &dataM1D) const;
    double UTL2DMDdata(FloatS1D const &dataS1D, DspWaveform &dspWave, double &offsetDc);
  };

  class AWGMW_PR_WAVEFORM_NAME : public UTL_PROPERTY_STRING_PM1D
  {
  public:
    AWGMW_PR_WAVEFORM_NAME(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int cacheSize) :
        UTL_PROPERTY_STRING_PM1D(propertyId, usageFlags, cacheSize, StringS("Default"))
    {}
  };

  AWGMW_PR_WAVEFORM_NAME* PRWaveformName;

  class AWGMW_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
  {
  public:
    AWGMW_PR_WAVEFORM(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT(propertyId, usageFlags)
    {}

    void Write(UTL_GENERIC_STRUCT const &value);
  };

  UTL_MW_PR_FLOAT_PM1D_IF *PRsampleRate = 0;
  UTL_MW_PR_FILTER_TYPE *PRfilterBandReject = 0;
  UTL_MW_PR_FILTER_TYPE *PRfilterType = 0;
  UTL_MW_PR_FLOAT_PM1D_IF *PRfilterFreq = 0;
  UTL_MW_PR_FLOAT_PM1D_IF *PRrange = 0;

  // These should be in $DMD, no idrivers
  double const MW_IMPEDANCE_AWG_HS = 50.0;
  double const MW_IMPEDANCE_MIN = 0.0;
  double const MW_IMPEDANCE_MAX = DBL_MAX;
  double const MW_IMPEDANCE_DEF = MW_IMPEDANCE_MAX;
  double const MW_SAMPLE_RATE_HR_MIN = 16e3;
  double const MW_SAMPLE_RATE_HR_MAX = 768e3;
  double const MW_SAMPLE_RATE_HS_MIN = 0.0;
  double const MW_SAMPLE_RATE_HS_MAX = 250e6;
  double const MW_SAMPLE_RATE_DEF = MW_SAMPLE_RATE_HS_MIN;
  double const MW_FILTER_HR_MIN = 0.0;
  double const MW_FILTER_HR_MAX = 110e3;
  double const MW_FILTER_HS_MIN = 0.0;
  double const MW_FILTER_HS_MAX = 50e6;
  double const MW_FILTER_DEF = DBL_MAX;
  double const MW_RANGE_HR_MIN = -10.0;
  double const MW_RANGE_HR_MAX = 10.0;
  double const MW_RANGE_HS_MIN = -3.3;
  double const MW_RANGE_HS_MAX = 3.3;
  double const MW_RANGE_DEF = MW_RANGE_HS_MAX;
  double const MW_OFFSET_HR_MIN = -10.0;
  double const MW_OFFSET_HR_MAX = 10.0;
  double const MW_OFFSET_HS_MIN = -3.4;
  double const MW_OFFSET_HS_MAX = 3.4;
  double const MW_OFFSET_DEF = 0.0;
  double const MW_GAIN_MIN = 0.0;
  double const MW_GAIN_MAX = 1.0;
  double const MW_GAIN_DEF = MW_GAIN_MAX;
  // delays: delays below WR duration (2us?) are not taken into account
  double const DELAY_REED_CLOSE = 300e-6;
  double const DELAY_REED_OPEN  =  50e-6;
  double const DELAY_PMOS_CLOSE = 500e-6;
  double const DELAY_PMOS_OPEN  = 200e-6;
  double const DELAY_DDS = 2.5e-6;
  double const DELAY_CLOCK = 300e-6;

  // Execution
  /**
   * AWGMW_PR_PREPARE
   * ATOMIC PROPERTY
   *
   * Prepares hardware by writing out values in a Waveform instance to the
   * underlying hardware. The following are written:
   *
   *   UTL_DSP_PR_POINTS
   *   UTL_DSP_PR_SAMPLE_RATE
   *   UTL_DSP_PR_BAND_REJECT_FILTER
   *   UTL_DSP_PR_FILTER
   *   UTL_DSP_PR_FILTER_FREQUENCY
   *   UTL_DSP_PR_RANGE
   *   UTL_DSP_PR_LOOP_COUNT
   *   UTL_DSP_PR_AMPLITUDE (SINE waveform only)
   *   UTL_DSP_PR_FREQUENCY (SINE waveform only)
   *   UTL_DSP_PR_PHASE (SINE waveform only)
   *   UTL_DSP_PR_DC_OFFSET (SINE waveform only)
   *   UTL_DSP_PR_START_LEVEL (RAMP and TRIANGLE waveforms only)
   *   UTL_DSP_PR_STOP_LEVEL (RAMP and TRIANGLE waveforms only)
   *   UTL_DSP_PR_STEPS (RAMP and TRIANGLE waveforms only)
   *
   * These values are subsequently read by the user issuing "Get" statements to
   * the generic driver.
   * Another important function of the Prepare handling is to define instrument
   * based waveforms that will be synchronized with the waveforms created in
   * the generic driver via the UTL_WAVEFORM_MANAGER class.
   * The physical driver here will need to iterate over the selected waveforms
   * and create instrument based waveforms in the DMD Multiwave legacy driver
   * for every named selected waveform.
   */
  Core::SitelessHwResource preparedResources;
  Core::SitelessHwResource startedResources;

  std::recursive_mutex &mtx()
  {
      static std::recursive_mutex *instance(new std::recursive_mutex);
      return *instance;
  }

  class AWGMW_PR_PREPARE: public UTL_PROPERTY_INT_PINML
  {
  public:
    AWGMW_PR_PREPARE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    bool Validate(utl_IPinML const &pins, int const &value) const;

    void Write(utl_IPinML const &pins, int const &value);

  private:
#ifdef USE_SERIALIZER
#if 0
    enum CRITERIA_ID_VAL_LOAD {
      CRITERIA_ID_VAL_LOAD_RESOLUTION,
      CRITERIA_ID_VAL_LOAD_IMPEDANCE,
    };
    UTL_SERIALIZE_CRITERIA criteriaValLoad;
    enum CRITERIA_ID_VAL_RANGE {
      CRITERIA_ID_VAL_RANGE_RESOLUTION,
      CRITERIA_ID_VAL_RANGE_RANGE,
      CRITERIA_ID_VAL_RANGE_IMPEDANCE,
      CRITERIA_ID_VAL_RANGE_CMM,
    };
    UTL_SERIALIZE_CRITERIA criteriaValRange;
#endif
#endif
#ifdef USE_SERIALIZER_RATE
    enum CRITERIA_ID_RATE {
      CRITERIA_ID_RATE_RESOLUTION,
      CRITERIA_ID_RATE_SAMPLE_CLOCK_REF,
      CRITERIA_ID_RATE_SAMPLE_RATE,
    };
    UTL_SERIALIZE_CRITERIA criteriaRate;
#endif
#ifdef USE_SERIALIZER
    enum CRITERIA_ID_FILTER {
      CRITERIA_ID_FILTER_RESOLUTION,
#ifdef SER_PROMOTE
      CRITERIA_ID_FILTER_TYPE,
#endif
      CRITERIA_ID_FILTER_FREQUENCY,
    };
    UTL_SERIALIZE_CRITERIA criteriaFilter;
    enum CRITERIA_ID_FILTER_BP {
      CRITERIA_ID_FILTER_BP_TYPE,
      CRITERIA_ID_FILTER_BP_FREQUENCY,
    };
    UTL_SERIALIZE_CRITERIA criteriaFilterBypass;
    enum CRITERIA_ID_RANGE {
      CRITERIA_ID_RANGE_RESOLUTION,
      CRITERIA_ID_RANGE_IMPEDANCE,
      CRITERIA_ID_RANGE_RANGE,
    };
    UTL_SERIALIZE_CRITERIA criteriaRange;
#endif
    double delay;

    void writeSampleRate(utl_IPinML const &pins, FloatM const &sampleRate);

    void writeFilter(utl_IPinML const &pins, DSPFilterTypeS const &type, FloatM const &freq);
    // convert Filter frequency from UTL to DMD HW value
    double convertFilter(bool isHR, double filter) const {
      return (isHR) ? ((filter <= 1.4e3) ? 1.4e3 : (filter <=   5e3) ?   5e3 :
                       (filter <=  10e3) ?  10e3 : (filter <=  25e3) ?  25e3 :
                       (filter <= 110e3) ? 110e3 : MW_FILTER_DEF) :
                      ((filter <= 1.2e6) ? 1.2e6 : (filter <=  12e6) ?  12e6 :
                       (filter <=  50e6) ?  50e6 : MW_FILTER_DEF);
    }
    // convert HS Filter frequency from UTL to DMD
    CSC::DMD::CSCFilterSelections convertFilterHs(double const &filter) const {
      return (filter <= 1.2e6) ? CSC::DMD::F_1P2_MHZ :
             (filter <=  12e6) ? CSC::DMD::F_12_MHZ :
             (filter <= MW_FILTER_HS_MAX) ? CSC::DMD::F_50_MHZ : CSC::DMD::BYPASS;
    }
    // convert HR Filter frequency from UTL to DMD
    CSC::DMD::CSCFilterSelections convertFilterHr(double const &filter) const {
      return (filter <= 1.4e3) ? CSC::DMD::F_1P4_KHZ :
             (filter <=   5e3) ? CSC::DMD::F_5_KHZ :
             (filter <=  10e3) ? CSC::DMD::F_10_KHZ :
             (filter <=  25e3) ? CSC::DMD::F_25_KHZ :
             (filter <= MW_FILTER_HR_MAX) ? CSC::DMD::F_110_KHZ : CSC::DMD::BYPASS;
    }

    void writeRange(utl_IPinML const &pins, FloatM const &rangeM);

    void applySine(utl_IPinML const &pins, UTL_DSP_SINE_WAVEFORM const *const wave);
    void applyTriangle(utl_IPinML const &pins, char const *const waveName, FloatM const &amplStartM, FloatM const &amplPeakM, UnsignedM const &pointsM, UnsignedM const &startOffsetM, UnsignedM const &loopM, bool isRamp = false);
  };

  class AWGMW_PR_START: public UTL_PROPERTY_INT_PINML
  {
  public:
    AWGMW_PR_START(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {}

    void Write(utl_IPinML const &pins, int const &value);
  };

  class AWGMW_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
      AWGMW_PR_STOP(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
	  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  // Class used to create the AWGMW GDT panels and enumerations.
  class AWGMW_GDT_Instrument: public DSP_GDT_Instrument
  {
  public:
    AWGMW_GDT_Instrument(int hw_type) : DSP_GDT_Instrument(hw_type) {}

    void InitializeSpecific();

  private:
    enum AWGMW_GDT_PANEL { AWGMW_GDT_PANEL_MAIN };
  };
}

int AWGMW_DRIVER::hwType = 0;
CSCInstrumentType *AWGMW_DRIVER::dmdInstrument = 0;

// AWGMW_DRIVER class
// driver name is the unique driver directory name
AWGMW_DRIVER::AWGMW_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType = RegisterHardwareType(UTL_DMD_HWTYPE_AWGMW);
}

void AWGMW_DRIVER::Initialize(UTL_DRIVER_MODE mode )
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("DMD") && testerType.compare("PHX")))
	  return; // no tester type found (when no user_config)

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    UTL_RESOURCE_BOARD_INFO	boardInfo;
    if (!testerType.compare("DMD")) { // DMD tester
      boardInfo.BoardName  = "DMD_MULTIWAVE";
      boardInfo.PartNumber = "671-7540";
    }
    else if (!testerType.compare("PHX")) { // PHX tester
      boardInfo.BoardName  = "PHX_MULTIWAVE";
      boardInfo.PartNumber = "982-7540";
    }

    // Register the resource descriptor:
    rsrc = new UTL_RESOURCE_AWGMW_DESCRIPTOR(UTL_DMD_HWTYPE_AWGMW, NUM_CHANNELS_PER_BOARD, NUM_RESOURCES_PER_CHANNEL, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin);
    rsrc->SetMaxSite(256);
    boardInfo.HardwareType = hwType;
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrc->AddHardwareType(hwType, boardInfo);

    std::vector< std::string > awgPrefixes;
    awgPrefixes.push_back( "AWG" );
    rsrc->SetPrefixes( awgPrefixes );

    std::vector< std::string > awgSuffixes;
    awgSuffixes.push_back( "P" );
    awgSuffixes.push_back( "N" );
    rsrc->SetSuffixes( awgSuffixes );

    RegisterResource(rsrc);
  }

  waveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_AWGMW);

  // Register properties here.
  // Connect
  // resolution must be preset/set prior to connect
  RegisterProperty(PRconnectModeDut = new UTL_MW_PR_CONNECT_MODE(UTL_DSP_PR_CONNECT_MODE_DUT, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_MODE_SE, 2, {DSP_MODE_SE, DSP_MODE_SE_REMOTE, DSP_MODE_DIFF, DSP_MODE_DIFF_REMOTE}));
  RegisterProperty(PRconnectModeLb = new UTL_MW_PR_CONNECT_MODE(UTL_DSP_PR_CONNECT_MODE_LOOPBACK, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_MODE_SE, 2, {DSP_MODE_SE, DSP_MODE_DIFF}));
  RegisterProperty(PRconnectStateDut = new UTL_MW_PR_CONNECT_STATE(UTL_DSP_PR_CONNECT_STATE_DUT, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, indexerDef, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(PRconnectStateLb = new UTL_MW_PR_CONNECT_STATE(UTL_DSP_PR_CONNECT_STATE_LOOPBACK, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, indexerDef, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(PRconnectDZ = new AWGMW_PR_CONNECT_DZ(UTL_DSP_PR_CONNECT_DZ, UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket, DSP_DZ_LOCAL, 2, {DSP_DZ_LOCAL, DSP_DZ_REMOTE}));
  RegisterProperty(PRresolution = new AWGMW_PR_RESOLUTION(UTL_DSP_PR_RESOLUTION, UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket, DSP_RESOLUTION_HS, 2, {DSP_RESOLUTION_HR, DSP_RESOLUTION_HS}));
  RegisterProperty(PRimpedance = new AWGMW_PR_DUT_IMPEDANCE(UTL_DSP_PR_DUT_IMPEDANCE, UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket, MW_IMPEDANCE_MIN, MW_IMPEDANCE_MAX, MW_IMPEDANCE_DEF, 2));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>(UTL_DSP_PR_CONFIGURATION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_CONFIG_DIRECT));
  RegisterProperty(new AWGMW_PR_CONNECT_SETUP(UTL_DSP_PR_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));

  // offset/gain
  // resolution must be preset/set prior to set offset mode/common mode
  RegisterProperty(PRoffsetMode = new AWGMW_PR_OFFSET_MODE(UTL_DSP_PR_OFFSET_MODE, UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket, DSP_OFFSET_GROUND, 2, {DSP_OFFSET_GROUND, DSP_OFFSET_DUT, DSP_OFFSET_DUT_REF, DSP_OFFSET_INTERNAL}));
  RegisterProperty(PRoffsetCmm = new AWGMW_PR_OFFSET_CMM(UTL_DSP_PR_OFFSET, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_OFFSET_HR_MIN, MW_OFFSET_HR_MAX, MW_OFFSET_HS_MIN, MW_OFFSET_HS_MAX, MW_OFFSET_DEF, 2, PRresolution));
  RegisterProperty(PRgainDigital = new UTL_MW_PR_FLOAT_MUX_PM1D(UTL_DSP_PR_DIGITAL_GAIN, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, MW_GAIN_MIN, MW_GAIN_MAX, MW_GAIN_DEF, 2));
  RegisterProperty(new AWGMW_PR_GAIN(UTL_DSP_PR_GAIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));

  // sample clock
  RegisterProperty(PRsampleClockSrc = new UTL_MW_PR_CLOCK_SOURCE(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_CLOCK_INTERNAL, indexerDef, {DSP_CLOCK_INTERNAL}));
  RegisterProperty(PRsampleClockRef = new UTL_MW_PR_CLOCK_REF(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_CLOCK_REF_AUTO, 2, {DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_DDS1, DSP_CLOCK_REF_DDS2}));
  //PRoutputClockFreq = new UTL_PROPERTY_FLOAT_MUX_PM1D(UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 0.0, 2);
  RegisterProperty(new AWGMW_PR_SAMPLE_CLOCK_SETUP(UTL_DSP_PR_SAMPLE_CLOCK, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(PRclockRefFreq = new UTL_PROPERTY_FLOAT_MUX_PM1D(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 0.0, 8));
  RegisterProperty(PRdividerValue = new UTL_PROPERTY_UNSIGNED_MUX_PM1D(UTL_DSP_PR_DIVIDER_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 1, 2));

  // Interpolation
  RegisterProperty(new UTL_PROPERTY_UNSIGNED_PM1D(UTL_DSP_PR_INTERPOLATION_RATIO, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, 1));
  RegisterProperty(new UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_INTERPOLATION_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, false));

  // No Conversion

  // Sampling
  RegisterProperty(new UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_LOW_SAMPLING_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, false));

  // Trigger
  RegisterProperty(PRtriggerStateStart = new UTL_MW_PR_TRIGGER_STATE(UTL_DSP_PR_TRIGGER_STATUS_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, CONNECT_OFF, 2));
  RegisterProperty(PRtriggerStateStep  = new UTL_MW_PR_TRIGGER_STATE(UTL_DSP_PR_TRIGGER_STATUS_STEP , static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, CONNECT_OFF, 2));
  RegisterProperty(PRtriggerEventStart = new UTL_MW_PR_TRIGGER_EVENT(UTL_DSP_PR_TRIGGER_EVENT_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_TRIGGER_HIGH, 2, {DSP_TRIGGER_HIGH, DSP_TRIGGER_LOW, DSP_TRIGGER_RISING, DSP_TRIGGER_FALLING, DSP_TRIGGER_ANY_EDGE}));
  RegisterProperty(PRtriggerEventStep  = new UTL_MW_PR_TRIGGER_EVENT(UTL_DSP_PR_TRIGGER_EVENT_STEP , UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_TRIGGER_ANY_EDGE, 2, {DSP_TRIGGER_RISING, DSP_TRIGGER_FALLING, DSP_TRIGGER_ANY_EDGE}));
  RegisterProperty(PRtriggerSourceStart = new UTL_MW_PR_TRIGGER_SOURCE(UTL_DSP_PR_TRIGGER_SOURCE_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, DSP_TRIGGER_INTERNAL, 2));
  RegisterProperty(PRtriggerSourceStep  = new UTL_MW_PR_TRIGGER_SOURCE(UTL_DSP_PR_TRIGGER_SOURCE_STEP , static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, DSP_TRIGGER_INTERNAL, 2));
  RegisterProperty(PRtriggerSyncRefStart = new UTL_MW_PR_TRIGGER_SYNCREF(UTL_DSP_PR_TRIGGER_SYNCREF_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 2));
  RegisterProperty(PRtriggerSyncRefStep  = new UTL_MW_PR_TRIGGER_SYNCREF(UTL_DSP_PR_TRIGGER_SYNCREF_STEP , static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 2));
  RegisterProperty(PRtriggerSyncLineStart = new UTL_MW_PR_INT_MUX_PM1D(UTL_DSP_PR_TRIGGER_SYNCLINE_START, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, MW_SYNCLINE_MIN, MW_SYNCLINE_MAX, MW_SYNCLINE_DEF, 2));
  RegisterProperty(PRtriggerSyncLineStep  = new UTL_MW_PR_INT_MUX_PM1D(UTL_DSP_PR_TRIGGER_SYNCLINE_STEP , UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, MW_SYNCLINE_MIN, MW_SYNCLINE_MAX, MW_SYNCLINE_DEF, 2));
  RegisterProperty(new AWGMW_PR_TRIGGER_CONNECT(UTL_DSP_PR_TRIGGER_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));

  // Miscellaneous
  RegisterProperty(new AWGMW_PR_INITIALIZE(UTL_DSP_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new AWGMW_PR_CLEAR_INSTRUMENT_PTR(UTL_DSP_PR_CLEAR_INSTRUMENT_PTR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(PRtimeout = new UTL_MW_PR_TIMEOUT(UTL_DSP_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, MW_TIMEOUT_MIN, MW_TIMEOUT_MAX, MW_TIMEOUT_DEF));
  RegisterProperty(PRoffsetDc = new AWGMW_PR_OFFSET_DC(UTL_DSP_PR_STATIC_DC, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_OFFSET_HR_MIN, MW_OFFSET_HR_MAX, MW_OFFSET_HS_MIN, MW_OFFSET_HS_MAX, MW_OFFSET_DEF, 2, PRresolution));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>(UTL_DSP_PR_FUNCTION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), 0, DSP_FUNCTION_AC, indexerDef, {DSP_FUNCTION_AC, DSP_FUNCTION_DC}));

  // Waveform
  RegisterProperty(PRsampleRate = new UTL_MW_PR_FLOAT_PM1D_IF(UTL_DSP_PR_SAMPLE_RATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_SAMPLE_RATE_HR_MIN, MW_SAMPLE_RATE_HR_MAX, MW_SAMPLE_RATE_HS_MIN, MW_SAMPLE_RATE_HS_MAX, MW_SAMPLE_RATE_DEF, 2, PRresolution));
  RegisterProperty(PRfilterBandReject = new UTL_MW_PR_FILTER_TYPE(UTL_DSP_PR_BAND_REJECT_FILTER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_FILTER_BYPASS, 2, {DSP_FILTER_BYPASS, DSP_FILTER_BAND_REJECT}));
  RegisterProperty(PRfilterType = new UTL_MW_PR_FILTER_TYPE(UTL_DSP_PR_FILTER, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_FILTER_BYPASS, 2, {DSP_FILTER_BYPASS, DSP_FILTER_LOW_PASS, /* follows noop types */DSP_FILTER_BANDPASS, DSP_FILTER_NOISE}));
  RegisterProperty(PRfilterFreq = new UTL_MW_PR_FLOAT_PM1D_IF(UTL_DSP_PR_FILTER_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_FILTER_HR_MIN, MW_FILTER_DEF, MW_FILTER_HS_MIN, MW_FILTER_DEF, MW_FILTER_DEF, 2, PRresolution));
  RegisterProperty(PRrange = new UTL_MW_PR_FLOAT_PM1D_IF(UTL_DSP_PR_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_RANGE_HR_MIN, MW_RANGE_HR_MAX, MW_RANGE_HS_MIN, MW_RANGE_HS_MAX, MW_RANGE_DEF, 2, PRresolution));
  RegisterProperty(new AWGMW_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR_WAVEFORM_SETUP_READ, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new AWGMW_PR_WAVEFORM_LOAD(UTL_DSP_PR_WAVEFORM_LOAD, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new AWGMW_PR_WAVEFORM(UTL_DSP_PR_WAVEFORM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(PRWaveformName = new AWGMW_PR_WAVEFORM_NAME(UTL_DSP_PR_WAVEFORM_NAME, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  // Execution
  RegisterProperty(new AWGMW_PR_PREPARE(UTL_DSP_PR_PREPARE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new AWGMW_PR_START(UTL_DSP_PR_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new AWGMW_PR_STOP(UTL_DSP_PR_STOP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));

  DMD_MWClock::instance()->setAwgProperties(hwType, PRresolution, PRsampleClockRef);

  // Register the GDT instrument for the hardware type
  RegisterGDTInstrument(new AWGMW_GDT_Instrument(hwType));
}

void AWGMW_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(Core::TesterBusIf().getSystemConfiguratorName());
  if (boardName.empty() || (boardName.compare("DMD") && boardName.compare("PHX")))
	  return; // no tester type found (when no user_config)

  boardName += '_';
  boardName += TYPE_NAME;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
}

CSCInstrumentType *AWGMW_DRIVER::GetInstrumentPtr()
{
  if (!dmdInstrument)
    dmdInstrument = UTL_DMDGetInstrumentType(DMD_TYPE);
  return dmdInstrument;
}

void AWGMW_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  // Get DMD MULTIWAVE Instrument for all pins (or pin independent)
  // force to get instrument type, because adapterboard may change.
  CSCInstrumentType *instrument = UTL_DMDGetInstrumentType(DMD_TYPE);
  if (!instrument)
    return; // resources not used (not created): nothing to do

  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    dmdInstrument = NULL;
	break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    // dmd loadInit() called in updateResource (between PRE_LOAD and POST_LOAD)
    // warning: whenever updateResource() is called, it must be followed by
    // PROGRAM_POST_LOAD event to resync cache.
    // dmd noop: no UTL cache to update
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    // dmd unload() called in dmd_system
    // dmd noop: no UTL cache to update
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    // dmd sot() called in dmd_system
    // dmd noop: no UTL cache to update
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT
    // dmd eot() called in dmd_system
    // PMU: turn off, close linkFS: handled in vi/awgmw_ppmu
    // DIG: handled in dsp/digmw
    // AWG: stop, HF & LF baseline offset = 0.0
    //      HF & LF clocks off
    // MUX: LF, HF, PMU and CALBUS paths disconnected, internal ground sense

    // initialize property cache to match the hardware
    // Connect
    GetProperty(UTL_DSP_PR_RESOLUTION)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_STATE_DUT)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_STATE_LOOPBACK)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_MODE_DUT)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_MODE_LOOPBACK)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_DZ)->InitializeCache();
    // offset
    GetProperty(UTL_DSP_PR_OFFSET)->InitializeCache();
    // Sample Clock
    GetProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY)->InitializeCache();
    GetProperty(UTL_DSP_PR_DIVIDER_VALUE)->InitializeCache();
    // Miscellaneous
    GetProperty(UTL_DSP_PR_STATIC_DC)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    // hardReset() is called
    // DMM: open DMM, cal res and cal sense
    // PMU: handled in vi/awgmw_ppmu
    //      VFIM Vforce 0V at 10V (or 15?V) range, multiple of 1 (sample count)
    //           Iforce 0A at 25mA range, Vclamps -5V and 15V
    //      turn off, close linkFS
    //      read cal from eeprom
    // DDS: reference clocks CLOCK_1 & CLOCK_2 powered up and enabled at 375MHz
    // CLK: enable clk = LF CLOCK_1 / 256, disable output clk
    //      enable clk = CLOCK_2 / 0xFF
    // DIG: handled in dsp/digmw
    // MUX: LF, HF, PMU and CALBUS paths disconnected, internal ground sense
    // AWG: stop, HF & LF baseline offset = 0.0, HF & LF bypass LPF
    //      HF & LF clocks off
    //      HF range = 0.5V, LF range = 1.25V
    //      force 0V on output of HF and LF DACs
    //      start input trig: Software, step trig: disabled, rampCtrl: Software
    //      read cal from eeprom

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_RESET_TEST: {
    std::unique_lock<std::recursive_mutex> lock(mtx());
    preparedResources.clear();
    startedResources.clear();
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_awgmw_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new AWGMW_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
    delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
  }
  return driverInstance;
}

template<>
void AWGMW_PR_CONNECT_DZ::Write(utl_IPinML const &pins, DSPConnectDZModeM1D const &value)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  if (value.GetDataConfig() == SV_SCALAR_S) {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    DSP_CONNECT_DZ_MODE mode(value.GetScalarValue());
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), mode);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      CSC::DMD::CSCMuxPath dmdMode((mode == DSP_DZ_REMOTE) ? CSC::DMD::MUX_EXTERN : CSC::DMD::MUX_INTERN);
      if (dmdInstrument != NULL)
          dmdInstrument->mux()->connect(sigrefID, CSC::DMD::GND_SENSE, dmdMode);

      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        SetCache((*pinItr).GetInstance(), mode);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_CONNECT_DZ), value)
  }
  else {
      Region_Timer rt ("AWGMW_PR_CONNECT_DZ::Write site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter modeItr(value, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        // detect is any value is modified for a site
        if (IsRedundant(inst, *modeItr))
          continue; // nothing has changed, nothing to do for this pin

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          CSC::DMD::CSCMuxPath dmdMode((*modeItr == DSP_DZ_REMOTE) ? CSC::DMD::MUX_EXTERN : CSC::DMD::MUX_INTERN);
          if (dmdInstrument != NULL)
              dmdInstrument->mux()->connect(sigrefID, CSC::DMD::GND_SENSE, dmdMode);

          // Need to update the cache AFTER a successful write to the hw
          SetCache(inst, *modeItr);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_CONNECT_DZ), DSPConnectDZModeS(*modeItr))
      }
  } // active sites restored in ~UTL_DMDSites
  // mux switch delay below WR delay
}

template<>
void AWGMW_PR_RESOLUTION::Write(utl_IPinML const &pins, DSPResolutionM1D const &value)
{
  // resolution must be set prior to call to:
  // - connect
  // - offset mode
  // As such, Write resolution will only cache the value.
  enum DspConnectPath { Disconnected, DspToDut, DspToLoopback };
  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter resItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst = (*pinItr).GetInstance();
    DSP_RESOLUTION resolution(static_cast<DSP_RESOLUTION>(*resItr));
    DspConnectPath path((CONNECT_ON == PRconnectStateDut->GetCache(inst)) ? DspToDut : (CONNECT_ON == PRconnectStateLb->GetCache(inst)) ? DspToLoopback : Disconnected);
    if (DSP_RESOLUTION_HS == resolution && DSP_RESOLUTION_HR == GetCache(inst) && path != Disconnected) {
      // there was a path connection in HR
      UTL_MW_PR_CONNECT_MODE *const PRconnectMode((path == DspToLoopback) ? PRconnectModeLb : PRconnectModeDut);
      DSP_CONNECT_MODE mode(PRconnectMode->GetCache(inst));
      if (mode == DSP_MODE_SE_REMOTE || mode == DSP_MODE_DIFF_REMOTE)
        // there was a path connection in HR with remote sense
        PRconnectMode->SetCache(inst, (mode == DSP_MODE_SE_REMOTE) ? DSP_MODE_SE : DSP_MODE_DIFF);
    }
    SetCache(inst, resolution);
  }
}

template<>
void AWGMW_PR_DUT_IMPEDANCE::Write(utl_IPinML const &pins, FloatM1D const &value)
{
  // warning: resolution is separate from UTL_DSP_OFFSET, thus assuming
  //          user has properly set resolution prior to set common mode offset.
  //          If resolution changes, set common mode offset must be called.
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  // setup offset if non nil
  DSPResolutionM1D resolutionM1D;
  FloatM1D offsetCmmM1D, offsetDcM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isOffsetCmmScalar(PRoffsetCmm->GetScalar(pins, offsetCmmM1D));
  bool isOffsetDcScalar(PRoffsetDc->GetScalar(pins, offsetDcM1D));
  if (isResScalar && isOffsetCmmScalar && isOffsetDcScalar &&
      value.GetDataConfig() == SV_SCALAR_S) {
    DSP_RESOLUTION resolution(resolutionM1D.GetScalarValue());
    bool isResolutionHS(DSP_RESOLUTION_HS == resolution);
    // applies to HS only, reset to default if HR
    double impedance((!isResolutionHS) ? MW_IMPEDANCE_MAX : value.GetScalarValue());
    if (impedance == MW_IMPEDANCE_MIN)
      impedance = MW_IMPEDANCE_MAX;
    double const offsetDc(offsetDcM1D.GetScalarValue());
    double const offsetCmm(offsetCmmM1D.GetScalarValue());
    if (!offsetCmm && !offsetDc) { // no need to adjust gain due to impedance
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        SetCache((*pinItr).GetInstance(), impedance); // no need to check redundancy
      return;
    }

    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), impedance);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    double offsetP(offsetCmm + offsetDc);
    double offsetN(offsetCmm - offsetDc);
    // perform Impedance correction
    if (isResolutionHS && impedance != MW_IMPEDANCE_MAX) {
      offsetP *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      offsetN *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
    }
#ifdef BASELINE_DEBUG
  std::cout << "AWGMW_PR_DUT_IMPEDANCE::Write"
            << "\n  res = " << resolution
            << "\n  cmm = " << offsetCmm
            << "\n   dc = " << offsetDc
            << "\n  imp = " << impedance
            << "\n   op = " << offsetP
            << "\n   on = " << offsetN << std::endl;
#endif

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // TODO need to support UTL_VOID?
        if (dmdInstrument != NULL) {
            if (isResolutionHS)
                dmdInstrument->setAwgHfBaseline(sigrefID, offsetP, offsetN);
            else
                dmdInstrument->setAwgLfBaseline(sigrefID, offsetP, offsetN);
        }
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        SetCache((*pinItr).GetInstance(), impedance);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), value,
      propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), offsetCmmM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_STATIC_DC), offsetDcM1D)
  }
  else {
      Region_Timer rt ("AWGMW_PR_DUT_IMPEDANCE::Write site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IRFloatM1DIter impItr(value, pinItr);
    utl_IRFloatM1DIter offsetCmmItr(offsetCmmM1D, pinItr);
    utl_IRFloatM1DIter offsetDcItr(offsetDcM1D, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
        // applies to HS only, reset to default if HR
        double impedance((!isResolutionHS) ? MW_IMPEDANCE_MAX : *impItr);
        if (impedance == MW_IMPEDANCE_MIN)
          impedance = MW_IMPEDANCE_MAX;
        double const offsetCmm(*offsetCmmItr);
        double const offsetDc(*offsetDcItr);
        // detect is any value is modified for a site
        if (!offsetCmm && !offsetDc)
          SetCache(inst, impedance); // no need to adjust gain due to impedance
        else if (IsRedundant(inst, impedance))
          ; // nothing has changed
        else {
          double offsetP(offsetCmm + offsetDc);
          double offsetN(offsetCmm - offsetDc);
          // perform Impedance correction
          if (isResolutionHS && impedance != MW_IMPEDANCE_MAX) {
            offsetP *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
            offsetN *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          }
#ifdef BASELINE_DEBUG
          std::cout << "AWGMW_PR_DUT_IMPEDANCE::Write Site=" << site << ", instance=" << inst
                    << "\n  res = " << (*resItr)
                    << "\n  cmm = " << offsetCmm
                    << "\n   dc = " << offsetDc
                    << "\n  imp = " << impedance
                    << "\n   op = " << offsetP
                    << "\n   on = " << offsetN << std::endl;
#endif

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
              if (dmdInstrument != NULL) {
                  if (isResolutionHS)
                      dmdInstrument->setAwgHfBaseline(sigrefID, offsetP, offsetN);
                  else
                      dmdInstrument->setAwgLfBaseline(sigrefID, offsetP, offsetN);
              }
            // Need to update the cache AFTER a successful write to the hw
            SetCache(inst, impedance);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
            propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), FloatS(impedance),
            propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), FloatS(offsetCmm),
            propMgr->GetPropertyName(UTL_DSP_PR_STATIC_DC), FloatS(offsetDc))
        }
      }
  } // active sites restored in ~UTL_DMDSites
}

bool AWGMW_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_CONNECT_STRUCT const &val = static_cast<UTL_DSP_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_DISCONNECT_TASK:
    // atomic validation
    if (val.Path != DSP_TO_DUT && val.Path != DSP_LOOPBACK) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Path", val.Path,
        __FILE__, __LINE__);
      return false;
    }
    break;

  case UTL_DSP_CONNECT_TASK: {
    // atomic validation
    if (val.Path != DSP_TO_DUT && val.Path != DSP_LOOPBACK) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Path", val.Path,
        __FILE__, __LINE__);
      return false;
    }
    if (val.Method != CONNECT_REPLACE) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Method", val.Method,
        __FILE__, __LINE__);
      return false;
    }

    // Note that this should be done through the property manager so that
    // it can save the values into the property cache in the event of
    // data entry when Write() will not be called.
    // Must validate with xxxM1D because path and mode are M1D properties
    {
      DSPConnectModeM1D mode(pins.GetNumPins(), DSPConnectModeM(val.Mode));
      if ((val.Path == DSP_TO_DUT   && !propMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_DUT, pins, mode)) ||
          (val.Path == DSP_LOOPBACK && !propMgr->ValidateProperty(UTL_DSP_PR_CONNECT_MODE_LOOPBACK, pins, mode)))
        return false;
    }

    // inter-dependent validation
    // resolution  path          mode  (supported in UTL)
    //   HR/HS     DISCONNECTED
    //   HR/HS     LOOPBACK      DIFF, SE
    //     HR      TO_DUT        DIFF, SE, DIFF_R, SE_R
    //     HS      TO_DUT        DIFF, SE
    // type  mode                      (supported in DMD)
    //   HR  DIFF, SEN, SEP, LBDIFF, LBN, LBP, KELVDIFF, KELVN, KELVP, VCMINT, VCMEXT
    //   HS  DIFF, SEN, SEP, LBDIFF, LBN, LBP,                         VCMINT, VCMEXT
    //  PMU        SEN, SEP,         LBN, LBP,           KELVN, KELVP
    //  CAL  DIFF, SEN, SEP
    //  GND  INTERN, EXTERN

    if (val.Path == DSP_TO_DUT) {
      // warning: resolution is separate from UTL_DSP_CONNECT_STRUCT, thus
      //          assuming user has properly set resolution prior to connect.
      // Mode are always scalar (xxxS type) and siteless.
      DSP_CONNECT_MODE mode = val.Mode.GetScalarValue();
      DSPResolutionM1D resolutionM1D;
      if (PRresolution->GetScalar(pins, resolutionM1D)) {
        DSP_RESOLUTION resolution = resolutionM1D.GetScalarValue();
        if (resolution == DSP_RESOLUTION_HS &&
            (mode == DSP_MODE_SE_REMOTE || mode == DSP_MODE_DIFF_REMOTE)) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
            "High Speed Remote Sense (Kelvin) mode not supported",
            *propMgr->GetCurrentPins(), NO_SITES,
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
            "Path", val.Path,
            propMgr->GetPropertyName(UTL_DSP_PR_CONNECT_MODE_DUT), val.Mode,
            __FILE__, __LINE__);
          return false;
        }
      }
      else {
        utl_IPinMLIter pinItr;
        utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
          if (*resItr == DSP_RESOLUTION_HS &&
              (mode == DSP_MODE_SE_REMOTE || mode == DSP_MODE_DIFF_REMOTE)) {
            UTL_ReportError(UTL_ERR_INVALID_SETUP,
              "High Speed Remote Sense (Kelvin) mode not supported",
              *pinItr,
              propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
              "Path", val.Path,
              propMgr->GetPropertyName(UTL_DSP_PR_CONNECT_MODE_DUT), val.Mode,
              __FILE__, __LINE__);
            return false;
          }
      }
    }
    break;
  }

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool AWGMW_PR_CONNECT_SETUP::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_CONNECT_STRUCT const &val = static_cast<UTL_DSP_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_DISCONNECT_TASK:
    // atomic validation
    if (val.Path != DSP_TO_DUT && val.Path != DSP_LOOPBACK) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        hwType,
        "Property", this->GetName(),
        "Path", val.Path,
        __FILE__, __LINE__);
      return false;
    }
    break;

  case UTL_DSP_CONNECT_TASK:
    // atomic validation
    if (val.Path != DSP_TO_DUT && val.Path != DSP_LOOPBACK) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        hwType,
        "Property", this->GetName(),
        "Path", val.Path,
        __FILE__, __LINE__);
      return false;
    }
    if (val.Method != CONNECT_REPLACE) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        hwType,
        "Property", this->GetName(),
        "Method", val.Method,
        __FILE__, __LINE__);
      return false;
    }

    if ((val.Path == DSP_TO_DUT   && !PRconnectModeDut->Validate(hwType, DSPConnectModeM(val.Mode))) ||
        (val.Path == DSP_LOOPBACK && !PRconnectModeLb->Validate(hwType, DSPConnectModeM(val.Mode))))
      return false;

    // inter-dependent validation
    // resolution  path          mode  (supported in UTL)
    //   HR/HS     DISCONNECTED
    //   HR/HS     LOOPBACK      DIFF
    // no validation since we cannot access to resolution cache
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void AWGMW_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  double delay(0.0);
  UTL_DSP_CONNECT_STRUCT const &val = static_cast<UTL_DSP_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_DISCONNECT_TASK: {
    // currently DMD Multiwave cannot disconnect according to a path.
    // All paths are disconnected for a pin. Thus no need to take path into account.
    // no scalar or redundancy check since parameter is not taken into account

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // do not spend time figure out resolution, open path of all resolutions
        if (dmdInstrument != NULL) {
            dmdInstrument->mux()->connect(sigrefID, CSC::DMD::SIGNAL_PATH_LF, CSC::DMD::MUX_DISCONNECT);
            dmdInstrument->mux()->connect(sigrefID, CSC::DMD::SIGNAL_PATH_HF, CSC::DMD::MUX_DISCONNECT);
        }
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PRconnectStateDut->SetCache(inst, PRconnectStateDut->GetInitValue());
        PRconnectStateLb->SetCache(inst, PRconnectStateLb->GetInitValue());
        // also reset all modes
        PRconnectModeDut->SetCache(inst, PRconnectModeDut->GetInitValue());
        PRconnectModeLb->SetCache(inst, PRconnectModeLb->GetInitValue());
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
    if (delay < DELAY_REED_OPEN)
      delay = DELAY_REED_OPEN;
    break;
  }

  case UTL_DSP_CONNECT_TASK: {
    // Path and Mode are always scalar (xxxS type) and siteless.
    DSP_CONNECT_PATH path = val.Path.GetScalarValue();
    CONNECT_STATE stateDut = (path == DSP_LOOPBACK) ? CONNECT_OFF : CONNECT_ON;
    CONNECT_STATE stateLb  = (path == DSP_LOOPBACK) ? CONNECT_ON  : CONNECT_OFF;
    DSP_CONNECT_MODE mode = val.Mode.GetScalarValue();
    UTL_MW_PR_CONNECT_MODE *const PRconnectMode((path == DSP_LOOPBACK) ? PRconnectModeLb : PRconnectModeDut);
    UTL_MW_PR_CONNECT_MODE *const PRconnectModeOther((path != DSP_LOOPBACK) ? PRconnectModeLb : PRconnectModeDut);
    // warning: resolution is separate from UTL_DSP_CONNECT, thus assuming
    //          user has properly set resolution prior to connect.
    //          If resolution changes, connect must be called.
    // Not possible to broadcast because have to iterate per pin to determine
    // whether pin resource is P or N side.
    // use SignalID per pin per site as we do not broadcast
    DSPResolutionM1D resolutionM1D(pins.GetNumPins());
    PRresolution->GetScalar(pins, resolutionM1D);
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        // detect is any value is modified for a site
        if (PRresolution->IsRedundant(inst, *resItr) &&
            PRconnectStateDut->IsRedundant(inst, stateDut) &&
            PRconnectStateLb->IsRedundant(inst, stateLb) &&
            PRconnectMode->IsRedundant(inst, mode))
          continue; // nothing has changed, nothing to do for this pin

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          // warning: resolution is separate from UTL_DSP_CONNECT_STRUCT, thus
          //          assuming user has properly set resolution prior to connect.
          // TODO need to support UTL_VOID?
          // pin resource side is N if (instance - offset) is even, otherwise P
          CSC::DMD::CSCLinkPath dmdPath((*resItr == DSP_RESOLUTION_HR) ? CSC::DMD::SIGNAL_PATH_LF : CSC::DMD::SIGNAL_PATH_HF);
          bool isNSide(rsrc->isSecondSide(inst));
          CSC::DMD::CSCMuxPath dmdMode(
            (path == DSP_LOOPBACK) ?
              ((mode == DSP_MODE_DIFF) ? CSC::DMD::MUX_LOOP_BACK :
                ((isNSide) ? CSC::DMD::MUX_LOOP_BACK_N : CSC::DMD::MUX_LOOP_BACK_P)) :
            (mode == DSP_MODE_DIFF_REMOTE) ? CSC::DMD::MUX_KELVIN_DIFF :
            (mode == DSP_MODE_DIFF)        ? CSC::DMD::MUX_DIFFERENTIAL :
            (mode == DSP_MODE_SE_REMOTE)   ?
              ((isNSide) ? CSC::DMD::MUX_KELVIN_N : CSC::DMD::MUX_KELVIN_P) :
            (isNSide) ? CSC::DMD::MUX_SINGLE_N : CSC::DMD::MUX_SINGLE_P);
          if (dmdInstrument != NULL)
              dmdInstrument->mux()->connect(sigrefID, dmdPath, dmdMode);

          // Need to update the cache AFTER a successful write to the hw
          PRconnectStateDut->SetCache(inst, stateDut);
          PRconnectStateLb->SetCache(inst, stateLb);
          PRconnectMode->SetCache(inst, mode);
          PRconnectModeOther->SetCache(inst, PRconnectModeOther->GetInitValue());
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPConnectPathS(*resItr),
          "Path", val.Path,
          propMgr->GetPropertyName((path == DSP_LOOPBACK) ? UTL_DSP_PR_CONNECT_MODE_LOOPBACK : UTL_DSP_PR_CONNECT_MODE_DUT), val.Mode);
        if (delay < DELAY_REED_CLOSE)
          delay = DELAY_REED_CLOSE;
      }
    break;
  } // active sites restored in ~UTL_DMDSites

  default:
    break; // should never reach here thanks to Validate
  }
  if (delay)
    delayMgr->QueueSystemDelay(delay);
}

template<>
void AWGMW_PR_OFFSET_MODE::Write(utl_IPinML const &pins, DSPOffsetModeM1D const &value)
{
  // warning: resolution is separate from UTL_DSP_OFFSET_MODE, thus assuming
  //          user has properly set resolution prior to set offset mode.
  //          If resolution changes, set offset mode must be called.
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  double delay(0.0);
  DSPResolutionM1D resolutionM1D;
  if (PRresolution->GetScalar(pins, resolutionM1D) &&
      value.GetDataConfig() == SV_SCALAR_S) {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    DSP_OFFSET_MODE mode(value.GetScalarValue());
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), mode);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    DSP_RESOLUTION resolution(resolutionM1D.GetScalarValue());
    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // TODO need to support UTL_VOID?
      CSC::DMD::CSCLinkPath dmdPath((resolution == DSP_RESOLUTION_HR) ? CSC::DMD::SIGNAL_PATH_LF : CSC::DMD::SIGNAL_PATH_HF);
      CSC::DMD::CSCMuxPath dmdMode((mode == DSP_OFFSET_DUT || mode == DSP_OFFSET_DUT_REF) ? CSC::DMD::MUX_VCM_SENSE_EXTERN : CSC::DMD::MUX_VCM_SENSE_INTERN);
      if (dmdInstrument != NULL)
          dmdInstrument->mux()->connect(sigrefID, dmdPath, dmdMode);

      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        SetCache(inst, mode);
        // resolution cached depending on state machine
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_OFFSET_MODE), value)
      double const offsetDelay((mode == DSP_OFFSET_DUT) ? DELAY_REED_CLOSE : DELAY_REED_OPEN);
      if (delay < offsetDelay)
        delay = offsetDelay;
  }
  else {
    Region_Timer rt ("AWGMW_PR_OFFSET_MODE::Write site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IREnumM1DIter modeItr(value, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        // detect is any value is modified for a site
        if (IsRedundant(inst, *modeItr))
          continue; // nothing has changed, nothing to do for this pin

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          CSC::DMD::CSCLinkPath dmdPath((*resItr == DSP_RESOLUTION_HR) ? CSC::DMD::SIGNAL_PATH_LF : CSC::DMD::SIGNAL_PATH_HF);
          CSC::DMD::CSCMuxPath dmdMode((*modeItr == DSP_OFFSET_DUT || *modeItr == DSP_OFFSET_DUT_REF) ? CSC::DMD::MUX_VCM_SENSE_EXTERN : CSC::DMD::MUX_VCM_SENSE_INTERN);
          if (dmdInstrument != NULL)
              dmdInstrument->mux()->connect(sigrefID, dmdPath, dmdMode);

          // Need to update the cache AFTER a successful write to the hw
          SetCache(inst, *modeItr);
          // resolution cached depending on state machine
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION),  DSPResolutionS(*resItr),
          propMgr->GetPropertyName(UTL_DSP_PR_OFFSET_MODE), DSPOffsetModeS(*modeItr))
        double const offsetDelay((*modeItr == DSP_OFFSET_DUT) ? DELAY_REED_CLOSE : DELAY_REED_OPEN);
        if (delay < offsetDelay)
          delay = offsetDelay;
      }
  } // active sites restored in ~UTL_DMDSites
  // mux switch delay below WR delay: only care about REED delays
  if (delay)
    delayMgr->QueueSystemDelay(delay);

  // update CMM offset (takes into account new offset mode)
  FloatM1D offsetCmmM1D;
  PRoffsetCmm->GetScalar(pins, offsetCmmM1D);
  PRoffsetCmm->Write(pins, offsetCmmM1D);
}

bool AWGMW_PR_OFFSET_CMM::Validate(utl_IPinML const &pins, FloatM1D const &value) const
{
  DSPOffsetModeM1D offsetModeM1D;
  bool isOffsetModeScalar(PRoffsetMode->GetScalar(pins, offsetModeM1D));
  if (isOffsetModeScalar && value.GetDataConfig() == SV_SCALAR_S) {
    DSP_OFFSET_MODE offsetMode(offsetModeM1D.GetScalarValue());
    if ((offsetMode == DSP_OFFSET_GROUND || offsetMode == DSP_OFFSET_DUT) &&
        value.GetScalarValue() != 0.0) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "Common Mode offset voltage level must be null if Offset Mode is 'DSP_OFFSET_GROUND' or 'DSP_OFFSET_DUT'",
        *propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(UTL_DSP_PR_OFFSET_MODE), offsetModeM1D,
        propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), value,
        __FILE__, __LINE__);
      return false;
    }
  }
  else {
    Region_Timer rt ("AWGMW_PR_OFFSET_CMM::Validate pin loop", __FILE__, __LINE__, 0);
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter offsetModeItr(offsetModeM1D, pinItr);
    utl_IRFloatM1DIter valueItr(value, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      if ((*offsetModeItr == DSP_OFFSET_GROUND || *offsetModeItr == DSP_OFFSET_DUT) &&
          *valueItr != 0.0) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
          "Common Mode offset voltage level must be null if Offset Mode is 'DSP_OFFSET_GROUND' or 'DSP_OFFSET_DUT'",
          *pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_OFFSET_MODE), DSPOffsetModeS(*offsetModeItr),
          propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), FloatS(*valueItr),
        __FILE__, __LINE__);
        return false;
      }
    }
  }

  FloatM1D offsetDcM1D;
  PRoffsetDc->GetScalar(pins, offsetDcM1D) ;
  FloatM1D offsetPM1D(value + offsetDcM1D);
  FloatM1D offsetNM1D(value - offsetDcM1D);

  // perform Impedance correction if HS
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  if (isResScalar && isImpScalar) {
    if (DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue()) {
      double const impedance(impedanceM1D.GetScalarValue());
      if (impedance != MW_IMPEDANCE_MAX) {
        offsetPM1D *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        offsetNM1D *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      }
    }
  }
  else {
    Region_Timer rt ("AWGMW_PR_OFFSET_CMM::Validate pin loop", __FILE__, __LINE__, 0);
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
    utl_IRWFloatM1DIter offsetPItr(offsetPM1D, pinItr);
    utl_IRWFloatM1DIter offsetNItr(offsetNM1D, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      if (DSP_RESOLUTION_HS == *resItr) {
        double const impedance(*impItr);
        if (impedance != MW_IMPEDANCE_MAX) {
          *offsetPItr *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          *offsetNItr *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        }
      }
    }
  }
#ifdef BASELINE_DEBUG
  std::cout << "AWGMW_PR_OFFSET_CMM::Validate"
            << "\n  res = " << resolutionM1D
            << "\n  cmm = " << value
            << "\n   dc = " << offsetDcM1D
            << "\n  imp = " << impedanceM1D
            << "\n   op = " << offsetPM1D
            << "\n   on = " << offsetNM1D << std::endl;
#endif
  return UTL_MW_PR_FLOAT_PM1D_IF::Validate(pins, offsetPM1D) &&
         UTL_MW_PR_FLOAT_PM1D_IF::Validate(pins, offsetNM1D);
}

void AWGMW_PR_OFFSET_CMM::Write(utl_IPinML const &pins, FloatM1D const &value)
{
  // warning: resolution is separate from UTL_DSP_OFFSET, thus assuming
  //          user has properly set resolution prior to set common mode offset.
  //          If resolution changes, set common mode offset must be called.
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  // setup offset
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D, offsetDcM1D;
  DSPOffsetModeM1D offsetModeM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  bool isOffsetDcScalar(PRoffsetDc->GetScalar(pins, offsetDcM1D));
  bool isOffsetModeScalar(PRoffsetMode->GetScalar(pins, offsetModeM1D));
  if (isResScalar && isImpScalar && isOffsetDcScalar && isOffsetModeScalar &&
      value.GetDataConfig() == SV_SCALAR_S) {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    DSP_OFFSET_MODE offsetMode(offsetModeM1D.GetScalarValue());
    double const offsetCmm((offsetMode == DSP_OFFSET_GROUND || offsetMode == DSP_OFFSET_DUT) ? 0.0 : value.GetScalarValue());
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), offsetCmm);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    DSP_RESOLUTION resolution(resolutionM1D.GetScalarValue());
    double const offsetDc(offsetDcM1D.GetScalarValue());
    double offsetP(offsetCmm + offsetDc);
    double offsetN(offsetCmm - offsetDc);
    bool isResolutionHS(DSP_RESOLUTION_HS == resolution);
    if (isResolutionHS) {
      // perform Impedance correction
      double const impedance(impedanceM1D.GetScalarValue());
      if (impedance != MW_IMPEDANCE_MAX) {
        offsetP *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        offsetN *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      }
    }
#ifdef BASELINE_DEBUG
  std::cout << "AWGMW_PR_OFFSET_CMM::Write"
            << "\n  res = " << resolutionM1D
            << "\n mode = " << offsetMode
            << "\n  cmm = " << offsetCmm
            << "\n   dc = " << offsetDc
            << "\n  imp = " << impedanceM1D.GetScalarValue()
            << "\n   op = " << offsetP
            << "\n   on = " << offsetN << std::endl;
#endif

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // TODO need to support UTL_VOID?
        if (dmdInstrument != NULL) {
            if (isResolutionHS)
                dmdInstrument->setAwgHfBaseline(sigrefID, offsetP, offsetN);
            else
                dmdInstrument->setAwgLfBaseline(sigrefID, offsetP, offsetN);
        }
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        SetCache((*pinItr).GetInstance(), offsetCmm);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), impedanceM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), value,
      propMgr->GetPropertyName(UTL_DSP_PR_STATIC_DC), offsetDcM1D)
  }
  else {
    Region_Timer rt (" AWGMW_PR_OFFSET_CMM::Write site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IREnumM1DIter offsetModeItr(offsetModeM1D, pinItr);
    utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
    utl_IRFloatM1DIter offsetCmmItr(value, pinItr);
    utl_IRFloatM1DIter offsetDcItr(offsetDcM1D, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        double const offsetCmm((*offsetModeItr == DSP_OFFSET_GROUND || *offsetModeItr == DSP_OFFSET_DUT) ? 0.0 : *offsetCmmItr);
        // detect is any value is modified for a site
        if (IsRedundant(inst, offsetCmm))
          continue; // nothing has changed, nothing to do for this pin

        double const offsetDc(*offsetDcItr);
        double offsetP(offsetCmm + offsetDc);
        double offsetN(offsetCmm - offsetDc);
        bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
        if (isResolutionHS) {
          // perform Impedance correction
          double const impedance(*impItr);
          if (impedance != MW_IMPEDANCE_MAX) {
            offsetP *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
            offsetN *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          }
        }
#ifdef BASELINE_DEBUG
        std::cout << "AWGMW_PR_OFFSET_CMM::Write Site=" << site << ", instance=" << inst
                  << "\n  res = " << (*resItr)
                  << "\n mode = " << (*offsetModeItr)
                  << "\n  cmm = " << offsetCmm
                  << "\n   dc = " << offsetDc
                  << "\n  imp = " << (*impItr)
                  << "\n   op = " << offsetP
                  << "\n   on = " << offsetN << std::endl;
#endif

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
            if (dmdInstrument != NULL) {
                if (isResolutionHS)
                    dmdInstrument->setAwgHfBaseline(sigrefID, offsetP, offsetN);
                else
                    dmdInstrument->setAwgLfBaseline(sigrefID, offsetP, offsetN);
            }
          // Need to update the cache AFTER a successful write to the hw
          SetCache(inst, offsetCmm);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
          propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), FloatS(*impItr),
          propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), FloatS(offsetCmm),
          propMgr->GetPropertyName(UTL_DSP_PR_STATIC_DC), FloatS(offsetDc))
      }
  } // active sites restored in ~UTL_DMDSites
}

bool AWGMW_PR_GAIN::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_GAIN_STRUCT const &val = static_cast<UTL_DSP_GAIN_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_GAIN_NO_TYPE_TASK: // if gain type is not specified, default to digital
  case UTL_DSP_GAIN_DIGITAL_TASK:
    // atomic validation
    // Note that this should be done through the property manager so that
    // it can save the values into the property cache in the event of
    // data entry when Write() will not be called.
    // Must validate with xxxM1D because path and mode are M1D properties
    if (!propMgr->ValidateProperty(UTL_DSP_PR_DIGITAL_GAIN, pins, val.Gain))
      return false;

    // no inter-dependent validation
    // TODO applies only to arbi and sine
    break;

  case UTL_DSP_GAIN_ANALOG_TASK:
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_GAIN)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool AWGMW_PR_GAIN::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_GAIN_STRUCT const &val = static_cast<UTL_DSP_GAIN_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_GAIN_NO_TYPE_TASK: // if gain type is not specified, default to digital
  case UTL_DSP_GAIN_DIGITAL_TASK:
    // atomic validation
    if (!PRgainDigital->Validate(hwType, FloatM(val.Gain[pinIdx])))
      return false;

    // no inter-dependent validation
    // TODO applies only to arbi and sine
    break;

  case UTL_DSP_GAIN_ANALOG_TASK:
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_GAIN)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void AWGMW_PR_GAIN::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_DSP_GAIN_STRUCT const &val = static_cast<UTL_DSP_GAIN_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_GAIN_NO_TYPE_TASK: // if gain type is not specified, default to digital
  case UTL_DSP_GAIN_DIGITAL_TASK: {
    utl_IPinMLIter pinItr;
    CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IRFloatM1DIter gainItr(val.Gain, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        // detect is any value is modified for a site
        if (PRgainDigital->IsRedundant(inst, *gainItr))
          continue; // nothing has changed, nothing to do for this pin

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          PreparedGainSetupInfoMap::iterator itr(preparedGainSetupInfoMap.find(inst));
          if (itr != preparedGainSetupInfoMap.end()) {
            GainSetupInfo const & info(itr->second);
            if (dmdInstrument != NULL) {
                if (info.isRamp)
                    dmdInstrument->setGain(sigrefID, *gainItr);
                else
                    dmdInstrument->setGain(sigrefID, info.path, info.amplitude, *gainItr);
            }
          }

          // Need to update the cache AFTER a successful write to the hw
          PRgainDigital->SetCache(inst, *gainItr);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_DIGITAL_GAIN), FloatS(*gainItr))
      }
    }
    break;
  }

  case UTL_DSP_GAIN_ANALOG_TASK: // noop
  default:
    break; // should never reach here thanks to Validate
  }
}

bool AWGMW_PR_SAMPLE_CLOCK_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_SAMPLE_CLOCK_STRUCT const &val = static_cast<UTL_DSP_SAMPLE_CLOCK_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK:
    // atomic validation
    // Note that this should be done through the property manager so that
    // it can save the values into the property cache in the event of
    // data entry when Write() will not be called.
    // Must validate with xxxM1D because path and mode are M1D properties
    if (!propMgr->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, pins, DSPClockSourceM1D(pins.GetNumPins(), DSPClockSourceM(val.Source))))
      return false;

    // no inter-dependent validation
    break;

  case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK:
    // atomic validation
    // Note that this should be done through the property manager so that
    // it can save the values into the property cache in the event of
    // data entry when Write() will not be called.
    // Must validate with xxxM1D because path and mode are M1D properties
    if (!propMgr->ValidateProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, pins, DSPClockRefM1D(pins.GetNumPins(), DSPClockRefM(val.Reference))))
      return false;

    // no inter-dependent validation
    break;

  case UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK:
  case UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK:
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_SAMPLE_CLOCK)",
      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool AWGMW_PR_SAMPLE_CLOCK_SETUP::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_SAMPLE_CLOCK_STRUCT const &val = static_cast<UTL_DSP_SAMPLE_CLOCK_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK:
    // atomic validation
    if (!PRsampleClockSrc->Validate(hwType, DSPClockSourceM(val.Source)))
      return false;

    // no inter-dependent validation
    break;

  case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK:
    // atomic validation
    if (!PRsampleClockRef->Validate(hwType, DSPClockRefM(val.Reference)))
      return false;

    // no inter-dependent validation
    break;

  case UTL_DSP_SAMPLE_CLOCK_SOURCE_SYNCREF_TASK:
  case UTL_DSP_SAMPLE_CLOCK_REFERENCE_SYNCREF_TASK:
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
                    "Unsupported API (AWGMW/DSP_SAMPLE_CLOCK)",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }
  return true;
}

void AWGMW_PR_SAMPLE_CLOCK_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_DSP_SAMPLE_CLOCK_STRUCT const &val = static_cast<UTL_DSP_SAMPLE_CLOCK_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_SAMPLE_CLOCK_REFERENCE_TASK: {
    // must be called prior to prepare
    utl_IPinMLIter pinItr;
    // Reference always is scalar (xxxS type) and siteless.
    DSP_CLOCK_REF reference = val.Reference.GetScalarValue();
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      PRsampleClockRef->SetCache((*pinItr).GetInstance(), reference);
    break;
  }

  case UTL_DSP_SAMPLE_CLOCK_SOURCE_TASK: // noop
  default:
    break; // should never reach here thanks to Validate
  }
}

// Trigger
bool AWGMW_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_TRIGGER_CONNECT_STRUCT const &val = static_cast<UTL_DSP_TRIGGER_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_TRIGGER_DISCONNECT_TASK:
    // atomic validation
    if (val.Type != DSP_TRIGGER_START/*SPR129165 && val.Type != DSP_TRIGGER_STEP*/) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Type", val.Type,
        __FILE__, __LINE__);
      return false;
    }
    break;

  case UTL_DSP_TRIGGER_CONNECT_DUT_TASK:
  case UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK:
    // atomic validation
    if (val.Type != DSP_TRIGGER_START/*SPR129165 && val.Type != DSP_TRIGGER_STEP*/) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Type", val.Type,
        __FILE__, __LINE__);
      return false;
    }

    // Note that this should be done through the property manager so that
    // it can save the values into the property cache in the event of
    // data entry when Write() will not be called.
    // Must validate with xxxM1D because path and mode are M1D properties
    {
      DSPTriggerEventM1D event(pins.GetNumPins(), DSPTriggerEventM(val.Event));
      if ((val.Type == DSP_TRIGGER_START && !propMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_EVENT_START, pins, event))/*SPR129165 ||
          (val.Type == DSP_TRIGGER_STEP  && !propMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_EVENT_STEP, pins, event))*/)
        return false;
    }
    if (val.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) {
      StringM1D syncRef(pins.GetNumPins(), StringM(val.SyncRef));
      if ((val.Type == DSP_TRIGGER_START && !propMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_SYNCREF_START,  pins, syncRef))      ||
          /*SPR129165(val.Type == DSP_TRIGGER_STEP  && !propMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_SYNCREF_STEP,   pins, syncRef))      ||*/
          (val.Type == DSP_TRIGGER_START && !propMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_START, pins, val.SyncLine))/*SPR129165 ||
          (val.Type == DSP_TRIGGER_STEP  && !propMgr->ValidateProperty(UTL_DSP_PR_TRIGGER_SYNCLINE_STEP,  pins, val.SyncLine))*/)
        return false;
    }

    // inter-dependent validation
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_TRIGGER_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool AWGMW_PR_TRIGGER_CONNECT::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_TRIGGER_CONNECT_STRUCT const &val = static_cast<UTL_DSP_TRIGGER_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_TRIGGER_DISCONNECT_TASK:
    // atomic validation
    if (val.Type != DSP_TRIGGER_START/*SPR129165 && val.Type != DSP_TRIGGER_STEP*/) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        hwType,
        "Property", this->GetName(),
        "Type", val.Type,
        __FILE__, __LINE__);
      return false;
    }
    break;

  case UTL_DSP_TRIGGER_CONNECT_DUT_TASK:
  case UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK:
    // atomic validation
    if (val.Type != DSP_TRIGGER_START/*SPR129165 && val.Type != DSP_TRIGGER_STEP*/) {
      UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
        "Out of Range",
        hwType,
        "Property", this->GetName(),
        "Type", val.Type,
        __FILE__, __LINE__);
      return false;
    }
    {
      DSPTriggerEventM eventM(val.Event);
      if ((val.Type == DSP_TRIGGER_START && !PRtriggerEventStart->Validate(hwType, eventM))/*SPR129165 ||
          (val.Type == DSP_TRIGGER_STEP  && !PRtriggerEventStep->Validate(hwType, eventM))*/)
        return false;
    }
    if (val.Task == UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK) {
      if ((val.Type == DSP_TRIGGER_START && !PRtriggerSyncRefStart->Validate( hwType, val.SyncRef))          ||
          /*SPR129165(val.Type == DSP_TRIGGER_STEP  && !PRtriggerSyncRefStep->Validate(  hwType, val.SyncRef))          ||*/
          (val.Type == DSP_TRIGGER_START && !PRtriggerSyncLineStart->Validate(hwType, val.SyncLine[pinIdx]))/*SPR129165 ||
          (val.Type == DSP_TRIGGER_STEP  && !PRtriggerSyncLineStep->Validate( hwType, val.SyncLine[pinIdx]))*/)
        return false;
    }

    // no inter-dependent validation
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_TRIGGER_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void AWGMW_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // At anytime for a multiwave pin/channel, there can only be one combination of trigger type, source and event.
  // Thus if a combination is chosen for one type, the other type(s) must be disconnected and their source and event cache are invalid.
  // rule: whenever one of the cache is changed, some other caches must be reinitialized.
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  UTL_DSP_TRIGGER_CONNECT_STRUCT const &val = static_cast<UTL_DSP_TRIGGER_CONNECT_STRUCT const &>(value);
  bool const isTypeStart(val.Type == DSP_TRIGGER_START);
  UTL_MW_PR_TRIGGER_STATE *PRtriggerState((isTypeStart) ? PRtriggerStateStart : PRtriggerStateStep);
  UTL_MW_PR_TRIGGER_STATE *PRtriggerStateOther((!isTypeStart) ? PRtriggerStateStart : PRtriggerStateStep);
  UTL_MW_PR_TRIGGER_EVENT *PRtriggerEvent((isTypeStart) ? PRtriggerEventStart : PRtriggerEventStep);
  UTL_MW_PR_TRIGGER_EVENT *PRtriggerEventOther((!isTypeStart) ? PRtriggerEventStart : PRtriggerEventStep);
  UTL_MW_PR_TRIGGER_SOURCE *PRtriggerSource((isTypeStart) ? PRtriggerSourceStart : PRtriggerSourceStep);
  UTL_MW_PR_TRIGGER_SOURCE *PRtriggerSourceOther((!isTypeStart) ? PRtriggerSourceStart : PRtriggerSourceStep);
  UTL_MW_PR_TRIGGER_SYNCREF *PRtriggerSyncRef((isTypeStart) ? PRtriggerSyncRefStart : PRtriggerSyncRefStep);
  UTL_MW_PR_TRIGGER_SYNCREF *PRtriggerSyncRefOther((!isTypeStart) ? PRtriggerSyncRefStart : PRtriggerSyncRefStep);
  UTL_MW_PR_INT_MUX_PM1D *PRtriggerSyncLine((isTypeStart) ? PRtriggerSyncLineStart : PRtriggerSyncLineStep);
  UTL_MW_PR_INT_MUX_PM1D *PRtriggerSyncLineOther((!isTypeStart) ? PRtriggerSyncLineStart : PRtriggerSyncLineStep);
  CONNECT_STATE const stateInit(PRtriggerState->GetInitValue());
  DSP_TRIGGER_EVENT const eventInit(PRtriggerEvent->GetInitValue());
  DSP_TRIGGER_EVENT const eventInitOther(PRtriggerEventOther->GetInitValue());
  DSP_TRIGGER_SOURCE const sourceInit(PRtriggerSource->GetInitValue());
  StringS const &syncRefInit(PRtriggerSyncRef->GetInitValue());
  int const syncLineInit(PRtriggerSyncLine->GetInitValue());
  CSC::DMD::CSCEventType const dmdEventType((isTypeStart) ? CSC::DMD::EVTTYPE_MW_AWG_START : CSC::DMD::EVTTYPE_MW_AWG_TRIG);

  switch (val.Task) {
  case UTL_DSP_TRIGGER_DISCONNECT_TASK: {
    // no scalar or redundancy check since parameter is not taken into account

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // set to default internal cpu software trigger
        if (dmdInstrument != NULL) {
            if (isTypeStart)
                dmdInstrument->selectStartInput(sigrefID, CSC::DMD::TQ_SOFTWARE);
            else // DSP_TRIGGER_STEP
                dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
        }
      // no broadcast for call to connectSyncEvent
      UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          int syncLine(PRtriggerSyncLine->GetCache(inst));
          if (syncLine != syncLineInit)  {// no need to check trig source since syncLine non nil only if syncref source
              if (dmdInstrument != NULL)
                  dmdInstrument->disconnectSyncEvent(sigrefID, dmdSite, dmdEventType, syncLine);
	  }

          // update state cache AFTER a successful write to the hw
          // reset all caches
          PRtriggerState->SetCache(inst, stateInit);
          PRtriggerEvent->SetCache(inst, eventInit);
          PRtriggerSource->SetCache(inst, sourceInit);
          PRtriggerSyncRef->SetCache(inst, syncRefInit);
          PRtriggerSyncLine->SetCache(inst, syncLineInit);
#ifdef AWGMW_DEBUG
          std::cout << "A: TRIGGER_DISCONNECT inst=" << inst
                    << ": all back to init value isTypeStart=" << isTypeStart;
          PRINT_CACHE_2(PRtriggerStateStart, inst, true);
          PRINT_CACHE_2(PRtriggerStateStep, inst, false);
          PRINT_CACHE_2(PRtriggerEventStart, inst, false);
          PRINT_CACHE_2(PRtriggerEventStep, inst, false);
          PRINT_CACHE_2(PRtriggerSourceStart, inst, false);
          PRINT_CACHE_2(PRtriggerSourceStep, inst, false);
          PRINT_CACHE_2(PRtriggerSyncRefStart, inst, false);
          PRINT_CACHE_2(PRtriggerSyncRefStep, inst, false);
          PRINT_CACHE_2(PRtriggerSyncLineStart, inst, false);
          PRINT_CACHE_2(PRtriggerSyncLineStep, inst, false);
          std::cout << std::endl;
#endif
        }
      }
    } // active sites restored in ~UTL_DMDSites
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
    break;
  }

  case UTL_DSP_TRIGGER_CONNECT_DUT_TASK: {
    // Type and Event are always scalar (xxxS type) and siteless.
    // SyncRef and SyncLine are not applicable for this task.
    // Count and Period are not applicable for Multiwave.
    // Thus no scalar check is necessary
    DSP_TRIGGER_EVENT event(val.Event.GetScalarValue());

    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
      int inst = (*pinItr).GetInstance();
      isAnyValueModified |= !PRtriggerState->IsRedundant(inst, CONNECT_ON);
      if (!isAnyValueModified) {
        isAnyValueModified |= !PRtriggerEvent->IsRedundant(inst, event);
        isAnyValueModified |= !PRtriggerSource->IsRedundant(inst, DSP_TRIGGER_DUT);
      }
    }
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      CSC::DMD::CSCTriggerQualification dmdEvent(
        (event == DSP_TRIGGER_HIGH)    ? CSC::DMD::TQ_GATE_LB :
        (event == DSP_TRIGGER_LOW)     ? CSC::DMD::TQ_GATE_INVERTED_LB :
        (event == DSP_TRIGGER_RISING)  ? CSC::DMD::TQ_RISING_EDGE_LB :
        (event == DSP_TRIGGER_FALLING) ? CSC::DMD::TQ_FALLING_EDGE_LB :
                /*DSP_TRIGGER_ANY_EDGE*/ CSC::DMD::TQ_ANY_EDGE_LB);
      if (dmdInstrument != NULL) {
          if (isTypeStart) {
              dmdInstrument->selectStartInput(sigrefID, dmdEvent);
              dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
          }
          else { // DSP_TRIGGER_STEP
              dmdInstrument->selectStepTrigger(sigrefID, dmdEvent);
              dmdInstrument->selectStartInput(sigrefID, CSC::DMD::TQ_SOFTWARE);
          }
      }
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PRtriggerState->SetCache(inst, CONNECT_ON);
        PRtriggerStateOther->SetCache(inst, stateInit);
        PRtriggerEvent->SetCache(inst, event);
        PRtriggerEventOther->SetCache(inst, eventInitOther);
        PRtriggerSource->SetCache(inst, DSP_TRIGGER_DUT);
        PRtriggerSourceOther->SetCache(inst, sourceInit);
        PRtriggerSyncRef->SetCache(inst, syncRefInit);
        PRtriggerSyncRefOther->SetCache(inst, syncRefInit);
        // TODO reset other syncLine?
#ifdef AWGMW_DEBUG
        std::cout << "A: TRIGGER_CONNECT_DUT inst=" << inst
                  << ": isTypeStart=" << isTypeStart;
        PRINT_CACHE_2(PRtriggerStateStart, inst, true);
        PRINT_CACHE_2(PRtriggerStateStep, inst, false);
        PRINT_CACHE_2(PRtriggerEventStart, inst, false);
        PRINT_CACHE_2(PRtriggerEventStep, inst, false);
        PRINT_CACHE_2(PRtriggerSourceStart, inst, false);
        PRINT_CACHE_2(PRtriggerSourceStep, inst, false);
        PRINT_CACHE_2(PRtriggerSyncRefStart, inst, false);
        PRINT_CACHE_2(PRtriggerSyncRefStep, inst, false);
        PRINT_CACHE_2(PRtriggerSyncLineStart, inst, false);
        PRINT_CACHE_2(PRtriggerSyncLineStep, inst, false);
        std::cout << std::endl;
#endif
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
    break;
  }

  case UTL_DSP_TRIGGER_CONNECT_SYNCBUS_TASK: {
    // Type, Event and SyncRef are always scalar (xxxS type) and siteless.
    // Count and Period are not applicable for Multiwave
    DSP_TRIGGER_EVENT event(val.Event.GetScalarValue());
    CSC::DMD::CSCTriggerQualification dmdEvent(
      (event == DSP_TRIGGER_HIGH)    ? CSC::DMD::TQ_GATE_BP :
      (event == DSP_TRIGGER_LOW)     ? CSC::DMD::TQ_GATE_INVERTED_BP :
      (event == DSP_TRIGGER_RISING)  ? CSC::DMD::TQ_RISING_EDGE_BP :
      (event == DSP_TRIGGER_FALLING) ? CSC::DMD::TQ_FALLING_EDGE_BP :
              /*DSP_TRIGGER_ANY_EDGE*/ CSC::DMD::TQ_ANY_EDGE_BP);

    if (val.SyncLine.GetDataConfig() == SV_SCALAR_S) {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      bool isAnyValueModified = false;
      int syncLine = val.SyncLine.GetScalarValue();
      for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        isAnyValueModified |= !PRtriggerState->IsRedundant(inst, CONNECT_ON);
        if (!isAnyValueModified) {
          isAnyValueModified |= !PRtriggerEvent->IsRedundant(inst, event);
          isAnyValueModified |= !PRtriggerSource->IsRedundant(inst, DSP_TRIGGER_SYNCBUS);
          isAnyValueModified |= !PRtriggerSyncRef->IsRedundant(inst, val.SyncRef);
          isAnyValueModified |= !PRtriggerSyncLine->IsRedundant(inst, syncLine);
        }
      }
      if (!isAnyValueModified)
        return; // nothing has changed, nothing to do

      // get signal per pingroup (for this instrument only) for broadcasting
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
      try {
          if (dmdInstrument != NULL) {
              if (isTypeStart) {
                  dmdInstrument->selectStartInput(sigrefID, dmdEvent);
                  dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
              }
              else { // DSP_TRIGGER_STEP
                  dmdInstrument->selectStepTrigger(sigrefID, dmdEvent);
                  dmdInstrument->selectStartInput(sigrefID, CSC::DMD::TQ_SOFTWARE);
              }
          }
        // no broadcast for call to connectSyncEvent
        UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          int const dmdSite = UTL_DMDSites::getDMDSite(site);
          // iterate pins for a site
          for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            if (dmdInstrument != NULL)
                dmdInstrument->connectSyncEvent(sigrefID, dmdSite, dmdEventType, syncLine);

            // Need to update the cache AFTER a successful write to the hw
            int inst = (*pinItr).GetInstance();
            PRtriggerState->SetCache(inst, CONNECT_ON);
            PRtriggerStateOther->SetCache(inst, stateInit);
            PRtriggerEvent->SetCache(inst, event);
            PRtriggerEventOther->SetCache(inst, eventInitOther);
            PRtriggerSource->SetCache(inst, DSP_TRIGGER_SYNCBUS);
            PRtriggerSourceOther->SetCache(inst, sourceInit);
            PRtriggerSyncRef->SetCache(inst, val.SyncRef);
            PRtriggerSyncRefOther->SetCache(inst, syncRefInit);
            PRtriggerSyncLine->SetCache(inst, syncLine);
            PRtriggerSyncLineOther->SetCache(inst, syncLineInit);
#ifdef AWGMW_DEBUG
            std::cout << "A: TRIGGER_CONNECT_SYNCBUS inst=" << inst
                      << ": isTypeStart=" << isTypeStart;
            PRINT_CACHE_2(PRtriggerStateStart, inst, true);
            PRINT_CACHE_2(PRtriggerStateStep, inst, false);
            PRINT_CACHE_2(PRtriggerEventStart, inst, false);
            PRINT_CACHE_2(PRtriggerEventStep, inst, false);
            PRINT_CACHE_2(PRtriggerSourceStart, inst, false);
            PRINT_CACHE_2(PRtriggerSourceStep, inst, false);
            PRINT_CACHE_2(PRtriggerSyncRefStart, inst, false);
            PRINT_CACHE_2(PRtriggerSyncRefStep, inst, false);
            PRINT_CACHE_2(PRtriggerSyncLineStart, inst, false);
            PRINT_CACHE_2(PRtriggerSyncLineStep, inst, false);
            std::cout << std::endl;
#endif
          }
        }
      } // active sites restored in ~UTL_DMDSites
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
    }
    else {
      Region_Timer rt ("AWGMW_PR_TRIGGER_CONNECT::Write site loop", __FILE__, __LINE__, 0);
      utl_IPinMLIter pinItr;
      utl_IRIntM1DIter syncLineItr(val.SyncLine, pinItr);
      UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          // detect is any value is modified for a site
          if (PRtriggerState->IsRedundant(inst, CONNECT_ON) &&
              PRtriggerEvent->IsRedundant(inst, event) &&
              PRtriggerSource->IsRedundant(inst, DSP_TRIGGER_SYNCBUS) &&
              PRtriggerSyncRef->IsRedundant(inst, val.SyncRef) &&
              PRtriggerSyncLine->IsRedundant(inst, *syncLineItr))
            continue; // nothing has changed, nothing to do for this pin

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
              if (dmdInstrument != NULL) {
                  if (isTypeStart) {
                      dmdInstrument->selectStartInput(sigrefID, dmdEvent);
                      dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
                  }
                  else { // DSP_TRIGGER_STEP
                      dmdInstrument->selectStepTrigger(sigrefID, dmdEvent);
                      dmdInstrument->selectStartInput(sigrefID, CSC::DMD::TQ_SOFTWARE);
                  }
                  dmdInstrument->connectSyncEvent(sigrefID, dmdSite, dmdEventType, *syncLineItr);
              }

            // Need to update the cache AFTER a successful write to the hw
            PRtriggerState->SetCache(inst, CONNECT_ON);
            PRtriggerStateOther->SetCache(inst, stateInit);
            PRtriggerEvent->SetCache(inst, event);
            PRtriggerEventOther->SetCache(inst, eventInitOther);
            PRtriggerSource->SetCache(inst, DSP_TRIGGER_SYNCBUS);
            PRtriggerSourceOther->SetCache(inst, sourceInit);
            PRtriggerSyncRef->SetCache(inst, val.SyncRef);
            PRtriggerSyncRefOther->SetCache(inst, syncRefInit);
            PRtriggerSyncLine->SetCache(inst, *syncLineItr);
            PRtriggerSyncLineOther->SetCache(inst, syncLineInit);
#ifdef AWGMW_DEBUG
            std::cout << "A: TRIGGER_CONNECT_SYNCBUS inst=" << inst
                      << ": isTypeStart=" << isTypeStart;
            PRINT_CACHE_2(PRtriggerStateStart, inst, true);
            PRINT_CACHE_2(PRtriggerStateStep, inst, false);
            PRINT_CACHE_2(PRtriggerEventStart, inst, false);
            PRINT_CACHE_2(PRtriggerEventStep, inst, false);
            PRINT_CACHE_2(PRtriggerSourceStart, inst, false);
            PRINT_CACHE_2(PRtriggerSourceStep, inst, false);
            PRINT_CACHE_2(PRtriggerSyncRefStart, inst, false);
            PRINT_CACHE_2(PRtriggerSyncRefStep, inst, false);
            PRINT_CACHE_2(PRtriggerSyncLineStart, inst, false);
            PRINT_CACHE_2(PRtriggerSyncLineStep, inst, false);
            std::cout << std::endl;
#endif
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            "Type", val.Type,
            propMgr->GetPropertyName((isTypeStart) ? UTL_DSP_PR_TRIGGER_EVENT_START : UTL_DSP_PR_TRIGGER_EVENT_STEP), val.Event,
            propMgr->GetPropertyName((isTypeStart) ? UTL_DSP_PR_TRIGGER_SYNCREF_START : UTL_DSP_PR_TRIGGER_SYNCREF_STEP), val.SyncRef,
            propMgr->GetPropertyName((isTypeStart) ? UTL_DSP_PR_TRIGGER_SYNCLINE_START : UTL_DSP_PR_TRIGGER_SYNCLINE_STEP), IntS(*syncLineItr));
        }
      }
    } // active sites restored in ~UTL_DMDSites
    break;
  }

  default:
    break; // should never reach here thanks to Validate
  }
}

// Miscellaneous
void AWGMW_PR_INITIALIZE::Write(utl_IPinML const &pins, int const &)
{
  preparedGainSetupInfoMap.clear();
  utl_IPinMLIter pinItr;
  // get signal per pingroup (for this instrument only) for broadcasting
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  double delay(0.0);

  // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
  bool isConnectModified = false;
  bool isConnectDZModified = false;
  bool isResolutionModified = false;
  bool isImpedanceModified = false;
  bool isOffsetModeModified = false;
  bool isOffsetCmmModified = false;
  bool isGainModified = false;
  bool isReferenceModified = false;
  bool isFilterTypeModified = false;
  bool isClockRefFreqModified = false;
  bool isDividerModified = false;
  bool isRangeModified = false;
  bool isTriggerModified = false;
  bool isOffsetDcModified = false;
  bool isAnyValueModified = false;
  CONNECT_STATE const connectState = CONNECT_OFF;
  DSP_CONNECT_MODE const connectMode = DSP_MODE_SE;
  // Why differantiate between TFund and TEnum in UTL_PROPERTY_PM1D?
  DSP_CONNECT_DZ_MODE const connectDZ = PRconnectDZ->GetInitValue();
  DSP_RESOLUTION const resolution = DSP_RESOLUTION_HS;
  double const impedance = PRimpedance->GetInitValue();
  DSP_OFFSET_MODE const offsetMode = PRoffsetMode->GetInitValue();
  double const offsetCmm = PRoffsetCmm->GetInitValue();
  double const gain = PRgainDigital->GetInitValue();
  DSP_CLOCK_REF const refSrc = PRsampleClockRef->GetInitValue();
  double const sampleRate = PRsampleRate->GetInitValue();
  DSP_FILTER_TYPE const filterType = PRfilterType->GetInitValue();
  double const filterFreq = PRfilterFreq->GetInitValue();
  double const clockRefFreq = PRclockRefFreq->GetInitValue();
  unsigned int const divider = PRdividerValue->GetInitValue();
  double const range = PRrange->GetInitValue();
  // no need to reinit loop count as it's not cached
  DSP_TRIGGER_EVENT const eventInitStart = PRtriggerEventStart->GetInitValue();
  DSP_TRIGGER_EVENT const eventInitStep = PRtriggerEventStep->GetInitValue();
  DSP_TRIGGER_SOURCE const sourceInit = PRtriggerSourceStart->GetInitValue();
  StringS const syncRefInit(PRtriggerSyncRefStart->GetInitValue());
  int const syncLineInit(PRtriggerSyncLineStart->GetInitValue());
  double const offsetDc = PRoffsetDc->GetInitValue();

  for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
    int inst = (*pinItr).GetInstance();
    {
      Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
      std::unique_lock<std::recursive_mutex> lock(mtx());
      preparedResources -= rsrcItem;
      startedResources -= rsrcItem;
    }
    isResolutionModified |= !PRresolution->IsRedundant(inst, resolution);
    isConnectModified    |= !PRconnectStateDut->IsRedundant(inst, connectState) ||
                            !PRconnectStateLb->IsRedundant(inst, connectState) ||
                            !PRconnectModeDut->IsRedundant(inst, connectMode) ||
                            !PRconnectModeLb->IsRedundant(inst, connectMode);
    isConnectDZModified  |= !PRconnectDZ->IsRedundant(inst, connectDZ);
    isImpedanceModified  |= !PRimpedance->IsRedundant(inst, impedance);
    isOffsetModeModified |= !PRoffsetMode->IsRedundant(inst, offsetMode);
    isOffsetCmmModified  |= !PRoffsetCmm->IsRedundant(inst, offsetCmm);
    isGainModified       |= !PRgainDigital->IsRedundant(inst, gain);
    isReferenceModified  |= !PRsampleClockRef->IsRedundant(inst, refSrc) ||
                            !PRsampleRate->IsRedundant(inst, sampleRate);
    isFilterTypeModified |= !PRfilterType->IsRedundant(inst, filterType);
    isClockRefFreqModified |= !PRclockRefFreq->IsRedundant(inst, clockRefFreq);
    isDividerModified    |= !PRdividerValue->IsRedundant(inst, divider);
    isRangeModified      |= !PRrange->IsRedundant(inst, range);
    isTriggerModified    |= !PRtriggerStateStart->IsRedundant(inst, connectState) ||
                            !PRtriggerStateStep->IsRedundant(inst, connectState);
    isOffsetDcModified   |= !PRoffsetDc->IsRedundant(inst, offsetDc);

    isAnyValueModified |=
      isConnectModified      ||
      isConnectDZModified    ||
      isImpedanceModified    ||
      isOffsetModeModified   ||
      isReferenceModified    ||
      isFilterTypeModified   ||
      isClockRefFreqModified ||
      isDividerModified      ||
      isRangeModified        ||
      isOffsetCmmModified    ||
      isGainModified         ||
      isTriggerModified      ||
      isOffsetDcModified;
  }

  if (!isAnyValueModified)
    return; // nothing has changed, nothing to do

  // resolve inter-dependency
  if (isResolutionModified)
    isConnectModified = isOffsetModeModified = isOffsetCmmModified = isFilterTypeModified = isRangeModified = isOffsetDcModified = true;
  if (isImpedanceModified || isOffsetCmmModified || isOffsetDcModified)
    isImpedanceModified = isOffsetCmmModified = isOffsetDcModified = true;

  // enforce AWG DACs forcing 0V
  PRoffsetDc->force0VOnDac(pins, UTL_VOID);

  try {
    // Connect
    if (isConnectModified) {
        if (dmdInstrument != NULL) {
            dmdInstrument->mux()->connect(sigrefID, CSC::DMD::SIGNAL_PATH_HF, CSC::DMD::MUX_DISCONNECT);
            dmdInstrument->mux()->connect(sigrefID, CSC::DMD::SIGNAL_PATH_LF, CSC::DMD::MUX_DISCONNECT);
        }
      if (delay < DELAY_REED_OPEN)
        delay = DELAY_REED_OPEN;
    }
    if (isConnectDZModified)
        if (dmdInstrument != NULL)
            dmdInstrument->mux()->connect(sigrefID, CSC::DMD::GND_SENSE, CSC::DMD::MUX_INTERN);

    // Offset and Gain
    if (isOffsetModeModified) {
        if (dmdInstrument != NULL)
            dmdInstrument->mux()->connect(sigrefID, CSC::DMD::SIGNAL_PATH_HF, CSC::DMD::MUX_VCM_SENSE_INTERN);
      if (delay < DELAY_REED_OPEN)
        delay = DELAY_REED_OPEN;
    }
    if (isOffsetCmmModified || isOffsetDcModified)
        if (dmdInstrument != NULL)
            dmdInstrument->setAwgHfBaseline(sigrefID, 0.0, -0.0);

    // Sampling
    if (isReferenceModified || isClockRefFreqModified) {
        if (dmdInstrument != NULL) {
            dmdInstrument->dds()->powerUpRefClock(sigrefID, CSC::DMD::CLOCK_1, false);
            dmdInstrument->dds()->powerUpRefClock(sigrefID, CSC::DMD::CLOCK_2, false);
            dmdInstrument->dds()->setRefFrequency(sigrefID, CSC::DMD::CLOCK_1, MW_DDS_DEF);
            dmdInstrument->dds()->setRefFrequency(sigrefID, CSC::DMD::CLOCK_2, MW_DDS_DEF);
        }
      if (delay < DELAY_DDS)
        delay = DELAY_DDS;
    }

    // Trigger
    if (isTriggerModified) {
        if (dmdInstrument != NULL) {
            dmdInstrument->selectStartInput(sigrefID, CSC::DMD::TQ_SOFTWARE);
            dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
        }
    }

    // Waveform
    if (isFilterTypeModified) {
        if (dmdInstrument != NULL) {
            dmdInstrument->setAwgHfFilter(sigrefID, CSC::DMD::BYPASS);
            dmdInstrument->setAwgLfFilter(sigrefID, CSC::DMD::BYPASS);
        }
      if (delay < DELAY_REED_CLOSE)
        delay = DELAY_REED_CLOSE;
    }
    if (isDividerModified) {
        if (dmdInstrument != NULL) {
            dmdInstrument->clock()->setClockDivider(sigrefID, CSC::DMD::CLOCK_1, divider);
            dmdInstrument->clock()->setClockDivider(sigrefID, CSC::DMD::CLOCK_2, divider);
            dmdInstrument->clock()->setClockEnable(sigrefID, false);
            dmdInstrument->setAwgLfClock(sigrefID, false);
            dmdInstrument->setAwgHfClock(sigrefID, false);
        }
    }
    if (isRangeModified) {
        if (dmdInstrument != NULL)
            dmdInstrument->setAwgHfRange(sigrefID, range);
      if (delay < DELAY_REED_CLOSE)
        delay = DELAY_REED_CLOSE;
    }
    if (delay)
      delayMgr->QueueSystemDelay(delay);

    // clear waveforms
    // do not need to clear waveform anymore due to the updated DSP syntax document
    //for (LoadedWaveformMap::iterator wtr(loadedWaveforms.begin()), wEnd(loadedWaveforms.end()); wtr != wEnd; ++wtr) {
    //  wtr->second->clearArbi(this->GetName());
    //  delete wtr->second;
    //}
    //loadedWaveforms.clear();

    // Need to update the cache AFTER a successful write to the hw
    // cannot use InitializeCache() because init per pin
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst = (*pinItr).GetInstance();
      // Connect
      if (isConnectModified) {
        PRconnectStateDut->SetCache(inst, connectState);
        PRconnectStateLb->SetCache(inst, connectState);
        PRconnectModeDut->SetCache(inst, connectMode);
        PRconnectModeLb->SetCache(inst, connectMode);
      }
      if (isConnectDZModified)
        PRconnectDZ->SetCache(inst, connectDZ);
      if (isResolutionModified)
        PRresolution->SetCache(inst, resolution);
      if (isImpedanceModified)
        PRimpedance->SetCache(inst, impedance);

      // Offset and Gain
      if (isOffsetModeModified)
        PRoffsetMode->SetCache(inst, offsetMode);
      if (isOffsetCmmModified)
        PRoffsetCmm->SetCache(inst, offsetCmm);
      if (isGainModified)
        PRgainDigital->SetCache(inst, gain);

      // Sampling
      if (isReferenceModified) {
        PRsampleClockRef->SetCache(inst, refSrc);
        PRsampleRate->SetCache(inst, sampleRate);
      }

      // Trigger
      if (isTriggerModified) {
        PRtriggerStateStart->SetCache(inst, connectState);
        PRtriggerStateStep->SetCache(inst, connectState);
        PRtriggerEventStart->SetCache(inst, eventInitStart);
        PRtriggerEventStep->SetCache(inst, eventInitStep);
        PRtriggerSourceStart->SetCache(inst, sourceInit);
        PRtriggerSourceStep->SetCache(inst, sourceInit);
        PRtriggerSyncRefStart->SetCache(inst, syncRefInit);
        PRtriggerSyncRefStep->SetCache(inst, syncRefInit);
        PRtriggerSyncLineStart->SetCache(inst, syncLineInit);
        PRtriggerSyncLineStep->SetCache(inst, syncLineInit);
      }
#ifdef AWGMW_DEBUG
      std::cout << "A: INITIALIZE inst=" << inst;
      PRINT_CACHE_2(PRtriggerStateStart, inst, true);
      PRINT_CACHE_2(PRtriggerStateStep, inst, false);
      PRINT_CACHE_2(PRtriggerEventStart, inst, false);
      PRINT_CACHE_2(PRtriggerEventStep, inst, false);
      PRINT_CACHE_2(PRtriggerSourceStart, inst, false);
      PRINT_CACHE_2(PRtriggerSourceStep, inst, false);
      PRINT_CACHE_2(PRtriggerSyncRefStart, inst, false);
      PRINT_CACHE_2(PRtriggerSyncRefStep, inst, false);
      PRINT_CACHE_2(PRtriggerSyncLineStart, inst, false);
      PRINT_CACHE_2(PRtriggerSyncLineStep, inst, false);
      std::cout << std::endl;
#endif

      // Miscellaneous
      if (isOffsetDcModified)
        PRoffsetDc->SetCache(inst, offsetDc);

      // Waveform
      if (isFilterTypeModified) {
        PRfilterType->SetCache(inst, filterType);
        PRfilterFreq->SetCache(inst, filterFreq);
      }
      if (isClockRefFreqModified)
        PRclockRefFreq->SetCache(inst, clockRefFreq);
      if (isDividerModified)
        PRdividerValue->SetCache(inst, divider);
      if (isRangeModified)
        PRrange->SetCache(inst, range);
    }
  }
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName())

  // Miscellaneous
  PRtimeout->InitializeCache();
}

bool AWGMW_PR_OFFSET_DC::Validate(utl_IPinML const &pins, FloatM1D const &value) const
{
  FloatM1D offsetCmmM1D;
  PRoffsetCmm->GetScalar(pins, offsetCmmM1D);
  FloatM1D offsetPM1D(offsetCmmM1D + value);
  FloatM1D offsetNM1D(offsetCmmM1D - value);

  // perform Impedance correction
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  if (isResScalar && isImpScalar) {
    if (DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue()) {
      double const impedance(impedanceM1D.GetScalarValue());
      if (impedance != MW_IMPEDANCE_MAX) {
        offsetPM1D *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        offsetNM1D *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      }
    }
  }
  else {
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
    utl_IRWFloatM1DIter offsetPItr(offsetPM1D, pinItr);
    utl_IRWFloatM1DIter offsetNItr(offsetNM1D, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      if (DSP_RESOLUTION_HS == *resItr) {
        double const impedance(*impItr);
        if (impedance != MW_IMPEDANCE_MAX) {
          *offsetPItr *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          *offsetNItr *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        }
      }
    }
  }
#ifdef BASELINE_DEBUG
  std::cout << "AWGMW_PR_OFFSET_DC::Validate"
            << "\n  res = " << resolutionM1D
            << "\n  cmm = " << offsetCmmM1D
            << "\n   dc = " << value
            << "\n  imp = " << impedanceM1D
            << "\n   op = " << offsetPM1D
            << "\n   on = " << offsetNM1D << std::endl;
#endif
  return UTL_MW_PR_FLOAT_PM1D_IF::Validate(pins, offsetPM1D) &&
         UTL_MW_PR_FLOAT_PM1D_IF::Validate(pins, offsetNM1D);
}

void AWGMW_PR_OFFSET_DC::Write(utl_IPinML const &pins, FloatM1D const &value, bool isForce0V)
{
  // warning: resolution is separate from UTL_DSP_OFFSET, thus assuming
  //          user has properly set resolution prior to set common mode offset.
  //          If resolution changes, set common mode offset must be called.
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  // setup offset
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D, offsetCmmM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  bool isOffsetCmmScalar(PRoffsetCmm->GetScalar(pins, offsetCmmM1D));

  // make sure nothing outputed from DAC
  if (isForce0V)
    force0VOnDac(pins, resolutionM1D);

  if (isResScalar && isImpScalar && isOffsetCmmScalar &&
      value.GetDataConfig() == SV_SCALAR_S) {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    double offsetDc(value.GetScalarValue());
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), offsetDc);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    DSP_RESOLUTION resolution(resolutionM1D.GetScalarValue());
    double const offsetCmm(offsetCmmM1D.GetScalarValue());
    double offsetP(offsetCmm + offsetDc);
    double offsetN(offsetCmm - offsetDc);
    bool isResolutionHS(DSP_RESOLUTION_HS == resolution);
    if (isResolutionHS) {
      // perform Impedance correction
      double const impedance(impedanceM1D.GetScalarValue());
      if (impedance != MW_IMPEDANCE_MAX) {
        offsetP *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        offsetN *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      }
    }
#ifdef BASELINE_DEBUG
  std::cout << "AWGMW_PR_OFFSET_DC::Write"
            << "\n  res = " << resolution
            << "\n  cmm = " << offsetCmm
            << "\n   dc = " << offsetDc
            << "\n  imp = " << impedanceM1D.GetScalarValue()
            << "\n   op = " << offsetP
            << "\n   on = " << offsetN << std::endl;
#endif

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // TODO need to support UTL_VOID?
        if (dmdInstrument != NULL) {
            if (isResolutionHS)
                dmdInstrument->setAwgHfBaseline(sigrefID, offsetP, offsetN);
            else
                dmdInstrument->setAwgLfBaseline(sigrefID, offsetP, offsetN);
        }
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        SetCache((*pinItr).GetInstance(), offsetDc);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), impedanceM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), offsetCmmM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_STATIC_DC), value)
  }
  else {
    Region_Timer rt ("AWGMW_PR_OFFSET_DC::Write site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
    utl_IRFloatM1DIter offsetCmmItr(offsetCmmM1D, pinItr);
    utl_IRFloatM1DIter offsetDcItr(value, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        double const offsetCmm(*offsetCmmItr);
        double const offsetDc(*offsetDcItr);
        // detect is any value is modified for a site
        if (IsRedundant(inst, *offsetDcItr))
          continue; // nothing has changed, nothing to do for this pin

        double offsetP(offsetCmm + offsetDc);
        double offsetN(offsetCmm - offsetDc);
        bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
        if (isResolutionHS) {
          // perform Impedance correction
          double const impedance(*impItr);
          if (impedance != MW_IMPEDANCE_MAX) {
            offsetP *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
            offsetN *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          }
        }
#ifdef BASELINE_DEBUG
        std::cout << "AWGMW_PR_OFFSET_DC::Write Site=" << site << ", instance=" << inst
                  << "\n  res = " << (*resItr)
                  << "\n  cmm = " << offsetCmm
                  << "\n   dc = " << offsetDc
                  << "\n  imp = " << (*impItr)
                  << "\n   op = " << offsetP
                  << "\n   on = " << offsetN << std::endl;
#endif

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
            if (dmdInstrument != NULL) {
                if (isResolutionHS)
                    dmdInstrument->setAwgHfBaseline(sigrefID, offsetP, offsetN);
                else
                    dmdInstrument->setAwgLfBaseline(sigrefID, offsetP, offsetN);
            }
          // Need to update the cache AFTER a successful write to the hw
          SetCache(inst, offsetDc);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
          propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), FloatS(*impItr),
          propMgr->GetPropertyName(UTL_DSP_PR_OFFSET), FloatS(offsetCmm),
          propMgr->GetPropertyName(UTL_DSP_PR_STATIC_DC), FloatS(offsetDc))
      }
  } // active sites restored in ~UTL_DMDSites
}

// Call to enforce 0V on HF/LF DAC, assuming clock was already setup
// Clock is always setup after PRE_LOAD and any waveform generation.
// Use another function to enforce 0V is during PRE_LOAD
void AWGMW_PR_OFFSET_DC::force0VOnDac(utl_IPinML const &pins, DSPResolutionM1D const &resolutionM1D)
{
  // TODO study best time performance between using 2? points arbi or 1024 points sine or 2? points ramp generators
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  if (!resolutionM1D.GetSize()) { // res is UTL_VOID: 0V on both HF and HR DACs
    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
        // assuming that AWG outputing wave already had DDS setup
        // true assumption because we get here only after PRE_LOAD which called hardReset()
        if (dmdInstrument != NULL) {
            dmdInstrument->setAwgLfClock(sigrefID, true);
            CSCMultiWaveSineWave dmdWave("ZeroDC");
            dmdWave.setAmplitude(0.0);
            dmdWave.setPath(CSC::DMD::LOW_FREQUENCY);
            dmdInstrument->armAwg(sigrefID, &dmdWave);
            dmdInstrument->stopAwg(sigrefID);
            dmdInstrument->setAwgLfClock(sigrefID, false);

            dmdInstrument->setAwgHfClock(sigrefID, true);
            dmdWave.setPath(CSC::DMD::HIGH_FREQUENCY);
            dmdInstrument->armAwg(sigrefID, &dmdWave);
            dmdInstrument->stopAwg(sigrefID);
            dmdInstrument->setAwgHfClock(sigrefID, false);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      "Property", this->GetName())
  }
  else if (resolutionM1D.GetDataConfig() == SV_SCALAR_S) {
    DSP_RESOLUTION const resolution(resolutionM1D.GetScalarValue());
    bool isResolutionHS(DSP_RESOLUTION_HS == resolution);
    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // assuming that AWG outputing wave already had DDS setup
      // true assumption because we get here only after PRE_LOAD which called hardReset()
        if (dmdInstrument != NULL) {
            if (isResolutionHS)
                dmdInstrument->setAwgHfClock(sigrefID, true);
            else
                dmdInstrument->setAwgLfClock(sigrefID, true);
            CSCMultiWaveSineWave dmdWave("ZeroDC");
            dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
            dmdWave.setAmplitude(0.0);
            dmdInstrument->armAwg(sigrefID, &dmdWave);
            dmdInstrument->stopAwg(sigrefID);
            if (isResolutionHS)
                dmdInstrument->setAwgHfClock(sigrefID, false);
            else
                dmdInstrument->setAwgLfClock(sigrefID, false);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      "Property", this->GetName(),
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(resolution))
  }
  else {
    Region_Timer rt ("AWGMW_PR_OFFSET_DC::force0VOnDac site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          // assuming that AWG outputing wave already had DDS setup
          // true assumption because we get here only after PRE_LOAD which called hardReset()
            if (dmdInstrument != NULL) {
                if (isResolutionHS)
                    dmdInstrument->setAwgHfClock(sigrefID, true);
                else
                    dmdInstrument->setAwgLfClock(sigrefID, true);
                CSCMultiWaveSineWave dmdWave("ZeroDC");
                dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
                dmdWave.setAmplitude(0.0);
                dmdInstrument->armAwg(sigrefID, &dmdWave);
                dmdInstrument->stopAwg(sigrefID);
                if (isResolutionHS)
                    dmdInstrument->setAwgHfClock(sigrefID, false);
                else
                    dmdInstrument->setAwgLfClock(sigrefID, false);
            }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          "Property", this->GetName(),
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr))
      }
  }
  // no need to update any cache
}

void AWGMW_PR_WAVEFORM_SETUP_READ::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
{
  utl_IPinMLIter pinItr;
  UTL_DSP_WAVEFORM_SETUP_READ_STRUCT &val = static_cast<UTL_DSP_WAVEFORM_SETUP_READ_STRUCT &>(value);
  switch (val.Task) {
  case UTL_DSP_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: {
    utl_IRWFloatM1DIter itr(val.SampleRate, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      *itr = PRsampleRate->GetCache((*pinItr).GetInstance());
    break;
  }

  case UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK:
    val.BandRejectFilter = PRfilterBandReject->GetInitValue();
    break;

  case UTL_DSP_WAVEFORM_SETUP_READ_FILTER_TASK: {
    utl_IRWEnumM1DIter itr(val.Filter, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      *itr = PRfilterType->GetCache((*pinItr).GetInstance());
    break;
  }

  case UTL_DSP_WAVEFORM_SETUP_READ_FILTER_FREQUENCY_TASK: {
    utl_IRWFloatM1DIter itr(val.FilterFrequency, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      *itr = PRfilterFreq->GetCache((*pinItr).GetInstance());
    break;
  }

  case UTL_DSP_WAVEFORM_SETUP_READ_RANGE_TASK: {
    utl_IRWFloatM1DIter itr(val.Range, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      *itr = PRrange->GetCache((*pinItr).GetInstance());
    break;
  }

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_SETUP_READ)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    break;
  }
}

bool AWGMW_PR_WAVEFORM_LOAD::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_WAVEFORM_LOAD_STRUCT const &val = static_cast<UTL_DSP_WAVEFORM_LOAD_STRUCT const &>(value);
  // API version with/without Data vs. waveform type already validated generic
  // but need to validate against arbi complex data and not supported nullsine
  // Generic dsp guarantees Waveform is never null
  // Because DMD waveform load requires many setting variables, each of the setting variable must be validated here.
  // They may or may not not be validated in Prepare.
  // Setting variables are:
  // Resolution, Points, Range, Loop
  // No need to validate Path as it was already done (only a cache)
  int numPins = pins.GetNumPins();
  bool isPass = true;
  switch (val.Task) {
  case UTL_DSP_WAVEFORM_LOAD_TASK:
    switch (val.Waveform->GetType()) {
    case UTL_WAVEFORM_TYPE_SINE: {
      UTL_DSP_SINE_WAVEFORM const *const waveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM *>(val.Waveform));
      if(waveform == NULL) {
          UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_WAVEFORM_LOAD::Validate(): waveform cast failed because of waveform type mismatch");
          return false;
      }

      // atomic validation
      // DMD Sine requires #points == 1024
      isPass &= validatePoints(pins, waveform, waveform->GetPoints() != 1024);

      // validate amplitude, dc offset
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetAmplitude()));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_STATIC_DC, pins, FloatM1D(numPins, waveform->GetOffset()));
      // validate range (set in generic dsp)
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetRange()));
      // validate frequency by validating Sample Rate (set in generic dsp)
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_SAMPLE_RATE, pins, FloatM1D(numPins, waveform->GetSampleRate()));
      // no validation for phase, loop
      // no inter-dependent validation
      // TODO check range vs offset & amplitude in case user overwrites range
      break;
    }
    case UTL_WAVEFORM_TYPE_RAMP: {
      UTL_DSP_RAMP_WAVEFORM const *const waveform(dynamic_cast<UTL_DSP_RAMP_WAVEFORM *>(val.Waveform));
      if(waveform == NULL) {
          UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_WAVEFORM_LOAD::Validate(): waveform cast failed because of waveform type mismatch");
          return false;
      }

      isPass &= validatePoints(pins, waveform);
      // validate start level, stop level
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetStartLevel()));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetStopLevel()));
      // validate range (set in generic dsp)
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetRange()));
      // no validation for loop, points
      // TODO check range vs start & stop in case user overwrites range
      break;
    }
    case UTL_WAVEFORM_TYPE_TRIANGLE: {
      UTL_DSP_TRIANGLE_WAVEFORM const *const waveform(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM *>(val.Waveform));
      if(waveform == NULL) {
          UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_WAVEFORM_LOAD::Validate(): waveform cast failed because of waveform type mismatch");
          return false;
      }

      isPass &= validatePoints(pins, waveform);
      // validate start level, peak level
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetStartLevel()));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetPeakLevel()));
      // validate range (set in generic dsp)
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetRange()));
      // no validation for loop, points
      // TODO check range vs start & peak in case user overwrites range
      break;
    }
    default:
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "API Version without Data parameter applies only to DSP_WAVEFORM_SINEWAVE, DSP_WAVEFORM_RAMP and DSP_WAVEFORM_TRIANGLE",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Waveform Name", StringS(val.Waveform->GetName()),
        "Waveform Type", UTL2DSPWaveformType(val.Waveform->GetType()),
        __FILE__, __LINE__);
      return false;
    }
    break;

  case UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK:
  case UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK: {
    UTL_DSP_ARBITRARY_WAVEFORM const *const waveform(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(val.Waveform));
    // atomic validation
    if (waveform == NULL || waveform->IsComplex()) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "API Version with Data parameter applies only to DSP_WAVEFORM_REAL",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Waveform Name", StringS(val.Waveform->GetName()),
        "Waveform Type", UTL2DSPWaveformType(val.Waveform->GetType()),
        __FILE__, __LINE__);
      return false;
    }
    // validate points
    isPass &= validatePoints(pins, waveform, true);
    // no validation for loop
    // inter-dependent validation
    // validate data within range
    // val.Data is a FloatM1D which applies to all pins (same 1D for all pins)
    // range constraints may be per site.
    // check min/max data vs. range.
    FloatM dataAmplitudeM(0.0);
    dataAmplitudeM.SetUnits(waveform->GetRange().GetUnits());
    DSPResolutionM1D resolutionM1D;
    bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
    BoolM isResHSM(false);
    for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
      SITE site(*sItr);
      const FloatS1D dataS1D(val.Data[site]);
      FloatSRef dataAmplitude(dataAmplitudeM[site]);
      for (RFloatS1DIter dItr = dataS1D.Begin(); !dItr.End(); ++dItr) {
        double data(*dItr);
        if (-data > dataAmplitude)
          dataAmplitude = -data;
        else if (data > dataAmplitude)
          dataAmplitude = data;
      }
      if (val.Task == UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK) {
        if (dataAmplitude > 1.0) {
          isPass = false;
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Normalized data value out of range",
            *propMgr->GetCurrentPins(), site,
            "Waveform Name", StringS(waveform->GetName()),
            "Data Amplitude", dataAmplitude,
            "Min", FloatS(-1.0),
            "Max", FloatS(1.0),
            __FILE__, __LINE__);
        }
        else
          dataAmplitude = waveform->GetRange()[site];
      }
      if (!isResScalar)
        isResHSM[site] = resolutionM1D[site].AnyEqual(DSP_RESOLUTION_HS);
    }

    if (waveform->GetRange().AnyEqual(0.0))
      // set range with data amplitude
      const_cast<UTL_DSP_ARBITRARY_WAVEFORM *const>(waveform)->SetRange(dataAmplitudeM);

    // validate range done only after correction (may not be set)
    isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, waveform->GetRange()));

    // wf loaded in write, so must validate dataAmplitudeM corrected with CMM and DUTImp
    FloatM1D offsetCmmM1D;
    bool isOffsetCmmScalar(PRoffsetCmm->GetScalar(pins, offsetCmmM1D));
    dataAmplitudeM += (PRoffsetCmm->GetScalar(pins, offsetCmmM1D)) ? FloatM(offsetCmmM1D.GetScalarValue()) : UTL_MATH::Max(offsetCmmM1D);

    FloatM1D impedanceM1D;
    bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
    if (isResScalar && isImpScalar) {
      if (DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue()) {
        double const impedance(impedanceM1D.GetScalarValue());
        if (impedance != MW_IMPEDANCE_MAX)
          dataAmplitudeM *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      }
    }
    else
      for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
        SITE site(*sItr);
        if (isResHSM[site]) {
          double const impedance(UTL_MATH::Min(impedanceM1D[site]));
          if (impedance != MW_IMPEDANCE_MAX)
            dataAmplitudeM[site] *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        }
      }

    isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, pins, FloatM1D(numPins, dataAmplitudeM));
    // Do not validate Range corrected with CMM and DUTImp since this correction should be transparent to the user. If necessary Range will be corrected in Write
    break;
  }

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_WAVEFORM_LOAD)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task),
      "Waveform Name", StringS(val.Waveform->GetName()),
      "Waveform Type", UTL2DSPWaveformType(val.Waveform->GetType()),
      __FILE__, __LINE__);
    return false;
  }
  if (!isPass)
    return false;
  return isPass;
}

bool AWGMW_PR_WAVEFORM_LOAD::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_WAVEFORM_LOAD_STRUCT const &val = static_cast<UTL_DSP_WAVEFORM_LOAD_STRUCT const &>(value);
  // cannot validate cache dependent values
  switch (val.Task) {
  case UTL_DSP_WAVEFORM_LOAD_TASK:
    switch (val.Waveform->GetType()) {
    case UTL_WAVEFORM_TYPE_SINE:
      // no atomic validation
      // no inter-dependent validation
      break;
    case UTL_WAVEFORM_TYPE_RAMP:
    case UTL_WAVEFORM_TYPE_TRIANGLE:
      break;
    default:
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "API Version without Data parameter applies only to DSP_WAVEFORM_SINEWAVE, DSP_WAVEFORM_RAMP and DSP_WAVEFORM_TRIANGLE",
        hwType,
        "Property", this->GetName(),
        "Waveform Name", StringS(val.Waveform->GetName()),
        "Waveform Type", UTL2DSPWaveformType(val.Waveform->GetType()),
        __FILE__, __LINE__);
      return false;
      break;
    }
    // no inter-dependent validation
    break;

  case UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK:
  case UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK: {
    // atomic validation
    if (UTL_WAVEFORM_TYPE_ARBITRARY != val.Waveform->GetType()) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "API Version with Data parameter applies only to DSP_WAVEFORM_REAL",
        hwType,
        "Property", this->GetName(),
        "Waveform Name", StringS(val.Waveform->GetName()),
        "Waveform Type", UTL2DSPWaveformType(val.Waveform->GetType()),
        __FILE__, __LINE__);
      return false;
    }
    // no inter-dependent validation

    // atomic validation of points
    // (do not take into account resolution which can be validated only in Prepare)
    unsigned const maxPoints(1 << 21);
    UnsignedM const &lengthM(val.Waveform->GetPoints());
    if (lengthM.GetDataConfig() == SV_SCALAR_S) {
      unsigned const length = lengthM.GetScalarValue();
      if (length >= maxPoints) {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(val.Waveform->GetName())));
        errors.push_back(UTL_ErrorValueInfo("Waveform Type", UTL2DSPWaveformType(val.Waveform->GetType())));
        errors.push_back(UTL_ErrorValueInfo("Points", UnsignedS(length)));
        errors.push_back(UTL_ErrorValueInfo("Min", UnsignedS(1)));
        errors.push_back(UTL_ErrorValueInfo("Max", UnsignedS(maxPoints)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Number of points out of range",
          hwType, errors, __FILE__, __LINE__);
        return false;
      }
    }
    else {
      for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr)
        if (lengthM[*sItr] >= maxPoints) {
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(val.Waveform->GetName())));
          errors.push_back(UTL_ErrorValueInfo("Waveform Type", UTL2DSPWaveformType(val.Waveform->GetType())));
          errors.push_back(UTL_ErrorValueInfo("Points", UnsignedS(lengthM[*sItr])));
          errors.push_back(UTL_ErrorValueInfo("Min", UnsignedS(1)));
          errors.push_back(UTL_ErrorValueInfo("Max", UnsignedS(maxPoints)));
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Number of points out of range",
            hwType, errors, __FILE__, __LINE__);
          return false;
        }
    }
    break;
  }

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_WAVEFORM_LOAD)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool AWGMW_PR_WAVEFORM_LOAD::validatePoints(utl_IPinML const &pins, UTL_DSP_WAVEFORM const *const waveform, bool isArbi) const
{
  // validate if #pts exceed hw capacity (hf: 2M, lf: 1M)
  utl_IPinMLIter pinItr;
  DSPResolutionM1D resM1D;
  UnsignedM const &lengthM(waveform->GetPoints());
  static UnsignedS const minLength(2);
  if (PRresolution->GetScalar(pins, resM1D) &&
      lengthM.GetDataConfig() == SV_SCALAR_S) {
    DSP_RESOLUTION res = resM1D.GetScalarValue();
    bool isResolutionHR(DSP_RESOLUTION_HR == res);
    unsigned long const length = lengthM.GetScalarValue();

    if (!isResolutionHR && (length % 2)) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "In HS resolution, Number of points must be even",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Waveform Name", StringS(waveform->GetName()),
        "Points", UnsignedS(length),
        propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(res),
        __FILE__, __LINE__);
      return false;
    }

    if (isArbi) {
      unsigned long const maxPoints((isResolutionHR) ? 1 << 20 : 1 << 21);
      if ((length >= maxPoints) || (length < minLength)) {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(waveform->GetName())));
        errors.push_back(UTL_ErrorValueInfo("Points", UnsignedS(length)));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(res)));
        errors.push_back(UTL_ErrorValueInfo("Min", minLength));
        errors.push_back(UTL_ErrorValueInfo("Max", UnsignedS(maxPoints)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Number of points out of range",
          *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
        return false;
      }
    }
  }
  else {
    utl_IREnumM1DIter resItr(resM1D, pinItr);
    utl_IRUnsignedMIter lenItr(lengthM, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      bool isResolutionHR(DSP_RESOLUTION_HR == *resItr);
      if (!isResolutionHR && (*lenItr % 2)) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
          "In HS resolution, Number of points must be even",
          *pinItr,
          "Waveform Name", StringS(waveform->GetName()),
          "Points", UnsignedS(*lenItr),
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
          __FILE__, __LINE__);
        return false;
      }

      if (isArbi) {
        unsigned long const maxPoints((isResolutionHR) ? 1 << 20 : 1 << 21);
        unsigned long const length(*lenItr);
        if ((length >= maxPoints) || (length < minLength)) {
          UTL_ErrorValueList errors;
          errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(waveform->GetName())));
          errors.push_back(UTL_ErrorValueInfo("Points", UnsignedS(*lenItr)));
          errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr)));
          errors.push_back(UTL_ErrorValueInfo("Min", minLength));
          errors.push_back(UTL_ErrorValueInfo("Max", UnsignedS(maxPoints)));
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Number of points out of range",
            *pinItr, errors, __FILE__, __LINE__);
          return false;
        }
      }
    }
  }
  return true;
}

// Store waveform data to be retrieved in prepare write to load to hw
void AWGMW_PR_WAVEFORM_LOAD::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  UTL_DSP_WAVEFORM_LOAD_STRUCT const &val = static_cast<UTL_DSP_WAVEFORM_LOAD_STRUCT const &>(value);
  // It's the same Waveform data for all the waveform pins, thus no need to iterate per pin
  // pins had been set to waveform pins in Generic driver
  switch (val.Task) {
  case UTL_DSP_WAVEFORM_LOAD_TASK:
    // no data: for ramp, triangle and sine
    switch (val.Waveform->GetType()) {
    case UTL_WAVEFORM_TYPE_SINE:
      if (val.Waveform->GetPoints() != 1024) // use arbi for #points != 1024
        loadArbi(pins, val.Waveform, val.Waveform->GenerateData());
      else {
        DSPResolutionM1D resolutionM1D;
        PRresolution->GetScalar(pins, resolutionM1D);
        FloatM1D impedanceM1D;
        PRimpedance->GetScalar(pins, impedanceM1D);
        FloatM rangeData;
        UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM *>(val.Waveform));
        if(sine == NULL) {
            UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_WAVEFORM_LOAD::Write(): waveform cast failed because of waveform type mismatch");
            return;
        }

        FloatM const &amplitudeM(sine->GetAmplitude());
        FloatM const &offsetDcM(sine->GetOffset());
        if (amplitudeM.GetDataConfig() == SV_SCALAR_S && offsetDcM.GetDataConfig() == SV_SCALAR_S) {
          double amplitude(amplitudeM.GetScalarValue());
          double offsetDc(offsetDcM.GetScalarValue());
          if (amplitude < 0.0)
            amplitude = -amplitude;
          if (offsetDc < 0.0)
            offsetDc = -offsetDc;
          rangeData = amplitude + offsetDc;
        }
        else
          rangeData = UTL_MATH::Max(UTL_MATH::Abs(amplitudeM + offsetDcM), UTL_MATH::Abs(amplitudeM - offsetDcM));
        insertWaveform(val.Waveform, new LoadSetting(resolutionM1D, val.Waveform->GetPoints(), val.Waveform->GetRange(), rangeData, val.Waveform->GetLoopCount(), impedanceM1D, pins));
      }
      break;
    case UTL_WAVEFORM_TYPE_RAMP: {
#ifndef SPR127439_FIXED
      loadArbi(pins, val.Waveform, val.Waveform->GenerateData());
#else
      DSPResolutionM1D resolutionM1D;
      PRresolution->GetScalar(pins, resolutionM1D);
      FloatM1D impedanceM1D;
      PRimpedance->GetScalar(pins, impedanceM1D);
      UTL_DSP_RAMP_WAVEFORM *ramp(dynamic_cast<UTL_DSP_RAMP_WAVEFORM *>(val.Waveform));
      if(ramp == NULL) {
          UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_WAVEFORM_LOAD::Write::Write(): waveform cast failed because of waveform type mismatch");
          return;
      }

      FloatM rangeData;
      FloatM const &levelStartM(ramp->GetStartLevel());
      FloatM const &levelStopM(ramp->GetStopLevel());
      if (levelStartM.GetDataConfig() == SV_SCALAR_S && levelStopM.GetDataConfig() == SV_SCALAR_S) {
        double levelStart(levelStartM.GetScalarValue());
        double levelStop(levelStopM.GetScalarValue());
        if (levelStart < 0.0)
          levelStart = -levelStart;
        if (levelStop < 0.0)
          levelStop = -levelStop;
        rangeData = (levelStart > levelStop) ? levelStart : levelStop;
      }
      else
        rangeData = UTL_MATH::Max(UTL_MATH::Abs(levelStartM), UTL_MATH::Abs(levelStopM));
      insertWaveform(val.Waveform, new LoadSetting(resolutionM1D, val.Waveform->GetPoints(), val.Waveform->GetRange(), rangeData, val.Waveform->GetLoopCount(), impedanceM1D, pins));
#endif
      break;
    }
    case UTL_WAVEFORM_TYPE_TRIANGLE: {
      DSPResolutionM1D resolutionM1D;
      bool isScalar(PRresolution->GetScalar(pins, resolutionM1D));
      FloatM1D impedanceM1D;
      PRimpedance->GetScalar(pins, impedanceM1D);
#ifndef SPR127439_FIXED
      if (isScalar && DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue()) {
#endif
      UTL_DSP_TRIANGLE_WAVEFORM *triangle(dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM *>(val.Waveform));
      if(triangle == NULL) {
          UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_WAVEFORM_LOAD::Write(): waveform cast failed because of waveform type mismatch");
          return;
      }

      FloatM rangeData;
      FloatM const &levelStartM(triangle->GetStartLevel());
      FloatM const &levelPeakM(triangle->GetPeakLevel());
      if (levelStartM.GetDataConfig() == SV_SCALAR_S && levelPeakM.GetDataConfig() == SV_SCALAR_S) {
        double levelStart(levelStartM.GetScalarValue());
        double levelPeak(levelPeakM.GetScalarValue());
        if (levelStart < 0.0)
          levelStart = -levelStart;
        if (levelPeak < 0.0)
          levelPeak = -levelPeak;
        rangeData = (levelStart > levelPeak) ? levelStart : levelPeak;
      }
      else
        rangeData = UTL_MATH::Max(UTL_MATH::Abs(levelStartM), UTL_MATH::Abs(levelPeakM));
      insertWaveform(val.Waveform, new LoadSetting(resolutionM1D, val.Waveform->GetPoints(), val.Waveform->GetRange(), rangeData, val.Waveform->GetLoopCount(), impedanceM1D, pins));
#ifndef SPR127439_FIXED
      }
      else
        loadArbi(pins, val.Waveform, val.Waveform->GenerateData());
#endif
      break;
    }
    default:
      break; // should never be here
    }
    break;

  case UTL_DSP_WAVEFORM_LOAD_WITH_DATA_TASK:
    // can only be real arbitrary waveform here (enforced in physical Validate)
    loadArbi(pins, val.Waveform, val.Data);
    break;
  case UTL_DSP_WAVEFORM_LOAD_NORMALIZED_TASK:
    // can only be real arbitrary waveform here (enforced in physical Validate)
    loadArbi(pins, val.Waveform, val.Data, true);
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_WAVEFORM_LOAD)", *propMgr->GetCurrentPins(), NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    break;
  }
}

// We use UTL_DSP_WAVEFORM instead of UTL_DSP_ARBITRARY_WAVEFORM because we only need information from the base class.
void AWGMW_PR_WAVEFORM_LOAD::loadArbi(utl_IPinML const &pins, UTL_DSP_WAVEFORM const *const wave, FloatM1D const &dataM1D, bool isNormalized)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D, offsetCmmM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  bool isOffsetCmmScalar(PRoffsetCmm->GetScalar(pins, offsetCmmM1D));
  UnsignedM const &lengthM(wave->GetPoints());
  FloatM const &rangeM(wave->GetRange());
  UnsignedM const &startOffsetM(wave->GetSelectionStartOffset());
  UnsignedM const &loopM(wave->GetLoopCount());
  double offsetDc(0.0);

  LoadSetting *const wfSetting(new LoadSetting(resolutionM1D, lengthM, rangeM, rangeM, loopM, impedanceM1D, pins));
  insertWaveform(wave, wfSetting);
  // TODO can reuse same dmdWave in any case, just update some params?

  // waveform data are per site per waveform, (thus not per pin, meaning scalar per pin)?
  // there is no way to check for waveform data scalar per site
  // so full scalar is only for waveform data with all same value per site per index
  if (isResScalar && isImpScalar && isOffsetCmmScalar &&
      lengthM.GetDataConfig() == SV_SCALAR_S &&
      rangeM.GetDataConfig() == SV_SCALAR_S &&
      startOffsetM.GetDataConfig() == SV_SCALAR_S &&
      loopM.GetDataConfig() == SV_SCALAR_S &&
      isScalarPerSite(dataM1D)) {
    // No redundancy check as values are not cached
    // Still worth handling scalar case for HW broadcasting
    bool isResolutionHS(DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue());

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      CSCMultiWaveArbitraryWave *dmdWave = new CSCMultiWaveArbitraryWave(wave->GetName());
      unsigned long const length = lengthM.GetScalarValue();
      DspWaveform dspWave(length, DspWaveform::wftRRect, wave->GetName());
      double range(rangeM.GetScalarValue());
      double amplitude(UTL2DMDdata(dataM1D[*ActiveSites.Begin()], dspWave, offsetDc));
      if (isNormalized)
        amplitude = range;
      // perform range correction if necessary
      double rangeDataNoCmm(amplitude + ((offsetDc < 0.0) ? -offsetDc : offsetDc));
      double rangeData(offsetCmmM1D.GetScalarValue() + rangeDataNoCmm);
      if (isResolutionHS) {
        // perform Impedance correction
        double const impedance(impedanceM1D.GetScalarValue());
        if (impedance != MW_IMPEDANCE_MAX) {
          double const multiplier(1 + MW_IMPEDANCE_AWG_HS / impedance);
          rangeData *= multiplier;
          range *= multiplier;
          amplitude *= multiplier;
          rangeDataNoCmm *= multiplier;
        }
      }
      if (range < 0.0)
        range = -range;
      if (rangeData > range)
        range = rangeData;
      // range is now the real hw range taking into account CMM, DC and DUTImp

      dmdWave->setDspWaveform(&dspWave);
      dmdWave->setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
      dmdWave->setLength(length); // no default
      dmdWave->setAmplitude(amplitude);
      //dmdWave->setIncrement(1); // default
      dmdWave->setOffset(startOffsetM.GetScalarValue()); // default
      dmdWave->setRange(range); // no default
      //dmdWave->setSegmentCount(1); // default
      dmdWave->setLoop(loopM.GetScalarValue());
      if (dmdInstrument != NULL)
          dmdInstrument->memory()->loadWaveform(sigrefID, dmdWave);

      InstanceSet instances;
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        instances.insert((*pinItr).GetInstance());
      wfSetting->addArbi(sigrefID, instances, ACTIVE_SITES, dmdWave);
      wfSetting->rangeData = rangeDataNoCmm;
      wfSetting->offsetDc = offsetDc;
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      "Waveform Name", StringS(wave->GetName()),
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), loopM)
  }
  else {
    Region_Timer rt ("AWGMW_PR_WAVEFORM_LOAD::loadArbi site loop", __FILE__, __LINE__, 0);
    typedef EnumS1D<DSP_RESOLUTION> DSPResolutionS1D;
    utl_IRWFloatMIter rangeDataItr(wfSetting->rangeData, pinItr);
    utl_IRWFloatM1DIter offsetDcItr(wfSetting->offsetDc, pinItr);

    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // Since all values a xxxM, broadcast per site (if res is also xxxM)
    // use SignalID per site
    UTL_DMDSites sites(AWGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DSPResolutionS1D resolutionS1D(resolutionM1D[site]);
      FloatM1D impedanceS1D(impedanceM1D[site]);
      FloatM1D offsetCmmS1D(offsetCmmM1D[site]);
      bool isResScalar(resolutionS1D.GetDataConfig() == SV_SCALAR_S);
      bool isImpScalar(impedanceS1D.GetDataConfig() == SV_SCALAR_S);
      bool isCmmScalar(offsetCmmS1D.GetDataConfig() == SV_SCALAR_S);
      unsigned long const length = lengthM[site];
      double range = rangeM[site];
      unsigned long const offset = startOffsetM[site];
      double const loop = loopM[site];

      // handle scalar by site
      if (isResScalar && isImpScalar && isCmmScalar) {
        // get signal per pingroup (for this instrument only) for broadcasting
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
        try {
          CSCMultiWaveArbitraryWave *dmdWave = new CSCMultiWaveArbitraryWave(wave->GetName());
//          DspWaveform *dspWave = new DspWaveform(length, DspWaveform::wftRRect, wave->GetName());
          DspWaveform dspWave(length, DspWaveform::wftRRect, wave->GetName());
          double amplitude(UTL2DMDdata(dataM1D[site], dspWave, offsetDc));
          if (isNormalized)
            amplitude = range;
          // perform range correction if necessary
          double rangeDataNoCmm(amplitude + ((offsetDc < 0.0) ? -offsetDc : offsetDc));
          double rangeData(offsetCmmS1D.GetScalarValue() + rangeDataNoCmm);
          bool isResolutionHS(DSP_RESOLUTION_HS == resolutionS1D.GetScalarValue());
          if (isResolutionHS) {
            // perform Impedance correction
            double const impedance(impedanceS1D.GetScalarValue());
            if (impedance != MW_IMPEDANCE_MAX) {
              double const multiplier(1 + MW_IMPEDANCE_AWG_HS / impedance);
              rangeData *= multiplier;
              range *= multiplier;
              amplitude *= multiplier;
              rangeDataNoCmm *= multiplier;
            }
          }
          if (range < 0.0)
            range = -range;
          if (rangeData > range)
            range = rangeData;
          // range is now the real hw range taking into account CMM, DC and DUTImp

          dmdWave->setDspWaveform(&dspWave);
          dmdWave->setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
          dmdWave->setLength(length); // no default
          dmdWave->setAmplitude(amplitude);
          //dmdWave->setIncrement(1); // default
          dmdWave->setOffset(offset); // default
          dmdWave->setRange(range); // no default
          //dmdWave->setSegmentCount(1); // default
          dmdWave->setLoop(loop);
          if (dmdInstrument != NULL)
              dmdInstrument->memory()->loadWaveform(sigrefID, dmdWave);
          InstanceSet instances;
          for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr)
            instances.insert((*pinItr).GetInstance());
          wfSetting->addArbi(sigrefID, instances, site, dmdWave);
          wfSetting->rangeData[site] = rangeDataNoCmm;
          wfSetting->offsetDc[site] = offsetDc;
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
          "Waveform Name", StringS(wave->GetName()),
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionS1D,
          propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), FloatS(loop))
      }
      else { // not scalar: no broadcast possible
        utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
        utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
        utl_IRFloatM1DIter offsetCmmItr(offsetCmmM1D, pinItr);
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            CSCMultiWaveArbitraryWave *dmdWave = new CSCMultiWaveArbitraryWave(wave->GetName());
//            DspWaveform *dspWave = new DspWaveform(length, DspWaveform::wftRRect, wave->GetName());
            DspWaveform dspWave(length, DspWaveform::wftRRect, wave->GetName());
            double amplitude(UTL2DMDdata(dataM1D[site], dspWave, offsetDc));
            // perform range correction if necessary
            double rangeDataNoCmm(amplitude + ((offsetDc < 0.0) ? -offsetDc : offsetDc));
            double rangeData(*offsetCmmItr + rangeDataNoCmm);
            bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
            if (isResolutionHS) {
              // perform Impedance correction
              double const impedance(*impItr);
              if (impedance != MW_IMPEDANCE_MAX) {
                double const multiplier(1 + MW_IMPEDANCE_AWG_HS / impedance);
                rangeData *= multiplier;
                range *= multiplier;
                amplitude *= multiplier;
                rangeDataNoCmm *= multiplier;
              }
            }
            if (range < 0.0)
              range = -range;
            if (rangeData > range)
              range = rangeData;
            // range is now the real hw range taking into account CMM, DC and DUTImp

            dmdWave->setDspWaveform(&dspWave);
            dmdWave->setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
            dmdWave->setLength(length); // no default
            dmdWave->setAmplitude(amplitude);
            //dmdWave->setIncrement(1); // default
            dmdWave->setOffset(offset); // default
            dmdWave->setRange(range); // no default
            //dmdWave->setSegmentCount(1); // default
            dmdWave->setLoop(loop);
            if (dmdInstrument != NULL)
                dmdInstrument->memory()->loadWaveform(sigrefID, dmdWave);
            InstanceSet instances;
            instances.insert((*pinItr).GetInstance());
            wfSetting->addArbi(sigrefID, instances, site, dmdWave);
            *rangeDataItr = rangeDataNoCmm;
            *offsetDcItr = offsetDc;
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            "Waveform Name", StringS(wave->GetName()),
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
            propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), FloatS(loop))
        }
      }
    } // active sites restored in ~UTL_DMDSites
  }
}

void AWGMW_PR_WAVEFORM_LOAD::insertWaveform(UTL_DSP_WAVEFORM const *const wave, LoadSetting *const setting)
{
  // cleanup first if any
  LoadedWaveformMap::iterator wtr(loadedWaveforms.find(wave->GetName()));
  if (wtr != loadedWaveforms.end()) {
    wtr->second->clearArbi(this->GetName());
    delete wtr->second;
    wtr->second = setting;
  }
  else
    loadedWaveforms.insert(LoadedWaveformMap::value_type(wave->GetName(), setting));
}

// Check whether dataM1D are identical across all sites
bool AWGMW_PR_WAVEFORM_LOAD::isScalarPerSite(FloatM1D const &dataM1D) const
{
  SiteIter sBegin = ActiveSites.Begin();
  FloatS1D const &firstDataS1D(dataM1D[*sBegin]);
  for (SiteIter sBegin(ActiveSites.Begin()), sItr(++sBegin); !sItr.End(); ++sItr)
    if (dataM1D[*sItr] != firstDataS1D)
      return false;
  return true;
}

// convert UTL data into DMD data and return normalized data amplidute
double AWGMW_PR_WAVEFORM_LOAD::UTL2DMDdata(FloatS1D const &dataS1D, DspWaveform &dspWave, double &offsetDc)
{
  double *dspData(dspWave.getDoubleDataPtr());
  double dataMin(DBL_MAX), dataMax(-DBL_MAX);
  for (unsigned long idx(dspWave.getElementCount()); idx > 0;) {
    double data(dataS1D[--idx]);
    dspData[idx] = data;
    if (data < dataMin)
      dataMin = data;
    if (data > dataMax)
      dataMax = data;
  }
  offsetDc = (dataMax + dataMin) / 2.0;
  return (dataMax - dataMin) / 2.0; // normalized data amplidute
}

// Delete waveform data created at load
void AWGMW_PR_WAVEFORM::Write(UTL_GENERIC_STRUCT const &value)
{
  UTL_DSP_WAVEFORM_STRUCT const &val = static_cast<UTL_DSP_WAVEFORM_STRUCT const &>(value);
  // It's the same Waveform data for all the waveform pins, thus no need to iterate per pin
  switch (val.Task) {
  case UTL_DSP_WAVEFORM_DELETE_TASK: {
    LoadedWaveformMap::iterator wtr(loadedWaveforms.find(val.Waveform->GetName()));
    if (wtr != loadedWaveforms.end()) {
      utl_IPinML wpins = wtr->second->pins;
      for (utl_IPinMLIter pinItr(wpins.Begin()); !pinItr.End(); ++pinItr) {
        preparedGainSetupInfoMap.erase((*pinItr).GetInstance());
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        std::unique_lock<std::recursive_mutex> lock(mtx());
        preparedResources -= rsrcItem;
        startedResources -= rsrcItem;
      }
      wtr->second->clearArbi(this->GetName());
      delete wtr->second;
      loadedWaveforms.erase(val.Waveform->GetName());
    }
    break;
  }

  case UTL_DSP_WAVEFORM_DELETE_ALL_TASK: {
    for (LoadedWaveformMap::iterator wtr(loadedWaveforms.begin()), wEnd(loadedWaveforms.end()); wtr != wEnd; ++wtr) {
      wtr->second->clearArbi(this->GetName());
      delete wtr->second;
    }
    loadedWaveforms.clear();
    preparedGainSetupInfoMap.clear();
    std::unique_lock<std::recursive_mutex> lock(mtx());
    preparedResources.clear();
    startedResources.clear();
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (AWGMW/DSP_WAVEFORM)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    break;
  }
}

AWGMW_PR_PREPARE::AWGMW_PR_PREPARE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
{
#ifdef USE_SERIALIZER
  // Configure the serialization criteria
#if 0
  criteriaValLoad.AddInt(CRITERIA_ID_VAL_LOAD_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteriaValLoad.AddDouble(CRITERIA_ID_VAL_LOAD_IMPEDANCE, UTL_CRITERION_SCALAR, PRimpedance);
  criteriaValRange.AddInt(CRITERIA_ID_VAL_RANGE_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteriaValRange.AddDouble(CRITERIA_ID_VAL_RANGE_RANGE, UTL_CRITERION_SCALAR, 0);
  criteriaValRange.AddDouble(CRITERIA_ID_VAL_RANGE_IMPEDANCE, UTL_CRITERION_SCALAR, PRimpedance);
  criteriaValRange.AddDouble(CRITERIA_ID_VAL_RANGE_CMM, UTL_CRITERION_SCALAR, PRoffsetCmm);
#endif
#endif
#ifdef USE_SERIALIZER_RATE
  criteriaRate.AddInt(CRITERIA_ID_RATE_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteriaRate.AddInt(CRITERIA_ID_RATE_SAMPLE_CLOCK_REF, UTL_CRITERION_SCALAR, PRsampleClockRef);
  criteriaRate.AddDouble(CRITERIA_ID_RATE_SAMPLE_RATE, UTL_CRITERION_SCALAR, PRsampleRate);
#endif

#ifdef USE_SERIALIZER
  criteriaFilter.AddInt(CRITERIA_ID_FILTER_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
#ifdef SER_PROMOTE
  criteriaFilter.AddInt(CRITERIA_ID_FILTER_TYPE, UTL_CRITERION_SCALAR, PRfilterType);
#endif
  criteriaFilter.AddDouble(CRITERIA_ID_FILTER_FREQUENCY, UTL_CRITERION_SCALAR, PRfilterFreq);
  criteriaFilterBypass.AddInt(CRITERIA_ID_FILTER_BP_TYPE, UTL_CRITERION_CONSTANT, PRfilterType, PRfilterType->GetInitValue());
  criteriaFilterBypass.AddDouble(CRITERIA_ID_FILTER_BP_FREQUENCY, UTL_CRITERION_CONSTANT, PRfilterFreq, PRfilterFreq->GetInitValue());

  criteriaRange.AddInt(CRITERIA_ID_RANGE_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteriaRange.AddDouble(CRITERIA_ID_RANGE_IMPEDANCE, UTL_CRITERION_SCALAR, PRimpedance);
  criteriaRange.AddDouble(CRITERIA_ID_RANGE_RANGE, UTL_CRITERION_SCALAR, PRrange);
#endif
}

bool AWGMW_PR_PREPARE::Validate(utl_IPinML const &pins, int const &value) const
{
Region_Timer rt("AWGMW_PR_PREPARE::Validate", __FILE__, __LINE__, 0);
  // Iterate through selected waveforms
  utl_IPinMLIter pinItr;
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  bool isWaveformPass = true;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  while (waveform) {
    // validate only waveforms with AWGMW pins
    // get pins, filtered by hardware type AWGMW
    utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
    wpins.DisableInvalidPins();
    wpins.SetFilter(utl_HWAttr(AWGMW_DRIVER::GetHardwareType()));
    if (!isAnyFilteredPin(wpins)) { // no AWGMW pins for this waveform
      // Next waveform
      waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
      continue;
    }

    // validate waveform type
    UTL_DSP_ARBITRARY_WAVEFORM * arbWaveform(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveform));
    bool isComplex(arbWaveform != NULL && arbWaveform->IsComplex());

    UTL_WAVEFORM_TYPE waveType = waveform->GetType();
    if ((UTL_WAVEFORM_TYPE_ARBITRARY != waveType &&
              UTL_WAVEFORM_TYPE_SINE != waveType &&
              UTL_WAVEFORM_TYPE_RAMP != waveType &&
          UTL_WAVEFORM_TYPE_TRIANGLE != waveType) ||
        (UTL_WAVEFORM_TYPE_ARBITRARY == waveType && isComplex)) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "Waveform not supported. Supported waveform types are DSP_WAVEFORM_REAL, DSP_WAVEFORM_SINEWAVE, DSP_WAVEFORM_RAMP and DSP_WAVEFORM_TRIANGLE",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Waveform Name", StringS(waveform->GetName()),
        "Waveform Type", UTL2DSPWaveformType(waveType),
        __FILE__, __LINE__);
      isWaveformPass =  false;
    }
    else if (!loadedWaveforms.count(waveform->GetName())) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "Waveform not loaded",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Waveform Name", StringS(waveform->GetName()),
        "Waveform Type", UTL2DSPWaveformType(waveType),
        __FILE__, __LINE__);
      isWaveformPass =  false;
    }
    else {
      bool isPass = true;
//#ifndef USE_SERIALIZER
      DSPResolutionM1D resolutionM1D;
      bool isResScalar(PRresolution->GetScalar(wpins, resolutionM1D));
      FloatM1D impedanceM1D;
      bool isImpScalar(PRimpedance->GetScalar(wpins, impedanceM1D));
//#endif
      LoadSetting const *const wfSetting(loadedWaveforms[waveform->GetName()]);
      if ((UTL_WAVEFORM_TYPE_SINE == waveType && waveform->GetPoints() != 1024) ||
          UTL_WAVEFORM_TYPE_ARBITRARY == waveType) {
        if (wfSetting->points != waveform->GetPoints()) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
            "Points must not change between DSP.LoadWaveform() and DSP.Prepare()",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Waveform Name", StringS(waveform->GetName()),
            "Waveform Type", UTL2DSPWaveformType(waveType),
            "Points at DSP.LoadWaveform()", wfSetting->points,
            "Points at DSP.Prepare()", waveform->GetPoints(),
            __FILE__, __LINE__);
          isPass = false;
        }
        if (wfSetting->range != waveform->GetRange()) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
            "Range must not change between DSP.LoadWaveform() and DSP.Prepare()",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Waveform Name", StringS(waveform->GetName()),
            "Waveform Type", UTL2DSPWaveformType(waveType),
            propMgr->GetPropertyName(UTL_DSP_PR_RANGE), wfSetting->range,
            propMgr->GetPropertyName(UTL_DSP_PR_RANGE), waveform->GetRange(),
            __FILE__, __LINE__);
          isPass = false;
        }
        if (wfSetting->loop != waveform->GetLoopCount()) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
            "LoopCount must not change between DSP.LoadWaveform() and DSP.Prepare()",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Waveform Name", StringS(waveform->GetName()),
            "Waveform Type", UTL2DSPWaveformType(waveType),
            "LoopCount at DSP.LoadWaveform()", wfSetting->loop,
            "LoopCount at DSP.Prepare()", waveform->GetLoopCount(),
            __FILE__, __LINE__);
          isPass = false;
        }
#if 0//def USE_SERIALIZER
        UTL_SERIALIZER serializer(wpins, criteriaValLoad);
        serializer.SetInt(CRITERIA_ID_VAL_LOAD_RESOLUTION, wfSetting->resolution);
        serializer.SetDouble(CRITERIA_ID_VAL_LOAD_IMPEDANCE, wfSetting->impedance);
std::cout<<"resWf="<<wfSetting->resolution<<" impWf="<<wfSetting->impedance<<std::endl;
        UTL_SERIALIZER_DMD_ITER itr(serializer, 0/*dmdInstrument*/);
        //for (auto const serMode : serModes)
        //  for (itr.Begin(serMode, false); !itr.End(); ++itr)
        for (int idx(0); isPass && idx < 2; ++idx)
          for (itr.Begin(serModes[idx], false); isPass && !itr.End(); ++itr) {
            DSPResolutionS const resWf(itr.GetNewIntValue(CRITERIA_ID_VAL_LOAD_RESOLUTION));
            DSPResolutionS const resCache(itr.GetOldIntValue(CRITERIA_ID_VAL_LOAD_RESOLUTION));
            if (resWf != resCache) {
              UTL_ReportError(UTL_ERR_INVALID_SETUP,
                "Resolution must not change between DSP.LoadWaveform() and DSP.Prepare()",
                *propMgr->GetCurrentPins(), NO_SITES,
                "Waveform Name", StringS(waveform->GetName()),
                "Waveform Type", UTL2DSPWaveformType(waveType),
                propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resWf,
                propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resCache,
                __FILE__, __LINE__);
              isPass = false;
            }
            double const impCache(itr.GetOldDoubleValue(CRITERIA_ID_VAL_LOAD_IMPEDANCE));
            std::cout<<"resWf="<<resWf<<" resCache="<<resCache<<" impWf="<<itr.GetNewDoubleValue(CRITERIA_ID_VAL_LOAD_IMPEDANCE)<<" impCache="<<impCache<<std::endl;
            if (itr.GetNewDoubleValue(CRITERIA_ID_VAL_LOAD_IMPEDANCE) != impCache && DSP_RESOLUTION_HS == resCache) {
              UTL_ReportError(UTL_ERR_INVALID_SETUP,
                "DUT impedance must not change between DSP.LoadWaveform() and DSP.Prepare()",
                *propMgr->GetCurrentPins(), NO_SITES,
                "Waveform Name", StringS(waveform->GetName()),
                propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), FloatS(impCache),
               __FILE__, __LINE__);
              isPass = false;
            }
          }
#else
        if (wfSetting->resolution != resolutionM1D) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
            "Resolution must not change between DSP.LoadWaveform() and DSP.Prepare()",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Waveform Name", StringS(waveform->GetName()),
            "Waveform Type", UTL2DSPWaveformType(waveType),
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), wfSetting->resolution,
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
            __FILE__, __LINE__);
          isPass = false;
        }
        if (wfSetting->impedance != impedanceM1D && resolutionM1D.AnyEqual(DSP_RESOLUTION_HS)) {
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
            "DUT impedance must not change between DSP.LoadWaveform() and DSP.Prepare()",
            *propMgr->GetCurrentPins(), NO_SITES,
            "Waveform Name", StringS(waveform->GetName()),
            propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), impedanceM1D,
            __FILE__, __LINE__);
          isPass = false;
        }
#endif
        if (!isPass) {
          // Next waveform
          waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
          isWaveformPass =  false;
          continue;
        }
      }

      // atomic validation
      // all below depends on Resolution which must be validated and set first
      // Resolution dependance resolved in each property validate
      // Note that this should be done through the property manager so that
      // it can save the values into the property cache in the event of
      // data entry when Write() will not be called.
      // Must validate with xxxM1D because sample rate is a M1D property
      // no need to validate loop count since DMD accepts any value of UnsignedS
      // All wf data already validated within range at load wf
      // need to validate real range (user range corrected with CMM and DUTImp)
      int numPins = wpins.GetNumPins();
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_SAMPLE_RATE, wpins, FloatM1D(numPins, waveform->GetSampleRate()));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_BAND_REJECT_FILTER, wpins, DSPFilterTypeM1D(numPins, static_cast<DSP_FILTER_TYPE>(waveform->GetBandRejectFilter())));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_FILTER, wpins, DSPFilterTypeM1D(numPins, static_cast<DSP_FILTER_TYPE>(waveform->GetFilter())));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_FILTER_FREQUENCY, wpins, FloatM1D(numPins, waveform->GetFilterFrequency()));
      FloatM1D rangeM1D(numPins, waveform->GetRange());
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, wpins, rangeM1D);
      // validate data range (already taking into account amplitude and offsetDC)
      FloatM1D rangeDataM1D(numPins, wfSetting->rangeData);
#if 0//def USE_SERIALIZER
      UTL_SERIALIZER serializer(wpins, criteriaValRange);
      serializer.SetDouble(CRITERIA_ID_VAL_RANGE_RANGE, rangeDataM1D);
      UTL_SERIALIZER_DMD_ITER itr(serializer, 0/*dmdInstrument*/);
      //for (auto const serMode : serModes)
      //  for (itr.Begin(serMode, false); !itr.End(); ++itr)
      for (int idx(0); idx < 2; ++idx)
        for (itr.Begin(serModes[idx], false); !itr.End(); ++itr) {
          // NOTE: do not adjust rangeData for impedance since it was done and cached in loadArbi()
          // on this line: wfSetting->rangeData = rangeDataNoCmm
          double rangeData(itr.GetNewDoubleValue(CRITERIA_ID_VAL_RANGE_RANGE));
          double offsetCmm(itr.GetOldDoubleValue(CRITERIA_ID_VAL_RANGE_CMM));
          if (offsetCmm && DSP_RESOLUTION_HS == itr.GetOldIntValue(CRITERIA_ID_VAL_RANGE_RESOLUTION)) {
            // perform Impedance correction
            double const impedance(itr.GetOldDoubleValue(CRITERIA_ID_VAL_RANGE_IMPEDANCE));
            if (impedance != MW_IMPEDANCE_MAX)
              offsetCmm *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          }
          utl_IPinML ipins(itr.GetIPinML());
          FloatM1D posRangeDataM1D(ipins.GetNumPins(), offsetCmm + rangeData);
          FloatM1D negRangeDataM1D(ipins.GetNumPins(), offsetCmm - rangeData);
#ifdef BASELINE_DEBUG
          std::cout << "AWGMW_PR_PREPARE::Validate"
                    << "\n  name = " << waveform->GetName()
                    << "\n   res = " << itr.GetOldIntValue(CRITERIA_ID_VAL_RANGE_RESOLUTION)
                    << "\n   cmm = " << offsetCmm
                    << "\n   imp = " << itr.GetOldDoubleValue(CRITERIA_ID_VAL_RANGE_IMPEDANCE)
                    << "\n  urng = " << waveform->GetRange()
                    << "\n  hrng = " << rangeM1D
                    << "\n  drng = " << rangeDataM1D
                    << "\n pdrng = " << posRangeDataM1D
                    << "\n ndrng = " << negRangeDataM1D
                    << std::endl;
#endif
          isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, ipins, posRangeDataM1D);
          isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, ipins, negRangeDataM1D);
          // TODO: Add extended validation check for prepared without start (see below)
        }
#else
      FloatM1D posRangeDataM1D(numPins);
      FloatM1D negRangeDataM1D(numPins);
      FloatM1D offsetCmmM1D;
      bool isOffsetCmmScalar(PRoffsetCmm->GetScalar(wpins, offsetCmmM1D));
      utl_IPinMLIter pinItr;
      if (isResScalar && isImpScalar && isOffsetCmmScalar &&
          rangeDataM1D.GetDataConfig() == SV_SCALAR_S) {
        // NOTE: do not adjust rangeData for impedance since it was done and cached in loadArbi()
        // on this line: wfSetting->rangeData = rangeDataNoCmm
        double rangeData(rangeDataM1D.GetScalarValue());
        double offsetCmm(offsetCmmM1D.GetScalarValue());
        if (offsetCmm && DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue()) {
          // perform Impedance correction
          double const impedance(impedanceM1D.GetScalarValue());
          if (impedance != MW_IMPEDANCE_MAX)
            offsetCmm *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        }
        posRangeDataM1D = offsetCmm + rangeData;
        negRangeDataM1D = offsetCmm - rangeData;

        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
          std::unique_lock<std::recursive_mutex> lock(mtx());
          for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
            for (pinItr = wpins.Begin(*sItr); !pinItr.End(); ++pinItr) {
              Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
              if (preparedResources.contains(rsrcItem) && !startedResources.contains(rsrcItem)) {
                std::ostringstream stm;
                stm << "Warning in DSP.Prepare() API: Waveform " << waveform->GetName() << " has already been prepared for pin " << (*pinItr).GetPinName() << ", without a call to DSP.Start().";
                UTL_ReportExtValidationWarning(stm.str().c_str());
              }
              else if (startedResources.contains(rsrcItem))
                startedResources -= rsrcItem;
            }
          }
        }
      }
      else {
        utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
        utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
        utl_IRFloatM1DIter offsetCmmItr(offsetCmmM1D, pinItr);
        utl_IRWFloatM1DIter rangeDataItr(rangeDataM1D, pinItr);
        utl_IRWFloatM1DIter posRangeDataItr(posRangeDataM1D, pinItr);
        utl_IRWFloatM1DIter negRangeDataItr(negRangeDataM1D, pinItr);
        // iterate pins for a site
        for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr) {
          for (pinItr = wpins.Begin(*sItr); !pinItr.End(); ++pinItr) {
            // NOTE: do not adjust rangeData for impedance since it was done and cached in loadArbi()
            // on this line: wfSetting->rangeData = rangeDataNoCmm
            double rangeData(*rangeDataItr);
            double offsetCmm(*offsetCmmItr);
            if (offsetCmm && DSP_RESOLUTION_HS == *resItr) {
              // perform Impedance correction
              double const impedance(*impItr);
              if (impedance != MW_IMPEDANCE_MAX)
                offsetCmm *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
            }
            *posRangeDataItr = offsetCmm + rangeData;
            *negRangeDataItr = offsetCmm - rangeData;

            if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
              std::unique_lock<std::recursive_mutex> lock(mtx());
              Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
              if (preparedResources.contains(rsrcItem) && !startedResources.contains(rsrcItem)) {
                std::ostringstream stm;
                stm << "Warning in DSP.Prepare() API: Waveform " << waveform->GetName() << " has already been prepared for pin " << (*pinItr).GetPinName() << ", without a call to DSP.Start().";
                UTL_ReportExtValidationWarning(stm.str().c_str());
              }
              else if (startedResources.contains(rsrcItem))
                startedResources -= rsrcItem;
            }
          }
        }
      }
#ifdef BASELINE_DEBUG
      std::cout << "AWGMW_PR_PREPARE::Validate"
                << "\n  name = " << waveform->GetName()
                << "\n   res = " << resolutionM1D
                << "\n   cmm = " << offsetCmmM1D
                << "\n   imp = " << impedanceM1D
                << "\n  urng = " << waveform->GetRange()
                << "\n  hrng = " << rangeM1D
                << "\n  drng = " << rangeDataM1D
                << "\n pdrng = " << posRangeDataM1D
                << "\n ndrng = " << negRangeDataM1D
                << std::endl;
#endif
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, wpins, posRangeDataM1D);
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, wpins, negRangeDataM1D);
#endif

      if (!isPass) {
        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
        isWaveformPass =  false;
        continue;
      }

      // no inter-dependent validation
      // validate sample rate done in DMD_MWClock::resolveDdsClock()
    }
    // Next waveform
    waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
  }
  if (!isWaveformPass)
    return false;

  DMD_MWClock::instance()->init();
  return true;
}

void AWGMW_PR_PREPARE::Write(utl_IPinML const &pins, int const &)
{
  Region_Timer rt("AWGMW_PR_PREPARE::Write", __FILE__, __LINE__, 0);
  // TODO no write for band reject
  // TODO, write for filter type? generic getFilter only get from waveform, not cache, how to handle noop values?

  // Warning: sample rate validation done in resolveDdsClock, thus return if fail
  if (!DMD_MWClock::instance()->resolveDdsClock())
    return;

  preparedGainSetupInfoMap.clear();
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  delay = 0;
  // Iterate through selected waveforms
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  while (waveform) {
    // write only waveforms with AWGMW pins
    // get pins, filtered by hardware type AWGMW
    utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
    wpins.DisableInvalidPins();
    wpins.SetFilter(utl_HWAttr(AWGMW_DRIVER::GetHardwareType()));
    UTL_DSP_ARBITRARY_WAVEFORM * arbWaveform(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveform));
    bool isComplex(arbWaveform != NULL && arbWaveform->IsComplex());
    if (!isAnyFilteredPin(wpins) || isComplex) { // Other invalid conditions are checked in Validate
      // Next waveform
      waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
      continue;
    }

    for (utl_IPinMLIter pinIter = wpins.Begin(); !pinIter.End(); ++pinIter)
    {
        PRWaveformName->SetCache(pinIter->GetInstance(), StringS(waveform->GetName()));
    }

    writeSampleRate(wpins, waveform->GetSampleRate());
    writeFilter(wpins, waveform->GetFilter(), waveform->GetFilterFrequency());
    writeRange(wpins, waveform->GetRange());

    // apply waveform, after set loop
    UTL_WAVEFORM_TYPE waveType = waveform->GetType();
    switch (waveType) {
    case UTL_WAVEFORM_TYPE_ARBITRARY:
      loadedWaveforms[waveform->GetName()]->applyArbi(this->GetName());
      // no cache to store
      break;
    case UTL_WAVEFORM_TYPE_SINE:
      if (waveform->GetPoints() != 1024) // use arbi
        loadedWaveforms[waveform->GetName()]->applyArbi(this->GetName());
        // no cache to store
      else {
        UTL_DSP_SINE_WAVEFORM *sine(dynamic_cast<UTL_DSP_SINE_WAVEFORM *>(waveform));
        if(sine == NULL) {
            UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_PREPARE::Write(): waveform cast failed because of waveform type mismatch");
            return;
        }
        applySine(wpins, sine);
      }
      break;
    case UTL_WAVEFORM_TYPE_RAMP: {
#ifndef SPR127439_FIXED
      loadedWaveforms[waveform->GetName()]->applyArbi(this->GetName());
#else
      UTL_DSP_RAMP_WAVEFORM *wave = dynamic_cast<UTL_DSP_RAMP_WAVEFORM *>(waveform);
      if(wave == NULL) {
          UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_PREPARE::Write(): waveform cast failed because of waveform type mismatch");
          return;
      }
      applyTriangle(wpins, wave->GetName(), wave->GetStartLevel(), wave->GetStopLevel(), wave->GetPoints(), wave->GetSelectionStartOffset(), wave->GetLoopCount(), true);
#endif
      break;
    }
    case UTL_WAVEFORM_TYPE_TRIANGLE: {
#ifndef SPR127439_FIXED
      DSPResolutionM1D resolutionM1D;
      bool isScalar(PRresolution->GetScalar(wpins, resolutionM1D));
      if (isScalar && DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue()) {
#endif
      UTL_DSP_TRIANGLE_WAVEFORM *wave = dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM *>(waveform);
      if(wave == NULL) {
          UTL_ReportError(UTL_ERR_INTERNAL, "Internal error in AWGMW_PR_PREPARE::Write(): waveform cast failed because of waveform type mismatch");
          return;
      }
      applyTriangle(wpins, wave->GetName(), wave->GetStartLevel(), wave->GetPeakLevel(), wave->GetPoints() / 2, wave->GetSelectionStartOffset(), wave->GetLoopCount());
#ifndef SPR127439_FIXED
      }
      else
        loadedWaveforms[waveform->GetName()]->applyArbi(this->GetName());
#endif
      break;
    }
    default:
      break; // should never be here
    }

    // set gain and waveform as prepared
    UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      for (utl_IPinMLIter pinItr(wpins.Begin(site)); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        PreparedGainSetupInfoMap::iterator itr(preparedGainSetupInfoMap.find(inst));
        if (itr != preparedGainSetupInfoMap.end()) {
          GainSetupInfo const & info(itr->second);
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
              if (dmdInstrument != NULL) {
                  if (info.isRamp)
                      dmdInstrument->setGain(sigrefID, PRgainDigital->GetCache(inst));
                  else
                      dmdInstrument->setGain(sigrefID, info.path, info.amplitude, PRgainDigital->GetCache(inst));
#ifdef AWGMW_DEBUG
std::cout<<"a: setGain pinsrec="<<(*pinItr)<<" SITE_"<<site<<" inst="<<inst
         <<((info.path==CSC::DMD::LOW_FREQUENCY)?" HR":" HS")<<
         <<" amplitude="<<info.amplitude<<" digGain="<<PRgainDigital->GetCache(inst)<<std::endl;
#endif
              }
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
            propMgr->GetPropertyName(UTL_DSP_PR_DIGITAL_GAIN), FloatS(PRgainDigital->GetCache(inst)))
        }
        waveform->SetStatus((*pinItr).GetPgid(), (*pinItr).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
          std::unique_lock<std::recursive_mutex> lock(mtx());
          preparedResources += (pinItr->GetTesterBusResourceItem());
        }
      }
    }

    // Next waveform
    waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
  }
  if (delay)
    delayMgr->QueueSystemDelay(delay);
}

void AWGMW_PR_PREPARE::writeSampleRate(utl_IPinML const &pins, FloatM const &sampleRate)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  DMD_MWClock *const mwClock(DMD_MWClock::instance());
  // Do not bother handling scalar case since dmd values will depend on reference and resolution cached values which cannot be checked for redundancy
  // Don't take the data iterator constructor out of this block on Diamond,
  // otherwise it will affect the performance of the single-valued scenario
  // above.
  // use SignalID per pin per site as we do not broadcast
#ifdef USE_SERIALIZER_RATE
  UTL_SERIALIZER serializer(pins, criteriaRate);
  FloatM1D rateM1D(UTL_VOID);
  if (UTL_VOID != sampleRate) {
    rateM1D = FloatM1D(pins.GetNumPins(), sampleRate);
    serializer.SetDouble(CRITERIA_ID_RATE_SAMPLE_RATE, rateM1D);
  }
  UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
#ifdef SER_PROMOTE
  for (itr.Begin(); !itr.End(); ++itr) {
#else
  //for (auto const serMode : serModes)
  //  for (itr.Begin(serMode, false); !itr.End(); ++itr) {
  for (int idx(0); idx < 2; ++idx)
    for (itr.Begin(serModes[idx], false); !itr.End(); ++itr) {
#endif
    // serializer guarantees all rsrcs in loop are within the same segment
    int const refIdx((DSP_CLOCK_REF_DDS2 == itr.GetOldIntValue(CRITERIA_ID_RATE_SAMPLE_CLOCK_REF)) ? 1 : 0);
    int slot(itr.GetPinSRec().GetBoardSlot());
    bool const isResolutionHR(DSP_RESOLUTION_HR == itr.GetOldIntValue(CRITERIA_ID_RATE_RESOLUTION));
    double const osr((isResolutionHR) ? 32.0 : 1.0);
    double const rate(itr.GetNewDoubleValue(CRITERIA_ID_RATE_SAMPLE_RATE));
    double sampleClock(rate * osr);
    double const ddsClock(mwClock->getDdsClock(refIdx, slot));
    unsigned const divider(static_cast<unsigned>(dds2pll(ddsClock) / sampleClock + 0.5));
    double const pllClockFreq(dds2pll(ddsClock));
    sampleClock = pllClockFreq / divider;
    double sampleRate(sampleClock / osr);

    // TODO for now auto will select CLOCK_1
    CSC::DMD::CSCClockSelection dmdRef((refIdx) ? CSC::DMD::CLOCK_2 : CSC::DMD::CLOCK_1);
    csc::SignalID sigrefID(itr.GetSignalID(AWGMW_DRIVER::GetHardwareType()));
#else
  utl_IRFloatMIter rateItr(sampleRate, pinItr);
  UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      int const refIdx((DSP_CLOCK_REF_DDS2 == PRsampleClockRef->GetCache(inst)) ? 1 : 0);
      int cage(-1);
      int slot((*pinItr).GetBoardSlot());
      bool const isResolutionHR(DSP_RESOLUTION_HR == PRresolution->GetCache(inst));
      double const osr((isResolutionHR) ? 32.0 : 1.0);
      double const rate(*rateItr);
      double sampleClock(rate * osr);
      double const ddsClock(mwClock->getDdsClock(refIdx, slot));
      unsigned const divider(static_cast<unsigned>(dds2pll(ddsClock) / sampleClock + 0.5));
      double const pllClockFreq(dds2pll(ddsClock));
      sampleClock = pllClockFreq / divider;
      double sampleRate(sampleClock / osr);

      // detect is any value is modified for a site
      // TODO also check for PRsampleClockRef?
      // TODO one PRclockRefFreq cache or two (one per DDS)?
      // TODO PRsampleClockRef to share with digmw?
       if (PRsampleRate->IsRedundant(inst, sampleRate) &&
           PRclockRefFreq->IsRedundant(inst, pllClockFreq))
         continue; // nothing has changed, nothing to do for this pin

      // TODO for now auto will select CLOCK_1
      CSC::DMD::CSCClockSelection dmdRef((DSP_CLOCK_REF_DDS2 == PRsampleClockRef->GetCache(inst)) ? CSC::DMD::CLOCK_2 : CSC::DMD::CLOCK_1);

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
#endif
      try {
        // dds and clock are disabled whenever sync execprep is called.
        // setup DDS clock if not set yet
        if (!mwClock->isDdsClockSet(refIdx, slot)) {
            if (dmdInstrument != NULL) {
                dmdInstrument->dds()->powerUpRefClock(sigrefID, dmdRef, true);
                dmdInstrument->dds()->setRefFrequency(sigrefID, dmdRef, ddsClock);
            }
          mwClock->ddsClockIsSet(refIdx, slot);
        }

        // setup divider per pin
        if (dmdInstrument != NULL) {
            dmdInstrument->clock()->setClockDivider(sigrefID, dmdRef, divider);
            dmdInstrument->clock()->setClockEnable(sigrefID, true);
            if (isResolutionHR)
                dmdInstrument->setAwgLfClock(sigrefID, true);
            else
                dmdInstrument->setAwgHfClock(sigrefID, true);
        }
#ifdef USE_SERIALIZER_RATE
      if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
        utl_IPinML ipins(itr.GetIPinML());
        for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          // Need to update the cache AFTER a successful write to the hw
          PRsampleRate->SetCache(inst, sampleRate);
          PRclockRefFreq->SetCache(inst, pllClockFreq);
          PRdividerValue->SetCache(inst, divider);
#ifdef AWGMW_DEBUG
          std::cout << "A: writeSampleRate inst=" << inst << ((isResolutionHR) ? " HR" : " HS");
          PRINT_CACHE_2(PRsampleRate, inst, true);
          PRINT_CACHE_8(PRclockRefFreq, inst, false);
          PRINT_CACHE_2(PRdividerValue, inst, false);
          std::cout << std::endl;
#endif
        }
      }
      else {
        int const inst(itr.GetPinSRec().GetInstance());
        // Need to update the cache AFTER a successful write to the hw
        PRsampleRate->SetCache(inst, sampleRate);
        PRclockRefFreq->SetCache(inst, pllClockFreq);
        PRdividerValue->SetCache(inst, divider);
#ifdef AWGMW_DEBUG
        std::cout << "A: writeSampleRate inst=" << inst << ((isResolutionHR) ? " HR" : " HS");
        PRINT_CACHE_2(PRsampleRate, inst, true);
        PRINT_CACHE_8(PRclockRefFreq, inst, false);
        PRINT_CACHE_2(PRdividerValue, inst, false);
        std::cout << std::endl;
#endif
      }
#else
        // Need to update the cache AFTER a successful write to the hw
        PRsampleRate->SetCache(inst, sampleRate);
        PRclockRefFreq->SetCache(inst, pllClockFreq);
        PRdividerValue->SetCache( inst, divider);
#ifdef AWGMW_DEBUG
        std::cout << "A: writeSampleRate inst=" << inst << ((isResolutionHR) ? " HR" : " HS");
        PRINT_CACHE_2(PRsampleRate, inst, true);
        PRINT_CACHE_8(PRclockRefFreq, inst, false);
        PRINT_CACHE_2(PRdividerValue, inst, false);
        std::cout << std::endl;
#endif
#endif
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(UTL_DSP_PR_SAMPLE_RATE), FloatS(rate))
      if (delay < DELAY_DDS)
        delay = DELAY_DDS;
    }
} // active sites restored in ~UTL_DMDSites

void AWGMW_PR_PREPARE::writeFilter(utl_IPinML const &pins, DSPFilterTypeS const &type, FloatM const &freq)
{
  utl_IPinMLIter pinItr;
  DSP_FILTER_TYPE const typeDef(PRfilterType->GetInitValue()); // = DSP_FILTER_BYPASS
  double const freqDef(PRfilterFreq->GetInitValue());
  if (typeDef != type && DSP_FILTER_LOW_PASS != type) {
    // noop values: set back to default
    // no need to use serializer since no hw access?
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      int inst = (*pinItr).GetInstance();
      PRfilterType->SetCache(inst, typeDef);
      PRfilterFreq->SetCache(inst, freqDef);
    }
    return;
  }

  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  if (typeDef == type) {
    // broadcast since all would be bypass
#ifdef USE_SERIALIZER //TODO is this faster?
    UTL_SERIALIZER serializer(pins, criteriaFilterBypass);
    UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      // get signal per pingroup (for this instrument only) for broadcasting
      csc::SignalID sigrefID(itr.GetSignalID(AWGMW_DRIVER::GetHardwareType()));
      try {
        if (dmdInstrument != NULL) {
          dmdInstrument->setAwgHfFilter(sigrefID, CSC::DMD::BYPASS);
          dmdInstrument->setAwgLfFilter(sigrefID, CSC::DMD::BYPASS);
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(UTL_DSP_PR_FILTER), type)
    }
#else
    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
        if (dmdInstrument != NULL) {
            dmdInstrument->setAwgHfFilter(sigrefID, CSC::DMD::BYPASS);
            dmdInstrument->setAwgLfFilter(sigrefID, CSC::DMD::BYPASS);
        }
        // Need to update the cache AFTER a successful write to the hw
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          PRfilterType->SetCache(inst, typeDef);
          PRfilterFreq->SetCache(inst, freqDef);
        }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_FILTER), type)
#endif
    if (delay < DELAY_REED_CLOSE)
      delay = DELAY_REED_CLOSE;
    return;
  }

#ifdef USE_SERIALIZER
  // here only if type == DSP_FILTER_LOW_PASS
#ifdef SER_PROMOTE
  //promoteFilter: freq > max lpf freq becomes bypass
  DSPFilterTypeM1D hwTypeM1D(pins.GetNumPins(), DSP_FILTER_LOW_PASS);
  FloatM1D hwFreqM1D(pins.GetNumPins(), freqDef);
  utl_IRFloatMIter freqItr(freq, pinItr);
  utl_IRWEnumM1DIter  hwTypeItr(hwTypeM1D, pinItr);
  utl_IRWFloatM1DIter hwFreqItr(hwFreqM1D, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    bool const isResolutionHR(DSP_RESOLUTION_HR == PRresolution->GetCache((*pinItr).GetInstance()));
    double const filter(convertFilter(isResolutionHR, *freqItr));
    CSC::DMD::CSCFilterSelections filterSelect((isResolutionHR) ? convertFilterHr(filter) : convertFilterHs(filter));
    if (filterSelect == CSC::DMD::BYPASS)
      *hwTypeItr = typeDef; // freq already defaulted
    else
      *hwFreqItr = filter; // type already set
  }
  // setup low pass filter frequency
  UTL_SERIALIZER serializer(pins, criteriaFilter);
  serializer.SetInt(CRITERIA_ID_FILTER_TYPE, hwTypeM1D);
  serializer.SetDouble(CRITERIA_ID_FILTER_FREQUENCY, hwFreqM1D);
  UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
  for (itr.Begin(); !itr.End(); ++itr) {
    bool const isResolutionHR(DSP_RESOLUTION_HR == itr.GetOldIntValue(CRITERIA_ID_FILTER_RESOLUTION));
    double const hwFreq(itr.GetNewDoubleValue(CRITERIA_ID_FILTER_FREQUENCY));

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(itr.GetSignalID(AWGMW_DRIVER::GetHardwareType()));
    try {
      if (dmdInstrument != NULL) {
        if (isResolutionHR)
          dmdInstrument->setAwgLfFilter(sigrefID, convertFilterHr(hwFreq));
        else
          dmdInstrument->setAwgHfFilter(sigrefID, convertFilterHs(hwFreq));
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(itr.GetOldIntValue(CRITERIA_ID_FILTER_RESOLUTION)),
      propMgr->GetPropertyName(UTL_DSP_PR_FILTER), type,
      propMgr->GetPropertyName(UTL_DSP_PR_FILTER_FREQUENCY), freq)

    if (delay < DELAY_REED_CLOSE)
      delay = DELAY_REED_CLOSE;
  }
#else
  // setup low pass filter frequency
  FloatM1D freqM1D(UTL_VOID);
  if (UTL_VOID != freq)
    freqM1D = FloatM1D(pins.GetNumPins(), freq);
  UTL_SERIALIZER serializer(pins, criteriaFilter);
  serializer.SetDouble(CRITERIA_ID_FILTER_FREQUENCY, freqM1D);
  UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
  //for (auto const serMode : serModes)
  //  for (itr.Begin(serMode, false); !itr.End(); ++itr) {
  for (int idx(0); idx < 2; ++idx)
    for (itr.Begin(serModes[idx], false); !itr.End(); ++itr) {
    // serializer guarantees all rsrcs in loop are within the same segment
    bool const isResolutionHR(DSP_RESOLUTION_HR == itr.GetOldIntValue(CRITERIA_ID_FILTER_RESOLUTION));
    double const filter(convertFilter(isResolutionHR, itr.GetNewDoubleValue(CRITERIA_ID_FILTER_FREQUENCY)));

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(itr.GetSignalID(AWGMW_DRIVER::GetHardwareType()));
    try {
      CSC::DMD::CSCFilterSelections filterSelect;
      if (isResolutionHR) {
        filterSelect = convertFilterHr(filter);
        if (dmdInstrument != NULL)
            dmdInstrument->setAwgLfFilter(sigrefID, filterSelect);
      } else {
        filterSelect = convertFilterHs(filter);
        if (dmdInstrument != NULL)
            dmdInstrument->setAwgHfFilter(sigrefID, filterSelect);
      }
      DSPFilterTypeS filterType(type);
      if (filterSelect == CSC::DMD::BYPASS)
        filterType = typeDef;

      // Need to update the cache AFTER a successful write to the hw
      if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
        utl_IPinML ipins(itr.GetIPinML());
        for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          PRfilterType->SetCache(inst, filterType);
          PRfilterFreq->SetCache(inst, (filterType == typeDef) ? freqDef : filter);
        }
      }
      else {
        int const inst(itr.GetPinSRec().GetInstance());
        PRfilterType->SetCache(inst, filterType);
        PRfilterFreq->SetCache(inst, (filterType == typeDef) ? freqDef : filter);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(itr.GetOldIntValue(CRITERIA_ID_FILTER_RESOLUTION)),
      propMgr->GetPropertyName(UTL_DSP_PR_FILTER), type,
      propMgr->GetPropertyName(UTL_DSP_PR_FILTER_FREQUENCY), freq)

    if (delay < DELAY_REED_CLOSE)
      delay = DELAY_REED_CLOSE;
  }
#endif
#else
  // setup low pass filter frequency
  DSPResolutionM1D resolutionM1D;
  if (PRresolution->GetScalar(pins, resolutionM1D) &&
      freq.GetDataConfig() == SV_SCALAR_S) {
    bool isResolutionHR(DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue());
    double const filter(convertFilter(isResolutionHR, freq.GetScalarValue()));

    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !PRfilterFreq->IsRedundant((*pinItr).GetInstance(), filter);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      CSC::DMD::CSCFilterSelections filterSelect;
      if (isResolutionHR) {
        filterSelect = convertFilterHr(filter);
        if (dmdInstrument != NULL)
            dmdInstrument->setAwgLfFilter(sigrefID, filterSelect);
      } else {
        filterSelect = convertFilterHs(filter);
        if (dmdInstrument != NULL)
            dmdInstrument->setAwgHfFilter(sigrefID, filterSelect);
      }
      DSPFilterTypeS filterType(type);
      if (filterSelect == CSC::DMD::BYPASS)
        filterType = DSP_FILTER_BYPASS;

      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PRfilterType->SetCache(inst, filterType);
        if (filterType == DSP_FILTER_BYPASS)
          PRfilterFreq->SetCache(inst, PRfilterFreq->GetInitValue());
        else
          PRfilterFreq->SetCache(inst, filter);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_FILTER), type,
      propMgr->GetPropertyName(UTL_DSP_PR_FILTER_FREQUENCY), freq)
    if (delay < DELAY_REED_CLOSE)
      delay = DELAY_REED_CLOSE;
  }
  else {
    Region_Timer rt ("AWGMW_PR_PREPARE::writeFilter site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    //utl_IRFloatM1DIter filterItr(FloatM1D(pins.GetNumPins(), freq), pinItr);
    utl_IRFloatMIter filterItr(freq, pinItr);
    UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        bool isResolutionHR(DSP_RESOLUTION_HR == *resItr);
        double const filter(convertFilter(isResolutionHR, *filterItr));

        // detect is any value is modified for a site
        if (PRfilterFreq->IsRedundant(inst, filter))
          continue; // nothing has changed, nothing to do for this pin

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          CSC::DMD::CSCFilterSelections filterSelect;
          if (isResolutionHR) {
            filterSelect = convertFilterHr(filter);
            if (dmdInstrument != NULL)
                dmdInstrument->setAwgLfFilter(sigrefID, convertFilterHr(filter));
          } else {
            filterSelect = convertFilterHs(filter);
            if (dmdInstrument != NULL)
                dmdInstrument->setAwgHfFilter(sigrefID, convertFilterHs(filter));
          }
          DSPFilterTypeS filterType(type);
          if (filterSelect == CSC::DMD::BYPASS)
            filterType = DSP_FILTER_BYPASS;

          // Need to update the cache AFTER a successful write to the hw
          PRfilterType->SetCache(inst, type);
          if (filterType == DSP_FILTER_BYPASS)
            PRfilterFreq->SetCache(inst, PRfilterFreq->GetInitValue());
          else
            PRfilterFreq->SetCache(inst, filter);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
          propMgr->GetPropertyName(UTL_DSP_PR_FILTER), type,
          propMgr->GetPropertyName(UTL_DSP_PR_FILTER_FREQUENCY), FloatS(*filterItr))
        if (delay < DELAY_REED_CLOSE)
          delay = DELAY_REED_CLOSE;
      }
  } // active sites restored in ~UTL_DMDSites
#endif
}

void AWGMW_PR_PREPARE::writeRange(utl_IPinML const &pins, FloatM const &rangeM)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  // setup range
#ifdef USE_SERIALIZER
  UTL_SERIALIZER serializer(pins, criteriaRange);
  FloatM1D rangeM1D(UTL_VOID);
  if (UTL_VOID != rangeM)
    rangeM1D = FloatM1D(pins.GetNumPins(), rangeM);
  serializer.SetDouble(CRITERIA_ID_RANGE_RANGE, rangeM1D);
  UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
  //for (auto const serMode : serModes)
  //  for (itr.Begin(serMode, false); !itr.End(); ++itr) {
  for (int idx(0); idx < 2; ++idx)
    for (itr.Begin(serModes[idx], false); !itr.End(); ++itr) {
      double range(itr.GetNewDoubleValue(CRITERIA_ID_RANGE_RANGE));
      if (range < 0.0)
        range = -range;

      bool const isResolutionHS(DSP_RESOLUTION_HS == itr.GetOldIntValue(CRITERIA_ID_RANGE_RESOLUTION));
      if (range && isResolutionHS) {
        // perform Impedance correction
        double const impedance(itr.GetOldDoubleValue(CRITERIA_ID_RANGE_IMPEDANCE));
        if (impedance != MW_IMPEDANCE_MAX)
          range *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      }
#ifdef BASELINE_DEBUG
      std::cout << "AWGMW_PR_PREPARE::writeRange"
                << "\n   res = " << itr.GetOldIntValue(CRITERIA_ID_RANGE_RESOLUTION)
                << "\n   imp = " << itr.GetOldDoubleValue(CRITERIA_ID_RANGE_IMPEDANCE)
                << "\n  urng = " << rangeM.GetScalarValue()
                << "\n  hrng = " << range << std::endl;
#endif
      csc::SignalID sigrefID(itr.GetSignalID(AWGMW_DRIVER::GetHardwareType()));
      try {
        if (dmdInstrument != NULL) {
          if (isResolutionHS)
            dmdInstrument->setAwgHfRange(sigrefID, range);
          else
            dmdInstrument->setAwgLfRange(sigrefID, range);
        }
        // Need to update the cache AFTER a successful write to the hw
        if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
          utl_IPinML ipins(itr.GetIPinML());
          for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr)
            PRrange->SetCache((*pinItr).GetInstance(), range);
        }
        else
          PRrange->SetCache(itr.GetPinSRec().GetInstance(), range);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                                propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(itr.GetOldIntValue(CRITERIA_ID_RANGE_RESOLUTION)),
                                propMgr->GetPropertyName(UTL_DSP_PR_RANGE), FloatS(range))
        if (delay < DELAY_REED_CLOSE)
          delay = DELAY_REED_CLOSE;
    }
#else
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  if (isResScalar && isImpScalar &&
      rangeM.GetDataConfig() == SV_SCALAR_S) {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    double range(rangeM.GetScalarValue());
    if (range < 0.0)
      range = -range;
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !PRrange->IsRedundant((*pinItr).GetInstance(), range);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    bool isResolutionHS(DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue());
    if (range && isResolutionHS) {
      // perform Impedance correction
      double const impedance(impedanceM1D.GetScalarValue());
      if (impedance != MW_IMPEDANCE_MAX)
        range *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
    }
#ifdef BASELINE_DEBUG
    std::cout << "AWGMW_PR_PREPARE::writeRange"
              << "\n   res = " << resolutionM1D.GetScalarValue()
              << "\n   imp = " << impedanceM1D.GetScalarValue()
              << "\n  urng = " << rangeM.GetScalarValue()
              << "\n  hrng = " << range << std::endl;
#endif

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
        if (dmdInstrument != NULL) {
            if (isResolutionHS)
                dmdInstrument->setAwgHfRange(sigrefID, range);
            else
                dmdInstrument->setAwgLfRange(sigrefID, range);
        }
      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        PRrange->SetCache((*pinItr).GetInstance(), range);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_RANGE), rangeM)
    if (delay < DELAY_REED_CLOSE)
      delay = DELAY_REED_CLOSE;
  }
  else {
    Region_Timer rt ("AWGMW_PR_PREPARE::writeRange site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
    utl_IRFloatMIter rangeItr(rangeM, pinItr);
    UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        double range = *rangeItr;
        if (range < 0.0)
          range = -range;
        // detect is any value is modified for a site
        if (PRrange->IsRedundant(inst, range))
          continue; // nothing has changed, nothing to do for this pin

        bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
        if (range && isResolutionHS) {
          // perform Impedance correction
          double const impedance(*impItr);
          if (impedance != MW_IMPEDANCE_MAX)
            range *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        }
#ifdef BASELINE_DEBUG
        std::cout << "AWGMW_PR_PREPARE::writeRange Site=" << site << ", instance=" << inst
                  << "\n   res = " << (*resItr)
                  << "\n   imp = " << (*impItr)
                  << "\n  urng = " << (*rangeItr)
                  << "\n  hrng = " << range << std::endl;
#endif

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
            if (dmdInstrument != NULL) {
                if (isResolutionHS)
                    dmdInstrument->setAwgHfRange(sigrefID, range);
                else
                    dmdInstrument->setAwgLfRange(sigrefID, range);
            }
          // Need to update the cache AFTER a successful write to the hw
          PRrange->SetCache(inst, range);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
          propMgr->GetPropertyName(UTL_DSP_PR_RANGE), FloatS(range))
        if (delay < DELAY_REED_CLOSE)
          delay = DELAY_REED_CLOSE;
      }
  } // active sites restored in ~UTL_DMDSites
#endif
}

void AWGMW_PR_PREPARE::applySine(utl_IPinML const &pins, UTL_DSP_SINE_WAVEFORM const *const wave)
{
  // conversion:
  // UTL Sine      DMD Sine         comments
  // Points        = 1024           must be 1024 pts (else use DMD Arbi)
  // Amplitude     Amplitude        in HS, Amplitude * (1 + R_50 / R_DUT)
  // Offset (DC)   baseline offset  set baseline offset (offsetCmm +- offsetDc) * (1 + R_50 / R_DUT)
  //                                (add base dsp offset and sine dsp wf offset ?)
  // Frequency     none             UTLSampleRate = UTLFreq * Points (generic)
  //                                DMDSampleFreq = f(UTLResolution, UTLSampleRate)
  //               Increment = 1    = UTLFreq / (UTLSampleRate / Points)
  // Phase         PhaseOffset
  PRoffsetDc->Write(pins, FloatM1D(pins.GetNumPins(), wave->GetOffset()), false);

  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  FloatM const &amplitudeM(wave->GetAmplitude());
  FloatM const &phaseM(wave->GetPhase());
  UnsignedM const &loopM(wave->GetLoopCount());
  if (isResScalar && isImpScalar &&
      amplitudeM.GetDataConfig() == SV_SCALAR_S &&
      phaseM.GetDataConfig() == SV_SCALAR_S &&
      loopM.GetDataConfig() == SV_SCALAR_S) {
    // No redundancy check as values are not cached
    // Still worth handling scalar case for HW broadcasting
    double amplitude(amplitudeM.GetScalarValue());
    bool isResolutionHS(DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue());
    if (amplitude && isResolutionHS) {
      // perform Impedance correction
      double const impedance(impedanceM1D.GetScalarValue());
      if (impedance != MW_IMPEDANCE_MAX)
        amplitude *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
    }
#ifdef BASELINE_DEBUG
    std::cout << "AWGMW_PR_PREPARE::applySine"
              << "\n   res = " << resolutionM1D.GetScalarValue()
              << "\n   imp = " << impedanceM1D.GetScalarValue()
              << "\n  ampl = " << amplitude << std::endl;
#endif

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      // points is always 1024
      CSCMultiWaveSineWave dmdWave(wave->GetName());
      dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
      dmdWave.setAmplitude(amplitude);
      dmdWave.setIncrement(1);
      dmdWave.setPhaseOffset(phaseM.GetScalarValue());
      dmdWave.setLoop(static_cast<double>(loopM.GetScalarValue()));
      if (dmdInstrument != NULL)
          dmdInstrument->applyAwg(sigrefID, &dmdWave);

      GainSetupInfo const info(dmdWave.getPath(), dmdWave.getAmplitude(), false);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        preparedGainSetupInfoMap[(*pinItr).GetInstance()] = info;
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      "Waveform Name", StringS(wave->GetName()),
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_AMPLITUDE), amplitudeM,
      propMgr->GetPropertyName(UTL_DSP_PR_PHASE), phaseM/*,
      propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), loopM*/)
  }
  else {
    Region_Timer rt ("AWGMW_PR_PREPARE::applySine site loop", __FILE__, __LINE__, 0);
    typedef EnumS1D<DSP_RESOLUTION> DSPResolutionS1D;

    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // Since all values a xxxM, broadcast per site (if res is also xxxM)
    // use SignalID per site
    UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DSPResolutionS1D resolutionS1D(resolutionM1D[site]);
      FloatM1D impedanceS1D(impedanceM1D[site]);
      bool isResScalar(resolutionS1D.GetDataConfig() == SV_SCALAR_S);
      bool isImpScalar(impedanceS1D.GetDataConfig() == SV_SCALAR_S);
      double amplitude = amplitudeM[site];
      double const phase = phaseM[site];
      double const loop = static_cast<double>(loopM[site]);

      // handle scalar by site
      if (isResScalar && isImpScalar) {
        bool isResolutionHS(DSP_RESOLUTION_HS == resolutionS1D.GetScalarValue());
        if (amplitude && isResolutionHS) {
          // perform Impedance correction
          double const impedance(impedanceS1D.GetScalarValue());
          if (impedance != MW_IMPEDANCE_MAX)
            amplitude *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        }
#ifdef BASELINE_DEBUG
        std::cout << "AWGMW_PR_PREPARE::applySine Site=" << site
                  << "\n   res = " << resolutionS1D.GetScalarValue()
                  << "\n   imp = " << impedanceS1D.GetScalarValue()
                  << "\n  ampl = " << amplitude << std::endl;
#endif

        // get signal per pingroup (for this instrument only) for broadcasting
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
        try {
          // points is always 1024
          CSCMultiWaveSineWave dmdWave(wave->GetName());
          dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
          dmdWave.setAmplitude(amplitude);
          dmdWave.setIncrement(1);
          dmdWave.setPhaseOffset(phase);
          dmdWave.setLoop(loop);
          if (dmdInstrument != NULL)
              dmdInstrument->applyAwg(sigrefID, &dmdWave);

          GainSetupInfo const info(dmdWave.getPath(), dmdWave.getAmplitude(), false);
          for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr)
            preparedGainSetupInfoMap[(*pinItr).GetInstance()] = info;
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
          "Waveform Name", StringS(wave->GetName()),
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionS1D,
          propMgr->GetPropertyName(UTL_DSP_PR_AMPLITUDE), FloatS(amplitude),
          propMgr->GetPropertyName(UTL_DSP_PR_PHASE), FloatS(phase)/*,
          propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), FloatS(loop)*/)
      }
      else { // not scalar: no broadcast possible
        utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
        utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
        utl_IRFloatMIter ampItr(amplitudeM, pinItr);
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          amplitude = *ampItr;
          bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
          if (amplitude && isResolutionHS) {
            // perform Impedance correction
            double const impedance(*impItr);
            if (impedance != MW_IMPEDANCE_MAX)
              amplitude *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          }
#ifdef BASELINE_DEBUG
          std::cout << "AWGMW_PR_PREPARE::applySine Site=" << site << ", instance=" << (*pinItr).GetInstance()
                    << "\n   res = " << (*resItr)
                    << "\n   imp = " << (*impItr)
                    << "\n  ampl = " << amplitude << std::endl;
#endif

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            // points is always 1024
            CSCMultiWaveSineWave dmdWave(wave->GetName());
            dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
            dmdWave.setAmplitude(amplitude);
            dmdWave.setIncrement(1);
            dmdWave.setPhaseOffset(phase);
            dmdWave.setLoop(loop);
            if (dmdInstrument != NULL)
                dmdInstrument->applyAwg(sigrefID, &dmdWave);

            GainSetupInfo const info(dmdWave.getPath(), dmdWave.getAmplitude(), false);
            preparedGainSetupInfoMap[(*pinItr).GetInstance()] = info;
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            "Waveform Name", StringS(wave->GetName()),
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
            propMgr->GetPropertyName(UTL_DSP_PR_AMPLITUDE), FloatS(amplitude),
            propMgr->GetPropertyName(UTL_DSP_PR_PHASE), FloatS(phase)/*,
            propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), FloatS(loop)*/)
        }
      }
    } // active sites restored in ~UTL_DMDSites
  }
}

void AWGMW_PR_PREPARE::applyTriangle(utl_IPinML const &pins, char const *const waveName, FloatM const &amplStartM, FloatM const &amplPeakM, UnsignedM const &pointsM, UnsignedM const &startOffsetM, UnsignedM const &loopM, bool isRamp)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  DSPResolutionM1D resolutionM1D;
  FloatM1D impedanceM1D;
  bool isResScalar(PRresolution->GetScalar(pins, resolutionM1D));
  bool isImpScalar(PRimpedance->GetScalar(pins, impedanceM1D));
  if (isResScalar && isImpScalar &&
      amplStartM.GetDataConfig() == SV_SCALAR_S &&
      amplPeakM.GetDataConfig() == SV_SCALAR_S &&
      pointsM.GetDataConfig() == SV_SCALAR_S &&
      startOffsetM.GetDataConfig() == SV_SCALAR_S &&
      loopM.GetDataConfig() == SV_SCALAR_S) {
    // No redundancy check as values are not cached
    // Still worth handling scalar case for HW broadcasting
    bool isResolutionHS(DSP_RESOLUTION_HS == resolutionM1D.GetScalarValue());
    double amplStart(amplStartM.GetScalarValue());
    double amplPeak(amplPeakM.GetScalarValue());
    if (isResolutionHS) {
      // perform Impedance correction
      double const impedance(impedanceM1D.GetScalarValue());
      if (impedance != MW_IMPEDANCE_MAX) {
        amplStart *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
        amplPeak  *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
      }
    }

    double slew((amplPeak - amplStart) / pointsM.GetScalarValue());
#ifdef USE_HF_RAMP_HACK
    if (isResolutionHS)
      slew *= 2;
#endif

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
    try {
      CSCMultiWaveRampWave dmdWave(waveName);
      dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
      if (slew < 0.0) {
        dmdWave.setMin(amplPeak);
        dmdWave.setMax(amplStart);
        dmdWave.setSlewRatePositive((isRamp) ? amplStart - amplPeak : -slew);
        dmdWave.setSlewRateNegative(-slew);
        dmdWave.setStartDirection(CSCMultiWaveRampWave::DIRECTION_NEGATIVE);
      }
      else {
        dmdWave.setMin(amplStart);
        dmdWave.setMax(amplPeak);
        dmdWave.setSlewRatePositive(slew);
        dmdWave.setSlewRateNegative((isRamp) ? amplPeak - amplStart : slew);
        dmdWave.setStartDirection(CSCMultiWaveRampWave::DIRECTION_POSITIVE);
      }
      dmdWave.setLoop(loopM.GetScalarValue());
      dmdWave.setStartOffset(startOffsetM.GetScalarValue());
      if (dmdInstrument != NULL)
          dmdInstrument->applyAwg(sigrefID, &dmdWave);

      GainSetupInfo const info(true);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
        preparedGainSetupInfoMap[(*pinItr).GetInstance()] = info;

      // no cache to store
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      "Waveform Name", StringS(waveName),
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionM1D,
      propMgr->GetPropertyName(UTL_DSP_PR_START_LEVEL), amplStartM,
      propMgr->GetPropertyName(UTL_DSP_PR_STOP_LEVEL), amplPeakM/*,
      propMgr->GetPropertyName(UTL_DSP_PR_POINTS), pointsM,
      propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), loopM*/)
  }
  else {
    Region_Timer rt ("AWGMW_PR_PREPARE::applyTriangle site loop", __FILE__, __LINE__, 0);
    typedef EnumS1D<DSP_RESOLUTION> DSPResolutionS1D;

    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // Since all values a xxxM, broadcast per site (if res is also xxxM)
    // use SignalID per site
    UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      DSPResolutionS1D resolutionS1D(resolutionM1D[site]);
      FloatM1D impedanceS1D(impedanceM1D[site]);
      bool isResScalar(resolutionS1D.GetDataConfig() == SV_SCALAR_S);
      bool isImpScalar(impedanceS1D.GetDataConfig() == SV_SCALAR_S);
      double amplStart = amplStartM[site];
      double amplPeak = amplPeakM[site];
      double const offset = startOffsetM[site];
      double const loop = loopM[site];

      CSCMultiWaveRampWave dmdWave(waveName);
      dmdWave.setLoop(loop);
      dmdWave.setStartOffset(offset);

      // handle scalar by site
      if (isResScalar && isImpScalar) {
        bool isResolutionHS(DSP_RESOLUTION_HS == resolutionS1D.GetScalarValue());
        if (isResolutionHS) {
          // perform Impedance correction
          double const impedance(impedanceS1D.GetScalarValue());
          if (impedance != MW_IMPEDANCE_MAX) {
            amplStart *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
            amplPeak  *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
          }
        }

        double slew = (amplPeak - amplStart) / pointsM[site];
#ifdef USE_HF_RAMP_HACK
        if (isResolutionHS)
          slew *= 2;
#endif
        // get signal per pingroup (for this instrument only) for broadcasting
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
        try {
          dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
          if (slew < 0.0) {
            dmdWave.setMin(amplPeak);
            dmdWave.setMax(amplStart);
            dmdWave.setSlewRatePositive((isRamp) ? amplStart - amplPeak : -slew);
            dmdWave.setSlewRateNegative(-slew);
            dmdWave.setStartDirection(CSCMultiWaveRampWave::DIRECTION_NEGATIVE);
          }
          else {
            dmdWave.setMin(amplStart);
            dmdWave.setMax(amplPeak);
            dmdWave.setSlewRatePositive(slew);
            dmdWave.setSlewRateNegative((isRamp) ? amplPeak - amplStart : slew);
            dmdWave.setStartDirection(CSCMultiWaveRampWave::DIRECTION_POSITIVE);
          }
          if (dmdInstrument != NULL)
              dmdInstrument->applyAwg(sigrefID, &dmdWave);
          GainSetupInfo const info(true);
          for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr)
            preparedGainSetupInfoMap[(*pinItr).GetInstance()] = info;

          // no cache to store
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
          "Waveform Name", StringS(waveName),
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), resolutionS1D,
          propMgr->GetPropertyName(UTL_DSP_PR_START_LEVEL), FloatS(amplStart),
          propMgr->GetPropertyName(UTL_DSP_PR_STOP_LEVEL), FloatS(amplPeak)/*,
          propMgr->GetPropertyName(UTL_DSP_PR_POINTS), FloatS(pointsM[site]),
          propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), FloatS(loop)*/)
      }
      else { // not scalar: no broadcast possible
        utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
        utl_IRFloatM1DIter impItr(impedanceM1D, pinItr);
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          bool isResolutionHS(DSP_RESOLUTION_HS == *resItr);
          if (isResolutionHS) {
            // perform Impedance correction
            double const impedance(*impItr);
            if (impedance != MW_IMPEDANCE_MAX) {
              amplStart *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
              amplPeak  *= 1 + MW_IMPEDANCE_AWG_HS / impedance;
            }
          }
          double slew = (amplPeak - amplStart) / pointsM[site];
#ifdef USE_HF_RAMP_HACK
          if (isResolutionHS)
            slew *= 2;
#endif
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            dmdWave.setPath((isResolutionHS) ? CSC::DMD::HIGH_FREQUENCY : CSC::DMD::LOW_FREQUENCY);
            if (slew < 0.0) {
              dmdWave.setMin(amplPeak);
              dmdWave.setMax(amplStart);
              dmdWave.setSlewRatePositive((isRamp) ? amplStart - amplPeak : -slew);
              dmdWave.setSlewRateNegative(-slew);
              dmdWave.setStartDirection(CSCMultiWaveRampWave::DIRECTION_NEGATIVE);
            }
            else {
              dmdWave.setMin(amplStart);
              dmdWave.setMax(amplPeak);
              dmdWave.setSlewRatePositive(slew);
              dmdWave.setSlewRateNegative((isRamp) ? amplPeak - amplStart : slew);
              dmdWave.setStartDirection(CSCMultiWaveRampWave::DIRECTION_POSITIVE);
            }
            if (dmdInstrument != NULL)
                dmdInstrument->applyAwg(sigrefID, &dmdWave);

            GainSetupInfo const info(true);
            preparedGainSetupInfoMap[(*pinItr).GetInstance()] = info;

            // no cache to store
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            "Waveform Name", StringS(waveName),
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
            propMgr->GetPropertyName(UTL_DSP_PR_START_LEVEL), FloatS(amplStart),
            propMgr->GetPropertyName(UTL_DSP_PR_STOP_LEVEL), FloatS(amplPeak)/*,
            propMgr->GetPropertyName(UTL_DSP_PR_POINTS), FloatS(pointsM[site]),
            propMgr->GetPropertyName(UTL_DSP_PR_LOOP_COUNT), FloatS(loop)*/)
        }
      }
    } // active sites restored in ~UTL_DMDSites
  }
}

void AWGMW_PR_START::Write(utl_IPinML const &pins, int const &value)
{
  // no value thus always broadcast write
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  // get signal per pingroup (for this instrument only) for broadcasting
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
  try {
    // disable clocks
    DSPResolutionM1D resolutionM1D;
    if (PRresolution->GetScalar(pins, resolutionM1D)) {
        if (dmdInstrument != NULL) {
            if (DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue())
                dmdInstrument->setAwgLfClock(sigrefID, true);
            else
                dmdInstrument->setAwgHfClock(sigrefID, true);
        }

        if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
          std::unique_lock<std::recursive_mutex> lock(mtx());
          utl_IPinMLIter pinItr;
          for (SiteIter sItr = ActiveSites.Begin(); !sItr.End(); ++sItr)
            for (pinItr = pins.Begin(*sItr); !pinItr.End(); ++pinItr) {
              Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
              if (preparedResources.contains(rsrcItem))
                startedResources += rsrcItem;
            }
        }
    }
    else {
      Region_Timer rt ("AWGMW_PR_START::Write site loop", __FILE__, __LINE__, 0);
      utl_IPinMLIter pinItr;
      utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
      UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          if (dmdInstrument != NULL) {
              if (DSP_RESOLUTION_HR == *resItr)
                  dmdInstrument->setAwgLfClock(sigrefID, true);
              else
                  dmdInstrument->setAwgHfClock(sigrefID, true);
          }
          if (UTL_DRIVER_MANAGER::IsExtendedValidation()) {
            std::unique_lock<std::recursive_mutex> lock(mtx());
            Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
            if (preparedResources.contains(rsrcItem))
              startedResources += rsrcItem;
          }
        }
    }
    delayMgr->Wait(DELAY_CLOCK);
    if (dmdInstrument != NULL) {
        dmdInstrument->armAwg(sigrefID);
        dmdInstrument->startAwg(sigrefID);
    }
  }
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(UTL_DSP_PR_START), UTL_VOID)
}

void AWGMW_PR_STOP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // no value thus always broadcast write
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(AWGMW_DRIVER::GetInstrumentPtr()));
  // get signal per pingroup (for this instrument only) for broadcasting
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, AWGMW_DRIVER::GetHardwareType()));
  try {
      if (dmdInstrument != NULL)
          dmdInstrument->stopAwg(sigrefID);

    // disable clocks
    DSPResolutionM1D resolutionM1D;
    if (PRresolution->GetScalar(pins, resolutionM1D)) {
        if (dmdInstrument != NULL) {
            if (DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue())
                dmdInstrument->setAwgLfClock(sigrefID, false);
            else
                dmdInstrument->setAwgHfClock(sigrefID, false);
        }
    }
    else {
        if (dmdInstrument != NULL) {
            Region_Timer rt ("AWGMW_PR_STOP::Write site loop", __FILE__, __LINE__, 0);
            utl_IPinMLIter pinItr;
            utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
            UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
                // iterate pins for a site
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                    if (DSP_RESOLUTION_HR == *resItr)
                        dmdInstrument->setAwgLfClock(sigrefID, false);
                    else
                        dmdInstrument->setAwgHfClock(sigrefID, false);
                }
        }
    }

    // If cpu step trigger, disable step trigger
    ConnectStateM1D triggerStateStepM1D; // start/step mutually exclusive
    bool isTriggerStateStepScalar(PRtriggerStateStep->GetScalar(pins, triggerStateStepM1D));
    if (isTriggerStateStepScalar) {
      CONNECT_STATE triggerStateStep(triggerStateStepM1D.GetScalarValue());
      if (CONNECT_ON == triggerStateStep)
          if (dmdInstrument != NULL)
              dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
    }
    else {
        if (dmdInstrument != NULL) {
            Region_Timer rt ("AWGMW_PR_STOP::Write site loop", __FILE__, __LINE__, 0);
            utl_IPinMLIter pinItr;
            UTL_DMDSites sites; // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
                // iterate pins for a site
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
                    int inst = (*pinItr).GetInstance();
                    if (CONNECT_ON == PRtriggerStateStep->GetCache(inst)) {
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                        dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
                    }
                }
        }
    }
  }
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(UTL_DSP_PR_STOP), UTL_VOID)
}


void AWGMW_GDT_Instrument::InitializeSpecific()
{
  char const xmlFile[] = "awgmw.xml";

  // Register the GDT panel for the AWGMW
  RegisterPanel(DRIVER_NAME, AWGMW_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_AWGMW_Link1", xmlFile, DRIVER_NAME, GetHardwareType()));

  // Load the valid AWGMW enumerations for connect mode.
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 0, "DSP_MODE_SE", DSP_MODE_SE);
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 2, "DSP_MODE_SE_REMOTE", DSP_MODE_SE_REMOTE);
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 3, "DSP_MODE_DIFF_REMOTE", DSP_MODE_DIFF_REMOTE);

  // Load the valid AWGMW enumerations for offset mode.
  LoadEnum(DSP_GDT_PR_OFFSET_MODE, 0, "DSP_OFFSET_GROUND", DSP_OFFSET_GROUND);
  LoadEnum(DSP_GDT_PR_OFFSET_MODE, 1, "DSP_OFFSET_DUT", DSP_OFFSET_DUT);
  LoadEnum(DSP_GDT_PR_OFFSET_MODE, 2, "DSP_OFFSET_DUT_REF", DSP_OFFSET_DUT_REF);
  LoadEnum(DSP_GDT_PR_OFFSET_MODE, 3, "DSP_OFFSET_INTERNAL", DSP_OFFSET_INTERNAL);

  // Load the valid AWGMW enumerations for clock source.
  LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 0, "DSP_CLOCK_INTERNAL", DSP_CLOCK_INTERNAL);

  // Load the valid AWGMW enumerations for clock reference.
  LoadEnum(DSP_GDT_PR_CLOCK_REFERENCE, 0, "DSP_CLOCK_REF_AUTO", DSP_CLOCK_REF_AUTO);
  LoadEnum(DSP_GDT_PR_CLOCK_REFERENCE, 1, "DSP_CLOCK_REF_DDS1", DSP_CLOCK_REF_DDS1);
  LoadEnum(DSP_GDT_PR_CLOCK_REFERENCE, 2, "DSP_CLOCK_REF_DDS2", DSP_CLOCK_REF_DDS2);

  // Load the valid AWGMW enumerations for start trigger.
  LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 0, "CONNECT_ON", CONNECT_ON);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 1, "CONNECT_OFF", CONNECT_OFF);

  // Load the valid AWGMW enumerations for step trigger.
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 0, "CONNECT_ON", CONNECT_ON);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 1, "CONNECT_OFF", CONNECT_OFF);

  // Load the valid AWGMW enumerations for start trigger event.
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 0, "DSP_TRIGGER_HIGH", DSP_TRIGGER_HIGH);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 1, "DSP_TRIGGER_LOW", DSP_TRIGGER_LOW);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 2, "DSP_TRIGGER_RISING", DSP_TRIGGER_RISING);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 3, "DSP_TRIGGER_FALLING", DSP_TRIGGER_FALLING);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 4, "DSP_TRIGGER_ANY_EDGE", DSP_TRIGGER_ANY_EDGE);

  // Load the valid AWGMW enumerations for step trigger event.
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_EVENT, 0, "DSP_TRIGGER_RISING", DSP_TRIGGER_RISING);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_EVENT, 1, "DSP_TRIGGER_FALLING", DSP_TRIGGER_FALLING);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_EVENT, 2, "DSP_TRIGGER_ANY_EDGE", DSP_TRIGGER_ANY_EDGE);

  // Load the valid AWGMW enumerations for start trigger source.
  LoadEnum(DSP_GDT_PR_TRIGGER_START_SOURCE, 0, "DSP_TRIGGER_SYNCBUS", DSP_TRIGGER_SYNCBUS);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_SOURCE, 1, "DSP_TRIGGER_DUT", DSP_TRIGGER_DUT);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_SOURCE, 2, "", DSP_TRIGGER_INTERNAL);

  // Load the valid AWGMW enumerations for step trigger source.
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_SOURCE, 0, "DSP_TRIGGER_SYNCBUS", DSP_TRIGGER_SYNCBUS);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_SOURCE, 1, "DSP_TRIGGER_DUT", DSP_TRIGGER_DUT);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_SOURCE, 2, "", DSP_TRIGGER_INTERNAL);

  // Load the valid AWGMW enumerations for resolution.
  LoadEnum(DSP_GDT_PR_RESOLUTION, 0, "DSP_RESOLUTION_HR", DSP_RESOLUTION_HR);
  LoadEnum(DSP_GDT_PR_RESOLUTION, 1, "DSP_RESOLUTION_HS", DSP_RESOLUTION_HS);

  // Load the valid AWGMW enumerations for waveform type.
  LoadEnum(DSP_GDT_PR_WAVEFORM_TYPE, 0, "Real Arbitrary Waveform", UTL_REAL);
  LoadEnum(DSP_GDT_PR_WAVEFORM_TYPE, 1, "Complex Arbitrary Waveform", UTL_COMPLEX);

  // Load the valid AWGMW enumerations for filter.
  LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 0, "DSP_FILTER_BYPASS", DSP_FILTER_BYPASS);
  LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 1, "DSP_FILTER_LOW_PASS", DSP_FILTER_LOW_PASS);

  // Load the valid AWGMW enumerations for band reject filter.
  LoadEnum(DSP_GDT_PR_WAVEFORM_BAND_REJECT, 0, "DSP_FILTER_BYPASS", DSP_FILTER_BYPASS);
  LoadEnum(DSP_GDT_PR_WAVEFORM_BAND_REJECT, 1, "DSP_FILTER_BAND_REJECT", DSP_FILTER_BAND_REJECT);

  // Load the valid AWGMW enumerations for DZ mode.
  LoadEnum(DSP_GDT_PR_CONNECT_DZ, 0, "DSP_DZ_LOCAL", DSP_DZ_LOCAL);
  LoadEnum(DSP_GDT_PR_CONNECT_DZ, 1, "DSP_DZ_REMOTE", DSP_DZ_REMOTE);

  // Load the valid AWGMW enumerations for Loopback mode.
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, 0, "DSP_MODE_SE", DSP_MODE_SE);
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);
}
