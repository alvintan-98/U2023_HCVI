
///////////////////////////////////////////////////////
// VI driver for HDVI on Diamond
///////////////////////////////////////////////////////

// .h is intentionally a non self contained (see comment in .h)
// and requires prior necessary inclusions.
#include <sys/time.h>
#include <values.h>
#include "UTLDMDHelpers.h" // including UnisonDriver.h
#include "CSCHDVIType.h"   // including Diamond HDVI definied
#include "hdvi.h"
#include <cmath>
#include "dev/UTLLevelsDriverSupport.h"
#include "target_name.h"
#include "testerbus/manager/TesterBusIf.h"
#include "UTLConnectionManager.h"
#include "CInstrumentManager.h"

using namespace LTXC;
using namespace CSCHDVI;

#define DO_PT_CONSTRAINT_CHECKING
//#define CFM_DEBUG_SERIALIZATION
//#define CFM_DEBUG
//#define HW_DEBUG
//#define DEVICE_SETUP_DEBUG

//#define TIME_DEBUG
#ifdef TIME_DEBUG
#include "Profiler/Region_Timer.hxx"
#endif
//#include "primitives.h"

#ifndef TR_MIN_PARAM_LIMIT
// From: /vobs/ltx_mtp/mtplib/evx_typedefs.hxx
#define  TR_MIN_PARAM_LIMIT -6.8719476736e10 	/* Used to specify a NULL minimum constraint	- -2 to the 36th power */
#endif
#ifndef TR_MAX_PARAM_LIMIT
// From: /vobs/ltx_mtp/mtplib/evx_typedefs.hxx
#define  TR_MAX_PARAM_LIMIT 6.8719476736e10 	/* Used to specify a NULL maximum constraint	- 2 to the 36th power */
#endif

using LTXC::Cosmos::MicroSecDelay;

namespace {
  // SPR189744: HDVI waveform (and name) must unique for a source type.
  // This is not thread-safe so it cannot be used in the properties tagged with UTL_PROPERTY_THREAD_SAFE.
  // Purpose: 1. Track the source type of the waveform-defined pins when VI.LoadWaveform() is invoked.
  class WfLoadInfo {
  public:
    //static member functions to operate the table
    static void  clear() { tableWfInfo.clear(); }
    static void  erase(const UTL_DSP_WAVEFORM* waveform) { tableWfInfo.erase(waveform); }
    static VI_SOURCE_TYPE* find(const UTL_DSP_WAVEFORM* waveform) {
      auto iteF = tableWfInfo.find(waveform);
      return (iteF != tableWfInfo.end()) ? &iteF->second : nullptr;
    }
    static void insert(const UTL_DSP_WAVEFORM* waveform, VI_SOURCE_TYPE sourceType) {
      //Insert an entry if it's empty. Otherwise, return the exsiting one.
      tableWfInfo.insert(std::make_pair(waveform, sourceType));
    }

  private:
    using WfSourceTypeMap = std::map<const UTL_DSP_WAVEFORM *, VI_SOURCE_TYPE>;
    static WfSourceTypeMap tableWfInfo; //[wf ptr]=Info
  };
 
  WfLoadInfo::WfSourceTypeMap WfLoadInfo::tableWfInfo;

  UTL_DRIVER *driverInstance = NULL;
  UTL_PROPERTY_MANAGER *propMgr = NULL;
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  UTL_DELAY_MANAGER *delayMgr = UTL_DELAY_MANAGER::GetDelayManager();
  UTL_WAVEFORM_MANAGER *waveformMgr = NULL;
  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }
  bool noPteForMeasure = !!::getenv("HDVI_NO_PTE_FOR_MEASURE");
  static bool noTriggerAfterStartWF = !!::getenv("HDVI_NO_TRIG_AFTER_START_WF");

  typedef utl_IRDataM1DIter<SV_STRING> utl_IRStringM1DIter;

  StringS const emptyStr("");
  csc::teInstrumentType const DMD_TYPE(csc::keInstrumentType_HDVI);
  int const MAX_SLOTS(96); // TODO need rework
  int const MAX_NUM_PINS(1024); // TODO need rework
  int const MAX_NUM_SITES(64);
  int const MAX_GANGED_CHANNELS(8);

  typedef enum {
    MEAS_TYPE_BIT      = 0x0001,
    MEAS_MODE_BIT      = 0x0002,
    MEAS_RANGE_BIT     = 0x0004,
    MEAS_SAMPLES_BIT   = 0x0008,
    MEAS_SAMPLES_AVERAGE_COUNT_BIT = 0x0010,
    ALL_MEAS_BITS      = MEAS_TYPE_BIT |
                         MEAS_MODE_BIT |
                         MEAS_RANGE_BIT |
                         MEAS_SAMPLES_BIT |
                         MEAS_SAMPLES_AVERAGE_COUNT_BIT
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

  double const getForceVLsb(VI_SOURCE_TYPE const &source, double const &actualRange) {
    return ((source == VI_SOURCE_VIS) ?
            (actualRange == CSCHDVI::VIS_VRANGE_1V8) ? 4.0 : (actualRange == CSCHDVI::VIS_VRANGE_3V6) ? 8.0 : 16.0 :
            (actualRange == CSCHDVI::PAS_VRANGE_3V) ? 3.01 : 6.02) / 65535.0;
  }

  double const getForceILsb(double const &actualRangeUnganged) {
    static double const lsbFactor(2.0 / 65535.0);
    return ((actualRangeUnganged >= CSCHDVI::VIS_IRANGE_256mA) ? 0.512 : actualRangeUnganged) * lsbFactor;
  }


  // helper to return true if there are any pins of a given hwtype in the filtered pins
  bool isAnyFilteredPin(utl_IPinML const &pins) {
    bool isAnyPin = false;
    for (utl_IPinMLIter pinItr(pins.Begin()); !isAnyPin && !pinItr.End(); ++pinItr)
      isAnyPin = true;
    return isAnyPin;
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
  
  
  template<class T>
  T addUnitForVIvalue(const T& value, StringS unitS)
  {    
    T retValue(value);
    retValue.SetUnitsIfUndefined(unitS);
    return retValue;
  }
  
  FloatS addUnitForVIvalue(double value, StringS unitS)
  {
    FloatS valueS(value);
    //SPR187212, avoid to display as 1.79769e+290EV, -68.7195GV
    if ((DBL_MAX == value) || (-DBL_MAX == value) || (TR_MIN_PARAM_LIMIT == value)|| (TR_MAX_PARAM_LIMIT == value))
        ;
    else    
        valueS.SetUnitsIfUndefined(unitS);
    return valueS;
  }

static bool promoteForceRange(
    VI_FORCE_TYPE forceType,
    VI_SOURCE_TYPE source,
    double range,
    double & actualRange,
    unsigned int gangMultiplier)
  {
    // TBD: Do we need to support ganging also?
    double const rng = fabs(range);

    if (forceType == VI_FORCE_I) {
      if (source == VI_SOURCE_VIS) {
        if (     rng <= CSCHDVI::VIS_IRANGE_8mA * gangMultiplier)
          actualRange = CSCHDVI::VIS_IRANGE_8mA * gangMultiplier;
        else if (rng <= CSCHDVI::VIS_IRANGE_128mA * gangMultiplier)
          actualRange = CSCHDVI::VIS_IRANGE_128mA * gangMultiplier;
        else if (rng <= CSCHDVI::VIS_IRANGE_256mA * gangMultiplier)
          actualRange = CSCHDVI::VIS_IRANGE_256mA * gangMultiplier;
        else {
          //should never reach here
          UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "This force current range is not supported in the HDVI VIS mode.",
            *propMgr->GetCurrentPins(),
            NO_SITES,
            "Force current range", addUnitForVIvalue(range, "A"),
            "Min current range", addUnitForVIvalue(-CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
            "Max current range", addUnitForVIvalue(CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
            __FILE__,
            __LINE__);
          return false;
        }
      } else {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting a force current range is not supported in the HDVI PAS mode.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          UTL_VOID,
          __FILE__,
          __LINE__);
        return false;
      }
    } else {
      if (source == VI_SOURCE_VIS) {
        if (     rng <= CSCHDVI::VIS_VRANGE_1V8)
          actualRange = CSCHDVI::VIS_VRANGE_1V8;
        else if (rng <= CSCHDVI::VIS_VRANGE_3V6)
          actualRange = CSCHDVI::VIS_VRANGE_3V6;
        else if (rng <= CSCHDVI::VIS_VRANGE_7V)
          actualRange = CSCHDVI::VIS_VRANGE_7V;
        else {
          //should never reach here
          UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "This force voltage range is not supported in the HDVI VIS mode.",
            *propMgr->GetCurrentPins(),
            NO_SITES,
            "Force voltage range", addUnitForVIvalue(range, "V"),
            "Min voltage range", addUnitForVIvalue(-CSCHDVI::VIS_VRANGE_7V, "V"),
            "Max voltage range", addUnitForVIvalue(CSCHDVI::VIS_VRANGE_7V, "V"),
            __FILE__,
            __LINE__);
          return false;
        }
      } else {
        if (     rng <= CSCHDVI::PAS_VRANGE_3V)
          actualRange = CSCHDVI::PAS_VRANGE_3V;
        else if (rng <= CSCHDVI::PAS_VRANGE_6V)
          actualRange = CSCHDVI::PAS_VRANGE_6V;
        else {
          //should never reach here
          UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "This force voltage range is not supported in the HDVI PAS mode.",
            *propMgr->GetCurrentPins(),
            NO_SITES,
            "Force voltage range", addUnitForVIvalue(range, "V"),
            "Min voltage range", addUnitForVIvalue(-CSCHDVI::PAS_VRANGE_6V, "V"),
            "Max voltage range", addUnitForVIvalue(CSCHDVI::PAS_VRANGE_6V, "V"),
            __FILE__,
            __LINE__);
          return false;
        }
      }
    }
    return true;
  }

  bool promoteMeasRange(
    VI_MEASURE_TYPE measType,
    double range,
    double & actualRange,
    unsigned int gangMultiplier = 1, bool dynamicGangingEnable = true)
  {
    double const rng(fabs(range));
    if (measType == VI_MEASURE_I) {
        if (dynamicGangingEnable )
        {
          if (     rng <= CSCHDVI::VIS_IRANGE_15uA)
            actualRange = CSCHDVI::VIS_IRANGE_15uA * gangMultiplier;
          else if (rng <= CSCHDVI::VIS_IRANGE_125uA)
            actualRange = CSCHDVI::VIS_IRANGE_125uA * gangMultiplier;
          else if (rng <= CSCHDVI::VIS_IRANGE_1mA)
            actualRange = CSCHDVI::VIS_IRANGE_1mA * gangMultiplier;
          else if (rng <= CSCHDVI::VIS_IRANGE_8mA * gangMultiplier)
            actualRange = CSCHDVI::VIS_IRANGE_8mA * gangMultiplier;
          else if (rng <= CSCHDVI::VIS_IRANGE_128mA * gangMultiplier)
            actualRange = CSCHDVI::VIS_IRANGE_128mA * gangMultiplier;
          else if (rng <= CSCHDVI::VIS_IRANGE_256mA * gangMultiplier)
            actualRange = CSCHDVI::VIS_IRANGE_256mA * gangMultiplier;
          else {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "This measure current range is not supported in the HDVI VIS mode.",
              *propMgr->GetCurrentPins(),
              NO_SITES,
              "Measure current range", addUnitForVIvalue(range, "A"),
              "Min current range", addUnitForVIvalue(-CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
              "Max current range", addUnitForVIvalue(CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
              __FILE__,
              __LINE__);
            return false;
          }
        }
        else
        {
            if (gangMultiplier == 1)
            {
                if (rng <= CSCHDVI::VIS_IRANGE_15uA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_15uA * gangMultiplier;
                else if (rng <= CSCHDVI::VIS_IRANGE_125uA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_125uA * gangMultiplier;
                else if (rng <= CSCHDVI::VIS_IRANGE_1mA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_1mA * gangMultiplier;
                else if (rng <= CSCHDVI::VIS_IRANGE_8mA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_8mA * gangMultiplier;
                else if (rng <= CSCHDVI::VIS_IRANGE_128mA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_128mA * gangMultiplier;
                else if (rng <= CSCHDVI::VIS_IRANGE_256mA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_256mA * gangMultiplier;
                else {
                    UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "This measure current range is not supported in the HDVI VIS mode.",
                            *propMgr->GetCurrentPins(),
                            NO_SITES,
                            "Measure current range", addUnitForVIvalue(range, "A"),
                            "Min current range", addUnitForVIvalue(-CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
                            "Max current range", addUnitForVIvalue(CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
                            __FILE__,
                            __LINE__);
                    return false;
                }
            }
            else
            {
                if (rng <= CSCHDVI::VIS_IRANGE_8mA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_8mA * gangMultiplier;
                else if (rng <= CSCHDVI::VIS_IRANGE_128mA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_128mA * gangMultiplier;
                else if (rng <= CSCHDVI::VIS_IRANGE_256mA * gangMultiplier)
                actualRange = CSCHDVI::VIS_IRANGE_256mA * gangMultiplier;
                else {
                    UTL_ReportError(
                            UTL_ERR_PARAMETER_OUT_OF_RANGE,
                            "This measure current range is not supported in the HDVI VIS mode.",
                            *propMgr->GetCurrentPins(),
                            NO_SITES,
                            "Measure current range", addUnitForVIvalue(range, "A"),
                            "Min current range", addUnitForVIvalue(-CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
                            "Max current range", addUnitForVIvalue(CSCHDVI::VIS_IRANGE_256mA * gangMultiplier, "A"),
                            __FILE__,
                            __LINE__);
                    return false;
                }
            }
        }        
    } else {
      if (     rng <= CSCHDVI::VIS_VRANGE_1V8)
        actualRange = CSCHDVI::VIS_VRANGE_1V8;
      else if (rng <= CSCHDVI::VIS_VRANGE_3V6)
        actualRange = CSCHDVI::VIS_VRANGE_3V6;
      else if (rng <= CSCHDVI::VIS_VRANGE_7V)
        actualRange = CSCHDVI::VIS_VRANGE_7V;
      else {
        //should never reach here
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "This measure voltage range is not supported in the HDVI VIS mode.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          "Measure voltage range", addUnitForVIvalue(range, "V"),
          "Min voltage range", addUnitForVIvalue(-CSCHDVI::VIS_VRANGE_7V, "V"),
          "Max voltage range", addUnitForVIvalue(CSCHDVI::VIS_VRANGE_7V, "V"),
          __FILE__,
          __LINE__);
        return false;
      }
    }
    return true;
  }

  void setBandWidthV(
    CSCInstrumentType *instrument,
    csc::SignalID const & sigrefID,
    VI_COMPENSATION_TYPE compType,
    double cload)
  {
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setBandWidthV for an undefined instrument type" << std::endl;
        return;
    }
    CSC::DMD::CSCSlewRateSetting const slewRate(
      (compType == VI_COMP_MIN_RISE_TIME) ? CSC::DMD::SLEW_FAST :
        ((compType == VI_COMP_MIN_SETTLING_TIME) ? CSC::DMD::SLEW_NORMAL : CSC::DMD::SLEW_SLOW));
    CSC::DMD::CSCCompensationSetting const compensation(
      (cload >= CLOAD_50uF) ? CSC::DMD::COMP_VERY_SLOW :
        (((cload >= CLOAD_1uF) ? CSC::DMD::COMP_SLOW :
          ((cload >= CLOAD_20nF) ? CSC::DMD::COMP_NORMAL : CSC::DMD::COMP_VERY_FAST))));

    instrument->setVoltageSlewRate(sigrefID, slewRate);
    instrument->setCompensation(sigrefID, compensation);
  }

  void getFvSettlingTime(
    double vStart,
    double vStop,
    double vRange,
    double iRange,
    double cLoad,
    VI_COMPENSATION_TYPE compType,
    double & accumTime)
  {
    double settlingTime(0);
    double const vStep(fabs(vStop - vStart));
    if (compType == VI_COMP_MIN_SETTLING_TIME) { // Slew Normal
      if (cLoad >= CLOAD_50uF) { // Comp Very Slow
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 60.952*(vStep-0.7) + 226;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 57.778*(vStep-0.7) + 196;
          } else { // iRange of 8 mA or lower
            settlingTime = 59.524*(vStep-0.7) + 210;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 60.185*(vStep-0.36) + 207;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 62.963*(vStep-0.36) + 174;
          } else { // iRange of 8 mA or lower
            settlingTime = 46.914*(vStep-0.36) + 207;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 41.358*(vStep-0.18) + 186;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 43.210*(vStep-0.18) + 183;
          } else { // iRange of 8 mA or lower
            settlingTime = 32.716*(vStep-0.18) + 207;
          }
        }
      } else if (cLoad >= CLOAD_1uF) { // Comp Slow
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 59.048*(vStep-0.7) + 193;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 60.000*(vStep-0.7) + 187;
          } else { // iRange of 8 mA or lower
            settlingTime = 59.206*(vStep-0.7) + 192;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 55.864*(vStep-0.36) + 165;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 55.556*(vStep-0.36) + 192;
          } else { // iRange of 8 mA or lower
            settlingTime = 33.951*(vStep-0.36) + 220;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 40.741*(vStep-0.18) + 186;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 37.654*(vStep-0.18) + 198;
          } else { // iRange of 8 mA or lower
            settlingTime = 30.864*(vStep-0.18) + 190;
          }
        }
      } else if (cLoad >= CLOAD_20nF) { // Comp Normal
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 63.016*(vStep-0.7) + 143;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 58.254*(vStep-0.7) + 173;
          } else { // iRange of 8 mA or lower
            settlingTime = 59.048*(vStep-0.7) + 163;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 34.877*(vStep-0.36) + 191;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 35.802*(vStep-0.36) + 170;
          } else { // iRange of 8 mA or lower
            settlingTime = 43.210*(vStep-0.36) + 172;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 51.235*(vStep-0.18) + 129;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 38.272*(vStep-0.18) + 144;
          } else { // iRange of 8 mA or lower
            settlingTime = 34.568*(vStep-0.18) + 160;
          }
        }
      } else { // Comp Very Fast
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 53.968*(vStep-0.7) + 190;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 52.381*(vStep-0.7) + 190;
          } else { // iRange of 8 mA or lower
            settlingTime = 58.730*(vStep-0.7) + 190;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 35.802*(vStep-0.36) + 189;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 45.062*(vStep-0.36) + 184;
          } else { // iRange of 8 mA or lower
            settlingTime = 45.827*(vStep-0.36) + 196;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 40.123*(vStep-0.18) + 148;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 33.951*(vStep-0.18) + 155;
          } else { // iRange of 8 mA or lower
            settlingTime = 16.049*(vStep-0.18) + 192;
          }
        }
      }
    } else if (compType == VI_COMP_MIN_RISE_TIME) { // Slew Fast
      if (cLoad >= CLOAD_50uF) { // Comp Very Slow
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 30.159*(vStep-0.7) + 188;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 28.571*(vStep-0.7) + 176;
          } else { // iRange of 8 mA or lower
            settlingTime = 23.175*(vStep-0.7) + 204;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 34.877*(vStep-0.36) + 164;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 27.469*(vStep-0.36) + 172;
          } else { // iRange of 8 mA or lower
            settlingTime = 29.630*(vStep-0.36) + 163;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 9.877*(vStep-0.18) + 180;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 32.099*(vStep-0.18) + 174;
          } else { // iRange of 8 mA or lower
            settlingTime = 12.346*(vStep-0.18) + 210;
          }
        }
      } else if (cLoad >= CLOAD_1uF) { // Comp Slow
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 21.111*(vStep-0.7) + 187;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 25.556*(vStep-0.7) + 195;
          } else { // iRange of 8 mA or lower
            settlingTime = 27.778*(vStep-0.7) + 172;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 29.321*(vStep-0.36) + 167;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 19.753*(vStep-0.36) + 198;
          } else { // iRange of 8 mA or lower
            settlingTime = 32.716*(vStep-0.36) + 165;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 43.827*(vStep-0.18) + 143;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 20.988*(vStep-0.18) + 175;
          } else { // iRange of 8 mA or lower
            settlingTime = 10.494*(vStep-0.18) + 192;
          }
        }
      } else if (cLoad >= CLOAD_20nF) { // Comp Normal
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 7.619*(vStep-0.7) + 180;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 5.079*(vStep-0.7) + 191;
          } else { // iRange of 8 mA or lower
            settlingTime = 7.143*(vStep-0.7) + 178;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 11.420*(vStep-0.36) + 164;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 12.654*(vStep-0.36) + 172;
          } else { // iRange of 8 mA or lower
            settlingTime = 17.284*(vStep-0.36) + 167;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 25.309*(vStep-0.18) + 183;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 33.951*(vStep-0.18) + 150;
          } else { // iRange of 8 mA or lower
            settlingTime = 40.741*(vStep-0.18) + 141;
          }
        }
      } else { // Comp Very Fast
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 3.810*(vStep-0.7) + 188;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 7.937*(vStep-0.7) + 215;
          } else { // iRange of 8 mA or lower
            settlingTime = 4.921*(vStep-0.7) + 220;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 7.407*(vStep-0.36) + 154;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 10.494*(vStep-0.36) + 220;
          } else { // iRange of 8 mA or lower
            settlingTime = 3.086*(vStep-0.36) + 202;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 20.370*(vStep-0.18) + 175;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 22.840*(vStep-0.18) + 202;
          } else { // iRange of 8 mA or lower
            settlingTime = 25.309*(vStep-0.18) + 196;
          }
        }
      }
    } else { // Slew Slow
      if (cLoad >= CLOAD_50uF) { // Comp Very Slow
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1253.175*(vStep-0.7) + 1105;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1238.095*(vStep-0.7) + 1000;
          } else { // iRange of 8 mA or lower
            settlingTime = 1222.222*(vStep-0.7) + 1200;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1239.198*(vStep-0.36) + 705;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1061.728*(vStep-0.36) + 760;
          } else { // iRange of 8 mA or lower
            settlingTime = 1305.556*(vStep-0.36) + 570;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1083.951*(vStep-0.18) + 614;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1095.679*(vStep-0.18) + 525;
          } else { // iRange of 8 mA or lower
            settlingTime = 969.136*(vStep-0.18) + 770;
          }
        }
      } else if (cLoad >= CLOAD_1uF) { // Comp Slow
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1238.095*(vStep-0.7) + 1100;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1271.429*(vStep-0.7) + 1090;
          } else { // iRange of 8 mA or lower
            settlingTime = 1246.032*(vStep-0.7) + 1050;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1206.790*(vStep-0.36) + 790;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1117.284*(vStep-0.36) + 830;
          } else { // iRange of 8 mA or lower
            settlingTime = 1148.148*(vStep-0.36) + 720;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1135.802*(vStep-0.18) + 520;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1108.025*(vStep-0.18) + 525;
          } else { // iRange of 8 mA or lower
            settlingTime = 1055.556*(vStep-0.18) + 700;
          }
        }
      } else if (cLoad >= CLOAD_20nF) { // Comp Normal
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1265.079*(vStep-0.7) + 1130;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1241.270*(vStep-0.7) + 1080;
          } else { // iRange of 8 mA or lower
            settlingTime = 1269.841*(vStep-0.7) + 1000;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1132.716*(vStep-0.36) + 1080;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1115.741*(vStep-0.36) + 805;
          } else { // iRange of 8 mA or lower
            settlingTime = 1166.667*(vStep-0.36) + 770;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1018.519*(vStep-0.18) + 710;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1123.457*(vStep-0.18) + 620;
          } else { // iRange of 8 mA or lower
            settlingTime = 814.815*(vStep-0.18) + 980;
          }
        }
      } else { // Comp Very Fast
        if (vRange == CSCHDVI::VIS_VRANGE_7V || vRange == CSCHDVI::PAS_VRANGE_6V) { // Range of 7V VIS or 6V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1212.698*(vStep-0.7) + 1060;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1214.286*(vStep-0.7) + 1200;
          } else { // iRange of 8 mA or lower
            settlingTime = 1244.444*(vStep-0.7) + 1010;
          }
        } else if (vRange == CSCHDVI::VIS_VRANGE_3V6 || vRange == CSCHDVI::PAS_VRANGE_3V) { // Range of 3.6V VIS or 3V PAS
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1101.852*(vStep-0.36) + 880;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 1219.136*(vStep-0.36) + 850;
          } else { // iRange of 8 mA or lower
            settlingTime = 1138.889*(vStep-0.36) + 750;
          }
        } else { // Range of 1.8 V
          if (iRange == CSCHDVI::VIS_IRANGE_256mA) { // iRange of 256 mA
            settlingTime = 1074.074*(vStep-0.18) + 550;
          } else if (iRange == CSCHDVI::VIS_IRANGE_128mA) { // iRange of 128 mA
            settlingTime = 888.889*(vStep-0.18) + 870;
          } else { // iRange of 8 mA or lower
            settlingTime = 1179.012*(vStep-0.18) + 610;
          }
        }
      }
    }
    if (settlingTime > accumTime)
      accumTime = settlingTime;
  }

  // This function returns the connection settling time in us.
  void getConnectSettlingTime (
    CONNECT_STATE state,
    double & accumulatedTime)
  {
    double settlingTime(0.0);
    if (state == CONNECT_ON) { // ON times
      settlingTime = 300; // 300 uSec
    } else {   // OFF times
      settlingTime = 50; // 50 uSec
    }
    if (settlingTime > accumulatedTime)
      accumulatedTime = settlingTime;
  }

#if defined(HW_DEBUG) || defined(CFM_DEBUG)
  const unsigned int GANG_MULTIPLE_NOT_SET(0xFFFF);
  void readHwStatus(
    unsigned int dbgFields,
    std::string const & func,
    CSCInstrumentType *instrument,
    csc::SignalID const & sigrefID,
    unsigned int gangMultiplier = GANG_MULTIPLE_NOT_SET)
  {
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a readHwStatus for an undefined instrument type" << std::endl;
        return;
    }
    if (!isSim()) {
      std::cout << func << ", sigrefID=" << sigrefID << ", gang = " << gangMultiplier << std::endl;

      // Group mode or source
      CSC::DMD::CSCHDVIMode source;
      instrument->getGroupMode(sigrefID, source);
      if (source == CSC::DMD::HDVI_VIS)
        std::cout << "  Source=VIS" << std::endl;
      else
        std::cout << "  Source=PAS" << std::endl;

      // Connect
      if (dbgFields & DBG_CONNECT) {
        std::cout << "  Connect: ";
        CSC::DMD::CSCHDVIVISConns connStatus;
        instrument->getConnectedStatus(sigrefID, connStatus);
        if (connStatus & CSC::DMD::VIS_FORCE_LOOP)
          std::cout << "ForceLoop=On";
        else
          std::cout << "ForceLoop=Off";
        std::cout << ", ";
        if (connStatus & CSC::DMD::VIS_SENSE)
          std::cout << "HighSense=On";
        else
          std::cout << "HighSense=Off";
        std::cout << ", ";
        CSC::DMD::CSCHDVIOnOffStatus onOffStatus;
        instrument->getOnOffStatus(sigrefID, onOffStatus);
        if (onOffStatus == CSC::DMD::HDVI_ON)
          std::cout << "Gate=On" << std::endl;
        else
          std::cout << "Gate=Off" << std::endl;
        std::cout << std::endl;
      }
      // Clamp
      if ((dbgFields & DBG_CLAMP) && (source == CSC::DMD::HDVI_VIS)) {
        std::cout << "  Clamp: ";
        double clamp;
        instrument->getVClampHi(sigrefID, clamp);
        std::cout << "VClampHi=" << clamp;
        std::cout << ", ";
        instrument->getVClampLo(sigrefID, clamp);
        std::cout << "VClampLo=" << clamp;
        std::cout << ", ";
        instrument->getIClampSrc(sigrefID, clamp);
        std::cout << "IClampSrc=" << clamp;
        std::cout << ", ";
        instrument->getIClampSink(sigrefID, clamp);
        std::cout << "IClampSink=" << clamp;
        std::cout << std::endl;
      }

      // Force
      if (dbgFields & DBG_FORCE) {
        std::cout << "  Force: ";
        double force;
        double range;
        if (source == CSC::DMD::HDVI_VIS) {
          CSC::DMD::CSCForceMode forceMode;
          instrument->getForceMode(sigrefID, forceMode);
          std::string forceModeStr(
            forceMode == CSC::DMD::VFIM ? "VFIM" : 
              (forceMode == CSC::DMD::VFVM ? "VFVM" :
                (forceMode == CSC::DMD::IFVM ? "IFVM" :
                  "IFIM")));
          if (forceMode == CSC::DMD::VFIM || forceMode == CSC::DMD::VFVM) {
            instrument->getVForce(sigrefID, force);
            std::cout << "VForce=" << force;
            std::cout << ", ";
            instrument->getForceVRange(sigrefID, range);
            std::cout << "VRange=" << range;
            std::cout << ", ";
            std::cout << forceModeStr;
          } else {
            instrument->getIForce(sigrefID, force);
            std::cout << "IForce=" << force;
            std::cout << ", ";
            instrument->getIRange(sigrefID, range);
            std::cout << "IRange=" << range;
            std::cout << ", ";
            std::cout << forceModeStr;
          }
        } else {
          instrument->getVForce(sigrefID, force);
          std::cout << "VForce=" << force;
          std::cout << ", ";
          instrument->getForceVRange(sigrefID, range);
          std::cout << "VRange=" << range;
        }
        std::cout << ", ";
        CSC::DMD::CSCHDVIVISMode visMode;
        CSC::DMD::CSCHDVIPASMode pasMode;
        if (source == CSC::DMD::HDVI_VIS) {
          instrument->getSelectedVISMode(sigrefID, visMode);
          if (visMode == CSC::DMD::HDVI_VIS_REGISTER)
            std::cout << "VisMode=Register";
          else
            std::cout << "VisMode=Memory";
        } else {
          instrument->getSelectedPASMode(sigrefID, pasMode);
          if (pasMode == CSC::DMD::HDVI_PAS_REGISTER)
            std::cout << "PasMode=Register";
          else
            std::cout << "PasMode=Memory";
        }
        std::cout << std::endl;
      }

      // Measure
      if (dbgFields & DBG_MEASURE) {
         std::cout << "  Measure: ";
        double range;
        csc::UINT32 count;
        if (source == CSC::DMD::HDVI_VIS) {
          CSC::DMD::CSCForceMode forceMode;
          instrument->getForceMode(sigrefID, forceMode);
          if (forceMode == CSC::DMD::VFVM || forceMode == CSC::DMD::IFVM) {
            instrument->getVRange(sigrefID, range);
            std::cout << "VRange=" << range;
          } else {
            instrument->getIRange(sigrefID, range);
            std::cout << "IRange=" << range;
          }
          std::cout << ", ";
          instrument->getSampleAverageCount(sigrefID, count);
          std::cout << "SamplesAverageCount=" << count;
          std::cout << std::endl;
        }
      }
      if (gangMultiplier != GANG_MULTIPLE_NOT_SET) {
        std::cout << "  gangMultiplier=" << gangMultiplier << std::endl;
      }
    }
  }
#endif

  class Timer
  {
  private:
    timeval m_startTime;

  public:

    void startTimer()
    {
      gettimeofday(&m_startTime, NULL);
    }

    // elapse time is in seconds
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

  VI_PR HDVI_PR_LOCAL(static_cast<VI_PR>(-1));
  typedef UTL_PROPERTY_UNSIGNED_PM1D HDVI_PR_CAPTURED_COUNT;
  static HDVI_PR_CAPTURED_COUNT* PrCapturedCount(NULL);

  bool waitForMeasure(
    CSCInstrumentType *instrument,
    csc::SignalID const & sigrefID,
    int inst,
    unsigned int samples,
    double timeout, // in seconds
    Timer const & timer,
    csc::UINT32 & capturedCount)
  {
    if (instrument == NULL) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a waitForMeasure for an undefined instrument type" << std::endl;
        return false;
    }
    // timeout is in seconds but stepDelay is in micro seconds
    int stepDelay((int) ((timeout / 1000) * 1e6)); // divide timeout into small steps
    if (stepDelay < MIN_STEP_DELAY)
      stepDelay = MIN_STEP_DELAY;
    if (stepDelay > MAX_STEP_DELAY)
      stepDelay = MAX_STEP_DELAY;
    bool done(false);
    bool busyStatus(false);
    bool timeoutStatus(false);
    instrument->isBusy(sigrefID, busyStatus);
    MicroSecDelay::wait(MIN_STEP_DELAY);
    while (!done) {
      instrument->getCapturedSampleCount(sigrefID, capturedCount);
      if (capturedCount >= samples) {
        //double const elapsedTime(timer.elapseTime());
        // true if elapsed time is longer than timeout
        //timeoutStatus = (elapsedTime > timeout);
        timeoutStatus = false;
        done = true;
        PrCapturedCount->SetCache(inst, capturedCount);
      } else {
        if (!isSim()) {
          MicroSecDelay::wait(stepDelay);
          double const elapsedTime(timer.elapseTime());
          // true if elapsed time is longer than timeout
          done = (elapsedTime > timeout);
          if (done) {
            instrument->getCapturedSampleCount(sigrefID, capturedCount);
            if (capturedCount >= samples) {
              timeoutStatus = false;
              PrCapturedCount->SetCache(inst, capturedCount);
            } else {
              timeoutStatus = true;
            }
          }
        } else {
          capturedCount = samples;
          PrCapturedCount->SetCache(inst, capturedCount);
          timeoutStatus = false;
          done = true;
        }
      }
    }
    return timeoutStatus;
  }

  //**********************************
  // Property Class Declarations
  //**********************************

  //////////////////////////////
  // Config/Connect Section
  //////////////////////////////

  class HDVI_PR_CONFIG_V: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_CONFIG_V (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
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

  class HDVI_PR_CONFIG_I: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_CONFIG_I (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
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
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
  };

  class HDVI_PR_CONFIG_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE>
  {
  public:
    HDVI_PR_CONFIG_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONFIG_MODE> (propertyId , usageFlags , maxResourcesPerBucket, VI_CONFIG_CONTINUOUS)
    {
      AddConstraint(VI_CONFIG_PULSED); // no-opp: not supported but no fault
      AddConstraint(VI_CONFIG_CONTINUOUS);
    }
  };

  class HDVI_PR_CONFIG_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_CONFIG_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class HDVI_PR_DYNAMIC_GANGING_ENABLE: public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    HDVI_PR_DYNAMIC_GANGING_ENABLE(
      VI_PR propertyId,
      UTL_PROPERTY_DESCRIPTION usageFlags,
      int maxResourcesPerBucket)
      : UTL_PROPERTY_BOOL_PM1D(propertyId , usageFlags , maxResourcesPerBucket, true) {}
    void Write (const utl_IPinML& pins, const BoolM1D &state);
    void Read(const utl_IPinML& pins, BoolM1D &state);
  };

  class HDVI_PR_CONNECT_PATH : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH>
  {
  public:
    HDVI_PR_CONNECT_PATH(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_PATH> (propertyId, usageFlags, maxResourcesPerBucket, VI_DISCONNECTED)
    {
      AddConstraint(VI_TO_DUT);
      AddConstraint(VI_DISCONNECTED);
    }

  };

  class HDVI_PR_HS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    HDVI_PR_HS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MODE_LOCAL)
    {
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE);
      AddConstraint(VI_MODE_VM);
      AddConstraint(VI_MODE_THROUGH);
    }
  };

  class HDVI_PR_LS_CONNECT_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE>
  {
  public:
    HDVI_PR_LS_CONNECT_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_CONNECT_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MODE_REMOTE)
    {
      // Both local and remote are no-op but get function returns remote
      AddConstraint(VI_MODE_LOCAL);
      AddConstraint(VI_MODE_REMOTE);
    }
  };

  class HDVI_PR_SWITCH_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE>
  {
  public:
    HDVI_PR_SWITCH_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SWITCH_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_SWITCH_HOT)
    {
      AddConstraint(VI_SWITCH_AUTO); // no-op: not supported but no fault
      AddConstraint(VI_SWITCH_HOT);
    }
    // no-op
    void Write (const utl_IPinML& pins, const VISwitchModeM1D& value) {}
  };

	class HDVI_PR_GATE_STATE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE>
	{
	public:
		HDVI_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket);
		void InitSerializerCriteria();
		void Write (const utl_IPinML& pins, const VIGateStateM1D& value);

		void setGateState(
      CSCInstrumentType *instrument,
			csc::SignalID const & sigrefID,
			VI_SOURCE_TYPE source,
			VI_FORCE_TYPE forceType,
			VI_MEASURE_TYPE measType,
      double vForce,
      double iForce,
      double iClampMin,
      double iClampMax,
      double vClampMin,
      double vClampMax,
      double iForceRange,
      double vForceRange,
      double vMeasRange,
			VI_GATE_STATE nextGateState,
			unsigned int gangMultiplier);

  private:
		// Criteria IDs
		enum CRITERIA_ID
		{
			CRITERIA_ID_SOURCE_TYPE,
			CRITERIA_ID_FORCE_TYPE,
			CRITERIA_ID_MEASURE_TYPE,
			CRITERIA_ID_VFORCE_VALUE,
			CRITERIA_ID_VFORCE_RANGE,
			CRITERIA_ID_ICLAMP_MIN,
			CRITERIA_ID_ICLAMP_MAX,
			CRITERIA_ID_IFORCE_VALUE,
			CRITERIA_ID_IFORCE_RANGE,
			CRITERIA_ID_VCLAMP_MIN,
			CRITERIA_ID_VCLAMP_MAX,
			CRITERIA_ID_CONFIG_I,
			CRITERIA_ID_GATE_STATE,
          CRITERIA_ID_GATE_STATE_CACHE,
			CRITERIA_ID_MEASURE_VRANGE,
		};
		UTL_SERIALIZE_CRITERIA m_Criteria;
	};

  class HDVI_PR_CONNECT_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    virtual void disconnect(const utl_IPinML& pins, CSCInstrumentType *instrument, double& settlingTime);

  private:
    virtual void setConnect(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode,
      double vMeasRange);

      // Criteria IDs
      enum CRITERIA_ID
      {
        CRITERIA_ID_NEW_CONNECT_PATH,
        CRITERIA_ID_NEW_CONNECT_MODE,
        CRITERIA_ID_PREV_FORCE_TYPE,
        CRITERIA_ID_PREV_FORCEV_VALUE,
        CRITERIA_ID_PREV_FORCEI_VALUE,
        CRITERIA_ID_PREV_GATE_STATE,
        CRITERIA_ID_MEASURE_VRANGE,
      };
      UTL_SERIALIZE_CRITERIA m_Criteria;
  };
  
  class HDVI_PR_SURETEST_SUPPORT : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
      HDVI_PR_SURETEST_SUPPORT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
          : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
      bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
      void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class HDVI_PR_CONNECT_SETUP_DIAG : public HDVI_PR_CONNECT_SETUP
  {
  public:
    HDVI_PR_CONNECT_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    void disconnect(const utl_IPinML& pins, CSCInstrumentType *instrument, double& settlingTime);
  private:
    void setConnect(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode,
      double vMeasRange);
  }; 

  class HDVI_PR_MEASURE_TRIGGER_STATUS : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
  {
  public:
    HDVI_PR_MEASURE_TRIGGER_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::CONNECT_OFF)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
  };

  class HDVI_PR_MEASURE_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_PM1D
  {
  public:
    HDVI_PR_MEASURE_TRIGGER_SYNCREF(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_STRING_PM1D (propertyId , usageFlags , maxResourcesPerBucket, "") {}
      bool Validate (const utl_IPinML& pins, const StringM1D& syncRef) const;
  };

  class HDVI_PR_MEASURE_TRIGGER_SYNCREF_LINE : public UTL_PROPERTY_INT_PM1D
  {
  public:
    HDVI_PR_MEASURE_TRIGGER_SYNCREF_LINE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_INT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, INVALID_SYNCREF_LINE) {}
      bool Validate (const utl_IPinML& pins, const IntM1D& syncRefLine) const;
  };

  class HDVI_PR_SOURCE_TRIGGER_STATUS : public UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE>
  {
  public:
    HDVI_PR_SOURCE_TRIGGER_STATUS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::CONNECT_STATE> (propertyId , usageFlags , maxResourcesPerBucket, UTL::CONNECT_OFF)
    {
      AddConstraint(CONNECT_ON);
      AddConstraint(CONNECT_OFF);
    }
  };

  class HDVI_PR_SOURCE_TRIGGER_SYNCREF : public UTL_PROPERTY_STRING_PM1D
  {
  public:
    HDVI_PR_SOURCE_TRIGGER_SYNCREF(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_STRING_PM1D (propertyId , usageFlags , maxResourcesPerBucket, "") {}
    bool Validate (const utl_IPinML& pins, const StringM1D& syncRef) const;
  };

  class HDVI_PR_SOURCE_TRIGGER_SYNCREF_LINE : public UTL_PROPERTY_INT_PM1D
  {
  public:
    HDVI_PR_SOURCE_TRIGGER_SYNCREF_LINE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_INT_PM1D (propertyId , usageFlags , maxResourcesPerBucket, INVALID_SYNCREF_LINE) {}
      bool Validate (const utl_IPinML& pins, const IntM1D& syncRefLine) const;
  };

  class HDVI_PR_TRIGGER_CONNECT: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_TRIGGER_CONNECT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  ////////////////////////////////////////////////////////////////////////////////
   //  ABUS_CONNECT_SETUP
   class HDVI_PR_ABUS_CONNECT_SETUP: public UTL_PROPERTY_STRUCT_PINML
   {
   public:
   	HDVI_PR_ABUS_CONNECT_SETUP ():
   		UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_SETUP,
   			(UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WRITE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE)) {}

   	void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
   };

  enum HDVI_ABUS_CONNECTION_ID
  {
      //HDVI_ABUS_CONNECTION_ABUS_LOCAL,       // not supported
      //HDVI_ABUS_CONNECTION_ABUS_REMOTE,      // not supported
      //HDVI_ABUS_CONNECTION_ABUS_REMOTE_HIZ,  // not supported
      //HDVI_ABUS_CONNECTION_ABUS_VM,          // not supported
      HDVI_ABUS_CONNECTION_CALBUS_LOCAL_HF,    // supported - only cal bus is supported in legacy driver
      HDVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF   // supported - only cal bus is supported in legacy driver
  };

  class HDVI_PR_ABUS_CONNECT_QUERY: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
  	HDVI_PR_ABUS_CONNECT_QUERY (): UTL_PROPERTY_STRUCT_PINML (VI_PR_ABUS_CONNECT_QUERY, UTL_PROPERTY_READ_ONLY) {}

  	void Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  };

  //////////////////////////////
  // Clamp/Force Section
  //////////////////////////////

  class HDVI_PR_ICLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_ICLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, -DEFAULT_ICLAMP) {}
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
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
  };

  class HDVI_PR_ICLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_ICLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_ICLAMP) {}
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
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
  };

  class HDVI_PR_VCLAMP_MIN : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_VCLAMP_MIN(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, -DEFAULT_VCLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VCLAMP;
      max = MAX_VCLAMP;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VCLAMP;
      max = MAX_VCLAMP;
    }
  };

  class HDVI_PR_VCLAMP_MAX : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_VCLAMP_MAX(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VCLAMP) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VCLAMP;
      max = MAX_VCLAMP;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VCLAMP;
      max = MAX_VCLAMP;
    }
  };

  class HDVI_PR_VFORCE_VIS : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_VFORCE_VIS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };

  class HDVI_PR_VFORCE_PAS : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_VFORCE_PAS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE_PAS;
      max = MAX_VOLTAGE_PAS;
    }
  };

  class HDVI_PR_VFORCE : public UTL_PROPERTY_FLOAT_PM1D
  // If the property constraints are not a function of the setup (e.g.
  // range) the UTL_PROPERTY_CONSTANT_CONSTRAINTS bit should be used in
  // the property description and the new type of GetConstraints
  // method should be implemented. In this scenario the base class
  // Validate function for pins will pick up the
  // constraints and don't need to be implemented in this class.
  // UTL_PROPERTY_CONSTANT_CONSTRAINTS is default now you specify when there are not constant constraints
  {
  public:
    HDVI_PR_VFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VOLTAGE) {}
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
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
  };

  class HDVI_PR_IFORCE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_IFORCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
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
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
  };

  class HDVI_PR_VFORCE_RANGE_VIS : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_VFORCE_RANGE_VIS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VRANGE) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VRANGE;
      max = MAX_VRANGE;
    }
  };

  class HDVI_PR_VFORCE_RANGE_PAS : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_VFORCE_RANGE_PAS(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VRANGE_PAS) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_VRANGE_PAS;
      max = MAX_VRANGE_PAS;
    }
  };

  //  HDVI_PR_VFORCE_RANGE which is passed in as a float we store float number that
  // corresponds to the  range enum in the HDVI driver.
  // i.e. if the user passes 10.6V  we up it to 16V  then the driver picks VI_RANGE_16V
  class HDVI_PR_VFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_VFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VRANGE) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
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

  class HDVI_PR_IFORCE_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_IFORCE_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId , usageFlags , maxResourcesPerBucket,  DEFAULT_IRANGE) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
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

  class HDVI_PR_FORCE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FORCE_TYPE>
  {
  public:
    HDVI_PR_FORCE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D <UTL::VI_FORCE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, VI_FORCE_V)
    {
      AddConstraint(VI_FORCE_V);
      AddConstraint(VI_FORCE_I);
    }
  };

  class HDVI_PR_FORCEV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force voltage setup
  {
  public:
    HDVI_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    // The structure-based properties have no cache unless the developer implements one.
    // The description needs also UTL_PROPERTY_WITHOUT_GLOBAL_SS if the system
    // features a bus sequencer (X-series) and for  some reason this particular instrument does
    // not support it (X-series digital) or this  property does read-modify-write.

    // Validation against pins. The structure-based properties
    // need to have this, because the system does not know to which
    // properties the structure members correspond.
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    bool validatePTConstraints(int propId, FloatM1D const &value) const;

    bool validateVForceVRangeIClamps(const utl_IPinMLIter& pinItr, VI_SOURCE_TYPE source,
    		double vForce, double vRange, double maxIClamp, double minIClamp) const;

    // This is the Do-It! method. This function may end up very long so please implement the separate
    // tasks (if too many or too long) in separate functions.
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void setVoltage(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      double vForce,
      double actualVForceRange,
      double iClampMin,
      double iClampMax,
      VI_MEASURE_TYPE measType,
      VI_SOURCE_TYPE source,
      unsigned int gangMultiplier,
      bool & needToForce);

    void setVoltage(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      double vForce,
      double actualVForceRange,
      VI_MEASURE_TYPE measType,
      VI_SOURCE_TYPE source,
      bool & needToForce);

  private:
    bool validateVForce(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool validateVForceVRange(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool validateVForceVRangeIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    bool validateIClamps(const utl_IPinML& pins, const UTL_VI_FORCEV_SETUP_STRUCT& st) const;
    void setForceVWithRange(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);
    void setForceVWithIClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);
    void setIClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEV_SETUP_STRUCT& st,
      double & settlingTime);

	// Criteria IDs
	enum CRITERIA_ID
    {
    	CRITERIA_ID_SOURCE_TYPE,  // VIS or PAS
    	CRITERIA_ID_FORCE_TYPE,   // V or I
    	CRITERIA_ID_MEASURE_TYPE, // V or I
    	CRITERIA_ID_FORCE_VALUE,
    	CRITERIA_ID_FORCE_RANGE,
    	CRITERIA_ID_CLAMP_MIN,
    	CRITERIA_ID_CLAMP_MAX,
    	CRITERIA_ID_CONFIG_I,     // Max current indicative of ganging
    	CRITERIA_ID_GATE_STATE,   // On or off
    	CRITERIA_ID_CONNECT_MODE, // Local, remote, VM, etc.
    };
	UTL_SERIALIZE_CRITERIA m_Criteria;
  };//class HDVI_PR_FORCEV_SETUP;

  class HDVI_PR_FORCEI_SETUP : public UTL_PROPERTY_STRUCT_PINML
  // This property implements the force current setup
  {
  public:
	HDVI_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;

    bool validateIForceIRangeVClamps(const utl_IPinMLIter& pinItr, const VI_SOURCE_TYPE source, const unsigned int gangMultiplier,
    		const double iForce, const double iRange, const double maxVClamp, const double minVClamp) const;

    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

    void setCurrent(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      double iForce,
      double iOldForce,
      double actualIForceRange,
      double imRange,
      double vClampMin,
      double vClampMax,
      VI_MEASURE_TYPE measType,
      unsigned int gangMultiplier,
      bool & needToForce);

    void setCurrent(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      double iForce,
      double iOldForce,
      double actualIForceRange,
      double imRange,
      VI_MEASURE_TYPE measType,
      unsigned int gangMultiplier,
      bool & needToForce);

  private:
    bool validateVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool validateIForceIRange(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    bool validateIForceIRangeVClamps(const utl_IPinML& pins, const UTL_VI_FORCEI_SETUP_STRUCT& st) const;
    void setForceIWithRange(
      const utl_IPinML& pins,
      const UTL_VI_FORCEI_SETUP_STRUCT& st);
    void setForceIWithClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEI_SETUP_STRUCT& st);
    void setVClamps(
      const utl_IPinML& pins,
      const UTL_VI_FORCEI_SETUP_STRUCT& st);

		// Criteria IDs
		enum CRITERIA_ID
		{
			CRITERIA_ID_SOURCE_TYPE,  // VIS or PAS
			CRITERIA_ID_FORCE_TYPE,   // V or I
			CRITERIA_ID_MEASURE_TYPE, // V or I
			CRITERIA_ID_FORCE_VALUE,
			CRITERIA_ID_FORCE_VALUE_CACHE, // old Force
			CRITERIA_ID_FORCE_RANGE,
			CRITERIA_ID_MEASURE_IRANGE,
			CRITERIA_ID_MEASURE_IRANGE_CACHE,  // old Irange,
			CRITERIA_ID_CLAMP_MIN,
			CRITERIA_ID_CLAMP_MAX,
			CRITERIA_ID_CONFIG_I,     // Max current indicative of ganging
			CRITERIA_ID_GATE_STATE,   // On or off
			CRITERIA_ID_CONNECT_MODE  // Local, remote, VM, etc
		};
		UTL_SERIALIZE_CRITERIA m_Criteria;

  };//class HDVI_PR_FORCEI_SETUP;

  //////////////////////////////
  // Measure Section
  //////////////////////////////

  class HDVI_PR_MEASURE_INITIALIZE : public UTL_PROPERTY_INT_PINML
  {
  public:
	HDVI_PR_MEASURE_INITIALIZE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    void Write(const utl_IPinML& pins, const int& value);

  private:
    void setMeasInit(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_MEASURE_TYPE measType,
      double actualMeasRange,
      bool isMeasRangeChanged,
      unsigned int gangMultiplier);

		// Criteria IDs
		enum CRITERIA_ID
		{
			CRITERIA_ID_SOURCE_TYPE,  // VIS or PAS
			CRITERIA_ID_FORCE_TYPE,   // V or I
			CRITERIA_ID_MEASURE_TYPE, // V or I
			CRITERIA_ID_FORCEV_RANGE,
			CRITERIA_ID_FORCEI_RANGE,
			CRITERIA_ID_CONFIG_I,     // Max current indicative of ganging
			CRITERIA_ID_MEASURE_VRANGE,
			CRITERIA_ID_MEASURE_VRANGE_CACHE,
			CRITERIA_ID_MEASURE_IRANGE,
			CRITERIA_ID_MEASURE_IRANGE_CACHE,
			CRITERIA_ID_MEASURE_SAMPLES,
			CRITERIA_ID_MEASURE_AVGCOUNT,
			CRITERIA_ID_MEASURE_DELAY,
			CRITERIA_ID_MEASURE_INVALID
		};
		UTL_SERIALIZE_CRITERIA m_Criteria;
  };

  class HDVI_PR_MEASURE_CLEAR : public UTL_PROPERTY_INT_PINML
  {
  public:
    HDVI_PR_MEASURE_CLEAR(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write (const utl_IPinML& pins, const int& value);
  };

  class HDVI_PR_INVALID_MEASURE_VALUE: public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_INVALID_MEASURE_VALUE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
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

  class HDVI_PR_MEASURE_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE>
  {
  public:
    HDVI_PR_MEASURE_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MEASURE_I)
    {
      AddConstraint(VI_MEASURE_I);
      AddConstraint(VI_MEASURE_V);
      AddConstraint(VI_MEASURE_VDIFF);
    }
  };

  class HDVI_PR_MEASURE_VRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_MEASURE_VRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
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
  
  class HDVI_PR_MEASURE_IRANGE_CACHE : public UTL_PROPERTY_FLOAT_PM1D
  {
    public:
      HDVI_PR_MEASURE_IRANGE_CACHE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MAX_IRANGE) {}
  };

  class HDVI_PR_MEASURE_IRANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_MEASURE_IRANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MAX_IRANGE) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const;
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
    void SetCache(int instance,  const double range)  override;
    double GetCache(int instance) const override;
    bool IsRedundant(int instance, const double& range) const override;
    void Read (const utl_IPinML& pins, FloatM1D& rangeM1D);
  };

  class HDVI_PR_MEASURE_MODE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE>
  {
  public:
    HDVI_PR_MEASURE_MODE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_MEASURE_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_MEASURE_AVERAGE)
    {
      AddConstraint(VI_MEASURE_AVERAGE);
      AddConstraint(VI_MEASURE_SAMPLES);
    }
  };

  class HDVI_PR_MEASURE_FILTER_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE>
  {
  public:
    HDVI_PR_MEASURE_FILTER_TYPE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_FILTER_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, VI_FILTER_BYPASS)
    {
      AddConstraint(VI_FILTER_BYPASS);
    }
  };

  class HDVI_PR_MEASURE_FILTER_FREQUENCY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_MEASURE_FILTER_FREQUENCY (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId , usageFlags , maxResourcesPerBucket, DEFAULT_FILTER_FREQUENCY)  {}
  };

  class HDVI_PR_MEASURE_METHOD : public UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD>
  {
  public:
    HDVI_PR_MEASURE_METHOD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_ENUM_S<UTL::MEASURE_METHOD> (propertyId, usageFlags, MEASURE_PARALLEL)
    {
      AddConstraint(MEASURE_PARALLEL);
      AddConstraint(MEASURE_SERIAL);
    }
  };

  class HDVI_PR_MEASURE_DELAY : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_MEASURE_DELAY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MEASURE_DELAY) {}
    // TBD: need to figure out the min/max delay for HDVI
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

  class HDVI_PR_MEASURE_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    HDVI_PR_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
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

  class HDVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    HDVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT) {}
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

  class HDVI_PR_READ_MEASURE_AVERAGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_READ_MEASURE_AVERAGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0.0)  {}

    void Read (const utl_IPinML& pins, FloatM1D& results);
  };

  class HDVI_PR_READ_MEASURE_SAMPLES : public UTL_PROPERTY_FLOAT_PM2D
  {
  public:
    HDVI_PR_READ_MEASURE_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_FLOAT_PM2D(propertyId, usageFlags) {}

    void Read(const utl_IPinML& pins, FloatM2D& results);
  };

  class HDVI_PR_READ_MEASURE_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    HDVI_PR_READ_MEASURE_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, 0)  {}

    void Read(const utl_IPinML& pins, UnsignedM1D& results);
  };

  class HDVI_PR_MEASURE_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags);

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    void startMeasure(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st,
      VI_MEASURE_TYPE const measType);
    void startAtomicMeasure(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st,
      VI_MEASURE_TYPE const measType);
    void setMeasureType(
      const utl_IPinML& pins,
      VI_MEASURE_TYPE const measType);
    void setMeasureRange(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void setMeasureSamples(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void setMeasureSamplesAverageCount(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st);
    void measureAvgSamples(
      const utl_IPinML& pins,
      const UTL_VI_MEASURE_SETUP_STRUCT& st,
      VI_MEASURE_TYPE const measType);
    void setMeasType(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_FORCE_TYPE   forceType,
      VI_MEASURE_TYPE measType,
      bool isMeasTypeChanged);
    void setMeasRange(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_FORCE_TYPE   forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_TYPE tmpMeasType,
      bool isVRange,
      double actualMeasRange,
      unsigned int gangMultiplier);
    void checkCache(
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
      unsigned int samplesAverageCount,
      unsigned int & measFieldModified);
    void setMeasure(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int samplesAverageCount,
      CONNECT_STATE trigStartStatus,
      CONNECT_STATE trigStepStatus,
      unsigned int biggestNumOfAdcPins,
      double settlingDelay,
      unsigned int measFieldModified,
      unsigned int gangMultiplier);
    void setMeasure(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      utl_IPinML const & pins,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      MEASURE_METHOD measMethod,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int samplesAverageCount,
      CONNECT_STATE trigStartStatus,
      CONNECT_STATE trigStepStatus,
      unsigned int biggestNumOfAdcPins,
      double settlingDelay,
      unsigned int measFieldModified,
      unsigned int gangMultiplier);
    void setMeasure(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      csc::SignalID const & refSigrefID,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int samplesAverageCount,
      CONNECT_STATE trigStartStatus,
      CONNECT_STATE trigStepStatus,
      unsigned int biggestNumOfAdcPins,
      double settlingDelay,
      unsigned int measFieldModified,
      unsigned int gangMultiplier);
    void setMeasure(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      csc::SignalID const & refSigrefID,
      utl_IPinML const & pins,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      MEASURE_METHOD measMethod,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int samplesAverageCount,
      CONNECT_STATE trigStartStatus,
      CONNECT_STATE trigStepStatus,
      unsigned int biggestNumOfAdcPins,
      double settlingDelay,
      unsigned int measFieldModified,
      unsigned int gangMultiplier);
    void updateCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      double actualMeasRange,
      unsigned int measSamples,
      unsigned int samplesAverageCount,
      unsigned int measFieldModified);
    void updateCache(
      int inst,
      VI_MEASURE_TYPE measType,
      VI_MEASURE_MODE measMode,
      unsigned int measFieldModified);

      // Criteria IDs for startMeasure, startAtomicMeasure, and measureAvgSamples
      enum CRITERIA_ID
      {
        CRITERIA_ID_MEASURE_TYPE,
        CRITERIA_ID_MEASURE_MODE,
        CRITERIA_ID_MEASURE_RANGE,
        CRITERIA_ID_MEASURE_SAMPLES,
        CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT,
        CRITERIA_ID_FORCE_TYPE,  
        CRITERIA_ID_TRIG_STATUS_START,
        CRITERIA_ID_TRIG_STATUS_STEP,
        CRITERIA_ID_SOURCE,
        CRITERIA_ID_CONFIG_I,
        CRITERIA_ID_IFORCE_RANGE,
        CRITERIA_ID_VFORCE_RANGE,
        CRITERIA_ID_VFORCE,
        CRITERIA_ID_COMP_LOAD,
        CRITERIA_ID_COMP_TYPE,
        CRITERIA_ID_CONNECT_MODE, // Local, remote, VM, etc.
        CRITERIA_ID_DYNAMIC_GANGING_ENABLE
      };

      // Criteria ID for setMeasureRange
      enum CRITERIA_ID_MR 
      {
        CRITERIA_ID_MEASURE_TYPE_MR,
        CRITERIA_ID_MEASURE_RANGE_MR,
        CRITERIA_ID_FORCE_TYPE_MR,  
        CRITERIA_ID_SOURCE_MR,
        CRITERIA_ID_CONFIG_I_MR,
        CRITERIA_ID_IFORCE_RANGE_MR,
        CRITERIA_ID_VFORCE_RANGE_MR,
        CRITERIA_ID_VFORCE_MR,
        CRITERIA_ID_DYNAMIC_GANGING_ENABLE_MR
      };

      // Criteria ID for setMeasureType
      enum CRITERIA_ID_MT 
      {
        CRITERIA_ID_MEASURE_TYPE_MT,
        CRITERIA_ID_FORCE_TYPE_MT,  
        CRITERIA_ID_SOURCE_MT
      };

      // Criteria ID for setMeasureSamplesAverageCount
      enum CRITERIA_ID_MSAC
      {
        CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT_MSAC,
        CRITERIA_ID_SOURCE_MSAC
      };

      UTL_SERIALIZE_CRITERIA StartMeasureVCriteria;
      UTL_SERIALIZE_CRITERIA StartMeasureICriteria;
      UTL_SERIALIZE_CRITERIA MeasureVAverageCriteria;
      UTL_SERIALIZE_CRITERIA MeasureIAverageCriteria;
      UTL_SERIALIZE_CRITERIA MeasureVSamplesCriteria;
      UTL_SERIALIZE_CRITERIA MeasureISamplesCriteria;
      UTL_SERIALIZE_CRITERIA SetVRangeCriteria;
      UTL_SERIALIZE_CRITERIA SetIRangeCriteria;
      UTL_SERIALIZE_CRITERIA SetTypeCriteria;
      UTL_SERIALIZE_CRITERIA SetSamplesAvgCountCriteria;
  };

  //////////////////////////////
  // Compensation Section
  //////////////////////////////

  class HDVI_PR_COMPENSATIONV_CLOAD : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_COMPENSATIONV_CLOAD (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, CLOAD_1uF) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_CLOAD;
      max = MAX_CLOAD;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_CLOAD;
      max = MAX_CLOAD;
    }
  };

  class HDVI_PR_COMPENSATIONV_TYPE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_COMPENSATION_TYPE>
  {
  public:
    HDVI_PR_COMPENSATIONV_TYPE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D <UTL::VI_COMPENSATION_TYPE>(propertyId, usageFlags, maxResourcesPerBucket, VI_COMP_MIN_OVERSHOOT)
    {
      AddConstraint(VI_COMP_MIN_RISE_TIME);
      AddConstraint(VI_COMP_MIN_SETTLING_TIME);
      AddConstraint(VI_COMP_MIN_OVERSHOOT);
    }
  };

  class HDVI_PR_DEFAULT_BANDWIDTH : public UTL_PROPERTY_INT_PINML
  {
  public:
    HDVI_PR_DEFAULT_BANDWIDTH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    void Write(const utl_IPinML& pins, const int& value);
  };

  class HDVI_PR_BANDWIDTHV_SETUP : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_BANDWIDTHV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //////////////////////////////
  // Waveform Section
  //////////////////////////////

  class HDVI_PR_WAVEFORM_SAMPLES : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    HDVI_PR_WAVEFORM_SAMPLES(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MIN_WAVEFORM_SIZE_VIS) {}
    void GetConstraints(double& min, double& max) const
    {
      min = MIN_WAVEFORM_SIZE_PAS;
      max = MAX_WAVEFORM_SIZE_PAS;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_WAVEFORM_SIZE_PAS;
      max = MAX_WAVEFORM_SIZE_PAS;
    }
    void GetConstraints(const utl_IPinML& pins, UnsignedM1D & min, UnsignedM1D & max) const;
  };

  class HDVI_PR_WAVEFORM_RANGE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_WAVEFORM_RANGE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_VRANGE) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D & min, FloatM1D & max) const;
  };

  class HDVI_PR_WAVEFORM_SAMPLE_RATE : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_WAVEFORM_SAMPLE_RATE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MIN_SAMPLE_RATE_PAS) {}
    void GetConstraints(const utl_IPinML& pins, FloatM1D & min, FloatM1D & max) const;
  };

  class HDVI_PR_WAVEFORM_LOOP_COUNT : public UTL_PROPERTY_UNSIGNED_PM1D
  {
  public:
    HDVI_PR_WAVEFORM_LOOP_COUNT(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_UNSIGNED_PM1D(propertyId, usageFlags, maxResourcesPerBucket, MIN_WAVEFORM_LOOP_COUNT) {}
    void GetConstraints(unsigned int& min, unsigned int& max) const
    {
      min = MIN_WAVEFORM_LOOP_COUNT;
      max = MAX_WAVEFORM_LOOP_COUNT;
    }
  };

  // Record the waveform force type and range during load and they are used for validation in prepare
  const int invalidForceType(VI_FORCE_I + 100);
  struct WaveformForceTypeRange {
    VI_FORCE_TYPE forceType;
    FloatM forceRange;
  public:
    WaveformForceTypeRange() {
      forceType = static_cast<VI_FORCE_TYPE>(invalidForceType);
      forceRange = MAXDOUBLE;
    }
  };
  // map <waveformName, WaveformForceTypeRange>
  typedef std::map<std::string, WaveformForceTypeRange> WaveformForceTypeRangeMap;
  WaveformForceTypeRangeMap waveformForceTypeRangeMapSlots[MAX_SLOTS];

  // PAS waveform information for load
  struct PasWaveformLoadedInfo {
    bool isOddChanLoaded;
    bool isEvenChanLoaded;
  public:
    PasWaveformLoadedInfo() {
      isOddChanLoaded = false;
      isEvenChanLoaded = false;
    }
  };
  // map <waveformName, PasWaveformLoadedInfo>
  typedef std::map<std::string, PasWaveformLoadedInfo> PasWaveformLoadedInfoMap;
  PasWaveformLoadedInfoMap pasWaveformLoadedInfoMapSlots[MAX_SLOTS];

  // PAS waveform information for start/stop
  struct PasWaveformStartedInfo {
    bool isOddChanStarted;
    bool isEvenChanStarted;
  public:
    PasWaveformStartedInfo() {
      isOddChanStarted = false;
      isEvenChanStarted = false;
    }
  };
  // map <waveformName, PasWaveformStartedInfo>
  typedef std::map<std::string, PasWaveformStartedInfo> PasWaveformStartedInfoMap;
  PasWaveformStartedInfoMap pasWaveformStartedInfoMapSlots[MAX_SLOTS];

  const unsigned int ODD_CHAN_BIT(0x1);
  const unsigned int EVEN_CHAN_BIT(0x2);
  const unsigned int BOTH_CHAN_BIT(ODD_CHAN_BIT | EVEN_CHAN_BIT);

  class HDVI_PR_WAVEFORM_LOAD : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_WAVEFORM_LOAD(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);

  private:
    void setWaveformForceTypeRangeMap(
      std::string const &waveformName,
      int slot,
      SITE const &site,
      VI_FORCE_TYPE forceType,
      double forceRange);
    bool checkWaveformDataAgainstRange(UTL_VI_WAVEFORM_LOAD_STRUCT const & st, FloatM& rangeM) const;
    void getWaveformSamples(UTL_VI_WAVEFORM_LOAD_STRUCT const & st, UnsignedM & samplesM) const;
    void setLoadWaveform(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_SOURCE_TYPE source,
      std::string const & waveformName,
      CSC::DMD::CSCForceMode mode,
      double actualForceRange,
      double waveformRange,
      std::vector<double> const & sampleData,
      VI_FORCE_TYPE forceType,
      unsigned int gangMultiplier);
  };

  // map<instance, {waveform name, waveform ptr}>
  typedef std::map<int, std::pair<std::string, UTL_DSP_WAVEFORM *>> ChannelToWaveformMap;
  ChannelToWaveformMap channelToWaveformMap;

  class HDVI_PR_WAVEFORM_PREPARE : public UTL_PROPERTY_INT_PINML
  {
  public:
    HDVI_PR_WAVEFORM_PREPARE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    bool Validate(utl_IPinML const &pins, int const &value) const;
    void Write(utl_IPinML const &pins, int const &value);
  private:
    unsigned int getWaveformStartAddress(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      std::string const & waveformName);
    void setPrepareWaveform(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_SOURCE_TYPE source,
      double sampleRate,
      unsigned int loopCount,
      CONNECT_STATE trigStartStatus,
      CONNECT_STATE trigStepStatus,
      std::string const & waveformName);
    void setPrepareWaveform(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_SOURCE_TYPE source,
      double sampleRate,
      unsigned int loopCount,
      CONNECT_STATE trigStartStatus,
      CONNECT_STATE trigStepStatus,
      unsigned int startAddress,
      unsigned int stopAddress);
  };

  class HDVI_PR_WAVEFORM_START : public UTL_PROPERTY_INT_PINML
  {
  public:
    HDVI_PR_WAVEFORM_START(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write (const utl_IPinML& pins, const int& value);

  private:
    void setStartWaveform(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_SOURCE_TYPE source,
      CONNECT_STATE trigStartStatus,
      CONNECT_STATE trigStepStatus,
      unsigned int samples,
      bool isForceCurrent,
      bool isGang);
  };

  class HDVI_PR_WAVEFORM_STOP : public UTL_PROPERTY_INT_PINML
  {
  public:
    HDVI_PR_WAVEFORM_STOP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags ) {}

    void Write (const utl_IPinML& pins, const int& value);

  private:
    void setStopWaveform(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_SOURCE_TYPE source);
  };

  class HDVI_PR_WAVEFORM_DELETE : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_WAVEFORM_DELETE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class HDVI_PR_WAVEFORM_SETUP_READ : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_WAVEFORM_SETUP_READ(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //////////////////////////////
  // Misc Section
  //////////////////////////////

  class HDVI_PR_TIMEOUT : public UTL_PROPERTY_FLOAT_S
  {
  public:
    HDVI_PR_TIMEOUT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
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

  class HDVI_PR_WAIT : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    HDVI_PR_WAIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value);
  };

  class HDVI_PR_WAIT_FOR_CHARGE : public UTL_PROPERTY_BOOL_PM1D
  {
  public:
    HDVI_PR_WAIT_FOR_CHARGE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_BOOL_PM1D(propertyId, usageFlags, maxResourcesPerBucket, false) {}

    void Read (const utl_IPinML& pins, BoolM1D& value);
  };

  class HDVI_PR_ALARM_STATUS : public UTL_PROPERTY_STRUCT_PINML
	// ReadAlarms extended with an AlarmToClear mask and as a result
	// *_PR_ALARM_STATUS properties became the UTL_PROPERTY_STRUCT_PINML properties
	// SPR_150609 - Osprey: Transient Detection
  {
  public:
    HDVI_PR_ALARM_STATUS (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}

    void Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value);
  };

  class HDVI_PR_DUTY_CYCLE_CREDIT : public UTL_PROPERTY_FLOAT_PM1D
  {
  public:
    HDVI_PR_DUTY_CYCLE_CREDIT (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D(propertyId, usageFlags, maxResourcesPerBucket, DEFAULT_DUTY_CYCLE_CREDIT) {}

    void Read(const utl_IPinML& pins, FloatM1D& value);
  };

  class HDVI_PR_VRAIL_MAX : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    HDVI_PR_VRAIL_MAX (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, MAX_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = DEFAULT_VOLTAGE;
      max = MAX_VOLTAGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = DEFAULT_VOLTAGE;
      max = MAX_VOLTAGE;
    }
  };

  class HDVI_PR_VRAIL_MIN : public UTL_PROPERTY_FLOAT_PM1D {
  public:
    HDVI_PR_VRAIL_MIN (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_FLOAT_PM1D (propertyId, usageFlags, maxResourcesPerBucket, MIN_VOLTAGE) {}
    void GetConstraints (double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = DEFAULT_VOLTAGE;
    }
    void GetConstraints(int hwtype, double& min, double& max) const
    {
      min = MIN_VOLTAGE;
      max = DEFAULT_VOLTAGE;
    }
  };

  class HDVI_PR_RAILSV_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_RAILSV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const { return true; }
    void Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  class HDVI_PR_SOURCE : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_SOURCE_TYPE>
  {
  public:
    HDVI_PR_SOURCE(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_SOURCE_TYPE> (propertyId, usageFlags, maxResourcesPerBucket, VI_SOURCE_VIS)
    {
      AddConstraint(VI_SOURCE_VIS);
      AddConstraint(VI_SOURCE_PAS);
    }
    void Write (const utl_IPinML& pins, const VISourceM1D& value);

  private:
    void setSource(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_SOURCE_TYPE source,
      VI_GATE_STATE gateState,
      VI_CONNECT_PATH path,
      VI_CONNECT_MODE hsMode,
      VI_FORCE_TYPE forceType,
      VI_MEASURE_TYPE measType,
      double force,
      double vForceRange,
      double iForceRange,
      unsigned int gangMultiplier);
  };

  class HDVI_PR_ACCURACY : public UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE>
  {
  public:
    HDVI_PR_ACCURACY(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_ACCURACY_MODE> (propertyId, usageFlags, maxResourcesPerBucket, VI_ACCURACY_LOW)
    {
      AddConstraint(VI_ACCURACY_HIGH);
      AddConstraint(VI_ACCURACY_LOW);
    }
    void Write (const utl_IPinML& pins, const VIAccuracyM1D& value);
    void Read (const utl_IPinML& pins, VIAccuracyM1D& value);
  };

  class HDVI_PR_INITIALIZE: public UTL_PROPERTY_INT_PINML
  {
  public:
    HDVI_PR_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}

    void Write (const utl_IPinML& pins, const int& value);

  private:
    void setInit(
      CSCInstrumentType *instrument,
      csc::SignalID const & sigrefID,
      VI_GATE_STATE gateState);
  };

  class HDVI_PR_CLEAR_INSTRUMENT_PTR: public UTL_PROPERTY_INT_PINML
  {
  public:
    HDVI_PR_CLEAR_INSTRUMENT_PTR (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_INT_PINML(propertyId, usageFlags) {}
    void Write (const utl_IPinML& pins, const int& value)
    {
      VI_HDVI_DRIVER::ClearInstrumentPtr();
    }
  };

  //////////////////////////////
  // Ripple Section
  //////////////////////////////

  class HDVI_PR_RIPPLE_CONNECT_PATH: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH>
  {
  public:
    HDVI_PR_RIPPLE_CONNECT_PATH (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_CONNECT_PATH> (propertyId , usageFlags , maxResourcesPerBucket, VI_RIPPLE_DISCONNECTED)
    {
      AddConstraint(VI_RIPPLE_SOURCE);
      AddConstraint(VI_RIPPLE_DISCONNECTED);
    }
  };

  class HDVI_PR_RIPPLE_MODE: public UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE>
  {
  public:
    HDVI_PR_RIPPLE_MODE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
      : UTL_PROPERTY_ENUM_PM1D<UTL::VI_RIPPLE_MODE> (propertyId , usageFlags , maxResourcesPerBucket, VI_RIPPLE_NONINVERTED)
    {
      AddConstraint(VI_RIPPLE_NONINVERTED);
    }
  };

  class HDVI_PR_CONNECT_RIPPLE_SETUP: public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_CONNECT_RIPPLE_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags) {}
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
  };

  //-------------------------------------------------------------------------------
  // HDVI_PR_CONNECT_STATE_ABUS
  //-------------------------------------------------------------------------------
  class HDVI_PR_CONNECT_STATE_ABUS : public UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE>
  {
    public:
      // constructor
        HDVI_PR_CONNECT_STATE_ABUS(VI_PR property_id, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket)
        : UTL_PROPERTY_ENUM_PM1D<CONNECT_STATE> (property_id, usageFlags, maxResourcesPerBucket, CONNECT_OFF)
      {
        // add valid connection paths: ABUS, analog bus and auxiliary
        AddConstraint(CONNECT_ON);
        AddConstraint(CONNECT_OFF);
      }
  };

  //-------------------------------------------------------------------------------
  // HDVI_PR_CFM (Connect, Force, Measure)
  //-------------------------------------------------------------------------------

  /// A CFM structure for efficiently performing GateOn actions
  struct HDVI_CFM_GATEON_STRUCT
  {
    csc::SignalID       SigRefID;
    double              ForceValue;
    double              ForceRange;
    double              ClampMax;
    double              ClampMin;
    double              MeasRange;

    /// Constructor for HDVI_CFM_GATEON_STRUCT
    HDVI_CFM_GATEON_STRUCT (
      csc::SignalID       sigRefID,
      double              forceValue,
      double              forceRange,
      double              clampMax,
      double              clampMin,
      double              measRange
    )
      :
      SigRefID           ( sigRefID ),
      ForceValue         ( forceValue ),
      ForceRange         ( forceRange ),
      ClampMax           ( clampMax ),
      ClampMin           ( clampMin ),
      MeasRange          ( measRange )
      { }
  };

  class HDVI_PR_CFM : public UTL_PROPERTY_STRUCT_PINML
  {
  public:
    HDVI_PR_CFM (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags)
      : UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
    {
    	// associate the setup changes needed with the actions to accomplish them
    	// the vector is indexed by the value of the bits set within the mask of CFM_SETUP_NEEDED
    	// the value of each vector element is a mask of bits indicating which actions will be performed (in order from left to right)
    	setupActions.push_back(CFM_SETUP_NOT_NEEDED);
    	setupActions.push_back(                                                          CFM_CONNECT | CFM_ENABLE_FORCE              );
    	setupActions.push_back(                                                                                           CFM_GATE_ON);
    	setupActions.push_back(                                                          CFM_CONNECT | CFM_ENABLE_FORCE | CFM_GATE_ON);
    	setupActions.push_back(                                      CFM_SETUP_MEASURE                                               );
    	setupActions.push_back(                                      CFM_SETUP_MEASURE | CFM_CONNECT | CFM_ENABLE_FORCE              );
    	setupActions.push_back(                                      CFM_SETUP_MEASURE |                                  CFM_GATE_ON);
    	setupActions.push_back(                                      CFM_SETUP_MEASURE | CFM_CONNECT | CFM_ENABLE_FORCE | CFM_GATE_ON);
    	setupActions.push_back(                    CFM_SETUP_FORCE                                                                   );
    	setupActions.push_back(                    CFM_SETUP_FORCE |                     CFM_CONNECT | CFM_ENABLE_FORCE              );
    	setupActions.push_back(                    CFM_SETUP_FORCE |                                                      CFM_GATE_ON);
    	setupActions.push_back(                    CFM_SETUP_FORCE |                     CFM_CONNECT | CFM_ENABLE_FORCE | CFM_GATE_ON);
    	setupActions.push_back(                    CFM_SETUP_FORCE | CFM_SETUP_MEASURE                                               );
    	setupActions.push_back(                    CFM_SETUP_FORCE | CFM_SETUP_MEASURE | CFM_CONNECT | CFM_ENABLE_FORCE              );
    	setupActions.push_back(                    CFM_SETUP_FORCE | CFM_SETUP_MEASURE |                                  CFM_GATE_ON);
    	setupActions.push_back(                    CFM_SETUP_FORCE | CFM_SETUP_MEASURE | CFM_CONNECT | CFM_ENABLE_FORCE | CFM_GATE_ON);
    }
    void InitSerializerCriteria();
    bool Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const;
    void Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value);
    bool setupFM(UTL_SERIALIZER_DMD_ITER& siter, CSCInstrumentType *instrument, unsigned short setupNeeded,
                 unsigned int gangMultiplier, std::vector<HDVI_CFM_GATEON_STRUCT>& gateOnData,
                 double actualForceRange, double actualMeasRange);

  private:
    std::vector<unsigned short> setupActions;

    // Criteria IDs
    enum CRITERIA_ID
    {
        // Criteria associated with properties that the CFM call can change
        CRITERIA_ID_GATE_STATE,
        CRITERIA_ID_FORCE_TYPE,
        CRITERIA_ID_MEASURE_TYPE,
        CRITERIA_ID_MEASURE_SAMPLES,
        CRITERIA_ID_FORCE_VALUE,
        CRITERIA_ID_FORCE_RANGE,
        CRITERIA_ID_CLAMP_MIN,
        CRITERIA_ID_CLAMP_MAX,
        CRITERIA_ID_MEASURE_RANGE,
        // Criteria associated with properties that the CFM call will not change
        // - no serializer.SetXxx() should be called for these items
        // - only GetOldXxxValue() should be called for these items
        CRITERIA_ID_CONFIG_I,     // Max current indicative of ganging
        CRITERIA_ID_COMP_LOAD,
        CRITERIA_ID_COMP_TYPE,
        CRITERIA_ID_OTHER_FORCE_VALUE,
        CRITERIA_ID_OTHER_FORCE_RANGE,
        CRITERIA_ID_OTHER_CLAMP_MIN,
        CRITERIA_ID_OTHER_CLAMP_MAX,
        CRITERIA_ID_OTHER_MEASURE_RANGE,
        // Criteria associated with SPR 168653
        CRITERIA_ID_MEASURE_TYPE_CACHE,
        CRITERIA_ID_FORCE_VALUE_CACHE,
        CRITERIA_ID_MEASURE_RANGE_CACHE,
#ifdef CFM_DEBUG_SERIALIZATION
        CRITERIA_ID_GATE_STATE_CACHE,
        CRITERIA_ID_FORCE_TYPE_CACHE,
        CRITERIA_ID_MEASURE_SAMPLES_CACHE,
        CRITERIA_ID_FORCE_RANGE_CACHE,
        CRITERIA_ID_CLAMP_MIN_CACHE,
        CRITERIA_ID_CLAMP_MAX_CACHE
#endif
    };
    // The UTL_SERIALIZER_SCALAR behavior is to force broadcasting (UTL_SERIALIZER_ITER::PARALLEL_GROUPS mode) as much as possible.
    // About the only way to get full serialization per pin/site behavior (UTL_SERIALIZER_ITER::SERIAL_GROUP mode) is
    // [a] the RTVs should be non-redundant or the UTL_SERIALIZE_CRITERIA parameter for disabling the redundancy check must be set, or
    // [b] there should be a non-constant criterion for which there is no RTV and the cache values are non-homogenous.
    UTL_SERIALIZE_CRITERIA m_Criteria_FIMI;
    UTL_SERIALIZE_CRITERIA m_Criteria_FIMV;
    UTL_SERIALIZE_CRITERIA m_Criteria_FVMI;
    UTL_SERIALIZE_CRITERIA m_Criteria_FVMV;
  };

  static HDVI_PR_CFM* PrCFM(NULL);

  //////////////////////////////
  // PinType section
  //////////////////////////////

  class HDVI_PIN_TYPE_INTERPRETER : public VI_PIN_TYPE_INTERPRETER
  {
    public:
      HDVI_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket);
      virtual ~HDVI_PIN_TYPE_INTERPRETER();

      virtual void Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value);

    private:
       int maxResources;
       int *UsageMap;
  };

  static struct {
    int NChans;
    int Mask;
    int ChanOffset;
  } HDVIGangInfo[] = {
    { 1, 0x0, 0 },		// 1 channel
    { 2, 0x1, 72 },		// 2 channels
    { 4, 0x3, 108 },		// 3 channels
    { 4, 0x3, 108 },		// 4 channels
    { 8, 0x7, 126 },		// 5 channels
    { 8, 0x7, 126 },		// 6 channels
    { 8, 0x7, 126 },		// 7 channels
    { 8, 0x7, 126 },		// 8 channels
  };

  //**********************************
  // Caching Variable Declarations
  //**********************************

  // Config/Connect
  static HDVI_PR_CONFIG_V*              PrConfigV                   = NULL;
  static HDVI_PR_CONFIG_I*              PrConfigI                   = NULL;
  static HDVI_PR_CONFIG_MODE*           PrConfigMode                = NULL;
  static HDVI_PR_CONNECT_SETUP*         PrConnectSetup              = NULL;
  static HDVI_PR_CONNECT_PATH*          PrConnectPath               = NULL;
  static HDVI_PR_CONNECT_PATH*          PrSavedConnectPath          = NULL;
  static HDVI_PR_HS_CONNECT_MODE*       PrHsConnectMode             = NULL;
  static HDVI_PR_LS_CONNECT_MODE*       PrLsConnectMode             = NULL;
  static HDVI_PR_SWITCH_MODE*           PrSwitchMode                = NULL;
  static HDVI_PR_GATE_STATE*            PrGateState                 = NULL;
  static HDVI_PR_MEASURE_TRIGGER_STATUS*       PrMeasureTrigStatusStart  = NULL;
  static HDVI_PR_MEASURE_TRIGGER_STATUS*       PrMeasureTrigStatusStep   = NULL;
  static HDVI_PR_MEASURE_TRIGGER_SYNCREF*      PrMeasureTrigSyncRefStart = NULL;
  static HDVI_PR_MEASURE_TRIGGER_SYNCREF*      PrMeasureTrigSyncRefStep  = NULL;
  static HDVI_PR_MEASURE_TRIGGER_SYNCREF_LINE* PrMeasureTrigSyncRefLineStart = NULL;
  static HDVI_PR_MEASURE_TRIGGER_SYNCREF_LINE* PrMeasureTrigSyncRefLineStep  = NULL;
  static HDVI_PR_SOURCE_TRIGGER_STATUS*        PrSourceTrigStatusStart   = NULL;
  static HDVI_PR_SOURCE_TRIGGER_STATUS*        PrSourceTrigStatusStep    = NULL;
  static HDVI_PR_SOURCE_TRIGGER_SYNCREF*       PrSourceTrigSyncRefStart  = NULL;
  static HDVI_PR_SOURCE_TRIGGER_SYNCREF*       PrSourceTrigSyncRefStep   = NULL;
  static HDVI_PR_SOURCE_TRIGGER_SYNCREF_LINE*  PrSourceTrigSyncRefLineStart  = NULL;
  static HDVI_PR_SOURCE_TRIGGER_SYNCREF_LINE*  PrSourceTrigSyncRefLineStep   = NULL;
  static HDVI_PR_CONNECT_STATE_ABUS*           PrConnectStateABUS = NULL;

  // Clamp/Force
  static HDVI_PR_ICLAMP_MIN*            PrIClampMin                 = NULL;
  static HDVI_PR_ICLAMP_MAX*            PrIClampMax                 = NULL;
  static HDVI_PR_VCLAMP_MIN*            PrVClampMin                 = NULL;
  static HDVI_PR_VCLAMP_MAX*            PrVClampMax                 = NULL;
  static HDVI_PR_VFORCE_VIS*            PrVForceVis                 = NULL;
  static HDVI_PR_VFORCE_PAS*            PrVForcePas                 = NULL;
  static HDVI_PR_VFORCE*                PrVForce                    = NULL;
  static HDVI_PR_VFORCE_RANGE_VIS*      PrVForceRangeVis            = NULL;
  static HDVI_PR_VFORCE_RANGE_PAS*      PrVForceRangePas            = NULL;
  static HDVI_PR_VFORCE_RANGE*          PrVForceRange               = NULL;
  static HDVI_PR_IFORCE*                PrIForce                    = NULL;
  static HDVI_PR_IFORCE_RANGE*          PrIForceRange               = NULL;
  static HDVI_PR_FORCE_TYPE*            PrForceType                 = NULL;
  static HDVI_PR_FORCEV_SETUP*          PrForceVsetup               = NULL;
  static HDVI_PR_FORCEI_SETUP*          PrForceIsetup               = NULL;

  // Measure
  static HDVI_PR_INVALID_MEASURE_VALUE* PrMeasureInvalid            = NULL;
  static HDVI_PR_MEASURE_TYPE*          PrMeasureType               = NULL;
  static HDVI_PR_MEASURE_VRANGE*        PrMeasureVRange             = NULL;
  
  static HDVI_PR_DYNAMIC_GANGING_ENABLE* PrDynamicGangingEnable     = NULL;
  static HDVI_PR_MEASURE_IRANGE*        PrMeasureIRange             = NULL;
  static HDVI_PR_MEASURE_IRANGE_CACHE*  PrMeasureIRangeCache        = NULL;
  static HDVI_PR_MEASURE_MODE*          PrMeasureMode               = NULL;
  static HDVI_PR_MEASURE_SAMPLES*       PrMeasureSamples            = NULL;
  static HDVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT* PrMeasureSamplesAverageCount = NULL;
  static HDVI_PR_MEASURE_DELAY*         PrMeasureDelay              = NULL;
  static HDVI_PR_MEASURE_METHOD*        PrMeasureMethod             = NULL;
  static HDVI_PR_MEASURE_FILTER_TYPE*   PrMeasureFilterType         = NULL;
  static HDVI_PR_MEASURE_FILTER_FREQUENCY* PrMeasureFilterFrequency = NULL;

  // Compensation

  static HDVI_PR_COMPENSATIONV_CLOAD*   PrCompensationVCLoad        = NULL;
  static HDVI_PR_COMPENSATIONV_TYPE*    PrCompensationVType         = NULL;

  // Waveform

  static HDVI_PR_WAVEFORM_SAMPLES*      PrWaveformSamples           = NULL;
  static HDVI_PR_WAVEFORM_RANGE*        PrWaveformRange             = NULL;
  static HDVI_PR_WAVEFORM_SAMPLE_RATE*  PrWaveformSampleRate        = NULL;
  static HDVI_PR_WAVEFORM_LOOP_COUNT*   PrWaveformLoopCount         = NULL;

  // Misc
  static HDVI_PR_TIMEOUT*               PrTimeout                   = NULL;
  static HDVI_PR_VRAIL_MAX*             PrRailMax                   = NULL;
  static HDVI_PR_VRAIL_MIN*             PrRailMin                   = NULL;
  static HDVI_PR_SOURCE*                PrSource                    = NULL;

  // ripple
  static HDVI_PR_RIPPLE_CONNECT_PATH*   PrRippleConnectPath         = NULL;
  static HDVI_PR_RIPPLE_MODE*           PrRippleMode                = NULL;

  // Other global variables
  static VIForceTypeS                   WaveformForceType           = VI_FORCE_V; // default waveform force type

  typedef std::map<int, unsigned int> GangMultiplierMap;
  GangMultiplierMap gangMultiplierMap;

} // namespace

int VI_HDVI_DRIVER::hwType = UTL_INVALID_HARDWARE_TYPE;
CSCInstrumentType * VI_HDVI_DRIVER::m_instrument = 0;
bool VI_HDVI_DRIVER::m_isSotCalledFirstTime = true;

// VI_HDVI_DRIVER class
// driver name is the unique driver directory name
VI_HDVI_DRIVER::VI_HDVI_DRIVER() :
  UTL_DRIVER("hdvi", "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // Register all supported hardware types:
  hwType= RegisterHardwareType(UTL_DMD_HWTYPE_HDVI);
}

utl_HWAttr& VI_HDVI_DRIVER::GetHdviHWAttrFilter()
{
    static utl_HWAttr hwAttrFilter;

    if (hwAttrFilter.GetNumHWTypes() == 0) {
        if (hwType != UTL_INVALID_HARDWARE_TYPE) 
            hwAttrFilter.Add(hwType);
        hwAttrFilter.DisableInvalidPins(); // Filter out NULL PinType
    }

    return hwAttrFilter;
}

////////////////////////////////////////////////////////////////////////
//
//		GDT Class
//
// Define the GDT class here to be used up by this physical driver
//

class HDVI_GDT_Instrument : public UTL_VI_GDT_Instrument
{

public:

  HDVI_GDT_Instrument(int hw_type) : UTL_VI_GDT_Instrument(hw_type)
  {
    //std::cout << " Call contructor: HDVI_GDT_Instrument" << std::endl;
  }

  virtual ~HDVI_GDT_Instrument()
  { }

  virtual void InitializeSpecific(void);
};

void HDVI_GDT_Instrument::InitializeSpecific( void )
{
  const	char *xmlFile = "HDVI.xml" ;

  //printf( "\n *****     Initialize Specific HDVI_GDT_Instrument\n" );

  //
  //    register the GDT panel for the hardware type
  //
  RegisterPanel("hdvi", VI_GDT_PANEL_MAIN, new UTL_GDT_PANEL("GDT_HDVI_Link", xmlFile, "HDVI", GetHardwareType()));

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
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL",   VI_MODE_LOCAL);   // LOCAL
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE",  VI_MODE_REMOTE);  // REMOTE
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 2, "VI_MODE_VM",      VI_MODE_VM);      // VM
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 3, "VI_MODE_THROUGH", VI_MODE_THROUGH); // THROUGH

  //    connect LS mode enums
  //
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL", VI_MODE_LOCAL);    // LOCAL
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_REMOTE", VI_MODE_REMOTE);  // REMOTE

  //    measure method enums
  //
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL); //	PARALLEL
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL",   MEASURE_SERIAL);   //	SERIAL

  //    switch mode enumVI_GDT_PR_ACCURACYs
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

  //    compensation type enums
  //
  LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 0, "VI_COMP_MIN_RISE_TIME",     VI_COMP_MIN_RISE_TIME );     // MIN RISE TIME
  LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 1, "VI_COMP_MIN_SETTLING_TIME", VI_COMP_MIN_SETTLING_TIME ); // MIN SETTLING TIME
  LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 2, "VI_COMP_MIN_OVERSHOOT",	   VI_COMP_MIN_OVERSHOOT );     // MIN OVERSHOOT

  //	ripple path enums
  //
  LoadEnum(VI_GDT_PR_RIPPLE_PATH, 0, "VI_RIPPLE_SOURCE",       VI_RIPPLE_SOURCE );       // SOURCE
  LoadEnum(VI_GDT_PR_RIPPLE_PATH, 1, "VI_RIPPLE_DISCONNECTED", VI_RIPPLE_DISCONNECTED ); // DISCONNECT

  //    source enums
  //
  LoadEnum(VI_GDT_PR_SOURCE,  0, "VI_SOURCE_VIS", VI_SOURCE_VIS); // SOURCE VIS
  LoadEnum(VI_GDT_PR_SOURCE,  1, "VI_SOURCE_PAS", VI_SOURCE_PAS); // SOURCE PAS

  //    accuracy enums
  //
  LoadEnum(VI_GDT_PR_ACCURACY,  0, "VI_ACCURACY_HIGH", VI_ACCURACY_HIGH); // ACCURACY HIGH
  LoadEnum(VI_GDT_PR_ACCURACY,  1, "VI_ACCURACY_LOW",  VI_ACCURACY_LOW);  // ACCURACY LOW

  //	measure types
  //
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  0, "VI_MEASURE_I",     VI_MEASURE_I); // MEASURE I
  LoadEnum(VI_GDT_PR_MEASURE_TYPE,  1, "VI_MEASURE_V",     VI_MEASURE_V); // MEASURE V
}

// *****************************************************************************

void VI_HDVI_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // determine tester type
  // must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty() || (testerType.compare("DMD") && testerType.compare("PHX")))
    return; // no tester type found (when no user_config)

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrc(new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_DMD_HWTYPE_HDVI, MAX_CHANNELS_PER_BOARD_HDVI, 1, 1, EVc_AnalogPin, PINTYPE_VI_PIN));
    rsrc -> SetMaxSite(CSCHDVI::HDVI_NUMBEROFSITES-1);	// HDVI firmware supports 1023 sites max, site 1024 is any site

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.Revision   	 = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    if (!testerType.compare("DMD")) { // DMD tester
      boardInfo.BoardName 	 = "DMD_HDVI";
      boardInfo.PartNumber 	 = "671-7642";
    }
    else if (!testerType.compare("PHX")) { // PHX tester
      boardInfo.BoardName 	 = "PHX_HDVI";
      boardInfo.PartNumber 	 = "982-7642";
    }
    rsrc->AddHardwareType(hwType, boardInfo);

    std::vector<std::string> hdviPrefixes;
    hdviPrefixes.push_back("VI");
    rsrc->SetPrefixes(hdviPrefixes);

    RegisterResource(rsrc);
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  int const maxResourcesPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_CHANNELS_PER_BOARD_HDVI);

  // Register properties here.

  // local caches
  PrCapturedCount = new HDVI_PR_CAPTURED_COUNT(HDVI_PR_LOCAL,
    static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket, INVALID_CAPTURED_SAMPLE_COUNT);

  //--------Config/Connect

  // individual properties
  RegisterProperty (PrConfigV = new HDVI_PR_CONFIG_V(
    VI_PR_CONFIG_V, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty (PrConfigI = new HDVI_PR_CONFIG_I(
    VI_PR_CONFIG_I, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty (PrConfigMode = new HDVI_PR_CONFIG_MODE(
    VI_PR_CONFIG_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  // individual properties
  RegisterProperty(PrConnectPath = new HDVI_PR_CONNECT_PATH(
    VI_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  PrSavedConnectPath = new HDVI_PR_CONNECT_PATH(
      VI_PR_CONNECT_PATH, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket);
  RegisterProperty(PrHsConnectMode = new HDVI_PR_HS_CONNECT_MODE(
    VI_PR_HS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrLsConnectMode = new HDVI_PR_LS_CONNECT_MODE(
    VI_PR_LS_CONNECT_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSwitchMode = new HDVI_PR_SWITCH_MODE(
    VI_PR_SWITCH_MODE,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrGateState = new HDVI_PR_GATE_STATE(
    VI_PR_GATE_STATE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureTrigStatusStart = new HDVI_PR_MEASURE_TRIGGER_STATUS(
    VI_PR_MEASURE_TRIGGER_STATUS_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureTrigStatusStep = new HDVI_PR_MEASURE_TRIGGER_STATUS(
    VI_PR_MEASURE_TRIGGER_STATUS_STEP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureTrigSyncRefStart = new HDVI_PR_MEASURE_TRIGGER_SYNCREF(
    VI_PR_MEASURE_TRIGGER_SYNCREF_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureTrigSyncRefStep = new HDVI_PR_MEASURE_TRIGGER_SYNCREF(
    VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureTrigSyncRefLineStart = new HDVI_PR_MEASURE_TRIGGER_SYNCREF_LINE(
    VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureTrigSyncRefLineStep = new HDVI_PR_MEASURE_TRIGGER_SYNCREF_LINE(
    VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSourceTrigStatusStart = new HDVI_PR_SOURCE_TRIGGER_STATUS(
    VI_PR_SOURCE_TRIGGER_STATUS_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSourceTrigStatusStep = new HDVI_PR_SOURCE_TRIGGER_STATUS(
    VI_PR_SOURCE_TRIGGER_STATUS_STEP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSourceTrigSyncRefStart = new HDVI_PR_SOURCE_TRIGGER_SYNCREF(
    VI_PR_SOURCE_TRIGGER_SYNCREF_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSourceTrigSyncRefStep = new HDVI_PR_SOURCE_TRIGGER_SYNCREF(
    VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSourceTrigSyncRefLineStart = new HDVI_PR_SOURCE_TRIGGER_SYNCREF_LINE(
    VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSourceTrigSyncRefLineStep = new HDVI_PR_SOURCE_TRIGGER_SYNCREF_LINE(
    VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  //--------Clamp/Force

  // individual properties
  RegisterProperty(PrIClampMin = new HDVI_PR_ICLAMP_MIN(
    VI_PR_ICLAMP_MIN, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrIClampMax = new HDVI_PR_ICLAMP_MAX(
    VI_PR_ICLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrVClampMin = new HDVI_PR_VCLAMP_MIN(
    VI_PR_VCLAMP_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrVClampMax = new HDVI_PR_VCLAMP_MAX(
    VI_PR_VCLAMP_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  // individual properties
  RegisterProperty(PrVForceVis  = new HDVI_PR_VFORCE_VIS(
    VI_PR_VFORCE_VIS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(PrVForcePas  = new HDVI_PR_VFORCE_PAS(
    VI_PR_VFORCE_PAS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(PrVForce  = new HDVI_PR_VFORCE(
    VI_PR_VFORCE, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrIForce = new HDVI_PR_IFORCE(
    VI_PR_IFORCE, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrVForceRangeVis = new HDVI_PR_VFORCE_RANGE_VIS(
    VI_PR_VFORCE_RANGE_VIS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(PrVForceRangePas = new HDVI_PR_VFORCE_RANGE_PAS(
    VI_PR_VFORCE_RANGE_PAS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(PrVForceRange = new HDVI_PR_VFORCE_RANGE(
    VI_PR_VFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrIForceRange = new HDVI_PR_IFORCE_RANGE(
    VI_PR_IFORCE_RANGE, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrForceType = new HDVI_PR_FORCE_TYPE(
    VI_PR_FORCE_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  // individual properties
  RegisterProperty(PrMeasureInvalid = new HDVI_PR_INVALID_MEASURE_VALUE(
    VI_PR_INVALID_MEASURE_VALUE,
    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty(PrMeasureType = new HDVI_PR_MEASURE_TYPE(
    VI_PR_MEASURE_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureVRange = new HDVI_PR_MEASURE_VRANGE(
    VI_PR_MEASURE_VRANGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  
  PrMeasureIRangeCache = new HDVI_PR_MEASURE_IRANGE_CACHE(
      VI_PR(0), (UTL_PROPERTY_DESCRIPTION) (
              UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket);
  RegisterProperty(PrMeasureIRange = new HDVI_PR_MEASURE_IRANGE(
    VI_PR_MEASURE_IRANGE, (UTL_PROPERTY_DESCRIPTION) (
            UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
          
  RegisterProperty(PrMeasureMode = new HDVI_PR_MEASURE_MODE(
    VI_PR_MEASURE_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureSamples = new HDVI_PR_MEASURE_SAMPLES(
    VI_PR_MEASURE_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty(PrMeasureSamplesAverageCount = new HDVI_PR_MEASURE_SAMPLES_AVERAGE_COUNT(
    VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty(PrMeasureDelay = new HDVI_PR_MEASURE_DELAY(
    VI_PR_MEASURE_DELAY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureMethod = new HDVI_PR_MEASURE_METHOD(
    VI_PR_MEASURE_METHOD, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty(PrMeasureFilterType = new HDVI_PR_MEASURE_FILTER_TYPE(
    VI_PR_MEASURE_FILTER_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrMeasureFilterFrequency = new HDVI_PR_MEASURE_FILTER_FREQUENCY(
    VI_PR_MEASURE_FILTER_FREQUENCY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  //--------Compensation

  RegisterProperty(PrCompensationVCLoad = new HDVI_PR_COMPENSATIONV_CLOAD (
    VI_PR_COMPENSATIONV_CLOAD, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY + UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));
  RegisterProperty(PrCompensationVType = new HDVI_PR_COMPENSATIONV_TYPE(
    VI_PR_COMPENSATIONV_TYPE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  //--------Waveform

  // individual properties

  RegisterProperty(PrWaveformSamples = new HDVI_PR_WAVEFORM_SAMPLES(
    VI_PR_WAVEFORM_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrWaveformRange = new HDVI_PR_WAVEFORM_RANGE(
    VI_PR_WAVEFORM_RANGE, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrWaveformSampleRate = new HDVI_PR_WAVEFORM_SAMPLE_RATE(
    VI_PR_WAVEFORM_SAMPLE_RATE, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxResourcesPerBucket));
  RegisterProperty(PrWaveformLoopCount = new HDVI_PR_WAVEFORM_LOOP_COUNT(
    VI_PR_WAVEFORM_LOOP_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  //--------Misc

  RegisterProperty(PrTimeout = new HDVI_PR_TIMEOUT(
    VI_PR_TIMEOUT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY)));
  RegisterProperty(PrRailMax = new HDVI_PR_VRAIL_MAX(
    VI_PR_VRAIL_MAX, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrRailMin = new HDVI_PR_VRAIL_MIN(
    VI_PR_VRAIL_MIN, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrSource = new HDVI_PR_SOURCE(
    VI_PR_SOURCE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY), maxResourcesPerBucket));
  RegisterProperty(new HDVI_PR_ACCURACY(
    VI_PR_ACCURACY, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));

  //--------Ripple
  RegisterProperty(PrRippleConnectPath = new HDVI_PR_RIPPLE_CONNECT_PATH(
    VI_PR_RIPPLE_CONNECT_PATH,(UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty(PrRippleMode = new HDVI_PR_RIPPLE_MODE(
    VI_PR_RIPPLE_MODE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));

  // Structure properties

  // Config
  RegisterProperty (new HDVI_PR_CONFIG_SETUP(
    VI_PR_CONFIG_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty (PrDynamicGangingEnable = new HDVI_PR_DYNAMIC_GANGING_ENABLE(
    VI_PR_DYNAMIC_GANGING_ENABLE,
    (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_VALIDATE), maxResourcesPerBucket));

   // Connect
  RegisterProperty(PrConnectSetup = new HDVI_PR_CONNECT_SETUP(
    VI_PR_CONNECT_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty(new HDVI_PR_SURETEST_SUPPORT(
      VI_PR_SURETEST_SUPPORT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new HDVI_PR_TRIGGER_CONNECT(
    VI_PR_TRIGGER_CONNECT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  // Force
  RegisterProperty(PrForceVsetup = new HDVI_PR_FORCEV_SETUP(
    VI_PR_FORCEV_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty(PrForceIsetup = new HDVI_PR_FORCEI_SETUP(
    VI_PR_FORCEI_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  // Measure
  // Since the HDVI is a DMD based instrument that utilizes the DMD service layer, which is not written to be thread safe,
  // the properties that perform readback of measurements from the hardware can not be tagged with UTL_PROPERTY_THREAD_SAFE.
  RegisterProperty( new HDVI_PR_MEASURE_INITIALIZE(
    VI_PR_MEASURE_INITIALIZE, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty( new HDVI_PR_MEASURE_CLEAR(
    VI_PR_MEASURE_CLEAR, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(new HDVI_PR_MEASURE_SETUP(
    VI_PR_MEASURE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty(new HDVI_PR_READ_MEASURE_AVERAGE(
    VI_PR_READ_MEASURE_AVERAGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxResourcesPerBucket));
  RegisterProperty(new HDVI_PR_READ_MEASURE_SAMPLES(
    VI_PR_READ_MEASURE_SAMPLES, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new HDVI_PR_READ_MEASURE_COUNT(
    VI_PR_READ_MEASURE_COUNT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY), maxResourcesPerBucket));
  //
  RegisterProperty (PrConnectStateABUS = new HDVI_PR_CONNECT_STATE_ABUS(VI_PR_CONNECT_STATE_ABUS, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_CACHE_ONLY), maxResourcesPerBucket));
  RegisterProperty (new HDVI_PR_ABUS_CONNECT_SETUP());
  RegisterProperty (new HDVI_PR_ABUS_CONNECT_QUERY());

  // Compensation
  RegisterProperty(new HDVI_PR_DEFAULT_BANDWIDTH(
    VI_PR_DEFAULT_BANDWIDTH, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE |  UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(new HDVI_PR_BANDWIDTHV_SETUP(
    VI_PR_BANDWIDTHV_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  // Waveform
  RegisterProperty(new HDVI_PR_WAVEFORM_LOAD(
    VI_PR_WAVEFORM_LOAD, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty(new HDVI_PR_WAVEFORM_PREPARE(
    VI_PR_WAVEFORM_PREPARE, static_cast<UTL_PROPERTY_DESCRIPTION>(
      UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new HDVI_PR_WAVEFORM_START(
    VI_PR_WAVEFORM_START, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(new HDVI_PR_WAVEFORM_STOP(
    VI_PR_WAVEFORM_STOP, (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(new HDVI_PR_WAVEFORM_DELETE(
    VI_PR_WAVEFORM_DELETE,
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(new HDVI_PR_WAVEFORM_SETUP_READ(
    VI_PR_WAVEFORM_SETUP_READ,
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE)));

  // Misc
  RegisterProperty (new HDVI_PR_WAIT(
    VI_PR_WAIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty (new HDVI_PR_WAIT_FOR_CHARGE(
    VI_PR_WAIT_FOR_CHARGE, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(new HDVI_PR_ALARM_STATUS(
    VI_PR_ALARM_STATUS, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE)));
  RegisterProperty(new HDVI_PR_DUTY_CYCLE_CREDIT(
    VI_PR_DUTY_CYCLE_CREDIT, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_READ_ONLY | UTL_PROPERTY_WITHOUT_CACHE), maxResourcesPerBucket));
  RegisterProperty(new HDVI_PR_RAILSV_SETUP(
    VI_PR_RAILSV_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty (new HDVI_PR_INITIALIZE(
    VI_PR_INITIALIZE,
    (UTL_PROPERTY_DESCRIPTION) (
      UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty (new HDVI_PR_CLEAR_INSTRUMENT_PTR(VI_PR_CLEAR_INSTRUMENT_PTR, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_GLOBAL_SS | UTL_PROPERTY_WITHOUT_LOCAL_SS)));

  // Ripple
  RegisterProperty(new HDVI_PR_CONNECT_RIPPLE_SETUP(
    VI_PR_CONNECT_RIPPLE_SETUP, (UTL_PROPERTY_DESCRIPTION) (UTL_PROPERTY_WRITE_ONLY)));

  // CFM : Connect, Force, Measure
  RegisterProperty (PrCFM = new HDVI_PR_CFM(VI_PR_CFM, (UTL_PROPERTY_DESCRIPTION)(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_GLOBAL_SS)));

  // Initialize the DUT Setup related properties
  initDeviceSetup( maxResourcesPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester());

  //---------DCLevels
  RegisterProperty (new VI_LEVELS_INTERPRETER 	(this, hwType));

  RegisterProperty (new HDVI_PIN_TYPE_INTERPRETER (this, hwType, maxResourcesPerBucket));

  RegisterProperty (new VI_MCL_EXECUTIVE        (this, hwType));

  // At this point all classes are created and can be referenced to
  PrGateState->InitSerializerCriteria();
  PrCFM->InitSerializerCriteria();

  // DCV properties. Register at the end since it may depend on apps properties
  if (UTL_DRIVER_MANAGER::IsUDSProgram()) {
    RegisterProperty(new HDVI_PR_CONNECT_SETUP_DIAG(VI_PR_CONNECT_SETUP_DIAG, UTL_PROPERTY_WRITE_ONLY));
  }

  //	register the GDT instrument for the hardware type
  //
  RegisterGDTInstrument(new HDVI_GDT_Instrument(hwType));
}

void VI_HDVI_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
  if (boardName.empty())
    return; // no tester type found (when no user_config)
  boardName += '_';
  boardName += UTL_DMD_HWTYPE_HDVI;
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, boardName.c_str());
}

CSCInstrumentType *VI_HDVI_DRIVER::GetInstrumentPtr()
{
    if (!m_instrument) {
        m_instrument = UTL_DMDGetInstrumentType(DMD_TYPE);
    }
    return m_instrument;
}

void VI_HDVI_DRIVER::initPropertyCachesForGang()
{
  GangMultiplierMap::iterator itr(gangMultiplierMap.begin());
  GangMultiplierMap::iterator end(gangMultiplierMap.end());
  for ( ; itr != end; ++itr) {
    int const inst(itr->first);
    unsigned int const gangMultiplier(itr->second);
    PrIClampMin->SetCache(inst, gangMultiplier * (-DEFAULT_ICLAMP));
    PrIClampMax->SetCache(inst, gangMultiplier * DEFAULT_ICLAMP);
    PrIForceRange->SetCache(inst, gangMultiplier * DEFAULT_IRANGE);
    PrMeasureIRange->SetCache(inst, gangMultiplier * MAX_IRANGE);
  }
}

void VI_HDVI_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
//  std::cout << "=> HDVI::ProcessEvent(" << (int)event << ")" << std::endl;

  // Get DMD HDVI Instrument for all pins (or pin independent)
  // Note that we are not using m_instrument here, because after the
  // UTL_DRIVER_EVENT_PROGRAM_PINMAP event the instrument pointers will change
  // and that will cause a crash if we save and use a pointer to invalid space.
  CSCInstrumentType *instrument = UTL_DMDGetInstrumentType(DMD_TYPE);

  if (!instrument)
    return; // resources not used (not created): nothing to do

  switch(event) {
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP:
    m_instrument = NULL;
    // need to initialize the source to VIS after the Adapterboard Resolve
    instrument->initSource();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
    PrCapturedCount->InitializeCache();
    channelToWaveformMap.clear();
    for (int slotIdx = 0; slotIdx < MAX_SLOTS; ++slotIdx) {
      pasWaveformStartedInfoMapSlots[slotIdx].clear();
    }

    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;)
      if (GetProperty(idx) && GetProperty(idx)->GetID() != VI_PR_CONFIG_I)
        GetProperty(idx)->InitializeCache();
    initPropertyCachesForGang();

    break;
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    PrCapturedCount->InitializeCache();
    channelToWaveformMap.clear();
    for (int slotIdx = 0; slotIdx < MAX_SLOTS; ++slotIdx) {
      waveformForceTypeRangeMapSlots[slotIdx].clear();
      pasWaveformLoadedInfoMapSlots[slotIdx].clear();
      pasWaveformStartedInfoMapSlots[slotIdx].clear();
    }
    // After POST_UNLOAD, no one cares WfLoadInfo so that do not waste time on clearing it.
    // WfLoadInfo::clear();
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    if ( ! VI_HDVI_DRIVER::GetInstrumentPtr()->getResetAtEOT() && ! m_isSotCalledFirstTime)
      break;
    m_isSotCalledFirstTime = false;

    PrCapturedCount->InitializeCache();
    channelToWaveformMap.clear();
    for (int slotIdx = 0; slotIdx < MAX_SLOTS; ++slotIdx) {
      pasWaveformStartedInfoMapSlots[slotIdx].clear();
    }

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
    GetProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT)->InitializeCache();
    // Compensation
    GetProperty(VI_PR_COMPENSATIONV_CLOAD)->InitializeCache();
    GetProperty(VI_PR_COMPENSATIONV_TYPE)->InitializeCache();
    // Misc
    GetProperty(VI_PR_ACCURACY)->InitializeCache();
    GetProperty(VI_PR_SOURCE)->InitializeCache();

    initPropertyCachesForGang();

    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: // = EOT

    if ( ! VI_HDVI_DRIVER::GetInstrumentPtr()->getResetAtEOT())
      break;

    PrCapturedCount->InitializeCache();
    channelToWaveformMap.clear();
    for (int slotIdx = 0; slotIdx < MAX_SLOTS; ++slotIdx) {
      pasWaveformStartedInfoMapSlots[slotIdx].clear();
    }

    // initialize property cache to match the hardware
    // Connect
    GetProperty(VI_PR_CONNECT_PATH)->InitializeCache();
    GetProperty(VI_PR_HS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_LS_CONNECT_MODE)->InitializeCache();
    GetProperty(VI_PR_SWITCH_MODE)->InitializeCache();
    GetProperty(VI_PR_GATE_STATE)->InitializeCache();
    // sync trigger
    GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_START)->InitializeCache();
    GetProperty(VI_PR_MEASURE_TRIGGER_STATUS_STEP)->InitializeCache();
    GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START)->InitializeCache();
    GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP)->InitializeCache();
    GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START)->InitializeCache();
    GetProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP)->InitializeCache();
    GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_START)->InitializeCache();
    GetProperty(VI_PR_SOURCE_TRIGGER_STATUS_STEP)->InitializeCache();
    GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_START)->InitializeCache();
    GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP)->InitializeCache();
    GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START)->InitializeCache();
    GetProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP)->InitializeCache();

    // TBD: Need to clear Sync in EOT ?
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
    GetProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT)->InitializeCache();
    // Compensation
    GetProperty(VI_PR_COMPENSATIONV_CLOAD)->InitializeCache();
    GetProperty(VI_PR_COMPENSATIONV_TYPE)->InitializeCache();
    // Misc
    GetProperty(VI_PR_ACCURACY)->InitializeCache();
    GetProperty(VI_PR_SOURCE)->InitializeCache();

    initPropertyCachesForGang();

    break;
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD: // handled by dmd_system
    // hardReset() is called to write reset register on board
    // should be same state as after UTL_DRIVER_EVENT_PROGRAM_POST_LOAD
    for (int slotIdx = 0; slotIdx < MAX_SLOTS; ++slotIdx) {
      waveformForceTypeRangeMapSlots[slotIdx].clear();
      pasWaveformLoadedInfoMapSlots[slotIdx].clear();
      pasWaveformStartedInfoMapSlots[slotIdx].clear();
    }
    // After POST_UNLOAD, no one cares WfLoadInfo so that do not waste time on clearing it.
    // WfLoadInfo::clear();
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  default:
    break;
  }
}

// function name must be get_<unique_driver_directory_name>_driver_instance
extern "C" UTL_DRIVER *get_hdvi_driver_instance()
{
  if (!driverInstance) {
    driverInstance = new VI_HDVI_DRIVER();
    propMgr = driverInstance->GetPropertyManager();
    waveformMgr = UTL_WAVEFORM_MANAGER::GetVIInstance();
  }
  return driverInstance;
}

/*******************************************************
*****            Config/Connect Section             ****
*******************************************************/

void HDVI_PR_CONFIG_I::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    *maxItr = PrConfigI->GetCache((*pinItr).GetInstance());
    *minItr = -(*maxItr);
  }
}

bool HDVI_PR_CONFIG_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;
  switch(st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
    // no-op: not supported but no fault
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

void HDVI_PR_CONFIG_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("CONFIG_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  const UTL_VI_CONFIG_SETUP_STRUCT& st =(const UTL_VI_CONFIG_SETUP_STRUCT&) value;

  switch (st.Task) {
  case UTL_VI_SET_CONFIG_INDEPENDENT_TASK:
  case  UTL_VI_SET_CONFIG_NO_MODE_TASK:
  case  UTL_VI_SET_CONFIG_WITH_MODE_TASK:
    // no-op: not supported but no fault - change ganging on the fly is not supported.
    break;
  default:
    break;
  }
}//write

void HDVI_PR_DYNAMIC_GANGING_ENABLE::Write(const utl_IPinML& pins, const BoolM1D &state)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a EnableDynamicGanging or DisableDynamicGanging for an undefined instrument type" << std::endl;
    return;
  }
  bool const dynamicGangingEnable(state.GetScalarValue());
  
  // get signal per pin
  for (utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr) {
//    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
//    instrument->setDynamicGangingEnable(sigrefID, dynamicGangingEnable);
      SetCache(pinItr->GetInstance(),dynamicGangingEnable);
  }

//  // update the dynamic ganging for the whole pin group
//  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
//  instrument->setDynamicGangingEnable(sigrefID, dynamicGangingEnable);
}

void HDVI_PR_DYNAMIC_GANGING_ENABLE::Read(const utl_IPinML& pins, BoolM1D &state)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a GetDynamicGangingEnable for an undefined instrument type" << std::endl;
    return;
  }

  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter dynamicGangingEnableItr(state, pinItr);
  // get signal per pin
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
//    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
//    bool dynamicGangingEnable(true);
//    // ganging is only supported in VIS mode (not PAS mode)
//    if (PrSource->GetCache((*pinItr).GetInstance()) == VI_SOURCE_VIS)
//      instrument->getDynamicGangingEnable(sigrefID, dynamicGangingEnable);
//    *dynamicGangingEnableItr = dynamicGangingEnable;
    *dynamicGangingEnableItr = GetCache(pinItr->GetInstance());
  }
}

HDVI_PR_GATE_STATE::HDVI_PR_GATE_STATE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags, int maxResourcesPerBucket) :
  UTL_PROPERTY_ENUM_PM1D<UTL::VI_GATE_STATE> (propertyId , usageFlags , maxResourcesPerBucket, VI_GATE_OFF_LOZ),
  m_Criteria(false)
{
  AddConstraint(VI_GATE_ON);
  AddConstraint(VI_GATE_OFF_LOZ);
}

// instead of initializing the criteria object in the constructor it will be done in a separate function
// The reason for this is that other serializers depend on HDVI_PR_GATE_STATE, but HDVI_PR_GATE_STATE on the same classes with a serializer
// without this separate function most of the Pr pointers would remain NULL
void HDVI_PR_GATE_STATE::InitSerializerCriteria()
{
	m_Criteria.AddInt		(CRITERIA_ID_SOURCE_TYPE,	UTL_CRITERION_SCALAR, PrSource);
	m_Criteria.AddInt		(CRITERIA_ID_FORCE_TYPE,	UTL_CRITERION_SCALAR, PrForceType);
	m_Criteria.AddInt		(CRITERIA_ID_MEASURE_TYPE,	UTL_CRITERION_SCALAR, PrMeasureType);
	m_Criteria.AddDouble	(CRITERIA_ID_VFORCE_VALUE,	UTL_CRITERION_SCALAR, PrVForce);
	m_Criteria.AddDouble	(CRITERIA_ID_VFORCE_RANGE,	UTL_CRITERION_SCALAR, PrVForceRange);
	m_Criteria.AddDouble	(CRITERIA_ID_ICLAMP_MIN,	UTL_CRITERION_SCALAR, PrIClampMin);
	m_Criteria.AddDouble	(CRITERIA_ID_ICLAMP_MAX,	UTL_CRITERION_SCALAR, PrIClampMax);
	m_Criteria.AddDouble	(CRITERIA_ID_IFORCE_VALUE,	UTL_CRITERION_SCALAR, PrIForce);
	m_Criteria.AddDouble	(CRITERIA_ID_IFORCE_RANGE,	UTL_CRITERION_SCALAR, PrIForceRange);
	m_Criteria.AddDouble	(CRITERIA_ID_VCLAMP_MIN,	UTL_CRITERION_SCALAR, PrVClampMin);
	m_Criteria.AddDouble	(CRITERIA_ID_VCLAMP_MAX,	UTL_CRITERION_SCALAR, PrVClampMax);
	m_Criteria.AddDouble	(CRITERIA_ID_CONFIG_I,		UTL_CRITERION_SCALAR, PrConfigI);
	m_Criteria.AddInt		(CRITERIA_ID_GATE_STATE,	UTL_CRITERION_SCALAR, PrGateState);
	m_Criteria.AddDouble	(CRITERIA_ID_MEASURE_VRANGE,	UTL_CRITERION_SCALAR,	PrMeasureVRange);
	m_Criteria.AddInt(CRITERIA_ID_GATE_STATE_CACHE,	UTL_CRITERION_SCALAR, PrGateState);	
}

void HDVI_PR_GATE_STATE::Write (const utl_IPinML& pins, const VIGateStateM1D& value)
{
#ifdef TIME_DEBUG
	Region_Timer rt ("GATE_STATE::Write", __FILE__, __LINE__, "M1D");
#endif

	csc::SignalID sigrefID_org(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
	
	CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
	if (instrument == NULL) {
	    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setGateState for an undefined instrument type" << std::endl;
	    return;
	}
	utl_IPinMLIter pinItr;
	double settlingTime(0.0);

	UTL_SERIALIZER serializer (pins, m_Criteria, false);
	serializer.SetInt (CRITERIA_ID_GATE_STATE, value);

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
	for(int serializer_mode = 1; serializer_mode <= 2; ++serializer_mode)
	{
		UTL_SERIALIZER_ITER::MODE iter_mode = UTL_SERIALIZER_ITER::PARALLEL_GROUPS;

		if(2 == serializer_mode)
		{
			iter_mode = UTL_SERIALIZER_ITER::SERIAL_GROUP;
		}

		for (iter.Begin(iter_mode, false); !iter.End(); ++iter)
		{
			VI_GATE_STATE nextGateState	= (VI_GATE_STATE)	iter.GetNewIntValue (CRITERIA_ID_GATE_STATE);
			if (nextGateState != VI_GATE_OFF_LOZ) {
		  		// redundancy check
				bool isAnyValueModified = false;
                utl_IPinML ipins(iter.GetIPinML());
				for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); pinItr++)
				{
					int const inst((*pinItr).GetInstance());
					if (isAnyValueModified = !IsRedundant(inst, nextGateState))
						break;
				}
				if (!isAnyValueModified)
					continue; // nothing has changed, nothing to do
			}
			VI_GATE_STATE prevGateState	= (VI_GATE_STATE)	iter.GetOldIntValue (CRITERIA_ID_GATE_STATE_CACHE);
			VI_SOURCE_TYPE source		= (VI_SOURCE_TYPE)	iter.GetOldIntValue (CRITERIA_ID_SOURCE_TYPE);
			VI_FORCE_TYPE forceType		= (VI_FORCE_TYPE)	iter.GetOldIntValue (CRITERIA_ID_FORCE_TYPE);
			VI_MEASURE_TYPE measType	= (VI_MEASURE_TYPE)	iter.GetOldIntValue (CRITERIA_ID_MEASURE_TYPE);
			double	vMeasRange		= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_VRANGE);
			
			csc::SignalID sigrefID 		= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
			
			double configI				= iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
			unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

			double vForce(PrVForce->GetInitValue());
			double vForceRange(PrVForceRange->GetInitValue());
			double iClampMin(PrIClampMin->GetInitValue());
			double iClampMax(PrIClampMax->GetInitValue());
			double vClampMin(PrVClampMin->GetInitValue());
			double vClampMax(PrVClampMax->GetInitValue());
			double iForce(PrIForce->GetInitValue());
			double iForceRange(PrIForceRange->GetInitValue());
			double iMeasRange(PrMeasureIRange->GetInitValue());
			double compLoad(PrCompensationVCLoad->GetInitValue());
			VI_COMPENSATION_TYPE compType(PrCompensationVType->GetInitValue());

			switch (nextGateState) {
			case VI_GATE_ON:
			  if (forceType == VI_FORCE_V) {
				if (source == VI_SOURCE_VIS) {
					vForce 				= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_VALUE);
					vForceRange			= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
					iClampMin			= iter.GetOldDoubleValue(CRITERIA_ID_ICLAMP_MIN);
					iClampMax			= iter.GetOldDoubleValue(CRITERIA_ID_ICLAMP_MAX);
				} else {
					vForce 				= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_VALUE);
					vForceRange			= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
				}
			  } else {
				if (source == VI_SOURCE_VIS) {
					iForce				= iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_VALUE);
					iForceRange			= iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
					vClampMin			= iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MIN);
					vClampMax			= iter.GetOldDoubleValue(CRITERIA_ID_VCLAMP_MAX);
				}
			  }

			  break;
			case VI_GATE_OFF_LOZ:
			  if (source == VI_SOURCE_VIS) {
				  vForce 				= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_VALUE);
				  vForceRange			= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
			  } else { // PAS mode
				  vForce 				= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_VALUE);
				  vForceRange			= iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
			  }
			  break;
			default:
			  break;
			}

			try
			{
				// Program the gate state for HDVI
				setGateState(
					instrument,
					sigrefID,
					source,
					forceType,
					measType,
					vForce,
					iForce,
					iClampMin,
					iClampMax,
					vClampMin,
					vClampMax,
					iForceRange,
					vForceRange,
				 vMeasRange,
					nextGateState,
					gangMultiplier);

				// find out if we need to update the settle time
				bool needSettlingTime(false);
				if( (nextGateState == VI_GATE_ON) &&
					(forceType == VI_FORCE_V) &&
					(prevGateState == VI_GATE_OFF_LOZ) &&
					(vForce != 0.0))
				{
					needSettlingTime = true;
				}

				if( (nextGateState == VI_GATE_OFF_LOZ) &&
					(vForce != 0.0))
				{
					needSettlingTime = true;
				}

				if(UTL_SERIALIZER_ITER::PARALLEL_GROUPS == iter_mode)
				{
                    utl_IPinML ipins(iter.GetIPinML());
					for (utl_IPinMLIter piter(ipins.Begin()); !piter.End(); piter++)
					{
						int inst = (*piter).GetInstance();

						if (needSettlingTime) {
							double iMeasRange				= PrMeasureIRange->GetCache(inst);
							double compLoad					= PrCompensationVCLoad->GetCache(inst);
							VI_COMPENSATION_TYPE compType	= PrCompensationVType->GetCache(inst);

							getFvSettlingTime(
								(nextGateState == VI_GATE_ON ? 0.0 : vForce),
								(nextGateState == VI_GATE_ON ? vForce : 0.0),
								vForceRange,
								iMeasRange,
								compLoad,
								compType,
								settlingTime);
						}
						PrGateState->SetCache(inst, nextGateState);
					}
				}
				else
				{
					int const inst(iter.GetPinSRec().GetInstance());

					if (needSettlingTime) {
						double iMeasRange				= PrMeasureIRange->GetCache(inst);
						double compLoad					= PrCompensationVCLoad->GetCache(inst);
						VI_COMPENSATION_TYPE compType	= PrCompensationVType->GetCache(inst);

						getFvSettlingTime(
							(nextGateState == VI_GATE_ON ? 0.0 : vForce),
							(nextGateState == VI_GATE_ON ? vForce : 0.0),
							vForceRange,
							iMeasRange,
							compLoad,
							compType,
							settlingTime);
					}
					PrGateState->SetCache(inst, nextGateState);
				}
			}
			UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
			  propMgr->GetPropertyName(VI_PR_GATE_STATE), VIGateStateS(nextGateState),
			  "", UTL_VOID)
		}
	}

	if(settlingTime != 0)
	{
		delayMgr->QueueSystemDelay(settlingTime * 1e-6); //us -> s
	}
}

void HDVI_PR_GATE_STATE::setGateState(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_SOURCE_TYPE source,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  double vForce,
  double iForce,
  double iClampMin,
  double iClampMax,
  double vClampMin,
  double vClampMax,
  double iForceRange,
  double vForceRange,
  double vMeasRange,
  VI_GATE_STATE nextGateState,
  unsigned int gangMultiplier)
{
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_GATE_STATE::setGateState() - Begin", instrument, sigrefID, gangMultiplier);
#endif

  if (source == VI_SOURCE_VIS) {
    instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
  } else {
    instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
  }
  switch (nextGateState) {
  case VI_GATE_ON:
    // Need to keep these gate on actions in sync with code in HDVI_PR_CFM::Write()
    if (forceType == VI_FORCE_V) { // force voltage
      if (source == VI_SOURCE_VIS) {
        instrument->setForceMode(sigrefID, getForceMeasMode(VI_FORCE_V, measType));
        instrument->setIClampSrc(sigrefID, iClampMax / gangMultiplier, iClampMax / gangMultiplier);
        double const absClampMin(fabs(iClampMin));
        instrument->setIClampSink(sigrefID, absClampMin / gangMultiplier, absClampMin / gangMultiplier);
      }
      instrument->setVForce(sigrefID, vForceRange, vForce);
    } else { // force current
      if (source == VI_SOURCE_VIS) {
        double const iRange(iForceRange / gangMultiplier);
        instrument->setForceMode(sigrefID, getForceMeasMode(VI_FORCE_I, measType));
        double const vClampMaxRange(fabs(vClampMax));
        double const vClampMinRange(fabs(vClampMin));
        double const vClampRange(vClampMaxRange >= vClampMinRange ? vClampMaxRange : vClampMinRange);
        instrument->setVClampHi(sigrefID, vClampMax, vClampRange); // use auto-range for clamp
        instrument->setVClampLo(sigrefID, vClampMin, vClampRange); // use auto-range for clamp

        instrument->setIForce(sigrefID, iRange, iForce);
        if (measType == VI_MEASURE_V) {
          // restore voltage measure range in case gate-off changed the hw range to a voltage force range
          instrument->setVLimitHi(sigrefID, vMeasRange, vMeasRange);
        } else {
          instrument->setILimitHi(sigrefID, iRange, iRange);
        }
      } else {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Forcing current is not supported in the HDVI PAS mode (HDVI/GATE_STATE)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          UTL_VOID,
          __FILE__,
          __LINE__);
      }
    }

    break;
  case VI_GATE_OFF_LOZ:
    if (source == VI_SOURCE_VIS) {
      // The HDVI service layer will issue an error if the current range is lower than 8mA.
      // Need to set the force range to the actual force range (not current range) before
      // setting the force mode.
      if (forceType == VI_FORCE_I && measType == VI_MEASURE_I)
        instrument->setIForce(sigrefID, iForceRange, 0.0);
      // Since the force/measure cache may not match with hardware, need to set force/measure mode
      instrument->setForceMode(sigrefID, getForceMeasMode(VI_FORCE_V, measType));
      // force 0 V for VIS
      instrument->setVForce(sigrefID, vForceRange, 0.0);
    } else {
      // force 0 V for PAS
      instrument->setVForce(sigrefID, vForceRange, 0.0);
    }
    break;
  default:
    break;
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_GATE_STATE::setGateState() - End", instrument, sigrefID, gangMultiplier);
#endif
}

bool HDVI_PR_SURETEST_SUPPORT::Validate(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value) const
{
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
        break;
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
        break;

        default:
        {
            std::ostringstream s;
            s << "HDVI" << ": Property '" << this->GetName() << "', Task '" << IntS(st.Task) << "' is not supported.";
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, s.str().c_str());
        }
        return false;
    }
    return true;
}

void HDVI_PR_SURETEST_SUPPORT::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
    CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
    const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_TASK_ONLY_STRUCT&) value);
    double settlingTime(0.0);
    switch (st.Task)
    {
        case UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK:
        { 
            const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT &st((const UTL_VI_SURETEST_SUPPORT_VCLAMPS_STRUCT&) value);
            
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                int instance = pinIter->GetInstance();
                if (PrConnectPath->GetCache(instance) == VI_DISCONNECTED)
                {
                    PrSavedConnectPath->SetCache(instance, VI_DISCONNECTED);
                    try {
                        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinIter));
                        
                        instrument->close(sigrefID, CSC::DMD::VIS_SENSE);
                        instrument->open(sigrefID, CSC::DMD::VIS_FORCE_LOOP);
                        // restore voltage measure range in case gate-off changed the hw range to a voltage force range
                        instrument->setVLimitHi(sigrefID, PrMeasureVRange->GetCache(instance), PrMeasureVRange->GetCache(instance));
                        instrument->turnOff(sigrefID);
                    }
                    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID);
                   PrConnectPath->SetCache(instance, VI_TO_DUT);
                   PrHsConnectMode->SetCache(instance, VI_MODE_VM);
                   getConnectSettlingTime(CONNECT_ON, settlingTime);
                }
                else
                    PrSavedConnectPath->SetCache(instance, VI_TO_DUT);
            }
        }
        break;
    
        case UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK:
        {
            for (utl_IPinMLIter pinIter = pins.Begin(); !pinIter.End(); ++pinIter)
            {
                int instance = pinIter->GetInstance();
                if (PrSavedConnectPath->GetCache(instance) == VI_DISCONNECTED)
                {
                    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinIter));
                    try 
                    {
                       instrument->turnOff(sigrefID);  // turn off the force
                       instrument->open(sigrefID, CSC::DMD::VIS_CONNS_ALL); // open both sense and force loop

                       PrConnectPath->SetCache(instance, VI_DISCONNECTED);
                       PrHsConnectMode->SetCache(instance, VI_MODE_LOCAL);
                    }
                   UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID);
                   getConnectSettlingTime(CONNECT_OFF, settlingTime);
                }
            }
        }
        break;
        default: break;    
    }

    if (settlingTime != 0)
        delayMgr->QueueSystemDelay (settlingTime * 1e-6); //us -> s
}

HDVI_PR_CONNECT_SETUP::HDVI_PR_CONNECT_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
  m_Criteria.AddInt (CRITERIA_ID_NEW_CONNECT_PATH, UTL_CRITERION_SCALAR, PrConnectPath);
  m_Criteria.AddInt (CRITERIA_ID_NEW_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
  m_Criteria.AddInt (CRITERIA_ID_PREV_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria.AddDouble (CRITERIA_ID_PREV_FORCEV_VALUE, UTL_CRITERION_SCALAR, PrVForce);
  m_Criteria.AddDouble (CRITERIA_ID_PREV_FORCEI_VALUE, UTL_CRITERION_SCALAR, PrIForce);
  m_Criteria.AddInt (CRITERIA_ID_PREV_GATE_STATE, UTL_CRITERION_SCALAR, PrGateState);
  m_Criteria.AddDouble (CRITERIA_ID_MEASURE_VRANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
}

bool HDVI_PR_CONNECT_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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

void HDVI_PR_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("CONNECT_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setConnect for an undefined instrument type" << std::endl;
      return;
  }
  UTL_VI_CONNECT_STRUCT const &val = static_cast<UTL_VI_CONNECT_STRUCT const &>(value);
  double settlingTime(0.0);

  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK: {
    // no scalar or redundancy check since there are no parameter
    disconnect(pins, instrument, settlingTime);
    break;
  }
  case UTL_VI_CONNECT_TASK: {
    // Create the serializer object by giving it a reference to the criteria
    // and hand it the user M1D values:
    utl_IPinMLIter pinItr;
    UTL_SERIALIZER serializer (pins, m_Criteria, false);
    serializer.SetInt (CRITERIA_ID_NEW_CONNECT_PATH, val.Path);
    serializer.SetInt (CRITERIA_ID_NEW_CONNECT_MODE, val.HSMode);

    //std::cout << "CONNECT_SETUP::Write: serializer" << std::endl;

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    
    for (iter.Begin(); !iter.End(); ++iter)
    {
      // Get values from the serializer iterator. The New values are the input
      // parameters and the Old values are the previous settings from the
      // property cache.
      VI_CONNECT_PATH path      = static_cast<VI_CONNECT_PATH>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_PATH));
      VI_CONNECT_MODE hsMode    = static_cast<VI_CONNECT_MODE>(iter.GetNewIntValue(CRITERIA_ID_NEW_CONNECT_MODE));
      double vForce             = iter.GetOldDoubleValue(CRITERIA_ID_PREV_FORCEV_VALUE);
      double iForce 	   	= iter.GetOldDoubleValue(CRITERIA_ID_PREV_FORCEI_VALUE);
      double vMeasRange 	= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_VRANGE);
      int    gateState       	= iter.GetOldIntValue(CRITERIA_ID_PREV_GATE_STATE);
      VI_FORCE_TYPE forceType	= (VI_FORCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_PREV_FORCE_TYPE);
      csc::SignalID sigrefID 	= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());

      double const force(forceType == VI_FORCE_V ? vForce : iForce);

#ifdef DEVICE_SETUP_DEBUG 
      {
        const utl_IPinML& iPins(iter.GetIPinML());
        std::cout << "CONNECT_SETUP::Write: " << std::endl;
        for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
          const int inst((*pinItr).GetInstance());
          const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
          std::cout << "inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
            << " mode=" << (hsMode == VI_MODE_LOCAL ? "Local" : (hsMode == VI_MODE_REMOTE ? "Remote" : (hsMode == VI_MODE_VM ? "VM" : "Through")))
            << std::endl;
        }
      }
#endif

      if (hsMode == VI_MODE_VM && gateState == VI_GATE_ON && force != 0.0) {
        std::stringstream msg;
        msg << "Connect to a VM mode while gate is on and a force is " << force;
        if (forceType == VI_FORCE_V)
          msg << " V.";
        else
          msg << " A.";
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          msg.str().c_str(),
          *pinItr,
          "Force", addUnitForVIvalue(force, forceType == VI_FORCE_V ? "V" : "A"),
          __FILE__,
          __LINE__);
      }
      try {
        // program the connection on HDVI
            setConnect(instrument, sigrefID, path, hsMode, vMeasRange);

        getConnectSettlingTime(CONNECT_ON, settlingTime);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_CONNECT_PATH), VIConnectPathS(path),
        propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(hsMode))
    }
    break;
  }
  case UTL_VI_CONNECT_DZ_TASK: {
    // No-op: local sense cannot be programmed on HDVI and default is LOCAL
    break;
  }
  default:
    break; // should never reach here thanks to Validate
  }
  // Queue a settling delay:
  if (settlingTime != 0)
    delayMgr->QueueSystemDelay (settlingTime * 1e-6); //us -> s
}//end Write

void HDVI_PR_CONNECT_SETUP::setConnect(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode,
  double vMeasRange)
{
/*
#ifdef HW_DEBUG
  std::string pathStr(path == VI_DISCONNECTED ? "Disconnected" : "Dut");
  std::string hsModeStr(hsMode == VI_MODE_LOCAL ? "Local" : (hsMode == VI_MODE_REMOTE ? "Remote" : "Through"));
  std::cout << "HDVI_PR_CONNECT_SETUP::setConnect(): path = " << pathStr << ", hsMode = " << hsModeStr << std::endl;
#endif
*/

  if (path == VI_DISCONNECTED) {
    // turn off the force
    instrument->turnOff(sigrefID);
    // open both sense and force loop
    instrument->open(sigrefID, CSC::DMD::VIS_CONNS_ALL);
  } else { // path == VI_TO_DUT
    // control the DUT High Sense and DUT Input relays
    if (VI_MODE_LOCAL == hsMode) {
      instrument->close(sigrefID, CSC::DMD::VIS_CONNS_ALL);
    } else if (VI_MODE_REMOTE == hsMode) {
      instrument->close(sigrefID, CSC::DMD::VIS_SENSE);
      instrument->open(sigrefID, CSC::DMD::VIS_FORCE_LOOP);
    } else if (VI_MODE_VM == hsMode) {
      instrument->close(sigrefID, CSC::DMD::VIS_SENSE);
      instrument->open(sigrefID, CSC::DMD::VIS_FORCE_LOOP);
      // restore voltage measure range in case gate-off changed the hw range to a voltage force range
      instrument->setVLimitHi(sigrefID, vMeasRange, vMeasRange);
    } else if (VI_MODE_THROUGH == hsMode) {
      instrument->open(sigrefID, CSC::DMD::VIS_SENSE);
      instrument->close(sigrefID, CSC::DMD::VIS_FORCE_LOOP);
    }
    bool busyStatus(false);
    instrument->isBusy(sigrefID, busyStatus);
    MicroSecDelay::wait(125);

    // control on/off (or output FET switch)
    if (hsMode == VI_MODE_VM)
      instrument->turnOff(sigrefID);
    else
      instrument->turnOn(sigrefID);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CONNECT, "HDVI_PR_CONNECT_SETUP::setConnect():", instrument,sigrefID);
#endif
}

void HDVI_PR_CONNECT_SETUP::disconnect(const utl_IPinML& pins, CSCInstrumentType *instrument, double& settlingTime)
{
    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
    try {
        // turn off the force
        instrument->turnOff(sigrefID);
        // open both sense and force loop
        instrument->open(sigrefID, CSC::DMD::VIS_CONNS_ALL);

#ifdef HW_DEBUG
        readHwStatus(DBG_CONNECT, "HDVI_PR_CONNECT_SETUP::disconnect(): ", instrument, sigrefID);
#endif

        // Need to update the cache AFTER a successful write to the hw
        for ( utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
            int inst = (*pinItr).GetInstance();
            PrConnectPath->SetCache(inst, VI_DISCONNECTED);
            PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
        }
        getConnectSettlingTime(CONNECT_OFF, settlingTime);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
}

// class HDVI_PR_CONNECT_SETUP_DIAG

HDVI_PR_CONNECT_SETUP_DIAG::HDVI_PR_CONNECT_SETUP_DIAG(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  HDVI_PR_CONNECT_SETUP(propertyId, usageFlags)
{
}

void HDVI_PR_CONNECT_SETUP_DIAG::setConnect(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode,
  double vMeasRange)
{
  if (path == VI_DISCONNECTED) {
    // turn off the force
    instrument->turnOff(sigrefID);
    // open both sense and force loop
    instrument->open(sigrefID, CSC::DMD::VIS_CONNS_ALL);
    // disconnect DUT-GND for DIAG API in addition to the customer API.
    CSCInstrumentManager::getIMInstance()->connectDutGnd(sigrefID, false);
  } else { // path == VI_TO_DUT
    // control the DUT High Sense and DUT Input relays
    if (VI_MODE_LOCAL == hsMode) {
      instrument->close(sigrefID, CSC::DMD::VIS_CONNS_ALL);
      // connect DUT-GND for DIAG API in addition to the customer API.
      CSCInstrumentManager::getIMInstance()->connectDutGnd(sigrefID, true);
    } else if (VI_MODE_REMOTE == hsMode) {
      instrument->close(sigrefID, CSC::DMD::VIS_SENSE);
      instrument->open(sigrefID, CSC::DMD::VIS_FORCE_LOOP);
    } else if (VI_MODE_VM == hsMode) {
      instrument->close(sigrefID, CSC::DMD::VIS_SENSE);
      instrument->open(sigrefID, CSC::DMD::VIS_FORCE_LOOP);
      // restore voltage measure range in case gate-off changed the hw range to a voltage force range
      instrument->setVLimitHi(sigrefID, vMeasRange, vMeasRange);
    } else if (VI_MODE_THROUGH == hsMode) {
      instrument->open(sigrefID, CSC::DMD::VIS_SENSE);
      instrument->close(sigrefID, CSC::DMD::VIS_FORCE_LOOP);
    }
    bool busyStatus(false);
    instrument->isBusy(sigrefID, busyStatus);
    MicroSecDelay::wait(125);

    // control on/off (or output FET switch)
    if (hsMode == VI_MODE_VM)
      instrument->turnOff(sigrefID);
    else
      instrument->turnOn(sigrefID);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_CONNECT, "HDVI_PR_CONNECT_SETUP_DIAG::setConnect():", instrument,sigrefID);
#endif
}

void HDVI_PR_CONNECT_SETUP_DIAG::disconnect(const utl_IPinML& pins, CSCInstrumentType *instrument, double& settlingTime)
{
    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
    try {
        // turn off the force
        instrument->turnOff(sigrefID);
        // open both sense and force loop
        instrument->open(sigrefID, CSC::DMD::VIS_CONNS_ALL);
        // disconnect DUT-GND for DIAG API in addition to the customer API.
        CSCInstrumentManager::getIMInstance()->connectDutGnd(sigrefID, false);

#ifdef HW_DEBUG
        readHwStatus(DBG_CONNECT, "HDVI_PR_CONNECT_SETUP_DIAG::disconnect(): ", instrument, sigrefID);
#endif

        // Need to update the cache AFTER a successful write to the hw
        for ( utl_IPinMLIter pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
            int inst = (*pinItr).GetInstance();
            PrConnectPath->SetCache(inst, VI_DISCONNECTED);
            PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
        }
        getConnectSettlingTime(CONNECT_OFF, settlingTime);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)
}

bool HDVI_PR_MEASURE_TRIGGER_SYNCREF::Validate(const utl_IPinML& pins, const StringM1D& syncRef) const
{
    // there's no need to validate because this propery only implements get
  return true;
}

bool HDVI_PR_MEASURE_TRIGGER_SYNCREF_LINE::Validate(const utl_IPinML& pins, const IntM1D& syncRefLines) const
{
  //utl_IPinMLIter pinItr;
  //utl_IRIntM1DIter syncRefLineItr(syncRefLines, pinItr);

  //for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
  //  int const syncRefLine(*syncRefLineItr);
  //}
  return true;
}

bool HDVI_PR_SOURCE_TRIGGER_SYNCREF::Validate(const utl_IPinML& pins, const StringM1D& syncRef) const
{
  // this gets validated by the user level API function
  return true;
}

bool HDVI_PR_SOURCE_TRIGGER_SYNCREF_LINE::Validate(const utl_IPinML& pins, const IntM1D& syncRefLines) const
{
  //utl_IPinMLIter pinItr;
  //utl_IRIntM1DIter syncRefLineItr(syncRefLines, pinItr);

  //for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
  //  int const syncRefLine(*syncRefLineItr);
  //}
  return true;
}

bool HDVI_PR_TRIGGER_CONNECT::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
  const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value
  const StringM syncRefM(st.SyncRef);
  const StringM1D syncRefM1D(pins.GetNumPins(), syncRefM); // only scalar value
  switch (st.Task) {
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
      UTL_ReportError(
        UTL_ERR_INVALID_PARAMETER,
        "Unsupported Trigger Type (HDVI/TRIGGER_CONNECT)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VITriggerTypeS(type),
        __FILE__,
        __LINE__);
      return false;
    }
    if (type == VI_TRIGGER_START) {
      if (!propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_START, pins, syncRefM1D) ||
          !propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, pins, st.SyncRefLine))
        return false;
    } else {
      if (!propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP, pins, syncRefM1D) ||
          !propMgr->ValidateProperty(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP, pins, st.SyncRefLine))
        return false;
    }
    break;
  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
    if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
      UTL_ReportError(
        UTL_ERR_INVALID_PARAMETER,
        "Unsupported Trigger Type (HDVI/TRIGGER_CONNECT)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VITriggerTypeS(type),
        __FILE__,
        __LINE__);
      return false;
    }
    break;
  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
    if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
      UTL_ReportError(
        UTL_ERR_INVALID_PARAMETER,
        "Unsupported Trigger Type (HDVI/TRIGGER_CONNECT)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VITriggerTypeS(type),
        __FILE__,
        __LINE__);
      return false;
    }
    if (type == VI_TRIGGER_START) {
      if (!propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_START, pins, syncRefM1D) ||
          !propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_START, pins, st.SyncRefLine))
        return false;
    } else {
      if (!propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_STEP, pins, syncRefM1D) ||
          !propMgr->ValidateProperty(VI_PR_SOURCE_TRIGGER_SYNCREF_LINE_STEP, pins, st.SyncRefLine))
        return false;
    }
    break;
  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
    if (type != VI_TRIGGER_START && type != VI_TRIGGER_STEP) {
      UTL_ReportError(
        UTL_ERR_INVALID_PARAMETER,
        "Unsupported Trigger Type (HDVI/TRIGGER_CONNECT)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VITriggerTypeS(type),
        __FILE__,
        __LINE__);
      return false;
    }
    break;
  default:
    return false;
  }
  return true;
}

void HDVI_PR_TRIGGER_CONNECT::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("TRIGGER_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  const UTL_VI_TRIGGER_CONNECT_STRUCT& st = (const UTL_VI_TRIGGER_CONNECT_STRUCT&)value;
  const VI_TRIGGER_TYPE type((VI_TRIGGER_TYPE) st.Type); // only scalar value from the structure
  const StringS& syncRef(st.SyncRef); // only scalar value from the structure
  utl_IPinMLIter pinItr;
  utl_IRIntM1DIter syncRefLineItr(st.SyncRefLine, pinItr);

  switch (st.Task) {
  case UTL_VI_MEASURE_TRIGGER_CONNECT_TASK:
    if (type == VI_TRIGGER_START) {
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          int const syncRefLine(*syncRefLineItr);
          if (!PrMeasureTrigStatusStart->IsRedundant(inst, CONNECT_ON) ||
              !PrMeasureTrigStatusStep->IsRedundant(inst, CONNECT_OFF) ||
              !PrMeasureTrigSyncRefStart->IsRedundant(inst, syncRef)   ||
              !PrMeasureTrigSyncRefStep->IsRedundant(inst, emptyStr))
          {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              if (instrument != NULL)
                  instrument->connectSyncEvent(sigrefID,
                dmdSite,
                CSC::DMD::EVTTYPE_HDVI_VIS_ADC_TRIG,
                syncRefLine);

              // update the cache
              PrMeasureTrigStatusStart->SetCache(inst, CONNECT_ON);
              PrMeasureTrigStatusStep->SetCache(inst, CONNECT_OFF);
              PrMeasureTrigSyncRefStart->SetCache(inst, syncRef);
              PrMeasureTrigSyncRefStep->SetCache(inst, emptyStr);
              PrMeasureTrigSyncRefLineStart->SetCache(inst, syncRefLine);
              PrMeasureTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type),
              "", UTL_VOID)
          }
        }
      }
    } else { // type == VI_TRIGGER_STEP
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          int const syncRefLine(*syncRefLineItr);
          if (!PrMeasureTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
              !PrMeasureTrigStatusStep->IsRedundant(inst, CONNECT_ON)   ||
              !PrMeasureTrigSyncRefStart->IsRedundant(inst, emptyStr)   ||
              !PrMeasureTrigSyncRefStep->IsRedundant(inst, syncRef))
          {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
                if (instrument != NULL)
                    instrument->connectSyncEvent(sigrefID,
                dmdSite,
                CSC::DMD::EVTTYPE_HDVI_VIS_ADC_TRIG,
                syncRefLine);

              // update the cache
              PrMeasureTrigStatusStart->SetCache(inst, CONNECT_OFF);
              PrMeasureTrigStatusStep->SetCache(inst, CONNECT_ON);
              PrMeasureTrigSyncRefStart->SetCache(inst, emptyStr);
              PrMeasureTrigSyncRefStep->SetCache(inst, syncRef);
              PrMeasureTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
              PrMeasureTrigSyncRefLineStep->SetCache(inst, syncRefLine);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type),
              "", UTL_VOID)
          }
        }
      }
    }
    break;
  case UTL_VI_MEASURE_TRIGGER_DISCONNECT_TASK:
    if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP) {
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          if (!PrMeasureTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
              !PrMeasureTrigStatusStep->IsRedundant(inst, CONNECT_OFF)  ||
              !PrMeasureTrigSyncRefStart->IsRedundant(inst, emptyStr)   ||
              !PrMeasureTrigSyncRefStep->IsRedundant(inst, emptyStr))
          {
            int const syncRefLine(type == VI_TRIGGER_START ?
              PrMeasureTrigSyncRefLineStart->GetCache(inst) :
              PrMeasureTrigSyncRefLineStep->GetCache(inst));
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              if (syncRefLine != INVALID_SYNCREF_LINE) {
                  if (instrument != NULL)
                      instrument->disconnectSyncEvent(sigrefID,
                  dmdSite,
                  CSC::DMD::EVTTYPE_HDVI_VIS_ADC_TRIG,
                  syncRefLine);
                //unsigned int const slot((*pinItr).GetBoardSlot());
                //unsigned int const module((*pinItr).GetModule());
                //instrument->clearRoutes(module, slot);
              }
              // update the cache
              PrMeasureTrigStatusStart->SetCache(inst, CONNECT_OFF);
              PrMeasureTrigStatusStep->SetCache(inst, CONNECT_OFF);
              PrMeasureTrigSyncRefStart->SetCache(inst, emptyStr);
              PrMeasureTrigSyncRefStep->SetCache(inst, emptyStr);
              PrMeasureTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
              PrMeasureTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
               propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type),
              "", UTL_VOID)
          }
        }
      }
    }
    break;
  case UTL_VI_SOURCE_TRIGGER_CONNECT_TASK:
    if (type == VI_TRIGGER_START) {
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          int const syncRefLine(*syncRefLineItr);
          if (!PrSourceTrigStatusStart->IsRedundant(inst, CONNECT_ON) ||
              !PrSourceTrigStatusStep->IsRedundant(inst, CONNECT_OFF)  ||
              !PrSourceTrigSyncRefStart->IsRedundant(inst, syncRef) ||
              !PrSourceTrigSyncRefStep->IsRedundant(inst, emptyStr))
          {
            VI_SOURCE_TYPE const source(PrSource->GetCache(inst));
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
                if (instrument != NULL)
                    instrument->connectSyncEvent(sigrefID,
                dmdSite,
                source == VI_SOURCE_VIS ?
                  CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_INC :
                  CSC::DMD::EVTTYPE_HDVI_PAS_TRIG,
                syncRefLine);

              // update the cache
              PrSourceTrigStatusStart->SetCache(inst, CONNECT_ON);
              PrSourceTrigStatusStep->SetCache(inst, CONNECT_OFF);
              PrSourceTrigSyncRefStart->SetCache(inst, syncRef);
              PrSourceTrigSyncRefStep->SetCache(inst, emptyStr);
              PrSourceTrigSyncRefLineStart->SetCache(inst, syncRefLine);
              PrSourceTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type),
              "", UTL_VOID)
          }
        }
      }
    } else { // type == VI_TRIGGER_STEP
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          int const syncRefLine(*syncRefLineItr);
          if (!PrSourceTrigStatusStep->IsRedundant(inst, CONNECT_ON)   ||
              !PrSourceTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
              !PrSourceTrigSyncRefStart->IsRedundant(inst, emptyStr)   ||
              !PrSourceTrigSyncRefStep->IsRedundant(inst, syncRef))
          {
            VI_SOURCE_TYPE const source(PrSource->GetCache(inst));
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              if (instrument != NULL)
                  instrument->connectSyncEvent(sigrefID,
                dmdSite,
                source == VI_SOURCE_VIS ?
                  CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_INC :
                  CSC::DMD::EVTTYPE_HDVI_PAS_TRIG,
                syncRefLine);

              // update the cache
              PrSourceTrigStatusStart->SetCache(inst, CONNECT_OFF);
              PrSourceTrigStatusStep->SetCache(inst, CONNECT_ON);
              PrSourceTrigSyncRefStart->SetCache(inst, emptyStr);
              PrSourceTrigSyncRefStep->SetCache(inst, syncRef);
              PrSourceTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
              PrSourceTrigSyncRefLineStep->SetCache(inst, syncRefLine);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type),
              "", UTL_VOID)
          }
        }
      }
    }
    break;
  case UTL_VI_SOURCE_TRIGGER_DISCONNECT_TASK:
    if (type == VI_TRIGGER_START || type == VI_TRIGGER_STEP) {
      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        int const dmdSite = UTL_DMDSites::getDMDSite(site);
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          if (!PrSourceTrigStatusStart->IsRedundant(inst, CONNECT_OFF) ||
              !PrSourceTrigStatusStep->IsRedundant(inst, CONNECT_OFF)  ||
              !PrSourceTrigSyncRefStart->IsRedundant(inst, emptyStr)   ||
              !PrSourceTrigSyncRefStep->IsRedundant(inst, emptyStr))
          {
            VI_SOURCE_TYPE const source(PrSource->GetCache(inst));
            int const syncRefLine(type == VI_TRIGGER_START ?
              PrSourceTrigSyncRefLineStart->GetCache(inst) :
              PrSourceTrigSyncRefLineStep->GetCache(inst));
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              if (syncRefLine != INVALID_SYNCREF_LINE) {
                if (instrument != NULL)
                    instrument->disconnectSyncEvent(sigrefID,
                  dmdSite,
                  source == VI_SOURCE_VIS ?
                    CSC::DMD::EVTTYPE_HDVI_VIS_STEP_TRIG_INC :
                    CSC::DMD::EVTTYPE_HDVI_PAS_TRIG,
                  syncRefLine);
              }
              // update the cache
              PrSourceTrigStatusStart->SetCache(inst, CONNECT_OFF);
              PrSourceTrigStatusStep->SetCache(inst, CONNECT_OFF);
              PrSourceTrigSyncRefStart->SetCache(inst, emptyStr);
              PrSourceTrigSyncRefStep->SetCache(inst, emptyStr);
              PrSourceTrigSyncRefLineStart->SetCache(inst, INVALID_SYNCREF_LINE);
              PrSourceTrigSyncRefLineStep->SetCache(inst, INVALID_SYNCREF_LINE);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_TRIGGER_CONNECT), VITriggerTypeS(type),
              "", UTL_VOID)
          }
        }
      }
    }
    break;
  default: // this should not happen
    break;
  }
}

///////////////////////////////////////////////////////////////////////////////
// Analog/Cal BUS Connection Query and Setup
//
void HDVI_PR_ABUS_CONNECT_QUERY::Read (const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
	utl_IPinMLIter piter;
	UTL_ABUS_CONNECT_QUERY_STRUCT& query = (UTL_ABUS_CONNECT_QUERY_STRUCT&)value;
	CSCInstrumentType *instrument = VI_HDVI_DRIVER::GetInstrumentPtr();
	if (!instrument)
	{
		std::cout << __FILE__ << ": " << __LINE__ << ": " <<"Error null CSCInstrumentType " << std::endl; //throw error
		return;
	}

	// Validate the path. We will do the validation here since this is a
	// Read property and the Validate method is not called.
	if (query.Path != SYS_PATH_INSTRUMENT)
	{
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid connect path specified",
				UTL_VOID, NO_SITES,
				"Path", query.Path, __FILE__, __LINE__);
		return;
	}

	// The instrument supports only CALBUS connections
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int  pin_index = (*piter).GetPinIndex();
		SITE site      = (*piter).GetSite();

		switch (query.Mode)
		{
		case SYS_VI_MODE_LOCAL:
			query.ConnectionNum[site][pin_index] = 2;
			query.ConnectionPoints[site][pin_index][0] = UTL_CALBUS_HF | UTL_CALBUS_LF;
			query.ConnectionID[site][pin_index][0] 	   = HDVI_ABUS_CONNECTION_CALBUS_LOCAL_HFLF;
			query.ConnectionPoints[site][pin_index][1] = UTL_CALBUS_HF;
			query.ConnectionID[site][pin_index][1] 	   = HDVI_ABUS_CONNECTION_CALBUS_LOCAL_HF;
			break;

		default:
			UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
					"Invalid connect mode specified",
					UTL_VOID, NO_SITES,
					"Mode", query.Mode, __FILE__, __LINE__);
		}
	}
}

////////////////////////////////////////////////////////////////////////////////
//  ABUS_CONNECT_SETUP

void HDVI_PR_ABUS_CONNECT_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
	UTL_ABUS_CONNECT_SETUP_STRUCT& setup = (UTL_ABUS_CONNECT_SETUP_STRUCT&)value;
	CSCInstrumentType *instrument = VI_HDVI_DRIVER::GetInstrumentPtr();
	CSCHDVIType *instr = (CSCHDVIType *)instrument;
	if (!instrument)
	{
		std::cout << __FILE__ << ": " << __LINE__ << ": " <<"Error null CSCInstrumentType " << std::endl; //throw error
		return;
	}

	switch (setup.Task)
	{
	case UTL_ABUS_CONNECT_TASK:
	{
		utl_IPinMLIter piter;
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
			int instance = (*piter).GetInstance();
			unsigned int slot = (*piter).GetBoardSlot();

			instr->connectCal(sigrefID, (CSCHDVI::calRelayOptions)(CALRELAY_FORCE | CALRELAY_GUARD)); // | CALRELAY_SENSE));
			instr->connectCalLoad(sigrefID, (CSCHDVI::calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));  // connect when only voltage is checked.
			instrument->writeReg(slot, REGDEF::CSCHDVI_VIS_ForceSence, 0xC003); // con EF_FB and set dgs.
			instrument->writeReg(slot, REGDEF::CSCHDVI_VIS_MonitorFeedback, 0x380); // set monitor feedback to ext sense.
			instrument->turnOn(sigrefID);

			PrConnectStateABUS ->SetCache(instance, CONNECT_ON);
			PrConnectPath->SetCache (instance, VI_TO_ABUS);
//			delayMgr->QueueSystemDelay(10.0e-3); // ??
		}
		break;
	}
	case UTL_ABUS_DISCONNECT_TASK:
	{
		utl_IPinMLIter piter;
		for (piter = pins.Begin(); !piter.End(); piter++)
		{
			csc::SignalID sigrefID(UTL_DMDGetSignalID(*piter));
			int instance = (*piter).GetInstance();
			unsigned int slot = (*piter).GetBoardSlot();

			instrument->turnOff(sigrefID); // turn off the force; i.e. gate off
			instrument->writeReg(slot, REGDEF::CSCHDVI_VIS_ForceSence, 0x8002); // disconnect EF_FB and dgs.
			instrument->writeReg(slot, REGDEF::CSCHDVI_VIS_MonitorFeedback, 0x200);// reset monitor feedback to ext sense.
			instr->disconnectCal(sigrefID, CALRELAY_ALL);
			instr->disconnectCalLoad(sigrefID,(CSCHDVI::calLoadOptions)(CALLOAD_VIHiS|CALLOAD_VIHiF));  // connect when only voltage is checked.

			PrConnectStateABUS ->SetCache(instance, CONNECT_OFF);
			PrConnectPath->SetCache (instance, VI_DISCONNECTED);
//			delayMgr->QueueSystemDelay(5.0e-3); // ??
		}
		break;
	}
	default:
		UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
				"Unsupported ABUS connect task",
				NO_SITES, UTL_VOID, __FILE__, __LINE__);
	}
}

/*******************************************************
*****            Clamp/Force Section                ****
*******************************************************/

void HDVI_PR_ICLAMP_MIN::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(PrConfigI->GetCache((*pinItr).GetInstance()) / MAX_CURRENT)));
    *minItr = MIN_ICLAMP * gangMultiplier;
    *maxItr = DEFAULT_CURRENT;
  }
}

void HDVI_PR_ICLAMP_MAX::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(PrConfigI->GetCache((*pinItr).GetInstance()) / MAX_CURRENT)));
    *minItr = DEFAULT_CURRENT;
    *maxItr = MAX_ICLAMP * gangMultiplier;
  }
}

/////////////////////////////////////////
// class HDVI_PR_VFORCE
/////////////////////////////////////////

void HDVI_PR_VFORCE::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  double visMin, visMax;
  PrVForceVis->GetConstraints(visMin, visMax);
  double pasMin, pasMax;
  PrVForcePas->GetConstraints(pasMin, pasMax);

  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
    if (PrSource->GetCache((*pinItr).GetInstance()) == VI_SOURCE_VIS)
    {
      *minItr = visMin;
      *maxItr = visMax;
    }
    else
    {
      *minItr = pasMin;
      *maxItr = pasMax;
    }
}

/////////////////////////////////////////
// class HDVI_PR_VFORCE_RANGE
/////////////////////////////////////////

void HDVI_PR_VFORCE_RANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  double visMin, visMax;
  PrVForceRangeVis->GetConstraints(visMin, visMax);
  double pasMin, pasMax;
  PrVForceRangePas->GetConstraints(pasMin, pasMax);

  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++)
    if (PrSource->GetCache((*pinItr).GetInstance()) == VI_SOURCE_VIS)
    {
      *minItr = visMin;
      *maxItr = visMax;
    }
    else
    {
      *minItr = pasMin;
      *maxItr = pasMax;
    }
}

/////////////////////////////////////////
// class HDVI_PR_IFORCE
/////////////////////////////////////////

void HDVI_PR_IFORCE::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    *maxItr = PrConfigI->GetCache((*pinItr).GetInstance());
    *minItr = -(*maxItr);
  }
}

/////////////////////////////////////////
// class HDVI_PR_IFORCE_RANGE
/////////////////////////////////////////

void HDVI_PR_IFORCE_RANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    *maxItr = PrConfigI->GetCache((*pinItr).GetInstance());
    *minItr = -(*maxItr);
  }
}

/////////////////////////////////////////
// class HDVI_PR_FORCEV_SETUP
/////////////////////////////////////////

// constructor, setup the criteria for pin serialisation
HDVI_PR_FORCEV_SETUP::HDVI_PR_FORCEV_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
	// criteria for forceV with Range
	m_Criteria.AddInt (CRITERIA_ID_SOURCE_TYPE, UTL_CRITERION_SCALAR, PrSource);
	m_Criteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_CONSTANT,  PrForceType, VI_FORCE_V);
	m_Criteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR, PrMeasureType);
	m_Criteria.AddDouble (CRITERIA_ID_FORCE_VALUE, UTL_CRITERION_SCALAR, PrVForce);
	m_Criteria.AddDouble (CRITERIA_ID_FORCE_RANGE, UTL_CRITERION_SCALAR, PrVForceRange);
	m_Criteria.AddDouble (CRITERIA_ID_CLAMP_MIN, UTL_CRITERION_SCALAR, PrIClampMin);
	m_Criteria.AddDouble (CRITERIA_ID_CLAMP_MAX, UTL_CRITERION_SCALAR, PrIClampMax);
	m_Criteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
	m_Criteria.AddInt (CRITERIA_ID_GATE_STATE, UTL_CRITERION_SCALAR, PrGateState);
	m_Criteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
}

// Validation against pins. The structure-based properties
// need to have this, because the system does not know to which
// properties the structure members correspond.
bool HDVI_PR_FORCEV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_FORCEV_SETUP_STRUCT& st = (const UTL_VI_FORCEV_SETUP_STRUCT&) value;

  // Call the validate methods of the atomic properties.
  // Note that this should be done through the Property Manager so that it
  // can save the values into the property cache in the  event of data entry
  // when the Write method will not be called.
  switch (st.Task)
  {
  case UTL_VI_FORCEV_TASK:
    //if (!PrVForce->Validate(pins, st.Vforce))
    //  return false;
    if (!validateVForce(pins, st))
      return false;
    break;
  case UTL_VI_FORCEV_WITH_RANGE_TASK: {
    bool isPass(PrVForce->Validate(pins, st.Vforce)); // use VIS since it has wider voltage range
    isPass &= PrVForceRange->Validate(pins, st.Vrange);
    if (!isPass)
      return false;
    if (!validateVForceVRange(pins, st))
      return false;
    break;
  }
  case UTL_VI_FORCEV_WITH_CLAMPS_TASK: {
    bool isPass(PrIClampMin->Validate(pins, st.Iclampmin));
    isPass &= PrIClampMax->Validate(pins, st.Iclampmax);
    if (!isPass)
      return false;
    // set clamps uses forceV setup so this needs to be done
    // inside the switch since set clamps doesn't have a range or voltage
    if (!validateVForceVRangeIClamps(pins, st))
      return false;
    break;
  }
  case UTL_VI_SET_ICLAMPS_TASK: {
    bool isPass(PrIClampMin->Validate(pins, st.Iclampmin));
    isPass &= PrIClampMax->Validate(pins, st.Iclampmax);
    if (!isPass)
      return false;
    // Let's say we have interdependent clamps. Don't bother to do the single-valued
    // approach since the HW type validation is not mission-critical.
    if (!validateIClamps(pins, st))
      return false;
    break;
  }
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HDVI/FORCEV_SETUP)",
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
void HDVI_PR_FORCEV_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("FORCEV_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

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
    delayMgr->QueueSystemDelay (settlingTime * 1e-6); //us -> s
}//Write

bool HDVI_PR_FORCEV_SETUP::validatePTConstraints(int propId, FloatM1D const &value) const
{
  // Check the user value against the pin type constraints (if any were defined for this property)
  PINTYPE_CONSTRAINT_TYPE const &cs_type(propMgr->GetPropertyConstraintType(propId));
  if (cs_type < 0)
    return true;

  static FloatM cs_min, cs_max;  
  if (propMgr->GetCurrentPins()->GetConstraints(cs_type, cs_min, cs_max)) {
    if (value.AnyLess(cs_min) || value.AnyGreater(cs_max)) {
      cs_min.SetUnitsIfUndefined("V");
      cs_max.SetUnitsIfUndefined("V");
      FloatM1D valueM1D(value);
      valueM1D.SetUnitsIfUndefined("V");
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "Force value is out of pin type constraints range (HDVI)",
        *propMgr->GetCurrentPins(),
       	NO_SITES,
        "Value", valueM1D,
        "Min Value", cs_min,
        "Max Value", cs_max,
        __FILE__, __LINE__);
      return false;
    }
  }
  return true;
}

bool HDVI_PR_FORCEV_SETUP::validateVForce(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter vForceItr(st.Vforce, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) PrSource->GetCache(inst));
      double const vForce(*vForceItr);
    if (source == VI_SOURCE_VIS) {
      if (vForce < MIN_VOLTAGE || vForce > MAX_VOLTAGE) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage force value is out of VIS range (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Force voltage", addUnitForVIvalue(vForce, "V"),
          "Min voltage", addUnitForVIvalue(MIN_VOLTAGE, "V"),
          "Max voltage", addUnitForVIvalue(MAX_VOLTAGE, "V"),
          __FILE__,
          __LINE__);
        return false;
      }
    } else {
      if (vForce < MIN_VOLTAGE_PAS || vForce > MAX_VOLTAGE_PAS) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage force value is out of PAS range (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Force voltage", addUnitForVIvalue(vForce, "V"),
          "Min voltage", addUnitForVIvalue(MIN_VOLTAGE_PAS, "V"),
          "Max voltage", addUnitForVIvalue(MAX_VOLTAGE_PAS, "V"),
          __FILE__,
          __LINE__);
        return false;
      }
    }
  }

#ifdef DO_PT_CONSTRAINT_CHECKING
//  if ( !LtxSoftwareUnitTest ) {
    if (!validatePTConstraints(VI_PR_VFORCE, st.Vforce)) {  // validate against PINTYPE_VOLTAGE
      return false;
    }
//  }
#endif
  return true;
}

bool HDVI_PR_FORCEV_SETUP::validateVForceVRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter vForceItr(st.Vforce, pinItr);
  utl_IRFloatM1DIter vRangeItr(st.Vrange, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) PrSource->GetCache(inst));
    double const vForce(*vForceItr);
    double vRange(*vRangeItr);
    if (source == VI_SOURCE_VIS) {
      if (vForce < MIN_VOLTAGE || vForce > MAX_VOLTAGE) {
        //should never reach here, thanks to PrVForceVis/PrVForceVis validate
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage force value is out of VIS range (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Force voltage", addUnitForVIvalue(vForce, "V"),
          "Min voltage", addUnitForVIvalue(MIN_VOLTAGE, "V"),
          "Max voltage", addUnitForVIvalue(MAX_VOLTAGE, "V"),
          __FILE__,
          __LINE__);
        return false;
      }
      if (vRange < MIN_VRANGE || vRange > MAX_VRANGE) {
        //should never reach here, thanks to PrVForceVis/PrVForceVis validate
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage range is invalid (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Voltage range", addUnitForVIvalue(vRange, "V"),
          "Min voltage range", addUnitForVIvalue(MIN_VRANGE, "V"),
          "Max voltage range", addUnitForVIvalue(MAX_VRANGE, "V"),
          __FILE__,
          __LINE__);
        return false;
      }
    } else {
      if (vForce < MIN_VOLTAGE_PAS || vForce > MAX_VOLTAGE_PAS) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage force value is out of range (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Force voltage", addUnitForVIvalue(vForce, "V"),
          "Min voltage", addUnitForVIvalue(MIN_VOLTAGE_PAS, "V"),
          "Max voltage", addUnitForVIvalue(MAX_VOLTAGE_PAS, "V"),
          __FILE__,
          __LINE__);
        return false;
      }
      if (vRange < MIN_VRANGE_PAS || vRange > MAX_VRANGE_PAS) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage range is invalid (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Voltage range", addUnitForVIvalue(vRange, "V"),
          "Min voltage range", addUnitForVIvalue(MIN_VRANGE_PAS, "V"),
          "Max voltage range", addUnitForVIvalue(MAX_VRANGE_PAS, "V"),
          __FILE__,
          __LINE__);
        return false;
      }
    }
    double actualRange(vRange);
    if (!promoteForceRange(VI_FORCE_V, source, vRange, actualRange, 1))
      return false;
    if (fabs(vForce) > actualRange) { // range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force voltage value out of range",
                      *pinItr, // pin/site info
                      propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVIvalue(vForce, "V"),
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVIvalue(*vRangeItr, "V"),
                      "Min constraint", addUnitForVIvalue(-actualRange, "V"),
                      "Max constraint", addUnitForVIvalue(actualRange, "V"),
                      __FILE__, __LINE__);
      return false;
    }
    // validate force against user constrained range
    vRange = fabs(vRange);
    if (fabs(vForce) - vRange > getForceVLsb(source, actualRange)) { // the range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                      *pinItr, // pin/site info
                      propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVIvalue(vForce, "V"),
                      propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVIvalue(*vRangeItr, "V"),
                      "Min constraint", addUnitForVIvalue(-vRange, "V"),
                      "Max constraint", addUnitForVIvalue(vRange, "V"),
                      __FILE__, __LINE__);
      return false;
    }
  }

#ifdef DO_PT_CONSTRAINT_CHECKING
//  if ( !LtxSoftwareUnitTest ) {
    if (!validatePTConstraints(VI_PR_VFORCE, st.Vforce)) {  // validate against PINTYPE_VOLTAGE
      return false;
    }
//  }
#endif
  return true;
}

bool HDVI_PR_FORCEV_SETUP::validateVForceVRangeIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter vForceItr(st.Vforce, pinItr);
  utl_IRFloatM1DIter vRangeItr(st.Vrange, pinItr);
  utl_IRFloatM1DIter maxIClampItr(st.Iclampmax, pinItr);
  utl_IRFloatM1DIter minIClampItr(st.Iclampmin, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) PrSource->GetCache(inst));
    if ( !validateVForceVRangeIClamps(pinItr, source, *vForceItr, *vRangeItr, *maxIClampItr, *minIClampItr) )
      return false;
  }
  return true;
}

bool HDVI_PR_FORCEV_SETUP::validateVForceVRangeIClamps(const utl_IPinMLIter& pinItr, VI_SOURCE_TYPE source,
		double vForce, double vRange, double maxIClamp, double minIClamp) const
{
    bool isPass(true);

    if (source == VI_SOURCE_VIS) {
      if (vForce < MIN_VOLTAGE || vForce > MAX_VOLTAGE) {
        isPass = false;
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage force value is out of VIS range (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Force voltage", addUnitForVIvalue(vForce, "V"),
          "Min voltage", addUnitForVIvalue(MIN_VOLTAGE, "V"),
          "Max voltage", addUnitForVIvalue(MAX_VOLTAGE, "V"),
          __FILE__,
          __LINE__);
      }
      if (vRange < MIN_VRANGE || vRange > MAX_VRANGE) {
        isPass = false;
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage range is invalid for VIS mode (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Voltage range", addUnitForVIvalue(vRange, "V"),
          "Min voltage range", addUnitForVIvalue(MIN_VRANGE, "V"),
          "Max voltage range", addUnitForVIvalue(MAX_VRANGE, "V"),
          __FILE__,
          __LINE__);
      }
    } else {
      if (vForce < MIN_VOLTAGE_PAS || vForce > MAX_VOLTAGE_PAS) {
        isPass = false;
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage force value is out of PAS range (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Force voltage", addUnitForVIvalue(vForce, "V"),
          "Min voltage", addUnitForVIvalue(MIN_VOLTAGE_PAS, "V"),
          "Max voltage", addUnitForVIvalue(MAX_VOLTAGE_PAS, "V"),
          __FILE__,
          __LINE__);
      }
      if (vRange < MIN_VRANGE_PAS || vRange > MAX_VRANGE_PAS) {
        isPass = false;
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Voltage range is invalid for PAS mode (HDVI/FORCEV_SETUP)",
          *pinItr,
          "Voltage range", addUnitForVIvalue(vRange, "V"),
          "Min voltage range", addUnitForVIvalue(MIN_VRANGE_PAS, "V"),
          "Max voltage range", addUnitForVIvalue(MAX_VRANGE_PAS, "V"),
          __FILE__,
          __LINE__);
      }
    }
    // Check inter-dependent conditions of the force value vs range
    if ( isPass ) {
        // validate force voltage against voltage range
        double pos_vForce = fabs(vForce);
        double actualRange(vRange);
        if (!promoteForceRange(VI_FORCE_V, source, vRange, actualRange, 1)) {
            isPass = false;
        } else if (actualRange < pos_vForce) { // range is symmetrical
            isPass = false;
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "Force voltage value out of range",
                    *pinItr, // pin/site info
                    propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVIvalue(vForce, "V"),
                    propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVIvalue(vRange, "V"),
                    "Min constraint", addUnitForVIvalue(-actualRange, "V"),
                    "Max constraint", addUnitForVIvalue(actualRange, "V"),
                    __FILE__, __LINE__);
        } else {
            // validate force against user constrained range
            double pos_vRange = fabs(vRange);
            if ((pos_vForce - pos_vRange) > getForceVLsb(source, actualRange)) { // the range is symmetrical
                isPass = false;
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_VFORCE), addUnitForVIvalue(vForce, "V"),
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), addUnitForVIvalue(pos_vRange, "V"),
                        "Min constraint", addUnitForVIvalue(-pos_vRange, "V"),
                        "Max constraint", addUnitForVIvalue(pos_vRange, "V"),
                        __FILE__, __LINE__);
            }
        }
    }

    // validate iclamps
    if ((maxIClamp - minIClamp) < MIN_INIT)
    {
      isPass = false;
      //should never reach here, thanks to PrIClampMin/Max validate
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
        *pinItr, // pin/site info
        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), addUnitForVIvalue(minIClamp, "A"),
        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), addUnitForVIvalue(maxIClamp, "A"),
        "Min constraint", addUnitForVIvalue(MIN_INIT, "A"),
        __FILE__,
        __LINE__);
    }//if ((maxIClamp - minIClamp) < MIN_INIT

    return isPass;
}

bool HDVI_PR_FORCEV_SETUP::validateIClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEV_SETUP_STRUCT& st) const
{
  // Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
  if (st.Iclampmin.GetDataConfig() == SV_SCALAR_S &&
      st.Iclampmax. GetDataConfig() == SV_SCALAR_S)
  {
    double const iClampMax(st.Iclampmax.GetScalarValue());
    double const iClampMin(st.Iclampmin.GetScalarValue());
    if ((iClampMax - iClampMin) < MIN_INIT)
    {
      //should never reach here, thanks to PrIClampMin/Max validate
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
        *propMgr->GetCurrentPins(),
        NO_SITES, // no sites
        propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), addUnitForVIvalue(iClampMin, "A"),
        propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), addUnitForVIvalue(iClampMax, "A"),
        "Min constraint", addUnitForVIvalue(MIN_INIT, "A"),
        __FILE__,
        __LINE__);
      return false;
    }//if (st->Iclampmax.GetScalarVal
  }//if (st->Iclampmin.GetDataConfig()
  else
  {   // The clamps are not single valued, we have to iterate:
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter maxiter(st.Iclampmax, pinItr), miniter (st.Iclampmin, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    {
      if ((*maxiter - *miniter) < MIN_INIT)
      {
        //should never reach here, thanks to PrIClampMin/Max validate
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "VI_ICLAMP_MAX - VI_ICLAMP_MIN difference out of range.",
          *pinItr, // pin/site info
          propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), addUnitForVIvalue(*miniter, "A"),
          propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), addUnitForVIvalue(*maxiter, "A"),
          "Min constraint", addUnitForVIvalue(MIN_INIT, "A"),
          __FILE__,
          __LINE__);
        return false;
      }//if (*maxiter - *miniter < MIN_INIT
    }//for (pinItr
  }//else

  return true;
}//validateIClamps(const utl_IPinML& pins, ...

void HDVI_PR_FORCEV_SETUP::setForceVWithRange(
	const utl_IPinML& pins,
	const UTL_VI_FORCEV_SETUP_STRUCT& st,
	double & settlingTime)
{
	CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
	if (instrument == NULL) {
	    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setVoltage for an undefined instrument type" << std::endl;
	    return;
	}
	// Convert the user range to an actual one, because that's what's in the cache:
	// Need to ensure the result is a scalar SV when the values are the same.
	// Calculate the settling delay in the same loop.
	FloatM1D instr_range(pins.GetNumPins());
	utl_IPinMLIter piter;
	utl_IRFloatM1DIter	vforce_iter			(st.Vforce, piter);
	utl_IRFloatM1DIter	user_range_iter		(st.Vrange, piter);
	utl_IRWFloatM1DIter	instr_range_iter	(instr_range, piter);
	double 	first_range = MAXDOUBLE;
	bool	is_range_scalar = true;

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int inst = (*piter).GetInstance();
		double range;
		if (!promoteForceRange(VI_FORCE_V, PrSource->GetCache(inst),
				*user_range_iter, *instr_range_iter, 1))
		{
			return;
		}

		// Save the first range value or check for scalar;
		if (first_range == MAXDOUBLE)
		{
			first_range = *instr_range_iter;
		}
		else if (first_range != *instr_range_iter)
		{
			is_range_scalar = false;
		}

		// Figure out the settling delay (FV only).
		double oldVForce = PrVForce->GetCache(inst);
		double iRange    = PrMeasureIRange->GetCache(inst);
		double compLoad  = PrCompensationVCLoad->GetCache(inst);
		VI_COMPENSATION_TYPE compType = PrCompensationVType->GetCache(inst);
		if (oldVForce != *vforce_iter)
		{
			getFvSettlingTime(
				oldVForce,
				*vforce_iter,
				*instr_range_iter,
				iRange,
				compLoad,
				compType,
				settlingTime);
		}

	}
	if (is_range_scalar)
	{
		instr_range = first_range;
	}

	// Create the serializer object by giving it a reference to the criteria
	// and hand it the user M1D values:
	UTL_SERIALIZER serializer (pins, m_Criteria, false);
	serializer.SetDouble(CRITERIA_ID_FORCE_VALUE, st.Vforce);
	serializer.SetDouble(CRITERIA_ID_FORCE_RANGE, instr_range);

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
	for (iter.Begin(); !iter.End(); ++iter)
	{
		// Get values from the serializer iterator. The New values are the input
		// parameters and the Old values are the previous settings from the
		// property cache.
		double	vForce 				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
		double	vRange				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
		int		connectMode			= iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
		int		gateState			= iter.GetOldIntValue(CRITERIA_ID_GATE_STATE);
		VI_MEASURE_TYPE	measType	= (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
		VI_SOURCE_TYPE	source		= (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
		csc::SignalID	sigrefID	= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());

#ifdef DEVICE_SETUP_DEBUG 
                {
                  const utl_IPinML& iPins(iter.GetIPinML());
                  std::cout << "FORCEV_SETUP::setForceVWithRange: " << std::endl;
                  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                    std::cout << "inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
                      << ", vForce=" << vForce
                      << ", vRange=" << vRange
                      << std::endl;
                  }
                }
#endif

		if((connectMode == VI_MODE_VM) && (vForce != 0.0))
		{
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Cannot force non-zero voltage if connect mode is in Voltmeter mode (HDVI/FORCEV_SETUP)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(vForce, "V"),
				propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
				__FILE__,
				__LINE__);
			return;
		}

		try
		{
			// Program the voltage force and range
			if((gateState == VI_GATE_ON) || (vForce == 0.0))
			{
				bool needToForce(true);
				setVoltage(
					instrument,
					sigrefID,
					vForce,
					vRange,
					measType,
					source,
					needToForce);
			}

			// The cache is updated by the iterator at the end - no need to do it.
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
			propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
			propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange)
	}
}

void HDVI_PR_FORCEV_SETUP::setForceVWithIClamps(
	const utl_IPinML& pins,
	const UTL_VI_FORCEV_SETUP_STRUCT& st,
	double & settlingTime)
{
	CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
	if (instrument == NULL) {
	    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setVoltage for an undefined instrument type" << std::endl;
	    return;
	}
	// Convert the user range to an actual one, because that's what's in the cache:
	// Need to ensure the result is a scalar SV when the values are the same.
	// Calculate the settling delay in the same loop.
	FloatM1D instr_range(pins.GetNumPins());
	utl_IPinMLIter piter;
	utl_IRFloatM1DIter	vforce_iter			(st.Vforce, piter);
	utl_IRFloatM1DIter	user_range_iter		(st.Vrange, piter);
	utl_IRWFloatM1DIter	instr_range_iter	(instr_range, piter);
	double	first_range = MAXDOUBLE;
	bool	is_range_scalar = true;

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int inst = (*piter).GetInstance();

		if (!promoteForceRange(VI_FORCE_V, PrSource->GetCache(inst),
			*user_range_iter, *instr_range_iter, 1))
		{
			return;
		}

		// Save the first range value or check for scalar;
		if (first_range == MAXDOUBLE)
		{
			first_range = *instr_range_iter;
		}
		else if (first_range != *instr_range_iter)
		{
			is_range_scalar = false;
		}

		// Figure out the settling delay (FV only).
		double oldVForce				= PrVForce->GetCache(inst);
		double iRange					= PrMeasureIRange->GetCache(inst);
		double compLoad					= PrCompensationVCLoad->GetCache(inst);
		VI_COMPENSATION_TYPE compType	= PrCompensationVType->GetCache(inst);

		if (oldVForce != *vforce_iter)
		{
			getFvSettlingTime(
				oldVForce,
				*vforce_iter,
				*instr_range_iter,
				iRange,
				compLoad,
				compType,
				settlingTime);
		}
	}

	if (is_range_scalar)
	{
		instr_range = first_range;
	}

	// Create the serializer object by giving it a reference to the criteria
	// and hand it the user M1D values:
	UTL_SERIALIZER serializer (pins, m_Criteria, false);
	serializer.SetDouble(CRITERIA_ID_FORCE_VALUE,	st.Vforce);
	serializer.SetDouble(CRITERIA_ID_FORCE_RANGE,	instr_range);
	serializer.SetDouble(CRITERIA_ID_CLAMP_MIN,		st.Iclampmin);
	serializer.SetDouble(CRITERIA_ID_CLAMP_MAX,		st.Iclampmax);

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
	for (iter.Begin(); !iter.End(); ++iter)
	{
		// Get values from the serializer iterator. The New values are the input
		// parameters and the Old values are the previous settings from the
		// property cache.
		double vForce 				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
		double vRange				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
		double iClampMin			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
		double iClampMax			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MAX);
		int		connectMode			= iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
		int		gateState			= iter.GetOldIntValue(CRITERIA_ID_GATE_STATE);
		double	configI				= iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
		VI_MEASURE_TYPE	measType	= (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
		VI_SOURCE_TYPE	source		= (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
		csc::SignalID	sigrefID	= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());

#ifdef DEVICE_SETUP_DEBUG 
                {
                  const utl_IPinML& iPins(iter.GetIPinML());
                  std::cout << "FORCEV_SETUP::setForceVWithIClamps: " << std::endl;
                  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                    std::cout << "inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
                      << ", vForce=" << vForce
                      << ", vRange=" << vRange
                      << ", iClampMax=" << iClampMax
                      << ", iClampMin=" << iClampMin 
                      << std::endl;
                  }
                }
#endif

		unsigned gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

		if((connectMode == VI_MODE_VM) && (vForce != 0.0))
		{
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Cannot force non-zero voltage if connect mode is in Voltmeter mode (HDVI/FORCEV_SETUP)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(vForce, "V"),
				propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
				__FILE__,
				__LINE__);
			return;
		}

		try
		{
			// Program the voltage force, range, and clamps
			if((gateState == VI_GATE_ON) || (vForce == 0.0))
			{
				bool needToForce(true);
				setVoltage(
					instrument,
					sigrefID,
					vForce,
					vRange,
					iClampMin,
					iClampMax,
					measType,
					source,
					gangMultiplier,
					needToForce);
			}
			// The cache is updated by the iterator at the end - no need to do it.
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
			propMgr->GetPropertyName(VI_PR_VFORCE), st.Vforce,
			propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), st.Vrange)
	}
}

void HDVI_PR_FORCEV_SETUP::setIClamps(
	const utl_IPinML& pins,
	const UTL_VI_FORCEV_SETUP_STRUCT& st,
	double & settlingTime)
{
	CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
	if (instrument == NULL) {
	    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setIClamps for an undefined instrument type" << std::endl;
	    return;
	}
	UTL_SERIALIZER serializer (pins, m_Criteria, false);
	serializer.SetDouble(CRITERIA_ID_CLAMP_MIN, st.Iclampmin);
	serializer.SetDouble(CRITERIA_ID_CLAMP_MAX, st.Iclampmax);

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
	for(int serializer_mode = 1; serializer_mode <= 2; ++serializer_mode)
	{
		UTL_SERIALIZER_ITER::MODE iter_mode = UTL_SERIALIZER_ITER::PARALLEL_GROUPS;

		if(2 == serializer_mode)
		{
			iter_mode = UTL_SERIALIZER_ITER::SERIAL_GROUP;
		}

		for (iter.Begin(iter_mode, false); !iter.End(); ++iter)
		{
			// Get values from the serializer iterator. The New values are the input
			// parameters and the Old values are the previous settings from the
			// property cache.
			double vForce 				= iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE);
			double vRange				= iter.GetOldDoubleValue(CRITERIA_ID_FORCE_RANGE);
			double iClampMin			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
			double iClampMax			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MAX);
			int    connectMode			= iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
			VI_FORCE_TYPE forceType		= (VI_FORCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
			VI_MEASURE_TYPE measType	= (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
			int    gateState			= iter.GetOldIntValue(CRITERIA_ID_GATE_STATE);
			double configI				= iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
			VI_SOURCE_TYPE source		= (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
			csc::SignalID  sigrefID		= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());

#ifdef DEVICE_SETUP_DEBUG 
                        {
                          const utl_IPinML& iPins(iter.GetIPinML());
                          std::cout << "FORCEV_SETUP::setIClamps: " << std::endl;
                          for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                            const int inst((*pinItr).GetInstance());
                            const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                            std::cout << "inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
                              << ", forceType=" << (forceType == VI_FORCE_V ? "FV" : "FI")
                              << ", vForce=" << vForce
                              << ", vRange=" << vRange
                              << ", iClampMax=" << iClampMax
                              << ", iClampMin=" << iClampMin 
                              << std::endl;
                          }
                        }
#endif

			if(VI_FORCE_V != forceType)
			{
				// nothing to do, just update the cache
				// only apply if we are actually in ForceV mode
				continue;
			}

			unsigned gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

			try
			{
				// Program the voltage force, range, and clamps
				if (gateState == VI_GATE_ON || vForce == 0.0)
				{
					bool needToForce(true);
					setVoltage(
						instrument,
						sigrefID,
						vForce,
						vRange,
						iClampMin,
						iClampMax,
						measType,
						source,
						gangMultiplier,
						needToForce);

					if(needToForce)
					{
						if(UTL_SERIALIZER_ITER::PARALLEL_GROUPS == iter_mode)
						{
                            utl_IPinML ipins(iter.GetIPinML());
							for (utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); pinItr++)
							{
								int const inst((*pinItr).GetInstance());
								double const vRange(PrVForceRange->GetCache(inst));
								double const iRange(PrMeasureIRange->GetCache(inst));
								double const compLoad(PrCompensationVCLoad->GetCache(inst));
								VI_COMPENSATION_TYPE const & compType(PrCompensationVType->GetCache(inst));

								getFvSettlingTime(
									vForce,
									vForce,
									vRange,
									iRange,
									compLoad,
									compType,
									settlingTime);
							}
						}
						else
						{
							int const inst(iter.GetPinSRec().GetInstance());
							double const vRange(PrVForceRange->GetCache(inst));
							double const iRange(PrMeasureIRange->GetCache(inst));
							double const compLoad(PrCompensationVCLoad->GetCache(inst));
							VI_COMPENSATION_TYPE const & compType(PrCompensationVType->GetCache(inst));

							getFvSettlingTime(
								vForce,
								vForce,
								vRange,
								iRange,
								compLoad,
								compType,
								settlingTime);
						}
					}
				}
			}
			UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
				propMgr->GetPropertyName(VI_PR_ICLAMP_MIN), st.Iclampmin,
				propMgr->GetPropertyName(VI_PR_ICLAMP_MAX), st.Iclampmax)
		}
	}

	// manually update the cache
	utl_IPinMLIter piter;
	utl_IRFloatM1DIter iClampMinItr (st.Iclampmin, piter);
	utl_IRFloatM1DIter iClampMaxItr (st.Iclampmax, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int const inst((*piter).GetInstance());
		PrIClampMin->SetCache(inst, *iClampMinItr);
		PrIClampMax->SetCache(inst, *iClampMaxItr);
	}
}

void HDVI_PR_FORCEV_SETUP::setVoltage(
	CSCInstrumentType *instrument,
	csc::SignalID const & sigrefID,
	double vForce,
	double actualVForceRange,
	double iClampMin,
	double iClampMax,
	VI_MEASURE_TYPE measType,
	VI_SOURCE_TYPE source,
	unsigned int gangMultiplier,
	bool & needToForce)
{
	if(source == VI_SOURCE_VIS)
	{
		instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
		// need to set force mode to avoid any problem after switching ungang to gang
		// when switching low range (less than 15 uA) to high range.
		instrument->setForceMode(sigrefID, getForceMeasMode(VI_FORCE_V, measType));
		// if the force mode is changed, the service layer will force to 0V.
		// So we need to restore the force at the end of this function
		if(vForce != 0.0)
		{
			needToForce = true;
		}

		double iClampSrc(iClampMax / gangMultiplier);
		if(iClampSrc < ICLAMP_THRESHOLD)
		{
			iClampSrc = ICLAMP_THRESHOLD;
		}

		double iClampSink(fabs(iClampMin) / gangMultiplier);
		if(iClampSink < ICLAMP_THRESHOLD)
		{
			iClampSink = ICLAMP_THRESHOLD;
		}

		instrument->setIClampSrc(sigrefID, iClampSrc, iClampSrc);
		instrument->setIClampSink(sigrefID, iClampSink, iClampSink);
	}
	else
	{
		instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
	}

	if (needToForce)
	{
		instrument->setVForce(sigrefID, actualVForceRange, vForce);
	}

#ifdef DEVICE_SETUP_DEBUG 
        {
          double vForce(0.0);
          double iClampSrc(0.0);
          double iClampSink(0.0);
          instrument->getVForce(sigrefID, vForce);
          instrument->getIClampSrc(sigrefID, iClampSrc);
          instrument->getIClampSink(sigrefID, iClampSink);
          std::cout << "FORCEV_SETUP::setVoltage: " << std::endl;
            std::cout << "sigrefID=" << sigrefID
              << ", vForce=" << vForce
              << ", iClampSrc=" << iClampSrc
              << ", iClampSink=" << iClampSink
              << std::endl;
        }
#endif

#ifdef HW_DEBUG
	readHwStatus(DBG_CLAMP|DBG_FORCE, "HDVI_PR_FORCEV_SETUP::setVoltage(): ", instrument, sigrefID, gangMultiplier);
#endif
}

void HDVI_PR_FORCEV_SETUP::setVoltage(
	CSCInstrumentType *instrument,
	csc::SignalID const & sigrefID,
	double vForce,
	double actualVForceRange,
	VI_MEASURE_TYPE measType,
	VI_SOURCE_TYPE source,
	bool & needToForce)
{
	if(source == VI_SOURCE_VIS)
	{
		instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
		// need to set force mode to avoid any problem after switching ungang to gang
		// when switching low range (less than 15 uA) to high range.
		instrument->setForceMode(sigrefID, getForceMeasMode(VI_FORCE_V, measType));
		// if the force mode is changed, the service layer will force to 0V.
		// So we need to restore the force at the end of this function
		if (vForce != 0.0)
		{
			needToForce = true;
		}
	}
	else
	{
		instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
	}

	if (needToForce)
	{
		instrument->setVForce(sigrefID, actualVForceRange, vForce);
	}
#ifdef DEVICE_SETUP_DEBUG 
        {
          double vForce(0.0);
          double iClampSrc(0.0);
          double iClampSink(0.0);
          instrument->getVForce(sigrefID, vForce);
          instrument->getIClampSrc(sigrefID, iClampSrc);
          instrument->getIClampSink(sigrefID, iClampSink);
          std::cout << "FORCEV_SETUP::setVoltage: " << std::endl;
            std::cout << "sigrefID=" << sigrefID
              << ", vForce=" << vForce
              << ", iClampSrc=" << iClampSrc
              << ", iClampSink=" << iClampSink
              << std::endl;
        }
#endif

#ifdef HW_DEBUG
	readHwStatus(DBG_CLAMP|DBG_FORCE, "HDVI_PR_FORCEV_SETUP::setVoltage(): ", instrument, sigrefID);
#endif
}

/////////////////////////////////////////
// class HDVI_PR_FORCEI_SETUP
/////////////////////////////////////////

// constructor, setup the criteria for pin serialisation
HDVI_PR_FORCEI_SETUP::HDVI_PR_FORCEI_SETUP (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags)
{
	m_Criteria.AddInt (CRITERIA_ID_SOURCE_TYPE, UTL_CRITERION_SCALAR, PrSource);
	m_Criteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_CONSTANT,  PrForceType, VI_FORCE_I);
	m_Criteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_SCALAR, PrMeasureType);
	m_Criteria.AddDouble (CRITERIA_ID_FORCE_VALUE, UTL_CRITERION_SCALAR, PrIForce);
	m_Criteria.AddDouble (CRITERIA_ID_FORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);
	m_Criteria.AddDouble (CRITERIA_ID_MEASURE_IRANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
	m_Criteria.AddDouble (CRITERIA_ID_MEASURE_IRANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureIRange);
	m_Criteria.AddDouble (CRITERIA_ID_CLAMP_MIN, UTL_CRITERION_SCALAR, PrVClampMin);
	m_Criteria.AddDouble (CRITERIA_ID_CLAMP_MAX, UTL_CRITERION_SCALAR, PrVClampMax);
	m_Criteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
	m_Criteria.AddInt (CRITERIA_ID_GATE_STATE, UTL_CRITERION_SCALAR, PrGateState);
	m_Criteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
	m_Criteria.AddDouble (CRITERIA_ID_FORCE_VALUE_CACHE, UTL_CRITERION_SCALAR, PrIForce);
}

bool HDVI_PR_FORCEI_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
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
    break;
  case UTL_VI_FORCEI_WITH_RANGE_TASK: {
    bool isPass(PrIForce->Validate(pins, st.Iforce));
    isPass &= PrIForceRange->Validate(pins, st.Irange);
    if (!isPass)
      return false;
    if (!validateIForceIRange(pins, st))
      return false;
    break;
  }
  case UTL_VI_FORCEI_WITH_CLAMPS_TASK: {
    // set clamps uses forceV setup so this
    // needs to be done inside the switch since set clamps doesnt have a range or voltage
    bool isPass(PrIForce->Validate(pins, st.Iforce));
    isPass &= PrIForceRange->Validate(pins, st.Irange);
    if (!isPass)
      return false;
    isPass &= PrVClampMin->Validate(pins, st.Vclampmin);
    isPass &= PrVClampMax->Validate(pins, st.Vclampmax);
    if (!isPass)
      return false;
    if (!validateIForceIRangeVClamps(pins, st))
      return false;
    break;
  }
  case UTL_VI_SET_VCLAMPS_TASK: {
    bool isPass(PrVClampMin->Validate(pins, st.Vclampmin));
    isPass &= PrVClampMax->Validate(pins, st.Vclampmax);
    if (!isPass)
      return false;
    // Let's say we have interdependent clamps. Don't bother to do the single-valued
    // approach since the HW type validation is not mission-critical.
    if (!validateVClamps(pins, st))
      return false;
    break;
  }
  default:
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HDVI/FORCEI_SETUP)",
      *propMgr->GetCurrentPins(),
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }//switch (st.Task)

  return true;
}//bool Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const

void HDVI_PR_FORCEI_SETUP::Write (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("FORCEI_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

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

  // Queue a settling delay. Note that this might depend on the  setup (e.g. range, etc.).
  // The Delay Manager can be obtained from the driver base class and stored globally.
  //if (!redundant)
  //  DelayManager->QueueSystemDelay(10e-5); // TBD: need to figure out the delay for HDVI
}//write

bool HDVI_PR_FORCEI_SETUP::validateVClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  // Let's say we have interdependent clamps. First check if they are single-valued for improved performance:
  if (st.Vclampmin.GetDataConfig() == SV_SCALAR_S &&
      st.Vclampmax.GetDataConfig() == SV_SCALAR_S)
  {
    double const vClampMax(st.Vclampmax.GetScalarValue());
    double const vClampMin(st.Vclampmin.GetScalarValue());
    if ((vClampMax - vClampMin) < MIN_INIT)
    {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
        *propMgr->GetCurrentPins(),
        NO_SITES,                       // no sites
        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVIvalue(vClampMin, "V"),
        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVIvalue(vClampMax, "V"),
        "Min constraint", addUnitForVIvalue(MIN_INIT, "V"),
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
           propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVIvalue(*miniter, "V"),
           propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVIvalue(*maxiter, "V"),
           "Min constraint", addUnitForVIvalue(MIN_INIT, "V"),
           __FILE__,
           __LINE__);
         return false;
       }//if *maxiter - *miniter
     }// for (pinItr = pins.Begin()
   }//else

   return true;
}//validateVClamps(const utl_IPinML& pins, ...

bool HDVI_PR_FORCEI_SETUP::validateIForceIRange(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  // The range/force values are not single valued, we have to iterate:
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter iForceItr (st.Iforce, pinItr), iRangeItr (st.Irange, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) PrSource->GetCache(inst));
    double iRange(*iRangeItr);
    double const iForce(*iForceItr);
    double const configI(PrConfigI->GetCache(inst));
    unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
    double actualRange(iRange);
    if (!promoteForceRange(VI_FORCE_I, source, iRange, actualRange, gangMultiplier))
      return false;
    if (fabs(iForce) > actualRange) { // range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                      "Force current value out of range",
                      *pinItr, // pin/site info
                      propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(iForce, "A"),
                      propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForVIvalue(*iRangeItr, "A"),
                      "Min constraint", addUnitForVIvalue(-actualRange, "A"),
                      "Max constraint", addUnitForVIvalue(actualRange, "A"),
                      __FILE__, __LINE__);
      return false;
    }
    // validate force against user constrained range
    iRange = fabs(iRange);
    if (fabs(iForce) - iRange > getForceILsb(actualRange / gangMultiplier)) { // the range is symmetrical
      UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of constrained range",
                      *pinItr, // pin/site info
                      propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(iForce, "A"),
                      propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForVIvalue(*iRangeItr, "A"),
                      "Min constraint", addUnitForVIvalue(-iRange, "A"),
                      "Max constraint", addUnitForVIvalue(iRange, "A"),
                      __FILE__, __LINE__);
      return false;
    }
  }
  return true;
}//validateIForceIRange(const utl_IPinML& pins, ...

bool HDVI_PR_FORCEI_SETUP::validateIForceIRangeVClamps(
  const utl_IPinML& pins,
  const UTL_VI_FORCEI_SETUP_STRUCT& st) const
{
  // The range/force values are not single valued, we have to iterate:
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter iForceItr (st.Iforce, pinItr), iRangeItr (st.Irange, pinItr);
  utl_IRFloatM1DIter maxVClampItr(st.Vclampmax, pinItr), minVClampItr(st.Vclampmin, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) PrSource->GetCache(inst));
    double const configI(PrConfigI->GetCache(inst));
    unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
    if ( !validateIForceIRangeVClamps(pinItr, source, gangMultiplier, *iForceItr, *iRangeItr, *maxVClampItr, *minVClampItr) )
        return false;
  }
  return true;
}//validateIForceIRangeVClamps(const utl_IPinML& pins, ...

bool HDVI_PR_FORCEI_SETUP::validateIForceIRangeVClamps(const utl_IPinMLIter& pinItr, const VI_SOURCE_TYPE source, const unsigned int gangMultiplier,
		const double iForce, const double iRange, const double maxVClamp, const double minVClamp) const
{
    bool isPass(true);

    double actualRange(iRange);
    if (!promoteForceRange(VI_FORCE_I, source, iRange, actualRange, gangMultiplier)) {
      isPass = false;
    } else {
        double pos_iForce = fabs(iForce);
        if (actualRange < pos_iForce) { // range is symmetrical
            isPass = false;
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "Force current value out of range",
                    *pinItr, // pin/site info
                    propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(iForce, "A"),
                    propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForVIvalue(iRange, "A"),
                    "Min constraint", addUnitForVIvalue(-actualRange, "A"),
                    "Max constraint", addUnitForVIvalue(actualRange, "A"),
                    __FILE__, __LINE__);
        } else {
            // validate force against user constrained range
            double pos_iRange = fabs(iRange);
            if (pos_iForce - pos_iRange > getForceILsb(actualRange / gangMultiplier)) { // the range is symmetrical
                isPass = false;
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force current value out of constrained range",
                        *pinItr, // pin/site info
                        propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(iForce, "A"),
                        propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), addUnitForVIvalue(iRange, "A"),
                        "Min constraint", addUnitForVIvalue(-pos_iRange, "A"),
                        "Max constraint", addUnitForVIvalue(pos_iRange, "A"),
                        __FILE__, __LINE__);
            }
        }
    }

    if ((maxVClamp - minVClamp) < MIN_INIT)
    {
      isPass = false;
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "VI_VCLAMP_MAX - VI_VCLAMP_MIN difference out of range.",
        *pinItr,                      // pin/site info
        propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), addUnitForVIvalue(minVClamp, "V"),
        propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), addUnitForVIvalue(maxVClamp, "V"),
        "Min constraint", addUnitForVIvalue(MIN_INIT, "V"),
        __FILE__,
        __LINE__);
    }//if maxVClamp - minVClamp

    return isPass;
}

void HDVI_PR_FORCEI_SETUP::setForceIWithRange(
	const utl_IPinML& pins,
	const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
	CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
	if (instrument == NULL) {
	    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setCurrent for an undefined instrument type" << std::endl;
	    return;
	}
	// Convert the user range to an actual one, because that's what's in the cache:
	// Need to ensure the result is a scalar SV when the values are the same.
	// Calculate the settling delay in the same loop.
	FloatM1D instr_range(pins.GetNumPins());
	utl_IPinMLIter piter;
	utl_IRFloatM1DIter	user_range_iter		(st.Irange, piter);
	utl_IRWFloatM1DIter	instr_range_iter	(instr_range, piter);
	double	first_range = MAXDOUBLE;
	bool	is_range_scalar = true;

	unsigned int gangMultiplier;

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int inst = (*piter).GetInstance();
		gangMultiplier = static_cast<unsigned int>(static_cast<int>(PrConfigI->GetCache(inst) / MAX_CURRENT));
    	if (!promoteForceRange(VI_FORCE_I, PrSource->GetCache(inst),
			*user_range_iter, *instr_range_iter, gangMultiplier))
		{
			return;
		}

		// Save the first range value or check for scalar;
		if (first_range == MAXDOUBLE)
		{
			first_range = *instr_range_iter;
		}
		else if (first_range != *instr_range_iter)
		{
			is_range_scalar = false;
		}
	}

	if (is_range_scalar)
	{
		instr_range = first_range;
	}

	// Create the serializer object by giving it a reference to the criteria
	// and hand it the user M1D values:
	UTL_SERIALIZER serializer (pins, m_Criteria, false);
	serializer.SetDouble (CRITERIA_ID_FORCE_VALUE, st.Iforce);
	serializer.SetDouble (CRITERIA_ID_FORCE_RANGE, instr_range);
	serializer.SetDouble (CRITERIA_ID_MEASURE_IRANGE, instr_range); // FI mode, MI follows FI

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);

	for (iter.Begin(); !iter.End(); ++iter)
	{
		// Get values from the serializer iterator. The New values are the input
		// parameters and the Old values are the previous settings from the
		// property cache.
		double	iForce 				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
		double	iOldForce 			= iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE_CACHE);
		double	ifRange				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
		double	imRange				= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE_CACHE);
		double	vClampMin			= iter.GetOldDoubleValue(CRITERIA_ID_CLAMP_MIN);
		double	vClampMax			= iter.GetOldDoubleValue(CRITERIA_ID_CLAMP_MAX);
		int		connectMode			= iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
		int		gateState			= iter.GetOldIntValue(CRITERIA_ID_GATE_STATE);
		double	configI				= iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
		VI_MEASURE_TYPE	measType	= (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
		VI_SOURCE_TYPE	source		= (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
		csc::SignalID	sigrefID	= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
		gangMultiplier 				= static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT));

#ifdef DEVICE_SETUP_DEBUG 
                {
                  const utl_IPinML& iPins(iter.GetIPinML());
                  std::cout << "FORCEV_SETUP::setForceIWithRange: " << std::endl;
                  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                    std::cout << "inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
                      << ", iForce=" << iForce
                      << ", ifRange=" << ifRange
                      << std::endl;
                  }
                }
#endif

		if (source == VI_SOURCE_PAS)
		{
			if (st.IsCalledFromMclExecutive)
			{
				return;
			}
			//should never reach here, thanks to validate
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Forcing current is not supported in the HDVI PAS mode (HDVI/FORCEI_SETUP)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__);
			return;
		}

		if((connectMode == VI_MODE_VM) && (iForce != 0.0))
		{
			//should never reach here, thanks to validate
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Cannot force non-zero current if connect mode is in Voltmeter mode (HDVI/FORCEI_SETUP)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(iForce, "A"),
				propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
				__FILE__,
				__LINE__);
			return;
		}

		try
		{
			// Program the current force, range, and clamps
			if ((gateState == VI_GATE_ON) || (iForce == 0.0))
			{
				bool needToForce(true);
				if (instrument != NULL)
				setCurrent(
					instrument,
					sigrefID,
					iForce,
					iOldForce,
					ifRange,
					imRange,
					measType,
					gangMultiplier,
					needToForce);
			}
			// The cache is updated by the iterator at the end - no need to do it.
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
			propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
			propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange)
	}
}

void HDVI_PR_FORCEI_SETUP::setForceIWithClamps(
	const utl_IPinML& pins,
	const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
	CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
	if (instrument == NULL) {
	    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setCurrent for an undefined instrument type" << std::endl;
	    return;
	}
	// Convert the user range to an actual one, because that's what's in the cache:
	// Need to ensure the result is a scalar SV when the values are the same.
	// Calculate the settling delay in the same loop.
	FloatM1D instr_range(pins.GetNumPins());
	utl_IPinMLIter piter;
	utl_IRFloatM1DIter  iforce_iter      (st.Iforce, piter);
	utl_IRFloatM1DIter  user_range_iter  (st.Irange, piter);
	utl_IRWFloatM1DIter instr_range_iter (instr_range, piter);
	double	first_range = MAXDOUBLE;
	bool	is_range_scalar = true;

	unsigned int gangMultiplier;

	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int inst = (*piter).GetInstance();
		gangMultiplier = static_cast<unsigned int>(static_cast<int>(PrConfigI->GetCache(inst) / MAX_CURRENT));
		if (!promoteForceRange(VI_FORCE_I, PrSource->GetCache(inst),
			*user_range_iter, *instr_range_iter, gangMultiplier))
		{
			return;
		}

		// Save the first range value or check for scalar;
		if (first_range == MAXDOUBLE)
		{
			first_range = *instr_range_iter;
		}
		else if (first_range != *instr_range_iter)
		{
			is_range_scalar = false;
		}
	}

	if (is_range_scalar)
	{
		instr_range = first_range;
	}

	// Create the serializer object by giving it a reference to the criteria
	// and hand it the user M1D values:
	UTL_SERIALIZER serializer (pins, m_Criteria, false);
	serializer.SetDouble (CRITERIA_ID_FORCE_VALUE, st.Iforce);
	serializer.SetDouble (CRITERIA_ID_FORCE_RANGE, instr_range);
	serializer.SetDouble (CRITERIA_ID_MEASURE_IRANGE, instr_range); // FI mode, MI follows FI
	serializer.SetDouble (CRITERIA_ID_CLAMP_MIN,   st.Vclampmin);
	serializer.SetDouble (CRITERIA_ID_CLAMP_MAX,   st.Vclampmax);

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
	for (iter.Begin(); !iter.End(); ++iter)
	{
		// Get values from the serializer iterator. The New values are the input
		// parameters and the Old values are the previous settings from the
		// property cache.
		double	iForce 				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE);
		double	iOldForce 			= iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE_CACHE);
		double	ifRange				= iter.GetNewDoubleValue(CRITERIA_ID_FORCE_RANGE);
		double	imRange				= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE_CACHE);
		double	vClampMin			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
		double	vClampMax			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MAX);
		int		connectMode			= iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
		int		gateState			= iter.GetOldIntValue(CRITERIA_ID_GATE_STATE);
		double	configI				= iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
		VI_MEASURE_TYPE	measType	= (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
		VI_SOURCE_TYPE	source		= (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
		csc::SignalID	sigrefID	= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
		gangMultiplier 				= static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT));

#ifdef DEVICE_SETUP_DEBUG 
                {
                  const utl_IPinML& iPins(iter.GetIPinML());
                  std::cout << "FORCEV_SETUP::setForceIWithClamps: " << std::endl;
                  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                    std::cout << "inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
                      << ", iForce=" << iForce
                      << ", ifRange=" << ifRange
                      << ", vClampMax=" << vClampMax
                      << ", vClampMin=" << vClampMin 
                      << std::endl;
                  }
                }
#endif

		if (source == VI_SOURCE_PAS)
		{
			if (st.IsCalledFromMclExecutive)
			{
				return;
			}
			//should never reach here, thanks to validate
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Forcing current is not supported in the HDVI PAS mode (HDVI/FORCEI_SETUP)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__);
			return;
		}

		if ((connectMode == VI_MODE_VM) && (iForce != 0.0))
		{
			//should never reach here, thanks to validate
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Cannot force non-zero current if connect mode is in Voltmeter mode (HDVI/FORCEI_SETUP)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				propMgr->GetPropertyName(VI_PR_IFORCE), addUnitForVIvalue(iForce, "A"),
				propMgr->GetPropertyName(VI_PR_HS_CONNECT_MODE), VIConnectModeS(connectMode),
				__FILE__,
				__LINE__);
			return;
		}

		try
		{
			// Program the current force, range, and clamps
			if((gateState == VI_GATE_ON) || (iForce == 0.0))
			{
				bool needToForce(true);
				if (instrument != NULL)
				setCurrent(
					instrument,
					sigrefID,
					iForce,
					iOldForce,
					ifRange,
					imRange,
					vClampMin,
					vClampMax,
					measType,
					gangMultiplier,
					needToForce);
			}
			// The cache is updated by the iterator at the end - no need to do it.
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
			propMgr->GetPropertyName(VI_PR_IFORCE), st.Iforce,
			propMgr->GetPropertyName(VI_PR_IFORCE_RANGE), st.Irange)
	}
}

void HDVI_PR_FORCEI_SETUP::setVClamps(
	const utl_IPinML& pins,
	const UTL_VI_FORCEI_SETUP_STRUCT& st)
{
	CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
	if (instrument == NULL) {
	    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setVClamps for an undefined instrument type" << std::endl;
	    return;
	}
	UTL_SERIALIZER serializer	(pins, m_Criteria, false);
	serializer.SetDouble		(CRITERIA_ID_CLAMP_MIN, st.Vclampmin);
	serializer.SetDouble		(CRITERIA_ID_CLAMP_MAX, st.Vclampmax);

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
	for (iter.Begin(UTL_SERIALIZER_ITER::ALL_GROUPS, false); !iter.End(); ++iter)
	{
		// Get values from the serializer iterator. The New values are the input
		// parameters and the Old values are the previous settings from the
		// property cache.
		double	vClampMin			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MIN);
		double	vClampMax			= iter.GetNewDoubleValue(CRITERIA_ID_CLAMP_MAX);
		double	iForce 				= iter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE);
		double	ifRange				= iter.GetOldDoubleValue(CRITERIA_ID_FORCE_RANGE);
		double	imRange				= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE);
		int		gateState			= iter.GetOldIntValue(CRITERIA_ID_GATE_STATE);
		double	configI				= iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
		VI_FORCE_TYPE forceType		= (VI_FORCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
		VI_MEASURE_TYPE	measType	= (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
		VI_SOURCE_TYPE 	source		= (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
		csc::SignalID 	sigrefID	= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());

#ifdef DEVICE_SETUP_DEBUG 
                {
                  const utl_IPinML& iPins(iter.GetIPinML());
                  std::cout << "FORCEV_SETUP::setVClamps: " << std::endl;
                  for (utl_IPinMLIter pinItr(iPins.Begin()); !pinItr.End(); ++pinItr) {
                    const int inst((*pinItr).GetInstance());
                    const LTXC::Core::ResourceItem &rsrcItem(pinItr->GetTesterBusResourceItem());
                    std::cout << "inst=" << inst << " chan=" << rsrcItem.getInstrRelativeId()
                      << ", iForce=" << iForce
                      << ", ifRange=" << ifRange
                      << ", vClampMax=" << vClampMax
                      << ", vClampMin=" << vClampMin 
                      << std::endl;
                  }
                }
#endif

		if(VI_FORCE_I != forceType)
		{
			// nothing to do, just update the cache
			// only apply if we are actually in ForceI mode
			continue;
		}

		unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

		if (source == VI_SOURCE_PAS)
		{
			if (st.IsCalledFromMclExecutive)
			{
				return;
			}
			//should never reach here, thanks to validate
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Forcing current is not supported in the HDVI PAS mode (HDVI/FORCEI_SETUP)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				UTL_VOID,
				__FILE__,
				__LINE__);
			return;
		}

		try
		{
			// Program the current force, range, and type for HDVI
			if (gateState == VI_GATE_ON || iForce == 0.0)
			{
				bool needToForce(false);
				if (instrument != NULL)
				setCurrent(
					instrument,
					sigrefID,
					iForce, // no new iforce
					iForce,
					ifRange,
					imRange,
					vClampMin,
					vClampMax,
					measType,
					gangMultiplier,
					needToForce);
			}
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
			propMgr->GetPropertyName(VI_PR_VCLAMP_MIN), st.Vclampmin,
			propMgr->GetPropertyName(VI_PR_VCLAMP_MAX), st.Vclampmax)
	}
	
	// manually update the cache
	utl_IPinMLIter piter;
	utl_IRFloatM1DIter vClampMinItr (st.Vclampmin, piter);
	utl_IRFloatM1DIter vClampMaxItr (st.Vclampmax, piter);
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int const inst((*piter).GetInstance());
		PrVClampMin->SetCache(inst, *vClampMinItr);
		PrVClampMax->SetCache(inst, *vClampMaxItr);
	}
}

void HDVI_PR_FORCEI_SETUP::setCurrent(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  double iForce,
  double iOldForce,
  double actualIForceRange,
  double imRange,
  double vClampMin,
  double vClampMax,
  VI_MEASURE_TYPE measType,
  unsigned int gangMultiplier,
  bool & needToForce)
{
  double const iRange(actualIForceRange / gangMultiplier);
  bool needToSetIMRange(true);
  // make sure the current measure range follow the force measure range before switch the force/measure mode
  if (actualIForceRange > imRange && measType == VI_MEASURE_I) {
    if (iOldForce > iRange) // go to 0A first if previous iforce is bigger than new iRange
      instrument->setIForce(sigrefID, iRange, 0.0);
    instrument->setILimitHi(sigrefID, iRange, iRange);
    needToSetIMRange = false;
  }

  // need to set force mode to avoid any problem after switching ungang to gang
  // when switching low range (less than 15 uA) to high range.
  instrument->setForceMode(sigrefID, getForceMeasMode(VI_FORCE_I, measType));

  // if the force mode is changed, the service layer will force to 0V.
  // So we need to restore the force (if not 0) at the end of this function
  if (iForce != 0.0)
  {
    needToForce = true;
  }
  double const vClampMaxRange(fabs(vClampMax));
  double const vClampMinRange(fabs(vClampMin));
  double const vClampRange(vClampMaxRange >= vClampMinRange ? vClampMaxRange : vClampMinRange);
  instrument->setVClampHi(sigrefID, vClampMax, vClampRange); // use auto-range for clamp
  instrument->setVClampLo(sigrefID, vClampMin, vClampRange); // use auto-range for clamp

  if (needToForce)
  {
    instrument->setIForce(sigrefID, iRange, iForce);
    if (needToSetIMRange)
      instrument->setILimitHi(sigrefID, iRange, iRange);
  }

#ifdef HW_DEBUG
	readHwStatus(DBG_CLAMP|DBG_FORCE, "HDVI_PR_FORCEI_SETUP::setCurrent(): ", instrument, sigrefID, gangMultiplier);
#endif
}

void HDVI_PR_FORCEI_SETUP::setCurrent(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  double iForce,
  double iOldForce,
  double actualIForceRange,
  double imRange,
  VI_MEASURE_TYPE measType,
  unsigned int gangMultiplier,
  bool & needToForce)
{
  double const iRange(actualIForceRange / gangMultiplier);
  bool needToSetIMRange(true);
  // make sure the current measure range follow the force measure range before switch the force/measure mode
  if (actualIForceRange > imRange && measType == VI_MEASURE_I) {
    if (iOldForce > iRange) // go to 0A first if previous iforce is bigger than new iRange
      instrument->setIForce(sigrefID, iRange, 0.0);
    instrument->setILimitHi(sigrefID, iRange, iRange);
    needToSetIMRange = false;
  }

  // need to set force mode to avoid any problem after switching ungang to gang
  // when switching low range (less than 15 uA) to high range.
  instrument->setForceMode(sigrefID, getForceMeasMode(VI_FORCE_I, measType));
  // if the force mode is changed, the service layer will force to 0V.
  // So we need to restore the force (if not 0) at the end of this function
  if (iForce != 0.0)
  {
      needToForce = true;
  }

  if (needToForce)
  {
    instrument->setIForce(sigrefID, iRange, iForce);
    if (needToSetIMRange)
      instrument->setILimitHi(sigrefID, iRange, iRange);
  }

#ifdef HW_DEBUG
    readHwStatus(DBG_CLAMP|DBG_FORCE, "HDVI_PR_FORCEI_SETUP::setCurrent(): ", instrument, sigrefID, gangMultiplier);
#endif
}

/*******************************************************
*****               Measure Section                 ****
*******************************************************/

/////////////////////////////////////////
// class HDVI_PR_MEASURE_INITIALIZE
/////////////////////////////////////////

HDVI_PR_MEASURE_INITIALIZE::HDVI_PR_MEASURE_INITIALIZE (VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags): UTL_PROPERTY_INT_PINML(propertyId, usageFlags)
{
	m_Criteria.AddInt		(CRITERIA_ID_SOURCE_TYPE,		UTL_CRITERION_SCALAR,	PrSource);
	m_Criteria.AddInt		(CRITERIA_ID_FORCE_TYPE,		UTL_CRITERION_SCALAR,	PrForceType);
	m_Criteria.AddInt		(CRITERIA_ID_MEASURE_TYPE,		UTL_CRITERION_SCALAR,	PrMeasureType);
	m_Criteria.AddDouble	(CRITERIA_ID_FORCEV_RANGE,		UTL_CRITERION_SCALAR,	PrVForceRange);
	m_Criteria.AddDouble	(CRITERIA_ID_FORCEI_RANGE,		UTL_CRITERION_SCALAR,	PrIForceRange);
	m_Criteria.AddDouble	(CRITERIA_ID_CONFIG_I,			UTL_CRITERION_SCALAR,	PrConfigI);
	m_Criteria.AddDouble	(CRITERIA_ID_MEASURE_VRANGE,	UTL_CRITERION_SCALAR,	PrMeasureVRange);
	m_Criteria.AddDouble	(CRITERIA_ID_MEASURE_VRANGE_CACHE,	UTL_CRITERION_SCALAR,	PrMeasureVRange);
	m_Criteria.AddDouble	(CRITERIA_ID_MEASURE_IRANGE,	UTL_CRITERION_SCALAR,	PrMeasureIRange);
	m_Criteria.AddDouble	(CRITERIA_ID_MEASURE_IRANGE_CACHE,	UTL_CRITERION_SCALAR,	PrMeasureIRange);
	m_Criteria.AddUnsigned	(CRITERIA_ID_MEASURE_SAMPLES,	UTL_CRITERION_CONSTANT,	PrMeasureSamples, 				DEFAULT_MEASURE_SAMPLES);
	m_Criteria.AddUnsigned	(CRITERIA_ID_MEASURE_AVGCOUNT,	UTL_CRITERION_CONSTANT,	PrMeasureSamplesAverageCount, 	DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
	m_Criteria.AddDouble	(CRITERIA_ID_MEASURE_DELAY,		UTL_CRITERION_CONSTANT,	PrMeasureDelay, 				MEASURE_DELAY);
	m_Criteria.AddDouble	(CRITERIA_ID_MEASURE_INVALID,	UTL_CRITERION_CONSTANT,	PrMeasureInvalid, 				DEFAULT_INVALID_MEASURE_VALUE);
}

void HDVI_PR_MEASURE_INITIALIZE::Write(const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("MEASURE_INITIALIZE::Write", __FILE__, __LINE__, "M1D");
#endif

  /*
  "	Number of samples - 1
  "	Inter-sample delay - 0s
  "	Measure filter type - FILTER_BYPASS
  "	Measure range - maximum open
  "	Invalid measure value - 2e33
  */
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  int val(value);

	// arrays to feed the serializer
	FloatM1D instr_mv_range(pins.GetNumPins());
	FloatM1D instr_mi_range(pins.GetNumPins());
	// pin and range iterators
	utl_IPinMLIter piter;
	utl_IRWFloatM1DIter instr_mv_range_iter (instr_mv_range, piter);
	utl_IRWFloatM1DIter instr_mi_range_iter (instr_mi_range, piter);

	unsigned int gangMultiplier = 0;

	// build 2 sets of measure ranges to feed into the serializer
	for (piter = pins.Begin(); !piter.End(); piter++)
	{
		int const inst 				= (*piter).GetInstance();
		double 	fv_range 			= PrVForceRange->GetCache(inst);
		double 	fi_range 			= PrIForceRange->GetCache(inst);
		double 	mv_range 			= PrMeasureVRange->GetCache(inst);
		double 	mi_range 			= PrMeasureIRange->GetCache(inst);
		VI_MEASURE_TYPE	measType	= (VI_MEASURE_TYPE)PrMeasureType->GetCache(inst);
		VI_FORCE_TYPE	forceType	= (VI_FORCE_TYPE)PrForceType->GetCache(inst);

		if((forceType == VI_FORCE_V) && (measType == VI_MEASURE_V))
		{
			*instr_mv_range_iter	= fv_range; // use the same range as the force range
			*instr_mi_range_iter	= mi_range; // dont change it
		}
		else if((forceType == VI_FORCE_I) && (measType == VI_MEASURE_I))
		{
			*instr_mv_range_iter	= mv_range; // dont change it
			*instr_mi_range_iter	= fi_range; // use the same range as the force range
		}
		else
		{
			// no need to match the force range, use the default range
			if (measType == VI_MEASURE_V)
			{
				*instr_mv_range_iter	= DEFAULT_VRANGE; // default VRange
				*instr_mi_range_iter	= mi_range; // dont change it
			}
			else if(measType == VI_MEASURE_I)
			{
				gangMultiplier 			= static_cast<unsigned int>(static_cast<int>(PrConfigI->GetCache(inst) / MAX_CURRENT));
				*instr_mv_range_iter	= mv_range; // dont change it
				*instr_mi_range_iter	= gangMultiplier * DEFAULT_IRANGE; // default IRange
			}
		}
	}

	// Create the serializer object by giving it a reference to the criteria
	// and hand it the user M1D values:
	UTL_SERIALIZER serializer (pins, m_Criteria, false);
	// set the ranges
	serializer.SetDouble 	(CRITERIA_ID_MEASURE_VRANGE,	instr_mv_range);
	serializer.SetDouble 	(CRITERIA_ID_MEASURE_IRANGE,	instr_mi_range);

	UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter)
	{
		// Get values from the serializer iterator. The New values are the input
		// parameters and the Old values are the previous settings from the
		// property cache.
		double	vMeasRange_New			= iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_VRANGE);
		double	iMeasRange_New			= iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_IRANGE);
		double	vMeasRange_Old			= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_VRANGE_CACHE);
		double	iMeasRange_Old			= iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_IRANGE_CACHE);
		double	configI					= iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
		VI_MEASURE_TYPE	measType		= (VI_MEASURE_TYPE)iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE);
		VI_SOURCE_TYPE	source			= (VI_SOURCE_TYPE)iter.GetOldIntValue(CRITERIA_ID_SOURCE_TYPE);
		csc::SignalID	sigrefID		= iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());

		gangMultiplier = (static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

		if (source == VI_SOURCE_PAS)
		{
			UTL_ReportError(
				UTL_ERR_INVALID_CONTEXT,
				"Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_INITIALIZE)",
				*propMgr->GetCurrentPins(),
				NO_SITES,
				VISourceS(source),
				__FILE__,
				__LINE__);
			return;
		}

		// determine if measure range is changed.
		double const oldMeasRange((measType == VI_MEASURE_V) ? vMeasRange_Old : iMeasRange_Old);
		double const actualMeasRange((measType == VI_MEASURE_V) ? vMeasRange_New : iMeasRange_New);
		bool const isMeasRangeChanged(oldMeasRange != actualMeasRange);

		try
		{
		    if (instrument != NULL)
			setMeasInit(
				instrument,
				sigrefID,
				measType,
				actualMeasRange,
				isMeasRangeChanged,
				gangMultiplier);
		}
		UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
			propMgr->GetPropertyName(VI_PR_MEASURE_INITIALIZE), IntS(val))
	}
}

void HDVI_PR_MEASURE_INITIALIZE::setMeasInit(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_MEASURE_TYPE measType,
  double actualMeasRange,
  bool isMeasRangeChanged,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasInit for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_INITIALIZE::setMeasInit(): Before set limit", instrument, sigrefID, gangMultiplier);
#endif

  instrument->disconnectDiffMeasPair(sigrefID);
  instrument->clearMeasureMemory(sigrefID);
  instrument->setSampleAverageCount(sigrefID, DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
  if (isMeasRangeChanged) {
    if (measType == VI_MEASURE_V) {
      instrument->setVLimitHi(sigrefID, actualMeasRange, actualMeasRange);
    } else {
      double const irange(actualMeasRange / gangMultiplier);
      instrument->setILimitHi(sigrefID, irange, irange);
    }
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_INITIALIZE::setMeasInit(): After set limit", instrument, sigrefID, gangMultiplier);
#endif
}

/////////////////////////////////////////
// class HDVI_PR_MEASURE_CLEAR
/////////////////////////////////////////

void HDVI_PR_MEASURE_CLEAR::Write(const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("MEASURE_CLEAR::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  int val(value);
  utl_IPinMLIter pinItr;

  csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
  try {
      if (instrument != NULL)
    instrument->clearMeasureMemory(sigrefID);
  }
  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, UTL_VOID)

  // get signal per pin
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
  }
}

/////////////////////////////////////////
// class HDVI_PR_MEASURE_IRANGE
/////////////////////////////////////////

void HDVI_PR_MEASURE_IRANGE::GetConstraints(const utl_IPinML& pins, FloatM1D& min, FloatM1D& max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);
  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    // need to adjust max/min to support ganged mode
    *maxItr = PrConfigI->GetCache((*pinItr).GetInstance());
    *minItr = -(*maxItr);
  }
}

void HDVI_PR_MEASURE_IRANGE::Read (const utl_IPinML& pins, FloatM1D& range)
{
    utl_IPinMLIter pinItr;
    utl_IRWFloatM1DIter rangeItr(range, pinItr);
    
    for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
      int instance = pinItr->GetInstance(); 
      if (GetCache(instance) <= CSCHDVI::VIS_IRANGE_8mA and PrDynamicGangingEnable->GetCache(instance))
         *rangeItr = GetCache(instance)/gangMultiplierMap[instance];
      else 
         *rangeItr = GetCache(instance);
   }
}

void  HDVI_PR_MEASURE_IRANGE::SetCache(int instance,  const double range)
{
    PrMeasureIRangeCache->SetCache(instance, range);
}

double HDVI_PR_MEASURE_IRANGE::GetCache(int instance) const
{
    return PrMeasureIRangeCache->GetCache(instance);
}

bool HDVI_PR_MEASURE_IRANGE::IsRedundant(int instance, const double& range) const
{
    return PrMeasureIRangeCache->IsRedundant(instance, range);
}

/////////////////////////////////////////
// class HDVI_PR_READ_MEASURE_AVERAGE
/////////////////////////////////////////

void HDVI_PR_READ_MEASURE_AVERAGE::Read (const utl_IPinML& pins, FloatM1D& results)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("READ_MEASURE_AVERAGE::Read", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a ReadMeasureAverage for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter   resultItr(results, pinItr);

#ifdef HW_DEBUG
  {
    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      int const dmdSite = UTL_DMDSites::getDMDSite(site);
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        readHwStatus(DBG_ALL, "DVI_PR_READ_MEASURE_AVERAGE::Read(): before calling acquire()", instrument, sigrefID);
      }
    }
  }
#endif

  double const timeout(PrTimeout->GetCache());
  Timer timer;
  timer.startTimer(); // reset to current time
  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)PrMeasureMode->GetCache(inst));
      double const invalid(PrMeasureInvalid->GetCache(inst));

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      if (measMode == VI_MEASURE_SAMPLES) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_AVERAGE when calling VI.ReadMeasureAverage.",
          *pinItr,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        instrument->clearMeasureMemory(sigrefID);
        continue;
      }

      try {
#ifdef HW_DEBUG
        readHwStatus(DBG_ALL, "DVI_PR_READ_MEASURE_AVERAGE::Read(): after acquire()", instrument, sigrefID);
#endif
        csc::UINT32 capturedCount = PrCapturedCount->GetCache(inst);
        bool timeoutStatus(false);
        if (INVALID_CAPTURED_SAMPLE_COUNT == capturedCount) {
          unsigned int samples(PrMeasureSamples->GetCache(inst));
          VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
          CONNECT_STATE const trigStartStatus(PrMeasureTrigStatusStart->GetCache(inst));
          CONNECT_STATE const trigStepStatus(PrMeasureTrigStatusStep->GetCache(inst));
          if (trigStartStatus == CONNECT_ON ||
              (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF))
          if (measMode == VI_MEASURE_AVERAGE && trigStepStatus == CONNECT_OFF)
            samples = MIN_MEASURE_SAMPLES;
          timeoutStatus = waitForMeasure(instrument, sigrefID, inst, samples, timeout, timer, capturedCount);
        }
        if (!timeoutStatus && capturedCount > 0) {
          instrument->acquire(sigrefID);
          std::vector<double> values;
          instrument->getCapturedDataBySite(sigrefID, dmdSite, values);
          if (!isSim())
          {
            int const dataSize(values.size());
            if (capturedCount >= MIN_MEASURE_SAMPLES && dataSize >= MIN_MEASURE_SAMPLES) {
              *resultItr = values[0]; // average by HW (or FPGA)
            } else {
              *resultItr = invalid;
            }
          } else {
            *resultItr = 0.0;
          }
        } else {
          // fill in the result with invalid measured value if any error (either timeout or capturedCount <= 0)
          *resultItr = invalid;
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
    }//pinItr
  }//site
}//read

/////////////////////////////////////////
// class HDVI_PR_READ_MEASURE_SAMPLES
/////////////////////////////////////////

void HDVI_PR_READ_MEASURE_SAMPLES::Read(const utl_IPinML& pins, FloatM2D& results)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("READ_MEASURE_SAMPLES::Read", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a ReadMeasureSamples for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;
  int const totalDataSize(results.GetSize(1));

  double const timeout(PrTimeout->GetCache());
  Timer timer;
  timer.startTimer(); // reset to current time
  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);

    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      int const pinIdx((*pinItr).GetPinIndex());

      VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)PrMeasureMode->GetCache(inst));

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      if (measMode == VI_MEASURE_AVERAGE) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_SAMPLES when calling VI.ReadMeasureSamples.",
          *pinItr,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        instrument->clearMeasureMemory(sigrefID);
        continue;
      }
      unsigned int measSamples(PrMeasureSamples->GetCache(inst));
      double const invalid(PrMeasureInvalid->GetCache(inst));

      if (measSamples > totalDataSize) {
        measSamples = totalDataSize;
      }
      double *resultPtr, *resultEnd;
      FloatS2DRef tmpRef = results[site];
      tmpRef.GetPointers(resultPtr, resultEnd);
      resultPtr += (pinIdx * measSamples);

      try {
        csc::UINT32 capturedCount = PrCapturedCount->GetCache(inst);
        bool timeoutStatus(false);
        if (INVALID_CAPTURED_SAMPLE_COUNT == capturedCount) {
          unsigned int samples(PrMeasureSamples->GetCache(inst));
          VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
          CONNECT_STATE const trigStartStatus(PrMeasureTrigStatusStart->GetCache(inst));
          CONNECT_STATE const trigStepStatus(PrMeasureTrigStatusStep->GetCache(inst));
          if (trigStartStatus == CONNECT_ON ||
              (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF))
          if (measMode == VI_MEASURE_AVERAGE && trigStepStatus == CONNECT_OFF)
            samples = MIN_MEASURE_SAMPLES;
          timeoutStatus = waitForMeasure(instrument, sigrefID, inst, samples, timeout, timer, capturedCount);
        }
        if (!timeoutStatus && capturedCount > 0) {
          instrument->acquire(sigrefID);
          std::vector<double> values;
          instrument->getCapturedDataBySite(sigrefID, dmdSite, values);
          int idx(0);
          if (!isSim()) {
            int const dataSize(values.size());
            if (measSamples <= capturedCount && measSamples <= dataSize) {
              std::vector<double>::const_iterator valueItr(values.begin());
              std::vector<double>::const_iterator end(values.end());
              for ( ; valueItr != end && idx < measSamples; ++idx, ++valueItr) {
                resultPtr[idx] = *valueItr;
              }
            }
            // Note: for the else case, the invalid measure value will be padded in the later lines below
          } else {
            for ( ; idx < measSamples; ++idx)
              resultPtr[idx] = 0.0;
          }
          for ( ; idx < totalDataSize; ++idx) // padded with invalid measured value
            resultPtr[idx] = invalid;
        } else {
          // fill in the result with invalid measured value if any error (either timeout or capturedCount <= 0)
          for (int idx = 0 ; idx < totalDataSize; ++idx)
            resultPtr[idx] = invalid;
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(measSamples),
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
    }//pinItr
  }//site
}

/////////////////////////////////////////
// class HDVI_PR_READ_MEASURE_COUNT
/////////////////////////////////////////

void HDVI_PR_READ_MEASURE_COUNT::Read(const utl_IPinML& pins, UnsignedM1D& results)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("READ_MEASURE_COUNT::Read", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a ReadMeasureCount for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;
  utl_IRWUnsignedM1DIter resultItr(results, pinItr);

  double const timeout(PrTimeout->GetCache());
  Timer timer;
  timer.startTimer(); // reset to current time
  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    int const dmdSite = UTL_DMDSites::getDMDSite(site);
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      VI_MEASURE_MODE const measMode((VI_MEASURE_MODE)PrMeasureMode->GetCache(inst));
      unsigned int const sample(PrMeasureSamples->GetCache(inst));
      double const invalid(PrMeasureInvalid->GetCache(inst)); // TBD: need to use invalid in case of error?

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
          csc::UINT32 capturedCount = PrCapturedCount->GetCache(inst);
          bool timeoutStatus(false);
          if (INVALID_CAPTURED_SAMPLE_COUNT == capturedCount) {
          unsigned int samples(PrMeasureSamples->GetCache(inst));
          VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
          CONNECT_STATE const trigStartStatus(PrMeasureTrigStatusStart->GetCache(inst));
          CONNECT_STATE const trigStepStatus(PrMeasureTrigStatusStep->GetCache(inst));
          if (trigStartStatus == CONNECT_ON ||
              (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF))
          if (measMode == VI_MEASURE_AVERAGE && trigStepStatus == CONNECT_OFF)
            samples = MIN_MEASURE_SAMPLES;
          waitForMeasure(instrument, sigrefID, inst, samples, timeout, timer, capturedCount);
        }
        if (!isSim()) {
          *resultItr = (UnsignedS) capturedCount;
        } else {
          *resultItr = (measMode == VI_MEASURE_AVERAGE) ? MIN_MEASURE_SAMPLES : sample;
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(sample),
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
    }//pinItr
  }//site
}

/////////////////////////////////////////
// class HDVI_PR_MEASURE_SETUP
/////////////////////////////////////////

HDVI_PR_MEASURE_SETUP::HDVI_PR_MEASURE_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  UTL_PROPERTY_STRUCT_PINML(propertyId, usageFlags),
  StartMeasureVCriteria(false),
  StartMeasureICriteria(false),
  MeasureVAverageCriteria(false),
  MeasureIAverageCriteria(false),
  MeasureVSamplesCriteria(false),
  MeasureISamplesCriteria(false),
  SetVRangeCriteria(false),
  SetIRangeCriteria(false),
  SetTypeCriteria(false),
  SetSamplesAvgCountCriteria(false)
{
  // Initialize Criteria IDs for startMeasure, and startAtomicMeasure
  StartMeasureVCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_V);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, PrMeasureMode);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  StartMeasureVCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  StartMeasureVCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_CRITERION_SCALAR, PrMeasureSamplesAverageCount);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_STEP, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_SOURCE, UTL_CRITERION_SCALAR, PrSource);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_VFORCE, UTL_CRITERION_SCALAR, PrVForce);
  StartMeasureVCriteria.AddDouble (CRITERIA_ID_COMP_LOAD, UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, PrCompensationVType);
  StartMeasureVCriteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
  StartMeasureVCriteria.AddBool (CRITERIA_ID_DYNAMIC_GANGING_ENABLE, UTL_CRITERION_SCALAR, PrDynamicGangingEnable);

  StartMeasureICriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_I);
  StartMeasureICriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_SCALAR, PrMeasureMode);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  StartMeasureICriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  StartMeasureICriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_CRITERION_SCALAR, PrMeasureSamplesAverageCount);
  StartMeasureICriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  StartMeasureICriteria.AddInt (CRITERIA_ID_TRIG_STATUS_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
  StartMeasureICriteria.AddInt (CRITERIA_ID_TRIG_STATUS_STEP, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
  StartMeasureICriteria.AddInt (CRITERIA_ID_SOURCE, UTL_CRITERION_SCALAR, PrSource);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_VFORCE, UTL_CRITERION_SCALAR, PrVForce);
  StartMeasureICriteria.AddDouble (CRITERIA_ID_COMP_LOAD, UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  StartMeasureICriteria.AddInt (CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, PrCompensationVType);
  StartMeasureICriteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);
  StartMeasureICriteria.AddBool (CRITERIA_ID_DYNAMIC_GANGING_ENABLE, UTL_CRITERION_SCALAR, PrDynamicGangingEnable);

  // Intialize Criteria ID for measureAvgSamples
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_V);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_AVERAGE);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  MeasureVAverageCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureVAverageCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_CRITERION_SCALAR, PrMeasureSamplesAverageCount);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_STEP, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_SOURCE, UTL_CRITERION_SCALAR, PrSource);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_VFORCE, UTL_CRITERION_SCALAR, PrVForce);
  MeasureVAverageCriteria.AddDouble (CRITERIA_ID_COMP_LOAD, UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, PrCompensationVType);
  MeasureVAverageCriteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);

  MeasureIAverageCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_I);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_AVERAGE);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  MeasureIAverageCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureIAverageCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_CRITERION_SCALAR, PrMeasureSamplesAverageCount);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_STEP, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_SOURCE, UTL_CRITERION_SCALAR, PrSource);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_VFORCE, UTL_CRITERION_SCALAR, PrVForce);
  MeasureIAverageCriteria.AddDouble (CRITERIA_ID_COMP_LOAD, UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, PrCompensationVType);
  MeasureIAverageCriteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);

  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_V);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_SAMPLES);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  MeasureVSamplesCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureVSamplesCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_CRITERION_SCALAR, PrMeasureSamplesAverageCount);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_STEP, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_SOURCE, UTL_CRITERION_SCALAR, PrSource);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_VFORCE, UTL_CRITERION_SCALAR, PrVForce);
  MeasureVSamplesCriteria.AddDouble (CRITERIA_ID_COMP_LOAD, UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, PrCompensationVType);
  MeasureVSamplesCriteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);

  MeasureISamplesCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE, UTL_CRITERION_CONSTANT, PrMeasureType, VI_MEASURE_I);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_MEASURE_MODE, UTL_CRITERION_CONSTANT, PrMeasureMode, VI_MEASURE_SAMPLES);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  MeasureISamplesCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES, UTL_CRITERION_SCALAR, PrMeasureSamples);
  MeasureISamplesCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_CRITERION_SCALAR, PrMeasureSamplesAverageCount);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_FORCE_TYPE, UTL_CRITERION_SCALAR, PrForceType);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_START, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStart);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_TRIG_STATUS_STEP, UTL_CRITERION_SCALAR, PrMeasureTrigStatusStep);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_SOURCE, UTL_CRITERION_SCALAR, PrSource);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_CONFIG_I, UTL_CRITERION_SCALAR, PrConfigI);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE, UTL_CRITERION_SCALAR, PrIForceRange);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE, UTL_CRITERION_SCALAR, PrVForceRange);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_VFORCE, UTL_CRITERION_SCALAR, PrVForce);
  MeasureISamplesCriteria.AddDouble (CRITERIA_ID_COMP_LOAD, UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_COMP_TYPE, UTL_CRITERION_SCALAR, PrCompensationVType);
  MeasureISamplesCriteria.AddInt (CRITERIA_ID_CONNECT_MODE, UTL_CRITERION_SCALAR, PrHsConnectMode);

  // Intialize Criteria ID for setMeasureRange
  SetVRangeCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE_MR, UTL_CRITERION_SCALAR, PrMeasureType);
  SetVRangeCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE_MR, UTL_CRITERION_SCALAR, PrMeasureVRange);
  SetVRangeCriteria.AddInt (CRITERIA_ID_FORCE_TYPE_MR, UTL_CRITERION_SCALAR, PrForceType);
  SetVRangeCriteria.AddInt (CRITERIA_ID_SOURCE_MR, UTL_CRITERION_SCALAR, PrSource);
  SetVRangeCriteria.AddDouble (CRITERIA_ID_CONFIG_I_MR, UTL_CRITERION_SCALAR, PrConfigI);
  SetVRangeCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE_MR, UTL_CRITERION_SCALAR, PrIForceRange);
  SetVRangeCriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE_MR, UTL_CRITERION_SCALAR, PrVForceRange);
  SetVRangeCriteria.AddDouble (CRITERIA_ID_VFORCE_MR, UTL_CRITERION_SCALAR, PrVForce);
  SetVRangeCriteria.AddBool (CRITERIA_ID_DYNAMIC_GANGING_ENABLE_MR, UTL_CRITERION_SCALAR, PrDynamicGangingEnable);

  SetIRangeCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE_MR, UTL_CRITERION_SCALAR, PrMeasureType);
  SetIRangeCriteria.AddDouble (CRITERIA_ID_MEASURE_RANGE_MR, UTL_CRITERION_SCALAR, PrMeasureIRange);
  SetIRangeCriteria.AddInt (CRITERIA_ID_FORCE_TYPE_MR, UTL_CRITERION_SCALAR, PrForceType);
  SetIRangeCriteria.AddInt (CRITERIA_ID_SOURCE_MR, UTL_CRITERION_SCALAR, PrSource);
  SetIRangeCriteria.AddDouble (CRITERIA_ID_CONFIG_I_MR, UTL_CRITERION_SCALAR, PrConfigI);
  SetIRangeCriteria.AddDouble (CRITERIA_ID_IFORCE_RANGE_MR, UTL_CRITERION_SCALAR, PrIForceRange);
  SetIRangeCriteria.AddDouble (CRITERIA_ID_VFORCE_RANGE_MR, UTL_CRITERION_SCALAR, PrVForceRange);
  SetIRangeCriteria.AddDouble (CRITERIA_ID_VFORCE_MR, UTL_CRITERION_SCALAR, PrVForce);
  SetIRangeCriteria.AddBool (CRITERIA_ID_DYNAMIC_GANGING_ENABLE_MR, UTL_CRITERION_SCALAR, PrDynamicGangingEnable);

  // Initialize Criteria ID for setMeasureType
  SetTypeCriteria.AddInt (CRITERIA_ID_MEASURE_TYPE_MT, UTL_CRITERION_SCALAR, PrMeasureType);
  SetTypeCriteria.AddInt (CRITERIA_ID_FORCE_TYPE_MT, UTL_CRITERION_SCALAR, PrForceType);
  SetTypeCriteria.AddInt (CRITERIA_ID_SOURCE_MT, UTL_CRITERION_SCALAR, PrSource);

  // Initialize Criteria ID for setMeasureSamplesAverageCount
  SetSamplesAvgCountCriteria.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT_MSAC, UTL_CRITERION_SCALAR, PrMeasureSamplesAverageCount);
  SetSamplesAvgCountCriteria.AddInt (CRITERIA_ID_SOURCE_MSAC, UTL_CRITERION_SCALAR, PrSource);
}

bool HDVI_PR_MEASURE_SETUP::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  switch (st.Task) {
  case UTL_VI_MEASURE_START_TASK:
  case UTL_VI_MEASURE_START_DIFF_TASK: {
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
  case UTL_VI_ATOMIC_MEASURE_START_TASK:
  case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK: {
    VIMeasureTypeM1D measType( pins.GetNumPins(), VIMeasureTypeM(st.MeasType));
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
    if (!propMgr->ValidateProperty(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, pins, st.SamplesAverageCount))
      return false;
    break;
  case UTL_VI_MEASURE_FILTER_TASK:
  case UTL_VI_MEASURE_DELAY_TASK:
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
  case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
  case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK:
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    break;
  default:
    //should never reach here
    UTL_ReportError(
      UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HDVI_PR_MEASURE_SETUP)",
      *propMgr->GetCurrentPins(),
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return false;
  }
  return true;
}

void HDVI_PR_MEASURE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("MEASURE_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  const UTL_VI_MEASURE_SETUP_STRUCT& st = (const UTL_VI_MEASURE_SETUP_STRUCT&)value;
  utl_IPinMLIter pinItr, refPinItr;

  switch (st.Task) {
  case UTL_VI_MEASURE_START_DIFF_TASK: {
    // make sure the ref pins have correct measure type and range before startMeasure
    utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
    refPins.SetFilter(VI_HDVI_DRIVER::GetHardwareType());
    setMeasureType(refPins, VI_MEASURE_V);
    startMeasure(pins, st, VI_MEASURE_V);
    break;
  }
  case UTL_VI_MEASURE_START_TASK:
    // make sure VI_MEASURE_VDIFF is converted to vI_MEASURE_V
    startMeasure(pins, st, (st.MeasType.GetScalarValue() == VI_MEASURE_I ? VI_MEASURE_I : VI_MEASURE_V));
    break;
  case UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK: {
    // make sure the ref pins have correct measure type and range before startMeasure
    utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
    refPins.SetFilter(VI_HDVI_DRIVER::GetHardwareType());
    setMeasureType(refPins, VI_MEASURE_V);
    startAtomicMeasure(pins, st, VI_MEASURE_V);
    break;
  }
  case UTL_VI_ATOMIC_MEASURE_START_TASK:
    // make sure VI_MEASURE_VDIFF is converted to vI_MEASURE_V
    startAtomicMeasure(pins, st, (st.MeasType.GetScalarValue() == VI_MEASURE_I ? VI_MEASURE_I : VI_MEASURE_V));
    break;
  case UTL_VI_MEASURE_VRANGE_TASK:
  case UTL_VI_MEASURE_IRANGE_TASK:
    setMeasureRange(pins, st);
    break;
  case UTL_VI_MEASURE_SAMPLES_TASK:
    setMeasureSamples(pins, st);
    break;
  case UTL_VI_MEASURE_SAMPLES_AVERAGE_COUNT_TASK:
    setMeasureSamplesAverageCount(pins, st);
    break;
  case UTL_VI_MEASURE_VDIFF_AVERAGE_TASK:
  case UTL_VI_MEASURE_VDIFF_SAMPLES_TASK: {
    // make sure the ref pins have correct measure type and range before startMeasure
    utl_IPinML refPins(UTL_GetInternalPinML(st.RefPins));
    refPins.SetFilter(VI_HDVI_DRIVER::GetHardwareType());
    setMeasureType(refPins, VI_MEASURE_V);
    measureAvgSamples(pins, st, VI_MEASURE_V);
    break;
  }
  case UTL_VI_MEASURE_VAVERAGE_TASK:
  case UTL_VI_MEASURE_VSAMPLES_TASK:
    measureAvgSamples(pins, st, VI_MEASURE_V);
    break;
  case UTL_VI_MEASURE_IAVERAGE_TASK:
  case UTL_VI_MEASURE_ISAMPLES_TASK:
    measureAvgSamples(pins, st, VI_MEASURE_I);
    break;
  case UTL_VI_MEASURE_DELAY_TASK:
  case UTL_VI_MEASURE_FILTER_TASK:
    // no-op: not supported but no fault
    break;
  default:
    break;
  }//switch
}//write

void HDVI_PR_MEASURE_SETUP::startMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st,
  VI_MEASURE_TYPE const measType)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a startMeasure for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr, refPinItr;
  bool const isMeasDiff(st.Task == UTL_VI_MEASURE_START_DIFF_TASK ? true : false);
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  bool const isValidSamplesAverageCount(st.SamplesAverageCount != UTL_VOID);

  if (!isMeasDiff && !noPteForMeasure) {
    UTL_SERIALIZER serializer (pins, measType == VI_MEASURE_V ? StartMeasureVCriteria : StartMeasureICriteria, false);
    serializer.SetInt (CRITERIA_ID_MEASURE_MODE, st.MeasMode);
    serializer.SetDouble (CRITERIA_ID_MEASURE_RANGE, st.Range);
    serializer.SetUnsigned (CRITERIA_ID_MEASURE_SAMPLES, st.Samples);
    if (isValidSamplesAverageCount)
      serializer.SetUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT, st.SamplesAverageCount);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
    {
      VI_SOURCE_TYPE const source = (VI_SOURCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SOURCE);
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
      VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
      CONNECT_STATE trigStartStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_START);
      CONNECT_STATE trigStepStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_STEP);
      bool const dynamicGangingEnable = iter.GetOldBoolValue(CRITERIA_ID_DYNAMIC_GANGING_ENABLE);
      double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
      unsigned int const measSamples = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
      unsigned int samplesAverageCount(DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
      if (isValidSamplesAverageCount)
        samplesAverageCount = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT);
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double actualMeasRange(measRange);
      if (!promoteMeasRange(measType, measRange, actualMeasRange, gangMultiplier, dynamicGangingEnable))
        return;

      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else if (actualMeasRange < actualForceRange) {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }
      if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        return;
      }

      unsigned int biggestNumOfAdcPins(1);
      std::map<unsigned int, std::map<unsigned int, unsigned int> > numOfAdcPinsMap;
      unsigned int measFieldModified(0);
      bool isDone(false);
      utl_IPinML ipins(iter.GetIPinML());
      for (pinItr = ipins.Begin(); !pinItr.End() && !isDone; ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (biggestNumOfAdcPins < MAX_ADC_PINS) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          unsigned int & numOfAdcPins(numOfAdcPinsMap[slot][chan/MAX_ADC_PINS]);
          if (++numOfAdcPins > biggestNumOfAdcPins)
            biggestNumOfAdcPins = numOfAdcPins;
        }
        if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
          checkCache(
            inst,
            measType,
            measMode,
            actualMeasRange,
            measSamples,
            samplesAverageCount,
            measFieldModified); 
        if (!((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS) && biggestNumOfAdcPins >= MAX_ADC_PINS)
          isDone = true;
      }

      double settlingDelay(0.0); // in micro second
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        getFvSettlingTime(
          0,
          iter.GetOldDoubleValue(CRITERIA_ID_VFORCE),
          actualForceRange,
          actualMeasRange,
          iter.GetOldDoubleValue(CRITERIA_ID_COMP_LOAD),
          (UTL::VI_COMPENSATION_TYPE) iter.GetOldIntValue(CRITERIA_ID_COMP_TYPE),
          settlingDelay);
      }
      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID = iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
      try {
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
          samplesAverageCount,
          trigStartStatus,
          trigStepStatus,
          biggestNumOfAdcPins, // only use this delay when not in sync trigger
          settlingDelay,
          measFieldModified,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);
        // Need to update the cache AFTER a successful write to the hw
        utl_IPinML ipins(iter.GetIPinML());
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          if (measType == VI_MEASURE_I && gangMultiplier > 1) {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            instrument->setGangFlag(sigrefID, flag);
          }
          PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
          updateCache(
            inst,
            measType,
            measMode,
            actualMeasRange,
            measSamples,
            samplesAverageCount,
            measFieldModified);
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
        propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), st.Range)
    }

    for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
    {
      VI_SOURCE_TYPE const source = (VI_SOURCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SOURCE);;
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
      VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
      CONNECT_STATE trigStartStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_START);
      CONNECT_STATE trigStepStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_STEP);
      bool const dynamicGangingEnable = iter.GetOldBoolValue(CRITERIA_ID_DYNAMIC_GANGING_ENABLE);
      double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
      unsigned int const measSamples = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
      unsigned int samplesAverageCount(DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
      if (isValidSamplesAverageCount)
        samplesAverageCount = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT);
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double actualMeasRange(measRange);
      if (!promoteMeasRange(measType, measRange, actualMeasRange, gangMultiplier, dynamicGangingEnable))
        return;

      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else if (actualMeasRange < actualForceRange) {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }
      if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        return;
      }

      unsigned int biggestNumOfAdcPins(1);
      unsigned int measFieldModified(0);
      int const inst((iter.GetPinSRec()).GetInstance());
      if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
        checkCache(
          inst,
          measType,
          measMode,
          actualMeasRange,
          measSamples,
          samplesAverageCount,
          measFieldModified); 

      double settlingDelay(0.0); // in micro second
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        getFvSettlingTime(
          0,
          iter.GetOldDoubleValue(CRITERIA_ID_VFORCE),
          actualForceRange,
          actualMeasRange,
          iter.GetOldDoubleValue(CRITERIA_ID_COMP_LOAD),
          (UTL::VI_COMPENSATION_TYPE) iter.GetOldIntValue(CRITERIA_ID_COMP_TYPE),
          settlingDelay);
      }
      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(iter.GetPinSRec()));
      try {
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
          samplesAverageCount,
          trigStartStatus,
          trigStepStatus,
          biggestNumOfAdcPins, // only use this delay when not in sync trigger
          settlingDelay,
          measFieldModified,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);
        // Need to update the cache AFTER a successful write to the hw
        if (measType == VI_MEASURE_I && gangMultiplier > 1) {
          instrument->setGangFlag(sigrefID, flag);
        }
        PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
        updateCache(
          inst,
          measType,
          measMode,
          actualMeasRange,
          measSamples,
          samplesAverageCount,
           measFieldModified);
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
        propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), st.Range)
    }
  } else {
    utl_IPinML refPins;
    if (isMeasDiff) {
       refPins = UTL_GetInternalPinML(st.RefPins);
       refPins.SetFilter(VI_HDVI_DRIVER::GetHardwareType());
    }
    VIForceTypeM1D forceTypes;
    bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
    ConnectStateM1D trigStartStatuses;
    bool const isSameTrigStartStatus(PrMeasureTrigStatusStart->GetScalar(pins, trigStartStatuses));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PrMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses));
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));
    FloatM1D configIs;
    bool const isSameConfigI(PrConfigI->GetScalar(pins, configIs));
    FloatM1D vForceRanges;
    bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
    FloatM1D iForceRanges;
    bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));
    bool const isValidSamplesAverageCount(st.SamplesAverageCount != UTL_VOID);
    FloatM1D vForces;
    bool const isSameVForce(PrVForce->GetScalar(pins, vForces));
    VICompensationTypeM1D compTypes;
    bool const isSameCompType(PrCompensationVType->GetScalar(pins, compTypes));
    FloatM1D compLoads;
    bool const isSameCompLoad(PrCompensationVCLoad->GetScalar(pins, compLoads));
    VIConnectModeM1D connectModes;
    bool const isSameConnectMode(PrHsConnectMode->GetScalar(pins, connectModes));

    if (isSameForceType            &&
        isSameTrigStartStatus      &&
        isSameTrigStepStatus       &&
        isSameSource               &&
        isSameConfigI              &&
        isSameConnectMode          &&
        st.MeasMode.GetDataConfig() == SV_SCALAR_S &&
        st.Range.GetDataConfig()    == SV_SCALAR_S &&
        st.Samples.GetDataConfig()  == SV_SCALAR_S &&
        (!isValidSamplesAverageCount || isValidSamplesAverageCount && st.SamplesAverageCount.GetDataConfig() == SV_SCALAR_S))
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      VI_SOURCE_TYPE const source(sources.GetScalarValue());
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      VI_FORCE_TYPE const    forceType(forceTypes.GetScalarValue());
      VI_MEASURE_MODE const  measMode(st.MeasMode.GetScalarValue());
      CONNECT_STATE const    trigStartStatus(trigStartStatuses.GetScalarValue());
      CONNECT_STATE const    trigStepStatus(trigStepStatuses.GetScalarValue());
      VI_CONNECT_MODE const  connectMode(connectModes.GetScalarValue());
      double const      measRange(st.Range.GetScalarValue());
      unsigned int const  measSamples(st.Samples.GetScalarValue());
      unsigned int        samplesAverageCount(DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
      if (isValidSamplesAverageCount)
        samplesAverageCount = st.SamplesAverageCount.GetScalarValue();
      double const configI(configIs.GetScalarValue());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double actualMeasRange(measRange);
      if (!promoteMeasRange(measType, measRange, actualMeasRange, gangMultiplier))
        return;
    
      double actualForceRange(0.0);
      bool isSameForceRange(true);
      if (forceType == VI_FORCE_I) {
        if (isSameIForceRange)
          actualForceRange = iForceRanges.GetScalarValue();
        else
          isSameForceRange = false;
      } else {
        if (isSameVForceRange)
          actualForceRange = vForceRanges.GetScalarValue();
        else
          isSameForceRange = false;
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType && isSameForceRange) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else if (actualMeasRange < actualForceRange) {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }
      if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        return;
      }
      unsigned int biggestNumOfAdcPins(1);
      std::map<unsigned int, std::map<unsigned int, unsigned int> > numOfAdcPinsMap;
      unsigned int measFieldModified(0);
      bool isDone(false);
      for (pinItr = pins.Begin(); !pinItr.End() && !isDone; ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (biggestNumOfAdcPins < MAX_ADC_PINS) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          unsigned int & numOfAdcPins(numOfAdcPinsMap[slot][chan/MAX_ADC_PINS]);
          if (++numOfAdcPins > biggestNumOfAdcPins)
            biggestNumOfAdcPins = numOfAdcPins;
        }
        if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
          checkCache(
            inst,
            measType,
            measMode,
            actualMeasRange,
            measSamples,
            samplesAverageCount,
            measFieldModified); 
        if (!((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS) && biggestNumOfAdcPins >= MAX_ADC_PINS)
          isDone = true;
      }

      double settlingDelay(0); // in micro second
      bool isSameSettingDelay(true);
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        if (isSameForceRange && isSameVForce && isSameCompType && isSameCompLoad) {
          getFvSettlingTime(
            0,
            vForces.GetScalarValue(),
            actualForceRange,
            actualMeasRange,
            compLoads.GetScalarValue(),
            compTypes.GetScalarValue(),
            settlingDelay);
        } else {
          isSameSettingDelay = false;
        }
      }
      if (isSameForceRange && isSameSettingDelay) {
        // get signal per pingroup (for this instrument only)
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
        try {
          if (isMeasDiff) {
            csc::SignalID refSigrefID(UTL_DMDGetSignalID(refPins, VI_HDVI_DRIVER::GetHardwareType())); 
            setMeasure(
              instrument,
              sigrefID,
              refSigrefID,
              pins,
              forceType,
              measType,
              measMode,
              measMethod,
              actualMeasRange,
              measSamples,
              samplesAverageCount,
              trigStartStatus,
              trigStepStatus,
              biggestNumOfAdcPins, // only use this delay when not in sync trigger
              settlingDelay,
              measFieldModified,
              gangMultiplier);
          } else {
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
              samplesAverageCount,
              trigStartStatus,
              trigStepStatus,
              biggestNumOfAdcPins, // only use this delay when not in sync trigger
              settlingDelay,
              measFieldModified,
              gangMultiplier);
          }
          bool flag(false);
          instrument->getGangFlag(sigrefID, flag);
          // Need to update the cache AFTER a successful write to the hw
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            if (measType == VI_MEASURE_I && gangMultiplier > 1) {
              csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
              instrument->setGangFlag(sigrefID, flag);
            }
            PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
            updateCache(
              inst,
              measType,
              measMode,
              actualMeasRange,
              measSamples,
              samplesAverageCount,
              measFieldModified);
          }
        }
        // TBD: need to re-work on the errors
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
          propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), st.Range)
      } else {
        utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
        utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);
        utl_IRFloatM1DIter vForceItr(vForces, pinItr);
        utl_IREnumM1DIter  compTypeItr(compTypes, pinItr);
        utl_IRFloatM1DIter compLoadItr(compLoads, pinItr);

        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          // iterate pins for a site
          if (isMeasDiff)
            refPinItr = refPins.Begin(site);
          for (pinItr = pins.Begin(site); !pinItr.End() && (!isMeasDiff || !refPinItr.End()); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            actualForceRange = (forceType == VI_FORCE_V) ? *vForceRangeItr : *iForceRangeItr;
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache(inst));
            if (isSameForceMeasType) {
              if (actualMeasRange > actualForceRange) {
                if (connectMode != VI_MODE_VM) {
                  StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
                  StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
                  UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "Measure range is out of force range.", 
                    *pinItr,
                    "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
                    "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
                    "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
                    __FILE__,
                    __LINE__);
                  return;
                }
              } else {
                // promote the measure range to force range
                actualMeasRange = actualForceRange;
              }
            }
            if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
              getFvSettlingTime(
                0,
                *vForceItr,
                actualForceRange,
                actualMeasRange,
                *compLoadItr,
                ((VI_COMPENSATION_TYPE) *compTypeItr),
                settlingDelay);
            }

            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              if (isMeasDiff) {
                csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
                setMeasure(
                  instrument,
                  sigrefID,
                  refSigrefID,
                  forceType,
                  measType,
                  measMode,
                  actualMeasRange,
                  measSamples,
                  samplesAverageCount,
                  trigStartStatus,
                  trigStepStatus,
                  1, // use this delay when not in sync trigger
                  settlingDelay,
                  measFieldModified,
                  gangMultiplier);
              } else {
                setMeasure(
                  instrument,
                  sigrefID,
                  forceType,
                  measType,
                  measMode,
                  actualMeasRange,
                  measSamples,
                  samplesAverageCount,
                  trigStartStatus,
                  trigStepStatus,
                  1, // use this delay when not in sync trigger
                  settlingDelay,
                  measFieldModified,
                  gangMultiplier);
              }
              PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
              if (measFieldModified)
                updateCache(
                  inst,
                  measType,
                  measMode,
                  actualMeasRange,
                  measSamples,
                  samplesAverageCount,
                  measFieldModified);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
              propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), FloatS(measRange))
            if (isMeasDiff)
              ++refPinItr;
          }
        }
      }
    } else {
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IREnumM1DIter     forceTypeItr(forceTypes, pinItr);
      utl_IREnumM1DIter     trigStartStatusItr(trigStartStatuses, pinItr);
      utl_IREnumM1DIter     trigStepStatusItr(trigStepStatuses, pinItr);
      utl_IREnumM1DIter     measModeItr(st.MeasMode, pinItr);
      utl_IRFloatM1DIter    measRangeItr(st.Range, pinItr);
      utl_IRUnsignedM1DIter measSamplesItr(st.Samples, pinItr);
      utl_IRUnsignedM1DIter samplesAverageCountItr(st.SamplesAverageCount, pinItr);

      utl_IREnumM1DIter  sourceItr(sources, pinItr);
      utl_IRFloatM1DIter configIItr(configIs, pinItr);
      utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
      utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);
      utl_IRFloatM1DIter vForceItr(vForces, pinItr);
      utl_IREnumM1DIter  compTypeItr(compTypes, pinItr);
      utl_IRFloatM1DIter compLoadItr(compLoads, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        if (isMeasDiff) {
           refPinItr = refPins.Begin(site); 
        }
        for (pinItr = pins.Begin(site); !pinItr.End() && (!isMeasDiff || !refPinItr.End()); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
          if (source == VI_SOURCE_PAS) {
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
              *pinItr,
              VISourceS(source),
              __FILE__,
              __LINE__);
            return;
          }

          VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache(inst));
          VI_FORCE_TYPE const    forceType((VI_FORCE_TYPE)(*forceTypeItr));
          VI_MEASURE_MODE const  measMode((VI_MEASURE_MODE)(*measModeItr));
          CONNECT_STATE const    trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
          CONNECT_STATE const    trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
          double const      measRange(*measRangeItr);
          unsigned int const  measSamples(*measSamplesItr);
          unsigned int        samplesAverageCount(DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);
          if (isValidSamplesAverageCount)
            samplesAverageCount = *samplesAverageCountItr;
          double const configI(*configIItr);
          unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

          double actualMeasRange(measRange);
          if (!promoteMeasRange(measType, measRange, actualMeasRange, gangMultiplier))
            return;
        
          double const vForceRange(*vForceRangeItr);
          double const iForceRange(*iForceRangeItr);
          double       actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

          bool const isSameForceMeasType(
            (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
            (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
          if (isSameForceMeasType) {
            if (actualMeasRange > actualForceRange) {
              if (connectMode != VI_MODE_VM) {
                StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
                StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
                UTL_ReportError(
                  UTL_ERR_PARAMETER_OUT_OF_RANGE,
                  "Measure range is out of force range.", 
                  *pinItr,
                  "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
                  "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
                  "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
                  __FILE__,
                  __LINE__);
                return;
              }
            } else {
              // promote the measure range to force range
              actualMeasRange = actualForceRange;
            }
          }

          if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
              *pinItr,
              VIMeasureModeS(measMode),
              __FILE__,
              __LINE__);
            return;
          }
          unsigned int measFieldModified(0);
          checkCache(
            inst,
            measType,
            measMode,
            actualMeasRange,
            measSamples,
            samplesAverageCount,
            measFieldModified);

          double settlingDelay(0); // in micro second
          if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V)
            getFvSettlingTime(
              0,
              *vForceItr,
              actualForceRange,
              actualMeasRange,
              *compLoadItr,
              ((VI_COMPENSATION_TYPE) *compTypeItr),
              settlingDelay);

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (isMeasDiff) {
              csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
              setMeasure(
                instrument,
                sigrefID,
                refSigrefID,
                forceType,
                measType,
                measMode,
                actualMeasRange,
                measSamples,
                samplesAverageCount,
                trigStartStatus,
                trigStepStatus,
                1, // use this delay when not in sync trigger
                settlingDelay,
                measFieldModified,
                gangMultiplier);
            } else {
              setMeasure(
                instrument,
                sigrefID,
                forceType,
                measType,
                measMode,
                actualMeasRange,
                measSamples,
                samplesAverageCount,
                trigStartStatus,
                trigStepStatus,
                1, // use this delay when not in sync trigger
                settlingDelay,
                measFieldModified,
                gangMultiplier);
            }
            PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
            if (measFieldModified)
              updateCache(
                inst,
                measType,
                measMode,
                actualMeasRange,
                measSamples,
                samplesAverageCount,
                measFieldModified);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
            propMgr->GetPropertyName((measType == VI_MEASURE_I) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), FloatS(measRange))
          if (isMeasDiff)
            ++refPinItr;
        }
      }
    }
  }
}

void HDVI_PR_MEASURE_SETUP::startAtomicMeasure(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st,
  VI_MEASURE_TYPE const measType)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a startAtomicMeasure for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr, refPinItr;
  bool const isMeasDiff(st.Task == UTL_VI_ATOMIC_MEASURE_START_DIFF_TASK ? true : false);
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  
  if (!isMeasDiff && !noPteForMeasure) {
    UTL_SERIALIZER serializer (pins, measType == VI_MEASURE_V ? StartMeasureVCriteria : StartMeasureICriteria, false);
    serializer.SetInt (CRITERIA_ID_MEASURE_MODE, st.MeasMode);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      VI_SOURCE_TYPE const source = static_cast<VI_SOURCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_SOURCE));;
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
        __LINE__);
        return;
      }
      int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
      VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
      CONNECT_STATE trigStartStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_START);
      CONNECT_STATE trigStepStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_STEP);
      double const measRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
      unsigned int const measSamples = iter.GetOldIntValue(CRITERIA_ID_MEASURE_SAMPLES);
      unsigned int samplesAverageCount = iter.GetOldIntValue(CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT);
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double actualMeasRange(measRange);
      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else if (actualMeasRange < actualForceRange) {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }
      if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        return;
      }
      unsigned int biggestNumOfAdcPins(1);
      std::map<unsigned int, std::map<unsigned int, unsigned int> > numOfAdcPinsMap;
      unsigned int measFieldModified(0);
      bool isDone(false);
      utl_IPinML ipins(iter.GetIPinML());
      for (pinItr = ipins.Begin(); !pinItr.End() && !isDone; ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (biggestNumOfAdcPins < MAX_ADC_PINS) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          unsigned int & numOfAdcPins(numOfAdcPinsMap[slot][chan/MAX_ADC_PINS]);
          if (++numOfAdcPins > biggestNumOfAdcPins)
            biggestNumOfAdcPins = numOfAdcPins;
        }
        if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
          checkCache(
            inst,
            measType,
            measMode,
            measFieldModified); 
        if (!((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS) && biggestNumOfAdcPins >= MAX_ADC_PINS)
          isDone = true;
      }

      double settlingDelay(0.0); // in micro second
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        getFvSettlingTime(
          0,
          iter.GetOldDoubleValue(CRITERIA_ID_VFORCE),
          actualForceRange,
          actualMeasRange,
          iter.GetOldDoubleValue(CRITERIA_ID_COMP_LOAD),
          (UTL::VI_COMPENSATION_TYPE) iter.GetOldIntValue(CRITERIA_ID_COMP_TYPE),
          settlingDelay);
      }
      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID = iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
      try {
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
          samplesAverageCount,
          trigStartStatus,
          trigStepStatus,
          biggestNumOfAdcPins, // only use this delay when not in sync tirgger
          settlingDelay,
          measFieldModified,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);
        // Need to update the cache AFTER a successful write to the hw
        utl_IPinML ipins(iter.GetIPinML());
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          if (measType == VI_MEASURE_I && gangMultiplier > 1) {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            instrument->setGangFlag(sigrefID, flag);
          }
          PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
          updateCache(
            inst,
            measType,
            measMode,
            measFieldModified);
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), st.MeasMode)
    }

    for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      VI_SOURCE_TYPE const source = static_cast<VI_SOURCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_SOURCE));;
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
        __LINE__);
        return;
      }
      int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
      VI_MEASURE_MODE measMode = (VI_MEASURE_MODE) iter.GetNewIntValue(CRITERIA_ID_MEASURE_MODE);
      CONNECT_STATE trigStartStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_START);
      CONNECT_STATE trigStepStatus = (CONNECT_STATE) iter.GetOldIntValue(CRITERIA_ID_TRIG_STATUS_STEP);
      double const measRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
      unsigned int const measSamples = iter.GetOldIntValue(CRITERIA_ID_MEASURE_SAMPLES);
      unsigned int samplesAverageCount = iter.GetOldIntValue(CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT);
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double actualMeasRange(measRange);
      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else if (actualMeasRange < actualForceRange) {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }
      if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        return;
      }
      unsigned int biggestNumOfAdcPins(1);
      unsigned int measFieldModified(0);
      int const inst((iter.GetPinSRec()).GetInstance());
      if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
        checkCache(
          inst,
          measType,
          measMode,
          measFieldModified); 

      double settlingDelay(0.0); // in micro second
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        getFvSettlingTime(
          0,
          iter.GetOldDoubleValue(CRITERIA_ID_VFORCE),
          actualForceRange,
          actualMeasRange,
          iter.GetOldDoubleValue(CRITERIA_ID_COMP_LOAD),
          (UTL::VI_COMPENSATION_TYPE) iter.GetOldIntValue(CRITERIA_ID_COMP_TYPE),
          settlingDelay);
      }
      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(iter.GetPinSRec()));
      try {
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
          samplesAverageCount,
          trigStartStatus,
          trigStepStatus,
          biggestNumOfAdcPins, // only use this delay when not in sync tirgger
          settlingDelay,
          measFieldModified,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);
        // Need to update the cache AFTER a successful write to the hw
        if (measType == VI_MEASURE_I && gangMultiplier > 1) {
          instrument->setGangFlag(sigrefID, flag);
        }
        PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
        updateCache(
          inst,
          measType,
          measMode,
          measFieldModified);
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), st.MeasMode)
    }
  } else {
    utl_IPinML refPins;
    if (isMeasDiff) {
       refPins = UTL_GetInternalPinML(st.RefPins);
       refPins.SetFilter(VI_HDVI_DRIVER::GetHardwareType());
    }
    VIForceTypeM1D forceTypes;
    bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
    ConnectStateM1D trigStartStatuses;
    bool const isSameTrigStartStatus(PrMeasureTrigStatusStart->GetScalar(pins, trigStartStatuses));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PrMeasureTrigStatusStep->GetScalar(pins, trigStepStatuses));
    FloatM1D vRanges;
    bool const isSameVRange(PrMeasureVRange->GetScalar(pins, vRanges));
    FloatM1D iRanges;
    bool const isSameIRange(PrMeasureIRange->GetScalar(pins, iRanges));
    UnsignedM1D samples;
    bool const isSameSample(PrMeasureSamples->GetScalar(pins, samples)); 
    UnsignedM1D samplesAverageCounts;
    bool const isSameSampleAverageCount(PrMeasureSamplesAverageCount->GetScalar(pins, samplesAverageCounts));
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));
    FloatM1D configIs;
    bool const isSameConfigI(PrConfigI->GetScalar(pins, configIs));
    FloatM1D vForceRanges;
    bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
    FloatM1D iForceRanges;
    bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));
    FloatM1D vForces;
    bool const isSameVForce(PrVForce->GetScalar(pins, vForces));
    VICompensationTypeM1D compTypes;
    bool const isSameCompType(PrCompensationVType->GetScalar(pins, compTypes));
    FloatM1D compLoads;
    bool const isSameCompLoad(PrCompensationVCLoad->GetScalar(pins, compLoads));
    VIConnectModeM1D connectModes;
    bool const isSameConnectMode(PrHsConnectMode->GetScalar(pins, connectModes));

    if (isSameForceType            &&
        isSameTrigStartStatus      &&
        isSameTrigStepStatus       &&
        isSameSample               &&
        isSameSampleAverageCount   &&
        isSameSource               &&
        isSameConfigI              &&
        isSameConnectMode          &&
        st.MeasMode.GetDataConfig() == SV_SCALAR_S)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      VI_SOURCE_TYPE const source(sources.GetScalarValue());
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      
      VI_CONNECT_MODE const  connectMode(connectModes.GetScalarValue());
      VI_FORCE_TYPE const    forceType(forceTypes.GetScalarValue());
      VI_MEASURE_MODE const  measMode(st.MeasMode.GetScalarValue());
      CONNECT_STATE const    trigStartStatus(trigStartStatuses.GetScalarValue());
      CONNECT_STATE const    trigStepStatus(trigStepStatuses.GetScalarValue());
      unsigned int const  measSamples(samples.GetScalarValue());
      unsigned int const  samplesAverageCount(samplesAverageCounts.GetScalarValue());
    double const configI(configIs.GetScalarValue());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

      double actualMeasRange(0.0);
      bool isSameMeasRange(true);
      if (measType == VI_MEASURE_I) {
        if (isSameIRange)
          actualMeasRange = iRanges.GetScalarValue();
        else
          isSameMeasRange = false;
      } else {
        if (isSameVRange)
          actualMeasRange = vRanges.GetScalarValue();
        else
          isSameMeasRange = false;
      }

      double actualForceRange(0.0);
      bool isSameForceRange(true);
      if (forceType == VI_FORCE_I) {
        if (isSameIForceRange)
          actualForceRange = iForceRanges.GetScalarValue();
        else
          isSameForceRange = false;
      } else {
        if (isSameVForceRange)
          actualForceRange = vForceRanges.GetScalarValue();
        else
          isSameForceRange = false;
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType && isSameForceRange && isSameMeasRange) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }
      if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VIMeasureModeS(measMode),
          __FILE__,
          __LINE__);
        return;
      }
      unsigned int biggestNumOfAdcPins(1);
      std::map<unsigned int, std::map<unsigned int, unsigned int> > numOfAdcPinsMap;
      unsigned int measFieldModified(0);
      bool isDone(false);
      for (pinItr = pins.Begin(); !pinItr.End() && !isDone; ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (biggestNumOfAdcPins < MAX_ADC_PINS) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          unsigned int & numOfAdcPins(numOfAdcPinsMap[slot][chan/MAX_ADC_PINS]);
          if (++numOfAdcPins > biggestNumOfAdcPins)
            biggestNumOfAdcPins = numOfAdcPins;
        }
        if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
          checkCache(
            inst,
            measType,
            measMode,
            measFieldModified); 
        if (!((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS) && biggestNumOfAdcPins >= MAX_ADC_PINS)
          isDone = true;
      }
      double settlingDelay(0); // in micro second
      bool isSameSettingDelay(true);
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        if (isSameForceRange && isSameMeasRange && isSameVForce && isSameCompType && isSameCompLoad) {
          getFvSettlingTime(
            0,
            vForces.GetScalarValue(),
            actualForceRange,
            actualMeasRange,
            compLoads.GetScalarValue(),
            compTypes.GetScalarValue(),
            settlingDelay);
        } else {
          isSameSettingDelay = false;
        }
      }
      if (isSameForceRange && isSameMeasRange && isSameSettingDelay) {
        // get signal per pingroup (for this instrument only)
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
        try {
          if (isMeasDiff) {
            csc::SignalID refSigrefID(UTL_DMDGetSignalID(refPins, VI_HDVI_DRIVER::GetHardwareType()));
            setMeasure(
              instrument,
              sigrefID,
              refSigrefID,
              pins,
              forceType,
              measType,
              measMode,
              measMethod,
              actualMeasRange,
              measSamples,
              samplesAverageCount,
              trigStartStatus,
              trigStepStatus,
              biggestNumOfAdcPins, // only use this delay when not sync trigger
              settlingDelay,
              measFieldModified,
              gangMultiplier);
          } else {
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
              samplesAverageCount,
              trigStartStatus,
              trigStepStatus,
              biggestNumOfAdcPins, // only use this delay when not in sync tirgger
              settlingDelay,
              measFieldModified,
              gangMultiplier);
          }
          bool flag(false);
          instrument->getGangFlag(sigrefID, flag);
          // Need to update the cache AFTER a successful write to the hw
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int inst = (*pinItr).GetInstance();
            if (measType == VI_MEASURE_I && gangMultiplier > 1) {
              csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
              instrument->setGangFlag(sigrefID, flag);
            }
            PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
            updateCache(
              inst,
              measType,
              measMode,
              measFieldModified);
          }
        }
        // TBD: need to re-work on the errors
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), st.MeasType,
          propMgr->GetPropertyName(VI_PR_MEASURE_MODE), st.MeasMode) 
      } else {
        utl_IRFloatM1DIter measVRangeItr(vRanges, pinItr);
        utl_IRFloatM1DIter measIRangeItr(iRanges, pinItr);
        utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
        utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);
        utl_IRFloatM1DIter vForceItr(vForces, pinItr);
        utl_IREnumM1DIter  compTypeItr(compTypes, pinItr);
        utl_IRFloatM1DIter compLoadItr(compLoads, pinItr);

        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          // iterate pins for a site
          if (isMeasDiff)
            refPinItr = refPins.Begin(site);
          for (pinItr = pins.Begin(site); !pinItr.End() && (!isMeasDiff || !refPinItr.End()); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache(inst));
            actualForceRange = (forceType == VI_FORCE_V) ? *vForceRangeItr : *iForceRangeItr;
            actualMeasRange = (measType == VI_MEASURE_I) ? *measIRangeItr : *measVRangeItr;
            if (isSameForceMeasType) {
              if (actualMeasRange > actualForceRange) {
                if (connectMode != VI_MODE_VM) {
                  StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
                  StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
                  UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "Measure range is out of force range.", 
                    *pinItr,
                    "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
                    "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
                    "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
                    __FILE__,
                    __LINE__);
                  return;
                }
              } else {
                // promote the measure range to force range
                actualMeasRange = actualForceRange;
              }
            }
            if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
              getFvSettlingTime(
                0,
                *vForceItr,
                actualForceRange,
                actualMeasRange,
                *compLoadItr,
                ((VI_COMPENSATION_TYPE) *compTypeItr),
                settlingDelay);
            }

            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              if (isMeasDiff) {
                csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
                setMeasure(
                  instrument,
                  sigrefID,
                  refSigrefID,
                  forceType,
                  measType,
                  measMode,
                  actualMeasRange,
                  measSamples,
                  samplesAverageCount,
                  trigStartStatus,
                  trigStepStatus,
                  1, // only use this delay when not in sync trigger
                  settlingDelay,
                  measFieldModified,
                  gangMultiplier);
              } else {
                setMeasure(
                  instrument,
                  sigrefID,
                  forceType,
                  measType,
                  measMode,
                  actualMeasRange,
                  measSamples,
                  samplesAverageCount,
                  trigStartStatus,
                  trigStepStatus,
                  1, // only use this delay when not in sync trigger
                  settlingDelay,
                  measFieldModified,
                  gangMultiplier);
              }
              PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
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
            if (isMeasDiff)
              ++refPinItr;
          }
        }
      }
    } else {
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IREnumM1DIter     forceTypeItr(forceTypes, pinItr);
      utl_IREnumM1DIter     trigStartStatusItr(trigStartStatuses, pinItr);
      utl_IREnumM1DIter     trigStepStatusItr(trigStepStatuses, pinItr);
      utl_IREnumM1DIter     measModeItr(st.MeasMode, pinItr);
      utl_IRFloatM1DIter    measVRangeItr(vRanges, pinItr);
      utl_IRFloatM1DIter    measIRangeItr(iRanges, pinItr);
      utl_IRUnsignedM1DIter measSamplesItr(samples, pinItr);
      utl_IRUnsignedM1DIter samplesAverageCountItr(samplesAverageCounts, pinItr);

      utl_IREnumM1DIter  sourceItr(sources, pinItr);
      utl_IRFloatM1DIter configIItr(configIs, pinItr);
      utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
      utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);
      utl_IRFloatM1DIter vForceItr(vForces, pinItr);
      utl_IREnumM1DIter  compTypeItr(compTypes, pinItr);
      utl_IRFloatM1DIter compLoadItr(compLoads, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        if (isMeasDiff) {
          refPinItr = refPins.Begin(site);
        }
        for (pinItr = pins.Begin(site); !pinItr.End() && (!isMeasDiff || !refPinItr.End()); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache(inst));
          VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
          if (source == VI_SOURCE_PAS) {
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
              *pinItr,
              VISourceS(source),
              __FILE__,
              __LINE__);
            return;
          }
          VI_FORCE_TYPE const   forceType((VI_FORCE_TYPE)  (*forceTypeItr));
          VI_MEASURE_MODE const measMode((VI_MEASURE_MODE) (*measModeItr));
          CONNECT_STATE const   trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
          CONNECT_STATE const   trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
          double actualMeasRange((measType == VI_MEASURE_I) ? *measIRangeItr : *measVRangeItr);
          unsigned int const  measSamples(*measSamplesItr);
          unsigned int const  samplesAverageCount(*samplesAverageCountItr);

          double const vForceRange(*vForceRangeItr);
          double const iForceRange(*iForceRangeItr);
          double       actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
          double const configI(*configIItr);
          unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

          bool const isSameForceMeasType(
            (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
            (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
          if (isSameForceMeasType) {
            if (actualMeasRange > actualForceRange) {
              if (connectMode != VI_MODE_VM) {
                StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
                StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
                UTL_ReportError(
                  UTL_ERR_PARAMETER_OUT_OF_RANGE,
                  "Measure range is out of force range.", 
                  *pinItr,
                  "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
                  "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
                  "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
                  __FILE__,
                  __LINE__);
                return;
              }
            } else {
              // promote the measure range to force range
              actualMeasRange = actualForceRange;
            }
          }
          if (measMode == VI_MEASURE_SAMPLES && trigStartStatus == CONNECT_ON) {
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Measure mode must be VI_MEASURE_AVERAGE if the measure trigger start status is on.",
              *pinItr,
              VIMeasureModeS(measMode),
              __FILE__,
              __LINE__);
            return;
          }
          unsigned int measFieldModified(0);
          checkCache(
            inst,
            measType,
            measMode,
            measFieldModified);

          double settlingDelay(0); // in micro second
          if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V)
            getFvSettlingTime(
              0,
              *vForceItr,
              actualForceRange,
              actualMeasRange,
              *compLoadItr,
              ((VI_COMPENSATION_TYPE) *compTypeItr),
              settlingDelay);

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (isMeasDiff) {
              csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
              setMeasure(
                instrument,
                sigrefID,
                refSigrefID,
                forceType,
                measType,
                measMode,
                actualMeasRange,
                measSamples,
                samplesAverageCount,
                trigStartStatus,
                trigStepStatus,
                1, // only use this delay when not in sync trigger
                settlingDelay,
                measFieldModified,
                gangMultiplier);
            } else {
              setMeasure(
                instrument,
                sigrefID,
                forceType,
                measType,
                measMode,
                actualMeasRange,
                measSamples,
                samplesAverageCount,
                trigStartStatus,
                trigStepStatus,
                1, // only use this delay when not in sync trigger
                settlingDelay,
                measFieldModified,
                gangMultiplier);
            }
            PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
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
          if (isMeasDiff)
            ++refPinItr;
        }
      }
    }
  }
}

void HDVI_PR_MEASURE_SETUP::setMeasureType(
  const utl_IPinML& pins,
  VI_MEASURE_TYPE const measType)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasureType for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;

  if (!noPteForMeasure) {
    UTL_SERIALIZER serializer (pins, SetTypeCriteria, false);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
    {
      VI_SOURCE_TYPE const source = (VI_SOURCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SOURCE_MT);
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE_MT);
      VI_MEASURE_TYPE prevMeasType = (VI_MEASURE_TYPE) iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE_MT);

      bool isMeasTypeChanged(false);
      if (measType == VI_MEASURE_V) {
        // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
        if (prevMeasType != VI_MEASURE_V) {
          isMeasTypeChanged = true;
        }
      } else {
        // If measure type is not current, we need set the force/measure mode to have a current measure type
        if (prevMeasType != VI_MEASURE_I) {
          isMeasTypeChanged = true;
        }
      }

      if (!isMeasTypeChanged)
        continue;

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID = iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
      try {
        setMeasType(
          instrument,
          sigrefID,
          forceType,
          measType,
          isMeasTypeChanged);

        // Need to update the cache AFTER a successful write to the hw
        utl_IPinML ipins(iter.GetIPinML());
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          PrMeasureType->SetCache(inst, measType); 
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType))
    }

    for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
    {
      VI_SOURCE_TYPE const source = (VI_SOURCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SOURCE_MT);
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE_MT);
      VI_MEASURE_TYPE prevMeasType = (VI_MEASURE_TYPE) iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE_MT);

      bool isMeasTypeChanged(false);
      if (measType == VI_MEASURE_V) {
        // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
        if (prevMeasType != VI_MEASURE_V) {
          isMeasTypeChanged = true;
        }
      } else {
        // If measure type is not current, we need set the force/measure mode to have a current measure type
        if (prevMeasType != VI_MEASURE_I) {
          isMeasTypeChanged = true;
        }
      }

      if (!isMeasTypeChanged)
        continue;

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(iter.GetPinSRec()));
      try {
        setMeasType(
          instrument,
          sigrefID,
          forceType,
          measType,
          isMeasTypeChanged);

        // Need to update the cache AFTER a successful write to the hw
        int const inst((iter.GetPinSRec()).GetInstance());
        PrMeasureType->SetCache(inst, measType); 
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType))
    }
  } else {
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));
    VIForceTypeM1D forceTypes;
    bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
    VIMeasureTypeM1D prevMeasTypes;
    bool const isSamePrevMeasType(PrMeasureType->GetScalar(pins, prevMeasTypes));

    if (isSameSource         &&
        isSameForceType      &&
        isSamePrevMeasType)
    {
      VI_SOURCE_TYPE const source(sources.GetScalarValue());
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      VI_FORCE_TYPE const forceType(forceTypes.GetScalarValue());
      VI_MEASURE_TYPE prevMeasType(prevMeasTypes.GetScalarValue());

      bool isMeasTypeChanged(false);
      if (measType == VI_MEASURE_V) {
        // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
        if (prevMeasType != VI_MEASURE_V) {
          isMeasTypeChanged = true;
        }
      } else {
        // If measure type is not current, we need set the force/measure mode to have a current measure type
        if (prevMeasType != VI_MEASURE_I) {
          isMeasTypeChanged = true;
        }
      }

      if (!isMeasTypeChanged)
        return;

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
      try {
        setMeasType(
          instrument,
          sigrefID,
          forceType,
          measType,
          isMeasTypeChanged);

        if (isMeasTypeChanged) {
          // Need to update the cache AFTER a successful write to the hw
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            PrMeasureType->SetCache(inst, measType); 
          }
        }
      }  
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType))
    } else {
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IREnumM1DIter  sourceItr(sources, pinItr);
      utl_IREnumM1DIter  forceTypeItr(forceTypes, pinItr);
      utl_IREnumM1DIter  prevMeasTypeItr(prevMeasTypes, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
          if (source == VI_SOURCE_PAS) {
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
              *pinItr,
              VISourceS(source),
              __FILE__,
              __LINE__);
            return;
          }
          VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)(*forceTypeItr));
          VI_MEASURE_TYPE prevMeasType((VI_MEASURE_TYPE)(*prevMeasTypeItr)); 

          bool isMeasTypeChanged(false);
          if (measType == VI_MEASURE_V) {
            // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
            if (prevMeasType == VI_MEASURE_I) {
              isMeasTypeChanged = true;
            }
          } else {
            // If measure type is not current, we need set the force/measure mode to have a current measure type
            if (prevMeasType != VI_MEASURE_I) {
              isMeasTypeChanged = true;
            }
          }
          if (!isMeasTypeChanged)
            continue;

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            setMeasType(
              instrument,
              sigrefID,
              forceType,
              measType,
              isMeasTypeChanged);

            if (isMeasTypeChanged)
              PrMeasureType->SetCache(inst, measType);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType))
        }
      }
    }
  }
}

void HDVI_PR_MEASURE_SETUP::setMeasureRange(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasureRange for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;
  bool const isVRange(st.Task == UTL_VI_MEASURE_VRANGE_TASK ? true : false);
  VI_PR const measRangePr(isVRange ? VI_PR_MEASURE_VRANGE : VI_PR_MEASURE_IRANGE);

  if (!noPteForMeasure) {
    UTL_SERIALIZER serializer (pins, isVRange ? SetVRangeCriteria : SetIRangeCriteria, false);
    serializer.SetDouble (CRITERIA_ID_MEASURE_RANGE_MR, st.Range);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
    {
      VI_MEASURE_TYPE measType = (VI_MEASURE_TYPE) iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE_MR);
      double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE_MR); 
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I_MR);
      bool const dynamicGangingEnable = iter.GetOldBoolValue(CRITERIA_ID_DYNAMIC_GANGING_ENABLE_MR);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

      VI_MEASURE_TYPE tmpMeasType(measType);
      if (isVRange) {
        // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
        if (measType != VI_MEASURE_V)
          tmpMeasType = VI_MEASURE_V; // switch measure type to match with vrange temporarily
      } else {
        // If measure type is not current, we need set the force/measure mode to have a current measure type
        if (measType != VI_MEASURE_I)
          tmpMeasType = VI_MEASURE_I; // switch measure type to match with irange temporarily
      }
      double actualMeasRange(measRange);
      if (!promoteMeasRange(tmpMeasType, measRange, actualMeasRange, gangMultiplier, dynamicGangingEnable))
        return;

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

      VI_SOURCE_TYPE const source = (VI_SOURCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SOURCE_MR);;
      if (source == VI_SOURCE_PAS) {
        if (st.IsCalledFromMclExecutive) continue;
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }

      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE_MR);
      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE_MR);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE_MR);
      }
      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && tmpMeasType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && tmpMeasType == VI_MEASURE_I));
      if (isSameForceMeasType) {
        // promote the measure range to force range
        actualMeasRange = actualForceRange;
      }
      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID = iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
      try {
        setMeasRange(
          instrument,
          sigrefID,
          forceType,
          measType,
          tmpMeasType,
          isVRange,
          actualMeasRange,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);

        // Need to update the cache AFTER a successful write to the hw
        utl_IPinML ipins(iter.GetIPinML());
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          if (measType == VI_MEASURE_I && gangMultiplier > 1) {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            instrument->setGangFlag(sigrefID, flag);
          }
          if (isVRange)
            PrMeasureVRange->SetCache(inst, actualMeasRange);
          else
            PrMeasureIRange->SetCache(inst, actualMeasRange);
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(tmpMeasType),
      propMgr->GetPropertyName(measRangePr), st.Range)
    }

    for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
    {
      VI_MEASURE_TYPE measType = (VI_MEASURE_TYPE) iter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE_MR);
      double const measRange = iter.GetNewDoubleValue(CRITERIA_ID_MEASURE_RANGE_MR); 
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I_MR);
      bool const dynamicGangingEnable = iter.GetOldBoolValue(CRITERIA_ID_DYNAMIC_GANGING_ENABLE_MR);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

      VI_MEASURE_TYPE tmpMeasType(measType);
      if (isVRange) {
        // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
        if (measType != VI_MEASURE_V)
          tmpMeasType = VI_MEASURE_V; // switch measure type to match with vrange temporarily
      } else {
        // If measure type is not current, we need set the force/measure mode to have a current measure type
        if (measType != VI_MEASURE_I)
          tmpMeasType = VI_MEASURE_I; // switch measure type to match with irange temporarily
      }
      double actualMeasRange(measRange);
      if (!promoteMeasRange(tmpMeasType, measRange, actualMeasRange, gangMultiplier, dynamicGangingEnable))
        return;

      bool isMeasRangeModified(false);
      int const inst((iter.GetPinSRec()).GetInstance());
      if (isVRange) {
        if (!PrMeasureVRange->IsRedundant (inst, actualMeasRange))
          isMeasRangeModified = true;
      } else {
        if (!PrMeasureIRange->IsRedundant (inst, actualMeasRange))
          isMeasRangeModified = true;
      }
      if (!isMeasRangeModified)
        continue;

      VI_SOURCE_TYPE const source = (VI_SOURCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SOURCE_MR);;
      if (source == VI_SOURCE_PAS) {
        if (st.IsCalledFromMclExecutive) continue;
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }

      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE_MR);
      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE_MR);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE_MR);
      }
      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && tmpMeasType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && tmpMeasType == VI_MEASURE_I));
      if (isSameForceMeasType) {
        // promote the measure range to force range
        actualMeasRange = actualForceRange;
      }
      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(iter.GetPinSRec()));
      try {
        setMeasRange(
          instrument,
          sigrefID,
          forceType,
          measType,
          tmpMeasType,
          isVRange,
          actualMeasRange,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);

        // Need to update the cache AFTER a successful write to the hw
        if (measType == VI_MEASURE_I && gangMultiplier > 1) {
          instrument->setGangFlag(sigrefID, flag);
        }
        if (isVRange)
          PrMeasureVRange->SetCache(inst, actualMeasRange);
        else
          PrMeasureIRange->SetCache(inst, actualMeasRange);
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(tmpMeasType),
      propMgr->GetPropertyName(measRangePr), st.Range)
    }
  } else {
    FloatM1D configIs;
    bool const isSameConfigI(PrConfigI->GetScalar(pins, configIs));
    VIMeasureTypeM1D measTypes;
    bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));

    if (isSameConfigI        &&
        isSameMeasType       &&
        st.Range.GetDataConfig() == SV_SCALAR_S)
    {
    double const measRange(st.Range.GetScalarValue());
    VI_MEASURE_TYPE measType(measTypes.GetScalarValue());
    double const configI(configIs.GetScalarValue());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

      VI_MEASURE_TYPE tmpMeasType(measType);
      if (isVRange) {
        // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
        if (measType != VI_MEASURE_V)
          tmpMeasType = VI_MEASURE_V; // switch measure type to match with vrange temporarily
      } else {
        // If measure type is not current, we need set the force/measure mode to have a current measure type
        if (measType != VI_MEASURE_I)
          tmpMeasType = VI_MEASURE_I; // switch measure type to match with irange temporarily
      }
      double actualMeasRange(measRange);
      if (!promoteMeasRange(tmpMeasType, measRange, actualMeasRange, gangMultiplier))
        return;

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

      VISourceM1D sources;
      bool const isSameSource(PrSource->GetScalar(pins, sources));
      VIForceTypeM1D forceTypes;
      bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
      FloatM1D vForceRanges;
      bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
      FloatM1D iForceRanges;
      bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));
      // If forces are not the same, need to set measure range per pin to avoid problem
      // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
      // layer reads the force value of the first pin in the group and then write the
      // force value to all pins during range change. If the force value of the first
      // pin is different from other pins, all other pins will have the force value of
      // the first pin. The service layer assumes all pins in the pin group have the
      // same force value. So the physical driver needs to figure if the force values
      // (V or I) in the group are not the same, it needs to iterate through each pin
      // to set V/I measure range.
      FloatM1D forces;
      bool const isSameForce(isVRange ? PrVForce->GetScalar(pins, forces) : PrIForce->GetScalar(pins, forces));

      if (isSameSource         &&
          isSameForceType      &&
          isSameVForceRange    &&
          isSameIForceRange    &&
          isSameForce) // indirectly used by service layer when set measure I/V range
      { 
        VI_SOURCE_TYPE const source(sources.GetScalarValue());
        if (source == VI_SOURCE_PAS) {
          if (st.IsCalledFromMclExecutive) return;
          UTL_ReportError(
            UTL_ERR_INVALID_CONTEXT,
            "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
            *propMgr->GetCurrentPins(),
            NO_SITES,
            VISourceS(source),
            __FILE__,
            __LINE__);
          return;
        }
        VI_FORCE_TYPE const forceType(forceTypes.GetScalarValue());
      double const vForceRange(vForceRanges.GetScalarValue());
      double const iForceRange(iForceRanges.GetScalarValue());
      double const actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

        bool const isSameForceMeasType(
          (forceType == VI_FORCE_V && tmpMeasType == VI_MEASURE_V) ||
          (forceType == VI_FORCE_I && tmpMeasType == VI_MEASURE_I));
        if (isSameForceMeasType) {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }

        // get signal per pingroup (for this instrument only)
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
        try {
          setMeasRange(
            instrument,
            sigrefID,
            forceType,
            measType,
            tmpMeasType,
            isVRange,
            actualMeasRange,
            gangMultiplier);

          bool flag(false);
          instrument->getGangFlag(sigrefID, flag);

          // Need to update the cache AFTER a successful write to the hw
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int const inst((*pinItr).GetInstance());
            if (measType == VI_MEASURE_I && gangMultiplier > 1) {
              csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
              instrument->setGangFlag(sigrefID, flag);
            }
            if (isVRange)
              PrMeasureVRange->SetCache(inst, actualMeasRange);
            else
              PrMeasureIRange->SetCache(inst, actualMeasRange);
          }
        }
        // TBD: need to re-work on the errors
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(tmpMeasType),
        propMgr->GetPropertyName(measRangePr), st.Range)
      } else {
        // Do this if the HW cannot broadcast (Diamond for multisite/array data)
        // Don't take the data iterator constructor out of this block on Diamond,
        // otherwise it will affect the performance of the single-valued scenario
        // above.
        // use SignalID per pin per site as we do not broadcast

        utl_IREnumM1DIter  sourceItr(sources, pinItr);
        utl_IREnumM1DIter  forceTypeItr(forceTypes, pinItr);
        utl_IRFloatM1DIter measRangeItr(st.Range, pinItr);
        utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
        utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);

        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          // iterate pins for a site
          for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
            int const inst((*pinItr).GetInstance());
            VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
            if (source == VI_SOURCE_PAS) {
              if (st.IsCalledFromMclExecutive) continue;
              UTL_ReportError(
                UTL_ERR_INVALID_CONTEXT,
                "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
                *pinItr,
                VISourceS(source),
                __FILE__,
                __LINE__);
              return;
            }
            VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)(*forceTypeItr));
          double const vForceRange(*vForceRangeItr);
          double const iForceRange(*iForceRangeItr);
          double const actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);

            bool const isSameForceMeasType(
              (forceType == VI_FORCE_V && tmpMeasType == VI_MEASURE_V) ||
              (forceType == VI_FORCE_I && tmpMeasType == VI_MEASURE_I));
            if (isSameForceMeasType) {
              // promote the measure range to force range
              actualMeasRange = actualForceRange;
            }

            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              setMeasRange(
                instrument,
                sigrefID,
                forceType,
                measType,
                tmpMeasType,
                isVRange,
                actualMeasRange,
                gangMultiplier);

              if (isVRange)
                PrMeasureVRange->SetCache(inst, actualMeasRange);
              else
                PrMeasureIRange->SetCache(inst, actualMeasRange);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(tmpMeasType),
              propMgr->GetPropertyName(measRangePr), FloatS(measRange))
          }
        }
      }
    } else {
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      VISourceM1D sources;
      bool const isSameSource(PrSource->GetScalar(pins, sources));
      VIForceTypeM1D forceTypes;
      bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
      FloatM1D vForceRanges;
      bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
      FloatM1D iForceRanges;
      bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));

      utl_IREnumM1DIter  sourceItr(sources, pinItr);
      utl_IRFloatM1DIter configIItr(configIs, pinItr);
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
          VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
          if (source == VI_SOURCE_PAS) {
            if (st.IsCalledFromMclExecutive) continue;
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
              *pinItr,
              VISourceS(source),
              __FILE__,
              __LINE__);
            return;
          }
          VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)(*forceTypeItr));
          VI_MEASURE_TYPE measType((VI_MEASURE_TYPE)(*measTypeItr)); 
        double const measRange(*measRangeItr);
        double const vForceRange(*vForceRangeItr);
        double const iForceRange(*iForceRangeItr);
        double const actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
        double const configI(*configIItr);
          unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

          VI_MEASURE_TYPE tmpMeasType(measType);
          if (isVRange) {
            // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
            if (measType == VI_MEASURE_I)
              tmpMeasType = VI_MEASURE_V; // switch measure type to match with vrange temporarily
          } else {
            // If measure type is not current, we need set the force/measure mode to have a current measure type
            if (measType != VI_MEASURE_I)
              tmpMeasType = VI_MEASURE_I; // switch measure type to match with irange temporarily
          }
          double actualMeasRange(measRange);
          if (!promoteMeasRange(tmpMeasType, measRange, actualMeasRange, gangMultiplier))
            return;
          if (isVRange) {
            if (PrMeasureVRange->IsRedundant(inst, actualMeasRange))
              continue;
          } else {
            if (PrMeasureIRange->IsRedundant(inst, actualMeasRange))
              continue;
          }
          bool const isSameForceMeasType(
            (forceType == VI_FORCE_V && tmpMeasType == VI_MEASURE_V) ||
            (forceType == VI_FORCE_I && tmpMeasType == VI_MEASURE_I));
          if (isSameForceMeasType) {
              // promote the measure range to force range
              actualMeasRange = actualForceRange;
          }
        
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            setMeasRange(
              instrument,
              sigrefID,
              forceType,
              measType,
              tmpMeasType,
              isVRange,
              actualMeasRange,
              gangMultiplier);

            if (isVRange)
              PrMeasureVRange->SetCache(inst, actualMeasRange);
            else
              PrMeasureIRange->SetCache(inst, actualMeasRange);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(tmpMeasType),
            propMgr->GetPropertyName(measRangePr), FloatS(measRange))
        }
      }
    }
  }
}

void HDVI_PR_MEASURE_SETUP::setMeasureSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  utl_IPinMLIter pinItr;
  VISourceM1D sources;
  bool const isSameSource(PrSource->GetScalar(pins, sources));
  if (isSameSource && st.Samples.GetDataConfig() == SV_SCALAR_S) {
    VI_SOURCE_TYPE const source(sources.GetScalarValue());
    if (source == VI_SOURCE_PAS) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
        *propMgr->GetCurrentPins(),
        NO_SITES,
        VISourceS(source),
        __FILE__,
        __LINE__);
      return;
    }
    unsigned int const measSamples(st.Samples.GetScalarValue());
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

    utl_IREnumM1DIter     sourceItr(sources, pinItr);
    utl_IRUnsignedM1DIter measSamplesItr(st.Samples, pinItr);

    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *pinItr,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      PrMeasureSamples->SetCache(inst, *measSamplesItr);
    }
  }
}

void HDVI_PR_MEASURE_SETUP::setMeasureSamplesAverageCount(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasureSamplesAverageCount for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;

  if (!noPteForMeasure) {
    UTL_SERIALIZER serializer (pins, SetSamplesAvgCountCriteria, false);
    serializer.SetUnsigned (CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT_MSAC, st.SamplesAverageCount);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(); !iter.End(); ++iter)
    {
      VI_SOURCE_TYPE const source = (VI_SOURCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_SOURCE_MSAC);
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      unsigned int samplesAverageCount = iter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT_MSAC);

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID = iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
      try {
        instrument->setSampleAverageCount(sigrefID, samplesAverageCount);
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), st.SamplesAverageCount)
    }
  } else {
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));

    if (isSameSource &&
        st.SamplesAverageCount.GetDataConfig() == SV_SCALAR_S)
    {
      VI_SOURCE_TYPE const source(sources.GetScalarValue());
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      unsigned int samplesAverageCount(st.SamplesAverageCount.GetScalarValue());
      
      bool isSampleModified(false);
      for (pinItr = pins.Begin(); !pinItr.End() && !isSampleModified; ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (!PrMeasureSamplesAverageCount->IsRedundant(inst, samplesAverageCount))
          isSampleModified = true;
      }
      if (!isSampleModified)
        return;
      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
      try {
        instrument->setSampleAverageCount(sigrefID, samplesAverageCount);

        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          PrMeasureSamplesAverageCount->SetCache(inst, samplesAverageCount);
        }
      }
      // TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), st.SamplesAverageCount)
    } else {
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IREnumM1DIter     sourceItr(sources, pinItr);
      utl_IRUnsignedM1DIter samplesAverageCountItr(st.SamplesAverageCount, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
          if (source == VI_SOURCE_PAS) {
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
              *pinItr,
              VISourceS(source),
              __FILE__,
              __LINE__);
            return;
          }
          unsigned int samplesAverageCount(*samplesAverageCountItr);
        
          if (PrMeasureSamplesAverageCount->IsRedundant(inst, samplesAverageCount))
            continue;

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            instrument->setSampleAverageCount(sigrefID, samplesAverageCount);

            PrMeasureSamplesAverageCount->SetCache(inst, samplesAverageCount);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_MEASURE_SAMPLES), UnsignedS(samplesAverageCount))
        }
      }
    }
  }
}

void HDVI_PR_MEASURE_SETUP::measureAvgSamples(
  const utl_IPinML& pins,
  const UTL_VI_MEASURE_SETUP_STRUCT& st,
  VI_MEASURE_TYPE const measType)
{
  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a MeasureAvgSamples for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr, refPinItr;
  MEASURE_METHOD const measMethod(PrMeasureMethod->GetCache());
  bool const isMeasDiff(
    (st.Task == UTL_VI_MEASURE_VDIFF_AVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_VDIFF_SAMPLES_TASK) ? true : false);
  bool const isMeasAvg(
    (st.Task == UTL_VI_MEASURE_VAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_VDIFF_AVERAGE_TASK) ? true : false);
  VI_MEASURE_MODE const measMode (isMeasAvg ? VI_MEASURE_AVERAGE : VI_MEASURE_SAMPLES);
  bool const isCurrent(
    (st.Task == UTL_VI_MEASURE_IAVERAGE_TASK ||
     st.Task == UTL_VI_MEASURE_ISAMPLES_TASK) ? true : false);

  if (!isMeasDiff && !noPteForMeasure) {
    UTL_SERIALIZER serializer (
      pins,
      measType == VI_MEASURE_V ?
        (measMode == VI_MEASURE_AVERAGE ? MeasureVAverageCriteria : MeasureVSamplesCriteria) :
        (measMode == VI_MEASURE_AVERAGE ? MeasureIAverageCriteria : MeasureISamplesCriteria),
      false);

    UTL_SERIALIZER_DMD_ITER iter(serializer, instrument);
    for (iter.Begin(UTL_SERIALIZER_ITER::PARALLEL_GROUPS, false); !iter.End(); ++iter)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      VI_SOURCE_TYPE const source = static_cast<VI_SOURCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_SOURCE));;
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
      unsigned int const measSamples = iter.GetOldUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
      unsigned int samplesAverageCount = iter.GetOldUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT);
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double actualMeasRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }

      unsigned int biggestNumOfAdcPins(1);
      std::map<unsigned int, std::map<unsigned int, unsigned int> > numOfAdcPinsMap;
      unsigned int measFieldModified(0);
      bool isDone(false);
      utl_IPinML ipins(iter.GetIPinML());
      for (pinItr = ipins.Begin(); !pinItr.End() && !isDone; ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (biggestNumOfAdcPins < MAX_ADC_PINS) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          unsigned int & numOfAdcPins(numOfAdcPinsMap[slot][chan/MAX_ADC_PINS]);
          if (++numOfAdcPins > biggestNumOfAdcPins)
            biggestNumOfAdcPins = numOfAdcPins;
        }
        if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
          checkCache(
            inst,
            measType,
            measMode,
            measFieldModified); 
        if (!((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS) && biggestNumOfAdcPins >= MAX_ADC_PINS)
          isDone = true;
      }

      double settlingDelay(0); // in micro second
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        getFvSettlingTime(
          0,
          iter.GetOldDoubleValue(CRITERIA_ID_VFORCE),
          actualForceRange,
          actualMeasRange,
          iter.GetOldDoubleValue(CRITERIA_ID_COMP_LOAD),
          (UTL::VI_COMPENSATION_TYPE) iter.GetOldIntValue(CRITERIA_ID_COMP_TYPE),
          settlingDelay);
      }

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID = iter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType());
      try {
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
          samplesAverageCount,
          CONNECT_OFF,
          CONNECT_OFF,
          biggestNumOfAdcPins,
          settlingDelay,
          measFieldModified,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);
        // Need to update the cache AFTER a successful write to the hw
        utl_IPinML ipins(iter.GetIPinML());
        for (pinItr = ipins.Begin(); !pinItr.End(); ++pinItr) {
          int inst = (*pinItr).GetInstance();
          if (measType == VI_MEASURE_I && gangMultiplier > 1) {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            instrument->setGangFlag(sigrefID, flag);
          }
          PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
          updateCache(
            inst,
            measType,
            measMode,
            measFieldModified);
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
        propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
    }

    for (iter.Begin(UTL_SERIALIZER_ITER::SERIAL_GROUP, false); !iter.End(); ++iter)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      VI_SOURCE_TYPE const source = static_cast<VI_SOURCE_TYPE>(iter.GetOldIntValue(CRITERIA_ID_SOURCE));;
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      int connectMode = iter.GetOldIntValue(CRITERIA_ID_CONNECT_MODE);
      VI_FORCE_TYPE forceType = (VI_FORCE_TYPE) iter.GetOldIntValue(CRITERIA_ID_FORCE_TYPE);
      unsigned int const measSamples = iter.GetOldUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
      unsigned int samplesAverageCount = iter.GetOldUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES_AVERAGE_COUNT);
      double const configI = iter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I);
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double actualMeasRange = iter.GetOldDoubleValue(CRITERIA_ID_MEASURE_RANGE); 
      double actualForceRange(0.0);
      if (forceType == VI_FORCE_I) {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_IFORCE_RANGE);
      } else {
        actualForceRange = iter.GetOldDoubleValue(CRITERIA_ID_VFORCE_RANGE);
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
        } else {
          // promote the measure range to force range
          actualMeasRange = actualForceRange;
        }
      }

      unsigned int biggestNumOfAdcPins(1);
      unsigned int measFieldModified(0);
      int const inst((iter.GetPinSRec()).GetInstance());
      if ((~(measFieldModified & ALL_MEAS_BITS)) & ALL_MEAS_BITS)
        checkCache(
          inst,
          measType,
          measMode,
          measFieldModified); 

      double settlingDelay(0); // in micro second
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        getFvSettlingTime(
          0,
          iter.GetOldDoubleValue(CRITERIA_ID_VFORCE),
          actualForceRange,
          actualMeasRange,
          iter.GetOldDoubleValue(CRITERIA_ID_COMP_LOAD),
          (UTL::VI_COMPENSATION_TYPE) iter.GetOldIntValue(CRITERIA_ID_COMP_TYPE),
          settlingDelay);
      }

      // get signal per pingroup (for this instrument only)
      csc::SignalID sigrefID(UTL_DMDGetSignalID(iter.GetPinSRec()));
      try {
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
          samplesAverageCount,
          CONNECT_OFF,
          CONNECT_OFF,
          biggestNumOfAdcPins,
          settlingDelay,
          measFieldModified,
          gangMultiplier);

        bool flag(false);
        instrument->getGangFlag(sigrefID, flag);
        // Need to update the cache AFTER a successful write to the hw
        if (measType == VI_MEASURE_I && gangMultiplier > 1) {
          instrument->setGangFlag(sigrefID, flag);
        }
        PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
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
  } else {
    utl_IPinML refPins;
    if (isMeasDiff) {
       refPins = UTL_GetInternalPinML(st.RefPins);
       refPins.SetFilter(VI_HDVI_DRIVER::GetHardwareType());
    }
    VIForceTypeM1D forceTypes;
    bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
    VIMeasureModeM1D measModes;
    bool const isSameMeasMode(PrMeasureMode->GetScalar(pins, measModes));
    FloatM1D vRanges;
    bool const isSameVRange(PrMeasureVRange->GetScalar(pins, vRanges));
    FloatM1D iRanges;
    bool const isSameIRange(PrMeasureIRange->GetScalar(pins, iRanges));
    UnsignedM1D samples;
    bool const isSameSample(PrMeasureSamples->GetScalar(pins, samples)); 
    UnsignedM1D samplesAverageCounts;
    bool const isSameSampleAverageCount(PrMeasureSamplesAverageCount->GetScalar(pins, samplesAverageCounts));
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));
    FloatM1D configIs;
    bool const isSameConfigI(PrConfigI->GetScalar(pins, configIs));
    FloatM1D vForceRanges;
    bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
    FloatM1D iForceRanges;
    bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));
    FloatM1D vForces;
    bool const isSameVForce(PrVForce->GetScalar(pins, vForces));
    VICompensationTypeM1D compTypes;
    bool const isSameCompType(PrCompensationVType->GetScalar(pins, compTypes));
    FloatM1D compLoads;
    bool const isSameCompLoad(PrCompensationVCLoad->GetScalar(pins, compLoads));
    VIConnectModeM1D connectModes;
    bool const isSameConnectMode(PrHsConnectMode->GetScalar(pins, connectModes));

    if (isSameForceType          &&
        isSameMeasMode           &&
        isSameSample             &&
        isSameSampleAverageCount &&
        isSameSource             &&
        isSameConfigI            &&
        isSameConnectMode)
    {
      // A redundancy check can be performed here if it's known that the HW update takes more than 1-2us.
      VI_SOURCE_TYPE const source(sources.GetScalarValue());
      if (source == VI_SOURCE_PAS) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
          *propMgr->GetCurrentPins(),
          NO_SITES,
          VISourceS(source),
          __FILE__,
          __LINE__);
        return;
      }
      VI_CONNECT_MODE const  connectMode(connectModes.GetScalarValue());
      VI_FORCE_TYPE const forceType(forceTypes.GetScalarValue());
      VI_MEASURE_MODE     measMode(measModes.GetScalarValue()); 
      unsigned int const  measSamples(samples.GetScalarValue());
      unsigned int const  samplesAverageCount(samplesAverageCounts.GetScalarValue());

      double const configI(configIs.GetScalarValue());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

      unsigned int measFieldModified(0);
      if (!isCurrent) {
        // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
        if (measType != VI_MEASURE_V) {
          measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
        }
      } else {
        // If measure type is not current, we need set the force/measure mode to have current measure type
        if (measType != VI_MEASURE_I) {
          measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
        }
      }
      double actualMeasRange(0.0);
      bool isSameMeasRange(true);
      if (measType == VI_MEASURE_I) {
        if (isSameIRange)
          actualMeasRange = iRanges.GetScalarValue();
        else
          isSameMeasRange = false;
      } else {
        if (isSameVRange)
          actualMeasRange = vRanges.GetScalarValue();
        else
          isSameMeasRange = false;
      }

      double actualForceRange(0.0);
      bool isSameForceRange(true);
      if (forceType == VI_FORCE_I) {
        if (isSameIForceRange)
          actualForceRange = iForceRanges.GetScalarValue();
        else
          isSameForceRange = false;
      } else {
        if (isSameVForceRange)
          actualForceRange = vForceRanges.GetScalarValue();
        else
          isSameForceRange = false;
      }

      bool const isSameForceMeasType(
        (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
        (forceType == VI_FORCE_I && measType == VI_MEASURE_I));

      if (isSameForceMeasType && isSameForceRange && isSameMeasRange) {
        if (actualMeasRange > actualForceRange) {
          if (connectMode != VI_MODE_VM) {
            StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
            StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Measure range is out of force range.", 
              *propMgr->GetCurrentPins(),
              NO_SITES, // no sites
              "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
              "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
              "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
              __FILE__,
              __LINE__);
            return;
          }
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
      double settlingDelay(0); // in micro second
      bool isSameSettingDelay(true);
      if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
        // If forces are not the same, need to set measure range per pin to avoid problem
        // in service layer. When calling setVLimitHi/Lo or setILimitHi/Lo, the service
        // layer reads the force value of the first pin in the group and then write the
        // force value to all pins during range change. If the force value of the first
        // pin is different from other pins, all other pins will have the force value of
        // the first pin. The service layer assumes all pins in the pin group have the
        // same force value. So the physical driver needs to figure if the force values
        // (V or I) in the group are not the same, it needs to iterate through each pin
        // to set V/I measure range.
        if (isSameForceRange && isSameMeasRange && isSameVForce && isSameCompType && isSameCompLoad) {
          getFvSettlingTime(
            0,
            vForces.GetScalarValue(),
            actualForceRange,
            actualMeasRange,
            compLoads.GetScalarValue(),
            compTypes.GetScalarValue(),
            settlingDelay);
        } else {
          isSameSettingDelay = false;
        }
      }

      if (isSameForceRange && isSameMeasRange && isSameSettingDelay) {
        unsigned int biggestNumOfAdcPins(1);
        std::map<unsigned int, std::map<unsigned int, unsigned int> > numOfAdcPinsMap;
        for (pinItr = pins.Begin(); !pinItr.End() && biggestNumOfAdcPins < MAX_ADC_PINS; ++pinItr) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          unsigned int & numOfAdcPins(numOfAdcPinsMap[slot][chan/MAX_ADC_PINS]);
          if (++numOfAdcPins > biggestNumOfAdcPins)
            biggestNumOfAdcPins = numOfAdcPins;
        }
        // get signal per pingroup (for this instrument only)
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
        try {
          if (isMeasDiff) {
            csc::SignalID refSigrefID(UTL_DMDGetSignalID(refPins, VI_HDVI_DRIVER::GetHardwareType()));
            setMeasure(
              instrument,
              sigrefID,
              refSigrefID,
              pins,
              forceType,
              measType,
              measMode,
              measMethod,
              actualMeasRange,
              measSamples,
              samplesAverageCount,
              CONNECT_OFF,
              CONNECT_OFF,
              biggestNumOfAdcPins,
              settlingDelay,
              measFieldModified,
              gangMultiplier);
          } else {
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
              samplesAverageCount,
              CONNECT_OFF,
              CONNECT_OFF,
              biggestNumOfAdcPins,
              settlingDelay,
              measFieldModified,
              gangMultiplier);
          }
          bool flag(false);
          instrument->getGangFlag(sigrefID, flag);
          // Need to update the cache AFTER a successful write to the hw
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int inst = (*pinItr).GetInstance();
            if (measType == VI_MEASURE_I && gangMultiplier > 1) {
              csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
              instrument->setGangFlag(sigrefID, flag);
            }
            PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
            updateCache(
              inst,
              measType,
              measMode,
              measFieldModified);
          }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(measType),
          propMgr->GetPropertyName(VI_PR_MEASURE_MODE), VIMeasureModeS(measMode))
      } else {
        utl_IRFloatM1DIter measVRangeItr(vRanges, pinItr);
        utl_IRFloatM1DIter measIRangeItr(iRanges, pinItr);
        utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
        utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);
        utl_IRFloatM1DIter vForceItr(vForces, pinItr);
        utl_IREnumM1DIter  compTypeItr(compTypes, pinItr);
        utl_IRFloatM1DIter compLoadItr(compLoads, pinItr);

        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          // iterate pins for a site
          if (isMeasDiff) {
            refPinItr = refPins.Begin(site);
          }
          for (pinItr = pins.Begin(site); !pinItr.End() && (!isMeasDiff || !refPinItr.End()); pinItr++) {
            int const inst((*pinItr).GetInstance());
            VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache(inst));
            actualForceRange = (forceType == VI_FORCE_V) ? *vForceRangeItr : *iForceRangeItr;
            actualMeasRange = (measType == VI_MEASURE_I) ? *measIRangeItr : *measVRangeItr;
            if (isSameForceMeasType) {
              if (actualMeasRange > actualForceRange) {
                if (connectMode != VI_MODE_VM) {
                  StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
                  StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
                  UTL_ReportError(
                    UTL_ERR_PARAMETER_OUT_OF_RANGE,
                    "Measure range is out of force range.", 
                    *pinItr,
                    "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
                    "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
                    "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
                    __FILE__,
                    __LINE__);
                  return;
                }
              } else {
                // promote the measure range to force range
                actualMeasRange = actualForceRange;
              }
            }
            if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V) {
              getFvSettlingTime(
                0,
                *vForceItr,
                actualForceRange,
                actualMeasRange,
                *compLoadItr,
                ((VI_COMPENSATION_TYPE) *compTypeItr),
                settlingDelay);
            }

            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              if (isMeasDiff) {
                csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
                setMeasure(
                  instrument,
                  sigrefID,
                  refSigrefID,
                  forceType,
                  measType,
                  measMode,
                  actualMeasRange,
                  measSamples,
                  samplesAverageCount,
                  CONNECT_OFF,
                  CONNECT_OFF,
                  1,
                  settlingDelay,
                  measFieldModified,
                  gangMultiplier);
              } else {
                setMeasure(
                  instrument,
                  sigrefID,
                  forceType,
                  measType,
                  measMode,
                  actualMeasRange,
                  measSamples,
                  samplesAverageCount,
                  CONNECT_OFF,
                  CONNECT_OFF,
                  1,
                  settlingDelay,
                  measFieldModified,
                  gangMultiplier);
              }
              PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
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
            if (isMeasDiff)
              ++refPinItr;
          }
        }
      }
    } else {
      // Do this if the HW cannot broadcast (Diamond for multisite/array data)
      // Don't take the data iterator constructor out of this block on Diamond,
      // otherwise it will affect the performance of the single-valued scenario
      // above.
      // use SignalID per pin per site as we do not broadcast

      utl_IREnumM1DIter     forceTypeItr(forceTypes, pinItr);
      utl_IREnumM1DIter     measModeItr(measModes, pinItr);
      utl_IRFloatM1DIter    measVRangeItr(vRanges, pinItr);
      utl_IRFloatM1DIter    measIRangeItr(iRanges, pinItr);
      utl_IRUnsignedM1DIter measSamplesItr(samples, pinItr);
      utl_IRUnsignedM1DIter samplesAverageCountItr(samplesAverageCounts, pinItr);

      utl_IREnumM1DIter  sourceItr(sources, pinItr);
      utl_IRFloatM1DIter configIItr(configIs, pinItr);
      utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
      utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);
      utl_IRFloatM1DIter vForceItr(vForces, pinItr);
      utl_IREnumM1DIter  compTypeItr(compTypes, pinItr);
      utl_IRFloatM1DIter compLoadItr(compLoads, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        if (isMeasDiff) {
          refPinItr = refPins.Begin(site);
        }
        for (pinItr = pins.Begin(site); !pinItr.End() && (!isMeasDiff || !refPinItr.End()); pinItr++) {
          int const inst((*pinItr).GetInstance());
          VI_CONNECT_MODE const connectMode(PrHsConnectMode->GetCache(inst));
          VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
          if (source == VI_SOURCE_PAS) {
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Setting up measurement is not supported in the PAS mode (HDVI/MEASURE_SETUP)",
              *pinItr,
              VISourceS(source),
              __FILE__,
              __LINE__);
            return;
          }
          VI_FORCE_TYPE const forceType((VI_FORCE_TYPE)  (*forceTypeItr));
          VI_MEASURE_MODE     measMode((VI_MEASURE_MODE) (*measModeItr));
          unsigned int const  measSamples(*measSamplesItr);
          unsigned int const  samplesAverageCount(*samplesAverageCountItr);

          double const vForceRange(*vForceRangeItr);
          double const iForceRange(*iForceRangeItr);
          double       actualForceRange((forceType == VI_FORCE_V) ? vForceRange : iForceRange);
          double const configI(*configIItr);
          unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

          unsigned int measFieldModified(0);
          if (!isCurrent) {
            // If measure type is not voltage, we need set the force/measure mode to have voltage measure type
            if (measType != VI_MEASURE_V) {
              measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
            }
          } else {
            // If measure type is not current, we need set the force/measure mode to have current measure type
            if (measType != VI_MEASURE_I) {
              measFieldModified |= MEAS_TYPE_BIT | MEAS_RANGE_BIT;
            }
          }
          double actualMeasRange((measType == VI_MEASURE_I) ? *measIRangeItr : *measVRangeItr);
          bool const isSameForceMeasType(
            (forceType == VI_FORCE_V && measType == VI_MEASURE_V) ||
            (forceType == VI_FORCE_I && measType == VI_MEASURE_I));
          if (isSameForceMeasType) {
            if (actualMeasRange > actualForceRange) {
              if (connectMode != VI_MODE_VM) {
                StringS unitMeasS = measType == VI_MEASURE_V ? "V" : "A";
                StringS unitForceS = forceType == VI_FORCE_V ? "V" : "A";
                UTL_ReportError(
                  UTL_ERR_PARAMETER_OUT_OF_RANGE,
                  "Measure range is out of force range.", 
                  *pinItr,
                  "Measure Range", addUnitForVIvalue(actualMeasRange, unitMeasS),
                  "Min value of force range", addUnitForVIvalue(-actualForceRange, unitForceS),
                  "Max value of force range", addUnitForVIvalue(actualForceRange, unitForceS),
                  __FILE__,
                  __LINE__);
                return;
              }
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
          double settlingDelay(0); // in micro second
          if (measFieldModified & MEAS_RANGE_BIT && forceType == VI_FORCE_V && measType == VI_MEASURE_V)
            getFvSettlingTime(
              0,
              *vForceItr,
              actualForceRange,
              actualMeasRange,
              *compLoadItr,
              ((VI_COMPENSATION_TYPE) *compTypeItr),
              settlingDelay);

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (isMeasDiff) {
              csc::SignalID refSigrefID(UTL_DMDGetSignalID(*refPinItr));
              setMeasure(
                instrument,
                sigrefID,
                refSigrefID,
                forceType,
                measType,
                measMode,
                actualMeasRange,
                measSamples,
                samplesAverageCount,
                CONNECT_OFF,
                CONNECT_OFF,
                1,
                settlingDelay,
                measFieldModified,
                gangMultiplier);
            } else {
              setMeasure(
                instrument,
                sigrefID,
                forceType,
                measType,
                measMode,
                actualMeasRange,
                measSamples,
                samplesAverageCount,
                CONNECT_OFF,
                CONNECT_OFF,
                1,
                settlingDelay,
                measFieldModified,
                gangMultiplier);
            }
            PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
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
          if (isMeasDiff)
            ++refPinItr;
        }
      }
    }
  }
}

void HDVI_PR_MEASURE_SETUP::setMeasType(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_FORCE_TYPE   forceType,
  VI_MEASURE_TYPE measType,
  bool isMeasTypeChanged)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasType for an undefined instrument type" << std::endl;
      return;
  }
  if (isMeasTypeChanged) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->setForceMode(sigrefID, mode);
  }
}

void HDVI_PR_MEASURE_SETUP::setMeasRange(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_FORCE_TYPE   forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_TYPE tmpMeasType,
  bool isVRange,
  double actualMeasRange,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasRange for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  std::cout << "MEASURE_SETUP::setMeasRange: sigrefID=" << sigrefID
    << ", forceType=" << forceType
    << ", measType=" << measType
    << ", tmpMeasType=" << tmpMeasType
    << ", actualMeasRange=" << actualMeasRange
    << ", isVRange=" << isVRange
    << ", gangMultiplier=" << gangMultiplier << std::endl;
#endif

  if (measType != tmpMeasType) // temporarily switch measure type
    instrument->setForceMode(sigrefID, getForceMeasMode(forceType, tmpMeasType));

  // set measure range
  if (isVRange) {
    instrument->setVLimitHi(sigrefID, actualMeasRange, actualMeasRange);
  } else {
    double const irange(actualMeasRange / gangMultiplier);
    instrument->setILimitHi(sigrefID, irange, irange);
  }
  if (measType != tmpMeasType) // restore back the measure type
    instrument->setForceMode(sigrefID, getForceMeasMode(forceType, measType));
}

void HDVI_PR_MEASURE_SETUP::checkCache(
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

void HDVI_PR_MEASURE_SETUP::checkCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int samplesAverageCount,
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
  if (!(measFieldModified & MEAS_SAMPLES_AVERAGE_COUNT_BIT) &&
        !PrMeasureSamplesAverageCount->IsRedundant(inst, samplesAverageCount))
    measFieldModified |= MEAS_SAMPLES_AVERAGE_COUNT_BIT;
}

void HDVI_PR_MEASURE_SETUP::setMeasure(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int samplesAverageCount,
  CONNECT_STATE trigStartStatus,
  CONNECT_STATE trigStepStatus,
  unsigned int biggestNumOfAdcPins,
  double settlingDelay,
  unsigned int measFieldModified,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
    }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 1: Begin", instrument, sigrefID, gangMultiplier);
#endif

  instrument->disconnectDiffMeasPair(sigrefID);
  if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->setForceMode(sigrefID, mode);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 1: After set force mode", instrument, sigrefID, gangMultiplier);
#endif

  if (measType == VI_MEASURE_V) {
    if (measFieldModified & MEAS_RANGE_BIT) {
      instrument->setVLimitHi(sigrefID, actualMeasRange, actualMeasRange);
    }
  } else {
    double const irange(actualMeasRange / gangMultiplier);
    if ((measFieldModified & MEAS_RANGE_BIT) || (gangMultiplier > 1 && irange <= CSCHDVI::VIS_IRANGE_1mA)) {
      instrument->setILimitHi(sigrefID, irange, irange);
    }
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 1: After set limit", instrument, sigrefID, gangMultiplier);
  std::cout << "  actualMeasRange=" << actualMeasRange << std::endl;
#endif
  unsigned int avgCount(samplesAverageCount);
  if (measMode == VI_MEASURE_AVERAGE && samplesAverageCount == DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT)
    avgCount = measSamples;
  instrument->setSampleAverageCount(sigrefID, avgCount);

  // need to flush out all register writes to hardware before cpu/pattern trigger(s)
  bool busyStatus(false);
  instrument->isBusy(sigrefID, busyStatus);

  if (settlingDelay)
    MicroSecDelay::wait((int)settlingDelay);

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 1: After set sample average count", instrument, sigrefID, gangMultiplier);
#endif
  if (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF) {

    // TBD: need to clear the TrigSyncRefLine (sync event) for the CPU trigger

    // Need to clear the measurement memory?
    //instrument->clearMeasureMemory(sigrefID);

    // If CPU trigger, we always need to trigger to generate measurement(s)
    int const cpuTriggers(measMode == VI_MEASURE_SAMPLES ?  measSamples : MIN_MEASURE_SAMPLES);
    int const cpuTrigDelay(biggestNumOfAdcPins * (BASE_SETTLING_TIME + PER_AVG_SAMPLE_SETTLING_TIME * avgCount));
    for (int i = 0; i < cpuTriggers; ++i) { // number of CPU trigers
      instrument->startMeasure(sigrefID);
      MicroSecDelay::wait(cpuTrigDelay); // startMeasure has a read at the end
      //double value;
      //instrument->measure(sigrefID, value);
#ifdef HW_DEBUG
      //if (!isSim())
      //  std::cout << "HDVI_PR_MEASURE_SETUP::setMeasure() - 1: call measure(), value = " << value << std::endl;
#endif
    }
  } else {
    // do nothing for pattern trigger
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 1: End", instrument, sigrefID, gangMultiplier);
#endif

}

void HDVI_PR_MEASURE_SETUP::setMeasure(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  utl_IPinML const & pins,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  MEASURE_METHOD measMethod,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int samplesAverageCount,
  CONNECT_STATE trigStartStatus,
  CONNECT_STATE trigStepStatus,
  unsigned int biggestNumOfAdcPins,
  double settlingDelay,
  unsigned int measFieldModified,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 2: Begin", instrument, sigrefID, gangMultiplier);
#endif

  instrument->disconnectDiffMeasPair(sigrefID);
  if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->setForceMode(sigrefID, mode);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 2: After set force mode", instrument, sigrefID, gangMultiplier);
#endif

  if (measType == VI_MEASURE_V) {
    if (measFieldModified & MEAS_RANGE_BIT) {
      instrument->setVLimitHi(sigrefID, actualMeasRange, actualMeasRange);
    }
  } else {
    double const irange(actualMeasRange / gangMultiplier);
    if ((measFieldModified & MEAS_RANGE_BIT) || (gangMultiplier > 1 && irange <= CSCHDVI::VIS_IRANGE_1mA)) {
      instrument->setILimitHi(sigrefID, irange, irange);
    }
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 2: After set limit", instrument, sigrefID, gangMultiplier);
  std::cout << "  actualMeasRange=" << actualMeasRange << std::endl;
#endif
  unsigned int avgCount(samplesAverageCount);
  if (measMode == VI_MEASURE_AVERAGE && samplesAverageCount == DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT)
    avgCount = measSamples;
  instrument->setSampleAverageCount(sigrefID, avgCount);

  // need to flush out all register writes to hardware before cpu/pattern trigger(s)
  bool busyStatus(false);
  instrument->isBusy(sigrefID, busyStatus);

  if (settlingDelay)
    MicroSecDelay::wait((int)settlingDelay);

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 2: After set sample average count", instrument, sigrefID, gangMultiplier);
#endif
  if (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF) {
    // If CPU trigger, we always need to trigger to generate measurement(s)
    int const cpuTriggers(measMode == VI_MEASURE_SAMPLES ?  measSamples : MIN_MEASURE_SAMPLES);
    int const cpuTrigDelay(biggestNumOfAdcPins * (BASE_SETTLING_TIME + PER_AVG_SAMPLE_SETTLING_TIME * avgCount));
    for (int i = 0; i < cpuTriggers; ++i) { // number of CPU trigers
      if (measMethod == MEASURE_PARALLEL) {
        instrument->startMeasure(sigrefID); // trigger all sites and pins to together
        MicroSecDelay::wait(cpuTrigDelay); // startMeasure has a read at the end
      } else {
        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          // iterate pins for a site
          for (utl_IPinMLIter pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
            csc::SignalID const sigrefID(UTL_DMDGetSignalID(*pinItr));
            instrument->startMeasure(sigrefID); // trigger individually per site per pin
          }
        }
        MicroSecDelay::wait(cpuTrigDelay); // startMeasure has a read at the end
      }
    }
  } else {
    // do nothing for pattern trigger
  }

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 2: End", instrument, sigrefID, gangMultiplier);
#endif

}

void HDVI_PR_MEASURE_SETUP::setMeasure(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  csc::SignalID const & refSigrefID, // TBD: need to support diff pins
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int samplesAverageCount,
  CONNECT_STATE trigStartStatus,
  CONNECT_STATE trigStepStatus,
  unsigned int biggestNumOfAdcPins,
  double settlingDelay,
  unsigned int measFieldModified,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 3: Begin", instrument, sigrefID, gangMultiplier);
#endif

  if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->setForceMode(sigrefID, mode);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 3: After set force mode", instrument, sigrefID, gangMultiplier);
#endif
  if (measType == VI_MEASURE_V) {
    if (measFieldModified & MEAS_RANGE_BIT) {
      instrument->setVLimitHi(sigrefID, actualMeasRange, actualMeasRange);
    }
  } else {
    double const irange(actualMeasRange / gangMultiplier);
    if ((measFieldModified & MEAS_RANGE_BIT) || (gangMultiplier > 1 && irange <= CSCHDVI::VIS_IRANGE_1mA)) {
      instrument->setILimitHi(sigrefID, irange, irange);
    }
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 3: After set limit", instrument, sigrefID, gangMultiplier);
  std::cout << "  actualMeasRange=" << actualMeasRange << std::endl;
#endif
  unsigned int avgCount(samplesAverageCount);
  if (measMode == VI_MEASURE_AVERAGE && samplesAverageCount == DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT)
    avgCount = measSamples;
  instrument->setSampleAverageCount(sigrefID, avgCount);

  instrument->connectDiffMeasPair(sigrefID, refSigrefID);

  // need to flush out all register writes to hardware before cpu/pattern trigger(s)
  bool busyStatus(false);
  instrument->isBusy(sigrefID, busyStatus);

  if (settlingDelay)
    MicroSecDelay::wait((int)settlingDelay);

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 3: Before trigger - signalID", instrument, sigrefID, gangMultiplier);
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 3: Before trigger - refSignalID", instrument, refSigrefID, gangMultiplier);
  std::cout << "  actualMeasRange=" << actualMeasRange << std::endl;
#endif

  if (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF) {
    // If CPU trigger, we always need to trigger to generate measurement(s)
    int const cpuTriggers(measMode == VI_MEASURE_SAMPLES ?  measSamples : MIN_MEASURE_SAMPLES);
    int const cpuTrigDelay(biggestNumOfAdcPins * (BASE_SETTLING_TIME + PER_AVG_SAMPLE_SETTLING_TIME * avgCount));
    for (int i = 0; i < cpuTriggers; ++i) { // number of CPU trigers
      instrument->startMeasure(sigrefID);
      MicroSecDelay::wait(cpuTrigDelay); // startMeasure has a read at the end
    }
  } else {
    // do nothing for pattern trigger
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 3: End", instrument, sigrefID, gangMultiplier);
#endif
}

void HDVI_PR_MEASURE_SETUP::setMeasure(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  csc::SignalID const & refSigrefID, // TBD: need to support diff pins
  utl_IPinML const & pins,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  MEASURE_METHOD measMethod,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int samplesAverageCount,
  CONNECT_STATE trigStartStatus,
  CONNECT_STATE trigStepStatus,
  unsigned int biggestNumOfAdcPins,
  double settlingDelay,
  unsigned int measFieldModified,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setMeasure for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 4: Begin", instrument, sigrefID, gangMultiplier);
#endif

  if (measFieldModified & MEAS_TYPE_BIT) {
    CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
    instrument->setForceMode(sigrefID, mode);
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 4: After set force mode", instrument, sigrefID, gangMultiplier);
#endif
  if (measType == VI_MEASURE_V) {
    if (measFieldModified & MEAS_RANGE_BIT) {
      instrument->setVLimitHi(sigrefID, actualMeasRange, actualMeasRange);
    }
  } else {
    double const irange(actualMeasRange / gangMultiplier);
    if ((measFieldModified & MEAS_RANGE_BIT) || (gangMultiplier > 1 && irange <= CSCHDVI::VIS_IRANGE_1mA)) {
      instrument->setILimitHi(sigrefID, irange, irange);
    }
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 4: After set limit", instrument, sigrefID, gangMultiplier);
  std::cout << "  actualMeasRange=" << actualMeasRange << std::endl;
#endif
  unsigned int avgCount(samplesAverageCount);
  if (measMode == VI_MEASURE_AVERAGE && samplesAverageCount == DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT)
    avgCount = measSamples;
  instrument->setSampleAverageCount(sigrefID, avgCount);

  instrument->connectDiffMeasPair(sigrefID, refSigrefID);

  // need to flush out all register writes to hardware before cpu/pattern trigger(s)
  bool busyStatus(false);
  instrument->isBusy(sigrefID, busyStatus);

  if (settlingDelay)
    MicroSecDelay::wait((int)settlingDelay);

#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 4: Before trigger - signalID", instrument, sigrefID, gangMultiplier);
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 4: Before trigger - refSignalID", instrument, refSigrefID, gangMultiplier);
  std::cout << "  actualMeasRange=" << actualMeasRange << std::endl;
#endif

  if (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF) {
    // If CPU trigger, we always need to trigger to generate measurement(s)
    int const cpuTriggers(measMode == VI_MEASURE_SAMPLES ? measSamples : MIN_MEASURE_SAMPLES);
    int const cpuTrigDelay(biggestNumOfAdcPins * (BASE_SETTLING_TIME + PER_AVG_SAMPLE_SETTLING_TIME * avgCount));
    for (int i = 0; i < cpuTriggers; ++i) { // number of CPU trigers
      if (measMethod == MEASURE_PARALLEL) {
        instrument->startMeasure(sigrefID); // trigger all sites and pins to together
        MicroSecDelay::wait(cpuTrigDelay); // startMeasure has a read at the end
      } else {
        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          // iterate pins for a site
          for (utl_IPinMLIter pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
            csc::SignalID const sigrefID(UTL_DMDGetSignalID(*pinItr));
            instrument->startMeasure(sigrefID); // trigger individually per site per pin
          }
        }
        MicroSecDelay::wait(cpuTrigDelay); // startMeasure has a read at the end
      }
    }
  } else {
    // do nothing for pattern trigger
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_MEASURE_SETUP::setMeasure() - 4: End", instrument, sigrefID, gangMultiplier);
#endif
}

void HDVI_PR_MEASURE_SETUP::updateCache(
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

void HDVI_PR_MEASURE_SETUP::updateCache(
  int inst,
  VI_MEASURE_TYPE measType,
  VI_MEASURE_MODE measMode,
  double actualMeasRange,
  unsigned int measSamples,
  unsigned int samplesAverageCount,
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
  if (measFieldModified & MEAS_SAMPLES_AVERAGE_COUNT_BIT)
    PrMeasureSamplesAverageCount->SetCache(inst, samplesAverageCount);
}

/*******************************************************
*****            Compensation Section               ****
*******************************************************/

void HDVI_PR_DEFAULT_BANDWIDTH::Write (const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("DEFAULT_BANDWIDTH::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a DefaultBandwidth for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;
  VISourceM1D sources;
  bool const isSameSource(PrSource->GetScalar(pins, sources));
  if (isSameSource) {
    VI_SOURCE_TYPE const source(sources.GetScalarValue());

    bool isAnyValueModified(false);
    for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      isAnyValueModified = !PrCompensationVType->IsRedundant(inst, DEFAULT_COMP_TYPE) ||
                           !PrCompensationVCLoad->IsRedundant(inst, DEFAULT_CLOAD);
    }
    if (!isAnyValueModified)
      return; // nothing has changed, nothing to do

    if (source == VI_SOURCE_PAS) {
	  // Not applicable to PAS - do nothing.
      return;
    }

    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
    try {
      setBandWidthV(instrument, sigrefID, DEFAULT_COMP_TYPE, DEFAULT_CLOAD);

      // Need to update the cache AFTER a successful write to the hw
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int inst = (*pinItr).GetInstance();
        PrCompensationVType->SetCache(inst, DEFAULT_COMP_TYPE);
        PrCompensationVCLoad->SetCache(inst, DEFAULT_CLOAD);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_DEFAULT_BANDWIDTH), IntS(value))
  } else {
    utl_IREnumM1DIter  sourceItr(sources, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) *sourceItr);

        // detect if any value is modified for a site
        if (PrCompensationVType->IsRedundant(inst, DEFAULT_COMP_TYPE) &&
            PrCompensationVCLoad->IsRedundant(inst, DEFAULT_CLOAD))
          continue; // nothing has changed, nothing to do for this pin

        if (source == VI_SOURCE_PAS) {
		  // Not applicable to PAS - do nothing
	  	  continue;
        }

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          setBandWidthV(instrument, sigrefID, DEFAULT_COMP_TYPE, DEFAULT_CLOAD);

          PrCompensationVType->SetCache(inst, DEFAULT_COMP_TYPE);
          PrCompensationVCLoad->SetCache(inst, DEFAULT_CLOAD);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
          propMgr->GetPropertyName(VI_PR_DEFAULT_BANDWIDTH), IntS(value))
      }
    }
  }
}

bool HDVI_PR_BANDWIDTHV_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
  switch (st.Task) {
  case UTL_VI_BANDWIDTHV_TASK: {
    if (!propMgr->ValidateProperty(VI_PR_COMPENSATIONV_TYPE, pins, st.CompensationType))
      return false;
    break;
  }
  default:
    return false;
  }
  return true;
}

void HDVI_PR_BANDWIDTHV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("BANDWIDTHV_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a BandwidthvSetup for an undefined instrument type" << std::endl;
    return;
  }
  const UTL_VI_BANDWIDTH_SETUP_STRUCT& st = (const UTL_VI_BANDWIDTH_SETUP_STRUCT&)value;
  utl_IPinMLIter pinItr;

  switch(st.Task) {
  case UTL_VI_BANDWIDTHV_TASK: {
    if (st.CompensationType.GetDataConfig() == SV_SCALAR_S &&
        st.Load.GetDataConfig()             == SV_SCALAR_S)
    {
      VI_COMPENSATION_TYPE const compType(st.CompensationType.GetScalarValue());
      double const cload(st.Load.GetScalarValue());

      bool isAnyValueModified(false);
      for (pinItr = pins.Begin(); !isAnyValueModified && !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        isAnyValueModified = !PrCompensationVType->IsRedundant(inst, compType) ||
                             !PrCompensationVCLoad->IsRedundant(inst, cload);
      }
      if (!isAnyValueModified)
        return; // nothing has changed, nothing to do

      VISourceM1D sources;
      bool const isSameSource(PrSource->GetScalar(pins, sources));

      if (isSameSource) {
        VI_SOURCE_TYPE const source(sources.GetScalarValue());
        if (source == VI_SOURCE_PAS) {
          if (st.IsCalledFromMclExecutive) return;
          UTL_ReportError(
            UTL_ERR_INVALID_CONTEXT,
            "Setting bandwidth is not supported in the HDVI PAS mode",
            *propMgr->GetCurrentPins(),
            NO_SITES,
            UTL_VOID,
            __FILE__,
            __LINE__);
          return;
        }

        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
        try {
          setBandWidthV(instrument, sigrefID, compType, cload);

          // Need to update the cache AFTER a successful write to the hw
          for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
            int inst = (*pinItr).GetInstance();
            PrCompensationVType->SetCache(inst, compType);
            PrCompensationVCLoad->SetCache(inst, cload);
          }
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_COMPENSATIONV_TYPE),  st.CompensationType,
          propMgr->GetPropertyName(VI_PR_COMPENSATIONV_CLOAD), st.Load)
      } else {
        utl_IREnumM1DIter  sourceItr(sources, pinItr);

        UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
        // loop through active sites and set DMD HW sites
        for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
          // iterate pins for a site
          for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
            int const inst((*pinItr).GetInstance());
            VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) *sourceItr);

            if (source == VI_SOURCE_PAS) {
              if (st.IsCalledFromMclExecutive) continue;
              UTL_ReportError(
                UTL_ERR_INVALID_CONTEXT,
                "Setting bandwidth is not supported in the HDVI PAS mode",
                *pinItr,
                UTL_VOID,
                __FILE__,
                __LINE__);
              return;
            }

            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              setBandWidthV(instrument, sigrefID, compType, cload);

              PrCompensationVType->SetCache(inst, compType);
              PrCompensationVCLoad->SetCache(inst, cload);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
              propMgr->GetPropertyName(VI_PR_COMPENSATIONV_TYPE), VICompensationTypeS(compType),
              propMgr->GetPropertyName(VI_PR_COMPENSATIONV_CLOAD), FloatS(cload))
          }
        }
      }
    } else {
      VISourceM1D sources;
      bool const isSameSource(PrSource->GetScalar(pins, sources));

      utl_IREnumM1DIter  sourceItr(sources, pinItr);
      utl_IREnumM1DIter  compTypeItr(st.CompensationType, pinItr);
      utl_IRFloatM1DIter cloadItr(st.Load, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        // iterate pins for a site
        for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
          int const inst((*pinItr).GetInstance());
          VI_COMPENSATION_TYPE const compType((VI_COMPENSATION_TYPE) *compTypeItr);
          double const cload(*cloadItr);

          // detect if any value is modified for a site
          if (PrCompensationVType->IsRedundant(inst, compType) &&
              PrCompensationVCLoad->IsRedundant(inst, cload))
            continue; // nothing has changed, nothing to do for this pin

          VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) *sourceItr);
          if (source == VI_SOURCE_PAS) {
            if (st.IsCalledFromMclExecutive) continue;
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Setting bandwidth is not supported in the HDVI PAS mode",
              *pinItr,
              UTL_VOID,
              __FILE__,
              __LINE__);
            return;
          }

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            setBandWidthV(instrument, sigrefID, compType, cload);

            PrCompensationVType->SetCache(inst, compType);
            PrCompensationVCLoad->SetCache(inst, cload);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
            propMgr->GetPropertyName(VI_PR_COMPENSATIONV_TYPE), VICompensationTypeS(compType),
            propMgr->GetPropertyName(VI_PR_COMPENSATIONV_CLOAD), FloatS(cload))
        }
      }
    }
    break;
  }
  default:
    break;
  }
}

/*******************************************************
*****              Waveform Section                 ****
*******************************************************/

void HDVI_PR_WAVEFORM_SAMPLES::GetConstraints(
  const utl_IPinML& pins,
  UnsignedM1D & min,
  UnsignedM1D & max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWUnsignedM1DIter minItr(min, pinItr);
  utl_IRWUnsignedM1DIter maxItr(max, pinItr);

  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)PrSource->GetCache(inst));
    if (source == VI_SOURCE_VIS) {
      *minItr = MIN_WAVEFORM_SIZE_VIS;
      *maxItr = MAX_WAVEFORM_SIZE_VIS;
    } else {
      *minItr = MIN_WAVEFORM_SIZE_PAS;
      *maxItr = MAX_WAVEFORM_SIZE_PAS;
    }
  }
}

void HDVI_PR_WAVEFORM_RANGE::GetConstraints(
  const utl_IPinML& pins,
  FloatM1D & min,
  FloatM1D & max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);

  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)PrSource->GetCache(inst));
    if (source == VI_SOURCE_VIS) {
      if (WaveformForceType == VI_FORCE_V) {
        *minItr = MIN_VRANGE;
        *maxItr = MAX_VRANGE;
      } else {
        double const configI(PrConfigI->GetCache(inst));
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
        *minItr = MIN_IRANGE * gangMultiplier;
        *maxItr = MAX_IRANGE * gangMultiplier;
      }
    } else {
      if (WaveformForceType == VI_FORCE_V) {
        *minItr = MIN_VRANGE_PAS;
        *maxItr = MAX_VRANGE_PAS;
      } else {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Setting a force current waveform range is not supported in the HDVI PAS mode.",
          *pinItr,
          UTL_VOID,
          __FILE__,
          __LINE__);
        return;
      }
    }
  }
}

void HDVI_PR_WAVEFORM_SAMPLE_RATE::GetConstraints(
  const utl_IPinML& pins,
  FloatM1D & min,
  FloatM1D & max) const
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter minItr(min, pinItr);
  utl_IRWFloatM1DIter maxItr(max, pinItr);

  for (pinItr = pins.Begin() ; !pinItr.End() ; pinItr++) {
    int const inst((*pinItr).GetInstance());
    VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)PrSource->GetCache(inst));
    if (source == VI_SOURCE_VIS) {
      *minItr = 0.0;
      *maxItr = 1.0;
    } else {
      *minItr = MIN_SAMPLE_RATE_PAS;
      *maxItr = MAX_SAMPLE_RATE_PAS;
    }
  }
}

bool HDVI_PR_WAVEFORM_LOAD::Validate(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_WAVEFORM_LOAD_STRUCT& st = (const UTL_VI_WAVEFORM_LOAD_STRUCT&) value;

  switch(st.Task) {
  case UTL_VI_WAVEFORM_LOAD_TASK: {
    UTL_DSP_WAVEFORM const * waveform(st.Waveform);
    VIForceTypeS const waveformForceType(waveform->GetForceType());
    FloatM rangeM;
    if (!checkWaveformDataAgainstRange(st, rangeM))
      return false;
    FloatM1D const rangeM1D(pins.GetNumPins(), rangeM);
    UnsignedM samplesM;
    getWaveformSamples(st, samplesM);
    UnsignedM1D const samplesM1D(pins.GetNumPins(), samplesM);
    if (!propMgr->ValidateProperty(VI_PR_WAVEFORM_RANGE, pins, rangeM1D) ||
        !propMgr->ValidateProperty(VI_PR_WAVEFORM_SAMPLES, pins, samplesM1D))
    {
      return false;
    }
    // SPR189744: HDVI waveform (and name) must unique for a source type.
    // all the pins are required to be in the same source mode
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));
    if (isSameSource == false) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "All HDVI pins of the Waveform must be set to the same Source type (HDVI/WAVEFORM_LOAD). Call VI.SetSource() to set the same Source type to all HDVI pins of the Waveform.",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        "Waveform Name", StringS(waveform->GetName()),
                        "Source", sources,
                        __FILE__, __LINE__);
        return false;
    }
    // SPR189744: HDVI waveform (and name) must unique for a source type.
    // Without this, the dmd-layer will report an error for the loaded waveform. 
    // Report the error at this layer is better.
    if (WfLoadInfo::find(waveform) != nullptr) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Waveform is already loaded and cannot be reloaded (HDVI/WAVEFORM_LOAD). Please call VI.DeleteWaveform() and define a new waveform.",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        "Waveform Name", StringS(waveform->GetName()),
                        __FILE__, __LINE__);
        return false;
    }
    break;
  }
  default:
    break;
  }
  return true;
}

void HDVI_PR_WAVEFORM_LOAD::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("WAVEFORM_LOAD::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a WaveformLoad for an undefined instrument type" << std::endl;
    return;
  }
  const UTL_VI_WAVEFORM_LOAD_STRUCT& st = (const UTL_VI_WAVEFORM_LOAD_STRUCT&) value;
  utl_IPinMLIter pinItr;

  switch(st.Task) {
  case UTL_VI_WAVEFORM_LOAD_TASK: {
    UTL_DSP_WAVEFORM * waveform(st.Waveform);
    std::string const &waveformName(waveform->GetName());
    VIWaveformTypeS const type((VIWaveformTypeS)waveform->GetType());
    VIForceTypeS const waveformForceType(waveform->GetForceType());
    UnsignedM samplesM;
    FloatM const rangeM(waveform->GetRange());
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));
    FloatM1D configIs;
    bool const isSameConfigI(PrConfigI->GetScalar(pins, configIs));
    VIForceTypeM1D forceTypes;
    bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
    VIMeasureTypeM1D measTypes;
    bool const isSameMeasType(PrMeasureType->GetScalar(pins, measTypes));
    FloatM1D vForceRanges;
    bool const isSameVForceRange(PrVForceRange->GetScalar(pins, vForceRanges));
    FloatM1D iForceRanges;
    bool const isSameIForceRange(PrIForceRange->GetScalar(pins, iForceRanges));
    bool const isSameWaveformDataForAllSites(waveform->GetIsSameDataForAllSites());
    bool isDiffNumSamples(false);
    unsigned int firstNumSamples(0);
    typedef std::map<csc::SignalID, unsigned int> SigrefIdToOddEvenBitMap;
    SigrefIdToOddEvenBitMap sigrefIdToOddEvenBitMapSlots[MAX_SLOTS];
    const bool isWaveformRangeSetByUser(waveform->GetIsRangeSetByUser());

    // SPR189744: HDVI waveform (and name) must unique for a source type.
    //1. the validation ensure the waveform is not loaded yet.
    //2. the validation ensure the pins are in the same source type.
    WfLoadInfo::insert(waveform, PrSource->GetCache(pins.Begin()->GetInstance()));

    if (isSameSource         &&
        isSameConfigI        &&
        isSameForceType      &&
        isSameMeasType       &&
        isSameVForceRange    &&
        isSameIForceRange    &&
        rangeM.GetDataConfig() == SV_SCALAR_S &&
        isSameWaveformDataForAllSites)
    {
      VI_SOURCE_TYPE const source(sources.GetScalarValue());
      VI_FORCE_TYPE   const forceType(forceTypes.GetScalarValue());
      VI_MEASURE_TYPE const measType(measTypes.GetScalarValue());
      double const vForceRange(vForceRanges.GetScalarValue());
      double const iForceRange(iForceRanges.GetScalarValue());
      double const actualForceRange((forceType == VI_FORCE_I) ?  iForceRange : vForceRange);
      CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
      double const configI(configIs.GetScalarValue());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      double const wfRange(rangeM.GetScalarValue());

      if (waveformForceType != forceType) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Waveform force type is different from the pin force type (HDVI/WAVEFORM_LOAD).",
          waveform->GetPins(), NO_SITES,
          "Waveform name", StringS(waveform->GetName()),
          "Waveform force type", VIForceTypeS(waveformForceType),
          "Pin force type", VIForceTypeS(forceType),
          __FILE__,
          __LINE__);
        return;
      }

      double waveformRange(wfRange);
      if (!promoteForceRange(forceType, source, wfRange, waveformRange, gangMultiplier))
        return;

      if (!isWaveformRangeSetByUser) {
        // If waveform range is not set by user, the peak of the waveform data is used for waveform range.
        // Issue error if the waveform range that is not set by user but bigger than the pin range.
        if (waveformRange > actualForceRange) {
          UTL_ReportError(
            UTL_ERR_INVALID_PARAMETER,
            "Waveform force range is larger than the pin force range (HDVI/WAVEFORM_LOAD).",
            waveform->GetPins(), NO_SITES,
            "Waveform name", StringS(waveform->GetName()),
            "Waveform force range", addUnitForVIvalue(waveformRange, waveformForceType == VI_FORCE_V ? "V" : "A"),
            "Pin force range", addUnitForVIvalue(actualForceRange, forceType == VI_FORCE_V ? "V" : "A"),
            __FILE__,
            __LINE__);
          return;
        }
        waveformRange = actualForceRange; // use the pin range if user does not set the waveform range
      }

      bool needToLoadPasWaveform(false);
      bool isAccumChanLoaded(false);
      PasWaveformLoadedInfo * loadedInfoSlots[MAX_SLOTS];
      if (source == VI_SOURCE_PAS) {
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          if (slot < MAX_SLOTS) {
            setWaveformForceTypeRangeMap(waveformName, slot, (*pinItr).GetSite(), forceType, waveformRange);

            PasWaveformLoadedInfoMap & loadedInfoMap(pasWaveformLoadedInfoMapSlots[slot]);
            PasWaveformLoadedInfoMap::iterator loadedInfoItr(loadedInfoMap.find(waveformName));
            if (loadedInfoItr == loadedInfoMap.end()) {
              std::pair<PasWaveformLoadedInfoMap::iterator, bool> pr;
              pr = loadedInfoMap.insert(PasWaveformLoadedInfoMap::value_type(
                waveformName,
                PasWaveformLoadedInfo()));
              loadedInfoItr = pr.first;
            }
            PasWaveformLoadedInfo * loadedInfo = loadedInfoSlots[slot] = &(loadedInfoItr->second);
            if (chan % 2) {
              if (loadedInfo->isOddChanLoaded)
                isAccumChanLoaded = true;
              else
                needToLoadPasWaveform = true;
            } else {
              if (loadedInfo->isEvenChanLoaded)
                isAccumChanLoaded = true;
              else
                needToLoadPasWaveform = true;
            }
          } else {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Invalid slot (HDVI/WAVEFORM_LOAD)",
              *pinItr,
              "Waveform name", StringS(waveform->GetName()),
              __FILE__,
              __LINE__);
          }
        }
      } //end of if (source == VI_SOURCE_PAS)
      else {
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          unsigned int const slot((*pinItr).GetBoardSlot());
          if (slot < MAX_SLOTS) {
            setWaveformForceTypeRangeMap(waveformName, slot, (*pinItr).GetSite(), forceType, waveformRange);
          } else {
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Invalid slot (HDVI/WAVEFORM_LOAD)",
              *pinItr,
              "Waveform name", StringS(waveform->GetName()),
              __FILE__,
              __LINE__);
          }
        }
      }

      SITE const site(UTL_SiteInfo::GetFirstActiveSite());
      if (site != NO_SITES) {
        if (source == VI_SOURCE_VIS || needToLoadPasWaveform) {
          FloatS1D const & dataS1D(st.Data[site]);
          firstNumSamples = dataS1D.GetSize();
          std::vector<double> sampleData;
          for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) {
            sampleData.push_back(*dataS1DItr);
          }
          if (source == VI_SOURCE_VIS || !isAccumChanLoaded) {
            csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
            try {
              setLoadWaveform(
                instrument,
                sigrefID,
                source,
                waveformName,
                mode,
                actualForceRange,
                waveformRange,
                sampleData,
                forceType,
                gangMultiplier);

              // Do not need to set site to DMD hardware here
              for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
                SITE const site(*siteItr);
                int pinIndex(0);
                for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr, ++pinIndex) {
                  if (source == VI_SOURCE_PAS) {
                    unsigned int const chan((*pinItr).GetBoardChannel());
                    unsigned int const slot((*pinItr).GetBoardSlot());

                    PasWaveformLoadedInfo * loadedInfo(loadedInfoSlots[slot]);
                    if (chan % 2)
                      loadedInfo->isOddChanLoaded = true;
                    else
                      loadedInfo->isEvenChanLoaded = true;
                  }
                  waveform->SetStatus((*pinItr).GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
                }
              }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
              propMgr->GetPropertyName(VI_PR_WAVEFORM_LOAD), UTL_VOID)
          } //end of if (source == VI_SOURCE_VIS || !isAccumChanLoaded)  
          else {
            UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
            // loop through active sites and set DMD HW sites
            for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
              int pinIndex(0);
              for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr, ++pinIndex) {
                unsigned int const chan((*pinItr).GetBoardChannel());
                unsigned int const slot((*pinItr).GetBoardSlot());
                PasWaveformLoadedInfo * loadedInfo(loadedInfoSlots[slot]);
                bool isOdd(chan % 2);
                bool needToLoadChan(isOdd ? !loadedInfo->isOddChanLoaded : !loadedInfo->isEvenChanLoaded);
                csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
                unsigned int &sigrefIdToOddEvenBit(sigrefIdToOddEvenBitMapSlots[slot][sigrefID]);
                sigrefIdToOddEvenBit |= (isOdd ? ODD_CHAN_BIT : EVEN_CHAN_BIT);

                if (needToLoadChan) {
                  try {
                    if (sigrefIdToOddEvenBit != BOTH_CHAN_BIT) {
                      setLoadWaveform(
                        instrument,
                        sigrefID,
                        source,
                        waveformName,
                        mode,
                        actualForceRange,
                        waveformRange,
                        sampleData,
                        forceType,
                        gangMultiplier);
                    }
                    if (isOdd)
                      loadedInfo->isOddChanLoaded = true;
                    else
                      loadedInfo->isEvenChanLoaded = true;
                  }
                  UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
                    propMgr->GetPropertyName(VI_PR_WAVEFORM_LOAD), UTL_VOID)
                }
                waveform->SetStatus((*pinItr).GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
              } //end of pin-loop
            } //end of site-loop
          } //end of else of if (source == VI_SOURCE_VIS || !isAccumChanLoaded)
        } //end of if (source == VI_SOURCE_VIS || needToLoadPasWaveform)
      } //end of if (site != NO_SITES)
      else {
        UTL_ReportError(
          UTL_ERR_INVALID_SITE,
          "No active site (HDVI/WAVEFORM_LOAD)",
          waveform->GetPins(), NO_SITES,
          "Waveform name", StringS(waveform->GetName()),
          __FILE__,
          __LINE__);
        return;
      }
    } //End of all scalar block
    else {
      utl_IREnumM1DIter  sourceItr(sources, pinItr);
      utl_IRFloatM1DIter configIItr(configIs, pinItr);
      utl_IREnumM1DIter  forceTypeItr(forceTypes, pinItr);
      utl_IREnumM1DIter  measTypeItr(measTypes, pinItr);
      utl_IRFloatM1DIter vForceRangeItr(vForceRanges, pinItr);
      utl_IRFloatM1DIter iForceRangeItr(iForceRanges, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      int i(0);
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next(), ++i) {
        FloatS1D const & dataS1D(st.Data[site]);
        double const range(rangeM[site]);
        samplesM[site] = dataS1D.GetSize();
        if (!i) {
          firstNumSamples = dataS1D.GetSize();
        } else {
          if (firstNumSamples != dataS1D.GetSize())
            isDiffNumSamples = true;
        }
        std::vector<double> sampleData;
        for (RFloatS1DIter dataS1DItr = dataS1D.Begin(); !dataS1DItr.End(); ++dataS1DItr) {
          sampleData.push_back(*dataS1DItr);
        }

        // update the waveform loaded status
        int pinIndex(0);
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr, ++pinIndex) {
          VI_SOURCE_TYPE const  source((VI_SOURCE_TYPE) *sourceItr);
          VI_FORCE_TYPE const   forceType((VI_FORCE_TYPE)(*forceTypeItr));
          VI_MEASURE_TYPE const measType((VI_MEASURE_TYPE)(*measTypeItr));
          double const vForceRange(*vForceRangeItr);
          double const iForceRange(*iForceRangeItr);
          double const actualForceRange((forceType == VI_FORCE_I) ?  iForceRange : vForceRange);
          CSC::DMD::CSCForceMode const mode(getForceMeasMode(forceType, measType));
          double const configI(*configIItr);
          unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

          if (waveformForceType != forceType) {
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Waveform force type is different from the pin force type (HDVI/WAVEFORM_LOAD).",
              *pinItr,
              "Waveform name", StringS(waveform->GetName()),
              "Waveform force type", VIForceTypeS(waveformForceType),
              "Pin force type", VIForceTypeS(forceType),
              __FILE__,
              __LINE__);
            return;
          }

          double waveformRange(range);
          if (!promoteForceRange(forceType, source, range, waveformRange, gangMultiplier))
            return;

          if (!isWaveformRangeSetByUser) {
            // If waveform range is not set by user, the peak of the waveform data is used for waveform range.
            // Issue error if the waveform range that is not set by user but bigger than the pin range.
            if (waveformRange > actualForceRange) {
              UTL_ReportError(
                UTL_ERR_INVALID_PARAMETER,
                "Waveform force range is larger than the pin force range (HDVI/WAVEFORM_LOAD).",
                *pinItr,
                "Waveform name", StringS(waveform->GetName()),
                "Waveform force range", addUnitForVIvalue(waveformRange, waveformForceType == VI_FORCE_V ? "V" : "A"),
                "Pin force range", addUnitForVIvalue(actualForceRange, forceType == VI_FORCE_V ? "V" : "A"),
                __FILE__,
                __LINE__);
              return;
            }
            waveformRange = actualForceRange; // use the pin range if user does not set the waveform range
          }

          unsigned int const slot((*pinItr).GetBoardSlot());
          if (source == VI_SOURCE_VIS) {
            if (slot < MAX_SLOTS) {
              setWaveformForceTypeRangeMap(waveformName, slot, site, forceType, waveformRange);
            } else {
              UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                "Invalid slot (HDVI/WAVEFORM_LOAD)",
                *pinItr,
                "Waveform name", StringS(waveform->GetName()),
                __FILE__,
                __LINE__);
            }
            csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
            try {
              setLoadWaveform(
                instrument,
                sigrefID,
                source,
                waveformName,
                mode,
                actualForceRange,
                waveformRange,
                sampleData,
                forceType,
                gangMultiplier);

              waveform->SetStatus((*pinItr).GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
              propMgr->GetPropertyName(VI_PR_WAVEFORM_LOAD), UTL_VOID)
          } else {
            unsigned int const chan((*pinItr).GetBoardChannel());
            if (slot < MAX_SLOTS) {
              setWaveformForceTypeRangeMap(waveformName, slot, site, forceType, waveformRange);

              PasWaveformLoadedInfoMap & loadedInfoMap(pasWaveformLoadedInfoMapSlots[slot]);
              PasWaveformLoadedInfoMap::iterator loadedInfoItr(loadedInfoMap.find(waveformName));
              if (loadedInfoItr == loadedInfoMap.end()) {
                std::pair<PasWaveformLoadedInfoMap::iterator, bool> pr;
                pr = loadedInfoMap.insert(PasWaveformLoadedInfoMap::value_type(
                  waveformName,
                  PasWaveformLoadedInfo()));
                loadedInfoItr = pr.first;
              }
              PasWaveformLoadedInfo & loadedInfo(loadedInfoItr->second);
              bool isOdd(chan % 2);
              bool needToLoadChan(isOdd ? !loadedInfo.isOddChanLoaded : !loadedInfo.isEvenChanLoaded);
              csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
              unsigned int &sigrefIdToOddEvenBit(sigrefIdToOddEvenBitMapSlots[slot][sigrefID]);
              sigrefIdToOddEvenBit |= (isOdd ? ODD_CHAN_BIT : EVEN_CHAN_BIT);

              if (needToLoadChan) {
                try {
                  if (sigrefIdToOddEvenBit != BOTH_CHAN_BIT) {
                    setLoadWaveform(
                      instrument,
                      sigrefID,
                      source,
                      waveformName,
                      mode,
                      actualForceRange,
                      waveformRange,
                      sampleData,
                      forceType,
                      gangMultiplier);
                  }
                  if (isOdd)
                    loadedInfo.isOddChanLoaded = true;
                  else
                    loadedInfo.isEvenChanLoaded = true;
                }
                UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
                  propMgr->GetPropertyName(VI_PR_WAVEFORM_LOAD), UTL_VOID)
              }
              waveform->SetStatus((*pinItr).GetPgid(), site, UTL_WAVEFORM_STATUS_LOADED);
            } else {
              UTL_ReportError(
                UTL_ERR_PARAMETER_OUT_OF_RANGE,
                "Invalid slot (HDVI/WAVEFORM_LOAD)",
                *pinItr,
                "Waveform name", StringS(waveform->GetName()),
                __FILE__,
                __LINE__);
              return;
            }
          }
        }
      }
    } //End of none-all-scalar block
    if (type == VI_WAVEFORM_ARBITRARY) {
      if (isDiffNumSamples)
        waveform->SetPoints(samplesM);
      else
        waveform->SetPoints(UnsignedM(firstNumSamples));
    }
    break;
  }
  default:
    break;
  }
}

void HDVI_PR_WAVEFORM_LOAD::setWaveformForceTypeRangeMap(
  std::string const &waveformName,
  int slot,
  SITE const &site,
  VI_FORCE_TYPE forceType,
  double forceRange)
{
  WaveformForceTypeRangeMap & forceTypeRangeMap(waveformForceTypeRangeMapSlots[slot]);
  WaveformForceTypeRangeMap::iterator forceTypeRangeItr(forceTypeRangeMap.find(waveformName));
  if (forceTypeRangeItr == forceTypeRangeMap.end()) {
    std::pair<WaveformForceTypeRangeMap::iterator, bool> pr;
    pr = forceTypeRangeMap.insert(WaveformForceTypeRangeMap::value_type(
      waveformName,
      WaveformForceTypeRange()));
    forceTypeRangeItr = pr.first;
  }
  WaveformForceTypeRange &forceTypeRange(forceTypeRangeItr->second);
  forceTypeRange.forceType = forceType;
  forceTypeRange.forceRange[site] = forceRange;
}

bool HDVI_PR_WAVEFORM_LOAD::checkWaveformDataAgainstRange(
  UTL_VI_WAVEFORM_LOAD_STRUCT const & st,
  FloatM& rangeM) const
{
  UTL_DSP_WAVEFORM * waveform(st.Waveform);
  WaveformForceType = waveform->GetForceType();

  // calculate the waveform range from the waveform data
  VIWaveformTypeS const type((VIWaveformTypeS)waveform->GetType());
  switch (type) {
  case VI_WAVEFORM_SINE: {
    if (waveform->GetIsRangeSetByUser()) {
      UTL_DSP_SINE_WAVEFORM const * sineWaveform(dynamic_cast<UTL_DSP_SINE_WAVEFORM const *>(waveform));
      FloatM const amplitudeM(sineWaveform->GetAmplitude());
      FloatM const offsetM(sineWaveform->GetOffset());
      if (amplitudeM.GetDataConfig() == SV_SCALAR_S && offsetM.GetDataConfig() == SV_SCALAR_S) {
        double const amplitude(amplitudeM.GetScalarValue());
        double const offset(offsetM.GetScalarValue());
        rangeM = fmax(fabs(amplitude + offset), fabs(amplitude - offset));
      } else {
        for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
          SITE const site(*siteItr);
          double const amplitude(amplitudeM[site]);
          double const offset(offsetM[site]);
          rangeM[site] = fmax(fabs(amplitude + offset), fabs(amplitude - offset));
        }
      }
    } else {
      rangeM = waveform->GetRange();
    }
    break;
  }
  case VI_WAVEFORM_RAMP: {
    UTL_DSP_RAMP_WAVEFORM const * rampWaveform(dynamic_cast<UTL_DSP_RAMP_WAVEFORM const *>(waveform));
    FloatM const startLevelM(rampWaveform->GetStartLevel());
    FloatM const stopLevelM(rampWaveform->GetStopLevel());
    if (startLevelM.GetDataConfig() == SV_SCALAR_S && stopLevelM.GetDataConfig() == SV_SCALAR_S) {
      double const startLevel(fabs(startLevelM.GetScalarValue()));
      double const stopLevel(fabs(stopLevelM.GetScalarValue()));
      rangeM = (startLevel > stopLevel) ? startLevel : stopLevel;
    } else {
      for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        SITE const site(*siteItr);
        double const startLevel(fabs(startLevelM[site]));
        double const stopLevel(fabs(stopLevelM[site]));
        rangeM[site] = (startLevel > stopLevel) ? startLevel : stopLevel;
      }
    }
    break;
  }
  case VI_WAVEFORM_TRIANGLE: {
    UTL_DSP_TRIANGLE_WAVEFORM const * triangleWaveform(
      dynamic_cast<UTL_DSP_TRIANGLE_WAVEFORM const *>(waveform));
    FloatM const startLevelM(triangleWaveform->GetStartLevel());
    FloatM const peakLevelM(triangleWaveform->GetPeakLevel());
    if (startLevelM.GetDataConfig() == SV_SCALAR_S && peakLevelM.GetDataConfig() == SV_SCALAR_S) {
      double const startLevel(fabs(startLevelM.GetScalarValue()));
      double const peakLevel(fabs(peakLevelM.GetScalarValue()));
      rangeM = (startLevel > peakLevel) ? startLevel : peakLevel;
    } else {
      for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
        SITE const site(*siteItr);
        double const startLevel(fabs(startLevelM[site]));
        double const peakLevel(fabs(peakLevelM[site]));
        rangeM[site] = (startLevel > peakLevel) ? startLevel : peakLevel;
      }
    }
    break;
  }
  case VI_WAVEFORM_ARBITRARY: {
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
      SITE const site(*siteItr);
      FloatS1D const & dataS1D(st.Data[site]);
      unsigned int const dataSize(dataS1D.GetSize());
      double max(0.0);
      double min(0.0);
      for (int i = 0; i < dataSize; ++i) {
        double const data(dataS1D[i]);
        if (i == 0) {
          max = data;
          min = data;
        } else {
          if (data > max)
            max = data;
          if (data < min)
            min = data;
        }
      }
      double const absMax(fabs(max));
      double const absMin(fabs(min));
      rangeM[site] = (absMax > absMin) ? absMax : absMin;
    }
    break;
  }
  default:
    break;
  }

  if (waveform->GetIsRangeSetByUser()) {
    // if user range is provided, need to validate data against it
    FloatM userRangeM(waveform->GetRange());
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
      SITE const site(*siteItr);
      double const dataRange(rangeM[site]);
      double const userRange(userRangeM[site]);
      if (dataRange > userRange) {
        UTL_ReportError(
          UTL_ERR_PARAMETER_OUT_OF_RANGE,
          "Waveform data is out of the user provided range (HDVI/WAVEFORM_LOAD).",
          waveform->GetPins(), site,
          "Waveform name", StringS(waveform->GetName()),
          "Waveform data range", addUnitForVIvalue(dataRange, WaveformForceType == VI_FORCE_V ? "V" : "A"),
          "User provided range", addUnitForVIvalue(userRange, WaveformForceType == VI_FORCE_V ? "V" : "A"),
          __FILE__,
          __LINE__);
        return false;
      }
    }
    // waveform data is validated against the user provided range
    rangeM = userRangeM;
  } else {
    // if user range is not provided, use the data range
    waveform->SetRange(rangeM);
  }
  return true;
}

void HDVI_PR_WAVEFORM_LOAD::getWaveformSamples(
  UTL_VI_WAVEFORM_LOAD_STRUCT const & st,
  UnsignedM & samplesM) const
{
  UTL_DSP_WAVEFORM const * waveform(st.Waveform);
  VIWaveformTypeS const type((VIWaveformTypeS)waveform->GetType());
  if (type != VI_WAVEFORM_ARBITRARY) {
    // At this point, the samples has not been set for an arbitrary waveform yet.
    // We can only validate the number of samples for non-arbitrary waveform here.
    samplesM = waveform->GetPoints();
  } else {
    for (SiteIter siteItr = ActiveSites.Begin() ; !siteItr.End() ; ++siteItr) {
      SITE const site(*siteItr);
      FloatS1D const & dataS1D(st.Data[site]);
      samplesM[site] = dataS1D.GetSize();
    }
  }
}

void HDVI_PR_WAVEFORM_LOAD::setLoadWaveform(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_SOURCE_TYPE source,
  std::string const & waveformName,
  CSC::DMD::CSCForceMode mode,
  double actualForceRange,
  double waveformRange,
  std::vector<double> const & sampleData,
  VI_FORCE_TYPE forceType,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setLoadWaveform for an undefined instrument type" << std::endl;
      return;
  }
  if (source == VI_SOURCE_VIS) {
    instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
  } else {
    instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
  }
  instrument->loadWaveform(
    sigrefID,
    waveformName,
    mode,
    (forceType == VI_FORCE_I ? (actualForceRange / gangMultiplier) : actualForceRange),
    (forceType == VI_FORCE_I ? (waveformRange / gangMultiplier) : waveformRange),
    sampleData);
}

bool HDVI_PR_WAVEFORM_PREPARE::Validate(utl_IPinML const &, int const &value) const
{
  // Iterate through selected waveforms
  utl_IPinMLIter pinItr;
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  bool isWaveformPass = true;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  while (waveform) {
    // validate only waveforms with HDVI pins
    // get pins, filtered by hardware type HDVI
    utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
    wpins.SetFilter(utl_HWAttr(VI_HDVI_DRIVER::GetHardwareType()));
    if (!isAnyFilteredPin(wpins)) { // no HDVI pins for this waveform
      // Next waveform
      waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
      continue;
    }

    UnsignedM const loopCountM(waveform->GetLoopCount());
    UnsignedM1D const loopCountM1D(wpins.GetNumPins(), loopCountM);
    if (!propMgr->ValidateProperty(VI_PR_WAVEFORM_LOOP_COUNT, wpins, loopCountM1D)) {
      isWaveformPass =  false;
    }
    FloatM const sampleRateM(waveform->GetSampleRate());
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(wpins, sources));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PrSourceTrigStatusStep->GetScalar(wpins, trigStepStatuses));
    if (isSameSource && isSameTrigStepStatus && sampleRateM.GetDataConfig() == SV_SCALAR_S) {
      VI_SOURCE_TYPE const source(sources.GetScalarValue());
      CONNECT_STATE const  trigStepStatus(trigStepStatuses.GetScalarValue());
      if (source == VI_SOURCE_PAS && trigStepStatus == CONNECT_OFF) {
        // If in the PAS source and the source step trigger is not connected, the sample rate
        // will be used and it needs to be validated. Otherwise, the sample rate is not used
        // since pattern step trigger will trigger to generate the waveform.
        double const sampleRate(sampleRateM.GetScalarValue());
        if (sampleRate < MIN_SAMPLE_RATE_PAS || sampleRate > MAX_SAMPLE_RATE_PAS) {
          std::string const minMaxTxt(sampleRate < MIN_SAMPLE_RATE_PAS ? "Min waveform sample rate" : "Max waveform sample rate");
          UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Waveform sample rate is out range for the PAS mode (HDVI/WAVEFORM_PREPARE).",
            *pinItr,
            "Waveform name", StringS(waveform->GetName()),
            "Waveform sample rate", addUnitForVIvalue(sampleRate, "Hz"),
            minMaxTxt.c_str(), addUnitForVIvalue(sampleRate < MIN_SAMPLE_RATE_PAS ? MIN_SAMPLE_RATE_PAS : MAX_SAMPLE_RATE_PAS, "Hz"),
            __FILE__,
            __LINE__);
            isWaveformPass = false;
        }
      }
    } else {
      FloatM1D const sampleRateM1D(wpins.GetNumPins(), sampleRateM);
      utl_IPinMLIter pinItr;
      utl_IREnumM1DIter sourceItr(sources, pinItr);
      utl_IRFloatM1DIter sampleRateItr(sampleRateM1D, pinItr);
      utl_IREnumM1DIter trigStepStatusItr(trigStepStatuses, pinItr);

      for (pinItr = wpins.Begin() ; !pinItr.End() ; pinItr++) {
        VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
        CONNECT_STATE const trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
        if (source == VI_SOURCE_PAS && trigStepStatus == CONNECT_OFF) {
          // If in the PAS source and the source step trigger is not connected, the sample rate
          // will be used and it needs to be validated. Otherwise, the sample rate is not used
          // since pattern step trigger will trigger to generate the waveform.
          double const sampleRate(*sampleRateItr);
          if (sampleRate < MIN_SAMPLE_RATE_PAS || sampleRate > MAX_SAMPLE_RATE_PAS) {
            std::string const minMaxTxt(sampleRate < MIN_SAMPLE_RATE_PAS ? "Min waveform sample rate" : "Max waveform sample rate");
            UTL_ReportError(
              UTL_ERR_PARAMETER_OUT_OF_RANGE,
              "Waveform sample rate is out range for the PAS mode (HDVI/WAVEFORM_PREPARE).",
              *pinItr,
              "Waveform name", StringS(waveform->GetName()),
              "Waveform sample rate", addUnitForVIvalue(sampleRate, "Hz"),
              minMaxTxt.c_str(), addUnitForVIvalue(sampleRate < MIN_SAMPLE_RATE_PAS ? MIN_SAMPLE_RATE_PAS : MAX_SAMPLE_RATE_PAS, "Hz"),
              __FILE__,
              __LINE__);
            isWaveformPass = false;
          }
        }
      }
    }
    // SPR189744: HDVI waveform (and name) must unique for a source type.
    // Waveform preparation requires that all the source types of the pins are consistent and identical to the waveform source type (determined at waveform load)
    {
      //the waveform load must be invoked before the waveform preparation. pWfInfo should be valid.
      const VI_SOURCE_TYPE* pwfSourceType = WfLoadInfo::find(waveform);
      if (pwfSourceType) {
        VI_SOURCE_TYPE firstSourceType = PrSource->GetCache(wpins.Begin()->GetInstance());
      
        if (!isSameSource ||
            (firstSourceType != *pwfSourceType) ) {
      
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                          "Source type of the all the HDVI pins of the Waveform must not change between VI.LoadWaveform() and VI.PrepareWaveform() (HDVI/WAVEFORM_PREPARE).",
                          *pinItr,
                          "Waveform Name", StringS(waveform->GetName()),
                          "Source type at VI.LoadWaveform()", VISourceS(*pwfSourceType),
                          "Source type at VI.PrepareWaveform()", VISourceS(firstSourceType),
                          __FILE__, __LINE__);
          isWaveformPass =  false;

        }
      }
    }

    // Next waveform
    waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
  }
  return isWaveformPass;
}

void HDVI_PR_WAVEFORM_PREPARE::Write(const utl_IPinML&, int const &)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("WAVEFORM_PREPARE::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a WaveformPrepare for an undefined instrument type" << std::endl;
    return;
  }
  // Iterate through selected waveforms
  UTL_CONST_WAVEFORM_ITERATOR wItr;
  // no need to check for nil mgr since already used in generic driver
  UTL_DSP_WAVEFORM *waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetFirstSelectedWaveform(wItr));
  while (waveform) {
    // write only waveforms with HDVI pins
    // get pins, filtered by hardware type HDVI
    utl_IPinMLIter pinItr;
    utl_IPinML wpins(UTL_GetInternalPinML(waveform->GetSelectedPins()));
    wpins.SetFilter(utl_HWAttr(VI_HDVI_DRIVER::GetHardwareType()));
    UTL_WAVEFORM_TYPE waveType = waveform->GetType();
    if (!isAnyFilteredPin(wpins) || UTL_WAVEFORM_TYPE_NULL_SINE == waveType ||
        (UTL_WAVEFORM_TYPE_ARBITRARY == waveType && static_cast<UTL_DSP_ARBITRARY_WAVEFORM *>(waveform)->IsComplex())) {
      // Next waveform
      waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
      continue;
    }
    // Check the waveform status to make sure it has been loaded before prepare
    // Do not need to set site to DMD hardware here

    std::string const &waveformName(waveform->GetName());
    int firstType(invalidForceType);
    bool isTypeScalar(true);
    double firstRange(MAXDOUBLE);
    bool isRangeScalar(true);
    VIForceTypeM1D loadedForceTypeM1D(wpins.GetNumPins());
    FloatM1D loadedForceRangeM1D(wpins.GetNumPins());
    utl_IRWEnumM1DIter loadedForceTypeItr(loadedForceTypeM1D, pinItr);
    utl_IRWFloatM1DIter loadedForceRangeItr(loadedForceRangeM1D, pinItr);
    for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
      if (waveform->GetStatus((*pinItr).GetPgid(), (*pinItr).GetSite()) < UTL_WAVEFORM_STATUS_LOADED) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "To prepare a waveform, it must be loaded first.",
          *pinItr,
          "Waveform name", StringS(waveform->GetName()),
          __FILE__,
          __LINE__);
        return;
      }
      int const slot((*pinItr).GetBoardSlot());
      if (slot < MAX_SLOTS) {
        SITE const site((*pinItr).GetSite());
        WaveformForceTypeRangeMap & forceTypeRangeMap(waveformForceTypeRangeMapSlots[slot]);
        WaveformForceTypeRangeMap::iterator forceTypeRangeItr(forceTypeRangeMap.find(waveformName));
        if (forceTypeRangeItr != forceTypeRangeMap.end()) {
          WaveformForceTypeRange &forceTypeRange(forceTypeRangeItr->second);
          *loadedForceTypeItr  = forceTypeRange.forceType;
          *loadedForceRangeItr = forceTypeRange.forceRange[site];
          // Save the first type value or check for scalar;
          if (firstType == invalidForceType)
            firstType = *loadedForceTypeItr;
          else if (firstType != *loadedForceTypeItr)
            isTypeScalar = false;
          // Save the first range value or check for scalar;
          if (firstRange == MAXDOUBLE)
            firstRange = *loadedForceRangeItr;
          else if (firstRange != *loadedForceRangeItr)
            isRangeScalar = false;
        } else {
          UTL_ReportError(
            UTL_ERR_PARAMETER_OUT_OF_RANGE,
            "Invalid slot (HDVI/WAVEFORM_LOAD)",
            *pinItr,
            "Waveform name", StringS(waveform->GetName()),
            __FILE__,
            __LINE__);
        }
      }
    }
    if (isTypeScalar)
      loadedForceTypeM1D = static_cast<VI_FORCE_TYPE>(firstType);
    if (isRangeScalar)
      loadedForceRangeM1D = firstRange;

    UnsignedM const totalSamplesM(waveform->GetPoints());
    VIForceTypeS const waveformForceType(waveform->GetForceType());
    FloatM const sampleRateM(waveform->GetSampleRate());
    UnsignedM const loopCountM(waveform->GetLoopCount());
    FloatM const rangeM(waveform->GetRange());
    BoolS const isOffsetUsed(waveform->GetIsSelectionUsed());
    UnsignedM offsetM;
    UnsignedM samplesM;
    unsigned int loadedAddress(0);
    if (isOffsetUsed) {
      offsetM = waveform->GetSelectionStartOffset();
      samplesM = waveform->GetSelectionCount();
      csc::SignalID sigrefID(UTL_DMDGetSignalID(wpins, VI_HDVI_DRIVER::GetHardwareType()));
      try {
        loadedAddress = getWaveformStartAddress(instrument, sigrefID, waveformName);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_WAVEFORM_PREPARE), UTL_VOID)
    }

    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(wpins, sources));
    FloatM1D configIs;
    bool const isSameConfigI(PrConfigI->GetScalar(wpins, configIs));
    VIForceTypeM1D forceTypes;
    bool const isSameForceType(PrForceType->GetScalar(wpins, forceTypes));
    FloatM1D vRanges;
    bool const isSameVRange(PrVForceRange->GetScalar(wpins, vRanges));
    FloatM1D iRanges;
    bool const isSameIRange(PrIForceRange->GetScalar(wpins, iRanges));
    ConnectStateM1D trigStartStatuses;
    bool const isSameTrigStartStatus(PrSourceTrigStatusStart->GetScalar(wpins, trigStartStatuses));
    ConnectStateM1D trigStepStatuses;
    bool const isSameTrigStepStatus(PrSourceTrigStatusStep->GetScalar(wpins, trigStepStatuses));
    VIConnectModeM1D connectModes;
    bool const isSameConnectMode(PrHsConnectMode->GetScalar(wpins, connectModes));

    if (isSameSource               &&
        isSameConfigI              &&
        isSameForceType            &&
        isSameVRange               &&
        isSameIRange               &&
        isSameTrigStartStatus      &&
        isSameTrigStepStatus       &&
        isSameConnectMode          &&
        totalSamplesM.GetDataConfig() == SV_SCALAR_S &&
        sampleRateM.GetDataConfig()   == SV_SCALAR_S &&
        loopCountM.GetDataConfig()    == SV_SCALAR_S &&
        rangeM.GetDataConfig()        == SV_SCALAR_S &&
        loadedForceTypeM1D.GetDataConfig()  == SV_SCALAR_S &&
        loadedForceRangeM1D.GetDataConfig() == SV_SCALAR_S &&
        (!isOffsetUsed ||
         (isOffsetUsed && offsetM.GetDataConfig() == SV_SCALAR_S && samplesM.GetDataConfig() == SV_SCALAR_S)))
    {
      VI_SOURCE_TYPE const  source(sources.GetScalarValue());
      VI_FORCE_TYPE const   forceType(forceTypes.GetScalarValue());
      CONNECT_STATE const   trigStartStatus(trigStartStatuses.GetScalarValue());
      CONNECT_STATE const   trigStepStatus(trigStepStatuses.GetScalarValue());
      VI_CONNECT_MODE const connectMode(connectModes.GetScalarValue());
      unsigned int const    totalSamples(totalSamplesM.GetScalarValue());
      double const          sampleRate(sampleRateM.GetScalarValue());
      unsigned int const    loopCount(loopCountM.GetScalarValue());
      double const configI(configIs.GetScalarValue());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
      if (connectMode == VI_MODE_VM) {
        UTL_ReportError(
          UTL_ERR_INVALID_CONTEXT,
          "Waveform prepare is not supported if connect mode is in Voltmeter mode (HDVI/WAVEFORM_PREPARE).",
          waveform->GetSelectedPins(), NO_SITES,
          "Waveform name", StringS(waveform->GetName()),
          "Connect mode", VIConnectModeS(connectMode),
          __FILE__,
          __LINE__);
        return;
      }
      double const wfRange(rangeM.GetScalarValue());
      VI_FORCE_TYPE const loadedForceType(loadedForceTypeM1D.GetScalarValue());
      double const loadedForceRange(loadedForceRangeM1D.GetScalarValue());
      double const vRange(vRanges.GetScalarValue());
      double const iRange(iRanges.GetScalarValue());
      double const actualForceRange(forceType == VI_FORCE_V ? vRange : iRange);

      if (loadedForceType != forceType) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Loaded waveform force type is different from the pin force type (HDVI/WAVEFORM_PREPARE).",
          *propMgr->GetCurrentPins(), NO_SITES,
          "Waveform name", StringS(waveform->GetName()),
          "Loaded waveform force type", VIForceTypeS(loadedForceType),
          "Pin force type", VIForceTypeS(forceType),
          __FILE__,
          __LINE__);
        return;
      }
      // check if the waveform range used during load waveform is different from the pin force range in prepare waveform
      if (loadedForceRange != actualForceRange) {
        UTL_ReportError(
          UTL_ERR_INVALID_PARAMETER,
          "Loaded waveform force range is different from the pin force range (HDVI/WAVEFORM_PREPARE).",
          waveform->GetSelectedPins(), NO_SITES,
          "Waveform name", StringS(waveform->GetName()),
          "Loaded Waveform force range", addUnitForVIvalue(loadedForceRange, loadedForceType == VI_FORCE_V ? "V" : "A"),
          "Pin force range", addUnitForVIvalue(actualForceRange, forceType == VI_FORCE_V ? "V" : "A"),
          __FILE__,
          __LINE__);
        return;
      }

      unsigned int startAddress(0);
      unsigned int stopAddress(0);
      if (isOffsetUsed) {
        startAddress = loadedAddress + offsetM.GetScalarValue();
        stopAddress = startAddress + samplesM.GetScalarValue() - 1;
        // no need to check the startAddress and stopAddress against the memory size
        // because the waveform load already detects and reports the problem.
      }
      csc::SignalID sigrefID(UTL_DMDGetSignalID(wpins, VI_HDVI_DRIVER::GetHardwareType()));
      try {
        if (isOffsetUsed) {
          setPrepareWaveform(
            instrument,
            sigrefID,
            source,
            sampleRate,
            loopCount,
            trigStartStatus,
            trigStepStatus,
            startAddress,
            stopAddress);
        } else {
          setPrepareWaveform(
            instrument,
            sigrefID,
            source,
            sampleRate,
            loopCount,
            trigStartStatus,
            trigStepStatus,
            waveformName);
        }
        // update the waveform status to prepared state
        for (pinItr = wpins.Begin(); !pinItr.End(); ++pinItr) {
          int const inst((*pinItr).GetInstance());
          waveform->SetStatus((*pinItr).GetPgid(), (*pinItr).GetSite(), UTL_WAVEFORM_STATUS_PREPARED);
          channelToWaveformMap[inst] = std::make_pair(waveformName, waveform);
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_WAVEFORM_PREPARE), UTL_VOID)
    } else {
      utl_IREnumM1DIter   sourceItr(sources, pinItr);
      utl_IRFloatM1DIter  configIItr(configIs, pinItr);
      utl_IREnumM1DIter   forceTypeItr(forceTypes, pinItr);
      utl_IRFloatM1DIter  vRangeItr(vRanges, pinItr);
      utl_IRFloatM1DIter  iRangeItr(iRanges, pinItr);
      utl_IREnumM1DIter   loadedForceTypeItr(loadedForceTypeM1D, pinItr);
      utl_IRFloatM1DIter  loadedForceRangeItr(loadedForceRangeM1D, pinItr);
      utl_IREnumM1DIter   trigStartStatusItr(trigStartStatuses, pinItr);
      utl_IREnumM1DIter   trigStepStatusItr(trigStepStatuses, pinItr);
      utl_IREnumM1DIter   connectModeItr(connectModes, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        unsigned int const totalSamples(totalSamplesM[site]);
        double const       sampleRate(sampleRateM[site]);
        unsigned int const loopCount(loopCountM[site]);
        double const       range(rangeM[site]);
        unsigned int       startAddress(0);
        unsigned int       stopAddress(0);
        if (isOffsetUsed) {
          startAddress = loadedAddress + offsetM[site];
          stopAddress = startAddress + samplesM[site] - 1;
        }

        // iterate pins for a site
        int pinIndex(0);
        for (pinItr = wpins.Begin(site); !pinItr.End(); ++pinItr, ++pinIndex) {
          int const inst((*pinItr).GetInstance());
          VI_SOURCE_TYPE const  source((VI_SOURCE_TYPE)(*sourceItr));
          VI_FORCE_TYPE const   forceType((VI_FORCE_TYPE)  (*forceTypeItr));
          VI_FORCE_TYPE const   loadedForceType((VI_FORCE_TYPE)  (*loadedForceTypeItr));
          double const          loadedForceRange(*loadedForceRangeItr);
          CONNECT_STATE const   trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
          CONNECT_STATE const   trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
          VI_CONNECT_MODE const connectMode((VI_CONNECT_MODE) *connectModeItr);
          double const configI(*configIItr);
          unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
          if (connectMode == VI_MODE_VM) {
            UTL_ReportError(
              UTL_ERR_INVALID_CONTEXT,
              "Waveform prepare is not supported if connect mode is in Voltmeter mode (HDVI/WAVEFORM_PREPARE).",
              *pinItr,
              "Waveform name", StringS(waveform->GetName()),
              "Connect mode", VIConnectModeS(connectMode),
              __FILE__,
              __LINE__);
            return;
          }
          double const vRange(*vRangeItr);
          double const iRange(*iRangeItr);
          double const actualForceRange(forceType == VI_FORCE_V ? vRange : iRange);

          if (loadedForceType != forceType) {
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Loaded waveform force type is different from the pin force type (HDVI/WAVEFORM_PREPARE).",
              *pinItr,
              "Waveform name", StringS(waveform->GetName()),
              "Loaded waveform force type", VIForceTypeS(loadedForceType),
              "Pin force type", VIForceTypeS(forceType),
              __FILE__,
              __LINE__);
            return;
          }
          // check if the waveform range used during load waveform is different from the pin force range in prepare waveform
          if (loadedForceRange != actualForceRange) {
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Loaded waveform force range is different from the pin force range (HDVI/WAVEFORM_PREPARE).",
              *pinItr,
              "Waveform name", StringS(waveform->GetName()),
              "Loaded waveform force range", addUnitForVIvalue(loadedForceRange, loadedForceType == VI_FORCE_V ? "V" : "A"),
              "Pin force range", addUnitForVIvalue(actualForceRange, forceType == VI_FORCE_V ? "V" : "A"),
              __FILE__,
              __LINE__);
            return;
          }
          // no need to check the startAddress and stopAddress against the memory size
          // because the waveform load already detects and reports the problem.

          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (isOffsetUsed) {
              setPrepareWaveform(
                instrument,
                sigrefID,
                source,
                sampleRate,
                loopCount,
                trigStartStatus,
                trigStepStatus,
                startAddress,
                stopAddress);
            } else {
              setPrepareWaveform(
                instrument,
                sigrefID,
                source,
                sampleRate,
                loopCount,
                trigStartStatus,
                trigStepStatus,
                waveformName);
            }
            // update the waveform status to the prepared state
            waveform->SetStatus((*pinItr).GetPgid(), site, UTL_WAVEFORM_STATUS_PREPARED);
            channelToWaveformMap[inst] = std::make_pair(waveformName, waveform);
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
            propMgr->GetPropertyName(VI_PR_WAVEFORM_PREPARE), UTL_VOID)
        }
      }
    }
    // Next waveform
    waveform = dynamic_cast<UTL_DSP_WAVEFORM *>(waveformMgr->GetNextSelectedWaveform(wItr));
  }
}

unsigned int HDVI_PR_WAVEFORM_PREPARE::getWaveformStartAddress(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  std::string const & waveformName)
{
  csc::UINT32 loadedAddress(0);
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a getWaveformStartAddress for an undefined instrument type" << std::endl;
      return loadedAddress;
  }
  std::vector<std::string> waveformNames;
  std::vector<csc::UINT32> addresses;
  std::vector<csc::UINT32> sizes;
  if (instrument != NULL)
  instrument->getLoadedWaveforms(sigrefID, waveformNames, addresses, sizes);
  std::vector<std::string>::iterator waveformNameItr(waveformNames.begin());
  std::vector<csc::UINT32>::iterator addressItr(addresses.begin());
  std::vector<csc::UINT32>::iterator sizeItr(sizes.begin());
  for ( ; waveformNameItr != waveformNames.end(); ++waveformNameItr, ++addressItr, ++sizeItr) {
    if (*waveformNameItr == waveformName) {
      loadedAddress = *addressItr;
      break;
    }
  }
  return loadedAddress;
}

void HDVI_PR_WAVEFORM_PREPARE::setPrepareWaveform(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_SOURCE_TYPE source,
  double sampleRate,
  unsigned int loopCount,
  CONNECT_STATE trigStartStatus,
  CONNECT_STATE trigStepStatus,
  std::string const & waveformName)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setPrepareWaveform for an undefined instrument type" << std::endl;
      return;
    }
  // set sample rate (clock frequency), loop mode, and the run parameters based on the waveform name
  if (source == VI_SOURCE_VIS) {
    instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
    // if loopCount = 0, loop mode is enable; otherwise, disable
    instrument->setLoopMode(sigrefID, ((loopCount == 0) ? true : false));
    instrument->setRunParameters(sigrefID, waveformName);
  } else {
    instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
    // if loopCount = 0, loop mode is enable; otherwise, disable
    instrument->setLoopMode(sigrefID, ((loopCount == 0) ? true : false));
    // TBD: temporary work-around fix to skip the call to setRunParameters in simultor
    if (!isSim())
      instrument->setRunParameters(sigrefID, waveformName);
    if (trigStartStatus == CONNECT_ON) {
      instrument->setClockFrequency(sigrefID, sampleRate);
      instrument->setRunMode(sigrefID, CSC::DMD::HDVI_START_STOP);
    } else if (trigStepStatus == CONNECT_ON) {
      instrument->setRunMode(sigrefID, CSC::DMD::HDVI_SINGLE_STEP);
    } else {
      instrument->setClockFrequency(sigrefID, sampleRate);
      instrument->setRunMode(sigrefID, CSC::DMD::HDVI_SELF_CLOCKED);
    }
  }
}

void HDVI_PR_WAVEFORM_PREPARE::setPrepareWaveform(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_SOURCE_TYPE source,
  double sampleRate,
  unsigned int loopCount,
  CONNECT_STATE trigStartStatus,
  CONNECT_STATE trigStepStatus,
  unsigned int startAddress,
  unsigned int stopAddress)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setPrepareWaveform for an undefined instrument type" << std::endl;
      return;
  }
  // set sample rate (clock frequency), loop mode, and set waveform start/stop addresses
  if (source == VI_SOURCE_VIS) {
    instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
    // if loopCount = 0, loop mode is enable; otherwise, disable
    instrument->setLoopMode(sigrefID, ((loopCount == 0) ? true : false));
  } else {
    instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
    // if loopCount = 0, loop mode is enable; otherwise, disable
    instrument->setLoopMode(sigrefID, ((loopCount == 0) ? true : false));
    if (trigStartStatus == CONNECT_ON) {
      instrument->setClockFrequency(sigrefID, sampleRate);
      instrument->setRunMode(sigrefID, CSC::DMD::HDVI_START_STOP);
    } else if (trigStepStatus == CONNECT_ON) {
      instrument->setRunMode(sigrefID, CSC::DMD::HDVI_SINGLE_STEP);
    } else {
      instrument->setClockFrequency(sigrefID, sampleRate);
      instrument->setRunMode(sigrefID, CSC::DMD::HDVI_SELF_CLOCKED);
    }
  }

  instrument->setStartAddress(sigrefID, startAddress);
  instrument->setStopAddress(sigrefID, stopAddress);
}

void HDVI_PR_WAVEFORM_START::Write (const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("WAVEFORM_START::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a WaveformStart for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;

  // Check the waveform status to make sure it has been loaded before prepare
  // Do not need to set site to DMD hardware here
  bool isSameWaveform(true);
  std::string waveformName("");
  bool needToStartPasWaveform(false);
  PasWaveformStartedInfo * startedInfoSlots[MAX_SLOTS];
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    ChannelToWaveformMap::iterator chanToWaveformItr(channelToWaveformMap.find(inst));
    if (chanToWaveformItr == channelToWaveformMap.end()) {
      UTL_ReportError(
        UTL_ERR_INVALID_CONTEXT,
        "To start a waveform, it must be prepared first.",
        *pinItr,
        UTL_VOID,
        __FILE__,
        __LINE__);
      return;
    }
    {
      // SPR189744: HDVI waveform (and name) must unique for a source type.
      const VI_SOURCE_TYPE* pwfSourceType  = WfLoadInfo::find(chanToWaveformItr->second.second);
      if (pwfSourceType && PrSource->GetCache(inst) != *pwfSourceType) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT, 
                        "Source type of the all the HDVI pins of the Waveform must not change between VI.LoadWaveform() and VI.StartWaveform() (HDVI/WAVEFORM_START).",
                        *pinItr,
                        "Waveform Name", StringS(chanToWaveformItr->second.second->GetName()),
                        "Source type at VI.LoadWaveform()", VISourceS(*pwfSourceType),
                        "Source type at VI.StartWaveform()", VISourceS(PrSource->GetCache(inst)),
                        __FILE__, __LINE__);
        return;
      }
    }

    if (waveformName.empty())
      waveformName = chanToWaveformItr->second.first;
    else if (waveformName != chanToWaveformItr->second.first)
      isSameWaveform = false;

    if (PrSource->GetCache(inst) == VI_SOURCE_PAS) {
      unsigned int const chan((*pinItr).GetBoardChannel());
      unsigned int const slot((*pinItr).GetBoardSlot());
      PasWaveformStartedInfoMap & startedInfoMap(pasWaveformStartedInfoMapSlots[slot]);
      PasWaveformStartedInfoMap::iterator startedInfoItr(startedInfoMap.find(waveformName));
      if (startedInfoItr == startedInfoMap.end()) {
        std::pair<PasWaveformStartedInfoMap::iterator, bool> pr;
        pr = startedInfoMap.insert(PasWaveformStartedInfoMap::value_type(
          waveformName,
          PasWaveformStartedInfo()));
        startedInfoItr = pr.first;
      }
      PasWaveformStartedInfo * startedInfo = startedInfoSlots[slot] = &(startedInfoItr->second);

      bool isOdd(chan % 2);
      if (isOdd && !startedInfo->isOddChanStarted ||
          !isOdd && !startedInfo->isEvenChanStarted)
        needToStartPasWaveform = true;
    }
  }
  UnsignedM samplesM;
  if (isSameWaveform) {
    StringS const waveformNameS(waveformName.c_str());
    UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(waveformMgr, waveformNameS);
    if (waveform)
      samplesM = waveform->GetPoints();
  }

  VISourceM1D sources;
  bool const isSameSource(PrSource->GetScalar(pins, sources));
  FloatM1D configIs;
  bool const isSameConfigI(PrConfigI->GetScalar(pins, configIs));
  VIForceTypeM1D forceTypes;
  bool const isSameForceType(PrForceType->GetScalar(pins, forceTypes));
  ConnectStateM1D trigStartStatuses;
  bool const isSameTrigStartStatus(PrSourceTrigStatusStart->GetScalar(pins, trigStartStatuses));
  ConnectStateM1D trigStepStatuses;
  bool const isSameTrigStepStatus(PrSourceTrigStatusStep->GetScalar(pins, trigStepStatuses));

  typedef std::map<csc::SignalID, unsigned int> SigrefIdToOddEvenBitMap;
  SigrefIdToOddEvenBitMap sigrefIdToOddEvenBitMapSlots[MAX_SLOTS];

  if (isSameSource          &&
      isSameConfigI         &&
      isSameForceType       &&
      isSameTrigStartStatus &&
      isSameTrigStepStatus  &&
      isSameWaveform && samplesM.GetDataConfig() == SV_SCALAR_S)
  {
    VI_SOURCE_TYPE const source(sources.GetScalarValue());
    VI_FORCE_TYPE const  forceType(forceTypes.GetScalarValue());
    CONNECT_STATE const  trigStartStatus(trigStartStatuses.GetScalarValue());
    CONNECT_STATE const  trigStepStatus(trigStepStatuses.GetScalarValue());
    unsigned int const   samples(samplesM.GetScalarValue());
    double const configI(configIs.GetScalarValue());
    unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
    try {
      if (source == VI_SOURCE_VIS || needToStartPasWaveform)
      setStartWaveform(
        instrument,
        sigrefID,
        source,
        trigStartStatus,
        trigStepStatus,
        samples,
        forceType == VI_FORCE_I,
        gangMultiplier > 1);

      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (source == VI_SOURCE_PAS) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          PasWaveformStartedInfo * startedInfo(startedInfoSlots[slot]);
          if (chan % 2)
            startedInfo->isOddChanStarted = true;
          else
            startedInfo->isEvenChanStarted = true; 
        }
        PrRippleConnectPath->SetCache(inst, VI_RIPPLE_SOURCE);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_WAVEFORM_START), IntS(value))
  } else {
    utl_IREnumM1DIter sourceItr(sources, pinItr);
    utl_IRFloatM1DIter configIItr(configIs, pinItr);
    utl_IREnumM1DIter forceTypeItr(forceTypes, pinItr);
    utl_IREnumM1DIter trigStartStatusItr(trigStartStatuses, pinItr);
    utl_IREnumM1DIter trigStepStatusItr(trigStepStatuses, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        ChannelToWaveformMap::iterator chanToWaveformItr(channelToWaveformMap.find(inst));
        StringS const waveformNameS((chanToWaveformItr->second.first).c_str());
        UTL_DSP_WAVEFORM* waveform = FindDSPWaveform(waveformMgr, waveformNameS);
        unsigned int samples(0);
        if (waveform) {
          samplesM = waveform->GetPoints();
          samples = samplesM[site];
        }
        VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));
        VI_FORCE_TYPE const  forceType((VI_FORCE_TYPE)  (*forceTypeItr));
        CONNECT_STATE const  trigStartStatus((CONNECT_STATE) (*trigStartStatusItr));
        CONNECT_STATE const  trigStepStatus((CONNECT_STATE) (*trigStepStatusItr));
        double const configI(*configIItr);
        unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (source == VI_SOURCE_VIS) {
            setStartWaveform(
              instrument,
              sigrefID,
              source,
              trigStartStatus,
              trigStepStatus,
              samples,
              forceType == VI_FORCE_I,
              gangMultiplier > 1);
          } else {
            unsigned int const chan((*pinItr).GetBoardChannel());
            unsigned int const slot((*pinItr).GetBoardSlot());
            PasWaveformStartedInfo * startedInfo(startedInfoSlots[slot]);
            bool isOdd(chan % 2);
            bool needToStartChan(isOdd ? !startedInfo->isOddChanStarted : !startedInfo->isEvenChanStarted);
            unsigned int &sigrefIdToOddEvenBit(sigrefIdToOddEvenBitMapSlots[slot][sigrefID]);
            sigrefIdToOddEvenBit |= (isOdd ? ODD_CHAN_BIT : EVEN_CHAN_BIT);

            if (needToStartChan && sigrefIdToOddEvenBit != BOTH_CHAN_BIT)
              setStartWaveform(
                instrument,
                sigrefID,
                source,
                trigStartStatus,
                trigStepStatus,
                samples,
                forceType == VI_FORCE_I,
                gangMultiplier > 1);

            if (isOdd)
              startedInfo->isOddChanStarted = true;
            else
              startedInfo->isEvenChanStarted = true;
          }
          PrRippleConnectPath->SetCache(inst, VI_RIPPLE_SOURCE);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
          propMgr->GetPropertyName(VI_PR_WAVEFORM_START), IntS(value))
      }
    }
  }
}

void HDVI_PR_WAVEFORM_START::setStartWaveform(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_SOURCE_TYPE source,
  CONNECT_STATE trigStartStatus,
  CONNECT_STATE trigStepStatus,
  unsigned int samples,
  bool isForceCurrent,
  bool isGang)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setStartWaveform for an undefined instrument type" << std::endl;
      return;
  }

  // set to memory mode to execute waveform
  if (source == VI_SOURCE_VIS) {
    CSCInstrumentManager::getIMInstance()->selectVISMemoryMode(sigrefID, isForceCurrent, isGang);
  } else {
    instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_MEMORY);
  }

  // trigger the waveform
  if (trigStartStatus != CONNECT_ON && trigStepStatus != CONNECT_ON) {
    // internal trigger
    if (source == VI_SOURCE_VIS) {
      for(csc::UINT32 i = 0; i < samples; ++i) {
        instrument->trigger(sigrefID, CSC::DMD::INCREMENT);
         MicroSecDelay::wait(2000); // trigger calls checkBusy which including a read
      }
    } else {
      // infinite loop: self-clock is used and stop waveform will stop the loop
      instrument->trigger(sigrefID);
    }
  } else {
      if (!noTriggerAfterStartWF && (source == VI_SOURCE_VIS)) {
          instrument->trigger(sigrefID, CSC::DMD::INCREMENT);
      }
    // external trigger - do nothing here
  }
}

void HDVI_PR_WAVEFORM_STOP::Write (const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("WAVEFORM_STOP::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a WaveformStop for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;

  bool isSameWaveform(true);
  std::string waveformName("");
  bool needToStopPasWaveform(false);
  PasWaveformStartedInfo * startedInfoSlots[MAX_SLOTS];
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    int const inst((*pinItr).GetInstance());
    ChannelToWaveformMap::iterator chanToWaveformItr(channelToWaveformMap.find(inst));
    if (chanToWaveformItr != channelToWaveformMap.end()) {
      if (waveformName.empty())
        waveformName = chanToWaveformItr->second.first;
      else if (waveformName != chanToWaveformItr->second.first)
        isSameWaveform = false;

      if (PrSource->GetCache(inst) == VI_SOURCE_PAS) {
        unsigned int const chan((*pinItr).GetBoardChannel());
        unsigned int const slot((*pinItr).GetBoardSlot());
        PasWaveformStartedInfoMap & startedInfoMap(pasWaveformStartedInfoMapSlots[slot]);
        PasWaveformStartedInfoMap::iterator startedInfoItr(startedInfoMap.find(waveformName));
        if (startedInfoItr == startedInfoMap.end()) {
          std::pair<PasWaveformStartedInfoMap::iterator, bool> pr;
          pr = startedInfoMap.insert(PasWaveformStartedInfoMap::value_type(
            waveformName,
            PasWaveformStartedInfo()));
          startedInfoItr = pr.first;
        }
        PasWaveformStartedInfo * startedInfo = startedInfoSlots[slot] = &(startedInfoItr->second);

        bool isOdd(chan % 2);
        if (isOdd && startedInfo->isOddChanStarted ||
            !isOdd && startedInfo->isEvenChanStarted)
          needToStopPasWaveform = true;
      }
    }
  }

  VISourceM1D sources;
  bool const isSameSource(PrSource->GetScalar(pins, sources));
  typedef std::map<csc::SignalID, unsigned int> SigrefIdToOddEvenBitMap;
  SigrefIdToOddEvenBitMap sigrefIdToOddEvenBitMapSlots[MAX_SLOTS];

  if (isSameSource && isSameWaveform) {
    VI_SOURCE_TYPE const  source(sources.GetScalarValue());

    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
    try {
      if (source == VI_SOURCE_VIS || needToStopPasWaveform)
        setStopWaveform(instrument, sigrefID, source);

      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        if (source == VI_SOURCE_PAS && needToStopPasWaveform) {
          unsigned int const chan((*pinItr).GetBoardChannel());
          unsigned int const slot((*pinItr).GetBoardSlot());
          PasWaveformStartedInfo * startedInfo(startedInfoSlots[slot]);
          if (chan % 2)
            startedInfo->isOddChanStarted = false;
          else
            startedInfo->isEvenChanStarted = false; 
        }
        PrRippleConnectPath->SetCache(inst, VI_RIPPLE_DISCONNECTED);

        // Force value of the forced type is no longer valid, mark dirty
        if (PrForceType->GetCache(inst) == VI_FORCE_V)
          PrVForce->SetCacheDirty(inst);
        else
          PrIForce->SetCacheDirty(inst);
      }
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_WAVEFORM_STOP), IntS(value))
  } else {
    utl_IREnumM1DIter sourceItr(sources, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
        int const inst((*pinItr).GetInstance());
        VI_SOURCE_TYPE const source((VI_SOURCE_TYPE)(*sourceItr));

        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (source == VI_SOURCE_VIS) {
            setStopWaveform(instrument, sigrefID, source);
          } else if (needToStopPasWaveform) {
            unsigned int const chan((*pinItr).GetBoardChannel());
            unsigned int const slot((*pinItr).GetBoardSlot());
            PasWaveformStartedInfo * startedInfo(startedInfoSlots[slot]);
            bool isOdd(chan % 2);
            bool needToStopChan(isOdd ? startedInfo->isOddChanStarted : startedInfo->isEvenChanStarted);
            unsigned int &sigrefIdToOddEvenBit(sigrefIdToOddEvenBitMapSlots[slot][sigrefID]);
            sigrefIdToOddEvenBit |= (isOdd ? ODD_CHAN_BIT : EVEN_CHAN_BIT);

            if (needToStopChan && sigrefIdToOddEvenBit != BOTH_CHAN_BIT)
              setStopWaveform(instrument, sigrefID, source);

            if (isOdd)
              startedInfo->isOddChanStarted = false;
            else
              startedInfo->isEvenChanStarted = false; 
          }
          PrRippleConnectPath->SetCache(inst, VI_RIPPLE_DISCONNECTED);

          // Force value of the forced type is no longer valid, mark dirty
          if (PrForceType->GetCache(inst) == VI_FORCE_V)
            PrVForce->SetCacheDirty(inst);
          else
            PrIForce->SetCacheDirty(inst);
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
          propMgr->GetPropertyName(VI_PR_WAVEFORM_STOP), IntS(value))
      }
    }
  }
}

void HDVI_PR_WAVEFORM_STOP::setStopWaveform(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_SOURCE_TYPE source)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setStopWaveform for an undefined instrument type" << std::endl;
      return;
  }
  // To stop waveform loop, switch to the REGISTER mode
  if (source == VI_SOURCE_VIS) {
    instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
  } else {
    instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
  }
}

void HDVI_PR_WAVEFORM_DELETE::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("WAVEFORM_DELETE::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a WaveformDelete for an undefined instrument type" << std::endl;
    return;
  }
  const UTL_VI_WAVEFORM_DELETE_STRUCT& st = (const UTL_VI_WAVEFORM_DELETE_STRUCT&) value;
  std::string waveformName;

  switch(st.Task) {
  case UTL_VI_WAVEFORM_DELETE_TASK: {
    if (WfLoadInfo::find(st.Waveform) == nullptr)
      break;
    waveformName = st.Waveform->GetName();
    utl_IPinMLIter pinItr;
    VISourceM1D sources;
    bool const isSameSource(PrSource->GetScalar(pins, sources));
    if (isSameSource) {
      VI_SOURCE_TYPE const  source(sources.GetScalarValue());

      csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
      try {
        if (source == VI_SOURCE_VIS)
          instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
        else
          instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
        
        instrument->unloadWaveform(sigrefID, waveformName);
        for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
          unsigned int const slot((*pinItr).GetBoardSlot());
          if (slot < MAX_SLOTS) {
            waveformForceTypeRangeMapSlots[slot].erase(waveformName);
            pasWaveformLoadedInfoMapSlots[slot].erase(waveformName);
            pasWaveformStartedInfoMapSlots[slot].erase(waveformName);
          }
        }
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_WAVEFORM_DELETE), UTL_VOID)
    } else {
      utl_IREnumM1DIter   sourceItr(sources, pinItr);

      UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
      // loop through active sites and set DMD HW sites
      for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
        for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
          VI_SOURCE_TYPE const  source((VI_SOURCE_TYPE)(*sourceItr));
          csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
          try {
            if (source == VI_SOURCE_VIS)
              instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);
            else
              instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);
            
            instrument->unloadWaveform(sigrefID, waveformName);
            unsigned int const slot((*pinItr).GetBoardSlot());
            if (slot < MAX_SLOTS) {
              waveformForceTypeRangeMapSlots[slot].erase(waveformName);
              pasWaveformLoadedInfoMapSlots[slot].erase(waveformName);
              pasWaveformStartedInfoMapSlots[slot].erase(waveformName);
            }
          }
          UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
            propMgr->GetPropertyName(VI_PR_WAVEFORM_DELETE), UTL_VOID)
        }
      }
    }
    WfLoadInfo::erase(st.Waveform);
    break;
  }
  default:
    break;
  }
}

void HDVI_PR_WAVEFORM_SETUP_READ::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("WAVEFORM_SETUP_READ::Write", __FILE__, __LINE__, "M1D");
#endif

  const UTL_VI_WAVEFORM_SETUP_READ_STRUCT& st = (const UTL_VI_WAVEFORM_SETUP_READ_STRUCT&) value;
  utl_IPinMLIter pinItr;

  switch (st.Task) {
  case UTL_VI_WAVEFORM_SETUP_READ_SAMPLE_RATE_TASK: {
    // get sample rate from waveform
    FloatM const sampleRateM((st.Waveform)->GetSampleRate());

    // loop pins and data
    utl_IRWFloatM1DIter sampleRateItr(st.SampleRate, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
      *sampleRateItr = sampleRateM[(*pinItr).GetSite()];
    break;
  }
  case UTL_VI_WAVEFORM_SETUP_READ_RANGE_TASK: {
    // get sample rate from waveform
    FloatM const rangeM((st.Waveform)->GetRange());

    // loop pins and data
    utl_IRWFloatM1DIter rangeItr(st.Range, pinItr);
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
      *rangeItr = rangeM[(*pinItr).GetSite()];
    break;
  }
  default:
    break;
  }
}

/*******************************************************
*****               Misc Section                    ****
*******************************************************/

void HDVI_PR_WAIT::Read (const utl_IPinML& pins, BoolM1D& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("WAIT::Read", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a Wait for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;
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
      unsigned int samples(PrMeasureSamples->GetCache(inst));
      VI_MEASURE_MODE const measMode(PrMeasureMode->GetCache(inst));
      CONNECT_STATE const trigStartStatus(PrMeasureTrigStatusStart->GetCache(inst));
      CONNECT_STATE const trigStepStatus(PrMeasureTrigStatusStep->GetCache(inst));

      if (trigStartStatus == CONNECT_ON ||
          (trigStartStatus == CONNECT_OFF && trigStepStatus == CONNECT_OFF))
      if (measMode == VI_MEASURE_AVERAGE && trigStepStatus == CONNECT_OFF)
        samples = MIN_MEASURE_SAMPLES;

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        csc::UINT32 capturedCount;
        *valueItr = waitForMeasure(instrument, sigrefID, inst, samples, timeout, timer, capturedCount);
      }
      //TBD: need to re-work on the errors
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_WAIT), UTL_VOID)
    }
  }
}

void HDVI_PR_WAIT_FOR_CHARGE::Read (const utl_IPinML& pins, BoolM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWBoolM1DIter valueItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*valueItr) = false;
}

void HDVI_PR_ALARM_STATUS::Read(const utl_IPinML& pins, UTL_GENERIC_STRUCT& value)
{
  UTL_VI_READALARM_STRUCT& st = (UTL_VI_READALARM_STRUCT&) value;  utl_IPinMLIter pinItr;
  utl_IRWIntM1DIter alarmItr (st.Alarms, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*alarmItr) = VI_ALARM_NONE;
}

void HDVI_PR_DUTY_CYCLE_CREDIT::Read(const utl_IPinML& pins, FloatM1D& value)
{
  utl_IPinMLIter pinItr;
  utl_IRWFloatM1DIter creditItr (value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++)
    (*creditItr) = DEFAULT_DUTY_CYCLE_CREDIT;
}

void HDVI_PR_SOURCE::Write (const utl_IPinML& pins, const VISourceM1D& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("SOURCE::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a Source for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;

  // Do this if the HW cannot broadcast (Diamond for multisite/array data)
  // Don't take the data iterator constructor out of this block on Diamond,
  // otherwise it will affect the performance of the single-valued scenario
  // above.
  // use SignalID per pin per site as we do not broadcast

  utl_IREnumM1DIter  sourceItr (value, pinItr);

  UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
      int const inst((*pinItr).GetInstance());
      VI_SOURCE_TYPE const source((VI_SOURCE_TYPE) *sourceItr);

      // detect if any value is modified for a site
      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      if (PrSource->IsRedundant(inst, source)) {
        CSC::DMD::CSCHDVIMode groupMode;
        instrument->getGroupMode(sigrefID, groupMode);
        if ((source == VI_SOURCE_VIS && groupMode == CSC::DMD::HDVI_VIS) ||
            (source == VI_SOURCE_PAS && groupMode == CSC::DMD::HDVI_PAS))
          continue; // nothing has changed, nothing to do for this pin
      }

      VI_GATE_STATE  const gateState(PrGateState->GetCache(inst));
      VI_CONNECT_PATH const path(PrConnectPath->GetCache(inst));
      VI_CONNECT_MODE const hsMode(PrHsConnectMode->GetCache(inst));
      VI_FORCE_TYPE const   forceType(PrForceType->GetCache(inst));
      VI_MEASURE_TYPE const measType(PrMeasureType->GetCache(inst));
      double const vForce(PrVForce->GetCache(inst));
      double const vForceRange(PrVForceRange->GetCache(inst));
      double const newVForceRange(source == VI_SOURCE_VIS ?  DEFAULT_VRANGE : DEFAULT_VRANGE_PAS);
      double const iForce(PrIForce->GetCache(inst));
      double const iForceRange(PrIForceRange->GetCache(inst));
      double const force(forceType == VI_FORCE_I ? iForce : vForce);
      double const configI(PrConfigI->GetCache(inst));
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(configI / MAX_CURRENT)));

      try {
        setSource(
          instrument,
          sigrefID,
          source,
          gateState,
          path,
          hsMode,
          forceType,
          measType,
          force,
          vForceRange,
          iForceRange,
          gangMultiplier);

        // match caches with hardware values
        PrSource->SetCache(inst, source);
        PrVForce->SetCache(inst, 0.0);
        // always set to 0A reguardless the previous source (VIS or PAS) to miminize the complexity
        // since setSource makes sure to set current to 0A as needed.
        PrIForce->SetCache(inst, 0.0);
        PrVForceRange->SetCache(inst, newVForceRange);
        PrVForceRange->SetCacheDirty(inst);
        PrForceType->SetCache(inst, VI_FORCE_V);
        // only do this if output switch is off to match with the hw
        if (!(path == VI_TO_DUT && hsMode != VI_MODE_VM))
          PrGateState->SetCache(inst, VI_GATE_OFF_LOZ);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
        propMgr->GetPropertyName(VI_PR_SOURCE), VISourceS(source))
    }
  }
}

void HDVI_PR_SOURCE::setSource(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_SOURCE_TYPE source,
  VI_GATE_STATE gateState,
  VI_CONNECT_PATH path,
  VI_CONNECT_MODE hsMode,
  VI_FORCE_TYPE forceType,
  VI_MEASURE_TYPE measType,
  double force,
  double vForceRange,
  double iForceRange,
  unsigned int gangMultiplier)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setSource for an undefined instrument type" << std::endl;
      return;
  }
  if (gateState == VI_GATE_ON) {
    if (forceType == VI_FORCE_V) { // force voltage previously
      // force voltage to 0V if not 0V yet
      if (force != 0.0)
        instrument->setVForce(sigrefID, vForceRange, 0.0);
    } else { // force current previously
      // force current to 0A first if not 0A yet
      if (force != 0.0)
        instrument->setIForce(sigrefID, iForceRange / gangMultiplier, 0.0);
      // change force mode to voltage
      CSC::DMD::CSCForceMode const mode(getForceMeasMode(VI_FORCE_V, measType));
      instrument->setForceMode(sigrefID, mode);
      // force voltage to 0V
      instrument->setVForce(sigrefID, vForceRange, 0.0);
    }
  }

  // turn off before switching the source
  instrument->turnOff(sigrefID);

  // switch the source
  if (source == VI_SOURCE_VIS)
    instrument->setGroupMode(sigrefID, CSC::DMD::HDVI_VIS);
  else
    instrument->setGroupMode(sigrefID, CSC::DMD::HDVI_PAS);

  // restore the Output On/Off switch
  if (path == VI_TO_DUT && hsMode != VI_MODE_VM)
    instrument->turnOn(sigrefID);
}

void HDVI_PR_ACCURACY::Write (const utl_IPinML& pins, const VIAccuracyM1D& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("ACCURACY::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a Accuracy for an undefined instrument type" << std::endl;
    return;
  }
  utl_IPinMLIter pinItr;
  if (value.GetDataConfig() == SV_SCALAR_S) {
    VI_ACCURACY_MODE const accuracy(value.GetScalarValue());
    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));
    try {
      if (accuracy == VI_ACCURACY_HIGH)
        instrument->setAccuracyMode(sigrefID, CSC::DMD::HDVI_ACCURACY_HIGH);
      else
        instrument->setAccuracyMode(sigrefID, CSC::DMD::HDVI_ACCURACY_LOW);
    }
    UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
      propMgr->GetPropertyName(VI_PR_ACCURACY), value)
  } else {
    // Do this if the HW cannot broadcast (Diamond for multisite/array data)
    // Don't take the data iterator constructor out of this block on Diamond,
    // otherwise it will affect the performance of the single-valued scenario
    // above.
    // use SignalID per pin per site as we do not broadcast

    utl_IREnumM1DIter accuracyItr (value, pinItr);

    UTL_DMDSites sites(instrument); // dmd active sites will be restored in ~UTL_DMDSites
    // loop through active sites and set DMD HW sites
    for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
      // iterate pins for a site
      for (pinItr = pins.Begin(site); !pinItr.End(); pinItr++) {
        int const inst((*pinItr).GetInstance());
        VI_ACCURACY_MODE const accuracy((VI_ACCURACY_MODE) *accuracyItr);
        csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
        try {
          if (accuracy == VI_ACCURACY_HIGH)
            instrument->setAccuracyMode(sigrefID, CSC::DMD::HDVI_ACCURACY_HIGH);
          else
            instrument->setAccuracyMode(sigrefID, CSC::DMD::HDVI_ACCURACY_LOW);
        }
        // TBD
        //UTL_DMD_HANDLE_EXCEPTIONS(*pinItr,
        //  propMgr->GetPropertyName(VI_PR_ACCURACY), VIAccuracyS(accuracy),
        //  "", UTL_VOID)
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), site,
          propMgr->GetPropertyName(VI_PR_ACCURACY), VIAccuracyS(accuracy))
      }
    }
  }
}

void HDVI_PR_ACCURACY::Read (const utl_IPinML& pins, VIAccuracyM1D& value)   // henk
{
#ifdef TIME_DEBUG
  Region_Timer rt ("ACCURACY::Read", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a Accuracy for an undefined instrument type" << std::endl;
    return;
  }

  utl_IPinMLIter pinItr;
  utl_IRWEnumM1DIter valueIter (value, pinItr);
  CSC::DMD::CSCHDVIAccuracyMode mode;

  // get signal per pin
  for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) {
    csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
    instrument->getAccuracyMode(sigrefID, mode);
    *valueIter = mode;
  }
}

void HDVI_PR_INITIALIZE::Write (const utl_IPinML& pins, const int& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("INITIALIZE::Write", __FILE__, __LINE__, "M1D");
#endif

  CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
  if (instrument == NULL) {
    std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested an Initialize for an undefined instrument type" << std::endl;
    return;
  }
  int val(value);
  utl_IPinMLIter pinItr;
  double settlingTime(0.0);

  UTL_DMDSites sites(instrument);
  // get signal per pin
  // loop through active sites and set DMD HW sites
  for (SITE site = sites.begin(); !sites.atEnd(); site = sites.next()) {
    // iterate pins for a site
    for (pinItr = pins.Begin(site); !pinItr.End(); ++pinItr) {
      int const inst((*pinItr).GetInstance());
      unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(PrConfigI->GetCache((*pinItr).GetInstance()) / MAX_CURRENT)));
      PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);
      channelToWaveformMap.erase(inst);
      VI_GATE_STATE const gateState(PrGateState->GetCache(inst));
      double const oldVForce(PrVForce->GetCache(inst));

      csc::SignalID sigrefID(UTL_DMDGetSignalID(*pinItr));
      try {
        setInit(instrument, sigrefID, gateState);

        // Set default caches for PAS and VIS
        // Misc
        // need to set the source type first
        PrSource->SetCache (inst, VI_SOURCE_VIS);

        // Config/Connect
        PrGateState->SetCache(inst, VI_GATE_OFF_LOZ);
        PrConnectPath->SetCache (inst, UTL::VI_DISCONNECTED);
        PrHsConnectMode->SetCache(inst, VI_MODE_LOCAL);
        PrSwitchMode->SetCache (inst, VI_SWITCH_HOT);

        // Clamp/Force
        PrIClampMin->SetCache (inst, -DEFAULT_ICLAMP * gangMultiplier);
        PrIClampMax->SetCache (inst, DEFAULT_ICLAMP * gangMultiplier);
        PrVClampMin->SetCache (inst, -DEFAULT_VCLAMP);
        PrVClampMax->SetCache (inst, DEFAULT_VCLAMP);
        PrVForce->SetCache (inst, DEFAULT_VOLTAGE);
        PrVForceRange->SetCache (inst, DEFAULT_VRANGE);
        PrIForce->SetCache (inst, DEFAULT_CURRENT);
        PrIForceRange->SetCache (inst, DEFAULT_IRANGE * gangMultiplier);

        // Measure
        PrMeasureInvalid->SetCache(inst, DEFAULT_INVALID_MEASURE_VALUE);
        PrMeasureType->SetCache(inst, VI_MEASURE_I);
        PrMeasureIRange->SetCache(inst, DEFAULT_IRANGE * gangMultiplier);
        PrMeasureVRange->SetCache(inst, DEFAULT_VRANGE);
        PrMeasureMode->SetCache(inst, VI_MEASURE_AVERAGE);
        PrMeasureSamples->SetCache(inst, DEFAULT_MEASURE_SAMPLES);
        PrMeasureDelay->SetCache(inst, MEASURE_DELAY);
        PrMeasureFilterType->SetCache(inst, VI_FILTER_BYPASS);

        // Compensation
        PrCompensationVCLoad->SetCache(inst, CLOAD_1uF);
        PrCompensationVType->SetCache(inst, VI_COMP_MIN_OVERSHOOT);

        // Waveform
        PrWaveformSampleRate->SetCache(inst, MIN_SAMPLE_RATE_PAS);

        // Misc

        // disconnect settling time
        getConnectSettlingTime(CONNECT_OFF, settlingTime);

        // forceV settling time
        getFvSettlingTime(
          oldVForce,
          DEFAULT_VOLTAGE,
          DEFAULT_VRANGE,
          DEFAULT_IRANGE * gangMultiplier,
          CLOAD_1uF,
          VI_COMP_MIN_OVERSHOOT,
          settlingTime);
      }
      UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
        propMgr->GetPropertyName(VI_PR_INITIALIZE), IntS(val))
    }
  }
  // Queue a settling delay:
  if (settlingTime != 0)
    delayMgr->QueueSystemDelay (settlingTime * 1e-6); //us -> s
}

void HDVI_PR_INITIALIZE::setInit(
  CSCInstrumentType *instrument,
  csc::SignalID const & sigrefID,
  VI_GATE_STATE gateState)
{
  if (instrument == NULL) {
      std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a setInit for an undefined instrument type" << std::endl;
      return;
  }
#ifdef HW_DEBUG
  readHwStatus(DBG_ALL, "HDVI_PR_INITIALIZE::setInit(): Begin", instrument, sigrefID);
#endif

  instrument->turnOff(sigrefID);

  // I. set default hardware for PAS

  if (!isSim()) { // TBD: remove this checking when PAS is supported in simulator

  instrument->setGroupMode(sigrefID, CSC::DMD::HDVI_PAS);
  instrument->selectPASMode(sigrefID, CSC::DMD::HDVI_PAS_REGISTER);

  // Config/Connect Section
  instrument->open(sigrefID, CSC::DMD::VIS_CONNS_ALL);

  // Clamp/Force Section
  instrument->setVForce(sigrefID, DEFAULT_VRANGE_PAS, 0.0);

  // Wavefore Section
  instrument->setClockFrequency(sigrefID, MIN_SAMPLE_RATE_PAS);
  }

  // II. set default hardware for VIS

  // Misc Section
  instrument->setGroupMode(sigrefID, CSC::DMD::HDVI_VIS);
  instrument->selectVISMode(sigrefID, CSC::DMD::HDVI_VIS_REGISTER);

  // Config/Connect Section
  instrument->open(sigrefID, CSC::DMD::VIS_CONNS_ALL);
  // TBD: disconnect measure/source triggers here

  // Clamp/Force Section
  instrument->setForceMode(sigrefID, CSC::DMD::IFVM);
  instrument->setVClampHi(sigrefID, MAX_VCLAMP, MAX_VCLAMP);
  instrument->setVClampLo(sigrefID, MIN_VCLAMP, MAX_VCLAMP);
  instrument->setIForce(sigrefID, DEFAULT_IRANGE, 0.0);

  instrument->setForceMode(sigrefID, CSC::DMD::VFIM);
  instrument->setIClampSrc(sigrefID, DEFAULT_ICLAMP, DEFAULT_ICLAMP);
  instrument->setIClampSink(sigrefID, DEFAULT_ICLAMP, DEFAULT_ICLAMP);
  instrument->setVForce(sigrefID, DEFAULT_VRANGE, 0.0);

  // Measure Section

  instrument->clearMeasureMemory(sigrefID);
  instrument->setVLimitHi(sigrefID, DEFAULT_VRANGE, DEFAULT_VRANGE);
  instrument->setILimitHi(sigrefID, DEFAULT_IRANGE, DEFAULT_IRANGE);
  instrument->setSampleAverageCount(sigrefID, DEFAULT_MEASURE_SAMPLES_AVERAGE_COUNT);

  // Compensation Section

  instrument->setVoltageSlewRate(sigrefID,  CSC::DMD::SLEW_NORMAL);
  instrument->setCompensation(sigrefID, CSC::DMD::COMP_NORMAL);

  // Waveform Section

  // Misc Section

  instrument->setAccuracyMode(sigrefID, CSC::DMD::HDVI_ACCURACY_LOW);

//#ifdef HW_DEBUG
//  readHwStatus(DBG_ALL, "HDVI_PR_INITIALIZE::setInit(): End", instrument, sigrefID);
//#endif
}

void HDVI_PR_RAILSV_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("RAILSV_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  UTL_VI_RAILS_SETUP_STRUCT const &val = static_cast<UTL_VI_RAILS_SETUP_STRUCT const &>(value);
  if (val.Task == UTL_AUTO_RAILS_TASK) {
    UTL_ReportError(
      UTL_ERR_PARAMETER_OUT_OF_RANGE,
      "EnableAutoRails is not supported for HDVI.",
      *propMgr->GetCurrentPins(),
      NO_SITES,
      UTL_VOID,
      __FILE__,
      __LINE__);
    return;
  }
}

/*******************************************************
*****              Ripple Section                   ****
*******************************************************/

bool HDVI_PR_CONNECT_RIPPLE_SETUP::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
  const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
  switch (st.Task) {
  case UTL_VI_DISCONNECT_RIPPLE_TASK:
    break; //nothing is passed in so there is nothing to validate
  case UTL_VI_CONNECT_RIPPLE_TASK: {
    if (!propMgr->ValidateProperty(VI_PR_RIPPLE_CONNECT_PATH, pins, st.Path) ||
        !propMgr->ValidateProperty(VI_PR_RIPPLE_MODE, pins, st.Mode)) {
      return false;
    }
    break;
  }
  default:
    //should never reach here
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HDVI_PR_CONNECT_RIPPLE_SETUP)",
      *propMgr->GetCurrentPins(),
      NO_SITES,
      UTL_VOID,
      __FILE__, __LINE__);
    return false;
  }
  return true;
}

void HDVI_PR_CONNECT_RIPPLE_SETUP::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("CONNECT_RIPPLE_SETUP::Write", __FILE__, __LINE__, "M1D");
#endif

  const UTL_VI_CONNECT_RIPPLE_STRUCT& st = (const UTL_VI_CONNECT_RIPPLE_STRUCT&)value;
  switch (st.Task) {
  case UTL_VI_CONNECT_RIPPLE_TASK:
  case UTL_VI_DISCONNECT_RIPPLE_TASK:
    // no-op - so do nothing here
    break;
  default:
    //should never reach here
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (HDVI_PR_CONNECT_RIPPLE_SETUP)",
      *propMgr->GetCurrentPins(),
      NO_SITES,
      UTL_VOID,
      __FILE__, __LINE__);
    break;
  }
}

/*******************************************************
*****     CFM (Connect, Force, Measure) Section     ****
*******************************************************/

void HDVI_PR_CFM::InitSerializerCriteria()
{
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_CONFIG_I,            UTL_CRITERION_SCALAR, PrConfigI);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_COMP_LOAD,           UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  m_Criteria_FIMI.AddInt      (CRITERIA_ID_COMP_TYPE,           UTL_CRITERION_SCALAR, PrCompensationVType);
  m_Criteria_FIMI.AddInt      (CRITERIA_ID_GATE_STATE,          UTL_CRITERION_CONSTANT, PrGateState, VI_GATE_ON);
  m_Criteria_FIMI.AddInt      (CRITERIA_ID_FORCE_TYPE,          UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FIMI.AddInt      (CRITERIA_ID_MEASURE_TYPE,        UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FIMI.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES,     UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_FORCE_VALUE,         UTL_CRITERION_SCALAR, PrIForce);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_FORCE_RANGE,         UTL_CRITERION_SCALAR, PrIForceRange);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_CLAMP_MIN,           UTL_CRITERION_SCALAR, PrVClampMin);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_CLAMP_MAX,           UTL_CRITERION_SCALAR, PrVClampMax);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_MEASURE_RANGE,       UTL_CRITERION_SCALAR, PrMeasureIRange);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_OTHER_FORCE_VALUE,   UTL_CRITERION_SCALAR, PrVForce);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_OTHER_FORCE_RANGE,   UTL_CRITERION_SCALAR, PrVForceRange);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MIN,     UTL_CRITERION_SCALAR, PrIClampMin);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MAX,     UTL_CRITERION_SCALAR, PrIClampMax);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_OTHER_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  m_Criteria_FIMI.AddInt      (CRITERIA_ID_MEASURE_TYPE_CACHE,  UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_FORCE_VALUE_CACHE,   UTL_CRITERION_SCALAR, PrIForce);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_MEASURE_RANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureIRange);
#ifdef CFM_DEBUG_SERIALIZATION
  m_Criteria_FIMI.AddInt      (CRITERIA_ID_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);  // TODO : Determine if this is really needed
  m_Criteria_FIMI.AddInt      (CRITERIA_ID_FORCE_TYPE_CACHE,      UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FIMI.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_CACHE, UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_FORCE_RANGE_CACHE,     UTL_CRITERION_SCALAR, PrIForceRange);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_CLAMP_MIN_CACHE,       UTL_CRITERION_SCALAR, PrVClampMin);
  m_Criteria_FIMI.AddDouble   (CRITERIA_ID_CLAMP_MAX_CACHE,       UTL_CRITERION_SCALAR, PrVClampMax);
#endif

  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_CONFIG_I,            UTL_CRITERION_SCALAR, PrConfigI);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_COMP_LOAD,           UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  m_Criteria_FIMV.AddInt      (CRITERIA_ID_COMP_TYPE,           UTL_CRITERION_SCALAR, PrCompensationVType);
  m_Criteria_FIMV.AddInt      (CRITERIA_ID_GATE_STATE,          UTL_CRITERION_CONSTANT, PrGateState, VI_GATE_ON);
  m_Criteria_FIMV.AddInt      (CRITERIA_ID_FORCE_TYPE,          UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FIMV.AddInt      (CRITERIA_ID_MEASURE_TYPE,        UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FIMV.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES,     UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_FORCE_VALUE,         UTL_CRITERION_SCALAR, PrIForce);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_FORCE_RANGE,         UTL_CRITERION_SCALAR, PrIForceRange);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_CLAMP_MIN,           UTL_CRITERION_SCALAR, PrVClampMin);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_CLAMP_MAX,           UTL_CRITERION_SCALAR, PrVClampMax);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_MEASURE_RANGE,       UTL_CRITERION_SCALAR, PrMeasureVRange);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_OTHER_FORCE_VALUE,   UTL_CRITERION_SCALAR, PrVForce);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_OTHER_FORCE_RANGE,   UTL_CRITERION_SCALAR, PrVForceRange);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MIN,     UTL_CRITERION_SCALAR, PrIClampMin);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MAX,     UTL_CRITERION_SCALAR, PrIClampMax);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_OTHER_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  m_Criteria_FIMV.AddInt      (CRITERIA_ID_MEASURE_TYPE_CACHE,  UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_FORCE_VALUE_CACHE,   UTL_CRITERION_SCALAR, PrIForce);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_MEASURE_RANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureVRange);
#ifdef CFM_DEBUG_SERIALIZATION
  m_Criteria_FIMV.AddInt      (CRITERIA_ID_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);  // TODO : Determine if this is really needed
  m_Criteria_FIMV.AddInt      (CRITERIA_ID_FORCE_TYPE_CACHE,      UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FIMV.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_CACHE, UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_FORCE_RANGE_CACHE,     UTL_CRITERION_SCALAR, PrIForceRange);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_CLAMP_MIN_CACHE,       UTL_CRITERION_SCALAR, PrVClampMin);
  m_Criteria_FIMV.AddDouble   (CRITERIA_ID_CLAMP_MAX_CACHE,       UTL_CRITERION_SCALAR, PrVClampMax);
#endif

  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_CONFIG_I,            UTL_CRITERION_SCALAR, PrConfigI);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_COMP_LOAD,           UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  m_Criteria_FVMI.AddInt      (CRITERIA_ID_COMP_TYPE,           UTL_CRITERION_SCALAR, PrCompensationVType);
  m_Criteria_FVMI.AddInt      (CRITERIA_ID_GATE_STATE,          UTL_CRITERION_CONSTANT, PrGateState, VI_GATE_ON);
  m_Criteria_FVMI.AddInt      (CRITERIA_ID_FORCE_TYPE,          UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FVMI.AddInt      (CRITERIA_ID_MEASURE_TYPE,        UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FVMI.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES,     UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_FORCE_VALUE,         UTL_CRITERION_SCALAR, PrVForce);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_FORCE_RANGE,         UTL_CRITERION_SCALAR, PrVForceRange);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_CLAMP_MIN,           UTL_CRITERION_SCALAR, PrIClampMin);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_CLAMP_MAX,           UTL_CRITERION_SCALAR, PrIClampMax);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_MEASURE_RANGE,       UTL_CRITERION_SCALAR, PrMeasureIRange);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_OTHER_FORCE_VALUE,   UTL_CRITERION_SCALAR, PrIForce);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_OTHER_FORCE_RANGE,   UTL_CRITERION_SCALAR, PrIForceRange);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MIN,     UTL_CRITERION_SCALAR, PrVClampMin);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MAX,     UTL_CRITERION_SCALAR, PrVClampMax);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_OTHER_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureVRange);
  m_Criteria_FVMI.AddInt      (CRITERIA_ID_MEASURE_TYPE_CACHE,  UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_FORCE_VALUE_CACHE,   UTL_CRITERION_SCALAR, PrVForce);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_MEASURE_RANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureIRange);
#ifdef CFM_DEBUG_SERIALIZATION
  m_Criteria_FVMI.AddInt      (CRITERIA_ID_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);  // TODO : Determine if this is really needed
  m_Criteria_FVMI.AddInt      (CRITERIA_ID_FORCE_TYPE_CACHE,      UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FVMI.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_CACHE, UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_FORCE_RANGE_CACHE,     UTL_CRITERION_SCALAR, PrVForceRange);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_CLAMP_MIN_CACHE,       UTL_CRITERION_SCALAR, PrIClampMin);
  m_Criteria_FVMI.AddDouble   (CRITERIA_ID_CLAMP_MAX_CACHE,       UTL_CRITERION_SCALAR, PrIClampMax);
#endif

  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_CONFIG_I,            UTL_CRITERION_SCALAR, PrConfigI);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_COMP_LOAD,           UTL_CRITERION_SCALAR, PrCompensationVCLoad);
  m_Criteria_FVMV.AddInt      (CRITERIA_ID_COMP_TYPE,           UTL_CRITERION_SCALAR, PrCompensationVType);
  m_Criteria_FVMV.AddInt      (CRITERIA_ID_GATE_STATE,          UTL_CRITERION_CONSTANT, PrGateState, VI_GATE_ON);
  m_Criteria_FVMV.AddInt      (CRITERIA_ID_FORCE_TYPE,          UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FVMV.AddInt      (CRITERIA_ID_MEASURE_TYPE,        UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FVMV.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES,     UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_FORCE_VALUE,         UTL_CRITERION_SCALAR, PrVForce);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_FORCE_RANGE,         UTL_CRITERION_SCALAR, PrVForceRange);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_CLAMP_MIN,           UTL_CRITERION_SCALAR, PrIClampMin);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_CLAMP_MAX,           UTL_CRITERION_SCALAR, PrIClampMax);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_MEASURE_RANGE,       UTL_CRITERION_SCALAR, PrMeasureVRange);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_OTHER_FORCE_VALUE,   UTL_CRITERION_SCALAR, PrIForce);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_OTHER_FORCE_RANGE,   UTL_CRITERION_SCALAR, PrIForceRange);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MIN,     UTL_CRITERION_SCALAR, PrVClampMin);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_OTHER_CLAMP_MAX,     UTL_CRITERION_SCALAR, PrVClampMax);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_OTHER_MEASURE_RANGE, UTL_CRITERION_SCALAR, PrMeasureIRange);
  m_Criteria_FVMV.AddInt      (CRITERIA_ID_MEASURE_TYPE_CACHE,  UTL_CRITERION_SCALAR, PrMeasureType);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_FORCE_VALUE_CACHE,   UTL_CRITERION_SCALAR, PrVForce);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_MEASURE_RANGE_CACHE, UTL_CRITERION_SCALAR, PrMeasureVRange);
#ifdef CFM_DEBUG_SERIALIZATION
  m_Criteria_FVMV.AddInt      (CRITERIA_ID_GATE_STATE_CACHE,      UTL_CRITERION_SCALAR, PrGateState);  // TODO : Determine if this is really needed
  m_Criteria_FVMV.AddInt      (CRITERIA_ID_FORCE_TYPE_CACHE,      UTL_CRITERION_SCALAR, PrForceType);
  m_Criteria_FVMV.AddUnsigned (CRITERIA_ID_MEASURE_SAMPLES_CACHE, UTL_CRITERION_SCALAR, PrMeasureSamples);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_FORCE_RANGE_CACHE,     UTL_CRITERION_SCALAR, PrVForceRange);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_CLAMP_MIN_CACHE,       UTL_CRITERION_SCALAR, PrIClampMin);
  m_Criteria_FVMV.AddDouble   (CRITERIA_ID_CLAMP_MAX_CACHE,       UTL_CRITERION_SCALAR, PrIClampMax);
#endif
}

bool HDVI_PR_CFM::Validate (const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value) const
{
    // This is the normal (typical) validation; there is no extended validation.
    const UTL_VI_CFM_STRUCT& st = (const UTL_VI_CFM_STRUCT&)value;
    bool isPass(true);
    bool isValidFType(true);
    bool isValidMType(true);

    switch (st.Task) {
    case UTL_VI_CFM_DISCONNECT_TASK :
        break; // there is nothing to validate for this task

    case UTL_VI_CFM_SETUP_AND_START_TASK : {
        // => First validate all things that can be validated without a pin loop

        // Invalid Force Type
        if ( (VI_FORCE_V != st.ForceType) && (VI_FORCE_I != st.ForceType) ) {
            isValidFType = false;
            isPass = false;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Force Type (HDVI/VI_PR_CFM)",
                    NO_SITES, IntS(st.ForceType), __FILE__, __LINE__);
        }

        // Invalid Measure Type
        // Note : Marketing does not require CFM to support VI_MEASURE_VDIFF
        if ( (VI_MEASURE_V != st.MeasType) && (VI_MEASURE_I != st.MeasType) ) {
            isValidMType = false;
            isPass = false;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Measure Type (HDVI/VI_PR_CFM)",
                    NO_SITES, IntS(st.MeasType), __FILE__, __LINE__);
        }

        // Invalid Samples
        if ( (st.Samples < MIN_MEASURE_SAMPLES) || (MAX_MEASURE_SAMPLES < st.Samples) ) {
            isPass = false;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Invalid Sample Count (HDVI/VI_PR_CFM)",
                    NO_SITES, UnsignedS(st.Samples), __FILE__, __LINE__);
        }

        // Invalid Connect Sequence
        switch ( st.ConnectSequence ) {
        case VI_CONNECT_BEFORE :
        case VI_DISCONNECT_AFTER :
        case VI_CONNECT_AND_DISCONNECT :
        case VI_NO_CONNECT :
            break;
        default :
            isPass = false;
            UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Connect Sequence (HDVI/VI_PR_CFM)",
                    NO_SITES, IntS(st.ConnectSequence), __FILE__, __LINE__);
        }

        CSC::DMD::CSCForceMode mode(getForceMeasMode(st.ForceType, st.MeasType));
        double const measRange(fabs(st.MeasRange));

        // Invalid Measure Voltage Range (Measure Current Range is checked in the pin loop due to ganging dependency)
        if ( isValidFType && isValidMType && (CSC::DMD::IFVM == mode) && (CSCHDVI::VIS_VRANGE_7V < measRange) ) {
            isPass = false;
            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure voltage range exceeds capability of the HDVI VIS mode (HDVI/VI_PR_CFM)",
                    NO_SITES, addUnitForVIvalue(st.MeasRange, "V"), __FILE__, __LINE__);
        }

        // => Validate all things that require a pin loop (try to minimize the number of pin loops)

        bool firstFVcheck(true);

        for ( utl_IPinMLIter pinItr(pins.Begin()); !pinItr.End(); ++pinItr ) {
          int const inst((*pinItr).GetInstance());
          VI_SOURCE_TYPE const source(PrSource->GetCache(inst));
          double const maxI(PrConfigI->GetCache(inst));

          if ( VI_SOURCE_PAS == source ) {
            isPass = false;
            UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "Measurements are not supported in the PAS mode (HDVI/VI_PR_CFM)",
                            *pinItr, VISourceS(source), __FILE__, __LINE__);
          } else {
            if ( isValidFType ) {
              // The caller specified measure range is ignored for modes VFVM & IFIM.
              // In these modes, the caller specified force range is used to select the measure range.

              // Invalid Measure Current Range
              if ( isValidMType && (CSC::DMD::VFIM == mode) && (maxI < measRange) ) {
                isPass = false;
                UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure current range exceeds capability of the HDVI VIS mode (HDVI/VI_PR_CFM)",
                                *pinItr, addUnitForVIvalue(st.MeasRange, "A"), __FILE__, __LINE__);
              }

              // Invalid Force Value
              // Invalid Force Range
              // Invalid Clamp Max Value
              // Invalid Clamp Min Value
              if ( VI_FORCE_V == st.ForceType ) {
                // At this point, source is always VIS and st Force and IClamp elements are invariant, so only need to check them one time
                if ( firstFVcheck ) {
                  isPass &= PrForceVsetup->validateVForceVRangeIClamps(pinItr, source, st.ForceValue, st.ForceRange, st.ClampMax, st.ClampMin);
                  firstFVcheck = false;
                }
              } else {
                // At this point, source is always VIS and st Force and VClamp elements are invariant.
                // However, ganging may be different per pin; so need to do this checking per pin.
                // TODO : possible very small performance improvement if only check VClamps once ala firstVClampcheck flag
                unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(maxI / MAX_CURRENT)));
                isPass &= PrForceIsetup->validateIForceIRangeVClamps(pinItr, source, gangMultiplier, st.ForceValue, st.ForceRange, st.ClampMax, st.ClampMin);
              }
            }
          }
        }

#ifdef DO_PT_CONSTRAINT_CHECKING
//        if ( !LtxSoftwareUnitTest ) {
          if ( VI_FORCE_V == st.ForceType ) {
              // Check the user value against the pin type constraints (if any were defined for this property)
              PINTYPE_CONSTRAINT_TYPE const &cs_type(propMgr->GetPropertyConstraintType(VI_PR_VFORCE));  // validate against PINTYPE_VOLTAGE
              if (0 <= cs_type) {
                  static FloatM cs_min, cs_max;
                  if (propMgr->GetCurrentPins()->GetConstraints(cs_type, cs_min, cs_max)) {
                      if ((st.ForceValue < cs_min.GetScalarValue()) || (cs_max.GetScalarValue() < st.ForceValue)) {
                          isPass = false;
                          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE,
                                  "Force value is out of pin type voltage constraints range (HDVI)",
                                  *propMgr->GetCurrentPins(),
                                  NO_SITES,
                                  "Value", addUnitForVIvalue(st.ForceValue, "V"),
                                  "Min Value", addUnitForVIvalue(cs_min.GetScalarValue(), "V"),
                                  "Max Value", addUnitForVIvalue(cs_max.GetScalarValue(), "V"),
                                  __FILE__, __LINE__);
                      }
                  }
              }
          }
//        }
#endif
        // TODO : If Measurement Engine is Busy or Armed, report an error (can't change settings unless idle)
        break;
    }
    default:
        isPass = false;
        UTL_ReportError(UTL_ERR_INVALID_PARAMETER, "Unsupported Task (HDVI/VI_PR_CFM)",
                NO_SITES, IntS(st.Task), __FILE__, __LINE__);
    }

    return(isPass);
}

void HDVI_PR_CFM::Write(const utl_IPinML& pins, const UTL_GENERIC_STRUCT& value)
{
#ifdef TIME_DEBUG
    Region_Timer rt ("CFM::Write", __FILE__, __LINE__, "M1D");
#endif

    CSCInstrumentType *instrument(VI_HDVI_DRIVER::GetInstrumentPtr());
    if ( NULL == instrument ) {
        std::cout << __FILE__ << ": " << __LINE__ << ": " << "Requested a CFM for an undefined instrument type" << std::endl;
        return;
    }
    static UTL_ErrorValueList errorValueList;
    const UTL_VI_CFM_STRUCT& st = (const UTL_VI_CFM_STRUCT&)value;
    double settlingTime(0.0);

    switch ( st.Task ) {
    case UTL_VI_CFM_DISCONNECT_TASK: {  // Disconnect without hot switching
#if defined(CFM_DEBUG)
        std::cout << "HDVI_PR_CFM::Write(UTL_VI_CFM_DISCONNECT_TASK)" << std::endl;
#endif
        // Since HDVI has a hardware disable of the force output, there is no need for S/W to perform:
        //   VI_GATE_OFF_LOZ
        //   Wait for the gate to settle
        PrConnectSetup->disconnect(pins, instrument, settlingTime);

        // Queue a settling delay:
        if ( 0.0 < settlingTime ) {
            delayMgr->QueueSystemDelay(settlingTime * 1e-6); //us -> s
        }
        break;
    }

    case UTL_VI_CFM_SETUP_AND_START_TASK: {
#if defined(CFM_DEBUG)
        std::cout << "HDVI_PR_CFM::Write(UTL_VI_CFM_SETUP_AND_START_TASK)" << std::endl;
        unsigned int dbgFields(DBG_CONNECT | DBG_CLAMP | DBG_FORCE | DBG_MEASURE);
#endif
        // First determine what setup changes will be needed and
        // if a change is needed whether it can be done via broadcast

        enum { GangBy1index = 0, GangBy2index, GangBy4index, GangBy8index, numValidGangIndex, unusedGangIndex };
        bool busyStatus(false);
        // bool mixedGangMultipliers(false);
        bool usedGangMultiplier[numValidGangIndex] = { false };
        bool usedGanging(false);
        unsigned int lastGangMultiplier(0);
        unsigned short const gangIndex[1 + MAX_GANGED_CHANNELS] = {  // index by gangMultiplier to determine which actualXxxRange to use
                unusedGangIndex, GangBy1index,    GangBy2index,    unusedGangIndex, GangBy4index,
                unusedGangIndex, unusedGangIndex, unusedGangIndex, GangBy8index
        };
        unsigned short minUsedGangIndex(sizeof(gangIndex)/sizeof(unsigned short));  // an initial value greater than the possible valid values
        unsigned short setupNeeded(CFM_SETUP_UNCHANGED);
        double actualForceRange[numValidGangIndex] = { 0.0 }; // a place holder value so Valgrind doesn't squawk about un-init data
        double actualMeasRange[numValidGangIndex] = { 0.0 };  // a place holder value so Valgrind doesn't squawk about un-init data
        std::vector<HDVI_CFM_GATEON_STRUCT> gateOnData;

        // Setup using UTL scalar oriented serialization
        int const numPins(pins.GetNumPins());
        utl_IPinMLIter pinItr(pins.Begin(UTL_SiteInfo::GetFirstActiveSite()));

        for ( ; !pinItr.End(); ++pinItr ) {
            int inst = (*pinItr).GetInstance();
            double const maxI(PrConfigI->GetCache(inst));
            unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(maxI / MAX_CURRENT)));

            if ( gangMultiplier != lastGangMultiplier ) {
                // if ( 0 != lastGangMultiplier )
                //    mixedGangMultipliers = true;

                if ( false == usedGangMultiplier[gangIndex[gangMultiplier]] ) {
                    usedGangMultiplier[gangIndex[gangMultiplier]] = true;

                    // promote the force range before checking its cached value to determine if the force range needs to be changed
                    if ( !promoteForceRange(st.ForceType, VI_SOURCE_VIS, st.ForceRange, actualForceRange[gangIndex[gangMultiplier]], gangMultiplier) ) {
                        return;
                    }
                    // promote the measure range before checking its cached value to determine if the measure range needs to be changed
                    if ( !promoteMeasRange(st.MeasType, st.MeasRange, actualMeasRange[gangIndex[gangMultiplier]], gangMultiplier, PrDynamicGangingEnable->GetCache(inst)) ) {
                        return;
                    }
                    if ( ((VI_FORCE_V == st.ForceType) && (VI_MEASURE_V == st.MeasType)) ||
                         ((VI_FORCE_I == st.ForceType) && (VI_MEASURE_I == st.MeasType)) ) {
                        if ( actualForceRange[gangIndex[gangMultiplier]] < actualMeasRange[gangIndex[gangMultiplier]] ) {
                            StringS unitMeasS = st.MeasType == VI_MEASURE_V ? "V" : "A";
                            StringS unitForceS = st.ForceType == VI_FORCE_V ? "V" : "A";
                            UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Measure range exceeds force range.",
                                    *pinItr,
                                    "Measure Range",            addUnitForVIvalue(actualMeasRange[gangIndex[gangMultiplier]], unitMeasS),
                                    "Min value of force range", addUnitForVIvalue(-actualForceRange[gangIndex[gangMultiplier]], unitForceS),
                                    "Max value of force range", addUnitForVIvalue(actualForceRange[gangIndex[gangMultiplier]], unitForceS),
                                    __FILE__, __LINE__);
                            return;
                        } else {
                            actualMeasRange[gangIndex[gangMultiplier]] = actualForceRange[gangIndex[gangMultiplier]];
                        }
                    }
                    if ( 1 < gangMultiplier )
                        usedGanging = true;
                    if ( gangIndex[gangMultiplier] < minUsedGangIndex )
                        minUsedGangIndex = gangIndex[gangMultiplier];
                }
                lastGangMultiplier = gangMultiplier;
            }
        }

        // Disallow temp pins groups since HDVI and UTL_SERIALIZER_SCALAR are both not amenable to them
        UTL_SERIALIZER_SCALAR serializer(pins, ((VI_FORCE_I == st.ForceType) ?
                        ((VI_MEASURE_I == st.MeasType) ? m_Criteria_FIMI : m_Criteria_FIMV) :
                        ((VI_MEASURE_I == st.MeasType) ? m_Criteria_FVMI : m_Criteria_FVMV)),
                        false);

        // register the Run Time Values (RTV's) with the serializer
        serializer.SetInt      (CRITERIA_ID_FORCE_TYPE,      st.ForceType);
        serializer.SetInt      (CRITERIA_ID_MEASURE_TYPE,    st.MeasType);
        serializer.SetUnsigned (CRITERIA_ID_MEASURE_SAMPLES, st.Samples);
        serializer.SetDouble   (CRITERIA_ID_FORCE_VALUE,     st.ForceValue);
        serializer.SetDouble   (CRITERIA_ID_FORCE_RANGE,     actualForceRange[minUsedGangIndex]);
        serializer.SetDouble   (CRITERIA_ID_CLAMP_MIN,       st.ClampMin);
        serializer.SetDouble   (CRITERIA_ID_CLAMP_MAX,       st.ClampMax);
        serializer.SetDouble   (CRITERIA_ID_MEASURE_RANGE,   actualMeasRange[minUsedGangIndex]);

        UTL_SERIALIZER_DMD_ITER siter(serializer, instrument);

        // get signal for broadcasting to the specified pins (for this instrument only)
        csc::SignalID sigrefID(UTL_DMDGetSignalID(pins, VI_HDVI_DRIVER::GetHardwareType()));

        // avoid an "incorrect" measurement caused by a potential previous differential measurement
        instrument->disconnectDiffMeasPair(sigrefID);

        // In certain conditions, the gang flag in the instrument service layer needs to be restored
        bool gangFlag(false);
        bool restoreGangFlag(false);
        if ( usedGanging && (VI_MEASURE_I == st.MeasType) ) {
            if ( actualMeasRange[minUsedGangIndex] <= CSCHDVI::VIS_IRANGE_1mA ) {
                restoreGangFlag = true;
                instrument->getGangFlag(sigrefID, gangFlag);
            }
        }

        if ( (VI_CONNECT_BEFORE == st.ConnectSequence) || (VI_CONNECT_AND_DISCONNECT == st.ConnectSequence) )
            setupNeeded |= CFM_CONNECT_NEEDED;

        VIGateStateM1D gateState(numPins);
        PrGateState->Get(pins, gateState);
        if ( gateState.AnyEqual(VI_GATE_OFF_LOZ) )
            setupNeeded |= CFM_GATE_ON_NEEDED;

        // The scalar serializer should result in either no loops (all Force & Measure attributes are already the desired values)
        // or 1 loop (UTL_SERIALIZER_ITER::PARALLEL_GROUPS mode) that will broadcast to all specified pins or N (1 < N) loops that
        // is a per pin per site full serialization (UTL_SERIALIZER_ITER::SERIAL_GROUP mode).
        // Within the loop,
        // - for criteria with RTV's, the new value should match the RTV and the old value should match the cache
        //   from the first pin/site of the group.
        // - for criteria without RTV's, don't try to access a new value (will cause a crash) and
        //   the old value should match the cache from the first pin/site of the group.
        // - For mode UTL_SERIALIZER_ITER::PARALLEL_GROUPS, it is possible the old value will not reflect the state of
        //   all sites for the pins.
        // N.B. Don't let the scalar serializer automatically update the property cache's!
        // In the case of mixedGangMultipliers, it doesn't have the correct values; and for properties without RTV's it
        // will corrupt the property cache for instances other than the first pin/site of a group with the value from the
        // first pin/site of the group.

        UTL_SERIALIZER_ITER::MODE mode(UTL_SERIALIZER_ITER::ALL_GROUPS);
#if defined(CFM_DEBUG_SERIALIZATION)
        int loop(0);
#endif

        for ( siter.Begin(mode, false); !siter.End(); ++siter ) {
            //unsigned short thisFM_setupNeeded(CFM_SETUP_UNCHANGED);
            unsigned short thisFM_setupNeeded(setupNeeded & CFM_GATE_ON_NEEDED);
            mode = siter.GetCurrentMode();  // for code after the loop, this allows determination that the loop was entered
#if defined(CFM_DEBUG_SERIALIZATION)
            ++loop;
            const utl_PinSRec&          srec    = siter.GetPinSRec();
            utl_IPinML                  ipinml  = siter.GetIPinML();
            const LTXC::Core::Resource& res     = ipinml.GetFilteredTesterBusResource();
            double   maxI  = siter.GetOldDoubleValue  (CRITERIA_ID_CONFIG_I);
            unsigned int const gangFactor(static_cast<unsigned int>(static_cast<int>(maxI / MAX_CURRENT)));
            unsigned short const gangIdx(gangIndex[gangFactor]);
            double   cLoad = siter.GetOldDoubleValue  (CRITERIA_ID_COMP_LOAD);
            int      cType = siter.GetOldIntValue     (CRITERIA_ID_COMP_TYPE);
            int      newGS = siter.GetNewIntValue     (CRITERIA_ID_GATE_STATE);
            int      oldGS = siter.GetOldIntValue     (CRITERIA_ID_GATE_STATE_CACHE);
            int      newFT = siter.GetNewIntValue     (CRITERIA_ID_FORCE_TYPE);
            int      oldFT = siter.GetOldIntValue     (CRITERIA_ID_FORCE_TYPE_CACHE);
            int      newMT = siter.GetNewIntValue     (CRITERIA_ID_MEASURE_TYPE);
            int      oldMT = siter.GetOldIntValue     (CRITERIA_ID_MEASURE_TYPE_CACHE);
            unsigned newMS = siter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
            unsigned oldMS = siter.GetOldUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES_CACHE);
            double   newFV = siter.GetNewDoubleValue  (CRITERIA_ID_FORCE_VALUE);
            double   oldFV = siter.GetOldDoubleValue  (CRITERIA_ID_FORCE_VALUE_CACHE);
            double   newFR = siter.GetNewDoubleValue  (CRITERIA_ID_FORCE_RANGE);
            double   oldFR = siter.GetOldDoubleValue  (CRITERIA_ID_FORCE_RANGE_CACHE);
            double   newCL = siter.GetNewDoubleValue  (CRITERIA_ID_CLAMP_MIN);
            double   oldCL = siter.GetOldDoubleValue  (CRITERIA_ID_CLAMP_MIN_CACHE);
            double   newCH = siter.GetNewDoubleValue  (CRITERIA_ID_CLAMP_MAX);
            double   oldCH = siter.GetOldDoubleValue  (CRITERIA_ID_CLAMP_MAX_CACHE);
            double   newMR = siter.GetNewDoubleValue  (CRITERIA_ID_MEASURE_RANGE);
            double   oldMR = siter.GetOldDoubleValue  (CRITERIA_ID_MEASURE_RANGE_CACHE);
            double   oldOFV = siter.GetOldDoubleValue (CRITERIA_ID_OTHER_FORCE_VALUE);
            double   oldOFR = siter.GetOldDoubleValue (CRITERIA_ID_OTHER_FORCE_RANGE);
            double   oldOCL = siter.GetOldDoubleValue (CRITERIA_ID_OTHER_CLAMP_MIN);
            double   oldOCH = siter.GetOldDoubleValue (CRITERIA_ID_OTHER_CLAMP_MAX);
            double   oldOMR = siter.GetOldDoubleValue (CRITERIA_ID_OTHER_MEASURE_RANGE);
            std::cout << " Loop: " << loop << "; Mode: "
                      << ((UTL_SERIALIZER_ITER::SERIAL_GROUP == mode) ? "S" :
                          (UTL_SERIALIZER_ITER::PARALLEL_GROUPS == mode) ? "P" : "?")
                      << ";";
            if ( UTL_SERIALIZER_ITER::SERIAL_GROUP == mode ) {
                SITE site = srec.GetSite();
                std::cout << " Site: " << site << ";";
            }
            std::cout << std::endl;
            std::cout << "  Pgid(PinSRec, IPinML):(" << srec.GetPgid() << " , " << ipinml.GetPgid() << ")"
                      << "; Pins: " << UTL_GetPinMLFromPgid(ipinml.GetPgid()) << "; Res: " << res << std::endl;
            std::cout << "\tMaxI : " << maxI << "; GangFactor : " << gangFactor
                      << "; CompType : " << VICompensationTypeS(cType) << "; CapLoad : " << cLoad << ";" << std::endl;
            std::cout << "\tGateState(Old, New):(" << VIGateStateS(oldGS) << " , " << VIGateStateS(newGS) << ");" << std::endl;
            std::cout << "\tForceType(Old, New):(" << VIForceTypeS(oldFT) << " , " << VIForceTypeS(newFT) << ");" << std::endl;
            std::cout << "\tMeasType(Old, New):(" << VIMeasureTypeS(oldMT) << " , " << VIMeasureTypeS(newMT) << ");" << std::endl;
            std::cout << "\tMeasSamp(Old, New):(" << oldMS << " , " << newMS << ");"
                      << "  MeasRange(Old, New):(" << oldMR << " , " << newMR << ");"
                      << std::endl;
            std::cout << "\tForceVal(Old, New):(" << oldFV << " , " << newFV << ");"
                      << "  ForceRange(Old, New):(" << oldFR << " , " << newFR << ");"
                      << "  ClampMin(Old, New):(" << oldCL << " , " << newCL << ");"
                      << "  ClampMax(Old, New):(" << oldCH << " , " << newCH << ");"
                      << std::endl;
            std::cout << "\tActual New ForceRange:(" << actualForceRange[gangIdx] << "); MeasRange:(" << actualMeasRange[gangIdx] << ");"
                      << std::endl;
            std::cout << "\tOther ForceVal:(" << oldOFV << ");"
                      << "  ForceRange:(" << oldOFR << ");"
                      << "  ClampMin:(" << oldOCL << ");"
                      << "  ClampMax:(" << oldOCH << ");"
                      << "  MeasRange:(" << oldOMR << ");"
                      << std::endl;
#endif
            unsigned int const gangMultiplier(static_cast<unsigned int>(static_cast<int>(siter.GetOldDoubleValue(CRITERIA_ID_CONFIG_I) / MAX_CURRENT)));

            // Brute force all Force and Measure properties to be updated if any force or measure property is being changed.
            thisFM_setupNeeded |= (CFM_FORCE_TYPE | CFM_FORCE_VALUE | CFM_FORCE_RANGE | CFM_CLAMP_MAX | CFM_CLAMP_MIN | CFM_FORCE_SETUP_NEEDED);
            thisFM_setupNeeded |= (CFM_MEAS_TYPE | CFM_MEAS_RANGE | CFM_MEAS_SAMPLES | CFM_MEAS_SETUP_NEEDED);

            setupNeeded |= thisFM_setupNeeded;

            if ( VI_FORCE_V == st.ForceType ) {
                // Determine amount of settle time that will be needed
                if ( UTL_SERIALIZER_ITER::SERIAL_GROUP == mode ) { 
                    double const               iMeasRange(((VI_MEASURE_I == st.MeasType) ?
                                                 actualMeasRange[gangIndex[gangMultiplier]] :
                                                 siter.GetOldDoubleValue(CRITERIA_ID_OTHER_MEASURE_RANGE)) / gangMultiplier);
                    double const               compLoad(siter.GetOldDoubleValue(CRITERIA_ID_COMP_LOAD));
                    VI_COMPENSATION_TYPE const compType(static_cast<VI_COMPENSATION_TYPE>(siter.GetOldIntValue(CRITERIA_ID_COMP_TYPE)));

                    getFvSettlingTime(siter.GetOldDoubleValue(CRITERIA_ID_FORCE_VALUE_CACHE), siter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE),
                            actualForceRange[gangIndex[gangMultiplier]], iMeasRange, compLoad, compType, settlingTime);
                } else {
                    utl_IPinML ipins(siter.GetIPinML());
                    for ( utl_IPinMLIter piter(ipins.Begin()); !piter.End(); ++piter ) {
                        int const inst = (*piter).GetInstance();
                        double const vForce = PrVForce->GetCache(inst);
                        double const iMeasRange(((VI_MEASURE_I == st.MeasType) ?
                                              actualMeasRange[gangIndex[gangMultiplier]] :
                                              PrMeasureIRange->GetCache(inst)) / gangMultiplier);
                        double const               compLoad = PrCompensationVCLoad->GetCache(inst);
                        VI_COMPENSATION_TYPE const compType = PrCompensationVType->GetCache(inst);

                        getFvSettlingTime(vForce, siter.GetNewDoubleValue(CRITERIA_ID_FORCE_VALUE),
                            actualForceRange[gangIndex[gangMultiplier]], iMeasRange, compLoad, compType, settlingTime);
                    }
                }
            }

            try {
                if ( !setupFM(siter, instrument, thisFM_setupNeeded, gangMultiplier, gateOnData,
                              actualForceRange[gangIndex[gangMultiplier]], actualMeasRange[gangIndex[gangMultiplier]]) ) {
                    return;
                }
            }
            UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES, errorValueList)
        }

        if ( restoreGangFlag && !(setupNeeded & CFM_MEAS_RANGE) ) {
            restoreGangFlag = false;
        }

        // Handle connect and gate on setup steps

        if ( setupNeeded & CFM_CONNECT_NEEDED ) {
            instrument->close(sigrefID, CSC::DMD::VIS_SENSE);
            instrument->open(sigrefID, CSC::DMD::VIS_FORCE_LOOP);

            // perform a read from the H/W in order to flush out all register writes to hardware and let the relays mostly settle before gating on
            instrument->isBusy(sigrefID, busyStatus);
            MicroSecDelay::wait(125);

            instrument->turnOn(sigrefID);

            getConnectSettlingTime(CONNECT_ON, settlingTime);
        }

        if ( setupNeeded & CFM_GATE_ON_NEEDED ) {
            // Update the pins indicated in the vector of gateOnData
            std::vector<HDVI_CFM_GATEON_STRUCT>::const_iterator valueItr(gateOnData.begin());
            std::vector<HDVI_CFM_GATEON_STRUCT>::const_iterator end(gateOnData.end());
            for ( ; valueItr != end; ++valueItr ) {
                // Need to keep this code in sync with HDVI_PR_GATE_STATE::setGateState() VI_GATE_ON case
                instrument->setForceMode((*valueItr).SigRefID, getForceMeasMode(st.ForceType, st.MeasType));
                if ( VI_FORCE_V == st.ForceType ) { // force voltage
                    instrument->setIClampSrc((*valueItr).SigRefID, (*valueItr).ClampMax, (*valueItr).ClampMax);
                    instrument->setIClampSink((*valueItr).SigRefID, (*valueItr).ClampMin, (*valueItr).ClampMin);
                    instrument->setVForce((*valueItr).SigRefID, (*valueItr).ForceRange, (*valueItr).ForceValue);
                } else { // force current
                    double const vClampMaxRange(fabs((*valueItr).ClampMax));
                    double const vClampMinRange(fabs((*valueItr).ClampMin));
                    double const vClampRange(vClampMaxRange >= vClampMinRange ? vClampMaxRange : vClampMinRange);
                    instrument->setVClampHi((*valueItr).SigRefID, (*valueItr).ClampMax, vClampRange); // use auto-range for clamp
                    instrument->setVClampLo((*valueItr).SigRefID, (*valueItr).ClampMin, vClampRange); // use auto-range for clamp
                    instrument->setIForce((*valueItr).SigRefID, (*valueItr).ForceRange, (*valueItr).ForceValue);
                    if ( VI_MEASURE_V == st.MeasType ) {
                        // restore voltage measure range in case gate-off changed the hw range to a voltage force range
                        instrument->setVLimitHi((*valueItr).SigRefID, (*valueItr).MeasRange, (*valueItr).MeasRange);
                    } else {
                        instrument->setILimitHi((*valueItr).SigRefID, (*valueItr).MeasRange, (*valueItr).MeasRange);
                    }
                }
            }
        }

        // perform a read from the H/W in order to flush out all register writes to hardware before issuing the cpu trigger
        instrument->isBusy(sigrefID, busyStatus);

        // Queue a settling delay:
        if ( 0.0 < settlingTime ) {
            delayMgr->QueueSystemDelay(settlingTime * 1e-6); //us -> s
        }

        // Update the pins cache for the connect and gate on properties.
        // Also update other items that could not be (more efficiently) done within the serialization loop
        for ( pinItr = pins.Begin(); !pinItr.End(); ++pinItr ) {
            int inst = (*pinItr).GetInstance();

            if ( restoreGangFlag ) {
                csc::SignalID const sigrefID_pin(UTL_DMDGetSignalID(*pinItr));
                instrument->setGangFlag(sigrefID_pin, gangFlag);
            }

            PrMeasureMode->SetCache(inst, VI_MEASURE_AVERAGE);
            PrCapturedCount->SetCache(inst, INVALID_CAPTURED_SAMPLE_COUNT);

            if ( setupNeeded & CFM_CONNECT_NEEDED ) {
                PrConnectPath->SetCache(inst, VI_TO_DUT);
                PrHsConnectMode->SetCache(inst, VI_MODE_REMOTE);
            }
            if ( setupNeeded & CFM_GATE_ON_NEEDED ) {
                PrGateState->SetCache(inst, VI_GATE_ON);
            }
        }

#if defined(CFM_DEBUG)
        readHwStatus(dbgFields, "HDVI_PR_CFM::setupCFM():", instrument, sigrefID);
#endif

        // delay for queued delays plus callers requested settleTime
        if ( 0.0 < st.SettlingTime ) {
            // N.B. delays greater than MAX_STABLE_DELAY tend to be variably inaccurate on the long side.
            //      So break them down into the domain of stable delays.
            for ( double t_delay(0.0); t_delay < st.SettlingTime; ) {
                double delay(st.SettlingTime - t_delay);
                if ( MAX_STABLE_DELAY < delay ) delay = MAX_STABLE_DELAY;
                delayMgr->Wait(delay);
                t_delay += delay;
            }
        } else {
            delayMgr->Wait(st.SettlingTime);
        }

        // Start Measurement
        try {
#if defined(CFM_DEBUG)
            std::cout << "HDVI_PR_CFM::Write(UTL_VI_CFM_SETUP_AND_START_TASK) start measurement sigrefID = 0x"
                      << std::setw(4) << std::hex << std::setfill('0') << sigrefID << std::dec << std::endl;
#endif
            instrument->startMeasure(sigrefID); // trigger all sites and pins together
        }
        UTL_DMD_HANDLE_EXCEPTIONS(*propMgr->GetCurrentPins(), NO_SITES,
          propMgr->GetPropertyName(VI_PR_MEASURE_TYPE), VIMeasureTypeS(st.MeasType),
          propMgr->GetPropertyName((VI_MEASURE_I == st.MeasType) ? VI_PR_MEASURE_IRANGE : VI_PR_MEASURE_VRANGE), FloatS(st.MeasRange))
        break;
    }

    default:
        // Should never get here thanks to Validate
        break;
    }
}

bool HDVI_PR_CFM::setupFM(UTL_SERIALIZER_DMD_ITER& siter, CSCInstrumentType *instrument, unsigned short setupNeeded,
                          unsigned int gangMultiplier, std::vector<HDVI_CFM_GATEON_STRUCT>& gateOnData,
                          double actualForceRange, double actualMeasRange)
{
    unsigned short const setup_actions = setupActions[setupNeeded & CFM_SETUP_NEEDED];

    // get signal per pingroup (for this instrument only)
    csc::SignalID sigrefID(siter.GetSignalID(VI_HDVI_DRIVER::GetHardwareType()));

    VI_FORCE_TYPE newFT = static_cast<VI_FORCE_TYPE>(siter.GetNewIntValue(CRITERIA_ID_FORCE_TYPE));
    VI_MEASURE_TYPE newMT = static_cast<VI_MEASURE_TYPE>(siter.GetNewIntValue(CRITERIA_ID_MEASURE_TYPE));
    VI_MEASURE_TYPE oldMT = static_cast<VI_MEASURE_TYPE>(siter.GetOldIntValue(CRITERIA_ID_MEASURE_TYPE_CACHE));
    unsigned newMS = siter.GetNewUnsignedValue(CRITERIA_ID_MEASURE_SAMPLES);
    double   newFV = siter.GetNewDoubleValue  (CRITERIA_ID_FORCE_VALUE);
    double   oldFV = siter.GetOldDoubleValue  (CRITERIA_ID_FORCE_VALUE_CACHE);
    double   newFR = actualForceRange;  // siter.GetNewDoubleValue  (CRITERIA_ID_FORCE_RANGE) is not always correct when mixedGangMultipliers is true
    double   newCL = siter.GetNewDoubleValue  (CRITERIA_ID_CLAMP_MIN);
    double   newCH = siter.GetNewDoubleValue  (CRITERIA_ID_CLAMP_MAX);
    double   newMR = actualMeasRange;  // siter.GetNewDoubleValue  (CRITERIA_ID_MEASURE_RANGE) is not always correct when mixedGangMultipliers is true
    double   oldMR = siter.GetOldDoubleValue  (CRITERIA_ID_MEASURE_RANGE_CACHE);

#if defined(CFM_DEBUG)
    std::cout << "HDVI_PR_CFM::setupFM() sigrefID = 0x"
              << std::setw(4) << std::hex << std::setfill('0') << sigrefID << std::dec << std::endl;
    std::cout << "  setupNeeded= 0x" << std::setw(4) << std::hex << std::setfill('0') << setupNeeded << std::dec;
    std::cout << " ;  setupActions= 0x" << std::setw(2) << std::hex << std::setfill('0') << setup_actions << std::dec << std::endl;
#endif

    if ( setup_actions & CFM_DISABLE_FORCE ) {
        instrument->turnOff(sigrefID);
    }

    // If a gate on is not needed, then we can infer that the gate is already on
    bool const gateIsOn(0 == (setup_actions & CFM_GATE_ON));
    bool gateOnDataNeeded(!gateIsOn);

    // Make certain hot switching will not occur; e.g. in a scenario where the connect was performed prior to the CFM call
    // but its settling time has not yet expired before we start forcing.
    delayMgr->WaitForSystem(); // to prevent glitches after connect

    if ( setup_actions & CFM_SETUP_FORCE ) {
        if ( gateIsOn || (0.0 == newFV) ) {
            gateOnDataNeeded = false;

            // Measure type changes will be handled in the CFM_SETUP_MEASURE section
            VI_MEASURE_TYPE const measType(oldMT);

            if ( VI_FORCE_V == newFT ) {
                bool needToForce(true);
                if ( setupNeeded & (CFM_CLAMP_MAX | CFM_CLAMP_MIN) ) {
                    PrForceVsetup->setVoltage(instrument, sigrefID, newFV, newFR, newCL, newCH,
                            measType, VI_SOURCE_VIS, gangMultiplier, needToForce);
                } else {
                    PrForceVsetup->setVoltage(instrument, sigrefID, newFV, newFR,
                            measType, VI_SOURCE_VIS, needToForce);
                }
            } else {  // VI_FORCE_I == newFT
                bool needToForce((setupNeeded & (CFM_FORCE_VALUE | CFM_FORCE_RANGE)) ? true : false);
                double oldIForce(!needToForce ? newFV : oldFV);
                double const iMeasRange((VI_MEASURE_I == newMT) ? newMR : (oldMR / gangMultiplier));

                if ( setupNeeded & (CFM_CLAMP_MAX | CFM_CLAMP_MIN) ) {
                    PrForceIsetup->setCurrent(instrument, sigrefID, newFV, oldIForce, newFR, iMeasRange, newCL, newCH,
                            measType, gangMultiplier, needToForce);
                } else {
                    PrForceIsetup->setCurrent(instrument, sigrefID, newFV, oldIForce, newFR, iMeasRange,
                            measType, gangMultiplier, needToForce);
                }
            }
        }
    }

    if ( setup_actions & CFM_SETUP_MEASURE ) {
        if ( setupNeeded & CFM_MEAS_TYPE ) {
            CSC::DMD::CSCForceMode const mode(getForceMeasMode(newFT, newMT));
            instrument->setForceMode(sigrefID, mode);
        }
        if ( setupNeeded & CFM_MEAS_RANGE ) {
            if ( VI_MEASURE_V == newMT ) {
                instrument->setVLimitHi(sigrefID, newMR, newMR);
            } else {
                double const mIrange(newMR / gangMultiplier);
                instrument->setILimitHi(sigrefID, mIrange, mIrange);
            }
        }
        if ( setupNeeded & CFM_MEAS_SAMPLES ) {
            instrument->setSampleAverageCount(sigrefID, newMS);
        }
    }

    if ( gateOnDataNeeded ) {
        if ( VI_FORCE_V == newFT ) {
            double mRange((VI_MEASURE_V == newMT) ? newMR : (newMR / gangMultiplier));
            gateOnData.push_back(HDVI_CFM_GATEON_STRUCT(sigrefID, newFV, newFR,
                                                        (newCH / gangMultiplier), (fabs(newCL) / gangMultiplier), mRange));
        } else {
            double fRange(newFR / gangMultiplier);
            double mRange((VI_MEASURE_V == newMT) ? newMR : (newMR / gangMultiplier));
            gateOnData.push_back(HDVI_CFM_GATEON_STRUCT(sigrefID, newFV, fRange, newCH, newCL, mRange));
        }
    }

    // Update the pins cache for the properties with RTV's that were modified above or will be modified when the Gate On is performed.
    if ( UTL_SERIALIZER_ITER::SERIAL_GROUP == siter.GetCurrentMode() ) {
        int inst = siter.GetPinSRec().GetInstance();
        if ( setup_actions & CFM_SETUP_FORCE ) {
            if ( setupNeeded & CFM_FORCE_TYPE )
                PrForceType->SetCache(inst, newFT);
            if ( VI_FORCE_V == newFT ) {
                if ( setupNeeded & CFM_FORCE_VALUE )
                    PrVForce->SetCache(inst, newFV);
                if ( setupNeeded & CFM_FORCE_RANGE )
                    PrVForceRange->SetCache(inst, newFR);
                if ( setupNeeded & CFM_CLAMP_MAX )
                    PrIClampMax->SetCache(inst, newCH);
                if ( setupNeeded & CFM_CLAMP_MIN )
                    PrIClampMin->SetCache(inst, newCL);
            } else {
                if ( setupNeeded & CFM_FORCE_VALUE )
                    PrIForce->SetCache(inst, newFV);
                if ( setupNeeded & CFM_FORCE_RANGE )
                    PrIForceRange->SetCache(inst, newFR);
                if ( setupNeeded & CFM_CLAMP_MAX )
                    PrVClampMax->SetCache(inst, newCH);
                if ( setupNeeded & CFM_CLAMP_MIN )
                    PrVClampMin->SetCache(inst, newCL);
            }
        }
        if ( setup_actions & CFM_SETUP_MEASURE ) {
            if ( setupNeeded & CFM_MEAS_TYPE )
                PrMeasureType->SetCache(inst, newMT);
            if ( setupNeeded & CFM_MEAS_RANGE ) {
                if ( VI_MEASURE_V == newMT )
                    PrMeasureVRange->SetCache(inst, newMR);
                else
                    PrMeasureIRange->SetCache(inst, newMR);
            }
            if ( setupNeeded & CFM_MEAS_SAMPLES )
                PrMeasureSamples->SetCache(inst, newMS);
        }
    } else {
        utl_IPinML ipins(siter.GetIPinML());
        for ( utl_IPinMLIter pinItr(ipins.Begin()); !pinItr.End(); ++pinItr ) {
            int inst = (*pinItr).GetInstance();
            if ( setup_actions & CFM_SETUP_FORCE ) {
                if ( setupNeeded & CFM_FORCE_TYPE )
                    PrForceType->SetCache(inst, newFT);
                if ( VI_FORCE_V == newFT ) {
                    if ( setupNeeded & CFM_FORCE_VALUE )
                        PrVForce->SetCache(inst, newFV);
                    if ( setupNeeded & CFM_FORCE_RANGE )
                        PrVForceRange->SetCache(inst, newFR);
                    if ( setupNeeded & CFM_CLAMP_MAX )
                        PrIClampMax->SetCache(inst, newCH);
                    if ( setupNeeded & CFM_CLAMP_MIN )
                        PrIClampMin->SetCache(inst, newCL);
                } else {
                    if ( setupNeeded & CFM_FORCE_VALUE )
                        PrIForce->SetCache(inst, newFV);
                    if ( setupNeeded & CFM_FORCE_RANGE )
                        PrIForceRange->SetCache(inst, newFR);
                    if ( setupNeeded & CFM_CLAMP_MAX )
                        PrVClampMax->SetCache(inst, newCH);
                    if ( setupNeeded & CFM_CLAMP_MIN )
                        PrVClampMin->SetCache(inst, newCL);
                }
            }
            if ( setup_actions & CFM_SETUP_MEASURE ) {
                if ( setupNeeded & CFM_MEAS_TYPE )
                    PrMeasureType->SetCache(inst, newMT);
                if ( setupNeeded & CFM_MEAS_RANGE ) {
                    if ( VI_MEASURE_V == newMT )
                        PrMeasureVRange->SetCache(inst, newMR);
                    else
                        PrMeasureIRange->SetCache(inst, newMR);
                }
                if ( setupNeeded & CFM_MEAS_SAMPLES )
                    PrMeasureSamples->SetCache(inst, newMS);
            }
        }
    }

    return true;
}

/*******************************************************
*****              PinType Section                  ****
*******************************************************/
HDVI_PIN_TYPE_INTERPRETER::HDVI_PIN_TYPE_INTERPRETER(UTL_DRIVER* parent_driver, int hw_type, int maxResourcesPerBucket) :
  VI_PIN_TYPE_INTERPRETER(parent_driver, hw_type), UsageMap(0)
{
  maxResources = maxResourcesPerBucket * UTL_RESOURCE_MANAGER::instance()->GetCagesPerTester();
  UsageMap = new int[maxResources];
  memset(UsageMap, char(-1), sizeof(int) * maxResources);
}

HDVI_PIN_TYPE_INTERPRETER::~HDVI_PIN_TYPE_INTERPRETER()
{
  if (UsageMap != NULL) {
    delete []UsageMap;
    UsageMap = NULL;
  }
}

void HDVI_PIN_TYPE_INTERPRETER::Write(const utl_IPinML &pins, const UTL_GENERIC_STRUCT &value)
{
#ifdef TIME_DEBUG
  Region_Timer rt ("PIN_TYPE_INTERPRETER::Write", __FILE__, __LINE__, "M1D");
#endif

  // The base class needs to be called first in order to initialize the
  // constraints tracking infrasructure.
  VI_PIN_TYPE_INTERPRETER::Write (pins, value);

  const UTLPinTypeStruct &pt_struct = (const UTLPinTypeStruct &)value;
  if (pt_struct.DoReset) {
    memset(UsageMap, char(-1), sizeof (int) * maxResources); // reset our usage map, new configuration coming
    return;
  }
  UTLPinType PT = pt_struct.PinTypeObjID;
  if (PT.Valid())
  {
    int num_channels = 1;
    FloatS ICCMax = MAX_CURRENT;
    if (PT.GetBasicType() == PINTYPE_VI_PIN)
    {
      UTLVIPinType PPT = PT.GetVIPinType();
      if (PPT.Valid() && PPT.CheckControlFlag(UTLVIPinType::AllowGanging)) {
        ICCMax = PPT.GetMaxAbsoluteCurrent();
        if (ICCMax != UTL_VOID)	// user defined current
          num_channels = (int)ceil((double)ICCMax / MAX_CURRENT);
        if ((num_channels > 0) && (num_channels <= MAX_GANGED_CHANNELS))
          num_channels = HDVIGangInfo[num_channels - 1].NChans;	// calculate the number of hardware channels needed
      }
    }
    if (num_channels > MAX_GANGED_CHANNELS) // error condition, can't supply requested current
    {
      UTL_ReportError(
       	UTL_ERR_INVALID_PARAMETER,
       	"HDVI ganged current request too large! Max allowed is 2.048A.",
        *propMgr->GetCurrentPins(),
       	NO_SITES,
        "Max current", addUnitForVIvalue(ICCMax, "A"),
       	__FILE__,
       	__LINE__);
        PT.SetResolveError();
      return;
    }
    bool HasErrors = false;
    utl_IPinMLIter pinItr;
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) // check for improper usage
    {
      int res = (*pinItr).GetInstance(); // all instances start at 0
      if ((res >= 0) && (res < MAX_NUM_PINS))
      {
        for (int ii = 0; ii < num_channels; ii++) // check for usage conflicts
        {
          if (UsageMap[res + ii] >= 0) // error condition, channel already used
          {
            PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
            PinML other_pin = UTL_GetPinMLFromPgid(UsageMap[res + ii]);
            UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Channel usage error - channel already used by another pin or site",
              this_pin,
              (*pinItr).GetSite(),
              other_pin,
              __FILE__,
              __LINE__);
            PT.SetResolveError();
            HasErrors = true;
          }
        }
        if (num_channels > 0) // check for alignment errors
        {
          int mask = HDVIGangInfo[num_channels - 1].Mask;
          if ((res & mask) != 0) // not the first channel of the group
          {
            PinML this_pin = UTL_GetPinMLFromPgid((*pinItr).GetPgid());
       	    UTL_ReportError(
              UTL_ERR_INVALID_PARAMETER,
              "Channel usage error - Channel not first channel of ganged group",
              this_pin,
              (*pinItr).GetSite(),
              IntS(res + 1),
              __FILE__,
              __LINE__);
              PT.SetResolveError();
              HasErrors = true;
          }
        }
      }
    }
    if (HasErrors)
      return;
    for (pinItr = pins.Begin(); !pinItr.End(); pinItr++) // update usage map
    {
      int const inst((*pinItr).GetInstance());
      int res = inst; // all instances start at 0
      int bd_chan = (*pinItr).GetBoardChannel();
      int new_bd_chan = HDVIGangInfo[num_channels - 1].ChanOffset + ((res % MAX_CHANNELS_PER_BOARD_HDVI) / num_channels);
      if (bd_chan != new_bd_chan) { // Changing channel configuration
        UTL_UpdatePinMap((*pinItr).GetBoardSlot(), bd_chan, new_bd_chan);
      }
      PrConfigI->SetCache(inst, MAX_CURRENT * num_channels);
      PrIClampMin->SetCache(inst, (-DEFAULT_ICLAMP * num_channels));
      PrIClampMax->SetCache(inst, DEFAULT_ICLAMP * num_channels);
      PrIForceRange->SetCache(inst, DEFAULT_IRANGE * num_channels);
      PrMeasureIRange->SetCache(inst, MAX_IRANGE * num_channels);
      gangMultiplierMap[inst] = num_channels;
      if ((res >= 0) && (res < MAX_NUM_PINS))
      {
        int pgid = (*pinItr).GetPgid();
        for (int ii = 0; ii < num_channels; ii++)
          UsageMap[res + ii] = pgid;
      }
    }

    double max_cs = MAX_CURRENT * num_channels;
    double min_cs = max_cs * -1.0;
    PT.UpdateHWConstraint(GetHWType(), PINTYPE_CURRENT, min_cs, max_cs); // update my constraint values
  }
}

