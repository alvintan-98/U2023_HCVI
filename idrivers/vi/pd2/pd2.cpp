/*************************************************************************\
* (c) Copyright 2014-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*                                                                         *
* PD2 VI Physical driver                                                *
\*************************************************************************/

#include "pd2.h"
#include "pd2gdt.h"
#include <cmath>
//#include <mutex>
#include "config/infrastructures/PhxInfrastruc/databus/CpiStatusPoolerSupport.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/InstrItemRsrcIter.h"
#include "XDB/Phoenix/derived/registers/PHX_PD1.h"
#include "target_name.h" // for BUILD_ID
#include "dev/UTLDriverSupport.h"
#include "dev/UTLLevelsDriverSupport.h"
#include "testerbus/resource/SiteHelper.h"
//#define PD2_DEBUG
//#ifdef PD2_DEBUG
//#include <iomanip>
//#endif

using namespace LTXC;
using namespace LTXC::PHX_PD1::SEG1::PDIG;

namespace {
  UTL_DELAY_MANAGER *delayMgr(UTL_DELAY_MANAGER::GetDelayManager());

  char const DRIVER_NAME[] = "pd2";

  double const PD_FORCEV_MIN = -10.0;
  double const PD_FORCEV_MAX = 20.0;

  int isDebug() {
    static int debug = !!::getenv("PD_DEBUG");
    return debug;
  }

  bool promoteVRange(
    double range,
    double & actualRange)
  {
    double const rng = fabs(range);
    if (rng <= PD_VRANGE_10V)
      actualRange = PD_VRANGE_10V;
    else if (rng <= PD_VRANGE_20V)
      actualRange = PD_VRANGE_20V;
    else {
      UTL_ReportError(
        UTL_ERR_PARAMETER_OUT_OF_RANGE,
        "This force voltage range is not supported on the PD2x.",
        NO_SITES,
        FloatS(range),
        __FILE__,
        __LINE__);
      return false;
    }
    return true;
  }
}

int PD2_DRIVER::hwType(0);

PD_PR_INITIALIZE *prInitialize(0);
PD_PR_CONNECT_SETUP *prConnectSetup(0);
PD_PR_FLOAT_PM1D *prVForce(0);
PD2_PR_FORCEV_SETUP *prForceVSetup(0);
PD_PR_TRIGGER_CONNECT *prTriggerConnect(0);
PD2_PR_MEASURE_SETUP *prMeasureSetup(0);
PD_PR_READ_MEASURE_AVERAGE *prReadMeasureAverage(0);
PD_PR_READ_MEASURE_SAMPLES *prReadMeasureSamples(0);
PD_PR_MEASURE_INITIALIZE *prMeasInit(0);
UTL_PROPERTY_FLOAT_PM1D *prVMeasureRange(0);
PD_PR_MEASURE_TYPE *prMeasureType(0);
PD_PR_TIMEOUT *prTimeout(0);
PD_PR_WAIT *prWait(0);
PD_PR_SOURCE_TYPE *prSourceType(0);
PD_PR_READ_OUTPUT_RESISTANCE *prReadOutputResistance(0);

UTL_PROPERTY_FLOAT_PM1D *prMeasureInvalid(0);
PD_PR_MEASURE_MODE *prMeasureMode(0);
PD_PR_UNSIGNED_PM1D *prMeasureAvgCount(0);
PD_PR_UNSIGNED_PM1D *prMeasureSamples(0);
PD_PR_MEASURE_DELAY *prMeasureSamplePeriod(0);
PD_PR_FLOAT_PM1D *prMeasureMinDelay(0);

typedef UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_MODE> PD_PR_CONNECT_MODE;
UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH> *prConnectPath(0);
PD_PR_CONNECT_MODE *prConnectModePin(0);
PD_PR_CONNECT_MODE *prConnectModeBoard(0);
PD_PR_FLOAT_PM1D *prVForceRange = 0;
PD_PR_TRIGGER_STATE *prMeasTrigStateStart(0);
PD_PR_TRIGGER_STATE *prMeasTrigStateStep(0);
PD_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStart(0);
PD_PR_TRIGGER_SYNCREF *prMeasTrigSyncRefStep(0);
PD_PR_INT_PM1D *prMeasTrigSyncLineStart(0);
PD_PR_INT_PM1D *prMeasTrigSyncLineStep(0);
PD_PR_MEASURE_TRIGGER_DELAY *prMeasTrigDelay(0);

//*************************************************************
namespace {
  UTL_PROPERTY_PINBASE_INDEXER const &indexerDef(UTL_PROPERTY_PINBASE_INDEXER::GetDefaultIndexer());
  UTL_PROPERTY_PINBASE_INDEXER const *indexerBoard(&indexerDef);
  UTL_PROPERTY_PINBASE_INDEXER const *indexerLoad(&indexerDef);

  // PD2 is a plugin idriver.  It is loaded by our instrument ConfigDriver.
  //  This eliminates the "extern C get_<>_driver_instance() method.
  class PD2Factory : public UTL_DRIVER_MANAGER::PluginFactory<PD2_DRIVER>
  {
  public:
    PD2Factory() : UTL_DRIVER_MANAGER::PluginFactory<PD2_DRIVER>(DRIVER_NAME) {
      propMgr = getPropertyManager();
    }
    ~PD2Factory() {}
  };
  PD2Factory myFac; // Our load-time instantiator.  Replaces the extern C get_driver interface.
}
//********************************************************************

// constructor creates single object
PD2_DRIVER::PD2_DRIVER() :
  UTL_DRIVER(DRIVER_NAME, "vi", BUILD_ID, UTL_DRIVER_TYPE_PHYSICAL)
{
  // register all supported hardware types
  hwType = RegisterHardwareType(UTL_PHX_HWTYPE_PD2);
}

PD2_DRIVER::~PD2_DRIVER()
{
   if (&indexerDef != indexerBoard) {
     delete indexerBoard;
     indexerBoard = &indexerDef;
   }
   if (&indexerDef != indexerLoad) {
     delete indexerLoad;
     indexerLoad = &indexerDef;
   }
}

void PD2_DRIVER::SetBoardIDs(UTL_BOARD_ENTRY_LIST &crate_board_info, bool &OkayToUnload)
{
  OkayToUnload = true;
  std::string boardName(Core::TesterBusIf().getSystemConfiguratorName());
  if (boardName.empty() || boardName.compare("PHX"))
    return; // no tester type found (when no user_config)
  // BoardIDs is defined in the driver base class.
  UTL_DRIVER::SetBoardIDs(crate_board_info, OkayToUnload, BoardIDs, UTL_PHX_BOARD_NAME_PD2);
}

void PD2_DRIVER::Initialize(UTL_DRIVER_MODE mode)
{
  // Determine tester type.
  // This must be done only after board inventory in UTLDriverManager::bootTP()
  std::string const &testerType(Core::TesterBusIf().getSystemConfiguratorName());
  if (testerType.empty())
    return; // no tester type found (when no user_config)

  if (UTL_DRIVER_MODE_RUNTIME == mode) {
    // Register the resource descriptor:
    UTL_RESOURCE_ANALOG_DESCRIPTOR *rsrc(new UTL_RESOURCE_ANALOG_DESCRIPTOR(UTL_PHX_HWTYPE_PD2, MAX_VI_CHANNELS_PER_BOARD_PD1, 1, RESOURCE_CHANNEL_OFFSET, EVc_AnalogPin, PINTYPE_VI_PIN));

    UTL_RESOURCE_BOARD_INFO boardInfo;
    boardInfo.HardwareType = hwType;
    boardInfo.BoardName    = UTL_PHX_BOARD_NAME_PD2;
    boardInfo.PartNumber   = "979-1654";
    boardInfo.Revision     = "";
    boardInfo.MinVariation = 0;
    boardInfo.MaxVariation = 255;
    rsrc->AddHardwareType(hwType, boardInfo);
    rsrc->SetPrefix("VI");
    RegisterResource(rsrc);
  }

  Core::TesterBus::UserSystemTranslator const &translator(Core::TesterBusIf().getUserSystemTranslator());
  int const maxRsrcPerBucket(translator.getMaxPhysicalSlotsPerCage() * MAX_VI_CHANNELS_PER_BOARD_PD1);
  Core::Resource pd2Rsrcs(UTL_PHX_BOARD_NAME_PD2);
  indexerBoard = new PDPinIndexer(pd2Rsrcs.getInstrTypeInfo());

  // criteria for a property to be UTL_PROPERTY_THREAD_SAFE:
  //  - default is not thread safe
  //  - thread safe only for properties that modify hardware with (potentially) at least 2 register accesses
  // Thus not thread safe for noop props, sw only props (cache only...), one reg access props

  // register all required properties.
  // Miscellaneous register prSourceType here since it's required for load indexer
  RegisterProperty(prSourceType = new PD_PR_SOURCE_TYPE(VI_PR_SOURCE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_SOURCE_LOAD_CONTINUITY, indexerDef, {VI_SOURCE_LOAD_CONTINUITY, VI_SOURCE_LOAD_LEAKAGE}));
  indexerLoad = new PDLoadIndexer(pd2Rsrcs.getInstrTypeInfo(), *prSourceType);

  // Initialization
  // PD2_PR_INITIALIZE cannot be thread safe becasue it calls PD2_PR_CONNECT_SETUP which calls TestProg.GetActiveAdapterboard() which is NOT thread safe
  RegisterProperty(prInitialize = new PD2_PR_INITIALIZE(VI_PR_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));

  // Configuration
  RegisterProperty(new PD_PR_CONFIG_SETUP(VI_PR_CONFIG_SETUP, UTL_PROPERTY_WRITE_ONLY));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_CONFIG_V, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, PD_FORCEV_MAX));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_CONFIG_MODE>(VI_PR_CONFIG_MODE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, VI_CONFIG_CONTINUOUS));

  // Connection
  RegisterProperty(prConnectPath = new UTL_PROPERTY_ENUM_PM1D<VI_CONNECT_PATH>(VI_PR_CONNECT_PATH, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_DISCONNECTED, indexerDef, {VI_TO_DUT, VI_LOOPBACK, VI_DISCONNECTED}));
  // use VI_PR_HS_CONNECT_MODE for per pin connect mode, VI_PR_LS_CONNECT_MODE for per board connect mode
  RegisterProperty(prConnectModePin = new PD_PR_CONNECT_MODE(VI_PR_HS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MODE_VM, indexerDef, {VI_MODE_LOCAL, VI_MODE_VM, VI_MODE_THROUGH}));
  RegisterProperty(prConnectModeBoard = new PD_PR_CONNECT_MODE(VI_PR_LS_CONNECT_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MODE_VM, *indexerLoad, {VI_MODE_LOCAL, VI_MODE_VM, VI_MODE_THROUGH}));
  // VI_PR_CONNECT_SETUP registered later since it contains criteria requiring valid properties
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_GATE_STATE>(VI_PR_GATE_STATE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), 0, VI_GATE_ON, *indexerBoard, {VI_GATE_ON}));

  // Trigger
  RegisterProperty(prTriggerConnect = new PD_PR_TRIGGER_CONNECT(VI_PR_TRIGGER_CONNECT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_READ | UTL_PROPERTY_WITHOUT_CACHE)));
  // no need for trigger state validate since there is no set (internally controlled)
  RegisterProperty(prMeasTrigStateStart = new PD_PR_TRIGGER_STATE(VI_PR_MEASURE_TRIGGER_STATUS_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, CONNECT_OFF, *indexerBoard));
  RegisterProperty(prMeasTrigStateStep  = new PD_PR_TRIGGER_STATE(VI_PR_MEASURE_TRIGGER_STATUS_STEP,  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, CONNECT_OFF, *indexerBoard));
  RegisterProperty(prMeasTrigSyncRefStart = new PD_PR_TRIGGER_SYNCREF(VI_PR_MEASURE_TRIGGER_SYNCREF_START, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, "", *indexerBoard));
  RegisterProperty(prMeasTrigSyncRefStep  = new PD_PR_TRIGGER_SYNCREF(VI_PR_MEASURE_TRIGGER_SYNCREF_STEP,  static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, "", *indexerBoard));
  RegisterProperty(prMeasTrigSyncLineStart = new PD_PR_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_START, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PD_SYNCLINE_MIN, PD_SYNCLINE_MAX, PD_SYNCLINE_DEF, *indexerBoard));
  RegisterProperty(prMeasTrigSyncLineStep  = new PD_PR_INT_PM1D(VI_PR_MEASURE_TRIGGER_SYNCREF_LINE_STEP , UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PD_SYNCLINE_MIN, PD_SYNCLINE_MAX, PD_SYNCLINE_DEF, *indexerBoard));
  RegisterProperty(prMeasTrigDelay = new PD_PR_MEASURE_TRIGGER_DELAY(VI_PR_MEASURE_TRIGGER_DELAY, UTL_PROPERTY_WITHOUT_READ, maxRsrcPerBucket, PD_MEASURE_TRIGGER_DELAY_MIN, PD_MEASURE_TRIGGER_DELAY_MAX, PD_MEASURE_TRIGGER_DELAY_DEF, *indexerBoard));

  // Clamps
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VCLAMP_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, PD_CLAMPV_MIN));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VCLAMP_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, PD_CLAMPV_MAX));

  // Force
  RegisterProperty(prVForce = new PD_PR_FLOAT_PM1D(VI_PR_VFORCE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PD_FORCEV_MIN, PD_FORCEV_MAX, PD_FORCEV_DEF, *indexerLoad));
  RegisterProperty(new PD_PR_FORCE_TYPE(VI_PR_FORCE_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, VI_FORCE_V));
  // min/max constraints required for diags
  RegisterProperty(prVForceRange = new PD_PR_FLOAT_PM1D(VI_PR_VFORCE_RANGE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PD_FORCEV_MIN, PD_FORCEV_MAX, PD_VRANGE_10V));
  // VI_PR_FORCEV_SETUP registered later since it contains criteria requiring valid properties

  // Measure
  RegisterProperty(prMeasInit = new PD_PR_MEASURE_INITIALIZE(VI_PR_MEASURE_INITIALIZE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_THREAD_SAFE)));
  RegisterProperty(prMeasureInvalid = new UTL_PROPERTY_FLOAT_PM1D(VI_PR_INVALID_MEASURE_VALUE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_VALIDATE), maxRsrcPerBucket, PD_MEASURE_INVALID_DEF));
  RegisterProperty(prVMeasureRange = new PD_PR_FLOAT_PM1D(VI_PR_MEASURE_VRANGE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PD_FORCEV_MIN, PD_FORCEV_MAX, PD_VRANGE_10V,*indexerBoard ));
  RegisterProperty(new PD_PR_MEASURE_CLEAR(VI_PR_MEASURE_CLEAR, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_VALIDATE)));
  RegisterProperty(prMeasureType = new PD_PR_MEASURE_TYPE(VI_PR_MEASURE_TYPE, UTL_PROPERTY_WITHOUT_READ, maxRsrcPerBucket, VI_MEASURE_V, *indexerBoard, {VI_MEASURE_V, VI_MEASURE_V_SEQUENTIAL_CONTINUITY, VI_MEASURE_V_SEQUENTIAL_LEAKAGE}));
  RegisterProperty(prMeasureMode = new PD_PR_MEASURE_MODE(VI_PR_MEASURE_MODE, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, VI_MEASURE_AVERAGE, *indexerBoard, {VI_MEASURE_SAMPLES, VI_MEASURE_AVERAGE}));
  RegisterProperty(prMeasureAvgCount = new PD_PR_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES_AVERAGE_COUNT, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PD_MEASURE_SAMPLES_AVGCOUNT_MIN, PD_MEASURE_SAMPLES_AVGCOUNT_MAX, PD_MEASURE_SAMPLES_AVGCOUNT_DEF, *indexerBoard));
  RegisterProperty(prMeasureSamples = new PD_PR_UNSIGNED_PM1D(VI_PR_MEASURE_SAMPLES, UTL_PROPERTY_CACHE_ONLY, maxRsrcPerBucket, PD_MEASURE_SAMPLES_MIN, PD_MEASURE_SAMPLES_MAX, PD_MEASURE_SAMPLES_DEF, *indexerBoard));
  RegisterProperty(prMeasureSamplePeriod = new PD_PR_MEASURE_DELAY(VI_PR_MEASURE_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY | UTL_PROPERTY_WITHOUT_CONSTANT_CONSTRAINTS), maxRsrcPerBucket, PD_MEASURE_SAMPLE_PERIOD_320_CHANNELS_MIN, PD_MEASURE_SAMPLE_PERIOD_MAX, PD_MEASURE_SAMPLE_PERIOD_DEF, *indexerBoard));
  RegisterProperty(prMeasureMinDelay = new PD_PR_FLOAT_PM1D(VI_PR_MEASURE_MIN_DELAY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_CACHE_ONLY), maxRsrcPerBucket, PD_MEASURE_MIN_DELAY_MIN, PD_MEASURE_MIN_DELAY_MAX, PD_MEASURE_MIN_DELAY_DEF, *indexerBoard));
  RegisterProperty(prReadMeasureAverage = new PD2_PR_READ_MEASURE_AVERAGE(VI_PR_READ_MEASURE_AVERAGE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE), 0));
  RegisterProperty(prReadMeasureSamples = new PD2_PR_READ_MEASURE_SAMPLES(VI_PR_READ_MEASURE_SAMPLES, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE)));
  RegisterProperty(new PD_PR_READ_MEASURE_COUNT(VI_PR_READ_MEASURE_COUNT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_THREAD_SAFE), 0));
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_FILTER_TYPE>(VI_PR_MEASURE_FILTER_TYPE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, VI_FILTER_BYPASS));

  // Ripple N/A
  // Ammeter and Load Compensation N/A
  // Waveform N/A
  // Transient Detect N/A

  // Miscellaneous Instructions
  RegisterProperty(prTimeout = new PD_PR_TIMEOUT(VI_PR_TIMEOUT, UTL_PROPERTY_CACHE_ONLY, PD_TIMEOUT_MIN, PD_TIMEOUT_MAX, PD_TIMEOUT_DEF));
  RegisterProperty(prWait = new PD_PR_WAIT(VI_PR_WAIT, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxRsrcPerBucket));
  RegisterProperty(new PD_PR_ALARM_STATUS(VI_PR_ALARM_STATUS, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxRsrcPerBucket));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VRAIL_MIN, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, PD_FORCEV_MIN));
  RegisterProperty(new UTL_PROPERTY_FLOAT_PM1D(VI_PR_VRAIL_MAX, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_READ), 0, PD_FORCEV_MAX));
  // register prSourceType earlier since it's required for load indexer
  RegisterProperty(new UTL_PROPERTY_ENUM_PM1D<VI_ACCURACY_MODE>(VI_PR_ACCURACY, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_CACHE | UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_READ), 0, VI_ACCURACY_HIGH, *indexerBoard, {VI_ACCURACY_HIGH}));
  RegisterProperty(prReadOutputResistance = new PD_PR_READ_OUTPUT_RESISTANCE(VI_PR_READ_OUTPUT_RESISTANCE, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WITHOUT_WRITE | UTL_PROPERTY_WITHOUT_VALIDATE | UTL_PROPERTY_WITHOUT_CACHE), maxRsrcPerBucket));

  // PD2_PR_CONNECT_SETUP cannot be thread safe because it calls TestProg.GetActiveAdapterboard() which is NOT thread safe
  RegisterProperty(prConnectSetup = new PD2_PR_CONNECT_SETUP(VI_PR_CONNECT_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)/*, prConnectModePin, prConnectModeBoard*/));
  // PD2_PR_FORCEV_SETUP can not be thread safe because it calls PD2_PR_CONNECT_SETUP which in turn call TestProg.GetActiveAdapterboard() which is NOT thread safe
  RegisterProperty(prForceVSetup = new PD2_PR_FORCEV_SETUP(VI_PR_FORCEV_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY)));
  RegisterProperty(prMeasureSetup = new PD2_PR_MEASURE_SETUP(VI_PR_MEASURE_SETUP, static_cast<UTL_PROPERTY_DESCRIPTION>(UTL_PROPERTY_WRITE_ONLY | UTL_PROPERTY_THREAD_SAFE)));

  // Levels object and pin type support
  RegisterProperty(new VI_LEVELS_INTERPRETER(this, hwType));
  RegisterProperty(new VI_PIN_TYPE_INTERPRETER(this, hwType));
  RegisterProperty(new VI_MCL_EXECUTIVE(this, hwType));

  // register the GDT instrument for the hardware type
  RegisterGDTInstrument(new PD2_GDT_Instrument(*propMgr, hwType));

  prInitialize->setPrConnectSetup(prConnectSetup);
  prInitialize->setPrVForce(prVForce);
  prInitialize->setPrMeasInit(prMeasInit);
  prInitialize->setPrMeasTrigStateStart(prMeasTrigStateStart);
  prInitialize->setPrMeasTrigStateStep(prMeasTrigStateStep);
  prInitialize->setPrMeasTrigSyncRefStart(prMeasTrigSyncRefStart);
  prInitialize->setPrMeasTrigSyncRefStep(prMeasTrigSyncRefStep);
  prInitialize->setPrMeasTrigSyncLineStart(prMeasTrigSyncLineStart);
  prInitialize->setPrMeasTrigSyncLineStep(prMeasTrigSyncLineStep);
  prInitialize->setPrTimeout(prTimeout);
  prInitialize->setPrSourceType(prSourceType);
  prInitialize->setIndexerBoard(indexerBoard);

  prTriggerConnect->setPrMeasTrigStateStart(prMeasTrigStateStart);
  prTriggerConnect->setPrMeasTrigStateStep(prMeasTrigStateStep);
  prTriggerConnect->setPrMeasTrigSyncRefStart(prMeasTrigSyncRefStart);
  prTriggerConnect->setPrMeasTrigSyncRefStep(prMeasTrigSyncRefStep);
  prTriggerConnect->setPrMeasTrigSyncLineStart(prMeasTrigSyncLineStart);
  prTriggerConnect->setPrMeasTrigSyncLineStep(prMeasTrigSyncLineStep);
  prTriggerConnect->setIndexerBoard(indexerBoard);

  prForceVSetup->setPrConnectSetup(prConnectSetup);

  prMeasInit->setPrMeasTrigDelay(prMeasTrigDelay);
  prMeasInit->setPrMeasureInvalid(prMeasureInvalid);
  prMeasInit->setPrMeasureMode(prMeasureMode);
  prMeasInit->setPrMeasureType(prMeasureType);
  prMeasInit->setPrMeasureAvgCount(prMeasureAvgCount);
  prMeasInit->setPrMeasureSamples(prMeasureSamples);
  prMeasInit->setPrMeasureSamplePeriod(prMeasureSamplePeriod);
  prMeasInit->setIndexerBoard(indexerBoard);

  prMeasureSetup->setPrConnectSetup(prConnectSetup);
  prMeasureSetup->setPrMeasTrigStateStart(prMeasTrigStateStart);
  prMeasureSetup->setPrMeasTrigStateStep(prMeasTrigStateStep);
  prMeasureSetup->setPrMeasureMode(prMeasureMode);
  prMeasureSetup->setPrMeasureType(prMeasureType);
  prMeasureSetup->setPrMeasureAvgCount(prMeasureAvgCount);
  prMeasureSetup->setPrMeasureSamples(prMeasureSamples);
  prMeasureSetup->setPrMeasureMinDelay(prMeasureMinDelay);
  prMeasureSetup->setPrMeasureSamplePeriod(prMeasureSamplePeriod);
  prMeasureSetup->setPrTimeout(prTimeout);
  prMeasureSetup->setIndexerBoard(indexerBoard);

  prMeasureSamplePeriod->setPrMeasureMinDelay(prMeasureMinDelay);

  prReadMeasureAverage->setPrMeasTrigStateStep(prMeasTrigStateStep);
  prReadMeasureAverage->setPrMeasureInvalid(prMeasureInvalid);
  prReadMeasureAverage->setPrMeasureAvgCount(prMeasureAvgCount);
  prReadMeasureAverage->setPrMeasureSamples(prMeasureSamples);
  prReadMeasureAverage->setPrMeasureType(prMeasureType);
  prReadMeasureAverage->setPrTimeout(prTimeout);
  prReadMeasureAverage->setIndexerBoard(indexerBoard);
  prReadMeasureAverage->setPrVMeasureRange(prVMeasureRange);
  prReadMeasureAverage->setPrMeasureMinDelay(prMeasureMinDelay);

  prReadMeasureSamples->setPrMeasTrigStateStep(prMeasTrigStateStep);
  prReadMeasureSamples->setPrMeasureInvalid(prMeasureInvalid);
  prReadMeasureSamples->setPrMeasureAvgCount(prMeasureAvgCount);
  prReadMeasureSamples->setPrMeasureSamples(prMeasureSamples);
  prReadMeasureSamples->setPrMeasureType(prMeasureType);
  prReadMeasureSamples->setPrTimeout(prTimeout);
  prReadMeasureSamples->setIndexerBoard(indexerBoard);
  prReadMeasureSamples->setPrVMeasureRange(prVMeasureRange);
  prReadMeasureSamples->setPrMeasureMinDelay(prMeasureMinDelay);

  prWait->setPrTimeout(prTimeout);

  prReadOutputResistance->setPrSourceType(prSourceType);
}

void PD2_DRIVER::ProcessEvent(UTL_DRIVER_EVENT event)
{
  switch (event) {
  case UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD:
    break; // hw already inited with config fullreset
  case UTL_DRIVER_EVENT_PROGRAM_PINMAP: {
    // initialize all property cache to match the hardware
    for (int idx = GetPropertiesNum(); --idx >= 0;) {
      if (GetProperty(idx))
        GetProperty(idx)->InitializeCache();
    }
    // Reset internal properties
    // Initialize Hardware
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Resource const allPD2(UTL_PHX_HWTYPE_PD2);
    Core::HWContext::ResourcePusher push(hwc, allPD2);
    prInitialize->initForce(hwc, true);
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,SWITCH_BUSY");
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(hwc.getResource())); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC or switch connection settling times for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC or SWITCH timeout", msg.str());
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_POST_LOAD:
  case UTL_DRIVER_EVENT_PROGRAM_POST_UNLOAD:
    break;
  case UTL_DRIVER_EVENT_PROGRAM_START: // = SOT
    break;
  case UTL_DRIVER_EVENT_END_OF_TEST: { // = EOT
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    if (allPins.Valid()) {
      // use tester loadedSites for the duration of this scope
      LTXC::Core::SiteHelper siteHelper(Core::ResourceManager::Reference().getLoadedSites());
      utl_IPinML iPins(UTL_GetInternalPinML(allPins));
      iPins.SetFilter(GetHardwareType());
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      Core::HWContext::ResourcePusher push(hwc, iPins.GetFilteredTesterBusResource());
      prInitialize->initForce(hwc);
      int numPins(iPins.GetNumPins());
      prConnectSetup->Write(iPins, UTL_VI_CONNECT_STRUCT(UTL_VI_DISCONNECT_TASK, VIConnectPathM1D(numPins, VI_DISCONNECTED), VIConnectModeM1D(numPins, VI_MODE_VM), UTL_VOID));
      Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY,SWITCH_BUSY");
      Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(hwc.getResource())); // segRsrcTimedOut has same lifetime as status
      if (segRsrcTimedOut.any()) {
        std::ostringstream msg;
        msg << "Timeout waiting for DAC or switch connection settling times for resources " << segRsrcTimedOut;
        COSMOS_THROW(Cosmos::RuntimeError, "DAC or SWITCH timeout", msg.str());
      }

      // The idriver is called with no discernible resources, so operate on all known GX resources from testerbus area
      Core::TesterBus::ErrorStatus estat; // HELP, What to do with estat?
      for (Core::InstrItemRsrcIter itr(hwc.getResource()); !itr.atEnd(); ++itr) {
        Core::Instrument &instr(itr.getInstrument());
        Core::HWContext::ResourcePusher push(hwc, *itr);
        instr.fastReset(hwc);
        instr.checkAndClearStatus(estat); // Check and clear the error status bits before next run
      }
      // Temp. code, till checkAndClearStatus() is called from system driver
      // Build the error message for reporting ErrorStatus
      bool hasError = false;
      std::ostringstream ostr;
      for (Core::TesterBus::ErrorStatus::MsgMap::const_iterator sitr(estat.msgMap().begin()), seitr(estat.msgMap().end()); sitr != seitr; ++sitr) {
        for (Core::TesterBus::ErrorStatus::ErrList::const_iterator mitr(sitr->second.begin()), meItr(sitr->second.end()); mitr != meItr; ++mitr) {
          hasError = true;
          if (sitr->first < 0) ostr <<" System: 0x";
          else ostr <<" Slot[" << sitr->first << "]: 0x";
          ostr << std::hex << mitr->first << std::dec << " " << mitr->second << std::endl;
        }
      }
      if (hasError) {
        UTL_ReportError(UTL_ERR_GENERIC_CRITICAL, ostr.str().c_str(), NO_SITES, UTL_VOID, __FILE__, __LINE__);
        if (isDebug())
          std::cout << ostr.str().c_str() << std::endl;
      }
    }
    break;
  }
  case UTL_DRIVER_EVENT_PROGRAM_PRE_UNLOAD:
  case UTL_DRIVER_EVENT_POWER_CYCLED: // N/A
  case UTL_DRIVER_GLOBAL_STORED_STATE_OPENED:
  case UTL_DRIVER_GLOBAL_STORED_STATE_EXECUTED:
  case UTL_DRIVER_GLOBAL_STORED_STATE_CLOSED:
  case UTL_DRIVER_MESSAGE_SYNCBUS_FREE:
  case UTL_DRIVER_EVENT_POST_INITIALIZE:
  default:
    break;
  }
}


void PD2_PR_INITIALIZE::initForce(Core::HWContext &hwc, bool isForce)
{
  double const vforce(prVForce->GetInitValue());
  Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY");

  utl_IPinMLIter pinItr;
  Core::Register &reg(hwc.getRegister());
  for (Core::SegmentRsrcIter segItr(hwc.getResource()); !segItr.atEnd(); ++segItr) {
    Core::Resource const &segRsrc(segItr.getFirstResourceItem());
    reg.setResource(segRsrc);

    int const instLoad(segItr.getInstrInfo().getInstanceIndex() * PD::LOAD_MAX);
    int const instLoadCont(instLoad & ~1);
    int const instLoadLeak(instLoad | 1);
    PD::PDCalData &calData(PD::PDCalData::reference(segItr.getInstrInfo()));
    Cosmos::ConstArrayOfDouble const calCoeffFv[] = {
      (calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fv.getDefault() : calData.ppmu.fv.getElement()[PD::LOAD_CONTINUITY].getDArray(),
      (calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fv.getDefault() : calData.ppmu.fv.getElement()[PD::LOAD_LEAKAGE].getDArray(),
    };
    Cosmos::ConstArrayOfDouble const calCoeffFvHv(
      (calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fvHv.getDefault() : calData.ppmu.fvHv.getElement().getDArray());

    if (!prVForce->IsRedundant(instLoadCont, vforce) || isForce) {
      reg.write(DAC2_LVL, convertHvDacDouble2Int(applyCalCoeffs(vforce, calCoeffFvHv), PD_FORCEV_HV_LSB));
      reg.write(DAC0_LVL, convertDouble2Int(applyCalCoeffs(vforce, calCoeffFv[PD::LOAD_CONTINUITY]), PD_FORCEV_LSB));
      prVForce->SetCache(instLoadCont, vforce);
      if (!prVForce->IsRedundant(instLoadLeak, vforce) || isForce)
        status.appendWaitAndCheckTimeout(segRsrc, usTimeoutMaxDacSwitch);
      else
        status.append(reg, usTimeoutMaxDacSwitch);
    }
    if (!prVForce->IsRedundant(instLoadLeak, vforce) || isForce) {
      reg.write(DAC1_LVL, convertDouble2Int(applyCalCoeffs(vforce, calCoeffFv[PD::LOAD_LEAKAGE]), PD_FORCEV_LSB));
      prVForce->SetCache(instLoadLeak, vforce);
      status.append(reg, usTimeoutMaxDacSwitch);
    }
  }
}

PD2_PR_CONNECT_SETUP::PD2_PR_CONNECT_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  PD_PR_CONNECT_SETUP(propertyId, usageFlags) {
}

void PD2_PR_CONNECT_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  // Normally VI_MODE_THROUGH should connect only a single adc pin but API will not make that restriction
  UTL_VI_CONNECT_STRUCT const &val(static_cast<UTL_VI_CONNECT_STRUCT const &>(value));
  bool isConnectTask(val.Task == UTL_VI_CONNECT_TASK ? true : false);
  switch (val.Task) {
  case UTL_VI_DISCONNECT_TASK:
  case UTL_VI_CONNECT_TASK: {
    // Warning: GetActiveAdapterboard() is NOT thread safe thus this property cannot be thread safe
    PinML const &allPins(TestProg.GetActiveAdapterboard().GetPinList());
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Core::Register &reg(hwc.getRegister());
    // warning: modes VI_MODE_LOCAL and VI_MODE_THROUGH are per segment; last Connect() wins
    // Prevalidated thus at this time we know there are no errors and hw is to always end with programming

    //std::lock_guard<std::recursive_mutex> lock(mtx()); no lock needed since property is not flagged as thread safe
    utl_IPinMLIter pinItr;
    utl_IREnumM1DIter pathItr(val.Path, pinItr);
    utl_IREnumM1DIter modeItr(val.HSMode, pinItr);
    
    // now connect per segment switches for the rsrcs of modes local or through
    Phoenix::CpiStatusPooler status(hwc, "SWITCH_BUSY,DUTCONN_BUSY");
    for (Core::SegmentRsrcIter segItr(pins.GetFilteredTesterBusResource()); !segItr.atEnd(); ++segItr) {
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      Core::Resource const &segRsrcId(segItr.getRsrcId()); // all rsrcs of segment (not filtered with user rsrcs)
      for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr) {
        VI_CONNECT_MODE mode(isConnectTask ? (static_cast<VI_CONNECT_MODE>(*modeItr)) : VI_MODE_VM);
        VI_CONNECT_PATH path(static_cast<VI_CONNECT_PATH>(*pathItr));
        int const inst(pinItr->GetInstance());
        // do not detect is any value is modified since source may have been modified
        VI_SOURCE_TYPE sourceType(prSourceType->GetCache(inst));
        Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
        double const vForceRange(prVForceRange->GetCache(inst));

        unsigned regValChSw(0);
        switch (mode) {
        case VI_MODE_LOCAL:
          if (VI_SOURCE_LOAD_CONTINUITY == sourceType) {
            if (vForceRange <= PD_VRANGE_10V) { // 10V range
              rsrcContLocal |= rsrcItem;
              rsrcLeakLocal -= rsrcItem;
              rsrcContHvLocal -= rsrcItem;
              rsrcLeakHvLocal -= rsrcItem;
              rsrcHvCont -= rsrcItem;
              rsrcHvLeak -= rsrcItem;              
              Core::SitelessHwResource segRsrcConnected(rsrcContThrough); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcContLocal |= segRsrcConnected;
              rsrcContThrough -= segRsrcConnected;
              rsrcContHvThrough -= segRsrcConnected;
              segRsrcConnected = rsrcContLocal;
              segRsrcConnected &= segRsrcId;
              rsrcLeakThrough -= segRsrcConnected;
              rsrcLeakHvThrough -= segRsrcConnected;
            } else { // 20V range
              rsrcContHvLocal |= rsrcItem;
              rsrcLeakHvLocal -= rsrcItem;
              rsrcContLocal -= rsrcItem;
              rsrcLeakLocal -= rsrcItem;
              rsrcHvCont |= rsrcItem;
              rsrcHvLeak -= rsrcItem;              
              Core::SitelessHwResource segRsrcConnected(rsrcContHvThrough); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcContHvLocal |= segRsrcConnected;
              rsrcContHvThrough -= segRsrcConnected;
              rsrcContThrough -= segRsrcConnected;
              segRsrcConnected = rsrcContHvLocal;
              segRsrcConnected &= segRsrcId;
              rsrcLeakHvThrough -= segRsrcConnected;
              rsrcLeakThrough -= segRsrcConnected;
             }
             regValChSw = CHSW_STATE_OSSW_ST;
          }
          else {
            if (vForceRange <= PD_VRANGE_10V) { // 10V range
              rsrcLeakLocal |= rsrcItem;
              rsrcContLocal -= rsrcItem;
              rsrcLeakHvLocal -= rsrcItem;
              rsrcContHvLocal -= rsrcItem;
              rsrcHvCont -= rsrcItem;
              rsrcHvLeak -= rsrcItem;
              Core::SitelessHwResource segRsrcConnected(rsrcLeakThrough); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcLeakLocal |= segRsrcConnected;
              rsrcLeakThrough -= segRsrcConnected;
              rsrcLeakHvThrough -= segRsrcConnected;
              segRsrcConnected = rsrcLeakLocal;
              segRsrcConnected &= segRsrcId;
              rsrcContThrough -= segRsrcConnected;
              rsrcContHvThrough -= segRsrcConnected;
             } else { // 20V range
              rsrcLeakHvLocal |= rsrcItem;
              rsrcContHvLocal -= rsrcItem;
              rsrcLeakLocal -= rsrcItem;
              rsrcContLocal -= rsrcItem;
              rsrcHvCont -= rsrcItem;
              rsrcHvLeak |= rsrcItem;
              Core::SitelessHwResource segRsrcConnected(rsrcLeakHvThrough); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcLeakHvLocal |= segRsrcConnected;
              rsrcLeakHvThrough -= segRsrcConnected;
              rsrcLeakThrough -= segRsrcConnected;
              segRsrcConnected = rsrcLeakHvLocal;
              segRsrcConnected &= segRsrcId;
              rsrcContHvThrough -= segRsrcConnected;
              rsrcContThrough -= segRsrcConnected;
             }
            regValChSw = CHSW_STATE_LKSW_ST;
          }
          break;
        case VI_MODE_THROUGH:
          if (VI_SOURCE_LOAD_CONTINUITY == sourceType) {
            if (vForceRange <= PD_VRANGE_10V) { // 10V range
              rsrcContThrough |= rsrcItem;
              rsrcLeakThrough -= rsrcItem;
              rsrcLeakHvThrough -= rsrcItem;
              rsrcContHvThrough -= rsrcItem;
              rsrcHvCont -= rsrcItem;
              rsrcHvLeak -= rsrcItem;
              Core::SitelessHwResource segRsrcConnected(rsrcContLocal); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcContThrough |= segRsrcConnected;
              rsrcContLocal -= segRsrcConnected;
              rsrcContHvLocal -= segRsrcConnected;
              segRsrcConnected = rsrcContThrough;
              segRsrcConnected &= segRsrcId;
              rsrcLeakLocal -= segRsrcConnected;
              rsrcLeakHvLocal -= segRsrcConnected;
             } else { // 20V range
              rsrcContHvThrough |= rsrcItem;
              rsrcLeakHvThrough -= rsrcItem;
              rsrcLeakThrough -= rsrcItem;
              rsrcContThrough -= rsrcItem;
              rsrcHvCont |= rsrcItem;
              rsrcHvLeak -= rsrcItem;
              Core::SitelessHwResource segRsrcConnected(rsrcContHvLocal); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcContHvThrough |= segRsrcConnected;
              rsrcContHvLocal -= segRsrcConnected;
              rsrcContLocal -= segRsrcConnected;
              segRsrcConnected = rsrcContHvThrough;
              segRsrcConnected &= segRsrcId;
              rsrcLeakHvLocal -= segRsrcConnected;
              rsrcLeakLocal -= segRsrcConnected;
             }
            regValChSw = CHSW_STATE_OSSW_ST;
          }
          else {
            if (vForceRange <= PD_VRANGE_10V) { // 10V range
              rsrcLeakThrough |= rsrcItem;
              rsrcContThrough -= rsrcItem;
              rsrcContHvThrough -= rsrcItem;
              rsrcLeakHvThrough -= rsrcItem;
              rsrcHvCont -= rsrcItem;
              rsrcHvLeak -= rsrcItem;
              Core::SitelessHwResource segRsrcConnected(rsrcLeakLocal); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcLeakThrough |= segRsrcConnected;
              rsrcLeakLocal -= segRsrcConnected;
              rsrcLeakHvLocal -= segRsrcConnected;
              segRsrcConnected = rsrcLeakThrough;
              segRsrcConnected &= segRsrcId;
              rsrcContLocal -= segRsrcConnected;
              rsrcContHvLocal -= segRsrcConnected;
             } else { // 20V range
              rsrcLeakHvThrough |= rsrcItem;
              rsrcContHvThrough -= rsrcItem;
              rsrcContThrough -= rsrcItem;
              rsrcLeakThrough -= rsrcItem;
              rsrcHvCont -= rsrcItem;
              rsrcHvLeak |= rsrcItem;
              Core::SitelessHwResource segRsrcConnected(rsrcLeakHvLocal); // all connected rsrcs of segment (not filtered with user rsrcs)
              segRsrcConnected &= segRsrcId;
              rsrcLeakHvThrough |= segRsrcConnected;
              rsrcLeakHvLocal -= segRsrcConnected;
              rsrcLeakLocal -= segRsrcConnected;
              segRsrcConnected = rsrcLeakHvThrough;
              segRsrcConnected &= segRsrcId;
              rsrcContHvLocal -= segRsrcConnected;
              rsrcContLocal -= segRsrcConnected;
             }
            regValChSw = CHSW_STATE_LKSW_ST;
          }
          break;
        case VI_MODE_VM:
        default: // disconnect goes here
          rsrcContLocal -= rsrcItem;
          rsrcContThrough -= rsrcItem;
          rsrcLeakLocal -= rsrcItem;
          rsrcLeakThrough -= rsrcItem;
          rsrcContHvLocal -= rsrcItem;
          rsrcContHvThrough -= rsrcItem;
          rsrcLeakHvLocal -= rsrcItem;
          rsrcLeakHvThrough -= rsrcItem;
          rsrcHvCont -= rsrcItem;
          rsrcHvLeak -= rsrcItem;
        }
        // if connect but path is VI_LOOPBACK, DUT relay is open so don't do this
        if (isConnectTask && (path == VI_TO_DUT) )  
          regValChSw |= CHSW_STATE_DUTCONN;

        // Connect per pin switches
        reg.setResource(rsrcItem);
        reg.write(CHSW_STATE, CHSW_STATE_OSSW_ST_WE | CHSW_STATE_LKSW_ST_WE | CHSW_STATE_DUTCONN_WE | regValChSw);
//std::cout<<"inst: "<<inst<<" wr(CHSW_STATE, 0x"<<std::hex<<(CHSW_STATE_OSSW_ST_WE | CHSW_STATE_LKSW_ST_WE | CHSW_STATE_DUTCONN_WE | regValChSw)<<std::dec<<") rsrc="<<rsrcItem<<std::endl;
        // Need to update the cache AFTER a successful write to the hw
        prConnectModePin->SetCache(inst, mode); // per channel
        prConnectPath->SetCache(inst, isConnectTask ? path : VI_DISCONNECTED);
//std::cout<<" "<<inst<<"("<<mode<<")";
      }

      // connect state is per pin but mode is per segment, thus all previously connected pins' mode is updated to new mode
      Core::SitelessHwResource segRsrcConnected(rsrcContLocal); // all connected rsrcs of segment (not filtered with user rsrcs)
      segRsrcConnected |= rsrcContThrough;
      segRsrcConnected |= rsrcLeakLocal;
      segRsrcConnected |= rsrcLeakThrough;
      segRsrcConnected |= rsrcContHvLocal;
      segRsrcConnected |= rsrcContHvThrough;
      segRsrcConnected |= rsrcLeakHvLocal;
      segRsrcConnected |= rsrcLeakHvThrough;
      segRsrcConnected &= segRsrcId;
      if (segRsrcConnected.any() && allPins.Valid()) {
        SitesContext site_cxt(LOADED_SITES_TYPE); // will cause LoadedSites to be enforced for the duration of this scope
        utl_IPinML segPinsConnected(UTL_GetInternalPinML(allPins));
        segPinsConnected.SetFilter(PD2_DRIVER::GetHardwareType());
        segPinsConnected.FilterToTesterBusRsrc(segRsrcConnected);
        for (pinItr = segPinsConnected.Begin(); !pinItr.End(); ++pinItr) {
          int inst(pinItr->GetInstance());
          VI_CONNECT_MODE mode(prConnectModePin->GetCache(inst));
          if (VI_MODE_VM != mode) {
            Core::ResourceItem const &rsrcItem(pinItr->GetTesterBusResourceItem());
            VI_SOURCE_TYPE sourceType(prSourceType->GetCache(inst));
            if (VI_SOURCE_LOAD_CONTINUITY == sourceType) {
              if (rsrcLeakLocal.hasIntersect(rsrcItem) || rsrcLeakThrough.hasIntersect(rsrcItem) ||
                  rsrcLeakHvLocal.hasIntersect(rsrcItem) || rsrcLeakHvThrough.hasIntersect(rsrcItem)) {
                rsrcLeakLocal -= rsrcItem;
                rsrcLeakThrough -= rsrcItem;
                rsrcLeakHvLocal -= rsrcItem;
                rsrcLeakHvThrough -= rsrcItem;
                mode = VI_MODE_VM;
                reg.setResource(rsrcItem);
                reg.write(CHSW_STATE, CHSW_STATE_LKSW_ST_WE);
//std::cout<<" wr(CHSW_STATE, 0x"<<std::hex<<CHSW_STATE_LKSW_ST_WE<<std::dec<<") rsrc="<<rsrcItem<<std::endl;
                prConnectModePin->SetCache(inst, mode);
              }
            }
            else {
              if (rsrcContLocal.hasIntersect(rsrcItem) || rsrcContThrough.hasIntersect(rsrcItem) ||
                  rsrcContHvLocal.hasIntersect(rsrcItem) || rsrcContHvThrough.hasIntersect(rsrcItem)) {
                rsrcContLocal -= rsrcItem;
                rsrcContThrough -= rsrcItem;
                rsrcContHvLocal -= rsrcItem;
                rsrcContHvThrough -= rsrcItem;
                mode = VI_MODE_VM;
                reg.setResource(rsrcItem);
                reg.write(CHSW_STATE, CHSW_STATE_OSSW_ST_WE);
//std::cout<<" wr(CHSW_STATE, 0x"<<std::hex<<CHSW_STATE_OSSW_ST_WE<<std::dec<<") rsrc="<<rsrcItem<<std::endl;
                prConnectModePin->SetCache(inst, mode);
              }
            }
            VI_CONNECT_MODE segMode(
              (rsrcContLocal.hasIntersect(rsrcItem) || rsrcLeakLocal.hasIntersect(rsrcItem) ||
               rsrcContHvLocal.hasIntersect(rsrcItem) || rsrcLeakHvLocal.hasIntersect(rsrcItem)) ?
              VI_MODE_LOCAL : VI_MODE_THROUGH);
            if (VI_MODE_VM != mode && segMode != mode) {
//std::cout<<"   rsrcItem "<<rsrcItem<<": inst "<<inst<<" segmode"<<segMode<<" mode"<<mode<<std::endl;
              prConnectModePin->SetCache(inst, segMode); // per channel
            }
          }
        }
      }
//std::cout<<" rsrcContLocal "<<rsrcContLocal<<"\n rsrcContThrough "<<rsrcContThrough<<"\n rsrcLeakLocal "<<rsrcLeakLocal<<"\n rsrcLeakThrough "<<rsrcLeakThrough<<std::endl;

      pinItr = segPins.Begin();
      int const instLoad(indexerLoad->GetPinInstance(*pinItr));
      int const instLoadCont(instLoad & ~1);
      int const instLoadLeak(instLoad | 1);
//std::cout<<"\n seg "<<(*segItr)<<" segRsrcId "<<segRsrcId<<": cont "<<instLoadCont<<" leak "<<instLoadLeak<<std::endl;

      unsigned cpsw0(CPSW_ST0_VF_OS3_PMU0_WE | CPSW_ST0_VF_OS2_PMU0_WE | CPSW_ST0_VF_OS1_PMU0_WE | CPSW_ST0_VF_OS0_PMU0_WE); // open
      unsigned cpsw1(CPSW_ST1_PMU1_TIE_PT_WE | CPSW_ST1_VF_LK1_BUF_LK1_WE | CPSW_ST1_VF_LK0_BUF_LK0_WE | CPSW_ST1_VF_LK1_TIE_PT_WE | CPSW_ST1_VF_LK0_TIE_PT_WE); // open
      unsigned cpsw2(CPSW_ST2_VF_BUF_OS3_WE | CPSW_ST2_VF_BUF_OS2_WE | CPSW_ST2_VF_BUF_OS1_WE | CPSW_ST2_VF_BUF_OS0_WE); // open
      unsigned cpsw3(CPSW_ST3_K_HVOS3_WE | CPSW_ST3_K_HVOS2_WE | CPSW_ST3_K_HVOS1_WE | CPSW_ST3_K_HVOS0_WE |
                     CPSW_ST3_K_HVLK3_WE | CPSW_ST3_K_HVLK2_WE | CPSW_ST3_K_HVLK1_WE | CPSW_ST3_K_HVLK0_WE);
      bool isLocal(segRsrcId.hasIntersect(rsrcContLocal) || segRsrcId.hasIntersect(rsrcContHvLocal));
      VI_CONNECT_MODE connectModeCont(VI_MODE_VM);
      if (isLocal || segRsrcId.hasIntersect(rsrcContThrough) || segRsrcId.hasIntersect(rsrcContHvThrough)) { // continuity segment path
        if (isLocal) { // continuity local
          connectModeCont = VI_MODE_LOCAL;
          if (segRsrcId.hasIntersect(rsrcContLocal))
            cpsw2 |= CPSW_ST2_VF_BUF_OS3 | CPSW_ST2_VF_BUF_OS2 | CPSW_ST2_VF_BUF_OS1 | CPSW_ST2_VF_BUF_OS0; // close
          if (segRsrcId.hasIntersect(rsrcContHvLocal))
            cpsw3 |= CPSW_ST3_K_HVOS3 | CPSW_ST3_K_HVOS2 | CPSW_ST3_K_HVOS1 | CPSW_ST3_K_HVOS0; // close
        }
        else {         // continuity through
          connectModeCont = VI_MODE_THROUGH;
          cpsw0 |= CPSW_ST0_VF_OS3_PMU0 | CPSW_ST0_VF_OS2_PMU0 | CPSW_ST0_VF_OS1_PMU0 | CPSW_ST0_VF_OS0_PMU0; // close
        }
      }
      prConnectModeBoard->SetCache(instLoadCont, connectModeCont);

      isLocal = segRsrcId.hasIntersect(rsrcLeakLocal) || segRsrcId.hasIntersect(rsrcLeakHvLocal);
      VI_CONNECT_MODE connectModeLeak(VI_MODE_VM);
      if (isLocal || segRsrcId.hasIntersect(rsrcLeakThrough) || segRsrcId.hasIntersect(rsrcLeakHvThrough)) { // leakage segment path
        if (isLocal) { // leakage local
                  connectModeLeak = VI_MODE_LOCAL;
          if (segRsrcId.hasIntersect(rsrcLeakLocal))
            cpsw1 |= CPSW_ST1_VF_LK1_BUF_LK1 | CPSW_ST1_VF_LK0_BUF_LK0; // close
          if (segRsrcId.hasIntersect(rsrcLeakHvLocal))
            cpsw3 |= CPSW_ST3_K_HVLK3 | CPSW_ST3_K_HVLK2 | CPSW_ST3_K_HVLK1 | CPSW_ST3_K_HVLK0; // close
        }
        else {         // leakage through
          connectModeLeak = VI_MODE_THROUGH;
          cpsw1 |= CPSW_ST1_PMU1_TIE_PT | CPSW_ST1_VF_LK1_TIE_PT | CPSW_ST1_VF_LK0_TIE_PT; // close
        }
      }
      prConnectModeBoard->SetCache(instLoadLeak, connectModeLeak);

      //TODO? use dma scatter buffer
      reg.setResource(segRsrcId);
      reg.write(CPSW_ST0, cpsw0);
      reg.write(CPSW_ST1, cpsw1);
      reg.write(CPSW_ST2, cpsw2);
      reg.write(CPSW_ST3, cpsw3);
//std::cout<<" wr(CPSW_ST0, 0x"<<std::hex<<cpsw0<<std::dec<<") rsrc="<<segRsrcId<<std::endl;
//std::cout<<" wr(CPSW_ST1, 0x"<<std::hex<<cpsw1<<std::dec<<") rsrc="<<segRsrcId<<std::endl;
//std::cout<<" wr(CPSW_ST2, 0x"<<std::hex<<cpsw2<<std::dec<<") rsrc="<<segRsrcId<<std::endl;
//std::cout<<" wr(CPSW_ST3, 0x"<<std::hex<<cpsw3<<std::dec<<") rsrc="<<segRsrcId<<std::endl;
      reg.write(CPSW_CSR, CPSW_CSR_PROG);
      reg.write(CHSW_CSR, CHSW_CSR_PROG | CHSW_CSR_DUTCONN_PROG);
      status.append(reg, usTimeoutMaxDacSwitch);
    }
    break;
  }
  default: // validate guarantees never here
    break;
  }
  delayMgr->QueueSystemDelay(connectSettingDelay); // constanst setting delay (500us) for the connect switches
}

PD2_PR_FORCEV_SETUP::PD2_PR_FORCEV_SETUP(VI_PR propertyId, UTL_PROPERTY_DESCRIPTION usageFlags) :
  PD_PR_FORCEV_SETUP(propertyId, usageFlags) {
}

bool PD2_PR_FORCEV_SETUP::Validate(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value) const
{
  UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_FORCEV_TASK:
    // atomic validation
    
    //tmankuly    
    //if (!propMgr->ValidateProperty(VI_PR_VFORCE, pins, val.Vforce))
    //  return false;
      
    if (!prVForce->Validate(pins, val.Vforce))
      return false;

    // inter-dependent validation
    // Validation of per load per segment force value
    // to ensure that all pins of a segment have the same force value per load per segment
    // is deferred till Write() since it requires slow serializer.
    break;
  case UTL_VI_FORCEV_WITH_RANGE_TASK: {
    // atomic validation
    // call all validates even if one fails
    
        //tmankuly
    //bool isPass(propMgr->ValidateProperty(VI_PR_VFORCE, pins, val.Vforce));
    //isPass &= propMgr->ValidateProperty(VI_PR_VFORCE_RANGE, pins, val.Vrange);
    
    bool isPass(prVForce->Validate(pins, val.Vforce));
    
    isPass &= prVForceRange->Validate(pins, val.Vrange);
        
    if (!isPass) return false;      
      
    // inter-dependent validation
    // validate Vforce against user constrained Vrange
    if (val.Vforce.GetDataConfig() == SV_SCALAR_S &&
        val.Vrange.GetDataConfig() == SV_SCALAR_S) {
      double const force(val.Vforce.GetScalarValue());
      double const range(fabs(val.Vrange.GetScalarValue()));
      double const lsb(range <= PD_VRANGE_10V ? PD_FORCEV_LSB : PD_FORCEV_HV_LSB);
      if (fabs(force) - range > lsb) { // the range is symmetrical
        UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                        *propMgr->GetCurrentPins(), NO_SITES,
                        propMgr->GetPropertyName(VI_PR_VFORCE), val.Vforce,
                        propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), val.Vrange,
                        "Min constraint", FloatS(-range),
                        "Max constraint", FloatS(range),
                        __FILE__, __LINE__);
        return false;
      }
    }
    else {
      utl_IPinMLIter pinItr;
      utl_IRFloatM1DIter forceItr(val.Vforce, pinItr);
      utl_IRFloatM1DIter rangeItr(val.Vrange, pinItr);
      for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
        double const range(fabs(*rangeItr));
        double const lsb(range <= PD_VRANGE_10V ? PD_FORCEV_LSB : PD_FORCEV_HV_LSB);
        if (fabs(*forceItr) - range > lsb) { // the range is symmetrical
          UTL_ReportError(UTL_ERR_PARAMETER_OUT_OF_RANGE, "Force voltage value out of constrained range",
                          *pinItr,
                          propMgr->GetPropertyName(VI_PR_VFORCE), FloatS(*forceItr),
                          propMgr->GetPropertyName(VI_PR_VFORCE_RANGE), FloatS(*rangeItr),
                          "Min constraint", FloatS((*rangeItr > 0.0) ? -(*rangeItr) :  (*rangeItr)),
                          "Max constraint", FloatS((*rangeItr > 0.0) ?  (*rangeItr) : -(*rangeItr)),
                          __FILE__, __LINE__);
          return false;
        }
      }
    }
    // Validation of per load per segment force value
    // to ensure that all pins of a segment have the same force value per load per segment
    // is deferred till Write() since it requires slow serializer.
    break;
  }
  default:
    UTL_ReportError(UTL_ERR_INVALID_PARAMETER,
      "Unsupported API (PD/FORCEV_SETUP)", UTL_VOID, NO_SITES,
      "Property", GetName(), "Task", IntS(val.Task), __FILE__, __LINE__);
  }
  return true;
}

void PD2_PR_FORCEV_SETUP::Write(utl_IPinML const &pins, UTL_GENERIC_STRUCT const &value)
{
  double contDacSettlingTime(0.0);
  double leakDacSettlingTime(0.0);
  UTL_VI_FORCEV_SETUP_STRUCT const &val(static_cast<UTL_VI_FORCEV_SETUP_STRUCT const &>(value));
  switch (val.Task) {
  case UTL_VI_FORCEV_TASK:
  case UTL_VI_FORCEV_WITH_RANGE_TASK: {
    Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
    Phoenix::CpiStatusPooler status(hwc, "DAC_BUSY");
    Core::Resource const &myrsrc(pins.GetFilteredTesterBusResource());
    Core::Resource const &segRsrcTimedOut(status.waitAndCheckTimeout(myrsrc)); // segRsrcTimedOut has same lifetime as status
    if (segRsrcTimedOut.any()) {
      std::ostringstream msg;
      msg << "Timeout waiting for DAC settling time for resources " << segRsrcTimedOut;
      COSMOS_THROW(Cosmos::RuntimeError, "DAC timeout", msg.str());
    }
    Core::Resource rsrcLoads[PD::LOAD_MAX];
    FloatM1D instrRange(pins.GetNumPins());
    utl_IPinMLIter pinItr;
    utl_IRFloatM1DIter vforceItr(val.Vforce, pinItr);
    utl_IRFloatM1DIter userRangeIter(val.Vrange, pinItr);
    bool needToReconnect(false);
    for (Core::SegmentRsrcIter segItr(myrsrc); !segItr.atEnd(); ++segItr) {
      double vforceStores[PD::LOAD_MAX] {DBL_MAX, DBL_MAX};
      double vforceRangeStores[PD::LOAD_MAX] {DBL_MAX, DBL_MAX};
      double vforceDeltaStores[PD::LOAD_MAX] {DBL_MAX, DBL_MAX};
      double prevVForceRange[PD::LOAD_MAX] {DBL_MAX, DBL_MAX};
      // warning: force values are per load per segment; last ForceV() wins
      utl_IPinML segPins(pins);
      segPins.FilterToTesterBusRsrc(*segItr);
      PinML reConnPins;
      // each segment has same range, so use the first one in the list
      for (pinItr = segPins.Begin(); !pinItr.End(); ++pinItr) {
        int const inst(pinItr->GetInstance());
        double vforce(*vforceItr);
        double vforceDelta(fabs(vforce - prVForce->GetCache(prVForce->GetIndexer().GetPinInstance(*pinItr))));
        VI_SOURCE_TYPE sourceType(prSourceType->GetCache(prSourceType->GetIndexer().GetPinInstance(*pinItr)));
        double vforceRange(0.0);
        if (!promoteVRange(*userRangeIter, vforceRange))
          return;
        double prevRange = prVForceRange->GetCache(inst);
        if (vforceRange != prevRange && prConnectPath->GetCache(inst) != VI_DISCONNECTED) {
          needToReconnect = true;
          utl_PinSRec const & pinRec(*pinItr);
          int pgid = pinRec.GetPgid();
          reConnPins += UTL_GetPinMLFromPgid(pgid);
        }
         prVForceRange->SetCache(inst, vforceRange);
 
        // do not detect if vforce value is modified because source type may have been modified
        Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
        bool isSourceTypeContinuity(sourceType == VI_SOURCE_LOAD_CONTINUITY);

        // Validation of per load per segment force value
        // to ensure that all pins of a segment have the same force value per load per segment
        Core::ResourceId const &segRsrcId(segItr.getRsrcId()); // unique id for segment
        int sourceTypeIdx((isSourceTypeContinuity) ? PD::LOAD_CONTINUITY : PD::LOAD_LEAKAGE);
        Core::Resource &rsrcLoad(rsrcLoads[sourceTypeIdx]);
        double &vforceStore(vforceStores[sourceTypeIdx]);
        double &vforceRangeStore(vforceRangeStores[sourceTypeIdx]);
        double &vforceDeltaStore(vforceDeltaStores[sourceTypeIdx]);
        if (rsrcLoad.hasIntersect(segRsrcId) &&
            ((vforceStore != DBL_MAX && vforceStore != vforce) ||
            ((vforceRangeStore != DBL_MAX && vforceRangeStore != vforceRange)))) {
          std::ostringstream msg;
          msg << "Force Voltage value must be mutually exclusive per source type per instrument segment. Force voltage "
              << vforce << "V for source type "
              << ((isSourceTypeContinuity) ? "VI_SOURCE_LOAD_CONTINUITY" : "VI_SOURCE_LOAD_LEAKAGE")
              << " for resource " << rsrc.getName() << " does not match force voltage " << vforceStore << "V in segment " << rsrcLoad.getFirstResourceItem().getRegisterBus().getName();
          UTL_ReportError(UTL_ERR_INVALID_SETUP,
                          msg.str().c_str(),
                          *propMgr->GetCurrentPins(), NO_SITES,
                          "Property", this->GetName(),
                          propMgr->GetPropertyName(VI_PR_VFORCE), val.Vforce,
                          __FILE__, __LINE__);
          return;
        }
        else {
          rsrcLoad |=segRsrcId;
          vforceStore = vforce;
          vforceRangeStore = vforceRange;
          prevVForceRange[sourceTypeIdx] = prevRange;
          vforceDeltaStore = vforceDelta;
        }
      }
//      // DEBUG
//      std::cout << __LINE__ << std::endl;                        
//      std::cout << "rsrcHvCont = " << prConnectSetup->rsrcHvCont << std::endl;
//      std::cout << "rsrcHvLeak = " << prConnectSetup->rsrcHvLeak << std::endl;
//      
//      for (int aaa = 0; aaa < PD::LOAD_MAX; ++aaa) {
//          std::cout << "*** prevVForceRange[" << aaa << "] = " << prevVForceRange[aaa];
//          std::cout << ", vforceRangeStores[" << aaa << "] = " << vforceRangeStores[aaa];
//          std::cout << ", vforceDeltaStores["  << aaa << "] = " << vforceDeltaStores[aaa];
//          std::cout << ", vforceStores["      << aaa << "] = " << vforceStores[aaa] << std::endl;
//      }
      
      if (needToReconnect) {
        double const &vforceCont(vforceStores[PD::LOAD_CONTINUITY]);
        double const &vforceLeak(vforceStores[PD::LOAD_LEAKAGE]); 
        double const &vforceRangeCont(vforceRangeStores[PD::LOAD_CONTINUITY]);
        double const &vforceRangeLeak(vforceRangeStores[PD::LOAD_LEAKAGE]);
             
        // put previous force DAC to 0.0V prior to disconnect, but dont do it for HVDac if it has different
        // set of resources from the opposite source load that are currently connected
        Core::Register &reg(hwc.getRegister());
        Core::Resource const &tmprsrc(segItr.getFirstResourceItem());
        reg.setResource(tmprsrc);
        PD::PDCalData &calData(PD::PDCalData::reference(tmprsrc.getInstrInfo()));
        if (vforceCont != DBL_MAX) {
          if (vforceRangeCont <= PD_VRANGE_10V) { // 10 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fv.getDefault() : calData.ppmu.fv.getElement()[PD::LOAD_CONTINUITY].getDArray());
            if ((prevVForceRange[PD::LOAD_CONTINUITY] != vforceRangeCont) && (prConnectSetup->rsrcHvLeak.empty()))
                reg.write(DAC2_LVL, convertHvDacDouble2Int(applyCalCoeffs(0.0, calCoeff), PD_FORCEV_HV_LSB));
          } else { // 20 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fvHv.getDefault() : calData.ppmu.fvHv.getElement().getDArray());
            if (prevVForceRange[PD::LOAD_CONTINUITY] != vforceRangeCont)
                reg.write(DAC0_LVL, convertDouble2Int(applyCalCoeffs(0.0, calCoeff), PD_FORCEV_LSB));
          }
          status.appendWaitAndCheckTimeout(tmprsrc, usTimeoutMaxDacSwitch);
        }
        if (vforceLeak != DBL_MAX) {
          if (vforceRangeLeak <= PD_VRANGE_10V) { // 10 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fv.getDefault() : calData.ppmu.fv.getElement()[PD::LOAD_LEAKAGE].getDArray());
            if ((prevVForceRange[PD::LOAD_LEAKAGE] != vforceRangeLeak) && (prConnectSetup->rsrcHvCont.empty()))
                reg.write(DAC2_LVL, convertHvDacDouble2Int(applyCalCoeffs(0.0, calCoeff), PD_FORCEV_HV_LSB));
          } else { // 20 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fvHv.getDefault() : calData.ppmu.fvHv.getElement().getDArray());
            if (prevVForceRange[PD::LOAD_LEAKAGE] != vforceRangeLeak)
                reg.write(DAC1_LVL, convertDouble2Int(applyCalCoeffs(0.0, calCoeff), PD_FORCEV_LSB));
          }
          status.appendWaitAndCheckTimeout(tmprsrc, usTimeoutMaxDacSwitch);          
        }
        utl_IPinML reConnIPins(UTL_GetInternalPinML(reConnPins));
        int numPins(reConnIPins.GetNumPins());
        VIConnectPathM1D connPathM1D(numPins);
        VIConnectModeM1D connModeM1D(numPins);
        utl_IPinMLIter pinItr;
        utl_IRWEnumM1DIter connPathItr(connPathM1D, pinItr);
        utl_IRWEnumM1DIter connModeItr(connModeM1D, pinItr);
        for (pinItr = reConnIPins.Begin(); !pinItr.End(); ++pinItr) {
          int const inst(pinItr->GetInstance());
          *connPathItr = prConnectPath->GetCache(inst);
          *connModeItr = prConnectModePin->GetCache(inst);
        }
        prConnectSetup->Write(
          reConnIPins,
          UTL_VI_CONNECT_STRUCT(UTL_VI_CONNECT_TASK,
            connPathM1D,
            connModeM1D,
            UTL_VOID));
      }
//      // DEBUG
//      std::cout << __LINE__ << std::endl;                        
//      std::cout << "rsrcHvCont = " << prConnectSetup->rsrcHvCont << std::endl;
//      std::cout << "rsrcHvLeak = " << prConnectSetup->rsrcHvLeak << std::endl;

      Core::Resource &rsrcLoadsAll(rsrcLoads[PD::LOAD_CONTINUITY]);
      rsrcLoadsAll |= rsrcLoads[PD::LOAD_LEAKAGE];
      if (vforceStores[PD::LOAD_CONTINUITY] != DBL_MAX || vforceStores[PD::LOAD_LEAKAGE] != DBL_MAX) {
        Core::Register &reg(hwc.getRegister());
        Core::Resource const &tmprsrc(segItr.getFirstResourceItem());
        reg.setResource(tmprsrc);
        PD::PDCalData &calData(PD::PDCalData::reference(tmprsrc.getInstrInfo()));
        int const instLoad(segItr.getInstrInfo().getInstanceIndex() * PD::LOAD_MAX);
        double const &vforceCont(vforceStores[PD::LOAD_CONTINUITY]);
        double const &vforceLeak(vforceStores[PD::LOAD_LEAKAGE]);
        double const &vforceRangeCont(vforceRangeStores[PD::LOAD_CONTINUITY]);
        double const &vforceRangeLeak(vforceRangeStores[PD::LOAD_LEAKAGE]);
        double const &vforceDeltaCont(vforceDeltaStores[PD::LOAD_CONTINUITY]);
        double const &vforceDeltaLeak(vforceDeltaStores[PD::LOAD_LEAKAGE]);
        if (vforceCont != DBL_MAX) {
          if (vforceRangeCont <= PD_VRANGE_10V) { // 10 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fv.getDefault() : calData.ppmu.fv.getElement()[PD::LOAD_CONTINUITY].getDArray());
            reg.write(DAC0_LVL, convertDouble2Int(applyCalCoeffs(vforceCont, calCoeff), PD_FORCEV_LSB));
          } else { // 20 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fvHv.getDefault() : calData.ppmu.fvHv.getElement().getDArray());
            reg.write(DAC2_LVL, convertHvDacDouble2Int(applyCalCoeffs(vforceCont, calCoeff), PD_FORCEV_HV_LSB));
          }
          int const instLoadCont(instLoad & ~1);
          double const settlingTime(vforceDeltaCont * contDacSettingDelayRate); // 100nS for 1V delta
          if (contDacSettlingTime < settlingTime)
            contDacSettlingTime = settlingTime;
          prVForce->SetCache(instLoadCont, vforceCont);
          //prVForceRange->SetCache(instLoadCont, vforceRangeCont);
          if (vforceLeak != DBL_MAX)
            status.appendWaitAndCheckTimeout(tmprsrc, usTimeoutMaxDacSwitch);
        }
        if (vforceLeak != DBL_MAX) {
          if (vforceRangeLeak <= PD_VRANGE_10V) { // 10 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fv.getDefault() : calData.ppmu.fv.getElement()[PD::LOAD_LEAKAGE].getDArray());
            reg.write(DAC1_LVL, convertDouble2Int(applyCalCoeffs(vforceLeak, calCoeff), PD_FORCEV_LSB));
          } else { // 20 V range
            Cosmos::ConstArrayOfDouble const &calCoeff((calData.useDefaults[PD::PDCalData::PPMU_FV]) ? calData.ppmu.fvHv.getDefault() : calData.ppmu.fvHv.getElement().getDArray());
            reg.write(DAC2_LVL, convertHvDacDouble2Int(applyCalCoeffs(vforceLeak, calCoeff), PD_FORCEV_HV_LSB));
          }
          int const instLoadLeak(instLoad | 1);
          double const settlingTime(vforceDeltaLeak * leakDacSettingDelayRate); // 200uS for 1V delta
          if (leakDacSettlingTime < settlingTime)
            leakDacSettlingTime = settlingTime;
          prVForce->SetCache(instLoadLeak, vforceLeak);
          //prVForceRange->SetCache(instLoadLeak, vforceRangeLeak);
        }
        status.append(reg, usTimeoutMaxDacSwitch);
      }
    }
    break;
  }
  default: // validate guarantees never here
    break;
  }
  double const settlingTime(contDacSettlingTime < leakDacSettlingTime ? leakDacSettlingTime : contDacSettlingTime);
  if (settlingTime > 0.0)
    delayMgr->QueueSystemDelay(settlingTime);
}

void PD2_PR_MEASURE_SETUP::writeMeasVRange(utl_IPinML const &pins, FloatM1D const &value)
{
  Core::Resource rsrcStore;
  Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
  Phoenix::CpiStatusPooler status(hwc, "SWITCH_BUSY");
  double valStore(DBL_MAX);
  // warning: values are per segment; last SetMeasureXxx() wins
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter valItr(value, pinItr);
  for (pinItr = pins.Begin(); !pinItr.End(); ++pinItr) {
    double val(*valItr);
    if (!promoteVRange(*valItr, val))
      return;
    int inst(indexerBoard->GetPinInstance(*pinItr));

    // detect is any value is modified
    if (prVMeasureRange->IsRedundant(inst, val))
      continue; // nothing has changed, nothing to do for this pin
      
    Core::Resource const &rsrc(pinItr->GetTesterBusResourceItem());
    // Validation of per segment val
    // to ensure that all pins of a segment have the same value per segment
    Core::ResourceId const &segRsrcId(rsrc.getFirstResourceItem().getRegisterBus().getRsrcId()); // unique id for segment
    if (rsrcStore.hasIntersect(segRsrcId) && valStore != DBL_MAX && valStore != val) {
      std::ostringstream msg;
      msg << "Measure vrange value must be mutually exclusive per instrument segment. Measure vrange "
          << val << "s for resource " << rsrc.getName() << " does not match measure vrange " << valStore << "s in segment " << rsrcStore.getFirstResourceItem().getRegisterBus().getName();
      UTL_ReportError(UTL_ERR_INVALID_SETUP,
                      msg.str().c_str(),
                      *propMgr->GetCurrentPins(), NO_SITES,
                      this->GetName(), value,
                      __FILE__, __LINE__);
      return;
    } else if (rsrcStore.hasIntersect(segRsrcId)) {    
      continue;
    } else {
      rsrcStore |=segRsrcId;
      valStore = val;
    }

    // val priorly validated against limit
    Core::Register &reg(Core::HWContext::getCurrentThreadHWContext().getRegister());
    reg.setResource(rsrc);
    unsigned cpsw4(CPSW_ST4_VCOM_OFST3_WE|CPSW_ST4_VCOM_OFST2_WE|CPSW_ST4_VCOM_OFST1_WE|CPSW_ST4_VCOM_OFST0_WE);
    if (val > PD_VRANGE_10V)
      cpsw4 |= CPSW_ST4_VCOM_OFST3 | CPSW_ST4_VCOM_OFST2 | CPSW_ST4_VCOM_OFST1 | CPSW_ST4_VCOM_OFST0;
    reg.write(CPSW_ST4, cpsw4);
    reg.write(CPSW_CSR, CPSW_CSR_PROG);
    status.append(reg, usTimeoutMaxDacSwitch);
    // update cache
    prVMeasureRange->SetCache(inst, val);
  }
}

double PD2_PR_READ_MEASURE_AVERAGE::getVmeasValOffset(double vmeasRange)
{
  return (vmeasRange <= PD_VRANGE_10V || Core::TesterBusIf().isSimMode() ? 0.0 : 10.03);
}

double PD2_PR_READ_MEASURE_SAMPLES::getVmeasValOffset(double vmeasRange)
{
  return (vmeasRange <= PD_VRANGE_10V || Core::TesterBusIf().isSimMode() ? 0.0 : 10.03);
}

