///////////////////////////////////////////////////////
// Digitizer physical driver for MULTIWAVE on Diamond
///////////////////////////////////////////////////////

//#define DIGMW_DEBUG
// To analyse test time of multihtreaded captured
//#define DIGMW_DEBUG_TIME
// To dump captured waveforms to awt files for debug purpose:
//setenv MW_DEBUG_CAPTURE

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include "DMD_Multiwave.h" // including UTLDMDHelpers.h
#include "digmw.h"
#include "CSCMultiWaveType.h"
#include "CSCMultiWaveTypeClock.h"
#include "CSCMultiWaveTypeDDS.h"
#include "CSCMultiWaveTypeMemory.h"
#include "CSCMultiWaveTypeMux.h"
#include "DspWaveform.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"
#include "Profiler/Region_Timer.hxx"

#ifdef DIGMW_DEBUG
#include <iterator>
#endif
#ifdef DIGMW_DEBUG_TIME
#include "cosmlib/numeric/EngValue.h"
#endif
// SPR152656 : prepare uses serializer because it is slightly faster than existing code on 1 site but pte is a lot better
// original and serializer USE_SERIALIZER code in digmw.cpp@@/main/UTL_integration/U1709_integration/dlam_U1709_152656/19 and earlier
// dspDigmwEUT/HUT: 2 sites case: serializer is faster than nofault and broadcast (per pin loop case not tested) >3us
// mwPte: 1,4,8 sites cases: same or better 1 site; 4 sites pte 55->93
// serializer no promote has better pte than with promote
// SER_COMBINE improves 1 site test time compare to 3 serializers

// CentOS7, proto1, OLD CODE=U1709.SJ30170712
// UT           dspDigmwEUT dspDigmwHUT dspDigmwSyncMHUT dspDigmwSyncSHUT   MWFUT  MultiwaveVUT
// OLD CODE     1.09s,1.20s    2.80s         0.04s             0.02s      711.14ms   69.08s
// SERIALIZER   0.62s,0.58s    2.75s         0.04s             0.02s      598.76ms   68.65s
// SER_COMBINE  0.61s,0.58s    2.74s         0.04s             0.02s      597.54ms   68.21s
#define SER_COMBINE

using namespace LTXC;

namespace {
  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DELAY_MANAGER *delayMgr = NULL;
  UTL_WAVEFORM_MANAGER *waveformMgr = NULL;
  UTL_RESOURCE_DSP_DESCRIPTOR *rsrc = NULL;

  char const DRIVER_NAME[] = "digmw";
  char const TYPE_NAME[] = "MULTIWAVE";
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

  UTL_DSP_PR DSP_PR_LOCAL(static_cast<UTL_DSP_PR>(0));

  // Connect
  class DIGMW_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DIGMW_PR_CONNECT_SETUP(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  typedef UTL_MW_PR_ENUM_MUX_PM1D<DSP_CONNECT_DZ_MODE> DIGMW_PR_CONNECT_DZ;
  typedef UTL_MW_PR_RESOLUTION DIGMW_PR_RESOLUTION;
  typedef UTL_MW_PR_FLOAT_MUX_PM1D DIGMW_PR_DUT_IMPEDANCE;

  UTL_MW_PR_CONNECT_STATE *PRconnectStateDut = 0;
  UTL_MW_PR_CONNECT_STATE *PRconnectStateLb = 0;
  UTL_MW_PR_CONNECT_MODE *PRconnectModeDut = 0;
  UTL_MW_PR_CONNECT_MODE *PRconnectModeLb = 0;
  DIGMW_PR_CONNECT_DZ *PRconnectDZ = 0;
  DIGMW_PR_RESOLUTION *PRresolution = 0;
  DIGMW_PR_DUT_IMPEDANCE *PRimpedance = 0;

  // Setting

  // sample clock
  class DIGMW_PR_SAMPLE_CLOCK_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DIGMW_PR_SAMPLE_CLOCK_SETUP(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };
  UTL_MW_PR_CLOCK_SOURCE *PRsampleClockSrc = 0;
  UTL_MW_PR_CLOCK_REF *PRsampleClockRef = 0;
  UTL_PROPERTY_FLOAT_MUX_PM1D *PRoutputClockFreq = 0; // this is the sample clock frequency
  UTL_PROPERTY_FLOAT_MUX_PM1D *PRclockRefFreq = 0; // this is the sample clock reference frequency
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *PRdividerValue = 0;
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *PRdecimationRatio = 0;
  UTL_PROPERTY_FLOAT_MUX_PM1D *PRdigitalFilter = 0;

  // Trigger
  class DIGMW_PR_TRIGGER_CONNECT : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DIGMW_PR_TRIGGER_CONNECT(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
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
  class DIGMW_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    DIGMW_PR_INITIALIZE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {}

    void Write(utl_IPinML const &pins, int const &value);
  };

  class DIGMW_PR_CLEAR_INSTRUMENT_PTR: public UTL_PROPERTY_INT_PINML
  {
  public:
    DIGMW_PR_CLEAR_INSTRUMENT_PTR (UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    void Write (const utl_IPinML& pins, const int& value)
    {
      DIGMW_DRIVER::ClearInstrumentPtr();
    }
  };

  class DIGMW_PR_WAIT: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    DIGMW_PR_WAIT(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
      UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false)
    {}

    void Read(utl_IPinML const &pins, BoolM1D &value);
  };

  UTL_MW_PR_TIMEOUT *PRtimeout = 0;
  UTL_PROPERTY_FLOAT_PM1D *PRinvalidMeasValue = 0;
  UTL_PROPERTY_BOOL_MUX_PM1D *PRmeasInvertFlag = 0;
  double const MW_TIMEOUT_MIN = 0.0; // DMD cannot support 0 (INF), DMD auto set to 1ms
  double const MW_TIMEOUT_MAX = 120.0; // no max, comply with dighsb
  double const MW_TIMEOUT_DEF = 1.0; // default 1s in UTL
  double const MW_INVALID_MEAS_VALUE_DEF = UTL_FAIL_VALUE;
  bool const MW_MEASURE_INVERT_FLAG_DEF = false;

  // Waveform
  class DIGMW_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DIGMW_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    void Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value);
  };

  class MeasSetting {
  public:
#ifdef DIGMW_DEBUG
    friend std::ostream &operator<<(std::ostream &out, MeasSetting const &self);
#endif

    MeasSetting(std::string const &name) : wave(0), dmdInstrument(0) {
#ifdef DIGMW_DEBUG
      std::cout << " MeasSetting::MeasSetting arbi_name=" << name << std::endl;
#endif
      wave = new CSCMultiWaveArbitraryWave(name);
      wave->setDspWaveform(NULL);
      dmdInstrument = static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr());
    }
    ~MeasSetting() noexcept(false) {
#ifdef DIGMW_DEBUG
      std::cout << " MeasSetting::~MeasSetting\n" << *this << std::endl;
#endif
      for (WaveSignalList::iterator wtr(waveSignals.begin()), wEnd(waveSignals.end()); wtr != wEnd; ++wtr) {
        try {
          UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // store current active sites state
          int nsites(-1);
          for (WaveSignal::DmdSiteList::iterator str(wtr->dmdSites.begin()), sEnd(wtr->dmdSites.end()); str != sEnd; ++str) {
            int dmdSite(*str);
            sites.setSiteBit(dmdSite);
            if (nsites < dmdSite)
              nsites = dmdSite + 1;
          }
#ifdef DIGMW_DEBUG
          std::cout << (*wtr) << ", nsites=" << nsites;
#endif
          sites.apply(nsites);
          if (dmdInstrument != NULL)
              dmdInstrument->memory()->removeWaveform(wtr->sigrefID, wave);
#ifdef DIGMW_DEBUG
          std::cout << ": removed" << std::endl;
#endif
          // do not delete wtr->wave->getDspWaveform() or sigv, already deleted?
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          "Waveform Name", StringS(wave->getName().c_str()))
      }
      waveSignals.clear();
      if (wave->getDspWaveform()) {
        delete wave->getDspWaveform();
        wave->setDspWaveform(NULL);
      }
      delete wave;
    }

    CSCMultiWaveArbitraryWave *getWave() { return wave; }
    void addSignal(CSC::DMD::CSCSignalPath path, csc::SignalID sigrefID, SITE site = ACTIVE_SITES) {
      waveSignals.push_back(WaveSignal(path, sigrefID, site));
#ifdef DIGMW_DEBUG
      std::cout << " MeasSetting::addSignal(path=" << path << ", site=";
      if (ACTIVE_SITES == site)
        std::cout << "ACTIVE_SITES";
      else
        std::cout << "SITE_" << site;
      std::cout << ", sigrefID=0x" << std::hex << sigrefID << std::dec << ")\n" << *this << std::endl;
#endif
    }
    // must be within a try/catch block in caller
    void armWaveSignals() const {
#ifdef DIGMW_DEBUG
      std::cout << " MeasSetting::armWaveSignals" << std::endl;
#endif
      for (WaveSignalList::const_iterator str(waveSignals.begin()), sEnd(waveSignals.end()); str != sEnd; ++str) {
        UTL_DMDSites *sites(0);
        bool isSingleSite(str->dmdSites.size() == 1);
        if (isSingleSite) {
          sites = new UTL_DMDSites(); // store current active sites state
          sites->setSite(str->dmdSites.back());
        }
        // else use current active sites
#ifdef DIGMW_DEBUG
        std::cout << "  armAcp " << (*str) << std::endl;
#endif
        if (dmdInstrument != NULL)
            dmdInstrument->armAcp(str->sigrefID, wave);
        if (isSingleSite)
          delete sites; // restore original active sites state
      }
    }

  private:
    CSCMultiWaveType *dmdInstrument;
    CSCMultiWaveArbitraryWave *wave; // use ptr to avoid dtor issues and many ctor/dtor call

    struct WaveSignal {
#ifdef DIGMW_DEBUG
      friend std::ostream &operator<<(std::ostream &out, WaveSignal const &self) {
        out << "WaveSignal { path=" << self.path << ", dmdSites=";
        if (self.dmdSites.size() > 1)
          out << "ACTIVE_SITES=";
        std::copy(self.dmdSites.begin(), self.dmdSites.end(), std::ostream_iterator<WaveSignal::DmdSiteList::value_type>(out, ","));
        out << " sigrefID=0x" << std::hex << self.sigrefID << std::dec << "}";
        return out;
      }
#endif
      CSC::DMD::CSCSignalPath path;
      csc::SignalID sigrefID;
      typedef std::list<int> DmdSiteList;
      DmdSiteList dmdSites;
      WaveSignal(CSC::DMD::CSCSignalPath path, csc::SignalID sigrefID, SITE site) : path(path), sigrefID(sigrefID) {
        if (ACTIVE_SITES != site) // single site
          dmdSites.push_back(UTL_DMDSites::getDMDSite(site));
        else // multiple active sites
          for (SiteIter usite(ActiveSites.Begin()); !usite.End() ; ++usite)
            dmdSites.push_back(UTL_DMDSites::getDMDSite(*usite));
      }
    };
    typedef std::list<WaveSignal> WaveSignalList;
    WaveSignalList waveSignals;
  };
  typedef std::map<UTL_DSP_WAVEFORM const *const, MeasSetting *> MeasWaveformMap;
  MeasWaveformMap measWaveforms;
#ifdef DIGMW_DEBUG
  std::ostream &operator<<(std::ostream &out, MeasSetting const &self) {
    out << " MeasSetting { waveName" << self.wave->getName() << "waveSignals { ";
    std::copy(self.waveSignals.begin(), self.waveSignals.end(), std::ostream_iterator<MeasSetting::WaveSignalList::value_type>(out, ","));
    out << "}}";
    return out;
  }
  std::ostream &operator<<(std::ostream &out, MeasWaveformMap &self) {
    out << " MeasWaveformMap size=" << self.size();
    for (MeasWaveformMap::iterator wtr(self.begin()), wEnd(self.end()); wtr != wEnd; ++wtr)
      out << "\n  [UTL_DSP_WAVEFORM " << std::hex << wtr->first << std::dec << "{name=" << wtr->first->GetName() << ",pins=" << wtr->first->GetPins() << ",spins=" << wtr->first->GetSelectedPins() << "}]=" << *(wtr->second);
    return out << std::endl;
  }
#endif

  // erase passed in waveform and all unselected waveforms
  // if passed in waveform is null, erase all waveforms
  void eraseMeasWaveform(UTL_DSP_WAVEFORM const *waveform) {
#ifdef DIGMW_DEBUG
    std::cout << "eraseMeasWaveform UTL_DSP_WAVEFORM " << std::hex << waveform << std::dec;
    if (waveform)
      std::cout << "{name=" << waveform->GetName() << ",pins=" << waveform->GetPins() << ",spins=" << waveform->GetSelectedPins() << "}";
    std::cout << "\nb4 " << measWaveforms;
#endif
    if (!waveform) {
      for (MeasWaveformMap::iterator wtr(measWaveforms.begin()), wEnd(measWaveforms.end()); wtr != wEnd; ++wtr)
        delete wtr->second;
      measWaveforms.clear();
    }
    else {
      MeasWaveformMap::iterator wtr(measWaveforms.begin()), wEnd(measWaveforms.end());
      while (wtr != wEnd) {
        if (wtr->first == waveform || !waveformMgr->IsSelected(wtr->first)) {
          delete wtr->second;
          MeasWaveformMap::iterator wtrl(wtr);
          ++wtr;
          measWaveforms.erase(wtrl);
        }
        else
          ++wtr;
      }
    }
#ifdef DIGMW_DEBUG
    std::cout << "after " << measWaveforms;
#endif
  }

  class DIGMW_PR_WAVEFORM : public UTL_PROPERTY_STRUCT
  {
  public:
    DIGMW_PR_WAVEFORM(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT(propertyId, usageFlags)
    {}

    void Write(UTL_GENERIC_STRUCT const &value);
  };

  // Structure retained between read and subsequent data collection
  UTL_DSP_WAVEFORM_READ_STRUCT const *waveformDataReadSettings = 0;
  class DIGMW_PR_WAVEFORM_READ : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DIGMW_PR_WAVEFORM_READ(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    bool Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const;
    bool Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const;
    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) {
      waveformDataReadSettings = &static_cast<UTL_DSP_WAVEFORM_READ_STRUCT const &>(value);
    }
  };
  class DIGMW_PR_WAVEFORM_DATA : public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    DIGMW_PR_WAVEFORM_DATA(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags)
    {}

    void Read(utl_IPinML const &pins, FloatM2D &value);
  };

  UTL_MW_PR_FLOAT_PM1D_IF *PRsampleRate = 0;
  UTL_MW_PR_FILTER_TYPE *PRfilterBandReject = 0;
  UTL_MW_PR_FILTER_TYPE *PRfilterType = 0;
  UTL_MW_PR_FLOAT_PM1D_IF *PRfilterFreq = 0;
  UTL_MW_PR_FLOAT_PM1D_IF *PRrange = 0;

  // These should be in $DMD, no idrivers
  double const MW_IMPEDANCE_50_OHM = 50.0;
  double const MW_IMPEDANCE_100_OHM = 100.0;
  double const MW_IMPEDANCE_MIN = 0.0;
  double const MW_IMPEDANCE_MAX = DBL_MAX;
  double const MW_IMPEDANCE_DEF = MW_IMPEDANCE_50_OHM;
  double const MW_SAMPLE_RATE_HR_MIN = 48e3;
  double const MW_SAMPLE_RATE_HR_MAX = 2.5e6;
  double const MW_SAMPLE_RATE_HS_MIN = 1e6;
  double const MW_SAMPLE_RATE_HS_MAX = 130e6;
  double const MW_SAMPLE_RATE_DEF = 0.0;
  double const SAMPLE_RATE_TO_BANDWIDTH_RATIO_PARTIALLY = 2.5e6 / 562.5e3; // 2.5 MHz (sample rate) / 562.5 KHz (partially filtered bandwidth)
  double const SAMPLE_RATE_TO_BANDWIDTH_RATIO_FULLY = 2.5e6 / 1e6; // 2.5 MHz (sample rate) / 1 MHz (fully filtered bandwidth)
  double const MW_FILTER_HR_MIN = 0.0;
  double const MW_FILTER_HR_MAX = 250e3;
  double const MW_FILTER_HS_MIN = 0.0;
  double const MW_FILTER_HS_MAX = 50e6;
  double const MW_FILTER_DEF = DBL_MAX;
  double const MW_RANGE_HR_MIN = -10.0;
  double const MW_RANGE_HR_MAX = 10.0;
  double const MW_RANGE_HS_MIN = -3.3;
  double const MW_RANGE_HS_MAX = 3.3;
  double const MW_RANGE_DEF = MW_RANGE_HS_MAX;
  // delays: delays below WR duration (2us?) are not taken into account
  double const DELAY_REED_CLOSE = 300e-6;
  double const DELAY_REED_OPEN  =  50e-6;
  double const DELAY_PMOS_CLOSE = 500e-6;
  double const DELAY_PMOS_OPEN  = 200e-6;
  double const DELAY_DDS = 2.5e-6;
  double const DELAY_CLOCK = 300e-6;

  // Execution
  /**
   * DIGMW_PR_PREPARE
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
  class DIGMW_PR_PREPARE: public UTL_PROPERTY_INT_PINML
  {
  public:
    DIGMW_PR_PREPARE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, UTL_PROPERTY_UNSIGNED_MUX_PM1D *prOsr);

    bool Validate(utl_IPinML const &pins, int const &value) const;

    void Write(utl_IPinML const &pins, int const &value);

  private:
    enum CRITERIA_ID_RES {
      CRITERIA_ID_RES_HS,
    };
    UTL_SERIALIZE_CRITERIA criteriaResHS;
#ifdef SER_COMBINE
    enum CRITERIA_ID {
      CRITERIA_ID_RESOLUTION,
      CRITERIA_ID_SAMPLE_CLOCK_REF,
      CRITERIA_ID_SAMPLE_RATE,
      CRITERIA_ID_FILTER_FREQUENCY,
      CRITERIA_ID_OSR,
      CRITERIA_ID_RANGE_CACHE,
      CRITERIA_ID_RANGE,
      CRITERIA_ID_CONNECT_MODE_DUT,
      CRITERIA_ID_CONNECT_MODE_LB,
      CRITERIA_ID_POINTS,
      CRITERIA_ID_AVERAGE,
    };
    UTL_SERIALIZE_CRITERIA criteria;
#else
    enum CRITERIA_ID_RATE_FILTER {
      CRITERIA_ID_RATE_FILTER_RESOLUTION,
      CRITERIA_ID_RATE_FILTER_SAMPLE_CLOCK_REF,
      CRITERIA_ID_RATE_FILTER_SAMPLE_RATE,
      CRITERIA_ID_RATE_FILTER_FREQUENCY,
      CRITERIA_ID_RATE_FILTER_OSR,
    };
    UTL_SERIALIZE_CRITERIA criteriaRateFilter;

    enum CRITERIA_ID_RANGE {
      CRITERIA_ID_RANGE_RESOLUTION,
      CRITERIA_ID_RANGE_RANGE,
      CRITERIA_ID_RANGE_CONNECT_MODE_DUT,
      CRITERIA_ID_RANGE_CONNECT_MODE_LB,
    };
    UTL_SERIALIZE_CRITERIA criteriaRange;

    enum CRITERIA_ID_WF {
      CRITERIA_ID_WF_RESOLUTION,
      CRITERIA_ID_WF_POINTS,
      CRITERIA_ID_WF_AVERAGE,
    };
    UTL_SERIALIZE_CRITERIA criteriaWf;
#endif
    double delay;
    UTL_PROPERTY_UNSIGNED_MUX_PM1D *prOsr;

    bool validatePoints(utl_IPinML const &pins, UTL_DSP_WAVEFORM const *const waveform) const;

#ifndef SER_COMBINE
    void writeSampleRateAndFilter(
      utl_IPinML const &pins,
      FloatM const &sampleRateM,
      DSPFilterTypeS const &filterType,
      DSPFilterTypeS const &bandReject,
      FloatM const &filterFreqM);
#endif
    // convert Filter frequency from UTL to DMD HW value
    double convertFilter(bool isHR, double filter) const {
      return (isHR) ? ((filter <= 1.0e3) ? 1.0e3 : (filter <=  25e3) ?  25e3 :
                       (filter <= 100e3) ? 100e3 : (filter <= 250e3) ? 250e3 : MW_FILTER_DEF) :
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
      return (filter <=  25e3) ? CSC::DMD::F_25_KHZ :
             (filter <= 100e3) ? CSC::DMD::F_100_KHZ :
             (filter <= MW_FILTER_HR_MAX) ? CSC::DMD::F_250_KHZ : CSC::DMD::BYPASS;
    }
    // get filter mode and filter cutoff frequency from filter type/frequency and sample rate
    CSC::DMD::CSCFilterTypeSettings convertFilterMode(
      DSPFilterTypeS filterType,
      double filter,
      double sampleRate,
      bool isResolutionHR,
      double &digitalFilter)
    {
      digitalFilter = PRdigitalFilter->GetInitValue();
      CSC::DMD::CSCFilterTypeSettings filterMode(CSC::DMD::FULLY_FILTERED);
      if (isResolutionHR) {
        if (filterType == DSP_FILTER_LOW_PASS) {
          digitalFilter = sampleRate / SAMPLE_RATE_TO_BANDWIDTH_RATIO_PARTIALLY;
          if (filter <= digitalFilter)
            filterMode =  CSC::DMD::PARTIAL_FILTERED;
        }
        if (filterMode == CSC::DMD::FULLY_FILTERED)
          digitalFilter = sampleRate / SAMPLE_RATE_TO_BANDWIDTH_RATIO_FULLY;
      }
      return filterMode;
    }

#ifndef SER_COMBINE
    void writeRange(utl_IPinML const &pins, FloatM const &rangeM);
#endif
    // convert range from UTL to DMD HW range
    double convertRange(bool isHR, double range) const {
      if (range < 0.0)
        range = -range;
      return (isHR) ?
        ((range <= 1.25) ? 1.25 : (range <= 2.5) ? 2.5 : (range <= 5.0) ? 5.0 : 10.0) :
        ((range <= 0.5) ? 0.5 : (range <=  1.0) ?  1.0 : 3.33);
    }
  };

  class DIGMW_PR_START: public UTL_PROPERTY_INT_PINML
  {
  public:
    DIGMW_PR_START(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
    {}

    void Write(utl_IPinML const &pins, int const &value);
  };

  class DIGMW_PR_STOP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    DIGMW_PR_STOP(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
      UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {}

    void Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value);
  };

  // Class used to create the DIGMW GDT panels and enumerations.
  class DIGMW_GDT_Instrument: public DSP_GDT_Instrument
  {
  public:
    DIGMW_GDT_Instrument(int hw_type) : DSP_GDT_Instrument(hw_type) {}

    void InitializeSpecific();

  private:
    enum DIGMW_GDT_PANEL { DIGMW_GDT_PANEL_MAIN };
  };
}

int DIGMW_DRIVER::hwType = 0;
CSCInstrumentType *DIGMW_DRIVER::dmdInstrument = 0;

// DIGMW_DRIVER class
// driver name is the unique driver directory name
DIGMW_DRIVER::DIGMW_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "dsp", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType = RegisterHardwareType(UTL_DMD_HWTYPE_DIGMW);
}

void DIGMW_DRIVER::Initialize(UTL_DRIVER_MODE mode )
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
    rsrc = new UTL_RESOURCE_DIGMW_DESCRIPTOR(UTL_DMD_HWTYPE_DIGMW, NUM_CHANNELS_PER_BOARD, NUM_RESOURCES_PER_CHANNEL, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin );
    rsrc->SetMaxSite(256);
    boardInfo.HardwareType = hwType;
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrc->AddHardwareType(hwType, boardInfo);

    std::vector< std::string > digPrefixes;
    digPrefixes.push_back( "DIG" );
    rsrc->SetPrefixes( digPrefixes );

    std::vector< std::string > digSuffixes;
    digSuffixes.push_back( "P" );
    digSuffixes.push_back( "N" );
    rsrc->SetSuffixes( digSuffixes );

    RegisterResource(rsrc);
  }

  waveformMgr = UTL_WAVEFORM_MANAGER::GetDSPInstance();
  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_DIGMW);

  // Register properties here.
  // local caches
  UTL_PROPERTY_UNSIGNED_MUX_PM1D *prOsr(new UTL_PROPERTY_UNSIGNED_MUX_PM1D(DSP_PR_LOCAL, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, DEFAULT_OSR, 2));

  // Connect
  // resolution must be preset/set prior to connect
  RegisterProperty(PRconnectModeDut = new UTL_MW_PR_CONNECT_MODE(UTL_DSP_PR_CONNECT_MODE_DUT, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_MODE_SE, 2, {DSP_MODE_SE, DSP_MODE_DIFF}));
  RegisterProperty(PRconnectModeLb = new UTL_MW_PR_CONNECT_MODE(UTL_DSP_PR_CONNECT_MODE_LOOPBACK, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_MODE_SE, 2, {DSP_MODE_SE, DSP_MODE_DIFF}));
  RegisterProperty(PRconnectStateDut = new UTL_MW_PR_CONNECT_STATE(UTL_DSP_PR_CONNECT_STATE_DUT, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, indexerDef, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(PRconnectStateLb = new UTL_MW_PR_CONNECT_STATE(UTL_DSP_PR_CONNECT_STATE_LOOPBACK, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, CONNECT_OFF, indexerDef, {CONNECT_OFF, CONNECT_ON}));
  RegisterProperty(PRconnectDZ = new DIGMW_PR_CONNECT_DZ(UTL_DSP_PR_CONNECT_DZ, UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket, DSP_DZ_LOCAL, 2, {DSP_DZ_LOCAL, DSP_DZ_REMOTE}));
  RegisterProperty(PRresolution = new DIGMW_PR_RESOLUTION(UTL_DSP_PR_RESOLUTION, UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket, DSP_RESOLUTION_HS, 2, {DSP_RESOLUTION_HR, DSP_RESOLUTION_HS}));
  RegisterProperty(PRimpedance = new DIGMW_PR_DUT_IMPEDANCE(UTL_DSP_PR_DUT_IMPEDANCE, UTL_PROPERTY_WITHOUT_READ, maxResourcesPerBucket, MW_IMPEDANCE_MIN, MW_IMPEDANCE_MAX, MW_IMPEDANCE_DEF, 2));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_CONFIG>(UTL_DSP_PR_CONFIGURATION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_CONFIG_DIRECT));
  RegisterProperty(new DIGMW_PR_CONNECT_SETUP(UTL_DSP_PR_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));

  // offset/gain
  // resolution must be preset/set prior to set offset mode
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_OFFSET_MODE>(UTL_DSP_PR_OFFSET_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_OFFSET_GROUND, indexerDef, {DSP_OFFSET_GROUND}));

  // sample clock
  RegisterProperty(PRsampleClockSrc = new UTL_MW_PR_CLOCK_SOURCE(UTL_DSP_PR_SAMPLE_CLOCK_SOURCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_CACHE), 0, DSP_CLOCK_INTERNAL, indexerDef, {DSP_CLOCK_INTERNAL}));
  RegisterProperty(PRsampleClockRef = new UTL_MW_PR_CLOCK_REF(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_CLOCK_REF_AUTO, 2, {DSP_CLOCK_REF_AUTO, DSP_CLOCK_REF_DDS1, DSP_CLOCK_REF_DDS2}));
  PRoutputClockFreq = new UTL_PROPERTY_FLOAT_MUX_PM1D(UTL_DSP_PR_OUTPUT_CLOCK_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 0.0, 2);
  RegisterProperty(new DIGMW_PR_SAMPLE_CLOCK_SETUP(UTL_DSP_PR_SAMPLE_CLOCK, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(PRclockRefFreq = new UTL_PROPERTY_FLOAT_MUX_PM1D(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 0.0, 8));
  RegisterProperty(PRdividerValue = new UTL_PROPERTY_UNSIGNED_MUX_PM1D(UTL_DSP_PR_DIVIDER_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, 1, 2));
  RegisterProperty(PRdecimationRatio = new UTL_PROPERTY_UNSIGNED_MUX_PM1D(UTL_DSP_PR_DECIMATION_RATIO, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, DEFAULT_OSR, 2));
  RegisterProperty(PRdigitalFilter = new UTL_PROPERTY_FLOAT_MUX_PM1D(UTL_DSP_PR_DIGITAL_FILTER, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, MW_FILTER_DEF, 2));

  // No Interpolation

  // Conversion

  // Sampling
  RegisterProperty(new UTL_PROPERTY_BOOL_PM1D(UTL_DSP_PR_LOW_PRECISION_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, false));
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
  RegisterProperty(new DIGMW_PR_TRIGGER_CONNECT(UTL_DSP_PR_TRIGGER_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_TRIGGER_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0, 0.0));

  // Miscellaneous
  RegisterProperty(new DIGMW_PR_INITIALIZE(UTL_DSP_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new DIGMW_PR_CLEAR_INSTRUMENT_PTR(UTL_DSP_PR_CLEAR_INSTRUMENT_PTR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(PRtimeout = new UTL_MW_PR_TIMEOUT(UTL_DSP_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, MW_TIMEOUT_MIN, MW_TIMEOUT_MAX, MW_TIMEOUT_DEF));
  RegisterProperty(new DIGMW_PR_WAIT(UTL_DSP_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), 0));
  RegisterProperty(PRinvalidMeasValue = new UTL_PROPERTY_FLOAT_PM1D(UTL_DSP_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, MW_INVALID_MEAS_VALUE_DEF));
  RegisterProperty(PRmeasInvertFlag = new UTL_PROPERTY_BOOL_MUX_PM1D(UTL_DSP_PR_MEASURE_INVERT_FLAG_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, MW_MEASURE_INVERT_FLAG_DEF, 2));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<DSP_FUNCTION>(UTL_DSP_PR_FUNCTION, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE), 0, DSP_FUNCTION_AC, indexerDef, {DSP_FUNCTION_AC, DSP_FUNCTION_DC}));

  // Waveform
  RegisterProperty(PRsampleRate = new UTL_MW_PR_FLOAT_PM1D_IF(UTL_DSP_PR_SAMPLE_RATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_SAMPLE_RATE_HR_MIN, MW_SAMPLE_RATE_HR_MAX, MW_SAMPLE_RATE_HS_MIN, MW_SAMPLE_RATE_HS_MAX, MW_SAMPLE_RATE_DEF, 2, PRresolution));
  RegisterProperty(PRfilterBandReject = new UTL_MW_PR_FILTER_TYPE(UTL_DSP_PR_BAND_REJECT_FILTER, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_FILTER_BYPASS, 2, {DSP_FILTER_BYPASS, DSP_FILTER_BAND_REJECT}));
  RegisterProperty(PRfilterType = new UTL_MW_PR_FILTER_TYPE(UTL_DSP_PR_FILTER, UTL_PROPERTY_CACHE_ONLY, maxResourcesPerBucket, DSP_FILTER_BYPASS, 2, {DSP_FILTER_BYPASS, DSP_FILTER_LOW_PASS, /* follows noop types */DSP_FILTER_BANDPASS, DSP_FILTER_NOISE}));
  RegisterProperty(PRfilterFreq = new UTL_MW_PR_FLOAT_PM1D_IF(UTL_DSP_PR_FILTER_FREQUENCY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_FILTER_HR_MIN, MW_FILTER_DEF, MW_FILTER_HS_MIN, MW_FILTER_DEF, MW_FILTER_DEF, 2, PRresolution));
  RegisterProperty(PRrange = new UTL_MW_PR_FLOAT_PM1D_IF(UTL_DSP_PR_RANGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket, MW_RANGE_HR_MIN, MW_RANGE_HR_MAX, MW_RANGE_HS_MIN, MW_RANGE_HS_MAX, MW_RANGE_DEF, 2, PRresolution));
  RegisterProperty(new DIGMW_PR_WAVEFORM_SETUP_READ(UTL_DSP_PR_WAVEFORM_SETUP_READ, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new DIGMW_PR_WAVEFORM(UTL_DSP_PR_WAVEFORM, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new DIGMW_PR_WAVEFORM_READ(UTL_DSP_PR_WAVEFORM_READ, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new DIGMW_PR_WAVEFORM_DATA(UTL_DSP_PR_WAVEFORM_DATA, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));

  // Execution
  RegisterProperty(new DIGMW_PR_PREPARE(UTL_DSP_PR_PREPARE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE), prOsr));
  RegisterProperty(new DIGMW_PR_START(UTL_DSP_PR_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new DIGMW_PR_STOP(UTL_DSP_PR_STOP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE)));

  DMD_MWClock::instance()->setDigProperties(hwType, PRresolution, PRsampleClockRef, prOsr);

  // Register the GDT instrument for the hardware type
  RegisterGDTInstrument(new DIGMW_GDT_Instrument(hwType));
}

void DIGMW_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(Core::TesterBusIf().getSystemConfiguratorName());
  if (boardName.empty() || (boardName.compare("DMD") && boardName.compare("PHX")))
	  return; // no tester type found (when no user_config)

  boardName += '_';
  boardName += TYPE_NAME;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
}

CSCInstrumentType *DIGMW_DRIVER::GetInstrumentPtr()
{
  if (!dmdInstrument)
    dmdInstrument = UTL_DMDGetInstrumentType(DMD_TYPE);
  return dmdInstrument;
}

void DIGMW_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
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
    // DIG: stop, clear sample count
    //      HF & LF clocks off
    //      comparators 1 & 2 off
    // AWG: handled in dsp/awgmw
    // MUX: LF, HF, PMU and CALBUS paths disconnected, internal ground sense

    // initialize property cache to match the hardware
    // Connect
    GetProperty(UTL_DSP_PR_RESOLUTION)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_STATE_DUT)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_STATE_LOOPBACK)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_MODE_DUT)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_MODE_LOOPBACK)->InitializeCache();
    GetProperty(UTL_DSP_PR_CONNECT_DZ)->InitializeCache();
    // Conversion
    GetProperty(UTL_DSP_PR_SAMPLE_CLOCK_REFERENCE_FREQUENCY)->InitializeCache();
    GetProperty(UTL_DSP_PR_DIVIDER_VALUE)->InitializeCache();
    GetProperty(UTL_DSP_PR_DECIMATION_RATIO)->InitializeCache();
    GetProperty(UTL_DSP_PR_DIGITAL_FILTER)->InitializeCache();
    // Miscellaneous
    GetProperty(UTL_DSP_PR_MEASURE_INVERT_FLAG_VALUE)->InitializeCache();
    // Waveform
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    // hardReset() is called
    // DDS: reference clocks CLOCK_1 & CLOCK_2 powered up and enabled at 375MHz
    // CLK: enable clk = LF CLOCK_1 / 256, disable output clk
    //      enable clk = CLOCK_2 / 0xFF
    // DIG: HF & LF clocks off
    //      comparators 1 & 2 off
    //      stop, clear sample count
    //      LF: differential, 10V range, Bypass LPF
    //      HF: differential, 3.33V range, Bypass LPF
    //          50 Ohm + and - impedance, single ended input termination
    //      start input trig: Software, step trig: disabled
    //      read cal from eeprom
    // MUX: LF, HF, PMU and CALBUS paths disconnected, internal ground sense
    // AWG: handled in dsp/awgmw

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_digmw_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new DIGMW_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
    delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
  }
  return driverInstance;
}

template<>
void DIGMW_PR_CONNECT_DZ::Write(utl_IPinML const &pins, DSPConnectDZModeM1D const &value)
{
  // TODO valid for HR only?
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  if (value.GetDataConfig() == SV_SCALAR_S) {
    // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
    bool isAnyValueModified = false;
    DSP_CONNECT_DZ_MODE mode(value.GetScalarValue());
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr)
      isAnyValueModified = !IsRedundant((*pinItr).GetInstance(), mode);
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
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
    Region_Timer rt ("DIGMW_PR_CONNECT_DZ::Write site loop", __FILE__, __LINE__, 0);
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast
    utl_IREnumM1DIter modeItr(value, pinItr);
    UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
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
void DIGMW_PR_RESOLUTION::Write(utl_IPinML const &pins, DSPResolutionM1D const &value)
{
  // resolution must be set prior to call to:
  // - connect
  // - offset mode
  // As such, Write resolution will only cache the value.
  // If switching from HS to HR, set dirty flag for extra processing at Prepare
#ifdef DIGMW_DEBUG
  std::cout << "SetResolution";
#endif
  utl_IPinMLIter pinItr;
  utl_IREnumM1DIter resItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst((*pinItr).GetInstance());
    bool isHS2HR(DSP_RESOLUTION_HS == GetCache(inst) && DSP_RESOLUTION_HR == *resItr);
    SetCache(inst, *resItr);
    if (isHS2HR)
      SetCacheDirty(inst);

#ifdef DIGMW_DEBUG
    std::cout << ", " << isHS2HR << "[" << inst << "]=" << ((DSP_RESOLUTION_HR == *resItr) ? "HR" : "HS") << IsRedundant(inst, *resItr);
#endif
  }
#ifdef DIGMW_DEBUG
  std::cout << std::endl;
#endif
}

bool DIGMW_PR_CONNECT_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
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

    // no inter-dependent validation
    // resolution  path          mode  (supported in UTL)
    //   HR/HS     DISCONNECTED
    //   HR/HS     TO_DUT        DIFF, SE
    //   HR/HS     LOOPBACK      DIFF, SE
    // type  mode                      (supported in DMD)
    //   HR  DIFF, SEN, SEP, LBDIFF, LBN, LBP
    //   HS  DIFF, SEN, SEP, LBDIFF, LBN, LBP
    //  PMU        SEN, SEP,         LBN, LBP, KELVN, KELVP
    //  CAL  DIFF, SEN, SEP
    //  GND  INTERN, EXTERN
    break;
  }

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (DIGMW/DSP_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool DIGMW_PR_CONNECT_SETUP::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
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

    // no inter-dependent validation
    // resolution  path          mode  (supported in UTL)
    //   HR/HS     DISCONNECTED
    //   HR/HS     LOOPBACK      DIFF
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (DIGMW/DSP_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void DIGMW_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  double delay(0.0);
  UTL_DSP_CONNECT_STRUCT const &val = static_cast<UTL_DSP_CONNECT_STRUCT const &>(value);
  switch (val.Task) {
  case UTL_DSP_DISCONNECT_TASK: {
    // currently DMD Multiwave cannot disconnect according to a path.
    // All paths are disconnected for a pin. Thus no need to take path into account.
    // no scalar or redundancy check since parameter is not taken into account

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
    try {
      // do not spend time figure out resolution, open path of all resolutions
      if (dmdInstrument != NULL) {
          dmdInstrument->mux()->connect(sigrefID, CSC::DMD::SIGNAL_PATH_LF, CSC::DMD::MUX_DISCONNECT);
          dmdInstrument->mux()->connect(sigrefID, CSC::DMD::SIGNAL_PATH_HF, CSC::DMD::MUX_DISCONNECT);
      }
      // Need to update the cache AFTER a successful write to the hw
      CONNECT_STATE const connectStateDutInit(PRconnectStateDut->GetInitValue());
      CONNECT_STATE const connectStateLbInit(PRconnectStateLb->GetInitValue());
      DSP_CONNECT_MODE const connectModeDutInit(PRconnectModeDut->GetInitValue());
      DSP_CONNECT_MODE const connectModeLbInit(PRconnectModeLb->GetInitValue());
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PRconnectStateDut->SetCache(inst, connectStateDutInit);
        PRconnectStateLb->SetCache(inst, connectStateLbInit);
        // also reset all modes
        PRconnectModeDut->SetCache(inst, connectModeDutInit);
        PRconnectModeLb->SetCache(inst, connectModeLbInit);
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
    DSP_CONNECT_MODE const connectModeOtherInit(PRconnectModeOther->GetInitValue());
    UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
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

        double const impedance (PRimpedance->GetCache(inst));
        bool isNoImpedance(impedance != MW_IMPEDANCE_50_OHM && impedance != MW_IMPEDANCE_100_OHM);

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
            (mode == DSP_MODE_DIFF) ? CSC::DMD::MUX_DIFFERENTIAL :
            (isNSide) ? CSC::DMD::MUX_SINGLE_N : CSC::DMD::MUX_SINGLE_P);

          // Make sure to set DUT Impedance again since connect mode can change the DUT impedance
          // valid impedance:
          //  Impedance           Single Ended            Differential
          //  --------------------------------------------------------------
          //  0 (infinity)        No Impedance            No Impedance
          //  --------------------------------------------------------------
          //  50 Ohm              50 Ohm, SE              50 Ohm, Diff
          //  --------------------------------------------------------------
          //  100 Ohm             No Impedance            100 Ohm, Diff
          //  --------------------------------------------------------------
          CSC::DMD::CSCDIGHighFreqTermination dmdTermination((!isNoImpedance) ? CSC::DMD::DIG_HF_TERMINATION_50 : CSC::DMD::DIG_HF_TERMINATION_500);
          if (dmdInstrument != NULL) {
              if (DSP_MODE_SE == mode) {
                  bool isNSide(rsrc->isSecondSide(inst));
                  if (isNSide)
                      dmdInstrument->setAcpHfTermMinus(sigrefID, dmdTermination);
                  else
                      dmdInstrument->setAcpHfTermPlus(sigrefID, dmdTermination);
              } else {
                  dmdInstrument->setAcpHfTermMinus(sigrefID, dmdTermination);
                  dmdInstrument->setAcpHfTermPlus(sigrefID, dmdTermination);
              }
          }
          // connect must be called after set DUT impedance to avoid floating
          if (dmdInstrument != NULL)
              dmdInstrument->mux()->connect(sigrefID, dmdPath, dmdMode);

          // Need to update the cache AFTER a successful write to the hw
          PRconnectStateDut->SetCache(inst, stateDut);
          PRconnectStateLb->SetCache(inst, stateLb);
          PRconnectMode->SetCache(inst, mode);
          PRconnectModeOther->SetCache(inst, connectModeOtherInit);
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
void DIGMW_PR_DUT_IMPEDANCE::Write(utl_IPinML const &pins, FloatM1D const &value)
{
  // warning: resolution is separate from UTL_DSP_CONNECT, thus assuming
  //          user has properly set resolution prior to connect.
  //          If resosultion changes, connect must be called.
  // Not possible to broadcast because have to iterate per pin to determine
  // whether pin resource is P or N side.
  // use SignalID per pin per site as we do not broadcast
  DSPResolutionM1D resolutionM1D(pins.GetNumPins());
  if (PRresolution->GetScalar(pins, resolutionM1D))
    if (DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue())
      return; // nothing to do, applies to HS only

  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  double delay(0.0);
  utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
  utl_IRFloatM1DIter impItr(value, pinItr);
  UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      int inst = (*pinItr).GetInstance();
      if (DSP_RESOLUTION_HR == *resItr)
        continue; // nothing to do, applies to HS only
      // detect is any value is modified for a site
      double impedance(*impItr);
      bool isNoImpedance(impedance != MW_IMPEDANCE_50_OHM && impedance != MW_IMPEDANCE_100_OHM);
      if (isNoImpedance)
        impedance = MW_IMPEDANCE_MAX;
      if (IsRedundant(inst, impedance))
        continue; // nothing has changed, nothing to do for this pin

      DSP_CONNECT_MODE connectMode(DSP_MODE_SE); // neither DUT nor LoopBack connected, SE is a default mode
      if (CONNECT_ON == PRconnectStateDut->GetCache(inst))
        connectMode = PRconnectModeDut->GetCache(inst);
      else if (CONNECT_ON == PRconnectStateLb->GetCache(inst))
        connectMode = PRconnectModeLb->GetCache(inst);

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        // valid impedance:
        //  Impedance           Single Ended            Differential
        //  --------------------------------------------------------------
        //  0 (infinity)        No Impedance            No Impedance
        //  --------------------------------------------------------------
        //  50 Ohm              50 Ohm, SE              50 Ohm, Diff
        //  --------------------------------------------------------------
        //  100 Ohm             No Impedance            100 Ohm, Diff
        //  --------------------------------------------------------------
        // Need to also connect the ground path of the unused side (P or N)
        CSC::DMD::CSCChannelConfiguration dmdMode((connectMode == DSP_MODE_SE) ? CSC::DMD::SINGLE_ENDED : ((impedance != MW_IMPEDANCE_50_OHM) ? CSC::DMD::DIFFERENTIAL : CSC::DMD::SINGLE_ENDED));
        if (dmdInstrument != NULL)
            dmdInstrument->setAcpHfInputTermination(sigrefID, dmdMode);
        CSC::DMD::CSCDIGHighFreqTermination dmdTermination((!isNoImpedance) ? CSC::DMD::DIG_HF_TERMINATION_50 : CSC::DMD::DIG_HF_TERMINATION_500);
        if (dmdInstrument != NULL) {
            if (DSP_MODE_SE == connectMode) {
                bool isNSide(rsrc->isSecondSide(inst));
                if (isNSide)
                    dmdInstrument->setAcpHfTermMinus(sigrefID, dmdTermination);
                else
                    dmdInstrument->setAcpHfTermPlus(sigrefID, dmdTermination);
            } else {
                dmdInstrument->setAcpHfTermMinus(sigrefID, dmdTermination);
                dmdInstrument->setAcpHfTermPlus(sigrefID, dmdTermination);
            }
        }
        // Need to update the cache AFTER a successful write to the hw
        SetCache(inst, impedance);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(UTL_DSP_PR_DUT_IMPEDANCE), FloatS(impedance))
      double const reedDelay((isNoImpedance) ? DELAY_REED_OPEN : DELAY_REED_CLOSE);
      if (delay < reedDelay)
        delay = reedDelay;
    }
  if (delay)
    delayMgr->QueueSystemDelay(delay);
} // active sites restored in ~UTL_DMDSites

bool DIGMW_PR_SAMPLE_CLOCK_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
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
      "Unsupported API (DIGMW/DSP_SAMPLE_CLOCK)",
      NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool DIGMW_PR_SAMPLE_CLOCK_SETUP::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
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
                    "Unsupported API (DIGMW/DSP_SAMPLE_CLOCK)",
                    NO_SITES, UTL_VOID, __FILE__, __LINE__);
    return false;
  }
  return true;
}

void DIGMW_PR_SAMPLE_CLOCK_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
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
bool DIGMW_PR_TRIGGER_CONNECT::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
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
      "Unsupported API (DIGMW/DSP_TRIGGER_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

bool DIGMW_PR_TRIGGER_CONNECT::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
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
      "Unsupported API (DIGMW/DSP_TRIGGER_CONNECT)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  return true;
}

void DIGMW_PR_TRIGGER_CONNECT::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // At anytime for a multiwave pin/channel, there can only be one combination of trigger type, source and event.
  // Thus if a combination is chosen for one type, the other type(s) must be disconnected and their source and event cache are invalid.
  // rule: whenever one of the cache is changed, some other caches must be reinitialized.
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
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
  CSC::DMD::CSCEventType const dmdEventType((isTypeStart) ? CSC::DMD::EVTTYPE_MW_DIG_START : CSC::DMD::EVTTYPE_MW_DIG_TRIG);

  switch (val.Task) {
  case UTL_DSP_TRIGGER_DISCONNECT_TASK: {
    // no scalar or redundancy check since parameter is not taken into account

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
    try {
      // set to default internal cpu software trigger
      if (dmdInstrument != NULL) {
        if (isTypeStart)
            dmdInstrument->selectStartInput(sigrefID, CSC::DMD::TQ_SOFTWARE);
        else // DSP_TRIGGER_STEP
            dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
      }
      // no broadcast for call to connectSyncEvent
      UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite(UTL_DMDSites::getDMDSite(site));
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          int syncLine(PRtriggerSyncLine->GetCache(inst));
          if (syncLine != syncLineInit) { // no need to check trig source since syncLine non nil only if syncref source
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
#ifdef DIGMW_DEBUG
          std::cout << "D: TRIGGER_DISCONNECT inst=" << inst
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
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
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
#ifdef DIGMW_DEBUG
        std::cout << "D: TRIGGER_CONNECT_DUT inst=" << inst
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
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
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
        UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          int const dmdSite(UTL_DMDSites::getDMDSite(site));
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
#ifdef DIGMW_DEBUG
            std::cout << "D: TRIGGER_CONNECT_SYNCBUS inst=" << inst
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
      Region_Timer rt ("DIGMW_PR_TRIGGER_CONNECT::Write site loop", __FILE__, __LINE__, 0);
      utl_IPinMLIter pinItr;
      utl_IRIntM1DIter syncLineItr(val.SyncLine, pinItr);
      UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite(UTL_DMDSites::getDMDSite(site));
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
#ifdef DIGMW_DEBUG
            std::cout << "D: TRIGGER_CONNECT_SYNCBUS inst=" << inst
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
void DIGMW_PR_INITIALIZE::Write(utl_IPinML const &pins, int const &)
{
  utl_IPinMLIter pinItr;
  // get signal per pingroup (for this instrument only) for broadcasting
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  double delay(0.0);

  // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
  bool isConnectModified = false;
  bool isConnectDZModified = false;
  bool isResolutionModified = false;
  bool isImpedanceModified = false;
  bool isReferenceModified = false;
  bool isFilterTypeModified = false;
  bool isClockRefFreqModified = false;
  bool isDividerModified = false;
  bool isRangeModified = false;
  bool isTriggerModified = false;
  bool isMeasInvertFlagModified = false;
  bool isAnyValueModified = false;
  CONNECT_STATE const connectState = CONNECT_OFF;
  DSP_CONNECT_MODE const connectMode = DSP_MODE_SE;
  // Why differantiate between TFund and TEnum in UTL_PROPERTY_PM1D?
  DSP_CONNECT_DZ_MODE const connectDZ = PRconnectDZ->GetInitValue();
  DSP_RESOLUTION const resolution = DSP_RESOLUTION_HS;
  double const impedance = PRimpedance->GetInitValue();
  DSP_CLOCK_REF const refSrc = PRsampleClockRef->GetInitValue();
  double const sampleRate = PRsampleRate->GetInitValue();
  DSP_FILTER_TYPE const filterType = PRfilterType->GetInitValue();
  double const filterFreq = PRfilterFreq->GetInitValue();
  double const clockRefFreq = PRclockRefFreq->GetInitValue();
  unsigned int const divider = PRdividerValue->GetInitValue();
  unsigned int const osr = PRdecimationRatio->GetInitValue();
  double const digitalFilter = PRdigitalFilter->GetInitValue();
  double const range = PRrange->GetInitValue();
  DSP_TRIGGER_EVENT const eventInitStart = PRtriggerEventStart->GetInitValue();
  DSP_TRIGGER_EVENT const eventInitStep = PRtriggerEventStep->GetInitValue();
  DSP_TRIGGER_SOURCE const sourceInit = PRtriggerSourceStart->GetInitValue();
  StringS const syncRefInit(PRtriggerSyncRefStart->GetInitValue());
  int const syncLineInit(PRtriggerSyncLineStart->GetInitValue());
  bool const isMeasInvertInit(PRmeasInvertFlag->GetInitValue());

  // Miscellaneous
  PRtimeout->InitializeCache(); // single value: faster to just reinit

  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int inst = (*pinItr).GetInstance();

    isResolutionModified |= !PRresolution->IsRedundant(inst, resolution);
    isConnectModified    |= isResolutionModified ||
                            !PRconnectStateDut->IsRedundant(inst, connectState) ||
                            !PRconnectStateLb->IsRedundant(inst, connectState) ||
                            !PRconnectModeDut->IsRedundant(inst, connectMode) ||
                            !PRconnectModeLb->IsRedundant(inst, connectMode);
    isConnectDZModified  |= !PRconnectDZ->IsRedundant(inst, connectDZ);
    isImpedanceModified  |= !PRimpedance->IsRedundant(inst, impedance);
    isReferenceModified  |= !PRsampleClockRef->IsRedundant(inst, refSrc) ||
                            !PRsampleRate->IsRedundant(inst, sampleRate);
    isFilterTypeModified |= !PRfilterType->IsRedundant(inst, filterType);
    isClockRefFreqModified |= !PRclockRefFreq->IsRedundant(inst, clockRefFreq);
    isDividerModified    |= !PRdividerValue->IsRedundant(inst, divider);
    isRangeModified      |= !PRrange->IsRedundant(inst, range);
    isTriggerModified    |= !PRtriggerStateStart->IsRedundant(inst, connectState) ||
                            !PRtriggerStateStep->IsRedundant(inst, connectState);
    isMeasInvertFlagModified |= !PRmeasInvertFlag->IsRedundant(inst, isMeasInvertInit);

    isAnyValueModified |=
      isConnectModified       ||
      isConnectDZModified     ||
      isImpedanceModified     ||
      isReferenceModified     ||
      isFilterTypeModified    ||
      isClockRefFreqModified  ||
      isDividerModified       ||
      isRangeModified         ||
      isTriggerModified       ||
      isMeasInvertFlagModified;
  }
  if (!isAnyValueModified)
    return; // nothing has changed, nothing to do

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
    if (isImpedanceModified) {
        if (dmdInstrument != NULL) {
            dmdInstrument->setAcpHfInputTermination(sigrefID, CSC::DMD::DIFFERENTIAL);
            dmdInstrument->setAcpHfTermPlus(sigrefID, CSC::DMD::DIG_HF_TERMINATION_50);
            dmdInstrument->setAcpHfTermMinus(sigrefID, CSC::DMD::DIG_HF_TERMINATION_50);
        }
      if (delay < DELAY_REED_OPEN)
        delay = DELAY_REED_OPEN;
    }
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
            dmdInstrument->setAcpHfLowPassFilter(sigrefID, CSC::DMD::BYPASS);
            dmdInstrument->setAcpLfLowPassFilter(sigrefID, CSC::DMD::BYPASS);
        }
      if (delay < DELAY_REED_CLOSE)
        delay = DELAY_REED_CLOSE;
    }
    if (isDividerModified) {
        if (dmdInstrument != NULL) {
            dmdInstrument->clock()->setClockDivider(sigrefID, CSC::DMD::CLOCK_1, divider);
            dmdInstrument->clock()->setClockDivider(sigrefID, CSC::DMD::CLOCK_2, divider);
            dmdInstrument->clock()->setClockEnable(sigrefID, false);
            dmdInstrument->setAcpLfClock(sigrefID, false);
            dmdInstrument->setAcpHfClock(sigrefID, false);
            dmdInstrument->enableOutputClock(sigrefID, false);
        }
    }
    if (isRangeModified) {
        if (dmdInstrument != NULL)
            dmdInstrument->setAcpHfRange(sigrefID, range, CSC::DMD::SINGLE_ENDED);
        // TODO also need set LfRange?
        if (delay < DELAY_REED_CLOSE)
            delay = DELAY_REED_CLOSE;
    }
    if (delay)
      delayMgr->QueueSystemDelay(delay);

    // clear waveforms
#ifdef DIGMW_DEBUG
    std::cout << "DIGMW_PR_INITIALIZE clear waveforms\n" << measWaveforms;
#endif
    eraseMeasWaveform(0);
  }
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, "Property", this->GetName())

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
#ifdef DIGMW_DEBUG
    std::cout << "D: INITIALIZE inst=" << inst;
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
    if (isMeasInvertFlagModified)
      PRmeasInvertFlag->SetCache(inst, isMeasInvertInit);

    // Waveform
    if (isFilterTypeModified) {
      PRfilterType->SetCache(inst, filterType);
      PRfilterFreq->SetCache(inst, filterFreq);
    }
    if (isClockRefFreqModified)
      PRclockRefFreq->SetCache(inst, clockRefFreq);
    if (isDividerModified)
      PRdividerValue->SetCache(inst, divider);
    // following two are always set at prepare
    PRdecimationRatio->SetCache(inst, osr);
    PRdigitalFilter->SetCache(inst, digitalFilter);
    if (isRangeModified)
      PRrange->SetCache(inst, range);
  }
}

void DIGMW_PR_WAIT::Read(utl_IPinML const &pins, BoolM1D &value)
{
  // get signal per pingroup (for this instrument only) for broadcasting
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  double timeout(PRtimeout->GetCache());
  if (!timeout)
    timeout = MW_TIMEOUT_MAX; // DMD does not support 0, DMD auto set to 1ms
  unsigned long const msTimeout(static_cast<unsigned long>(static_cast<long>(timeout * 1e3 + 0.5)));
#if 1
  // use pingroup is faster but DMD returns false for first failing set of all selected channels per board
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
  if (dmdInstrument != NULL)
      value = !dmdInstrument->waitForAcpCaptureFinish(sigrefID, msTimeout);
#else
  // iterate per pin to get accurate return value per channel but much slower
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr(value, pinItr);
  UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // iterate per pin for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      csc::SignalID sigrefID(UTL_DMDGetSignalID((*pinItr).GetPinIndex()));
      if (dmdInstrument != NULL)
          *valueItr = !dmdInstrument->waitForAcpCaptureFinish(sigrefID, msTimeout);
    }
  }
#endif
}

void DIGMW_PR_WAVEFORM_SETUP_READ::Read(utl_IPinML const &pins, UTL_GENERIC_STRUCT &value)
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

  case UTL_DSP_WAVEFORM_SETUP_READ_BAND_REJECT_TASK: {
    utl_IRWEnumM1DIter itr(val.BandRejectFilter, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      *itr = PRfilterBandReject->GetCache((*pinItr).GetInstance());
    break;
  }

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
      "Unsupported API (DIGMW/DSP_SETUP_READ)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    break;
  }
}

// Delete waveform data created at load
void DIGMW_PR_WAVEFORM::Write(UTL_GENERIC_STRUCT const &value)
{
  UTL_DSP_WAVEFORM_STRUCT const &val = static_cast<UTL_DSP_WAVEFORM_STRUCT const &>(value);
  // It's the same Waveform data for all the waveform pins, thus no need to iterate per pin
  switch (val.Task) {
  case UTL_DSP_WAVEFORM_DELETE_TASK: {
#ifdef DIGMW_DEBUG
    std::cout << "\nDIGMW_PR_WAVEFORM UTL_DSP_WAVEFORM_DELETE_TASK" << std::endl;
#endif
    eraseMeasWaveform(val.Waveform);
    break;
  }
  case UTL_DSP_WAVEFORM_DELETE_ALL_TASK:
#ifdef DIGMW_DEBUG
    std::cout << "\nDIGMW_PR_WAVEFORM UTL_DSP_WAVEFORM_DELETE_ALL_TASK\nb4 " << measWaveforms;
#endif
    eraseMeasWaveform(0);
    break;

  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (DIGMW/DSP_WAVEFORM)", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    break;
  }
}

bool DIGMW_PR_WAVEFORM_READ::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_WAVEFORM_READ_STRUCT const &val = static_cast<UTL_DSP_WAVEFORM_READ_STRUCT const &>(value);
  // task UTL_DSP_WAVEFORM_READ_TASK_ENUM
  if (val.Task == UTL_DSP_WAVEFORM_READ_SEQUENCE_TASK) {
    // invalid task
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Invalid task", UTL_VOID, NO_SITES,
      "Property", this->GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
    return false;
  }
  if (!waveformMgr->Contains(val.Waveform)) {
    UTL_ReportError(UTL_ERR_INTERNAL,
      "Requested a read of data for an undefined waveform",
      val.Waveform->GetPins(), NO_SITES,
      "Waveform Name", StringS(val.Waveform->GetName()),
      __FILE__, __LINE__);
    return false;
  }


  // TODO need to validate pins contained in waveform pins?
  return true;
}

bool DIGMW_PR_WAVEFORM_READ::Validate(int hwType, int pinIdx, UTL_GENERIC_STRUCT const &value) const
{
  UTL_DSP_WAVEFORM_READ_STRUCT const &val = static_cast<UTL_DSP_WAVEFORM_READ_STRUCT const &>(value);
  if (!waveformMgr->Contains(val.Waveform)) {
    UTL_ReportError(UTL_ERR_INTERNAL,
      "Requested a read of data for an undefined waveform",
      hwType,
      "Waveform Name", StringS(val.Waveform->GetName()),
      __FILE__, __LINE__);
    return false;
  }
  return true;
}

//-----------------------------------------------------------------------------
//- Begin of Read capture with threaded support. ------------------------------

namespace {
  int testMode = 0; // 0 = do normal, 1 = force serial, 2 = force threaded, 3 = orig.
  // Threadable reader for MultiWave capture data.
  // contains a table based on cards (instrument instances)
  // each card contains a list of pins to read.
  //   card / pinInfo contains reference to:
  //     a. the instrument object for HW access.
  //     b. pin info to determine Capture data location in HW.
  //        pointers to utl result buffer where to put data.
  //
  // data is read from hw per-card / per-pin.
  // if multi-threading is enabled each card runs in its own thread
  // otherwise readback / conversion occurs in calling thread.
  //
  // optimization includes single buffer allocation for temporary buffers
  // per thread. Original code did this for each pin read.
  //
  class MWaveThreadableReader {
  public:
    struct PinInfo {              // Pin info captured in read setup loop.
      const utl_PinSRec *pin;
      double            *utlDRef; // Reference to the Utl structured variable data.
      unsigned long      arrSize; // Raw size of the array.
      unsigned long      length;
      unsigned long      offset;
      unsigned long      points;
      unsigned long      numToAvg;
      double             fillVal;
    };

  private: // Waveform references used to fill in exception messages where needed.
    const UTL_DSP_ARBITRARY_WAVEFORM &_utlAWave;
    CSCMultiWaveArbitraryWave        &_dmdAWave;
    CSCMultiWaveType &_MWaveIType; // Diamond MultiWave instrument type object reference.

    //-------------------------------------------------------------------------
    // CardReader for each instrument instance, contains pin list for instrument.
    //  This object will run the readCapture and processing in a separate thread.
    class CardReader : public Cosmos::FutureData { // REM this is a managed object.
      const MWaveThreadableReader &_parent;
      CSCMultiWaveEightCard &_dmdCard;
      std::vector<PinInfo> _pins;
      const utl_PinSRec *_curPin;

      virtual ~CardReader() { // Only deleteable by base-class destroy method.
      }

    public:
      CardReader(const MWaveThreadableReader &p, CSCMultiWaveEightCard *c):
        _parent(p), _dmdCard(*c), _curPin(0) {
        if (!c) {
          UTL_ReportError(UTL_ERR_INTERNAL,
            "Requested a read of data for an undefined MultiWave instrument",
            0, "Waveform Name", StringS(_parent._utlAWave.GetName()),
            __FILE__, __LINE__);
        }
      }

      void addPin(const PinInfo &pInfo) {
        _pins.push_back(pInfo);
      }

      const utl_PinSRec *curPin() const { return _curPin; }

      void doPinLoop(Cosmos::ArrayOfDouble &dspData, Cosmos::ArrayOfInt &rawData) {
        for(int i(0); i< _pins.size(); ++i)
          doPinCapture(_pins[i], dspData, rawData);
        setDone();  // Set to done.
      }

    private:
      //***********************************************************************
      // Code here is running in a thread and MUST BE THREAD_SAFE for everything called.
      void doPinCapture(const PinInfo &pInfo, Cosmos::ArrayOfDouble &dspData, Cosmos::ArrayOfInt &rawData) {
#ifdef DIGMW_DEBUG_TIME
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Cosmos::CpuTickTime startTime;
#endif
        _curPin = pInfo.pin; // Let parent see pin for possible exceptions.
        _parent._MWaveIType.memory()->getWaveformDataArray(_dmdCard, pInfo.pin->GetBoardChannel(),
                                                           _parent._dmdAWave.getName(),
                                                           _parent._dmdAWave.getPath(),
                                                           dspData, rawData);
        unsigned long idx = 0;
        for (unsigned long dmdIdx = pInfo.offset; idx < pInfo.length; ++idx, ++dmdIdx)
          if (pInfo.numToAvg > 1) {
            double valueCummulated = dspData[dmdIdx];
            for(unsigned long adx = 1; adx < pInfo.numToAvg; ++adx)
              valueCummulated += dspData[dmdIdx + adx * pInfo.points];
            pInfo.utlDRef[idx] = valueCummulated / pInfo.numToAvg;
          }
          else
            pInfo.utlDRef[idx] = dspData[dmdIdx];

        // padding with fillValue.
        for (; idx < pInfo.arrSize; ++idx)
          pInfo.utlDRef[idx] = pInfo.fillVal;

#ifdef DIGMW_DEBUG_TIME
        Cosmos::CpuTickTime endTime;
        hwc.getCOut()<<"  MWaveCapture: "<<_curPin->GetBoardSlot()<<"."<<_curPin->GetBoardChannel()
                     <<" Thread:"<<pthread_self()<<" Size:"<<pInfo.arrSize
                     <<" ExecTime:"<<Cosmos::SecondsValue(endTime.time(startTime))
                     <<std::endl;
#endif
      }

      void UserCode() { // Method called by FutureData when assigned an active thread.
        Cosmos::ArrayOfDouble dspData; // Only create array once per thread.
        Cosmos::ArrayOfInt rawData;
        try {
          for(int idx(0), len(_pins.size()); idx < len; ++idx)
            doPinCapture(_pins[idx], dspData, rawData);
        }
        UTL_REDIRECT_DMD_TO_COSMOS_EXCEPTIONS();
      }

      // End of threading code.
      //***********************************************************************
      // Disallow copies of any kind.
      CardReader(const CardReader&);
      CardReader &operator=(const CardReader&);
    };
    typedef Cosmos::ManagedObjectMap<int, CardReader> ThreadTable;
    ThreadTable _tTbl;

  public:
    //-------------------------------------------------------------------------
    MWaveThreadableReader(const UTL_DSP_ARBITRARY_WAVEFORM *uwave,
                CSCMultiWaveArbitraryWave *dwave, CSCMultiWaveType *itype):
      _utlAWave(*uwave), _dmdAWave(*dwave), _MWaveIType(*itype) {

      if (!uwave) {
        UTL_ReportError(UTL_ERR_INTERNAL,
          "Requested a read of data for an undefined Waveform",
          0, "", StringS(""),
          __FILE__, __LINE__);
      }
      if (!dwave || !itype) {
        UTL_ReportError(UTL_ERR_INTERNAL,
          "Requested a read of data for an undefined instrument type",
          0, "Waveform Name", StringS(_utlAWave.GetName()),
          __FILE__, __LINE__);
      }
    }

    ~MWaveThreadableReader() {
    }

    void addPin(const PinInfo &pInfo, bool doOrig) {
      csc::SignalID sigId(UTL_DMDGetSignalID(*pInfo.pin));
      if (doOrig)
        doOrigCapture(sigId, pInfo);
      else {
        int brdIdx;
        csc::Channel tmpChan;
        _MWaveIType.sigToBrdChan(sigId, "getWaveform()", brdIdx, tmpChan);

        CardReader *cRdr(_tTbl[brdIdx]);
        if (!cRdr)
          _tTbl.insert(brdIdx, cRdr = new CardReader(*this, _MWaveIType.getCardFormBoardIndex(brdIdx)));

        cRdr->addPin(pInfo);
      }
    }

    void waitForDone() {
      // Multi-thread only usable on Phoenix system databus, will cause Diamond bus to thrash (10x slow-down).
      bool forceSerial(Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"));
      forceSerial |= (_tTbl.size() < 2); // If only 1 threadable entry, use serial mode.
      forceSerial |= (testMode == 1);
      if (testMode == 2) forceSerial = false;
      if (!_tTbl.empty() && testMode)
        std::cout << "MutliWave capture readback forced to read mode:"
                  << ((forceSerial) ? "Serial" : "Threaded") << std::endl;

      if (forceSerial) {
        Cosmos::ArrayOfDouble dspData; // Only create array once for all board/pins.
        Cosmos::ArrayOfInt rawData;
        CardReader *curCard(0);
        try {
          for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
            (curCard = itr->second)->doPinLoop(dspData, rawData);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*curCard->curPin(), "Waveform Name", StringS(_utlAWave.GetName()));
      }
      else { // For threading, assure we have a thread for each item.
        Cosmos::FutureData::ThreadPool::Reserve(_tTbl.size());

        // For each card (threadable item) trigger execution.
        for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
          itr->second->triggerExecution();

        // For each card wait for done, using 5sec as an arbitrary timeout value.
        //  NOTE this is read data so is only dependent on data size, 5 sec is way overkill.
        Cosmos::MicroSecDelay timOut(5000000);
        for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr)
          itr->second->waitForDone(timOut);

        // For each card see if there is an error and process it.
        //  An exception has precidence over a timeout.
        const utl_PinSRec *timeOutPin(0);
        CardReader *exceptionCard(0);
        for(ThreadTable::const_iterator itr(_tTbl.begin()), etr(_tTbl.end()); itr != etr; ++itr) {
          if (!itr->second->isDone()) {
            timeOutPin = itr->second->curPin(); // For timeout, last pin info is fine.
            itr->second->kill(); // Timeout, kill thread to trigger shutdown.
          }
          else if (itr->second->hasException())
            exceptionCard = itr->second; // Last card with exception is fine.
        }

        if (exceptionCard) { // Exceptions take precidence over timeouts.
          if (exceptionCard->getBaseException() != 0) {
            UTL_MAP_DMD_COSMOS_REDIRECTED_EXCEPTIONS
              (exceptionCard->getBaseException(),
               *exceptionCard->curPin(), "Waveform Name", StringS(_utlAWave.GetName()));
          }
          else if (!exceptionCard->getStdExceptionString().empty()) {
            UTL_ReportError(UTL_ERR_INTERNAL, exceptionCard->getStdExceptionString().c_str(),
              *exceptionCard->curPin(), "Waveform Name", StringS(_utlAWave.GetName()),
              __FILE__, __LINE__);
          }
          else {
            UTL_ReportError(UTL_ERR_INTERNAL,
              "Requested read of waveform data encountered an unknown exception",
              *exceptionCard->curPin(), "Waveform Name", StringS(_utlAWave.GetName()),
              __FILE__, __LINE__);
          }
        }
        else if (timeOutPin) {
          UTL_ReportError(UTL_ERR_INTERNAL,
            "Requested read of waveform data had capture timeout",
            *timeOutPin, "Waveform Name", StringS(_utlAWave.GetName()),
            __FILE__, __LINE__);
        }
      }
    }

  private:
    // Original capture code updating _dmdAWave global object for debug display output.
    //  When this is selected to be used, multi-thread is not possible so orig code is maintained.
    void doOrigCapture(csc::SignalID sigId, const PinInfo &pInfo) {
      try {
        if(_dmdAWave.getDspWaveform() != NULL){
          delete _dmdAWave.getDspWaveform();
          _dmdAWave.setDspWaveform(NULL);
        }
        _MWaveIType.memory()->getWaveform(sigId, &_dmdAWave);
        if (!!::getenv("MW_DEBUG_CAPTURE")) { // for debug only
          std::ostringstream name;
          name << _utlAWave.GetName() << "_idx" << pInfo.pin->GetPinIndex()
               << "_site" << pInfo.pin->GetSite() << ".awav";
          _dmdAWave.getDspWaveform()->writeAwavFile(name.str());
        }
        double *dspData = _dmdAWave.getDspWaveform()->getDoubleDataPtr();
        unsigned long idx = 0;
        for (unsigned long dmdIdx = pInfo.offset; idx < pInfo.length; ++idx, ++dmdIdx)
          if (pInfo.numToAvg > 1) {
            double valueCummulated = dspData[dmdIdx];
            for(unsigned long adx = 1; adx < pInfo.numToAvg; ++adx)
              valueCummulated += dspData[dmdIdx + adx * pInfo.points];
            pInfo.utlDRef[idx] = valueCummulated / pInfo.numToAvg;
          }
          else
            pInfo.utlDRef[idx] = dspData[dmdIdx];

        // padding with fillValue.
        for (; idx < pInfo.arrSize; ++idx)
          pInfo.utlDRef[idx] = pInfo.fillVal;
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*pInfo.pin, "Waveform Name", StringS(_utlAWave.GetName()));
    }

    // Disallow copies of any kind.
    MWaveThreadableReader(const MWaveThreadableReader&);
    MWaveThreadableReader &operator=(const MWaveThreadableReader&);
  };
}

// Read capture data from hw memory
void DIGMW_PR_WAVEFORM_DATA::Read(utl_IPinML const &pins, FloatM2D &value)
{
#ifdef DIGMW_DEBUG_TIME
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Cosmos::CpuTickTime startTime;
#endif
  // waveformDataReadSettings will never be null here, guaranteed by generic dsp
  UTL_DSP_WAVEFORM* waveform(waveformDataReadSettings->Waveform);
  UTL_DSP_ARBITRARY_WAVEFORM *const arbiWave = dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveform);
  if (arbiWave == NULL || !waveformMgr->Contains(arbiWave)) {
    UTL_ReportError(UTL_ERR_INTERNAL,
      "Attempted to read waveform data for an undefined waveform",
      waveform->GetPins(), NO_SITES,
      "Waveform Name", StringS(waveform->GetName()),
      __FILE__, __LINE__);
  }
  // arbiWave guaranteed arbitrary non-complex in Prepare validate
  // value numPins validated in property manager
  unsigned long const valNumSamples(value.GetSize(1));
  utl_IPinMLIter pinItr;
  utl_IRUnsignedM1DIter lengthItr(waveformDataReadSettings->CountM1D, pinItr);
  utl_IRUnsignedM1DIter offsetItr(waveformDataReadSettings->OffsetM1D, pinItr);
  utl_IRUnsignedMIter pointsItr(arbiWave->GetPoints(), pinItr);
  utl_IRUnsignedMIter averageItr(arbiWave->GetUTPAverages(), pinItr);

  // Prepare guarantees existance of dmdArbiWave
  MWaveThreadableReader threadReader(arbiWave, measWaveforms.find(arbiWave)->second->getWave(),
                                     static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));

  bool forceOrig(!!::getenv("MW_CAPTURE_MODE"));
  forceOrig |= (testMode == 3);
  if (forceOrig)
    std::cout << "MutliWave capture readback force to original serial read mode:" << testMode << std::endl;

  UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // iterate per pin for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      MWaveThreadableReader::PinInfo pinInfo;
      pinInfo.pin      = &(*pinItr);
      pinInfo.length   = (*lengthItr);
      pinInfo.offset   = (*offsetItr);
      pinInfo.points   = (*pointsItr);
      pinInfo.numToAvg = (*averageItr);
      pinInfo.fillVal  = PRinvalidMeasValue->GetCache(pinInfo.pin->GetInstance());
      if (pinInfo.length == UINT_MAX && valNumSamples < pinInfo.points)
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
          "Size of Data must be equal or greater than Points in waveform",
          *pinInfo.pin, "Waveform Name", StringS(arbiWave->GetName()),
          propMgr->GetPropertyName(UTL_DSP_PR_POINTS), UnsignedS(pinInfo.points),
          "Size of Data", UnsignedS(valNumSamples),
          __FILE__, __LINE__);
      else {
        if (pinInfo.length == UINT_MAX)
          pinInfo.length = pinInfo.points;

        if (pinInfo.length > valNumSamples)
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "Size of Data must be equal or greater than Count",
            *pinInfo.pin, "Waveform Name", StringS(arbiWave->GetName()),
            "Size of Data", UnsignedS(valNumSamples),
            "Count", UnsignedS(pinInfo.length),
            __FILE__, __LINE__);
        else if ((pinInfo.length + pinInfo.offset) > pinInfo.points)
          UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
            "Offset + Count must be less than Points in waveform",
            *pinInfo.pin, "Waveform Name", StringS(arbiWave->GetName()),
            propMgr->GetPropertyName(UTL_DSP_PR_POINTS), UnsignedS(pinInfo.points),
            "Offset + Count", UnsignedS(pinInfo.length + pinInfo.offset),
            __FILE__, __LINE__);
        else {
          double *valPtr, *valEnd;
          FloatS2DRef tmpRef = value[site];
          tmpRef.GetPointers(valPtr, valEnd);
          valPtr += (pinInfo.pin->GetPinIndex() * pinInfo.length);
          pinInfo.utlDRef = valPtr; // PinInfo references the UTL array for stuffing the data.
          pinInfo.arrSize = valNumSamples;

          // save invert flag if single ended N side pin
          int inst(pinInfo.pin->GetInstance());
          bool isInverted(rsrc->isSecondSide(inst) &&
                          DSP_MODE_SE == PRconnectModeDut->GetCache(inst) &&
                          DSP_MODE_SE == PRconnectModeLb->GetCache(inst));
          PRmeasInvertFlag->SetCache(inst, isInverted);

          // Add pin to reader, doing forceOrig read if requested.
          threadReader.addPin(pinInfo, forceOrig);
        }
      }
    }
  } // active sites restored in ~UTL_DMDSites

  threadReader.waitForDone();

#ifdef DIGMW_DEBUG_TIME
  Cosmos::CpuTickTime endTime;
  hwc.getCOut()<<" ReadProp-MultiWave: Thread:"<<pthread_self()
               <<" ExecTime:"<<Cosmos::SecondsValue(endTime.time(startTime))
               <<std::endl;
#endif
}
//- End of Read capture with threaded support. --------------------------------
//-----------------------------------------------------------------------------

DIGMW_PR_PREPARE::DIGMW_PR_PREPARE(UTL_DSP_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, UTL_PROPERTY_UNSIGNED_MUX_PM1D *prOsr) :
  UTL_PROPERTY_INT_PINML(propertyId, usageFlags), prOsr(prOsr)
{
  // Configure the serialization criteria
  // use to validate against res==HS, must be constant HR otherwise serializer skips all res HR cases
  criteriaResHS.AddInt(CRITERIA_ID_RES_HS, UTL_CRITERION_CONSTANT, PRresolution, DSP_RESOLUTION_HR);
#ifdef SER_COMBINE
  criteria.AddInt(CRITERIA_ID_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteria.AddInt(CRITERIA_ID_SAMPLE_CLOCK_REF, UTL_CRITERION_SCALAR, PRsampleClockRef);
  criteria.AddDouble(CRITERIA_ID_SAMPLE_RATE, UTL_CRITERION_SCALAR);
  criteria.AddDouble(CRITERIA_ID_FILTER_FREQUENCY, UTL_CRITERION_SCALAR);
  criteria.AddUnsigned(CRITERIA_ID_OSR, UTL_CRITERION_SCALAR, prOsr);
  criteria.AddDouble(CRITERIA_ID_RANGE_CACHE, UTL_CRITERION_SCALAR, PRrange); // hw range cache
  criteria.AddDouble(CRITERIA_ID_RANGE, UTL_CRITERION_SCALAR); // user range RTV
  criteria.AddInt(CRITERIA_ID_CONNECT_MODE_DUT, UTL_CRITERION_SCALAR, PRconnectModeDut);
  criteria.AddInt(CRITERIA_ID_CONNECT_MODE_LB, UTL_CRITERION_SCALAR, PRconnectModeLb);
  criteria.AddUnsigned(CRITERIA_ID_POINTS, UTL_CRITERION_SCALAR);
  criteria.AddUnsigned(CRITERIA_ID_AVERAGE, UTL_CRITERION_SCALAR);
#else
  criteriaRateFilter.AddInt(CRITERIA_ID_RATE_FILTER_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteriaRateFilter.AddInt(CRITERIA_ID_RATE_FILTER_SAMPLE_CLOCK_REF, UTL_CRITERION_SCALAR, PRsampleClockRef);
  criteriaRateFilter.AddDouble(CRITERIA_ID_RATE_FILTER_SAMPLE_RATE, UTL_CRITERION_SCALAR);
  criteriaRateFilter.AddDouble(CRITERIA_ID_RATE_FILTER_FREQUENCY, UTL_CRITERION_SCALAR);
  criteriaRateFilter.AddUnsigned(CRITERIA_ID_RATE_FILTER_OSR, UTL_CRITERION_SCALAR, prOsr);
  criteriaRange.AddInt(CRITERIA_ID_RANGE_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteriaRange.AddDouble(CRITERIA_ID_RANGE_RANGE, UTL_CRITERION_SCALAR, PRrange);
  criteriaRange.AddInt(CRITERIA_ID_RANGE_CONNECT_MODE_DUT, UTL_CRITERION_SCALAR, PRconnectModeDut);
  criteriaRange.AddInt(CRITERIA_ID_RANGE_CONNECT_MODE_LB, UTL_CRITERION_SCALAR, PRconnectModeLb);
  criteriaWf.AddInt(CRITERIA_ID_WF_RESOLUTION, UTL_CRITERION_SCALAR, PRresolution);
  criteriaWf.AddUnsigned(CRITERIA_ID_WF_POINTS, UTL_CRITERION_SCALAR);
  criteriaWf.AddUnsigned(CRITERIA_ID_WF_AVERAGE, UTL_CRITERION_SCALAR);
#endif
}

bool DIGMW_PR_PREPARE::Validate(utl_IPinML const &pins, int const &value) const
{
Region_Timer rt("DIGMW_PR_PREPARE::Validate", __FILE__, __LINE__, 0);
  // Iterate through selected waveforms
  utl_IPinMLIter pinItr;
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  bool isWaveformPass = true;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  while (waveform) {
    // validate only waveforms with DIGMW pins
    // get pins, filtered by hardware type DIGMW
    utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
    wpins.DisableInvalidPins();
    wpins.SetFilter(utl_HWAttr(DIGMW_DRIVER::GetHardwareType()));
    if (!isAnyFilteredPin(wpins)) { // no DIGMW pins for this waveform
      // Next waveform
      waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
      continue;
    }

    // validate waveform type
    UTL_DSP_ARBITRARY_WAVEFORM *arbWaveform(dynamic_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveform));
    bool isComplex(arbWaveform != NULL && arbWaveform->IsComplex());
    if (arbWaveform == NULL || isComplex) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "Only Real Arbitrary Waveform is supported",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Waveform Name", StringS(waveform->GetName()),
        __FILE__, __LINE__);
      isWaveformPass =  false;
    }
    else {
      bool isPass = true;

      // atomic validation
      // all below depends on Resolution which must be validated and set first
      // Resolution dependance resolved in each property validate
      // Note that this should be done through the property manager so that
      // it can save the values into the property cache in the event of
      // data entry when Write() will not be called.
      // Must validate with xxxM1D because sample rate is a M1D property
      // what about validate all wf data within range? validate here or at load wf?
      int numPins = wpins.GetNumPins();
      DSPFilterTypeS bandReject(waveform->GetBandRejectFilter());
      isPass &= validatePoints(wpins, waveform);
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_SAMPLE_RATE, wpins, FloatM1D(numPins, waveform->GetSampleRate()));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_BAND_REJECT_FILTER, wpins, DSPFilterTypeM1D(numPins, static_cast<DSP_FILTER_TYPE>(waveform->GetBandRejectFilter())));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_FILTER, wpins, DSPFilterTypeM1D(numPins, static_cast<DSP_FILTER_TYPE>(waveform->GetFilter())));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_FILTER_FREQUENCY, wpins, FloatM1D(numPins, waveform->GetFilterFrequency()));
      isPass &= propMgr->ValidateProperty(UTL_DSP_PR_RANGE, wpins, FloatM1D(numPins, waveform->GetRange()));
      if (!isPass) {
        // Next waveform
        waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
        isWaveformPass =  false;
        continue;
      }
      else if (DSP_FILTER_BAND_REJECT == bandReject) {
        // SPR152656 : use serializer here because it is faster than existing code
        // time debug and serializer code in digmw.cpp@@/main/UTL_integration/U1709_integration/dlam_U1709_152656/8
        // results in ~dlam/tp/SPR152656/mwPte/SPR152656pte.xlsx sheet validateBandReject
        // dspDigmwEUT: 2 sites case: serializer is faster than nofault and broadcast (per pin loop case not tested) >3us
        // mwPte: 1,4,8 sites cases: not tested (band reject no selected)
        bool isPass = true;
        UTL_SERIALIZER serializer(wpins, criteriaResHS);
        UTL_SERIALIZER_DMD_ITER itr(serializer, 0/*dmdInstrument*/);
        //for (auto const serMode : serModes)
        //  for (itr.Begin(serMode, false); !itr.End(); ++itr)
        for (int idx(0); isPass && idx < 2; ++idx)
          for (itr.Begin(serModes[idx], false); isPass && !itr.End(); ++itr)
            // CRITERIA_ID_RES_HS is a constant HR criteria thus serializer iterates only through res HS only
            isPass =  false;
        if (!isPass) {
          isWaveformPass =  false;
          // Next waveform
          waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
            "Band Reject Filter can only be use with High Resolution (not High Speed)",
            NO_SITES,
            bandReject,
            __FILE__, __LINE__);
          continue;
        }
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

bool DIGMW_PR_PREPARE::validatePoints(utl_IPinML const &pins, UTL_DSP_WAVEFORM const *const waveform) const
{
  // validate if #pts exceed hw capacity (hf: 2M, lf: 1M)
  // SPR152656 : do not use serializer here because it is slower than existing code
  // time debug and serializer code in digmw.cpp@@/main/UTL_integration/U1709_integration/dlam_U1709_152656/7
  // results in ~dlam/tp/SPR152656/mwPte/SPR152656pte.xlsx sheet validatePoints
  // dspDigmwEUT: 2 sites case: serializer is slower than nofault and broadcast (per pin loop case not tested) >3us
  // mwPte: 1,4,8 sites cases: serializer is slower than nofault >1.5us, pte about the same
  utl_IPinMLIter pinItr;
  DSPResolutionM1D resolutionM1D;
  UnsignedM const &lengthM(waveform->GetPoints());
  UnsignedM const &averageM(waveform->GetUTPAverages());
  if (PRresolution->GetScalar(pins, resolutionM1D) &&
      lengthM.GetDataConfig() == SV_SCALAR_S &&
      averageM.GetDataConfig() == SV_SCALAR_S) {
    DSP_RESOLUTION resolution = resolutionM1D.GetScalarValue();
    bool isResolutionHR(DSP_RESOLUTION_HR == resolution);
    unsigned long length = lengthM.GetScalarValue();

    if (!isResolutionHR && (length % 2)) {
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
        "In HS resolution, Number of points must be even",
        *propMgr->GetCurrentPins(), NO_SITES,
        "Waveform Name", StringS(waveform->GetName()),
        propMgr->GetPropertyName(UTL_DSP_PR_POINTS), UnsignedS(length),
        propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(resolution),
        __FILE__, __LINE__);
      return false;
    }

    length *= averageM.GetScalarValue();

    unsigned long const maxPoints((isResolutionHR) ? 1 << 20 : 1 << 21);
    if (!length || length > maxPoints) {
      UTL_ErrorValueList errors;
      errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(waveform->GetName())));
      errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_POINTS), UnsignedS(lengthM.GetScalarValue())));
      errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_UTP_AVERAGES), UnsignedS(averageM.GetScalarValue())));
      errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(resolution)));
      errors.push_back(UTL_ErrorValueInfo("Capture Length", UnsignedS(length)));
      errors.push_back(UTL_ErrorValueInfo("Min", UnsignedS((isResolutionHR) ? 1 : 2)));
      errors.push_back(UTL_ErrorValueInfo("Max", UnsignedS(maxPoints)));
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Number of points out of range",
        *propMgr->GetCurrentPins(), NO_SITES, errors, __FILE__, __LINE__);
      return false;
    }
  }
  else {
    utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
    utl_IRUnsignedMIter lenItr(lengthM, pinItr);
    utl_IRUnsignedMIter averageItr(averageM, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
      bool isResolutionHR(DSP_RESOLUTION_HR == *resItr);
      if (!isResolutionHR && (*lenItr % 2)) {
        UTL_ReportError(UTL_ERR_INVALID_SETUP,
          "In HS resolution, Number of points must be even",
          *pinItr,
          "Waveform Name", StringS(waveform->GetName()),
          propMgr->GetPropertyName(UTL_DSP_PR_POINTS), UnsignedS(*lenItr),
          propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr),
          __FILE__, __LINE__);
        return false;
      }

      unsigned long const length(*lenItr * *averageItr);

      unsigned long const maxPoints((isResolutionHR) ? 1 << 20 : 1 << 21);
      if (!length || length > maxPoints) {
        UTL_ErrorValueList errors;
        errors.push_back(UTL_ErrorValueInfo("Waveform Name", StringS(waveform->GetName())));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_POINTS), UnsignedS(*lenItr)));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_UTP_AVERAGES), UnsignedS(*averageItr)));
        errors.push_back(UTL_ErrorValueInfo(propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(*resItr)));
        errors.push_back(UTL_ErrorValueInfo("Capture Length", UnsignedS(length)));
        errors.push_back(UTL_ErrorValueInfo("Min", UnsignedS((isResolutionHR) ? 1 : 2)));
        errors.push_back(UTL_ErrorValueInfo("Max", UnsignedS(maxPoints)));
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Number of points out of range",
          *pinItr, errors, __FILE__, __LINE__);
        return false;
      }
    }
  }
  return true;
}

void DIGMW_PR_PREPARE::Write(utl_IPinML const &pins, int const &)
{
  Region_Timer rt("DIGMW_PR_PREPARE::Write", __FILE__, __LINE__, 0);
  // TODO no write for band reject
  // TODO, write for filter type? generic getFilter only get from waveform, not cache, how to handle noop values?

#ifdef DIGMW_DEBUG
  std::cout << "\nDIGMW_PR_PREPARE" << std::endl;
#endif
  // Warning: sample rate validation done in resolveDdsClock, thus return if fail
  if (!DMD_MWClock::instance()->resolveDdsClock())
    return;

  eraseMeasWaveform(0);
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  utl_IPinMLIter pinItr;
  delay = 0;
  bool const measInvertInit(PRmeasInvertFlag->GetInitValue());
  // Iterate through selected waveforms
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  while (waveform) {
    // write only waveforms with DIGMW pins
    // get pins, filtered by hardware type DIGMW
    utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
    wpins.DisableInvalidPins();
    wpins.SetFilter(utl_HWAttr(DIGMW_DRIVER::GetHardwareType()));
    if (!isAnyFilteredPin(wpins)) { // !UTL_DSP_ARBITRARY_WAVEFORM || isComplex already checked in Validate
      // Next waveform
      waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
      continue;
    }

#ifdef SER_COMBINE
    FloatM const &sampleRateM(waveform->GetSampleRate());
    DSPFilterTypeS const &filterTypeS(waveform->GetFilter());
    DSPFilterTypeS const &bandRejectS(waveform->GetBandRejectFilter());
    FloatM const &filterFreqM(waveform->GetFilterFrequency());
    FloatM const &rangeM(waveform->GetRange());
    UnsignedM const &lengthM(waveform->GetPoints());
    UnsignedM const &averageM(waveform->GetUTPAverages());

    MeasSetting *measSetting(new MeasSetting(waveform->GetName()));
    measWaveforms.insert(std::make_pair(waveform, measSetting));
    CSCMultiWaveArbitraryWave *dmdArbi(measSetting->getWave());
    UTL_SERIALIZER serializer(wpins, criteria);

    DMD_MWClock *const mwClock(DMD_MWClock::instance());
    bool const noOpFilterType(DSP_FILTER_BYPASS != filterTypeS && DSP_FILTER_LOW_PASS != filterTypeS);
    DSP_FILTER_TYPE const filterTypeInit(PRfilterType->GetInitValue());
    double const filterFreqInit(PRfilterFreq->GetInitValue());
    FloatM1D rateM1D(UTL_VOID), freqM1D(UTL_VOID);
    bool const isRTVrate(UTL_VOID != sampleRateM),  isRTVfreq(UTL_VOID != filterFreqM);
    if (isRTVrate) {
      rateM1D = FloatM1D(pins.GetNumPins(), sampleRateM);
      serializer.SetDouble(CRITERIA_ID_SAMPLE_RATE, rateM1D);
    }
    if (isRTVfreq) {
      freqM1D = FloatM1D(pins.GetNumPins(), filterFreqM);
      serializer.SetDouble(CRITERIA_ID_FILTER_FREQUENCY, freqM1D);
    }

    FloatM1D rangeM1D(UTL_VOID);
    bool const isRTVrange(UTL_VOID != rangeM);
    if (isRTVrange) {
      rangeM1D = FloatM1D(pins.GetNumPins(), rangeM);
      serializer.SetDouble(CRITERIA_ID_RANGE, rangeM1D);
    }

    UnsignedM1D lengthM1D(UTL_VOID), averageM1D(UTL_VOID);
    bool const isRTVpoints(UTL_VOID != lengthM);
    if (isRTVpoints) {
      lengthM1D = UnsignedM1D(wpins.GetNumPins(), lengthM);
      serializer.SetUnsigned(CRITERIA_ID_POINTS, lengthM1D);
    }
    bool const isRTVaverage(UTL_VOID != averageM);
    if (isRTVaverage) {
      averageM1D = UnsignedM1D(wpins.GetNumPins(), averageM);
      serializer.SetUnsigned(CRITERIA_ID_AVERAGE, averageM1D);
    }

    UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
    for (int idx(0); idx < 2; ++idx)
      for (itr.Begin(serModes[idx], false); !itr.End(); ++itr) {
        // serializer guarantees all rsrcs in loop are within the same segment
        bool const isResolutionHR(DSP_RESOLUTION_HR == itr.GetOldIntValue(CRITERIA_ID_RESOLUTION));
        utl_IPinML ipins(itr.GetIPinML());

        BoolM1D cacheDirtyM1D(ipins.GetNumPins(), false);
        PRresolution->GetCacheDirty(ipins, cacheDirtyM1D);
        bool isHS2HR(cacheDirtyM1D.AnyEqual(true));
        double sampleClock(0.0), pllClockFreq(0.0), sampleRate(0.0), filter(0.0), digitalFilter(0.0);
        unsigned osr(0), divider(0);
        DSPFilterTypeS filterType(filterTypeS);
        if (isRTVrate || isRTVfreq || isHS2HR) { // writeSampleRateAndFilter
          bool const isDDS2(DSP_CLOCK_REF_DDS2 == itr.GetOldIntValue(CRITERIA_ID_SAMPLE_CLOCK_REF));
          int const refIdx((isDDS2) ? 1 : 0);
          int slot(itr.GetPinSRec().GetBoardSlot());
          osr = itr.GetOldUnsignedValue(CRITERIA_ID_OSR);
          double const rate(itr.GetNewDoubleValue(CRITERIA_ID_SAMPLE_RATE));
          double const freq(itr.GetNewDoubleValue(CRITERIA_ID_FILTER_FREQUENCY));
          filter = convertFilter(isResolutionHR, freq);

          sampleClock = (isResolutionHR) ? rate * osr : rate; // intended sample clock
          double const ddsClock(mwClock->getDdsClock(refIdx, slot));
          divider = static_cast<unsigned>(dds2pll(ddsClock) / sampleClock + 0.5);
          pllClockFreq = dds2pll(ddsClock);
          sampleClock = pllClockFreq / divider; // hw sample clock divided from dds
          sampleRate = sampleClock;
          if (isResolutionHR)
            sampleRate /= osr;

          CSC::DMD::CSCFilterTypeSettings filterMode(convertFilterMode(filterType, freq, sampleRate, isResolutionHR, digitalFilter));

          // TODO for now auto will select CLOCK_1
          CSC::DMD::CSCClockSelection dmdRef((isDDS2) ? CSC::DMD::CLOCK_2 : CSC::DMD::CLOCK_1);

          csc::SignalID sigrefID(itr.GetSignalID(DIGMW_DRIVER::GetHardwareType()));
          try {
            // TODO: dds and clock disabled priorly? who does it? as part of sot/eot?
            // setup DDS clock if not set yet
            if (!mwClock->isDdsClockSet(refIdx, slot)) {
              if (dmdInstrument != NULL) {
                dmdInstrument->dds()->powerUpRefClock(sigrefID, dmdRef, true);
                dmdInstrument->dds()->setRefFrequency(sigrefID, dmdRef, ddsClock);
              }
              mwClock->ddsClockIsSet(refIdx, slot);
            }

            // equivalent of is HR and cache dirty == switch from HS to HR
            if (isResolutionHR && isHS2HR) {
              // To ensure that clock properly switch to LF (from HF), both HF and LF ADC clock must be running, switch should be done at 20MHz (max for LF ADC clock) and LF ADC reseted as it may have been in an unknown state.
              // Notice that LF ADC registers (OSR and LF reset) are responding only if LF ADC clock is active and valid.
              // Notice that LF ADC clock can never be turned off, (writing registers may affect something in FPGA but LF ADC is always running, feeded with programmed clock). Thus when using HF ADC with HF clock, LF AC gets same clock (may be invalid for its range) and may end up in unknown invalid state.
              unsigned const dividerSwitch(static_cast<unsigned>(dds2pll(ddsClock) / 20e6 + 0.5));
              if (dmdInstrument != NULL) {
                dmdInstrument->clock()->setClockDivider(sigrefID, dmdRef, dividerSwitch);
                dmdInstrument->clock()->setClockEnable(sigrefID, true);
                delayMgr->Wait(2e-6); // give time for enable to propogate to IC; replace by blocking read (wait(reg tag is not the same))
                dmdInstrument->setAcpHfClock(sigrefID, true); // make sure HF clock is enabled
                dmdInstrument->setAcpClockPath(sigrefID, CSC::DMD::LOW_FREQUENCY); // must be called prior to setAcpLfClock(true)
                dmdInstrument->setAcpLfClock(sigrefID, true);
                dmdInstrument->setAcpHfClock(sigrefID, false);

                dmdInstrument->resetAcpLf(sigrefID); // LF ADC may have been in an unknown state, thus reset it
                delayMgr->Wait(1e-3); // replace by blocking read (wait(reg tag is not the same))
                dmdInstrument->powerUpLf(sigrefID, true); // after reset, reinit LF ADC registers (LF ADC clock being active and valid)
                delayMgr->Wait(1e-3); // blocking read (wait(reg tag is not the same)) + wait
              }
              /* clear dirty flag done later to safe 1 PARALLEL_GROUPS loop
              if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
                for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr)
                  PRresolution->SetCache((*pinItr).GetInstance(), DSP_RESOLUTION_HR); // clear dirty flag
              else
                PRresolution->SetCache(itr.GetPinSRec().GetInstance(), DSP_RESOLUTION_HR); // clear dirty flag
              */
#ifdef DIGMW_DEBUG
              static int cnt = 0;
              std::cout << (++cnt) << ": HS->HR inst={";
              if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
                for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
                  if (pinItr != ipins.Begin())
                    std::cout << ',';
                  std::cout << (*pinItr).GetInstance();
                }
              else
                std::cout << itr.GetPinSRec().GetInstance();
              std::cout << "}, osr=" << osr << std::endl;
#endif
            }

            // setup divider per pin
            if (dmdInstrument != NULL) {
              dmdInstrument->clock()->setClockDivider(sigrefID, dmdRef, divider);
              dmdInstrument->clock()->setClockEnable(sigrefID, true);
              delayMgr->Wait(2e-6); // give time for enable to propogate to IC
              if (isResolutionHR)
                dmdInstrument->setAcpLfClock(sigrefID, true);
              else
                dmdInstrument->setAcpHfClock(sigrefID, true);
              dmdInstrument->enableOutputClock(sigrefID, true);
            }
            // setup filter
            if (isResolutionHR) {
              if (DSP_FILTER_BAND_REJECT == bandRejectS) {
                if (dmdInstrument != NULL)
                  dmdInstrument->setAcpLfLowPassFilter(sigrefID, CSC::DMD::NOTCH);
                // band reject wins
                filterType = DSP_FILTER_BYPASS;
                filter = MW_FILTER_DEF;
                digitalFilter = MW_FILTER_DEF;
              }
              else {
                // set digital filter
                dmdInstrument->setAcpLfOSRMode(sigrefID, osr, filterMode);

                // set analog filter
                if (DSP_FILTER_LOW_PASS == filterType) {
                  CSC::DMD::CSCFilterSelections filterSelect(convertFilterHr(filter));
                  if (dmdInstrument != NULL)
                    dmdInstrument->setAcpLfLowPassFilter(sigrefID, filterSelect);
                  if (filterSelect == CSC::DMD::BYPASS)
                    filterType = DSP_FILTER_BYPASS;
                  if (digitalFilter < filter)
                    filter = digitalFilter; // digital filter wins
                }
                else if (DSP_FILTER_BYPASS == filterType) {
                  if (dmdInstrument != NULL)
                    dmdInstrument->setAcpLfLowPassFilter(sigrefID, CSC::DMD::BYPASS);
                  filter = digitalFilter; // digital filter wins
                }
              }
            }
            else {
              if (DSP_FILTER_LOW_PASS == filterType) {
                CSC::DMD::CSCFilterSelections filterSelect(convertFilterHs(filter));
                if (dmdInstrument != NULL)
                  dmdInstrument->setAcpHfLowPassFilter(sigrefID, filterSelect);
                if (filterSelect == CSC::DMD::BYPASS)
                  filterType = DSP_FILTER_BYPASS; // filter is set to max already
              }
              else if (DSP_FILTER_BYPASS == filterType) {
                if (dmdInstrument != NULL)
                  dmdInstrument->setAcpHfLowPassFilter(sigrefID, CSC::DMD::BYPASS);
                filter = MW_FILTER_DEF; // need to set filter to max if filter type is bypass
              }
            }
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(UTL_DSP_PR_SAMPLE_RATE), FloatS(sampleRate),
            propMgr->GetPropertyName(UTL_DSP_PR_FILTER), filterType,
            propMgr->GetPropertyName(UTL_DSP_PR_FILTER_FREQUENCY), FloatS(freq));
          if (delay < DELAY_DDS)
            delay = DELAY_DDS;
          if (delay < DELAY_REED_CLOSE)
            delay = DELAY_REED_CLOSE;
        }

        double hwrange(0.0), hwrangeOld(0.0);
        if (isRTVrange) {
          hwrange = convertRange(isResolutionHR, itr.GetNewDoubleValue(CRITERIA_ID_RANGE));
          hwrangeOld = itr.GetOldDoubleValue(CRITERIA_ID_RANGE_CACHE);
          if (hwrangeOld != hwrange) { // writeRange
            // get signal per pingroup (for this instrument only) for broadcasting
            csc::SignalID sigrefID(itr.GetSignalID(DIGMW_DRIVER::GetHardwareType()));
            try {
              // mode DSP_MODE_DIFF can only be exclusively in PRconnectModeDut or PRconnectModeLb
              // if DSP_MODE_DIFF is not found, all is DSP_MODE_SE
              // else use DSP_MODE_DIFF wherever it was found
              CSC::DMD::CSCChannelConfiguration dmdMode((DSP_MODE_DIFF == itr.GetOldIntValue(CRITERIA_ID_CONNECT_MODE_DUT) ||
                                                         DSP_MODE_DIFF == itr.GetOldIntValue(CRITERIA_ID_CONNECT_MODE_LB)) ? CSC::DMD::DIFFERENTIAL : CSC::DMD::SINGLE_ENDED);
              if (dmdInstrument != NULL) {
                if (isResolutionHR)
                  dmdInstrument->setAcpLfRange(sigrefID, hwrange, dmdMode);
                else
                  dmdInstrument->setAcpHfRange(sigrefID, hwrange, dmdMode);
              }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
                                      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(itr.GetOldIntValue(CRITERIA_ID_RESOLUTION)),
                                      propMgr->GetPropertyName(UTL_DSP_PR_RANGE), rangeM);
            if (delay < DELAY_REED_CLOSE)
              delay = DELAY_REED_CLOSE;
          }
        }

        if (isRTVpoints || isRTVaverage) { // perform wf stuff
          CSC::DMD::CSCSignalPath const path((isResolutionHR) ? CSC::DMD::LOW_FREQUENCY : CSC::DMD::HIGH_FREQUENCY);
          unsigned long length(itr.GetNewIntValue(CRITERIA_ID_POINTS));
          if (!isResolutionHR && length % 1) // work-around floor() in createWaveform in HS
            ++length;
          length *= itr.GetNewIntValue(CRITERIA_ID_AVERAGE);

          // No redundancy check as values are not cached
          // Still worth handling scalar case for HW broadcasting
          // get signal per pingroup (for this instrument only) for broadcasting
          csc::SignalID sigrefID(itr.GetSignalID(DIGMW_DRIVER::GetHardwareType()));
          try {
            dmdArbi->setPath(path);
            // in HF num points should be odd
            dmdArbi->setLength(length); // no default
            // use ctor default for amplitude, increment, offset
            // no default for range but it will be set by Memory()->getWaveform()
            if (dmdInstrument != NULL)
              dmdInstrument->memory()->createWaveform(sigrefID, dmdArbi);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
            "Property", this->GetName(),
            "Waveform Name", StringS(waveform->GetName()),
            propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(itr.GetOldIntValue(CRITERIA_ID_RESOLUTION)),
            "Capture Length", UnsignedS(length));
          measSetting->addSignal(path, sigrefID);
        }

        // Need to update the cache AFTER a successful write to the hw
        if (isRTVrate || isRTVfreq || isRTVrange)
          if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
            for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
              int const inst((*pinItr).GetInstance());
              if (isRTVrate || isRTVfreq) {
                if (isResolutionHR && isHS2HR)
                  PRresolution->SetCache(inst, DSP_RESOLUTION_HR); // clear dirty flag
                PRsampleRate->SetCache(inst, sampleRate);
                PRoutputClockFreq->SetCache(inst, sampleClock);
                PRclockRefFreq->SetCache(inst, pllClockFreq);
                PRdividerValue->SetCache(inst, divider);
                PRdecimationRatio->SetCache(inst, osr);
                PRdigitalFilter->SetCache(inst, digitalFilter);
                if (noOpFilterType) {
                  PRfilterType->SetCache(inst, filterTypeInit);
                  PRfilterFreq->SetCache(inst, filterFreqInit);
                }
                else {
                  PRfilterType->SetCache(inst, filterType);
                  PRfilterFreq->SetCache(inst, filter);
                }
                if (isResolutionHR)
                  PRfilterBandReject->SetCache(inst, bandRejectS);
#ifdef DIGMW_DEBUG
                std::cout << "D: inst=" << inst << ((isResolutionHR) ? " HR" : " HS");
                PRINT_CACHE_2(PRsampleRate, inst, true);
                PRINT_CACHE_8(PRclockRefFreq, inst, false);
                PRINT_CACHE_2(PRdividerValue, inst, false);
                PRINT_CACHE_2(PRoutputClockFreq, inst, false);
                PRINT_CACHE_2(PRdecimationRatio, inst, false);
                std::cout << std::endl;
#endif
              }
              if (isRTVrange && hwrangeOld != hwrange)
                PRrange->SetCache(inst, hwrange);
            }
          }
          else {
            int const inst(itr.GetPinSRec().GetInstance());
            if (isRTVrate || isRTVfreq) {
              if (isResolutionHR && isHS2HR)
                PRresolution->SetCache(inst, DSP_RESOLUTION_HR); // clear dirty flag
              PRsampleRate->SetCache(inst, sampleRate);
              PRoutputClockFreq->SetCache(inst, sampleClock);
              PRclockRefFreq->SetCache(inst, pllClockFreq);
              PRdividerValue->SetCache(inst, divider);
              PRdecimationRatio->SetCache(inst, osr);
              PRdigitalFilter->SetCache(inst, digitalFilter);
              if (noOpFilterType) {
                PRfilterType->SetCache(inst, filterTypeInit);
                PRfilterFreq->SetCache(inst, filterFreqInit);
              }
              else {
                PRfilterType->SetCache(inst, filterType);
                PRfilterFreq->SetCache(inst, filter);
              }
              if (isResolutionHR)
                PRfilterBandReject->SetCache(inst, bandRejectS);
#ifdef DIGMW_DEBUG
              std::cout << "D: inst=" << inst << ((isResolutionHR) ? " HR" : " HS");
              PRINT_CACHE_2(PRsampleRate, inst, true);
              PRINT_CACHE_8(PRclockRefFreq, inst, false);
              PRINT_CACHE_2(PRdividerValue, inst, false);
              PRINT_CACHE_2(PRoutputClockFreq, inst, false);
              PRINT_CACHE_2(PRdecimationRatio, inst, false);
              std::cout << std::endl;
#endif
            }
            if (isRTVrange && hwrangeOld != hwrange)
              PRrange->SetCache(inst, hwrange);
          }
      }
#else
    writeSampleRateAndFilter(
      wpins,
      waveform->GetSampleRate(),
      waveform->GetFilter(),
      waveform->GetBandRejectFilter(),
      waveform->GetFilterFrequency());

    writeRange(wpins, waveform->GetRange());

    UnsignedM const &lengthM(waveform->GetPoints());
    UnsignedM const &averageM(waveform->GetUTPAverages());

    MeasSetting *measSetting = new MeasSetting(waveform->GetName());
    measWaveforms.insert(std::make_pair(waveform, measSetting));
    CSCMultiWaveArbitraryWave *dmdArbi = measSetting->getWave();

    UTL_SERIALIZER serializer(wpins, criteriaWf);
    UnsignedM1D lengthM1D(UTL_VOID), averageM1D(UTL_VOID);
    if (UTL_VOID != lengthM) {
      lengthM1D = UnsignedM1D(wpins.GetNumPins(), lengthM);
      serializer.SetUnsigned(CRITERIA_ID_WF_POINTS, lengthM1D);
    }
    if (UTL_VOID != averageM) {
      averageM1D = UnsignedM1D(wpins.GetNumPins(), averageM);
      serializer.SetUnsigned(CRITERIA_ID_WF_AVERAGE, averageM1D);
    }
    UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
    for (itr.Begin(); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      bool const isResolutionHR(DSP_RESOLUTION_HR == itr.GetOldIntValue(CRITERIA_ID_WF_RESOLUTION));
      CSC::DMD::CSCSignalPath const path((isResolutionHR) ? CSC::DMD::LOW_FREQUENCY : CSC::DMD::HIGH_FREQUENCY);
      unsigned long length(itr.GetNewIntValue(CRITERIA_ID_WF_POINTS));
      if (!isResolutionHR && length % 1) // work-around floor() in createWaveform in HS
        ++length;
      length *= itr.GetNewIntValue(CRITERIA_ID_WF_AVERAGE);

      // No redundancy check as values are not cached
      // Still worth handling scalar case for HW broadcasting
      // get signal per pingroup (for this instrument only) for broadcasting
      csc::SignalID sigrefID(itr.GetSignalID(DIGMW_DRIVER::GetHardwareType()));
      try {
        dmdArbi->setPath(path);
        // in HF num points should be odd
        dmdArbi->setLength(length); // no default
        // use ctor default for amplitude, increment, offset
        // no default for range but it will be set by Memory()->getWaveform()
        if (dmdInstrument != NULL)
          dmdInstrument->memory()->createWaveform(sigrefID, dmdArbi);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        "Property", this->GetName(),
        "Waveform Name", StringS(waveform->GetName()),
        propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(itr.GetOldIntValue(CRITERIA_ID_WF_RESOLUTION)),
        "Capture Length", UnsignedS(length));
      measSetting->addSignal(path, sigrefID);
    }
#endif

    for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
      // set waveform as prepared
      waveform->SetStatus((*pinItr).GetPgid(), (*pinItr).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
      // clear measure invert flags
      PRmeasInvertFlag->SetCache((*pinItr).GetInstance(), measInvertInit);
    }
#ifdef DIGMW_DEBUG
    std::cout << "at end" << measWaveforms;
#endif

    // Next waveform
    waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
  }
  if (delay)
    delayMgr->QueueSystemDelay(delay);
}
#ifndef SER_COMBINE
void DIGMW_PR_PREPARE::writeSampleRateAndFilter(
  utl_IPinML const &pins,
  FloatM const &sampleRateM,
  DSPFilterTypeS const &filterTypeS,
  DSPFilterTypeS const &bandRejectS,
  FloatM const &filterFreqM)
{
  utl_IPinMLIter pinItr;
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  DMD_MWClock *const mwClock(DMD_MWClock::instance());
  bool const noOpFilterType(DSP_FILTER_BYPASS != filterTypeS && DSP_FILTER_LOW_PASS != filterTypeS);
  DSP_FILTER_TYPE const filterTypeInit(PRfilterType->GetInitValue());
  double const filterFreqInit(PRfilterFreq->GetInitValue());

  FloatM1D rateM1D(UTL_VOID), freqM1D(UTL_VOID);
  UTL_SERIALIZER serializer(pins, criteriaRateFilter);
  if (UTL_VOID != sampleRateM) {
    rateM1D = FloatM1D(pins.GetNumPins(), sampleRateM);
    serializer.SetDouble(CRITERIA_ID_RATE_FILTER_SAMPLE_RATE, rateM1D);
  }
  if (UTL_VOID != filterFreqM) {
    freqM1D = FloatM1D(pins.GetNumPins(), filterFreqM);
    serializer.SetDouble(CRITERIA_ID_RATE_FILTER_FREQUENCY, freqM1D);
  }
  UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
  //for (auto const serMode : serModes)
  //  for (itr.Begin(serMode, false); !itr.End(); ++itr) {
  for (int idx(0); idx < 2; ++idx)
    for (itr.Begin(serModes[idx], false); !itr.End(); ++itr) {
      // serializer guarantees all rsrcs in loop are within the same segment
      bool const isDDS2(DSP_CLOCK_REF_DDS2 == itr.GetOldIntValue(CRITERIA_ID_RATE_FILTER_SAMPLE_CLOCK_REF));
      int const refIdx((isDDS2) ? 1 : 0);
      int slot(itr.GetPinSRec().GetBoardSlot());
      bool const isResolutionHR(DSP_RESOLUTION_HR == itr.GetOldIntValue(CRITERIA_ID_RATE_FILTER_RESOLUTION));
      unsigned int const osr(itr.GetOldUnsignedValue(CRITERIA_ID_RATE_FILTER_OSR));
      double const rate(itr.GetNewDoubleValue(CRITERIA_ID_RATE_FILTER_SAMPLE_RATE));
      double const freq(itr.GetNewDoubleValue(CRITERIA_ID_RATE_FILTER_FREQUENCY));
      double filter(convertFilter(isResolutionHR, freq));
      DSPFilterTypeS filterType(filterTypeS);

      double sampleClock((isResolutionHR) ? rate * osr : rate);
      double const ddsClock(mwClock->getDdsClock(refIdx, slot));
      unsigned const divider(static_cast<unsigned>(dds2pll(ddsClock) / sampleClock + 0.5));
      double const pllClockFreq(dds2pll(ddsClock));
      sampleClock = pllClockFreq / divider;
      double sampleRate(sampleClock);
      if (isResolutionHR)
        sampleRate /= osr;

      double digitalFilter;
      CSC::DMD::CSCFilterTypeSettings filterMode(convertFilterMode(filterType, freq, sampleRate, isResolutionHR, digitalFilter));

      // TODO for now auto will select CLOCK_1
      CSC::DMD::CSCClockSelection dmdRef((isDDS2) ? CSC::DMD::CLOCK_2 : CSC::DMD::CLOCK_1);

      csc::SignalID sigrefID(itr.GetSignalID(DIGMW_DRIVER::GetHardwareType()));
      try {
        // TODO: dds and clock disabled priorly? who does it? as part of sot/eot?
        // setup DDS clock if not set yet
        if (!mwClock->isDdsClockSet(refIdx, slot)) {
          if (dmdInstrument != NULL) {
            dmdInstrument->dds()->powerUpRefClock(sigrefID, dmdRef, true);
            dmdInstrument->dds()->setRefFrequency(sigrefID, dmdRef, ddsClock);
          }
          mwClock->ddsClockIsSet(refIdx, slot);
        }

        // equivalent of is HR and cache dirty == switch from HS to HR
        utl_IPinML ipins(itr.GetIPinML());
        BoolM1D cacheDirtyM1D(ipins.GetNumPins(), false);
        PRresolution->GetCacheDirty(ipins, cacheDirtyM1D);
        if (isResolutionHR && cacheDirtyM1D.AnyEqual(true)) {
          // To ensure that clock properly switch to LF (from HF), both HF and LF ADC clock must be running, switch should be done at 20MHz (max for LF ADC clock) and LF ADC reseted as it may have been in an unknown state.
          // Notice that LF ADC registers (OSR and LF reset) are responding only if LF ADC clock is active and valid.
          // Notice that LF ADC clock can never be turned off, (writing registers may affect something in FPGA but LF ADC is always running, feeded with programmed clock). Thus when using HF ADC with HF clock, LF AC gets same clock (may be invalid for its range) and may end up in unknown invalid state.
          unsigned const dividerSwitch(static_cast<unsigned>(dds2pll(ddsClock) / 20e6 + 0.5));
          if (dmdInstrument != NULL) {
              dmdInstrument->clock()->setClockDivider(sigrefID, dmdRef, dividerSwitch);
              dmdInstrument->clock()->setClockEnable(sigrefID, true);
              delayMgr->Wait(2e-6); // give time for enable to propogate to IC; replace by blocking read (wait(reg tag is not the same))
              dmdInstrument->setAcpHfClock(sigrefID, true); // make sure HF clock is enabled
              dmdInstrument->setAcpClockPath(sigrefID, CSC::DMD::LOW_FREQUENCY); // must be called prior to setAcpLfClock(true)
              dmdInstrument->setAcpLfClock(sigrefID, true);
              dmdInstrument->setAcpHfClock(sigrefID, false);

              dmdInstrument->resetAcpLf(sigrefID); // LF ADC may have been in an unknown state, thus reset it
              delayMgr->Wait(1e-3); // replace by blocking read (wait(reg tag is not the same))
              dmdInstrument->powerUpLf(sigrefID, true); // after reset, reinit LF ADC registers (LF ADC clock being active and valid)
              delayMgr->Wait(1e-3); // blocking read (wait(reg tag is not the same)) + wait
          }
          /* clear dirty flag done later to safe 1 PARALLEL_GROUPS loop
          if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
            for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr)
              PRresolution->SetCache((*pinItr).GetInstance(), DSP_RESOLUTION_HR); // clear dirty flag
          else
            PRresolution->SetCache(itr.GetPinSRec().GetInstance(), DSP_RESOLUTION_HR); // clear dirty flag
          */
#ifdef DIGMW_DEBUG
          static int cnt = 0;
          std::cout << (++cnt) << ": HS->HR inst={";
          if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS)
            for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
              if (pinItr != ipins.Begin())
                std::cout << ',';
              std::cout << (*pinItr).GetInstance();
            }
          else
            std::cout << itr.GetPinSRec().GetInstance();
          std::cout << "}, osr=" << osr << std::endl;
#endif
        }

        // setup divider per pin
        if (dmdInstrument != NULL) {
            dmdInstrument->clock()->setClockDivider(sigrefID, dmdRef, divider);
            dmdInstrument->clock()->setClockEnable(sigrefID, true);
            delayMgr->Wait(2e-6); // give time for enable to propogate to IC
            if (isResolutionHR)
              dmdInstrument->setAcpLfClock(sigrefID, true);
            else
              dmdInstrument->setAcpHfClock(sigrefID, true);
            dmdInstrument->enableOutputClock(sigrefID, true);
        }
        // setup filter
        if (isResolutionHR) {
          if (DSP_FILTER_BAND_REJECT == bandRejectS) {
            if (dmdInstrument != NULL)
              dmdInstrument->setAcpLfLowPassFilter(sigrefID, CSC::DMD::NOTCH);
            // band reject wins
            filterType = DSP_FILTER_BYPASS;
            filter = MW_FILTER_DEF;
            digitalFilter = MW_FILTER_DEF;
          }
          else {
            // set digital filter
            dmdInstrument->setAcpLfOSRMode(sigrefID, osr, filterMode);

            // set analog filter
            if (DSP_FILTER_LOW_PASS == filterType) {
              CSC::DMD::CSCFilterSelections filterSelect(convertFilterHr(filter));
              if (dmdInstrument != NULL)
                dmdInstrument->setAcpLfLowPassFilter(sigrefID, filterSelect);
              if (filterSelect == CSC::DMD::BYPASS)
                filterType = DSP_FILTER_BYPASS;
              if (digitalFilter < filter)
                filter = digitalFilter; // digital filter wins
            }
            else if (DSP_FILTER_BYPASS == filterType) {
              if (dmdInstrument != NULL)
                dmdInstrument->setAcpLfLowPassFilter(sigrefID, CSC::DMD::BYPASS);
              filter = digitalFilter; // digital filter wins
            }
          }
        }
        else {
          if (DSP_FILTER_LOW_PASS == filterType) {
            CSC::DMD::CSCFilterSelections filterSelect(convertFilterHs(filter));
            if (dmdInstrument != NULL)
              dmdInstrument->setAcpHfLowPassFilter(sigrefID, filterSelect);
            if (filterSelect == CSC::DMD::BYPASS)
              filterType = DSP_FILTER_BYPASS; // filter is set to max already
          }
          else if (DSP_FILTER_BYPASS == filterType) {
            if (dmdInstrument != NULL)
              dmdInstrument->setAcpHfLowPassFilter(sigrefID, CSC::DMD::BYPASS);
            filter = MW_FILTER_DEF; // need to set filter to max if filter type is bypass
          }
        }

        // Need to update the cache AFTER a successful write to the hw
        if (itr.GetCurrentMode() == UTL_SERIALIZER_ITER::PARALLEL_GROUPS) {
          for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            if (isResolutionHR && cacheDirtyM1D.AnyEqual(true))
              PRresolution->SetCache(inst, DSP_RESOLUTION_HR); // clear dirty flag
            PRsampleRate->SetCache(inst, sampleRate);
            PRoutputClockFreq->SetCache(inst, sampleClock);
            PRclockRefFreq->SetCache(inst, pllClockFreq);
            PRdividerValue->SetCache(inst, divider);
            PRdecimationRatio->SetCache(inst, osr);
            PRdigitalFilter->SetCache(inst, digitalFilter);
            if (noOpFilterType) {
              PRfilterType->SetCache(inst, filterTypeInit);
              PRfilterFreq->SetCache(inst, filterFreqInit);
            }
            else {
              PRfilterType->SetCache(inst, filterType);
              PRfilterFreq->SetCache(inst, filter);
            }
            if (isResolutionHR)
              PRfilterBandReject->SetCache(inst, bandRejectS);
#ifdef DIGMW_DEBUG
            std::cout << "D: inst=" << inst << ((isResolutionHR) ? " HR" : " HS");
            PRINT_CACHE_2(PRsampleRate, inst, true);
            PRINT_CACHE_8(PRclockRefFreq, inst, false);
            PRINT_CACHE_2(PRdividerValue, inst, false);
            PRINT_CACHE_2(PRoutputClockFreq, inst, false);
            PRINT_CACHE_2(PRdecimationRatio, inst, false);
            std::cout << std::endl;
#endif
          }
        }
        else {
          int const inst(itr.GetPinSRec().GetInstance());
          if (isResolutionHR && cacheDirtyM1D.AnyEqual(true))
            PRresolution->SetCache(inst, DSP_RESOLUTION_HR); // clear dirty flag
          PRsampleRate->SetCache(inst, sampleRate);
          PRoutputClockFreq->SetCache(inst, sampleClock);
          PRclockRefFreq->SetCache(inst, pllClockFreq);
          PRdividerValue->SetCache(inst, divider);
          PRdecimationRatio->SetCache(inst, osr);
          PRdigitalFilter->SetCache(inst, digitalFilter);
          if (noOpFilterType) {
            PRfilterType->SetCache(inst, filterTypeInit);
            PRfilterFreq->SetCache(inst, filterFreqInit);
          }
          else {
            PRfilterType->SetCache(inst, filterType);
            PRfilterFreq->SetCache(inst, filter);
          }
          if (isResolutionHR)
            PRfilterBandReject->SetCache(inst, bandRejectS);
#ifdef DIGMW_DEBUG
          std::cout << "D: inst=" << inst << ((isResolutionHR) ? " HR" : " HS");
          PRINT_CACHE_2(PRsampleRate, inst, true);
          PRINT_CACHE_8(PRclockRefFreq, inst, false);
          PRINT_CACHE_2(PRdividerValue, inst, false);
          PRINT_CACHE_2(PRoutputClockFreq, inst, false);
          PRINT_CACHE_2(PRdecimationRatio, inst, false);
          std::cout << std::endl;
#endif
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(UTL_DSP_PR_SAMPLE_RATE), FloatS(sampleRate),
        propMgr->GetPropertyName(UTL_DSP_PR_FILTER), filterType,
        propMgr->GetPropertyName(UTL_DSP_PR_FILTER_FREQUENCY), FloatS(freq))
      if (delay < DELAY_DDS)
        delay = DELAY_DDS;
      if (delay < DELAY_REED_CLOSE)
        delay = DELAY_REED_CLOSE;
  }
} // active sites restored in ~UTL_DMDSites

void DIGMW_PR_PREPARE::writeRange(utl_IPinML const &pins, FloatM const &rangeM)
{
  // SPR152656 : use serializer with promote here because it is faster than existing code
  // time debug and serializer with promote code in digmw.cpp@@/main/UTL_integration/U1709_integration/dlam_U1709_152656/11
  // time debug and serializer without promote code in digmw.cpp@@/main/UTL_integration/U1709_integration/dlam_U1709_152656/13
  // results in ~dlam/tp/SPR152656/mwPte/SPR152656pte.xlsx sheet writeRange
  // dspDigmwEUT: 2 sites case: serializer is >9us faster than broadcast (per pin loop case not tested)
  // mwPte: 1,4,8 sites cases: serializer is >9us faster than broadcast, pte slightly worse (<1% lower with 4 sites)
  // serializer without promote is slightly faster with 1 site but mwPte does not show much difference
  // thus use serializer with promote for simplicity
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  // setup range
  UTL_SERIALIZER serializer(pins, criteriaRange);
  FloatM1D rangeM1D(UTL_VOID);
  if (UTL_VOID != rangeM) {
    rangeM1D = FloatM1D(pins.GetNumPins(), rangeM);

    // promote range
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter hwRangeItr(rangeM1D, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr)
      *hwRangeItr = convertRange(DSP_RESOLUTION_HR == PRresolution->GetCache((*pinItr).GetInstance()), *hwRangeItr);

    serializer.SetDouble(CRITERIA_ID_RANGE_RANGE, rangeM1D);
  }
  UTL_SERIALIZER_DMD_ITER itr(serializer, dmdInstrument);
  for (itr.Begin(); !itr.End(); ++itr) {
    bool const isResolutionHR(DSP_RESOLUTION_HR == itr.GetOldIntValue(CRITERIA_ID_RANGE_RESOLUTION));
    double range(itr.GetNewDoubleValue(CRITERIA_ID_RANGE_RANGE));

    // get signal per pingroup (for this instrument only) for broadcasting
    csc::SignalID sigrefID(itr.GetSignalID(DIGMW_DRIVER::GetHardwareType()));
    try {
      // mode DSP_MODE_DIFF can only be exclusively in PRconnectModeDut or PRconnectModeLb
      // if DSP_MODE_DIFF is not found, all is DSP_MODE_SE
      // else use DSP_MODE_DIFF wherever it was found
      CSC::DMD::CSCChannelConfiguration dmdMode((DSP_MODE_DIFF == itr.GetOldIntValue(CRITERIA_ID_RANGE_CONNECT_MODE_DUT) ||
                                                 (DSP_MODE_DIFF == itr.GetOldIntValue(CRITERIA_ID_RANGE_CONNECT_MODE_LB))) ? CSC::DMD::DIFFERENTIAL : CSC::DMD::SINGLE_ENDED);
      if (dmdInstrument != NULL) {
        if (isResolutionHR)
          dmdInstrument->setAcpLfRange(sigrefID, range, dmdMode);
        else
          dmdInstrument->setAcpHfRange(sigrefID, range, dmdMode);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(UTL_DSP_PR_RESOLUTION), DSPResolutionS(itr.GetOldIntValue(CRITERIA_ID_RANGE_RESOLUTION)),
      propMgr->GetPropertyName(UTL_DSP_PR_RANGE), rangeM);
    if (delay < DELAY_REED_CLOSE)
      delay = DELAY_REED_CLOSE;
  }
}
#endif
void DIGMW_PR_START::Write(utl_IPinML const &pins, int const &value)
{
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  utl_IPinMLIter pinItr;
  // no value thus always broadcast write
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  // get signal per pingroup (for this instrument only) for broadcasting
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
  try {
    // enable clocks
    DSPResolutionM1D resolutionM1D;
    if (PRresolution->GetScalar(pins, resolutionM1D)) {
        if (dmdInstrument != NULL) {
            if (DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue())
                dmdInstrument->setAcpLfClock(sigrefID, true);
            else
                dmdInstrument->setAcpHfClock(sigrefID, true);
        }
    }
    else {
      Region_Timer rt ("DIGMW_PR_START::Write site loop", __FILE__, __LINE__, 0);
      utl_IPinMLIter pinItr;
      utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
      UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          if (dmdInstrument != NULL) {
              if (DSP_RESOLUTION_HR == *resItr)
                  dmdInstrument->setAcpLfClock(sigrefID, true);
              else
                  dmdInstrument->setAcpHfClock(sigrefID, true);
          }
        }
    }
    if (dmdInstrument != NULL)
        dmdInstrument->enableOutputClock(sigrefID, true);

    delayMgr->Wait(DELAY_CLOCK);

#ifdef DIGMW_DEBUG
    std::cout << "\nDIGMW_PR_START\n" << measWaveforms;
#endif
    // Iterate through stored prepared waveforms
    for (MeasWaveformMap::const_iterator wtr(measWaveforms.begin()), wEnd(measWaveforms.end()); wtr != wEnd; ++wtr)
      wtr->second->armWaveSignals();
    if (dmdInstrument != NULL)
        dmdInstrument->startAcp(sigrefID);
  }
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(UTL_DSP_PR_START), UTL_VOID)
}

void DIGMW_PR_STOP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // no value thus always broadcast write
  CSCMultiWaveType *dmdInstrument(static_cast<CSCMultiWaveType *>(DIGMW_DRIVER::GetInstrumentPtr()));
  // get signal per pingroup (for this instrument only) for broadcasting
  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, DIGMW_DRIVER::GetHardwareType()));
  try {
    if (dmdInstrument != NULL) {
        dmdInstrument->stopAcp(sigrefID);
        dmdInstrument->enableOutputClock(sigrefID, false);
    }
    // disable clocks
    DSPResolutionM1D resolutionM1D;
    if (PRresolution->GetScalar(pins, resolutionM1D)) {
      if (dmdInstrument != NULL) {
          if (DSP_RESOLUTION_HR == resolutionM1D.GetScalarValue())
              dmdInstrument->setAcpLfClock(sigrefID, false);
          else
              dmdInstrument->setAcpHfClock(sigrefID, false);
      }
    }
    else {
      Region_Timer rt ("DIGMW_PR_STOP::Write site loop", __FILE__, __LINE__, 0);
      utl_IPinMLIter pinItr;
      utl_IREnumM1DIter resItr(resolutionM1D, pinItr);
      UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          if (dmdInstrument != NULL) {
              if (DSP_RESOLUTION_HR == *resItr)
                  dmdInstrument->setAcpLfClock(sigrefID, false);
              else
                  dmdInstrument->setAcpHfClock(sigrefID, false);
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
      Region_Timer rt ("DIGMW_PR_STOP::Write site loop", __FILE__, __LINE__, 0);
      utl_IPinMLIter pinItr;
      UTL_DMDSites sites(DIGMW_DRIVER::GetInstrumentPtr()); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next())
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          if (CONNECT_ON == PRtriggerStateStep->GetCache(inst)) {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            if (dmdInstrument != NULL)
                dmdInstrument->selectStepTrigger(sigrefID, CSC::DMD::TQ_DISABLE);
          }
        }
    }
  }
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
    propMgr->GetPropertyName(UTL_DSP_PR_STOP), UTL_VOID)
}

void DIGMW_GDT_Instrument::InitializeSpecific()
{
  char const xmlFile[] = "digmw.xml";

  // Register the GDT panel for the DIGMW
  RegisterPanel(DRIVER_NAME, DIGMW_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_DIGMW_Link1", xmlFile, DRIVER_NAME, GetHardwareType()));

  // Load the valid DIGMW enumerations for connect mode.
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 0, "DSP_MODE_SE", DSP_MODE_SE);
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_DUT, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);

  // Load the valid DIGMW enumerations for offset mode.
  LoadEnum(DSP_GDT_PR_OFFSET_MODE, 0, "DSP_OFFSET_GROUND", DSP_OFFSET_GROUND);

  // Load the valid DIGMW enumerations for clock source.
  LoadEnum(DSP_GDT_PR_CLOCK_SOURCE, 0, "DSP_CLOCK_INTERNAL", DSP_CLOCK_INTERNAL);

  // Load the valid DIGMW enumerations for clock reference.
  LoadEnum(DSP_GDT_PR_CLOCK_REFERENCE, 0, "DSP_CLOCK_REF_AUTO", DSP_CLOCK_REF_AUTO);
  LoadEnum(DSP_GDT_PR_CLOCK_REFERENCE, 1, "DSP_CLOCK_REF_DDS1", DSP_CLOCK_REF_DDS1);
  LoadEnum(DSP_GDT_PR_CLOCK_REFERENCE, 2, "DSP_CLOCK_REF_DDS2", DSP_CLOCK_REF_DDS2);

  // Load the valid DIGMW enumerations for start trigger.
  LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 0, "CONNECT_ON", CONNECT_ON);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_STATE, 1, "CONNECT_OFF", CONNECT_OFF);

  // Load the valid DIGMW enumerations for step trigger.
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 0, "CONNECT_ON", CONNECT_ON);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_STATE, 1, "CONNECT_OFF", CONNECT_OFF);

  // Load the valid DIGMW enumerations for start trigger event.
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 0, "DSP_TRIGGER_HIGH", DSP_TRIGGER_HIGH);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 1, "DSP_TRIGGER_LOW", DSP_TRIGGER_LOW);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 2, "DSP_TRIGGER_RISING", DSP_TRIGGER_RISING);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 3, "DSP_TRIGGER_FALLING", DSP_TRIGGER_FALLING);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_EVENT, 4, "DSP_TRIGGER_ANY_EDGE", DSP_TRIGGER_ANY_EDGE);

  // Load the valid DIGMW enumerations for step trigger event.
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_EVENT, 0, "DSP_TRIGGER_RISING", DSP_TRIGGER_RISING);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_EVENT, 1, "DSP_TRIGGER_FALLING", DSP_TRIGGER_FALLING);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_EVENT, 2, "DSP_TRIGGER_ANY_EDGE", DSP_TRIGGER_ANY_EDGE);

  // Load the valid DIGMW enumerations for start trigger source.
  LoadEnum(DSP_GDT_PR_TRIGGER_START_SOURCE, 0, "DSP_TRIGGER_SYNCBUS", DSP_TRIGGER_SYNCBUS);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_SOURCE, 1, "DSP_TRIGGER_DUT", DSP_TRIGGER_DUT);
  LoadEnum(DSP_GDT_PR_TRIGGER_START_SOURCE, 2, "", DSP_TRIGGER_INTERNAL);

  // Load the valid DIGMW enumerations for step trigger source.
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_SOURCE, 0, "DSP_TRIGGER_SYNCBUS", DSP_TRIGGER_SYNCBUS);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_SOURCE, 1, "DSP_TRIGGER_DUT", DSP_TRIGGER_DUT);
  LoadEnum(DSP_GDT_PR_TRIGGER_STEP_SOURCE, 2, "", DSP_TRIGGER_INTERNAL);

  // Load the valid DIGMW enumerations for resolution.
  LoadEnum(DSP_GDT_PR_RESOLUTION, 0, "DSP_RESOLUTION_HR", DSP_RESOLUTION_HR);
  LoadEnum(DSP_GDT_PR_RESOLUTION, 1, "DSP_RESOLUTION_HS", DSP_RESOLUTION_HS);

  // Load the valid DIGMW enumerations for waveform type.
  LoadEnum(DSP_GDT_PR_WAVEFORM_TYPE, 0, "Real Arbitrary Waveform", UTL_REAL);
  LoadEnum(DSP_GDT_PR_WAVEFORM_TYPE, 1, "Complex Arbitrary Waveform", UTL_COMPLEX);

  // Load the valid DIGMW enumerations for filter.
  LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 0, "DSP_FILTER_BYPASS", DSP_FILTER_BYPASS);
  LoadEnum(DSP_GDT_PR_WAVEFORM_FILTER_TYPE, 1, "DSP_FILTER_LOW_PASS", DSP_FILTER_LOW_PASS);

  // Load the valid DIGMW enumerations for band reject filter.
  LoadEnum(DSP_GDT_PR_WAVEFORM_BAND_REJECT, 0, "DSP_FILTER_BYPASS", DSP_FILTER_BYPASS);
  LoadEnum(DSP_GDT_PR_WAVEFORM_BAND_REJECT, 1, "DSP_FILTER_BAND_REJECT", DSP_FILTER_BAND_REJECT);

  // Load the valid DIGMW enumerations for DZ mode.
  LoadEnum(DSP_GDT_PR_CONNECT_DZ, 0, "DSP_DZ_LOCAL", DSP_DZ_LOCAL);
  LoadEnum(DSP_GDT_PR_CONNECT_DZ, 1, "DSP_DZ_REMOTE", DSP_DZ_REMOTE);

  // Load the valid DIGMW enumerations for Loopback mode.
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, 0, "DSP_MODE_SE", DSP_MODE_SE);
  LoadEnum(DSP_GDT_PR_CONNECT_MODE_LOOPBACK, 1, "DSP_MODE_DIFF", DSP_MODE_DIFF);
}
