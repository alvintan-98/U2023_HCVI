/*************************************************************************\
* (c) Copyright 2023-2023, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
#include "fpviGDT.h"
#include "config/phx_fpvi/FPVIGlobals.h"
#include "evxa/EVXA.hxx"
#include <string.h>
#include <stdio.h>
#include <dlfcn.h>
#include <cmath> // for nextafter
#include <limits> // for infinity
#include <memory> // for unique_ptr
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/ResourceManager.h"
#include "testerbus/manager/TesterBusIf.h" // for sim mode
#include "XDB/Phoenix/derived/registers/PHX_FPVI.h"
#include <bits/stdc++.h>
#include "UTLErrorHandlerSA.hxx"

using namespace UTL;
using namespace LTXC;
using namespace LTXC::PHX_FPVI;

/* interfaces to get necessary info from FPVI driver */
std::vector<UTL_DSP_WAVEFORM *> fpviGetLoadedWf(const Core::ResourceItem& rsrcItem);
UTL_DSP_WAVEFORM * fpviGetPreparedWf(const utl_PinSRec& pinSRec);
unsigned fpviGetConsumedRAM(const utl_PinSRec& pinSRec);
//LoopCounts, SampleRate, Range, SynRef
std::tuple<unsigned, double, double, StringS, double, double> fpviGetPreparedWfInfo(const Core::ResourceItem& rsrcItem);
FloatS1D fpviGetPreparedWfData(const utl_PinSRec& pinSRec, unsigned selectedIndex, unsigned selectedCount, unsigned numLoop);

namespace {
  typedef boost::optional<double> MEASURE_VALUE;
  const MEASURE_VALUE NO_MEASUREMENT(boost::none);

  typedef std::map<int, MEASURE_VALUE> SiteToValue;
  const SiteToValue emptySiteToValueMap;

  enum FPVI_VI_GDT_PR {
    // waveforms
    FPVI_VI_GDT_PR_WAVEFORM_MEM_CONSUMED = VI_GDT_PR_NUMBER + 1,
    FPVI_VI_GDT_PR_WAVEFORM_RANGE,
    FPVI_VI_GDT_PR_WAVEFORM_TYPE,
    FPVI_VI_GDT_PR_WAVEFORM_STARTLEVEL,
    FPVI_VI_GDT_PR_WAVEFORM_STOPLEVEL,
    FPVI_VI_GDT_PR_WAVEFORM_FORCETYPE,
    FPVI_VI_GDT_PR_WAVEFORM_SAMPLES,
    FPVI_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE,
    FPVI_VI_GDT_PR_SINE_WAVEFORM_OFFSET,
    FPVI_VI_GDT_PR_SINE_WAVEFORM_PHASE,
    FPVI_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WF_TRIGGER_CNT,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_LOOP,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_TRIGGER_CNT,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL,
    FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL,
    FPVI_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS,
    FPVI_VI_GDT_PR_WAVEFORM_MEMORY_CONSUMED,
    FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX,
    FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT,

    // triggers
    FPVI_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF,
  };

  enum FPVI_VI_GDT_OP {
    FPVI_VI_GDT_OP_COLLECT_LOADED_WAVEFORM = VI_GDT_OP_NUMBER + 1,
    FPVI_VI_GDT_OP_PLOT_WAVEFORM,
  };

  constexpr auto NOT_AVAILABLE("N/A");
  constexpr auto READ_ONLY(false);
  constexpr auto WRITEABLE(true);
  constexpr auto VOLTS("V");
  constexpr auto VOLTAGE("Voltage");
  constexpr auto AMPERES("A");
  constexpr auto CURRENT("Current");
  constexpr auto SECONDS("s");
  constexpr auto MILLISECONDS("ms");
  constexpr auto WATTS("W");
  constexpr auto FARADS("F");
  constexpr auto INVALID_REF_PIN_STR("Invalid Ref. Pin");
  constexpr auto AVERAGE_MODE("Average");
  constexpr auto SAMPLES_MODE("Sample");
  constexpr auto QUAD_A('A');
  constexpr auto QUAD_B('B');
  constexpr auto PERCENT("%");
  constexpr auto FPVI_DISCONNECTED(VI_MODE_VM + 1);

  template <class T>
  class PinToTypeMap {
  public:
    PinToTypeMap(const T& initialValue) : _map(), _initialValue(initialValue) {}

    T &operator [](PinM pin) {
      const int pgid(UTL_GetInternalPinML(pin).GetPgid());
      auto itr = _map.find(pgid);
      if (itr != _map.end()) return itr->second;

      return _map.insert(itr, std::pair<int, T>(pgid, _initialValue))->second;
    }

  private:
    PinToTypeMap& operator=(const PinToTypeMap &) = delete;
    PinToTypeMap(const PinToTypeMap &) = delete; 
    std::map<int, T> _map;
    T _initialValue;
  };

  const IntM defaultMeasureMode(VI_MEASURE_AVERAGE);
  const VIMeasureTypeM defaultMeasureType(VI_MEASURE_V);
  const FloatS zeroFloatS(0);
  const FloatM invalidFloatM(UTL_VOID_VALUE), zeroFloatM(0);
  const FloatM1D zeroFloatM1D(1, 0), invalidFloatM1D(1, invalidFloatM);
  const PinM nullPin;
  const int INITIAL_PIN_NUM(-1);
  PinToTypeMap<IntM> measureModeMap(defaultMeasureMode);
  PinToTypeMap<VIMeasureTypeM> measureTypeMap(defaultMeasureType);
  PinToTypeMap<FloatM> simValueMap(invalidFloatM);
  PinToTypeMap<FloatM> invalidValueMap(invalidFloatM);
  PinToTypeMap<SiteToValue> lastVoltageReading(emptySiteToValueMap);
  PinToTypeMap<SiteToValue> lastCurrentReading(emptySiteToValueMap);
  PinToTypeMap<int> pinToPinNumMap(INITIAL_PIN_NUM);

  std::string getMyDirectory(void) {
    Dl_info dl_info;
    dladdr((void *)getMyDirectory, &dl_info);

    std::string directoryName(dl_info.dli_fname);
    size_t positionOfLastSlash = directoryName.rfind("/");
    directoryName.erase(positionOfLastSlash);

    return directoryName;
  }

  constexpr unsigned DEFAULT_PRECISION(3);
  const StringS stringFromFloat(const double floatVal, const int precision = DEFAULT_PRECISION, const char *units = VOLTS) {
    static std::stringstream strm;
    strm.str(""); // clear contents
    strm.precision(precision); // e.g., precision of 3 -> 2.45V
    strm << floatVal << units;
    return StringS(strm.str().c_str());
  }

  const StringS stringFrequency(const double val) {
    if (val >= 1.0e6) {
      return stringFromFloat(val * 1.0e-6, 9, "MHz");
    }
    else if (val >= 1.0e3) {
      return stringFromFloat(val * 1.0e-3, 6, "KHz");
    }

    return stringFromFloat(val, 6, "Hz");
  }

  PinML latestActivePins;
  PinML previousActivePins;
}

void FPVI_GDT_Instrument::InitializeSpecific()
{
  // ====
  // duplication of UTL_VI_GDT_Instrument::InitializeSpecific() except RegisterPanel
  // ====

	//
 	//	register the all possible enum values for this physical GDT instrument
	//
	//	force types
	//
	StringS1D 	forceTypes( 2 ) ;
	forceTypes[ 0 ] = "VI_FORCE_V";
	forceTypes[ 1 ] = "VI_FORCE_I";
	LoadEnums( VI_GDT_PR_FORCE_TYPE, forceTypes );

	//	connect paths enums
	//
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	0,	"VI_TO_DUT",  			VI_TO_DUT );			//	0 : DUT
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	1,	"VI_LOOPBACK",			VI_LOOPBACK );			//	1 : LOOPBACK
	LoadEnum( VI_GDT_PR_CONNECT_PATH, 	2,	"VI_DISCONNECTED",		VI_DISCONNECTED );		//	2 : DISCONNECTED

	StringS1D 	connModes( 2 ) ;
	connModes[ 0 ] = "VI_MODE_LOCAL";
	connModes[ 1 ] = "VI_MODE_REMOTE";

	//	connect HS mode enums
	//
	LoadEnums( VI_GDT_PR_CONNECT_MODE_HS, connModes );

	//	connect LS mode enums
	//
	LoadEnums( VI_GDT_PR_CONNECT_MODE_LS, connModes );

	//	measure method enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_METHOD, 0,	"MEASURE_PARALLEL", 	MEASURE_PARALLEL );			//	0 : PARALLEL
	LoadEnum( VI_GDT_PR_MEASURE_METHOD, 1,	"MEASURE_SERIAL",	MEASURE_SERIAL );			//	1 : SERIAL

	//	filter type enums
	//
	LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE,	0,	"VI_FILTER_BYPASS",  	VI_FILTER_BYPASS );		//	0 : BYPASS
	LoadEnum( VI_GDT_PR_MEASURE_FILTER_TYPE,	1,	"VI_FILTER_LOW_PASS",	VI_FILTER_LOW_PASS );	//	1 : LOW PASS

	//
	//	measure types
	//
	LoadEnums( VI_GDT_PR_MEASURE_TYPE, measureTypes );

  //  Transient Detect Type Enums
  //
  LoadEnum( VI_GDT_PR_TRANSIENT_TYPE,   0,  "VI_MEASURE_I",     VI_MEASURE_I );     //  0 : Current
  LoadEnum( VI_GDT_PR_TRANSIENT_TYPE,   1,  "VI_MEASURE_V",     VI_MEASURE_V );     //  1 : Voltage

  //  Transient Detect Mode Enums
  //
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   0,  "VI_TRANSIENT_TRIP_HIGH",     VI_TRANSIENT_TRIP_HIGH ); //  0 : High Limit
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   1,  "VI_TRANSIENT_TRIP_LOW",    VI_TRANSIENT_TRIP_LOW );  //  1 : Low Limit
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   2,  "VI_TRANSIENT_TRIP_BOTH",   VI_TRANSIENT_TRIP_BOTH ); //  2 : Both Limits
  LoadEnum( VI_GDT_PR_TRANSIENT_MODE,   3,  "VI_TRANSIENT_TRIP_NONE",   VI_TRANSIENT_TRIP_NONE ); //  3 : None
}

int FPVI_GDT_Instrument::Initialize()
{
  // UTL_VI_GDT_Instrument::Initialize()
  //   FPVI_GDT_Instrument::InitializeSpecific(), duplicate of UTL_VI_GDT_Instrument::InitializeSpecific() except RegisterPanel
  UTL_VI_GDT_Instrument::Initialize();

  const std::string tabBaseName(UTL_BOARD_NAME_FPVI);
  const std::string measureTabName(tabBaseName + " Measure");
  const std::string forceTabName(tabBaseName + " Force");

  // VI.GetWaveformRange
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_RANGE, new UTL_GDT_PROPERTY("Waveform Range", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Waveform Range"));

  // VI.GetWaveformSampleRate
  RegisterProperty(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, new UTL_GDT_PROPERTY("Sample Rate", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Waveform SampleRate, for Sine Waveform it is fixed to Frequency * Samples"));

  // VI.GetWaveformSampleRate
  RegisterProperty(VI_GDT_PR_WAVEFORM_LOOP_COUNT, new UTL_GDT_PROPERTY("Loop Count", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Waveform Loop Count, 0 for Infinite Loop"));

  // VI.GetWaveform
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_TYPE, new UTL_GDT_PROPERTY("Waveform Type", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform Type"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_STARTLEVEL, new UTL_GDT_PROPERTY("Waveform StartLevel", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Ramp/Triangle Waveform Start Level"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_STOPLEVEL, new UTL_GDT_PROPERTY("Waveform StopLevel", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Ramp Waveform Stop Level, or Triangle Waveform Peak Level"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_FORCETYPE, new UTL_GDT_PROPERTY("Waveform ForceType", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform ForceType"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_SAMPLES, new UTL_GDT_PROPERTY("Waveform Samples", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Waveform Number of Samples"));

  // Sine Waveform attributes
  RegisterProperty(FPVI_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, new UTL_GDT_PROPERTY("Sine Amplitude", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform Amplitude"));
  RegisterProperty(FPVI_VI_GDT_PR_SINE_WAVEFORM_OFFSET, new UTL_GDT_PROPERTY("Sine Offset", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform DC Offset"));
  RegisterProperty(FPVI_VI_GDT_PR_SINE_WAVEFORM_PHASE, new UTL_GDT_PROPERTY("Sine Phase", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform Phase"));
  RegisterProperty(FPVI_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, new UTL_GDT_PROPERTY("Sine Frequency", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Sine Waveform Frequency"));

  // Get Prepared Waveform Information
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME, new UTL_GDT_PROPERTY("Prepared Waveform Name", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Name"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE, new UTL_GDT_PROPERTY("Prepared Waveform Range", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Range"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE, new UTL_GDT_PROPERTY("Prepared Sample Rate", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform SampleRate, for Sine Waveform it is fixed to Frequency * Samples"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP, new UTL_GDT_PROPERTY("Prepared Waveform Loop", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Loop Count, 0 for Infinite Loop"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WF_TRIGGER_CNT, new UTL_GDT_PROPERTY("Prepared Waveform Trigger Count", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Number of Triggers to Complete the Waveform Loops"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_LOOP, new UTL_GDT_PROPERTY("Remaining Waveform Loop", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Remaining Loop Count"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_REMAINING_WF_TRIGGER_CNT, new UTL_GDT_PROPERTY("Remaining Waveform Trigger Count", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Remaining Number of Triggers to Complete the Waveform Loops"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL, new UTL_GDT_PROPERTY("Prepared Waveform Min Level", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Min Level"));
  RegisterProperty(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL, new UTL_GDT_PROPERTY("Prepared Waveform Max Level", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "Prepared Waveform Max Level"));

  //Get Prepared Trigger Information
  RegisterProperty(FPVI_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF, new UTL_GDT_PROPERTY("Prepared SyncRef", GDT_PROPERTY_TYPE_STRING, nullptr, READ_ONLY, "SyncRef Name for Current Prepared Waveform"));

  // report errors in DoOperation for the time-being
  // RegisterOperation(VI_GDT_OP_WAVEFORM_START, new UTL_GDT_OPERATION("Start Waveform"));
  // RegisterOperation(VI_GDT_OP_WAVEFORM_STOP, new UTL_GDT_OPERATION("Stop Waveform"));
  RegisterOperation(VI_GDT_OP_WAVEFORM_LOAD, new UTL_GDT_OPERATION("Prepare Waveform")); // maps to Prepare Button
  RegisterOperation(FPVI_VI_GDT_OP_COLLECT_LOADED_WAVEFORM, new UTL_GDT_OPERATION("Collect Loaded Waveform"));
  RegisterOperation(FPVI_VI_GDT_OP_PLOT_WAVEFORM, new UTL_GDT_OPERATION("Plot Waveform"));

  // VI.GetWaveformNames
  // RegisterProperty (VI_GDT_PR_WAVEFORM_NAME, new UTL_GDT_PROPERTY("Waveform Name", GDT_PROPERTY_TYPE_ENUM, nullptr, WRITEABLE, "Waveform Selection"));
  RegisterProperty (FPVI_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS, new UTL_GDT_PROPERTY ("NumWfDefined", GDT_PROPERTY_TYPE_INT, nullptr, READ_ONLY, "Number of Waveforms defined for pin"));
  RegisterProperty (FPVI_VI_GDT_PR_WAVEFORM_MEMORY_CONSUMED, new UTL_GDT_PROPERTY ("Memory Consumed", GDT_PROPERTY_TYPE_INT, nullptr, READ_ONLY, "Memory Consumed"));

  // VI.SelectWaveform
  RegisterProperty (FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, new UTL_GDT_PROPERTY ("Waveform Start Index", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Selected Waveform Start Index"));
  RegisterProperty (FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, new UTL_GDT_PROPERTY ("Waveform Sample Count", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Selected Waveform Number of Samples to Execute from Start Index"));

  // triggers
  RegisterProperty(VI_GDT_PR_SRC_TRIG_START_STATE, new UTL_GDT_PROPERTY("Start F. SyncRef", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Enable/Disable Source Start Trigger"));
  RegisterProperty(VI_GDT_PR_SRC_TRIG_START_SYNCREF, new UTL_GDT_PROPERTY("Force Start SyncRef Name", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Source Start SyncRef Name"));
  RegisterProperty(VI_GDT_PR_SRC_TRIG_STEP_STATE, new UTL_GDT_PROPERTY("Step F. SyncRef", GDT_PROPERTY_TYPE_BOOLEAN, nullptr, WRITEABLE, "Enable/Disable Source Step Trigger"));
  RegisterProperty(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, new UTL_GDT_PROPERTY("Force Step SyncRef Name", GDT_PROPERTY_TYPE_STRING, nullptr, WRITEABLE, "Source Step SyncRef Name"));

  // Register the panel
  RegisterPanel (UTL_DRIVER_NAME_FPVI, VI_GDT_PANEL_MAIN,
    new UTL_GDT_PANEL("GDT_FPVI_Link", "FPVI.xml", UTL_HWTYPE_FPVI, GetHardwareType())); // name, link, tab, type

  // Load force type enum
  LoadEnum(VI_GDT_PR_FORCE_TYPE, 0, "VI_FORCE_V", VI_FORCE_V);
  LoadEnum(VI_GDT_PR_FORCE_TYPE, 1, "VI_FORCE_I", VI_FORCE_I);

  // Load connect path enum
  LoadEnum(VI_GDT_PR_CONNECT_PATH, 0, "VI_TO_DUT"      , VI_TO_DUT);
  LoadEnum(VI_GDT_PR_CONNECT_PATH, 1, "VI_DISCONNECTED", VI_DISCONNECTED);

  // Load connect mode HS enum
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 0, "VI_MODE_LOCAL" , VI_MODE_LOCAL);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_HS, 2, "VI_MODE_VM"    , VI_MODE_VM);

  // Load connect LS mode enums
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 0, "VI_MODE_LOCAL" , VI_MODE_LOCAL);
  LoadEnum(VI_GDT_PR_CONNECT_MODE_LS, 1, "VI_MODE_REMOTE", VI_MODE_REMOTE);

  // Load gate state enum
  LoadEnum(VI_GDT_PR_GATE_STATE, 0, "VI_GATE_ON"     , VI_GATE_ON);
  LoadEnum(VI_GDT_PR_GATE_STATE, 1, "VI_GATE_OFF_LOZ", VI_GATE_OFF_LOZ);
  LoadEnum(VI_GDT_PR_GATE_STATE, 2, "VI_GATE_OFF_HIZ", VI_GATE_OFF_HIZ);

  // Load switch mode enum
  LoadEnum(VI_GDT_PR_SWITCH_MODE, 0, "VI_SWITCH_AUTO", VI_SWITCH_AUTO);

  // Load measure types
  LoadEnum(VI_GDT_PR_MEASURE_TYPE, 0, "VI_MEASURE_UNDEFINED", VI_MEASURE_UNDEFINED);
  LoadEnum(VI_GDT_PR_MEASURE_TYPE, 1, "VI_MEASURE_V"        , VI_MEASURE_V);
  LoadEnum(VI_GDT_PR_MEASURE_TYPE, 2, "VI_MEASURE_I"        , VI_MEASURE_I);

  // Load measure method enum
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 0, "MEASURE_PARALLEL", MEASURE_PARALLEL);
  LoadEnum(VI_GDT_PR_MEASURE_METHOD, 1, "MEASURE_SERIAL"  , MEASURE_SERIAL);

  // Load filter type enum
  LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 0, "VI_FILTER_BYPASS"  , VI_FILTER_BYPASS);
  LoadEnum(VI_GDT_PR_MEASURE_FILTER_TYPE, 1, "VI_FILTER_LOW_PASS", VI_FILTER_LOW_PASS);

  // Load compensation type enum
  LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 0, "VI_COMP_MIN_SETTLING_TIME", VI_COMP_MIN_SETTLING_TIME);
  LoadEnum(VI_GDT_PR_COMP_BW_TYPE, 1, "VI_COMP_MIN_OVERSHOOT"    , VI_COMP_MIN_OVERSHOOT);

  LoadEnum(VI_GDT_PR_RIPPLE_PATH, 0, "VI_RIPPLE_TO_DUT"      , VI_RIPPLE_TO_DUT);
  LoadEnum(VI_GDT_PR_RIPPLE_PATH, 1, "VI_RIPPLE_DISCONNECTED", VI_RIPPLE_DISCONNECTED);

  // Load Rails mode
  LoadEnum(VI_GDT_PR_RAILS_MODE, 0, "VI_RAILS_POSITIVE", VI_RAILS_POSITIVE);
  LoadEnum(VI_GDT_PR_RAILS_MODE, 1, "VI_RAILS_NEGATIVE", VI_RAILS_NEGATIVE);
  LoadEnum(VI_GDT_PR_RAILS_MODE, 2, "VI_RAILS_BALANCED", VI_RAILS_BALANCED);

  // Load Gate mode
  LoadEnum(VI_GDT_PR_GATE_MODE, 0, "VI_GATE_NO_AUTO_OFF", VI_GATE_NO_AUTO_OFF);
  LoadEnum(VI_GDT_PR_GATE_MODE, 1, "VI_GATE_TRIGGERED"  , VI_GATE_TRIGGERED);

  // Transient Detect Type Enums
  LoadEnum(VI_GDT_PR_TRANSIENT_TYPE, 0, "VI_MEASURE_I", VI_MEASURE_I);
  LoadEnum(VI_GDT_PR_TRANSIENT_TYPE, 1, "VI_MEASURE_V", VI_MEASURE_V);

  // Transient Detect Mode Enums
  LoadEnum(VI_GDT_PR_TRANSIENT_MODE, 0, "VI_TRANSIENT_TRIP_HIGH", VI_TRANSIENT_TRIP_HIGH);
  LoadEnum(VI_GDT_PR_TRANSIENT_MODE, 1, "VI_TRANSIENT_TRIP_LOW" , VI_TRANSIENT_TRIP_LOW);
  LoadEnum(VI_GDT_PR_TRANSIENT_MODE, 2, "VI_TRANSIENT_TRIP_BOTH", VI_TRANSIENT_TRIP_BOTH);
  LoadEnum(VI_GDT_PR_TRANSIENT_MODE, 3, "VI_TRANSIENT_TRIP_NONE", VI_TRANSIENT_TRIP_NONE);

  return 0;
}

void FPVI_GDT_Instrument::GetProperties(PinML const &pins)
{
  const int numPins(pins.GetNumPins());

  for (SiteIter siter(ActiveSites.Begin()); !siter.End(); ++siter) {
    SITE siteNo = siter.GetValue();
    for (int pinNo(0); pinNo < numPins; ++pinNo) {
      const PinM& pin(pins[pinNo]);
      pinToPinNumMap[pin] = pinNo;
      updateSyncRefSourceProperties(pin, pinNo, siteNo);
      updateWaveformProperties(pin, pinNo, siteNo);
    }
  }

  const auto writeAttr = (selectedWfName == "" ? READ_ONLY : WRITEABLE);
  SetPropertyEditable(FPVI_VI_GDT_PR_WAVEFORM_RANGE, writeAttr);
  // SetPropertyEditable(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, writeAttr);
  SetPropertyEditable(VI_GDT_PR_WAVEFORM_LOOP_COUNT , writeAttr);
  SetPropertyEditable(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, writeAttr);
  SetPropertyEditable(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, writeAttr);

  UTL_VI_GDT_Instrument::GetProperties(pins);
}

namespace {
#ifdef UNUSED_CODE
  const std::string SITE_STR(".site");

  // trim off the ".site#" at the end of the resource name
  const std::string trim(const std::string &unTrimmedName)
  {
    return unTrimmedName.substr(0, unTrimmedName.rfind(SITE_STR));
  }
#endif

#ifdef UNUSED_CODE
  const bool areSameChannel(const Core::ResourceItem &firstRsrcItem, const Core::ResourceItem &secondRsrcItem)
  {
    const std::string firstRsrcItemName(firstRsrcItem.getName()), secondRsrcItemName(secondRsrcItem.getName());
    const std::string firstRsrcItemNameTrimmed(trim(firstRsrcItemName));
    const std::string secondRsrcItemNameTrimmed(trim(secondRsrcItemName));

    return firstRsrcItemNameTrimmed.compare(secondRsrcItemNameTrimmed) == 0;
  }
#endif

  Core::ResourceManager &rsrcMgr(Core::ResourceManager::Reference());

  // these are needed so we can get a
  // non-const reference to a ResourceItem
  // from a const ResourceItem reference from Core::Resource::getFirstResourceItem()
  Core::ResourceItem &getRsrcItem(const int rsrcNum)
  {
    return rsrcMgr.getResourceItem(rsrcNum);
  }

  Core::ResourceItem &getRsrcItem(const Core::ResourceItem &rsrcItem)
  {
    return getRsrcItem(rsrcItem.getRsrcNum());
  }

  Core::ResourceItem &getRsrcItem(const Core::Resource &rsrc)
  {
    Core::ResourceItem &nullRsrcItem(rsrcMgr.getNullResourceItem());
    return rsrc.empty() ? nullRsrcItem : getRsrcItem(rsrc.getFirstResourceItem()) ;
  }
}

void FPVI_GDT_Instrument::updateSyncRefSourceProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
  const ConnectStateM sourceStartOnOff(VI.GetSourceTriggerConnectState(pin, VI_TRIGGER_START));
  const ConnectStateM sourceStepOnOff(VI.GetSourceTriggerConnectState(pin, VI_TRIGGER_STEP));
  const StringS sourceStartName(VI.GetSourceTriggerSyncRef(pin, VI_TRIGGER_START));
  const StringS sourceStepName(VI.GetSourceTriggerSyncRef(pin, VI_TRIGGER_STEP));

  SetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_START_STATE, pinNo, siteNo, sourceStartOnOff[siteNo]);
  SetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pinNo, siteNo, sourceStartName);
  SetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_STEP_STATE, pinNo, siteNo, sourceStepOnOff[siteNo]);
  SetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pinNo, siteNo, sourceStepName);
}

void FPVI_GDT_Instrument::updateWaveformProperties(PinM const &pin, const int pinNo, const SITE siteNo)
{
  auto setPreparedWaveformBoxToDefault = [&pinNo, &siteNo, this] () {
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME , pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE, pinNo, siteNo, NOT_AVAILABLE);
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE , pinNo, siteNo, NOT_AVAILABLE);
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP , pinNo, siteNo, NOT_AVAILABLE);
    SetPropertyValueStringS(FPVI_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF, pinNo, siteNo, "");
  };

  auto doClearLoadedWFList = [this]() {
    const StringS1D wfnameclrlist(0);
    LoadEnums(VI_GDT_PR_WAVEFORM_NAME, wfnameclrlist);
  };

  auto setLoadedWaveformBoxToDefault = [&pinNo, &siteNo, &doClearLoadedWFList, this] (bool clearLoadedWFList = false) {
    SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_RANGE, pinNo, siteNo, NOT_AVAILABLE);
    SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pinNo, siteNo, NOT_AVAILABLE);
    SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_LOOP_COUNT, pinNo, siteNo, NOT_AVAILABLE);
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_TYPE, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STARTLEVEL, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STOPLEVEL, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_FORCETYPE, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SAMPLES, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_OFFSET, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_PHASE, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pinNo, siteNo, "");
    SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pinNo, siteNo, "");
    SetPropertyValueIntS(FPVI_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS, pinNo, siteNo, 0);
    // SetPropertyValueIntS(FPVI_VI_GDT_PR_WAVEFORM_MEMORY_CONSUMED, pinNo, siteNo, 0);

    if (clearLoadedWFList == true) {
      doClearLoadedWFList();
    }
  };

  if (PropertyExists(VI_GDT_PR_WAVEFORM_NAME)) {
    const utl_IPinML &myIntPinML(UTL_GetInternalPinML(pin));
    const Core::Resource &myRsrc(myIntPinML.GetFilteredTesterBusResource());
    Core::ResourceItem &myRsrcItem(getRsrcItem(myRsrc));
    const utl_PinSRec& pinSRec = *myIntPinML.Begin();

    UTL_DSP_WAVEFORM *preparedwf = fpviGetPreparedWf(pinSRec);
    bool foundSelectedWf(false);

    const unsigned consumed = fpviGetConsumedRAM(pinSRec);
    SetPropertyValueIntS(FPVI_VI_GDT_PR_WAVEFORM_MEMORY_CONSUMED, pinNo, siteNo, consumed);

    // Loaded WF Box: show loaded waveform information
    if (latestActivePins != pin) {
      setLoadedWaveformBoxToDefault();
    }
    else {
      const auto loadedWfList = fpviGetLoadedWf(myRsrcItem);
      if (loadedWfList.size() == 0) {
        selectedWfName = "";     
        setLoadedWaveformBoxToDefault(true);
        setPreparedWaveformBoxToDefault();
      }
      else {
        //apply the prepared waveform as the selected one if user not choosed before
        if ((selectedWfName == "") && (nullptr != preparedwf)) {
          selectedWfName = preparedwf->GetName();
        }

        unsigned idx(0);
        UTL_DSP_WAVEFORM *selectedWfObj = nullptr;
        //clear it before loading the new one.
        doClearLoadedWFList();
        for (auto &wf : loadedWfList) {
          LoadEnum(VI_GDT_PR_WAVEFORM_NAME, idx, wf->GetName(), idx);
          if (selectedWfName != "" && selectedWfName == wf->GetName()) {
            SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pinNo, siteNo, selectedWfName); 
            foundSelectedWf = true;
            selectedWfObj = wf;
          }
          ++idx;
        }

        SetPropertyValueIntS(FPVI_VI_GDT_PR_WAVEFORM_DEFINED_NUMBERS, pinNo, siteNo, loadedWfList.size());

        // cannot find the user selected waveform, clear loaded waveform box
        if (!foundSelectedWf) {
          selectedWfName = "";
          setLoadedWaveformBoxToDefault();
        }
        else {
          const bool isForceV(VI.GetWaveformForceType(selectedWfName) == VI_FORCE_V);
          const StringS wfRange(selectedWfObj->GetIsRangeSetByUser() ? stringFromFloat(selectedWfObj->GetRange()[siteNo], 6, isForceV ? VOLTS : AMPERES) : StringS(NOT_AVAILABLE));
          const FloatM wfSRate(selectedWfObj->GetSampleRate());
          const UnsignedM wfLoopCnt(selectedWfObj->GetLoopCount());
          const bool isSelectionUsed = selectedWfObj->GetIsSelectionUsed();
          const unsigned wfSamples = [&] () -> unsigned {
            return VI.GetWaveformSamples(selectedWfName)[siteNo];
          } ();
          const unsigned wfSelectedOffset = [&] () -> unsigned {
            if (isSelectionUsed) {
              return selectedWfObj->GetSelectionStartOffset()[siteNo];
            }
            return UnsignedS(0);
          } ();
          const unsigned wfSelectedCount = [&] () -> unsigned {
            if (isSelectionUsed) {
              return selectedWfObj->GetSelectionCount()[siteNo];
            }
            return UnsignedS(0);
          } ();

          // selected offset/samples is editable only if arbitrary waveform data available
          // sample rate is fixed for sine waveform only
          const VI_WAVEFORM_TYPE wfType = VI.GetWaveformType(selectedWfName);
          // const auto isEditableSelection((wfType == VI_WAVEFORM_ARBITRARY) ? WRITEABLE : READ_ONLY);
          const auto isEditableSampleRate((wfType == VI_WAVEFORM_SINE) ? READ_ONLY : WRITEABLE);
          // SetPropertyEditable(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, isEditableSelection);
          // SetPropertyEditable(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, isEditableSelection);
          SetPropertyEditable(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, isEditableSampleRate);

          SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_RANGE, pinNo, siteNo, wfRange);
          SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pinNo, siteNo, stringFrequency(wfSRate[siteNo]));
          SetPropertyValueStringS(VI_GDT_PR_WAVEFORM_LOOP_COUNT, pinNo, siteNo, stringFromFloat(wfLoopCnt[siteNo], 5, ""));
          if (isSelectionUsed) {
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pinNo, siteNo, stringFromFloat(wfSelectedOffset, 6, ""));
          }
          else {
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pinNo, siteNo, "");
          }
          if (isSelectionUsed) {
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pinNo, siteNo, stringFromFloat(wfSelectedCount, 5, ""));
          }
          else {
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pinNo, siteNo, "");
          }

          switch (wfType) {
          case VI_WAVEFORM_TRIANGLE: {
            const FloatM startL(VI.GetTriangleWaveformStartLevel(selectedWfName));
            const FloatM stopL(VI.GetTriangleWaveformPeakLevel(selectedWfName));

            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_TYPE      , pinNo, siteNo, "Triangle");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_FORCETYPE , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STARTLEVEL, pinNo, siteNo, stringFromFloat(startL[siteNo], 3, isForceV ? VOLTS : AMPERES));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STOPLEVEL , pinNo, siteNo, stringFromFloat(stopL[siteNo], 3, isForceV ? VOLTS : AMPERES));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SAMPLES   , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_OFFSET, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_PHASE, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, pinNo, siteNo, "");
            break;
          }
          case VI_WAVEFORM_RAMP : {
            const FloatM startL(VI.GetRampWaveformStartLevel(selectedWfName));
            const FloatM stopL(VI.GetRampWaveformStopLevel(selectedWfName));

            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_TYPE      , pinNo, siteNo, "Ramp");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_FORCETYPE , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STARTLEVEL, pinNo, siteNo, stringFromFloat(startL[siteNo], 3, isForceV ? VOLTS: AMPERES));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STOPLEVEL , pinNo, siteNo, stringFromFloat(stopL[siteNo], 3, isForceV ? VOLTS: AMPERES));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SAMPLES   , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_OFFSET, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_PHASE, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, pinNo, siteNo, "");
            break;
          }
          case VI_WAVEFORM_ARBITRARY : {
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_TYPE      , pinNo, siteNo, "Arbitrary");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_FORCETYPE , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STARTLEVEL, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STOPLEVEL , pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SAMPLES   , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_OFFSET, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_PHASE, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, pinNo, siteNo, "");
            break;
          }
          case VI_WAVEFORM_SINE : {
            const FloatM amplitude(VI.GetSineWaveformAmplitude(selectedWfName));
            const FloatM offset(VI.GetSineWaveformOffset(selectedWfName));
            const FloatM phase(VI.GetSineWaveformPhase(selectedWfName));
            const FloatM frequency(VI.GetSineWaveformFrequency(selectedWfName));

            SetPropertyEditable(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, READ_ONLY); // sine waveform fixed sample rate = frequency * samples
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_TYPE      , pinNo, siteNo, "Sine");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_FORCETYPE , pinNo, siteNo, isForceV ? "VI_FORCE_V" : "VI_FORCE_I");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STARTLEVEL, pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_STOPLEVEL , pinNo, siteNo, "");
            SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SAMPLES   , pinNo, siteNo, stringFromFloat(wfSamples, 5, ""));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_AMPLITUDE, pinNo, siteNo, stringFromFloat(amplitude[siteNo], 3, isForceV ? VOLTS: AMPERES));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_OFFSET, pinNo, siteNo, stringFromFloat(offset[siteNo], 3, isForceV ? VOLTS: AMPERES));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_PHASE, pinNo, siteNo, stringFromFloat(phase[siteNo], 3, "rad"));
            SetPropertyValueStringS(FPVI_VI_GDT_PR_SINE_WAVEFORM_FREQUENCY, pinNo, siteNo, stringFrequency(frequency[siteNo]));
            break;
          }
          default:
            break;
          }
        } 
      }
    }

    // Last Prepared Box: show prepared waveform information
    if (nullptr == preparedwf) {
      setPreparedWaveformBoxToDefault();
    } 
    else {
      const auto preparedWfInfo(fpviGetPreparedWfInfo(myRsrcItem));
      const StringS preparedWfName(preparedwf->GetName());
      const bool isForceV(VI.GetWaveformForceType(preparedWfName) == VI_FORCE_V);
      const double minLevel = std::get<PreparedWfInfoIndex::MinLevel>(preparedWfInfo);
      const double maxLevel = std::get<PreparedWfInfoIndex::MaxLevel>(preparedWfInfo);

      if (minLevel != +FPVI_GDT_Instrument::InvalidLevel) {
        SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL, pinNo, siteNo, stringFromFloat(minLevel, 6, isForceV ? VOLTS: AMPERES));
      }
      else {
        SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MINLEVEL, pinNo, siteNo, "");
      }

      if (maxLevel != -FPVI_GDT_Instrument::InvalidLevel) {
        SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL, pinNo, siteNo, stringFromFloat(maxLevel, 6, isForceV ? VOLTS: AMPERES));
      }
      else {
        SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_MAXLEVEL, pinNo, siteNo, "");
      }

      SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFNAME, pinNo, siteNo, preparedWfName);
      SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRANGE, pinNo, siteNo, stringFromFloat(std::get<2>(preparedWfInfo), 6, isForceV ? VOLTS: AMPERES));
      SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFRATE, pinNo, siteNo, stringFrequency(std::get<1>(preparedWfInfo)));
      SetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_PREPARED_WFLOOP, pinNo, siteNo, stringFromFloat(std::get<0>(preparedWfInfo), 6, ""));
      SetPropertyValueStringS(FPVI_VI_GDT_PR_TRIGGER_PREPARED_SYNCREF, pinNo, siteNo, std::get<3>(preparedWfInfo));
    }
  } 
}

namespace {
  using std::numeric_limits;
  constexpr double bandwidthEnums[] = { 5e3, 10e3, 20e3, 40e3, 80e3, 160e3, 320e3, 640e3 };
  constexpr int NUMBER_OF_BANDWIDTHS = sizeof bandwidthEnums;
  constexpr int LAST_FORCE_VOLTAGE_BANDWIDTH(5);
  constexpr auto infinity(numeric_limits<double>::infinity());
  constexpr auto negativeInfinity(-numeric_limits<double>::infinity());
#ifdef UNUSED_CODE
  int getBandwidthEnum(const double bandwidth, const bool forceVrestricted)
  {
    int resultValue(0);
    for (auto &bandwidthEnumItr : bandwidthEnums) {
      if ((bandwidthEnumItr >= std::nextafter(bandwidth, negativeInfinity)) &&
          (bandwidthEnumItr <= std::nextafter(bandwidth, infinity))) {
        break;
      }
      else {
        ++resultValue;
      }
    }

    if (forceVrestricted && (resultValue > LAST_FORCE_VOLTAGE_BANDWIDTH)) {
      resultValue = LAST_FORCE_VOLTAGE_BANDWIDTH;
    }
    return resultValue;
  }
#endif

#ifdef UNUSED_CODE
  FloatM getBandwidthFloatFromEnum(IntM& indexes, const bool isForceVoltageType)
  {
    FloatM result;

    for (SiteIter siteIter(ActiveSites.Begin()); !siteIter.End(); ++siteIter) {
      const SITE siteNo(siteIter.GetValue());

      if ((isForceVoltageType && (indexes[siteNo] > LAST_FORCE_VOLTAGE_BANDWIDTH)) ||
          (indexes[siteNo] >= NUMBER_OF_BANDWIDTHS)) {
        indexes[siteNo] = LAST_FORCE_VOLTAGE_BANDWIDTH;
      }
      result[siteNo] = bandwidthEnums[indexes[siteNo]];
    }
    
    return result;
  }
#endif

#ifdef UNUSED_CODE
  const bool isUtlVoid(const double &value)
  {
    static const auto oneOverUtlVoid(std::nextafter(UTL_VOID_VALUE, infinity));
    static const auto oneUnderUtlVoid(std::nextafter(UTL_VOID_VALUE, negativeInfinity));
    return (value < oneOverUtlVoid) && (value > oneUnderUtlVoid);
  }
#endif

#ifdef UNUSED_CODE
  // neccessary to convert UTL_VOID_VALUE to the StringS "UTL_VOID"
  const StringS getSimStr(const double &simValue, const VI_MEASURE_TYPE measureType)
  {
    StringS simValueStr("");
    if (isUtlVoid(simValue)) {
      simValueStr = "UTL_VOID";
    }
    else {
      simValueStr = (measureType == VI_MEASURE_I) ?
        stringFromFloat(simValue, 3, AMPERES) :
        stringFromFloat(simValue, 3, VOLTS) ;
    }

    return simValueStr;
  }
#endif

#ifdef UNUSED_CODE
  // try to convert user passed-in string to a double
  // if the conversion fails, we will assume it was "UTL_VOID", so we will return UTL_VOID_VALUE
  const double getSimVal(const StringS &simStr)
  {
    double returnVal(0);
    const std::string simStdStr(simStr);
    try
    {
      returnVal = std::stod(simStdStr);
    } catch (const std::logic_error &error)
    {
      returnVal = UTL_VOID_VALUE;
    };

    return returnVal;
  }
#endif
}

const bool FPVI_GDT_Instrument::propertyExistsAndHasNewValue(const int propertyId, PinM const &pin)
{
  if (!PropertyExists(propertyId)) {
    return false;
  }

  return PropertyHasNewValue(propertyId, pin);
}

void FPVI_GDT_Instrument::applySyncRefSourceProperties(PinM const &pin)
{
  if (PropertyExists(VI_GDT_PR_SRC_TRIG_START_STATE) &&
      PropertyExists(VI_GDT_PR_SRC_TRIG_START_SYNCREF)) {
    if (PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_STATE, pin) ||
        PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin)) {
      const auto tSourceState(GetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_START_STATE, pin));
      const auto tSourceSyncRef(GetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin));
      const auto empty_syncref(tSourceSyncRef.Length() < 1);

      if (tSourceState && PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_STATE, pin) && empty_syncref) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
          "[GDT] Start Source Trigger SyncRef name is not yet specified.", pin,
          NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }

      if (!empty_syncref && (tSourceState || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_START_SYNCREF, pin))) {
        VI.ConnectSourceTrigger(pin, VI_TRIGGER_START, tSourceSyncRef);
      }
      else {
        VI.DisconnectSourceTrigger(pin, VI_TRIGGER_START);
      }
    }
  }

  if (PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_STATE) &&
      PropertyExists(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF)) {
    if (PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin) ||
        PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin)) {
      const auto tSourceState(GetPropertyValueBoolS(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin));
      const auto tSourceSyncRef(GetPropertyValueStringS(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin));
      const auto empty_syncref(tSourceSyncRef.Length() < 1);

      if (tSourceState && PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_STATE, pin) && empty_syncref) {
        UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
          "[GDT] Step Source Trigger SyncRef name is not yet specified.", pin,
          NO_SITES, UTL_VOID, __FILE__, __LINE__);
      }

      if (!empty_syncref && (tSourceState || PropertyHasNewValue(VI_GDT_PR_SRC_TRIG_STEP_SYNCREF, pin))) {
        VI.ConnectSourceTrigger(pin, VI_TRIGGER_STEP, tSourceSyncRef);
      }
      else {
        VI.DisconnectSourceTrigger(pin, VI_TRIGGER_STEP);
      }
    }
  }
}

void FPVI_GDT_Instrument::applyWaveformProperties(PinM const &pin)
{
  // waveforms
  if (propertyExistsAndHasNewValue(VI_GDT_PR_WAVEFORM_NAME, pin)) {
    selectedWfName = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_NAME, pin);
  }

  // waveform range
  if (propertyExistsAndHasNewValue(FPVI_VI_GDT_PR_WAVEFORM_RANGE, pin)) {
    if (selectedWfName == "") {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    StringS wfRange = GetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_RANGE, pin);
    double wfrange(0);
    try {
      wfrange = std::stof(std::string(wfRange));
    }
    catch (const std::logic_error &error) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
        "[GDT] invalid waveform range value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    };

    VI.SetWaveformRange(selectedWfName, FloatM(wfrange));
  }

  // waveform sample rate
  if (propertyExistsAndHasNewValue(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pin)) {
    if (selectedWfName == "") {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    StringS wfSampleRate = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_SAMPLE_RATE, pin);
    double wfsamplerate(0);
    try {
      wfsamplerate = std::stof(std::string(wfSampleRate));
    }
    catch (const std::logic_error &error) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform sample rate value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    };

    VI.SetWaveformSampleRate(selectedWfName, FloatM(wfsamplerate));
  }

  // waveform loop count
  if (propertyExistsAndHasNewValue(VI_GDT_PR_WAVEFORM_LOOP_COUNT, pin)) {
    if (selectedWfName == "") {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    StringS wfLoopCount = GetPropertyValueStringS(VI_GDT_PR_WAVEFORM_LOOP_COUNT, pin);
    unsigned wfloopcnt(0);
    try {
      wfloopcnt = std::stoi(std::string(wfLoopCount));
    }
    catch (const std::logic_error &error) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform loop count value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    };

    VI.SetWaveformLoopCount(selectedWfName, UnsignedM(wfloopcnt));
  }

  // selected waveform start index & samples
  if (PropertyExists(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX) ||
      PropertyExists(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT)) {
    if (selectedWfName == "") {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name should not be empty", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
      return;
    }

    unsigned wfSelectedOfst(0);
    unsigned wfSelectedSmpl(0);
    {
      const StringS wfSelectedOffset = GetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pin);
      if (wfSelectedOffset != "") {
        try {
          wfSelectedOfst = std::stoi(std::string(wfSelectedOffset));
        }
        catch (const std::logic_error &error) {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform selected start index value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
          return;
        };
      }
    }

    {
      const StringS wfSelectedSamples = GetPropertyValueStringS(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pin);
      if (wfSelectedSamples != "") {
        try {
          wfSelectedSmpl = std::stoi(std::string(wfSelectedSamples));
        }
        catch (const std::logic_error &error) {
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] invalid waveform selected samples value", pin, NO_SITES, UTL_VOID, __FILE__, __LINE__);
          return;
        };
      }
    }

    if (PropertyHasNewValue(FPVI_VI_GDT_PR_WAVEFORM_SELECT_START_INDEX, pin) ||
        PropertyHasNewValue(FPVI_VI_GDT_PR_WAVEFORM_SELECT_SAMPLE_CNT, pin)) {
      // only valid for arbitrary waveform (exclude converted sine waveform)
      VI.SelectWaveform(selectedWfName, pin, wfSelectedOfst, wfSelectedSmpl);
    }
  }
}

void FPVI_GDT_Instrument::ApplyProperties(PinM const &pin)
{
  applyWaveformProperties(pin);
  applySyncRefSourceProperties(pin);
  UTL_VI_GDT_Instrument::ApplyProperties(pin);
}

extern std::stack<void (*)()> utl_program_error_handler_stack;

namespace {
  std::map<const std::string, int> plotNumbers;
  const char *testTool("TestTool");
  const int testToolLength(strlen(testTool));

  const std::string getVoltageOrCurrent(const int forceType, const bool singleCharacter = false)
  {
    const char *ptrUnit = (forceType == VI_FORCE_I) ?
      (singleCharacter ? "I" : CURRENT) :
      (singleCharacter ? VOLTS : VOLTAGE) ;

    return ptrUnit;
  }

  const std::string getWfName(const int measureMode, const int forceType, const std::string& channelName)
  {
    // format of generated plot name in TestTool: "<slot>.<pin> <I/A> <Samples> <num>"
    // ex: Slot4.VI_1_A_HF Voltage Samples 2
    std::string waveformName(channelName + " " + getVoltageOrCurrent(forceType) + " Samples");

    int &plotNumber = plotNumbers[waveformName];
    if (plotNumber == 0)
      plotNumber = 1;
    else
      plotNumber += 1;

    waveformName += " ";
    waveformName += std::to_string(plotNumber);
    return waveformName;
  }

  void launchTestTool()
  {
    char* argv[ 2 ] = { 0, 0 };
    argv[0] = new char[testToolLength + 1];
    strncpy(argv[0], testTool, testToolLength);
    argv[0][testToolLength] = '\0';

    EVXA::startTool(argv);
    delete argv[0];
  }

  void plot(const int measureMode, const int forceType, const FloatS1D &data, const int numberOfPoints, const std::string& channelName)
  {
    const std::string waveName(getWfName(measureMode, forceType, channelName));
    DataPlot plot(waveName.c_str());
    PlotAxisConfig plotXAxisConfig;

    plotXAxisConfig = plot.GetAxisConfig(X_PLOT_AXIS, 0);
    plotXAxisConfig.Label = "Samples";
    plotXAxisConfig.Min = 0;
    plotXAxisConfig.Max = numberOfPoints;
    plotXAxisConfig.Mode = PLOT_NO_AUTO_SCALE ;

    PlotAxisConfig plotYAxisConfig;
    plotYAxisConfig = plot.GetAxisConfig(Y_PLOT_AXIS, 0);
    plotYAxisConfig.Label = getVoltageOrCurrent(forceType, true).c_str();
    const double minFromData(MATH.Min(data));
    const double maxFromData(MATH.Max(data));
    plotYAxisConfig.Min = (minFromData < 0 ? minFromData * 1.01 : minFromData * 0.99);
    plotYAxisConfig.Max = (maxFromData < 0 ? maxFromData * 0.99 : maxFromData * 1.01);

    plot.ConfigureAxis(X_PLOT_AXIS, 0, plotXAxisConfig);
    plot.ConfigureAxis(Y_PLOT_AXIS, 0, plotYAxisConfig);

    PlotWS workspace;
    plot.AddToFinder("WS1");
    workspace.AddPlot(plot); // add plot to workspace

    plot.SetData(waveName.c_str(), data);
    plot.SetView(PLOT_WAVE_VIEW);
  }

  //RAII ensures the destructor is called even exception is thrown.
  class GDTErrorHandlerWrapper {
  public:
    int GetErrorNum() const { return errorNum; }
    GDTErrorHandlerWrapper() {
      errorNum = 0;
      oriHandler = utl_program_error_handler_stack.empty() ? nullptr : utl_program_error_handler_stack.top();
      UTL_InstallErrorHandler(fpviGDTErrorHandler);
    }

    ~GDTErrorHandlerWrapper() {
      UTL_UninstallErrorHandler();
    }

  private:
    static void fpviGDTErrorHandler() {
      if (oriHandler) {
        oriHandler();
      }
      ++errorNum;
    }

    static void (*oriHandler)();
    static int errorNum;
  };

  void (*GDTErrorHandlerWrapper::oriHandler)() = nullptr;
  int GDTErrorHandlerWrapper::errorNum = 0;
}

void FPVI_GDT_Instrument::DoOperation(PinML const &pins, int op)
{
  GDTErrorHandlerWrapper errHandlerWrapper; // push FPVI error handler, pop when finished

  if (op == VI_GDT_OP_WAVEFORM_START) {
    VI.StartWaveform(pins);
  }
  else if (op == VI_GDT_OP_WAVEFORM_STOP) {
    VI.StopWaveform(pins);
  }
  else if (op == VI_GDT_OP_WAVEFORM_LOAD) {
    if (latestActivePins != pins) {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT,
        "[GDT] waveform name is not yet specified. Collect the loaded waveforms first, and then specify one", pins,
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
    else if (selectedWfName != "") {
      VI.SelectWaveform(selectedWfName, pins);
      VI.PrepareWaveform();
    }
    else {
      UTL_ReportError(UTL_ERR_INVALID_CONTEXT, "[GDT] waveform name is not yet specified.", pins,
        NO_SITES, UTL_VOID, __FILE__, __LINE__);
    }
  }
  else if (op == FPVI_VI_GDT_OP_COLLECT_LOADED_WAVEFORM) {
    if (latestActivePins.GetNumPins() == 0) { // first time
      latestActivePins = pins;
    }
    else {
      previousActivePins = latestActivePins;
      latestActivePins = pins;
    }
  }
  else if (op == FPVI_VI_GDT_OP_PLOT_WAVEFORM) {
    // generate & plot prepared waveform data from source side
    const VIForceTypeM1D forceTypeM1D(VI.GetForceType(pins));

    const utl_IPinML &myIntPinML(UTL_GetInternalPinML(pins));
    utl_IPinMLIter pinItr;
    for (pinItr = myIntPinML.Begin(); !pinItr.End(); ++pinItr) {
      const utl_PinSRec& pinSRec(*pinItr);
      const int pinNo = pinSRec.GetPinIndex();
      const SITE site = pinSRec.GetSite();
      // const int slot = pinSRec.GetBoardSlot();
      // const int chan = pinSRec.GetBoardChannel();

      UTL_DSP_WAVEFORM *preparedwf = fpviGetPreparedWf(pinSRec);
      if (preparedwf) {
        const bool isSelectionUsed = preparedwf->GetIsSelectionUsed();
        const unsigned wfSelectedOffset = [&] () -> unsigned {
          if (isSelectionUsed) {
            return preparedwf->GetSelectionStartOffset()[site];
          }
          return UnsignedS(0);
        } ();
        const unsigned wfSelectedCount = [&] () -> unsigned {
          if (isSelectionUsed) {
            return preparedwf->GetSelectionCount()[site];
          }
          return UnsignedS(0);
        } ();
        const unsigned wfLoopCount = preparedwf->GetLoopCount()[site];
        const PinM &pin(pins[pinNo]);
        const std::string chName(pin.GetChannelName(site));

        // show 2 waveforms unless user loop count is set to 1
        FloatS1D wfDataS1D = fpviGetPreparedWfData(pinSRec, wfSelectedOffset, wfSelectedCount, (wfLoopCount == 1) ? 1 : 2);
        if (!wfDataS1D.Valid()) {
          std::ostringstream stm;
          stm << "[GDT] Waveform " << preparedwf->GetName() << " cannnot get generated data";
          UTL_ReportError(UTL_ERR_INVALID_CONTEXT, stm.str().c_str(),
            pin, site, UTL_VOID, __FILE__, __LINE__);
        }
        else {
          plot(VI_MEASURE_SAMPLES, forceTypeM1D[pinNo][site], wfDataS1D, wfDataS1D.GetSize(), chName);
        }
      }
    }

    launchTestTool();
  }
  else {
    UTL_VI_GDT_Instrument::DoOperation(pins, op);
  }

  if (errHandlerWrapper.GetErrorNum() == 0) {
    set_error_string("");
  }
}
